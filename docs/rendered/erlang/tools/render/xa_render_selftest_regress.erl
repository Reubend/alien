% [Alien pure view (erlang) | 82 fns, 0 structs | 36 effectful]
% effects: sys-exec=14
-module(alien_mod).
-export([xar_st_wave2_typing/1, xar_st_sol_1_shebang_eof/1, xar_st_neon_n23_n24_n25/1, xar_st_t7_types_all_langs/1, xar_st_max_line_len_loop/4, xar_st_readable_multiline/1, xar_st_r17_improper_case_ok/2, xar_st_check_erl_str/2, xar_st_neon_r1_r9/1, xar_st_run_erl/5, xar_st_repeat_a/2, xar_st_neon_r10_r17/1, xar_st_neon_r1_r17/1, xar_st_repeat_byte/3, xar_st_neon_adv_h1_h6/1, xar_st_neon_adv_m1_l2/1, xar_st_neon_adv_extra/1, xar_st_neon_adv_12/1, xar_st_render_all7/2, xar_st_validate_all7/4, xar_st_w8_slash_adt_ok/1, xar_st_w8_slash_mod_ok/2, xar_st_w8_ctor_mangle/1, xar_st_w8_bug_render/1, xar_st_t9a_src/0, xar_st_t9a_rs_src/0, xar_st_t9a_rs_shim/0, xar_st_t9a_py_tail/0, xar_st_t9a_js_tail/0, xar_st_t9a_py_ok/1, xar_st_t9a_js_ok/1, xar_st_t9a_ts_ok/1, xar_st_t9a_rs_ok/1, xar_st_t9a_go_ok/1, xar_st_t9a_erl_ok/1, xar_st_t9a_cpp_extra_src/0, xar_st_t9a_cpp_ok/2, xar_st_t9a_cmp_ok/2, xar_st_t9a_types_all_langs/1, xar_st_cpp_check_one/3, xar_st_cpp/1, xar_st_t9a_fix_src/0, xar_st_t9a_fix_rs_src/0, xar_st_t9a_fix_or_src/0, xar_st_t9a_fix_py_tail/0, xar_st_t9a_fix_js_tail/0, xar_st_t9a_fix_py_ok/1, xar_st_t9a_fix_js_ok/1, xar_st_t9a_fix_ts_ok/1, xar_st_t9a_fix_rs_ok/2, xar_st_t9a_fix_go_ok/1, xar_st_t9a_fix_erl_ok/1, xar_st_t9a_fix_cpp_ok/1, xar_st_t9a_fixes/1, xar_st_cpp_nest_acc/2, xar_st_cpp_regress/1, xar_st_audit_len_nan/1, xar_st_render_esc_inject/1, xar_st_render_malformed/0, xar_st_t9b_src/0]).

%% Wave 2 typing parity: explicit fn type params, type aliases (concrete/generic/module-scoped/phantom),
%% and checked `(fn () R)` / `(fn (A B) R)` across all 7 targets with live python3, node, gofmt, and erlc.
% !caps: (!io !fs !exec)
xar_st_wave2_typing(Td) ->
    Src = (";; Integer score alias.\n" ++ "(type Score i64)\n" ++ ";; String-to-i64 environment map.\n" ++ "(type Env (map str i64))\n" ++ "(type (Table v) (map str v))\n" ++ "(type Thunk (fn () i64))\n" ++ "(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n" ++ "(type (Phantom v) i64)\n" ++ ";; Swap the two elements of a pair.\n" ++ "(def (swap a b) ((p (pair a b))) -> (pair b a)\n" ++ "  (cons (cdr p) (car p)))\n" ++ "(def- (id t) ((x t)) -> t\n" ++ "  (let (((y t) x)) y))\n" ++ "(defun (apply-fn a b) ((f (fn (a) b)) (x a)) -> b\n" ++ "  (f x))\n" ++ "(defun-local (const-fn a b) ((x a) (y b)) -> a\n" ++ "  x)\n" ++ "(def run-thunk ((f (fn () i64))) -> Score\n" ++ "  (f))\n" ++ "(def combine2 ((f (fn (i64 str) bool)) (n i64) (s str)) -> bool\n" ++ "  (f n s))\n" ++ "(def (map-head a b) ((xs (list a)) (f (fn (a) b))) -> (list b)\n" ++ "  (list (f (car xs))))\n" ++ "(def lookup-score ((e Env) (k str)) -> Score\n" ++ "  (map-get-or e k 0))\n" ++ "(def pvec-erl-ops ((p (pvec i64))) -> i64\n" ++ "  (if (pvecp p) (+ (pvec-len p) (pvec-ref p 0)) 0))\n" ++ "(module PolyMod\n" ++ "  (export mswap mid BoxTable)\n" ++ "  (type (BoxTable v) (map str v))\n" ++ "  ;; Module-scoped generic swap.\n" ++ "  (def (mswap a b) ((p (pair a b))) -> (pair b a)\n" ++ "    (cons (cdr p) (car p)))\n" ++ "  (def (mid a) ((x a)) -> a x))\n" ++ "(def use-mod ()\n" ++ "  (list (apply-fn (lambda (n) (+ n 1)) 41)\n" ++ "        (const-fn 7 \"ok\")\n" ++ "        (run-thunk (lambda () 99))\n" ++ "        (id 5)\n" ++ "        (PolyMod/mid 20)))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("wave2-typing-all-langs", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render_src(
                Src,
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust"), go_out(':go'), erl_out("erl"), cmp_src(':cmp-src'), cmp_ast(':cmp')),
                xar_with_py_js_check(
                    Td,
                    "w2ty",
                    py,
                    js,
                    'py-syn-ok',
                    'py-syn-err',
                    'js-syn-ok',
                    'js-syn-err',
                    xar_st_m_with_val(
                        Td,
                        (go_fmt_ok('go-fmt-err', "w2_typing.go", 'go-out', "go"))(erlc_ok('erlc-err', "alien_mod.erl", 'erl-out', "erl")),
                        begin
                            Pyb = xar_which_cached("python3", Td),
                            Nodeb = xar_which_cached("node", Td),
                            PyWant = "[42, 7, 99, 5, 20]",
                            JsWant = "42,7,99,5,20",
                            {values, PyRun, PyDet} = xar_exec_expect(
                                "python3",
                                Pyb,
                                [Pyb, "-"],
                                (py ++ "\nprint(use_mod())\n"),
                                PyWant,
                                "wave2-typing python",
                                (Td ++ "/x")
                            ),
                            {values, JsRun, JsDet} = xar_exec_expect(
                                "node",
                                Nodeb,
                                [Nodeb, "-"],
                                (js ++ "\nconsole.log(useMod().map(String).join(','));\n"),
                                JsWant,
                                "wave2-typing node",
                                (Td ++ "/x")
                            ),
                            PyChk = xar_has_all(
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
                                "polymod__mid("
                            ),
                            JsChk = xar_has_all(
                                js,
                                "/** @typedef {bigint} Score */",
                                "/** @typedef {ReadonlyMap<string, bigint>} Env */",
                                "/** @template V @typedef {ReadonlyMap<string, V>} Table */",
                                "/** @template A, B @param {[A, B]} p @returns {[B, A]} */\nfunction swap(p)",
                                "/** @template T @param {T} x @returns {T} */\nfunction id(x)",
                                "/** @template V @typedef {ReadonlyMap<string, V>} Polymod__BoxTable */",
                                "/** @template A, B @param {[A, B]} p @returns {[B, A]} */\nfunction polymod__mswap(p)"
                            ),
                            TsChk = xar_has_all(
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
                                "export function mswap<A, B>(p: [A, B]): [B, A]"
                            ),
                            RsChk = xar_has_all(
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
                                "pub fn mswap<A, B>(p: (A, B)) -> (B, A)"
                            ),
                            GoChk = xar_has_all(
                                'go-out',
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
                                "func polymod__mswap[A any, B any](p struct{ Head A; Tail B }) struct{ Head B; Tail A }"
                            ),
                            ErlChk = xar_has_all(
                                'erl-out',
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
                                "al_at(P, 0)"
                            ),
                            CmpSrcOk = case (not al_null(al_car(xar_parse_lisp('cmp-src')))) of
                                true ->
                                    xar_st_m_chk(
                                        'cmp-src',
                                        a__has(
                                            "(type Score i64)",
                                            "(type Env (map str i64))",
                                            "(type (Table v) (map str v))",
                                            "(type Thunk (fn () i64))",
                                            "(def (swap a b) ((p (pair a b))) -> (pair b a)",
                                            "(def- (id t) ((x t)) -> t",
                                            "(def (apply-fn a b) ((f (fn (a) b)) (x a)) -> b",
                                            "(def- (const-fn a b) ((x a) (y b)) -> a"
                                        ),
                                        a__no("(defun ", "(defun-local ")
                                    );
                                false -> nil
                            end,
                            CmpAstOk = case (not al_null(al_car(xar_parse_lisp('cmp-ast')))) of
                                true ->
                                    xar_st_m_chk(
                                        'cmp-ast',
                                        a__has(
                                            "(type score i64)",
                                            "(type env (map str i64))",
                                            "(type (table v) (map str v))",
                                            "(type thunk (fn () i64))",
                                            "(def (swap a b)",
                                            "(def- (id t)",
                                            "(def (apply-fn a b)",
                                            "(def- (const-fn a b)"
                                        ),
                                        a__no("(fn nil ", "(defun ", "(defun-local ")
                                    );
                                false -> nil
                            end,
                            Ok = case al_truthy('py-syn-ok') of
                                true ->
                                    case al_truthy('js-syn-ok') of
                                        true ->
                                            case al_truthy('go-fmt-ok') of
                                                true ->
                                                    case al_truthy('erlc-ok') of
                                                        true ->
                                                            case al_truthy(PyRun) of
                                                                true ->
                                                                    case al_truthy(JsRun) of
                                                                        true ->
                                                                            case al_truthy(PyChk) of
                                                                                true ->
                                                                                    case al_truthy(JsChk) of
                                                                                        true ->
                                                                                            case al_truthy(TsChk) of
                                                                                                true ->
                                                                                                    case al_truthy(RsChk) of
                                                                                                        true ->
                                                                                                            case al_truthy(GoChk) of
                                                                                                                true ->
                                                                                                                    case al_truthy(ErlChk) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(CmpSrcOk) of true -> CmpAstOk; false -> nil end;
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
                            end,
                            {values, EdgeOk, EdgeErr} = xar_st_wave2_edge_checks(Td),
                            AllOk = case al_truthy(Ok) of true -> EdgeOk; false -> nil end,
                            xar_st_report(
                                "wave2-typing-all-langs",
                                AllOk,
                                case al_truthy(AllOk) of
                                    true -> ("fn type params, type aliases (concrete/generic/module/phantom/nested/edge), (fn () R)/(fn (A B) R) across py/js/ts/rust/go/erl/compact + python3/node/gofmt/erlc ok" ++ xar_live_skip_note(PyDet, JsDet));
                                    false ->
                                        (xar_st_m_okstrs(
                                    ("py_syn")('py-syn-ok', 'py-syn-err'),
                                    ("js_syn")('js-syn-ok', 'js-syn-err'),
                                    ("gofmt")('go-fmt-ok', 'go-fmt-err'),
                                    ("erlc")('erlc-ok', 'erlc-err')
                                ) ++ " py_run=" ++ case al_truthy(PyRun) of
                                    true -> "t";
                                    false -> ("nil:" ++ PyDet)
                                end ++ " js_run=" ++ case al_truthy(JsRun) of
                                    true -> "t";
                                    false -> ("nil:" ++ JsDet)
                                end ++ xar_st_m_flags(
                                    ("py")(PyChk),
                                    ("js")(JsChk),
                                    ("ts")(TsChk),
                                    ("rs")(RsChk),
                                    ("go")(GoChk),
                                    ("erl")(ErlChk),
                                    ("cmp_src")(CmpSrcOk),
                                    ("cmp_ast")(CmpAstOk)
                                ) ++ " " ++ EdgeErr)
                                end
                            )
                        end
                    )
                )
            )
    end.

%% Sol-1 + Rev-H1: CLI compact stdout must preserve EOF-only `#!` (exact bytes 23 21) on pipe, file, compound redirect, unlinked fd (0 files created), and socketpair.
% !caps: (!io !fs !exec !try)
xar_st_sol_1_shebang_eof(Td) ->
    SelfR = al_try(fun() -> sys_readlink("/proc/self/exe") end),
    SelfExe = case ((al_at(SelfR, 0) =:= ok) andalso
        is_list(al_at(SelfR, 1)) andalso
        (al_len(al_at(SelfR, 1)) > 0)) of
        true -> al_at(SelfR, 1);
        false -> al_car(sys_argv())
    end,
    FSb = xar_path_join(Td, "shebang.aln"),
    FOut = xar_path_join(Td, "out.bin"),
    FCmp = xar_path_join(Td, "cmp.bin"),
    UDir = xar_path_join(Td, "u"),
    _W = write_file(FSb, "#!"),
    _Mu = sys_mkdir(UDir),
    RPipe = sys_exec([SelfExe, "--lang", "compact", "--file", FSb], ""),
    RFile = sys_exec(
        ["/bin/sh", "-c", "\"$1\" --lang compact --file \"$2\" > \"$3\"", "_", SelfExe, FSb, FOut],
        ""
    ),
    FileBytes = case (al_car(RFile) =:= 0) of
        true -> read_file(FOut);
        false -> ""
    end,
    RCmp = sys_exec(
        [
            "/bin/sh",
            "-c",
            "(\"$1\" --lang compact --file \"$2\"; printf 'AFTER\\n') > \"$3\"",
            "_",
            SelfExe,
            FSb,
            FCmp
        ],
        ""
    ),
    CmpBytes = case (al_car(RCmp) =:= 0) of
        true -> read_file(FCmp);
        false -> ""
    end,
    RUnlk = sys_exec(
        [
            "/bin/sh",
            "-c",
            "exec 3<>\"$3/t\"; rm -f -- \"$3/t\"; \"$1\" --lang compact --file \"$2\" >&3 || exit 1; cat /proc/self/fd/3; exec 3>&-",
            "_",
            SelfExe,
            FSb,
            UDir
        ],
        ""
    ),
    UEntries = sys_readdir(UDir),
    RSock = sys_exec(
        [
            "/bin/sh",
            "-c",
            "if command -v python3 >/dev/null 2>&1; then python3 -c 'import socket,subprocess,sys; a,b=socket.socketpair(); subprocess.run([sys.argv[1],\"--lang\",\"compact\",\"--file\",sys.argv[2]],stdout=b,check=True); b.close(); data=a.recv(64); a.close(); sys.exit(0 if data==b\"#!\" else 1)' \"$1\" \"$2\"; else exit 0; fi",
            "_",
            SelfExe,
            FSb
        ],
        ""
    ),
    Ok = ((al_car(RPipe) =:= 0) andalso
        (al_car(al_cdr(RPipe)) =:= "#!") andalso
        (al_car(RFile) =:= 0) andalso
        (FileBytes =:= "#!") andalso
        (al_car(RCmp) =:= 0) andalso
        (CmpBytes =:= "#!AFTER\n") andalso
        (al_car(RUnlk) =:= 0) andalso
        (al_car(al_cdr(RUnlk)) =:= "#!") andalso
        (UEntries =:= nil orelse UEntries =:= []) andalso
        (al_car(RSock) =:= 0)),
    xar_st_report(
        "sol-1-shebang-eof-stdout",
        Ok,
        case al_truthy(Ok) of
            true -> "compact CLI stdout preserves exact EOF-only #! bytes (23 21) on pipe, file, compound redirect, unlinked fd, and socketpair";
            false -> ("pipe=" ++ format_sexp(al_car(al_cdr(RPipe))) ++ " file=" ++ format_sexp(FileBytes) ++ " cmp=" ++ format_sexp(CmpBytes) ++ " unlk=" ++ format_sexp(al_car(al_cdr(RUnlk))) ++ " u-ent=" ++ format_sexp(UEntries) ++ " sock-rc=" ++ al_str(al_car(RSock)))
        end
    ).

%% Regression check for N-23 (`defmacro` in Py/JS/TS/Rust), N-24 (TS hoisted ES `import` outside
%% `export namespace` with docblock preservation & dedup), and N-25 (Rust typed `let`/`let*` of `fn`).
% !caps: (!io !fs !exec !try)
xar_st_neon_n23_n24_n25(Td) ->
    SrcMac = (";; Top-level addition macro.\n" ++ "(defmacro add-mac (a b) `(+ ,a ,b))\n" ++ ";; Module with macros.\n" ++ "(module m_mac\n" ++ "  (import result)\n" ++ "  (export try-it when-mac)\n" ++ "  ;; Captures thunk error.\n" ++ "  (defmacro try-it (thunk) `(from-try (xa-try ,thunk)))\n" ++ "  ;; Conditional sequence macro.\n" ++ "  (defmacro when-mac (c &rest body)\n" ++ "    (cond\n" ++ "      ((null body) `(if ,c nil nil))\n" ++ "      (t `(if ,c (progn ,@body) nil)))))\n"),
    SrcMacRs = (";; Typed top-level macro.\n" ++ "(defmacro id-num ((x i64)) -> i64 x)\n" ++ "(module m_typed\n" ++ "  ;; Typed module macro.\n" ++ "  (defmacro inc-num ((x i64)) -> i64 (+ x 1)))\n"),
    SrcTs = (";; First module doc.\n" ++ "(module mod_a\n" ++ "  (import result)\n" ++ "  (import str :as s)\n" ++ "  (import path :only (join))\n" ++ "  ;; Child doc after imports.\n" ++ "  (def fa ((x str)) -> str (join (s/trim x) \"a\")))\n" ++ ";; Second module doc.\n" ++ "(module mod_b\n" ++ "  (import str :as s)\n" ++ "  (module inner_b\n" ++ "    (import json :as j)\n" ++ "    (def fb ((x str)) -> str (j/encode (s/trim x)))))\n"),
    SrcRsLet = ("(def fa ((g (fn (i64) i64))) -> (fn (i64) i64)\n" ++ "  (let (((h (fn (i64) i64)) g)) h))\n" ++ "(def fb ((g (fn (i64) i64))) -> (fn (i64) i64)\n" ++ "  (let* (((h (fn (i64) i64)) g) ((k (fn (i64) i64)) h)) k))\n" ++ "(def fc () -> i64\n" ++ "  (let (((h (fn (i64) i64)) (lambda (x) (+ x 1)))) (funcall h 41)))\n" ++ "(def fc-ret () -> (fn (i64) i64)\n" ++ "  (let* (((h (fn (i64) i64)) (lambda (x) (+ x 1)))) h))\n" ++ "(def fc-cap ((a i64)) -> i64\n" ++ "  (par-let (((h (fn (i64) i64)) (lambda (x) (+ x a)))) (funcall h 41)))\n" ++ "(type F1 (fn (i64) i64))\n" ++ "(def fc-ho ((cb F1)) -> i64\n" ++ "  (let (((h (fn ((fn (i64) i64) i64) i64)) (lambda (g x) (funcall g x))))\n" ++ "    (funcall h cb 41)))\n" ++ "(def fd1 ((xs (vec (fn (i64) i64)))) -> (vec (fn (i64) i64))\n" ++ "  (let (((ys (vec (fn (i64) i64))) xs)) ys))\n" ++ "(def fd2 ((xs (list (fn (i64) i64)))) -> (list (fn (i64) i64))\n" ++ "  (let* (((ys (list (fn (i64) i64))) xs)) ys))\n" ++ "(def fd3 ((p (pair (fn (i64) i64) i64))) -> (pair (fn (i64) i64) i64)\n" ++ "  (let* (((q (pair (fn (i64) i64) i64)) p)) q))\n"),
    PMac = xar_parse_lisp(SrcMac),
    PMrs = xar_parse_lisp(SrcMacRs),
    PTs = xar_parse_lisp(SrcTs),
    PLet = xar_parse_lisp(SrcRsLet),
    case (al_null(al_car(PMac)) orelse
        al_null(al_car(PMrs)) orelse
        al_null(al_car(PTs)) orelse
        al_null(al_car(PLet))) of
        true -> xar_st_report("neon-n23-n24-n25", nil, "parse failure in regression test sources");
        false ->
            xar_st_m_render_src(
                SrcMac,
                al_cdr(PMac),
                (m_py("py"))(m_js("js"), m_ts("ts"), m_rs("rust")),
                begin
                    MrsOut = xar_st_m_rs(SrcMacRs, al_cdr(PMrs), "rust", nil),
                    TsOut = xar_st_m_rs(SrcTs, al_cdr(PTs), "ts", nil),
                    LetRs = xar_st_m_rs(SrcRsLet, al_cdr(PLet), "rust", nil),
                    xar_with_py_js_check(
                        Td,
                        "n23m",
                        'm-py',
                        'm-js',
                        'py-ok',
                        'py-err',
                        'js-ok',
                        'js-err',
                        xar_st_m_with_val(
                            Td,
                            (mts_ok('mts-err', "n23_mac.ts", 'm-ts', "ts"))(ts_ok('ts-err', "n24_hoist.ts", TsOut, "ts"), mrs_ok('mrs-err', "n23_typed_mac.rs", MrsOut, "rust"), lrs_ok('lrs-err', "n25_let_fn.rs", LetRs, "rust")),
                            begin
                                N23Chk = case (not al_truthy(xar_str_contains_p('m-py', "defmacro("))) of
                                    true ->
                                        case (not al_truthy(xar_str_contains_p('m-js', "defmacro("))) of
                                            true ->
                                                case (not al_truthy(xar_str_contains_p('m-ts', "defmacro("))) of
                                                    true ->
                                                        case (not al_truthy(xar_str_contains_p('m-rs', "defmacro("))) of
                                                            true ->
                                                                case al_truthy(xar_has_all(
                                                                    'm-py',
                                                                    "# Top-level addition macro.\n# macro\ndef add_mac(a, b):",
                                                                    "# macro\ndef m_mac__try_it(thunk):",
                                                                    "# macro\ndef m_mac__when_mac(c, *body):"
                                                                )) of
                                                                    true ->
                                                                        case al_truthy(xar_has_all(
                                                                            'm-js',
                                                                            "/** Top-level addition macro. */\n// macro\nfunction addMac(a, b)",
                                                                            "// macro\nfunction m_mac__whenMac(c, ...body)"
                                                                        )) of
                                                                            true ->
                                                                                case al_truthy(xar_has_all(
                                                                                    'm-ts',
                                                                                    "import * as result from \"./result\";",
                                                                                    "// macro\nexport function addMac(a: unknown, b: unknown): unknown",
                                                                                    "  // macro\n  export function whenMac(c: unknown, ...body: readonly unknown[]): unknown"
                                                                                )) of
                                                                                    true ->
                                                                                        xar_has_all(
                                                                                            'm-rs',
                                                                                            "/// Top-level addition macro.\n// macro\npub fn add_mac(a: Val, b: Val) -> Val",
                                                                                            "    /// Captures thunk error.\n    // macro\n    pub fn try_it(thunk: Val) -> Val",
                                                                                            "    // macro\n    pub fn when_mac(c: Val, body: Val) -> Val"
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
                                end,
                                ImpSPos = string_find(TsOut, "import * as s from \"./str\";", 0),
                                ImpSDup = case (ImpSPos < 0) of
                                    true -> -1;
                                    false -> string_find(TsOut, "import * as s from \"./str\";", al_wrap((ImpSPos + 1)))
                                end,
                                NsAPos = string_find(TsOut, "/** First module doc. */\nexport namespace mod_a", 0),
                                ImpJPos = string_find(TsOut, "import * as j from \"./json\";", 0),
                                NsBPos = string_find(TsOut, "/** Second module doc. */\nexport namespace mod_b", 0),
                                N24Chk = case (ImpSPos >= 0) of
                                    true ->
                                        case (ImpSDup < 0) of
                                            true ->
                                                case (NsAPos >= 0) of
                                                    true ->
                                                        case (ImpSPos < NsAPos) of
                                                            true ->
                                                                case (ImpJPos >= 0) of
                                                                    true ->
                                                                        case (NsBPos >= 0) of
                                                                            true ->
                                                                                case (ImpJPos < NsBPos) of
                                                                                    true ->
                                                                                        xar_st_m_chk(
                                                                                            TsOut,
                                                                                            a__has(
                                                                                                "import * as result from \"./result\";",
                                                                                                "import { join } from \"./path\";",
                                                                                                "  /** Child doc after imports. */\n  export function fa("
                                                                                            ),
                                                                                            a__no("  import ")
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
                                end,
                                N25Chk = xar_st_m_chk(
                                    LetRs,
                                    a__has(
                                        "let h = g;",
                                        "let k = h;",
                                        "let h = (|x: i64| -> i64 {",
                                        "let ys: Vec<Box<dyn Fn(i64) -> i64>> = xs;",
                                        "let q: (Box<dyn Fn(i64) -> i64>, i64) = p;"
                                    ),
                                    a__no("let h: impl Fn", "let k: impl Fn")
                                ),
                                Ok = case al_truthy('py-ok') of
                                    true ->
                                        case al_truthy('js-ok') of
                                            true ->
                                                case al_truthy('mts-ok') of
                                                    true ->
                                                        case al_truthy('ts-ok') of
                                                            true ->
                                                                case al_truthy('mrs-ok') of
                                                                    true ->
                                                                        case al_truthy('lrs-ok') of
                                                                            true ->
                                                                                case al_truthy(N23Chk) of
                                                                                    true ->
                                                                                        case al_truthy(N24Chk) of true -> N25Chk; false -> nil end;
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
                                    "neon-n23-n24-n25",
                                    Ok,
                                    case al_truthy(Ok) of
                                        true -> "N-23 defmacro (Py/JS/TS/Rust), N-24 TS hoisted imports + dedup + docs, N-25 Rust let/let* fn bindings";
                                        false ->
                                            (xar_st_m_okstrs(
                                        ("py")('py-ok', 'py-err'),
                                        ("js")('js-ok', 'js-err'),
                                        ("mts")('mts-ok', 'mts-err'),
                                        ("ts")('ts-ok', 'ts-err'),
                                        ("mrs")('mrs-ok', 'mrs-err'),
                                        ("lrs")('lrs-ok', 'lrs-err')
                                    ) ++ xar_st_m_flags(("n23")(N23Chk), ("n24")(N24Chk), ("n25")(N25Chk)) ++ " errs=" ++ 'py-err' ++ "|" ++ 'js-err' ++ "|" ++ 'mts-err' ++ "|" ++ 'ts-err' ++ "|" ++ 'mrs-err' ++ "|" ++ 'lrs-err')
                                    end
                                )
                            end
                        )
                    )
                end
            )
    end.

%% Check Wave-T7 tuple, binding, narrowing, callable and future types across the seven original targets.
%% Exercise effect polymorphism and validate output with the host tools when available.
% !caps: (!io !fs !exec)
xar_st_t7_types_all_langs(Td) ->
    Src = ("(data (Option a) None (Some (val a)))\n" ++ "(type MaybeInt (? i64))\n" ++ "(type MaybeFn (? (fn (i64) i64)))\n" ++ "(type Triple (tuple i64 str bool))\n" ++ "(type Single (tuple i64))\n" ++ "(type IntFut (future i64))\n" ++ "(type AnyFut future)\n" ++ "(type PureThunk (fn () i64 ()))\n" ++ "(type IoCb (fn (i64) str !io))\n" ++ "(type RetOne (values i64))\n" ++ "(type RetTwo (values i64 str))\n" ++ "(type (EffAlias a !e) (fn (a) a !e))\n" ++ "(type LongFnEmptyEff (fn (VeryLongTypeNameOne VeryLongTypeNameTwo VeryLongTypeNameThree) VeryLongReturnTypeName ()))\n" ++ "(def !reset ((b i64)) -> i64 (+ b 1))\n" ++ "(def keep-bang-call ((!buf i64)) -> i64\n" ++ "  (!reset !buf)\n" ++ "  !buf)\n" ++ "(def single-val ((n i64)) -> (values i64)\n" ++ "  (values n))\n" ++ "(def empty-vals () -> (values)\n" ++ "  (values))\n" ++ "(def use-single-bind ((n i64)) -> i64\n" ++ "  (+ 1 (bind ((a i64)) (single-val n) a)))\n" ++ "(def maybe-inc ((x (? i64)) (xs (list (? i64)))) -> (? i64)\n" ++ "  (if (null x) nil (+ x 1)))\n" ++ "(def pair-vals ((n i64)) -> (values i64 str)\n" ++ "  (values (+ n 1) \"ok\"))\n" ++ "(def use-typed-bind ((n i64)) -> i64\n" ++ "  (bind ((a i64) (b str)) (pair-vals n)\n" ++ "    (mv-let ((c i64) d) (values a (len b))\n" ++ "      (+ c d))))\n" ++ "(def use-typed-lambda ((n i64)) -> i64\n" ++ "  (let ((add (lambda ((x i64) y) -> i64 (+ x y)))\n" ++ "        (inc (lambda ((z i64)) (+ z 1))))\n" ++ "    (funcall add (funcall inc n) 10)))\n" ++ "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n" ++ "  (match o\n" ++ "    (None None)\n" ++ "    ((Some v) (Some (funcall f v)))))\n" ++ "(def (with-io-eff a !e) ((f (fn (a) a (!io !e))) (x a)) -> a (!io !e)\n" ++ "  (funcall f x))\n" ++ "(def run-pure-cb ((f (fn () i64 ()))) -> i64 (!pure)\n" ++ "  (funcall f))\n" ++ "(def mk-triple () -> (tuple i64 str bool)\n" ++ "  #(1 \"hi\" t))\n" ++ "(def mk-single ((n i64)) -> (tuple i64)\n" ++ "  #(n))\n" ++ "(def fut-pass ((ft (future i64)) (raw future)) -> (future i64)\n" ++ "  (if (null raw) ft ft))\n" ++ "(def t7-demo () -> i64\n" ++ "  (let* ((a (use-typed-bind 10))\n" ++ "         (b (use-typed-lambda 5))\n" ++ "         (c (maybe-inc 3 nil))\n" ++ "         (d (run-pure-cb (lambda () -> i64 7)))\n" ++ "         (e (use-single-bind 2))\n" ++ "         (f (keep-bang-call 4)))\n" ++ "    (+ (+ (+ a b) (+ c d)) (+ e f))))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("t7-types-all-langs", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render_src(
                Src,
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust"), go_out(':go'), erl_out("erl"), cmp_src(':cmp-src'), cmp_ast(':cmp')),
                xar_with_py_js_check(
                    Td,
                    "t7ty",
                    py,
                    js,
                    'py-syn-ok',
                    'py-syn-err',
                    'js-syn-ok',
                    'js-syn-err',
                    xar_st_m_with_val(
                        Td,
                        (ts_ok('ts-err', "t7_typing.ts", ts, "ts"))(go_ok('go-err', "t7_typing.go", 'go-out', "go"), erl_ok('erl-err', "alien_mod.erl", 'erl-out', "erl")),
                        begin
                            Pyb = xar_which_cached("python3", Td),
                            Nodeb = xar_which_cached("node", Td),
                            PyWant = "47",
                            JsWant = "47",
                            {values, PyRun0, PyDet} = xar_exec_expect(
                                "python3",
                                Pyb,
                                [Pyb, "-"],
                                (py ++ "\nprint(t7_demo())\n"),
                                PyWant,
                                "t7-types python",
                                (Td ++ "/x")
                            ),
                            {values, JsRun, JsDet} = xar_exec_expect(
                                "node",
                                Nodeb,
                                [Nodeb, "-"],
                                (js ++ "\nconsole.log(String(t7Demo()));\n"),
                                JsWant,
                                "t7-types node",
                                (Td ++ "/x")
                            ),
                            PyAnySrc = "(def any-tup ((x tuple) (y (? any))) -> (? any) (if (null y) nil x))\n",
                            PyAnyP = xar_parse_lisp(PyAnySrc),
                            PyAnyOk = case (al_null(al_car(PyAnyP)) orelse (Pyb =:= "")) of
                                true -> true;
                                false ->
                                    Pya = xar_st_m_rs(PyAnySrc, al_cdr(PyAnyP), "py", nil),
                                    Rr = sys_exec([Pyb, "-"], (Pya ++ "\nprint(any_tup((1,), 2))\n")),
                                    ((al_car(Rr) =:= 0) andalso (xar_trim(al_car(al_cdr(Rr))) =:= "(1,)"))
                            end,
                            PyRun = case al_truthy(PyAnyOk) of true -> PyRun0; false -> nil end,
                            PyChk = xar_st_m_chk(
                                py,
                                a__has(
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
                                    "def fut_pass(ft: Future[int], raw: Future[Any]) -> Future[int]:"
                                ),
                                a__no("def option_map[A, B,", "# !caps: (!reset !buf)")
                            ),
                            JsChk = xar_st_m_chk(
                                js,
                                a__has(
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
                                    "function optionMap(o, f)"
                                ),
                                a__no("@template A, B,", "@caps (!reset !buf)")
                            ),
                            TsChk = xar_st_m_chk(
                                ts,
                                a__has(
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
                                    "/** @caps (!io !e) */\nexport function withIoEff<A>(f: ((a0: A) => A), x: A): A"
                                ),
                                a__no("optionMap<A, B,")
                            ),
                            RsChk = xar_st_m_chk(
                                rs,
                                a__has(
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
                                    "// !caps: (!io !e)\npub fn with_io_eff<A>(f: impl Fn(A) -> A, x: A) -> A"
                                ),
                                a__no("option_map<A, B,")
                            ),
                            GoChk = xar_st_m_chk(
                                'go-out',
                                a__has(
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
                                    "// !caps: (!io !e)\nfunc withIoEff[A any](f func(A) A, x A) A"
                                ),
                                a__no("optionMap[A any, B any,")
                            ),
                            ErlChk = xar_st_m_chk(
                                'erl-out',
                                a__has(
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
                                    "% !caps: (!io !e)\n% -spec with_io_eff(fun((A) -> A), A) -> A."
                                ),
                                a__no("effalias(A,")
                            ),
                            CmpOk = case (not al_null(al_car(xar_parse_lisp('cmp-src')))) of
                                true ->
                                    case (not al_null(al_car(xar_parse_lisp('cmp-ast')))) of
                                        true ->
                                            case (not al_truthy(xar_str_contains_p('cmp-ast', "verylongreturntypename\n      nil"))) of
                                                true ->
                                                    case al_truthy(xar_has_all(
                                                        'cmp-src',
                                                        "(? i64)",
                                                        "(tuple i64 str bool)",
                                                        "(future i64)",
                                                        "(fn () i64 ())",
                                                        "(fn (a) b !e)",
                                                        "(def (option-map a b !e)",
                                                        "(lambda ((x i64) y) -> i64",
                                                        "(bind ((a i64) (b str))"
                                                    )) of
                                                        true ->
                                                            xar_has_all(
                                                                'cmp-ast',
                                                                "(? i64)",
                                                                "(tuple i64 str bool)",
                                                                "(future i64)",
                                                                "(fn () i64 ())",
                                                                "(fn (a) b !e)",
                                                                "(def (option-map a b !e)",
                                                                "(lambda ((x i64) y) -> i64",
                                                                "(bind ((a i64) (b str))"
                                                            );
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Ok = case al_truthy('py-syn-ok') of
                                true ->
                                    case al_truthy('js-syn-ok') of
                                        true ->
                                            case al_truthy('ts-ok') of
                                                true ->
                                                    case al_truthy('go-ok') of
                                                        true ->
                                                            case al_truthy('erl-ok') of
                                                                true ->
                                                                    case al_truthy(PyRun) of
                                                                        true ->
                                                                            case al_truthy(JsRun) of
                                                                                true ->
                                                                                    case al_truthy(PyChk) of
                                                                                        true ->
                                                                                            case al_truthy(JsChk) of
                                                                                                true ->
                                                                                                    case al_truthy(TsChk) of
                                                                                                        true ->
                                                                                                            case al_truthy(RsChk) of
                                                                                                                true ->
                                                                                                                    case al_truthy(GoChk) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(ErlChk) of true -> CmpOk; false -> nil end;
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
                            end,
                            xar_st_report(
                                "t7-types-all-langs",
                                Ok,
                                case al_truthy(Ok) of
                                    true -> ("all 7 targets + py/js run=47 + TS/gofmt/erlc + compact ok" ++ xar_live_skip_note(PyDet, JsDet));
                                    false ->
                                        (xar_st_m_okstrs(
                                    ("py-syn")('py-syn-ok', 'py-syn-err'),
                                    ("js-syn")('js-syn-ok', 'js-syn-err'),
                                    ("ts")('ts-ok', 'ts-err'),
                                    ("go")('go-ok', 'go-err'),
                                    ("erl")('erl-ok', 'erl-err')
                                ) ++ " py-run=" ++ case al_truthy(PyRun) of
                                    true -> "t";
                                    false -> ("nil(" ++ PyDet ++ ")")
                                end ++ " js-run=" ++ case al_truthy(JsRun) of
                                    true -> "t";
                                    false -> ("nil(" ++ JsDet ++ ")")
                                end ++ xar_st_m_flags(
                                    ("py")(PyChk),
                                    ("js")(JsChk),
                                    ("ts-c")(TsChk),
                                    ("rs")(RsChk),
                                    ("go-c")(GoChk),
                                    ("erl-c")(ErlChk),
                                    ("cmp")(CmpOk)
                                ))
                                end
                            )
                        end
                    )
                )
            )
    end.

%% Compute the longest single line length in a rendered output string for readability checks.
% -spec xar_st_max_line_len_loop(string(), integer(), integer(), integer()) -> integer().
xar_st_max_line_len_loop(S, I, N, Mx) ->
    case (I >= N) of
        true -> Mx;
        false ->
            Nl = string_find(S, "\n", I),
            End = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Ln = al_wrap((End - I)),
            Mx2 = case (Ln > Mx) of
                true -> Ln;
                false -> Mx
            end,
            xar_st_max_line_len_loop(S, al_wrap((End + 1)), N, Mx2)
    end.

%% Verify multi-line formatting across Go, JS, TS, Python, Rust, and Erlang avoids giant single-line match/guard/list/and chains.
% !caps: (!io !fs !exec)
xar_st_readable_multiline(Td) ->
    Src = ("(data (Option a) (None) (Some (val a)))\n" ++ "(data Req (JitReq (reply-pid pid) (reply-port i64) (code list) (fn-name str) (payload map)) (Bye))\n" ++ "(def unwrap-pos ((opt (Option i64)) (fallback i64 (>= fallback 0))) -> (i64 (>= result 0))\n" ++ "  (match opt\n" ++ "    (None fallback)\n" ++ "    ((Some v) :when (> v 0) v)\n" ++ "    ((Some _) fallback)))\n" ++ "(def handle-req ((r Req)) -> i64\n" ++ "  (match r\n" ++ "    ((JitReq reply-pid reply-port code fn-name payload) :when (and (>= reply-port 1024) (<= reply-port 65535))\n" ++ "     reply-port)\n" ++ "    (Bye 0)))\n" ++ "(def big-struct (a b c d e f g h)\n" ++ "  (list 'summary (list 'alpha a 'beta b 'gamma c 'delta d) (list 'epsilon e 'zeta f 'eta g 'theta h)))\n" ++ "(def long-and (a b c d e f)\n" ++ "  (and (numberp a) (> a 0) (numberp b) (> b 0) (numberp c) (> c 0) (numberp d) (> d 0) (numberp e) (numberp f)))\n" ++ "(def bad-subpat ((opt (Option any))) -> i64\n" ++ "  (match opt ((Some (cons 1)) 5) (_ 0)))\n" ++ "(def long-py-guard ((opt (Option i64)) (a i64) (b i64) (c i64) (d i64)) -> i64\n" ++ "  (match opt ((Some v) :when (and (> v 0) (> a 0) (> b 0) (> c 0) (> d 0) (< v 100) (< a 100) (< b 100) (< c 100)) v) (_ -1)))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("readable-multiline", nil, al_cdr(Pres));
        false ->
            Forms = al_cdr(Pres),
            xar_st_m_render_src(
                Src,
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust"), go("go"), er("erl")),
                xar_with_py_js_check(
                    Td,
                    "ml",
                    py,
                    js,
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        {values, GoOk, GoErr} = xar_st_go_check_one(Td, "ml", go),
                        xar_st_m_with_val(
                            Td,
                            (er_ok('er-err', "alien_mod.erl", er, "erl"))(),
                            begin
                                MxPy = xar_st_max_line_len_loop(py, 0, al_len(py), 0),
                                MxJs = xar_st_max_line_len_loop(js, 0, al_len(js), 0),
                                MxTs = xar_st_max_line_len_loop(ts, 0, al_len(ts), 0),
                                MxRs = xar_st_max_line_len_loop(rs, 0, al_len(rs), 0),
                                MxGo = xar_st_max_line_len_loop(go, 0, al_len(go), 0),
                                MxEr = xar_st_max_line_len_loop(er, 0, al_len(er), 0),
                                GoClean = xar_st_m_chk(
                                    go,
                                    a__has(
                                        "if __xar_v, ok := __xar_m.(Some[int64]); ok",
                                        "if __xar_v, ok := __xar_m.(JitReq); ok",
                                        "if _, ok := __xar_m.(Some[any]); ok {\n\t\tif false {"
                                    ),
                                    a__no("func() bool { _, ok :=", "&& func(")
                                ),
                                JsClean = xar_st_m_chk(js, a__has("const replyPid = __xar_m.replyPid;"), a__no("&& ((replyPid")),
                                PyClean = case al_truthy(xar_str_contains_p(py, "\n            (a > 0) and\n")) of
                                    true ->
                                        (xar_wrap_py_cond("(a) and\n(b)") =:= "(\n    (a) and\n    (b)\n)");
                                    false -> nil
                                end,
                                LensOk = ((MxPy =< 125) andalso (MxRs =< 125) andalso (MxGo =< 105) andalso (MxEr =< 175)),
                                Ok = case al_truthy('py-ok') of
                                    true ->
                                        case al_truthy('js-ok') of
                                            true ->
                                                case al_truthy(GoOk) of
                                                    true ->
                                                        case al_truthy('er-ok') of
                                                            true ->
                                                                case al_truthy(GoClean) of
                                                                    true ->
                                                                        case al_truthy(JsClean) of
                                                                            true ->
                                                                                case al_truthy(PyClean) of true -> LensOk; false -> nil end;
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
                                    "readable-multiline",
                                    Ok,
                                    ("py=" ++ al_str(MxPy) ++ " js=" ++ al_str(MxJs) ++ " ts=" ++ al_str(MxTs) ++ " rs=" ++ al_str(MxRs) ++ " go=" ++ al_str(MxGo) ++ " erl=" ++ al_str(MxEr) ++ " syn=" ++ xar_okstr('py-ok', 'py-err') ++ "/" ++ xar_okstr('js-ok', 'js-err') ++ "/" ++ xar_okstr(GoOk, GoErr) ++ "/" ++ xar_okstr('er-ok', 'er-err') ++ " clean=" ++ xar_st_m_tf(GoClean) ++ "/" ++ xar_st_m_tf(JsClean) ++ "/" ++ xar_st_m_tf(PyClean))
                                )
                            end
                        )
                    end
                )
            )
    end.

%% Verify improper `case` key lists raise a clean error (never uncaught `Expected pair`) across all 6
%% non-compact targets.
% !caps: !try
xar_st_r17_improper_case_ok(Forms, Langs) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            Lg = al_car(Langs),
            Tr = al_try(fun() -> xar_render_program(Forms, Lg, nil) end),
            case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso
                (al_at(Tr, 0) =:= err) andalso
                al_truthy(xar_str_contains_p(al_str(al_at(Tr, 1)), "proper list"))) of
                true -> xar_st_r17_improper_case_ok(Forms, al_cdr(Langs));
                false -> nil
            end
    end.

%% Validate an Erlang rendered string by writing it to `alien_mod.erl`, running `erlc`, and cleaning up.
% !caps: (!io !fs !exec)
xar_st_check_erl_str(Td, SrcErl) ->
    xar_st_m_with_val(Td, (ok(err, "alien_mod.erl", SrcErl, "erl"))(), {values, ok, err}).

%% Check R1..R9 renderer regressions across Py/JS/TS/Rust/Go/Erlang with live tool validation.
% !caps: (!io !fs !exec !try)
xar_st_neon_r1_r9(Td) ->
    SR1 = "(def main () (let ((x 1)) x) (let ((x 2)) x))\n",
    SR2 = "(defmacro m-qq (x) ``(+ ,,x 1))\n(defmacro m-bad-th () `(->>))\n(def main () 42)\n",
    SR2Rs = "(newtype Score i64)\n(def main () 42)\n",
    SR3 = ("(module adt.core\n" ++ "  (export Option None Some unwrap-or)\n" ++ "  (data (Option a) (None) (Some (val a)))\n" ++ "  (def unwrap-or ((o (Option i64)) (d i64)) -> i64 (match o (None d) ((Some v) v))))\n" ++ "(import adt.core :as adt)\n" ++ "(def main () (adt/unwrap-or (adt/Some 7) 0))\n"),
    SR456 = ("(struct ri22b (p i64) (q i64))\n" ++ "(struct Pair2 (a-1 i64) (a1 i64))\n" ++ "(def f (x y) (match (list x y) ((list a b) :when (eq a (not b)) 1) (_ 0)))\n" ++ "(def main () (let ((p (make-pair2 10 20))) (list (f t nil) (ri22b-p (make-ri22b 42 7)) (pair2-a-1 p) (pair2-a1 p))))\n"),
    SR7 = "(def f (x) (match x (_ 2) (\"a\" 1)))\n(def main () (f \"a\"))\n",
    SR8 = "(def main () (let ((v (f64-vec-from-list (list 1.5 2.5)))) (list (f64-vec-len v) (f64-vec-ref v 1))))\n",
    SR9 = ("(def sum-all (a &rest xs) (cons a xs))\n" ++ "(defmacro m-var (&rest xs) `(list ,@xs))\n" ++ "(def main () (list (sum-all 1 2 3) (m-var 4 5 6)))\n"),
    P1 = xar_parse_lisp(SR1),
    P2 = xar_parse_lisp(SR2),
    P2r = xar_parse_lisp(SR2Rs),
    P3 = xar_parse_lisp(SR3),
    P456 = xar_parse_lisp(SR456),
    P7 = xar_parse_lisp(SR7),
    P8 = xar_parse_lisp(SR8),
    P9 = xar_parse_lisp(SR9),
    case (al_null(al_car(P1)) orelse
        al_null(al_car(P2)) orelse
        al_null(al_car(P2r)) orelse
        al_null(al_car(P3)) orelse
        al_null(al_car(P456)) orelse
        al_null(al_car(P7)) orelse
        al_null(al_car(P8)) orelse
        al_null(al_car(P9))) of
        true -> {values, nil, "parse error in r1-r9 fixtures"};
        false ->
            xar_st_m_render(
                al_cdr(P1),
                (r1_js("js"))(r1_ts("ts"), r1_go("go")),
                begin
                    R2Erl = xar_st_m_r(al_cdr(P2), "erl", nil),
                    R2Rs = xar_st_m_r(al_cdr(P2r), "rust", nil),
                    R2Go = xar_st_m_r(al_cdr(P2), "go", nil),
                    R3Ts = xar_st_m_rs(SR3, al_cdr(P3), "ts", nil),
                    R456Erl = xar_st_m_rs(SR456, al_cdr(P456), "erl", nil),
                    R7Py = xar_st_m_r(al_cdr(P7), "py", nil),
                    xar_st_m_render(
                        al_cdr(P8),
                        (r8_py("py"))(r8_js("js"), r8_go("go"), r8_erl("erl")),
                        xar_st_m_render(
                            al_cdr(P9),
                            (r9_py("py"))(r9_go("go"), r9_erl("erl")),
                            begin
                                FR1js = xar_path_join(Td, "r1.js"),
                                FR1ts = xar_path_join(Td, "r1.ts"),
                                FR1go = xar_path_join(Td, "r1.go"),
                                FR3ts = xar_path_join(Td, "r3.ts"),
                                write_file(FR1js, 'r1-js'),
                                write_file(FR1ts, 'r1-ts'),
                                write_file(FR1go, 'r1-go'),
                                write_file(FR3ts, R3Ts),
                                {values, Ok1j, E1j} = xar_validate_js(FR1js),
                                {values, Ok1t, E1t} = xar_validate_ts(FR1ts),
                                {values, Ok1g, E1g} = xar_validate_go(FR1go),
                                {values, Ok2e, E2e} = xar_st_check_erl_str(Td, R2Erl),
                                {values, Ok3t, E3t} = xar_validate_ts(FR3ts),
                                {values, Ok456, E456} = xar_st_check_erl_str(Td, R456Erl),
                                {values, Ok8e, E8e} = xar_st_check_erl_str(Td, 'r8-erl'),
                                {values, Ok9e, E9e} = xar_st_check_erl_str(Td, 'r9-erl'),
                                xar_safe_unlink(FR1js),
                                xar_safe_unlink(FR1ts),
                                xar_safe_unlink(FR1go),
                                xar_safe_unlink(FR3ts),
                                Ok7 = xar_st_run_py(Td, "r7 wildcard", R7Py, "print(main())", "2"),
                                Ok8p = xar_st_run_py(Td, "r8 f64-vec py", 'r8-py', "print(main())", "[2, 2.5]"),
                                Nodeb = xar_which_cached("node", Td),
                                Ok8j = xar_exec_expect_ok(
                                    "node",
                                    Nodeb,
                                    [Nodeb, "-"],
                                    ('r8-js' ++ "\nconsole.log(main().map(String).join(','));\n"),
                                    "2,2.5",
                                    "r8 f64-vec js",
                                    (Td ++ "/x")
                                ),
                                TxtOk = case al_truthy(xar_st_m_chk(
                                    R2Rs,
                                    a__has("#[repr(transparent)]", "pub struct Score(pub i64);"),
                                    a__no("newtype(", "al_toplevel")
                                )) of
                                    true ->
                                        case al_truthy(xar_str_contains_p(R2Erl, "[quasiquote, ['+', [unquote, X], 1]]")) of
                                            true ->
                                                case al_truthy(xar_str_contains_p(R2Go, "alList(alSym(\"unquote\"), alUnquote(x))")) of
                                                    true ->
                                                        case al_truthy(xar_st_m_chk(
                                                            R3Ts,
                                                            a__has("adt.core.unwrapOr(adt.core.Some(7n), 0n)"),
                                                            a__no("import adt = adt.core;")
                                                        )) of
                                                            true ->
                                                                case al_truthy(xar_st_m_chk(R456Erl, a__has("make_pair2(A1, A1_1)"), a__no("ri22b_p(X)"))) of
                                                                    true ->
                                                                        case al_truthy(xar_str_contains_p('r8-go', "alVecFromList(")) of
                                                                            true ->
                                                                                case al_truthy(xar_has_all('r9-py', "def sum_all(a, *xs):", "def m_var(*xs):")) of
                                                                                    true ->
                                                                                        case al_truthy(xar_has_all('r9-go', "func sumAll(a any, xs ...any) any", "func mVar(xs ...any) any")) of
                                                                                            true ->
                                                                                                xar_has_all('r9-erl', "sum_all(1, [2, 3])", "m_var([4, 5, 6])");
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
                                AllOk = case al_truthy(Ok1j) of
                                    true ->
                                        case al_truthy(Ok1t) of
                                            true ->
                                                case al_truthy(Ok1g) of
                                                    true ->
                                                        case al_truthy(Ok2e) of
                                                            true ->
                                                                case al_truthy(Ok3t) of
                                                                    true ->
                                                                        case al_truthy(Ok456) of
                                                                            true ->
                                                                                case al_truthy(Ok8e) of
                                                                                    true ->
                                                                                        case al_truthy(Ok9e) of
                                                                                            true ->
                                                                                                case al_truthy(Ok7) of
                                                                                                    true ->
                                                                                                        case al_truthy(Ok8p) of
                                                                                                            true ->
                                                                                                                case al_truthy(Ok8j) of true -> TxtOk; false -> nil end;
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
                                end,
                                {values, AllOk, case al_truthy(AllOk) of
                                true -> "";
                                false -> ("r1-r9[1j=" ++ xar_okstr(Ok1j, E1j) ++ " 1t=" ++ xar_okstr(Ok1t, E1t) ++ " 1g=" ++ xar_okstr(Ok1g, E1g) ++ " 2e=" ++ xar_okstr(Ok2e, E2e) ++ " 3t=" ++ xar_okstr(Ok3t, E3t) ++ " 456=" ++ xar_okstr(Ok456, E456) ++ " 8e=" ++ xar_okstr(Ok8e, E8e) ++ " 9e=" ++ xar_okstr(Ok9e, E9e) ++ xar_st_m_flags(("7")(Ok7), ("8p")(Ok8p), ("8j")(Ok8j), ("txt")(TxtOk)) ++ "]")
                            end}
                            end
                        )
                    )
                end
            )
    end.

%% Compile and execute an Erlang rendered module via `erlc` + `erl -noshell`, checking output equals
%% `want` (reporting `[SKIP]` when `erlc` or `erl` is absent).
% !caps: (!io !fs !exec)
xar_st_run_erl(Td, Label, SrcErl, EvalExpr, Want) ->
    Erlc = xar_which_cached("erlc", Td),
    Erl = xar_which("erl"),
    case (Erlc =:= "") of
        true -> xar_skip("erlc", Label, (Td ++ "/x")),
        true;
        false -> case (Erl =:= "") of
            true -> xar_skip("erl", Label, (Td ++ "/x")),
            true;
            false -> Ep = xar_path_join(Td, "alien_mod.erl"),
            write_file(Ep, SrcErl),
            Cr = sys_exec([Erlc, "-o", Td, Ep], ""),
            xar_safe_unlink(Ep),
            case (not (al_car(Cr) =:= 0)) of
                true ->
                    xar_safe_unlink(xar_path_join(Td, "alien_mod.beam")),
                    nil;
                false ->
                    Rr = sys_exec(
                        [Erl, "-noshell", "-pa", Td, "-eval", ("io:format(\"~p~n\", [" ++ EvalExpr ++ "]), halt(0).")],
                        ""
                    ),
                    xar_safe_unlink(xar_path_join(Td, "alien_mod.beam")),
                    ((al_car(Rr) =:= 0) andalso (xar_trim(al_car(al_cdr(Rr))) =:= Want))
            end
        end
    end.

%% Build a repeated ASCII string of length `n` for testing >255-byte Erlang atom truncation.
xar_st_repeat_a(N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> xar_st_repeat_a(al_wrap((N - 1)), al_cons("a", Acc))
    end.

%% Check R10..R17 renderer regressions across Py/JS/TS/Go/Erlang/compact with live tool validation.
% !caps: (!io !fs !exec !try)
xar_st_neon_r10_r17(Td) ->
    LongNm = xar_st_repeat_a(300, nil),
    HugeInt = "179769313486231580793728971405303415079934132710037826936173778980444968292764750946649017977587207096330286416692887910946555547851940402630657488671505820681908902000708383676273854845817711531764475730270069855571366959622842914819860834936475292719074168444365510704342711559699508093042880177904174497792",
    SR10 = ("(def " ++ LongNm ++ " (x) x)\n" ++ "(def main () (list (f64 " ++ HugeInt ++ ") (f64 -" ++ HugeInt ++ ") (" ++ LongNm ++ " 1)))\n"),
    SR11 = "(data Box (Va (v i64)) (Vb (v i64)))\n(def unwrap ((b Box)) -> i64 (match b ((or (Va x) (Vb x)) (+ x 1))))\n",
    SR12Py = (";; doc" ++ bytes_byte(0) ++ "nul\n(def main () 42)\n"),
    SR12Erl = (";; bad " ++ bytes_byte(255) ++ bytes_byte(254) ++ bytes_byte(0) ++ "\n(def main () 42)\n"),
    SR13 = "(data (GBox a) (GBox (v a)))\n(def unwrap ((g (GBox i64))) -> i64 (match g ((GBox x) x)))\n(def main () (unwrap (GBox 9)))\n",
    SR14 = "(def id-any ((x any)) -> any x)\n(def id-pid ((p pid)) -> pid p)\n(def main () (list (f64/ 1.0 0.0) (id-any 7)))\n",
    SR15 = "(def f (x) (match x ('(1 2) \"list\") ('#(3 4) \"vec\") (_ \"miss\")))\n(def main () (list (f '(1 2)) (f '#(3 4)) (f '(1 3))))\n",
    SR16 = "(def mk (t) (cons 1 t))\n(def main () (list (fxshl 1 64) (fxshr 16 66) (match (mk nil) ((list a) a) (_ -1))))\n",
    SR17Cmp = "(defun f (x) (string-append x \"!\"))\n",
    SR17Bad = "(def main () (case 1 ((1 . 2) 3)))\n",
    P10 = xar_parse_lisp(SR10),
    P11 = xar_parse_lisp(SR11),
    P12p = xar_parse_lisp(SR12Py),
    P12e = xar_parse_lisp(SR12Erl),
    P13 = xar_parse_lisp(SR13),
    P14 = xar_parse_lisp(SR14),
    P15 = xar_parse_lisp(SR15),
    P16 = xar_parse_lisp(SR16),
    P17c = xar_parse_lisp(SR17Cmp),
    P17b = xar_parse_lisp(SR17Bad),
    case (al_null(al_car(P10)) orelse
        al_null(al_car(P11)) orelse
        al_null(al_car(P12p)) orelse
        al_null(al_car(P12e)) orelse
        al_null(al_car(P13)) orelse
        al_null(al_car(P14)) orelse
        al_null(al_car(P15)) orelse
        al_null(al_car(P16)) orelse
        al_null(al_car(P17c)) orelse
        al_null(al_car(P17b))) of
        true -> {values, nil, "parse error in r10-r17 fixtures"};
        false ->
            R10Erl = xar_st_m_r(al_cdr(P10), "erl", nil),
            R11Go = xar_st_m_rgo(SR11, al_cdr(P11), nil),
            R12Py = xar_st_m_rs(SR12Py, al_cdr(P12p), "py", nil),
            R12Erl = xar_st_m_rs(SR12Erl, al_cdr(P12e), "erl", nil),
            xar_st_m_render_src(
                SR13,
                al_cdr(P13),
                (r13_py("py"))(r13_go(':go')),
                begin
                    R14Py = xar_st_m_r(al_cdr(P14), "py", nil),
                    R15Js = xar_st_m_r(al_cdr(P15), "js", nil),
                    xar_st_m_render(
                        al_cdr(P16),
                        (r16_go("go"))(r16_erl("erl")),
                        begin
                            R17Out = xar_st_m_rcmp_src(SR17Cmp, al_cdr(P17c), al_put(#{}, "annotate", true)),
                            F11 = xar_path_join(Td, "r11.go"),
                            F12p = xar_path_join(Td, "r12.py"),
                            F13g = xar_path_join(Td, "r13.go"),
                            F16g = xar_path_join(Td, "r16.go"),
                            write_file(F11, R11Go),
                            write_file(F12p, R12Py),
                            write_file(F13g, 'r13-go'),
                            write_file(F16g, 'r16-go'),
                            {values, Ok10, E10} = xar_st_check_erl_str(Td, R10Erl),
                            {values, Ok11, E11} = xar_validate_go(F11),
                            {values, Ok12p, E12p} = xar_validate_py(F12p),
                            {values, Ok12e, E12e} = xar_st_check_erl_str(Td, R12Erl),
                            {values, Ok13g, E13g} = xar_validate_go(F13g),
                            {values, Ok16g, E16g} = xar_validate_go(F16g),
                            {values, Ok16e, E16e} = xar_st_check_erl_str(Td, 'r16-erl'),
                            xar_safe_unlink(F11),
                            xar_safe_unlink(F12p),
                            xar_safe_unlink(F13g),
                            xar_safe_unlink(F16g),
                            Ok10r = xar_st_run_erl(Td, "r10 erl huge f64", R10Erl, "alien_mod:main()", "[al_inf,al_neg_inf,1]"),
                            Ok13p = xar_st_run_py(Td, "r13 py gbox", 'r13-py', "print(main())", "9"),
                            Ok14p = xar_st_run_py(Td, "r14 py f64div", R14Py, "print(main())", "[inf, 7]"),
                            Nodeb = xar_which_cached("node", Td),
                            Ok15j = xar_exec_expect_ok(
                                "node",
                                Nodeb,
                                [Nodeb, "-"],
                                (R15Js ++ "\nconsole.log(main().join(','));\n"),
                                "list,vec,miss",
                                "r15 js quote match",
                                (Td ++ "/x")
                            ),
                            Ok17b = xar_st_r17_improper_case_ok(al_cdr(P17b), ["py", "js", "ts", "rust", "go", "erl"]),
                            TxtOk = case al_truthy(xar_has_all(R10Erl, "al_f64(", "error:badarg ->", "_h")) of
                                true ->
                                    case al_truthy(xar_has_all(
                                        R11Go,
                                        "if __xar_v, ok := __xar_m.(Va); ok",
                                        "if __xar_v, ok := __xar_m.(Vb); ok",
                                        "x := __xar_v.V"
                                    )) of
                                        true ->
                                            case (bytes_find_byte(R12Py, 0, 0) < 0) of
                                                true ->
                                                    case (not al_truthy(xar_str_contains_p('r13-py', "GBox = GBox[A]"))) of
                                                        true ->
                                                            case al_truthy(xar_st_m_chk('r13-go', a__has("GBox[int64]{V: 9}"), a__no("type GBox[A any] interface"))) of
                                                                true ->
                                                                    case al_truthy(xar_has_all(R14Py, "from __future__ import annotations", "al_div(1.0, 0.0)")) of
                                                                        true ->
                                                                            case al_truthy(xar_str_contains_p(R15Js, "al_equal(")) of
                                                                                true ->
                                                                                    case al_truthy(xar_str_contains_p('r16-go', "alShl(1, 64)")) of
                                                                                        true ->
                                                                                            case al_truthy(xar_has_all('r16-erl', "(64 band 63)", "al_cons(1, T)")) of
                                                                                                true ->
                                                                                                    xar_has_all(R17Out, "; Alien: (defun f (x)", "(def f (x) (cat x \"!\"))");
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
                            AllOk = case al_truthy(Ok10) of
                                true ->
                                    case al_truthy(Ok10r) of
                                        true ->
                                            case al_truthy(Ok11) of
                                                true ->
                                                    case al_truthy(Ok12p) of
                                                        true ->
                                                            case al_truthy(Ok12e) of
                                                                true ->
                                                                    case al_truthy(Ok13g) of
                                                                        true ->
                                                                            case al_truthy(Ok16g) of
                                                                                true ->
                                                                                    case al_truthy(Ok16e) of
                                                                                        true ->
                                                                                            case al_truthy(Ok13p) of
                                                                                                true ->
                                                                                                    case al_truthy(Ok14p) of
                                                                                                        true ->
                                                                                                            case al_truthy(Ok15j) of
                                                                                                                true ->
                                                                                                                    case al_truthy(Ok17b) of true -> TxtOk; false -> nil end;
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
                            end,
                            {values, AllOk, case al_truthy(AllOk) of
                            true -> "";
                            false -> ("r10-r17[10=" ++ xar_okstr(Ok10, E10) ++ " 10r=" ++ xar_st_m_tf(Ok10r) ++ " 11=" ++ xar_okstr(Ok11, E11) ++ " 12p=" ++ xar_okstr(Ok12p, E12p) ++ " 12e=" ++ xar_okstr(Ok12e, E12e) ++ " 13g=" ++ xar_okstr(Ok13g, E13g) ++ " 16g=" ++ xar_okstr(Ok16g, E16g) ++ " 16e=" ++ xar_okstr(Ok16e, E16e) ++ xar_st_m_flags(("13p")(Ok13p), ("14p")(Ok14p), ("15j")(Ok15j), ("17b")(Ok17b), ("txt")(TxtOk)) ++ "]")
                        end}
                        end
                    )
                end
            )
    end.

%% Regression suite covering all 17 renderer audit findings (R1 through R17) across Py/JS/TS/Rust/Go/Erlang/compact.
% !caps: (!io !fs !exec !try)
xar_st_neon_r1_r17(Td) ->
    {values, Ok1, Err1} = xar_st_neon_r1_r9(Td),
    {values, Ok2, Err2} = xar_st_neon_r10_r17(Td),
    Ok = case al_truthy(Ok1) of true -> Ok2; false -> nil end,
    xar_st_report(
        "neon-r1-r17",
        Ok,
        case al_truthy(Ok) of
            true -> "R1-R17 block scoping, qq/macros/rust-top, TS ns-alias, Erl guards/structs/atoms/f64/cons, Py wild/f64/ann, f64-vec, &rest, Go or-binds/GBox, NUL/UTF-8, JS quote-match, shift mask, compact --annotate & case error ok";
            false -> (Err1 ++ " " ++ Err2)
        end
    ).

%% Repeat a single-byte string `ch` `n` times for constructing long/non-UTF-8 Erlang atom fixtures.
xar_st_repeat_byte(Ch, N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> xar_st_repeat_byte(Ch, al_wrap((N - 1)), al_cons(Ch, Acc))
    end.

%% Verify adversarial review findings H1..H6 (bound `t`, TS tags/imports, multi-variant ADTs, Erlang
%% struct raw-field helpers and non-UTF-8 atom cap, Rust `||` -> `_wild`).
% !caps: (!io !fs !exec !try)
xar_st_neon_adv_h1_h6(Td) ->
    SH1 = ("(def f1 (t) (if t 1 2))\n" ++ "(def f2 (t) (list (and t 99) (or t 99) (not t)))\n" ++ "(def f3 (t) (cond (nil 1) (t 2)))\n" ++ "(def f4 (t) (match t (x :when t 1) (_ 0)))\n" ++ "(def main () (list (f1 nil) (f1 0) (f1 5) (f2 nil) (f2 0) (f2 5) (f3 nil) (f3 5) (f4 nil) (f4 5)))\n"),
    SH2a = ("(module a.b (export Option None Some) (data (Option u) (None) (Some (val u))))\n" ++ "(import a.b :as a)\n" ++ "(def use-opt ((o (a/Option i64))) -> i64 (match o (a/None 0) ((a/Some v) v)))\n" ++ "(def main () (list (use-opt (a/Some 7)) (use-opt (a/None))))\n"),
    SH2b = "(module a.b (export f) (def f () 1))\n(import ext.pkg :as a)\n(def main () (+ (a.b/f) (a/g)))\n",
    SH2c = "(module m1 (import ext.foo :as s) (def f () (s/a)))\n(module m2 (import ext.bar :as s) (def g () (s/b)))\n",
    SH3 = ("(data (GBox a) (GBox (v a)) (GEmpty))\n" ++ "(data Box (Box (v i64)) (Empty))\n" ++ "(def ug ((g (GBox i64))) -> i64 (match g ((GBox x) x) (GEmpty 0)))\n" ++ "(def ub ((b Box)) -> i64 (match b ((Box x) x) (Empty 0)))\n" ++ "(def main () (list (list (ug (GBox 9)) (ug (GEmpty))) (list (ub (Box 9)) (ub (Empty)))))\n"),
    LongS = xar_st_repeat_byte("a", 260, nil),
    SH4 = ("(struct Pair3 (a-1 i64) (a1 i64) (a_1 i64))\n" ++ "(struct " ++ LongS ++ "rec (" ++ LongS ++ "fld i64))\n" ++ "(def main () (let ((v (make-pair3 1 2 3)) (w (make-" ++ LongS ++ "rec 7)))" ++ " (list (pair3-a-1 v) (pair3-a1 v) (pair3-a_1 v) (" ++ LongS ++ "rec-" ++ LongS ++ "fld w))))\n"),
    SH5 = ("(def main () '|" ++ xar_st_repeat_byte(bytes_byte(255), 130, nil) ++ "|)\n"),
    SH6 = "(def || (x) (+ x 4))\n(def main () (|| 0))\n",
    Ph1 = xar_parse_lisp(SH1),
    Ph2a = xar_parse_lisp(SH2a),
    Ph2b = xar_parse_lisp(SH2b),
    Ph2c = xar_parse_lisp(SH2c),
    Ph3 = xar_parse_lisp(SH3),
    Ph4 = xar_parse_lisp(SH4),
    Ph5 = xar_parse_lisp(SH5),
    Ph6 = xar_parse_lisp(SH6),
    case (al_null(al_car(Ph1)) orelse
        al_null(al_car(Ph2a)) orelse
        al_null(al_car(Ph2b)) orelse
        al_null(al_car(Ph2c)) orelse
        al_null(al_car(Ph3)) orelse
        al_null(al_car(Ph4)) orelse
        al_null(al_car(Ph5)) orelse
        al_null(al_car(Ph6))) of
        true -> {values, nil, "parse error in adv h1-h6"};
        false ->
            xar_st_m_render(
                al_cdr(Ph1),
                (h1_py("py"))(h1_js("js"), h1_go("go"), h1_erl("erl")),
                begin
                    H2aTs = xar_st_m_rs(SH2a, al_cdr(Ph2a), "ts", nil),
                    H2bTs = xar_st_m_rs(SH2b, al_cdr(Ph2b), "ts", nil),
                    H2cTs = xar_st_m_rs(SH2c, al_cdr(Ph2c), "ts", nil),
                    xar_st_m_render_src(
                        SH3,
                        al_cdr(Ph3),
                        (h3_py("py"))(h3_go(':go')),
                        begin
                            H4Erl = xar_st_m_r(al_cdr(Ph4), "erl", nil),
                            H5Erl = xar_st_m_r(al_cdr(Ph5), "erl", nil),
                            H6Rs = xar_st_m_r(al_cdr(Ph6), "rust", nil),
                            FH1j = xar_path_join(Td, "h1.js"),
                            FH2a = xar_path_join(Td, "h2a.ts"),
                            FH2b = xar_path_join(Td, "h2b.ts"),
                            FH2c = xar_path_join(Td, "h2c.ts"),
                            FH3g = xar_path_join(Td, "h3.go"),
                            write_file(FH1j, 'h1-js'),
                            write_file(FH2a, H2aTs),
                            write_file(FH2b, H2bTs),
                            write_file(FH2c, H2cTs),
                            write_file(FH3g, 'h3-go'),
                            {values, Ok1j, E1j} = xar_validate_js(FH1j),
                            {values, Ok1e, E1e} = xar_st_check_erl_str(Td, 'h1-erl'),
                            {values, Ok2a, E2a} = xar_validate_ts(FH2a),
                            {values, Ok2b, E2b} = xar_validate_ts(FH2b),
                            {values, Ok2c, E2c} = xar_validate_ts(FH2c),
                            {values, Ok3g, E3g} = xar_validate_go(FH3g),
                            {values, Ok4e, E4e} = xar_st_check_erl_str(Td, H4Erl),
                            {values, Ok5e, E5e} = xar_st_check_erl_str(Td, H5Erl),
                            xar_safe_unlink(FH1j),
                            xar_safe_unlink(FH2a),
                            xar_safe_unlink(FH2b),
                            xar_safe_unlink(FH2c),
                            xar_safe_unlink(FH3g),
                            Ok1p = xar_st_run_py(
                                Td,
                                "h1 bound t py",
                                'h1-py',
                                "print(main())",
                                "[2, 1, 1, [None, 99, True], [99, 0, None], [99, 5, None], None, 2, 0, 1]"
                            ),
                            Ok3p = xar_st_run_py(Td, "h3 multi-variant py", 'h3-py', "print(main())", "[[9, 0], [9, 0]]"),
                            TxtOk = case al_truthy(xar_has_all('h1-go', "alTruthy(t)", "alAnd(t,", "alOr(t,")) of
                                true ->
                                    case al_truthy(xar_has_all('h1-erl', "al_truthy(T)", "when ((T =/= nil) andalso (T =/= false))")) of
                                        true ->
                                            case al_truthy(xar_st_m_chk(H2aTs, a__has("tag === \"None\"", "tag === \"Some\""), a__no("tag === \"a.b."))) of
                                                true ->
                                                    case al_truthy(xar_has_all(H2bTs, "import * as a_2 from \"./ext/pkg\";", "a_2.g()")) of
                                                        true ->
                                                            case al_truthy(xar_has_all(
                                                                H2cTs,
                                                                "import * as s from \"./ext/foo\";",
                                                                "import * as s_2 from \"./ext/bar\";",
                                                                "s_2.b()"
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xar_has_all(
                                                                        'h3-go',
                                                                        "type GBoxVariant[A any] struct",
                                                                        "GBoxVariant[int64]{V: 9}",
                                                                        "GEmpty[int64]{}",
                                                                        "type BoxVariant struct",
                                                                        "BoxVariant{V: 9}"
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xar_has_all(H4Erl, "pair3_a_1(#pair3{a_1 = Val})", "pair3_a_1_2(#pair3{a_1_2 = Val})")) of
                                                                                true ->
                                                                                    xar_st_m_chk(H6Rs, a__has("pub fn _wild(", "_wild(0)"), a__no("pub fn _("));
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
                            AllOk = case al_truthy(Ok1j) of
                                true ->
                                    case al_truthy(Ok1e) of
                                        true ->
                                            case al_truthy(Ok2a) of
                                                true ->
                                                    case al_truthy(Ok2b) of
                                                        true ->
                                                            case al_truthy(Ok2c) of
                                                                true ->
                                                                    case al_truthy(Ok3g) of
                                                                        true ->
                                                                            case al_truthy(Ok4e) of
                                                                                true ->
                                                                                    case al_truthy(Ok5e) of
                                                                                        true ->
                                                                                            case al_truthy(Ok1p) of
                                                                                                true ->
                                                                                                    case al_truthy(Ok3p) of true -> TxtOk; false -> nil end;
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
                            {values, AllOk, case al_truthy(AllOk) of
                            true -> "";
                            false -> ("h1-h6[1j=" ++ xar_okstr(Ok1j, E1j) ++ " 1e=" ++ xar_okstr(Ok1e, E1e) ++ " 2a=" ++ xar_okstr(Ok2a, E2a) ++ " 2b=" ++ xar_okstr(Ok2b, E2b) ++ " 2c=" ++ xar_okstr(Ok2c, E2c) ++ " 3g=" ++ xar_okstr(Ok3g, E3g) ++ " 4e=" ++ xar_okstr(Ok4e, E4e) ++ " 5e=" ++ xar_okstr(Ok5e, E5e) ++ xar_st_m_flags(("1p")(Ok1p), ("3p")(Ok3p), ("txt")(TxtOk)) ++ "]")
                        end}
                        end
                    )
                end
            )
    end.

%% Verify adversarial review findings M1..M4 and L1..L2 (top/mod JS/TS let blocks, Python int f64/,
%% Go negative/63 shift helpers, Go typed guard IIFE, Go vec-sum, Python param-only annotations).
% !caps: (!io !fs !exec !try)
xar_st_neon_adv_m1_l2(Td) ->
    SM1 = "(let ((a 1)) a)\n(let ((a 2)) a)\n(module foo (let ((a 1)) a) (let ((a 2)) a))\n(def main () 0)\n",
    SM2 = "(def main () (list (f64/ 7 2) (f64/ 1 0) (f64/ -1 0) (f64/ 0 0)))\n",
    SM3 = "(def main () (list (fxshl 1 -1) (fxshl 1 63) (fxshl 1 64) (fxshr -16 -62)))\n",
    SM4 = "(data Box (Va (v i64)) (Vb (v i64)))\n(def unwrap ((b Box)) -> i64 (match b ((or (Va x) (Vb x)) :when (> x 0) (+ x 1)) (_ 0)))\n",
    SL1 = "(def main () (list (f64-vec-sum (f64-vec-from-list (list 1.5 2.5))) (i64-vec-sum (i64-vec-from-list (list 3 4)))))\n",
    SL2 = "(def f ((x Foo)) x)\n(def main () (f 7))\n",
    Pm1 = xar_parse_lisp(SM1),
    Pm2 = xar_parse_lisp(SM2),
    Pm3 = xar_parse_lisp(SM3),
    Pm4 = xar_parse_lisp(SM4),
    Pl1 = xar_parse_lisp(SL1),
    Pl2 = xar_parse_lisp(SL2),
    case (al_null(al_car(Pm1)) orelse
        al_null(al_car(Pm2)) orelse
        al_null(al_car(Pm3)) orelse
        al_null(al_car(Pm4)) orelse
        al_null(al_car(Pl1)) orelse
        al_null(al_car(Pl2))) of
        true -> {values, nil, "parse error in adv m1-l2"};
        false ->
            xar_st_m_render(
                al_cdr(Pm1),
                (m1_js("js"))(m1_ts("ts")),
                begin
                    M2Py = xar_st_m_r(al_cdr(Pm2), "py", nil),
                    M3Go = xar_st_m_r(al_cdr(Pm3), "go", nil),
                    M4Go = xar_st_m_rgo(SM4, al_cdr(Pm4), nil),
                    L1Go = xar_st_m_r(al_cdr(Pl1), "go", nil),
                    L2Py = xar_st_m_r(al_cdr(Pl2), "py", nil),
                    xar_st_m_with_val(
                        Td,
                        (ok1j(e1j, "m1.js", 'm1-js', "js"))(ok1t(e1t, "m1.ts", 'm1-ts', "ts"), ok3g(e3g, "m3.go", M3Go, "go"), ok4g(e4g, "m4.go", M4Go, "go"), okl1(el1, "l1.go", L1Go, "go")),
                        begin
                            Okm2 = xar_st_run_py(
                                Td,
                                "m2 py int f64/",
                                M2Py,
                                "r = main(); print(r[0], r[1], r[2], r[3] != r[3])",
                                "3.5 inf -inf True"
                            ),
                            Okl2 = xar_st_run_py(Td, "l2 py param ann", L2Py, "print(main())", "7"),
                            TxtOk = case al_truthy(xar_has_all(M3Go, "alShl(1, -1)", "alShl(1, 63)", "alShr(-16, -62)")) of
                                true ->
                                    case al_truthy(xar_has_all(
                                        M4Go,
                                        "func() bool { x := __xar_m.(Va).V; _ = x; return (x > 0) }()",
                                        "func() bool { x := __xar_m.(Vb).V; _ = x; return (x > 0) }()"
                                    )) of
                                        true ->
                                            case al_truthy(xar_str_contains_p(L1Go, "alVecSum(")) of
                                                true ->
                                                    xar_str_contains_p(L2Py, "from __future__ import annotations");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            AllOk = case al_truthy(ok1j) of
                                true ->
                                    case al_truthy(ok1t) of
                                        true ->
                                            case al_truthy(ok3g) of
                                                true ->
                                                    case al_truthy(ok4g) of
                                                        true ->
                                                            case al_truthy(okl1) of
                                                                true ->
                                                                    case al_truthy(Okm2) of
                                                                        true ->
                                                                            case al_truthy(Okl2) of true -> TxtOk; false -> nil end;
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
                            {values, AllOk, case al_truthy(AllOk) of
                            true -> "";
                            false -> ("m1-l2[1j=" ++ xar_okstr(ok1j, e1j) ++ " 1t=" ++ xar_okstr(ok1t, e1t) ++ " 3g=" ++ xar_okstr(ok3g, e3g) ++ " 4g=" ++ xar_okstr(ok4g, e4g) ++ " l1=" ++ xar_okstr(okl1, el1) ++ xar_st_m_flags(("m2")(Okm2), ("l2")(Okl2), ("txt")(TxtOk)) ++ "]")
                        end}
                        end
                    )
                end
            )
    end.

%% Verify extra review regressions: TS overlapping `:only` & inline-vs-external alias collision,
%% Go `ret-typed` 2-arg `if` + return-position generic ADT, and Python top-level annotated `let`.
% !caps: (!io !fs !exec !try)
xar_st_neon_adv_extra(Td) ->
    STsOnly = ("(module m1 (import path :only (join dir)) (def f () (join (dir \"a\") \"b\")))\n" ++ "(module m2 (import path :only (join base)) (def g () (join (base \"a\") \"c\")))\n" ++ "(import path :only (join))\n" ++ "(def main () (join \"x\" \"y\"))\n"),
    STsInex = ("(module a.b (export f) (def f () 1))\n" ++ "(import a.b :as s)\n" ++ "(module m1 (import ext.foo :as s) (def g () (s/h)))\n" ++ "(def main () (+ (s/f) (m1/g)))\n"),
    SGoRet = ("(data (GBox a) (GBox (v a)) (GEmpty))\n" ++ "(def pos-only ((x i64)) -> i64 (if (> x 0) x))\n" ++ "(def mk ((n i64)) -> (GBox i64) (if (> n 0) (GBox n) (GEmpty)))\n" ++ "(def mk-bare ((n i64)) -> (GBox i64) (if (> n 0) (GBox n) GEmpty))\n"),
    SPyLet = "(let (((x Foo) 7)) x)\n",
    Pt1 = xar_parse_lisp(STsOnly),
    Pt2 = xar_parse_lisp(STsInex),
    Pg = xar_parse_lisp(SGoRet),
    Pp = xar_parse_lisp(SPyLet),
    case (al_null(al_car(Pt1)) orelse
        al_null(al_car(Pt2)) orelse
        al_null(al_car(Pg)) orelse
        al_null(al_car(Pp))) of
        true -> {values, nil, "parse error in adv extra"};
        false ->
            T1Ts = xar_st_m_rs(STsOnly, al_cdr(Pt1), "ts", nil),
            T2Ts = xar_st_m_rs(STsInex, al_cdr(Pt2), "ts", nil),
            GGo = xar_st_m_rs(SGoRet, al_cdr(Pg), "go", nil),
            PPy = xar_st_m_rs(SPyLet, al_cdr(Pp), "py", nil),
            FT1 = xar_path_join(Td, "ex_t1.ts"),
            FT2 = xar_path_join(Td, "ex_t2.ts"),
            FGo = xar_path_join(Td, "ex_go.go"),
            write_file(FT1, T1Ts),
            write_file(FT2, T2Ts),
            write_file(FGo, GGo),
            {values, Okt1, Et1} = xar_validate_ts(FT1),
            {values, Okt2, Et2} = xar_validate_ts(FT2),
            {values, Okg, Eg} = xar_validate_go(FGo),
            xar_safe_unlink(FT1),
            xar_safe_unlink(FT2),
            xar_safe_unlink(FGo),
            Okp = xar_st_run_py(Td, "py top annotated let", PPy, "print(x)", "7"),
            TxtOk = case al_truthy(xar_st_m_chk(
                T1Ts,
                a__has("import { join, dir } from \"./path\";", "import { base } from \"./path\";"),
                a__no("import { join } from")
            )) of
                true ->
                    case al_truthy(xar_has_all(T2Ts, "import s = a.b;", "import * as s_2 from \"./ext/foo\";", "s_2.h()", "s.f()")) of
                        true ->
                            case al_truthy(xar_st_m_chk(
                                GGo,
                                a__has("panic(\"non-exhaustive\")", "return GBoxVariant[int64]{V: n}", "return GEmpty[int64]{}"),
                                a__no("return nil")
                            )) of
                                true ->
                                    xar_str_contains_p(PPy, "from __future__ import annotations");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            AllOk = case al_truthy(Okt1) of
                true ->
                    case al_truthy(Okt2) of
                        true ->
                            case al_truthy(Okg) of
                                true ->
                                    case al_truthy(Okp) of true -> TxtOk; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            {values, AllOk, case al_truthy(AllOk) of
    true -> "";
    false -> ("extra[t1=" ++ xar_okstr(Okt1, Et1) ++ " t2=" ++ xar_okstr(Okt2, Et2) ++ " go=" ++ xar_okstr(Okg, Eg) ++ xar_st_m_flags(("py")(Okp), ("txt")(TxtOk)) ++ "]")
end}
    end.

%% Verify flat statement-level and expression-position rendering for `os-let`, `os-try`, `let-result`, and `let-some`.
% local
% !caps: (!io !fs !exec !try)
xar_st_monadic_macros(Td) ->
    SMotd = ("(import os :as os)\n" ++ "(import macros :as mac)\n" ++ "(import result :as r)\n" ++ "(def read-motd ((ctx os/AppCtx)) -> os/OsProg\n" ++ "  (let ((root (os/os-bag-dir ctx \"root\"))\n" ++ "        (con (os/os-bag-console ctx \"console\")))\n" ++ "    (cond\n" ++ "      ((null root) (os/os-exit 1 \"missing root DirCap\"))\n" ++ "      ((null con) (os/os-exit 1 \"missing ConsoleCap\"))\n" ++ "      (t (os/os-let ((ro (os/os-attenuate-ro root))\n" ++ "                     (f (os/os-open-at ro \"etc/motd\" 1))\n" ++ "                     (txt (os/os-read f))\n" ++ "                     (_ (os/os-println con txt)))\n" ++ "           (os/os-try (w (os/os-write f \"tamper\"))\n" ++ "             (if (os/osres-ok w)\n" ++ "               (os/os-exit 2 \"unexpected write on RO handle\")\n" ++ "               (os/os-exit 0 (cat \"RO write denied: \" (os/osres-err w))))))))))\n" ++ "(def monadic-more ((a any) (b any) (x i64))\n" ++ "  (progn\n" ++ "    (mac/let-result (r/Ok r/Err) ((u a) (v b)) (r/Ok (+ u v)))\n" ++ "    (let-some ((u a) (_ b)) (r/Some (+ u 1)))\n" ++ "    (let ((e (let-result ((z a)) (+ z 1))))\n" ++ "      (list e (os/os-let x) (os/os-try x) (let-result x) (let-some x)))))\n"),
    Pm = xar_parse_lisp(SMotd),
    case al_null(al_car(Pm)) of
        true -> {values, nil, "parse error in monadic macros fixture"};
        false ->
            xar_st_m_render_src(
                SMotd,
                al_cdr(Pm),
                (rs("rust"))(py("py"), js("js"), ts("ts")),
                xar_with_py_js_check(
                    Td,
                    "monadic",
                    py,
                    js,
                    'py-ok',
                    'py-err',
                    'js-ok',
                    'js-err',
                    begin
                        FTs = xar_path_join(Td, "monadic.ts"),
                        write_file(FTs, ts),
                        {values, TsOk, TsErr} = xar_validate_ts(FTs),
                        xar_safe_unlink(FTs),
                        RsOk = xar_st_m_chk(
                            rs,
                            a__has(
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
                                "vec![e, os::os_let(x), os::os_try(x), let_result(x), let_some(x)]"
                            ),
                            a__no("os::os_let(ro(", "(|ro|")
                        ),
                        PyTxt = xar_has_all(
                            py,
                            "# os-let: sequential kernel requests (exits 1 on capability denial)",
                            "ro = os.os_step(os.os_attenuate_ro(root))",
                            "w = os.os_try(os.os_write(f, \"tamper\"))",
                            "u = unwrap_ok(a)",
                            "_ = unwrap_some(b)"
                        ),
                        JsTxt = xar_has_all(
                            js,
                            "const ro = os.osStep(os.osAttenuateRo(root));",
                            "const w = os.osTry(os.osWrite(f, \"tamper\"));",
                            "const u = unwrapOk(a);",
                            "const _ = unwrapSome(b);"
                        ),
                        AllOk = case al_truthy('py-ok') of
                            true ->
                                case al_truthy('js-ok') of
                                    true ->
                                        case al_truthy(TsOk) of
                                            true ->
                                                case al_truthy(RsOk) of
                                                    true ->
                                                        case al_truthy(PyTxt) of true -> JsTxt; false -> nil end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        {values, AllOk, case al_truthy(AllOk) of
                        true -> "";
                        false -> ("monadic[py=" ++ xar_okstr('py-ok', 'py-err') ++ " js=" ++ xar_okstr('js-ok', 'js-err') ++ " ts=" ++ xar_okstr(TsOk, TsErr) ++ xar_st_m_flags(("rs")(RsOk), ("pyt")(PyTxt), ("jst")(JsTxt)) ++ "]")
                    end}
                    end
                )
            )
    end.

%% Regression suite covering all adversarial review findings (H1-H6, M1-M4, L1-L2, plus rebase/extra fixes).
% !caps: (!io !fs !exec !try)
xar_st_neon_adv_12(Td) ->
    {values, Ok1, Err1} = xar_st_neon_adv_h1_h6(Td),
    {values, Ok2, Err2} = xar_st_neon_adv_m1_l2(Td),
    {values, Ok3, Err3} = xar_st_neon_adv_extra(Td),
    {values, Ok4, Err4} = xar_st_monadic_macros(Td),
    Ok = case al_truthy(Ok1) of
        true ->
            case al_truthy(Ok2) of
                true ->
                    case al_truthy(Ok3) of true -> Ok4; false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    xar_st_report(
        "neon-adv-12",
        Ok,
        case al_truthy(Ok) of
            true -> "H1-H6/M1-M4/L1-L2 + TS :only/inline-alias + Go ret-typed if/ADT + Py top-let + monadic macros ok";
            false -> (Err1 ++ " " ++ Err2 ++ " " ++ Err3 ++ " " ++ Err4)
        end
    ).

%% Render one self-test source across all seven targets, returning the views in
%% py/js/ts/rust/go/erl/compact order so one case can assert on every target at once.
xar_st_render_all7(Src, Forms) ->
    xar_st_m_render_src(
        Src,
        Forms,
        (py("py"))(js("js"), ts("ts"), rs("rust"), go("go"), er("erl"), cp(':cmp-src', nil)),
        al_vec([py, js, ts, rs, go, er, cp])
    ).

%% Live-validate the rendered views of one self-test source with python3, node, Node TS stripping,
%% rustc, gofmt and erlc, skipping only the Rust check for sources using unmodelled Rust helpers.
% !caps: (!io !fs !exec !try)
xar_st_validate_all7(Td, Tag, Rv, RustLive) ->
    FPy = xar_path_join(Td, (Tag ++ ".py")),
    FJs = xar_path_join(Td, (Tag ++ ".js")),
    FTs = xar_path_join(Td, (Tag ++ ".ts")),
    FRs = xar_path_join(Td, (Tag ++ ".rs")),
    FGo = xar_path_join(Td, (Tag ++ ".go")),
    write_file(FPy, al_at(Rv, 0)),
    write_file(FJs, al_at(Rv, 1)),
    write_file(FTs, al_at(Rv, 2)),
    write_file(FRs, al_at(Rv, 3)),
    write_file(FGo, al_at(Rv, 4)),
    {values, Okp, Ep} = xar_validate_py(FPy),
    {values, Okj, Ej} = xar_validate_js(FJs),
    {values, Okt, Et} = xar_validate_ts(FTs),
    {values, Okr, Er} = case al_truthy(RustLive) of
        true -> xar_validate_rust(FRs, Td);
        false -> {values, true, "SKIPPED-BY-CASE"}
    end,
    {values, Okg, Eg} = xar_validate_go(FGo),
    {values, Oke, Ee} = xar_st_check_erl_str(Td, al_at(Rv, 5)),
    xar_safe_unlink(FPy),
    xar_safe_unlink(FJs),
    xar_safe_unlink(FTs),
    xar_safe_unlink(FRs),
    xar_safe_unlink(FGo),
    {values, case al_truthy(Okp) of
    true ->
        case al_truthy(Okj) of
            true ->
                case al_truthy(Okt) of
                    true ->
                        case al_truthy(Okr) of
                            true ->
                                case al_truthy(Okg) of true -> Oke; false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
    false -> nil
end, (Tag ++ ": py=" ++ xar_okstr(Okp, Ep) ++ " js=" ++ xar_okstr(Okj, Ej) ++ " ts=" ++ xar_okstr(Okt, Et) ++ " rs=" ++ xar_okstr(Okr, Er) ++ " go=" ++ xar_okstr(Okg, Eg) ++ " erl=" ++ xar_okstr(Oke, Ee))}.

%% Assert that the rendered views of the bar-escaped slash struct/ADT reproducer name the right
%% struct record, enum and variants on every target (AdvRev-B R1 regression).
xar_st_w8_slash_adt_ok(Rv) ->
    case al_truthy(xar_has_all(al_at(Rv, 0), "class SDivA:", "class VDivA:", "class WDivA:", "DDivA = VDivA | WDivA")) of
        true ->
            case al_truthy(xar_has_all(al_at(Rv, 1), "class SDivA", "tag: \"VDivA\"", "tag: \"WDivA\"")) of
                true ->
                    case al_truthy(xar_has_all(al_at(Rv, 2), "export interface SDivA", "export type DDivA =", "tag: \"WDivA\"")) of
                        true ->
                            case al_truthy(xar_has_all(
                                al_at(Rv, 3),
                                "pub struct SDivA",
                                "pub enum DDivA",
                                "pub fn make_s_div_a",
                                "SDivA { x }",
                                "DDivA::VDivA(y)",
                                "DDivA::WDivA(z)"
                            )) of
                                true ->
                                    case (not al_truthy(xar_str_contains_p(al_at(Rv, 3), "VDivDDivA"))) of
                                        true ->
                                            case (not al_truthy(xar_str_contains_p(al_at(Rv, 3), "SDivA(x)"))) of
                                                true ->
                                                    case al_truthy(xar_has_all(al_at(Rv, 4), "type SDivA struct", "type VDivA struct", "type WDivA struct")) of
                                                        true ->
                                                            case al_truthy(xar_has_all(
                                                                al_at(Rv, 5),
                                                                "-record(s_div_a, {x})",
                                                                "#s_div_a{x = X}",
                                                                "{v_div_a, Y}",
                                                                "{w_div_a, Z}",
                                                                "make_s_div_a(10)"
                                                            )) of
                                                                true ->
                                                                    case (not al_truthy(xar_str_contains_p(al_at(Rv, 5), "#s__a{"))) of
                                                                        true ->
                                                                            case (not al_truthy(xar_str_contains_p(al_at(Rv, 5), "{a, Y}"))) of
                                                                                true ->
                                                                                    xar_has_all(
                                                                                        al_at(Rv, 6),
                                                                                        "(struct |S/a| (x i64))",
                                                                                        "(data |D/a| (|V/a| (y i64)) (|W/a| (z i64)))",
                                                                                        "(|make-S/a| 10)"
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
    end.

%% Assert that top-level slash names coexisting with a same-named `(module m ...)` resolve to the
%% top-level entity while genuine module members keep their module qualification (AdvRev-B R1b).
xar_st_w8_slash_mod_ok(Rv, Rva) ->
    case al_truthy(xar_has_all(al_at(Rv, 0), "class M__MyStruct:", "class MDivS:", "m__foo()")) of
        true ->
            case al_truthy(xar_has_all(al_at(Rv, 3), "pub struct MDivS", "MDivD::MDivV", "m::foo()")) of
                true ->
                    case (not al_truthy(xar_str_contains_p(al_at(Rv, 3), "MDivMDivD"))) of
                        true ->
                            case al_truthy(xar_has_all(al_at(Rv, 5), "-record(m_div_s, {x})", "#m_div_s{x = X}", "{m_div_v, Y}", "m__foo()")) of
                                true ->
                                    case al_truthy(xar_has_all(al_at(Rva, 0), "m_div_s_p(make_m_div_s(5))", "m_div_s_x(make_m_div_s(6))", "m__foo()")) of
                                        true ->
                                            case (not al_truthy(xar_str_contains_p(al_at(Rva, 0), "m__s_x"))) of
                                                true ->
                                                    case al_truthy(xar_has_all(al_at(Rva, 3), "m_div_s_x(make_m_div_s(6))", "m::foo()")) of
                                                        true ->
                                                            case (not al_truthy(xar_str_contains_p(al_at(Rva, 3), "m::s_x"))) of
                                                                true ->
                                                                    case al_truthy(xar_has_all(
                                                                        al_at(Rva, 5),
                                                                        "m_div_s_x(#m_div_s{x = Val}) -> Val.",
                                                                        "m_div_s_x(make_m_div_s(6))",
                                                                        "m__foo()"
                                                                    )) of
                                                                        true ->
                                                                            (not al_truthy(xar_str_contains_p(al_at(Rva, 5), "m__s_x")));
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

%% Rust `make-<struct>` constructors are synthesized rather than declared, so they must pass through the same
%% injective mangling as source names: two structs differing only in `-` vs `_`, and a user `make_x` def beside
%% `(struct x ...)`, must render as distinct `pub fn`s that `rustc` accepts (W8-Rev-BugTools-Merge R3).
% !caps: (!io !fs !exec !try)
xar_st_w8_ctor_mangle(Td) ->
    S4 = ("(struct a-b (x i64))\n" ++ "(struct a_b (y i64))\n" ++ "(def main () -> i64 42)\n"),
    S5 = ("(struct point (x i64))\n" ++ "(def make_point () -> i64 1)\n" ++ "(def main () -> i64 (make_point))\n"),
    P4 = xar_parse_lisp(S4),
    P5 = xar_parse_lisp(S5),
    case (al_null(al_car(P4)) orelse al_null(al_car(P5))) of
        true -> al_vec([nil, "parse error in w8 ctor-mangle case"]);
        false ->
            R4 = xar_st_m_rs(S4, al_cdr(P4), "rust", nil),
            R5 = xar_st_m_rs(S5, al_cdr(P5), "rust", nil),
            F4 = xar_path_join(Td, "w8_ctor4.rs"),
            F5 = xar_path_join(Td, "w8_ctor5.rs"),
            write_file(F4, R4),
            write_file(F5, R5),
            {values, Ok4, E4} = xar_validate_rust(F4, Td),
            {values, Ok5, E5} = xar_validate_rust(F5, Td),
            xar_safe_unlink(F4),
            xar_safe_unlink(F5),
            NamesOk = case al_truthy(xar_has_all(R4, "pub fn make_a_b(x: i64) -> AB", "pub fn make_a_b_2(y: i64) -> AB2")) of
                true ->
                    xar_has_all(R5, "pub fn make_point_2(x: i64) -> Point", "pub fn make_point() -> i64");
                false -> nil
            end,
            Ok = case al_truthy(Ok4) of
                true ->
                    case al_truthy(Ok5) of true -> NamesOk; false -> nil end;
                false -> nil
            end,
            al_vec([
                Ok,
                (xar_st_m_okstrs(("ctor-dash-underscore")(Ok4, E4), ("ctor-vs-userdef")(Ok5, E5)) ++ " distinct_names=" ++ xar_st_m_tf(NamesOk))
            ])
    end.

%% Verify bar-escaped slash type/struct names across all 7 targets plus module-qualified types and compact `|->|` return types.
% !caps: (!io !fs !exec !try)
xar_st_w8_bug_render(Td) ->
    S1 = "(type |T/a| (? i64))\n(struct |S/a| (x i64))\n(def main () -> i64 42)\n",
    S1m = ("(module m\n" ++ "  (export MyStruct)\n" ++ "  (struct MyStruct (v i64)))\n" ++ "(import m)\n" ++ "(type |m/a| (? i64))\n" ++ "(def take-s ((s m/MyStruct)) -> i64 1)\n" ++ "(def main () -> i64 42)\n"),
    S2 = ("(type (map-get a) (list a))\n" ++ "(def f ((x (map-get i64))) |->| (map-get i64) x)\n" ++ "(def g () -> (fn ((map-get i64)) (map-get i64))\n" ++ "  (lambda ((x (map-get i64))) |->| (map-get i64) x))\n" ++ "(def main () -> i64 (car (f (list 42))))\n"),
    S3 = ("(struct |S/a| (x i64))\n" ++ "(data |D/a| (|V/a| (y i64)) (|W/a| (z i64)))\n" ++ "(def f ((s |S/a|) (d |D/a|)) -> i64\n" ++ "  (+ (match s ((|S/a| x) x))\n" ++ "     (match d ((|V/a| y) y) ((|W/a| z) z))))\n" ++ "(def main () -> i64 (f (|make-S/a| 10) (|W/a| 20)))\n"),
    S3m = ("(module m\n" ++ "  (export MyStruct foo)\n" ++ "  (struct MyStruct (v i64))\n" ++ "  (def foo () -> i64 7))\n" ++ "(import m)\n" ++ "(struct |m/s| (x i64))\n" ++ "(data |m/D| (|m/V| (y i64)))\n" ++ "(def use-m ((s |m/s|) (d |m/D|)) -> i64\n" ++ "  (+ (match s ((|m/s| x) x)) (match d ((|m/V| y) y)) (m/foo)))\n" ++ "(def main () -> i64 (use-m (|make-m/s| 1) (|m/V| 3)))\n"),
    S3a = ("(struct |m/s| (x i64))\n" ++ "(module m\n" ++ "  (export foo)\n" ++ "  (def foo () -> i64 7))\n" ++ "(import m)\n" ++ "(def g () -> i64 (if (|m/s-p| (|make-m/s| 5)) (|m/s-x| (|make-m/s| 6)) (m/foo)))\n" ++ "(def main () -> i64 (g))\n"),
    P1 = xar_parse_lisp(S1),
    P1m = xar_parse_lisp(S1m),
    P2 = xar_parse_lisp(S2),
    P3 = xar_parse_lisp(S3),
    P3m = xar_parse_lisp(S3m),
    P3a = xar_parse_lisp(S3a),
    case (al_null(al_car(P1)) orelse
        al_null(al_car(P1m)) orelse
        al_null(al_car(P2)) orelse
        al_null(al_car(P3)) orelse
        al_null(al_car(P3m)) orelse
        al_null(al_car(P3a))) of
        true -> xar_st_report("w8-bug-render", nil, "parse error in w8-bug-render self-test");
        false ->
            xar_st_m_render_src(
                S1,
                al_cdr(P1),
                (r1_py("py"))(r1_js("js"), r1_ts("ts"), r1_rs("rust"), r1_go("go"), r1_er("erl")),
                xar_st_m_render_src(
                    S1m,
                    al_cdr(P1m),
                    (r1m_py("py"))(r1m_ts("ts"), r1m_rs("rust"), r1m_go("go")),
                    begin
                        R2Cmp = xar_st_m_rcmp_src(S2, al_cdr(P2), nil),
                        FPy = xar_path_join(Td, "w8_r1.py"),
                        FJs = xar_path_join(Td, "w8_r1.js"),
                        FTs = xar_path_join(Td, "w8_r1.ts"),
                        FRs = xar_path_join(Td, "w8_r1.rs"),
                        FGo = xar_path_join(Td, "w8_r1.go"),
                        FmTs = xar_path_join(Td, "w8_r1m.ts"),
                        FmRs = xar_path_join(Td, "w8_r1m.rs"),
                        FmGo = xar_path_join(Td, "w8_r1m.go"),
                        write_file(FPy, 'r1-py'),
                        write_file(FJs, 'r1-js'),
                        write_file(FTs, 'r1-ts'),
                        write_file(FRs, 'r1-rs'),
                        write_file(FGo, 'r1-go'),
                        write_file(FmTs, 'r1m-ts'),
                        write_file(FmRs, 'r1m-rs'),
                        write_file(FmGo, 'r1m-go'),
                        {values, Okp, Ep} = xar_validate_py(FPy),
                        {values, Okj, Ej} = xar_validate_js(FJs),
                        {values, Okt, Et} = xar_validate_ts(FTs),
                        {values, Okr, Er} = xar_validate_rust(FRs, Td),
                        {values, Okg, Eg} = xar_validate_go(FGo),
                        {values, Oke, Ee} = xar_st_check_erl_str(Td, 'r1-er'),
                        {values, Okmt, Emt} = xar_validate_ts(FmTs),
                        {values, Okmr, Emr} = xar_validate_rust(FmRs, Td),
                        {values, Okmg, Emg} = xar_validate_go(FmGo),
                        xar_safe_unlink(FPy),
                        xar_safe_unlink(FJs),
                        xar_safe_unlink(FTs),
                        xar_safe_unlink(FRs),
                        xar_safe_unlink(FGo),
                        xar_safe_unlink(FmTs),
                        xar_safe_unlink(FmRs),
                        xar_safe_unlink(FmGo),
                        Rv3 = xar_st_render_all7(S3, al_cdr(P3)),
                        Rv3m = xar_st_render_all7(S3m, al_cdr(P3m)),
                        Rv3a = xar_st_render_all7(S3a, al_cdr(P3a)),
                        {values, Ok3, E3} = xar_st_validate_all7(Td, "w8_s3", Rv3, true),
                        {values, Ok3m, E3m} = xar_st_validate_all7(Td, "w8_s3m", Rv3m, true),
                        {values, Ok3a, E3a} = xar_st_validate_all7(Td, "w8_s3a", Rv3a, nil),
                        T1Ok = case al_truthy(xar_has_all('r1-py', "type TDivA =", "class SDivA:")) of
                            true ->
                                case al_truthy(xar_has_all('r1-js', "TDivA", "class SDivA")) of
                                    true ->
                                        case al_truthy(xar_has_all('r1-ts', "export type TDivA =", "export interface SDivA")) of
                                            true ->
                                                case al_truthy(xar_has_all('r1-rs', "pub type TDivA =", "pub struct SDivA")) of
                                                    true ->
                                                        case al_truthy(xar_has_all('r1-go', "type TDivA =", "type SDivA struct")) of
                                                            true ->
                                                                ((not al_truthy(xar_str_contains_p('r1-py', "t.TDivA"))) andalso
                                                                    (not al_truthy(xar_str_contains_p('r1-rs', "t::TDivA"))) andalso
                                                                    (not al_truthy(xar_str_contains_p('r1-go', "t.TDivA"))));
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
                        TmOk = case al_truthy(xar_has_all('r1m-py', "type MDivA =", "M__MyStruct")) of
                            true ->
                                case al_truthy(xar_has_all('r1m-ts', "export type MDivA =", "m.MyStruct")) of
                                    true ->
                                        case al_truthy(xar_has_all('r1m-rs', "pub type MDivA =", "m::MyStruct")) of
                                            true ->
                                                xar_has_all('r1m-go', "type MDivA =", "M__MyStruct");
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        C2Ok = xar_st_m_chk(
                            R2Cmp,
                            a__has(
                                "(def f ((x (map-get i64))) |->| (map-get i64) x)",
                                "(lambda ((x (map-get i64))) |->| (map-get i64) x)"
                            ),
                            a__no("(get i64)")
                        ),
                        SaOk = xar_st_w8_slash_adt_ok(Rv3),
                        SmOk = xar_st_w8_slash_mod_ok(Rv3m, Rv3a),
                        Cm = xar_st_w8_ctor_mangle(Td),
                        CmOk = al_at(Cm, 0),
                        AllOk = case al_truthy(Okp) of
                            true ->
                                case al_truthy(Okj) of
                                    true ->
                                        case al_truthy(Okt) of
                                            true ->
                                                case al_truthy(Okr) of
                                                    true ->
                                                        case al_truthy(Okg) of
                                                            true ->
                                                                case al_truthy(Oke) of
                                                                    true ->
                                                                        case al_truthy(Okmt) of
                                                                            true ->
                                                                                case al_truthy(Okmr) of
                                                                                    true ->
                                                                                        case al_truthy(Okmg) of
                                                                                            true ->
                                                                                                case al_truthy(T1Ok) of
                                                                                                    true ->
                                                                                                        case al_truthy(TmOk) of
                                                                                                            true ->
                                                                                                                case al_truthy(C2Ok) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(Ok3) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(Ok3m) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(Ok3a) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(SaOk) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(SmOk) of true -> CmOk; false -> nil end;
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
                        end,
                        xar_st_report(
                            "w8-bug-render",
                            AllOk,
                            case al_truthy(AllOk) of
                                true -> "bar-escaped slash types, slash struct/ADT match patterns, slash-vs-module names across all 7 targets, compact |->| def/lambda and injectively mangled synthesized Rust make-* constructors ok";
                                false ->
                                    (xar_st_m_okstrs(
                                ("py")(Okp, Ep),
                                ("js")(Okj, Ej),
                                ("ts")(Okt, Et),
                                ("rs")(Okr, Er),
                                ("go")(Okg, Eg),
                                ("erl")(Oke, Ee),
                                ("mts")(Okmt, Emt),
                                ("mrs")(Okmr, Emr),
                                ("mgo")(Okmg, Emg)
                            ) ++ xar_st_m_flags(("t1")(T1Ok), ("tm")(TmOk), ("c2")(C2Ok)) ++ " [" ++ E3 ++ "] [" ++ E3m ++ "] [" ++ E3a ++ "]" ++ xar_st_m_flags(("sa")(SaOk), ("sm")(SmOk)) ++ " [" ++ al_at(Cm, 1) ++ "]")
                            end
                        )
                    end
                )
            )
    end.

%% Alien source exercising every Wave-T9A typing form: closed unions `(or T1 T2 ...)` (bare, nested,
%% generic, and inside `list`/`fn`/`pid`), typed actor handles `(pid M)`, and typed plus untyped
%% `&rest` variadics.
xar_st_t9a_src() ->
    ("(type IntOrStr (or i64 str))\n" ++ "(type IntWorker (pid i64))\n" ++ "(type (OrFirst a) (or a i64))\n" ++ "(type (PidOf a) (pid a))\n" ++ "(type UnionList (list (or i64 str)))\n" ++ "(type UnionFn (fn ((or i64 str)) (or i64 str)))\n" ++ "(type SymOrStr (or sym str))\n" ++ "(def t9a-tag ((x (or i64 str))) -> str\n" ++ "  (if (stringp x) \"str\" \"int\"))\n" ++ "(def t9a-echo-pid ((p (pid i64))) -> (pid i64) p)\n" ++ "(def t9a-pid-ok ((p (pid (or i64 str)))) -> bool\n" ++ "  (pidp p))\n" ++ "(def t9a-union-len ((xs (list (or i64 str)))) -> i64\n" ++ "  (len xs))\n" ++ "(def t9a-count-rest ((a i64) &rest (xs (list i64))) -> i64\n" ++ "  (+ a (len xs)))\n" ++ "(def t9a-str-rest (&rest (ss (list str))) -> i64\n" ++ "  (len ss))\n" ++ "(def t9a-plain-rest ((a i64) &rest xs) -> i64\n" ++ "  (+ a (len xs)))\n" ++ "(def (t9a-first-or a) ((x (or a i64))) -> (or a i64) x)\n" ++ "(def t9a-demo () -> i64\n" ++ "  (+ (+ (t9a-count-rest 1 2 3 4) (t9a-str-rest \"a\" \"b\"))\n" ++ "     (+ (+ (t9a-union-len (list 1 \"x\" 2)) (len (t9a-tag 7)))\n" ++ "        (t9a-plain-rest 5 7 8))))\n").

%% Fully typed Wave-T9A source whose Rust view is self-contained, so `rustc` can type-check the
%% rendered `AlienVal` union, `Pid<M>` handle, and `Vec<T>` variadic signatures for real.
xar_st_t9a_rs_src() ->
    ("(type IntOrStr (or i64 str))\n" ++ "(type IntWorker (pid i64))\n" ++ "(type (PidOf a) (pid a))\n" ++ "(type (OrFirst a) (or a i64))\n" ++ "(type Nested (or i64 (or str bool)))\n" ++ "(def t9a-rs-pid ((p (pid i64))) -> (pid i64) p)\n" ++ "(def t9a-rs-union ((x (or i64 str))) -> (or i64 str) x)\n" ++ "(def t9a-rs-rest ((a i64) &rest (xs (list i64))) -> i64 a)\n" ++ "(def t9a-rs-call () -> i64 (+ (t9a-rs-rest 1 2 3 4) (t9a-rs-rest 5)))\n").

%% Host-view shim supplying the ambient `Pid<M>` handle and `AlienVal` closed-union value the Rust
%% view is written against (the Rust target is a view over the host's value type, as `Val` already is).
xar_st_t9a_rs_shim() ->
    ("use core::marker::PhantomData;\n" ++ "#[derive(Debug, Clone, Copy, PartialEq, Eq)]\n" ++ "pub struct Pid<M>(pub i64, pub PhantomData<M>);\n" ++ "#[derive(Debug, Clone, PartialEq)]\n" ++ "pub struct AlienVal<T>(pub i64, pub PhantomData<T>);\n").

%% Python/JavaScript definitions for the Alien predicates the Wave-T9A source narrows unions with, so
%% the rendered views run end to end under python3 and node.
xar_st_t9a_py_tail() ->
    ("def stringp(x): return isinstance(x, str)\n" ++ "def pidp(x): return isinstance(x, int)\n" ++ "print(t9a_demo())\n").

%% Node tail defining the same narrowing predicates before invoking the rendered demo.
xar_st_t9a_js_tail() ->
    ("const stringp = (x) => typeof x === \"string\";\n" ++ "const pidp = (x) => typeof x === \"bigint\";\n" ++ "console.log(String(t9aDemo()));\n").

%% Assert the Python view renders unions as PEP 604 alternatives, typed actors as `Pid[M]`, and typed
%% `&rest` as a per-element `*xs: T` variadic (never the old `_rest` placeholder parameter).
xar_st_t9a_py_ok(Py) ->
    xar_st_m_chk(
        Py,
        a__has(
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
            "def t9a_first_or[A](x: A | int) -> A | int:"
        ),
        a__no(", _rest", "Or[")
    ).

%% Assert the JSDoc view spells unions as parenthesized alternatives, typed actors as `Pid<M>`, and
%% variadics with the native `...xs` rest form.
xar_st_t9a_js_ok(Js) ->
    xar_st_m_chk(
        Js,
        a__has(
            "@typedef {(bigint | string)} IntOrStr",
            "@typedef {Pid<bigint>} IntWorker",
            "@typedef {Pid<A>} PidOf",
            "@param {(bigint | string)} x",
            "@param {Pid<bigint>} p",
            "function t9aCountRest(a, ...xs)",
            "@param {...bigint} xs",
            "function t9aStrRest(...ss)",
            "function t9aPlainRest(a, ...xs)"
        ),
        a__no(", _rest")
    ).

%% Assert the TypeScript view renders unions as `T1 | T2` (parenthesized inside array element
%% position), typed actors as `Pid<M>`, and typed `&rest` as `...xs: readonly T[]`.
xar_st_t9a_ts_ok(Ts) ->
    xar_st_m_chk(
        Ts,
        a__has(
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
            "export function t9aPlainRest(a: bigint, ...xs: readonly unknown[]): bigint {"
        ),
        a__no(", _rest")
    ).

%% Assert the Rust view renders unions as a commented `AlienVal`, typed actors as `Pid<M>`, and typed
%% `&rest` as an owned `Vec<T>` tail.
xar_st_t9a_rs_ok(Rs) ->
    xar_has_all(
        Rs,
        "pub type IntOrStr = AlienVal<(i64, String)>;",
        "pub type IntWorker = Pid<i64>;",
        "pub type OrFirst<A> = AlienVal<(A, i64)>;",
        "pub type PidOf<A> = Pid<A>;",
        "pub type UnionList = Vec<AlienVal<(i64, String)>>;",
        "pub type SymOrStr = AlienVal<(Symbol, String)>;",
        "pub fn t9a_pid_ok(p: Pid<AlienVal<(i64, String)>>) -> bool {",
        "pub fn t9a_count_rest(a: i64, xs: Vec<i64>) -> i64 {",
        "pub fn t9a_str_rest(ss: Vec<String>) -> i64 {"
    ).

%% Assert the Go view documents unions in an `any` comment, instantiates the generic `AlPid[M]`
%% handle, and emits native `xs ...T` variadics.
xar_st_t9a_go_ok(GoOut) ->
    xar_st_m_chk(
        GoOut,
        a__has(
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
            "func t9aPlainRest(a int64, xs ...any) int64 {"
        ),
        a__no("type AlPid any")
    ).

%% Assert the Erlang view emits real `-type` attributes for unions, erases the message type of
%% `(pid M)` to `pid()`, and packs a variadic tail into the single list argument its arity declares.
xar_st_t9a_erl_ok(ErlOut) ->
    xar_st_m_chk(
        ErlOut,
        a__has(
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
            "t9a_plain_rest(5, [7, 8])"
        ),
        a__no("pid(integer())", "%% -type intorstr")
    ).

%% Extra Alien source pinning the two Wave-T9A spellings the shared fixture never reaches in the
%% C++20 view: the untyped `pid` handle (`AlPid<>`) and a nested union, which flattens into one
%% comment because C++ block comments do not nest.
xar_st_t9a_cpp_extra_src() ->
    ("(type AnyWorker pid)\n" ++ "(type Nested (or i64 (or str bool)))\n" ++ "(def t9a-cpp-any-pid ((p pid)) -> pid p)\n" ++ "(def t9a-cpp-nested ((x (or i64 (or str bool)))) -> (or i64 (or str bool)) x)\n").

%% Assert the C++20 view spells closed unions as an `AlVal` value plus an alternatives comment,
%% typed actors as the generic `AlPid<M>` handle, and a typed `&rest` tail as one
%% `const std::vector<T>&` parameter the call site fills with a braced list.
xar_st_t9a_cpp_ok(CppOut, CppX) ->
    case al_truthy(xar_st_m_chk(
        CppOut,
        a__has(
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
            "t9a_plain_rest(int64_t{5}, {int64_t{7}, int64_t{8}})"
        ),
        a__no("Or<", ", _rest", "using AlPid = int64_t;")
    )) of
        true ->
            xar_has_all(
                CppX,
                "using AnyWorker = AlPid<>;",
                "using Nested = AlVal /* int64_t | std::string | bool */;",
                "[[nodiscard]] AlPid<> t9a_cpp_any_pid(AlPid<> p) {"
            );
        false -> nil
    end.

%% Assert both compact rewriters round-trip every Wave-T9A form verbatim and still re-read as Alien.
xar_st_t9a_cmp_ok(CmpSrc, CmpAst) ->
    case (not al_null(al_car(xar_parse_lisp(CmpSrc)))) of
        true ->
            case (not al_null(al_car(xar_parse_lisp(CmpAst)))) of
                true ->
                    case al_truthy(xar_has_all(
                        CmpSrc,
                        "(type IntOrStr (or i64 str))",
                        "(type IntWorker (pid i64))",
                        "(type (OrFirst a) (or a i64))",
                        "(def t9a-pid-ok ((p (pid (or i64 str)))) -> bool",
                        "&rest (xs (list i64))",
                        "(def t9a-str-rest (&rest (ss (list str))) -> i64",
                        "(def t9a-plain-rest ((a i64) &rest xs) -> i64"
                    )) of
                        true ->
                            xar_has_all(
                                CmpAst,
                                "(type intorstr (or i64 str))",
                                "(type intworker (pid i64))",
                                "(type (orfirst a) (or a i64))",
                                "&rest (xs (list i64))",
                                "(def t9a-str-rest (&rest (ss (list str))) -> i64",
                                "(def t9a-plain-rest ((a i64) &rest xs) -> i64"
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check Wave-T9A closed unions, typed actor handles and variadics across the render targets.
%% Validate with host tools and confirm compact round-trip and Python/JS results.
% !caps: (!io !fs !exec)
xar_st_t9a_types_all_langs(Td) ->
    Src = xar_st_t9a_src(),
    RsSrc = xar_st_t9a_rs_src(),
    CxSrc = xar_st_t9a_cpp_extra_src(),
    Pres = xar_parse_lisp(Src),
    RsPres = xar_parse_lisp(RsSrc),
    CxPres = xar_parse_lisp(CxSrc),
    case (al_null(al_car(Pres)) orelse al_null(al_car(RsPres)) orelse al_null(al_car(CxPres))) of
        true -> xar_st_report("t9a-types-all-langs", nil, "parse error in t9a-types-all-langs fixtures");
        false ->
            Forms = al_cdr(Pres),
            RsForms = al_cdr(RsPres),
            CxForms = al_cdr(CxPres),
            xar_st_m_render_src(
                Src,
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust"), go_out(':go'), erl_out("erl"), cmp_src(':cmp-src'), cmp_ast(':cmp')),
                begin
                    RsLive = xar_st_m_rs(RsSrc, RsForms, "rust", nil),
                    CppOut = xar_st_m_rs(Src, Forms, "cpp", nil),
                    CppX = xar_st_m_rs(CxSrc, CxForms, "cpp", nil),
                    xar_with_py_js_check(
                        Td,
                        "t9aty",
                        py,
                        js,
                        'py-syn-ok',
                        'py-syn-err',
                        'js-syn-ok',
                        'js-syn-err',
                        xar_st_m_with_val(
                            Td,
                            (ts_ok('ts-err', "t9a_typing.ts", ts, "ts"))(go_ok('go-err', "t9a_typing.go", 'go-out', "go"), rs_ok('rs-err', "t9a_typing.rs", (xar_st_t9a_rs_shim() ++ RsLive), "rust"), erl_ok('erl-err', "alien_mod.erl", 'erl-out', "erl"), cpp_ok('cpp-err', "t9a_cpp.cpp", CppOut, "cpp"), cppx_ok('cppx-err', "t9a_cpp_x.cpp", CppX, "cpp")),
                            begin
                                Nodeb = xar_which_cached("node", Td),
                                {values, JsRun, JsDet} = xar_exec_expect(
                                    "node",
                                    Nodeb,
                                    [Nodeb, "-"],
                                    (js ++ "\n" ++ xar_st_t9a_js_tail()),
                                    "19",
                                    "t9a-types node",
                                    (Td ++ "/x")
                                ),
                                PyRun = xar_st_run_py(Td, "t9a-types python", py, xar_st_t9a_py_tail(), "19"),
                                PyChk = xar_st_t9a_py_ok(py),
                                JsChk = xar_st_t9a_js_ok(js),
                                TsChk = xar_st_t9a_ts_ok(ts),
                                RsChk = case al_truthy(xar_st_t9a_rs_ok(rs)) of
                                    true ->
                                        xar_has_all(
                                            RsLive,
                                            "pub type Nested = AlienVal<(i64, String, bool)>;",
                                            "pub fn t9a_rs_union(x: AlienVal<(i64, String)>) -> AlienVal<(i64, String)> {",
                                            "pub fn t9a_rs_pid(p: Pid<i64>) -> Pid<i64> {",
                                            "pub fn t9a_rs_rest(a: i64, xs: Vec<i64>) -> i64 {",
                                            "(t9a_rs_rest(1, vec![2, 3, 4]) + t9a_rs_rest(5, vec![]))"
                                        );
                                    false -> nil
                                end,
                                GoChk = xar_st_t9a_go_ok('go-out'),
                                ErlChk = xar_st_t9a_erl_ok('erl-out'),
                                CmpOk = xar_st_t9a_cmp_ok('cmp-src', 'cmp-ast'),
                                CppChk = xar_st_t9a_cpp_ok(CppOut, CppX),
                                Ok = case al_truthy('py-syn-ok') of
                                    true ->
                                        case al_truthy('js-syn-ok') of
                                            true ->
                                                case al_truthy('ts-ok') of
                                                    true ->
                                                        case al_truthy('go-ok') of
                                                            true ->
                                                                case al_truthy('rs-ok') of
                                                                    true ->
                                                                        case al_truthy('erl-ok') of
                                                                            true ->
                                                                                case al_truthy('cpp-ok') of
                                                                                    true ->
                                                                                        case al_truthy('cppx-ok') of
                                                                                            true ->
                                                                                                case al_truthy(PyRun) of
                                                                                                    true ->
                                                                                                        case al_truthy(JsRun) of
                                                                                                            true ->
                                                                                                                case al_truthy(PyChk) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(JsChk) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(TsChk) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(RsChk) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(GoChk) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(ErlChk) of
                                                                                                                                                            true ->
                                                                                                                                                                case al_truthy(CppChk) of true -> CmpOk; false -> nil end;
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
                                end,
                                xar_st_report(
                                    "t9a-types-all-langs",
                                    Ok,
                                    case al_truthy(Ok) of
                                        true -> ("closed unions, typed (pid M) actors and typed &rest across all 8 targets + py/js run=19 + TS/rustc/gofmt/erlc/g++ -std=c++20 + compact ok" ++ xar_live_skip_note(JsDet, ""));
                                        false ->
                                            (xar_st_m_okstrs(
                                        ("py-syn")('py-syn-ok', 'py-syn-err'),
                                        ("js-syn")('js-syn-ok', 'js-syn-err'),
                                        ("ts")('ts-ok', 'ts-err'),
                                        ("go")('go-ok', 'go-err'),
                                        ("rs")('rs-ok', 'rs-err'),
                                        ("erl")('erl-ok', 'erl-err'),
                                        ("cpp")('cpp-ok', 'cpp-err'),
                                        ("cppx")('cppx-ok', 'cppx-err')
                                    ) ++ " py-run=" ++ xar_st_m_tf(PyRun) ++ " js-run=" ++ case al_truthy(JsRun) of
                                        true -> "t";
                                        false -> ("nil(" ++ JsDet ++ ")")
                                    end ++ xar_st_m_flags(
                                        ("py")(PyChk),
                                        ("js")(JsChk),
                                        ("ts-c")(TsChk),
                                        ("rs-c")(RsChk),
                                        ("go-c")(GoChk),
                                        ("erl-c")(ErlChk),
                                        ("cpp-c")(CppChk),
                                        ("cmp")(CmpOk)
                                    ))
                                    end
                                )
                            end
                        )
                    )
                end
            )
    end.

%% Write one rendered C++20 test program to a temporary `.cpp` file, syntax-check via `g++ -std=c++20 -fsyntax-only`, and unlink it.
% !caps: (!io !fs !exec)
xar_st_cpp_check_one(Td, Stem, SrcCpp) ->
    xar_st_m_with_val(Td, (ok(err, (Stem ++ ".cpp"), SrcCpp, "cpp"))(), {values, ok, err}).

%% Self-test verifying the C++20 renderer across `cpp`/`c++`/`cxx` aliases, namespaces, structs, `std::variant` ADTs,
%% `std::optional`, `std::get_if` matching, infix/bitwise ops, `sexp(...)` GPU AST literals, docblocks, and `g++ -std=c++20`.
% !caps: (!io !fs !exec)
xar_st_cpp(Td) ->
    NormOk = ((xar_norm_lang("cpp") =:= "cpp") andalso
        (xar_norm_lang("c++") =:= "cpp") andalso
        (xar_norm_lang("cxx") =:= "cpp") andalso
        (xar_norm_lang("C++") =:= "cpp")),
    RichSrc = (";;; ============================================================================\n" ++ ";;; Section 1: Banner comment should NOT attach as docblock\n" ++ ";;; ============================================================================\n" ++ "(def no-banner-doc ((x i64)) -> i64 x)\n\n" ++ ";; Detached comment before blank line.\n\n" ++ "(def detached-doc ((x i64)) -> i64 x)\n\n" ++ ";; Core GPU and ADT module.\n" ++ "(module adt.core\n" ++ "  ;; Generic option sum type.\n" ++ "  (data (Option a) (None) (Some (val a)))\n" ++ "  ;; Recursive integer list.\n" ++ "  (data IntList (Nil) (Cons (head i64) (tail IntList)))\n" ++ "  ;; Shape ADT via deftype.\n" ++ "  (deftype Shape (Circle (r f64)) (Rect (w f64) (h f64)))\n" ++ "  ;; Boxed value struct.\n" ++ "  (struct (Box a) (val a))\n" ++ "  ;; Self-recursive node struct.\n" ++ "  (defstruct Node (id i64) (next Node))\n" ++ "  ;; Unwraps positive option values.\n" ++ "  ;; Falls back when None or non-positive.\n" ++ "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n" ++ "    (decreases fb)\n" ++ "    (match opt\n" ++ "      (None fb)\n" ++ "      ((Some v) :when (> v 0) v)\n" ++ "      ((Some _) fb)))\n" ++ "  ;; Optional lookup returning (? i64).\n" ++ "  (def safe-div ((a i64) (b i64)) -> (? i64)\n" ++ "    (if (= b 0) nil (/ a b)))\n" ++ "  ;; Bitwise and arithmetic helper.\n" ++ "  (def bit-mix ((a i64) (b i64)) -> i64\n" ++ "    (let* ((lo (fxand a 255))\n" ++ "           (hi (fxshl (fxor b 1) 4))\n" ++ "           (sh (fxshr hi 2))\n" ++ "           (xr (fxxor lo sh)))\n" ++ "      (+ (mod xr 97) (- a b))))\n" ++ "  ;; Computes grid dimensions as typed vector.\n" ++ "  (def launch-grid ((n i64) (bs i64)) -> (list i64)\n" ++ "    (list (/ (+ n (- bs 1)) bs) 1 1))\n" ++ "  ;; Pure macro inside module.\n" ++ "  (defmacro when-ok (c &rest body)\n" ++ "    `(if ,c (progn ,@body) nil)))\n\n" ++ "(import adt.core :as adt)\n\n" ++ ";; Mutual recursion forward-declaration test.\n" ++ "(def is-even ((n i64)) -> bool (if (= n 0) t (is-odd (- n 1))))\n" ++ "(def is-odd ((n i64)) -> bool (if (= n 0) nil (is-even (- n 1))))\n\n" ++ ";; Keyword mangling + effects + lambda + quoted GPU kernel AST.\n" ++ "(def foo-bar ((class i64) (template i64) (operator i64) (and i64)) -> i64 !io\n" ++ "  (let ((f (lambda (x) (+ x 1))))\n" ++ "    (progn\n" ++ "      (print (str (funcall f class)))\n" ++ "      (+ class template operator and))))\n" ++ "(def foo_bar (x) x)\n" ++ "(def gpu-kernel-ast () -> any\n" ++ "  '(def-kernel axpy\n" ++ "     ((alpha f32) (x (slice f32 global)) (out (slice f32 global mut)) (n i32))\n" ++ "     (:block (32 1 1))\n" ++ "     (let ((idx i64 (tid-x)))\n" ++ "       (if (< idx (cast i64 n))\n" ++ "         (put! out idx (* alpha (at x idx)))))))\n" ++ ";; Global entrypoint renamed safely away from C++ int ::main.\n" ++ "(def main () -> i64\n" ++ "  (let* (((opt (adt/Option i64)) (adt/Some (adt/box-val (adt/make-box 42))))\n" ++ "         ((v i64) (adt/unwrap-pos opt 0))\n" ++ "         (d (adt/safe-div v 2))\n" ++ "         (raw \"a\\nb\\t\\\"" ++ bytes_byte(255) ++ bytes_byte(128) ++ "ok\")\n" ++ "         (ast (gpu-kernel-ast)))\n" ++ "    (if (and (is-even 4) (!= v 0) (not (null d)) (not (null raw)) (not (null ast)))\n" ++ "      (+ v (adt/bit-mix 10 3))\n" ++ "      0)))\n"),
    Pres1 = xar_parse_lisp(xar_st_synthetic_src()),
    Pres2 = xar_parse_lisp(RichSrc),
    case (al_null(al_car(Pres1)) orelse al_null(al_car(Pres2))) of
        true -> xar_st_report("cpp-renderer", nil, "failed to parse cpp self-test sources");
        false ->
            CppSyn = xar_st_m_r(al_cdr(Pres1), "cpp", true),
            xar_st_m_render_src(
                RichSrc,
                al_cdr(Pres2),
                (cpp_rich("cpp"))(cpp_rich_ann("cpp", true)),
                begin
                    {values, Ok1, Err1} = xar_st_cpp_check_one(Td, "cpp_syn", CppSyn),
                    {values, Ok2, Err2} = xar_st_cpp_check_one(Td, "cpp_rich", 'cpp-rich'),
                    {values, Ok3, Err3} = xar_st_cpp_check_one(Td, "cpp_rich_ann", 'cpp-rich-ann'),
                    SynChk = xar_has_all(
                        CppSyn,
                        "// [Alien pure view (cpp)",
                        "#include <cstdint>",
                        "#include <variant>",
                        "#include <optional>",
                        "// Alien: ",
                        "struct Pt {",
                        "make_pt(",
                        "switch (al_int(",
                        "al_sym("
                    ),
                    RichChk = xar_st_m_chk(
                        'cpp-rich',
                        a__has(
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
                            "const int64_t "
                        ),
                        a__no("/// Section 1:", "/// Detached comment")
                    ),
                    DocChk = xar_has_all(
                        'cpp-rich',
                        "/// Core GPU and ADT module.\nnamespace adt::core {",
                        "/// Generic option sum type.\ntemplate <typename A = AlVal>\nstruct None",
                        "/// Boxed value struct.\ntemplate <typename A = AlVal>\nstruct Box",
                        "/// Unwraps positive option values.\n/// Falls back when None or non-positive.\n[[nodiscard]] int64_t unwrap_pos("
                    ),
                    AnnChk = xar_str_contains_p('cpp-rich-ann', "// Alien: "),
                    AllOk = case al_truthy(NormOk) of
                        true ->
                            case al_truthy(Ok1) of
                                true ->
                                    case al_truthy(Ok2) of
                                        true ->
                                            case al_truthy(Ok3) of
                                                true ->
                                                    case al_truthy(SynChk) of
                                                        true ->
                                                            case al_truthy(RichChk) of
                                                                true ->
                                                                    case al_truthy(DocChk) of true -> AnnChk; false -> nil end;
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
                        "cpp-renderer",
                        AllOk,
                        case al_truthy(AllOk) of
                            true -> ("g++ -std=c++20=" ++ xar_st_m_tf(Ok1) ++ "/" ++ xar_st_m_tf(Ok2) ++ "/" ++ xar_st_m_tf(Ok3) ++ ", cpp/c++/cxx norm, namespace/variant/optional/get_if/sexp/docblocks ok");
                            false ->
                                ("norm=" ++ xar_st_m_tf(NormOk) ++ xar_st_m_flags(
                            ("ok1")(Ok1),
                            ("ok2")(Ok2),
                            ("ok3")(Ok3),
                            ("syn")(SynChk),
                            ("rich")(RichChk),
                            ("doc")(DocChk),
                            ("ann")(AnnChk)
                        ) ++ " e1=" ++ Err1 ++ " e2=" ++ Err2 ++ " e3=" ++ Err3)
                        end
                    )
                end
            )
    end.

%% Alien source pinning the Wave-T9A renderer fixes: a type alias on a `&rest` binder (H14), narrowed
%% closed-union and nullable returns (H15), `&rest` lambdas packed at their call sites (H16), and
%% `(or T nil)` / `(or nil T)` canonicalized to the nullable wrapper (H17).
xar_st_t9a_fix_src() ->
    ("(type T9afIds (list i64))\n" ++ "(type T9afNullI (or i64 nil))\n" ++ "(type T9afScalar (or i64 str))\n" ++ "(def t9af-head-alias ((a i64) &rest (xs T9afIds)) -> i64 (fx+ a (len xs)))\n" ++ "(def t9af-or-nil ((x (or i64 nil))) -> i64 (if (null x) 0 x))\n" ++ "(def t9af-nil-or ((x (or nil str))) -> i64 (if (null x) 0 (string-length x)))\n" ++ "(def t9af-alias-nil ((x T9afNullI)) -> i64 (if (null x) 7 x))\n" ++ "(def t9af-narrow ((x (or i64 str))) -> i64 (if (stringp x) (string-length x) x))\n" ++ "(def t9af-alias-narrow ((x T9afScalar)) -> i64 (if (numberp x) x 0))\n" ++ "(def t9af-opt-union ((x (? (or i64 str)))) -> i64\n" ++ "  (cond ((null x) -1) ((stringp x) (string-length x)) (t x)))\n" ++ "(def t9af-lam ((n i64)) -> i64\n" ++ "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n" ++ "    (fx+ (funcall f n 1 2 3)\n" ++ "         (funcall (lambda ((a i64) &rest (ws (list i64))) -> i64 (fx+ a (len ws))) n 4 5))))\n" ++ "(def t9af-demo () -> i64\n" ++ "  (let* ((v1 (t9af-head-alias 1 2 3))\n" ++ "         (v2 (t9af-or-nil 4))\n" ++ "         (v3 (t9af-nil-or \"ab\"))\n" ++ "         (v4 (t9af-alias-nil 7))\n" ++ "         (v5 (t9af-narrow 9))\n" ++ "         (v6 (t9af-alias-narrow 5))\n" ++ "         (v7 (t9af-opt-union 8))\n" ++ "         (v8 (t9af-opt-union nil))\n" ++ "         (v9 (t9af-lam 1)))\n" ++ "    (fx+ v1 (fx+ v2 (fx+ v3 (fx+ v4 (fx+ v5 (fx+ v6 (fx+ v7 (fx+ v8 v9))))))))))\n").

%% Self-contained Wave-T9A fix source whose Rust view type-checks under `rustc` on its own: aliased
%% and plain `&rest` tails, nullable unions in both member orders, and packed `&rest` lambda calls.
xar_st_t9a_fix_rs_src() ->
    ("(type T9afRsIds (list i64))\n" ++ "(def t9af-rs-rest ((a i64) &rest (xs T9afRsIds)) -> i64 a)\n" ++ "(def t9af-rs-null ((x (or i64 nil))) -> (or nil i64) x)\n" ++ "(def t9af-rs-lam ((n i64)) -> i64\n" ++ "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 a)))\n" ++ "    (fx+ (funcall f n 1 2 3) (t9af-rs-rest n 4 5))))\n").

%% Wave-T9A closed-union regression source (`tests/regress/t9a_or_basic_ok.aln`) whose C++20 view must
%% pass `g++ -std=c++20 -fsyntax-only` with zero errors now that narrowed union returns convert.
xar_st_t9a_fix_or_src() ->
    ("(type Scalar (or i64 str))\n" ++ "(def wrap-i ((n i64)) -> (or i64 str) n)\n" ++ "(def wrap-s ((s str)) -> (or i64 str) s)\n" ++ "(def size ((x (or i64 str))) -> i64\n" ++ "  (if (stringp x) (string-length x) x))\n" ++ "(def nested ((x (or i64 (or str (or i64 sym))))) -> i64\n" ++ "  (cond ((stringp x) 1) ((symbolp x) 2) (t x)))\n" ++ "(def nullable ((x (? (or i64 str)))) -> i64\n" ++ "  (cond ((null x) -1) ((stringp x) (string-length x)) (t x)))\n" ++ "(def via-alias ((x Scalar)) -> i64\n" ++ "  (if (numberp x) x 0))\n" ++ "(def pick ((n i64)) -> (or i64 str)\n" ++ "  (cond ((> n 0) n) ((equal n 0) \"zero\") (t -1)))\n").

%% Python tail defining the narrowing predicates the fix fixture uses before printing the demo total.
xar_st_t9a_fix_py_tail() ->
    ("def stringp(x): return isinstance(x, str)\n" ++ "def numberp(x): return isinstance(x, int) and not isinstance(x, bool)\n" ++ "print(t9af_demo())\n").

%% Node tail defining the same predicates over the BigInt integer model before printing the total.
xar_st_t9a_fix_js_tail() ->
    ("const stringp = (x) => typeof x === \"string\";\n" ++ "const numberp = (x) => typeof x === \"bigint\";\n" ++ "console.log(String(t9afDemo()));\n").

%% Assert the Python view unwraps an aliased `&rest` element type and spells both nil-union orders
%% with `| None` instead of the dynamic `Any` fallback.
xar_st_t9a_fix_py_ok(Py) ->
    xar_st_m_chk(
        Py,
        a__has(
            "type T9afIds = list[int]",
            "type T9afNullI = int | None",
            "def t9af_head_alias(a: int, *xs: int) -> int:",
            "def t9af_or_nil(x: int | None) -> int:",
            "def t9af_nil_or(x: str | None) -> int:",
            "def t9af_opt_union(x: int | str | None) -> int:"
        ),
        a__no("T9afIds]", "*xs: T9afIds", "| Any")
    ).

%% Assert the JSDoc view documents the aliased variadic per element and both nil-union orders as
%% `| null`, never the dynamic `*` / `unknown` fallback.
xar_st_t9a_fix_js_ok(Js) ->
    xar_st_m_chk(
        Js,
        a__has(
            "@typedef {(bigint | null)} T9afNullI",
            "@param {bigint} a @param {...bigint} xs",
            "@param {(bigint | null)} x",
            "@param {(string | null)} x",
            "@param {((bigint | string) | null)} x"
        ),
        a__no("...T9afIds")
    ).

%% Assert the TypeScript view spells the aliased variadic as `...xs: readonly bigint[]` and the
%% nil unions as `T | null`.
xar_st_t9a_fix_ts_ok(Ts) ->
    xar_st_m_chk(
        Ts,
        a__has(
            "export type T9afNullI = bigint | null;",
            "export function t9afHeadAlias(a: bigint, ...xs: readonly bigint[]): bigint {",
            "export function t9afOrNil(x: bigint | null): bigint {",
            "export function t9afNilOr(x: string | null): bigint {"
        ),
        a__no("readonly T9afIds[]")
    ).

%% Assert the Rust view owns the aliased `&rest` tail as `Vec<i64>`, renders both nil-union orders as
%% `Option<T>`, and packs every variadic call (top level, let-bound lambda, inline lambda).
xar_st_t9a_fix_rs_ok(Rs, RsLive) ->
    case al_truthy(xar_st_m_chk(
        Rs,
        a__has(
            "pub type T9afIds = Vec<i64>;",
            "pub type T9afNullI = Option<i64>;",
            "pub fn t9af_head_alias(a: i64, xs: Vec<i64>) -> i64 {",
            "pub fn t9af_or_nil(x: Option<i64>) -> i64 {",
            "pub fn t9af_nil_or(x: Option<String>) -> i64 {",
            "f(n, vec![1, 2, 3])",
            "})(n, vec![4, 5])"
        ),
        a__no("Vec<T9afIds>")
    )) of
        true ->
            xar_has_all(
                RsLive,
                "pub fn t9af_rs_rest(a: i64, xs: Vec<i64>) -> i64 {",
                "pub fn t9af_rs_null(x: Option<i64>) -> Option<i64> {",
                "t9af_rs_rest(n, vec![4, 5])"
            );
        false -> nil
    end.

%% Assert the Go view keeps the aliased `&rest` tail as a native `...int64` variadic and renders both
%% nil-union orders as pointer nullables.
xar_st_t9a_fix_go_ok(GoOut) ->
    xar_st_m_chk(
        GoOut,
        a__has(
            "type T9afIds = []int64",
            "type T9afNullI = *int64",
            "func t9afHeadAlias(a int64, xs ...int64) int64 {",
            "func t9afOrNil(x *int64) int64 {",
            "func t9afNilOr(x *string) int64 {"
        ),
        a__no("...T9afIds")
    ).

%% Assert the Erlang view declares the nil unions through its `nil` alternative and packs every
%% `&rest` lambda call into the single list argument the rendered `fun` takes.
xar_st_t9a_fix_erl_ok(ErlOut) ->
    xar_has_all(
        ErlOut,
        "-type t9afnulli() :: integer() | nil.",
        "t9af_head_alias(1, [2, 3])",
        "F(N, [1, 2, 3])",
        "end)(N, [4, 5])"
    ).

%% Assert the C++20 view unwraps the aliased `&rest` element type, spells both nil-union orders as
%% `std::optional<T>`, narrows every dynamic return through `al_narrow`, and packs `&rest` lambdas.
xar_st_t9a_fix_cpp_ok(CppOut) ->
    xar_st_m_chk(
        CppOut,
        a__has(
            "using T9afIds = std::vector<int64_t>;",
            "using T9afNullI = std::optional<int64_t>;",
            "template <typename R, typename T> inline R al_narrow(T&& x) {",
            "[[nodiscard]] int64_t t9af_head_alias(int64_t a, const std::vector<int64_t>& xs) {",
            "[[nodiscard]] int64_t t9af_or_nil(std::optional<int64_t> x) {",
            "[[nodiscard]] int64_t t9af_nil_or(std::optional<std::string> x) {",
            "return al_narrow<int64_t>(x);",
            "f(n, {int64_t{1}, int64_t{2}, int64_t{3}})",
            "})(n, {int64_t{4}, int64_t{5}})"
        ),
        a__no("std::vector<T9afIds>")
    ).

%% Check the Wave-T9A rest-argument, union and nullable fixes across all eight targets.
%% Validate with host tools, covering aliases, narrowed C++20 returns and packed variadic lambdas.
% !caps: (!io !fs !exec)
xar_st_t9a_fixes(Td) ->
    Src = xar_st_t9a_fix_src(),
    RsSrc = xar_st_t9a_fix_rs_src(),
    OrSrc = xar_st_t9a_fix_or_src(),
    Pres = xar_parse_lisp(Src),
    RsPres = xar_parse_lisp(RsSrc),
    OrPres = xar_parse_lisp(OrSrc),
    case (al_null(al_car(Pres)) orelse al_null(al_car(RsPres)) orelse al_null(al_car(OrPres))) of
        true -> xar_st_report("t9a-fixes", nil, "parse error in t9a-fixes fixtures");
        false ->
            Forms = al_cdr(Pres),
            RsForms = al_cdr(RsPres),
            OrForms = al_cdr(OrPres),
            xar_st_m_render_src(
                Src,
                Forms,
                (py("py"))(js("js"), ts("ts"), rs("rust"), go_out(':go'), erl_out("erl"), cpp_out("cpp")),
                begin
                    RsLive = xar_st_m_rs(RsSrc, RsForms, "rust", nil),
                    OrCpp = xar_st_m_rs(OrSrc, OrForms, "cpp", nil),
                    CmpSrc = xar_st_m_rcmp_src(Src, Forms, #{}),
                    xar_with_py_js_check(
                        Td,
                        "t9afix",
                        py,
                        js,
                        'py-syn-ok',
                        'py-syn-err',
                        'js-syn-ok',
                        'js-syn-err',
                        xar_st_m_with_val(
                            Td,
                            (ts_ok('ts-err', "t9a_fix.ts", ts, "ts"))(go_ok('go-err', "t9a_fix.go", 'go-out', "go"), rs_ok('rs-err', "t9a_fix.rs", RsLive, "rust"), erl_ok('erl-err', "alien_mod.erl", 'erl-out', "erl"), cpp_ok('cpp-err', "t9a_fix_cpp.cpp", 'cpp-out', "cpp"), orc_ok('orc-err', "t9a_fix_or.cpp", OrCpp, "cpp")),
                            begin
                                Nodeb = xar_which_cached("node", Td),
                                {values, JsRun, JsDet} = xar_exec_expect(
                                    "node",
                                    Nodeb,
                                    [Nodeb, "-"],
                                    (js ++ "\n" ++ xar_st_t9a_fix_js_tail()),
                                    "44",
                                    "t9a-fixes node",
                                    (Td ++ "/x")
                                ),
                                PyRun = xar_st_run_py(Td, "t9a-fixes python", py, xar_st_t9a_fix_py_tail(), "44"),
                                PyChk = xar_st_t9a_fix_py_ok(py),
                                JsChk = xar_st_t9a_fix_js_ok(js),
                                TsChk = xar_st_t9a_fix_ts_ok(ts),
                                RsChk = xar_st_t9a_fix_rs_ok(rs, RsLive),
                                GoChk = xar_st_t9a_fix_go_ok('go-out'),
                                ErlChk = xar_st_t9a_fix_erl_ok('erl-out'),
                                CppChk = xar_st_t9a_fix_cpp_ok('cpp-out'),
                                CmpChk = xar_has_all(CmpSrc, "(type T9afNullI (or i64 nil))", "((a i64) &rest (xs T9afIds))"),
                                Ok = case al_truthy('py-syn-ok') of
                                    true ->
                                        case al_truthy('js-syn-ok') of
                                            true ->
                                                case al_truthy('ts-ok') of
                                                    true ->
                                                        case al_truthy('go-ok') of
                                                            true ->
                                                                case al_truthy('rs-ok') of
                                                                    true ->
                                                                        case al_truthy('erl-ok') of
                                                                            true ->
                                                                                case al_truthy('cpp-ok') of
                                                                                    true ->
                                                                                        case al_truthy('orc-ok') of
                                                                                            true ->
                                                                                                case al_truthy(PyRun) of
                                                                                                    true ->
                                                                                                        case al_truthy(JsRun) of
                                                                                                            true ->
                                                                                                                case al_truthy(PyChk) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(JsChk) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(TsChk) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(RsChk) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(GoChk) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(ErlChk) of
                                                                                                                                                            true ->
                                                                                                                                                                case al_truthy(CppChk) of true -> CmpChk; false -> nil end;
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
                                end,
                                xar_st_report(
                                    "t9a-fixes",
                                    Ok,
                                    case al_truthy(Ok) of
                                        true -> ("H14 aliased &rest elements, H15 narrowed union/nullable returns, H16 packed &rest lambdas, H17 (or T nil) nullables across all 8 targets + py/js run=44 + TS/gofmt/rustc/erlc/g++ -std=c++20 (t9a_or_basic_ok too)" ++ xar_live_skip_note(JsDet, ""));
                                        false ->
                                            (xar_st_m_okstrs(
                                        ("py-syn")('py-syn-ok', 'py-syn-err'),
                                        ("js-syn")('js-syn-ok', 'js-syn-err'),
                                        ("ts")('ts-ok', 'ts-err'),
                                        ("go")('go-ok', 'go-err'),
                                        ("rs")('rs-ok', 'rs-err'),
                                        ("erl")('erl-ok', 'erl-err'),
                                        ("cpp")('cpp-ok', 'cpp-err'),
                                        ("or-cpp")('orc-ok', 'orc-err')
                                    ) ++ " py-run=" ++ xar_st_m_tf(PyRun) ++ " js-run=" ++ case al_truthy(JsRun) of
                                        true -> "t";
                                        false -> ("nil(" ++ JsDet ++ ")")
                                    end ++ xar_st_m_flags(
                                        ("py")(PyChk),
                                        ("js")(JsChk),
                                        ("ts-c")(TsChk),
                                        ("rs-c")(RsChk),
                                        ("go-c")(GoChk),
                                        ("erl-c")(ErlChk),
                                        ("cpp-c")(CppChk),
                                        ("cmp")(CmpChk)
                                    ))
                                    end
                                )
                            end
                        )
                    )
                end
            )
    end.

%% Build a `depth`-deep nested `(pt-x (pt-x ... p))` Alien expression to verify O(N) rendering (C-C7 regression guard).
xar_st_cpp_nest_acc(Depth, Inner) ->
    case (Depth =< 0) of
        true -> Inner;
        false -> xar_st_cpp_nest_acc(al_wrap((Depth - 1)), ("(pt-x " ++ Inner ++ ")"))
    end.

%% Build the fixture for forward declarations, generic matches and closure captures.
% local
% -spec xar_st_cpp_regress_scope() -> string().
xar_st_cpp_regress_scope() ->
    (";; Trailing backslash comment should not splice the next line \\\n" ++ ";; Trailing backslash with spaces \\   \n" ++ "(def after-bs-doc ((x i64)) -> i64 (+ x 1))\n\n" ++ ";; C-C6: Forward references to def, defmacro, struct, data, type, and inferred multi-return.\n" ++ "(def call-fwd ((p LatePair)) -> i64\n" ++ "  (bind (a b) (late-mv (latepair-x p))\n" ++ "    (+ a b (late-mac 3))))\n" ++ "(type LateInt i64)\n" ++ "(struct LatePair (x LateInt) (y LateInt))\n" ++ "(def late-mv (n) (if (> n 0) (values n (+ n 1)) (values 0 0)))\n" ++ "(defmacro late-mac (v) (+ v 10))\n\n" ++ ";; C-C3 & C-H6: Generic ADT whose type params match variant names + nested generic ADT match.\n" ++ "(data (Result ok err) (Ok (val ok)) (Err (err err)))\n" ++ "(data (Option a) (None) (Some (val a)))\n" ++ "(def (result-unwrap-or ok err) ((r (Result ok err)) (d ok)) -> ok\n" ++ "  (match r ((Ok v) v) ((Err _) d)))\n" ++ "(def nested-gen-match ((o (Option (Result i64 str)))) -> i64\n" ++ "  (match o (None -1) ((Some r) (match r ((Ok n) n) ((Err _) -2)))))\n\n" ++ ";; C-C1: Guarded or-pattern with 4 bindings (>120 bytes, must not truncate with ...).\n" ++ "(struct Quad (alpha-field i64) (beta-field i64) (gamma-field i64) (delta-field i64))\n" ++ "(def guarded-or-long ((q Quad)) -> i64\n" ++ "  (match q\n" ++ "    ((or (Quad alpha-field beta-field gamma-field delta-field)\n" ++ "         (Quad delta-field gamma-field beta-field alpha-field))\n" ++ "     :when (> (+ alpha-field beta-field gamma-field delta-field) 10)\n" ++ "     (+ alpha-field beta-field gamma-field delta-field))\n" ++ "    (_ 0)))\n\n" ++ ";; C-C4 & C-C5: Top-level init lambda uses [] and escaping closure captures by value [=].\n" ++ "(defvar top-val (let ((a 20)) (+ a 22)))\n" ++ "(def make-adder ((k i64)) -> (fn (i64) i64)\n" ++ "  (lambda ((x i64)) -> i64 (+ x k)))\n" ++ "(def use-future ((k i64)) (force (future (+ k 5))))\n" ++ "(+ 1 2)\n\n").

%% Build arithmetic, recursive-type and escaping regressions for the C++20 fixture.
% local
% -spec xar_st_cpp_regress_values(string(), string()) -> string().
xar_st_cpp_regress_values(NulStr, BidiRlo) ->
    (";; C-H1 & C-H2 + MEDIUM-3: 64-bit literals, floored div/mod, 61-bit fixnum wrap, masked shifts.\n" ++ "(def arith-check () -> i64\n" ++ "  (let* ((big (+ 2000000000 2000000000))\n" ++ "         (sh (fxshl 1 40))\n" ++ "         (d1 (/ -7 2))\n" ++ "         (m1 (mod -7 2))\n" ++ "         (d2 (/ 7 -2))\n" ++ "         (m2 (mod 7 -2))\n" ++ "         (ms1 (fxshl 1 65))\n" ++ "         (ms2 (fxshr -16 66))\n" ++ "         (ms3 (fxshl 1 62))\n" ++ "         (ms4 (fxshl 1 -1))\n" ++ "         (ms5 (fxshl 1 60))\n" ++ "         (ms6 (fxshr -16 -62))\n" ++ "         (wrap-add (fx+ 1152921504606846975 1))\n" ++ "         (wrap-neg (fx- -1152921504606846976))\n" ++ "         (wrap-div (fx/ -1152921504606846976 -1))\n" ++ "         (plain-neg (- -1152921504606846976)))\n" ++ "    (if (and (= big 4000000000) (= sh 1099511627776)\n" ++ "             (= d1 -4) (= m1 1) (= d2 -4) (= m2 -1)\n" ++ "             (= ms1 2) (= ms2 -4) (= ms3 0) (= ms4 0)\n" ++ "             (= ms5 -1152921504606846976) (= ms6 -4)\n" ++ "             (= wrap-add -1152921504606846976)\n" ++ "             (= wrap-neg -1152921504606846976)\n" ++ "             (= wrap-div -1152921504606846976)\n" ++ "             (= plain-neg 1152921504606846976))\n" ++ "      1 0)))\n\n" ++ ";; C-H3: Integer switch on static i64 and dynamic AlVal (non-int must NOT hit case 0).\n" ++ "(def case-i64 ((k i64)) -> i64\n" ++ "  (case k (0 100) (2 200) (else 300)))\n" ++ "(def case-dyn (k) -> i64\n" ++ "  (case k (0 100) (2 200) (else 300)))\n\n" ++ ";; C-H4: Empty string and empty map are truthy; only nil/false are falsy.\n" ++ "(def truthy-check () -> i64\n" ++ "  (if (and (not (null \"\")) (not (null (map))) (not (null 0))\n" ++ "           (null nil) (= (if \"\" 1 0) 1) (= (if (map) 1 0) 1))\n" ++ "    1 0))\n\n" ++ ";; C-H5: Recursive struct (AlBox + ->), recursive ADT, and forward sibling struct.\n" ++ "(struct Chain (id i64) (next Chain))\n" ++ "(data IList (INil) (ICons (hd i64) (tl IList)))\n" ++ "(struct Outer (in Inner))\n" ++ "(struct Inner (v i64))\n" ++ "(def sum-ilist ((xs IList)) -> i64\n" ++ "  (match xs (INil 0) ((ICons h tl) (+ h (sum-ilist tl)))))\n" ++ "(def chain-second ((c Chain)) -> i64 (chain-id (chain-next c)))\n" ++ "(def outer-val ((o Outer)) -> i64 (inner-v (outer-in o)))\n\n" ++ ";; C-H7: Keyword symbols in expressions and match arms.\n" ++ "(def kw-check ((k sym)) -> i64\n" ++ "  (match k (:code 10) (:ok 20) (_ 0)))\n" ++ "(def kw-val () -> sym :code)\n\n" ++ ";; C-H8: Slash defs, C macros, qualified preds, shadowed top-level dedup.\n" ++ "(module submod\n" ++ "  (data Leaf (MkLeaf (x i64)))\n" ++ "  (def val () -> i64 5))\n" ++ "(def |submod/extra| () -> i64 9)\n" ++ "(def macro-names ((errno i64) (NULL i64) (EOF i64) (stdin i64) (SIZE_MAX i64)) -> i64\n" ++ "  (+ errno NULL EOF stdin SIZE_MAX))\n" ++ "(def check-sub-pred (x) -> bool (submod/mkleaf-p x))\n" ++ "(def dup-fn () -> i64 1)\n" ++ "(def dup-fn () -> i64 2)\n\n" ++ ";; C-H9 & C-M1..C-M4: Empty data, 1-var bind, mutable nil/bind/match, (or) bool, al_eq match, NUL/??/bidi, single-eval cmp.\n" ++ "(data Empty)\n" ++ "(def nil-ens () -> (? i64) (ensures (null result)) nil)\n" ++ "(def noreturn-check ((b bool)) -> i64 !io\n" ++ "  (if b (return-val 1) (if nil (error \"boom\") 42)))\n" ++ "(def mut-checks () -> i64\n" ++ "  (let ((x nil) (calls 0))\n" ++ "    (setq x 7)\n" ++ "    (bind (b1) 35\n" ++ "      (setq b1 (+ b1 1))\n" ++ "      (let* ((mres (let ((orig 10))\n" ++ "                     (match orig (v (setq orig 99) (setq v (+ v 1)) v))))\n" ++ "             (or-res (if (or) 1 2))\n" ++ "             (eq-res (match \"hi\" (0 1) (\"hi\" 2) (_ 3)))\n" ++ "             (cmp-ok (< 0 (progn (setq calls (+ calls 1)) 5) 10))\n" ++ "             (nul-s \"" ++ NulStr ++ "\")\n" ++ "             (tri-s \"??=??/\")\n" ++ "             (bidi-s \"x" ++ BidiRlo ++ "y\"))\n" ++ "        (if (and (= x 7) (= b1 36) (= mres 11) (= or-res 2) (= eq-res 2)\n" ++ "                 cmp-ok (= calls 1) (= (len nul-s) 3) (= (byte nul-s 2) 98)\n" ++ "                 (= (len tri-s) 6) (> (len bidi-s) 2))\n" ++ "          1 0)))))\n\n").

%% Build the remaining C++20 fixture for conversions, recursive variants and mixed returns.
% local
% -spec xar_st_cpp_regress_interop() -> string().
xar_st_cpp_regress_interop() ->
    (";; Opus audit HIGH-1..2 & MEDIUM-1..4 regressions.\n" ++ ";; HIGH-1: equal/eq with nil and strings must not trigger -Wnonnull or SEGV in string_view(nullptr).\n" ++ "(def nil-eq-check ((s str)) -> i64\n" ++ "  (if (and (equal nil nil) (not (equal s nil)) (not (equal nil s))\n" ++ "           (eq nil nil) (not (eq s nil)) (not (eq nil s)))\n" ++ "    1 0))\n" ++ ";; HIGH-2: ternary with dynamic AlVal vs int64_t must not be ambiguous.\n" ++ "(def dyn-id (x) x)\n" ++ "(def tern-alval ((n i64)) -> i64\n" ++ "  (let* ((y (dyn-id n))\n" ++ "         (z (if (= y 0) 7 y)))\n" ++ "    z))\n" ++ ";; MEDIUM-1: module calling later top-level helper + top-level struct referencing later module type.\n" ++ "(module mod-top-fwd\n" ++ "  (def call-late ((x i64)) -> i64 (late-top-helper x)))\n" ++ "(def pre-mod-fn ((x i64)) -> i64 (+ x 1))\n" ++ "(module mod-mid-ty\n" ++ "  (struct MidInner (v i64))\n" ++ "  (def mk-mid ((x i64)) -> MidInner (make-midinner x)))\n" ++ "(struct UsesMid (in mod-mid-ty/MidInner))\n" ++ "(def late-top-helper ((x i64)) -> i64 (+ x 100))\n" ++ "(def read-uses-mid ((u UsesMid)) -> i64 (mod-mid-ty/midinner-v (usesmid-in u)))\n" ++ ";; MEDIUM-2: 1-var bind from tuple/multi-value extracts std::get<0>.\n" ++ "(def two-vals () (values 1 2))\n" ++ "(def bind-one-mv () -> i64\n" ++ "  (bind (a) (two-vals)\n" ++ "    (bind (b) (values 10 20)\n" ++ "      (+ a b))))\n" ++ ";; MEDIUM-4: concrete & generic recursive binary trees with recursive first field + 1-field nested variant.\n" ++ "(data T2 (L2) (N2 (l T2) (v i64) (r T2)))\n" ++ "(def build2 ((n i64)) -> T2\n" ++ "  (if (<= n 0) (L2) (N2 (build2 (- n 1)) n (L2))))\n" ++ "(def sum2 ((t T2)) -> i64\n" ++ "  (match t ((L2) 0) ((N2 l v r) (+ (sum2 l) v (sum2 r)))))\n" ++ "(data (Tree a) (TLeaf) (TBranch (l (Tree a)) (v a) (r (Tree a))))\n" ++ "(def build-tree ((n i64)) -> (Tree i64)\n" ++ "  (if (<= n 0) (TLeaf) (TBranch (build-tree (- n 1)) n (TLeaf))))\n" ++ "(def (sum-tree a) ((t (Tree a))) -> i64\n" ++ "  (match t ((TLeaf) 0) ((TBranch l v r) (+ (sum-tree l) (int v) (sum-tree r)))))\n" ++ "(data Expr (Lit (n i64)) (Neg (inner Expr)))\n" ++ "(def eval-expr ((e Expr)) -> i64\n" ++ "  (match e ((Lit n) n) ((Neg inner) (- (eval-expr inner)))))\n" ++ "(def double-neg () -> i64 (eval-expr (Neg (Neg (Lit 42)))))\n" ++ ";; R12 AlVal multi-value mixed if + len on AlVal holding std::string.\n" ++ "(def mv-mixed-if ((c bool)) -> i64\n" ++ "  (bind (a) (if c (values 10 20) 30) a))\n" ++ "(def mv-mixed-if-str ((c bool)) -> i64\n" ++ "  (bind (a) (if c (values \"hello\" 20) \"yo\") (len a)))\n" ++ "(def mv-mixed-if-het ((c bool)) -> i64\n" ++ "  (bind (a) (if c (values (dyn-id \"hello\") 20) \"yo\") (len a)))\n" ++ "(def len-alval-str ((s str)) -> i64\n" ++ "  (let ((z (dyn-id s))) (len z)))\n" ++ "(def len-alval-vec () -> i64\n" ++ "  (let ((z (dyn-id (vec 1 2 3)))) (len z)))\n" ++ "(def len-alval-map () -> i64\n" ++ "  (let ((z (dyn-id (map \"a\" 1 \"b\" 2)))) (len z)))\n" ++ "(def equal-nan-f () -> bool\n" ++ "  (let ((n (f64/ 0.0 0.0))) (equal n n)))\n" ++ "(def ret-mv-single () -> i64 (values 77 88))\n" ++ "(def packed-tup () -> (tuple i64 i64) (vec 7 8))\n" ++ "(def hide-val (x) x)\n" ++ "(def check-tup-not-int () -> bool (eq (hide-val (packed-tup)) 7))\n").

%% Build the C++20 driver that executes the fixture and checks each expected result.
% local
% -spec xar_st_cpp_regress_driver() -> string().
xar_st_cpp_regress_driver() ->
    ("\n#include <cstdio>\n" ++ "int main() {\n" ++ "  int ok = 1;\n" ++ "  ok &= (after_bs_doc(41) == 42);\n" ++ "  ok &= (call_fwd(make_latepair(5, 0)) == 24);\n" ++ "  ok &= (result_unwrap_or(Result<int64_t, std::string>(Ok<int64_t, std::string>{42}), int64_t{0}) == 42);\n" ++ "  ok &= (nested_gen_match(Option<Result<int64_t, std::string>>(Some<Result<int64_t, std::string>>{Ok<int64_t, std::string>{77}})) == 77);\n" ++ "  ok &= (guarded_or_long(make_quad(1, 2, 3, 5)) == 11);\n" ++ "  ok &= (guarded_or_long(make_quad(1, 1, 1, 1)) == 0);\n" ++ "  ok &= (al_int(top_val) == 42);\n" ++ "  auto add30 = make_adder(30);\n" ++ "  ok &= (add30(12) == 42);\n" ++ "  ok &= (al_int(use_future(37)) == 42);\n" ++ "  ok &= (arith_check() == 1);\n" ++ "  ok &= (case_i64(0) == 100 && case_i64(2) == 200 && case_i64(9) == 300);\n" ++ "  ok &= (case_dyn(int64_t{2}) == 200 && case_dyn(AlVal(int64_t{2})) == 200 && case_dyn(AlVal(\"hi\")) == 300 && case_dyn(AlVal(nullptr)) == 300);\n" ++ "  ok &= (truthy_check() == 1);\n" ++ "  ok &= (chain_second(make_chain(10, make_chain(20, nullptr))) == 20);\n" ++ "  ok &= (sum_ilist(ICons{10, ICons{32, INil{}}}) == 42);\n" ++ "  ok &= (outer_val(make_outer(make_inner(88))) == 88);\n" ++ "  ok &= (kw_check(kw_val()) == 10 && kw_check(al_sym(\":ok\")) == 20);\n" ++ "  ok &= (submod_div_extra() == 9 && submod::val() == 5);\n" ++ "  ok &= (macro_names(1, 2, 3, 4, 5) == 15);\n" ++ "  ok &= (check_sub_pred(submod::MkLeaf{3}) && !check_sub_pred(int64_t{3}));\n" ++ "  ok &= (dup_fn() == 2);\n" ++ "  Empty e_val{}; (void)e_val;\n" ++ "  ok &= (!nil_ens().has_value());\n" ++ "  ok &= (mut_checks() == 1);\n" ++ "  ok &= (nil_eq_check(\"hi\") == 1);\n" ++ "  ok &= (tern_alval(0) == 7 && tern_alval(5) == 5);\n" ++ "  ok &= (mod_top_fwd::call_late(5) == 105 && pre_mod_fn(41) == 42 && read_uses_mid(make_usesmid(mod_mid_ty::mk_mid(33))) == 33);\n" ++ "  ok &= (bind_one_mv() == 11);\n" ++ "  ok &= (sum2(build2(4)) == 10 && sum_tree(build_tree(4)) == 10 && double_neg() == 42);\n" ++ "  ok &= (mv_mixed_if(true) == 10 && mv_mixed_if(false) == 30);\n" ++ "  ok &= (mv_mixed_if_str(true) == 5 && mv_mixed_if_str(false) == 2);\n" ++ "  ok &= (mv_mixed_if_het(true) == 5 && mv_mixed_if_het(false) == 2);\n" ++ "  ok &= (len_alval_str(\"hello!\") == 6 && len_alval_str(std::string(\"a\\0b\", 3)) == 3 && len_alval_str(\"\") == 0);\n" ++ "  ok &= (len_alval_vec() == 3 && len_alval_map() == 2 && !equal_nan_f());\n" ++ "  ok &= (ret_mv_single() == 77);\n" ++ "  ok &= (!check_tup_not_int());\n" ++ "  std::printf(ok ? \"CPP20_REGRESS_OK\\n\" : \"CPP20_REGRESS_FAIL\\n\");\n" ++ "  return ok ? 0 : 1;\n" ++ "}\n").

%% Check C++20 regression text, execution under both host compilers, and deep-render time.
% !caps: (!io !fs !exec)
xar_st_cpp_regress(Td) ->
    BidiRlo = (bytes_byte(226) ++ bytes_byte(128) ++ bytes_byte(174)),
    NulStr = ("a" ++ bytes_byte(0) ++ "b"),
    RegSrc = (xar_st_cpp_regress_scope() ++ xar_st_cpp_regress_values(NulStr, BidiRlo) ++ xar_st_cpp_regress_interop()),
    DriverCpp = xar_st_cpp_regress_driver(),
    DosSrc = ("(struct Pt (x Pt))\n(def deep ((p Pt)) " ++ xar_st_cpp_nest_acc(24, "p") ++ ")\n"),
    PresReg = xar_parse_lisp(RegSrc),
    PresDos = xar_parse_lisp(DosSrc),
    case (al_null(al_car(PresReg)) orelse al_null(al_car(PresDos))) of
        true -> xar_st_report("cpp-regress", nil, "failed to parse cpp-regress sources");
        false ->
            T0 = sys_time_ns(),
            DosOk = begin
                DosCpp = xar_st_m_r(al_cdr(PresDos), "cpp", nil),
                Ms = xar_ms_since(T0),
                case (Ms < 250) of true -> xar_str_contains_p(DosCpp, "p.x->x->x"); false -> nil end
            end,
            RegRes = begin
                CppCode = xar_st_m_rs(RegSrc, al_cdr(PresReg), "cpp", true),
                CppCode
            end,
            DunderKw = xar_cpp_kw_map(),
            DunderOk = ((xar_cpp_sanitize_ident("a__b", DunderKw) =:= "a_x_b") andalso
                (xar_cpp_sanitize_ident("a___b", DunderKw) =:= "a_x_x_b") andalso
                (xar_cpp_sanitize_ident("a____b", DunderKw) =:= "a_x_x_x_b") andalso
                (string_find(xar_cpp_sanitize_ident("a_____b", DunderKw), "__", 0) < 0)),
            TxtOk = case al_truthy(DunderOk) of
                true ->
                    xar_st_m_chk(
                        RegRes,
                        a__has(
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
                            "// effects: !io"
                        ),
                        a__no("... return", "__xar_", "__v")
                    );
                false -> nil
            end,
            Cp = xar_path_join(Td, "cpp_regress.cpp"),
            write_file(Cp, (RegRes ++ DriverCpp)),
            {values, GOk, GErr} = xar_compile_run_cpp("g++", Cp, Td, "CPP20_REGRESS_OK\n"),
            {values, COk, CErr} = xar_compile_run_cpp("clang++", Cp, Td, "CPP20_REGRESS_OK\n"),
            xar_safe_unlink(Cp),
            AllOk = case al_truthy(DosOk) of
                true ->
                    case al_truthy(TxtOk) of
                        true ->
                            case al_truthy(GOk) of true -> COk; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            xar_st_report(
                "cpp-regress",
                AllOk,
                case al_truthy(AllOk) of
                    true -> ("g++(-Werror)=" ++ xar_okstr(GOk, GErr) ++ " clang++(-Werror)=" ++ xar_okstr(COk, CErr) ++ ", C-C1..C-C7/C-H1..C-H9/C-M1..C-M4 exec & depth-24 O(N) ok");
                    false -> ("dos=" ++ xar_st_m_tf(DosOk) ++ " txt=" ++ xar_st_m_tf(TxtOk) ++ " g++=" ++ xar_okstr(GOk, GErr) ++ " clang++=" ++ xar_okstr(COk, CErr) ++ " ge=" ++ GErr ++ " ce=" ++ CErr)
                end
            )
    end.

%% Verify live py/js/go parity for nil-length, IEEE NaN self-equality in scalars and shared containers,
%% and Go AlPair length and structural equality over slice-bearing pairs.
% !caps: (!io !fs !exec !try)
xar_st_audit_len_nan(Td) ->
    Src = ("(def sem-len-nan ()\n" ++ "  (let* ((n (f64/ 0.0 0.0))\n" ++ "         (xs (list n)))\n" ++ "    (list (len nil) (len (list 1 2)) (equal n n) (equal xs xs))))\n"),
    GoSrc = ("(def go-pair-chk () -> i64\n" ++ "  (let ((p (cons 1 (cons 2 nil)))\n" ++ "        (q1 (cons (list 1 2) nil))\n" ++ "        (q2 (cons (list 1 2) nil)))\n" ++ "    (if (equal q1 q2) (+ (len p) 10) (len p))))\n"),
    P1 = xar_parse_lisp(Src),
    P2 = xar_parse_lisp(GoSrc),
    case (al_null(al_car(P1)) orelse al_null(al_car(P2))) of
        true -> xar_st_report("audit-len-nan", nil, "parse error");
        false ->
            xar_st_m_render(
                al_cdr(P1),
                (py("py"))(js("js")),
                begin
                    GoOut = xar_st_m_rgo(GoSrc, al_cdr(P2), nil),
                    Pyb = xar_which_cached("python3", Td),
                    Nodeb = xar_which_cached("node", Td),
                    Gob = xar_which_cached("go", Td),
                    {values, PyOk, PyDet} = xar_exec_expect(
                        "python3",
                        Pyb,
                        [Pyb, "-"],
                        (py ++ "\nprint(sem_len_nan())\n"),
                        "[0, 2, None, None]",
                        "audit-len-nan py",
                        (Td ++ "/aln_py")
                    ),
                    {values, JsOk, JsDet} = xar_exec_expect(
                        "node",
                        Nodeb,
                        [Nodeb, "-"],
                        (js ++ "\nconsole.log(semLenNan().map(String).join(\",\"));\n"),
                        "0,2,null,null",
                        "audit-len-nan js",
                        (Td ++ "/aln_js")
                    ),
                    GoTxt = xar_has_all(GoOut, "case AlPair:", "alEqual(x.Head, y.Head)"),
                    {values, GoOk, GoDet} = case ((Gob =:= nil orelse Gob =:= []) orelse (al_len(Gob) =:= 0)) of
                        true -> {values, true, "SKIP go"};
                        false ->
                            Gp = xar_path_join(Td, "aln_go.go"),
                            Dp = xar_path_join(Td, "aln_go_main.go"),
                            Pos = string_find(GoOut, "package alien\n", 0),
                            View = case (Pos >= 0) of
                                true -> (al_sub(GoOut, 0, Pos) ++ "package main\n" ++ al_sub(GoOut, al_wrap((Pos + 14)), al_len(GoOut)));
                                false -> GoOut
                            end,
                            write_file(Gp, View),
                            write_file(Dp, "package main\nimport \"fmt\"\nfunc main() { fmt.Println(goPairChk()) }\n"),
                            {values, Gok, Gdet} = xar_exec_expect("go", Gob, [Gob, "run", Gp, Dp], "", "12", "audit-len-nan go", (Td ++ "/aln_g")),
                            xar_safe_unlink(Gp),
                            xar_safe_unlink(Dp),
                            {values, Gok, Gdet}
                    end,
                    Ok = case al_truthy(PyOk) of
                        true ->
                            case al_truthy(JsOk) of
                                true ->
                                    case al_truthy(GoTxt) of true -> GoOk; false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    xar_st_report(
                        "audit-len-nan",
                        Ok,
                        case al_truthy(Ok) of
                            true -> ("py/js al_len(nil) + NaN al_equal + go AlPair len/equal ok" ++ xar_live_skip_note(PyDet, JsDet));
                            false -> ("py=" ++ PyDet ++ " js=" ++ JsDet ++ " go_txt=" ++ xar_st_m_tf(GoTxt) ++ " go=" ++ GoDet)
                        end
                    )
                end
            )
    end.

%% Verify FFI code-injection guards (Rust export-c/extern-c), cross-language comment/JSDoc breakout
%% neutralization (extern-c/export-c, T18B effects, T12/T15 JSDoc), C++20 trigraph/line-splice/bidi safety.
% !caps: (!io !fs !exec !try)
xar_st_render_esc_inject(Td) ->
    Rlo = (bytes_byte(226) ++ bytes_byte(128) ++ bytes_byte(174)),
    Src = (";; doc " ++ Rlo ++ " */\n" ++ "(def my-fn () -> i64 42)\n" ++ "(export-c \"foo() { evil(); } fn bar\" my-fn () -> i64)\n" ++ "(extern-c ext-fn \"ext\\\"fn\" ((x |i64\nEVIL_PARAM|)) -> |void\nEVIL_RET\\\\|)\n" ++ "(def bidi-fn ((x '|a*/b??=c" ++ Rlo ++ "d|)) -> '|ok??=1| '|ok??=1|)\n" ++ "(trait (Store s |!*/ EVIL_EFF /*\nEVIL_EFF2|)\n" ++ "  (def get-v ((x s) (k '|*/ EVIL_SYM /*|)) -> '|*/ EVIL_RET2 /*| |!*/ EVIL_EFF /*\nEVIL_EFF2|))\n" ++ "(impl (Store '|*/ EVIL_IMPL /*|)\n" ++ "  (def get-v ((x '|*/ EVIL_IMPL /*|) (k '|*/ EVIL_SYM /*|)) -> '|*/ EVIL_RET2 /*| '|*/ EVIL_RET2 /*|))\n" ++ "(trait (Conv a b) (:type Elem) (def cvt ((x a)) -> b))\n" ++ "(impl (Conv '|*/ EVIL_T15 /*| i64) (:type Elem '|*/ EVIL_ASSOC /*|)\n" ++ "  (def cvt ((x '|*/ EVIL_T15 /*|)) -> i64 1))\n"),
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> xar_st_report("render-esc-inject", nil, ("parse error: " ++ al_cdr(Pres)));
        false ->
            Fs = al_cdr(Pres),
            Rs = xar_st_m_rs(Src, Fs, "rust", nil),
            Py = xar_st_m_rs(Src, Fs, "py", nil),
            Js = xar_st_m_rs(Src, Fs, "js", nil),
            Cpp = xar_st_m_rs(Src, Fs, "cpp", nil),
            Go = xar_st_m_rgo(Src, Fs, nil),
            Erl = xar_st_m_rs(Src, Fs, "erl", nil),
            Sw = xar_st_m_rs(Src, Fs, "swift", nil),
            Kt = xar_st_m_rs(Src, Fs, "kotlin", nil),
            RsOk = xar_st_m_chk(
                Rs,
                a__has("#[export_name = \"foo() { evil(); } fn bar\"]"),
                a__no("fn foo() {", "\nevil_param", "\nevil_eff2", Rlo)
            ),
            PyOk = xar_st_m_chk(Py, a__no("\nevil_param", "\nevil_ret", "\nevil_eff2", ("# doc " ++ Rlo))),
            JsOk = xar_st_m_chk(
                Js,
                a__no(
                    "\nevil_param",
                    "\nevil_eff2",
                    "*/ evil_eff",
                    "*/ evil_sym",
                    "*/ evil_impl",
                    "*/ evil_t15",
                    Rlo
                )
            ),
            CppOk = xar_st_m_chk(Cpp, a__has("\\ //"), a__no("\nevil_param", "\nevil_eff2", "??=", Rlo)),
            OtherOk = case al_truthy(xar_st_m_chk(Go, a__no("\nevil_param", "\nevil_eff2", Rlo))) of
                true ->
                    case al_truthy(xar_st_m_chk(Erl, a__no("\nevil_param", "\nevil_eff2", Rlo))) of
                        true ->
                            case al_truthy(xar_st_m_chk(Sw, a__no("\nevil_param", "\nevil_eff2", Rlo))) of
                                true ->
                                    xar_st_m_chk(Kt, a__no("\nevil_param", "\nevil_eff2", Rlo));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Pyb = xar_which_cached("python3", Td),
            Nodeb = xar_which_cached("node", Td),
            Pyf = xar_path_join(Td, "esc_inj.py"),
            Jsf = xar_path_join(Td, "esc_inj.js"),
            _Wp = write_file(Pyf, Py),
            _Wj = write_file(Jsf, Js),
            PySyn = case ((Pyb =:= nil orelse Pyb =:= []) orelse (al_len(Pyb) =:= 0)) of
                true -> true;
                false -> (al_car(sys_exec([Pyb, "-m", "py_compile", Pyf], "")) =:= 0)
            end,
            JsSyn = case ((Nodeb =:= nil orelse Nodeb =:= []) orelse (al_len(Nodeb) =:= 0)) of
                true -> true;
                false -> (al_car(sys_exec([Nodeb, "--check", Jsf], "")) =:= 0)
            end,
            ElA = xar_path_join(Td, "esc_eloop_a.aln"),
            ElB = xar_path_join(Td, "esc_eloop_b.aln"),
            Ff = xar_path_join(Td, "esc_fifo.aln"),
            _La = sys_exec(["/bin/ln", "-s", ElB, ElA], ""),
            _Lb = sys_exec(["/bin/ln", "-s", ElA, ElB], ""),
            Mkf = sys_exec(["/usr/bin/mkfifo", Ff], ""),
            FsOk = case al_truthy(xar_try_regular_file_p(Pyf)) of
                true ->
                    ((not al_truthy(xar_try_regular_file_p(ElA))) andalso
                        (not al_truthy(xar_try_regular_file_p("/dev/null"))) andalso
                        ((not (al_car(Mkf) =:= 0)) orelse (not al_truthy(xar_try_regular_file_p(Ff)))));
                false -> nil
            end,
            Ok = case al_truthy(RsOk) of
                true ->
                    case al_truthy(PyOk) of
                        true ->
                            case al_truthy(JsOk) of
                                true ->
                                    case al_truthy(CppOk) of
                                        true ->
                                            case al_truthy(OtherOk) of
                                                true ->
                                                    case al_truthy(PySyn) of
                                                        true ->
                                                            case al_truthy(JsSyn) of true -> FsOk; false -> nil end;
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
            sys_exec(["/bin/rm", "-f", "--", ElA, ElB, Ff], ""),
            xar_safe_unlink(Pyf),
            xar_safe_unlink(Jsf),
            xar_st_report(
                "render-esc-inject",
                Ok,
                case al_truthy(Ok) of
                    true -> "FFI/JSDoc/comment injection, bidi, trigraph, C++ splice & ELOOP/FIFO guards ok";
                    false -> ("rs=" ++ xar_st_m_tf(RsOk) ++ " py=" ++ xar_st_m_tf(PyOk) ++ " js=" ++ xar_st_m_tf(JsOk) ++ " cpp=" ++ xar_st_m_tf(CppOk) ++ " other=" ++ xar_st_m_tf(OtherOk) ++ " pysyn=" ++ xar_st_m_tf(PySyn) ++ " jssyn=" ++ xar_st_m_tf(JsSyn) ++ " fs=" ++ xar_st_m_tf(FsOk))
                end
            )
    end.

%% Render every malformed/dotted AST probe across `langs` under `xa-try`, returning `""` on full pass or the first failure label.
% local
% !caps: (!try)
xar_st_malformed_loop(Cases, Langs) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> "";
        false ->
            C = al_car(Cases),
            Cname = al_car(C),
            Src = al_cdr(C),
            Pres = xar_parse_lisp(Src),
            case al_null(al_car(Pres)) of
                true -> (Cname ++ ": parse failed");
                false ->
                    Fail = xar_st_malformed_langs(Cname, Src, al_cdr(Pres), Langs),
                    case (al_len(Fail) > 0) of
                        true -> Fail;
                        false -> xar_st_malformed_loop(al_cdr(Cases), Langs)
                    end
            end
    end.

%% Render one malformed/dotted probe across all target languages and return `""` when none crash or stack-overflow.
% local
% !caps: (!try)
% -spec xar_st_malformed_langs(string(), string(), any(), any()) -> any().
xar_st_malformed_langs(Cname, Src, Forms, Langs) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> "";
        false ->
            Lang = al_car(Langs),
            Tr = al_try(fun() -> case (Lang =:= "compact") of
        true -> xar_render_compact_src(Src, Forms, #{});
        false -> xar_render_program_src(Src, Forms, Lang, nil)
    end end),
            case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok)) of
                true -> xar_st_malformed_langs(Cname, Src, Forms, al_cdr(Langs));
                false ->
                    (Cname ++ "[" ++ Lang ++ "]: " ++ al_str(case (is_tuple(Tr) andalso element(1, Tr) =:= al_vec) of
    true -> al_at(Tr, 1);
    false -> Tr
end))
            end
    end.

%% Verify rendering `src` fails with an error message containing `want` (not a raw host exception) across every target in `langs`.
% local
% !caps: !try
% -spec xar_st_clean_err_all(string(), xar_strlist(), string()) -> boolean().
xar_st_clean_err_all(Src, Langs, Want) ->
    Pres = xar_parse_lisp(Src),
    case al_null(al_car(Pres)) of
        true -> nil;
        false -> xar_st_clean_err_loop(Src, al_cdr(Pres), Langs, Want)
    end.

%% Tail-recursive helper checking clean error message substring across `langs`.
% local
% !caps: !try
% -spec xar_st_clean_err_loop(string(), any(), xar_strlist(), string()) -> boolean().
xar_st_clean_err_loop(Src, Forms, Langs, Want) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            R = al_try(fun() -> xar_render_program_src(Src, Forms, al_car(Langs), nil) end),
            case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso
                (not (al_at(R, 0) =:= ok)) andalso
                al_truthy(xar_str_contains_p(al_str(al_at(R, 1)), Want))) of
                true -> xar_st_clean_err_loop(Src, Forms, al_cdr(Langs), Want);
                false -> nil
            end
    end.

%% Verify `--annotate` succeeds and preserves `needle` across every target language in `langs`.
% local
% !caps: !try
% -spec xar_st_ann_all_ok(string(), any(), xar_strlist(), string()) -> boolean().
xar_st_ann_all_ok(Src, Forms, Langs, Needle) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            L = al_car(Langs),
            R = al_try(fun() -> case (L =:= "compact") of
        true ->
            {values, O, _D, _S, _E, _Ln} = xar_render_compact_src(Src, Forms, al_put(#{}, "annotate", true)),
            O;
        false ->
            {values, O_1, _D_1, _S_1, _E_1, _Ln_1} = xar_render_program_src(Src, Forms, L, true),
            O_1
    end end),
            case ((al_at(R, 0) =:= ok) andalso al_truthy(xar_str_contains_p(al_at(R, 1), Needle))) of
                true -> xar_st_ann_all_ok(Src, Forms, al_cdr(Langs), Needle);
                false -> nil
            end
    end.

%% Verify malformed short forms and dotted AST lists never trigger stack overflow, Expected pair, or Runtime type error
%% in any of the 10 renderer targets (`py`, `js`, `ts`, `rust`, `go`, `erl`, `cpp`, `swift`, `kotlin`, `compact`).
%% Repeat a string chunk N times tail-recursively for wide-AST self-test fixtures.
% local
% -spec xar_st_rep_str(string(), integer(), xar_strlist()) -> string().
xar_st_rep_str(Chunk, N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> xar_st_rep_str(Chunk, al_wrap((N - 1)), al_cons(Chunk, Acc))
    end.

%% Verify Erlang renderer handles wide flat cond/and/or forms (2500 arms) in O(1) stack without overflow.
% local
% !caps: !try
% -spec xar_st_erl_wide_ok() -> boolean().
xar_st_erl_wide_ok() ->
    Cs = ("(def wc (x) (cond " ++ xar_st_rep_str("((= x 1) 1) ", 2500, nil) ++ "(t 0)))\n"),
    As = ("(def wa (x) (and " ++ xar_st_rep_str("x ", 2500, nil) ++ "))\n"),
    Os = ("(def wo (x) (or " ++ xar_st_rep_str("x ", 2500, nil) ++ "))\n"),
    Rc = al_try(fun() -> xar_st_m_rs(Cs, al_cdr(xar_parse_lisp(Cs)), "erl", nil) end),
    Ra = al_try(fun() -> xar_st_m_rs(As, al_cdr(xar_parse_lisp(As)), "erl", nil) end),
    Ro = al_try(fun() -> xar_st_m_rs(Os, al_cdr(xar_parse_lisp(Os)), "erl", nil) end),
    case (al_at(Rc, 0) =:= ok) of
        true ->
            case al_truthy(xar_str_contains_p(al_at(Rc, 1), "wc(X) ->")) of
                true ->
                    case (al_at(Ra, 0) =:= ok) of
                        true ->
                            case al_truthy(xar_str_contains_p(al_at(Ra, 1), "wa(X) ->")) of
                                true ->
                                    case (al_at(Ro, 0) =:= ok) of
                                        true ->
                                            xar_str_contains_p(al_at(Ro, 1), "wo(X) ->");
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

%% Build an N-deep nested `(lambda (a) ...)` fixture tail-recursively.
% local
% -spec xar_st_nest_lam(integer(), string()) -> string().
xar_st_nest_lam(N, Acc) ->
    case (N =< 0) of
        true -> ("(def nl (x) " ++ Acc ++ ")\n");
        false -> xar_st_nest_lam(al_wrap((N - 1)), ("(lambda (a) " ++ Acc ++ ")"))
    end.

%% Build an N-deep expression-position `if`-`else` chain fixture tail-recursively.
% local
% -spec xar_st_nest_if(integer(), string()) -> string().
xar_st_nest_if(N, Acc) ->
    case (N =< 0) of
        true -> ("(def ni (x) (+ 1 " ++ Acc ++ "))\n");
        false -> xar_st_nest_if(al_wrap((N - 1)), ("(if (= x 1) 1 " ++ Acc ++ ")"))
    end.

%% Build a wide N-arm expression-position `match` fixture tail-recursively.
% local
% -spec xar_st_wide_match_arms(integer(), integer(), xar_strlist()) -> string().
xar_st_wide_match_arms(I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_st_wide_match_arms(
                al_wrap((I + 1)),
                N,
                al_cons(("(" ++ al_str(I) ++ " " ++ al_str(I) ++ ") "), Acc)
            )
    end.

%% Check that wide `and` and `or` sources render cleanly for every language in LANGS.
% local
% !caps: !try
% -spec xar_st_wide_ao_ok(xar_strlist(), string(), any(), string(), any()) -> boolean().
xar_st_wide_ao_ok(Langs, As, Af, Os, Of) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            L = al_car(Langs),
            Ra = al_try(fun() -> xar_st_m_rs(As, Af, L, nil) end),
            Ro = al_try(fun() -> xar_st_m_rs(Os, Of, L, nil) end),
            case ((al_at(Ra, 0) =:= ok) andalso (al_at(Ro, 0) =:= ok)) of
                true -> xar_st_wide_ao_ok(al_cdr(Langs), As, Af, Os, Of);
                false -> nil
            end
    end.

%% Check that deep expression-mode `if` chains render cleanly for every language in LANGS.
% local
% !caps: !try
% -spec xar_st_wide_if_ok(xar_strlist(), string(), any()) -> boolean().
xar_st_wide_if_ok(Langs, Is, Ifm) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            R = al_try(fun() -> xar_st_m_rs(Is, Ifm, al_car(Langs), nil) end),
            case (al_at(R, 0) =:= ok) of
                true -> xar_st_wide_if_ok(al_cdr(Langs), Is, Ifm);
                false -> nil
            end
    end.

%% Verify non-Erlang renderers handle deep lambdas (Swift/Kotlin O(N) vs O(2^N)), wide and/or/let*/match,
%% deep expr-mode if-chains in O(1) stack / O(N) time, and C++20 used `_` parameter naming.
% local
% !caps: !try
% -spec xar_st_wide_deep_ok() -> boolean().
xar_st_wide_deep_ok() ->
    Ls = xar_st_nest_lam(100, "x"),
    Lf = al_cdr(xar_parse_lisp(Ls)),
    Rsw = al_try(fun() -> xar_st_m_rs(Ls, Lf, "swift", nil) end),
    Rkt = al_try(fun() -> xar_st_m_rs(Ls, Lf, "kotlin", nil) end),
    As = ("(def wa (x) (and " ++ xar_st_rep_str("x ", 2000, nil) ++ "))\n"),
    Af = al_cdr(xar_parse_lisp(As)),
    Os = ("(def wo (x) (or " ++ xar_st_rep_str("x ", 2000, nil) ++ "))\n"),
    Of = al_cdr(xar_parse_lisp(Os)),
    Is = xar_st_nest_if(800, "0"),
    Ifm = al_cdr(xar_parse_lisp(Is)),
    Lts = ("(def wl (x) (+ 1 (let* (" ++ xar_st_rep_str("(v x) ", 2000, nil) ++ ") v)))\n"),
    Ms = ("(def wm (x) (+ 1 (match x " ++ xar_st_wide_match_arms(0, 2000, nil) ++ "(_ 0))))\n"),
    Us = "(def f (_) (+ _ 1))\n",
    Ru = al_try(fun() -> xar_st_m_rs(Us, al_cdr(xar_parse_lisp(Us)), "cpp", nil) end),
    Rlt = al_try(fun() -> xar_st_m_rs(Lts, al_cdr(xar_parse_lisp(Lts)), "py", nil) end),
    Rm = al_try(fun() -> xar_st_m_rs(Ms, al_cdr(xar_parse_lisp(Ms)), "py", nil) end),
    AoOk = xar_st_wide_ao_ok(["py", "js", "ts", "rust", "go", "cpp"], As, Af, Os, Of),
    IfOk = xar_st_wide_if_ok(["py", "js", "ts", "rust"], Is, Ifm),
    case (al_at(Rsw, 0) =:= ok) of
        true ->
            case al_truthy(xar_str_contains_p(al_at(Rsw, 1), "func nl(")) of
                true ->
                    case (al_at(Rkt, 0) =:= ok) of
                        true ->
                            case al_truthy(xar_str_contains_p(al_at(Rkt, 1), "fun nl(")) of
                                true ->
                                    case al_truthy(AoOk) of
                                        true ->
                                            case al_truthy(IfOk) of
                                                true ->
                                                    case (al_at(Rlt, 0) =:= ok) of
                                                        true ->
                                                            case al_truthy(xar_str_contains_p(al_at(Rlt, 1), "def wl(")) of
                                                                true ->
                                                                    case (al_at(Rm, 0) =:= ok) of
                                                                        true ->
                                                                            case al_truthy(xar_str_contains_p(al_at(Rm, 1), "def wm(")) of
                                                                                true ->
                                                                                    case (al_at(Ru, 0) =:= ok) of
                                                                                        true ->
                                                                                            xar_str_contains_p(al_at(Ru, 1), "f(auto _)");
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

% !caps: (!io !try)
xar_st_render_malformed() ->
    Langs = ["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin", "compact"],
    Cases = [
        al_cons("let-empty", "(def f () (let))\n"),
        al_cons("bind-1", "(def f () (bind (a)))\n"),
        al_cons("match-empty", "(def f () (match))\n"),
        al_cons("setq-1", "(def f (x) (setq x))\n"),
        al_cons("while-empty", "(def f () (while))\n"),
        al_cons("data-num", "(data D 123)\n"),
        al_cons("def-bad-ps", "(def f 1 2)\n"),
        al_cons("dot-top", "(1 . 2)\n"),
        al_cons("dot-cond", "(def f () (cond (t . 1)))\n"),
        al_cons("dot-match", "(def f (x) (match x (1 . 2)))\n"),
        al_cons("dot-struct", "(struct S (a . i64))\n"),
        al_cons("dot-data", "(data D (A (x i64)) . b)\n"),
        al_cons("dot-mod", "(module M (def f () 1) . 2)\n"),
        al_cons("dot-import", "(import a . b)\n"),
        al_cons("dot-type", "(type T (a . b))\n"),
        al_cons("dot-call", "(def f (x) (+ 1 . x))\n"),
        al_cons("dot-while", "(def f () (while t . 1))\n"),
        al_cons("dot-progn", "(def f () (progn 1 . 2))\n"),
        al_cons("dot-match-tail", "(def f (x) (match x (1 2) . 3))\n"),
        al_cons("dot-match-pat", "(def f (x) (match x ((Some . a) 1)))\n"),
        al_cons("dot-match-or", "(def f (x) (match x ((or 1 . 2) 3)))\n"),
        al_cons("dot-match-vec", "(def f (x) (match x ((vec a . b) 1)))\n"),
        al_cons("dot-if-match", "(def f (x) (if-match (Some . a) x 1 0))\n"),
        al_cons("dot-cond-tail", "(def f (x) (cond ((= x 1) 2) . 3))\n"),
        al_cons("dot-case-tail", "(def f (x) (case x (1 2) . 3))\n"),
        al_cons("dot-and", "(def f (x) (and x . 1))\n"),
        al_cons("dot-or", "(def f (x) (or x . 1))\n"),
        al_cons("dot-recv-match", "(def f () (recv-match (1 2) . 3))\n"),
        al_cons("dot-req", "(def f (x) (requires (= x 1) . 2) x)\n"),
        al_cons("dot-ens", "(def f (x) (ensures (= result 1) . 2) x)\n"),
        al_cons("dot-dec", "(def f (x) (decreases x . 2) x)\n"),
        al_cons("dot-impl-int", "(impl T int (def m (x) x) . 1)\n")
    ],
    Fail = xar_st_malformed_loop(Cases, Langs),
    Cf1 = [def, al_sym("a b"), nil, (bytes_byte(1) ++ "hi")],
    Cf2 = [def, al_sym("x)y;1"), nil, al_sym("123")],
    Cr1 = al_try_parse_lisp(xar_fmt_compact_flat(Cf1)),
    Cr2 = al_try_parse_lisp(xar_fmt_compact_flat(Cf2)),
    DpAst = xar_compact_params_list_ctx([a | al_cons(b, c)], #{}, #{}, nil, nil),
    DpOk = ((is_list(DpAst) andalso DpAst =/= []) andalso
        (al_car(DpAst) =:= a) andalso
        al_pairp(al_cdr(DpAst)) andalso
        (al_car(al_cdr(DpAst)) =:= b) andalso
        (al_cdr(al_cdr(DpAst)) =:= c)),
    ShSrc = ("(def f ((x (? i64))) -> i64 (if-some (string-append x) (+ string-append 1) 0))\n" ++ "(def g ((x (? str))) -> str (if-some (cat x) (string-append cat \"!\") (string-append \"a\" \"b\")))\n" ++ "(def h ((v any)) -> str (if-match (Some cat) v (string-append cat \"!\") (string-append \"a\" \"b\")))\n" ++ "(def r ((m any)) -> str (match m ((record (:cat)) (string-append cat \"!\")) (_ \"\")))\n" ++ "(def m1 ((a (? i64)) (b (? any))) -> i64 (if-some ((x a) (string-append b)) (string-append x 1) 0))\n" ++ "(def m2 ((a (? any))) -> i64 (if-some (((string-append any) a)) (string-append 1 2) 0))\n" ++ "(def m3 ((m any)) -> i64 (match m ((record (:a :opt string-append)) (string-append 1 2)) (_ 0)))\n" ++ "(def m4 ((m any)) -> i64 (if-match (record (:a :opt string-append (lambda (x y) (+ x y)))) m (string-append 1 2) 0))\n"),
    ShForms = al_cdr(xar_parse_lisp(ShSrc)),
    ShOut = xar_compact_src_rewrite(ShSrc, ShForms),
    ShAstS = begin
        {values, O, _D, _S, _E, _Ln} = xar_render_compact(ShForms, nil, #{}),
        O
    end,
    ShOk = case al_truthy(xar_str_contains_p(ShOut, "(if-some (string-append x)")) of
        true ->
            case al_truthy(xar_str_contains_p(ShOut, "(if-some (cat x) (string-append cat \"!\") (cat \"a\" \"b\"))")) of
                true ->
                    case al_truthy(xar_str_contains_p(ShOut, "(if-match (Some cat) v (string-append cat \"!\") (cat \"a\" \"b\"))")) of
                        true ->
                            case al_truthy(xar_str_contains_p(ShOut, "((record (:cat)) (string-append cat \"!\"))")) of
                                true ->
                                    case al_truthy(xar_str_contains_p(ShOut, "(if-some ((x a) (string-append b)) (string-append x 1) 0)")) of
                                        true ->
                                            case al_truthy(xar_str_contains_p(ShOut, "(if-some (((string-append any) a)) (string-append 1 2) 0)")) of
                                                true ->
                                                    case al_truthy(xar_str_contains_p(ShOut, "((record (:a :opt string-append)) (string-append 1 2))")) of
                                                        true ->
                                                            case al_truthy(xar_str_contains_p(
                                                                ShOut,
                                                                "(if-match (record (:a :opt string-append (lambda (x y) (+ x y)))) m (string-append 1 2) 0)"
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xar_str_contains_p(ShAstS, "(string-append b)")) of
                                                                        true ->
                                                                            case al_truthy(xar_str_contains_p(ShAstS, "(string-append x 1)")) of
                                                                                true ->
                                                                                    xar_str_contains_p(ShAstS, "(string-append 1 2)");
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
    end,
    AnnSrc = "(def dq () (list '(1 2 . 3) `(1 ,(+ 2 3) . 6)))\n",
    AnnForms = al_cdr(xar_parse_lisp(AnnSrc)),
    AnnOk = xar_st_ann_all_ok(AnnSrc, AnnForms, Langs, "(1 2 . 3)"),
    VcSrc = "(def vc ((a i64) (b i64) (c i64)) -> bool (and (< a b c) (= a b c)))\n",
    VcForms = al_cdr(xar_parse_lisp(VcSrc)),
    VcOk = case al_truthy(xar_has_all(
        xar_st_m_rs(VcSrc, VcForms, "rust", nil),
        "((a < b) && (b < c))",
        "((a == b) && (b == c))"
    )) of
        true ->
            case al_truthy(xar_has_all(
                xar_st_m_rs(VcSrc, VcForms, "js", nil),
                "((a < b) && (b < c))",
                "((a === b) && (b === c))"
            )) of
                true ->
                    xar_has_all(
                        xar_st_m_rs(VcSrc, VcForms, "ts", nil),
                        "((a < b) && (b < c))",
                        "((a === b) && (b === c))"
                    );
                false -> nil
            end;
        false -> nil
    end,
    BdSrc = ("(def bd () -> str \"a" ++ bytes_byte(226) ++ bytes_byte(128) ++ bytes_byte(174) ++ "b" ++ bytes_byte(226) ++ bytes_byte(129) ++ bytes_byte(166) ++ "c" ++ bytes_byte(216) ++ bytes_byte(156) ++ "d\")\n"),
    BdForms = al_cdr(xar_parse_lisp(BdSrc)),
    BdOk = case al_truthy(xar_has_all(xar_st_m_rs(BdSrc, BdForms, "rust", nil), "\\u{202e}", "\\u{2066}", "\\u{061c}")) of
        true ->
            case al_truthy(xar_has_all(xar_st_m_rs(BdSrc, BdForms, "py", nil), "\\u202e", "\\u2066", "\\u061c")) of
                true ->
                    xar_has_all(xar_st_m_rs(BdSrc, BdForms, "js", nil), "\\u202e", "\\u2066", "\\u061c");
                false -> nil
            end;
        false -> nil
    end,
    SwUSrc = "(type U (or i64 (? str)))\n",
    SwUOk = xar_str_contains_p(
        xar_st_m_rs(SwUSrc, al_cdr(xar_parse_lisp(SwUSrc)), "swift", nil),
        "typealias U = Any?"
    ),
    RecDotOk = xar_st_clean_err_all(
        "(def f (x) (match x ((record (:a 1) . 2) 3)))\n",
        ["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"],
        "Match error:"
    ),
    RecFldOk = xar_st_clean_err_all(
        "(def f (x) (match x ((record (:a . 1)) 3)))\n",
        ["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"],
        "Match error:"
    ),
    ErlWideOk = xar_st_erl_wide_ok(),
    WdOk = xar_st_wide_deep_ok(),
    TrStOk = xar_st_slash_trait_and_strip_ok(),
    CmpOk = case (al_at(Cr1, 0) =:= ok) of
        true ->
            case (al_car(al_at(Cr1, 1)) =:= Cf1) of
                true ->
                    case (al_at(Cr2, 0) =:= ok) of
                        true ->
                            case (al_car(al_at(Cr2, 1)) =:= Cf2) of
                                true ->
                                    case al_truthy(DpOk) of
                                        true ->
                                            case al_truthy(ShOk) of
                                                true ->
                                                    case al_truthy(AnnOk) of
                                                        true ->
                                                            case al_truthy(VcOk) of
                                                                true ->
                                                                    case al_truthy(BdOk) of
                                                                        true ->
                                                                            case al_truthy(SwUOk) of
                                                                                true ->
                                                                                    case al_truthy(RecDotOk) of
                                                                                        true ->
                                                                                            case al_truthy(RecFldOk) of
                                                                                                true ->
                                                                                                    case al_truthy(ErlWideOk) of
                                                                                                        true ->
                                                                                                            case al_truthy(WdOk) of true -> TrStOk; false -> nil end;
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
    end,
    Ok = case (al_len(Fail) =:= 0) of true -> CmpOk; false -> nil end,
    xar_st_report(
        "render-malformed",
        Ok,
        case al_truthy(Ok) of
            true -> "malformed, dotted & compact bar-sym/ctrl-str round-trip clean across all 10 targets";
            false -> case (al_len(Fail) > 0) of
                true -> Fail;
                false -> "compact flat bar-symbol or ctrl-char string round-trip mismatch"
            end
        end
    ).

%% Build a D-deep nested form `open...open + leaf + close...close` in O(D) for deep-nesting renderer tests.
% local
% -spec xar_st_nest_src(string(), integer(), string(), string(), xar_strlist(), xar_strlist()) -> string().
xar_st_nest_src(Open, D, Leaf, Close, Pfxs, Sfxs) ->
    case (D =< 0) of
        true -> bytes_concat(xar_chain_rev_append(Pfxs, al_cons(Leaf, Sfxs)));
        false -> xar_st_nest_src(Open, al_wrap((D - 1)), Leaf, Close, al_cons(Open, Pfxs), al_cons(Close, Sfxs))
    end.

%% Render SRC across every language in LANGS and verify each succeeds cleanly with non-empty output.
% local
% -spec xar_st_deep_all_langs_ok(string(), any(), xar_strlist()) -> boolean().
xar_st_deep_all_langs_ok(Src, Forms, Langs) ->
    case (Langs =:= nil orelse Langs =:= []) of
        true -> true;
        false ->
            Out = xar_st_m_rs(Src, Forms, al_car(Langs), nil),
            case is_list(Out) of
                true ->
                    case (al_len(Out) > 0) of
                        true ->
                            xar_st_deep_all_langs_ok(Src, Forms, al_cdr(Langs));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Verify 4000-deep then-nested `if` and 1500-deep nested `cond` render in O(1) stack & O(N) time across all 9 backends.
% local
% -spec xar_st_deep_ifcond_ok() -> boolean().
xar_st_deep_ifcond_ok() ->
    Langs = ["py", "js", "ts", "rust", "go", "cpp", "swift", "kotlin", "erl"],
    SIf = ("(def f (x) " ++ xar_st_nest_src("(if x ", 4000, "1", " 0)", nil, nil) ++ ")\n"),
    SCd = ("(def f (x) " ++ xar_st_nest_src("(cond (x ", 1500, "1", ") (t 0))", nil, nil) ++ ")\n"),
    SQt = ("(def f () " ++ xar_st_nest_src("'", 2000, "x", "", nil, nil) ++ ")\n"),
    SVc = ("(def f () " ++ xar_st_nest_src("#(", 4000, "1", ")", nil, nil) ++ ")\n"),
    SCs = ("(def f () " ++ xar_st_nest_src("(cons 1 ", 2000, "nil", ")", nil, nil) ++ ")\n"),
    SAn = ("(def f (x) " ++ xar_st_nest_src("(and x ", 1200, "x", ")", nil, nil) ++ ")\n"),
    SOr = ("(def f (x) " ++ xar_st_nest_src("(or x ", 1200, "x", ")", nil, nil) ++ ")\n"),
    PIf = xar_parse_lisp(SIf),
    PCd = xar_parse_lisp(SCd),
    PQt = xar_parse_lisp(SQt),
    PVc = xar_parse_lisp(SVc),
    PCs = xar_parse_lisp(SCs),
    PAn = xar_parse_lisp(SAn),
    POr = xar_parse_lisp(SOr),
    case al_truthy(al_car(PIf)) of
        true ->
            case al_truthy(al_car(PCd)) of
                true ->
                    case al_truthy(al_car(PQt)) of
                        true ->
                            case al_truthy(al_car(PVc)) of
                                true ->
                                    case al_truthy(al_car(PCs)) of
                                        true ->
                                            case al_truthy(al_car(PAn)) of
                                                true ->
                                                    case al_truthy(al_car(POr)) of
                                                        true ->
                                                            case al_truthy(xar_st_deep_all_langs_ok(SIf, al_cdr(PIf), Langs)) of
                                                                true ->
                                                                    case al_truthy(xar_st_deep_all_langs_ok(SCd, al_cdr(PCd), Langs)) of
                                                                        true ->
                                                                            case al_truthy(xar_st_deep_all_langs_ok(SQt, al_cdr(PQt), Langs)) of
                                                                                true ->
                                                                                    case al_truthy(xar_st_deep_all_langs_ok(SVc, al_cdr(PVc), Langs)) of
                                                                                        true ->
                                                                                            case al_truthy(xar_st_deep_all_langs_ok(SCs, al_cdr(PCs), Langs)) of
                                                                                                true ->
                                                                                                    case al_truthy(xar_st_deep_all_langs_ok(SAn, al_cdr(PAn), Langs)) of
                                                                                                        true ->
                                                                                                            xar_st_deep_all_langs_ok(SOr, al_cdr(POr), Langs);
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

%% Verify slash-containing trait/method names render cleanly across Py/TS/Rust/Go/C++20 and `xar-strip-blk-cmts` handles edge cases in O(N).
% local
% -spec xar_st_slash_trait_and_strip_ok() -> boolean().
xar_st_slash_trait_and_strip_ok() ->
    Src = ("(module m\n" ++ "  (export |S*/a| |f*/1|)\n" ++ "  (trait (|S*/a| a) (|f*/1| ((x a)) -> i64))\n" ++ "  (struct |B*/a| (|v| i64))\n" ++ "  (impl (|S*/a| |B*/a|) (def |f*/1| ((x |B*/a|)) -> i64 (|B*/a-v| x))))\n" ++ "(trait (|Top*/Tr| a) (|top*/m| ((x a)) -> i64))\n" ++ "(struct |Box*/S| (|val| i64))\n" ++ "(impl (|Top*/Tr| |Box*/S|) (def |top*/m| ((x |Box*/S|)) -> i64 (|Box*/S-val| x)))\n"),
    Forms = al_cdr(xar_parse_lisp(Src)),
    Py = xar_st_m_rs(Src, Forms, "py", nil),
    Ts = xar_st_m_rs(Src, Forms, "ts", nil),
    Rs = xar_st_m_rs(Src, Forms, "rust", nil),
    Go = xar_st_m_rs(Src, Forms, "go", nil),
    Cpp = xar_st_m_rs(Src, Forms, "cpp", nil),
    StOk = ((xar_strip_blk_cmts("a  /* c1 */  /* c2 */  d") =:= "a  d") andalso
        (xar_strip_blk_cmts("  /* c1 */  b  /* c2 */  d") =:= "b  d") andalso
        (xar_strip_blk_cmts("  /* c1 */  b") =:= "  b") andalso
        (xar_strip_blk_cmts("a /* unclosed") =:= "a /* unclosed")),
    case al_truthy(StOk) of
        true ->
            case al_truthy(xar_st_deep_ifcond_ok()) of
                true ->
                    case al_truthy(xar_has_all(Py, "class M__SStarDivA[A](Protocol):", "class TopStarDivTr[A](Protocol):")) of
                        true ->
                            case al_truthy(xar_has_all(
                                Ts,
                                "export interface SStarDivA<A = unknown> {",
                                "export interface TopStarDivTr<A = unknown> {"
                            )) of
                                true ->
                                    case (not al_truthy(xar_str_contains_p(Ts, "sStar.A"))) of
                                        true ->
                                            case (not al_truthy(xar_str_contains_p(Ts, "topStar.TopStarDivTr"))) of
                                                true ->
                                                    case al_truthy(xar_has_all(Rs, "pub trait SStarDivA {", "pub trait TopStarDivTr {")) of
                                                        true ->
                                                            case (not al_truthy(xar_str_contains_p(Rs, "crate::s_star_::"))) of
                                                                true ->
                                                                    case (not al_truthy(xar_str_contains_p(Rs, "crate::top_star_::"))) of
                                                                        true ->
                                                                            case al_truthy(xar_has_all(Go, "type M__SStarDivA[A any] interface {", "type TopStarDivTr[A any] interface {")) of
                                                                                true ->
                                                                                    case al_truthy(xar_has_all(
                                                                                        Cpp,
                                                                                        "struct BStarDivA;",
                                                                                        "concept SStarDivA =",
                                                                                        "struct BoxStarDivS;",
                                                                                        "concept TopStarDivTr ="
                                                                                    )) of
                                                                                        true ->
                                                                                            ((not al_truthy(xar_str_contains_p(Cpp, "s_star_::"))) andalso
                                                                                                (not al_truthy(xar_str_contains_p(Cpp, "top_star_::"))));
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

%% Alien source exercising every Wave-T9B typing form: effect-parameterized `struct`/`data`/`type`
%% declarations and their `!io` applications, plus all six length-indexed vector annotations.
xar_st_t9b_src() ->
    ("(struct (Router !e) (id i64))\n" ++ "(struct (Route v w !e) (k v) (val w))\n" ++ "(data (Res a !e) (Ok (v a)) (Err (m str)))\n" ++ "(type RouterIo (Router !io))\n" ++ "(type RouterPure (Router ()))\n" ++ "(type RouteIo (Route str i64 !io))\n" ++ "(type RouteFs (Route str i64 (!io !fs)))\n" ++ "(type ResIo (Res i64 !io))\n" ++ "(type Cells (f64-vec 4))\n" ++ "(type Tags (vec str 3))\n" ++ "(type Mask (u8-vec 8))\n" ++ "(type Counts (i64-vec 5))\n" ++ "(type Mixf (f32-vec 6))\n" ++ "(type Idx (i32-vec 7))\n" ++ "(type Grid (vec (vec i64 2) 3))\n" ++ "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n" ++ "(def t9b-router-id ((r (Router !io))) -> i64 (Router-id r))\n" ++ "(def t9b-route-key ((r (Route str i64 !io))) -> str (Route-k r))\n" ++ "(def t9b-board-cells ((b Board)) -> (f64-vec 4) (Board-cells b))\n" ++ "(def t9b-tag-count ((ts (vec str 3))) -> i64 (len ts))\n" ++ "(def t9b-cells-len ((cs (f64-vec 4))) -> i64 (len cs))\n" ++ "(def t9b-mask-len ((m (u8-vec 8))) -> i64 (len m))\n" ++ "(def t9b-grid-rows ((g (vec (vec i64 2) 3))) -> i64 (len g))\n" ++ "(def t9b-demo () -> i64\n" ++ "  (+ (+ (t9b-tag-count (vec \"a\" \"b\" \"c\")) (t9b-cells-len (vec 1.0 2.0 3.0 4.0)))\n" ++ "     (t9b-mask-len (vec 1 2 3 4 5 6 7 8))))\n").

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_equal(A, B) -> A =:= B.

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

