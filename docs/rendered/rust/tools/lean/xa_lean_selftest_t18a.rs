// [Alien pure view (rust) | 12 fns, 0 structs | 4 effectful]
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

/// The positive program: the contract's worked examples plus BigInt-versus-i64, lazy and trapping defaults, a
/// closed record pattern that skips a required key, a default visible to its guard and the binding forms.
// local
fn xal_st_t18a_src() -> String {
    concat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n", "(def route ((q Req)) -> i64 (match q\n", "  ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n", "  ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n", "(def describe (v) (match v (nil 0) ((: n i64) n) ((: s str) (len s)) ((record (:path p) &open) (len p))))\n", "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n", "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n", "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n", "(def w (a) (when-some (x a) (+ x 1)))\n", "(def wm (v) (when-match (: s str) v (len s)))\n", "(def k (v) (match v ((: n i64) 1) ((: b int) 2)))\n", "(def lazy (v) (match v ((record (:a :opt x (sym 5)) &open) x) (_ 'later)))\n", "(type R2 (record (:a i64) (:b i64)))\n", "(def cr ((r R2)) -> i64 (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))\n", "(def gd (v) (match v ((record (:t :opt x 5) &open) :when (> x 3) x) (_ 0)))\n", "(data Sh (Circle (r i64)) (Sq (s i64)))\n", "(def sh (v) (match v ((: c Sh) 1) ((: o (? (or str sym))) 2)))\n", "(data Opt (None) (Some (v i64)))\n", "(def u (o) (match o ((Some x) x) (nil 0) ((None) 1)))\n", "(def u5 (o) (match o ((Some x) x) (nil 0)))\n")
}

/// Lean map literal over `(key . value-text)` entries.
// local
fn xal_st_t18a_m(kvs: Val) -> String {
    concat("(AVal.map [", xal_join(
        xal_list_map(
            (|kv| {
                concat("(AVal.sym \"", head(kv), "\", ", tail(kv), ")")
            }),
            kvs
        ),
        ", "
    ), "])")
}

/// Lean string value text.
// local
fn xal_st_t18a_s(x: String) -> String {
    concat("(AVal.str (", xal_lean_bytes(x), "))")
}

/// Positive theorems, each closed by `rfl` (the model evaluates the arms; no unmodelled marker is reached).
// local
fn xal_st_t18a_pos_thms() -> String {
    let get = cons(":method", xal_st_t18a_s("GET"));
    xal_join(
        vec![
            concat("theorem t18a_route1 : route ", xal_st_t18a_m(vec![get, cons(":path", xal_st_t18a_s("/ab"))]), " = AVal.int 5003 := by rfl"),
            concat("theorem t18a_route2 : route ", xal_st_t18a_m(vec![get, cons(":path", xal_st_t18a_s("/ab")), cons(":timeout", "AVal.int 7")]), " = AVal.int 10 := by rfl"),
            concat("theorem t18a_route3 : route ", xal_st_t18a_m(vec![cons(":method", xal_st_t18a_s("POST")), cons(":path", xal_st_t18a_s("/"))]), " = AVal.int 4 := by rfl"),
            "theorem t18a_desc_nil : describe AVal.nil = AVal.int 0 := by rfl",
            "theorem t18a_desc_int : describe (AVal.int 7) = AVal.int 7 := by rfl",
            concat("theorem t18a_desc_str : describe ", xal_st_t18a_s("abc"), " = AVal.int 3 := by rfl"),
            concat("theorem t18a_desc_rec : describe ", xal_st_t18a_m(vec![cons(":path", xal_st_t18a_s("xy")), cons(":z", "AVal.int 1")]), " = AVal.int 2 := by rfl"),
            "theorem t18a_desc_sym : describe (AVal.sym \"q\") = AVal.err \"Match failure\" := by rfl",
            "theorem t18a_desc_big : describe (AVal.int 4611686018427387904) = AVal.err \"Match failure\" := by rfl",
            "theorem t18a_desc_fix_edge : describe (AVal.int 1152921504606846975) = AVal.int 1152921504606846975 := by rfl",
            concat("theorem t18a_f1 : f ", xal_st_t18a_m(vec![cons(":a", "AVal.int 1")]), " = AVal.int 1 := by rfl"),
            concat("theorem t18a_f_closed : f ", xal_st_t18a_m(vec![cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]), " = AVal.sym \"no\" := by rfl"),
            concat("theorem t18a_f_nil : f ", xal_st_t18a_m(vec![cons(":a", "AVal.nil")]), " = AVal.nil := by rfl"),
            "theorem t18a_f_empty : f (AVal.map []) = AVal.sym \"no\" := by rfl",
            concat("theorem t18a_g1 : g ", xal_st_t18a_m(vec![cons(":a", "AVal.int 4"), cons(":q", "AVal.int 0")]), " = AVal.int 8 := by rfl"),
            concat("theorem t18a_g2 : g ", xal_st_t18a_m(vec![cons(":a", xal_st_t18a_s("s"))]), " = AVal.int (-1) := by rfl"),
            "theorem t18a_h1 : h (AVal.int 1) (AVal.int 2) = aList [AVal.int 1, AVal.int 3] := by rfl",
            "theorem t18a_h2 : h AVal.nil (AVal.int 2) = AVal.sym \"none\" := by rfl",
            "theorem t18a_w : w (AVal.int 1) = AVal.int 2 ∧ w AVal.nil = AVal.nil := by constructor <;> rfl",
            concat("theorem t18a_wm : wm ", xal_st_t18a_s("ab"), " = AVal.int 2 ∧ wm (AVal.int 1) = AVal.nil := by constructor <;> rfl"),
            "theorem t18a_k_big : k (AVal.int 1152921504606846976) = AVal.int 2 := by rfl",
            "theorem t18a_k_fix : k (AVal.int (-1152921504606846976)) = AVal.int 1 := by rfl",
            concat("theorem t18a_lazy_present : lazy ", xal_st_t18a_m(vec![cons(":a", "AVal.int 3")]), " = AVal.int 3 := by rfl"),
            "theorem t18a_trap_absent : lazy (AVal.map []) = AVal.err \"type\" := by rfl",
            concat("theorem t18a_cr : cr ", xal_st_t18a_m(vec![cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]), " = AVal.int 2 := by rfl"),
            "theorem t18a_gd_dflt : gd (AVal.map []) = AVal.int 5 := by rfl",
            concat("theorem t18a_gd_guard : gd ", xal_st_t18a_m(vec![cons(":t", "AVal.int 1")]), " = AVal.int 0 := by rfl"),
            "theorem t18a_u : u AVal.nil = AVal.int 0 ∧ u (AVal.vec [AVal.err \"__data_3:opt:some\", AVal.int 3]) = AVal.int 3 ∧ u (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.int 1 := by refine ⟨?_, ?_, ?_⟩ <;> rfl",
            "theorem t18a_u5 : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.err \"Match failure\" := by rfl",
            concat("theorem t18a_sh : sh ", xal_st_t18a_s("x"), " = AVal.int 2 ∧ sh AVal.nil = AVal.int 2 ∧ sh (AVal.int 1) = AVal.err \"Match failure\" := by refine ⟨?_, ?_, ?_⟩ <;> rfl")
        ],
        "\n"
    )
}

/// Number of positive theorems in xal-st-t18a-pos-thms.
// local
fn xal_st_t18a_pos_count() -> i64 {
    30
}

/// Kernel negatives: each false claim, appended alone to the extracted program, must be refuted (`simp` reduces it
/// to an unsolved `False`).
// local
fn xal_st_t18a_neg_thms() -> Val {
    vec![
        "theorem t18a_neg_fix61 : k (AVal.int 1152921504606846976) = AVal.int 1 := by simp [k]",
        "theorem t18a_neg_desc : describe (AVal.int 1152921504606846976) = AVal.int 1152921504606846976 := by simp [describe]",
        "theorem t18a_neg_trap : lazy (AVal.map []) = AVal.sym \"later\" := by simp [lazy]",
        concat("theorem t18a_neg_lazy : lazy ", xal_st_t18a_m(vec![cons(":a", "AVal.int 3")]), " = AVal.err \"type\" := by simp [lazy]"),
        concat("theorem t18a_neg_closed : cr ", xal_st_t18a_m(vec![cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]), " = AVal.int 1 := by simp [cr]"),
        concat("theorem t18a_neg_f : f ", xal_st_t18a_m(vec![cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]), " = AVal.int 1 := by simp [f]"),
        "theorem t18a_neg_fall : describe (AVal.sym \"q\") = AVal.nil := by simp [describe]",
        "theorem t18a_neg_adt_fall : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.nil := by simp [u5]"
    ]
}

/// Programs that must be rejected at extraction, each for its own reason: `(source . message-substring)`.
// local
fn xal_st_t18a_extract_negs() -> Val {
    vec![
        cons("(def f (v) (match v ((: g fn) 1) (_ 0)))", "Unmodelled type pattern fn"),
        cons("(def f (v) (match v ((: g slice) 1) (_ 0)))", "Unmodelled type pattern slice"),
        cons("(def f (v) (match v ((: g pid) 1) (_ 0)))", "Unmodelled type pattern pid"),
        cons("(def f (v) (match v ((: g future) 1) (_ 0)))", "Unmodelled type pattern future"),
        cons("(def f (v) (match v ((: g (fn (i64) i64)) 1) (_ 0)))", "Unmodelled type pattern (fn"),
        cons(
            "(def (f a) ((v a)) -> i64 (match v ((: x a) 1) (_ 0)))",
            "Match error: type pattern cannot test a"
        ),
        cons(
            "(def f (v) (match v ((: x NoSuchType) 1) (_ 0)))",
            "Match error: type pattern cannot test nosuchtype"
        ),
        cons(
            "(type P (i64 p (> p 0))) (def f (v) (match v ((: x P) 1) (_ 0)))",
            "Unmodelled type pattern p"
        ),
        cons(
            "(type R (record (:a i64))) (def f (v) (match v ((: x R) 1) (_ 0)))",
            "Unmodelled type pattern r"
        ),
        cons(
            "(def f (v) (match v ((record (a x)) 1) (_ 0)))",
            "Match error: record pattern key must be a keyword symbol, got a"
        ),
        cons(
            "(def f (v) (match v ((record (:a x) (:a y)) 1) (_ 0)))",
            "Match error: duplicate record pattern key :a"
        ),
        cons(
            "(def f (v) (match v ((record (:a x y z q)) 1) (_ 0)))",
            "Match error: malformed record field pattern (:a x y z q)"
        ),
        cons(
            "(def f (v) (match v ((record (:a :opt (cons x y) 1)) 1) (_ 0)))",
            "needs a binder or _ (a refutable pattern cannot follow a default)"
        ),
        cons(
            "(def f (v) (match v ((record (:t)) 1) (_ 0)))",
            "Match error: record pattern pun (:t) cannot bind t; write (:t name)"
        ),
        cons(
            "(def f (v) (match v ((or (record (:a :opt x 1)) (record (:b x))) 1) (_ 0)))",
            "defaults are not allowed inside an or pattern"
        ),
        cons(
            "(def f (v) (match v ((record &open (:a x)) 1) (_ 0)))",
            "Match error: &open must end a record pattern"
        ),
        cons(
            "(def f (v) (match v ((: x) 1) (_ 0)))",
            "Match error: type pattern expects (: pattern type), got (: x)"
        ),
        cons(
            "(def f (a) (if-some (1 a) 1 0))",
            "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"
        ),
        cons("(def f (a) (if-some (x a) 1 0 2))", "if-some: expected at most 1 else expression"),
        cons("(def f (a) (if-match x a))", "if-match: expected (if-match pattern expr then [else])"),
        cons("(def f (a) (when-match x))", "when-match: expected (when-match pattern expr body ...)"),
        cons("(def f (m) (match m ((record (:a x) (:b :opt y x)) 1) (_ 0)))", "a default names x"),
        cons("(def f (a) (let ((__xt18a_g0_0 a)) 1))", "Reserved extractor name")
    ]
}

/// Every extraction negative is rejected with its expected message; returns `(cons ok count-or-detail)`.
// local
fn xal_st_t18a_rejects(cases: Val, n: i64) -> Val {
    if cases.is_none() {
        cons(true, n)
    } else {
        let pr = xal_parse_lisp(head(head(cases)));
        if head(pr).is_none() {
            cons(None, concat("unparsable negative: ", head(head(cases))))
        } else {
            let (ok, msg, _dc, _lc) = xal_translate_program(tail(pr), "T18aReject");
            if al_truthy(&(ok)) {
                cons(None, concat("accepted: ", head(head(cases))))
            } else if (!(al_truthy(&(xal_str_contains_p(msg, tail(head(cases))))))) {
                cons(None, concat("wrong reason (", msg, ") for: ", head(head(cases))))
            } else {
                xal_st_t18a_rejects(tail(cases), al_wrap((n + 1)))
            }
        }
    }
}

/// Write each kernel negative as its own Lean file; returns `(cons jobs keys)`.
// local
// !caps: !fs
fn xal_st_t18a_write_negs(negs: Val, code: String, tmp_dir: String, i: i64, jobs: Val, keys: Val) -> Val {
    if negs.is_none() {
        cons(reverse(jobs), reverse(keys))
    } else {
        let key = concat("t18a_neg_", i.to_string());
        let p = concat(tmp_dir, "/", key, ".lean");
        write_file(p, xal_st_t15_insert(code, "T18aTest", head(negs)));
        xal_st_t18a_write_negs(tail(negs), code, tmp_dir, al_wrap((i + 1)), cons(vec![key, p], jobs), cons(cons(key, p), keys))
    }
}

/// Prepares the Wave-T18A suite: extraction-time rejections, the positive file and one file per kernel negative.
// !caps: !fs
pub fn xal_st_prep_t18a(lean_bin: Val, tmp_dir: Val, use_pre: Val) -> Val {
    let rj = xal_st_t18a_rejects(xal_st_t18a_extract_negs(), 0);
    let pres = xal_parse_lisp(xal_st_t18a_src());
    if head(rj).is_none() {
        vec![sym("done"), None, tail(rj)]
    } else if head(pres).is_none() {
        vec![sym("done"), None, tail(pres)]
    } else if lean_bin.is_none() {
        vec![sym("skip")]
    } else {
        let (ok, code, dcnt, _lcnt) = xal_translate_program_opts(tail(pres), "T18aTest", use_pre);
        if ok.is_none() {
            vec![sym("done"), None, concat("T18A positive suite failed to extract: ", code)]
        } else {
            let p = concat(tmp_dir, "/t18a_patterns.lean");
            let full = xal_st_t15_insert(code, "T18aTest", xal_st_t18a_pos_thms());
            let has_model = if al_truthy(&(xal_str_contains_p(code, "aIsFix61 __xal_m"))) {
                if al_truthy(&(xal_str_contains_p(code, "aMapHasB __xal_m (AVal.sym \":timeout\")"))) {
                    if al_truthy(&(xal_str_contains_p(code, "if aIsErr __xal_t18d0 then __xal_t18d0 else"))) {
                        if al_truthy(&(xal_str_contains_p(code, "(AVal.err \"Match failure\")"))) {
                            xal_str_contains_p(code, "aMapLenN __xal_m =")
                        } else {
                            None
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
            let no_sorry_src = (!(al_truthy(&(xal_str_contains_p(full, "sorry")))));
            let nr = {
                write_file(p, full);
                xal_st_t18a_write_negs(xal_st_t18a_neg_thms(), code, tmp_dir, 0, None, None)
            };
            vec![
                sym("run"),
                cons(vec!["t18a_patterns", p], head(nr)),
                vec![p, dcnt, tail(rj), no_sorry_src, has_model, tail(nr)]
            ]
        }
    }
}

/// True when every kernel negative was refuted: non-zero exit with `simp` reducing the false claim to `False`.
// local
// !caps: !exec
fn xal_st_t18a_refuted_p(lean_bin: Val, tmp_dir: Val, res_map: Val, keys: Val, use_pre: Val) -> Val {
    if keys.is_none() {
        true
    } else {
        let ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, head(head(keys)), tail(head(keys)), use_pre);
        let both = concat(nth(1, ex), "\n", nth(2, ex));
        if (!(nth(0, ex) == 0)) {
            if al_truthy(&(xal_str_contains_p(both, "unsolved goals"))) {
                if al_truthy(&(xal_str_contains_p(both, "⊢ False"))) {
                    if (!(al_truthy(&(xal_str_contains_p(both, "sorry"))))) {
                        xal_st_t18a_refuted_p(lean_bin, tmp_dir, res_map, tail(keys), use_pre)
                    } else {
                        None
                    }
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
}

/// Checks the live Lean results for the Wave-T18A suite.
// !caps: (!io !exec)
pub fn xal_st_finish_t18a(lean_bin: Val, tmp_dir: Val, prep: Val, res_map: Val, use_pre: Val) -> Val {
    let tag = al_at(prep, 0);
    if al_eq(tag, sym("skip")) {
        xal_st_skip("t18a-patterns-lean4")
    } else if al_eq(tag, sym("done")) {
        xal_st_report("t18a-patterns-lean4", al_at(prep, 1), al_at(prep, 2))
    } else {
        let st = al_at(prep, 2);
        let ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "t18a_patterns", al_at(st, 0), use_pre);
        let out = nth(1, ex);
        let err = nth(2, ex);
        let no_sorry_ax = xal_st_no_sorry_ax_p(out, err);
        let no_warn = xal_st_no_warn_p(out, err);
        let kern_ok = xal_st_t18a_refuted_p(lean_bin, tmp_dir, res_map, al_at(st, 5), use_pre);
        let pass = if (nth(0, ex) == 0) {
            if al_truthy(&(al_at(st, 3))) {
                if al_truthy(&(no_sorry_ax)) {
                    if al_truthy(&(no_warn)) {
                        (if al_truthy(&(al_at(st, 4))) { kern_ok } else { None })
                    } else {
                        None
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
        xal_st_report(
            "t18a-patterns-lean4",
            pass,
            if al_truthy(&(pass)) {
                concat("exit=0 sorry=0 sorryAx=0 warnings=0 defuns=", (al_at(st, 1)).to_string(), " positive_theorems=", xal_st_t18a_pos_count().to_string(), " kernel_refuted=", (xal_proper_list_len(al_at(st, 5))).to_string(), " extract_rejected=", (al_at(st, 2)).to_string())
            } else {
                concat("rc=", (nth(0, ex)).to_string(), " warn_ok=", (if al_truthy(&(no_warn)) { "t" } else { "nil" }), " has_model=", (if al_truthy(&(al_at(st, 4))) { "t" } else { "nil" }), " kernel_refuted=", (if al_truthy(&(kern_ok)) { "t" } else { "nil" }), " err=", err, " out=", out)
            }
        )
    }
}

