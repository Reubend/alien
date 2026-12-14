% [Alien pure view (erlang) | 14 fns, 0 structs | 8 effectful]
% effects: sys-exec=3
-module(alien_mod).
-export([xar_t18b_test_run/1]).

%% Check that no internal T18B markers or leaked `BangE` effect-parameter tokens appear in rendered code.
% local
% -spec xar_t18b_test_clean_p(string()) -> boolean().
xar_t18b_test_clean_p(Out) ->
    case (al_len(Out) > 0) of
        true ->
            xar_st_m_has_none(
                Out,
                "__xar_t18b_dyn_pack",
                "__xar_t18b_dyn_call",
                ":alien-eff-params",
                ":alien-t18b-dyn",
                "BangE",
                "bang_e"
            );
        false -> nil
    end.

%% Compile and run a rendered Rust view with a custom `main` tail via `rustc` (`[SKIP]` when absent).
% local
% !caps: (!io !fs !exec)
% -spec xar_t18b_test_run_rust(any(), string(), string(), string(), string()) -> boolean().
xar_t18b_test_run_rust(Td, Stem, Rs, Tail, Want) ->
    Rc = xar_which_cached("rustc", Td),
    case (Rc =:= "") of
        true ->
            xar_skip("rustc", (Stem ++ " rust run"), (Td ++ "/x")),
            true;
        false ->
            Src = xar_path_join(Td, (Stem ++ ".rs")),
            Exe = xar_path_join(Td, (Stem ++ "_bin")),
            _W = write_file(Src, (Rs ++ "\n" ++ Tail ++ "\n")),
            Cr = sys_exec([Rc, "--edition=2021", "-o", Exe, Src], ""),
            xar_safe_unlink(Src),
            case (not (al_car(Cr) =:= 0)) of
                true ->
                    print(("  " ++ Stem ++ " rustc: " ++ xar_trim(al_nth(2, Cr)))),
                    nil;
                false ->
                    Rr = sys_exec([Exe], ""),
                    xar_safe_unlink(Exe),
                    case ((al_car(Rr) =:= 0) andalso (xar_trim(al_car(al_cdr(Rr))) =:= Want)) of
                        true -> true;
                        false ->
                            print(("  " ++ Stem ++ " rust run: got=" ++ xar_trim(al_car(al_cdr(Rr))) ++ " want=" ++ Want)),
                            nil
                    end
            end
    end.

%% Run optional `tsc --noEmit --strict` on rendered TypeScript, emitting `[SKIP]` when `tsc` is absent.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18b_test_check_tsc(any(), string(), string()) -> boolean().
xar_t18b_test_check_tsc(Td, Stem, Ts) ->
    Tsc = xar_which_cached("tsc", Td),
    case (Tsc =:= "") of
        true ->
            xar_skip("tsc", (Stem ++ " tsc --noEmit --strict"), (Td ++ "/x")),
            true;
        false ->
            Tp = xar_path_join(Td, (Stem ++ "_strict.ts")),
            _W = write_file(Tp, Ts),
            R = sys_exec([Tsc, "--noEmit", "--strict", "--target", "ES2022", "--module", "ES2022", Tp], ""),
            xar_safe_unlink(Tp),
            (al_car(R) =:= 0)
    end.

%% Verify Swift and Kotlin balance, determinism, clean markers, needles, and optional compiler checks (`[SKIP]` if absent).
% local
% !caps: (!io !fs !exec)
% -spec xar_t18b_test_check_sk(any(), string(), string(), string(), string()) -> boolean().
xar_t18b_test_check_sk(Td, Stem, Src, Sw, Kt) ->
    Sw2 = xar_t15_test_render(Src, "swift"),
    Kt2 = xar_t15_test_render(Src, "kotlin"),
    SwOk = case (Sw =:= Sw2) of
        true ->
            case al_truthy(xar_st_sk_balanced_p(Sw)) of
                true ->
                    xar_t15_test_swift_tool(Td, Stem, Sw);
                false -> nil
            end;
        false -> nil
    end,
    KtOk = case (Kt =:= Kt2) of
        true ->
            case al_truthy(xar_st_sk_balanced_p(Kt)) of
                true ->
                    xar_t15_test_kotlin_tool(Td, Stem, Kt);
                false -> nil
            end;
        false -> nil
    end,
    case al_truthy(SwOk) of true -> KtOk; false -> nil end.

%% Verify compact-src and compact-ast both preserve all expected syntax substrings and re-parse cleanly.
% local
% -spec xar_t18b_test_check_compact(string(), any(), any()) -> boolean().
xar_t18b_test_check_compact(Src, SrcNeedles, AstNeedles) ->
    Csrc = xar_t15_test_render(Src, "compact-src"),
    Cast = xar_t15_test_render(Src, "compact-ast"),
    P1 = xar_parse_lisp(Csrc),
    P2 = xar_parse_lisp(Cast),
    case (not al_null(al_car(P1))) of
        true ->
            case (not al_null(al_car(P2))) of
                true ->
                    case al_truthy(xar_t15_test_has_list(Csrc, SrcNeedles)) of
                        true ->
                            xar_t15_test_has_list(Cast, AstNeedles);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Executable effect-polymorphic trait fixture covering pure, `!io`, `(!io !fs)`, parameterized `:where`, and default methods.
% local
% -spec xar_t18b_test_eff_src() -> string().
xar_t18b_test_eff_src() ->
    ("(struct Fixed (val i64))\n" ++ "(struct Adder (bias i64))\n" ++ "(struct Mult (fac i64))\n" ++ "(struct (Wrap s) (inner s))\n" ++ "(trait (Store s !e)\n" ++ "  (store-get ((x s) (k i64)) -> i64 !e)\n" ++ "  (def store-twice ((x s) (k i64)) -> i64 !e (+ (store-get x k) (store-get x k))))\n" ++ "(impl (Store Fixed)\n" ++ "  (def store-get ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n" ++ "(impl (Store Adder !io)\n" ++ "  (def store-get ((x Adder) (k i64)) -> i64 !io (+ (Adder-bias x) k)))\n" ++ "(impl (Store Mult (!io !fs))\n" ++ "  (def store-get ((x Mult) (k i64)) -> i64 (!io !fs) (* (Mult-fac x) k)))\n" ++ "(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)\n" ++ "  (def store-get ((x (Wrap s)) (k i64)) -> i64 !e (+ (store-get (Wrap-inner x) k) 2)))\n" ++ "(def (lookup a !e :where (Store a !e)) ((st a) (k i64)) -> i64 !e (store-get st k))\n" ++ "(def run-concrete ((k i64)) -> i64 (!io !fs)\n" ++ "  (+ (lookup (make-Fixed 7) k)\n" ++ "     (lookup (make-Adder 10) k)\n" ++ "     (lookup (make-Mult 4) k)\n" ++ "     (store-twice (make-Fixed 5) k)))\n" ++ "(def run-eff () -> i64 (!io !fs)\n" ++ "  (+ (run-concrete 3)\n" ++ "     (lookup (make-Wrap (make-Adder 10)) 3)))\n").

%% Check rendered text across all 9 code views for effect-polymorphic traits.
% local
% -spec xar_t18b_test_eff_text_ok(string(), string(), string(), string(), string(), string(), string(), string(), string()) -> boolean().
xar_t18b_test_eff_text_ok(Py, Js, Ts, Rs, Go, Erl, Cpp, Sw, Kt) ->
    case al_truthy(xar_t18b_test_clean_p(Py)) of
        true ->
            case al_truthy(xar_t18b_test_clean_p(Js)) of
                true ->
                    case al_truthy(xar_t18b_test_clean_p(Ts)) of
                        true ->
                            case al_truthy(xar_t18b_test_clean_p(Rs)) of
                                true ->
                                    case al_truthy(xar_t18b_test_clean_p(Go)) of
                                        true ->
                                            case al_truthy(xar_t18b_test_clean_p(Erl)) of
                                                true ->
                                                    case al_truthy(xar_t18b_test_clean_p(Cpp)) of
                                                        true ->
                                                            case al_truthy(xar_t18b_test_clean_p(Sw)) of
                                                                true ->
                                                                    case al_truthy(xar_t18b_test_clean_p(Kt)) of
                                                                        true ->
                                                                            case al_truthy(xar_has_all(
                                                                                Py,
                                                                                "# Effects: !e",
                                                                                "class Store[S](Protocol):",
                                                                                "def lookup[A: Store](st: A, k: int) -> int:"
                                                                            )) of
                                                                                true ->
                                                                                    case al_truthy(xar_has_all(Js, "Object.freeze({", "function lookup(st, k)")) of
                                                                                        true ->
                                                                                            case al_truthy(xar_has_all(
                                                                                                Ts,
                                                                                                "export interface Store<S = unknown>",
                                                                                                "export function lookup<A extends Store>(st: A, k: bigint): bigint"
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xar_has_all(
                                                                                                        Rs,
                                                                                                        "pub trait Store {",
                                                                                                        "impl Store for Fixed",
                                                                                                        "impl<S: Store + Clone> Store for Wrap<S>",
                                                                                                        "pub fn lookup<A: Store + Clone>"
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xar_has_all(Go, "type Store[S any] interface {", "func lookup[A any](st A, k int64) int64")) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xar_has_all(Erl, "% Effects: !e", "% -callback store_get(", "lookup(St, K) ->")) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xar_has_all(Cpp, "concept Store =", "template <Store A>", "int64_t lookup(A st, int64_t k)")) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xar_has_all(
                                                                                                                                        Sw,
                                                                                                                                        "// Effects: !e",
                                                                                                                                        "protocol Store {",
                                                                                                                                        "func lookup<A>(_ st: A, _ k: Int64) -> Int64"
                                                                                                                                    )) of
                                                                                                                                        true ->
                                                                                                                                            xar_has_all(Kt, "// Effects: !e", "interface Store<S> {", "fun <A> lookup(st: A, k: Long): Long");
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Self-test: effect-polymorphic traits across all 10 targets with live py/js/ts/erl/go/cpp/rust execution.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18b_test_eff_run(any()) -> boolean().
xar_t18b_test_eff_run(Td) ->
    Src = xar_t18b_test_eff_src(),
    Py = xar_t15_test_render(Src, "py"),
    Js = xar_t15_test_render(Src, "js"),
    Ts = xar_t15_test_render(Src, "ts"),
    Rs = xar_t15_test_render(Src, "rust"),
    Go = xar_t15_test_render(Src, "go"),
    Erl = xar_t15_test_render(Src, "erl"),
    Cpp = xar_t15_test_render(Src, "cpp"),
    Sw = xar_t15_test_render(Src, "swift"),
    Kt = xar_t15_test_render(Src, "kotlin"),
    Want = "57",
    PyShim = ("make_fixed = Fixed; fixed_val = lambda x: x.val\n" ++ "make_adder = Adder; adder_bias = lambda x: x.bias\n" ++ "make_mult = Mult; mult_fac = lambda x: x.fac\n" ++ "make_wrap = Wrap; wrap_inner = lambda x: x.inner\n" ++ "print(run_eff())"),
    JsShim = ("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n" ++ "const makeAdder=(bias)=>new Adder(bias), adderBias=x=>x.bias;\n" ++ "const makeMult=(fac)=>new Mult(fac), multFac=x=>x.fac;\n" ++ "const makeWrap=(inner)=>new Wrap(inner), wrapInner=x=>x.inner;\n" ++ "console.log(String(runEff()));"),
    TsShim = ("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n" ++ "const makeAdder=(bias:bigint):Adder=>({bias}), adderBias=(x:Adder)=>x.bias;\n" ++ "const makeMult=(fac:bigint):Mult=>({fac}), multFac=(x:Mult)=>x.fac;\n" ++ "const makeWrap=<S>(inner:S):Wrap<S>=>({inner}), wrapInner=<S>(x:Wrap<S>)=>x.inner;\n" ++ "console.log(String(runEff()));"),
    RsTail = ("impl Clone for Fixed { fn clone(&self) -> Self { Fixed { val: self.val } } }\n" ++ "impl Clone for Adder { fn clone(&self) -> Self { Adder { bias: self.bias } } }\n" ++ "impl Clone for Mult { fn clone(&self) -> Self { Mult { fac: self.fac } } }\n" ++ "impl<S: Clone> Clone for Wrap<S> { fn clone(&self) -> Self { Wrap { inner: self.inner.clone() } } }\n" ++ "fn fixed_val(x: Fixed) -> i64 { x.val }\n" ++ "fn adder_bias(x: Adder) -> i64 { x.bias }\n" ++ "fn mult_fac(x: Mult) -> i64 { x.fac }\n" ++ "fn wrap_inner<S>(x: Wrap<S>) -> S { x.inner }\n" ++ "fn main() { println!(\"{}\", run_eff()); }\n"),
    GoWithAcc = (Go ++ "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n" ++ "func adderBias(x Adder) int64 { return x.Bias }\n" ++ "func multFac(x Mult) int64 { return x.Fac }\n" ++ "func wrapInner[S any](x Wrap[S]) S { return x.Inner }\n"),
    CppTail = "#include <iostream>\nint main() { std::cout << run_eff() << \"\\n\"; return 0; }\n",
    OkPy = xar_st_run_py(Td, "t18b-eff-py", Py, PyShim, Want),
    OkJs = xar_st_run_js(Td, "t18b-eff-js", Js, JsShim, Want),
    OkTs = xar_st_run_ts(Td, "t18b-eff-ts", Ts, TsShim, Want),
    OkErl = xar_st_run_erl(Td, "t18b-eff-erl", Erl, "alien_mod:run_eff()", Want),
    OkRs = xar_t18b_test_run_rust(Td, "t18b_eff_rs", Rs, RsTail, Want),
    OkGo = xar_t15_test_run_go(Td, "t18beff", GoWithAcc, "fmt.Println(runEff())", Want),
    OkCpp = xar_st_run_cpp_one(Td, "t18b_eff_cpp", Cpp, CppTail, Want),
    OkTsc = xar_t18b_test_check_tsc(Td, "t18b_eff", Ts),
    OkSk = xar_t18b_test_check_sk(Td, "t18b_eff", Src, Sw, Kt),
    Txt = xar_t18b_test_eff_text_ok(Py, Js, Ts, Rs, Go, Erl, Cpp, Sw, Kt),
    Cmp = xar_t18b_test_check_compact(
        Src,
        [
            "(trait (Store s !e)",
            "(impl (Store Adder !io)",
            "(impl (Store Mult (!io !fs))",
            "(impl (s !e :where (Store s !e)) (Store (Wrap s) !e)",
            "(def (lookup a !e :where (Store a !e))"
        ],
        [
            "(trait (store s !e)",
            "(impl (store adder !io)",
            "(impl (store mult (!io !fs))",
            "(impl (s !e :where (store s !e)) (store (wrap s) !e)",
            "(def (lookup a !e :where (store a !e))"
        ]
    ),
    Ok = case al_truthy(OkPy) of
        true ->
            case al_truthy(OkJs) of
                true ->
                    case al_truthy(OkTs) of
                        true ->
                            case al_truthy(OkErl) of
                                true ->
                                    case al_truthy(OkRs) of
                                        true ->
                                            case al_truthy(OkGo) of
                                                true ->
                                                    case al_truthy(OkCpp) of
                                                        true ->
                                                            case al_truthy(OkTsc) of
                                                                true ->
                                                                    case al_truthy(OkSk) of
                                                                        true ->
                                                                            case al_truthy(Txt) of true -> Cmp; false -> nil end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t18b-eff-traits",
        Ok,
        case al_truthy(Ok) of
            true -> "effect-polymorphic traits (pure/!io/(!io !fs)/param :where/defaults) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok";
            false ->
                xar_st_m_flags(
                    ("py")(OkPy),
                    ("js")(OkJs),
                    ("ts")(OkTs),
                    ("erl")(OkErl),
                    ("rs")(OkRs),
                    ("go")(OkGo),
                    ("cpp")(OkCpp),
                    ("tsc")(OkTsc),
                    ("sk")(OkSk),
                    ("txt")(Txt),
                    ("cmp")(Cmp)
                )
        end
    ).

%% Executable `dyn` fixture covering unary effect-polymorphic `dyn`, supertraits, defaults, and assoc types.
% local
% -spec xar_t18b_test_dyn_src() -> string().
xar_t18b_test_dyn_src() ->
    ("(struct Fixed (val i64))\n" ++ "(struct Bias (bias i64))\n" ++ "(struct Boxed (n i64))\n" ++ "(trait (Tagged s)\n" ++ "  (tag-id ((x s)) -> i64))\n" ++ "(trait (Source s !e) :super (Tagged s)\n" ++ "  (read-val ((x s) (k i64)) -> i64 !e)\n" ++ "  (def read-plus1 ((x s) (k i64)) -> i64 !e (+ (read-val x k) 1)))\n" ++ "(impl (Tagged Fixed) (def tag-id ((x Fixed)) -> i64 100))\n" ++ "(impl (Tagged Bias) (def tag-id ((x Bias)) -> i64 200))\n" ++ "(impl (Source Fixed) (def read-val ((x Fixed) (k i64)) -> i64 (Fixed-val x)))\n" ++ "(impl (Source Bias !fs) (def read-val ((x Bias) (k i64)) -> i64 !fs (+ (Bias-bias x) k)))\n" ++ "(def call-one ((d (dyn (Source !fs))) (k i64)) -> i64 !fs\n" ++ "  (+ (tag-id d) (read-val d k) (read-plus1 d k)))\n" ++ "(def sum-two ((a (dyn (Source !fs))) (b (dyn (Source !fs))) (k i64)) -> i64 !fs\n" ++ "  (+ (call-one a k) (call-one b k)))\n" ++ "(def sum-vec ((xs (vec (dyn (Source !fs)))) (k i64)) -> i64 !fs\n" ++ "  (+ (read-val (vec-ref xs 0) k) (read-val (vec-ref xs 1) k)))\n" ++ "(def run-vec () -> i64 !fs\n" ++ "  (sum-vec (vec (pack-dyn (Source !fs) (make-Fixed 10))\n" ++ "                (pack-dyn (Source !fs) (make-Bias 5))) 3))\n" ++ "(trait (Seq s !e)\n" ++ "  (:type Elem)\n" ++ "  (seq-head ((x s)) -> (Elem s) !e))\n" ++ "(impl (Seq Boxed !io)\n" ++ "  (:type Elem i64)\n" ++ "  (def seq-head ((x Boxed)) -> i64 !io (Boxed-n x)))\n" ++ "(def get-head ((d (dyn (Seq !io (= (Elem) i64))))) -> i64 !io (seq-head d))\n" ++ "(def run-dyn () -> i64 (!io !fs)\n" ++ "  (+ (sum-two (pack-dyn (Source !fs) (make-Fixed 10))\n" ++ "              (pack-dyn (Source !fs) (make-Bias 5)) 3)\n" ++ "     (get-head (pack-dyn (Seq !io (= (Elem) i64)) (make-Boxed 42)))))\n").

%% Check Section 10.2 spellings across all 9 non-compact views for `dyn` and `pack-dyn`.
% local
% -spec xar_t18b_test_dyn_text_ok(string(), string(), string(), string(), string(), string(), string(), string(), string()) -> boolean().
xar_t18b_test_dyn_text_ok(Py, Js, Ts, Rs, Go, Erl, Cpp, Sw, Kt) ->
    case al_truthy(xar_t18b_test_clean_p(Py)) of
        true ->
            case al_truthy(xar_t18b_test_clean_p(Js)) of
                true ->
                    case al_truthy(xar_t18b_test_clean_p(Ts)) of
                        true ->
                            case al_truthy(xar_t18b_test_clean_p(Rs)) of
                                true ->
                                    case al_truthy(xar_t18b_test_clean_p(Go)) of
                                        true ->
                                            case al_truthy(xar_t18b_test_clean_p(Erl)) of
                                                true ->
                                                    case al_truthy(xar_t18b_test_clean_p(Cpp)) of
                                                        true ->
                                                            case al_truthy(xar_t18b_test_clean_p(Sw)) of
                                                                true ->
                                                                    case al_truthy(xar_t18b_test_clean_p(Kt)) of
                                                                        true ->
                                                                            case al_truthy(xar_has_all(Py, "d: Source", "class Source[S](Tagged[S], Protocol):", "make_fixed(10)")) of
                                                                                true ->
                                                                                    case al_truthy(xar_has_all(Js, "Source_fixed.readVal(__d, k)", "d.readVal(k)", "d.tagId()")) of
                                                                                        true ->
                                                                                            case al_truthy(xar_has_all(
                                                                                                Ts,
                                                                                                "export interface SourceDyn",
                                                                                                "export interface SeqDyn<Elem = unknown>",
                                                                                                "d: SourceDyn",
                                                                                                "d: SeqDyn<bigint>"
                                                                                            )) of
                                                                                                true ->
                                                                                                    case al_truthy(xar_has_all(
                                                                                                        Rs,
                                                                                                        "Box<dyn Source>",
                                                                                                        "Box::new(make_fixed(10)) as Box<dyn Source>",
                                                                                                        "Box<dyn Seq<Elem = i64>>",
                                                                                                        "fn read_val(&self, k: i64) -> i64"
                                                                                                    )) of
                                                                                                        true ->
                                                                                                            case al_truthy(xar_has_all(
                                                                                                                Go,
                                                                                                                "type Source interface {",
                                                                                                                "type SeqDyn[Elem any] interface {",
                                                                                                                "Source(makeFixed(10))",
                                                                                                                "d.readVal(k)"
                                                                                                            )) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xar_has_all(
                                                                                                                        Erl,
                                                                                                                        "{dyn, atom(), any()}",
                                                                                                                        "{dyn, source_fixed,",
                                                                                                                        "{dyn, source_bias,",
                                                                                                                        "al_dyn_source_read_val("
                                                                                                                    )) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xar_has_all(
                                                                                                                                Cpp,
                                                                                                                                "struct SourceDyn {",
                                                                                                                                "std::shared_ptr<SourceDyn>",
                                                                                                                                "make_source_dyn(",
                                                                                                                                "d->read_val(k)",
                                                                                                                                "std::shared_ptr<SeqDyn<int64_t>>"
                                                                                                                            )) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xar_has_all(
                                                                                                                                        Sw,
                                                                                                                                        "protocol Source: Tagged {",
                                                                                                                                        "any Source",
                                                                                                                                        "as any Source",
                                                                                                                                        "any Seq<Int64>",
                                                                                                                                        "d.readVal(k)"
                                                                                                                                    )) of
                                                                                                                                        true ->
                                                                                                                                            xar_has_all(
                                                                                                                                                Kt,
                                                                                                                                                "interface Source : Tagged {",
                                                                                                                                                "d: Source",
                                                                                                                                                "as Source",
                                                                                                                                                "d: Seq<Long>",
                                                                                                                                                "d.readVal(k)"
                                                                                                                                            );
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Self-test: `dyn` existentials (unary, supertraits, defaults, assoc types) across all 10 targets + live execution.
% local
% !caps: (!io !fs !exec)
% -spec xar_t18b_test_dyn_run(any()) -> boolean().
xar_t18b_test_dyn_run(Td) ->
    Src = xar_t18b_test_dyn_src(),
    Py = xar_t15_test_render(Src, "py"),
    Js = xar_t15_test_render(Src, "js"),
    Ts = xar_t15_test_render(Src, "ts"),
    Rs = xar_t15_test_render(Src, "rust"),
    Go = xar_t15_test_render(Src, "go"),
    Erl = xar_t15_test_render(Src, "erl"),
    Cpp = xar_t15_test_render(Src, "cpp"),
    Sw = xar_t15_test_render(Src, "swift"),
    Kt = xar_t15_test_render(Src, "kotlin"),
    WantAll = "380|18",
    PyShim = ("make_fixed = Fixed; fixed_val = lambda x: x.val\n" ++ "make_bias = Bias; bias_bias = lambda x: x.bias\n" ++ "make_boxed = Boxed; boxed_n = lambda x: x.n\n" ++ "print(f\"{run_dyn()}|{run_vec()}\")"),
    JsShim = ("const makeFixed=(val)=>new Fixed(val), fixedVal=x=>x.val;\n" ++ "const makeBias=(bias)=>new Bias(bias), biasBias=x=>x.bias;\n" ++ "const makeBoxed=(n)=>new Boxed(n), boxedN=x=>x.n;\n" ++ "console.log(String(runDyn()) + '|' + String(runVec()));"),
    TsShim = ("const makeFixed=(val:bigint):Fixed=>({val}), fixedVal=(x:Fixed)=>x.val;\n" ++ "const makeBias=(bias:bigint):Bias=>({bias}), biasBias=(x:Bias)=>x.bias;\n" ++ "const makeBoxed=(n:bigint):Boxed=>({n}), boxedN=(x:Boxed)=>x.n;\n" ++ "console.log(String(runDyn()) + '|' + String(runVec()));"),
    RsTail = ("fn fixed_val(x: Fixed) -> i64 { x.val }\n" ++ "fn bias_bias(x: Bias) -> i64 { x.bias }\n" ++ "fn boxed_n(x: Boxed) -> i64 { x.n }\n" ++ "fn main() { println!(\"{}|{}\", run_dyn(), run_vec()); }\n"),
    GoWithAcc = (Go ++ "\nfunc fixedVal(x Fixed) int64 { return x.Val }\n" ++ "func biasBias(x Bias) int64 { return x.Bias }\n" ++ "func boxedN(x Boxed) int64 { return x.N }\n"),
    CppTail = "#include <iostream>\nint main() { std::cout << run_dyn() << \"|\" << run_vec() << \"\\n\"; return 0; }\n",
    OkPy = xar_st_run_py(Td, "t18b-dyn-py", Py, PyShim, WantAll),
    OkJs = xar_st_run_js(Td, "t18b-dyn-js", Js, JsShim, WantAll),
    OkTs = xar_st_run_ts(Td, "t18b-dyn-ts", Ts, TsShim, WantAll),
    OkErl = xar_st_run_erl(Td, "t18b-dyn-erl", Erl, "{alien_mod:run_dyn(), alien_mod:run_vec()}", "{380,18}"),
    OkRs = xar_t18b_test_run_rust(Td, "t18b_dyn_rs", Rs, RsTail, WantAll),
    OkGo = xar_t15_test_run_go(
        Td,
        "t18bdyn",
        GoWithAcc,
        "fmt.Printf(\"%d|%d\\n\", runDyn(), runVec())",
        WantAll
    ),
    OkCpp = xar_st_run_cpp_one(Td, "t18b_dyn_cpp", Cpp, CppTail, WantAll),
    OkTsc = xar_t18b_test_check_tsc(Td, "t18b_dyn", Ts),
    OkSk = xar_t18b_test_check_sk(Td, "t18b_dyn", Src, Sw, Kt),
    Txt = xar_t18b_test_dyn_text_ok(Py, Js, Ts, Rs, Go, Erl, Cpp, Sw, Kt),
    Cmp = xar_t18b_test_check_compact(
        Src,
        [
            "(dyn (Source !fs))",
            "(pack-dyn (Source !fs)",
            "(dyn (Seq !io (= (Elem) i64)))",
            "(pack-dyn (Seq !io (= (Elem) i64))"
        ],
        [
            "(dyn (source !fs))",
            "(pack-dyn (source !fs)",
            "(dyn (seq !io (= (elem) i64)))",
            "(pack-dyn (seq !io (= (elem) i64))"
        ]
    ),
    Ok = case al_truthy(OkPy) of
        true ->
            case al_truthy(OkJs) of
                true ->
                    case al_truthy(OkTs) of
                        true ->
                            case al_truthy(OkErl) of
                                true ->
                                    case al_truthy(OkRs) of
                                        true ->
                                            case al_truthy(OkGo) of
                                                true ->
                                                    case al_truthy(OkCpp) of
                                                        true ->
                                                            case al_truthy(OkTsc) of
                                                                true ->
                                                                    case al_truthy(OkSk) of
                                                                        true ->
                                                                            case al_truthy(Txt) of true -> Cmp; false -> nil end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t18b-dyn-existentials",
        Ok,
        case al_truthy(Ok) of
            true -> "dyn existentials (unary/supertraits/defaults/assoc types) across all 10 targets + live py/js/ts/erl/rs/go/cpp ok";
            false ->
                xar_st_m_flags(
                    ("py")(OkPy),
                    ("js")(OkJs),
                    ("ts")(OkTs),
                    ("erl")(OkErl),
                    ("rs")(OkRs),
                    ("go")(OkGo),
                    ("cpp")(OkCpp),
                    ("tsc")(OkTsc),
                    ("sk")(OkSk),
                    ("txt")(Txt),
                    ("cmp")(Cmp)
                )
        end
    ).

%% Assert that rendering `src` fails closed with an error containing `needle` for every language in `langs`.
% local
% !caps: !try
% -spec xar_t18b_test_raises_all(string(), any(), string()) -> boolean().
xar_t18b_test_raises_all(Src, Langs, Needle) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            {values, Ok, Msg} = xar_t15_test_try_render(Src, al_car(Langs)),
            case ((not al_truthy(Ok)) andalso al_truthy(xar_str_contains_p(Msg, Needle))) of
                true -> xar_t18b_test_raises_all(Src, al_cdr(Langs), Needle);
                false -> nil
            end
    end.

%% Self-test: fail-closed diagnostics for non-object-safe traits, unbound assoc types, `!dyn`, and unlowerable `pack-dyn`.
% local
% !caps: (!io !try)
% -spec xar_t18b_test_diag_run() -> boolean().
xar_t18b_test_diag_run() ->
    All9 = ["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"],
    O1Src = "(trait (Conv a b) (conv ((x a)) -> b))\n(def f ((d (dyn Conv))) -> i64 0)\n",
    O2Src = "(trait (BadRecv s) (m ((k i64) (x s)) -> i64))\n(def f ((d (dyn BadRecv))) -> i64 0)\n",
    O3Src = "(trait (Store s !e) (put-s ((x s) (k str)) -> s !e))\n(def f ((d (dyn (Store !io)))) -> i64 0)\n",
    AssocSrc = "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f ((d (dyn Seq))) -> i64 0)\n",
    BdynSrc = "(trait (Src s !e) (rd ((x s)) -> i64 !e))\n(def f ((d (dyn (Src !dyn)))) -> i64 0)\n",
    UnkPackSrc = "(trait (Seq s) (:type Elem) (hd ((x s)) -> (Elem s)))\n(def f (x) -> (dyn (Seq (= (Elem) i64))) (pack-dyn (Seq (= (Elem) i64)) x))\n",
    PimplSrc = "(trait (Conv a b !e) (conv ((x a)) -> b !e))\n(impl (a b !e :where (Conv a b !e)) (Conv (list a) (list b) !e) (def conv ((x (list a))) -> (list b) !e x))\n",
    GoDepSrc = "(struct (Wrap s) (inner s))\n(trait (Put s !e) (put-v ((x s) (k i64)) -> s !e))\n(impl (s !e :where (Put s !e)) (Put (Wrap s) !e) (def put-v ((x (Wrap s)) (k i64)) -> (Wrap s) !e x))\n",
    GoPatternSrc = "(struct (Wrap s) (inner s))\n(trait (Read s !e) (rd ((x s)) -> i64 !e))\n(impl (s !e :where (Read s !e)) (Read (Wrap (list s)) !e) (def rd ((x (Wrap (list s)))) -> i64 !e 0))\n",
    OkO1 = xar_t18b_test_raises_all(O1Src, All9, "not object safe"),
    OkO2 = xar_t18b_test_raises_all(O2Src, All9, "not object safe"),
    OkO3 = xar_t18b_test_raises_all(O3Src, All9, "not object safe"),
    OkO3Cmp = begin
        {values, Ok, _O} = xar_t15_test_try_render(O3Src, "compact"),
        Ok
    end,
    OkAssoc = xar_t18b_test_raises_all(AssocSrc, All9, "must bind associated type"),
    OkBdyn = xar_t18b_test_raises_all(BdynSrc, All9, "!dyn is not a valid effect argument"),
    OkUnk = xar_t18b_test_raises_all(
        UnkPackSrc,
        ["py", "js", "ts", "go", "erl"],
        "requires a statically known receiver type"
    ),
    OkPimpl = xar_t18b_test_raises_all(PimplSrc, All9, "non-unary :where constraint"),
    OkGodep = case al_truthy(xar_t18b_test_raises_all(GoDepSrc, ["go"], "parameterized generic struct impl")) of
        true ->
            xar_t18b_test_raises_all(GoPatternSrc, ["go"], "parameterized generic struct impl");
        false -> nil
    end,
    Ok_1 = case al_truthy(OkO1) of
        true ->
            case al_truthy(OkO2) of
                true ->
                    case al_truthy(OkO3) of
                        true ->
                            case al_truthy(OkO3Cmp) of
                                true ->
                                    case al_truthy(OkAssoc) of
                                        true ->
                                            case al_truthy(OkBdyn) of
                                                true ->
                                                    case al_truthy(OkUnk) of
                                                        true ->
                                                            case al_truthy(OkPimpl) of true -> OkGodep; false -> nil end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "t18b-diagnostics",
        Ok_1,
        case al_truthy(Ok_1) of
            true -> "object safety (O1/O2/O3, compact kept), unbound assoc, !dyn, untyped assoc pack-dyn, non-unary impl :where, and Go generic-struct Self-returning impl fail closed";
            false ->
                xar_st_m_flags(
                    ("o1")(OkO1),
                    ("o2")(OkO2),
                    ("o3")(OkO3),
                    ("o3-cmp")(OkO3Cmp),
                    ("assoc")(OkAssoc),
                    ("bdyn")(OkBdyn),
                    ("unk")(OkUnk),
                    ("pimpl")(OkPimpl),
                    ("godep")(OkGodep)
                )
        end
    ).

%% Run all Wave-T18B renderer self-tests.
% !caps: (!io !fs !exec !try)
% -spec xar_t18b_test_run(any()) -> boolean().
xar_t18b_test_run(Td) ->
    Ok1 = xar_t18b_test_eff_run(Td),
    Ok2 = xar_t18b_test_dyn_run(Td),
    Ok3 = xar_t18b_test_diag_run(),
    case al_truthy(Ok1) of
        true ->
            case al_truthy(Ok2) of true -> Ok3; false -> nil end;
        false -> nil
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

