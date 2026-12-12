% [Alien pure view (erlang) | 10 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xan_st_t21a_newtypes/0]).

%% Shared refined Port newtype declaration (raw source form).
% local
% -spec xan_st_t21a_port() -> string().
xan_st_t21a_port() ->
    "(newtype Port (i64 p (and (>= p 1) (<= p 65535))))".

%% Shared refined Port newtype declaration in the compiler `--macroexpand` carrier form.
% local
% -spec xan_st_t21a_port_carrier() -> string().
xan_st_t21a_port_carrier() ->
    "(struct port (val (__xa_ntbase (i64 p (and (>= p 1) (<= p 65535))))))".

%% Wave-T21A positive verification programs: each must verify cleanly with zero errors.
% local
xan_st_t21a_good() ->
    Port = xan_st_t21a_port(),
    Portc = xan_st_t21a_port_carrier(),
    [
        ("(newtype UserId i64)" ++ " (def ok-id ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))" ++ " (def ok-upd ((u UserId) (y i64)) -> i64 (ensures (= result y)) (userid-val (userid-with-val u y)))" ++ " (def ok-p ((u UserId)) -> bool (ensures result) (userid-p u))"),
        ("(struct userid (val (__xa_ntbase i64)))" ++ " (def ok-c ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
        ("(newtype Meters f64)" ++ " (def ok-m ((m Meters)) -> Meters (make-meters (meters-val m)))" ++ " (def ok-mp ((m Meters)) -> bool (ensures result) (meters-p m))"),
        ("(newtype Price f64 amount)" ++ " (def ok-pr ((p Price)) -> Price (price-with-amount p (price-amount p)))"),
        ("(newtype Name str)" ++ " (def ok-s ((s str)) -> i64 (ensures (= result (len s))) (len (name-val (make-name s))))" ++ " (def ok-sp ((n Name)) -> bool (ensures result) (name-p n))"),
        ("(newtype (Tagged a) a)" ++ " (def ok-tg ((x i64)) -> i64 (ensures (= result x)) (tagged-val (make-tagged x)))"),
        ("(struct User (uid i64)) (newtype (Id a) i64)" ++ " (def ok-ph ((u (Id User))) -> i64 (ensures (= result (id-val u))) (id-val (make-id (id-val u))))"),
        ("(newtype (Cb !e) (fn (i64) i64 !e))" ++ " (def ok-cb ((x i64)) -> i64 (ensures (= result x)) x)"),
        (Port ++ " (struct Server (port Port))" ++ " (def mk-srv ((x i64)) -> Server (requires (and (>= x 1) (<= x 65535))) (make-Server (make-port x)))" ++ " (def get-p ((s Server)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val (Server-port s)))" ++ " (def ok-80 () -> i64 (ensures (= result 80)) (port-val (make-port 80)))" ++ " (def ok-upd ((p Port)) -> i64 (ensures (= result 443)) (port-val (port-with-val p 443)))"),
        (Portc ++ " (def ok-car ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))" ++ " (def ok-car-mk () -> Port (make-port 443))"),
        ("(struct port (val (__xa_ntbase i64) (and (>= val 1) (<= val 65535))))" ++ " (def ok-car2 ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))" ++ " (def ok-car2-mk () -> Port (make-port 443))"),
        ("(newtype A i64) (newtype B A)" ++ " (def ok-ch ((x i64)) -> i64 (ensures (= result x)) (a-val (b-val (make-b (make-a x)))))"),
        (Port ++ " (newtype PrivPort (Port q (<= q 1023)))" ++ " (def ok-pp ((p PrivPort)) -> i64 (ensures (and (>= result 1) (<= result 1023))) (port-val (privport-val p)))" ++ " (def ok-pp-mk () -> PrivPort (make-privport (make-port 80)))"),
        ("(module acct (export UserId make-userid userid-val) (newtype UserId i64))" ++ " (import acct)" ++ " (def ok-mod ((x i64)) -> i64 (ensures (= result x)) (userid-val (make-userid x)))"),
        ("(newtype Buf (!vec i64))" ++ " (def peek ((b &Buf)) -> i64 (ensures (>= result 0)) (len (buf-val b)))"),
        ("(newtype Names (vec str)) (newtype Ids i64-vec)" ++ " (def nn ((n &Names)) -> i64 (ensures (>= result 0)) (vec-len (names-val n)))" ++ " (def il ((m &Ids)) -> i64 (ensures (>= result 0)) (i64-vec-len (ids-val m)))" ++ " (def both ((n &Names) (m &Ids)) -> i64 (ensures (>= result 0)) (+ (nn n) (il m)))"),
        ("(struct OldBox ((val i64)))" ++ " (def ok-old ((x i64)) -> i64 (ensures (= result x)) (OldBox-val (make-OldBox x)))"),
        ("(struct Pt (x i64)) (newtype Wrap Pt)" ++ " (def ok-w ((w Wrap)) -> bool (ensures (eq result t)) (wrap-p w))" ++ " (def ok-opt ((x (? Wrap))) -> bool (ensures (if (null x) (not result) (eq result t))) (if (null x) (wrap-p x) (wrap-p x)))" ++ " (def ok-str ((s str)) -> bool (ensures (not result)) (wrap-p s))"),
        ("(data Color Red Blue) (newtype CWrap Color)" ++ " (def ok-c ((c CWrap)) -> bool (ensures (eq result t)) (cwrap-p c))" ++ " (def ok-cs ((s str)) -> bool (ensures (not result)) (cwrap-p s))"),
        ("(newtype Flag bool)" ++ " (def ok-fs ((s str)) -> bool (ensures (eq result t)) (flag-p s))" ++ " (def ok-ft ((x i64)) -> bool (ensures (eq result (> x 0))) (flag-val (make-flag (> x 0))))"),
        ("(newtype BigChk i64)" ++ " (def ok-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (not result)) (bigchk-p x))"),
        "(def ok-some-shad ((a (? i64)) (b (? i64))) -> i64 (if-some ((x a) (x b)) x 0))",
        ("(type Pos (i64 x (> x 0)))" ++ " (def take-pos ((xs (list Pos))) -> i64 (len xs))" ++ " (def ok-mul-pos ((x i64) (y i64)) -> i64 (requires (and (>= x 1) (<= x 100) (>= y 1) (<= y 100)))" ++ "   (let ((xs (list (* x y)))) (take-pos xs)))")
    ].

%% Wave-T21A negative programs: `(source . expected-substring)`. Every case MUST be rejected.
% local
xan_st_t21a_bad() ->
    Port = xan_st_t21a_port(),
    Portc = xan_st_t21a_port_carrier(),
    [
        al_cons((Port ++ " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
        al_cons((Portc ++ " (def bad () -> Port (make-port 0))"), "could not prove requires of make-port"),
        al_cons((Port ++ " (def bad () -> Port (make-port 70000))"), "could not prove requires of make-port"),
        al_cons((Port ++ " (def bad ((p Port)) -> Port (port-with-val p 0))"), "could not prove requires of port-with-val"),
        al_cons((Port ++ " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))" ++ " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"), "Type mismatch in call to use-port"),
        al_cons((Portc ++ " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))" ++ " (def forge ((x any)) -> i64 (ensures (>= result 1)) (use-port x))"), "Type mismatch in call to use-port"),
        al_cons((Port ++ " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))" ++ " (def forge (x) (use-port x))"), "cannot call typed/contracted function"),
        al_cons((Port ++ " (def forge ((x any)) -> Port x)"), "Return type mismatch"),
        al_cons((Port ++ " (def forge ((x any)) -> Port (make-port x))"), "Type mismatch in call to make-port"),
        al_cons(("(newtype NonNull (any x (not (null x))))" ++ " (def use-nn ((v NonNull)) -> bool (ensures result) (not (null (nonnull-val v))))" ++ " (def forge ((x any)) -> bool (ensures result) (use-nn x))"), "got any"),
        al_cons(("(type MaybeInt (? i64)) (newtype SomeInt (MaybeInt x (not (null x))))" ++ " (def use-si ((v SomeInt)) -> bool (ensures result) (not (null (someint-val v))))" ++ " (def forge ((x MaybeInt)) -> bool (ensures result) (use-si x))"), "could not prove requires of use-si"),
        al_cons((Port ++ " (def use-port ((p Port)) -> i64 (ensures (>= result 1)) (port-val p))" ++ " (def bad ((x i64)) -> i64 (ensures (>= result 1)) (use-port x))"), "could not prove requires of use-port"),
        al_cons((Port ++ " (struct Server (port Port)) (def bad () -> Server (make-Server 0))"), "could not prove"),
        al_cons("(def bad ((x i64)) -> i64 (->> x newtype))", "Invalid ->> step"),
        al_cons("(newtype or i64)", "newtype: invalid type name"),
        al_cons("(newtype (Box tuple) (list tuple))", "newtype: invalid type parameter"),
        al_cons("(newtype (Bad a a) a)", "newtype: duplicate type parameter"),
        al_cons("(newtype Bad !nil)", "newtype: invalid base type"),
        al_cons("(newtype Bad i64 p)", "newtype: invalid field name"),
        al_cons("(newtype Bad i64 _)", "newtype: invalid field name"),
        al_cons("(newtype A B) (newtype B A)", "newtype: cyclic newtype definition"),
        al_cons("(newtype (Buf N) (vec i64 N))", "newtype: length parameter"),
        al_cons(("(struct Pt (x i64)) (newtype Wrap Pt)" ++ " (def f ((x (or Wrap str))) -> bool (ensures (eq result t)) (wrap-p x))" ++ " (def main () -> bool (f \"not-a-pt\"))"), "could not prove ensures in f"),
        al_cons(("(struct Pt (x i64)) (newtype Wrap Pt)" ++ " (def f ((x (? Wrap))) -> bool (ensures (eq result t)) (wrap-p x))" ++ " (def main () -> bool (f nil))"), "could not prove ensures in f"),
        al_cons(("(data Color Red Blue) (newtype CWrap Color)" ++ " (def f ((x (or CWrap str))) -> bool (ensures (eq result t)) (cwrap-p x))"), "could not prove ensures in f"),
        al_cons(("(newtype Flag bool)" ++ " (def bad-flag ((b bool)) -> bool (ensures (or (eq result t) (eq result nil))) (flag-val (make-flag b)))"), "Return type mismatch in bad-flag"),
        al_cons(("(newtype Flag bool)" ++ " (def bad-flag-eq ((b bool)) -> i64 (ensures (= result 1)) (if (or (eq (flag-val (make-flag b)) t) (eq (flag-val (make-flag b)) nil)) 1 0))"), "eq is unmodeled"),
        al_cons(("(newtype BigChk i64)" ++ " (def bad-big ((x int)) -> bool (requires (= x 2000000000000000000)) (ensures (eq result t)) (bigchk-p x))"), "could not prove ensures in bad-big"),
        al_cons("(newtype BadStrbuf strbuf) (def f ((x any)) -> bool (badstrbuf-p x))", "Unmodelled newtype predicate")
    ].

%% Shared trait for the nominal-receiver cases: one `i64` method.
% local
% -spec xan_st_t21a_show() -> string().
xan_st_t21a_show() ->
    "(trait (Show a) (show ((x a)) -> i64))".

%% Wave-T21A trait cases that must verify: an `impl` on an unrefined and on a refined newtype, called directly and
%% through `(pack-dyn Show ...)`, a newtype impl next to its base's impl (distinct nominal dispatch), a struct field
%% of newtype type, and the impl and `dyn` contracts proved from the refinement invariant.
% local
xan_st_t21a_trait_good() ->
    Port = xan_st_t21a_port(),
    Show = xan_st_t21a_show(),
    [
        ("(newtype UserId i64) " ++ Show ++ " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))" ++ " (def ok-u ((n i64)) -> i64 (ensures (= result n)) (show (make-userid n)))"),
        ("(newtype UserId i64) " ++ Show ++ " (impl (Show UserId) (def show ((x UserId)) -> i64 1000))" ++ " (impl (Show i64) (def show ((x i64)) -> i64 x))" ++ " (def ok-two () -> i64 (ensures (= result 1007)) (+ (show (make-userid 5)) (show 7)))"),
        ("(newtype UserId i64) " ++ Show ++ " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))" ++ " (def run ((d (dyn Show))) -> i64 (show d))" ++ " (def ok-ud ((n i64)) -> i64 (run (pack-dyn Show (make-userid n))))"),
        (Port ++ " " ++ Show ++ " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 1)) (port-val x)))" ++ " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))" ++ " (def ok-pd () -> i64 (run (pack-dyn Show (make-port 443))))" ++ " (def ok-pp ((p Port)) -> i64 (ensures (<= result 65535)) (show p))"),
        (Port ++ " (struct Server (port Port)) " ++ Show ++ " (impl (Show Server) (def show ((x Server)) -> i64 (port-val (Server-port x))))" ++ " (def ok-srv ((s Server)) -> i64 (ensures (>= result 1)) (show s))")
    ].

%% Wave-T21A trait cases that must be refuted or rejected: an unguarded `make-port` behind direct and `dyn` dispatch,
%% a false impl contract, an unrefined newtype that breaks a `dyn` contract, and the base type with no impl of its own.
% local
xan_st_t21a_trait_bad() ->
    Port = xan_st_t21a_port(),
    Show = xan_st_t21a_show(),
    [
        al_cons((Port ++ " " ++ Show ++ " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))" ++ " (def mk ((n i64)) -> i64 (show (make-port n)))"), "could not prove requires of make-port"),
        al_cons((Port ++ " " ++ Show ++ " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))" ++ " (def run ((d (dyn Show))) -> i64 (show d))" ++ " (def mk ((n i64)) -> i64 (run (pack-dyn Show (make-port n))))"), "could not prove requires of make-port"),
        al_cons((Port ++ " " ++ Show ++ " (impl (Show Port) (def show ((x Port)) -> i64 (ensures (>= result 2)) (port-val x)))"), "could not prove ensures in __xat_impl_show_port_show"),
        al_cons((Port ++ " (newtype UserId i64) " ++ Show ++ " (impl (Show Port) (def show ((x Port)) -> i64 (port-val x)))" ++ " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))" ++ " (def run ((d (dyn Show))) -> i64 (ensures (>= result 1)) (show d))" ++ " (def main () -> i64 (+ (run (pack-dyn Show (make-port 80))) (run (pack-dyn Show (make-userid 0)))))"), "could not prove ensures in run"),
        al_cons(("(newtype UserId i64) " ++ Show ++ " (impl (Show UserId) (def show ((x UserId)) -> i64 (userid-val x)))" ++ " (def f ((x i64)) -> i64 (show x))"), "Missing impl for trait method call show at type i64")
    ].

%% Runs every positive Wave-T21A case, returning `(cons ok count-or-detail)`.
% local
% !caps: (!try)
% -spec xan_st_t21a_all_good(any(), integer()) -> any().
xan_st_t21a_all_good(Srcs, N) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> al_cons(true, N);
        false ->
            R = xan_verify_source(al_car(Srcs)),
            case al_truthy(al_car(R)) of
                true -> xan_st_t21a_all_good(al_cdr(Srcs), al_wrap((N + 1)));
                false -> al_cons(nil, (al_cdr(R) ++ " in: " ++ al_car(Srcs)))
            end
    end.

%% Runs every negative Wave-T21A case, asserting failure with the expected substring.
% local
% !caps: (!try)
% -spec xan_st_t21a_all_bad(any(), integer()) -> any().
xan_st_t21a_all_bad(Cases, N) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> al_cons(true, N);
        false ->
            R = xan_verify_source(al_car(al_car(Cases))),
            case al_truthy(al_car(R)) of
                true -> al_cons(nil, ("accepted: " ++ al_car(al_car(Cases))));
                false -> case (not al_truthy(xan_str_contains_p(al_cdr(R), al_cdr(al_car(Cases))))) of
                    true -> al_cons(nil, ("wrong reason (" ++ al_cdr(R) ++ ") expected (" ++ al_cdr(al_car(Cases)) ++ ") for: " ++ al_car(al_car(Cases))));
                    false -> xan_st_t21a_all_bad(al_cdr(Cases), al_wrap((N + 1)))
                end
            end
    end.

%% Wave-T21 Pillar A self-test suite for alien-verify.
% !caps: (!io !try)
xan_st_t21a_newtypes() ->
    Gr = xan_st_t21a_all_good(xan_append_fast(xan_st_t21a_good(), xan_st_t21a_trait_good()), 0),
    Br = xan_st_t21a_all_bad(xan_append_fast(xan_st_t21a_bad(), xan_st_t21a_trait_bad()), 0),
    Cnt = xan_verify_source((xan_st_t21a_port() ++ " (def ok ((p Port)) -> i64 (ensures (and (>= result 1) (<= result 65535))) (port-val p))" ++ " (def mk () -> Port (make-port 80))")),
    Ok = case al_truthy(al_car(Gr)) of
        true ->
            case al_truthy(al_car(Br)) of
                true ->
                    case al_truthy(al_car(Cnt)) of
                        true ->
                            ((al_at(al_cdr(Cnt), 3) > 0) andalso (al_at(al_cdr(Cnt), 4) > 0));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xan_st_report(
        "t21a-newtypes",
        Ok,
        case (not al_truthy(al_car(Gr))) of
            true -> ("positive suite failed: " ++ al_str(al_cdr(Gr)));
            false -> case (not al_truthy(al_car(Br))) of
                true -> ("negative suite failed: " ++ al_str(al_cdr(Br)));
                false -> case (not al_truthy(al_car(Cnt))) of
                    true -> ("counted positive failed: " ++ al_str(al_cdr(Cnt)));
                    false -> ("positive=" ++ al_str(al_cdr(Gr)) ++ " rejected=" ++ al_str(al_cdr(Br)) ++ "/" ++ al_str(al_cdr(Br)) ++ " vcs=" ++ al_str(al_at(al_cdr(Cnt), 3)) ++ " kernel_certs=" ++ al_str(al_at(al_cdr(Cnt), 4)))
                end
            end
        end
    ).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

