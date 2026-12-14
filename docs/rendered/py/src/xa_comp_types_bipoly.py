# [Alien pure view (python) | 123 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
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

# Polymorphic type inference and checking for built-in length, list, pair, and map primitives (`vec-len`, `len`,
# `list`, `cons`, `car`/`cdr`/`cadr`/`cddr`, `nth`/`elt`, `reverse`, `append`, `make-map`/`map-*`); returns `nil` if unhandled.
def xa_gtyp_eval_bi_poly(hn, argc, args_orig, arg_vals, state, dyn):
    return al_or(
        xa_gtyp_eval_bi_poly_vec(hn, argc, arg_vals, state, dyn),
        lambda: al_or(
            xa_gtyp_eval_bi_poly_actor(hn, argc, arg_vals, state, dyn),
            lambda: al_or(
                xa_gtyp_eval_bi_poly_cons(hn, argc, args_orig, arg_vals, state, dyn),
                lambda: al_or(
                    xa_gtyp_read_neg_chk(hn, head(arg_vals), state, xa_gtyp_eval_bi_poly_cxr(hn, argc, arg_vals, state, dyn)),
                    lambda: al_or(
                        xa_gtyp_read_neg_chk(hn, head(arg_vals), state, xa_gtyp_eval_bi_poly_caar(hn, argc, arg_vals, state, dyn)),
                        lambda: al_or(
                            xa_gtyp_read_neg_chk(hn, (nth(1, arg_vals) if al_equal(hn, "nth") else head(arg_vals)), state, xa_gtyp_eval_bi_poly_seq(hn, argc, args_orig, arg_vals, state, dyn)),
                            lambda: xa_gtyp_eval_bi_poly_map(hn, argc, args_orig, arg_vals, state, dyn)
                        )
                    )
                )
            )
        )
    )

# `eval-bi-poly` answer `res` of a read (`car`/`cdr`/`cadr`/`cddr`, `nth`, `elt`) from the container type `tc`, refused
# when it is `any` while `tc` owes a negative effect obligation (`xa-gtyp-vecref-neg-chk`), as a heterogeneous
# `(list 1 pure-g)` does; nil when the bucket did not handle the call.
# local
def xa_gtyp_read_neg_chk(hn, tc, state, res):
    if (res is None):
        return None
    else:
        return xa_gtyp_vecref_neg_chk(hn, tc, None, state, res)

# `eval-bi-poly` bucket for `vec-len`/`len`: bare-tagged arguments raise, every other shape resolves to `i64`.
# local
def xa_gtyp_eval_bi_poly_vec(hn, argc, arg_vals, state, dyn):
    if (al_equal(hn, "vec-len") and al_equal(argc, 1)):
        t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
        if (pairp(t0) and al_equal(head(t0), "?")):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-len expected non-nullable vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        elif al_truthy(xa_gtyp_is_pvec_type_p(t0)):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-len expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        elif (al_truthy(xa_gtyp_no_len_p(t0)) or
            (al_truthy(xa_gtyp_or_p(t0)) and al_truthy(xa_gtyp_or_non_vec_p(nth(1, t0))))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-len expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        elif (al_truthy(xa_gtyp_vec_tp_p(t0)) or
            (stringp(xa_gtyp_tp_ref_kind(t0)) and al_truthy(xa_typ_is_struct_p(xa_gtyp_tp_ref_kind(t0)))) or
            al_equal(t0, "__err__") or
            (pairp(t0) and
                al_equal(head(t0), "g") and
                (not al_truthy(xa_str_in(nth(1, t0), "list", "pair", "map", "pvec", "future", "pid"))))):
            return cons("i64", dyn)
        elif (pairp(t0) and al_equal(head(t0), "tp")):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, ["vec"], state, dyn)
            return cons("i64", dyn1)
        elif (al_truthy(xa_gtyp_nonvec_known_p(t0)) and al_truthy(xa_gtyp_gen_ctx_p(state))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to vec-len expected vec, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        else:
            return cons("i64", dyn)
    elif (al_equal(hn, "len") and al_equal(argc, 1)):
        t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
        if (al_truthy(xa_gtyp_no_len_p(t0)) or
            (al_truthy(xa_gtyp_or_p(t0)) and al_truthy(xa_gtyp_or_non_len_p(nth(1, t0)))) or
            (al_truthy(xa_gtyp_nolen_known_p(t0)) and al_truthy(xa_gtyp_gen_ctx_p(state)))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to len expected str, vec, map, slice, or list, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        else:
            return cons("i64", dyn)
    else:
        return None

# `eval-bi-poly` bucket for concurrency ops (`force`, `send`, `monitor`): verifies `(future T)` / `(pid M)` shapes
# and feeds unknown destinations through unification variables so later calls narrow them.
# local
def xa_gtyp_eval_bi_poly_actor(hn, argc, arg_vals, state, dyn):
    if (al_equal(hn, "force") and al_equal(argc, 1)):
        t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
        if ((t0 is None) or al_equal(t0, "__err__") or al_equal(t0, "future")):
            return cons(None, dyn)
        elif al_equal(xa_gtyp_tp_ref_kind(t0), "future"):
            return xa_gtyp_vecref_neg_chk(
                hn,
                t0,
                None,
                state,
                cons((xa_gtyp_tp_elem(t0, "#v") if al_truthy(state[10]) else None), dyn)
            )
        elif (pairp(t0) and
            al_equal(head(t0), "g") and
            al_equal(nth(1, t0), "future") and
            al_equal(xa_list_len(nth(2, t0)), 1)):
            return cons(xa_gtyp_resolve_eval(head(nth(2, t0)), head(dyn), None), dyn)
        elif (pairp(t0) and al_equal(head(t0), "uv")):
            gid = tail(dyn)
            uv = ["uv", gid]
            dyn1 = cons(head(dyn), (gid + 1))
            dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [["g", "future", [uv]]], state, dyn1)
            return cons(xa_gtyp_resolve_eval(uv, head(dyn2), None), dyn2)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to force expected future, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
    elif (al_equal(hn, "send") and al_equal(argc, 2)):
        t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if ((t0 is None) or al_equal(t0, "__err__") or al_equal(t0, "pid")):
            return cons(None, dyn)
        elif (pairp(t0) and al_equal(head(t0), "uv")):
            gid = tail(dyn)
            uv = ["uv", gid]
            __th_1 = cons(head(dyn), (gid + 1))
            __th_2 = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals)], [["g", "pid", [uv]]], state, __th_1)
            __th_3 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], [uv], state, __th_2)
            return cons(None, __th_3)
        elif (pairp(t0) and
            al_equal(head(t0), "g") and
            al_equal(nth(1, t0), "pid") and
            al_equal(xa_list_len(nth(2, t0)), 1)):
            return cons(None, xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], [head(nth(2, t0))], state, dyn))
        elif (al_truthy(xa_gtyp_or_p(t0)) and al_truthy(xa_gtyp_all_pid_p(nth(1, t0)))):
            return cons(None, xa_gtyp_send_or_msg(nth(1, t0), nth(1, arg_vals), state, dyn))
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to send expected pid, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
    elif (al_equal(hn, "monitor") and al_equal(argc, 1)):
        t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
        if ((t0 is None) or al_equal(t0, "__err__") or al_equal(t0, "pid")):
            return cons(None, dyn)
        elif (pairp(t0) and al_equal(head(t0), "uv")):
            return cons(None, dyn)
        elif (pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "pid")):
            return cons(None, dyn)
        elif (al_truthy(xa_gtyp_or_p(t0)) and al_truthy(xa_gtyp_all_pid_p(nth(1, t0)))):
            return cons(None, dyn)
        else:
            raise RuntimeError(("Type error in " + (state[0] + (": argument to monitor expected pid, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
    else:
        return None

# `eval-bi-poly` bucket for `list`/`cons`: builds a closed union for a `list`, specializes `cons` into `(list E)`
# when the tail is a known list (filling bottom slots), otherwise forms `(pair A B)`.
# local
def xa_gtyp_eval_bi_poly_cons(hn, argc, args_orig, arg_vals, state, dyn):
    if al_equal(hn, "list"):
        if (arg_vals is None):
            return cons("nil", dyn)
        else:
            jr = xa_gtyp_join_list(arg_vals, dyn, state[10])
            jt = head(jr)
            dyn1 = tail(jr)
            if al_equal(jt, "__het__"):
                sub1 = head(dyn1)
                hl = xa_gtyp_mk_het_list(arg_vals, sub1)
                if (al_truthy(state[10]) and
                    (xa_nth_safe(2, hl) is None) and
                    al_truthy(xa_gtyp_any_fn_p(arg_vals, sub1)) and
                    (xa_gtyp_any_tp_p(arg_vals, sub1) is None)):
                    return cons(["g", "list", [xa_gtyp_mk_or(xa_gtyp_resolve_list(arg_vals, sub1, None))]], dyn1)
                else:
                    return cons(hl, dyn1)
            elif al_equal(jt, "__err__"):
                gid = tail(dyn1)
                return cons(["g", "list", [["uv", gid]]], cons(head(dyn1), (gid + 1)))
            elif (jt is None):
                return cons("list", dyn1)
            else:
                return cons(["g", "list", [jt]], dyn1)
    elif (al_equal(hn, "cons") and al_equal(argc, 2)):
        return xa_gtyp_eval_bi_cons_arm(args_orig, arg_vals, state, dyn)
    else:
        return None

# `cons` arm helper: keeps the `(list E)` shape when consing onto a known list (filling `E`'s bottoms from the head,
# and strict-joining typed pids when compatible), and otherwise synthesizes `(pair A B)`.
# local
def xa_gtyp_eval_bi_cons_arm(args_orig, arg_vals, state, dyn):
    ta0 = xa_gtyp_deref_raw(nth(0, arg_vals), head(dyn))
    ta = xa_gtyp_strip_vec_tp(ta0)
    tb = xa_gtyp_deref_raw(nth(1, arg_vals), head(dyn))
    if (al_truthy(xa_gtyp_lit_nil_p(nth(1, args_orig))) or al_equal(tb, "nil")):
        if ((ta is None) or al_equal(ta, "__err__")):
            return cons("pair", dyn)
        else:
            return cons(["g", "pair", [ta, "nil"]], dyn)
    elif (pairp(tb) and
        al_equal(head(tb), "g") and
        al_equal(nth(1, tb), "list") and
        al_equal(xa_list_len(nth(2, tb)), 1)):
        eb = xa_gtyp_deref(head(nth(2, tb)), head(dyn))
        sp = state[10]
        if al_truthy(xa_gtyp_ja_wash_p(ta, head(nth(2, tb)), head(dyn))):
            return cons(["g", "pair", [ta, tb]], dyn)
        elif (al_truthy(sp) and
            (al_truthy(xa_gtyp_type_has_typed_pid_p(ta, head(dyn))) or
                al_truthy(xa_gtyp_type_has_typed_pid_p(eb, head(dyn)))) and
            al_truthy(head(xa_gtyp_compat_one(ta0, xa_gtyp_bot_exp(ta, head(nth(2, tb)), head(dyn)), dyn)))):
            jr = xa_gtyp_join_list([ta, eb], dyn, True)
            if ((head(jr) is None) or al_equal(head(jr), "__het__")):
                return cons(["g", "pair", [ta, tb]], dyn)
            else:
                return cons(["g", "list", [head(jr)]], tail(jr))
        else:
            ur = xa_gtyp_compat_one(ta0, xa_gtyp_bot_exp(ta, head(nth(2, tb)), head(dyn)), dyn)
            if al_truthy(head(ur)):
                dyn1 = tail(ur)
                rt = xa_gtyp_resolve_eval(tb, head(dyn1), None)
                return cons(
                    (
                        ["g", "list", [xa_gtyp_bot_keep(ta, head(nth(2, rt)), head(dyn1))]]
                        if al_truthy(xa_gtyp_lit_bot_p(rt))
                        else rt
                    ),
                    dyn1
                )
            else:
                return cons(["g", "pair", [ta, tb]], dyn)
    else:
        return cons(["g", "pair", [ta, tb]], dyn)

# `eval-bi-poly` bucket for `car`/`cdr`/`cadr`/`cddr`: shared pair/list projection semantics with `opt`-aware wrap
# and gen-ctx strict-type errors for statically non-pair arguments.
# local
def xa_gtyp_eval_bi_poly_cxr(hn, argc, arg_vals, state, dyn):
    if (al_equal(hn, "car") and al_equal(argc, 1)):
        subst = head(dyn)
        t0 = xa_gtyp_deref(head(arg_vals), subst)
        uw = xa_gtyp_unwrap_opt_loop(t0, subst, None)
        base = head(uw)
        optp = tail(uw)
        if (al_equal(base, "nil") or al_equal(xa_gtyp_tp_ref_kind(base), "nil")):
            return cons("nil", dyn)
        elif al_equal(xa_gtyp_tp_ref_kind(base), "pair"):
            return cons(
                (xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#0"), optp, subst) if al_truthy(state[10]) else None),
                dyn
            )
        elif (pairp(base) and
            al_equal(head(base), "g") and
            al_equal(nth(1, base), "pair") and
            al_equal(xa_list_len(nth(2, base)), 2)):
            return cons(xa_gtyp_opt_res(nth(0, nth(2, base)), optp, subst), dyn)
        elif (pairp(base) and
            al_equal(head(base), "g") and
            al_equal(nth(1, base), "list") and
            al_equal(xa_list_len(nth(2, base)), 1)):
            return cons(xa_gtyp_opt_res(nth(0, nth(2, base)), optp, subst), dyn)
        elif (pairp(base) and al_equal(head(base), "h") and al_equal(nth(1, base), "list")):
            return xa_gtyp_hlist_car_res(base, optp, state, dyn)
        elif (al_truthy(xa_gtyp_non_pair_p(base)) and
            ((not (xa_sb_has_p(" ?has_gen", state[3]) is None)) or
                (not (xa_sb_get_val(state[0], state[2]) is None)) or
                (not (xa_sb_get_val((" ?gfn:" + state[0]), state[3]) is None)))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to car expected pair/list, got " + xa_gtyp_fmt_eval(t0, subst, None)))))
        else:
            return cons(None, dyn)
    elif (al_equal(hn, "cdr") and al_equal(argc, 1)):
        subst = head(dyn)
        t0 = xa_gtyp_deref(head(arg_vals), subst)
        uw = xa_gtyp_unwrap_opt_loop(t0, subst, None)
        base = head(uw)
        optp = tail(uw)
        if (al_equal(base, "nil") or al_equal(xa_gtyp_tp_ref_kind(base), "nil")):
            return cons("nil", dyn)
        elif al_equal(xa_gtyp_tp_ref_kind(base), "pair"):
            return cons(
                (xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1"), optp, subst) if al_truthy(state[10]) else None),
                dyn
            )
        elif (pairp(base) and
            al_equal(head(base), "g") and
            al_equal(nth(1, base), "pair") and
            al_equal(xa_list_len(nth(2, base)), 2)):
            return cons(xa_gtyp_opt_res(nth(1, nth(2, base)), optp, subst), dyn)
        elif (pairp(base) and
            al_equal(head(base), "g") and
            al_equal(nth(1, base), "list") and
            al_equal(xa_list_len(nth(2, base)), 1)):
            return cons(xa_gtyp_opt_res(base, optp, subst), dyn)
        elif al_truthy(xa_gtyp_hlist_cdr_keep_p(base, state, subst)):
            return cons(xa_gtyp_opt_res(base, optp, subst), dyn)
        elif (al_truthy(xa_gtyp_non_pair_p(base)) and
            ((not (xa_sb_has_p(" ?has_gen", state[3]) is None)) or
                (not (xa_sb_get_val(state[0], state[2]) is None)) or
                (not (xa_sb_get_val((" ?gfn:" + state[0]), state[3]) is None)))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to cdr expected pair/list, got " + xa_gtyp_fmt_eval(t0, subst, None)))))
        else:
            return cons(None, dyn)
    elif (al_equal(hn, "cadr") and al_equal(argc, 1)):
        subst = head(dyn)
        t0 = xa_gtyp_deref(head(arg_vals), subst)
        uw = xa_gtyp_unwrap_opt_loop(t0, subst, None)
        base = head(uw)
        optp = tail(uw)
        if (al_equal(base, "nil") or al_equal(xa_gtyp_tp_ref_kind(base), "nil")):
            return cons("nil", dyn)
        elif al_equal(xa_gtyp_tp_ref_kind(base), "pair"):
            return cons(
                (xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1#0"), optp, subst) if al_truthy(state[10]) else None),
                dyn
            )
        elif (pairp(base) and
            al_equal(head(base), "g") and
            al_equal(nth(1, base), "list") and
            al_equal(xa_list_len(nth(2, base)), 1)):
            return cons(xa_gtyp_opt_res(nth(0, nth(2, base)), optp, subst), dyn)
        elif (pairp(base) and al_equal(head(base), "h") and al_equal(nth(1, base), "list")):
            return xa_gtyp_hlist_car_res(base, optp, state, dyn)
        elif (pairp(base) and
            al_equal(head(base), "g") and
            al_equal(nth(1, base), "pair") and
            al_equal(xa_list_len(nth(2, base)), 2)):
            bw = xa_gtyp_unwrap_opt_loop(nth(1, nth(2, base)), subst, optp)
            tb = head(bw)
            opt2 = tail(bw)
            if (al_equal(tb, "nil") or al_equal(xa_gtyp_tp_ref_kind(tb), "nil")):
                return cons("nil", dyn)
            elif al_equal(xa_gtyp_tp_ref_kind(tb), "pair"):
                return cons(
                    (xa_gtyp_opt_res(xa_gtyp_tp_elem(tb, "#0"), opt2, subst) if al_truthy(state[10]) else None),
                    dyn
                )
            elif (pairp(tb) and
                al_equal(head(tb), "g") and
                al_equal(nth(1, tb), "pair") and
                al_equal(xa_list_len(nth(2, tb)), 2)):
                return cons(xa_gtyp_opt_res(nth(0, nth(2, tb)), opt2, subst), dyn)
            elif (pairp(tb) and
                al_equal(head(tb), "g") and
                al_equal(nth(1, tb), "list") and
                al_equal(xa_list_len(nth(2, tb)), 1)):
                return cons(xa_gtyp_opt_res(nth(0, nth(2, tb)), opt2, subst), dyn)
            elif (al_truthy(xa_gtyp_non_pair_p(tb)) and
                ((not (xa_sb_has_p(" ?has_gen", state[3]) is None)) or
                    (not (xa_sb_get_val(state[0], state[2]) is None)) or
                    (not (xa_sb_get_val((" ?gfn:" + state[0]), state[3]) is None)))):
                raise RuntimeError(("Type error in " + (state[0] + (": argument to cadr expected pair/list, got " + xa_gtyp_fmt_eval(t0, subst, None)))))
            else:
                return cons(None, dyn)
        elif (al_truthy(xa_gtyp_non_pair_p(base)) and
            ((not (xa_sb_has_p(" ?has_gen", state[3]) is None)) or
                (not (xa_sb_get_val(state[0], state[2]) is None)) or
                (not (xa_sb_get_val((" ?gfn:" + state[0]), state[3]) is None)))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to cadr expected pair/list, got " + xa_gtyp_fmt_eval(t0, subst, None)))))
        else:
            return cons(None, dyn)
    elif (al_equal(hn, "cddr") and al_equal(argc, 1)):
        subst = head(dyn)
        t0 = xa_gtyp_deref(head(arg_vals), subst)
        uw = xa_gtyp_unwrap_opt_loop(t0, subst, None)
        base = head(uw)
        optp = tail(uw)
        if (al_equal(base, "nil") or al_equal(xa_gtyp_tp_ref_kind(base), "nil")):
            return cons("nil", dyn)
        elif al_equal(xa_gtyp_tp_ref_kind(base), "pair"):
            return cons(
                (xa_gtyp_opt_res(xa_gtyp_tp_elem(base, "#1#1"), optp, subst) if al_truthy(state[10]) else None),
                dyn
            )
        elif (pairp(base) and
            al_equal(head(base), "g") and
            al_equal(nth(1, base), "list") and
            al_equal(xa_list_len(nth(2, base)), 1)):
            return cons(xa_gtyp_opt_res(base, optp, subst), dyn)
        elif al_truthy(xa_gtyp_hlist_cdr_keep_p(base, state, subst)):
            return cons(xa_gtyp_opt_res(base, optp, subst), dyn)
        elif (pairp(base) and
            al_equal(head(base), "g") and
            al_equal(nth(1, base), "pair") and
            al_equal(xa_list_len(nth(2, base)), 2)):
            bw = xa_gtyp_unwrap_opt_loop(nth(1, nth(2, base)), subst, optp)
            tb = head(bw)
            opt2 = tail(bw)
            if (al_equal(tb, "nil") or al_equal(xa_gtyp_tp_ref_kind(tb), "nil")):
                return cons("nil", dyn)
            elif al_equal(xa_gtyp_tp_ref_kind(tb), "pair"):
                return cons(
                    (xa_gtyp_opt_res(xa_gtyp_tp_elem(tb, "#1"), opt2, subst) if al_truthy(state[10]) else None),
                    dyn
                )
            elif (pairp(tb) and
                al_equal(head(tb), "g") and
                al_equal(nth(1, tb), "pair") and
                al_equal(xa_list_len(nth(2, tb)), 2)):
                return cons(xa_gtyp_opt_res(nth(1, nth(2, tb)), opt2, subst), dyn)
            elif (pairp(tb) and
                al_equal(head(tb), "g") and
                al_equal(nth(1, tb), "list") and
                al_equal(xa_list_len(nth(2, tb)), 1)):
                return cons(xa_gtyp_opt_res(tb, opt2, subst), dyn)
            elif (al_truthy(xa_gtyp_non_pair_p(tb)) and
                ((not (xa_sb_has_p(" ?has_gen", state[3]) is None)) or
                    (not (xa_sb_get_val(state[0], state[2]) is None)) or
                    (not (xa_sb_get_val((" ?gfn:" + state[0]), state[3]) is None)))):
                raise RuntimeError(("Type error in " + (state[0] + (": argument to cddr expected pair/list, got " + xa_gtyp_fmt_eval(t0, subst, None)))))
            else:
                return cons(None, dyn)
        elif (al_truthy(xa_gtyp_non_pair_p(base)) and
            ((not (xa_sb_has_p(" ?has_gen", state[3]) is None)) or
                (not (xa_sb_get_val(state[0], state[2]) is None)) or
                (not (xa_sb_get_val((" ?gfn:" + state[0]), state[3]) is None)))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to cddr expected pair/list, got " + xa_gtyp_fmt_eval(t0, subst, None)))))
        else:
            return cons(None, dyn)
    else:
        return None

# `eval-bi-poly` bucket for `caar`/`cdar` and rigid-tp `assoc`/`member`: preserves opaque derived element types
# under `--strict-types` so narrowed rigid pair/list parameters never erase to `any`.
# local
def xa_gtyp_eval_bi_poly_caar(hn, argc, arg_vals, state, dyn):
    if ((al_equal(hn, "caar") or al_equal(hn, "cdar")) and al_equal(argc, 1)):
        subst = head(dyn)
        t0 = xa_gtyp_deref(head(arg_vals), subst)
        uw = xa_gtyp_unwrap_opt_loop(t0, subst, None)
        base = head(uw)
        optp = tail(uw)
        is_caar = al_equal(hn, "caar")
        if (al_equal(base, "nil") or al_equal(xa_gtyp_tp_ref_kind(base), "nil")):
            return cons("nil", dyn)
        elif al_equal(xa_gtyp_tp_ref_kind(base), "pair"):
            return cons(
                (
                    xa_gtyp_opt_res(xa_gtyp_tp_elem(base, ("#0#0" if al_truthy(is_caar) else "#0#1")), optp, subst)
                    if al_truthy(state[10])
                    else None
                ),
                dyn
            )
        elif (pairp(base) and
            al_equal(head(base), "g") and
            ((al_equal(nth(1, base), "list") and al_equal(xa_list_len(nth(2, base)), 1)) or
                (al_equal(nth(1, base), "pair") and al_equal(xa_list_len(nth(2, base)), 2)))):
            aw = xa_gtyp_unwrap_opt_loop(nth(0, nth(2, base)), subst, optp)
            ta = head(aw)
            opt2 = tail(aw)
            if (al_equal(ta, "nil") or al_equal(xa_gtyp_tp_ref_kind(ta), "nil")):
                return cons("nil", dyn)
            elif al_equal(xa_gtyp_tp_ref_kind(ta), "pair"):
                return cons(
                    (
                        xa_gtyp_opt_res(xa_gtyp_tp_elem(ta, ("#0" if al_truthy(is_caar) else "#1")), opt2, subst)
                        if al_truthy(state[10])
                        else None
                    ),
                    dyn
                )
            elif (pairp(ta) and
                al_equal(head(ta), "g") and
                al_equal(nth(1, ta), "pair") and
                al_equal(xa_list_len(nth(2, ta)), 2)):
                return cons(xa_gtyp_opt_res(nth((0 if al_truthy(is_caar) else 1), nth(2, ta)), opt2, subst), dyn)
            elif (pairp(ta) and
                al_equal(head(ta), "g") and
                al_equal(nth(1, ta), "list") and
                al_equal(xa_list_len(nth(2, ta)), 1)):
                return cons(xa_gtyp_opt_res((nth(0, nth(2, ta)) if al_truthy(is_caar) else ta), opt2, subst), dyn)
            elif (al_truthy(xa_gtyp_non_pair_p(ta)) and
                ((not (xa_sb_has_p(" ?has_gen", state[3]) is None)) or
                    (not (xa_sb_get_val(state[0], state[2]) is None)) or
                    (not (xa_sb_get_val((" ?gfn:" + state[0]), state[3]) is None)))):
                raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected nested pair/list, got " + xa_gtyp_fmt_eval(t0, subst, None)))))))
            else:
                return cons(None, dyn)
        elif (al_truthy(xa_gtyp_non_pair_p(base)) and
            ((not (xa_sb_has_p(" ?has_gen", state[3]) is None)) or
                (not (xa_sb_get_val(state[0], state[2]) is None)) or
                (not (xa_sb_get_val((" ?gfn:" + state[0]), state[3]) is None)))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected pair/list, got " + xa_gtyp_fmt_eval(t0, subst, None)))))))
        else:
            return cons(None, dyn)
    elif ((al_equal(hn, "assoc") or al_equal(hn, "member")) and al_equal(argc, 2)):
        return xa_gtyp_eval_assoc_member(hn, xa_gtyp_deref(nth(1, arg_vals), head(dyn)), state, dyn)
    else:
        return None

# `eval-bi-poly` bucket for sequence ops (`nth`, `elt`, `reverse`, `append`): carries indexed element types, tuples
# delegate to `vecref`, and reverse keeps the full list shape.
# local
def xa_gtyp_eval_bi_poly_seq(hn, argc, args_orig, arg_vals, state, dyn):
    if (al_equal(hn, "nth") and al_equal(argc, 2)):
        t1 = xa_gtyp_deref(nth(1, arg_vals), head(dyn))
        if (pairp(t1) and
            al_equal(head(t1), "g") and
            al_equal(nth(1, t1), "list") and
            al_equal(xa_list_len(nth(2, t1)), 1)):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals)], ["i64"], state, dyn)
            return cons(xa_gtyp_resolve_eval(head(nth(2, t1)), head(dyn1), None), dyn1)
        elif (pairp(t1) and
            al_equal(head(t1), "g") and
            al_equal(nth(1, t1), "pair") and
            al_equal(xa_list_len(nth(2, t1)), 2)):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals)], ["i64"], state, dyn)
            return xa_gtyp_pair_nth(head(args_orig), t1, state, dyn1)
        elif (al_equal(t1, "nil") or al_equal(xa_gtyp_tp_ref_kind(t1), "nil")):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals)], ["i64"], state, dyn)
            return cons("nil", dyn1)
        elif (pairp(t1) and al_equal(head(t1), "h") and al_equal(nth(1, t1), "list")):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(0, arg_vals)], ["i64"], state, dyn)
            return xa_gtyp_hlist_elem(xa_nth_safe(2, t1), state, dyn1)
        else:
            gid = tail(dyn)
            uv = ["uv", gid]
            dyn1 = cons(head(dyn), (gid + 1))
            dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, ["i64", ["g", "list", [uv]]], state, dyn1)
            rt = xa_gtyp_resolve_eval(uv, head(dyn2), None)
            return cons(xa_gtyp_own_uv_or_nil(rt, gid), dyn2)
    elif (al_equal(hn, "elt") and al_equal(argc, 2)):
        t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if (pairp(t0) and
            al_equal(head(t0), "g") and
            al_equal(xa_list_len(nth(2, t0)), 1) and
            (al_equal(nth(1, t0), "list") or al_equal(nth(1, t0), "vec"))):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            return cons(xa_gtyp_resolve_eval(head(nth(2, t0)), head(dyn1), None), dyn1)
        elif (pairp(t0) and
            al_equal(head(t0), "g") and
            al_equal(nth(1, t0), "pair") and
            al_equal(xa_list_len(nth(2, t0)), 2)):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            return xa_gtyp_pair_nth(nth(1, args_orig), t0, state, dyn1)
        elif (pairp(t0) and
            al_equal(head(t0), "h") and
            (al_equal(nth(1, t0), "list") or al_equal(nth(1, t0), "vec"))):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            idx = nth(1, args_orig)
            lits = xa_nth_safe(2, t0)
            if (al_equal(nth(1, t0), "vec") and pairp(lits) and numberp(idx) and (not f64p(idx))):
                n = xa_list_len(lits)
                ridx = ((n + idx) if (idx < 0) else idx)
                if ((ridx >= 0) and (ridx < n)):
                    return cons(xa_gtyp_resolve_eval(nth(ridx, lits), head(dyn1), None), dyn1)
                else:
                    return xa_gtyp_vecref_het_dyn(lits, state, dyn1)
            elif al_equal(nth(1, t0), "list"):
                return xa_gtyp_hlist_elem(lits, state, dyn1)
            else:
                return xa_gtyp_vecref_het_dyn(lits, state, dyn1)
        elif (al_equal(t0, "str") or al_equal(xa_gtyp_tp_ref_kind(t0), "str")):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            return cons("str", dyn1)
        elif al_equal(xa_gtyp_tp_ref_kind(t0), "nil"):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            return cons("nil", dyn1)
        elif al_truthy(xa_str_in(xa_gtyp_tp_ref_kind(t0), "vec", "pair")):
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            return cons((xa_gtyp_tp_elem(t0, "#e") if al_truthy(state[10]) else None), dyn1)
        elif ((pairp(t0) and al_equal(head(t0), "g") and al_equal(nth(1, t0), "tuple")) or
            al_truthy(xa_gtyp_nom_struct_or_adt_p(t0))):
            return xa_gtyp_eval_vecref("at", args_orig, arg_vals, cons(None, None), state, dyn)
        elif (pairp(t0) and al_equal(head(t0), "?")):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to elt expected non-nullable sequence, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        elif (al_truthy(xa_gtyp_is_pvec_type_p(t0)) or
            al_equal(t0, "map") or
            (al_truthy(xa_gtyp_scalar_str_p(t0)) and
                (not al_equal(t0, "str")) and
                (not al_equal(t0, "nil"))) or
            (pairp(t0) and al_equal(head(t0), "fn")) or
            (pairp(t0) and
                al_equal(head(t0), "tp") and
                (not al_truthy(xa_str_in(xa_gtyp_tp_ref_kind(t0), "vec", "str", "pair", "nil")))) or
            (al_truthy(xa_gtyp_or_p(t0)) and al_truthy(xa_gtyp_or_non_idx_p(nth(1, t0)))) or
            (pairp(t0) and
                (al_equal(head(t0), "g") or al_equal(head(t0), "m")) and
                (al_equal(nth(1, t0), "map") or al_equal(nth(1, t0), "future")))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to elt expected sequence, got " + xa_gtyp_fmt_eval(t0, head(dyn), None)))))
        else:
            dyn1 = xa_gtyp_chk_arg_pairs(hn, [nth(1, arg_vals)], ["i64"], state, dyn)
            return cons(None, dyn1)
    elif (al_equal(hn, "reverse") and al_equal(argc, 1)):
        t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
        if (al_equal(t0, "nil") or al_equal(xa_gtyp_tp_ref_kind(t0), "nil")):
            return cons("nil", dyn)
        elif al_equal(xa_gtyp_tp_ref_kind(t0), "pair"):
            return cons(xa_gtyp_tp_derived(t0, "#rev", "pair"), dyn)
        elif (pairp(t0) and
            al_equal(head(t0), "g") and
            al_equal(nth(1, t0), "list") and
            al_equal(xa_list_len(nth(2, t0)), 1)):
            return cons(t0, dyn)
        elif (pairp(t0) and
            al_equal(head(t0), "g") and
            al_equal(nth(1, t0), "pair") and
            al_equal(xa_list_len(nth(2, t0)), 2)):
            return xa_gtyp_reverse_pair(t0, state, dyn)
        elif (pairp(t0) and al_equal(head(t0), "h") and al_equal(nth(1, t0), "list")):
            return cons(t0, dyn)
        else:
            return cons(None, dyn)
    elif al_equal(hn, "append"):
        _ok = xa_gtyp_chk_append_args(arg_vals, state, head(dyn))
        return xa_gtyp_eval_append(arg_vals, dyn, state[10])
    else:
        return None

# `eval-bi-poly` bucket for `map` ops (make-map/map, map-put, map-get/get, map-has/has, map-del/del, map-keys,
# map-merge, map-from-pairs): generic unification with k/v uvars seeded on unknown destinations.
# local
def xa_gtyp_eval_bi_poly_map(hn, argc, args_orig, arg_vals, state, dyn):
    if ((al_equal(hn, "make-map") or al_equal(hn, "map")) and al_equal(argc, 0)):
        gid = tail(dyn)
        return cons(["m", "map", [["uv", gid], ["uv", (gid + 1)]]], cons(head(dyn), (gid + 2)))
    elif (al_equal(hn, "map-put") and al_equal(argc, 3)):
        tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if ((tm is None) or al_equal(tm, "map")):
            return xa_gtyp_upd_keep_neg(hn, tail(arg_vals), cons("map", dyn), state)
        elif al_equal(xa_gtyp_tp_ref_kind(tm), "map"):
            return xa_gtyp_upd_keep_neg(hn, tail(arg_vals), cons(xa_gtyp_tp_derived(tm, "#p", "map"), dyn), state)
        elif (pairp(tm) and
            al_equal(head(tm), "m") and
            al_equal(nth(1, tm), "map") and
            al_equal(xa_list_len(nth(2, tm)), 2)):
            return xa_gtyp_put_inferred_map_chk(hn, nth(2, tm), nth(1, arg_vals), nth(2, arg_vals), state, dyn)
        else:
            gid = tail(dyn)
            uk = ["uv", gid]
            uv = ["uv", (gid + 1)]
            mexp = ["g", "map", [uk, uv]]
            dyn1 = cons(head(dyn), (gid + 2))
            dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [mexp, uk, uv], state, dyn1)
            return cons(xa_gtyp_resolve_eval(mexp, head(dyn2), None), dyn2)
    elif ((al_equal(hn, "map-get") or al_equal(hn, "get")) and al_equal(argc, 2)):
        tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if al_equal(xa_gtyp_tp_ref_kind(tm), "map"):
            return xa_gtyp_vecref_neg_chk(
                hn,
                tm,
                None,
                state,
                cons((xa_gtyp_tp_elem(tm, "#v") if al_truthy(state[10]) else None), dyn)
            )
        elif (pairp(tm) and
            al_equal(head(tm), "m") and
            al_equal(nth(1, tm), "map") and
            al_equal(xa_list_len(nth(2, tm)), 2)):
            mk0 = xa_gtyp_deref(nth(0, nth(2, tm)), head(dyn))
            ek = (None if al_equal(mk0, "__het__") else mk0)
            dyn1 = xa_gtyp_chk_arg_pairs(hn, tail(arg_vals), [ek], state, dyn)
            return cons(xa_gtyp_get_claim_val(nth(1, nth(2, tm)), head(dyn1)), dyn1)
        else:
            gid = tail(dyn)
            uk = ["uv", gid]
            uv = ["uv", (gid + 1)]
            mexp = ["g", "map", [uk, uv]]
            dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [mexp, uk], state, cons(head(dyn), (gid + 2)))
            return cons(xa_gtyp_get_claim_val(uv, head(dyn1)), dyn1)
    elif ((al_equal(hn, "map-has") or al_equal(hn, "has")) and al_equal(argc, 2)):
        tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if al_equal(xa_gtyp_tp_ref_kind(tm), "map"):
            return cons("bool", dyn)
        elif (pairp(tm) and
            al_equal(head(tm), "m") and
            al_equal(nth(1, tm), "map") and
            al_equal(xa_list_len(nth(2, tm)), 2)):
            mk0 = xa_gtyp_deref(nth(0, nth(2, tm)), head(dyn))
            ek = (None if al_equal(mk0, "__het__") else mk0)
            return cons("bool", xa_gtyp_chk_arg_pairs(hn, tail(arg_vals), [ek], state, dyn))
        else:
            gid = tail(dyn)
            uk = ["uv", gid]
            uv = ["uv", (gid + 1)]
            mexp = ["g", "map", [uk, uv]]
            __th_1 = cons(head(dyn), (gid + 2))
            __th_2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [mexp, uk], state, __th_1)
            return cons("bool", __th_2)
    elif ((al_equal(hn, "map-del") or al_equal(hn, "del")) and al_equal(argc, 2)):
        tm = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
        if ((tm is None) or al_equal(tm, "map")):
            return cons("map", dyn)
        elif al_equal(xa_gtyp_tp_ref_kind(tm), "map"):
            return cons(xa_gtyp_tp_derived(tm, "#d", "map"), dyn)
        elif (pairp(tm) and
            al_equal(head(tm), "m") and
            al_equal(nth(1, tm), "map") and
            al_equal(xa_list_len(nth(2, tm)), 2)):
            mk0 = xa_gtyp_deref(nth(0, nth(2, tm)), head(dyn))
            ek = (None if al_equal(mk0, "__het__") else mk0)
            dyn1 = xa_gtyp_chk_arg_pairs(hn, tail(arg_vals), [ek], state, dyn)
            return cons(xa_gtyp_resolve_eval(tm, head(dyn1), None), dyn1)
        else:
            gid = tail(dyn)
            uk = ["uv", gid]
            uv = ["uv", (gid + 1)]
            mexp = ["g", "map", [uk, uv]]
            dyn1 = cons(head(dyn), (gid + 2))
            dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [mexp, uk], state, dyn1)
            return cons(xa_gtyp_resolve_eval(mexp, head(dyn2), None), dyn2)
    elif (al_equal(hn, "map-keys") and al_equal(argc, 1)):
        gid = tail(dyn)
        uk = ["uv", gid]
        uv = ["uv", (gid + 1)]
        mexp = ["g", "map", [uk, uv]]
        dyn1 = cons(head(dyn), (gid + 2))
        dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [mexp], state, dyn1)
        rk = xa_gtyp_resolve_eval(uk, head(dyn2), None)
        if ((xa_gtyp_own_uv_or_nil(rk, gid) is None) or al_equal(rk, "__het__")):
            _n = xa_gtyp_vecref_neg_chk(hn, xa_gtyp_deref(head(arg_vals), head(dyn)), None, state, cons(None, dyn2))
            return cons("list", dyn2)
        else:
            return cons(["g", "list", [rk]], dyn2)
    elif (al_equal(hn, "map-merge") and al_equal(argc, 2)):
        return xa_gtyp_eval_bi_poly_map_merge(hn, arg_vals, state, dyn)
    elif (al_equal(hn, "map-from-pairs") and al_equal(argc, 1)):
        t0 = xa_gtyp_deref(head(arg_vals), head(dyn))
        if (pairp(t0) and
            al_equal(head(t0), "h") and
            al_equal(nth(1, t0), "list") and
            al_truthy(state[10]) and
            pairp(xa_nth_safe(2, t0))):
            hr = xa_gtyp_map_from_pairs_hlist(xa_nth_safe(2, t0), state, dyn)
            if (not (hr is None)):
                return xa_gtyp_upd_keep_neg(hn, arg_vals, hr, state)
            else:
                gid = tail(dyn)
                pexp = ["g", "list", [["g", "pair", [["uv", gid], ["uv", (gid + 1)]]]]]
                dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [pexp], state, cons(head(dyn), (gid + 2)))
                return xa_gtyp_upd_keep_neg(hn, arg_vals, cons("map", dyn2), state)
        elif ((t0 is None) or
            al_equal(t0, "__err__") or
            al_equal(t0, "list") or
            (pairp(t0) and al_equal(head(t0), "h") and al_equal(nth(1, t0), "list"))):
            return xa_gtyp_upd_keep_neg(hn, arg_vals, cons("map", dyn), state)
        else:
            gid = tail(dyn)
            uk = ["uv", gid]
            uv = ["uv", (gid + 1)]
            pexp = ["g", "list", [["g", "pair", [uk, uv]]]]
            dyn1 = cons(head(dyn), (gid + 2))
            dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [pexp], state, dyn1)
            rk = xa_gtyp_resolve_eval(uk, head(dyn2), None)
            rv = xa_gtyp_resolve_eval(uv, head(dyn2), None)
            if ((xa_gtyp_own_uv_or_nil(rk, gid) is None) or (xa_gtyp_own_uv_or_nil(rv, (gid + 1)) is None)):
                return xa_gtyp_upd_keep_neg(hn, arg_vals, cons("map", dyn2), state)
            else:
                return cons(["g", "map", [rk, rv]], dyn2)
    else:
        return None

# `map-merge` arm of `xa-gtyp-eval-bi-poly-map`: preserves refined rigid-map provenance and strict-mode typed-pid
# protocols across merged maps.
# local
def xa_gtyp_eval_bi_poly_map_merge(hn, arg_vals, state, dyn):
    t0 = xa_gtyp_deref(nth(0, arg_vals), head(dyn))
    t1 = xa_gtyp_deref(nth(1, arg_vals), head(dyn))
    if (al_equal(t0, "__err__") or al_equal(t1, "__err__")):
        return cons("__err__", dyn)
    elif (al_equal(xa_gtyp_tp_ref_kind(t0), "map") or al_equal(xa_gtyp_tp_ref_kind(t1), "map")):
        gid = tail(dyn)
        m0 = ["g", "map", [["uv", gid], ["uv", (gid + 1)]]]
        m1 = ["g", "map", [["uv", (gid + 2)], ["uv", (gid + 3)]]]
        dyn1 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [m0, m1], state, cons(head(dyn), (gid + 4)))
        base = (t0 if al_equal(xa_gtyp_tp_ref_kind(t0), "map") else t1)
        return xa_gtyp_upd_keep_neg(hn, [t0, t1], cons(xa_gtyp_tp_derived(base, "#m", "map"), dyn1), state)
    elif ((t0 is None) or al_equal(t0, "map") or (t1 is None) or al_equal(t1, "map")):
        gid = tail(dyn)
        m0 = ["g", "map", [["uv", gid], ["uv", (gid + 1)]]]
        m1 = ["g", "map", [["uv", (gid + 2)], ["uv", (gid + 3)]]]
        return xa_gtyp_upd_keep_neg(
            hn,
            [t0, t1],
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            cons("map", __th_2)
                    )(xa_gtyp_chk_arg_pairs(hn, arg_vals, [m0, m1], state, __th_1))
            )(cons(head(dyn), (gid + 4))),
            state
        )
    elif (pairp(t0) and
        al_equal(head(t0), "m") and
        al_equal(nth(1, t0), "map") and
        pairp(t1) and
        al_equal(head(t1), "m") and
        al_equal(nth(1, t1), "map")):
        return xa_gtyp_merge_inferred_maps(hn, nth(2, t0), nth(2, t1), state, dyn)
    else:
        gid = tail(dyn)
        uk = ["uv", gid]
        uv = ["uv", (gid + 1)]
        mexp = ["g", "map", [uk, uv]]
        dyn1 = cons(head(dyn), (gid + 2))
        dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, [mexp, mexp], state, dyn1)
        rm = xa_gtyp_resolve_eval(mexp, head(dyn2), None)
        return xa_gtyp_strict_pid_merge2(nth(0, arg_vals), nth(1, arg_vals), rm, dyn2, state[10])

# Normalizes a list of gradual base types into generic-unifier base terms.
def xa_gtyp_norm_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_gtyp_norm_list(tail(xs), cons(xa_gtyp_norm_base(head(xs)), acc))

# Replaces the slot at index `k` with gradual `(list any)` when the rest parameter carries no annotation.
def xa_rest_fix_loop(ts, k, i, acc):
    if (ts is None):
        return reverse(acc)
    elif (al_equal(i, k) and (head(ts) is None)):
        return xa_rest_fix_loop(tail(ts), k, (i + 1), cons(["g", "list", [None]], acc))
    else:
        return xa_rest_fix_loop(tail(ts), k, (i + 1), cons(head(ts), acc))

# Types an unannotated `&rest xs` binder as gradual `(list any)` inside the function body, using the
# rest index recorded at scan time (the compiled parameter list no longer carries the `&rest` marker).
def xa_rest_fix_ptypes(fname, st0, ptypes):
    rhit = (xa_sb_get((" ?rest:" + fname), st0) if al_truthy(xa_rest_any_p(st0)) else None)
    if (rhit is None):
        return ptypes
    else:
        return xa_rest_fix_loop(ptypes, tail(rhit), 0, None)

# Continuation step of `xa-gtyp-fresh-uvs-eval` rebuilding instantiated `"g"`, `"m"`, `"h"`, `"values"`, `"?"`, `"fn"`, and `"u"` terms.
def xa_gtyp_fresh_uvs_cont(val, tmap, uvmap, kstk, gid):
    if (kstk is None):
        return [val, uvmap, gid]
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(3, fr))
            todo = nth(4, fr)
            if (todo is None):
                return xa_gtyp_fresh_uvs_cont([nth(1, fr), nth(2, fr), reverse(ndone)], tmap, uvmap, rem, gid)
            else:
                return xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons([0, nth(1, fr), nth(2, fr), ndone, tail(todo)], rem), gid)
        elif al_equal(kind, 1):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_fresh_uvs_eval(nth(3, fr), tmap, uvmap, cons([2, reverse(ndone), nth(4, fr)], rem), gid)
            else:
                return xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons([1, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), gid)
        elif al_equal(kind, 2):
            return xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), tmap, uvmap, rem, gid)
        elif al_equal(kind, 3):
            return xa_gtyp_fresh_uvs_eval(nth(1, fr), tmap, uvmap, cons([4, val], rem), gid)
        elif al_equal(kind, 4):
            return xa_gtyp_fresh_uvs_cont(["u", nth(1, fr), val], tmap, uvmap, rem, gid)
        elif al_equal(kind, 5):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            expl = nth(3, fr)
            if (todo is None):
                return xa_gtyp_fresh_uvs_cont((["values", reverse(ndone), True] if al_truthy(expl) else ["values", reverse(ndone)]), tmap, uvmap, rem, gid)
            else:
                return xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons([5, ndone, tail(todo), expl], rem), gid)
        elif al_equal(kind, 9):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            inf = nth(3, fr)
            if (todo is None):
                return xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), tmap, uvmap, rem, gid)
            else:
                return xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons([9, ndone, tail(todo), inf], rem), gid)
        elif al_equal(kind, 10):
            return xa_gtyp_fresh_uvs_cont((
                (["g", "vec", [val]] if al_equal(nth(1, fr), "vec") else nth(1, fr))
                if (nth(2, fr) is None)
                else xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            ), tmap, uvmap, rem, gid)
        elif al_equal(kind, 11):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_ja(reverse(ndone)), tmap, uvmap, rem, gid)
            else:
                return xa_gtyp_fresh_uvs_eval(head(todo), tmap, uvmap, cons([11, ndone, tail(todo)], rem), gid)
        else:
            return xa_gtyp_fresh_uvs_cont(xa_gtyp_mk_opt(val), tmap, uvmap, rem, gid)

# Refreshes skolem `"tp"` parameters and `"uv"` variables in an inferred generic/function/nullable/values/union type at each call site.
def xa_gtyp_fresh_uvs_eval(tp, tmap, uvmap, kstk, gid):
    if (pairp(tp) and al_equal(head(tp), "tp") and (not (tmap is None))):
        th = (xa_gtyp_lr_get(nth(1, tp), tmap) if stringp(nth(1, tp)) else None)
        return xa_gtyp_fresh_uvs_cont((tp if (th is None) else tail(th)), tmap, uvmap, kstk, gid)
    elif (pairp(tp) and al_equal(head(tp), "uv")):
        uk = str(nth(1, tp))
        uh = xa_avl_get(uk, uvmap)
        if (not (uh is None)):
            return xa_gtyp_fresh_uvs_cont(tail(uh), tmap, uvmap, kstk, gid)
        else:
            nv = ["uv", gid]
            return xa_gtyp_fresh_uvs_cont(nv, tmap, xa_avl_put(uk, nv, uvmap), kstk, (gid + 1))
    elif (pairp(tp) and (al_equal(head(tp), "g") or al_equal(head(tp), "m")) and pairp(nth(2, tp))):
        args = nth(2, tp)
        return xa_gtyp_fresh_uvs_eval(head(args), tmap, uvmap, cons([0, head(tp), nth(1, tp), None, tail(args)], kstk), gid)
    elif (pairp(tp) and al_equal(head(tp), "values") and pairp(nth(1, tp))):
        ts = nth(1, tp)
        return xa_gtyp_fresh_uvs_eval(head(ts), tmap, uvmap, cons([5, None, tail(ts), xa_nth_safe(2, tp)], kstk), gid)
    elif al_truthy(xa_gtyp_or_p(tp)):
        ms = nth(1, tp)
        return xa_gtyp_fresh_uvs_eval(head(ms), tmap, uvmap, cons([9, None, tail(ms), xa_nth_safe(2, tp)], kstk), gid)
    elif (al_truthy(xa_gtyp_ja_p(tp)) and pairp(nth(1, tp))):
        ms = nth(1, tp)
        return xa_gtyp_fresh_uvs_eval(head(ms), tmap, uvmap, cons([11, None, tail(ms)], kstk), gid)
    elif (pairp(tp) and al_equal(head(tp), "?")):
        return xa_gtyp_fresh_uvs_eval(nth(1, tp), tmap, uvmap, cons([6], kstk), gid)
    elif (pairp(tp) and al_equal(head(tp), "fn")):
        fps = nth(1, tp)
        fret = nth(2, tp)
        feff = xa_gtyp_fn_eff(tp)
        if (fps is None):
            return xa_gtyp_fresh_uvs_eval(fret, tmap, uvmap, cons([2, None, feff], kstk), gid)
        else:
            return xa_gtyp_fresh_uvs_eval(head(fps), tmap, uvmap, cons([1, None, tail(fps), fret, feff], kstk), gid)
    elif (pairp(tp) and al_equal(head(tp), "u")):
        return xa_gtyp_fresh_uvs_eval(nth(1, tp), tmap, uvmap, cons([3, nth(2, tp)], kstk), gid)
    elif al_truthy(xa_gtyp_vn_p(tp)):
        lr = xa_vecn_fresh_len(nth(3, tp), tmap, uvmap, gid)
        return xa_gtyp_fresh_uvs_eval(nth(2, tp), tmap, nth(1, lr), cons([10, nth(1, tp), nth(0, lr), xa_nth_safe(4, tp)], kstk), nth(2, lr))
    else:
        return xa_gtyp_fresh_uvs_cont(tp, tmap, uvmap, kstk, gid)

# Continuation step of `xa-gtyp-inst-poly-eval` rebuilding instantiated let-polymorphic terms.
def xa_gtyp_inst_poly_cont(val, min_gid, uvmap, kstk, gid):
    if (kstk is None):
        return [val, uvmap, gid]
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            ndone = cons(val, nth(3, fr))
            todo = nth(4, fr)
            if (todo is None):
                return xa_gtyp_inst_poly_cont([nth(1, fr), nth(2, fr), reverse(ndone)], min_gid, uvmap, rem, gid)
            else:
                return xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons([0, nth(1, fr), nth(2, fr), ndone, tail(todo)], rem), gid)
        elif al_equal(kind, 1):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_inst_poly_eval(nth(3, fr), min_gid, uvmap, cons([2, reverse(ndone), nth(4, fr)], rem), gid)
            else:
                return xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons([1, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem), gid)
        elif al_equal(kind, 2):
            return xa_gtyp_inst_poly_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), min_gid, uvmap, rem, gid)
        elif al_equal(kind, 3):
            return xa_gtyp_inst_poly_eval(nth(1, fr), min_gid, uvmap, cons([4, val], rem), gid)
        elif al_equal(kind, 4):
            return xa_gtyp_inst_poly_cont(["u", nth(1, fr), val], min_gid, uvmap, rem, gid)
        elif al_equal(kind, 5):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            expl = nth(3, fr)
            if (todo is None):
                return xa_gtyp_inst_poly_cont((["values", reverse(ndone), True] if al_truthy(expl) else ["values", reverse(ndone)]), min_gid, uvmap, rem, gid)
            else:
                return xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons([5, ndone, tail(todo), expl], rem), gid)
        elif al_equal(kind, 9):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            inf = nth(3, fr)
            if (todo is None):
                return xa_gtyp_inst_poly_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), min_gid, uvmap, rem, gid)
            else:
                return xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons([9, ndone, tail(todo), inf], rem), gid)
        elif al_equal(kind, 10):
            return xa_gtyp_inst_poly_cont((
                (["g", "vec", [val]] if al_equal(nth(1, fr), "vec") else nth(1, fr))
                if (nth(2, fr) is None)
                else xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr))
            ), min_gid, uvmap, rem, gid)
        elif al_equal(kind, 11):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_inst_poly_cont(xa_gtyp_mk_ja(reverse(ndone)), min_gid, uvmap, rem, gid)
            else:
                return xa_gtyp_inst_poly_eval(head(todo), min_gid, uvmap, cons([11, ndone, tail(todo)], rem), gid)
        else:
            return xa_gtyp_inst_poly_cont(xa_gtyp_mk_opt(val), min_gid, uvmap, rem, gid)

# Instantiates only lambda-local unification variables (`uid >= min_gid`) of a let-bound polymorphic function type.
def xa_gtyp_inst_poly_eval(tp, min_gid, uvmap, kstk, gid):
    if (pairp(tp) and al_equal(head(tp), "uv") and (nth(1, tp) >= min_gid)):
        uk = str(nth(1, tp))
        uh = xa_avl_get(uk, uvmap)
        if (not (uh is None)):
            return xa_gtyp_inst_poly_cont(tail(uh), min_gid, uvmap, kstk, gid)
        else:
            nv = ["uv", gid]
            return xa_gtyp_inst_poly_cont(nv, min_gid, xa_avl_put(uk, nv, uvmap), kstk, (gid + 1))
    elif (pairp(tp) and (al_equal(head(tp), "g") or al_equal(head(tp), "m")) and pairp(nth(2, tp))):
        args = nth(2, tp)
        return xa_gtyp_inst_poly_eval(head(args), min_gid, uvmap, cons([0, head(tp), nth(1, tp), None, tail(args)], kstk), gid)
    elif (pairp(tp) and al_equal(head(tp), "values") and pairp(nth(1, tp))):
        ts = nth(1, tp)
        return xa_gtyp_inst_poly_eval(head(ts), min_gid, uvmap, cons([5, None, tail(ts), xa_nth_safe(2, tp)], kstk), gid)
    elif al_truthy(xa_gtyp_or_p(tp)):
        ms = nth(1, tp)
        return xa_gtyp_inst_poly_eval(head(ms), min_gid, uvmap, cons([9, None, tail(ms), xa_nth_safe(2, tp)], kstk), gid)
    elif (al_truthy(xa_gtyp_ja_p(tp)) and pairp(nth(1, tp))):
        ms = nth(1, tp)
        return xa_gtyp_inst_poly_eval(head(ms), min_gid, uvmap, cons([11, None, tail(ms)], kstk), gid)
    elif (pairp(tp) and al_equal(head(tp), "?")):
        return xa_gtyp_inst_poly_eval(nth(1, tp), min_gid, uvmap, cons([6], kstk), gid)
    elif (pairp(tp) and al_equal(head(tp), "fn")):
        fps = nth(1, tp)
        fret = nth(2, tp)
        feff = xa_gtyp_fn_eff(tp)
        if (fps is None):
            return xa_gtyp_inst_poly_eval(fret, min_gid, uvmap, cons([2, None, feff], kstk), gid)
        else:
            return xa_gtyp_inst_poly_eval(head(fps), min_gid, uvmap, cons([1, None, tail(fps), fret, feff], kstk), gid)
    elif (pairp(tp) and al_equal(head(tp), "u")):
        return xa_gtyp_inst_poly_eval(nth(1, tp), min_gid, uvmap, cons([3, nth(2, tp)], kstk), gid)
    elif al_truthy(xa_gtyp_vn_p(tp)):
        lr = xa_vlu_inst_poly_len(nth(3, tp), min_gid, uvmap, gid)
        return xa_gtyp_inst_poly_eval(nth(2, tp), min_gid, nth(1, lr), cons([10, nth(1, tp), nth(0, lr), xa_nth_safe(4, tp)], kstk), nth(2, lr))
    else:
        return xa_gtyp_inst_poly_cont(tp, min_gid, uvmap, kstk, gid)

# Checks whether any type term in `stk` contains an unbound unification variable with `uid >= min_gid`.
def xa_gtyp_has_uv_ge_p(stk, min_gid, subst):
    if (stk is None):
        return None
    else:
        t0 = xa_gtyp_deref_raw(head(stk), subst)
        rem = tail(stk)
        if (pairp(t0) and al_equal(head(t0), "uv")):
            if (nth(1, t0) >= min_gid):
                return True
            else:
                return xa_gtyp_has_uv_ge_p(rem, min_gid, subst)
        elif (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m"))):
            return xa_gtyp_has_uv_ge_p(xa_rev_prepend(nth(2, t0), rem), min_gid, subst)
        elif (pairp(t0) and al_equal(head(t0), "values")):
            return xa_gtyp_has_uv_ge_p(xa_rev_prepend(nth(1, t0), rem), min_gid, subst)
        elif al_truthy(xa_gtyp_or_p(t0)):
            return xa_gtyp_has_uv_ge_p(xa_rev_prepend(nth(1, t0), rem), min_gid, subst)
        elif (al_truthy(xa_gtyp_ja_p(t0)) and pairp(nth(1, t0))):
            return xa_gtyp_has_uv_ge_p(xa_rev_prepend(nth(1, t0), rem), min_gid, subst)
        elif (pairp(t0) and al_equal(head(t0), "?")):
            return xa_gtyp_has_uv_ge_p(cons(nth(1, t0), rem), min_gid, subst)
        elif (pairp(t0) and al_equal(head(t0), "fn")):
            return xa_gtyp_has_uv_ge_p(cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), min_gid, subst)
        elif (pairp(t0) and al_equal(head(t0), "u")):
            return xa_gtyp_has_uv_ge_p(cons(nth(1, t0), cons(nth(2, t0), rem)), min_gid, subst)
        elif al_truthy(xa_gtyp_vn_p(t0)):
            if al_truthy(xa_vlu_len_has_uv_ge_p(nth(3, t0), min_gid, subst)):
                return True
            else:
                return xa_gtyp_has_uv_ge_p(cons(nth(2, t0), rem), min_gid, subst)
        else:
            return xa_gtyp_has_uv_ge_p(rem, min_gid, subst)

# Tests whether the current function being checked has no declared parameter or return type annotations
# and `--strict-types` is not active (gradual untyped legacy mode).
def xa_gtyp_curfn_untyped_p(state):
    fn = state[0]
    return (
        (
            xa_gtyp_rawsig_untyped_p(xa_gtyp_raw_signature(fn, state))
            if (not al_equal(fn, "<top>"))
            else None
        )
        if (state[10] is None)
        else None
    )

# Widens one inferred (non-explicit) `"nil"`, `("?" T 'inf)`, or single-arg container carrying it.
def xa_gtyp_widen_inf_opt_one(t0):
    if al_equal(t0, "nil"):
        return None
    elif (pairp(t0) and al_equal(head(t0), "?") and (not (xa_nth_safe(2, t0) is None))):
        return None
    elif (pairp(t0) and
        al_equal(head(t0), "g") and
        (al_equal(nth(1, t0), "list") or al_equal(nth(1, t0), "vec")) and
        pairp(nth(2, t0)) and
        al_truthy((
            lambda e0:
                (pairp(e0) and (al_equal(head(e0), "?") and al_bool((not (xa_nth_safe(2, e0) is None)))))
        )(head(nth(2, t0))))):
        return nth(1, t0)
    else:
        return t0

# Maps `xa-gtyp-widen-inf-opt-one` across every slot of an inferred `("values" ts)` list.
def xa_gtyp_widen_inf_opt_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_gtyp_widen_inf_opt_list(tail(xs), cons(xa_gtyp_widen_inf_opt_one(head(xs)), acc))

# Widens inferred (non-explicit) `"nil"`, `("?" T 'inf)`, single-arg containers carrying it, and
# unannotated `("values" ts)` slots for unannotated gradual defs.
def xa_gtyp_widen_inf_opt(t0):
    if (pairp(t0) and al_equal(head(t0), "values") and (xa_nth_safe(2, t0) is None)):
        return ["values", xa_gtyp_widen_inf_opt_list(nth(1, t0), None)]
    else:
        return xa_gtyp_widen_inf_opt_one(t0)

# Generalizes an unmutated `let`/`let*`-bound `("fn" ...)` carrying local UVs (`uid >= bgid`) into `("poly" bgid fn)`,
# widening inferred (not explicit) `("?" T 'inf)` bindings only in unannotated `let`s of completely untyped gradual defs.
def xa_gtyp_bind_val_type(vn, val, bgid, mset, subst, state):
    if (al_equal(val, "__err__") or (not (xa_sb_has_p(vn, mset) is None))):
        return None
    else:
        rval = xa_gtyp_resolve_eval(val, subst, None)
        if (pairp(rval) and
            al_equal(head(rval), "fn") and
            al_truthy(xa_gtyp_has_uv_ge_p([rval], bgid, subst))):
            refs = (None if (subst is None) else subst.get(" ?efftp-refs"))
            prefs = (None if (refs is None) else xa_gtyp_eff_refs_ge(refs, bgid, subst, None))
            if (prefs is None):
                return ["poly", bgid, rval]
            else:
                return ["poly", bgid, rval, prefs]
        elif al_truthy(xa_gtyp_curfn_untyped_p(state)):
            return xa_gtyp_widen_inf_opt(rval)
        else:
            return rval

# Instantiates a `("poly" min_gid tp)` local binding on use, or returns a monomorphic binding unchanged.
def xa_gtyp_env_lookup_inst(tp, dyn):
    if (pairp(tp) and al_equal(head(tp), "poly")):
        ir = xa_gtyp_inst_poly_eval(nth(2, tp), nth(1, tp), None, None, tail(dyn))
        prefs = xa_nth_safe(3, tp)
        s0 = head(dyn)
        s1 = (
            s0
            if (prefs is None)
            else xa_avl_put(
                " ?efftp-refs",
                xa_gtyp_eff_remap_refs(prefs, nth(1, ir), s0, (None if (s0 is None) else s0.get(" ?efftp-refs"))),
                s0
            )
        )
        return cons(nth(0, ir), cons(s1, nth(2, ir)))
    else:
        return cons(tp, dyn)

# Reports whether any type in `xs` derefs to a concrete/rigid type (neither `nil` nor an unbound `"uv"`).
def xa_gtyp_any_concrete_p(xs, subst):
    if (xs is None):
        return None
    else:
        d = xa_gtyp_deref(head(xs), subst)
        if ((not (d is None)) and (not (pairp(d) and al_equal(head(d), "uv")))):
            return True
        else:
            return xa_gtyp_any_concrete_p(tail(xs), subst)

# Reports whether a function type `("fn" fps fret)` carries at least one concrete/rigid parameter or return type.
def xa_gtyp_fn_has_concrete_p(ft, subst):
    return (
        (
            xa_gtyp_any_concrete_p(cons(nth(2, ft), nth(1, ft)), subst)
            if al_equal(head(ft), "fn")
            else None
        )
        if pairp(ft)
        else None
    )

# Checks whether an `ft2` gradual signature `(ptypes . rtype)` has all-0 (completely unannotated) types.
def xa_gtyp_fhit_untyped_p(fhit):
    if (fhit is None):
        return True
    else:
        return (xa_gtyp_all_zero_p(head(fhit)) if al_equal(tail(fhit), 0) else None)

# Predicate returning `t` when every element in a normalized parameter type list is `0` (`any`).
def xa_gtyp_all_zero_p(xs):
    if (xs is None):
        return True
    elif (not al_equal(head(xs), 0)):
        return None
    else:
        return xa_gtyp_all_zero_p(tail(xs))

# Builds a list of `n` `nil` (`any`) parameter slots for unannotated fixed-arity user functions.
def xa_gtyp_mk_nils(n: int, acc: list[Any]) -> list[Any]:
    if (n <= 0):
        return acc
    else:
        return xa_gtyp_mk_nils((n - 1), cons(None, acc))

# Generic return type of builtin `hn` at arity `argc`, preserving multi-value builtins like `ffi-f64-dot-norm-ptr`.
def xa_gtyp_bi_ret_type(hn, argc):
    if (al_equal(argc, 3) and al_equal(hn, "ffi-f64-dot-norm-ptr")):
        return ["values", ["f64", "f64"], True]
    elif (al_equal(argc, 2) and al_equal(hn, "mod")):
        return "int"
    else:
        return xa_gtyp_norm_base(xa_typ_builtin_ret(hn, argc))

# Collects expected normalized parameter types for a fixed-arity builtin used as a first-class value.
def xa_gtyp_bi_arg_types(bi, arity, idx, acc):
    if (idx >= arity):
        return reverse(acc)
    else:
        return xa_gtyp_bi_arg_types(bi, arity, (idx + 1), cons(xa_gtyp_norm_base(xa_typ_builtin_arg_type(bi, arity, idx)), acc))

# Extracts the primary (first) value type when a multi-value `("values" ts ...)` appears in a single-value position.
def xa_gtyp_primary_type(val, subst):
    d = xa_gtyp_deref(val, subst)
    if (pairp(d) and al_equal(head(d), "values")):
        if pairp(nth(1, d)):
            return head(nth(1, d))
        else:
            return "nil"
    else:
        return val

# Fast predicate testing whether any argument type in `xs` resolves to a multi-value `("values" ...)` tuple.
def xa_gtyp_primary_list_need_p(xs, subst):
    if (xs is None):
        return None
    else:
        x = head(xs)
        if (pairp(x) and
            al_truthy((lambda d: (pairp(d) and al_equal(head(d), "values")))(xa_gtyp_deref(x, subst)))):
            return True
        else:
            return xa_gtyp_primary_list_need_p(tail(xs), subst)

# Applies `xa-gtyp-primary-type` to every element of a call-argument type list, reusing `xs` when none is `"values"`.
def xa_gtyp_primary_list(xs, subst, acc):
    if ((acc is None) and (xa_gtyp_primary_list_need_p(xs, subst) is None)):
        return xs
    else:
        return xa_gtyp_primary_list_loop(xs, subst, acc)

# Rebuilding loop for `xa-gtyp-primary-list` when at least one element resolves to `"values"`.
def xa_gtyp_primary_list_loop(xs, subst, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_gtyp_primary_list_loop(tail(xs), subst, cons(xa_gtyp_primary_type(head(xs), subst), acc))

# Looks up a module or external `.xao2` function's computed capability effect `("eff" mask efdecl)` from ` ?xfglobs` (` ?xf`/` ?xc`) and ` ?fneffdecl:` in `st0`.
def xa_gtyp_fn_cap_eff(nm, st0):
    if (st0 is None):
        return None
    else:
        globs = xa_sb_get_val(" ?xfglobs", st0)
        hit = (None if (globs is None) else xa_sb_get((" ?xf " + string_downcase(nm)), globs))
        efdecl = (
            xa_sb_get_val((" ?fneffdecl:" + nm), st0)
            if al_truthy(xa_sb_has_p(" ?has_fneffdecl", st0))
            else None
        )
        if (not (hit is None)):
            return ["eff", tail(hit), efdecl]
        else:
            xhit = (None if (globs is None) else xa_fncap_ext_lookup(nm, globs))
            if (not (xhit is None)):
                return ["eff", tail(xhit), efdecl]
            elif (not (efdecl is None)):
                return ["eff", 0, efdecl]
            else:
                return None

# Replaces rigid effect variable names belonging to `fneff` with named `("euv" ev)` placeholders at a polymorphic call site.
def xa_gtyp_inst_eff_vars(evs, fneff, acc):
    if (evs is None):
        return reverse(acc)
    else:
        ev = head(evs)
        return xa_gtyp_inst_eff_vars(tail(evs), fneff, cons((["euv", ev] if (stringp(ev) and al_truthy(xa_str_in_list_p(ev, fneff))) else ev), acc))

# Checks whether any rigid effect variable name in `evs` belongs to `fneff`.
def xa_gtyp_evars_any_in_p(evs, fneff):
    if (evs is None):
        return None
    elif (stringp(head(evs)) and al_truthy(xa_str_in_list_p(head(evs), fneff))):
        return True
    else:
        return xa_gtyp_evars_any_in_p(tail(evs), fneff)

# Substitutes each rigid effect variable in `evs` using `emap`. A variable bound to an UNKNOWN effect stands for
# `!dyn` (bit 256): always for `'ndyn` (an argument of unknown type met it where nothing but this checker
# accounts for it, such as the nominal `!e` of `(Router !e)`) and, for a nominal effect argument of a TYPE
# (`nomty`), for `'dyn` too, so an unknown effect never reads back as a definite one a later `(Router !pure)`
# could claim. An unbound variable (no argument mentions it, or the argument was the `nil` literal) and any
# other `'dyn` binding (whose callable the capability pass's typed-effect argument checks account for)
# contribute nothing; when nothing else remains (`open`) the result is `nil`, the unconstrained effect.
def xa_gtyp_subst_eff_vars_loop(evs, fneff, emap, mask, outevs, nomty, open):
    if (evs is None):
        if (al_truthy(open) and al_equal(mask, 0) and (outevs is None)):
            return None
        else:
            return ["eff", mask, outevs]
    else:
        ev = head(evs)
        if (stringp(ev) and al_truthy(xa_str_in_list_p(ev, fneff))):
            hit = xa_avl_get(ev, emap)
            hv = (None if (hit is None) else tail(hit))
            if (al_eq(hv, sym("ndyn")) or (al_truthy(nomty) and al_eq(hv, sym("dyn")))):
                return xa_gtyp_subst_eff_vars_loop(tail(evs), fneff, emap, (mask | 256), outevs, nomty, open)
            elif ((hv is None) or al_eq(hv, sym("dyn"))):
                return xa_gtyp_subst_eff_vars_loop(tail(evs), fneff, emap, mask, outevs, nomty, True)
            else:
                return xa_gtyp_subst_eff_vars_loop(tail(evs), fneff, emap, (mask | nth(1, hv)), xa_fncap_union_caps(nth(2, hv), outevs), nomty, open)
        else:
            return xa_gtyp_subst_eff_vars_loop(tail(evs), fneff, emap, mask, (outevs if (stringp(ev) and al_truthy(xa_str_in_list_p(ev, outevs))) else cons(ev, outevs)), nomty, open)

# Drops the effect variables of `fneff` from `evs`, keeping every other entry in order.
def xa_gtyp_evars_minus(evs, fneff, acc):
    if (evs is None):
        return reverse(acc)
    elif (stringp(head(evs)) and al_truthy(xa_str_in_list_p(head(evs), fneff))):
        return xa_gtyp_evars_minus(tail(evs), fneff, acc)
    else:
        return xa_gtyp_evars_minus(tail(evs), fneff, cons(head(evs), acc))

# Rewrites one `("eff" mask evars)` record under `mode`: `'inst` (call-site placeholders), `'erase` (a
# first-class reference, which no call instantiates), `'subst` (a call's charge via `emap`) or `'substt` (an
# instantiated TYPE via `emap`). `nomp` marks a nominal effect argument (`!e` of `(Router !e)`) rather than a
# function type's effect slot: erasing one, or substituting a `'dyn` binding into one, yields `!dyn` instead of
# the unconstrained `nil`, which would let the value pass for `(Router !pure)` and charge nothing.
def xa_gtyp_eff_subst_one(ef, fneff, emap, mode, nomp):
    if ((ef is None) or (fneff is None)):
        return ef
    elif al_eq(mode, sym("inst")):
        return ["eff", nth(1, ef), xa_gtyp_inst_eff_vars(nth(2, ef), fneff, None)]
    elif al_eq(mode, sym("erase")):
        if (xa_gtyp_evars_any_in_p(nth(2, ef), fneff) is None):
            return ef
        elif al_truthy(nomp):
            return ["eff", (nth(1, ef) | 256), xa_gtyp_evars_minus(nth(2, ef), fneff, None)]
        else:
            return None
    else:
        if al_truthy(xa_gtyp_evars_any_in_p(nth(2, ef), fneff)):
            return xa_gtyp_subst_eff_vars_loop(nth(2, ef), fneff, emap, nth(1, ef), None, (al_eq(mode, sym("substt")) if al_truthy(nomp) else None), None)
        else:
            return ef

# Explicit-stack type rewriter instantiating, substituting, or erasing `fneff` effect vars anywhere in `ty`.
def xa_gtyp_rw_eff_eval(ty, fneff, emap, mode, kstk):
    if ((ty is None) or (fneff is None) or (pairp(ty) is None)):
        return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
    else:
        tg = head(ty)
        if al_equal(tg, "fn"):
            ps = nth(1, ty)
            rt = nth(2, ty)
            ef = xa_gtyp_eff_subst_one(xa_gtyp_fn_eff(ty), fneff, emap, mode, None)
            if (ps is None):
                return xa_gtyp_rw_eff_eval(rt, fneff, emap, mode, cons([1, None, ef], kstk))
            else:
                return xa_gtyp_rw_eff_eval(head(ps), fneff, emap, mode, cons([0, None, tail(ps), rt, ef], kstk))
        elif al_equal(tg, "?"):
            return xa_gtyp_rw_eff_eval(nth(1, ty), fneff, emap, mode, cons([2, xa_nth_safe(2, ty)], kstk))
        elif al_equal(tg, "values"):
            ts = nth(1, ty)
            fl = xa_nth_safe(2, ty)
            if (ts is None):
                return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
            else:
                return xa_gtyp_rw_eff_eval(head(ts), fneff, emap, mode, cons([3, None, tail(ts), fl], kstk))
        elif (al_equal(tg, "g") or al_equal(tg, "m")):
            args = nth(2, ty)
            lits = xa_nth_safe(3, ty)
            if (args is None):
                return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
            else:
                return xa_gtyp_rw_eff_eval(head(args), fneff, emap, mode, cons([4, tg, nth(1, ty), None, tail(args), lits], kstk))
        elif al_equal(tg, "or"):
            ms = nth(1, ty)
            if (pairp(ms) is None):
                return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)
            else:
                return xa_gtyp_rw_eff_eval(head(ms), fneff, emap, mode, cons([5, None, tail(ms), xa_nth_safe(2, ty)], kstk))
        elif al_equal(tg, "u"):
            return xa_gtyp_rw_eff_eval(nth(1, ty), fneff, emap, mode, cons([6, nth(2, ty)], kstk))
        elif al_equal(tg, "eff"):
            return xa_gtyp_rw_eff_cont(xa_gtyp_eff_subst_one(ty, fneff, emap, mode, True), fneff, emap, mode, kstk)
        elif al_equal(tg, "vn"):
            return xa_gtyp_rw_eff_eval(nth(2, ty), fneff, emap, mode, cons([8, nth(1, ty), nth(3, ty), xa_nth_safe(4, ty)], kstk))
        else:
            return xa_gtyp_rw_eff_cont(ty, fneff, emap, mode, kstk)

# Continuation step for `xa-gtyp-rw-eff-eval` rebuilding rewritten function, optional, values, unique, union, and container types.
def xa_gtyp_rw_eff_cont(val, fneff, emap, mode, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        k = head(fr)
        if al_equal(k, 0):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                return xa_gtyp_rw_eff_eval(nth(3, fr), fneff, emap, mode, cons([1, reverse(ndone), nth(4, fr)], rem))
            else:
                return xa_gtyp_rw_eff_eval(head(todo), fneff, emap, mode, cons([0, ndone, tail(todo), nth(3, fr), nth(4, fr)], rem))
        elif al_equal(k, 1):
            return xa_gtyp_rw_eff_cont(xa_gtyp_mk_fn(nth(1, fr), val, nth(2, fr)), fneff, emap, mode, rem)
        elif al_equal(k, 2):
            inf = nth(1, fr)
            return xa_gtyp_rw_eff_cont((["?", val] if (inf is None) else ["?", val, inf]), fneff, emap, mode, rem)
        elif al_equal(k, 3):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            if (todo is None):
                fl = nth(3, fr)
                return xa_gtyp_rw_eff_cont((["values", reverse(ndone)] if (fl is None) else ["values", reverse(ndone), fl]), fneff, emap, mode, rem)
            else:
                return xa_gtyp_rw_eff_eval(head(todo), fneff, emap, mode, cons([3, ndone, tail(todo), nth(3, fr)], rem))
        elif al_equal(k, 5):
            ndone = cons(val, nth(1, fr))
            todo = nth(2, fr)
            inf = nth(3, fr)
            if (todo is None):
                return xa_gtyp_rw_eff_cont(xa_gtyp_mk_or_k(reverse(ndone), inf), fneff, emap, mode, rem)
            else:
                return xa_gtyp_rw_eff_eval(head(todo), fneff, emap, mode, cons([5, ndone, tail(todo), inf], rem))
        elif al_equal(k, 6):
            return xa_gtyp_rw_eff_eval(nth(1, fr), fneff, emap, mode, cons([7, val], rem))
        elif al_equal(k, 7):
            return xa_gtyp_rw_eff_cont(["u", nth(1, fr), val], fneff, emap, mode, rem)
        elif al_equal(k, 8):
            return xa_gtyp_rw_eff_cont(xa_gtyp_mk_vn_k(nth(1, fr), val, nth(2, fr), nth(3, fr)), fneff, emap, mode, rem)
        else:
            ndone = cons(val, nth(3, fr))
            todo = nth(4, fr)
            if (todo is None):
                lits = nth(5, fr)
                return xa_gtyp_rw_eff_cont((
                    [nth(1, fr), nth(2, fr), reverse(ndone)]
                    if (lits is None)
                    else [nth(1, fr), nth(2, fr), reverse(ndone), lits]
                ), fneff, emap, mode, rem)
            else:
                return xa_gtyp_rw_eff_eval(head(todo), fneff, emap, mode, cons([4, nth(1, fr), nth(2, fr), ndone, tail(todo), nth(5, fr)], rem))

# Applies `xa-gtyp-rw-eff-eval` to every type in `pts`.
def xa_gtyp_rw_eff_list(pts, fneff, emap, mode, acc):
    if (pts is None):
        return reverse(acc)
    else:
        return xa_gtyp_rw_eff_list(tail(pts), fneff, emap, mode, cons(xa_gtyp_rw_eff_eval(head(pts), fneff, emap, mode, None), acc))

# Merges an actual effect `aef` (or `'dyn` when `nil`) into `emap` for each effect variable in `pevs` belonging to
# `fneff`. A non-nil `invp` marks an INVARIANT occurrence (the effect argument of a nominal type such as `(Sink !e)`),
# where a second, different actual effect is a type error rather than a bitwise union: `(Sink !pure)` and `(Sink !io)`
# are unrelated types, so one `!e` can never stand for both.
def xa_gtyp_bind_eff_evars_k(pevs, aef, fneff, emap, invp):
    if (pevs is None):
        return emap
    else:
        ev = head(pevs)
        if (stringp(ev) and al_truthy(xa_str_in_list_p(ev, fneff))):
            hit = xa_avl_get(ev, emap)
            _ic = xa_gtyp_chk_eff_invariant(ev, hit, aef, invp)
            nval = (sym("ndyn") if ((not (hit is None)) and al_eq(tail(hit), sym("ndyn"))) else (sym("dyn") if (aef is None) else (aef if (hit is None) else (sym("dyn") if al_eq(tail(hit), sym("dyn")) else ["eff", (nth(1, tail(hit)) | nth(1, aef)), xa_fncap_union_caps(nth(2, aef), nth(2, tail(hit)))]))))
            return xa_gtyp_bind_eff_evars_k(tail(pevs), aef, fneff, xa_avl_put(ev, nval, emap), invp)
        else:
            return xa_gtyp_bind_eff_evars_k(tail(pevs), aef, fneff, emap, invp)

# Rejects a second, different effect bound to the same effect variable at an invariant occurrence, comparing
# effect sets order-insensitively and rejecting a definite non-!dyn effect paired with an unknown/dynamic one.
def xa_gtyp_chk_eff_invariant(ev, hit, aef, invp):
    if ((invp is None) or (hit is None) or (aef is None)):
        return True
    elif (al_eq(tail(hit), sym("dyn")) or al_eq(tail(hit), sym("ndyn"))):
        if al_truthy(xa_gtyp_eff_definite_p(aef)):
            raise RuntimeError(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both !dyn and " + xa_gtyp_fmt_eff(aef)))))
        else:
            return True
    elif (xa_gtyp_eff_eq_p(tail(hit), aef) is None):
        raise RuntimeError(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both " + (xa_gtyp_fmt_eff(tail(hit)) + (" and " + xa_gtyp_fmt_eff(aef)))))))
    else:
        return True

# Marks each effect variable of `fneff` in `evs` as `'ndyn` in invariant map `imap`, rejecting a conflict with an
# already-pinned definite non-!dyn invariant effect.
def xa_gtyp_bind_eff_inv_unk(evs, fneff, imap):
    if (evs is None):
        return imap
    else:
        ev = head(evs)
        if (stringp(ev) and al_truthy(xa_str_in_list_p(ev, fneff))):
            hit = xa_avl_get(ev, imap)
            if ((not (hit is None)) and pairp(tail(hit)) and al_truthy(xa_gtyp_eff_definite_p(tail(hit)))):
                raise RuntimeError(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both " + (xa_gtyp_fmt_eff(tail(hit)) + " and !dyn")))))
            else:
                return xa_gtyp_bind_eff_inv_unk(tail(evs), fneff, xa_avl_put(ev, sym("ndyn"), imap))
        else:
            return xa_gtyp_bind_eff_inv_unk(tail(evs), fneff, imap)

# Covariant binding of effect variables, used where a wider effect still accepts a narrower actual one
# (a callback parameter's own `(fn ... !e)` annotation).
def xa_gtyp_bind_eff_evars(pevs, aef, fneff, emap):
    return xa_gtyp_bind_eff_evars_k(pevs, aef, fneff, emap, None)

# Pushes parallel `(param-type . actual-type)` pairs onto a worklist `stk`.
def xa_gtyp_push_type_pairs(ps, as_, stk):
    if ((ps is None) or (as_ is None)):
        return stk
    else:
        return xa_gtyp_push_type_pairs(tail(ps), tail(as_), cons(cons(head(ps), head(as_)), stk))

# Pushes parallel `(list param-type actual-type invp)` items onto the effect-binding worklist `stk`.
def xa_gtyp_push_eff_pairs(ps, as_, invp, stk):
    if ((ps is None) or (as_ is None)):
        return stk
    else:
        return xa_gtyp_push_eff_pairs(tail(ps), tail(as_), invp, cons([head(ps), head(as_), invp], stk))

# Pushes `(list pt at_i invp)` for every actual type in `ats` onto `stk`.
def xa_gtyp_push_eff_one_to_all(pt, ats, invp, stk):
    if (ats is None):
        return stk
    else:
        return xa_gtyp_push_eff_one_to_all(pt, tail(ats), invp, cons([pt, head(ats), invp], stk))

# Pushes `(list pt_i at invp)` for every parameter type in `pts` onto `stk`.
def xa_gtyp_push_eff_all_to_one(pts, at, invp, stk):
    if (pts is None):
        return stk
    else:
        return xa_gtyp_push_eff_all_to_one(tail(pts), at, invp, cons([head(pts), at, invp], stk))

# Tests whether a union member has the same head shape as the actual argument type, so only the member
# that can really be instantiated at this call site contributes effect bindings.
def xa_gtyp_eff_or_shape_p(m, at):
    return (pairp(m) and (pairp(at) and al_equal(head(m), head(at))))

# Pushes the shape-matching members of a closed union onto the effect-binding worklist, carrying `invp`
# so a union-wrapped callback (`(or (fn (i64) i64 !e) i64)`) still binds `!e` from the actual argument.
def xa_gtyp_push_eff_or(ms, at, invp, stk):
    if (ms is None):
        return stk
    elif al_truthy(xa_gtyp_eff_or_shape_p(head(ms), at)):
        return xa_gtyp_push_eff_or(tail(ms), at, invp, cons([head(ms), at, invp], stk))
    else:
        return xa_gtyp_push_eff_or(tail(ms), at, invp, stk)

# Pushes the shape-matching cross product of a union parameter's members and a union ACTUAL's members, so
# `(or (Router !e) i64)` still binds `!e` when the argument is itself the union `(or (Router !io) i64)`.
def xa_gtyp_push_eff_or_ors(ms, ats, invp, stk):
    if (ats is None):
        return stk
    else:
        return xa_gtyp_push_eff_or_ors(ms, tail(ats), invp, xa_gtyp_push_eff_or(ms, head(ats), invp, stk))

# Element terms an actual vector-like type offers to one parameter element position: `(vec T)` and
# `(vec T N)` offer their element, a heterogeneous or tuple term offers each slot, so a cross-tag
# coercion (`(vec (fn ... !e))` from `(vec (fn ... !io) 2)`) never drops the effect binding.
def xa_gtyp_eff_vec_elems(at):
    if (pairp(at) is None):
        return None
    elif al_equal(head(at), "vn"):
        return [nth(2, at)]
    elif (al_equal(head(at), "g") and al_truthy(xa_str_in(nth(1, at), "vec", "tuple", "list", "pvec"))):
        return nth(2, at)
    elif (al_equal(head(at), "h") and al_truthy(xa_str_in(nth(1, at), "vec", "list"))):
        return nth(2, at)
    else:
        return None

# Tests whether a parameter type tag names a sequence container whose single element position accepts
# every slot of a differently tagged actual sequence (`(list T)` from a `(pair A B)`, `(vec T)` from a tuple).
def xa_gtyp_eff_seq_tag_p(nm):
    return xa_str_in(nm, "vec", "list", "pvec", "tuple")

# Marks every effect variable of `fneff` in `evs` as bound to an UNKNOWN effect `val` (`'dyn` or `'ndyn`, see
# `xa-gtyp-subst-eff-vars-loop`); `'ndyn` absorbs every other binding and `'dyn` absorbs all but `'ndyn`.
def xa_gtyp_bind_eff_mark(evs, fneff, emap, val):
    if (evs is None):
        return emap
    else:
        ev = head(evs)
        if (stringp(ev) and al_truthy(xa_str_in_list_p(ev, fneff))):
            hit = xa_avl_get(ev, emap)
            return xa_gtyp_bind_eff_mark(tail(evs), fneff, (emap if ((not (hit is None)) and al_eq(tail(hit), sym("ndyn"))) else xa_avl_put(ev, val, emap)), val)
        else:
            return xa_gtyp_bind_eff_mark(tail(evs), fneff, emap, val)

# Tags every type in `pts` with invariant flag `invp`, prepending `(cons ty invp)` items onto `acc`.
def xa_gtyp_tag_inv_list(pts, invp, acc):
    if (pairp(pts) is None):
        return acc
    else:
        return xa_gtyp_tag_inv_list(tail(pts), invp, cons(cons(head(pts), invp), acc))

# Tags each type argument of a `("g"/"m" name args)` term with per-position invariance (`'strict` and `'contra`
# force `t`), prepending `(cons arg ninv)` items onto `acc`.
def xa_gtyp_tag_inv_g(name, mode, args, invp, idx, subst, acc):
    if (pairp(args) is None):
        return acc
    else:
        m = xa_gtyp_inv_mode_at(name, mode, idx, subst)
        ninv = (invp if al_truthy(invp) else (al_eq(m, sym("strict")) or al_eq(m, sym("contra"))))
        return xa_gtyp_tag_inv_g(name, mode, tail(args), invp, (idx + 1), subst, cons(cons(head(args), ninv), acc))

# Pushes paired `("g"/"m" name args)` parameter and actual types onto `xa-gtyp-bind-eff-work`'s worklist using
# each argument position's computed variance (`'strict` and `'contra` force `ninv = t`).
def xa_gtyp_push_eff_g_pairs(name, mode, pts, ats, invp, idx, subst, acc):
    if ((pairp(pts) is None) or (pairp(ats) is None)):
        return acc
    else:
        m = xa_gtyp_inv_mode_at(name, mode, idx, subst)
        ninv = (sym("cov") if ((invp is None) and al_truthy(xa_gtyp_eff_cov_at_p(name, idx, subst))) else (True if (al_truthy(invp) or al_eq(m, sym("strict")) or al_eq(m, sym("contra"))) else None))
        return xa_gtyp_push_eff_g_pairs(name, mode, tail(pts), tail(ats), invp, (idx + 1), subst, cons([head(pts), head(ats), ninv], acc))

# Splits the effect variables a worklist of `(type . invp)` items mentions into `(fnevs . nomevs)`:
# covariant callback effect slots go to `fnevs`, while nominal effect arguments (`!e` of `(Router !e)`),
# function parameter types, and anything nested inside an invariant (`'strict`) or contravariant (`'contra`)
# container/nominal position go to `nomevs`.
def xa_gtyp_type_evars_split(stk, fnevs, nomevs, subst):
    if (stk is None):
        return cons(fnevs, nomevs)
    else:
        it = head(stk)
        t0 = head(it)
        invp = tail(it)
        rem = tail(stk)
        if (pairp(t0) is None):
            return xa_gtyp_type_evars_split(rem, fnevs, nomevs, subst)
        elif al_equal(head(t0), "eff"):
            return xa_gtyp_type_evars_split(rem, fnevs, xa_fncap_union_caps(nth(2, t0), nomevs), subst)
        elif al_equal(head(t0), "fn"):
            ef = xa_gtyp_fn_eff(t0)
            r1 = cons(cons(nth(2, t0), invp), xa_gtyp_tag_inv_list(nth(1, t0), True, rem))
            if al_truthy(invp):
                return xa_gtyp_type_evars_split(r1, fnevs, (xa_fncap_union_caps(nth(2, ef), nomevs) if pairp(ef) else nomevs), subst)
            else:
                return xa_gtyp_type_evars_split(r1, (xa_fncap_union_caps(nth(2, ef), fnevs) if pairp(ef) else fnevs), nomevs, subst)
        elif (al_equal(head(t0), "g") or al_equal(head(t0), "m")):
            lits = xa_nth_safe(3, t0)
            nm = nth(1, t0)
            return xa_gtyp_type_evars_split(xa_gtyp_tag_inv_g(nm, xa_gtyp_inv_mode(nm), nth(2, t0), invp, 0, subst, (xa_gtyp_tag_inv_list(lits, invp, rem) if pairp(lits) else rem)), fnevs, nomevs, subst)
        elif al_equal(head(t0), "h"):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_type_evars_split((xa_gtyp_tag_inv_list(lits, invp, rem) if pairp(lits) else rem), fnevs, nomevs, subst)
        elif (al_equal(head(t0), "or") or al_equal(head(t0), "values")):
            return xa_gtyp_type_evars_split(xa_gtyp_tag_inv_list(nth(1, t0), invp, rem), fnevs, nomevs, subst)
        elif al_equal(head(t0), "?"):
            return xa_gtyp_type_evars_split(cons(cons(nth(1, t0), invp), rem), fnevs, nomevs, subst)
        elif al_equal(head(t0), "u"):
            return xa_gtyp_type_evars_split(cons(cons(nth(1, t0), invp), cons(cons(nth(2, t0), invp), rem)), fnevs, nomevs, subst)
        elif al_equal(head(t0), "vn"):
            return xa_gtyp_type_evars_split(cons(cons(nth(2, t0), invp), rem), fnevs, nomevs, subst)
        else:
            return xa_gtyp_type_evars_split(rem, fnevs, nomevs, subst)

# Binds every effect variable of `fneff` mentioned in `pts` (under invariant flag `invp` and substitution `subst`)
# to an unknown effect, updating `(emap . imap)`: covariant slots mark `'dyn` in `emap`, nominal/invariant/
# contravariant slots mark `'ndyn` in `imap`.
def xa_gtyp_bind_eff_unknown_pair(pts, invp, fneff, subst, emap, imap):
    sp = xa_gtyp_type_evars_split(xa_gtyp_tag_inv_list(pts, invp, None), None, None, subst)
    return cons(
        xa_gtyp_bind_eff_mark(head(sp), fneff, emap, sym("dyn")),
        xa_gtyp_bind_eff_inv_unk(tail(sp), fneff, imap)
    )

# Reconciles invariant (`imap`) and covariant (`emap`) effect bindings for every callee effect parameter:
# each invariant binding pins the parameter's exact effect, and any covariant binding must be a sub-effect of it.
def xa_gtyp_reconcile_eff_maps(fneff, emap, imap):
    if (fneff is None):
        return emap
    else:
        ev = head(fneff)
        ihit = xa_avl_get(ev, imap)
        chit = xa_avl_get(ev, emap)
        if (ihit is None):
            return xa_gtyp_reconcile_eff_maps(tail(fneff), emap, imap)
        elif (al_eq(tail(ihit), sym("ndyn")) or al_eq(tail(ihit), sym("dyn"))):
            nval = (
                sym("ndyn")
                if (al_eq(tail(ihit), sym("ndyn")) or ((not (chit is None)) and al_eq(tail(chit), sym("ndyn"))))
                else sym("dyn")
            )
            return xa_gtyp_reconcile_eff_maps(tail(fneff), xa_avl_put(ev, nval, emap), imap)
        elif (chit is None):
            return xa_gtyp_reconcile_eff_maps(tail(fneff), xa_avl_put(ev, tail(ihit), emap), imap)
        elif (al_eq(tail(chit), sym("dyn")) or al_eq(tail(chit), sym("ndyn"))):
            if al_truthy(xa_gtyp_eff_definite_p(tail(ihit))):
                raise RuntimeError(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both " + (xa_gtyp_fmt_eff(tail(ihit)) + " and !dyn")))))
            else:
                return xa_gtyp_reconcile_eff_maps(tail(fneff), xa_avl_put(ev, tail(ihit), emap), imap)
        elif al_truthy(xa_gtyp_eff_sub_p(tail(chit), tail(ihit))):
            return xa_gtyp_reconcile_eff_maps(tail(fneff), xa_avl_put(ev, tail(ihit), emap), imap)
        else:
            raise RuntimeError(("Type error: effect argument !" + (ev + (" of an invariant type is bound to both " + (xa_gtyp_fmt_eff(tail(ihit)) + (" and " + xa_gtyp_fmt_eff(tail(chit))))))))

# Effect variables of `fneff` that no raw parameter type in `rawps` mentions: only the return type publishes
# them, so no argument can bind them.
def xa_gtyp_ret_only_evars(rawps, fneff):
    if (fneff is None):
        return None
    else:
        return xa_gtyp_evars_minus(fneff, xa_fncap_rawt_evars(rawps, None), None)

# The `("eff" mask nil)` record of `fn`'s own inferred capabilities when it has return-only effect variables
# and some capability, else nil. Every callable `fn`'s body builds into its result is charged to `fn`, so those
# capabilities bound what a callback typed with such a variable can do; a function with none keeps the variable
# polymorphic, as the phantom effect argument of a generated constructor (`make-Phantom`) needs.
def xa_gtyp_ret_only_eff(fn, rawps, fneff, st0):
    if (xa_gtyp_ret_only_evars(rawps, fneff) is None):
        return None
    else:
        ce = xa_gtyp_fn_cap_eff(fn, st0)
        m = (nth(1, ce) if pairp(ce) else 0)
        if (numberp(m) and (not al_equal(m, 0))):
            return ["eff", m, None]
        else:
            return None

# Binds each effect variable of `evs` the call left unbound in `emap` to `eff`.
def xa_gtyp_bind_ro_loop(evs, eff, emap):
    if (evs is None):
        return emap
    elif (not (xa_avl_get(head(evs), emap) is None)):
        return xa_gtyp_bind_ro_loop(tail(evs), eff, emap)
    else:
        return xa_gtyp_bind_ro_loop(tail(evs), eff, xa_avl_put(head(evs), eff, emap))

# Binds the return-only effect variables of a call to `hn` to `hn`'s own capabilities (`xa-gtyp-ret-only-eff`),
# so `(specs ls)` of `(def (specs !e) ((ls (list i64))) -> (list (ChildSpec sym sym !e)) (!io !actors !e) ...)`
# reads back as `(list (ChildSpec sym sym (!io !actors)))`, never as a polymorphic result passing for `!pure`.
def xa_gtyp_bind_ret_only(hn, rawps, fneff, st0, emap):
    eff = xa_gtyp_ret_only_eff(hn, rawps, fneff, st0)
    if (eff is None):
        return emap
    else:
        return xa_gtyp_bind_ro_loop(xa_gtyp_ret_only_evars(rawps, fneff), eff, emap)

# Extends the skolem type map of `fn`'s body check so each return-only effect variable reads as `fn`'s own
# capabilities (`xa-gtyp-ret-only-eff`), exactly what every call site binds it to.
def xa_gtyp_ret_only_tmap(fn, rawps, st0, tmap):
    fneff = (None if (st0 is None) else xa_sb_get_val((" ?gfneff:" + fn), st0))
    eff = xa_gtyp_ret_only_eff(fn, rawps, fneff, st0)
    if (eff is None):
        return tmap
    else:
        return xa_gtyp_ro_tmap_loop(xa_gtyp_ret_only_evars(rawps, fneff), eff, tmap)

# Maps the effect token `!ev` of each `ev` in `evs` to `eff` in `tmap`.
def xa_gtyp_ro_tmap_loop(evs, eff, tmap):
    if (evs is None):
        return tmap
    else:
        return xa_gtyp_ro_tmap_loop(tail(evs), eff, xa_avl_put(("!" + head(evs)), eff, tmap))

# True when actual type `at` says nothing about the effects the structured parameter type `pt` carries: gradual
# `any`, an unbound unification variable, the heterogeneous-slot marker, a heterogeneous literal that records no
# element types, or a bare container name standing for any instance of `pt`. A `(Router !e)` parameter met by
# such an argument cannot bind `!e`; leaving it unbound would charge nothing for the callbacks inside.
def xa_gtyp_eff_at_unknown_p(pt, at):
    if (at is None):
        return True
    elif al_equal(at, "__het__"):
        return True
    elif stringp(at):
        return (
            xa_gtyp_gradual_compat_p(pt, at)
            if (al_equal(head(pt), "g") or al_equal(head(pt), "m"))
            else None
        )
    elif al_equal(head(at), "uv"):
        return True
    elif al_equal(head(at), "h"):
        return al_bool((xa_gtyp_het_elems(at) is None))
    else:
        return None

# Explicit-worklist matcher binding callee effect parameters `fneff` from instantiated param types and actual arg
# types. Each worklist entry carries `(list pt at invp)` so nominal effect arguments and types nested inside a
# strict invariant container (`(pid M)`) pin exact bindings in `imap`, while covariant callback occurrences collect
# lower bounds in `emap` checked as sub-effects by `xa-gtyp-reconcile-eff-maps`.
def xa_gtyp_bind_eff_work(stk, fneff, subst, emap, imap):
    if (stk is None):
        return xa_gtyp_reconcile_eff_maps(fneff, emap, imap)
    else:
        it = head(stk)
        rem = tail(stk)
        pt = nth(0, it)
        at = xa_gtyp_deref(nth(1, it), subst)
        invp = nth(2, it)
        if ((pt is None) or (pairp(pt) is None) or al_equal(at, "nil") or al_equal(at, "__err__")):
            return xa_gtyp_bind_eff_work(rem, fneff, subst, emap, imap)
        else:
            tg = head(pt)
            if ((xa_str_in(tg, "eff", "fn", "?", "or") is None) and
                al_truthy(xa_gtyp_eff_at_unknown_p(pt, at))):
                res = xa_gtyp_bind_eff_unknown_pair([pt], invp, fneff, subst, emap, imap)
                return xa_gtyp_bind_eff_work(rem, fneff, subst, head(res), tail(res))
            elif (pairp(at) and al_equal(head(at), "u")):
                return xa_gtyp_bind_eff_work(cons([pt, nth(1, at), invp], cons([pt, nth(2, at), invp], rem)), fneff, subst, emap, imap)
            elif ((not al_equal(tg, "or")) and al_truthy(xa_gtyp_or_p(at))):
                return xa_gtyp_bind_eff_work(xa_gtyp_push_eff_one_to_all(pt, nth(1, at), invp, rem), fneff, subst, emap, imap)
            elif ((not al_equal(tg, "?")) and pairp(at) and al_equal(head(at), "?")):
                return xa_gtyp_bind_eff_work(cons([pt, nth(1, at), invp], rem), fneff, subst, emap, imap)
            elif al_equal(tg, "fn"):
                pef = xa_gtyp_fn_eff(pt)
                atfn = (pairp(at) and al_equal(head(at), "fn"))
                aef0 = (xa_gtyp_fn_eff(at) if al_truthy(atfn) else None)
                aef = (None if (pairp(aef0) and al_truthy(xa_gtyp_evars_has_euv_p(nth(2, aef0)))) else aef0)
                hasp = (xa_gtyp_evars_any_in_p(nth(2, pef), fneff) if (not (pef is None)) else None)
                emap1 = (
                    xa_gtyp_bind_eff_evars(nth(2, pef), aef, fneff, emap)
                    if ((invp is None) and al_truthy(hasp))
                    else emap
                )
                imap1 = (
                    (
                        xa_gtyp_bind_eff_evars_k(nth(2, pef), aef, fneff, imap, True)
                        if (not (aef is None))
                        else xa_gtyp_bind_eff_inv_unk(nth(2, pef), fneff, imap)
                    )
                    if ((not (invp is None)) and al_truthy(hasp))
                    else imap
                )
                if al_truthy(atfn):
                    return xa_gtyp_bind_eff_work(xa_gtyp_push_eff_pairs(nth(1, pt), nth(1, at), True, cons([nth(2, pt), nth(2, at), invp], rem)), fneff, subst, emap1, imap1)
                else:
                    r1 = xa_gtyp_bind_eff_unknown_pair([nth(2, pt)], invp, fneff, subst, emap1, imap1)
                    r2 = xa_gtyp_bind_eff_unknown_pair(nth(1, pt), True, fneff, subst, head(r1), tail(r1))
                    return xa_gtyp_bind_eff_work(rem, fneff, subst, head(r2), tail(r2))
            elif al_equal(tg, "?"):
                if (pairp(at) and al_equal(head(at), "?")):
                    return xa_gtyp_bind_eff_work(cons([nth(1, pt), nth(1, at), invp], rem), fneff, subst, emap, imap)
                elif al_equal(at, "nil"):
                    return xa_gtyp_bind_eff_work(rem, fneff, subst, emap, imap)
                else:
                    return xa_gtyp_bind_eff_work(cons([nth(1, pt), at, invp], rem), fneff, subst, emap, imap)
            elif ((al_equal(tg, "g") or al_equal(tg, "m")) and
                pairp(at) and
                (al_equal(head(at), "g") or al_equal(head(at), "m")) and
                al_equal(nth(1, pt), nth(1, at))):
                return xa_gtyp_bind_eff_work(xa_gtyp_push_eff_g_pairs(nth(1, pt), xa_gtyp_inv_mode(nth(1, pt)), nth(2, pt), nth(2, at), invp, 0, subst, rem), fneff, subst, emap, imap)
            elif (al_equal(tg, "g") and
                al_equal(nth(1, pt), "pair") and
                al_equal(xa_list_len(nth(2, pt)), 2) and
                pairp(at) and
                (al_equal(head(at), "g") or al_equal(head(at), "h")) and
                al_equal(nth(1, at), "list") and
                pairp(nth(2, at))):
                return xa_gtyp_bind_eff_work(cons([nth(0, nth(2, pt)), head(nth(2, at)), invp], cons([nth(1, nth(2, pt)), at, invp], rem)), fneff, subst, emap, imap)
            elif (al_equal(tg, "g") and
                al_equal(nth(1, pt), "list") and
                al_equal(xa_list_len(nth(2, pt)), 1) and
                pairp(at) and
                al_equal(head(at), "g") and
                al_equal(nth(1, at), "pair") and
                al_equal(xa_list_len(nth(2, at)), 2)):
                return xa_gtyp_bind_eff_work(cons([head(nth(2, pt)), nth(0, nth(2, at)), invp], cons([pt, nth(1, nth(2, at)), invp], rem)), fneff, subst, emap, imap)
            elif (al_equal(tg, "g") and
                al_equal(nth(1, pt), "tuple") and
                pairp(nth(2, pt)) and
                pairp(xa_gtyp_eff_vec_elems(at))):
                es = xa_gtyp_eff_vec_elems(at)
                return xa_gtyp_bind_eff_work((
                    xa_gtyp_push_eff_pairs(nth(2, pt), es, invp, rem)
                    if al_equal(xa_list_len(es), xa_list_len(nth(2, pt)))
                    else xa_gtyp_push_eff_all_to_one(nth(2, pt), head(es), invp, rem)
                ), fneff, subst, emap, imap)
            elif (al_equal(tg, "g") and
                al_truthy(xa_gtyp_eff_seq_tag_p(nth(1, pt))) and
                al_equal(xa_list_len(nth(2, pt)), 1) and
                pairp(xa_gtyp_eff_vec_elems(at))):
                return xa_gtyp_bind_eff_work(xa_gtyp_push_eff_one_to_all(head(nth(2, pt)), xa_gtyp_eff_vec_elems(at), invp, rem), fneff, subst, emap, imap)
            elif al_equal(tg, "or"):
                ats = (nth(1, at) if (pairp(at) and al_equal(head(at), "or")) else [at])
                sel = xa_gtyp_push_eff_or_ors(nth(1, pt), ats, invp, None)
                return xa_gtyp_bind_eff_work(xa_rev_prepend(
                    (xa_gtyp_push_eff_all_to_one(nth(1, pt), at, invp, None) if (sel is None) else sel),
                    rem
                ), fneff, subst, emap, imap)
            elif (al_equal(tg, "values") and pairp(at) and al_equal(head(at), "values")):
                return xa_gtyp_bind_eff_work(xa_gtyp_push_eff_pairs(nth(1, pt), nth(1, at), invp, rem), fneff, subst, emap, imap)
            elif al_equal(tg, "vn"):
                es = xa_gtyp_eff_vec_elems(at)
                return xa_gtyp_bind_eff_work((rem if (es is None) else xa_gtyp_push_eff_one_to_all(nth(2, pt), es, invp, rem)), fneff, subst, emap, imap)
            elif (al_equal(tg, "eff") and al_eq(invp, sym("cov"))):
                defp = (
                    pairp(at) and
                    (al_equal(head(at), "eff") and al_bool((xa_gtyp_evars_has_euv_p(nth(2, at)) is None)))
                )
                inp = xa_gtyp_evars_any_in_p(nth(2, pt), fneff)
                return xa_gtyp_bind_eff_work(rem, fneff, subst, (
                    xa_gtyp_bind_eff_evars(nth(2, pt), at, fneff, emap)
                    if (al_truthy(defp) and al_truthy(inp))
                    else emap
                ), (imap if ((at is None) or (inp is None)) else (imap if al_truthy(defp) else xa_gtyp_bind_eff_inv_unk(nth(2, pt), fneff, imap))))
            elif al_equal(tg, "eff"):
                return xa_gtyp_bind_eff_work(rem, fneff, subst, emap, (imap if ((at is None) or (xa_gtyp_evars_any_in_p(nth(2, pt), fneff) is None)) else (xa_gtyp_bind_eff_evars_k(nth(2, pt), at, fneff, imap, True) if (pairp(at) and al_equal(head(at), "eff") and (xa_gtyp_evars_has_euv_p(nth(2, at)) is None)) else xa_gtyp_bind_eff_inv_unk(nth(2, pt), fneff, imap))))
            else:
                res = xa_gtyp_bind_eff_unknown_pair([pt], invp, fneff, subst, emap, imap)
                return xa_gtyp_bind_eff_work(rem, fneff, subst, head(res), tail(res))

# Instantiates rigid effect parameters `fneff` inside instantiated callee parameter types `iptypes` at a call site.
def xa_gtyp_inst_eff_ptypes(pts, fneff, acc):
    return xa_gtyp_rw_eff_list(pts, fneff, None, sym("inst"), acc)

# Unwraps an optional `("p" min_gid inner)` poly-scheme wrapper when inspecting local function types.
def xa_gtyp_unwrap_poly(vt):
    if (pairp(vt) and al_equal(head(vt), "p")):
        return nth(2, vt)
    else:
        return vt

# Analyzes a callable argument executed by a higher-order form (`xa-try`, `spawn`, `pmap*`, `pfold`, `__xa_future`,
# `__xa_par_run`, `funcall`/`apply`, or an effect-polymorphic callee) inside a lambda body, returning
# `(list nstk nmask nevs)` or `nil` when the callee is dynamic/unknown (an `extern-c` name is never a builtin).
def xa_gtyp_lam_eff_ho_arg(targ, shad, env, state, subst, rem, mask, evs):
    if al_truthy(xa_fncap_is_inline_lam_p(targ)):
        lh = xa_parse_lambda_hdr(tail(targ))
        nshad = xa_sym_set_add_list(nth(1, lh), shad)
        return [xa_push_exprs_with(nshad, rem, nth(4, lh)), mask, evs]
    elif symbolp(targ):
        tn = str(targ)
        if al_truthy(xa_sb_has_p(tn, shad)):
            return None
        elif (not (xa_avl_get(tn, head(env)) is None)):
            vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(tail(xa_avl_get(tn, head(env)))), subst)
            if (pairp(vt) and al_equal(head(vt), "fn") and (not (xa_gtyp_fn_eff(vt) is None))):
                ve = xa_gtyp_fn_eff(vt)
                if al_truthy(xa_gtyp_evars_has_euv_p(nth(2, ve))):
                    return None
                else:
                    return [rem, (mask | nth(1, ve)), xa_fncap_union_caps(nth(2, ve), evs)]
            else:
                return None
        elif al_truthy(xa_sb_has_p(tn, state[1])):
            if ((not (xa_sb_get_val((" ?fneffdecl:" + tn), state[3]) is None)) or
                (not (xa_fncap_callee_eff_params(tn, state[3]) is None))):
                return None
            else:
                fe = xa_gtyp_fn_cap_eff(tn, state[3])
                if (fe is None):
                    return None
                else:
                    return [rem, (mask | nth(1, fe)), evs]
        elif ((xa_extern_c_p(tn, state[3]) is None) and (not (xa_builtin_info(xa_bi_name(tn)) is None))):
            bn = xa_bi_name(tn)
            thk = xa_fncap_ho_kind(bn)
            if (not (thk is None)):
                return None
            else:
                rc = xa_op_required_cap(bn)
                return [rem, (mask if (rc is None) else (mask | xa_cap_one_mask(rc))), evs]
        else:
            return None
    else:
        return None

# Explicit-stack predicate testing whether a raw type mentions an effect var in `efdecl`, either on a nested
# `(fn ... eff)` annotation or as the effect ARGUMENT of an effect-parameterized nominal type (`(Router !e)`);
# missing the second form made every lambda that captures such a value look dynamic-effect.
def xa_gtyp_rawt_has_evar_p(stk, efdecl):
    if (stk is None):
        return None
    else:
        t0 = head(stk)
        rem = tail(stk)
        if (pairp(t0) and al_truthy(xa_proper_list_p(t0)) and symbolp(head(t0))):
            hs = string_downcase(str(head(t0)))
            as_ = tail(t0)
            if (al_equal(hs, "fn") and
                al_equal(xa_list_len(as_), 3) and
                al_truthy(xa_proper_list_p(nth(0, as_)))):
                pe = xa_parse_fn_type_eff(nth(2, as_), None, None)
                if ((not (pe is None)) and al_truthy(xa_fncap_any_in_list_p(nth(2, pe), efdecl))):
                    return True
                else:
                    return xa_gtyp_rawt_has_evar_p(cons(nth(1, as_), xa_rev_prepend(nth(0, as_), rem)), efdecl)
            elif (al_equal(hs, "fn") and
                al_equal(xa_list_len(as_), 2) and
                al_truthy(xa_proper_list_p(nth(0, as_)))):
                return xa_gtyp_rawt_has_evar_p(cons(nth(1, as_), xa_rev_prepend(nth(0, as_), rem)), efdecl)
            elif al_truthy(xa_eff_list_targ_p(t0)):
                return xa_gtyp_rawt_has_evar_p(xa_rev_prepend(t0, rem), efdecl)
            else:
                return xa_gtyp_rawt_has_evar_p(xa_rev_prepend(as_, rem), efdecl)
        else:
            ev = xa_eff_token_name(t0)
            if (stringp(ev) and al_truthy(xa_str_in_list_p(ev, efdecl))):
                return True
            else:
                return xa_gtyp_rawt_has_evar_p(rem, efdecl)

# Verifies that every declared effect variable in `efdecl` occurs somewhere inside callee raw parameter types `rawps`.
def xa_gtyp_rawps_cover_efdecl_p(efdecl, rawps):
    if (efdecl is None):
        return True
    elif al_truthy(xa_gtyp_rawt_has_evar_p(rawps, [head(efdecl)])):
        return xa_gtyp_rawps_cover_efdecl_p(tail(efdecl), rawps)
    else:
        return None

# Pushes `(rawp . elem)` pairs for every element of `xs` onto a poly-arg matching worklist `stk`.
def xa_gtyp_lam_eff_push_one_to_all(rawp, xs, stk):
    if (xs is None):
        return stk
    else:
        return xa_gtyp_lam_eff_push_one_to_all(rawp, tail(xs), cons(cons(rawp, head(xs)), stk))

# Pushes all non-tail expressions of a non-empty `progn` onto `rem`, returning `(last-expr . new-rem)`.
def xa_gtyp_lam_eff_push_progn(xs, shad, rem):
    if (tail(xs) is None):
        return cons(head(xs), rem)
    else:
        return xa_gtyp_lam_eff_push_progn(tail(xs), shad, cons(cons(head(xs), shad), rem))

# Explicit-stack folder extracting `(mask . evs)` contributed to `efdecl` from `(raw-param-type . var-type)` pairs for
# local variables passed to top-level or nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-polymorphic params.
def xa_gtyp_lam_eff_ty_fold(stk, efdecl, subst, mask, evs):
    if (stk is None):
        return cons(mask, evs)
    else:
        pr = head(stk)
        rem = tail(stk)
        rawp = head(pr)
        vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(tail(pr)), subst)
        if (not al_truthy(xa_gtyp_rawt_has_evar_p([rawp], efdecl))):
            return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs)
        elif (pairp(vt) and al_equal(head(vt), "u")):
            return xa_gtyp_lam_eff_ty_fold(cons(cons(rawp, nth(1, vt)), cons(cons(rawp, nth(2, vt)), rem)), efdecl, subst, mask, evs)
        elif ((not (xa_eff_token_name(rawp) is None)) or al_truthy(xa_eff_list_targ_p(rawp))):
            if (pairp(vt) and al_equal(head(vt), "eff") and (xa_gtyp_evars_has_euv_p(nth(2, vt)) is None)):
                return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, (mask | nth(1, vt)), xa_fncap_union_caps(nth(2, vt), evs))
            else:
                return None
        elif (not (pairp(rawp) and al_truthy(xa_proper_list_p(rawp)) and symbolp(head(rawp)))):
            return None
        else:
            hs0 = string_downcase(str(head(rawp)))
            hs = (al_sub(hs0, 1, al_len(hs0)) if ((al_len(hs0) > 1) and al_equal(al_at(hs0, 0), 33)) else hs0)
            as_ = tail(rawp)
            if (al_equal(hs, "fn") and
                al_equal(xa_list_len(as_), 3) and
                al_truthy(xa_proper_list_p(nth(0, as_)))):
                if (not (pairp(vt) and al_equal(head(vt), "fn"))):
                    return None
                else:
                    pe = xa_parse_fn_type_eff(nth(2, as_), None, None)
                    has_out = (xa_fncap_any_in_list_p(nth(2, pe), efdecl) if (not (pe is None)) else None)
                    has_in = xa_gtyp_rawt_has_evar_p(cons(nth(1, as_), nth(0, as_)), efdecl)
                    ve = xa_gtyp_fn_eff(vt)
                    if (al_truthy(has_out) and ((ve is None) or al_truthy(xa_gtyp_evars_has_euv_p(nth(2, ve))))):
                        return None
                    else:
                        m1 = ((mask | nth(1, ve)) if al_truthy(has_out) else mask)
                        e1 = (xa_fncap_union_caps(nth(2, ve), evs) if al_truthy(has_out) else evs)
                        if al_truthy(has_in):
                            if (not al_equal(xa_list_len(nth(0, as_)), xa_list_len(nth(1, vt)))):
                                return None
                            else:
                                return xa_gtyp_lam_eff_ty_fold(cons(cons(nth(1, as_), nth(2, vt)), xa_gtyp_push_type_pairs(nth(0, as_), nth(1, vt), rem)), efdecl, subst, m1, e1)
                        else:
                            return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, m1, e1)
            elif (al_equal(hs, "fn") and
                al_equal(xa_list_len(as_), 2) and
                al_truthy(xa_proper_list_p(nth(0, as_)))):
                if (pairp(vt) and
                    al_equal(head(vt), "fn") and
                    al_equal(xa_list_len(nth(0, as_)), xa_list_len(nth(1, vt)))):
                    return xa_gtyp_lam_eff_ty_fold(cons(cons(nth(1, as_), nth(2, vt)), xa_gtyp_push_type_pairs(nth(0, as_), nth(1, vt), rem)), efdecl, subst, mask, evs)
                else:
                    return None
            elif (al_equal(hs, "?") and al_equal(xa_list_len(as_), 1)):
                if al_equal(vt, "nil"):
                    return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs)
                elif (pairp(vt) and al_equal(head(vt), "?")):
                    return xa_gtyp_lam_eff_ty_fold(cons(cons(head(as_), nth(1, vt)), rem), efdecl, subst, mask, evs)
                else:
                    return xa_gtyp_lam_eff_ty_fold(cons(cons(head(as_), vt), rem), efdecl, subst, mask, evs)
            elif (al_equal(hs, "list") and al_equal(xa_list_len(as_), 1) and al_equal(vt, "nil")):
                return xa_gtyp_lam_eff_ty_fold(rem, efdecl, subst, mask, evs)
            elif (al_equal(hs, "list") and
                al_equal(xa_list_len(as_), 1) and
                pairp(vt) and
                al_equal(head(vt), "g") and
                al_equal(nth(1, vt), "pair") and
                al_equal(xa_list_len(nth(2, vt)), 2)):
                return xa_gtyp_lam_eff_ty_fold(cons(cons(head(as_), nth(0, nth(2, vt))), cons(cons(rawp, nth(1, nth(2, vt))), rem)), efdecl, subst, mask, evs)
            elif (al_equal(hs, "vec") and
                al_equal(xa_list_len(as_), 1) and
                pairp(vt) and
                al_equal(head(vt), "g") and
                al_equal(nth(1, vt), "tuple")):
                return xa_gtyp_lam_eff_ty_fold(xa_gtyp_lam_eff_push_one_to_all(head(as_), nth(2, vt), rem), efdecl, subst, mask, evs)
            elif (al_equal(hs, "tuple") and
                pairp(vt) and
                al_equal(head(vt), "g") and
                al_equal(nth(1, vt), "vec") and
                pairp(xa_nth_safe(3, vt)) and
                al_equal(xa_list_len(nth(3, vt)), xa_list_len(as_))):
                return xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(as_, nth(3, vt), rem), efdecl, subst, mask, evs)
            elif (pairp(vt) and al_equal(head(vt), "h") and pairp(xa_nth_safe(2, vt))):
                if (al_equal(hs, nth(1, vt)) and al_equal(xa_list_len(as_), 1)):
                    return xa_gtyp_lam_eff_ty_fold(xa_gtyp_lam_eff_push_one_to_all(head(as_), nth(2, vt), rem), efdecl, subst, mask, evs)
                elif (al_equal(hs, "tuple") and
                    al_equal(nth(1, vt), "vec") and
                    al_equal(xa_list_len(as_), xa_list_len(nth(2, vt)))):
                    return xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(as_, nth(2, vt), rem), efdecl, subst, mask, evs)
                else:
                    return None
            elif (pairp(vt) and
                (al_equal(head(vt), "g") or al_equal(head(vt), "m")) and
                al_equal(nth(1, vt), hs) and
                al_equal(xa_list_len(nth(2, vt)), xa_list_len(as_))):
                return xa_gtyp_lam_eff_ty_fold(xa_gtyp_push_type_pairs(as_, nth(2, vt), rem), efdecl, subst, mask, evs)
            else:
                return None

# Explicit-stack worker matching call arguments against effect-polymorphic raw parameter types (including nested
# `(? (fn ... !e))`, `(list (fn ... !e))`, `(vec ...)`, `(pair ...)`, `(tuple ...)`, and typed local vars).
def xa_gtyp_lam_eff_poly_work(stk, efdecl, shad, env, state, subst, rem, mask, evs):
    if (stk is None):
        return [rem, mask, evs]
    else:
        pr = head(stk)
        srem = tail(stk)
        rawp = head(pr)
        arg = tail(pr)
        if (not al_truthy(xa_gtyp_rawt_has_evar_p([rawp], efdecl))):
            return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, cons(cons(arg, shad), rem), mask, evs)
        elif (pairp(arg) and
            al_truthy(xa_proper_list_p(arg)) and
            symbolp(head(arg)) and
            al_equal(str(head(arg)), "if") and
            al_equal(xa_list_len(tail(arg)), 3)):
            return xa_gtyp_lam_eff_poly_work(cons(cons(rawp, nth(2, arg)), cons(cons(rawp, nth(3, arg)), srem)), efdecl, shad, env, state, subst, cons(cons(nth(1, arg), shad), rem), mask, evs)
        elif (pairp(arg) and
            al_truthy(xa_proper_list_p(arg)) and
            symbolp(head(arg)) and
            al_equal(str(head(arg)), "progn") and
            pairp(tail(arg))):
            pgr = xa_gtyp_lam_eff_push_progn(tail(arg), shad, rem)
            return xa_gtyp_lam_eff_poly_work(cons(cons(rawp, head(pgr)), srem), efdecl, shad, env, state, subst, tail(pgr), mask, evs)
        elif (not (pairp(rawp) and al_truthy(xa_proper_list_p(rawp)) and symbolp(head(rawp)))):
            return None
        else:
            hs0 = string_downcase(str(head(rawp)))
            hs = (al_sub(hs0, 1, al_len(hs0)) if ((al_len(hs0) > 1) and al_equal(al_at(hs0, 0), 33)) else hs0)
            as_ = tail(rawp)
            lhit = (
                xa_avl_get(str(arg), head(env))
                if (symbolp(arg) and (not (arg is None)) and (xa_sb_has_p(str(arg), shad) is None))
                else None
            )
            if (al_equal(hs, "fn") and
                al_equal(xa_list_len(as_), 3) and
                al_truthy(xa_proper_list_p(nth(0, as_)))):
                if al_truthy(xa_gtyp_rawt_has_evar_p(cons(nth(1, as_), nth(0, as_)), efdecl)):
                    if (lhit is None):
                        return None
                    else:
                        tr = xa_gtyp_lam_eff_ty_fold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs)
                        if (tr is None):
                            return None
                        else:
                            return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                else:
                    r = xa_gtyp_lam_eff_ho_arg(arg, shad, env, state, subst, rem, mask, evs)
                    if (r is None):
                        return None
                    else:
                        return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, nth(0, r), nth(1, r), nth(2, r))
            elif (al_equal(hs, "?") and al_equal(xa_list_len(as_), 1)):
                if ((arg is None) or al_equal(arg, [sym("quote"), None])):
                    return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, mask, evs)
                elif (not (lhit is None)):
                    tr = xa_gtyp_lam_eff_ty_fold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs)
                    if (tr is None):
                        return None
                    else:
                        return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                else:
                    return xa_gtyp_lam_eff_poly_work(cons(cons(head(as_), arg), srem), efdecl, shad, env, state, subst, rem, mask, evs)
            elif (al_equal(hs, "list") and al_equal(xa_list_len(as_), 1)):
                if ((arg is None) or al_equal(arg, [sym("quote"), None])):
                    return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, mask, evs)
                elif (not (lhit is None)):
                    tr = xa_gtyp_lam_eff_ty_fold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs)
                    if (tr is None):
                        return None
                    else:
                        return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                elif (pairp(arg) and al_truthy(xa_proper_list_p(arg)) and symbolp(head(arg))):
                    ahn = str(head(arg))
                    abn = xa_bi_name(ahn)
                    if (al_truthy(xa_sb_has_p(ahn, shad)) or
                        al_truthy(xa_sb_has_p(ahn, state[1])) or
                        (not (xa_avl_get(ahn, head(env)) is None)) or
                        al_truthy(xa_extern_c_p(ahn, state[3]))):
                        return None
                    elif al_equal(abn, "list"):
                        return xa_gtyp_lam_eff_poly_work(xa_gtyp_lam_eff_push_one_to_all(head(as_), tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs)
                    elif (al_equal(abn, "cons") and al_equal(xa_list_len(tail(arg)), 2)):
                        return xa_gtyp_lam_eff_poly_work(cons(cons(head(as_), nth(1, arg)), cons(cons(rawp, nth(2, arg)), srem)), efdecl, shad, env, state, subst, rem, mask, evs)
                    else:
                        return None
                else:
                    return None
            elif (al_equal(hs, "vec") and al_equal(xa_list_len(as_), 1)):
                if (not (lhit is None)):
                    tr = xa_gtyp_lam_eff_ty_fold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs)
                    if (tr is None):
                        return None
                    else:
                        return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                elif (pairp(arg) and al_truthy(xa_proper_list_p(arg)) and symbolp(head(arg))):
                    ahn = str(head(arg))
                    abn = xa_bi_name(ahn)
                    if ((xa_sb_has_p(ahn, shad) is None) and
                        (xa_sb_has_p(ahn, state[1]) is None) and
                        (xa_avl_get(ahn, head(env)) is None) and
                        (xa_extern_c_p(ahn, state[3]) is None) and
                        al_equal(abn, "vec")):
                        return xa_gtyp_lam_eff_poly_work(xa_gtyp_lam_eff_push_one_to_all(head(as_), tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs)
                    else:
                        return None
                else:
                    return None
            elif (al_equal(hs, "pair") and al_equal(xa_list_len(as_), 2)):
                if (not (lhit is None)):
                    tr = xa_gtyp_lam_eff_ty_fold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs)
                    if (tr is None):
                        return None
                    else:
                        return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                elif (pairp(arg) and
                    al_truthy(xa_proper_list_p(arg)) and
                    symbolp(head(arg)) and
                    al_equal(xa_list_len(tail(arg)), 2)):
                    ahn = str(head(arg))
                    abn = xa_bi_name(ahn)
                    if ((xa_sb_has_p(ahn, shad) is None) and
                        (xa_sb_has_p(ahn, state[1]) is None) and
                        (xa_avl_get(ahn, head(env)) is None) and
                        (xa_extern_c_p(ahn, state[3]) is None) and
                        al_equal(abn, "cons")):
                        return xa_gtyp_lam_eff_poly_work(cons(cons(nth(0, as_), nth(1, arg)), cons(cons(nth(1, as_), nth(2, arg)), srem)), efdecl, shad, env, state, subst, rem, mask, evs)
                    else:
                        return None
                else:
                    return None
            elif al_equal(hs, "tuple"):
                if (not (lhit is None)):
                    tr = xa_gtyp_lam_eff_ty_fold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs)
                    if (tr is None):
                        return None
                    else:
                        return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))
                elif (pairp(arg) and
                    al_truthy(xa_proper_list_p(arg)) and
                    symbolp(head(arg)) and
                    al_equal(xa_list_len(tail(arg)), xa_list_len(as_))):
                    ahn = str(head(arg))
                    abn = xa_bi_name(ahn)
                    if ((xa_sb_has_p(ahn, shad) is None) and
                        (xa_sb_has_p(ahn, state[1]) is None) and
                        (xa_avl_get(ahn, head(env)) is None) and
                        (xa_extern_c_p(ahn, state[3]) is None) and
                        al_equal(abn, "vec")):
                        return xa_gtyp_lam_eff_poly_work(xa_gtyp_push_type_pairs(as_, tail(arg), srem), efdecl, shad, env, state, subst, rem, mask, evs)
                    else:
                        return None
                else:
                    return None
            else:
                if (lhit is None):
                    return None
                else:
                    tr = xa_gtyp_lam_eff_ty_fold([cons(rawp, tail(lhit))], efdecl, subst, mask, evs)
                    if (tr is None):
                        return None
                    else:
                        return xa_gtyp_lam_eff_poly_work(srem, efdecl, shad, env, state, subst, rem, head(tr), tail(tr))

# Analyzes positional call arguments to an effect-polymorphic callee inside `xa-gtyp-lam-eff-loop`, folding top-level
# and nested (`?`, `list`, `vec`, `pair`, `tuple`, etc.) effect-variable args into `(mask, evs)` or returning `nil`.
def xa_gtyp_lam_eff_poly_args(args, rawps, efdecl, shad, env, state, subst, rem, mask, evs):
    return xa_gtyp_lam_eff_poly_work(xa_gtyp_push_type_pairs(rawps, args, None), efdecl, shad, env, state, subst, rem, mask, evs)

# Scans every thunk inside `(__xa_par_vec ...)` for `xa-gtyp-lam-eff-loop`, returning `nil` if any thunk is dynamic.
def xa_gtyp_lam_eff_par_vec(elems, shad, env, state, subst, rem, mask, evs):
    if (elems is None):
        return [rem, mask, evs]
    else:
        r = xa_gtyp_lam_eff_ho_arg(head(elems), shad, env, state, subst, rem, mask, evs)
        if (r is None):
            return None
        else:
            return xa_gtyp_lam_eff_par_vec(tail(elems), shad, env, state, subst, nth(0, r), nth(1, r), nth(2, r))

# Explicit-stack fast scanner computing `("eff" mask evars)` of a lambda body under `env` and `state` (`nil` if dynamic/unknown).
def xa_gtyp_lam_eff_loop(stk, env, state, subst, mask, evs):
    if (stk is None):
        return ["eff", mask, evs]
    else:
        it = head(stk)
        rem = tail(stk)
        expr = head(it)
        shad = tail(it)
        if (pairp(expr) is None):
            return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return None
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                elif al_equal(hn, "let"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                    else:
                        bnds = head(args)
                        s1 = xa_fncap_push_let_rhss(bnds, shad, rem)
                        nshad = xa_sym_set_add_list(xa_o2_let_bnd_names(bnds, None), shad)
                        return xa_gtyp_lam_eff_loop(xa_push_exprs_with(nshad, s1, tail(args)), env, state, subst, mask, evs)
                elif al_equal(hn, "let*"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                    else:
                        lr = xa_fncap_push_letstar(head(args), shad, rem)
                        return xa_gtyp_lam_eff_loop(xa_push_exprs_with(head(lr), tail(lr), tail(args)), env, state, subst, mask, evs)
                elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None) or (pairp(tail(tail(args))) is None)):
                        return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                    else:
                        nshad = xa_sym_set_add_list(xa_pure_param_names(head(args), None), shad)
                        s1 = cons(cons(nth(1, args), shad), xa_push_exprs_with(nshad, rem, tail(tail(args))))
                        return xa_gtyp_lam_eff_loop(s1, env, state, subst, mask, evs)
                elif al_equal(hn, "lambda"):
                    return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                elif al_equal(hn, "cond"):
                    return xa_gtyp_lam_eff_loop(xa_fncap_push_cond(args, shad, rem), env, state, subst, mask, evs)
                elif al_equal(hn, "case"):
                    if (pairp(args) is None):
                        return xa_gtyp_lam_eff_loop(rem, env, state, subst, mask, evs)
                    else:
                        return xa_gtyp_lam_eff_loop(cons(cons(head(args), shad), xa_fncap_push_case(tail(args), shad, rem)), env, state, subst, mask, evs)
                elif (al_equal(hn, "if") or
                    al_equal(hn, "and") or
                    al_equal(hn, "or") or
                    al_equal(hn, "progn") or
                    al_equal(hn, "values") or
                    al_equal(hn, "with-arena") or
                    al_equal(hn, "catch-return") or
                    al_equal(hn, "return-val") or
                    al_equal(hn, "__xa_while")):
                    return xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, mask, evs)
                elif (al_equal(hn, "__xa_uniq") or al_equal(hn, "__xa_setq")):
                    return xa_gtyp_lam_eff_loop((cons(cons(nth(1, args), shad), rem) if pairp(tail(args)) else rem), env, state, subst, mask, evs)
                elif al_truthy(xa_sb_has_p(hn, shad)):
                    return None
                elif (not (xa_avl_get(hn, head(env)) is None)):
                    vt = xa_gtyp_deref(xa_gtyp_unwrap_poly(tail(xa_avl_get(hn, head(env)))), subst)
                    if (pairp(vt) and al_equal(head(vt), "fn") and (not (xa_gtyp_fn_eff(vt) is None))):
                        ve = xa_gtyp_fn_eff(vt)
                        if al_truthy(xa_gtyp_evars_has_euv_p(nth(2, ve))):
                            return None
                        else:
                            return xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, (mask | nth(1, ve)), xa_fncap_union_caps(nth(2, ve), evs))
                    else:
                        return None
                elif al_truthy(xa_sb_has_p(hn, state[1])):
                    st0 = state[3]
                    fe = xa_gtyp_fn_cap_eff(hn, st0)
                    efdecl = xa_sb_get_val((" ?fneffdecl:" + hn), st0)
                    if (fe is None):
                        return None
                    elif (efdecl is None):
                        return xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, (mask | nth(1, fe)), evs)
                    else:
                        ghit = xa_gtyp_raw_signature(hn, state)
                        rawps = (None if (ghit is None) else head(ghit))
                        if ((ghit is None) or
                            (not al_num_eq(xa_list_len(args), xa_list_len(rawps))) or
                            (not al_truthy(xa_gtyp_rawps_cover_efdecl_p(efdecl, rawps)))):
                            return None
                        else:
                            pr = xa_gtyp_lam_eff_poly_args(args, rawps, efdecl, shad, env, state, subst, rem, (mask | nth(1, fe)), evs)
                            if (pr is None):
                                return None
                            else:
                                return xa_gtyp_lam_eff_loop(nth(0, pr), env, state, subst, nth(1, pr), nth(2, pr))
                elif al_truthy(xa_extern_c_p(hn, state[3])):
                    return xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, (mask | xa_cap_one_mask("ffi")), evs)
                else:
                    bn = xa_bi_name(hn)
                    rc = xa_op_call_required_cap(bn, args)
                    hk = xa_fncap_ho_kind(bn)
                    if al_equal(hk, 3):
                        if (pairp(args) is None):
                            return None
                        else:
                            sr0 = xa_push_exprs_with(shad, rem, tail(args))
                            r0 = xa_gtyp_lam_eff_ho_arg(head(args), shad, env, state, subst, sr0, mask, evs)
                            if (r0 is None):
                                return None
                            else:
                                return xa_gtyp_lam_eff_loop(nth(0, r0), env, state, subst, nth(1, r0), nth(2, r0))
                    elif (not (hk is None)):
                        hrc = xa_fncap_ho_req(hk)
                        m0 = (mask if (hrc is None) else (mask | xa_cap_one_mask(hrc)))
                        if al_equal(hk, 7):
                            if (pairp(args) and
                                (tail(args) is None) and
                                pairp(head(args)) and
                                symbolp(head(head(args))) and
                                al_equal(str(head(head(args))), "__xa_par_vec")):
                                pr = xa_gtyp_lam_eff_par_vec(tail(head(args)), shad, env, state, subst, rem, m0, evs)
                                if (pr is None):
                                    return None
                                else:
                                    return xa_gtyp_lam_eff_loop(nth(0, pr), env, state, subst, nth(1, pr), nth(2, pr))
                            else:
                                return None
                        elif al_equal(hk, 5):
                            if (pairp(args) and pairp(tail(args))):
                                sr0 = xa_push_exprs_with(shad, rem, tail(tail(args)))
                                r0 = xa_gtyp_lam_eff_ho_arg(head(args), shad, env, state, subst, sr0, m0, evs)
                                if (r0 is None):
                                    return None
                                else:
                                    r1 = xa_gtyp_lam_eff_ho_arg(nth(1, args), shad, env, state, subst, nth(0, r0), nth(1, r0), nth(2, r0))
                                    if (r1 is None):
                                        return None
                                    else:
                                        return xa_gtyp_lam_eff_loop(nth(0, r1), env, state, subst, nth(1, r1), nth(2, r1))
                            else:
                                return None
                        else:
                            if (pairp(args) is None):
                                return None
                            else:
                                sr0 = xa_push_exprs_with(shad, rem, tail(args))
                                r0 = xa_gtyp_lam_eff_ho_arg(head(args), shad, env, state, subst, sr0, m0, evs)
                                if (r0 is None):
                                    return None
                                else:
                                    return xa_gtyp_lam_eff_loop(nth(0, r0), env, state, subst, nth(1, r0), nth(2, r0))
                    elif (not (rc is None)):
                        return xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, (mask | xa_cap_one_mask(rc)), evs)
                    else:
                        return xa_gtyp_lam_eff_loop(xa_push_exprs_with(shad, rem, args), env, state, subst, mask, evs)

# Computes the static capability effect `("eff" mask evars)` of a lambda body (or `nil` if it performs dynamic calls).
def xa_gtyp_lam_eff_body(body, env, state, subst):
    return xa_gtyp_lam_eff_loop(xa_push_exprs_with(None, None, body), env, state, subst, 0, None)

# Validates an inline surface type annotation inside a `lambda`/`bind`/`mv-let` against `st0`, function type params, and effect vars.
def xa_gtyp_validate_body_type(rawt, state):
    curfn = state[0]
    st0 = state[3]
    fntps = xa_sb_get_val((" ?gfntp:" + curfn), st0)
    tpset = (None if (fntps is None) else xa_str_list_to_avl(fntps, None))
    fneff = xa_sb_get_val((" ?gfneff:" + curfn), st0)
    effset = (None if (fneff is None) else xa_str_list_to_avl(fneff, None))
    _v1 = xa_norm_type_validate_loop([cons(rawt, None)], st0, True, tpset, True)
    return xa_validate_fn_type_effs([rawt], effset)

# `xa-gtyp-validate-body-type` for a `lambda` parameter or `bind`/`mv-let` binder, where `(values ...)` is never valid.
def xa_gtyp_validate_binder_type(rawt, state):
    _vchk = xa_chk_not_values_type(rawt)
    return xa_gtyp_validate_body_type(rawt, state)

# Allocates parameter bindings for a `(lambda rawps ...)`: typed params use their declared types,
# while untyped params allocate fresh UVs (or raise under `--strict-types` when `check-strict` is set).
def xa_gtyp_alloc_lam_params(rawps, env, gid, acc, state, check_strict):
    if (rawps is None):
        return [env, reverse(acc), gid]
    else:
        p = head(rawps)
        st0 = state[3]
        strict_p = (
            (al_bool((not (st0 is None))) and al_bool((not (xa_sb_get_val(" ?strict_tc", st0) is None))))
            if al_truthy(check_strict)
            else None
        )
        if al_truthy(xa_rest_marker_p(p)):
            _rok = xa_chk_rest_tail_type(tail(rawps))
            rp = (head(tail(rawps)) if pairp(tail(rawps)) else None)
            if (rp is None):
                return [env, reverse(acc), gid]
            elif pairp(rp):
                return xa_gtyp_alloc_lam_params(tail(rawps), env, gid, acc, state, check_strict)
            else:
                lt = ["g", "list", [None]]
                return xa_gtyp_alloc_lam_params(tail(tail(rawps)), xa_gtyp_env_put(str(rp), lt, env), gid, cons(lt, acc), state, check_strict)
        elif pairp(p):
            nm = str(head(p))
            rawt = nth(1, p)
            _v = xa_gtyp_validate_binder_type(rawt, state)
            pt = xa_gtyp_raw_eval(rawt, state[7], st0, None)
            return xa_gtyp_alloc_lam_params(tail(rawps), xa_gtyp_env_put(nm, pt, env), gid, cons(pt, acc), state, check_strict)
        else:
            nm = str(p)
            if al_truthy(strict_p):
                raise RuntimeError(("Strict type error in " + (state[0] + (": untyped lambda parameter " + nm))))
            else:
                uv = ["uv", gid]
                return xa_gtyp_alloc_lam_params(tail(rawps), xa_gtyp_env_put(nm, uv, env), (gid + 1), cons(uv, acc), state, check_strict)

# Binds `lambda` parameters against expected `(fn (fps...) ...)` parameter types, checking explicit annotations
# contravariantly (`expected <: declared`) and enforcing `--strict-types` when expected param is `any`.
def xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn):
    if ((rawps is None) or (fps is None)):
        return cons(env, dyn)
    else:
        p = head(rawps)
        fp = head(fps)
        st0 = state[3]
        strict_p = (al_bool((not (st0 is None))) and al_bool((not (xa_sb_get_val(" ?strict_tc", st0) is None))))
        if al_truthy(xa_rest_marker_p(p)):
            return xa_gtyp_bind_lam_expected(tail(rawps), fps, env, state, dyn)
        elif pairp(p):
            nm = str(head(p))
            rawt = nth(1, p)
            _v = xa_gtyp_validate_binder_type(rawt, state)
            pt = xa_gtyp_raw_eval(rawt, state[7], st0, None)
            ur = xa_gtyp_unify_one(fp, pt, dyn)
            if al_truthy(head(ur)):
                return xa_gtyp_bind_lam_expected(tail(rawps), tail(fps), xa_gtyp_env_put(nm, pt, env), state, tail(ur))
            else:
                raise RuntimeError(("Type error in " + (state[0] + (": lambda parameter " + (nm + (" declared " + (xa_gtyp_fmt_eval(pt, head(dyn), None) + (" incompatible with expected " + xa_gtyp_fmt_eval(fp, head(dyn), None)))))))))
        else:
            nm = str(p)
            dfp = xa_gtyp_deref(fp, head(dyn))
            if (al_truthy(strict_p) and (dfp is None)):
                raise RuntimeError(("Strict type error in " + (state[0] + (": untyped lambda parameter " + nm))))
            else:
                return xa_gtyp_bind_lam_expected(tail(rawps), tail(fps), xa_gtyp_env_put(nm, fp, env), state, dyn)

# Binds `mv-let`/`bind` variables slot-by-slot against `ts` (`nil` pads extra untyped slots), validating explicit
# annotations and unifying each annotated slot against its produced type.
def xa_gtyp_bind_mvlet_slots(vars, ts, env, state, dyn):
    if (vars is None):
        return cons(env, dyn)
    else:
        v = head(vars)
        nm = str(xa_chk_binder_name(v))
        st = (head(ts) if pairp(ts) else "nil")
        rts = (tail(ts) if pairp(ts) else None)
        st0 = state[3]
        if pairp(v):
            rawt = nth(1, v)
            _v = xa_gtyp_validate_binder_type(rawt, state)
            declt = xa_gtyp_raw_eval(rawt, state[7], st0, None)
            if ((declt is None) or al_equal(st, "__err__")):
                return xa_gtyp_bind_mvlet_slots(tail(vars), rts, xa_gtyp_env_put(nm, declt, env), state, dyn)
            else:
                dst = xa_gtyp_deref(st, head(dyn))
                _sa = (
                    raise_err(("Type error in " + (state[0] + (": bind variable " + (nm + (" expected " + (xa_gtyp_fmt_eval(declt, head(dyn), None) + ", got any")))))))
                    if (al_truthy(state[10]) and (dst is None) and (xa_gtyp_ea_p(declt) is None))
                    else True
                )
                _pe = xa_gtyp_strict_pid_chk_erasure(("bind " + nm), [st], [declt], state, dyn)
                _bc = xa_gtrec_chk_binder_cast(st, declt, head(dyn), "bind binder")
                _nt = xa_nt_gchk_refined(st, declt, state, dyn)
                ur = xa_gtyp_unify_one(st, declt, dyn)
                if al_truthy(head(ur)):
                    dyn1 = tail(ur)
                    return xa_gtyp_bind_mvlet_slots(tail(vars), rts, xa_gtyp_env_put(nm, xa_gtyp_resolve_eval(declt, head(dyn1), None), env), state, dyn1)
                else:
                    raise RuntimeError(("Type error in " + (state[0] + (": bind variable " + (nm + (" expected " + (xa_gtyp_fmt_eval(declt, head(dyn), None) + (", got " + xa_gtyp_fmt_eval(st, head(dyn), None)))))))))
        else:
            return xa_gtyp_bind_mvlet_slots(tail(vars), rts, xa_gtyp_env_put(
                nm,
                (None if al_equal(st, "__err__") else xa_gtyp_resolve_eval(st, head(dyn), None)),
                env
            ), state, dyn)

# Binds `mv-let`/`bind` variables when the producer type `prod` is unknown (`any`/`"__err__"`/`"uv"`), validating
# any explicit annotations and binding unannotated variables to `nil`. Effects are erased at runtime, so a binder
# annotated with a definite effect claim (`(r (Router !pure))`) never accepts a producer of unknown type; under
# `--strict-types`, no typed binder accepts an `any` producer.
def xa_gtyp_bind_mvlet_any(vars, prod, env, state, dyn):
    if (vars is None):
        return cons(env, dyn)
    else:
        v = head(vars)
        nm = str(xa_chk_binder_name(v))
        st0 = state[3]
        if pairp(v):
            rawt = nth(1, v)
            _v = xa_gtyp_validate_binder_type(rawt, state)
            declt = xa_gtyp_raw_eval(rawt, state[7], st0, None)
            _rc = (
                True
                if al_equal(prod, "__err__")
                else xa_gtrec_chk_binder_cast(None, declt, head(dyn), "bind binder")
            )
            _nt = (True if al_equal(prod, "__err__") else xa_nt_gchk_refined(None, declt, state, dyn))
            _c = (
                raise_err(("Type error in " + (state[0] + (": bind/mv-let binder " + (nm + (" expected " + (xa_gtyp_fmt_eval(declt, head(dyn), None) + ", got any")))))))
                if ((not al_equal(prod, "__err__")) and
                    (al_truthy(xa_gtyp_eff_cast_bad_p(declt, head(dyn))) or
                        (al_truthy(state[10]) and (not (declt is None)) and (xa_gtyp_ea_p(declt) is None))))
                else True
            )
            return xa_gtyp_bind_mvlet_any(tail(vars), prod, xa_gtyp_env_put(nm, declt, env), state, dyn)
        else:
            return xa_gtyp_bind_mvlet_any(tail(vars), prod, xa_gtyp_env_put(
                nm,
                (
                    "__unk__"
                    if (al_truthy(state[10]) and (prod is None) and (xa_gtyp_curfn_untyped_p(state) is None))
                    else None
                ),
                env
            ), state, dyn)

# Type-checks `mv-let`/`bind` binders against producer type `pt`, enforcing slot arity on typed `bind`, declared
# `-> (values ...)`, and `--strict-types` while keeping legacy untyped nil-padding semantics intact.
def xa_gtyp_bind_mvlet(vars, pt, env, state, dyn):
    dpt = xa_gtyp_deref(pt, head(dyn))
    nvars = xa_list_len(vars)
    has_ann = xa_pure_typed_binder_p(vars)
    st0 = state[3]
    strict_p = (al_bool((not (st0 is None))) and al_bool((not (xa_sb_get_val(" ?strict_tc", st0) is None))))
    if (pairp(dpt) and al_equal(head(dpt), "values")):
        ts = nth(1, dpt)
        nts = xa_list_len(ts)
        expl = al_bool((not (xa_nth_safe(2, dpt) is None)))
        if ((not al_equal(nvars, nts)) and (al_truthy(has_ann) or al_truthy(strict_p) or al_truthy(expl))):
            raise RuntimeError(("Type error in " + (state[0] + (": bind/mv-let expected " + (str(nvars) + (" values, got " + str(nts)))))))
        else:
            return xa_gtyp_bind_mvlet_slots(vars, ts, env, state, dyn)
    elif ((dpt is None) or al_equal(dpt, "__err__") or (pairp(dpt) and al_equal(head(dpt), "uv"))):
        if (al_equal(nvars, 1) and pairp(dpt) and al_equal(head(dpt), "uv") and pairp(head(vars))):
            return xa_gtyp_bind_mvlet_slots(vars, [dpt], env, state, dyn)
        else:
            return xa_gtyp_bind_mvlet_any(vars, dpt, env, state, dyn)
    elif al_equal(nvars, 1):
        return xa_gtyp_bind_mvlet_slots(vars, [dpt], env, state, dyn)
    elif (al_truthy(has_ann) or al_truthy(strict_p)):
        raise RuntimeError(("Type error in " + (state[0] + (": bind/mv-let expected " + (str(nvars) + (" values, got single value " + xa_gtyp_fmt_eval(dpt, head(dyn), None)))))))
    else:
        return xa_gtyp_bind_mvlet_slots(vars, [dpt], env, state, dyn)

# Looks up a raw signature without constructing a prefixed string at each call or function reference.
def xa_gtyp_raw_signature(nm, state):
    return xa_sb_get_val(nm, state[9])

# Infers a first-class function type `("fn" params ret [eff])` for a top-level function or builtin reference.
def xa_gtyp_fn_ref_type(nm, state, dyn):
    funs = state[1]
    ft2 = state[2]
    st0 = state[3]
    grtbl = state[5]
    frec = xa_sb_get_val(nm, funs)
    ghit = xa_gtyp_raw_signature(nm, state)
    fhit = xa_sb_get_val(nm, ft2)
    grhit0 = xa_sb_get_val(nm, grtbl)
    grw = xa_gtyp_widened_p(grhit0)
    grhit = (None if al_truthy(grw) else grhit0)
    feff = xa_gtyp_fn_cap_eff(nm, st0)
    if ((not (ghit is None)) and (not al_truthy(xa_gtyp_rawsig_untyped_p(ghit)))):
        rawps = head(ghit)
        rawret = tail(ghit)
        fntps = xa_sb_get_val((" ?gfntp:" + nm), st0)
        fneff = xa_sb_get_val((" ?gfneff:" + nm), st0)
        fr0 = xa_gtyp_fresh_from_list(fntps, None, tail(dyn))
        alltp = xa_sb_get_val(" ?all_tparams", st0)
        fr = xa_gtyp_fresh_tmap_loop([rawps, rawret], alltp, head(fr0), tail(fr0), st0)
        tmap1 = head(fr)
        gid1 = tail(fr)
        subst1 = xa_vlu_note_tmap_names(
            tmap1,
            head(xa_gtyp_eff_tp_note_ref(nm, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn))
        )
        iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, None)
        iptypes = (iptypes0 if (fneff is None) else xa_gtyp_inst_eff_ptypes(iptypes0, fneff, None))
        feff1 = (feff if (fneff is None) else xa_gtyp_eff_subst_one(feff, fneff, None, sym("erase"), None))
        if (not (rawret is None)):
            iret0 = xa_gtyp_raw_eval(rawret, tmap1, st0, None)
            iret = (iret0 if (fneff is None) else xa_gtyp_rw_eff_eval(iret0, fneff, None, sym("erase"), None))
            return cons(xa_gtyp_mk_fn(iptypes, iret, feff1), cons(subst1, gid1))
        elif (not (grhit is None)):
            ufr = xa_gtyp_fresh_uvs_eval(grhit, tmap1, None, None, gid1)
            iret = (
                nth(0, ufr)
                if (fneff is None)
                else xa_gtyp_rw_eff_eval(nth(0, ufr), fneff, None, sym("erase"), None)
            )
            return cons(xa_gtyp_mk_fn(iptypes, iret, feff1), cons(subst1, nth(2, ufr)))
        elif al_truthy(grw):
            return cons(xa_gtyp_mk_fn(iptypes, None, feff1), cons(subst1, gid1))
        else:
            rbase = (None if (fhit is None) else xa_gtyp_norm_base(tail(fhit)))
            iret = (None if al_truthy(xa_typ_stypes_generic_p(rbase, st0)) else rbase)
            return cons(xa_gtyp_mk_fn(iptypes, iret, feff1), cons(subst1, gid1))
    elif ((not (fhit is None)) and (not al_truthy(xa_gtyp_fhit_untyped_p(fhit)))):
        ptypes = xa_gtyp_norm_list(head(fhit), None)
        if (not (grhit is None)):
            ufr = xa_gtyp_fresh_uvs_eval(grhit, None, None, None, tail(dyn))
            return cons(xa_gtyp_mk_fn(ptypes, nth(0, ufr), feff), cons(head(dyn), nth(2, ufr)))
        elif al_truthy(grw):
            return cons(xa_gtyp_mk_fn(ptypes, None, feff), dyn)
        else:
            rbase = xa_gtyp_norm_base(tail(fhit))
            iret = (None if al_truthy(xa_typ_stypes_generic_p(rbase, st0)) else rbase)
            return cons(xa_gtyp_mk_fn(ptypes, iret, feff), dyn)
    elif (not (frec is None)):
        if ((not (grhit is None)) and (not al_equal(grhit, "fn"))):
            ptypes = xa_gtyp_mk_nils(nth(1, frec), None)
            ufr = xa_gtyp_fresh_uvs_eval(grhit, None, None, None, tail(dyn))
            return cons(xa_gtyp_mk_fn(ptypes, nth(0, ufr), feff), cons(head(dyn), nth(2, ufr)))
        else:
            return cons(xa_gtyp_mk_fn(xa_gtyp_mk_nils(nth(1, frec), None), None, feff), dyn)
    else:
        bi = xa_bi_name(nm)
        binfo = xa_builtin_info(bi)
        if (binfo is None):
            return cons(None, dyn)
        elif (al_truthy(state[10]) and
            (state[6] is None) and
            (al_equal(bi, "funcall") or al_equal(bi, "apply") or al_equal(bi, "spawn"))):
            raise RuntimeError(("Type error in " + (state[0] + (": cannot use higher-order builtin " + (bi + " as a first-class value under --strict-types")))))
        elif (head(binfo) < 0):
            return cons("fn", dyn)
        else:
            ar = head(binfo)
            ps = xa_gtyp_bi_arg_types(bi, ar, 0, None)
            rt = xa_gtyp_bi_ret_type(bi, ar)
            rc = xa_op_required_cap(bi)
            beff = (
                None
                if (not (xa_fncap_ho_kind(bi) is None))
                else ["eff", (0 if (rc is None) else xa_cap_one_mask(rc)), None]
            )
            return cons(xa_gtyp_mk_fn(ps, rt, beff), dyn)

# Verifies that calling a function value with declared effect `feff` is permitted by the enclosing function's declared caps and effect vars.
def xa_gtyp_chk_call_eff_allowed(callee, feff, state):
    curfn = state[0]
    st0 = state[3]
    if ((feff is None) or (st0 is None) or al_equal(curfn, "<top>") or al_truthy(state[6])):
        return True
    else:
        globs = xa_sb_get_val(" ?xfglobs", st0)
        dhit = (None if (globs is None) else xa_sb_get((" ?xd " + string_downcase(curfn)), globs))
        if (dhit is None):
            return True
        else:
            dmask = tail(dhit)
            if (not al_equal((dmask & 256), 0)):
                return True
            else:
                efdecl = xa_sb_get_val((" ?fneffdecl:" + curfn), st0)
                allowed = ["eff", dmask, efdecl]
                if al_truthy(xa_gtyp_eff_sub_p(feff, allowed)):
                    return True
                else:
                    raise RuntimeError(("Capability error in " + (curfn + (": calling " + (callee + (" requires effect " + (xa_gtyp_fmt_eff(feff) + (" not declared on " + curfn))))))))

# Effect parameters of the function being checked. They are rigid inside its body, so a call through a callback
# typed with one is charged that very variable instead of instantiating it from the call's own arguments (which
# would let `(funcall (R2-h x) pure-router)` read `x`'s `!e` as `!pure`).
def xa_gtyp_scope_evars(state):
    st0 = state[3]
    if (st0 is None):
        return None
    else:
        return xa_sb_get_val((" ?gfneff:" + state[0]), st0)

# Checks a higher-order call (`funcall`, local fn variable, or direct expression call) against a callee type: exact
# arity for every `("fn" ...)` term, argument types (fitting list/vector literals as direct calls do via
# `xa-gtyp-lit-args`), effect bounds, and bidirectional checking of literal lambda arguments. An unknown or bare `fn`
# callee checks nothing, so an argument owing a negative effect obligation is refused (`xa-gtyp-chk-any-args`), and a
# `functionp`-refined type parameter whose instance owes one is not called at all (`xa-gtyp-tp-fn-neg-chk`).
def xa_gtyp_call_fn_type(callee, ftype, arg_vals, args_orig, env, state, dyn):
    ft = xa_gtyp_deref(ftype, head(dyn))
    if ((ft is None) or al_equal(ft, "fn") or al_equal(ft, "__err__")):
        if (al_truthy(state[10]) and
            (not al_equal(ft, "__err__")) and
            al_truthy(xa_gtyp_any_typed_pid_p(arg_vals, head(dyn)))):
            raise RuntimeError(("Type error in " + (state[0] + (": cannot pass typed (pid ...) argument to untyped callable " + (callee + " under --strict-types")))))
        else:
            _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
            return cons(None, (dyn if al_equal(ft, "__err__") else xa_gtyp_chk_any_args(callee, arg_vals, state, dyn)))
    elif al_equal(xa_gtyp_tp_ref_kind(ft), "fn"):
        if (al_truthy(state[10]) and pairp(arg_vals)):
            raise RuntimeError(("Type error in " + (state[0] + (": cannot call functionp-refined type parameter " + (callee + (" of type " + (xa_gtyp_fmt_eval(ft, head(dyn), None) + " with arguments under --strict-types")))))))
        else:
            _ng = xa_gtyp_tp_fn_neg_chk(callee, ft, state, head(dyn))
            _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
            return cons(
                (xa_gtyp_tp_elem(ft, "#r") if al_truthy(state[10]) else None),
                xa_gtyp_chk_any_args(callee, arg_vals, state, dyn)
            )
    elif (pairp(ft) and al_equal(head(ft), "fn")):
        fps = nth(1, ft)
        fret = nth(2, ft)
        feff = xa_gtyp_fn_eff(ft)
        want = xa_list_len(fps)
        got = xa_list_len(arg_vals)
        if (not al_equal(want, got)):
            raise RuntimeError(("Type error in " + (state[0] + (": call to " + (callee + (" expects " + (str(want) + ((" argument, got " if al_equal(want, 1) else " arguments, got ") + str(got)))))))))
        else:
            evs = xa_gtyp_evars_minus((None if (feff is None) else nth(2, feff)), xa_gtyp_scope_evars(state), None)
            has_ev = pairp(evs)
            fps1 = (xa_gtyp_inst_eff_ptypes(fps, evs, None) if al_truthy(has_ev) else fps)
            la = xa_gtyp_lit_args(args_orig, arg_vals, fps1, env, state, dyn, None)
            dyn1 = xa_gtyp_chk_arg_pairs(callee, head(la), fps1, state, tail(la))
            _bs = xa_gtyp_chk_bot_sinks(callee, head(la), fps1, state, dyn1)
            _pe = xa_gtyp_strict_pid_chk_erasure(callee, head(la), fps1, state, dyn1)
            _sl = xa_gtyp_chk_strict_lam_args(args_orig, fps1, state, dyn1)
            dyn2 = xa_gtyp_refine_lambda_args(callee, args_orig, arg_vals, fps1, env, state, dyn1)
            emap = (
                xa_gtyp_bind_eff_work(xa_gtyp_push_eff_pairs(fps, arg_vals, None, None), evs, head(dyn2), None, None)
                if al_truthy(has_ev)
                else None
            )
            feff2 = (feff if (emap is None) else xa_gtyp_eff_subst_one(feff, evs, emap, sym("subst"), None))
            _efok = xa_gtyp_chk_call_eff_allowed(callee, feff2, state)
            fret2 = (fret if (emap is None) else xa_gtyp_rw_eff_eval(fret, evs, emap, sym("substt"), None))
            return cons(xa_vlu_widen_call_ret(xa_gtyp_resolve_eval(fret2, head(dyn2), None), cons(fret2, fps1)), dyn2)
    elif (pairp(ft) and al_equal(head(ft), "uv")):
        _sl = xa_gtyp_chk_strict_lam_args(args_orig, None, state, dyn)
        gid = tail(dyn)
        ruv = ["uv", gid]
        dyn1 = cons(head(dyn), (gid + 1))
        ur = xa_gtyp_unify_one(ft, ["fn", arg_vals, ruv], dyn1)
        if al_truthy(head(ur)):
            return cons(xa_gtyp_resolve_eval(ruv, head(tail(ur)), None), tail(ur))
        else:
            return cons(None, dyn1)
    else:
        raise RuntimeError(("Type error in " + (state[0] + (": cannot call non-function " + (callee + (" of type " + xa_gtyp_fmt_eval(ft, head(dyn), None)))))))

# Counts occurrences of an unbound unification variable `uid` across a worklist of type terms.
def xa_gtyp_count_uv(uid, stk, subst, cnt):
    if (stk is None):
        return cnt
    else:
        t0 = xa_gtyp_deref(head(stk), subst)
        rem = tail(stk)
        if (pairp(t0) and al_equal(head(t0), "uv")):
            return xa_gtyp_count_uv(uid, rem, subst, ((cnt + 1) if al_equal(nth(1, t0), uid) else cnt))
        elif (pairp(t0) and (al_equal(head(t0), "g") or al_equal(head(t0), "m"))):
            s1 = xa_rev_prepend(nth(2, t0), rem)
            lits = xa_nth_safe(3, t0)
            s2 = (xa_rev_prepend(lits, s1) if pairp(lits) else s1)
            return xa_gtyp_count_uv(uid, s2, subst, cnt)
        elif (pairp(t0) and al_equal(head(t0), "h")):
            lits = xa_nth_safe(2, t0)
            return xa_gtyp_count_uv(uid, (xa_rev_prepend(lits, rem) if pairp(lits) else rem), subst, cnt)
        elif (pairp(t0) and al_equal(head(t0), "values")):
            return xa_gtyp_count_uv(uid, xa_rev_prepend(nth(1, t0), rem), subst, cnt)
        elif al_truthy(xa_gtyp_or_p(t0)):
            return xa_gtyp_count_uv(uid, xa_rev_prepend(nth(1, t0), rem), subst, cnt)
        elif (pairp(t0) and al_equal(head(t0), "?")):
            return xa_gtyp_count_uv(uid, cons(nth(1, t0), rem), subst, cnt)
        elif (pairp(t0) and al_equal(head(t0), "u")):
            return xa_gtyp_count_uv(uid, cons(nth(1, t0), cons(nth(2, t0), rem)), subst, cnt)
        elif (pairp(t0) and al_equal(head(t0), "fn")):
            return xa_gtyp_count_uv(uid, cons(nth(2, t0), xa_rev_prepend(nth(1, t0), rem)), subst, cnt)
        elif al_truthy(xa_gtyp_vn_p(t0)):
            return xa_gtyp_count_uv(uid, cons(nth(2, t0), cons(nth(3, t0), rem)), subst, cnt)
        elif al_truthy(xa_vlin_p(t0)):
            return xa_gtyp_count_uv(uid, xa_vlu_push_vars(nth(2, t0), rem), subst, cnt)
        else:
            return xa_gtyp_count_uv(uid, rem, subst, cnt)

# Widens unconstrained, disconnected lambda-parameter UVs (count == 1) to `nil` (`any`) for gradual interop.
def xa_gtyp_clean_orphan_uvs(puvs, rparams, allterms, subst, acc):
    if ((puvs is None) or (rparams is None)):
        return reverse(acc)
    else:
        ou = head(puvs)
        rp = head(rparams)
        if (pairp(ou) and
            al_equal(head(ou), "uv") and
            pairp(rp) and
            al_equal(head(rp), "uv") and
            al_equal(nth(1, ou), nth(1, rp)) and
            al_equal(xa_gtyp_count_uv(nth(1, ou), allterms, subst, 0), 1)):
            return xa_gtyp_clean_orphan_uvs(tail(puvs), tail(rparams), allterms, subst, cons(None, acc))
        else:
            return xa_gtyp_clean_orphan_uvs(tail(puvs), tail(rparams), allterms, subst, cons(rp, acc))

# Checks whether a `(lambda ...)` expression has any unannotated parameter, returning the first such name or `nil`.
def xa_gtyp_first_untyped_param(rawps):
    if (rawps is None):
        return None
    elif al_truthy(xa_rest_marker_p(head(rawps))):
        return xa_gtyp_first_untyped_param(tail(rawps))
    elif symbolp(head(rawps)):
        return str(head(rawps))
    else:
        return xa_gtyp_first_untyped_param(tail(rawps))

# Finds the first unannotated parameter in `rawps` whose corresponding expected type in `fps` is `any` or an unbound UV.
def xa_gtyp_first_unconcrete_param(rawps, fps, subst):
    if (rawps is None):
        return None
    elif symbolp(head(rawps)):
        ft = (xa_gtyp_deref(head(fps), subst) if pairp(fps) else None)
        if ((ft is None) or (pairp(ft) and al_equal(head(ft), "uv"))):
            return str(head(rawps))
        else:
            return xa_gtyp_first_unconcrete_param(tail(rawps), (tail(fps) if pairp(fps) else None), subst)
    else:
        return xa_gtyp_first_unconcrete_param(tail(rawps), (tail(fps) if pairp(fps) else None), subst)

# Dereferences `t0` and strips one or more enclosing `("?" ...)` optional wrappers for bidirectional checking.
def xa_gtyp_unwrap_opt(t0, subst):
    d = xa_gtyp_deref(t0, subst)
    if (pairp(d) and al_equal(head(d), "?")):
        return xa_gtyp_unwrap_opt(nth(1, d), subst)
    else:
        return d

# Enforces under `--strict-types` that any inline `(lambda ...)` call argument without concrete `(fn (E ...) R)`
# expected parameter types cannot omit explicit parameter type annotations.
def xa_gtyp_chk_strict_lam_args(args_orig, exps, state, dyn):
    if ((state[10] is None) or (args_orig is None)):
        return True
    else:
        ao = head(args_orig)
        et = (xa_gtyp_unwrap_opt(head(exps), head(dyn)) if pairp(exps) else None)
        rexp = (tail(exps) if pairp(exps) else None)
        if (pairp(ao) and symbolp(head(ao)) and al_equal(str(head(ao)), "lambda") and pairp(tail(ao))):
            rawps = nth(1, ao)
            bad = (
                xa_gtyp_first_unconcrete_param(rawps, nth(1, et), head(dyn))
                if (pairp(et) and
                    al_equal(head(et), "fn") and
                    al_equal(xa_list_len(rawps), xa_list_len(nth(1, et))))
                else xa_gtyp_first_untyped_param(rawps)
            )
            if (not (bad is None)):
                raise RuntimeError(("Strict type error in " + (state[0] + (": untyped lambda parameter " + bad))))
            else:
                return xa_gtyp_chk_strict_lam_args(tail(args_orig), rexp, state, dyn)
        else:
            return xa_gtyp_chk_strict_lam_args(tail(args_orig), rexp, state, dyn)

# Unconditionally re-checks literal `(lambda ...)` call arguments against resolved expected parameter and return types
# (supporting optional typed lambda params and `-> RetType`); also re-checks branch expressions with tail lambdas.
def xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, exps, env, state, dyn):
    if ((args_orig is None) or (arg_vals is None) or (exps is None)):
        return dyn
    else:
        ao = head(args_orig)
        et = (xa_gtyp_unwrap_opt(head(exps), head(dyn)) if pairp(ao) else None)
        if (pairp(et) and
            al_equal(head(et), "fn") and
            pairp(ao) and
            symbolp(head(ao)) and
            al_equal(str(head(ao)), "lambda") and
            pairp(tail(ao)) and
            pairp(tail(tail(ao))) and
            al_equal(xa_list_len(nth(1, ao)), xa_list_len(nth(1, et)))):
            lh = xa_parse_lambda_hdr(tail(ao))
            rawps = nth(0, lh)
            hasret = nth(2, lh)
            rawret = nth(3, lh)
            lbody = nth(4, lh)
            fps = xa_gtyp_resolve_list(nth(1, et), head(dyn), None)
            fret = xa_gtyp_deref(nth(2, et), head(dyn))
            br = xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn)
            nenv = head(br)
            dyn0 = tail(br)
            if al_truthy(hasret):
                _rv = xa_gtyp_validate_body_type(rawret, state)
                declret = xa_gtyp_raw_eval(rawret, state[7], state[3], None)
                dyn1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, declret, None), state, dyn0)
                if (fret is None):
                    return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1)
                else:
                    dyn1b = (
                        (
                            lambda rb:
                                (tail(rb) if al_truthy(head(rb)) else dyn1)
                        )(xa_gtyp_strict_pid_rebind_loop([cons(declret, nth(2, et))], dyn1, 0, None))
                        if (al_truthy(state[10]) and
                            al_truthy(xa_gtyp_type_has_bare_pid_p(fret, head(dyn1))) and
                            al_truthy(xa_gtyp_type_has_typed_pid_p(declret, head(dyn1))))
                        else dyn1
                    )
                    fretb = xa_gtyp_deref(nth(2, et), head(dyn1b))
                    ur = xa_gtyp_compat_one(declret, fretb, dyn1b)
                    if (al_truthy(head(ur)) and
                        ((state[10] is None) or
                            (xa_gtyp_strict_pid_bare_erasure_loop([cons(declret, fretb)], tail(ur), 0) is None))):
                        return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, tail(ur))
                    else:
                        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected return " + (xa_gtyp_fmt_eval(fretb, head(dyn1b), None) + (", got " + xa_gtyp_fmt_eval(declret, head(dyn1b), None)))))))))
            elif ((not (fret is None)) and (not (pairp(fret) and al_equal(head(fret), "uv")))):
                if (al_truthy(state[10]) and al_truthy(xa_gtyp_type_has_bare_pid_p(fret, head(dyn0)))):
                    er = xa_gtyp_eval(xa_mac_mk_progn(lbody), nenv, None, state, dyn0)
                    tr = head(er)
                    dyn1 = tail(er)
                    if ((not (tr is None)) and
                        (not al_equal(tr, "__err__")) and
                        al_truthy(xa_gtyp_type_has_typed_pid_p(tr, head(dyn1)))):
                        rb = xa_gtyp_strict_pid_rebind_loop([cons(tr, nth(2, et))], dyn1, 0, None)
                        if al_truthy(head(rb)):
                            dyn2 = tail(rb)
                            nfret = xa_gtyp_deref(nth(2, et), head(dyn2))
                            dyn3 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, nfret, None), state, dyn2)
                            return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn3)
                        elif al_truthy(xa_gtyp_strict_pid_bare_erasure_loop([cons(tr, fret)], dyn1, 0)):
                            raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected return " + (xa_gtyp_fmt_eval(fret, head(dyn1), None) + (", got " + xa_gtyp_fmt_eval(tr, head(dyn1), None)))))))))
                        else:
                            dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, None), state, dyn1)
                            return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn2)
                    else:
                        dyn2 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, None), state, dyn1)
                        return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn2)
                else:
                    dyn1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, None), state, dyn0)
                    return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1)
            else:
                er = xa_gtyp_eval(xa_mac_mk_progn(lbody), nenv, None, state, dyn0)
                tr = head(er)
                dyn1 = tail(er)
                if ((tr is None) or al_equal(tr, "__err__") or (fret is None)):
                    return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, (
                        cons(xa_gtyp_absorb_unk_deep(fret, head(dyn1)), tail(dyn1))
                        if ((tr is None) and (not (fret is None)))
                        else dyn1
                    ))
                else:
                    ur = xa_gtyp_compat_one(tr, fret, dyn1)
                    if al_truthy(head(ur)):
                        return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, tail(ur))
                    else:
                        raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected return " + (xa_gtyp_fmt_eval(fret, head(dyn1), None) + (", got " + xa_gtyp_fmt_eval(tr, head(dyn1), None)))))))))
        elif (pairp(et) and
            al_equal(head(et), "fn") and
            pairp(ao) and
            al_truthy(xa_gtyp_tail_lambda_p([ao])) and
            al_truthy(xa_gtyp_fn_has_concrete_p(et, head(dyn)))):
            dyn1 = xa_gtyp_chk_loop([[ao, env, xa_gtyp_resolve_eval(et, head(dyn), None)]], state, dyn)
            return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn1)
        else:
            return xa_gtyp_refine_lambda_args(hn, tail(args_orig), tail(arg_vals), tail(exps), env, state, dyn)

# Rejects a parallel worker (a `pmap`/`pmap-vec`/`pfold` callable, a `par-let` thunk or a `future` body) whose type
# `wt` carries a definite effect other than `!pure`. Workers run on other threads with no capability at all, so an
# effect a worker body performs, such as the instantiated `!io` of `(dispatch r x)` on an `(Router !io)`, is an
# error rather than a charge on the enclosing function. An unknown effect is left to the capability pass.
def xa_gtyp_chk_worker_pure(hn, wt, state, dyn):
    ft = xa_gtyp_deref(wt, head(dyn))
    if (pairp(ft) and al_equal(head(ft), "fn")):
        return xa_gtyp_chk_worker_eff(hn, xa_gtyp_fn_eff(ft), state)
    elif al_truthy(xa_gtyp_or_p(ft)):
        return xa_gtyp_chk_workers_pure(hn, nth(1, ft), state, dyn)
    else:
        return True

# `xa-gtyp-chk-worker-pure` for a worker whose static effect `ef` is already known (`nil` when unknown).
def xa_gtyp_chk_worker_eff(hn, ef, state):
    if (pairp(ef) and
        al_equal(head(ef), "eff") and
        ((not al_equal(nth(1, ef), 0)) or (not (nth(2, ef) is None)))):
        raise RuntimeError(("Capability error in " + (state[0] + (": parallel worker of " + (hn + (" must be pure, got effect " + xa_gtyp_fmt_eff(ef)))))))
    else:
        return True

# Applies `xa-gtyp-chk-worker-pure` to every worker type in `wts`.
def xa_gtyp_chk_workers_pure(hn, wts, state, dyn):
    if (wts is None):
        return True
    else:
        _w = xa_gtyp_chk_worker_pure(hn, head(wts), state, dyn)
        return xa_gtyp_chk_workers_pure(hn, tail(wts), state, dyn)

# `(list T)` when `(apply vec lst)` spreads a list `lst` of element type `T` into the unshadowed `vec` builtin, else
# nil. The vector holds exactly the list's elements, so it is typed `(vec T)` rather than `any`, which a binding
# such as `((entries (vec (Route v w !e))) (apply vec routes))` could not accept for its definite effect claim.
def xa_gtyp_apply_vec_elem(args_orig, arg_vals, env, state, subst):
    if (pairp(args_orig) and
        symbolp(head(args_orig)) and
        al_equal(xa_bi_name(str(head(args_orig))), "vec") and
        al_truthy(xa_gtyp_builtin_head_p(str(head(args_orig)), env, state))):
        lt = xa_gtyp_deref(nth(1, arg_vals), subst)
        if (pairp(lt) and
            al_equal(head(lt), "g") and
            al_equal(nth(1, lt), "list") and
            al_equal(xa_list_len(nth(2, lt)), 1)):
            return [xa_gtyp_resolve_eval(head(nth(2, lt)), subst, None)]
        else:
            return None
    else:
        return None

# Result type of `(get m k)`: `any`, as for every map lookup, except that a value type `vt` making a definite effect
# claim (`xa-gtyp-eff-claim-p`), owing one (`xa-gtyp-eff-claim-neg-p`), or under `--strict-types` carrying a typed
# `(pid M)`, nominal newtype, function type, or rigid type parameter (`xa-gtyp-strict-keep-val-p`) is kept.
def xa_gtyp_get_claim_val(vt, subst):
    r = xa_gtyp_resolve_eval(vt, subst, None)
    if ((not (r is None)) and
        (al_truthy(xa_gtyp_eff_claim_p([r], subst, 0)) or
            al_truthy(xa_gtyp_eff_claim_neg_p(r, subst)) or
            al_truthy(xa_gtyp_strict_keep_val_p(r, subst)))):
        return r
    else:
        return None

# At a direct call of `hn`, a verified pure higher-order function (`" ?xsafe <hn>"` from the capability pass: its
# dynamic calls of the parameters at those indices need no `!dyn`), refuses an argument there whose function type
# trusts a parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), such as `(r (Router !pure))` or an
# unannotated lambda parameter inferred as one: `hn` calls it with values of unchecked type, so an `!io` router
# could run inside that "pure" function uncharged.
def xa_gtyp_chk_pure_ho_args(hn, arg_vals, state, dyn):
    st0 = state[3]
    globs = (None if (st0 is None) else xa_sb_get_val(" ?xfglobs", st0))
    pidxs = (None if (globs is None) else xa_sb_get_val((" ?xsafe " + string_downcase(hn)), globs))
    if (pidxs is None):
        return True
    else:
        return xa_gtyp_chk_pure_ho_idxs(hn, pidxs, arg_vals, state, dyn)

# Worker of `xa-gtyp-chk-pure-ho-args` over the dynamically called parameter indices `pidxs`.
def xa_gtyp_chk_pure_ho_idxs(hn, pidxs, arg_vals, state, dyn):
    if (pidxs is None):
        return True
    else:
        at = xa_gtyp_deref(xa_nth_safe(head(pidxs), arg_vals), head(dyn))
        if (pairp(at) and
            al_equal(head(at), "fn") and
            al_truthy(xa_gtyp_eff_claim_p(nth(1, at), head(dyn), 0))):
            raise RuntimeError(("Capability error in " + (hn + (": dynamic closure call requires !dyn when module has escaping effectful closures (argument " + (str((head(pidxs) + 1)) + (" passed in " + (state[0] + (" has type " + (xa_gtyp_fmt_eval(at, head(dyn), None) + ", whose parameter types make effect claims the dynamic call cannot check)")))))))))
        else:
            return xa_gtyp_chk_pure_ho_idxs(hn, tail(pidxs), arg_vals, state, dyn)

# Checks the arguments `avs` (source forms `aos`) of `(apply f a1 ... an xs)`, or of `(spawn f xs)`, against `f`'s
# parameter types `ps` as a direct call would (`xa-gtyp-chk-apply-each-claim`): builtin `hn` hands them over
# unchecked (`apply` types its result from `ps` themselves), so a positional argument meets the parameter it fills, and
# every element the spread list `xs` may hold meets each parameter it may fill (`xa-gtyp-chk-apply-rest-claims`).
# Returns the updated `dyn`.
def xa_gtyp_chk_apply_claims(hn, avs, aos, ps, env, state, dyn):
    if ((avs is None) or (ps is None)):
        return dyn
    elif (tail(avs) is None):
        return xa_gtyp_chk_apply_rest_claims(hn, xa_gtyp_deref(head(avs), head(dyn)), (head(aos) if pairp(aos) else None), ps, env, state, dyn)
    else:
        return xa_gtyp_chk_apply_claims(hn, tail(avs), (tail(aos) if pairp(aos) else None), tail(ps), env, state, xa_gtyp_chk_claim_arg(hn, head(avs), head(ps), state, dyn))

# Checks one argument type `ta` (nil when unknown) that builtin `hn` passes to the parameter type `tk` it fills
# (`xa-gtyp-chk-apply-each-claim`).
def xa_gtyp_chk_claim_arg(hn, ta, tk, state, dyn):
    return xa_gtyp_chk_apply_each_claim(hn, [ta], tk, state, dyn)

# `xa-gtyp-chk-apply-claims` for the spread list of type `lt` and source form `lo` against the parameters `ps` it
# fills: `nil` fills nothing, a literal `(list e1 ... en)` fills them in order (each element typed on its own), a
# `(pair A B)` fills one with `A` and the rest from `B`, a `(list E)` fills each with `E`, a heterogeneous list of
# recorded element types may put any of them anywhere, an element-less one owing obligations (slot 3) may put any of
# them or an unknown value anywhere, a union or `(? L)` may be any of its lists, and any other list holds elements of
# unknown type (a refined type parameter owing an obligation is refused there, `xa-gtyp-vecref-neg-chk`).
def xa_gtyp_chk_apply_rest_claims(hn, lt, lo, ps, env, state, dyn):
    if ((ps is None) or al_equal(lt, "nil") or al_equal(xa_gtyp_tp_ref_kind(lt), "nil")):
        return dyn
    elif al_truthy(xa_gtyp_or_p(lt)):
        return xa_gtyp_chk_apply_rest_or(hn, nth(1, lt), ps, env, state, dyn)
    elif (pairp(lt) and al_equal(head(lt), "?")):
        return xa_gtyp_chk_apply_rest_claims(hn, xa_gtyp_deref(nth(1, lt), head(dyn)), None, ps, env, state, dyn)
    elif (pairp(lo) and
        symbolp(head(lo)) and
        al_equal(xa_bi_name(str(head(lo))), "list") and
        al_truthy(xa_gtyp_builtin_head_p(str(head(lo)), env, state)) and
        al_truthy(xa_proper_list_p(lo))):
        return xa_gtyp_chk_apply_lit_claims(hn, tail(lo), ps, env, state, dyn)
    elif (pairp(lt) and al_equal(head(lt), "tp")):
        _n = (True if al_truthy(state[10]) else xa_gtyp_vecref_neg_chk(hn, lt, None, state, cons(None, dyn)))
        return xa_gtyp_chk_apply_same_claims(hn, [(xa_gtyp_tp_elem(lt, "#e") if al_truthy(state[10]) else None)], ps, state, dyn)
    elif (pairp(lt) and
        al_equal(head(lt), "g") and
        al_equal(nth(1, lt), "pair") and
        al_equal(xa_list_len(nth(2, lt)), 2)):
        dyn1 = xa_gtyp_chk_claim_arg(hn, nth(0, nth(2, lt)), head(ps), state, dyn)
        return xa_gtyp_chk_apply_rest_claims(hn, xa_gtyp_deref(nth(1, nth(2, lt)), head(dyn1)), None, tail(ps), env, state, dyn1)
    elif (pairp(lt) and
        al_equal(head(lt), "g") and
        al_equal(nth(1, lt), "list") and
        al_equal(xa_list_len(nth(2, lt)), 1)):
        return xa_gtyp_chk_apply_same_claims(hn, [head(nth(2, lt))], ps, state, dyn)
    elif (pairp(lt) and
        al_equal(head(lt), "h") and
        al_equal(nth(1, lt), "list") and
        pairp(xa_nth_safe(2, lt))):
        return xa_gtyp_chk_apply_same_claims(hn, nth(2, lt), ps, state, dyn)
    elif (pairp(lt) and al_equal(head(lt), "h") and pairp(xa_gtyp_het_obl(lt))):
        return xa_gtyp_chk_apply_same_claims(hn, cons(None, xa_gtyp_het_obl(lt)), ps, state, dyn)
    else:
        return xa_gtyp_chk_apply_same_claims(hn, [None], ps, state, dyn)

# `xa-gtyp-chk-apply-rest-claims` for each member type of a spread list union `ms`, any of which `hn` may spread.
def xa_gtyp_chk_apply_rest_or(hn, ms, ps, env, state, dyn):
    if (ms is None):
        return dyn
    else:
        return xa_gtyp_chk_apply_rest_or(hn, tail(ms), ps, env, state, xa_gtyp_chk_apply_rest_claims(hn, xa_gtyp_deref(head(ms), head(dyn)), None, ps, env, state, dyn))

# Types each element form of a literal spread list in `env` and checks it against the parameter it fills.
def xa_gtyp_chk_apply_lit_claims(hn, es, ps, env, state, dyn):
    if ((es is None) or (ps is None)):
        return dyn
    else:
        er = xa_gtyp_eval(head(es), env, None, state, dyn)
        return xa_gtyp_chk_apply_lit_claims(hn, tail(es), tail(ps), env, state, xa_gtyp_chk_claim_arg(hn, head(er), head(ps), state, tail(er)))

# Checks every possible spread-list element type in `ets` (nil when unknown) against every parameter in `ps`.
def xa_gtyp_chk_apply_same_claims(hn, ets, ps, state, dyn):
    if (ps is None):
        return dyn
    else:
        return xa_gtyp_chk_apply_same_claims(hn, ets, tail(ps), state, xa_gtyp_chk_apply_each_claim(hn, ets, head(ps), state, dyn))

# Checks the possible types `ets` (nil when unknown) of the value builtin `hn` passes to a parameter of type `tk`, as
# a direct call checks its argument. A parameter making a definite effect claim (`xa-gtyp-eff-claim-p`), or under
# `--strict-types` carrying a typed `(pid M)` protocol (`xa-gtyp-type-has-typed-pid-p`, including through generic
# struct/ADT fields) or a `fn` type (`xa-gtyp-type-has-fn-p`), is unified with each of them and raises the direct
# call's type error on a mismatch, and so is every one of them that owes a negative effect obligation
# (`xa-gtyp-eff-claim-neg-p`). Any other value is unified with the parameter in turn (`xa-gtyp-apply-soft-loop`),
# so its open variables, such as the `A` of `(def (id A) ((x A)) -> A x)`, are bound to the types they receive:
# `(apply id (list r))` then types as `r` does, never as an open variable a later use could claim as `(Router !pure)`.
def xa_gtyp_chk_apply_each_claim(hn, ets, tk, state, dyn):
    _bs = xa_gtyp_chk_apply_sinks(hn, ets, tk, state, dyn)
    sp = state[10]
    if (al_truthy(xa_gtyp_eff_claim_p([tk], head(dyn), 0)) or
        al_truthy(xa_gtyp_type_has_nt_p(tk, state[3], head(dyn))) or
        (al_truthy(sp) and
            (al_truthy(xa_gtyp_type_has_typed_pid_p(tk, head(dyn))) or
                al_truthy(xa_gtyp_type_has_fn_p(tk, head(dyn)))))):
        return xa_gtyp_chk_apply_hard_loop(hn, ets, tk, state, dyn)
    else:
        neg = xa_gtyp_apply_neg_ets(ets, head(dyn), True, None)
        dyn1 = (dyn if (neg is None) else xa_gtyp_chk_apply_hard_loop(hn, neg, tk, state, dyn))
        rest = (ets if (neg is None) else xa_gtyp_apply_neg_ets(ets, head(dyn), None, None))
        return xa_gtyp_apply_soft_loop(rest, tk, dyn1, dyn1, sp)

# The members of `ets` that owe a negative effect obligation (`want` t) or that owe none (`want` nil), in order.
def xa_gtyp_apply_neg_ets(ets, subst, want, acc):
    if (ets is None):
        return reverse(acc)
    else:
        return xa_gtyp_apply_neg_ets(tail(ets), subst, want, (
            cons(head(ets), acc)
            if al_eq(al_bool((not al_truthy(xa_gtyp_eff_claim_neg_p(head(ets), subst)))), al_bool((not al_truthy(want))))
            else acc
        ))

# Rejects a value of `ets` that builtin `hn` would pass into a bottom slot of the parameter type `tk`
# (`xa-gtyp-chk-bot-sinks`); returns nil when none does.
def xa_gtyp_chk_apply_sinks(hn, ets, tk, state, dyn):
    if (ets is None):
        return None
    else:
        _bs = xa_gtyp_chk_bot_sinks(hn, [head(ets)], [tk], state, dyn)
        return xa_gtyp_chk_apply_sinks(hn, tail(ets), tk, state, dyn)

# Worker of `xa-gtyp-chk-apply-each-claim` for a claiming, newtype, strict typed-pid, or strict function parameter `tk`.
def xa_gtyp_chk_apply_hard_loop(hn, ets, tk, state, dyn):
    if (ets is None):
        return dyn
    else:
        ta = head(ets)
        if ((ta is None) and
            al_truthy(state[10]) and
            (al_truthy(xa_gtyp_type_has_typed_pid_p(tk, head(dyn))) or
                al_truthy(xa_gtyp_type_has_fn_p(tk, head(dyn))) or
                al_truthy(xa_gtyp_type_has_nt_p(tk, state[3], head(dyn))))):
            raise RuntimeError(("Type error in " + (state[0] + (": argument to " + (hn + (" expected " + (xa_gtyp_fmt_eval(tk, head(dyn), None) + ", got any")))))))
        else:
            return xa_gtyp_chk_apply_hard_loop(hn, tail(ets), tk, state, xa_gtyp_chk_arg_pairs(hn, [ta], [tk], state, dyn))

# Worker of `xa-gtyp-chk-apply-each-claim` for a non-claiming parameter type `tk`: unifies it with each of `ets` in
# turn. Under `--strict-types`, an unknown (`nil`) or mismatching argument drops bindings made since `dyn0` and binds
# open variables of `tk` to fresh unforgeable opaque rigid types (`xa-gtyp-absorb-opaque-deep`) so `apply` never erases
# a generic or heterogeneous argument's protocol to `any`; in gradual mode, open variables absorb gradual `any`.
def xa_gtyp_apply_soft_loop(ets, tk, dyn0, dyn, strict_p):
    if (ets is None):
        return dyn
    elif (al_truthy(strict_p) and (head(ets) is None)):
        return xa_gtyp_absorb_opaque_deep(tk, cons(head(dyn0), tail(dyn)))
    else:
        ur = xa_gtyp_compat_one(head(ets), tk, dyn)
        if al_truthy(head(ur)):
            return xa_gtyp_apply_soft_loop(tail(ets), tk, dyn0, tail(ur), strict_p)
        elif al_truthy(strict_p):
            return xa_gtyp_absorb_opaque_deep(tk, cons(head(dyn0), tail(dyn)))
        else:
            return cons(xa_gtyp_absorb_unk_deep(tk, head(dyn0)), tail(dyn))

