// [Alien pure view (rust) | 20 fns, 0 structs | 15 effectful]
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

/// Run the guarded optimizer on a source text with an explicit certifying mode and literal-get switch, returning
/// `(vec ok out rewritten verified)`; `ok` is nil when the text does not parse.
// local
// !caps: (!fs-ro !try)
fn xao_st_t15_run(src: String, laws: Val, rlc: bool, litget: bool) -> Vec<Val> {
    let pres = xao_parse_lisp(src);
    if head(pres).is_none() {
        vec![None, tail(pres), 0, 0]
    } else {
        let forms = tail(pres);
        let (oforms, sv, _crecs) = xao_optimize_program_guarded_res_lg(
    forms,
    laws,
    4,
    250,
    rlc,
    xao_mg_resolve(forms, ".", None),
    litget
);
        vec![true, xao_format_out(oforms), al_at(sv, 1), al_at(sv, 2)]
    }
}

/// Text assertion over one guarded run: every `present` needle survives, no `absent` needle appears, and exactly
/// `rc` defs are rewritten (`vc` of them verified, the rest using trusted custom laws).
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_check(name: String, src: String, present: Vec<String>, absent: Vec<String>, rc: i64, vc: i64, laws: Val, rlc: bool, litget: bool) -> bool {
    let r = xao_st_t15_run(src, laws, rlc, litget);
    let out = al_at(r, 1);
    let pass = if al_truthy(&(al_at(r, 0))) {
        if al_truthy(&(xao_st_t12_all_in_p(out, present))) {
            if al_truthy(&(xao_st_t12_none_in_p(out, absent))) {
                ((al_at(r, 2) == rc) && (al_at(r, 3) == vc))
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    xao_st_report(
        name,
        pass,
        concat(out, " (rewritten=", (al_at(r, 2)).to_string(), " verified=", (al_at(r, 3)).to_string(), ")")
    )
}

/// Default-mode shorthand of xao-st-t15-check (literal-get law on, no Lean certificate).
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_chk(name: String, src: String, present: Vec<String>, absent: Vec<String>, rc: i64, laws: Val) -> bool {
    xao_st_t15_check(name, src, present, absent, rc, rc, laws, None, true)
}

/// The builtin laws plus one trusted custom law, `(- (+ x 1) 1) -> x`, which is wrong for floats: it fires on
/// untyped values and must never fire on an `int`/`num`-tainted operand.
// local
fn xao_st_t15_claws(laws: Val) -> Val {
    let r = xao_parse_law_forms(
        vec![
            vec![
                sym("law"),
                sym("t15-addsub1"),
                vec![sym("x")],
                vec![sym("-"), vec![sym("+"), sym("x"), 1], 1],
                sym("x")
            ]
        ]
    );
    if head(r).is_none() {
        laws
    } else {
        xao_append_fast(laws, tail(r))
    }
}

/// A sibling def that always folds, so a kept-verbatim def is told apart from a program kept whole.
// local
fn xao_st_t15_sib() -> String {
    "(def sib ((x i64)) -> i64 (fx+ 3 4))\n"
}

/// Source of the accepted trait program: an N-ary trait and impls, a parameterized impl binding an associated type,
/// `:where` constraints including an equality, and impl members that still fold.
// local
fn xao_st_t15_trait_src() -> String {
    concat("(trait (Convert a b) (convert ((x a)) -> b))\n", "(impl (Convert i64 str) (def convert ((x i64)) -> str (number-to-string (fx+ x (fx+ 1 2)))))\n", "(trait (Seq c) (:type Elem Show) (seq-len ((xs c)) -> i64) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (a) (Seq (list a)) (:type Elem a) (def seq-len ((xs (list a))) -> i64 (fx* (fx+ 1 1) 1)) ", "(def seq-head ((xs (list a))) -> (? a) (if (null xs) nil (car xs))))\n", "(impl ((a Show) (b Show)) (Convert (pair a b) str) (def convert ((x (pair a b))) -> str (number-to-string (fx+ 2 2))))\n", "(impl (Seq str) (:type Elem i64) (def seq-len ((xs str)) -> i64 (fx- 9 1)) (def seq-head ((xs str)) -> (? i64) nil))\n", "(def (to-pair a b :where (Convert a b)) ((x a)) -> (pair a b) (cons x (convert x)))\n", "(def (first-or c :where (Seq c)) ((xs c) (d (Elem c))) -> (Elem c) (let ((h (seq-head xs))) (if (null h) d h)))\n", "(def (sum-seq c :where (Seq c) (= (Elem c) i64)) ((xs c)) -> i64 (fx+ (seq-len xs) (fx* 2 3)))\n", xao_st_t15_sib())
}

/// Wave-T15 trait acceptance: every new form is kept verbatim while the defs and impl members around it optimize.
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_traits_ok(laws: Val) -> bool {
    xao_all_pass(
        xao_st_t15_chk("t15-nary-trait-impl-where-accepted", xao_st_t15_trait_src(), vec![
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
            if al_truthy(&(xao_opt_param_impl_form_p(
                    vec![
                        sym("impl"),
                        vec![sym("a")],
                        vec![sym("seq"), vec![sym("list"), sym("a")]],
                        vec![sym("def"), sym("f"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                    ]
                ))) {
                if al_truthy(&(xao_opt_impl_form_p(
                        vec![
                            sym("impl"),
                            vec![sym("seq"), sym("str")],
                            vec![sym(":type"), sym("elem"), sym("i64")],
                            vec![sym("def"), sym("f"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                        ]
                    ))) {
                    if al_truthy(&(xao_opt_impl_form_p(
                            vec![
                                sym("impl"),
                                vec![sym("tr"), sym("i64")],
                                vec![sym("def-"), sym("f"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                            ]
                        ))) {
                        if al_truthy(&(xao_opt_impl_form_p(
                                vec![
                                    sym("impl"),
                                    vec![sym("tr"), sym("i64")],
                                    vec![
                                        sym("defun-local"),
                                        sym("f"),
                                        vec![vec![sym("x"), sym("i64")]],
                                        sym("->"),
                                        sym("i64"),
                                        sym("x")
                                    ]
                                ]
                            ))) {
                            if al_truthy(&(xao_opt_impl_form_p(vec![sym("impl"), vec![sym("convert"), sym("i64"), sym("str")]]))) {
                                (
                                    (xao_opt_impl_form_p(
                                        vec![
                                            sym("impl"),
                                            vec![sym("a")],
                                            vec![sym("seq"), vec![sym("list"), sym("a")]],
                                            vec![sym("def"), sym("f"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                        ]
                                    )).is_none() &&
                                    (
                                        (xao_opt_param_impl_form_p(
                                            vec![
                                                sym("impl"),
                                                vec![sym("tr"), sym("i64")],
                                                vec![sym("def-"), sym("f"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                            ]
                                        )).is_none() &&
                                        (xao_opt_param_impl_form_p(
                                            vec![
                                                sym("impl"),
                                                vec![sym("a"), sym("a")],
                                                vec![sym("seq"), vec![sym("pair"), sym("a"), sym("a")]],
                                                vec![sym("def"), sym("f"), vec![vec![sym("x"), sym("i64")]], sym("->"), sym("i64"), sym("x")]
                                            ]
                                        )).is_none()
                                    )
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
            } else {
                None
            },
            "parameterized iff the third element is a non-def, non-keyword headed list"
        ),
        xao_st_report(
            "t15-header-where-grammar",
            if al_truthy(&(xao_fn_hdr_valid_p(vec![sym("f"), sym("a"), sym("b"), sym(":where"), vec![sym("convert"), sym("a"), sym("b")]]))) {
                if al_truthy(&(xao_fn_hdr_valid_p(
                        vec![
                            sym("f"),
                            sym("c"),
                            sym(":where"),
                            vec![sym("seq"), sym("c")],
                            vec![sym("="), vec![sym("elem"), sym("c")], sym("i64")]
                        ]
                    ))) {
                    (
                        (xao_fn_hdr_tparams(vec![sym("f"), sym("a"), sym("b"), sym(":where"), vec![sym("convert"), sym("a"), sym("b")]]) == vec![sym("a"), sym("b")]) &&
                        (
                            (xao_fn_hdr_valid_p(vec![sym("f"), sym("a"), sym(":where")])).is_none() &&
                            (
                                (xao_fn_hdr_valid_p(vec![sym("f"), sym(":where"), vec![sym("seq"), sym("c")]])).is_none() &&
                                (
                                    (xao_fn_hdr_valid_p(vec![sym("f"), sym("a"), sym(":foo")])).is_none() &&
                                    (
                                        (xao_fn_hdr_valid_p(vec![sym("f"), sym("a"), sym(":where"), vec![sym("seq"), sym("c")], 3])).is_none() &&
                                        (
                                            (xao_fn_hdr_valid_p(vec![sym("f"), sym("a"), sym(":where"), vec![sym("="), sym("elem"), sym("i64")]])).is_none() &&
                                            (xao_fn_hdr_valid_p(vec![sym("f"), sym("a"), sym(":where"), vec![sym(":seq"), sym("a")]])).is_none()
                                        )
                                    )
                                )
                            )
                        )
                    )
                } else {
                    None
                }
            } else {
                None
            },
            ":where needs a constraint, keywords are never type parameters"
        )
    )
}

/// Wave-T15 trait rejections: a def with a malformed header is kept verbatim while its sibling folds; an unreadable
/// trait or impl, or a reserved space-led declaration, keeps the whole program verbatim.
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_traits_rej(laws: Val) -> bool {
    xao_all_pass(
        xao_st_t15_chk("t15-where-empty-and-keyword-param-def-kept", concat("(def (f a :where) ((x a)) -> i64 (fx+ 1 2))\n(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))\n", xao_st_t15_sib()), vec![
            "(def (f a :where) ((x a)) -> i64 (fx+ 1 2))",
            "(def (g a :foo) ((x a)) -> i64 (fx+ 1 2))",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 1, laws),
        xao_st_t15_chk("t15-dup-trait-param-program-kept", concat("(trait (C a a) (foo ((x a)) -> a))\n", xao_st_t15_sib()), vec!["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-space-led-trait-program-kept", concat("(trait (| c| a) (foo ((x a)) -> a))\n", xao_st_t15_sib()), vec!["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-space-led-assoc-program-kept", concat("(trait (C a) (:type | e|) (foo ((x a)) -> a))\n", xao_st_t15_sib()), vec!["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-space-led-struct-program-kept", concat("(struct | rec:c| (x i64))\n", xao_st_t15_sib()), vec!["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-space-led-impl-target-program-kept", concat("(impl (Show | rec:c|) (def shw ((v i64)) -> str \"x\"))\n", xao_st_t15_sib()), vec!["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-record-impl-target-program-kept", concat("(impl (Show (record (:a i64))) (def shw ((v i64)) -> str \"x\"))\n", xao_st_t15_sib()), vec!["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-keyword-trait-param-program-kept", concat("(trait (C :a) (foo ((x i64)) -> i64))\n", xao_st_t15_sib()), vec!["(fx+ 3 4)"], None, 0, laws),
        xao_st_t15_chk("t15-nary-trait-method-shadows-builtin", concat("(trait (C a b) (car ((x a)) -> b))\n(def h () (car (cons 1 2)))\n", xao_st_t15_sib()), vec!["(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"], None, 1, laws),
        xao_st_t15_chk("t15-nary-impl-member-shadows-builtin", concat("(trait (C a b) (foo ((x a)) -> b))\n(impl (C i64 str) (def car ((x i64)) -> str \"c\"))\n", "(def h () (car (cons 1 2)))\n", xao_st_t15_sib()), vec!["(def h nil (car (cons 1 2)))", "(def sib ((x i64)) -> i64 7)"], None, 1, laws)
    )
}

/// Wave-T15 record grammar at the type-expression level.
// local
// !caps: !io
fn xao_st_t15_rec_grammar() -> bool {
    let rs = map_put(HashMap::new(), "r", true);
    xao_st_report(
        "t15-record-type-grammar",
        if al_truthy(&(xao_type_expr_p_with(
                vec![
                    sym("record"),
                    vec![sym(":host"), sym("str")],
                    vec![sym(":port"), sym("i64")],
                    vec![sym(":timeout"), sym(":opt"), sym("i64")]
                ],
                None,
                true
            ))) {
            if al_truthy(&(xao_type_expr_p_with(vec![sym("record")], None, true))) {
                if al_truthy(&(xao_type_expr_p_with(vec![sym("record"), sym("&open")], None, true))) {
                    if al_truthy(&(xao_type_expr_p_with(
                            vec![sym("record"), vec![sym(":host"), sym("str")], sym("&open"), sym("r")],
                            rs,
                            true
                        ))) {
                        if al_truthy(&(xao_type_expr_p_with(vec![sym("!record"), vec![sym(":n"), sym("i64")]], None, true))) {
                            if al_truthy(&(xao_type_expr_p_with(
                                    vec![
                                        sym("record"),
                                        vec![sym(":inner"), vec![sym("record"), vec![sym(":z"), vec![sym("?"), sym("bool")]]]]
                                    ],
                                    None,
                                    true
                                ))) {
                                if (xao_type_expr_p_with(
                                        vec![sym("record"), vec![sym(":host"), sym("str")], sym("&open"), sym("r")],
                                        None,
                                        true
                                    )).is_none() {
                                    if (xao_type_expr_p_with(
                                            vec![sym("record"), vec![sym(":a"), sym("i64")], vec![sym(":a"), sym("str")]],
                                            None,
                                            true
                                        )).is_none() {
                                        if (xao_type_expr_p_with(
                                                vec![sym("record"), vec![sym(":a"), sym("i64")], vec![sym(":a"), sym("str")]],
                                                None,
                                                true
                                            )).is_none() {
                                            if (xao_type_expr_p_with(vec![sym("record"), vec![sym("host"), sym("str")]], None, true)).is_none() {
                                                if (xao_type_expr_p_with(vec![sym("record"), vec![sym(":host")]], None, true)).is_none() {
                                                    if (xao_type_expr_p_with(vec![sym("record"), vec![sym(":host"), sym(":opt")]], None, true)).is_none() {
                                                        if (xao_type_expr_p_with(vec![sym("record"), vec![sym(":host"), sym("str"), sym("i64")]], None, true)).is_none() {
                                                            if (xao_type_expr_p_with(vec![sym("record"), sym("&open"), vec![sym(":host"), sym("str")]], None, true)).is_none() {
                                                                if (xao_type_expr_p_with(vec![sym("record"), vec![sym(":"), sym("str")]], None, true)).is_none() {
                                                                    if (xao_type_expr_p_with(
                                                                            vec![sym("list"), vec![sym("!record"), vec![sym(":a"), sym("i64")]]],
                                                                            None,
                                                                            true
                                                                        )).is_none() {
                                                                        if (xao_type_expr_p_with(sym("record"), None, true)).is_none() {
                                                                            if (xao_type_expr_p_with(sym(" rec:c"), None, true)).is_none() {
                                                                                if (xao_type_expr_p_with(xao_st_t15_nest(17), None, true)).is_none() {
                                                                                    if al_truthy(&(xao_type_expr_p_with(xao_st_t15_nest(16), None, true))) {
                                                                                        if al_truthy(&(xao_reserved_type_alias_name_p("record"))) {
                                                                                            xao_reserved_type_alias_name_p(" rec:c")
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
        },
        "fields, optional keys, rows, uniqueness, nesting cap and reserved names"
    )
}

/// A record type nested `n` deep through one field.
// local
fn xao_st_t15_nest(n: i64) -> Val {
    if (n <= 1) {
        vec![sym("record"), vec![sym(":z"), sym("i64")]]
    } else {
        vec![sym("record"), vec![sym(":z"), xao_st_t15_nest(al_wrap((n - 1)))]]
    }
}

/// Wave-T15 record acceptance: aliases of records, refined fields, optional keys and rows are accepted and bodies
/// still fold; malformed record annotations keep only their own def.
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_records(laws: Val) -> bool {
    xao_all_pass(
        xao_st_t15_chk("t15-record-alias-program-optimizes", concat("(type Port (i64 p (and (>= p 1) (<= p 65535))))\n", "(type Config (record (:host str) (:port Port) (:tls (? bool)) (:timeout :opt i64)))\n", "(def endpoint ((c Config)) -> str (cat (get c ':host) (number-to-string (fx+ 1 2))))\n", "(def (get-host r) ((cfg (record (:host str) &open r))) -> str (cat (get cfg ':host) (number-to-string (fx+ 1 2))))\n", "(def bump ((c (!record (:n i64)))) -> (!record (:n i64)) (put c ':n (fx* 2 3)))\n", xao_st_t15_sib()), vec![
            "(type config (record (:host str) (:port port) (:tls (? bool)) (:timeout :opt i64)))",
            "(number-to-string 3)",
            "-> str (cat (get cfg ':host) (number-to-string 3)))",
            "(put c ':n 6)",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 4, laws),
        xao_st_t15_chk("t15-malformed-record-def-kept", concat("(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))\n", "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))\n", "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))\n", "(def k ((c record)) -> i64 (fx+ 1 2))\n", xao_st_t15_sib()), vec![
            "(def f ((c (record (:a i64) (:a i64)))) -> i64 (fx+ 1 2))",
            "(def g ((c (record (:a i64) &open r))) -> i64 (fx+ 1 2))",
            "(def h ((c (list (!record (:a i64))))) -> i64 (fx+ 1 2))",
            "(def k ((c record)) -> i64 (fx+ 1 2))",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 1, laws),
        xao_st_t15_chk("t15-type-named-record-program-kept", concat("(type record i64)\n", xao_st_t15_sib()), vec!["(fx+ 3 4)"], None, 0, laws)
    )
}

/// Source of the taint program: every `t*` def reads a value that may be a BigInt or float through a record field or
/// an associated type projection, every `u*` def reads only fixnum-or-untyped values.
// local
fn xao_st_t15_taint_src() -> String {
    concat("(type Config (record (:host str) (:port i64) (:n :opt int)))\n", "(type Deep (record (:j (record (:z num)))))\n", "(type Plain (record (:host str) (:port i64)))\n", "(struct Box (cfg (record (:v int))))\n", "(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str) (:type Elem int) (def seq-head ((xs str)) -> (? int) nil) ", "(def peek ((e Elem)) -> any (- (+ e 1) 1)))\n", "(def t1 ((c Config)) -> any (- (+ (get c ':n) 1) 1))\n", "(def t2 ((c Deep)) -> any (- (+ (get (get c ':j) ':z) 1) 1))\n", "(def (t3 c :where (Seq c)) ((xs c) (d (Elem c))) -> any (- (+ d 1) 1))\n", "(def t4 ((c (? Config))) -> any (- (+ (get c ':n) 1) 1))\n", "(def t5 ((b Box)) -> any (- (+ (get (box-cfg b) ':v) 1) 1))\n", "(def mk () -> (record (:v num)) (map ':v 1.5))\n", "(def t6 () -> any (- (+ (get (mk) ':v) 1) 1))\n", "(def t7 ((c Config)) -> any (let ((d c)) (- (+ (get d ':n) 1) 1)))\n", "(def t8 ((c (list (record (:k int))))) -> any (- (+ (get (car c) ':k) 1) 1))\n", "(def u1 ((c Plain)) -> any (- (+ (get c ':port) 1) 1))\n", "(def u2 (x) (- (+ x 1) 1))\n")
}

/// Wave-T15 taint safety: the trusted float-unsound custom law fires on the `u*` defs and never on a `t*` def or the
/// impl member reading an associated type.
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_taint(laws: Val) -> bool {
    xao_st_t15_check("t15-int-num-taint-through-records-and-assoc", xao_st_t15_taint_src(), vec![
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
    ], None, 2, 0, xao_st_t15_claws(laws), None, true)
}

/// Wave-T15 taint classification at the declared-kind level.
// local
// !caps: !io
fn xao_st_t15_taint_kinds() -> bool {
    let al = map_put(map_put(HashMap::new(), "cfg", vec![sym("alias"), None, vec![sym("record"), vec![sym(":n"), sym("int")]]]), xao_t15_assoc_key("elem"), vec![sym("alias"), None, sym("num")]);
    xao_st_report(
        "t15-declared-kind-taint",
        (
            al_eq(xao_declared_type_kind_al(vec![sym("record"), vec![sym(":n"), sym("int")]], al), sym("num")) &&
            (
                al_eq(xao_declared_type_kind_al(vec![sym("record"), vec![sym(":n"), sym(":opt"), sym("number")]], al), sym("num")) &&
                (
                    al_eq(xao_declared_type_kind_al(sym("cfg"), al), sym("num")) &&
                    (
                        al_eq(xao_declared_type_kind_al(vec![sym("?"), sym("cfg")], al), sym("num")) &&
                        (
                            al_eq(xao_declared_type_kind_al(vec![sym("elem"), sym("c")], al), sym("num")) &&
                            (
                                al_eq(xao_declared_type_kind_al(vec![sym("m/elem"), sym("c")], al), sym("num")) &&
                                (
                                    al_eq(xao_declared_type_kind_al(sym("elem"), al), sym("num")) &&
                                    (
                                        al_eq(xao_declared_type_kind(vec![sym("!record"), vec![sym(":a"), vec![sym("record"), vec![sym(":b"), sym("int")]]]]), sym("num")) &&
                                        (
                                            (xao_declared_type_kind_al(
                                                vec![sym("record"), vec![sym(":n"), sym("i64")], vec![sym(":s"), sym("str")]],
                                                al
                                            )).is_none() &&
                                            (
                                                (xao_declared_type_kind_al(vec![sym("list"), sym("i64")], al)).is_none() &&
                                                al_eq(xao_decl_result_taint_kind_al(vec![sym("record"), vec![sym(":v"), sym("int")]], al), sym("ret-num"))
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
}

/// Wave-T15 literal-get positives: map literals, make-map and put chains and map-get fold when every discarded value
/// is pure and total; an impure selected value is kept (its effect still runs).
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_litget_ok(laws: Val) -> bool {
    xao_st_t15_chk("t15-litget-folds", concat("(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n", "(def a2 ((x i64)) -> i64 (map-get (map-put (map-put (make-map) ':a x) ':b 3) ':a))\n", "(def a3 ((x i64) (y i64)) -> i64 (get (put (map ':a y) ':b x) ':b))\n", "(def a4 ((x i64)) -> any (get (map ':a (print x) ':b \"s\") ':a))\n", "(def a5 ((x i64)) -> any (get (map 'p x 'q nil) 'p))\n"), vec![
        "(def a1 nil -> i64 2)",
        "(def a2 ((x i64)) -> i64 x)",
        "(def a3 ((x i64) (y i64)) -> i64 x)",
        "(def a4 ((x i64)) -> any (print x))",
        "(def a5 ((x i64)) -> any x)"
    ], None, 5, laws)
}

/// Wave-T15 literal-get negatives: duplicate and case-folded duplicate keys, non-literal keys, absent keys, impure or
/// trapping discarded values and every kind of shadowing keep the get untouched.
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_litget_rej(laws: Val) -> bool {
    xao_st_t15_chk("t15-litget-totality-and-shadow-safety", concat("(def n1 ((x i64)) -> any (get (map ':a x ':a 2) ':a))\n", "(def n2 ((x i64)) -> any (get (map '|K| x 'k 2 ':b 3) ':b))\n", "(def n3 ((x i64) (k sym)) -> any (get (map k x ':b 2) ':b))\n", "(def n4 ((x i64)) -> any (get (map ':a x) ':zz))\n", "(def n5 ((x i64)) -> any (get (map ':a (print x) ':b 2) ':b))\n", "(def n6 ((x any)) -> any (get (map ':a (car x) ':b 2) ':b))\n", "(def n7 ((x i64) (get any)) -> any (get (map ':a x) ':a))\n", "(def n8 ((x i64)) -> any (let ((map (lambda (k v) 5))) (get (map ':a x) ':a)))\n", "(def n9 ((x i64)) -> any (get (map ':a x ':b (sys-time-ns)) ':a))\n", "(def n10 ((x i64)) -> any (get (map ':a x ':b 2) (quote :a) 7))\n", "(def n11 ((x i64)) -> any (quote (get (map ':a x) ':a)))\n"), vec![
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
}

/// Wave-T15 literal-get under the certifying paths and against a top-level shadow: the law never fires under the
/// Lean-certificate mode, under `--equiv-orig`, or when a program redefines a builtin it relies on.
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_litget_modes(laws: Val) -> bool {
    let src = "(def a1 () -> i64 (get (map ':a 1 ':b 2) ':b))\n";
    xao_all_pass(
        xao_st_t15_check("t15-litget-off-under-lean-cert", src, vec!["(get (map ':a 1 ':b 2) ':b)"], None, 0, 0, laws, true, true),
        xao_st_t15_check("t15-litget-off-under-equiv-orig", src, vec!["(get (map ':a 1 ':b 2) ':b)"], None, 0, 0, laws, None, None),
        xao_st_t15_chk("t15-litget-off-when-top-level-shadowed", concat("(def make-map () 7)\n", src), vec!["(get (map ':a 1 ':b 2) ':b)"], None, 0, laws),
        xao_st_report(
            "t15-equiv-orig-flag-parsed",
            {
                let r = xao_parse_args_loop(vec!["--file", "x.aln", "--equiv-orig"], xao_default_opts());
                (if al_truthy(&(head(r))) { al_eq(tail(r).get("equiv-orig"), true) } else { None })
            },
            "--equiv-orig is a boolean alien-opt flag"
        ),
        xao_st_report(
            "t15-litget-flag-reserved",
            if (head(xao_parse_law_forms(vec![vec![sym("law"), xao_t15_litget_flag(), vec![sym("x")], vec![sym("fx+"), sym("x"), 0], sym("x")]]))).is_none() {
                if al_truthy(&(xao_t15_litget_on_p(None, map_put(HashMap::new(), xao_t15_litget_flag(), true)))) {
                    (
                        (xao_t15_litget_on_p(true, map_put(HashMap::new(), xao_t15_litget_flag(), true))).is_none() &&
                        (xao_t15_litget_on_p(None, HashMap::new())).is_none()
                    )
                } else {
                    None
                }
            } else {
                None
            },
            "the enabling sentinel cannot be forged by a custom law and is ignored under the Lean mode"
        )
    )
}

/// Wave-T15 literal-get verifier: it accepts the rewrites the law makes and rejects forged ones.
// local
// !caps: !io
fn xao_st_t15_litget_verifier() -> bool {
    let sh = map_put(HashMap::new(), sym("x"), true);
    let iv = map_put(HashMap::new(), sym("x"), sym("fix"));
    xao_st_report(
        "t15-litget-verifier",
        if al_truthy(&(xao_litget_verify(
                vec![
                    sym("get"),
                    vec![sym("map"), vec![sym("quote"), sym(":a")], 1, vec![sym("quote"), sym(":b")], 2],
                    vec![sym("quote"), sym(":b")]
                ],
                2,
                HashMap::new(),
                HashMap::new(),
                None
            ))) {
            if al_truthy(&(xao_litget_verify(
                    vec![
                        sym("f"),
                        vec![
                            sym("get"),
                            vec![sym("map"), vec![sym("quote"), sym(":a")], sym("x")],
                            vec![sym("quote"), sym(":a")]
                        ]
                    ],
                    vec![sym("f"), sym("x")],
                    sh,
                    iv,
                    None
                ))) {
                (
                    (xao_litget_verify(
                        vec![
                            sym("get"),
                            vec![sym("map"), vec![sym("quote"), sym(":a")], 1, vec![sym("quote"), sym(":b")], 2],
                            vec![sym("quote"), sym(":b")]
                        ],
                        1,
                        HashMap::new(),
                        HashMap::new(),
                        None
                    )).is_none() &&
                    (
                        (xao_litget_verify(
                            vec![
                                sym("get"),
                                vec![sym("map"), vec![sym("quote"), sym(":a")], 1, vec![sym("quote"), sym(":a")], 2],
                                vec![sym("quote"), sym(":a")]
                            ],
                            1,
                            HashMap::new(),
                            HashMap::new(),
                            None
                        )).is_none() &&
                        (
                            (xao_litget_verify(
                                vec![
                                    sym("get"),
                                    vec![
                                        sym("map"),
                                        vec![sym("quote"), sym(":a")],
                                        1,
                                        vec![sym("quote"), sym(":b")],
                                        vec![sym("car"), sym("y")]
                                    ],
                                    vec![sym("quote"), sym(":a")]
                                ],
                                1,
                                HashMap::new(),
                                HashMap::new(),
                                None
                            )).is_none() &&
                            (
                                (xao_litget_verify(
                                    vec![
                                        sym("quote"),
                                        vec![sym("get"), vec![sym("map"), vec![sym("quote"), sym(":a")], 1], vec![sym("quote"), sym(":a")]]
                                    ],
                                    vec![sym("quote"), 1],
                                    HashMap::new(),
                                    HashMap::new(),
                                    None
                                )).is_none() &&
                                (
                                    (xao_litget_verify(
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("get"), sym("car")]],
                                            vec![sym("get"), vec![sym("map"), vec![sym("quote"), sym(":a")], 1], vec![sym("quote"), sym(":a")]]
                                        ],
                                        vec![sym("let"), vec![vec![sym("get"), sym("car")]], 1],
                                        HashMap::new(),
                                        HashMap::new(),
                                        None
                                    )).is_none() &&
                                    (xao_litget_verify(vec![sym("g"), 1, 2], vec![sym("g"), 1], HashMap::new(), HashMap::new(), None)).is_none()
                                )
                            )
                        )
                    )
                )
            } else {
                None
            }
        } else {
            None
        },
        "independent re-check of every literal-get rewrite"
    )
}

/// Adversarial-review regressions (T15-VLO red team): binder scoping of the literal-get law (a rebound i64 name, a
/// `bind` producer, lambda type annotations), a module-qualified `:where` header shadowing builtins, and taint through
/// nested associated types, module-scoped record aliases and generic structs holding records.
// local
// !caps: (!io !fs-ro !try)
fn xao_st_t15_review(laws: Val) -> bool {
    xao_all_pass(
        xao_st_t15_chk("t15-review-litget-binder-scope", concat("(def boom ((x i64)) -> i64 (let ((x \"nf\")) (get (map ':a (fx+ x 1) ':b 42) ':b)))\n", "(def f () (bind (a b) (values (get (map ':k a ':m 1) ':m) 2) (+ a b)))\n", "(def g () (lambda ((x i64)) (get (map ':a i64 ':b 2) ':b)))\n", xao_st_t15_sib()), vec![
            "(get (map ':a (fx+ x 1) ':b 42) ':b)",
            "(values (get (map ':k a ':m 1) ':m) 2)",
            "(get (map ':a i64 ':b 2) ':b)",
            "(def sib ((x i64)) -> i64 7)"
        ], None, 1, laws),
        xao_st_t15_chk("t15-review-qualified-where-shadow", concat("(module M (export Seq seq-len) (trait (Seq c) (seq-len ((xs c)) -> i64)) (impl (Seq str) (def seq-len ((xs str)) -> i64 (len xs))))\n", "(def (get c :where (M/Seq c)) ((m any) (k any)) -> i64 99)\n(def (fx+ c :where (M/Seq c)) ((a i64) (b i64)) -> i64 777)\n", "(def f () -> i64 (get (map ':a 1 ':b 2) ':b))\n(def g () -> i64 (fx+ 1 2))\n"), vec!["(def f nil -> i64 (get (map ':a 1 ':b 2) ':b))", "(def g nil -> i64 (fx+ 1 2))"], None, 0, laws),
        xao_st_t15_check("t15-review-taint-nested-assoc-scoped-alias-generic-struct", concat("(trait (Seq c) (:type Elem) (seq-head ((xs c)) -> (? Elem)))\n", "(impl (Seq str) (:type Elem num) (def seq-head ((xs str)) -> (? num) 1.5))\n", "(def (f c :where (Seq c)) ((xs c) (d (? (Elem c)))) -> any (- (+ d 1) 1))\n", "(def (g c :where (Seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))\n", "(module M (export Cfg) (type Inner num) (type Cfg (record (:n Inner))))\n(type Outer (record (:c M/Cfg)))\n", "(def h ((o Outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))\n", "(struct (Box a) (r (record (:v a))))\n(def k ((b (Box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))\n", "(def u2 (x) (- (+ x 1) 1))\n"), vec![
            "(def (f c :where (seq c)) ((xs c) (d (? (elem c)))) -> any (- (+ d 1) 1))",
            "(def (g c :where (seq c)) ((xs c)) -> any (- (+ (seq-head xs) 1) 1))",
            "(def h ((o outer)) -> any (- (+ (get (get o ':c) ':n) 1) 1))",
            "(def k ((b (box num))) -> any (- (+ (get (box-r b) ':v) 1) 1))",
            "(def u2 (x) x)"
        ], None, 1, 0, xao_st_t15_claws(laws), None, true)
    )
}

/// Wave-T15 gate for alien-opt: acceptance, rejection, taint safety and literal-get totality/mode safety.
// !caps: (!io !fs-ro !try)
pub fn xao_st_test_t15(laws: Val) -> bool {
    xao_all_pass(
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
}

