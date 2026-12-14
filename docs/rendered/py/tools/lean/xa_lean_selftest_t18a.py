# [Alien pure view (python) | 12 fns, 0 structs | 4 effectful]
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
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# The positive program: the contract's worked examples plus BigInt-versus-i64, lazy and trapping defaults, a
# closed record pattern that skips a required key, a default visible to its guard and the binding forms.
# local
def xal_st_t18a_src() -> str:
    return ("(type Req (record (:method str) (:path str) (:timeout :opt i64)))\n" + "(def route ((q Req)) -> i64 (match q\n" + "  ((record (:method \"GET\") (:path p) (:timeout :opt tmo 5000)) (+ (len p) tmo))\n" + "  ((record (:method m) (:path _) (:timeout :opt _)) (len m))))\n" + "(def describe (v) (match v (nil 0) ((: n i64) n) ((: s str) (len s)) ((record (:path p) &open) (len p))))\n" + "(def f (v) (match v ((record (:a x)) x) (_ 'no)))\n" + "(def g (v) (if-match (record (:a (: x i64)) &open) v (* x 2) -1))\n" + "(def h (a b) (if-some ((x a) (y (+ x b))) (list x y) 'none))\n" + "(def w (a) (when-some (x a) (+ x 1)))\n" + "(def wm (v) (when-match (: s str) v (len s)))\n" + "(def k (v) (match v ((: n i64) 1) ((: b int) 2)))\n" + "(def lazy (v) (match v ((record (:a :opt x (sym 5)) &open) x) (_ 'later)))\n" + "(type R2 (record (:a i64) (:b i64)))\n" + "(def cr ((r R2)) -> i64 (match r ((record (:a x)) 1) ((record (:a x) (:b y)) 2)))\n" + "(def gd (v) (match v ((record (:t :opt x 5) &open) :when (> x 3) x) (_ 0)))\n" + "(data Sh (Circle (r i64)) (Sq (s i64)))\n" + "(def sh (v) (match v ((: c Sh) 1) ((: o (? (or str sym))) 2)))\n" + "(data Opt (None) (Some (v i64)))\n" + "(def u (o) (match o ((Some x) x) (nil 0) ((None) 1)))\n" + "(def u5 (o) (match o ((Some x) x) (nil 0)))\n")

# Lean map literal over `(key . value-text)` entries.
# local
def xal_st_t18a_m(kvs) -> str:
    return ("(AVal.map [" + xal_join(
        xal_list_map((lambda kv: ("(AVal.sym \"" + head(kv) + "\", " + tail(kv) + ")")), kvs),
        ", "
    ) + "])")

# Lean string value text.
# local
def xal_st_t18a_s(x: str) -> str:
    return ("(AVal.str (" + xal_lean_bytes(x) + "))")

# Positive theorems, each closed by `rfl` (the model evaluates the arms; no unmodelled marker is reached).
# local
def xal_st_t18a_pos_thms() -> str:
    get = cons(":method", xal_st_t18a_s("GET"))
    return xal_join(
        [
            ("theorem t18a_route1 : route " + xal_st_t18a_m([get, cons(":path", xal_st_t18a_s("/ab"))]) + " = AVal.int 5003 := by rfl"),
            ("theorem t18a_route2 : route " + xal_st_t18a_m([get, cons(":path", xal_st_t18a_s("/ab")), cons(":timeout", "AVal.int 7")]) + " = AVal.int 10 := by rfl"),
            ("theorem t18a_route3 : route " + xal_st_t18a_m([cons(":method", xal_st_t18a_s("POST")), cons(":path", xal_st_t18a_s("/"))]) + " = AVal.int 4 := by rfl"),
            "theorem t18a_desc_nil : describe AVal.nil = AVal.int 0 := by rfl",
            "theorem t18a_desc_int : describe (AVal.int 7) = AVal.int 7 := by rfl",
            ("theorem t18a_desc_str : describe " + xal_st_t18a_s("abc") + " = AVal.int 3 := by rfl"),
            ("theorem t18a_desc_rec : describe " + xal_st_t18a_m([cons(":path", xal_st_t18a_s("xy")), cons(":z", "AVal.int 1")]) + " = AVal.int 2 := by rfl"),
            "theorem t18a_desc_sym : describe (AVal.sym \"q\") = AVal.err \"Match failure\" := by rfl",
            "theorem t18a_desc_big : describe (AVal.int 4611686018427387904) = AVal.err \"Match failure\" := by rfl",
            "theorem t18a_desc_fix_edge : describe (AVal.int 1152921504606846975) = AVal.int 1152921504606846975 := by rfl",
            ("theorem t18a_f1 : f " + xal_st_t18a_m([cons(":a", "AVal.int 1")]) + " = AVal.int 1 := by rfl"),
            ("theorem t18a_f_closed : f " + xal_st_t18a_m([cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]) + " = AVal.sym \"no\" := by rfl"),
            ("theorem t18a_f_nil : f " + xal_st_t18a_m([cons(":a", "AVal.nil")]) + " = AVal.nil := by rfl"),
            "theorem t18a_f_empty : f (AVal.map []) = AVal.sym \"no\" := by rfl",
            ("theorem t18a_g1 : g " + xal_st_t18a_m([cons(":a", "AVal.int 4"), cons(":q", "AVal.int 0")]) + " = AVal.int 8 := by rfl"),
            ("theorem t18a_g2 : g " + xal_st_t18a_m([cons(":a", xal_st_t18a_s("s"))]) + " = AVal.int (-1) := by rfl"),
            "theorem t18a_h1 : h (AVal.int 1) (AVal.int 2) = aList [AVal.int 1, AVal.int 3] := by rfl",
            "theorem t18a_h2 : h AVal.nil (AVal.int 2) = AVal.sym \"none\" := by rfl",
            "theorem t18a_w : w (AVal.int 1) = AVal.int 2 ∧ w AVal.nil = AVal.nil := by constructor <;> rfl",
            ("theorem t18a_wm : wm " + xal_st_t18a_s("ab") + " = AVal.int 2 ∧ wm (AVal.int 1) = AVal.nil := by constructor <;> rfl"),
            "theorem t18a_k_big : k (AVal.int 1152921504606846976) = AVal.int 2 := by rfl",
            "theorem t18a_k_fix : k (AVal.int (-1152921504606846976)) = AVal.int 1 := by rfl",
            ("theorem t18a_lazy_present : lazy " + xal_st_t18a_m([cons(":a", "AVal.int 3")]) + " = AVal.int 3 := by rfl"),
            "theorem t18a_trap_absent : lazy (AVal.map []) = AVal.err \"type\" := by rfl",
            ("theorem t18a_cr : cr " + xal_st_t18a_m([cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]) + " = AVal.int 2 := by rfl"),
            "theorem t18a_gd_dflt : gd (AVal.map []) = AVal.int 5 := by rfl",
            ("theorem t18a_gd_guard : gd " + xal_st_t18a_m([cons(":t", "AVal.int 1")]) + " = AVal.int 0 := by rfl"),
            "theorem t18a_u : u AVal.nil = AVal.int 0 ∧ u (AVal.vec [AVal.err \"__data_3:opt:some\", AVal.int 3]) = AVal.int 3 ∧ u (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.int 1 := by refine ⟨?_, ?_, ?_⟩ <;> rfl",
            "theorem t18a_u5 : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.err \"Match failure\" := by rfl",
            ("theorem t18a_sh : sh " + xal_st_t18a_s("x") + " = AVal.int 2 ∧ sh AVal.nil = AVal.int 2 ∧ sh (AVal.int 1) = AVal.err \"Match failure\" := by refine ⟨?_, ?_, ?_⟩ <;> rfl")
        ],
        "\n"
    )

# Number of positive theorems in xal-st-t18a-pos-thms.
# local
def xal_st_t18a_pos_count() -> int:
    return 30

# Kernel negatives: each false claim, appended alone to the extracted program, must be refuted (`simp` reduces it
# to an unsolved `False`).
# local
def xal_st_t18a_neg_thms():
    return [
        "theorem t18a_neg_fix61 : k (AVal.int 1152921504606846976) = AVal.int 1 := by simp [k]",
        "theorem t18a_neg_desc : describe (AVal.int 1152921504606846976) = AVal.int 1152921504606846976 := by simp [describe]",
        "theorem t18a_neg_trap : lazy (AVal.map []) = AVal.sym \"later\" := by simp [lazy]",
        ("theorem t18a_neg_lazy : lazy " + xal_st_t18a_m([cons(":a", "AVal.int 3")]) + " = AVal.err \"type\" := by simp [lazy]"),
        ("theorem t18a_neg_closed : cr " + xal_st_t18a_m([cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]) + " = AVal.int 1 := by simp [cr]"),
        ("theorem t18a_neg_f : f " + xal_st_t18a_m([cons(":a", "AVal.int 1"), cons(":b", "AVal.int 2")]) + " = AVal.int 1 := by simp [f]"),
        "theorem t18a_neg_fall : describe (AVal.sym \"q\") = AVal.nil := by simp [describe]",
        "theorem t18a_neg_adt_fall : u5 (AVal.vec [AVal.err \"__data_3:opt:none\"]) = AVal.nil := by simp [u5]"
    ]

# Programs that must be rejected at extraction, each for its own reason: `(source . message-substring)`.
# local
def xal_st_t18a_extract_negs():
    return [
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

# Every extraction negative is rejected with its expected message; returns `(cons ok count-or-detail)`.
# local
def xal_st_t18a_rejects(cases, n: int):
    if (cases is None):
        return cons(True, n)
    else:
        pr = xal_parse_lisp(head(head(cases)))
        if (head(pr) is None):
            return cons(None, ("unparsable negative: " + head(head(cases))))
        else:
            ok, msg, _dc, _lc = xal_translate_program(tail(pr), "T18aReject")
            if al_truthy(ok):
                return cons(None, ("accepted: " + head(head(cases))))
            elif (not al_truthy(xal_str_contains_p(msg, tail(head(cases))))):
                return cons(None, ("wrong reason (" + msg + ") for: " + head(head(cases))))
            else:
                return xal_st_t18a_rejects(tail(cases), al_wrap((n + 1)))

# Write each kernel negative as its own Lean file; returns `(cons jobs keys)`.
# local
# !caps: !fs
def xal_st_t18a_write_negs(negs, code: str, tmp_dir: str, i: int, jobs, keys):
    if (negs is None):
        return cons(reverse(jobs), reverse(keys))
    else:
        key = ("t18a_neg_" + str(i))
        p = (tmp_dir + "/" + key + ".lean")
        write_file(p, xal_st_t15_insert(code, "T18aTest", head(negs)))
        return xal_st_t18a_write_negs(tail(negs), code, tmp_dir, al_wrap((i + 1)), cons([key, p], jobs), cons(cons(key, p), keys))

# Prepares the Wave-T18A suite: extraction-time rejections, the positive file and one file per kernel negative.
# !caps: !fs
def xal_st_prep_t18a(lean_bin, tmp_dir, use_pre):
    rj = xal_st_t18a_rejects(xal_st_t18a_extract_negs(), 0)
    pres = xal_parse_lisp(xal_st_t18a_src())
    if (head(rj) is None):
        return [sym("done"), None, tail(rj)]
    elif (head(pres) is None):
        return [sym("done"), None, tail(pres)]
    elif (lean_bin is None):
        return [sym("skip")]
    else:
        ok, code, dcnt, _lcnt = xal_translate_program_opts(tail(pres), "T18aTest", use_pre)
        if (ok is None):
            return [sym("done"), None, ("T18A positive suite failed to extract: " + code)]
        else:
            p = (tmp_dir + "/t18a_patterns.lean")
            full = xal_st_t15_insert(code, "T18aTest", xal_st_t18a_pos_thms())
            has_model = (
                (
                    (
                        (
                            xal_str_contains_p(code, "aMapLenN __xal_m =")
                            if al_truthy(xal_str_contains_p(code, "(AVal.err \"Match failure\")"))
                            else None
                        )
                        if al_truthy(xal_str_contains_p(code, "if aIsErr __xal_t18d0 then __xal_t18d0 else"))
                        else None
                    )
                    if al_truthy(xal_str_contains_p(code, "aMapHasB __xal_m (AVal.sym \":timeout\")"))
                    else None
                )
                if al_truthy(xal_str_contains_p(code, "aIsFix61 __xal_m"))
                else None
            )
            no_sorry_src = al_bool((not al_truthy(xal_str_contains_p(full, "sorry"))))
            nr = (write_file(p, full), xal_st_t18a_write_negs(xal_st_t18a_neg_thms(), code, tmp_dir, 0, None, None))[-1]
            return [
                sym("run"),
                cons(["t18a_patterns", p], head(nr)),
                [p, dcnt, tail(rj), no_sorry_src, has_model, tail(nr)]
            ]

# True when every kernel negative was refuted: non-zero exit with `simp` reducing the false claim to `False`.
# local
# !caps: !exec
def xal_st_t18a_refuted_p(lean_bin, tmp_dir, res_map, keys, use_pre):
    if (keys is None):
        return True
    else:
        ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, head(head(keys)), tail(head(keys)), use_pre)
        both = (nth(1, ex) + "\n" + nth(2, ex))
        return (
            (
                (
                    (
                        xal_st_t18a_refuted_p(lean_bin, tmp_dir, res_map, tail(keys), use_pre)
                        if (not al_truthy(xal_str_contains_p(both, "sorry")))
                        else None
                    )
                    if al_truthy(xal_str_contains_p(both, "⊢ False"))
                    else None
                )
                if al_truthy(xal_str_contains_p(both, "unsolved goals"))
                else None
            )
            if (not al_num_eq(nth(0, ex), 0))
            else None
        )

# Checks the live Lean results for the Wave-T18A suite.
# !caps: (!io !exec)
def xal_st_finish_t18a(lean_bin, tmp_dir, prep, res_map, use_pre):
    tag = al_at(prep, 0)
    if al_eq(tag, sym("skip")):
        return xal_st_skip("t18a-patterns-lean4")
    elif al_eq(tag, sym("done")):
        return xal_st_report("t18a-patterns-lean4", al_at(prep, 1), al_at(prep, 2))
    else:
        st = al_at(prep, 2)
        ex = xal_st_get_lean_res(lean_bin, tmp_dir, res_map, "t18a_patterns", al_at(st, 0), use_pre)
        out = nth(1, ex)
        err = nth(2, ex)
        no_sorry_ax = xal_st_no_sorry_ax_p(out, err)
        no_warn = xal_st_no_warn_p(out, err)
        kern_ok = xal_st_t18a_refuted_p(lean_bin, tmp_dir, res_map, al_at(st, 5), use_pre)
        pass_ = (
            (
                (
                    ((kern_ok if al_truthy(al_at(st, 4)) else None) if al_truthy(no_warn) else None)
                    if al_truthy(no_sorry_ax)
                    else None
                )
                if al_truthy(al_at(st, 3))
                else None
            )
            if al_num_eq(nth(0, ex), 0)
            else None
        )
        return xal_st_report(
            "t18a-patterns-lean4",
            pass_,
            (
                ("exit=0 sorry=0 sorryAx=0 warnings=0 defuns=" + str(al_at(st, 1)) + " positive_theorems=" + str(xal_st_t18a_pos_count()) + " kernel_refuted=" + str(xal_proper_list_len(al_at(st, 5))) + " extract_rejected=" + str(al_at(st, 2)))
                if al_truthy(pass_)
                else ("rc=" + str(nth(0, ex)) + " warn_ok=" + ("t" if al_truthy(no_warn) else "nil") + " has_model=" + ("t" if al_truthy(al_at(st, 4)) else "nil") + " kernel_refuted=" + ("t" if al_truthy(kern_ok) else "nil") + " err=" + err + " out=" + out)
            )
        )

