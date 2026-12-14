% [Alien pure view (erlang) | 6 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xan_st_t18b_eff_traits_dyn/0]).

%% Shared Store prelude: effect-parameterized trait with pure Mem and impure Disk (!fs) impls.
% local
% -spec xan_st_t18b_store() -> string().
xan_st_t18b_store() ->
    ("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" ++ " (struct Mem (v i64)) (struct Disk (v i64))" ++ " (impl (Store Mem) (def store-get ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))" ++ " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))").

%% Shared Source prelude for dyn fail-closed tests.
% local
% -spec xan_st_t18b_source() -> string().
xan_st_t18b_source() ->
    ("(trait (Source s !e) (read-key ((x s) (k str)) -> i64 !e))" ++ " (struct Mem (v i64)) (struct Disk (v i64))" ++ " (impl (Source Mem) (def read-key ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))" ++ " (impl (Source Disk !fs) (def read-key ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))").

%% Wave-T18B positives: every program must verify with real VCs and zero vacuous skips.
% local
xan_st_t18b_good() ->
    St = xan_st_t18b_store(),
    Src = xan_st_t18b_source(),
    [
        (St ++ " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-get m \"k\"))"),
        (St ++ " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))" ++ " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (lookup m \"k\"))"),
        (Src ++ " (def pure-ok ((m Mem)) -> i64 (ensures (>= result 0)) (read-key m \"k\"))" ++ " (def io-shell ((d Disk) (xs (list (dyn (Source !fs))))) -> i64 !fs (progn (read-key d \"k\") (pack-dyn (Source !fs) d) 0))"),
        (St ++ " (struct (Cached s) (inner s))" ++ " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)" ++ "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (+ 1 (store-get (Cached-inner x) k))))" ++ " (def demo ((c (Cached Mem))) -> i64 (ensures (>= result 1)) (store-get c \"k\"))"),
        ("(trait (Seq s !e) (:type Elem) (seq-head ((xs s)) -> Elem !e))" ++ " (struct MemSeq (xs (list i64))) (struct DiskSeq (v i64))" ++ " (impl (Seq MemSeq) (:type Elem i64) (def seq-head ((xs MemSeq)) -> i64 (len (MemSeq-xs xs))))" ++ " (impl (Seq DiskSeq !fs) (:type Elem i64) (def seq-head ((xs DiskSeq)) -> i64 !fs (progn (read-file \"x\") 0)))" ++ " (def (first-i64 c !e :where (Seq c !e) (= (Elem c) i64)) ((xs c)) -> i64 !e (seq-head xs))" ++ " (def demo ((m MemSeq)) -> i64 (ensures (>= result 0)) (first-i64 m))"),
        (St ++ " (trait (Store2 s !e) :super (Store s !e)" ++ "   (def store-twice ((x s) (k str)) -> i64 !e (+ (store-get x k) (store-get x k))))" ++ " (impl (Store2 Mem))" ++ " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-twice m \"k\"))"),
        (St ++ " (def demo ((m Mem)) -> (i64 (>= result 0)) (store-get m \"k\"))"),
        ("(module st (export Store store-get Mem make-Mem Mem-v Disk make-Disk lookup)" ++ "   (trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" ++ "   (struct Mem (v i64)) (struct Disk (v i64))" ++ "   (impl (Store Mem) (def store-get ((x Mem) (k str)) -> i64 (if (> (Mem-v x) 0) 1 0)))" ++ "   (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))" ++ "   (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k)))" ++ " (import st)" ++ " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (lookup m \"k\"))")
    ].

%% Wave-T18B negatives: each `(source . expected-substring)` must fail closed with the exact diagnostic.
% local
xan_st_t18b_bad() ->
    St = xan_st_t18b_store(),
    Src = xan_st_t18b_source(),
    [
        al_cons((St ++ " (def bad ((d Disk)) -> i64 (store-get d \"k\"))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
        al_cons((St ++ " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))" ++ " (def bad ((d Disk)) -> i64 (lookup d \"k\"))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
        al_cons((St ++ " (struct (Cached s) (inner s))" ++ " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)" ++ "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (store-get (Cached-inner x) k)))" ++ " (def bad ((c (Cached Disk))) -> i64 (store-get c \"k\"))"), "Impure trait instance: store for (cached disk) binds !e to !fs; only pure instances are verified"),
        al_cons((Src ++ " (def bad ((d (dyn Source))) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun bad)"),
        al_cons((Src ++ " (def bad ((xs (list (dyn (Source !fs))))) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun bad)"),
        al_cons((Src ++ " (def bad ((d Disk)) -> any (pack-dyn (Source !fs) d))"), "Unmodelled dyn value: (dyn source) packs disk, whose method read-key is impure"),
        al_cons((Src ++ " (def bad (m) (pack-dyn (Source !fs) m))"), "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn (source !fs) ...) in defun bad"),
        al_cons((Src ++ " (type DynSrc (dyn Source)) (def bad ((d DynSrc)) -> i64 0)"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program"),
        al_cons("(trait (Show s) (shw ((x s)) -> i64)) (struct Pt (x i64)) (impl (Show Pt) (def shw ((x Pt)) -> i64 (Pt-x x))) (def bad ((d (dyn Show))) -> i64 0)", "Unmodelled dyn value: (dyn show) has no pack site in the verified program (needed by defun bad)"),
        al_cons((Src ++ " (law bad-dyn (m) (pack-dyn Source m) m)"), "Unmodelled dyn pack site: cannot determine the concrete type packed at (pack-dyn source ...) in law bad-dyn"),
        al_cons(("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" ++ " (struct Disk (v i64))" ++ " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))" ++ " (def (pure-only a :where (Store a !pure)) ((s a) (k str)) -> i64 (store-get s k))"), "Verification target pure-only has zero checked instances"),
        al_cons(("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" ++ " (struct Disk (v i64))" ++ " (impl (Store Disk !fs) (def store-get ((x Disk) (k str)) -> i64 !fs (progn (read-file k) 0)))" ++ " (def (lookup a !e :where (Store a !e)) ((s a) (k str)) -> i64 !e (store-get s k))"), "Verification target lookup has zero checked instances"),
        al_cons(("(trait (D s !e) (def dd ((x s)) -> i64 !e 1))" ++ " (struct Disk (v i64)) (impl (D Disk !fs))"), "Verification target default method dd of trait d has zero checked instances"),
        al_cons(("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" ++ " (struct (Cached s) (inner s))" ++ " (impl (s !e :where (Store s !e)) (Store (Cached s) !e)" ++ "   (def store-get ((x (Cached s)) (k str)) -> i64 !e (store-get (Cached-inner x) k)))"), "has zero checked instances"),
        al_cons((Src ++ " (def io-h ((d (dyn (Source !fs)))) -> i64 !fs 0) (def pure-bad ((d (dyn (Source !fs)))) -> i64 (io-h d))"), "Unmodelled dyn value: (dyn source) has no pack site in the verified program (needed by defun pure-bad)"),
        al_cons((St ++ " (def io-h ((d Disk)) -> i64 !fs (store-get d \"k\")) (def pure-bad ((d Disk)) -> i64 (io-h d))"), "Impure trait instance: store for disk binds !e to !fs; only pure instances are verified"),
        al_cons(("(trait (Log s !e) (emit ((x s)) -> i64 (!io !e)))" ++ " (struct Mem (v i64))" ++ " (impl (Log Mem) (def emit ((x Mem)) -> i64 !io (progn (print (Mem-v x)) 1)))" ++ " (def bad ((m Mem)) -> i64 (emit m))"), "Impure trait instance: log for mem binds !e to !io; only pure instances are verified"),
        al_cons(("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" ++ " (struct Bad (v i64))" ++ " (def io-helper ((n i64)) -> i64 !io (print n) n)" ++ " (impl (Store Bad) (def store-get ((x Bad) (k str)) -> i64 (io-helper (Bad-v x))))" ++ " (def demo ((b Bad)) -> i64 (store-get b \"k\"))"), "io-helper"),
        al_cons(("(trait (Store s !e) (store-get ((x s) (k str)) -> i64 !e))" ++ " (struct Bad (v i64))" ++ " (impl (Store Bad) (def store-get ((x Bad) (k str)) -> i64 (progn (print (Bad-v x)) 1)))" ++ " (def demo ((b Bad)) -> i64 (store-get b \"k\"))"), "print"),
        al_cons("(trait (Bad s !io) (m ((x s)) -> i64 !io))", "Trait error: invalid effect parameter !io in the header of trait bad"),
        al_cons("(trait (Bad s (!e Show)) (m ((x s)) -> i64 !e))", "Trait error: effect parameter !e of trait bad cannot carry trait constraints"),
        al_cons("(trait (Bad s !e) (m ((x s)) -> i64 !z))", "Trait error: undeclared effect variable !z in method m of trait bad"),
        al_cons("(trait (Plain s) (m ((x s)) -> i64 !z))", "Trait error: undeclared effect variable !z in method m of trait plain"),
        al_cons("(trait (Unused s !e) (m ((x s)) -> i64))", "Trait error: effect parameter !e of trait unused is not used by any method"),
        al_cons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Store Mem !e) (def m ((x Mem)) -> i64 !e 1))", "Impl error: concrete impl of trait store for mem cannot use effect variable !e"),
        al_cons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64)) (impl (Store Mem) (def m ((x Mem)) -> i64 !io 1))", "Impl error: method m of trait store for mem declares effects that differ from the trait"),
        al_cons("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct (Wrap s) (x s)) (impl (s !e) (Store (Wrap s) !e) (def m ((x (Wrap s))) -> i64 !e 1))", "Impl error: effect parameter !e of impl of trait store is not determined by a :where constraint"),
        al_cons((St ++ " (def (bad (a Store)) ((s a)) -> i64 (store-get s \"k\"))"), "Type error: constraint (a store) in bad must give the effect arguments of trait store"),
        al_cons(("(trait (Store s !e) (m ((x s)) -> i64 !e)) (struct Mem (v i64))" ++ " (impl (Store Mem) (def m ((x Mem)) -> i64 1))" ++ " (impl (Store Mem !io) (def m ((x Mem)) -> i64 !io 2))"), "Impl error: overlapping impls of trait store"),
        al_cons((St ++ " (def (pure-only a :where (Store a !pure)) ((s a) (k str)) -> i64 (store-get s k))" ++ " (def bad ((d Disk)) -> i64 (pure-only d \"k\"))"), "Type error: impl store for disk has effects !fs incompatible with !pure required by pure-only (covariant effect parameter !e)"),
        al_cons((St ++ " (def bad ((m Mem)) -> i64 (ensures (>= result 2)) (store-get m \"k\"))"), "could not prove ensures in bad"),
        al_cons((St ++ " (def __xt18_forged () -> i64 1)"), "uses the reserved __xt18_ namespace")
    ].

%% Run every negative case and confirm its diagnostic contains the expected substring.
% local
% !caps: (!try)
% -spec xan_st_t18b_all_bad(any(), integer()) -> any().
xan_st_t18b_all_bad(Cases, N) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> al_cons(true, N);
        false ->
            R = xan_verify_source(al_car(al_car(Cases))),
            case al_truthy(al_car(R)) of
                true -> al_cons(nil, ("accepted: " ++ al_car(al_car(Cases))));
                false -> case (not al_truthy(xan_str_contains_p(al_cdr(R), al_cdr(al_car(Cases))))) of
                    true -> al_cons(nil, ("wrong reason (" ++ al_cdr(R) ++ ") expected (" ++ al_cdr(al_car(Cases)) ++ ") for: " ++ al_car(al_car(Cases))));
                    false -> xan_st_t18b_all_bad(al_cdr(Cases), al_wrap((N + 1)))
                end
            end
    end.

%% Wave-T18B self-test suite for alien-verify: pure effect traits, fail-closed impure & dyn paths, zero-instance ok:false.
% !caps: (!io !try)
xan_st_t18b_eff_traits_dyn() ->
    Gr = xan_st_t15_all_good(xan_st_t18b_good(), 0),
    Br = xan_st_t18b_all_bad(xan_st_t18b_bad(), 0),
    Cnt = xan_verify_source((xan_st_t18b_store() ++ " (def demo ((m Mem)) -> i64 (ensures (>= result 0)) (store-get m \"k\"))")),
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
        "t18b-eff-traits-dyn",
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

