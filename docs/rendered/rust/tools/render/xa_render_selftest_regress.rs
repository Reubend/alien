// [Alien pure view (rust) | 82 fns, 0 structs | 36 effectful]
// effects: sys-exec=14
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Wave 2 typing parity: explicit fn type params, type aliases (concrete/generic/module-scoped/phantom),
/// and checked `(fn () R)` / `(fn (A B) R)` across all 7 targets with live python3, node, gofmt, and erlc.
// !caps: (!io !fs !exec)
pub fn xar_st_wave2_typing(td: Val) -> Val {
    let src = concat(";; Integer score alias.\n", "(type Score i64)\n", ";; String-to-i64 environment map.\n", "(type Env (map str i64))\n", "(type (Table v) (map str v))\n", "(type Thunk (fn () i64))\n", "(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n", "(type (Phantom v) i64)\n", ";; Swap the two elements of a pair.\n", "(def (swap a b) ((p (pair a b))) -> (pair b a)\n", "  (cons (cdr p) (car p)))\n", "(def- (id t) ((x t)) -> t\n", "  (let (((y t) x)) y))\n", "(defun (apply-fn a b) ((f (fn (a) b)) (x a)) -> b\n", "  (f x))\n", "(defun-local (const-fn a b) ((x a) (y b)) -> a\n", "  x)\n", "(def run-thunk ((f (fn () i64))) -> Score\n", "  (f))\n", "(def combine2 ((f (fn (i64 str) bool)) (n i64) (s str)) -> bool\n", "  (f n s))\n", "(def (map-head a b) ((xs (list a)) (f (fn (a) b))) -> (list b)\n", "  (list (f (car xs))))\n", "(def lookup-score ((e Env) (k str)) -> Score\n", "  (map-get-or e k 0))\n", "(def pvec-erl-ops ((p (pvec i64))) -> i64\n", "  (if (pvecp p) (+ (pvec-len p) (pvec-ref p 0)) 0))\n", "(module PolyMod\n", "  (export mswap mid BoxTable)\n", "  (type (BoxTable v) (map str v))\n", "  ;; Module-scoped generic swap.\n", "  (def (mswap a b) ((p (pair a b))) -> (pair b a)\n", "    (cons (cdr p) (car p)))\n", "  (def (mid a) ((x a)) -> a x))\n", "(def use-mod ()\n", "  (list (apply-fn (lambda (n) (+ n 1)) 41)\n", "        (const-fn 7 \"ok\")\n", "        (run-thunk (lambda () 99))\n", "        (id 5)\n", "        (PolyMod/mid 20)))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("wave2-typing-all-langs", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render_src(
            src,
            forms,
            py("py")(
                js("js"),
                ts("ts"),
                rs("rust"),
                go_out(_go),
                erl_out("erl"),
                cmp_src(_cmp_src),
                cmp_ast(_cmp)
            ),
            xar_with_py_js_check(
                td,
                "w2ty",
                py,
                js,
                py_syn_ok,
                py_syn_err,
                js_syn_ok,
                js_syn_err,
                xar_st_m_with_val(
                    td,
                    (go_fmt_ok(go_fmt_err, "w2_typing.go", go_out, "go"))(erlc_ok(erlc_err, "alien_mod.erl", erl_out, "erl")),
                    {
                        let pyb = xar_which_cached("python3", td);
                        let nodeb = xar_which_cached("node", td);
                        let py_want = "[42, 7, 99, 5, 20]";
                        let js_want = "42,7,99,5,20";
                        let (py_run, py_det) = xar_exec_expect(
                        "python3",
                        pyb,
                        vec![pyb, "-"],
                        concat(py, "\nprint(use_mod())\n"),
                        py_want,
                        "wave2-typing python",
                        concat(td, "/x")
                    );
                        let (js_run, js_det) = xar_exec_expect(
                        "node",
                        nodeb,
                        vec![nodeb, "-"],
                        concat(js, "\nconsole.log(useMod().map(String).join(','));\n"),
                        js_want,
                        "wave2-typing node",
                        concat(td, "/x")
                    );
                        let py_chk = xar_has_all(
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
                        );
                        let js_chk = xar_has_all(
                            js,
                            "/** @typedef {bigint} Score */",
                            "/** @typedef {ReadonlyMap<string, bigint>} Env */",
                            "/** @template V @typedef {ReadonlyMap<string, V>} Table */",
                            "/** @template A, B @param {[A, B]} p @returns {[B, A]} */\nfunction swap(p)",
                            "/** @template T @param {T} x @returns {T} */\nfunction id(x)",
                            "/** @template V @typedef {ReadonlyMap<string, V>} Polymod__BoxTable */",
                            "/** @template A, B @param {[A, B]} p @returns {[B, A]} */\nfunction polymod__mswap(p)"
                        );
                        let ts_chk = xar_has_all(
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
                        );
                        let rs_chk = xar_has_all(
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
                        );
                        let go_chk = xar_has_all(
                            go_out,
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
                        );
                        let erl_chk = xar_has_all(
                            erl_out,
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
                        );
                        let cmp_src_ok = if (!head(xar_parse_lisp(cmp_src)).is_none()) {
                            xar_st_m_chk(
                                cmp_src,
                                _has(
                                    "(type Score i64)",
                                    "(type Env (map str i64))",
                                    "(type (Table v) (map str v))",
                                    "(type Thunk (fn () i64))",
                                    "(def (swap a b) ((p (pair a b))) -> (pair b a)",
                                    "(def- (id t) ((x t)) -> t",
                                    "(def (apply-fn a b) ((f (fn (a) b)) (x a)) -> b",
                                    "(def- (const-fn a b) ((x a) (y b)) -> a"
                                ),
                                _no("(defun ", "(defun-local ")
                            )
                        } else {
                            None
                        };
                        let cmp_ast_ok = if (!head(xar_parse_lisp(cmp_ast)).is_none()) {
                            xar_st_m_chk(
                                cmp_ast,
                                _has(
                                    "(type score i64)",
                                    "(type env (map str i64))",
                                    "(type (table v) (map str v))",
                                    "(type thunk (fn () i64))",
                                    "(def (swap a b)",
                                    "(def- (id t)",
                                    "(def (apply-fn a b)",
                                    "(def- (const-fn a b)"
                                ),
                                _no("(fn nil ", "(defun ", "(defun-local ")
                            )
                        } else {
                            None
                        };
                        let ok = if al_truthy(&(py_syn_ok)) {
                            if al_truthy(&(js_syn_ok)) {
                                if al_truthy(&(go_fmt_ok)) {
                                    if al_truthy(&(erlc_ok)) {
                                        if al_truthy(&(py_run)) {
                                            if al_truthy(&(js_run)) {
                                                if al_truthy(&(py_chk)) {
                                                    if al_truthy(&(js_chk)) {
                                                        if al_truthy(&(ts_chk)) {
                                                            if al_truthy(&(rs_chk)) {
                                                                if al_truthy(&(go_chk)) {
                                                                    if al_truthy(&(erl_chk)) {
                                                                        (if al_truthy(&(cmp_src_ok)) { cmp_ast_ok } else { None })
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        let (edge_ok, edge_err) = xar_st_wave2_edge_checks(td);
                        let all_ok = (if al_truthy(&(ok)) { edge_ok } else { None });
                        xar_st_report(
                            "wave2-typing-all-langs",
                            all_ok,
                            if al_truthy(&(all_ok)) {
                                concat("fn type params, type aliases (concrete/generic/module/phantom/nested/edge), (fn () R)/(fn (A B) R) across py/js/ts/rust/go/erl/compact + python3/node/gofmt/erlc ok", xar_live_skip_note(py_det, js_det))
                            } else {
                                concat(xar_st_m_okstrs(
                                    "py_syn"(py_syn_ok, py_syn_err),
                                    "js_syn"(js_syn_ok, js_syn_err),
                                    "gofmt"(go_fmt_ok, go_fmt_err),
                                    "erlc"(erlc_ok, erlc_err)
                                ), " py_run=", (if al_truthy(&(py_run)) { "t" } else { concat("nil:", py_det) }), " js_run=", (if al_truthy(&(js_run)) { "t" } else { concat("nil:", js_det) }), xar_st_m_flags(
                                    "py"(py_chk),
                                    "js"(js_chk),
                                    "ts"(ts_chk),
                                    "rs"(rs_chk),
                                    "go"(go_chk),
                                    "erl"(erl_chk),
                                    "cmp_src"(cmp_src_ok),
                                    "cmp_ast"(cmp_ast_ok)
                                ), " ", edge_err)
                            }
                        )
                    }
                )
            )
        )
    }
}

/// Sol-1 + Rev-H1: CLI compact stdout must preserve EOF-only `#!` (exact bytes 23 21) on pipe, file, compound redirect, unlinked fd (0 files created), and socketpair.
// !caps: (!io !fs !exec !try)
pub fn xar_st_sol_1_shebang_eof(td: Val) -> Val {
    let self_r = xa_try(
        (|| {
            sys_readlink("/proc/self/exe")
        })
    );
    let self_exe = if (al_eq(al_at(self_r, 0), sym("ok")) &&
            stringp(al_at(self_r, 1)) &&
            ((al_at(self_r, 1)).len() > 0)) {
        al_at(self_r, 1)
    } else {
        head(sys_argv())
    };
    let f_sb = xar_path_join(td, "shebang.aln");
    let f_out = xar_path_join(td, "out.bin");
    let f_cmp = xar_path_join(td, "cmp.bin");
    let u_dir = xar_path_join(td, "u");
    let _w = write_file(f_sb, "#!");
    let _mu = sys_mkdir(u_dir);
    let r_pipe = sys_exec(vec![self_exe, "--lang", "compact", "--file", f_sb], "");
    let r_file = sys_exec(
        vec!["/bin/sh", "-c", "\"$1\" --lang compact --file \"$2\" > \"$3\"", "_", self_exe, f_sb, f_out],
        ""
    );
    let file_bytes = (if (head(r_file) == 0) { read_file(f_out) } else { "" });
    let r_cmp = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "(\"$1\" --lang compact --file \"$2\"; printf 'AFTER\\n') > \"$3\"",
            "_",
            self_exe,
            f_sb,
            f_cmp
        ],
        ""
    );
    let cmp_bytes = (if (head(r_cmp) == 0) { read_file(f_cmp) } else { "" });
    let r_unlk = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "exec 3<>\"$3/t\"; rm -f -- \"$3/t\"; \"$1\" --lang compact --file \"$2\" >&3 || exit 1; cat /proc/self/fd/3; exec 3>&-",
            "_",
            self_exe,
            f_sb,
            u_dir
        ],
        ""
    );
    let u_entries = sys_readdir(u_dir);
    let r_sock = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "if command -v python3 >/dev/null 2>&1; then python3 -c 'import socket,subprocess,sys; a,b=socket.socketpair(); subprocess.run([sys.argv[1],\"--lang\",\"compact\",\"--file\",sys.argv[2]],stdout=b,check=True); b.close(); data=a.recv(64); a.close(); sys.exit(0 if data==b\"#!\" else 1)' \"$1\" \"$2\"; else exit 0; fi",
            "_",
            self_exe,
            f_sb
        ],
        ""
    );
    let ok = (
        (head(r_pipe) == 0) &&
        (
            (head(tail(r_pipe)) == "#!") &&
            (
                (head(r_file) == 0) &&
                (
                    (file_bytes == "#!") &&
                    (
                        (head(r_cmp) == 0) &&
                        (
                            (cmp_bytes == "#!AFTER\n") &&
                            (
                                (head(r_unlk) == 0) &&
                                ((head(tail(r_unlk)) == "#!") && (u_entries.is_none() && (head(r_sock) == 0)))
                            )
                        )
                    )
                )
            )
        )
    );
    xar_st_report(
        "sol-1-shebang-eof-stdout",
        ok,
        if al_truthy(&(ok)) {
            "compact CLI stdout preserves exact EOF-only #! bytes (23 21) on pipe, file, compound redirect, unlinked fd, and socketpair"
        } else {
            concat("pipe=", format_sexp(head(tail(r_pipe))), " file=", format_sexp(file_bytes), " cmp=", format_sexp(cmp_bytes), " unlk=", format_sexp(head(tail(r_unlk))), " u-ent=", format_sexp(u_entries), " sock-rc=", head(r_sock).to_string())
        }
    )
}

/// Regression check for N-23 (`defmacro` in Py/JS/TS/Rust), N-24 (TS hoisted ES `import` outside
/// `export namespace` with docblock preservation & dedup), and N-25 (Rust typed `let`/`let*` of `fn`).
// !caps: (!io !fs !exec !try)
pub fn xar_st_neon_n23_n24_n25(td: Val) -> Val {
    let src_mac = concat(";; Top-level addition macro.\n", "(defmacro add-mac (a b) `(+ ,a ,b))\n", ";; Module with macros.\n", "(module m_mac\n", "  (import result)\n", "  (export try-it when-mac)\n", "  ;; Captures thunk error.\n", "  (defmacro try-it (thunk) `(from-try (xa-try ,thunk)))\n", "  ;; Conditional sequence macro.\n", "  (defmacro when-mac (c &rest body)\n", "    (cond\n", "      ((null body) `(if ,c nil nil))\n", "      (t `(if ,c (progn ,@body) nil)))))\n");
    let src_mac_rs = concat(";; Typed top-level macro.\n", "(defmacro id-num ((x i64)) -> i64 x)\n", "(module m_typed\n", "  ;; Typed module macro.\n", "  (defmacro inc-num ((x i64)) -> i64 (+ x 1)))\n");
    let src_ts = concat(";; First module doc.\n", "(module mod_a\n", "  (import result)\n", "  (import str :as s)\n", "  (import path :only (join))\n", "  ;; Child doc after imports.\n", "  (def fa ((x str)) -> str (join (s/trim x) \"a\")))\n", ";; Second module doc.\n", "(module mod_b\n", "  (import str :as s)\n", "  (module inner_b\n", "    (import json :as j)\n", "    (def fb ((x str)) -> str (j/encode (s/trim x)))))\n");
    let src_rs_let = concat("(def fa ((g (fn (i64) i64))) -> (fn (i64) i64)\n", "  (let (((h (fn (i64) i64)) g)) h))\n", "(def fb ((g (fn (i64) i64))) -> (fn (i64) i64)\n", "  (let* (((h (fn (i64) i64)) g) ((k (fn (i64) i64)) h)) k))\n", "(def fc () -> i64\n", "  (let (((h (fn (i64) i64)) (lambda (x) (+ x 1)))) (funcall h 41)))\n", "(def fc-ret () -> (fn (i64) i64)\n", "  (let* (((h (fn (i64) i64)) (lambda (x) (+ x 1)))) h))\n", "(def fc-cap ((a i64)) -> i64\n", "  (par-let (((h (fn (i64) i64)) (lambda (x) (+ x a)))) (funcall h 41)))\n", "(type F1 (fn (i64) i64))\n", "(def fc-ho ((cb F1)) -> i64\n", "  (let (((h (fn ((fn (i64) i64) i64) i64)) (lambda (g x) (funcall g x))))\n", "    (funcall h cb 41)))\n", "(def fd1 ((xs (vec (fn (i64) i64)))) -> (vec (fn (i64) i64))\n", "  (let (((ys (vec (fn (i64) i64))) xs)) ys))\n", "(def fd2 ((xs (list (fn (i64) i64)))) -> (list (fn (i64) i64))\n", "  (let* (((ys (list (fn (i64) i64))) xs)) ys))\n", "(def fd3 ((p (pair (fn (i64) i64) i64))) -> (pair (fn (i64) i64) i64)\n", "  (let* (((q (pair (fn (i64) i64) i64)) p)) q))\n");
    let p_mac = xar_parse_lisp(src_mac);
    let p_mrs = xar_parse_lisp(src_mac_rs);
    let p_ts = xar_parse_lisp(src_ts);
    let p_let = xar_parse_lisp(src_rs_let);
    if (head(p_mac).is_none() ||
        head(p_mrs).is_none() ||
        head(p_ts).is_none() ||
        head(p_let).is_none()) {
        xar_st_report("neon-n23-n24-n25", None, "parse failure in regression test sources")
    } else {
        xar_st_m_render_src(
            src_mac,
            tail(p_mac),
            m_py("py")(m_js("js"), m_ts("ts"), m_rs("rust")),
            {
                let mrs_out = xar_st_m_rs(src_mac_rs, tail(p_mrs), "rust", None);
                let ts_out = xar_st_m_rs(src_ts, tail(p_ts), "ts", None);
                let let_rs = xar_st_m_rs(src_rs_let, tail(p_let), "rust", None);
                xar_with_py_js_check(
                    td,
                    "n23m",
                    m_py,
                    m_js,
                    py_ok,
                    py_err,
                    js_ok,
                    js_err,
                    xar_st_m_with_val(
                        td,
                        (mts_ok(mts_err, "n23_mac.ts", m_ts, "ts"))(
                            ts_ok(ts_err, "n24_hoist.ts", ts_out, "ts"),
                            mrs_ok(mrs_err, "n23_typed_mac.rs", mrs_out, "rust"),
                            lrs_ok(lrs_err, "n25_let_fn.rs", let_rs, "rust")
                        ),
                        {
                            let n23_chk = if (!(al_truthy(&(xar_str_contains_p(m_py, "defmacro("))))) {
                                if (!(al_truthy(&(xar_str_contains_p(m_js, "defmacro("))))) {
                                    if (!(al_truthy(&(xar_str_contains_p(m_ts, "defmacro("))))) {
                                        if (!(al_truthy(&(xar_str_contains_p(m_rs, "defmacro("))))) {
                                            if al_truthy(&(xar_has_all(
                                                    m_py,
                                                    "# Top-level addition macro.\n# macro\ndef add_mac(a, b):",
                                                    "# macro\ndef m_mac__try_it(thunk):",
                                                    "# macro\ndef m_mac__when_mac(c, *body):"
                                                ))) {
                                                if al_truthy(&(xar_has_all(
                                                        m_js,
                                                        "/** Top-level addition macro. */\n// macro\nfunction addMac(a, b)",
                                                        "// macro\nfunction m_mac__whenMac(c, ...body)"
                                                    ))) {
                                                    if al_truthy(&(xar_has_all(
                                                            m_ts,
                                                            "import * as result from \"./result\";",
                                                            "// macro\nexport function addMac(a: unknown, b: unknown): unknown",
                                                            "  // macro\n  export function whenMac(c: unknown, ...body: readonly unknown[]): unknown"
                                                        ))) {
                                                        xar_has_all(
                                                            m_rs,
                                                            "/// Top-level addition macro.\n// macro\npub fn add_mac(a: Val, b: Val) -> Val",
                                                            "    /// Captures thunk error.\n    // macro\n    pub fn try_it(thunk: Val) -> Val",
                                                            "    // macro\n    pub fn when_mac(c: Val, body: Val) -> Val"
                                                        )
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            let imp_s_pos = string_find(ts_out, "import * as s from \"./str\";", 0);
                            let imp_s_dup = if (imp_s_pos < 0) {
                                -1
                            } else {
                                string_find(ts_out, "import * as s from \"./str\";", al_wrap((imp_s_pos + 1)))
                            };
                            let ns_a_pos = string_find(ts_out, "/** First module doc. */\nexport namespace mod_a", 0);
                            let imp_j_pos = string_find(ts_out, "import * as j from \"./json\";", 0);
                            let ns_b_pos = string_find(ts_out, "/** Second module doc. */\nexport namespace mod_b", 0);
                            let n24_chk = if (imp_s_pos >= 0) {
                                if (imp_s_dup < 0) {
                                    if (ns_a_pos >= 0) {
                                        if (imp_s_pos < ns_a_pos) {
                                            if (imp_j_pos >= 0) {
                                                if (ns_b_pos >= 0) {
                                                    if (imp_j_pos < ns_b_pos) {
                                                        xar_st_m_chk(
                                                            ts_out,
                                                            _has(
                                                                "import * as result from \"./result\";",
                                                                "import { join } from \"./path\";",
                                                                "  /** Child doc after imports. */\n  export function fa("
                                                            ),
                                                            _no("  import ")
                                                        )
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            let n25_chk = xar_st_m_chk(
                                let_rs,
                                _has(
                                    "let h = g;",
                                    "let k = h;",
                                    "let h = (|x: i64| -> i64 {",
                                    "let ys: Vec<Box<dyn Fn(i64) -> i64>> = xs;",
                                    "let q: (Box<dyn Fn(i64) -> i64>, i64) = p;"
                                ),
                                _no("let h: impl Fn", "let k: impl Fn")
                            );
                            let ok = if al_truthy(&(py_ok)) {
                                if al_truthy(&(js_ok)) {
                                    if al_truthy(&(mts_ok)) {
                                        if al_truthy(&(ts_ok)) {
                                            if al_truthy(&(mrs_ok)) {
                                                if al_truthy(&(lrs_ok)) {
                                                    if al_truthy(&(n23_chk)) {
                                                        (if al_truthy(&(n24_chk)) { n25_chk } else { None })
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            xar_st_report(
                                "neon-n23-n24-n25",
                                ok,
                                if al_truthy(&(ok)) {
                                    "N-23 defmacro (Py/JS/TS/Rust), N-24 TS hoisted imports + dedup + docs, N-25 Rust let/let* fn bindings"
                                } else {
                                    concat(xar_st_m_okstrs(
                                        "py"(py_ok, py_err),
                                        "js"(js_ok, js_err),
                                        "mts"(mts_ok, mts_err),
                                        "ts"(ts_ok, ts_err),
                                        "mrs"(mrs_ok, mrs_err),
                                        "lrs"(lrs_ok, lrs_err)
                                    ), xar_st_m_flags("n23"(n23_chk), "n24"(n24_chk), "n25"(n25_chk)), " errs=", py_err, "|", js_err, "|", mts_err, "|", ts_err, "|", mrs_err, "|", lrs_err)
                                }
                            )
                        }
                    )
                )
            }
        )
    }
}

/// Check Wave-T7 tuple, binding, narrowing, callable and future types across the seven original targets.
/// Exercise effect polymorphism and validate output with the host tools when available.
// !caps: (!io !fs !exec)
pub fn xar_st_t7_types_all_langs(td: Val) -> Val {
    let src = concat("(data (Option a) None (Some (val a)))\n", "(type MaybeInt (? i64))\n", "(type MaybeFn (? (fn (i64) i64)))\n", "(type Triple (tuple i64 str bool))\n", "(type Single (tuple i64))\n", "(type IntFut (future i64))\n", "(type AnyFut future)\n", "(type PureThunk (fn () i64 ()))\n", "(type IoCb (fn (i64) str !io))\n", "(type RetOne (values i64))\n", "(type RetTwo (values i64 str))\n", "(type (EffAlias a !e) (fn (a) a !e))\n", "(type LongFnEmptyEff (fn (VeryLongTypeNameOne VeryLongTypeNameTwo VeryLongTypeNameThree) VeryLongReturnTypeName ()))\n", "(def !reset ((b i64)) -> i64 (+ b 1))\n", "(def keep-bang-call ((!buf i64)) -> i64\n", "  (!reset !buf)\n", "  !buf)\n", "(def single-val ((n i64)) -> (values i64)\n", "  (values n))\n", "(def empty-vals () -> (values)\n", "  (values))\n", "(def use-single-bind ((n i64)) -> i64\n", "  (+ 1 (bind ((a i64)) (single-val n) a)))\n", "(def maybe-inc ((x (? i64)) (xs (list (? i64)))) -> (? i64)\n", "  (if (null x) nil (+ x 1)))\n", "(def pair-vals ((n i64)) -> (values i64 str)\n", "  (values (+ n 1) \"ok\"))\n", "(def use-typed-bind ((n i64)) -> i64\n", "  (bind ((a i64) (b str)) (pair-vals n)\n", "    (mv-let ((c i64) d) (values a (len b))\n", "      (+ c d))))\n", "(def use-typed-lambda ((n i64)) -> i64\n", "  (let ((add (lambda ((x i64) y) -> i64 (+ x y)))\n", "        (inc (lambda ((z i64)) (+ z 1))))\n", "    (funcall add (funcall inc n) 10)))\n", "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n", "  (match o\n", "    (None None)\n", "    ((Some v) (Some (funcall f v)))))\n", "(def (with-io-eff a !e) ((f (fn (a) a (!io !e))) (x a)) -> a (!io !e)\n", "  (funcall f x))\n", "(def run-pure-cb ((f (fn () i64 ()))) -> i64 (!pure)\n", "  (funcall f))\n", "(def mk-triple () -> (tuple i64 str bool)\n", "  #(1 \"hi\" t))\n", "(def mk-single ((n i64)) -> (tuple i64)\n", "  #(n))\n", "(def fut-pass ((ft (future i64)) (raw future)) -> (future i64)\n", "  (if (null raw) ft ft))\n", "(def t7-demo () -> i64\n", "  (let* ((a (use-typed-bind 10))\n", "         (b (use-typed-lambda 5))\n", "         (c (maybe-inc 3 nil))\n", "         (d (run-pure-cb (lambda () -> i64 7)))\n", "         (e (use-single-bind 2))\n", "         (f (keep-bang-call 4)))\n", "    (+ (+ (+ a b) (+ c d)) (+ e f))))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("t7-types-all-langs", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render_src(
            src,
            forms,
            py("py")(
                js("js"),
                ts("ts"),
                rs("rust"),
                go_out(_go),
                erl_out("erl"),
                cmp_src(_cmp_src),
                cmp_ast(_cmp)
            ),
            xar_with_py_js_check(
                td,
                "t7ty",
                py,
                js,
                py_syn_ok,
                py_syn_err,
                js_syn_ok,
                js_syn_err,
                xar_st_m_with_val(
                    td,
                    (ts_ok(ts_err, "t7_typing.ts", ts, "ts"))(
                        go_ok(go_err, "t7_typing.go", go_out, "go"),
                        erl_ok(erl_err, "alien_mod.erl", erl_out, "erl")
                    ),
                    {
                        let pyb = xar_which_cached("python3", td);
                        let nodeb = xar_which_cached("node", td);
                        let py_want = "47";
                        let js_want = "47";
                        let (py_run0, py_det) = xar_exec_expect(
                        "python3",
                        pyb,
                        vec![pyb, "-"],
                        concat(py, "\nprint(t7_demo())\n"),
                        py_want,
                        "t7-types python",
                        concat(td, "/x")
                    );
                        let (js_run, js_det) = xar_exec_expect(
                        "node",
                        nodeb,
                        vec![nodeb, "-"],
                        concat(js, "\nconsole.log(String(t7Demo()));\n"),
                        js_want,
                        "t7-types node",
                        concat(td, "/x")
                    );
                        let py_any_src = "(def any-tup ((x tuple) (y (? any))) -> (? any) (if (null y) nil x))\n";
                        let py_any_p = xar_parse_lisp(py_any_src);
                        let py_any_ok = if (head(py_any_p).is_none() || (pyb == "")) {
                            true
                        } else {
                            {
                                let pya = xar_st_m_rs(py_any_src, tail(py_any_p), "py", None);
                                let rr = sys_exec(vec![pyb, "-"], concat(pya, "\nprint(any_tup((1,), 2))\n"));
                                ((head(rr) == 0) && (xar_trim(head(tail(rr))) == "(1,)"))
                            }
                        };
                        let py_run = (if al_truthy(&(py_any_ok)) { py_run0 } else { None });
                        let py_chk = xar_st_m_chk(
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
                                "def fut_pass(ft: Future[int], raw: Future[Any]) -> Future[int]:"
                            ),
                            _no("def option_map[A, B,", "# !caps: (!reset !buf)")
                        );
                        let js_chk = xar_st_m_chk(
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
                                "function optionMap(o, f)"
                            ),
                            _no("@template A, B,", "@caps (!reset !buf)")
                        );
                        let ts_chk = xar_st_m_chk(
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
                                "/** @caps (!io !e) */\nexport function withIoEff<A>(f: ((a0: A) => A), x: A): A"
                            ),
                            _no("optionMap<A, B,")
                        );
                        let rs_chk = xar_st_m_chk(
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
                                "// !caps: (!io !e)\npub fn with_io_eff<A>(f: impl Fn(A) -> A, x: A) -> A"
                            ),
                            _no("option_map<A, B,")
                        );
                        let go_chk = xar_st_m_chk(
                            go_out,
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
                                "// !caps: (!io !e)\nfunc withIoEff[A any](f func(A) A, x A) A"
                            ),
                            _no("optionMap[A any, B any,")
                        );
                        let erl_chk = xar_st_m_chk(
                            erl_out,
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
                                "% !caps: (!io !e)\n% -spec with_io_eff(fun((A) -> A), A) -> A."
                            ),
                            _no("effalias(A,")
                        );
                        let cmp_ok = if (!head(xar_parse_lisp(cmp_src)).is_none()) {
                            if (!head(xar_parse_lisp(cmp_ast)).is_none()) {
                                if (!(al_truthy(&(xar_str_contains_p(cmp_ast, "verylongreturntypename\n      nil"))))) {
                                    if al_truthy(&(xar_has_all(
                                            cmp_src,
                                            "(? i64)",
                                            "(tuple i64 str bool)",
                                            "(future i64)",
                                            "(fn () i64 ())",
                                            "(fn (a) b !e)",
                                            "(def (option-map a b !e)",
                                            "(lambda ((x i64) y) -> i64",
                                            "(bind ((a i64) (b str))"
                                        ))) {
                                        xar_has_all(
                                            cmp_ast,
                                            "(? i64)",
                                            "(tuple i64 str bool)",
                                            "(future i64)",
                                            "(fn () i64 ())",
                                            "(fn (a) b !e)",
                                            "(def (option-map a b !e)",
                                            "(lambda ((x i64) y) -> i64",
                                            "(bind ((a i64) (b str))"
                                        )
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        let ok = if al_truthy(&(py_syn_ok)) {
                            if al_truthy(&(js_syn_ok)) {
                                if al_truthy(&(ts_ok)) {
                                    if al_truthy(&(go_ok)) {
                                        if al_truthy(&(erl_ok)) {
                                            if al_truthy(&(py_run)) {
                                                if al_truthy(&(js_run)) {
                                                    if al_truthy(&(py_chk)) {
                                                        if al_truthy(&(js_chk)) {
                                                            if al_truthy(&(ts_chk)) {
                                                                if al_truthy(&(rs_chk)) {
                                                                    (if al_truthy(&(go_chk)) { (if al_truthy(&(erl_chk)) { cmp_ok } else { None }) } else { None })
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        xar_st_report(
                            "t7-types-all-langs",
                            ok,
                            if al_truthy(&(ok)) {
                                concat("all 7 targets + py/js run=47 + TS/gofmt/erlc + compact ok", xar_live_skip_note(py_det, js_det))
                            } else {
                                concat(xar_st_m_okstrs(
                                    "py-syn"(py_syn_ok, py_syn_err),
                                    "js-syn"(js_syn_ok, js_syn_err),
                                    "ts"(ts_ok, ts_err),
                                    "go"(go_ok, go_err),
                                    "erl"(erl_ok, erl_err)
                                ), " py-run=", (if al_truthy(&(py_run)) { "t" } else { concat("nil(", py_det, ")") }), " js-run=", (if al_truthy(&(js_run)) { "t" } else { concat("nil(", js_det, ")") }), xar_st_m_flags(
                                    "py"(py_chk),
                                    "js"(js_chk),
                                    "ts-c"(ts_chk),
                                    "rs"(rs_chk),
                                    "go-c"(go_chk),
                                    "erl-c"(erl_chk),
                                    "cmp"(cmp_ok)
                                ))
                            }
                        )
                    }
                )
            )
        )
    }
}

/// Compute the longest single line length in a rendered output string for readability checks.
pub fn xar_st_max_line_len_loop(s: String, i: i64, n: i64, mx: i64) -> i64 {
    if (i >= n) {
        mx
    } else {
        let nl = string_find(s, "\n", i);
        let end = (if (nl < 0) { n } else { nl });
        let ln = al_wrap((end - i));
        let mx2 = (if (ln > mx) { ln } else { mx });
        xar_st_max_line_len_loop(s, al_wrap((end + 1)), n, mx2)
    }
}

/// Verify multi-line formatting across Go, JS, TS, Python, Rust, and Erlang avoids giant single-line match/guard/list/and chains.
// !caps: (!io !fs !exec)
pub fn xar_st_readable_multiline(td: Val) -> Val {
    let src = concat("(data (Option a) (None) (Some (val a)))\n", "(data Req (JitReq (reply-pid pid) (reply-port i64) (code list) (fn-name str) (payload map)) (Bye))\n", "(def unwrap-pos ((opt (Option i64)) (fallback i64 (>= fallback 0))) -> (i64 (>= result 0))\n", "  (match opt\n", "    (None fallback)\n", "    ((Some v) :when (> v 0) v)\n", "    ((Some _) fallback)))\n", "(def handle-req ((r Req)) -> i64\n", "  (match r\n", "    ((JitReq reply-pid reply-port code fn-name payload) :when (and (>= reply-port 1024) (<= reply-port 65535))\n", "     reply-port)\n", "    (Bye 0)))\n", "(def big-struct (a b c d e f g h)\n", "  (list 'summary (list 'alpha a 'beta b 'gamma c 'delta d) (list 'epsilon e 'zeta f 'eta g 'theta h)))\n", "(def long-and (a b c d e f)\n", "  (and (numberp a) (> a 0) (numberp b) (> b 0) (numberp c) (> c 0) (numberp d) (> d 0) (numberp e) (numberp f)))\n", "(def bad-subpat ((opt (Option any))) -> i64\n", "  (match opt ((Some (cons 1)) 5) (_ 0)))\n", "(def long-py-guard ((opt (Option i64)) (a i64) (b i64) (c i64) (d i64)) -> i64\n", "  (match opt ((Some v) :when (and (> v 0) (> a 0) (> b 0) (> c 0) (> d 0) (< v 100) (< a 100) (< b 100) (< c 100)) v) (_ -1)))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("readable-multiline", None, tail(pres))
    } else {
        let forms = tail(pres);
        xar_st_m_render_src(
            src,
            forms,
            py("py")(js("js"), ts("ts"), rs("rust"), go("go"), er("erl")),
            xar_with_py_js_check(
                td,
                "ml",
                py,
                js,
                py_ok,
                py_err,
                js_ok,
                js_err,
                {
                    let (go_ok, go_err) = xar_st_go_check_one(td, "ml", go);
                    xar_st_m_with_val(
                        td,
                        (er_ok(er_err, "alien_mod.erl", er, "erl"))(),
                        {
                            let mx_py = xar_st_max_line_len_loop(py, 0, py.len(), 0);
                            let mx_js = xar_st_max_line_len_loop(js, 0, js.len(), 0);
                            let mx_ts = xar_st_max_line_len_loop(ts, 0, ts.len(), 0);
                            let mx_rs = xar_st_max_line_len_loop(rs, 0, rs.len(), 0);
                            let mx_go = xar_st_max_line_len_loop(go, 0, go.len(), 0);
                            let mx_er = xar_st_max_line_len_loop(er, 0, er.len(), 0);
                            let go_clean = xar_st_m_chk(
                                go,
                                _has(
                                    "if __xar_v, ok := __xar_m.(Some[int64]); ok",
                                    "if __xar_v, ok := __xar_m.(JitReq); ok",
                                    "if _, ok := __xar_m.(Some[any]); ok {\n\t\tif false {"
                                ),
                                _no("func() bool { _, ok :=", "&& func(")
                            );
                            let js_clean = xar_st_m_chk(js, _has("const replyPid = __xar_m.replyPid;"), _no("&& ((replyPid"));
                            let py_clean = if al_truthy(&(xar_str_contains_p(py, "\n            (a > 0) and\n"))) {
                                (xar_wrap_py_cond("(a) and\n(b)") == "(\n    (a) and\n    (b)\n)")
                            } else {
                                None
                            };
                            let lens_ok = ((mx_py <= 125) && ((mx_rs <= 125) && ((mx_go <= 105) && (mx_er <= 175))));
                            let ok = if al_truthy(&(py_ok)) {
                                if al_truthy(&(js_ok)) {
                                    if al_truthy(&(go_ok)) {
                                        if al_truthy(&(er_ok)) {
                                            if al_truthy(&(go_clean)) {
                                                if al_truthy(&(js_clean)) {
                                                    (if al_truthy(&(py_clean)) { lens_ok } else { None })
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            xar_st_report(
                                "readable-multiline",
                                ok,
                                concat("py=", mx_py.to_string(), " js=", mx_js.to_string(), " ts=", mx_ts.to_string(), " rs=", mx_rs.to_string(), " go=", mx_go.to_string(), " erl=", mx_er.to_string(), " syn=", xar_okstr(py_ok, py_err), "/", xar_okstr(js_ok, js_err), "/", xar_okstr(go_ok, go_err), "/", xar_okstr(er_ok, er_err), " clean=", xar_st_m_tf(go_clean), "/", xar_st_m_tf(js_clean), "/", xar_st_m_tf(py_clean))
                            )
                        }
                    )
                }
            )
        )
    }
}

/// Verify improper `case` key lists raise a clean error (never uncaught `Expected pair`) across all 6
/// non-compact targets.
// !caps: !try
pub fn xar_st_r17_improper_case_ok(forms: Val, langs: Val) -> Val {
    if langs.is_none() {
        true
    } else {
        let lg = head(langs);
        let tr = xa_try(
            (|| {
                xar_render_program(forms, lg, None)
            })
        );
        if (vecp(tr) &&
            al_eq(al_at(tr, 0), sym("err")) &&
            al_truthy(&(xar_str_contains_p((al_at(tr, 1)).to_string(), "proper list")))) {
            xar_st_r17_improper_case_ok(forms, tail(langs))
        } else {
            None
        }
    }
}

/// Validate an Erlang rendered string by writing it to `alien_mod.erl`, running `erlc`, and cleaning up.
// !caps: (!io !fs !exec)
pub fn xar_st_check_erl_str(td: Val, src_erl: Val) -> Val {
    xar_st_m_with_val(td, (ok(err, "alien_mod.erl", src_erl, "erl"))(), (ok, err))
}

/// Check R1..R9 renderer regressions across Py/JS/TS/Rust/Go/Erlang with live tool validation.
// !caps: (!io !fs !exec !try)
pub fn xar_st_neon_r1_r9(td: Val) -> Val {
    let s_r1 = "(def main () (let ((x 1)) x) (let ((x 2)) x))\n";
    let s_r2 = "(defmacro m-qq (x) ``(+ ,,x 1))\n(defmacro m-bad-th () `(->>))\n(def main () 42)\n";
    let s_r2_rs = "(newtype Score i64)\n(def main () 42)\n";
    let s_r3 = concat("(module adt.core\n", "  (export Option None Some unwrap-or)\n", "  (data (Option a) (None) (Some (val a)))\n", "  (def unwrap-or ((o (Option i64)) (d i64)) -> i64 (match o (None d) ((Some v) v))))\n", "(import adt.core :as adt)\n", "(def main () (adt/unwrap-or (adt/Some 7) 0))\n");
    let s_r456 = concat("(struct ri22b (p i64) (q i64))\n", "(struct Pair2 (a-1 i64) (a1 i64))\n", "(def f (x y) (match (list x y) ((list a b) :when (eq a (not b)) 1) (_ 0)))\n", "(def main () (let ((p (make-pair2 10 20))) (list (f t nil) (ri22b-p (make-ri22b 42 7)) (pair2-a-1 p) (pair2-a1 p))))\n");
    let s_r7 = "(def f (x) (match x (_ 2) (\"a\" 1)))\n(def main () (f \"a\"))\n";
    let s_r8 = "(def main () (let ((v (f64-vec-from-list (list 1.5 2.5)))) (list (f64-vec-len v) (f64-vec-ref v 1))))\n";
    let s_r9 = concat("(def sum-all (a &rest xs) (cons a xs))\n", "(defmacro m-var (&rest xs) `(list ,@xs))\n", "(def main () (list (sum-all 1 2 3) (m-var 4 5 6)))\n");
    let p1 = xar_parse_lisp(s_r1);
    let p2 = xar_parse_lisp(s_r2);
    let p2r = xar_parse_lisp(s_r2_rs);
    let p3 = xar_parse_lisp(s_r3);
    let p456 = xar_parse_lisp(s_r456);
    let p7 = xar_parse_lisp(s_r7);
    let p8 = xar_parse_lisp(s_r8);
    let p9 = xar_parse_lisp(s_r9);
    if (head(p1).is_none() ||
        head(p2).is_none() ||
        head(p2r).is_none() ||
        head(p3).is_none() ||
        head(p456).is_none() ||
        head(p7).is_none() ||
        head(p8).is_none() ||
        head(p9).is_none()) {
        (None, "parse error in r1-r9 fixtures")
    } else {
        xar_st_m_render(
            tail(p1),
            r1_js("js")(r1_ts("ts"), r1_go("go")),
            {
                let r2_erl = xar_st_m_r(tail(p2), "erl", None);
                let r2_rs = xar_st_m_r(tail(p2r), "rust", None);
                let r2_go = xar_st_m_r(tail(p2), "go", None);
                let r3_ts = xar_st_m_rs(s_r3, tail(p3), "ts", None);
                let r456_erl = xar_st_m_rs(s_r456, tail(p456), "erl", None);
                let r7_py = xar_st_m_r(tail(p7), "py", None);
                xar_st_m_render(
                    tail(p8),
                    r8_py("py")(r8_js("js"), r8_go("go"), r8_erl("erl")),
                    xar_st_m_render(
                        tail(p9),
                        r9_py("py")(r9_go("go"), r9_erl("erl")),
                        {
                            let f_r1js = xar_path_join(td, "r1.js");
                            let f_r1ts = xar_path_join(td, "r1.ts");
                            let f_r1go = xar_path_join(td, "r1.go");
                            let f_r3ts = xar_path_join(td, "r3.ts");
                            write_file(f_r1js, r1_js);
                            write_file(f_r1ts, r1_ts);
                            write_file(f_r1go, r1_go);
                            write_file(f_r3ts, r3_ts);
                            let (ok1j, e1j) = xar_validate_js(f_r1js);
                            let (ok1t, e1t) = xar_validate_ts(f_r1ts);
                            let (ok1g, e1g) = xar_validate_go(f_r1go);
                            let (ok2e, e2e) = xar_st_check_erl_str(td, r2_erl);
                            let (ok3t, e3t) = xar_validate_ts(f_r3ts);
                            let (ok456, e456) = xar_st_check_erl_str(td, r456_erl);
                            let (ok8e, e8e) = xar_st_check_erl_str(td, r8_erl);
                            let (ok9e, e9e) = xar_st_check_erl_str(td, r9_erl);
                            xar_safe_unlink(f_r1js);
                            xar_safe_unlink(f_r1ts);
                            xar_safe_unlink(f_r1go);
                            xar_safe_unlink(f_r3ts);
                            let ok7 = xar_st_run_py(td, "r7 wildcard", r7_py, "print(main())", "2");
                            let ok8p = xar_st_run_py(td, "r8 f64-vec py", r8_py, "print(main())", "[2, 2.5]");
                            let nodeb = xar_which_cached("node", td);
                            let ok8j = xar_exec_expect_ok(
                                "node",
                                nodeb,
                                vec![nodeb, "-"],
                                concat(r8_js, "\nconsole.log(main().map(String).join(','));\n"),
                                "2,2.5",
                                "r8 f64-vec js",
                                concat(td, "/x")
                            );
                            let txt_ok = if al_truthy(&(xar_st_m_chk(
                                    r2_rs,
                                    _has("#[repr(transparent)]", "pub struct Score(pub i64);"),
                                    _no("newtype(", "al_toplevel")
                                ))) {
                                if al_truthy(&(xar_str_contains_p(r2_erl, "[quasiquote, ['+', [unquote, X], 1]]"))) {
                                    if al_truthy(&(xar_str_contains_p(r2_go, "alList(alSym(\"unquote\"), alUnquote(x))"))) {
                                        if al_truthy(&(xar_st_m_chk(r3_ts, _has("adt.core.unwrapOr(adt.core.Some(7n), 0n)"), _no("import adt = adt.core;")))) {
                                            if al_truthy(&(xar_st_m_chk(r456_erl, _has("make_pair2(A1, A1_1)"), _no("ri22b_p(X)")))) {
                                                if al_truthy(&(xar_str_contains_p(r8_go, "alVecFromList("))) {
                                                    if al_truthy(&(xar_has_all(r9_py, "def sum_all(a, *xs):", "def m_var(*xs):"))) {
                                                        if al_truthy(&(xar_has_all(r9_go, "func sumAll(a any, xs ...any) any", "func mVar(xs ...any) any"))) {
                                                            xar_has_all(r9_erl, "sum_all(1, [2, 3])", "m_var([4, 5, 6])")
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            let all_ok = if al_truthy(&(ok1j)) {
                                if al_truthy(&(ok1t)) {
                                    if al_truthy(&(ok1g)) {
                                        if al_truthy(&(ok2e)) {
                                            if al_truthy(&(ok3t)) {
                                                if al_truthy(&(ok456)) {
                                                    if al_truthy(&(ok8e)) {
                                                        if al_truthy(&(ok9e)) {
                                                            if al_truthy(&(ok7)) {
                                                                (if al_truthy(&(ok8p)) { (if al_truthy(&(ok8j)) { txt_ok } else { None }) } else { None })
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            (all_ok, if al_truthy(&(all_ok)) {
                                ""
                            } else {
                                concat("r1-r9[1j=", xar_okstr(ok1j, e1j), " 1t=", xar_okstr(ok1t, e1t), " 1g=", xar_okstr(ok1g, e1g), " 2e=", xar_okstr(ok2e, e2e), " 3t=", xar_okstr(ok3t, e3t), " 456=", xar_okstr(ok456, e456), " 8e=", xar_okstr(ok8e, e8e), " 9e=", xar_okstr(ok9e, e9e), xar_st_m_flags("7"(ok7), "8p"(ok8p), "8j"(ok8j), "txt"(txt_ok)), "]")
                            })
                        }
                    )
                )
            }
        )
    }
}

/// Compile and execute an Erlang rendered module via `erlc` + `erl -noshell`, checking output equals
/// `want` (reporting `[SKIP]` when `erlc` or `erl` is absent).
// !caps: (!io !fs !exec)
pub fn xar_st_run_erl(td: Val, label: Val, src_erl: Val, eval_expr: Val, want: Val) -> Val {
    let erlc = xar_which_cached("erlc", td);
    let erl = xar_which("erl");
    if (erlc == "") {
        xar_skip("erlc", label, concat(td, "/x"));
        true
    } else if (erl == "") {
        xar_skip("erl", label, concat(td, "/x"));
        true
    } else {
        let ep = xar_path_join(td, "alien_mod.erl");
        write_file(ep, src_erl);
        let cr = sys_exec(vec![erlc, "-o", td, ep], "");
        xar_safe_unlink(ep);
        if (!(head(cr) == 0)) {
            xar_safe_unlink(xar_path_join(td, "alien_mod.beam"));
            None
        } else {
            let rr = sys_exec(
                vec![
                    erl,
                    "-noshell",
                    "-pa",
                    td,
                    "-eval",
                    concat("io:format(\"~p~n\", [", eval_expr, "]), halt(0).")
                ],
                ""
            );
            xar_safe_unlink(xar_path_join(td, "alien_mod.beam"));
            ((head(rr) == 0) && (xar_trim(head(tail(rr))) == want))
        }
    }
}

/// Build a repeated ASCII string of length `n` for testing >255-byte Erlang atom truncation.
pub fn xar_st_repeat_a(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        bytes_concat(acc)
    } else {
        xar_st_repeat_a(al_wrap((n - 1)), cons("a", acc))
    }
}

/// Check R10..R17 renderer regressions across Py/JS/TS/Go/Erlang/compact with live tool validation.
// !caps: (!io !fs !exec !try)
pub fn xar_st_neon_r10_r17(td: Val) -> Val {
    let long_nm = xar_st_repeat_a(300, None);
    let huge_int = "179769313486231580793728971405303415079934132710037826936173778980444968292764750946649017977587207096330286416692887910946555547851940402630657488671505820681908902000708383676273854845817711531764475730270069855571366959622842914819860834936475292719074168444365510704342711559699508093042880177904174497792";
    let s_r10 = concat("(def ", long_nm, " (x) x)\n", "(def main () (list (f64 ", huge_int, ") (f64 -", huge_int, ") (", long_nm, " 1)))\n");
    let s_r11 = "(data Box (Va (v i64)) (Vb (v i64)))\n(def unwrap ((b Box)) -> i64 (match b ((or (Va x) (Vb x)) (+ x 1))))\n";
    let s_r12_py = concat(";; doc", bytes_byte(0), "nul\n(def main () 42)\n");
    let s_r12_erl = concat(";; bad ", bytes_byte(255), bytes_byte(254), bytes_byte(0), "\n(def main () 42)\n");
    let s_r13 = "(data (GBox a) (GBox (v a)))\n(def unwrap ((g (GBox i64))) -> i64 (match g ((GBox x) x)))\n(def main () (unwrap (GBox 9)))\n";
    let s_r14 = "(def id-any ((x any)) -> any x)\n(def id-pid ((p pid)) -> pid p)\n(def main () (list (f64/ 1.0 0.0) (id-any 7)))\n";
    let s_r15 = "(def f (x) (match x ('(1 2) \"list\") ('#(3 4) \"vec\") (_ \"miss\")))\n(def main () (list (f '(1 2)) (f '#(3 4)) (f '(1 3))))\n";
    let s_r16 = "(def mk (t) (cons 1 t))\n(def main () (list (fxshl 1 64) (fxshr 16 66) (match (mk nil) ((list a) a) (_ -1))))\n";
    let s_r17_cmp = "(defun f (x) (string-append x \"!\"))\n";
    let s_r17_bad = "(def main () (case 1 ((1 . 2) 3)))\n";
    let p10 = xar_parse_lisp(s_r10);
    let p11 = xar_parse_lisp(s_r11);
    let p12p = xar_parse_lisp(s_r12_py);
    let p12e = xar_parse_lisp(s_r12_erl);
    let p13 = xar_parse_lisp(s_r13);
    let p14 = xar_parse_lisp(s_r14);
    let p15 = xar_parse_lisp(s_r15);
    let p16 = xar_parse_lisp(s_r16);
    let p17c = xar_parse_lisp(s_r17_cmp);
    let p17b = xar_parse_lisp(s_r17_bad);
    if (head(p10).is_none() ||
        head(p11).is_none() ||
        head(p12p).is_none() ||
        head(p12e).is_none() ||
        head(p13).is_none() ||
        head(p14).is_none() ||
        head(p15).is_none() ||
        head(p16).is_none() ||
        head(p17c).is_none() ||
        head(p17b).is_none()) {
        (None, "parse error in r10-r17 fixtures")
    } else {
        let r10_erl = xar_st_m_r(tail(p10), "erl", None);
        let r11_go = xar_st_m_rgo(s_r11, tail(p11), None);
        let r12_py = xar_st_m_rs(s_r12_py, tail(p12p), "py", None);
        let r12_erl = xar_st_m_rs(s_r12_erl, tail(p12e), "erl", None);
        xar_st_m_render_src(
            s_r13,
            tail(p13),
            r13_py("py")(r13_go(_go)),
            {
                let r14_py = xar_st_m_r(tail(p14), "py", None);
                let r15_js = xar_st_m_r(tail(p15), "js", None);
                xar_st_m_render(
                    tail(p16),
                    r16_go("go")(r16_erl("erl")),
                    {
                        let r17_out = xar_st_m_rcmp_src(s_r17_cmp, tail(p17c), map_put(HashMap::new(), "annotate", true));
                        let f11 = xar_path_join(td, "r11.go");
                        let f12p = xar_path_join(td, "r12.py");
                        let f13g = xar_path_join(td, "r13.go");
                        let f16g = xar_path_join(td, "r16.go");
                        write_file(f11, r11_go);
                        write_file(f12p, r12_py);
                        write_file(f13g, r13_go);
                        write_file(f16g, r16_go);
                        let (ok10, e10) = xar_st_check_erl_str(td, r10_erl);
                        let (ok11, e11) = xar_validate_go(f11);
                        let (ok12p, e12p) = xar_validate_py(f12p);
                        let (ok12e, e12e) = xar_st_check_erl_str(td, r12_erl);
                        let (ok13g, e13g) = xar_validate_go(f13g);
                        let (ok16g, e16g) = xar_validate_go(f16g);
                        let (ok16e, e16e) = xar_st_check_erl_str(td, r16_erl);
                        xar_safe_unlink(f11);
                        xar_safe_unlink(f12p);
                        xar_safe_unlink(f13g);
                        xar_safe_unlink(f16g);
                        let ok10r = xar_st_run_erl(td, "r10 erl huge f64", r10_erl, "alien_mod:main()", "[al_inf,al_neg_inf,1]");
                        let ok13p = xar_st_run_py(td, "r13 py gbox", r13_py, "print(main())", "9");
                        let ok14p = xar_st_run_py(td, "r14 py f64div", r14_py, "print(main())", "[inf, 7]");
                        let nodeb = xar_which_cached("node", td);
                        let ok15j = xar_exec_expect_ok(
                            "node",
                            nodeb,
                            vec![nodeb, "-"],
                            concat(r15_js, "\nconsole.log(main().join(','));\n"),
                            "list,vec,miss",
                            "r15 js quote match",
                            concat(td, "/x")
                        );
                        let ok17b = xar_st_r17_improper_case_ok(tail(p17b), vec!["py", "js", "ts", "rust", "go", "erl"]);
                        let txt_ok = if al_truthy(&(xar_has_all(r10_erl, "al_f64(", "error:badarg ->", "_h"))) {
                            if al_truthy(&(xar_has_all(
                                    r11_go,
                                    "if __xar_v, ok := __xar_m.(Va); ok",
                                    "if __xar_v, ok := __xar_m.(Vb); ok",
                                    "x := __xar_v.V"
                                ))) {
                                if (bytes_find_byte(r12_py, 0, 0) < 0) {
                                    if (!(al_truthy(&(xar_str_contains_p(r13_py, "GBox = GBox[A]"))))) {
                                        if al_truthy(&(xar_st_m_chk(r13_go, _has("GBox[int64]{V: 9}"), _no("type GBox[A any] interface")))) {
                                            if al_truthy(&(xar_has_all(r14_py, "from __future__ import annotations", "al_div(1.0, 0.0)"))) {
                                                if al_truthy(&(xar_str_contains_p(r15_js, "al_equal("))) {
                                                    if al_truthy(&(xar_str_contains_p(r16_go, "alShl(1, 64)"))) {
                                                        if al_truthy(&(xar_has_all(r16_erl, "(64 band 63)", "al_cons(1, T)"))) {
                                                            xar_has_all(r17_out, "; Alien: (defun f (x)", "(def f (x) (cat x \"!\"))")
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        let all_ok = if al_truthy(&(ok10)) {
                            if al_truthy(&(ok10r)) {
                                if al_truthy(&(ok11)) {
                                    if al_truthy(&(ok12p)) {
                                        if al_truthy(&(ok12e)) {
                                            if al_truthy(&(ok13g)) {
                                                if al_truthy(&(ok16g)) {
                                                    if al_truthy(&(ok16e)) {
                                                        if al_truthy(&(ok13p)) {
                                                            if al_truthy(&(ok14p)) {
                                                                (if al_truthy(&(ok15j)) { (if al_truthy(&(ok17b)) { txt_ok } else { None }) } else { None })
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        (all_ok, if al_truthy(&(all_ok)) {
                            ""
                        } else {
                            concat("r10-r17[10=", xar_okstr(ok10, e10), " 10r=", xar_st_m_tf(ok10r), " 11=", xar_okstr(ok11, e11), " 12p=", xar_okstr(ok12p, e12p), " 12e=", xar_okstr(ok12e, e12e), " 13g=", xar_okstr(ok13g, e13g), " 16g=", xar_okstr(ok16g, e16g), " 16e=", xar_okstr(ok16e, e16e), xar_st_m_flags("13p"(ok13p), "14p"(ok14p), "15j"(ok15j), "17b"(ok17b), "txt"(txt_ok)), "]")
                        })
                    }
                )
            }
        )
    }
}

/// Regression suite covering all 17 renderer audit findings (R1 through R17) across Py/JS/TS/Rust/Go/Erlang/compact.
// !caps: (!io !fs !exec !try)
pub fn xar_st_neon_r1_r17(td: Val) -> Val {
    let (ok1, err1) = xar_st_neon_r1_r9(td);
    let (ok2, err2) = xar_st_neon_r10_r17(td);
    let ok = (if al_truthy(&(ok1)) { ok2 } else { None });
    xar_st_report(
        "neon-r1-r17",
        ok,
        if al_truthy(&(ok)) {
            "R1-R17 block scoping, qq/macros/rust-top, TS ns-alias, Erl guards/structs/atoms/f64/cons, Py wild/f64/ann, f64-vec, &rest, Go or-binds/GBox, NUL/UTF-8, JS quote-match, shift mask, compact --annotate & case error ok"
        } else {
            concat(err1, " ", err2)
        }
    )
}

/// Repeat a single-byte string `ch` `n` times for constructing long/non-UTF-8 Erlang atom fixtures.
pub fn xar_st_repeat_byte(ch: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        bytes_concat(acc)
    } else {
        xar_st_repeat_byte(ch, al_wrap((n - 1)), cons(ch, acc))
    }
}

/// Verify adversarial review findings H1..H6 (bound `t`, TS tags/imports, multi-variant ADTs, Erlang
/// struct raw-field helpers and non-UTF-8 atom cap, Rust `||` -> `_wild`).
// !caps: (!io !fs !exec !try)
pub fn xar_st_neon_adv_h1_h6(td: Val) -> Val {
    let s_h1 = concat("(def f1 (t) (if t 1 2))\n", "(def f2 (t) (list (and t 99) (or t 99) (not t)))\n", "(def f3 (t) (cond (nil 1) (t 2)))\n", "(def f4 (t) (match t (x :when t 1) (_ 0)))\n", "(def main () (list (f1 nil) (f1 0) (f1 5) (f2 nil) (f2 0) (f2 5) (f3 nil) (f3 5) (f4 nil) (f4 5)))\n");
    let s_h2a = concat("(module a.b (export Option None Some) (data (Option u) (None) (Some (val u))))\n", "(import a.b :as a)\n", "(def use-opt ((o (a/Option i64))) -> i64 (match o (a/None 0) ((a/Some v) v)))\n", "(def main () (list (use-opt (a/Some 7)) (use-opt (a/None))))\n");
    let s_h2b = "(module a.b (export f) (def f () 1))\n(import ext.pkg :as a)\n(def main () (+ (a.b/f) (a/g)))\n";
    let s_h2c = "(module m1 (import ext.foo :as s) (def f () (s/a)))\n(module m2 (import ext.bar :as s) (def g () (s/b)))\n";
    let s_h3 = concat("(data (GBox a) (GBox (v a)) (GEmpty))\n", "(data Box (Box (v i64)) (Empty))\n", "(def ug ((g (GBox i64))) -> i64 (match g ((GBox x) x) (GEmpty 0)))\n", "(def ub ((b Box)) -> i64 (match b ((Box x) x) (Empty 0)))\n", "(def main () (list (list (ug (GBox 9)) (ug (GEmpty))) (list (ub (Box 9)) (ub (Empty)))))\n");
    let long_s = xar_st_repeat_byte("a", 260, None);
    let s_h4 = concat("(struct Pair3 (a-1 i64) (a1 i64) (a_1 i64))\n", "(struct ", long_s, "rec (", long_s, "fld i64))\n", "(def main () (let ((v (make-pair3 1 2 3)) (w (make-", long_s, "rec 7)))", " (list (pair3-a-1 v) (pair3-a1 v) (pair3-a_1 v) (", long_s, "rec-", long_s, "fld w))))\n");
    let s_h5 = concat("(def main () '|", xar_st_repeat_byte(bytes_byte(255), 130, None), "|)\n");
    let s_h6 = "(def || (x) (+ x 4))\n(def main () (|| 0))\n";
    let ph1 = xar_parse_lisp(s_h1);
    let ph2a = xar_parse_lisp(s_h2a);
    let ph2b = xar_parse_lisp(s_h2b);
    let ph2c = xar_parse_lisp(s_h2c);
    let ph3 = xar_parse_lisp(s_h3);
    let ph4 = xar_parse_lisp(s_h4);
    let ph5 = xar_parse_lisp(s_h5);
    let ph6 = xar_parse_lisp(s_h6);
    if (head(ph1).is_none() ||
        head(ph2a).is_none() ||
        head(ph2b).is_none() ||
        head(ph2c).is_none() ||
        head(ph3).is_none() ||
        head(ph4).is_none() ||
        head(ph5).is_none() ||
        head(ph6).is_none()) {
        (None, "parse error in adv h1-h6")
    } else {
        xar_st_m_render(
            tail(ph1),
            h1_py("py")(h1_js("js"), h1_go("go"), h1_erl("erl")),
            {
                let h2a_ts = xar_st_m_rs(s_h2a, tail(ph2a), "ts", None);
                let h2b_ts = xar_st_m_rs(s_h2b, tail(ph2b), "ts", None);
                let h2c_ts = xar_st_m_rs(s_h2c, tail(ph2c), "ts", None);
                xar_st_m_render_src(
                    s_h3,
                    tail(ph3),
                    h3_py("py")(h3_go(_go)),
                    {
                        let h4_erl = xar_st_m_r(tail(ph4), "erl", None);
                        let h5_erl = xar_st_m_r(tail(ph5), "erl", None);
                        let h6_rs = xar_st_m_r(tail(ph6), "rust", None);
                        let f_h1j = xar_path_join(td, "h1.js");
                        let f_h2a = xar_path_join(td, "h2a.ts");
                        let f_h2b = xar_path_join(td, "h2b.ts");
                        let f_h2c = xar_path_join(td, "h2c.ts");
                        let f_h3g = xar_path_join(td, "h3.go");
                        write_file(f_h1j, h1_js);
                        write_file(f_h2a, h2a_ts);
                        write_file(f_h2b, h2b_ts);
                        write_file(f_h2c, h2c_ts);
                        write_file(f_h3g, h3_go);
                        let (ok1j, e1j) = xar_validate_js(f_h1j);
                        let (ok1e, e1e) = xar_st_check_erl_str(td, h1_erl);
                        let (ok2a, e2a) = xar_validate_ts(f_h2a);
                        let (ok2b, e2b) = xar_validate_ts(f_h2b);
                        let (ok2c, e2c) = xar_validate_ts(f_h2c);
                        let (ok3g, e3g) = xar_validate_go(f_h3g);
                        let (ok4e, e4e) = xar_st_check_erl_str(td, h4_erl);
                        let (ok5e, e5e) = xar_st_check_erl_str(td, h5_erl);
                        xar_safe_unlink(f_h1j);
                        xar_safe_unlink(f_h2a);
                        xar_safe_unlink(f_h2b);
                        xar_safe_unlink(f_h2c);
                        xar_safe_unlink(f_h3g);
                        let ok1p = xar_st_run_py(
                            td,
                            "h1 bound t py",
                            h1_py,
                            "print(main())",
                            "[2, 1, 1, [None, 99, True], [99, 0, None], [99, 5, None], None, 2, 0, 1]"
                        );
                        let ok3p = xar_st_run_py(td, "h3 multi-variant py", h3_py, "print(main())", "[[9, 0], [9, 0]]");
                        let txt_ok = if al_truthy(&(xar_has_all(h1_go, "alTruthy(t)", "alAnd(t,", "alOr(t,"))) {
                            if al_truthy(&(xar_has_all(h1_erl, "al_truthy(T)", "when ((T =/= nil) andalso (T =/= false))"))) {
                                if al_truthy(&(xar_st_m_chk(h2a_ts, _has("tag === \"None\"", "tag === \"Some\""), _no("tag === \"a.b.")))) {
                                    if al_truthy(&(xar_has_all(h2b_ts, "import * as a_2 from \"./ext/pkg\";", "a_2.g()"))) {
                                        if al_truthy(&(xar_has_all(
                                                h2c_ts,
                                                "import * as s from \"./ext/foo\";",
                                                "import * as s_2 from \"./ext/bar\";",
                                                "s_2.b()"
                                            ))) {
                                            if al_truthy(&(xar_has_all(
                                                    h3_go,
                                                    "type GBoxVariant[A any] struct",
                                                    "GBoxVariant[int64]{V: 9}",
                                                    "GEmpty[int64]{}",
                                                    "type BoxVariant struct",
                                                    "BoxVariant{V: 9}"
                                                ))) {
                                                if al_truthy(&(xar_has_all(h4_erl, "pair3_a_1(#pair3{a_1 = Val})", "pair3_a_1_2(#pair3{a_1_2 = Val})"))) {
                                                    xar_st_m_chk(h6_rs, _has("pub fn _wild(", "_wild(0)"), _no("pub fn _("))
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        let all_ok = if al_truthy(&(ok1j)) {
                            if al_truthy(&(ok1e)) {
                                if al_truthy(&(ok2a)) {
                                    if al_truthy(&(ok2b)) {
                                        if al_truthy(&(ok2c)) {
                                            if al_truthy(&(ok3g)) {
                                                if al_truthy(&(ok4e)) {
                                                    if al_truthy(&(ok5e)) {
                                                        (if al_truthy(&(ok1p)) { (if al_truthy(&(ok3p)) { txt_ok } else { None }) } else { None })
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        (all_ok, if al_truthy(&(all_ok)) {
                            ""
                        } else {
                            concat("h1-h6[1j=", xar_okstr(ok1j, e1j), " 1e=", xar_okstr(ok1e, e1e), " 2a=", xar_okstr(ok2a, e2a), " 2b=", xar_okstr(ok2b, e2b), " 2c=", xar_okstr(ok2c, e2c), " 3g=", xar_okstr(ok3g, e3g), " 4e=", xar_okstr(ok4e, e4e), " 5e=", xar_okstr(ok5e, e5e), xar_st_m_flags("1p"(ok1p), "3p"(ok3p), "txt"(txt_ok)), "]")
                        })
                    }
                )
            }
        )
    }
}

/// Verify adversarial review findings M1..M4 and L1..L2 (top/mod JS/TS let blocks, Python int f64/,
/// Go negative/63 shift helpers, Go typed guard IIFE, Go vec-sum, Python param-only annotations).
// !caps: (!io !fs !exec !try)
pub fn xar_st_neon_adv_m1_l2(td: Val) -> Val {
    let s_m1 = "(let ((a 1)) a)\n(let ((a 2)) a)\n(module foo (let ((a 1)) a) (let ((a 2)) a))\n(def main () 0)\n";
    let s_m2 = "(def main () (list (f64/ 7 2) (f64/ 1 0) (f64/ -1 0) (f64/ 0 0)))\n";
    let s_m3 = "(def main () (list (fxshl 1 -1) (fxshl 1 63) (fxshl 1 64) (fxshr -16 -62)))\n";
    let s_m4 = "(data Box (Va (v i64)) (Vb (v i64)))\n(def unwrap ((b Box)) -> i64 (match b ((or (Va x) (Vb x)) :when (> x 0) (+ x 1)) (_ 0)))\n";
    let s_l1 = "(def main () (list (f64-vec-sum (f64-vec-from-list (list 1.5 2.5))) (i64-vec-sum (i64-vec-from-list (list 3 4)))))\n";
    let s_l2 = "(def f ((x Foo)) x)\n(def main () (f 7))\n";
    let pm1 = xar_parse_lisp(s_m1);
    let pm2 = xar_parse_lisp(s_m2);
    let pm3 = xar_parse_lisp(s_m3);
    let pm4 = xar_parse_lisp(s_m4);
    let pl1 = xar_parse_lisp(s_l1);
    let pl2 = xar_parse_lisp(s_l2);
    if (head(pm1).is_none() ||
        head(pm2).is_none() ||
        head(pm3).is_none() ||
        head(pm4).is_none() ||
        head(pl1).is_none() ||
        head(pl2).is_none()) {
        (None, "parse error in adv m1-l2")
    } else {
        xar_st_m_render(
            tail(pm1),
            m1_js("js")(m1_ts("ts")),
            {
                let m2_py = xar_st_m_r(tail(pm2), "py", None);
                let m3_go = xar_st_m_r(tail(pm3), "go", None);
                let m4_go = xar_st_m_rgo(s_m4, tail(pm4), None);
                let l1_go = xar_st_m_r(tail(pl1), "go", None);
                let l2_py = xar_st_m_r(tail(pl2), "py", None);
                xar_st_m_with_val(
                    td,
                    (ok1j(e1j, "m1.js", m1_js, "js"))(
                        ok1t(e1t, "m1.ts", m1_ts, "ts"),
                        ok3g(e3g, "m3.go", m3_go, "go"),
                        ok4g(e4g, "m4.go", m4_go, "go"),
                        okl1(el1, "l1.go", l1_go, "go")
                    ),
                    {
                        let okm2 = xar_st_run_py(
                            td,
                            "m2 py int f64/",
                            m2_py,
                            "r = main(); print(r[0], r[1], r[2], r[3] != r[3])",
                            "3.5 inf -inf True"
                        );
                        let okl2 = xar_st_run_py(td, "l2 py param ann", l2_py, "print(main())", "7");
                        let txt_ok = if al_truthy(&(xar_has_all(m3_go, "alShl(1, -1)", "alShl(1, 63)", "alShr(-16, -62)"))) {
                            if al_truthy(&(xar_has_all(
                                    m4_go,
                                    "func() bool { x := __xar_m.(Va).V; _ = x; return (x > 0) }()",
                                    "func() bool { x := __xar_m.(Vb).V; _ = x; return (x > 0) }()"
                                ))) {
                                if al_truthy(&(xar_str_contains_p(l1_go, "alVecSum("))) {
                                    xar_str_contains_p(l2_py, "from __future__ import annotations")
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        let all_ok = if al_truthy(&(ok1j)) {
                            if al_truthy(&(ok1t)) {
                                if al_truthy(&(ok3g)) {
                                    if al_truthy(&(ok4g)) {
                                        if al_truthy(&(okl1)) {
                                            (if al_truthy(&(okm2)) { (if al_truthy(&(okl2)) { txt_ok } else { None }) } else { None })
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        };
                        (all_ok, if al_truthy(&(all_ok)) {
                            ""
                        } else {
                            concat("m1-l2[1j=", xar_okstr(ok1j, e1j), " 1t=", xar_okstr(ok1t, e1t), " 3g=", xar_okstr(ok3g, e3g), " 4g=", xar_okstr(ok4g, e4g), " l1=", xar_okstr(okl1, el1), xar_st_m_flags("m2"(okm2), "l2"(okl2), "txt"(txt_ok)), "]")
                        })
                    }
                )
            }
        )
    }
}

/// Verify extra review regressions: TS overlapping `:only` & inline-vs-external alias collision,
/// Go `ret-typed` 2-arg `if` + return-position generic ADT, and Python top-level annotated `let`.
// !caps: (!io !fs !exec !try)
pub fn xar_st_neon_adv_extra(td: Val) -> Val {
    let s_ts_only = concat("(module m1 (import path :only (join dir)) (def f () (join (dir \"a\") \"b\")))\n", "(module m2 (import path :only (join base)) (def g () (join (base \"a\") \"c\")))\n", "(import path :only (join))\n", "(def main () (join \"x\" \"y\"))\n");
    let s_ts_inex = concat("(module a.b (export f) (def f () 1))\n", "(import a.b :as s)\n", "(module m1 (import ext.foo :as s) (def g () (s/h)))\n", "(def main () (+ (s/f) (m1/g)))\n");
    let s_go_ret = concat("(data (GBox a) (GBox (v a)) (GEmpty))\n", "(def pos-only ((x i64)) -> i64 (if (> x 0) x))\n", "(def mk ((n i64)) -> (GBox i64) (if (> n 0) (GBox n) (GEmpty)))\n", "(def mk-bare ((n i64)) -> (GBox i64) (if (> n 0) (GBox n) GEmpty))\n");
    let s_py_let = "(let (((x Foo) 7)) x)\n";
    let pt1 = xar_parse_lisp(s_ts_only);
    let pt2 = xar_parse_lisp(s_ts_inex);
    let pg = xar_parse_lisp(s_go_ret);
    let pp = xar_parse_lisp(s_py_let);
    if (head(pt1).is_none() || head(pt2).is_none() || head(pg).is_none() || head(pp).is_none()) {
        (None, "parse error in adv extra")
    } else {
        let t1_ts = xar_st_m_rs(s_ts_only, tail(pt1), "ts", None);
        let t2_ts = xar_st_m_rs(s_ts_inex, tail(pt2), "ts", None);
        let g_go = xar_st_m_rs(s_go_ret, tail(pg), "go", None);
        let p_py = xar_st_m_rs(s_py_let, tail(pp), "py", None);
        let f_t1 = xar_path_join(td, "ex_t1.ts");
        let f_t2 = xar_path_join(td, "ex_t2.ts");
        let f_go = xar_path_join(td, "ex_go.go");
        write_file(f_t1, t1_ts);
        write_file(f_t2, t2_ts);
        write_file(f_go, g_go);
        let (okt1, et1) = xar_validate_ts(f_t1);
        let (okt2, et2) = xar_validate_ts(f_t2);
        let (okg, eg) = xar_validate_go(f_go);
        xar_safe_unlink(f_t1);
        xar_safe_unlink(f_t2);
        xar_safe_unlink(f_go);
        let okp = xar_st_run_py(td, "py top annotated let", p_py, "print(x)", "7");
        let txt_ok = if al_truthy(&(xar_st_m_chk(
                t1_ts,
                _has("import { join, dir } from \"./path\";", "import { base } from \"./path\";"),
                _no("import { join } from")
            ))) {
            if al_truthy(&(xar_has_all(t2_ts, "import s = a.b;", "import * as s_2 from \"./ext/foo\";", "s_2.h()", "s.f()"))) {
                if al_truthy(&(xar_st_m_chk(
                        g_go,
                        _has("panic(\"non-exhaustive\")", "return GBoxVariant[int64]{V: n}", "return GEmpty[int64]{}"),
                        _no("return nil")
                    ))) {
                    xar_str_contains_p(p_py, "from __future__ import annotations")
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let all_ok = if al_truthy(&(okt1)) {
            if al_truthy(&(okt2)) {
                (if al_truthy(&(okg)) { (if al_truthy(&(okp)) { txt_ok } else { None }) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        (all_ok, if al_truthy(&(all_ok)) {
            ""
        } else {
            concat("extra[t1=", xar_okstr(okt1, et1), " t2=", xar_okstr(okt2, et2), " go=", xar_okstr(okg, eg), xar_st_m_flags("py"(okp), "txt"(txt_ok)), "]")
        })
    }
}

/// Verify flat statement-level and expression-position rendering for `os-let`, `os-try`, `let-result`, and `let-some`.
// local
// !caps: (!io !fs !exec !try)
fn xar_st_monadic_macros(td: Val) -> Val {
    let s_motd = concat("(import os :as os)\n", "(import macros :as mac)\n", "(import result :as r)\n", "(def read-motd ((ctx os/AppCtx)) -> os/OsProg\n", "  (let ((root (os/os-bag-dir ctx \"root\"))\n", "        (con (os/os-bag-console ctx \"console\")))\n", "    (cond\n", "      ((null root) (os/os-exit 1 \"missing root DirCap\"))\n", "      ((null con) (os/os-exit 1 \"missing ConsoleCap\"))\n", "      (t (os/os-let ((ro (os/os-attenuate-ro root))\n", "                     (f (os/os-open-at ro \"etc/motd\" 1))\n", "                     (txt (os/os-read f))\n", "                     (_ (os/os-println con txt)))\n", "           (os/os-try (w (os/os-write f \"tamper\"))\n", "             (if (os/osres-ok w)\n", "               (os/os-exit 2 \"unexpected write on RO handle\")\n", "               (os/os-exit 0 (cat \"RO write denied: \" (os/osres-err w))))))))))\n", "(def monadic-more ((a any) (b any) (x i64))\n", "  (progn\n", "    (mac/let-result (r/Ok r/Err) ((u a) (v b)) (r/Ok (+ u v)))\n", "    (let-some ((u a) (_ b)) (r/Some (+ u 1)))\n", "    (let ((e (let-result ((z a)) (+ z 1))))\n", "      (list e (os/os-let x) (os/os-try x) (let-result x) (let-some x)))))\n");
    let pm = xar_parse_lisp(s_motd);
    if head(pm).is_none() {
        (None, "parse error in monadic macros fixture")
    } else {
        xar_st_m_render_src(
            s_motd,
            tail(pm),
            rs("rust")(py("py"), js("js"), ts("ts")),
            xar_with_py_js_check(
                td,
                "monadic",
                py,
                js,
                py_ok,
                py_err,
                js_ok,
                js_err,
                {
                    let f_ts = xar_path_join(td, "monadic.ts");
                    write_file(f_ts, ts);
                    let (ts_ok, ts_err) = xar_validate_ts(f_ts);
                    xar_safe_unlink(f_ts);
                    let rs_ok = xar_st_m_chk(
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
                            "vec![e, os::os_let(x), os::os_try(x), let_result(x), let_some(x)]"
                        ),
                        _no("os::os_let(ro(", "(|ro|")
                    );
                    let py_txt = xar_has_all(
                        py,
                        "# os-let: sequential kernel requests (exits 1 on capability denial)",
                        "ro = os.os_step(os.os_attenuate_ro(root))",
                        "w = os.os_try(os.os_write(f, \"tamper\"))",
                        "u = unwrap_ok(a)",
                        "_ = unwrap_some(b)"
                    );
                    let js_txt = xar_has_all(
                        js,
                        "const ro = os.osStep(os.osAttenuateRo(root));",
                        "const w = os.osTry(os.osWrite(f, \"tamper\"));",
                        "const u = unwrapOk(a);",
                        "const _ = unwrapSome(b);"
                    );
                    let all_ok = if al_truthy(&(py_ok)) {
                        if al_truthy(&(js_ok)) {
                            if al_truthy(&(ts_ok)) {
                                (if al_truthy(&(rs_ok)) { (if al_truthy(&(py_txt)) { js_txt } else { None }) } else { None })
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    (all_ok, if al_truthy(&(all_ok)) {
                        ""
                    } else {
                        concat("monadic[py=", xar_okstr(py_ok, py_err), " js=", xar_okstr(js_ok, js_err), " ts=", xar_okstr(ts_ok, ts_err), xar_st_m_flags("rs"(rs_ok), "pyt"(py_txt), "jst"(js_txt)), "]")
                    })
                }
            )
        )
    }
}

/// Regression suite covering all adversarial review findings (H1-H6, M1-M4, L1-L2, plus rebase/extra fixes).
// !caps: (!io !fs !exec !try)
pub fn xar_st_neon_adv_12(td: Val) -> Val {
    let (ok1, err1) = xar_st_neon_adv_h1_h6(td);
    let (ok2, err2) = xar_st_neon_adv_m1_l2(td);
    let (ok3, err3) = xar_st_neon_adv_extra(td);
    let (ok4, err4) = xar_st_monadic_macros(td);
    let ok = if al_truthy(&(ok1)) {
        (if al_truthy(&(ok2)) { (if al_truthy(&(ok3)) { ok4 } else { None }) } else { None })
    } else {
        None
    };
    xar_st_report(
        "neon-adv-12",
        ok,
        if al_truthy(&(ok)) {
            "H1-H6/M1-M4/L1-L2 + TS :only/inline-alias + Go ret-typed if/ADT + Py top-let + monadic macros ok"
        } else {
            concat(err1, " ", err2, " ", err3, " ", err4)
        }
    )
}

/// Render one self-test source across all seven targets, returning the views in
/// py/js/ts/rust/go/erl/compact order so one case can assert on every target at once.
pub fn xar_st_render_all7(src: Val, forms: Val) -> Val {
    xar_st_m_render_src(
        src,
        forms,
        py("py")(js("js"), ts("ts"), rs("rust"), go("go"), er("erl"), cp(_cmp_src, None)),
        vec![py, js, ts, rs, go, er, cp]
    )
}

/// Live-validate the rendered views of one self-test source with python3, node, Node TS stripping,
/// rustc, gofmt and erlc, skipping only the Rust check for sources using unmodelled Rust helpers.
// !caps: (!io !fs !exec !try)
pub fn xar_st_validate_all7(td: Val, tag: Val, rv: Val, rust_live: Val) -> Val {
    let f_py = xar_path_join(td, concat(tag, ".py"));
    let f_js = xar_path_join(td, concat(tag, ".js"));
    let f_ts = xar_path_join(td, concat(tag, ".ts"));
    let f_rs = xar_path_join(td, concat(tag, ".rs"));
    let f_go = xar_path_join(td, concat(tag, ".go"));
    write_file(f_py, al_at(rv, 0));
    write_file(f_js, al_at(rv, 1));
    write_file(f_ts, al_at(rv, 2));
    write_file(f_rs, al_at(rv, 3));
    write_file(f_go, al_at(rv, 4));
    let (okp, ep) = xar_validate_py(f_py);
    let (okj, ej) = xar_validate_js(f_js);
    let (okt, et) = xar_validate_ts(f_ts);
    let (okr, er) = (if al_truthy(&(rust_live)) { xar_validate_rust(f_rs, td) } else { (true, "SKIPPED-BY-CASE") });
    let (okg, eg) = xar_validate_go(f_go);
    let (oke, ee) = xar_st_check_erl_str(td, al_at(rv, 5));
    xar_safe_unlink(f_py);
    xar_safe_unlink(f_js);
    xar_safe_unlink(f_ts);
    xar_safe_unlink(f_rs);
    xar_safe_unlink(f_go);
    (if al_truthy(&(okp)) {
        if al_truthy(&(okj)) {
            if al_truthy(&(okt)) {
                (if al_truthy(&(okr)) { (if al_truthy(&(okg)) { oke } else { None }) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }, concat(tag, ": py=", xar_okstr(okp, ep), " js=", xar_okstr(okj, ej), " ts=", xar_okstr(okt, et), " rs=", xar_okstr(okr, er), " go=", xar_okstr(okg, eg), " erl=", xar_okstr(oke, ee)))
}

/// Assert that the rendered views of the bar-escaped slash struct/ADT reproducer name the right
/// struct record, enum and variants on every target (AdvRev-B R1 regression).
pub fn xar_st_w8_slash_adt_ok(rv: Val) -> Val {
    if al_truthy(&(xar_has_all(al_at(rv, 0), "class SDivA:", "class VDivA:", "class WDivA:", "DDivA = VDivA | WDivA"))) {
        if al_truthy(&(xar_has_all(al_at(rv, 1), "class SDivA", "tag: \"VDivA\"", "tag: \"WDivA\""))) {
            if al_truthy(&(xar_has_all(al_at(rv, 2), "export interface SDivA", "export type DDivA =", "tag: \"WDivA\""))) {
                if al_truthy(&(xar_has_all(
                        al_at(rv, 3),
                        "pub struct SDivA",
                        "pub enum DDivA",
                        "pub fn make_s_div_a",
                        "SDivA { x }",
                        "DDivA::VDivA(y)",
                        "DDivA::WDivA(z)"
                    ))) {
                    if (!(al_truthy(&(xar_str_contains_p(al_at(rv, 3), "VDivDDivA"))))) {
                        if (!(al_truthy(&(xar_str_contains_p(al_at(rv, 3), "SDivA(x)"))))) {
                            if al_truthy(&(xar_has_all(al_at(rv, 4), "type SDivA struct", "type VDivA struct", "type WDivA struct"))) {
                                if al_truthy(&(xar_has_all(
                                        al_at(rv, 5),
                                        "-record(s_div_a, {x})",
                                        "#s_div_a{x = X}",
                                        "{v_div_a, Y}",
                                        "{w_div_a, Z}",
                                        "make_s_div_a(10)"
                                    ))) {
                                    if (!(al_truthy(&(xar_str_contains_p(al_at(rv, 5), "#s__a{"))))) {
                                        if (!(al_truthy(&(xar_str_contains_p(al_at(rv, 5), "{a, Y}"))))) {
                                            xar_has_all(
                                                al_at(rv, 6),
                                                "(struct |S/a| (x i64))",
                                                "(data |D/a| (|V/a| (y i64)) (|W/a| (z i64)))",
                                                "(|make-S/a| 10)"
                                            )
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Assert that top-level slash names coexisting with a same-named `(module m ...)` resolve to the
/// top-level entity while genuine module members keep their module qualification (AdvRev-B R1b).
pub fn xar_st_w8_slash_mod_ok(rv: Val, rva: Val) -> Val {
    if al_truthy(&(xar_has_all(al_at(rv, 0), "class M__MyStruct:", "class MDivS:", "m__foo()"))) {
        if al_truthy(&(xar_has_all(al_at(rv, 3), "pub struct MDivS", "MDivD::MDivV", "m::foo()"))) {
            if (!(al_truthy(&(xar_str_contains_p(al_at(rv, 3), "MDivMDivD"))))) {
                if al_truthy(&(xar_has_all(al_at(rv, 5), "-record(m_div_s, {x})", "#m_div_s{x = X}", "{m_div_v, Y}", "m__foo()"))) {
                    if al_truthy(&(xar_has_all(al_at(rva, 0), "m_div_s_p(make_m_div_s(5))", "m_div_s_x(make_m_div_s(6))", "m__foo()"))) {
                        if (!(al_truthy(&(xar_str_contains_p(al_at(rva, 0), "m__s_x"))))) {
                            if al_truthy(&(xar_has_all(al_at(rva, 3), "m_div_s_x(make_m_div_s(6))", "m::foo()"))) {
                                if (!(al_truthy(&(xar_str_contains_p(al_at(rva, 3), "m::s_x"))))) {
                                    if al_truthy(&(xar_has_all(
                                            al_at(rva, 5),
                                            "m_div_s_x(#m_div_s{x = Val}) -> Val.",
                                            "m_div_s_x(make_m_div_s(6))",
                                            "m__foo()"
                                        ))) {
                                        (!(al_truthy(&(xar_str_contains_p(al_at(rva, 5), "m__s_x")))))
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Rust `make-<struct>` constructors are synthesized rather than declared, so they must pass through the same
/// injective mangling as source names: two structs differing only in `-` vs `_`, and a user `make_x` def beside
/// `(struct x ...)`, must render as distinct `pub fn`s that `rustc` accepts (W8-Rev-BugTools-Merge R3).
// !caps: (!io !fs !exec !try)
pub fn xar_st_w8_ctor_mangle(td: Val) -> Val {
    let s4 = concat("(struct a-b (x i64))\n", "(struct a_b (y i64))\n", "(def main () -> i64 42)\n");
    let s5 = concat("(struct point (x i64))\n", "(def make_point () -> i64 1)\n", "(def main () -> i64 (make_point))\n");
    let p4 = xar_parse_lisp(s4);
    let p5 = xar_parse_lisp(s5);
    if (head(p4).is_none() || head(p5).is_none()) {
        vec![None, "parse error in w8 ctor-mangle case"]
    } else {
        let r4 = xar_st_m_rs(s4, tail(p4), "rust", None);
        let r5 = xar_st_m_rs(s5, tail(p5), "rust", None);
        let f4 = xar_path_join(td, "w8_ctor4.rs");
        let f5 = xar_path_join(td, "w8_ctor5.rs");
        write_file(f4, r4);
        write_file(f5, r5);
        let (ok4, e4) = xar_validate_rust(f4, td);
        let (ok5, e5) = xar_validate_rust(f5, td);
        xar_safe_unlink(f4);
        xar_safe_unlink(f5);
        let names_ok = if al_truthy(&(xar_has_all(r4, "pub fn make_a_b(x: i64) -> AB", "pub fn make_a_b_2(y: i64) -> AB2"))) {
            xar_has_all(r5, "pub fn make_point_2(x: i64) -> Point", "pub fn make_point() -> i64")
        } else {
            None
        };
        let ok = (if al_truthy(&(ok4)) { (if al_truthy(&(ok5)) { names_ok } else { None }) } else { None });
        vec![
            ok,
            concat(xar_st_m_okstrs("ctor-dash-underscore"(ok4, e4), "ctor-vs-userdef"(ok5, e5)), " distinct_names=", xar_st_m_tf(names_ok))
        ]
    }
}

/// Verify bar-escaped slash type/struct names across all 7 targets plus module-qualified types and compact `|->|` return types.
// !caps: (!io !fs !exec !try)
pub fn xar_st_w8_bug_render(td: Val) -> Val {
    let s1 = "(type |T/a| (? i64))\n(struct |S/a| (x i64))\n(def main () -> i64 42)\n";
    let s1m = concat("(module m\n", "  (export MyStruct)\n", "  (struct MyStruct (v i64)))\n", "(import m)\n", "(type |m/a| (? i64))\n", "(def take-s ((s m/MyStruct)) -> i64 1)\n", "(def main () -> i64 42)\n");
    let s2 = concat("(type (map-get a) (list a))\n", "(def f ((x (map-get i64))) |->| (map-get i64) x)\n", "(def g () -> (fn ((map-get i64)) (map-get i64))\n", "  (lambda ((x (map-get i64))) |->| (map-get i64) x))\n", "(def main () -> i64 (car (f (list 42))))\n");
    let s3 = concat("(struct |S/a| (x i64))\n", "(data |D/a| (|V/a| (y i64)) (|W/a| (z i64)))\n", "(def f ((s |S/a|) (d |D/a|)) -> i64\n", "  (+ (match s ((|S/a| x) x))\n", "     (match d ((|V/a| y) y) ((|W/a| z) z))))\n", "(def main () -> i64 (f (|make-S/a| 10) (|W/a| 20)))\n");
    let s3m = concat("(module m\n", "  (export MyStruct foo)\n", "  (struct MyStruct (v i64))\n", "  (def foo () -> i64 7))\n", "(import m)\n", "(struct |m/s| (x i64))\n", "(data |m/D| (|m/V| (y i64)))\n", "(def use-m ((s |m/s|) (d |m/D|)) -> i64\n", "  (+ (match s ((|m/s| x) x)) (match d ((|m/V| y) y)) (m/foo)))\n", "(def main () -> i64 (use-m (|make-m/s| 1) (|m/V| 3)))\n");
    let s3a = concat("(struct |m/s| (x i64))\n", "(module m\n", "  (export foo)\n", "  (def foo () -> i64 7))\n", "(import m)\n", "(def g () -> i64 (if (|m/s-p| (|make-m/s| 5)) (|m/s-x| (|make-m/s| 6)) (m/foo)))\n", "(def main () -> i64 (g))\n");
    let p1 = xar_parse_lisp(s1);
    let p1m = xar_parse_lisp(s1m);
    let p2 = xar_parse_lisp(s2);
    let p3 = xar_parse_lisp(s3);
    let p3m = xar_parse_lisp(s3m);
    let p3a = xar_parse_lisp(s3a);
    if (head(p1).is_none() ||
        head(p1m).is_none() ||
        head(p2).is_none() ||
        head(p3).is_none() ||
        head(p3m).is_none() ||
        head(p3a).is_none()) {
        xar_st_report("w8-bug-render", None, "parse error in w8-bug-render self-test")
    } else {
        xar_st_m_render_src(
            s1,
            tail(p1),
            r1_py("py")(r1_js("js"), r1_ts("ts"), r1_rs("rust"), r1_go("go"), r1_er("erl")),
            xar_st_m_render_src(
                s1m,
                tail(p1m),
                r1m_py("py")(r1m_ts("ts"), r1m_rs("rust"), r1m_go("go")),
                {
                    let r2_cmp = xar_st_m_rcmp_src(s2, tail(p2), None);
                    let f_py = xar_path_join(td, "w8_r1.py");
                    let f_js = xar_path_join(td, "w8_r1.js");
                    let f_ts = xar_path_join(td, "w8_r1.ts");
                    let f_rs = xar_path_join(td, "w8_r1.rs");
                    let f_go = xar_path_join(td, "w8_r1.go");
                    let fm_ts = xar_path_join(td, "w8_r1m.ts");
                    let fm_rs = xar_path_join(td, "w8_r1m.rs");
                    let fm_go = xar_path_join(td, "w8_r1m.go");
                    write_file(f_py, r1_py);
                    write_file(f_js, r1_js);
                    write_file(f_ts, r1_ts);
                    write_file(f_rs, r1_rs);
                    write_file(f_go, r1_go);
                    write_file(fm_ts, r1m_ts);
                    write_file(fm_rs, r1m_rs);
                    write_file(fm_go, r1m_go);
                    let (okp, ep) = xar_validate_py(f_py);
                    let (okj, ej) = xar_validate_js(f_js);
                    let (okt, et) = xar_validate_ts(f_ts);
                    let (okr, er) = xar_validate_rust(f_rs, td);
                    let (okg, eg) = xar_validate_go(f_go);
                    let (oke, ee) = xar_st_check_erl_str(td, r1_er);
                    let (okmt, emt) = xar_validate_ts(fm_ts);
                    let (okmr, emr) = xar_validate_rust(fm_rs, td);
                    let (okmg, emg) = xar_validate_go(fm_go);
                    xar_safe_unlink(f_py);
                    xar_safe_unlink(f_js);
                    xar_safe_unlink(f_ts);
                    xar_safe_unlink(f_rs);
                    xar_safe_unlink(f_go);
                    xar_safe_unlink(fm_ts);
                    xar_safe_unlink(fm_rs);
                    xar_safe_unlink(fm_go);
                    let rv3 = xar_st_render_all7(s3, tail(p3));
                    let rv3m = xar_st_render_all7(s3m, tail(p3m));
                    let rv3a = xar_st_render_all7(s3a, tail(p3a));
                    let (ok3, e3) = xar_st_validate_all7(td, "w8_s3", rv3, true);
                    let (ok3m, e3m) = xar_st_validate_all7(td, "w8_s3m", rv3m, true);
                    let (ok3a, e3a) = xar_st_validate_all7(td, "w8_s3a", rv3a, None);
                    let t1_ok = if al_truthy(&(xar_has_all(r1_py, "type TDivA =", "class SDivA:"))) {
                        if al_truthy(&(xar_has_all(r1_js, "TDivA", "class SDivA"))) {
                            if al_truthy(&(xar_has_all(r1_ts, "export type TDivA =", "export interface SDivA"))) {
                                if al_truthy(&(xar_has_all(r1_rs, "pub type TDivA =", "pub struct SDivA"))) {
                                    if al_truthy(&(xar_has_all(r1_go, "type TDivA =", "type SDivA struct"))) {
                                        (
                                            (!(al_truthy(&(xar_str_contains_p(r1_py, "t.TDivA"))))) &&
                                            (
                                                (!(al_truthy(&(xar_str_contains_p(r1_rs, "t::TDivA"))))) &&
                                                (!(al_truthy(&(xar_str_contains_p(r1_go, "t.TDivA")))))
                                            )
                                        )
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let tm_ok = if al_truthy(&(xar_has_all(r1m_py, "type MDivA =", "M__MyStruct"))) {
                        if al_truthy(&(xar_has_all(r1m_ts, "export type MDivA =", "m.MyStruct"))) {
                            if al_truthy(&(xar_has_all(r1m_rs, "pub type MDivA =", "m::MyStruct"))) {
                                xar_has_all(r1m_go, "type MDivA =", "M__MyStruct")
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    let c2_ok = xar_st_m_chk(
                        r2_cmp,
                        _has(
                            "(def f ((x (map-get i64))) |->| (map-get i64) x)",
                            "(lambda ((x (map-get i64))) |->| (map-get i64) x)"
                        ),
                        _no("(get i64)")
                    );
                    let sa_ok = xar_st_w8_slash_adt_ok(rv3);
                    let sm_ok = xar_st_w8_slash_mod_ok(rv3m, rv3a);
                    let cm = xar_st_w8_ctor_mangle(td);
                    let cm_ok = al_at(cm, 0);
                    let all_ok = if al_truthy(&(okp)) {
                        if al_truthy(&(okj)) {
                            if al_truthy(&(okt)) {
                                if al_truthy(&(okr)) {
                                    if al_truthy(&(okg)) {
                                        if al_truthy(&(oke)) {
                                            if al_truthy(&(okmt)) {
                                                if al_truthy(&(okmr)) {
                                                    if al_truthy(&(okmg)) {
                                                        if al_truthy(&(t1_ok)) {
                                                            if al_truthy(&(tm_ok)) {
                                                                if al_truthy(&(c2_ok)) {
                                                                    if al_truthy(&(ok3)) {
                                                                        if al_truthy(&(ok3m)) {
                                                                            if al_truthy(&(ok3a)) {
                                                                                (if al_truthy(&(sa_ok)) { (if al_truthy(&(sm_ok)) { cm_ok } else { None }) } else { None })
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    };
                    xar_st_report(
                        "w8-bug-render",
                        all_ok,
                        if al_truthy(&(all_ok)) {
                            "bar-escaped slash types, slash struct/ADT match patterns, slash-vs-module names across all 7 targets, compact |->| def/lambda and injectively mangled synthesized Rust make-* constructors ok"
                        } else {
                            concat(xar_st_m_okstrs(
                                "py"(okp, ep),
                                "js"(okj, ej),
                                "ts"(okt, et),
                                "rs"(okr, er),
                                "go"(okg, eg),
                                "erl"(oke, ee),
                                "mts"(okmt, emt),
                                "mrs"(okmr, emr),
                                "mgo"(okmg, emg)
                            ), xar_st_m_flags("t1"(t1_ok), "tm"(tm_ok), "c2"(c2_ok)), " [", e3, "] [", e3m, "] [", e3a, "]", xar_st_m_flags("sa"(sa_ok), "sm"(sm_ok)), " [", al_at(cm, 1), "]")
                        }
                    )
                }
            )
        )
    }
}

/// Alien source exercising every Wave-T9A typing form: closed unions `(or T1 T2 ...)` (bare, nested,
/// generic, and inside `list`/`fn`/`pid`), typed actor handles `(pid M)`, and typed plus untyped
/// `&rest` variadics.
pub fn xar_st_t9a_src() -> Val {
    concat("(type IntOrStr (or i64 str))\n", "(type IntWorker (pid i64))\n", "(type (OrFirst a) (or a i64))\n", "(type (PidOf a) (pid a))\n", "(type UnionList (list (or i64 str)))\n", "(type UnionFn (fn ((or i64 str)) (or i64 str)))\n", "(type SymOrStr (or sym str))\n", "(def t9a-tag ((x (or i64 str))) -> str\n", "  (if (stringp x) \"str\" \"int\"))\n", "(def t9a-echo-pid ((p (pid i64))) -> (pid i64) p)\n", "(def t9a-pid-ok ((p (pid (or i64 str)))) -> bool\n", "  (pidp p))\n", "(def t9a-union-len ((xs (list (or i64 str)))) -> i64\n", "  (len xs))\n", "(def t9a-count-rest ((a i64) &rest (xs (list i64))) -> i64\n", "  (+ a (len xs)))\n", "(def t9a-str-rest (&rest (ss (list str))) -> i64\n", "  (len ss))\n", "(def t9a-plain-rest ((a i64) &rest xs) -> i64\n", "  (+ a (len xs)))\n", "(def (t9a-first-or a) ((x (or a i64))) -> (or a i64) x)\n", "(def t9a-demo () -> i64\n", "  (+ (+ (t9a-count-rest 1 2 3 4) (t9a-str-rest \"a\" \"b\"))\n", "     (+ (+ (t9a-union-len (list 1 \"x\" 2)) (len (t9a-tag 7)))\n", "        (t9a-plain-rest 5 7 8))))\n")
}

/// Fully typed Wave-T9A source whose Rust view is self-contained, so `rustc` can type-check the
/// rendered `AlienVal` union, `Pid<M>` handle, and `Vec<T>` variadic signatures for real.
pub fn xar_st_t9a_rs_src() -> Val {
    concat("(type IntOrStr (or i64 str))\n", "(type IntWorker (pid i64))\n", "(type (PidOf a) (pid a))\n", "(type (OrFirst a) (or a i64))\n", "(type Nested (or i64 (or str bool)))\n", "(def t9a-rs-pid ((p (pid i64))) -> (pid i64) p)\n", "(def t9a-rs-union ((x (or i64 str))) -> (or i64 str) x)\n", "(def t9a-rs-rest ((a i64) &rest (xs (list i64))) -> i64 a)\n", "(def t9a-rs-call () -> i64 (+ (t9a-rs-rest 1 2 3 4) (t9a-rs-rest 5)))\n")
}

/// Host-view shim supplying the ambient `Pid<M>` handle and `AlienVal` closed-union value the Rust
/// view is written against (the Rust target is a view over the host's value type, as `Val` already is).
pub fn xar_st_t9a_rs_shim() -> Val {
    concat("use core::marker::PhantomData;\n", "#[derive(Debug, Clone, Copy, PartialEq, Eq)]\n", "pub struct Pid<M>(pub i64, pub PhantomData<M>);\n", "#[derive(Debug, Clone, PartialEq)]\n", "pub struct AlienVal<T>(pub i64, pub PhantomData<T>);\n")
}

/// Python/JavaScript definitions for the Alien predicates the Wave-T9A source narrows unions with, so
/// the rendered views run end to end under python3 and node.
pub fn xar_st_t9a_py_tail() -> Val {
    concat("def stringp(x): return isinstance(x, str)\n", "def pidp(x): return isinstance(x, int)\n", "print(t9a_demo())\n")
}

/// Node tail defining the same narrowing predicates before invoking the rendered demo.
pub fn xar_st_t9a_js_tail() -> Val {
    concat("const stringp = (x) => typeof x === \"string\";\n", "const pidp = (x) => typeof x === \"bigint\";\n", "console.log(String(t9aDemo()));\n")
}

/// Assert the Python view renders unions as PEP 604 alternatives, typed actors as `Pid[M]`, and typed
/// `&rest` as a per-element `*xs: T` variadic (never the old `_rest` placeholder parameter).
pub fn xar_st_t9a_py_ok(py: Val) -> Val {
    xar_st_m_chk(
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
            "def t9a_first_or[A](x: A | int) -> A | int:"
        ),
        _no(", _rest", "Or[")
    )
}

/// Assert the JSDoc view spells unions as parenthesized alternatives, typed actors as `Pid<M>`, and
/// variadics with the native `...xs` rest form.
pub fn xar_st_t9a_js_ok(js: Val) -> Val {
    xar_st_m_chk(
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
            "function t9aPlainRest(a, ...xs)"
        ),
        _no(", _rest")
    )
}

/// Assert the TypeScript view renders unions as `T1 | T2` (parenthesized inside array element
/// position), typed actors as `Pid<M>`, and typed `&rest` as `...xs: readonly T[]`.
pub fn xar_st_t9a_ts_ok(ts: Val) -> Val {
    xar_st_m_chk(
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
            "export function t9aPlainRest(a: bigint, ...xs: readonly unknown[]): bigint {"
        ),
        _no(", _rest")
    )
}

/// Assert the Rust view renders unions as a commented `AlienVal`, typed actors as `Pid<M>`, and typed
/// `&rest` as an owned `Vec<T>` tail.
pub fn xar_st_t9a_rs_ok(rs: Val) -> Val {
    xar_has_all(
        rs,
        "pub type IntOrStr = AlienVal<(i64, String)>;",
        "pub type IntWorker = Pid<i64>;",
        "pub type OrFirst<A> = AlienVal<(A, i64)>;",
        "pub type PidOf<A> = Pid<A>;",
        "pub type UnionList = Vec<AlienVal<(i64, String)>>;",
        "pub type SymOrStr = AlienVal<(Symbol, String)>;",
        "pub fn t9a_pid_ok(p: Pid<AlienVal<(i64, String)>>) -> bool {",
        "pub fn t9a_count_rest(a: i64, xs: Vec<i64>) -> i64 {",
        "pub fn t9a_str_rest(ss: Vec<String>) -> i64 {"
    )
}

/// Assert the Go view documents unions in an `any` comment, instantiates the generic `AlPid[M]`
/// handle, and emits native `xs ...T` variadics.
pub fn xar_st_t9a_go_ok(go_out: Val) -> Val {
    xar_st_m_chk(
        go_out,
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
            "func t9aPlainRest(a int64, xs ...any) int64 {"
        ),
        _no("type AlPid any")
    )
}

/// Assert the Erlang view emits real `-type` attributes for unions, erases the message type of
/// `(pid M)` to `pid()`, and packs a variadic tail into the single list argument its arity declares.
pub fn xar_st_t9a_erl_ok(erl_out: Val) -> Val {
    xar_st_m_chk(
        erl_out,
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
            "t9a_plain_rest(5, [7, 8])"
        ),
        _no("pid(integer())", "%% -type intorstr")
    )
}

/// Extra Alien source pinning the two Wave-T9A spellings the shared fixture never reaches in the
/// C++20 view: the untyped `pid` handle (`AlPid<>`) and a nested union, which flattens into one
/// comment because C++ block comments do not nest.
pub fn xar_st_t9a_cpp_extra_src() -> Val {
    concat("(type AnyWorker pid)\n", "(type Nested (or i64 (or str bool)))\n", "(def t9a-cpp-any-pid ((p pid)) -> pid p)\n", "(def t9a-cpp-nested ((x (or i64 (or str bool)))) -> (or i64 (or str bool)) x)\n")
}

/// Assert the C++20 view spells closed unions as an `AlVal` value plus an alternatives comment,
/// typed actors as the generic `AlPid<M>` handle, and a typed `&rest` tail as one
/// `const std::vector<T>&` parameter the call site fills with a braced list.
pub fn xar_st_t9a_cpp_ok(cpp_out: Val, cpp_x: Val) -> Val {
    if al_truthy(&(xar_st_m_chk(
            cpp_out,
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
                "t9a_plain_rest(int64_t{5}, {int64_t{7}, int64_t{8}})"
            ),
            _no("Or<", ", _rest", "using AlPid = int64_t;")
        ))) {
        xar_has_all(
            cpp_x,
            "using AnyWorker = AlPid<>;",
            "using Nested = AlVal /* int64_t | std::string | bool */;",
            "[[nodiscard]] AlPid<> t9a_cpp_any_pid(AlPid<> p) {"
        )
    } else {
        None
    }
}

/// Assert both compact rewriters round-trip every Wave-T9A form verbatim and still re-read as Alien.
pub fn xar_st_t9a_cmp_ok(cmp_src: Val, cmp_ast: Val) -> Val {
    if (!head(xar_parse_lisp(cmp_src)).is_none()) {
        if (!head(xar_parse_lisp(cmp_ast)).is_none()) {
            if al_truthy(&(xar_has_all(
                    cmp_src,
                    "(type IntOrStr (or i64 str))",
                    "(type IntWorker (pid i64))",
                    "(type (OrFirst a) (or a i64))",
                    "(def t9a-pid-ok ((p (pid (or i64 str)))) -> bool",
                    "&rest (xs (list i64))",
                    "(def t9a-str-rest (&rest (ss (list str))) -> i64",
                    "(def t9a-plain-rest ((a i64) &rest xs) -> i64"
                ))) {
                xar_has_all(
                    cmp_ast,
                    "(type intorstr (or i64 str))",
                    "(type intworker (pid i64))",
                    "(type (orfirst a) (or a i64))",
                    "&rest (xs (list i64))",
                    "(def t9a-str-rest (&rest (ss (list str))) -> i64",
                    "(def t9a-plain-rest ((a i64) &rest xs) -> i64"
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Check Wave-T9A closed unions, typed actor handles and variadics across the render targets.
/// Validate with host tools and confirm compact round-trip and Python/JS results.
// !caps: (!io !fs !exec)
pub fn xar_st_t9a_types_all_langs(td: Val) -> Val {
    let src = xar_st_t9a_src();
    let rs_src = xar_st_t9a_rs_src();
    let cx_src = xar_st_t9a_cpp_extra_src();
    let pres = xar_parse_lisp(src);
    let rs_pres = xar_parse_lisp(rs_src);
    let cx_pres = xar_parse_lisp(cx_src);
    if (head(pres).is_none() || head(rs_pres).is_none() || head(cx_pres).is_none()) {
        xar_st_report("t9a-types-all-langs", None, "parse error in t9a-types-all-langs fixtures")
    } else {
        let forms = tail(pres);
        let rs_forms = tail(rs_pres);
        let cx_forms = tail(cx_pres);
        xar_st_m_render_src(
            src,
            forms,
            py("py")(
                js("js"),
                ts("ts"),
                rs("rust"),
                go_out(_go),
                erl_out("erl"),
                cmp_src(_cmp_src),
                cmp_ast(_cmp)
            ),
            {
                let rs_live = xar_st_m_rs(rs_src, rs_forms, "rust", None);
                let cpp_out = xar_st_m_rs(src, forms, "cpp", None);
                let cpp_x = xar_st_m_rs(cx_src, cx_forms, "cpp", None);
                xar_with_py_js_check(
                    td,
                    "t9aty",
                    py,
                    js,
                    py_syn_ok,
                    py_syn_err,
                    js_syn_ok,
                    js_syn_err,
                    xar_st_m_with_val(
                        td,
                        (ts_ok(ts_err, "t9a_typing.ts", ts, "ts"))(
                            go_ok(go_err, "t9a_typing.go", go_out, "go"),
                            rs_ok(rs_err, "t9a_typing.rs", concat(xar_st_t9a_rs_shim(), rs_live), "rust"),
                            erl_ok(erl_err, "alien_mod.erl", erl_out, "erl"),
                            cpp_ok(cpp_err, "t9a_cpp.cpp", cpp_out, "cpp"),
                            cppx_ok(cppx_err, "t9a_cpp_x.cpp", cpp_x, "cpp")
                        ),
                        {
                            let nodeb = xar_which_cached("node", td);
                            let (js_run, js_det) = xar_exec_expect(
                            "node",
                            nodeb,
                            vec![nodeb, "-"],
                            concat(js, "\n", xar_st_t9a_js_tail()),
                            "19",
                            "t9a-types node",
                            concat(td, "/x")
                        );
                            let py_run = xar_st_run_py(td, "t9a-types python", py, xar_st_t9a_py_tail(), "19");
                            let py_chk = xar_st_t9a_py_ok(py);
                            let js_chk = xar_st_t9a_js_ok(js);
                            let ts_chk = xar_st_t9a_ts_ok(ts);
                            let rs_chk = if al_truthy(&(xar_st_t9a_rs_ok(rs))) {
                                xar_has_all(
                                    rs_live,
                                    "pub type Nested = AlienVal<(i64, String, bool)>;",
                                    "pub fn t9a_rs_union(x: AlienVal<(i64, String)>) -> AlienVal<(i64, String)> {",
                                    "pub fn t9a_rs_pid(p: Pid<i64>) -> Pid<i64> {",
                                    "pub fn t9a_rs_rest(a: i64, xs: Vec<i64>) -> i64 {",
                                    "(t9a_rs_rest(1, vec![2, 3, 4]) + t9a_rs_rest(5, vec![]))"
                                )
                            } else {
                                None
                            };
                            let go_chk = xar_st_t9a_go_ok(go_out);
                            let erl_chk = xar_st_t9a_erl_ok(erl_out);
                            let cmp_ok = xar_st_t9a_cmp_ok(cmp_src, cmp_ast);
                            let cpp_chk = xar_st_t9a_cpp_ok(cpp_out, cpp_x);
                            let ok = if al_truthy(&(py_syn_ok)) {
                                if al_truthy(&(js_syn_ok)) {
                                    if al_truthy(&(ts_ok)) {
                                        if al_truthy(&(go_ok)) {
                                            if al_truthy(&(rs_ok)) {
                                                if al_truthy(&(erl_ok)) {
                                                    if al_truthy(&(cpp_ok)) {
                                                        if al_truthy(&(cppx_ok)) {
                                                            if al_truthy(&(py_run)) {
                                                                if al_truthy(&(js_run)) {
                                                                    if al_truthy(&(py_chk)) {
                                                                        if al_truthy(&(js_chk)) {
                                                                            if al_truthy(&(ts_chk)) {
                                                                                if al_truthy(&(rs_chk)) {
                                                                                    if al_truthy(&(go_chk)) {
                                                                                        (if al_truthy(&(erl_chk)) { (if al_truthy(&(cpp_chk)) { cmp_ok } else { None }) } else { None })
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            xar_st_report(
                                "t9a-types-all-langs",
                                ok,
                                if al_truthy(&(ok)) {
                                    concat("closed unions, typed (pid M) actors and typed &rest across all 8 targets + py/js run=19 + TS/rustc/gofmt/erlc/g++ -std=c++20 + compact ok", xar_live_skip_note(js_det, ""))
                                } else {
                                    concat(xar_st_m_okstrs(
                                        "py-syn"(py_syn_ok, py_syn_err),
                                        "js-syn"(js_syn_ok, js_syn_err),
                                        "ts"(ts_ok, ts_err),
                                        "go"(go_ok, go_err),
                                        "rs"(rs_ok, rs_err),
                                        "erl"(erl_ok, erl_err),
                                        "cpp"(cpp_ok, cpp_err),
                                        "cppx"(cppx_ok, cppx_err)
                                    ), " py-run=", xar_st_m_tf(py_run), " js-run=", (if al_truthy(&(js_run)) { "t" } else { concat("nil(", js_det, ")") }), xar_st_m_flags(
                                        "py"(py_chk),
                                        "js"(js_chk),
                                        "ts-c"(ts_chk),
                                        "rs-c"(rs_chk),
                                        "go-c"(go_chk),
                                        "erl-c"(erl_chk),
                                        "cpp-c"(cpp_chk),
                                        "cmp"(cmp_ok)
                                    ))
                                }
                            )
                        }
                    )
                )
            }
        )
    }
}

/// Write one rendered C++20 test program to a temporary `.cpp` file, syntax-check via `g++ -std=c++20 -fsyntax-only`, and unlink it.
// !caps: (!io !fs !exec)
pub fn xar_st_cpp_check_one(td: Val, stem: Val, src_cpp: Val) -> Val {
    xar_st_m_with_val(td, (ok(err, concat(stem, ".cpp"), src_cpp, "cpp"))(), (ok, err))
}

/// Self-test verifying the C++20 renderer across `cpp`/`c++`/`cxx` aliases, namespaces, structs, `std::variant` ADTs,
/// `std::optional`, `std::get_if` matching, infix/bitwise ops, `sexp(...)` GPU AST literals, docblocks, and `g++ -std=c++20`.
// !caps: (!io !fs !exec)
pub fn xar_st_cpp(td: Val) -> Val {
    let norm_ok = (
        (xar_norm_lang("cpp") == "cpp") &&
        (
            (xar_norm_lang("c++") == "cpp") &&
            ((xar_norm_lang("cxx") == "cpp") && (xar_norm_lang("C++") == "cpp"))
        )
    );
    let rich_src = concat(";;; ============================================================================\n", ";;; Section 1: Banner comment should NOT attach as docblock\n", ";;; ============================================================================\n", "(def no-banner-doc ((x i64)) -> i64 x)\n\n", ";; Detached comment before blank line.\n\n", "(def detached-doc ((x i64)) -> i64 x)\n\n", ";; Core GPU and ADT module.\n", "(module adt.core\n", "  ;; Generic option sum type.\n", "  (data (Option a) (None) (Some (val a)))\n", "  ;; Recursive integer list.\n", "  (data IntList (Nil) (Cons (head i64) (tail IntList)))\n", "  ;; Shape ADT via deftype.\n", "  (deftype Shape (Circle (r f64)) (Rect (w f64) (h f64)))\n", "  ;; Boxed value struct.\n", "  (struct (Box a) (val a))\n", "  ;; Self-recursive node struct.\n", "  (defstruct Node (id i64) (next Node))\n", "  ;; Unwraps positive option values.\n", "  ;; Falls back when None or non-positive.\n", "  (def unwrap-pos ((opt (Option i64)) (fb i64 (>= fb 0))) -> (i64 (>= result 0))\n", "    (decreases fb)\n", "    (match opt\n", "      (None fb)\n", "      ((Some v) :when (> v 0) v)\n", "      ((Some _) fb)))\n", "  ;; Optional lookup returning (? i64).\n", "  (def safe-div ((a i64) (b i64)) -> (? i64)\n", "    (if (= b 0) nil (/ a b)))\n", "  ;; Bitwise and arithmetic helper.\n", "  (def bit-mix ((a i64) (b i64)) -> i64\n", "    (let* ((lo (fxand a 255))\n", "           (hi (fxshl (fxor b 1) 4))\n", "           (sh (fxshr hi 2))\n", "           (xr (fxxor lo sh)))\n", "      (+ (mod xr 97) (- a b))))\n", "  ;; Computes grid dimensions as typed vector.\n", "  (def launch-grid ((n i64) (bs i64)) -> (list i64)\n", "    (list (/ (+ n (- bs 1)) bs) 1 1))\n", "  ;; Pure macro inside module.\n", "  (defmacro when-ok (c &rest body)\n", "    `(if ,c (progn ,@body) nil)))\n\n", "(import adt.core :as adt)\n\n", ";; Mutual recursion forward-declaration test.\n", "(def is-even ((n i64)) -> bool (if (= n 0) t (is-odd (- n 1))))\n", "(def is-odd ((n i64)) -> bool (if (= n 0) nil (is-even (- n 1))))\n\n", ";; Keyword mangling + effects + lambda + quoted GPU kernel AST.\n", "(def foo-bar ((class i64) (template i64) (operator i64) (and i64)) -> i64 !io\n", "  (let ((f (lambda (x) (+ x 1))))\n", "    (progn\n", "      (print (str (funcall f class)))\n", "      (+ class template operator and))))\n", "(def foo_bar (x) x)\n", "(def gpu-kernel-ast () -> any\n", "  '(def-kernel axpy\n", "     ((alpha f32) (x (slice f32 global)) (out (slice f32 global mut)) (n i32))\n", "     (:block (32 1 1))\n", "     (let ((idx i64 (tid-x)))\n", "       (if (< idx (cast i64 n))\n", "         (put! out idx (* alpha (at x idx)))))))\n", ";; Global entrypoint renamed safely away from C++ int ::main.\n", "(def main () -> i64\n", "  (let* (((opt (adt/Option i64)) (adt/Some (adt/box-val (adt/make-box 42))))\n", "         ((v i64) (adt/unwrap-pos opt 0))\n", "         (d (adt/safe-div v 2))\n", "         (raw \"a\\nb\\t\\\"", bytes_byte(255), bytes_byte(128), "ok\")\n", "         (ast (gpu-kernel-ast)))\n", "    (if (and (is-even 4) (!= v 0) (not (null d)) (not (null raw)) (not (null ast)))\n", "      (+ v (adt/bit-mix 10 3))\n", "      0)))\n");
    let pres1 = xar_parse_lisp(xar_st_synthetic_src());
    let pres2 = xar_parse_lisp(rich_src);
    if (head(pres1).is_none() || head(pres2).is_none()) {
        xar_st_report("cpp-renderer", None, "failed to parse cpp self-test sources")
    } else {
        let cpp_syn = xar_st_m_r(tail(pres1), "cpp", true);
        xar_st_m_render_src(
            rich_src,
            tail(pres2),
            cpp_rich("cpp")(cpp_rich_ann("cpp", true)),
            {
                let (ok1, err1) = xar_st_cpp_check_one(td, "cpp_syn", cpp_syn);
                let (ok2, err2) = xar_st_cpp_check_one(td, "cpp_rich", cpp_rich);
                let (ok3, err3) = xar_st_cpp_check_one(td, "cpp_rich_ann", cpp_rich_ann);
                let syn_chk = xar_has_all(
                    cpp_syn,
                    "// [Alien pure view (cpp)",
                    "#include <cstdint>",
                    "#include <variant>",
                    "#include <optional>",
                    "// Alien: ",
                    "struct Pt {",
                    "make_pt(",
                    "switch (al_int(",
                    "al_sym("
                );
                let rich_chk = xar_st_m_chk(
                    cpp_rich,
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
                        "const int64_t "
                    ),
                    _no("/// Section 1:", "/// Detached comment")
                );
                let doc_chk = xar_has_all(
                    cpp_rich,
                    "/// Core GPU and ADT module.\nnamespace adt::core {",
                    "/// Generic option sum type.\ntemplate <typename A = AlVal>\nstruct None",
                    "/// Boxed value struct.\ntemplate <typename A = AlVal>\nstruct Box",
                    "/// Unwraps positive option values.\n/// Falls back when None or non-positive.\n[[nodiscard]] int64_t unwrap_pos("
                );
                let ann_chk = xar_str_contains_p(cpp_rich_ann, "// Alien: ");
                let all_ok = if al_truthy(&(norm_ok)) {
                    if al_truthy(&(ok1)) {
                        if al_truthy(&(ok2)) {
                            if al_truthy(&(ok3)) {
                                if al_truthy(&(syn_chk)) {
                                    if al_truthy(&(rich_chk)) {
                                        (if al_truthy(&(doc_chk)) { ann_chk } else { None })
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                };
                xar_st_report(
                    "cpp-renderer",
                    all_ok,
                    if al_truthy(&(all_ok)) {
                        concat("g++ -std=c++20=", xar_st_m_tf(ok1), "/", xar_st_m_tf(ok2), "/", xar_st_m_tf(ok3), ", cpp/c++/cxx norm, namespace/variant/optional/get_if/sexp/docblocks ok")
                    } else {
                        concat("norm=", xar_st_m_tf(norm_ok), xar_st_m_flags(
                            "ok1"(ok1),
                            "ok2"(ok2),
                            "ok3"(ok3),
                            "syn"(syn_chk),
                            "rich"(rich_chk),
                            "doc"(doc_chk),
                            "ann"(ann_chk)
                        ), " e1=", err1, " e2=", err2, " e3=", err3)
                    }
                )
            }
        )
    }
}

/// Alien source pinning the Wave-T9A renderer fixes: a type alias on a `&rest` binder (H14), narrowed
/// closed-union and nullable returns (H15), `&rest` lambdas packed at their call sites (H16), and
/// `(or T nil)` / `(or nil T)` canonicalized to the nullable wrapper (H17).
pub fn xar_st_t9a_fix_src() -> Val {
    concat("(type T9afIds (list i64))\n", "(type T9afNullI (or i64 nil))\n", "(type T9afScalar (or i64 str))\n", "(def t9af-head-alias ((a i64) &rest (xs T9afIds)) -> i64 (fx+ a (len xs)))\n", "(def t9af-or-nil ((x (or i64 nil))) -> i64 (if (null x) 0 x))\n", "(def t9af-nil-or ((x (or nil str))) -> i64 (if (null x) 0 (string-length x)))\n", "(def t9af-alias-nil ((x T9afNullI)) -> i64 (if (null x) 7 x))\n", "(def t9af-narrow ((x (or i64 str))) -> i64 (if (stringp x) (string-length x) x))\n", "(def t9af-alias-narrow ((x T9afScalar)) -> i64 (if (numberp x) x 0))\n", "(def t9af-opt-union ((x (? (or i64 str)))) -> i64\n", "  (cond ((null x) -1) ((stringp x) (string-length x)) (t x)))\n", "(def t9af-lam ((n i64)) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n", "    (fx+ (funcall f n 1 2 3)\n", "         (funcall (lambda ((a i64) &rest (ws (list i64))) -> i64 (fx+ a (len ws))) n 4 5))))\n", "(def t9af-demo () -> i64\n", "  (let* ((v1 (t9af-head-alias 1 2 3))\n", "         (v2 (t9af-or-nil 4))\n", "         (v3 (t9af-nil-or \"ab\"))\n", "         (v4 (t9af-alias-nil 7))\n", "         (v5 (t9af-narrow 9))\n", "         (v6 (t9af-alias-narrow 5))\n", "         (v7 (t9af-opt-union 8))\n", "         (v8 (t9af-opt-union nil))\n", "         (v9 (t9af-lam 1)))\n", "    (fx+ v1 (fx+ v2 (fx+ v3 (fx+ v4 (fx+ v5 (fx+ v6 (fx+ v7 (fx+ v8 v9))))))))))\n")
}

/// Self-contained Wave-T9A fix source whose Rust view type-checks under `rustc` on its own: aliased
/// and plain `&rest` tails, nullable unions in both member orders, and packed `&rest` lambda calls.
pub fn xar_st_t9a_fix_rs_src() -> Val {
    concat("(type T9afRsIds (list i64))\n", "(def t9af-rs-rest ((a i64) &rest (xs T9afRsIds)) -> i64 a)\n", "(def t9af-rs-null ((x (or i64 nil))) -> (or nil i64) x)\n", "(def t9af-rs-lam ((n i64)) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 a)))\n", "    (fx+ (funcall f n 1 2 3) (t9af-rs-rest n 4 5))))\n")
}

/// Wave-T9A closed-union regression source (`tests/regress/t9a_or_basic_ok.aln`) whose C++20 view must
/// pass `g++ -std=c++20 -fsyntax-only` with zero errors now that narrowed union returns convert.
pub fn xar_st_t9a_fix_or_src() -> Val {
    concat("(type Scalar (or i64 str))\n", "(def wrap-i ((n i64)) -> (or i64 str) n)\n", "(def wrap-s ((s str)) -> (or i64 str) s)\n", "(def size ((x (or i64 str))) -> i64\n", "  (if (stringp x) (string-length x) x))\n", "(def nested ((x (or i64 (or str (or i64 sym))))) -> i64\n", "  (cond ((stringp x) 1) ((symbolp x) 2) (t x)))\n", "(def nullable ((x (? (or i64 str)))) -> i64\n", "  (cond ((null x) -1) ((stringp x) (string-length x)) (t x)))\n", "(def via-alias ((x Scalar)) -> i64\n", "  (if (numberp x) x 0))\n", "(def pick ((n i64)) -> (or i64 str)\n", "  (cond ((> n 0) n) ((equal n 0) \"zero\") (t -1)))\n")
}

/// Python tail defining the narrowing predicates the fix fixture uses before printing the demo total.
pub fn xar_st_t9a_fix_py_tail() -> Val {
    concat("def stringp(x): return isinstance(x, str)\n", "def numberp(x): return isinstance(x, int) and not isinstance(x, bool)\n", "print(t9af_demo())\n")
}

/// Node tail defining the same predicates over the BigInt integer model before printing the total.
pub fn xar_st_t9a_fix_js_tail() -> Val {
    concat("const stringp = (x) => typeof x === \"string\";\n", "const numberp = (x) => typeof x === \"bigint\";\n", "console.log(String(t9afDemo()));\n")
}

/// Assert the Python view unwraps an aliased `&rest` element type and spells both nil-union orders
/// with `| None` instead of the dynamic `Any` fallback.
pub fn xar_st_t9a_fix_py_ok(py: Val) -> Val {
    xar_st_m_chk(
        py,
        _has(
            "type T9afIds = list[int]",
            "type T9afNullI = int | None",
            "def t9af_head_alias(a: int, *xs: int) -> int:",
            "def t9af_or_nil(x: int | None) -> int:",
            "def t9af_nil_or(x: str | None) -> int:",
            "def t9af_opt_union(x: int | str | None) -> int:"
        ),
        _no("T9afIds]", "*xs: T9afIds", "| Any")
    )
}

/// Assert the JSDoc view documents the aliased variadic per element and both nil-union orders as
/// `| null`, never the dynamic `*` / `unknown` fallback.
pub fn xar_st_t9a_fix_js_ok(js: Val) -> Val {
    xar_st_m_chk(
        js,
        _has(
            "@typedef {(bigint | null)} T9afNullI",
            "@param {bigint} a @param {...bigint} xs",
            "@param {(bigint | null)} x",
            "@param {(string | null)} x",
            "@param {((bigint | string) | null)} x"
        ),
        _no("...T9afIds")
    )
}

/// Assert the TypeScript view spells the aliased variadic as `...xs: readonly bigint[]` and the
/// nil unions as `T | null`.
pub fn xar_st_t9a_fix_ts_ok(ts: Val) -> Val {
    xar_st_m_chk(
        ts,
        _has(
            "export type T9afNullI = bigint | null;",
            "export function t9afHeadAlias(a: bigint, ...xs: readonly bigint[]): bigint {",
            "export function t9afOrNil(x: bigint | null): bigint {",
            "export function t9afNilOr(x: string | null): bigint {"
        ),
        _no("readonly T9afIds[]")
    )
}

/// Assert the Rust view owns the aliased `&rest` tail as `Vec<i64>`, renders both nil-union orders as
/// `Option<T>`, and packs every variadic call (top level, let-bound lambda, inline lambda).
pub fn xar_st_t9a_fix_rs_ok(rs: Val, rs_live: Val) -> Val {
    if al_truthy(&(xar_st_m_chk(
            rs,
            _has(
                "pub type T9afIds = Vec<i64>;",
                "pub type T9afNullI = Option<i64>;",
                "pub fn t9af_head_alias(a: i64, xs: Vec<i64>) -> i64 {",
                "pub fn t9af_or_nil(x: Option<i64>) -> i64 {",
                "pub fn t9af_nil_or(x: Option<String>) -> i64 {",
                "f(n, vec![1, 2, 3])",
                "})(n, vec![4, 5])"
            ),
            _no("Vec<T9afIds>")
        ))) {
        xar_has_all(
            rs_live,
            "pub fn t9af_rs_rest(a: i64, xs: Vec<i64>) -> i64 {",
            "pub fn t9af_rs_null(x: Option<i64>) -> Option<i64> {",
            "t9af_rs_rest(n, vec![4, 5])"
        )
    } else {
        None
    }
}

/// Assert the Go view keeps the aliased `&rest` tail as a native `...int64` variadic and renders both
/// nil-union orders as pointer nullables.
pub fn xar_st_t9a_fix_go_ok(go_out: Val) -> Val {
    xar_st_m_chk(
        go_out,
        _has(
            "type T9afIds = []int64",
            "type T9afNullI = *int64",
            "func t9afHeadAlias(a int64, xs ...int64) int64 {",
            "func t9afOrNil(x *int64) int64 {",
            "func t9afNilOr(x *string) int64 {"
        ),
        _no("...T9afIds")
    )
}

/// Assert the Erlang view declares the nil unions through its `nil` alternative and packs every
/// `&rest` lambda call into the single list argument the rendered `fun` takes.
pub fn xar_st_t9a_fix_erl_ok(erl_out: Val) -> Val {
    xar_has_all(
        erl_out,
        "-type t9afnulli() :: integer() | nil.",
        "t9af_head_alias(1, [2, 3])",
        "F(N, [1, 2, 3])",
        "end)(N, [4, 5])"
    )
}

/// Assert the C++20 view unwraps the aliased `&rest` element type, spells both nil-union orders as
/// `std::optional<T>`, narrows every dynamic return through `al_narrow`, and packs `&rest` lambdas.
pub fn xar_st_t9a_fix_cpp_ok(cpp_out: Val) -> Val {
    xar_st_m_chk(
        cpp_out,
        _has(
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
        _no("std::vector<T9afIds>")
    )
}

/// Check the Wave-T9A rest-argument, union and nullable fixes across all eight targets.
/// Validate with host tools, covering aliases, narrowed C++20 returns and packed variadic lambdas.
// !caps: (!io !fs !exec)
pub fn xar_st_t9a_fixes(td: Val) -> Val {
    let src = xar_st_t9a_fix_src();
    let rs_src = xar_st_t9a_fix_rs_src();
    let or_src = xar_st_t9a_fix_or_src();
    let pres = xar_parse_lisp(src);
    let rs_pres = xar_parse_lisp(rs_src);
    let or_pres = xar_parse_lisp(or_src);
    if (head(pres).is_none() || head(rs_pres).is_none() || head(or_pres).is_none()) {
        xar_st_report("t9a-fixes", None, "parse error in t9a-fixes fixtures")
    } else {
        let forms = tail(pres);
        let rs_forms = tail(rs_pres);
        let or_forms = tail(or_pres);
        xar_st_m_render_src(
            src,
            forms,
            py("py")(js("js"), ts("ts"), rs("rust"), go_out(_go), erl_out("erl"), cpp_out("cpp")),
            {
                let rs_live = xar_st_m_rs(rs_src, rs_forms, "rust", None);
                let or_cpp = xar_st_m_rs(or_src, or_forms, "cpp", None);
                let cmp_src = xar_st_m_rcmp_src(src, forms, HashMap::new());
                xar_with_py_js_check(
                    td,
                    "t9afix",
                    py,
                    js,
                    py_syn_ok,
                    py_syn_err,
                    js_syn_ok,
                    js_syn_err,
                    xar_st_m_with_val(
                        td,
                        (ts_ok(ts_err, "t9a_fix.ts", ts, "ts"))(
                            go_ok(go_err, "t9a_fix.go", go_out, "go"),
                            rs_ok(rs_err, "t9a_fix.rs", rs_live, "rust"),
                            erl_ok(erl_err, "alien_mod.erl", erl_out, "erl"),
                            cpp_ok(cpp_err, "t9a_fix_cpp.cpp", cpp_out, "cpp"),
                            orc_ok(orc_err, "t9a_fix_or.cpp", or_cpp, "cpp")
                        ),
                        {
                            let nodeb = xar_which_cached("node", td);
                            let (js_run, js_det) = xar_exec_expect(
                            "node",
                            nodeb,
                            vec![nodeb, "-"],
                            concat(js, "\n", xar_st_t9a_fix_js_tail()),
                            "44",
                            "t9a-fixes node",
                            concat(td, "/x")
                        );
                            let py_run = xar_st_run_py(td, "t9a-fixes python", py, xar_st_t9a_fix_py_tail(), "44");
                            let py_chk = xar_st_t9a_fix_py_ok(py);
                            let js_chk = xar_st_t9a_fix_js_ok(js);
                            let ts_chk = xar_st_t9a_fix_ts_ok(ts);
                            let rs_chk = xar_st_t9a_fix_rs_ok(rs, rs_live);
                            let go_chk = xar_st_t9a_fix_go_ok(go_out);
                            let erl_chk = xar_st_t9a_fix_erl_ok(erl_out);
                            let cpp_chk = xar_st_t9a_fix_cpp_ok(cpp_out);
                            let cmp_chk = xar_has_all(cmp_src, "(type T9afNullI (or i64 nil))", "((a i64) &rest (xs T9afIds))");
                            let ok = if al_truthy(&(py_syn_ok)) {
                                if al_truthy(&(js_syn_ok)) {
                                    if al_truthy(&(ts_ok)) {
                                        if al_truthy(&(go_ok)) {
                                            if al_truthy(&(rs_ok)) {
                                                if al_truthy(&(erl_ok)) {
                                                    if al_truthy(&(cpp_ok)) {
                                                        if al_truthy(&(orc_ok)) {
                                                            if al_truthy(&(py_run)) {
                                                                if al_truthy(&(js_run)) {
                                                                    if al_truthy(&(py_chk)) {
                                                                        if al_truthy(&(js_chk)) {
                                                                            if al_truthy(&(ts_chk)) {
                                                                                if al_truthy(&(rs_chk)) {
                                                                                    if al_truthy(&(go_chk)) {
                                                                                        if al_truthy(&(erl_chk)) {
                                                                                            (if al_truthy(&(cpp_chk)) { cmp_chk } else { None })
                                                                                        } else {
                                                                                            None
                                                                                        }
                                                                                    } else {
                                                                                        None
                                                                                    }
                                                                                } else {
                                                                                    None
                                                                                }
                                                                            } else {
                                                                                None
                                                                            }
                                                                        } else {
                                                                            None
                                                                        }
                                                                    } else {
                                                                        None
                                                                    }
                                                                } else {
                                                                    None
                                                                }
                                                            } else {
                                                                None
                                                            }
                                                        } else {
                                                            None
                                                        }
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            xar_st_report(
                                "t9a-fixes",
                                ok,
                                if al_truthy(&(ok)) {
                                    concat("H14 aliased &rest elements, H15 narrowed union/nullable returns, H16 packed &rest lambdas, H17 (or T nil) nullables across all 8 targets + py/js run=44 + TS/gofmt/rustc/erlc/g++ -std=c++20 (t9a_or_basic_ok too)", xar_live_skip_note(js_det, ""))
                                } else {
                                    concat(xar_st_m_okstrs(
                                        "py-syn"(py_syn_ok, py_syn_err),
                                        "js-syn"(js_syn_ok, js_syn_err),
                                        "ts"(ts_ok, ts_err),
                                        "go"(go_ok, go_err),
                                        "rs"(rs_ok, rs_err),
                                        "erl"(erl_ok, erl_err),
                                        "cpp"(cpp_ok, cpp_err),
                                        "or-cpp"(orc_ok, orc_err)
                                    ), " py-run=", xar_st_m_tf(py_run), " js-run=", (if al_truthy(&(js_run)) { "t" } else { concat("nil(", js_det, ")") }), xar_st_m_flags(
                                        "py"(py_chk),
                                        "js"(js_chk),
                                        "ts-c"(ts_chk),
                                        "rs-c"(rs_chk),
                                        "go-c"(go_chk),
                                        "erl-c"(erl_chk),
                                        "cpp-c"(cpp_chk),
                                        "cmp"(cmp_chk)
                                    ))
                                }
                            )
                        }
                    )
                )
            }
        )
    }
}

/// Build a `depth`-deep nested `(pt-x (pt-x ... p))` Alien expression to verify O(N) rendering (C-C7 regression guard).
pub fn xar_st_cpp_nest_acc(depth: Val, inner: Val) -> Val {
    if (depth <= 0) {
        inner
    } else {
        xar_st_cpp_nest_acc(al_wrap((depth - 1)), concat("(pt-x ", inner, ")"))
    }
}

/// Build the fixture for forward declarations, generic matches and closure captures.
// local
fn xar_st_cpp_regress_scope() -> String {
    concat(";; Trailing backslash comment should not splice the next line \\\n", ";; Trailing backslash with spaces \\   \n", "(def after-bs-doc ((x i64)) -> i64 (+ x 1))\n\n", ";; C-C6: Forward references to def, defmacro, struct, data, type, and inferred multi-return.\n", "(def call-fwd ((p LatePair)) -> i64\n", "  (bind (a b) (late-mv (latepair-x p))\n", "    (+ a b (late-mac 3))))\n", "(type LateInt i64)\n", "(struct LatePair (x LateInt) (y LateInt))\n", "(def late-mv (n) (if (> n 0) (values n (+ n 1)) (values 0 0)))\n", "(defmacro late-mac (v) (+ v 10))\n\n", ";; C-C3 & C-H6: Generic ADT whose type params match variant names + nested generic ADT match.\n", "(data (Result ok err) (Ok (val ok)) (Err (err err)))\n", "(data (Option a) (None) (Some (val a)))\n", "(def (result-unwrap-or ok err) ((r (Result ok err)) (d ok)) -> ok\n", "  (match r ((Ok v) v) ((Err _) d)))\n", "(def nested-gen-match ((o (Option (Result i64 str)))) -> i64\n", "  (match o (None -1) ((Some r) (match r ((Ok n) n) ((Err _) -2)))))\n\n", ";; C-C1: Guarded or-pattern with 4 bindings (>120 bytes, must not truncate with ...).\n", "(struct Quad (alpha-field i64) (beta-field i64) (gamma-field i64) (delta-field i64))\n", "(def guarded-or-long ((q Quad)) -> i64\n", "  (match q\n", "    ((or (Quad alpha-field beta-field gamma-field delta-field)\n", "         (Quad delta-field gamma-field beta-field alpha-field))\n", "     :when (> (+ alpha-field beta-field gamma-field delta-field) 10)\n", "     (+ alpha-field beta-field gamma-field delta-field))\n", "    (_ 0)))\n\n", ";; C-C4 & C-C5: Top-level init lambda uses [] and escaping closure captures by value [=].\n", "(defvar top-val (let ((a 20)) (+ a 22)))\n", "(def make-adder ((k i64)) -> (fn (i64) i64)\n", "  (lambda ((x i64)) -> i64 (+ x k)))\n", "(def use-future ((k i64)) (force (future (+ k 5))))\n", "(+ 1 2)\n\n")
}

/// Build arithmetic, recursive-type and escaping regressions for the C++20 fixture.
// local
fn xar_st_cpp_regress_values(nul_str: String, bidi_rlo: String) -> String {
    concat(";; C-H1 & C-H2 + MEDIUM-3: 64-bit literals, floored div/mod, 61-bit fixnum wrap, masked shifts.\n", "(def arith-check () -> i64\n", "  (let* ((big (+ 2000000000 2000000000))\n", "         (sh (fxshl 1 40))\n", "         (d1 (/ -7 2))\n", "         (m1 (mod -7 2))\n", "         (d2 (/ 7 -2))\n", "         (m2 (mod 7 -2))\n", "         (ms1 (fxshl 1 65))\n", "         (ms2 (fxshr -16 66))\n", "         (ms3 (fxshl 1 62))\n", "         (ms4 (fxshl 1 -1))\n", "         (ms5 (fxshl 1 60))\n", "         (ms6 (fxshr -16 -62))\n", "         (wrap-add (fx+ 1152921504606846975 1))\n", "         (wrap-neg (fx- -1152921504606846976))\n", "         (wrap-div (fx/ -1152921504606846976 -1))\n", "         (plain-neg (- -1152921504606846976)))\n", "    (if (and (= big 4000000000) (= sh 1099511627776)\n", "             (= d1 -4) (= m1 1) (= d2 -4) (= m2 -1)\n", "             (= ms1 2) (= ms2 -4) (= ms3 0) (= ms4 0)\n", "             (= ms5 -1152921504606846976) (= ms6 -4)\n", "             (= wrap-add -1152921504606846976)\n", "             (= wrap-neg -1152921504606846976)\n", "             (= wrap-div -1152921504606846976)\n", "             (= plain-neg 1152921504606846976))\n", "      1 0)))\n\n", ";; C-H3: Integer switch on static i64 and dynamic AlVal (non-int must NOT hit case 0).\n", "(def case-i64 ((k i64)) -> i64\n", "  (case k (0 100) (2 200) (else 300)))\n", "(def case-dyn (k) -> i64\n", "  (case k (0 100) (2 200) (else 300)))\n\n", ";; C-H4: Empty string and empty map are truthy; only nil/false are falsy.\n", "(def truthy-check () -> i64\n", "  (if (and (not (null \"\")) (not (null (map))) (not (null 0))\n", "           (null nil) (= (if \"\" 1 0) 1) (= (if (map) 1 0) 1))\n", "    1 0))\n\n", ";; C-H5: Recursive struct (AlBox + ->), recursive ADT, and forward sibling struct.\n", "(struct Chain (id i64) (next Chain))\n", "(data IList (INil) (ICons (hd i64) (tl IList)))\n", "(struct Outer (in Inner))\n", "(struct Inner (v i64))\n", "(def sum-ilist ((xs IList)) -> i64\n", "  (match xs (INil 0) ((ICons h tl) (+ h (sum-ilist tl)))))\n", "(def chain-second ((c Chain)) -> i64 (chain-id (chain-next c)))\n", "(def outer-val ((o Outer)) -> i64 (inner-v (outer-in o)))\n\n", ";; C-H7: Keyword symbols in expressions and match arms.\n", "(def kw-check ((k sym)) -> i64\n", "  (match k (:code 10) (:ok 20) (_ 0)))\n", "(def kw-val () -> sym :code)\n\n", ";; C-H8: Slash defs, C macros, qualified preds, shadowed top-level dedup.\n", "(module submod\n", "  (data Leaf (MkLeaf (x i64)))\n", "  (def val () -> i64 5))\n", "(def |submod/extra| () -> i64 9)\n", "(def macro-names ((errno i64) (NULL i64) (EOF i64) (stdin i64) (SIZE_MAX i64)) -> i64\n", "  (+ errno NULL EOF stdin SIZE_MAX))\n", "(def check-sub-pred (x) -> bool (submod/mkleaf-p x))\n", "(def dup-fn () -> i64 1)\n", "(def dup-fn () -> i64 2)\n\n", ";; C-H9 & C-M1..C-M4: Empty data, 1-var bind, mutable nil/bind/match, (or) bool, al_eq match, NUL/??/bidi, single-eval cmp.\n", "(data Empty)\n", "(def nil-ens () -> (? i64) (ensures (null result)) nil)\n", "(def noreturn-check ((b bool)) -> i64 !io\n", "  (if b (return-val 1) (if nil (error \"boom\") 42)))\n", "(def mut-checks () -> i64\n", "  (let ((x nil) (calls 0))\n", "    (setq x 7)\n", "    (bind (b1) 35\n", "      (setq b1 (+ b1 1))\n", "      (let* ((mres (let ((orig 10))\n", "                     (match orig (v (setq orig 99) (setq v (+ v 1)) v))))\n", "             (or-res (if (or) 1 2))\n", "             (eq-res (match \"hi\" (0 1) (\"hi\" 2) (_ 3)))\n", "             (cmp-ok (< 0 (progn (setq calls (+ calls 1)) 5) 10))\n", "             (nul-s \"", nul_str, "\")\n", "             (tri-s \"??=??/\")\n", "             (bidi-s \"x", bidi_rlo, "y\"))\n", "        (if (and (= x 7) (= b1 36) (= mres 11) (= or-res 2) (= eq-res 2)\n", "                 cmp-ok (= calls 1) (= (len nul-s) 3) (= (byte nul-s 2) 98)\n", "                 (= (len tri-s) 6) (> (len bidi-s) 2))\n", "          1 0)))))\n\n")
}

/// Build the remaining C++20 fixture for conversions, recursive variants and mixed returns.
// local
fn xar_st_cpp_regress_interop() -> String {
    concat(";; Opus audit HIGH-1..2 & MEDIUM-1..4 regressions.\n", ";; HIGH-1: equal/eq with nil and strings must not trigger -Wnonnull or SEGV in string_view(nullptr).\n", "(def nil-eq-check ((s str)) -> i64\n", "  (if (and (equal nil nil) (not (equal s nil)) (not (equal nil s))\n", "           (eq nil nil) (not (eq s nil)) (not (eq nil s)))\n", "    1 0))\n", ";; HIGH-2: ternary with dynamic AlVal vs int64_t must not be ambiguous.\n", "(def dyn-id (x) x)\n", "(def tern-alval ((n i64)) -> i64\n", "  (let* ((y (dyn-id n))\n", "         (z (if (= y 0) 7 y)))\n", "    z))\n", ";; MEDIUM-1: module calling later top-level helper + top-level struct referencing later module type.\n", "(module mod-top-fwd\n", "  (def call-late ((x i64)) -> i64 (late-top-helper x)))\n", "(def pre-mod-fn ((x i64)) -> i64 (+ x 1))\n", "(module mod-mid-ty\n", "  (struct MidInner (v i64))\n", "  (def mk-mid ((x i64)) -> MidInner (make-midinner x)))\n", "(struct UsesMid (in mod-mid-ty/MidInner))\n", "(def late-top-helper ((x i64)) -> i64 (+ x 100))\n", "(def read-uses-mid ((u UsesMid)) -> i64 (mod-mid-ty/midinner-v (usesmid-in u)))\n", ";; MEDIUM-2: 1-var bind from tuple/multi-value extracts std::get<0>.\n", "(def two-vals () (values 1 2))\n", "(def bind-one-mv () -> i64\n", "  (bind (a) (two-vals)\n", "    (bind (b) (values 10 20)\n", "      (+ a b))))\n", ";; MEDIUM-4: concrete & generic recursive binary trees with recursive first field + 1-field nested variant.\n", "(data T2 (L2) (N2 (l T2) (v i64) (r T2)))\n", "(def build2 ((n i64)) -> T2\n", "  (if (<= n 0) (L2) (N2 (build2 (- n 1)) n (L2))))\n", "(def sum2 ((t T2)) -> i64\n", "  (match t ((L2) 0) ((N2 l v r) (+ (sum2 l) v (sum2 r)))))\n", "(data (Tree a) (TLeaf) (TBranch (l (Tree a)) (v a) (r (Tree a))))\n", "(def build-tree ((n i64)) -> (Tree i64)\n", "  (if (<= n 0) (TLeaf) (TBranch (build-tree (- n 1)) n (TLeaf))))\n", "(def (sum-tree a) ((t (Tree a))) -> i64\n", "  (match t ((TLeaf) 0) ((TBranch l v r) (+ (sum-tree l) (int v) (sum-tree r)))))\n", "(data Expr (Lit (n i64)) (Neg (inner Expr)))\n", "(def eval-expr ((e Expr)) -> i64\n", "  (match e ((Lit n) n) ((Neg inner) (- (eval-expr inner)))))\n", "(def double-neg () -> i64 (eval-expr (Neg (Neg (Lit 42)))))\n", ";; R12 AlVal multi-value mixed if + len on AlVal holding std::string.\n", "(def mv-mixed-if ((c bool)) -> i64\n", "  (bind (a) (if c (values 10 20) 30) a))\n", "(def mv-mixed-if-str ((c bool)) -> i64\n", "  (bind (a) (if c (values \"hello\" 20) \"yo\") (len a)))\n", "(def mv-mixed-if-het ((c bool)) -> i64\n", "  (bind (a) (if c (values (dyn-id \"hello\") 20) \"yo\") (len a)))\n", "(def len-alval-str ((s str)) -> i64\n", "  (let ((z (dyn-id s))) (len z)))\n", "(def len-alval-vec () -> i64\n", "  (let ((z (dyn-id (vec 1 2 3)))) (len z)))\n", "(def len-alval-map () -> i64\n", "  (let ((z (dyn-id (map \"a\" 1 \"b\" 2)))) (len z)))\n", "(def equal-nan-f () -> bool\n", "  (let ((n (f64/ 0.0 0.0))) (equal n n)))\n", "(def ret-mv-single () -> i64 (values 77 88))\n", "(def packed-tup () -> (tuple i64 i64) (vec 7 8))\n", "(def hide-val (x) x)\n", "(def check-tup-not-int () -> bool (eq (hide-val (packed-tup)) 7))\n")
}

/// Build the C++20 driver that executes the fixture and checks each expected result.
// local
fn xar_st_cpp_regress_driver() -> String {
    concat("\n#include <cstdio>\n", "int main() {\n", "  int ok = 1;\n", "  ok &= (after_bs_doc(41) == 42);\n", "  ok &= (call_fwd(make_latepair(5, 0)) == 24);\n", "  ok &= (result_unwrap_or(Result<int64_t, std::string>(Ok<int64_t, std::string>{42}), int64_t{0}) == 42);\n", "  ok &= (nested_gen_match(Option<Result<int64_t, std::string>>(Some<Result<int64_t, std::string>>{Ok<int64_t, std::string>{77}})) == 77);\n", "  ok &= (guarded_or_long(make_quad(1, 2, 3, 5)) == 11);\n", "  ok &= (guarded_or_long(make_quad(1, 1, 1, 1)) == 0);\n", "  ok &= (al_int(top_val) == 42);\n", "  auto add30 = make_adder(30);\n", "  ok &= (add30(12) == 42);\n", "  ok &= (al_int(use_future(37)) == 42);\n", "  ok &= (arith_check() == 1);\n", "  ok &= (case_i64(0) == 100 && case_i64(2) == 200 && case_i64(9) == 300);\n", "  ok &= (case_dyn(int64_t{2}) == 200 && case_dyn(AlVal(int64_t{2})) == 200 && case_dyn(AlVal(\"hi\")) == 300 && case_dyn(AlVal(nullptr)) == 300);\n", "  ok &= (truthy_check() == 1);\n", "  ok &= (chain_second(make_chain(10, make_chain(20, nullptr))) == 20);\n", "  ok &= (sum_ilist(ICons{10, ICons{32, INil{}}}) == 42);\n", "  ok &= (outer_val(make_outer(make_inner(88))) == 88);\n", "  ok &= (kw_check(kw_val()) == 10 && kw_check(al_sym(\":ok\")) == 20);\n", "  ok &= (submod_div_extra() == 9 && submod::val() == 5);\n", "  ok &= (macro_names(1, 2, 3, 4, 5) == 15);\n", "  ok &= (check_sub_pred(submod::MkLeaf{3}) && !check_sub_pred(int64_t{3}));\n", "  ok &= (dup_fn() == 2);\n", "  Empty e_val{}; (void)e_val;\n", "  ok &= (!nil_ens().has_value());\n", "  ok &= (mut_checks() == 1);\n", "  ok &= (nil_eq_check(\"hi\") == 1);\n", "  ok &= (tern_alval(0) == 7 && tern_alval(5) == 5);\n", "  ok &= (mod_top_fwd::call_late(5) == 105 && pre_mod_fn(41) == 42 && read_uses_mid(make_usesmid(mod_mid_ty::mk_mid(33))) == 33);\n", "  ok &= (bind_one_mv() == 11);\n", "  ok &= (sum2(build2(4)) == 10 && sum_tree(build_tree(4)) == 10 && double_neg() == 42);\n", "  ok &= (mv_mixed_if(true) == 10 && mv_mixed_if(false) == 30);\n", "  ok &= (mv_mixed_if_str(true) == 5 && mv_mixed_if_str(false) == 2);\n", "  ok &= (mv_mixed_if_het(true) == 5 && mv_mixed_if_het(false) == 2);\n", "  ok &= (len_alval_str(\"hello!\") == 6 && len_alval_str(std::string(\"a\\0b\", 3)) == 3 && len_alval_str(\"\") == 0);\n", "  ok &= (len_alval_vec() == 3 && len_alval_map() == 2 && !equal_nan_f());\n", "  ok &= (ret_mv_single() == 77);\n", "  ok &= (!check_tup_not_int());\n", "  std::printf(ok ? \"CPP20_REGRESS_OK\\n\" : \"CPP20_REGRESS_FAIL\\n\");\n", "  return ok ? 0 : 1;\n", "}\n")
}

/// Check C++20 regression text, execution under both host compilers, and deep-render time.
// !caps: (!io !fs !exec)
pub fn xar_st_cpp_regress(td: Val) -> Val {
    let bidi_rlo = concat(bytes_byte(226), bytes_byte(128), bytes_byte(174));
    let nul_str = concat("a", bytes_byte(0), "b");
    let reg_src = concat(xar_st_cpp_regress_scope(), xar_st_cpp_regress_values(nul_str, bidi_rlo), xar_st_cpp_regress_interop());
    let driver_cpp = xar_st_cpp_regress_driver();
    let dos_src = concat("(struct Pt (x Pt))\n(def deep ((p Pt)) ", xar_st_cpp_nest_acc(24, "p"), ")\n");
    let pres_reg = xar_parse_lisp(reg_src);
    let pres_dos = xar_parse_lisp(dos_src);
    if (head(pres_reg).is_none() || head(pres_dos).is_none()) {
        xar_st_report("cpp-regress", None, "failed to parse cpp-regress sources")
    } else {
        let t0 = sys_time_ns();
        let dos_ok = {
            let dos_cpp = xar_st_m_r(tail(pres_dos), "cpp", None);
            let ms = xar_ms_since(t0);
            (if (ms < 250) { xar_str_contains_p(dos_cpp, "p.x->x->x") } else { None })
        };
        let reg_res = {
            let cpp_code = xar_st_m_rs(reg_src, tail(pres_reg), "cpp", true);
            cpp_code
        };
        let dunder_kw = xar_cpp_kw_map();
        let dunder_ok = (
            (xar_cpp_sanitize_ident("a__b", dunder_kw) == "a_x_b") &&
            (
                (xar_cpp_sanitize_ident("a___b", dunder_kw) == "a_x_x_b") &&
                (
                    (xar_cpp_sanitize_ident("a____b", dunder_kw) == "a_x_x_x_b") &&
                    (string_find(xar_cpp_sanitize_ident("a_____b", dunder_kw), "__", 0) < 0)
                )
            )
        );
        let txt_ok = if al_truthy(&(dunder_ok)) {
            xar_st_m_chk(
                reg_res,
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
                    "// effects: !io"
                ),
                _no("... return", "__xar_", "__v")
            )
        } else {
            None
        };
        let cp = xar_path_join(td, "cpp_regress.cpp");
        write_file(cp, concat(reg_res, driver_cpp));
        let (g_ok, g_err) = xar_compile_run_cpp("g++", cp, td, "CPP20_REGRESS_OK\n");
        let (c_ok, c_err) = xar_compile_run_cpp("clang++", cp, td, "CPP20_REGRESS_OK\n");
        xar_safe_unlink(cp);
        let all_ok = if al_truthy(&(dos_ok)) {
            (if al_truthy(&(txt_ok)) { (if al_truthy(&(g_ok)) { c_ok } else { None }) } else { None })
        } else {
            None
        };
        xar_st_report(
            "cpp-regress",
            all_ok,
            if al_truthy(&(all_ok)) {
                concat("g++(-Werror)=", xar_okstr(g_ok, g_err), " clang++(-Werror)=", xar_okstr(c_ok, c_err), ", C-C1..C-C7/C-H1..C-H9/C-M1..C-M4 exec & depth-24 O(N) ok")
            } else {
                concat("dos=", xar_st_m_tf(dos_ok), " txt=", xar_st_m_tf(txt_ok), " g++=", xar_okstr(g_ok, g_err), " clang++=", xar_okstr(c_ok, c_err), " ge=", g_err, " ce=", c_err)
            }
        )
    }
}

/// Verify live py/js/go parity for nil-length, IEEE NaN self-equality in scalars and shared containers,
/// and Go AlPair length and structural equality over slice-bearing pairs.
// !caps: (!io !fs !exec !try)
pub fn xar_st_audit_len_nan(td: Val) -> Val {
    let src = concat("(def sem-len-nan ()\n", "  (let* ((n (f64/ 0.0 0.0))\n", "         (xs (list n)))\n", "    (list (len nil) (len (list 1 2)) (equal n n) (equal xs xs))))\n");
    let go_src = concat("(def go-pair-chk () -> i64\n", "  (let ((p (cons 1 (cons 2 nil)))\n", "        (q1 (cons (list 1 2) nil))\n", "        (q2 (cons (list 1 2) nil)))\n", "    (if (equal q1 q2) (+ (len p) 10) (len p))))\n");
    let p1 = xar_parse_lisp(src);
    let p2 = xar_parse_lisp(go_src);
    if (head(p1).is_none() || head(p2).is_none()) {
        xar_st_report("audit-len-nan", None, "parse error")
    } else {
        xar_st_m_render(
            tail(p1),
            py("py")(js("js")),
            {
                let go_out = xar_st_m_rgo(go_src, tail(p2), None);
                let pyb = xar_which_cached("python3", td);
                let nodeb = xar_which_cached("node", td);
                let gob = xar_which_cached("go", td);
                let (py_ok, py_det) = xar_exec_expect(
                "python3",
                pyb,
                vec![pyb, "-"],
                concat(py, "\nprint(sem_len_nan())\n"),
                "[0, 2, None, None]",
                "audit-len-nan py",
                concat(td, "/aln_py")
            );
                let (js_ok, js_det) = xar_exec_expect(
                "node",
                nodeb,
                vec![nodeb, "-"],
                concat(js, "\nconsole.log(semLenNan().map(String).join(\",\"));\n"),
                "0,2,null,null",
                "audit-len-nan js",
                concat(td, "/aln_js")
            );
                let go_txt = xar_has_all(go_out, "case AlPair:", "alEqual(x.Head, y.Head)");
                let (go_ok, go_det) = if (gob.is_none() || (gob.len() == 0)) {
                (true, "SKIP go")
            } else {
                {
                    let gp = xar_path_join(td, "aln_go.go");
                    let dp = xar_path_join(td, "aln_go_main.go");
                    let pos = string_find(go_out, "package alien\n", 0);
                    let view = if (pos >= 0) {
                        concat((&go_out[0..pos] /* approximate: byte-string sub, panics off a UTF-8 boundary */), "package main\n", (&go_out[al_wrap((pos + 14))..go_out.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                    } else {
                        go_out
                    };
                    write_file(gp, view);
                    write_file(dp, "package main\nimport \"fmt\"\nfunc main() { fmt.Println(goPairChk()) }\n");
                    let (gok, gdet) = xar_exec_expect(
                    "go",
                    gob,
                    vec![gob, "run", gp, dp],
                    "",
                    "12",
                    "audit-len-nan go",
                    concat(td, "/aln_g")
                );
                    xar_safe_unlink(gp);
                    xar_safe_unlink(dp);
                    (gok, gdet)
                }
            };
                let ok = if al_truthy(&(py_ok)) {
                    (if al_truthy(&(js_ok)) { (if al_truthy(&(go_txt)) { go_ok } else { None }) } else { None })
                } else {
                    None
                };
                xar_st_report(
                    "audit-len-nan",
                    ok,
                    if al_truthy(&(ok)) {
                        concat("py/js al_len(nil) + NaN al_equal + go AlPair len/equal ok", xar_live_skip_note(py_det, js_det))
                    } else {
                        concat("py=", py_det, " js=", js_det, " go_txt=", xar_st_m_tf(go_txt), " go=", go_det)
                    }
                )
            }
        )
    }
}

/// Verify FFI code-injection guards (Rust export-c/extern-c), cross-language comment/JSDoc breakout
/// neutralization (extern-c/export-c, T18B effects, T12/T15 JSDoc), C++20 trigraph/line-splice/bidi safety.
// !caps: (!io !fs !exec !try)
pub fn xar_st_render_esc_inject(td: Val) -> Val {
    let rlo = concat(bytes_byte(226), bytes_byte(128), bytes_byte(174));
    let src = concat(";; doc ", rlo, " */\n", "(def my-fn () -> i64 42)\n", "(export-c \"foo() { evil(); } fn bar\" my-fn () -> i64)\n", "(extern-c ext-fn \"ext\\\"fn\" ((x |i64\nEVIL_PARAM|)) -> |void\nEVIL_RET\\\\|)\n", "(def bidi-fn ((x '|a*/b??=c", rlo, "d|)) -> '|ok??=1| '|ok??=1|)\n", "(trait (Store s |!*/ EVIL_EFF /*\nEVIL_EFF2|)\n", "  (def get-v ((x s) (k '|*/ EVIL_SYM /*|)) -> '|*/ EVIL_RET2 /*| |!*/ EVIL_EFF /*\nEVIL_EFF2|))\n", "(impl (Store '|*/ EVIL_IMPL /*|)\n", "  (def get-v ((x '|*/ EVIL_IMPL /*|) (k '|*/ EVIL_SYM /*|)) -> '|*/ EVIL_RET2 /*| '|*/ EVIL_RET2 /*|))\n", "(trait (Conv a b) (:type Elem) (def cvt ((x a)) -> b))\n", "(impl (Conv '|*/ EVIL_T15 /*| i64) (:type Elem '|*/ EVIL_ASSOC /*|)\n", "  (def cvt ((x '|*/ EVIL_T15 /*|)) -> i64 1))\n");
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        xar_st_report("render-esc-inject", None, concat("parse error: ", tail(pres)))
    } else {
        let fs = tail(pres);
        let rs = xar_st_m_rs(src, fs, "rust", None);
        let py = xar_st_m_rs(src, fs, "py", None);
        let js = xar_st_m_rs(src, fs, "js", None);
        let cpp = xar_st_m_rs(src, fs, "cpp", None);
        let go = xar_st_m_rgo(src, fs, None);
        let erl = xar_st_m_rs(src, fs, "erl", None);
        let sw = xar_st_m_rs(src, fs, "swift", None);
        let kt = xar_st_m_rs(src, fs, "kotlin", None);
        let rs_ok = xar_st_m_chk(
            rs,
            _has("#[export_name = \"foo() { evil(); } fn bar\"]"),
            _no("fn foo() {", "\nevil_param", "\nevil_eff2", rlo)
        );
        let py_ok = xar_st_m_chk(py, _no("\nevil_param", "\nevil_ret", "\nevil_eff2", concat("# doc ", rlo)));
        let js_ok = xar_st_m_chk(
            js,
            _no("\nevil_param", "\nevil_eff2", "*/ evil_eff", "*/ evil_sym", "*/ evil_impl", "*/ evil_t15", rlo)
        );
        let cpp_ok = xar_st_m_chk(cpp, _has("\\ //"), _no("\nevil_param", "\nevil_eff2", "??=", rlo));
        let other_ok = if al_truthy(&(xar_st_m_chk(go, _no("\nevil_param", "\nevil_eff2", rlo)))) {
            if al_truthy(&(xar_st_m_chk(erl, _no("\nevil_param", "\nevil_eff2", rlo)))) {
                if al_truthy(&(xar_st_m_chk(sw, _no("\nevil_param", "\nevil_eff2", rlo)))) {
                    xar_st_m_chk(kt, _no("\nevil_param", "\nevil_eff2", rlo))
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        let pyb = xar_which_cached("python3", td);
        let nodeb = xar_which_cached("node", td);
        let pyf = xar_path_join(td, "esc_inj.py");
        let jsf = xar_path_join(td, "esc_inj.js");
        let _wp = write_file(pyf, py);
        let _wj = write_file(jsf, js);
        let py_syn = if (pyb.is_none() || (pyb.len() == 0)) {
            true
        } else {
            (head(sys_exec(vec![pyb, "-m", "py_compile", pyf], "")) == 0)
        };
        let js_syn = if (nodeb.is_none() || (nodeb.len() == 0)) {
            true
        } else {
            (head(sys_exec(vec![nodeb, "--check", jsf], "")) == 0)
        };
        let el_a = xar_path_join(td, "esc_eloop_a.aln");
        let el_b = xar_path_join(td, "esc_eloop_b.aln");
        let ff = xar_path_join(td, "esc_fifo.aln");
        let _la = sys_exec(vec!["/bin/ln", "-s", el_b, el_a], "");
        let _lb = sys_exec(vec!["/bin/ln", "-s", el_a, el_b], "");
        let mkf = sys_exec(vec!["/usr/bin/mkfifo", ff], "");
        let fs_ok = if al_truthy(&(xar_try_regular_file_p(pyf))) {
            (
                (!al_truthy(&(xar_try_regular_file_p(el_a)))) &&
                (
                    (!al_truthy(&(xar_try_regular_file_p("/dev/null")))) &&
                    ((!(head(mkf) == 0)) || (!al_truthy(&(xar_try_regular_file_p(ff)))))
                )
            )
        } else {
            None
        };
        let ok = if al_truthy(&(rs_ok)) {
            if al_truthy(&(py_ok)) {
                if al_truthy(&(js_ok)) {
                    if al_truthy(&(cpp_ok)) {
                        if al_truthy(&(other_ok)) {
                            (if al_truthy(&(py_syn)) { (if al_truthy(&(js_syn)) { fs_ok } else { None }) } else { None })
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        sys_exec(vec!["/bin/rm", "-f", "--", el_a, el_b, ff], "");
        xar_safe_unlink(pyf);
        xar_safe_unlink(jsf);
        xar_st_report(
            "render-esc-inject",
            ok,
            if al_truthy(&(ok)) {
                "FFI/JSDoc/comment injection, bidi, trigraph, C++ splice & ELOOP/FIFO guards ok"
            } else {
                concat("rs=", xar_st_m_tf(rs_ok), " py=", xar_st_m_tf(py_ok), " js=", xar_st_m_tf(js_ok), " cpp=", xar_st_m_tf(cpp_ok), " other=", xar_st_m_tf(other_ok), " pysyn=", xar_st_m_tf(py_syn), " jssyn=", xar_st_m_tf(js_syn), " fs=", xar_st_m_tf(fs_ok))
            }
        )
    }
}

/// Render every malformed/dotted AST probe across `langs` under `xa-try`, returning `""` on full pass or the first failure label.
// local
// !caps: (!try)
fn xar_st_malformed_loop(cases: Val, langs: Val) -> Val {
    if cases.is_none() {
        ""
    } else {
        let c = head(cases);
        let cname = head(c);
        let src = tail(c);
        let pres = xar_parse_lisp(src);
        if head(pres).is_none() {
            concat(cname, ": parse failed")
        } else {
            let fail = xar_st_malformed_langs(cname, src, tail(pres), langs);
            if (fail.len() > 0) {
                fail
            } else {
                xar_st_malformed_loop(tail(cases), langs)
            }
        }
    }
}

/// Render one malformed/dotted probe across all target languages and return `""` when none crash or stack-overflow.
// local
// !caps: (!try)
fn xar_st_malformed_langs(cname: String, src: String, forms: Val, langs: Val) -> Val {
    if langs.is_none() {
        ""
    } else {
        let lang = head(langs);
        let tr = xa_try(
            (|| {
                if (lang == "compact") {
                    xar_render_compact_src(src, forms, HashMap::new())
                } else {
                    xar_render_program_src(src, forms, lang, None)
                }
            })
        );
        if (vecp(tr) && al_eq(al_at(tr, 0), sym("ok"))) {
            xar_st_malformed_langs(cname, src, forms, tail(langs))
        } else {
            concat(cname, "[", lang, "]: ", (if vecp(tr) { al_at(tr, 1) } else { tr }).to_string())
        }
    }
}

/// Verify rendering `src` fails with an error message containing `want` (not a raw host exception) across every target in `langs`.
// local
// !caps: !try
fn xar_st_clean_err_all(src: String, langs: XarStrlist, want: String) -> bool {
    let pres = xar_parse_lisp(src);
    if head(pres).is_none() {
        None
    } else {
        xar_st_clean_err_loop(src, tail(pres), langs, want)
    }
}

/// Tail-recursive helper checking clean error message substring across `langs`.
// local
// !caps: !try
fn xar_st_clean_err_loop(src: String, forms: Val, langs: XarStrlist, want: String) -> bool {
    if langs.is_none() {
        true
    } else {
        let r = xa_try(
            (|| {
                xar_render_program_src(src, forms, head(langs), None)
            })
        );
        if (vecp(r) &&
            (!(al_eq(al_at(r, 0), sym("ok")))) &&
            al_truthy(&(xar_str_contains_p((al_at(r, 1)).to_string(), want)))) {
            xar_st_clean_err_loop(src, forms, tail(langs), want)
        } else {
            None
        }
    }
}

/// Verify `--annotate` succeeds and preserves `needle` across every target language in `langs`.
// local
// !caps: !try
fn xar_st_ann_all_ok(src: String, forms: Val, langs: XarStrlist, needle: String) -> bool {
    if langs.is_none() {
        true
    } else {
        let l = head(langs);
        let r = xa_try(
            (|| {
                if (l == "compact") {
                    let (o, _d, _s, _e, _ln) = xar_render_compact_src(src, forms, map_put(HashMap::new(), "annotate", true));
                    o
                } else {
                    let (o, _d, _s, _e, _ln) = xar_render_program_src(src, forms, l, true);
                    o
                }
            })
        );
        if (al_eq(al_at(r, 0), sym("ok")) && al_truthy(&(xar_str_contains_p(al_at(r, 1), needle)))) {
            xar_st_ann_all_ok(src, forms, tail(langs), needle)
        } else {
            None
        }
    }
}

/// Verify malformed short forms and dotted AST lists never trigger stack overflow, Expected pair, or Runtime type error
/// in any of the 10 renderer targets (`py`, `js`, `ts`, `rust`, `go`, `erl`, `cpp`, `swift`, `kotlin`, `compact`).
/// Repeat a string chunk N times tail-recursively for wide-AST self-test fixtures.
// local
fn xar_st_rep_str(chunk: String, n: i64, acc: XarStrlist) -> String {
    if (n <= 0) {
        bytes_concat(acc)
    } else {
        xar_st_rep_str(chunk, al_wrap((n - 1)), cons(chunk, acc))
    }
}

/// Verify Erlang renderer handles wide flat cond/and/or forms (2500 arms) in O(1) stack without overflow.
// local
// !caps: !try
fn xar_st_erl_wide_ok() -> bool {
    let cs = concat("(def wc (x) (cond ", xar_st_rep_str("((= x 1) 1) ", 2500, None), "(t 0)))\n");
    let as_ = concat("(def wa (x) (and ", xar_st_rep_str("x ", 2500, None), "))\n");
    let os = concat("(def wo (x) (or ", xar_st_rep_str("x ", 2500, None), "))\n");
    let rc = xa_try(
        (|| {
            xar_st_m_rs(cs, tail(xar_parse_lisp(cs)), "erl", None)
        })
    );
    let ra = xa_try(
        (|| {
            xar_st_m_rs(as_, tail(xar_parse_lisp(as_)), "erl", None)
        })
    );
    let ro = xa_try(
        (|| {
            xar_st_m_rs(os, tail(xar_parse_lisp(os)), "erl", None)
        })
    );
    if al_eq(al_at(rc, 0), sym("ok")) {
        if al_truthy(&(xar_str_contains_p(al_at(rc, 1), "wc(X) ->"))) {
            if al_eq(al_at(ra, 0), sym("ok")) {
                if al_truthy(&(xar_str_contains_p(al_at(ra, 1), "wa(X) ->"))) {
                    if al_eq(al_at(ro, 0), sym("ok")) {
                        xar_str_contains_p(al_at(ro, 1), "wo(X) ->")
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Build an N-deep nested `(lambda (a) ...)` fixture tail-recursively.
// local
fn xar_st_nest_lam(n: i64, acc: String) -> String {
    if (n <= 0) {
        concat("(def nl (x) ", acc, ")\n")
    } else {
        xar_st_nest_lam(al_wrap((n - 1)), concat("(lambda (a) ", acc, ")"))
    }
}

/// Build an N-deep expression-position `if`-`else` chain fixture tail-recursively.
// local
fn xar_st_nest_if(n: i64, acc: String) -> String {
    if (n <= 0) {
        concat("(def ni (x) (+ 1 ", acc, "))\n")
    } else {
        xar_st_nest_if(al_wrap((n - 1)), concat("(if (= x 1) 1 ", acc, ")"))
    }
}

/// Build a wide N-arm expression-position `match` fixture tail-recursively.
// local
fn xar_st_wide_match_arms(i: i64, n: i64, acc: XarStrlist) -> String {
    if (i >= n) {
        bytes_concat(reverse(acc))
    } else {
        xar_st_wide_match_arms(al_wrap((i + 1)), n, cons(concat("(", i.to_string(), " ", i.to_string(), ") "), acc))
    }
}

/// Check that wide `and` and `or` sources render cleanly for every language in LANGS.
// local
// !caps: !try
fn xar_st_wide_ao_ok(langs: XarStrlist, as_: String, af: Val, os: String, of: Val) -> bool {
    if langs.is_none() {
        true
    } else {
        let l = head(langs);
        let ra = xa_try(
            (|| {
                xar_st_m_rs(as_, af, l, None)
            })
        );
        let ro = xa_try(
            (|| {
                xar_st_m_rs(os, of, l, None)
            })
        );
        if (al_eq(al_at(ra, 0), sym("ok")) && al_eq(al_at(ro, 0), sym("ok"))) {
            xar_st_wide_ao_ok(tail(langs), as_, af, os, of)
        } else {
            None
        }
    }
}

/// Check that deep expression-mode `if` chains render cleanly for every language in LANGS.
// local
// !caps: !try
fn xar_st_wide_if_ok(langs: XarStrlist, is: String, ifm: Val) -> bool {
    if langs.is_none() {
        true
    } else {
        let r = xa_try(
            (|| {
                xar_st_m_rs(is, ifm, head(langs), None)
            })
        );
        if al_eq(al_at(r, 0), sym("ok")) {
            xar_st_wide_if_ok(tail(langs), is, ifm)
        } else {
            None
        }
    }
}

/// Verify non-Erlang renderers handle deep lambdas (Swift/Kotlin O(N) vs O(2^N)), wide and/or/let*/match,
/// deep expr-mode if-chains in O(1) stack / O(N) time, and C++20 used `_` parameter naming.
// local
// !caps: !try
fn xar_st_wide_deep_ok() -> bool {
    let ls = xar_st_nest_lam(100, "x");
    let lf = tail(xar_parse_lisp(ls));
    let rsw = xa_try(
        (|| {
            xar_st_m_rs(ls, lf, "swift", None)
        })
    );
    let rkt = xa_try(
        (|| {
            xar_st_m_rs(ls, lf, "kotlin", None)
        })
    );
    let as_ = concat("(def wa (x) (and ", xar_st_rep_str("x ", 2000, None), "))\n");
    let af = tail(xar_parse_lisp(as_));
    let os = concat("(def wo (x) (or ", xar_st_rep_str("x ", 2000, None), "))\n");
    let of = tail(xar_parse_lisp(os));
    let is = xar_st_nest_if(800, "0");
    let ifm = tail(xar_parse_lisp(is));
    let lts = concat("(def wl (x) (+ 1 (let* (", xar_st_rep_str("(v x) ", 2000, None), ") v)))\n");
    let ms = concat("(def wm (x) (+ 1 (match x ", xar_st_wide_match_arms(0, 2000, None), "(_ 0))))\n");
    let us = "(def f (_) (+ _ 1))\n";
    let ru = xa_try(
        (|| {
            xar_st_m_rs(us, tail(xar_parse_lisp(us)), "cpp", None)
        })
    );
    let rlt = xa_try(
        (|| {
            xar_st_m_rs(lts, tail(xar_parse_lisp(lts)), "py", None)
        })
    );
    let rm = xa_try(
        (|| {
            xar_st_m_rs(ms, tail(xar_parse_lisp(ms)), "py", None)
        })
    );
    let ao_ok = xar_st_wide_ao_ok(vec!["py", "js", "ts", "rust", "go", "cpp"], as_, af, os, of);
    let if_ok = xar_st_wide_if_ok(vec!["py", "js", "ts", "rust"], is, ifm);
    if al_eq(al_at(rsw, 0), sym("ok")) {
        if al_truthy(&(xar_str_contains_p(al_at(rsw, 1), "func nl("))) {
            if al_eq(al_at(rkt, 0), sym("ok")) {
                if al_truthy(&(xar_str_contains_p(al_at(rkt, 1), "fun nl("))) {
                    if al_truthy(&(ao_ok)) {
                        if al_truthy(&(if_ok)) {
                            if al_eq(al_at(rlt, 0), sym("ok")) {
                                if al_truthy(&(xar_str_contains_p(al_at(rlt, 1), "def wl("))) {
                                    if al_eq(al_at(rm, 0), sym("ok")) {
                                        if al_truthy(&(xar_str_contains_p(al_at(rm, 1), "def wm("))) {
                                            if al_eq(al_at(ru, 0), sym("ok")) {
                                                xar_str_contains_p(al_at(ru, 1), "f(auto _)")
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

// !caps: (!io !try)
pub fn xar_st_render_malformed() -> Val {
    let langs = vec!["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin", "compact"];
    let cases = vec![
        cons("let-empty", "(def f () (let))\n"),
        cons("bind-1", "(def f () (bind (a)))\n"),
        cons("match-empty", "(def f () (match))\n"),
        cons("setq-1", "(def f (x) (setq x))\n"),
        cons("while-empty", "(def f () (while))\n"),
        cons("data-num", "(data D 123)\n"),
        cons("def-bad-ps", "(def f 1 2)\n"),
        cons("dot-top", "(1 . 2)\n"),
        cons("dot-cond", "(def f () (cond (t . 1)))\n"),
        cons("dot-match", "(def f (x) (match x (1 . 2)))\n"),
        cons("dot-struct", "(struct S (a . i64))\n"),
        cons("dot-data", "(data D (A (x i64)) . b)\n"),
        cons("dot-mod", "(module M (def f () 1) . 2)\n"),
        cons("dot-import", "(import a . b)\n"),
        cons("dot-type", "(type T (a . b))\n"),
        cons("dot-call", "(def f (x) (+ 1 . x))\n"),
        cons("dot-while", "(def f () (while t . 1))\n"),
        cons("dot-progn", "(def f () (progn 1 . 2))\n"),
        cons("dot-match-tail", "(def f (x) (match x (1 2) . 3))\n"),
        cons("dot-match-pat", "(def f (x) (match x ((Some . a) 1)))\n"),
        cons("dot-match-or", "(def f (x) (match x ((or 1 . 2) 3)))\n"),
        cons("dot-match-vec", "(def f (x) (match x ((vec a . b) 1)))\n"),
        cons("dot-if-match", "(def f (x) (if-match (Some . a) x 1 0))\n"),
        cons("dot-cond-tail", "(def f (x) (cond ((= x 1) 2) . 3))\n"),
        cons("dot-case-tail", "(def f (x) (case x (1 2) . 3))\n"),
        cons("dot-and", "(def f (x) (and x . 1))\n"),
        cons("dot-or", "(def f (x) (or x . 1))\n"),
        cons("dot-recv-match", "(def f () (recv-match (1 2) . 3))\n"),
        cons("dot-req", "(def f (x) (requires (= x 1) . 2) x)\n"),
        cons("dot-ens", "(def f (x) (ensures (= result 1) . 2) x)\n"),
        cons("dot-dec", "(def f (x) (decreases x . 2) x)\n"),
        cons("dot-impl-int", "(impl T int (def m (x) x) . 1)\n")
    ];
    let fail = xar_st_malformed_loop(cases, langs);
    let cf1 = vec![sym("def"), string_to_symbol("a b"), None, concat(bytes_byte(1), "hi")];
    let cf2 = vec![sym("def"), string_to_symbol("x)y;1"), None, string_to_symbol("123")];
    let cr1 = try_parse_lisp(xar_fmt_compact_flat(cf1));
    let cr2 = try_parse_lisp(xar_fmt_compact_flat(cf2));
    let dp_ast = xar_compact_params_list_ctx(
        cons(sym("a"), cons(sym("b"), sym("c"))),
        HashMap::new(),
        HashMap::new(),
        None,
        None
    );
    let dp_ok = (
        pairp(dp_ast) &&
        (
            al_eq(head(dp_ast), sym("a")) &&
            (
                pairp(tail(dp_ast)) &&
                (al_eq(head(tail(dp_ast)), sym("b")) && al_eq(tail(tail(dp_ast)), sym("c")))
            )
        )
    );
    let sh_src = concat("(def f ((x (? i64))) -> i64 (if-some (string-append x) (+ string-append 1) 0))\n", "(def g ((x (? str))) -> str (if-some (cat x) (string-append cat \"!\") (string-append \"a\" \"b\")))\n", "(def h ((v any)) -> str (if-match (Some cat) v (string-append cat \"!\") (string-append \"a\" \"b\")))\n", "(def r ((m any)) -> str (match m ((record (:cat)) (string-append cat \"!\")) (_ \"\")))\n", "(def m1 ((a (? i64)) (b (? any))) -> i64 (if-some ((x a) (string-append b)) (string-append x 1) 0))\n", "(def m2 ((a (? any))) -> i64 (if-some (((string-append any) a)) (string-append 1 2) 0))\n", "(def m3 ((m any)) -> i64 (match m ((record (:a :opt string-append)) (string-append 1 2)) (_ 0)))\n", "(def m4 ((m any)) -> i64 (if-match (record (:a :opt string-append (lambda (x y) (+ x y)))) m (string-append 1 2) 0))\n");
    let sh_forms = tail(xar_parse_lisp(sh_src));
    let sh_out = xar_compact_src_rewrite(sh_src, sh_forms);
    let sh_ast_s = {
        let (o, _d, _s, _e, _ln) = xar_render_compact(sh_forms, None, HashMap::new());
        o
    };
    let sh_ok = if al_truthy(&(xar_str_contains_p(sh_out, "(if-some (string-append x)"))) {
        if al_truthy(&(xar_str_contains_p(sh_out, "(if-some (cat x) (string-append cat \"!\") (cat \"a\" \"b\"))"))) {
            if al_truthy(&(xar_str_contains_p(sh_out, "(if-match (Some cat) v (string-append cat \"!\") (cat \"a\" \"b\"))"))) {
                if al_truthy(&(xar_str_contains_p(sh_out, "((record (:cat)) (string-append cat \"!\"))"))) {
                    if al_truthy(&(xar_str_contains_p(sh_out, "(if-some ((x a) (string-append b)) (string-append x 1) 0)"))) {
                        if al_truthy(&(xar_str_contains_p(sh_out, "(if-some (((string-append any) a)) (string-append 1 2) 0)"))) {
                            if al_truthy(&(xar_str_contains_p(sh_out, "((record (:a :opt string-append)) (string-append 1 2))"))) {
                                if al_truthy(&(xar_str_contains_p(
                                        sh_out,
                                        "(if-match (record (:a :opt string-append (lambda (x y) (+ x y)))) m (string-append 1 2) 0)"
                                    ))) {
                                    if al_truthy(&(xar_str_contains_p(sh_ast_s, "(string-append b)"))) {
                                        if al_truthy(&(xar_str_contains_p(sh_ast_s, "(string-append x 1)"))) {
                                            xar_str_contains_p(sh_ast_s, "(string-append 1 2)")
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let ann_src = "(def dq () (list '(1 2 . 3) `(1 ,(+ 2 3) . 6)))\n";
    let ann_forms = tail(xar_parse_lisp(ann_src));
    let ann_ok = xar_st_ann_all_ok(ann_src, ann_forms, langs, "(1 2 . 3)");
    let vc_src = "(def vc ((a i64) (b i64) (c i64)) -> bool (and (< a b c) (= a b c)))\n";
    let vc_forms = tail(xar_parse_lisp(vc_src));
    let vc_ok = if al_truthy(&(xar_has_all(
            xar_st_m_rs(vc_src, vc_forms, "rust", None),
            "((a < b) && (b < c))",
            "((a == b) && (b == c))"
        ))) {
        if al_truthy(&(xar_has_all(
                xar_st_m_rs(vc_src, vc_forms, "js", None),
                "((a < b) && (b < c))",
                "((a === b) && (b === c))"
            ))) {
            xar_has_all(
                xar_st_m_rs(vc_src, vc_forms, "ts", None),
                "((a < b) && (b < c))",
                "((a === b) && (b === c))"
            )
        } else {
            None
        }
    } else {
        None
    };
    let bd_src = concat("(def bd () -> str \"a", bytes_byte(226), bytes_byte(128), bytes_byte(174), "b", bytes_byte(226), bytes_byte(129), bytes_byte(166), "c", bytes_byte(216), bytes_byte(156), "d\")\n");
    let bd_forms = tail(xar_parse_lisp(bd_src));
    let bd_ok = if al_truthy(&(xar_has_all(xar_st_m_rs(bd_src, bd_forms, "rust", None), "\\u{202e}", "\\u{2066}", "\\u{061c}"))) {
        if al_truthy(&(xar_has_all(xar_st_m_rs(bd_src, bd_forms, "py", None), "\\u202e", "\\u2066", "\\u061c"))) {
            xar_has_all(xar_st_m_rs(bd_src, bd_forms, "js", None), "\\u202e", "\\u2066", "\\u061c")
        } else {
            None
        }
    } else {
        None
    };
    let sw_u_src = "(type U (or i64 (? str)))\n";
    let sw_u_ok = xar_str_contains_p(
        xar_st_m_rs(sw_u_src, tail(xar_parse_lisp(sw_u_src)), "swift", None),
        "typealias U = Any?"
    );
    let rec_dot_ok = xar_st_clean_err_all("(def f (x) (match x ((record (:a 1) . 2) 3)))\n", vec!["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"], "Match error:");
    let rec_fld_ok = xar_st_clean_err_all("(def f (x) (match x ((record (:a . 1)) 3)))\n", vec!["py", "js", "ts", "rust", "go", "erl", "cpp", "swift", "kotlin"], "Match error:");
    let erl_wide_ok = xar_st_erl_wide_ok();
    let wd_ok = xar_st_wide_deep_ok();
    let tr_st_ok = xar_st_slash_trait_and_strip_ok();
    let cmp_ok = if al_eq(al_at(cr1, 0), sym("ok")) {
        if (head(al_at(cr1, 1)) == cf1) {
            if al_eq(al_at(cr2, 0), sym("ok")) {
                if (head(al_at(cr2, 1)) == cf2) {
                    if al_truthy(&(dp_ok)) {
                        if al_truthy(&(sh_ok)) {
                            if al_truthy(&(ann_ok)) {
                                if al_truthy(&(vc_ok)) {
                                    if al_truthy(&(bd_ok)) {
                                        if al_truthy(&(sw_u_ok)) {
                                            if al_truthy(&(rec_dot_ok)) {
                                                if al_truthy(&(rec_fld_ok)) {
                                                    if al_truthy(&(erl_wide_ok)) {
                                                        (if al_truthy(&(wd_ok)) { tr_st_ok } else { None })
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let ok = (if (fail.len() == 0) { cmp_ok } else { None });
    xar_st_report(
        "render-malformed",
        ok,
        (if al_truthy(&(ok)) { "malformed, dotted & compact bar-sym/ctrl-str round-trip clean across all 10 targets" } else { (if (fail.len() > 0) { fail } else { "compact flat bar-symbol or ctrl-char string round-trip mismatch" }) })
    )
}

/// Build a D-deep nested form `open...open + leaf + close...close` in O(D) for deep-nesting renderer tests.
// local
fn xar_st_nest_src(open: String, d: i64, leaf: String, close: String, pfxs: XarStrlist, sfxs: XarStrlist) -> String {
    if (d <= 0) {
        bytes_concat(xar_chain_rev_append(pfxs, cons(leaf, sfxs)))
    } else {
        xar_st_nest_src(open, al_wrap((d - 1)), leaf, close, cons(open, pfxs), cons(close, sfxs))
    }
}

/// Render SRC across every language in LANGS and verify each succeeds cleanly with non-empty output.
// local
fn xar_st_deep_all_langs_ok(src: String, forms: Val, langs: XarStrlist) -> bool {
    if langs.is_none() {
        true
    } else {
        let out = xar_st_m_rs(src, forms, head(langs), None);
        if stringp(out) {
            (if (out.len() > 0) { xar_st_deep_all_langs_ok(src, forms, tail(langs)) } else { None })
        } else {
            None
        }
    }
}

/// Verify 4000-deep then-nested `if` and 1500-deep nested `cond` render in O(1) stack & O(N) time across all 9 backends.
// local
fn xar_st_deep_ifcond_ok() -> bool {
    let langs = vec!["py", "js", "ts", "rust", "go", "cpp", "swift", "kotlin", "erl"];
    let s_if = concat("(def f (x) ", xar_st_nest_src("(if x ", 4000, "1", " 0)", None, None), ")\n");
    let s_cd = concat("(def f (x) ", xar_st_nest_src("(cond (x ", 1500, "1", ") (t 0))", None, None), ")\n");
    let s_qt = concat("(def f () ", xar_st_nest_src("'", 2000, "x", "", None, None), ")\n");
    let s_vc = concat("(def f () ", xar_st_nest_src("#(", 4000, "1", ")", None, None), ")\n");
    let s_cs = concat("(def f () ", xar_st_nest_src("(cons 1 ", 2000, "nil", ")", None, None), ")\n");
    let s_an = concat("(def f (x) ", xar_st_nest_src("(and x ", 1200, "x", ")", None, None), ")\n");
    let s_or = concat("(def f (x) ", xar_st_nest_src("(or x ", 1200, "x", ")", None, None), ")\n");
    let p_if = xar_parse_lisp(s_if);
    let p_cd = xar_parse_lisp(s_cd);
    let p_qt = xar_parse_lisp(s_qt);
    let p_vc = xar_parse_lisp(s_vc);
    let p_cs = xar_parse_lisp(s_cs);
    let p_an = xar_parse_lisp(s_an);
    let p_or = xar_parse_lisp(s_or);
    if al_truthy(&(head(p_if))) {
        if al_truthy(&(head(p_cd))) {
            if al_truthy(&(head(p_qt))) {
                if al_truthy(&(head(p_vc))) {
                    if al_truthy(&(head(p_cs))) {
                        if al_truthy(&(head(p_an))) {
                            if al_truthy(&(head(p_or))) {
                                if al_truthy(&(xar_st_deep_all_langs_ok(s_if, tail(p_if), langs))) {
                                    if al_truthy(&(xar_st_deep_all_langs_ok(s_cd, tail(p_cd), langs))) {
                                        if al_truthy(&(xar_st_deep_all_langs_ok(s_qt, tail(p_qt), langs))) {
                                            if al_truthy(&(xar_st_deep_all_langs_ok(s_vc, tail(p_vc), langs))) {
                                                if al_truthy(&(xar_st_deep_all_langs_ok(s_cs, tail(p_cs), langs))) {
                                                    if al_truthy(&(xar_st_deep_all_langs_ok(s_an, tail(p_an), langs))) {
                                                        xar_st_deep_all_langs_ok(s_or, tail(p_or), langs)
                                                    } else {
                                                        None
                                                    }
                                                } else {
                                                    None
                                                }
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Verify slash-containing trait/method names render cleanly across Py/TS/Rust/Go/C++20 and `xar-strip-blk-cmts` handles edge cases in O(N).
// local
fn xar_st_slash_trait_and_strip_ok() -> bool {
    let src = concat("(module m\n", "  (export |S*/a| |f*/1|)\n", "  (trait (|S*/a| a) (|f*/1| ((x a)) -> i64))\n", "  (struct |B*/a| (|v| i64))\n", "  (impl (|S*/a| |B*/a|) (def |f*/1| ((x |B*/a|)) -> i64 (|B*/a-v| x))))\n", "(trait (|Top*/Tr| a) (|top*/m| ((x a)) -> i64))\n", "(struct |Box*/S| (|val| i64))\n", "(impl (|Top*/Tr| |Box*/S|) (def |top*/m| ((x |Box*/S|)) -> i64 (|Box*/S-val| x)))\n");
    let forms = tail(xar_parse_lisp(src));
    let py = xar_st_m_rs(src, forms, "py", None);
    let ts = xar_st_m_rs(src, forms, "ts", None);
    let rs = xar_st_m_rs(src, forms, "rust", None);
    let go = xar_st_m_rs(src, forms, "go", None);
    let cpp = xar_st_m_rs(src, forms, "cpp", None);
    let st_ok = (
        (xar_strip_blk_cmts("a  /* c1 */  /* c2 */  d") == "a  d") &&
        (
            (xar_strip_blk_cmts("  /* c1 */  b  /* c2 */  d") == "b  d") &&
            (
                (xar_strip_blk_cmts("  /* c1 */  b") == "  b") &&
                (xar_strip_blk_cmts("a /* unclosed") == "a /* unclosed")
            )
        )
    );
    if al_truthy(&(st_ok)) {
        if al_truthy(&(xar_st_deep_ifcond_ok())) {
            if al_truthy(&(xar_has_all(py, "class M__SStarDivA[A](Protocol):", "class TopStarDivTr[A](Protocol):"))) {
                if al_truthy(&(xar_has_all(
                        ts,
                        "export interface SStarDivA<A = unknown> {",
                        "export interface TopStarDivTr<A = unknown> {"
                    ))) {
                    if (!(al_truthy(&(xar_str_contains_p(ts, "sStar.A"))))) {
                        if (!(al_truthy(&(xar_str_contains_p(ts, "topStar.TopStarDivTr"))))) {
                            if al_truthy(&(xar_has_all(rs, "pub trait SStarDivA {", "pub trait TopStarDivTr {"))) {
                                if (!(al_truthy(&(xar_str_contains_p(rs, "crate::s_star_::"))))) {
                                    if (!(al_truthy(&(xar_str_contains_p(rs, "crate::top_star_::"))))) {
                                        if al_truthy(&(xar_has_all(go, "type M__SStarDivA[A any] interface {", "type TopStarDivTr[A any] interface {"))) {
                                            if al_truthy(&(xar_has_all(
                                                    cpp,
                                                    "struct BStarDivA;",
                                                    "concept SStarDivA =",
                                                    "struct BoxStarDivS;",
                                                    "concept TopStarDivTr ="
                                                ))) {
                                                (
                                                    (!(al_truthy(&(xar_str_contains_p(cpp, "s_star_::"))))) &&
                                                    (!(al_truthy(&(xar_str_contains_p(cpp, "top_star_::")))))
                                                )
                                            } else {
                                                None
                                            }
                                        } else {
                                            None
                                        }
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Alien source exercising every Wave-T9B typing form: effect-parameterized `struct`/`data`/`type`
/// declarations and their `!io` applications, plus all six length-indexed vector annotations.
pub fn xar_st_t9b_src() -> Val {
    concat("(struct (Router !e) (id i64))\n", "(struct (Route v w !e) (k v) (val w))\n", "(data (Res a !e) (Ok (v a)) (Err (m str)))\n", "(type RouterIo (Router !io))\n", "(type RouterPure (Router ()))\n", "(type RouteIo (Route str i64 !io))\n", "(type RouteFs (Route str i64 (!io !fs)))\n", "(type ResIo (Res i64 !io))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(type Mask (u8-vec 8))\n", "(type Counts (i64-vec 5))\n", "(type Mixf (f32-vec 6))\n", "(type Idx (i32-vec 7))\n", "(type Grid (vec (vec i64 2) 3))\n", "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n", "(def t9b-router-id ((r (Router !io))) -> i64 (Router-id r))\n", "(def t9b-route-key ((r (Route str i64 !io))) -> str (Route-k r))\n", "(def t9b-board-cells ((b Board)) -> (f64-vec 4) (Board-cells b))\n", "(def t9b-tag-count ((ts (vec str 3))) -> i64 (len ts))\n", "(def t9b-cells-len ((cs (f64-vec 4))) -> i64 (len cs))\n", "(def t9b-mask-len ((m (u8-vec 8))) -> i64 (len m))\n", "(def t9b-grid-rows ((g (vec (vec i64 2) 3))) -> i64 (len g))\n", "(def t9b-demo () -> i64\n", "  (+ (+ (t9b-tag-count (vec \"a\" \"b\" \"c\")) (t9b-cells-len (vec 1.0 2.0 3.0 4.0)))\n", "     (t9b-mask-len (vec 1 2 3 4 5 6 7 8))))\n")
}

