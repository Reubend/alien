# [Alien pure view (python) | 4 fns, 0 structs | 1 effectful]
from __future__ import annotations
# Alien semantics helpers used below
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]

# Shared prelude: a helper whose precondition makes an eagerly evaluated default unprovable.
# local
def xan_st_t18a_pre() -> str:
    return "(def need-pos ((n i64)) -> i64 (requires (> n 0)) n)"

# Positives: every program must verify.
# local
def xan_st_t18a_good():
    p = xan_st_t18a_pre()
    return [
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
        ("(def f ((m (map sym i64))) -> i64 (ensures (= result 0))" + " (if-match (record (:a _) (:b _) &open) m (match m ((record (:a x)) 1) (_ 0)) 0))"),
        ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))" + " (def route ((q Req)) -> i64 (ensures (>= result 0)) (match q" + " ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (if (> tmo 0) (len p) 0))" + " ((record (:method m) (:path _) (:timeout :opt _)) (len m))))"),
        ("(type R (record (:a i64) (:b i64))) (def f ((r R)) -> i64 (ensures (= result 2))" + " (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))"),
        "(type R (record (:a i64))) (def f ((r R)) -> i64 (ensures (= result 0)) (match r ((record (:zz x) &open) 1) (_ 0)))",
        (p + " (type R (record (:a :opt (? i64)))) (def f ((r R) (k i64)) -> i64 (requires (has r ':a))" + " (match r ((record (:a :opt x (need-pos k))) 1)))"),
        (p + " (def f ((m (map sym i64)) (k i64)) -> i64" + " (if-match (record (:a _) &open) m (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2)) 0))"),
        (p + " (def f ((m (map sym i64)) (k i64)) -> i64 (requires (> k 0))" + " (match m ((record (:a :opt x (need-pos k)) &open) (if (> x 0) 1 0)) (_ 2)))"),
        (p + " (def f ((m (map sym i64)) (k i64)) -> i64 (requires (> k 0)) (ensures (= result 1))" + " (if-match (record (:a _) &open) m 1 (match m ((record (:a :opt x (need-pos k)) &open) (if (> x 0) 1 0)) (_ 2))))"),
        "(def f ((m (map sym i64))) -> i64 (match m ((record (:t :opt x 5) &open) :when (> x 0) 1) (_ 0)))",
        ("(data Box (Full (m (map sym i64))) (Empty))" + " (def f ((b Box)) -> i64 (match b ((Full (record (:a :opt x 3) &open)) 1) ((Full _) 2) ((Empty) 0)))"),
        "(data Opt (None) (Some (v i64))) (def u ((o (? Opt))) -> i64 (match o ((Some x) x) (nil 0) ((None) 1)))",
        ("(data Opt (None) (Some (v i64))) (data B (Y) (N)) (def u ((o (or Opt B))) -> i64 (ensures (> result 1))" + " (match o ((Some x) 7) ((None) 2) ((Y) 3) ((N) 4)))"),
        "(data Opt (None) (Some (v i64))) (def u ((o Opt)) -> i64 (match o ((: x Opt) 1)))",
        "(type Req (record (:path str))) (def d ((v (or i64 Req))) -> i64 (ensures (= result 0)) (match v ((: n vec) 1) (_ 0)))",
        "(def s1 ((a (? i64))) -> i64 (ensures (>= result 0)) (if-some (x a) (if (> x 0) x 0) 0))",
        "(def h ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (y b)) (if (> x y) 1 0) 7))",
        "(def h ((a (? i64))) -> i64 (if-some (((x i64) a) (y (if (> x 0) x nil))) y 0))",
        "(def w ((a (? i64))) -> (? i64) (when-some (x a) (if (> x 0) x 0)))",
        "(def w ((m (map sym i64))) -> (? i64) (when-match (record (:a _) &open) m 1))",
        "(def h ((a (? i64))) -> i64 (if-some (x a) (if-some (y a) (if (> y x) 1 0) 2) 3))"
    ]

# Negatives: each must be rejected for the expected reason (`(source . message-substring)`).
# local
def xan_st_t18a_bad():
    p = xan_st_t18a_pre()
    return [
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
            ("(type R (record (:a i64) (:b :opt i64))) (def f ((r R)) -> i64 (ensures (= result 2))" + " (match r ((record (:a x)) 1) ((record (:a x) (:b :opt y)) 2)))"),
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
            (p + " (type R (record (:a :opt (? i64)))) (def f ((r R) (k i64)) -> i64 (match r ((record (:a :opt x (need-pos k))) 1)))"),
            "could not prove requires of need-pos"
        ),
        cons(
            ("(type Req (record (:path str) (:m :opt i64))) (def d ((v (or i64 Req))) -> i64" + " (match v ((: n i64) n) ((record (:path p) &open) (len p))))"),
            "structural record member"
        ),
        cons(
            (p + " (def f ((m (map sym i64)) (k i64)) -> i64 (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2)))"),
            "could not prove"
        ),
        cons(
            (p + " (def f ((m (map sym i64)) (k i64)) -> i64" + " (if-match (record (:a _) &open) m 0 (match m ((record (:a :opt x (need-pos k)) &open) 1) (_ 2))))"),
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

# Wave-T18A suite: positives verify, negatives fail for their own reason, and a counted proof ran.
# !caps: (!io !try)
def xan_st_t18a_patterns():
    gr = xan_st_t15_all_good(xan_st_t18a_good(), 0)
    br = xan_st_t15_all_bad(xan_st_t18a_bad(), 0)
    cnt = xan_verify_source("(def d ((v (? (or i64 str)))) -> i64 (match v (nil 0) ((: n i64) n) ((: s str) (len s))))")
    ok = ((head(cnt) if al_truthy(head(br)) else None) if al_truthy(head(gr)) else None)
    return xan_st_report(
        "t18a-record-type-patterns",
        ok,
        (("positive suite failed: " + str(tail(gr))) if (not al_truthy(head(gr))) else (("negative suite failed: " + str(tail(br))) if (not al_truthy(head(br))) else (("counted positive failed: " + str(tail(cnt))) if (not al_truthy(head(cnt))) else ("positive=" + str(tail(gr)) + " rejected=" + str(tail(br)) + "/" + str(tail(br)) + " typed_match_vcs=" + str(al_at(tail(cnt), 3)) + " typed_match_kernel_certs=" + str(al_at(tail(cnt), 4))))))
    )

