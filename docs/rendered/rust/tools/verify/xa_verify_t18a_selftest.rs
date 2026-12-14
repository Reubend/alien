// [Alien pure view (rust) | 4 fns, 0 structs | 1 effectful]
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

/// Shared prelude: a helper whose precondition makes an eagerly evaluated default unprovable.
// local
fn xan_st_t18a_pre() -> String {
    "(def need-pos ((n i64)) -> i64 (requires (> n 0)) n)"
}

/// Positives: every program must verify.
// local
fn xan_st_t18a_good() -> Val {
    let p = xan_st_t18a_pre();
    vec![
        "(def f ((v int)) -> i64 (match v ((: n i64) n) ((: b int) 0)))",
        "(def f ((v int)) -> i64 (ensures (or (= result 1) (= result 2))) (match v ((: n i64) 1) ((: b int) 2)))",
        "(def f ((v int)) -> i64 (ensures (<= result 1152921504606846975)) (match v ((: n i64) n) (_ 0)))",
        "(def f ((v int)) -> i64 (ensures (= result 1)) (match v ((: n i64) (if (= n v) 1 0)) (_ 1)))",
        "(def f ((v num)) -> i64 (match v ((: n i64) n) (_ 0)))",
        "(def u (v) (match v ((: n i64) n) (_ 0)))",
        "(def d ((v (or i64 str))) -> i64 (match v ((: n i64) n) ((: s str) (len s))))",
        "(def d ((v (? (or i64 str)))) -> i64 (match v (nil 0) ((: n i64) n) ((: s str) (len s))))",
        "(def d ((v (? str))) -> i64 (ensures (>= result 0)) (match v (\"ab\" 7) ((: s str) (len s)) (nil 0)))",
        "(def b ((a i64)) -> i64 (ensures (= result 1)) (match (> a 0) ((: x bool) 1)))",
        "(def b ((v (or sym i64))) -> i64 (match v ((: s sym) 1) ((: n num) 2)))",
        "(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) (nil 0) ((: n i64) n))))",
        "(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v ((: n i64) n) (nil 0) (t 1))))",
        "(def g ((a i64)) -> i64 (ensures (or (= result 1) (= result 0))) (let ((v (< a 3))) (match v (t 1) (nil 0))))",
        "(def f ((m (map sym i64))) -> i64 (match m ((record (:a x)) 1) (_ 0)))",
        "(def g ((m (map sym i64))) -> i64 (if-match (record (:a (: x i64)) &open) m x -1))",
        "(def g ((m (map sym str))) -> i64 (match m ((record (:path (: p str)) &open) (len p)) (_ 0)))",
        "(def g ((m (map sym str))) -> i64 (match m ((record (:method \"GET\") (:path (: p str)) &open) (len p)) (_ 0)))",
        "(def g ((m (map sym i64))) -> i64 (match m ((record (:a :opt _) (:b :opt x) &open) 1) (_ 0)))",
        "(def g ((v any)) -> i64 (match v ((record (:a (: x i64)) &open) x) ((: s str) (len s)) (_ 0)))",
        concat("(def f ((m (map sym i64))) -> i64 (ensures (= result 0))", " (if-match (record (:a _) (:b _) &open) m (match m ((record (:a x)) 1) (_ 0)) 0))"),
        concat("(type Req (record (:method str) (:path str) (:timeout :opt i64)))", " (def route ((q Req)) -> i64 (ensures (>= result 0)) (match q", " ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (if (> tmo 0) (len p) 0))", " ((record (:method m) (:path _) (:timeout :opt _)) (len m))))"),
        concat("(type R (record (:a i64) (:b i64))) (def f ((r R)) -> i64 (ensures (= result 2))", " (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))"),
        "(type R (record (:a i64))) (def f ((r R)) -> i64 (ensures (= result 0)) (match r ((record (:zz x) &open) 1) (_ 0)))",
        concat(p, " (type R (record (:a :opt (? i64)))) (def f ((r R) (k i64)) -> i64 (requires (has r ':a))", " (match r ((record (:a :opt x (need-pos k))) 1)))"),
        concat(p, " (def f ((m (map sym i64)) (k i64)) -> i64", " (if-match (record (:a _) &open) m (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2)) 0))"),
        concat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (requires (> k 0))", " (match m ((record (:a :opt x (need-pos k)) &open) (if (> x 0) 1 0)) (_ 2)))"),
        concat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (requires (> k 0)) (ensures (= result 1))", " (if-match (record (:a _) &open) m 1 (match m ((record (:a :opt x (need-pos k)) &open) (if (> x 0) 1 0)) (_ 2))))"),
        concat("(def f ((m (map sym i64))) -> i64 (match m ((record (:t :opt x 5) &open) :when (> x 0) 1) (_ 0)))"),
        concat("(data Box (Full (m (map sym i64))) (Empty))", " (def f ((b Box)) -> i64 (match b ((Full (record (:a :opt x 3) &open)) 1) ((Full _) 2) ((Empty) 0)))"),
        "(data Opt (None) (Some (v i64))) (def u ((o (? Opt))) -> i64 (match o ((Some x) x) (nil 0) ((None) 1)))",
        concat("(data Opt (None) (Some (v i64))) (data B (Y) (N)) (def u ((o (or Opt B))) -> i64 (ensures (> result 1))", " (match o ((Some x) 7) ((None) 2) ((Y) 3) ((N) 4)))"),
        "(data Opt (None) (Some (v i64))) (def u ((o Opt)) -> i64 (match o ((: x Opt) 1)))",
        "(type Req (record (:path str))) (def d ((v (or i64 Req))) -> i64 (ensures (= result 0)) (match v ((: n vec) 1) (_ 0)))",
        "(def s1 ((a (? i64))) -> i64 (ensures (>= result 0)) (if-some (x a) (if (> x 0) x 0) 0))",
        "(def h ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (y b)) (if (> x y) 1 0) 7))",
        "(def h ((a (? i64))) -> i64 (if-some (((x i64) a) (y (if (> x 0) x nil))) y 0))",
        "(def w ((a (? i64))) -> (? i64) (when-some (x a) (if (> x 0) x 0)))",
        "(def w ((m (map sym i64))) -> (? i64) (when-match (record (:a _) &open) m 1))",
        "(def h ((a (? i64))) -> i64 (if-some (x a) (if-some (y a) (if (> y x) 1 0) 2) 3))"
    ]
}

/// Negatives: each must be rejected for the expected reason (`(source . message-substring)`).
// local
fn xan_st_t18a_bad() -> Val {
    let p = xan_st_t18a_pre();
    vec![
        cons(
            "(def f ((v int)) -> i64 (ensures (= result 1)) (match v ((: n i64) 1) ((: b int) 2)))",
            "could not prove"
        ),
        cons("(def f ((v int)) -> i64 (match v ((: n int) n) ((: b i64) 0)))", "expected int, got exint"),
        cons("(def f ((v (or i64 str))) -> i64 (match v ((: n i64) n)))", "Match failure"),
        cons(
            "(def f ((xs (list i64))) -> i64 (ensures (= result 2)) (match xs ((: s (? str)) 1) (_ 2)))",
            "could not prove"
        ),
        cons(
            "(def f ((n i64)) -> i64 (ensures (= result 2)) (let ((b (= n 0))) (match b ((: s (? str)) 1) (_ 2))))",
            "could not prove"
        ),
        cons("(def f ((m (map sym i64))) -> i64 (match m ((record (:a x)) 1)))", "Match failure"),
        cons("(def f ((v (? i64))) -> i64 (match v ((: n i64) n)))", "Match failure"),
        cons("(def u (v) (match v ((: n i64) n)))", "catch-all"),
        cons(
            "(def f ((v (or i64 str))) -> i64 (match v ((: n i64) :when (> n 0) n) ((: s str) (len s))))",
            "Match failure"
        ),
        cons(
            "(data Opt (None) (Some (v i64))) (def u ((o (? Opt))) -> i64 (match o ((Some x) x) (nil 0)))",
            "Match failure"
        ),
        cons(
            "(data Opt (None) (Some (v i64))) (data B (Y) (N)) (def u ((o (or Opt B))) -> i64 (match o ((Some x) 1) ((None) 2) ((Y) 3)))",
            "Match failure"
        ),
        cons(
            "(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) ((: n i64) n))))",
            "Match failure"
        ),
        cons(
            "(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (nil 1) ((: n i64) n))))",
            "Match failure"
        ),
        cons(
            "(def g ((a i64) (c i64)) -> i64 (let ((v (if (> c 0) (< a 3) a))) (match v (t 1) (nil 0))))",
            "not a valid wildcard"
        ),
        cons("(def g ((v (or bool i64))) -> i64 (match v (t 1) (nil 0) ((: n i64) n)))", "Match failure"),
        cons("(def f ((v any)) -> i64 (match v ((: g fn) 1) (_ 0)))", "Unmodelled type pattern fn"),
        cons("(def f ((v any)) -> i64 (match v ((: g slice) 1) (_ 0)))", "Unmodelled type pattern slice"),
        cons("(def f ((v any)) -> i64 (match v ((: g pid) 1) (_ 0)))", "Unmodelled type pattern pid"),
        cons("(def f ((v any)) -> i64 (match v ((: g future) 1) (_ 0)))", "Unmodelled type pattern future"),
        cons(
            "(def f ((v any)) -> i64 (match v ((: g (fn (i64) i64)) 1) (_ 0)))",
            "Unmodelled type pattern (fn"
        ),
        cons("(def (f a) ((v a)) -> i64 (match v ((: x a) 1) (_ 0)))", "type pattern cannot test a"),
        cons(
            "(def f ((v any)) -> i64 (match v ((: x NoSuchType) 1) (_ 0)))",
            "type pattern cannot test nosuchtype"
        ),
        cons(
            concat("(type R (record (:a i64) (:b :opt i64))) (def f ((r R)) -> i64 (ensures (= result 2))", " (match r ((record (:a x)) 1) ((record (:a x) (:b :opt y)) 2)))"),
            "could not prove ensures"
        ),
        cons(
            "(type R (record (:a i64) &open)) (def f ((r R)) -> i64 (match r ((record (:a x)) 1) (_ 0)))",
            "a closed pattern on an open record type"
        ),
        cons(
            "(type R (record (:a i64) &open)) (def f ((r R)) -> i64 (match r ((record (:b x) &open) 1) (_ 0)))",
            "is not declared by an open record type"
        ),
        cons(
            concat(p, " (type R (record (:a :opt (? i64)))) (def f ((r R) (k i64)) -> i64 (match r ((record (:a :opt x (need-pos k))) 1)))"),
            "could not prove requires of need-pos"
        ),
        cons(
            concat("(type Req (record (:path str) (:m :opt i64))) (def d ((v (or i64 Req))) -> i64", " (match v ((: n i64) n) ((record (:path p) &open) (len p))))"),
            "structural record member"
        ),
        cons(
            concat(p, " (def f ((m (map sym i64)) (k i64)) -> i64 (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2)))"),
            "could not prove"
        ),
        cons(
            concat(p, " (def f ((m (map sym i64)) (k i64)) -> i64", " (if-match (record (:a _) &open) m 0 (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2))))"),
            "could not prove"
        ),
        cons(
            "(def f ((m (map sym i64))) -> i64 (match m ((record (:a x) (:b :opt y x)) 1) (_ 0)))",
            "a default names x"
        ),
        cons(
            "(def f ((m (map sym i64))) -> i64 (match m ((record (:a :opt x (print 1))) 1) (_ 0)))",
            "Purity violation"
        ),
        cons(
            "(def f ((m (map sym i64))) -> i64 (ensures (= result 1)) (match m ((record (:a x)) 1) (_ 0)))",
            "could not prove"
        ),
        cons(
            "(def f ((m (map sym i64))) -> i64 (ensures (= result 1)) (match m ((record (:a x) &open) 1) (_ 0)))",
            "could not prove"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((record (a x)) 1) (_ 0)))",
            "Match error: record pattern key must be a keyword symbol, got a"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((record (:a x) (:a y)) 1) (_ 0)))",
            "Match error: duplicate record pattern key :a"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((record (:a x y z q)) 1) (_ 0)))",
            "Match error: malformed record field pattern (:a x y z q), expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((record (:a :opt (cons x y) 1)) 1) (_ 0)))",
            "Match error: record pattern default for :a needs a binder or _ (a refutable pattern cannot follow a default)"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((record (:t)) 1) (_ 0)))",
            "Match error: record pattern pun (:t) cannot bind t; write (:t name)"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((record (:a :opt nil 1)) 1) (_ 0)))",
            "Match error: record pattern pun (:a :opt nil 1) cannot bind nil; write (:a name)"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((or (record (:a :opt x 1)) (record (:b x))) 1) (_ 0)))",
            "Match error: record pattern defaults are not allowed inside an or pattern"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((record &open (:a x)) 1) (_ 0)))",
            "Match error: &open must end a record pattern"
        ),
        cons(
            "(def f ((m any)) -> i64 (match m ((: x) 1) (_ 0)))",
            "Match error: type pattern expects (: pattern type), got (: x)"
        ),
        cons(
            "(def f ((a (? i64))) -> i64 (if-some (1 a) 1 0))",
            "if-some: expected (var expr) or ((var expr) ...) with valid variable symbols"
        ),
        cons(
            "(def f ((a (? i64))) -> i64 (when-some ((x)) 1))",
            "when-some: expected (var expr) or ((var expr) ...) with valid variable symbols"
        ),
        cons(
            "(def f ((a (? i64))) -> i64 (if-some (x a) 1 0 2))",
            "if-some: expected at most 1 else expression"
        ),
        cons(
            "(def f ((a (? i64))) -> i64 (if-match x a))",
            "if-match: expected (if-match pattern expr then [else])"
        ),
        cons(
            "(def f ((a (? i64))) -> i64 (when-match x))",
            "when-match: expected (when-match pattern expr body ...)"
        ),
        cons("(def if-some ((a i64)) -> i64 a)", "Cannot redefine builtin/special op 'if-some'"),
        cons("(def f ((a i64)) -> i64 (->> a (when-some (x 1))))", "Invalid ->> step"),
        cons("(def f ((a i64)) -> i64 (let ((__xt18a_g0_0 a)) 1))", "Reserved verifier name")
    ]
}

/// Wave-T18A suite: positives verify, negatives fail for their own reason, and a counted proof ran.
// !caps: (!io !try)
pub fn xan_st_t18a_patterns() -> Val {
    let gr = xan_st_t15_all_good(xan_st_t18a_good(), 0);
    let br = xan_st_t15_all_bad(xan_st_t18a_bad(), 0);
    let cnt = xan_verify_source("(def d ((v (? (or i64 str)))) -> i64 (match v (nil 0) ((: n i64) n) ((: s str) (len s))))");
    let ok = if al_truthy(&(head(gr))) {
        (if al_truthy(&(head(br))) { head(cnt) } else { None })
    } else {
        None
    };
    xan_st_report(
        "t18a-record-type-patterns",
        ok,
        (if (!al_truthy(&(head(gr)))) { concat("positive suite failed: ", tail(gr).to_string()) } else { (if (!al_truthy(&(head(br)))) { concat("negative suite failed: ", tail(br).to_string()) } else { (if (!al_truthy(&(head(cnt)))) { concat("counted positive failed: ", tail(cnt).to_string()) } else { concat("positive=", tail(gr).to_string(), " rejected=", tail(br).to_string(), "/", tail(br).to_string(), " typed_match_vcs=", (al_at(tail(cnt), 3)).to_string(), " typed_match_kernel_certs=", (al_at(tail(cnt), 4)).to_string()) }) }) })
    )
}

