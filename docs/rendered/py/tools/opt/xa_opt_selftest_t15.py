# [Alien pure view (python) | 20 fns, 0 structs | 15 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Run the guarded optimizer on a source text with an explicit certifying mode and literal-get switch, returning
# `(vec ok out rewritten verified)`; `ok` is nil when the text does not parse.
# local
# !caps: (!fs-ro !try)
def xao_st_t15_run(src: str, laws, rlc: bool, litget: bool) -> list[Any]:
    pres = xao_parse_lisp(src)
    if (head(pres) is None):
        return [None, tail(pres), 0, 0]
    else:
        forms = tail(pres)
        oforms, sv, _crecs = xao_optimize_program_guarded_res_lg(
    forms,
    laws,
    4,
    250,
    rlc,
    xao_mg_resolve(forms, ".", None),
    litget
)
        return [True, xao_format_out(oforms), al_at(sv, 1), al_at(sv, 2)]

# Text assertion over one guarded run: every `present` needle survives, no `absent` needle appears, and exactly
# `rc` defs are rewritten (`vc` of them verified, the rest using trusted custom laws).
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_check(name: str, src: str, present: list[str], absent: list[str], rc: int, vc: int, laws, rlc: bool, litget: bool) -> bool:
    r = xao_st_t15_run(src, laws, rlc, litget)
    out = al_at(r, 1)
    pass_ = (
        (
            (
                (al_bool(al_num_eq(al_at(r, 2), rc)) and al_bool(al_num_eq(al_at(r, 3), vc)))
                if al_truthy(xao_st_t12_none_in_p(out, absent))
                else None
            )
            if al_truthy(xao_st_t12_all_in_p(out, present))
            else None
        )
        if al_truthy(al_at(r, 0))
        else None
    )
    return xao_st_report(
        name,
        pass_,
        (out + " (rewritten=" + str(al_at(r, 2)) + " verified=" + str(al_at(r, 3)) + ")")
    )

# Default-mode shorthand of xao-st-t15-check (literal-get law on, no Lean certificate).
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_chk(name: str, src: str, present: list[str], absent: list[str], rc: int, laws) -> bool:
    return xao_st_t15_check(name, src, present, absent, rc, rc, laws, None, True)

# The builtin laws plus one trusted custom law, `(- (+ x 1) 1) -> x`, which is wrong for floats: it fires on
# untyped values and must never fire on an `int`/`num`-tainted operand.
# local
def xao_st_t15_claws(laws):
    r = xao_parse_law_forms([[sym("law"), sym("t15-addsub1"), [sym("x")], [sym("-"), [sym("+"), sym("x"), 1], 1], sym("x")]])
    if (head(r) is None):
        return laws
    else:
        return xao_append_fast(laws, tail(r))

# A sibling def that always folds, so a kept-verbatim def is told apart from a program kept whole.
# local
def xao_st_t15_sib() -> str:
    return "(def sib ((x i64)) -> i64 (fx+ 3 4))\n"

# Source of the accepted trait program: an N-ary trait and impls, a parameterized impl binding an associated type,
# `:where` constraints including an equality, and impl members that still fold.
# local
def xao_st_t15_trait_src() -> str:
    return ("(trait (Convert a b) (convert ((x a)) -> b))\n" + "(impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string (fx+ x (fx+ 1 2)))))\n" + "(trait (Seq c) (:type Elem Show) (seq-len ((xs c)) -> i64) (seq-head ((xs c)) -> (? Elem)))\n" + "(impl (a) (Seq (list a)) (:type Elem a) (def seq-len ((xs (list a))) -> i64 (fx* (fx+ 1 1) 1)) " + "(def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n" + "(impl ((a Show) (b Show)) (Convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string (fx+ 2 2))))\n" + "(impl (Seq str) (:type Elem i64) (def seq-len ((xs str)) -> i64 (fx- 9 1)) (def seq-head ((xs str)) -> (? i64) nil))\n" + "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b) (cons x (convert x)))\n" + "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c) (let ((h (seq-head xs))) (if (null h) d h)))\n" + "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) (fx* 2 3)))\n" + xao_st_t15_sib())

# Wave-T15 trait acceptance: every new form is kept verbatim while the defs and impl members around it optimize.
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_traits_ok(laws) -> bool:
    return xao_all_pass(
        xao_st_t15_chk("t15-nary-trait-impl-where-accepted", xao_st_t15_trait_src(), [
            "(trait (convert a b) (convert ((x a)) -> b))",
            "(number-to-string (fx+ x 3))",
            "(impl (a) (seq (list a)) (:type elem a)",
            "(def seq-len ((xs (list a))) -> i64 2)",
            "(impl ((a show) (b show)) (convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string 4)))",
            "(def seq-len ((xs str)) -> i64 8)",
            "(def (sum-seq c :where (seq c) (= (elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) 6))",
            "(def (to-pair a b :where (convert a b))",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 6, laws),
        xao_st_report(
            "t15-shared-pimpl-rule",
            (
                (
                    (
                        (
                            (
                                (
                                    al_bool((xao_opt_impl_form_p(
                                        [
                                            sym("impl"),
                                            [sym("a")],
                                            [sym("seq"), [sym("list"), sym("a")]],
                                            [sym("def"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                        ]
                                    ) is None)) and
                                    (
                                        al_bool((xao_opt_param_impl_form_p(
                                            [
                                                sym("impl"),
                                                [sym("tr"), sym("i64")],
                                                [sym("def-"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                            ]
                                        ) is None)) and
                                        al_bool((xao_opt_param_impl_form_p(
                                            [
                                                sym("impl"),
                                                [sym("a"), sym("a")],
                                                [sym("seq"), [sym("pair"), sym("a"), sym("a")]],
                                                [sym("def"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                            ]
                                        ) is None))
                                    )
                                )
                                if al_truthy(xao_opt_impl_form_p([sym("impl"), [sym("convert"), sym("i64"), sym("str")]]))
                                else None
                            )
                            if al_truthy(xao_opt_impl_form_p(
                                [
                                    sym("impl"),
                                    [sym("tr"), sym("i64")],
                                    [sym("defun-local"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                ]
                            ))
                            else None
                        )
                        if al_truthy(xao_opt_impl_form_p(
                            [
                                sym("impl"),
                                [sym("tr"), sym("i64")],
                                [sym("def-"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                            ]
                        ))
                        else None
                    )
                    if al_truthy(xao_opt_impl_form_p(
                        [
                            sym("impl"),
                            [sym("seq"), sym("str")],
                            [sym(":type"), sym("elem"), sym("i64")],
                            [sym("def"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                        ]
                    ))
                    else None
                )
                if al_truthy(xao_opt_param_impl_form_p(
                    [
                        sym("impl"),
                        [sym("a")],
                        [sym("seq"), [sym("list"), sym("a")]],
                        [sym("def"), sym("f"), [[sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                    ]
                ))
                else None
            ),
            "parameterized iff the third element is a non-def, non-keyword headed list"
        ),
        xao_st_report(
            "t15-header-where-grammar",
            (
                (
                    (
                        al_equal(xao_fn_hdr_tparams([sym("f"), sym("a"), sym("b"), sym(":where"), [sym("convert"), sym("a"), sym("b")]]), [sym("a"), sym("b")]) and
                        (
                            al_bool((xao_fn_hdr_valid_p([sym("f"), sym("a"), sym(":where")]) is None)) and
                            (
                                al_bool((xao_fn_hdr_valid_p([sym("f"), sym(":where"), [sym("seq"), sym("c")]]) is None)) and
                                (
                                    al_bool((xao_fn_hdr_valid_p([sym("f"), sym("a"), sym(":foo")]) is None)) and
                                    (
                                        al_bool((xao_fn_hdr_valid_p([sym("f"), sym("a"), sym(":where"), [sym("seq"), sym("c")], 3]) is None)) and
                                        (
                                            al_bool((xao_fn_hdr_valid_p([sym("f"), sym("a"), sym(":where"), [sym("="), sym("elem"), sym("i64")]]) is None)) and
                                            al_bool((xao_fn_hdr_valid_p([sym("f"), sym("a"), sym(":where"), [sym(":seq"), sym("a")]]) is None))
                                        )
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(xao_fn_hdr_valid_p(
                        [
                            sym("f"),
                            sym("c"),
                            sym(":where"),
                            [sym("seq"), sym("c")],
                            [sym("="), [sym("elem"), sym("c")], sym("i64")]
                        ]
                    ))
                    else None
                )
                if al_truthy(xao_fn_hdr_valid_p([sym("f"), sym("a"), sym("b"), sym(":where"), [sym("convert"), sym("a"), sym("b")]]))
                else None
            ),
            ":where needs a constraint, keywords are never type parameters"
        )
    )

# Wave-T15 trait rejections: a def with a malformed header is kept verbatim while its sibling folds; an unreadable
# trait or impl, or a reserved space-led declaration, keeps the whole program verbatim.
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_traits_rej(laws) -> bool:
    return xao_all_pass(
        xao_st_t15_chk("t15-where-empty-and-keyword-param-def-kept", ("(def (f a :where) ((x a)) -> i64 (fx+ 1 2))\n(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))\n" + xao_st_t15_sib()), [
            "(def (f a :where) ((x a)) -> i64 (fx+ 1 2))",
            "(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 1, laws),
        xao_st_t15_chk("t15-dup-trait-param-program-kept", ("(trait (C a a) (foo ((x a)) -> a))\n" + xao_st_t15_sib()), ["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-space-led-trait-program-kept", ("(trait (| c| a) (foo ((x a)) -> a))\n" + xao_st_t15_sib()), ["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-space-led-assoc-program-kept", ("(trait (C a) (:type | e|) (foo ((x a)) -> a))\n" + xao_st_t15_sib()), ["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-space-led-struct-program-kept", ("(struct | rec:c| (x i64))\n" + xao_st_t15_sib()), ["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-space-led-impl-target-program-kept", ("(impl (Show | rec:c|) (def shw ((v i64)) -> str \"x\"))\n" + xao_st_t15_sib()), ["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-record-impl-target-program-kept", ("(impl (Show (record (:a i64))) (def shw ((v i64)) -> str \"x\"))\n" + xao_st_t15_sib()), ["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-keyword-trait-param-program-kept", ("(trait (C :a) (foo ((x i64)) -> i64))\n" + xao_st_t15_sib()), ["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-nary-trait-method-shadows-builtin", ("(trait (C a b) (car ((x a)) -> b))\n(def h () (car (cons 1 2)))\n" + xao_st_t15_sib()), ["(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"], None, 1, laws),
        xao_st_t15_chk("t15-nary-impl-member-shadows-builtin", ("(trait (C a b) (foo ((x a)) -> b))\n(impl (C i64 str) (def car ((x i64)) -> str \"c\"))\n" + "(def h () (car (cons 1 2)))\n" + xao_st_t15_sib()), ["(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"], None, 1, laws)
    )

# Wave-T15 record grammar at the type-expression level.
# local
# !caps: !io
def xao_st_t15_rec_grammar() -> bool:
    rs = map_put({}, "r", True)
    return xao_st_report(
        "t15-record-type-grammar",
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            (
                                                                                (
                                                                                    (
                                                                                        (
                                                                                            xao_reserved_type_alias_name_p(" rec:c")
                                                                                            if al_truthy(xao_reserved_type_alias_name_p("record"))
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xao_type_expr_p_with(xao_st_t15_nest(16), None, True))
                                                                                        else None
                                                                                    )
                                                                                    if (xao_type_expr_p_with(xao_st_t15_nest(17), None, True) is None)
                                                                                    else None
                                                                                )
                                                                                if (xao_type_expr_p_with(sym(" rec:c"), None, True) is None)
                                                                                else None
                                                                            )
                                                                            if (xao_type_expr_p_with(sym("record"), None, True) is None)
                                                                            else None
                                                                        )
                                                                        if (xao_type_expr_p_with([sym("list"), [sym("!record"), [sym(":a"), sym("i64")]]], None, True) is None)
                                                                        else None
                                                                    )
                                                                    if (xao_type_expr_p_with([sym("record"), [sym(":"), sym("str")]], None, True) is None)
                                                                    else None
                                                                )
                                                                if (xao_type_expr_p_with([sym("record"), sym("&open"), [sym(":host"), sym("str")]], None, True) is None)
                                                                else None
                                                            )
                                                            if (xao_type_expr_p_with([sym("record"), [sym(":host"), sym("str"), sym("i64")]], None, True) is None)
                                                            else None
                                                        )
                                                        if (xao_type_expr_p_with([sym("record"), [sym(":host"), sym(":opt")]], None, True) is None)
                                                        else None
                                                    )
                                                    if (xao_type_expr_p_with([sym("record"), [sym(":host")]], None, True) is None)
                                                    else None
                                                )
                                                if (xao_type_expr_p_with([sym("record"), [sym("host"), sym("str")]], None, True) is None)
                                                else None
                                            )
                                            if (xao_type_expr_p_with([sym("record"), [sym(":a"), sym("i64")], [sym(":a"), sym("str")]], None, True) is None)
                                            else None
                                        )
                                        if (xao_type_expr_p_with([sym("record"), [sym(":a"), sym("i64")], [sym(":a"), sym("str")]], None, True) is None)
                                        else None
                                    )
                                    if (xao_type_expr_p_with(
                                        [sym("record"), [sym(":host"), sym("str")], sym("&open"), sym("r")],
                                        None,
                                        True
                                    ) is None)
                                    else None
                                )
                                if al_truthy(xao_type_expr_p_with(
                                    [sym("record"), [sym(":inner"), [sym("record"), [sym(":z"), [sym("?"), sym("bool")]]]]],
                                    None,
                                    True
                                ))
                                else None
                            )
                            if al_truthy(xao_type_expr_p_with([sym("!record"), [sym(":n"), sym("i64")]], None, True))
                            else None
                        )
                        if al_truthy(xao_type_expr_p_with([sym("record"), [sym(":host"), sym("str")], sym("&open"), sym("r")], rs, True))
                        else None
                    )
                    if al_truthy(xao_type_expr_p_with([sym("record"), sym("&open")], None, True))
                    else None
                )
                if al_truthy(xao_type_expr_p_with([sym("record")], None, True))
                else None
            )
            if al_truthy(xao_type_expr_p_with(
                [
                    sym("record"),
                    [sym(":host"), sym("str")],
                    [sym(":port"), sym("i64")],
                    [sym(":timeout"), sym(":opt"), sym("i64")]
                ],
                None,
                True
            ))
            else None
        ),
        "fields, optional keys, rows, uniqueness, nesting cap and reserved names"
    )

# A record type nested `n` deep through one field.
# local
def xao_st_t15_nest(n: int):
    if (n <= 1):
        return [sym("record"), [sym(":z"), sym("i64")]]
    else:
        return [sym("record"), [sym(":z"), xao_st_t15_nest(al_wrap((n - 1)))]]

# Wave-T15 record acceptance: aliases of records, refined fields, optional keys and rows are accepted and bodies
# still fold; malformed record annotations keep only their own def.
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_records(laws) -> bool:
    return xao_all_pass(
        xao_st_t15_chk("t15-record-alias-program-optimizes", ("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n" + "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n" + "(def endpoint ((c Config)) -> str (cat (get c ':host) (number-to-string (fx+ 1 2))))\n" + "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (cat (get cfg ':host) (number-to-string (fx+ 1 2))))\n" + "(def bump ((c (!record (:n i64)))) -> (!record (:n i64)) (put c ':n (fx* 2 3)))\n" + xao_st_t15_sib()), [
            "(type config (record (:host str) (:port port) (:tls (? bool)) (:timeout :opt i64)))",
            "(number-to-string 3)",
            "-> str (cat (get cfg ':host) (number-to-string 3)))",
            "(put c ':n 6)",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 4, laws),
        xao_st_t15_chk("t15-malformed-record-def-kept", ("(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))\n" + "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))\n" + "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))\n" + "(def k ((c record)) -> i64 (fx+ 1 2))\n" + xao_st_t15_sib()), [
            "(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))",
            "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))",
            "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))",
            "(def k ((c record)) -> i64 (fx+ 1 2))",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 1, laws),
        xao_st_t15_chk("t15-type-named-record-program-kept", ("(type record i64)\n" + xao_st_t15_sib()), ["(fx+ 3 4)"], None, 0, laws)
    )

# Source of the taint program: every `t*` def reads a value that may be a BigInt or float through a record field or
# an associated type projection, every `u*` def reads only fixnum-or-untyped values.
# local
def xao_st_t15_taint_src() -> str:
    return ("(type Config (record (:host str) (:port i64) (:n :opt int)))\n" + "(type Deep (record (:j (record (:z num)))))\n" + "(type Plain (record (:host str) (:port i64)))\n" + "(struct Box (cfg (record (:v int))))\n" + "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n" + "(impl (Seq str) (:type Elem int) (def seq-head ((xs str)) -> (? int) nil) " + "(def peek ((e Elem)) -> any (- (+ e 1) 1)))\n" + "(def t1 ((c Config)) -> any (- (+ (get c ':n) 1) 1))\n" + "(def t2 ((c Deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))\n" + "(def (t3 c :where (Seq c)) ((xs c) (d (Elem c))) -> any (- (+ d 1) 1))\n" + "(def t4 ((c (? Config))) -> any (- (+ (get c ':n) 1) 1))\n" + "(def t5 ((b Box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))\n" + "(def mk () -> (record (:v num)) (map ':v 1.5))\n" + "(def t6 () -> any (- (+ (get (mk) ':v) 1) 1))\n" + "(def t7 ((c Config)) -> any (let ((d c)) (- (+ (get d ':n) 1) 1)))\n" + "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))\n" + "(def u1 ((c Plain)) -> any (- (+ (get c ':port) 1) 1))\n" + "(def u2 (x) (- (+ x 1) 1))\n")

# Wave-T15 taint safety: the trusted float-unsound custom law fires on the `u*` defs and never on a `t*` def or the
# impl member reading an associated type.
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_taint(laws) -> bool:
    return xao_st_t15_check("t15-int-num-taint-through-records-and-assoc", xao_st_t15_taint_src(), [
        "(def peek ((e elem)) -> any (- (+ e 1) 1))",
        "(def t1 ((c config)) -> any (- (+ (get c ':n) 1) 1))",
        "(def t2 ((c deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))",
        "(def (t3 c :where (seq c)) ((xs c) (d (elem c))) -> any (- (+ d 1) 1))",
        "(def t4 ((c (? config))) -> any (- (+ (get c ':n) 1) 1))",
        "(def t5 ((b box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))",
        "(def t6 nil -> any (- (+ (get (mk) ':v) 1) 1))",
        "(let ((d c)) (- (+ (get d ':n) 1) 1))",
        "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))",
        "(def u1 ((c plain)) -> any (get c ':port))",
        "(def u2 (x) x)"
    ], None, 2, 0, xao_st_t15_claws(laws), None, True)

# Wave-T15 taint classification at the declared-kind level.
# local
# !caps: !io
def xao_st_t15_taint_kinds() -> bool:
    al = map_put(map_put({}, "cfg", [sym("alias"), None, [sym("record"), [sym(":n"), sym("int")]]]), xao_t15_assoc_key("elem"), [sym("alias"), None, sym("num")])
    return xao_st_report(
        "t15-declared-kind-taint",
        (
            al_eq(xao_declared_type_kind_al([sym("record"), [sym(":n"), sym("int")]], al), sym("num")) and
            (
                al_eq(xao_declared_type_kind_al([sym("record"), [sym(":n"), sym(":opt"), sym("number")]], al), sym("num")) and
                (
                    al_eq(xao_declared_type_kind_al(sym("cfg"), al), sym("num")) and
                    (
                        al_eq(xao_declared_type_kind_al([sym("?"), sym("cfg")], al), sym("num")) and
                        (
                            al_eq(xao_declared_type_kind_al([sym("elem"), sym("c")], al), sym("num")) and
                            (
                                al_eq(xao_declared_type_kind_al([sym("m/elem"), sym("c")], al), sym("num")) and
                                (
                                    al_eq(xao_declared_type_kind_al(sym("elem"), al), sym("num")) and
                                    (
                                        al_eq(xao_declared_type_kind([sym("!record"), [sym(":a"), [sym("record"), [sym(":b"), sym("int")]]]]), sym("num")) and
                                        (
                                            al_bool((xao_declared_type_kind_al([sym("record"), [sym(":n"), sym("i64")], [sym(":s"), sym("str")]], al) is None)) and
                                            (
                                                al_bool((xao_declared_type_kind_al([sym("list"), sym("i64")], al) is None)) and
                                                al_eq(xao_decl_result_taint_kind_al([sym("record"), [sym(":v"), sym("int")]], al), sym("ret-num"))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        ),
        "records reaching int/num and every projection fail closed; fixnum-only records do not"
    )

# Wave-T15 literal-get positives: map literals, make-map and put chains and map-get fold when every discarded value
# is pure and total; an impure selected value is kept (its effect still runs).
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_litget_ok(laws) -> bool:
    return xao_st_t15_chk("t15-litget-folds", ("(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n" + "(def a2 ((x i64)) -> i64 (map-get (map-put (map-put (make-map) ':a x) ':b 3) ':a))\n" + "(def a3 ((x i64) (y i64)) -> i64 (get (put (map ':a y) ':b x) ':b))\n" + "(def a4 ((x i64)) -> any (get (map ':a (print x) ':b \"s\") ':a))\n" + "(def a5 ((x i64)) -> any (get (map 'p x 'q nil) 'p))\n"), [
        "(def a1 nil -> i64 2)",
        "(def a2 ((x i64)) -> i64 x)",
        "(def a3 ((x i64) (y i64)) -> i64 x)",
        "(def a4 ((x i64)) -> any (print x))",
        "(def a5 ((x i64)) -> any x)"
    ], None, 5, laws)

# Wave-T15 literal-get negatives: duplicate and case-folded duplicate keys, non-literal keys, absent keys, impure or
# trapping discarded values and every kind of shadowing keep the get untouched.
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_litget_rej(laws) -> bool:
    return xao_st_t15_chk("t15-litget-totality-and-shadow-safety", ("(def n1 ((x i64)) -> any (get (map ':a x ':a 2) ':a))\n" + "(def n2 ((x i64)) -> any (get (map '|K| x 'k 2 ':b 3) ':b))\n" + "(def n3 ((x i64) (k sym)) -> any (get (map k x ':b 2) ':b))\n" + "(def n4 ((x i64)) -> any (get (map ':a x) ':zz))\n" + "(def n5 ((x i64)) -> any (get (map ':a (print x) ':b 2) ':b))\n" + "(def n6 ((x any)) -> any (get (map ':a (car x) ':b 2) ':b))\n" + "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))\n" + "(def n8 ((x i64)) -> any (let ((map (lambda (k v) 5))) (get (map ':a x) ':a)))\n" + "(def n9 ((x i64)) -> any (get (map ':a x ':b (sys-time-ns)) ':a))\n" + "(def n10 ((x i64)) -> any (get (map ':a x ':b 2) (quote :a) 7))\n" + "(def n11 ((x i64)) -> any (quote (get (map ':a x) ':a)))\n"), [
        "(get (map ':a x ':a 2) ':a)",
        "(get (map 'k x 'k 2 ':b 3) ':b)",
        "(get (map k x ':b 2) ':b)",
        "(get (map ':a x) ':zz)",
        "(get (map ':a (print x) ':b 2) ':b)",
        "(get (map ':a (car x) ':b 2) ':b)",
        "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))",
        "(let ((map (lambda (k v) 5))) (get (map ':a x) ':a))",
        "(get (map ':a x ':b (sys-time-ns)) ':a)",
        "(get (map ':a x ':b 2) ':a 7)",
        "'(get (map ':a x) ':a)"
    ], None, 0, laws)

# Wave-T15 literal-get under the certifying paths and against a top-level shadow: the law never fires under the
# Lean-certificate mode, under `--equiv-orig`, or when a program redefines a builtin it relies on.
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_litget_modes(laws) -> bool:
    src = "(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n"
    return xao_all_pass(
        xao_st_t15_check("t15-litget-off-under-lean-cert", src, ["(get (map ':a 1 ':b 2) ':b)"], None, 0, 0, laws, True, True),
        xao_st_t15_check("t15-litget-off-under-equiv-orig", src, ["(get (map ':a 1 ':b 2) ':b)"], None, 0, 0, laws, None, None),
        xao_st_t15_chk("t15-litget-off-when-top-level-shadowed", ("(def make-map () 7)\n" + src), ["(get (map ':a 1 ':b 2) ':b)"], None, 0, laws),
        xao_st_report(
            "t15-equiv-orig-flag-parsed",
            (
                lambda r:
                    (al_eq(tail(r).get("equiv-orig"), True) if al_truthy(head(r)) else None)
            )(xao_parse_args_loop(["--file", "x.aln", "--equiv-orig"], xao_default_opts())),
            "--equiv-orig is a boolean alien-opt flag"
        ),
        xao_st_report(
            "t15-litget-flag-reserved",
            (
                (
                    (
                        al_bool((xao_t15_litget_on_p(True, map_put({}, xao_t15_litget_flag(), True)) is None)) and
                        al_bool((xao_t15_litget_on_p(None, {}) is None))
                    )
                    if al_truthy(xao_t15_litget_on_p(None, map_put({}, xao_t15_litget_flag(), True)))
                    else None
                )
                if (head(xao_parse_law_forms([[sym("law"), xao_t15_litget_flag(), [sym("x")], [sym("fx+"), sym("x"), 0], sym("x")]])) is None)
                else None
            ),
            "the enabling sentinel cannot be forged by a custom law and is ignored under the Lean mode"
        )
    )

# Wave-T15 literal-get verifier: it accepts the rewrites the law makes and rejects forged ones.
# local
# !caps: !io
def xao_st_t15_litget_verifier() -> bool:
    sh = map_put({}, sym("x"), True)
    iv = map_put({}, sym("x"), sym("fix"))
    return xao_st_report(
        "t15-litget-verifier",
        (
            (
                (
                    al_bool((xao_litget_verify(
                        [
                            sym("get"),
                            [sym("map"), [sym("quote"), sym(":a")], 1, [sym("quote"), sym(":b")], 2],
                            [sym("quote"), sym(":b")]
                        ],
                        1,
                        {},
                        {},
                        None
                    ) is None)) and
                    (
                        al_bool((xao_litget_verify(
                            [
                                sym("get"),
                                [sym("map"), [sym("quote"), sym(":a")], 1, [sym("quote"), sym(":a")], 2],
                                [sym("quote"), sym(":a")]
                            ],
                            1,
                            {},
                            {},
                            None
                        ) is None)) and
                        (
                            al_bool((xao_litget_verify(
                                [
                                    sym("get"),
                                    [sym("map"), [sym("quote"), sym(":a")], 1, [sym("quote"), sym(":b")], [sym("car"), sym("y")]],
                                    [sym("quote"), sym(":a")]
                                ],
                                1,
                                {},
                                {},
                                None
                            ) is None)) and
                            (
                                al_bool((xao_litget_verify(
                                    [sym("quote"), [sym("get"), [sym("map"), [sym("quote"), sym(":a")], 1], [sym("quote"), sym(":a")]]],
                                    [sym("quote"), 1],
                                    {},
                                    {},
                                    None
                                ) is None)) and
                                (
                                    al_bool((xao_litget_verify(
                                        [
                                            sym("let"),
                                            [[sym("get"), sym("car")]],
                                            [sym("get"), [sym("map"), [sym("quote"), sym(":a")], 1], [sym("quote"), sym(":a")]]
                                        ],
                                        [sym("let"), [[sym("get"), sym("car")]], 1],
                                        {},
                                        {},
                                        None
                                    ) is None)) and
                                    al_bool((xao_litget_verify([sym("g"), 1, 2], [sym("g"), 1], {}, {}, None) is None))
                                )
                            )
                        )
                    )
                )
                if al_truthy(xao_litget_verify(
                    [
                        sym("f"),
                        [sym("get"), [sym("map"), [sym("quote"), sym(":a")], sym("x")], [sym("quote"), sym(":a")]]
                    ],
                    [sym("f"), sym("x")],
                    sh,
                    iv,
                    None
                ))
                else None
            )
            if al_truthy(xao_litget_verify(
                [
                    sym("get"),
                    [sym("map"), [sym("quote"), sym(":a")], 1, [sym("quote"), sym(":b")], 2],
                    [sym("quote"), sym(":b")]
                ],
                2,
                {},
                {},
                None
            ))
            else None
        ),
        "independent re-check of every literal-get rewrite"
    )

# Adversarial-review regressions (T15-VLO red team): binder scoping of the literal-get law (a rebound i64 name, a
# `bind` producer, lambda type annotations), a module-qualified `:where` header shadowing builtins, and taint through
# nested associated types, module-scoped record aliases and generic structs holding records.
# local
# !caps: (!io !fs-ro !try)
def xao_st_t15_review(laws) -> bool:
    return xao_all_pass(
        xao_st_t15_chk("t15-review-litget-binder-scope", ("(def boom ((x i64)) -> i64 (let ((x \"nf\")) (get (map ':a (fx+ x 1) ':b 42) ':b)))\n" + "(def f () (bind (a b) (values (get (map ':k a ':m 1) ':m) 2) (+ a b)))\n" + "(def g () (lambda ((x i64)) (get (map ':a i64 ':b 2) ':b)))\n" + xao_st_t15_sib()), [
            "(get (map ':a (fx+ x 1) ':b 42) ':b)",
            "(values (get (map ':k a ':m 1) ':m) 2)",
            "(get (map ':a i64 ':b 2) ':b)",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 1, laws),
        xao_st_t15_chk("t15-review-qualified-where-shadow", ("(module M (export Seq seq-len) (trait (Seq c) (seq-len ((xs c)) -> i64)) (impl (Seq str) (def seq-len ((xs str)) -> i64 (len xs))))\n" + "(def (get c :where (M/Seq c)) ((m any) (k any)) -> i64 99)\n(def (fx+ c :where (M/Seq c)) ((a i64) (b i64)) -> i64 777)\n" + "(def f () -> i64 (get (map ':a 1 ':b 2) ':b))\n(def g () -> i64 (fx+ 1 2))\n"), ["(def f nil -> i64 (get (map ':a 1 ':b 2) ':b))", "(def g nil -> i64 (fx+ 1 2))"], None, 0, laws),
        xao_st_t15_check("t15-review-taint-nested-assoc-scoped-alias-generic-struct", ("(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n" + "(impl (Seq str) (:type Elem num) (def seq-head ((xs str)) -> (? num) 1.5))\n" + "(def (f c :where (Seq c)) ((xs c) (d (? (Elem c)))) -> any (- (+ d 1) 1))\n" + "(def (g c :where (Seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))\n" + "(module M (export Cfg) (type Inner num) (type Cfg (record (:n Inner))))\n(type Outer (record (:c M/Cfg)))\n" + "(def h ((o Outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))\n" + "(struct (Box a) (r (record (:v a))))\n(def k ((b (Box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))\n" + "(def u2 (x) (- (+ x 1) 1))\n"), [
            "(def (f c :where (seq c)) ((xs c) (d (? (elem c)))) -> any (- (+ d 1) 1))",
            "(def (g c :where (seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))",
            "(def h ((o outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))",
            "(def k ((b (box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))",
            "(def u2 (x) x)"
        ], None, 1, 0, xao_st_t15_claws(laws), None, True)
    )

# Wave-T15 gate for alien-opt: acceptance, rejection, taint safety and literal-get totality/mode safety.
# !caps: (!io !fs-ro !try)
def xao_st_test_t15(laws) -> bool:
    return xao_all_pass(
        xao_st_t15_traits_ok(laws),
        xao_st_t15_traits_rej(laws),
        xao_st_t15_rec_grammar(),
        xao_st_t15_records(laws),
        xao_st_t15_taint(laws),
        xao_st_t15_taint_kinds(),
        xao_st_t15_litget_ok(laws),
        xao_st_t15_litget_rej(laws),
        xao_st_t15_litget_modes(laws),
        xao_st_t15_litget_verifier(),
        xao_st_t15_review(laws)
    )

