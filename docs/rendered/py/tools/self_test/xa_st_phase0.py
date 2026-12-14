# [Alien pure view (python) | 179 fns, 0 structs | 25 effectful]
# effects: sys-exec=3
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Verify Phase 0 auditor handles Wave T7 forms (typed lambda/bind, effect-poly def, ?/tuple/future/values) while catching bugs and non-tail recursion.
def xat_phase0_t7_selfcheck():
    ok_src = ("(type xa-OptInt (? i64))\n" + "(type xa-PairIS (tuple i64 str))\n" + "(type xa-FutInt (future i64))\n" + "(type xa-MvIS (values i64 str))\n" + "(struct xa-s-opt (v ?))\n" + "(struct xa-s-tup (v tuple))\n" + "(struct xa-s-fut (v future))\n" + "(struct xa-s-val (v values))\n" + "(def (xa-t7-poly a !e) ((x a) (f (fn (a) a !e))) -> a !e (funcall f x))\n" + "(def (xa-t7-poly2 a !e) ((x a) (f (fn (a) a !e))) -> a (!io !e) (funcall f x))\n" + "(def xa-t7-tail-bind ((x i64)) -> i64\n" + "  (if (fx<= x 0) 0 (bind ((a i64)) (values (fx- x 1)) (xa-t7-tail-bind a))))\n" + "(def xa-t7-use ((o (? i64)) (p (tuple i64 str)) (fut (future i64))) -> (values i64 str)\n" + "  (let ((inc (lambda ((n i64) d) -> i64 (+ n d)))\n" + "        (so (make-xa-s-opt o))\n" + "        (st (make-xa-s-tup p))\n" + "        (sf (make-xa-s-fut fut))\n" + "        (sv (make-xa-s-val (values 1 2))))\n" + "    (bind ((a i64) (b str)) (values (funcall inc (if (null o) 0 o) (at p 0)) (at p 1))\n" + "      (mv-let ((k i64) s) (values (+ a (force fut)) b)\n" + "        (let ((_keep (list so st sf sv)))\n" + "          (values (xa-t7-poly k inc) s))))))\n")
    btr = xat_audit_tail_rec(xa_std_parse_lisp(("(def xa-t7-nt-lam ((x i64)) -> i64 (let ((f (lambda ((y i64)) -> i64 (xa-t7-nt-lam y)))) (funcall f x)))\n" + "(def xa-t7-nt-bind1 ((x i64)) -> i64 (bind ((a i64)) (values (xa-t7-nt-bind1 x)) a))\n" + "(def xa-t7-nt-bind2 ((x i64)) -> i64 (bind ((a i64)) (values x) (+ 1 (xa-t7-nt-bind2 a))))\n")))
    bst = xat_sc_audit(xa_std_parse_lisp(("(def xa-t7-ub-lam ((x i64)) -> i64 (funcall (lambda ((y i64)) -> i64 (+ y z)) x))\n" + "(def xa-t7-ub-bind ((x i64)) -> i64 (bind ((a i64)) (values x) (+ a w)))\n" + "(def xa-t7-bad-lu () (lambda ((v !vec)) (at v 0)))\n" + "(def xa-t7-bad-lup () (lambda ((v (!vec i64))) (at v 0)))\n" + "(def xa-t7-bad-lus () (lambda ((v \"!vec\")) (at v 0)))\n" + "(def xa-t7-bad-lret () (lambda ((x i64)) -> !vec x))\n" + "(def xa-t7-bad-ldup () (lambda ((x i64) x) x))\n" + "(def xa-t7-bad-lnb () (lambda ((x i64)) -> i64))\n" + "(def xa-t7-bad-bu () (bind ((v !vec)) (values (vec 1)) v))\n" + "(def xa-t7-bad-bus () (bind ((v \"!vec\")) (values (vec 1)) v))\n" + "(def xa-t7-bad-bd () (bind ((a i64) (a str)) (values 1 \"x\") a))\n" + "(def (xa-t7-bad-cl a !e) ((x a)) -> a (!io missing-v) x)\n" + "(type (xa-t7-bad-te !io) i64)\n" + "(struct (xa-t7-bad-se !vec) (x i64))\n" + "(data (xa-t7-bad-de !dyn) (xa-c i64))\n")))
    bcap = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-cap !io) ((x i64)) x)\n"), {})
    buniq = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-uniq !vec) ((x i64)) x)\n"), {})
    bemp = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-empty !) ((x i64)) x)\n"), {})
    ok_err, _ar, _names, _tnames = xat_sc_positive("t7 positive", ok_src)
    if al_truthy(ok_err):
        return ok_err
    elif al_truthy(xat_missing_any(btr, ["xa-t7-nt-lam", "xa-t7-nt-bind1", "xa-t7-nt-bind2"])):
        return "t7 missed non-tail self-rec in typed lambda or bind"
    elif al_truthy(xat_missing_any(
        bst,
        ["xa-t7-ub-lam:unbound:z", "xa-t7-ub-bind:unbound:w", "xa-t7-bad-cl:unbound:missing-v"]
    )):
        return "t7 missed unbound var in typed lambda, bind, or malformed cap list"
    elif al_truthy(xat_missing_any(
        bst,
        [
            "xa-t7-bad-lu:bad_lambda",
            "xa-t7-bad-lup:bad_lambda",
            "xa-t7-bad-lus:bad_lambda",
            "xa-t7-bad-lret:bad_lambda",
            "xa-t7-bad-ldup:bad_lambda",
            "xa-t7-bad-lnb:bad_lambda",
            "xa-t7-bad-bu:bad_mv_let",
            "xa-t7-bad-bus:bad_mv_let",
            "xa-t7-bad-bd:bad_mv_let"
        ]
    )):
        return "t7 missed invalid typed lambda or bind form"
    elif ((member("def:bad_hdr", bcap) is None) or
        (member("def:bad_hdr", buniq) is None) or
        (member("def:bad_hdr", bemp) is None) or
        al_truthy(xat_missing_any(bst, ["type:bad_decl", "struct:bad_hdr", "data:bad_hdr"]))):
        return "t7 missed invalid effect/type parameter header"
    else:
        return None

# Verify the Phase 0 auditor reads Wave-T9A forms (typed &rest binders, typed actors (pid M), closed unions)
# cleanly: no false static issues, arity counts only the fixed leading parameters, a variadic call with
# any number of rest arguments passes, and under-application plus bad rest/lambda shapes are still caught.
def xat_phase0_t9a_selfcheck():
    ok_src = ("(type xa-t9a-u (or i64 str))\n" + "(type xa-t9a-ou (? (or i64 str)))\n" + "(struct xa-s-t9a (v (or i64 str)) (p (pid i64)))\n" + "(def xa-t9a-pick ((x (or i64 str))) -> (or i64 str) x)\n" + "(def xa-t9a-pid ((p (pid i64))) -> (pid i64) p)\n" + "(def xa-t9a-rest ((a i64) &rest (xs (list i64))) -> i64 (fx+ a (len xs)))\n" + "(def xa-t9a-rest-bare ((a i64) &rest xs) -> i64 (fx+ a (len xs)))\n" + "(def xa-t9a-use ((n i64) (p (pid i64))) -> i64\n" + "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n" + "    (fx+ (xa-t9a-rest n)\n" + "         (fx+ (xa-t9a-rest n n n)\n" + "              (fx+ (xa-t9a-rest-bare n n)\n" + "                   (fx+ (funcall f n n n)\n" + "                        (len (list (xa-t9a-pick n)\n" + "                                   (make-xa-s-t9a n (xa-t9a-pid p))))))))))\n")
    bad_iss = xat_sc_audit(xa_std_parse_lisp(("(def xa-t9a-bad-lu () (lambda ((a i64) &rest (zs !vec)) a))\n" + "(def xa-t9a-bad-ub ((a i64) &rest (zs (list i64))) (fx+ a (len qq)))\n")))
    ba_iss = xat_sc_audit(xa_std_parse_lisp(("(def xa-t9a-r2 ((a i64) &rest (xs (list i64))) -> i64 a)\n" + "(def xa-t9a-f1 ((a i64)) -> i64 a)\n" + "(def xa-t9a-call3 ((a i64)) -> i64 (xa-t9a-r2 a a a))\n" + "(def xa-t9a-call1 ((a i64)) -> i64 (xa-t9a-r2 a))\n" + "(def xa-t9a-call0 () -> i64 (xa-t9a-r2))\n" + "(def xa-t9a-call2 ((a i64)) -> i64 (xa-t9a-f1 a a))\n")))
    ok_err, ok_ar, _names, _tnames = xat_sc_positive("t9a positive", ok_src)
    if al_truthy(ok_err):
        return ok_err
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-t9a-rest", -1), 1)):
        return "t9a &rest arity must count only the fixed leading parameters"
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-t9a-rest-bare", -1), 1)):
        return "t9a bare &rest arity must count only the fixed leading parameters"
    elif (not (xat_varfn_key("xa-t9a-rest") in ok_ar)):
        return "t9a arity table lost the variadic marker for a typed &rest def"
    elif (not (xat_varfn_key("xa-t9a-rest-bare") in ok_ar)):
        return "t9a arity table lost the variadic marker for a bare &rest def"
    elif (xat_varfn_key("xa-t9a-pick") in ok_ar):
        return "t9a marked a fixed-arity def as variadic"
    elif (member("xa-t9a-bad-lu:bad_lambda", bad_iss) is None):
        return "t9a missed a !unique typed &rest lambda binder"
    elif (member("xa-t9a-bad-ub:unbound:qq", bad_iss) is None):
        return "t9a missed an unbound variable in a typed &rest def body"
    elif (not (member("xa-t9a-call3:arity:xa-t9a-r2", ba_iss) is None)):
        return "t9a flagged a valid variadic call with two rest arguments as over-application"
    elif (not (member("xa-t9a-call1:arity:xa-t9a-r2", ba_iss) is None)):
        return "t9a flagged a valid variadic call with zero rest arguments as an arity error"
    elif (member("xa-t9a-call0:arity:xa-t9a-r2", ba_iss) is None):
        return "t9a missed an under-applied call to a typed &rest def"
    elif (member("xa-t9a-call2:arity:xa-t9a-f1", ba_iss) is None):
        return "t9a missed an over-applied call to a fixed-arity def"
    else:
        return None

# Verify the Phase 0 auditor handles Wave-T9B forms (effect-parameterized struct/data/type headers and
# length-indexed vector annotations) while still catching body bugs and rejecting concrete capability binders.
def xat_phase0_t9b_selfcheck():
    ok_src = ("(type (xa-t9b-handler !e) (fn (i64) i64 !e))\n" + "(type xa-t9b-v4 (f64-vec 4))\n" + "(struct (xa-s-t9b !e) (h (fn (i64) i64 !e)) (v (f64-vec 4)))\n" + "(data (xa-d-t9b !e) (xa-t9b-mk (f (fn () i64 !e))))\n" + "(def (xa-t9b-run !e) ((s (xa-s-t9b !e)) (x i64)) -> i64 !e (funcall (xa-s-t9b-h s) x))\n" + "(def xa-t9b-lanes ((v (f64-vec 4)) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n" + "  (fx+ (f64-vec-len v) (fx+ (len w) (i64-vec-len b))))\n" + "(def xa-t9b-use ((s (xa-s-t9b !io)) (v xa-t9b-v4) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n" + "  (fx+ (xa-t9b-run s 1) (xa-t9b-lanes v w b)))\n")
    bad_iss = xat_sc_audit(xa_std_parse_lisp("(def xa-t9b-bad-ub ((v (f64-vec 4))) -> i64 (fx+ (f64-vec-len v) qq))\n"))
    bad_hdr_tnames = xat_collect_type_names_loop(
        xa_std_parse_lisp(("(struct (xa-s-t9b-bad !io) (x i64))\n" + "(type (xa-t9b-bad-u !vec) i64)\n" + "(struct (xa-s-t9b-dup !e !e) (x i64))\n")),
        None
    )
    ok_err, ok_ar, _names, ok_tnames = xat_sc_positive("t9b positive", ok_src)
    if al_truthy(ok_err):
        return ok_err
    elif (member("xa-s-t9b", ok_tnames) is None):
        return "t9b dropped an effect-parameterized struct type name"
    elif (member("xa-t9b-handler", ok_tnames) is None):
        return "t9b dropped an effect-parameterized type alias name"
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-t9b-run", -1), 2)):
        return "t9b miscounted the arity of a def taking an effect-parameterized struct"
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-t9b-lanes", -1), 3)):
        return "t9b miscounted the arity of a def taking length-indexed vector parameters"
    elif (not al_num_eq(al_map_get_or(ok_ar, "make-xa-s-t9b", -1), 2)):
        return "t9b miscounted the constructor arity of an effect-parameterized struct"
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-s-t9b-h", -1), 1)):
        return "t9b lost a field accessor of an effect-parameterized struct"
    elif (not (bad_hdr_tnames is None)):
        return "t9b accepted a concrete capability, uniqueness, or duplicate effect binder in a type header"
    elif (member("xa-t9b-bad-ub:unbound:qq", bad_iss) is None):
        return "t9b missed an unbound variable in a length-indexed vector def body"
    else:
        return None

# Verify the Phase 0 auditor handles Wave-T9C forms (trait declarations, impl method clauses, and
# trait-constrained generic def headers) while still catching body bugs, non-tail impl recursion, and
# malformed trait/impl declarations.
# Verify the Phase 0 auditor handles Wave T11 syntax: `int`/`num` primitive type annotations, a trait header
# carrying `:super <spec>`, default `(def ...)` methods inside a trait body, and parameterized
# `(impl ((a Ord)) (Ord (list a)) ...)` blocks, while still catching real bugs inside both of the new shapes.
def xat_phase0_t11_selfcheck():
    ok_src = ("(struct xa-t11-pi (v int))\n" + "(struct xa-t11-pn (v num))\n" + "(trait (xa-t11-eq a) (xa-t11-eqp ((x a) (y a)) -> bool))\n" + "(trait (xa-t11-ord a) :super (xa-t11-eq a)\n" + "  (xa-t11-cmp ((x a) (y a)) -> int)\n" + "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n" + "(impl (xa-t11-ord i64)\n" + "  (def xa-t11-cmp ((x int) (y int)) -> int (fx- x y)))\n" + "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n" + "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int 0))\n" + "(def xa-t11-scale ((x num) (k num)) -> num (* x k))\n" + "(def (xa-t11-max (a xa-t11-ord)) ((x a) (y a)) -> a (if (xa-t11-lt x y) y x))\n")
    bad_iss = xat_sc_audit(xa_std_parse_lisp(("(trait (xa-t11-ord a)\n" + "  (xa-t11-cmp ((x a) (y a)) -> int)\n" + "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n" + "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n" + "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int (fx+ 1 zz)))\n" + "(def xa-t11-call ((x int)) -> bool (xa-t11-lt x))\n")))
    bad_def_iss = xat_sc_audit(xa_std_parse_lisp(("(trait (xa-t11-bad a) :super (xa-t11-eq a)\n" + "  (def xa-t11-dflt ((x a)) -> int (fx+ 1 ww)))\n")))
    bad_tr = xat_audit_tail_rec(xa_std_parse_lisp(("(trait (xa-t11-num a)\n" + "  (def xa-t11-dbl ((x a)) -> int (if (fx= x 0) 0 (fx+ 1 (xa-t11-dbl (fx- x 1))))))\n" + "(impl ((a xa-t11-num)) (xa-t11-num (list a))\n" + "  (def xa-t11-tri ((x (list a))) -> int (fx+ 1 (xa-t11-tri x))))\n")))
    bad_decl_iss = xat_sc_audit(xa_std_parse_lisp(("(trait (xa-t11-bad2 a) :super (xa-t11-eq a) (xa-t11-m))\n" + "(impl ((a xa-t11-bad2)) xa-t11-bad2 (def xa-t11-m ((x int)) -> int 1))\n")))
    ok_err, ok_ar, ok_names, ok_tnames = xat_sc_positive("t11 positive", ok_src)
    if al_truthy(ok_err):
        return ok_err
    elif (not al_num_eq(al_map_get_or(ok_ar, "make-xa-t11-pi", -1), 1)):
        return "t11 misread an `int` struct field type as a second field"
    elif (not al_num_eq(al_map_get_or(ok_ar, "make-xa-t11-pn", -1), 1)):
        return "t11 misread a `num` struct field type as a second field"
    elif (member("xa-t11-ord", ok_tnames) is None):
        return "t11 dropped the type name of a trait declaring a supertrait"
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-t11-cmp", -1), 2)):
        return "t11 miscounted the declared arity of a trait method past a :super entry"
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-t11-lt", -1), 2)):
        return "t11 miscounted the arity of a trait default method"
    elif (member("xa-t11-lt", ok_names) is None):
        return "t11 dropped a trait default method from the namespace audit"
    elif ("def" in ok_ar):
        return "t11 registered a trait default method under the `def` keyword"
    elif (member("xa-t11-cmp:unbound:zz", bad_iss) is None):
        return "t11 missed an unbound variable in a parameterized impl method body"
    elif (member("xa-t11-call:arity:xa-t11-lt", bad_iss) is None):
        return "t11 missed an under-applied call to a trait default method"
    elif (member("xa-t11-dflt:unbound:ww", bad_def_iss) is None):
        return "t11 missed an unbound variable in a trait default method body"
    elif (member("xa-t11-dbl", bad_tr) is None):
        return "t11 missed non-tail direct self-recursion in a trait default method"
    elif (member("xa-t11-tri", bad_tr) is None):
        return "t11 missed non-tail direct self-recursion in a parameterized impl method"
    elif (member("trait:bad_hdr", bad_decl_iss) is None):
        return "t11 accepted a trait method signature with no parameter list past a :super entry"
    elif (member("impl:bad_hdr", bad_decl_iss) is None):
        return "t11 accepted a parameterized impl with no (Trait Type) header"
    else:
        return None

def xat_phase0_t9c_selfcheck():
    ok_src = ("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n" + "(trait (xa-t9c-show b) (xa-t9c-shw ((x b)) -> str))\n" + "(impl (xa-t9c-ord i64)\n" + "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 1)))\n" + "(impl (xa-t9c-show sym)\n" + "  (def xa-t9c-shw ((x sym)) -> str (str x)))\n" + "(def (xa-t9c-max (a xa-t9c-ord) (b xa-t9c-show) !e) ((x a) (y a) (tg b)) -> str !e\n" + "  (cat (xa-t9c-shw tg) (str (if (fx> (xa-t9c-cmp x y) 0) x y))))\n")
    bad_iss = xat_sc_audit(xa_std_parse_lisp(("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n" + "(impl (xa-t9c-ord i64)\n" + "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (fx+ x qq)))\n" + "(def xa-t9c-call ((x i64)) -> i64 (xa-t9c-cmp x))\n")))
    bad_tr = xat_audit_tail_rec(xa_std_parse_lisp(("(trait (xa-t9c-num a) (xa-t9c-dbl ((x a)) -> a))\n" + "(impl (xa-t9c-num i64)\n" + "  (def xa-t9c-dbl ((x i64)) -> i64 (if (fx= x 0) 0 (fx+ 1 (xa-t9c-dbl (fx- x 1))))))\n")))
    bad_decl_iss = xat_sc_audit(xa_std_parse_lisp(("(trait xa-t9c-flat (xa-t9c-m ((x a)) -> i64))\n" + "(impl xa-t9c-ord (def xa-t9c-m ((x i64)) -> i64 1))\n")))
    mod_src = ("(trait (xa-t9cm/ord a) (xa-t9cm/cmp ((x a) (y a)) -> i64))\n" + "(struct xa-t9cm/pt (x i64))\n" + "(impl (xa-t9cm/ord xa-t9cm/pt)\n" + "  (def xa-t9cm/cmp ((p xa-t9cm/pt) (q xa-t9cm/pt)) -> i64\n" + "    (fx- (xa-t9cm/pt-x p) (xa-t9cm/pt-x q))))\n" + "(def (xa-t9cm/max (a xa-t9cm/ord)) ((x a) (y a)) -> a\n" + "  (if (fx> (xa-t9cm/cmp x y) 0) x y))\n")
    ok_err, ok_ar, ok_names, ok_tnames = xat_sc_positive("t9c positive", ok_src)
    mod_err, mod_ar, mod_names, mod_tnames = xat_sc_positive("t9c module-scoped", mod_src)
    if al_truthy(ok_err):
        return ok_err
    elif (member("xa-t9c-ord", ok_tnames) is None):
        return "t9c dropped a trait declaration type name"
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-t9c-cmp", -1), 2)):
        return "t9c miscounted the declared arity of a trait method"
    elif (not al_num_eq(al_map_get_or(ok_ar, "xa-t9c-max", -1), 3)):
        return "t9c miscounted the arity of a trait-constrained generic def"
    elif (member("xa-t9c-cmp", ok_names) is None):
        return "t9c dropped a trait method from the namespace audit"
    elif al_truthy(mod_err):
        return mod_err
    elif (member("xa-t9cm/ord", mod_tnames) is None):
        return "t9c dropped the type name of a trait declared inside a module"
    elif (not al_num_eq(al_map_get_or(mod_ar, "xa-t9cm/cmp", -1), 2)):
        return "t9c miscounted the declared arity of a module trait method"
    elif (not al_num_eq(al_map_get_or(mod_ar, "xa-t9cm/max", -1), 2)):
        return "t9c miscounted the arity of a module constrained generic def"
    elif (member("xa-t9cm/cmp", mod_names) is None):
        return "t9c dropped a module trait method from the namespace audit"
    elif (member("xa-t9c-cmp:unbound:qq", bad_iss) is None):
        return "t9c missed an unbound variable in an impl method body"
    elif (member("xa-t9c-call:arity:xa-t9c-cmp", bad_iss) is None):
        return "t9c missed an under-applied call to a trait method"
    elif (member("xa-t9c-dbl", bad_tr) is None):
        return "t9c missed non-tail direct self-recursion in an impl method body"
    elif (member("trait:bad_hdr", bad_decl_iss) is None):
        return "t9c accepted a trait declaration without a (Name a) header"
    elif (member("impl:bad_hdr", bad_decl_iss) is None):
        return "t9c accepted an impl declaration without a (Trait Type) header"
    else:
        return None

# Phase 0 lint of the Phase 23 corpus: a missing or malformed `;; regress:` header or NAME.expected fails here, in the
# cheap static gate, instead of only in a full corpus run. Returns nil, or the first problem found.
# !caps: !fs-ro
def xat_phase0_regress_lint(rdir):
    st = sys_stat(rdir)
    if ((st is None) or (not al_num_eq((nth(2, st) & 61440), 16384))):
        return None
    else:
        return xat_phase0_regress_lint_loop(rdir, xat_rg_collect_files(sys_readdir(rdir), None))

# Applies Phase 23's case checks (header prefix, strict mode list, NAME.expected) to each corpus file in turn.
# !caps: !fs-ro
def xat_phase0_regress_lint_loop(rdir, files):
    if (files is None):
        return None
    else:
        f = head(files)
        name = al_sub(f, 0, al_wrap((al_len(f) - 4)))
        hdr = xat_first_line(read_file(xat_path_join(rdir, f)))
        hdr_ok = xat_startswith(hdr, ";; regress:")
        mpos = string_find(hdr, "modes=", 0)
        mres = (
            xat_rg_modes_loop(
                ("o1,o2,gc64k,eval" if (mpos < 0) else al_sub(hdr, al_wrap((mpos + 6)), al_len(hdr))),
                None
            )
            if al_truthy(hdr_ok)
            else cons(None, None)
        )
        if (not al_truthy(hdr_ok)):
            return (f + ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '" + xat_trunc(hdr, 80) + "')")
        elif (not (head(mres) is None)):
            return (f + ": bad header modes: " + head(mres))
        elif (tail(mres) is None):
            return (f + ": no modes would execute")
        elif (not al_truthy(xat_stat_exists(xat_path_join(rdir, (name + ".expected"))))):
            return (f + ": missing " + name + ".expected")
        else:
            return xat_phase0_regress_lint_loop(rdir, tail(files))

# Map the Phase 0 `--dir` source directory to its checkout root (`.` for a bare relative `src`).
def xat_sl_root(dir):
    d = al_sub(dir, 0, xat_strip_trailing_slash(dir, al_len(dir)))
    if al_truthy(xat_contains(d, "/")):
        return xat_dirname(d)
    else:
        return "."

# Return the smaller of two fixnum indices.
# local
def xat_sl_min(a, b):
    if (a < b):
        return a
    else:
        return b

# Return the next index >= i of byte b (n when absent), reusing a cached hit p that is still at or past i.
# local
def xat_sl_next(s, i, n, b, p):
    if (p >= i):
        return p
    else:
        q = bytes_find_byte(s, i, b)
        if (q < 0):
            return n
        else:
            return q

# Recognize the shared reader's atom delimiters: whitespace, `"`, `'`, `(`, `)`, `,`, `;` and backtick.
# local
def xat_sl_delim_p(cc):
    return (
        al_bool(al_num_eq(cc, 32)) or
        (
            al_bool(al_num_eq(cc, 10)) or
            (
                al_bool(al_num_eq(cc, 9)) or
                (
                    al_bool(al_num_eq(cc, 13)) or
                    (
                        al_bool(al_num_eq(cc, 34)) or
                        (
                            al_bool(al_num_eq(cc, 39)) or
                            (
                                al_bool(al_num_eq(cc, 40)) or
                                (
                                    al_bool(al_num_eq(cc, 41)) or
                                    (al_bool(al_num_eq(cc, 44)) or (al_bool(al_num_eq(cc, 59)) or al_bool(al_num_eq(cc, 96))))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Count the run of backslashes ending just before index q, stopping at lo.
# local
def xat_sl_bs_run(s, q, lo, k):
    if ((q > lo) and al_num_eq(al_at(s, al_wrap((q - 1))), 92)):
        return xat_sl_bs_run(s, al_wrap((q - 1)), lo, al_wrap((k + 1)))
    else:
        return k

# Return the index just past the closing `term` of a `"..."` or `|...|` body starting at lo; a `term` preceded by an
# odd backslash run is escaped (the shared reader's backslash-escapes-next-byte rule). -1 when unterminated.
# local
def xat_sl_delim_end(s, i, lo, term):
    q = bytes_find_byte(s, i, term)
    if (q < 0):
        return -1
    elif al_num_eq((xat_sl_bs_run(s, q, lo, 0) & 1), 0):
        return al_wrap((q + 1))
    else:
        return xat_sl_delim_end(s, al_wrap((q + 1)), lo, term)

# Report whether a `|` at m opens a quoted symbol: only at a token start (after a delimiter, a `,@` prefix, or the
# end le of the previous string or `|sym|` token), since the reader keeps a mid-atom `|` inside the atom.
# local
def xat_sl_bar_start_p(s, m, le):
    return (
        True
        if al_num_eq(m, 0)
        else (
            True
            if al_num_eq(m, le)
            else al_or(
                xat_sl_delim_p(al_at(s, al_wrap((m - 1)))),
                lambda: (
                    al_bool((m >= 2)) and
                    (
                        al_bool(al_num_eq(al_at(s, al_wrap((m - 1))), 64)) and
                        al_bool(al_num_eq(al_at(s, al_wrap((m - 2))), 44))
                    )
                )
            )
        )
    )

# Return the index just past the `)` closing the list being skipped at the given depth, hopping between cached next
# `(` po, `)` pc, `"` pq, `;` ps and `|` pb hits (each the first at or after the cursor, n when absent); -1 when
# unterminated. Parens refresh only their own cache; xat-sl-skip-rare handles the reader's other tokens.
# local
def xat_sl_skip(s, n, depth, po, pc, pq, ps, pb, le):
    m = xat_sl_min(xat_sl_min(xat_sl_min(po, pc), xat_sl_min(pq, ps)), pb)
    if (m >= n):
        return -1
    elif al_num_eq(m, po):
        q = bytes_find_byte(s, al_wrap((m + 1)), 40)
        return xat_sl_skip(s, n, al_wrap((depth + 1)), (n if (q < 0) else q), pc, pq, ps, pb, le)
    elif al_num_eq(m, pc):
        if al_num_eq(depth, 1):
            return al_wrap((m + 1))
        else:
            q = bytes_find_byte(s, al_wrap((m + 1)), 41)
            return xat_sl_skip(s, n, al_wrap((depth - 1)), po, (n if (q < 0) else q), pq, ps, pb, le)
    else:
        return xat_sl_skip_rare(s, m, n, depth, po, pc, pq, ps, pb, le)

# Handle a `;` comment, a `"..."` string, or a `|` (a quoted symbol only at a token start) at m inside a skipped
# list, then resume xat-sl-skip with every stale cache refreshed past the consumed token.
# local
def xat_sl_skip_rare(s, m, n, depth, po, pc, pq, ps, pb, le):
    c = al_at(s, m)
    m1 = al_wrap((m + 1))
    e = ((lambda nl: (-1 if (nl < 0) else al_wrap((nl + 1))))(bytes_find_byte(s, m1, 10)) if al_num_eq(c, 59) else (m1 if (al_num_eq(c, 124) and (not al_truthy(xat_sl_bar_start_p(s, m, le)))) else xat_sl_delim_end(s, m1, m1, c)))
    if (e < 0):
        return -1
    else:
        return xat_sl_skip(s, n, depth, xat_sl_next(s, e, n, 40, po), xat_sl_next(s, e, n, 41, pc), xat_sl_next(s, e, n, 34, pq), xat_sl_next(s, e, n, 59, ps), xat_sl_next(s, e, n, 124, pb), (e if (al_num_eq(c, 34) or (al_num_eq(c, 124) and (not al_num_eq(e, m1)))) else le))

# Skip the rest of a list from body index i (depth 1), where le is the end of a just-read string or `|sym|` token.
# local
def xat_sl_skip_from(s, i, n, le):
    return xat_sl_skip(s, n, 1, xat_sl_next(s, i, n, 40, -1), xat_sl_next(s, i, n, 41, -1), xat_sl_next(s, i, n, 34, -1), xat_sl_next(s, i, n, 59, -1), xat_sl_next(s, i, n, 124, -1), le)

# Skip whitespace and `;` line comments from i, returning the next datum index (n at EOF).
# local
def xat_sl_ws(s, i, n):
    j = bytes_skip_ws(s, i)
    if ((j < n) and al_num_eq(al_at(s, j), 59)):
        e = bytes_find_byte(s, j, 10)
        if (e < 0):
            return n
        else:
            return xat_sl_ws(s, al_wrap((e + 1)), n)
    else:
        return j

# Return the index just past the datum at i (after any `'`, backtick, `,` or `,@` prefixes), or -1 when it is missing
# or unterminated.
# local
def xat_sl_skip_datum(s, i, n):
    j = xat_sl_ws(s, i, n)
    if (j >= n):
        return -1
    else:
        c = al_at(s, j)
        j1 = al_wrap((j + 1))
        if al_num_eq(c, 40):
            return xat_sl_skip_from(s, j1, n, -1)
        elif al_num_eq(c, 41):
            return -1
        elif (al_num_eq(c, 35) and (j1 < n) and al_num_eq(al_at(s, j1), 40)):
            return xat_sl_skip_from(s, al_wrap((j + 2)), n, -1)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96)):
            return xat_sl_skip_datum(s, j1, n)
        elif al_num_eq(c, 44):
            return xat_sl_skip_datum(s, (al_wrap((j + 2)) if ((j1 < n) and al_num_eq(al_at(s, j1), 64)) else j1), n)
        elif (al_num_eq(c, 34) or al_num_eq(c, 124)):
            return xat_sl_delim_end(s, j1, j1, c)
        else:
            return bytes_scan_atom(s, j)

# Read the symbol at i (bare atom or unescaped `|sym|`) as `(values text end)`; text is nil for any other datum.
# local
def xat_sl_token(s, i, n):
    j = xat_sl_ws(s, i, n)
    if (j >= n):
        return (None, j)
    else:
        c = al_at(s, j)
        if al_num_eq(c, 124):
            ni, sv = xa_std_read_delimited(s, al_wrap((j + 1)), n, 124)
            if (ni is None):
                return (None, n)
            else:
                return (sv, ni)
        elif al_truthy(xat_sl_delim_p(c)):
            return (None, j)
        else:
            e = bytes_scan_atom(s, j)
            return (al_sub(s, j, e), e)

# Recognize the definition heads the fn cap applies to (`def`, `def-`, `defun`, `defun-local`, `defmacro`).
# local
def xat_sl_def_head_p(h):
    return (
        al_equal(h, "def") or
        (
            al_equal(h, "def-") or
            (al_equal(h, "defun") or (al_equal(h, "defun-local") or al_equal(h, "defmacro")))
        )
    )

# Return the name after a definition head, also inside a generic `(name a !e)` header, or nil.
# local
def xat_sl_def_name(s, i, n):
    j = xat_sl_ws(s, i, n)
    nm, _e = xat_sl_token(s, (al_wrap((j + 1)) if ((j < n) and al_num_eq(al_at(s, j), 40)) else j), n)
    return nm

# Parse an `impl` header at i into `(values trait types end)` (trait nil when malformed): the concrete
# `(Trait T1 ... Tn)` or, for a parameterized `(impl (vars ...) (Trait P1 ... Pn) ...)`, the trait application after
# the variable list (the shared Wave-T15 rule: the second element is a list headed by a symbol that is no
# definition keyword and no keyword). Each target keeps its raw source text, the tuple space-joined, so distinct
# instantiations never share a scope and a single-target key reads exactly as before.
# local
def xat_sl_impl_hdr(s, i, n):
    j = xat_sl_ws(s, i, n)
    if ((j >= n) or (not al_num_eq(al_at(s, j), 40))):
        return (None, None, j)
    else:
        xe = xat_sl_skip_datum(s, j, n)
        k = (n if (xe < 0) else xat_sl_ws(s, xe, n))
        if al_truthy(xat_sl_pimpl_y_p(s, k, n)):
            return xat_sl_hdr_list(s, k, n)
        else:
            return xat_sl_hdr_list(s, j, n)

# Report whether the datum at k is a list headed by a symbol that is no definition keyword (by base name) and no
# keyword: the trait application of a parameterized impl.
# local
def xat_sl_pimpl_y_p(s, k, n):
    return (
        (
            (
                lambda h, _he:
                    (
                        al_bool((not (h is None))) and
                        (
                            al_bool((al_len(h) > 0)) and
                            (
                                al_bool((not al_num_eq(al_at(h, 0), 58))) and
                                al_bool((not al_truthy(xat_sl_def_head_p(string_downcase(xat_sl_base_name(h))))))
                            )
                        )
                    )
            )(*(xat_sl_token(s, al_wrap((k + 1)), n)))
            if al_num_eq(al_at(s, k), 40)
            else None
        )
        if (k < n)
        else None
    )

# Base name of a possibly module-qualified symbol text: everything after its last `/`.
# local
def xat_sl_base_name(h):
    sl = xat_sl_last_slash(h, 0, -1)
    if (sl < 0):
        return h
    else:
        return al_sub(h, al_wrap((sl + 1)), al_len(h))

# Index of the last `/` of a string, or -1.
# local
def xat_sl_last_slash(h, i, best):
    if (i >= al_len(h)):
        return best
    elif al_num_eq(al_at(h, i), 47):
        return xat_sl_last_slash(h, al_wrap((i + 1)), i)
    else:
        return xat_sl_last_slash(h, al_wrap((i + 1)), best)

# Read the trait application list at j as `(values trait "T1 ... Tn" end)`, trait nil when malformed or empty.
# local
def xat_sl_hdr_list(s, j, n):
    tr, te = xat_sl_token(s, al_wrap((j + 1)), n)
    if (tr is None):
        return (None, None, j)
    else:
        return xat_sl_hdr_tys(s, te, n, tr, None, j)

# Collect the raw target texts of a trait application up to its `)`.
# local
def xat_sl_hdr_tys(s, i, n, tr, acc, j0):
    k = xat_sl_ws(s, i, n)
    if (k >= n):
        return (None, None, j0)
    elif al_num_eq(al_at(s, k), 41):
        if (acc is None):
            return (None, None, j0)
        else:
            return (tr, string_join(reverse(acc), " "), al_wrap((k + 1)))
    else:
        ke = xat_sl_skip_datum(s, k, n)
        if (ke < 0):
            return (None, None, j0)
        else:
            return xat_sl_hdr_tys(s, ke, n, tr, cons(al_sub(s, k, ke), acc), j0)

# Classify the list at j by its head: a definition is recorded as `(vec scope name start end)` and skipped whole (so
# quoted templates inside it never count), `module`/`impl` bodies are walked at their allowed depth, and any other list
# is skipped; returns `(values end acc err)`.
# local
def xat_sl_form(s, j, n, mode, scope, mname, acc):
    head_2, he = xat_sl_token(s, al_wrap((j + 1)), n)
    h = ("" if (head_2 is None) else string_downcase(head_2))
    if al_truthy(xat_sl_def_head_p(h)):
        e = xat_sl_skip_from(s, he, n, he)
        if (e < 0):
            return (n, acc, "unterminated definition")
        else:
            nm = xat_sl_def_name(s, he, n)
            return (e, (acc if (nm is None) else cons([scope, string_downcase(nm), j, e], acc)), None)
    elif (al_num_eq(mode, 0) and al_equal(h, "module")):
        mn, me = xat_sl_token(s, he, n)
        if (mn is None):
            return xat_sl_skip_list(s, j, n, acc)
        else:
            return xat_sl_body(s, me, n, 1, format_sexp([sym("mod"), mn]), mn, acc)
    elif ((mode < 2) and al_equal(h, "impl")):
        tr, ty, ie = xat_sl_impl_hdr(s, he, n)
        if (tr is None):
            return xat_sl_skip_list(s, j, n, acc)
        elif al_num_eq(mode, 0):
            return xat_sl_body(s, ie, n, 2, format_sexp([sym("impl"), tr, ty]), mname, acc)
        else:
            return xat_sl_body(s, ie, n, 3, format_sexp([sym("mod-impl"), mname, tr, ty]), mname, acc)
    else:
        return xat_sl_skip_list(s, j, n, acc)

# Skip the uninteresting list opening at j, returning `(values end acc err)`.
# local
def xat_sl_skip_list(s, j, n, acc):
    e = xat_sl_skip_from(s, al_wrap((j + 1)), n, -1)
    if (e < 0):
        return (n, acc, "unterminated list")
    else:
        return (e, acc, None)

# Walk a form sequence from i (mode 0 top level to EOF; 1 module, 2 impl, 3 module impl bodies ending at their `)`),
# collecting definitions onto acc; returns `(values end acc err)`.
# local
def xat_sl_body(s, i, n, mode, scope, mname, acc):
    j = xat_sl_ws(s, i, n)
    if (j >= n):
        return (n, acc, (None if al_num_eq(mode, 0) else ("unterminated " + scope + " body")))
    else:
        c = al_at(s, j)
        if al_num_eq(c, 41):
            if al_num_eq(mode, 0):
                return (j, acc, "unbalanced ')'")
            else:
                return (al_wrap((j + 1)), acc, None)
        elif al_num_eq(c, 40):
            e, acc2, err = xat_sl_form(s, j, n, mode, scope, mname, acc)
            if (err is None):
                return xat_sl_body(s, e, n, mode, scope, mname, acc2)
            else:
                return (j, acc2, err)
        else:
            e = xat_sl_skip_datum(s, j, n)
            if (e < 0):
                return (j, acc, "unterminated datum")
            else:
                return xat_sl_body(s, e, n, mode, scope, mname, acc)

# Count LF bytes in s[i, lim) by hopping between hits, accumulating onto acc.
# local
def xat_sl_count_nl(s, i, lim, acc):
    q = bytes_find_byte(s, i, 10)
    if ((q < 0) or (q >= lim)):
        return acc
    else:
        return xat_sl_count_nl(s, al_wrap((q + 1)), lim, al_wrap((acc + 1)))

# Physical line count with `wc -l` semantics plus one for a non-empty final line lacking its LF.
def xat_sl_loc(s):
    n = al_len(s)
    k = xat_sl_count_nl(s, 0, n, 0)
    if ((n > 0) and (not al_num_eq(al_at(s, al_wrap((n - 1))), 10))):
        return al_wrap((k + 1))
    else:
        return k

# Scan one source text into `(values defs err)` with defs in source order, skipping a line-0 `#!` like the reader.
def xat_sl_scan_defs(s):
    n = al_len(s)
    e0 = (bytes_find_byte(s, 0, 10) if ((n >= 2) and al_truthy(string_eq_at(s, 0, "#!"))) else 0)
    i0 = (n if (e0 < 0) else e0)
    e, acc, err = xat_sl_body(s, i0, n, 0, "top", "", None)
    return (reverse(acc), (
        None
        if (err is None)
        else (err + " near line " + str(al_wrap((xat_sl_count_nl(s, 0, xat_sl_min(e, n), 0) + 1))))
    ))

# Attach line facts to ordered definitions with one forward LF cursor: each becomes `(vec scope name line span w)`,
# where w is the docblock waiver state (0, 1, or an error string) when wok says the text has a waiver marker.
# local
def xat_sl_spans(s, defs, pos, line, wok, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        st = d[2]
        cl = al_wrap((d[3] - 1))
        l1 = xat_sl_count_nl(s, pos, st, line)
        l2 = xat_sl_count_nl(s, st, cl, l1)
        return xat_sl_spans(s, tail(defs), cl, l2, wok, cons(
            [
                d[0],
                d[1],
                al_wrap((l1 + 1)),
                al_wrap((al_wrap((l2 - l1)) + 1)),
                (xat_sl_waiver(s, st) if al_truthy(wok) else 0)
            ],
            acc
        ))

# Pure per-file facts for the lint fold (run in parallel): `(vec path loc scan-err defs)` with spanned definitions.
# local
def xat_sl_file_facts(src):
    path = head(src)
    s = tail(src)
    loc = xat_sl_loc(s)
    defs, err = xat_sl_scan_defs(s)
    if (err is None):
        return [path, loc, None, xat_sl_spans(s, defs, 0, 0, xat_contains(s, "lint:allow-long-fn"), None)]
    else:
        return [path, loc, err, None]

# Return the index of the first byte of the line containing p.
# local
def xat_sl_line_start(s, p):
    if (p <= 0):
        return 0
    elif al_num_eq(al_at(s, al_wrap((p - 1))), 10):
        return p
    else:
        return xat_sl_line_start(s, al_wrap((p - 1)))

# Report whether s[i, j) holds only spaces and tabs.
# local
def xat_sl_blank_p(s, i, j):
    if (i >= j):
        return True
    elif (al_num_eq(al_at(s, i), 32) or al_num_eq(al_at(s, i), 9)):
        return xat_sl_blank_p(s, al_wrap((i + 1)), j)
    else:
        return None

# Walk the contiguous `;;` docblock ending just above line start ls (a blank or code line ends it); returns found
# (0 none, 1 waived) or an error string for a waiver marker without a reason.
# local
def xat_sl_doc_waiver(s, ls, found):
    if (ls <= 0):
        return found
    else:
        ps = xat_sl_line_start(s, al_wrap((ls - 1)))
        ln = xat_trim(al_sub(s, ps, al_wrap((ls - 1))))
        if (not al_truthy(xat_startswith(ln, ";;"))):
            return found
        elif al_truthy(xat_startswith(ln, ";; lint:allow-long-fn")):
            rest = al_sub(ln, 21, al_len(ln))
            if (al_equal(xat_trim(rest), "") or (not al_truthy(xat_is_ws_cc(al_at(rest, 0))))):
                return "`;; lint:allow-long-fn` waiver needs a non-empty reason"
            else:
                return xat_sl_doc_waiver(s, ps, 1)
        else:
            return xat_sl_doc_waiver(s, ps, found)

# Waiver state of the definition starting at p: its `(` must lead its line so the adjacent docblock attaches.
# local
def xat_sl_waiver(s, p):
    ls = xat_sl_line_start(s, p)
    if al_truthy(xat_sl_blank_p(s, ls, p)):
        return xat_sl_doc_waiver(s, ls, 0)
    else:
        return 0

# File LOC cap for a repo-relative path: 2,000 under lib/, 3,000 under src/ and tools/.
# local
def xat_sl_file_cap(p):
    if al_truthy(xat_startswith(p, "lib/")):
        return 2000
    else:
        return 3000

# Report whether a ratchet path is canonical: relative, `.aln`, under src/, tools/ or lib/, with no `./`, `..` or `//`.
# local
def xat_sl_canon_path_p(p):
    return (
        (
            (
                (
                    (
                        al_bool((not al_truthy(xat_contains(p, "//")))) and
                        (
                            al_bool((not al_truthy(xat_contains(p, "/./")))) and
                            al_bool((not al_truthy(xat_contains(p, ".."))))
                        )
                    )
                    if al_truthy(al_or(
                        xat_startswith(p, "src/"),
                        lambda: al_or(xat_startswith(p, "tools/"), lambda: xat_startswith(p, "lib/"))
                    ))
                    else None
                )
                if al_truthy(xat_endswith(p, ".aln"))
                else None
            )
            if (al_len(p) > 4)
            else None
        )
        if stringp(p)
        else None
    )

# Report whether every element of a proper list is a string.
# local
def xat_sl_all_str_p(xs):
    if (xs is None):
        return True
    elif (pairp(xs) and stringp(head(xs))):
        return xat_sl_all_str_p(tail(xs))
    else:
        return None

# Validate a ratchet scope datum (`top`, `(mod M)`, `(impl T Ty)`, `(mod-impl M T Ty)`, string fields) and return its
# canonical printed text (the same text the scanner builds), or nil.
# local
def xat_sl_scope_text(sc):
    if symbolp(sc):
        if al_equal(str(sc), "top"):
            return "top"
        else:
            return None
    elif (pairp(sc) and symbolp(head(sc)) and al_truthy(xat_sl_all_str_p(tail(sc)))):
        h = str(head(sc))
        k = xat_list_len(tail(sc))
        if ((al_equal(h, "mod") and al_num_eq(k, 1)) or
            (al_equal(h, "impl") and al_num_eq(k, 2)) or
            (al_equal(h, "mod-impl") and al_num_eq(k, 3))):
            return format_sexp(sc)
        else:
            return None
    else:
        return None

# Report whether x is an integer limit in (lo, 10^9].
# local
def xat_sl_limit_p(x, lo):
    return (numberp(x) and (al_bool((not f64p(x))) and (al_bool((x > lo)) and al_bool((x <= 1000000000)))))

# Join the path, scope text and lowercase name of a definition into its ratchet map key.
# local
def xat_sl_key(path, scope, name):
    return (path + "\t" + scope + "\t" + name)

# Validate `(files ...)` entries `("path" ceiling)` into `(values err fmap order)`, rejecting non-canonical paths,
# duplicates and ceilings that do not exceed the path's file cap.
# local
def xat_sl_parse_files(es, fmap, order):
    if (es is None):
        return (None, fmap, reverse(order))
    else:
        e = head(es)
        txt = format_sexp(e)
        ok = (
            (
                (xat_sl_limit_p(nth(1, e), 0) if al_truthy(xat_sl_canon_path_p(head(e))) else None)
                if al_num_eq(xat_list_len(e), 2)
                else None
            )
            if pairp(e)
            else None
        )
        if (not al_truthy(ok)):
            return (("bad (files ...) entry " + txt + " (want (\"<canonical path>\" <positive ceiling>))"), fmap, order)
        elif (head(e) in fmap):
            return (("duplicate (files ...) entry " + txt), fmap, order)
        elif (nth(1, e) <= xat_sl_file_cap(head(e))):
            return (("(files ...) entry " + txt + " is within the " + str(xat_sl_file_cap(head(e))) + "-LOC cap; remove it"), fmap, order)
        else:
            return xat_sl_parse_files(tail(es), map_put(fmap, head(e), nth(1, e)), cons(head(e), order))

# Validate `(funcs ...)` entries `("path" scope "name" ceiling)` into `(values err fnmap order)`, rejecting bad scopes,
# non-lowercase names, duplicate keys and ceilings that do not exceed the 150-LOC fn cap.
# local
def xat_sl_parse_funcs(es, fnmap, order):
    if (es is None):
        return (None, fnmap, reverse(order))
    else:
        e = head(es)
        txt = format_sexp(e)
        ok = (
            (
                (
                    (
                        (
                            (
                                (xat_sl_limit_p(nth(3, e), 0) if al_equal(nth(2, e), string_downcase(nth(2, e))) else None)
                                if (al_len(nth(2, e)) > 0)
                                else None
                            )
                            if stringp(nth(2, e))
                            else None
                        )
                        if (not (xat_sl_scope_text(nth(1, e)) is None))
                        else None
                    )
                    if al_truthy(xat_sl_canon_path_p(head(e)))
                    else None
                )
                if al_num_eq(xat_list_len(e), 4)
                else None
            )
            if pairp(e)
            else None
        )
        key = (xat_sl_key(head(e), xat_sl_scope_text(nth(1, e)), nth(2, e)) if al_truthy(ok) else "")
        if (not al_truthy(ok)):
            return (("bad (funcs ...) entry " + txt + " (want (\"<canonical path>\" <scope> \"<lowercase name>\" <ceiling>))"), fnmap, order)
        elif (key in fnmap):
            return (("duplicate (funcs ...) entry " + txt), fnmap, order)
        elif (nth(3, e) <= 150):
            return (("(funcs ...) entry " + txt + " is within the 150-LOC fn cap; remove it"), fnmap, order)
        else:
            return xat_sl_parse_funcs(tail(es), map_put(fnmap, key, nth(3, e)), cons([key, txt, nth(3, e), head(e)], order))

# Report whether form f is a list headed by the symbol named h.
# local
def xat_sl_head_p(f, h):
    return (pairp(f) and (symbolp(head(f)) and al_equal(str(head(f)), h)))

# Parse and validate tools/size_ratchet.sexp text into a state map (`max-waivers`, `fmap`, `forder`, `fnmap`,
# `fnorder`) or an error string, enforcing the exact `(size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...))`
# shape with the fixed caps.
def xat_sl_parse_ratchet(txt):
    r = xa_std_parse_lisp_try(txt)
    if (not al_eq(r[0], sym("ok"))):
        return ("tools/size_ratchet.sexp: unreadable: " + r[1])
    else:
        forms = r[1]
        f = (head(forms) if (pairp(forms) and (tail(forms) is None)) else None)
        ok = (
            (
                (
                    (
                        (xat_sl_head_p(nth(4, f), "funcs") if al_truthy(xat_sl_head_p(nth(3, f), "files")) else None)
                        if al_truthy(xat_sl_head_p(nth(2, f), "max-waivers"))
                        else None
                    )
                    if al_truthy(xat_sl_head_p(nth(1, f), "caps"))
                    else None
                )
                if al_num_eq(xat_list_len(f), 5)
                else None
            )
            if al_truthy(xat_sl_head_p(f, "size-ratchet"))
            else None
        )
        mw = (nth(2, f) if al_truthy(ok) else None)
        if (not al_truthy(ok)):
            return "tools/size_ratchet.sexp: want exactly one (size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...)) form"
        elif (not al_equal(format_sexp(nth(1, f)), "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))")):
            return "tools/size_ratchet.sexp: (caps ...) must stay exactly (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))"
        elif (not (al_num_eq(xat_list_len(mw), 2) and al_truthy(xat_sl_limit_p(nth(1, mw), -1)))):
            return "tools/size_ratchet.sexp: want (max-waivers <non-negative integer>)"
        else:
            e1, fmap, forder = xat_sl_parse_files(tail(nth(3, f)), {}, None)
            e2, fnmap, fnorder = (xat_sl_parse_funcs(tail(nth(4, f)), {}, None) if (e1 is None) else (None, None, None))
            if (not (e1 is None)):
                return ("tools/size_ratchet.sexp: " + e1)
            elif (not (e2 is None)):
                return ("tools/size_ratchet.sexp: " + e2)
            else:
                m = map_put({}, "max-waivers", nth(1, mw))
                m_2 = map_put(m, "fmap", fmap)
                m_3 = map_put(m_2, "forder", forder)
                m_4 = map_put(m_3, "fnmap", fnmap)
                return map_put(m_4, "fnorder", fnorder)

# Push one violation onto the lint state's error list.
# local
def xat_sl_err(st, msg):
    return map_put(st, "errs", cons(msg, st.get("errs")))

# Check one definition: waiver accounting, ratcheted keys (max span recorded for the final pass, looked up only in
# files with funcs entries) and the fn cap.
# local
def xat_sl_check_def(st, path, d, rat):
    scope = d[0]
    nm = d[1]
    span = d[3]
    wr = d[4]
    w = (0 if stringp(wr) else wr)
    key = (xat_sl_key(path, scope, nm) if al_truthy(rat) else "")
    st_2 = (map_put(st, "waivers", al_wrap((st.get("waivers") + 1))) if al_num_eq(w, 1) else st)
    if stringp(wr):
        return xat_sl_err(st_2, (path + ":" + str(d[2]) + " " + scope + " \"" + nm + "\": " + wr))
    elif (al_truthy(rat) and (key in st_2.get("fnmap"))):
        fs = st_2.get("fspan")
        return map_put(st_2, "fspan", map_put(fs, key, (-1 if al_num_eq(w, 1) else (xat_sl_max_span(fs.get(key), span) if (key in fs) else span))))
    elif ((span > 150) and al_num_eq(w, 0)):
        return xat_sl_err(st_2, (path + ":" + str(d[2]) + " " + scope + " \"" + nm + "\": " + str(span) + " LOC exceeds the 150-LOC fn cap (decompose it into named helpers;" + " tools/size_ratchet.sexp admits no new exemptions)"))
    else:
        return st_2

# Combine two recorded spans for a duplicated key, keeping the waiver sentinel -1 sticky.
# local
def xat_sl_max_span(a, b):
    if (a < 0):
        return a
    elif (a > b):
        return a
    else:
        return b

# Fold xat-sl-check-def over a file's definitions.
# local
def xat_sl_check_defs(st, path, ds, rat):
    if (ds is None):
        return st
    else:
        return xat_sl_check_defs(xat_sl_check_def(st, path, head(ds), rat), path, tail(ds), rat)

# Fold one file's facts: record ratcheted file LOC, flag new over-cap files and scan errors, then check definitions.
# local
def xat_sl_check_file(st, f):
    path = f[0]
    loc = f[1]
    cap = xat_sl_file_cap(path)
    st_2 = map_put(st, "nfiles", al_wrap((st.get("nfiles") + 1)))
    st_3 = (map_put(st_2, "floc", map_put(st_2.get("floc"), path, loc)) if (path in st_2.get("fmap")) else (xat_sl_err(st_2, (path + ": " + str(loc) + " LOC exceeds the " + str(cap) + "-LOC file cap (split it; tools/size_ratchet.sexp admits no new exemptions)")) if (loc > cap) else st_2))
    if (not (f[2] is None)):
        return xat_sl_err(st_3, (path + ": size-lint scanner: " + f[2]))
    else:
        return xat_sl_check_defs(map_put(st_3, "ndefs", al_wrap((st_3.get("ndefs") + xat_list_len(f[3])))), path, f[3], al_bool((path in st_3.get("fnpaths"))))

# Final pass over `(files ...)` entries in ratchet order: stale, now-under-cap, and over-ceiling checks.
# local
def xat_sl_final_files(st, ps):
    if (ps is None):
        return st
    else:
        p = head(ps)
        c = st.get("fmap").get(p)
        cap = xat_sl_file_cap(p)
        fl = st.get("floc")
        st_2 = (xat_sl_err(st, ("stale tools/size_ratchet.sexp (files ...) entry " + p + ": file not found; remove it")) if (not (p in fl)) else (xat_sl_err(st, (p + ": " + str(fl.get(p)) + " LOC is now within the " + str(cap) + "-LOC cap; remove its (files ...) entry from tools/size_ratchet.sexp")) if (fl.get(p) <= cap) else (xat_sl_err(st, (p + ": " + str(fl.get(p)) + " LOC exceeds its tools/size_ratchet.sexp ceiling " + str(c) + " (ceilings only ratchet down)")) if (fl.get(p) > c) else st)))
        return xat_sl_final_files(st_2, tail(ps))

# Final pass over `(funcs ...)` entries in ratchet order: stale, waived, now-under-cap, and over-ceiling checks.
# local
def xat_sl_final_funcs(st, es):
    if (es is None):
        return st
    else:
        e = head(es)
        key = e[0]
        txt = e[1]
        c = e[2]
        fs = st.get("fspan")
        sp = (fs.get(key) if (key in fs) else 0)
        st_2 = (xat_sl_err(st, ("stale tools/size_ratchet.sexp (funcs ...) entry " + txt + ": definition not found; remove it")) if (not (key in fs)) else (xat_sl_err(st, (txt + ": waived definition must not also have a (funcs ...) entry")) if (sp < 0) else (xat_sl_err(st, (txt + ": " + str(sp) + " LOC is now within the 150-LOC fn cap;" + " remove its (funcs ...) entry from tools/size_ratchet.sexp")) if (sp <= 150) else (xat_sl_err(st, (txt + ": " + str(sp) + " LOC exceeds its tools/size_ratchet.sexp ceiling " + str(c) + " (ceilings only ratchet down)")) if (sp > c) else st))))
        return xat_sl_final_funcs(st_2, tail(es))

# Fold xat-sl-check-file over the facts list in source order.
# local
def xat_sl_check_files(st, fs):
    if (fs is None):
        return st
    else:
        return xat_sl_check_files(xat_sl_check_file(st, head(fs)), tail(fs))

# Insert an `(idx size . src)` item into a list kept in descending size order.
# local
def xat_sl_ins_desc(x, xs, acc):
    if ((xs is None) or (head(tail(x)) >= head(tail(head(xs))))):
        return xat_rev_prepend(acc, cons(x, xs))
    else:
        return xat_sl_ins_desc(x, tail(xs), cons(head(xs), acc))

# Tag each source with its index and byte size, sorted largest first for longest-processing-time packing.
# local
def xat_sl_by_size(srcs, i, acc):
    if (srcs is None):
        return acc
    else:
        return xat_sl_by_size(tail(srcs), al_wrap((i + 1)), xat_sl_ins_desc(cons(i, cons(al_len(tail(head(srcs))), head(srcs))), acc, None))

# Add item x to the least-loaded `(load . items)` group (first on ties), rebuilding the group list.
# local
def xat_sl_add_min(gs, x):
    lo = xat_sl_min_load(gs, head(head(gs)))
    return xat_sl_add_at(gs, x, lo, None)

# Return the smallest group load.
# local
def xat_sl_min_load(gs, m):
    if (gs is None):
        return m
    else:
        return xat_sl_min_load(tail(gs), xat_sl_min(m, head(head(gs))))

# Put x into the first group whose load equals lo.
# local
def xat_sl_add_at(gs, x, lo, acc):
    g = head(gs)
    if al_num_eq(head(g), lo):
        return xat_rev_prepend(acc, cons(cons(al_wrap((lo + head(tail(x)))), cons(x, tail(g))), tail(gs)))
    else:
        return xat_sl_add_at(tail(gs), x, lo, cons(g, acc))

# Pack size-sorted items greedily into the least-loaded group.
# local
def xat_sl_pack(items, gs):
    if (items is None):
        return gs
    else:
        return xat_sl_pack(tail(items), xat_sl_add_min(gs, head(items)))

# Pure worker: facts for one packed group as `(idx . facts)` pairs.
# local
def xat_sl_group_facts(g):
    return xat_sl_group_facts_loop(tail(g), None)

# Accumulate `(idx . facts)` for each `(idx size . src)` item of a group.
# local
def xat_sl_group_facts_loop(items, acc):
    if (items is None):
        return acc
    else:
        x = head(items)
        return xat_sl_group_facts_loop(tail(items), cons(cons(head(x), xat_sl_file_facts(tail(tail(x)))), acc))

# Index every `(idx . facts)` pair of every group result into one map.
# local
def xat_sl_index_facts(rs, i, m):
    if (i >= al_len(rs)):
        return m
    else:
        return xat_sl_index_facts(rs, al_wrap((i + 1)), xat_sl_index_pairs(al_vec_ref(rs, i), m))

# Insert a group's `(idx . facts)` pairs into the index map.
# local
def xat_sl_index_pairs(ps, m):
    if (ps is None):
        return m
    else:
        return xat_sl_index_pairs(tail(ps), map_put(m, head(head(ps)), tail(head(ps))))

# Rebuild the facts list in source order from the index map.
# local
def xat_sl_facts_in_order(m, i, acc):
    if (i < 0):
        return acc
    else:
        return xat_sl_facts_in_order(m, al_wrap((i - 1)), cons(m.get(i), acc))

# Compute per-file facts in parallel: files are packed largest first into 32 byte-balanced groups (pmap-vec splits
# its input into contiguous chunks, so one group per chunk keeps the critical path near the largest file).
# local
def xat_sl_facts_par(srcs):
    n = xat_list_len(srcs)
    gs = xat_sl_pack(xat_sl_by_size(srcs, 0, None), xat_sl_rep_list(cons(0, None), 32, None))
    rs = pmap_vec(xat_sl_group_facts, vec(*gs))
    return xat_sl_facts_in_order(xat_sl_index_facts(rs, 0, {}), al_wrap((n - 1)), None)

# Build a list of k copies of x.
# local
def xat_sl_rep_list(x, k, acc):
    if (k <= 0):
        return acc
    else:
        return xat_sl_rep_list(x, al_wrap((k - 1)), cons(x, acc))

# Collect the set of paths that own at least one `(funcs ...)` entry.
# local
def xat_sl_fn_paths(es, m):
    if (es is None):
        return m
    else:
        return xat_sl_fn_paths(tail(es), map_put(m, head(es)[3], True))

# Pure size-lint core over ratchet text and `(path . text)` sources: returns the final state map whose "errs" holds
# every violation in order (empty when the tree conforms), or a ratchet schema error string.
def xat_sl_check(rtxt, srcs):
    st0 = xat_sl_parse_ratchet(rtxt)
    if stringp(st0):
        return st0
    else:
        st = map_put(map_put(map_put(st0, "errs", None), "floc", {}), "fspan", {})
        st_2 = map_put(map_put(map_put(st, "waivers", 0), "nfiles", 0), "ndefs", 0)
        st_3 = map_put(st_2, "fnpaths", xat_sl_fn_paths(st_2.get("fnorder"), {}))
        st_4 = xat_sl_check_files(st_3, xat_sl_facts_par(srcs))
        st_5 = xat_sl_final_files(st_4, st_4.get("forder"))
        st_6 = xat_sl_final_funcs(st_5, st_5.get("fnorder"))
        st_7 = (
            xat_sl_err(st_6, (str(st_6.get("waivers")) + " `;; lint:allow-long-fn` waivers exceed (max-waivers " + str(st_6.get("max-waivers")) + ") in tools/size_ratchet.sexp"))
            if (st_6.get("waivers") > st_6.get("max-waivers"))
            else st_6
        )
        return map_put(st_7, "errs", reverse(st_7.get("errs")))

# Return the violation list of a lint result (a schema error string becomes a one-element list).
def xat_sl_errs(res):
    if stringp(res):
        return [res]
    else:
        return res.get("errs")

# Take at most k leading elements of a list.
# local
def xat_sl_take(xs, k, acc):
    if ((xs is None) or (k <= 0)):
        return reverse(acc)
    else:
        return xat_sl_take(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))

# Report whether a path names a generated compiler source exempt from the size policy.
# local
def xat_sl_generated_p(p):
    return (
        True
        if al_equal(p, "src/xa_compiler_all.aln")
        else xat_startswith(p, "src/xa_air_rt_x64_tmpl_")
    )

# Split entries into `prefix/name` `.aln` files (minus generated ones) and visible subdirectories that are not symlinks.
# local
# !caps: !fs-ro
def xat_sl_ls(dir, prefix, ents, files, dirs):
    if (ents is None):
        return (files, dirs)
    else:
        e = head(ents)
        st = (None if al_truthy(xat_startswith(e, ".")) else sys_stat(xat_path_join(dir, e)))
        if (st is None):
            return xat_sl_ls(dir, prefix, tail(ents), files, dirs)
        elif al_truthy(nth(3, st)):
            return xat_sl_ls(dir, prefix, tail(ents), files, (cons(e, dirs) if al_truthy(nth(3, sys_lstat(xat_path_join(dir, e)))) else dirs))
        elif (al_truthy(xat_endswith(e, ".aln")) and (not al_truthy(xat_sl_generated_p((prefix + e))))):
            return xat_sl_ls(dir, prefix, tail(ents), cons((prefix + e), files), dirs)
        else:
            return xat_sl_ls(dir, prefix, tail(ents), files, dirs)

# Prefix each name with `pfx`.
# local
def xat_sl_prefix_all(pfx, names, acc):
    if (names is None):
        return acc
    else:
        return xat_sl_prefix_all(pfx, tail(names), cons((pfx + head(names)), acc))

# Collect `.aln` files of each pending repo-relative directory, recursing into every subdirectory when deep.
# local
# !caps: !fs-ro
def xat_sl_walk(root, pend, deep, acc):
    abs_2 = ("" if (pend is None) else xat_path_join(root, head(pend)))
    if (pend is None):
        return acc
    elif (not al_truthy(xat_stat_exists(abs_2))):
        return xat_sl_walk(root, tail(pend), deep, acc)
    else:
        fs, ds = xat_sl_ls(abs_2, (head(pend) + "/"), sys_readdir(abs_2), None, None)
        return xat_sl_walk(root, xat_append_list(
            (xat_sl_prefix_all((head(pend) + "/"), ds, None) if al_truthy(deep) else None),
            tail(pend)
        ), deep, xat_append_list(fs, acc))

# Discover every policy-scoped hand-written `.aln` file (src/*.aln, tools/** and lib/** at any depth), sorted.
# !caps: !fs-ro
def xat_sl_discover(root):
    return xat_sort_strs(
        xat_append_list(
            xat_sl_walk(root, ["src"], None, None),
            xat_sl_walk(root, ["tools", "lib"], True, None)
        )
    )

# Read each repo-relative path into a `(path . text)` pair, preserving order.
# local
# !caps: !fs-ro
def xat_sl_read_all(root, rels, acc):
    if (rels is None):
        return reverse(acc)
    else:
        return xat_sl_read_all(root, tail(rels), cons(cons(head(rels), read_file(xat_path_join(root, head(rels)))), acc))

# Phase 0 size ratchet lint (docs/REFACTORING-PLAN.md sections 2.1 and 2.2): nil when every policy-scoped file and
# definition conforms to tools/size_ratchet.sexp, else a summary; a missing ratchet fails closed if a Makefile exists.
# !caps: !fs-ro
def xat_phase0_size_lint(root):
    rp = xat_path_join(root, "tools/size_ratchet.sexp")
    if (not al_truthy(xat_stat_exists(rp))):
        if al_truthy(xat_stat_exists(xat_path_join(root, "Makefile"))):
            return (rp + " is missing from a checkout (fail closed)")
        else:
            return None
    else:
        errs = xat_sl_errs(xat_sl_check(read_file(rp), xat_sl_read_all(root, xat_sl_discover(root), None)))
        if (errs is None):
            return None
        else:
            return (str(xat_list_len(errs)) + " violation(s): " + string_join(xat_sl_take(errs, 8, None), "; ") + ("; ..." if (xat_list_len(errs) > 8) else ""))

# Strip an optional `src/` prefix and `.aln` suffix from a module path, yielding its bare `xa_*` stem.
# local
def xat_ms_stem(p):
    a = (al_sub(p, 4, al_len(p)) if al_truthy(xat_startswith(p, "src/")) else p)
    if al_truthy(xat_endswith(a, ".aln")):
        return al_sub(a, 0, al_wrap((al_len(a) - 4)))
    else:
        return a

# Map module paths to stems, adding an `xa_` prefix to bare Makefile names.
# local
def xat_ms_stems(ps, pfx, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xat_ms_stems(tail(ps), pfx, (acc if al_equal(head(ps), "") else cons((pfx + xat_ms_stem(head(ps))), acc)))

# Return the index of the first ASCII whitespace byte (space, tab, LF, VT, FF, CR) in s[i, n), or n.
# local
def xat_ms_word_end(s, i, n):
    if ((i >= n) or al_num_eq(al_at(s, i), 32) or ((al_at(s, i) >= 9) and (al_at(s, i) <= 13))):
        return i
    else:
        return xat_ms_word_end(s, al_wrap((i + 1)), n)

# Split s[i, n) on runs of ASCII whitespace into non-empty words.
# local
def xat_ms_words(s, i, n, acc):
    e = xat_ms_word_end(s, i, n)
    if (i >= n):
        return reverse(acc)
    elif al_num_eq(e, i):
        return xat_ms_words(s, al_wrap((i + 1)), n, acc)
    else:
        return xat_ms_words(s, e, n, cons(al_sub(s, i, e), acc))

# Extract the ordered `COMPILER_MODULES` stems from the Makefile's single-line `$(addprefix src/xa_,...)`, or nil.
# local
def xat_ms_makefile_mods(txt):
    pat = "\nCOMPILER_MODULES := $(addprefix src/xa_,"
    p = string_find(txt, pat, 0)
    if (p < 0):
        return None
    else:
        st = al_wrap((p + al_len(pat)))
        en = bytes_find_byte(txt, st, 41)
        nl = bytes_find_byte(txt, st, 10)
        if ((en < 0) or ((nl >= 0) and (nl < en))):
            return None
        else:
            return xat_ms_stems(xat_ms_words(txt, st, en, None), "xa_", None)

# Return the module stems of the first top-level definition named name among a text's scanned defs, or nil.
# local
def xat_ms_def_mods_in(txt, defs, name):
    if (defs is None):
        return None
    elif (not (al_equal(head(defs)[0], "top") and al_equal(head(defs)[1], name))):
        return xat_ms_def_mods_in(txt, tail(defs), name)
    else:
        r = xa_std_parse_lisp_try(al_sub(txt, head(defs)[2], head(defs)[3]))
        if al_eq(r[0], sym("ok")):
            return xat_ms_stems(reverse(xat_collect_strs(head(r[1]), None)), "", None)
        else:
            return None

# Return the ordered module stems listed by the top-level `(def name ...)` in a source text (any line, head case or
# spacing, via the size lint's scanner), or nil when absent.
# local
def xat_ms_def_mods(txt, name):
    defs, err = xat_sl_scan_defs(txt)
    if (err is None):
        return xat_ms_def_mods_in(txt, defs, name)
    else:
        return None

# Describe the first ordered difference between two module lists, or nil when equal.
# local
def xat_ms_diff(a, b, k):
    if ((a is None) and (b is None)):
        return None
    elif (a is None):
        return ("extra module " + head(b) + " at position " + str(k))
    elif (b is None):
        return ("missing module " + head(a) + " at position " + str(k))
    elif al_equal(head(a), head(b)):
        return xat_ms_diff(tail(a), tail(b), al_wrap((k + 1)))
    else:
        return ("position " + str(k) + ": Makefile has " + head(a) + " but found " + head(b))

# Check each `(rel-path . def-name)` list source against the Makefile order, returning the first mismatch.
# local
# !caps: !fs-ro
def xat_ms_check_all(root, want, srcs):
    if (srcs is None):
        return None
    else:
        rel = head(head(srcs))
        p = xat_path_join(root, rel)
        got = (xat_ms_def_mods(read_file(p), tail(head(srcs))) if al_truthy(xat_stat_exists(p)) else None)
        d = ("list not found" if (got is None) else xat_ms_diff(want, got, 0))
        if (d is None):
            return xat_ms_check_all(root, want, tail(srcs))
        else:
            return (rel + " (" + tail(head(srcs)) + "): " + d)

# Extract the substring of `txt` for `(routine "<rname>" ...` up to the next `(routine "` or EOF.
# local
def xat_r2_routine_slice(txt, rname):
    needle = ("(routine \"" + (rname + "\""))
    s = string_find(txt, needle, 0)
    if (s < 0):
        return ""
    else:
        e = string_find(txt, "(routine \"", al_wrap((s + al_len(needle))))
        if (e < 0):
            return al_sub(txt, s, al_len(txt))
        else:
            return al_sub(txt, s, e)

# Parse a non-negative decimal integer starting at index `i` in `s`, returning `(val . next-i)` or `nil`.
# local
def xat_r2_parse_nat(s, i, acc, any):
    if (i >= al_len(s)):
        if al_truthy(any):
            return cons(acc, i)
        else:
            return None
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xat_r2_parse_nat(s, al_wrap((i + 1)), al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))), True)
        elif al_truthy(any):
            return cons(acc, i)
        else:
            return None

# Scan all `(+ tc <N>)` raw offsets in `txt` and fail if any 8-byte access overlaps TC+73728..73759.
# local
def xat_r2_scan_raw_tc_offs(rel, txt, pos):
    hit = string_find(txt, "(+ tc ", pos)
    if (hit < 0):
        return None
    else:
        p0 = al_wrap((hit + 6))
        pr = xat_r2_parse_nat(txt, p0, 0, None)
        if ((not (pr is None)) and (head(pr) >= 73721) and (head(pr) <= 73759)):
            return (rel + ": raw (+ tc " + (str(head(pr)) + ") overlaps TC+73728..73759 (ext-bytes slots)"))
        else:
            return xat_r2_scan_raw_tc_offs(rel, txt, p0)

# Check one file for stale pre-R2 bitmasks and (optionally) forbidden raw `(+ tc N)` overlaps.
# local
# !caps: !fs-ro
def xat_r2_kind64_check_file(root, rel, chk_tc):
    p = xat_path_join(root, rel)
    txt = (read_file(p) if al_truthy(xat_stat_exists(p)) else "")
    if al_num_eq(al_len(txt), 0):
        return None
    elif al_truthy(xat_contains(txt, "38305832")):
        return (rel + ": stale one-slot bitmask 38305832 (missing kind 64 -> 38306088)")
    elif al_truthy(xat_contains(txt, "577282104")):
        return (rel + ": stale ptr-bearing bitmask 577282104 (missing kind 64 -> 577282360)")
    elif al_truthy(xat_contains(txt, "577282106")):
        return (rel + ": stale freeze bitmask 577282106 (missing kind 64 -> 577282362)")
    elif al_truthy(chk_tc):
        return xat_r2_scan_raw_tc_offs(rel, txt, 0)
    else:
        return None

# Verify each `(rel rname token)` entry contains `token` inside that specific routine's body.
# local
# !caps: !fs-ro
def xat_r2_check_routines(root, specs):
    if (specs is None):
        return None
    else:
        sp = head(specs)
        rel = nth(0, sp)
        rname = nth(1, sp)
        tok = nth(2, sp)
        p = xat_path_join(root, rel)
        txt = (read_file(p) if al_truthy(xat_stat_exists(p)) else "")
        if al_num_eq(al_len(txt), 0):
            return xat_r2_check_routines(root, tail(specs))
        else:
            body = xat_r2_routine_slice(txt, rname)
            if al_num_eq(al_len(body), 0):
                return (rel + ": missing expected R2 scanner routine " + rname)
            elif (not al_truthy(xat_contains(body, tok))):
                return (rel + ": routine " + (rname + (" missing kind-64 marker " + tok)))
            else:
                return xat_r2_check_routines(root, tail(specs))

# Scan the R2 kind-64 inventory files and return the first violation, or nil.
# local
# !caps: !fs-ro
def xat_r2_kind64_loop(root, files, chk_tc):
    if (files is None):
        return None
    else:
        e = xat_r2_kind64_check_file(root, head(files), chk_tc)
        if (e is None):
            return xat_r2_kind64_loop(root, tail(files), chk_tc)
        else:
            return e

# Verify TC+73728..73759 named slots exist in src/xa_air.aln and no other TC slot or raw (+ tc N) overlaps them.
# local
# !caps: !fs-ro
def xat_r2_tc_overlap_check(root):
    air_p = xat_path_join(root, "src/xa_air.aln")
    air_s = (read_file(air_p) if al_truthy(xat_stat_exists(air_p)) else "")
    if al_num_eq(al_len(air_s), 0):
        return None
    elif (not (al_truthy(xat_contains(air_s, "\"ext-bytes-owner-id\"")) and
        al_truthy(xat_contains(air_s, "(73728 nil)")) and
        al_truthy(xat_contains(air_s, "\"ext-bytes-tab-ptr\"")) and
        al_truthy(xat_contains(air_s, "(73736 nil)")) and
        al_truthy(xat_contains(air_s, "\"ext-bytes-tab-cap\"")) and
        al_truthy(xat_contains(air_s, "(73744 nil)")) and
        al_truthy(xat_contains(air_s, "\"ext-bytes-live-cnt\"")) and
        al_truthy(xat_contains(air_s, "(73752 nil)")))):
        return "src/xa_air.aln: missing ext-bytes TC+73728..73759 named slot definitions"
    else:
        return xat_r2_kind64_loop(root, [
            "src/xa_acr_runtime_core.aln",
            "src/xa_acr_runtime.aln",
            "src/xa_acr_par.aln",
            "src/xa_air_rt_core.aln",
            "src/xa_air_rt_w1_sys_gc.aln",
            "src/xa_air_rt_w1_sys_gc_b.aln",
            "src/xa_air_rt_w2_par.aln",
            "src/xa_air_rt_w2_par_lock.aln",
            "src/xa_air_rt_w2_par_pool.aln",
            "src/xa_air_rt_w2_par_tcp.aln",
            "src/xa_air_rt_w2_sb.aln",
            "src/xa_air_rt_w2_sb_iso.aln",
            "src/xa_air_rt_w1_data_hamt_a.aln",
            "src/xa_air_rt_w1_data_poly.aln"
        ], True)

# Combined Phase 0 R2 lint returning nil on success or an error message.
# !caps: !fs-ro
def xat_phase0_r2_lint(root):
    rerr = xat_r2_check_routines(root, [
        ["src/xa_air_rt_core.aln", "rt_gc_scan_obj", "38306088"],
        ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_2gen", "(== sub 64)"],
        ["src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_evac_slots", "(== sub 64)"],
        ["src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_remset_ptr_obj_p", "(== sub 64)"],
        ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_minor", "(== sub 64)"],
        ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_freeze_copy_nolock", "577282362"],
        ["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_fwd_obj", "38306088"],
        ["src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_fields", "(== sub 64)"],
        ["src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_reloc_range", "(== sub 64)"],
        ["src/xa_air_rt_w2_sb_iso.aln", "rt_w2s_jev_rec", "(== sub 64)"],
        ["src/xa_air_rt_w2_sb.aln", "rt_w2s_iso_enc_val", "(== sub 64)"],
        ["src/xa_air_rt_w1_data_siv.aln", "rt_ext_bytes_prescan_no_host_chk", "(== sub 64)"]
    ])
    if (rerr is None):
        return xat_r2_tc_overlap_check(root)
    else:
        return rerr

# True when non-comment line txt[pos..end) contains a bare (non-`$(...)`/`${...}`) occurrence of `var-name`.
# Only lines whose first non-whitespace byte is `#` are treated as comments, so mid-line `\#$(eval ...)` is scanned.
# local
def xat_ms_line_assigns_var_p(txt, var_name, pos, end):
    i = xat_ms_skip_hws(txt, pos, end)
    if ((i >= end) or al_num_eq(al_at(txt, i), 35)):
        return None
    else:
        line = al_sub(txt, i, end)
        return xat_ms_line_bare_var_p(line, var_name, al_len(var_name), 0, al_len(line))

# Count consecutive backslashes immediately before index `j` in `txt` (for Make `\` line-continuation detection).
# local
def xat_ms_trailing_bs(txt, j, acc):
    if ((j >= 0) and al_num_eq(al_at(txt, j), 92)):
        return xat_ms_trailing_bs(txt, al_wrap((j - 1)), al_wrap((acc + 1)))
    else:
        return acc

# True when the line immediately preceding newline index `p` in `padded` ends with an odd count of backslashes.
# local
def xat_ms_prev_line_continued_p(padded, p):
    if (p <= 0):
        return None
    else:
        j0 = al_wrap((p - 1))
        j = (al_wrap((j0 - 1)) if ((j0 >= 0) and al_num_eq(al_at(padded, j0), 13)) else j0)
        return al_bool(al_num_eq((xat_ms_trailing_bs(padded, j, 0) & 1), 1))

# Scan `line` from `i` for a whole-word occurrence of `var-name` not immediately preceded by `$(` or `${`.
# local
def xat_ms_line_bare_var_p(line, var_name, vlen, i, n):
    hit = string_find(line, var_name, i)
    if (hit < 0):
        return None
    else:
        after = al_wrap((hit + vlen))
        prev_ok = (
            al_bool(al_num_eq(hit, 0)) or
            al_bool((not al_truthy(xat_ms_ident_byte_p(al_at(line, al_wrap((hit - 1)))))))
        )
        next_ok = (al_bool((after >= n)) or al_bool((not al_truthy(xat_ms_ident_byte_p(al_at(line, after))))))
        is_ref = (
            al_bool((hit >= 2)) and
            (
                al_bool(al_num_eq(al_at(line, al_wrap((hit - 2))), 36)) and
                (
                    al_bool(al_num_eq(al_at(line, al_wrap((hit - 1))), 40)) or
                    al_bool(al_num_eq(al_at(line, al_wrap((hit - 1))), 123))
                )
            )
        )
        if (al_truthy(prev_ok) and al_truthy(next_ok) and (not al_truthy(is_ref))):
            return True
        else:
            return xat_ms_line_bare_var_p(line, var_name, vlen, al_wrap((hit + 1)), n)

# True when byte `c` is an ASCII identifier character (`A-Z`, `a-z`, `0-9`, `_`).
# local
def xat_ms_ident_byte_p(c):
    return (
        (al_bool((c >= 65)) and al_bool((c <= 90))) or
        (
            (al_bool((c >= 97)) and al_bool((c <= 122))) or
            ((al_bool((c >= 48)) and al_bool((c <= 57))) or al_bool(al_num_eq(c, 95)))
        )
    )

# Count non-comment Makefile lines containing a bare (non-`$(...)`) occurrence of `var-name` (catches `override`, `!=`, `+=`, `\#$(eval ...)`, etc.).
# local
def xat_ms_count_var_assigns(txt, var_name, pos, n, acc):
    if (pos >= n):
        return acc
    else:
        nl = bytes_find_byte(txt, pos, 10)
        end = (n if (nl < 0) else nl)
        hit = xat_ms_line_assigns_var_p(txt, var_name, pos, end)
        return xat_ms_count_var_assigns(txt, var_name, al_wrap((end + 1)), n, (al_wrap((acc + 1)) if al_truthy(hit) else acc))

# Skip leading spaces and tabs in txt[i..end).
# local
def xat_ms_skip_hws(txt, i, end):
    if ((i < end) and (al_num_eq(al_at(txt, i), 32) or al_num_eq(al_at(txt, i), 9))):
        return xat_ms_skip_hws(txt, al_wrap((i + 1)), end)
    else:
        return i

# Extract the ordered `COMPILER_SELFTEST_MODULES` relative paths from the Makefile's unique single-line
# `$(addprefix tests/compiler/selftest/xa_,...)`, or nil on missing/duplicate/continued/malformed assignments.
# local
def xat_ms_makefile_selftest_mods(txt):
    if (not al_num_eq(xat_ms_count_var_assigns(txt, "COMPILER_SELFTEST_MODULES", 0, al_len(txt), 0), 1)):
        return None
    else:
        padded = ("\n" + txt)
        pat = "\nCOMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,"
        p = string_find(padded, pat, 0)
        if ((p < 0) or al_truthy(xat_ms_prev_line_continued_p(padded, p))):
            return None
        else:
            st = al_wrap((p + al_len(pat)))
            en = bytes_find_byte(padded, st, 41)
            nl = bytes_find_byte(padded, st, 10)
            raw_end = (al_len(padded) if (nl < 0) else nl)
            line_end = (
                al_wrap((raw_end - 1))
                if ((nl >= 0) and (raw_end > st) and al_num_eq(al_at(padded, al_wrap((raw_end - 1))), 13))
                else raw_end
            )
            trail = (line_end if (en < 0) else xat_ms_skip_hws(padded, al_wrap((en + 1)), line_end))
            if ((en < 0) or
                (en >= line_end) or
                ((trail < line_end) and (not al_num_eq(al_at(padded, trail), 35)))):
                return None
            else:
                return xat_ms_prefix_words(xat_ms_words(padded, st, en, None), "tests/compiler/selftest/xa_", None)

# Prepend prefix to each word in xs, returning the resulting list in order.
# local
def xat_ms_prefix_words(xs, pfx, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xat_ms_prefix_words(tail(xs), pfx, cons((pfx + head(xs)), acc))

# Keep only strings in xs that begin with prefix pfx, preserving order.
# local
def xat_ms_filter_prefix(xs, pfx, acc):
    if (xs is None):
        return reverse(acc)
    else:
        s = head(xs)
        return xat_ms_filter_prefix(tail(xs), pfx, (cons(s, acc) if al_truthy(xat_startswith(s, pfx)) else acc))

# Extract ordered selftest module paths from the first definition matching scope and name in defs, or nil.
# local
def xat_ms_selftest_mods_in(txt, defs, scope, name):
    if (defs is None):
        return None
    elif (not (al_equal(head(defs)[0], scope) and al_equal(head(defs)[1], name))):
        return xat_ms_selftest_mods_in(txt, tail(defs), scope, name)
    else:
        r = xa_std_parse_lisp_try(al_sub(txt, head(defs)[2], head(defs)[3]))
        if al_eq(r[0], sym("ok")):
            return xat_ms_filter_prefix(reverse(xat_collect_strs(head(r[1]), None)), "tests/compiler/selftest/", None)
        else:
            return None

# Return ordered selftest module paths from `(def name ...)` at `scope` in source text `txt`, or nil.
# local
def xat_ms_def_selftest_mods(txt, scope, name):
    defs, err = xat_sl_scan_defs(txt)
    if (err is None):
        return xat_ms_selftest_mods_in(txt, defs, scope, name)
    else:
        return None

# Verify every selftest module path in `paths` exists on disk under `root`, returning the first missing error or nil.
# local
# !caps: !fs-ro
def xat_ms_selftest_check_files(root, paths):
    if (paths is None):
        return None
    elif (not al_truthy(xat_stat_exists(xat_path_join(root, head(paths))))):
        return ("COMPILER_SELFTEST_MODULES: missing file " + head(paths))
    else:
        return xat_ms_selftest_check_files(root, tail(paths))

# Check each `(rel-path scope def-name)` selftest list against Makefile order, returning the first mismatch.
# local
# !caps: !fs-ro
def xat_ms_selftest_check_all(root, want, srcs):
    if (srcs is None):
        return None
    else:
        sp = head(srcs)
        rel = nth(0, sp)
        scope = nth(1, sp)
        dname = nth(2, sp)
        p = xat_path_join(root, rel)
        got = (
            xat_ms_def_selftest_mods(read_file(p), scope, dname)
            if al_truthy(xat_stat_exists(p))
            else None
        )
        d = ("list not found" if (got is None) else xat_ms_diff(want, got, 0))
        if (d is None):
            return xat_ms_selftest_check_all(root, want, tail(srcs))
        else:
            return (rel + " (" + dname + "): " + d)

# Verify Makefile COMPILER_SELFTEST_MODULES exists on disk and matches all hardcoded copies in exact order.
# local
# !caps: !fs-ro
def xat_phase0_selftest_modlist_sync(root, mk_txt):
    want = xat_ms_makefile_selftest_mods(mk_txt)
    if (want is None):
        return "Makefile: single-line COMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,...) not found"
    else:
        f_err = xat_ms_selftest_check_files(root, want)
        if (not (f_err is None)):
            return f_err
        else:
            return xat_ms_selftest_check_all(root, want, [
                ["lib/testkit.aln", "(mod \"testkit\")", "selftest-inputs"],
                ["tools/xa_run_tests.aln", "top", "xrt-compiler-selftest-modules"],
                ["tools/self_test/xa_st_phases18plus.aln", "top", "xat-rg-selftest-modules"]
            ])

# Phase 0 module-list parity (docs/REFACTORING-PLAN.md section 3.1): Makefile COMPILER_MODULES and
# COMPILER_SELFTEST_MODULES must equal, in order, every hardcoded copy; fails closed if Makefile is absent.
# !caps: !fs-ro
def xat_phase0_modlist_sync(root):
    mk = xat_path_join(root, "Makefile")
    if (not al_truthy(xat_stat_exists(mk))):
        return "Makefile: missing (cannot verify COMPILER_MODULES and COMPILER_SELFTEST_MODULES)"
    else:
        mk_txt = read_file(mk)
        want = xat_ms_makefile_mods(mk_txt)
        self = (None if (want is None) else xat_ms_diff(want, xat_compiler_modules(), 0))
        if (want is None):
            return "Makefile: single-line COMPILER_MODULES := $(addprefix src/xa_,...) not found"
        elif (not (self is None)):
            return ("tools/xa_self_test.aln (xat-compiler-modules): " + self)
        else:
            c_err = xat_ms_check_all(root, want, [
                cons("tools/xa_cli.aln", "xac-compiler-modules"),
                cons("tools/xa_run_tests.aln", "xrt-compiler-modules"),
                cons("tests/run_air_m5b_selftest.aln", "compiler-module-paths"),
                cons("tests/run_alien_s_num_selftest.aln", "compiler-modules")
            ])
            if (not (c_err is None)):
                return c_err
            else:
                return xat_phase0_selftest_modlist_sync(root, mk_txt)

# Wave-T18 Stage-0 source guard: compiler modules may not use record or type patterns, the four optional binding
# forms, `pack-dyn` or a borrow type (exact symbols, so `&rest` / `&open` never trip it). Returns nil or a message.
# !caps: !fs-ro
def xat_phase0_t18_selfcheck(root):
    if (not al_truthy(xat_stat_exists(xat_path_join(root, "Makefile")))):
        return None
    else:
        return xat_t18_mods_loop(root, xat_compiler_modules())

# Scans each compiler module in turn for a Wave-T18 form.
# local
# !caps: !fs-ro
def xat_t18_mods_loop(root, mods):
    if (mods is None):
        return None
    else:
        rel = ("src/" + head(mods) + ".aln")
        hit = xat_t18_scan(xa_std_parse_lisp(read_file(xat_path_join(root, rel))), 0)
        if (hit is None):
            return xat_t18_mods_loop(root, tail(mods))
        else:
            return (rel + ": " + hit)

# True for a symbol spelling one of the Wave-T18 forms or borrow types a compiler module may not use.
# local
def xat_t18_bad_sym_p(s: str) -> bool:
    return xat_member_str_p(s, [
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "pack-dyn",
        "&vec",
        "&map",
        "&record",
        "&strbuf",
        "&i64-vec",
        "&f64-vec",
        "&f32-vec",
        "&i32-vec",
        "&u8-vec"
    ])

# True when `s` is `equal` to an element of `xs`.
# local
def xat_member_str_p(s: str, xs: list[str]) -> bool:
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xat_member_str_p(s, tail(xs))

# Lowercased head name of a list form, or "".
# local
def xat_t18_head(x):
    if (pairp(x) and symbolp(head(x)) and (not (head(x) is None))):
        return string_downcase(str(head(x)))
    else:
        return ""

# True when a `match` clause list holds a record or type pattern at any depth of a clause pattern.
# local
def xat_t18_cls_rich_p(cls):
    if (pairp(cls) is None):
        return None
    elif (pairp(head(cls)) and al_truthy(xat_t18_pat_rich_p([head(head(cls))]))):
        return True
    else:
        return xat_t18_cls_rich_p(tail(cls))

# Explicit-stack scan of patterns for a `record` or `:` head (quoted data skipped).
# local
def xat_t18_pat_rich_p(stk):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xat_t18_pat_rich_p(tail(stk))
    elif al_truthy(xat_member_str_p(xat_t18_head(head(stk)), ["record", ":"])):
        return True
    elif al_truthy(xat_member_str_p(xat_t18_head(head(stk)), ["quote", "__xa_vec_lit"])):
        return xat_t18_pat_rich_p(tail(stk))
    else:
        return xat_t18_pat_rich_p(xat_t18_push(tail(head(stk)), tail(stk)))

# Pushes the elements of a (possibly dotted) list.
# local
def xat_t18_push(xs, stk):
    if pairp(xs):
        return xat_t18_push(tail(xs), cons(head(xs), stk))
    elif (xs is None):
        return stk
    else:
        return cons(xs, stk)

# Explicit-stack scan of forms: a banned symbol anywhere outside quoted data, or a rich `match` clause pattern.
# local
def xat_t18_scan(stk, n):
    if (stk is None):
        return None
    elif symbolp(head(stk)):
        if ((not (head(stk) is None)) and al_truthy(xat_t18_bad_sym_p(string_downcase(str(head(stk)))))):
            return ("Wave-T18 form " + str(head(stk)) + " is not allowed in a Stage-0 compiler module")
        else:
            return xat_t18_scan(tail(stk), n)
    elif (pairp(head(stk)) is None):
        return xat_t18_scan(tail(stk), n)
    elif al_truthy(xat_member_str_p(xat_t18_head(head(stk)), ["quote", "__xa_vec_lit"])):
        return xat_t18_scan(tail(stk), n)
    elif (al_equal(xat_t18_head(head(stk)), "match") and
        pairp(tail(head(stk))) and
        al_truthy(xat_t18_cls_rich_p(tail(tail(head(stk)))))):
        return "a record or type pattern is not allowed in a Stage-0 compiler module"
    else:
        return xat_t18_scan(xat_t18_push(head(stk), tail(stk)), (n + 1))

# Build size-ratchet text with the fixed caps, a waiver budget, and raw `(files ...)` / `(funcs ...)` entry text.
# local
def xat_sl_rt(maxw, files, funcs):
    return ("(size-ratchet\n  (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))\n  (max-waivers " + str(maxw) + ")\n  (files" + files + ")\n  (funcs" + funcs + "))\n")

# Repeat a string k times.
# local
def xat_sl_rep(s, k, acc):
    if (k <= 0):
        return string_join(acc, "")
    else:
        return xat_sl_rep(s, al_wrap((k - 1)), cons(s, acc))

# Build an n-line (n >= 2) `(head name () ...)` definition ending in a newline, as a lint fixture.
# local
def xat_sl_fake_fn(head_2, name, n):
    return ("(" + head_2 + " " + name + " ()\n" + xat_sl_rep("  1\n", al_wrap((n - 2)), None) + "  0)\n")

# Report whether any string in xs contains needle.
# local
def xat_sl_any_has(xs, needle):
    if (xs is None):
        return None
    elif al_truthy(xat_contains(head(xs), needle)):
        return True
    else:
        return xat_sl_any_has(tail(xs), needle)

# Run one lint fixture: a nil needle demands zero violations, otherwise some violation must contain needle.
# local
def xat_sl_expect(label, rtxt, srcs, needle):
    errs = xat_sl_errs(xat_sl_check(rtxt, srcs))
    if (needle is None):
        if (errs is None):
            return None
        else:
            return (label + ": unexpected violation: " + head(errs))
    elif al_truthy(xat_sl_any_has(errs, needle)):
        return None
    else:
        return (label + ": expected a violation containing '" + needle + "', got " + ("none" if (errs is None) else head(errs)))

# Ratchet schema fixtures: modified caps, unknown forms, duplicates, non-canonical paths, bad limits and scopes.
# local
def xat_sl_selfcheck_schema():
    ok = [cons("src/a.aln", "(def a () 1)\n")]
    caps = "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))"
    return xat_first_err(
        [
            xat_sl_expect("schema-clean", xat_sl_rt(0, "", ""), ok, None),
            xat_sl_expect("caps-modified", "(size-ratchet (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 200)) (max-waivers 0) (files) (funcs))", ok, "(caps ...) must stay"),
            xat_sl_expect("unknown-form", ("(size-ratchet " + caps + " (max-waivers 0) (files) (funcs) (extra 1))"), ok, "want exactly one"),
            xat_sl_expect("second-top-form", (xat_sl_rt(0, "", "") + "(files)"), ok, "want exactly one"),
            xat_sl_expect("bad-max-waivers", ("(size-ratchet " + caps + " (max-waivers -1) (files) (funcs))"), ok, "max-waivers <non-negative"),
            xat_sl_expect("unreadable", "(size-ratchet", ok, "unreadable"),
            xat_sl_expect("dup-file", xat_sl_rt(0, " (\"src/b.aln\" 3100) (\"src/b.aln\" 3200)", ""), ok, "duplicate (files"),
            xat_sl_expect("dup-func", xat_sl_rt(0, "", " (\"src/b.aln\" top \"f\" 170) (\"src/b.aln\" top \"f\" 180)"), ok, "duplicate (funcs"),
            xat_sl_expect("path-dot", xat_sl_rt(0, " (\"./src/b.aln\" 3100)", ""), ok, "bad (files"),
            xat_sl_expect("path-abs", xat_sl_rt(0, " (\"/src/b.aln\" 3100)", ""), ok, "bad (files"),
            xat_sl_expect("path-dslash", xat_sl_rt(0, " (\"src//b.aln\" 3100)", ""), ok, "bad (files"),
            xat_sl_expect("path-dotdot", xat_sl_rt(0, " (\"src/../b.aln\" 3100)", ""), ok, "bad (files"),
            xat_sl_expect("path-func", xat_sl_rt(0, "", " (\"tools/./x.aln\" top \"f\" 170)"), ok, "bad (funcs"),
            xat_sl_expect("limit-zero", xat_sl_rt(0, " (\"src/b.aln\" 0)", ""), ok, "bad (files"),
            xat_sl_expect("limit-neg", xat_sl_rt(0, "", " (\"src/b.aln\" top \"f\" -3)"), ok, "bad (funcs"),
            xat_sl_expect("limit-float", xat_sl_rt(0, " (\"src/b.aln\" 3100.5)", ""), ok, "bad (files"),
            xat_sl_expect("file-ceiling-at-cap", xat_sl_rt(0, " (\"src/b.aln\" 3000)", ""), ok, "-LOC cap; remove it"),
            xat_sl_expect("lib-ceiling-at-cap", xat_sl_rt(0, " (\"lib/b.aln\" 2000)", ""), ok, "2000-LOC cap; remove it"),
            xat_sl_expect("fn-ceiling-at-cap", xat_sl_rt(0, "", " (\"src/b.aln\" top \"f\" 150)"), ok, "fn cap; remove it"),
            xat_sl_expect("bad-scope", xat_sl_rt(0, "", " (\"src/b.aln\" (mod) \"f\" 170)"), ok, "bad (funcs"),
            xat_sl_expect("bad-scope-sym", xat_sl_rt(0, "", " (\"src/b.aln\" module \"f\" 170)"), ok, "bad (funcs"),
            xat_sl_expect("upper-name", xat_sl_rt(0, "", " (\"src/b.aln\" top \"F\" 170)"), ok, "bad (funcs"),
            xat_sl_expect("short-entry", xat_sl_rt(0, "", " (\"src/b.aln\" top 170)"), ok, "bad (funcs")
        ]
    )

# Cap, ceiling, stale, under-cap and waiver fixtures over synthetic sources.
# local
def xat_sl_selfcheck_caps():
    big = xat_sl_fake_fn("def", "xa-big", 155)
    one = [cons("src/a.aln", ("(def a () 1)\n" + big))]
    rt0 = xat_sl_rt(0, "", "")
    doc = ";; Declarative opcode table.\n"
    w_ok = (doc + ";; lint:allow-long-fn declarative opcode table\n" + big)
    return xat_first_err(
        [
            xat_sl_expect("new-long-fn", rt0, one, "\"xa-big\": 155 LOC exceeds the 150-LOC fn cap"),
            xat_sl_expect("fn-150-ok", rt0, [cons("src/a.aln", xat_sl_fake_fn("def-", "xa-ok", 150))], None),
            xat_sl_expect("fn-ratcheted", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165)"), one, None),
            xat_sl_expect("fn-over-ceiling", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 154)"), one, "ceiling 154"),
            xat_sl_expect("fn-under-cap", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"a\" 160)"), one, "now within the 150-LOC fn cap"),
            xat_sl_expect("fn-stale", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"gone\" 160)"), one, "definition not found"),
            xat_sl_expect("fn-wrong-scope", xat_sl_rt(0, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 165)"), one, "definition not found"),
            xat_sl_expect("file-stale", xat_sl_rt(0, " (\"src/gone.aln\" 3100)", ""), [cons("src/a.aln", "1\n")], "file not found"),
            xat_sl_expect("file-under-cap", xat_sl_rt(0, " (\"src/a.aln\" 3100)", ""), [cons("src/a.aln", "1\n")], "now within the 3000-LOC cap"),
            xat_sl_expect("lib-over-cap", rt0, [cons("lib/x.aln", xat_sl_rep("1\n", 2001, None))], "2001 LOC exceeds the 2000-LOC"),
            xat_sl_expect("lib-at-cap", rt0, [cons("lib/x.aln", xat_sl_rep("1\n", 2000, None))], None),
            xat_sl_expect("lib-ratcheted", xat_sl_rt(0, " (\"lib/x.aln\" 2100)", ""), [cons("lib/x.aln", xat_sl_rep("1\n", 2001, None))], None),
            xat_sl_expect("tools-over-cap", rt0, [cons("tools/x/y.aln", (xat_sl_rep("1\n", 3000, None) + "2"))], "3001 LOC exceeds"),
            xat_sl_expect("file-over-ceiling", xat_sl_rt(0, " (\"src/a.aln\" 3050)", ""), [cons("src/a.aln", xat_sl_rep("1\n", 3100, None))], "ceiling 3050"),
            xat_sl_expect("waiver-ok", xat_sl_rt(1, "", ""), [cons("src/a.aln", w_ok)], None),
            xat_sl_expect("waiver-budget", rt0, [cons("src/a.aln", w_ok)], "exceed (max-waivers 0)"),
            xat_sl_expect("waiver-blank-line", xat_sl_rt(1, "", ""), [cons("src/a.aln", (doc + ";; lint:allow-long-fn declarative table\n\n" + big))], "150-LOC fn cap"),
            xat_sl_expect("waiver-empty-reason", xat_sl_rt(1, "", ""), [cons("src/a.aln", (doc + ";; lint:allow-long-fn   \n" + big))], "non-empty reason"),
            xat_sl_expect("waiver-glued", xat_sl_rt(1, "", ""), [cons("src/a.aln", (";; lint:allow-long-fnx reason\n" + big))], "non-empty reason"),
            xat_sl_expect("waiver-and-entry", xat_sl_rt(1, "", " (\"src/a.aln\" top \"xa-big\" 165)"), [cons("src/a.aln", w_ok)], "must not also have")
        ]
    )

# Render scanned definitions as `scope name line span` strings for exact scanner assertions.
# local
def xat_sl_def_strs(s):
    defs, err = xat_sl_scan_defs(s)
    if (not (err is None)):
        return [("ERR " + err)]
    else:
        return xat_sl_def_strs_loop(xat_sl_spans(s, defs, 0, 0, None, None), None)

# Accumulate the rendering of each spanned definition in order.
# local
def xat_sl_def_strs_loop(ds, acc):
    if (ds is None):
        return reverse(acc)
    else:
        d = head(ds)
        return xat_sl_def_strs_loop(tail(ds), cons((d[0] + " " + d[1] + " " + str(d[2]) + " " + str(d[3])), acc))

# Compare a fixture's scanned definitions with the expected renderings.
# local
def xat_sl_expect_defs(label, s, want):
    got = xat_sl_def_strs(s)
    if al_equal(got, want):
        return None
    else:
        return (label + ": scanned " + format_sexp(got) + " want " + format_sexp(want))

# Reader-compatibility and scope fixtures: strings, comments, `|sym|`, mid-atom bars, `#(`, quote prefixes, macro
# templates, generic headers, and module / impl / module-impl nesting.
# local
def xat_sl_selfcheck_scan():
    big = xat_sl_fake_fn("def", "xa-big", 155)
    tricky = ("#!/usr/bin/env alien-run\n(def a () \"(def x) \\\" ) (\")\n; (def y (\n" + "(def b () '|odd ) \\| sym| x|y #(1 2 \")\") `(def w ,@(list 1)) ,@|p)|)\n" + "'(def q () 1)\n`(def r () 1)\n,(def u () 1)\n#((def v))\n\"(def s)\"\n|(def t|\n" + "(defmacro c (x)\n  `(def ,x ()\n     (def inner () 1)))\n(DEF-  Up () 1)\n" + "(def (xa-gen a !e) (x) 1)\n(defun-local |Bar Name| () 1)\n(foo (def nested () 1))\n")
    nest = ("(module m (export xa-big)\n  (def- f () 1)\n  (impl (Ord str)\n    (def cmp (x y) 0))\n" + "  (foo (def no () 1)))\n(impl (Show (list i64))\n  (def show (x) \"s\"))\n(defun g () 2)\n")
    rt0 = xat_sl_rt(0, "", "")
    return xat_first_err(
        [
            xat_sl_expect_defs("scan-tricky", tricky, ["top a 2 1", "top b 4 1", "top c 11 3", "top up 14 1", "top xa-gen 15 1", "top bar name 16 1"]),
            xat_sl_expect_defs("scan-nest", nest, [
                "(mod \"m\") f 2 1",
                "(mod-impl \"m\" \"Ord\" \"str\") cmp 4 1",
                "(impl \"Show\" \"(list i64)\") show 7 1",
                "top g 8 1"
            ]),
            xat_sl_expect_defs("scan-unterminated", "(def a ()\n  \"oops)\n", ["ERR unterminated definition near line 1"]),
            xat_sl_expect_defs("scan-stray-close", "(def a () 1))\n", ["ERR unbalanced ')' near line 1"]),
            xat_sl_expect("macro-template", rt0, [
                cons(
                    "src/a.aln",
                    ("(defmacro xa-m (x)\n  `(def ,x ()\n" + xat_sl_rep("  1\n", 100, None) + "  0))\n'" + big + "`" + big + "\"" + big + "\"\n")
                )
            ], None),
            xat_sl_expect("module-long", rt0, [cons("src/a.aln", ("(module m\n" + big + ")\n"))], "(mod \"m\") \"xa-big\": 155 LOC"),
            xat_sl_expect("module-ratcheted", xat_sl_rt(0, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 170)"), [cons("src/a.aln", ("(module m\n" + big + ")\n"))], None),
            xat_sl_expect("impl-long", rt0, [cons("src/a.aln", ("(impl (Show i64)\n" + big + ")\n"))], "(impl \"Show\" \"i64\") \"xa-big\": 155 LOC"),
            xat_sl_expect("impl-nary-long", rt0, [cons("src/a.aln", ("(impl (Convert i64 str)\n" + big + ")\n"))], "(impl \"Convert\" \"i64 str\") \"xa-big\": 155 LOC"),
            xat_sl_expect("impl-param-151", rt0, [
                cons(
                    "src/a.aln",
                    ("(impl ((a Show) b) (Convert (pair a b) str)\n" + xat_sl_fake_fn("def", "xa-p", 151) + ")\n")
                )
            ], "(impl \"Convert\" \"(pair a b) str\") \"xa-p\": 151 LOC"),
            xat_sl_expect("impl-param-150-ok", rt0, [
                cons(
                    "src/a.aln",
                    ("(impl (a) (Seq (list a))\n  (:type Elem a)\n" + xat_sl_fake_fn("def", "xa-p", 150) + ")\n")
                )
            ], None),
            xat_sl_expect("impl-defminus-151", rt0, [cons("src/a.aln", ("(impl (T i64)\n" + xat_sl_fake_fn("def-", "xa-q", 151) + ")\n"))], "(impl \"T\" \"i64\") \"xa-q\": 151 LOC"),
            xat_sl_expect("mod-impl-long", rt0, [cons("lib/a.aln", ("(module m\n  (impl (Ord str)\n" + big + "))\n"))], "(mod-impl \"m\" \"Ord\" \"str\") \"xa-big\": 155 LOC"),
            xat_sl_expect("generic-long", rt0, [cons("tools/t.aln", xat_sl_fake_fn("def", "(xa-gen a !e)", 155))], "top \"xa-gen\": 155 LOC"),
            xat_sl_expect("defmacro-long", rt0, [cons("tools/t.aln", xat_sl_fake_fn("defmacro", "xa-mac", 151))], "top \"xa-mac\": 151 LOC")
        ]
    )

# Return top-level `def`/`def-` forms in `forms` whose name is in `names`.
# local
def xat_irvp_defs(forms, names, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        return xat_irvp_defs(tail(forms), names, (
            cons(f, acc)
            if (pairp(f) and
                pairp(tail(f)) and
                symbolp(head(f)) and
                symbolp(head(tail(f))) and
                (al_equal(str(head(f)), "def") or al_equal(str(head(f)), "def-")) and
                al_truthy(xat_member_str_p(str(head(tail(f))), names)))
            else acc
        ))

# Collect string literals inside S-expression worklist `todo` matching predicate `pred` into set map `acc`.
# local
def xat_irvp_strs(todo, pred, acc):
    if (todo is None):
        return acc
    else:
        x = head(todo)
        r = tail(todo)
        if stringp(x):
            return xat_irvp_strs(r, pred, (map_put(acc, x, True) if al_truthy(pred(x)) else acc))
        elif pairp(x):
            return xat_irvp_strs(cons(head(x), cons(tail(x), r)), pred, acc)
        else:
            return xat_irvp_strs(r, pred, acc)

# True when string `s` is an `rt_*` runtime symbol literal.
# local
def xat_irvp_rt_p(s):
    return (al_bool((al_len(s) > 3)) and al_equal(al_sub(s, 0, 3), "rt_"))

# Return the first key in list `ks` absent from map `have`, or nil.
# local
def xat_irvp_first_missing(ks, have):
    if (ks is None):
        return None
    elif (have.get(head(ks)) is None):
        return head(ks)
    else:
        return xat_irvp_first_missing(tail(ks), have)

# Collect `(builtin-name . "rt_clo_...")` pairs from `xa-builtin-info` clauses in worklist `todo`.
# local
def xat_irvp_bi_pairs(todo, acc):
    if (todo is None):
        return acc
    else:
        x = head(todo)
        r = tail(todo)
        if (not pairp(x)):
            return xat_irvp_bi_pairs(r, acc)
        else:
            hit = (
                (
                    (
                        (
                            (
                                lambda tst, res:
                                    (
                                        al_eq(head(tst), sym("equal")) and
                                        (
                                            pairp(tail(tst)) and
                                            (
                                                al_eq(head(tail(tst)), sym("name")) and
                                                (
                                                    pairp(tail(tail(tst))) and
                                                    (
                                                        stringp(nth(2, tst)) and
                                                        (
                                                            al_eq(head(res), sym("list")) and
                                                            (
                                                                al_bool(al_num_eq(xat_list_len(res), 4)) and
                                                                (
                                                                    stringp(nth(3, res)) and
                                                                    (al_bool((al_len(nth(3, res)) > 7)) and al_equal(al_sub((nth(3, res)), 0, 7), "rt_clo_"))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                            )(head(x), head(tail(x)))
                            if (tail(tail(x)) is None)
                            else None
                        )
                        if pairp(head(tail(x)))
                        else None
                    )
                    if pairp(tail(x))
                    else None
                )
                if pairp(head(x))
                else None
            )
            return xat_irvp_bi_pairs(cons(head(x), cons(tail(x), r)), (cons(cons(nth(2, head(x)), nth(3, head(tail(x)))), acc) if al_truthy(hit) else acc))

# Collect `"rt_clo_<name>"` keys from `xa-air-rt-bclo-table-{a,b}` descriptors in worklist `todo`.
# local
def xat_irvp_bclo_descs(todo, acc):
    if (todo is None):
        return acc
    else:
        x = head(todo)
        r = tail(todo)
        if (not pairp(x)):
            return xat_irvp_bclo_descs(r, acc)
        else:
            acc1 = (
                map_put(acc, ("rt_clo_" + head(x)), True)
                if (stringp(head(x)) and pairp(tail(x)) and numberp(head(tail(x))))
                else acc
            )
            return xat_irvp_bclo_descs(cons(head(x), cons(tail(x), r)), acc1)

# Return the first builtin in `pairs` whose closure is in `descs` but whose name is absent from `have`, or nil.
# local
def xat_irvp_bclo_missing(pairs, descs, have):
    if (pairs is None):
        return None
    else:
        p = head(pairs)
        if ((not (descs.get(tail(p)) is None)) and (have.get(head(p)) is None)):
            return head(p)
        else:
            return xat_irvp_bclo_missing(tail(pairs), descs, have)

# Parse top-level forms of `rel` under `root` and extract definitions named in `names`.
# local
# !caps: !fs-ro
def xat_irvp_read_defs(root, rel, names):
    return xat_irvp_defs(xa_std_parse_lisp(read_file(xat_path_join(root, rel))), names, None)

# True when string `s` is an `l.*` AIR-L opcode literal.
# local
def xat_irvp_lop_p(s):
    return (al_bool((al_len(s) > 2)) and al_equal(al_sub(s, 0, 2), "l."))

# Return the first relative path in `rels` missing under `root`, or nil.
# local
# !caps: !fs-ro
def xat_irvp_missing_file(root, rels):
    if (rels is None):
        return None
    elif (not al_truthy(xat_stat_exists(xat_path_join(root, head(rels))))):
        return head(rels)
    else:
        return xat_irvp_missing_file(root, tail(rels))

# Check bidirectional AArch64 NHR runtime-exclusion and forbidden `l.*` opcode parity between compiler and verifier.
# local
# !caps: !fs-ro
def xat_irvp_check_nhr(root):
    nhr_src = xat_irvp_strs(append(
        xat_irvp_read_defs(root, "src/xa_be_a64_peep.aln", ["xa-be-a64-rt-nhr-p"]),
        xat_irvp_read_defs(root, "src/xa_be_a64_abi.aln", ["xa-be-a64-rt-variadic-p"])
    ), xat_irvp_rt_p, {})
    nhr_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-rt-nhr-excl-p"]), xat_irvp_rt_p, {})
    m_nhr = xat_irvp_first_missing(map_keys(nhr_src), nhr_irv)
    x_nhr = xat_irvp_first_missing(map_keys(nhr_irv), nhr_src)
    lop_src = xat_irvp_strs(xat_irvp_read_defs(root, "src/xa_be_a64_peep.aln", ["xa-be-a64-nhr-l-op-ok-p"]), xat_irvp_lop_p, {})
    lop_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-nhr-l-bad-p"]), xat_irvp_lop_p, {})
    m_lop = xat_irvp_first_missing(map_keys(lop_src), lop_irv)
    x_lop = xat_irvp_first_missing(map_keys(lop_irv), lop_src)
    if (al_len(nhr_src) < 20):
        return "failed to extract AArch64 NHR exclusions from src/"
    elif (al_len(lop_src) < 10):
        return "failed to extract AArch64 NHR forbidden l.* ops from src/xa_be_a64_peep.aln"
    elif (not (m_nhr is None)):
        return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) missing compiler NHR exclusion: " + m_nhr)
    elif (not (x_nhr is None)):
        return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) has stale NHR exclusion absent from src/: " + x_nhr)
    elif (not (m_lop is None)):
        return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) missing forbidden NHR l.* op: " + m_lop)
    elif (not (x_lop is None)):
        return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) has stale NHR l.* op absent from src/: " + x_lop)
    else:
        return None

# Self-check for the Phase 0 compiler<->verifier helper-table parity helpers (both directions & fail-closed guards).
# local
def xat_irvp_selfcheck():
    src_m = xat_irvp_strs(xat_irvp_defs(xa_std_parse_lisp("(def f () (or (equal x \"rt_a\") (equal x \"rt_b\")))"), ["f"], None), xat_irvp_rt_p, {})
    lop_m = xat_irvp_strs(xat_irvp_defs(xa_std_parse_lisp("(def g () (or (equal op \"l.alloc\") (equal op \"l.sys\")))"), ["g"], None), xat_irvp_lop_p, {})
    irv_ok = map_put(map_put({}, "rt_a", True), "rt_b", True)
    irv_miss = map_put({}, "rt_a", True)
    irv_extra = map_put(map_put(map_put({}, "rt_a", True), "rt_b", True), "rt_stale", True)
    return xat_first_err(
        [
            (
                None
                if (xat_irvp_first_missing(map_keys(src_m), irv_ok) is None)
                else "irv-parity false positive"
            ),
            (
                None
                if al_equal(xat_irvp_first_missing(map_keys(src_m), irv_miss), "rt_b")
                else "irv-parity missed dropped rt_b"
            ),
            (
                None
                if al_equal(xat_irvp_first_missing(map_keys(irv_extra), src_m), "rt_stale")
                else "irv-parity missed stale verifier helper"
            ),
            (
                None
                if al_equal(xat_irvp_first_missing(map_keys(lop_m), map_put({}, "l.alloc", True)), "l.sys")
                else "irv-parity missed dropped l.sys"
            ),
            (
                None
                if al_equal(xat_irvp_bclo_missing([cons("foo", "rt_clo_foo")], map_put({}, "rt_clo_foo", True), {}), "foo")
                else "irv-parity missed dropped builtin closure"
            )
        ]
    )

# Phase 0 compiler<->verifier helper-table parity gate: verifies bidirectional AArch64 nogc & NHR equality,
# x86-64 fpx-soft nogc coverage, and bclo builtin closure parity; fails closed on missing verifier files or empty defs.
# !caps: !fs-ro
def xat_phase0_irv_parity(root):
    if (not al_truthy(xat_stat_exists(xat_path_join(root, "src/xa_be_a64_abi.aln")))):
        return None
    else:
        miss_f = xat_irvp_missing_file(root, [
            "src/xa_be_a64_peep.aln",
            "src/xa_air.aln",
            "src/xa_comp_word.aln",
            "src/xa_be_x64.aln",
            "src/xa_comp_mac.aln",
            "src/xa_air_rt_link.aln",
            "tools/ir_verify/xa_irv_a64_csp.aln",
            "tools/ir_verify/xa_irv_core.aln",
            "tools/ir_verify/xa_irv_air.aln"
        ])
        if (not (miss_f is None)):
            return ("missing required compiler/verifier parity source file: " + miss_f)
        else:
            a64_src = xat_irvp_strs(append(
                xat_irvp_read_defs(root, "src/xa_be_a64_abi.aln", ["xa-be-a64-rt-nogc-p"]),
                append(
                    xat_irvp_read_defs(root, "src/xa_air.aln", ["xa-air-ffi-nogc-p"]),
                    xat_irvp_read_defs(root, "src/xa_comp_word.aln", ["xa-word-rt-nogc-p", "xa-word-rt-fix-p", "xa-word-rt-bitop-p"])
                )
            ), xat_irvp_rt_p, {})
            a64_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_a64_csp.aln", ["xav-a64-csp-rt-nogc-names"]), xat_irvp_rt_p, {})
            m_a64 = xat_irvp_first_missing(map_keys(a64_src), a64_irv)
            x_a64 = xat_irvp_first_missing(map_keys(a64_irv), a64_src)
            nhr_err = xat_irvp_check_nhr(root)
            fpx_src = xat_irvp_strs(xat_irvp_read_defs(root, "src/xa_be_x64.aln", ["xa-be-x64-fpx-soft-nogc-p"]), xat_irvp_rt_p, {})
            fpx_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_core.aln", ["xav-rt-strict-noalloc-set"]), xat_irvp_rt_p, {})
            m_fpx = xat_irvp_first_missing(map_keys(fpx_src), fpx_irv)
            bi_pairs = xat_irvp_bi_pairs(xa_std_parse_lisp(read_file(xat_path_join(root, "src/xa_comp_mac.aln"))), None)
            bclo_descs = xat_irvp_bclo_descs(append(
                xat_irvp_read_defs(root, "src/xa_air_rt_link.aln", ["xa-air-rt-bclo-table-a", "xa-air-rt-bclo-table-b"]),
                xat_irvp_read_defs(root, "src/xa_comp_word.aln", ["xa-word-u64-bclo-specs"])
            ), {})
            bclo_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_air.aln", ["xav-air-builtin-clo-names"]), (lambda s: stringp(s)), {})
            m_bclo = xat_irvp_bclo_missing(bi_pairs, bclo_descs, bclo_irv)
            if (al_len(a64_src) < 150):
                return "failed to extract AArch64 nogc helpers from src/ (check predicate names)"
            elif (al_len(fpx_src) < 8):
                return "failed to extract x86-64 fpx-soft nogc helpers from src/xa_be_x64.aln"
            elif (xat_list_len(bi_pairs) < 100):
                return "failed to extract xa-builtin-info clauses from src/xa_comp_mac.aln"
            elif (al_len(bclo_descs) < 100):
                return "failed to extract xa-air-rt-bclo-table descriptors from src/xa_air_rt_link.aln"
            elif (not (m_a64 is None)):
                return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) missing compiler nogc helper: " + m_a64)
            elif (not (x_a64 is None)):
                return ("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) has stale/unsound nogc helper absent from src/: " + x_a64)
            elif (not (nhr_err is None)):
                return nhr_err
            elif (not (m_fpx is None)):
                return ("tools/ir_verify/xa_irv_core.aln (xav-rt-strict-noalloc-set) missing fpx-soft nogc helper: " + m_fpx)
            elif (not (m_bclo is None)):
                return ("tools/ir_verify/xa_irv_air.aln (xav-air-builtin-clo-names) missing bclo builtin: " + m_bclo)
            else:
                return None

# Phase 0 unit self-test for the size ratchet lint and module-list parity helpers (positive and negative fixtures).
def xat_phase0_size_lint_selfcheck():
    mk = "all:\nCOMPILER_MODULES := $(addprefix src/xa_,ir_asm.aln obj_elf.aln)\nX := 1\n"
    src = "x\n(def xx-mods ()\n  (list \"src/xa_ir_asm.aln\" ;; first\n        \"xa_obj_elf\"))\n"
    return xat_first_err(
        [
            (
                None
                if al_equal([xat_sl_loc(""), xat_sl_loc("a"), xat_sl_loc("a\n"), xat_sl_loc("a\n\nb")], [0, 1, 1, 3])
                else "xat-sl-loc disagrees with wc -l semantics"
            ),
            (
                None
                if al_equal([xat_sl_root("src"), xat_sl_root("/r/x/src/"), xat_sl_root("./src")], [".", "/r/x", "."])
                else "xat-sl-root mis-derived the checkout root"
            ),
            (
                None
                if al_equal(xat_ms_makefile_mods(mk), ["xa_ir_asm", "xa_obj_elf"])
                else "Makefile COMPILER_MODULES parse"
            ),
            (
                None
                if al_equal(xat_ms_def_mods(src, "xx-mods"), ["xa_ir_asm", "xa_obj_elf"])
                else "def module-list parse"
            ),
            (
                None
                if (al_equal(xat_ms_makefile_mods("\nCOMPILER_MODULES := $(addprefix src/xa_,a\tb \t\r c)\n"), ["xa_a", "xa_b", "xa_c"]) and
                    al_equal(xat_ms_def_mods("(DEF xx-mods\t()\n (list \"xa_a\"))\n(def xx-mods-b () (list \"xa_b\"))", "xx-mods"), ["xa_a"]))
                else "COMPILER_MODULES tab/CR split or line-1 DEF module-list parse"
            ),
            (None if (xat_ms_diff(["a", "b"], ["a", "b"], 0) is None) else "modlist diff false positive"),
            ("modlist diff missed a reorder" if (xat_ms_diff(["a", "b"], ["b", "a"], 0) is None) else None),
            (
                "modlist diff missed a dropped module"
                if (xat_ms_diff(["a", "b"], ["a"], 0) is None)
                else None
            ),
            xat_sl_selfcheck_schema(),
            xat_sl_selfcheck_caps(),
            xat_sl_selfcheck_scan(),
            xat_irvp_selfcheck()
        ]
    )

# Init-prefix budget in bytes: the heap `xa_init_program` builds before any `--call` code runs (interned symbols and
# the quotes below `xa-qs-min-cells`), read as ALLOC_BYTES of an allocation-free call. 0.80 MiB when this gate landed;
# quotes split under the old 1,024-cell static-image bound had grown it to 8.1 MiB (docs/internals.md).
def xat_phase0_init_prefix_budget():
    return 1572864

# True on host OS/arch combinations whose native ELF `_start` prints `ALLOC_BYTES=` under `--gc-stats`
# and whose compiler emits global static-quote DAG images.
def xat_phase0_init_prefix_host_p(sm):
    return (al_equal(sm, "Linux x86_64\n") or al_equal(sm, "Linux aarch64\n"))

# Phase 0 init-prefix gate: run the compiler's allocation-free `--gc-stats --call xa-qs-min-cells` and check its
# ALLOC_BYTES against the budget. Returns the byte count, -1 where it does not apply (no compiler binary, or a host
# outside Linux x86_64 / Linux aarch64), or a failure string.
# !caps: (!fs-ro !exec)
def xat_phase0_init_prefix(comp):
    if ((not al_truthy(xat_stat_exists(comp))) or
        (not al_truthy(xat_phase0_init_prefix_host_p(head(tail(sys_exec(["uname", "-sm"], ""))))))):
        return -1
    else:
        res = sys_exec([comp, "--gc-stats", "--call", "xa-qs-min-cells"], "")
        ab = xat_extract_int_after(nth(2, res), "ALLOC_BYTES=")
        if ((not al_num_eq(head(res), 0)) or (ab < 0)):
            return ("probe `" + comp + " --gc-stats --call xa-qs-min-cells` failed (rc " + str(head(res)) + "): " + xat_trunc(xat_trim(nth(2, res)), 200))
        elif (ab > xat_phase0_init_prefix_budget()):
            return ("compiler init prefix " + str(ab) + " B exceeds the " + str(xat_phase0_init_prefix_budget()) + " B budget; quoted data or symbols built at startup grew (see xa-qs-min-cells in src/xa_comp_mod_m4b.aln)")
        else:
            return ab

# Phase 0: verify module assembly, embedded-stdlib parity, static/tail-rec/namespace audits, objdump self-check, 0 src/tools
# collisions (tools/<subdir> shards included), tests/regress headers, the size ratchet lint, module-list parity, and the
# compiler init-prefix budget.
# !caps: (!io !fs-ro !exec)
def xat_run_phase0(cfg):
    t0 = sys_time_ns()
    dir = cfg.get("dir")
    comp = cfg.get("compiler")
    parent_dir = xat_dirname(dir)
    all_path = xat_path_join(dir, "xa_compiler_all.aln")
    assembled = xat_read_mods_loop(dir, xat_compiler_modules(), None)
    existing = (read_file(all_path) if al_truthy(xat_stat_exists(all_path)) else "")
    if ((not al_equal(existing, "")) and (not al_equal(assembled, existing))):
        return ("Phase 0: " + str(xat_list_len(xat_compiler_modules())) + "-module concat != xa_compiler_all.aln (" + str(al_len(assembled)) + " vs " + str(al_len(existing)) + ")")
    else:
        raw_forms = xa_std_parse_lisp(assembled)
        has_mac = xat_forms_has_defmacro(raw_forms)
        bad_mns = (xat_check_defmacro_ns(raw_forms) if al_truthy(has_mac) else None)
        if (not (bad_mns is None)):
            return ("Phase 0 defmacro namespace violation: " + bad_mns)
        else:
            exp_res = (
                (
                    cons(None, ("Phase 0: missing " + all_path + " (run make assemble first)"))
                    if al_equal(existing, "")
                    else (
                        lambda ex:
                            (
                                lambda rc:
                                    (
                                        cons(True, xa_std_parse_lisp(nth(1, ex)))
                                        if al_num_eq(rc, 0)
                                        else cons(None, ("Phase 0 defmacro expansion failed: " + xat_trim(nth(2, ex))))
                                    )
                            )(nth(0, ex))
                    )(sys_exec([comp, "--call", "xa-expand-program", "--aln-file-arg", all_path, "--format-program"], ""))
                )
                if al_truthy(has_mac)
                else cons(True, raw_forms)
            )
            if (head(exp_res) is None):
                return tail(exp_res)
            else:
                forms = tail(exp_res)
                tnames = xat_collect_type_names_loop(forms, None)
                tdecls = xat_map_put_list({}, tnames)
                arities, names = xat_collect_arities_loop(forms, {}, None, tdecls)
                ndefs = xat_list_len(names)
                dup_defs = xat_find_dup_names_loop(names, {}, None)
                dup_types = xat_find_dup_names_loop(tnames, {}, None)
                issues = xat_static_audit(forms, arities)
                bad_tr = xat_audit_tail_rec(forms)
                bad_ns = xat_append_list(xat_check_ns_loop(names, None), xat_check_type_ns_loop(tnames, None))
                bor_g = xat_phase0_t21_selfcheck(raw_forms)
                fm_g = al_or(
                    xat_phase0_forward_macro_selfcheck(),
                    lambda: xat_phase0_forward_macro_guard_compiler(raw_forms)
                )
                t18g = al_or(
                    xat_phase0_t18c_guard_selfcheck(),
                    lambda: al_or(xat_phase0_t18c_borrow_guard(raw_forms), lambda: xat_phase0_t21a_guard(raw_forms))
                )
                if al_truthy(bor_g):
                    return ("Phase 0 linear length source guard: " + bor_g)
                elif al_truthy(fm_g):
                    return ("Phase 0 forward-macro ordering guard: " + fm_g)
                elif al_truthy(t18g):
                    return ("Phase 0 Wave-T18 borrow source guard: " + t18g)
                elif (not (dup_defs is None)):
                    return ("Phase 0 duplicate def: " + head(dup_defs))
                elif (not (dup_types is None)):
                    return ("Phase 0 duplicate type alias: " + head(dup_types))
                elif (not (issues is None)):
                    return ("Phase 0 static issues (" + str(xat_list_len(issues)) + "): " + string_join(issues, ", "))
                elif (not (bad_tr is None)):
                    return ("Phase 0 non-tail self-rec: " + head(bad_tr))
                elif (not (bad_ns is None)):
                    return ("Phase 0 namespace violation: " + head(bad_ns))
                else:
                    tools_dir = (xat_path_join(parent_dir, "tools") if al_truthy(xat_contains(dir, "/")) else "tools")
                    entries = sys_readdir(tools_dir)
                    sib_map0, fcnt0 = xat_scan_siblings_loop(tools_dir, entries, {}, 0)
                    sib_map, fcnt = xat_scan_tool_subdirs_loop(tools_dir, entries, sib_map0, fcnt0)
                    dups = xat_find_collisions_loop(names, sib_map, None)
                    w12_sc = xat_phase0_wave12_selfcheck()
                    t7_sc = xat_phase0_t7_selfcheck()
                    t9a_sc = xat_phase0_t9a_selfcheck()
                    t9b_sc = xat_phase0_t9b_selfcheck()
                    t9c_sc = xat_phase0_t9c_selfcheck()
                    t11_sc = xat_phase0_t11_selfcheck()
                    sl_sc = xat_phase0_size_lint_selfcheck()
                    obj_err = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc))
                        else xat_objdump_selfcheck()
                    )
                    embed_err = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc) or
                            al_truthy(obj_err))
                        else xat_check_std_embed_parity(dir)
                    )
                    rg_err = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc) or
                            al_truthy(obj_err) or
                            al_truthy(embed_err))
                        else xat_phase0_regress_lint(cfg.get("regress-dir"))
                    )
                    root = xat_sl_root(dir)
                    t_sl = sys_time_ns()
                    ml_err = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc) or
                            al_truthy(obj_err) or
                            al_truthy(embed_err) or
                            al_truthy(rg_err))
                        else xat_phase0_modlist_sync(root)
                    )
                    t18_err = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc) or
                            al_truthy(obj_err) or
                            al_truthy(embed_err) or
                            al_truthy(rg_err) or
                            al_truthy(ml_err))
                        else xat_phase0_t18_selfcheck(root)
                    )
                    size_err = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc) or
                            al_truthy(obj_err) or
                            al_truthy(embed_err) or
                            al_truthy(rg_err) or
                            al_truthy(ml_err) or
                            al_truthy(t18_err))
                        else xat_phase0_size_lint(root)
                    )
                    r2_err = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc) or
                            al_truthy(obj_err) or
                            al_truthy(embed_err) or
                            al_truthy(rg_err) or
                            al_truthy(ml_err) or
                            al_truthy(t18_err) or
                            al_truthy(size_err))
                        else xat_phase0_r2_lint(root)
                    )
                    irvp_err = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc) or
                            al_truthy(obj_err) or
                            al_truthy(embed_err) or
                            al_truthy(rg_err) or
                            al_truthy(ml_err) or
                            al_truthy(t18_err) or
                            al_truthy(size_err) or
                            al_truthy(r2_err))
                        else xat_phase0_irv_parity(root)
                    )
                    sl_ms = xat_ms_since(t_sl)
                    ip = (
                        None
                        if (al_truthy(dups) or
                            al_truthy(w12_sc) or
                            al_truthy(t7_sc) or
                            al_truthy(t9a_sc) or
                            al_truthy(t9b_sc) or
                            al_truthy(t9c_sc) or
                            al_truthy(t11_sc) or
                            al_truthy(sl_sc) or
                            al_truthy(obj_err) or
                            al_truthy(embed_err) or
                            al_truthy(rg_err) or
                            al_truthy(ml_err) or
                            al_truthy(t18_err) or
                            al_truthy(size_err) or
                            al_truthy(r2_err) or
                            al_truthy(irvp_err))
                        else xat_phase0_init_prefix(comp)
                    )
                    ms = xat_ms_since(t0)
                    if (not (dups is None)):
                        return ("Phase 0 tools/src name collision: " + head(dups))
                    elif (not (w12_sc is None)):
                        return ("Phase 0 Wave 1+2 auditor self-check: " + w12_sc)
                    elif (not (t7_sc is None)):
                        return ("Phase 0 Wave T7 auditor self-check: " + t7_sc)
                    elif (not (t9a_sc is None)):
                        return ("Phase 0 Wave T9A auditor self-check: " + t9a_sc)
                    elif (not (t9b_sc is None)):
                        return ("Phase 0 Wave T9B auditor self-check: " + t9b_sc)
                    elif (not (t9c_sc is None)):
                        return ("Phase 0 Wave T9C auditor self-check: " + t9c_sc)
                    elif (not (t11_sc is None)):
                        return ("Phase 0 Wave T11 auditor self-check: " + t11_sc)
                    elif (not (sl_sc is None)):
                        return ("Phase 0 size-lint self-check: " + sl_sc)
                    elif al_truthy(obj_err):
                        return ("Phase 0 objdump sanity self-check: " + obj_err)
                    elif al_truthy(embed_err):
                        return embed_err
                    elif al_truthy(rg_err):
                        return ("Phase 0 regress corpus lint: " + rg_err)
                    elif al_truthy(ml_err):
                        return ("Phase 0 compiler module-list parity: " + ml_err)
                    elif al_truthy(t18_err):
                        return ("Phase 0 Wave-T18 Stage-0 source guard: " + t18_err)
                    elif al_truthy(size_err):
                        return ("Phase 0 size ratchet (docs/REFACTORING-PLAN.md section 2): " + size_err)
                    elif al_truthy(r2_err):
                        return ("Phase 0 R2 kind-64 / TC-offset lint: " + r2_err)
                    elif al_truthy(irvp_err):
                        return ("Phase 0 compiler<->ir-verify helper-table parity: " + irvp_err)
                    elif stringp(ip):
                        return ("Phase 0 init-prefix budget (docs/internals.md): " + ip)
                    elif (fcnt < 8):
                        return ("Phase 0 tools scan found only " + str(fcnt) + " tools/*.aln files (expected >= 8) in " + tools_dir)
                    else:
                        print(
                            ("  [PASS] Phase 0 (" + str(ms) + " ms): " + str(ndefs) + " defuns (" + str(al_len(assembled)) + " B), " + str(xat_list_len(xat_compiler_modules())) + "-mod==all, stdlib==embed, 0 static, 0 non-tail, xa- ns, 0 src/tools name collisions across " + str(al_len(sib_map)) + " tool defuns (" + str(fcnt) + " tools/*.aln + tools/<subdir>/*.aln files), tests/regress headers OK, " + (
                                "init prefix skipped (unsupported host), "
                                if (ip < 0)
                                else ("init prefix " + str(ip) + " B <= " + str(xat_phase0_init_prefix_budget()) + " B, ")
                            ) + (
                                "module lists in sync + size ratchet OK ("
                                if al_truthy(xat_stat_exists(xat_path_join(root, "tools/size_ratchet.sexp")))
                                else "module lists + size ratchet skipped (scratch --dir without a Makefile) ("
                            ) + str(sl_ms) + " ms)")
                        )
                        return None

# Build the serialized IR/data/BSS program exercising x86-64 IR opcodes 0..75 (RIP-rel, SIB, rep-movsq, popcnt, lock atomics, pause).
def xat_ir_test_args_str():
    return format_sexp(
        [
            [
                ["label", "_start"],
                ["push", 5],
                ["mov-rr", 5, 4],
                ["sub-ri", 4, 64],
                ["lea-rip", 12, "xa_bss_base"],
                ["mov-ri", 8, 100],
                ["mov-ripr", "g_slot", 8],
                ["mov-rrip", 9, "g_slot"],
                ["cmp-ri", 9, 100],
                ["jcc", "ne", "fail_exit"],
                ["mov-mr", 12, 0, 9],
                ["mov-rm", 10, 12, 0],
                ["mov-rr", 13, 12],
                ["mov-mr", 13, 0, 10],
                ["mov-rm", 11, 13, 0],
                ["mov-mr", 5, -8, 11],
                ["mov-rm", 14, 5, -8],
                ["mov-mr", 4, 16, 14],
                ["mov-rm", 15, 4, 16],
                ["cmp-rr", 15, 8],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 1, 3],
                ["mov-ri", 0, 305419896],
                ["mov-xr32", 12, 1, 0],
                ["mov-rx32", 2, 12, 1],
                ["cmp-rr", 2, 0],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 18838586676582],
                ["mov-xr64", 12, 1, 0],
                ["mov-rx64", 2, 12, 1],
                ["cmp-rr", 2, 0],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 0],
                ["mov-ri", 8, 0],
                ["mov-ri", 15, 0],
                ["cmp-rr", 0, 15],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 3, 7],
                ["test-ri", 3, 7],
                ["jcc", "e", "fail_exit"],
                ["mov-ri", 7, 8],
                ["test-ri", 7, 7],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 15, 16],
                ["test-ri", 15, 7],
                ["jcc", "ne", "fail_exit"],
                ["push-i", 7],
                ["pop", 0],
                ["cmp-ri", 0, 7],
                ["jcc", "ne", "fail_exit"],
                ["push-i", 1000],
                ["pop", 0],
                ["cmp-ri", 0, 1000],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 18838586676582],
                ["mov-mr", 12, 64, 0],
                ["mov-mr", 12, 72, 0],
                ["lea-rm", 6, 12, 64],
                ["lea-rm", 7, 12, 96],
                ["mov-ri", 1, 2],
                ["rep-movsq"],
                ["mov-rm", 2, 12, 104],
                ["cmp-rr", 2, 0],
                ["jcc", "ne", "fail_exit"],
                ["align16"],
                ["lea-rip", 3, "sum_sq"],
                ["mov-ri", 7, 10],
                ["call-r", 3],
                ["cmp-ri", 0, 385],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, -17],
                ["cqo"],
                ["mov-ri", 1, 5],
                ["idiv-r", 1],
                ["cmp-ri", 0, -3],
                ["jcc", "ne", "fail_exit"],
                ["cmp-ri", 2, -2],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 7],
                ["shl-ri", 0, 3],
                ["sar-ri", 0, 1],
                ["neg-r", 0],
                ["cmp-ri", 0, -28],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 8, 21930],
                ["popcnt-rr", 9, 8],
                ["cmp-ri", 9, 8],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 10],
                ["mov-mr", 12, 128, 0],
                ["mov-ri", 1, 5],
                ["lock-xadd-mr", 12, 128, 1],
                ["cmp-ri", 1, 10],
                ["jcc", "ne", "fail_exit"],
                ["mov-rm", 0, 12, 128],
                ["cmp-ri", 0, 15],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 1, 20],
                ["lock-xchg-mr", 12, 128, 1],
                ["cmp-ri", 1, 15],
                ["jcc", "ne", "fail_exit"],
                ["mov-ri", 0, 20],
                ["mov-ri", 1, 33],
                ["lock-cmpxchg-mr", 12, 128, 1],
                ["jcc", "ne", "fail_exit"],
                ["mov-rm", 0, 12, 128],
                ["cmp-ri", 0, 33],
                ["jcc", "ne", "fail_exit"],
                ["pause"],
                ["lea-rip", 6, "msg_ok"],
                ["mov-ri", 1, 0],
                ["label", "cp_loop"],
                ["cmp-ri", 1, 7],
                ["jcc", "ge", "cp_done"],
                ["movzx-rx8", 0, 6, 1],
                ["mov-xr8", 12, 1, 0],
                ["add-ri", 1, 1],
                ["jmp", "cp_loop"],
                ["label", "cp_done"],
                ["mov-ri", 0, 1],
                ["mov-ri", 7, 1],
                ["mov-rr", 6, 12],
                ["mov-ri", 2, 7],
                ["syscall"],
                ["mov-ri", 0, 60],
                ["mov-ri", 7, 42],
                ["syscall"],
                ["label", "fail_exit"],
                ["mov-ri", 0, 60],
                ["mov-ri", 7, 1],
                ["syscall"],
                ["label", "sum_sq"],
                ["mov-ri", 0, 0],
                ["label", "sq_loop"],
                ["cmp-ri", 7, 0],
                ["jcc", "le", "sq_done"],
                ["mov-rr", 1, 7],
                ["imul-rr", 1, 7],
                ["add-rr", 0, 1],
                ["sub-ri", 7, 1],
                ["jmp", "sq_loop"],
                ["label", "sq_done"],
                ["ret"]
            ],
            [["label", "g_slot"], ["quad-data", 0], ["label", "msg_ok"], ["ascii", "OK:385\n"], ["align8"]],
            256
        ]
    )

# True for an exact Wave-T18 borrow head name (lowercased): never a prefix match, so `&rest` and `&open` are not.
def xat_t18c_bor_head_p(s: str) -> bool:
    return (
        al_equal(s, "&vec") or
        (
            al_equal(s, "&map") or
            (
                al_equal(s, "&record") or
                (
                    al_equal(s, "&strbuf") or
                    (
                        al_equal(s, "&i64-vec") or
                        (
                            al_equal(s, "&f64-vec") or
                            (al_equal(s, "&f32-vec") or (al_equal(s, "&i32-vec") or al_equal(s, "&u8-vec")))
                        )
                    )
                )
            )
        )
    )

# Wave-T18 Stage-0 source guard (docs/WAVE-T18-DESIGN.md Section 11.5, borrow part): no compiler module may use a
# `&` borrow type, so the cold bootstrap never needs to understand one. String literals naming the heads (the
# compiler's own tables) are not symbols and pass. Returns an error string or nil.
def xat_phase0_t18c_borrow_guard(forms):
    return xat_t18c_guard_loop([forms])

# Explicit-stack worker of `xat-phase0-t18c-borrow-guard`: a message naming the offending symbol, or nil.
def xat_t18c_guard_loop(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        if pairp(x):
            return xat_t18c_guard_loop(cons(head(x), cons(tail(x), tail(stk))))
        elif (symbolp(x) and (not (x is None)) and al_truthy(xat_t18c_bor_head_p(string_downcase(str(x))))):
            return ("borrow type " + (str(x) + " used in a compiler module"))
        else:
            return xat_t18c_guard_loop(tail(stk))

# Self-check of the borrow guard: a `(&vec i64)` parameter is caught, while `&rest`, `&open` and a string are not.
def xat_phase0_t18c_guard_selfcheck():
    if (xat_phase0_t18c_borrow_guard(xa_std_parse_lisp("(def xa-f ((v (&vec i64))) 0)")) is None):
        return "auditor self-check: a (&vec i64) parameter was not caught"
    elif al_truthy(xat_phase0_t18c_borrow_guard(xa_std_parse_lisp("(def xa-g (a &rest r) (list a \"&vec\" (quote &open)))"))):
        return "auditor self-check: &rest, &open or a string literal was taken for a borrow type"
    else:
        return None

# Lowercase symbol name string, or nil when `x` is not a non-nil symbol.
# local
def xat_fm_sym_name(x):
    if (symbolp(x) and (not (x is None))):
        return string_downcase(str(x))
    else:
        return None

# Collect `(defmacro <name> ...)` inside a `(module <name> <body...>)` form, failing on duplicate `defmacro`.
# local
def xat_fm_collect_mod_defs(body, idx: int, defs):
    if (not pairp(body)):
        return cons(True, defs)
    else:
        f = head(body)
        h = (xat_fm_sym_name(head(f)) if pairp(f) else None)
        if (al_equal(h, "defmacro") and pairp(tail(f))):
            mn = xat_fm_sym_name(head(tail(f)))
            if (mn is None):
                return xat_fm_collect_mod_defs(tail(body), idx, defs)
            elif (mn in defs):
                return cons(
                    None,
                    ("duplicate defmacro " + mn + " inside module at top-level form #" + str(idx) + " (first defined at form #" + str(defs.get(mn)) + ")")
                )
            else:
                return xat_fm_collect_mod_defs(tail(body), idx, map_put(defs, mn, idx))
        else:
            return xat_fm_collect_mod_defs(tail(body), idx, defs)

# Collect top-level and module-level `(defmacro <name> ...)` first definition indices; fails on duplicate `defmacro`.
# local
def xat_fm_collect_defs(forms, idx: int, defs):
    if (forms is None):
        return cons(True, defs)
    else:
        f = head(forms)
        h = (xat_fm_sym_name(head(f)) if pairp(f) else None)
        if (al_equal(h, "defmacro") and pairp(tail(f))):
            mn = xat_fm_sym_name(head(tail(f)))
            if (mn is None):
                return xat_fm_collect_defs(tail(forms), al_wrap((idx + 1)), defs)
            elif (mn in defs):
                return cons(
                    None,
                    ("duplicate defmacro " + mn + " at top-level form #" + str(idx) + " (first defined at form #" + str(defs.get(mn)) + ")")
                )
            else:
                return xat_fm_collect_defs(tail(forms), al_wrap((idx + 1)), map_put(defs, mn, idx))
        elif (al_equal(h, "module") and pairp(tail(f)) and pairp(tail(tail(f)))):
            mr = xat_fm_collect_mod_defs(tail(tail(f)), idx, defs)
            if (head(mr) is None):
                return mr
            else:
                return xat_fm_collect_defs(tail(forms), al_wrap((idx + 1)), tail(mr))
        else:
            return xat_fm_collect_defs(tail(forms), al_wrap((idx + 1)), defs)

# Bind parameter names from a `def`/`lambda`/`fn` parameter list (supporting typed `(p T)` and `&rest`) into `env`.
# local
def xat_fm_bind_params(ps, env):
    if (not pairp(ps)):
        return env
    else:
        p = head(ps)
        pn = (xat_fm_sym_name(p) if symbolp(p) else (xat_fm_sym_name(head(p)) if (pairp(p) and symbolp(head(p))) else None))
        if ((pn is None) or al_equal(pn, "&rest")):
            return xat_fm_bind_params(tail(ps), env)
        else:
            return xat_fm_bind_params(tail(ps), map_put(env, pn, True))

# Skip optional `-> <ret>` and `!cap` / `(!cap ...)` effect specs at the start of a `def` body.
# local
def xat_fm_skip_def_sig(body):
    b1 = (
        tail(tail(body))
        if (pairp(body) and al_equal(xat_fm_sym_name(head(body)), "->") and pairp(tail(body)))
        else body
    )
    h = (head(b1) if pairp(b1) else None)
    is_eff = (
        (
            symbolp(h) and
            (
                al_bool((not (h is None))) and
                (al_bool((al_len(str(h)) > 1)) and al_bool(al_num_eq(al_at(str(h), 0), 33)))
            )
        ) or
        (
            pairp(h) and
            (
                symbolp(head(h)) and
                (
                    al_bool((not (head(h) is None))) and
                    (al_bool((al_len(str(head(h))) > 1)) and al_bool(al_num_eq(al_at(str(head(h)), 0), 33)))
                )
            )
        )
    )
    if (al_truthy(is_eff) and pairp(tail(b1))):
        return tail(b1)
    else:
        return b1

# Push every expression in `xs` onto the forward-macro walker stack with `(env . qq-depth)`.
# local
def xat_fm_push_all(xs, env, qq: int, stk):
    if (not pairp(xs)):
        return stk
    else:
        return xat_fm_push_all(tail(xs), env, qq, cons([head(xs), env, qq], stk))

# Push `let` binding init expressions in `env` and collect bound variable names into `env2`.
# local
def xat_fm_push_let(binds, env, stk, env2):
    if (not pairp(binds)):
        return cons(stk, env2)
    else:
        b = head(binds)
        if (pairp(b) and symbolp(head(b))):
            vn = xat_fm_sym_name(head(b))
            stk1 = (cons([head(tail(b)), env, 0], stk) if pairp(tail(b)) else stk)
            return xat_fm_push_let(tail(binds), env, stk1, (map_put(env2, vn, True) if al_truthy(vn) else env2))
        elif symbolp(b):
            vn = xat_fm_sym_name(b)
            return xat_fm_push_let(tail(binds), env, stk, (map_put(env2, vn, True) if al_truthy(vn) else env2))
        else:
            return xat_fm_push_let(tail(binds), env, stk, env2)

# Push `let*` binding init expressions sequentially, extending `env` after each binding.
# local
def xat_fm_push_let_star(binds, env, stk):
    if (not pairp(binds)):
        return cons(stk, env)
    else:
        b = head(binds)
        if (pairp(b) and symbolp(head(b))):
            vn = xat_fm_sym_name(head(b))
            stk1 = (cons([head(tail(b)), env, 0], stk) if pairp(tail(b)) else stk)
            return xat_fm_push_let_star(tail(binds), (map_put(env, vn, True) if al_truthy(vn) else env), stk1)
        elif symbolp(b):
            vn = xat_fm_sym_name(b)
            return xat_fm_push_let_star(tail(binds), (map_put(env, vn, True) if al_truthy(vn) else env), stk)
        else:
            return xat_fm_push_let_star(tail(binds), env, stk)

# Push `cond` clause test and body expressions onto `stk` without treating clause heads as calls.
# local
def xat_fm_push_cond(clauses, env, stk):
    if (not pairp(clauses)):
        return stk
    else:
        cl = head(clauses)
        return xat_fm_push_cond(tail(clauses), env, (xat_fm_push_all(cl, env, 0, stk) if pairp(cl) else stk))

# Push `case` clause body expressions onto `stk` while skipping quoted key datums.
# local
def xat_fm_push_case(clauses, env, stk):
    if (not pairp(clauses)):
        return stk
    else:
        cl = head(clauses)
        return xat_fm_push_case(tail(clauses), env, (xat_fm_push_all(tail(cl), env, 0, stk) if (pairp(cl) and pairp(tail(cl))) else stk))

# Bind pattern variable names from a `match` pattern (skipping `_`, literals, and constructor heads) into `env`.
# local
def xat_fm_bind_pat_stk(pstk, env):
    if (pstk is None):
        return env
    else:
        p = head(pstk)
        rest = tail(pstk)
        if (symbolp(p) and (not (p is None))):
            pn = xat_fm_sym_name(p)
            if ((pn is None) or al_equal(pn, "_") or al_equal(pn, "t") or al_equal(pn, "nil")):
                return xat_fm_bind_pat_stk(rest, env)
            else:
                return xat_fm_bind_pat_stk(rest, map_put(env, pn, True))
        elif pairp(p):
            return xat_fm_bind_pat_stk(xat_fm_push_pat_args(tail(p), rest), env)
        else:
            return xat_fm_bind_pat_stk(rest, env)

# Push sub-patterns of a compound `match` pattern onto the pattern-binding stack.
# local
def xat_fm_push_pat_args(xs, pstk):
    if (not pairp(xs)):
        return pstk
    else:
        return xat_fm_push_pat_args(tail(xs), cons(head(xs), pstk))

# Push `match` clause bodies onto `stk` with each clause's pattern variables bound in `env`.
# local
def xat_fm_push_match(clauses, env, stk):
    if (not pairp(clauses)):
        return stk
    else:
        cl = head(clauses)
        if (pairp(cl) and pairp(tail(cl))):
            env2 = xat_fm_bind_pat_stk([head(cl)], env)
            return xat_fm_push_match(tail(clauses), env, xat_fm_push_all(tail(cl), env2, 0, stk))
        else:
            return xat_fm_push_match(tail(clauses), env, stk)

# Explicit-stack worker checking one top-level form at `idx` for calls to any `defmacro` defined at `def-idx > idx`.
# Returns `(cons err used)` where `err` is nil on success and `used` tracks hit allowlist keys.
# local
def xat_fm_walk(stk, idx: int, caller: str, defs, allow, used):
    if (stk is None):
        return cons(None, used)
    else:
        item = head(stk)
        rest = tail(stk)
        ex = al_at(item, 0)
        env = al_at(item, 1)
        qq = al_at(item, 2)
        if (not pairp(ex)):
            return xat_fm_walk(rest, idx, caller, defs, allow, used)
        else:
            h = xat_fm_sym_name(head(ex))
            args = tail(ex)
            if (qq > 0):
                if al_equal(h, "quasiquote"):
                    return xat_fm_walk((cons([head(args), env, al_wrap((qq + 1))], rest) if pairp(args) else rest), idx, caller, defs, allow, used)
                elif (al_equal(h, "unquote") or al_equal(h, "unquote-splicing")):
                    return xat_fm_walk((cons([head(args), env, al_wrap((qq - 1))], rest) if pairp(args) else rest), idx, caller, defs, allow, used)
                else:
                    return xat_fm_walk(cons([head(ex), env, qq], cons([args, env, qq], rest)), idx, caller, defs, allow, used)
            elif (al_equal(h, "quote") or
                al_equal(h, "defmacro") or
                al_equal(h, "struct") or
                al_equal(h, "defstruct")):
                return xat_fm_walk(rest, idx, caller, defs, allow, used)
            elif al_equal(h, "quasiquote"):
                return xat_fm_walk((cons([head(args), env, 1], rest) if pairp(args) else rest), idx, caller, defs, allow, used)
            elif (al_equal(h, "def") or
                al_equal(h, "def-") or
                al_equal(h, "defun") or
                al_equal(h, "defun-local")):
                if (pairp(args) and pairp(tail(args))):
                    env2 = xat_fm_bind_params(head(tail(args)), env)
                    body = xat_fm_skip_def_sig(tail(tail(args)))
                    return xat_fm_walk(xat_fm_push_all(body, env2, 0, rest), idx, caller, defs, allow, used)
                else:
                    return xat_fm_walk(rest, idx, caller, defs, allow, used)
            elif (al_equal(h, "lambda") or al_equal(h, "fn")):
                if pairp(args):
                    env2 = xat_fm_bind_params(head(args), env)
                    return xat_fm_walk(xat_fm_push_all(tail(args), env2, 0, rest), idx, caller, defs, allow, used)
                else:
                    return xat_fm_walk(rest, idx, caller, defs, allow, used)
            elif al_equal(h, "let"):
                if pairp(args):
                    if (symbolp(head(args)) and (not (head(args) is None)) and pairp(tail(args))):
                        ln = xat_fm_sym_name(head(args))
                        lr = xat_fm_push_let(head(tail(args)), env, rest, (map_put(env, ln, True) if al_truthy(ln) else env))
                        return xat_fm_walk(xat_fm_push_all(tail(tail(args)), tail(lr), 0, head(lr)), idx, caller, defs, allow, used)
                    else:
                        lr = xat_fm_push_let(head(args), env, rest, env)
                        return xat_fm_walk(xat_fm_push_all(tail(args), tail(lr), 0, head(lr)), idx, caller, defs, allow, used)
                else:
                    return xat_fm_walk(rest, idx, caller, defs, allow, used)
            elif al_equal(h, "let*"):
                if pairp(args):
                    lr = xat_fm_push_let_star(head(args), env, rest)
                    return xat_fm_walk(xat_fm_push_all(tail(args), tail(lr), 0, head(lr)), idx, caller, defs, allow, used)
                else:
                    return xat_fm_walk(rest, idx, caller, defs, allow, used)
            elif al_equal(h, "bind"):
                if (pairp(args) and pairp(tail(args))):
                    env2 = xat_fm_bind_params(head(args), env)
                    stk1 = cons([head(tail(args)), env, 0], rest)
                    return xat_fm_walk(xat_fm_push_all(tail(tail(args)), env2, 0, stk1), idx, caller, defs, allow, used)
                else:
                    return xat_fm_walk(rest, idx, caller, defs, allow, used)
            elif al_equal(h, "cond"):
                return xat_fm_walk(xat_fm_push_cond(args, env, rest), idx, caller, defs, allow, used)
            elif al_equal(h, "case"):
                if pairp(args):
                    stk1 = cons([head(args), env, 0], xat_fm_push_case(tail(args), env, rest))
                    return xat_fm_walk(stk1, idx, caller, defs, allow, used)
                else:
                    return xat_fm_walk(rest, idx, caller, defs, allow, used)
            elif al_equal(h, "match"):
                if pairp(args):
                    stk1 = cons([head(args), env, 0], xat_fm_push_match(tail(args), env, rest))
                    return xat_fm_walk(stk1, idx, caller, defs, allow, used)
                else:
                    return xat_fm_walk(rest, idx, caller, defs, allow, used)
            elif ((not (h is None)) and (h in defs) and (not (h in env)) and (idx < defs.get(h))):
                akey = (caller + ":" + h)
                if (al_truthy(allow) and (akey in allow)):
                    return xat_fm_walk(xat_fm_push_all(args, env, 0, rest), idx, caller, defs, allow, map_put(used, akey, True))
                else:
                    return cons(
                        ("forward macro call (" + h + ") in " + caller + " (top-level form #" + str(idx) + ") before (defmacro " + h + " ...) at form #" + str(defs.get(h))),
                        used
                    )
            else:
                stk1 = (cons([head(ex), env, 0], rest) if pairp(head(ex)) else rest)
                return xat_fm_walk(xat_fm_push_all(args, env, 0, stk1), idx, caller, defs, allow, used)

# Extract a human-readable top-level caller name for diagnostics.
# local
def xat_fm_caller_name(f, idx: int) -> str:
    h = (xat_fm_sym_name(head(f)) if pairp(f) else None)
    if ((al_equal(h, "def") or
            al_equal(h, "def-") or
            al_equal(h, "defun") or
            al_equal(h, "defun-local")) and
        pairp(tail(f))):
        hdr = head(tail(f))
        if symbolp(hdr):
            return str(hdr)
        elif (pairp(hdr) and symbolp(head(hdr))):
            return str(head(hdr))
        else:
            return ("top-level#" + str(idx))
    else:
        return ("top-level#" + str(idx))

# Verify every key in `allow` was exercised by the scan so stale allowlist entries fail closed as a ratchet.
# local
def xat_fm_check_stale_allow(keys, used):
    if (keys is None):
        return None
    else:
        k = head(keys)
        if (not (k in used)):
            return ("stale forward-macro allowlist entry: " + k + " (remove from allowlist)")
        else:
            return xat_fm_check_stale_allow(tail(keys), used)

# Scan all top-level forms in order, failing on any forward macro invocation or stale allowlist entry.
# local
def xat_fm_scan_forms(forms, idx: int, defs, allow, used):
    if (forms is None):
        if al_truthy(allow):
            return xat_fm_check_stale_allow(map_keys(allow), used)
        else:
            return None
    else:
        f = head(forms)
        caller = xat_fm_caller_name(f, idx)
        wr = xat_fm_walk([[f, {}, 0]], idx, caller, defs, allow, used)
        if al_truthy(head(wr)):
            return head(wr)
        else:
            return xat_fm_scan_forms(tail(forms), al_wrap((idx + 1)), defs, allow, tail(wr))

# Run the forward-macro ordering guard with an optional allowlist (ratcheted for stale entries).
# local
def xat_fm_run_guard(raw_forms, allow):
    dr = xat_fm_collect_defs(raw_forms, 0, {})
    if (head(dr) is None):
        return tail(dr)
    elif al_num_eq(al_len(tail(dr)), 0):
        if al_truthy(allow):
            return xat_fm_check_stale_allow(map_keys(allow), {})
        else:
            return None
    else:
        return xat_fm_scan_forms(raw_forms, 0, tail(dr), allow, {})

# Phase 0 static forward-macro ordering guard (strict, zero allowlist): every call to a `defmacro` must appear
# after its `(defmacro ...)` definition so cold Stage-0 bootstrap never fails where warm Stage-2 passes.
def xat_phase0_forward_macro_guard(raw_forms):
    return xat_fm_run_guard(raw_forms, None)

# Compiler-tree wrapper for `xat-phase0-forward-macro-guard`: strictly zero waivers (`nil` allowlist).
def xat_phase0_forward_macro_guard_compiler(raw_forms):
    return xat_fm_run_guard(raw_forms, None)

# Self-check of the forward-macro ordering guard covering post-def use, forward use, lexical shadowing,
# struct/match/named-let forms, quote/quasiquote data, duplicate defmacro (top & module), and stale allowlist.
def xat_phase0_forward_macro_selfcheck():
    ok_post = "(defmacro xa-m (x) x) (def xa-f (a) (xa-m a))"
    bad_fwd = "(def xa-f (a) (xa-m a)) (defmacro xa-m (x) x)"
    ok_shadow = "(def xa-f (xa-m) (xa-m 1)) (def xa-g (x) (let ((xa-m x)) (xa-m 1))) (def xa-h (x) (let* ((xa-m x)) (xa-m 1))) (def xa-k () (lambda (xa-m) (xa-m 1))) (defmacro xa-m (x) x)"
    ok_forms = "(struct xa-s (xa-m i64)) (defstruct xa-s2 (xa-m i64)) (def xa-f (v) (match v ((Some xa-m) (xa-m 1)))) (def xa-g () (let xa-m ((n 0)) (if (= n 0) 0 (xa-m 0)))) (defmacro xa-m (x) x)"
    ok_quote = "(def xa-f () (list '(xa-m 1) `(xa-m 2))) (defmacro xa-m (x) x)"
    bad_unq = "(def xa-f () `(ok ,(xa-m 1))) (defmacro xa-m (x) x)"
    bad_dup = "(defmacro xa-m (x) x) (defmacro xa-m (x) x)"
    bad_mdup = "(module M (defmacro xa-m (x) x) (defmacro xa-m (y) y))"
    if al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_post))):
        return "forward-macro self-check: valid post-defmacro use was rejected"
    elif (xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_fwd)) is None):
        return "forward-macro self-check: forward macro call before defmacro was not caught"
    elif al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_shadow))):
        return "forward-macro self-check: lexically shadowed macro name was falsely rejected"
    elif al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_forms))):
        return "forward-macro self-check: struct/match/named-let binding was falsely rejected"
    elif al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_quote))):
        return "forward-macro self-check: quoted/quasiquoted macro name was falsely rejected"
    elif (xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_unq)) is None):
        return "forward-macro self-check: unquoted forward macro call inside quasiquote was not caught"
    elif (xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_dup)) is None):
        return "forward-macro self-check: duplicate defmacro was not caught"
    elif (xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_mdup)) is None):
        return "forward-macro self-check: duplicate defmacro inside module was not caught"
    elif (xat_fm_run_guard(xa_std_parse_lisp(ok_post), {"xa-f:xa-m": True}) is None):
        return "forward-macro self-check: stale allowlist entry was not caught"
    else:
        return None

