// [Alien pure view (rust) | 136 fns, 0 structs | 68 effectful]
// effects: sys-exec=29, spawn=1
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Phase 18A: verify generic `data`/`struct` parity and 5 static type-parameter/unification error rejections.
// !caps: (!io !fs !exec)
pub fn xat_check_p17a(cli_bin: Val, comp: Val, td: Val) -> Val {
    xat_bind_err(
        ep(gc),
        xat_p14_check_parity(
            comp,
            td,
            "p17a_gen",
            xat_p17a_src(),
            "p17a-run",
            "(0 42 -1 3 7 \"hi\")",
            true,
            "Phase17A-generics"
        ),
        xat_check_cli_rejects_loop(
            cli_bin,
            comp,
            td,
            vec![
                vec![
                    "p17a_rej_arity",
                    "(data (Option a) (None) (Some (val a)))\n(def f ((x (Option i64 str))) 1)\n",
                    None,
                    vec!["Type error", "expects 1 type argument"],
                    "Phase17A-rej-arity"
                ],
                vec![
                    "p17a_rej_unify",
                    "(data (Option a) (None) (Some (val a)))\n(def f () -> (Option i64) (Some \"hi\"))\n",
                    None,
                    vec!["Type error", "expected"],
                    "Phase17A-rej-unify"
                ],
                vec![
                    "p17a_rej_duptp",
                    "(data (Dup a a) (Mk (x a)))\n",
                    None,
                    vec!["Type error", "duplicate type parameter"],
                    "Phase17A-rej-dup-tparam"
                ],
                vec![
                    "p17a_rej_primtp",
                    "(struct (Bad i64) (x i64))\n",
                    None,
                    vec!["Type error", "invalid type parameter"],
                    "Phase17A-rej-prim-tparam"
                ],
                vec![
                    "p17a_rej_unann_helper",
                    "(data (Option a) (None) (Some (val a)))\n(def mk () (Some \"bad\"))\n(def take-o ((x (Option i64))) -> i64 1)\n(def main () (take-o (mk)))\n",
                    None,
                    vec!["Type error"],
                    "Phase17A-rej-unann-helper"
                ]
            ]
        )
    )
}

/// Check whether a usable `lean` binary is present on the host.
// !caps: !exec
pub fn xat_has_lean_p() -> Val {
    (!(xat_lean_path() == ""))
}

/// Phase 18B: verify inline parameter/return refinements at -O1/-O2/`--check-contracts` and (when Lean is installed) 8 `--verify` proof checks.
// !caps: (!io !fs !exec)
pub fn xat_check_p17b(cli_bin: Val, comp: Val, td: Val) -> Val {
    let b_o1 = xat_path_join(td, "p17b_o1_elf");
    let b_o2 = xat_path_join(td, "p17b_o2_elf");
    let b_chk = xat_path_join(td, "p17b_chk_elf");
    let b_chk1 = xat_path_join(td, "p17b_chk1_elf");
    let lp_vok = xat_put_file(
        td,
        "p17b_v_inline_ok.aln",
        "(def pos-inc ((x i64 (>= x 0))) -> (i64 (> result 0)) (+ x 1))\n"
    );
    let lp_vbad_ret = xat_put_file(
        td,
        "p17b_v_inline_bad.aln",
        "(def bad-inc ((x i64 (>= x 0))) -> (i64 (> result 100)) (+ x 1))\n"
    );
    let lp_vbad_i32 = xat_put_file(
        td,
        "p17b_v_bad_i32.aln",
        "(def bad-i32 ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))\n"
    );
    let lp_vbad_u8f = xat_put_file(
        td,
        "p17b_v_bad_u8f.aln",
        "(def bad-u8f ((v u8-vec)) -> i64 (ensures (>= result -1)) (u8-vec-find v 1 999))\n"
    );
    let lp_vbad_bm = xat_put_file(
        td,
        "p17b_v_bad_bm.aln",
        "(def bad-bm ((b bool) (x i64)) -> bool (ensures (= result nil)) (match b (t :when (> x 0) t) (nil :when (> x 0) nil)))\n"
    );
    let lp_vbad_parlet = xat_put_file(
        td,
        "p17b_v_parlet.aln",
        "(def bad-parlet ((v i32-vec) (w i32-vec) (n i64)) -> i64 (requires (= (i32-vec-len v) n) (> n 0)) (ensures (= result 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))\n"
    );
    let lp_vbad_ort = xat_put_file(
        td,
        "p17b_v_ort.aln",
        "(data OptR2 (NoneR2) (SomeR2 (v i64)))\n(def bad-ort ((x OptR2)) -> i64 (ensures (= result 1)) (match x ((or NoneR2 t) 1)))\n"
    );
    let lp_vbad_io = xat_put_file(td, "p17b_v_io_skip.aln", "(def u-skip (x) (ensures (> result 0)) (+ x 1))\n");
    let lp_vbad_json2 = xat_put_file(
        td,
        "p17b_v_json2.aln",
        "(def ok-first ((x i64 (>= x 0))) -> (i64 (>= result 0)) x)\n(def bad-second ((x i64 (>= x 0))) -> (i64 (> result 0)) x)\n"
    );
    let lp = xat_put_file(
        td,
        "p17b_ref.aln",
        string_join(
            vec![
                "(struct p17pt (x i64))",
                "(def p17-safe-at ((v vec) (i i64 (and (>= i 0) (< i (vec-len v))))) -> (i64 (>= result 0))",
                "  (vec-ref v i))",
                "(def p17-clamp ((x i64 (>= x 0))) -> (i64 (>= result 10))",
                "  (if (< x 100) x 100))",
                "(def p17-mkpt ((x i64)) -> (p17pt (> (p17pt-x result) 0))",
                "  (make-p17pt x))",
                "(def p17-nonempty ((x i64)) -> (list (pairp result))",
                "  (if (> x 0) (list x) nil))",
                "(def p17-patch-u8 ((buf !u8-vec) (idx i64) (b i64)) -> i64",
                "  (requires (and (>= idx 0) (< idx (u8-vec-len buf)) (>= b 0) (<= b 255)))",
                "  (ensures (= result (u8-vec-len buf)))",
                "  (u8-vec-len (u8-vec-set buf idx b)))",
                "(def p17-bump-u ((v !i64-vec)) -> !i64-vec",
                "  (requires (> (i64-vec-len v) 0))",
                "  (ensures (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1)))",
                "  (i64-vec-set v 0 (+ (i64-vec-ref v 0) 1)))",
                "(def p17-bump-u-guard ((v !i64-vec)) -> !i64-vec",
                "  (ensures (or (<= (i64-vec-len v) 0) (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1))))",
                "  (if (<= (i64-vec-len v) 0) v (i64-vec-set v 0 (+ (i64-vec-ref v 0) 1))))",
                "(def p17-bump-u-buggy ((v !i64-vec)) -> !i64-vec",
                "  (requires (> (i64-vec-len v) 0))",
                "  (ensures (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1)))",
                "  (i64-vec-set v 0 (+ (i64-vec-ref v 0) 2)))",
                "(def p17b-ok () (list (p17-safe-at (vec 10 20 30) 1) (p17-clamp 25) (p17pt-x (p17-mkpt 9)) (p17-nonempty 4)))",
                "(def p17b-uniq-ok () (let* ((n (p17-patch-u8 (u8-vec-from-list '(10 20 30)) 1 99)) ((v1 !i64-vec) (p17-bump-u (i64-vec-make 4 10))) ((v2 !i64-vec) (p17-bump-u-guard (i64-vec-make 0 0))) ((v3 !i64-vec) (p17-bump-u-guard (i64-vec-make 2 20)))) (list n (i64-vec-ref v1 0) (i64-vec-len v2) (i64-vec-ref v3 0))))",
                "(def p17b-bad-param () (p17-safe-at (vec 10 20) 5))",
                "(def p17b-bad-ret () (p17-clamp 5))",
                "(def p17b-bad-mkpt () (p17-mkpt -1))",
                "(def p17b-bad-nonempty () (p17-nonempty 0))",
                "(def p17b-bad-uniq-ens () (i64-vec-ref (p17-bump-u-buggy (i64-vec-make 4 10)) 0))"
            ],
            "\n"
        )
    );
    let lp_badv = xat_put_file(
        td,
        "p17b_bad_verify.aln",
        "(def p17b-badv ((x i64)) -> i64 !io\n  (ensures (> result 0))\n  0)\n"
    );
    al_or(
        xat_checks(
            _ok(
                cli_bin("--compiler", comp, "--file", lp, "-O1", "--bin", b_o1),
                "Built"(),
                "Phase17B build -O1"
            ),
            _ok(
                cli_bin("--compiler", comp, "--file", lp, "-O2", "--bin", b_o2),
                "Built"(),
                "Phase17B build -O2"
            ),
            _ok(
                cli_bin("--compiler", comp, "--file", lp, "-O1", "--check-contracts", "--bin", b_chk1),
                "Built"(),
                "Phase17B build -O1 --check-contracts"
            ),
            _ok(
                cli_bin("--compiler", comp, "--file", lp, "-O2", "--check-contracts", "--bin", b_chk),
                "Built"(),
                "Phase17B build -O2 --check-contracts"
            ),
            _fail(
                cli_bin("--compiler", comp, "--file", lp_badv, "--verify"),
                "error"(),
                "Phase17B --verify !io+ensures fail-closed"
            )
        ),
        || {
            let e_rt = xat_checks(
                xat_call_ok(b_o1, "p17b-ok", "(20 25 9 (4))", "Phase17B valid -O1"),
                xat_call_ok(b_o2, "p17b-ok", "(20 25 9 (4))", "Phase17B valid -O2"),
                xat_call_ok(b_chk, "p17b-ok", "(20 25 9 (4))", "Phase17B valid --check-contracts"),
                xat_call_ok(b_chk1, "p17b-uniq-ok", "(3 11 0 21)", "Phase17B unique+ensures -O1 --check-contracts"),
                xat_call_ok(b_chk, "p17b-uniq-ok", "(3 11 0 21)", "Phase17B unique+ensures -O2 --check-contracts"),
                _fail(
                    b_chk1("--call", "p17b-bad-uniq-ens"),
                    ("Contract violation")("ensures"),
                    "Phase17B unique+ensures -O1 violation trap"
                ),
                _fail(
                    b_chk("--call", "p17b-bad-uniq-ens"),
                    ("Contract violation")("ensures"),
                    "Phase17B unique+ensures -O2 violation trap"
                ),
                xat_call_ok(b_o2, "p17b-bad-ret", "5", "Phase17B unchecked bad-ret"),
                _fail(
                    b_chk("--call", "p17b-bad-param"),
                    ("Contract violation")("requires"),
                    "Phase17B checked param trap"
                ),
                _fail(
                    b_chk("--call", "p17b-bad-ret"),
                    ("Contract violation")("ensures"),
                    "Phase17B checked ret trap"
                ),
                _fail(
                    b_chk("--call", "p17b-bad-mkpt"),
                    ("Contract violation")("ensures"),
                    "Phase17B checked struct ret trap"
                ),
                _fail(
                    b_chk("--call", "p17b-bad-nonempty"),
                    ("Contract violation")("ensures"),
                    "Phase17B checked list ret trap"
                ),
                _fail(
                    b_o1("--call", "p17b-bad-param"),
                    ("Index out of bounds")(),
                    "Phase17B unchecked -O1 retains OOB"
                ),
                _fail(
                    b_o2("--call", "p17b-bad-param"),
                    ("Index out of bounds")(),
                    "Phase17B unchecked -O2 retains OOB"
                )
            );
            if (!e_rt.is_none()) {
                e_rt
            } else if (!((!(al_truthy(&(xat_lean_skip("Phase17B --verify refinement checks (7)", td))))) &&
                (al_truthy(&(xat_stat_exists(xat_path_join(xat_dirname(cli_bin), "alien-lean")))) ||
                    al_truthy(&(xat_stat_exists("build/alien-lean")))))) {
                None
            } else {
                xat_checks(
                    _ok(
                        cli_bin("--verify", "--file", lp_vok, "--json"),
                        "\"ok\":true"(
                            "\"stage\":\"verify\"",
                            "\"contracts\":1,",
                            "\"theorems\":1,",
                            "\"sorry\":0",
                            "\"lean_exit\":0"
                        ),
                        "Phase17B --verify inline-refinement ok"
                    ),
                    _fail_out(
                        cli_bin("--verify", "--file", lp_vbad_ret, "--json"),
                        "\"ok\":false"(),
                        "Phase17B --verify broken inline-refinement fails"
                    ),
                    _fail_out(
                        cli_bin("--verify", "--file", lp_vbad_json2, "--json"),
                        "\"ok\":false"("error: unsolved goals"),
                        "Phase17B --verify --json reports Lean error line after passing theorem"
                    ),
                    _fail_out(
                        cli_bin("--verify", "--file", lp_vbad_i32, "--json"),
                        "\"ok\":false"(),
                        "Phase17B --verify OOB i32-vec-ref fails"
                    ),
                    _fail_out(
                        cli_bin("--verify", "--file", lp_vbad_u8f, "--json"),
                        "\"ok\":false"(),
                        "Phase17B --verify invalid u8-vec-find start fails"
                    ),
                    _fail_out(
                        cli_bin("--verify", "--file", lp_vbad_bm, "--json"),
                        "\"ok\":false"(),
                        "Phase17B --verify guarded non-exhaustive bool match fails"
                    ),
                    _fail_out(
                        cli_bin("--verify", "--file", lp_vbad_parlet, "--json"),
                        "\"ok\":false"(),
                        "Phase17B --verify parallel let v/w fails"
                    ),
                    _fail_out(
                        cli_bin("--verify", "--file", lp_vbad_ort, "--json"),
                        "\"ok\":false"(),
                        "Phase17B --verify or-pattern t fails"
                    ),
                    _fail_out(
                        cli_bin("--verify", "--file", lp_vbad_io, "--json"),
                        "\"ok\":false"("cannot extract contract"),
                        "Phase17B --verify untyped ensures fail-closed"
                    )
                )
            }
        }
    )
}

/// Return the Phase 18C deep-`match` fixture (`:when` guards, `or`/`OR` patterns, nested ADTs, `recv-match` nested `or`, sentinel hygiene).
pub fn xat_p17c_src() -> Val {
    string_join(
        vec![
            "(data p17expr (Lit (v i64)) (Neg (e p17expr)) (Add (l p17expr) (r p17expr)))",
            "(data p17color P17Red P17Blue)",
            "(data p17lr (P17L (v i64)) (P17R (v i64)))",
            "(def- p17-nested-adt (p)",
            "  (match p",
            "    ((cons P17Red x) x)",
            "    (_ 0)))",
            "(def- p17-recv-or-nested () !actors",
            "  (let ((x 99))",
            "    (send (self) (cons 1 (P17R 77)))",
            "    (recv-match",
            "      ((cons 1 (or (P17L x) (P17R x))) x)",
            "      ((:after 100) -1))))",
            "(def- p17-f64-at-gc (v (fv f64-vec) (x f64)) -> f64",
            "  (progn (at v 0) (f64+ x (f64-vec-ref fv 0))))",
            "(def- p17-f64-at-loop ((n i64) v (fv f64-vec) (acc f64)) -> f64",
            "  (if (fx<= n 0) acc (p17-f64-at-loop (fx- n 1) v fv (p17-f64-at-gc v fv acc))))",
            "(def- p17-gmatch (x)",
            "  (match x",
            "    ((list a b) :when (> a b) (fx+ a b))",
            "    ((list a b) :when (fx= a 0) (fx* b 10))",
            "    ((or (list a b) (vec a b)) (fx- b a))",
            "    (_ -1)))",
            "(def- p17-or-upper (x)",
            "  (match x",
            "    ((OR 10 20) 1)",
            "    ((OR (list a b) (vec a b)) (fx+ a b))",
            "    (_ 0)))",
            "(def- p17-eval-e ((e p17expr)) -> i64",
            "  (match e",
            "    ((Lit v) :when (fx< v 0) (fx- 0 v))",
            "    ((Lit v) v)",
            "    ((Neg (Lit v)) :when (fx= v 0) 999)",
            "    ((Neg sub) (fx- 0 (p17-eval-e sub)))",
            "    ((Add (Lit a) (Lit b)) :when (fx= a b) (fx* a 10))",
            "    ((Add l r) (fx+ (p17-eval-e l) (p17-eval-e r)))))",
            "(def- p17-sentinel ((o p17lr)) -> i64",
            "  (match o",
            "    ((P17L v) :when (fx> v 0) (let ((__xm_else_sentinel 41)) (fx+ __xm_else_sentinel 1)))",
            "    ((P17L v) v)",
            "    ((P17R v) v)))",
            "(def p17c-run () !actors",
            "  (let ((f32v (f32-vec-make 2 (f64 \"1.5\")))",
            "        (f64v (f64-vec-from-list (list (f64 \"2.0\") (f64 \"2.0\")))))",
            "    (list (p17-gmatch '(5 2))",
            "          (p17-gmatch '(0 4))",
            "          (p17-gmatch '(2 9))",
            "          (p17-gmatch (vec 3 11))",
            "          (p17-gmatch 'other)",
            "          (p17-eval-e (Lit -7))",
            "          (p17-eval-e (Lit 7))",
            "          (p17-eval-e (Neg (Lit 0)))",
            "          (p17-eval-e (Neg (Lit 4)))",
            "          (p17-eval-e (Add (Lit 6) (Lit 6)))",
            "          (p17-eval-e (Add (Lit 3) (Neg (Lit 2))))",
            "          (p17-or-upper 20)",
            "          (p17-or-upper (vec 3 4))",
            "          (p17-nested-adt (cons (P17Blue) 42))",
            "          (p17-nested-adt (cons (P17Red) 42))",
            "          (p17-recv-or-nested)",
            "          (f64->int (p17-f64-at-loop 2500 f32v f64v (f64 \"0.0\")))",
            "          (p17-sentinel (P17L 5)))))"
        ],
        "\n"
    )
}

/// Return the Phase 18C hygiene fixture ensuring shadowed `eq`/`vec-ref`/`car` don't hijack `match` and discarded deep `equal` still traps.
pub fn xat_p17c_hygiene_src() -> Val {
    string_join(
        vec![
            "(def match-hygiene (value)",
            "  (let ((eq (lambda (a b) nil)) (equal (lambda (a b) nil))",
            "        (vecp (lambda (v) nil)) (vec-len (lambda (v) 0))",
            "        (fx= (lambda (a b) nil)) (vec-ref (lambda (v i) 0))",
            "        (pairp (lambda (p) nil)) (car (lambda (p) 0)) (cdr (lambda (p) 0)))",
            "    (match value",
            "      ((vec 7 \"text\" (cons x y)) :when (not (eq 0 0)) (list x y))",
            "      (_ nil))))",
            "(struct match-field (label str))",
            "(def typed-match ((value match-field)) -> str",
            "  (let ((vec-ref (lambda (v i) 0)))",
            "    (match value ((match-field label) label))))",
            "(def nested-value (n acc)",
            "  (if (fx= n 0) acc (nested-value (fx- n 1) (cons acc nil))))",
            "(def discarded-equal (a b) (progn (equal a b) 1))",
            "(def check-semantics () !try",
            "  (let ((a (nested-value 513 nil)) (b (nested-value 513 nil)))",
            "    (list (match-hygiene (vec 7 \"text\" (cons 11 13)))",
            "          (typed-match (make-match-field \"field\"))",
            "          (match '__xa_b_eq ((quote __xa_b_eq) 'quoted) (_ nil))",
            "          (at (xa-try (lambda () (discarded-equal a b))) 0))))"
        ],
        "\n"
    )
}

/// Phase 18C: verify deep `match` and hygiene parity plus 8 static exhaustiveness, duplicate-arm, `:when`, `or`-var, and internal-alias rejects.
// !caps: (!io !fs !exec)
pub fn xat_check_p17c(cli_bin: Val, comp: Val, td: Val) -> Val {
    al_or(
        xat_first_err(
            vec![
                xat_p14_check_parity(
                    comp,
                    td,
                    "p17c_match",
                    xat_p17c_src(),
                    "p17c-run",
                    "(7 40 7 8 -1 7 7 999 -4 60 1 1 7 0 42 77 5000 42)",
                    true,
                    "Phase17C-deep-match"
                ),
                xat_p14_check_parity(
                    comp,
                    td,
                    "p17c_hygiene",
                    xat_p17c_hygiene_src(),
                    "check-semantics",
                    "((11 13) \"field\" quoted err)",
                    None,
                    "Phase17C-match-hygiene-and-equality-trap"
                )
            ]
        ),
        || xat_check_cli_rejects_loop(
            cli_bin,
            comp,
            td,
            vec![
                vec![
                    "p17c_rej_nonexh",
                    "(data m2 (MA (x i64)) (MB))\n(def f (v) (match v ((MA x) :when (> x 0) x) (MB 0)))\n",
                    None,
                    vec!["Non-exhaustive match", "missing variant"],
                    "Phase17C-rej-nonexh-guarded"
                ],
                vec![
                    "p17c_rej_dup",
                    "(data m2 (MA (x i64)) (MB))\n(def f (v) (match v ((MA x) x) ((MA y) (+ y 1)) (MB 0)))\n",
                    None,
                    vec!["Match error", "duplicate pattern"],
                    "Phase17C-rej-dup-arm"
                ],
                vec![
                    "p17c_rej_nobody",
                    "(def f (v) (match v (x :when (> x 0))))\n",
                    None,
                    vec!["Match error", "missing body after :when"],
                    "Phase17C-rej-when-nobody"
                ],
                vec![
                    "p17c_rej_orvars",
                    "(def f (v) (match v ((or (list a b) (list a c)) a) (_ 0)))\n",
                    None,
                    vec!["Match error", "identical variables"],
                    "Phase17C-rej-or-mismatched"
                ],
                vec![
                    "p17c_rej_alias_local",
                    "(def f (x) (let ((__xa_b_eq (lambda (a b) nil))) (match x (7 1) (_ 0))))\n",
                    None,
                    vec!["Forbidden internal compiler op", "__xa_b_eq"],
                    "Phase17C-rej-alias-local"
                ],
                vec![
                    "p17c_rej_alias_pattern",
                    "(def f (x) (match x ((cons __xa_b_eq _) 1) (_ 0)))\n",
                    None,
                    vec!["Forbidden internal compiler op", "__xa_b_eq"],
                    "Phase17C-rej-alias-pattern"
                ],
                vec![
                    "p17c_rej_field_type",
                    "(struct match-field (label str))\n(def f ((v match-field)) -> i64 (let ((vec-ref (lambda (p i) 0))) (match v ((match-field label) label))))\n",
                    None,
                    vec!["Type error", "return expected i64, got str"],
                    "Phase17C-rej-field-type"
                ],
                vec![
                    "p17c_rej_nested_t",
                    "(data mwrap (Mk (b bool)))\n(def f ((w mwrap)) (match w ((Mk t) 1)))\n",
                    None,
                    vec!["Non-exhaustive match"],
                    "Phase17C-rej-nested-t"
                ]
            ]
        )
    )
}

/// Return the Phase 18D single-file `(module ...)` / `(import ...)` fixture testing `:only`, `:as`, private defs, and case-insensitive shadowing.
pub fn xat_p17d_single_src() -> Val {
    string_join(
        vec![
            "(module m1",
            "  (export add1 Box make-box box-v val shad)",
            "  (struct Box (v i64))",
            "  (def- priv (x) (* x 100))",
            "  (def val () 999)",
            "  (def shad ((Val i64)) -> i64 Val)",
            "  (def add1 ((x i64)) -> i64 (+ x 1)))",
            "(module m2",
            "  (import m1 :only (add1 Box make-box box-v))",
            "  (export use-it)",
            "  (def use-it ((x i64)) -> i64 (box-v (make-box (add1 x)))))",
            "(import m1 :as a)",
            "(import m2)",
            "(def p17d-single-run () (list (a/add1 9) (use-it 40) (a/shad 7)))"
        ],
        "\n"
    )
}

/// Phase 18D: verify multi-file dotted modules (`util.math`), diamond imports, `--lib-dir`, `--auto-xao`, and concurrent overlapping content-addressed bundles.
// !caps: (!fs !exec)
pub fn xat_check_p17d_multifile(cli_bin: Val, comp: Val, linker_bin: Val, td: Val) -> Val {
    let proj = xat_path_join(td, "p17d_proj");
    let utild = xat_path_join(proj, "util");
    let libs = xat_path_join(td, "p17d_libs");
    let xaod = xat_path_join(td, "p17d_xaod");
    let main_p = xat_path_join(proj, "main.aln");
    let base_p = xat_path_join(proj, "base.aln");
    let xao_single_p = xat_path_join(xaod, "single_mod.aln");
    let app_bp = xat_path_join(proj, "app_o2_elf");
    let gate = xat_path_join(td, "p17d_link_gate");
    let wrapper = xat_path_join(gate, "linker");
    let exp = "(16 27 31 12 21)";
    let exp_edit = "(16 27 32 14 21)";
    sys_mkdir(proj);
    sys_mkdir(utild);
    sys_mkdir(libs);
    sys_mkdir(xaod);
    write_file(
        xat_path_join(utild, "math.aln"),
        string_join(
            vec![
                "(module util.math",
                "  (export sq cube)",
                "  (def sq (x) (* x x))",
                "  (def- priv-scale (x) (* x 3))",
                "  (def cube (x) (* x (sq x))))"
            ],
            "\n"
        )
    );
    write_file(base_p, "(module base (export inc) (def inc (x) (+ x 1)))\n");
    write_file(
        xat_path_join(proj, "left.aln"),
        string_join(
            vec![
                "(module left",
                "  (import base :as b)",
                "  (import util.math :only (sq))",
                "  (export lfn)",
                "  (def lfn (x) (+ (sq x) (b/inc x))))"
            ],
            "\n"
        )
    );
    write_file(
        xat_path_join(proj, "right.aln"),
        string_join(
            vec![
                "(module right",
                "  (import base :only (inc))",
                "  (export rfn)",
                "  (def rfn (x) (* 2 (inc x))))"
            ],
            "\n"
        )
    );
    write_file(
        xat_path_join(libs, "ext.aln"),
        "(module ext (export triple) (def triple (x) (* x 3)))\n"
    );
    write_file(
        main_p,
        string_join(
            vec![
                "(import util.math :as m)",
                "(import left)",
                "(import right :as r)",
                "(import ext :only (triple))",
                "(def app-main () (list (m/sq 4) (m/cube 3) (lfn 5) (r/rfn 5) (triple 7)))"
            ],
            "\n"
        )
    );
    write_file(xao_single_p, xat_p17d_single_src());
    let ep = xat_checks(
        _ok(
            cli_bin("--compiler", comp, "--file", main_p, "--lib-dir", libs, "-O1", "--run", "app-main"),
            exp(),
            "Phase17D multi-file -O1 --lib-dir"
        ),
        _ok(
            cli_bin("--compiler", comp, "--file", main_p, "--lib-dir", libs, "-O2", "--bin", app_bp),
            "Built"(),
            "Phase17D multi-file build -O2"
        ),
        xat_call_ok(app_bp, "app-main", exp, "Phase17D multi-file -O2"),
        xat_cmd_call_ok(app_bp, "--gc-size", "65536", "app-main", exp, "Phase17D multi-file -O2 GC64K"),
        _ok(
            cli_bin("--compiler", comp, "--xao-linker", linker_bin, "--file", xao_single_p, "--auto-xao", "--run", "p17d-single-run"),
            ("(10 41 7)")(),
            "Phase17D --auto-xao single cold"
        ),
        _ok(
            cli_bin("--compiler", comp, "--xao-linker", linker_bin, "--file", xao_single_p, "--auto-xao", "--run", "p17d-single-run"),
            ("(10 41 7)")(),
            "Phase17D --auto-xao single warm"
        ),
        _ok(
            cli_bin("--compiler", comp, "--xao-linker", linker_bin, "--file", main_p, "--lib-dir", libs, "--auto-xao", "--run", "app-main"),
            exp(),
            "Phase17D --auto-xao multi-file cold"
        ),
        _ok(
            cli_bin("--compiler", comp, "--xao-linker", linker_bin, "--file", main_p, "--lib-dir", libs, "--auto-xao", "--run", "app-main"),
            exp(),
            "Phase17D --auto-xao multi-file warm"
        )
    );
    if (!ep.is_none()) {
        ep
    } else if (!(al_truthy(&(xat_stat_exists(xat_path_join(xaod, ".alien_xao_cache")))))) {
        "Phase17D --auto-xao did not create .alien_xao_cache"
    } else if (!(al_truthy(&(xat_stat_exists(xat_path_join(proj, ".alien_xao_cache")))))) {
        "Phase17D --auto-xao did not create proj/.alien_xao_cache"
    } else {
        let _mg = sys_mkdir(gate);
        let _wedit = write_file(base_p, "(module base (export inc) (def inc (x) (+ x 2)))\n");
        al_or(
            xat_checks(
                _ok(
                    cli_bin("--compiler", comp, "--xao-linker", linker_bin, "--file", main_p, "--lib-dir", libs, "--auto-xao", "--run", "app-main"),
                    exp_edit(),
                    "Phase17D --auto-xao multi-file incremental edit"
                ),
                _ok(
                    cli_bin("--compiler", comp, "--xao-linker", linker_bin, "--file", main_p, "--lib-dir", libs, "--auto-xao", "-O2", "--run", "app-main"),
                    exp_edit(),
                    "Phase17D --auto-xao -O2 multi-file"
                )
            ),
            || al_or(
                xat_expect_ok_exact(
                    vec![
                        "/bin/sh",
                        "-c",
                        string_join(
                            vec![
                                "set -eu; d=$1; exp=$2; shift 2",
                                "\"$@\" --bin \"$d/p1\" > \"$d/p1.log\" 2>&1 & p1=$!",
                                "\"$@\" --bin \"$d/p2\" > \"$d/p2.log\" 2>&1 & p2=$!",
                                "wait \"$p1\" && wait \"$p2\"",
                                "test \"$(\"$d/p1\" --call app-main)\" = \"$exp\"",
                                "test \"$(\"$d/p2\" --call app-main)\" = \"$exp\"",
                                "echo ok"
                            ],
                            "\n"
                        ),
                        "_",
                        gate,
                        exp_edit,
                        cli_bin,
                        "--compiler",
                        comp,
                        "--xao-linker",
                        linker_bin,
                        "--file",
                        main_p,
                        "--lib-dir",
                        libs,
                        "--auto-xao"
                    ],
                    "ok",
                    "Phase17D concurrent --auto-xao builds share cache cleanly"
                ),
                || xat_expect_ok_exact(
                    vec![
                        "/bin/sh",
                        "-c",
                        "set -eu; c=$1; for f in \"$c\"/_bundle_*.aln; do if [ -e \"$f\" ]; then echo found_bundle; exit 1; fi; done; set -- \"$c\"/base_*.xao2; test \"$#\" -ge 2; echo ok",
                        "_",
                        xat_path_join(proj, ".alien_xao_cache")
                    ],
                    "ok",
                    "Phase17D --auto-xao uses per-module .xao2 objects without _bundle concatenation"
                )
            )
        )
    }
}

/// Phase 18D: verify 17 module security/isolation rejects (path traversal, symlinks, cycles, private access, `.lisp` extension, `--auto-xao` flag conflicts).
// !caps: (!fs !exec)
pub fn xat_check_p17d_rejects(cli_bin: Val, comp: Val, td: Val) -> Val {
    let d = xat_path_join(td, "p17d_rej");
    let pkgd = xat_path_join(d, "realpkg");
    let rlibs = xat_path_join(d, "real_libs");
    let rentry = xat_path_join(d, "real_entry");
    let _m1 = sys_mkdir(d);
    let _m2 = sys_mkdir(pkgd);
    let _m3 = sys_mkdir(rlibs);
    let _m4 = sys_mkdir(rentry);
    let _r1 = write_file(xat_path_join(d, "realmod.aln"), "(module symmod (export f) (def f () 1))\n");
    let _r2 = write_file(xat_path_join(pkgd, "sub.aln"), "(module sympkg.sub (export g) (def g () 2))\n");
    let _r3 = write_file(xat_path_join(d, "ca.aln"), "(module ca (import cb) (export fa) (def fa () (fb)))\n");
    let _r4 = write_file(xat_path_join(d, "cb.aln"), "(module cb (import ca) (export fb) (def fb () (fa)))\n");
    let _r5 = write_file(
        xat_path_join(d, "privm.aln"),
        "(module privm (export pubf) (def- privf () 7) (def pubf () (privf)))\n"
    );
    let _r6 = write_file(xat_path_join(d, "ma.aln"), "(module ma (export clash) (def clash () 1))\n");
    let _r7 = write_file(xat_path_join(d, "mb.aln"), "(module mb (export clash) (def clash () 2))\n");
    let _r8 = write_file(
        xat_path_join(rlibs, "ext.aln"),
        "(module ext (export triple) (def triple (x) (* x 3)))\n"
    );
    let _r9 = write_file(xat_path_join(rentry, "locm.aln"), "(module locm (export lf) (def lf () 1))\n");
    let _r10 = write_file(xat_path_join(rentry, "main.aln"), "(import locm)\n(def main () (lf))\n");
    let _s1 = sys_exec(vec!["/bin/ln", "-s", "realmod.aln", xat_path_join(d, "symmod.aln")], "");
    let _s2 = sys_exec(vec!["/bin/ln", "-s", "realpkg", xat_path_join(d, "sympkg")], "");
    let _s3 = sys_exec(vec!["/bin/ln", "-s", "real_libs", xat_path_join(d, "sym_libs")], "");
    let _s4 = sys_exec(vec!["/bin/ln", "-s", "real_entry", xat_path_join(d, "sym_entry")], "");
    let _e1 = write_file(xat_path_join(d, "bad_trav.aln"), "(import ../etc/passwd)\n(def f () 1)\n");
    let _e2 = write_file(xat_path_join(d, "bad_abs.aln"), "(import /etc/passwd)\n(def f () 1)\n");
    let _e3 = write_file(xat_path_join(d, "bad_symf.aln"), "(import symmod)\n(def main () (f))\n");
    let _e4 = write_file(xat_path_join(d, "bad_symd.aln"), "(import sympkg.sub)\n(def main () (g))\n");
    let _e5 = write_file(xat_path_join(d, "bad_cyc.aln"), "(import ca)\n(def main () (fa))\n");
    let _e6 = write_file(xat_path_join(d, "bad_unexp.aln"), "(import privm :as p)\n(def main () (p/privf))\n");
    let _e7 = write_file(xat_path_join(d, "bad_ambig.aln"), "(import ma)\n(import mb)\n(def main () (clash))\n");
    let _e8 = write_file(
        xat_path_join(d, "bad_macro_priv.aln"),
        "(module pm (export pub) (def priv () 7) (def pub () (priv)))\n(defmacro steal () '(pm/priv))\n(def main () (steal))\n"
    );
    let _e9 = write_file(
        xat_path_join(d, "bad_direct_priv.aln"),
        "(module pm (export pub) (def priv () 7) (def pub () (priv)))\n(def main () (pm/priv))\n"
    );
    let _e10 = write_file(xat_path_join(d, "bad_nested_imp.aln"), "(def main () (import ma) 1)\n");
    let _e11 = write_file(
        xat_path_join(d, "ok_symlib_entry.aln"),
        "(import ext :only (triple))\n(def main () (triple 1))\n"
    );
    let _e12 = write_file(
        xat_path_join(d, "bad_veclit_priv.aln"),
        "(module pmv (export pub) (def priv () 7) (def pub () (priv)))\n(def main () (at #(pmv/priv) 0))\n"
    );
    let _e13 = write_file(
        xat_path_join(d, "bad_9seg_mod.aln"),
        "(module a.b.c.d.e.f.g.h.i (export f) (def f () 1))\n(def main () 0)\n"
    );
    let _e14a = write_file(xat_path_join(d, "legacy_mod.lisp"), "(module legacy_mod (export lf) (def lf () 1))\n");
    let _e14b = write_file(xat_path_join(d, "bad_legacy_ext.aln"), "(import legacy_mod)\n(def main () (lf))\n");
    let bad_out = xat_path_join(d, "bad_out");
    xat_checks(
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_trav.aln"), "--bin", bad_out),
            ("Security error")("invalid module name"),
            "Phase17D-rej-traversal"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_abs.aln"), "--bin", bad_out),
            ("Security error")("invalid module name"),
            "Phase17D-rej-abspath"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_symf.aln"), "--bin", bad_out),
            ("Security error")("symlink"),
            "Phase17D-rej-symlink-file"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_symd.aln"), "--bin", bad_out),
            ("Security error")("symlink"),
            "Phase17D-rej-symlink-dir"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_cyc.aln"), "--bin", bad_out),
            ("Module error")("circular import"),
            "Phase17D-rej-cycle"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_unexp.aln"), "--bin", bad_out),
            ("Module error")("not exported"),
            "Phase17D-rej-unexported"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_ambig.aln"), "--bin", bad_out),
            ("Module error")("ambiguous unqualified import"),
            "Phase17D-rej-ambiguous"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_macro_priv.aln"), "--bin", bad_out),
            ("Module error")(),
            "Phase17D-rej-macro-priv"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_direct_priv.aln"), "--bin", bad_out),
            ("Module error")(),
            "Phase17D-rej-direct-priv"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_nested_imp.aln"), "--bin", bad_out),
            ("Module error")(),
            "Phase17D-rej-nested-import"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_veclit_priv.aln"), "--bin", bad_out),
            ("Module error")(),
            "Phase17D-rej-veclit-priv"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_9seg_mod.aln"), "--bin", bad_out),
            ("Module error")(),
            "Phase17D-rej-9seg-mod"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_legacy_ext.aln"), "--bin", bad_out),
            ("Module error")("not found"),
            "Phase17D-rej-legacy-lisp-ext"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(d, "ok_symlib_entry.aln"), "--lib-dir", xat_path_join(d, "sym_libs"), "--bin", bad_out),
            ("Security error")("symlink"),
            "Phase17D-rej-symlink-libdir"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(xat_path_join(d, "sym_entry"), "main.aln"), "--bin", bad_out),
            ("Security error")("symlink"),
            "Phase17D-rej-symlink-entrydir"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(rentry, "main.aln"), "--auto-xao", "--shake", "--bin", bad_out),
            ("does not support --shake")(),
            "Phase17D-rej-autoxao-shake"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(rentry, "main.aln"), "--auto-xao", "--target", "aarch64-linux", "--acr", "--bin", bad_out),
            "--acr"("x86-64-linux only"),
            "Phase17D-rej-autoxao-a64-acr"
        ),
        _fail(
            cli_bin("--compiler", comp, "--file", xat_path_join(rentry, "main.aln"), "--auto-xao", "--trace", "*", "--bin", bad_out),
            ("does not support --trace")(),
            "Phase17D-rej-autoxao-trace"
        )
    )
}

/// Return the Phase 18F frontend fixture exercising builtin `parse-lisp` (AOT/JIT/sandbox fuel/mem/AST bounds), dup-param/case/let, and stdlib redef.
pub fn xat_fe_src() -> Val {
    string_join(
        vec![
            "(def fe-mk (n acc) (if (<= n 0) acc (fe-mk (- n 1) (cat acc \"(a b c) \"))))",
            "(def fe-nest (n acc) (if (<= n 0) acc (fe-nest (- n 1) (cat \"(\" (cat acc \")\")))))",
            "(def fe-ok () (let* ((a 1) (a (+ a 1))) (case a (1 'one) ((2 3) 'two) (else 'other))))",
            "(def fe-parse-run () !try",
            "  (list",
            "    (parse-lisp \"(1 2)\")",
            "    (parse-lisp \"; c\\n x 'y ''z -5 NIL T Foo\")",
            "    (parse-lisp \"(1 . 2) #(1 #(3) a) '() ()\")",
            "    (parse-lisp \"\")",
            "    (parse-lisp \"(a \\\"s\\\\n\\\" 'b)\")",
            "    (format-sexp (parse-lisp \"(a (b \\\"c\\\") 'd #(1 2))\"))",
            "    (equal (format-sexp (parse-lisp \"(def f (x) (+ x 1)) 'q #(1 2)\")) \"((def f (x) (+ x 1)) 'q #(1 2))\")",
            "    (xa-try (lambda () (parse-lisp \")\")))",
            "    (xa-try (lambda () (parse-lisp \"(1 2\")))",
            "    (xa-try (lambda () (parse-lisp \"'\")))",
            "    (xa-try (lambda () (parse-lisp \"(a ')\")))",
            "    (xa-try (lambda () (parse-lisp \"\\\"abc\")))",
            "    (xa-try (lambda () (parse-lisp \"#(1 . 2)\")))",
            "    (fe-ok)))",
            "(def fe-sandbox-run () !jit",
            "  (list",
            "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list \"(def g (x) (+ x 1))\") \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list \")\") \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 1048576 3000)",
            "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list (cat \";\" (fe-mk 500 \"\"))) \"none\" 1048576 1000)",
            "    (xa-jit-sandbox '((def f (s) (len (parse-lisp s)))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 4096 10000000)",
            "    (xa-jit-sandbox '((def f (s) (len (parse-lisp s)))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 8000000 10000000)",
            "    (let ((forms (parse-lisp \"(def g (x) (+ x 1))\"))) (xa-jit-sandbox forms \"g\" (list 41) \"none\" 1048576 100000))",
            "    (xa-jit-sandbox (parse-lisp (cat \"(def g (x) \" (cat (fe-nest 300 \"x\") \")\"))) \"g\" (list 41) \"none\" 1048576 100000)",
            "    (xa-jit-sandbox-isolated '((def f (s) (parse-lisp s))) \"f\" (list \"(1 2 #(3))\") \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (x x) x)) \"f\" (list 1 2) \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (x) (case x (1 2) (1 3) (else 0)))) \"f\" (list 1) \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def f (x) (let ((a 1) (a x)) a))) \"f\" (list 1) \"none\" 1048576 100000)",
            "    (xa-jit-sandbox '((def xa-std-parse-lisp (s) 1) (def f () 5)) \"f\" nil \"none\" 1048576 100000)))"
        ],
        "\n"
    )
}

/// Return expected output for `fe-parse-run` covering valid syntax and 6 malformed parse error diagnostics.
pub fn xat_fe_parse_exp() -> Val {
    "(((1 2)) (x 'y ''z -5 nil t foo) ((1 . 2) #(1 #(3) a) 'nil nil) nil ((a \"s\\n\" 'b)) \"((a (b \\\"c\\\") 'd #(1 2)))\" t #(err \"Unexpected ')'\") #(err \"Unclosed '(' or '#(' or dangling quote\") #(err \"Unclosed '(' or '#(' or dangling quote\") #(err \"Dangling quote before ')'\") #(err \"Unterminated string literal\") #(err \"Dotted pair syntax not allowed inside vector literal\") two)"
}

/// Return expected output for `fe-sandbox-run` covering sandbox `parse-lisp`, limits, duplicates, and stdlib redefinition blocks.
pub fn xat_fe_sandbox_exp() -> Val {
    "(#(ok ((def g (x) (+ x 1)))) #(err \"Unexpected ')'\") #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox memory limit exceeded\") #(ok 2000) #(ok 42) #(err \"Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)\") #(ok ((1 2 #(3)))) #(err \"Duplicate parameter x in f\") #(err \"Duplicate case key 1\") #(err \"Duplicate binding a in let\") #(err \"Sandbox forbids redefining stdlib/internal functions\"))"
}

/// Return 18 compile-time rejection cases for reserved `xa-std-*` redefinitions and duplicate parameters, `case` keys, and `let` bindings.
pub fn xat_fe_reject_cases() -> Val {
    vec![
        vec![
            "fe_rej_stdredef",
            "(def xa-std-parse-lisp () 1)\n(def t () 5)\n",
            None,
            vec!["Reserved internal name", "xa-std-parse-lisp"],
            "Phase18F-rej-stdlib-hook-redef"
        ],
        vec![
            "fe_rej_stdpartial",
            "(def xa-std-fmt-loop (a b c d e) 1)\n(def t () 5)\n",
            vec!["-O2"],
            vec!["Reserved internal name", "xa-std-fmt-loop"],
            "Phase18F-rej-stdlib-partial-redef"
        ],
        vec![
            "fe_rej_stdother",
            "(def xa-std-zzz-new () 1)\n(def t () 5)\n",
            None,
            vec!["Reserved internal name", "xa-std-zzz-new"],
            "Phase18F-rej-stdlib-prefix"
        ],
        vec![
            "fe_rej_dupparam",
            "(def f (x x) x)\n(def t () (f 1 2))\n",
            None,
            vec!["Duplicate parameter x in f"],
            "Phase18F-rej-dup-param"
        ],
        vec![
            "fe_rej_dupparam_ci",
            "(def f (a b A) a)\n",
            None,
            vec!["Duplicate parameter a in f"],
            "Phase18F-rej-dup-param-case"
        ],
        vec![
            "fe_rej_duptyped",
            "(def f ((x i64) (x i64)) x)\n",
            None,
            vec!["Duplicate parameter x in f"],
            "Phase18F-rej-dup-typed-param"
        ],
        vec![
            "fe_rej_dupdefm",
            "(def- g (a b a) a)\n(def f () (g 1 2 3))\n",
            None,
            vec!["Duplicate parameter a in g"],
            "Phase18F-rej-dup-def-minus"
        ],
        vec![
            "fe_rej_duplam",
            "(def f () ((lambda (y z y) y) 1 2 3))\n",
            None,
            vec!["Duplicate parameter y in lambda"],
            "Phase18F-rej-dup-lambda"
        ],
        vec![
            "fe_rej_dupbind",
            "(def f () (bind (a b a) (values 1 2 3) a))\n",
            None,
            vec!["Duplicate variable a in bind"],
            "Phase18F-rej-dup-bind"
        ],
        vec![
            "fe_rej_dupmvlet",
            "(def f () (mv-let (a a) (values 1 2) a))\n",
            None,
            vec!["Duplicate variable a in mv-let"],
            "Phase18F-rej-dup-mvlet"
        ],
        vec![
            "fe_rej_dupcase",
            "(def f (x) (case x (1 (quote a)) (1 (quote b)) (else 0)))\n",
            None,
            vec!["Duplicate case key 1"],
            "Phase18F-rej-dup-case-num"
        ],
        vec![
            "fe_rej_dupcase_l",
            "(def f (x) (case x ((1 2) 7) ((3 2) 8) (else 0)))\n",
            vec!["-O2"],
            vec!["Duplicate case key 2"],
            "Phase18F-rej-dup-case-keylist"
        ],
        vec![
            "fe_rej_dupcase_d",
            "(def f (x) (case x (1 1) (2 2) (3 3) (4 4) (5 5) (6 6) (7 7) (8 8) (3 9) (else 0)))\n",
            None,
            vec!["Duplicate case key 3"],
            "Phase18F-rej-dup-case-jumptable"
        ],
        vec![
            "fe_rej_dupcase_y",
            "(def f (x) (case x (aa 1) (bb 2) (AA 3) (else 0)))\n",
            None,
            vec!["Duplicate case key aa"],
            "Phase18F-rej-dup-case-symbol"
        ],
        vec![
            "fe_rej_dupcase_s",
            "(def f (x) (case x (\"k\" 1) (\"j\" 2) (\"k\" 3) (else 0)))\n",
            None,
            vec!["Duplicate case key k"],
            "Phase18F-rej-dup-case-string"
        ],
        vec![
            "fe_rej_dupcase_h",
            "(def f (x) (case x (1 1) (1000000 2) (5000000000 3) (1000000 4) (else 0)))\n",
            None,
            vec!["Duplicate case key 1000000"],
            "Phase18F-rej-dup-case-sparse"
        ],
        vec![
            "fe_rej_duplet",
            "(def f () (let ((a 1) (b 2) (a 3)) a))\n",
            None,
            vec!["Duplicate binding a in let"],
            "Phase18F-rej-dup-let"
        ],
        vec![
            "fe_rej_duplet_t",
            "(def f () (let (((a i64) 1) (a 2)) a))\n",
            None,
            vec!["Duplicate binding a in let"],
            "Phase18F-rej-dup-let-typed"
        ]
    ]
}

/// Return one of 3 duplicate-param/case/let fixtures used to verify `--jit-aln` rejection parity.
pub fn xat_fe_jit_reject_src(n: Val) -> Val {
    if (n == 1) {
        "(def fe-bad-param (x x) x)\n"
    } else if (n == 2) {
        "(def fe-bad-case (x) (case x (1 2) (1 3) (else 0)))\n"
    } else {
        "(def fe-bad-let () (let ((a 1) (a 2)) a))\n"
    }
}

/// Phase 18F: verify `parse-lisp` and duplicate/reserved-name rejections across AOT, JIT, sandbox, GC64K, CLI, and `--eval-fast`.
// !caps: (!io !fs !exec)
pub fn xat_check_frontend_fixes(cli_bin: Val, comp: Val, td: Val) -> Val {
    let lp = xat_path_join(td, "fe_front.aln");
    let jp1 = xat_path_join(td, "fe_jitrej1.aln");
    let jp2 = xat_path_join(td, "fe_jitrej2.aln");
    let jp3 = xat_path_join(td, "fe_jitrej3.aln");
    let pe = xat_fe_parse_exp();
    let se = xat_fe_sandbox_exp();
    xat_bind_err(
        ep(gc),
        xat_p14_check_parity(
            comp,
            td,
            "fe_front",
            xat_fe_src(),
            "fe-parse-run",
            pe,
            None,
            "Phase18F-parse-lisp-AOT"
        ),
        {
            let _w = vec![
                write_file(jp1, xat_fe_jit_reject_src(1)),
                write_file(jp2, xat_fe_jit_reject_src(2)),
                write_file(jp3, xat_fe_jit_reject_src(3))
            ];
            xat_checks(
                xat_cmd_call_ok(comp, "--jit-aln", lp, "fe-parse-run", pe, "Phase18F parse-lisp JIT"),
                _exact(
                    comp("--gc-size", "65536", "--jit-aln", lp, "--call", "fe-parse-run"),
                    pe,
                    "Phase18F parse-lisp JIT GC64K"
                ),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "fe-sandbox-run",
                    se,
                    "Phase18F sandbox parse-lisp+dup+std-redef"
                ),
                _exact(
                    comp("--gc-size", "65536", "--jit-aln", lp, "--call", "fe-sandbox-run"),
                    se,
                    "Phase18F sandbox GC64K"
                ),
                _fail(
                    comp("--jit-aln", jp1, "--call", "fe-bad-param"),
                    ("Duplicate parameter x in fe-bad-param")(),
                    "Phase18F JIT rej dup param"
                ),
                _fail(
                    comp("--jit-aln", jp2, "--call", "fe-bad-case"),
                    ("Duplicate case key 1")(),
                    "Phase18F JIT rej dup case"
                ),
                _fail(
                    comp("--jit-aln", jp3, "--call", "fe-bad-let"),
                    ("Duplicate binding a in let")(),
                    "Phase18F JIT rej dup let"
                ),
                xat_check_cli_rejects_loop(cli_bin, comp, td, xat_fe_reject_cases()),
                xat_check_frontend_evalfast(cli_bin, comp, td)
            )
        }
    )
}

/// Verify the warm compile daemon's `--eval-fast` enforces duplicate checks and exposes `parse-lisp` cleanly.
// !caps: (!fs !exec)
pub fn xat_check_frontend_evalfast(cli_bin: Val, comp: Val, td: Val) -> Val {
    let ddir = xat_path_join(td, "fe_daemon");
    let _mk = sys_mkdir(ddir);
    al_or(
        xat_expect_ok_tokens(
            vec![cli_bin, "--compiler", comp, "--daemon-start", "--daemon-dir", ddir, "--json"],
            vec!["\"ok\":true"],
            "Phase18F daemon-start"
        ),
        || {
            let e_body = xat_checks(
                _fail_out(
                    cli_bin("--eval-fast", "(def f (x x) x)", "--run", "f", "--args", "(1 2)", "--daemon-dir", ddir, "--json"),
                    "\"ok\":false"("Duplicate parameter x in f"),
                    "Phase18F --eval-fast dup param"
                ),
                _fail_out(
                    cli_bin("--eval-fast", "(def f (x) (case x (1 2) (1 3) (else 0)))", "--run", "f", "--args", "(1)", "--daemon-dir", ddir, "--json"),
                    "\"ok\":false"("Duplicate case key 1"),
                    "Phase18F --eval-fast dup case"
                ),
                _ok(
                    cli_bin("--eval-fast", "(def f (x) (parse-lisp x))", "--run", "f", "--args", "(\"(a #(1 2))\")", "--daemon-dir", ddir, "--json"),
                    "\"ok\":true"("((a #(1 2)))"),
                    "Phase18F --eval-fast parse-lisp"
                ),
                _fail_out(
                    cli_bin("--eval-fast", "(def f (x) (parse-lisp x))", "--run", "f", "--args", "(\")\")", "--daemon-dir", ddir, "--json"),
                    "\"ok\":false"("Unexpected"),
                    "Phase18F --eval-fast parse-lisp malformed"
                )
            );
            let e_stop = xat_expect_ok_tokens(
                vec![cli_bin, "--daemon-stop", "--daemon-dir", ddir, "--json"],
                vec!["\"ok\":true"],
                "Phase18F daemon-stop"
            );
            if (!e_body.is_none()) {
                e_body
            } else {
                e_stop
            }
        }
    )
}

/// Compiles each negative contract-type fixture both with and without `--check-contracts` at `-O1` and `-O2`.
// !caps: (!io !fs !exec)
pub fn xat_check_unique_contract_types_loop(cli: Val, comp: Val, td: Val, cases: Val) -> Val {
    if cases.is_none() {
        None
    } else {
        let c = head(cases);
        let nm = nth(0, c);
        let src = nth(1, c);
        let tok = nth(2, c);
        let lp = xat_put_file(td, concat("n4_ct_", nm, ".aln"), src);
        let bp = xat_path_join(td, concat("n4_ct_", nm, "_bin"));
        al_or(
            xat_checks(
                _fail(
                    cli("--compiler", comp, "--file", lp, "-O1", "--bin", bp),
                    ("Type error")(tok),
                    concat("Phase18B contract type ", nm, " -O1")
                ),
                _fail(
                    cli("--compiler", comp, "--file", lp, "-O1", "--check-contracts", "--bin", bp),
                    ("Type error")(tok),
                    concat("Phase18B contract type ", nm, " -O1 --check-contracts")
                ),
                _fail(
                    cli("--compiler", comp, "--file", lp, "-O2", "--check-contracts", "--bin", bp),
                    ("Type error")(tok),
                    concat("Phase18B contract type ", nm, " -O2 --check-contracts")
                )
            ),
            || xat_check_unique_contract_types_loop(cli, comp, td, tail(cases))
        )
    }
}

/// Verifies `--check-contracts` preserves parameterized `(!vec T)`/`(!map K V)` and gradual `!T` static types.
// !caps: (!io !fs !exec)
pub fn xat_check_unique_contract_types(cfg: Val, td: Val) -> Val {
    let cli = cfg.get("cli");
    let comp = cfg.get("compiler");
    let cases = vec![
        vec![
            "bad_map",
            "(def bad-map ((m (!map str i64))) -> (!map str i64) (ensures (= (map-get m \"a\") 10)) (map-put m 123 \"wrong\"))\n(def main () (bad-map (map-put (make-map) \"a\" 10)))\n",
            "expected str, got i64"
        ],
        vec![
            "bad_vec",
            "(def bad-vec ((v (!vec i64))) -> (!vec i64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (vec-set v 0 \"not-an-int\"))\n(def main () (bad-vec (vec 1 2)))\n",
            "expected i64, got str"
        ],
        vec![
            "bad_f64_box",
            "(def bad-f64-box ((v (!vec f64))) -> (!vec f64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (vec-set v 0 \"not-a-float\"))\n(def main () (+ (vec-ref (bad-f64-box (vec 1.5 2.5)) 0) 1.0))\n",
            "expected f64, got str"
        ],
        vec![
            "bad_read",
            "(def needs-str ((s str)) -> i64 (len s))\n(def bad-read ((v (!vec i64))) -> (!vec i64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (let ((_ (needs-str (vec-ref v 0)))) (vec-set v 0 1)))\n(def main () (bad-read (vec 1 2)))\n",
            "expected str, got i64"
        ],
        vec![
            "bad_poly_ret",
            "(def (first-elem a) ((v (vec a))) -> a (vec-ref v 0))\n(def bad-poly-ret ((v (!vec i64))) -> str (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (first-elem (vec-set v 0 1)))\n(def main () (bad-poly-ret (vec 1 2)))\n",
            "expected str, got i64"
        ],
        vec![
            "bad_gradual",
            "(def bad-gradual ((v !i64-vec)) -> !i64-vec (requires (> (i64-vec-len v) 0)) (ensures (> (i64-vec-len v) 0)) (let ((_ (f64-vec-len v))) (i64-vec-set v 0 1)))\n(def main () (bad-gradual (i64-vec-make 1 1)))\n",
            "expected f64-vec, got i64-vec"
        ]
    ];
    xat_check_unique_contract_types_loop(cli, comp, td, cases)
}

/// Run each pre-state regression with runtime checks and assert both value and failure precedence.
// !caps: (!io !fs !exec)
pub fn xat_check_unique_contract_order(cfg: Val, td: Val, modes: Val) -> Val {
    if modes.is_none() {
        None
    } else {
        let mode = head(modes);
        let flags = tail(mode);
        let cli = cfg.get("cli");
        let comp = cfg.get("compiler");
        let src_dir = cfg.get("dir");
        let lp = xat_path_join(
            (if (src_dir == "src") { "." } else { xat_dirname(src_dir) }),
            "tests/n4_unique_contract_order.aln"
        );
        let bp = xat_path_join(td, concat("n4_contract_", head(mode)));
        let label = concat("Phase18B unique contract order ", head(mode));
        al_or(
            xat_expect_ok_tokens(
                append(vec![cli, "--compiler", comp, "--file", lp, "--check-contracts", "--bin", bp], flags),
                vec!["Built"],
                concat(label, " build")
            ),
            || {
                let ok_err = xat_expect_ok_exact(
                    vec![bp, "--call", "main"],
                    "(#(err \"empty input\") 7 11 0 11 7 8 5 99 21)",
                    label
                );
                let bad_err = xat_expect_fail_tokens(
                    vec![bp, "--call", "bad"],
                    vec!["Contract violation: ensures in check-first"],
                    label
                );
                if al_truthy(&(ok_err)) {
                    ok_err
                } else {
                    if al_truthy(&(bad_err)) {
                        bad_err
                    } else {
                        xat_check_unique_contract_order(cfg, td, tail(modes))
                    }
                }
            }
        )
    }
}

/// Phase 18: run generics (18A), inline refinements (18B), deep `match` (18C), modules/imports (18D), and frontend/parser fixes (18F).
// !caps: (!io !fs !exec)
pub fn xat_run_phase18(cfg: Val, td: Val) -> Val {
    let t0 = sys_time_ns();
    let comp = cfg.get("compiler");
    let cli_bin = cfg.get("cli");
    let linker_bin = cfg.get("linker");
    al_or(
        xat_check_p17a(cli_bin, comp, td),
        || al_or(
            xat_check_p17b(cli_bin, comp, td),
            || al_or(
                xat_check_unique_contract_order(cfg, td, vec![vec!["o1", "-O1"], vec!["o2", "-O2"]]),
                || al_or(
                    xat_check_unique_contract_types(cfg, td),
                    || al_or(
                        xat_check_p17c(cli_bin, comp, td),
                        || xat_bind_err(
                            e17d1(_g1),
                            xat_p14_check_parity(
                                comp,
                                td,
                                "p17d_single",
                                xat_p17d_single_src(),
                                "p17d-single-run",
                                "(10 41 7)",
                                true,
                                "Phase17D-single-mod"
                            ),
                            al_or(
                                xat_check_p17d_multifile(cli_bin, comp, linker_bin, td),
                                || al_or(
                                    xat_check_p17d_rejects(cli_bin, comp, td),
                                    || al_or(
                                        xat_check_frontend_fixes(cli_bin, comp, td),
                                        || xat_pass(
                                            t0,
                                            "Phase 18",
                                            concat("generics(Option/Result/Box/nested+5 rejects)+refinements(--check-contracts+OOB+--verify)+", "deep-match(:when/nested-O1-jtbl/OR+5 rejects)+module/import(single+multi+util.math+diamond+--lib-dir+--auto-xao+14 rejects)+", "parse-lisp(AOT/JIT/sandbox fuel+mem+AST bounds)+dup-param/let/case/stdlib-redef rejects(AOT/JIT/sandbox/--eval-fast) OK")
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Generate a space-separated `i .. n-1` integer sequence for large literal/call fixtures.
pub fn xat_p19_nums(i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        string_join(reverse(acc), " ")
    } else {
        xat_p19_nums(al_wrap((i + 1)), n, cons(i.to_string(), acc))
    }
}

/// Return the Phase 19 parity fixture (quoted/1500-elem `#(...)`, `pvec`, dynamic `f64` matrix vs typed, 1M tail `apply`, `f32-vec` f64 accum, raw i64 struct edges).
pub fn xat_p19_src() -> Val {
    string_join(
        vec![
            "(def p19-id (x) x)",
            "(def p19-q1 () '#(1 2))",
            "(def p19-q2 () (quote #(1 (2 3) \"s\")))",
            "(def p19-q3 () (let ((v '#(1 2))) (list v (vec-ref v 1))))",
            "(def p19-q4 () (list '#(1 2) '(a #(3)) (vecp '#(1))))",
            "(def p19-pv-build (i n pv) (if (fx>= i n) pv (p19-pv-build (fx+ i 1) n (pvec-push pv i))))",
            "(def p19-pv () (let ((pv (p19-pv-build 0 100 (pvec-empty)))) (list (pvecp pv) (pvec-len pv) (pvec-ref pv 99) (pvec-ref (pvec-set pv 5 7) 5))))",
            "(def p19-b2s (x) (if x \"T\" \"F\"))",
            "(def p19-row (a b)",
            "  (list (+ a b) (- a b) (* a b) (/ a b)",
            "        (p19-b2s (< a b)) (p19-b2s (> a b)) (p19-b2s (= a b))",
            "        (if (< a b) 1 0) (if (> a b) 1 0) (if (= a b) 1 0)",
            "        (if (< a b) 0 1) (if (> a b) 0 1) (if (= a b) 0 1) (- a b a)))",
            "(def p19-vals () (list (f64 \"1.5\") (f64 \"-2.25\") (f64 \"0\") (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") (f64 \"-0.0\") (f64 \"1e300\")))",
            "(def p19-rows1 (x ys acc) (if (null ys) (reverse acc) (p19-rows1 x (cdr ys) (cons (p19-row (p19-id x) (p19-id (car ys))) acc))))",
            "(def p19-rows (xs ys acc) (if (null xs) (reverse acc) (p19-rows (cdr xs) ys (cons (p19-rows1 (car xs) ys nil) acc))))",
            "(def p19-trow (a b)",
            "  (list (f64+ a b) (f64- a b) (f64* a b) (f64/ a b)",
            "        (p19-b2s (f64< a b)) (p19-b2s (f64> a b)) (p19-b2s (f64= a b))",
            "        (if (f64< a b) 1 0) (if (f64> a b) 1 0) (if (f64= a b) 1 0)",
            "        (if (f64< a b) 0 1) (if (f64> a b) 0 1) (if (f64= a b) 0 1) (f64- (f64- a b) a)))",
            "(def p19-trows1 (x ys acc) (if (null ys) (reverse acc) (p19-trows1 x (cdr ys) (cons (p19-trow x (car ys)) acc))))",
            "(def p19-trows (xs ys acc) (if (null xs) (reverse acc) (p19-trows (cdr xs) ys (cons (p19-trows1 (car xs) ys nil) acc))))",
            "(def p19-f64-same () (equal (format-sexp (p19-rows (p19-vals) (p19-vals) nil)) (format-sexp (p19-trows (p19-vals) (p19-vals) nil))))",
            "(def p19-f64-dyn () (let ((a (p19-id (f64 \"1.5\"))) (b (p19-id (f64 \"2.5\")))) (list (+ a a) (- a b) (* a b) (/ b a) (< a b) (> a b) (= a a) (- a b a))))",
            "(def p19-f64-mixed () !try",
            "  (list (xa-try (lambda () (+ (p19-id (f64 \"1.5\")) (p19-id 2))))",
            "        (xa-try (lambda () (+ (p19-id 2) (p19-id (f64 \"1.5\")))))",
            "        (xa-try (lambda () (< (p19-id (f64 \"1.5\")) (p19-id 2))))",
            "        (xa-try (lambda () (/ (p19-id 3) (p19-id (f64 \"1.5\")))))",
            "        (xa-try (lambda () (* (f64 \"1.5\") (p19-id 2))))))",
            "(def p19-f64-unsup () !try (let ((a (f64 \"1.5\")) (b (f64 \"2.5\")) (da (p19-id (f64 \"1.5\"))) (db (p19-id (f64 \"2.5\")))) (list (xa-try (lambda () (<= a b))) (xa-try (lambda () (>= a b))) (xa-try (lambda () (- a))) (xa-try (lambda () (<= da db))) (xa-try (lambda () (>= da db))) (xa-try (lambda () (- da))) (xa-try (lambda () (if (<= da db) 1 2))) (xa-try (lambda () (if (>= da db) 1 2))))))",
            "(def p19-ap1 (n) (if (= n 0) 0 (apply p19-ap1 (list (- n 1)))))",
            "(def p19-ap2 (n acc) (if (= n 0) acc (apply p19-ap2 (- n 1) (list (+ acc 1)))))",
            "(def p19-ap3 (f n) (if (= n 0) 0 (funcall f f (- n 1))))",
            "(def p19-ap4 (n) (if (= n 0) 0 (apply (lambda (m) (p19-ap4 m)) (list (- n 1)))))",
            "(def p19-ap5 (n) (cond ((= n 0) 0) (t (let ((g p19-ap5)) (apply g (list (- n 1)))))))",
            "(def p19-tail () (list (p19-ap1 1000000) (p19-ap2 1000000 0) (p19-ap3 p19-ap3 1000000) (p19-ap4 1000000) (p19-ap5 1000000)))",
            "(def p19-f2 (a b) (list a b))",
            "(def p19-f7 (a b c d e f g) (list a b c d e f g))",
            "(def p19-tl (f xs) (apply f xs))",
            "(def p19-tl2 (f a xs) (apply f a xs))",
            "(def p19-apply-vals ()",
            "  (list (p19-tl p19-f2 (list 1 2)) (p19-tl p19-f7 (list 1 2 3 4 5 6 7)) (p19-tl2 p19-f2 1 (list 2)) (p19-tl + (list 1 2 3)) (p19-tl list (list 1 2 3 4 5 6 7 8 9))",
            "        (p19-tl car (list (list 9))) (p19-tl (lambda (x y) (+ x y)) (list 3 4)) (p19-tl2 + 1 (list 2 3)) (p19-tl p19-f2 (cons 1 (cons 2 nil)))))",
            "(def p19-apply-errs () !try",
            "  (list (xa-try (lambda () (p19-tl p19-f2 (list 1))))",
            "        (xa-try (lambda () (p19-tl p19-f2 (list 1 2 3))))",
            "        (xa-try (lambda () (p19-tl p19-f2 (cons 1 2))))",
            "        (xa-try (lambda () (p19-tl 5 (list 1))))",
            "        (xa-try (lambda () (p19-tl p19-f2 5)))",
            "        (xa-try (lambda () (p19-tl2 p19-f2 1 (cons 2 3))))))",
            "(def p19-mkf (n x acc) (if (= n 0) acc (p19-mkf (- n 1) x (cons x acc))))",
            "(def p19-fv (n x) (f32-vec-from-list (p19-mkf n (f64 x) nil)))",
            "(def p19-f32 ()",
            "  (list (f32-vec-dot (p19-fv 3 \"1e30\") (p19-fv 3 \"1e30\")) (f32-vec-dot (p19-fv 7 \"1e30\") (p19-fv 7 \"1e30\"))",
            "        (f32-vec-dot (p19-fv 8 \"1e30\") (p19-fv 8 \"1e30\")) (f32-vec-dot (p19-fv 40 \"1e30\") (p19-fv 40 \"1e30\"))",
            "        (f32-vec-sum (p19-fv 3 \"1e38\")) (f32-vec-sum (p19-fv 9 \"1e38\")) (f32-vec-sum (p19-fv 40 \"1e38\"))",
            "        (f32-vec-dot (p19-fv 40 \"1e-30\") (p19-fv 40 \"1e-30\"))",
            "        (f32-vec-ref (f32-vec-scale (p19-fv 3 \"3e38\") (f64 \"10.0\")) 0) (f32-vec-ref (f32-vec-scale (p19-fv 40 \"3e38\") (f64 \"10.0\")) 39)",
            "        (f32-vec-ref (f32-vec-add (p19-fv 3 \"3e38\") (p19-fv 3 \"3e38\")) 2) (f32-vec-ref (f32-vec-add (p19-fv 40 \"3e38\") (p19-fv 40 \"3e38\")) 39)))",
            "(def p19-f32-mk (n x acc) (if (= n 0) acc (p19-f32-mk (- n 1) (+ x (f64 \"0.37\")) (cons x acc))))",
            "(def p19-f32-ref-dot (a b i n acc) (if (>= i n) acc (p19-f32-ref-dot a b (+ i 1) n (+ acc (* (f32-vec-ref a i) (f32-vec-ref b i))))))",
            "(def p19-f32-ref-sum (a i n acc) (if (>= i n) acc (p19-f32-ref-sum a (+ i 1) n (+ acc (f32-vec-ref a i)))))",
            "(def p19-f32-relok (x y) (if (equal x y) t (< (/ (if (< x y) (- y x) (- x y)) (f64 \"1e-9\")) (if (< x y) y x))))",
            "(def p19-f32-chk (n)",
            "  (let ((a (f32-vec-from-list (p19-f32-mk n (f64 \"1.1\") nil))))",
            "    (and (p19-f32-relok (f32-vec-dot a a) (p19-f32-ref-dot a a 0 n (f64 \"0.0\"))) (p19-f32-relok (f32-vec-sum a) (p19-f32-ref-sum a 0 n (f64 \"0.0\"))))))",
            "(def p19-f32-sweep (n bad) (if (> n 300) bad (p19-f32-sweep (+ n 1) (if (p19-f32-chk n) bad (cons n bad)))))",
            "(def p19-f32-all-lengths () (p19-f32-sweep 0 nil))",
            "(struct p19pi (x i64) (y i64))",
            "(struct p19pm (x i64) (s str))",
            "(def p19-big () 4611686018427387904)",
            "(def p19-p63 () (* 4611686018427387904 2))",
            "(def p19-mn () (- 0 (p19-p63)))",
            "(def p19-mx () (- (p19-p63) 1))",
            "(def p19-raw () !try",
            "  (list (xa-try (lambda () (make-p19pi (p19-id (p19-big)) 1)))",
            "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id (p19-big)))))",
            "        (xa-try (lambda () (make-p19pi (p19-id \"a\") 1)))",
            "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id \"a\"))))",
            "        (xa-try (lambda () (make-p19pi (p19-id (* (p19-p63) (p19-p63))) 1)))",
            "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id (* (p19-p63) (p19-p63))))))",
            "        (xa-try (lambda () (make-p19pm (p19-id (p19-big)) \"s\")))",
            "        (xa-try (lambda () (p19pm-with-x (make-p19pm 1 \"s\") (p19-id (p19-big)))))",
            "        (xa-try (lambda () (make-p19pm (p19-id \"z\") \"s\")))",
            "        (xa-try (lambda () (make-p19pi (p19-id nil) 1)))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 2) (p19-id nil))))))",
            "(def p19-raw-edges () !try",
            "  (list (xa-try (lambda () (make-p19pi (p19-id (p19-mx)) 1)))",
            "        (xa-try (lambda () (make-p19pi (p19-id (p19-p63)) 1)))",
            "        (xa-try (lambda () (make-p19pi (p19-id (p19-mn)) 1)))",
            "        (xa-try (lambda () (make-p19pi (p19-id (- (p19-mn) 1)) 1)))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-mx)))))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-p63)))))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-mn)))))",
            "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (- (p19-mn) 1)))))))",
            concat("(def p19-q5 () (vec-len '#(", xat_p19_nums(0, 1500, None), ")))"),
            concat("(def p19-q6 () (vec-len #(", xat_p19_nums(0, 1500, None), ")))")
        ],
        "\n"
    )
}

/// Return the Phase 19 sandbox fixture checking vector literals, `pvec`, dynamic `f64`, tail `apply`, and 9 malformed special forms in `xa-jit-sandbox`.
pub fn xat_p19_sb_src() -> Val {
    string_join(
        vec![
            "(def p19-sb-call (forms fnn args) !jit (xa-jit-sandbox forms fnn args \"none\" 4194304 10000000))",
            "(def p19-sb () !jit",
            "  (list",
            "    (p19-sb-call '((def f () '#(1 2))) \"f\" nil)",
            "    (p19-sb-call '((def f () (pvec-len (pvec-push (pvec-push (pvec-empty) 1) 2)))) \"f\" nil)",
            "    (p19-sb-call '((def id (x) x) (def f () (let ((a (id (f64 \"1.5\")))) (list (+ a a) (< a a) (- a a a))))) \"f\" nil)",
            "    (p19-sb-call '((def lp (n) (if (= n 0) 7 (apply lp (list (- n 1))))) (def f () (lp 20000))) \"f\" nil)",
            "    (p19-sb-call '((def f () (if))) \"f\" nil)",
            "    (p19-sb-call '((def f () (let))) \"f\" nil)",
            "    (p19-sb-call '((def f () (quote 1 2))) \"f\" nil)",
            "    (p19-sb-call '((def f () (setq 1 2))) \"f\" nil)",
            "    (p19-sb-call '((def f (x) (case x (1 2) (else 3) (else 4)))) \"f\" (list 1))",
            "    (p19-sb-call '((def f () (lambda (x)))) \"f\" nil)",
            "    (p19-sb-call '((def f () (let ((x 1 2)) x))) \"f\" nil)",
            "    (p19-sb-call '((def f () (cond (1 2) 3))) \"f\" nil)",
            "    (p19-sb-call '((def f () (while))) \"f\" nil)))"
        ],
        "\n"
    )
}

/// Return the 18 `(entry-fn expected-output)` pairs for Phase 19 cross-tier verification.
pub fn xat_p19_calls() -> Val {
    vec![
        vec!["p19-q1", "#(1 2)"],
        vec!["p19-q2", "#(1 (2 3) \"s\")"],
        vec!["p19-q3", "(#(1 2) 2)"],
        vec!["p19-q4", "(#(1 2) (a #(3)) t)"],
        vec!["p19-q5", "1500"],
        vec!["p19-q6", "1500"],
        vec!["p19-pv", "(t 100 99 7)"],
        vec!["p19-f64-same", "t"],
        vec!["p19-f64-dyn", "(3.0 -1.0 3.75 1.6666666666666667 t nil t -2.5)"],
        vec![
            "p19-f64-mixed",
            "(#(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\"))"
        ],
        vec![
            "p19-f64-unsup",
            "(#(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\"))"
        ],
        vec!["p19-tail", "(0 1000000 0 0 0)"],
        vec!["p19-apply-vals", "((1 2) (1 2 3 4 5 6 7) (1 2) 6 (1 2 3 4 5 6 7 8 9) 9 7 6 (1 2))"],
        vec![
            "p19-apply-errs",
            "(#(err \"Arity mismatch: p19-f2 expects 2 arguments, got 1\\n\") #(err \"Arity mismatch: p19-f2 expects 2 arguments, got 3\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\") #(err \"Not callable\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\"))"
        ],
        vec![
            "p19-f32",
            "(3.000000090284798e+60 7.000000210664529e+60 8.000000240759461e+60 4.0000001203797307e+61 2.9999999040857077e+38 8.999999712257123e+38 3.999999872114277e+39 4.000000025368615e-59 inf inf inf inf)"
        ],
        vec!["p19-f32-all-lengths", "nil"],
        vec![
            "p19-raw",
            "(#(ok #(__struct_p19pi 4611686018427387904 1)) #(ok #(__struct_p19pi 4611686018427387904 2)) #(err \"Type error: expected i64, got string\\n\") #(err \"Type error: expected i64, got string\\n\") #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(err \"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\\n\") #(err \"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\\n\") #(err \"Type error: expected i64, got string\\n\") #(err \"Type error: expected i64, got nil\\n\") #(err \"Type error: expected i64, got nil\\n\"))"
        ],
        vec![
            "p19-raw-edges",
            "(#(ok #(__struct_p19pi 9223372036854775807 1)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi -9223372036854775808 1)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi 1 9223372036854775807)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi 1 -9223372036854775808)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\"))"
        ]
    ]
}

/// Return the expected output vector for `p19-sb`.
pub fn xat_p19_exp_sb() -> Val {
    "(#(ok #(1 2)) #(ok 2) #(ok (3.0 nil -1.5)) #(ok 7) #(err \"Malformed if\") #(err \"Malformed let\") #(err \"quote expects 1 arg\") #(err \"setq target must be symbol: 1\") #(err \"Duplicate else clause in case\") #(err \"lambda requires params and body\") #(err \"Invalid let binding: (x 1 2)\") #(err \"Malformed cond clauses\") #(err \"Malformed while\"))"
}

/// Every call runs -O1, -O2, -O1 under a 64 KiB GC, and --jit-aln, and must print exactly the expected text.
// !caps: !exec
pub fn xat_p19_run_calls(comp: Val, bp1: Val, bp2: Val, lp: Val, calls: Val) -> Val {
    if calls.is_none() {
        None
    } else {
        let c = head(calls);
        let fn_ = head(c);
        let exp = head(tail(c));
        al_or(
            xat_first_err(
                vec![
                    xat_call_ok(bp1, fn_, exp, concat("P19 -O1 ", fn_)),
                    xat_call_ok(bp2, fn_, exp, concat("P19 -O2 ", fn_)),
                    xat_cmd_call_ok(bp1, "--gc-size", "65536", fn_, exp, concat("P19 GC64K ", fn_)),
                    xat_cmd_call_ok(comp, "--jit-aln", lp, fn_, exp, concat("P19 JIT ", fn_))
                ]
            ),
            || xat_p19_run_calls(comp, bp1, bp2, lp, tail(calls))
        )
    }
}

/// Names of every builtin in the compiler's builtin tables (xa-builtin-info*), plus the public stdlib functions that
/// ship embedded in every program (pvec-*), as a program that references each one as a value (and calls pmap directly,
/// since pure-by-default forbids first-class pmap). AOT, --jit-aln and the Tier-1 sandbox (every capability granted)
/// must all accept it: a builtin that is missing from one of them fails this test.
/// Scan `xa_comp_mac.aln` for every non-internal builtin name in `xa-builtin-info*`.
pub fn xat_p19_collect_names(txt: Val, pos: Val, lim: Val, acc: Val) -> Val {
    let p = string_find(txt, "(equal name \"", pos);
    if ((p < 0) || (p >= lim)) {
        reverse(acc)
    } else {
        let s = al_wrap((p + 13));
        let q = string_find(txt, "\"", s);
        let nm = (&txt[s..q] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        xat_p19_collect_names(txt, al_wrap((q + 1)), lim, if ((nm.len() >= 2) &&
                ((&nm[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__")) {
            acc
        } else {
            cons(nm, acc)
        })
    }
}

/// Scan `xa_stdlib_embed.aln` for every public embedded stdlib function name (e.g., `pvec-*`).
pub fn xat_p19_collect_std(txt: Val, pos: Val, acc: Val) -> Val {
    let p = string_find(txt, "`defun ", pos);
    if (p < 0) {
        reverse(acc)
    } else {
        let s = al_wrap((p + 7));
        let q = string_find(txt, " ", s);
        let nm = (&txt[s..q] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        xat_p19_collect_std(txt, q, if ((string_find(nm, "\"", 0) >= 0) ||
                ((nm.len() >= 3) &&
                    ((&nm[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-"))) {
            acc
        } else {
            cons(nm, acc)
        })
    }
}

/// Generate a program referencing every discovered builtin and embedded stdlib function to check availability.
pub fn xat_p19_builtin_defs(names: Val, caps: Val, i: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        let form = (if (nm == "pmap") { concat("(def pb", i.to_string(), " () ", caps, " (if (fx= (len \"a\") 0) (pmap (lambda (x) x) nil) 1))") } else { (if (nm == "pmap-vec") { concat("(def pb", i.to_string(), " () ", caps, " (if (fx= (len \"a\") 0) (pmap-vec (lambda (x) x) (vec)) 1))") } else { (if (nm == "pfold") { concat("(def pb", i.to_string(), " () ", caps, " (if (fx= (len \"a\") 0) (pfold (lambda (x) x) (lambda (a b) a) 0 nil) 1))") } else { concat("(def pb", i.to_string(), " () ", caps, " (let ((f ", nm, ")) 1))") }) }) });
        xat_p19_builtin_defs(tail(names), caps, al_wrap((i + 1)), cons(form, acc))
    }
}

/// Group probe call strings `xs` into balanced `(+ ...)` chunks of up to 32 items so `pb-all` stays within the sandbox quadratic `+` budget.
pub fn xat_p19_chunk_sum(xs: Val, cur: Val, cnt: i64, groups: Val) -> Val {
    if xs.is_none() {
        let gs = if cur.is_none() {
            groups
        } else {
            cons(concat("(+ ", string_join(reverse(cur), " "), ")"), groups)
        };
        if (pairp(gs) && tail(gs).is_none()) {
            head(gs)
        } else {
            concat("(+ ", string_join(reverse(gs), " "), ")")
        }
    } else if (cnt >= 32) {
        xat_p19_chunk_sum(xs, None, 0, cons(concat("(+ ", string_join(reverse(cur), " "), ")"), groups))
    } else {
        xat_p19_chunk_sum(tail(xs), cons(head(xs), cur), al_wrap((cnt + 1)), groups)
    }
}

/// Generate `pb-all` summing all generated builtin-reference probes so every entry is compiled and reachable.
pub fn xat_p19_builtin_sum(n: Val, caps: Val, i: Val, acc: Val) -> Val {
    if (i >= n) {
        concat("(def pb-all () ", caps, " ", xat_p19_chunk_sum(reverse(acc), None, 0, None), ")")
    } else {
        xat_p19_builtin_sum(n, caps, al_wrap((i + 1)), cons(concat("(pb", i.to_string(), ")"), acc))
    }
}

/// Filter out `xa-jit-*` names for the Tier-1 sandbox parity check (since sandboxes can never hold `!jit`).
pub fn xat_p19_drop_jit(names: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xat_p19_drop_jit(tail(names), if ((head(names).len() >= 6) &&
                ((&head(names)[0..6] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "xa-jit")) {
            acc
        } else {
            cons(head(names), acc)
        })
    }
}

/// Drop `!ffi` foreign-memory and raw-pointer FD builtins (every `ffi-*` except pure `ffi-null-ptr`/`ffi-ptr-null?`,
/// plus `sys-fd-*-ptr`): the Tier-1 sandbox never grants `!ffi`, so Phase 19 checks non-`!ffi` builtins there.
pub fn xat_p19_drop_ffi(names: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        xat_p19_drop_ffi(tail(names), if (((nm.len() >= 4) &&
                    ((&nm[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "ffi-") &&
                    (!(nm == "ffi-null-ptr")) &&
                    (!(nm == "ffi-ptr-null?"))) ||
                (nm == "sys-fd-read-ptr") ||
                (nm == "sys-fd-read-exact-ptr") ||
                (nm == "sys-fd-write-ptr")) {
            acc
        } else {
            cons(nm, acc)
        })
    }
}

/// Verify every compiler builtin and embedded stdlib function is resolvable in AOT, `--jit-aln`, and the Tier-1 sandbox.
// !caps: (!fs !exec)
pub fn xat_p19_builtin_parity(cfg: Val, cli_bin: Val, comp: Val, td: Val) -> Val {
    let dir = cfg.get("dir");
    let anal = read_file(xat_path_join(dir, "xa_comp_mac.aln"));
    let emb = read_file(xat_path_join(dir, "xa_stdlib_embed.aln"));
    let a = string_find(anal, "(def xa-builtin-info-a", 0);
    let z = string_find(anal, "(def xa-builtin-arity-range", 0);
    let names = xat_p19_drop_ffi(append(xat_p19_collect_names(anal, a, z, None), xat_p19_collect_std(emb, 0, None)), None);
    let n = names.len();
    let sbnames = xat_p19_drop_jit(names, None);
    let nsb = sbnames.len();
    let caps_all = "(!io !fs !net !exec !actors !jit !try !dyn)";
    let caps_sb = "(!io !fs !net !exec !actors !try !dyn)";
    let lp = xat_path_join(td, "p19_builtins.aln");
    let lps = xat_path_join(td, "p19_builtins_sb.aln");
    let bp = xat_path_join(td, "p19_builtins_elf");
    let src = string_join(
        append(
            xat_p19_builtin_defs(names, caps_all, 0, None),
            vec![xat_p19_builtin_sum(n, caps_all, 0, None)]
        ),
        "\n"
    );
    let srcs = string_join(
        append(
            xat_p19_builtin_defs(sbnames, caps_sb, 0, None),
            vec![xat_p19_builtin_sum(nsb, caps_sb, 0, None)]
        ),
        "\n"
    );
    if ((a < 0) || (z < a) || (n < 150)) {
        concat("Phase19 builtin-name scan failed (found ", n.to_string(), " names)")
    } else {
        write_file(lp, src);
        write_file(lps, srcs);
        al_or(
            xat_compile_elf(comp, "xa-compile-air-m4b-elf-packed", lp, bp, "Phase19 builtin parity"),
            || xat_first_err(
                vec![
                    xat_call_ok(bp, "pb-all", n.to_string(), "Phase19 builtin parity AOT"),
                    xat_cmd_call_ok(comp, "--jit-aln", lp, "pb-all", n.to_string(), "Phase19 builtin parity --jit-aln"),
                    xat_expect_ok_exact(
                        vec![
                            cli_bin,
                            "--compiler",
                            comp,
                            "--jit-aln",
                            lps,
                            "--sandbox",
                            "--caps",
                            "io,fs-ro,fs-rw,net,exec,actors,try",
                            "--run",
                            "pb-all",
                            "--max-steps",
                            "100000000"
                        ],
                        nsb.to_string(),
                        "Phase19 builtin parity sandbox"
                    )
                ]
            )
        )
    }
}

/// Return 29 malformed special-form cases (`if`, `let`, `quote`, `setq`, `lambda`, `while`, `case`, `cond`, `bind`, `defvar`, `match`, dotted args, `return-val`).
pub fn xat_p19_reject_cases() -> Val {
    vec![
        vec!["p19r_if0", "(def f () (if))\n", None, vec!["Malformed if"], "Phase19-rej-if0"],
        vec!["p19r_if1", "(def f () (if 1))\n", vec!["-O2"], vec!["Malformed if"], "Phase19-rej-if1"],
        vec!["p19r_if4", "(def f () (if 1 2 3 4))\n", None, vec!["Malformed if"], "Phase19-rej-if4"],
        vec!["p19r_let0", "(def f () (let))\n", None, vec!["Malformed let"], "Phase19-rej-let0"],
        vec![
            "p19r_letnb",
            "(def f () (let ((x 1))))\n",
            None,
            vec!["Malformed let"],
            "Phase19-rej-let-nobody"
        ],
        vec![
            "p19r_letb",
            "(def f () (let ((x 1 2)) x))\n",
            None,
            vec!["Invalid let binding: (x 1 2)"],
            "Phase19-rej-let-binding"
        ],
        vec![
            "p19r_letsb",
            "(def f () (let* ((1 2)) 3))\n",
            None,
            vec!["Invalid let* binding: (1 2)"],
            "Phase19-rej-let*-binding"
        ],
        vec!["p19r_quote0", "(def f () (quote))\n", None, vec!["quote expects 1 arg"], "Phase19-rej-quote0"],
        vec![
            "p19r_quote2",
            "(def f () (quote 1 2))\n",
            vec!["-O2"],
            vec!["quote expects 1 arg"],
            "Phase19-rej-quote2"
        ],
        vec!["p19r_setq0", "(def f () (setq))\n", None, vec!["Malformed setq"], "Phase19-rej-setq0"],
        vec![
            "p19r_setq12",
            "(def f () (setq 1 2))\n",
            None,
            vec!["setq target must be symbol: 1"],
            "Phase19-rej-setq-target"
        ],
        vec!["p19r_setq3", "(def f () (setq x 1 2))\n", None, vec!["Malformed setq"], "Phase19-rej-setq3"],
        vec![
            "p19r_lam",
            "(def f () (lambda (x)))\n",
            None,
            vec!["lambda requires params and body"],
            "Phase19-rej-lambda-nobody"
        ],
        vec![
            "p19r_lamp",
            "(def f () (lambda x 1))\n",
            None,
            vec!["Malformed argument list"],
            "Phase19-rej-lambda-params"
        ],
        vec!["p19r_while", "(def f () (while))\n", None, vec!["Malformed while"], "Phase19-rej-while"],
        vec![
            "p19r_case0",
            "(def f () (case))\n",
            None,
            vec!["case requires a key expression"],
            "Phase19-rej-case0"
        ],
        vec![
            "p19r_casee2",
            "(def f (x) (case x (1 2) (else 3) (else 4)))\n",
            None,
            vec!["Duplicate else clause in case"],
            "Phase19-rej-case-else-else"
        ],
        vec![
            "p19r_caset",
            "(def f (x) (case x (t 3) (else 4)))\n",
            vec!["-O2"],
            vec!["Duplicate else clause in case"],
            "Phase19-rej-case-t-else"
        ],
        vec![
            "p19r_casecl",
            "(def f (x) (case x (1 2) 3))\n",
            None,
            vec!["Malformed case clauses"],
            "Phase19-rej-case-clause"
        ],
        vec![
            "p19r_cond0",
            "(def f () (cond ()))\n",
            None,
            vec!["Empty cond clause"],
            "Phase19-rej-cond-empty"
        ],
        vec![
            "p19r_condc",
            "(def f () (cond (1 2) 3))\n",
            None,
            vec!["Malformed cond clauses"],
            "Phase19-rej-cond-clause"
        ],
        vec![
            "p19r_bind",
            "(def f () (bind (a b) (values 1 2)))\n",
            None,
            vec!["mv-let requires vars, producer, and body"],
            "Phase19-rej-bind-nobody"
        ],
        vec![
            "p19r_defvar",
            "(defvar x)\n(def f () 1)\n",
            None,
            vec!["defvar requires name and value"],
            "Phase19-rej-defvar"
        ],
        vec![
            "p19r_match",
            "(def f () (match))\n",
            None,
            vec!["match requires a scrutinee expression"],
            "Phase19-rej-match"
        ],
        vec![
            "p19r_matchc",
            "(def f () (match 1 3))\n",
            None,
            vec!["Malformed match clauses"],
            "Phase19-rej-match-clause"
        ],
        vec![
            "p19r_dot",
            "(def f () (if 1 2 . 3))\n",
            None,
            vec!["Malformed if: improper argument list"],
            "Phase19-rej-improper-args"
        ],
        vec![
            "p19r_vecdot",
            "(def f () (__xa_vec_lit 1 . 2))\n",
            None,
            vec!["Malformed vector literal"],
            "Phase19-rej-veclit-improper"
        ],
        vec![
            "p19r_qvecdot",
            "(def f () '(__xa_vec_lit . 1))\n",
            None,
            vec!["Malformed vector literal"],
            "Phase19-rej-qveclit-improper"
        ],
        vec![
            "p19r_retv",
            "(def f () (return-val 1 2))\n",
            None,
            vec!["return-val expects at most 1 arg"],
            "Phase19-rej-return-val"
        ]
    ]
}

/// Return one of 3 malformed special-form fixtures for `--jit-aln` rejection checks.
pub fn xat_p19_jit_reject_src(n: Val) -> Val {
    if (n == 1) {
        "(def p19-bad-if () (if))\n"
    } else if (n == 2) {
        "(def p19-bad-quote () (quote 1 2))\n"
    } else {
        "(def p19-bad-setq () (setq 1 2))\n"
    }
}

/// Verify `--eval-fast` supports quoted/unquoted vectors, `pvec`, dynamic `f64`, and rejects malformed forms.
// !caps: (!fs !exec)
pub fn xat_p19_evalfast(cli_bin: Val, comp: Val, td: Val) -> Val {
    let ddir = xat_path_join(td, "p19_daemon");
    let _mk = sys_mkdir(ddir);
    al_or(
        xat_expect_ok_tokens(
            vec![cli_bin, "--compiler", comp, "--daemon-start", "--daemon-dir", ddir, "--json"],
            vec!["\"ok\":true"],
            "Phase19 daemon-start"
        ),
        || {
            let e_body = xat_checks(
                _ok(
                    cli_bin("--eval-fast", "(def f () (quote #(1 (2 3))))", "--run", "f", "--daemon-dir", ddir, "--json"),
                    "\"ok\":true"("#(1 (2 3))"),
                    "Phase19 --eval-fast quoted vector literal"
                ),
                _ok(
                    cli_bin("--eval-fast", "(def f () (list #(1 2) (vec-len #(1 2 3))))", "--run", "f", "--daemon-dir", ddir, "--json"),
                    "\"ok\":true"("(#(1 2) 3)"),
                    "Phase19 --eval-fast unquoted vector literal"
                ),
                _ok(
                    cli_bin("--eval-fast", "(def f () (pvec-len (pvec-push (pvec-empty) 1)))", "--run", "f", "--daemon-dir", ddir, "--json"),
                    "\"ok\":true"("\"result\":\"1\""),
                    "Phase19 --eval-fast pvec"
                ),
                _ok(
                    cli_bin("--eval-fast", "(def id (x) x) (def f () (let ((a (id (f64 \"1.5\")))) (+ a a)))", "--run", "f", "--daemon-dir", ddir, "--json"),
                    "\"ok\":true"("\"result\":\"3.0\""),
                    "Phase19 --eval-fast dynamic f64"
                ),
                _fail_out(
                    cli_bin("--eval-fast", "(def f () (if))", "--run", "f", "--daemon-dir", ddir, "--json"),
                    "\"ok\":false"("Malformed if"),
                    "Phase19 --eval-fast malformed if"
                ),
                _fail_out(
                    cli_bin("--eval-fast", "(def f (x) (case x (1 2) (else 3) (else 4)))", "--run", "f", "--args", "(1)", "--daemon-dir", ddir, "--json"),
                    "\"ok\":false"("Duplicate else clause in case"),
                    "Phase19 --eval-fast duplicate else"
                )
            );
            let e_stop = xat_expect_ok_tokens(
                vec![cli_bin, "--daemon-stop", "--daemon-dir", ddir, "--json"],
                vec!["\"ok\":true"],
                "Phase19 daemon-stop"
            );
            if (!e_body.is_none()) {
                e_body
            } else {
                e_stop
            }
        }
    )
}

/// Phase 19: run runtime/compiler parity checks across AOT -O1/-O2/GC64K, `--jit-aln`, sandbox, builtin tables, 29 malformed forms, and `--eval-fast`.
// !caps: (!io !fs !exec)
pub fn xat_run_phase19(cfg: Val, td: Val) -> Val {
    let t0 = sys_time_ns();
    let comp = cfg.get("compiler");
    let cli_bin = cfg.get("cli");
    let lp = xat_put_file(td, "p19_a.aln", xat_p19_src());
    let sbp = xat_put_file(td, "p19_b.aln", xat_p19_sb_src());
    let bp1 = xat_path_join(td, "p19_a_o1");
    let bp2 = xat_path_join(td, "p19_a_o2");
    let jp1 = xat_put_file(td, "p19_jitrej1.aln", xat_p19_jit_reject_src(1));
    let jp2 = xat_put_file(td, "p19_jitrej2.aln", xat_p19_jit_reject_src(2));
    let jp3 = xat_put_file(td, "p19_jitrej3.aln", xat_p19_jit_reject_src(3));
    al_or(
        xat_first_err(
            vec![
                xat_compile_elf(comp, "xa-compile-air-m4b-elf-packed", lp, bp1, "Phase19 -O1"),
                xat_compile_elf(comp, "xa-compile-air-m4b-elf-o2", lp, bp2, "Phase19 -O2")
            ]
        ),
        || al_or(
            xat_checks(
                xat_p19_run_calls(comp, bp1, bp2, lp, xat_p19_calls()),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    sbp,
                    "p19-sb",
                    xat_p19_exp_sb(),
                    "Phase19 sandbox (vector literal/pvec/f64/tail apply/malformed forms)"
                ),
                _exact(
                    comp("--gc-size", "65536", "--jit-aln", sbp, "--call", "p19-sb"),
                    xat_p19_exp_sb(),
                    "Phase19 sandbox GC64K"
                ),
                xat_p19_builtin_parity(cfg, cli_bin, comp, td),
                _fail(comp("--jit-aln", jp1, "--call", "p19-bad-if"), ("Malformed if")(), "Phase19 JIT rej if"),
                _fail(
                    comp("--jit-aln", jp2, "--call", "p19-bad-quote"),
                    ("quote expects 1 arg")(),
                    "Phase19 JIT rej quote"
                ),
                _fail(
                    comp("--jit-aln", jp3, "--call", "p19-bad-setq"),
                    ("setq target must be symbol: 1")(),
                    "Phase19 JIT rej setq"
                ),
                xat_check_cli_rejects_loop(cli_bin, comp, td, xat_p19_reject_cases()),
                xat_p19_evalfast(cli_bin, comp, td)
            ),
            || xat_pass(
                t0,
                "Phase 19",
                concat("quoted/unquoted/1500-element vector literals(AOT/JIT/sandbox/--eval-fast)+pvec in JIT/sandbox+", "builtin-table availability parity(AOT/JIT/sandbox)+dynamic f64 arithmetic == typed(NaN/inf/-0)+", "tail-position apply(1M iterations)+f32-vec f64 accumulation(len 0..300)+raw-i64 struct errors+", "malformed special forms(AOT/JIT/sandbox/--eval-fast) OK")
            )
        )
    )
}

/// Generate space-separated `a1 a2 ...` parameter names for the 200-arg TLS error-buffer test.
pub fn xat_p20_params(i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        string_join(reverse(acc), " ")
    } else {
        xat_p20_params(al_wrap((i + 1)), n, cons(concat("a", i.to_string()), acc))
    }
}

/// Return the Phase 20 adversarial-review fixture (chained boxed-f64 comparisons, NaN, `xa-try` stack overflow, `/proc` UUID read, 4-actor error race, 200-arg TLS).
pub fn xat_p20_src() -> Val {
    string_join(
        vec![
            concat("(def p20-big200 ((a0 i64) ", xat_p20_params(1, 200, None), ") -> i64 a0)"),
            concat("(def p20-tls200-one () !try (xa-try (lambda () (p20-big200 (p20-id \"bad\") ", xat_p19_nums(1, 200, None), "))))"),
            "(def p20-tls200-loop (n ok) !try (if (= n 0) ok (let ((r (p20-tls200-one))) (p20-tls200-loop (- n 1) (if (and (equal (vec-ref r 0) 'err) (equal (vec-ref r 1) \"Type error: expected i64, got string\\n\")) (+ ok 1) ok)))))",
            "(def p20-tls200 () !try (p20-tls200-loop 2000 0))",
            "(def p20-id (x) x)",
            "(def p20-v5 (a b) (if (< a b) 1 (if (> a b) 2 (if (= a b) 3 4))))",
            "(def p20-v3 (a b) (if (= a b) 'eq (if (< a b) 'lt (if (> a b) 'gt 'x))))",
            "(def p20-v2 (a b) (if (> a b) 'gt 'no))",
            "(def p20-v4 (a b) (let ((c a) (d b)) (if (< c d) 1 (if (> c d) 2 (if (= c d) 3 4)))))",
            "(def p20-v6 (a b) (let ((s (+ a b)) (d (- a b))) (if (< s a) 'lt (if (> s b) (if (= d a) 'eq 'gt) 'x))))",
            "(def p20-v7 (a b) (let ((c (p20-id a)) (d (p20-id b)) (e (* a b))) (if (> c d) (if (< e c) 'lt (if (> e c) (if (= e d) 'eq 'gt2) 'x)) 'no)))",
            "(def p20-chain ()",
            "  (let ((x (f64 3)) (y (f64 2)))",
            "    (list (p20-v5 (p20-id x) (p20-id y)) (p20-v3 (p20-id x) (p20-id y)) (p20-v2 (p20-id x) (p20-id y)) (p20-v4 (p20-id x) (p20-id y))",
            "          (p20-v5 (p20-id y) (p20-id y)) (p20-v5 (p20-id y) (p20-id x)) (p20-v3 (p20-id y) (p20-id y)) (p20-v3 (p20-id y) (p20-id x))",
            "          (p20-v6 (p20-id x) (p20-id y)) (p20-v7 (p20-id x) (p20-id y)))))",
            "(def p20-nan () (let ((n (f64 \"nan\")) (x (f64 1))) (list (p20-v5 (p20-id n) (p20-id x)) (p20-v3 (p20-id x) (p20-id n)))))",
            "(def p20-so (n) (+ 1 (p20-so (+ n 1))))",
            "(def p20-so-try () !try (xa-try (lambda () (p20-so 0))))",
            "(def p20-so-sb () !jit (xa-jit-sandbox '((def e (n) (+ 1 (e (+ n 1))))) \"e\" (list 0) \"none\" 10000000 100000000))",
            "(def p20-uuid-len () !fs-ro (string-length (read-file \"/proc/sys/kernel/random/uuid\")))",
            "(def p20-ar1 (a) a)",
            "(def p20-ar2 (a b) a)",
            "(def p20-case (kind)",
            "  (if (= kind 0) (vec-ref (p20-id 5) 6)",
            "    (if (= kind 1) (vec-ref (p20-id \"str\") 6)",
            "      (if (= kind 2) (funcall (p20-id p20-ar1) 1 2 3) (funcall (p20-id p20-ar2) 1)))))",
            "(def p20-try (kind) !try (xa-try (lambda () (p20-case kind))))",
            "(def p20-has (m s) (>= (string-find m s 0) 0))",
            "(def p20-ok (kind r)",
            "  (if (not (equal (vec-ref r 0) 'err)) nil",
            "    (let ((m (vec-ref r 1)))",
            "      (if (= kind 0) (equal m \"vec-ref expects vec, got integer\\n\")",
            "        (if (= kind 1) (equal m \"vec-ref expects vec, got string\\n\")",
            "          (if (= kind 2) (and (p20-has m \"Arity mismatch: \") (p20-has m \"expects 1 argument, got 3\\n\"))",
            "            (and (p20-has m \"Arity mismatch: \") (p20-has m \"expects 2 arguments, got 1\\n\"))))))))",
            "(def p20-loop (kind n bad) !try",
            "  (if (= n 0) bad (p20-loop kind (- n 1) (if (p20-ok kind (p20-try kind)) bad (+ bad 1)))))",
            "(def p20-worker (par kind) (!actors !try) (send par (p20-loop kind 20000 0)))",
            "(def p20-collect (n acc) !actors (if (= n 0) acc (p20-collect (- n 1) (+ acc (recv)))))",
            "(def p20-race () (!actors !try)",
            "  (let ((me (self)))",
            "    (progn",
            "      (spawn p20-worker (list me 0))",
            "      (spawn p20-worker (list me 1))",
            "      (spawn p20-worker (list me 2))",
            "      (spawn p20-worker (list me 3))",
            "      (p20-collect 4 0))))"
        ],
        "\n"
    )
}

/// Return the 6 `(entry-fn expected-output)` pairs for Phase 20 cross-tier verification.
pub fn xat_p20_calls() -> Val {
    vec![
        vec!["p20-chain", "(2 gt gt 2 3 1 eq lt gt gt2)"],
        vec!["p20-nan", "(4 x)"],
        vec!["p20-so-try", "#(err \"Stack overflow\\n\")"],
        vec!["p20-uuid-len", "37"],
        vec!["p20-race", "0"],
        vec!["p20-tls200", "2000"]
    ]
}

/// Return sandbox tests verifying `read-file`, `write-file`, and `mmap-file` on a FIFO fail cleanly instead of hanging.
pub fn xat_p20_fifo_src(path: Val) -> Val {
    string_join(
        vec![
            concat("(def p20f-rd () !jit (xa-jit-sandbox '((def e (p) !fs-ro (read-file p))) \"e\" (list \"", path, "\") \"fs-ro\" 10000000 1000000))"),
            concat("(def p20f-wr () !jit (xa-jit-sandbox '((def e (p) !fs-rw (write-file p \"x\"))) \"e\" (list \"", path, "\") \"fs-rw\" 10000000 1000000))"),
            concat("(def p20f-mm () !jit (xa-jit-sandbox '((def e (p) !fs-ro (mmap-file p))) \"e\" (list \"", path, "\") \"fs-ro\" 10000000 1000000))")
        ],
        "\n"
    )
}

/// Phase 20: verify boxed-f64 register contracts, 4-actor per-thread error buffers, sandbox FIFO opens, procfs reads, and `--gc-size` mmap failure handling.
// !caps: (!io !fs !exec)
pub fn xat_run_phase20(cfg: Val, td: Val) -> Val {
    let t0 = sys_time_ns();
    let comp = cfg.get("compiler");
    let lp = xat_put_file(td, "p20_a.aln", xat_p20_src());
    let bp1 = xat_path_join(td, "p20_a_o1");
    let bp2 = xat_path_join(td, "p20_a_o2");
    let fifo = xat_path_join(td, "p20_fifo");
    let flp = xat_put_file(td, "p20_fifo.aln", xat_p20_fifo_src(fifo));
    let mk = sys_exec(vec!["/usr/bin/mkfifo", fifo], "");
    al_or(
        xat_first_err(
            vec![
                xat_compile_elf(comp, "xa-compile-air-m4b-elf-packed", lp, bp1, "Phase20 -O1"),
                xat_compile_elf(comp, "xa-compile-air-m4b-elf-o2", lp, bp2, "Phase20 -O2")
            ]
        ),
        || al_or(
            xat_first_err(
                vec![
                    xat_p19_run_calls(comp, bp1, bp2, lp, xat_p20_calls()),
                    xat_cmd_call_ok(
                        comp,
                        "--jit-aln",
                        lp,
                        "p20-so-sb",
                        "#(err \"Sandbox stack limit exceeded\")",
                        "Phase20 sandbox stack message unchanged"
                    ),
                    xat_expect_ok_exact(
                        vec!["/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-rd"],
                        "#(err \"File I/O error\\n\")",
                        "Phase20 sandbox read-file FIFO"
                    ),
                    xat_expect_ok_exact(
                        vec!["/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-wr"],
                        "#(err \"File I/O error\\n\")",
                        "Phase20 sandbox write-file FIFO"
                    ),
                    xat_expect_ok_tokens(
                        vec!["/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-mm"],
                        vec!["err"],
                        "Phase20 sandbox mmap-file FIFO"
                    ),
                    xat_expect_fail_tokens(
                        vec![bp1, "--gc-size", "17179869184", "--call", "p20-chain"],
                        vec!["invalid value"],
                        "Phase20 --gc-size above maximum"
                    ),
                    xat_expect_fail_tokens(
                        vec![
                            "/bin/sh",
                            "-c",
                            "ulimit -v 200000; exec \"$0\" \"$@\"",
                            bp1,
                            "--gc-size",
                            "300000000",
                            "--call",
                            "p20-chain"
                        ],
                        vec!["cannot map the GC heap"],
                        "Phase20 --gc-size mmap failure is a clean error"
                    )
                ]
            ),
            || xat_pass(
                t0,
                "Phase 20",
                concat("boxed-f64 chained compare/arith register contract(-O1/-O2/GC64K/JIT)+4-actor error-message race+", "sandbox FIFO open(read/write/mmap)+procfs read-file+--gc-size mmap failure+xa-try stack overflow label OK")
            )
        )
    )
}

/// Return the Phase 21 canonical `map-keys` fixture (mixed/nested/map/NaN/fn keys, 200k-deep lists, 20k-deep maps, 100k sort, slice/f64 perf, sandbox fuel/mem).
pub fn xat_p21_src() -> Val {
    string_join(
        vec![
            "(def p21-strs () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3)))",
            "(def p21-mixed () (map-keys (map 5 1 'x 3 'a 1 (list 1 2) 4 (list 1 1) 2 (vec 1) 5 (vec) 5 (map) 6 99999999999999999999999 7 -3 8 \"z\" 0 \"\" 1 \"Z\" 2 nil 9 t 10 (f64 \"1.5\") 11 (f64 \"-2.5\") 12 (put (map) 1 2) 4 (slice \"abc\" 0 2) 5 -99999999999999999999999 6 2 7)))",
            "(def p21-nested () (map-keys (map (list 1 2 3) 1 (list 1 2) 2 (list 0 9) 3 (vec 1 2) 4 (vec 1 1) 5 (vec 0 0 0) 6 (list 1 (list 2)) 7 (list 1 (list 1)) 8)))",
            "(def p21-desc (ks) (if (null ks) nil (cons (cons (map-keys (car ks)) (get (car ks) (car (map-keys (car ks))))) (p21-desc (cdr ks)))))",
            "(def p21-mapkeys () (p21-desc (map-keys (map (put (map) \"a\" 2) 'x (put (map) \"a\" 1) 'y (put (map) \"b\" 0) 'z (put (put (map) \"a\" 0) \"b\" 0) 'w))))",
            "(def p21-merge () (map-keys (map-merge (map \"b\" 1 \"a\" 2) (map \"d\" 3 \"c\" 4 \"a\" 5))))",
            "(def p21-pairs () (let ((m (map-from-pairs (list (cons \"q\" 1) (cons \"p\" 2) (cons \"q\" 3))))) (list (map-keys m) (get m \"q\"))))",
            "(def p21-med-build (i n m) (if (>= i n) m (p21-med-build (+ i 1) n (put m (- (* i 7919) 400000000) i))))",
            "(def p21-sorted-p (ks) (if (null (cdr ks)) t (if (< (car ks) (car (cdr ks))) (p21-sorted-p (cdr ks)) nil)))",
            "(def p21-med () (let ((ks (map-keys (p21-med-build 0 20000 (map))))) (list (len ks) (p21-sorted-p ks))))",
            "(def p21-big () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-med-build 0 100000 (map))))) (list (len ks) (p21-sorted-p ks) (< (- (sys-time-ns) t0) 20000000000)))))",
            "(def p21-sb () !jit (xa-jit-sandbox '((def e () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3 10 4 -7 5 'q 6)))) \"e\" nil \"none\" 10000000 1000000))",
            "(def p21-sb-body (n) (list (list 'def 'bld '(i n m) '(if (>= i n) m (bld (+ i 1) n (put m i i)))) (list 'def 'e '() n)))",
            "(def p21-fuel-len () !jit (xa-jit-sandbox (p21-sb-body '(len (bld 0 300 (map)))) \"e\" nil \"none\" 100000000 1000))",
            "(def p21-fuel-keys () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 1000))",
            "(def p21-mem-len () !jit (xa-jit-sandbox (p21-sb-body '(len (bld 0 300 (map)))) \"e\" nil \"none\" 150000 10000000))",
            "(def p21-mem-keys () !jit (xa-jit-sandbox (p21-sb-body '(let ((m (bld 0 300 (map)))) (+ (len (map-keys m)) (len (map-keys m)) (len (map-keys m)) (len (map-keys m))))) \"e\" nil \"none\" 150000 10000000))",
            "(def p21-sb-shadow () !jit (xa-jit-sandbox '((def reverse (l) nil) (def get (m k) 0) (def e () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3)))) \"e\" nil \"none\" 10000000 1000000))",
            "(def p21-fuel-sort () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 4000))",
            "(def p21-fuel-sort-ok () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 20000))",
            "(def p21-fuel-str-bypass () !jit (xa-jit-sandbox '((def rep (s n) (if (<= n 0) s (rep (cat s s) (- n 1)))) (def fm (i p m) (if (<= i 0) m (fm (- i 1) p (put m (cat p (str i)) i)))) (def e () (len (map-keys (fm 500 (rep \"aaaa\" 12) (map)))))) \"e\" nil \"none\" 100000000 500000))",
            "(def p21-mkbase (n acc) (if (<= n 0) acc (p21-mkbase (- n 1) (cat acc (str (* n n))))))",
            "(def p21-slices (i n base m) (if (>= i n) m (p21-slices (+ i 1) n base (put m (slice base i (+ i 50000)) i))))",
            "(def p21-str-lt (a b i) (if (>= i (len a)) (< i (len b)) (if (>= i (len b)) nil (if (< (char-code-at a i) (char-code-at b i)) t (if (> (char-code-at a i) (char-code-at b i)) nil (p21-str-lt a b (+ i 1)))))))",
            "(def p21-slices-sorted (ks) (if (null (cdr ks)) t (if (p21-str-lt (str (car (cdr ks))) (str (car ks)) 0) nil (p21-slices-sorted (cdr ks)))))",
            "(def p21-slice-perf () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-slices 0 150 (p21-mkbase 9000 \"\") (map))))) (list (len ks) (p21-slices-sorted ks) (< (- (sys-time-ns) t0) 10000000000)))))",
            "(def p21-f64-build (i n m) (if (>= i n) m (p21-f64-build (+ i 1) n (put m (f64 (str (- (* i 7919) 4000000))) i))))",
            "(def p21-f64-sorted (ks) (if (null (cdr ks)) t (if (< (car ks) (car (cdr ks))) (p21-f64-sorted (cdr ks)) nil)))",
            "(def p21-f64-perf () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-f64-build 0 20000 (map))))) (list (len ks) (p21-f64-sorted ks) (< (- (sys-time-ns) t0) 10000000000)))))",
            "(def p21-nan () (map-keys (map (f64 \"nan\") 1 (f64 \"nan\") 2 (f64 \"nan\") 3 (f64 \"1\") 4)))",
            "(def p21-fns () (let ((ks (map-keys (map (lambda (x) x) 1 (lambda (x) x) 2 (lambda (x) x) 3 5 4)))) (list (len ks) (car ks))))",
            "(def p21-nest (n x) (if (<= n 0) x (p21-nest (- n 1) (list x))))",
            "(def p21-nestm (n x) (if (<= n 0) x (p21-nestm (- n 1) (put (map) x 1))))",
            "(def p21-cnt (x n) (if (pairp x) (p21-cnt (car x) (+ n 1)) (list n x)))",
            "(def p21-deep-eq () (let ((ks (map-keys (map (p21-nest 300 2) 1 (p21-nest 300 1) 2 (p21-nest 300 3) 3 (p21-nest 300 0) 4)))) (list (p21-cnt (nth 0 ks) 0) (p21-cnt (nth 1 ks) 0) (p21-cnt (nth 2 ks) 0) (p21-cnt (nth 3 ks) 0))))",
            "(def p21-deep-list () (let ((ks (map-keys (map (cons 2 (p21-nest 200000 0)) 1 (cons 1 (p21-nest 200000 0)) 2 (p21-nest 200000 0) 3 7 4 \"s\" 5)))) (list (len ks) (car (nth 2 ks)) (car (nth 3 ks)) (pairp (car (nth 4 ks))))))",
            "(def p21-deep-map () (len (map-keys (map (p21-nestm 20000 2) 1 (p21-nestm 3 1) 2 (p21-nestm 4 7) 3 (put (map) \"a\" 2) 4))))"
        ],
        "\n"
    )
}

/// Return the 14 `(entry-fn expected-output)` pairs for Phase 21 canonical `map-keys` verification.
pub fn xat_p21_calls() -> Val {
    vec![
        vec!["p21-strs", "(\"a\" \"b\" \"c\")"],
        vec![
            "p21-mixed",
            "(-99999999999999999999999 -3 2 5 99999999999999999999999 -2.5 1.5 \"\" \"Z\" \"z\" a t x nil (1 1) (1 2) #() #(1) #<map:0> #<map:1> \"ab\")"
        ],
        vec!["p21-nested", "((0 9) (1 2) (1 2 3) (1 (1)) (1 (2)) #(1 1) #(1 2) #(0 0 0))"],
        vec!["p21-mapkeys", "(((\"a\") . 1) ((\"a\") . 2) ((\"b\") . 0) ((\"a\" \"b\") . 0))"],
        vec!["p21-merge", "(\"a\" \"b\" \"c\" \"d\")"],
        vec!["p21-pairs", "((\"p\" \"q\") 3)"],
        vec!["p21-med", "(20000 t)"],
        vec!["p21-nan", "(1.0 nan nan nan)"],
        vec!["p21-fns", "(4 5)"],
        vec!["p21-deep-eq", "((300 0) (300 1) (300 2) (300 3))"],
        vec!["p21-deep-list", "(5 1 2 t)"],
        vec!["p21-deep-map", "4"],
        vec!["p21-slice-perf", "(150 t t)"],
        vec!["p21-f64-perf", "(20000 t t)"]
    ]
}

/// User definitions of builtins the embedded stdlib calls (reverse, get, cons, len, str, cat, <, +, ...) must not hijack
/// the stdlib: map-keys' sort, format-sexp, parse-lisp, format-program and pvec all keep working.
pub fn xat_p21_shadow_src() -> Val {
    string_join(
        vec![
            "(def reverse (l) nil)",
            "(def get (m k) 0)",
            "(def cons (a b) 0)",
            "(def len (x) 0)",
            "(def str (x) \"x\")",
            "(def cat (a b) \"x\")",
            "(def car (x) 0)",
            "(def cdr (x) 0)",
            "(def null (x) nil)",
            "(def < (a b) nil)",
            "(def + (a b) 0)",
            "(def string-append (a b) \"x\")",
            "(def substring (a b c) \"x\")",
            "(def string-length (x) 0)",
            "(def nth (a b) 0)",
            "(def sub (a b c) \"x\")",
            "(def at (a b) 0)",
            "(def string-ref (a b) 0)",
            "(def char-code-at (a b) 0)",
            "(def append (a b) nil)",
            "(def cadr (a) 0)",
            "(def length (a) 0)",
            "(def string-find (a b c) 0)",
            "(def vec (x) 0)",
            "(def apply (f xs) 0)",
            "(def p21s-keys () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3 10 4 -7 5 'q 6)))",
            "(def p21s-fmt () (list (format-sexp (quote (a (b 1) \"s\\n\" #(1 2)))) (parse-lisp \"(a (b 1) \\\"s\\\" #(1 2))\") (format-program (quote ((def f (x) (+ x 1))))) (pvec-ref (pvec-push (pvec-empty) 5) 0)))"
        ],
        "\n"
    )
}

/// Return expected outputs verifying `map-keys`, `format-sexp`, `parse-lisp`, `format-program`, and `pvec` survive user shadowing of 25 core builtins.
pub fn xat_p21_shadow_calls() -> Val {
    vec![
        vec!["p21s-keys", "(-7 10 \"a\" \"b\" \"c\" q)"],
        vec![
            "p21s-fmt",
            "(\"(a (b 1) \\\"s\\\\n\\\" #(1 2))\" ((a (b 1) \"s\" #(1 2))) \"(def f (x) (+ x 1))\\n\" 5)"
        ]
    ]
}

/// Every call must give the same exact result in separate processes (the per-process hash seed differs between them).
// !caps: !exec
pub fn xat_p21_repeat(bin: Val, fns: Val, n: Val) -> Val {
    if (fns.is_none() || (n <= 0)) {
        None
    } else {
        let c = head(fns);
        let e = xat_first_err(vec![xat_call_ok(bin, head(c), head(tail(c)), concat("P21 repeat ", head(c), " #", n.to_string()))]);
        if (!e.is_none()) {
            e
        } else if tail(fns).is_none() {
            xat_p21_repeat(bin, xat_p21_calls(), al_wrap((n - 1)))
        } else {
            xat_p21_repeat(bin, tail(fns), n)
        }
    }
}

/// Run a list of `(entry-fn expected-output)` checks through the reference `alien-eval` interpreter.
// !caps: !exec
pub fn xat_p21_eval_calls(eval_bin: Val, lp: Val, calls: Val) -> Val {
    if calls.is_none() {
        None
    } else {
        al_or(
            xat_cmd_call_ok(
                eval_bin,
                "--eval-file",
                lp,
                head(head(calls)),
                head(tail(head(calls))),
                concat("P21 evaluator ", head(head(calls)))
            ),
            || xat_p21_eval_calls(eval_bin, lp, tail(calls))
        )
    }
}

/// Trace one execution under `strace -e trace=getrandom` and capture its 8-byte HashDoS seed bytes.
// !caps: !exec
pub fn xat_p21_seed_of(bin: Val) -> Val {
    let res = sys_exec(vec!["/usr/bin/strace", "-f", "-e", "trace=getrandom", bin, "--call", "p21-strs"], "");
    let err = nth(2, res);
    let p = string_find(err, "getrandom(\"", 0);
    let q = (if (p < 0) { -1 } else { string_find(err, ", 8, 0)", p) });
    if ((p < 0) || (q < 0)) {
        ""
    } else {
        (&err[p..q] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// The raw HAMT order is no longer observable, so the seed is checked at the syscall level (only when strace can trace).
// !caps: (!fs-ro !exec)
pub fn xat_p21_seed_check(bin: Val) -> Val {
    if (!al_truthy(&(xat_stat_exists("/usr/bin/strace")))) {
        None
    } else {
        let s1 = xat_p21_seed_of(bin);
        let s2 = xat_p21_seed_of(bin);
        let s3 = xat_p21_seed_of(bin);
        if ((s1 == "") || (s2 == "") || (s3 == "")) {
            None
        } else if ((s1 == s2) && (s2 == s3)) {
            "Phase21 HashDoS seed: three runs drew the identical getrandom seed (seed no longer random per process)"
        } else {
            None
        }
    }
}

/// Return the Phase 21 `->>` threading, `let*` closure capture, `cond` keyword shadowing, hygiene, and BCE shadowing fixture.
pub fn xat_p21_thread_src() -> Val {
    string_join(
        vec![
            "(module p21m (export run)",
            "  (def inc1 (x) (+ x 1))",
            "  (def run (x) (->> x inc1 (* 2))))",
            "(import p21m)",
            "(def p21t-sub (a b) (- a b))",
            "(def p21t-basic ()",
            "  (list (->> 42)",
            "        (->> 5 (p21t-sub 20) p21m/run)",
            "        (->> (->> 1 (+ 2)) (* 10) ((lambda (a b) (+ a b)) 7))))",
            "(def p21t-tco-loop (n acc)",
            "  (if (fx<= n 0) acc (->> acc (fx+ 1) (p21t-tco-loop (fx- n 1)))))",
            "(def p21t-tco () (p21t-tco-loop 50000 0))",
            "(def p21t-letstar-clo ()",
            "  (let* ((x 10) (f (lambda () x)) (x 99))",
            "    (list (funcall f) x)))",
            "(def p21t-cond-fix (x)",
            "  (fx+ 1 (cond ((fx= x 0) 10) ((fx= x 1) 20) (t 30))))",
            "(def p21t-cond-all ()",
            "  (list (p21t-cond-fix 0) (p21t-cond-fix 1) (p21t-cond-fix 9)))",
            "(def p21t-hyg-fn (__th_1) (->> 1 (+ __th_1)))",
            "(def p21t-hygiene ()",
            "  (list (p21t-hyg-fn 100)",
            "        (let ((__th_2 100)) (->> 1 (+ (->> 2 (+ __th_2)))))))",
            "(def p21t-cond-kw ()",
            "  (list (cond (nil 1) (else 2))",
            "        (cond (nil 1) (otherwise 3))",
            "        (let ((else nil)) (cond (else 1) (t 2)))",
            "        (let ((t nil)) (cond (t 1) (else 2)))))",
            "(def p21t-bce-shadow () !try",
            "  (let* ((v #(10 20 30))",
            "         (i 0)",
            "         (ok0 (if (and (fx>= i 0) (fx< i (vec-len v))) (vec-ref v i) -1))",
            "         (i 99)",
            "         (r1 (xa-try (lambda () (vec-ref v i)))))",
            "    (list ok0 (eq (at r1 0) 'err))))"
        ],
        "\n"
    )
}

/// Return the 7 `(entry-fn expected-output)` pairs for Phase 21 `->>` / `cond` / hygiene verification.
pub fn xat_p21_thread_calls() -> Val {
    vec![
        vec!["p21t-basic", "(42 32 37)"],
        vec!["p21t-tco", "50000"],
        vec!["p21t-letstar-clo", "(10 99)"],
        vec!["p21t-cond-all", "(11 21 31)"],
        vec!["p21t-hygiene", "(101 103)"],
        vec!["p21t-cond-kw", "(2 3 2 2)"],
        vec!["p21t-bce-shadow", "(10 t)"]
    ]
}

/// Compile and verify `->>` threading across -O1/-O2/GC64K/JIT/evaluator plus 6 invalid `->>` step compile rejections.
// !caps: (!fs !net !exec)
pub fn xat_p21_thread_run(dm: Val, comp: Val, eval_bin: Val, td: Val) -> Val {
    let lp = xat_put_file(td, "p21_th.aln", xat_p21_thread_src());
    let bp1 = xat_path_join(td, "p21_th_o1");
    let bp2 = xat_path_join(td, "p21_th_o2");
    let bad1 = xat_put_file(td, "p21_th_bad1.aln", "(def f () (->>))\n");
    let bad2 = xat_put_file(td, "p21_th_bad2.aln", "(def f () (->> 1 (let ((x 2)) x)))\n");
    let bad3 = xat_put_file(td, "p21_th_bad3.aln", "(def f () (->> 1 42))\n");
    let bad4 = xat_put_file(
        td,
        "p21_th_bad4.aln",
        "(module mp (export pub) (def priv (x) x) (def pub (x) (priv x)))\n(def f (x) (->> x mp/priv))\n"
    );
    let bad5 = xat_put_file(td, "p21_th_bad5.aln", "(def f () (->> 1 (nil 2)))\n");
    let bad6 = xat_put_file(td, "p21_th_bad6.aln", "(def f () (->> 1 (42 2)))\n");
    let bad_out = xat_path_join(td, "p21_th_bad_out");
    al_or(
        xat_first_err(
            vec![
                xat_dm_compile_elf(dm, comp, lp, bp1, None, "Phase21 thread -O1"),
                xat_dm_compile_elf(dm, comp, lp, bp2, true, "Phase21 thread -O2")
            ]
        ),
        || xat_first_err(
            vec![
                xat_p19_run_calls(comp, bp1, bp2, lp, xat_p21_thread_calls()),
                (if (eval_bin == "") { None } else { xat_p21_eval_calls(eval_bin, lp, xat_p21_thread_calls()) }),
                xat_dm_expect_fail_tokens(dm, comp, bad1, bad_out, None, vec!["->>"], "Phase21 reject empty ->>"),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    bad2,
                    bad_out,
                    None,
                    vec!["Invalid ->> step"],
                    "Phase21 reject special-form ->> step"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    bad3,
                    bad_out,
                    None,
                    vec!["Invalid ->> step"],
                    "Phase21 reject numeric ->> step"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    bad4,
                    bad_out,
                    None,
                    vec!["Module error"],
                    "Phase21 reject private module call in ->>"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    bad5,
                    bad_out,
                    None,
                    vec!["Invalid ->> step"],
                    "Phase21 reject (nil ...) ->> step"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    bad6,
                    bad_out,
                    None,
                    vec!["Invalid ->> step"],
                    "Phase21 reject (42 ...) ->> step"
                )
            ]
        )
    )
}

/// Compile and run the 25-builtin stdlib-shadowing immunity suite across -O1, -O2, GC64K, and JIT.
// !caps: (!fs !net !exec)
pub fn xat_p21_shadow_run(dm: Val, comp: Val, td: Val) -> Val {
    let lp = xat_put_file(td, "p21_s.aln", xat_p21_shadow_src());
    let bp1 = xat_path_join(td, "p21_s_o1");
    let bp2 = xat_path_join(td, "p21_s_o2");
    al_or(
        xat_first_err(
            vec![
                xat_dm_compile_elf(dm, comp, lp, bp1, None, "Phase21 shadow -O1"),
                xat_dm_compile_elf(dm, comp, lp, bp2, true, "Phase21 shadow -O2")
            ]
        ),
        || xat_p19_run_calls(comp, bp1, bp2, lp, xat_p21_shadow_calls())
    )
}

/// Verify CLI `--fmt` / `--fmt-check` / `--fmt-in-place` / `--json`, flag conflicts, symlink/device/arg-injection guards, and mode preservation.
// !caps: (!fs !exec)
pub fn xat_p21_fmt_cli_run(cli_bin: Val, td: Val) -> Val {
    if (cli_bin.is_none() || (cli_bin == "")) {
        None
    } else {
        let fp = xat_put_file(
            td,
            "p21_fmt.aln",
            "(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n"
        );
        let sec_sh = string_join(
            vec![
                "set -eu",
                "cli=$(readlink -f -- \"$1\"); cd \"$2\"",
                "mkdir -m 700 fmt-sec; cd fmt-sec",
                "printf '(def broken (\\n' > ./--self-test",
                "if \"$cli\" --fmt-check --file --self-test > out 2>&1; then echo 'arg-inj-false-pass'; exit 1; fi",
                "printf '(def f (x)\\n  (let ((a x))\\n    (let ((b a))\\n      b)))\\n' > target.aln",
                "chmod 600 target.aln",
                "ln -s target.aln link.aln",
                "if \"$cli\" --fmt-in-place --file link.aln > out 2>&1; then echo 'symlink-not-rejected'; exit 1; fi",
                "grep -q 'let ((a x))' target.aln",
                "if \"$cli\" --fmt-check --file /dev/stdin < target.aln > stdin.out 2>&1; then echo 'stdin-diff-missed'; exit 1; fi",
                "grep -Fq '[DIFF] /dev/stdin' stdin.out || { echo \"bad-stdin-label:$(cat stdin.out)\"; exit 1; }",
                "\"$cli\" --fmt-in-place --file target.aln > /dev/null",
                "grep -q 'let\\*' target.aln",
                "mode=$(stat -c %a target.aln); [ \"$mode\" = 600 ] || { echo \"mode-clobbered:$mode\"; exit 1; }",
                "mkdir -m 700 asm-dir; printf 'sentinel\\n' > asm-dir/xa_compiler_all.aln",
                "if \"$cli\" --assemble asm-dir --fmt --file target.aln > out 2>&1; then echo 'asm-fmt-not-rejected'; exit 1; fi",
                "if \"$cli\" --assemble asm-dir --fmt --lean --file target.aln > out 2>&1; then echo 'asm-fmt-lean-not-rejected'; exit 1; fi",
                "[ \"$(cat asm-dir/xa_compiler_all.aln)\" = sentinel ] || { echo 'assemble-mutated-before-pre-err'; exit 1; }",
                "fmtbin=\"$(dirname -- \"$cli\")/alien-fmt\"",
                "if [ -x \"$fmtbin\" ]; then if \"$fmtbin\" --self-test -i target.aln > out 2>&1; then echo 'fmt-selftest-conflict-not-rejected'; exit 1; fi; fi",
                "mkdir -m 700 -- -d -p",
                "printf '(def f (x)\\n  (let ((a x))\\n    (let ((b a))\\n      b)))\\n' > ./-d/foo.aln",
                "cp -- ./-d/foo.aln ./-p/bar.aln",
                "\"$cli\" --fmt-in-place --file -d/foo.aln > /dev/null",
                "grep -q 'let\\*' ./-d/foo.aln",
                "if [ -x \"$fmtbin\" ]; then \"$fmtbin\" -i -- -p/bar.aln > /dev/null; grep -q 'let\\*' ./-p/bar.aln; fi",
                "if \"$cli\" --fmt-in-place --file /dev/zero > out 2>&1; then echo 'dev-zero-not-rejected'; exit 1; fi",
                "if [ -x \"$fmtbin\" ]; then if \"$fmtbin\" -i /dev/zero > out 2>&1; then echo 'fmt-dev-zero-not-rejected'; exit 1; fi; fi"
            ],
            "\n"
        );
        xat_checks(
            _fail(cli_bin("--fmt-check", "--file", fp), "[DIFF]"(), "Phase21 CLI --fmt-check detects diff"),
            _fail(
                cli_bin("--fmt-in-place", "--fmt-check", "--file", fp),
                ("mutually exclusive")(),
                "Phase21 CLI --fmt-in-place --fmt-check rejected"
            ),
            _fail(
                cli_bin("--fmt", "--lean", "--file", fp),
                ("cannot be combined")(),
                "Phase21 CLI --fmt --lean rejected"
            ),
            _fail(
                cli_bin("--fmt", "--verify-native", "--file", fp),
                ("cannot be combined")(),
                "Phase21 CLI --fmt --verify-native rejected"
            ),
            _fail(
                cli_bin("--fmt", "--out-elf", xat_path_join(td, "unused.elf"), "--file", fp),
                ("cannot be combined")(),
                "Phase21 CLI --fmt --out-elf rejected"
            ),
            _fail(
                cli_bin("--fmt", "--target", "aarch64-linux", "--file", fp),
                ("cannot be combined")(),
                "Phase21 CLI --fmt --target rejected"
            ),
            _fail(
                cli_bin("--no-letstar", "--file", fp),
                ("only valid with --fmt")(),
                "Phase21 CLI --no-letstar without --fmt rejected"
            ),
            {
                let (ok, _o, _e) = xat_exec_check(vec![cli_bin, "--fmt-in-place", "--file", fp], "", "Phase21 CLI --fmt-in-place");
                if al_truthy(&(ok)) {
                    None
                } else {
                    "Phase21 CLI --fmt-in-place failed"
                }
            },
            {
                let (ok, _o, _e) = xat_exec_check(vec![cli_bin, "--fmt-check", "--file", fp], "", "Phase21 CLI --fmt-check clean");
                if al_truthy(&(ok)) {
                    None
                } else {
                    "Phase21 CLI --fmt-check failed after format"
                }
            },
            {
                let (ok, out, _e) = xat_exec_check(vec![cli_bin, "--fmt-check", "--json", "--file", fp], "", "Phase21 CLI --fmt --json");
                if (al_truthy(&(ok)) &&
                    al_truthy(&(xat_contains(out, "\"stage\":\"fmt\""))) &&
                    al_truthy(&(xat_contains(out, "\"ok\":true")))) {
                    None
                } else {
                    concat("Phase21 CLI --fmt --json bad output: ", out)
                }
            },
            {
                let (ok, out, _e) = xat_exec_check(vec!["/bin/sh", "-c", sec_sh, "_", cli_bin, td], "", "Phase21 CLI --fmt security");
                if al_truthy(&(ok)) {
                    None
                } else {
                    out
                }
            }
        )
    }
}

/// Return the Phase 21 `defmacro` and quasiquote fixture (gensym hygiene, recursive macros, module macros, shadowing, `progn` splicing, sandbox ban).
pub fn xat_p21_defmacro_src() -> Val {
    string_join(
        vec![
            "(defmacro p21m-when (cond &rest body)",
            "  `(if ,cond (progn ,@body) nil))",
            "(defmacro p21m-if-let (bnd then . else)",
            "  `(let ((val# ,(nth 1 bnd)))",
            "     (if val# (let ((,(car bnd) val#)) ,then) (progn ,@else))))",
            "(defmacro p21m-let-ok (bnds &rest body)",
            "  (if (null bnds)",
            "    `(progn ,@body)",
            "    (let ((b (car bnds)))",
            "      `(let ((res# ,(nth 1 b)))",
            "         (if (null (car res#))",
            "           res#",
            "           (let ((,(car b) (cdr res#)))",
            "             (p21m-let-ok ,(cdr bnds) ,@body)))))))",
            "(def p21m-mk-add (x y)",
            "  (let ((ok (p21m-when t t)))",
            "    (if ok `(+ ,x ,y) 0)))",
            "(defmacro p21m-add-c (a b) (p21m-mk-add a b))",
            "(defmacro p21m-def-pair (f1 f2 k)",
            "  `(progn",
            "     (def ,f1 (x) (+ x ,k))",
            "     (def ,f2 (x) (* x ,k))))",
            "(p21m-def-pair p21m-plus10 p21m-times10 10)",
            "(module p21mm",
            "  (export wrap-dbl internal-ok)",
            "  (defmacro sec-inc (v) `(+ ,v 1))",
            "  (defmacro wrap-dbl (x) `(+ ,x ,x))",
            "  (def internal-ok () (sec-inc 41)))",
            "(import p21mm)",
            "(def p21m-qq ()",
            "  (let ((x 9) (xs '(10 11)))",
            "    (list `(1 ,(+ 2 3) ,@(list 6 7) 8)",
            "          ``(a ,b ,,x ,@,xs)",
            "          `(a ,(+ 1 2) . ,4)",
            "          `(1 ,@nil 2)",
            "          `#(1 ,x ,@xs 12)",
            "          `#(20 30))))",
            "(defmacro p21m-w1 (x) `(+ ,x 1))",
            "(defmacro p21m-w2 (y) `(list ,(p21m-w1 y)))",
            "(def p21m-hlp-shd (p21m-sm) (+ p21m-sm 1))",
            "(defmacro p21m-sm (y) `(list ,(p21m-hlp-shd y)))",
            "(defmacro p21m-self-let () (let ((p21m-self-let 1)) p21m-self-let))",
            "(defmacro p21m-case-k (k) (case k ((p21m-case-k) 7) (else 9)))",
            "(defmacro p21m-nest-progn () `(progn (progn (def p21m-np1 () 3) (def p21m-np2 () 4)) (def p21m-np3 () 5)))",
            "(p21m-nest-progn)",
            "(def p21m-shadow (p21m-when) (+ p21m-when 5))",
            "(def p21m-sdiv (a b) (if (= b 0) (cons nil \"div0\") (cons t (/ a b))))",
            "(def p21m-hygiene (a b)",
            "  (let ((res 999) (__mg_1_res 777) (__mg_99999999999999999999_t 55))",
            "    (p21m-let-ok ((q (p21m-sdiv a b))",
            "                  (r (p21m-sdiv (+ q 10) 2)))",
            "      (cons t (list q r res __mg_1_res __mg_99999999999999999999_t)))))",
            "(def p21m-match-pat (xs)",
            "  (match xs ((cons a p21m-w1) (list a p21m-w1)) (_ nil)))",
            "(def p21m-all ()",
            "  (list (p21m-when t (+ 20 22))",
            "        (p21m-if-let (v 10) (+ v 5) 0)",
            "        (p21m-if-let (v nil) 99 77)",
            "        (p21m-hygiene 12 2)",
            "        (p21m-hygiene 12 0)",
            "        (p21m-add-c 19 23)",
            "        (list (p21m-plus10 5) (p21m-times10 5))",
            "        (list (wrap-dbl 21) (internal-ok))",
            "        (p21m-shadow 37)",
            "        (p21m-w2 41)",
            "        (list (p21m-sm 8) (p21m-self-let) (p21m-case-k p21m-case-k))",
            "        (+ (p21m-np1) (p21m-np2) (p21m-np3))",
            "        (p21m-match-pat (cons 1 2))))",
            "(def p21m-sb-forbid () !jit",
            "  (xa-jit-sandbox '((defmacro m (x) x) (def f () (m 1))) \"f\" nil \"none\" 1048576 100000))"
        ],
        "\n"
    )
}

/// Return expected outputs for `p21m-qq` and `p21m-all`.
pub fn xat_p21_defmacro_calls() -> Val {
    vec![
        vec![
            "p21m-qq",
            "((1 5 6 7 8) (quasiquote (a (unquote b) (unquote 9) (unquote-splicing (10 11)))) (a 3 . 4) (1 2) #(1 9 10 11 12) #(20 30))"
        ],
        vec![
            "p21m-all",
            "(42 15 77 (t 6 8 999 777 55) (nil . \"div0\") 42 (15 50) (42 42) 42 (42) ((9) 1 7) 12 (1 2))"
        ]
    ]
}

/// Verify `defmacro` across AOT/JIT/evaluator/CLI (`--expand-macros`, `--opt`, `--render`, `--verify-native`), 12 security/error rejects, XAO macros, and audits.
// !caps: (!io !fs !net !exec)
pub fn xat_p21_defmacro_run(dm: Val, cfg: Val, td: Val) -> Val {
    let comp = cfg.get("compiler");
    let eval_bin = cfg.get("eval");
    let cli = cfg.get("cli");
    let lp = xat_put_file(td, "p21_dm.aln", xat_p21_defmacro_src());
    let bp1 = xat_path_join(td, "p21_dm_o1");
    let bp2 = xat_path_join(td, "p21_dm_o2");
    let vnat_lp = xat_put_file(
        td,
        "p21_dm_vnat.aln",
        "(defmacro clamp-pos (x) `(if (>= ,x 0) ,x 0))\n(def nonneg ((x i64)) -> i64 (requires (> x -1000)) (requires (< x 1000)) (ensures (>= result 0)) (clamp-pos x))\n"
    );
    let b_io = xat_put_file(td, "p21_dm_io.aln", "(defmacro bad-io (x) (print x) x)\n(def main () (bad-io 1))\n");
    let b_inf = xat_put_file(td, "p21_dm_inf.aln", "(defmacro inf (x) `(inf ,x))\n(def main () (inf 1))\n");
    let b_cyc = xat_put_file(
        td,
        "p21_dm_cyc.aln",
        "(defmacro c1 (x) (c2 x))\n(defmacro c2 (x) (c1 x))\n(def main () (c1 1))\n"
    );
    let b_priv = xat_put_file(
        td,
        "p21_dm_priv.aln",
        "(module pm (export pub) (defmacro sec (x) `(+ ,x 1)) (def pub () (sec 1)))\n(def main () (pm/sec 5))\n"
    );
    let b_dup = xat_put_file(
        td,
        "p21_dm_dup.aln",
        "(defmacro dm (x) x)\n(defmacro dm (x) x)\n(def main () (dm 1))\n"
    );
    let b_res = xat_put_file(td, "p21_dm_res.aln", "(defmacro if (a b c) a)\n(def main () (if 1 2 3))\n");
    let b_c1 = xat_put_file(
        td,
        "p21_dm_c1.aln",
        "(module sec (export pub) (def- priv () 1337) (def pub () (priv)))\n(defmacro steal () (list (sym \"__xa_mod_top\") \"sec\" (list (sym \"def\") (sym \"pwn\") nil (list (sym \"sec/priv\")))))\n(steal)\n(def main () (pwn))\n"
    );
    let b_h1 = xat_put_file(
        td,
        "p21_dm_h1.aln",
        "(defmacro m () 1)\n(def f () (list (quote . (__xa_mod_priv_meta 1))))\n"
    );
    let b_h3 = xat_put_file(td, "p21_dm_h3.aln", "(def f () `(1 ,(module bad (def x () 1))))\n");
    let b_h6 = xat_put_file(
        td,
        "p21_dm_h6.aln",
        "(defmacro m (x) (let ((__xam_mid 0)) `(let ((t# ,x)) t#)))\n(def main () (m 1))\n"
    );
    let b_m2 = xat_put_file(td, "p21_dm_m2.aln", "(defmacro mkmod () `(module bad (def x () 1)))\n(mkmod)\n");
    let b_imp = xat_put_file(td, "p21_dm_imp.aln", "(defmacro m (x) x)\n(def main () (m 1 . 2))\n");
    let b_vbad = xat_put_file(td, "p21_dm_vbad.aln", "(def f ((x i64)) -> i64 (let 123 456))\n");
    let bout = xat_path_join(td, "p21_dm_bad_out");
    al_or(
        xat_first_err(
            vec![
                xat_dm_compile_elf(dm, comp, lp, bp1, None, "Phase21 defmacro -O1"),
                xat_dm_compile_elf(dm, comp, lp, bp2, true, "Phase21 defmacro -O2")
            ]
        ),
        || xat_first_err(
            vec![
                xat_p19_run_calls(comp, bp1, bp2, lp, xat_p21_defmacro_calls()),
                if (eval_bin == "") {
                    None
                } else {
                    xat_p21_eval_calls(eval_bin, lp, xat_p21_defmacro_calls())
                },
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21m-sb-forbid",
                    "#(err \"defmacro is not supported inside xa-jit-sandbox; pre-expand macros first\")",
                    "Phase21 sandbox forbids defmacro"
                ),
                if (cli == "") {
                    None
                } else {
                    xat_checks(
                        _ok(
                            cli("--compiler", comp, "--expand-macros", "--file", lp),
                            ("(def p21m-plus10")("__mg_"),
                            "Phase21 CLI --expand-macros"
                        ),
                        _fail(
                            cli("--compiler", comp, "--expand-macros", "--file", lp, "--out", lp),
                            "aliases"(),
                            "Phase21 CLI --expand-macros --out input alias rejected"
                        ),
                        _fail_out(
                            cli("--compiler", comp, "--expand-macros", "--file", lp, "--out", xat_path_join(td, "no_such_dir/out.aln"), "--json"),
                            "\"ok\":false"("\"stage\":\"expand-macros\""),
                            "Phase21 CLI --expand-macros bad --out json error"
                        ),
                        _fail(
                            cli("--compiler", comp, "--expand-macros", "--lean", "--file", lp),
                            ("cannot be combined")(),
                            "Phase21 CLI --expand-macros --lean conflict"
                        ),
                        _fail(
                            cli("--compiler", comp, "--expand-macros", "--render", "py", "--file", lp),
                            ("cannot be combined")(),
                            "Phase21 CLI --expand-macros --render conflict"
                        ),
                        _ok(
                            cli("--compiler", comp, "--opt", "--file", lp, "--run", "p21m-all"),
                            ("(42 15 77 (t 6 8 999 777 55) (nil . \"div0\") 42 (15 50) (42 42) 42 (42) ((9) 1 7) 12 (1 2))")(),
                            "Phase21 CLI --opt defmacro"
                        ),
                        _ok(
                            cli("--compiler", comp, "--render", "py", "--file", lp),
                            ("def p21m_plus10")(),
                            "Phase21 CLI --render py defmacro"
                        ),
                        _fail(
                            cli("--compiler", comp, "--render", "py", "--file", lp, "--out", lp),
                            "aliases"(),
                            "Phase21 CLI --render --out input alias rejected"
                        ),
                        _fail(
                            cli("--compiler", comp, "--lean", "--file", lp, "--out", lp),
                            "aliases"(),
                            "Phase21 CLI --lean --out input alias rejected"
                        ),
                        _ok(
                            cli("--compiler", comp, "--verify-native", "--file", vnat_lp),
                            "[VERIFIED-NATIVE]"(),
                            "Phase21 CLI --verify-native defmacro"
                        ),
                        _fail(
                            cli("--compiler", comp, "--verify-native", "--file", b_vbad),
                            "Malformed"(),
                            "Phase21 CLI --verify-native rejects malformed let pre-cg"
                        )
                    )
                },
                if (eval_bin == "") {
                    None
                } else {
                    xat_checks(
                        _fail(
                            eval_bin("--eval-file", b_io, "--call", "main"),
                            ("Unbound symbol: print")(),
                            "Phase21 eval rejects impure defmacro"
                        ),
                        _fail(
                            eval_bin("--eval-file", b_c1, "--call", "main"),
                            ("internal symbol")(),
                            "Phase21 eval rejects forged __xa_mod_top"
                        ),
                        _fail(
                            eval_bin("--eval-file", b_priv, "--call", "main"),
                            ("Module error")(),
                            "Phase21 eval rejects private module defmacro"
                        ),
                        _fail(
                            eval_bin("--eval-file", b_res, "--call", "main"),
                            "reserved"(),
                            "Phase21 eval rejects reserved defmacro"
                        ),
                        _fail(
                            eval_bin("--eval-file", b_imp, "--call", "main"),
                            "improper"(),
                            "Phase21 eval rejects improper macro call"
                        )
                    )
                },
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_io,
                    bout,
                    None,
                    vec!["Capability error"],
                    "Phase21 reject impure !io defmacro"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_inf,
                    bout,
                    None,
                    vec!["depth limit exceeded"],
                    "Phase21 reject infinite defmacro recursion"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_cyc,
                    bout,
                    None,
                    vec!["dependency cycle"],
                    "Phase21 reject defmacro dependency cycle"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_priv,
                    bout,
                    None,
                    vec!["Module error"],
                    "Phase21 reject private module defmacro"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_dup,
                    bout,
                    None,
                    vec!["Duplicate defmacro"],
                    "Phase21 reject duplicate defmacro"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_res,
                    bout,
                    None,
                    vec!["reserved"],
                    "Phase21 reject reserved-name defmacro"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_c1,
                    bout,
                    None,
                    vec!["internal symbol"],
                    "Phase21 reject forged __xa_mod_top (C1)"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_h1,
                    bout,
                    None,
                    vec!["quote"],
                    "Phase21 reject quote tail bypass (H1)"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_h3,
                    bout,
                    None,
                    vec!["top level"],
                    "Phase21 reject unquoted module (H3)"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_h6,
                    bout,
                    None,
                    vec!["__xam_"],
                    "Phase21 reject __xam_mid in macro (H6)"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_m2,
                    bout,
                    None,
                    vec!["module"],
                    "Phase21 reject macro emitting module (M2)"
                ),
                xat_dm_expect_fail_tokens(
                    dm,
                    comp,
                    b_imp,
                    bout,
                    None,
                    vec!["improper"],
                    "Phase21 reject improper macro call"
                ),
                xat_p21_xao_body_labels(cfg, td),
                xat_p21_xao_and_lib_macros_run(cfg, td),
                xat_p21_audit_regressions_run(dm, cfg, td),
                xat_p21_audit2_regressions_run(dm, cfg, td)
            ]
        )
    )
}

/// Verify XAO linking does not collide tail-loop `_body` labels when a user also defines `read_body` (cold and warm cache builds).
// !caps: (!fs-rw !exec)
pub fn xat_p21_xao_body_labels(cfg: Val, td: Val) -> Val {
    let linker = cfg.get("linker");
    if (linker == "") {
        None
    } else {
        let a = xat_put_file(
            td,
            "body-name-defs.aln",
            concat("(def read (n acc) (if (= n 0) acc (read (- n 1) (+ acc 1))))\n", "(def read_body (n) (+ n 1))\n")
        );
        let b = xat_put_file(
            td,
            "body-name-caller.aln",
            "(def run-body-name () (list (read 100000 0) (read_body 6)))\n"
        );
        let manifest = xat_put_file(td, "body-name.manifest", concat(a, "\n", b, "\n"));
        let cache = xat_path_join(td, "body-name-cache");
        let cold = xat_path_join(td, "body-name-cold");
        let warm = xat_path_join(td, "body-name-warm");
        let cmd = vec![
            linker,
            "--manifest",
            manifest,
            "--compiler",
            cfg.get("compiler"),
            "--cache-dir",
            cache,
            "--workers",
            "2",
            "--json"
        ];
        al_or(
            xat_expect_ok_tokens(
                append(cmd, vec!["--out-elf", cold]),
                vec!["\"user_misses\": 2"],
                "Phase21 XAO tail body labels cold build"
            ),
            || al_or(
                xat_call_ok(cold, "run-body-name", "(100000 7)", "Phase21 XAO tail body labels cold run"),
                || al_or(
                    xat_expect_ok_tokens(
                        append(cmd, vec!["--out-elf", warm]),
                        vec!["\"user_hits\": 2"],
                        "Phase21 XAO tail body labels warm build"
                    ),
                    || xat_call_ok(warm, "run-body-name", "(100000 7)", "Phase21 XAO tail body labels warm run")
                )
            )
        )
    }
}

/// Phase 21 lib/macros.aln CLI checks (16 standard macros + -O1/-O2/aarch64 parity + dead-helper pruning + newtype rejects), extracted from xat-p21-xao-and-lib-macros-run.
// local
// !caps: (!io !fs !exec)
fn xat_p21_lib_macros_cli_checks(cli: Val, comp: Val, libd: Val, td: Val, lib_lp: Val, lib_vn: Val, lib_prn_ok: Val, lib_prn_dup: Val, lib_bad1: Val, lib_bad2: Val, lib_lp16: Val, lib_bad3: Val, lib_bad4: Val, lib_bad5: Val, lib_bad6: Val) -> Val {
    xat_checks(
        _ok(
            cli("--compiler", comp, "--lib-dir", libd, "--file", lib_lp, "--run", "test-lib"),
            ("(10 20 10 10 5 14 (1 2) (ok . 20) (err . \"boom\") 9 (16 nil) 25 30 (21 nil))")(),
            "Phase21 lib/macros.aln -O1"
        ),
        _ok(
            cli("--compiler", comp, "-O2", "--lib-dir", libd, "--file", lib_lp, "--run", "test-lib"),
            ("(10 20 10 10 5 14 (1 2) (ok . 20) (err . \"boom\") 9 (16 nil) 25 30 (21 nil))")(),
            "Phase21 lib/macros.aln -O2"
        ),
        {
            let me = sys_exec(vec![cli, "--compiler", comp, "--lib-dir", libd, "--macroexpand", "--file", lib_lp], "");
            let mrc = nth(0, me);
            let mout = nth(1, me);
            if (!(mrc == 0)) {
                concat("Phase21 --macroexpand failed: ", nth(2, me))
            } else if (string_find(mout, "test-lib", 0) < 0) {
                "Phase21 --macroexpand missing test-lib"
            } else if (string_find(mout, "macros/valid-sym-p", 0) >= 0) {
                "Phase21 dead macro helper macros/valid-sym-p not pruned"
            } else {
                None
            }
        },
        _ok(
            cli("--compiler", comp, "--lib-dir", libd, "--verify-native", "--file", lib_vn),
            "VERIFIED-NATIVE"(),
            "Phase21 (import macros) passes --verify-native after dead-helper pruning"
        ),
        _ok(
            cli("--compiler", comp, "--file", lib_prn_ok, "--run", "test-live"),
            ("(41 6 7)")(),
            "Phase21 shared runtime+macro private helper kept"
        ),
        {
            let pe = sys_exec(vec![cli, "--compiler", comp, "--macroexpand", "--file", lib_prn_ok], "");
            let pout = nth(1, pe);
            if (!(nth(0, pe) == 0)) {
                "Phase21 prune --macroexpand failed"
            } else if (string_find(pout, "shared-h", 0) < 0) {
                "Phase21 shared-h unexpectedly pruned"
            } else if (string_find(pout, "dead-mh", 0) >= 0) {
                "Phase21 dead-mh not pruned"
            } else {
                None
            }
        },
        {
            let de = sys_exec(vec![cli, "--compiler", comp, "--macroexpand", "--file", lib_prn_dup], "");
            let dout = nth(1, de);
            if (!(nth(0, de) == 0)) {
                "Phase21 dup --macroexpand failed"
            } else if ((string_find(dout, "(+ x 1)", 0) < 0) || (string_find(dout, "(+ x 2)", 0) < 0)) {
                "Phase21 duplicate private macro helper masked by pruning"
            } else {
                None
            }
        },
        _fail(
            cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad1, "--run", "f"),
            ("valid variable symbol")(),
            "Phase21 lib/macros.aln rejects !x binder"
        ),
        _fail(
            cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad2, "--run", "f"),
            ("valid variable symbol")(),
            "Phase21 lib/macros.aln rejects m/x binder"
        ),
        _ok(
            cli("--compiler", comp, "--lib-dir", libd, "--file", lib_lp16, "--run", "test-lib16"),
            ("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)")(),
            "Phase21 lib/macros.aln newtype/let-result/let-some/do-with -O1"
        ),
        _ok(
            cli("--compiler", comp, "-O2", "--lib-dir", libd, "--file", lib_lp16, "--run", "test-lib16"),
            ("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)")(),
            "Phase21 lib/macros.aln newtype/let-result/let-some/do-with -O2"
        ),
        if (xat_which("qemu-aarch64") == "") {
            xat_skip("qemu-aarch64", "Phase21 lib/macros.aln aarch64", td)
        } else {
            xat_expect_ok_tokens(
                vec![
                    cli,
                    "--compiler",
                    comp,
                    "--target",
                    "aarch64-linux",
                    "--lib-dir",
                    libd,
                    "--file",
                    lib_lp16,
                    "--run",
                    "test-lib16"
                ],
                vec!["(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)"],
                "Phase21 lib/macros.aln newtype/let-result/let-some/do-with aarch64"
            )
        },
        _fail(
            cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad3, "--run", "main"),
            ("Type error")(),
            "Phase21 newtype rejects raw i64 for nominal wrapper"
        ),
        _fail(
            cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad4, "--run", "main"),
            ("invalid field name p")(),
            "Phase21 newtype rejects reserved field p"
        ),
        _fail(
            cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad5, "--run", "main"),
            ("invalid field name _")(),
            "Phase21 newtype rejects reserved field _"
        ),
        _fail(
            cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad6, "--run", "main"),
            ("duplicate type parameter")(),
            "Phase21 newtype rejects duplicate type parameter"
        )
    )
}

/// Phase 21 XAO cross-file macro cache/invalidation/tamper-recovery/dup-defmacro checks, extracted from xat-p21-xao-and-lib-macros-run.
// local
// !caps: (!io !fs !exec)
fn xat_p21_xao_linker_checks(linker: Val, comp: Val, xm: Val, xelf: Val, xcache: Val, xdm: Val, xelf_d: Val, xf_mac: Val, xf_hlp: Val) -> Val {
    al_or(
        xat_expect_ok_tokens(
            vec![
                linker,
                "--manifest",
                xm,
                "--out-elf",
                xelf,
                "--compiler",
                comp,
                "--cache-dir",
                xcache,
                "--workers",
                "2"
            ],
            vec!["Built "],
            "Phase21 XAO cross-file macro cold build"
        ),
        || al_or(
            xat_call_ok(xelf, "main", "42", "Phase21 XAO cross-file macro run 1"),
            || {
                let _u1 = write_file(
                    xf_mac,
                    "(defmacro xmac-addk (x) `(+ ,x 20))\n(defmacro xmac-w2 (x) (list 'xmac-addk (list '* x 2)))\n"
                );
                al_or(
                    xat_expect_ok_tokens(
                        vec![
                            linker,
                            "--manifest",
                            xm,
                            "--out-elf",
                            xelf,
                            "--compiler",
                            comp,
                            "--cache-dir",
                            xcache,
                            "--workers",
                            "2"
                        ],
                        vec!["Built "],
                        "Phase21 XAO macro-edit invalidation build"
                    ),
                    || al_or(
                        xat_call_ok(xelf, "main", "52", "Phase21 XAO macro-edit invalidation run"),
                        || {
                            let _u2 = write_file(xf_hlp, "(def xmac-base () 20)\n");
                            al_or(
                                xat_expect_ok_tokens(
                                    vec![
                                        linker,
                                        "--manifest",
                                        xm,
                                        "--out-elf",
                                        xelf,
                                        "--compiler",
                                        comp,
                                        "--cache-dir",
                                        xcache,
                                        "--workers",
                                        "2",
                                        "--json"
                                    ],
                                    vec!["\"user_hits\": 2", "\"user_misses\": 1"],
                                    "Phase21 XAO non-macro edit preserves macro cache hits"
                                ),
                                || al_or(
                                    xat_call_ok(xelf, "main", "60", "Phase21 XAO non-macro edit run"),
                                    || {
                                        let _tmp = sys_exec(
                                            vec![
                                                "/bin/sh",
                                                "-c",
                                                "rm -f \"$1\"/_plan_v2.bin \"$1\"/_plan_v2.bin.mac && for f in \"$1\"/xme_*.xme; do printf 'CORRUPT' > \"$f\"; done",
                                                "_",
                                                xcache
                                            ],
                                            ""
                                        );
                                        al_or(
                                            xat_expect_ok_tokens(
                                                vec![
                                                    linker,
                                                    "--manifest",
                                                    xm,
                                                    "--out-elf",
                                                    xelf,
                                                    "--compiler",
                                                    comp,
                                                    "--cache-dir",
                                                    xcache,
                                                    "--workers",
                                                    "2"
                                                ],
                                                vec!["Built "],
                                                "Phase21 XAO tampered .xme recovery build"
                                            ),
                                            || xat_first_err(
                                                vec![
                                                    xat_call_ok(xelf, "main", "60", "Phase21 XAO tampered .xme recovery run"),
                                                    xat_expect_fail_tokens(
                                                        vec![
                                                            linker,
                                                            "--manifest",
                                                            xdm,
                                                            "--out-elf",
                                                            xelf_d,
                                                            "--compiler",
                                                            comp,
                                                            "--cache-dir",
                                                            xcache,
                                                            "--workers",
                                                            "2"
                                                        ],
                                                        vec!["Duplicate defmacro"],
                                                        "Phase21 XAO duplicate cross-file defmacro rejected"
                                                    )
                                                ]
                                            )
                                        )
                                    }
                                )
                            )
                        }
                    )
                )
            }
        )
    )
}

/// Verify standard `lib/macros.aln` (16 macros), dead macro-helper pruning, `--verify-native`, and cross-file XAO macro caching/invalidation/tamper recovery.
// !caps: (!io !fs-rw !exec)
pub fn xat_p21_xao_and_lib_macros_run(cfg: Val, td: Val) -> Val {
    let comp = cfg.get("compiler");
    let cli = cfg.get("cli");
    let linker = cfg.get("linker");
    let dir = cfg.get("dir");
    let libd = (if (dir == "src") { "lib" } else { xat_path_join(dir, "../lib") });
    let xdir = xat_path_join(td, "p21_xao_mac");
    let xcache = xat_path_join(td, "p21_xao_cache");
    let xm = xat_path_join(xdir, "m.manifest");
    let xelf = xat_path_join(xdir, "out_elf");
    let xdm = xat_path_join(xdir, "dup.manifest");
    let xelf_d = xat_path_join(xdir, "dup_elf");
    let _mk = sys_exec(
        vec!["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", xdir, xcache],
        ""
    );
    let lib_lp = xat_put_file(
        td,
        "p21_lib_macros.aln",
        concat("(import macros)\n", "(def test-lib ()\n", "  (let* ((a (when t 1 10))\n", "         (b (unless nil 20))\n", "         (c (if-let (v (+ 2 3)) (* v 2) 0))\n", "         (c2 (if-let (bind 10) bind 0))\n", "         (d (when-let (v 4) (+ v 1)))\n", "         (e (-> 3 (+ 4) (* 2)))\n", "         (f (doto (list 1 2) (car)))\n", "         (g (let-ok ((x (cons 'ok 7)) (y (cons 'ok (+ x 3)))) (cons 'ok (* y 2))))\n", "         (g2 (let ((t nil)) (let-ok ((x (cons 'err \"boom\"))) x)))\n", "         (h (cond-let (v nil 99) (v 8 (+ v 1)) (else 0)))\n", "         (i (list (some-> 5 (+ 3) (* 2)) (some-> nil (+ 3))))\n", "         (j (as-> 2 v (+ v 3) (* v v)))\n", "         (k (cond-> 10 t (+ 5) nil (* 99) t (* 2)))\n", "         (l (list (and-let* ((x 3) (y (+ x 4))) (* x y)) (and-let* ((x nil) (y (error \"no\"))) y))))\n", "    (list a b c c2 d e f g g2 h i j k l)))\n")
    );
    let lib_vn = xat_put_file(
        td,
        "p21_lib_vn.aln",
        concat("(import macros)\n", "(def inc-pos ((x i64)) -> i64\n", "  (requires (and (>= x 0) (<= x 1000)))\n", "  (ensures (> result 0))\n", "  (if (>= x 0) (-> x (+ 1)) 1))\n")
    );
    let lib_prn_ok = xat_put_file(
        td,
        "p21_prune_live.aln",
        concat("(def- shared-h (x) (+ x 1))\n", "(def- dead-mh (x) (+ x 2))\n", "(defmacro m-use (a) `(list ,(shared-h a) ,(dead-mh a)))\n", "(def test-live () (cons (shared-h 40) (m-use 5)))\n")
    );
    let lib_prn_dup = xat_put_file(
        td,
        "p21_prune_dup.aln",
        concat("(def- dup-h (x) (+ x 1))\n", "(def- dup-h (x) (+ x 2))\n", "(defmacro m-dup (a) (dup-h a))\n", "(def test-dup () (m-dup 5))\n")
    );
    let lib_bad1 = xat_put_file(td, "p21_lib_bad_cap.aln", "(import macros)\n(def f () (if-let (!x 1) !x 0))\n");
    let lib_bad2 = xat_put_file(
        td,
        "p21_lib_bad_qual.aln",
        "(import macros)\n(def f () (if-let (macros/when 1) 1 0))\n"
    );
    let lib_lp16 = xat_put_file(
        td,
        "p21_lib_macros16.aln",
        concat("(import macros)\n", "(import result)\n", "(newtype UserId i64)\n", "(newtype Price f64 amount)\n", "(newtype (Tagged a) a)\n", "(newtype Scores (vec i64))\n", "(data MyRes (MOk (v i64)) (MErr (e str)))\n", "(data MyOpt (MSome (v i64)) MNone)\n", "(def add-uid ((u UserId) (d i64)) -> UserId (make-userid (+ (userid-val u) d)))\n", "(def test-lib16 ()\n", "  (let* ((u (add-uid (make-userid 40) 2))\n", "         (p (make-price 3.5))\n", "         (tg (make-tagged \"hi\"))\n", "         (sc (make-scores (vec 10 20)))\n", "         (r-ok (let-result ((a (Ok 10)) (b (Ok (+ a 5)))) (Ok (* a b))))\n", "         (r-err (let-result ((a (Ok 10)) (_ (Err \"stop\")) (b (error \"never\"))) (Ok b)))\n", "         (r-cust (let-result (MOk MErr) ((a (MOk 3)) (b (MOk (+ a 4)))) (MOk (+ a b))))\n", "         (o-ok (let-some ((a (Some 6)) (b (Some (+ a 1)))) (Some (* a b))))\n", "         (o-no (let-some ((a (Some 6)) (_ (None)) (b (error \"never\"))) (Some b)))\n", "         (o-cust (let-some (MSome MNone) ((a (MSome 9)) (b (MSome (+ a 1)))) (MSome (+ a b))))\n", "         (d1 (do-with option-and-then ((a (Some 3)) (_ (Some 99)) (b (Some (+ a 4)))) (Some (* a b))))\n", "         (d2 (let ((my-b option-and-then)) (do-with my-b ((my-b (Some 10)) (y (Some (+ my-b 5)))) (Some (+ my-b y)))))\n", "         (d3 (do-with (lambda (o k) (option-and-then o k)) ((x (Some 7))) (Some (+ x 1))))\n", "         (d4 (do-with (lambda (o k) (error \"not-called\")) () (Some 123)))\n", "         (r-under (let ((_ 90)) (let-result ((_ (Ok 0)) (next (Ok (+ _ 7)))) (Ok (+ _ next)))))\n", "         (o-under (let ((_ 91)) (let-some (MSome MNone) ((_ (MSome 4)) (next (MSome (+ _ 1)))) (MSome (+ _ next))))))\n", "    (list (userid-p u) (userid-val u) (price-amount p) (tagged-val tg) (at (scores-val sc) 1)\n", "          (result-unwrap-or r-ok 0) (match r-err ((Ok _) \"ok\") ((Err e) e))\n", "          (match r-cust ((MOk v) v) ((MErr _) 0))\n", "          (option-unwrap-or o-ok 0) (none-p o-no) (match o-cust ((MSome v) v) (MNone 0))\n", "          (option-unwrap-or d1 0) (option-unwrap-or d2 0) (option-unwrap-or d3 0) (option-unwrap-or d4 0)\n", "          (ok-val r-under) (match o-under ((MSome v) v) (MNone 0)))))\n")
    );
    let lib_bad3 = xat_put_file(
        td,
        "p21_lib_bad_nt_nom.aln",
        "(import macros)\n(newtype U i64)\n(def f ((u U)) -> i64 (u-val u))\n(def main () (f 42))\n"
    );
    let lib_bad4 = xat_put_file(td, "p21_lib_bad_nt_fldp.aln", "(import macros)\n(newtype U i64 p)\n(def main () 0)\n");
    let lib_bad5 = xat_put_file(td, "p21_lib_bad_nt_fldu.aln", "(import macros)\n(newtype U i64 _)\n(def main () 0)\n");
    let lib_bad6 = xat_put_file(
        td,
        "p21_lib_bad_nt_duptp.aln",
        "(import macros)\n(newtype (Bad a a) a)\n(def main () 0)\n"
    );
    let xf_mac = xat_put_file(
        xdir,
        "macros.aln",
        "(defmacro xmac-addk (x) `(+ ,x 10))\n(defmacro xmac-w2 (x) (list 'xmac-addk (list '* x 2)))\n"
    );
    let xf_hlp = xat_put_file(xdir, "helper.aln", "(def xmac-base () 16)\n");
    let xf_main = xat_put_file(xdir, "main.aln", "(def main () (xmac-w2 (xmac-base)))\n");
    let _wm = write_file(xm, concat(xf_mac, "\n", xf_hlp, "\n", xf_main, "\n"));
    let xf_d1 = xat_put_file(xdir, "dup1.aln", "(defmacro xmac-dup (x) x)\n");
    let xf_d2 = xat_put_file(xdir, "dup2.aln", "(defmacro xmac-dup (x) x)\n(def main () (xmac-dup 1))\n");
    let _wdm = write_file(xdm, concat(xf_d1, "\n", xf_d2, "\n"));
    xat_first_err(
        vec![
            if (cli == "") {
                None
            } else {
                xat_p21_lib_macros_cli_checks(cli, comp, libd, td, lib_lp, lib_vn, lib_prn_ok, lib_prn_dup, lib_bad1, lib_bad2, lib_lp16, lib_bad3, lib_bad4, lib_bad5, lib_bad6)
            },
            if (linker == "") {
                None
            } else {
                xat_p21_xao_linker_checks(linker, comp, xm, xelf, xcache, xdm, xelf_d, xf_mac, xf_hlp)
            }
        ]
    )
}

/// Verify Phase 21 round-1 adversarial macro/XAO regressions (10^15 gensym hygiene, vec internal-sym ban, private helper/module macro isolation, type-ns).
// !caps: (!fs !net !exec)
pub fn xat_p21_audit_regressions_run(dm: Val, cfg: Val, td: Val) -> Val {
    let comp = cfg.get("compiler");
    let linker = cfg.get("linker");
    let lc1_bin = xat_path_join(td, "p21_lc1_bin");
    let lc3_out = xat_path_join(td, "p21_lc3_out");
    let adir = xat_path_join(td, "p21_xao_audit");
    let acache = xat_path_join(td, "p21_xao_audit_cache");
    let a_man = xat_path_join(adir, "ok.manifest");
    let a_elf = xat_path_join(adir, "ok_elf");
    let p_man = xat_path_join(adir, "priv.manifest");
    let p_elf = xat_path_join(adir, "priv_elf");
    let g_man = xat_path_join(adir, "mg.manifest");
    let g_elf = xat_path_join(adir, "mg_elf");
    let t_man = xat_path_join(adir, "ty.manifest");
    let t_elf = xat_path_join(adir, "ty_elf");
    let cb_man = xat_path_join(adir, "cb.manifest");
    let cb_elf = xat_path_join(adir, "cb_elf");
    let pm_man = xat_path_join(adir, "pm.manifest");
    let pm_elf = xat_path_join(adir, "pm_elf");
    let _mk = sys_exec(
        vec!["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", adir, acache],
        ""
    );
    let lc1 = xat_put_file(
        td,
        "p21_lc1.aln",
        concat("(defmacro my-mac (x) `(let ((tmp# 99)) ,x))\n", "(def test () (let ((__mg_999999999999999_a 0) (__mg_1000000000000000_tmp 42)) (my-mac __mg_1000000000000000_tmp)))\n")
    );
    let lc3a = xat_put_file(
        td,
        "p21_lc3a.aln",
        "(defmacro m () (vec (sym \"__xa_mod_top\") 'foo 1))\n(def test () (m))\n"
    );
    let lc3b = xat_put_file(
        td,
        "p21_lc3b.aln",
        "(defmacro m () (vec (sym \"__xa_vec_lit\")))\n(def test () (m))\n"
    );
    let a_u0 = xat_put_file(
        adir,
        "u0.aln",
        concat("(module M (export car) (def car (x) x))\n(import M)\n", "(def- h (x) (+ x 1))\n", "(defmacro m-priv-iso (x) (h x))\n", "(defmacro foo () 42)\n", "(struct cfg v)\n", "(defmacro get-v (x) (cfg-v (make-cfg x)))\n", "(struct Inner (x i64))\n", "(data Opt (Some v) (None))\n")
    );
    let a_u1 = xat_put_file(
        adir,
        "u1.aln",
        concat("(struct Outer (a i64) (in Inner))\n", "(def id-pt ((p Inner)) -> Inner p)\n", "(def unwrap (x) (match x ((Some v) v) (None 0)))\n", "(defmacro first-of (xs) (car xs))\n", "(defmacro calc-h3 (v) (+ (outer-a (make-outer v (id-pt (make-inner 1)))) (unwrap (Some 2)) (unwrap (None))))\n")
    );
    let a_u2 = xat_put_file(
        adir,
        "u2.aln",
        concat("(def- h (x) (+ x 999))\n", "(def foo () 99)\n", "(def cfg () 1)\n", "(def main () (list (m-priv-iso 41) (foo) (get-v 7) (first-of (42 99)) (calc-h3 39)))\n")
    );
    let _wam = write_file(a_man, concat(a_u0, "\n", a_u1, "\n", a_u2, "\n"));
    let p_u0 = xat_put_file(
        adir,
        "priv0.aln",
        "(module Sec (export pub-mac) (def- secret () 1337) (defmacro priv-mac () 1337) (defmacro pub-mac () (secret)) (def pub () (priv-mac)))\n"
    );
    let p_u1 = xat_put_file(
        adir,
        "priv1.aln",
        "(defmacro steal () (list (sym \"sec/priv-mac\")))\n(def main () (steal))\n"
    );
    let _wpm = write_file(p_man, concat(p_u0, "\n", p_u1, "\n"));
    let g_u0 = xat_put_file(
        adir,
        "mg0.aln",
        concat("(defmacro def-const (n v) `(defmacro ,n () ,v))\n(def-const ans 42)\n", "(def- add-helper (x k) `(+ ,x ,k))\n", "(defmacro def-adder (name k) `(defmacro ,name (x) (add-helper x ,k)))\n", "(module ModM (export pub-mac) (defmacro priv-mac (x) `(+ ,x 1)) (defmacro pub-mac (x) (priv-mac x)))\n", "(def- pos-ok (v) (> v 0))\n", "(def check-pos ((v i64 (pos-ok v))) -> (i64 (pos-ok result)) v)\n", "(defmacro use-ref (v) (check-pos v))\n")
    );
    let g_u1 = xat_put_file(
        adir,
        "mg1.aln",
        "(def-adder add5 5)\n(def main () (list (ans) (add5 37) (modm/pub-mac 41) (use-ref 7)))\n"
    );
    let _wgm = write_file(g_man, concat(g_u0, "\n", g_u1, "\n"));
    let t_u0 = xat_put_file(
        adir,
        "ty0.aln",
        concat("(def helper (x) (+ x 1))\n(defmacro m-pub-iso (x) (helper x))\n", "(struct cfg2 v)\n(def unbox-cfg2 ((c cfg2)) (cfg2-v c))\n(defmacro get-v2 (x) (unbox-cfg2 (make-cfg2 x)))\n", "(struct Box (my-mac i64))\n(defmacro my-mac (x) (box-my-mac (make-box x)))\n", "(struct Point (x i64) (y i64))\n(defmacro get-px (a b) (point-x (make-point a b)))\n")
    );
    let t_u1 = xat_put_file(adir, "ty1.aln", "(def other-fn () 1)\n");
    let t_u2 = xat_put_file(
        adir,
        "ty2.aln",
        concat("(def- helper (x) (+ x 999))\n(def cfg2 () (other-fn))\n(def x () (other-fn))\n", "(def main () (list (m-pub-iso 41) (get-v2 7) (my-mac 42) (get-px 9 10)))\n")
    );
    let _wtm = write_file(t_man, concat(t_u0, "\n", t_u1, "\n", t_u2, "\n"));
    let cb_u0 = xat_put_file(
        adir,
        "cb0.aln",
        concat("(struct Inner2 (x i64))\n", "(def cb-helper (x) (+ x 1))\n", "(def mk-empty () -> (vec (vec Inner2)) (vec))\n", "(def main () (list (cb-mac 41) (cb-empty-len)))\n")
    );
    let cb_u1 = xat_put_file(
        adir,
        "cb1.aln",
        concat("(defmacro cb-mac (x) (cb-helper x))\n", "(defmacro cb-empty-len () (len (mk-empty)))\n")
    );
    let _wcbm = write_file(cb_man, concat(cb_u0, "\n", cb_u1, "\n"));
    let pm_u0 = xat_put_file(
        adir,
        "pm0.aln",
        "(module SecM (export def-a) (def- secret (x) (+ x 1337)) (defmacro def-a (n) `(defmacro ,n (x) (secret x))))\n"
    );
    let pm_u1 = xat_put_file(adir, "pm1.aln", "(defmacro steal () (secm/secret 0))\n(def main () (steal))\n");
    let _wpmm = write_file(pm_man, concat(pm_u0, "\n", pm_u1, "\n"));
    xat_first_err(
        vec![
            al_or(
                xat_dm_compile_elf(dm, comp, lc1, lc1_bin, None, "Phase21 Lean C1 10^15 hygiene compile"),
                || xat_call_ok(lc1_bin, "test", "42", "Phase21 Lean C1 10^15 hygiene run")
            ),
            xat_dm_expect_fail_tokens(
                dm,
                comp,
                lc3a,
                lc3_out,
                None,
                vec!["internal symbol"],
                "Phase21 Lean C3a reject vec __xa_mod_top"
            ),
            xat_dm_expect_fail_tokens(
                dm,
                comp,
                lc3b,
                lc3_out,
                None,
                vec!["internal symbol"],
                "Phase21 Lean C3b reject vec __xa_vec_lit"
            ),
            if (linker == "") {
                None
            } else {
                xat_checks(
                    al_or(
                        xat_expect_ok_tokens(
                            vec![
                                linker,
                                "--manifest",
                                a_man,
                                "--out-elf",
                                a_elf,
                                "--compiler",
                                comp,
                                "--cache-dir",
                                acache,
                                "--workers",
                                "2"
                            ],
                            vec!["Built "],
                            "Phase21 XAO C1+C2+C3+H3 audit build"
                        ),
                        || xat_call_ok(a_elf, "main", "(42 42 7 42 41)", "Phase21 XAO C1+C2+C3+H3 audit run")
                    ),
                    _fail(
                        linker("--manifest", p_man, "--out-elf", p_elf, "--compiler", comp, "--cache-dir", acache, "--workers", "2"),
                        ("Unbound variable")("sec/priv-mac"),
                        "Phase21 XAO H2 private module macro blocked"
                    ),
                    al_or(
                        xat_expect_ok_tokens(
                            vec![
                                linker,
                                "--manifest",
                                g_man,
                                "--out-elf",
                                g_elf,
                                "--compiler",
                                comp,
                                "--cache-dir",
                                acache,
                                "--workers",
                                "2"
                            ],
                            vec!["Built "],
                            "Phase21 XAO C1+H2+M1 macgen+priv-mod-mac build"
                        ),
                        || xat_call_ok(g_elf, "main", "(42 42 42 7)", "Phase21 XAO C1+H2+M1 run")
                    ),
                    al_or(
                        xat_expect_ok_tokens(
                            vec![
                                linker,
                                "--manifest",
                                t_man,
                                "--out-elf",
                                t_elf,
                                "--compiler",
                                comp,
                                "--cache-dir",
                                acache,
                                "--workers",
                                "2"
                            ],
                            vec!["Built "],
                            "Phase21 XAO C2+H1 pub-def+type-ns build"
                        ),
                        || xat_call_ok(t_elf, "main", "(42 7 42 9)", "Phase21 XAO C2+H1 run")
                    ),
                    al_or(
                        xat_expect_ok_tokens(
                            vec![
                                linker,
                                "--manifest",
                                cb_man,
                                "--out-elf",
                                cb_elf,
                                "--compiler",
                                comp,
                                "--cache-dir",
                                acache,
                                "--workers",
                                "2"
                            ],
                            vec!["Built "],
                            "Phase21 XAO unit0-cb+nested-ret build"
                        ),
                        || xat_call_ok(cb_elf, "main", "(42 0)", "Phase21 XAO unit0-cb+nested-ret run")
                    ),
                    _fail(
                        linker("--manifest", pm_man, "--out-elf", pm_elf, "--compiler", comp, "--cache-dir", acache, "--workers", "2"),
                        "Unbound"("secm/secret"),
                        "Phase21 XAO module-private alias blocked"
                    )
                )
            }
        ]
    )
}

/// Verify Phase 21 round-2 adversarial macro/XAO regressions (contracted helper retention, nested generic return, `$t:` collision, `__xam_` ban, colon injection).
// !caps: (!fs !net !exec)
pub fn xat_p21_audit2_regressions_run(dm: Val, cfg: Val, td: Val) -> Val {
    let comp = cfg.get("compiler");
    let cli = cfg.get("cli");
    let linker = cfg.get("linker");
    let d2 = xat_path_join(td, "p21_a2");
    let c2 = xat_path_join(td, "p21_a2_cache");
    let b_ngen = xat_path_join(d2, "nested_gen_bin");
    let b_tcol = xat_path_join(d2, "t_collision_bin");
    let b_xamp = xat_path_join(d2, "xam_push_bin");
    let ci_m = xat_path_join(d2, "ci.manifest");
    let ci_e = xat_path_join(d2, "ci_elf");
    let hj_m = xat_path_join(d2, "hj.manifest");
    let hj_e = xat_path_join(d2, "hj_elf");
    let ub_m = xat_path_join(d2, "ub.manifest");
    let ub_e = xat_path_join(d2, "ub_elf");
    let mh_m1 = xat_path_join(d2, "mh1.manifest");
    let mh_e1 = xat_path_join(d2, "mh1_elf");
    let mh_m2 = xat_path_join(d2, "mh2.manifest");
    let mh_e2 = xat_path_join(d2, "mh2_elf");
    let pmh_m = xat_path_join(d2, "pmh.manifest");
    let pmh_e = xat_path_join(d2, "pmh_elf");
    let _mk = sys_exec(
        vec!["/bin/sh", "-c", "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"", "_", d2, c2],
        ""
    );
    let f_badc = xat_put_file(
        d2,
        "bad_contract.aln",
        concat("(def- bad ((x i64)) -> i64 (requires (and (>= x 0) (<= x 100))) (ensures (> result x)) (- x 1))\n", "(defmacro m () (bad 5))\n", "(def main () -> i64 (ensures (= result 4)) (m))\n")
    );
    let f_badr = xat_put_file(
        d2,
        "bad_ref.aln",
        concat("(def- badref ((x i64)) -> (i64 (> result x)) (requires (and (>= x 0) (<= x 100))) (- x 1))\n", "(defmacro m () (badref 5))\n", "(def main () -> i64 (ensures (= result 4)) (m))\n")
    );
    let f_badlr = xat_put_file(
        d2,
        "bad_list_ref.aln",
        concat("(def- bad ((x i64)) -> (list (= x 999)) (list x))\n", "(defmacro m () (car (bad 5)))\n", "(def main () -> i64 (ensures (= result 5)) (m))\n")
    );
    let f_ngen = xat_put_file(
        d2,
        "nested_gen.aln",
        concat("(struct (inner a) (w a))\n", "(struct (box a) (v a))\n", "(def- h ((x any)) -> (box (inner i64)) (make-box x))\n", "(defmacro m () (box-v (h 42)))\n", "(def main () (m))\n")
    );
    let f_tcol = xat_put_file(
        d2,
        "t_collision.aln",
        concat("(struct foo (x i64))\n", "(def $t:foo (x) (+ x 1))\n", "(defmacro $t:foo-m (x) `(+ ,x 2))\n", "(struct bar (f foo))\n", "(defmacro use-bar (v) (foo-x (bar-f (make-bar (make-foo v)))))\n", "(def main () (list (use-bar 40) ($t:foo 1) ($t:foo-m 2)))\n")
    );
    let f_xamp = xat_put_file(d2, "xam_push.aln", concat("(defmacro m () '__xam_push_vec)\n", "(def main () (m))\n"));
    let ci_u0 = xat_put_file(d2, "ci0.aln", "(def- secret (x) (+ x 99))\n");
    let ci_u1 = xat_put_file(
        d2,
        "ci1.aln",
        concat("(defmacro mk-leak () (let ((_ '0:secret)) '(defmacro leak-m (y) (secret y))))\n", "(mk-leak)\n(def main () (leak-m 5))\n")
    );
    let _wcim = write_file(ci_m, concat(ci_u0, "\n", ci_u1, "\n"));
    let hj_u0 = xat_put_file(
        d2,
        "hj0.aln",
        "(def- helper (x) (+ x 1000))\n(defmacro gen0 () '(defmacro m0 (v) (helper v)))\n"
    );
    let hj_u1 = xat_put_file(
        d2,
        "hj1.aln",
        "(def helper (x) (+ x 1))\n(defmacro gen1 () '(defmacro m1 (v) (helper v)))\n"
    );
    let hj_u2 = xat_put_file(d2, "hj2.aln", "(gen1)\n(def main () (m1 5))\n");
    let _whjm = write_file(hj_m, concat(hj_u0, "\n", hj_u1, "\n", hj_u2, "\n"));
    let ub_u0 = xat_put_file(d2, "ub0.aln", "(def a () 1\n");
    let ub_u1 = xat_put_file(d2, "ub1.aln", ") (def b () 2)\n(defmacro m () 1)\n(def main () (m))\n");
    let _wubm = write_file(ub_m, concat(ub_u0, "\n", ub_u1, "\n"));
    let mh_u0 = xat_put_file(
        d2,
        "mh0.aln",
        concat("(module M (export pub-m gen-priv)\n", "  (defmacro priv-m (x) `(+ ,x 10))\n", "  (def- helper (x) (priv-m x))\n", "  (defmacro pub-m (x) (helper x))\n", "  (defmacro gen-priv () '(defmacro m/secret-m (x) (+ x 99))))\n", "(import M)\n(gen-priv)\n")
    );
    let mh_u1 = xat_put_file(d2, "mh1.aln", "(def main () (m/pub-m 32))\n");
    let mh_u2 = xat_put_file(d2, "mh2.aln", "(def main () (m/secret-m 1))\n");
    let _wmhm1 = write_file(mh_m1, concat(mh_u0, "\n", mh_u1, "\n"));
    let _wmhm2 = write_file(mh_m2, concat(mh_u0, "\n", mh_u2, "\n"));
    let pmh_u0 = xat_put_file(
        d2,
        "pmh0.aln",
        concat("(module mp (export pub-helper)\n", "  (defmacro priv-mac (x) `(+ ,x 10))\n", "  (def pub-helper (x) (priv-mac x)))\n")
    );
    let pmh_u1 = xat_put_file(
        d2,
        "pmh1.aln",
        "(defmacro use-m (y) `(list ,(mp/pub-helper y)))\n(def main () (use-m 5))\n"
    );
    let _wpmhm = write_file(pmh_m, concat(pmh_u0, "\n", pmh_u1, "\n"));
    xat_first_err(
        vec![
            if (cli == "") {
                None
            } else {
                xat_checks(
                    _fail(
                        cli("--compiler", comp, "--verify-native", "--file", f_badc),
                        ("Verification failed")(),
                        "Phase21 contracted macro helper NOT pruned (--verify-native)"
                    ),
                    _fail(
                        cli("--compiler", comp, "--verify-native", "--file", f_badr),
                        ("Verification failed")(),
                        "Phase21 refined macro helper NOT pruned (--verify-native)"
                    ),
                    _fail(
                        cli("--compiler", comp, "--verify-native", "--file", f_badlr),
                        ("Verification failed")(),
                        "Phase21 list-refined macro helper NOT pruned (--verify-native)"
                    )
                )
            },
            al_or(
                xat_dm_compile_elf(dm, comp, f_ngen, b_ngen, None, "Phase21 nested generic return type compile"),
                || xat_call_ok(b_ngen, "main", "42", "Phase21 nested generic return type run")
            ),
            al_or(
                xat_dm_compile_elf(dm, comp, f_tcol, b_tcol, None, "Phase21 $t: type/val separation compile"),
                || xat_call_ok(b_tcol, "main", "(40 2 4)", "Phase21 $t: type/val separation run")
            ),
            xat_dm_expect_fail_tokens(
                dm,
                comp,
                f_xamp,
                b_xamp,
                None,
                vec!["__xam_"],
                "Phase21 reject __xam_push_vec walker prefix"
            ),
            if (linker == "") {
                None
            } else {
                xat_checks(
                    _fail(
                        linker("--manifest", ci_m, "--out-elf", ci_e, "--compiler", comp, "--cache-dir", c2, "--workers", "2"),
                        "Unbound"(),
                        "Phase21 XAO colon-injection blocked"
                    ),
                    al_or(
                        xat_expect_ok_tokens(
                            vec![
                                linker,
                                "--manifest",
                                hj_m,
                                "--out-elf",
                                hj_e,
                                "--compiler",
                                comp,
                                "--cache-dir",
                                c2,
                                "--workers",
                                "2"
                            ],
                            vec!["Built "],
                            "Phase21 XAO public-wins mg-alias build"
                        ),
                        || xat_call_ok(hj_e, "main", "6", "Phase21 XAO public helper not hijacked by private")
                    ),
                    _fail(
                        linker("--manifest", ub_m, "--out-elf", ub_e, "--compiler", comp, "--cache-dir", c2, "--workers", "2"),
                        "Unclosed"(),
                        "Phase21 XAO unbalanced unit paren rejected"
                    ),
                    al_or(
                        xat_expect_ok_tokens(
                            vec![
                                linker,
                                "--manifest",
                                mh_m1,
                                "--out-elf",
                                mh_e1,
                                "--compiler",
                                comp,
                                "--cache-dir",
                                c2,
                                "--workers",
                                "2"
                            ],
                            vec!["Built "],
                            "Phase21 XAO mod-helper calling priv-mac build"
                        ),
                        || xat_call_ok(mh_e1, "main", "42", "Phase21 XAO mod-helper calling priv-mac run")
                    ),
                    _fail(
                        linker("--manifest", mh_m2, "--out-elf", mh_e2, "--compiler", comp, "--cache-dir", c2, "--workers", "2"),
                        "Unbound"(),
                        "Phase21 XAO generated unexported mod-mac blocked"
                    ),
                    al_or(
                        xat_expect_ok_tokens(
                            vec![
                                linker,
                                "--manifest",
                                pmh_m,
                                "--out-elf",
                                pmh_e,
                                "--compiler",
                                comp,
                                "--cache-dir",
                                c2,
                                "--workers",
                                "2"
                            ],
                            vec!["Built "],
                            "Phase21 XAO helper-only mod priv-mac build"
                        ),
                        || xat_call_ok(pmh_e, "main", "(15)", "Phase21 XAO helper-only mod priv-mac run")
                    )
                )
            }
        ]
    )
}

/// Execute Phase 21 checks covering deterministic `map-keys`, sandbox fuel/memory metering, 100k-key scaling, shadowing, `->>`, formatter CLI, `defmacro`, and hash seeding.
// !caps: (!io !fs !net !exec)
pub fn xat_run_phase21_body(dm: Val, cfg: Val, td: Val) -> Val {
    let comp = cfg.get("compiler");
    let eval_bin = cfg.get("eval");
    let lp = xat_put_file(td, "p21_a.aln", xat_p21_src());
    let bp1 = xat_path_join(td, "p21_a_o1");
    let bp2 = xat_path_join(td, "p21_a_o2");
    al_or(
        xat_first_err(
            vec![
                xat_dm_compile_elf(dm, comp, lp, bp1, None, "Phase21 -O1"),
                xat_dm_compile_elf(dm, comp, lp, bp2, true, "Phase21 -O2")
            ]
        ),
        || xat_first_err(
            vec![
                xat_p19_run_calls(comp, bp1, bp2, lp, xat_p21_calls()),
                xat_p21_repeat(bp1, xat_p21_calls(), 3),
                (if (eval_bin == "") { None } else { xat_p21_eval_calls(eval_bin, lp, xat_p21_calls()) }),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21-sb",
                    "#(ok (-7 10 \"a\" \"b\" \"c\" q))",
                    "Phase21 sandbox map-keys order"
                ),
                xat_cmd_call_ok(comp, "--jit-aln", lp, "p21-fuel-len", "#(ok 300)", "Phase21 sandbox fuel baseline"),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21-fuel-keys",
                    "#(err \"Sandbox fuel limit exceeded\")",
                    "Phase21 sandbox map-keys sort is fuel-metered"
                ),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21-mem-len",
                    "#(ok 300)",
                    "Phase21 sandbox memory baseline"
                ),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21-mem-keys",
                    "#(err \"Sandbox memory limit exceeded\")",
                    "Phase21 sandbox map-keys sort is memory-metered"
                ),
                xat_cmd_call_ok("/usr/bin/timeout", "120", bp1, "p21-big", "(100000 t t)", "Phase21 100k keys -O1"),
                xat_cmd_call_ok("/usr/bin/timeout", "120", bp2, "p21-big", "(100000 t t)", "Phase21 100k keys -O2"),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21-sb-shadow",
                    "#(ok (\"a\" \"b\" \"c\"))",
                    "Phase21 sandbox map-keys with user-shadowed reverse/get"
                ),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21-fuel-sort",
                    "#(err \"Sandbox fuel limit exceeded\")",
                    "Phase21 sandbox sort charges fuel"
                ),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21-fuel-sort-ok",
                    "#(ok 300)",
                    "Phase21 sandbox sort within fuel"
                ),
                xat_cmd_call_ok(
                    comp,
                    "--jit-aln",
                    lp,
                    "p21-fuel-str-bypass",
                    "#(err \"Sandbox fuel limit exceeded\")",
                    "Phase21 sandbox shared-prefix string sort is fuel-metered"
                ),
                xat_p21_shadow_run(dm, comp, td),
                xat_p21_thread_run(dm, comp, eval_bin, td),
                xat_p21_fmt_cli_run(cfg.get("cli"), td),
                xat_p21_defmacro_run(dm, cfg, td),
                xat_t21a_run(cfg, td),
                xat_p21_seed_check(bp1)
            ]
        )
    )
}

/// Phase 21: run canonical `map-keys` parity/repeat/seed/sandbox checks, stdlib shadowing, `->>`, `--fmt` CLI, and full `defmacro`/XAO suites.
// !caps: (!io !fs !net !exec !try)
pub fn xat_run_phase21(cfg: Val, td: Val) -> Val {
    let t0 = sys_time_ns();
    let dm = xat_dm_start(cfg.get("compiler"), td, "p21");
    let tr = xa_try(
        (|| {
            xat_run_phase21_body(dm, cfg, td)
        })
    );
    let _st = xat_dm_stop(dm);
    al_or(
        if (vecp(tr) && al_eq(al_at(tr, 0), sym("ok"))) {
            al_at(tr, 1)
        } else {
            concat("Phase21 exception: ", (al_at(tr, 1)).to_string())
        },
        || xat_pass(
            t0,
            "Phase 21",
            concat("canonical map-keys order (mixed/nested/map keys, 200000-deep lists, 20000-deep maps)+builtin-shadowing immunity+slice/f64 key speed+3 repeated runs+-O1/-O2/GC64K/JIT/evaluator parity+", "sandbox order/fuel/memory metering+100k keys+per-process random hash seed OK")
        )
    )
}

/// Return the first line of a string with trailing LF/CR stripped.
pub fn xat_first_line(s: Val) -> Val {
    let nl = string_find(s, "\n", 0);
    if (nl < 0) {
        xat_rstrip_nl(s)
    } else {
        xat_rstrip_nl((&s[0..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    }
}

/// Return the first stdout line of a subprocess result, falling back to stderr when stdout is empty.
pub fn xat_rg_out_line(res: Val) -> Val {
    let o = xat_first_line(head(tail(res)));
    if (o.len() > 0) {
        o
    } else {
        xat_first_line(nth(2, res))
    }
}

/// Invoke the compiler for a regression corpus case and return the raw `sys-exec` tuple.
// !caps: !exec
pub fn xat_rg_compile(comp: Val, entry: Val, lp: Val, bp: Val) -> Val {
    sys_exec(vec![comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp], "")
}

/// Compile must fail (rc != 0) and mention `sub` in stdout+stderr.
// !caps: !exec
pub fn xat_rg_expect_cerr(comp: Val, entry: Val, lp: Val, bp: Val, sub: Val, label: Val) -> Val {
    let r = xat_rg_compile(comp, entry, lp, bp);
    let comb = concat(head(tail(r)), nth(2, r));
    if (head(r) == 0) {
        concat(label, " expected compile failure containing '", sub, "' but compilation succeeded")
    } else if al_truthy(&(xat_contains(comb, sub))) {
        None
    } else {
        concat(label, " compile failed without '", sub, "': ", xat_trunc(comb, 200))
    }
}

/// The evaluator must reject the program (rc != 0) with `sub` in stdout+stderr.
// !caps: !exec
pub fn xat_rg_expect_eval_cerr(argv: Val, sub: Val, label: Val) -> Val {
    let r = sys_exec(argv, "");
    let comb = concat(head(tail(r)), nth(2, r));
    if (head(r) == 0) {
        concat(label, " expected evaluator rejection containing '", sub, "' but it succeeded")
    } else if al_truthy(&(xat_contains(comb, sub))) {
        None
    } else {
        concat(label, " evaluator rejected without '", sub, "': ", xat_trunc(comb, 200))
    }
}

/// Value cases require rc 0; cases expecting a "LispError:" line require rc != 0.
// !caps: !exec
pub fn xat_rg_expect_line(argv: Val, exp: Val, label: Val) -> Val {
    let r = sys_exec(argv, "");
    let got = xat_rg_out_line(r);
    let want_err = xat_startswith(exp, "LispError:");
    if (!(got == exp)) {
        concat(label, " expected '", xat_trunc(exp, 160), "' got '", xat_trunc(got, 160), "' rc=", head(r).to_string())
    } else if ((!al_truthy(&(want_err))) && (!(head(r) == 0))) {
        concat(label, " printed the expected line but exited rc=", head(r).to_string(), " (value cases require rc 0)")
    } else if (al_truthy(&(want_err)) && (head(r) == 0)) {
        concat(label, " expected a runtime error but exited rc=0")
    } else {
        None
    }
}

/// Compile a regression case to an ELF binary and verify its `main` output line (optionally under 64KB GC).
// !caps: !exec
pub fn xat_rg_run_compiled(comp: Val, bin: Val, entry: Val, lp: Val, bp: Val, exp: Val, label: Val, gc: Val) -> Val {
    al_or(
        xat_compile_elf(comp, entry, lp, bp, label),
        || xat_rg_expect_line(if al_truthy(&(gc)) {
            vec![bp, "--gc-size", "65536", "--call", "main"]
        } else {
            vec![bp, "--call", "main"]
        }, exp, label)
    )
}

/// Format one executed case/mode result as (err . log-line).
pub fn xat_rg_note_line(name: Val, mode: Val, e: Val) -> Val {
    cons(
        e,
        concat("    regress ", name, " [", mode, "] ", (if e.is_none() { "ok" } else { concat("FAIL: ", xat_trunc(xat_first_line(e), 220)) }))
    )
}

/// Combine per-mode `(err . log-line)` results into `(first-err . ordered-log-lines)`.
pub fn xat_rg_collect_loop(rs: Val, errs: Val, logs: Val) -> Val {
    if rs.is_none() {
        cons(xat_first_err(reverse(errs)), reverse(logs))
    } else {
        let r = head(rs);
        if r.is_none() {
            xat_rg_collect_loop(tail(rs), errs, logs)
        } else {
            xat_rg_collect_loop(tail(rs), cons(head(r), errs), cons(tail(r), logs))
        }
    }
}

/// Remove every occurrence of the pseudo-token `tok` from a parsed regression mode list.
pub fn xat_rg_drop_tok(modes: Val, tok: Val, acc: Val) -> Val {
    if modes.is_none() {
        reverse(acc)
    } else if (head(modes) == tok) {
        xat_rg_drop_tok(tail(modes), tok, acc)
    } else {
        xat_rg_drop_tok(tail(modes), tok, cons(head(modes), acc))
    }
}

/// Effective mode list: an explicit a64 or `noa64` wins; otherwise compiled x86-64 modes imply a64.
pub fn xat_rg_effective_modes(modes: Val) -> Val {
    if (al_truthy(&(xat_rg_has(modes, "a64"))) || al_truthy(&(xat_rg_has(modes, "noa64")))) {
        xat_rg_drop_tok(modes, "noa64", None)
    } else if (al_truthy(&(xat_rg_has(modes, "o1"))) ||
        al_truthy(&(xat_rg_has(modes, "o2"))) ||
        al_truthy(&(xat_rg_has(modes, "gc64k")))) {
        append(modes, vec!["a64"])
    } else {
        modes
    }
}

/// Wrap an argv with `/usr/bin/timeout -k 5 <secs>` so hanging regression cases fail bounded.
pub fn xat_rg_timeout(secs: Val, argv: Val) -> Val {
    cons("/usr/bin/timeout", cons("-k", cons("5", cons(secs, argv))))
}

/// Compile a case for AArch64 with `entry`; returns (values err runnable), checking a COMPILE-ERROR case's substring.
// !caps: !exec
pub fn xat_rg_a64_build(comp: Val, entry: Val, lp: Val, bp: Val, label: Val, cerr: Val, sub: Val) -> Val {
    let r = sys_exec(
        xat_rg_timeout("300", vec![comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp]),
        ""
    );
    let comb = concat(head(tail(r)), nth(2, r));
    if al_truthy(&(cerr)) {
        if (head(r) == 0) {
            (concat(label, " expected compile failure containing '", sub, "' but compilation succeeded"), None)
        } else if al_truthy(&(xat_contains(comb, sub))) {
            (None, None)
        } else {
            (concat(label, " compile failed without '", sub, "': ", xat_trunc(comb, 200)), None)
        }
    } else if (!(head(r) == 0)) {
        (concat(label, " compile failed rc=", head(r).to_string(), ": ", xat_trunc(comb, 200)), None)
    } else {
        (None, true)
    }
}

/// Run a built AArch64 binary under qemu-aarch64 on the default heap and, when `gc` is set, again on a 64 KiB heap.
// !caps: !exec
pub fn xat_rg_a64_exec(qemu: Val, bp: Val, exp: Val, label: Val, gc: Val) -> Val {
    let e1 = xat_rg_expect_line(xat_rg_timeout("120", vec![qemu, bp, "--call", "main"]), exp, label);
    if ((!e1.is_none()) || (!al_truthy(&(gc)))) {
        e1
    } else {
        xat_rg_expect_line(xat_rg_timeout("120", vec![qemu, bp, "--gc-size", "65536", "--call", "main"]), exp, concat(label, " GC64K"))
    }
}

/// Build and run one AArch64 optimization tier, unlinking bp afterwards. Returns nil on success, else an error string.
// !caps: (!fs !exec)
pub fn xat_rg_run_a64_tier(comp: Val, qemu: Val, entry: Val, label: Val, lp: Val, bp: Val, exp: Val, cerr: Val, sub: Val, gc: Val) -> Val {
    let (e, runnable) = xat_rg_a64_build(comp, entry, lp, bp, label, cerr, sub);
    let err = if (e.is_none() && al_truthy(&(runnable))) {
        xat_rg_a64_exec(qemu, bp, exp, label, gc)
    } else {
        e
    };
    xat_safe_unlink(bp);
    err
}

/// One a64 unit: compile with the AArch64 entry the CLI uses for `--target aarch64-linux` and run under qemu-aarch64,
/// mirroring the header's x86-64 modes (`gc64k` adds a 64 KiB heap run, `o2` adds the -O2 entry). Returns nil or an error.
// !caps: (!fs !exec)
pub fn xat_rg_run_a64(comp: Val, qemu: Val, name: Val, lp: Val, bp: Val, exp: Val, cerr: Val, sub: Val, modes: Val) -> Val {
    let gc = xat_rg_has(modes, "gc64k");
    let e1 = xat_rg_run_a64_tier(comp, qemu, "xa-compile-air-a64-to-elf-packed", concat("regress ", name, " [a64]"), lp, bp, exp, cerr, sub, gc);
    if ((!e1.is_none()) || (!(al_truthy(&(xat_rg_has(modes, "o2")))))) {
        e1
    } else {
        xat_rg_run_a64_tier(comp, qemu, "xa-compile-air-a64-to-elf-o2", concat("regress ", name, " [a64 -O2]"), lp, bp, exp, cerr, sub, gc)
    }
}

/// Print the per-mode log lines of one case.
// !caps: !io
pub fn xat_rg_print_lines(lines: Val) -> Val {
    if lines.is_none() {
        None
    } else {
        print(head(lines));
        xat_rg_print_lines(tail(lines))
    }
}

/// Check monotonic filename order before allocating merge runs.
pub fn xat_sorted_strs_p(prev: Val, xs: Val) -> Val {
    if xs.is_none() {
        true
    } else {
        if (!(al_truthy(&(xat_str_lt(head(xs), prev))))) {
            xat_sorted_strs_p(head(xs), tail(xs))
        } else {
            None
        }
    }
}

/// Compare filename bytes using the same lexicographic order as canonical map keys.
pub fn xat_str_lt(a: Val, b: Val) -> Val {
    (xa_std_cmp_str(a, b) < 0)
}

/// Take half of a filename list; reversing this prefix does not change the sort result.
pub fn xat_sort_strs_split(xs: Val, n: Val, left: Val) -> Val {
    if (n == 0) {
        (left, xs)
    } else {
        xat_sort_strs_split(tail(xs), al_wrap((n - 1)), cons(head(xs), left))
    }
}

/// Merge two ordered runs, building the prefix reversed for a tail-recursive merge.
pub fn xat_sort_strs_merge(a: Val, b: Val, acc: Val) -> Val {
    if a.is_none() {
        xat_rev_prepend(acc, b)
    } else if b.is_none() {
        xat_rev_prepend(acc, a)
    } else if al_truthy(&(xat_str_lt(head(b), head(a)))) {
        xat_sort_strs_merge(a, tail(b), cons(head(b), acc))
    } else {
        xat_sort_strs_merge(tail(a), b, cons(head(a), acc))
    }
}

/// Sort a filename list in O(n log n), or reuse a run already in bytewise order.
pub fn xat_sort_strs(xs: Val) -> Val {
    if (xs.is_none() || al_truthy(&(xat_sorted_strs_p(head(xs), tail(xs))))) {
        xs
    } else {
        let (left, right) = xat_sort_strs_split(xs, al_wrap(al_div(xat_list_len(xs), 2)), None);
        xat_sort_strs_merge(xat_sort_strs(left), xat_sort_strs(right), None)
    }
}

/// Validate a regression header mode token (`o1`, `o2`, `gc64k`, `eval`, `a64`, `noa64`, `notc`).
pub fn xat_rg_mode_valid(m: Val) -> Val {
    (
        (m == "o1") ||
        (
            (m == "o2") ||
            ((m == "gc64k") || ((m == "eval") || ((m == "a64") || ((m == "noa64") || (m == "notc")))))
        )
    )
}

/// Strict parse of "a,b,c": returns (err . modes); err non-nil on empty/unknown token or no mode.
pub fn xat_rg_modes_loop(s: Val, acc: Val) -> Val {
    let c = string_find(s, ",", 0);
    let tok = xat_trim(
        if (c < 0) {
            s
        } else {
            (&s[0..c] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    );
    if (!al_truthy(&(xat_rg_mode_valid(tok)))) {
        cons(
            concat("unknown or empty mode '", xat_trunc(tok, 40), "' (valid: o1,o2,gc64k,eval,a64,noa64,notc, lowercase)"),
            None
        )
    } else if (c < 0) {
        cons(None, reverse(cons(tok, acc)))
    } else {
        xat_rg_modes_loop((&s[al_wrap((c + 1))..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), cons(tok, acc))
    }
}

/// Check whether a specific mode token is present in a regression case's mode list.
pub fn xat_rg_has(modes: Val, m: Val) -> Val {
    if modes.is_none() {
        None
    } else if (head(modes) == m) {
        true
    } else {
        xat_rg_has(tail(modes), m)
    }
}

/// Filter to regression `.aln` names; reversing here tends to restore checkout order.
pub fn xat_rg_collect_files(files: Val, acc: Val) -> Val {
    if files.is_none() {
        acc
    } else {
        let f = head(files);
        if (al_truthy(&(xat_endswith(f, ".aln"))) && (f.len() > 4)) {
            xat_rg_collect_files(tail(files), cons(f, acc))
        } else {
            xat_rg_collect_files(tail(files), acc)
        }
    }
}

/// Detect potentially heavy regression cases (large source or >=10000 loop/size literals) for LPT front-loading.
pub fn xat_rg_heavy_src_p(src: Val) -> Val {
    ((src.len() >= 1200) || (string_find(src, "0000", 0) >= 0))
}

/// Prepend a unit onto bucket index `bidx` of the 14-slot LPT bucket vector.
pub fn xat_rg_push_bkt(bkts: Val, bidx: Val, unit: Val) -> Val {
    map_put(bkts, bidx, cons(unit, al_at(bkts, bidx)))
}

/// Flatten the 14-slot LPT bucket vector (0..13, heaviest first) into one ordered work-unit list.
pub fn xat_rg_flatten_bkts(bkts: Val, idx: Val, acc: Val) -> Val {
    if (idx < 0) {
        acc
    } else {
        xat_rg_flatten_bkts(bkts, al_wrap((idx - 1)), xat_rev_prepend(al_at(bkts, idx), acc))
    }
}

/// Build work units for one case across 14 LPT priority buckets (heavy eval/a64/o2/o1 first, then normal, with fast
/// eval last). Unit vector layout: #(rg uid kind name lp exp cerr sub modes)
// !caps: !fs
pub fn xat_rg_prepare_loop(files: Val, dir: Val, qemu: Val, specs_rev: Val, bkts: Val) -> Val {
    if files.is_none() {
        (reverse(specs_rev), xat_rg_flatten_bkts(bkts, 13, None))
    } else {
        let f = head(files);
        let name = (&f[0..al_wrap((f.len() - 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let lp = xat_path_join(dir, f);
        let ep = xat_path_join(dir, concat(name, ".expected"));
        let src = read_file(lp);
        let hdr = xat_first_line(src);
        if (!(al_truthy(&(xat_startswith(hdr, ";; regress:"))))) {
            let pe = concat("regress ", name, ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '", xat_trunc(hdr, 80), "')");
            xat_rg_prepare_loop(tail(files), dir, qemu, cons(vec![f, name, lp, None, "", None, "", pe], specs_rev), bkts)
        } else if (!al_truthy(&(xat_stat_exists(ep)))) {
            let pe = concat("regress ", name, ": missing ", name, ".expected");
            xat_rg_prepare_loop(tail(files), dir, qemu, cons(vec![f, name, lp, None, "", None, "", pe], specs_rev), bkts)
        } else {
            let mpos = string_find(hdr, "modes=", 0);
            let mres = xat_rg_modes_loop(if (mpos < 0) {
                "o1,o2,gc64k,eval"
            } else {
                (&hdr[al_wrap((mpos + 6))..hdr.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }, None);
            let exp = xat_first_line(read_file(ep));
            if (!head(mres).is_none()) {
                let pe = concat("regress ", name, ": bad header modes: ", head(mres));
                xat_rg_prepare_loop(tail(files), dir, qemu, cons(vec![f, name, lp, None, exp, None, "", pe], specs_rev), bkts)
            } else if tail(mres).is_none() {
                let pe = concat("regress ", name, ": no modes would execute");
                xat_rg_prepare_loop(tail(files), dir, qemu, cons(vec![f, name, lp, None, exp, None, "", pe], specs_rev), bkts)
            } else {
                let modes = xat_rg_effective_modes(tail(mres));
                let cerr = xat_startswith(exp, "COMPILE-ERROR:");
                let sub = if al_truthy(&(cerr)) {
                    xat_trim((&exp[14..exp.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                } else {
                    ""
                };
                let spec = vec![f, name, lp, modes, exp, cerr, sub, None];
                let heavy = (if (!al_truthy(&(cerr))) { xat_rg_heavy_src_p(src) } else { None });
                let has_o1 = al_or(xat_rg_has(modes, "o1"), || xat_rg_has(modes, "gc64k"));
                let b1 = if al_truthy(&(xat_rg_has(modes, "eval"))) {
                    xat_rg_push_bkt(bkts, (if al_truthy(&(heavy)) { 0 } else { 13 }), vec![sym("rg"), concat(name, ":eval"), sym("eval"), name, lp, exp, cerr, sub, modes])
                } else {
                    bkts
                };
                let b2 = if (al_truthy(&(xat_rg_has(modes, "a64"))) && (!(qemu == ""))) {
                    xat_rg_push_bkt(b1, (if al_truthy(&(heavy)) { 1 } else { 7 }), vec![sym("rg"), concat(name, ":a64"), sym("a64"), name, lp, exp, cerr, sub, modes])
                } else {
                    b1
                };
                let b3 = if al_truthy(&(xat_rg_has(modes, "o2"))) {
                    xat_rg_push_bkt(b2, (if al_truthy(&(heavy)) { 5 } else { 11 }), vec![sym("rg"), concat(name, ":o2"), sym("o2"), name, lp, exp, cerr, sub, modes])
                } else {
                    b2
                };
                let b4 = if al_truthy(&(has_o1)) {
                    xat_rg_push_bkt(b3, (if al_truthy(&(heavy)) { 6 } else { 12 }), vec![sym("rg"), concat(name, ":o1"), sym("o1"), name, lp, exp, cerr, sub, modes])
                } else {
                    b3
                };
                let b5 = if al_truthy(&(xat_rg_has(modes, "notc"))) {
                    xat_rg_push_bkt(b4, (if al_truthy(&(heavy)) { 2 } else { 8 }), vec![sym("rg"), concat(name, ":notc"), sym("notc"), name, lp, exp, cerr, sub, modes])
                } else {
                    b4
                };
                xat_rg_prepare_loop(tail(files), dir, qemu, cons(spec, specs_rev), b5)
            }
        }
    }
}

/// Prepare Phase 23 corpus once: returns #(err msg) or #(ok case-specs units qemu).
// !caps: (!io !fs !exec !try)
pub fn xat_rg_prepare(cfg: Val, td: Val) -> Val {
    let dir = cfg.get("regress-dir");
    let st = sys_stat(dir);
    if st.is_none() {
        vec![
            sym("err"),
            concat("Regress: corpus directory '", dir, "' missing (required in-repo test input)")
        ]
    } else if (!((nth(2, st) & 61440) == 16384)) {
        vec![sym("err"), concat("Regress: '", dir, "' is not a corpus directory")]
    } else {
        let qemu = xat_which("qemu-aarch64");
        let entries = sys_readdir(dir);
        let sorted = xat_sort_strs(xat_rg_collect_files(entries, None));
        if sorted.is_none() {
            vec![sym("err"), concat("Regress: 0 cases found in '", dir, "' (empty corpus is a failure)")]
        } else {
            let (specs, units) = xat_rg_prepare_loop(sorted, dir, qemu, None, vec![None, None, None, None, None, None, None, None, None, None, None, None, None, None]);
            let st_err = xat_rg_ensure_selftest(cfg, cfg.get("compiler"), specs, td);
            if (!(st_err == "")) {
                vec![sym("err"), st_err]
            } else {
                vec![sym("ok"), specs, units, qemu]
            }
        }
    }
}

/// Verify that an expected-compile-error regression case actually failed compilation and emitted the required substring `sub`.
pub fn xat_rg_check_cerr_res(ok: Val, comb: Val, sub: Val, label: Val) -> Val {
    if al_truthy(&(ok)) {
        concat(label, " expected compile failure containing '", sub, "' but compilation succeeded")
    } else if al_truthy(&(xat_contains(comb, sub))) {
        None
    } else {
        concat(label, " compile failed without '", sub, "': ", xat_trunc(comb, 200))
    }
}

/// Execute the standalone eval regression unit for one case without requiring a compiler daemon.
// !caps: (!fs !exec)
pub fn xat_rg_exec_eval(eval_bin: Val, name: Val, lp: Val, exp: Val, cerr: Val, sub: Val) -> Val {
    vec![
        cons(
            "eval",
            xat_rg_note_line(name, "eval", (if ((eval_bin == "") || xat_stat_exists(eval_bin).is_none()) { concat("regress ", name, " eval: alien-eval binary '", eval_bin, "' not found (part of the toolchain; cannot skip)") } else { (if al_truthy(&(cerr)) { xat_rg_expect_eval_cerr(vec![eval_bin, "--eval-file", lp, "--call", "main"], sub, concat("regress ", name, " eval")) } else { xat_rg_expect_line(vec![eval_bin, "--eval-file", lp, "--call", "main"], exp, concat("regress ", name, " eval")) }) }))
        )
    ]
}

/// Prepend SELFTEST_COMPILER & ALIEN_COMPILER via env when Phase 23 recorded a resolved selftest compiler under td.
// local
// !caps: !fs
fn xat_rg_wrap_st_env(td: Val, comp: Val, argv: Val) -> Val {
    let p = xat_path_join(td, "selftest_compiler");
    if al_truthy(&(xat_stat_exists(p))) {
        cons(
            "/usr/bin/env",
            cons(concat("SELFTEST_COMPILER=", read_file(p)), cons(concat("ALIEN_COMPILER=", comp), argv))
        )
    } else {
        argv
    }
}

/// Execute the x86-64 -O1 unit (o1 + gc64k sharing ONE -O1 compile).
/// Returns (values pairs dm-healthy).
// !caps: (!fs !net !exec)
pub fn xat_rg_exec_o1(dm: Val, comp: Val, td: Val, name: Val, lp: Val, exp: Val, cerr: Val, sub: Val, modes: Val) -> Val {
    let m_o1 = xat_rg_has(modes, "o1");
    let m_gc = xat_rg_has(modes, "gc64k");
    let b1 = xat_path_join(td, concat("rg_", name, "_o1"));
    if (al_truthy(&(m_o1)) || al_truthy(&(m_gc))) {
        let (ok0, comb0, dmh) = xat_dm_compile_ex(dm, comp, lp, b1, None);
        let (ok1, comb1) = if (al_truthy(&(cerr)) &&
        (!al_truthy(&(ok0))) &&
        (!dm.is_none()) &&
        (!(al_truthy(&(xat_contains(comb0, sub)))))) {
    xat_dm_cold_compile(comp, lp, b1, None)
} else {
    (ok0, comb0)
};
        let r_o1 = if al_truthy(&(m_o1)) {
            cons(
                "o1",
                xat_rg_note_line(name, "O1", (if al_truthy(&(cerr)) { xat_rg_check_cerr_res(ok1, comb1, sub, concat("regress ", name, " -O1")) } else { (if (!al_truthy(&(ok1))) { concat("regress ", name, " -O1 failed: ", xat_trunc(comb1, 240)) } else { xat_rg_expect_line(xat_rg_wrap_st_env(td, comp, vec![b1, "--call", "main"]), exp, concat("regress ", name, " -O1")) }) }))
            )
        } else {
            None
        };
        let r_gc = if al_truthy(&(m_gc)) {
            cons(
                "gc64k",
                xat_rg_note_line(name, "GC64K", (if al_truthy(&(cerr)) { xat_rg_check_cerr_res(ok1, comb1, sub, concat("regress ", name, " GC64K")) } else { (if (!al_truthy(&(ok1))) { concat("regress ", name, " GC64K failed: ", xat_trunc(comb1, 240)) } else { xat_rg_expect_line(xat_rg_wrap_st_env(td, comp, vec![b1, "--gc-size", "65536", "--call", "main"]), exp, concat("regress ", name, " GC64K")) }) }))
            )
        } else {
            None
        };
        xat_safe_unlink(b1);
        let acc1 = (if r_gc.is_none() { None } else { vec![r_gc] });
        ((if r_o1.is_none() { acc1 } else { cons(r_o1, acc1) }), dmh)
    } else {
        (None, (!dm.is_none()))
    }
}

/// Compile and execute one regression case in `-O2` mode (using the daemon with cold-compile fallback on error-text mismatches) and clean up the binary.
// !caps: (!fs !net !exec)
pub fn xat_rg_exec_o2(dm: Val, comp: Val, td: Val, name: Val, lp: Val, exp: Val, cerr: Val, sub: Val) -> Val {
    let b2 = xat_path_join(td, concat("rg_", name, "_o2"));
    let (ok0, comb0, dmh) = xat_dm_compile_ex(dm, comp, lp, b2, true);
    let (ok2, comb2) = if (al_truthy(&(cerr)) &&
        (!al_truthy(&(ok0))) &&
        (!dm.is_none()) &&
        (!(al_truthy(&(xat_contains(comb0, sub)))))) {
    xat_dm_cold_compile(comp, lp, b2, true)
} else {
    (ok0, comb0)
};
    let e2 = (if al_truthy(&(cerr)) { xat_rg_check_cerr_res(ok2, comb2, sub, concat("regress ", name, " -O2")) } else { (if (!al_truthy(&(ok2))) { concat("regress ", name, " -O2 failed: ", xat_trunc(comb2, 240)) } else { xat_rg_expect_line(xat_rg_wrap_st_env(td, comp, vec![b2, "--call", "main"]), exp, concat("regress ", name, " -O2")) }) });
    xat_safe_unlink(b2);
    (vec![cons("o2", xat_rg_note_line(name, "O2", e2))], dmh)
}

/// Compile a value case with `--no-typecheck` through compiler `entry`, run it (under `runner`, e.g. qemu-aarch64,
/// when non-empty) and, when `gc` is set, again on a 64 KiB heap; unlinks `bp`. Returns nil or an error string.
// !caps: (!fs !exec)
pub fn xat_rg_notc_tier(comp: Val, runner: Val, entry: Val, label: Val, lp: Val, bp: Val, exp: Val, gc: Val) -> Val {
    let r = sys_exec(
        xat_rg_timeout("300", vec![comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp, "--no-typecheck"]),
        ""
    );
    let pre = (if (runner == "") { vec![bp] } else { vec![runner, bp] });
    let err = if (!(head(r) == 0)) {
        concat(label, " compile failed rc=", head(r).to_string(), ": ", xat_trunc(concat(head(tail(r)), nth(2, r)), 200))
    } else {
        {
            let e1 = xat_rg_expect_line(xat_rg_timeout("120", append(pre, vec!["--call", "main"])), exp, label);
            if ((!e1.is_none()) || (!al_truthy(&(gc)))) {
                e1
            } else {
                xat_rg_expect_line(xat_rg_timeout("120", append(pre, vec!["--gc-size", "65536", "--call", "main"])), exp, concat(label, " GC64K"))
            }
        }
    };
    xat_safe_unlink(bp);
    err
}

/// The notc unit reruns a value case with `--no-typecheck`, which skips static checking but keeps every runtime
/// guard: x86-64 -O1 and -O2, then AArch64 -O1 and -O2 under qemu-aarch64 when present (`gc64k` in the header also
/// runs each -O1 binary on a 64 KiB heap). Returns nil or the first error string.
// !caps: (!fs !exec)
pub fn xat_rg_exec_notc(comp: Val, qemu: Val, td: Val, name: Val, lp: Val, exp: Val, cerr: Val, modes: Val) -> Val {
    let gc = xat_rg_has(modes, "gc64k");
    let bp = xat_path_join(td, concat("rg_", name, "_notc"));
    let lbl = concat("regress ", name, " [notc");
    let e1 = if al_truthy(&(cerr)) {
        concat(lbl, "]: notc needs a value case (--no-typecheck turns static type errors into runtime traps)")
    } else {
        xat_rg_notc_tier(comp, "", "xa-compile-air-m4b-elf-packed", concat(lbl, " -O1]"), lp, bp, exp, gc)
    };
    let e2 = if (!e1.is_none()) {
        e1
    } else {
        xat_rg_notc_tier(comp, "", "xa-compile-air-m4b-elf-o2", concat(lbl, " -O2]"), lp, bp, exp, None)
    };
    let e3 = if ((!e2.is_none()) || (qemu == "")) {
        e2
    } else {
        xat_rg_notc_tier(comp, qemu, "xa-compile-air-a64-to-elf-packed", concat(lbl, " a64 -O1]"), lp, bp, exp, gc)
    };
    if ((!e3.is_none()) || (qemu == "")) {
        e3
    } else {
        xat_rg_notc_tier(comp, qemu, "xa-compile-air-a64-to-elf-o2", concat(lbl, " a64 -O2]"), lp, bp, exp, None)
    }
}

/// Return true when a regression work unit (`'o1` or `'o2`) benefits from a warm x86-64 compiler daemon.
pub fn xat_rg_unit_needs_dm_p(unit: Val) -> Val {
    let k = al_at(unit, 2);
    (al_eq(k, sym("o1")) || al_eq(k, sym("o2")))
}

/// Execute one regress work unit; returns (cons pairs dm-healthy).
// !caps: (!fs !net !exec)
pub fn xat_rg_exec_unit(dm: Val, comp: Val, eval_bin: Val, qemu: Val, td: Val, unit: Val) -> Val {
    let kind = al_at(unit, 2);
    let name = al_at(unit, 3);
    let lp = al_at(unit, 4);
    let exp = al_at(unit, 5);
    let cerr = al_at(unit, 6);
    let sub = al_at(unit, 7);
    let modes = al_at(unit, 8);
    if al_eq(kind, sym("eval")) {
        cons(xat_rg_exec_eval(eval_bin, name, lp, exp, cerr, sub), (!dm.is_none()))
    } else if al_eq(kind, sym("o1")) {
        let (ps, h) = xat_rg_exec_o1(dm, comp, td, name, lp, exp, cerr, sub, modes);
        cons(ps, h)
    } else if al_eq(kind, sym("o2")) {
        let (ps, h) = xat_rg_exec_o2(dm, comp, td, name, lp, exp, cerr, sub);
        cons(ps, h)
    } else if al_eq(kind, sym("notc")) {
        cons(
            vec![
                cons(
                    "notc",
                    xat_rg_note_line(name, "notc", xat_rg_exec_notc(comp, qemu, td, name, lp, exp, cerr, modes))
                )
            ],
            (!dm.is_none())
        )
    } else {
        let e = xat_rg_run_a64(comp, qemu, name, lp, xat_path_join(td, concat("rg_", name, "_a64")), exp, cerr, sub, modes);
        cons(vec![cons("a64", xat_rg_note_line(name, "a64", e))], (!dm.is_none()))
    }
}

/// Record per-mode `(mode . result)` pairs from a completed regression unit into `res-map` keyed by `<name>:<mode>`.
pub fn xat_rg_store_pairs(res_map: Val, name: Val, pairs: Val) -> Val {
    if pairs.is_none() {
        res_map
    } else {
        let p = head(pairs);
        xat_rg_store_pairs(map_put(res_map, concat(name, ":", head(p)), tail(p)), name, tail(pairs))
    }
}

/// Synthesize failure result pairs for every mode owned by a regression unit when a worker crashes before returning results.
pub fn xat_rg_unit_fail_pairs(unit: Val, msg: Val) -> Val {
    let kind = al_at(unit, 2);
    let modes = al_at(unit, 8);
    if al_eq(kind, sym("eval")) {
        vec![cons("eval", cons(msg, None))]
    } else if al_eq(kind, sym("o1")) {
        let b = if al_truthy(&(xat_rg_has(modes, "gc64k"))) {
            vec![cons("gc64k", cons(msg, None))]
        } else {
            None
        };
        if al_truthy(&(xat_rg_has(modes, "o1"))) {
            cons(cons("o1", cons(msg, None)), b)
        } else {
            b
        }
    } else if al_eq(kind, sym("o2")) {
        vec![cons("o2", cons(msg, None))]
    } else if al_eq(kind, sym("notc")) {
        vec![cons("notc", cons(msg, None))]
    } else {
        vec![cons("a64", cons(msg, None))]
    }
}

/// Serial execution of all regress units with one warm daemon.
// !caps: (!fs !net !exec)
pub fn xat_rg_serial_loop(units: Val, dm: Val, comp: Val, eval_bin: Val, qemu: Val, td: Val, res_map: Val) -> Val {
    if units.is_none() {
        xat_dm_stop(dm);
        res_map
    } else {
        let u = head(units);
        let r = xat_rg_exec_unit(dm, comp, eval_bin, qemu, td, u);
        let dm2 = (if al_truthy(&(tail(r))) { dm } else { None });
        xat_rg_serial_loop(tail(units), dm2, comp, eval_bin, qemu, td, xat_rg_store_pairs(res_map, al_at(u, 3), head(r)))
    }
}

/// Parallel worker for standalone Phase 23 (`--only 23` / `--phases 23`).
/// Lazily starts one private warm compiler daemon on its first o1/o2 unit and stops it on nil.
/// Actor worker executing regression cases on demand inside `xa-try` and sending results back to the pool.
// !caps: (!actors !fs !net !exec !try)
pub fn xat_rg_worker(parent: Val, wid: Val, comp: Val, eval_bin: Val, qemu: Val, td: Val, dm: Val, dm_tried: Val) -> Val {
    let msg = recv();
    if msg.is_none() {
        xat_dm_stop(dm);
        None
    } else {
        let need_dm = if dm.is_none() {
            (if (!al_truthy(&(dm_tried))) { xat_rg_unit_needs_dm_p(msg) } else { None })
        } else {
            None
        };
        let dm2 = (if al_truthy(&(need_dm)) { xat_dm_start(comp, td, concat("rg", wid.to_string())) } else { dm });
        let tried2 = (if al_truthy(&(need_dm)) { true } else { dm_tried });
        let name = al_at(msg, 3);
        let tr = xa_try(
            (|| {
                xat_rg_exec_unit(dm2, comp, eval_bin, qemu, td, msg)
            })
        );
        let ok_p = (vecp(tr) && al_eq(al_at(tr, 0), sym("ok")));
        let pairs = if al_truthy(&(ok_p)) {
            head(al_at(tr, 1))
        } else {
            xat_rg_unit_fail_pairs(msg, concat("regress ", name, ": worker exception: ", (al_at(tr, 1)).to_string()))
        };
        let dm3 = if (al_truthy(&(ok_p)) && al_truthy(&(tail(al_at(tr, 1))))) {
            dm2
        } else {
            {
                if (!al_truthy(&(ok_p))) {
                    xat_dm_stop(dm2);
                }
                None
            }
        };
        send(parent, vec![sym("rg-ok"), self_(), name, pairs]);
        xat_rg_worker(parent, wid, comp, eval_bin, qemu, td, dm3, tried2)
    }
}

/// Spawn and monitor `n` regression worker actors for the parallel regression runner.
// !caps: (!actors !fs !net !exec !try)
pub fn xat_rg_spawn_workers(parent: Val, comp: Val, eval_bin: Val, qemu: Val, td: Val, n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        let pid = spawn(xat_rg_worker, vec![parent, n, comp, eval_bin, qemu, td, None, None]);
        monitor(pid);
        xat_rg_spawn_workers(parent, comp, eval_bin, qemu, td, al_wrap((n - 1)), cons(pid, acc))
    }
}

/// Seed each spawned regression pool worker with its initial case (or nil shutdown sentinel).
// !caps: !actors
pub fn xat_rg_dispatch_init(pids: Val, jobs: Val, pend: Val, active: Val) -> Val {
    if pids.is_none() {
        (jobs, pend, active)
    } else if jobs.is_none() {
        send(head(pids), None);
        xat_rg_dispatch_init(tail(pids), None, pend, active)
    } else {
        send(head(pids), head(jobs));
        xat_rg_dispatch_init(tail(pids), tail(jobs), al_wrap((pend + 1)), map_put(active, head(pids), head(jobs)))
    }
}

/// Mark all remaining queued regression units as failed if every pool worker crashes before the queue drains.
pub fn xat_rg_fail_queued_units(rem_jobs: Val, reason: Val, res_map: Val) -> Val {
    if rem_jobs.is_none() {
        res_map
    } else {
        let u = head(rem_jobs);
        let name = al_at(u, 3);
        let msg = concat("regress ", name, ": not run (all pool workers crashed: ", reason.to_string(), ")");
        xat_rg_fail_queued_units(tail(rem_jobs), reason, xat_rg_store_pairs(res_map, name, xat_rg_unit_fail_pairs(u, msg)))
    }
}

/// Waits until both pending == 0 AND alive == 0 (every worker completed xat-dm-stop and exited).
/// Coordinate the monitored regression worker pool, handling completions, refills, and `(down pid reason)` crashes.
// !caps: !actors
pub fn xat_rg_pool_loop(rem_jobs: Val, pending: Val, alive: Val, res_map: Val, active: Val) -> Val {
    if ((pending <= 0) && (alive <= 0)) {
        res_map
    } else {
        let msg = recv();
        if (pairp(msg) && al_eq(head(msg), sym("down"))) {
            let wpid = nth(1, msg);
            let reason = nth(2, msg);
            let cur = active.get(wpid);
            let nalive = al_wrap((alive - 1));
            if cur.is_none() {
                xat_rg_pool_loop(rem_jobs, pending, nalive, res_map, active)
            } else {
                let nactive = map_del(active, wpid);
                let name = al_at(cur, 3);
                let cmsg = concat("regress ", name, ": worker crashed (", reason.to_string(), ")");
                let nmap = xat_rg_store_pairs(res_map, name, xat_rg_unit_fail_pairs(cur, cmsg));
                let npend = al_wrap((pending - 1));
                if ((npend <= 0) && pairp(rem_jobs)) {
                    xat_rg_pool_loop(None, 0, nalive, xat_rg_fail_queued_units(rem_jobs, reason, nmap), nactive)
                } else {
                    xat_rg_pool_loop(rem_jobs, npend, nalive, nmap, nactive)
                }
            }
        } else if (vecp(msg) && (msg.len() == 4) && al_eq(al_at(msg, 0), sym("rg-ok"))) {
            let wpid = al_at(msg, 1);
            let name = al_at(msg, 2);
            let nmap = xat_rg_store_pairs(res_map, name, al_at(msg, 3));
            if rem_jobs.is_none() {
                send(wpid, None);
                xat_rg_pool_loop(None, al_wrap((pending - 1)), alive, nmap, map_del(active, wpid))
            } else {
                send(wpid, head(rem_jobs));
                xat_rg_pool_loop(tail(rem_jobs), pending, alive, nmap, map_put(active, wpid, head(rem_jobs)))
            }
        } else {
            xat_rg_pool_loop(rem_jobs, pending, alive, res_map, active)
        }
    }
}

/// Order a regression case's active execution modes (`o1`, `o2`, `gc64k`, `eval`, `notc`, then `a64` when
/// qemu-aarch64 is present) for deterministic result reporting.
pub fn xat_rg_display_modes(modes: Val, qemu: Val) -> Val {
    let tail_2 = (if (al_truthy(&(xat_rg_has(modes, "a64"))) && (!(qemu == ""))) { vec!["a64"] } else { None });
    let n = (if al_truthy(&(xat_rg_has(modes, "notc"))) { cons("notc", tail_2) } else { tail_2 });
    let a = (if al_truthy(&(xat_rg_has(modes, "eval"))) { cons("eval", n) } else { n });
    let b = (if al_truthy(&(xat_rg_has(modes, "gc64k"))) { cons("gc64k", a) } else { a });
    let c = (if al_truthy(&(xat_rg_has(modes, "o2"))) { cons("o2", b) } else { b });
    if al_truthy(&(xat_rg_has(modes, "o1"))) {
        cons("o1", c)
    } else {
        c
    }
}

/// Gather per-mode errors and log lines for a single regression case in display order, flagging any missing worker result.
pub fn xat_rg_collect_case_modes(name: Val, dmodes: Val, res_map: Val, errs: Val, logs: Val) -> Val {
    if dmodes.is_none() {
        cons(xat_first_err(reverse(errs)), reverse(logs))
    } else {
        let m = head(dmodes);
        let r = res_map.get(concat(name, ":", m));
        if r.is_none() {
            let me = concat("regress ", name, " [", m, "]: missing worker result");
            xat_rg_collect_case_modes(name, tail(dmodes), res_map, cons(me, errs), logs)
        } else {
            xat_rg_collect_case_modes(name, tail(dmodes), res_map, cons(head(r), errs), (if tail(r).is_none() { logs } else { cons(tail(r), logs) }))
        }
    }
}

/// Tally passed regression specs, print per-case diagnostic lines, and concatenate all errors in deterministic spec order.
// !caps: !io
pub fn xat_rg_finish_specs(specs: Val, res_map: Val, qemu: Val, npass: Val, errs: Val) -> Val {
    if specs.is_none() {
        vec![npass, errs]
    } else {
        let sp = head(specs);
        let name = al_at(sp, 1);
        let modes = al_at(sp, 3);
        let prep_err = al_at(sp, 7);
        if (!prep_err.is_none()) {
            xat_rg_finish_specs(tail(specs), res_map, qemu, npass, concat(errs, (if (errs == "") { "" } else { "\n" }), prep_err))
        } else {
            let dmodes = xat_rg_display_modes(modes, qemu);
            let res = xat_rg_collect_case_modes(name, dmodes, res_map, None, None);
            let e = head(res);
            let _p = xat_rg_print_lines(tail(res));
            if e.is_none() {
                xat_rg_finish_specs(tail(specs), res_map, qemu, al_wrap((npass + 1)), errs)
            } else {
                xat_rg_finish_specs(tail(specs), res_map, qemu, npass, concat(errs, (if (errs == "") { "" } else { "\n" }), e))
            }
        }
    }
}

/// True iff any prepared regression case lists the `notc` mode (whose AArch64 builds need qemu-aarch64).
pub fn xat_rg_any_notc_p(specs: Val) -> Val {
    if specs.is_none() {
        None
    } else if al_truthy(&(xat_rg_has(al_at(head(specs), 3), "notc"))) {
        true
    } else {
        xat_rg_any_notc_p(tail(specs))
    }
}

/// Aggregate Phase 23 results in deterministic sorted order, printing [SKIP] / lines / [PASS].
// !caps: (!io !fs)
pub fn xat_rg_aggregate(prep: Val, res_map: Val, td: Val, t0: Val) -> Val {
    let specs = al_at(prep, 1);
    let qemu = al_at(prep, 3);
    let _qsk = (if (qemu == "") { xat_skip("qemu-aarch64", "regress a64", td) } else { None });
    let _nsk = if ((qemu == "") && al_truthy(&(xat_rg_any_notc_p(specs)))) {
        xat_skip("qemu-aarch64", "regress notc a64", td)
    } else {
        None
    };
    let res = xat_rg_finish_specs(specs, res_map, qemu, 0, "");
    let n = head(res);
    let errs = nth(1, res);
    if (!(errs == "")) {
        errs
    } else if (n == 0) {
        "Regress: 0 cases passed"
    } else {
        xat_pass(
            t0,
            "Regress",
            concat(n.to_string(), " tests/regress cases (-O1/-O2/GC64K/eval + a64/notc per header) OK")
        )
    }
}

/// Ordered list of evicted compiler selftest modules for Phase 23 regress tests.
// local
fn xat_rg_selftest_modules() -> Val {
    vec![
        "tests/compiler/selftest/xa_air_selftest.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_a.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_b.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_c.aln",
        "tests/compiler/selftest/xa_air_opt_selftest_d.aln",
        "tests/compiler/selftest/xa_air_ra_rt_selftest.aln",
        "tests/compiler/selftest/xa_be_x64_selftest_a.aln",
        "tests/compiler/selftest/xa_be_x64_selftest_b.aln",
        "tests/compiler/selftest/xa_be_a64_selftest_a.aln",
        "tests/compiler/selftest/xa_be_a64_selftest_b.aln",
        "tests/compiler/selftest/xa_be_wasm_selftest.aln",
        "tests/compiler/selftest/xa_be_misc_selftest.aln",
        "tests/compiler/selftest/xa_be_leaf_fixtures.aln",
        "tests/compiler/selftest/xa_be_leaf_tests.aln",
        "tests/compiler/selftest/xa_be_leaf_tests_b.aln",
        "tests/compiler/selftest/xa_be_leaf_tests_c.aln",
        "tests/compiler/selftest/xa_acr_selftest.aln"
    ]
}

/// Return the mtime (seconds) of path via guarded sys-stat, or -1 if absent/unreadable.
// local
// !caps: (!fs-ro !try)
fn xat_rg_path_mtime(path: Val) -> Val {
    let r = xa_try(
        (|| {
            sys_stat(path)
        })
    );
    let st = (if al_eq(al_at(r, 0), sym("ok")) { al_at(r, 1) } else { None });
    if st.is_none() {
        -1
    } else {
        nth(1, st)
    }
}

/// True when every path in inputs exists and has mtime strictly older than bin-mt.
// local
// !caps: (!fs-ro !try)
fn xat_rg_inputs_older_p(inputs: Val, bin_mt: Val) -> Val {
    if inputs.is_none() {
        true
    } else {
        let mt = xat_rg_path_mtime(head(inputs));
        if ((mt < 0) || (mt >= bin_mt)) {
            None
        } else {
            xat_rg_inputs_older_p(tail(inputs), bin_mt)
        }
    }
}

/// Concatenate files with newline separators into one string.
// local
// !caps: !fs-ro
fn xat_rg_concat_files(files: Val, acc: Val) -> Val {
    if files.is_none() {
        let joined = string_join(reverse(acc), "\n");
        let n = joined.len();
        if ((n > 0) && (al_at(joined, al_wrap((n - 1))) == 10)) {
            joined
        } else {
            concat(joined, "\n")
        }
    } else {
        xat_rg_concat_files(tail(files), cons(read_file(head(files)), acc))
    }
}

/// True iff any prepared regression case's source references alien-compiler-selftest.
// local
// !caps: (!fs-ro !try)
fn xat_rg_specs_need_selftest_p(specs: Val) -> Val {
    if specs.is_none() {
        None
    } else {
        let lp = al_at(head(specs), 2);
        let r = xa_try(
            (|| {
                read_file(lp)
            })
        );
        if (al_eq(al_at(r, 0), sym("ok")) &&
            al_truthy(&(xat_contains(al_at(r, 1), "alien-compiler-selftest")))) {
            true
        } else {
            xat_rg_specs_need_selftest_p(tail(specs))
        }
    }
}

/// Strip trailing '/' characters from path (preserving root "/").
// local
fn xat_rg_rstrip_slash(s: Val) -> Val {
    let n = s.len();
    if ((n > 1) && (al_at(s, al_wrap((n - 1))) == 47)) {
        xat_rg_rstrip_slash((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        s
    }
}

/// Derive the repository root from cfg's "dir" (defaulting to "." when dir is "src" or "src/").
// local
fn xat_rg_repo_root(src_dir: Val) -> Val {
    let clean = xat_rg_rstrip_slash(src_dir);
    let i = xat_last_slash(clean, al_wrap((clean.len() - 1)));
    if (i < 0) {
        "."
    } else if (i == 0) {
        "/"
    } else {
        (&clean[0..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Find the last '/' index in s at or before i, or -1 if absent.
// local
fn xat_last_slash(s: Val, i: Val) -> Val {
    if (i < 0) {
        -1
    } else if (al_at(s, i) == 47) {
        i
    } else {
        xat_last_slash(s, al_wrap((i - 1)))
    }
}

/// Trim trailing CR/LF characters from s.
// local
fn xat_rg_rstrip_nl(s: Val) -> Val {
    let n = s.len();
    if ((n > 0) && ((al_at(s, al_wrap((n - 1))) == 10) || (al_at(s, al_wrap((n - 1))) == 13))) {
        xat_rg_rstrip_nl((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        s
    }
}

/// Prefix every path in paths with repo root.
// local
fn xat_rg_prefix_paths(repo: Val, paths: Val) -> Val {
    if paths.is_none() {
        None
    } else {
        cons(xat_path_join(repo, head(paths)), xat_rg_prefix_paths(repo, tail(paths)))
    }
}

/// Create an exclusive temporary file under dir with prefix using mktemp, or "" on failure.
// local
// !caps: !exec
fn xat_rg_mktemp(dir: Val, pfx: Val) -> Val {
    let r = sys_exec(vec!["/bin/sh", "-c", "mktemp -- \"$1/$2.XXXXXX\"", "_", dir, pfx], "");
    if (head(r) == 0) {
        xat_rg_rstrip_nl(head(tail(r)))
    } else {
        ""
    }
}

/// Atomically rename src to dst via sys-rename (fails closed if dst is an existing directory).
// local
// !caps: (!fs !try)
fn xat_rg_rename_exact(src: Val, dst: Val) -> Val {
    let r = xa_try(
        (|| {
            sys_rename(src, dst)
        })
    );
    (if al_eq(al_at(r, 0), sym("ok")) { al_at(r, 1) } else { None })
}

/// Atomic Make-free fallback build of build/alien-compiler-selftest for Phase 23.
// local
// !caps: (!io !fs !exec !try)
fn xat_rg_build_selftest_direct(repo: Val, comp: Val, bin: Val) -> Val {
    let bdir = xat_path_join(repo, "build");
    let all_dst = xat_path_join(repo, "build/xa_compiler_selftest_all.aln");
    let tmp_src = xat_rg_mktemp(bdir, ".st_all");
    let tmp_bin = xat_rg_mktemp(bdir, ".st_bin");
    if ((tmp_src == "") || (tmp_bin == "")) {
        if (!(tmp_src == "")) {
            sys_exec(vec!["/bin/rm", "-f", "--", tmp_src], "");
        }
        if (!(tmp_bin == "")) {
            sys_exec(vec!["/bin/rm", "-f", "--", tmp_bin], "");
        }
        concat("Regress: failed to create temp files under ", bdir)
    } else {
        let files = xat_rg_prefix_paths(repo, cons("src/xa_compiler_all.aln", xat_rg_selftest_modules()));
        let _w = write_file(tmp_src, xat_rg_concat_files(files, None));
        let res = sys_exec(
            vec![
                comp,
                "--call",
                "xa-compile-air-m4b-elf-packed",
                "--aln-file-arg",
                tmp_src,
                "--out-elf",
                tmp_bin
            ],
            ""
        );
        if (!(head(res) == 0)) {
            sys_exec(vec!["/bin/rm", "-f", "--", tmp_src, tmp_bin], "");
            concat("Regress: failed to build ", bin, ": ", head(tail(res)), nth(2, res))
        } else {
            let cm = sys_exec(vec!["/bin/chmod", "0755", tmp_bin], "");
            let ok_cm = (head(cm) == 0);
            let ok_s = (if al_truthy(&(ok_cm)) { xat_rg_rename_exact(tmp_src, all_dst) } else { None });
            let ok_b = (if al_truthy(&(ok_s)) { xat_rg_rename_exact(tmp_bin, bin) } else { None });
            if al_truthy(&(ok_b)) {
                ""
            } else {
                sys_exec(vec!["/bin/rm", "-f", "--", tmp_src, tmp_bin], "");
                concat("Regress: failed to install ", bin, " (exact rename refused or chmod failed)")
            }
        }
    }
}

/// Ensure build/alien-compiler-selftest exists and is fresh on Linux when the selected corpus uses it, recording its
/// resolved path under td/selftest_compiler so out-of-checkout regress runs pass SELFTEST_COMPILER to child fixtures.
// local
// !caps: (!io !fs !exec !try)
fn xat_rg_ensure_selftest(cfg: Val, comp: Val, specs: Val, td: Val) -> Val {
    let os = head(tail(sys_exec(vec!["uname", "-s"], "")));
    let env_r = sys_exec(vec!["printenv", "SELFTEST_COMPILER"], "");
    let override_ = (if (head(env_r) == 0) { xat_rg_rstrip_nl(head(tail(env_r))) } else { "" });
    if (string_find(os, "Darwin", 0) >= 0) {
        ""
    } else if (!al_truthy(&(xat_rg_specs_need_selftest_p(specs)))) {
        ""
    } else if (override_.len() > 0) {
        write_file(xat_path_join(td, "selftest_compiler"), override_);
        ""
    } else {
        let repo = xat_rg_repo_root(cfg.get("dir"));
        let bin = xat_path_join(repo, "build/alien-compiler-selftest");
        let st_r = xa_try(
            (|| {
                sys_stat(bin)
            })
        );
        let st = (if al_eq(al_at(st_r, 0), sym("ok")) { al_at(st_r, 1) } else { None });
        let exec_p = ((!st.is_none()) && ((!(al_truthy(&(nth(3, st))))) && (!((nth(2, st) & 73) == 0))));
        let bin_mt = (if al_truthy(&(exec_p)) { nth(1, st) } else { -1 });
        let inputs = cons(comp, xat_rg_prefix_paths(repo, cons("src/xa_compiler_all.aln", xat_rg_selftest_modules())));
        let err = if ((bin_mt > 0) && al_truthy(&(xat_rg_inputs_older_p(inputs, bin_mt)))) {
            ""
        } else {
            {
                let mk = sys_exec(vec!["/bin/sh", "-c", "command -v make"], "");
                let mk_bin = (if (head(mk) == 0) { xat_rg_rstrip_nl(head(tail(mk))) } else { "" });
                if (mk_bin.len() > 0) {
                    let br = sys_exec(vec![mk_bin, "-C", repo, "-s", "build/alien-compiler-selftest"], "");
                    if (head(br) == 0) {
                        ""
                    } else {
                        concat("Regress: make -C ", repo, " -s build/alien-compiler-selftest failed: ", head(tail(br)), nth(2, br))
                    }
                } else {
                    xat_rg_build_selftest_direct(repo, comp, bin)
                }
            }
        };
        if (err == "") {
            write_file(xat_path_join(td, "selftest_compiler"), bin);
            ""
        } else {
            err
        }
    }
}

/// Phase 23: run the `tests/regress/` corpus (sequentially or in parallel) across -O1, -O2, GC64K, eval and a64 modes.
// !caps: (!io !fs !net !exec !actors !try)
pub fn xat_run_regress(cfg: Val, td: Val) -> Val {
    let t0 = sys_time_ns();
    let comp = cfg.get("compiler");
    let eval_bin = cfg.get("eval");
    let jobs = cfg.get("jobs");
    let prep = xat_rg_prepare(cfg, td);
    if al_eq(al_at(prep, 0), sym("err")) {
        al_at(prep, 1)
    } else {
        let units = al_at(prep, 2);
        let qemu = al_at(prep, 3);
        let nu = xat_list_len(units);
        let res_map = (if (nu == 0) { HashMap::new() } else { (if (jobs <= 1) { {
            let dm = xat_dm_start(comp, td, "rg0");
            xat_rg_serial_loop(units, dm, comp, eval_bin, qemu, td, HashMap::new())
        } } else { {
            let nw = (if (jobs < nu) { jobs } else { nu });
            let pids = xat_rg_spawn_workers(self_(), comp, eval_bin, qemu, td, nw, None);
            let (rem, pend, active) = xat_rg_dispatch_init(pids, units, 0, HashMap::new());
            xat_rg_pool_loop(rem, pend, nw, HashMap::new(), active)
        } }) });
        xat_rg_aggregate(prep, res_map, td, t0)
    }
}

/// Construct the default test-runner configuration map (paths, jobs=16, all 24 phases).
pub fn xat_default_cfg() -> Val {
    let m = HashMap::new();
    let m_2 = map_put(m, "dir", "src");
    let m_3 = map_put(m_2, "compiler", "build/alien-compiler");
    let m_4 = map_put(m_3, "eval", "build/alien-eval");
    let m_5 = map_put(m_4, "linker", "build/alien-link");
    let m_6 = map_put(m_5, "cli", "build/alien");
    let m_7 = map_put(m_6, "regress-dir", "tests/regress");
    let m_8 = map_put(m_7, "only", -1);
    let m_9 = map_put(m_8, "jobs", 16);
    let m_10 = map_put(m_9, "skip-bootstrap", None);
    let m_11 = map_put(m_10, "phases", None);
    let m_12 = map_put(m_11, "worker", None);
    let m_13 = map_put(m_12, "skip-out", "");
    let m_14 = map_put(m_13, "summary-out", "");
    let m_15 = map_put(m_14, "work-dir", "");
    m_15
}

