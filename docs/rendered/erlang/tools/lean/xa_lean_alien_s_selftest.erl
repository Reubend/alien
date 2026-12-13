% [Alien pure view (erlang) | 22 fns, 0 structs | 5 effectful]
% effects: sys-exec=6
-module(alien_mod).
-export([xal_as_translate_str/2, xal_as_axioms_strict_p/3, xal_as_run_lean_strict/5, xal_st_run_alien_s/2]).

%% Helper that parses `src` via canonical try-parse-lisp and runs Typed Alien-S analysis + emission.
% -spec xal_as_translate_str(string(), #{string() => any()}) -> xal_respair().
xal_as_translate_str(Src, Cfg) ->
    Pr = al_try_parse_lisp(Src),
    case (not (al_at(Pr, 0) =:= ok)) of
        true -> al_cons(nil, ("parse error: " ++ al_str(al_at(Pr, 1))));
        false ->
            xal_let_ok(
                (amod(xal_as_analyze_module(al_at(Pr, 1), Cfg)))(),
                al_cons(true, xal_as_emit_module(amod, Cfg))
            )
    end.

%% Helper that verifies every `(src cfg expected-substr)` case in a negative list fails closed.
% local
% -spec xal_as_check_neg_cases(list(list(any())), integer()) -> xal_respair().
xal_as_check_neg_cases(Cases, Idx) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> al_cons(true, Idx);
        false ->
            C = al_car(Cases),
            Src = al_nth(0, C),
            Cfg = al_nth(1, C),
            Want = al_nth(2, C),
            R = xal_as_translate_str(Src, Cfg),
            case al_truthy(al_car(R)) of
                true -> al_cons(nil, ("case " ++ al_str(Idx) ++ " unexpectedly succeeded: " ++ Src));
                false -> case ((al_len(Want) > 0) andalso (not al_truthy(xal_str_contains_p(al_cdr(R), Want)))) of
                    true -> al_cons(nil, ("case " ++ al_str(Idx) ++ " wrong error '" ++ al_cdr(R) ++ "' (expected '" ++ Want ++ "')"));
                    false -> xal_as_check_neg_cases(al_cdr(Cases), al_wrap((Idx + 1)))
                end
            end
    end.

%% Builds negative validation cases part 1: syntax, ABI, DAG, aliasing, ISR, name collisions, keywords, L4 dead-leaf.
% local
% -spec xal_as_neg_matrix_a() -> list(list(any())).
xal_as_neg_matrix_a() ->
    D = #{},
    St = al_put(#{}, "standalone-leaves", true),
    Rk = al_put(#{}, "roots", ["keep"]),
    [
        ["(def rt_bad ((x i64)) -> i64 (return x))", D, "reserved leaf name"],
        ["(def main () -> i64 (return 0))", D, "reserved leaf name"],
        ["(def xa_bad () -> i64 (return 0))", D, "reserved leaf name"],
        [
            "(def foo-bar () -> i64 (return 1)) (def foo_bar () -> i64 (return 2))",
            D,
            "emitted Lean definition collision"
        ],
        ["(def end () -> i64 (return 0))", D, "Lean keyword"],
        ["(def none () -> i64 (return 0))", D, "Lean keyword"],
        ["(def match () -> i64 (return 0))", D, "Lean keyword"],
        ["(def oracle () -> i64 (return 0))", D, "AlienSModel prelude symbol"],
        ["(def io () -> i64 (return 0))", D, "AlienSModel prelude symbol"],
        ["(def fuel () -> i64 (return 0))", D, "collides with"],
        [
            "(def too_many ((a i64) (b i64) (c i64) (d i64) (e i64) (f i64) (g i64)) -> i64 (return a))",
            D,
            "6 flattened ABI"
        ],
        [
            "(def too_many_sl ((a (slice u8)) (b (slice u8)) (c (slice u8)) (d i64)) -> i64 (return d))",
            D,
            "6 flattened ABI"
        ],
        [
            "(struct-layout S (a u8)) (def f () -> i64 (return (sizeof S)))",
            St,
            "not allowed in --standalone-leaves"
        ],
        [
            "(def a () -> i64 (return 1)) (def b () -> i64 (return (call-leaf a)))",
            St,
            "not allowed in --standalone-leaves"
        ],
        ["(def a () -> i64 (return (call-leaf a)))", D, "recursive call-leaf cycle"],
        [
            "(def a () -> i64 (return (call-leaf b))) (def b () -> i64 (return (call-leaf a)))",
            D,
            "recursive call-leaf cycle"
        ],
        [
            "(def cal ((a (slice u8 mut)) (b (slice u8 mut))) -> i64 (put! a 0 1) (put! b 0 2) (return 0)) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
            D,
            "same slice twice"
        ],
        [
            "(def cal ((a (slice u8 mut)) (b (slice u8))) -> i64 (put! a 0 1) (return (at b 0))) (def top ((s (slice u8 mut))) -> i64 (return (call-leaf cal s s)))",
            D,
            "same slice twice"
        ],
        [
            "(def cal ((a (slice u8 mut))) -> i64 (put! a 0 1) (return 0)) (def top ((s (slice u8))) -> i64 (return (call-leaf cal s)))",
            D,
            "(slice u8 mut)"
        ],
        ["(def f ((x i64)) -> i64 (attrs isr) (return (popcnt x)))", D, "popcnt is not ISR-safe"],
        [
            "(def norm () -> i64 (return 1)) (def irq () -> i64 (attrs isr) (return (call-leaf norm)))",
            D,
            "ISR leaf cannot call non-ISR"
        ],
        ["(def fall ((x i64)) -> i64 (if (= x 0) (return 1)))", D, "missing return"],
        ["(def wfall ((x i64)) -> i64 (while (< x 10) (return 1)))", D, "missing return"],
        [
            "(def keep () -> i64 (return 1)) (def dead_bad ((x i64)) -> i64 (if (= x 0) (return 1)))",
            Rk,
            "missing return"
        ],
        ["(def f () -> i64 (break) (return 0))", D, "break outside while"],
        ["(def f ((s (slice u8))) -> i64 (return (at-unchecked s 0)))", D, "at-unchecked fails closed"],
        ["(def f ((s (slice u8))) -> i64 (put! s 0 1) (return 0))", D, "(slice u8 mut)"],
        ["(def f ((x i64)) -> i64 (let ((a i64 1) (a i64 2)) (return a)))", D, "duplicate let binding"],
        ["(def f ((x i64)) -> i64 (let ((a i64 1) . 2) (return a)))", D, "unsupported statement let"],
        ["(def f ((x i64)) -> i64 (let* ((a i64 1) . 2) (return a)))", D, "unsupported statement let*"],
        ["(def f ((x i64)) -> i64 (let 123 (return x)))", D, "unsupported statement let"],
        ["(def f ((x i64)) -> i64 (return 1.5))", D, "f64"]
    ].

%% Builds negative validation cases part 2: mixed RAM+MMIO slices (direct & transitive, incl. at-unchecked) and ISA/sysreg gating.
% local
% -spec xal_as_neg_matrix_b() -> list(list(any())).
xal_as_neg_matrix_b() ->
    D = #{},
    U = al_put(#{}, "model-unchecked", true),
    A64 = al_put(#{}, "isa-oracle", "aarch64"),
    X64 = al_put(#{}, "isa-oracle", "x86-64"),
    Ram = al_put(#{}, "mmio-model", "ram"),
    [
        [
            "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
            D,
            "both RAM and MMIO"
        ],
        [
            "(def f ((s (slice u8))) -> i64 (return (+ (at-unchecked s 0) (mmio-load-u32 s 0))))",
            U,
            "both RAM and MMIO"
        ],
        [
            "(def r ((s (slice u8))) -> i64 (return (at s 0))) (def m ((s (slice u8))) -> i64 (return (mmio-load-u32 s 0))) (def both ((s (slice u8))) -> i64 (return (+ (call-leaf r s) (call-leaf m s))))",
            D,
            "both RAM and MMIO"
        ],
        [
            "(def f ((s (slice u8))) -> i64 (return (+ (at s 0) (mmio-load-u32 s 0))))",
            Ram,
            "both RAM and MMIO"
        ],
        ["(def f () -> i64 (return (x64-rdtsc)))", D, "requires --isa-oracle"],
        ["(def f () -> i64 (return (a64-mrs MPIDR_EL1)))", D, "requires --isa-oracle"],
        ["(def f () -> i64 (return (x64-rdtsc)))", A64, "does not match --isa-oracle"],
        ["(def f () -> i64 (a64-isb) (return 0))", X64, "does not match --isa-oracle"],
        ["(def f () -> i64 (x64-hlt) (return 0))", X64, "excluded in v1"],
        ["(def f () -> i64 (a64-wfi) (return 0))", A64, "excluded in v1"],
        ["(def f ((a i64)) -> i64 (a64-dc-ivac a) (return 0))", A64, "excluded in v1"],
        [
            "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-hvc0 0 0 0 0) (return r0)))",
            A64,
            "excluded in v1"
        ],
        [
            "(def f () -> i64 (let-mv ((r0 i64) (r1 i64) (r2 i64) (r3 i64)) (a64-smc0 0 0 0 0) (return r0)))",
            A64,
            "excluded in v1"
        ],
        ["(def f () -> i64 (return (a64-mrs UNKNOWN_REG)))", A64, "disallowed or unknown"],
        ["(def f () -> i64 (return (a64-mrs ICC_EOIR1_EL1)))", A64, "cannot read write-only"],
        ["(def f () -> i64 (a64-msr! MPIDR_EL1 0) (return 0))", A64, "cannot write read-only"]
    ].

%% Builds a depth-`n` quoted-def append chain `(def d0 () (append (d1))) ...` to test strict depth < 16.
% local
% -spec xal_as_mk_depth_chain(integer(), integer(), list(string())) -> string().
xal_as_mk_depth_chain(I, N, Acc) ->
    case (I =:= N) of
        true -> bytes_concat(lists:reverse(al_cons(("(def d" ++ al_str(N) ++ " () '((def ok () -> i64 (return 0))))"), Acc)));
        false ->
            xal_as_mk_depth_chain(
                al_wrap((I + 1)),
                N,
                al_cons(("(def d" ++ al_str(I) ++ " () (append (d" ++ al_str(al_wrap((I + 1))) ++ "))) "), Acc)
            )
    end.

%% Builds a 13-level doubling diamond `(append (b_{i+1}) (b_{i+1}))` yielding 8192 forms (> 4096 cap) to test blowup protection.
% local
% -spec xal_as_mk_diamond(integer(), integer(), list(string())) -> string().
xal_as_mk_diamond(I, N, Acc) ->
    case (I =:= N) of
        true -> bytes_concat(lists:reverse(al_cons(("(def b" ++ al_str(N) ++ " () '((def ok () -> i64 (return 0))))"), Acc)));
        false ->
            Nx = al_str(al_wrap((I + 1))),
            xal_as_mk_diamond(
                al_wrap((I + 1)),
                N,
                al_cons(("(def b" ++ al_str(I) ++ " () (append (b" ++ Nx ++ ") (b" ++ Nx ++ "))) "), Acc)
            )
    end.

%% Tests closed syntactic `--quoted-def` shapes: quote, append, standalone-leaves, cycles, depth >= 16, >4096 diamond blowup.
% local
% -spec xal_as_st_quoted_defs() -> xal_respair().
xal_as_st_quoted_defs() ->
    GoodSrc = "(def a () '((def fa () -> i64 (return 1)))) (def b () '((def fb () -> i64 (return 2)))) (def ab () (append (a) (b)))",
    Ext1 = xal_as_extract_quoted_defs(al_at(al_try_parse_lisp(GoodSrc), 1), ["ab"], nil),
    StSrc = "(def rt1 () (xa-air-rt-s-expand '(def rt_ok () -> i64 (return 7))))",
    Pr2 = al_try_parse_lisp(StSrc),
    ExtStBad = xal_as_extract_quoted_defs(al_at(Pr2, 1), ["rt1"], nil),
    ExtStOk = xal_as_extract_quoted_defs(al_at(Pr2, 1), ["rt1"], true),
    CycSrc = "(def c1 () (append (c2))) (def c2 () (append (c1)))",
    ExtCyc = xal_as_extract_quoted_defs(al_at(al_try_parse_lisp(CycSrc), 1), ["c1"], nil),
    DynSrc = "(def d1 () (list 1 2))",
    ExtDyn = xal_as_extract_quoted_defs(al_at(al_try_parse_lisp(DynSrc), 1), ["d1"], nil),
    DupSrc = "(def x () '()) (def x () '())",
    ExtDup = xal_as_extract_quoted_defs(al_at(al_try_parse_lisp(DupSrc), 1), ["x"], nil),
    ArgSrc = "(def g (x) '())",
    ExtArg = xal_as_extract_quoted_defs(al_at(al_try_parse_lisp(ArgSrc), 1), ["g"], nil),
    ExtD16 = xal_as_extract_quoted_defs(
        al_at(al_try_parse_lisp(xal_as_mk_depth_chain(0, 16, nil)), 1),
        ["d0"],
        nil
    ),
    ExtDia = xal_as_extract_quoted_defs(al_at(al_try_parse_lisp(xal_as_mk_diamond(0, 13, nil)), 1), ["b0"], nil),
    case (al_null(al_car(Ext1)) orelse (not (xal_proper_list_len(al_cdr(Ext1)) =:= 2))) of
        true -> al_cons(nil, "quoted-def append extraction failed");
        false -> case al_truthy(al_car(ExtStBad)) of
            true -> al_cons(nil, "xa-air-rt-s-expand should fail without --standalone-leaves");
            false -> case (al_null(al_car(ExtStOk)) orelse (not (xal_proper_list_len(al_cdr(ExtStOk)) =:= 1))) of
                true -> al_cons(nil, "xa-air-rt-s-expand should succeed with --standalone-leaves");
                false -> case (al_truthy(al_car(ExtCyc)) orelse (not al_truthy(xal_str_contains_p(al_cdr(ExtCyc), "cycle")))) of
                    true -> al_cons(nil, "quoted-def cycle was not rejected");
                    false -> case al_truthy(al_car(ExtDyn)) of
                        true -> al_cons(nil, "dynamic quoted-def body was not rejected");
                        false -> case al_truthy(al_car(ExtDup)) of
                            true -> al_cons(nil, "duplicate quoted-def name was not rejected");
                            false -> case al_truthy(al_car(ExtArg)) of
                                true -> al_cons(nil, "non-zero-arity quoted-def was not rejected");
                                false -> case (al_truthy(al_car(ExtD16)) orelse (not al_truthy(xal_str_contains_p(al_cdr(ExtD16), "depth")))) of
                                    true -> al_cons(nil, "quoted-def depth 16 was not rejected");
                                    false -> case (al_truthy(al_car(ExtDia)) orelse (not al_truthy(xal_str_contains_p(al_cdr(ExtDia), "4096")))) of
                                        true -> al_cons(nil, "quoted-def >4096 diamond blowup was not rejected");
                                        false -> al_cons(true, "9 quoted-def checks ok (incl. depth=16 & 4096 diamond cap)")
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Trims leading and trailing ASCII spaces/CR/tabs from a string slice.
% local
% -spec xal_as_trim_spaces(string()) -> string().
xal_as_trim_spaces(S) ->
    N = al_len(S),
    Lo = xal_as_skip_ws_l(S, 0, N),
    Hi = xal_as_skip_ws_r(S, Lo, N),
    al_sub(S, Lo, Hi).

%% Finds the first non-whitespace index in `s` starting at `i`.
% local
% -spec xal_as_skip_ws_l(string(), integer(), integer()) -> integer().
xal_as_skip_ws_l(S, I, N) ->
    case ((I >= N) orelse
        (not ((al_at(S, I) =:= 32) orelse (al_at(S, I) =:= 9) orelse (al_at(S, I) =:= 13)))) of
        true -> I;
        false -> xal_as_skip_ws_l(S, al_wrap((I + 1)), N)
    end.

%% Finds one past the last non-whitespace index in `s[lo..hi)`.
% local
% -spec xal_as_skip_ws_r(string(), integer(), integer()) -> integer().
xal_as_skip_ws_r(S, Lo, Hi) ->
    case ((Hi =< Lo) orelse
        (not ((al_at(S, al_wrap((Hi - 1))) =:= 32) orelse
            (al_at(S, al_wrap((Hi - 1))) =:= 9) orelse
            (al_at(S, al_wrap((Hi - 1))) =:= 13)))) of
        true -> Hi;
        false -> xal_as_skip_ws_r(S, Lo, al_wrap((Hi - 1)))
    end.

%% Checks that every comma-separated axiom token inside `[...]` is strictly in `{propext, Classical.choice, Quot.sound}`.
% local
% -spec xal_as_check_ax_list(list(string())) -> boolean().
xal_as_check_ax_list(Toks) ->
    case (Toks =:= nil orelse Toks =:= []) of
        true -> true;
        false ->
            Ax = xal_as_trim_spaces(al_car(Toks)),
            case ((Ax =:= "propext") orelse (Ax =:= "Classical.choice") orelse (Ax =:= "Quot.sound")) of
                true -> xal_as_check_ax_list(al_cdr(Toks));
                false -> nil
            end
    end.

%% Splits string `s` at byte `sep` into a list of substrings.
% local
% -spec xal_as_split_byte(string(), integer(), integer(), integer(), list(string())) -> list(string()).
xal_as_split_byte(S, Sep, I, Start, Acc) ->
    case (I >= al_len(S)) of
        true -> lists:reverse(al_cons(al_sub(S, Start, al_len(S)), Acc));
        false -> case (al_at(S, I) =:= Sep) of
            true -> xal_as_split_byte(S, Sep, al_wrap((I + 1)), al_wrap((I + 1)), al_cons(al_sub(S, Start, I), Acc));
            false -> xal_as_split_byte(S, Sep, al_wrap((I + 1)), Start, Acc)
        end
    end.

%% Audits every non-empty `#print axioms` output line, rejecting any unexpected axiom or non-axiom output.
% local
% -spec xal_as_audit_ax_lines(list(string()), integer()) -> integer().
xal_as_audit_ax_lines(Lines, Cnt) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> Cnt;
        false ->
            Ln = xal_as_trim_spaces(al_car(Lines)),
            case (al_len(Ln) =:= 0) of
                true -> xal_as_audit_ax_lines(al_cdr(Lines), Cnt);
                false -> case al_truthy(xal_str_contains_p(Ln, " does not depend on any axioms")) of
                    true -> xal_as_audit_ax_lines(al_cdr(Lines), al_wrap((Cnt + 1)));
                    false -> case al_truthy(xal_str_contains_p(Ln, " depends on axioms: [")) of
                        true -> Lb = bytes_find_byte(Ln, 0, 91),
                        Rb = bytes_find_byte(Ln, 0, 93),
                        case ((Lb < 0) orelse (Rb =< Lb) orelse (not (al_wrap((Rb + 1)) =:= al_len(Ln)))) of
                            true -> -1;
                            false ->
                                Inner = al_sub(Ln, al_wrap((Lb + 1)), Rb),
                                Toks = xal_as_split_byte(Inner, 44, 0, 0, nil),
                                case al_truthy(xal_as_check_ax_list(Toks)) of
                                    true -> xal_as_audit_ax_lines(al_cdr(Lines), al_wrap((Cnt + 1)));
                                    false -> -1
                                end
                        end;
                        false -> -1
                    end
                end
            end
    end.

%% Strictly verifies Lean `#print axioms` output: empty stderr, >= `min-reports` reports, only standard Lean 4 axioms.
% -spec xal_as_axioms_strict_p(string(), string(), integer()) -> boolean().
xal_as_axioms_strict_p(Out, Err, MinReports) ->
    case ((al_len(Err) > 0) orelse al_truthy(xal_str_contains_p(Out, "sorry"))) of
        true -> nil;
        false ->
            Cnt = xal_as_audit_ax_lines(xal_as_split_byte(Out, 10, 0, 0, nil), 0),
            (Cnt >= MinReports)
    end.

%% Tests fence-only signatures across trace/ram/ram+isa, region-neutral `len`, `--roots`, L7 module names, and strict axiom audit.
% local
% -spec xal_as_st_modes_and_neutral() -> xal_respair().
xal_as_st_modes_and_neutral() ->
    Fsrc = "(def fence_only () -> i64 (fence-seq) (return 0))",
    RTr = xal_as_translate_str(Fsrc, al_put(#{}, "mmio-model", "trace")),
    RRm = xal_as_translate_str(Fsrc, al_put(#{}, "mmio-model", "ram")),
    RRi = xal_as_translate_str(Fsrc, al_put(al_put(#{}, "mmio-model", "ram"), "isa-oracle", "aarch64")),
    Nsrc = ("(def slen ((s (slice u8))) -> i64 (return (len s)))\n" ++ "(def both_ok ((r (slice u8)) (m (slice u8))) -> i64\n" ++ "  (let* ((a i64 (+ (call-leaf slen r) (at r 0)))\n" ++ "         (b i64 (+ (call-leaf slen m) (mmio-load-u32 m 0))))\n" ++ "    (return (+ a b))))"),
    RNeu = xal_as_translate_str(Nsrc, al_put(#{}, "mmio-model", "trace")),
    Usrc = "(def u ((s (slice u8))) -> i64 (return (at-unchecked s 0)))",
    RU = xal_as_translate_str(Usrc, al_put(#{}, "model-unchecked", true)),
    Rsrc = ("(struct-layout Used (x u64)) (struct-layout Unused (y u64))\n" ++ "(def dead () -> i64 (return (sizeof Unused)))\n" ++ "(def keep () -> i64 (return (sizeof Used)))"),
    RSh = xal_as_translate_str(Rsrc, al_put(#{}, "roots", ["keep"])),
    ModOk = case al_truthy(xal_as_valid_lean_mod_p("Foo.Bar")) of
        true ->
            case (not al_truthy(xal_as_valid_lean_mod_p("Foo.end"))) of
                true ->
                    case al_truthy(xal_as_valid_lean_seg_p("AlienSModel")) of
                        true ->
                            ((not al_truthy(xal_as_valid_lean_seg_p("Foo.Bar"))) andalso
                                (not al_truthy(xal_as_valid_lean_seg_p("end"))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    AxOk = case al_truthy(xal_as_axioms_strict_p(
        "'t1' depends on axioms: [propext, Quot.sound]\n't2' does not depend on any axioms\n",
        "",
        2
    )) of
        true ->
            ((not al_truthy(xal_as_axioms_strict_p("'t1' depends on axioms: [propext, Lean.ofReduceBool]\n", "", 1))) andalso
                (not al_truthy(xal_as_axioms_strict_p("'t1' depends on axioms: [myCustomAx]\n", "", 1))));
        false -> nil
    end,
    case (al_null(al_car(RTr)) orelse
        (not al_truthy(xal_str_contains_p(al_at(al_cdr(RTr), 0), "def fence_only {σ : Type}")))) of
        true -> al_cons(nil, "fence_only trace mode should thread IoEnv");
        false -> case (al_null(al_car(RRm)) orelse
            al_truthy(xal_str_contains_p(al_at(al_cdr(RRm), 0), "def fence_only {σ : Type}")) orelse
            (not al_truthy(xal_str_contains_p(al_at(al_cdr(RRm), 0), "def fence_only : SRes Word (Unit)")))) of
            true -> al_cons(nil, "fence_only ram mode should be pure Unit without IoEnv");
            false -> case (al_null(al_car(RRi)) orelse
                (not al_truthy(xal_str_contains_p(al_at(al_cdr(RRi), 0), "def fence_only {σ : Type}")))) of
                true -> al_cons(nil, "fence_only ram+isa mode should thread IoEnv");
                false -> case al_null(al_car(RNeu)) of
                    true -> al_cons(nil, ("region-neutral len helper failed: " ++ al_cdr(RNeu)));
                    false -> case (al_null(al_car(RU)) orelse
                        (not al_truthy(xal_str_contains_p(al_at(al_cdr(RU), 0), "PROVENANCE: --model-unchecked-as-checked")))) of
                        true -> al_cons(nil, "at-unchecked provenance comment missing");
                        false -> case (al_null(al_car(RSh)) orelse
                            al_truthy(xal_str_contains_p(al_at(al_cdr(RSh), 0), "def dead")) orelse
                            al_truthy(xal_str_contains_p(al_at(al_cdr(RSh), 0), "unused_sizeof")) orelse
                            (not al_truthy(xal_str_contains_p(al_at(al_cdr(RSh), 0), "used_sizeof")))) of
                            true -> al_cons(nil, "--roots dependency shaking failed");
                            false -> case (not al_truthy(ModOk)) of
                                true -> al_cons(nil, "L7 Lean module/prelude-module keyword or dotted validation failed");
                                false -> case (not al_truthy(AxOk)) of
                                    true -> al_cons(nil, "strict #print axioms allowlist parser failed");
                                    false -> al_cons(true, "fence trace/ram/ram+isa, neutral len, provenance, --roots, L7 mod, strict axioms ok")
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Alien-S source program covering structs, mut->ro, callee-trap wb, CAS spinlock, short-circuit, MMIO+ISA, and variable-capture immunity.
% local
% -spec xal_as_live_kernel_src() -> string().
xal_as_live_kernel_src() ->
    ("(struct-layout MyRec (a u8) (b u16) (c u32) (d u64))\n" ++ "(struct-layout :packed MyPRec (a u8) (b u16))\n" ++ "(def slen ((s (slice u8))) -> i64 (return (len s)))\n" ++ "(def bump ((s (slice u8 mut))) -> i64 (put! s 0 (+ (at s 0) 1)) (return (at s 0)))\n" ++ "(def read0 ((s (slice u8))) -> i64 (return (at s 0)))\n" ++ "(def mut_to_ro ((w (slice u8 mut))) -> i64\n" ++ "  (let ((v1 i64 (call-leaf bump w)))\n" ++ "    (return (+ v1 (call-leaf read0 w)))))\n" ++ "(def trap_after_write ((a (slice u8 mut))) -> i64\n" ++ "  (put! a 0 99)\n" ++ "  (return (at a 999)))\n" ++ "(def caller_trap_wb ((a (slice u8 mut)) (b (slice u8 mut))) -> i64\n" ++ "  (put! b 0 77)\n" ++ "  (return (call-leaf trap_after_write a)))\n" ++ "(def spin_lock ((lock (slice u8 mut))) -> i64 (attrs isr)\n" ++ "  (let ((spins i64 0))\n" ++ "    (while (!= (atomic-cas-u64! lock 0 0 1) 0)\n" ++ "      (set! spins (+ spins 1)))\n" ++ "    (return (+ spins (popcnt-swar 255)))))\n" ++ "(def sc_and ((a (slice u8 mut))) -> i64\n" ++ "  (if (and (= (atomic-xadd-u64! a 0 5) 999) (= (atomic-xadd-u64! a 0 100) 0))\n" ++ "    (return 1)\n" ++ "    (return 0)))\n" ++ "(def shadow_let ((x i64)) -> i64\n" ++ "  (let ((x i64 10) (y i64 x))\n" ++ "    (let ((x i64 20))\n" ++ "      (set! x 30))\n" ++ "    (return (+ x y))))\n" ++ "(def cap_x1 ((x i64) (x_1 i64)) -> i64\n" ++ "  (let ((y i64 x_1))\n" ++ "    (set! x (+ x 1))\n" ++ "    (return (+ x_1 y))))\n" ++ "(def cap_dash ((a-b i64) (a_b i64)) -> i64\n" ++ "  (return (+ (* a-b 10) a_b)))\n" ++ "(def cap_resv ((oracle i64) (p_oracle i64) (_x i64) (p_x i64) (none i64) (some i64)) -> i64\n" ++ "  (return (+ (+ (+ oracle p_oracle) (+ _x p_x)) (+ none some))))\n" ++ "(def cap_bitvec ((|BitVec| i64) (|Nat| i64) (io i64) (fuel i64)) -> i64\n" ++ "  (while (> fuel 0)\n" ++ "    (set! fuel (- fuel 1))\n" ++ "    (set! io (+ io 1)))\n" ++ "  (return (+ (+ |BitVec| |Nat|) io)))\n" ++ "(def le_struct ((buf (slice u8 mut))) -> i64\n" ++ "  (field-put! MyRec b buf 0 513)\n" ++ "  (return (+ (field-get MyRec b buf 0) (+ (sizeof MyRec) (sizeof MyPRec)))))\n" ++ "(def mixed_mmio_isa ((regs (slice u8 mut)) (ram (slice u8))) -> i64\n" ++ "  (let* ((n1 i64 (call-leaf slen regs))\n" ++ "         (n2 i64 (call-leaf slen ram))\n" ++ "         (m0 i64 (mmio-load-u32 regs 0))\n" ++ "         (sr i64 (a64-mrs mpidr_el1)))\n" ++ "    (a64-isb)\n" ++ "    (mmio-put-u32! regs 4 (bit-or m0 (bit-and sr 255)))\n" ++ "    (return (+ n1 n2))))\n").

%% Lean 4 kernel theorems verifying operational semantics and variable-capture immunity of the extracted suite.
% local
% -spec xal_as_live_kernel_checks() -> string().
xal_as_live_kernel_checks() ->
    ("\nopen AlienSModel\n" ++ "private def mkSlice (b l : Word) (f : Nat → UInt8) : Slice := { base := b, len := l, data := f }\n" ++ "private def zSlice (b l : Word) : Slice := mkSlice b l (fun _ => 0)\n" ++ "theorem st_mut_to_ro :\n" ++ "    (match AlienSSelfTest.mut_to_ro (mkSlice 0#64 4#64 (fun i => if i == 0 then 10 else 0)) with\n" ++ "    | SRes.ok v s' => v == 22#64 && s'.data 0 == 11\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_callee_trap_wb :\n" ++ "    (match AlienSSelfTest.caller_trap_wb (zSlice 0#64 4#64) (zSlice 64#64 4#64) with\n" ++ "    | SRes.trap (a', b') => a'.data 0 == 99 && b'.data 0 == 77\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_spin_lock_cas :\n" ++ "    (match AlienSSelfTest.spin_lock_loop_0 2 0#64 (zSlice 0#64 8#64) with\n" ++ "    | SRes.ok (Flow.next sp) s' => sp == 0#64 && s'.data 0 == 1\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_align_trap_1_7 :\n" ++ "    (match Slice.atomicLoadAcq (zSlice 1#64 16#64) 7#64 with\n" ++ "    | none => true\n" ++ "    | some _ => false) = true := rfl\n" ++ "theorem st_sc_and_lhs_mut :\n" ++ "    (match AlienSSelfTest.sc_and (zSlice 0#64 8#64) with\n" ++ "    | SRes.ok v s' => v == 0#64 && s'.data 0 == 5\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_shadow_let :\n" ++ "    (match AlienSSelfTest.shadow_let 7#64 with\n" ++ "    | SRes.ok v () => v == 17#64\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_cap_x1 :\n" ++ "    (match AlienSSelfTest.cap_x1 5#64 7#64 with\n" ++ "    | SRes.ok v () => v == 14#64\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_cap_dash :\n" ++ "    (match AlienSSelfTest.cap_dash 3#64 4#64 with\n" ++ "    | SRes.ok v () => v == 34#64\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_cap_resv :\n" ++ "    (match AlienSSelfTest.cap_resv 1#64 2#64 3#64 4#64 5#64 6#64 with\n" ++ "    | SRes.ok v () => v == 21#64\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_cap_bitvec :\n" ++ "    (match AlienSSelfTest.cap_bitvec_loop_0 10 3#64 5#64 with\n" ++ "    | SRes.ok (Flow.next (f', io')) () => f' == 0#64 && io' == 8#64\n" ++ "    | _ => false) = true := rfl\n" ++ "theorem st_le_struct :\n" ++ "    (match AlienSSelfTest.le_struct (zSlice 0#64 32#64) with\n" ++ "    | SRes.ok v s' => v == 532#64 && s'.data 2 == 1 && s'.data 3 == 2\n" ++ "    | _ => false) = true := rfl\n" ++ "private def testOracle : Unit → IoOp → IoReply × Unit\n" ++ "  | (), .mmioLoad _ _ _ => (.word 0x100#64, ())\n" ++ "  | (), .a64Mrs _ => (.word 0x42#64, ())\n" ++ "  | (), _ => (.unit, ())\n" ++ "theorem st_mixed_mmio_isa_order :\n" ++ "    (match AlienSSelfTest.mixed_mmio_isa (zSlice 0x1000#64 16#64) (zSlice 0x2000#64 8#64) testOracle ⟨(), []⟩ with\n" ++ "    | SRes.ok v io' =>\n" ++ "      v == 24#64 &&\n" ++ "      io'.events == [\n" ++ "        IoEvent.mmioLoad 0x1000#64 4 0#64 0x100#64,\n" ++ "        IoEvent.a64Mrs \"MPIDR_EL1\" 0x42#64,\n" ++ "        IoEvent.a64Isb,\n" ++ "        IoEvent.mmioStore 0x1000#64 4 4#64 0x142#64\n" ++ "      ]\n" ++ "    | _ => false) = true := rfl\n" ++ "#print axioms AlienSModel.sPopcntSwar_eq_sPopcnt\n" ++ "#print axioms st_mut_to_ro\n" ++ "#print axioms st_callee_trap_wb\n" ++ "#print axioms st_spin_lock_cas\n" ++ "#print axioms st_sc_and_lhs_mut\n" ++ "#print axioms st_cap_x1\n" ++ "#print axioms st_cap_dash\n" ++ "#print axioms st_cap_resv\n" ++ "#print axioms st_cap_bitvec\n" ++ "#print axioms st_mixed_mmio_isa_order\n").

%% Runs Lean 4 with `-DwarningAsError=true` in private `tmp-dir` with isolated `LEAN_PATH`.
% !caps: !exec
% -spec xal_as_run_lean_strict(string(), string(), string(), boolean(), string() | nil) -> list(any()).
xal_as_run_lean_strict(LeanBin, TmpDir, Path, UseLp, OutOlean) ->
    Args = [LeanBin, "-DwarningAsError=true", ("--root=" ++ TmpDir)],
    Cmd = (Args ++ case (OutOlean =:= nil orelse OutOlean =:= []) of
    true -> [Path];
    false -> ["-o", OutOlean, Path]
end),
    Lp = case al_truthy(UseLp) of
        true -> TmpDir;
        false -> ""
    end,
    sys_exec(
        ([
            "/bin/sh",
            "-c",
            "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
            "_",
            Lp
        ] ++ Cmd),
        ""
    ).

%% Runs the live `alien-lean` binary via `/bin/sh` so relative or PATH-resolved `argv[0]` executes cleanly without stderr leakage.
% local
% !caps: (!io !exec)
% -spec xal_as_exec_self(list(string())) -> list(any()).
xal_as_exec_self(Args) ->
    sys_exec((["/bin/sh", "-c", "exec -- \"$@\"", "_", al_car(sys_argv())] ++ Args), "").

%% Exercises the REAL CLI `--check` path (exact match exits 0, 1-byte tamper exits 1) and L7 CLI flag checks via subprocess.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_as_st_cli_check(string(), string()) -> boolean().
xal_as_st_cli_check(AsDir, Src) ->
    SrcPath = (AsDir ++ "/cli_check.aln"),
    OutPath = (AsDir ++ "/cli_check.lean"),
    _Ws = write_file(SrcPath, Src),
    Base = [
        "--alien-s",
        "--file",
        SrcPath,
        "--out",
        OutPath,
        "--module",
        "AlienSSelfTest",
        "--import-prelude",
        "--mmio-model",
        "trace",
        "--isa-oracle",
        "aarch64"
    ],
    ExGen = xal_as_exec_self(Base),
    GenOk = case (al_nth(0, ExGen) =:= 0) of true -> xal_regular_file_p(OutPath); false -> nil end,
    ExOk = case al_truthy(GenOk) of
        true -> xal_as_exec_self((Base ++ ["--check"]));
        false -> [1, "", "gen failed"]
    end,
    _Wt = case al_truthy(GenOk) of
        true -> write_file(OutPath, (read_file(OutPath) ++ " "));
        false -> nil
    end,
    ExBad = case al_truthy(GenOk) of
        true -> xal_as_exec_self((Base ++ ["--check"]));
        false -> [0, "", ""]
    end,
    ExM = xal_as_exec_self(["--alien-s", "--file", SrcPath, "--module", "Foo.end"]),
    ExP = xal_as_exec_self(["--alien-s", "--file", SrcPath, "--import-prelude", "--prelude-module", "Foo.Bar"]),
    PureP = (AsDir ++ "/pure_mod.aln"),
    _Wp = write_file(PureP, "(def f ((x i64)) -> i64 (+ x 1))\n"),
    ExPm = xal_as_exec_self(["--file", PureP, "--module", "Bad\naxiom evil : False"]),
    BadletP = (AsDir ++ "/bad_let.aln"),
    _Wb = write_file(BadletP, "(def f () (let (x) x))\n"),
    ExBl = xal_as_exec_self(["--file", BadletP]),
    BlOk = ((not (al_nth(0, ExBl) =:= 0)) andalso
        (not al_truthy(xal_str_contains_p(al_nth(2, ExBl), "Backtrace")))),
    SymTgt = (AsDir ++ "/sym_tgt.txt"),
    SymOut = (AsDir ++ "/sym.out"),
    _Wtgt = write_file(SymTgt, "KEEP"),
    _Wln = sys_exec(["/bin/ln", "-s", SymTgt, SymOut], ""),
    ExSym = xal_as_exec_self(["--file", PureP, "--out", SymOut]),
    SymOk = ((not (al_nth(0, ExSym) =:= 0)) andalso (read_file(SymTgt) =:= "KEEP")),
    ExAli = xal_as_exec_self(["--file", PureP, "--out", PureP]),
    AliOk = case (not (al_nth(0, ExAli) =:= 0)) of
        true ->
            xal_str_contains_p(read_file(PureP), "(def f");
        false -> nil
    end,
    ColDir = (AsDir ++ "/c:dir"),
    ColSrc = (ColDir ++ "/col_src.aln"),
    _Mkc = sys_mkdir(ColDir),
    _Wc = write_file(ColSrc, Src),
    ExCali = xal_as_exec_self(["--alien-s", "--source", (ColSrc ++ ":add_one"), "--out", ColSrc]),
    CaliOk = ((not (al_nth(0, ExCali) =:= 0)) andalso (read_file(ColSrc) =:= Src)),
    ExCplain = xal_as_exec_self(
        [
            "--alien-s",
            "--source",
            ColSrc,
            "--module",
            "AlienSSelfTest",
            "--import-prelude",
            "--mmio-model",
            "trace",
            "--isa-oracle",
            "aarch64"
        ]
    ),
    CplainOk = (al_nth(0, ExCplain) =:= 0),
    NrPath = (ColDir ++ "/no_read.aln"),
    _Wnr = write_file(NrPath, Src),
    _Ch0 = sys_exec(["/bin/chmod", "000", NrPath], ""),
    ExNr = xal_as_exec_self(["--alien-s", "--file", NrPath]),
    _Ch6 = sys_exec(["/bin/chmod", "644", NrPath], ""),
    NrOk = ((not (al_nth(0, ExNr) =:= 0)) andalso
        (not al_truthy(xal_str_contains_p(al_nth(2, ExNr), "Backtrace")))),
    ExJb = xal_as_exec_self(["--jobs", "999999999999999999999999999999"]),
    JbOk = (al_nth(0, ExJb) =:= 2),
    ExDir = xal_as_exec_self(["--file", PureP, "--out", AsDir]),
    DirOk = ((not (al_nth(0, ExDir) =:= 0)) andalso
        (not al_truthy(xal_str_contains_p(al_nth(2, ExDir), "Backtrace")))),
    ExDd = xal_as_exec_self(["--file", PureP, "--", "--bogus"]),
    DdOk = (not (al_nth(0, ExDd) =:= 0)),
    FifoP = (AsDir ++ "/in.fifo"),
    LoopA = (AsDir ++ "/eloop_a"),
    LoopB = (AsDir ++ "/eloop_b"),
    _Mkfe = sys_exec(
        [
            "/bin/sh",
            "-c",
            "mkfifo \"$1\" && ln -s \"$3\" \"$2\" && ln -s \"$2\" \"$3\"",
            "_",
            FifoP,
            LoopA,
            LoopB
        ],
        ""
    ),
    ExFifo = xal_as_exec_self(["--file", FifoP]),
    ExLoop = xal_as_exec_self(["--file", LoopA]),
    FeOk = ((not (al_nth(0, ExFifo) =:= 0)) andalso
        (not al_truthy(xal_str_contains_p(al_nth(2, ExFifo), "Backtrace"))) andalso
        (not (al_nth(0, ExLoop) =:= 0)) andalso
        (not al_truthy(xal_str_contains_p(al_nth(2, ExLoop), "Backtrace"))) andalso
        (not al_truthy(xal_regular_file_p(FifoP))) andalso
        (not al_truthy(xal_regular_file_p(LoopA))) andalso
        (not al_truthy(xal_executable_p(FifoP))) andalso
        (not al_truthy(xal_executable_p(LoopA)))),
    Ok = case al_truthy(GenOk) of
        true ->
            case (al_nth(0, ExOk) =:= 0) of
                true ->
                    case (not (al_nth(0, ExBad) =:= 0)) of
                        true ->
                            case (not (al_nth(0, ExM) =:= 0)) of
                                true ->
                                    case (not (al_nth(0, ExP) =:= 0)) of
                                        true ->
                                            case (not (al_nth(0, ExPm) =:= 0)) of
                                                true ->
                                                    case al_truthy(BlOk) of
                                                        true ->
                                                            case al_truthy(SymOk) of
                                                                true ->
                                                                    case al_truthy(AliOk) of
                                                                        true ->
                                                                            case al_truthy(CaliOk) of
                                                                                true ->
                                                                                    case al_truthy(CplainOk) of
                                                                                        true ->
                                                                                            case al_truthy(NrOk) of
                                                                                                true ->
                                                                                                    case al_truthy(JbOk) of
                                                                                                        true ->
                                                                                                            case al_truthy(DirOk) of
                                                                                                                true ->
                                                                                                                    case al_truthy(DdOk) of true -> FeOk; false -> nil end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    xal_st_report(
        "alien-s-cli-check-and-flags",
        Ok,
        case al_truthy(Ok) of
            true -> "real CLI --check match=0, 1-byte tamper!=0, bad --module/--prelude-module rejected";
            false -> ("gen=" ++ al_str(al_nth(0, ExGen)) ++ " ok=" ++ al_str(al_nth(0, ExOk)) ++ " bad=" ++ al_str(al_nth(0, ExBad)) ++ " mod=" ++ al_str(al_nth(0, ExM)) ++ " pre=" ++ al_str(al_nth(0, ExP)) ++ " err=" ++ al_nth(2, ExGen))
        end
    ).

%% Runs real `--import-prelude --verify-lean` CLI path + live Lean 4.36.0 kernel verification with strict axiom audit.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_as_st_live_lean(string() | nil, string()) -> {boolean(), integer()}.
xal_as_st_live_lean(LeanBin, TmpDir) ->
    AsDir = (TmpDir ++ "/alien_s_st"),
    _Mk = sys_mkdir(AsDir),
    Src = xal_as_live_kernel_src(),
    Dk = xal_as_st_cli_check(AsDir, Src),
    Cfg = al_put(al_put(al_put(al_put(#{}, "module", "AlienSSelfTest"), "import-prelude", true), "mmio-model", "trace"), "isa-oracle", "aarch64"),
    Tr = xal_as_translate_str(Src, Cfg),
    case al_null(al_car(Tr)) of
        true -> al_cons(case al_truthy(Dk) of
    true ->
        xal_st_report("alien-s-live-lean4", nil, al_cdr(Tr));
    false -> nil
end, 0);
        false -> case (LeanBin =:= nil orelse LeanBin =:= []) of
            true -> al_cons(case al_truthy(Dk) of true -> xal_st_skip("alien-s-live-lean4"); false -> nil end, 1);
            false -> Emitted = al_at(al_cdr(Tr), 0),
            Vopts = al_put(#{}, "lean", LeanBin),
            Vcli = xal_as_verify_lean(Vopts, "AlienSSelfTest", Emitted, true, "AlienSModel"),
            PreLean = (AsDir ++ "/AlienSModel.lean"),
            PreOlean = (AsDir ++ "/AlienSModel.olean"),
            _Wp = write_file(PreLean, xal_as_emit_prelude_standalone("AlienSModel")),
            ExPre = xal_as_run_lean_strict(LeanBin, AsDir, PreLean, nil, PreOlean),
            TestLean = (AsDir ++ "/AlienSSelfTest.lean"),
            FullSrc = (Emitted ++ xal_as_live_kernel_checks()),
            _Wt = write_file(TestLean, FullSrc),
            ExT = case (al_nth(0, ExPre) =:= 0) of
                true -> xal_as_run_lean_strict(LeanBin, AsDir, TestLean, true, nil);
                false -> ExPre
            end,
            Rc = al_nth(0, ExT),
            Out = al_nth(1, ExT),
            Err = al_nth(2, ExT),
            AxOk = xal_as_axioms_strict_p(Out, Err, 10),
            Ok = case al_truthy(al_car(Vcli)) of
                true ->
                    case (al_nth(0, ExPre) =:= 0) of
                        true ->
                            case (Rc =:= 0) of true -> AxOk; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            al_cons(case al_truthy(Dk) of
    true ->
        xal_st_report(
            "alien-s-live-lean4",
            Ok,
            case al_truthy(Ok) of
                true -> ("exit=0 warnings=0 axioms=strict(10) verify-lean=ok import-prelude=AlienSModel lines=" ++ al_str(al_at(al_at(al_cdr(Tr), 1), 4)));
                false ->
                    ("vcli=" ++ case al_truthy(al_car(Vcli)) of
                true -> "ok";
                false -> al_cdr(Vcli)
            end ++ " rc=" ++ al_str(Rc) ++ " ax=" ++ case al_truthy(AxOk) of
                true -> "ok";
                false -> "bad"
            end ++ " out=" ++ Out ++ " err=" ++ Err)
            end
        );
    false -> nil
end, 0)
        end
    end.

%% Runs all Typed Alien-S extractor self-tests (negative validation, quoted-def, modes, real CLI --check, live Lean 4).
% !caps: (!io !fs !exec !try)
% -spec xal_st_run_alien_s(string() | nil, string()) -> {boolean(), integer()}.
xal_st_run_alien_s(LeanBin, TmpDir) ->
    Na = xal_as_check_neg_cases(xal_as_neg_matrix_a(), 0),
    Nb = xal_as_check_neg_cases(xal_as_neg_matrix_b(), 0),
    KNeg = xal_st_report(
        "alien-s-negative-validation",
        case al_truthy(al_car(Na)) of true -> al_car(Nb); false -> nil end,
        case (al_truthy(al_car(Na)) andalso al_truthy(al_car(Nb))) of
            true -> ("rejected=" ++ al_str(al_wrap((al_cdr(Na) + al_cdr(Nb)))) ++ " (syntax/ABI/DAG/alias/ISR/collisions/keywords/L4-dead-leaf/RAM+MMIO/ISA/sysreg)");
            false -> case al_null(al_car(Na)) of
                true -> al_cdr(Na);
                false -> al_cdr(Nb)
            end
        end
    ),
    Qd = xal_as_st_quoted_defs(),
    KQd = xal_st_report("alien-s-quoted-defs", al_car(Qd), al_cdr(Qd)),
    Md = xal_as_st_modes_and_neutral(),
    KMd = xal_st_report("alien-s-modes-and-neutral", al_car(Md), al_cdr(Md)),
    Lv = xal_as_st_live_lean(LeanBin, TmpDir),
    al_cons(case al_truthy(KNeg) of
    true ->
        case al_truthy(KQd) of
            true ->
                case al_truthy(KMd) of true -> al_car(Lv); false -> nil end;
            false -> nil
        end;
    false -> nil
end, al_cdr(Lv)).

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

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

