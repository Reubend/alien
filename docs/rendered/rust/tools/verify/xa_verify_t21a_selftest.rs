// [Alien pure view (rust) | 10 fns, 0 structs | 3 effectful]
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

/// Shared refined Port newtype declaration (raw source form).
// local
fn xan_st_t21a_port() -> String {
    "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))"
}

/// Shared refined Port newtype declaration in the compiler `--macroexpand` carrier form.
// local
fn xan_st_t21a_port_carrier() -> String {
    "(struct port (val (__xa_ntbase (i64 p (and (>= p 1) (<= p 65535))))))"
}

/// Wave-T21A positive verification programs: each must verify cleanly with zero errors.
// local
fn xan_st_t21a_good() -> Val {
    let port = xan_st_t21a_port();
    let portc = xan_st_t21a_port_carrier();
    vec![
        concat("(newtype UserId i64)", " (def ok-id ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))", " (def ok-upd ((u UserId) (y i64)) -> i64 (ensures (= result y)) (userid-val (userid-with-val u y)))", " (def ok-p ((u UserId)) -> bool (ensures result) (userid-p u))"),
        concat("(struct userid (val (__xa_ntbase i64)))", " (def ok-c ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
        concat("(newtype Meters f64)", " (def ok-m ((m Meters)) -> Meters (make-meters (meters-val m)))", " (def ok-mp ((m Meters)) -> bool (ensures result) (meters-p m))"),
        concat("(newtype Price f64 amount)", " (def ok-pr ((p Price)) -> Price (price-with-amount p (price-amount p)))"),
        concat("(newtype Name str)", " (def ok-s ((s str)) -> i64 (ensures (= result (len s))) (len (name-val (make-name s))))", " (def ok-sp ((n Name)) -> bool (ensures result) (name-p n))"),
        concat("(newtype (Tagged a) a)", " (def ok-tg ((x i64)) -> i64 (ensures (= result x)) (tagged-val (make-tagged x)))"),
        concat("(struct User (uid i64)) (newtype (Id a) i64)", " (def ok-ph ((u (Id User))) -> i64 (ensures (= result (id-val u))) (id-val (make-id (id-val u))))"),
        concat("(newtype (Cb !e) (fn (i64) i64 !e))", " (def ok-cb ((x i64)) -> i64 (ensures (= result x)) x)"),
        concat(port, " (struct Server (port Port))", " (def mk-srv ((x i64)) -> Server (requires (and (>= x 1) (<= x 65535))) (make-Server (make-port x)))", " (def get-p ((s Server)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val (Server-port s)))", " (def ok-80 () -> i64 (ensures (= result 80)) (port-val (make-port 80)))", " (def ok-upd ((p Port)) -> i64 (ensures (= result 443)) (port-val (port-with-val p 443)))"),
        concat(portc, " (def ok-car ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def ok-car-mk () -> Port (make-port 443))"),
        concat("(struct port (val (__xa_ntbase i64) (and (>= val 1) (<= val 65535))))", " (def ok-car2 ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def ok-car2-mk () -> Port (make-port 443))"),
        concat("(newtype A i64) (newtype B A)", " (def ok-ch ((x i64)) -> i64 (ensures (= result x)) (a-val (b-val (make-b (make-a x)))))"),
        concat(port, " (newtype PrivPort (Port q (<= q 1023)))", " (def ok-pp ((p PrivPort)) -> i64 (ensures (and (>= result 1) (<= result 1023))) (port-val (privport-val p)))", " (def ok-pp-mk () -> PrivPort (make-privport (make-port 80)))"),
        concat("(module acct (export UserId make-userid userid-val) (newtype UserId i64))", " (import acct)", " (def ok-mod ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
        concat("(newtype Buf (!vec i64))", " (def peek ((b &Buf)) -> i64 (ensures (>= result 0)) (len (buf-val b)))"),
        concat("(newtype Names (vec str)) (newtype Ids i64-vec)", " (def nn ((n &Names)) -> i64 (ensures (>= result 0)) (vec-len (names-val n)))", " (def il ((m &Ids)) -> i64 (ensures (>= result 0)) (i64-vec-len (ids-val m)))", " (def both ((n &Names) (m &Ids)) -> i64 (ensures (>= result 0)) (+ (nn n) (il m)))"),
        concat("(struct OldBox ((val i64)))", " (def ok-old ((x i64)) -> i64 (ensures (= result x)) (OldBox-val (make-OldBox x)))"),
        concat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def ok-w ((w Wrap)) -> bool (ensures (eq result t)) (wrap-p w))", " (def ok-opt ((x (? Wrap))) -> bool (ensures (if (null x) (not result) (eq result t))) (if (null x) (wrap-p x) (wrap-p x)))", " (def ok-str ((s str)) -> bool (ensures (not result)) (wrap-p s))"),
        concat("(data Color Red Blue) (newtype CWrap Color)", " (def ok-c ((c CWrap)) -> bool (ensures (eq result t)) (cwrap-p c))", " (def ok-cs ((s str)) -> bool (ensures (not result)) (cwrap-p s))"),
        concat("(newtype Flag bool)", " (def ok-fs ((s str)) -> bool (ensures (eq result t)) (flag-p s))", " (def ok-ft ((x i64)) -> bool (ensures (eq result (> x 0))) (flag-val (make-flag (> x 0))))"),
        concat("(newtype BigChk i64)", " (def ok-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (not result)) (bigchk-p x))"),
        "(def ok-some-shad ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (x b)) x 0))",
        concat("(type Pos (i64 x (> x 0)))", " (def take-pos ((xs (list Pos))) -> i64 (len xs))", " (def ok-mul-pos ((x i64) (y i64)) -> i64 (requires (and (>= x 1) (<= x 100) (>= y 1) (<= y 100)))", "   (let ((xs (list (* x y)))) (take-pos xs)))")
    ]
}

/// Wave-T21A negative programs: `(source . expected-substring)`. Every case MUST be rejected.
// local
fn xan_st_t21a_bad() -> Val {
    let port = xan_st_t21a_port();
    let portc = xan_st_t21a_port_carrier();
    vec![
        cons(concat(port, " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
        cons(concat(portc, " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
        cons(
            concat(port, " (def bad () -> Port (make-port 70000))"),
            "could not prove requires of make-port"
        ),
        cons(
            concat(port, " (def bad ((p Port)) -> Port (port-with-val p 0))"),
            "could not prove requires of port-with-val"
        ),
        cons(
            concat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"),
            "Type mismatch in call to use-port"
        ),
        cons(
            concat(portc, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"),
            "Type mismatch in call to use-port"
        ),
        cons(
            concat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def forge (x) (use-port x))"),
            "cannot call typed/contracted function"
        ),
        cons(concat(port, " (def forge ((x any)) -> Port x)"), "Return type mismatch"),
        cons(
            concat(port, " (def forge ((x any)) -> Port (make-port x))"),
            "Type mismatch in call to make-port"
        ),
        cons(
            concat("(newtype NonNull (any x (not (null x))))", " (def use-nn ((v NonNull)) -> bool (ensures result) (not (null (nonnull-val v))))", " (def forge ((x any)) -> bool (ensures result) (use-nn x))"),
            "got any"
        ),
        cons(
            concat("(type MaybeInt (? i64)) (newtype SomeInt (MaybeInt x (not (null x))))", " (def use-si ((v SomeInt)) -> bool (ensures result) (not (null (someint-val v))))", " (def forge ((x MaybeInt)) -> bool (ensures result) (use-si x))"),
            "could not prove requires of use-si"
        ),
        cons(
            concat(port, " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))", " (def bad ((x i64)) -> i64 (ensures (>= result 1)) (use-port x))"),
            "could not prove requires of use-port"
        ),
        cons(
            concat(port, " (struct Server (port Port)) (def bad () -> Server (make-Server 0))"),
            "could not prove"
        ),
        cons("(def bad ((x i64)) -> i64 (->> x newtype))", "Invalid ->> step"),
        cons("(newtype or i64)", "newtype: invalid type name"),
        cons("(newtype (Box tuple) (list tuple))", "newtype: invalid type parameter"),
        cons("(newtype (Bad a a) a)", "newtype: duplicate type parameter"),
        cons("(newtype Bad !nil)", "newtype: invalid base type"),
        cons("(newtype Bad i64 p)", "newtype: invalid field name"),
        cons("(newtype Bad i64 _)", "newtype: invalid field name"),
        cons("(newtype A B) (newtype B A)", "newtype: cyclic newtype definition"),
        cons("(newtype (Buf N) (vec i64 N))", "newtype: length parameter"),
        cons(
            concat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def f ((x (or Wrap str))) -> bool (ensures (eq result t)) (wrap-p x))", " (def main () -> bool (f \"not-a-pt\"))"),
            "could not prove ensures in f"
        ),
        cons(
            concat("(struct Pt (x i64)) (newtype Wrap Pt)", " (def f ((x (? Wrap))) -> bool (ensures (eq result t)) (wrap-p x))", " (def main () -> bool (f nil))"),
            "could not prove ensures in f"
        ),
        cons(
            concat("(data Color Red Blue) (newtype CWrap Color)", " (def f ((x (or CWrap str))) -> bool (ensures (eq result t)) (cwrap-p x))"),
            "could not prove ensures in f"
        ),
        cons(
            concat("(newtype Flag bool)", " (def bad-flag ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (flag-val (make-flag b)))"),
            "Return type mismatch in bad-flag"
        ),
        cons(
            concat("(newtype Flag bool)", " (def bad-flag-eq ((b bool)) -> i64 (ensures (= result 1)) (if (or (eq (flag-val (make-flag b)) t) (eq (flag-val (make-flag b)) nil)) 1 0))"),
            "eq is unmodeled"
        ),
        cons(
            concat("(newtype BigChk i64)", " (def bad-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (eq result t)) (bigchk-p x))"),
            "could not prove ensures in bad-big"
        ),
        cons(
            "(newtype BadStrbuf strbuf) (def f ((x any)) -> bool (badstrbuf-p x))",
            "Unmodelled newtype predicate"
        )
    ]
}

/// Shared trait for the nominal-receiver cases: one `i64` method.
// local
fn xan_st_t21a_show() -> String {
    "(trait (Show a) (show ((x a)) -> i64))"
}

/// Wave-T21A trait cases that must verify: an `impl` on an unrefined and on a refined newtype, called directly and
/// through `(pack-dyn Show ...)`, a newtype impl next to its base's impl (distinct nominal dispatch), a struct field
/// of newtype type, and the impl and `dyn` contracts proved from the refinement invariant.
// local
fn xan_st_t21a_trait_good() -> Val {
    let port = xan_st_t21a_port();
    let show = xan_st_t21a_show();
    vec![
        concat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def ok-u ((n i64)) -> i64 (ensures (= result n)) (show (make-userid n)))"),
        concat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 1000))", " (impl (Show i64) (def show ((x i64)) -> i64 x))", " (def ok-two () -> i64 (ensures (= result 1007)) (+ (show (make-userid 5)) (show 7)))"),
        concat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def run ((d (dyn Show))) -> i64 (show d))", " (def ok-ud ((n i64)) -> i64 (run (pack-dyn Show (make-userid n))))"),
        concat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 1)) (port-val x)))", " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))", " (def ok-pd () -> i64 (run (pack-dyn Show (make-port 443))))", " (def ok-pp ((p Port)) -> i64 (ensures (<= result 65535)) (show p))"),
        concat(port, " (struct Server (port Port)) ", show, " (impl (Show Server) (def show ((x Server)) -> i64 (port-val (Server-port x))))", " (def ok-srv ((s Server)) -> i64 (ensures (>= result 1)) (show s))")
    ]
}

/// Wave-T21A trait cases that must be refuted or rejected: an unguarded `make-port` behind direct and `dyn` dispatch,
/// a false impl contract, an unrefined newtype that breaks a `dyn` contract, and the base type with no impl of its own.
// local
fn xan_st_t21a_trait_bad() -> Val {
    let port = xan_st_t21a_port();
    let show = xan_st_t21a_show();
    vec![
        cons(
            concat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (def mk ((n i64)) -> i64 (show (make-port n)))"),
            "could not prove requires of make-port"
        ),
        cons(
            concat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (def run ((d (dyn Show))) -> i64 (show d))", " (def mk ((n i64)) -> i64 (run (pack-dyn Show (make-port n))))"),
            "could not prove requires of make-port"
        ),
        cons(
            concat(port, " ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 2)) (port-val x)))"),
            "could not prove ensures in __xat_impl_show_port_show"
        ),
        cons(
            concat(port, " (newtype UserId i64) ", show, " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))", " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))", " (def main () -> i64 (+ (run (pack-dyn Show (make-port 80))) (run (pack-dyn Show (make-userid 0)))))"),
            "could not prove ensures in run"
        ),
        cons(
            concat("(newtype UserId i64) ", show, " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))", " (def f ((x i64)) -> i64 (show x))"),
            "Missing impl for trait method call show at type i64"
        )
    ]
}

/// Runs every positive Wave-T21A case, returning `(cons ok count-or-detail)`.
// local
// !caps: (!try)
fn xan_st_t21a_all_good(srcs: Val, n: i64) -> Val {
    if srcs.is_none() {
        cons(true, n)
    } else {
        let r = xan_verify_source(head(srcs));
        if al_truthy(&(head(r))) {
            xan_st_t21a_all_good(tail(srcs), al_wrap((n + 1)))
        } else {
            cons(None, concat(tail(r), " in: ", head(srcs)))
        }
    }
}

/// Runs every negative Wave-T21A case, asserting failure with the expected substring.
// local
// !caps: (!try)
fn xan_st_t21a_all_bad(cases: Val, n: i64) -> Val {
    if cases.is_none() {
        cons(true, n)
    } else {
        let r = xan_verify_source(head(head(cases)));
        if al_truthy(&(head(r))) {
            cons(None, concat("accepted: ", head(head(cases))))
        } else if (!(al_truthy(&(xan_str_contains_p(tail(r), tail(head(cases))))))) {
            cons(
                None,
                concat("wrong reason (", tail(r), ") expected (", tail(head(cases)), ") for: ", head(head(cases)))
            )
        } else {
            xan_st_t21a_all_bad(tail(cases), al_wrap((n + 1)))
        }
    }
}

/// Wave-T21 Pillar A self-test suite for alien-verify.
// !caps: (!io !try)
pub fn xan_st_t21a_newtypes() -> Val {
    let gr = xan_st_t21a_all_good(xan_append_fast(xan_st_t21a_good(), xan_st_t21a_trait_good()), 0);
    let br = xan_st_t21a_all_bad(xan_append_fast(xan_st_t21a_bad(), xan_st_t21a_trait_bad()), 0);
    let cnt = xan_verify_source(concat(xan_st_t21a_port(), " (def ok ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))", " (def mk () -> Port (make-port 80))"));
    let ok = if al_truthy(&(head(gr))) {
        if al_truthy(&(head(br))) {
            if al_truthy(&(head(cnt))) {
                ((al_at(tail(cnt), 3) > 0) && (al_at(tail(cnt), 4) > 0))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    xan_st_report(
        "t21a-newtypes",
        ok,
        (if (!al_truthy(&(head(gr)))) { concat("positive suite failed: ", tail(gr).to_string()) } else { (if (!al_truthy(&(head(br)))) { concat("negative suite failed: ", tail(br).to_string()) } else { (if (!al_truthy(&(head(cnt)))) { concat("counted positive failed: ", tail(cnt).to_string()) } else { concat("positive=", tail(gr).to_string(), " rejected=", tail(br).to_string(), "/", tail(br).to_string(), " vcs=", (al_at(tail(cnt), 3)).to_string(), " kernel_certs=", (al_at(tail(cnt), 4)).to_string()) }) }) })
    )
}

