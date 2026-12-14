// [Alien pure view (rust) | 179 fns, 0 structs | 25 effectful]
// effects: sys-exec=3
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Verify Phase 0 auditor handles Wave T7 forms (typed lambda/bind, effect-poly def, ?/tuple/future/values) while catching bugs and non-tail recursion.
pub fn xat_phase0_t7_selfcheck() -> Val {
    let ok_src = concat("(type xa-OptInt (? i64))\n", "(type xa-PairIS (tuple i64 str))\n", "(type xa-FutInt (future i64))\n", "(type xa-MvIS (values i64 str))\n", "(struct xa-s-opt (v ?))\n", "(struct xa-s-tup (v tuple))\n", "(struct xa-s-fut (v future))\n", "(struct xa-s-val (v values))\n", "(def (xa-t7-poly a !e) ((x a) (f (fn (a) a !e))) -> a !e (funcall f x))\n", "(def (xa-t7-poly2 a !e) ((x a) (f (fn (a) a !e))) -> a (!io !e) (funcall f x))\n", "(def xa-t7-tail-bind ((x i64)) -> i64\n", "  (if (fx<= x 0) 0 (bind ((a i64)) (values (fx- x 1)) (xa-t7-tail-bind a))))\n", "(def xa-t7-use ((o (? i64)) (p (tuple i64 str)) (fut (future i64))) -> (values i64 str)\n", "  (let ((inc (lambda ((n i64) d) -> i64 (+ n d)))\n", "        (so (make-xa-s-opt o))\n", "        (st (make-xa-s-tup p))\n", "        (sf (make-xa-s-fut fut))\n", "        (sv (make-xa-s-val (values 1 2))))\n", "    (bind ((a i64) (b str)) (values (funcall inc (if (null o) 0 o) (at p 0)) (at p 1))\n", "      (mv-let ((k i64) s) (values (+ a (force fut)) b)\n", "        (let ((_keep (list so st sf sv)))\n", "          (values (xa-t7-poly k inc) s))))))\n");
    let btr = xat_audit_tail_rec(xa_std_parse_lisp(concat("(def xa-t7-nt-lam ((x i64)) -> i64 (let ((f (lambda ((y i64)) -> i64 (xa-t7-nt-lam y)))) (funcall f x)))\n", "(def xa-t7-nt-bind1 ((x i64)) -> i64 (bind ((a i64)) (values (xa-t7-nt-bind1 x)) a))\n", "(def xa-t7-nt-bind2 ((x i64)) -> i64 (bind ((a i64)) (values x) (+ 1 (xa-t7-nt-bind2 a))))\n")));
    let bst = xat_sc_audit(xa_std_parse_lisp(concat("(def xa-t7-ub-lam ((x i64)) -> i64 (funcall (lambda ((y i64)) -> i64 (+ y z)) x))\n", "(def xa-t7-ub-bind ((x i64)) -> i64 (bind ((a i64)) (values x) (+ a w)))\n", "(def xa-t7-bad-lu () (lambda ((v !vec)) (at v 0)))\n", "(def xa-t7-bad-lup () (lambda ((v (!vec i64))) (at v 0)))\n", "(def xa-t7-bad-lus () (lambda ((v \"!vec\")) (at v 0)))\n", "(def xa-t7-bad-lret () (lambda ((x i64)) -> !vec x))\n", "(def xa-t7-bad-ldup () (lambda ((x i64) x) x))\n", "(def xa-t7-bad-lnb () (lambda ((x i64)) -> i64))\n", "(def xa-t7-bad-bu () (bind ((v !vec)) (values (vec 1)) v))\n", "(def xa-t7-bad-bus () (bind ((v \"!vec\")) (values (vec 1)) v))\n", "(def xa-t7-bad-bd () (bind ((a i64) (a str)) (values 1 \"x\") a))\n", "(def (xa-t7-bad-cl a !e) ((x a)) -> a (!io missing-v) x)\n", "(type (xa-t7-bad-te !io) i64)\n", "(struct (xa-t7-bad-se !vec) (x i64))\n", "(data (xa-t7-bad-de !dyn) (xa-c i64))\n")));
    let bcap = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-cap !io) ((x i64)) x)\n"), HashMap::new());
    let buniq = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-uniq !vec) ((x i64)) x)\n"), HashMap::new());
    let bemp = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-empty !) ((x i64)) x)\n"), HashMap::new());
    let (ok_err, _ar, _names, _tnames) = xat_sc_positive("t7 positive", ok_src);
    if al_truthy(&(ok_err)) {
        ok_err
    } else if al_truthy(&(xat_missing_any(btr, vec!["xa-t7-nt-lam", "xa-t7-nt-bind1", "xa-t7-nt-bind2"]))) {
        "t7 missed non-tail self-rec in typed lambda or bind"
    } else if al_truthy(&(xat_missing_any(
        bst,
        vec!["xa-t7-ub-lam:unbound:z", "xa-t7-ub-bind:unbound:w", "xa-t7-bad-cl:unbound:missing-v"]
    ))) {
        "t7 missed unbound var in typed lambda, bind, or malformed cap list"
    } else if al_truthy(&(xat_missing_any(
        bst,
        vec![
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
    ))) {
        "t7 missed invalid typed lambda or bind form"
    } else if ((member("def:bad_hdr", bcap)).is_none() ||
        (member("def:bad_hdr", buniq)).is_none() ||
        (member("def:bad_hdr", bemp)).is_none() ||
        al_truthy(&(xat_missing_any(bst, vec!["type:bad_decl", "struct:bad_hdr", "data:bad_hdr"])))) {
        "t7 missed invalid effect/type parameter header"
    } else {
        None
    }
}

/// Verify the Phase 0 auditor reads Wave-T9A forms (typed &rest binders, typed actors (pid M), closed unions)
/// cleanly: no false static issues, arity counts only the fixed leading parameters, a variadic call with
/// any number of rest arguments passes, and under-application plus bad rest/lambda shapes are still caught.
pub fn xat_phase0_t9a_selfcheck() -> Val {
    let ok_src = concat("(type xa-t9a-u (or i64 str))\n", "(type xa-t9a-ou (? (or i64 str)))\n", "(struct xa-s-t9a (v (or i64 str)) (p (pid i64)))\n", "(def xa-t9a-pick ((x (or i64 str))) -> (or i64 str) x)\n", "(def xa-t9a-pid ((p (pid i64))) -> (pid i64) p)\n", "(def xa-t9a-rest ((a i64) &rest (xs (list i64))) -> i64 (fx+ a (len xs)))\n", "(def xa-t9a-rest-bare ((a i64) &rest xs) -> i64 (fx+ a (len xs)))\n", "(def xa-t9a-use ((n i64) (p (pid i64))) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n", "    (fx+ (xa-t9a-rest n)\n", "         (fx+ (xa-t9a-rest n n n)\n", "              (fx+ (xa-t9a-rest-bare n n)\n", "                   (fx+ (funcall f n n n)\n", "                        (len (list (xa-t9a-pick n)\n", "                                   (make-xa-s-t9a n (xa-t9a-pid p))))))))))\n");
    let bad_iss = xat_sc_audit(xa_std_parse_lisp(concat("(def xa-t9a-bad-lu () (lambda ((a i64) &rest (zs !vec)) a))\n", "(def xa-t9a-bad-ub ((a i64) &rest (zs (list i64))) (fx+ a (len qq)))\n")));
    let ba_iss = xat_sc_audit(xa_std_parse_lisp(concat("(def xa-t9a-r2 ((a i64) &rest (xs (list i64))) -> i64 a)\n", "(def xa-t9a-f1 ((a i64)) -> i64 a)\n", "(def xa-t9a-call3 ((a i64)) -> i64 (xa-t9a-r2 a a a))\n", "(def xa-t9a-call1 ((a i64)) -> i64 (xa-t9a-r2 a))\n", "(def xa-t9a-call0 () -> i64 (xa-t9a-r2))\n", "(def xa-t9a-call2 ((a i64)) -> i64 (xa-t9a-f1 a a))\n")));
    let (ok_err, ok_ar, _names, _tnames) = xat_sc_positive("t9a positive", ok_src);
    if al_truthy(&(ok_err)) {
        ok_err
    } else if (!(al_map_get_or(ok_ar, "xa-t9a-rest", -1) == 1)) {
        "t9a &rest arity must count only the fixed leading parameters"
    } else if (!(al_map_get_or(ok_ar, "xa-t9a-rest-bare", -1) == 1)) {
        "t9a bare &rest arity must count only the fixed leading parameters"
    } else if (!ok_ar.contains_key(xat_varfn_key("xa-t9a-rest"))) {
        "t9a arity table lost the variadic marker for a typed &rest def"
    } else if (!ok_ar.contains_key(xat_varfn_key("xa-t9a-rest-bare"))) {
        "t9a arity table lost the variadic marker for a bare &rest def"
    } else if ok_ar.contains_key(xat_varfn_key("xa-t9a-pick")) {
        "t9a marked a fixed-arity def as variadic"
    } else if (member("xa-t9a-bad-lu:bad_lambda", bad_iss)).is_none() {
        "t9a missed a !unique typed &rest lambda binder"
    } else if (member("xa-t9a-bad-ub:unbound:qq", bad_iss)).is_none() {
        "t9a missed an unbound variable in a typed &rest def body"
    } else if (!((member("xa-t9a-call3:arity:xa-t9a-r2", ba_iss)).is_none())) {
        "t9a flagged a valid variadic call with two rest arguments as over-application"
    } else if (!((member("xa-t9a-call1:arity:xa-t9a-r2", ba_iss)).is_none())) {
        "t9a flagged a valid variadic call with zero rest arguments as an arity error"
    } else if (member("xa-t9a-call0:arity:xa-t9a-r2", ba_iss)).is_none() {
        "t9a missed an under-applied call to a typed &rest def"
    } else if (member("xa-t9a-call2:arity:xa-t9a-f1", ba_iss)).is_none() {
        "t9a missed an over-applied call to a fixed-arity def"
    } else {
        None
    }
}

/// Verify the Phase 0 auditor handles Wave-T9B forms (effect-parameterized struct/data/type headers and
/// length-indexed vector annotations) while still catching body bugs and rejecting concrete capability binders.
pub fn xat_phase0_t9b_selfcheck() -> Val {
    let ok_src = concat("(type (xa-t9b-handler !e) (fn (i64) i64 !e))\n", "(type xa-t9b-v4 (f64-vec 4))\n", "(struct (xa-s-t9b !e) (h (fn (i64) i64 !e)) (v (f64-vec 4)))\n", "(data (xa-d-t9b !e) (xa-t9b-mk (f (fn () i64 !e))))\n", "(def (xa-t9b-run !e) ((s (xa-s-t9b !e)) (x i64)) -> i64 !e (funcall (xa-s-t9b-h s) x))\n", "(def xa-t9b-lanes ((v (f64-vec 4)) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n", "  (fx+ (f64-vec-len v) (fx+ (len w) (i64-vec-len b))))\n", "(def xa-t9b-use ((s (xa-s-t9b !io)) (v xa-t9b-v4) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n", "  (fx+ (xa-t9b-run s 1) (xa-t9b-lanes v w b)))\n");
    let bad_iss = xat_sc_audit(xa_std_parse_lisp("(def xa-t9b-bad-ub ((v (f64-vec 4))) -> i64 (fx+ (f64-vec-len v) qq))\n"));
    let bad_hdr_tnames = xat_collect_type_names_loop(
        xa_std_parse_lisp(concat("(struct (xa-s-t9b-bad !io) (x i64))\n", "(type (xa-t9b-bad-u !vec) i64)\n", "(struct (xa-s-t9b-dup !e !e) (x i64))\n")),
        None
    );
    let (ok_err, ok_ar, _names, ok_tnames) = xat_sc_positive("t9b positive", ok_src);
    if al_truthy(&(ok_err)) {
        ok_err
    } else if (member("xa-s-t9b", ok_tnames)).is_none() {
        "t9b dropped an effect-parameterized struct type name"
    } else if (member("xa-t9b-handler", ok_tnames)).is_none() {
        "t9b dropped an effect-parameterized type alias name"
    } else if (!(al_map_get_or(ok_ar, "xa-t9b-run", -1) == 2)) {
        "t9b miscounted the arity of a def taking an effect-parameterized struct"
    } else if (!(al_map_get_or(ok_ar, "xa-t9b-lanes", -1) == 3)) {
        "t9b miscounted the arity of a def taking length-indexed vector parameters"
    } else if (!(al_map_get_or(ok_ar, "make-xa-s-t9b", -1) == 2)) {
        "t9b miscounted the constructor arity of an effect-parameterized struct"
    } else if (!(al_map_get_or(ok_ar, "xa-s-t9b-h", -1) == 1)) {
        "t9b lost a field accessor of an effect-parameterized struct"
    } else if (!bad_hdr_tnames.is_none()) {
        "t9b accepted a concrete capability, uniqueness, or duplicate effect binder in a type header"
    } else if (member("xa-t9b-bad-ub:unbound:qq", bad_iss)).is_none() {
        "t9b missed an unbound variable in a length-indexed vector def body"
    } else {
        None
    }
}

/// Verify the Phase 0 auditor handles Wave-T9C forms (trait declarations, impl method clauses, and
/// trait-constrained generic def headers) while still catching body bugs, non-tail impl recursion, and
/// malformed trait/impl declarations.
/// Verify the Phase 0 auditor handles Wave T11 syntax: `int`/`num` primitive type annotations, a trait header
/// carrying `:super <spec>`, default `(def ...)` methods inside a trait body, and parameterized
/// `(impl ((a Ord)) (Ord (list a)) ...)` blocks, while still catching real bugs inside both of the new shapes.
pub fn xat_phase0_t11_selfcheck() -> Val {
    let ok_src = concat("(struct xa-t11-pi (v int))\n", "(struct xa-t11-pn (v num))\n", "(trait (xa-t11-eq a) (xa-t11-eqp ((x a) (y a)) -> bool))\n", "(trait (xa-t11-ord a) :super (xa-t11-eq a)\n", "  (xa-t11-cmp ((x a) (y a)) -> int)\n", "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n", "(impl (xa-t11-ord i64)\n", "  (def xa-t11-cmp ((x int) (y int)) -> int (fx- x y)))\n", "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n", "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int 0))\n", "(def xa-t11-scale ((x num) (k num)) -> num (* x k))\n", "(def (xa-t11-max (a xa-t11-ord)) ((x a) (y a)) -> a (if (xa-t11-lt x y) y x))\n");
    let bad_iss = xat_sc_audit(xa_std_parse_lisp(concat("(trait (xa-t11-ord a)\n", "  (xa-t11-cmp ((x a) (y a)) -> int)\n", "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n", "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n", "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int (fx+ 1 zz)))\n", "(def xa-t11-call ((x int)) -> bool (xa-t11-lt x))\n")));
    let bad_def_iss = xat_sc_audit(xa_std_parse_lisp(concat("(trait (xa-t11-bad a) :super (xa-t11-eq a)\n", "  (def xa-t11-dflt ((x a)) -> int (fx+ 1 ww)))\n")));
    let bad_tr = xat_audit_tail_rec(xa_std_parse_lisp(concat("(trait (xa-t11-num a)\n", "  (def xa-t11-dbl ((x a)) -> int (if (fx= x 0) 0 (fx+ 1 (xa-t11-dbl (fx- x 1))))))\n", "(impl ((a xa-t11-num)) (xa-t11-num (list a))\n", "  (def xa-t11-tri ((x (list a))) -> int (fx+ 1 (xa-t11-tri x))))\n")));
    let bad_decl_iss = xat_sc_audit(xa_std_parse_lisp(concat("(trait (xa-t11-bad2 a) :super (xa-t11-eq a) (xa-t11-m))\n", "(impl ((a xa-t11-bad2)) xa-t11-bad2 (def xa-t11-m ((x int)) -> int 1))\n")));
    let (ok_err, ok_ar, ok_names, ok_tnames) = xat_sc_positive("t11 positive", ok_src);
    if al_truthy(&(ok_err)) {
        ok_err
    } else if (!(al_map_get_or(ok_ar, "make-xa-t11-pi", -1) == 1)) {
        "t11 misread an `int` struct field type as a second field"
    } else if (!(al_map_get_or(ok_ar, "make-xa-t11-pn", -1) == 1)) {
        "t11 misread a `num` struct field type as a second field"
    } else if (member("xa-t11-ord", ok_tnames)).is_none() {
        "t11 dropped the type name of a trait declaring a supertrait"
    } else if (!(al_map_get_or(ok_ar, "xa-t11-cmp", -1) == 2)) {
        "t11 miscounted the declared arity of a trait method past a :super entry"
    } else if (!(al_map_get_or(ok_ar, "xa-t11-lt", -1) == 2)) {
        "t11 miscounted the arity of a trait default method"
    } else if (member("xa-t11-lt", ok_names)).is_none() {
        "t11 dropped a trait default method from the namespace audit"
    } else if ok_ar.contains_key("def") {
        "t11 registered a trait default method under the `def` keyword"
    } else if (member("xa-t11-cmp:unbound:zz", bad_iss)).is_none() {
        "t11 missed an unbound variable in a parameterized impl method body"
    } else if (member("xa-t11-call:arity:xa-t11-lt", bad_iss)).is_none() {
        "t11 missed an under-applied call to a trait default method"
    } else if (member("xa-t11-dflt:unbound:ww", bad_def_iss)).is_none() {
        "t11 missed an unbound variable in a trait default method body"
    } else if (member("xa-t11-dbl", bad_tr)).is_none() {
        "t11 missed non-tail direct self-recursion in a trait default method"
    } else if (member("xa-t11-tri", bad_tr)).is_none() {
        "t11 missed non-tail direct self-recursion in a parameterized impl method"
    } else if (member("trait:bad_hdr", bad_decl_iss)).is_none() {
        "t11 accepted a trait method signature with no parameter list past a :super entry"
    } else if (member("impl:bad_hdr", bad_decl_iss)).is_none() {
        "t11 accepted a parameterized impl with no (Trait Type) header"
    } else {
        None
    }
}

pub fn xat_phase0_t9c_selfcheck() -> Val {
    let ok_src = concat("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n", "(trait (xa-t9c-show b) (xa-t9c-shw ((x b)) -> str))\n", "(impl (xa-t9c-ord i64)\n", "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 1)))\n", "(impl (xa-t9c-show sym)\n", "  (def xa-t9c-shw ((x sym)) -> str (str x)))\n", "(def (xa-t9c-max (a xa-t9c-ord) (b xa-t9c-show) !e) ((x a) (y a) (tg b)) -> str !e\n", "  (cat (xa-t9c-shw tg) (str (if (fx> (xa-t9c-cmp x y) 0) x y))))\n");
    let bad_iss = xat_sc_audit(xa_std_parse_lisp(concat("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n", "(impl (xa-t9c-ord i64)\n", "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (fx+ x qq)))\n", "(def xa-t9c-call ((x i64)) -> i64 (xa-t9c-cmp x))\n")));
    let bad_tr = xat_audit_tail_rec(xa_std_parse_lisp(concat("(trait (xa-t9c-num a) (xa-t9c-dbl ((x a)) -> a))\n", "(impl (xa-t9c-num i64)\n", "  (def xa-t9c-dbl ((x i64)) -> i64 (if (fx= x 0) 0 (fx+ 1 (xa-t9c-dbl (fx- x 1))))))\n")));
    let bad_decl_iss = xat_sc_audit(xa_std_parse_lisp(concat("(trait xa-t9c-flat (xa-t9c-m ((x a)) -> i64))\n", "(impl xa-t9c-ord (def xa-t9c-m ((x i64)) -> i64 1))\n")));
    let mod_src = concat("(trait (xa-t9cm/ord a) (xa-t9cm/cmp ((x a) (y a)) -> i64))\n", "(struct xa-t9cm/pt (x i64))\n", "(impl (xa-t9cm/ord xa-t9cm/pt)\n", "  (def xa-t9cm/cmp ((p xa-t9cm/pt) (q xa-t9cm/pt)) -> i64\n", "    (fx- (xa-t9cm/pt-x p) (xa-t9cm/pt-x q))))\n", "(def (xa-t9cm/max (a xa-t9cm/ord)) ((x a) (y a)) -> a\n", "  (if (fx> (xa-t9cm/cmp x y) 0) x y))\n");
    let (ok_err, ok_ar, ok_names, ok_tnames) = xat_sc_positive("t9c positive", ok_src);
    let (mod_err, mod_ar, mod_names, mod_tnames) = xat_sc_positive("t9c module-scoped", mod_src);
    if al_truthy(&(ok_err)) {
        ok_err
    } else if (member("xa-t9c-ord", ok_tnames)).is_none() {
        "t9c dropped a trait declaration type name"
    } else if (!(al_map_get_or(ok_ar, "xa-t9c-cmp", -1) == 2)) {
        "t9c miscounted the declared arity of a trait method"
    } else if (!(al_map_get_or(ok_ar, "xa-t9c-max", -1) == 3)) {
        "t9c miscounted the arity of a trait-constrained generic def"
    } else if (member("xa-t9c-cmp", ok_names)).is_none() {
        "t9c dropped a trait method from the namespace audit"
    } else if al_truthy(&(mod_err)) {
        mod_err
    } else if (member("xa-t9cm/ord", mod_tnames)).is_none() {
        "t9c dropped the type name of a trait declared inside a module"
    } else if (!(al_map_get_or(mod_ar, "xa-t9cm/cmp", -1) == 2)) {
        "t9c miscounted the declared arity of a module trait method"
    } else if (!(al_map_get_or(mod_ar, "xa-t9cm/max", -1) == 2)) {
        "t9c miscounted the arity of a module constrained generic def"
    } else if (member("xa-t9cm/cmp", mod_names)).is_none() {
        "t9c dropped a module trait method from the namespace audit"
    } else if (member("xa-t9c-cmp:unbound:qq", bad_iss)).is_none() {
        "t9c missed an unbound variable in an impl method body"
    } else if (member("xa-t9c-call:arity:xa-t9c-cmp", bad_iss)).is_none() {
        "t9c missed an under-applied call to a trait method"
    } else if (member("xa-t9c-dbl", bad_tr)).is_none() {
        "t9c missed non-tail direct self-recursion in an impl method body"
    } else if (member("trait:bad_hdr", bad_decl_iss)).is_none() {
        "t9c accepted a trait declaration without a (Name a) header"
    } else if (member("impl:bad_hdr", bad_decl_iss)).is_none() {
        "t9c accepted an impl declaration without a (Trait Type) header"
    } else {
        None
    }
}

/// Phase 0 lint of the Phase 23 corpus: a missing or malformed `;; regress:` header or NAME.expected fails here, in the
/// cheap static gate, instead of only in a full corpus run. Returns nil, or the first problem found.
// !caps: !fs-ro
pub fn xat_phase0_regress_lint(rdir: Val) -> Val {
    let st = sys_stat(rdir);
    if (st.is_none() || (!((nth(2, st) & 61440) == 16384))) {
        None
    } else {
        xat_phase0_regress_lint_loop(rdir, xat_rg_collect_files(sys_readdir(rdir), None))
    }
}

/// Applies Phase 23's case checks (header prefix, strict mode list, NAME.expected) to each corpus file in turn.
// !caps: !fs-ro
pub fn xat_phase0_regress_lint_loop(rdir: Val, files: Val) -> Val {
    if files.is_none() {
        None
    } else {
        let f = head(files);
        let name = (&f[0..al_wrap((f.len() - 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        let hdr = xat_first_line(read_file(xat_path_join(rdir, f)));
        let hdr_ok = xat_startswith(hdr, ";; regress:");
        let mpos = string_find(hdr, "modes=", 0);
        let mres = if al_truthy(&(hdr_ok)) {
            xat_rg_modes_loop(
                if (mpos < 0) {
                    "o1,o2,gc64k,eval"
                } else {
                    (&hdr[al_wrap((mpos + 6))..hdr.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                },
                None
            )
        } else {
            cons(None, None)
        };
        if (!al_truthy(&(hdr_ok))) {
            concat(f, ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '", xat_trunc(hdr, 80), "')")
        } else if (!head(mres).is_none()) {
            concat(f, ": bad header modes: ", head(mres))
        } else if tail(mres).is_none() {
            concat(f, ": no modes would execute")
        } else if (!(al_truthy(&(xat_stat_exists(xat_path_join(rdir, concat(name, ".expected"))))))) {
            concat(f, ": missing ", name, ".expected")
        } else {
            xat_phase0_regress_lint_loop(rdir, tail(files))
        }
    }
}

/// Map the Phase 0 `--dir` source directory to its checkout root (`.` for a bare relative `src`).
pub fn xat_sl_root(dir: Val) -> Val {
    let d = (&dir[0..xat_strip_trailing_slash(dir, dir.len())] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
    if al_truthy(&(xat_contains(d, "/"))) {
        xat_dirname(d)
    } else {
        "."
    }
}

/// Return the smaller of two fixnum indices.
// local
fn xat_sl_min(a: Val, b: Val) -> Val {
    if (a < b) {
        a
    } else {
        b
    }
}

/// Return the next index >= i of byte b (n when absent), reusing a cached hit p that is still at or past i.
// local
fn xat_sl_next(s: Val, i: Val, n: Val, b: Val, p: Val) -> Val {
    if (p >= i) {
        p
    } else {
        let q = bytes_find_byte(s, i, b);
        if (q < 0) {
            n
        } else {
            q
        }
    }
}

/// Recognize the shared reader's atom delimiters: whitespace, `"`, `'`, `(`, `)`, `,`, `;` and backtick.
// local
fn xat_sl_delim_p(cc: Val) -> Val {
    (
        (cc == 32) ||
        (
            (cc == 10) ||
            (
                (cc == 9) ||
                (
                    (cc == 13) ||
                    (
                        (cc == 34) ||
                        ((cc == 39) || ((cc == 40) || ((cc == 41) || ((cc == 44) || ((cc == 59) || (cc == 96))))))
                    )
                )
            )
        )
    )
}

/// Count the run of backslashes ending just before index q, stopping at lo.
// local
fn xat_sl_bs_run(s: Val, q: Val, lo: Val, k: Val) -> Val {
    if ((q > lo) && (al_at(s, al_wrap((q - 1))) == 92)) {
        xat_sl_bs_run(s, al_wrap((q - 1)), lo, al_wrap((k + 1)))
    } else {
        k
    }
}

/// Return the index just past the closing `term` of a `"..."` or `|...|` body starting at lo; a `term` preceded by an
/// odd backslash run is escaped (the shared reader's backslash-escapes-next-byte rule). -1 when unterminated.
// local
fn xat_sl_delim_end(s: Val, i: Val, lo: Val, term: Val) -> Val {
    let q = bytes_find_byte(s, i, term);
    if (q < 0) {
        -1
    } else if ((xat_sl_bs_run(s, q, lo, 0) & 1) == 0) {
        al_wrap((q + 1))
    } else {
        xat_sl_delim_end(s, al_wrap((q + 1)), lo, term)
    }
}

/// Report whether a `|` at m opens a quoted symbol: only at a token start (after a delimiter, a `,@` prefix, or the
/// end le of the previous string or `|sym|` token), since the reader keeps a mid-atom `|` inside the atom.
// local
fn xat_sl_bar_start_p(s: Val, m: Val, le: Val) -> Val {
    if (m == 0) {
        true
    } else {
        if (m == le) {
            true
        } else {
            al_or(
                xat_sl_delim_p(al_at(s, al_wrap((m - 1)))),
                || ((m >= 2) && ((al_at(s, al_wrap((m - 1))) == 64) && (al_at(s, al_wrap((m - 2))) == 44)))
            )
        }
    }
}

/// Return the index just past the `)` closing the list being skipped at the given depth, hopping between cached next
/// `(` po, `)` pc, `"` pq, `;` ps and `|` pb hits (each the first at or after the cursor, n when absent); -1 when
/// unterminated. Parens refresh only their own cache; xat-sl-skip-rare handles the reader's other tokens.
// local
fn xat_sl_skip(s: Val, n: Val, depth: Val, po: Val, pc: Val, pq: Val, ps: Val, pb: Val, le: Val) -> Val {
    let m = xat_sl_min(xat_sl_min(xat_sl_min(po, pc), xat_sl_min(pq, ps)), pb);
    if (m >= n) {
        -1
    } else if (m == po) {
        let q = bytes_find_byte(s, al_wrap((m + 1)), 40);
        xat_sl_skip(s, n, al_wrap((depth + 1)), (if (q < 0) { n } else { q }), pc, pq, ps, pb, le)
    } else if (m == pc) {
        if (depth == 1) {
            al_wrap((m + 1))
        } else {
            let q = bytes_find_byte(s, al_wrap((m + 1)), 41);
            xat_sl_skip(s, n, al_wrap((depth - 1)), po, (if (q < 0) { n } else { q }), pq, ps, pb, le)
        }
    } else {
        xat_sl_skip_rare(s, m, n, depth, po, pc, pq, ps, pb, le)
    }
}

/// Handle a `;` comment, a `"..."` string, or a `|` (a quoted symbol only at a token start) at m inside a skipped
/// list, then resume xat-sl-skip with every stale cache refreshed past the consumed token.
// local
fn xat_sl_skip_rare(s: Val, m: Val, n: Val, depth: Val, po: Val, pc: Val, pq: Val, ps: Val, pb: Val, le: Val) -> Val {
    let c = al_at(s, m);
    let m1 = al_wrap((m + 1));
    let e = (if (c == 59) { {
        let nl = bytes_find_byte(s, m1, 10);
        if (nl < 0) {
            -1
        } else {
            al_wrap((nl + 1))
        }
    } } else { (if ((c == 124) && (!(al_truthy(&(xat_sl_bar_start_p(s, m, le)))))) { m1 } else { xat_sl_delim_end(s, m1, m1, c) }) });
    if (e < 0) {
        -1
    } else {
        xat_sl_skip(s, n, depth, xat_sl_next(s, e, n, 40, po), xat_sl_next(s, e, n, 41, pc), xat_sl_next(s, e, n, 34, pq), xat_sl_next(s, e, n, 59, ps), xat_sl_next(s, e, n, 124, pb), (if ((c == 34) || ((c == 124) && (!(e == m1)))) { e } else { le }))
    }
}

/// Skip the rest of a list from body index i (depth 1), where le is the end of a just-read string or `|sym|` token.
// local
fn xat_sl_skip_from(s: Val, i: Val, n: Val, le: Val) -> Val {
    xat_sl_skip(s, n, 1, xat_sl_next(s, i, n, 40, -1), xat_sl_next(s, i, n, 41, -1), xat_sl_next(s, i, n, 34, -1), xat_sl_next(s, i, n, 59, -1), xat_sl_next(s, i, n, 124, -1), le)
}

/// Skip whitespace and `;` line comments from i, returning the next datum index (n at EOF).
// local
fn xat_sl_ws(s: Val, i: Val, n: Val) -> Val {
    let j = bytes_skip_ws(s, i);
    if ((j < n) && (al_at(s, j) == 59)) {
        let e = bytes_find_byte(s, j, 10);
        if (e < 0) {
            n
        } else {
            xat_sl_ws(s, al_wrap((e + 1)), n)
        }
    } else {
        j
    }
}

/// Return the index just past the datum at i (after any `'`, backtick, `,` or `,@` prefixes), or -1 when it is missing
/// or unterminated.
// local
fn xat_sl_skip_datum(s: Val, i: Val, n: Val) -> Val {
    let j = xat_sl_ws(s, i, n);
    if (j >= n) {
        -1
    } else {
        let c = al_at(s, j);
        let j1 = al_wrap((j + 1));
        if (c == 40) {
            xat_sl_skip_from(s, j1, n, -1)
        } else if (c == 41) {
            -1
        } else if ((c == 35) && (j1 < n) && (al_at(s, j1) == 40)) {
            xat_sl_skip_from(s, al_wrap((j + 2)), n, -1)
        } else if ((c == 39) || (c == 96)) {
            xat_sl_skip_datum(s, j1, n)
        } else if (c == 44) {
            xat_sl_skip_datum(s, (if ((j1 < n) && (al_at(s, j1) == 64)) { al_wrap((j + 2)) } else { j1 }), n)
        } else if ((c == 34) || (c == 124)) {
            xat_sl_delim_end(s, j1, j1, c)
        } else {
            bytes_scan_atom(s, j)
        }
    }
}

/// Read the symbol at i (bare atom or unescaped `|sym|`) as `(values text end)`; text is nil for any other datum.
// local
fn xat_sl_token(s: Val, i: Val, n: Val) -> Val {
    let j = xat_sl_ws(s, i, n);
    if (j >= n) {
        (None, j)
    } else {
        let c = al_at(s, j);
        if (c == 124) {
            let (ni, sv) = xa_std_read_delimited(s, al_wrap((j + 1)), n, 124);
            if ni.is_none() {
                (None, n)
            } else {
                (sv, ni)
            }
        } else if al_truthy(&(xat_sl_delim_p(c))) {
            (None, j)
        } else {
            let e = bytes_scan_atom(s, j);
            ((&s[j..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */), e)
        }
    }
}

/// Recognize the definition heads the fn cap applies to (`def`, `def-`, `defun`, `defun-local`, `defmacro`).
// local
fn xat_sl_def_head_p(h: Val) -> Val {
    (
        (h == "def") ||
        ((h == "def-") || ((h == "defun") || ((h == "defun-local") || (h == "defmacro"))))
    )
}

/// Return the name after a definition head, also inside a generic `(name a !e)` header, or nil.
// local
fn xat_sl_def_name(s: Val, i: Val, n: Val) -> Val {
    let j = xat_sl_ws(s, i, n);
    let (nm, _e) = xat_sl_token(s, (if ((j < n) && (al_at(s, j) == 40)) { al_wrap((j + 1)) } else { j }), n);
    nm
}

/// Parse an `impl` header at i into `(values trait types end)` (trait nil when malformed): the concrete
/// `(Trait T1 ... Tn)` or, for a parameterized `(impl (vars ...) (Trait P1 ... Pn) ...)`, the trait application after
/// the variable list (the shared Wave-T15 rule: the second element is a list headed by a symbol that is no
/// definition keyword and no keyword). Each target keeps its raw source text, the tuple space-joined, so distinct
/// instantiations never share a scope and a single-target key reads exactly as before.
// local
fn xat_sl_impl_hdr(s: Val, i: Val, n: Val) -> Val {
    let j = xat_sl_ws(s, i, n);
    if ((j >= n) || (!(al_at(s, j) == 40))) {
        (None, None, j)
    } else {
        let xe = xat_sl_skip_datum(s, j, n);
        let k = (if (xe < 0) { n } else { xat_sl_ws(s, xe, n) });
        if al_truthy(&(xat_sl_pimpl_y_p(s, k, n))) {
            xat_sl_hdr_list(s, k, n)
        } else {
            xat_sl_hdr_list(s, j, n)
        }
    }
}

/// Report whether the datum at k is a list headed by a symbol that is no definition keyword (by base name) and no
/// keyword: the trait application of a parameterized impl.
// local
fn xat_sl_pimpl_y_p(s: Val, k: Val, n: Val) -> Val {
    if (k < n) {
        if (al_at(s, k) == 40) {
            {
                let (h, _he) = xat_sl_token(s, al_wrap((k + 1)), n);
                (
                    (!h.is_none()) &&
                    (
                        (h.len() > 0) &&
                        (
                            (!(al_at(h, 0) == 58)) &&
                            (!al_truthy(&(xat_sl_def_head_p(string_downcase(xat_sl_base_name(h))))))
                        )
                    )
                )
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// Base name of a possibly module-qualified symbol text: everything after its last `/`.
// local
fn xat_sl_base_name(h: Val) -> Val {
    let sl = xat_sl_last_slash(h, 0, -1);
    if (sl < 0) {
        h
    } else {
        (&h[al_wrap((sl + 1))..h.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Index of the last `/` of a string, or -1.
// local
fn xat_sl_last_slash(h: Val, i: Val, best: Val) -> Val {
    if (i >= h.len()) {
        best
    } else if (al_at(h, i) == 47) {
        xat_sl_last_slash(h, al_wrap((i + 1)), i)
    } else {
        xat_sl_last_slash(h, al_wrap((i + 1)), best)
    }
}

/// Read the trait application list at j as `(values trait "T1 ... Tn" end)`, trait nil when malformed or empty.
// local
fn xat_sl_hdr_list(s: Val, j: Val, n: Val) -> Val {
    let (tr, te) = xat_sl_token(s, al_wrap((j + 1)), n);
    if tr.is_none() {
        (None, None, j)
    } else {
        xat_sl_hdr_tys(s, te, n, tr, None, j)
    }
}

/// Collect the raw target texts of a trait application up to its `)`.
// local
fn xat_sl_hdr_tys(s: Val, i: Val, n: Val, tr: Val, acc: Val, j0: Val) -> Val {
    let k = xat_sl_ws(s, i, n);
    if (k >= n) {
        (None, None, j0)
    } else if (al_at(s, k) == 41) {
        if acc.is_none() {
            (None, None, j0)
        } else {
            (tr, string_join(reverse(acc), " "), al_wrap((k + 1)))
        }
    } else {
        let ke = xat_sl_skip_datum(s, k, n);
        if (ke < 0) {
            (None, None, j0)
        } else {
            xat_sl_hdr_tys(s, ke, n, tr, cons((&s[k..ke] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc), j0)
        }
    }
}

/// Classify the list at j by its head: a definition is recorded as `(vec scope name start end)` and skipped whole (so
/// quoted templates inside it never count), `module`/`impl` bodies are walked at their allowed depth, and any other list
/// is skipped; returns `(values end acc err)`.
// local
fn xat_sl_form(s: Val, j: Val, n: Val, mode: Val, scope: Val, mname: Val, acc: Val) -> Val {
    let (head_2, he) = xat_sl_token(s, al_wrap((j + 1)), n);
    let h = (if head_2.is_none() { "" } else { string_downcase(head_2) });
    if al_truthy(&(xat_sl_def_head_p(h))) {
        let e = xat_sl_skip_from(s, he, n, he);
        if (e < 0) {
            (n, acc, "unterminated definition")
        } else {
            let nm = xat_sl_def_name(s, he, n);
            (e, (if nm.is_none() { acc } else { cons(vec![scope, string_downcase(nm), j, e], acc) }), None)
        }
    } else if ((mode == 0) && (h == "module")) {
        let (mn, me) = xat_sl_token(s, he, n);
        if mn.is_none() {
            xat_sl_skip_list(s, j, n, acc)
        } else {
            xat_sl_body(s, me, n, 1, format_sexp(vec![sym("mod"), mn]), mn, acc)
        }
    } else if ((mode < 2) && (h == "impl")) {
        let (tr, ty, ie) = xat_sl_impl_hdr(s, he, n);
        if tr.is_none() {
            xat_sl_skip_list(s, j, n, acc)
        } else if (mode == 0) {
            xat_sl_body(s, ie, n, 2, format_sexp(vec![sym("impl"), tr, ty]), mname, acc)
        } else {
            xat_sl_body(s, ie, n, 3, format_sexp(vec![sym("mod-impl"), mname, tr, ty]), mname, acc)
        }
    } else {
        xat_sl_skip_list(s, j, n, acc)
    }
}

/// Skip the uninteresting list opening at j, returning `(values end acc err)`.
// local
fn xat_sl_skip_list(s: Val, j: Val, n: Val, acc: Val) -> Val {
    let e = xat_sl_skip_from(s, al_wrap((j + 1)), n, -1);
    if (e < 0) {
        (n, acc, "unterminated list")
    } else {
        (e, acc, None)
    }
}

/// Walk a form sequence from i (mode 0 top level to EOF; 1 module, 2 impl, 3 module impl bodies ending at their `)`),
/// collecting definitions onto acc; returns `(values end acc err)`.
// local
fn xat_sl_body(s: Val, i: Val, n: Val, mode: Val, scope: Val, mname: Val, acc: Val) -> Val {
    let j = xat_sl_ws(s, i, n);
    if (j >= n) {
        (n, acc, (if (mode == 0) { None } else { concat("unterminated ", scope, " body") }))
    } else {
        let c = al_at(s, j);
        if (c == 41) {
            if (mode == 0) {
                (j, acc, "unbalanced ')'")
            } else {
                (al_wrap((j + 1)), acc, None)
            }
        } else if (c == 40) {
            let (e, acc2, err) = xat_sl_form(s, j, n, mode, scope, mname, acc);
            if err.is_none() {
                xat_sl_body(s, e, n, mode, scope, mname, acc2)
            } else {
                (j, acc2, err)
            }
        } else {
            let e = xat_sl_skip_datum(s, j, n);
            if (e < 0) {
                (j, acc, "unterminated datum")
            } else {
                xat_sl_body(s, e, n, mode, scope, mname, acc)
            }
        }
    }
}

/// Count LF bytes in s[i, lim) by hopping between hits, accumulating onto acc.
// local
fn xat_sl_count_nl(s: Val, i: Val, lim: Val, acc: Val) -> Val {
    let q = bytes_find_byte(s, i, 10);
    if ((q < 0) || (q >= lim)) {
        acc
    } else {
        xat_sl_count_nl(s, al_wrap((q + 1)), lim, al_wrap((acc + 1)))
    }
}

/// Physical line count with `wc -l` semantics plus one for a non-empty final line lacking its LF.
pub fn xat_sl_loc(s: Val) -> Val {
    let n = s.len();
    let k = xat_sl_count_nl(s, 0, n, 0);
    if ((n > 0) && (!(al_at(s, al_wrap((n - 1))) == 10))) {
        al_wrap((k + 1))
    } else {
        k
    }
}

/// Scan one source text into `(values defs err)` with defs in source order, skipping a line-0 `#!` like the reader.
pub fn xat_sl_scan_defs(s: Val) -> Val {
    let n = s.len();
    let e0 = if ((n >= 2) && al_truthy(&(string_eq_at(s, 0, "#!")))) {
        bytes_find_byte(s, 0, 10)
    } else {
        0
    };
    let i0 = (if (e0 < 0) { n } else { e0 });
    let (e, acc, err) = xat_sl_body(s, i0, n, 0, "top", "", None);
    (reverse(acc), if err.is_none() {
        None
    } else {
        concat(err, " near line ", (al_wrap((xat_sl_count_nl(s, 0, xat_sl_min(e, n), 0) + 1))).to_string())
    })
}

/// Attach line facts to ordered definitions with one forward LF cursor: each becomes `(vec scope name line span w)`,
/// where w is the docblock waiver state (0, 1, or an error string) when wok says the text has a waiver marker.
// local
fn xat_sl_spans(s: Val, defs: Val, pos: Val, line: Val, wok: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let st = d[2];
        let cl = al_wrap((d[3] - 1));
        let l1 = xat_sl_count_nl(s, pos, st, line);
        let l2 = xat_sl_count_nl(s, st, cl, l1);
        xat_sl_spans(s, tail(defs), cl, l2, wok, cons(
            vec![
                d[0],
                d[1],
                al_wrap((l1 + 1)),
                al_wrap((al_wrap((l2 - l1)) + 1)),
                (if al_truthy(&(wok)) { xat_sl_waiver(s, st) } else { 0 })
            ],
            acc
        ))
    }
}

/// Pure per-file facts for the lint fold (run in parallel): `(vec path loc scan-err defs)` with spanned definitions.
// local
fn xat_sl_file_facts(src: Val) -> Val {
    let path = head(src);
    let s = tail(src);
    let loc = xat_sl_loc(s);
    let (defs, err) = xat_sl_scan_defs(s);
    if err.is_none() {
        vec![path, loc, None, xat_sl_spans(s, defs, 0, 0, xat_contains(s, "lint:allow-long-fn"), None)]
    } else {
        vec![path, loc, err, None]
    }
}

/// Return the index of the first byte of the line containing p.
// local
fn xat_sl_line_start(s: Val, p: Val) -> Val {
    if (p <= 0) {
        0
    } else if (al_at(s, al_wrap((p - 1))) == 10) {
        p
    } else {
        xat_sl_line_start(s, al_wrap((p - 1)))
    }
}

/// Report whether s[i, j) holds only spaces and tabs.
// local
fn xat_sl_blank_p(s: Val, i: Val, j: Val) -> Val {
    if (i >= j) {
        true
    } else if ((al_at(s, i) == 32) || (al_at(s, i) == 9)) {
        xat_sl_blank_p(s, al_wrap((i + 1)), j)
    } else {
        None
    }
}

/// Walk the contiguous `;;` docblock ending just above line start ls (a blank or code line ends it); returns found
/// (0 none, 1 waived) or an error string for a waiver marker without a reason.
// local
fn xat_sl_doc_waiver(s: Val, ls: Val, found: Val) -> Val {
    if (ls <= 0) {
        found
    } else {
        let ps = xat_sl_line_start(s, al_wrap((ls - 1)));
        let ln = xat_trim((&s[ps..al_wrap((ls - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if (!(al_truthy(&(xat_startswith(ln, ";;"))))) {
            found
        } else if al_truthy(&(xat_startswith(ln, ";; lint:allow-long-fn"))) {
            let rest = (&ln[21..ln.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if ((xat_trim(rest) == "") || (!(al_truthy(&(xat_is_ws_cc(al_at(rest, 0))))))) {
                "`;; lint:allow-long-fn` waiver needs a non-empty reason"
            } else {
                xat_sl_doc_waiver(s, ps, 1)
            }
        } else {
            xat_sl_doc_waiver(s, ps, found)
        }
    }
}

/// Waiver state of the definition starting at p: its `(` must lead its line so the adjacent docblock attaches.
// local
fn xat_sl_waiver(s: Val, p: Val) -> Val {
    let ls = xat_sl_line_start(s, p);
    if al_truthy(&(xat_sl_blank_p(s, ls, p))) {
        xat_sl_doc_waiver(s, ls, 0)
    } else {
        0
    }
}

/// File LOC cap for a repo-relative path: 2,000 under lib/, 3,000 under src/ and tools/.
// local
fn xat_sl_file_cap(p: Val) -> Val {
    if al_truthy(&(xat_startswith(p, "lib/"))) {
        2000
    } else {
        3000
    }
}

/// Report whether a ratchet path is canonical: relative, `.aln`, under src/, tools/ or lib/, with no `./`, `..` or `//`.
// local
fn xat_sl_canon_path_p(p: Val) -> Val {
    if stringp(p) {
        if (p.len() > 4) {
            if al_truthy(&(xat_endswith(p, ".aln"))) {
                if al_truthy(&(al_or(
                        xat_startswith(p, "src/"),
                        || al_or(xat_startswith(p, "tools/"), || xat_startswith(p, "lib/"))
                    ))) {
                    (
                        (!(al_truthy(&(xat_contains(p, "//"))))) &&
                        ((!(al_truthy(&(xat_contains(p, "/./"))))) && (!(al_truthy(&(xat_contains(p, ".."))))))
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
}

/// Report whether every element of a proper list is a string.
// local
fn xat_sl_all_str_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (pairp(xs) && stringp(head(xs))) {
        xat_sl_all_str_p(tail(xs))
    } else {
        None
    }
}

/// Validate a ratchet scope datum (`top`, `(mod M)`, `(impl T Ty)`, `(mod-impl M T Ty)`, string fields) and return its
/// canonical printed text (the same text the scanner builds), or nil.
// local
fn xat_sl_scope_text(sc: Val) -> Val {
    if symbolp(sc) {
        if (sc.to_string() == "top") {
            "top"
        } else {
            None
        }
    } else if (pairp(sc) && symbolp(head(sc)) && al_truthy(&(xat_sl_all_str_p(tail(sc))))) {
        let h = head(sc).to_string();
        let k = xat_list_len(tail(sc));
        if (((h == "mod") && (k == 1)) || ((h == "impl") && (k == 2)) || ((h == "mod-impl") && (k == 3))) {
            format_sexp(sc)
        } else {
            None
        }
    } else {
        None
    }
}

/// Report whether x is an integer limit in (lo, 10^9].
// local
fn xat_sl_limit_p(x: Val, lo: Val) -> Val {
    (numberp(x) && ((!f64p(x)) && ((x > lo) && (x <= 1000000000))))
}

/// Join the path, scope text and lowercase name of a definition into its ratchet map key.
// local
fn xat_sl_key(path: Val, scope: Val, name: Val) -> Val {
    concat(path, "\t", scope, "\t", name)
}

/// Validate `(files ...)` entries `("path" ceiling)` into `(values err fmap order)`, rejecting non-canonical paths,
/// duplicates and ceilings that do not exceed the path's file cap.
// local
fn xat_sl_parse_files(es: Val, fmap: Val, order: Val) -> Val {
    if es.is_none() {
        (None, fmap, reverse(order))
    } else {
        let e = head(es);
        let txt = format_sexp(e);
        let ok = if pairp(e) {
            if (xat_list_len(e) == 2) {
                (if al_truthy(&(xat_sl_canon_path_p(head(e)))) { xat_sl_limit_p(nth(1, e), 0) } else { None })
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(ok))) {
            (concat("bad (files ...) entry ", txt, " (want (\"<canonical path>\" <positive ceiling>))"), fmap, order)
        } else if fmap.contains_key(head(e)) {
            (concat("duplicate (files ...) entry ", txt), fmap, order)
        } else if (nth(1, e) <= xat_sl_file_cap(head(e))) {
            (concat("(files ...) entry ", txt, " is within the ", xat_sl_file_cap(head(e)).to_string(), "-LOC cap; remove it"), fmap, order)
        } else {
            xat_sl_parse_files(tail(es), map_put(fmap, head(e), nth(1, e)), cons(head(e), order))
        }
    }
}

/// Validate `(funcs ...)` entries `("path" scope "name" ceiling)` into `(values err fnmap order)`, rejecting bad scopes,
/// non-lowercase names, duplicate keys and ceilings that do not exceed the 150-LOC fn cap.
// local
fn xat_sl_parse_funcs(es: Val, fnmap: Val, order: Val) -> Val {
    if es.is_none() {
        (None, fnmap, reverse(order))
    } else {
        let e = head(es);
        let txt = format_sexp(e);
        let ok = if pairp(e) {
            if (xat_list_len(e) == 4) {
                if al_truthy(&(xat_sl_canon_path_p(head(e)))) {
                    if (!((xat_sl_scope_text(nth(1, e))).is_none())) {
                        if stringp(nth(2, e)) {
                            if ((nth(2, e)).len() > 0) {
                                (if (nth(2, e) == string_downcase(nth(2, e))) { xat_sl_limit_p(nth(3, e), 0) } else { None })
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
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
        let key = if al_truthy(&(ok)) {
            xat_sl_key(head(e), xat_sl_scope_text(nth(1, e)), nth(2, e))
        } else {
            ""
        };
        if (!al_truthy(&(ok))) {
            (concat("bad (funcs ...) entry ", txt, " (want (\"<canonical path>\" <scope> \"<lowercase name>\" <ceiling>))"), fnmap, order)
        } else if fnmap.contains_key(key) {
            (concat("duplicate (funcs ...) entry ", txt), fnmap, order)
        } else if (nth(3, e) <= 150) {
            (concat("(funcs ...) entry ", txt, " is within the 150-LOC fn cap; remove it"), fnmap, order)
        } else {
            xat_sl_parse_funcs(tail(es), map_put(fnmap, key, nth(3, e)), cons(vec![key, txt, nth(3, e), head(e)], order))
        }
    }
}

/// Report whether form f is a list headed by the symbol named h.
// local
fn xat_sl_head_p(f: Val, h: Val) -> Val {
    (pairp(f) && (symbolp(head(f)) && (head(f).to_string() == h)))
}

/// Parse and validate tools/size_ratchet.sexp text into a state map (`max-waivers`, `fmap`, `forder`, `fnmap`,
/// `fnorder`) or an error string, enforcing the exact `(size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...))`
/// shape with the fixed caps.
pub fn xat_sl_parse_ratchet(txt: Val) -> Val {
    let r = xa_std_parse_lisp_try(txt);
    if (!(al_eq(r[0], sym("ok")))) {
        concat("tools/size_ratchet.sexp: unreadable: ", r[1])
    } else {
        let forms = r[1];
        let f = (if (pairp(forms) && tail(forms).is_none()) { head(forms) } else { None });
        let ok = if al_truthy(&(xat_sl_head_p(f, "size-ratchet"))) {
            if (xat_list_len(f) == 5) {
                if al_truthy(&(xat_sl_head_p(nth(1, f), "caps"))) {
                    if al_truthy(&(xat_sl_head_p(nth(2, f), "max-waivers"))) {
                        if al_truthy(&(xat_sl_head_p(nth(3, f), "files"))) {
                            xat_sl_head_p(nth(4, f), "funcs")
                        } else {
                            None
                        }
                    } else {
                        None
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
        let mw = (if al_truthy(&(ok)) { nth(2, f) } else { None });
        if (!al_truthy(&(ok))) {
            "tools/size_ratchet.sexp: want exactly one (size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...)) form"
        } else if (!(format_sexp(nth(1, f)) == "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))")) {
            "tools/size_ratchet.sexp: (caps ...) must stay exactly (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))"
        } else if (!((xat_list_len(mw) == 2) && al_truthy(&(xat_sl_limit_p(nth(1, mw), -1))))) {
            "tools/size_ratchet.sexp: want (max-waivers <non-negative integer>)"
        } else {
            let (e1, fmap, forder) = xat_sl_parse_files(tail(nth(3, f)), HashMap::new(), None);
            let (e2, fnmap, fnorder) = if e1.is_none() {
    xat_sl_parse_funcs(tail(nth(4, f)), HashMap::new(), None)
} else {
    (None, None, None)
};
            if (!e1.is_none()) {
                concat("tools/size_ratchet.sexp: ", e1)
            } else if (!e2.is_none()) {
                concat("tools/size_ratchet.sexp: ", e2)
            } else {
                let m = map_put(HashMap::new(), "max-waivers", nth(1, mw));
                let m_2 = map_put(m, "fmap", fmap);
                let m_3 = map_put(m_2, "forder", forder);
                let m_4 = map_put(m_3, "fnmap", fnmap);
                map_put(m_4, "fnorder", fnorder)
            }
        }
    }
}

/// Push one violation onto the lint state's error list.
// local
fn xat_sl_err(st: Val, msg: Val) -> Val {
    map_put(st, "errs", cons(msg, st.get("errs")))
}

/// Check one definition: waiver accounting, ratcheted keys (max span recorded for the final pass, looked up only in
/// files with funcs entries) and the fn cap.
// local
fn xat_sl_check_def(st: Val, path: Val, d: Val, rat: Val) -> Val {
    let scope = d[0];
    let nm = d[1];
    let span = d[3];
    let wr = d[4];
    let w = (if stringp(wr) { 0 } else { wr });
    let key = (if al_truthy(&(rat)) { xat_sl_key(path, scope, nm) } else { "" });
    let st_2 = (if (w == 1) { map_put(st, "waivers", al_wrap((st.get("waivers") + 1))) } else { st });
    if stringp(wr) {
        xat_sl_err(st_2, concat(path, ":", d[2].to_string(), " ", scope, " \"", nm, "\": ", wr))
    } else if (al_truthy(&(rat)) && st_2.get("fnmap").contains_key(key)) {
        let fs = st_2.get("fspan");
        map_put(st_2, "fspan", map_put(fs, key, (if (w == 1) { -1 } else { (if fs.contains_key(key) { xat_sl_max_span(fs.get(key), span) } else { span }) })))
    } else if ((span > 150) && (w == 0)) {
        xat_sl_err(st_2, concat(path, ":", d[2].to_string(), " ", scope, " \"", nm, "\": ", span.to_string(), " LOC exceeds the 150-LOC fn cap (decompose it into named helpers;", " tools/size_ratchet.sexp admits no new exemptions)"))
    } else {
        st_2
    }
}

/// Combine two recorded spans for a duplicated key, keeping the waiver sentinel -1 sticky.
// local
fn xat_sl_max_span(a: Val, b: Val) -> Val {
    if (a < 0) {
        a
    } else if (a > b) {
        a
    } else {
        b
    }
}

/// Fold xat-sl-check-def over a file's definitions.
// local
fn xat_sl_check_defs(st: Val, path: Val, ds: Val, rat: Val) -> Val {
    if ds.is_none() {
        st
    } else {
        xat_sl_check_defs(xat_sl_check_def(st, path, head(ds), rat), path, tail(ds), rat)
    }
}

/// Fold one file's facts: record ratcheted file LOC, flag new over-cap files and scan errors, then check definitions.
// local
fn xat_sl_check_file(st: Val, f: Val) -> Val {
    let path = f[0];
    let loc = f[1];
    let cap = xat_sl_file_cap(path);
    let st_2 = map_put(st, "nfiles", al_wrap((st.get("nfiles") + 1)));
    let st_3 = (if st_2.get("fmap").contains_key(path) { map_put(st_2, "floc", map_put(st_2.get("floc"), path, loc)) } else { (if (loc > cap) { xat_sl_err(st_2, concat(path, ": ", loc.to_string(), " LOC exceeds the ", cap.to_string(), "-LOC file cap (split it; tools/size_ratchet.sexp admits no new exemptions)")) } else { st_2 }) });
    if (!f[2].is_none()) {
        xat_sl_err(st_3, concat(path, ": size-lint scanner: ", f[2]))
    } else {
        xat_sl_check_defs(map_put(st_3, "ndefs", al_wrap((st_3.get("ndefs") + xat_list_len(f[3])))), path, f[3], st_3.get("fnpaths").contains_key(path))
    }
}

/// Final pass over `(files ...)` entries in ratchet order: stale, now-under-cap, and over-ceiling checks.
// local
fn xat_sl_final_files(st: Val, ps: Val) -> Val {
    if ps.is_none() {
        st
    } else {
        let p = head(ps);
        let c = st.get("fmap").get(p);
        let cap = xat_sl_file_cap(p);
        let fl = st.get("floc");
        let st_2 = (if (!fl.contains_key(p)) { xat_sl_err(st, concat("stale tools/size_ratchet.sexp (files ...) entry ", p, ": file not found; remove it")) } else { (if (fl.get(p) <= cap) { xat_sl_err(st, concat(p, ": ", fl.get(p).to_string(), " LOC is now within the ", cap.to_string(), "-LOC cap; remove its (files ...) entry from tools/size_ratchet.sexp")) } else { (if (fl.get(p) > c) { xat_sl_err(st, concat(p, ": ", fl.get(p).to_string(), " LOC exceeds its tools/size_ratchet.sexp ceiling ", c.to_string(), " (ceilings only ratchet down)")) } else { st }) }) });
        xat_sl_final_files(st_2, tail(ps))
    }
}

/// Final pass over `(funcs ...)` entries in ratchet order: stale, waived, now-under-cap, and over-ceiling checks.
// local
fn xat_sl_final_funcs(st: Val, es: Val) -> Val {
    if es.is_none() {
        st
    } else {
        let e = head(es);
        let key = e[0];
        let txt = e[1];
        let c = e[2];
        let fs = st.get("fspan");
        let sp = (if fs.contains_key(key) { fs.get(key) } else { 0 });
        let st_2 = (if (!fs.contains_key(key)) { xat_sl_err(st, concat("stale tools/size_ratchet.sexp (funcs ...) entry ", txt, ": definition not found; remove it")) } else { (if (sp < 0) { xat_sl_err(st, concat(txt, ": waived definition must not also have a (funcs ...) entry")) } else { (if (sp <= 150) { xat_sl_err(st, concat(txt, ": ", sp.to_string(), " LOC is now within the 150-LOC fn cap;", " remove its (funcs ...) entry from tools/size_ratchet.sexp")) } else { (if (sp > c) { xat_sl_err(st, concat(txt, ": ", sp.to_string(), " LOC exceeds its tools/size_ratchet.sexp ceiling ", c.to_string(), " (ceilings only ratchet down)")) } else { st }) }) }) });
        xat_sl_final_funcs(st_2, tail(es))
    }
}

/// Fold xat-sl-check-file over the facts list in source order.
// local
fn xat_sl_check_files(st: Val, fs: Val) -> Val {
    if fs.is_none() {
        st
    } else {
        xat_sl_check_files(xat_sl_check_file(st, head(fs)), tail(fs))
    }
}

/// Insert an `(idx size . src)` item into a list kept in descending size order.
// local
fn xat_sl_ins_desc(x: Val, xs: Val, acc: Val) -> Val {
    if (xs.is_none() || (head(tail(x)) >= head(tail(head(xs))))) {
        xat_rev_prepend(acc, cons(x, xs))
    } else {
        xat_sl_ins_desc(x, tail(xs), cons(head(xs), acc))
    }
}

/// Tag each source with its index and byte size, sorted largest first for longest-processing-time packing.
// local
fn xat_sl_by_size(srcs: Val, i: Val, acc: Val) -> Val {
    if srcs.is_none() {
        acc
    } else {
        xat_sl_by_size(tail(srcs), al_wrap((i + 1)), xat_sl_ins_desc(cons(i, cons(tail(head(srcs)).len(), head(srcs))), acc, None))
    }
}

/// Add item x to the least-loaded `(load . items)` group (first on ties), rebuilding the group list.
// local
fn xat_sl_add_min(gs: Val, x: Val) -> Val {
    let lo = xat_sl_min_load(gs, head(head(gs)));
    xat_sl_add_at(gs, x, lo, None)
}

/// Return the smallest group load.
// local
fn xat_sl_min_load(gs: Val, m: Val) -> Val {
    if gs.is_none() {
        m
    } else {
        xat_sl_min_load(tail(gs), xat_sl_min(m, head(head(gs))))
    }
}

/// Put x into the first group whose load equals lo.
// local
fn xat_sl_add_at(gs: Val, x: Val, lo: Val, acc: Val) -> Val {
    let g = head(gs);
    if (head(g) == lo) {
        xat_rev_prepend(acc, cons(cons(al_wrap((lo + head(tail(x)))), cons(x, tail(g))), tail(gs)))
    } else {
        xat_sl_add_at(tail(gs), x, lo, cons(g, acc))
    }
}

/// Pack size-sorted items greedily into the least-loaded group.
// local
fn xat_sl_pack(items: Val, gs: Val) -> Val {
    if items.is_none() {
        gs
    } else {
        xat_sl_pack(tail(items), xat_sl_add_min(gs, head(items)))
    }
}

/// Pure worker: facts for one packed group as `(idx . facts)` pairs.
// local
fn xat_sl_group_facts(g: Val) -> Val {
    xat_sl_group_facts_loop(tail(g), None)
}

/// Accumulate `(idx . facts)` for each `(idx size . src)` item of a group.
// local
fn xat_sl_group_facts_loop(items: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let x = head(items);
        xat_sl_group_facts_loop(tail(items), cons(cons(head(x), xat_sl_file_facts(tail(tail(x)))), acc))
    }
}

/// Index every `(idx . facts)` pair of every group result into one map.
// local
fn xat_sl_index_facts(rs: Val, i: Val, m: Val) -> Val {
    if (i >= rs.len()) {
        m
    } else {
        xat_sl_index_facts(rs, al_wrap((i + 1)), xat_sl_index_pairs(al_vec_ref(rs, i), m))
    }
}

/// Insert a group's `(idx . facts)` pairs into the index map.
// local
fn xat_sl_index_pairs(ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        xat_sl_index_pairs(tail(ps), map_put(m, head(head(ps)), tail(head(ps))))
    }
}

/// Rebuild the facts list in source order from the index map.
// local
fn xat_sl_facts_in_order(m: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xat_sl_facts_in_order(m, al_wrap((i - 1)), cons(m.get(i), acc))
    }
}

/// Compute per-file facts in parallel: files are packed largest first into 32 byte-balanced groups (pmap-vec splits
/// its input into contiguous chunks, so one group per chunk keeps the critical path near the largest file).
// local
fn xat_sl_facts_par(srcs: Val) -> Val {
    let n = xat_list_len(srcs);
    let gs = xat_sl_pack(xat_sl_by_size(srcs, 0, None), xat_sl_rep_list(cons(0, None), 32, None));
    let rs = pmap_vec(xat_sl_group_facts, apply(vec, gs));
    xat_sl_facts_in_order(xat_sl_index_facts(rs, 0, HashMap::new()), al_wrap((n - 1)), None)
}

/// Build a list of k copies of x.
// local
fn xat_sl_rep_list(x: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xat_sl_rep_list(x, al_wrap((k - 1)), cons(x, acc))
    }
}

/// Collect the set of paths that own at least one `(funcs ...)` entry.
// local
fn xat_sl_fn_paths(es: Val, m: Val) -> Val {
    if es.is_none() {
        m
    } else {
        xat_sl_fn_paths(tail(es), map_put(m, head(es)[3], true))
    }
}

/// Pure size-lint core over ratchet text and `(path . text)` sources: returns the final state map whose "errs" holds
/// every violation in order (empty when the tree conforms), or a ratchet schema error string.
pub fn xat_sl_check(rtxt: Val, srcs: Val) -> Val {
    let st0 = xat_sl_parse_ratchet(rtxt);
    if stringp(st0) {
        st0
    } else {
        let st = map_put(map_put(map_put(st0, "errs", None), "floc", HashMap::new()), "fspan", HashMap::new());
        let st_2 = map_put(map_put(map_put(st, "waivers", 0), "nfiles", 0), "ndefs", 0);
        let st_3 = map_put(st_2, "fnpaths", xat_sl_fn_paths(st_2.get("fnorder"), HashMap::new()));
        let st_4 = xat_sl_check_files(st_3, xat_sl_facts_par(srcs));
        let st_5 = xat_sl_final_files(st_4, st_4.get("forder"));
        let st_6 = xat_sl_final_funcs(st_5, st_5.get("fnorder"));
        let st_7 = if (st_6.get("waivers") > st_6.get("max-waivers")) {
            xat_sl_err(st_6, concat(st_6.get("waivers").to_string(), " `;; lint:allow-long-fn` waivers exceed (max-waivers ", st_6.get("max-waivers").to_string(), ") in tools/size_ratchet.sexp"))
        } else {
            st_6
        };
        map_put(st_7, "errs", reverse(st_7.get("errs")))
    }
}

/// Return the violation list of a lint result (a schema error string becomes a one-element list).
pub fn xat_sl_errs(res: Val) -> Val {
    if stringp(res) {
        vec![res]
    } else {
        res.get("errs")
    }
}

/// Take at most k leading elements of a list.
// local
fn xat_sl_take(xs: Val, k: Val, acc: Val) -> Val {
    if (xs.is_none() || (k <= 0)) {
        reverse(acc)
    } else {
        xat_sl_take(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))
    }
}

/// Report whether a path names a generated compiler source exempt from the size policy.
// local
fn xat_sl_generated_p(p: Val) -> Val {
    if (p == "src/xa_compiler_all.aln") {
        true
    } else {
        xat_startswith(p, "src/xa_air_rt_x64_tmpl_")
    }
}

/// Split entries into `prefix/name` `.aln` files (minus generated ones) and visible subdirectories that are not symlinks.
// local
// !caps: !fs-ro
fn xat_sl_ls(dir: Val, prefix: Val, ents: Val, files: Val, dirs: Val) -> Val {
    if ents.is_none() {
        (files, dirs)
    } else {
        let e = head(ents);
        let st = (if al_truthy(&(xat_startswith(e, "."))) { None } else { sys_stat(xat_path_join(dir, e)) });
        if st.is_none() {
            xat_sl_ls(dir, prefix, tail(ents), files, dirs)
        } else if al_truthy(&(nth(3, st))) {
            xat_sl_ls(dir, prefix, tail(ents), files, (if al_truthy(&(nth(3, sys_lstat(xat_path_join(dir, e))))) { cons(e, dirs) } else { dirs }))
        } else if (al_truthy(&(xat_endswith(e, ".aln"))) &&
            (!(al_truthy(&(xat_sl_generated_p(concat(prefix, e))))))) {
            xat_sl_ls(dir, prefix, tail(ents), cons(concat(prefix, e), files), dirs)
        } else {
            xat_sl_ls(dir, prefix, tail(ents), files, dirs)
        }
    }
}

/// Prefix each name with `pfx`.
// local
fn xat_sl_prefix_all(pfx: Val, names: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xat_sl_prefix_all(pfx, tail(names), cons(concat(pfx, head(names)), acc))
    }
}

/// Collect `.aln` files of each pending repo-relative directory, recursing into every subdirectory when deep.
// local
// !caps: !fs-ro
fn xat_sl_walk(root: Val, pend: Val, deep: Val, acc: Val) -> Val {
    let abs_2 = (if pend.is_none() { "" } else { xat_path_join(root, head(pend)) });
    if pend.is_none() {
        acc
    } else if (!al_truthy(&(xat_stat_exists(abs_2)))) {
        xat_sl_walk(root, tail(pend), deep, acc)
    } else {
        let (fs, ds) = xat_sl_ls(abs_2, concat(head(pend), "/"), sys_readdir(abs_2), None, None);
        xat_sl_walk(root, xat_append_list(
            (if al_truthy(&(deep)) { xat_sl_prefix_all(concat(head(pend), "/"), ds, None) } else { None }),
            tail(pend)
        ), deep, xat_append_list(fs, acc))
    }
}

/// Discover every policy-scoped hand-written `.aln` file (src/*.aln, tools/** and lib/** at any depth), sorted.
// !caps: !fs-ro
pub fn xat_sl_discover(root: Val) -> Val {
    xat_sort_strs(
        xat_append_list(
            xat_sl_walk(root, vec!["src"], None, None),
            xat_sl_walk(root, vec!["tools", "lib"], true, None)
        )
    )
}

/// Read each repo-relative path into a `(path . text)` pair, preserving order.
// local
// !caps: !fs-ro
fn xat_sl_read_all(root: Val, rels: Val, acc: Val) -> Val {
    if rels.is_none() {
        reverse(acc)
    } else {
        xat_sl_read_all(root, tail(rels), cons(cons(head(rels), read_file(xat_path_join(root, head(rels)))), acc))
    }
}

/// Phase 0 size ratchet lint (docs/REFACTORING-PLAN.md sections 2.1 and 2.2): nil when every policy-scoped file and
/// definition conforms to tools/size_ratchet.sexp, else a summary; a missing ratchet fails closed if a Makefile exists.
// !caps: !fs-ro
pub fn xat_phase0_size_lint(root: Val) -> Val {
    let rp = xat_path_join(root, "tools/size_ratchet.sexp");
    if (!al_truthy(&(xat_stat_exists(rp)))) {
        if al_truthy(&(xat_stat_exists(xat_path_join(root, "Makefile")))) {
            concat(rp, " is missing from a checkout (fail closed)")
        } else {
            None
        }
    } else {
        let errs = xat_sl_errs(xat_sl_check(read_file(rp), xat_sl_read_all(root, xat_sl_discover(root), None)));
        if errs.is_none() {
            None
        } else {
            concat(xat_list_len(errs).to_string(), " violation(s): ", string_join(xat_sl_take(errs, 8, None), "; "), (if (xat_list_len(errs) > 8) { "; ..." } else { "" }))
        }
    }
}

/// Strip an optional `src/` prefix and `.aln` suffix from a module path, yielding its bare `xa_*` stem.
// local
fn xat_ms_stem(p: Val) -> Val {
    let a = if al_truthy(&(xat_startswith(p, "src/"))) {
        (&p[4..p.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        p
    };
    if al_truthy(&(xat_endswith(a, ".aln"))) {
        (&a[0..al_wrap((a.len() - 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    } else {
        a
    }
}

/// Map module paths to stems, adding an `xa_` prefix to bare Makefile names.
// local
fn xat_ms_stems(ps: Val, pfx: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xat_ms_stems(tail(ps), pfx, (if (head(ps) == "") { acc } else { cons(concat(pfx, xat_ms_stem(head(ps))), acc) }))
    }
}

/// Return the index of the first ASCII whitespace byte (space, tab, LF, VT, FF, CR) in s[i, n), or n.
// local
fn xat_ms_word_end(s: Val, i: Val, n: Val) -> Val {
    if ((i >= n) || (al_at(s, i) == 32) || ((al_at(s, i) >= 9) && (al_at(s, i) <= 13))) {
        i
    } else {
        xat_ms_word_end(s, al_wrap((i + 1)), n)
    }
}

/// Split s[i, n) on runs of ASCII whitespace into non-empty words.
// local
fn xat_ms_words(s: Val, i: Val, n: Val, acc: Val) -> Val {
    let e = xat_ms_word_end(s, i, n);
    if (i >= n) {
        reverse(acc)
    } else if (e == i) {
        xat_ms_words(s, al_wrap((i + 1)), n, acc)
    } else {
        xat_ms_words(s, e, n, cons((&s[i..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    }
}

/// Extract the ordered `COMPILER_MODULES` stems from the Makefile's single-line `$(addprefix src/xa_,...)`, or nil.
// local
fn xat_ms_makefile_mods(txt: Val) -> Val {
    let pat = "\nCOMPILER_MODULES := $(addprefix src/xa_,";
    let p = string_find(txt, pat, 0);
    if (p < 0) {
        None
    } else {
        let st = al_wrap((p + pat.len()));
        let en = bytes_find_byte(txt, st, 41);
        let nl = bytes_find_byte(txt, st, 10);
        if ((en < 0) || ((nl >= 0) && (nl < en))) {
            None
        } else {
            xat_ms_stems(xat_ms_words(txt, st, en, None), "xa_", None)
        }
    }
}

/// Return the module stems of the first top-level definition named name among a text's scanned defs, or nil.
// local
fn xat_ms_def_mods_in(txt: Val, defs: Val, name: Val) -> Val {
    if defs.is_none() {
        None
    } else if (!((head(defs)[0] == "top") && (head(defs)[1] == name))) {
        xat_ms_def_mods_in(txt, tail(defs), name)
    } else {
        let r = xa_std_parse_lisp_try((&txt[head(defs)[2]..head(defs)[3]] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if al_eq(r[0], sym("ok")) {
            xat_ms_stems(reverse(xat_collect_strs(head(r[1]), None)), "", None)
        } else {
            None
        }
    }
}

/// Return the ordered module stems listed by the top-level `(def name ...)` in a source text (any line, head case or
/// spacing, via the size lint's scanner), or nil when absent.
// local
fn xat_ms_def_mods(txt: Val, name: Val) -> Val {
    let (defs, err) = xat_sl_scan_defs(txt);
    if err.is_none() {
        xat_ms_def_mods_in(txt, defs, name)
    } else {
        None
    }
}

/// Describe the first ordered difference between two module lists, or nil when equal.
// local
fn xat_ms_diff(a: Val, b: Val, k: Val) -> Val {
    if (a.is_none() && b.is_none()) {
        None
    } else if a.is_none() {
        concat("extra module ", head(b), " at position ", k.to_string())
    } else if b.is_none() {
        concat("missing module ", head(a), " at position ", k.to_string())
    } else if (head(a) == head(b)) {
        xat_ms_diff(tail(a), tail(b), al_wrap((k + 1)))
    } else {
        concat("position ", k.to_string(), ": Makefile has ", head(a), " but found ", head(b))
    }
}

/// Check each `(rel-path . def-name)` list source against the Makefile order, returning the first mismatch.
// local
// !caps: !fs-ro
fn xat_ms_check_all(root: Val, want: Val, srcs: Val) -> Val {
    if srcs.is_none() {
        None
    } else {
        let rel = head(head(srcs));
        let p = xat_path_join(root, rel);
        let got = if al_truthy(&(xat_stat_exists(p))) {
            xat_ms_def_mods(read_file(p), tail(head(srcs)))
        } else {
            None
        };
        let d = (if got.is_none() { "list not found" } else { xat_ms_diff(want, got, 0) });
        if d.is_none() {
            xat_ms_check_all(root, want, tail(srcs))
        } else {
            concat(rel, " (", tail(head(srcs)), "): ", d)
        }
    }
}

/// Extract the substring of `txt` for `(routine "<rname>" ...` up to the next `(routine "` or EOF.
// local
fn xat_r2_routine_slice(txt: Val, rname: Val) -> Val {
    let needle = concat("(routine \"", concat(rname, "\""));
    let s = string_find(txt, needle, 0);
    if (s < 0) {
        ""
    } else {
        let e = string_find(txt, "(routine \"", al_wrap((s + needle.len())));
        if (e < 0) {
            (&txt[s..txt.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            (&txt[s..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }
}

/// Parse a non-negative decimal integer starting at index `i` in `s`, returning `(val . next-i)` or `nil`.
// local
fn xat_r2_parse_nat(s: Val, i: Val, acc: Val, any: Val) -> Val {
    if (i >= s.len()) {
        if al_truthy(&(any)) {
            cons(acc, i)
        } else {
            None
        }
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xat_r2_parse_nat(s, al_wrap((i + 1)), al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))), true)
        } else if al_truthy(&(any)) {
            cons(acc, i)
        } else {
            None
        }
    }
}

/// Scan all `(+ tc <N>)` raw offsets in `txt` and fail if any 8-byte access overlaps TC+73728..73759.
// local
fn xat_r2_scan_raw_tc_offs(rel: Val, txt: Val, pos: Val) -> Val {
    let hit = string_find(txt, "(+ tc ", pos);
    if (hit < 0) {
        None
    } else {
        let p0 = al_wrap((hit + 6));
        let pr = xat_r2_parse_nat(txt, p0, 0, None);
        if ((!pr.is_none()) && (head(pr) >= 73721) && (head(pr) <= 73759)) {
            concat(rel, ": raw (+ tc ", concat(head(pr).to_string(), ") overlaps TC+73728..73759 (ext-bytes slots)"))
        } else {
            xat_r2_scan_raw_tc_offs(rel, txt, p0)
        }
    }
}

/// Check one file for stale pre-R2 bitmasks and (optionally) forbidden raw `(+ tc N)` overlaps.
// local
// !caps: !fs-ro
fn xat_r2_kind64_check_file(root: Val, rel: Val, chk_tc: Val) -> Val {
    let p = xat_path_join(root, rel);
    let txt = (if al_truthy(&(xat_stat_exists(p))) { read_file(p) } else { "" });
    if (txt.len() == 0) {
        None
    } else if al_truthy(&(xat_contains(txt, "38305832"))) {
        concat(rel, ": stale one-slot bitmask 38305832 (missing kind 64 -> 38306088)")
    } else if al_truthy(&(xat_contains(txt, "577282104"))) {
        concat(rel, ": stale ptr-bearing bitmask 577282104 (missing kind 64 -> 577282360)")
    } else if al_truthy(&(xat_contains(txt, "577282106"))) {
        concat(rel, ": stale freeze bitmask 577282106 (missing kind 64 -> 577282362)")
    } else if al_truthy(&(chk_tc)) {
        xat_r2_scan_raw_tc_offs(rel, txt, 0)
    } else {
        None
    }
}

/// Verify each `(rel rname token)` entry contains `token` inside that specific routine's body.
// local
// !caps: !fs-ro
fn xat_r2_check_routines(root: Val, specs: Val) -> Val {
    if specs.is_none() {
        None
    } else {
        let sp = head(specs);
        let rel = nth(0, sp);
        let rname = nth(1, sp);
        let tok = nth(2, sp);
        let p = xat_path_join(root, rel);
        let txt = (if al_truthy(&(xat_stat_exists(p))) { read_file(p) } else { "" });
        if (txt.len() == 0) {
            xat_r2_check_routines(root, tail(specs))
        } else {
            let body = xat_r2_routine_slice(txt, rname);
            if (body.len() == 0) {
                concat(rel, ": missing expected R2 scanner routine ", rname)
            } else if (!(al_truthy(&(xat_contains(body, tok))))) {
                concat(rel, ": routine ", concat(rname, concat(" missing kind-64 marker ", tok)))
            } else {
                xat_r2_check_routines(root, tail(specs))
            }
        }
    }
}

/// Scan the R2 kind-64 inventory files and return the first violation, or nil.
// local
// !caps: !fs-ro
fn xat_r2_kind64_loop(root: Val, files: Val, chk_tc: Val) -> Val {
    if files.is_none() {
        None
    } else {
        let e = xat_r2_kind64_check_file(root, head(files), chk_tc);
        if e.is_none() {
            xat_r2_kind64_loop(root, tail(files), chk_tc)
        } else {
            e
        }
    }
}

/// Verify TC+73728..73759 named slots exist in src/xa_air.aln and no other TC slot or raw (+ tc N) overlaps them.
// local
// !caps: !fs-ro
fn xat_r2_tc_overlap_check(root: Val) -> Val {
    let air_p = xat_path_join(root, "src/xa_air.aln");
    let air_s = (if al_truthy(&(xat_stat_exists(air_p))) { read_file(air_p) } else { "" });
    if (air_s.len() == 0) {
        None
    } else if (!(al_truthy(&(xat_contains(air_s, "\"ext-bytes-owner-id\""))) &&
        al_truthy(&(xat_contains(air_s, "(73728 nil)"))) &&
        al_truthy(&(xat_contains(air_s, "\"ext-bytes-tab-ptr\""))) &&
        al_truthy(&(xat_contains(air_s, "(73736 nil)"))) &&
        al_truthy(&(xat_contains(air_s, "\"ext-bytes-tab-cap\""))) &&
        al_truthy(&(xat_contains(air_s, "(73744 nil)"))) &&
        al_truthy(&(xat_contains(air_s, "\"ext-bytes-live-cnt\""))) &&
        al_truthy(&(xat_contains(air_s, "(73752 nil)"))))) {
        "src/xa_air.aln: missing ext-bytes TC+73728..73759 named slot definitions"
    } else {
        xat_r2_kind64_loop(root, vec![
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
        ], true)
    }
}

/// Combined Phase 0 R2 lint returning nil on success or an error message.
// !caps: !fs-ro
pub fn xat_phase0_r2_lint(root: Val) -> Val {
    let rerr = xat_r2_check_routines(root, vec![
        vec!["src/xa_air_rt_core.aln", "rt_gc_scan_obj", "38306088"],
        vec!["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_2gen", "(== sub 64)"],
        vec!["src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_evac_slots", "(== sub 64)"],
        vec!["src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_remset_ptr_obj_p", "(== sub 64)"],
        vec!["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_minor", "(== sub 64)"],
        vec!["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_freeze_copy_nolock", "577282362"],
        vec!["src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_fwd_obj", "38306088"],
        vec!["src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_fields", "(== sub 64)"],
        vec!["src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_reloc_range", "(== sub 64)"],
        vec!["src/xa_air_rt_w2_sb_iso.aln", "rt_w2s_jev_rec", "(== sub 64)"],
        vec!["src/xa_air_rt_w2_sb.aln", "rt_w2s_iso_enc_val", "(== sub 64)"],
        vec!["src/xa_air_rt_w1_data_siv.aln", "rt_ext_bytes_prescan_no_host_chk", "(== sub 64)"]
    ]);
    if rerr.is_none() {
        xat_r2_tc_overlap_check(root)
    } else {
        rerr
    }
}

/// True when non-comment line txt[pos..end) contains a bare (non-`$(...)`/`${...}`) occurrence of `var-name`.
/// Only lines whose first non-whitespace byte is `#` are treated as comments, so mid-line `\#$(eval ...)` is scanned.
// local
fn xat_ms_line_assigns_var_p(txt: Val, var_name: Val, pos: Val, end: Val) -> Val {
    let i = xat_ms_skip_hws(txt, pos, end);
    if ((i >= end) || (al_at(txt, i) == 35)) {
        None
    } else {
        let line = (&txt[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        xat_ms_line_bare_var_p(line, var_name, var_name.len(), 0, line.len())
    }
}

/// Count consecutive backslashes immediately before index `j` in `txt` (for Make `\` line-continuation detection).
// local
fn xat_ms_trailing_bs(txt: Val, j: Val, acc: Val) -> Val {
    if ((j >= 0) && (al_at(txt, j) == 92)) {
        xat_ms_trailing_bs(txt, al_wrap((j - 1)), al_wrap((acc + 1)))
    } else {
        acc
    }
}

/// True when the line immediately preceding newline index `p` in `padded` ends with an odd count of backslashes.
// local
fn xat_ms_prev_line_continued_p(padded: Val, p: Val) -> Val {
    if (p <= 0) {
        None
    } else {
        let j0 = al_wrap((p - 1));
        let j = (if ((j0 >= 0) && (al_at(padded, j0) == 13)) { al_wrap((j0 - 1)) } else { j0 });
        ((xat_ms_trailing_bs(padded, j, 0) & 1) == 1)
    }
}

/// Scan `line` from `i` for a whole-word occurrence of `var-name` not immediately preceded by `$(` or `${`.
// local
fn xat_ms_line_bare_var_p(line: Val, var_name: Val, vlen: Val, i: Val, n: Val) -> Val {
    let hit = string_find(line, var_name, i);
    if (hit < 0) {
        None
    } else {
        let after = al_wrap((hit + vlen));
        let prev_ok = ((hit == 0) || (!(al_truthy(&(xat_ms_ident_byte_p(al_at(line, al_wrap((hit - 1)))))))));
        let next_ok = ((after >= n) || (!(al_truthy(&(xat_ms_ident_byte_p(al_at(line, after)))))));
        let is_ref = (
            (hit >= 2) &&
            (
                (al_at(line, al_wrap((hit - 2))) == 36) &&
                ((al_at(line, al_wrap((hit - 1))) == 40) || (al_at(line, al_wrap((hit - 1))) == 123))
            )
        );
        if (al_truthy(&(prev_ok)) && al_truthy(&(next_ok)) && (!al_truthy(&(is_ref)))) {
            true
        } else {
            xat_ms_line_bare_var_p(line, var_name, vlen, al_wrap((hit + 1)), n)
        }
    }
}

/// True when byte `c` is an ASCII identifier character (`A-Z`, `a-z`, `0-9`, `_`).
// local
fn xat_ms_ident_byte_p(c: Val) -> Val {
    (
        ((c >= 65) && (c <= 90)) ||
        (((c >= 97) && (c <= 122)) || (((c >= 48) && (c <= 57)) || (c == 95)))
    )
}

/// Count non-comment Makefile lines containing a bare (non-`$(...)`) occurrence of `var-name` (catches `override`, `!=`, `+=`, `\#$(eval ...)`, etc.).
// local
fn xat_ms_count_var_assigns(txt: Val, var_name: Val, pos: Val, n: Val, acc: Val) -> Val {
    if (pos >= n) {
        acc
    } else {
        let nl = bytes_find_byte(txt, pos, 10);
        let end = (if (nl < 0) { n } else { nl });
        let hit = xat_ms_line_assigns_var_p(txt, var_name, pos, end);
        xat_ms_count_var_assigns(txt, var_name, al_wrap((end + 1)), n, (if al_truthy(&(hit)) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// Skip leading spaces and tabs in txt[i..end).
// local
fn xat_ms_skip_hws(txt: Val, i: Val, end: Val) -> Val {
    if ((i < end) && ((al_at(txt, i) == 32) || (al_at(txt, i) == 9))) {
        xat_ms_skip_hws(txt, al_wrap((i + 1)), end)
    } else {
        i
    }
}

/// Extract the ordered `COMPILER_SELFTEST_MODULES` relative paths from the Makefile's unique single-line
/// `$(addprefix tests/compiler/selftest/xa_,...)`, or nil on missing/duplicate/continued/malformed assignments.
// local
fn xat_ms_makefile_selftest_mods(txt: Val) -> Val {
    if (!(xat_ms_count_var_assigns(txt, "COMPILER_SELFTEST_MODULES", 0, txt.len(), 0) == 1)) {
        None
    } else {
        let padded = concat("\n", txt);
        let pat = "\nCOMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,";
        let p = string_find(padded, pat, 0);
        if ((p < 0) || al_truthy(&(xat_ms_prev_line_continued_p(padded, p)))) {
            None
        } else {
            let st = al_wrap((p + pat.len()));
            let en = bytes_find_byte(padded, st, 41);
            let nl = bytes_find_byte(padded, st, 10);
            let raw_end = (if (nl < 0) { padded.len() } else { nl });
            let line_end = if ((nl >= 0) && (raw_end > st) && (al_at(padded, al_wrap((raw_end - 1))) == 13)) {
                al_wrap((raw_end - 1))
            } else {
                raw_end
            };
            let trail = (if (en < 0) { line_end } else { xat_ms_skip_hws(padded, al_wrap((en + 1)), line_end) });
            if ((en < 0) || (en >= line_end) || ((trail < line_end) && (!(al_at(padded, trail) == 35)))) {
                None
            } else {
                xat_ms_prefix_words(xat_ms_words(padded, st, en, None), "tests/compiler/selftest/xa_", None)
            }
        }
    }
}

/// Prepend prefix to each word in xs, returning the resulting list in order.
// local
fn xat_ms_prefix_words(xs: Val, pfx: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xat_ms_prefix_words(tail(xs), pfx, cons(concat(pfx, head(xs)), acc))
    }
}

/// Keep only strings in xs that begin with prefix pfx, preserving order.
// local
fn xat_ms_filter_prefix(xs: Val, pfx: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let s = head(xs);
        xat_ms_filter_prefix(tail(xs), pfx, (if al_truthy(&(xat_startswith(s, pfx))) { cons(s, acc) } else { acc }))
    }
}

/// Extract ordered selftest module paths from the first definition matching scope and name in defs, or nil.
// local
fn xat_ms_selftest_mods_in(txt: Val, defs: Val, scope: Val, name: Val) -> Val {
    if defs.is_none() {
        None
    } else if (!((head(defs)[0] == scope) && (head(defs)[1] == name))) {
        xat_ms_selftest_mods_in(txt, tail(defs), scope, name)
    } else {
        let r = xa_std_parse_lisp_try((&txt[head(defs)[2]..head(defs)[3]] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if al_eq(r[0], sym("ok")) {
            xat_ms_filter_prefix(reverse(xat_collect_strs(head(r[1]), None)), "tests/compiler/selftest/", None)
        } else {
            None
        }
    }
}

/// Return ordered selftest module paths from `(def name ...)` at `scope` in source text `txt`, or nil.
// local
fn xat_ms_def_selftest_mods(txt: Val, scope: Val, name: Val) -> Val {
    let (defs, err) = xat_sl_scan_defs(txt);
    if err.is_none() {
        xat_ms_selftest_mods_in(txt, defs, scope, name)
    } else {
        None
    }
}

/// Verify every selftest module path in `paths` exists on disk under `root`, returning the first missing error or nil.
// local
// !caps: !fs-ro
fn xat_ms_selftest_check_files(root: Val, paths: Val) -> Val {
    if paths.is_none() {
        None
    } else if (!(al_truthy(&(xat_stat_exists(xat_path_join(root, head(paths))))))) {
        concat("COMPILER_SELFTEST_MODULES: missing file ", head(paths))
    } else {
        xat_ms_selftest_check_files(root, tail(paths))
    }
}

/// Check each `(rel-path scope def-name)` selftest list against Makefile order, returning the first mismatch.
// local
// !caps: !fs-ro
fn xat_ms_selftest_check_all(root: Val, want: Val, srcs: Val) -> Val {
    if srcs.is_none() {
        None
    } else {
        let sp = head(srcs);
        let rel = nth(0, sp);
        let scope = nth(1, sp);
        let dname = nth(2, sp);
        let p = xat_path_join(root, rel);
        let got = if al_truthy(&(xat_stat_exists(p))) {
            xat_ms_def_selftest_mods(read_file(p), scope, dname)
        } else {
            None
        };
        let d = (if got.is_none() { "list not found" } else { xat_ms_diff(want, got, 0) });
        if d.is_none() {
            xat_ms_selftest_check_all(root, want, tail(srcs))
        } else {
            concat(rel, " (", dname, "): ", d)
        }
    }
}

/// Verify Makefile COMPILER_SELFTEST_MODULES exists on disk and matches all hardcoded copies in exact order.
// local
// !caps: !fs-ro
fn xat_phase0_selftest_modlist_sync(root: Val, mk_txt: Val) -> Val {
    let want = xat_ms_makefile_selftest_mods(mk_txt);
    if want.is_none() {
        "Makefile: single-line COMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,...) not found"
    } else {
        let f_err = xat_ms_selftest_check_files(root, want);
        if (!f_err.is_none()) {
            f_err
        } else {
            xat_ms_selftest_check_all(root, want, vec![
                vec!["lib/testkit.aln", "(mod \"testkit\")", "selftest-inputs"],
                vec!["tools/xa_run_tests.aln", "top", "xrt-compiler-selftest-modules"],
                vec!["tools/self_test/xa_st_phases18plus.aln", "top", "xat-rg-selftest-modules"]
            ])
        }
    }
}

/// Phase 0 module-list parity (docs/REFACTORING-PLAN.md section 3.1): Makefile COMPILER_MODULES and
/// COMPILER_SELFTEST_MODULES must equal, in order, every hardcoded copy; fails closed if Makefile is absent.
// !caps: !fs-ro
pub fn xat_phase0_modlist_sync(root: Val) -> Val {
    let mk = xat_path_join(root, "Makefile");
    if (!al_truthy(&(xat_stat_exists(mk)))) {
        "Makefile: missing (cannot verify COMPILER_MODULES and COMPILER_SELFTEST_MODULES)"
    } else {
        let mk_txt = read_file(mk);
        let want = xat_ms_makefile_mods(mk_txt);
        let self_ = (if want.is_none() { None } else { xat_ms_diff(want, xat_compiler_modules(), 0) });
        if want.is_none() {
            "Makefile: single-line COMPILER_MODULES := $(addprefix src/xa_,...) not found"
        } else if (!self_.is_none()) {
            concat("tools/xa_self_test.aln (xat-compiler-modules): ", self_)
        } else {
            let c_err = xat_ms_check_all(root, want, vec![
                cons("tools/xa_cli.aln", "xac-compiler-modules"),
                cons("tools/xa_run_tests.aln", "xrt-compiler-modules"),
                cons("tests/run_air_m5b_selftest.aln", "compiler-module-paths"),
                cons("tests/run_alien_s_num_selftest.aln", "compiler-modules")
            ]);
            if (!c_err.is_none()) {
                c_err
            } else {
                xat_phase0_selftest_modlist_sync(root, mk_txt)
            }
        }
    }
}

/// Wave-T18 Stage-0 source guard: compiler modules may not use record or type patterns, the four optional binding
/// forms, `pack-dyn` or a borrow type (exact symbols, so `&rest` / `&open` never trip it). Returns nil or a message.
// !caps: !fs-ro
pub fn xat_phase0_t18_selfcheck(root: Val) -> Val {
    if (!(al_truthy(&(xat_stat_exists(xat_path_join(root, "Makefile")))))) {
        None
    } else {
        xat_t18_mods_loop(root, xat_compiler_modules())
    }
}

/// Scans each compiler module in turn for a Wave-T18 form.
// local
// !caps: !fs-ro
fn xat_t18_mods_loop(root: Val, mods: Val) -> Val {
    if mods.is_none() {
        None
    } else {
        let rel = concat("src/", head(mods), ".aln");
        let hit = xat_t18_scan(xa_std_parse_lisp(read_file(xat_path_join(root, rel))), 0);
        if hit.is_none() {
            xat_t18_mods_loop(root, tail(mods))
        } else {
            concat(rel, ": ", hit)
        }
    }
}

/// True for a symbol spelling one of the Wave-T18 forms or borrow types a compiler module may not use.
// local
fn xat_t18_bad_sym_p(s: String) -> bool {
    xat_member_str_p(s, vec![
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
}

/// True when `s` is `equal` to an element of `xs`.
// local
fn xat_member_str_p(s: String, xs: Vec<String>) -> bool {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xat_member_str_p(s, tail(xs))
    }
}

/// Lowercased head name of a list form, or "".
// local
fn xat_t18_head(x: Val) -> Val {
    if (pairp(x) && symbolp(head(x)) && (!head(x).is_none())) {
        string_downcase(head(x).to_string())
    } else {
        ""
    }
}

/// True when a `match` clause list holds a record or type pattern at any depth of a clause pattern.
// local
fn xat_t18_cls_rich_p(cls: Val) -> Val {
    if pairp(cls).is_none() {
        None
    } else if (pairp(head(cls)) && al_truthy(&(xat_t18_pat_rich_p(vec![head(head(cls))])))) {
        true
    } else {
        xat_t18_cls_rich_p(tail(cls))
    }
}

/// Explicit-stack scan of patterns for a `record` or `:` head (quoted data skipped).
// local
fn xat_t18_pat_rich_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xat_t18_pat_rich_p(tail(stk))
    } else if al_truthy(&(xat_member_str_p(xat_t18_head(head(stk)), vec!["record", ":"]))) {
        true
    } else if al_truthy(&(xat_member_str_p(xat_t18_head(head(stk)), vec!["quote", "__xa_vec_lit"]))) {
        xat_t18_pat_rich_p(tail(stk))
    } else {
        xat_t18_pat_rich_p(xat_t18_push(tail(head(stk)), tail(stk)))
    }
}

/// Pushes the elements of a (possibly dotted) list.
// local
fn xat_t18_push(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xat_t18_push(tail(xs), cons(head(xs), stk))
    } else if xs.is_none() {
        stk
    } else {
        cons(xs, stk)
    }
}

/// Explicit-stack scan of forms: a banned symbol anywhere outside quoted data, or a rich `match` clause pattern.
// local
fn xat_t18_scan(stk: Val, n: Val) -> Val {
    if stk.is_none() {
        None
    } else if symbolp(head(stk)) {
        if ((!head(stk).is_none()) &&
            al_truthy(&(xat_t18_bad_sym_p(string_downcase(head(stk).to_string()))))) {
            concat("Wave-T18 form ", head(stk).to_string(), " is not allowed in a Stage-0 compiler module")
        } else {
            xat_t18_scan(tail(stk), n)
        }
    } else if pairp(head(stk)).is_none() {
        xat_t18_scan(tail(stk), n)
    } else if al_truthy(&(xat_member_str_p(xat_t18_head(head(stk)), vec!["quote", "__xa_vec_lit"]))) {
        xat_t18_scan(tail(stk), n)
    } else if ((xat_t18_head(head(stk)) == "match") &&
        pairp(tail(head(stk))) &&
        al_truthy(&(xat_t18_cls_rich_p(tail(tail(head(stk))))))) {
        "a record or type pattern is not allowed in a Stage-0 compiler module"
    } else {
        xat_t18_scan(xat_t18_push(head(stk), tail(stk)), (n + 1))
    }
}

/// Build size-ratchet text with the fixed caps, a waiver budget, and raw `(files ...)` / `(funcs ...)` entry text.
// local
fn xat_sl_rt(maxw: Val, files: Val, funcs: Val) -> Val {
    concat("(size-ratchet\n  (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))\n  (max-waivers ", maxw.to_string(), ")\n  (files", files, ")\n  (funcs", funcs, "))\n")
}

/// Repeat a string k times.
// local
fn xat_sl_rep(s: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        string_join(acc, "")
    } else {
        xat_sl_rep(s, al_wrap((k - 1)), cons(s, acc))
    }
}

/// Build an n-line (n >= 2) `(head name () ...)` definition ending in a newline, as a lint fixture.
// local
fn xat_sl_fake_fn(head_2: Val, name: Val, n: Val) -> Val {
    concat("(", head_2, " ", name, " ()\n", xat_sl_rep("  1\n", al_wrap((n - 2)), None), "  0)\n")
}

/// Report whether any string in xs contains needle.
// local
fn xat_sl_any_has(xs: Val, needle: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xat_contains(head(xs), needle))) {
        true
    } else {
        xat_sl_any_has(tail(xs), needle)
    }
}

/// Run one lint fixture: a nil needle demands zero violations, otherwise some violation must contain needle.
// local
fn xat_sl_expect(label: Val, rtxt: Val, srcs: Val, needle: Val) -> Val {
    let errs = xat_sl_errs(xat_sl_check(rtxt, srcs));
    if needle.is_none() {
        if errs.is_none() {
            None
        } else {
            concat(label, ": unexpected violation: ", head(errs))
        }
    } else if al_truthy(&(xat_sl_any_has(errs, needle))) {
        None
    } else {
        concat(label, ": expected a violation containing '", needle, "', got ", (if errs.is_none() { "none" } else { head(errs) }))
    }
}

/// Ratchet schema fixtures: modified caps, unknown forms, duplicates, non-canonical paths, bad limits and scopes.
// local
fn xat_sl_selfcheck_schema() -> Val {
    let ok = vec![cons("src/a.aln", "(def a () 1)\n")];
    let caps = "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))";
    xat_first_err(
        vec![
            xat_sl_expect("schema-clean", xat_sl_rt(0, "", ""), ok, None),
            xat_sl_expect("caps-modified", "(size-ratchet (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 200)) (max-waivers 0) (files) (funcs))", ok, "(caps ...) must stay"),
            xat_sl_expect("unknown-form", concat("(size-ratchet ", caps, " (max-waivers 0) (files) (funcs) (extra 1))"), ok, "want exactly one"),
            xat_sl_expect("second-top-form", concat(xat_sl_rt(0, "", ""), "(files)"), ok, "want exactly one"),
            xat_sl_expect("bad-max-waivers", concat("(size-ratchet ", caps, " (max-waivers -1) (files) (funcs))"), ok, "max-waivers <non-negative"),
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
}

/// Cap, ceiling, stale, under-cap and waiver fixtures over synthetic sources.
// local
fn xat_sl_selfcheck_caps() -> Val {
    let big = xat_sl_fake_fn("def", "xa-big", 155);
    let one = vec![cons("src/a.aln", concat("(def a () 1)\n", big))];
    let rt0 = xat_sl_rt(0, "", "");
    let doc = ";; Declarative opcode table.\n";
    let w_ok = concat(doc, ";; lint:allow-long-fn declarative opcode table\n", big);
    xat_first_err(
        vec![
            xat_sl_expect("new-long-fn", rt0, one, "\"xa-big\": 155 LOC exceeds the 150-LOC fn cap"),
            xat_sl_expect("fn-150-ok", rt0, vec![cons("src/a.aln", xat_sl_fake_fn("def-", "xa-ok", 150))], None),
            xat_sl_expect("fn-ratcheted", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165)"), one, None),
            xat_sl_expect("fn-over-ceiling", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 154)"), one, "ceiling 154"),
            xat_sl_expect("fn-under-cap", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"a\" 160)"), one, "now within the 150-LOC fn cap"),
            xat_sl_expect("fn-stale", xat_sl_rt(0, "", " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"gone\" 160)"), one, "definition not found"),
            xat_sl_expect("fn-wrong-scope", xat_sl_rt(0, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 165)"), one, "definition not found"),
            xat_sl_expect("file-stale", xat_sl_rt(0, " (\"src/gone.aln\" 3100)", ""), vec![cons("src/a.aln", "1\n")], "file not found"),
            xat_sl_expect("file-under-cap", xat_sl_rt(0, " (\"src/a.aln\" 3100)", ""), vec![cons("src/a.aln", "1\n")], "now within the 3000-LOC cap"),
            xat_sl_expect("lib-over-cap", rt0, vec![cons("lib/x.aln", xat_sl_rep("1\n", 2001, None))], "2001 LOC exceeds the 2000-LOC"),
            xat_sl_expect("lib-at-cap", rt0, vec![cons("lib/x.aln", xat_sl_rep("1\n", 2000, None))], None),
            xat_sl_expect("lib-ratcheted", xat_sl_rt(0, " (\"lib/x.aln\" 2100)", ""), vec![cons("lib/x.aln", xat_sl_rep("1\n", 2001, None))], None),
            xat_sl_expect("tools-over-cap", rt0, vec![cons("tools/x/y.aln", concat(xat_sl_rep("1\n", 3000, None), "2"))], "3001 LOC exceeds"),
            xat_sl_expect("file-over-ceiling", xat_sl_rt(0, " (\"src/a.aln\" 3050)", ""), vec![cons("src/a.aln", xat_sl_rep("1\n", 3100, None))], "ceiling 3050"),
            xat_sl_expect("waiver-ok", xat_sl_rt(1, "", ""), vec![cons("src/a.aln", w_ok)], None),
            xat_sl_expect("waiver-budget", rt0, vec![cons("src/a.aln", w_ok)], "exceed (max-waivers 0)"),
            xat_sl_expect("waiver-blank-line", xat_sl_rt(1, "", ""), vec![cons("src/a.aln", concat(doc, ";; lint:allow-long-fn declarative table\n\n", big))], "150-LOC fn cap"),
            xat_sl_expect("waiver-empty-reason", xat_sl_rt(1, "", ""), vec![cons("src/a.aln", concat(doc, ";; lint:allow-long-fn   \n", big))], "non-empty reason"),
            xat_sl_expect("waiver-glued", xat_sl_rt(1, "", ""), vec![cons("src/a.aln", concat(";; lint:allow-long-fnx reason\n", big))], "non-empty reason"),
            xat_sl_expect("waiver-and-entry", xat_sl_rt(1, "", " (\"src/a.aln\" top \"xa-big\" 165)"), vec![cons("src/a.aln", w_ok)], "must not also have")
        ]
    )
}

/// Render scanned definitions as `scope name line span` strings for exact scanner assertions.
// local
fn xat_sl_def_strs(s: Val) -> Val {
    let (defs, err) = xat_sl_scan_defs(s);
    if (!err.is_none()) {
        vec![concat("ERR ", err)]
    } else {
        xat_sl_def_strs_loop(xat_sl_spans(s, defs, 0, 0, None, None), None)
    }
}

/// Accumulate the rendering of each spanned definition in order.
// local
fn xat_sl_def_strs_loop(ds: Val, acc: Val) -> Val {
    if ds.is_none() {
        reverse(acc)
    } else {
        let d = head(ds);
        xat_sl_def_strs_loop(tail(ds), cons(concat(d[0], " ", d[1], " ", d[2].to_string(), " ", d[3].to_string()), acc))
    }
}

/// Compare a fixture's scanned definitions with the expected renderings.
// local
fn xat_sl_expect_defs(label: Val, s: Val, want: Val) -> Val {
    let got = xat_sl_def_strs(s);
    if (got == want) {
        None
    } else {
        concat(label, ": scanned ", format_sexp(got), " want ", format_sexp(want))
    }
}

/// Reader-compatibility and scope fixtures: strings, comments, `|sym|`, mid-atom bars, `#(`, quote prefixes, macro
/// templates, generic headers, and module / impl / module-impl nesting.
// local
fn xat_sl_selfcheck_scan() -> Val {
    let big = xat_sl_fake_fn("def", "xa-big", 155);
    let tricky = concat("#!/usr/bin/env alien-run\n(def a () \"(def x) \\\" ) (\")\n; (def y (\n", "(def b () '|odd ) \\| sym| x|y #(1 2 \")\") `(def w ,@(list 1)) ,@|p)|)\n", "'(def q () 1)\n`(def r () 1)\n,(def u () 1)\n#((def v))\n\"(def s)\"\n|(def t|\n", "(defmacro c (x)\n  `(def ,x ()\n     (def inner () 1)))\n(DEF-  Up () 1)\n", "(def (xa-gen a !e) (x) 1)\n(defun-local |Bar Name| () 1)\n(foo (def nested () 1))\n");
    let nest = concat("(module m (export xa-big)\n  (def- f () 1)\n  (impl (Ord str)\n    (def cmp (x y) 0))\n", "  (foo (def no () 1)))\n(impl (Show (list i64))\n  (def show (x) \"s\"))\n(defun g () 2)\n");
    let rt0 = xat_sl_rt(0, "", "");
    xat_first_err(
        vec![
            xat_sl_expect_defs("scan-tricky", tricky, vec!["top a 2 1", "top b 4 1", "top c 11 3", "top up 14 1", "top xa-gen 15 1", "top bar name 16 1"]),
            xat_sl_expect_defs("scan-nest", nest, vec![
                "(mod \"m\") f 2 1",
                "(mod-impl \"m\" \"Ord\" \"str\") cmp 4 1",
                "(impl \"Show\" \"(list i64)\") show 7 1",
                "top g 8 1"
            ]),
            xat_sl_expect_defs("scan-unterminated", "(def a ()\n  \"oops)\n", vec!["ERR unterminated definition near line 1"]),
            xat_sl_expect_defs("scan-stray-close", "(def a () 1))\n", vec!["ERR unbalanced ')' near line 1"]),
            xat_sl_expect("macro-template", rt0, vec![
                cons(
                    "src/a.aln",
                    concat("(defmacro xa-m (x)\n  `(def ,x ()\n", xat_sl_rep("  1\n", 100, None), "  0))\n'", big, "`", big, "\"", big, "\"\n")
                )
            ], None),
            xat_sl_expect("module-long", rt0, vec![cons("src/a.aln", concat("(module m\n", big, ")\n"))], "(mod \"m\") \"xa-big\": 155 LOC"),
            xat_sl_expect("module-ratcheted", xat_sl_rt(0, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 170)"), vec![cons("src/a.aln", concat("(module m\n", big, ")\n"))], None),
            xat_sl_expect("impl-long", rt0, vec![cons("src/a.aln", concat("(impl (Show i64)\n", big, ")\n"))], "(impl \"Show\" \"i64\") \"xa-big\": 155 LOC"),
            xat_sl_expect("impl-nary-long", rt0, vec![cons("src/a.aln", concat("(impl (Convert i64 str)\n", big, ")\n"))], "(impl \"Convert\" \"i64 str\") \"xa-big\": 155 LOC"),
            xat_sl_expect("impl-param-151", rt0, vec![
                cons(
                    "src/a.aln",
                    concat("(impl ((a Show) b) (Convert (pair a b) str)\n", xat_sl_fake_fn("def", "xa-p", 151), ")\n")
                )
            ], "(impl \"Convert\" \"(pair a b) str\") \"xa-p\": 151 LOC"),
            xat_sl_expect("impl-param-150-ok", rt0, vec![
                cons(
                    "src/a.aln",
                    concat("(impl (a) (Seq (list a))\n  (:type Elem a)\n", xat_sl_fake_fn("def", "xa-p", 150), ")\n")
                )
            ], None),
            xat_sl_expect("impl-defminus-151", rt0, vec![cons("src/a.aln", concat("(impl (T i64)\n", xat_sl_fake_fn("def-", "xa-q", 151), ")\n"))], "(impl \"T\" \"i64\") \"xa-q\": 151 LOC"),
            xat_sl_expect("mod-impl-long", rt0, vec![cons("lib/a.aln", concat("(module m\n  (impl (Ord str)\n", big, "))\n"))], "(mod-impl \"m\" \"Ord\" \"str\") \"xa-big\": 155 LOC"),
            xat_sl_expect("generic-long", rt0, vec![cons("tools/t.aln", xat_sl_fake_fn("def", "(xa-gen a !e)", 155))], "top \"xa-gen\": 155 LOC"),
            xat_sl_expect("defmacro-long", rt0, vec![cons("tools/t.aln", xat_sl_fake_fn("defmacro", "xa-mac", 151))], "top \"xa-mac\": 151 LOC")
        ]
    )
}

/// Return top-level `def`/`def-` forms in `forms` whose name is in `names`.
// local
fn xat_irvp_defs(forms: Val, names: Val, acc: Val) -> Val {
    if forms.is_none() {
        acc
    } else {
        let f = head(forms);
        xat_irvp_defs(tail(forms), names, if (pairp(f) &&
                pairp(tail(f)) &&
                symbolp(head(f)) &&
                symbolp(head(tail(f))) &&
                ((head(f).to_string() == "def") || (head(f).to_string() == "def-")) &&
                al_truthy(&(xat_member_str_p(head(tail(f)).to_string(), names)))) {
            cons(f, acc)
        } else {
            acc
        })
    }
}

/// Collect string literals inside S-expression worklist `todo` matching predicate `pred` into set map `acc`.
// local
fn xat_irvp_strs(todo: Val, pred: Val, acc: Val) -> Val {
    if todo.is_none() {
        acc
    } else {
        let x = head(todo);
        let r = tail(todo);
        if stringp(x) {
            xat_irvp_strs(r, pred, (if al_truthy(&(pred(x))) { map_put(acc, x, true) } else { acc }))
        } else if pairp(x) {
            xat_irvp_strs(cons(head(x), cons(tail(x), r)), pred, acc)
        } else {
            xat_irvp_strs(r, pred, acc)
        }
    }
}

/// True when string `s` is an `rt_*` runtime symbol literal.
// local
fn xat_irvp_rt_p(s: Val) -> Val {
    (
        (s.len() > 3) &&
        ((&s[0..3] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_")
    )
}

/// Return the first key in list `ks` absent from map `have`, or nil.
// local
fn xat_irvp_first_missing(ks: Val, have: Val) -> Val {
    if ks.is_none() {
        None
    } else if have.get(head(ks)).is_none() {
        head(ks)
    } else {
        xat_irvp_first_missing(tail(ks), have)
    }
}

/// Collect `(builtin-name . "rt_clo_...")` pairs from `xa-builtin-info` clauses in worklist `todo`.
// local
fn xat_irvp_bi_pairs(todo: Val, acc: Val) -> Val {
    if todo.is_none() {
        acc
    } else {
        let x = head(todo);
        let r = tail(todo);
        if (!pairp(x)) {
            xat_irvp_bi_pairs(r, acc)
        } else {
            let hit = if pairp(head(x)) {
                if pairp(tail(x)) {
                    if pairp(head(tail(x))) {
                        if tail(tail(x)).is_none() {
                            {
                                let tst = head(x);
                                let res = head(tail(x));
                                (
                                    al_eq(head(tst), sym("equal")) &&
                                    (
                                        pairp(tail(tst)) &&
                                        (
                                            al_eq(head(tail(tst)), sym("name")) &&
                                            (
                                                pairp(tail(tail(tst))) &&
                                                (
                                                    stringp(nth(2, tst)) &&
                                                    (
                                                        al_eq(head(res), sym("list")) &&
                                                        (
                                                            (xat_list_len(res) == 4) &&
                                                            (
                                                                stringp(nth(3, res)) &&
                                                                (
                                                                    ((nth(3, res)).len() > 7) &&
                                                                    ((&(nth(3, res))[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "rt_clo_")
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
            xat_irvp_bi_pairs(cons(head(x), cons(tail(x), r)), (if al_truthy(&(hit)) { cons(cons(nth(2, head(x)), nth(3, head(tail(x)))), acc) } else { acc }))
        }
    }
}

/// Collect `"rt_clo_<name>"` keys from `xa-air-rt-bclo-table-{a,b}` descriptors in worklist `todo`.
// local
fn xat_irvp_bclo_descs(todo: Val, acc: Val) -> Val {
    if todo.is_none() {
        acc
    } else {
        let x = head(todo);
        let r = tail(todo);
        if (!pairp(x)) {
            xat_irvp_bclo_descs(r, acc)
        } else {
            let acc1 = if (stringp(head(x)) && pairp(tail(x)) && numberp(head(tail(x)))) {
                map_put(acc, concat("rt_clo_", head(x)), true)
            } else {
                acc
            };
            xat_irvp_bclo_descs(cons(head(x), cons(tail(x), r)), acc1)
        }
    }
}

/// Return the first builtin in `pairs` whose closure is in `descs` but whose name is absent from `have`, or nil.
// local
fn xat_irvp_bclo_missing(pairs: Val, descs: Val, have: Val) -> Val {
    if pairs.is_none() {
        None
    } else {
        let p = head(pairs);
        if ((!descs.get(tail(p)).is_none()) && have.get(head(p)).is_none()) {
            head(p)
        } else {
            xat_irvp_bclo_missing(tail(pairs), descs, have)
        }
    }
}

/// Parse top-level forms of `rel` under `root` and extract definitions named in `names`.
// local
// !caps: !fs-ro
fn xat_irvp_read_defs(root: Val, rel: Val, names: Val) -> Val {
    xat_irvp_defs(xa_std_parse_lisp(read_file(xat_path_join(root, rel))), names, None)
}

/// True when string `s` is an `l.*` AIR-L opcode literal.
// local
fn xat_irvp_lop_p(s: Val) -> Val {
    (
        (s.len() > 2) &&
        ((&s[0..2] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "l.")
    )
}

/// Return the first relative path in `rels` missing under `root`, or nil.
// local
// !caps: !fs-ro
fn xat_irvp_missing_file(root: Val, rels: Val) -> Val {
    if rels.is_none() {
        None
    } else if (!(al_truthy(&(xat_stat_exists(xat_path_join(root, head(rels))))))) {
        head(rels)
    } else {
        xat_irvp_missing_file(root, tail(rels))
    }
}

/// Check bidirectional AArch64 NHR runtime-exclusion and forbidden `l.*` opcode parity between compiler and verifier.
// local
// !caps: !fs-ro
fn xat_irvp_check_nhr(root: Val) -> Val {
    let nhr_src = xat_irvp_strs(append(
        xat_irvp_read_defs(root, "src/xa_be_a64_peep.aln", vec!["xa-be-a64-rt-nhr-p"]),
        xat_irvp_read_defs(root, "src/xa_be_a64_abi.aln", vec!["xa-be-a64-rt-variadic-p"])
    ), xat_irvp_rt_p, HashMap::new());
    let nhr_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_a64_csp.aln", vec!["xav-a64-csp-rt-nhr-excl-p"]), xat_irvp_rt_p, HashMap::new());
    let m_nhr = xat_irvp_first_missing(map_keys(nhr_src), nhr_irv);
    let x_nhr = xat_irvp_first_missing(map_keys(nhr_irv), nhr_src);
    let lop_src = xat_irvp_strs(xat_irvp_read_defs(root, "src/xa_be_a64_peep.aln", vec!["xa-be-a64-nhr-l-op-ok-p"]), xat_irvp_lop_p, HashMap::new());
    let lop_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_a64_csp.aln", vec!["xav-a64-csp-nhr-l-bad-p"]), xat_irvp_lop_p, HashMap::new());
    let m_lop = xat_irvp_first_missing(map_keys(lop_src), lop_irv);
    let x_lop = xat_irvp_first_missing(map_keys(lop_irv), lop_src);
    if (nhr_src.len() < 20) {
        "failed to extract AArch64 NHR exclusions from src/"
    } else if (lop_src.len() < 10) {
        "failed to extract AArch64 NHR forbidden l.* ops from src/xa_be_a64_peep.aln"
    } else if (!m_nhr.is_none()) {
        concat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) missing compiler NHR exclusion: ", m_nhr)
    } else if (!x_nhr.is_none()) {
        concat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) has stale NHR exclusion absent from src/: ", x_nhr)
    } else if (!m_lop.is_none()) {
        concat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) missing forbidden NHR l.* op: ", m_lop)
    } else if (!x_lop.is_none()) {
        concat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) has stale NHR l.* op absent from src/: ", x_lop)
    } else {
        None
    }
}

/// Self-check for the Phase 0 compiler<->verifier helper-table parity helpers (both directions & fail-closed guards).
// local
fn xat_irvp_selfcheck() -> Val {
    let src_m = xat_irvp_strs(xat_irvp_defs(xa_std_parse_lisp("(def f () (or (equal x \"rt_a\") (equal x \"rt_b\")))"), vec!["f"], None), xat_irvp_rt_p, HashMap::new());
    let lop_m = xat_irvp_strs(xat_irvp_defs(xa_std_parse_lisp("(def g () (or (equal op \"l.alloc\") (equal op \"l.sys\")))"), vec!["g"], None), xat_irvp_lop_p, HashMap::new());
    let irv_ok = map_put(map_put(HashMap::new(), "rt_a", true), "rt_b", true);
    let irv_miss = map_put(HashMap::new(), "rt_a", true);
    let irv_extra = map_put(map_put(map_put(HashMap::new(), "rt_a", true), "rt_b", true), "rt_stale", true);
    xat_first_err(
        vec![
            if (xat_irvp_first_missing(map_keys(src_m), irv_ok)).is_none() {
                None
            } else {
                "irv-parity false positive"
            },
            if (xat_irvp_first_missing(map_keys(src_m), irv_miss) == "rt_b") {
                None
            } else {
                "irv-parity missed dropped rt_b"
            },
            if (xat_irvp_first_missing(map_keys(irv_extra), src_m) == "rt_stale") {
                None
            } else {
                "irv-parity missed stale verifier helper"
            },
            if (xat_irvp_first_missing(map_keys(lop_m), map_put(HashMap::new(), "l.alloc", true)) == "l.sys") {
                None
            } else {
                "irv-parity missed dropped l.sys"
            },
            if (xat_irvp_bclo_missing(vec![cons("foo", "rt_clo_foo")], map_put(HashMap::new(), "rt_clo_foo", true), HashMap::new()) == "foo") {
                None
            } else {
                "irv-parity missed dropped builtin closure"
            }
        ]
    )
}

/// Phase 0 compiler<->verifier helper-table parity gate: verifies bidirectional AArch64 nogc & NHR equality,
/// x86-64 fpx-soft nogc coverage, and bclo builtin closure parity; fails closed on missing verifier files or empty defs.
// !caps: !fs-ro
pub fn xat_phase0_irv_parity(root: Val) -> Val {
    if (!(al_truthy(&(xat_stat_exists(xat_path_join(root, "src/xa_be_a64_abi.aln")))))) {
        None
    } else {
        let miss_f = xat_irvp_missing_file(root, vec![
            "src/xa_be_a64_peep.aln",
            "src/xa_air.aln",
            "src/xa_comp_word.aln",
            "src/xa_be_x64.aln",
            "src/xa_comp_mac.aln",
            "src/xa_air_rt_link.aln",
            "tools/ir_verify/xa_irv_a64_csp.aln",
            "tools/ir_verify/xa_irv_core.aln",
            "tools/ir_verify/xa_irv_air.aln"
        ]);
        if (!miss_f.is_none()) {
            concat("missing required compiler/verifier parity source file: ", miss_f)
        } else {
            let a64_src = xat_irvp_strs(append(
                xat_irvp_read_defs(root, "src/xa_be_a64_abi.aln", vec!["xa-be-a64-rt-nogc-p"]),
                append(
                    xat_irvp_read_defs(root, "src/xa_air.aln", vec!["xa-air-ffi-nogc-p"]),
                    xat_irvp_read_defs(root, "src/xa_comp_word.aln", vec!["xa-word-rt-nogc-p", "xa-word-rt-fix-p", "xa-word-rt-bitop-p"])
                )
            ), xat_irvp_rt_p, HashMap::new());
            let a64_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_a64_csp.aln", vec!["xav-a64-csp-rt-nogc-names"]), xat_irvp_rt_p, HashMap::new());
            let m_a64 = xat_irvp_first_missing(map_keys(a64_src), a64_irv);
            let x_a64 = xat_irvp_first_missing(map_keys(a64_irv), a64_src);
            let nhr_err = xat_irvp_check_nhr(root);
            let fpx_src = xat_irvp_strs(xat_irvp_read_defs(root, "src/xa_be_x64.aln", vec!["xa-be-x64-fpx-soft-nogc-p"]), xat_irvp_rt_p, HashMap::new());
            let fpx_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_core.aln", vec!["xav-rt-strict-noalloc-set"]), xat_irvp_rt_p, HashMap::new());
            let m_fpx = xat_irvp_first_missing(map_keys(fpx_src), fpx_irv);
            let bi_pairs = xat_irvp_bi_pairs(xa_std_parse_lisp(read_file(xat_path_join(root, "src/xa_comp_mac.aln"))), None);
            let bclo_descs = xat_irvp_bclo_descs(append(
                xat_irvp_read_defs(root, "src/xa_air_rt_link.aln", vec!["xa-air-rt-bclo-table-a", "xa-air-rt-bclo-table-b"]),
                xat_irvp_read_defs(root, "src/xa_comp_word.aln", vec!["xa-word-u64-bclo-specs"])
            ), HashMap::new());
            let bclo_irv = xat_irvp_strs(xat_irvp_read_defs(root, "tools/ir_verify/xa_irv_air.aln", vec!["xav-air-builtin-clo-names"]), (|s| {
                stringp(s)
            }), HashMap::new());
            let m_bclo = xat_irvp_bclo_missing(bi_pairs, bclo_descs, bclo_irv);
            if (a64_src.len() < 150) {
                "failed to extract AArch64 nogc helpers from src/ (check predicate names)"
            } else if (fpx_src.len() < 8) {
                "failed to extract x86-64 fpx-soft nogc helpers from src/xa_be_x64.aln"
            } else if (xat_list_len(bi_pairs) < 100) {
                "failed to extract xa-builtin-info clauses from src/xa_comp_mac.aln"
            } else if (bclo_descs.len() < 100) {
                "failed to extract xa-air-rt-bclo-table descriptors from src/xa_air_rt_link.aln"
            } else if (!m_a64.is_none()) {
                concat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) missing compiler nogc helper: ", m_a64)
            } else if (!x_a64.is_none()) {
                concat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) has stale/unsound nogc helper absent from src/: ", x_a64)
            } else if (!nhr_err.is_none()) {
                nhr_err
            } else if (!m_fpx.is_none()) {
                concat("tools/ir_verify/xa_irv_core.aln (xav-rt-strict-noalloc-set) missing fpx-soft nogc helper: ", m_fpx)
            } else if (!m_bclo.is_none()) {
                concat("tools/ir_verify/xa_irv_air.aln (xav-air-builtin-clo-names) missing bclo builtin: ", m_bclo)
            } else {
                None
            }
        }
    }
}

/// Phase 0 unit self-test for the size ratchet lint and module-list parity helpers (positive and negative fixtures).
pub fn xat_phase0_size_lint_selfcheck() -> Val {
    let mk = "all:\nCOMPILER_MODULES := $(addprefix src/xa_,ir_asm.aln obj_elf.aln)\nX := 1\n";
    let src = "x\n(def xx-mods ()\n  (list \"src/xa_ir_asm.aln\" ;; first\n        \"xa_obj_elf\"))\n";
    xat_first_err(
        vec![
            if (vec![xat_sl_loc(""), xat_sl_loc("a"), xat_sl_loc("a\n"), xat_sl_loc("a\n\nb")] == vec![0, 1, 1, 3]) {
                None
            } else {
                "xat-sl-loc disagrees with wc -l semantics"
            },
            if (vec![xat_sl_root("src"), xat_sl_root("/r/x/src/"), xat_sl_root("./src")] == vec![".", "/r/x", "."]) {
                None
            } else {
                "xat-sl-root mis-derived the checkout root"
            },
            if (xat_ms_makefile_mods(mk) == vec!["xa_ir_asm", "xa_obj_elf"]) {
                None
            } else {
                "Makefile COMPILER_MODULES parse"
            },
            if (xat_ms_def_mods(src, "xx-mods") == vec!["xa_ir_asm", "xa_obj_elf"]) {
                None
            } else {
                "def module-list parse"
            },
            if ((xat_ms_makefile_mods("\nCOMPILER_MODULES := $(addprefix src/xa_,a\tb \t\r c)\n") == vec!["xa_a", "xa_b", "xa_c"]) &&
                    (xat_ms_def_mods("(DEF xx-mods\t()\n (list \"xa_a\"))\n(def xx-mods-b () (list \"xa_b\"))", "xx-mods") == vec!["xa_a"])) {
                None
            } else {
                "COMPILER_MODULES tab/CR split or line-1 DEF module-list parse"
            },
            if (xat_ms_diff(vec!["a", "b"], vec!["a", "b"], 0)).is_none() {
                None
            } else {
                "modlist diff false positive"
            },
            if (xat_ms_diff(vec!["a", "b"], vec!["b", "a"], 0)).is_none() {
                "modlist diff missed a reorder"
            } else {
                None
            },
            if (xat_ms_diff(vec!["a", "b"], vec!["a"], 0)).is_none() {
                "modlist diff missed a dropped module"
            } else {
                None
            },
            xat_sl_selfcheck_schema(),
            xat_sl_selfcheck_caps(),
            xat_sl_selfcheck_scan(),
            xat_irvp_selfcheck()
        ]
    )
}

/// Init-prefix budget in bytes: the heap `xa_init_program` builds before any `--call` code runs (interned symbols and
/// the quotes below `xa-qs-min-cells`), read as ALLOC_BYTES of an allocation-free call. 0.80 MiB when this gate landed;
/// quotes split under the old 1,024-cell static-image bound had grown it to 8.1 MiB (docs/internals.md).
pub fn xat_phase0_init_prefix_budget() -> Val {
    1572864
}

/// True on host OS/arch combinations whose native ELF `_start` prints `ALLOC_BYTES=` under `--gc-stats`
/// and whose compiler emits global static-quote DAG images.
pub fn xat_phase0_init_prefix_host_p(sm: Val) -> Val {
    ((sm == "Linux x86_64\n") || (sm == "Linux aarch64\n"))
}

/// Phase 0 init-prefix gate: run the compiler's allocation-free `--gc-stats --call xa-qs-min-cells` and check its
/// ALLOC_BYTES against the budget. Returns the byte count, -1 where it does not apply (no compiler binary, or a host
/// outside Linux x86_64 / Linux aarch64), or a failure string.
// !caps: (!fs-ro !exec)
pub fn xat_phase0_init_prefix(comp: Val) -> Val {
    if ((!al_truthy(&(xat_stat_exists(comp)))) ||
        (!(al_truthy(&(xat_phase0_init_prefix_host_p(head(tail(sys_exec(vec!["uname", "-sm"], ""))))))))) {
        -1
    } else {
        let res = sys_exec(vec![comp, "--gc-stats", "--call", "xa-qs-min-cells"], "");
        let ab = xat_extract_int_after(nth(2, res), "ALLOC_BYTES=");
        if ((!(head(res) == 0)) || (ab < 0)) {
            concat("probe `", comp, " --gc-stats --call xa-qs-min-cells` failed (rc ", head(res).to_string(), "): ", xat_trunc(xat_trim(nth(2, res)), 200))
        } else if (ab > xat_phase0_init_prefix_budget()) {
            concat("compiler init prefix ", ab.to_string(), " B exceeds the ", xat_phase0_init_prefix_budget().to_string(), " B budget; quoted data or symbols built at startup grew (see xa-qs-min-cells in src/xa_comp_mod_m4b.aln)")
        } else {
            ab
        }
    }
}

/// Phase 0: verify module assembly, embedded-stdlib parity, static/tail-rec/namespace audits, objdump self-check, 0 src/tools
/// collisions (tools/<subdir> shards included), tests/regress headers, the size ratchet lint, module-list parity, and the
/// compiler init-prefix budget.
// !caps: (!io !fs-ro !exec)
pub fn xat_run_phase0(cfg: Val) -> Val {
    let t0 = sys_time_ns();
    let dir = cfg.get("dir");
    let comp = cfg.get("compiler");
    let parent_dir = xat_dirname(dir);
    let all_path = xat_path_join(dir, "xa_compiler_all.aln");
    let assembled = xat_read_mods_loop(dir, xat_compiler_modules(), None);
    let existing = (if al_truthy(&(xat_stat_exists(all_path))) { read_file(all_path) } else { "" });
    if ((!(existing == "")) && (!(assembled == existing))) {
        concat("Phase 0: ", xat_list_len(xat_compiler_modules()).to_string(), "-module concat != xa_compiler_all.aln (", assembled.len().to_string(), " vs ", existing.len().to_string(), ")")
    } else {
        let raw_forms = xa_std_parse_lisp(assembled);
        let has_mac = xat_forms_has_defmacro(raw_forms);
        let bad_mns = (if al_truthy(&(has_mac)) { xat_check_defmacro_ns(raw_forms) } else { None });
        if (!bad_mns.is_none()) {
            concat("Phase 0 defmacro namespace violation: ", bad_mns)
        } else {
            let exp_res = if al_truthy(&(has_mac)) {
                if (existing == "") {
                    cons(None, concat("Phase 0: missing ", all_path, " (run make assemble first)"))
                } else {
                    {
                        let ex = sys_exec(
                            vec![comp, "--call", "xa-expand-program", "--aln-file-arg", all_path, "--format-program"],
                            ""
                        );
                        let rc = nth(0, ex);
                        if (rc == 0) {
                            cons(true, xa_std_parse_lisp(nth(1, ex)))
                        } else {
                            cons(None, concat("Phase 0 defmacro expansion failed: ", xat_trim(nth(2, ex))))
                        }
                    }
                }
            } else {
                cons(true, raw_forms)
            };
            if head(exp_res).is_none() {
                tail(exp_res)
            } else {
                let forms = tail(exp_res);
                let tnames = xat_collect_type_names_loop(forms, None);
                let tdecls = xat_map_put_list(HashMap::new(), tnames);
                let (arities, names) = xat_collect_arities_loop(forms, HashMap::new(), None, tdecls);
                let ndefs = xat_list_len(names);
                let dup_defs = xat_find_dup_names_loop(names, HashMap::new(), None);
                let dup_types = xat_find_dup_names_loop(tnames, HashMap::new(), None);
                let issues = xat_static_audit(forms, arities);
                let bad_tr = xat_audit_tail_rec(forms);
                let bad_ns = xat_append_list(xat_check_ns_loop(names, None), xat_check_type_ns_loop(tnames, None));
                let bor_g = xat_phase0_t21_selfcheck(raw_forms);
                let fm_g = al_or(
                    xat_phase0_forward_macro_selfcheck(),
                    || xat_phase0_forward_macro_guard_compiler(raw_forms)
                );
                let t18g = al_or(
                    xat_phase0_t18c_guard_selfcheck(),
                    || al_or(xat_phase0_t18c_borrow_guard(raw_forms), || xat_phase0_t21a_guard(raw_forms))
                );
                if al_truthy(&(bor_g)) {
                    concat("Phase 0 linear length source guard: ", bor_g)
                } else if al_truthy(&(fm_g)) {
                    concat("Phase 0 forward-macro ordering guard: ", fm_g)
                } else if al_truthy(&(t18g)) {
                    concat("Phase 0 Wave-T18 borrow source guard: ", t18g)
                } else if (!dup_defs.is_none()) {
                    concat("Phase 0 duplicate def: ", head(dup_defs))
                } else if (!dup_types.is_none()) {
                    concat("Phase 0 duplicate type alias: ", head(dup_types))
                } else if (!issues.is_none()) {
                    concat("Phase 0 static issues (", xat_list_len(issues).to_string(), "): ", string_join(issues, ", "))
                } else if (!bad_tr.is_none()) {
                    concat("Phase 0 non-tail self-rec: ", head(bad_tr))
                } else if (!bad_ns.is_none()) {
                    concat("Phase 0 namespace violation: ", head(bad_ns))
                } else {
                    let tools_dir = if al_truthy(&(xat_contains(dir, "/"))) {
                        xat_path_join(parent_dir, "tools")
                    } else {
                        "tools"
                    };
                    let entries = sys_readdir(tools_dir);
                    let (sib_map0, fcnt0) = xat_scan_siblings_loop(tools_dir, entries, HashMap::new(), 0);
                    let (sib_map, fcnt) = xat_scan_tool_subdirs_loop(tools_dir, entries, sib_map0, fcnt0);
                    let dups = xat_find_collisions_loop(names, sib_map, None);
                    let w12_sc = xat_phase0_wave12_selfcheck();
                    let t7_sc = xat_phase0_t7_selfcheck();
                    let t9a_sc = xat_phase0_t9a_selfcheck();
                    let t9b_sc = xat_phase0_t9b_selfcheck();
                    let t9c_sc = xat_phase0_t9c_selfcheck();
                    let t11_sc = xat_phase0_t11_selfcheck();
                    let sl_sc = xat_phase0_size_lint_selfcheck();
                    let obj_err = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc))) {
                        None
                    } else {
                        xat_objdump_selfcheck()
                    };
                    let embed_err = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc)) ||
                            al_truthy(&(obj_err))) {
                        None
                    } else {
                        xat_check_std_embed_parity(dir)
                    };
                    let rg_err = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc)) ||
                            al_truthy(&(obj_err)) ||
                            al_truthy(&(embed_err))) {
                        None
                    } else {
                        xat_phase0_regress_lint(cfg.get("regress-dir"))
                    };
                    let root = xat_sl_root(dir);
                    let t_sl = sys_time_ns();
                    let ml_err = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc)) ||
                            al_truthy(&(obj_err)) ||
                            al_truthy(&(embed_err)) ||
                            al_truthy(&(rg_err))) {
                        None
                    } else {
                        xat_phase0_modlist_sync(root)
                    };
                    let t18_err = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc)) ||
                            al_truthy(&(obj_err)) ||
                            al_truthy(&(embed_err)) ||
                            al_truthy(&(rg_err)) ||
                            al_truthy(&(ml_err))) {
                        None
                    } else {
                        xat_phase0_t18_selfcheck(root)
                    };
                    let size_err = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc)) ||
                            al_truthy(&(obj_err)) ||
                            al_truthy(&(embed_err)) ||
                            al_truthy(&(rg_err)) ||
                            al_truthy(&(ml_err)) ||
                            al_truthy(&(t18_err))) {
                        None
                    } else {
                        xat_phase0_size_lint(root)
                    };
                    let r2_err = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc)) ||
                            al_truthy(&(obj_err)) ||
                            al_truthy(&(embed_err)) ||
                            al_truthy(&(rg_err)) ||
                            al_truthy(&(ml_err)) ||
                            al_truthy(&(t18_err)) ||
                            al_truthy(&(size_err))) {
                        None
                    } else {
                        xat_phase0_r2_lint(root)
                    };
                    let irvp_err = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc)) ||
                            al_truthy(&(obj_err)) ||
                            al_truthy(&(embed_err)) ||
                            al_truthy(&(rg_err)) ||
                            al_truthy(&(ml_err)) ||
                            al_truthy(&(t18_err)) ||
                            al_truthy(&(size_err)) ||
                            al_truthy(&(r2_err))) {
                        None
                    } else {
                        xat_phase0_irv_parity(root)
                    };
                    let sl_ms = xat_ms_since(t_sl);
                    let ip = if (al_truthy(&(dups)) ||
                            al_truthy(&(w12_sc)) ||
                            al_truthy(&(t7_sc)) ||
                            al_truthy(&(t9a_sc)) ||
                            al_truthy(&(t9b_sc)) ||
                            al_truthy(&(t9c_sc)) ||
                            al_truthy(&(t11_sc)) ||
                            al_truthy(&(sl_sc)) ||
                            al_truthy(&(obj_err)) ||
                            al_truthy(&(embed_err)) ||
                            al_truthy(&(rg_err)) ||
                            al_truthy(&(ml_err)) ||
                            al_truthy(&(t18_err)) ||
                            al_truthy(&(size_err)) ||
                            al_truthy(&(r2_err)) ||
                            al_truthy(&(irvp_err))) {
                        None
                    } else {
                        xat_phase0_init_prefix(comp)
                    };
                    let ms = xat_ms_since(t0);
                    if (!dups.is_none()) {
                        concat("Phase 0 tools/src name collision: ", head(dups))
                    } else if (!w12_sc.is_none()) {
                        concat("Phase 0 Wave 1+2 auditor self-check: ", w12_sc)
                    } else if (!t7_sc.is_none()) {
                        concat("Phase 0 Wave T7 auditor self-check: ", t7_sc)
                    } else if (!t9a_sc.is_none()) {
                        concat("Phase 0 Wave T9A auditor self-check: ", t9a_sc)
                    } else if (!t9b_sc.is_none()) {
                        concat("Phase 0 Wave T9B auditor self-check: ", t9b_sc)
                    } else if (!t9c_sc.is_none()) {
                        concat("Phase 0 Wave T9C auditor self-check: ", t9c_sc)
                    } else if (!t11_sc.is_none()) {
                        concat("Phase 0 Wave T11 auditor self-check: ", t11_sc)
                    } else if (!sl_sc.is_none()) {
                        concat("Phase 0 size-lint self-check: ", sl_sc)
                    } else if al_truthy(&(obj_err)) {
                        concat("Phase 0 objdump sanity self-check: ", obj_err)
                    } else if al_truthy(&(embed_err)) {
                        embed_err
                    } else if al_truthy(&(rg_err)) {
                        concat("Phase 0 regress corpus lint: ", rg_err)
                    } else if al_truthy(&(ml_err)) {
                        concat("Phase 0 compiler module-list parity: ", ml_err)
                    } else if al_truthy(&(t18_err)) {
                        concat("Phase 0 Wave-T18 Stage-0 source guard: ", t18_err)
                    } else if al_truthy(&(size_err)) {
                        concat("Phase 0 size ratchet (docs/REFACTORING-PLAN.md section 2): ", size_err)
                    } else if al_truthy(&(r2_err)) {
                        concat("Phase 0 R2 kind-64 / TC-offset lint: ", r2_err)
                    } else if al_truthy(&(irvp_err)) {
                        concat("Phase 0 compiler<->ir-verify helper-table parity: ", irvp_err)
                    } else if stringp(ip) {
                        concat("Phase 0 init-prefix budget (docs/internals.md): ", ip)
                    } else if (fcnt < 8) {
                        concat("Phase 0 tools scan found only ", fcnt.to_string(), " tools/*.aln files (expected >= 8) in ", tools_dir)
                    } else {
                        print(
                            concat("  [PASS] Phase 0 (", ms.to_string(), " ms): ", ndefs.to_string(), " defuns (", assembled.len().to_string(), " B), ", xat_list_len(xat_compiler_modules()).to_string(), "-mod==all, stdlib==embed, 0 static, 0 non-tail, xa- ns, 0 src/tools name collisions across ", sib_map.len().to_string(), " tool defuns (", fcnt.to_string(), " tools/*.aln + tools/<subdir>/*.aln files), tests/regress headers OK, ", if (ip < 0) {
                                "init prefix skipped (unsupported host), "
                            } else {
                                concat("init prefix ", ip.to_string(), " B <= ", xat_phase0_init_prefix_budget().to_string(), " B, ")
                            }, if al_truthy(&(xat_stat_exists(xat_path_join(root, "tools/size_ratchet.sexp")))) {
                                "module lists in sync + size ratchet OK ("
                            } else {
                                "module lists + size ratchet skipped (scratch --dir without a Makefile) ("
                            }, sl_ms.to_string(), " ms)")
                        );
                        None
                    }
                }
            }
        }
    }
}

/// Build the serialized IR/data/BSS program exercising x86-64 IR opcodes 0..75 (RIP-rel, SIB, rep-movsq, popcnt, lock atomics, pause).
pub fn xat_ir_test_args_str() -> Val {
    format_sexp(
        vec![
            vec![
                vec!["label", "_start"],
                vec!["push", 5],
                vec!["mov-rr", 5, 4],
                vec!["sub-ri", 4, 64],
                vec!["lea-rip", 12, "xa_bss_base"],
                vec!["mov-ri", 8, 100],
                vec!["mov-ripr", "g_slot", 8],
                vec!["mov-rrip", 9, "g_slot"],
                vec!["cmp-ri", 9, 100],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-mr", 12, 0, 9],
                vec!["mov-rm", 10, 12, 0],
                vec!["mov-rr", 13, 12],
                vec!["mov-mr", 13, 0, 10],
                vec!["mov-rm", 11, 13, 0],
                vec!["mov-mr", 5, -8, 11],
                vec!["mov-rm", 14, 5, -8],
                vec!["mov-mr", 4, 16, 14],
                vec!["mov-rm", 15, 4, 16],
                vec!["cmp-rr", 15, 8],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 1, 3],
                vec!["mov-ri", 0, 305419896],
                vec!["mov-xr32", 12, 1, 0],
                vec!["mov-rx32", 2, 12, 1],
                vec!["cmp-rr", 2, 0],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 0, 18838586676582],
                vec!["mov-xr64", 12, 1, 0],
                vec!["mov-rx64", 2, 12, 1],
                vec!["cmp-rr", 2, 0],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 0, 0],
                vec!["mov-ri", 8, 0],
                vec!["mov-ri", 15, 0],
                vec!["cmp-rr", 0, 15],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 3, 7],
                vec!["test-ri", 3, 7],
                vec!["jcc", "e", "fail_exit"],
                vec!["mov-ri", 7, 8],
                vec!["test-ri", 7, 7],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 15, 16],
                vec!["test-ri", 15, 7],
                vec!["jcc", "ne", "fail_exit"],
                vec!["push-i", 7],
                vec!["pop", 0],
                vec!["cmp-ri", 0, 7],
                vec!["jcc", "ne", "fail_exit"],
                vec!["push-i", 1000],
                vec!["pop", 0],
                vec!["cmp-ri", 0, 1000],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 0, 18838586676582],
                vec!["mov-mr", 12, 64, 0],
                vec!["mov-mr", 12, 72, 0],
                vec!["lea-rm", 6, 12, 64],
                vec!["lea-rm", 7, 12, 96],
                vec!["mov-ri", 1, 2],
                vec!["rep-movsq"],
                vec!["mov-rm", 2, 12, 104],
                vec!["cmp-rr", 2, 0],
                vec!["jcc", "ne", "fail_exit"],
                vec!["align16"],
                vec!["lea-rip", 3, "sum_sq"],
                vec!["mov-ri", 7, 10],
                vec!["call-r", 3],
                vec!["cmp-ri", 0, 385],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 0, -17],
                vec!["cqo"],
                vec!["mov-ri", 1, 5],
                vec!["idiv-r", 1],
                vec!["cmp-ri", 0, -3],
                vec!["jcc", "ne", "fail_exit"],
                vec!["cmp-ri", 2, -2],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 0, 7],
                vec!["shl-ri", 0, 3],
                vec!["sar-ri", 0, 1],
                vec!["neg-r", 0],
                vec!["cmp-ri", 0, -28],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 8, 21930],
                vec!["popcnt-rr", 9, 8],
                vec!["cmp-ri", 9, 8],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 0, 10],
                vec!["mov-mr", 12, 128, 0],
                vec!["mov-ri", 1, 5],
                vec!["lock-xadd-mr", 12, 128, 1],
                vec!["cmp-ri", 1, 10],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-rm", 0, 12, 128],
                vec!["cmp-ri", 0, 15],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 1, 20],
                vec!["lock-xchg-mr", 12, 128, 1],
                vec!["cmp-ri", 1, 15],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-ri", 0, 20],
                vec!["mov-ri", 1, 33],
                vec!["lock-cmpxchg-mr", 12, 128, 1],
                vec!["jcc", "ne", "fail_exit"],
                vec!["mov-rm", 0, 12, 128],
                vec!["cmp-ri", 0, 33],
                vec!["jcc", "ne", "fail_exit"],
                vec!["pause"],
                vec!["lea-rip", 6, "msg_ok"],
                vec!["mov-ri", 1, 0],
                vec!["label", "cp_loop"],
                vec!["cmp-ri", 1, 7],
                vec!["jcc", "ge", "cp_done"],
                vec!["movzx-rx8", 0, 6, 1],
                vec!["mov-xr8", 12, 1, 0],
                vec!["add-ri", 1, 1],
                vec!["jmp", "cp_loop"],
                vec!["label", "cp_done"],
                vec!["mov-ri", 0, 1],
                vec!["mov-ri", 7, 1],
                vec!["mov-rr", 6, 12],
                vec!["mov-ri", 2, 7],
                vec!["syscall"],
                vec!["mov-ri", 0, 60],
                vec!["mov-ri", 7, 42],
                vec!["syscall"],
                vec!["label", "fail_exit"],
                vec!["mov-ri", 0, 60],
                vec!["mov-ri", 7, 1],
                vec!["syscall"],
                vec!["label", "sum_sq"],
                vec!["mov-ri", 0, 0],
                vec!["label", "sq_loop"],
                vec!["cmp-ri", 7, 0],
                vec!["jcc", "le", "sq_done"],
                vec!["mov-rr", 1, 7],
                vec!["imul-rr", 1, 7],
                vec!["add-rr", 0, 1],
                vec!["sub-ri", 7, 1],
                vec!["jmp", "sq_loop"],
                vec!["label", "sq_done"],
                vec!["ret"]
            ],
            vec![
                vec!["label", "g_slot"],
                vec!["quad-data", 0],
                vec!["label", "msg_ok"],
                vec!["ascii", "OK:385\n"],
                vec!["align8"]
            ],
            256
        ]
    )
}

/// True for an exact Wave-T18 borrow head name (lowercased): never a prefix match, so `&rest` and `&open` are not.
pub fn xat_t18c_bor_head_p(s: String) -> bool {
    (
        (s == "&vec") ||
        (
            (s == "&map") ||
            (
                (s == "&record") ||
                (
                    (s == "&strbuf") ||
                    (
                        (s == "&i64-vec") ||
                        ((s == "&f64-vec") || ((s == "&f32-vec") || ((s == "&i32-vec") || (s == "&u8-vec"))))
                    )
                )
            )
        )
    )
}

/// Wave-T18 Stage-0 source guard (docs/WAVE-T18-DESIGN.md Section 11.5, borrow part): no compiler module may use a
/// `&` borrow type, so the cold bootstrap never needs to understand one. String literals naming the heads (the
/// compiler's own tables) are not symbols and pass. Returns an error string or nil.
pub fn xat_phase0_t18c_borrow_guard(forms: Val) -> Val {
    xat_t18c_guard_loop(vec![forms])
}

/// Explicit-stack worker of `xat-phase0-t18c-borrow-guard`: a message naming the offending symbol, or nil.
pub fn xat_t18c_guard_loop(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        if pairp(x) {
            xat_t18c_guard_loop(cons(head(x), cons(tail(x), tail(stk))))
        } else if (symbolp(x) &&
            (!x.is_none()) &&
            al_truthy(&(xat_t18c_bor_head_p(string_downcase(x.to_string()))))) {
            concat("borrow type ", concat(x.to_string(), " used in a compiler module"))
        } else {
            xat_t18c_guard_loop(tail(stk))
        }
    }
}

/// Self-check of the borrow guard: a `(&vec i64)` parameter is caught, while `&rest`, `&open` and a string are not.
pub fn xat_phase0_t18c_guard_selfcheck() -> Val {
    if (xat_phase0_t18c_borrow_guard(xa_std_parse_lisp("(def xa-f ((v (&vec i64))) 0)"))).is_none() {
        "auditor self-check: a (&vec i64) parameter was not caught"
    } else if al_truthy(&(xat_phase0_t18c_borrow_guard(xa_std_parse_lisp("(def xa-g (a &rest r) (list a \"&vec\" (quote &open)))")))) {
        "auditor self-check: &rest, &open or a string literal was taken for a borrow type"
    } else {
        None
    }
}

/// Lowercase symbol name string, or nil when `x` is not a non-nil symbol.
// local
fn xat_fm_sym_name(x: Val) -> Val {
    if (symbolp(x) && (!x.is_none())) {
        string_downcase(x.to_string())
    } else {
        None
    }
}

/// Collect `(defmacro <name> ...)` inside a `(module <name> <body...>)` form, failing on duplicate `defmacro`.
// local
fn xat_fm_collect_mod_defs(body: Val, idx: i64, defs: Val) -> Val {
    if (!pairp(body)) {
        cons(true, defs)
    } else {
        let f = head(body);
        let h = (if pairp(f) { xat_fm_sym_name(head(f)) } else { None });
        if ((h == "defmacro") && pairp(tail(f))) {
            let mn = xat_fm_sym_name(head(tail(f)));
            if mn.is_none() {
                xat_fm_collect_mod_defs(tail(body), idx, defs)
            } else if defs.contains_key(mn) {
                cons(
                    None,
                    concat("duplicate defmacro ", mn, " inside module at top-level form #", idx.to_string(), " (first defined at form #", defs.get(mn).to_string(), ")")
                )
            } else {
                xat_fm_collect_mod_defs(tail(body), idx, map_put(defs, mn, idx))
            }
        } else {
            xat_fm_collect_mod_defs(tail(body), idx, defs)
        }
    }
}

/// Collect top-level and module-level `(defmacro <name> ...)` first definition indices; fails on duplicate `defmacro`.
// local
fn xat_fm_collect_defs(forms: Val, idx: i64, defs: Val) -> Val {
    if forms.is_none() {
        cons(true, defs)
    } else {
        let f = head(forms);
        let h = (if pairp(f) { xat_fm_sym_name(head(f)) } else { None });
        if ((h == "defmacro") && pairp(tail(f))) {
            let mn = xat_fm_sym_name(head(tail(f)));
            if mn.is_none() {
                xat_fm_collect_defs(tail(forms), al_wrap((idx + 1)), defs)
            } else if defs.contains_key(mn) {
                cons(
                    None,
                    concat("duplicate defmacro ", mn, " at top-level form #", idx.to_string(), " (first defined at form #", defs.get(mn).to_string(), ")")
                )
            } else {
                xat_fm_collect_defs(tail(forms), al_wrap((idx + 1)), map_put(defs, mn, idx))
            }
        } else if ((h == "module") && pairp(tail(f)) && pairp(tail(tail(f)))) {
            let mr = xat_fm_collect_mod_defs(tail(tail(f)), idx, defs);
            if head(mr).is_none() {
                mr
            } else {
                xat_fm_collect_defs(tail(forms), al_wrap((idx + 1)), tail(mr))
            }
        } else {
            xat_fm_collect_defs(tail(forms), al_wrap((idx + 1)), defs)
        }
    }
}

/// Bind parameter names from a `def`/`lambda`/`fn` parameter list (supporting typed `(p T)` and `&rest`) into `env`.
// local
fn xat_fm_bind_params(ps: Val, env: Val) -> Val {
    if (!pairp(ps)) {
        env
    } else {
        let p = head(ps);
        let pn = (if symbolp(p) { xat_fm_sym_name(p) } else { (if (pairp(p) && symbolp(head(p))) { xat_fm_sym_name(head(p)) } else { None }) });
        if (pn.is_none() || (pn == "&rest")) {
            xat_fm_bind_params(tail(ps), env)
        } else {
            xat_fm_bind_params(tail(ps), map_put(env, pn, true))
        }
    }
}

/// Skip optional `-> <ret>` and `!cap` / `(!cap ...)` effect specs at the start of a `def` body.
// local
fn xat_fm_skip_def_sig(body: Val) -> Val {
    let b1 = if (pairp(body) && (xat_fm_sym_name(head(body)) == "->") && pairp(tail(body))) {
        tail(tail(body))
    } else {
        body
    };
    let h = (if pairp(b1) { head(b1) } else { None });
    let is_eff = (
        (
            symbolp(h) &&
            ((!h.is_none()) && ((h.to_string().len() > 1) && (al_at(h.to_string(), 0) == 33)))
        ) ||
        (
            pairp(h) &&
            (
                symbolp(head(h)) &&
                (
                    (!head(h).is_none()) &&
                    ((head(h).to_string().len() > 1) && (al_at(head(h).to_string(), 0) == 33))
                )
            )
        )
    );
    if (al_truthy(&(is_eff)) && pairp(tail(b1))) {
        tail(b1)
    } else {
        b1
    }
}

/// Push every expression in `xs` onto the forward-macro walker stack with `(env . qq-depth)`.
// local
fn xat_fm_push_all(xs: Val, env: Val, qq: i64, stk: Val) -> Val {
    if (!pairp(xs)) {
        stk
    } else {
        xat_fm_push_all(tail(xs), env, qq, cons(vec![head(xs), env, qq], stk))
    }
}

/// Push `let` binding init expressions in `env` and collect bound variable names into `env2`.
// local
fn xat_fm_push_let(binds: Val, env: Val, stk: Val, env2: Val) -> Val {
    if (!pairp(binds)) {
        cons(stk, env2)
    } else {
        let b = head(binds);
        if (pairp(b) && symbolp(head(b))) {
            let vn = xat_fm_sym_name(head(b));
            let stk1 = (if pairp(tail(b)) { cons(vec![head(tail(b)), env, 0], stk) } else { stk });
            xat_fm_push_let(tail(binds), env, stk1, (if al_truthy(&(vn)) { map_put(env2, vn, true) } else { env2 }))
        } else if symbolp(b) {
            let vn = xat_fm_sym_name(b);
            xat_fm_push_let(tail(binds), env, stk, (if al_truthy(&(vn)) { map_put(env2, vn, true) } else { env2 }))
        } else {
            xat_fm_push_let(tail(binds), env, stk, env2)
        }
    }
}

/// Push `let*` binding init expressions sequentially, extending `env` after each binding.
// local
fn xat_fm_push_let_star(binds: Val, env: Val, stk: Val) -> Val {
    if (!pairp(binds)) {
        cons(stk, env)
    } else {
        let b = head(binds);
        if (pairp(b) && symbolp(head(b))) {
            let vn = xat_fm_sym_name(head(b));
            let stk1 = (if pairp(tail(b)) { cons(vec![head(tail(b)), env, 0], stk) } else { stk });
            xat_fm_push_let_star(tail(binds), (if al_truthy(&(vn)) { map_put(env, vn, true) } else { env }), stk1)
        } else if symbolp(b) {
            let vn = xat_fm_sym_name(b);
            xat_fm_push_let_star(tail(binds), (if al_truthy(&(vn)) { map_put(env, vn, true) } else { env }), stk)
        } else {
            xat_fm_push_let_star(tail(binds), env, stk)
        }
    }
}

/// Push `cond` clause test and body expressions onto `stk` without treating clause heads as calls.
// local
fn xat_fm_push_cond(clauses: Val, env: Val, stk: Val) -> Val {
    if (!pairp(clauses)) {
        stk
    } else {
        let cl = head(clauses);
        xat_fm_push_cond(tail(clauses), env, (if pairp(cl) { xat_fm_push_all(cl, env, 0, stk) } else { stk }))
    }
}

/// Push `case` clause body expressions onto `stk` while skipping quoted key datums.
// local
fn xat_fm_push_case(clauses: Val, env: Val, stk: Val) -> Val {
    if (!pairp(clauses)) {
        stk
    } else {
        let cl = head(clauses);
        xat_fm_push_case(tail(clauses), env, (if (pairp(cl) && pairp(tail(cl))) { xat_fm_push_all(tail(cl), env, 0, stk) } else { stk }))
    }
}

/// Bind pattern variable names from a `match` pattern (skipping `_`, literals, and constructor heads) into `env`.
// local
fn xat_fm_bind_pat_stk(pstk: Val, env: Val) -> Val {
    if pstk.is_none() {
        env
    } else {
        let p = head(pstk);
        let rest = tail(pstk);
        if (symbolp(p) && (!p.is_none())) {
            let pn = xat_fm_sym_name(p);
            if (pn.is_none() || (pn == "_") || (pn == "t") || (pn == "nil")) {
                xat_fm_bind_pat_stk(rest, env)
            } else {
                xat_fm_bind_pat_stk(rest, map_put(env, pn, true))
            }
        } else if pairp(p) {
            xat_fm_bind_pat_stk(xat_fm_push_pat_args(tail(p), rest), env)
        } else {
            xat_fm_bind_pat_stk(rest, env)
        }
    }
}

/// Push sub-patterns of a compound `match` pattern onto the pattern-binding stack.
// local
fn xat_fm_push_pat_args(xs: Val, pstk: Val) -> Val {
    if (!pairp(xs)) {
        pstk
    } else {
        xat_fm_push_pat_args(tail(xs), cons(head(xs), pstk))
    }
}

/// Push `match` clause bodies onto `stk` with each clause's pattern variables bound in `env`.
// local
fn xat_fm_push_match(clauses: Val, env: Val, stk: Val) -> Val {
    if (!pairp(clauses)) {
        stk
    } else {
        let cl = head(clauses);
        if (pairp(cl) && pairp(tail(cl))) {
            let env2 = xat_fm_bind_pat_stk(vec![head(cl)], env);
            xat_fm_push_match(tail(clauses), env, xat_fm_push_all(tail(cl), env2, 0, stk))
        } else {
            xat_fm_push_match(tail(clauses), env, stk)
        }
    }
}

/// Explicit-stack worker checking one top-level form at `idx` for calls to any `defmacro` defined at `def-idx > idx`.
/// Returns `(cons err used)` where `err` is nil on success and `used` tracks hit allowlist keys.
// local
fn xat_fm_walk(stk: Val, idx: i64, caller: String, defs: Val, allow: Val, used: Val) -> Val {
    if stk.is_none() {
        cons(None, used)
    } else {
        let item = head(stk);
        let rest = tail(stk);
        let ex = al_at(item, 0);
        let env = al_at(item, 1);
        let qq = al_at(item, 2);
        if (!pairp(ex)) {
            xat_fm_walk(rest, idx, caller, defs, allow, used)
        } else {
            let h = xat_fm_sym_name(head(ex));
            let args = tail(ex);
            if (qq > 0) {
                if (h == "quasiquote") {
                    xat_fm_walk((if pairp(args) { cons(vec![head(args), env, al_wrap((qq + 1))], rest) } else { rest }), idx, caller, defs, allow, used)
                } else if ((h == "unquote") || (h == "unquote-splicing")) {
                    xat_fm_walk((if pairp(args) { cons(vec![head(args), env, al_wrap((qq - 1))], rest) } else { rest }), idx, caller, defs, allow, used)
                } else {
                    xat_fm_walk(cons(vec![head(ex), env, qq], cons(vec![args, env, qq], rest)), idx, caller, defs, allow, used)
                }
            } else if ((h == "quote") || (h == "defmacro") || (h == "struct") || (h == "defstruct")) {
                xat_fm_walk(rest, idx, caller, defs, allow, used)
            } else if (h == "quasiquote") {
                xat_fm_walk((if pairp(args) { cons(vec![head(args), env, 1], rest) } else { rest }), idx, caller, defs, allow, used)
            } else if ((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local")) {
                if (pairp(args) && pairp(tail(args))) {
                    let env2 = xat_fm_bind_params(head(tail(args)), env);
                    let body = xat_fm_skip_def_sig(tail(tail(args)));
                    xat_fm_walk(xat_fm_push_all(body, env2, 0, rest), idx, caller, defs, allow, used)
                } else {
                    xat_fm_walk(rest, idx, caller, defs, allow, used)
                }
            } else if ((h == "lambda") || (h == "fn")) {
                if pairp(args) {
                    let env2 = xat_fm_bind_params(head(args), env);
                    xat_fm_walk(xat_fm_push_all(tail(args), env2, 0, rest), idx, caller, defs, allow, used)
                } else {
                    xat_fm_walk(rest, idx, caller, defs, allow, used)
                }
            } else if (h == "let") {
                if pairp(args) {
                    if (symbolp(head(args)) && (!head(args).is_none()) && pairp(tail(args))) {
                        let ln = xat_fm_sym_name(head(args));
                        let lr = xat_fm_push_let(head(tail(args)), env, rest, (if al_truthy(&(ln)) { map_put(env, ln, true) } else { env }));
                        xat_fm_walk(xat_fm_push_all(tail(tail(args)), tail(lr), 0, head(lr)), idx, caller, defs, allow, used)
                    } else {
                        let lr = xat_fm_push_let(head(args), env, rest, env);
                        xat_fm_walk(xat_fm_push_all(tail(args), tail(lr), 0, head(lr)), idx, caller, defs, allow, used)
                    }
                } else {
                    xat_fm_walk(rest, idx, caller, defs, allow, used)
                }
            } else if (h == "let*") {
                if pairp(args) {
                    let lr = xat_fm_push_let_star(head(args), env, rest);
                    xat_fm_walk(xat_fm_push_all(tail(args), tail(lr), 0, head(lr)), idx, caller, defs, allow, used)
                } else {
                    xat_fm_walk(rest, idx, caller, defs, allow, used)
                }
            } else if (h == "bind") {
                if (pairp(args) && pairp(tail(args))) {
                    let env2 = xat_fm_bind_params(head(args), env);
                    let stk1 = cons(vec![head(tail(args)), env, 0], rest);
                    xat_fm_walk(xat_fm_push_all(tail(tail(args)), env2, 0, stk1), idx, caller, defs, allow, used)
                } else {
                    xat_fm_walk(rest, idx, caller, defs, allow, used)
                }
            } else if (h == "cond") {
                xat_fm_walk(xat_fm_push_cond(args, env, rest), idx, caller, defs, allow, used)
            } else if (h == "case") {
                if pairp(args) {
                    let stk1 = cons(vec![head(args), env, 0], xat_fm_push_case(tail(args), env, rest));
                    xat_fm_walk(stk1, idx, caller, defs, allow, used)
                } else {
                    xat_fm_walk(rest, idx, caller, defs, allow, used)
                }
            } else if (h == "match") {
                if pairp(args) {
                    let stk1 = cons(vec![head(args), env, 0], xat_fm_push_match(tail(args), env, rest));
                    xat_fm_walk(stk1, idx, caller, defs, allow, used)
                } else {
                    xat_fm_walk(rest, idx, caller, defs, allow, used)
                }
            } else if ((!h.is_none()) && defs.contains_key(h) && (!env.contains_key(h)) && (idx < defs.get(h))) {
                let akey = concat(caller, ":", h);
                if (al_truthy(&(allow)) && allow.contains_key(akey)) {
                    xat_fm_walk(xat_fm_push_all(args, env, 0, rest), idx, caller, defs, allow, map_put(used, akey, true))
                } else {
                    cons(
                        concat("forward macro call (", h, ") in ", caller, " (top-level form #", idx.to_string(), ") before (defmacro ", h, " ...) at form #", defs.get(h).to_string()),
                        used
                    )
                }
            } else {
                let stk1 = (if pairp(head(ex)) { cons(vec![head(ex), env, 0], rest) } else { rest });
                xat_fm_walk(xat_fm_push_all(args, env, 0, stk1), idx, caller, defs, allow, used)
            }
        }
    }
}

/// Extract a human-readable top-level caller name for diagnostics.
// local
fn xat_fm_caller_name(f: Val, idx: i64) -> String {
    let h = (if pairp(f) { xat_fm_sym_name(head(f)) } else { None });
    if (((h == "def") || (h == "def-") || (h == "defun") || (h == "defun-local")) && pairp(tail(f))) {
        let hdr = head(tail(f));
        if symbolp(hdr) {
            hdr.to_string()
        } else if (pairp(hdr) && symbolp(head(hdr))) {
            head(hdr).to_string()
        } else {
            concat("top-level#", idx.to_string())
        }
    } else {
        concat("top-level#", idx.to_string())
    }
}

/// Verify every key in `allow` was exercised by the scan so stale allowlist entries fail closed as a ratchet.
// local
fn xat_fm_check_stale_allow(keys: Val, used: Val) -> Val {
    if keys.is_none() {
        None
    } else {
        let k = head(keys);
        if (!used.contains_key(k)) {
            concat("stale forward-macro allowlist entry: ", k, " (remove from allowlist)")
        } else {
            xat_fm_check_stale_allow(tail(keys), used)
        }
    }
}

/// Scan all top-level forms in order, failing on any forward macro invocation or stale allowlist entry.
// local
fn xat_fm_scan_forms(forms: Val, idx: i64, defs: Val, allow: Val, used: Val) -> Val {
    if forms.is_none() {
        if al_truthy(&(allow)) {
            xat_fm_check_stale_allow(map_keys(allow), used)
        } else {
            None
        }
    } else {
        let f = head(forms);
        let caller = xat_fm_caller_name(f, idx);
        let wr = xat_fm_walk(vec![vec![f, HashMap::new(), 0]], idx, caller, defs, allow, used);
        if al_truthy(&(head(wr))) {
            head(wr)
        } else {
            xat_fm_scan_forms(tail(forms), al_wrap((idx + 1)), defs, allow, tail(wr))
        }
    }
}

/// Run the forward-macro ordering guard with an optional allowlist (ratcheted for stale entries).
// local
fn xat_fm_run_guard(raw_forms: Val, allow: Val) -> Val {
    let dr = xat_fm_collect_defs(raw_forms, 0, HashMap::new());
    if head(dr).is_none() {
        tail(dr)
    } else if (tail(dr).len() == 0) {
        if al_truthy(&(allow)) {
            xat_fm_check_stale_allow(map_keys(allow), HashMap::new())
        } else {
            None
        }
    } else {
        xat_fm_scan_forms(raw_forms, 0, tail(dr), allow, HashMap::new())
    }
}

/// Phase 0 static forward-macro ordering guard (strict, zero allowlist): every call to a `defmacro` must appear
/// after its `(defmacro ...)` definition so cold Stage-0 bootstrap never fails where warm Stage-2 passes.
pub fn xat_phase0_forward_macro_guard(raw_forms: Val) -> Val {
    xat_fm_run_guard(raw_forms, None)
}

/// Compiler-tree wrapper for `xat-phase0-forward-macro-guard`: strictly zero waivers (`nil` allowlist).
pub fn xat_phase0_forward_macro_guard_compiler(raw_forms: Val) -> Val {
    xat_fm_run_guard(raw_forms, None)
}

/// Self-check of the forward-macro ordering guard covering post-def use, forward use, lexical shadowing,
/// struct/match/named-let forms, quote/quasiquote data, duplicate defmacro (top & module), and stale allowlist.
pub fn xat_phase0_forward_macro_selfcheck() -> Val {
    let ok_post = "(defmacro xa-m (x) x) (def xa-f (a) (xa-m a))";
    let bad_fwd = "(def xa-f (a) (xa-m a)) (defmacro xa-m (x) x)";
    let ok_shadow = "(def xa-f (xa-m) (xa-m 1)) (def xa-g (x) (let ((xa-m x)) (xa-m 1))) (def xa-h (x) (let* ((xa-m x)) (xa-m 1))) (def xa-k () (lambda (xa-m) (xa-m 1))) (defmacro xa-m (x) x)";
    let ok_forms = "(struct xa-s (xa-m i64)) (defstruct xa-s2 (xa-m i64)) (def xa-f (v) (match v ((Some xa-m) (xa-m 1)))) (def xa-g () (let xa-m ((n 0)) (if (= n 0) 0 (xa-m 0)))) (defmacro xa-m (x) x)";
    let ok_quote = "(def xa-f () (list '(xa-m 1) `(xa-m 2))) (defmacro xa-m (x) x)";
    let bad_unq = "(def xa-f () `(ok ,(xa-m 1))) (defmacro xa-m (x) x)";
    let bad_dup = "(defmacro xa-m (x) x) (defmacro xa-m (x) x)";
    let bad_mdup = "(module M (defmacro xa-m (x) x) (defmacro xa-m (y) y))";
    if al_truthy(&(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_post)))) {
        "forward-macro self-check: valid post-defmacro use was rejected"
    } else if xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_fwd)).is_none() {
        "forward-macro self-check: forward macro call before defmacro was not caught"
    } else if al_truthy(&(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_shadow)))) {
        "forward-macro self-check: lexically shadowed macro name was falsely rejected"
    } else if al_truthy(&(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_forms)))) {
        "forward-macro self-check: struct/match/named-let binding was falsely rejected"
    } else if al_truthy(&(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_quote)))) {
        "forward-macro self-check: quoted/quasiquoted macro name was falsely rejected"
    } else if xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_unq)).is_none() {
        "forward-macro self-check: unquoted forward macro call inside quasiquote was not caught"
    } else if xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_dup)).is_none() {
        "forward-macro self-check: duplicate defmacro was not caught"
    } else if xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_mdup)).is_none() {
        "forward-macro self-check: duplicate defmacro inside module was not caught"
    } else if (xat_fm_run_guard(xa_std_parse_lisp(ok_post), HashMap::from([("xa-f:xa-m", true)]))).is_none() {
        "forward-macro self-check: stale allowlist entry was not caught"
    } else {
        None
    }
}

