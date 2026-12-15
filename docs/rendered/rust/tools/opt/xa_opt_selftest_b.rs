// [Alien pure view (rust) | 63 fns, 0 structs | 55 effectful]
// effects: sys-exec=20, spawn=2
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Self-test review round 3: the declared-return root exception (cancel-demo in plain and Lean-cert mode, no exception
/// without a plain matching return type or below the root), trivial dropped if branches, and the run_verify live module.
// !caps: (!io !fs !exec !try)
pub fn xao_st_test_r3_root(laws: Val, tmp_dir: Val, certs: Val) -> Val {
    let cd_src = "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))";
    let cd_exp = vec![
        vec![
            sym("def"),
            sym("cancel-demo"),
            vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
            sym("->"),
            sym("i64"),
            sym("x")
        ]
    ];
    let cd_p = xao_parse_program(cd_src);
    let cd_lean_ok = if al_truthy(&(head(cd_p))) {
        {
            let (of, sv, cr) = xao_optimize_program_guarded(tail(cd_p), laws, 4, 250, true, tmp_dir);
            if (of == cd_exp) {
                if (al_at(sv, 1) == 1) {
                    if (al_at(sv, 2) == 1) {
                        xao_str_contains_p(xao_emit_lean_proof_text(cr, laws), "theorem opt_cancel_demo_sound")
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
    } else {
        None
    };
    let oc_lean = xao_st_r3_live_cert(laws, tmp_dir);
    let oc_thm_ok = if al_truthy(&(xao_str_contains_p(oc_lean, "theorem opt_cert_laws_certified"))) {
        if al_truthy(&(xao_str_contains_p(oc_lean, "theorem opt_cert_steps_certified"))) {
            if al_truthy(&(xao_str_contains_p(oc_lean, "theorem opt_factor_demo_sound"))) {
                if al_truthy(&(xao_str_contains_p(oc_lean, "theorem opt_cancel_demo_sound"))) {
                    if al_truthy(&(xao_str_contains_p(oc_lean, "theorem opt_strength_demo_sound"))) {
                        if al_truthy(&(xao_str_contains_p(oc_lean, "theorem opt_dead_branch_demo_sound"))) {
                            if al_truthy(&(xao_str_contains_p(oc_lean, "theorem opt_let_demo_sound"))) {
                                if al_truthy(&(xao_str_contains_p(oc_lean, "theorem opt_strict_let_demo_sound"))) {
                                    xao_str_contains_p(oc_lean, "(by exact isFixRes_evalFxShl _ _)")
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
    let iv = map_put(map_put(HashMap::new(), sym("x"), sym("fix")), sym("y"), sym("fix"));
    let lm = xao_build_law_map(laws);
    let st1 = vec![
        vec![
            vec![sym("-"), vec![sym("+"), sym("x"), sym("y")], sym("y")],
            sym("x"),
            sym("sub-add-cancel"),
            sym("fwd")
        ]
    ];
    let st2 = vec![
        vec![
            vec![sym("list"), vec![sym("+"), sym("x"), 0]],
            vec![sym("list"), sym("x")],
            sym("add-zero-r"),
            sym("fwd")
        ]
    ];
    let vk_ok = if al_truthy(&(xao_verify_chain_loop_k(
            vec![sym("-"), vec![sym("+"), sym("x"), sym("y")], sym("y")],
            sym("x"),
            st1,
            lm,
            None,
            HashMap::new(),
            iv,
            sym("i64")
        ))) {
        if (xao_verify_chain_loop_k(
                vec![sym("-"), vec![sym("+"), sym("x"), sym("y")], sym("y")],
                sym("x"),
                st1,
                lm,
                None,
                HashMap::new(),
                iv,
                None
            )).is_none() {
            if (xao_verify_chain_loop_k(
                    vec![sym("-"), vec![sym("+"), sym("x"), sym("y")], sym("y")],
                    sym("x"),
                    st1,
                    lm,
                    None,
                    HashMap::new(),
                    iv,
                    sym("str")
                )).is_none() {
                if (xao_verify_chain_loop_k(
                        vec![sym("list"), vec![sym("+"), sym("x"), 0]],
                        vec![sym("list"), sym("x")],
                        st2,
                        lm,
                        None,
                        HashMap::new(),
                        iv,
                        sym("i64")
                    )).is_none() {
                    if al_truthy(&(xao_verify_chain_loop_k(
                            vec![sym("+"), 1, 2],
                            3,
                            vec![vec![vec![sym("+"), 1, 2], 3, sym("const-fold"), sym("fwd")]],
                            lm,
                            None,
                            HashMap::new(),
                            iv,
                            sym("i64")
                        ))) {
                        (xao_verify_chain_loop_k(
                            vec![sym("+"), 1, 2],
                            3,
                            vec![vec![vec![sym("+"), 1, 2], 3, sym("const-fold"), sym("fwd")]],
                            lm,
                            None,
                            HashMap::new(),
                            iv,
                            sym("str")
                        )).is_none()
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
    xao_all_pass(
        xao_st_check_guarded("r3-root-cancel-demo", cd_src, cd_exp, 1, tmp_dir, laws),
        xao_st_report(
            "r3-root-cancel-demo-lean",
            cd_lean_ok,
            "cancel-demo rewritten and certified (opt_cancel_demo_sound) in Lean-cert mode"
        ),
        xao_st_kept_guarded_list(
            vec![
                cons("r3-root-no-return-type", "(def cancel-demo ((x i64) (y i64)) (- (+ x y) y))"),
                cons("r3-root-mismatched-type", "(def cancel-demo ((x i64) (y i64)) -> str (- (+ x y) y))")
            ],
            tmp_dir,
            laws
        ),
        xao_st_kept_guarded(
            "r3-root-excluded-defs",
            concat("(def f1 ((x i64) (y i64)) -> i64 1 (- (+ x y) y)) (def (f2 a) ((x i64) (y i64) (z a)) -> i64 (- (+ x y) y))", " (def f3 ((x i64) (y i64)) -> i64 (ensures (> result 0)) (- (+ x y) y))", " (def f4 ((x i64) (y i64)) -> (i64 (> result 0)) (- (+ x y) y)) (def f5 ((x i64) (y i64)) -> bool (- (+ x y) y))"),
            tmp_dir,
            laws
        ),
        xao_st_check_guarded(
            "r3-root-forms",
            concat("(def a () -> i64 (+ 1 2)) (def b ((x i64)) -> i64 (car (cons x 0))) (def c () -> string (and t \"s\"))", " (def e () -> symbol (car (cons (quote q) 0))) (def g ((x i64)) -> fixnum (* x 1))"),
            vec![
                vec![sym("def"), sym("a"), None, sym("->"), sym("i64"), 3],
                vec![sym("def"), sym("b"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")],
                vec![sym("def"), sym("c"), None, sym("->"), sym("string"), "s"],
                vec![sym("def"), sym("e"), None, sym("->"), sym("symbol"), vec![sym("quote"), sym("q")]],
                vec![sym("def"), sym("g"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("fixnum"), sym("x")]
            ],
            5,
            tmp_dir,
            laws
        ),
        xao_st_check_text(
            "r3-root-float",
            "(def d () -> float (or nil 1.5)) (def k () -> f64 (+ 1.5 0))",
            "(def d nil -> float 1.5)\n\n(def k nil -> f64 (+ 1.5 0))\n",
            laws
        ),
        xao_st_kept_guarded(
            "r3-root-kept-cases",
            concat("(def a () (+ 1 2)) (def b () -> str (+ 1 2)) (def c ((x i64) (y i64)) -> i64 (car (cons x (fx+ y 1))))", " (def d ((x i64)) -> i64 (if t x \"s\")) (def e ((x i64) (c bool)) -> i64 (if c (+ x 0) x))", " (def f ((x i64)) -> i64 (list (+ x 0))) (def g () -> i64 (car (cons 1 undefined-var)))"),
            tmp_dir,
            laws
        ),
        xao_st_report(
            "r3-root-verifier",
            vk_ok,
            "root narrowing and generic folds verify only on the whole expression with the declared class; nested narrowing never"
        ),
        xao_st_kept_guarded(
            "r3-if-drop-trivial",
            "(def f () (if t 1 (fx+ undefined 1))) (def g ((x i64)) (if nil (fx+ x 1) 5))",
            tmp_dir,
            laws
        ),
        xao_st_report(
            "r3-live-module-8-theorems",
            oc_thm_ok,
            "run_verify live module: rewritten=6 verified=6 with all 8 required theorems and a direct fx closure guard"
        ),
        if (oc_lean.len() == 0) {
            xao_st_report("r3-live-module-lean-kernel", None, "no certificate emitted")
        } else {
            xao_st_defer_kernel_check("r3-live-module-lean-kernel", oc_lean, certs)
        }
    )
}

/// Locate a trusted Lean 4 executable like alien-verify does (PATH hit, else an owner-verified ~/.local or ~/.elan
/// install); nil when absent.
// !caps: (!fs-ro !exec)
pub fn xao_st_probe_lean() -> Val {
    let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd], "");
    let out = nth(1, ex);
    if ((out.len() > 0) && (al_at(out, 0) == 47) && al_truthy(&(xao_executable_p(out)))) {
        out
    } else {
        None
    }
}

/// bench/verify/alien_opt_rules.lean of the checkout this binary was built in, or nil.
// !caps: (!fs-ro !exec)
pub fn xao_st_rules_file() -> Val {
    let ex = sys_exec(vec!["/bin/sh", "-c", "exec /usr/bin/readlink -n -- \"/proc/$PPID/exe\""], "");
    let path = nth(1, ex);
    let cand = if ((head(ex) == 0) && (path.len() > 0) && (al_at(path, 0) == 47)) {
        xao_path_join(xao_dirname(xao_dirname(path)), "bench/verify/alien_opt_rules.lean")
    } else {
        None
    };
    if ((!cand.is_none()) && al_truthy(&(xao_regular_file_p(cand)))) {
        cand
    } else {
        None
    }
}

/// Compile the trusted rule module once in private self-test scratch; never reuse a persistent .olean. The module is
/// the critical path of the self-test, so Lean elaborates its independent declarations on 4 threads.
// local
// !caps: (!fs !exec)
fn xao_st_prepare_lean(tmp_dir: String) -> Vec<Val> {
    let lean = xao_st_probe_lean();
    let rules = xao_st_rules_file();
    if lean.is_none() {
        vec![sym("skip"), "lean not found"]
    } else if rules.is_none() {
        vec![sym("skip"), "bench/verify/alien_opt_rules.lean not found"]
    } else {
        let rl = xao_path_join(tmp_dir, "alien_opt_rules.lean");
        let _w = write_file(rl, read_file(rules));
        let r = sys_exec(
            vec![lean, "-j", "4", "-R", tmp_dir, "-o", xao_path_join(tmp_dir, "alien_opt_rules.olean"), rl],
            ""
        );
        let diag = concat(nth(1, r), nth(2, r));
        if ((head(r) == 0) && (!(al_truthy(&(xao_str_contains_p(diag, "sorry")))))) {
            vec![sym("ok"), lean]
        } else {
            vec![sym("fail"), concat("Lean rule module: ", head(r).to_string(), " ", diag)]
        }
    }
}

/// Lean certificate of the run_verify live module (xao-st-test-r3-root) in Lean-certificate mode, or "" unless all six
/// defs were rewritten and verified.
// local
// !caps: (!fs-ro !try)
fn xao_st_r3_live_cert(laws: Val, tmp_dir: String) -> String {
    let oc_p = xao_parse_program(concat("(def factor-demo ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n", "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def strength-demo ((x i64)) -> i64 (fx* x 8))\n", "(def dead-branch-demo ((c bool) (x i64) (y i64)) -> i64 (+ (if t x y) (if c y y)))\n", "(def let-demo ((x i64) (y i64)) -> i64 (let* ((a (+ x 0)) (b (fx* a 4))) (- (+ b y) y)))\n", "(def strict-let-demo (x) (let ((a (car x))) (if a 1 1)))\n"));
    if al_truthy(&(head(oc_p))) {
        let (_of, sv, cr) = xao_optimize_program_guarded(tail(oc_p), laws, 4, 250, true, tmp_dir);
        if ((al_at(sv, 1) == 6) && (al_at(sv, 2) == 6)) {
            xao_emit_lean_proof_text(cr, laws)
        } else {
            ""
        }
    } else {
        ""
    }
}

/// Lean certificate of the T9B F2 router-let program (xao-st-test-t9b), or "" unless it rewrote exactly as expected.
// local
fn xao_st_t9b_f2_cert(laws: Val) -> String {
    let f2_p = xao_parse_program(concat("(struct (Router !e) (h (fn (i64) i64 !e)))\n", "(def (f !e) ((r (Router !e)) (n i64)) -> i64 !e (fx* (let (((w (Router !e)) r)) n) 8))\n"));
    if al_truthy(&(head(f2_p))) {
        let (of, sv, cr) = xao_optimize_program_cert_ex(tail(f2_p), laws, 4, 250, true);
        if ((of == vec![
                vec![
                    sym("struct"),
                    vec![sym("router"), sym("!e")],
                    vec![sym("h"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]]
                ],
                vec![
                    sym("def"),
                    vec![sym("f"), sym("!e")],
                    vec![vec![sym("r"), vec![sym("router"), sym("!e")]], vec![sym("n"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    sym("!e"),
                    vec![
                        sym("fxshl"),
                        vec![sym("let"), vec![vec![vec![sym("w"), vec![sym("router"), sym("!e")]], sym("r")]], sym("n")],
                        3
                    ]
                ]
            ]) &&
            (al_at(sv, 1) == 1) &&
            (al_at(sv, 2) == 1)) {
            xao_emit_lean_proof_text(cr, laws)
        } else {
            ""
        }
    } else {
        ""
    }
}

/// The (name . certificate) list the background Lean chain kernel-checks, in reporting order.
// local
// !caps: (!fs-ro !try)
fn xao_st_kernel_certs(laws: Val, tmp_dir: String) -> Vec<Val> {
    vec![
        cons("r3-live-module-lean-kernel", xao_st_r3_live_cert(laws, tmp_dir)),
        cons("opt-e2e-lean-kernel", xao_st_opt_e2e_lean_cert(laws, tmp_dir)),
        cons("t9b-f2-lean-kernel-router-let", xao_st_t9b_f2_cert(laws))
    ]
}

/// Certificate queued under name, or nil.
// local
fn xao_st_cert_text(name: String, certs: Vec<Val>) -> Val {
    if certs.is_none() {
        None
    } else if (head(head(certs)) == name) {
        tail(head(certs))
    } else {
        xao_st_cert_text(name, tail(certs))
    }
}

/// A kernel check runs in the background Lean chain and is reported after the last test; at the test's own position
/// only confirm that the certificate it built is exactly the one queued for checking.
// local
// !caps: !io
fn xao_st_defer_kernel_check(name: String, lean_txt: String, certs: Vec<Val>) -> bool {
    if (xao_st_cert_text(name, certs) == lean_txt) {
        true
    } else {
        xao_st_report(name, None, "certificate differs from the one queued for the kernel check")
    }
}

/// Kernel-check worker actor: write one certificate and check it against the compiled rules (LEAN_PATH = scratch),
/// replying (cert name (rc out err)) to parent; a raised error replies rc -1.
// !caps: (!actors !fs !exec !try)
pub fn xao_st_cert_worker(parent: Val, name: String, lean: String, tmp_dir: String, txt: String) -> Val {
    let cp = xao_path_join(tmp_dir, concat(name, ".lean"));
    let r = xa_try(
        (|| {
            write_file(cp, txt);
            sys_exec(vec!["/bin/sh", "-c", "LEAN_PATH=\"$1\" exec \"$2\" \"$3\"", "sh", tmp_dir, lean, cp], "")
        })
    );
    send(
        parent,
        vec![
            sym("cert"),
            name,
            if al_eq(al_at(r, 0), sym("ok")) {
                al_at(r, 1)
            } else {
                vec![-1, "", concat("kernel check raised: ", (al_at(r, 1)).to_string())]
            }
        ]
    )
}

/// Spawn and monitor one kernel-check worker per nonempty certificate; returns the pid -> name map.
// local
// !caps: (!actors !fs !exec !try)
fn xao_st_spawn_cert_workers(lean: String, tmp_dir: String, certs: Vec<Val>, pids: Val) -> Val {
    if certs.is_none() {
        pids
    } else {
        let c = head(certs);
        if (tail(c).len() == 0) {
            xao_st_spawn_cert_workers(lean, tmp_dir, tail(certs), pids)
        } else {
            let pid = spawn(xao_st_cert_worker, vec![self_(), head(c), lean, tmp_dir, tail(c)]);
            monitor(pid);
            xao_st_spawn_cert_workers(lean, tmp_dir, tail(certs), map_put(pids, pid, head(c)))
        }
    }
}

/// Collect n worker replies into a name -> (rc out err) map; a worker that dies first counts as a failed check, and
/// the normal-exit notices are ignored.
// local
// !caps: (!actors)
fn xao_st_collect_certs(pids: Val, results: Val, n: i64) -> Val {
    if (n <= 0) {
        results
    } else {
        let msg = recv();
        if (pairp(msg) && al_eq(head(msg), sym("cert"))) {
            xao_st_collect_certs(pids, map_put(results, nth(1, msg), nth(2, msg)), al_wrap((n - 1)))
        } else if (pairp(msg) &&
            al_eq(head(msg), sym("down")) &&
            pids.contains_key(nth(1, msg)) &&
            (!(al_eq(nth(2, msg), sym("normal")))) &&
            (!(results.contains_key(pids.get(nth(1, msg)))))) {
            xao_st_collect_certs(pids, map_put(results, pids.get(nth(1, msg)), vec![-1, "", "kernel check worker crashed"]), al_wrap((n - 1)))
        } else {
            xao_st_collect_certs(pids, results, n)
        }
    }
}

/// Background half of the self-test, started before the first test: compile the trusted rule module once, then
/// kernel-check every queued certificate concurrently against it. Replies (lean-chain rules-result results) to parent.
// !caps: (!actors !fs !exec !try)
pub fn xao_st_lean_chain(parent: Val, tmp_dir: String, certs: Vec<Val>) -> Val {
    let rr = xao_st_prepare_lean(tmp_dir);
    let res = if al_eq(al_at(rr, 0), sym("ok")) {
        {
            let pids = xao_st_spawn_cert_workers(al_at(rr, 1), tmp_dir, certs, HashMap::new());
            xao_st_collect_certs(pids, HashMap::new(), pids.len())
        }
    } else {
        HashMap::new()
    };
    send(parent, vec![sym("lean-chain"), rr, res])
}

/// Start the background Lean chain under a monitor; returns its pid.
// local
// !caps: (!actors !fs !exec !try)
fn xao_st_start_lean_chain(tmp_dir: String, certs: Vec<Val>) -> Val {
    let pid = spawn(xao_st_lean_chain, vec![self_(), tmp_dir, certs]);
    monitor(pid);
    pid
}

/// Wait for the background Lean chain; a chain that dies first is reported as a failed rule-module build.
// local
// !caps: !actors
fn xao_st_await_lean_chain(pid: Val) -> Vec<Val> {
    let msg = recv();
    if (pairp(msg) && al_eq(head(msg), sym("lean-chain"))) {
        vec![nth(1, msg), nth(2, msg)]
    } else if (pairp(msg) && al_eq(head(msg), sym("down")) && (nth(1, msg) == pid)) {
        vec![vec![sym("fail"), concat("Lean chain died: ", (nth(2, msg)).to_string())], HashMap::new()]
    } else {
        xao_st_await_lean_chain(pid)
    }
}

/// Report the kernel checks in queue order like the inline checks did: SKIP without lean or rules, the build failure
/// for every check when the rule module failed, else exit 0 with no sorry for each nonempty certificate.
// local
// !caps: !io
fn xao_st_report_kernel_certs(certs: Vec<Val>, rr: Vec<Val>, results: Val, acc: bool) -> bool {
    if certs.is_none() {
        acc
    } else {
        let name = head(head(certs));
        let txt = tail(head(certs));
        let status = al_at(rr, 0);
        let detail = al_at(rr, 1);
        let ok = (if al_eq(status, sym("skip")) { {
            print(concat("[SKIP] ", name, ": ", detail));
            true
        } } else { (if (!(al_eq(status, sym("ok")))) { xao_st_report(name, None, detail) } else { (if (txt.len() == 0) { xao_st_report(name, None, "no certificate emitted") } else { {
            let r = al_map_get_or(results, name, vec![-1, "", "missing kernel check result"]);
            let diag = concat(nth(1, r), nth(2, r));
            let pass = ((head(r) == 0) && (!(al_truthy(&(xao_str_contains_p(diag, "sorry"))))));
            xao_st_report(
                name,
                pass,
                if al_truthy(&(pass)) {
                    "Lean-mode certificate kernel-checked (exit 0, no sorry)"
                } else {
                    concat("lean exit ", head(r).to_string(), " ", if (diag.len() < 300) {
                        diag
                    } else {
                        (&diag[0..300] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    })
                }
            )
        } }) }) });
        xao_st_report_kernel_certs(tail(certs), rr, results, (if al_truthy(&(acc)) { ok } else { None }))
    }
}

/// Join the background Lean chain after the last test and report its kernel checks.
// local
// !caps: (!io !actors)
fn xao_st_finish_lean_chain(pid: Val, certs: Vec<Val>) -> bool {
    let r = xao_st_await_lean_chain(pid);
    xao_st_report_kernel_certs(certs, al_at(r, 0), al_at(r, 1), true)
}

/// Source of the Lean-certificate-mode e2e parity program (xao-st-test-opt-e2e-lean): four certified rewrites and
/// three type-narrowing cases that must get no theorem.
// local
fn xao_st_opt_e2e_lean_src() -> String {
    concat("(def fold ((x i64)) -> i64 (fx+ (fx* x 8) (fx+ 2 3)))\n", "(def dead ((x i64) (y i64)) -> i64 (if t (fx+ x 0) y))\n", "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def fold3 () -> i64 (+ 1 2))\n", "(def n1 ((c bool)) (if c (+ (if t t 0) 1) 7))\n", "(def n2 (c) (if c (string-length (car (cons 5 0))) 7))\n", "(def n3 (c (y i64)) (if c (string-length (+ y 0)) 7))\n", "(def main () (list (fold 5) (dead 1 2) (cancel-demo 3 4) (fold3) (n1 nil) (n2 nil) (n3 nil 2)))\n")
}

/// Lean certificate of the e2e parity program in Lean-certificate mode ("" when it does not parse).
// local
// !caps: (!fs-ro !try)
fn xao_st_opt_e2e_lean_cert(laws: Val, tmp_dir: String) -> String {
    let pres = xao_parse_program(xao_st_opt_e2e_lean_src());
    if head(pres).is_none() {
        ""
    } else {
        let (_of, _sv, cr) = xao_optimize_program_guarded(tail(pres), laws, 4, 250, true, tmp_dir);
        xao_emit_lean_proof_text(cr, laws)
    }
}

/// E2E parity in Lean-certificate mode: the cert-mode output compiles and runs like the original, the type-narrowing
/// cases get no theorem, and the certificate kernel-checks with lean when it is installed (in the background chain).
// !caps: (!io !fs !exec !try)
pub fn xao_st_test_opt_e2e_lean(laws: Val, tmp_dir: Val, certs: Val) -> Val {
    let comp = xao_resolve_compiler();
    if comp.is_none() {
        xao_st_report("opt-e2e-lean-parity", None, "alien-compiler binary not found")
    } else {
        let src = xao_st_opt_e2e_lean_src();
        let pres = xao_parse_program(src);
        if head(pres).is_none() {
            xao_st_report("opt-e2e-lean-parity", None, tail(pres))
        } else {
            let (oforms, sv, cr) = xao_optimize_program_guarded(tail(pres), laws, 4, 250, true, tmp_dir);
            let lean_txt = xao_emit_lean_proof_text(cr, laws);
            let sp = xao_path_join(tmp_dir, "lean-e2e-orig.aln");
            let op = xao_path_join(tmp_dir, "lean-e2e-opt.aln");
            let sb = xao_path_join(tmp_dir, "lean-e2e-orig.elf");
            let ob = xao_path_join(tmp_dir, "lean-e2e-opt.elf");
            let _w1 = write_file(sp, src);
            let _w2 = write_file(op, xao_format_out(oforms));
            let c1 = sys_exec(
                vec![comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", sp, "--out-elf", sb],
                ""
            );
            let c2 = sys_exec(
                vec![comp, "--call", "xa-compile-air-m4b-elf-packed", "--aln-file-arg", op, "--out-elf", ob],
                ""
            );
            let r1 = (if (head(c1) == 0) { sys_exec(vec![sb, "--call", "main"], "") } else { vec![1, ""] });
            let r2 = (if (head(c2) == 0) { sys_exec(vec![ob, "--call", "main"], "") } else { vec![1, ""] });
            let par = (
                (head(c1) == 0) &&
                ((head(c2) == 0) && ((head(r1) == 0) && ((head(r2) == 0) && (nth(1, r1) == nth(1, r2)))))
            );
            let thm = if al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_fold_sound"))) {
                if al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_dead_sound"))) {
                    if al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_cancel_demo_sound"))) {
                        if al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_fold3_sound"))) {
                            (
                                (!(al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_n1_sound"))))) &&
                                (
                                    (!(al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_n2_sound"))))) &&
                                    (!(al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_n3_sound")))))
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
            };
            let ok = if al_truthy(&(par)) {
                (if al_truthy(&(thm)) { ((al_at(sv, 1) == 4) && (al_at(sv, 2) == 4)) } else { None })
            } else {
                None
            };
            if al_truthy(&(xao_st_report(
                    "opt-e2e-lean-parity",
                    ok,
                    concat("cert-mode rewritten=", (al_at(sv, 1)).to_string(), " verified=", (al_at(sv, 2)).to_string(), (if al_truthy(&(par)) { " parity=EXACT" } else { " parity=MISMATCH" }), (if al_truthy(&(thm)) { "" } else { " theorems=WRONG" }))
                ))) {
                xao_st_defer_kernel_check("opt-e2e-lean-kernel", lean_txt, certs)
            } else {
                None
            }
        }
    }
}

/// Compile both sides independently and wait for both exit codes before running either binary.
// local
// !caps: !exec
fn xao_st_compile_parity(comp: String, sp: String, op: String, sb: String, ob: String) -> i64 {
    head(sys_exec(
        vec![
            "/bin/sh",
            "-c",
            concat("\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$2\" --out-elf \"$4\" & orig=$!; ", "\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$3\" --out-elf \"$5\"; opt_rc=$?; ", "wait \"$orig\" || exit 101; [ \"$opt_rc\" = 0 ] || exit 102"),
            "sh",
            comp,
            sp,
            op,
            sb,
            ob
        ],
        ""
    ))
}

/// E2E parity for one program: compile both versions, then require identical run exit codes and output.
// !caps: (!io !fs !exec !try)
pub fn xao_st_e2e_pair(comp: Val, tmp_dir: Val, tag: Val, src: Val, laws: Val) -> Val {
    let pres = xao_parse_program(src);
    if head(pres).is_none() {
        cons(None, concat(tag, ": ", tail(pres)))
    } else {
        let (oforms, sv, _cr) = xao_optimize_program_guarded(tail(pres), laws, 4, 250, None, tmp_dir);
        let sp = xao_path_join(tmp_dir, concat(tag, "-orig.aln"));
        let op = xao_path_join(tmp_dir, concat(tag, "-opt.aln"));
        let sb = xao_path_join(tmp_dir, concat(tag, "-orig.elf"));
        let ob = xao_path_join(tmp_dir, concat(tag, "-opt.elf"));
        let _w1 = write_file(sp, src);
        let _w2 = write_file(op, xao_format_out(oforms));
        let rc = xao_st_compile_parity(comp, sp, op, sb, ob);
        if (rc == 101) {
            cons(None, concat(tag, ": original failed to compile"))
        } else if (!(rc == 0)) {
            cons(None, concat(tag, ": optimized output or compile driver failed (exit ", rc.to_string(), ")"))
        } else {
            let r1 = sys_exec(vec![sb, "--call", "main"], "");
            let r2 = sys_exec(vec![ob, "--call", "main"], "");
            if ((head(r1) == head(r2)) && (nth(1, r1) == nth(1, r2))) {
                cons(true, concat(tag, " rewritten=", (al_at(sv, 1)).to_string()))
            } else {
                cons(
                    None,
                    concat(tag, ": run mismatch ", head(r1).to_string(), "/", head(r2).to_string(), " ", format_sexp(nth(1, r1)), " vs ", format_sexp(nth(1, r2)))
                )
            }
        }
    }
}

/// Run every e2e parity program, stopping at the first mismatch; returns (ok . detail).
// !caps: (!io !fs !exec !try)
pub fn xao_st_e2e_pairs(comp: Val, tmp_dir: Val, items: Val, laws: Val) -> Val {
    if items.is_none() {
        cons(true, "")
    } else {
        let r = xao_st_e2e_pair(comp, tmp_dir, head(head(items)), tail(head(items)), laws);
        if al_truthy(&(head(r))) {
            xao_st_e2e_pairs(comp, tmp_dir, tail(items), laws)
        } else {
            r
        }
    }
}

/// E2E parity for the OPT-1..9 and review-round reproducers: original and optimized programs behave identically when
/// compiled.
// !caps: (!io !fs !exec !try)
pub fn xao_st_test_opt_e2e(laws: Val, tmp_dir: Val) -> Val {
    let comp = xao_resolve_compiler();
    if comp.is_none() {
        xao_st_report("opt-e2e-parity", None, "alien-compiler binary not found")
    } else {
        let main_src = concat("(defmacro mym (x) (list (quote quote) x))\n", "(defmacro idm (x) x)\n", "(defmacro mylist (a . rest) `(list ,a ,@rest))\n", "(defmacro quote-it (x) (list (quote quote) x))\n", "(def requires (s) !io (print s) nil)\n", "(def o1a (and) ((if t and and) 10 20))\n", "(def o1b (if) ((if t if if) 10 20))\n", "(def o1c (progn) ((if t progn progn) 10 20))\n", "(def o1d (or) ((if t or or) 10 20))\n", "(def o1e (values) ((if t values values) 10 20))\n", "(def o1f (let) ((if t let let) 10 20))\n", "(def o1g (c) (if c ((if t (lambda (x) x) 0) 1 2) 7))\n", "(def o1i (if) ((car (cons if 0)) 10 20))\n", "(def o1h (c g h) ((if c (car (cons g 0)) h) 10 20))\n", "(def o2a () !io (if t (requires \"SIDE_EFFECT_RAN\") (requires \"SIDE_EFFECT_RAN\")) 42)\n", "(def o2b (->) (if t -> ->))\n", "(def o3a (:when) (match 1 (_ (if t :when :when) nil 42) (_ 99)))\n", "(def o3b (:when) !actors (progn (send (self) 1) (recv-match (_ (if t :when :when) nil 42) (_ 99))))\n", "(def o6a (k) (case k (quote (mym (fx+ 1 2))) (else 0)))\n", "(module A (export f) (def f (x) (idm (+ x 1))))\n", "(def __xao-kept (n) (+ n 100))\n", "(module B (export f) (def f (x) (__xao-kept 0)))\n", "(import B :as b)\n", "(def o8a (x) `(,x . 1))\n", "(def main () (!io !actors)\n", "  (list (o1a (lambda (a b) (+ a b))) (o1b (lambda (a b) (+ a b 30))) (o1c (lambda (a b) (+ a b)))\n", "        (o1d (lambda (a b) (+ a b))) (o1e (lambda (a b) (+ a b))) (o1f (lambda (a b) (+ a b)))\n", "        (o1g nil) (o1h t (lambda (a b) (- a b)) nil) (o1i (lambda (a b) (+ a b 30)))\n", "        (o2a) (o2b 5) (o3a 0) (o3b 0)\n", "        (o6a (quote quote)) (b/f 5) (o8a 42) (mylist 1 2 3) (quote-it (->>))))\n");
        let items = vec![
            cons("o-main", main_src),
            cons("o-cap", "(def !io () (/ 1 0))\n(def f () (if t (!io) (!io)) 42)\n(def main () (f))\n"),
            cons(
                "o-arrow",
                "(def f (-> i64) (if t -> ->) (i64 (/ 1 0)) 42)\n(def main () (f (lambda (x) x) 5))\n"
            ),
            cons("o-arrow2", "(def f (-> i64 x) (if t -> ->) i64 x)\n(def main () (f 1 2 \"s\"))\n"),
            cons(
                "o-strict",
                "(defmacro gen-fx () (quote (def fx* (a b) 999)))\n(gen-fx)\n(def f ((x i64)) -> i64 (fx* x 8))\n(def main () (f 42))\n"
            ),
            cons("o-type", "(def type ((x i64)) -> i64 (fx* x 8))\n(def main () (type 42))\n"),
            cons(
                "o-modens",
                concat("(def ensures (x) (+ x 1000))\n(module M (export f) (def ensures (x) (+ x 1)) (def f (x) (if t (ensures x) (ensures x))))\n", "(import M :as m)\n(def main () (m/f 5))\n")
            ),
            cons(
                "o-lambda",
                concat("(def apply2 ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n", "(def k (c) (let ((g (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n", "(def m (c) (let ((g (car (cons (lambda (x y) x) 0)))) (g 1 2)))\n", "(def h (c) (apply2 (if c (lambda (x y) x) (lambda (x y) x))))\n", "(def e (c) (let (((g (fn (i64 i64) i64)) (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n", "(def q (c) (funcall (car (cons (lambda (x y) x) 0)) 1 2))\n", "(def p (c) !try (xa-try (if c (lambda () 1) (lambda () 1))))\n", "(def main () !try (list (k nil) (m nil) (h nil) (e nil) (q nil) (p nil)))\n")
            ),
            cons(
                "o-dotted",
                concat("(defmacro car-of-pair (p) (list (quote quote) (car p)))\n", "(def f (t) (->> 1 t))\n", "(def g (x) (match x ((quote (1 . 2)) 42) (_ 0)))\n", "(def main () (list (car-of-pair (1 . 2)) (case (quote (1 . 2)) (((1 . 2)) 42) (else 0)) (f (lambda (x) (+ x 10))) (g (cons 1 2))))\n")
            ),
            cons(
                "r2-vec",
                concat("(data myadt (mk (x i64)))\n(struct box (x str))\n(def take-vec ((v (vec any))) -> i64 (len v))\n", "(def f1 () (take-vec (vec (if t (quote __pvec) (quote __pvec)) 1 2 3 4)))\n", "(def f2 () (take-vec (vec (if t (quote __struct_box) (quote __struct_box)) \"hi\")))\n", "(def f3 () (take-vec (vec (fx+ 4416359 1) 1)))\n", "(def main () (list (f1) (f2) (f3)))\n")
            ),
            cons("r2-narrow-a", "(def f ((c bool)) (if c (+ (if t t 0) 1) 7))\n(def main () (f nil))\n"),
            cons(
                "r2-narrow-b",
                "(def f ((c bool)) (if c (let ((tmp (if t t 0))) (let (((x i64) tmp)) (+ x 1))) 7))\n(def main () (f nil))\n"
            ),
            cons(
                "r2-narrow-c",
                concat("(def two ((x i64) (y i64)) -> i64 x)\n(def apply1 ((g (fn (i64) i64))) -> i64 (g 1))\n", "(def f (c) (if c (apply1 (if t two nil)) 7))\n(def main () (f nil))\n")
            ),
            cons(
                "r2-narrow-d",
                "(def apply1 ((x i64)) -> i64 (+ x 1))\n(def f (c) (if c (apply1 (car (cons \"bad\" 0))) 7))\n(def main () (f nil))\n"
            ),
            cons(
                "r2-narrow-e",
                "(def g ((x i64)) -> i64 x)\n(def f (c (x i64)) (if c ((if t (+ x 1) g) 1) 7))\n(def main () (f nil 5))\n"
            ),
            cons(
                "r2-narrow-arith",
                "(def f (c (y i64)) (if c (list (string-length (+ y 0)) (string-length (- 0 5))) 7))\n(def main () (f nil 2))\n"
            ),
            cons(
                "r3-root",
                concat("(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def fold3 () -> i64 (+ 1 2))\n(def cc ((x i64)) -> int (car (cons x 0)))\n", "(def ss () -> string (or nil \"s\"))\n(def apply-o ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n", "(def no-ret ((y i64)) (+ y 0))\n", "(def main () (list (cancel-demo 5 7) (fold3) (cc 9) (ss) (apply-o cancel-demo) (no-ret 4)))\n")
            ),
            cons(
                "r3-root-untyped",
                concat("(def h ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def mism ((x i64) (y i64)) -> str (- (+ x y) y))\n", "(def f (c) (if c (string-length (no-ret 1)) (h 2 3)))\n(def no-ret ((y i64)) (+ y 0))\n", "(def main () (list (f nil) (h 4 5)))\n")
            ),
            cons(
                "r2-vecscan",
                concat("(defmacro gen-mac () (list (quote defmacro) (sym (cat \"my\" \"m\")) (quote (x)) (quote (list (quote quote) x))))\n", "(gen-mac)\n(def f () `#(,(mym (->>))))\n(def main () (f))\n")
            )
        ];
        let r = xao_st_e2e_pairs(comp, tmp_dir, items, laws);
        xao_st_report(
            "opt-e2e-parity",
            head(r),
            if al_truthy(&(head(r))) {
                "OPT-1..9 and review-round reproducers: identical exit codes and output after optimization"
            } else {
                tail(r)
            }
        )
    }
}

/// Self-test W8 optimizer regressions: lambda arrow hijack guard, Lean unusedVariables option, unbound if-same
/// condition, and struct/ADT type names that shadow a builtin without naming any runtime value.
// !caps: (!io !fs !try)
pub fn xao_st_test_w8_fixes(laws: Val, tmp_dir: Val) -> Val {
    let lam_src1 = "(def f ((-> i64) (str i64)) (funcall (lambda () (if t -> ->) str 42)))";
    let lam_src2 = "(def f ((-> i64) (i64 i64)) (!io !dyn) (let ((list (lambda (v) (print v) (cons v nil)))) (funcall (lambda () (if t -> ->) (list i64) (list 1)))))";
    let lam_src3 = "(def f ((-> i64) (str i64) (n i64)) (funcall (lambda () (if t -> ->) str (fx+ n 0))))";
    let lam_exp3 = vec![
        vec![
            sym("def"),
            sym("f"),
            vec![vec![sym("->"), sym("i64")], vec![sym("str"), sym("i64")], vec![sym("n"), sym("i64")]],
            vec![
                sym("funcall"),
                vec![sym("lambda"), None, vec![sym("if"), true, sym("->"), sym("->")], sym("str"), sym("n")]
            ]
        ]
    ];
    let r1 = if al_truthy(&(xao_st_kept_guarded("w8-opt1-lambda-arrow-hijack", lam_src1, tmp_dir, laws))) {
        if al_truthy(&(xao_st_kept_guarded("w8-opt1-lambda-arrow-drop-call", lam_src2, tmp_dir, laws))) {
            xao_st_check_prog("w8-opt1-lambda-arrow-tail-opt", lam_src3, lam_exp3, laws)
        } else {
            None
        }
    } else {
        None
    };
    let unused_src = "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))\n(def f ((x (? i64)) (n i64)) -> i64 (fx+ n 0))\n";
    let unused_p = xao_parse_program(unused_src);
    let unused_lean = if al_truthy(&(head(unused_p))) {
        {
            let (_of, sv, cr) = xao_optimize_program_guarded(tail(unused_p), laws, 4, 250, true, tmp_dir);
            if ((al_at(sv, 1) == 2) && (al_at(sv, 2) == 2)) {
                xao_emit_lean_proof_text(cr, laws)
            } else {
                ""
            }
        }
    } else {
        ""
    };
    let r2 = xao_st_report(
        "w8-opt2-lean-unused-vars-option",
        if al_truthy(&(xao_str_contains_p(unused_lean, "set_option linter.unusedVariables false"))) {
            if al_truthy(&(xao_str_contains_p(unused_lean, "theorem opt_eff_f_sound"))) {
                xao_str_contains_p(unused_lean, "theorem opt_f_sound")
            } else {
                None
            }
        } else {
            None
        },
        "Lean cert emits set_option linter.unusedVariables false for unused params"
    );
    let undef_src1 = "(def f () -> i64 (if undefined-var 42 42))";
    let undef_src2 = "(def f () -> i64 (if (numberp undefined-var) 42 42))";
    let bound_src = "(def f ((c bool)) -> i64 (if c 42 42))";
    let bound_exp = vec![vec![sym("def"), sym("f"), vec![vec![sym("c"), sym("bool")]], sym("->"), sym("i64"), 42]];
    let r3 = if al_truthy(&(xao_st_kept_guarded("w8-opt3-if-same-undef-var", undef_src1, tmp_dir, laws))) {
        if al_truthy(&(xao_st_kept_guarded("w8-opt3-if-same-undef-in-pred", undef_src2, tmp_dir, laws))) {
            xao_st_check_prog("w8-opt3-if-same-bound-var", bound_src, bound_exp, laws)
        } else {
            None
        }
    } else {
        None
    };
    let ty_src1 = "(struct Pt (x i64))\n(def f () -> i64 (if Pt 1 1))";
    let ty_src2 = "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if (numberp Opt) 1 1))";
    let ty_src3 = "(module Q (struct Pt (x i64)))\n(def f () -> i64 (if q/Pt 1 1))";
    let ty_src4 = "(module M (export Pt) (struct Pt (x i64)) (def h (x) x))\n(import M)\n(def f () -> i64 (if Pt 1 1))";
    let ty_src5 = "(module M (struct Pt (x i64)) (def h (x) x))\n(import M :only (Pt))\n(def f () -> i64 (if Pt 1 1))";
    let bnd_src1 = "(struct Pt (x i64))\n(def f (Pt) -> i64 (if Pt 1 1))";
    let bnd_exp1 = vec![
        vec![sym("struct"), sym("pt"), vec![sym("x"), sym("i64")]],
        vec![sym("def"), sym("f"), vec![sym("pt")], sym("->"), sym("i64"), 1]
    ];
    let bnd_src2 = "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if None 1 1))";
    let bnd_exp2 = vec![
        vec![sym("data"), sym("opt"), vec![sym("none")], vec![sym("some"), vec![sym("v"), sym("i64")]]],
        vec![sym("def"), sym("f"), None, sym("->"), sym("i64"), 1]
    ];
    let bnd_src3 = "(module M (export h) (def h () 1))\n(import M)\n(def f () -> i64 (if h 1 1))";
    let bnd_exp3 = vec![
        vec![sym("module"), sym("m"), vec![sym("export"), sym("h")], vec![sym("def"), sym("h"), None, 1]],
        vec![sym("import"), sym("m")],
        vec![sym("def"), sym("f"), None, sym("->"), sym("i64"), 1]
    ];
    let r4 = if al_truthy(&(xao_st_kept_guarded("w8-opt4-if-same-struct-type-name", ty_src1, tmp_dir, laws))) {
        if al_truthy(&(xao_st_kept_guarded("w8-opt4-if-same-data-type-name-in-pred", ty_src2, tmp_dir, laws))) {
            if al_truthy(&(xao_st_kept_guarded("w8-opt4-mod-qualified-type-name", ty_src3, tmp_dir, laws))) {
                if al_truthy(&(xao_st_kept_guarded("w8-opt4-exported-type-name", ty_src4, tmp_dir, laws))) {
                    if al_truthy(&(xao_st_kept_guarded("w8-opt4-only-imported-type-name", ty_src5, tmp_dir, laws))) {
                        if al_truthy(&(xao_st_check_prog("w8-opt4-struct-param-bound", bnd_src1, bnd_exp1, laws))) {
                            if al_truthy(&(xao_st_check_prog("w8-opt4-data-variant-bound", bnd_src2, bnd_exp2, laws))) {
                                xao_st_check_guarded("w8-opt4-exported-defun-bound", bnd_src3, bnd_exp3, 1, tmp_dir, laws)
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
    if al_truthy(&(r1)) {
        (if al_truthy(&(r2)) { (if al_truthy(&(r3)) { r4 } else { None }) } else { None })
    } else {
        None
    }
}

/// Self-test Wave-T9A support: (pid M), (or T1 T2 ...) unions, &rest (xs (list T)), return-type vs refinement split, purity, i64 law guards, and round-trip preservation.
// !caps: (!io !fs !try)
pub fn xao_st_test_t9a(laws: Val, tmp_dir: Val) -> Val {
    let tp_a = map_put(HashMap::new(), "a", true);
    let ep_e = map_put(HashMap::new(), "!e", true);
    let r1 = xao_st_t9a_type_validation(laws, tmp_dir, tp_a, ep_e);
    let r2 = xao_st_t9a_ret_union(laws, tmp_dir);
    let r3 = xao_st_t9a_params_purity(laws, tmp_dir, ep_e);
    let r4 = xao_st_t9a_law_guards(laws, tmp_dir);
    let r5 = xao_st_t9a_round_trip(laws, tmp_dir);
    let r6 = xao_st_t9a_adversarial(laws, tmp_dir);
    let r7 = xao_st_t9a_round2(laws, tmp_dir);
    if al_truthy(&(r1)) {
        if al_truthy(&(r2)) {
            if al_truthy(&(r3)) {
                if al_truthy(&(r4)) {
                    (if al_truthy(&(r5)) { (if al_truthy(&(r6)) { r7 } else { None }) } else { None })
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

/// t9a part 1: type constructors and validation for (pid M) and (or T1 T2 ...).
// !caps: (!io !fs !try)
pub fn xao_st_t9a_type_validation(laws: Val, tmp_dir: Val, tp_a: Val, ep_e: Val) -> Val {
    let t_types_ok = if al_truthy(&(xao_builtin_type_ctor_p("pid"))) {
        if al_truthy(&(xao_builtin_type_ctor_p("or"))) {
            if al_truthy(&(xao_type_expr_p_with(sym("pid"), None, None))) {
                if al_truthy(&(xao_type_expr_p_with(vec![sym("pid"), sym("i64")], None, None))) {
                    if al_truthy(&(xao_type_expr_p_with(vec![sym("pid"), vec![sym("or"), sym("i64"), sym("str")]], None, None))) {
                        if al_truthy(&(xao_type_expr_p_with(vec![sym("pid"), sym("a")], tp_a, None))) {
                            if al_truthy(&(xao_type_expr_p_with(vec![sym("or"), sym("i64"), sym("str")], None, None))) {
                                if al_truthy(&(xao_type_expr_p_with(vec![sym("or"), sym("i64"), sym("str"), sym("bool")], None, None))) {
                                    if al_truthy(&(xao_type_expr_p_with(
                                            vec![sym("or"), vec![sym("or"), sym("i64"), sym("str")], sym("bool")],
                                            None,
                                            None
                                        ))) {
                                        if al_truthy(&(xao_type_expr_p_with(vec![sym("or"), sym("i64"), None], None, None))) {
                                            if al_truthy(&(xao_type_expr_p_with(vec![sym("or"), None, sym("i64")], None, None))) {
                                                if al_truthy(&(xao_type_expr_p_with(vec![sym("or"), vec![sym("or"), sym("i64"), None], sym("str")], None, None))) {
                                                    if al_truthy(&(xao_type_expr_p_with(vec![sym("or"), vec![sym("pid"), sym("i64")], sym("str")], None, None))) {
                                                        if al_truthy(&(xao_type_expr_p_with_eff(
                                                                vec![sym("or"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")], sym("str")],
                                                                None,
                                                                ep_e,
                                                                None
                                                            ))) {
                                                            if al_truthy(&(xao_type_expr_p_with_eff(
                                                                    vec![sym("pid"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]],
                                                                    None,
                                                                    ep_e,
                                                                    None
                                                                ))) {
                                                                (
                                                                    (xao_type_expr_p_with(sym("or"), None, true)).is_none() &&
                                                                    (
                                                                        (xao_type_expr_p_with(vec![sym("or")], None, true)).is_none() &&
                                                                        (
                                                                            (xao_type_expr_p_with(vec![sym("or"), sym("i64")], None, true)).is_none() &&
                                                                            (
                                                                                (xao_type_expr_p_with(vec![sym("or"), None, None], None, true)).is_none() &&
                                                                                (
                                                                                    (xao_type_expr_p_with(vec![sym("or"), None, vec![sym("or"), None, None]], None, true)).is_none() &&
                                                                                    (
                                                                                        (xao_type_expr_p_with(vec![sym("or"), sym("!vec"), sym("i64")], None, true)).is_none() &&
                                                                                        (
                                                                                            (xao_type_expr_p_with(vec![sym("or"), sym("i64"), vec![sym("!vec"), sym("i64")]], None, true)).is_none() &&
                                                                                            (
                                                                                                (xao_type_expr_p_with(
                                                                                                    vec![sym("or"), sym("i64"), vec![sym("or"), sym("str"), sym("!map")]],
                                                                                                    None,
                                                                                                    true
                                                                                                )).is_none() &&
                                                                                                (
                                                                                                    (xao_type_expr_p_with(vec![sym("or"), vec![sym("list"), None], sym("i64")], None, true)).is_none() &&
                                                                                                    (
                                                                                                        (xao_type_expr_p_with(vec![sym("pid")], None, true)).is_none() &&
                                                                                                        (
                                                                                                            (xao_type_expr_p_with(vec![sym("pid"), sym("i64"), sym("str")], None, true)).is_none() &&
                                                                                                            (
                                                                                                                (xao_type_expr_p_with(vec![sym("pid"), None], None, true)).is_none() &&
                                                                                                                (
                                                                                                                    (xao_type_expr_p_with(vec![sym("pid"), sym("!vec")], None, true)).is_none() &&
                                                                                                                    (
                                                                                                                        (xao_type_expr_p_with(vec![sym("pid"), vec![sym("!vec"), sym("i64")]], None, true)).is_none() &&
                                                                                                                        (
                                                                                                                            (xao_type_expr_p_with(vec![sym("pid"), vec![sym("or"), sym("!vec"), sym("i64")]], None, true)).is_none() &&
                                                                                                                            (
                                                                                                                                (xao_type_expr_p_with_eff(
                                                                                                                                    vec![sym("or"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")], sym("str")],
                                                                                                                                    None,
                                                                                                                                    None,
                                                                                                                                    true
                                                                                                                                )).is_none() &&
                                                                                                                                (xao_type_expr_p_with_eff(
                                                                                                                                    vec![sym("pid"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]],
                                                                                                                                    None,
                                                                                                                                    None,
                                                                                                                                    true
                                                                                                                                )).is_none()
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
                                                                                    )
                                                                                )
                                                                            )
                                                                        )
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
    let r1 = xao_st_report(
        "t9a-type-validation",
        t_types_ok,
        "(pid M) and (or T1 T2 ...) validation, nested or, (or T nil), and !unique/arity rejections"
    );
    r1
}

/// t9a part 2: return type vs refinement disambiguation for unions.
// !caps: (!io !fs !try)
pub fn xao_st_t9a_ret_union(laws: Val, tmp_dir: Val) -> Val {
    let ret_ok = if al_truthy(&(xao_proper_list_all_p(
            vec![
                vec![sym("or"), sym("i64"), sym("str")],
                vec![sym("or"), sym("i64"), sym("str"), sym("bool")],
                vec![sym("or"), sym("i64"), None]
            ],
            (|ty| {
                xao_st_unsplit_type_p(ty)
            })
        ))) {
        if (xao_split_ret_refinement_with(
                vec![vec![sym("or"), sym("i64"), sym("str")], vec![sym("not"), vec![sym("null"), sym("result")]]],
                None
            ) == cons(vec![sym("or"), sym("i64"), sym("str")], vec![sym("not"), vec![sym("null"), sym("result")]])) {
            if al_truthy(&(xao_proper_list_all_p(
                    vec![
                        vec![sym("pid"), sym("i64")],
                        vec![sym("pid"), vec![sym("list"), sym("i64")]],
                        vec![sym("pid"), vec![sym("or"), sym("i64"), sym("str")]],
                        vec![sym("list"), vec![sym("or"), sym("i64"), sym("str")]],
                        vec![sym("option"), vec![sym("or"), sym("i64"), sym("str")]]
                    ],
                    (|ty| {
                        xao_st_unsplit_type_p(ty)
                    })
                ))) {
                (
                    (xao_split_ret_refinement_with(
                        vec![vec![sym("pid"), sym("i64")], vec![sym("not"), vec![sym("null"), sym("result")]]],
                        None
                    ) == cons(vec![sym("pid"), sym("i64")], vec![sym("not"), vec![sym("null"), sym("result")]])) &&
                    (
                        (xao_split_ret_refinement_with(
                            vec![sym("pid"), vec![sym("not"), vec![sym("null"), sym("result")]]],
                            None
                        ) == cons(sym("pid"), vec![sym("not"), vec![sym("null"), sym("result")]])) &&
                        (
                            (xao_split_ret_refinement_with(
                                vec![
                                    sym("pid"),
                                    vec![sym("or"), vec![sym("eq"), sym("result"), sym("p")], vec![sym("null"), sym("result")]]
                                ],
                                None
                            ) == cons(
                                sym("pid"),
                                vec![sym("or"), vec![sym("eq"), sym("result"), sym("p")], vec![sym("null"), sym("result")]]
                            )) &&
                            (
                                (xao_split_ret_refinement_with(
                                    vec![sym("list"), vec![sym("or"), vec![sym(">"), sym("x"), 0], vec![sym("<"), sym("x"), 10]]],
                                    None
                                ) == cons(sym("list"), vec![sym("or"), vec![sym(">"), sym("x"), 0], vec![sym("<"), sym("x"), 10]])) &&
                                (
                                    (xao_split_ret_refinement_with(
                                        vec![
                                            sym("i64"),
                                            vec![sym("or"), vec![sym(">"), sym("result"), 0], vec![sym("="), sym("result"), -1]]
                                        ],
                                        None
                                    ) == cons(
                                        sym("i64"),
                                        vec![sym("or"), vec![sym(">"), sym("result"), 0], vec![sym("="), sym("result"), -1]]
                                    )) &&
                                    (
                                        (xao_user_struct_ret_p(vec![sym("or"), sym("i64"), sym("str")])).is_none() &&
                                        (
                                            (xao_user_struct_ret_p(vec![sym("pid"), sym("i64")])).is_none() &&
                                            (
                                                (xao_user_struct_ret_p(vec![vec![sym("or"), sym("i64"), sym("str")], vec![sym("not"), vec![sym("null"), sym("result")]]])).is_none() &&
                                                (
                                                    (!((head(xao_parse_program("(def f ((x i64)) -> (or i64 str) (->> x (+ 1)))"))).is_none())) &&
                                                    (head(xao_parse_program("(def f ((x i64)) -> ((or i64 str) (->>)) x)"))).is_none()
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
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
    };
    let r2 = xao_st_report(
        "t9a-ret-union-vs-refinement",
        ret_ok,
        "-> (or i64 str) and -> (pid M) parsed as types, not refinements; true refinements preserved"
    );
    r2
}

/// t9a part 3: &rest params, lambda validation and purity classification.
// !caps: (!io !fs !try)
pub fn xao_st_t9a_params_purity(laws: Val, tmp_dir: Val, ep_e: Val) -> Val {
    let params_ok = if al_truthy(&({
            let (ok, fp, rp) = xao_parse_params(vec![vec![sym("a"), sym("i64")], sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("str")]]]);
            if al_truthy(&(ok)) {
                (
                    (fp == vec![vec![sym("a"), sym("i64")]]) &&
                    (rp == vec![sym("xs"), vec![sym("list"), sym("str")]])
                )
            } else {
                None
            }
        })) {
        if al_truthy(&({
                let (ok, fp, rp) = xao_parse_params(vec![sym("&rest"), vec![sym("xs"), vec![sym("list"), vec![sym("or"), sym("i64"), sym("str")]]]]);
                if al_truthy(&(ok)) {
                    (
                        fp.is_none() &&
                        (rp == vec![sym("xs"), vec![sym("list"), vec![sym("or"), sym("i64"), sym("str")]]])
                    )
                } else {
                    None
                }
            })) {
            if al_truthy(&({
                    let (ok, fp, rp) = xao_parse_params(vec![sym("a"), sym("&rest"), sym("xs")]);
                    (if al_truthy(&(ok)) { ((fp == vec![sym("a")]) && (rp == sym("xs"))) } else { None })
                })) {
                if al_truthy(&({
                        let (ok, fp, rp) = xao_parse_params(vec![vec![sym("p"), vec![sym("pid"), sym("i64")]], sym("&rest"), vec![sym("xs"), sym("list")]]);
                        if al_truthy(&(ok)) {
                            (
                                (fp == vec![vec![sym("p"), vec![sym("pid"), sym("i64")]]]) &&
                                (rp == vec![sym("xs"), sym("list")])
                            )
                        } else {
                            None
                        }
                    })) {
                    if al_truthy(&({
                            let (ok, _fp, _rp) = xao_parse_params(vec![sym("a"), sym("&rest")]);
                            ok.is_none()
                        })) {
                        if al_truthy(&({
                                let (ok, _fp, _rp) = xao_parse_params(vec![sym("&rest"), sym("a"), sym("b")]);
                                ok.is_none()
                            })) {
                            if al_truthy(&({
                                    let (ok, _fp, _rp) = xao_parse_params(vec![sym("&rest"), sym("&rest")]);
                                    ok.is_none()
                                })) {
                                if al_truthy(&({
                                        let (ok, _fp, _rp) = xao_parse_params(vec![sym("a"), sym("&rest"), vec![sym("xs"), sym("i64")]]);
                                        ok.is_none()
                                    })) {
                                    if al_truthy(&({
                                            let (ok, _fp, _rp) = xao_parse_params(vec![sym("a"), sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("!vec")]]]);
                                            ok.is_none()
                                        })) {
                                        if al_truthy(&({
                                                let (ok, _fp, _rp) = xao_parse_params(vec![sym("a"), sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("i64"), sym("str")]]]);
                                                ok.is_none()
                                            })) {
                                            if al_truthy(&(xao_valid_lambda_form_p(
                                                    vec![
                                                        sym("lambda"),
                                                        vec![vec![sym("x"), sym("i64")], sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("str")]]],
                                                        sym("->"),
                                                        vec![sym("or"), sym("i64"), sym("str")],
                                                        sym("x")
                                                    ]
                                                ))) {
                                                if al_truthy(&(xao_valid_lambda_form_p(
                                                        vec![
                                                            sym("lambda"),
                                                            vec![
                                                                vec![sym("p"), vec![sym("pid"), sym("i64")]],
                                                                sym("&rest"),
                                                                vec![sym("xs"), vec![sym("list"), vec![sym("pid"), sym("i64")]]]
                                                            ],
                                                            sym("->"),
                                                            vec![sym("pid"), sym("i64")],
                                                            sym("p")
                                                        ]
                                                    ))) {
                                                    if al_truthy(&(xao_valid_lambda_form_p(vec![sym("lambda"), vec![sym("x"), sym("&rest"), sym("xs")], sym("xs")]))) {
                                                        if (xao_valid_lambda_form_p(vec![sym("lambda"), vec![sym("x"), sym("&rest")], sym("x")])).is_none() {
                                                            if (xao_valid_lambda_form_p(vec![sym("lambda"), vec![sym("&rest"), vec![sym("xs"), sym("i64")]], sym("xs")])).is_none() {
                                                                if (xao_valid_lambda_form_p(vec![sym("lambda"), vec![sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("!vec")]]], sym("xs")])).is_none() {
                                                                    if (xao_valid_lambda_form_p(vec![sym("lambda"), vec![vec![sym("x"), vec![sym("or"), sym("!vec"), sym("i64")]]], sym("x")])).is_none() {
                                                                        if (xao_valid_lambda_form_p(vec![sym("lambda"), vec![vec![sym("p"), vec![sym("pid"), sym("!vec")]]], sym("p")])).is_none() {
                                                                            if (xao_valid_lambda_form_p(
                                                                                    vec![
                                                                                        sym("lambda"),
                                                                                        vec![vec![sym("x"), sym("i64")]],
                                                                                        sym("->"),
                                                                                        vec![sym("or"), sym("!vec"), sym("i64")],
                                                                                        sym("x")
                                                                                    ]
                                                                                )).is_none() {
                                                                                if (xao_valid_lambda_form_p(
                                                                                        vec![
                                                                                            sym("lambda"),
                                                                                            vec![vec![sym("x"), sym("i64")]],
                                                                                            sym("->"),
                                                                                            vec![sym("pid"), sym("!vec")],
                                                                                            sym("x")
                                                                                        ]
                                                                                    )).is_none() {
                                                                                    if al_truthy(&(xao_valid_lambda_form_with_p(
                                                                                            vec![
                                                                                                sym("lambda"),
                                                                                                vec![
                                                                                                    vec![
                                                                                                        sym("f"),
                                                                                                        vec![sym("or"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")], sym("str")]
                                                                                                    ],
                                                                                                    sym("&rest"),
                                                                                                    vec![sym("xs"), vec![sym("list"), sym("i64")]]
                                                                                                ],
                                                                                                sym("->"),
                                                                                                sym("i64"),
                                                                                                1
                                                                                            ],
                                                                                            ep_e
                                                                                        ))) {
                                                                                        (xao_valid_lambda_form_p(
                                                                                            vec![
                                                                                                sym("lambda"),
                                                                                                vec![
                                                                                                    vec![
                                                                                                        sym("f"),
                                                                                                        vec![sym("or"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")], sym("str")]
                                                                                                    ]
                                                                                                ],
                                                                                                sym("->"),
                                                                                                sym("i64"),
                                                                                                1
                                                                                            ]
                                                                                        )).is_none()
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
    let imp_forms = tail(xao_parse_program(concat("(def pid-pass ((p (pid i64))) -> (pid i64) p)\n", "(def rest-pure ((n i64) &rest (xs (list (or i64 str)))) -> i64 n)\n", "(def actor-send ((p (pid i64)) (m i64)) !actors (send p m))\n", "(def bad-rest ((n i64) &rest (xs i64)) n)\n")));
    let imp_map = xao_find_impure_defuns(imp_forms);
    let pure_ok = if al_truthy(&(xao_pure_expr_p(vec![sym("pidp"), sym("p")]))) {
        if al_truthy(&(xao_pure_expr_p(vec![sym("list"), sym("p"), sym("q")]))) {
            if al_truthy(&(xao_pure_expr_p(
                    vec![
                        sym("lambda"),
                        vec![vec![sym("p"), vec![sym("pid"), sym("i64")]]],
                        sym("->"),
                        vec![sym("pid"), sym("i64")],
                        sym("p")
                    ]
                ))) {
                if al_truthy(&(xao_pure_expr_p(
                        vec![
                            sym("lambda"),
                            vec![vec![sym("x"), vec![sym("or"), sym("i64"), sym("str")]]],
                            sym("->"),
                            vec![sym("or"), sym("i64"), sym("str")],
                            sym("x")
                        ]
                    ))) {
                    if al_truthy(&(xao_pure_expr_p(
                            vec![
                                sym("lambda"),
                                vec![vec![sym("n"), sym("i64")], sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("i64")]]],
                                sym("->"),
                                vec![sym("list"), sym("i64")],
                                sym("xs")
                            ]
                        ))) {
                        if al_truthy(&(xao_pure_expr_p(
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![vec![sym("x"), vec![sym("or"), sym("i64"), sym("str")]], 1],
                                        vec![vec![sym("p"), vec![sym("pid"), sym("i64")]], sym("q")]
                                    ],
                                    vec![sym("list"), sym("x"), sym("p")]
                                ]
                            ))) {
                            if al_truthy(&(xao_pure_expr_p(
                                    vec![
                                        sym("bind"),
                                        vec![
                                            vec![sym("x"), vec![sym("or"), sym("i64"), sym("str")]],
                                            vec![sym("p"), vec![sym("pid"), sym("i64")]]
                                        ],
                                        sym("q"),
                                        vec![sym("list"), sym("x"), sym("p")]
                                    ]
                                ))) {
                                (
                                    (xao_pure_expr_p(
                                        vec![
                                            sym("bind"),
                                            vec![vec![sym("x"), vec![sym("or"), sym("!vec"), sym("i64")]]],
                                            sym("q"),
                                            sym("x")
                                        ]
                                    )).is_none() &&
                                    (
                                        (xao_pure_expr_p(vec![sym("bind"), vec![vec![sym("p"), vec![sym("pid"), sym("!vec")]]], sym("q"), sym("p")])).is_none() &&
                                        (
                                            (xao_pure_expr_p(vec![sym("send"), sym("p"), 1])).is_none() &&
                                            (
                                                xao_pure_expr_p(vec![sym("recv")]).is_none() &&
                                                (
                                                    (xao_pure_expr_p(vec![sym("recv-match"), vec![sym("m"), sym("m")]])).is_none() &&
                                                    (
                                                        (xao_pure_expr_p(vec![sym("spawn"), sym("worker"), 0])).is_none() &&
                                                        (
                                                            xao_pure_expr_p(vec![sym("self")]).is_none() &&
                                                            (
                                                                (xao_pure_expr_p(vec![sym("lambda"), vec![vec![sym("p"), vec![sym("pid"), sym("!vec")]]], sym("p")])).is_none() &&
                                                                (
                                                                    (xao_pure_expr_p(vec![sym("lambda"), vec![sym("x"), sym("&rest")], sym("x")])).is_none() &&
                                                                    (
                                                                        (!imp_map.contains_key(sym("pid-pass"))) &&
                                                                        (
                                                                            (!imp_map.contains_key(sym("rest-pure"))) &&
                                                                            (imp_map.contains_key(sym("actor-send")) && imp_map.contains_key(sym("bad-rest")))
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
    let r3 = xao_st_report(
        "t9a-params-lambda-purity",
        (if al_truthy(&(params_ok)) { pure_ok } else { None }),
        if (al_truthy(&(params_ok)) && al_truthy(&(pure_ok))) {
            "&rest params, lambda forms, pure (pid M)/union/rest values, and impure actor ops classified"
        } else {
            concat("params=", params_ok.to_string(), " pure=", pure_ok.to_string())
        }
    );
    r3
}

/// t9a part 4: i64 law guards are blocked on union/pid vars and stay active on plain i64 vars.
// !caps: (!io !fs !try)
pub fn xao_st_t9a_law_guards(laws: Val, tmp_dir: Val) -> Val {
    let law_src = concat("(def u-union ((x (or i64 str))) (list (fx+ x 0) (fx* x 1) (fx* x 0) (fx* x 8) (fx- x x) (+ x 0)))\n", "(def u-opt ((x (or i64 nil))) (list (fx+ x 0) (fx* x 8)))\n", "(def u-pid ((p (pid i64))) (list (fx+ p 0) (fx* p 8) (fx* p 0)))\n", "(def u-pid-bare ((p pid)) (list (fx+ p 0) (fx* p 8)))\n", "(def u-let () (let (((x (or i64 str)) 5)) (list (fx+ x 0) (fx* x 8))))\n", "(def u-lam () (lambda ((x (or i64 str)) (p (pid i64))) -> (or i64 str) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n", "(def u-bind ((q (pid i64))) (bind ((x (or i64 str)) (p (pid i64))) (values 5 q) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n", "(def u-setq ((x (or i64 str))) (progn (setq x 5) (fx* x 8)))\n", "(def ok-i64 ((x i64) (u (or i64 str)) (p (pid i64))) -> (or i64 str) (if (null u) (fx+ x 0) (fx* x 8)))\n", "(def ok-rest ((n i64) &rest (xs (list i64))) -> i64 (if (null xs) (fx+ n 0) (fx* n 8)))\n", "(def keep-rest-var ((n i64) &rest (xs (list i64))) (fx* xs 8))\n", "(def bad-def-union ((x (or !vec i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-def-pid ((p (pid !vec)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-def-rest ((n i64) &rest (xs i64)) -> i64 (fx+ n 0))\n");
    let law_exp = vec![
        vec![
            sym("def"),
            sym("u-union"),
            vec![vec![sym("x"), vec![sym("or"), sym("i64"), sym("str")]]],
            vec![
                sym("list"),
                vec![sym("fx+"), sym("x"), 0],
                vec![sym("fx*"), sym("x"), 1],
                vec![sym("fx*"), sym("x"), 0],
                vec![sym("fx*"), sym("x"), 8],
                vec![sym("fx-"), sym("x"), sym("x")],
                vec![sym("+"), sym("x"), 0]
            ]
        ],
        vec![
            sym("def"),
            sym("u-opt"),
            vec![vec![sym("x"), vec![sym("or"), sym("i64"), None]]],
            vec![sym("list"), vec![sym("fx+"), sym("x"), 0], vec![sym("fx*"), sym("x"), 8]]
        ],
        vec![
            sym("def"),
            sym("u-pid"),
            vec![vec![sym("p"), vec![sym("pid"), sym("i64")]]],
            vec![
                sym("list"),
                vec![sym("fx+"), sym("p"), 0],
                vec![sym("fx*"), sym("p"), 8],
                vec![sym("fx*"), sym("p"), 0]
            ]
        ],
        vec![
            sym("def"),
            sym("u-pid-bare"),
            vec![vec![sym("p"), sym("pid")]],
            vec![sym("list"), vec![sym("fx+"), sym("p"), 0], vec![sym("fx*"), sym("p"), 8]]
        ],
        vec![
            sym("def"),
            sym("u-let"),
            None,
            vec![
                sym("let"),
                vec![vec![vec![sym("x"), vec![sym("or"), sym("i64"), sym("str")]], 5]],
                vec![sym("list"), vec![sym("fx+"), sym("x"), 0], vec![sym("fx*"), sym("x"), 8]]
            ]
        ],
        vec![
            sym("def"),
            sym("u-lam"),
            None,
            vec![
                sym("lambda"),
                vec![
                    vec![sym("x"), vec![sym("or"), sym("i64"), sym("str")]],
                    vec![sym("p"), vec![sym("pid"), sym("i64")]]
                ],
                sym("->"),
                vec![sym("or"), sym("i64"), sym("str")],
                vec![
                    sym("list"),
                    vec![sym("fx+"), sym("x"), 0],
                    vec![sym("fx*"), sym("x"), 8],
                    vec![sym("fx*"), sym("p"), 8]
                ]
            ]
        ],
        vec![
            sym("def"),
            sym("u-bind"),
            vec![vec![sym("q"), vec![sym("pid"), sym("i64")]]],
            vec![
                sym("bind"),
                vec![
                    vec![sym("x"), vec![sym("or"), sym("i64"), sym("str")]],
                    vec![sym("p"), vec![sym("pid"), sym("i64")]]
                ],
                vec![sym("values"), 5, sym("q")],
                vec![
                    sym("list"),
                    vec![sym("fx+"), sym("x"), 0],
                    vec![sym("fx*"), sym("x"), 8],
                    vec![sym("fx*"), sym("p"), 8]
                ]
            ]
        ],
        vec![
            sym("def"),
            sym("u-setq"),
            vec![vec![sym("x"), vec![sym("or"), sym("i64"), sym("str")]]],
            vec![sym("progn"), vec![sym("setq"), sym("x"), 5], vec![sym("fx*"), sym("x"), 8]]
        ],
        vec![
            sym("def"),
            sym("ok-i64"),
            vec![
                vec![sym("x"), sym("i64")],
                vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]],
                vec![sym("p"), vec![sym("pid"), sym("i64")]]
            ],
            sym("->"),
            vec![sym("or"), sym("i64"), sym("str")],
            vec![sym("if"), vec![sym("null"), sym("u")], sym("x"), vec![sym("fxshl"), sym("x"), 3]]
        ],
        vec![
            sym("def"),
            sym("ok-rest"),
            vec![vec![sym("n"), sym("i64")], sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("i64")]]],
            sym("->"),
            sym("i64"),
            vec![sym("if"), vec![sym("null"), sym("xs")], sym("n"), vec![sym("fxshl"), sym("n"), 3]]
        ],
        vec![
            sym("def"),
            sym("keep-rest-var"),
            vec![vec![sym("n"), sym("i64")], sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("i64")]]],
            vec![sym("fx*"), sym("xs"), 8]
        ],
        vec![
            sym("def"),
            sym("bad-def-union"),
            vec![vec![sym("x"), vec![sym("or"), sym("!vec"), sym("i64")]], vec![sym("n"), sym("i64")]],
            sym("->"),
            sym("i64"),
            vec![sym("fx+"), sym("n"), 0]
        ],
        vec![
            sym("def"),
            sym("bad-def-pid"),
            vec![vec![sym("p"), vec![sym("pid"), sym("!vec")]], vec![sym("n"), sym("i64")]],
            sym("->"),
            sym("i64"),
            vec![sym("fx+"), sym("n"), 0]
        ],
        vec![
            sym("def"),
            sym("bad-def-rest"),
            vec![vec![sym("n"), sym("i64")], sym("&rest"), vec![sym("xs"), sym("i64")]],
            sym("->"),
            sym("i64"),
            vec![sym("fx+"), sym("n"), 0]
        ]
    ];
    let law_prog_ok = xao_st_check_prog("t9a-law-guards-prog", law_src, law_exp, laws);
    let lmap = xao_build_law_map(laws);
    let iv_nonint = map_put(map_put(HashMap::new(), sym("u"), sym("non-int")), sym("n"), sym("fix"));
    let ver_ok = if (xao_verify_one_step_ctx(
            vec![sym("fx*"), sym("u"), 8],
            vec![sym("fxshl"), sym("u"), 3],
            sym("fxmul-8-r"),
            sym("fwd"),
            lmap,
            None,
            HashMap::new(),
            iv_nonint
        )).is_none() {
        if (xao_verify_one_step_ctx(
                vec![sym("fx+"), sym("u"), 0],
                sym("u"),
                sym("fxadd-zero-r"),
                sym("fwd"),
                lmap,
                None,
                HashMap::new(),
                iv_nonint
            )).is_none() {
            if al_truthy(&(xao_verify_one_step_ctx(
                    vec![sym("fx*"), sym("n"), 8],
                    vec![sym("fxshl"), sym("n"), 3],
                    sym("fxmul-8-r"),
                    sym("fwd"),
                    lmap,
                    None,
                    HashMap::new(),
                    iv_nonint
                ))) {
                xao_verify_one_step_ctx(
                    vec![
                        sym("lambda"),
                        vec![vec![sym("x"), sym("i64")], sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("str")]]],
                        sym("->"),
                        vec![sym("or"), sym("i64"), sym("str")],
                        vec![sym("fx+"), sym("n"), 0]
                    ],
                    vec![
                        sym("lambda"),
                        vec![vec![sym("x"), sym("i64")], sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("str")]]],
                        sym("->"),
                        vec![sym("or"), sym("i64"), sym("str")],
                        sym("n")
                    ],
                    sym("fxadd-zero-r"),
                    sym("fwd"),
                    lmap,
                    None,
                    HashMap::new(),
                    iv_nonint
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let r4 = xao_st_report(
        "t9a-law-guards-and-verifier",
        (if al_truthy(&(law_prog_ok)) { ver_ok } else { None }),
        "i64 laws blocked on union/pid/rest vars, active on plain i64, verifier consistent"
    );
    r4
}

/// t9a part 5: round-trip preservation across def/lambda/let/bind/struct/data/type plus Lean cert emission.
// !caps: (!io !fs !try)
pub fn xao_st_t9a_round_trip(laws: Val, tmp_dir: Val) -> Val {
    let rt_src = concat("(type msg-t (or i64 str))\n", "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n", "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n", "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v (fx+ n 0))) (fx+ n 0)))))\n");
    let rt_exp = concat("(type msg-t (or i64 str))\n\n", "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n\n", "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n\n", "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v n)) n))))\n");
    let rt_ok = xao_st_check_text("t9a-round-trip-text", rt_src, rt_exp, laws);
    let cert_p = xao_parse_program(concat("(def cert-t9a ((n i64) (u (or i64 str)) (p (pid i64)) &rest (xs (list str))) -> i64 (fx+ n 0))\n", "(def cert-t9a-let ((n i64)) -> i64 (let (((u (or i64 str)) 5)) (fx+ n 0)))\n"));
    let cert_ok = if al_truthy(&(head(cert_p))) {
        {
            let (of, _sv, cr) = xao_optimize_program_cert_ex(tail(cert_p), laws, 4, 250, true);
            let lean_txt = xao_emit_lean_proof_text(cr, laws);
            if (of == vec![
                    vec![
                        sym("def"),
                        sym("cert-t9a"),
                        vec![
                            vec![sym("n"), sym("i64")],
                            vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]],
                            vec![sym("p"), vec![sym("pid"), sym("i64")]],
                            sym("&rest"),
                            vec![sym("xs"), vec![sym("list"), sym("str")]]
                        ],
                        sym("->"),
                        sym("i64"),
                        sym("n")
                    ],
                    vec![
                        sym("def"),
                        sym("cert-t9a-let"),
                        vec![vec![sym("n"), sym("i64")]],
                        sym("->"),
                        sym("i64"),
                        vec![sym("let"), vec![vec![vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]], 5]], sym("n")]
                    ]
                ]) {
                if al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_cert_t9a_sound"))) {
                    if al_truthy(&(xao_str_contains_p(lean_txt, "theorem opt_cert_t9a_let_sound"))) {
                        if al_truthy(&(xao_str_contains_p(lean_txt, "(p_n : BitVec 61)"))) {
                            if al_truthy(&(xao_str_contains_p(lean_txt, "(p_u : OptVal)"))) {
                                if al_truthy(&(xao_str_contains_p(lean_txt, "(p_p : OptVal)"))) {
                                    if al_truthy(&(xao_str_contains_p(lean_txt, "(p_xs : OptVal)"))) {
                                        (!(al_truthy(&(xao_str_contains_p(lean_txt, "p___rest")))))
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
    } else {
        None
    };
    let r5 = xao_st_report(
        "t9a-round-trip-and-lean-cert",
        (if al_truthy(&(rt_ok)) { cert_ok } else { None }),
        "byte-identical annotation round-trip across def/lambda/let/bind/struct/data/type and Lean cert ok"
    );
    r5
}

/// t9a part 6: adversarial audit regressions CRITICAL-1/2, HIGH-1/2/3 and MEDIUM-1/2.
// !caps: (!io !fs !try)
pub fn xao_st_t9a_adversarial(laws: Val, tmp_dir: Val) -> Val {
    let adv_unit_ok = if al_truthy(&(xao_type_expr_p_with(vec![sym("result"), sym("i64"), sym("str")], None, true))) {
        if al_truthy(&(xao_type_expr_p_with(vec![sym("pid"), vec![sym("result"), sym("i64"), sym("str")]], None, true))) {
            if al_truthy(&(xao_type_expr_p_with(vec![sym("or"), vec![sym("result"), sym("i64"), sym("str")], None], None, true))) {
                if (xao_split_ret_refinement_with(vec![sym("pid"), vec![sym("result"), sym("i64"), sym("str")]], None) == cons(vec![sym("pid"), vec![sym("result"), sym("i64"), sym("str")]], None)) {
                    if (xao_split_ret_refinement_with(vec![sym("list"), vec![sym("result"), sym("i64"), sym("str")]], None) == cons(vec![sym("list"), vec![sym("result"), sym("i64"), sym("str")]], None)) {
                        if (xao_split_ret_refinement_with(
                                vec![sym("option"), vec![sym("result"), sym("i64"), sym("str")]],
                                None
                            ) == cons(vec![sym("option"), vec![sym("result"), sym("i64"), sym("str")]], None)) {
                            if (xao_split_ret_refinement_with(vec![sym("pid"), vec![sym("or"), sym("!vec"), sym("i64")]], None) == cons(vec![sym("pid"), vec![sym("or"), sym("!vec"), sym("i64")]], None)) {
                                if (xao_split_ret_refinement_with(vec![sym("option"), vec![sym("or"), sym("!vec"), sym("i64")]], None) == cons(vec![sym("option"), vec![sym("or"), sym("!vec"), sym("i64")]], None)) {
                                    if al_truthy(&({
                                            let (ok, _fp, _rp) = xao_parse_params(vec![sym("a"), sym("&rest"), true]);
                                            ok.is_none()
                                        })) {
                                        if (xao_valid_lambda_form_p(
                                                vec![
                                                    sym("lambda"),
                                                    vec![sym("a"), sym("&rest"), vec![true, vec![sym("list"), sym("i64")]]],
                                                    sym("a")
                                                ]
                                            )).is_none() {
                                            if al_truthy(&({
                                                    let (ok, _fp, _rp) = xao_parse_params(vec![sym("xs"), sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("i64")]]]);
                                                    ok.is_none()
                                                })) {
                                                if (xao_valid_lambda_form_p(vec![sym("lambda"), vec![sym("xs"), sym("&rest"), sym("xs")], sym("xs")])).is_none() {
                                                    if al_truthy(&({
                                                            let (ok, _fp, _rp) = xao_parse_params(vec![sym("_"), sym("_"), sym("&rest"), vec![sym("xs"), vec![sym("list"), sym("i64")]]]);
                                                            ok
                                                        })) {
                                                        (
                                                            (xao_pure_expr_p(vec![sym("let"), vec![vec![vec![sym("x"), vec![sym("or"), sym("!vec"), sym("i64")]], 1]], sym("x")])).is_none() &&
                                                            (
                                                                (xao_pure_expr_p(vec![sym("let"), vec![vec![vec![sym("p"), vec![sym("pid"), sym("!vec")]], sym("q")]], sym("p")])).is_none() &&
                                                                (
                                                                    (xao_pure_expr_p(vec![sym("let*"), vec![vec![vec![sym("x"), vec![sym("or"), None, None]], 1]], sym("x")])).is_none() &&
                                                                    (
                                                                        (xao_pure_expr_p(vec![sym("let"), vec![vec![vec![sym("&rest"), sym("i64")], 1]], 1])).is_none() &&
                                                                        (xao_pure_expr_p(vec![sym("let"), vec![vec![vec![sym("x"), sym("i64"), sym("extra")]], 1], sym("x")])).is_none()
                                                                    )
                                                                )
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
    let adv_src = concat("(type msg-t (or i64 str))\n", "(def c1-compound ((u (or i64 str)) (p (pid i64)) &rest (xs (list (or i64 str)))) (list (fx* (let ((y u)) y) 8) (fx* (cond (t u)) 8) (fx* (match u (v v)) 8) (fx* (car xs) 8) (fx* (or u \"hi\") 8) (fx* (and t u) 8) (fx* (case 1 (1 p)) 8) (fx* (bind (a) u a) 8) (fx* (with-arena u) 8) (fx* (pidp p) 8) (fx* (list p) 8) (fx* 'foo 8)))\n", "(def c2-alias ((c bool) (u (or i64 str)) (p (pid i64)) &rest xs) (list (let ((y u)) (fx* y 8)) (let* ((y p)) (fx* y 8)) (let ((y xs)) (fx* y 8)) (let ((y (if c u 5))) (fx* y 8)) (fx* xs 8) (lambda ((n i64) &rest ys) (fx* ys 8))))\n", "(def c2-type-alias ((m msg-t)) (list (fx* m 8) (let (((k msg-t) 5)) (fx+ k 0))))\n", "(def c2-match-setq ((u (or i64 str))) !actors (list (match u (v (fx* v 8))) (match u (u (fx* u 8))) (recv-match (m (fx* m 8))) (let ((y 5)) (setq y u) (fx* y 8))))\n", "(def h1-result-param ((r (Result i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "(def h1-result-ret ((r (Result i64 str)) (n i64)) -> (Result i64 str) (Ok (fx+ 2 3)))\n", "(def h2-bad1 ((n i64)) -> (pid (or !vec i64)) (fx+ n 0))\n", "(def h2-bad2 ((n i64)) -> (list (or !vec i64)) (fx+ n 0))\n", "(def h2-bad3 ((n i64)) -> (pid (or nil nil)) (fx+ n 0))\n", "(def h2-bad4 ((n i64)) -> (pid (or i64)) (fx+ n 0))\n", "(def h2-bad5 ((n i64)) -> (pid (or (fn (i64) i64 !e) str)) (fx+ n 0))\n", "(def h2-bad6 ((n i64)) -> (Option (or !vec i64)) (fx+ n 0))\n", "(def h3-bad-let ((n i64)) -> i64 (let (((x (or !vec i64)) 1)) (fx+ n 0)))\n");
    let adv_exp = vec![
        vec![sym("type"), sym("msg-t"), vec![sym("or"), sym("i64"), sym("str")]],
        vec![
            sym("def"),
            sym("c1-compound"),
            vec![
                vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]],
                vec![sym("p"), vec![sym("pid"), sym("i64")]],
                sym("&rest"),
                vec![sym("xs"), vec![sym("list"), vec![sym("or"), sym("i64"), sym("str")]]]
            ],
            vec![
                sym("list"),
                vec![sym("fx*"), vec![sym("let"), vec![vec![sym("y"), sym("u")]], sym("y")], 8],
                vec![sym("fx*"), vec![sym("cond"), vec![true, sym("u")]], 8],
                vec![sym("fx*"), vec![sym("match"), sym("u"), vec![sym("v"), sym("v")]], 8],
                vec![sym("fx*"), vec![sym("car"), sym("xs")], 8],
                vec![sym("fx*"), vec![sym("or"), sym("u"), "hi"], 8],
                vec![sym("fx*"), vec![sym("and"), true, sym("u")], 8],
                vec![sym("fx*"), vec![sym("case"), 1, vec![1, sym("p")]], 8],
                vec![sym("fx*"), vec![sym("bind"), vec![sym("a")], sym("u"), sym("a")], 8],
                vec![sym("fx*"), vec![sym("with-arena"), sym("u")], 8],
                vec![sym("fx*"), vec![sym("pidp"), sym("p")], 8],
                vec![sym("fx*"), vec![sym("list"), sym("p")], 8],
                vec![sym("fx*"), vec![sym("quote"), sym("foo")], 8]
            ]
        ],
        vec![
            sym("def"),
            sym("c2-alias"),
            vec![
                vec![sym("c"), sym("bool")],
                vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]],
                vec![sym("p"), vec![sym("pid"), sym("i64")]],
                sym("&rest"),
                sym("xs")
            ],
            vec![
                sym("list"),
                vec![sym("let"), vec![vec![sym("y"), sym("u")]], vec![sym("fx*"), sym("y"), 8]],
                vec![sym("let*"), vec![vec![sym("y"), sym("p")]], vec![sym("fx*"), sym("y"), 8]],
                vec![sym("let"), vec![vec![sym("y"), sym("xs")]], vec![sym("fx*"), sym("y"), 8]],
                vec![
                    sym("let"),
                    vec![vec![sym("y"), vec![sym("if"), sym("c"), sym("u"), 5]]],
                    vec![sym("fx*"), sym("y"), 8]
                ],
                vec![sym("fx*"), sym("xs"), 8],
                vec![
                    sym("lambda"),
                    vec![vec![sym("n"), sym("i64")], sym("&rest"), sym("ys")],
                    vec![sym("fx*"), sym("ys"), 8]
                ]
            ]
        ],
        vec![
            sym("def"),
            sym("c2-type-alias"),
            vec![vec![sym("m"), sym("msg-t")]],
            vec![
                sym("list"),
                vec![sym("fx*"), sym("m"), 8],
                vec![sym("let"), vec![vec![vec![sym("k"), sym("msg-t")], 5]], vec![sym("fx+"), sym("k"), 0]]
            ]
        ],
        vec![
            sym("def"),
            sym("c2-match-setq"),
            vec![vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]]],
            sym("!actors"),
            vec![
                sym("list"),
                vec![sym("match"), sym("u"), vec![sym("v"), vec![sym("fx*"), sym("v"), 8]]],
                vec![sym("match"), sym("u"), vec![sym("u"), vec![sym("fx*"), sym("u"), 8]]],
                vec![sym("recv-match"), vec![sym("m"), vec![sym("fx*"), sym("m"), 8]]],
                vec![
                    sym("let"),
                    vec![vec![sym("y"), 5]],
                    vec![sym("setq"), sym("y"), sym("u")],
                    vec![sym("fx*"), sym("y"), 8]
                ]
            ]
        ],
        vec![
            sym("def"),
            sym("h1-result-param"),
            vec![vec![sym("r"), vec![sym("result"), sym("i64"), sym("str")]], vec![sym("n"), sym("i64")]],
            sym("->"),
            sym("i64"),
            sym("n")
        ],
        vec![
            sym("def"),
            sym("h1-result-ret"),
            vec![vec![sym("r"), vec![sym("result"), sym("i64"), sym("str")]], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("result"), sym("i64"), sym("str")],
            vec![sym("ok"), 5]
        ],
        vec![
            sym("def"),
            sym("h2-bad1"),
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("pid"), vec![sym("or"), sym("!vec"), sym("i64")]],
            vec![sym("fx+"), sym("n"), 0]
        ],
        vec![
            sym("def"),
            sym("h2-bad2"),
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("list"), vec![sym("or"), sym("!vec"), sym("i64")]],
            vec![sym("fx+"), sym("n"), 0]
        ],
        vec![
            sym("def"),
            sym("h2-bad3"),
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("pid"), vec![sym("or"), None, None]],
            vec![sym("fx+"), sym("n"), 0]
        ],
        vec![
            sym("def"),
            sym("h2-bad4"),
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("pid"), vec![sym("or"), sym("i64")]],
            vec![sym("fx+"), sym("n"), 0]
        ],
        vec![
            sym("def"),
            sym("h2-bad5"),
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![
                sym("pid"),
                vec![sym("or"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")], sym("str")]
            ],
            vec![sym("fx+"), sym("n"), 0]
        ],
        vec![
            sym("def"),
            sym("h2-bad6"),
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("option"), vec![sym("or"), sym("!vec"), sym("i64")]],
            vec![sym("fx+"), sym("n"), 0]
        ],
        vec![
            sym("def"),
            sym("h3-bad-let"),
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            sym("i64"),
            vec![
                sym("let"),
                vec![vec![vec![sym("x"), vec![sym("or"), sym("!vec"), sym("i64")]], 1]],
                vec![sym("fx+"), sym("n"), 0]
            ]
        ]
    ];
    let adv_prog_ok = xao_st_check_prog("t9a-adv-regressions-prog", adv_src, adv_exp, laws);
    let res_imp_map = xao_find_impure_defuns(tail(xao_parse_program("(def h1-pure ((r (Result i64 str))) -> (Result i64 str) r)")));
    let adv_imp_ok = (!res_imp_map.contains_key(sym("h1-pure")));
    let r6 = xao_st_report(
        "t9a-adversarial-regressions",
        if al_truthy(&(adv_unit_ok)) {
            (if al_truthy(&(adv_prog_ok)) { adv_imp_ok } else { None })
        } else {
            None
        },
        if (al_truthy(&(adv_unit_ok)) && al_truthy(&(adv_prog_ok)) && al_truthy(&(adv_imp_ok))) {
            "CRITICAL-1/2, HIGH-1/2/3, MEDIUM-1/2 regressions all verified"
        } else {
            concat("unit=", adv_unit_ok.to_string(), " prog=", adv_prog_ok.to_string(), " imp=", adv_imp_ok.to_string())
        }
    );
    r6
}

/// t9a part 7: round-2 cross-tool adversarial regressions (HIGH-1/2, MEDIUM-1/3/4, LOW-1).
// !caps: (!io !fs !try)
pub fn xao_st_t9a_round2(laws: Val, tmp_dir: Val) -> Val {
    let h2_src = concat("(def (f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n", "(def (f2 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (fx* (let (((h (fn (i64) i64 !e)) g)) n) 8))\n", "(def (f3 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let* (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n");
    let h2_exp = vec![
        vec![
            sym("def"),
            vec![sym("f"), sym("!e")],
            vec![
                vec![sym("g"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            sym("i64"),
            vec![
                sym("let"),
                vec![vec![vec![sym("h"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]], sym("g")]],
                sym("n")
            ]
        ],
        vec![
            sym("def"),
            vec![sym("f2"), sym("!e")],
            vec![
                vec![sym("g"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            sym("i64"),
            vec![
                sym("fxshl"),
                vec![
                    sym("let"),
                    vec![vec![vec![sym("h"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]], sym("g")]],
                    sym("n")
                ],
                3
            ]
        ],
        vec![
            sym("def"),
            vec![sym("f3"), sym("!e")],
            vec![
                vec![sym("g"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            sym("i64"),
            vec![
                sym("let*"),
                vec![vec![vec![sym("h"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]], sym("g")]],
                sym("n")
            ]
        ]
    ];
    let h2_p = xao_parse_program(h2_src);
    let h2_ok = if al_truthy(&(head(h2_p))) {
        {
            let (of1, sv1, _cr1) = xao_optimize_program_cert_ex(tail(h2_p), laws, 4, 250, None);
            let (of2, sv2, cr2) = xao_optimize_program_cert_ex(tail(h2_p), laws, 4, 250, true);
            let lt = xao_emit_lean_proof_text(cr2, laws);
            if (of1 == h2_exp) {
                if (of2 == h2_exp) {
                    if (al_at(sv1, 1) == 3) {
                        if (al_at(sv2, 1) == 3) {
                            if (al_at(sv2, 2) == 3) {
                                if al_truthy(&(xao_str_contains_p(lt, "theorem opt_f_sound"))) {
                                    if al_truthy(&(xao_str_contains_p(lt, "theorem opt_f2_sound"))) {
                                        xao_str_contains_p(lt, "theorem opt_f3_sound")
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
    } else {
        None
    };
    let h1_src = concat("(def h1-a ((u (or i64 str))) (bind (x) (values u) (fx* x 8)))\n", "(def h1-b ((p (pid i64))) (bind (x) (values p) (fx* x 8)))\n", "(def h1-c ((u (or i64 str))) (mv-let (x) (values u) (fx* x 8)))\n", "(def h1-d ((u (or i64 str)) (n i64)) (bind (x y) (values u n) (list (fx* x 8) (fx* y 8))))\n");
    let h1_exp = vec![
        vec![
            sym("def"),
            sym("h1-a"),
            vec![vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]]],
            vec![sym("bind"), vec![sym("x")], vec![sym("values"), sym("u")], vec![sym("fx*"), sym("x"), 8]]
        ],
        vec![
            sym("def"),
            sym("h1-b"),
            vec![vec![sym("p"), vec![sym("pid"), sym("i64")]]],
            vec![sym("bind"), vec![sym("x")], vec![sym("values"), sym("p")], vec![sym("fx*"), sym("x"), 8]]
        ],
        vec![
            sym("def"),
            sym("h1-c"),
            vec![vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]]],
            vec![sym("mv-let"), vec![sym("x")], vec![sym("values"), sym("u")], vec![sym("fx*"), sym("x"), 8]]
        ],
        vec![
            sym("def"),
            sym("h1-d"),
            vec![vec![sym("u"), vec![sym("or"), sym("i64"), sym("str")]], vec![sym("n"), sym("i64")]],
            vec![
                sym("bind"),
                vec![sym("x"), sym("y")],
                vec![sym("values"), sym("u"), sym("n")],
                vec![sym("list"), vec![sym("fx*"), sym("x"), 8], vec![sym("fxshl"), sym("y"), 3]]
            ]
        ]
    ];
    let h1_ok = xao_st_check_prog("t9a-r2-h1-bind-mv-prog", h1_src, h1_exp, laws);
    let m1_src = concat("(def ok-p ((x i64)) -> bool t)\n", "(def m1-f ((p pid) (n i64)) -> (pid (or (ok-p n) (= n 0))) (progn (fx+ n 0) p))\n", "(def m1-g ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p 1))) (progn (fx+ n 0) p))\n", "(def m1-g2 ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p n))) (progn (fx+ n 0) p))\n", "(def m1-h ((p pid)) -> (pid (or t)) p)\n");
    let m1_exp = vec![
        vec![sym("def"), sym("ok-p"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("bool"), true],
        vec![
            sym("def"),
            sym("m1-f"),
            vec![vec![sym("p"), sym("pid")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("pid"), vec![sym("or"), vec![sym("ok-p"), sym("n")], vec![sym("="), sym("n"), 0]]],
            vec![sym("progn"), sym("n"), sym("p")]
        ],
        vec![
            sym("def"),
            sym("m1-g"),
            vec![vec![sym("p"), sym("pid")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("pid"), vec![sym("or"), vec![sym("ok-p"), sym("n")], vec![sym("ok-p"), 1]]],
            vec![sym("progn"), sym("n"), sym("p")]
        ],
        vec![
            sym("def"),
            sym("m1-g2"),
            vec![vec![sym("p"), sym("pid")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("pid"), vec![sym("or"), vec![sym("ok-p"), sym("n")], vec![sym("ok-p"), sym("n")]]],
            vec![sym("progn"), sym("n"), sym("p")]
        ],
        vec![
            sym("def"),
            sym("m1-h"),
            vec![vec![sym("p"), sym("pid")]],
            sym("->"),
            vec![sym("pid"), vec![sym("or"), true]],
            sym("p")
        ]
    ];
    let m1_ok = xao_st_check_prog("t9a-r2-m1-or-pred-prog", m1_src, m1_exp, laws);
    let m3_ok = if al_truthy(&(xao_st_check_prog(
            "t9a-r2-m3a-alias-uniq-reject",
            "(type UV (!vec i64))\n(def f ((n i64) (x (or i64 UV)) (p (pid UV))) -> i64 (fx+ n 0))\n",
            vec![
                vec![sym("type"), sym("uv"), vec![sym("!vec"), sym("i64")]],
                vec![
                    sym("def"),
                    sym("f"),
                    vec![
                        vec![sym("n"), sym("i64")],
                        vec![sym("x"), vec![sym("or"), sym("i64"), sym("uv")]],
                        vec![sym("p"), vec![sym("pid"), sym("uv")]]
                    ],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("n"), 0]
                ]
            ],
            laws
        ))) {
        if al_truthy(&(xao_st_check_prog(
                "t9a-r2-m3b-alias-rest-list",
                "(type StrList (list str))\n(def f ((n i64) &rest (xs StrList)) -> i64 !io (fx+ n 0))\n",
                vec![
                    vec![sym("type"), sym("strlist"), vec![sym("list"), sym("str")]],
                    vec![
                        sym("def"),
                        sym("f"),
                        vec![vec![sym("n"), sym("i64")], sym("&rest"), vec![sym("xs"), sym("strlist")]],
                        sym("->"),
                        sym("i64"),
                        sym("!io"),
                        sym("n")
                    ]
                ],
                laws
            ))) {
            if al_truthy(&(xao_st_check_prog(
                    "t9a-r2-m3c-reserved-pid-alias",
                    "(type (pid a) (list a))\n(def f ((n i64) (p (pid i64))) -> i64 (fx+ n 0))\n",
                    vec![
                        vec![sym("type"), vec![sym("pid"), sym("a")], vec![sym("list"), sym("a")]],
                        vec![
                            sym("def"),
                            sym("f"),
                            vec![vec![sym("n"), sym("i64")], vec![sym("p"), vec![sym("pid"), sym("i64")]]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("fx+"), sym("n"), 0]
                        ]
                    ],
                    laws
                ))) {
                if al_truthy(&(xao_st_check_prog(
                        "t9a-r2-m3d-bad-alias-nil-nil",
                        "(type U (or nil nil))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                        vec![
                            vec![sym("type"), sym("u"), vec![sym("or"), None, None]],
                            vec![
                                sym("def"),
                                sym("f"),
                                vec![vec![sym("n"), sym("i64")]],
                                sym("->"),
                                sym("i64"),
                                vec![sym("fx+"), sym("n"), 0]
                            ]
                        ],
                        laws
                    ))) {
                    if al_truthy(&(xao_st_check_prog(
                            "t9a-r2-m3e-bad-alias-arity",
                            "(type U (or i64))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                            vec![
                                vec![sym("type"), sym("u"), vec![sym("or"), sym("i64")]],
                                vec![
                                    sym("def"),
                                    sym("f"),
                                    vec![vec![sym("n"), sym("i64")]],
                                    sym("->"),
                                    sym("i64"),
                                    vec![sym("fx+"), sym("n"), 0]
                                ]
                            ],
                            laws
                        ))) {
                        xao_st_check_prog(
                            "t9a-r2-m3f-cyclic-alias",
                            "(type A B)\n(type B A)\n(def f ((n i64) (x A)) -> i64 (fx+ n 0))\n",
                            vec![
                                vec![sym("type"), sym("a"), sym("b")],
                                vec![sym("type"), sym("b"), sym("a")],
                                vec![
                                    sym("def"),
                                    sym("f"),
                                    vec![vec![sym("n"), sym("i64")], vec![sym("x"), sym("a")]],
                                    sym("->"),
                                    sym("i64"),
                                    vec![sym("fx+"), sym("n"), 0]
                                ]
                            ],
                            laws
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
    let m4_l1_ok = if (xao_type_expr_p_with(
            vec![sym("or"), sym("i64"), vec![sym("values"), sym("i64"), sym("str")]],
            None,
            true
        )).is_none() {
        if (xao_type_expr_p_with(vec![sym("pid"), vec![sym("values"), sym("i64"), sym("str")]], None, true)).is_none() {
            if (xao_type_expr_p_with(vec![sym("or"), sym("i64"), string_to_symbol("nil")], None, true)).is_none() {
                if al_truthy(&(xao_st_check_prog(
                        "t9a-r2-m4-nested-values-reject",
                        "(def f ((n i64) (x (or i64 (values i64 str))) (p (pid (values i64 str)))) -> i64 (fx+ n 0))\n",
                        vec![
                            vec![
                                sym("def"),
                                sym("f"),
                                vec![
                                    vec![sym("n"), sym("i64")],
                                    vec![sym("x"), vec![sym("or"), sym("i64"), vec![sym("values"), sym("i64"), sym("str")]]],
                                    vec![sym("p"), vec![sym("pid"), vec![sym("values"), sym("i64"), sym("str")]]]
                                ],
                                sym("->"),
                                sym("i64"),
                                vec![sym("fx+"), sym("n"), 0]
                            ]
                        ],
                        laws
                    ))) {
                    xao_st_check_prog(
                        "t9a-r2-l1-escaped-nil-reject",
                        "(def f ((n i64) (x (or i64 |nil|))) -> i64 (fx+ n 0))\n",
                        vec![
                            vec![
                                sym("def"),
                                sym("f"),
                                vec![
                                    vec![sym("n"), sym("i64")],
                                    vec![sym("x"), vec![sym("or"), sym("i64"), string_to_symbol("nil")]]
                                ],
                                sym("->"),
                                sym("i64"),
                                vec![sym("fx+"), sym("n"), 0]
                            ]
                        ],
                        laws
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
    let r7 = xao_st_report(
        "t9a-round2-cross-tool-regressions",
        if al_truthy(&(h2_ok)) {
            if al_truthy(&(h1_ok)) {
                (if al_truthy(&(m1_ok)) { (if al_truthy(&(m3_ok)) { m4_l1_ok } else { None }) } else { None })
            } else {
                None
            }
        } else {
            None
        },
        if (al_truthy(&(h2_ok)) &&
                al_truthy(&(h1_ok)) &&
                al_truthy(&(m1_ok)) &&
                al_truthy(&(m3_ok)) &&
                al_truthy(&(m4_l1_ok))) {
            "HIGH-2, HIGH-1, MEDIUM-1, MEDIUM-3, MEDIUM-4, LOW-1 all verified"
        } else {
            concat("h2=", h2_ok.to_string(), " h1=", h1_ok.to_string(), " m1=", m1_ok.to_string(), " m3=", m3_ok.to_string(), " m4l1=", m4_l1_ok.to_string())
        }
    );
    r7
}

/// Check a type-declaration fixture without involving the optimizer or relying on a particular error message.
// local
fn xao_st_invalid_decl_p(src: String) -> bool {
    (head(xao_collect_and_validate_aliases(tail(xao_parse_program(src)), HashMap::new()))).is_none()
}

/// Self-test Wave-T9B support: !e effect parameters in struct/data/type headers, length-indexed vectors, return-refinement preservation, end-to-end round-trips, and adversarial review regressions (F1..F8).
// !caps: (!io !fs !exec !try)
pub fn xao_st_test_t9b(laws: Val, tmp_dir: Val, certs: Val) -> Val {
    let tp_a = map_put(HashMap::new(), "a", true);
    let ep_e = map_put(HashMap::new(), "!e", true);
    let empty_sym = string_to_symbol("");
    let r1 = xao_st_t9b_eparam_headers(laws, tmp_dir, certs, empty_sym);
    let r2 = xao_st_t9b_eparam_decls(laws, tmp_dir, certs, tp_a, ep_e);
    let r3 = xao_st_t9b_vec_lengths(laws, tmp_dir, certs, tp_a, ep_e);
    let r4 = xao_st_t9b_ret_split(laws, tmp_dir, certs, ep_e);
    let r5 = xao_st_t9b_e2e(laws, tmp_dir, certs);
    let r6 = xao_st_t9b_adversarial(laws, tmp_dir, certs);
    if al_truthy(&(r1)) {
        if al_truthy(&(r2)) {
            if al_truthy(&(r3)) {
                (if al_truthy(&(r4)) { (if al_truthy(&(r5)) { r6 } else { None }) } else { None })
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

/// t9b part 1: effect parameters !e in struct/defstruct/data/type headers, positives and every forbidden
/// binder class.
// !caps: (!io !fs !exec !try)
pub fn xao_st_t9b_eparam_headers(laws: Val, tmp_dir: Val, certs: Val, empty_sym: Val) -> Val {
    let hdr_ok = if al_truthy(&(xao_type_hdr_valid_p(vec![sym("router"), sym("!e")]))) {
        if (xao_type_hdr_name(vec![sym("router"), sym("!e")]) == sym("router")) {
            if (xao_type_hdr_params(vec![sym("router"), sym("!e")]) == vec![sym("!e")]) {
                if (xao_type_hdr_tparams(vec![sym("router"), sym("!e")])).is_none() {
                    if (xao_type_hdr_eparams(vec![sym("router"), sym("!e")]) == vec![sym("!e")]) {
                        if al_truthy(&(xao_type_hdr_valid_p(vec![sym("pipe"), sym("a"), sym("!e")]))) {
                            if (xao_type_hdr_params(vec![sym("pipe"), sym("a"), sym("!e")]) == vec![sym("a"), sym("!e")]) {
                                if (xao_type_hdr_tparams(vec![sym("pipe"), sym("a"), sym("!e")]) == vec![sym("a")]) {
                                    if (xao_type_hdr_eparams(vec![sym("pipe"), sym("a"), sym("!e")]) == vec![sym("!e")]) {
                                        if al_truthy(&(xao_type_hdr_valid_p(vec![sym("handler"), sym("!e1"), sym("!e2")]))) {
                                            if (xao_type_hdr_eparams(vec![sym("handler"), sym("!e1"), sym("!e2")]) == vec![sym("!e1"), sym("!e2")]) {
                                                if al_truthy(&(xao_proper_list_all_p(
                                                        vec![
                                                            sym("!io"),
                                                            sym("!dyn"),
                                                            sym("!fs"),
                                                            sym("!fs-ro"),
                                                            sym("!fs-rw"),
                                                            sym("!net"),
                                                            sym("!exec"),
                                                            sym("!actors"),
                                                            sym("!jit"),
                                                            sym("!try"),
                                                            sym("!pure"),
                                                            sym("!vec"),
                                                            sym("!map"),
                                                            sym("!i64-vec"),
                                                            sym("!f64-vec"),
                                                            sym("!f32-vec"),
                                                            sym("!i32-vec"),
                                                            sym("!u8-vec"),
                                                            sym("!")
                                                        ],
                                                        (|binder| {
                                                            (xao_type_hdr_valid_p(vec![sym("router"), binder])).is_none()
                                                        })
                                                    ))) {
                                                    (
                                                        (xao_type_hdr_valid_p(vec![sym("pipe"), true, sym("!e")])).is_none() &&
                                                        (
                                                            (xao_type_hdr_valid_p(vec![sym("pipe"), sym("i64"), sym("!e")])).is_none() &&
                                                            (
                                                                (xao_fn_hdr_valid_p(vec![sym("f"), true])).is_none() &&
                                                                (
                                                                    (xao_fn_hdr_valid_p(vec![sym("f"), sym("i64")])).is_none() &&
                                                                    (
                                                                        (xao_type_hdr_valid_p(vec![sym("router"), sym("!e"), sym("!e")])).is_none() &&
                                                                        (
                                                                            (xao_type_hdr_valid_p(vec![sym("router"), sym("!e"), sym("!e")])).is_none() &&
                                                                            (
                                                                                (xao_type_hdr_valid_p(vec![sym("pipe"), sym("a"), sym("a")])).is_none() &&
                                                                                (
                                                                                    (xao_type_hdr_valid_p(vec![sym("pipe"), sym("a"), sym("a")])).is_none() &&
                                                                                    (
                                                                                        (xao_type_hdr_valid_p(vec![sym("router"), string_to_symbol("!e/x")])).is_none() &&
                                                                                        (
                                                                                            (xao_type_hdr_valid_p(vec![sym("router"), string_to_symbol("!mod/e")])).is_none() &&
                                                                                            (
                                                                                                (xao_type_hdr_valid_p(vec![sym("router"), string_to_symbol("!/")])).is_none() &&
                                                                                                (
                                                                                                    (xao_type_hdr_valid_p(vec![sym("pipe"), string_to_symbol("a/b"), sym("!e")])).is_none() &&
                                                                                                    (
                                                                                                        xao_eparam_sym_p(string_to_symbol("!e/x")).is_none() &&
                                                                                                        (
                                                                                                            (xao_fn_hdr_valid_p(vec![sym("f"), string_to_symbol("!e/x")])).is_none() &&
                                                                                                            (
                                                                                                                xao_type_hdr_valid_p(vec![sym("router")]).is_none() &&
                                                                                                                (xao_type_hdr_valid_p(vec![sym("router"), empty_sym])).is_none()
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
                                                                    )
                                                                )
                                                            )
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
    let r1 = xao_st_report(
        "t9b-eparam-type-headers",
        hdr_ok,
        "struct/data/type !e header binders accepted; caps, unique sigils, reserved binders, duplicates, and '/' rejected"
    );
    r1
}

/// t9b part 2: declaration body validation, undeclared !e rejection and arity/use-site validation.
// !caps: (!io !fs !exec !try)
pub fn xao_st_t9b_eparam_decls(laws: Val, tmp_dir: Val, certs: Val, tp_a: Val, ep_e: Val) -> Val {
    let decl_p = xao_parse_program(concat("(struct (Router !e) (handler (fn (i64) i64 !e)))\n", "(defstruct (Router2 !e) (handler (fn (i64) i64 !e)))\n", "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n", "(type (Handler !e) (fn (i64) i64 !e))\n", "(type (PipeAlias a !e) (Pipe a !e))\n"));
    let decl_ar = if al_truthy(&(head(decl_p))) {
        xao_collect_and_validate_aliases(tail(decl_p), HashMap::new())
    } else {
        cons(None, None)
    };
    let decl_al = tail(decl_ar);
    let tctx_e = xao_make_tctx(ep_e, decl_al);
    let tctx_0 = xao_make_tctx(None, decl_al);
    let decls_ok = if al_truthy(&(head(decl_p))) {
        if al_truthy(&(head(decl_ar))) {
            if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("router"), sym("!e")], None, tctx_e, true))) {
                if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("router"), sym("!io")], None, tctx_0, true))) {
                    if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("router"), sym("!pure")], None, tctx_0, true))) {
                        if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("router"), None], None, tctx_0, true))) {
                            if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("router"), vec![sym("!io"), sym("!fs-ro")]], None, tctx_0, true))) {
                                if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("router"), vec![sym("!io"), sym("!e")]], None, tctx_e, true))) {
                                    if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("router2"), sym("!io")], None, tctx_0, true))) {
                                        if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("pipe"), sym("i64"), sym("!e")], None, tctx_e, true))) {
                                            if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("pipe"), sym("a"), sym("!e")], tp_a, tctx_e, true))) {
                                                if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("pipe"), vec![sym("i64-vec"), 4], sym("!io")], None, tctx_0, true))) {
                                                    if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("handler"), sym("!e")], None, tctx_e, true))) {
                                                        if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("handler"), sym("!io")], None, tctx_0, true))) {
                                                            if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("handler"), vec![sym("!io"), sym("!e")]], None, tctx_e, true))) {
                                                                if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("pipealias"), sym("i64"), sym("!e")], None, tctx_e, true))) {
                                                                    if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("extrouter"), sym("!e")], None, ep_e, true))) {
                                                                        if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("extrouter"), sym("!io")], None, None, true))) {
                                                                            if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("extpipe"), sym("i64"), sym("!e")], None, ep_e, true))) {
                                                                                if al_truthy(&(xao_type_expr_p_with_eff(vec![sym("extrouter"), vec![sym("!io"), sym("!e")]], None, ep_e, true))) {
                                                                                    if (xao_type_expr_p_with_eff(vec![sym("extrouter"), sym("!e")], None, None, true)).is_none() {
                                                                                        if (xao_type_expr_p_with_eff(vec![sym("extrouter"), sym("!vec")], None, ep_e, true)).is_none() {
                                                                                            if (xao_type_expr_p_with_eff(vec![sym("extrouter"), vec![sym("!vec"), sym("i64")]], None, ep_e, true)).is_none() {
                                                                                                if (xao_type_expr_p_with_eff(sym("router"), None, tctx_e, true)).is_none() {
                                                                                                    if (xao_type_expr_p_with_eff(vec![sym("router")], None, tctx_e, true)).is_none() {
                                                                                                        if (xao_type_expr_p_with_eff(vec![sym("router"), sym("!io"), sym("!fs")], None, tctx_e, true)).is_none() {
                                                                                                            if (xao_type_expr_p_with_eff(vec![sym("router"), sym("i64")], None, tctx_e, true)).is_none() {
                                                                                                                if (xao_type_expr_p_with_eff(vec![sym("router"), sym("!vec")], None, tctx_e, true)).is_none() {
                                                                                                                    if (xao_type_expr_p_with_eff(vec![sym("router"), sym("!e")], None, tctx_0, true)).is_none() {
                                                                                                                        if (xao_type_expr_p_with_eff(vec![sym("pipe"), sym("i64")], None, tctx_e, true)).is_none() {
                                                                                                                            if (xao_type_expr_p_with_eff(vec![sym("pipe"), sym("!io"), sym("i64")], None, tctx_e, true)).is_none() {
                                                                                                                                if (xao_type_expr_p_with_eff(
                                                                                                                                        vec![sym("pipe"), vec![sym("!vec"), sym("i64")], sym("!io")],
                                                                                                                                        None,
                                                                                                                                        tctx_0,
                                                                                                                                        true
                                                                                                                                    )).is_none() {
                                                                                                                                    if (xao_type_expr_p_with_eff(sym("handler"), None, tctx_e, true)).is_none() {
                                                                                                                                        if (xao_type_expr_p_with_eff(vec![sym("handler")], None, tctx_e, true)).is_none() {
                                                                                                                                            if (xao_type_expr_p_with_eff(vec![sym("handler"), sym("i64")], None, tctx_e, true)).is_none() {
                                                                                                                                                if (xao_type_expr_p_with_eff(vec![sym("handler"), sym("!e")], None, tctx_0, true)).is_none() {
                                                                                                                                                    xao_proper_list_all_p(
                                                                                                                                                        vec![
                                                                                                                                                            "(struct (Router !e) (handler (fn (i64) i64 !other)))",
                                                                                                                                                            "(struct Router (handler (fn (i64) i64 !e)))",
                                                                                                                                                            "(defstruct (Router !e) (handler (fn (i64) i64 !bad)))",
                                                                                                                                                            "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !other))))",
                                                                                                                                                            "(data (Pipe a) (PNone) (PStep (f (fn (a) a !e))))",
                                                                                                                                                            "(type (Handler !e) (fn (i64) i64 !other))",
                                                                                                                                                            "(type Handler (fn (i64) i64 !e))",
                                                                                                                                                            "(struct (Bad !e) (x !e))",
                                                                                                                                                            "(type (Bad !e) !e)"
                                                                                                                                                        ],
                                                                                                                                                        (|src| {
                                                                                                                                                            xao_st_invalid_decl_p(src)
                                                                                                                                                        })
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
    let r2 = xao_st_report(
        "t9b-eparam-decls-and-uses",
        decls_ok,
        "struct/defstruct/data/type !e bodies, arity, and use-site validation verified"
    );
    r2
}

/// t9b part 3: length-indexed vectors, bounds 0..1048576 and negatives.
// !caps: (!io !fs !exec !try)
pub fn xao_st_t9b_vec_lengths(laws: Val, tmp_dir: Val, certs: Val, tp_a: Val, ep_e: Val) -> Val {
    let vlen_ok = if al_truthy(&(xao_proper_list_all_p(
            vec![
                "i64-vec",
                "!i64-vec",
                "f64-vec",
                "!f64-vec",
                "f32-vec",
                "!f32-vec",
                "i32-vec",
                "!i32-vec",
                "u8-vec",
                "!u8-vec"
            ],
            (|name| {
                xao_builtin_type_ctor_p(name)
            })
        ))) {
        if al_truthy(&(xao_type_expr_p_with(vec![sym("vec"), sym("i64"), 0], None, None))) {
            if al_truthy(&(xao_type_expr_p_with(vec![sym("vec"), sym("i64"), 4], None, None))) {
                if al_truthy(&(xao_type_expr_p_with(vec![sym("vec"), sym("i64"), 1048576], None, None))) {
                    if al_truthy(&(xao_type_expr_p_with(vec![sym("vec"), sym("a"), 4], tp_a, None))) {
                        if al_truthy(&(xao_proper_list_all_p(
                                vec![
                                    vec![sym("vec"), vec![sym("i64-vec"), 4], 8],
                                    vec![sym("!vec"), sym("i64"), 0],
                                    vec![sym("!vec"), sym("i64"), 4],
                                    vec![sym("!vec"), sym("i64"), 1048576],
                                    vec![sym("i64-vec"), 0],
                                    vec![sym("i64-vec"), 4],
                                    vec![sym("i64-vec"), 1048576],
                                    vec![sym("!i64-vec"), 4],
                                    vec![sym("f64-vec"), 8],
                                    vec![sym("!f64-vec"), 8],
                                    vec![sym("f32-vec"), 3],
                                    vec![sym("!f32-vec"), 3],
                                    vec![sym("i32-vec"), 2],
                                    vec![sym("!i32-vec"), 2],
                                    vec![sym("u8-vec"), 16],
                                    vec![sym("!u8-vec"), 16],
                                    vec![sym("list"), vec![sym("i64-vec"), 4]],
                                    vec![sym("or"), vec![sym("i64-vec"), 4], sym("str")],
                                    vec![sym("pid"), vec![sym("u8-vec"), 16]]
                                ],
                                (|ty| {
                                    xao_type_expr_p_with(ty, None, None)
                                })
                            ))) {
                            if al_truthy(&(xao_type_expr_p_with_eff(
                                    vec![sym("fn"), vec![vec![sym("f32-vec"), 4]], vec![sym("f64-vec"), 4], sym("!e")],
                                    None,
                                    ep_e,
                                    None
                                ))) {
                                if al_truthy(&(xao_proper_list_all_p(
                                        vec![
                                            vec![sym("i64-vec"), -1],
                                            vec![sym("!i64-vec"), -1],
                                            vec![sym("vec"), sym("i64"), -1],
                                            vec![sym("!vec"), sym("i64"), -1],
                                            vec![sym("f64-vec"), -5],
                                            vec![sym("i64-vec"), 1048577],
                                            vec![sym("!vec"), sym("i64"), 1048577],
                                            vec![sym("u8-vec"), 1048577],
                                            vec![sym("i64-vec"), 999999999999999999999999999i128]
                                        ],
                                        (|ty| {
                                            (xao_type_expr_p_with(ty, None, true)).is_none()
                                        })
                                    ))) {
                                    if (xao_type_expr_p_with(vec![sym("i64-vec"), f64("4.0")], None, true)).is_none() {
                                        if al_truthy(&(xao_proper_list_all_p(
                                                vec![
                                                    vec![sym("i64-vec"), vec![sym("%f64"), "4.0"]],
                                                    vec![sym("i64-vec"), "4"],
                                                    vec![sym("i64-vec"), sym("n")],
                                                    vec![sym("vec"), sym("i64"), sym("str")],
                                                    vec![sym("i64-vec")],
                                                    vec![sym("!i64-vec")],
                                                    vec![sym("i64-vec"), 4, 5],
                                                    vec![sym("vec"), sym("i64"), 4, 5],
                                                    vec![sym("!vec"), sym("i64"), 4, 5],
                                                    vec![sym("list"), vec![sym("!i64-vec"), 4]],
                                                    vec![sym("vec"), vec![sym("!i64-vec"), 4], 2],
                                                    vec![sym("vec"), vec![sym("!vec"), sym("i64"), 4], 2],
                                                    vec![sym("or"), vec![sym("!i64-vec"), 4], sym("str")],
                                                    vec![sym("pid"), vec![sym("!u8-vec"), 16]]
                                                ],
                                                (|ty| {
                                                    (xao_type_expr_p_with(ty, None, true)).is_none()
                                                })
                                            ))) {
                                            if (xao_valid_lambda_form_p(vec![sym("lambda"), vec![vec![sym("v"), vec![sym("!i64-vec"), 4]]], sym("v")])).is_none() {
                                                if (xao_valid_lambda_form_p(vec![sym("lambda"), vec![sym("v")], sym("->"), vec![sym("!i64-vec"), 4], sym("v")])).is_none() {
                                                    if al_truthy(&(xao_valid_lambda_form_p(
                                                            vec![
                                                                sym("lambda"),
                                                                vec![vec![sym("v"), vec![sym("i64-vec"), 4]]],
                                                                sym("->"),
                                                                vec![sym("i64-vec"), 4],
                                                                sym("v")
                                                            ]
                                                        ))) {
                                                        if (xao_pure_expr_p(vec![sym("bind"), vec![vec![sym("v"), vec![sym("!vec"), sym("i64"), 4]]], sym("q"), sym("v")])).is_none() {
                                                            xao_pure_expr_p(vec![sym("bind"), vec![vec![sym("v"), vec![sym("i64-vec"), 4]]], sym("q"), sym("v")])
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
    let r3 = xao_st_report(
        "t9b-length-indexed-vecs",
        vlen_ok,
        "length-indexed vec/!vec/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec validation and bounds enforced"
    );
    r3
}

/// t9b part 4: return-refinement splitting and xao-user-struct-ret-p never strip a length or !e.
// !caps: (!io !fs !exec !try)
pub fn xao_st_t9b_ret_split(laws: Val, tmp_dir: Val, certs: Val, ep_e: Val) -> Val {
    let split_ok = if al_truthy(&(xao_proper_list_all_p(
            vec![
                vec![sym("i64-vec"), 4],
                vec![sym("i64-vec"), vec![sym("%f64"), "4.0"]],
                vec![sym("!i64-vec"), 4],
                vec![sym("f64-vec"), 8],
                vec![sym("!f64-vec"), 8],
                vec![sym("f32-vec"), 3],
                vec![sym("i32-vec"), 2],
                vec![sym("u8-vec"), 16],
                vec![sym("!u8-vec"), 16],
                vec![sym("vec"), sym("i64"), 4],
                vec![sym("!vec"), sym("i64"), 4]
            ],
            (|ty| {
                xao_st_unsplit_type_p(ty)
            })
        ))) {
        if (xao_split_ret_refinement_with(
                vec![vec![sym("i64-vec"), 4], vec![sym(">"), vec![sym("i64-vec-len"), sym("result")], 0]],
                None
            ) == cons(vec![sym("i64-vec"), 4], vec![sym(">"), vec![sym("i64-vec-len"), sym("result")], 0])) {
            if (xao_split_ret_refinement_with(
                    vec![vec![sym("!i64-vec"), 4], vec![sym(">"), vec![sym("i64-vec-len"), sym("result")], 0]],
                    None
                ) == cons(vec![sym("!i64-vec"), 4], vec![sym(">"), vec![sym("i64-vec-len"), sym("result")], 0])) {
                if (xao_split_ret_refinement_with(
                        vec![vec![sym("vec"), sym("i64"), 4], vec![sym(">"), vec![sym("vec-len"), sym("result")], 0]],
                        None
                    ) == cons(vec![sym("vec"), sym("i64"), 4], vec![sym(">"), vec![sym("vec-len"), sym("result")], 0])) {
                    if (xao_split_ret_refinement_with(
                            vec![sym("i64-vec"), vec![sym(">"), vec![sym("i64-vec-len"), sym("result")], 0]],
                            None
                        ) == cons(sym("i64-vec"), vec![sym(">"), vec![sym("i64-vec-len"), sym("result")], 0])) {
                        if (xao_split_ret_refinement_with_eff(vec![sym("router"), sym("!e")], None, ep_e) == cons(vec![sym("router"), sym("!e")], None)) {
                            if (xao_split_ret_refinement_with_eff(vec![sym("router"), sym("!io")], None, None) == cons(vec![sym("router"), sym("!io")], None)) {
                                if (xao_split_ret_refinement_with_eff(vec![sym("router"), vec![sym("!io"), sym("!e")]], None, ep_e) == cons(vec![sym("router"), vec![sym("!io"), sym("!e")]], None)) {
                                    if (xao_split_ret_refinement_with_eff(
                                            vec![vec![sym("router"), sym("!e")], vec![sym("not"), vec![sym("null"), sym("result")]]],
                                            None,
                                            ep_e
                                        ) == cons(vec![sym("router"), sym("!e")], vec![sym("not"), vec![sym("null"), sym("result")]])) {
                                        if (xao_split_ret_refinement_with_eff(vec![sym("pipe"), sym("i64"), sym("!e")], None, ep_e) == cons(vec![sym("pipe"), sym("i64"), sym("!e")], None)) {
                                            if (xao_split_ret_refinement_with(vec![sym("option"), vec![sym("i64-vec"), 4]], None) == cons(vec![sym("option"), vec![sym("i64-vec"), 4]], None)) {
                                                if (xao_split_ret_refinement_with_eff(vec![sym("option"), vec![sym("router"), sym("!e")]], None, ep_e) == cons(vec![sym("option"), vec![sym("router"), sym("!e")]], None)) {
                                                    if (xao_split_ret_refinement_with(
                                                            vec![sym("pid"), vec![sym("or"), vec![sym("i64-vec"), 4], sym("str")]],
                                                            None
                                                        ) == cons(vec![sym("pid"), vec![sym("or"), vec![sym("i64-vec"), 4], sym("str")]], None)) {
                                                        if (xao_split_ret_refinement_with(
                                                                vec![sym("list"), vec![sym("or"), vec![sym("vec"), sym("i64"), 4], sym("str")]],
                                                                None
                                                            ) == cons(vec![sym("list"), vec![sym("or"), vec![sym("vec"), sym("i64"), 4], sym("str")]], None)) {
                                                            if (xao_user_struct_ret_p(vec![sym("i64-vec"), 4])).is_none() {
                                                                if (xao_user_struct_ret_p(vec![sym("!i64-vec"), 4])).is_none() {
                                                                    if (xao_user_struct_ret_p(vec![sym("f64-vec"), 8])).is_none() {
                                                                        if (xao_user_struct_ret_p(vec![sym("!u8-vec"), 16])).is_none() {
                                                                            if (xao_user_struct_ret_p(vec![sym("vec"), sym("i64"), 4])).is_none() {
                                                                                if (xao_user_struct_ret_p(vec![sym("!vec"), sym("i64"), 4])).is_none() {
                                                                                    if (xao_user_struct_ret_p(vec![vec![sym("i64-vec"), 4], vec![sym(">"), vec![sym("i64-vec-len"), sym("result")], 0]])).is_none() {
                                                                                        if al_truthy(&(xao_user_struct_ret_p_with_eff(vec![sym("router"), sym("!e")], None, ep_e))) {
                                                                                            if al_truthy(&(xao_user_struct_ret_p_with_eff(vec![sym("pipe"), sym("i64"), sym("!e")], None, ep_e))) {
                                                                                                if al_truthy(&(xao_user_struct_ret_p_with_eff(
                                                                                                        vec![vec![sym("router"), sym("!e")], vec![sym("not"), vec![sym("null"), sym("result")]]],
                                                                                                        None,
                                                                                                        ep_e
                                                                                                    ))) {
                                                                                                    (
                                                                                                        (!((head(xao_parse_program("(def f ((v (i64-vec 4))) -> (i64-vec 4) (->> v))"))).is_none())) &&
                                                                                                        (
                                                                                                            (!((head(xao_parse_program("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (->> v))"))).is_none())) &&
                                                                                                            (
                                                                                                                (head(xao_parse_program("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (->>)) v)"))).is_none() &&
                                                                                                                (head(xao_parse_program("(def (f !e) ((r (Router !e))) -> ((Router !e) (->>)) !e r)"))).is_none()
                                                                                                            )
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
    let r4 = xao_st_report(
        "t9b-ret-split-no-strip",
        split_ok,
        "-> (i64-vec 4) and -> (Router !e) preserved unsplit; true refinements and xao-user-struct-ret-p exact"
    );
    r4
}

/// t9b part 5: parse, optimize, format and reparse round-trip plus fail-closed negatives.
// !caps: (!io !fs !exec !try)
pub fn xao_st_t9b_e2e(laws: Val, tmp_dir: Val, certs: Val) -> Val {
    let rt_src = concat("(struct (Router !e) (handler (fn (i64) i64 !e)))\n", "(defstruct (FixedBuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n", "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n", "(type (Handler !e) (fn (i64) i64 !e))\n", "(type Vec4 (i64-vec 4))\n", "(def (use-router !e) ((r (Router !e)) (h (Handler !e)) (n i64)) -> (Router !e) !e (progn (funcall h (fx+ 1 2)) r))\n", "(def use-router-io ((r (Router !io)) (p (Pipe i64 !io)) (n i64)) -> i64 !io (fx+ n 0))\n", "(def (use-pipe a !e) ((p (Pipe a !e)) (n i64)) -> (Pipe a !e) !e (let (((q (Pipe a !e)) p)) (progn (fx+ 2 3) q)))\n", "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn (fx+ n 0) v))\n", "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 (fx+ n 0)))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n");
    let rt_exp = concat("(struct (router !e) (handler (fn (i64) i64 !e)))\n\n", "(defstruct (fixedbuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n\n", "(data (pipe a !e) (pnone) (pstep (f (fn (a) a !e))))\n\n", "(type (handler !e) (fn (i64) i64 !e))\n\n", "(type vec4 (i64-vec 4))\n\n", "(def (use-router !e) ((r (router !e)) (h (handler !e)) (n i64)) -> (router !e) !e (progn (funcall h 3) r))\n\n", "(def use-router-io ((r (router !io)) (p (pipe i64 !io)) (n i64)) -> i64 !io n)\n\n", "(def (use-pipe a !e) ((p (pipe a !e)) (n i64)) -> (pipe a !e) !e (let (((q (pipe a !e)) p)) (progn 5 q)))\n\n", "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn n v))\n\n", "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 n))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n");
    let rt_p1 = xao_parse_program(rt_src);
    let rt_e2e_ok = if al_truthy(&(head(rt_p1))) {
        {
            let (of, _dc, rcnt, vcnt, _on, _nn) = xao_optimize_program(tail(rt_p1), laws, 4, 250);
            let txt = xao_format_out(of);
            let rt_p2 = xao_parse_program(txt);
            if (rcnt == vcnt) {
                if (rcnt == 5) {
                    if (txt == rt_exp) {
                        (if al_truthy(&(head(rt_p2))) { (tail(rt_p2) == of) } else { None })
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
    } else {
        None
    };
    let neg_ok = if al_truthy(&(xao_st_check_prog(
            "t9b-neg-bad-struct-hdr-cap",
            "(struct (Router !io) (h (fn (i64) i64 !io)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
            vec![
                vec![
                    sym("struct"),
                    vec![sym("router"), sym("!io")],
                    vec![sym("h"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!io")]]
                ],
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("n"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("n"), 0]
                ]
            ],
            laws
        ))) {
        if al_truthy(&(xao_st_check_prog(
                "t9b-neg-bad-struct-undeclared-eff",
                "(struct (Router !e) (h (fn (i64) i64 !other)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                vec![
                    vec![
                        sym("struct"),
                        vec![sym("router"), sym("!e")],
                        vec![sym("h"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!other")]]
                    ],
                    vec![
                        sym("def"),
                        sym("f"),
                        vec![vec![sym("n"), sym("i64")]],
                        sym("->"),
                        sym("i64"),
                        vec![sym("fx+"), sym("n"), 0]
                    ]
                ],
                laws
            ))) {
            if al_truthy(&(xao_st_check_prog(
                    "t9b-neg-bad-data-undeclared-eff",
                    "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !bad))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                    vec![
                        vec![
                            sym("data"),
                            vec![sym("pipe"), sym("a"), sym("!e")],
                            vec![sym("pnone")],
                            vec![sym("pstep"), vec![sym("f"), vec![sym("fn"), vec![sym("a")], sym("a"), sym("!bad")]]]
                        ],
                        vec![
                            sym("def"),
                            sym("f"),
                            vec![vec![sym("n"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("fx+"), sym("n"), 0]
                        ]
                    ],
                    laws
                ))) {
                if al_truthy(&(xao_st_check_prog(
                        "t9b-neg-bad-type-undeclared-eff",
                        "(type (Handler !e) (fn (i64) i64 !bad))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                        vec![
                            vec![
                                sym("type"),
                                vec![sym("handler"), sym("!e")],
                                vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!bad")]
                            ],
                            vec![
                                sym("def"),
                                sym("f"),
                                vec![vec![sym("n"), sym("i64")]],
                                sym("->"),
                                sym("i64"),
                                vec![sym("fx+"), sym("n"), 0]
                            ]
                        ],
                        laws
                    ))) {
                    if al_truthy(&(xao_st_check_prog(
                            "t9b-neg-use-arity-mismatch",
                            "(struct (Router !e) (h (fn (i64) i64 !e)))\n(def f ((r (Router !io !fs)) (n i64)) -> i64 (fx+ n 0))\n",
                            vec![
                                vec![
                                    sym("struct"),
                                    vec![sym("router"), sym("!e")],
                                    vec![sym("h"), vec![sym("fn"), vec![sym("i64")], sym("i64"), sym("!e")]]
                                ],
                                vec![
                                    sym("def"),
                                    sym("f"),
                                    vec![vec![sym("r"), vec![sym("router"), sym("!io"), sym("!fs")]], vec![sym("n"), sym("i64")]],
                                    sym("->"),
                                    sym("i64"),
                                    vec![sym("fx+"), sym("n"), 0]
                                ]
                            ],
                            laws
                        ))) {
                        if al_truthy(&(xao_st_check_prog(
                                "t9b-neg-bad-vec-len-neg",
                                "(def f ((v (i64-vec -1)) (n i64)) -> i64 (fx+ n 0))\n",
                                vec![
                                    vec![
                                        sym("def"),
                                        sym("f"),
                                        vec![vec![sym("v"), vec![sym("i64-vec"), -1]], vec![sym("n"), sym("i64")]],
                                        sym("->"),
                                        sym("i64"),
                                        vec![sym("fx+"), sym("n"), 0]
                                    ]
                                ],
                                laws
                            ))) {
                            if al_truthy(&(xao_st_check_prog(
                                    "t9b-neg-bad-vec-len-over",
                                    "(def f ((n i64)) -> (u8-vec 1048577) (fx+ n 0))\n",
                                    vec![
                                        vec![
                                            sym("def"),
                                            sym("f"),
                                            vec![vec![sym("n"), sym("i64")]],
                                            sym("->"),
                                            vec![sym("u8-vec"), 1048577],
                                            vec![sym("fx+"), sym("n"), 0]
                                        ]
                                    ],
                                    laws
                                ))) {
                                if al_truthy(&(xao_st_check_prog(
                                        "t9b-neg-nested-uniq-vec-len",
                                        "(def f ((xs (list (!i64-vec 4))) (n i64)) -> i64 (fx+ n 0))\n",
                                        vec![
                                            vec![
                                                sym("def"),
                                                sym("f"),
                                                vec![vec![sym("xs"), vec![sym("list"), vec![sym("!i64-vec"), 4]]], vec![sym("n"), sym("i64")]],
                                                sym("->"),
                                                sym("i64"),
                                                vec![sym("fx+"), sym("n"), 0]
                                            ]
                                        ],
                                        laws
                                    ))) {
                                    if al_truthy(&(xao_st_check_prog(
                                            "t9b-neg-ret-union-bad-vec-len",
                                            "(def f ((n i64)) -> (pid (or (i64-vec -1) str)) (fx+ n 0))\n",
                                            vec![
                                                vec![
                                                    sym("def"),
                                                    sym("f"),
                                                    vec![vec![sym("n"), sym("i64")]],
                                                    sym("->"),
                                                    vec![sym("pid"), vec![sym("or"), vec![sym("i64-vec"), -1], sym("str")]],
                                                    vec![sym("fx+"), sym("n"), 0]
                                                ]
                                            ],
                                            laws
                                        ))) {
                                        xao_st_check_prog(
                                            "t9b-neg-ret-refined-bad-vec-len",
                                            "(def f ((n i64)) -> ((i64-vec -1) (> (i64-vec-len result) 0)) (fx+ n 0))\n",
                                            vec![
                                                vec![
                                                    sym("def"),
                                                    sym("f"),
                                                    vec![vec![sym("n"), sym("i64")]],
                                                    sym("->"),
                                                    vec![vec![sym("i64-vec"), -1], vec![sym(">"), vec![sym("i64-vec-len"), sym("result")], 0]],
                                                    vec![sym("fx+"), sym("n"), 0]
                                                ]
                                            ],
                                            laws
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
    };
    let r5 = xao_st_report(
        "t9b-e2e-roundtrip-and-negatives",
        (if al_truthy(&(rt_e2e_ok)) { neg_ok } else { None }),
        if (al_truthy(&(rt_e2e_ok)) && al_truthy(&(neg_ok))) {
            "end-to-end xao-parse-program round-trip preserved all T9B types and fail-closed negatives held"
        } else {
            concat("e2e=", rt_e2e_ok.to_string(), " neg=", neg_ok.to_string())
        }
    );
    r5
}

/// t9b part 6: adversarial review regressions F1..F8 (F2 defers its Lean kernel check to certs).
// !caps: (!io !fs !exec !try)
pub fn xao_st_t9b_adversarial(laws: Val, tmp_dir: Val, certs: Val) -> Val {
    let f1_ok = if al_truthy(&(xao_st_check_prog(
            "t9b-f1-reserved-def-t",
            "(def (f T) ((x T) (n i64)) -> i64 (fx+ n 0))\n",
            vec![
                vec![
                    sym("def"),
                    vec![sym("f"), true],
                    vec![vec![sym("x"), true], vec![sym("n"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("n"), 0]
                ]
            ],
            laws
        ))) {
        xao_st_check_prog(
            "t9b-f1-reserved-data-t",
            "(data (Pipe T !e) (PNone) (PStep (f (fn (T) T !e))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
            vec![
                vec![
                    sym("data"),
                    vec![sym("pipe"), true, sym("!e")],
                    vec![sym("pnone")],
                    vec![sym("pstep"), vec![sym("f"), vec![sym("fn"), vec![true], true, sym("!e")]]]
                ],
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("n"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("n"), 0]
                ]
            ],
            laws
        )
    } else {
        None
    };
    let f2_lean = xao_st_t9b_f2_cert(laws);
    let f2_ok = if (f2_lean.len() > 0) {
        if al_truthy(&(xao_str_contains_p(f2_lean, "theorem opt_f_sound"))) {
            if al_truthy(&(xao_str_contains_p(f2_lean, "law_fxmul_8_r_sound"))) {
                if (!(al_truthy(&(xao_str_contains_p(f2_lean, "congrArg"))))) {
                    xao_st_defer_kernel_check("t9b-f2-lean-kernel-router-let", f2_lean, certs)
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
    let f3_ok = if al_truthy(&(xao_st_check_prog(
            "t9b-f3-alias-val-slot-eff-reject",
            "(type (Wrap a) (ExtBox a))\n(def f ((x (Wrap !io)) (n i64)) -> i64 (fx+ n 0))\n",
            vec![
                vec![sym("type"), vec![sym("wrap"), sym("a")], vec![sym("extbox"), sym("a")]],
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), vec![sym("wrap"), sym("!io")]], vec![sym("n"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("n"), 0]
                ]
            ],
            laws
        ))) {
        if al_truthy(&(xao_st_check_prog(
                "t9b-f3-alias-unused-arg-reject",
                "(type (Phantom a) i64)\n(def f ((x (Phantom !io)) (n i64)) -> i64 (fx+ n 0))\n",
                vec![
                    vec![sym("type"), vec![sym("phantom"), sym("a")], sym("i64")],
                    vec![
                        sym("def"),
                        sym("f"),
                        vec![vec![sym("x"), vec![sym("phantom"), sym("!io")]], vec![sym("n"), sym("i64")]],
                        sym("->"),
                        sym("i64"),
                        vec![sym("fx+"), sym("n"), 0]
                    ]
                ],
                laws
            ))) {
            if al_truthy(&(xao_st_check_prog(
                    "t9b-f3-alias-unused-bad-vec-reject",
                    "(type (Phantom a) i64)\n(def f ((x (Phantom (i64-vec -1))) (n i64)) -> i64 (fx+ n 0))\n",
                    vec![
                        vec![sym("type"), vec![sym("phantom"), sym("a")], sym("i64")],
                        vec![
                            sym("def"),
                            sym("f"),
                            vec![vec![sym("x"), vec![sym("phantom"), vec![sym("i64-vec"), -1]]], vec![sym("n"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("fx+"), sym("n"), 0]
                        ]
                    ],
                    laws
                ))) {
                if al_truthy(&(xao_st_check_prog(
                        "t9b-f3-alias-union-subst-reject",
                        "(type (Opt a) (or a nil))\n(def f ((x (Opt nil)) (n i64)) -> i64 (fx+ n 0))\n",
                        vec![
                            vec![sym("type"), vec![sym("opt"), sym("a")], vec![sym("or"), sym("a"), None]],
                            vec![
                                sym("def"),
                                sym("f"),
                                vec![vec![sym("x"), vec![sym("opt"), None]], vec![sym("n"), sym("i64")]],
                                sym("->"),
                                sym("i64"),
                                vec![sym("fx+"), sym("n"), 0]
                            ]
                        ],
                        laws
                    ))) {
                    xao_st_check_prog(
                        "t9b-f3-alias-union-uniq-reject",
                        "(type (U a) (or a str))\n(def f ((x (U (!vec i64))) (n i64)) -> i64 (fx+ n 0))\n",
                        vec![
                            vec![sym("type"), vec![sym("u"), sym("a")], vec![sym("or"), sym("a"), sym("str")]],
                            vec![
                                sym("def"),
                                sym("f"),
                                vec![vec![sym("x"), vec![sym("u"), vec![sym("!vec"), sym("i64")]]], vec![sym("n"), sym("i64")]],
                                sym("->"),
                                sym("i64"),
                                vec![sym("fx+"), sym("n"), 0]
                            ]
                        ],
                        laws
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
    let f4_ok = xao_st_t9b_f4_imported_types(laws, tmp_dir, certs);
    let f5_ok = if al_truthy(&(xao_st_check_prog(
            "t9b-f5-float-len-no-split",
            "(def f ((x i64)) -> (i64-vec 4.0) (fx+ x 0))\n",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    vec![sym("i64-vec"), vec![sym("%f64"), "4.0"]],
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ],
            laws
        ))) {
        xao_st_check_prog(
            "t9b-f5-float-ref-no-split",
            "(def f ((x i64)) -> (i64 4.0) (fx+ x 0))\n",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    vec![sym("i64"), vec![sym("%f64"), "4.0"]],
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ],
            laws
        )
    } else {
        None
    };
    let f6_ok = xao_st_check_prog(
        "t9b-f6-nested-alias-cycle-restore",
        "(type (Box a) (list a))\n(struct Grid (rows (Box (Box i64))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
        vec![
            vec![sym("type"), vec![sym("box"), sym("a")], vec![sym("list"), sym("a")]],
            vec![sym("struct"), sym("grid"), vec![sym("rows"), vec![sym("box"), vec![sym("box"), sym("i64")]]]],
            vec![sym("def"), sym("f"), vec![vec![sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
        ],
        laws
    );
    let f7_ok = if al_truthy(&(xao_st_check_prog(
            "t9b-f7-legacy-nil-field-ok",
            "(data Choice (One (x nil)) (Two))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
            vec![
                vec![sym("data"), sym("choice"), vec![sym("one"), vec![sym("x"), None]], vec![sym("two")]],
                vec![sym("def"), sym("f"), vec![vec![sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
            ],
            laws
        ))) {
        if al_truthy(&(xao_st_check_prog(
                "t9b-f7-unique-struct-field-reject",
                "(struct S (v (!vec i64)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                vec![
                    vec![sym("struct"), sym("s"), vec![sym("v"), vec![sym("!vec"), sym("i64")]]],
                    vec![
                        sym("def"),
                        sym("f"),
                        vec![vec![sym("n"), sym("i64")]],
                        sym("->"),
                        sym("i64"),
                        vec![sym("fx+"), sym("n"), 0]
                    ]
                ],
                laws
            ))) {
            if al_truthy(&(xao_st_check_prog(
                    "t9b-f7-dup-decl-reject",
                    "(struct S (x i64))\n(struct S (y str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                    vec![
                        vec![sym("struct"), sym("s"), vec![sym("x"), sym("i64")]],
                        vec![sym("struct"), sym("s"), vec![sym("y"), sym("str")]],
                        vec![
                            sym("def"),
                            sym("f"),
                            vec![vec![sym("n"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("fx+"), sym("n"), 0]
                        ]
                    ],
                    laws
                ))) {
                if al_truthy(&(xao_st_check_prog(
                        "t9b-f7-dup-field-reject",
                        "(struct S (x i64) (x str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                        vec![
                            vec![sym("struct"), sym("s"), vec![sym("x"), sym("i64")], vec![sym("x"), sym("str")]],
                            vec![
                                sym("def"),
                                sym("f"),
                                vec![vec![sym("n"), sym("i64")]],
                                sym("->"),
                                sym("i64"),
                                vec![sym("fx+"), sym("n"), 0]
                            ]
                        ],
                        laws
                    ))) {
                    xao_st_check_prog(
                        "t9b-f7-dup-variant-reject",
                        "(data D (A) (A))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                        vec![
                            vec![sym("data"), sym("d"), vec![sym("a")], vec![sym("a")]],
                            vec![
                                sym("def"),
                                sym("f"),
                                vec![vec![sym("n"), sym("i64")]],
                                sym("->"),
                                sym("i64"),
                                vec![sym("fx+"), sym("n"), 0]
                            ]
                        ],
                        laws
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
    let f8_ok = xao_st_check_prog(
        "t9b-f8-user-fn-i64-vec-ret-split",
        "(def i64-vec ((k i64)) -> bool nil)\n(def f ((x any) (n i64)) -> (list (or (i64-vec 4) (futurep x))) (list (fx+ n 0)))\n",
        vec![
            vec![sym("def"), sym("i64-vec"), vec![vec![sym("k"), sym("i64")]], sym("->"), sym("bool"), None],
            vec![
                sym("def"),
                sym("f"),
                vec![vec![sym("x"), sym("any")], vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("list"), vec![sym("or"), vec![sym("i64-vec"), 4], vec![sym("futurep"), sym("x")]]],
                vec![sym("list"), sym("n")]
            ]
        ],
        laws
    );
    let r6 = xao_st_report(
        "t9b-adversarial-regressions-f1-f8",
        if al_truthy(&(f1_ok)) {
            if al_truthy(&(f2_ok)) {
                if al_truthy(&(f3_ok)) {
                    if al_truthy(&(f4_ok)) {
                        if al_truthy(&(f5_ok)) {
                            (if al_truthy(&(f6_ok)) { (if al_truthy(&(f7_ok)) { f8_ok } else { None }) } else { None })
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
        },
        if (al_truthy(&(f1_ok)) &&
                al_truthy(&(f2_ok)) &&
                al_truthy(&(f3_ok)) &&
                al_truthy(&(f4_ok)) &&
                al_truthy(&(f5_ok)) &&
                al_truthy(&(f6_ok)) &&
                al_truthy(&(f7_ok)) &&
                al_truthy(&(f8_ok))) {
            "all 8 adversarial review findings (F1..F8) verified including live Lean 4 kernel check"
        } else {
            concat("f1=", f1_ok.to_string(), " f2=", f2_ok.to_string(), " f3=", f3_ok.to_string(), " f4=", f4_ok.to_string(), " f5=", f5_ok.to_string(), " f6=", f6_ok.to_string(), " f7=", f7_ok.to_string(), " f8=", f8_ok.to_string())
        }
    );
    r6
}

/// t9b F4: imported parameterized types enforce arity and effect-slot checks, for an in-file module and
/// for external module files.
// !caps: (!io !fs !exec !try)
pub fn xao_st_t9b_f4_imported_types(laws: Val, tmp_dir: Val, certs: Val) -> Val {
    let f4_mod_path = xao_path_join(tmp_dir, "t9b_extmod.aln");
    let _w_f4 = write_file(
        f4_mod_path,
        concat("(export Box Router)\n", "(struct (Box a) (v a))\n", "(struct (Router !e) (h (fn (i64) i64 !e)))\n", "(struct (Priv a) (p a))\n")
    );
    let f4_ext_bad_p = xao_parse_program(concat("(import t9b_extmod)\n", "(def bad-arity ((x (t9b_extmod/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-eff ((r (t9b_extmod/Router i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-priv ((p (t9b_extmod/Priv i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def good-use ((x (t9b_extmod/Box i64)) (r (Router !io)) (n i64)) -> i64 !io (fx+ n 0))\n"));
    let f4_ext_ok = if al_truthy(&(head(f4_ext_bad_p))) {
        {
            let (of, sv, _cr) = xao_optimize_program_guarded(tail(f4_ext_bad_p), laws, 4, 250, None, tmp_dir);
            (
                (al_at(sv, 1) == 1) &&
                (of == vec![
                    vec![sym("import"), sym("t9b_extmod")],
                    vec![
                        sym("def"),
                        sym("bad-arity"),
                        vec![
                            vec![sym("x"), vec![sym("t9b_extmod/box"), sym("i64"), sym("str")]],
                            vec![sym("n"), sym("i64")]
                        ],
                        sym("->"),
                        sym("i64"),
                        vec![sym("fx+"), sym("n"), 0]
                    ],
                    vec![
                        sym("def"),
                        sym("bad-eff"),
                        vec![vec![sym("r"), vec![sym("t9b_extmod/router"), sym("i64")]], vec![sym("n"), sym("i64")]],
                        sym("->"),
                        sym("i64"),
                        vec![sym("fx+"), sym("n"), 0]
                    ],
                    vec![
                        sym("def"),
                        sym("bad-priv"),
                        vec![vec![sym("p"), vec![sym("t9b_extmod/priv"), sym("i64")]], vec![sym("n"), sym("i64")]],
                        sym("->"),
                        sym("i64"),
                        vec![sym("fx+"), sym("n"), 0]
                    ],
                    vec![
                        sym("def"),
                        sym("good-use"),
                        vec![
                            vec![sym("x"), vec![sym("t9b_extmod/box"), sym("i64")]],
                            vec![sym("r"), vec![sym("router"), sym("!io")]],
                            vec![sym("n"), sym("i64")]
                        ],
                        sym("->"),
                        sym("i64"),
                        sym("!io"),
                        sym("n")
                    ]
                ])
            )
        }
    } else {
        None
    };
    let f4_wrap_path = xao_path_join(tmp_dir, "t9b_wrapmod.aln");
    let _w_f4w = write_file(
        f4_wrap_path,
        concat("(module t9b_wrapmod\n", "  (export SupNotice SupCtl WrapBox)\n", "  (type PrivId sym)\n", "  (type SupNotice (list (or sym PrivId)))\n", "  (type SupCtl (or sym (pid SupNotice)))\n", "  (struct (WrapBox a) (v a)))\n")
    );
    let f4_wrap_p = xao_parse_program(concat("(module client_mod\n", "  (import t9b_wrapmod :as sup)\n", "  (type WsSupCmd sup/SupCtl)\n", "  (type WsSupNotice sup/SupNotice)\n", "  (struct WsServer (sup (pid WsSupCmd)))\n", "  (def- step ((t-idx i64) (w !i64-vec)) -> i64-vec (progn (fx* t-idx 4) w))\n", "  (def bad-arity ((x (sup/WrapBox i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "  (def bad-priv ((x sup/PrivId) (n i64)) -> i64 (fx+ n 0)))\n"));
    let f4_wrap_ok = if al_truthy(&(head(f4_wrap_p))) {
        {
            let (of, sv, _cr) = xao_optimize_program_guarded(tail(f4_wrap_p), laws, 4, 250, None, tmp_dir);
            (
                (al_at(sv, 1) == 1) &&
                (of == vec![
                    vec![
                        sym("module"),
                        sym("client_mod"),
                        vec![sym("import"), sym("t9b_wrapmod"), sym(":as"), sym("sup")],
                        vec![sym("type"), sym("wssupcmd"), sym("sup/supctl")],
                        vec![sym("type"), sym("wssupnotice"), sym("sup/supnotice")],
                        vec![sym("struct"), sym("wsserver"), vec![sym("sup"), vec![sym("pid"), sym("wssupcmd")]]],
                        vec![
                            sym("def-"),
                            sym("step"),
                            vec![vec![sym("t-idx"), sym("i64")], vec![sym("w"), sym("!i64-vec")]],
                            sym("->"),
                            sym("i64-vec"),
                            vec![sym("progn"), vec![sym("fxshl"), sym("t-idx"), 2], sym("w")]
                        ],
                        vec![
                            sym("def"),
                            sym("bad-arity"),
                            vec![vec![sym("x"), vec![sym("sup/wrapbox"), sym("i64"), sym("str")]], vec![sym("n"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("fx+"), sym("n"), 0]
                        ],
                        vec![
                            sym("def"),
                            sym("bad-priv"),
                            vec![vec![sym("x"), sym("sup/privid")], vec![sym("n"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("fx+"), sym("n"), 0]
                        ]
                    ]
                ])
            )
        }
    } else {
        None
    };
    let f4_ok = if al_truthy(&(f4_ext_ok)) {
        if al_truthy(&(f4_wrap_ok)) {
            if al_truthy(&(xao_st_check_prog(
                    "t9b-f4-infile-mod-arity-reject",
                    "(module M (export Box) (struct (Box a) (v a)))\n(import M)\n(def bad ((x (M/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n(def ok ((x (M/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
                    vec![
                        vec![
                            sym("module"),
                            sym("m"),
                            vec![sym("export"), sym("box")],
                            vec![sym("struct"), vec![sym("box"), sym("a")], vec![sym("v"), sym("a")]]
                        ],
                        vec![sym("import"), sym("m")],
                        vec![
                            sym("def"),
                            sym("bad"),
                            vec![vec![sym("x"), vec![sym("m/box"), sym("i64"), sym("str")]], vec![sym("n"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("fx+"), sym("n"), 0]
                        ],
                        vec![
                            sym("def"),
                            sym("ok"),
                            vec![vec![sym("x"), vec![sym("m/box"), sym("i64")]], vec![sym("n"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            sym("n")
                        ]
                    ],
                    laws
                ))) {
                xao_st_check_prog(
                    "t9b-f4-unknown-qual-reject",
                    "(def bad ((x (Unknown/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
                    vec![
                        vec![
                            sym("def"),
                            sym("bad"),
                            vec![vec![sym("x"), vec![sym("unknown/box"), sym("i64")]], vec![sym("n"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("fx+"), sym("n"), 0]
                        ]
                    ],
                    laws
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    f4_ok
}

/// Self-test Wave-T9C trait support: constrained generic `(tyvar TraitName)` headers, verbatim `(trait ...)` and impl
/// wrapper preservation, impl member optimization, fail-closed malformed constraints, and sequential/parallel parity.
// !caps: (!io !fs-ro !try)
pub fn xao_st_test_t9c(laws: Val, tmp_dir: Val) -> Val {
    let empty_sym = string_to_symbol("");
    let r1 = xao_st_t9c_generic_headers(laws, tmp_dir, empty_sym);
    let r2 = xao_st_check_prog(
        "t9c-trait-roundtrip",
        concat("(trait (Ord a) (cmp ((x a) (y a)) -> i64 (ensures (fx>= 1 0))) (eqv ((x a) (y a)) -> bool))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n"),
        vec![
            vec![
                sym("trait"),
                vec![sym("ord"), sym("a")],
                vec![
                    sym("cmp"),
                    vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("ensures"), vec![sym("fx>="), 1, 0]]
                ],
                vec![sym("eqv"), vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]], sym("->"), sym("bool")]
            ],
            vec![sym("def"), sym("plain"), vec![vec![sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
        ],
        laws
    );
    let r3 = xao_st_check_prog(
        "t9c-impl-members-optimized",
        concat("(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (+ x 0))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n"),
        vec![
            vec![
                sym("impl"),
                vec![sym("ord"), sym("i64")],
                vec![
                    sym("def"),
                    sym("cmp"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    sym("x")
                ],
                vec![
                    sym("def"),
                    sym("eqv"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("bool"),
                    vec![sym("fx="), sym("x"), sym("y")]
                ]
            ]
        ],
        laws
    );
    let r4 = xao_st_check_prog(
        "t9c-impl-malformed-passthrough",
        concat("(impl (Ord) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (i64 i64) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (Ord i64 Extra) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (Ord i64) \"doc\" (def c4 ((x i64)) -> i64 (fx+ x 0)))\n"),
        vec![
            vec![
                sym("impl"),
                vec![sym("ord")],
                vec![
                    sym("def"),
                    sym("c1"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ],
            vec![
                sym("impl"),
                vec![sym("i64"), sym("i64")],
                vec![
                    sym("def"),
                    sym("c2"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ],
            vec![
                sym("impl"),
                vec![sym("ord"), sym("i64"), sym("extra")],
                vec![sym("def"), sym("c3"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
            ],
            vec![
                sym("impl"),
                vec![sym("ord"), sym("i64")],
                "doc",
                vec![sym("def"), sym("c4"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
            ]
        ],
        laws
    );
    let r5 = xao_st_check_prog(
        "t9c-constrained-generic-body-optimized",
        "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n",
        vec![
            vec![
                sym("def"),
                vec![sym("max-of"), vec![sym("a"), sym("ord")], vec![sym("b"), sym("show")], sym("!e")],
                vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")], vec![sym("n"), sym("i64")]],
                sym("->"),
                sym("a"),
                vec![sym("progn"), vec![sym("fxshl"), sym("n"), 3], sym("x")]
            ]
        ],
        laws
    );
    let r6 = xao_st_check_prog(
        "t9c-malformed-constraint-kept",
        concat("(def (bad-ty (a i64)) ((n i64)) -> i64 (fx+ n 0))\n", "(def (bad-dup-tr (a Ord Ord)) ((n i64)) -> i64 (fx+ n 0))\n", "(def (bad-dup (a Ord) (a Show)) ((n i64)) -> i64 (fx+ n 0))\n"),
        vec![
            vec![
                sym("def"),
                vec![sym("bad-ty"), vec![sym("a"), sym("i64")]],
                vec![vec![sym("n"), sym("i64")]],
                sym("->"),
                sym("i64"),
                vec![sym("fx+"), sym("n"), 0]
            ],
            vec![
                sym("def"),
                vec![sym("bad-dup-tr"), vec![sym("a"), sym("ord"), sym("ord")]],
                vec![vec![sym("n"), sym("i64")]],
                sym("->"),
                sym("i64"),
                vec![sym("fx+"), sym("n"), 0]
            ],
            vec![
                sym("def"),
                vec![sym("bad-dup"), vec![sym("a"), sym("ord")], vec![sym("a"), sym("show")]],
                vec![vec![sym("n"), sym("i64")]],
                sym("->"),
                sym("i64"),
                vec![sym("fx+"), sym("n"), 0]
            ]
        ],
        laws
    );
    let r6b = xao_st_check_prog(
        "w10-t9c-multi-constraint-shadow-and-opt",
        concat("(trait (Eq a) (same ((x a) (y a)) -> bool))\n", "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Eq i64) (def same ((x i64) (y i64)) -> bool (= x y)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n", "(def (fx+ (a Eq Ord)) ((x a) (y a)) -> i64 (if (same x y) (fx* 50 2) (cmp x y)))\n", "(def caller ((x i64)) -> i64 (fx+ x 0))\n"),
        vec![
            vec![
                sym("trait"),
                vec![sym("eq"), sym("a")],
                vec![sym("same"), vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]], sym("->"), sym("bool")]
            ],
            vec![
                sym("trait"),
                vec![sym("ord"), sym("a")],
                vec![sym("cmp"), vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]], sym("->"), sym("i64")]
            ],
            vec![
                sym("impl"),
                vec![sym("eq"), sym("i64")],
                vec![
                    sym("def"),
                    sym("same"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("bool"),
                    vec![sym("="), sym("x"), sym("y")]
                ]
            ],
            vec![
                sym("impl"),
                vec![sym("ord"), sym("i64")],
                vec![
                    sym("def"),
                    sym("cmp"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("-"), sym("x"), sym("y")]
                ]
            ],
            vec![
                sym("def"),
                vec![sym("fx+"), vec![sym("a"), sym("eq"), sym("ord")]],
                vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]],
                sym("->"),
                sym("i64"),
                vec![sym("if"), vec![sym("same"), sym("x"), sym("y")], 100, vec![sym("cmp"), sym("x"), sym("y")]]
            ],
            vec![
                sym("def"),
                sym("caller"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("i64"),
                vec![sym("fx+"), sym("x"), 0]
            ]
        ],
        laws
    );
    let r7 = xao_st_t9c_macro_guard_impl(laws, tmp_dir);
    let r8 = xao_st_t9c_parallel_parity(laws, tmp_dir);
    if al_truthy(&(r1)) {
        if al_truthy(&(r2)) {
            if al_truthy(&(r3)) {
                if al_truthy(&(r4)) {
                    if al_truthy(&(r5)) {
                        if al_truthy(&(r6)) {
                            (if al_truthy(&(r6b)) { (if al_truthy(&(r7)) { r8 } else { None }) } else { None })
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

/// t9c part 1: constrained generic headers, accepted shapes, binder extraction and every malformed
/// constraint class.
// !caps: (!io !fs-ro !try)
pub fn xao_st_t9c_generic_headers(laws: Val, tmp_dir: Val, empty_sym: Val) -> Val {
    let hdr_ok = if al_truthy(&(xao_fn_hdr_valid_p(vec![sym("max-of"), vec![sym("a"), sym("ord")]]))) {
        if (xao_fn_hdr_name(vec![sym("max-of"), vec![sym("a"), sym("ord")], vec![sym("b"), sym("show")], sym("!e")]) == sym("max-of")) {
            if (xao_fn_hdr_tparams(vec![sym("max-of"), vec![sym("a"), sym("ord")], vec![sym("b"), sym("show")], sym("!e")]) == vec![sym("a"), sym("b")]) {
                if (xao_fn_hdr_eparams(vec![sym("max-of"), vec![sym("a"), sym("ord")], vec![sym("b"), sym("show")], sym("!e")]) == vec![sym("!e")]) {
                    if (xao_tparams_set(
                            xao_fn_hdr_tparams(vec![sym("max-of"), vec![sym("a"), sym("ord")], vec![sym("b"), sym("show")], sym("!e")]),
                            HashMap::new()
                        )).contains_key("a") {
                        if (xao_tparams_set(
                                xao_fn_hdr_tparams(vec![sym("max-of"), vec![sym("a"), sym("ord")], vec![sym("b"), sym("show")], sym("!e")]),
                                HashMap::new()
                            )).contains_key("b") {
                            if al_truthy(&(xao_fn_hdr_valid_p(vec![sym("mix"), sym("a"), vec![sym("b"), sym("ord")], sym("!e")]))) {
                                if (xao_fn_hdr_tparams(vec![sym("mix"), sym("a"), vec![sym("b"), sym("ord")], sym("!e")]) == vec![sym("a"), sym("b")]) {
                                    if (xao_fn_hdr_eparams(vec![sym("mix"), sym("a"), vec![sym("b"), sym("ord")], sym("!e")]) == vec![sym("!e")]) {
                                        if al_truthy(&(xao_fn_hdr_valid_p(vec![sym("rel"), vec![sym("a"), sym("eq"), sym("ord")]]))) {
                                            (
                                                (xao_fn_hdr_name(vec![sym("rel"), vec![sym("a"), sym("eq"), sym("ord")], sym("!e")]) == sym("rel")) &&
                                                (
                                                    (xao_fn_hdr_tparams(vec![sym("rel"), vec![sym("a"), sym("eq"), sym("ord")], sym("!e")]) == vec![sym("a")]) &&
                                                    (
                                                        (xao_fn_hdr_eparams(vec![sym("rel"), vec![sym("a"), sym("eq"), sym("ord")], sym("!e")]) == vec![sym("!e")]) &&
                                                        (
                                                            (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("ord"), sym("ord")]])).is_none() &&
                                                            (
                                                                (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("ord"), sym("i64")]])).is_none() &&
                                                                (
                                                                    (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("ord"), 7]])).is_none() &&
                                                                    (
                                                                        (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("i64")]])).is_none() &&
                                                                        (
                                                                            (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("str")]])).is_none() &&
                                                                            (
                                                                                (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("bool")]])).is_none() &&
                                                                                (
                                                                                    (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("vec")]])).is_none() &&
                                                                                    (
                                                                                        (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("map")]])).is_none() &&
                                                                                        (
                                                                                            (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("fn")]])).is_none() &&
                                                                                            (
                                                                                                (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("type")]])).is_none() &&
                                                                                                (
                                                                                                    (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a")]])).is_none() &&
                                                                                                    (
                                                                                                        (xao_fn_hdr_valid_p(vec![sym("f"), None])).is_none() &&
                                                                                                        (
                                                                                                            (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), "Ord"]])).is_none() &&
                                                                                                            (
                                                                                                                (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), 7]])).is_none() &&
                                                                                                                (
                                                                                                                    (xao_fn_hdr_valid_p(vec![sym("f"), vec![vec![sym("a")], sym("ord")]])).is_none() &&
                                                                                                                    (
                                                                                                                        (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("!e"), sym("ord")]])).is_none() &&
                                                                                                                        (
                                                                                                                            (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("!e")]])).is_none() &&
                                                                                                                            (
                                                                                                                                (xao_fn_hdr_valid_p(vec![sym("f"), vec![true, sym("ord")]])).is_none() &&
                                                                                                                                (
                                                                                                                                    (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("i64"), sym("ord")]])).is_none() &&
                                                                                                                                    (
                                                                                                                                        (xao_fn_hdr_valid_p(vec![sym("f"), vec![string_to_symbol("a/b"), sym("ord")]])).is_none() &&
                                                                                                                                        (
                                                                                                                                            (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), string_to_symbol("m/Ord")]])).is_none() &&
                                                                                                                                            (
                                                                                                                                                (xao_fn_hdr_valid_p(vec![sym("f"), vec![empty_sym, sym("ord")]])).is_none() &&
                                                                                                                                                (
                                                                                                                                                    (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), empty_sym]])).is_none() &&
                                                                                                                                                    (
                                                                                                                                                        (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("ord")], vec![sym("a"), sym("show")]])).is_none() &&
                                                                                                                                                        (xao_fn_hdr_valid_p(vec![sym("f"), vec![sym("a"), sym("ord")], sym("a")])).is_none()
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
                                                                    )
                                                                )
                                                            )
                                                        )
                                                    )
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
    let r1 = xao_st_report(
        "t9c-constrained-generic-headers",
        hdr_ok,
        "(tyvar TraitName) binders accepted and typed as value type params; builtin trait names, wrong arity, non-symbols, ! binders, '/' names and duplicates rejected"
    );
    r1
}

/// t9c part 7: impl members count as defuns and a trait/impl file never falls back to strict macro-guard
/// mode; the member calling a known macro is restored verbatim.
// !caps: (!io !fs-ro !try)
pub fn xao_st_t9c_macro_guard_impl(laws: Val, tmp_dir: Val) -> Val {
    let mg_src = concat("(defmacro twice (e) (list 'fx+ e e))\n", "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n");
    let mg_p = xao_parse_program(mg_src);
    let mg_ok = if al_truthy(&(head(mg_p))) {
        {
            let (mg_of, mg_sv, _mg_cr) = xao_optimize_program_guarded(tail(mg_p), laws, 4, 250, None, tmp_dir);
            (
                (mg_of == vec![
                    vec![
                        sym("defmacro"),
                        sym("twice"),
                        vec![sym("e")],
                        vec![sym("list"), vec![sym("quote"), sym("fx+")], sym("e"), sym("e")]
                    ],
                    vec![
                        sym("trait"),
                        vec![sym("ord"), sym("a")],
                        vec![sym("cmp"), vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]], sym("->"), sym("i64")]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("ord"), sym("i64")],
                        vec![
                            sym("def"),
                            sym("cmp"),
                            vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("twice"), vec![sym("fx+"), sym("x"), 0]]
                        ],
                        vec![
                            sym("def"),
                            sym("eqv"),
                            vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                            sym("->"),
                            sym("bool"),
                            vec![sym("fx="), sym("x"), sym("y")]
                        ]
                    ],
                    vec![sym("def"), sym("plain"), vec![vec![sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
                ]) &&
                ((al_at(mg_sv, 0) == 3) && (al_at(mg_sv, 1) == 2))
            )
        }
    } else {
        None
    };
    let r7 = xao_st_report(
        "t9c-macro-guard-impl-member",
        mg_ok,
        "trait/impl keep the file out of strict mode; the macro-calling impl member is restored verbatim, defuns=3 rewritten=2"
    );
    r7
}

/// t9c part 8: sequential and pmap-vec parallel paths agree exactly on a trait/impl/constrained-generic
/// program.
// !caps: (!io !fs-ro !try)
pub fn xao_st_t9c_parallel_parity(laws: Val, tmp_dir: Val) -> Val {
    let par_src = concat("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (fx+ 1 2)))\n", "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n", "(def q0 ((x i64)) -> i64 (fx+ x 0))\n", "(def q1 ((x i64)) -> i64 (fx* x 8))\n", "(def q2 ((x i64)) -> i64 (fx- x x))\n", "(def q3 ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n", "(def q4 ((x i64)) -> i64 (fx+ (fx* 3 4) (fx- 10 5)))\n", "(def q5 ((x i64)) -> i64 (if t (fx+ x 0) 9))\n");
    let par_p = xao_parse_lisp(par_src);
    let par_ok = if al_truthy(&(head(par_p))) {
        {
            let pf = tail(par_p);
            let imp = xao_find_impure_defuns(pf);
            let sh = xao_collect_top_shadow(pf, HashMap::new());
            let bmap = xao_builtin_law_names_map();
            let (par_of, par_sv, par_cr) = xao_optimize_program_cert(pf, laws, 4, 250);
            let (seq_of, seq_cnt, seq_cr) = xao_opt_program_seq_loop(pf, laws, 4, 250, imp, sh, true, bmap, None, None, None, 0, 0, 0);
            let (nc_of, _nc_d, nc_rc, nc_vc, nc_on, nc_nn) = xao_optimize_program(pf, laws, 4, 250);
            let lean_par = xao_emit_lean_proof_text(par_cr, laws);
            let lean_seq = xao_emit_lean_proof_text(seq_cr, laws);
            if (par_of == seq_of) {
                if (al_at(par_sv, 0) == al_at(seq_cnt, 0)) {
                    if (al_at(par_sv, 1) == al_at(seq_cnt, 1)) {
                        if (al_at(par_sv, 2) == al_at(seq_cnt, 2)) {
                            if (lean_par == lean_seq) {
                                if (al_at(par_sv, 0) == 10) {
                                    if (al_at(par_sv, 1) == 9) {
                                        if (al_at(par_sv, 2) == 9) {
                                            if al_truthy(&(xao_str_contains_p(lean_par, "theorem opt_cmp_sound "))) {
                                                if al_truthy(&(xao_str_contains_p(lean_par, "theorem opt_cmp_sound_1 "))) {
                                                    if al_truthy(&(xao_str_contains_p(lean_par, "theorem opt_eqv_sound "))) {
                                                        (
                                                            (nth(0, par_of) == nth(0, pf)) &&
                                                            (
                                                                (nc_rc == 10) &&
                                                                (
                                                                    (nc_vc == 10) &&
                                                                    (
                                                                        (nc_nn < nc_on) &&
                                                                        (nth(3, nc_of) == vec![
                                                                            sym("def"),
                                                                            vec![sym("max-of"), vec![sym("a"), sym("ord")], vec![sym("b"), sym("show")], sym("!e")],
                                                                            vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")], vec![sym("n"), sym("i64")]],
                                                                            sym("->"),
                                                                            sym("a"),
                                                                            vec![sym("progn"), vec![sym("fxshl"), sym("n"), 3], sym("x")]
                                                                        ])
                                                                    )
                                                                )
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
    } else {
        None
    };
    let r8 = xao_st_report(
        "t9c-trait-impl-parallel-parity",
        par_ok,
        "10 top-forms (trait + 2 impls + constrained generic) pmap-vec AST, count & Lean4 cert exact parity, defuns=10 certified=9 uncertified-rewritten=10"
    );
    r8
}

/// Self-test Wave-T11 semantics: an exact `int` (alias `integer`) and the numeric union `num` (alias `number`) never
/// receive a fixnum-only rewrite, every i64/fixnum rewrite still fires, the i64-only root exception and generic fold
/// fail closed on an `int` return, and Traits v2 supertraits, default methods and parameterized impls survive,
/// shadow their method names, and optimize with sequential == pmap-vec parity.  The five parts run in sequence and
/// every part is evaluated before their results are combined, so each reports whether or not an earlier one failed.
// !caps: (!io !fs-ro !try)
pub fn xao_st_test_t11(laws: Val, tmp_dir: Val) -> Val {
    let p1 = xao_st_test_t11_types(laws);
    let p2 = xao_st_test_t11_laws(laws);
    let p3 = xao_st_test_t11_taint(laws);
    let p4 = xao_st_test_t11_decl_taint(laws);
    let p5 = xao_st_test_t11_traits(laws, tmp_dir);
    if al_truthy(&(p1)) {
        if al_truthy(&(p2)) {
            (if al_truthy(&(p3)) { (if al_truthy(&(p4)) { p5 } else { None }) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Wave-T11 part 1: int/num are primitive type names of their own, only i64/fixnum carries a fix61 fact, and the
/// parameter-kind split, the zero-trust root-step verifier and the Lean certificate binders all agree on that.
// !caps: (!io !fs-ro !try)
pub fn xao_st_test_t11_types(laws: Val) -> Val {
    let lm = xao_build_law_map(laws);
    let iv_fix = map_put(HashMap::new(), sym("x"), sym("fix"));
    let iv_int = map_put(HashMap::new(), sym("x"), sym("exact-int"));
    let iv_num = map_put(HashMap::new(), sym("x"), sym("num"));
    let pred_ok = if al_truthy(&(xao_i64_type_p(sym("i64")))) {
        if al_truthy(&(xao_i64_type_p(sym("fixnum")))) {
            if xao_i64_type_p(sym("int")).is_none() {
                if xao_i64_type_p(sym("integer")).is_none() {
                    if xao_i64_type_p(sym("num")).is_none() {
                        if xao_i64_type_p(sym("number")).is_none() {
                            if al_truthy(&(xao_exact_int_type_p(sym("int")))) {
                                if al_truthy(&(xao_exact_int_type_p(sym("integer")))) {
                                    if al_truthy(&(xao_num_type_p(sym("num")))) {
                                        if al_truthy(&(xao_num_type_p(sym("number")))) {
                                            if al_truthy(&(xao_int_type_p(sym("int")))) {
                                                if al_truthy(&(xao_int_type_p(sym("i64")))) {
                                                    if xao_int_type_p(sym("num")).is_none() {
                                                        if al_truthy(&(xao_known_field_type_p(sym("num")))) {
                                                            if al_truthy(&(xao_known_field_type_p(sym("number")))) {
                                                                if al_truthy(&(xao_known_field_type_p(sym("int")))) {
                                                                    if al_truthy(&(xao_known_field_type_p(sym("integer")))) {
                                                                        (
                                                                            xao_reserved_type_alias_name_p("num").is_none() &&
                                                                            (
                                                                                xao_reserved_type_alias_name_p("number").is_none() &&
                                                                                (
                                                                                    al_eq(xao_declared_type_kind(sym("int")), sym("exact-int")) &&
                                                                                    (
                                                                                        al_eq(xao_declared_type_kind(sym("number")), sym("num")) &&
                                                                                        (
                                                                                            xao_declared_type_kind(sym("i64")).is_none() &&
                                                                                            (
                                                                                                al_eq(xao_def_root_class(None, vec![sym("->"), sym("i64")], vec![sym("x")]), sym("i64")) &&
                                                                                                (
                                                                                                    al_eq(xao_def_root_class(None, vec![sym("->"), sym("fixnum")], vec![sym("x")]), sym("i64")) &&
                                                                                                    (
                                                                                                        (xao_def_root_class(None, vec![sym("->"), sym("int")], vec![sym("x")])).is_none() &&
                                                                                                        (
                                                                                                            (xao_def_root_class(None, vec![sym("->"), sym("integer")], vec![sym("x")])).is_none() &&
                                                                                                            (xao_def_root_class(None, vec![sym("->"), sym("num")], vec![sym("x")])).is_none()
                                                                                                        )
                                                                                                    )
                                                                                                )
                                                                                            )
                                                                                        )
                                                                                    )
                                                                                )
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
    let r1 = xao_st_report(
        "t11-int-num-type-predicates",
        pred_ok,
        "int/integer and num/number are primitive types distinct from i64/fixnum, reserve no user type name, and only an i64/fixnum return keeps the root exception"
    );
    let r1b = xao_st_check_prog(
        "t11-user-num-type-still-optimizes",
        concat("(struct Num (val i64) (end i64))\n", "(type num2 i64)\n", "(def nf ((x i64)) -> i64 (fx* x 8))\n", "(def ng ((x num2)) -> num2 (fx* x 8))\n"),
        vec![
            vec![sym("struct"), sym("num"), vec![sym("val"), sym("i64")], vec![sym("end"), sym("i64")]],
            vec![sym("type"), sym("num2"), sym("i64")],
            vec![
                sym("def"),
                sym("nf"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("i64"),
                vec![sym("fxshl"), sym("x"), 3]
            ],
            vec![
                sym("def"),
                sym("ng"),
                vec![vec![sym("x"), sym("num2")]],
                sym("->"),
                sym("num2"),
                vec![sym("fx*"), sym("x"), 8]
            ]
        ],
        laws
    );
    let kinds_ok = {
        let (_psh, piv) = xao_split_param_info(
        vec![
            vec![sym("x"), sym("i64")],
            vec![sym("n"), sym("int")],
            vec![sym("m"), sym("integer")],
            vec![sym("y"), sym("num")],
            vec![sym("z"), sym("number")]
        ],
        HashMap::new(),
        HashMap::new(),
        None
    );
        if al_eq(al_map_get_or(piv, sym("x"), None), sym("fix")) {
            if al_eq(al_map_get_or(piv, sym("n"), None), sym("exact-int")) {
                if al_eq(al_map_get_or(piv, sym("m"), None), sym("exact-int")) {
                    if al_eq(al_map_get_or(piv, sym("y"), None), sym("num")) {
                        if al_eq(al_map_get_or(piv, sym("z"), None), sym("num")) {
                            if al_truthy(&(xao_var_is_fix_p(sym("x"), piv))) {
                                if (xao_var_is_fix_p(sym("n"), piv)).is_none() {
                                    if (xao_var_is_fix_p(sym("y"), piv)).is_none() {
                                        if al_truthy(&(xao_var_is_int_p(sym("n"), piv))) {
                                            if (xao_var_is_int_p(sym("y"), piv)).is_none() {
                                                if al_truthy(&(xao_var_is_nonfix_typed_p(sym("n"), piv))) {
                                                    if al_truthy(&(xao_var_is_nonfix_typed_p(sym("y"), piv))) {
                                                        if (xao_var_is_nonfix_typed_p(sym("x"), piv)).is_none() {
                                                            if al_truthy(&(xao_total_int_p(sym("n"), HashMap::new(), piv))) {
                                                                if (xao_total_fix_p(sym("n"), HashMap::new(), piv)).is_none() {
                                                                    if (xao_total_int_p(sym("y"), HashMap::new(), piv)).is_none() {
                                                                        if al_truthy(&(xao_expr_has_nonfix_typed_p(vec![sym("fx+"), vec![sym("fx*"), sym("n"), 2], 1], piv))) {
                                                                            if al_truthy(&(xao_expr_has_nonfix_typed_p(vec![sym("list"), vec![sym("vec"), sym("y")]], piv))) {
                                                                                (xao_expr_has_nonfix_typed_p(vec![sym("fx+"), vec![sym("fx*"), sym("x"), 2], 1], piv)).is_none()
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
                }
            } else {
                None
            }
        } else {
            None
        }
    };
    let r2 = xao_st_report(
        "t11-int-num-param-kinds",
        kinds_ok,
        "int/num parameters carry no fix61 fact, int stays a total exact integer, and the nested-operand scan finds both"
    );
    let ver_ok = if al_truthy(&(xao_verify_root_step(
            vec![sym("fx+"), sym("x"), 0],
            sym("x"),
            sym("fxadd-zero-r"),
            sym("fwd"),
            lm,
            None,
            HashMap::new(),
            iv_fix
        ))) {
        if (xao_verify_root_step(
                vec![sym("fx+"), sym("x"), 0],
                sym("x"),
                sym("fxadd-zero-r"),
                sym("fwd"),
                lm,
                None,
                HashMap::new(),
                iv_int
            )).is_none() {
            if (xao_verify_root_step(
                    vec![sym("fx+"), sym("x"), 0],
                    sym("x"),
                    sym("fxadd-zero-r"),
                    sym("fwd"),
                    lm,
                    None,
                    HashMap::new(),
                    iv_num
                )).is_none() {
                if al_truthy(&(xao_verify_root_step(
                        vec![sym("fx*"), sym("x"), 2],
                        vec![sym("fxshl"), sym("x"), 1],
                        sym("fxmul-2-r"),
                        sym("fwd"),
                        lm,
                        None,
                        HashMap::new(),
                        iv_fix
                    ))) {
                    (
                        (xao_verify_root_step(
                            vec![sym("fx*"), sym("x"), 2],
                            vec![sym("fxshl"), sym("x"), 1],
                            sym("fxmul-2-r"),
                            sym("fwd"),
                            lm,
                            None,
                            HashMap::new(),
                            iv_int
                        )).is_none() &&
                        (
                            (xao_verify_root_step(
                                vec![sym("fx*"), sym("x"), 2],
                                vec![sym("fxshl"), sym("x"), 1],
                                sym("fxmul-2-r"),
                                sym("fwd"),
                                lm,
                                None,
                                HashMap::new(),
                                iv_num
                            )).is_none() &&
                            (xao_verify_root_step(
                                vec![sym("fxand"), sym("x"), 0],
                                0,
                                sym("fxand-zero-r"),
                                sym("fwd"),
                                lm,
                                None,
                                HashMap::new(),
                                iv_int
                            )).is_none()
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
    };
    let r3 = xao_st_report(
        "t11-verifier-rejects-fixnum-step-on-int-num",
        ver_ok,
        "the zero-trust step verifier accepts fx laws on a fixnum and rejects the same steps on int and num"
    );
    let cert_ok = {
        let (cok, cbinders, _cvmap, cpmap) = xao_build_param_cert_envs(
        vec![vec![sym("x"), sym("i64")], vec![sym("n"), sym("int")], vec![sym("y"), sym("num")]],
        None,
        HashMap::new(),
        None,
        HashMap::new(),
        HashMap::new()
    );
        if al_truthy(&(cok)) {
            (
                (cbinders == vec!["(p_x : BitVec 61)", "(p_n : Int)", "(p_y : OptVal)"]) &&
                (
                    al_eq(al_map_get_or(cpmap, sym("x"), None), sym("tfix")) &&
                    (
                        al_eq(al_map_get_or(cpmap, sym("n"), None), sym("tint")) &&
                        al_eq(al_map_get_or(cpmap, sym("y"), None), sym("total"))
                    )
                )
            )
        } else {
            None
        }
    };
    let r4 = xao_st_report(
        "t11-lean-cert-int-is-not-bitvec61",
        cert_ok,
        "an int parameter is modelled as a mathematical Int and a num parameter as an opaque total OptVal, never as BitVec 61"
    );
    if al_truthy(&(r1)) {
        if al_truthy(&(r1b)) {
            (if al_truthy(&(r2)) { (if al_truthy(&(r3)) { r4 } else { None }) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Wave-T11 part 2: whole-program behaviour, where every fixnum-only law fails closed on int/integer and on
/// num/number, i64 and fixnum keep every rewrite, exact ring laws still fire, and no binder launders the taint.
// !caps: (!io !fs-ro !try)
pub fn xao_st_test_t11_laws(laws: Val) -> Val {
    let r5 = xao_st_check_prog(
        "t11-int-fixnum-laws-fail-closed",
        concat("(def f1 ((x int)) -> int (fx+ x 0))\n", "(def f2 ((x int)) -> int (fx* x 8))\n", "(def f3 ((x int) (y int)) -> int (fx- (fx+ x y) y))\n", "(def f4 ((x int)) -> int (fxand x 0))\n", "(def f5 ((x integer)) -> integer (fx+ x 0))\n", "(def f6 ((x int)) -> int (fxshl x 0))\n"),
        vec![
            vec![
                sym("def"),
                sym("f1"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("fx+"), sym("x"), 0]
            ],
            vec![
                sym("def"),
                sym("f2"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("fx*"), sym("x"), 8]
            ],
            vec![
                sym("def"),
                sym("f3"),
                vec![vec![sym("x"), sym("int")], vec![sym("y"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("fx-"), vec![sym("fx+"), sym("x"), sym("y")], sym("y")]
            ],
            vec![
                sym("def"),
                sym("f4"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("fxand"), sym("x"), 0]
            ],
            vec![
                sym("def"),
                sym("f5"),
                vec![vec![sym("x"), sym("integer")]],
                sym("->"),
                sym("integer"),
                vec![sym("fx+"), sym("x"), 0]
            ],
            vec![
                sym("def"),
                sym("f6"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("fxshl"), sym("x"), 0]
            ]
        ],
        laws
    );
    let r6 = xao_st_check_prog(
        "t11-num-arith-laws-fail-closed",
        concat("(def g1 ((y num)) -> num (fx+ y 0))\n", "(def g2 ((y num)) -> num (+ y 0))\n", "(def g3 ((y number)) -> number (fx* y 8))\n", "(def g4 ((y num)) (- y y))\n", "(def g5 ((y num)) (* y 0))\n"),
        vec![
            vec![
                sym("def"),
                sym("g1"),
                vec![vec![sym("y"), sym("num")]],
                sym("->"),
                sym("num"),
                vec![sym("fx+"), sym("y"), 0]
            ],
            vec![
                sym("def"),
                sym("g2"),
                vec![vec![sym("y"), sym("num")]],
                sym("->"),
                sym("num"),
                vec![sym("+"), sym("y"), 0]
            ],
            vec![
                sym("def"),
                sym("g3"),
                vec![vec![sym("y"), sym("number")]],
                sym("->"),
                sym("number"),
                vec![sym("fx*"), sym("y"), 8]
            ],
            vec![sym("def"), sym("g4"), vec![vec![sym("y"), sym("num")]], vec![sym("-"), sym("y"), sym("y")]],
            vec![sym("def"), sym("g5"), vec![vec![sym("y"), sym("num")]], vec![sym("*"), sym("y"), 0]]
        ],
        laws
    );
    let r7 = xao_st_check_prog(
        "t11-i64-fixnum-laws-still-fire",
        concat("(def h1 ((x i64)) -> i64 (fx* x 8))\n", "(def h2 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n", "(def h3 ((x fixnum)) -> fixnum (fx+ x 0))\n", "(def h4 ((x i64)) -> i64 (fxand x 0))\n"),
        vec![
            vec![
                sym("def"),
                sym("h1"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("i64"),
                vec![sym("fxshl"), sym("x"), 3]
            ],
            vec![
                sym("def"),
                sym("h2"),
                vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                sym("->"),
                sym("i64"),
                sym("x")
            ],
            vec![sym("def"), sym("h3"), vec![vec![sym("x"), sym("fixnum")]], sym("->"), sym("fixnum"), sym("x")],
            vec![sym("def"), sym("h4"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), 0]
        ],
        laws
    );
    let r8 = xao_st_check_prog(
        "t11-int-exact-ring-law-ok",
        "(def e1 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n",
        vec![
            vec![
                sym("def"),
                sym("e1"),
                vec![vec![sym("a"), sym("int")], vec![sym("b"), sym("int")], vec![sym("c"), sym("int")]],
                vec![sym("*"), sym("a"), vec![sym("+"), sym("b"), sym("c")]]
            ]
        ],
        laws
    );
    let r9 = xao_st_check_prog(
        "t11-int-root-exception-fails-closed",
        concat("(def a1 () -> int (+ 1 2))\n", "(def a2 () -> i64 (+ 1 2))\n", "(def a3 ((x i64)) -> int (car (cons x 0)))\n", "(def a4 ((x i64)) -> i64 (car (cons x 0)))\n"),
        vec![
            vec![sym("def"), sym("a1"), None, sym("->"), sym("int"), vec![sym("+"), 1, 2]],
            vec![sym("def"), sym("a2"), None, sym("->"), sym("i64"), 3],
            vec![
                sym("def"),
                sym("a3"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("int"),
                vec![sym("car"), vec![sym("cons"), sym("x"), 0]]
            ],
            vec![sym("def"), sym("a4"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
        ],
        laws
    );
    let r10 = xao_st_check_prog(
        "t11-int-binders-fail-closed",
        concat("(def l1 ((x i64)) (let (((y int) (fx+ x 1))) (fx+ y 0)))\n", "(def l2 ((x i64)) (lambda ((y int)) (fx+ y 0)))\n", "(def l3 ((x i64)) (let* (((y num) (fx+ x 1))) (fx* y 2)))\n", "(def l4 ((x i64)) (bind ((y int)) (values (fx+ x 1)) (fx+ y 0)))\n"),
        vec![
            vec![
                sym("def"),
                sym("l1"),
                vec![vec![sym("x"), sym("i64")]],
                vec![
                    sym("let"),
                    vec![vec![vec![sym("y"), sym("int")], vec![sym("fx+"), sym("x"), 1]]],
                    vec![sym("fx+"), sym("y"), 0]
                ]
            ],
            vec![
                sym("def"),
                sym("l2"),
                vec![vec![sym("x"), sym("i64")]],
                vec![sym("lambda"), vec![vec![sym("y"), sym("int")]], vec![sym("fx+"), sym("y"), 0]]
            ],
            vec![
                sym("def"),
                sym("l3"),
                vec![vec![sym("x"), sym("i64")]],
                vec![
                    sym("let*"),
                    vec![vec![vec![sym("y"), sym("num")], vec![sym("fx+"), sym("x"), 1]]],
                    vec![sym("fx*"), sym("y"), 2]
                ]
            ],
            vec![
                sym("def"),
                sym("l4"),
                vec![vec![sym("x"), sym("i64")]],
                vec![
                    sym("bind"),
                    vec![vec![sym("y"), sym("int")]],
                    vec![sym("values"), vec![sym("fx+"), sym("x"), 1]],
                    vec![sym("fx+"), sym("y"), 0]
                ]
            ]
        ],
        laws
    );
    let r10b = xao_st_check_prog(
        "t11-untyped-binder-taint-fails-closed",
        concat("(def b1 ((x int)) -> int (let ((y x)) (fx* y 8)))\n", "(def b2 ((x int)) -> int (let ((y (+ x 1))) (fx* y 4)))\n", "(def b3 ((x int)) -> int (let* ((y x) (z y)) (fx* z 8)))\n", "(def b4 ((x int)) -> int (par-let ((y x)) (fx* y 8)))\n", "(def b5 ((x int)) -> int (bind (y) (values x) (fx* y 8)))\n", "(def b6 ((x int)) -> int (bind (y) x (fx* y 8)))\n", "(def b7 ((x int)) -> int (mv-let (y) (values x) (fx* y 8)))\n", "(def b8 ((x int)) -> int (match x (y (fx* y 8))))\n", "(def b9 ((x int)) -> int (let ((y (fx+ x 1))) (fx* y 8)))\n", "(def b10 ((x num)) -> num (let ((y (if t x 1))) (fx* y 8)))\n"),
        vec![
            vec![
                sym("def"),
                sym("b1"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("let"), vec![vec![sym("y"), sym("x")]], vec![sym("fx*"), sym("y"), 8]]
            ],
            vec![
                sym("def"),
                sym("b2"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("let"), vec![vec![sym("y"), vec![sym("+"), sym("x"), 1]]], vec![sym("fx*"), sym("y"), 4]]
            ],
            vec![
                sym("def"),
                sym("b3"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![
                    sym("let*"),
                    vec![vec![sym("y"), sym("x")], vec![sym("z"), sym("y")]],
                    vec![sym("fx*"), sym("z"), 8]
                ]
            ],
            vec![
                sym("def"),
                sym("b4"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("par-let"), vec![vec![sym("y"), sym("x")]], vec![sym("fx*"), sym("y"), 8]]
            ],
            vec![
                sym("def"),
                sym("b5"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("bind"), vec![sym("y")], vec![sym("values"), sym("x")], vec![sym("fx*"), sym("y"), 8]]
            ],
            vec![
                sym("def"),
                sym("b6"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("bind"), vec![sym("y")], sym("x"), vec![sym("fx*"), sym("y"), 8]]
            ],
            vec![
                sym("def"),
                sym("b7"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("mv-let"), vec![sym("y")], vec![sym("values"), sym("x")], vec![sym("fx*"), sym("y"), 8]]
            ],
            vec![
                sym("def"),
                sym("b8"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("match"), sym("x"), vec![sym("y"), vec![sym("fx*"), sym("y"), 8]]]
            ],
            vec![
                sym("def"),
                sym("b9"),
                vec![vec![sym("x"), sym("int")]],
                sym("->"),
                sym("int"),
                vec![sym("let"), vec![vec![sym("y"), vec![sym("fx+"), sym("x"), 1]]], vec![sym("fx*"), sym("y"), 8]]
            ],
            vec![
                sym("def"),
                sym("b10"),
                vec![vec![sym("x"), sym("num")]],
                sym("->"),
                sym("num"),
                vec![
                    sym("let"),
                    vec![vec![sym("y"), vec![sym("if"), true, sym("x"), 1]]],
                    vec![sym("fx*"), sym("y"), 8]
                ]
            ]
        ],
        laws
    );
    if al_truthy(&(r5)) {
        if al_truthy(&(r6)) {
            if al_truthy(&(r7)) {
                if al_truthy(&(r8)) {
                    (if al_truthy(&(r9)) { (if al_truthy(&(r10)) { r10b } else { None }) } else { None })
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

/// Wave-T11 part 3: a trusted custom law is never certified sound over exact integers, expression taint kinds
/// propagate exact-int and num correctly, and a container impl optimizes its members like any other impl.
// !caps: (!io !fs-ro !try)
pub fn xao_st_test_t11_taint(laws: Val) -> Val {
    let cl_parsed = xao_parse_law_forms(
        vec![
            vec![
                sym("law"),
                sym("t11-fx-id"),
                vec![sym("a")],
                vec![sym("fx*"), sym("a"), 1],
                vec![sym("fx+"), sym("a"), 0]
            ]
        ]
    );
    let cl_laws = (if al_truthy(&(head(cl_parsed))) { xao_append_fast(laws, tail(cl_parsed)) } else { laws });
    let r10c = if (!head(cl_parsed).is_none()) {
        xao_st_check_prog(
            "t11-custom-law-blocked-on-int-num",
            concat("(def d1 ((x int)) -> int (let ((y x)) (fx* y 1)))\n", "(def d2 ((x num)) -> num (let ((y x)) (fx* y 1)))\n", "(def d3 ((x int)) -> int (fx* x 1))\n", "(def d4 ((x num)) -> num (match x (y (fx* y 1))))\n"),
            vec![
                vec![
                    sym("def"),
                    sym("d1"),
                    vec![vec![sym("x"), sym("int")]],
                    sym("->"),
                    sym("int"),
                    vec![sym("let"), vec![vec![sym("y"), sym("x")]], vec![sym("fx*"), sym("y"), 1]]
                ],
                vec![
                    sym("def"),
                    sym("d2"),
                    vec![vec![sym("x"), sym("num")]],
                    sym("->"),
                    sym("num"),
                    vec![sym("let"), vec![vec![sym("y"), sym("x")]], vec![sym("fx*"), sym("y"), 1]]
                ],
                vec![
                    sym("def"),
                    sym("d3"),
                    vec![vec![sym("x"), sym("int")]],
                    sym("->"),
                    sym("int"),
                    vec![sym("fx*"), sym("x"), 1]
                ],
                vec![
                    sym("def"),
                    sym("d4"),
                    vec![vec![sym("x"), sym("num")]],
                    sym("->"),
                    sym("num"),
                    vec![sym("match"), sym("x"), vec![sym("y"), vec![sym("fx*"), sym("y"), 1]]]
                ]
            ],
            cl_laws
        )
    } else {
        None
    };
    let taint_ok = {
        let (_tsh, tiv) = xao_split_param_info(
        vec![vec![sym("x"), sym("i64")], vec![sym("n"), sym("int")], vec![sym("y"), sym("num")]],
        HashMap::new(),
        HashMap::new(),
        None
    );
        (
            (xao_expr_taint_kind(vec![sym("fx+"), sym("x"), 1], HashMap::new(), tiv)).is_none() &&
            (
                al_eq(xao_expr_taint_kind(sym("n"), HashMap::new(), tiv), sym("exact-int")) &&
                (
                    al_eq(xao_expr_taint_kind(vec![sym("+"), sym("n"), 1], HashMap::new(), tiv), sym("exact-int")) &&
                    (
                        al_eq(xao_expr_taint_kind(vec![sym("if"), true, sym("n"), 1], HashMap::new(), tiv), sym("num")) &&
                        (
                            al_eq(xao_expr_taint_kind(sym("y"), HashMap::new(), tiv), sym("num")) &&
                            (
                                al_eq(xao_expr_taint_kind(vec![sym("+"), sym("n"), sym("y")], HashMap::new(), tiv), sym("num")) &&
                                (
                                    al_eq(xao_scrutinee_pvar_kind(sym("n"), None, HashMap::new(), tiv), sym("exact-int")) &&
                                    (
                                        al_eq(xao_scrutinee_pvar_kind(sym("y"), true, HashMap::new(), tiv), sym("num")) &&
                                        (
                                            al_eq(xao_scrutinee_pvar_kind(vec![sym("cons"), sym("x"), 1], true, HashMap::new(), tiv), sym("non-int")) &&
                                            (
                                                (xao_scrutinee_pvar_kind(sym("x"), None, HashMap::new(), tiv)).is_none() &&
                                                (
                                                    al_eq(al_map_get_or(xao_intvars_bind_pat_vars(vec![sym("p"), sym("q")], sym("exact-int"), HashMap::new()), sym("p"), None), sym("exact-int")) &&
                                                    (
                                                        al_eq(al_map_get_or(xao_intvars_bind_pat_vars(vec![sym("p")], sym("non-int"), HashMap::new()), sym("p"), None), sym("non-int")) &&
                                                        (al_map_get_or(xao_intvars_bind_pat_vars(vec![sym("p")], None, map_put(HashMap::new(), sym("p"), sym("fix"))), sym("p"), None)).is_none()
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
            )
        )
    };
    let r10d = xao_st_report(
        "t11-expr-taint-kinds",
        taint_ok,
        "an int-valued expression taints a binder as exact-int, anything mentioning num as num, and pattern binders inherit that kind"
    );
    let r10e = xao_st_check_prog(
        "t11-container-impl-members-optimized",
        concat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord (list i64)) (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0))", " (def len ((x i64)) -> str \"s\"))\n", "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
        vec![
            vec![
                sym("trait"),
                vec![sym("ord"), sym("a")],
                vec![sym("cmp"), vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]], sym("->"), sym("i64")]
            ],
            vec![
                sym("impl"),
                vec![sym("ord"), vec![sym("list"), sym("i64")]],
                vec![
                    sym("def"),
                    sym("cmp"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    sym("x")
                ],
                vec![sym("def"), sym("len"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("str"), "s"]
            ],
            vec![
                sym("def"),
                sym("user"),
                vec![vec![sym("ys"), vec![sym("list"), sym("i64")]]],
                vec![sym("if"), true, vec![sym("len"), sym("ys")], 1]
            ]
        ],
        laws
    );
    (if al_truthy(&(r10c)) { (if al_truthy(&(r10d)) { r10e } else { None }) } else { None })
}

/// Wave-T11 part 4: declared `int`/`num` result positions the optimizer only sees through a callee signature or a
/// field (struct fields, ADT variant fields, def returns, module-qualified callees, setq-mutated binders) and the
/// taint index that records them.
// !caps: (!io !fs-ro !try)
pub fn xao_st_test_t11_decl_taint(laws: Val) -> Val {
    let cl_parsed = xao_parse_law_forms(
        vec![
            vec![
                sym("law"),
                sym("t11-fx-id"),
                vec![sym("a")],
                vec![sym("fx*"), sym("a"), 1],
                vec![sym("fx+"), sym("a"), 0]
            ]
        ]
    );
    let cl_laws = (if al_truthy(&(head(cl_parsed))) { xao_append_fast(laws, tail(cl_parsed)) } else { laws });
    let decl_src = concat("(struct S (v int) (w i64) (q num))\n", "(data T (A (n int)) (B (m i64)) (C (p num)))\n", "(def g ((x i64)) -> int (+ x 1))\n", "(def gn ((x i64)) -> num (+ x 1))\n", "(module mm (def mf ((x i64)) -> int (+ x 1)))\n", "(def e1 ((s S)) (fx* (s-v s) 8))\n", "(def e2 ((s S)) (fx* (s-q s) 8))\n", "(def e3 ((t T)) (fx* (A-n t) 8))\n", "(def e4 ((t T)) (fx* (C-p t) 8))\n", "(def e5 ((x i64)) (fx* (g x) 8))\n", "(def e6 ((x i64)) (fx* (gn x) 8))\n", "(def e7 ((x i64)) (fx* (mm/mf x) 8))\n", "(def e8 ((s S)) (let ((y (s-v s))) (fx* y 8)))\n", "(def e9 ((x i64)) (match (g x) (y (fx* y 8))))\n");
    let decl_exp = vec![
        vec![
            sym("struct"),
            sym("s"),
            vec![sym("v"), sym("int")],
            vec![sym("w"), sym("i64")],
            vec![sym("q"), sym("num")]
        ],
        vec![
            sym("data"),
            true,
            vec![sym("a"), vec![sym("n"), sym("int")]],
            vec![sym("b"), vec![sym("m"), sym("i64")]],
            vec![sym("c"), vec![sym("p"), sym("num")]]
        ],
        vec![
            sym("def"),
            sym("g"),
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            sym("int"),
            vec![sym("+"), sym("x"), 1]
        ],
        vec![
            sym("def"),
            sym("gn"),
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            sym("num"),
            vec![sym("+"), sym("x"), 1]
        ],
        vec![
            sym("module"),
            sym("mm"),
            vec![
                sym("def"),
                sym("mf"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("int"),
                vec![sym("+"), sym("x"), 1]
            ]
        ],
        vec![
            sym("def"),
            sym("e1"),
            vec![vec![sym("s"), sym("s")]],
            vec![sym("fx*"), vec![sym("s-v"), sym("s")], 8]
        ],
        vec![
            sym("def"),
            sym("e2"),
            vec![vec![sym("s"), sym("s")]],
            vec![sym("fx*"), vec![sym("s-q"), sym("s")], 8]
        ],
        vec![sym("def"), sym("e3"), vec![vec![true, true]], vec![sym("fx*"), vec![sym("a-n"), true], 8]],
        vec![sym("def"), sym("e4"), vec![vec![true, true]], vec![sym("fx*"), vec![sym("c-p"), true], 8]],
        vec![
            sym("def"),
            sym("e5"),
            vec![vec![sym("x"), sym("i64")]],
            vec![sym("fx*"), vec![sym("g"), sym("x")], 8]
        ],
        vec![
            sym("def"),
            sym("e6"),
            vec![vec![sym("x"), sym("i64")]],
            vec![sym("fx*"), vec![sym("gn"), sym("x")], 8]
        ],
        vec![
            sym("def"),
            sym("e7"),
            vec![vec![sym("x"), sym("i64")]],
            vec![sym("fx*"), vec![sym("mm/mf"), sym("x")], 8]
        ],
        vec![
            sym("def"),
            sym("e8"),
            vec![vec![sym("s"), sym("s")]],
            vec![sym("let"), vec![vec![sym("y"), vec![sym("s-v"), sym("s")]]], vec![sym("fx*"), sym("y"), 8]]
        ],
        vec![
            sym("def"),
            sym("e9"),
            vec![vec![sym("x"), sym("i64")]],
            vec![sym("match"), vec![sym("g"), sym("x")], vec![sym("y"), vec![sym("fx*"), sym("y"), 8]]]
        ]
    ];
    let r10g = xao_st_check_prog("t11-declared-result-taint-fails-closed", decl_src, decl_exp, laws);
    let r10h = if (!head(cl_parsed).is_none()) {
        xao_st_check_prog(
            "t11-declared-result-taint-custom-law-blocked",
            concat("(struct S (v int) (q num))\n", "(data T (A (n int)) (C (p num)))\n", "(def g ((x i64)) -> int (+ x 1))\n", "(def gn ((x i64)) -> num (+ x 1))\n", "(def c1 ((s S)) (fx* (s-v s) 1))\n", "(def c2 ((s S)) (fx* (s-q s) 1))\n", "(def c3 ((t T)) (fx* (A-n t) 1))\n", "(def c4 ((t T)) (fx* (C-p t) 1))\n", "(def c5 ((x i64)) (fx* (g x) 1))\n", "(def c6 ((x i64)) (fx* (gn x) 1))\n", "(def c7 ((s S)) (let ((y (s-v s))) (fx* y 1)))\n"),
            vec![
                vec![sym("struct"), sym("s"), vec![sym("v"), sym("int")], vec![sym("q"), sym("num")]],
                vec![
                    sym("data"),
                    true,
                    vec![sym("a"), vec![sym("n"), sym("int")]],
                    vec![sym("c"), vec![sym("p"), sym("num")]]
                ],
                vec![
                    sym("def"),
                    sym("g"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("int"),
                    vec![sym("+"), sym("x"), 1]
                ],
                vec![
                    sym("def"),
                    sym("gn"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("num"),
                    vec![sym("+"), sym("x"), 1]
                ],
                vec![
                    sym("def"),
                    sym("c1"),
                    vec![vec![sym("s"), sym("s")]],
                    vec![sym("fx*"), vec![sym("s-v"), sym("s")], 1]
                ],
                vec![
                    sym("def"),
                    sym("c2"),
                    vec![vec![sym("s"), sym("s")]],
                    vec![sym("fx*"), vec![sym("s-q"), sym("s")], 1]
                ],
                vec![sym("def"), sym("c3"), vec![vec![true, true]], vec![sym("fx*"), vec![sym("a-n"), true], 1]],
                vec![sym("def"), sym("c4"), vec![vec![true, true]], vec![sym("fx*"), vec![sym("c-p"), true], 1]],
                vec![
                    sym("def"),
                    sym("c5"),
                    vec![vec![sym("x"), sym("i64")]],
                    vec![sym("fx*"), vec![sym("g"), sym("x")], 1]
                ],
                vec![
                    sym("def"),
                    sym("c6"),
                    vec![vec![sym("x"), sym("i64")]],
                    vec![sym("fx*"), vec![sym("gn"), sym("x")], 1]
                ],
                vec![
                    sym("def"),
                    sym("c7"),
                    vec![vec![sym("s"), sym("s")]],
                    vec![sym("let"), vec![vec![sym("y"), vec![sym("s-v"), sym("s")]]], vec![sym("fx*"), sym("y"), 1]]
                ]
            ],
            cl_laws
        )
    } else {
        None
    };
    let idx = xao_collect_taint_decls(
        vec![
            vec![
                sym("struct"),
                sym("s"),
                vec![sym("v"), sym("int")],
                vec![sym("w"), sym("i64")],
                vec![sym("q"), sym("num")]
            ],
            vec![
                sym("data"),
                true,
                vec![sym("a"), vec![sym("n"), sym("int")]],
                vec![sym("b"), vec![sym("m"), sym("i64")]],
                vec![sym("c"), vec![sym("p"), sym("num")]]
            ],
            vec![
                sym("def"),
                sym("g"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("int"),
                vec![sym("+"), sym("x"), 1]
            ],
            vec![
                sym("def"),
                sym("gn"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("num"),
                vec![sym("+"), sym("x"), 1]
            ],
            vec![
                sym("def"),
                sym("gi"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("i64"),
                vec![sym("+"), sym("x"), 1]
            ],
            vec![
                sym("def"),
                sym("gr"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                vec![sym("int"), vec![sym(">"), sym("result"), 0]],
                vec![sym("+"), sym("x"), 1]
            ],
            vec![
                sym("module"),
                sym("mm"),
                vec![
                    sym("def"),
                    sym("mf"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("int"),
                    vec![sym("+"), sym("x"), 1]
                ]
            ]
        ],
        HashMap::new()
    );
    let idx_ok = if al_eq(al_map_get_or(idx, string_to_symbol("s-v"), None), sym("ret-exact-int")) {
        if al_eq(al_map_get_or(idx, string_to_symbol("s-q"), None), sym("ret-num")) {
            if (al_map_get_or(idx, string_to_symbol("s-w"), None)).is_none() {
                if (al_map_get_or(idx, string_to_symbol("s-with-v"), None)).is_none() {
                    if al_eq(al_map_get_or(idx, string_to_symbol("a-n"), None), sym("ret-exact-int")) {
                        if al_eq(al_map_get_or(idx, string_to_symbol("c-p"), None), sym("ret-num")) {
                            if (al_map_get_or(idx, string_to_symbol("b-m"), None)).is_none() {
                                if al_eq(al_map_get_or(idx, sym("g"), None), sym("ret-exact-int")) {
                                    if al_eq(al_map_get_or(idx, sym("gn"), None), sym("ret-num")) {
                                        if (al_map_get_or(idx, sym("gi"), None)).is_none() {
                                            if al_eq(al_map_get_or(idx, sym("gr"), None), sym("ret-exact-int")) {
                                                if al_eq(al_map_get_or(idx, string_to_symbol("mm/mf"), None), sym("ret-exact-int")) {
                                                    if al_eq(xao_decl_result_taint_kind(sym("integer")), sym("ret-exact-int")) {
                                                        if al_eq(xao_decl_result_taint_kind(sym("number")), sym("ret-num")) {
                                                            if (xao_decl_result_taint_kind(vec![sym("list"), sym("int")])).is_none() {
                                                                if xao_decl_result_taint_kind(sym("i64")).is_none() {
                                                                    if (xao_var_is_int_p(sym("g"), idx)).is_none() {
                                                                        if (xao_var_is_fix_p(sym("g"), idx)).is_none() {
                                                                            xao_var_is_nonfix_typed_p(sym("g"), idx)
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
            }
        } else {
            None
        }
    } else {
        None
    };
    let r10i = xao_st_report(
        "t11-declared-result-taint-index",
        idx_ok,
        "def, impl and field result types index as ret-exact-int/ret-num under plain and module-qualified names, i64 and field updaters not at all"
    );
    let r10f = if (!head(cl_parsed).is_none()) {
        xao_st_check_prog(
            "t11-setq-mutated-int-stays-fail-closed",
            concat("(def m1 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 1)))\n", "(def m2 ((x int)) -> int (let (((y int) x)) (setq y y) (fx* y 1)))\n", "(def m3 ((x num)) -> num (let ((y x)) (setq y y) (fx* y 1)))\n", "(def m4 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 8)))\n"),
            vec![
                vec![
                    sym("def"),
                    sym("m1"),
                    vec![vec![sym("x"), sym("int")]],
                    sym("->"),
                    sym("int"),
                    vec![
                        sym("let"),
                        vec![vec![sym("y"), sym("x")]],
                        vec![sym("setq"), sym("y"), sym("y")],
                        vec![sym("fx*"), sym("y"), 1]
                    ]
                ],
                vec![
                    sym("def"),
                    sym("m2"),
                    vec![vec![sym("x"), sym("int")]],
                    sym("->"),
                    sym("int"),
                    vec![
                        sym("let"),
                        vec![vec![vec![sym("y"), sym("int")], sym("x")]],
                        vec![sym("setq"), sym("y"), sym("y")],
                        vec![sym("fx*"), sym("y"), 1]
                    ]
                ],
                vec![
                    sym("def"),
                    sym("m3"),
                    vec![vec![sym("x"), sym("num")]],
                    sym("->"),
                    sym("num"),
                    vec![
                        sym("let"),
                        vec![vec![sym("y"), sym("x")]],
                        vec![sym("setq"), sym("y"), sym("y")],
                        vec![sym("fx*"), sym("y"), 1]
                    ]
                ],
                vec![
                    sym("def"),
                    sym("m4"),
                    vec![vec![sym("x"), sym("int")]],
                    sym("->"),
                    sym("int"),
                    vec![
                        sym("let"),
                        vec![vec![sym("y"), sym("x")]],
                        vec![sym("setq"), sym("y"), sym("y")],
                        vec![sym("fx*"), sym("y"), 8]
                    ]
                ]
            ],
            cl_laws
        )
    } else {
        None
    };
    if al_truthy(&(r10g)) {
        (if al_truthy(&(r10h)) { (if al_truthy(&(r10i)) { r10f } else { None }) } else { None })
    } else {
        None
    }
}

/// Wave-T11 part 5: Traits v2 supertraits, default methods and parameterized impls survive a roundtrip and
/// optimize, a default method shadows a builtin, malformed impls fail closed, the macro guard stays off, and the
/// sequential and pmap-vec paths agree exactly.
// !caps: (!io !fs-ro !try)
pub fn xao_st_test_t11_traits(laws: Val, tmp_dir: Val) -> Val {
    let r11 = xao_st_check_prog(
        "t11-traits-v2-roundtrip-and-opt",
        concat("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)", " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b)) \"doc\" (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0)))\n", "(def q0 ((x i64)) -> i64 (fx* x 8))\n"),
        vec![
            vec![
                sym("trait"),
                vec![sym("eq"), sym("a")],
                vec![
                    sym("def"),
                    sym("eqv"),
                    vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]],
                    sym("->"),
                    sym("bool")
                ]
            ],
            vec![
                sym("trait"),
                vec![sym("ord"), sym("a")],
                sym(":super"),
                vec![sym("eq"), sym("a")],
                vec![
                    sym("def"),
                    sym("cmp"),
                    vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]],
                    sym("->"),
                    sym("i64")
                ],
                vec![
                    sym("def"),
                    sym("le"),
                    vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]],
                    sym("->"),
                    sym("bool"),
                    vec![sym("fx<="), vec![sym("fx+"), vec![sym("cmp"), sym("x"), sym("y")], 0], 0]
                ]
            ],
            vec![
                sym("impl"),
                vec![sym("ord"), sym("i64")],
                vec![
                    sym("def"),
                    sym("cmp"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    sym("x")
                ]
            ],
            vec![
                sym("impl"),
                vec![vec![sym("a"), sym("ord")]],
                vec![sym("ord"), vec![sym("list"), sym("a")]],
                vec![
                    sym("def"),
                    sym("cmp"),
                    vec![vec![sym("x"), vec![sym("list"), sym("a")]], vec![sym("y"), vec![sym("list"), sym("a")]]],
                    sym("->"),
                    sym("i64"),
                    3
                ]
            ],
            vec![
                sym("impl"),
                vec![vec![sym("a"), sym("ord")], vec![sym("b"), sym("ord")]],
                vec![sym("ord"), vec![sym("pair"), sym("a"), sym("b")]],
                "doc",
                vec![
                    sym("def"),
                    sym("cmp"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    sym("x")
                ]
            ],
            vec![
                sym("def"),
                sym("q0"),
                vec![vec![sym("x"), sym("i64")]],
                sym("->"),
                sym("i64"),
                vec![sym("fxshl"), sym("x"), 3]
            ]
        ],
        laws
    );
    let r12 = xao_st_check_prog(
        "t11-traits-v2-default-method-shadows-builtin",
        concat("(trait (Shown a) (def len ((x a)) -> str \"s\"))\n", "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
        vec![
            vec![
                sym("trait"),
                vec![sym("shown"), sym("a")],
                vec![sym("def"), sym("len"), vec![vec![sym("x"), sym("a")]], sym("->"), sym("str"), "s"]
            ],
            vec![
                sym("def"),
                sym("user"),
                vec![vec![sym("ys"), vec![sym("list"), sym("i64")]]],
                vec![sym("if"), true, vec![sym("len"), sym("ys")], 1]
            ]
        ],
        laws
    );
    let r13 = xao_st_check_prog(
        "t11-param-impl-malformed-fail-closed",
        concat("(impl ((a)) (Ord (list a)) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a Ord)) (Ord) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a Ord) (a Show)) (Ord (list a)) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a i64)) (Ord (list a)) (def c4 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl () (Ord (list a)) (def c5 ((x i64)) -> i64 (fx+ x 0)))\n"),
        vec![
            vec![
                sym("impl"),
                vec![vec![sym("a")]],
                vec![sym("ord"), vec![sym("list"), sym("a")]],
                vec![
                    sym("def"),
                    sym("c1"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ],
            vec![
                sym("impl"),
                vec![vec![sym("a"), sym("ord")]],
                vec![sym("ord")],
                vec![
                    sym("def"),
                    sym("c2"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ],
            vec![
                sym("impl"),
                vec![vec![sym("a"), sym("ord")], vec![sym("a"), sym("show")]],
                vec![sym("ord"), vec![sym("list"), sym("a")]],
                vec![
                    sym("def"),
                    sym("c3"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ],
            vec![
                sym("impl"),
                vec![vec![sym("a"), sym("i64")]],
                vec![sym("ord"), vec![sym("list"), sym("a")]],
                vec![
                    sym("def"),
                    sym("c4"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ],
            vec![
                sym("impl"),
                None,
                vec![sym("ord"), vec![sym("list"), sym("a")]],
                vec![
                    sym("def"),
                    sym("c5"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("fx+"), sym("x"), 0]
                ]
            ]
        ],
        laws
    );
    let mg_src = concat("(defmacro twice (e) (list 'fx+ e e))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n");
    let mg_p = xao_parse_program(mg_src);
    let mg_ok = if al_truthy(&(head(mg_p))) {
        {
            let (mg_of, mg_sv, _mg_cr) = xao_optimize_program_guarded(tail(mg_p), laws, 4, 250, None, tmp_dir);
            (
                (mg_of == vec![
                    vec![
                        sym("defmacro"),
                        sym("twice"),
                        vec![sym("e")],
                        vec![sym("list"), vec![sym("quote"), sym("fx+")], sym("e"), sym("e")]
                    ],
                    vec![
                        sym("trait"),
                        vec![sym("ord"), sym("a")],
                        sym(":super"),
                        vec![sym("eq"), sym("a")],
                        vec![
                            sym("def"),
                            sym("cmp"),
                            vec![vec![sym("x"), sym("a")], vec![sym("y"), sym("a")]],
                            sym("->"),
                            sym("i64")
                        ]
                    ],
                    vec![
                        sym("impl"),
                        vec![vec![sym("a"), sym("ord")]],
                        vec![sym("ord"), vec![sym("list"), sym("a")]],
                        vec![
                            sym("def"),
                            sym("cmp"),
                            vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                            sym("->"),
                            sym("i64"),
                            vec![sym("twice"), vec![sym("fx+"), sym("x"), 0]]
                        ],
                        vec![
                            sym("def"),
                            sym("eqv"),
                            vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                            sym("->"),
                            sym("bool"),
                            vec![sym("fx="), sym("x"), sym("y")]
                        ]
                    ],
                    vec![sym("def"), sym("plain"), vec![vec![sym("n"), sym("i64")]], sym("->"), sym("i64"), sym("n")]
                ]) &&
                ((al_at(mg_sv, 0) == 3) && (al_at(mg_sv, 1) == 2))
            )
        }
    } else {
        None
    };
    let r14 = xao_st_report(
        "t11-param-impl-macro-guard",
        mg_ok,
        "a parameterized impl keeps the file out of strict mode; its macro-calling member is restored verbatim, defuns=3 rewritten=2"
    );
    let par_src = concat("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)", " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n", "(def p0 ((x int)) -> int (fx+ x 0))\n", "(def p1 ((y num)) -> num (fx* y 8))\n", "(def p2 ((x i64)) -> i64 (fx* x 8))\n", "(def p3 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n", "(def p4 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n", "(def p5 ((x integer)) -> integer (fxshl x 0))\n");
    let par_p = xao_parse_lisp(par_src);
    let par_ok = if al_truthy(&(head(par_p))) {
        {
            let pf = tail(par_p);
            let imp = xao_find_impure_defuns(pf);
            let sh = xao_collect_top_shadow(pf, HashMap::new());
            let bmap = xao_builtin_law_names_map();
            let (par_of, par_sv, par_cr) = xao_optimize_program_cert(pf, laws, 4, 250);
            let (seq_of, seq_cnt, seq_cr) = xao_opt_program_seq_loop(pf, laws, 4, 250, imp, sh, true, bmap, None, None, None, 0, 0, 0);
            (
                (par_of == seq_of) &&
                (
                    (al_at(par_sv, 0) == al_at(seq_cnt, 0)) &&
                    (
                        (al_at(par_sv, 1) == al_at(seq_cnt, 1)) &&
                        (
                            (al_at(par_sv, 2) == al_at(seq_cnt, 2)) &&
                            (
                                (xao_emit_lean_proof_text(par_cr, laws) == xao_emit_lean_proof_text(seq_cr, laws)) &&
                                (
                                    (al_at(par_sv, 0) == 8) &&
                                    (
                                        (al_at(par_sv, 1) == 5) &&
                                        (
                                            (al_at(par_sv, 2) == 5) &&
                                            (
                                                (nth(0, par_of) == nth(0, pf)) &&
                                                (
                                                    (nth(1, par_of) == nth(1, pf)) &&
                                                    (
                                                        (nth(4, par_of) == nth(4, pf)) &&
                                                        ((nth(5, par_of) == nth(5, pf)) && (nth(9, par_of) == nth(9, pf)))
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
            )
        }
    } else {
        None
    };
    let r15 = xao_st_report(
        "t11-traits-v2-int-num-parallel-parity",
        par_ok,
        "Traits v2 plus int/num program: pmap-vec AST, count and Lean 4 certificate parity with the sequential path"
    );
    if al_truthy(&(r11)) {
        if al_truthy(&(r12)) {
            (if al_truthy(&(r13)) { (if al_truthy(&(r14)) { r15 } else { None }) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// R29 adversarial soundness regressions: quote arity, lambda totality, module/import visibility, case catch-all, and cert float arith.
// !caps: (!io !fs !try)
pub fn xao_st_test_r29_soundness(laws: Val, tmp_dir: Val) -> Val {
    let _wext = write_file(
        xao_path_join(tmp_dir, "r29ext.aln"),
        "(module r29ext (export pub) (def pub () 1) (def priv () 2))\n"
    );
    let ok_q2 = xao_st_kept_guarded("r29-quote-2arg-kept", "(def f () (if (quote 1 2) 1 1))", tmp_dir, laws);
    let ok_q0 = xao_st_kept_guarded("r29-quote-0arg-kept", "(def f () (if (quote) 1 1))", tmp_dir, laws);
    let ok_lam_tot = (xao_total_expr_p(
        vec![sym("lambda"), vec![sym("x")], sym("unbound-r29")],
        HashMap::new(),
        HashMap::new()
    )).is_none();
    let ok_lam_ver = (xao_verify_rewrite(
        vec![sym("if"), vec![sym("lambda"), vec![sym("x")], sym("unbound-r29")], 1, 1],
        1,
        vec![
            vec![
                vec![sym("if"), vec![sym("lambda"), vec![sym("x")], sym("unbound-r29")], 1, 1],
                1,
                sym("if-same"),
                sym("fwd")
            ]
        ],
        laws
    )).is_none();
    let ok_mod_priv = xao_st_kept_guarded(
        "r29-mod-private-kept",
        "(module m (export a) (def a () 1) (def secret () 2)) (def f () (if m/secret 1 1))",
        tmp_dir,
        laws
    );
    let ok_ext_as = xao_st_kept_guarded(
        "r29-ext-alias-kept",
        "(import r29ext :as em) (def f () (if r29ext/priv 1 1)) (def g () (if r29ext/pub 1 1))",
        tmp_dir,
        laws
    );
    let ok_imp_ord = xao_st_kept_guarded(
        "r29-forward-import-kept",
        "(module m (export a) (def a () 1)) (def f () (if a 1 1)) (import m)",
        tmp_dir,
        laws
    );
    let ok_no_exp = xao_st_kept_guarded(
        "r29-no-export-mod-kept",
        "(module m (def secret () 2)) (import m) (def f () (if secret 1 1))",
        tmp_dir,
        laws
    );
    let ok_case_ni = if al_truthy(&(xao_expr_may_be_non_int_p(
            vec![sym("case"), sym("x"), vec![1, 5], vec![sym("otherwise"), 6]],
            HashMap::new(),
            map_put(HashMap::new(), sym("x"), sym("fix"))
        ))) {
        (!(al_truthy(&(xao_expr_may_be_non_int_p(
            vec![sym("case"), sym("x"), vec![1, 5], vec![true, 6]],
            HashMap::new(),
            map_put(HashMap::new(), sym("x"), sym("fix"))
        )))))
    } else {
        None
    };
    let ok_cert_fl = (
        (xao_cert_infer_pred(
            vec![sym("+"), sym("a"), sym("b")],
            map_put(map_put(HashMap::new(), sym("a"), sym("total")), sym("b"), sym("total")),
            HashMap::new()
        )).is_none() &&
        (
            al_eq(xao_cert_infer_pred(
                vec![sym("+"), sym("a"), sym("b")],
                map_put(map_put(HashMap::new(), sym("a"), sym("int")), sym("b"), sym("int")),
                HashMap::new()
            ), sym("int")) &&
            al_eq(xao_cert_infer_pred(
                vec![sym("+"), sym("a"), sym("b")],
                map_put(map_put(HashMap::new(), sym("a"), sym("tint")), sym("b"), sym("tint")),
                HashMap::new()
            ), sym("tint"))
        )
    );
    let ok_extra = xao_st_report(
        "r29-totality-case-cert-guards",
        if al_truthy(&(ok_lam_tot)) {
            if al_truthy(&(ok_lam_ver)) {
                (if al_truthy(&(ok_case_ni)) { ok_cert_fl } else { None })
            } else {
                None
            }
        } else {
            None
        },
        "lambda totality/verifier, case otherwise vs t non-int, and cert float + guard verified"
    );
    if al_truthy(&(ok_q2)) {
        if al_truthy(&(ok_q0)) {
            if al_truthy(&(ok_mod_priv)) {
                if al_truthy(&(ok_ext_as)) {
                    if al_truthy(&(ok_imp_ord)) {
                        (if al_truthy(&(ok_no_exp)) { ok_extra } else { None })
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

/// Builds d nested `(module m ... (def f (x) x) ...)` source text iteratively.
// local
fn xao_st_nested_mod_src(d: i64, i: i64, open: Vec<String>, close: Vec<String>) -> String {
    if (i >= d) {
        concat(string_join(open, ""), "(def f (x) x)", string_join(close, ""))
    } else {
        xao_st_nested_mod_src(d, al_wrap((i + 1)), cons("(module m ", open), cons(")", close))
    }
}

/// Builds a d-deep nested `(+ (+ ... x 0.0) ...)` expression iteratively for O(1)-stack e-graph/codec verification.
// local
fn xao_st_deep_float_expr(d: i64, acc: Val) -> Val {
    if (d <= 0) {
        acc
    } else {
        xao_st_deep_float_expr(al_wrap((d - 1)), vec![sym("+"), acc, vec![sym("%f64"), "0.0"]])
    }
}

/// Regressions for O(D^3) nested-module DoS guard and O(1)-stack xao-add-expr / float-wrapper codec on 50k-deep expressions.
// local
// !caps: (!io !fs-ro !try)
fn xao_st_nested_mod_and_deep_add(laws: Val, tmp_dir: Val) -> bool {
    let msrc = xao_st_nested_mod_src(1000, 0, None, None);
    let mpr = xao_parse_program_raw(msrc);
    let mforms = (if al_truthy(&(head(mpr))) { tail(mpr) } else { None });
    let t0 = sys_time_ns();
    let mres = xao_mg_resolve(mforms, tmp_dir, None);
    let mok = if al_truthy(&(head(mpr))) {
        if al_truthy(&(xao_mod_depth_exceeded_p(mforms))) {
            if al_truthy(&(al_at(mres, 1))) {
                {
                    let (of, sv, _cr) = xao_optimize_program_guarded_res(mforms, laws, 4, 250, None, mres);
                    ((al_at(sv, 0) == 1) && ((al_at(sv, 1) == 0) && (!of.is_none())))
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
    let m_ms = xao_ms_since(t0);
    let dexpr = xao_st_deep_float_expr(50000, sym("x"));
    let dec = xao_fl_dec_m(dexpr, 0);
    let enc = xao_enc_core(dec);
    let dok = {
        let (rn, eg) = xao_add_expr(dexpr, xao_eg_empty(), HashMap::new(), HashMap::new());
        ((rn >= 0) && ((xao_eg_next(eg) > 50000) && pairp(enc)))
    };
    let ok = (if al_truthy(&(mok)) { (if (m_ms < 2000) { dok } else { None }) } else { None });
    print(concat("  [", (if al_truthy(&(ok)) { "PASS" } else { "FAIL" }), "] hostile-nested-module-1k-and-deep-50k-add-expr (mod_ms=", m_ms.to_string(), ")"));
    ok
}

/// Execute the full internal optimizer self-test suite inside a pre-validated private scratch directory. The Lean chain
/// (rule module build plus the kernel checks of three precomputed certificates) runs in the background while the
/// in-process tests run, and its checks are reported after them.
// !caps: (!io !fs !exec !actors !try)
pub fn xao_run_self_test_in(tmp_dir: Val) -> Val {
    let t0 = sys_time_ns();
    let laws = xao_builtin_laws();
    let certs = xao_st_kernel_certs(laws, tmp_dir);
    let chain = xao_st_start_lean_chain(tmp_dir, certs);
    let all_ok = xao_all_pass(
        xao_st_check_prog(
            "greedy-trap-factor",
            "(def f ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")], vec![sym("c"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("*"), sym("a"), vec![sym("+"), sym("b"), sym("c")]]
                ]
            ],
            laws
        ),
        xao_st_check_prog(
            "greedy-trap-cancel-r",
            "(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    sym("x")
                ]
            ],
            laws
        ),
        xao_st_check_prog(
            "greedy-trap-cancel-comm",
            "(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) x))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    sym("y")
                ]
            ],
            laws
        ),
        xao_st_opt_list(
            vec![
                vec!["strength-reduce-8", vec![sym("fx*"), sym("x"), 8], vec![sym("fxshl"), sym("x"), 3]],
                vec!["strength-reduce-4-l", vec![sym("fx*"), 4, sym("x")], vec![sym("fxshl"), sym("x"), 2]],
                vec![
                    "dead-branch-same",
                    vec![
                        sym("let"),
                        vec![vec![sym("c"), 1]],
                        vec![sym("if"), sym("c"), vec![sym("+"), sym("a"), sym("b")], vec![sym("+"), sym("a"), sym("b")]]
                    ],
                    vec![sym("let"), vec![vec![sym("c"), 1]], vec![sym("+"), sym("a"), sym("b")]]
                ]
            ],
            laws
        ),
        xao_st_check_opt(
            "dead-branch-const",
            vec![sym("if"), true, 1, vec![sym("if"), None, 2, 3]],
            1,
            laws
        ),
        xao_st_check_prog(
            "keep-reverse-copies",
            "(def f (a b) (reverse (reverse (list a b))))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![sym("a"), sym("b")],
                    vec![sym("reverse"), vec![sym("reverse"), vec![sym("list"), sym("a"), sym("b")]]]
                ]
            ],
            laws
        ),
        xao_st_kept(
            "stream-fusion-car-cons-typed-any-kept",
            vec![sym("car"), vec![sym("cons"), vec![sym("append"), None, sym("xs")], sym("ys")]],
            laws
        ),
        xao_st_check_opt(
            "const-fold-fx",
            vec![sym("fx+"), vec![sym("fx*"), 3, 4], vec![sym("fx-"), 10, 5]],
            17,
            laws
        ),
        xao_st_kept_list(
            vec![
                cons("side-effect-mul-zero", vec![sym("*"), vec![sym("print"), 1], 0]),
                cons("side-effect-if-same", vec![sym("if"), vec![sym("print"), 1], sym("a"), sym("a")]),
                cons(
                    "side-effect-distrib",
                    vec![
                        sym("+"),
                        vec![sym("*"), vec![sym("print"), 1], sym("b")],
                        vec![sym("*"), vec![sym("print"), 1], sym("c")]
                    ]
                )
            ],
            laws
        ),
        xao_st_test_custom_laws(laws, tmp_dir),
        xao_st_test_tampered(laws),
        xao_st_e2e_parity(laws, tmp_dir),
        xao_st_test_soundness(laws),
        xao_st_test_emit_lean_proof(laws),
        xao_st_test_sprint234(laws),
        xao_st_test_parallel_parity(laws),
        xao_st_check_prog(
            "par-let-no-ast-corrupt",
            "(def f () (par-let ((car (cons 1 2))) (let ((y 1)) y)))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    None,
                    vec![
                        sym("par-let"),
                        vec![vec![sym("car"), vec![sym("cons"), 1, 2]]],
                        vec![sym("let"), vec![vec![sym("y"), 1]], sym("y")]
                    ]
                ]
            ],
            laws
        ),
        xao_st_check_prog(
            "par-let-shadow-intvar",
            "(def f ((x i64)) -> i64 (par-let ((x \"str\")) (+ x 0)))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("par-let"), vec![vec![sym("x"), "str"]], vec![sym("+"), sym("x"), 0]]
                ]
            ],
            laws
        ),
        xao_st_check_prog(
            "par-let-shadow-plus",
            "(def f () (par-let ((+ (lambda (a b) 99))) (+ 1 2)))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    None,
                    vec![
                        sym("par-let"),
                        vec![vec![sym("+"), vec![sym("lambda"), vec![sym("a"), sym("b")], 99]]],
                        vec![sym("+"), 1, 2]
                    ]
                ]
            ],
            laws
        ),
        xao_st_check_prog(
            "future-opt-preserve",
            "(def f ((x i64)) -> i64 (let ((a (future (/ 1 0))) (b (future (fx+ x 0)))) (force b)))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("a"), vec![sym("future"), vec![sym("/"), 1, 0]]],
                            vec![sym("b"), vec![sym("future"), sym("x")]]
                        ],
                        vec![sym("force"), sym("b")]
                    ]
                ]
            ],
            laws
        ),
        xao_st_test_float_literals(laws),
        xao_st_test_reader_parity(laws),
        xao_st_test_encoding(laws),
        xao_st_check_prog(
            "thread-last-opt-preserve",
            "(def f ((x i64)) -> i64 (->> x (+ 1) (* 2)))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), sym("i64")]],
                    sym("->"),
                    sym("i64"),
                    vec![sym("->>"), sym("x"), vec![sym("+"), 1], vec![sym("*"), 2]]
                ]
            ],
            laws
        ),
        xao_st_check_prog(
            "thread-last-nested-opaque",
            "(def f ((x int)) (+ 1 (->> x (+ 2 0)))) (def g ((x int)) (+ 1 (->> 5 (- x 0))))",
            vec![
                vec![
                    sym("def"),
                    sym("f"),
                    vec![vec![sym("x"), sym("int")]],
                    vec![sym("+"), 1, vec![sym("->>"), sym("x"), vec![sym("+"), 2, 0]]]
                ],
                vec![
                    sym("def"),
                    sym("g"),
                    vec![vec![sym("x"), sym("int")]],
                    vec![sym("+"), 1, vec![sym("->>"), 5, vec![sym("-"), sym("x"), 0]]]
                ]
            ],
            laws
        ),
        xao_st_check_prog(
            "setq-in-quote-clause-kept",
            "(def s1 ((x i64) (k symbol)) (case k (quote (setq x \"boom\") (+ x 0)) (else 0))) (def s2 ((x i64)) (let ((quote (setq x \"boom\"))) (+ x 0))) (def s3 ((x i64)) (cond (quote (setq x \"boom\") (+ x 0)) (t 0))) (def s4 ((x i64) (k symbol)) (match k (quote (setq x \"boom\") (+ x 0))))",
            vec![
                vec![
                    sym("def"),
                    sym("s1"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("k"), sym("symbol")]],
                    vec![
                        sym("case"),
                        sym("k"),
                        vec![sym("quote"), vec![sym("setq"), sym("x"), "boom"], vec![sym("+"), sym("x"), 0]],
                        vec![sym("else"), 0]
                    ]
                ],
                vec![
                    sym("def"),
                    sym("s2"),
                    vec![vec![sym("x"), sym("i64")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("quote"), vec![sym("setq"), sym("x"), "boom"]]],
                        vec![sym("+"), sym("x"), 0]
                    ]
                ],
                vec![
                    sym("def"),
                    sym("s3"),
                    vec![vec![sym("x"), sym("i64")]],
                    vec![
                        sym("cond"),
                        vec![sym("quote"), vec![sym("setq"), sym("x"), "boom"], vec![sym("+"), sym("x"), 0]],
                        vec![true, 0]
                    ]
                ],
                vec![
                    sym("def"),
                    sym("s4"),
                    vec![vec![sym("x"), sym("i64")], vec![sym("k"), sym("symbol")]],
                    vec![
                        sym("match"),
                        sym("k"),
                        vec![sym("quote"), vec![sym("setq"), sym("x"), "boom"], vec![sym("+"), sym("x"), 0]]
                    ]
                ]
            ],
            laws
        ),
        xao_st_test_macro_guard_and_laws(laws),
        xao_st_test_r5_r4_soundness(laws, tmp_dir),
        xao_st_test_w2c(laws, tmp_dir),
        xao_st_test_n07_import_soundness(laws, tmp_dir),
        xao_st_test_r16_import_cache(tmp_dir),
        xao_st_test_t7(laws, tmp_dir),
        xao_st_test_syntax_slots(laws, tmp_dir),
        xao_st_test_macro_guard_2(laws, tmp_dir),
        xao_st_test_redteam_fixes(laws, tmp_dir),
        xao_st_test_r2_fixes(laws, tmp_dir),
        xao_st_test_r3_root(laws, tmp_dir, certs),
        xao_st_test_opt_e2e(laws, tmp_dir),
        xao_st_test_opt_e2e_lean(laws, tmp_dir, certs),
        xao_st_test_w8_fixes(laws, tmp_dir),
        xao_st_test_t9a(laws, tmp_dir),
        xao_st_test_t9b(laws, tmp_dir, certs),
        xao_st_test_t9c(laws, tmp_dir),
        xao_st_test_t11(laws, tmp_dir),
        xao_st_test_r29_soundness(laws, tmp_dir),
        {
            let bad_ver = xao_verify_one_step_ctx(
                vec![sym("->>"), 5, vec![sym("-"), sym("x"), 0]],
                vec![sym("->>"), 5, sym("x")],
                "sub_zero_r",
                0,
                xao_build_law_map(laws),
                HashMap::new(),
                HashMap::new(),
                map_put(HashMap::new(), sym("x"), true)
            );
            print(concat("  [", (if bad_ver.is_none() { "PASS" } else { "FAIL" }), "] thread-last-verify-reject"));
            bad_ver.is_none()
        },
        if al_truthy(&(xao_st_check_prog(
                "equal-nontotal-depth-trap-preserved",
                "(def f (a b) (if (equal a b) 1 1))\n",
                vec![
                    vec![
                        sym("def"),
                        sym("f"),
                        vec![sym("a"), sym("b")],
                        vec![sym("if"), vec![sym("equal"), sym("a"), sym("b")], 1, 1]
                    ]
                ],
                laws
            ))) {
            xao_st_check_prog(
                "eq-still-total-if-same",
                "(def f (a b) (if (eq a b) 1 1))\n",
                vec![vec![sym("def"), sym("f"), vec![sym("a"), sym("b")], 1]],
                laws
            )
        } else {
            None
        },
        xao_st_test_t12(laws, tmp_dir),
        xao_st_test_t15(laws),
        xao_st_test_t18(laws),
        xao_st_test_t18b(laws),
        xao_st_test_t21(laws),
        xao_st_test_t21a(laws),
        xao_st_deep_and_wide_ast(laws),
        xao_st_nested_mod_and_deep_add(laws, tmp_dir),
        {
            let sym_tgt = concat(tmp_dir, "/opt_sym_tgt.txt");
            let sym_out = concat(tmp_dir, "/opt_sym.out");
            let el_a = concat(tmp_dir, "/opt_eloop_a.aln");
            let el_b = concat(tmp_dir, "/opt_eloop_b.aln");
            let ff = concat(tmp_dir, "/opt_fifo.aln");
            let _w = write_file(sym_tgt, "KEEP");
            let _l = sys_exec(vec!["/bin/ln", "-s", sym_tgt, sym_out], "");
            let _la = sys_exec(vec!["/bin/ln", "-s", el_b, el_a], "");
            let _lb = sys_exec(vec!["/bin/ln", "-s", el_a, el_b], "");
            let mkf = sys_exec(vec!["/usr/bin/mkfifo", ff], "");
            let e_sym = xao_validate_out_path("--out", sym_out);
            let e_dir = xao_validate_out_path("--out", tmp_dir);
            let e_ok = xao_validate_out_path("--out", concat(tmp_dir, "/opt_ok.aln"));
            let p_dd_bad = xao_parse_args_loop(vec!["--file", sym_tgt, "--", "--bogus"], xao_default_opts());
            let p_dd_ok = xao_parse_args_loop(vec!["--file", sym_tgt, "--"], xao_default_opts());
            let out_ok = (
                (!e_sym.is_none()) &&
                (
                    (!e_dir.is_none()) &&
                    (
                        e_ok.is_none() &&
                        (
                            (!al_truthy(&(xao_mod_file_p(el_a)))) &&
                            (
                                (!al_truthy(&(xao_mod_file_p("/dev/null")))) &&
                                (
                                    ((!(head(mkf) == 0)) || (!al_truthy(&(xao_mod_file_p(ff))))) &&
                                    (head(p_dd_bad).is_none() && ((!head(p_dd_ok).is_none()) && (read_file(sym_tgt) == "KEEP")))
                                )
                            )
                        )
                    )
                )
            );
            print(concat("  [", (if al_truthy(&(out_ok)) { "PASS" } else { "FAIL" }), "] cli-out-symlink-eloop-fifo-and-dashdash-guard"));
            out_ok
        },
        xao_st_finish_lean_chain(chain, certs)
    );
    let ms = xao_format_ms((sys_time_ns() - t0));
    print(concat("SELF-TEST ", (if al_truthy(&(all_ok)) { "ALL PASSED" } else { "FAILED" }), " in ", ms, " ms"));
    if al_truthy(&(all_ok)) {
        0
    } else {
        1
    }
}

/// --self-test-in is a hidden entry for the --self-test parent but is reachable by users, and the suite writes fixed file
/// names into <dir>. Refuse unless <dir> is a real directory (not a symlink, no trailing-slash trick), owned by the
/// invoking user, mode 0700 and empty; fail closed if the checking tools are unavailable. Contents are removed afterwards.
// !caps: !exec
pub fn xao_self_test_dir_ok_p(dir: String) -> bool {
    (
        stringp(dir) &&
        (
            (dir.len() > 0) &&
            (head(sys_exec(
                vec![
                    "/bin/sh",
                    "-c",
                    "d=$1; case $d in */) exit 1;; esac; [ ! -L \"$d\" ] && [ -d \"$d\" ] && [ \"$(/usr/bin/stat -c '%u %a' -- \"$d\")\" = \"$(/usr/bin/id -u) 700\" ] && [ -z \"$(/bin/ls -A -- \"$d\")\" ]",
                    "_",
                    dir
                ],
                ""
            )) == 0)
        )
    )
}

/// Build an n-deep nested expression wrapping leaf with open/close fragments (O(N), O(1) stack).
// local
fn xao_st_nest_src(open: String, leaf: String, close: String, n: i64, acc: Vec<String>) -> String {
    if (n <= 0) {
        concat(string_join(acc, ""), leaf, string_join(xao_st_rep_list(close, acc.len(), None), ""))
    } else {
        xao_st_nest_src(open, leaf, close, al_wrap((n - 1)), cons(open, acc))
    }
}

/// Build a list of n copies of s (O(1) stack).
// local
fn xao_st_rep_list(s: String, n: i64, acc: Vec<String>) -> Vec<String> {
    if (n <= 0) {
        acc
    } else {
        xao_st_rep_list(s, al_wrap((n - 1)), cons(s, acc))
    }
}

/// Verify hostile deep (20k add/match/let) and wide (100k args) ASTs optimize without stack overflow.
// local
// !caps: !io
fn xao_st_deep_and_wide_ast(laws: Val) -> bool {
    let s_add = concat("(def f ((x i64)) -> i64 ", xao_st_nest_src("(+ x ", "0", ")", 20000, None), ")\n");
    let s_wide = concat("(def f () -> i64 (+ ", string_join(xao_st_rep_list("1", 100000, None), " "), "))\n");
    let s_match = concat("(def f ((x i64)) -> i64 ", xao_st_nest_src("(match x (_ ", "x", "))", 20000, None), ")\n");
    let s_let = concat("(def f ((x i64)) -> i64 ", xao_st_nest_src("(let ((y x)) ", "y", ")", 20000, None), ")\n");
    let s_wlist = concat("(def f ((x i64)) (list ", string_join(xao_st_rep_list("(fx+ x 0)", 600, None), " "), "))\n");
    let ok1 = {
        let r = xao_parse_program_raw(s_add);
        if al_truthy(&(head(r))) {
            {
                let (of, _sv, _cr) = xao_optimize_program_cert_with_shadow_ex_tl(
                tail(r),
                laws,
                4,
                250,
                None,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                true
            );
                pairp(of)
            }
        } else {
            None
        }
    };
    let ok2 = {
        let r = xao_parse_program_raw(s_wide);
        if al_truthy(&(head(r))) {
            {
                let (of, _sv, _cr) = xao_optimize_program_cert_with_shadow_ex_tl(
                tail(r),
                laws,
                4,
                250,
                None,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                true
            );
                pairp(of)
            }
        } else {
            None
        }
    };
    let ok3 = {
        let r = xao_parse_program_raw(s_match);
        if al_truthy(&(head(r))) {
            {
                let (of, _sv, _cr) = xao_optimize_program_cert_with_shadow_ex_tl(
                tail(r),
                laws,
                4,
                250,
                None,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                true
            );
                pairp(of)
            }
        } else {
            None
        }
    };
    let ok4 = {
        let r = xao_parse_program_raw(s_let);
        if al_truthy(&(head(r))) {
            {
                let (of, _sv, _cr) = xao_optimize_program_cert_with_shadow_ex_tl(
                tail(r),
                laws,
                4,
                250,
                None,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                true
            );
                pairp(of)
            }
        } else {
            None
        }
    };
    let ok5 = {
        let r = xao_parse_program_raw(s_wlist);
        if al_truthy(&(head(r))) {
            {
                let (of, sv, _cr) = xao_optimize_program_cert_with_shadow_ex_tl(
                tail(r),
                laws,
                4,
                250,
                None,
                HashMap::new(),
                HashMap::new(),
                HashMap::new(),
                true
            );
                (
                    pairp(of) &&
                    (
                        (al_at(sv, 1) == 1) &&
                        ((al_at(sv, 2) == 1) && (!(al_truthy(&(xao_str_contains_p(format_sexp(head(of)), "fx+"))))))
                    )
                )
            }
        } else {
            None
        }
    };
    let ok6 = {
        let lm = xao_build_law_map(laws);
        (xao_vstep_match(
            sym("match"),
            vec![sym("match"), sym("x"), vec![0, sym("a")]],
            vec![sym("match"), sym("x"), vec![0, vec![sym("fx+"), sym("a"), 0]]],
            sym("fxadd-zero-r"),
            sym("fwd"),
            lm,
            None,
            HashMap::new(),
            HashMap::new(),
            None
        )).is_none()
    };
    let ok = if al_truthy(&(ok1)) {
        if al_truthy(&(ok2)) {
            if al_truthy(&(ok3)) {
                (if al_truthy(&(ok4)) { (if al_truthy(&(ok5)) { ok6 } else { None }) } else { None })
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    print(concat("  [", (if al_truthy(&(ok)) { "PASS" } else { "FAIL" }), "] hostile-deep-20k-and-wide-100k-no-stack-overflow"));
    ok
}

/// Validate the scratch directory passed to --self-test-in, run the suite, and delete all scratch contents.
// !caps: (!io !fs !exec !actors !try)
pub fn xao_run_self_test_in_guarded(dir: String) -> i64 {
    if al_truthy(&(xao_self_test_dir_ok_p(dir))) {
        let rc = xao_run_self_test_in(dir);
        let cl = sys_exec(vec!["/usr/bin/find", dir, "-mindepth", "1", "-delete"], "");
        rc
    } else {
        xao_err("--self-test-in requires a fresh empty directory owned by you with mode 0700 (and not a symlink); use --self-test")
    }
}

/// Spawn an isolated child --self-test-in process with a private mktemp -d directory and always clean up.
// !caps: (!io !fs !exec)
pub fn xao_run_self_test() -> i64 {
    let ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
            "_",
            "/tmp/alien-opt-test.XXXXXXXX"
        ],
        ""
    );
    let out = nth(1, ex);
    if ((!(head(ex) == 0)) || (out.len() == 0)) {
        xao_err("could not create private optimizer self-test directory")
    } else {
        let tmp_dir = if (al_at(out, -1) == 10) {
            (&out[0..al_wrap((out.len() - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            out
        };
        let child = sys_exec(vec!["/proc/self/exe", "--self-test-in", tmp_dir], "");
        let cleanup = sys_exec(vec!["/usr/bin/rm", "-rf", "--", tmp_dir], "");
        if stringp(nth(1, child)) {
            xao_write_stdout(nth(1, child));
        }
        if (stringp(nth(2, child)) && ((nth(2, child)).len() > 0)) {
            xao_write_stderr(nth(2, child));
        }
        if (!(head(cleanup) == 0)) {
            xao_err("could not remove private optimizer self-test directory")
        } else if (head(child) == 0) {
            0
        } else {
            xao_err(concat("optimizer self-test failed (child exit ", head(child).to_string(), ")"))
        }
    }
}

