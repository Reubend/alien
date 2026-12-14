// [Alien pure view (rust) | 53 fns, 0 structs | 48 effectful]
// effects: sys-exec=24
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

/// Extract every `;` comment outside literals, skipping whole whitespace and atom runs.
// local
fn xaf_collect_cmts_loop(s: String, i: i64, n: i64, acc: XafStrlist) -> XafStrlist {
    let p = bytes_skip_ws(s, i);
    if (p >= n) {
        reverse(acc)
    } else {
        let c = al_at(s, p);
        if (c == 59) {
            let nl = bytes_find_byte(s, p, 10);
            let end = (if (nl < 0) { n } else { nl });
            let txt = xaf_trim_right((&s[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
            let nxt = (if (nl < 0) { n } else { al_wrap((nl + 1)) });
            xaf_collect_cmts_loop(s, nxt, n, cons(txt, acc))
        } else if ((c == 34) || (c == 124)) {
            let (ok, end, ls) = xaf_skip_lit_loop(s, al_wrap((p + 1)), n, c, 0);
            if al_truthy(&(ok)) {
                xaf_collect_cmts_loop(s, end, n, acc)
            } else {
                reverse(acc)
            }
        } else if al_truthy(&(xaf_splice_at_p(s, p, n))) {
            xaf_collect_cmts_loop(s, al_wrap((p + 2)), n, acc)
        } else {
            let end = bytes_scan_atom(s, p);
            xaf_collect_cmts_loop(s, (if (p == end) { al_wrap((p + 1)) } else { end }), n, acc)
        }
    }
}

/// Verify that formatting neither dropped, altered, nor reordered any shebang line or comment.
pub fn xaf_check_comments_preserved(before: String, after: String) -> bool {
    if (before == after) {
        true
    } else {
        {
            let sb_b = xaf_shebang_end(before);
            let sb_a = xaf_shebang_end(after);
            (
                ((&before[0..sb_b] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == (&after[0..sb_a] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) &&
                (xaf_collect_cmts_loop(before, sb_b, before.len(), None) == xaf_collect_cmts_loop(after, sb_a, after.len(), None))
            )
        }
    }
}

/// Self-test assertion checking exact formatted output, lossless comment preservation, and idempotency.
// !caps: !io
pub fn xaf_st_case(name: String, src: String, expected: String, flags: Vec<Val>) -> bool {
    let (ok, chg, out) = xaf_format_source(src, flags);
    if ok.is_none() {
        print(concat("[FAIL] ", name, ": parse error: ", chg));
        None
    } else if (!(out == expected)) {
        print(concat("[FAIL] ", name, "\n  expected:\n", expected, "\n  got:\n", out));
        None
    } else if (!(al_truthy(&(xaf_check_comments_preserved(src, out))))) {
        print(concat("[FAIL] ", name, ": comment mismatch"));
        None
    } else if (!(al_eq((!al_truthy(&(chg))), (src == out)))) {
        print(concat("[FAIL] ", name, ": change flag disagrees with the output bytes"));
        None
    } else {
        let (ok2, chg2, out2) = xaf_format_source(out, flags);
        if (ok2.is_none() || al_truthy(&(chg2)) || (!(out2 == out))) {
            print(concat("[FAIL] ", name, ": not idempotent\n", out2));
            None
        } else {
            print(concat("  [PASS] ", name));
            true
        }
    }
}

/// Self-test assertion verifying parse success, comment preservation, and idempotency without pinning exact layout.
// !caps: !io
pub fn xaf_st_cmt_ok(name: String, src: String, flags: Vec<Val>) -> bool {
    let (ok, chg, out) = xaf_format_source(src, flags);
    if ok.is_none() {
        print(concat("[FAIL] ", name, ": parse error: ", chg));
        None
    } else if (!(al_truthy(&(xaf_check_comments_preserved(src, out))))) {
        print(concat("[FAIL] ", name, ": comment mismatch\n  got:\n", out));
        None
    } else {
        let (ok2, chg2, out2) = xaf_format_source(out, flags);
        if (ok2.is_none() || al_truthy(&(chg2)) || (!(out2 == out))) {
            print(concat("[FAIL] ", name, ": not idempotent\n  out1:\n", out, "\n  out2:\n", out2));
            None
        } else {
            print(concat("  [PASS] ", name));
            true
        }
    }
}

/// Self-test assertion verifying that malformed source is cleanly rejected by the parser.
// !caps: !io
pub fn xaf_st_parse_err(name: String, src: String, flags: Vec<Val>) -> bool {
    let (ok, chg, out) = xaf_format_source(src, flags);
    if ok.is_none() {
        print(concat("  [PASS] ", name));
        true
    } else {
        print(concat("[FAIL] ", name, ": expected parse error, got ok"));
        None
    }
}

/// Self-test suite covering Tier 1 (`when`/`unless`/`when-let`/`if-let`) and Tier 2 template macro folding.
// !caps: (!io !fs !exec)
pub fn xaf_run_fold_self_tests() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    xaf_all_pass(
        xaf_st_case("fold-t1-when-single", "(import macros)\n(def f (x)\n  (if (> x 0)\n    (print x)\n    nil))\n", "(import macros)\n(def f (x)\n  (when (> x 0) (print x)))\n", all_fold),
        xaf_st_case("fold-t1-when-progn", "(import macros)\n(def f (x)\n  (if (> x 0)\n    (progn\n      (a x)\n      (b x))\n    nil))\n", "(import macros)\n(def f (x)\n  (when (> x 0)\n    (a x)\n    (b x)))\n", all_fold),
        xaf_st_case("fold-t1-unless-single", "(import macros)\n(def f (x)\n  (if (= x 0)\n    nil\n    (print x)))\n", "(import macros)\n(def f (x)\n  (unless (= x 0) (print x)))\n", all_fold),
        xaf_st_case("fold-t1-unless-progn", "(import macros)\n(def f (x)\n  (if (= x 0)\n    nil\n    (progn\n      (a x)\n      (b x))))\n", "(import macros)\n(def f (x)\n  (unless (= x 0)\n    (a x)\n    (b x)))\n", all_fold),
        xaf_st_case("fold-t1-when-let-single", "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (+ v 1)\n      nil)))\n", "(import macros)\n(def f (m k)\n  (when-let (v (get m k)) (+ v 1)))\n", all_fold),
        xaf_st_case("fold-t1-when-let-progn", "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (progn\n        (print v)\n        (+ v 1))\n      nil)))\n", "(import macros)\n(def f (m k)\n  (when-let (v (get m k))\n    (print v)\n    (+ v 1)))\n", all_fold),
        xaf_st_case("fold-t1-if-let", "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v\n      (+ v 1)\n      0)))\n", "(import macros)\n(def f (m k)\n  (if-let (v (get m k))\n    (+ v 1)\n    0))\n", all_fold),
        xaf_st_case("fold-t1-qualified-alias", "(import macros :as m)\n(def f (a b tbl k)\n  (list\n    (if a (g1) nil)\n    (if b nil (g2))\n    (let ((v (get tbl k)))\n      (if v (+ v 1) nil))\n    (let ((w (get tbl k)))\n      (if w (+ w 2) 0))))\n", "(import macros :as m)\n(def f (a b tbl k)\n  (list (m/when a (g1))\n    (m/unless b (g2))\n    (m/when-let (v (get tbl k)) (+ v 1))\n    (m/if-let (w (get tbl k))\n      (+ w 2)\n      0)))\n", all_fold),
        xaf_st_case("fold-t1-only-filter", "(import macros :only (when))\n(def f (a b m k)\n  (list\n    (if a 1 nil)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n", "(import macros :only (when))\n(def f (a b m k)\n  (list (when a 1)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n", all_fold),
        xaf_st_unchanged(
            "fold-t1-default-flag-off",
            "(import macros)\n(def f (a m k)\n  (list\n    (if a 1 nil)\n    (let ((v (get m k)))\n      (if v (+ v 1) 0))))\n",
            all
        ),
        xaf_st_unchanged(
            "fold-t1-no-import-macros",
            "(def f (a b m k)\n  (list\n    (if a 1 nil)\n    (if b nil 2)\n    (let ((v (get m k)))\n      (if v (+ v 1) nil))\n    (let ((w (get m k)))\n      (if w (+ w 1) 0))))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "fold-t1-if-let-free-in-else-blocked",
            "(import macros)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) (list v))))\n",
            all_fold
        ),
        xaf_st_case("fold-t1-shadowed-blocked", "(import macros)\n(def unless (a b) b)\n(def f1 (when x)\n  (if x 1 nil))\n(def f2 (if x)\n  (if x 1 nil))\n(def f3 (let m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) 0)))\n(def f4 (progn x)\n  (if x (progn 1 2) nil))\n(def f5 (x a)\n  (match x\n    ((Mk when) (if a 1 nil))))\n(def f6 (x)\n  (if x nil 42))\n", "(import macros)\n(def unless (a b) b)\n(def f1 (when x)\n  (if x 1 nil))\n(def f2 (if x)\n  (if x 1 nil))\n(def f3 (let m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) 0)))\n(def f4 (progn x)\n  (when x (progn 1 2)))\n(def f5 (x a)\n  (match x\n    ((Mk when) (if a 1 nil))))\n(def f6 (x)\n  (if x nil 42))\n", all_fold),
        xaf_st_unchanged(
            "fold-t1-skip-quote-contract-defmacro-vec",
            "(import macros)\n(defmacro my-m (c)\n  `(if ,c 1 nil))\n(def f ((x int)) -> int\n  (requires (if (> x 0) t nil))\n  (ensures (if (> result 0) t nil))\n  (list '(if x 1 nil) #((if x 1 nil))))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "fold-t1-comment-in-discarded-wrapper",
            "(import macros)\n(def f (c m k)\n  (list\n    (if c\n      (a)\n      ;; keep-else-cmt\n      nil)\n    (if c (a) nil ; keep-eol\n      )\n    (let ((v (get m k))) ; keep-bnds-eol\n      (if v (+ v 1) 0))))\n",
            all_fold
        ),
        xaf_st_case("fold-t1-nested-compose-idempotent", "(import macros)\n(def f (a b)\n  (let ((v (if a 1 nil)))\n    (if v\n      (progn\n        (if b nil 2)\n        (let ((x 1))\n          (let ((y 2))\n            (+ v x y))))\n      nil)))\n", "(import macros)\n(def f (a b)\n  (when-let (v (when a 1))\n    (unless b 2)\n    (let* ((x 1)\n           (y 2))\n      (+ v x y))))\n", all_fold),
        xaf_st_case("fold-t2-1arg-and-2arg", "(defmacro inc1 (x)\n  `(+ ,x 1))\n(defmacro add-mul (a b)\n  `(+ (* ,a 2) ,b))\n(def f (n y)\n  (list (+ n 1) (+ (* n 2) (+ y 1))))\n", "(defmacro inc1 (x)\n  `(+ ,x 1))\n(defmacro add-mul (a b)\n  `(+ (* ,a 2) ,b))\n(def f (n y)\n  (list (inc1 n) (add-mul n (inc1 y))))\n", all_fold),
        xaf_st_case("fold-t2-repeated-param-pure-vs-impure", "(defmacro sq (x)\n  `(* ,x ,x))\n(def f (a)\n  (list (* (+ a 1) (+ a 1)) (* (next-id) (next-id))))\n", "(defmacro sq (x)\n  `(* ,x ,x))\n(def f (a)\n  (list (sq (+ a 1)) (* (next-id) (next-id))))\n", all_fold),
        xaf_st_case("fold-t2-keeps-typed-binder-arguments", "(defmacro bind-some (v init) `(let ((,v ,init)) (+ (* 100 2) 500)))\n(def demo (n) (let (((x i64) n)) (+ (* 100 2) 500)))\n", "(defmacro bind-some (v init) `(let ((,v ,init)) (+ (* 100 2) 500)))\n(def demo (n)\n  (bind-some (x i64) n))\n", all_fold),
        xaf_st_unchanged(
            "fold-t2-keeps-special-form-head-under-shadowing",
            "(defmacro guarded-lambda (value) `(lambda (fn#) (list (fn# t 120 232) (+ ,value 99) 130)))\n(def demo (n)\n  (lambda (if) (list (if t 120 232) (+ n 99) 130)))\n",
            all_fold
        ),
        xaf_st_case("fold-t2-auto-gensym", "(defmacro dbl-let (x)\n  `(let ((tmp# ,x))\n     (+ tmp# tmp#)))\n(def f (y)\n  (let ((v (compute y)))\n    (+ v v)))\n", "(defmacro dbl-let (x)\n  `(let ((tmp# ,x))\n     (+ tmp# tmp#)))\n(def f (y)\n  (dbl-let (compute y)))\n", all_fold),
        xaf_st_case("fold-t2-auto-gensym-capture-blocked", "(defmacro let-plus (x body)\n  `(let ((tmp# ,x))\n     (+ tmp# ,body)))\n(def f (y)\n  (list\n    (let ((v 10))\n      (+ v (+ v 1)))\n    (let ((v 10))\n      (+ v (+ y 1)))))\n", "(defmacro let-plus (x body)\n  `(let ((tmp# ,x))\n     (+ tmp# ,body)))\n(def f (y)\n  (list\n    (let ((v 10))\n      (+ v (+ v 1)))\n    (let-plus 10 (+ y 1))))\n", all_fold),
        xaf_st_unchanged(
            "fold-t2-shadowed-macro-and-head-blocked",
            "(defmacro inc1 (x)\n  `(+ ,x 1))\n(def f (inc1 n)\n  (+ n 1))\n(def g (+ n)\n  (+ n 1))\n",
            all_fold
        ),
        xaf_st_cmt_ok("fold-t2-wrapper-comment-preserved", "(defmacro inc1 (x)\n  `(+ ,x 1))\n(def f (a b)\n  (list\n    (+ a ; keep-wrapper-cmt\n       1)\n    (+ (* a ; inside-arg\n          b)\n       1)))\n", all_fold),
        xaf_st_unchanged(
            "fold-t1-fail-closed-except-and-local-macros",
            "(import macros :except (when))\n(def f (x)\n  (if x 1 nil))\n",
            all_fold
        ),
        xaf_st_case("fold-t1-module-scoping", "(import macros)\n(module m1\n  (def f (x)\n    (if x 1 nil)))\n(module m2\n  (import macros :as mm)\n  (def g (x)\n    (if x 1 nil)))\n(def top (x)\n  (if x 1 nil))\n", "(import macros)\n(module m1\n  (def f (x)\n    (if x 1 nil)))\n(module m2\n  (import macros :as mm)\n  (def g (x)\n    (mm/when x 1)))\n(def top (x)\n  (when x 1))\n", all_fold),
        xaf_st_unchanged(
            "fold-t1-invalid-binders-blocked",
            "(import macros)\n(def f (m k)\n  (list\n    (let (((v int) (get m k)))\n      (if v (+ v 1) 0))\n    (let ((__xa_v (get m k)))\n      (if __xa_v (+ __xa_v 1) 0))))\n",
            all_fold
        ),
        xaf_st_case("fold-t2-gs-bijection-and-literal-collision", "(defmacro pair-add (x y)\n  `(let ((a# ,x) (b# ,y))\n     (+ a# b#)))\n(defmacro add-y (x)\n  `(let ((tmp# ,x))\n     (+ tmp# y)))\n(def f (y)\n  (list\n    (let ((u 1) (v 2))\n      (+ u v))\n    (let ((y 10))\n      (+ y y))\n    (let ((v 10))\n      (+ v y))))\n", "(defmacro pair-add (x y)\n  `(let ((a# ,x) (b# ,y))\n     (+ a# b#)))\n(defmacro add-y (x)\n  `(let ((tmp# ,x))\n     (+ tmp# y)))\n(def f (y)\n  (list (pair-add 1 2)\n    (let ((y 10))\n      (+ y y))\n    (add-y 10)))\n", all_fold),
        xaf_st_unchanged(
            "fold-t2-invalid-templates-and-cmt-reorder-blocked",
            "(defmacro bad-rest (x &rest ys) `(+ ,x 1))\n(defmacro bad-spl (xs) `(list ,@xs))\n(defmacro bad-unused (x y) `(+ ,x 1))\n(defmacro bad-gs (x) `(+ free# ,x))\n(defmacro dup (x) `(+ ,x 1))\n(defmacro dup (x) `(+ ,x 2))\n(defmacro rev-sub (a b) `(- ,b ,a))\n(def f (x y)\n  (list (+ x 1) (+ x 2)\n    (- (+ x ; c1\n          1)\n       (+ y ; c2\n          2))))\n",
            all_fold
        )
    )
}

/// Count non-overlapping occurrences of a substring to verify folded macro call counts in tests.
pub fn xaf_st_count_substr(hay: Val, needle: Val, pos: Val, acc: Val) -> Val {
    let hit = string_find(hay, needle, pos);
    if (hit < 0) {
        acc
    } else {
        xaf_st_count_substr(hay, needle, al_wrap((hit + needle.len())), al_wrap((acc + 1)))
    }
}

/// Self-test helper verifying macro discovery, expected match/arity stats, round-trip folding, and idempotency.
// !caps: !io
pub fn xaf_st_disc_roundtrip(name: Val, src: Val, dcfg: Val, exp_matches: Val, exp_arity: Val, req_substr: Val) -> Val {
    let (ok, out, top) = xaf_discover_sources(vec![cons("test.aln", src)], dcfg);
    if ok.is_none() {
        print(concat("[FAIL] ", name, ": discover error: ", out));
        None
    } else if top.is_none() {
        print(concat("[FAIL] ", name, ": no candidates discovered\n", out));
        None
    } else {
        let c0 = head(top);
        let gain = al_at(c0, 0);
        let matches = al_at(c0, 1);
        let arity = al_at(c0, 2);
        let pfx = al_at(dcfg, 1);
        let mcall = concat("(", pfx, "1 ");
        let combined = concat(out, "\n\n", src);
        let all_fold = if al_truthy(&(al_at(dcfg, 4))) {
            vec![None, None, None, None, true, true]
        } else {
            vec![true, true, true, true, true, None]
        };
        if (!(matches == exp_matches)) {
            print(concat("[FAIL] ", name, ": expected matches=", exp_matches.to_string(), " got ", matches.to_string(), "\n", out));
            None
        } else if (!(arity == exp_arity)) {
            print(concat("[FAIL] ", name, ": expected arity=", exp_arity.to_string(), " got ", arity.to_string(), "\n", out));
            None
        } else if (gain <= 0) {
            print(concat("[FAIL] ", name, ": expected gain>0 got ", gain.to_string()));
            None
        } else if ((req_substr.len() > 0) && (string_find(out, req_substr, 0) < 0)) {
            print(concat("[FAIL] ", name, ": missing '", req_substr, "' in:\n", out));
            None
        } else {
            let (fok, fchg, fout) = xaf_format_source(combined, all_fold);
            if (fok.is_none() || fchg.is_none()) {
                print(concat("[FAIL] ", name, ": fold-macros failed or made no change\n", out));
                None
            } else if (!(xaf_st_count_substr(fout, mcall, 0, 0) == exp_matches)) {
                print(concat("[FAIL] ", name, ": expected ", exp_matches.to_string(), " folded calls, got:\n", fout));
                None
            } else if (!(al_truthy(&(xaf_check_comments_preserved(combined, fout))))) {
                print(concat("[FAIL] ", name, ": comment drift during fold"));
                None
            } else {
                let (fok2, fchg2, fout2) = xaf_format_source(fout, all_fold);
                if (fok2.is_none() || (!(fout2 == fout))) {
                    print(concat("[FAIL] ", name, ": fold not idempotent"));
                    None
                } else {
                    print(concat("  [PASS] ", name));
                    true
                }
            }
        }
    }
}

/// Self-test suite covering LGG discovery, purity-safe collapsing, scoped holes, tie-breaking, and guards.
// !caps: (!io !fs !exec)
pub fn xaf_run_discover_self_tests() -> Val {
    let dcfg1 = vec![true, "auto-mac-", 10, 1, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    let higher = vec![true, "auto-mac-", 1, 1, true];
    xaf_all_pass(
        xaf_st_disc_roundtrip("discover-pure-pattern-and-fold", "(def f (a b c d)\n  ;; keep-fn-cmt\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))))\n", dcfg1, 4, 1, "(defmacro auto-mac-1 (p0)"),
        xaf_st_disc_roundtrip("discover-auto-gensym-let-and-fold", "(def g (x y z w)\n  ;; keep-let-cmt\n  (list\n    (let ((a (f1 x))) (if (null a) 0 (+ a 1)))\n    (let ((b (f2 y))) (if (null b) 0 (+ b 1)))\n    (let ((c (f3 z))) (if (null c) 0 (+ c 1)))\n    (let ((d (f4 w))) (if (null d) 0 (+ d 1)))))\n", dcfg1, 4, 1, "v0#"),
        xaf_st_disc_roundtrip("discover-impure-no-merge", "(def h (x y z w)\n  (list\n    (if (eq (tick1 x) 0) (+ (tick1 x) 1) -1)\n    (if (eq (tick2 y) 0) (+ (tick2 y) 1) -1)\n    (if (eq (tick3 z) 0) (+ (tick3 z) 1) -1)\n    (if (eq (tick4 w) 0) (+ (tick4 w) 1) -1)))\n", dcfg1, 4, 2, "(defmacro auto-mac-1 (p0 p1)"),
        xaf_st_disc_roundtrip("discover-pure-repeated-param-merge", "(def p (x y z w)\n  (list\n    (if (eq (+ x 1) 0) (* (+ x 1) 2) -1)\n    (if (eq (- y 2) 0) (* (- y 2) 2) -1)\n    (if (eq (* z 3) 0) (* (* z 3) 2) -1)\n    (if (eq (fx+ w 4) 0) (* (fx+ w 4) 2) -1)))\n", dcfg1, 4, 1, "(defmacro auto-mac-1 (p0)"),
        xaf_st_disc_roundtrip("discover-scoped-let-hole", "(def demo ()\n  (list\n    (let ((a (list 1 2 3)))\n      (if (and (pairp a) (pairp (cdr a)))\n        (list 'ok (car a) (len a) (+ (len a) 1))\n        (list 'empty nil 0 0)))\n    (let ((b (list 4 5 6)))\n      (if (and (pairp b) (pairp (cdr b)))\n        (list 'ok (car b) (len b) (len (reverse b)))\n        (list 'empty nil 0 0)))\n    (let ((c (list 7 8 9)))\n      (if (and (pairp c) (pairp (cdr c)))\n        (list 'ok (car c) (len c) (* (len c) 2))\n        (list 'empty nil 0 0)))\n    (let ((d (list 10 11 12)))\n      (if (and (pairp d) (pairp (cdr d)))\n        (list 'ok (car d) (len d) (car (reverse d)))\n        (list 'empty nil 0 0)))))\n", higher, 4, 5, "(let ((,b0"),
        xaf_st_disc_roundtrip("discover-scoped-lambda-hole", "(def f ()\n  (list\n    (lambda (a) (if (and (pairp a) (pairp (cdr a))) (list 'ok (car a) (len a) (+ (len a) 1)) (list 'empty nil 0 0)))\n    (lambda (b) (if (and (pairp b) (pairp (cdr b))) (list 'ok (car b) (len b) (len (reverse b))) (list 'empty nil 0 0)))\n    (lambda (c) (if (and (pairp c) (pairp (cdr c))) (list 'ok (car c) (len c) (* (len c) 2)) (list 'empty nil 0 0)))\n    (lambda (d) (if (and (pairp d) (pairp (cdr d))) (list 'ok (car d) (len d) (car (reverse d))) (list 'empty nil 0 0)))))\n", higher, 4, 2, "(lambda (,b0)"),
        xaf_st_disc_roundtrip("discover-refine-outlier-bucket", "(def demo (x y z w)\n  (list\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr x))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr y))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (fx* (len (reverse (cdr z))) 4) 10) 20) 30) 41)\n    (mod (* (+ (fx+ (mod w 8) 10) 20) 30) 41)))\n", higher, 3, 1, "(mod (* (+ (fx+ (fx* (len (reverse (cdr ,p0)))"),
        xaf_st_disc_roundtrip("discover-fold-before-formatting", "(def demo (a b c d)\n  (list (if (pairp a) (if (pairp (cdr a)) (+ (len a) 1) 0) 0)\n        (if (pairp b) (if (pairp (cdr b)) (+ (len b) 1) 0) 0)\n        (if (pairp c) (if (pairp (cdr c)) (+ (len c) 1) 0) 0)\n        (if (pairp d) (if (pairp (cdr d)) (+ (len d) 1) 0) 0)))\n", higher, 4, 1, "(if (pairp ,p0)"),
        xaf_st_disc_roundtrip("discover-fold-excludes-shadowing", "(defvar z 2)\n(def demo (a b c d)\n  (list (if (pairp a) (+ (len a) z) (car (cons z a)))\n        (if (pairp b) (+ (len b) z) (car (cons z b)))\n        (if (pairp c) (+ (len c) z) (car (cons z c)))\n        (let ((z 9))\n          (if (pairp d) (+ (len d) z) (car (cons z d))))))\n", higher, 3, 1, "(+ (len ,p0) z)"),
        {
            let src = "(import external)\n(def demo (a b c d)\n  (list (if (pairp a) (+ (len a) 2) (car (cons 3 a)))\n        (if (pairp b) (+ (len b) 2) (car (cons 3 b)))\n        (if (pairp c) (+ (len c) 2) (car (cons 3 c)))\n        (if (pairp d) (+ (len d) 2) (car (cons 3 d)))))\n";
            let macro_ = "(defmacro auto-mac-1 (p0) `(if (pairp ,p0) (+ (len ,p0) 2) (car (cons 3 ,p0))))\n";
            let (ok, out, top) = xaf_discover_sources(vec![cons("test.aln", src)], higher);
            if (al_truthy(&(ok)) && top.is_none()) {
                xaf_st_unchanged(
                    "discover-blocks-opaque-import-collision",
                    concat(macro_, src),
                    vec![None, None, None, None, true, true]
                )
            } else {
                print(concat("[FAIL] discover-blocks-opaque-import-collision:\n", out));
                None
            }
        },
        {
            let src_skip = "(defmacro m (x) `(if (null ,x) 0 ,x))\n(def f ((a int) (b int)) -> int\n  (requires (if (null a) 0 a))\n  (ensures (if (null b) 0 b))\n  (list\n    '(if (null a) 0 a)\n    #((if (null a) 0 a) (if (null b) 0 b))\n    (if (null a) 0 a)\n    (if (null b) 0 b)\n    (if (null a) ; wrapper-cmt-1\n      0 a)\n    (if (null b) ; wrapper-cmt-2\n      0 b)))\n";
            let (ok, out, top) = xaf_discover_sources(vec![cons("skip.aln", src_skip)], dcfg_low);
            if (al_truthy(&(ok)) && top.is_none()) {
                print("  [PASS] discover-skip-nonexpr-and-wrapper-cmt");
                true
            } else {
                print(concat("[FAIL] discover-skip-nonexpr-and-wrapper-cmt: expected 0 cands\n", out));
                None
            }
        },
        {
            let s1 = "(def f1 (a b)\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (+ (* a 2) 3)\n    (+ (* b 2) 3)))\n";
            let s2 = "(def f2 (c d)\n  (list\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))\n    (+ (* c 2) 3)\n    (+ (* d 2) 3)))\n";
            let pairs = vec![cons("a.aln", s1), cons("b.aln", s2)];
            let dcfg_c = vec![true, "my-mac-", 1, 1, None];
            let (ok1, out1, top1) = xaf_discover_sources(pairs, dcfg_c);
            let (ok2, out2, top2) = xaf_discover_sources(pairs, dcfg_c);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(ok2)) &&
                (out1 == out2) &&
                (xaf_list_len(top1) == 1) &&
                (string_find(out1, "(defmacro my-mac-1 ", 0) >= 0) &&
                (string_find(out1, "files=2", 0) >= 0)) {
                print("  [PASS] discover-deterministic-multifile-prefix-max");
                true
            } else {
                print(concat("[FAIL] discover-deterministic-multifile-prefix-max:\n", out1));
                None
            }
        },
        {
            let src_tie = "(def t1 (a b c d)\n  (list\n    (zb (+ a 1) 2) (zb (+ b 1) 2) (zb (+ c 1) 2) (zb (+ d 1) 2)\n    (za (+ a 1) 2) (za (+ b 1) 2) (za (+ c 1) 2) (za (+ d 1) 2)))\n";
            let (ok, out, top) = xaf_discover_sources(vec![cons("tie.aln", src_tie)], dcfg_low);
            if (al_truthy(&(ok)) &&
                (xaf_list_len(top) == 2) &&
                (al_at(head(top), 4) == "(za (+ ,p0 1) 2)") &&
                (al_at(head(tail(top)), 4) == "(zb (+ ,p0 1) 2)")) {
                print("  [PASS] discover-tiebreak-lexicographic");
                true
            } else {
                print(concat("[FAIL] discover-tiebreak-lexicographic:\n", out));
                None
            }
        }
    )
}

/// Regression suite locking in adversarial-audit fixes for module scoping, capture, gensym bijection, and `->>` safety.
// !caps: (!io !fs !exec)
pub fn xaf_run_audit_regression_tests() -> Val {
    let all_fold = vec![true, true, true, true, true, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    xaf_all_pass(
        xaf_st_unchanged(
            "audit-c1-mod-local-t2-blocked",
            "(def helper (x) (+ x 1000))\n(module m (export run)\n  (def helper (x) (+ x 1))\n  (defmacro inc-h (x) `(helper (+ ,x 2)))\n  (def run () (helper (+ 5 2))))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "audit-c1-imported-and-aliased-t2-blocked",
            "(module foo (export bar) (def bar (x) (+ x 10)))\n(import foo)\n(import foo :as f)\n(defmacro m1 (x) `(bar (+ ,x 1)))\n(defmacro m2 (x) `(f/bar (+ ,x 1)))\n(def main () (list (bar (+ 5 1)) (f/bar (+ 5 1))))\n",
            all_fold
        ),
        xaf_st_case("audit-c2-binder-shadows-import-blocked", "(import macros)\n(module foo (export bar) (def bar () 999))\n(import foo)\n(defmacro bind-bar (x b) `(let ((bar ,x)) ,b))\n(def main ()\n  (list\n    (let ((when 7)) (if when (+ when 1) nil))\n    (let ((bar 7)) (if bar (+ bar 1) nil))\n    (let ((bar 5)) (+ bar 1))))\n", "(import macros)\n(module foo (export bar) (def bar () 999))\n(import foo)\n(defmacro bind-bar (x b) `(let ((bar ,x)) ,b))\n(def main ()\n  (list (let ((when 7)) (if when (+ when 1) nil))\n    (let ((bar 7))\n      (when bar (+ bar 1)))\n    (let ((bar 5)) (+ bar 1))))\n", all_fold),
        {
            let s_t2 = "(defmacro m (x) `(list ,x :k#))\n(def main () (list 1 :k#))\n";
            let s_d = "(def f (a b c d)\n  (list\n    (list (+ a 2) ':tag# 0)\n    (list (+ b 2) ':tag# 0)\n    (list (+ c 2) ':tag# 0)\n    (list (+ d 2) ':tag# 0)))\n";
            let ok1 = xaf_st_unchanged("audit-c3-t2-trailing-hash-blocked", s_t2, all_fold);
            let (dok, dout, dtop) = xaf_discover_sources(vec![cons("c3.aln", s_d)], dcfg_low);
            if (al_truthy(&(ok1)) && al_truthy(&(dok)) && (string_find(dout, ":tag#", 0) < 0)) {
                print("  [PASS] audit-c3-discover-trailing-hash-blocked");
                true
            } else {
                print(concat("[FAIL] audit-c3-discover-trailing-hash-blocked:\n", dout));
                None
            }
        },
        xaf_st_case("audit-h4-import-source-order", "(def f (x) (if x 1 nil))\n(import macros :only (when))\n(def g (x)\n  (list (if x 1 nil) (if x nil 42)))\n(import macros :as m)\n(def h (x)\n  (if x nil 42))\n", "(def f (x) (if x 1 nil))\n(import macros :only (when))\n(def g (x)\n  (list (when x 1) (if x nil 42)))\n(import macros :as m)\n(def h (x)\n  (m/unless x 42))\n", all_fold),
        {
            let s_t2 = "(defmacro m (x) `(lambda (+) (list ,x ,x 0 0)))\n(def f (a) (lambda (+) (list (+ a) (+ a) 0 0)))\n";
            let s_d = "(def f (a b c d)\n  (list\n    (lambda (+) (list (+ a) (+ a) 0 0))\n    (lambda (+) (list (+ b) (+ b) 0 0))\n    (lambda (+) (list (+ c) (+ c) 0 0))\n    (lambda (+) (list (+ d) (+ d) 0 0))))\n";
            let ok1 = xaf_st_unchanged("audit-h5-t2-nested-shadowed-purity", s_t2, all_fold);
            let (dok, dout, dtop) = xaf_discover_sources(vec![cons("h5.aln", s_d)], dcfg_low);
            if (al_truthy(&(ok1)) && al_truthy(&(dok)) && (string_find(dout, "(list ,p0 ,p0 0 0)", 0) < 0)) {
                print("  [PASS] audit-h5-discover-nested-shadowed-purity");
                true
            } else {
                print(concat("[FAIL] audit-h5-discover-nested-shadowed-purity:\n", dout));
                None
            }
        },
        {
            let s_col = "(def auto-mac-1 (x) (+ x 99))\n(def f (a b c d)\n  (list\n    (if (null a) 0 (+ (len a) 1))\n    (if (null b) 0 (+ (len b) 1))\n    (if (null c) 0 (+ (len c) 1))\n    (if (null d) 0 (+ (len d) 1))))\n";
            let (dok, dout, dtop) = xaf_discover_sources(vec![cons("h6.aln", s_col)], vec![true, "auto-mac-", 10, 1, None]);
            if (al_truthy(&(dok)) &&
                (string_find(dout, "(defmacro auto-mac-2 (p0)", 0) >= 0) &&
                (string_find(dout, "(defmacro auto-mac-1 ", 0) < 0)) {
                print("  [PASS] audit-h6-discover-collision-free-name");
                true
            } else {
                print(concat("[FAIL] audit-h6-discover-collision-free-name:\n", dout));
                None
            }
        },
        xaf_st_unchanged(
            "audit-m7-parallel-dup-binder-blocked",
            "(defmacro m (x y) `(let ((a# ,x) (u ,y)) a#))\n(def f () (let ((u 10) (u 20)) u))\n",
            all_fold
        ),
        {
            let (okb, vb) = xaf_disc_parse_nonneg_int("999999999999999999999999999");
            if okb.is_none() {
                print("  [PASS] audit-m8-bigint-cli-rejected");
                true
            } else {
                print("[FAIL] audit-m8-bigint-cli-rejected");
                None
            }
        },
        {
            let s_st = "(import macros)\n(struct when x y)\n(def f (v) (if v 1 nil))\n";
            let s_an = "(def f (r0)\n  (list\n    (if (and (not (null r0)) (eq (car r0) 'a)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'b)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'c)) (cdr r0) nil)\n    (if (and (not (null r0)) (eq (car r0) 'd)) (cdr r0) nil)))\n";
            let ok1 = xaf_st_unchanged("audit-m9-untyped-struct-shadows-when", s_st, all_fold);
            let (dok, dout, dtop) = xaf_discover_sources(vec![cons("an.aln", s_an)], dcfg_low);
            if (al_truthy(&(ok1)) && al_truthy(&(dok)) && dtop.is_none()) {
                print("  [PASS] audit-non-anaphoric-r0-filtered");
                true
            } else {
                print(concat("[FAIL] audit-non-anaphoric-r0-filtered:\n", dout));
                None
            }
        },
        xaf_st_unchanged(
            "audit-r2-h1-anaphoric-mac-t1-blocked",
            "(import macros)\n(defmacro getv () `v)\n(def k2 (v c)\n  (let ((v (car c)))\n    (if v (+ v 1) (getv))))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "audit-r2-h1-anaphoric-mac-t2-blocked",
            "(defmacro getv () `v)\n(defmacro or2 (e d) `(let ((r# ,e)) (if r# r# ,d)))\n(def k3 (v c)\n  (let ((v (car c)))\n    (if v v (list (getv) 0))))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "audit-r2-h2-thread-step-not-folded",
            "(defmacro inc1 (a) `(+ ,a 1))\n(def f () (->> 10 (+ 5 1)))\n",
            all_fold
        ),
        {
            let s_j = "(defmacro inc1 (a) `(+ ,a 1))\n(def f (x)\n  (let* ((a (g x))\n         (a (+ a 1)))\n    (h a)))\n";
            let (ok1, c1, o1) = xaf_format_source(s_j, all_fold);
            let (ok2, c2, o2) = xaf_format_source(o1, all_fold);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(ok2)) &&
                c2.is_none() &&
                ((string_find(o1, "->>", 0) < 0) || (string_find(o1, "(inc1", 0) < 0))) {
                print("  [PASS] audit-r2-h2-thread-then-fold-idempotent");
                true
            } else {
                print(concat("[FAIL] audit-r2-h2-thread-then-fold-idempotent:\n", o1, "\n---\n", o2));
                None
            }
        },
        xaf_st_unchanged(
            "audit-r2-m3-internal-sym-arg-blocked",
            "(defmacro pair1 (a) `(cons ,a 1))\n(def f () (cons '__xa_mod_top 1))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "audit-r3-h4-template-user-mac-blocked",
            "(defmacro getv () `v)\n(defmacro or3 (e)\n  `(let ((r# ,e))\n     (if r# r# (list (getv) 0))))\n(def k2 (v c)\n  (let ((v (car c)))\n    (if v v (list (getv) 0))))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "audit-r3-m5-shadowed-thread-step-not-folded",
            "(defmacro inc1 (a) `(+ ,a 1))\n(def f (->> x) (->> x (+ 5 1)))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "audit-r3-l6-internal-sym-template-blocked",
            "(defmacro pair1 (a) `(cons ,a '__xa_mod_top))\n(def f () (cons 1 '__xa_mod_top))\n",
            all_fold
        ),
        {
            let s_up = "(def f1 (a) (+ (+ a 10) (+ __XA_FOO 20)))\n(def f2 (b) (+ (+ b 10) (+ __XA_BAR 20)))\n(def f3 (c) (+ (+ c 10) (+ __XA_BAZ 20)))\n(def f4 (d) (+ (+ d 10) (+ __XA_QUX 20)))\n";
            let s_bar = "(def f1 (a) (+ (+ a 10) (+ |\\_\\_xa_foo| 20)))\n(def f2 (b) (+ (+ b 10) (+ |\\_\\_xa_bar| 20)))\n(def f3 (c) (+ (+ c 10) (+ |\\_\\_xa_baz| 20)))\n(def f4 (d) (+ (+ d 10) (+ |\\_\\_xa_qux| 20)))\n";
            let (ok1, _o1, t1) = xaf_discover_sources(vec![cons("up.aln", s_up)], dcfg_low);
            let (ok2, _o2, t2) = xaf_discover_sources(vec![cons("bar.aln", s_bar)], dcfg_low);
            if (al_truthy(&(ok1)) && al_truthy(&(ok2)) && t1.is_none() && t2.is_none()) {
                print("  [PASS] audit-r4-h1-upper-bar-internal-sym-discover-blocked");
                true
            } else {
                print("[FAIL] audit-r4-h1-upper-bar-internal-sym-discover-blocked");
                None
            }
        },
        {
            let all_def = vec![true, true, true, true, None, None];
            xaf_all_pass(
                xaf_st_unchanged(
                    "audit-r4-4-cond-bar-t-let-blocked",
                    "(def f (a b)\n  (let ((|t| nil))\n    (if a 1 (if b 2 3))))\n",
                    all_def
                ),
                xaf_st_unchanged(
                    "audit-r4-4-cond-bar-T-param-blocked",
                    "(def f (|T| a b)\n  (if a 1 (if b 2 3)))\n",
                    all_def
                ),
                xaf_st_unchanged(
                    "audit-r4-4-cond-bar-t-test-blocked",
                    "(def f (a b)\n  (if |t| 1 (if b 2 3)))\n",
                    all_def
                ),
                xaf_st_unchanged(
                    "audit-r4-4-fold-iflet-bar-t-blocked",
                    "(import macros)\n(def f (x)\n  (let ((|t| x))\n    (if |t| (+ |t| 1) 99)))\n",
                    all_fold
                ),
                xaf_st_unchanged(
                    "audit-r4-4-fold-iflet-bar-nil-empty-blocked",
                    "(import macros)\n(def f (x)\n  (list\n    (let ((|nil| x)) (if |nil| (+ |nil| 1) 99))\n    (let ((|| x)) (if || (+ || 1) 99))))\n",
                    all_fold
                ),
                xaf_st_case("audit-rev-h4-bar-pipe-bijective-let", "(def f (x)\n  (let ((|\\|12| x) (|12| 99))\n    (let ((z (+ |\\|12| |12|)))\n      z)))\n", "(def f (x)\n  (let* ((|\\|12| x)\n         (|12| 99)\n         (z (+ |\\|12| |12|)))\n    z))\n", all_def),
                xaf_st_case("audit-rev-h4-fold-bar-pipe-nil-valid-binder", "(import macros)\n(def f (x)\n  (let ((|\\|nil| x))\n    (if |\\|nil| (+ |\\|nil| 1) 99)))\n", "(import macros)\n(def f (x)\n  (if-let (|\\|nil| x)\n    (+ |\\|nil| 1)\n    99))\n", all_fold),
                xaf_st_unchanged(
                    "audit-sol-4-par-let-inner-macro-not-letstar",
                    "(defmacro get-x () `x)\n(def main ()\n  (let ((x 10))\n    (let ((x 20) (y (get-x)))\n      (list x y))))\n",
                    all_def
                ),
                xaf_st_unchanged(
                    "audit-sol-4-par-let-outer-macro-not-letstar",
                    "(defmacro get-x () `x)\n(def main (x)\n  (let ((x 20) (y (get-x)))\n    (let ((z 30))\n      (list x y z))))\n",
                    all_def
                )
            )
        }
    )
}

/// Regression: the in-place writer must refuse hard-linked and read-only files and leave them untouched.
// !caps: (!io !fs !exec)
pub fn xaf_st_atomic_guards() -> Val {
    let d0 = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_st.XXXXXX\") && printf %s \"$d\""
        ],
        ""
    );
    let d = nth(1, d0);
    let setup = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; cd \"$1\" && printf old > plain && printf old > hl && ln hl hl2 && printf old > ro && chmod 444 ro",
            "_",
            d
        ],
        ""
    );
    let r_plain = sys_exec(vec!["/bin/sh", "-c", xaf_atomic_script(), "_", concat(d, "/plain")], "new");
    let r_hl = sys_exec(vec!["/bin/sh", "-c", xaf_atomic_script(), "_", concat(d, "/hl")], "new");
    let r_ro = sys_exec(vec!["/bin/sh", "-c", xaf_atomic_script(), "_", concat(d, "/ro")], "new");
    let chk = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; cd \"$1\" && [ \"$(cat plain)\" = new ] && [ \"$(cat hl)\" = old ] && [ \"$(cat hl2)\" = old ] && [ \"$(cat ro)\" = old ]",
            "_",
            d
        ],
        ""
    );
    let _rm = sys_exec(
        vec!["/bin/sh", "-c", "PATH=/usr/bin:/bin; chmod -R -- u+w \"$1\"; rm -rf -- \"$1\"", "_", d],
        ""
    );
    let ok = (
        (nth(0, setup) == 0) &&
        ((nth(0, r_plain) == 0) && ((nth(0, r_hl) == 1) && ((nth(0, r_ro) == 1) && (nth(0, chk) == 0))))
    );
    if al_truthy(&(ok)) {
        print("  [PASS] in-place writer refuses hard-linked and read-only files");
        true
    } else {
        print("[FAIL] in-place writer guards (hard link / read-only)");
        None
    }
}

/// Regression (Sol #1 + Rev-H1): CLI stdout preserves EOF-only `#!` (exact bytes 23 21) on pipe, file, compound redirect, unlinked fd (0 files created), and socketpair, and separates multi-file stdout.
// !caps: (!io !fs !exec !try)
pub fn xaf_st_shebang_eof_stdout() -> Val {
    let d0 = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_sb.XXXXXX\") && printf %s \"$d\""
        ],
        ""
    );
    let d = nth(1, d0);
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
    let f_sb = concat(d, "/shebang.aln");
    let f_ok = concat(d, "/ok.aln");
    let f_out = concat(d, "/out.bin");
    let f_cmp = concat(d, "/cmp.bin");
    let u_dir = concat(d, "/u");
    let _w1 = write_file(f_sb, "#!");
    let _w2 = write_file(f_ok, "(def f () 1)\n");
    let _mu = sys_mkdir(u_dir);
    let r_pipe = sys_exec(vec![self_exe, f_sb], "");
    let r_file = sys_exec(vec!["/bin/sh", "-c", "\"$1\" \"$2\" > \"$3\"", "_", self_exe, f_sb, f_out], "");
    let file_bytes = (if (nth(0, r_file) == 0) { read_file(f_out) } else { "" });
    let r_cmp = sys_exec(
        vec!["/bin/sh", "-c", "(\"$1\" \"$2\"; printf 'AFTER\\n') > \"$3\"", "_", self_exe, f_sb, f_cmp],
        ""
    );
    let cmp_bytes = (if (nth(0, r_cmp) == 0) { read_file(f_cmp) } else { "" });
    let r_unlk = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "exec 3<>\"$3/t\"; rm -f -- \"$3/t\"; \"$1\" \"$2\" >&3 || exit 1; cat /proc/self/fd/3; exec 3>&-",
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
            "if command -v python3 >/dev/null 2>&1; then python3 -c 'import socket,subprocess,sys; a,b=socket.socketpair(); subprocess.run([sys.argv[1],sys.argv[2]],stdout=b,check=True); b.close(); data=a.recv(64); a.close(); sys.exit(0 if data==b\"#!\" else 1)' \"$1\" \"$2\"; else exit 0; fi",
            "_",
            self_exe,
            f_sb
        ],
        ""
    );
    let r_multi = sys_exec(vec![self_exe, f_sb, f_ok], "");
    let _rm = sys_exec(vec!["/bin/sh", "-c", "PATH=/usr/bin:/bin; rm -rf -- \"$1\"", "_", d], "");
    let ok = (
        (nth(0, d0) == 0) &&
        (
            (nth(0, r_pipe) == 0) &&
            (
                (nth(1, r_pipe) == "#!") &&
                (
                    (nth(0, r_file) == 0) &&
                    (
                        (file_bytes == "#!") &&
                        (
                            (nth(0, r_cmp) == 0) &&
                            (
                                (cmp_bytes == "#!AFTER\n") &&
                                (
                                    (nth(0, r_unlk) == 0) &&
                                    (
                                        (nth(1, r_unlk) == "#!") &&
                                        (
                                            u_entries.is_none() &&
                                            ((nth(0, r_sock) == 0) && ((nth(0, r_multi) == 0) && (nth(1, r_multi) == "#!\n(def f () 1)\n")))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    );
    if al_truthy(&(ok)) {
        print("  [PASS] cli-stdout-preserves-eof-only-shebang");
        true
    } else {
        print(concat("[FAIL] cli-stdout-preserves-eof-only-shebang (pipe=", format_sexp(nth(1, r_pipe)), " file=", format_sexp(file_bytes), " cmp=", format_sexp(cmp_bytes), " unlk=", format_sexp(nth(1, r_unlk)), " u-ent=", format_sexp(u_entries), " sock-rc=", (nth(0, r_sock)).to_string(), " multi=", format_sexp(nth(1, r_multi)), ")"));
        None
    }
}

/// Self-test suite verifying Wave 2 Haskell-style typing parity: type aliases, explicit fn type params, and checked `(fn ...)` types.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave2_typing_self_tests() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    xaf_all_pass(
        xaf_st_unchanged(
            "wave2-type-aliases-top-level",
            ";; Map variable names to integers.\n(type Env (map str i64))\n\n;; Parameterized table alias.\n(type (Table v) (map str v))\n",
            all
        ),
        xaf_st_unchanged(
            "wave2-type-aliases-skip-fold",
            "(defmacro mk-map (k v) `(map ,k ,v))\n(type Env (map str i64))\n(type (Table v) (map str v))\n(type Pred (fn (i64 str) bool))\n",
            all_fold
        ),
        {
            let s_disc = "(type T1 (map str (list i64)))\n(type T2 (map str (list i64)))\n(type T3 (map str (list i64)))\n(type T4 (map str (list i64)))\n";
            let (ok, out, top) = xaf_discover_sources(vec![cons("w2.aln", s_disc)], dcfg_low);
            if (al_truthy(&(ok)) && top.is_none()) {
                print("  [PASS] wave2-type-aliases-skip-discover");
                true
            } else {
                print(concat("[FAIL] wave2-type-aliases-skip-discover:\n", out));
                None
            }
        },
        xaf_st_unchanged(
            "wave2-def-tparams-swap-unchanged",
            ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n",
            all
        ),
        xaf_st_case("wave2-def-tparams-swap-letstar", ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a)\n  (let ((x (car p)))\n    (let ((y (cdr p)))\n      (cons y x))))\n", ";; Swap pair components.\n(def (swap a b) ((p (pair a b))) -> (pair b a)\n  (let* ((x (car p))\n         (y (cdr p)))\n    (cons y x)))\n", all),
        xaf_st_unchanged("wave2-def-local-tparams-id-unchanged", "(def- (id a) ((x a)) -> a x)\n", all),
        xaf_st_case("wave2-def-local-tparams-thread", "(def- (pipe-id a) ((x a)) -> a\n  (let* ((y (f1 x))\n         (z (f2 y)))\n    (f3 z)))\n", "(def- (pipe-id a) ((x a)) -> a\n  (->> x\n    f1\n    f2\n    f3))\n", all),
        xaf_st_case("wave2-defun-and-defun-local-tparams", "(defun (const-fn a b) ((x a) (y b)) -> a\n  (let ((r x))\n    (let ((out r))\n      out)))\n\n(defun-local (apply-fn a b) ((f (fn (a) b)) (x a)) -> b !io\n  (if (null x)\n    (funcall f x)\n    (if (pairp x)\n      (funcall f x)\n      (funcall f x))))\n", "(defun (const-fn a b) ((x a) (y b)) -> a\n  (let* ((r x)\n         (out r))\n    out))\n\n(defun-local (apply-fn a b) ((f (fn (a) b)) (x a)) -> b !io\n  (cond\n    ((null x) (funcall f x))\n    ((pairp x) (funcall f x))\n    (t (funcall f x))))\n", all),
        xaf_st_case("wave2-checked-fn-types-all-positions", "(type Thunk (fn () i64))\n(type Pred (fn (i64 str) bool))\n(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n\n(def run-thunk ((f (fn () i64))) -> i64\n  (let ((v (funcall f)))\n    (let ((w (+ v 1)))\n      w)))\n\n(def (make-mapper a b) ()\n  -> (fn ((list a)\n          (fn (a) b))\n       (list b))\n  (lambda ((xs (list a)) (f (fn (a) b)))\n    (let (((p (fn (i64 str) bool)) (lambda ((n i64) (s str)) (> n 0))))\n      (let ((ys (map-impl xs f)))\n        ys))))\n", "(type Thunk (fn () i64))\n(type Pred (fn (i64 str) bool))\n(type (Mapper a b) (fn ((list a) (fn (a) b)) (list b)))\n\n(def run-thunk ((f (fn () i64))) -> i64\n  (let* ((v (funcall f))\n         (w (+ v 1)))\n    w))\n\n(def (make-mapper a b) ()\n  -> (fn ((list a)\n          (fn (a) b))\n       (list b))\n  (lambda ((xs (list a)) (f (fn (a) b)))\n    (let* (((p (fn (i64 str) bool)) (lambda ((n i64) (s str)) (> n 0)))\n           (ys (map-impl xs f)))\n      ys)))\n", all),
        xaf_st_case("wave2-module-types-and-generic-defs", "(module w2\n  (export Env Table swap)\n\n  ;; Environment alias.\n  (type Env (map str i64))\n\n  ;; Table alias.\n  (type (Table v) (map str v))\n\n  ;; Swap pair.\n  (def (swap a b) ((p (pair a b))) -> (pair b a)\n    (let ((x (car p)))\n      (let ((y (cdr p)))\n        (cons y x))))\n\n  ;; Internal thunk helper.\n  (defun-local (call0 a) ((f (fn () i64)) (x a)) -> i64\n    (funcall f)))\n", "(module w2\n  (export Env Table swap)\n\n  ;; Environment alias.\n  (type Env (map str i64))\n\n  ;; Table alias.\n  (type (Table v) (map str v))\n\n  ;; Swap pair.\n  (def (swap a b) ((p (pair a b))) -> (pair b a)\n    (let* ((x (car p))\n           (y (cdr p)))\n      (cons y x)))\n\n  ;; Internal thunk helper.\n  (defun-local (call0 a) ((f (fn () i64)) (x a)) -> i64\n    (funcall f)))\n", all),
        xaf_st_unchanged(
            "wave2-generic-def-shadows-tier1-macro",
            "(import macros)\n(def (when a) ((x a)) -> a x)\n(def f (c)\n  (if c 1 nil))\n",
            all_fold
        ),
        xaf_st_case("wave2-generic-def-registers-local-def", "(import extmod)\n(def (step a) ((x a)) -> a x)\n(def f (acc)\n  (let* ((b (step acc))\n         (c (step b)))\n    (step c)))\n", "(import extmod)\n(def (step a) ((x a)) -> a x)\n(def f (acc)\n  (->> acc\n    step\n    step\n    step))\n", all),
        xaf_st_unchanged(
            "wave2-ext-import-type-blocks-letstar",
            "(import ext)\n(def f (a)\n  (let ((x 1) (y (type a)))\n    (let ((z 3))\n      (list x y z))))\n",
            all
        ),
        xaf_st_unchanged(
            "wave2-ext-import-type-blocks-if-let",
            "(import macros)\n(import ext)\n(def f (m k)\n  (let ((v (get m k)))\n    (if v (+ v 1) (type))))\n",
            all_fold
        ),
        xaf_st_case("wave2-expr-type-call-formatted-and-folded", "(type Env (map str i64))\n(def type (x) (+ x 1))\n(defmacro inc-type (x) `(type (+ ,x 1)))\n(def f (x)\n  (list\n    (type (let ((a x)) (let ((b (+ a 1))) b)))\n    (type (+ x 1))))\n", "(type Env (map str i64))\n(def type (x) (+ x 1))\n(defmacro inc-type (x) `(type (+ ,x 1)))\n(def f (x)\n  (list\n    (type\n      (let* ((a x)\n             (b (+ a 1)))\n        b))\n    (inc-type x)))\n", all_fold),
        xaf_st_disc_roundtrip("wave2-expr-type-call-discovered", "(def type (x) (+ x 1))\n(def f (a b c d)\n  (list\n    (type (+ a 1))\n    (type (+ b 1))\n    (type (+ c 1))\n    (type (+ d 1))))\n", vec![true, "auto-mac-", 1, 15, None], 4, 1, "(defmacro auto-mac-1 (p0)"),
        xaf_st_case("wave2-multiline-generic-hdr-and-params", "(def (swap a\n           b) ((p (pair a b))\n               (q (pair b a))) -> (pair b a)\n  (let ((x (car p)))\n    (let ((y (cdr p)))\n      (cons y x))))\n\n(module m\n  (def (swap2 a\n              b)\n    ((p (pair a b))\n     (q (pair b a))) -> (pair b a)\n    (let ((x (car p)))\n      (let ((y (cdr p)))\n        (cons y x)))))\n", "(def (swap a\n           b)\n  ((p (pair a b))\n   (q (pair b a))) -> (pair b a)\n  (let* ((x (car p))\n         (y (cdr p)))\n    (cons y x)))\n\n(module m\n  (def (swap2 a\n              b)\n    ((p (pair a b))\n     (q (pair b a))) -> (pair b a)\n    (let* ((x (car p))\n           (y (cdr p)))\n      (cons y x))))\n", all)
    )
}

/// Self-test suite covering N-08 (->> init peeling borrow/uniqueness order and type alias resolution) and N-09 (bar-quoted symbol vs literal distinction).
// !caps: (!io !fs !exec)
pub fn xaf_run_n08_n09_self_tests() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    xaf_all_pass(
        xaf_st_case("n08-no-peel-alias-borrow-order", "(type U (!vec i64))\n(def step1 ((n i64) (v U)) -> U (vec-set v 0 n))\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def good-before-fmt ((v U)) -> (vec i64)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n", "(type U (!vec i64))\n(def step1 ((n i64) (v U)) -> U (vec-set v 0 n))\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) (vec-set v 0 (+ (vec-ref v 0) n)))\n(def good-before-fmt ((v U)) -> (vec i64)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n", all),
        xaf_st_case("n08-no-peel-untyped-mid-mentions-sym", "(def f (v)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n", "(def f (v)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n", all),
        xaf_st_case("n08-no-peel-imported-alias-borrow-and-consume", "(import ext_types)\n(def step1 ((n i64) (v U)) -> U v)\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def- consume ((v U)) -> U v)\n(def f1 ((v U)) -> (vec i64)\n  (let* ((a (step1 (vec-len v) v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n(def- f2 ((v U)) -> (vec i64)\n  (let* ((a (consume v))\n         (b (step2 10 a)))\n    (step3 20 b)))\n", "(import ext_types)\n(def step1 ((n i64) (v U)) -> U v)\n(def step2 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def step3 ((n i64) (v (vec i64))) -> (vec i64) v)\n(def- consume ((v U)) -> U v)\n(def f1 ((v U)) -> (vec i64)\n  (->> (step1 (vec-len v) v)\n    (step2 10)\n    (step3 20)))\n(def- f2 ((v U)) -> (vec i64)\n  (->> (consume v)\n    (step2 10)\n    (step3 20)))\n", all),
        xaf_st_case("n08-no-peel-transitive-and-param-uniq-aliases", "(type A (!vec i64))\n(type B A)\n(type (U a) (!vec a))\n(def- consume1 ((v B)) -> B v)\n(def- consume2 ((v (U i64))) -> (U i64) v)\n(def- use-b ((v B))\n  (let* ((a (consume1 v))\n         (b (g a)))\n    (h b)))\n(def- use-u ((v (U i64)))\n  (let* ((a (consume2 v))\n         (b (g a)))\n    (h b)))\n(def- use-let ()\n  (let* (((w B) (vec 1 2 3))\n         (a (consume1 w))\n         (b (g a)))\n    (h b)))\n", "(type A (!vec i64))\n(type B A)\n(type (U a) (!vec a))\n(def- consume1 ((v B)) -> B v)\n(def- consume2 ((v (U i64))) -> (U i64) v)\n(def- use-b ((v B))\n  (->> (consume1 v)\n    g\n    h))\n(def- use-u ((v (U i64)))\n  (->> (consume2 v)\n    g\n    h))\n(def- use-let ()\n  (let (((w B) (vec 1 2 3)))\n    (->> (consume1 w)\n      g\n      h)))\n", all),
        xaf_st_case("n08-no-peel-module-scoped-uniq-aliases", "(module m\n  (export U)\n  (type Priv (!vec i64))\n  (type U Priv)\n  (def- consume ((v U)) -> U v)\n  (def- f1 ((v U))\n    (let* ((a (consume v))\n           (b (g a)))\n      (h b)))\n  (def- f2 ((p Priv))\n    (let* ((a (consume p))\n           (b (g a)))\n      (h b))))\n(import m :as mm)\n(def- consume-top ((v mm/U)) -> mm/U v)\n(def- f3 ((v mm/U))\n  (let* ((a (consume-top v))\n         (b (g a)))\n    (h b)))\n", "(module m\n  (export U)\n  (type Priv (!vec i64))\n  (type U Priv)\n  (def- consume ((v U)) -> U v)\n  (def- f1 ((v U))\n    (->> (consume v)\n      g\n      h))\n  (def- f2 ((p Priv))\n    (->> (consume p)\n      g\n      h)))\n(import m :as mm)\n(def- consume-top ((v mm/U)) -> mm/U v)\n(def- f3 ((v mm/U))\n  (->> (consume-top v)\n    g\n    h))\n", all),
        xaf_st_case("n08-cyclic-alias-safe-and-tparam-shadows-alias", "(type CycA CycB)\n(type CycB CycA)\n(type a (!vec i64))\n(def f-cyc ((x CycA))\n  (let* ((p (g1 x))\n         (q (g2 p)))\n    (g3 q)))\n(def (f-gen a) ((x a)) -> a\n  (let* ((p (g1 x))\n         (q (g2 p)))\n    (g3 q)))\n", "(type CycA CycB)\n(type CycB CycA)\n(type a (!vec i64))\n(def f-cyc ((x CycA))\n  (->> x\n    g1\n    g2\n    g3))\n(def (f-gen a) ((x a)) -> a\n  (->> x\n    g1\n    g2\n    g3))\n", all),
        xaf_st_unchanged(
            "n09-no-fold-bar-quoted-str-sym-vs-str",
            "(def f ((c1 bool) (c2 bool))\n  (let ((|\"foo\"| 999))\n    (if c1\n      (if c2\n        42\n        |\"foo\"|)\n      \"foo\")))\n",
            all
        ),
        xaf_st_unchanged(
            "n09-no-fold-bar-num-sym-vs-num",
            "(def f ((c1 bool) (c2 bool))\n  (let ((|123| 999))\n    (if c1\n      (if c2\n        42\n        |123|)\n      123)))\n",
            all
        ),
        xaf_st_unchanged(
            "n09-no-fold-quoted-bar-str-and-bar-nil",
            "(def f (c1 c2)\n  (list\n    (if c1 (if c2 42 '|\"foo\"|) '\"foo\")\n    (if c1 (if c2 42 '|123|) '123)\n    (if c1 (if c2 42 |nil|) nil)))\n",
            all
        ),
        xaf_st_unchanged(
            "n09-no-fold-t2-macro-bar-str-vs-str",
            "(defmacro dup (x) `(list ,x ,x))\n(def f ()\n  (let ((|\"foo\"| 999))\n    (list \"foo\" |\"foo\"|)))\n",
            all_fold
        ),
        xaf_st_case("n09-fold-same-str-and-same-bar-sym-literals", "(def f (c1 c2)\n  (list\n    (if c1\n      (if c2\n        42\n        \"foo\")\n      \"foo\")\n    (if c1\n      (if c2\n        42\n        '|x|)\n      'x)\n    (if c1\n      (if c2\n        42\n        |t|)\n      t)))\n", "(def f (c1 c2)\n  (list\n    (if (and c1 c2)\n      42\n      \"foo\")\n    (if (and c1 c2)\n      42\n      'x)\n    (if (and c1 c2)\n      42\n      t)))\n", all),
        if al_truthy(&(xaf_st_unchanged(
                "n09-nonliteral-bar-x-if-unchanged",
                "(def f (c1 c2 x)\n  (if c1\n    (if c2\n      42\n      |x|)\n    x))\n",
                all
            ))) {
            {
                let (ok, its, _tr) = xaf_parse_cst("\"foo\" |\"foo\"| |\"FOO\"| 123 |123| nil |nil| x |x|");
                let a0 = xaf_item_node(nth(0, its));
                let a1 = xaf_item_node(nth(1, its));
                let a2 = xaf_item_node(nth(2, its));
                let a3 = xaf_item_node(nth(3, its));
                let a4 = xaf_item_node(nth(4, its));
                let a5 = xaf_item_node(nth(5, its));
                let a6 = xaf_item_node(nth(6, its));
                let a7 = xaf_item_node(nth(7, its));
                let a8 = xaf_item_node(nth(8, its));
                let chk = if al_truthy(&(ok)) {
                    if (!(al_truthy(&(xaf_node_struct_eq(a0, a1))))) {
                        if al_truthy(&(xaf_node_struct_eq(a1, a2))) {
                            if (!(al_truthy(&(xaf_node_struct_eq(a3, a4))))) {
                                (if (!(al_truthy(&(xaf_node_struct_eq(a5, a6))))) { xaf_node_struct_eq(a7, a8) } else { None })
                            } else {
                                None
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
                print(concat((if al_truthy(&(chk)) { "  [PASS] " } else { "[FAIL] " }), "n09-struct-eq-atom-kinds"));
                chk
            }
        } else {
            None
        }
    )
}

/// Self-test suite covering Wave-T7 typing & effect enhancements: typed `lambda` with `-> RetType`,
/// typed `bind`/`mv-let`, effect-polymorphic `(def (f a !e) ... !e)`, `(? T)`, `(tuple ...)`, `(future T)`,
/// `(values ...)`, and 3-arg `(fn ... eff)` across flattening, folding, and macro discovery.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t7_self_tests() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    xaf_all_pass(
        xaf_st_unchanged(
            "t7-typed-lambda-unchanged",
            "(def make-fn () -> (fn (i64 any) (? i64))\n  (lambda ((x i64) y) -> (? i64)\n    (if (null y) nil (+ x y))))\n",
            all
        ),
        xaf_st_case("t7-typed-lambda-letstar-and-header", "(def mk ()\n  (lambda ((x i64) y) -> (tuple i64 str)\n    (let ((a (+ x 1)))\n      (let ((b (* a 2)))\n        #(b \"ok\")))))\n", "(def mk ()\n  (lambda ((x i64) y) -> (tuple i64 str)\n    (let* ((a (+ x 1))\n           (b (* a 2)))\n      #(b \"ok\"))))\n", all),
        xaf_st_case("t7-typed-lambda-shadowing-safe", "(def f (a b)\n  (list\n    (lambda ((t i64) (x str)) -> i64\n      (if a 1 (if b 2 t)))\n    (lambda ((x t)) -> i64\n      (if a 1 (if b 2 3)))))\n", "(def f (a b)\n  (list\n    (lambda ((t i64) (x str)) -> i64\n      (if a 1 (if b 2 t)))\n    (lambda ((x t)) -> i64\n      (cond\n        (a 1)\n        (b 2)\n        (t 3)))))\n", all),
        xaf_st_case("t7-typed-bind-and-mvlet-flatten", "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"hi\")\n    (mv-let ((c (? i64)) d) (values a (len b))\n      (let ((x (+ c 1)))\n        (let ((y (+ x d)))\n          y)))))\n", "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"hi\")\n    (mv-let ((c (? i64)) d) (values a (len b))\n      (let* ((x (+ c 1))\n             (y (+ x d)))\n        y))))\n", all),
        xaf_st_case("t7-typed-bind-shadowing-safe", "(def f (a b)\n  (list\n    (bind ((t i64) (x str)) (values 1 \"a\")\n      (if a 1 (if b 2 t)))\n    (bind ((x t) (y i64)) (values 1 2)\n      (if a 1 (if b 2 3)))))\n", "(def f (a b)\n  (list\n    (bind ((t i64) (x str)) (values 1 \"a\")\n      (if a 1 (if b 2 t)))\n    (bind ((x t) (y i64)) (values 1 2)\n      (cond\n        (a 1)\n        (b 2)\n        (t 3)))))\n", all),
        xaf_st_case("t7-effect-poly-def-and-3arg-fn", "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n  (let ((x o))\n    (let ((y x))\n      (match y\n        (None None)\n        ((Some v) (Some (funcall f v)))))))\n\n(def (with-io a !e) ((f (fn (a) a (!io !e))) (g (fn () i64 ())) (x a)) -> a (!io !e)\n  (funcall f x))\n", "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e\n  (let* ((x o)\n         (y x))\n    (match y\n      (None None)\n      ((Some v) (Some (funcall f v))))))\n\n(def (with-io a !e) ((f (fn (a) a (!io !e))) (g (fn () i64 ())) (x a)) -> a (!io !e)\n  (funcall f x))\n", all),
        xaf_st_unchanged(
            "t7-new-types-no-false-fold",
            "(defmacro mk-tup (a b) `(tuple ,a ,b))\n(type MaybeInt (? i64))\n(type Triple (tuple i64 str bool))\n(type IntFut (future i64))\n(type AnyFut future)\n(type Cb (fn (i64) str !io))\n(type PureCb (fn () i64 ()))\n(type Ret (values i64 str))\n(def f ((x (? i64))) -> (tuple i64 str)\n  (funcall (lambda ((a (? i64))) -> (tuple i64 str) #(1 \"ok\")) x))\n",
            all_fold
        ),
        {
            let s_disc = concat("(def f ()\n", "  (list\n", "    (lambda ((a i64)) -> (tuple i64 str) #(a \"a\"))\n", "    (lambda ((b str)) -> (tuple i64 str) #(1 b))\n", "    (lambda ((c i64) (d str)) -> (tuple i64 str) #(c d))\n", "    (lambda () -> (tuple i64 str) #(0 \"\"))))\n");
            let (ok, out, top) = xaf_discover_sources(vec![cons("t7.aln", s_disc)], dcfg_low);
            if (al_truthy(&(ok)) && top.is_none()) {
                print("  [PASS] t7-typed-lambda-skip-discover");
                true
            } else {
                print(concat("[FAIL] t7-typed-lambda-skip-discover:\n", out));
                None
            }
        },
        xaf_st_case("t7-ext-import-new-types-thread", "(import ext)\n(def step1 ((x (? i64))) -> (? i64) x)\n(def step2 ((x (? i64))) -> (? i64) x)\n(def step3 ((x (? i64))) -> (? i64) x)\n(def f ((x (? i64)) (y (tuple i64 str)) (z (future i64))) -> (? i64)\n  (let* ((a (step1 x))\n         (b (step2 a)))\n    (step3 b)))\n", "(import ext)\n(def step1 ((x (? i64))) -> (? i64) x)\n(def step2 ((x (? i64))) -> (? i64) x)\n(def step3 ((x (? i64))) -> (? i64) x)\n(def f ((x (? i64)) (y (tuple i64 str)) (z (future i64))) -> (? i64)\n  (->> x\n    step1\n    step2\n    step3))\n", all),
        xaf_st_case("t7-typed-lambda-and-bind-thread", "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"ok\")\n    (funcall\n      (lambda ((x i64) y) -> i64\n        (let* ((p (g1 x))\n               (q (g2 p)))\n          (g3 q)))\n      a\n      b)))\n", "(def f ((n i64)) -> i64\n  (bind ((a i64) (b str)) (values n \"ok\")\n    (funcall\n      (lambda ((x i64) y) -> i64\n        (->> x\n          g1\n          g2\n          g3))\n      a\n      b)))\n", all),
        xaf_st_unchanged(
            "t7-t2-reject-unquote-in-lambda-ret-type",
            "(defmacro m-splice (k) `(lambda (x) -> (tuple ,@k) (+ x ,k)))\n(def f () (lambda (x) -> (tuple ,@k) (+ x 10)))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "w8-fmt1-lambda-ret-mod-local-struct-no-fold",
            "(module m\n  (export run)\n  (struct Box (v str))\n  (defmacro mk (a b)\n    `(lambda (x#) -> Box (if (> x# 0) ,a ,b)))\n  (def (run Box) ((p Box) (q Box)) -> Box\n    (funcall (lambda (x) -> Box (if (> x 0) p q)) 1)))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "w8-fmt1-lambda-ret-compound-mod-local-no-fold",
            "(module m\n  (export run)\n  (struct Box (v str))\n  (defmacro mk (a b)\n    `(lambda (x#) -> (? (list Box)) (if (> x# 0) ,a ,b)))\n  (def (run Box) ((p (? (list Box))) (q (? (list Box)))) -> (? (list Box))\n    (funcall (lambda (x) -> (? (list Box)) (if (> x 0) p q)) 1)))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "w8-fmt2-type-alias-mod-local-no-fold",
            "(module m\n  (export run)\n  (type MyTy str)\n  (defmacro mk (b)\n    `(lambda ((x MyTy)) (if (null x) ,b x)))\n  (def (run MyTy) ((p MyTy) (q MyTy)) -> MyTy\n    (funcall (lambda ((x MyTy)) (if (null x) q x)) p)))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "w8-fmt2-generic-type-alias-mod-local-no-fold",
            "(module m\n  (export run)\n  (type (MyBox a) (list a))\n  (defmacro mk (b)\n    `(lambda ((x (MyBox i64))) (if (null x) ,b x)))\n  (def (run MyBox) ((p (MyBox i64)) (q (MyBox i64))) -> (MyBox i64)\n    (funcall (lambda ((x (MyBox i64))) (if (null x) q x)) p)))\n",
            all_fold
        ),
        xaf_st_unchanged(
            "ffi-extern-c-export-c-cap-preserve",
            "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n(def my-norm ((x f64) (y f64)) -> f64 !ffi\n  (c-hypot x y))\n(def pure-add ((a i64) (b i64)) -> i64\n  (+ a b))\n(export-c \"exact_add\" pure-add ((a i64) (b i64)) -> i64)\n",
            all_fold
        ),
        xaf_st_unchanged(
            "ffi-v2-c-fn-ffi-callback-preserve",
            "(extern-c c-apply \"c_apply\" ((f (c-fn ((a i64) (b i64)) -> i64)) (x i64)) -> i64)\n(def add2 ((a i64) (b i64)) -> i64\n  (+ a b))\n(def run ((x i64)) -> i64 !ffi\n  (let* ((cb (ffi-callback add2 ((a i64) (b i64)) -> i64))\n         (r (c-apply cb x)))\n    (c-apply (ffi-callback add2 ((a i64) (b i64)) -> i64) r)))\n",
            all_fold
        )
    )
}

/// Pad a fixture by joining identical lines without hand-unrolling the concatenation.
// local
fn xaf_st_repeat(n: i64, line: String, acc: XafStrlist) -> String {
    if (n <= 0) {
        bytes_concat(acc)
    } else {
        xaf_st_repeat(al_wrap((n - 1)), line, cons(line, acc))
    }
}

/// Keep byte-exact fixture prefixes shared without using the formatter to build expected output.
// local
// !caps: !io
fn xaf_st_case_with_prefix(name: String, prefix: String, src: String, expected: String, flags: Vec<Val>) -> bool {
    xaf_st_case(name, concat(prefix, src), concat(prefix, expected), flags)
}

/// Both discovery modes must leave repeated type syntax out of their candidate sets.
// local
// !caps: !io
fn xaf_st_no_type_candidates(name: String, path: String, src: String, low: Vec<Val>, ho: Vec<Val>) -> bool {
    let inputs = vec![cons(path, src)];
    let (ok1, out1, top1) = xaf_discover_sources(inputs, low);
    let (ok2, out2, top2) = xaf_discover_sources(inputs, ho);
    if (al_truthy(&(ok1)) && top1.is_none() && al_truthy(&(ok2)) && top2.is_none()) {
        print(concat("  [PASS] ", name));
        true
    } else {
        print(concat("[FAIL] ", name, ":\n", out1, "\n", out2));
        None
    }
}

/// Render a controlled three-step pipeline fixture independent of the formatter under test.
/// Rows are (header input first-binding second-binding keep-first); `keep-first` is true for unpeeled inputs.
// macro
pub fn xaf_st_thread_typing(name: Val, flags: Val, prelude: Val, defs: Val) -> Val {
    let steps = "(def step1 (x) x)\n(def step2 (x) x)\n(def step3 (x) x)\n";
    let build = (|self_, rows, src, expected| {
        if rows.is_none() {
            vec![src, expected]
        } else {
            let row = head(rows);
            let header = head(row);
            let input = head(tail(row));
            let binders = tail(tail(row));
            let b1 = head(binders);
            let b2 = head(tail(binders));
            let keep_first = head(tail(tail(binders)));
            let before = concat(header, "\n  (let* ((", b1, " (step1 ", input, ")) (", b2, " (step2 ", b1, "))) (step3 ", b2, ")))\n");
            let after = concat(header, "\n  (->> ", if al_truthy(&(keep_first)) {
                concat("(step1 ", input, ")")
            } else {
                concat(input, "\n    step1")
            }, "\n    step2\n    step3))\n");
            self_(self_, tail(rows), concat(src, before), concat(expected, after))
        }
    });
    let parts = build(build, defs, "", "");
    vec![sym("xaf-st-case-with-prefix"), name, vec![sym("cat"), prelude, steps], head(parts), head(tail(parts)), flags]
}

/// Wave-T9A part 1: unions, typed pids and typed `&rest` stay idempotent, value `or` still flattens,
/// and repeated type syntax is never folded into a user or discovered macro.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t9a_format_fold() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let fold_disc = vec![None, None, None, None, true, true];
    xaf_all_pass(
        xaf_st_cmt_ok("t9a-idempotent-unions-pids-rest", concat(";; Leading doc for union type\n", "(type IntOrStr (or i64 str))\n", "(type NestedUnion (or i64 ; int arm\n", "                      (or str bool) ; nested arm\n", "                      (pid (or i64 str))))\n", "(type ComplexU (list (map str (? (fn ((pid (or i64 str))) (or bool str))))))\n", "(def tell ((p (pid i64)) (n i64)) -> bool !actors\n", "  (pidp p))\n", "(def sum-all\n", "  ((a i64) ; first param\n", "   ;; rest marker\n", "   &rest ; eol on rest\n", "   (xs (list (or i64 (or str bool))))) ; eol on rest param\n", "  ;; lead before arrow\n", "  -> (or i64\n", "         (or str (pid (or i64 bool))))\n", "  (let ((x a))\n", "    (let ((y (len xs)))\n", "      (or x (or y 0)))))\n", "(def- priv-rest ((x (or i64 str)) &rest (xs (list (pid (or i64 str))))) -> (pid (or i64 str))\n", "  (car xs))\n", "(defun old-rest ((a i64) &rest (xs (list i64))) -> i64\n", "  (let ((s a)) (let ((n (len xs))) (+ s n))))\n", "(defun-local old-local ((p (pid (or i64 str))) &rest (rs (list (or i64 str)))) -> (or i64 str)\n", "  (funcall (lambda ((k (or i64 (or str bool))) &rest (ys (list i64))) -> (or i64 str)\n", "             (or k (or (car ys) 0)))\n", "    (car rs)))\n", "(defmacro with-rest (a &rest body)\n", "  `(let ((x# ,a)) ,@body))\n"), all),
        xaf_st_case("t9a-or-type-preserved-vs-value-flattened", concat("(type NestedU (or i64 (or str bool)))\n", "(struct Box (v (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n", "(data Msg (Ping (v (or i64 (or str bool)))))\n", "(def f ((x (or i64 (or str bool))) &rest (xs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n", "  (let (((y (or i64 (or str bool))) (or x (or 1 2))))\n", "    (par-let (((z (or i64 (or str bool))) (or y (or 3 4))))\n", "      (bind ((w (or i64 (or str bool))) (p (pid (or i64 (or str bool))))) (values z (self))\n", "        (funcall\n", "          (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n", "            (or k (or w (car rs))))\n", "          w)))))\n"), concat("(type NestedU (or i64 (or str bool)))\n", "(struct Box (v (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n", "(data Msg (Ping (v (or i64 (or str bool)))))\n", "(def f ((x (or i64 (or str bool))) &rest (xs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n", "  (let (((y (or i64 (or str bool))) (or x 1 2)))\n", "    (par-let (((z (or i64 (or str bool))) (or y 3 4)))\n", "      (bind ((w (or i64 (or str bool))) (p (pid (or i64 (or str bool)))))\n", "        (values z (self))\n", "        (funcall\n", "          (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 (or str bool))))) -> (or i64 (or str bool))\n", "            (or k w (car rs)))\n", "          w)))))\n"), all),
        xaf_st_case_with_prefix("t9a-no-false-fold-macros", concat("(defmacro wrap-or (x) `(or ,x str bool))\n", "(defmacro wrap-pid (m) `(pid (or ,m str)))\n", "(defmacro wrap-list (ty) `(list (or ,ty str)))\n", "(type U1 (or i64 str bool))\n", "(type P1 (pid (or i64 str)))\n", "(type L1 (list (or i64 str)))\n", "(def f ((x (or i64 str bool)) (p (pid (or i64 str))) &rest (xs (list (or i64 str)))) -> (or i64 str bool)\n", "  (let (((y (or i64 str bool)) x))\n", "    (bind ((z (or i64 str bool)) (q (pid (or i64 str)))) (values y p)\n", "      (funcall\n", "        (lambda ((k (or i64 str bool)) &rest (rs (list (or i64 str)))) -> (pid (or i64 str))\n"), "          (or k str bool))\n        z))))\n", "          (wrap-or k))\n        z))))\n", all_fold),
        xaf_st_unchanged(
            "t9a-no-false-fold-discovered",
            concat("(defmacro wrap-or (x) `(or ,x (or str bool)))\n", "(defmacro wrap-pid (m) `(pid (or ,m str)))\n", "(defmacro wrap-list (ty) `(list (or ,ty str)))\n", "(type U1 (or i64 (or str bool)))\n", "(type P1 (pid (or i64 str)))\n", "(def f ((x (or i64 (or str bool))) (p (pid (or i64 str))) &rest (xs (list (or i64 str)))) -> (or i64 (or str bool))\n", "  (let (((y (or i64 (or str bool))) x))\n", "    (bind ((z (or i64 (or str bool))) (q (pid (or i64 str)))) (values y p)\n", "      (funcall\n", "        (lambda ((k (or i64 (or str bool))) &rest (rs (list (or i64 str)))) -> (pid (or i64 str))\n", "          q)\n", "        z))))\n"),
            fold_disc
        )
    )
}

/// Wave-T9A part 2: discovery skips type syntax, Tier-2 rejects unquoted or module-local types and bad
/// `&rest` positions, valid static types still fold, and typed params never thread unsafely.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t9a_discover_t2() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    let dcfg_ho = vec![true, "auto-mac-", 1, 15, true];
    xaf_all_pass(
        {
            let s_disc = concat("(type U1 (or i64 (or str (pid (or bool i64)))))\n", "(type U2 (or i64 (or str (pid (or bool i64)))))\n", "(type U3 (or i64 (or str (pid (or bool i64)))))\n", "(type U4 (or i64 (or str (pid (or bool i64)))))\n", "(def f1 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n", "(def f2 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n", "(def f3 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n", "(def f4 ((x (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) x)\n", "(def g (p)\n", "  (list\n", "    (lambda ((a (or i64 (or str (pid bool)))) &rest (xs (list (or i64 str)))) -> (or i64 (pid str)) a)\n", "    (lambda ((b (or i64 (or str (pid bool)))) &rest (ys (list (or i64 str)))) -> (or i64 (pid str)) b)\n", "    (lambda ((c (or i64 (or str (pid bool)))) &rest (zs (list (or i64 str)))) -> (or i64 (pid str)) c)\n", "    (lambda ((d (or i64 (or str (pid bool)))) &rest (ws (list (or i64 str)))) -> (or i64 (pid str)) d)\n", "    (let (((a (or i64 (or str (pid bool)))) 1)) a)\n", "    (let (((b (or i64 (or str (pid bool)))) 2)) b)\n", "    (let (((c (or i64 (or str (pid bool)))) 3)) c)\n", "    (let (((d (or i64 (or str (pid bool)))) 4)) d)\n", "    (par-let (((x (or i64 str)) 1) ((y (pid i64)) 2)) (+ x 10))\n", "    (par-let (((x (or i64 bool)) 1) ((y (pid i64)) 2)) (+ x 10))\n", "    (par-let (((x (or i64 f64)) 1) ((y (pid i64)) 2)) (+ x 10))\n", "    (par-let (((x (or i64 sym)) 1) ((y (pid i64)) 2)) (+ x 10))\n", "    (bind ((a (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 1 p) a)\n", "    (bind ((b (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 2 p) b)\n", "    (bind ((c (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 3 p) c)\n", "    (bind ((d (or i64 (or str (pid bool)))) (q (pid (or i64 str)))) (values 4 p) d)))\n");
            xaf_st_no_type_candidates("t9a-no-false-discover-macros-and-ho", "t9a.aln", s_disc, dcfg_low, dcfg_ho)
        },
        xaf_st_unchanged(
            "t9a-t2-reject-unquoted-and-modlocal-types",
            concat("(module m\n", "  (export run)\n", "  (type MyTy str)\n", "  (defmacro m-unq-param (ty v) `(lambda ((x (or i64 ,ty))) (+ (+ x 1) (+ ,v 2))))\n", "  (defmacro m-unq-let (ty v) `(let (((x (or i64 ,ty)) ,v)) (+ (+ x 1) 2)))\n", "  (defmacro m-unq-rest (ty v) `(lambda ((a i64) &rest (xs (list ,ty))) (+ (+ a (len xs)) (+ ,v 2))))\n", "  (defmacro m-unq-ret-or (ty v) `(lambda (x) -> (or i64 ,ty) (+ (+ x 1) (+ ,v 2))))\n", "  (defmacro m-unq-ret-pid (ty v) `(lambda (x) -> (pid ,ty) (+ (+ x 1) (+ ,v 2))))\n", "  (defmacro m-mod-or (v) `(lambda ((x (or MyTy i64))) (+ (+ x 1) (+ ,v 2))))\n", "  (defmacro m-mod-pid (v) `(lambda ((p (pid MyTy))) (+ (+ (pidp p) 1) (+ ,v 2))))\n", "  (defmacro m-mod-rest (v) `(lambda ((a i64) &rest (xs (list MyTy))) (+ (+ a (len xs)) (+ ,v 2))))\n", "  (def (run MyTy) ((p MyTy)) -> i64\n", "    (list\n", "      (lambda ((x (or i64 MyTy))) (+ (+ x 1) (+ 9 2)))\n", "      (let (((x (or i64 MyTy)) 10)) (+ (+ x 1) 2))\n", "      (lambda ((a i64) &rest (xs (list MyTy))) (+ (+ a (len xs)) (+ 9 2)))\n", "      (lambda (x) -> (or i64 MyTy) (+ (+ x 1) (+ 9 2)))\n", "      (lambda (x) -> (pid MyTy) (+ (+ x 1) (+ 9 2)))\n", "      (lambda ((x (or MyTy i64))) (+ (+ x 1) (+ 9 2)))\n", "      (lambda ((p (pid MyTy))) (+ (+ (pidp p) 1) (+ 9 2))))))\n"),
            all_fold
        ),
        xaf_st_unchanged(
            "t9a-t2-reject-invalid-rest-positions",
            concat("(defmacro m-bind-rest (v) `(bind ((a i64) &rest (xs (list i64))) (values 1 2) (+ (+ a (len xs)) (+ ,v 2))))\n", "(defmacro m-bad-rest-pos (v) `(lambda (&rest (xs (list i64)) (a i64)) (+ (+ a (len xs)) (+ ,v 2))))\n", "(defmacro m-dangling-rest (v) `(lambda ((a i64) &rest) (+ (+ a 1) (+ ,v 2))))\n", "(defmacro m-unq-match-rest (r v) `(lambda ((a i64) ,r) (+ (+ a 1) (+ ,v 2))))\n", "(def f ()\n", "  (list\n", "    (bind ((a i64) &rest (xs (list i64))) (values 1 2) (+ (+ a (len xs)) (+ 9 2)))\n", "    (lambda (&rest (xs (list i64)) (a i64)) (+ (+ a (len xs)) (+ 9 2)))\n", "    (lambda ((a i64) &rest) (+ (+ a 1) (+ 9 2)))\n", "    (lambda ((a i64) &rest) (+ (+ a 1) (+ 8 2)))))\n"),
            all_fold
        ),
        xaf_st_case("t9a-t2-allow-valid-static-union-pid-rest", concat("(defmacro mk-or (v) `(lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ ,v 2))))\n", "(defmacro mk-pid (v) `(lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p ,v)))\n", "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n", "(def f (or pid q)\n", "  (list\n", "    (lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ 9 2)))\n", "    (lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p q))\n", "    (lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ 9 2)))))\n"), concat("(defmacro mk-or (v) `(lambda ((x (or i64 str))) -> (or i64 str) (+ (+ x 1) (+ ,v 2))))\n", "(defmacro mk-pid (v) `(lambda ((p (pid i64))) -> (pid i64) (if (pidp p) p ,v)))\n", "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list i64))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n", "(def f (or pid q)\n", "  (list (mk-or 9) (mk-pid q) (mk-rest 9)))\n"), all_fold),
        xaf_st_thread_typing("t9a-ext-import-union-pid-rest-thread", all, "(import ext)\n(type (OrStr a) (or a str))\n", ("(def f-or ((x (or i64 str))) -> (or i64 str)")("x", "a", "b", None), ("(def f-or-ext ((x (or ExtU str))) -> (or ExtU str)")("x", "a", "b", true), ("(def f-or-alias-ext ((x (OrStr ExtU))) -> (OrStr ExtU)")("x", "a", "b", true), ("(def f-or-uniq ((x (or (!vec i64) str))) -> (or (!vec i64) str)")("x", "a", "b", true), ("(def f-pid ((p (pid i64))) -> (pid i64)")("p", "a", "b", None), ("(def f-rest ((a i64) &rest (xs (list i64))) -> (list i64)")("xs", "p", "q", None)),
        xaf_st_unchanged(
            "t9a-typed-rest-shadowing-safe",
            concat("(def f-t ((a i64) &rest (t (list i64))) -> i64\n", "  (if (= a 1) 10 (if (= a 2) 20 (len t))))\n", "(def f-or ((a i64) &rest (or (list i64))) -> i64\n", "  (or a (or 1 2)))\n", "(def f-lam (a b)\n", "  (lambda ((x i64) &rest (t (list i64))) -> i64\n", "    (if a 1 (if b 2 (len t)))))\n"),
            all
        )
    )
}

/// Self-test suite covering Wave-T9A typing features: closed unions `(or ...)`, typed actors `(pid M)`,
/// and typed `&rest` parameters across idempotent formatting, folding, discovery, and Tier-2 safety.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t9a_self_tests() -> Val {
    xaf_all_pass(xaf_st_t9a_format_fold(), xaf_st_t9a_discover_t2())
}

/// Wave-T9B part 1: effect-parameterized headers and sized vectors stay idempotent, value forms
/// still flatten, and sized vector types are never folded into user or discovered macros.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t9b_format_fold() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let fold_disc = vec![None, None, None, None, true, true];
    xaf_all_pass(
        xaf_st_cmt_ok("t9b-idempotent-effect-params-sized-vecs", concat(";; Effect-parameterized router and its length-indexed buffers.\n", "(struct (Router !e) (id i64)) ; eol on struct\n", "(struct (Route v w !e) ; eol on generic header\n", "  (k v)\n", "  (val w))\n", "(data (Res a !e) (Ok (v a)) (Err (m str)))\n", "(type (RouteOf a !e) (Route a i64 !e))\n", "(type RouterIo (Router !io))\n", "(type Cells (f64-vec 4)) ; four doubles\n", ";; grid of pairs\n", "(type Grid (vec (vec i64 2) 3))\n", "(type Mask (u8-vec 8))\n", "(type Counts (i64-vec 5))\n", "(type Mixf (f32-vec 6))\n", "(type Idx (i32-vec 7))\n", "(struct Board\n", "  ;; lead on field\n", "  (cells (f64-vec 4))\n", "  (tags (vec str 3))) ; eol on last field\n", "(def t9b-sum\n", "  ((b Board) ; the board\n", "   (r (Router !io))\n", "   &rest ; eol on rest\n", "   (cs (list (f64-vec 4)))) ; eol on rest param\n", "  ;; lead before arrow\n", "  -> (vec str 3)\n", "  (let (((xs (vec str 3)) (Board-tags b)))\n", "    xs))\n", "(defmacro with-cells (b &rest body)\n", "  `(let (((cs (f64-vec 4)) (Board-cells ,b))) ,@body))\n"), all),
        xaf_st_case("t9b-sized-vec-types-preserved-vs-values-flattened", concat("(struct (Router !e) (id i64))\n", "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n", "(def f ((b Board) (r (Router !io)) (g (vec (vec i64 2) 3))) -> i64\n", "  (let (((cs (f64-vec 4)) (Board-cells b)))\n", "    (let (((n (i64-vec 5)) (make-counts cs)))\n", "      (or (len n) (or (len g) 0)))))\n"), concat("(struct (Router !e) (id i64))\n", "(struct Board (cells (f64-vec 4)) (tags (vec str 3)))\n", "(def f ((b Board) (r (Router !io)) (g (vec (vec i64 2) 3))) -> i64\n", "  (let* (((cs (f64-vec 4)) (Board-cells b))\n", "         ((n (i64-vec 5)) (make-counts cs)))\n", "    (or (len n) (len g) 0)))\n"), all),
        xaf_st_case("t9b-no-false-fold-macros", concat("(defmacro wrap-cells (x) `(vec ,x 3))\n", "(defmacro mk-sized (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n", "  (let (((a (f64-vec 4)) cs))\n", "    (bind ((b (f64-vec 4)) (q (vec str 3))) (values a ts)\n", "      (funcall\n", "        (lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ 9 2)))\n", "        b))))\n"), concat("(defmacro wrap-cells (x) `(vec ,x 3))\n", "(defmacro mk-sized (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n", "  (let (((a (f64-vec 4)) cs))\n", "    (bind ((b (f64-vec 4)) (q (vec str 3))) (values a ts)\n", "      (funcall (mk-sized 9) b))))\n"), all_fold),
        xaf_st_unchanged(
            "t9b-no-false-fold-discovered",
            concat("(defmacro wrap-cells (x) `(vec ,x 3))\n", "(defmacro wrap-f64 (n) `(f64-vec ,n))\n", "(defmacro wrap-eff (e) `(Router ,e))\n", "(struct (Router !e) (id i64))\n", "(type Cells (f64-vec 4))\n", "(type Tags (vec str 3))\n", "(def f ((cs (f64-vec 4)) (ts (vec str 3)) (r (Router !io))) -> i64\n", "  (let (((a (f64-vec 4)) cs))\n", "    (+ (len a) (len ts))))\n"),
            fold_disc
        )
    )
}

/// Wave-T9B part 2: discovery skips sized and effect types, Tier-2 folds valid static forms but rejects
/// unquoted lengths and module-local types, and effect-variable params never count as unique.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t9b_discover_t2() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    let dcfg_ho = vec![true, "auto-mac-", 1, 15, true];
    xaf_all_pass(
        {
            let s_disc = concat("(struct (Router !e) (id i64))\n", "(type (RouteOf a !e) (Route a i64 !e))\n", "(type U1 (vec (f64-vec 4) 3))\n", "(type U2 (vec (f64-vec 4) 3))\n", "(type U3 (vec (f64-vec 4) 3))\n", "(type U4 (vec (f64-vec 4) 3))\n", "(def f1 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n", "(def f2 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n", "(def f3 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n", "(def f4 ((x (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at x 0))\n", "(def g (p)\n", "  (list\n", "    (lambda ((a (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at a 0))\n", "    (lambda ((b (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at b 0))\n", "    (lambda ((c (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at c 0))\n", "    (lambda ((d (vec (f64-vec 4) 3)) (r (Router !io))) -> (f64-vec 4) (at d 0))))\n");
            xaf_st_no_type_candidates("t9b-no-false-discover-macros-and-ho", "t9b.aln", s_disc, dcfg_low, dcfg_ho)
        },
        xaf_st_case_with_prefix("t9b-t2-allow-valid-static-sized-vec-effect-arg", concat("(struct (Router !e) (id i64))\n", "(struct Board (cells (f64-vec 4)))\n", "(defmacro mk-cells (v) `(lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ ,v 2))))\n", "(defmacro mk-tags (v) `(lambda ((ts (vec str 3))) -> (vec str 3) (if (len ts) ts ,v)))\n", "(defmacro mk-grid (v) `(lambda ((g (vec (vec i64 2) 3))) -> i64 (+ (len g) (+ ,v 2))))\n", "(defmacro mk-let (v) `(let (((cs (f64-vec 4)) (Board-cells ,v))) (len cs)))\n", "(defmacro mk-rest (v) `(lambda ((a i64) &rest (xs (list (u8-vec 8)))) -> i64 (+ (+ a (len xs)) (+ ,v 2))))\n", "(defmacro mk-eff (v) `(lambda ((r (Router !io))) -> (Router !io) (if ,v r r)))\n", "(defmacro mk-evar (v) `(lambda ((r (Router !e))) -> i64 (+ (Router-id r) (+ ,v 2))))\n", "(def f (b q)\n"), concat("  (list\n", "    (lambda ((cs (f64-vec 4))) -> i64 (+ (len cs) (+ 9 2)))\n", "    (lambda ((ts (vec str 3))) -> (vec str 3) (if (len ts) ts q))\n", "    (lambda ((g (vec (vec i64 2) 3))) -> i64 (+ (len g) (+ 9 2)))\n", "    (let (((cs (f64-vec 4)) (Board-cells b))) (len cs))\n", "    (lambda ((a i64) &rest (xs (list (u8-vec 8)))) -> i64 (+ (+ a (len xs)) (+ 9 2)))\n", "    (lambda ((r (Router !io))) -> (Router !io) (if q r r))\n", "    (lambda ((r (Router !e))) -> i64 (+ (Router-id r) (+ 9 2)))))\n"), concat("  (list (mk-cells 9)\n", "    (mk-tags q)\n", "    (mk-grid 9)\n", "    (mk-let b)\n", "    (mk-rest 9)\n", "    (mk-eff q)\n", "    (mk-evar 9)))\n"), all_fold),
        xaf_st_unchanged(
            "t9b-t2-reject-unquoted-length-and-modlocal",
            concat("(module m\n", "  (export run)\n", "  (type MyTy str)\n", "  (defmacro m-unq-len (n v) `(lambda ((xs (vec i64 ,n))) (+ (+ (len xs) 1) (+ ,v 2))))\n", "  (defmacro m-unq-elem (ty v) `(lambda ((xs (vec ,ty 3))) (+ (+ (len xs) 1) (+ ,v 2))))\n", "  (defmacro m-mod-vec (v) `(lambda ((xs (vec MyTy 3))) (+ (+ (len xs) 1) (+ ,v 2))))\n", "  (defmacro m-mod-cells (v) `(let (((cs (f64-vec 4)) (make-cells MyTy))) (+ (len cs) (+ ,v 2))))\n", "  (def (run MyTy) ((p MyTy)) -> i64\n", "    (list\n", "      (lambda ((xs (vec i64 3))) (+ (+ (len xs) 1) (+ 9 2)))\n", "      (lambda ((xs (vec MyTy 3))) (+ (+ (len xs) 1) (+ 9 2)))\n", "      (let (((cs (f64-vec 4)) (make-cells MyTy))) (+ (len cs) (+ 9 2))))))\n"),
            all_fold
        ),
        xaf_st_thread_typing("t9b-effect-var-arg-not-unique-thread", all, concat("(struct (Router !e) (id i64))\n", "(type (RouteOf a !e) (Route a i64 !e))\n", "(struct (Route v w !e) (k v) (val w))\n"), ("(def f-cells ((c (f64-vec 4))) -> (f64-vec 4)")("c", "a", "b", None), ("(def f-grid ((g (vec (vec i64 2) 3))) -> (vec (vec i64 2) 3)")("g", "a", "b", None), ("(def f-router ((r (Router !io))) -> (Router !io)")("r", "a", "b", None), ("(def f-alias ((r (RouteOf str !io))) -> (RouteOf str !io)")("r", "a", "b", None), ("(def f-uniq ((v (!vec i64))) -> (!vec i64)")("v", "a", "b", true))
    )
}

/// Self-test suite covering Wave-T9B typing features: effect-parameterized `struct`/`data`/`type`
/// headers and their `!io` applications, plus length-indexed vectors `(vec T N)` and
/// `(f64-vec N)`..`(u8-vec N)`, across idempotent formatting, folding, discovery, and Tier-2 safety.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t9b_self_tests() -> Val {
    xaf_all_pass(xaf_st_t9b_format_fold(), xaf_st_t9b_discover_t2())
}

/// Wave-T9C part 1: canonical trait/impl and constrained headers stay byte-exact, rebuilt members
/// lay out one per line, long headers stay on the head line, and formatting twice equals once.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t9c_layout() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let s_canon = concat(";; Total ordering over one type.\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "\n", ";; Machine integers order by value.\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (cond\n", "      ((fx< x y) -1)\n", "      ((fx> x y) 1)\n", "      (t 0)))\n", "  (def- eqv ((x i64) (y i64)) -> bool (fx= x y)))\n", "\n", ";; Pick the larger of two ordered values, tagging the comparison.\n", "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n", "  (if (fx> (cmp x y) 0) x y))\n", "\n", ";; Equality over one constrained type variable.\n", "(def (same (a Eq)) ((x a) (y a)) -> bool\n", "  (eqv x y))\n");
    let s_messy_impl = concat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "\n", "(impl (Ord i64)\n", "       (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 (if (fx> x y) 1 0)))\n", "    (def eqv ((x i64) (y i64)) -> bool (fx= x y)))\n");
    let s_messy_impl_out = concat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (cond\n", "      ((fx< x y) -1)\n", "      ((fx> x y) 1)\n", "      (t 0)))\n", "  (def eqv ((x i64) (y i64)) -> bool (fx= x y)))\n");
    xaf_all_pass(
        xaf_st_unchanged("t9c-trait-impl-constrained-headers-stable", s_canon, all),
        xaf_st_unchanged("t9c-trait-impl-constrained-headers-stable-fold", s_canon, all_fold),
        xaf_st_case("t9c-impl-members-reindent-one-per-line", s_messy_impl, s_messy_impl_out, all),
        xaf_st_case("t9c-trait-member-never-collapsed-inline", "(trait (Sh a) (def shw ((x a)) -> str (let ((p (pre x))) (let ((q (post p))) (str q)))))\n", concat("(trait (Sh a)\n", "  (def shw ((x a)) -> str\n", "    (->> x\n", "      pre\n", "      post\n", "      str)))\n"), all),
        xaf_st_case("t9c-long-trait-impl-header-stays-on-head-line", concat("(impl (Ordering (map str (vec (pair i64 i64) 32)) (list str) i64 bool f64)\n", "       (def cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 (if (fx> x y) 1 0))))\n", "(trait (Ordering (vvvvvvvvvvvvvvvvvvvvvvvvvvvv a) (wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww b) c)\n", "    (def cmp ((x a) (y b)) -> i64 (let ((p (pre x))) (let ((q (post p))) (fin q)))))\n"), concat("(impl (Ordering (map str (vec (pair i64 i64) 32)) (list str) i64 bool f64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (cond\n", "      ((fx< x y) -1)\n", "      ((fx> x y) 1)\n", "      (t 0))))\n", "(trait (Ordering (vvvvvvvvvvvvvvvvvvvvvvvvvvvv a) (wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww b) c)\n", "  (def cmp ((x a) (y b)) -> i64\n", "    (->> x\n", "      pre\n", "      post\n", "      fin)))\n"), all),
        xaf_st_case("t9c-constrained-header-kept-on-def-line", concat("(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n", "  (let ((c (cmp x y)))\n", "    (let ((d (sign c)))\n", "      (if (fx> d 0) x y))))\n", "(def (same (a Eq)) ((x a) (y a)) -> bool\n", "  (let ((u (norm x)))\n", "    (let ((v (norm y)))\n", "      (eqv u v))))\n"), concat("(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a !e\n", "  (let* ((c (cmp x y))\n", "         (d (sign c)))\n", "    (if (fx> d 0) x y)))\n", "(def (same (a Eq)) ((x a) (y a)) -> bool\n", "  (let* ((u (norm x))\n", "         (v (norm y)))\n", "    (eqv u v)))\n"), all),
        {
            let (okf1, chgf1, outf1) = xaf_format_source(s_messy_impl, all);
            let (okf2, chgf2, outf2) = xaf_format_source(outf1, all);
            let (okf3, chgf3, outf3) = xaf_format_source(outf2, all);
            if (al_truthy(&(okf1)) &&
                al_truthy(&(okf2)) &&
                al_truthy(&(okf3)) &&
                (!(outf1 == s_messy_impl)) &&
                (outf2 == outf1) &&
                (outf3 == outf1)) {
                print("  [PASS] t9c-format-twice-equals-once");
                true
            } else {
                print(concat("[FAIL] t9c-format-twice-equals-once:\n", outf1, "\n--\n", outf2));
                None
            }
        }
    )
}

/// Wave-T9C part 2: trait/impl syntax is never folded or discovered as a macro call site, while impl
/// member bodies still fold and constrained type params never count as unique.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t9c_fold_discover() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let fold_disc = vec![None, None, None, None, true, true];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    let dcfg_ho = vec![true, "auto-mac-", 1, 15, true];
    let s_trait_impl_macros = concat("(defmacro cmp-sig (r)\n", "  `(cmp ((x a) (y a)) -> ,r))\n", "(defmacro ord-of (k)\n", "  `(Ord (map ,k i64)))\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord (map str i64))\n", "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n", "(def mirror (f)\n", "  (list (f (cmp ((x a) (y a)) -> i64)) (f (Ord (map str i64)))))\n");
    let s_trait_impl_macros_out = concat("(defmacro cmp-sig (r)\n", "  `(cmp ((x a) (y a)) -> ,r))\n", "(defmacro ord-of (k)\n", "  `(Ord (map ,k i64)))\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord (map str i64))\n", "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n", "(def mirror (f)\n", "  (list (f (cmp-sig i64)) (f (ord-of str))))\n");
    let s_disc_trait = concat("(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "(trait (Eq a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord i64)\n", "  (def c1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n", "  (def c2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n");
    let s_disc_def = concat("(def c1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n", "(def c2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3)))\n");
    xaf_all_pass(
        xaf_st_case("t9c-no-false-fold-macros-trait-impl", s_trait_impl_macros, s_trait_impl_macros_out, all_fold),
        xaf_st_case("t9c-no-false-fold-discovered-trait-impl", s_trait_impl_macros, s_trait_impl_macros_out, fold_disc),
        xaf_st_unchanged(
            "t9c-no-fold-whole-trait-impl-form",
            concat("(defmacro mk-impl (b)\n", "  `(impl (Ord i64)\n", "     (def cmp ((x i64) (y i64)) -> i64 ,b)))\n", "(defmacro mk-trait (nm)\n", "  `(trait (,nm a)\n", "     (cmp ((x a) (y a)) -> i64)\n", "     (eqv ((x a) (y a)) -> bool)))\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (eqv ((x a) (y a)) -> bool))\n"),
            all_fold
        ),
        xaf_st_case("t9c-tier2-still-folds-impl-member-body", concat("(defmacro inc1 (x)\n", "  `(+ (* ,x 2) 1))\n", "(def top-use ((n i64)) -> i64\n", "  (+ (* n 2) 1))\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (+ (* x 2) 1)))\n"), concat("(defmacro inc1 (x)\n", "  `(+ (* ,x 2) 1))\n", "(def top-use ((n i64)) -> i64\n", "  (inc1 n))\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64\n", "    (inc1 x)))\n"), all_fold),
        {
            let (okd1, outd1, topd1) = xaf_discover_sources(vec![cons("t9c-trait.aln", s_disc_trait)], dcfg_low);
            let (okd2, outd2, topd2) = xaf_discover_sources(vec![cons("t9c-trait.aln", s_disc_trait)], dcfg_ho);
            let (okd3, outd3, topd3) = xaf_discover_sources(vec![cons("t9c-def.aln", s_disc_def)], dcfg_low);
            if (al_truthy(&(okd1)) &&
                topd1.is_none() &&
                al_truthy(&(okd2)) &&
                topd2.is_none() &&
                al_truthy(&(okd3)) &&
                (xaf_list_len(topd3) == 1)) {
                print("  [PASS] t9c-no-false-discover-macros-and-ho");
                true
            } else {
                print(concat("[FAIL] t9c-no-false-discover-macros-and-ho:\n", outd1, "\n", outd2, "\n", outd3));
                None
            }
        },
        xaf_st_thread_typing("t9c-constrained-tparam-is-not-unique", all, "(import other/mod)\n", ("(def (f-plain a) ((c a)) -> a")("c", "p", "q", None), ("(def (f-constrained (a Ord Eq) !e) ((c a)) -> a !e")("c", "p", "q", None))
    )
}

/// Wave-T9C part 3: trait and impl methods shadow same-named Tier-1 and Tier-2 macros, while
/// lexically bound `trait`/`impl` names are still formatted as ordinary calls.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t9c_shadowing() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    xaf_all_pass(
        xaf_st_case("t9c-no-fold-t1-shadowed-by-trait-method", concat("(import macros)\n", "(trait (Guard a) (when ((x a)) -> a))\n", "(impl (Guard i64) (def when ((x i64)) -> i64 x))\n", "(def (use-it (a Guard)) ((x a)) -> a\n", "  (if (fx> 1 0) (when x) nil))\n", "(def (other (a Guard)) ((x a)) -> a\n", "  (let ((v (lookup x)))\n", "    (if v (+ v 1) 0)))\n"), concat("(import macros)\n", "(trait (Guard a) (when ((x a)) -> a))\n", "(impl (Guard i64) (def when ((x i64)) -> i64 x))\n", "(def (use-it (a Guard)) ((x a)) -> a\n", "  (if (fx> 1 0) (when x) nil))\n", "(def (other (a Guard)) ((x a)) -> a\n", "  (if-let (v (lookup x))\n", "    (+ v 1)\n", "    0))\n"), all_fold),
        xaf_st_case("t9c-fold-t1-when-no-trait-shadow", concat("(import macros)\n", "(trait (Guard a) (grd ((x a)) -> a))\n", "(impl (Guard i64) (def grd ((x i64)) -> i64 x))\n", "(def (use-it (a Guard)) ((x a)) -> a\n", "  (if (fx> 1 0) (grd x) nil))\n"), concat("(import macros)\n", "(trait (Guard a) (grd ((x a)) -> a))\n", "(impl (Guard i64) (def grd ((x i64)) -> i64 x))\n", "(def (use-it (a Guard)) ((x a)) -> a\n", "  (when (fx> 1 0) (grd x)))\n"), all_fold),
        xaf_st_case_with_prefix("t9c-no-fold-t2-macro-shadowed-by-impl-method", concat("(defmacro cmp (x y)\n", "  `(+ (* ,x 2) ,y))\n", "(defmacro inc1 (x)\n", "  `(+ (* ,x 3) 1))\n", "(trait (Ord a)\n", "  (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord i64)\n", "  (def cmp ((x i64) (y i64)) -> i64 (fx- x y)))\n", "(def (use-it (a Ord)) ((x i64) (y i64)) -> i64\n"), "  (list (+ (* x 2) y) (+ (* y 3) 1)))\n", "  (list (+ (* x 2) y) (inc1 y)))\n", all_fold),
        xaf_st_unchanged(
            "t9c-no-fold-t2-shadowed-by-module-trait-method",
            concat("(defmacro cmp (x y)\n", "  `(+ (* ,x 2) ,y))\n", "(module m\n", "  (trait (Ord a)\n", "    (cmp ((x a) (y a)) -> i64))\n", "  (def use-m ((x i64) (y i64)) -> i64\n", "    (+ (* x 2) y)))\n", "(def use-top ((x i64) (y i64)) -> i64\n", "  (+ (* x 2) y))\n"),
            all_fold
        ),
        xaf_st_case("t9c-lexically-bound-trait-impl-names-still-formatted", concat("(def uses-trait-var () -> i64\n", "  (let ((trait (lambda (x y) (fx+ x y)))\n", "        (impl (lambda (x y) (fx* x y))))\n", "    (let ((a (trait 1 (if (fx> 2 1) 3 (if (fx> 1 0) 4 5)))))\n", "      (impl a 2))))\n"), concat("(def uses-trait-var () -> i64\n", "  (let* ((trait (lambda (x y) (fx+ x y)))\n", "         (impl (lambda (x y) (fx* x y)))\n", "         (a\n", "           (trait 1\n", "             (cond\n", "               ((fx> 2 1) 3)\n", "               ((fx> 1 0) 4)\n", "               (t 5)))))\n", "    (impl a 2)))\n"), all)
    )
}

/// Wave-T9C part 4: every impl member spelling and effect-variable member formats, plus W10 regressions
/// for nil params, synthetic dotted nodes, and stream-mode prescan parity.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t9c_members_w10() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    xaf_all_pass(
        xaf_st_case("t9c-impl-member-spellings-and-rest-params", concat("(impl (Ex i64)\n", "  (def m1 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n", "  (def- m2 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n", "  (defun m3 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n", "  (defun-local m4 ((x i64)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q))))\n", "  (def m5 args (let ((p (f1 args))) (let ((q (f2 p))) (f3 q)))))\n"), concat("(impl (Ex i64)\n", "  (def m1 ((x i64)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3))\n", "  (def- m2 ((x i64)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3))\n", "  (defun m3 ((x i64)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3))\n", "  (defun-local m4 ((x i64)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3))\n", "  (def m5 args\n", "    (->> args\n", "      f1\n", "      f2\n", "      f3)))\n"), all),
        xaf_st_case("t9c-impl-member-effect-var-not-unique", concat("(def step1 (x) x)\n", "(def step2 (x) x)\n", "(def step3 (x) x)\n", "(impl (Ord i64)\n", "  (def (cmp !e) ((r (Box !e))) -> (Box !e) !e\n", "    (let* ((p (step1 r)) (q (step2 p))) (step3 q))))\n"), concat("(def step1 (x) x)\n", "(def step2 (x) x)\n", "(def step3 (x) x)\n", "(impl (Ord i64)\n", "  (def (cmp !e) ((r (Box !e))) -> (Box !e) !e\n", "    (->> r\n", "      step1\n", "      step2\n", "      step3)))\n"), all),
        xaf_st_unchanged(
            "w10-def-nil-params-preserves-return-type-and-contracts",
            concat("(defmacro my-vec (a) `(or ,a (vec ,a 4)))\n", "(def f nil -> (or i64 (vec i64 4))\n", "  (ensures (if (> result 0) t (if (= result 0) t nil)))\n", "  (vec 1 2 3 4))\n", "(def g () -> (fn () (or i64 (vec i64 4)))\n", "  (lambda nil -> (or i64 (vec i64 4))\n", "    (vec 1 2 3 4)))\n"),
            all_fold
        ),
        xaf_st_case_with_prefix("w10-def-nil-params-still-formats-body", "(def f nil -> (or i64 (or str bool))\n  (requires (and (> 1 0) (and (> 2 0) t)))\n", "  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n", "  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all),
        {
            let (_ok, items, _tr) = xaf_parse_cst("(a b . c)");
            let dot_nd = xaf_disc_strip_spans(xaf_item_node(head(items)));
            let emitted = xaf_emit_node("", dot_nd, 0);
            let ok = (emitted == "(a b . c)");
            if al_truthy(&(ok)) {
                print("  [PASS] w10-emit-synthetic-dot-node");
                true
            } else {
                print(concat("[FAIL] w10-emit-synthetic-dot-node: got=", emitted));
                None
            }
        },
        xaf_st_thread_typing("w10-stream-prescan-def-evar-parity", all, xaf_st_repeat(60, ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", None), ("(def (run-e !e) ((r (fn () i64 !e))) -> i64 !e")("r", "p", "q", None))
    )
}

/// Wave T9C self-tests: `trait`/`impl` declarations and constrained generic headers stay byte-exact,
/// lay out one member per line when rebuilt, and are never folded or discovered as macro call sites.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t9c_self_tests() -> Val {
    xaf_all_pass(
        xaf_st_t9c_layout(),
        xaf_st_t9c_fold_discover(),
        xaf_st_t9c_shadowing(),
        xaf_st_t9c_members_w10()
    )
}

/// Wave T11 self-tests: `int`/`num` types, `:super` supertraits, default `def` trait methods,
/// and parameterized `impl` headers stay clean, idempotent, and free of false folding or discovery.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t11_self_tests() -> Val {
    xaf_all_pass(
        xaf_st_t11_types(),
        xaf_st_t11_supertraits(),
        xaf_st_t11_param_impls(),
        xaf_st_t11_headers(),
        xaf_st_t11_idempotence(),
        xaf_st_t11_impl_members()
    )
}

/// Wave T11 part 1: `int` and `num` in every type position stay byte-identical, call positions still format
/// and thread, and neither macro folding nor type discovery fires on repeated type syntax.
// !caps: (!io !fs !exec)
pub fn xaf_st_t11_types() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    let dcfg_ho = vec![true, "auto-mac-", 1, 15, true];
    let s_int_num_types = concat("(type BigInt int)\n", "(type Qty num)\n", "(type OptInt (? int))\n", "(type IntOrStr (or int str))\n", "(type NumFn (fn (int) num))\n", "(type IntNumTup (tuple int num))\n", "(type IntNumVals (values int num))\n", "(type Containers (pair (list int) (pair (vec num) (pair (map str int) (pvec int)))))\n", "(struct Ledger (id int) (bal num) (tags (map str int)))\n", "(struct Counter (val num))\n", "(data Measure\n", "  (Exact (n int))\n", "  (Approx (v num))\n", "  (Batch (xs (vec num)) (ys (pvec int))))\n", "(def f1 ((a int) (b num) (c (? int)) (d (or int str))) -> (values int num)\n", "  (let* (((x int) a)\n", "         ((y num) b))\n", "    (values x y)))\n", "(def- f2 ((xs (list int)) (vs (vec num)) (m (map str int)) (p (pvec int)) (g (fn (int) num))) -> (tuple int num)\n", "  (bind ((k int) (v num)) (f1 (car xs) (at vs 0) nil (car xs))\n", "    (mv-let ((u int) (w num)) (values k (funcall g k))\n", "      (list u w (len m) (len p)))))\n", "(defun f3 ((x int) &rest (rs (list int))) -> (or int str)\n", "  (let (((n int) (len rs)))\n", "    (+ x n)))\n", "(defun-local f4 ((f (fn (int) num))) -> (fn (int) num)\n", "  (lambda ((z int)) -> num\n", "    (funcall f z)))\n", "(def f5 () -> (fn () int)\n", "  (lambda nil -> int 0))\n");
    xaf_all_pass(
        xaf_st_unchanged("t11-int-num-all-type-positions-unchanged", s_int_num_types, all),
        xaf_st_case("t11-int-call-position-still-formatted-and-threaded", concat("(import other/mod)\n", "(def to-int-chain ((x num)) -> int\n", "  (let ((a (str x)))\n", "    (let ((b (int a)))\n", "      (str b))))\n", "(def parse-pair ((s str) (n int)) -> (values int num)\n", "  (let (((v int) (int s)))\n", "    (let (((w num) (+ v n)))\n", "      (values v w))))\n"), concat("(import other/mod)\n", "(def to-int-chain ((x num)) -> int\n", "  (->> x\n", "    str\n", "    int\n", "    str))\n", "(def parse-pair ((s str) (n int)) -> (values int num)\n", "  (let* (((v int) (int s))\n", "         ((w num) (+ v n)))\n", "    (values v w)))\n"), all),
        xaf_st_case_with_prefix("t11-int-num-no-false-fold-macros", concat("(defmacro wrap-list (x) `(list (list ,x)))\n", "(defmacro wrap-vec (x) `(vec (vec ,x)))\n", "(defmacro wrap-or (x) `(or ,x str bool))\n", "(defmacro to-int-inc (x) `(+ (int ,x) 1))\n", "(type IntList (list (list int)))\n", "(type NumVec (vec (vec num)))\n", "(type IntOrStr (or int str bool))\n", "(struct Box (xs (list (list int))) (vs (vec (vec num))) (u (or int str bool)))\n", "(data Val (IV (n int)) (NV (v num)) (LV (xs (list (list int)))))\n", "(def f ((a (list (list int))) (b (vec (vec num))) (c (or int str bool)) &rest (rs (list (list int)))) -> (fn (int) num)\n", "  (let (((y (or int str bool)) c))\n", "    (bind ((p (list (list int))) (q (vec (vec num)))) (values a b)\n", "      (lambda ((z int)) -> num\n"), "        (list (+ (int z) 1) (or y str bool))))))\n", "        (list (to-int-inc z) (wrap-or y))))))\n", all_fold),
        {
            let s_disc = concat("(type T1 (list int))\n", "(type T2 (list int))\n", "(type T3 (vec num))\n", "(type T4 (vec num))\n", "(type T5 (or int str))\n", "(type T6 (or int str))\n", "(type T7 (fn (int) num))\n", "(type T8 (fn (int) num))\n", "(def f1 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 1 2))\n", "(def f2 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 3 4))\n", "(def f3 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 5 6))\n", "(def f4 ((a (list int)) (b (vec num)) (c (map str int)) (d (pvec int))) -> (values int num) (values 7 8))\n", "(def g ()\n", "  (list\n", "    (lambda nil -> (list int) nil)\n", "    (lambda nil -> (list int) nil)\n", "    (lambda nil -> (vec num) (vec))\n", "    (lambda nil -> (vec num) (vec))))\n");
            xaf_st_no_type_candidates("t11-int-num-no-false-discover-macros-and-ho", "t11-types.aln", s_disc, dcfg_low, dcfg_ho)
        }
    )
}

/// Wave T11 part 2: single and multiple `:super` supertrait headers stay unchanged, default trait-method
/// bodies still flatten, header comments survive, and a default method never shadows a macro of the same name.
// !caps: (!io !fs !exec)
pub fn xaf_st_t11_supertraits() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let s_super_canon = concat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def lt ((x a) (y a)) -> bool\n", "    (fx< (cmp x y) 0)))\n", "\n", "(trait (PrettyOrd a) :super ((Eq a) (Show a))\n", "  (pord ((x a) (y a)) -> i64)\n", "  (def show-cmp ((x a) (y a)) -> str\n", "    (str (pord x y))))\n");
    xaf_all_pass(
        xaf_st_unchanged("t11-supertrait-single-and-multi-unchanged", s_super_canon, all),
        xaf_st_case("t11-supertrait-default-method-flattened-bodyless-kept", concat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n", "  (def lt ((x a) (y a)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r)))\n", "  (def sign ((x a) (y a)) -> i64 (if (fx< (cmp x y) 0) -1 (if (fx> (cmp x y) 0) 1 0))))\n", "(trait (RichOrd a) :super ((Eq a) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64)\n", "  (def pipe ((x a)) -> str (let ((p (f1 x))) (let ((q (f2 p))) (f3 q)))))\n"), concat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n", "  (def lt ((x a) (y a)) -> bool\n", "    (let* ((c (cmp x y))\n", "           (r (fx< c 0)))\n", "      r))\n", "  (def sign ((x a) (y a)) -> i64\n", "    (cond\n", "      ((fx< (cmp x y) 0) -1)\n", "      ((fx> (cmp x y) 0) 1)\n", "      (t 0))))\n", "(trait (RichOrd a) :super ((Eq a) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64)\n", "  (def pipe ((x a)) -> str\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3)))\n"), all),
        xaf_st_case("t11-supertrait-header-comments-preserved", concat("(trait (Ord a) :super (Eq a) ; extends Eq\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def lt ((x a) (y a)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r))))\n", "(trait (ShowOrd a)\n", "  ;; requires both Eq and Show\n", "  :super ((Eq a) (Show a))\n", "  (def tag ((x a)) -> i64 (let ((p (f1 x))) (let ((q (f2 p))) (f3 q)))))\n"), concat("(trait (Ord a) :super (Eq a) ; extends Eq\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def lt ((x a) (y a)) -> bool\n", "    (let* ((c (cmp x y))\n", "           (r (fx< c 0)))\n", "      r)))\n", "(trait (ShowOrd a)\n", "  ;; requires both Eq and Show\n", "  :super ((Eq a) (Show a))\n", "  (def tag ((x a)) -> i64\n", "    (->> x\n", "      f1\n", "      f2\n", "      f3)))\n"), all),
        xaf_st_case("t11-default-trait-method-shadows-t1-and-t2-not-super", concat("(import macros)\n", "(defmacro lt (a b) `(< (* ,a 2) ,b))\n", "(defmacro clone (x) `(+ (* ,x 3) 1))\n", "(trait (Guard a) :super (Clone a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def when ((x a)) -> a x)\n", "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n", "(def use-sites ((x i64) (y i64)) -> (list any)\n", "  (list\n", "    (if (fx> x 0) (when x) nil)\n", "    (let ((v (lookup x)))\n", "      (if v (+ v 1) 0))\n", "    (< (* x 2) y)\n", "    (+ (* x 3) 1)))\n"), concat("(import macros)\n", "(defmacro lt (a b) `(< (* ,a 2) ,b))\n", "(defmacro clone (x) `(+ (* ,x 3) 1))\n", "(trait (Guard a) :super (Clone a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def when ((x a)) -> a x)\n", "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n", "(def use-sites ((x i64) (y i64)) -> (list any)\n", "  (list (if (fx> x 0) (when x) nil)\n", "    (if-let (v (lookup x))\n", "      (+ v 1)\n", "      0)\n", "    (< (* x 2) y)\n", "    (clone x)))\n"), all_fold)
    )
}

/// Wave T11 part 3: parameterized `impl` headers stay unchanged while their member bodies transform, an empty
/// parameterized impl is kept, and no trait or impl name is mistaken for a macro or a type parameter.
// !caps: (!io !fs !exec)
pub fn xaf_st_t11_param_impls() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    xaf_all_pass(
        xaf_st_case("t11-param-impl-headers-unchanged-bodies-transformed", concat("(struct (Box a) (val a))\n", "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (if (null xs) -1 (if (null ys) 1 0))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 (let ((u (f1 p1))) (let ((v (f2 u))) (f3 v)))))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x (Box a)) (y (Box a))) -> i64 (let ((vx (Box-val x))) (let ((vy (Box-val y))) (cmp vx vy)))))\n", "(impl (a) (Show (Tree a))\n", "  (def show ((t (Tree a))) -> str (let ((s (to-str t))) (let ((r (wrap s))) r))))\n"), concat("(struct (Box a) (val a))\n", "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n", "    (cond\n", "      ((null xs) -1)\n", "      ((null ys) 1)\n", "      (t 0))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n", "    (->> p1\n", "      f1\n", "      f2\n", "      f3)))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x (Box a)) (y (Box a))) -> i64\n", "    (let* ((vx (Box-val x))\n", "           (vy (Box-val y)))\n", "      (cmp vx vy))))\n", "(impl (a) (Show (Tree a))\n", "  (def show ((t (Tree a))) -> str\n", "    (let* ((s (to-str t))\n", "           (r (wrap s)))\n", "      r)))\n"), all),
        xaf_st_case("t11-param-impl-empty-and-no-false-trait-shadow", concat("(struct Counter (val num))\n", "(defmacro ord (x) `(+ (* ,x 2) 1))\n", "(defmacro cmp (x y) `(- (* ,x 3) ,y))\n", "(defmacro Counter-num (x) `(+ ,x 99))\n", "(impl ((a Ord)) (Ord (list a)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def f ((x i64) (y i64)) -> (list i64)\n", "  (list (+ (* x 2) 1) (- (* x 3) y) (+ x 99)))\n"), concat("(struct Counter (val num))\n", "(defmacro ord (x) `(+ (* ,x 2) 1))\n", "(defmacro cmp (x y) `(- (* ,x 3) ,y))\n", "(defmacro Counter-num (x) `(+ ,x 99))\n", "(impl ((a Ord)) (Ord (list a)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def f ((x i64) (y i64)) -> (list i64)\n", "  (list (ord x) (- (* x 3) y) (Counter-num x)))\n"), all_fold),
        xaf_st_case("t11-tparam-in-trait-default-and-param-impl-not-unique", concat("(import other/mod)\n", "(def step1 (x) x)\n", "(def step2 (x) x)\n", "(def step3 (x) x)\n", "(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def norm ((x a)) -> a\n", "    (let* ((p (step1 x)) (q (step2 p))) (step3 q))))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x a) (y a)) -> i64\n", "    (let* ((p (step1 x)) (q (step2 p))) (step3 q))))\n"), concat("(import other/mod)\n", "(def step1 (x) x)\n", "(def step2 (x) x)\n", "(def step3 (x) x)\n", "(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def norm ((x a)) -> a\n", "    (->> x\n", "      step1\n", "      step2\n", "      step3)))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x a) (y a)) -> i64\n", "    (->> x\n", "      step1\n", "      step2\n", "      step3)))\n"), all)
    )
}

/// Wave T11 part 4: macro folding inside trait and parameterized impl headers folds only real call sites, and
/// neither discovery mode proposes a candidate from a repeated supertrait header or default-method body.
// !caps: (!io !fs !exec)
pub fn xaf_st_t11_headers() -> Val {
    let all_fold = vec![true, true, true, true, true, None];
    let fold_disc = vec![None, None, None, None, true, true];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    let dcfg_ho = vec![true, "auto-mac-", 1, 15, true];
    xaf_all_pass(
        {
            let s_hdr_fold = concat("(defmacro super-eq (a) `(Eq (list ,a)))\n", "(defmacro ord-list (a) `(Ord (list ,a)))\n", "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n", "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(trait (Ord a) :super (Eq (list a))\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def bump ((x i64)) -> i64 (+ (* x 2) 1)))\n", "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (+ (* (len xs) 2) 1)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def mirror (f)\n", "  (list (f (Eq (list a))) (f (Ord (list a))) (f (Ord (pair a b)))))\n");
            let s_hdr_fold_out = concat("(defmacro super-eq (a) `(Eq (list ,a)))\n", "(defmacro ord-list (a) `(Ord (list ,a)))\n", "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n", "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(trait (Ord a) :super (Eq (list a))\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def bump ((x i64)) -> i64\n", "    (inc1 x)))\n", "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n", "    (inc1 (len xs))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def mirror (f)\n", "  (list (f (super-eq a)) (f (ord-list a)) (f (ord-pair a b))))\n");
            let s_hdr_disc_out = concat("(defmacro super-eq (a) `(Eq (list ,a)))\n", "(defmacro ord-list (a) `(Ord (list ,a)))\n", "(defmacro ord-pair (a b) `(Ord (pair ,a ,b)))\n", "(defmacro inc1 (x) `(+ (* ,x 2) 1))\n", "(trait (Ord a) :super (Eq (list a))\n", "  (cmp ((x a) (y a)) -> i64)\n", "  (def bump ((x i64)) -> i64 (+ (* x 2) 1)))\n", "(trait (RichOrd a) :super ((Eq (list a)) (Show a))\n", "  (rcmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (+ (* (len xs) 2) 1)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 0))\n", "(def mirror (f)\n", "  (list (f (super-eq a)) (f (ord-list a)) (f (ord-pair a b))))\n");
            let (ok1, _c1, out1) = xaf_format_source(s_hdr_fold, all_fold);
            let (ok2, _c2, out2) = xaf_format_source(s_hdr_fold, fold_disc);
            if (al_truthy(&(ok1)) && (out1 == s_hdr_fold_out) && al_truthy(&(ok2)) && (out2 == s_hdr_disc_out)) {
                print("  [PASS] t11-no-false-fold-macros-and-discovered-new-headers");
                true
            } else {
                print(concat("[FAIL] t11-no-false-fold-macros-and-discovered-new-headers:\n", out1, "\n--\n", out2));
                None
            }
        },
        {
            let s_disc_hdrs = concat("(trait (Ord1 a) :super (Eq a)\n", "  (c1 ((x a) (y a)) -> i64)\n", "  (def d1 ((x a) (y a)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n", "(trait (Ord2 a) :super ((Eq a) (Show a))\n", "  (c2 ((x a) (y a)) -> i64)\n", "  (def d2 ((x a) (y a)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def m1 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def m2 ((x i64) (y i64)) -> i64 (list (+ (* x 7) 3) (+ (* y 7) 3) (+ (* x 7) 3))))\n");
            xaf_st_no_type_candidates("t11-no-false-discover-new-headers-and-defaults", "t11-hdrs.aln", s_disc_hdrs, dcfg_low, dcfg_ho)
        }
    )
}

/// Wave T11 part 5: formatting every construct of the wave twice equals formatting it once, with and without
/// folding, and stream mode over a padded source agrees byte for byte with the whole-file run.
// !caps: (!io !fs !exec)
pub fn xaf_st_t11_idempotence() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let s_idemp_all = concat("(type Qty num)\n", "(type IntPair (tuple int num))\n", "(struct (Box a) (val a) (cnt int) (wt num))\n", "(data (Tree a) (Leaf (v a)) (Node (l (Tree a)) (r (Tree a))))\n", "(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> (or int (or str bool)))\n", "  (def lt ((x a) (y a)) -> bool\n", "    (let ((c (cmp x y)))\n", "      (let ((r (fx< c 0)))\n", "        r))))\n", "(trait (RichOrd a) :super ((Eq a) (Show a))\n", "  (rcmp ((x a) (y a)) -> int)\n", "  (def rtag ((x a) (y a)) -> int\n", "    (if (fx< (rcmp x y) 0) -1 (if (fx> (rcmp x y) 0) 1 0))))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n", "    (let ((n (len xs)))\n", "      (let ((m (len ys)))\n", "        (fx- n m)))))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n", "    (let ((a1 (step1 p1)))\n", "      (let ((a2 (step2 a1)))\n", "        (step3 a2)))))\n", "(impl ((a Ord)) (Ord (Box a))\n", "  (def cmp ((x (Box a)) (y (Box a))) -> i64\n", "    (let ((vx (Box-val x)))\n", "      (let ((vy (Box-val y)))\n", "        (cmp vx vy)))))\n", "(def parse-num ((s str) (k num)) -> int\n", "  (let ((n (int s)))\n", "    (let ((m (+ n k)))\n", "      (int m))))\n");
    xaf_all_pass(
        {
            let (ok1, _c1, out1) = xaf_format_source(s_idemp_all, all);
            let (ok2, chg2, out2) = xaf_format_source(out1, all);
            let (ok3, chg3, out3) = xaf_format_source(out2, all);
            let (okf1, _cf1, outf1) = xaf_format_source(s_idemp_all, all_fold);
            let (okf2, chgf2, outf2) = xaf_format_source(outf1, all_fold);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(ok2)) &&
                al_truthy(&(ok3)) &&
                al_truthy(&(okf1)) &&
                al_truthy(&(okf2)) &&
                (!(out1 == s_idemp_all)) &&
                (!al_truthy(&(chg2))) &&
                (out2 == out1) &&
                (!al_truthy(&(chg3))) &&
                (out3 == out1) &&
                (!al_truthy(&(chgf2))) &&
                (outf2 == outf1)) {
                print("  [PASS] t11-idempotent-twice-equals-once-all-constructs");
                true
            } else {
                print(concat("[FAIL] t11-idempotent-twice-equals-once-all-constructs:\n", out1, "\n--\n", out2));
                None
            }
        },
        {
            let pad = xaf_st_repeat(60, ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", None);
            let big_src = concat(pad, s_idemp_all);
            let (ok1, chg1, out1) = xaf_format_source(big_src, all);
            let (ok2, chg2, out2) = xaf_format_source(out1, all);
            let (ok_sm, _cs, out_sm) = xaf_format_source(s_idemp_all, all);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(chg1)) &&
                al_truthy(&(ok2)) &&
                (!al_truthy(&(chg2))) &&
                al_truthy(&(ok_sm)) &&
                (out1 == concat(pad, out_sm)) &&
                (out2 == out1)) {
                print("  [PASS] t11-stream-mode-parity-all-constructs");
                true
            } else {
                print(concat("[FAIL] t11-stream-mode-parity-all-constructs:\n", out1));
                None
            }
        }
    )
}

/// Wave T11 part 6: a macro call or a non-`def` form as an impl's first member stays a member rather than
/// becoming a header item, and every parameterized impl cons shape is classified the same way on a reformat.
// !caps: (!io !fs !exec)
pub fn xaf_st_t11_impl_members() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        {
            let s_in = concat("(defmacro gen-cmp (x) `(def cmp ((a i64) (b i64)) -> i64 ,x))\n", "(impl (Ord i64)\n", "  (gen-cmp (let ((u (f1 1))) (let ((v (f2 u))) (f3 v))))\n", "  (def lt ((x i64) (y i64)) -> bool (let ((c (cmp x y))) (let ((r (fx< c 0))) r))))\n");
            let s_out = concat("(defmacro gen-cmp (x) `(def cmp ((a i64) (b i64)) -> i64 ,x))\n", "(impl (Ord i64)\n", "  (gen-cmp (let ((u (f1 1))) (let ((v (f2 u))) (f3 v))))\n", "  (def lt ((x i64) (y i64)) -> bool\n", "    (let* ((c (cmp x y))\n", "           (r (fx< c 0)))\n", "      r)))\n");
            let (ok1, chg1, out1) = xaf_format_source(s_in, all);
            let (ok2, chg2, out2) = xaf_format_source(out1, all);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(chg1)) &&
                (out1 == s_out) &&
                al_truthy(&(ok2)) &&
                (!al_truthy(&(chg2))) &&
                (out2 == out1)) {
                print("  [PASS] t11-concrete-impl-macro-first-member-stays-member");
                true
            } else {
                print(concat("[FAIL] t11-concrete-impl-macro-first-member-stays-member:\n", out1));
                None
            }
        },
        {
            let s_in = concat("(impl (Ord Pt)\n", "  (with-defaults (cmp eqv))\n", "  (def lt ((x Pt) (y Pt)) -> bool (if (fx< (cmp x y) 0) t (if (fx> (cmp x y) 0) nil nil))))\n", "(impl (Ord (Box i64))\n", "  (note-impl \"box\")\n", "  (def cmp ((x (Box i64)) (y (Box i64))) -> i64 (let ((a (Box-val x))) (let ((b (Box-val y))) (fx- a b)))))\n");
            let s_out = concat("(impl (Ord Pt)\n", "  (with-defaults (cmp eqv))\n", "  (def lt ((x Pt) (y Pt)) -> bool\n", "    (cond\n", "      ((fx< (cmp x y) 0) t)\n", "      ((fx> (cmp x y) 0) nil)\n", "      (t nil))))\n", "(impl (Ord (Box i64))\n", "  (note-impl \"box\")\n", "  (def cmp ((x (Box i64)) (y (Box i64))) -> i64\n", "    (let* ((a (Box-val x))\n", "           (b (Box-val y)))\n", "      (fx- a b))))\n");
            let (ok1, chg1, out1) = xaf_format_source(s_in, all);
            let (ok2, chg2, out2) = xaf_format_source(out1, all);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(chg1)) &&
                (out1 == s_out) &&
                al_truthy(&(ok2)) &&
                (!al_truthy(&(chg2))) &&
                (out2 == out1)) {
                print("  [PASS] t11-concrete-impl-nondef-first-member-stays-member");
                true
            } else {
                print(concat("[FAIL] t11-concrete-impl-nondef-first-member-stays-member:\n", out1));
                None
            }
        },
        {
            let s_in = concat("(defmacro gen-eq (x) `(def eqv ((a (list t)) (b (list t))) -> bool ,x))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (gen-eq t)\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64 (let ((n (len xs))) (let ((m (len ys))) (fx- n m)))))\n", "(impl ((a m/Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64 (let ((u (f1 p1))) (let ((v (f2 u))) (f3 v)))))\n", "(impl ((a)) (Show (Box a))\n", "  (def show ((x (Box a))) -> str (let ((s (to-str x))) (let ((r (wrap s))) r))))\n", "(impl (a) (Show (Tree a))\n", "  (def show ((t (Tree a))) -> str (let ((s (to-str t))) (let ((r (wrap s))) r))))\n");
            let s_out = concat("(defmacro gen-eq (x) `(def eqv ((a (list t)) (b (list t))) -> bool ,x))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (gen-eq t)\n", "  (def cmp ((xs (list a)) (ys (list a))) -> i64\n", "    (let* ((n (len xs))\n", "           (m (len ys)))\n", "      (fx- n m))))\n", "(impl ((a m/Ord) (b Ord)) (Ord (pair a b))\n", "  (def cmp ((p1 (pair a b)) (p2 (pair a b))) -> i64\n", "    (->> p1\n", "      f1\n", "      f2\n", "      f3)))\n", "(impl ((a)) (Show (Box a))\n", "  (def show ((x (Box a))) -> str\n", "    (let* ((s (to-str x))\n", "           (r (wrap s)))\n", "      r)))\n", "(impl (a) (Show (Tree a))\n", "  (def show ((t (Tree a))) -> str\n", "    (let* ((s (to-str t))\n", "           (r (wrap s)))\n", "      r)))\n");
            let (ok1, chg1, out1) = xaf_format_source(s_in, all);
            let (ok2, chg2, out2) = xaf_format_source(out1, all);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(chg1)) &&
                (out1 == s_out) &&
                al_truthy(&(ok2)) &&
                (!al_truthy(&(chg2))) &&
                (out2 == out1)) {
                print("  [PASS] t11-param-impl-cons-shape-classified-and-idempotent");
                true
            } else {
                print(concat("[FAIL] t11-param-impl-cons-shape-classified-and-idempotent:\n", out1));
                None
            }
        }
    )
}

/// Core self-test part 1: let/thread/cond/and rewrites, shadowing and quote guards, and comment
/// preservation across every rewritten form.
// local
// !caps: (!io !fs !exec)
fn xaf_st_core_rewrites() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_case("nested-let-to-letstar", "(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n", "(def f (x)\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (+ a b)))\n", all),
        xaf_st_case("buf-chain-to-thread", "(def emit (acc)\n  (let ((buf (xa-op1 \"label\" \"L1\" acc)))\n    (let ((buf (xa-op2 \"and-ri\" 1 31 buf)))\n      (xa-rt-epi-onto buf))))\n", "(def emit (acc)\n  (->> acc\n    (xa-op1 \"label\" \"L1\")\n    (xa-op2 \"and-ri\" 1 31)\n    xa-rt-epi-onto))\n", all),
        xaf_st_case("linear-renamed-chain-to-thread", "(def emit2 (mod)\n  (let ((m1 (xa-cmod-emit (list 1 11 0) mod)))\n    (let ((m2 (xa-cmod-emit (list 2 10 4 0) m1)))\n      (xa-cmod-emit (list 3 4 0 2) m2))))\n", "(def emit2 (mod)\n  (->> mod\n    (xa-cmod-emit (list 1 11 0))\n    (xa-cmod-emit (list 2 10 4 0))\n    (xa-cmod-emit (list 3 4 0 2))))\n", all),
        xaf_st_case("preserve-comments-in-thread", "(def emitc (acc)\n  ;; start\n  (let ((buf (xa-op1 \"label\" \"L1\" acc)))\n    ;; middle\n    (let ((buf (xa-op2 \"and-ri\" 1 31 buf)))\n      ;; end\n      (xa-op1 \"jmp\" \"done\" buf))))\n", "(def emitc (acc)\n  ;; start\n  (->> acc\n    (xa-op1 \"label\" \"L1\")\n    ;; middle\n    (xa-op2 \"and-ri\" 1 31)\n    ;; end\n    (xa-op1 \"jmp\" \"done\")))\n", all),
        xaf_st_case("elseif-to-cond", "(def g (x)\n  (if (= x 1)\n    10\n    (if (= x 2)\n      20\n      30)))\n", "(def g (x)\n  (cond\n    ((= x 1) 10)\n    ((= x 2) 20)\n    (t 30)))\n", all),
        xaf_st_case("then-guard-to-and", "(def h (a b)\n  (if a\n    (if b\n      42\n      nil)\n    nil))\n", "(def h (a b)\n  (if (and a b)\n    42\n    nil))\n", all),
        xaf_st_unchanged(
            "no-corrupt-par-let-shadow",
            "(def s (a)\n  (let ((a 1) (b a))\n    (let ((c (+ a b)))\n      c)))\n",
            all
        ),
        xaf_st_unchanged(
            "no-cond-when-t-shadowed",
            "(def st (t x)\n  (if (= x 1)\n    10\n    (if (= x 2)\n      20\n      t)))\n",
            all
        ),
        xaf_st_case("no-thread-when-double-use", "(def dbl (acc)\n  (let ((b (f acc)))\n    (let ((b (g b b)))\n      (h b))))\n", "(def dbl (acc)\n  (let* ((b (f acc))\n         (b (g b b)))\n    (h b)))\n", all),
        xaf_st_unchanged(
            "skip-quoted-code",
            "(def q ()\n  '(let ((a 1)) (let ((b 2)) (if a (if b 1 2) 3))))\n",
            all
        ),
        xaf_st_case("no-peel-impure-init-order", "(def ord (a)\n  (let ((b (f (err1 a) (err2 a))))\n    (let ((b (g b)))\n      (h b))))\n", "(def ord (a)\n  (->> (f (err1 a) (err2 a))\n    g\n    h))\n", all),
        xaf_st_case("nested-call-unwrap-in-thread", "(def nest (acc)\n  (let ((buf (xa-rt-data-q \"a\" 0 acc)))\n    (let ((buf (xa-rt-data-q \"c\" 0 (xa-rt-data-q \"b\" 0 buf))))\n      (xa-rt-data-q \"d\" 0 buf))))\n", "(def nest (acc)\n  (->> acc\n    (xa-rt-data-q \"a\" 0)\n    (xa-rt-data-q \"b\" 0)\n    (xa-rt-data-q \"c\" 0)\n    (xa-rt-data-q \"d\" 0)))\n", all),
        xaf_st_case("flatten-nested-and-or", "(def ao (a b c d)\n  (and a (and b (or c (or d nil)))))\n", "(def ao (a b c d)\n  (and a b (or c d nil)))\n", all),
        xaf_st_unchanged("no-splice-empty-and", "(def ea (a)\n  (and a (and)))\n", all),
        xaf_st_unchanged("quote-delim-after-atom", "(def q2 (a)\n  (list a'(if c1 (if c2 1 2) 3)))\n", all),
        xaf_st_cmt_ok("head-item-comment-preserved", "(def ; head-cmt\n  f (x)\n  (let ((a x))\n    (let ((b a))\n      b)))\n", all),
        xaf_st_cmt_ok("elseif-els-eol-and-trail-order", "(def f (x)\n  (if (= x 1)\n    10 ; thn1\n    (if (= x 2)\n      20\n      30 ; inner-els\n      ; inner-trail\n      ) ; els-eol\n    ; outer-trail\n    ))\n", all),
        xaf_st_cmt_ok("let-bnds-eol-and-trail-order", "(def f (x)\n  (let ((a x)) ; outer-bnds-eol\n    (let ((b a)) ; inner-bnds-eol\n      (+ a b)\n      ; inner-trail\n      )\n    ; outer-trail\n    ))\n", all),
        xaf_st_cmt_ok("thread-bnds-eol-and-trail-preserved", "(def f (acc)\n  (let ((buf (g1 acc))) ; b1-eol\n    (let ((buf (g2 buf))) ; b2-eol\n      (g3 buf)\n      ; t-inner\n      )\n    ; t-outer\n    ))\n", all),
        xaf_st_cmt_ok("if-and-andor-comments-preserved", "(def f (a b c)\n  (list\n    (if a ; tst1-eol\n      (if b ; tst2-eol\n        42\n        nil)\n      nil)\n    (and a (and ; spliced-hd\n      b c ; inner-trail\n      ) ; outer-trail\n      )))\n", all),
        xaf_all_pass(
            xaf_st_cmt_ok("nested-quote-comment", "(def nq ()\n  ' ; q1\n  'a)\n", all),
            xaf_st_parse_err("reject-dotted-vec", "(def dv () #(1 . 2))\n", all)
        ),
        xaf_st_cmt_ok("cond-test-leading-comment", "(def f (x)\n  (if\n    ;; tst-lead\n    (= x 1)\n    10\n    (if (= x 2) 20 30)))\n", all),
        xaf_st_unchanged(
            "skip-const-vec-literal",
            "(def main ()\n  #((let ((a 1)) (let ((b 2)) (+ a b))) (if a 1 (if b 2 3))))\n",
            all
        )
    )
}

/// Core self-test part 2: contracts, unique-ownership peeling, binder and macro shadowing, and
/// bar-quoted symbols that must survive rewriting verbatim.
// local
// !caps: (!io !fs !exec)
fn xaf_st_core_scoping() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_case("preserve-contracts-no-cond", "(def f ((x int)) -> int\n  (ensures (if (> x 0) (> result 0) (if (< x 0) (< result 0) (= result 0))))\n  (let ((a x))\n    (let ((b a))\n      b)))\n", "(def f ((x int)) -> int\n  (ensures (if (> x 0) (> result 0) (if (< x 0) (< result 0) (= result 0))))\n  (let* ((a x)\n         (b a))\n    b))\n", all),
        xaf_st_case("no-peel-unique-producer", "(def- consume ((v !vec)) -> !vec v)\n(def main ()\n  (let* ((a (consume (vec 1 2 3)))\n         (b (g a)))\n    (h b)))\n", "(def- consume ((v !vec)) -> !vec v)\n(def main ()\n  (->> (consume (vec 1 2 3))\n    g\n    h))\n", all),
        xaf_st_case("no-peel-unique-param", "(def- consume ((v !vec)) -> !vec v)\n(def use-v ((v !vec))\n  (let* ((a (consume v))\n         (b (g a)))\n    (h b)))\n", "(def- consume ((v !vec)) -> !vec v)\n(def use-v ((v !vec))\n  (->> (consume v)\n    g\n    h))\n", all),
        xaf_st_case("no-thread-when-shadowed", "(def f ((->> i64) (x i64)) -> i64\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (- b 3))))\n(def g (x)\n  (let* ((->> 1)\n         (a (g1 x))\n         (b (g2 a)))\n    (g3 b)))\n", "(def f ((->> i64) (x i64)) -> i64\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (- b 3)))\n(def g (x)\n  (let* ((->> 1)\n         (a (g1 x))\n         (b (g2 a)))\n    (g3 b)))\n", all),
        xaf_st_unchanged(
            "no-letstar-when-shadowed",
            "(def f (let* x)\n  (let ((a x))\n    (let ((b a))\n      (+ a b))))\n",
            all
        ),
        xaf_st_unchanged(
            "no-cond-and-thread-in-match-shadow",
            "(def g (x a b y)\n  (list\n    (match x\n      ((Mk cond) (if a 1 (if b 2 3))))\n    (match x\n      ((Mk and) (if a (if b 1 nil) nil)))\n    (match x\n      ((Mk ->>) (let* ((p (g1 y)) (q (g2 p))) (g3 q))))))\n",
            all
        ),
        xaf_st_case("preserve-quasiquote-unquote-splice", "(def qq (x xs)\n  (let ((a x))\n    (let ((b `(1 ,a ,@xs)))\n      b)))\n", "(def qq (x xs)\n  (let* ((a x)\n         (b `(1 ,a ,@xs)))\n    b))\n", all),
        xaf_st_unchanged(
            "preserve-defmacro-and-calls",
            "(defmacro my-let-ok (bnds &rest body)\n  `(let ((r# ,(car bnds))) (if r# (progn ,@body) nil)))\n(def f (x)\n  (my-let-ok (x) (let ((a 1)) (let ((b 2)) (+ a b)))))\n",
            all
        ),
        xaf_st_unchanged(
            "no-thread-user-macro-call",
            "(defmacro mstep (x) `(+ ,x 1))\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (mstep b)))\n    (g2 b)))\n",
            all
        ),
        xaf_st_unchanged(
            "no-thread-mod-qualified-and-aliased-macro",
            "(module mm (export mstep) (defmacro mstep (x) `(+ ,x 1)))\n(import mm :as a)\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (mm/mstep b)))\n    (g2 b)))\n(def g (acc)\n  (let* ((b (g1 acc))\n         (b (a/mstep b)))\n    (g2 b)))\n",
            all
        ),
        xaf_st_unchanged(
            "no-thread-external-import-call",
            "(import extmod)\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (extmod/mstep b)))\n    (g2 b)))\n",
            all
        ),
        xaf_st_case("mod-private-macro-does-not-leak", "(module mm (defmacro step (x) `(+ ,x 1)))\n(def step (x) (+ x 1))\n(def f (acc)\n  (let* ((b (g1 acc))\n         (b (step b)))\n    (g2 b)))\n", "(module mm (defmacro step (x) `(+ ,x 1)))\n(def step (x) (+ x 1))\n(def f (acc)\n  (->> acc\n    g1\n    step\n    g2))\n", all),
        xaf_st_case("bar-symbols-with-delimiters-kept-verbatim", "(def f (x)\n  (let ((a |x ; y|))\n    (let ((b (g |)| |\"| a)))\n      (+ a b))))\n", "(def f (x)\n  (let* ((a |x ; y|)\n         (b (g |)| |\"| a)))\n    (+ a b)))\n", all),
        xaf_st_case("bar-symbol-mentions-its-plain-name", "(def f (x)\n  (let* ((a (f1 x))\n         (b (g1 |a| a)))\n    (h b)))\n", "(def f (x)\n  (let* ((a (f1 x))\n         (b (g1 |a| a)))\n    (h b)))\n", all),
        xaf_st_case("multiline-bar-symbol-never-reindented", "(def f (x)\n  (let ((a |p;\n  q|))\n    (let ((b a))\n      (+ a b))))\n", "(def f (x)\n  (let* ((a |p;\n  q|)\n         (b a))\n    (+ a b)))\n", all),
        if al_truthy(&(xaf_st_cmt_ok("comment-after-bar-with-quote", "(def f (x)\n  (list |a\"b| x)) ; real\n", all))) {
            if al_truthy(&({
                    let s = " \t\r\npre|mid ; first  \r\n|escaped\\|;inside| ; second\n\"escaped\\\";inside\nnext\" ; third\n";
                    let ok = (xaf_collect_cmts_loop(s, 0, s.len(), None) == vec!["; first", "; second", "; third"]);
                    if al_truthy(&(ok)) {
                        true
                    } else {
                        print("[FAIL] comment scanner token boundaries");
                        None
                    }
                })) {
                if al_truthy(&(xaf_st_parse_err("reject-unterminated-bar", "(def f () |abc)\n", all))) {
                    xaf_st_parse_err("reject-dotted-vec-after-bar", "(def f () #(|a| . 2))\n", all)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Core self-test part 3: dotted-pair and number/bar-symbol reader parity, quasiquote capture guards,
/// stdlib helper exports, and shebang preservation.
// local
// !caps: (!io !fs !exec)
fn xaf_st_core_reader() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        if al_truthy(&(xaf_st_case("dot-is-ordinary-unless-penultimate-in-list", "(def f () (list '(. a) '(a . b c) #(. 1) '(a . b) '|.| '.))\n", "(def f () (list '(. a) '(a . b c) #(. 1) '(a . b) '|.| '.))\n", all))) {
            xaf_st_cmt_ok("comment-between-dot-and-tail", "(def f () '(a . ; c\n b))\n", all)
        } else {
            None
        },
        {
            let ok = if al_truthy(&(xaf_atom_is_num_p("1.5"))) {
                if al_truthy(&(xaf_atom_is_num_p("+1.5"))) {
                    if al_truthy(&(xaf_atom_is_num_p("-0.0"))) {
                        if al_truthy(&(xaf_atom_is_num_p("1e5"))) {
                            if al_truthy(&(xaf_atom_is_num_p("2E-3"))) {
                                if al_truthy(&(xaf_atom_is_num_p("-5"))) {
                                    if al_truthy(&(xaf_atom_is_num_p("5"))) {
                                        (
                                            (!al_truthy(&(xaf_atom_is_num_p("+5")))) &&
                                            (
                                                (!al_truthy(&(xaf_atom_is_num_p("1.")))) &&
                                                (
                                                    (!al_truthy(&(xaf_atom_is_num_p(".5")))) &&
                                                    (
                                                        (!al_truthy(&(xaf_atom_is_num_p("1abc")))) &&
                                                        (
                                                            (!al_truthy(&(xaf_atom_is_num_p("-")))) &&
                                                            (
                                                                (!al_truthy(&(xaf_atom_is_num_p("1e")))) &&
                                                                (
                                                                    (!al_truthy(&(xaf_atom_is_num_p("1.2.3")))) &&
                                                                    ((!al_truthy(&(xaf_atom_is_num_p("0x1f")))) && (!al_truthy(&(xaf_atom_is_num_p("1e+")))))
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
            print(concat((if al_truthy(&(ok)) { "  [PASS] " } else { "[FAIL] " }), "number-grammar-matches-reader"));
            ok
        },
        {
            let ok = (
                (xaf_bar_low("|X|") == "x") &&
                (
                    (xaf_bar_low("|nil|") == "|nil") &&
                    (
                        (xaf_bar_low("|T|") == "t") &&
                        (
                            (xaf_bar_low("|12|") == "|12") &&
                            (
                                (xaf_bar_low("||") == "|") &&
                                (
                                    (xaf_bar_low("|.|") == "|.") &&
                                    (
                                        (xaf_bar_low("|\\|12|") == "||12") &&
                                        (
                                            (xaf_bar_low("|\\|nil|") == "||nil") &&
                                            (
                                                (xaf_bar_low("|\\|.|") == "||.") &&
                                                (
                                                    (xaf_bar_low("|\\||") == "||") &&
                                                    (
                                                        (xaf_bar_low("|\"foo\"|") == "|\"foo\"") &&
                                                        (
                                                            (xaf_bar_low("|\\|\"foo\"|") == "||\"foo\"") &&
                                                            (
                                                                (xaf_bar_low("|\"|") == "|\"") &&
                                                                ((xaf_bar_low("|a\\|b|") == "a|b") && (xaf_bar_low("|a\\nb|") == "a\nb"))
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
            );
            print(concat((if al_truthy(&(ok)) { "  [PASS] " } else { "[FAIL] " }), "bar-symbol-keys"));
            ok
        },
        xaf_st_case("no-thread-kw-macro-and-compiler-macros", "(def f (ctx x)\n  (let* ((mx (g1 x))\n         (nctx (xa-fnctx-upd ctx :slot 1 :maxslot mx)))\n    (cons 0 nctx)))\n(def g (obj x)\n  (let* ((v (h1 x))\n         (o2 (ext-upd obj :field v)))\n    (h2 o2)))\n", "(def f (ctx x)\n  (let* ((mx (g1 x))\n         (nctx (xa-fnctx-upd ctx :slot 1 :maxslot mx)))\n    (cons 0 nctx)))\n(def g (obj x)\n  (let* ((v (h1 x))\n         (o2 (ext-upd obj :field v)))\n    (h2 o2)))\n", all),
        if al_truthy(&(xaf_st_case("no-capture-quasiquote-quote-unquote-let", "(def f (a)\n  (let ((a 1) (b `',a))\n    (let ((c (+ a b)))\n      c)))\n", "(def f (a)\n  (let ((a 1) (b `',a))\n    (let ((c (+ a b)))\n      c)))\n", all))) {
            if al_truthy(&(xaf_st_case("no-capture-nested-quasiquote-quote-unquote", "(def f (a)\n  (let ((a 1) (b ``',,a))\n    (let ((c (+ a b)))\n      c)))\n", "(def f (a)\n  (let ((a 1) (b ``',,a))\n    (let ((c (+ a b)))\n      c)))\n", all))) {
                xaf_st_case("no-capture-explicit-quasiquote-quote-unquote", "(def f (a)\n  (let ((a 1) (b (quasiquote (quote (unquote a)))))\n    (let ((c (+ a b)))\n      c)))\n", "(def f (a)\n  (let ((a 1) (b (quasiquote (quote (unquote a)))))\n    (let ((c (+ a b)))\n      c)))\n", all)
            } else {
                None
            }
        } else {
            None
        },
        if al_truthy(&(xaf_st_case("no-thread-quasiquote-quote-unquote", "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 `',a b)))\n", "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 `',a b)))\n", all))) {
            xaf_st_case("no-thread-nested-quasiquote-quote-unquote", "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 ``',,a b)))\n", "(def f (x)\n  (let* ((a (g1 x))\n         (b (g2 a)))\n    (g3 ``',,a b)))\n", all)
        } else {
            None
        },
        xaf_st_case("param-uniq-containers-no-thread", "(def f ((v (!vec i64)) (m (!map str i64)) (p (pvec i64))) -> (!vec i64)\n  (let* (((u (!vec i64)) (vec-set v 0 (map-get-or m \"a\" 0)))\n         (x (pvec-get-or p 0 (vec-get-or u 0 (list-head-or nil 1)))))\n    (vec-set u 0 x)))\n", "(def f ((v (!vec i64)) (m (!map str i64)) (p (pvec i64))) -> (!vec i64)\n  (let* (((u (!vec i64)) (vec-set v 0 (map-get-or m \"a\" 0)))\n         (x (pvec-get-or p 0 (vec-get-or u 0 (list-head-or nil 1)))))\n    (vec-set u 0 x)))\n", all),
        xaf_st_case("stdlib-helpers-and-macros-exports", "(import macros)\n(def f (s m)\n  (let-result ((forms (parse-lisp-result s)))\n    (let-some ((v (map-get-opt m \"k\")))\n      (cons v forms))))\n", "(import macros)\n(def f (s m)\n  (let-result ((forms (parse-lisp-result s)))\n    (let-some ((v (map-get-opt m \"k\")))\n      (cons v forms))))\n", all),
        if al_truthy(&(xaf_st_case("preserve-shebang-line-on-rewrite", "#!/usr/bin/env alien-run\n;; doc\n(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n", "#!/usr/bin/env alien-run\n;; doc\n(def f (x)\n  (let* ((a (+ x 1))\n         (b (* a 2)))\n    (+ a b)))\n", all))) {
            if al_truthy(&(xaf_st_case("preserve-shebang-blank-and-weird-chars", "#!/usr/bin/env -S alien-run ; \"quote |bar\n\n; real comment\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n", "#!/usr/bin/env -S alien-run ; \"quote |bar\n\n; real comment\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all))) {
                if al_truthy(&(xaf_st_case("preserve-shebang-only-no-newline", "#!/usr/bin/env alien-run", "#!/usr/bin/env alien-run", all))) {
                    if al_truthy(&(xaf_st_case("no-promote-leading-space-hashbang-atom", " #!/bin/sh\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n", "|#!/bin/sh|\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all))) {
                        if al_truthy(&(xaf_st_case("no-promote-leading-nl-hashbang-atom-with-bar-bs", "\n#!a|b\\c ; note\n(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a b))))\n", "|#!a\\|b\\\\c| ; note\n(def f (x)\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all))) {
                            xaf_st_parse_err("reject-shebang-after-space-with-unclosed", " #!/bin/sh (\n(def f () 1)\n", all)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    )
}

/// Wave-T12 part 1: singleton symbol literal types keep `'ok` shorthand across all type positions,
/// wrap long `(or ...)` unions past 88 columns, and preserve inline and trailing comments.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t12_singletons() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_case("t12-singleton-all-type-positions", concat("(type OkTag 'ok)\n", "(type Method (or 'get 'post 'put 'delete))\n", "(type Mixed (or 'ok str))\n", "(type Nested (tuple (? 'ok) (list 'ok) (vec 'ok) (pvec 'ok) (map 'ok (future 'ok))))\n", "(type FnTy (fn ((or 'get 'post)) (values 'ok (or 'err str))))\n", "(struct Req (method (or 'get 'post 'put 'delete)) (status 'ok))\n", "(data Resp (Done (tag 'ok)) (Verb (m (or 'get 'post 'put 'delete))))\n", "(def handle ((m (or 'get 'post 'put 'delete)) (t0 'ok)) -> (or 'ok str)\n", "  (let (((k 'ok) t0))\n", "    (let ((code (case m\n", "                  ((get) 200)\n", "                  ((post put) 201)\n", "                  ((delete) 204))))\n", "      (bind ((r 'ok) (v (or 'ok str))) (values k (if (> code 0) 'ok \"bad\"))\n", "        (funcall (lambda ((x (or 'get 'post 'put 'delete))) -> 'ok r) m)))))\n", "(def- priv-ok ((x 'ok)) -> 'ok x)\n", "(defun old-ok ((x (or 'ok 'err))) -> (or 'ok 'err) x)\n", "(defun-local loc-ok ((x 'ok)) -> 'ok x)\n"), concat("(type OkTag 'ok)\n", "(type Method (or 'get 'post 'put 'delete))\n", "(type Mixed (or 'ok str))\n", "(type Nested (tuple (? 'ok) (list 'ok) (vec 'ok) (pvec 'ok) (map 'ok (future 'ok))))\n", "(type FnTy (fn ((or 'get 'post)) (values 'ok (or 'err str))))\n", "(struct Req (method (or 'get 'post 'put 'delete)) (status 'ok))\n", "(data Resp (Done (tag 'ok)) (Verb (m (or 'get 'post 'put 'delete))))\n", "(def handle ((m (or 'get 'post 'put 'delete)) (t0 'ok)) -> (or 'ok str)\n", "  (let* (((k 'ok) t0)\n", "         (code (case m\n", "                 ((get) 200)\n", "                 ((post put) 201)\n", "                 ((delete) 204))))\n", "    (bind ((r 'ok) (v (or 'ok str))) (values k (if (> code 0) 'ok \"bad\"))\n", "      (funcall (lambda ((x (or 'get 'post 'put 'delete))) -> 'ok r) m))))\n", "(def- priv-ok ((x 'ok)) -> 'ok x)\n", "(defun old-ok ((x (or 'ok 'err))) -> (or 'ok 'err) x)\n", "(defun-local loc-ok ((x 'ok)) -> 'ok x)\n"), all),
        xaf_st_case("t12-singleton-long-union-wraps", concat("(type ShortMethod (or 'get 'post 'put 'delete))\n", "(type LongMethod (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol))\n", "(def long-ret ((x i64)) -> (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol)\n", "  'get)\n", "(struct LongReq (method (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol)))\n"), concat("(type ShortMethod (or 'get 'post 'put 'delete))\n", "(type LongMethod\n", "  (or 'get\n", "    'post\n", "    'put\n", "    'delete\n", "    'patch\n", "    'head\n", "    'options\n", "    'connect\n", "    'trace\n", "    'purge\n", "    'lock\n", "    'unlock\n", "    'mkcol))\n", "(def long-ret ((x i64))\n", "  -> (or 'get\n", "       'post\n", "       'put\n", "       'delete\n", "       'patch\n", "       'head\n", "       'options\n", "       'connect\n", "       'trace\n", "       'purge\n", "       'lock\n", "       'unlock\n", "       'mkcol)\n", "  'get)\n", "(struct LongReq\n", "  (method\n", "    (or 'get\n", "      'post\n", "      'put\n", "      'delete\n", "      'patch\n", "      'head\n", "      'options\n", "      'connect\n", "      'trace\n", "      'purge\n", "      'lock\n", "      'unlock\n", "      'mkcol)))\n"), all),
        xaf_st_cmt_ok("t12-singleton-comments-preserved", concat(";; HTTP verbs\n", "(type Verbs ; closed singleton union\n", "  (or 'get ; read\n", "    'post ; write\n", "    'put 'delete)) ; eol\n", "(def ping ((m (or 'get 'post))) ; method param\n", "  -> 'ok ; fixed reply\n", "  (let ((x m))\n", "    (let ((y x))\n", "      'ok)))\n"), all)
    )
}

/// Wave-T12 part 2: polymorphic length-indexed vectors format like literal-length vectors and
/// ordinary generics, preserve uniqueness threading rules, and keep comments intact.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t12_poly_vecs() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_case("t12-poly-vec-dot-and-families", concat("(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n", "  (let ((s 0.0))\n", "    (let ((n (len a)))\n", "      (+ s n))))\n", "(def (sum-i64 N) ((xs (i64-vec N))) -> i64\n", "  (let ((n (len xs)))\n", "    (let ((k (+ n 1)))\n", "      k)))\n", "(def (copy-vec a N) ((xs (vec a N)) (ys (u8-vec N)) (zs (f32-vec N)) (ws (i32-vec N))) -> (vec a N)\n", "  xs)\n", "(def (upd-uniq N) ((v (!f64-vec N)) (u (!vec i64 N))) -> (!f64-vec N)\n", "  v)\n"), concat("(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n", "  (let* ((s 0.0)\n", "         (n (len a)))\n", "    (+ s n)))\n", "(def (sum-i64 N) ((xs (i64-vec N))) -> i64\n", "  (let* ((n (len xs))\n", "         (k (+ n 1)))\n", "    k))\n", "(def (copy-vec a N) ((xs (vec a N)) (ys (u8-vec N)) (zs (f32-vec N)) (ws (i32-vec N))) -> (vec a N)\n", "  xs)\n", "(def (upd-uniq N) ((v (!f64-vec N)) (u (!vec i64 N))) -> (!f64-vec N)\n", "  v)\n"), all),
        xaf_st_thread_typing("t12-poly-vec-uniq-threading-safety", all, "(import ext)\n", ("(def (f-f64 N) ((v (f64-vec N))) -> (f64-vec N)")("v", "a", "b", None), ("(def (f-gen a N) ((v (vec a N))) -> (vec a N)")("v", "a", "b", None), ("(def (f-uniq-f64 N) ((v (!f64-vec N))) -> (!f64-vec N)")("v", "a", "b", true), ("(def (f-uniq-vec a N) ((v (!vec a N))) -> (!vec a N)")("v", "a", "b", true)),
        xaf_st_cmt_ok("t12-poly-vec-comments-preserved", concat(";; Dot product over length-N vectors\n", "(def (dot N) ; length parameter\n", "  ((a (f64-vec N)) ; lhs\n", "   (b (f64-vec N))) ; rhs\n", "  ;; result\n", "  -> f64\n", "  (let ((s 0.0)) ; acc\n", "    (let ((n (len a))) ; length\n", "      (+ s n))))\n"), all)
    )
}

/// Wave-T12 part 3: refinement aliases, struct/ADT field invariants, predicate expression formatting,
/// disambiguation against parameterized types, uniqueness safety, and comment preservation.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t12_refinements() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_unchanged(
            "t12-refinement-aliases-and-fields-inline",
            concat("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(type PrivPort (Port p (<= p 1023)))\n", "(type Even (i64 n (>= n 0) (= (mod n 2) 0)))\n", "(struct Endpoint (host NonEmptyStr) (port Port))\n", "(struct Interval (lo i64) (hi (i64 h (>= h 0))))\n", "(data Range (Closed (lo i64) (hi (i64 h (>= h 0)))))\n", "(def clamp ((x (i64 n (>= n 0)))) -> (i64 r (>= r 0))\n", "  x)\n"),
            all
        ),
        xaf_st_case("t12-refinement-predicate-expr-formatting", concat("(type Port (i64 p (and (>= p 1) (and (<= p 65535) (not (= p 0))))))\n", "(type PortLet (i64 p (let ((lo 1)) (let ((hi 65535)) (and (>= p lo) (<= p hi))))))\n", "(type LongRef (i64 code (and (>= code 100) (<= code 599)) (not (= code 418)) (not (= code 451))))\n", "(struct Interval (lo i64) (hi (i64 h (if (>= h 0) (if (<= h 100) t nil) nil))))\n", "(data Range (Closed (lo i64) (hi (i64 h (and (>= h 0) (and (<= h 100) (not (= h 50))))))))\n", "(def f ((p (i64 x (and (>= x 1) (and (<= x 100) t))))) -> (i64 r (let ((z 0)) (let ((ok (>= r z))) ok)))\n", "  p)\n"), concat("(type Port (i64 p (and (>= p 1) (<= p 65535) (not (= p 0)))))\n", "(type PortLet\n", "  (i64 p\n", "    (let* ((lo 1)\n", "           (hi 65535))\n", "      (and (>= p lo) (<= p hi)))))\n", "(type LongRef\n", "  (i64 code\n", "    (and (>= code 100) (<= code 599))\n", "    (not (= code 418))\n", "    (not (= code 451))))\n", "(struct Interval\n", "  (lo i64)\n", "  (hi\n", "    (i64 h\n", "      (if (and (>= h 0) (<= h 100))\n", "        t\n", "        nil))))\n", "(data Range\n", "  (Closed (lo i64) (hi (i64 h (and (>= h 0) (<= h 100) (not (= h 50)))))))\n", "(def f ((p (i64 x (and (>= x 1) (<= x 100) t))))\n", "  -> (i64 r\n", "       (let* ((z 0)\n", "              (ok (>= r z)))\n", "         ok))\n", "  p)\n"), all),
        xaf_st_thread_typing("t12-refinement-disambig-and-uniq-safety", all, concat("(import ext)\n", "(struct (MyPair a b) (fst a) (snd b))\n", "(type Port (i64 p (!= p 0)))\n", "(type U (!vec i64))\n", "(type NonEmptyU (U v (> (len v) 0)))\n"), ("(def f-port ((p Port)) -> Port")("p", "a", "b", None), ("(def f-inline ((p (i64 x (!= x 0)))) -> i64")("p", "a", "b", None), ("(def f-pair ((p (MyPair i64 (list str)))) -> i64")("p", "a", "b", None), ("(def f-uniq-ref ((v NonEmptyU)) -> NonEmptyU")("v", "a", "b", true)),
        xaf_st_unchanged(
            "t12-refinement-binder-shadows-specials",
            concat("(type KeepAnd (i64 and (and (>= and 0) (and (<= and 10) t))))\n", "(type KeepT (i64 t (if (>= t 0) t (if (= t -1) t nil))))\n"),
            all
        ),
        xaf_st_cmt_ok("t12-refinement-comments-preserved", concat("(type PortCmt\n", "  (i64 p ; port num\n", "    ;; bounds check\n", "    (and (>= p 1) ; lower\n", "      (and (<= p 65535) ; upper\n", "        (not (= p 0))))))\n", "(struct IntervalCmt\n", "  (lo i64) ; min\n", "  (hi (i64 h ; max\n", "        (let ((z 0)) (let ((ok (>= h z))) ok)))))\n", "(data RangeCmt\n", "  (Closed (lo i64) ; start\n", "    (hi (i64 h (>= h 0))))) ; end\n"), all)
    )
}

/// Wave-T12 part 4: Tier-2 folding accepts static singleton/poly-vec/refinement annotations,
/// discovery emits zero false candidates from Wave-T12 types, and stream mode matches full mode.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t12_fold_discover_stream() -> Val {
    let all = vec![true, true, true, true, None, None];
    let all_fold = vec![true, true, true, true, true, None];
    let dcfg_low = vec![true, "auto-mac-", 1, 15, None];
    let dcfg_ho = vec![true, "auto-mac-", 1, 15, true];
    let s_combined = concat("(type Method (or 'get 'post 'put 'delete))\n", "(type LongMethod (or 'get 'post 'put 'delete 'patch 'head 'options 'connect 'trace 'purge 'lock 'unlock 'mkcol))\n", "(type Port (i64 p (and (>= p 1) (and (<= p 65535) (not (= p 0))))))\n", "(type PrivPort (Port p (<= p 1023)))\n", "(type Even (i64 n (>= n 0) (= (mod n 2) 0)))\n", "(struct Endpoint (host NonEmptyStr) (port Port))\n", "(struct Interval (lo i64) (hi (i64 h (>= h 0))))\n", "(data Range (Closed (lo i64) (hi (i64 h (>= h 0)))))\n", "(def (dot N) ((a (f64-vec N)) (b (f64-vec N))) -> f64\n", "  (let ((s 0.0)) (let ((n (len a))) (+ s n))))\n", "(def route ((m Method) (p Port)) -> (or 'ok 'err)\n", "  (case m ((get) 'ok) ((post put) 'ok) ((delete) 'err)))\n");
    xaf_all_pass(
        xaf_st_case("t12-t2-fold-static-types", concat("(defmacro mk-ok (v) `(lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok ,v)))\n", "(defmacro mk-ref (v) `(lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ ,v 2))))\n", "(def f (q)\n", "  (list\n", "    (lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok q))\n", "    (lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ 9 2)))))\n"), concat("(defmacro mk-ok (v) `(lambda ((m (or 'get 'post))) -> 'ok (if (eq m 'get) 'ok ,v)))\n", "(defmacro mk-ref (v) `(lambda ((p (i64 x (>= x 1)))) -> i64 (+ (+ p 1) (+ ,v 2))))\n", "(def f (q)\n", "  (list (mk-ok q) (mk-ref 9)))\n"), all_fold),
        {
            let s_disc = concat("(type M1 (or 'get 'post 'put 'delete))\n", "(type M2 (or 'get 'post 'put 'delete))\n", "(type M3 (or 'get 'post 'put 'delete))\n", "(type P1 (i64 p (and (>= p 1) (<= p 65535))))\n", "(type P2 (i64 p (and (>= p 1) (<= p 65535))))\n", "(type P3 (i64 p (and (>= p 1) (<= p 65535))))\n", "(def (f1 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n", "(def (f2 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n", "(def (f3 N) ((a (f64-vec N)) (m (or 'get 'post))) -> 'ok 'ok)\n");
            xaf_st_no_type_candidates("t12-no-false-discover-macros-and-ho", "t12.aln", s_disc, dcfg_low, dcfg_ho)
        },
        {
            let pad = xaf_st_repeat(60, ";; xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n", None);
            let big_src = concat(pad, s_combined);
            let (ok1, chg1, out1) = xaf_format_source(big_src, all);
            let (ok2, chg2, out2) = xaf_format_source(out1, all);
            let (ok_sm, _cs, out_sm) = xaf_format_source(s_combined, all);
            if (al_truthy(&(ok1)) &&
                al_truthy(&(chg1)) &&
                al_truthy(&(ok2)) &&
                (!al_truthy(&(chg2))) &&
                al_truthy(&(ok_sm)) &&
                (out1 == concat(pad, out_sm)) &&
                (out2 == out1)) {
                print("  [PASS] t12-stream-mode-parity-and-idempotence");
                true
            } else {
                print(concat("[FAIL] t12-stream-mode-parity-and-idempotence:\n", out1));
                None
            }
        }
    )
}

/// Wave-T12 part 5: regression coverage for shift-across-88 idempotence (`let` -> `let*`),
/// unknown parameterized type non-misclassification, and keeping the 88-col union budget out of expressions.
// local
// !caps: (!io !fs !exec)
fn xaf_st_t12_review_regress() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_cmt_ok("t12-letstar-shift-across-88-idempotent", concat("(def h3 ((q i64)) -> i64\n", "  (let (((v3 (f64 pxxxxxxxxx (let ((z0 6)) (!= pxxxxxxxxx 28135)) (>= pxxxxxxxxx 21986))) q))\n", "    (let ((w 1))\n", "      1)))\n", "(def h4 ((m (or 'get 'post))) -> i64\n", "  (let (((u (or 'aaaaaaaaaaaaaaaaaa 'bbbbbbbbbbbbbbbbbb 'cccccccccccccccccc 'ddddddddddd)) m))\n", "    (let ((w 1))\n", "      1)))\n"), all),
        xaf_st_unchanged(
            "t12-unknown-param-type-not-refinement",
            concat("(struct (MyPair a b) (fst a) (snd b))\n", "(def retp ((qqqqqqqqqqqqqqqqqqqqqqqqq i64)) -> (MyPair someverylongtypename (list anotherlongtypename))\n", "  1)\n", "(def retp2 ((qqqqqqqqqqqqqqqqqqqqqqqqq i64)) -> (Unknown someverylongtypename (list anotherlongtypename))\n", "  1)\n"),
            all
        ),
        xaf_st_case("t12-expr-or-keeps-80-col-budget", concat("(def f ((x i64)) -> i64\n", "  (if (or 'qaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa (or 'r 's))\n", "    1\n", "    2))\n"), concat("(def f ((x i64)) -> i64\n", "  (if (or\n", "        'qaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n", "        'r\n", "        's)\n", "    1\n", "    2))\n"), all)
    )
}

/// Self-test suite covering Wave-T12 surface syntax: singleton symbol types, polymorphic
/// length-indexed vectors, and refinement type aliases and field invariants.
// !caps: (!io !fs !exec)
pub fn xaf_run_wave_t12_self_tests() -> Val {
    xaf_all_pass(
        xaf_st_t12_singletons(),
        xaf_st_t12_poly_vecs(),
        xaf_st_t12_refinements(),
        xaf_st_t12_fold_discover_stream(),
        xaf_st_t12_review_regress()
    )
}

/// Regression: on a mis-indented file `--check` exits 1, `-i` writes exactly the stdout output, and `--check` then passes.
// local
// !caps: (!io !fs !exec)
fn xaf_st_indent_cli() -> Val {
    let d0 = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_in.XXXXXX\") && printf %s \"$d\""
        ],
        ""
    );
    let d = nth(1, d0);
    let self_ = sys_readlink("/proc/self/exe");
    let f = concat(d, "/mis.aln");
    let _w = write_file(f, "(module m\n(def g ()\n        1))\n");
    let r_check = sys_exec(vec![self_, "--check", f], "");
    let r_out = sys_exec(vec![self_, f], "");
    let r_fix = sys_exec(vec![self_, "-i", f], "");
    let fixed = read_file(f);
    let r_again = sys_exec(vec![self_, "--check", f], "");
    let _rm = sys_exec(vec!["/bin/sh", "-c", "PATH=/usr/bin:/bin; rm -rf -- \"$1\"", "_", d], "");
    let ok = (
        (nth(0, d0) == 0) &&
        (
            (nth(0, r_check) == 1) &&
            (
                (string_find(nth(1, r_check), "[DIFF]", 0) >= 0) &&
                (
                    (nth(0, r_out) == 0) &&
                    (
                        (nth(1, r_out) == "(module m\n  (def g ()\n    1))\n") &&
                        ((nth(0, r_fix) == 0) && ((fixed == nth(1, r_out)) && (nth(0, r_again) == 0)))
                    )
                )
            )
        )
    );
    print(concat((if al_truthy(&(ok)) { "  [PASS] " } else { "[FAIL] " }), "indent-cli-check-exit-1-and-in-place-matches-stdout"));
    ok
}

/// Regression (`--check` passed mis-indented files): every mode canonicalizes structural indentation, moving top-level
/// forms, module bodies and definition bodies to the emitter's columns while header continuations, deeper layout and
/// the bytes of multi-line literals stay as written, in small files and in large streamed ones.
// local
// !caps: (!io !fs !exec)
fn xaf_st_indent_canon() -> Val {
    let all = vec![true, true, true, true, None, None];
    let big = xaf_st_repeat(300, "(def pad (x)\n  (list x x))\n", None);
    xaf_all_pass(
        xaf_st_case("indent-def-body-over-indented", "(def f ()\n        1)\n", "(def f ()\n  1)\n", all),
        xaf_st_case("indent-module-items-and-docblock-at-column-0", "(module m\n;; Doc.\n(def- g ((x i64)) -> bool\n  (fx> x 0)))\n", "(module m\n  ;; Doc.\n  (def- g ((x i64)) -> bool\n    (fx> x 0)))\n", all),
        xaf_st_case("indent-module-def-body-over-indented", "(module m\n  (def- k ((s str)) -> bool\n            (and (p s) (q s))))\n", "(module m\n  (def- k ((s str)) -> bool\n    (and (p s) (q s))))\n", all),
        xaf_st_case("indent-top-level-form-and-comment", "  ;; Note.\n  (def f () 1)\n\n   (def g ()\n     2)\n", ";; Note.\n(def f () 1)\n\n(def g ()\n  2)\n", all),
        xaf_st_case("indent-shifted-module-carries-its-definitions", "  (module m\n    (def f ()\n      1))\n", "(module m\n  (def f ()\n    1))\n", all),
        xaf_st_case("indent-shift-keeps-inner-layout-and-literal-bytes", "(def f ()\n      (list \"a\n  b\"\n            2))\n", "(def f ()\n  (list \"a\n  b\"\n        2))\n", all),
        xaf_st_case("indent-def-comments-and-defmacro-body", "(defmacro m (x)\n      x)\n(def f ()\n      ;; Lead.\n  1\n    ;; Trail.\n  )\n", "(defmacro m (x)\n  x)\n(def f ()\n  ;; Lead.\n  1\n  ;; Trail.\n  )\n", all),
        xaf_st_unchanged(
            "indent-header-continuations-and-deeper-layout-kept",
            "(def f ((a i64)\n       (b i64))\n    -> i64 !io\n  (if (fx> a b)\n        a\n     b))\n",
            all
        ),
        xaf_st_case("indent-then-flatten", "(def f ()\n      (let ((a 1))\n        (let ((b 2))\n          (+ a b))))\n", "(def f ()\n  (let* ((a 1)\n         (b 2))\n    (+ a b)))\n", all),
        xaf_st_case_with_prefix("indent-streamed-large-file", big, "(def h ()\n   (list 1 2))\n", "(def h ()\n  (list 1 2))\n", all),
        xaf_st_indent_cli()
    )
}

/// Regression (review of the Section 5c pass): `,@` is one reader token, so a following bar opens a |symbol| literal. The
/// raw scanners read `@|` as a plain atom, so re-indenting rewrote multi-line literal bytes after `,@|...|` (also when a
/// flatten moved such a span), and a `;` inside `,@|a;b|` read as a comment (paren breaks, false comment drift).
// local
// !caps: (!io !fs !exec)
fn xaf_st_splice_literals() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_case("splice-bar-literal-reindent-keeps-literal-bytes", "(def f ()\n      `(list ,@|foo\n    bar|))\n", "(def f ()\n  `(list ,@|foo\n    bar|))\n", all),
        xaf_st_case("splice-bar-quote-does-not-desync-later-string", "(def f ()\n      `(list ,@|a \"|)\n      \"real\n    string\")\n", "(def f ()\n  `(list ,@|a \"|)\n  \"real\n    string\")\n", all),
        xaf_st_case("splice-bar-semicolon-is-not-a-comment-cond", "(def f (x) (if x `(,@|a;b|) (if (not x) 1 2)))\n", "(def f (x)\n  (cond\n    (x `(,@|a;b|))\n    ((not x) 1)\n    (t 2)))\n", all),
        xaf_st_case("splice-bar-semicolon-is-not-a-comment-letstar", "(def f () (let ((x `(list ,@|a;b|))) (let ((y 1)) x)))\n", "(def f ()\n  (let* ((x `(list ,@|a;b|))\n         (y 1))\n    x))\n", all),
        xaf_st_case("splice-bar-literal-survives-flatten-move", "(def f ()\n  (let ((a 1))\n    (let ((b `(,@|x\n  y|)))\n      (list a b))))\n", "(def f ()\n  (let* ((a 1)\n         (b `(,@|x\n  y|)))\n    (list a b)))\n", all),
        {
            let ok = if (xaf_scan_mode(",@|foo", 0, 6, None, None) == 124) {
                if (xaf_scan_mode("a,@|f|", 0, 6, None, None)).is_none() {
                    if (xaf_scan_mode(", @|foo", 0, 7, None, None)).is_none() {
                        if (xaf_scan_mode("a@|foo", 0, 6, None, None)).is_none() {
                            if (xaf_line_has_cmt_loop("`(,@|a;b|)", 0, 10, None, None)).is_none() {
                                if al_truthy(&(xaf_line_has_cmt_loop("`(,@a ;b", 0, 8, None, None))) {
                                    (xaf_collect_cmts_loop("`(,@|a;b|) ; real", 0, 17, None) == vec!["; real"])
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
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
            print(concat((if al_truthy(&(ok)) { "  [PASS] " } else { "[FAIL] " }), "splice-token-raw-scanners-match-reader"));
            ok
        },
        {
            let ok = if al_truthy(&(xaf_ind_same_forms_p("(a\n      b)", "(a\n  b)"))) {
                (
                    (!(al_truthy(&(xaf_ind_same_forms_p("(f |a\n  b|)", "(f |a\nb|)"))))) &&
                    (!(al_truthy(&(xaf_ind_same_forms_p("(f \"a\n  b\")", "(f \"a\nb\")")))))
                )
            } else {
                None
            };
            print(concat((if al_truthy(&(ok)) { "  [PASS] " } else { "[FAIL] " }), "indent-normalize-one-reader-backstop"));
            ok
        }
    )
}

/// Regression: directory/missing/FIFO/ELOOP/EACCES file reads fail cleanly without hanging or throwing a backtrace,
/// and reindenting a continuation line with 120000 leading spaces stays O(1) stack.
// local
// !caps: (!io !fs !exec !try)
fn xaf_st_io_errors() -> Val {
    let (ok_dir, msg_dir) = xaf_read_source_safe("/tmp");
    let (ok_miss, msg_miss) = xaf_read_source_safe("/tmp/xaf_nonexistent_r440_probe.aln");
    let td_ex = sys_exec(
        vec![
            "/bin/sh",
            "-c",
            "PATH=/usr/bin:/bin; umask 077; d=$(mktemp -d \"${TMPDIR:-/tmp}/xaf_io_st.XXXXXX\") && printf %s \"$d\""
        ],
        ""
    );
    let td = (if (nth(0, td_ex) == 0) { nth(1, td_ex) } else { "" });
    let fifo_p = concat(td, "/p.fifo");
    let loop_a = concat(td, "/loop_a");
    let loop_b = concat(td, "/loop_b");
    let nr_p = concat(td, "/no_read.aln");
    let _s1 = if (td.len() > 0) {
        sys_exec(
            vec![
                "/bin/sh",
                "-c",
                "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\" && printf '(def f () 1)\\n' > \"$4\" && chmod 000 \"$4\"",
                "_",
                fifo_p,
                loop_a,
                loop_b,
                nr_p
            ],
            ""
        )
    } else {
        vec![1, "", ""]
    };
    let io_hard_ok = if (td.len() == 0) {
        None
    } else {
        {
            let (ok_fifo, msg_fifo) = xaf_read_source_safe(fifo_p);
            let (ok_loop, msg_loop) = xaf_read_source_safe(loop_a);
            let (ok_nr, _msg_nr) = xaf_read_source_safe(nr_p);
            (
                ok_fifo.is_none() &&
                (
                    (string_find(msg_fifo, "not a regular file", 0) >= 0) &&
                    (ok_loop.is_none() && ((string_find(msg_loop, "cannot stat", 0) >= 0) && ok_nr.is_none()))
                )
            )
        }
    };
    let _cl = if (td.len() > 0) {
        sys_exec(vec!["/bin/sh", "-c", "chmod 644 \"$1\" 2>/dev/null; rm -rf -- \"$2\"", "_", nr_p, td], "")
    } else {
        None
    };
    let sp120k = xaf_st_repeat(12000, "          ", None);
    let src_sp = concat("(def f (x)\n  (let ((a 1))\n    (let ((b 2))\n      (+ a\n", sp120k, "b))))\n");
    let src_crlf = "(def f (a b)\r\n(if a\r\n1\r\n(if b\r\n(list\r\n\r\n1 2)\r\n3)))\r\n";
    let (ok_f, _chg, fmt_sp) = xaf_format_source(src_sp, vec![true, true, true, true, None, None]);
    let (ok_cr, _ccr, fmt_cr) = xaf_format_source(src_crlf, vec![true, true, true, true, None, None]);
    let ok = if ok_dir.is_none() {
        if (string_find(msg_dir, "directory", 0) >= 0) {
            if ok_miss.is_none() {
                if (string_find(msg_miss, "not found", 0) >= 0) {
                    if al_truthy(&(io_hard_ok)) {
                        if al_truthy(&(ok_f)) {
                            if (string_find(fmt_sp, "(let* ((a 1)", 0) >= 0) {
                                if al_truthy(&(ok_cr)) {
                                    ((string_find(fmt_cr, "(list\r\n\r\n", 0) >= 0) && (string_find(fmt_cr, " \r\n", 0) < 0))
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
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
    print(concat((if al_truthy(&(ok)) { "  [PASS] " } else { "[FAIL] " }), "io-errors-clean-no-backtrace"));
    ok
}

/// Regression: `->>` threading never drops bindings that user macros could capture, and `let`->`let*` never shadows LHS refinement binders.
// local
// !caps: (!io !fs !exec)
fn xaf_st_macro_thread_and_refinement() -> Val {
    let all = vec![true, true, true, true, None, None];
    xaf_all_pass(
        xaf_st_unchanged(
            "thread-mac-mid-no-drop",
            "(defmacro use-c () 'c)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a))\n         (c (+ 2 b)))\n    (+ (use-c) c)))\n",
            all
        ),
        xaf_st_unchanged(
            "thread-mac-steps-post-no-drop",
            "(defmacro use-a () 'a)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a))\n         (c (+ 2 b)))\n    (+ (use-a) c)))\n",
            all
        ),
        xaf_st_unchanged(
            "thread-mac-existing-thread-no-drop",
            "(defmacro use-b () 'b)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 a)))\n    (->> b\n      (+ (use-b)))))\n",
            all
        ),
        xaf_st_case("thread-mac-unwrap-inner-no-drop", "(defmacro use-a () 'a)\n(def f () -> i64\n  (let* ((a 10)\n         (b (+ 1 (+ (use-a) a)))\n         (c (+ 2 b)))\n    (+ 3 c)))\n", "(defmacro use-a () 'a)\n(def f () -> i64\n  (let ((a 10))\n    (->> (+ 1 (+ (use-a) a))\n      (+ 2)\n      (+ 3))))\n", all),
        xaf_st_unchanged(
            "par-let-lhs-refinement-shadow-no-letstar",
            "(def f () -> i64\n  (let ((x 1))\n    (let ((x 100)\n          ((a (i64 p (= p x))) 1))\n      (+ a x))))\n",
            all
        ),
        xaf_st_case("par-let-lhs-refinement-unshadowed-flattens", "(def f () -> i64\n  (let ((x 1))\n    (let ((y 2)\n          ((a (i64 p (= p x))) 1))\n      (+ a x y))))\n", "(def f () -> i64\n  (let* ((x 1)\n         (y 2)\n         ((a (i64 p (= p x))) 1))\n    (+ a x y)))\n", all)
    )
}

/// Verify `xaf-format-source` succeeds, rewrites when `want-chg`, contains `needle`, and is fixed-point idempotent.
// local
fn xaf_st_check_idem(src: String, flags: Vec<Val>, want_chg: bool, needle: String) -> bool {
    let (ok1, chg1, out1) = xaf_format_source(src, flags);
    if (ok1.is_none() ||
        (!(al_eq((!chg1.is_none()), want_chg))) ||
        ((needle.len() > 0) && (string_find(out1, needle, 0) < 0))) {
        None
    } else {
        let (ok2, chg2, out2) = xaf_format_source(out1, flags);
        ((!ok2.is_none()) && (chg2.is_none() && (out2 == out1)))
    }
}

/// Regression: bounded single-line emit prevents O(3^d)/O(2^d) hangs, O(N) let flattening, and O(1)-stack deep-nesting guard.
// local
// !caps: (!io)
fn xaf_st_hostile_nesting_and_linear_emit() -> Val {
    let all = vec![true, true, true, true, None, None];
    let fold = vec![true, true, true, true, true, None];
    let inner = "(let ((a 1)) (let ((b 2)) (+ a b)))";
    let s_call = concat("(def f () ", xaf_st_repeat(40, "(id ", None), inner, xaf_st_repeat(40, ")", None), ")\n");
    let s_cond = concat("(def f (x) ", xaf_st_repeat(30, "(cond (x ", None), inner, xaf_st_repeat(30, ") (t 0))", None), ")\n");
    let s_thr = concat("(def f () ", xaf_st_repeat(30, "(->> ", None), inner, xaf_st_repeat(30, " g)", None), ")\n");
    let s_mv = concat("(def f () ", xaf_st_repeat(30, "(bind (v) ", None), inner, xaf_st_repeat(30, " v)", None), ")\n");
    let s_wh = concat("(def f () ", xaf_st_repeat(30, "(when ", None), inner, xaf_st_repeat(30, " 1 2)", None), ")\n");
    let s_ifc = concat("(def f () ", xaf_st_repeat(30, "(if\n ; c\n ", None), inner, xaf_st_repeat(30, " 1 2)", None), ")\n");
    let s_im = concat("(def f (x) ", xaf_st_repeat(30, "(if-match (Some v) ", None), inner, xaf_st_repeat(30, " v 0)", None), ")\n");
    let s_prog = concat("(if x 1 (if y 2 ", xaf_st_repeat(1000, "(progn\n", None), inner, xaf_st_repeat(1002, ")", None), "\n");
    let s_hd = concat(xaf_st_repeat(1000, "(", None), inner, xaf_st_repeat(1000, ")", None), "\n");
    let ok_lin = if al_truthy(&(xaf_st_check_idem(s_call, all, true, "(let*"))) {
        if al_truthy(&(xaf_st_check_idem(s_cond, all, true, "(let*"))) {
            if al_truthy(&(xaf_st_check_idem(s_thr, all, true, "(let*"))) {
                if al_truthy(&(xaf_st_check_idem(s_mv, all, true, "(let*"))) {
                    if al_truthy(&(xaf_st_check_idem(s_wh, all, true, "(let*"))) {
                        if al_truthy(&(xaf_st_check_idem(s_ifc, all, true, "(let*"))) {
                            if al_truthy(&(xaf_st_check_idem(s_im, all, true, "(let*"))) {
                                if al_truthy(&(xaf_st_check_idem(s_prog, all, true, "(let*"))) {
                                    xaf_st_check_idem(s_hd, all, true, "(let*")
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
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
    let s_let = concat("(def f () ", xaf_st_repeat(1500, "(let ((a 1)) ", None), "a", xaf_st_repeat(1500, ")", None), ")\n");
    let ok_let = xaf_st_check_idem(s_let, all, true, "(let* ((a 1)");
    let s_dcall = concat("(def f () ", xaf_st_repeat(45000, "(id ", None), "1", xaf_st_repeat(45000, ")", None), ")\n");
    let s_dif = concat("(def f (x) ", xaf_st_repeat(45000, "(if x 1 ", None), "0", xaf_st_repeat(45000, ")", None), ")\n");
    let s_dmod = concat(xaf_st_repeat(45000, "(module m ", None), "(def f () 1)", xaf_st_repeat(45000, ")", None), "\n");
    let ok_deep = if al_truthy(&(xaf_st_check_idem(s_dcall, all, None, ""))) {
        if al_truthy(&(xaf_st_check_idem(s_dcall, fold, None, ""))) {
            if al_truthy(&(xaf_st_check_idem(s_dif, all, None, ""))) {
                xaf_st_check_idem(s_dmod, fold, None, "")
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let s_esc_str = concat("(def f () \"", xaf_st_repeat(60000, "\\n", None), "\")\n");
    let s_esc_bar = concat("(def f () |", xaf_st_repeat(60000, "\\n", None), "|)\n");
    let ok_esc = if al_truthy(&(xaf_st_check_idem(s_esc_str, all, None, ""))) {
        xaf_st_check_idem(s_esc_bar, all, None, "")
    } else {
        None
    };
    print(concat((if al_truthy(&(ok_lin)) { "  [PASS] " } else { "  [FAIL] " }), "emit-linear-no-exponential-blowup"));
    print(concat((if al_truthy(&(ok_let)) { "  [PASS] " } else { "  [FAIL] " }), "flatten-let-linear-1500-deep"));
    print(concat((if al_truthy(&(ok_deep)) { "  [PASS] " } else { "  [FAIL] " }), "deep-nesting-45k-no-stack-overflow"));
    print(concat((if al_truthy(&(ok_esc)) { "  [PASS] " } else { "  [FAIL] " }), "escape-heavy-literals-linear-60k"));
    if al_truthy(&(ok_lin)) {
        (if al_truthy(&(ok_let)) { (if al_truthy(&(ok_deep)) { ok_esc } else { None }) } else { None })
    } else {
        None
    }
}

/// Master `--self-test` suite exercising flattening, comment preservation, reader parity, atomic writes, folding, and discovery.
// !caps: (!io !fs !exec !try)
pub fn xaf_run_self_test() -> Val {
    let ok = xaf_all_pass(
        xaf_st_core_rewrites(),
        xaf_st_core_scoping(),
        xaf_st_core_reader(),
        xaf_st_indent_canon(),
        xaf_st_splice_literals(),
        xaf_st_io_errors(),
        xaf_st_macro_thread_and_refinement(),
        xaf_st_hostile_nesting_and_linear_emit(),
        xaf_st_atomic_guards(),
        xaf_st_shebang_eof_stdout(),
        xaf_st_cli_discovery_modes(),
        xaf_run_fold_self_tests(),
        xaf_run_discover_self_tests(),
        xaf_run_audit_regression_tests(),
        xaf_run_wave2_typing_self_tests(),
        xaf_run_n08_n09_self_tests(),
        xaf_run_wave_t7_self_tests(),
        xaf_run_wave_t9a_self_tests(),
        xaf_run_wave_t9b_self_tests(),
        xaf_run_wave_t9c_self_tests(),
        xaf_run_wave_t11_self_tests(),
        xaf_run_wave_t12_self_tests(),
        xaf_run_wave_t15_self_tests(),
        xaf_run_wave_t18_self_tests(),
        xaf_run_wave_t18b_self_tests(),
        xaf_run_wave_t21_self_tests(),
        xaf_run_wave_t21a_self_tests()
    );
    if al_truthy(&(ok)) {
        print("[PASS] alien-fmt self-test: 312/312 cases passed");
        0
    } else {
        print("[FAIL] alien-fmt self-test failed");
        panic!("{}", "alien-fmt self-test failed");
    }
}

