# [Alien pure view (python) | 162 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")

# Wraps multiple forms in `progn`, returning `nil` or the single form directly when no wrapper is needed.
def xa_mac_mk_progn(xs):
    if (xs is None):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return cons(sym("progn"), xs)

# Right-folds a reversed list of test expressions into nested binary `(and ...)` forms.
def xa_mac_mk_and_loop(rxs, acc):
    if (rxs is None):
        return acc
    else:
        return xa_mac_mk_and_loop(tail(rxs), [sym("and"), head(rxs), acc])

# Conjoins pattern test expressions into nested `and` forms (`t` when empty).
def xa_mac_mk_and(xs):
    if (xs is None):
        return True
    elif (tail(xs) is None):
        return head(xs)
    else:
        rxs = reverse(xs)
        return xa_mac_mk_and_loop(tail(rxs), head(rxs))

# Checks whether any disjunct is constant `t` so `xa-mac-mk-or` can collapse the whole disjunction to `t`.
def xa_mac_has_true_p(xs):
    if (xs is None):
        return None
    elif al_eq(head(xs), True):
        return True
    else:
        return xa_mac_has_true_p(tail(xs))

# Right-folds a reversed list of test expressions into nested binary `(or ...)` forms.
def xa_mac_mk_or_loop(rxs, acc):
    if (rxs is None):
        return acc
    else:
        return xa_mac_mk_or_loop(tail(rxs), [sym("or"), head(rxs), acc])

# Disjoins pattern test expressions into nested `or` forms, collapsing to `t` if any branch is trivially true.
def xa_mac_mk_or(xs):
    if (xs is None):
        return None
    elif al_truthy(xa_mac_has_true_p(xs)):
        return True
    elif (tail(xs) is None):
        return head(xs)
    else:
        rxs = reverse(xs)
        return xa_mac_mk_or_loop(tail(rxs), head(rxs))

# Right-folds reversed `(list ...)` pattern elements into nested `(cons ... nil)` patterns.
def xa_mac_desugar_list_loop(rpats, acc):
    if (rpats is None):
        return acc
    else:
        return xa_mac_desugar_list_loop(tail(rpats), [sym("cons"), head(rpats), acc])

# Lowers a `(list p1 ... pn)` match pattern into nested `cons` patterns.
def xa_mac_desugar_list(pats):
    return xa_mac_desugar_list_loop(reverse(pats), None)

# Tests whether a pattern atom is a binding variable (excluding wildcard `_` and literals `nil`, `t`); `else`
# binds like any name, only a bare top-level `else` clause head is a catch-all (`xa-mac-norm-top-else`).
def xa_mac_pat_is_var_p(pat):
    if (symbolp(pat) is None):
        return None
    else:
        nm = string_downcase(str(pat))
        return (
            al_bool((not al_equal(nm, "_"))) and
            (al_bool((not al_equal(nm, "nil"))) and al_bool((not al_equal(nm, "t"))))
        )

# Explicit-stack walk testing whether a pattern contains any binding variables outside quoted literals.
def xa_mac_pat_has_vars_loop(stk):
    if (stk is None):
        return None
    else:
        p = head(stk)
        rem = tail(stk)
        if al_truthy(xa_mac_pat_is_var_p(p)):
            return True
        elif (pairp(p) is None):
            return xa_mac_pat_has_vars_loop(rem)
        else:
            hd = head(p)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
                return xa_mac_pat_has_vars_loop(rem)
            else:
                return xa_mac_pat_has_vars_loop(xa_rev_prepend(tail(p), rem))

# Predicate reporting whether a match pattern binds at least one variable.
def xa_mac_pat_has_vars_p(pat):
    return xa_mac_pat_has_vars_loop([pat])

# The user-form preflight reserves __xa_ binders before match expansion.
# Generated tests and projections can therefore call __xa_b_ aliases directly.
# Pairs each vector, struct, or ADT subpattern with its `__xa_b_vec-ref` projection expression.
def xa_mac_pt_vec_items(args, vs, idx, acc):
    if (args is None):
        return reverse(acc)
    else:
        return xa_mac_pt_vec_items(tail(args), vs, (idx + 1), cons(cons(head(args), [sym("__xa_b_vec-ref"), vs, idx]), acc))

# Pairs every alternative of an `or`-pattern with the same scrutinee symbol for test compilation.
def xa_mac_pt_or_items(args, vs, acc):
    if (args is None):
        return reverse(acc)
    else:
        return xa_mac_pt_or_items(tail(args), vs, cons(cons(head(args), vs), acc))

# Emits the tightest equality test (`__xa_b_null`, `__xa_b_eq` for symbols/fixnums, else `__xa_b_equal`)
# for a quote pattern.
def xa_mac_pt_quote(pat, qv, vexpr):
    if (qv is None):
        return [sym("__xa_b_null"), vexpr]
    elif (symbolp(qv) or (numberp(qv) and al_truthy(xa_fixnum_fits(qv)))):
        return [sym("__xa_b_eq"), vexpr, pat]
    else:
        return [sym("__xa_b_equal"), vexpr, pat]

# Explicit-stack continuation compiler lowering a `match` pattern to a boolean predicate over a scrutinee.
def xa_mac_pt_eval(pat, vexpr, allow_adt, kstk, stbl, gid):
    if (pat is None):
        return xa_mac_pt_cont([sym("__xa_b_null"), vexpr], allow_adt, kstk, stbl, gid)
    elif al_eq(pat, True):
        return xa_mac_pt_cont([sym("__xa_b_eq"), vexpr, [sym("quote"), True]], allow_adt, kstk, stbl, gid)
    elif numberp(pat):
        if al_truthy(xa_fixnum_fits(pat)):
            return xa_mac_pt_cont([sym("__xa_b_eq"), vexpr, pat], allow_adt, kstk, stbl, gid)
        else:
            return xa_mac_pt_cont([sym("__xa_b_equal"), vexpr, pat], allow_adt, kstk, stbl, gid)
    elif stringp(pat):
        return xa_mac_pt_cont([sym("__xa_b_equal"), vexpr, pat], allow_adt, kstk, stbl, gid)
    elif symbolp(pat):
        nm = string_downcase(str(pat))
        if al_equal(nm, "nil"):
            return xa_mac_pt_cont([sym("__xa_b_null"), vexpr], allow_adt, kstk, stbl, gid)
        elif al_equal(nm, "t"):
            return xa_mac_pt_cont([sym("__xa_b_eq"), vexpr, [sym("quote"), True]], allow_adt, kstk, stbl, gid)
        else:
            vhit = (xa_avl_get(("__data_var:" + nm), stbl) if al_truthy(allow_adt) else None)
            if (vhit is None):
                return xa_mac_pt_cont(True, allow_adt, kstk, stbl, gid)
            else:
                vrec = tail(vhit)
                nf = xa_list_len(nth(3, vrec))
                if (not al_equal(nf, 0)):
                    raise RuntimeError(("Match error: variant " + (nm + (" expects " + (str(nf) + " fields, got 0")))))
                else:
                    tagk = nth(2, vrec)
                    if symbolp(vexpr):
                        return xa_mac_pt_cont([
                            sym("and"),
                            [sym("__xa_b_vecp"), vexpr],
                            [
                                sym("and"),
                                [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vexpr], 1],
                                [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vexpr, 0], tagk]
                            ]
                        ], allow_adt, kstk, stbl, gid)
                    else:
                        gp = xa_mac_gensym(gid)
                        vs = head(gp)
                        gid1 = tail(gp)
                        hdr = [
                            sym("and"),
                            [sym("__xa_b_vecp"), vs],
                            [
                                sym("and"),
                                [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vs], 1],
                                [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vs, 0], tagk]
                            ]
                        ]
                        return xa_mac_pt_cont(hdr, allow_adt, cons([2, vs, vexpr], kstk), stbl, gid1)
    elif (pairp(pat) is None):
        return xa_mac_pt_cont([sym("__xa_b_equal"), vexpr, pat], allow_adt, kstk, stbl, gid)
    else:
        hd = head(pat)
        args = tail(pat)
        if (symbolp(hd) is None):
            raise RuntimeError("match: invalid pattern")
        else:
            hn = string_downcase(str(hd))
            if al_equal(hn, "quote"):
                if (pairp(args) and (tail(args) is None)):
                    return xa_mac_pt_cont(xa_mac_pt_quote(pat, head(args), vexpr), allow_adt, kstk, stbl, gid)
                else:
                    raise RuntimeError("Match error: quote pattern expects 1 argument")
            elif al_equal(hn, "__xa_vec_lit"):
                return xa_mac_pt_cont([sym("__xa_b_equal"), vexpr, pat], allow_adt, kstk, stbl, gid)
            elif al_equal(hn, "list"):
                return xa_mac_pt_eval(xa_mac_desugar_list(args), vexpr, allow_adt, kstk, stbl, gid)
            else:
                return xa_mac_pt_compound(hn, args, vexpr, allow_adt, kstk, stbl, gid)

# Hoists a non-symbol scrutinee into a fresh gensym before compiling compound pattern tests so it evaluates once.
def xa_mac_pt_compound(hn, args, vexpr, allow_adt, kstk, stbl, gid):
    if symbolp(vexpr):
        return xa_mac_pt_compound_sym(hn, args, vexpr, allow_adt, kstk, stbl, gid)
    else:
        gp = xa_mac_gensym(gid)
        vs = head(gp)
        gid1 = tail(gp)
        return xa_mac_pt_compound_sym(hn, args, vs, allow_adt, cons([2, vs, vexpr], kstk), stbl, gid1)

# Compiles structural predicates for `cons`, `vec`, `or`, struct, and ADT variant patterns with arity checking.
def xa_mac_pt_compound_sym(hn, args, vs, allow_adt, kstk, stbl, gid):
    if al_equal(hn, "cons"):
        if (not al_equal(xa_list_len(args), 2)):
            raise RuntimeError("match: cons pattern expects 2 args")
        else:
            p1 = head(args)
            p2 = nth(1, args)
            fr = [0, [[sym("__xa_b_pairp"), vs]], [cons(p2, [sym("__xa_b_cdr"), vs])]]
            return xa_mac_pt_eval(p1, [sym("__xa_b_car"), vs], allow_adt, cons(fr, kstk), stbl, gid)
    elif al_equal(hn, "vec"):
        k = xa_list_len(args)
        hdr = [sym("and"), [sym("__xa_b_vecp"), vs], [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vs], k]]
        if (args is None):
            return xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid)
        else:
            items = xa_mac_pt_vec_items(args, vs, 0, None)
            fr = [0, [hdr], tail(items)]
            return xa_mac_pt_eval(head(head(items)), tail(head(items)), allow_adt, cons(fr, kstk), stbl, gid)
    elif al_equal(hn, "or"):
        if (args is None):
            return xa_mac_pt_cont(None, allow_adt, kstk, stbl, gid)
        else:
            items = xa_mac_pt_or_items(args, vs, None)
            fr = [1, None, tail(items)]
            return xa_mac_pt_eval(head(head(items)), tail(head(items)), allow_adt, cons(fr, kstk), stbl, gid)
    else:
        shit = xa_avl_get(string_downcase(hn), stbl)
        if (shit is None):
            vhit = xa_avl_get(("__data_var:" + string_downcase(hn)), stbl)
            if (vhit is None):
                raise RuntimeError(("match: unknown pattern head: " + hn))
            else:
                vrec = tail(vhit)
                tagk = nth(2, vrec)
                nf = xa_list_len(nth(3, vrec))
                if (not al_equal(xa_list_len(args), nf)):
                    raise RuntimeError(("Match error: variant " + (string_downcase(hn) + (" expects " + (str(nf) + (" fields, got " + str(xa_list_len(args))))))))
                else:
                    hdr = [
                        sym("and"),
                        [sym("__xa_plain_vec_p"), vs],
                        [
                            sym("and"),
                            [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vs], (nf + 1)],
                            [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vs, 0], tagk]
                        ]
                    ]
                    if (args is None):
                        return xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid)
                    else:
                        items = xa_mac_pt_vec_items(args, vs, 1, None)
                        fr = [0, [hdr], tail(items)]
                        return xa_mac_pt_eval(head(head(items)), tail(head(items)), allow_adt, cons(fr, kstk), stbl, gid)
        else:
            tag = head(tail(shit))
            nf = tail(tail(shit))
            rhit = xa_avl_get(("__struct_raw:" + string_downcase(hn)), stbl)
            rk = (None if (rhit is None) else tail(rhit))
            if (not al_equal(xa_list_len(args), nf)):
                raise RuntimeError(("match: wrong arity for struct " + hn))
            else:
                hdr = ([sym("__xa_raw_f64_struct_p"), vs, nf, [sym("quote"), tag]] if al_eq(rk, sym("f64")) else ([sym("__xa_raw_i64_struct_p"), vs, nf, [sym("quote"), tag]] if al_eq(rk, sym("i64")) else [
                    sym("and"),
                    [sym("__xa_plain_vec_p"), vs],
                    [
                        sym("and"),
                        [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vs], (nf + 1)],
                        [sym("__xa_b_eq"), [sym("__xa_b_vec-ref"), vs, 0], [sym("quote"), tag]]
                    ]
                ]))
                if (args is None):
                    return xa_mac_pt_cont(hdr, allow_adt, kstk, stbl, gid)
                else:
                    items = xa_mac_pt_vec_items(args, vs, 1, None)
                    fr = [0, [hdr], tail(items)]
                    return xa_mac_pt_eval(head(head(items)), tail(head(items)), allow_adt, cons(fr, kstk), stbl, gid)

# Continuation handler for `xa-mac-pt-eval` combining tests with `and`, `or`, or hoisted scrutinee `let` bindings.
def xa_mac_pt_cont(val, allow_adt, kstk, stbl, gid):
    if (kstk is None):
        return cons(val, gid)
    else:
        fr = head(kstk)
        rem = tail(kstk)
        kind = head(fr)
        if al_equal(kind, 0):
            done = nth(1, fr)
            todo = nth(2, fr)
            ndone = (done if al_eq(val, True) else cons(val, done))
            if (todo is None):
                return xa_mac_pt_cont(xa_mac_mk_and(reverse(ndone)), allow_adt, rem, stbl, gid)
            else:
                nxt = head(todo)
                return xa_mac_pt_eval(head(nxt), tail(nxt), allow_adt, cons([0, ndone, tail(todo)], rem), stbl, gid)
        elif al_equal(kind, 1):
            done = nth(1, fr)
            todo = nth(2, fr)
            ndone = cons(val, done)
            if (todo is None):
                return xa_mac_pt_cont(xa_mac_mk_or(reverse(ndone)), allow_adt, rem, stbl, gid)
            else:
                nxt = head(todo)
                return xa_mac_pt_eval(head(nxt), tail(nxt), allow_adt, cons([1, ndone, tail(todo)], rem), stbl, gid)
        else:
            vs = nth(1, fr)
            vexpr = nth(2, fr)
            wrapped = (True if al_eq(val, True) else [sym("let"), [[vs, vexpr]], val])
            return xa_mac_pt_cont(wrapped, allow_adt, rem, stbl, gid)

# Pushes variable-bearing vector/struct/variant subpatterns onto the binding worklist with `__xa_b_vec-ref`
# projections.
def xa_mac_pb_push_vec(pats, vs, idx, stk):
    if (pats is None):
        return stk
    else:
        p = head(pats)
        nstk = (
            cons(cons(p, [sym("__xa_b_vec-ref"), vs, idx]), stk)
            if al_truthy(xa_mac_pat_has_vars_p(p))
            else stk
        )
        return xa_mac_pb_push_vec(tail(pats), vs, (idx - 1), nstk)

# Field read of slot `idx` (1-based) of a matched ADT variant `vname` held in `vs`. A field with a declared type
# reads through a 4-slot `(__xa_uniq nil read nil (quote (accessor type)))` marker: `xa-gtyp-eval-uniq` types the
# binder exactly like the accessor call `(<variant>-<field> vs)`, and the annotation strip drops it before codegen.
def xa_mac_adt_fld_proj(vs, idx, vname, stbl):
    proj = [sym("__xa_b_vec-ref"), vs, idx]
    vrec = (
        None
        if ((vname is None) or (symbolp(vs) is None))
        else xa_sb_get_val(("__data_var:" + vname), stbl)
    )
    fnm = (None if (vrec is None) else xa_nth_safe((idx - 1), nth(3, vrec)))
    drec = (None if (fnm is None) else xa_sb_get_val(("__data_type:" + nth(0, vrec)), stbl))
    raws = (None if (drec is None) else tail(assoc(vname, nth(5, drec))))
    rawt = (xa_nth_safe((idx - 1), raws) if pairp(raws) else 0)
    if ((fnm is None) or (rawt is None) or al_equal(rawt, 0)):
        return proj
    else:
        acc = string_to_symbol((vname + ("-" + string_downcase(str(fnm)))))
        hint = (
            None
            if (nth(4, drec) is None)
            else xa_mac_mfld_hint(rawt, nth(0, vrec), nth(4, drec), vs, stbl)
        )
        return [
            sym("__xa_uniq"),
            None,
            proj,
            None,
            [sym("quote"), ([acc, nth(0, vrec)] if (hint is None) else [acc, nth(0, vrec), hint])]
        ]

# Instantiated raw field type of a generic ADT's field for the legacy mono pass, which cannot instantiate generic
# accessors: the ADT parameters are replaced by the matched value's declared type arguments (` ?mvty:<v>`); nil when
# any parameter stays unknown or the type mentions an effect token (only the generic checker models effects).
def xa_mac_mfld_hint(rawt, tname, tps, vs, stbl):
    srt = xa_sb_get_val((" ?mvty:" + str(vs)), stbl)
    targs = (
        tail(srt)
        if (pairp(srt) and
            symbolp(head(srt)) and
            (not (head(srt) is None)) and
            al_equal(string_downcase(str(head(srt))), tname))
        else None
    )
    h = xa_mac_ty_subst_eval(rawt, tps, targs, None)
    if al_truthy(xa_mac_ty_opaque_p([h], stbl)):
        return None
    else:
        return h

# True when a raw type worklist holds an unknown (0) slot, an effect token, or a type parameter of the enclosing
# definition (a trait specialization rewrites those only inside type annotations) outside a quoted symbol.
def xa_mac_ty_opaque_p(stk, stbl):
    if (stk is None):
        return None
    elif al_equal(head(stk), 0):
        return True
    elif (symbolp(head(stk)) and
        (not (head(stk) is None)) and
        (al_equal(al_at(str(head(stk)), 0), 33) or
            al_truthy(xa_mac_fn_tparam_p(string_downcase(str(head(stk))), stbl)))):
        return True
    elif (pairp(head(stk)) and al_equal(head(head(stk)), sym("quote"))):
        return xa_mac_ty_opaque_p(tail(stk), stbl)
    elif pairp(head(stk)):
        return xa_mac_ty_opaque_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))), stbl)
    else:
        return xa_mac_ty_opaque_p(tail(stk), stbl)

# Explicit-stack substitution of ADT type parameters `tps` by `targs` at every position of a raw type (an
# unbound parameter becomes 0); quoted symbols are left alone.
def xa_mac_ty_subst_eval(rt, tps, targs, kstk):
    if (symbolp(rt) and (not (rt is None))):
        return xa_mac_ty_subst_cont(xa_mac_mat_targ_for(string_downcase(str(rt)), rt, tps, targs), tps, targs, kstk)
    elif (pairp(rt) and al_equal(head(rt), sym("quote"))):
        return xa_mac_ty_subst_cont(rt, tps, targs, kstk)
    elif pairp(rt):
        return xa_mac_ty_subst_eval(head(rt), tps, targs, cons([None, tail(rt)], kstk))
    else:
        return xa_mac_ty_subst_cont(rt, tps, targs, kstk)

# Continuation step of `xa-mac-ty-subst-eval` rebuilding each list once its elements are substituted.
def xa_mac_ty_subst_cont(val, tps, targs, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        ndone = cons(val, nth(0, fr))
        todo = nth(1, fr)
        if pairp(todo):
            return xa_mac_ty_subst_eval(head(todo), tps, targs, cons([ndone, tail(todo)], tail(kstk)))
        else:
            return xa_mac_ty_subst_cont(xa_rev_prepend(ndone, todo), tps, targs, tail(kstk))

# Records the declared raw type of a bound match value `vs` as ` ?mvty:<vs>` (from a typed scrutinee parameter or
# from a field-read marker's instantiated hint), so nested field reads can instantiate generic field types.
def xa_mac_mvty_note(vs, ve, stbl):
    spec = (xa_gtyp_mfld_spec(tail(ve)) if (pairp(ve) and al_equal(head(ve), sym("__xa_uniq"))) else None)
    if (pairp(spec) and pairp(tail(tail(spec)))):
        return xa_avl_put((" ?mvty:" + str(vs)), nth(2, spec), stbl)
    else:
        return stbl

# Pushes variable-bearing ADT variant field subpatterns (last field first) paired with typed field reads.
def xa_mac_pb_push_adt(pats, vs, idx, vname, stbl, stk):
    if (pats is None):
        return stk
    else:
        p = head(pats)
        nstk = (
            cons(cons(p, xa_mac_adt_fld_proj(vs, idx, vname, stbl)), stk)
            if al_truthy(xa_mac_pat_has_vars_p(p))
            else stk
        )
        return xa_mac_pb_push_adt(tail(pats), vs, (idx - 1), vname, stbl, nstk)

# Explicit-stack extractor producing `let*` variable bindings from a matched pattern without re-testing structure.
def xa_mac_pb_loop(stk, allow_adt, bnds, stbl, gid):
    if (stk is None):
        return cons(reverse(bnds), gid)
    else:
        top = head(stk)
        rem = tail(stk)
        p = head(top)
        ve = tail(top)
        if al_truthy((
            (
                al_bool((allow_adt is None)) or
                al_bool((xa_sb_has_p(("__data_var:" + string_downcase(str(p))), stbl) is None))
            )
            if al_truthy(xa_mac_pat_is_var_p(p))
            else None
        )):
            return xa_mac_pb_loop(rem, allow_adt, cons([p, ve], bnds), stbl, gid)
        elif (pairp(p) is None):
            return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
        else:
            hd = head(p)
            args = tail(p)
            if (symbolp(hd) is None):
                return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
            else:
                hn = string_downcase(str(hd))
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit") or al_equal(hn, "or")):
                    return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
                elif al_equal(hn, "list"):
                    return xa_mac_pb_loop(cons(cons(xa_mac_desugar_list(args), ve), rem), allow_adt, bnds, stbl, gid)
                elif (xa_mac_pat_has_vars_p(p) is None):
                    return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
                else:
                    return xa_mac_pb_compound(hn, args, ve, rem, allow_adt, bnds, stbl, gid)

# Binds a non-symbol projection expression to a gensym before destructuring its subpatterns.
def xa_mac_pb_compound(hn, args, ve, rem, allow_adt, bnds, stbl, gid):
    if symbolp(ve):
        return xa_mac_pb_compound_sym(hn, args, ve, rem, allow_adt, bnds, stbl, gid)
    else:
        gp = xa_mac_gensym(gid)
        vs = head(gp)
        gid1 = tail(gp)
        return xa_mac_pb_compound_sym(hn, args, vs, rem, allow_adt, cons([vs, ve], bnds), xa_mac_mvty_note(vs, ve, stbl), gid1)

# Dispatches subpattern binding extraction for `cons`, `vec`, struct, and ADT variant patterns.
def xa_mac_pb_compound_sym(hn, args, vs, rem, allow_adt, bnds, stbl, gid):
    if al_equal(hn, "cons"):
        p1 = head(args)
        p2 = nth(1, args)
        s1 = (cons(cons(p2, [sym("__xa_b_cdr"), vs]), rem) if al_truthy(xa_mac_pat_has_vars_p(p2)) else rem)
        s2 = (cons(cons(p1, [sym("__xa_b_car"), vs]), s1) if al_truthy(xa_mac_pat_has_vars_p(p1)) else s1)
        return xa_mac_pb_loop(s2, allow_adt, bnds, stbl, gid)
    elif al_equal(hn, "vec"):
        k = xa_list_len(args)
        s1 = xa_mac_pb_push_vec(reverse(args), vs, (k - 1), rem)
        return xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid)
    else:
        shit = xa_avl_get(string_downcase(hn), stbl)
        if (shit is None):
            vhit = xa_avl_get(("__data_var:" + string_downcase(hn)), stbl)
            if (vhit is None):
                return xa_mac_pb_loop(rem, allow_adt, bnds, stbl, gid)
            else:
                nf = xa_list_len(nth(3, tail(vhit)))
                s1 = xa_mac_pb_push_adt(reverse(args), vs, nf, string_downcase(hn), stbl, rem)
                return xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid)
        else:
            nf = tail(tail(shit))
            s1 = xa_mac_pb_push_vec(reverse(args), vs, nf, rem)
            return xa_mac_pb_loop(s1, allow_adt, bnds, stbl, gid)

# Wraps a match arm body in a `let*` for all bindings of an `or`-free pattern (no-op when no variables are bound).
def xa_mac_bind_simple(pat, vsym, allow_adt, body, stbl, gid):
    if (xa_mac_pat_has_vars_p(pat) is None):
        return cons(body, gid)
    else:
        res = xa_mac_pb_loop([cons(pat, vsym)], allow_adt, None, stbl, gid)
        bnds = head(res)
        gid1 = tail(res)
        if (bnds is None):
            return cons(body, gid1)
        else:
            return cons([sym("let*"), bnds, body], gid1)

# Rewrites a bare top-level `else` clause head to the non-binding wildcard `_` (in every `match` and
# `recv-match`); an `else` nested inside a pattern stays an ordinary binding variable.
def xa_mac_norm_top_else(pat):
    if (symbolp(pat) and (not (pat is None)) and al_equal(string_downcase(str(pat)), "else")):
        return sym("_")
    else:
        return pat

# Splits a `match` clause `(pat [:when guard] body...)` into `(pat has-guard guard body)` and validates its shape.
def xa_mac_split_match_clause(cl):
    if ((pairp(cl) is None) or (xa_mac_proper_list_p(cl) is None)):
        raise RuntimeError("Match error: invalid match clause")
    else:
        pat = xa_mac_norm_top_else(head(cl))
        crest = tail(cl)
        if (pairp(crest) and symbolp(head(crest)) and al_equal(string_downcase(str(head(crest))), ":when")):
            if (pairp(tail(crest)) is None):
                raise RuntimeError("Match error: :when expects guard expression")
            elif (pairp(tail(tail(crest))) is None):
                raise RuntimeError("Match error: missing body after :when guard")
            else:
                return [pat, True, nth(1, crest), tail(tail(crest))]
        else:
            return [pat, None, True, crest]

# Checks whether every key in a list is present in an AVL set for `or`-pattern binder equality verification.
def xa_mac_avl_subset_p(ks, b):
    if (ks is None):
        return True
    elif (xa_sb_has_p(head(ks), b) is None):
        return None
    else:
        return xa_mac_avl_subset_p(tail(ks), b)

# Tests whether two AVL variable sets contain identical keys.
def xa_mac_avl_set_eq_p(a, b):
    la = (0 if (a is None) else al_len(a))
    lb = (0 if (b is None) else al_len(b))
    if (not al_num_eq(la, lb)):
        return None
    elif al_num_eq(la, 0):
        return True
    else:
        return xa_mac_avl_subset_p(map_keys(a), b)

# Distinguishes a pattern binding variable from a nullary ADT variant constructor name.
def xa_mac_pat_var_sym_p(p, allow_adt, stbl):
    if al_truthy(xa_mac_pat_is_var_p(p)):
        if al_truthy(allow_adt):
            return al_bool((xa_sb_has_p(("__data_var:" + string_downcase(str(p))), stbl) is None))
        else:
            return True
    else:
        return None

# Collects the AVL set of variables bound by a pattern (sampling the first alternative of each `or`-pattern).
def xa_mac_pat_flat_vars_loop(stk, allow_adt, stbl, vset):
    if (stk is None):
        return vset
    else:
        p = head(stk)
        rem = tail(stk)
        if al_truthy(xa_mac_pat_var_sym_p(p, allow_adt, stbl)):
            return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, xa_avl_put(string_downcase(str(p)), str(p), vset))
        elif (pairp(p) is None):
            return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset)
        else:
            hd = head(p)
            if (symbolp(hd) is None):
                return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset)
            else:
                hn = string_downcase(str(hd))
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset)
                elif al_equal(hn, "or"):
                    if pairp(tail(p)):
                        return xa_mac_pat_flat_vars_loop(cons(head(tail(p)), rem), allow_adt, stbl, vset)
                    else:
                        return xa_mac_pat_flat_vars_loop(rem, allow_adt, stbl, vset)
                else:
                    return xa_mac_pat_flat_vars_loop(xa_rev_prepend(tail(p), rem), allow_adt, stbl, vset)

# Prepends all values for the given key list from a map/tree onto the accumulator for `xa-mac-avl-vals-stk`.
def xa_mac_avl_vals_collect(ks, tr, acc):
    if (ks is None):
        return acc
    else:
        return xa_mac_avl_vals_collect(tail(ks), tr, cons(tr.get(head(ks)), acc))

# Explicit-stack traversal returning all values stored in an AVL tree.
def xa_mac_avl_vals_stk(stk, acc):
    if (stk is None):
        return acc
    else:
        tr = head(stk)
        rem = tail(stk)
        if (tr is None):
            return xa_mac_avl_vals_stk(rem, acc)
        else:
            return xa_mac_avl_vals_stk(rem, xa_mac_avl_vals_collect(map_keys(tr), tr, acc))

# Explicit-stack scan collecting the alternative lists of every `or`-subpattern for binder consistency checks.
def xa_mac_collect_ors_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        p = head(stk)
        rem = tail(stk)
        if ((pairp(p) is None) or (symbolp(head(p)) is None)):
            return xa_mac_collect_ors_loop(rem, acc)
        else:
            hn = string_downcase(str(head(p)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_mac_collect_ors_loop(rem, acc)
            else:
                nacc = (cons(tail(p), acc) if al_equal(hn, "or") else acc)
                return xa_mac_collect_ors_loop(xa_rev_prepend(tail(p), rem), nacc)

# Verifies every remaining alternative of an `or`-pattern binds the exact same variable set as the first.
def xa_mac_check_or_alts_loop(alts, ref, allow_adt, stbl):
    if (alts is None):
        return True
    else:
        vi = xa_mac_pat_flat_vars_loop([head(alts)], allow_adt, stbl, None)
        if al_truthy(xa_mac_avl_set_eq_p(ref, vi)):
            return xa_mac_check_or_alts_loop(tail(alts), ref, allow_adt, stbl)
        else:
            raise RuntimeError("Match error: or-pattern alternatives must bind identical variables")

# Validates one `or`-pattern is a non-empty proper list whose alternatives all bind identical variables.
def xa_mac_check_one_or(args, allow_adt, stbl):
    if ((xa_mac_proper_list_p(args) is None) or (args is None)):
        raise RuntimeError("Match error: invalid or-pattern")
    else:
        ref = xa_mac_pat_flat_vars_loop([head(args)], allow_adt, stbl, None)
        return xa_mac_check_or_alts_loop(tail(args), ref, allow_adt, stbl)

# Iteratively validates all `or`-subpatterns collected from a match arm.
def xa_mac_check_or_list_loop(ors, allow_adt, stbl):
    if (ors is None):
        return True
    else:
        _ok = xa_mac_check_one_or(head(ors), allow_adt, stbl)
        return xa_mac_check_or_list_loop(tail(ors), allow_adt, stbl)

# Enforces the invariant that all alternatives of every `or`-pattern in a clause bind the same variables.
def xa_mac_check_or_vars_pat(pat, allow_adt, stbl):
    return xa_mac_check_or_list_loop(xa_mac_collect_ors_loop([pat], None), allow_adt, stbl)

# Explicit-stack scan detecting whether any `or`-subpattern binds variables.
def xa_mac_pat_has_or_vars_loop(stk, allow_adt, stbl):
    if (stk is None):
        return None
    else:
        p = head(stk)
        rem = tail(stk)
        if ((pairp(p) is None) or (symbolp(head(p)) is None)):
            return xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl)
        else:
            hn = string_downcase(str(head(p)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl)
            elif al_equal(hn, "or"):
                if (not (xa_mac_pat_flat_vars_loop([p], allow_adt, stbl, None) is None)):
                    return True
                else:
                    return xa_mac_pat_has_or_vars_loop(rem, allow_adt, stbl)
            else:
                return xa_mac_pat_has_or_vars_loop(xa_rev_prepend(tail(p), rem), allow_adt, stbl)

# Predicate deciding whether a pattern needs `or`-pattern binding distribution.
def xa_mac_pat_has_or_vars_p(pat, allow_adt, stbl):
    return xa_mac_pat_has_or_vars_loop([pat], allow_adt, stbl)

# Substitutes each alternative of a located `or`-subpattern back into its surrounding zipper context.
def xa_mac_pat_plug_or_alts(alts, ctx, acc):
    if (alts is None):
        return reverse(acc)
    else:
        return xa_mac_pat_plug_or_alts(tail(alts), ctx, cons(xa_mac_pat_plug_ctx(head(alts), ctx), acc))

# Rebuilds a pattern by zipping a replacement subpattern back through its enclosing list frames.
def xa_mac_pat_plug_ctx(val, ctx):
    if (ctx is None):
        return val
    else:
        fr = head(ctx)
        done = nth(0, fr)
        todo = nth(1, fr)
        return xa_mac_pat_plug_ctx(xa_rev_prepend(done, cons(val, todo)), tail(ctx))

# Explicit-zipper search finding the leftmost `or`-subpattern and returning its one-step distributed expansion.
def xa_mac_pat_find_or(cur, ctx, stk):
    if pairp(cur):
        hd = head(cur)
        if (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
            return xa_mac_pat_find_or_cont(cur, ctx, stk)
        elif (symbolp(hd) and al_equal(string_downcase(str(hd)), "or")):
            return xa_mac_pat_plug_or_alts(tail(cur), ctx, None)
        else:
            return xa_mac_pat_find_or(head(cur), cons([None, tail(cur)], ctx), stk)
    else:
        return xa_mac_pat_find_or_cont(cur, ctx, stk)

# Continuation step of `xa-mac-pat-find-or` moving across sibling pattern elements and ascending zipper frames.
def xa_mac_pat_find_or_cont(val, ctx, stk):
    if (ctx is None):
        return None
    else:
        fr = head(ctx)
        ndone = cons(val, nth(0, fr))
        todo = nth(1, fr)
        if pairp(todo):
            return xa_mac_pat_find_or(head(todo), cons([ndone, tail(todo)], tail(ctx)), stk)
        else:
            return xa_mac_pat_find_or_cont(reverse(ndone), tail(ctx), stk)

# Distributes nested `or`-patterns into a flat disjunct list, rejecting expansions exceeding 128 branches.
def xa_mac_pat_dist_ors(todo, done, cnt):
    if (todo is None):
        return reverse(done)
    else:
        p = head(todo)
        expanded = xa_mac_pat_find_or(p, None, None)
        if (expanded is None):
            return xa_mac_pat_dist_ors(tail(todo), cons(p, done), cnt)
        else:
            nc = (cnt + xa_list_len(expanded))
            if (nc > 128):
                raise RuntimeError("Match error: or-pattern expansion exceeds 128 branches")
            else:
                return xa_mac_pat_dist_ors(xa_append_fast(expanded, tail(todo)), done, nc)

# Converts a list of variable-name strings into symbols for multi-value `or`-pattern bindings.
def xa_mac_strs_to_syms(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_mac_strs_to_syms(tail(xs), cons(string_to_symbol(head(xs)), acc))

# Constructs a list of `n` `nil` values used as failure defaults in `mv-let` `or`-pattern matching.
def xa_mac_mk_nils(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_mac_mk_nils((n - 1), cons(None, acc))

# Builds `let` bindings unpacking matched `or`-pattern variables from a boxed vector when > 7 variables are bound.
def xa_mac_vec_pack_bnds(vsyms, pkgsym, idx, acc):
    if (vsyms is None):
        return reverse(acc)
    else:
        return xa_mac_vec_pack_bnds(tail(vsyms), pkgsym, (idx + 1), cons([head(vsyms), [sym("__xa_b_vec-ref"), pkgsym, idx]], acc))

# Generates an `if` cascade testing each `or` disjunct and returning bound variables on the first match.
def xa_mac_or_vals_loop(rdisjs, vsym, allow_adt, succ_vals, stbl, gid, acc):
    if (rdisjs is None):
        return cons(acc, gid)
    else:
        dj = head(rdisjs)
        tr = xa_mac_pt_eval(dj, vsym, allow_adt, None, stbl, gid)
        tst = head(tr)
        gid1 = tail(tr)
        br = xa_mac_bind_simple(dj, vsym, allow_adt, succ_vals, stbl, gid1)
        bexpr = head(br)
        gid2 = tail(br)
        nacc = (bexpr if al_eq(tst, True) else [sym("if"), tst, bexpr, acc])
        return xa_mac_or_vals_loop(tail(rdisjs), vsym, allow_adt, succ_vals, stbl, gid2, nacc)

# Compiles a disjunction of variable-free ADT variant field tests into a single boolean predicate.
def xa_mac_adt_or_tests(disjs, vsym, stbl, gid, acc):
    if (disjs is None):
        return cons(xa_mac_mk_or(reverse(acc)), gid)
    else:
        fr = xa_mac_adt_fields_eval(head(disjs), vsym, 1, stbl, gid, None)
        return xa_mac_adt_or_tests(tail(disjs), vsym, stbl, tail(fr), cons(head(fr), acc))

# Gives each selected pattern value a hidden slot so fallthrough retains the enclosing lexical scope.
def xa_mac_or_mv_slots(vars, gid, slots, bnds):
    if (vars is None):
        return [reverse(slots), reverse(bnds), gid]
    else:
        gp = xa_mac_gensym(gid)
        return xa_mac_or_mv_slots(tail(vars), tail(gp), cons(head(gp), slots), cons([head(vars), head(gp)], bnds))

# Projects the immutable bindings for the guard and accepted body while keeping both continuations in tail position.
def xa_mac_or_selected_arm(ok, bnds, hasg, guard, body, fallback):
    test = ([sym("if"), ok, [sym("let"), bnds, guard], None] if al_truthy(hasg) else ok)
    return [sym("if"), test, [sym("let"), bnds, body], fallback]

# Compiles a variable-bearing `or`-pattern without duplicating the arm body (`mv-let` for <= 7 vars, packed vec above).
def xa_mac_or_bind_once(disjs, vsym, allow_adt, vnames, hasg, guard, body, next_acc, stbl, gid, isadt):
    vsyms = xa_mac_strs_to_syms(vnames, None)
    if (vsyms is None):
        tr = (
            xa_mac_adt_or_tests(disjs, vsym, stbl, gid, None)
            if al_truthy(isadt)
            else xa_mac_pt_eval((head(disjs) if (tail(disjs) is None) else cons(sym("or"), disjs)), vsym, allow_adt, None, stbl, gid)
        )
        tst = head(tr)
        gid1 = tail(tr)
        ft = ((guard if al_eq(tst, True) else [sym("and"), tst, guard]) if al_truthy(hasg) else tst)
        return cons((body if al_eq(ft, True) else [sym("if"), ft, body, next_acc]), gid1)
    elif (xa_list_len(vsyms) <= 7):
        gp = xa_mac_gensym(gid)
        oksym = head(gp)
        gid1 = tail(gp)
        defvals = cons(sym("values"), xa_mac_mk_nils((xa_list_len(vsyms) + 1), None))
        succvals = cons(sym("values"), cons([sym("quote"), True], vsyms))
        mr = (
            xa_mac_adt_sub_or_vals(reverse(disjs), vsym, succvals, stbl, gid1, defvals)
            if al_truthy(isadt)
            else xa_mac_or_vals_loop(reverse(disjs), vsym, allow_adt, succvals, stbl, gid1, defvals)
        )
        slots = xa_mac_or_mv_slots(vsyms, tail(mr), None, None)
        arm = xa_mac_or_selected_arm(oksym, nth(1, slots), hasg, guard, body, next_acc)
        return cons([sym("mv-let"), cons(oksym, head(slots)), head(mr), arm], nth(2, slots))
    else:
        gp = xa_mac_gensym(gid)
        pkgsym = head(gp)
        gid1 = tail(gp)
        succpkg = cons(sym("__xa_b_vec"), cons([sym("quote"), True], vsyms))
        mr = (
            xa_mac_adt_sub_or_vals(reverse(disjs), vsym, succpkg, stbl, gid1, None)
            if al_truthy(isadt)
            else xa_mac_or_vals_loop(reverse(disjs), vsym, allow_adt, succpkg, stbl, gid1, None)
        )
        bnds = xa_mac_vec_pack_bnds(vsyms, pkgsym, 1, None)
        return cons(
            [
                sym("let"),
                [[pkgsym, head(mr)]],
                xa_mac_or_selected_arm(pkgsym, bnds, hasg, guard, body, next_acc)
            ],
            tail(mr)
        )

# Top-level pattern binder for `bind` and match arms, routing variable-bearing `or`-patterns through
# `xa-mac-or-bind-once`.
def xa_mac_pat_bind(pat, vsym, allow_adt, body, stbl, gid):
    if (xa_mac_pat_has_vars_p(pat) is None):
        return cons(body, gid)
    elif al_truthy(xa_mac_pat_has_or_vars_p(pat, allow_adt, stbl)):
        disjs = xa_mac_pat_dist_ors([pat], None, 0)
        vnames = reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([pat], allow_adt, stbl, None)], None))
        return xa_mac_or_bind_once(disjs, vsym, allow_adt, vnames, None, True, body, None, stbl, gid, None)
    else:
        return xa_mac_bind_simple(pat, vsym, allow_adt, body, stbl, gid)

# Compiles one `match` arm (plain, `:when`-guarded, or variable-bearing `or`-pattern) into an `if`/`let*` branch.
def xa_mac_match_clause_one(pat, hasg, guard, body, vsym, allow_adt, stbl, gid, next_acc):
    if (xa_mac_pat_has_or_vars_p(pat, allow_adt, stbl) is None):
        tr = xa_mac_pt_eval(pat, vsym, allow_adt, None, stbl, gid)
        tst = head(tr)
        gid1 = tail(tr)
        if (hasg is None):
            br = xa_mac_pat_bind(pat, vsym, allow_adt, body, stbl, gid1)
            bexpr = head(br)
            gid2 = tail(br)
            return cons((bexpr if al_eq(tst, True) else [sym("if"), tst, bexpr, next_acc]), gid2)
        else:
            res = xa_mac_pb_loop([cons(pat, vsym)], allow_adt, None, stbl, gid1)
            bnds = head(res)
            gid2 = tail(res)
            if (bnds is None):
                ft = (guard if al_eq(tst, True) else [sym("and"), tst, guard])
                return cons([sym("if"), ft, body, next_acc], gid2)
            else:
                gc = [sym("let*"), bnds, [sym("if"), guard, True, None]]
                ft = (gc if al_eq(tst, True) else [sym("if"), tst, gc, None])
                tb = [sym("let*"), bnds, body]
                return cons([sym("if"), ft, tb, next_acc], gid2)
    else:
        disjs = xa_mac_pat_dist_ors([pat], None, 0)
        vnames = reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([pat], allow_adt, stbl, None)], None))
        return xa_mac_or_bind_once(disjs, vsym, allow_adt, vnames, hasg, guard, body, next_acc, stbl, gid, None)

# Right-folds reversed split `match` clauses into an `if` chain while enforcing sandbox AST size caps per arm.
def xa_mac_match_scls_loop(rscls, vsym, allow_adt, stbl, gid, acc):
    if (rscls is None):
        return cons(acc, gid)
    else:
        scl = head(rscls)
        pat = nth(0, scl)
        hasg = nth(1, scl)
        guard = nth(2, scl)
        body = xa_mac_mk_progn(nth(3, scl))
        mr = xa_mac_match_clause_one(pat, hasg, guard, body, vsym, allow_adt, stbl, gid, acc)
        _chk = xa_mac_sbx_chk(head(mr), stbl)
        return xa_mac_match_scls_loop(tail(rscls), vsym, allow_adt, stbl, tail(mr), head(mr))

# Pre-parses all raw `match` clauses into `(pat has-guard guard body)` tuples.
def xa_mac_split_all_clauses(clauses, acc):
    if (clauses is None):
        return reverse(acc)
    else:
        return xa_mac_split_all_clauses(tail(clauses), cons(xa_mac_split_match_clause(head(clauses)), acc))

# Tail-recursive proper-list predicate used across `match` and ADT pattern validation.
def xa_mac_proper_list_p(xs):
    if (xs is None):
        return True
    elif pairp(xs):
        return xa_mac_proper_list_p(tail(xs))
    else:
        return None

# Explicit-stack scan finding whether a top-level pattern (including `or` branches) names an ADT variant.
def xa_mac_adt_detect_pat(stk, stbl):
    if (stk is None):
        return None
    else:
        pat = head(stk)
        rem = tail(stk)
        if (pairp(pat) and symbolp(head(pat))):
            hn = string_downcase(str(head(pat)))
            if al_equal(hn, "or"):
                return xa_mac_adt_detect_pat(xa_append_fast((tail(pat) if al_truthy(xa_mac_proper_list_p(tail(pat))) else None), rem), stbl)
            else:
                vhit = xa_avl_get(("__data_var:" + hn), stbl)
                if (vhit is None):
                    return xa_mac_adt_detect_pat(rem, stbl)
                else:
                    vrec = tail(vhit)
                    return [head(vrec), nth(5, vrec)]
        elif symbolp(pat):
            sn = string_downcase(str(pat))
            if (al_equal(sn, "_") or al_equal(sn, "else") or al_equal(sn, "t") or al_equal(sn, "nil")):
                return xa_mac_adt_detect_pat(rem, stbl)
            else:
                vhit = xa_avl_get(("__data_var:" + sn), stbl)
                if (vhit is None):
                    return xa_mac_adt_detect_pat(rem, stbl)
                else:
                    vrec = tail(vhit)
                    return [head(vrec), nth(5, vrec)]
        else:
            return xa_mac_adt_detect_pat(rem, stbl)

# Detects whether a `match` targets an ADT so exhaustiveness checking and `case` jump-table lowering can run.
def xa_mac_adt_detect(clauses, stbl):
    if (clauses is None):
        return None
    else:
        cl = head(clauses)
        hit = (xa_mac_adt_detect_pat([head(cl)], stbl) if pairp(cl) else None)
        if (hit is None):
            return xa_mac_adt_detect(tail(clauses), stbl)
        else:
            return hit

# Explicit-stack scan checking whether an ADT variant appears at any depth inside a pattern.
def xa_mac_has_any_adt_pat(stk, stbl):
    if (stk is None):
        return None
    else:
        pat = head(stk)
        rem = tail(stk)
        if (pairp(pat) and symbolp(head(pat))):
            hn = string_downcase(str(head(pat)))
            if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                return xa_mac_has_any_adt_pat(rem, stbl)
            elif (not (xa_sb_has_p(("__data_var:" + hn), stbl) is None)):
                return True
            else:
                return xa_mac_has_any_adt_pat(xa_append_fast((tail(pat) if al_truthy(xa_mac_proper_list_p(tail(pat))) else None), rem), stbl)
        elif symbolp(pat):
            sn = string_downcase(str(pat))
            if (al_equal(sn, "_") or al_equal(sn, "else") or al_equal(sn, "t") or al_equal(sn, "nil")):
                return xa_mac_has_any_adt_pat(rem, stbl)
            elif (not (xa_sb_has_p(("__data_var:" + sn), stbl) is None)):
                return True
            else:
                return xa_mac_has_any_adt_pat(rem, stbl)
        else:
            return xa_mac_has_any_adt_pat(rem, stbl)

# Reports whether any clause in a `match` mentions an ADT variant anywhere inside its pattern.
def xa_mac_has_any_adt_p(clauses, stbl):
    if (clauses is None):
        return None
    else:
        cl = head(clauses)
        if (pairp(cl) and al_truthy(xa_mac_has_any_adt_pat([head(cl)], stbl))):
            return True
        else:
            return xa_mac_has_any_adt_p(tail(clauses), stbl)

# Reports whether any parsed `recv-match` clause mentions an ADT variant anywhere inside its pattern.
def xa_mac_has_any_adt_recv(pcls, stbl):
    if (pcls is None):
        return None
    else:
        cl = head(pcls)
        if (pairp(cl) and pairp(head(cl)) and al_truthy(xa_mac_has_any_adt_pat([head(head(cl))], stbl))):
            return True
        else:
            return xa_mac_has_any_adt_recv(tail(pcls), stbl)

# Structural equality check detecting duplicate unguarded ADT variant patterns in earlier match arms.
def xa_mac_adt_pat_in_list_p(p, ps):
    if (ps is None):
        return None
    elif al_equal(p, head(ps)):
        return True
    else:
        return xa_mac_adt_pat_in_list_p(p, tail(ps))

# Checks whether an ADT variant pattern's fields are all plain variables/wildcards (no literals or nested
# constructors).
def xa_mac_adt_simple_fields_p(pats, stbl):
    if (pats is None):
        return True
    else:
        p = head(pats)
        if symbolp(p):
            nm = string_downcase(str(p))
            if (al_equal(nm, "nil") or al_equal(nm, "t")):
                return None
            elif (not (xa_sb_has_p(("__data_var:" + nm), stbl) is None)):
                return None
            else:
                return xa_mac_adt_simple_fields_p(tail(pats), stbl)
        else:
            return None

# Normalizes top-level `t`/`else` catch-all patterns in an ADT `match` to `_` before validation and
# exhaustiveness checks.
def xa_mac_adt_norm_scls(scls, acc):
    if (scls is None):
        return reverse(acc)
    else:
        scl = head(scls)
        pat = nth(0, scl)
        npat = (
            sym("_")
            if (symbolp(pat) and
                (al_equal(string_downcase(str(pat)), "t") or al_equal(string_downcase(str(pat)), "else")))
            else pat
        )
        return xa_mac_adt_norm_scls(tail(scls), cons([npat, nth(1, scl), nth(2, scl), nth(3, scl)], acc))

# Generates `let` bindings projecting each non-wildcard field of a simple ADT variant pattern via typed field reads.
def xa_mac_adt_build_bnds(pats, vsym, idx, vname, stbl, acc):
    if (pats is None):
        return reverse(acc)
    else:
        p = head(pats)
        nacc = (acc if al_equal(str(p), "_") else cons([p, xa_mac_adt_fld_proj(vsym, idx, vname, stbl)], acc))
        return xa_mac_adt_build_bnds(tail(pats), vsym, (idx + 1), vname, stbl, nacc)

# Tests whether a Maranget pattern-matrix cell is a wildcard/binding variable rather than a literal or nullary variant.
def xa_mac_mat_is_wild_p(p, stbl):
    if symbolp(p):
        sn = string_downcase(str(p))
        if al_equal(sn, "_"):
            return True
        elif (al_equal(sn, "nil") or al_equal(sn, "t")):
            return None
        else:
            return al_bool((xa_sb_has_p(("__data_var:" + sn), stbl) is None))
    else:
        return None

# Checks whether every cell in a pattern-matrix row is a wildcard, making that row unconditionally matching.
def xa_mac_mat_row_wild_p(row, stbl):
    if (row is None):
        return True
    elif al_truthy(xa_mac_mat_is_wild_p(head(row), stbl)):
        return xa_mac_mat_row_wild_p(tail(row), stbl)
    else:
        return None

# Reports whether a pattern matrix contains an all-wildcard row that satisfies exhaustiveness.
def xa_mac_mat_any_wild_row_p(rows, stbl):
    if (rows is None):
        return None
    elif al_truthy(xa_mac_mat_row_wild_p(head(rows), stbl)):
        return True
    else:
        return xa_mac_mat_any_wild_row_p(tail(rows), stbl)

# Builds `n` `_` wildcards used when specializing a wildcard cell for an `n`-ary ADT constructor.
def xa_mac_mat_mk_wilds(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_mac_mat_mk_wilds((n - 1), cons(sym("_"), acc))

# Replaces column `c` in a pattern-matrix row with a subpattern list during specialization or `or` expansion.
def xa_mac_mat_replace_col(row, c, sub, acc):
    if (row is None):
        return reverse(acc)
    elif al_equal(c, 0):
        return xa_mac_mat_replace_col(tail(row), (c - 1), sub, xa_rev_prepend(sub, acc))
    else:
        return xa_mac_mat_replace_col(tail(row), (c - 1), sub, cons(head(row), acc))

# Flattens nested `(or ...)` patterns in a matrix cell into a flat list of alternatives.
def xa_mac_mat_flat_ors(stk, acc):
    if (stk is None):
        return reverse(acc)
    else:
        p = head(stk)
        rem = tail(stk)
        if (pairp(p) and symbolp(head(p)) and al_equal(string_downcase(str(head(p))), "or")):
            return xa_mac_mat_flat_ors(xa_append_fast(tail(p), rem), acc)
        else:
            return xa_mac_mat_flat_ors(rem, cons(p, acc))

# Duplicates a pattern-matrix row once per flattened `or`-alternative at column `c`.
def xa_mac_mat_expand_col_alts(row, c, alts, acc):
    if (alts is None):
        return acc
    else:
        return xa_mac_mat_expand_col_alts(row, c, tail(alts), cons(xa_mac_mat_replace_col(row, c, [head(alts)], None), acc))

# Expands all `or`-patterns in column `c` across a pattern matrix prior to constructor specialization.
def xa_mac_mat_expand_col_rows(rows, c, acc):
    if (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        pc = nth(c, row)
        if (pairp(pc) and symbolp(head(pc)) and al_equal(string_downcase(str(head(pc))), "or")):
            alts = xa_mac_mat_flat_ors(tail(pc), None)
            return xa_mac_mat_expand_col_rows(tail(rows), c, xa_mac_mat_expand_col_alts(row, c, reverse(alts), acc))
        else:
            return xa_mac_mat_expand_col_rows(tail(rows), c, cons(row, acc))

# Checks whether column `c` of a pattern matrix contains at least one non-wildcard constructor.
def xa_mac_mat_col_has_nonwild_p(rows, c, stbl):
    if (rows is None):
        return None
    elif al_truthy(xa_mac_mat_is_wild_p(nth(c, head(rows)), stbl)):
        return xa_mac_mat_col_has_nonwild_p(tail(rows), c, stbl)
    else:
        return True

# Picks the leftmost column with a non-wildcard pattern for Maranget matrix splitting (or `-1` if all wild).
def xa_mac_mat_find_col(rows, c, ncols, stbl):
    if (c >= ncols):
        return -1
    elif al_truthy(xa_mac_mat_col_has_nonwild_p(rows, c, stbl)):
        return c
    else:
        return xa_mac_mat_find_col(rows, (c + 1), ncols, stbl)

# Tests whether a name is an explicit type parameter of the enclosing function (`(def (name tp ...) ...)`), recorded
# under "__fn_tparams" in the definition-scoped macro table.
def xa_mac_fn_tparam_p(s, stbl):
    h = (None if (stbl is None) else xa_avl_get("__fn_tparams", stbl))
    if (h is None):
        return None
    else:
        return al_bool((not (xa_sb_has_p(s, tail(h)) is None)))

# Resolves an instantiated raw (or normalized "struct:") column type to `(data-record . type-args)` for a declared
# ADT; type variables, builtins, structs and unknown instantiations (0) yield nil, an open domain.
def xa_mac_mat_resolve(rt, stbl):
    if (rt is None):
        return None
    elif symbolp(rt):
        s = string_downcase(str(rt))
        if (al_truthy(xa_all_tparams_type_p(s, stbl, None)) or al_truthy(xa_mac_fn_tparam_p(s, stbl))):
            return None
        else:
            d = xa_sb_get_val(("__data_type:" + s), stbl)
            if (d is None):
                return None
            else:
                return cons(d, None)
    elif (pairp(rt) and
        symbolp(head(rt)) and
        (not (head(rt) is None)) and
        al_truthy(xa_proper_list_p(rt))):
        d = xa_sb_get_val(("__data_type:" + string_downcase(str(head(rt)))), stbl)
        if (d is None):
            return None
        else:
            return cons(d, tail(rt))
    elif al_truthy(xa_typ_is_struct_p(rt)):
        d = xa_sb_get_val(("__data_type:" + al_sub(rt, 7, al_len(rt))), stbl)
        if (d is None):
            return None
        else:
            return cons(d, None)
    else:
        return None

# Returns the type argument bound to the ADT type parameter `s` (0 when the instantiation is unknown), or
# `rt` unchanged when `s` is not one of the ADT's parameters.
def xa_mac_mat_targ_for(s, rt, tps, targs):
    if (tps is None):
        return rt
    elif al_equal(s, head(tps)):
        if pairp(targs):
            return head(targs)
        else:
            return 0
    else:
        return xa_mac_mat_targ_for(s, rt, tail(tps), (tail(targs) if pairp(targs) else None))

# Explicit-stack substitution of an ADT's type parameters inside a raw field type, so nested generic fields
# carry the scrutinee's instantiation (an unknown parameter becomes 0, an open domain).
def xa_mac_mat_subst_eval(rt, tps, targs, kstk):
    if (symbolp(rt) and (not (rt is None))):
        return xa_mac_mat_subst_cont(xa_mac_mat_targ_for(string_downcase(str(rt)), rt, tps, targs), tps, targs, kstk)
    elif (pairp(rt) and pairp(tail(rt)) and al_truthy(xa_proper_list_p(rt))):
        return xa_mac_mat_subst_eval(head(tail(rt)), tps, targs, cons([head(rt), None, tail(tail(rt))], kstk))
    else:
        return xa_mac_mat_subst_cont(rt, tps, targs, kstk)

# Continuation step of `xa-mac-mat-subst-eval` rebuilding substituted `(Head arg...)` type applications.
def xa_mac_mat_subst_cont(val, tps, targs, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        ndone = cons(val, nth(1, fr))
        todo = nth(2, fr)
        if (todo is None):
            return xa_mac_mat_subst_cont(cons(nth(0, fr), reverse(ndone)), tps, targs, tail(kstk))
        else:
            return xa_mac_mat_subst_eval(head(todo), tps, targs, cons([nth(0, fr), ndone, tail(todo)], tail(kstk)))

# Instantiates a variant's field domains for the exhaustiveness matrix from its raw field types under the
# column's type arguments, falling back to the normalized field type when no raw type was recorded.
def xa_mac_mat_field_domains(types, raw, tps, targs, acc):
    if (types is None):
        return reverse(acc)
    else:
        return xa_mac_mat_field_domains(tail(types), (tail(raw) if pairp(raw) else None), tps, targs, cons((xa_mac_mat_subst_eval(head(raw), tps, targs, None) if pairp(raw) else head(types)), acc))

# Specializes a pattern matrix on column `c` for one ADT variant, keeping matching rows and expanding wildcards.
def xa_mac_mat_spec_rows(rows, c, vname, varity, stbl, acc):
    if (rows is None):
        return reverse(acc)
    else:
        row = head(rows)
        pc = nth(c, row)
        if al_truthy(xa_mac_mat_is_wild_p(pc, stbl)):
            nr = xa_mac_mat_replace_col(row, c, xa_mac_mat_mk_wilds(varity, None), None)
            return xa_mac_mat_spec_rows(tail(rows), c, vname, varity, stbl, cons(nr, acc))
        elif (al_truthy(vname) and
            pairp(pc) and
            symbolp(head(pc)) and
            al_equal(string_downcase(str(head(pc))), vname) and
            al_equal(xa_list_len(tail(pc)), varity)):
            nr = xa_mac_mat_replace_col(row, c, tail(pc), None)
            return xa_mac_mat_spec_rows(tail(rows), c, vname, varity, stbl, cons(nr, acc))
        elif (al_truthy(vname) and
            symbolp(pc) and
            al_equal(string_downcase(str(pc)), vname) and
            al_equal(varity, 0)):
            nr = xa_mac_mat_replace_col(row, c, None, None)
            return xa_mac_mat_spec_rows(tail(rows), c, vname, varity, stbl, cons(nr, acc))
        else:
            return xa_mac_mat_spec_rows(tail(rows), c, vname, varity, stbl, acc)

# Pushes each constructor's specialized rows with the corresponding field types.
def xa_mac_mat_push_vmeta(vmeta, drec, targs, rows, types, c, stbl, work):
    if (vmeta is None):
        return work
    else:
        vent = head(vmeta)
        raw = tail(assoc(head(vent), nth(5, drec)))
        fields = xa_mac_mat_field_domains(nth(3, vent), raw, nth(4, drec), targs, None)
        srows = xa_mac_mat_spec_rows(rows, c, head(vent), xa_list_len(fields), stbl, None)
        stypes = xa_mac_mat_replace_col(types, c, fields, None)
        return xa_mac_mat_push_vmeta(tail(vmeta), drec, targs, rows, types, c, stbl, cons(cons(srows, stypes), work))

# Proves nested ADT coverage over declared field domains using a pattern-matrix worklist.
def xa_mac_mat_exhaust_loop(work, stbl):
    if (work is None):
        return True
    else:
        rows = head(head(work))
        types = tail(head(work))
        rem = tail(work)
        if (rows is None):
            return None
        elif al_truthy(xa_mac_mat_any_wild_row_p(rows, stbl)):
            return xa_mac_mat_exhaust_loop(rem, stbl)
        else:
            c = xa_mac_mat_find_col(rows, 0, xa_list_len(types), stbl)
            erows = xa_mac_mat_expand_col_rows(rows, c, None)
            dr = xa_mac_mat_resolve(nth(c, types), stbl)
            if al_truthy(dr):
                return xa_mac_mat_exhaust_loop(xa_mac_mat_push_vmeta(nth(2, head(dr)), head(dr), tail(dr), erows, types, c, stbl, rem), stbl)
            else:
                defaults = xa_mac_mat_spec_rows(erows, c, None, 0, stbl, None)
                stypes = xa_mac_mat_replace_col(types, c, None, None)
                return xa_mac_mat_exhaust_loop(cons(cons(defaults, stypes), rem), stbl)

# Gathers unguarded field-pattern rows for one ADT variant to prove exhaustiveness of nested subpatterns.
def xa_mac_adt_ung_vrows(scls, vn, acc):
    if (scls is None):
        return reverse(acc)
    else:
        scl = head(scls)
        if al_truthy(nth(1, scl)):
            return xa_mac_adt_ung_vrows(tail(scls), vn, acc)
        else:
            subs = xa_mac_adt_collect_subs([scl], vn, None)
            return xa_mac_adt_ung_vrows(tail(scls), vn, xa_mac_adt_ung_subs_rows(subs, acc))

# Extracts field-pattern lists from collected unguarded variant sub-clauses into pattern-matrix rows.
def xa_mac_adt_ung_subs_rows(subs, acc):
    if (subs is None):
        return acc
    else:
        return xa_mac_adt_ung_subs_rows(tail(subs), cons(nth(0, head(subs)), acc))

# Declared raw type of a scrutinee naming a typed, never-rebound parameter of the enclosing definition (see
# `xa-mac-def-scope-stbl`), or nil.
def xa_mac_scrut_rawt(scrut, stbl):
    pm = (xa_sb_get_val(" ?mtparams", stbl) if (symbolp(scrut) and (not (scrut is None))) else None)
    if (pm is None):
        return None
    else:
        return xa_sb_get_val(string_downcase(str(scrut)), pm)

# Finds the declared type arguments of a scrutinee naming a typed, never-rebound parameter of the enclosing
# definition (see `xa-mac-def-scope-stbl`) whose type is the matched ADT; nil leaves type parameters open.
def xa_mac_scrut_targs(scrut, tname, stbl):
    pm = (xa_sb_get_val(" ?mtparams", stbl) if (symbolp(scrut) and (not (scrut is None))) else None)
    if (pm is None):
        return None
    else:
        rt = xa_sb_get_val(string_downcase(str(scrut)), pm)
        if (pairp(rt) and
            symbolp(head(rt)) and
            (not (head(rt) is None)) and
            al_equal(string_downcase(str(head(rt))), tname)):
            return tail(rt)
        else:
            return None

# Enforces ADT match exhaustiveness across all declared variants via direct hits or Maranget matrix solving.
# `targs` are the scrutinee's declared type arguments (nil when unknown, leaving type-parameter fields open).
def xa_mac_adt_check_exhaust(vmeta, seen, tname, scls, targs, stbl):
    if (vmeta is None):
        return True
    else:
        vn = head(head(vmeta))
        if (not (xa_sb_has_p(vn, seen) is None)):
            return xa_mac_adt_check_exhaust(tail(vmeta), seen, tname, scls, targs, stbl)
        else:
            rows = xa_mac_adt_ung_vrows(scls, vn, None)
            drec = xa_sb_get_val(("__data_type:" + tname), stbl)
            raw = tail(assoc(vn, nth(5, drec)))
            types = xa_mac_mat_field_domains(nth(3, head(vmeta)), raw, nth(4, drec), targs, None)
            if ((not (rows is None)) and al_truthy(xa_mac_mat_exhaust_loop([cons(rows, types)], stbl))):
                return xa_mac_adt_check_exhaust(tail(vmeta), seen, tname, scls, targs, stbl)
            else:
                raise RuntimeError(("Non-exhaustive match on " + (tname + (": missing variant " + vn))))

# Validates ADT `or`-pattern branches for variant membership, field arity, duplicates, and wildcard mixing.
def xa_mac_adt_or_check2(stk, tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar):
    if (stk is None):
        return [seen, seenpats, owild, ohasvar]
    else:
        p = head(stk)
        rem = tail(stk)
        if ((p is None) or (symbolp(p) and al_equal(string_downcase(str(p)), "nil"))):
            raise RuntimeError("Match error: invalid nil pattern in data match")
        elif (pairp(p) and symbolp(head(p))):
            hn = string_downcase(str(head(p)))
            fargs = tail(p)
            if (xa_mac_proper_list_p(fargs) is None):
                raise RuntimeError("Match error: invalid pattern list in data match")
            elif al_equal(hn, "or"):
                if (fargs is None):
                    raise RuntimeError("Match error: empty or-pattern in data match")
                else:
                    return xa_mac_adt_or_check2(xa_append_fast(fargs, rem), tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar)
            else:
                vhit = xa_avl_get(("__data_var:" + hn), stbl)
                if (vhit is None):
                    raise RuntimeError(("Match error: unknown variant " + hn))
                else:
                    vrec = tail(vhit)
                    vtname = head(vrec)
                    if (not al_equal(vtname, tname)):
                        raise RuntimeError(("Match error: variant " + (hn + (" does not belong to data type " + tname))))
                    else:
                        exp = xa_list_len(nth(3, vrec))
                        got = xa_list_len(fargs)
                        if (not al_equal(got, exp)):
                            raise RuntimeError(("Match error: variant " + (hn + (" expects " + (str(exp) + (" fields, got " + str(got)))))))
                        elif (not (xa_sb_has_p(hn, preseen) is None)):
                            raise RuntimeError(("Match error: duplicate pattern for variant " + hn))
                        elif ((hasg is None) and al_truthy(xa_mac_adt_pat_in_list_p(p, seenpats))):
                            raise RuntimeError(("Match error: duplicate pattern for variant " + hn))
                        else:
                            nseen = (
                                xa_avl_put(hn, True, seen)
                                if ((hasg is None) and al_truthy(xa_mac_adt_simple_fields_p(fargs, stbl)))
                                else seen
                            )
                            nspats = (seenpats if al_truthy(hasg) else cons(p, seenpats))
                            return xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, True)
        elif symbolp(p):
            sn = string_downcase(str(p))
            if al_equal(sn, "t"):
                return xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, seen, seenpats, owild, ohasvar)
            else:
                vhit = xa_avl_get(("__data_var:" + sn), stbl)
                if (vhit is None):
                    return xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, seen, seenpats, True, ohasvar)
                else:
                    vrec = tail(vhit)
                    vtname = head(vrec)
                    if (not al_equal(vtname, tname)):
                        raise RuntimeError(("Match error: variant " + (sn + (" does not belong to data type " + tname))))
                    else:
                        exp = xa_list_len(nth(3, vrec))
                        if (not al_equal(exp, 0)):
                            raise RuntimeError(("Match error: variant " + (sn + (" expects " + (str(exp) + " fields, got 0")))))
                        elif (not (xa_sb_has_p(sn, preseen) is None)):
                            raise RuntimeError(("Match error: duplicate pattern for variant " + sn))
                        elif ((hasg is None) and al_truthy(xa_mac_adt_pat_in_list_p(p, seenpats))):
                            raise RuntimeError(("Match error: duplicate pattern for variant " + sn))
                        else:
                            nseen = (seen if al_truthy(hasg) else xa_avl_put(sn, True, seen))
                            nspats = (seenpats if al_truthy(hasg) else cons(p, seenpats))
                            return xa_mac_adt_or_check2(rem, tname, stbl, hasg, preseen, nseen, nspats, owild, True)
        else:
            raise RuntimeError("Match error: invalid pattern in data match")

# Validates ADT `match` clauses (forbidding `nil`, foreign variants, duplicates, unreachable arms) and
# jump-table eligibility.
def xa_mac_adt_validate_scls(scls, tname, stbl, seen, seenpats, haswild, sawgwild, canjtbl):
    if (scls is None):
        return [seen, haswild, canjtbl]
    elif al_truthy(haswild):
        raise RuntimeError("Match error: unreachable arm after wildcard")
    else:
        scl = head(scls)
        pat = nth(0, scl)
        hasg = nth(1, scl)
        if ((pat is None) or (symbolp(pat) and al_equal(string_downcase(str(pat)), "nil"))):
            raise RuntimeError("Match error: invalid nil pattern in data match")
        elif (pairp(pat) and symbolp(head(pat))):
            hn = string_downcase(str(head(pat)))
            fargs = tail(pat)
            if (xa_mac_proper_list_p(fargs) is None):
                raise RuntimeError("Match error: invalid pattern list in data match")
            elif al_equal(hn, "or"):
                if (fargs is None):
                    raise RuntimeError("Match error: empty or-pattern in data match")
                else:
                    ores = xa_mac_adt_or_check2(fargs, tname, stbl, hasg, seen, seen, seenpats, None, None)
                    nseen = nth(0, ores)
                    nseenpats = nth(1, ores)
                    owild = nth(2, ores)
                    ohasvar = nth(3, ores)
                    nj = (None if (al_truthy(sawgwild) or (al_truthy(owild) and al_truthy(ohasvar))) else canjtbl)
                    nsgw = (sawgwild if al_truthy(sawgwild) else (owild if al_truthy(hasg) else None))
                    nhw = (True if ((hasg is None) and al_truthy(owild)) else haswild)
                    return xa_mac_adt_validate_scls(tail(scls), tname, stbl, nseen, nseenpats, nhw, nsgw, nj)
            else:
                vhit = xa_avl_get(("__data_var:" + hn), stbl)
                if (vhit is None):
                    raise RuntimeError(("Match error: unknown variant " + hn))
                else:
                    vrec = tail(vhit)
                    vtname = head(vrec)
                    if (not al_equal(vtname, tname)):
                        raise RuntimeError(("Match error: variant " + (hn + (" does not belong to data type " + tname))))
                    else:
                        exp = xa_list_len(nth(3, vrec))
                        got = xa_list_len(fargs)
                        if (not al_equal(got, exp)):
                            raise RuntimeError(("Match error: variant " + (hn + (" expects " + (str(exp) + (" fields, got " + str(got)))))))
                        elif (not (xa_sb_has_p(hn, seen) is None)):
                            raise RuntimeError(("Match error: duplicate pattern for variant " + hn))
                        elif ((hasg is None) and al_truthy(xa_mac_adt_pat_in_list_p(pat, seenpats))):
                            raise RuntimeError(("Match error: duplicate pattern for variant " + hn))
                        else:
                            nj = (None if al_truthy(sawgwild) else canjtbl)
                            nseen = (
                                xa_avl_put(hn, True, seen)
                                if ((hasg is None) and al_truthy(xa_mac_adt_simple_fields_p(fargs, stbl)))
                                else seen
                            )
                            nspats = (seenpats if al_truthy(hasg) else cons(pat, seenpats))
                            return xa_mac_adt_validate_scls(tail(scls), tname, stbl, nseen, nspats, haswild, sawgwild, nj)
        elif symbolp(pat):
            sn = string_downcase(str(pat))
            if (al_equal(sn, "_") or al_equal(sn, "else") or al_equal(sn, "t")):
                if al_truthy(hasg):
                    return xa_mac_adt_validate_scls(tail(scls), tname, stbl, seen, seenpats, haswild, True, canjtbl)
                else:
                    return xa_mac_adt_validate_scls(tail(scls), tname, stbl, seen, seenpats, True, sawgwild, canjtbl)
            else:
                vhit = xa_avl_get(("__data_var:" + sn), stbl)
                if (vhit is None):
                    if al_truthy(hasg):
                        return xa_mac_adt_validate_scls(tail(scls), tname, stbl, seen, seenpats, haswild, True, canjtbl)
                    else:
                        return xa_mac_adt_validate_scls(tail(scls), tname, stbl, seen, seenpats, True, sawgwild, canjtbl)
                else:
                    vrec = tail(vhit)
                    vtname = head(vrec)
                    if (not al_equal(vtname, tname)):
                        raise RuntimeError(("Match error: variant " + (sn + (" does not belong to data type " + tname))))
                    else:
                        exp = xa_list_len(nth(3, vrec))
                        if (not al_equal(exp, 0)):
                            raise RuntimeError(("Match error: variant " + (sn + (" expects " + (str(exp) + " fields, got 0")))))
                        elif (not (xa_sb_has_p(sn, seen) is None)):
                            raise RuntimeError(("Match error: duplicate pattern for variant " + sn))
                        elif ((hasg is None) and al_truthy(xa_mac_adt_pat_in_list_p(pat, seenpats))):
                            raise RuntimeError(("Match error: duplicate pattern for variant " + sn))
                        else:
                            nj = (None if al_truthy(sawgwild) else canjtbl)
                            nseen = (seen if al_truthy(hasg) else xa_avl_put(sn, True, seen))
                            nspats = (seenpats if al_truthy(hasg) else cons(pat, seenpats))
                            return xa_mac_adt_validate_scls(tail(scls), tname, stbl, nseen, nspats, haswild, sawgwild, nj)
        else:
            raise RuntimeError("Match error: invalid pattern in data match")

# Checks whether a top-level ADT pattern (or any `or` branch inside it) acts as a wildcard catch-all.
def xa_mac_adt_pat_has_wild_loop(stk, stbl):
    if (stk is None):
        return None
    else:
        p = head(stk)
        rem = tail(stk)
        if symbolp(p):
            sn = string_downcase(str(p))
            if (al_equal(sn, "_") or
                al_equal(sn, "else") or
                al_equal(sn, "t") or
                (xa_sb_has_p(("__data_var:" + sn), stbl) is None)):
                return True
            else:
                return xa_mac_adt_pat_has_wild_loop(rem, stbl)
        elif (pairp(p) and symbolp(head(p)) and al_equal(string_downcase(str(head(p))), "or")):
            return xa_mac_adt_pat_has_wild_loop(xa_append_fast(tail(p), rem), stbl)
        else:
            return xa_mac_adt_pat_has_wild_loop(rem, stbl)

# Splits ADT `match` clauses at the first wildcard into leading variant arms (for `case`) and trailing fallbacks.
def xa_mac_adt_split_wilds(scls, stbl, vacc):
    if (scls is None):
        return cons(reverse(vacc), None)
    else:
        scl = head(scls)
        if al_truthy(xa_mac_adt_pat_has_wild_loop([nth(0, scl)], stbl)):
            return cons(reverse(vacc), scls)
        else:
            return xa_mac_adt_split_wilds(tail(scls), stbl, cons(scl, vacc))

# Flattens an `or`-pattern in an ADT arm and extracts field sub-clauses belonging to one variant.
def xa_mac_adt_collect_sub_or(alts, vname, hasg, guard, body, acc):
    if (alts is None):
        return acc
    else:
        p = head(alts)
        if (pairp(p) and symbolp(head(p)) and al_equal(string_downcase(str(head(p))), "or")):
            return xa_mac_adt_collect_sub_or(xa_append_fast(tail(p), tail(alts)), vname, hasg, guard, body, acc)
        elif (pairp(p) and symbolp(head(p)) and al_equal(string_downcase(str(head(p))), vname)):
            return xa_mac_adt_collect_sub_or(tail(alts), vname, hasg, guard, body, cons([tail(p), hasg, guard, body], acc))
        elif (symbolp(p) and al_equal(string_downcase(str(p)), vname)):
            return xa_mac_adt_collect_sub_or(tail(alts), vname, hasg, guard, body, cons([None, hasg, guard, body], acc))
        else:
            return xa_mac_adt_collect_sub_or(tail(alts), vname, hasg, guard, body, acc)

# Collects all variant-prefix sub-clauses matching a specific ADT variant name.
def xa_mac_adt_collect_subs(vcls, vname, acc):
    if (vcls is None):
        return reverse(acc)
    else:
        scl = head(vcls)
        pat = nth(0, scl)
        hasg = nth(1, scl)
        guard = nth(2, scl)
        body = nth(3, scl)
        if (pairp(pat) and symbolp(head(pat))):
            hn = string_downcase(str(head(pat)))
            if al_equal(hn, "or"):
                return xa_mac_adt_collect_subs(tail(vcls), vname, xa_mac_adt_collect_sub_or(tail(pat), vname, hasg, guard, body, acc))
            elif al_equal(hn, vname):
                return xa_mac_adt_collect_subs(tail(vcls), vname, cons([tail(pat), hasg, guard, body], acc))
            else:
                return xa_mac_adt_collect_subs(tail(vcls), vname, acc)
        elif (symbolp(pat) and al_equal(string_downcase(str(pat)), vname)):
            return xa_mac_adt_collect_subs(tail(vcls), vname, cons([None, hasg, guard, body], acc))
        else:
            return xa_mac_adt_collect_subs(tail(vcls), vname, acc)

# Compiles conjunctive field-pattern predicates for an ADT variant arm over `__xa_b_vec-ref` slots starting at 1.
def xa_mac_adt_fields_eval(fargs, vsym, idx, stbl, gid, tests):
    if (fargs is None):
        return cons(xa_mac_mk_and(reverse(tests)), gid)
    else:
        tr = xa_mac_pt_eval(head(fargs), [sym("__xa_b_vec-ref"), vsym, idx], True, None, stbl, gid)
        ntests = (tests if al_eq(head(tr), True) else cons(head(tr), tests))
        return xa_mac_adt_fields_eval(tail(fargs), vsym, (idx + 1), stbl, tail(tr), ntests)

# Pushes variable-bearing ADT field subpatterns onto the binding worklist paired with typed field reads.
def xa_mac_adt_fields_push(fargs, vsym, idx, vname, stbl, stk):
    if (fargs is None):
        return stk
    else:
        fa = head(fargs)
        nstk = (
            cons(cons(fa, xa_mac_adt_fld_proj(vsym, idx, vname, stbl)), stk)
            if al_truthy(xa_mac_pat_has_vars_p(fa))
            else stk
        )
        return xa_mac_adt_fields_push(tail(fargs), vsym, (idx + 1), vname, stbl, nstk)

# Extracts `let*` variable bindings for all fields of the matched ADT variant that `xa-mac-adt-build-arms`
# records under `" ?mvar"`.
def xa_mac_adt_fields_bnds(fargs, vsym, stbl, gid):
    stk = reverse(xa_mac_adt_fields_push(fargs, vsym, 1, xa_sb_get_val(" ?mvar", stbl), stbl, None))
    if (stk is None):
        return cons(None, gid)
    else:
        return xa_mac_pb_loop(stk, True, None, stbl, gid)

# Checks whether any field pattern of an ADT variant arm contains a variable-bearing `or`-pattern.
def xa_mac_adt_fields_has_or_vars_p(fargs, stbl):
    if (fargs is None):
        return None
    elif al_truthy(xa_mac_pat_has_or_vars_p(head(fargs), True, stbl)):
        return True
    else:
        return xa_mac_adt_fields_has_or_vars_p(tail(fargs), stbl)

# Compiles one `or`-free ADT variant sub-clause (with optional `:when` guard) into a conditional branch.
def xa_mac_adt_sub_one_flat(fargs, hasg, guard, body, vsym, stbl, gid, next_acc):
    fr = xa_mac_adt_fields_eval(fargs, vsym, 1, stbl, gid, None)
    tst = head(fr)
    gid1 = tail(fr)
    br = xa_mac_adt_fields_bnds(fargs, vsym, stbl, gid1)
    bnds = head(br)
    gid2 = tail(br)
    if (hasg is None):
        bexpr = (body if (bnds is None) else [sym("let*"), bnds, body])
        return cons((bexpr if al_eq(tst, True) else [sym("if"), tst, bexpr, next_acc]), gid2)
    elif (bnds is None):
        ft = (guard if al_eq(tst, True) else [sym("and"), tst, guard])
        return cons([sym("if"), ft, body, next_acc], gid2)
    else:
        gc = [sym("let*"), bnds, [sym("if"), guard, True, None]]
        ft = (gc if al_eq(tst, True) else [sym("if"), tst, gc, None])
        tb = [sym("let*"), bnds, body]
        return cons([sym("if"), ft, tb, next_acc], gid2)

# Builds an `if` cascade over distributed ADT field-pattern disjuncts returning matched bindings on first hit.
def xa_mac_adt_sub_or_vals(rfpats, vsym, succ_vals, stbl, gid, acc):
    if (rfpats is None):
        return cons(acc, gid)
    else:
        fa = head(rfpats)
        fr = xa_mac_adt_fields_eval(fa, vsym, 1, stbl, gid, None)
        tst = head(fr)
        gid1 = tail(fr)
        br = xa_mac_adt_fields_bnds(fa, vsym, stbl, gid1)
        bnds = head(br)
        gid2 = tail(br)
        bexpr = (succ_vals if (bnds is None) else [sym("let*"), bnds, succ_vals])
        nacc = (bexpr if al_eq(tst, True) else [sym("if"), tst, bexpr, acc])
        return xa_mac_adt_sub_or_vals(tail(rfpats), vsym, succ_vals, stbl, gid2, nacc)

# Strips the temporary `__xa_flds` wrapper symbol from distributed ADT field-list disjuncts.
def xa_mac_adt_sub_disj_args(fdisjs, acc):
    if (fdisjs is None):
        return reverse(acc)
    else:
        return xa_mac_adt_sub_disj_args(tail(fdisjs), cons(tail(head(fdisjs)), acc))

# Lowers one ADT variant sub-clause, routing variable-bearing field `or`-patterns through `xa-mac-or-bind-once`.
def xa_mac_adt_sub_one(fargs, hasg, guard, body, vsym, stbl, gid, next_acc):
    if (xa_mac_adt_fields_has_or_vars_p(fargs, stbl) is None):
        return xa_mac_adt_sub_one_flat(fargs, hasg, guard, body, vsym, stbl, gid, next_acc)
    else:
        fpat = cons(sym("__xa_flds"), fargs)
        fdisjs = xa_mac_adt_sub_disj_args(xa_mac_pat_dist_ors([fpat], None, 0), None)
        vnames = reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop(fargs, True, stbl, None)], None))
        return xa_mac_or_bind_once(fdisjs, vsym, True, vnames, hasg, guard, body, next_acc, stbl, gid, True)

# Bounded AST node counter. Walk each cdr spine directly and queue only nested pair heads.
def xa_mac_count_nodes_spine(e, stk, cnt, maxcnt):
    if (cnt > maxcnt):
        return cnt
    elif (not pairp(e)):
        return xa_mac_count_nodes_lim(stk, (cnt + 1), maxcnt)
    elif pairp(head(e)):
        return xa_mac_count_nodes_spine(tail(e), cons(head(e), stk), (cnt + 1), maxcnt)
    else:
        return xa_mac_count_nodes_spine(tail(e), stk, (cnt + 2), maxcnt)

# Bounded explicit-stack AST node counter used to short-circuit sandbox size checks.
def xa_mac_count_nodes_lim(stk, cnt, maxcnt):
    if (stk is None):
        return cnt
    elif (cnt > maxcnt):
        return cnt
    else:
        return xa_mac_count_nodes_spine(head(stk), tail(stk), cnt, maxcnt)

# Enforces the sandbox expansion size limit (`__sbx_nodelim`) to block exponential macro-expansion bombs.
def xa_mac_sbx_chk(expr, stbl):
    hit = xa_avl_get("__sbx_nodelim", stbl)
    if (hit is None):
        return True
    else:
        lim = tail(hit)
        if (xa_mac_count_nodes_lim([expr], 0, lim) > lim):
            raise RuntimeError("Sandbox error: expanded expression too large")
        else:
            return True

# Right-folds multiple sub-clauses for the same ADT variant into a fallback chain ending at `elsebody`.
def xa_mac_adt_subchain_loop(rsubs, vsym, stbl, gid, acc):
    if (rsubs is None):
        return cons(acc, gid)
    else:
        sc = head(rsubs)
        fargs = nth(0, sc)
        hasg = nth(1, sc)
        guard = nth(2, sc)
        body = xa_mac_mk_progn(nth(3, sc))
        sr = xa_mac_adt_sub_one(fargs, hasg, guard, body, vsym, stbl, gid, acc)
        _chk = xa_mac_sbx_chk(head(sr), stbl)
        return xa_mac_adt_subchain_loop(tail(rsubs), vsym, stbl, tail(sr), head(sr))

# Emits `case` jump-table arms per ADT variant with runtime arity-corruption guards and fast direct `let` bindings.
def xa_mac_adt_build_arms(vmeta, vcls, vsym, stbl, elsebody, gid, arms):
    if (vmeta is None):
        return cons(reverse(arms), gid)
    else:
        vent = head(vmeta)
        vname = nth(0, vent)
        tagk = nth(1, vent)
        exp = xa_list_len(nth(2, vent))
        subs = xa_mac_adt_collect_subs(vcls, vname, None)
        if (subs is None):
            return xa_mac_adt_build_arms(tail(vmeta), vcls, vsym, stbl, elsebody, gid, arms)
        else:
            s0 = head(subs)
            if ((tail(subs) is None) and
                (nth(1, s0) is None) and
                al_truthy(xa_mac_adt_simple_fields_p(nth(0, s0), stbl))):
                bnds = xa_mac_adt_build_bnds(nth(0, s0), vsym, 1, vname, stbl, None)
                bexpr = xa_mac_mk_progn(nth(3, s0))
                armbody0 = (bexpr if (bnds is None) else [sym("let"), bnds, bexpr])
                armbody = [
                    sym("if"),
                    [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], (exp + 1)],
                    armbody0,
                    [sym("__xa_b_error"), "Match error: corrupted ADT arity"]
                ]
                arm = [[tagk], armbody]
                return xa_mac_adt_build_arms(tail(vmeta), vcls, vsym, stbl, elsebody, gid, cons(arm, arms))
            else:
                cr = xa_mac_adt_subchain_loop(reverse(subs), vsym, xa_avl_put(" ?mvar", vname, stbl), gid, elsebody)
                armbody = [
                    sym("if"),
                    [sym("__xa_b_fx="), [sym("__xa_b_vec-len"), vsym], (exp + 1)],
                    head(cr),
                    [sym("__xa_b_error"), "Match error: corrupted ADT arity"]
                ]
                arm = [[tagk], armbody]
                return xa_mac_adt_build_arms(tail(vmeta), vcls, vsym, stbl, elsebody, tail(cr), cons(arm, arms))

# Pushes `or`-pattern alternatives onto the duplicate-variable checker worklist, capping expansion at 64 branches.
def xa_mac_pat_dup_push_or(args, rem, seen, alts, brcnt):
    if (args is None):
        return cons(alts, brcnt)
    else:
        nb = (brcnt + 1)
        if (nb > 64):
            raise RuntimeError("Match error: pattern or-expansion limit exceeded")
        else:
            return xa_mac_pat_dup_push_or(tail(args), rem, seen, cons(cons(cons(head(args), rem), seen), alts), nb)

# Explicit-stack checker verifying no match pattern binds the same variable twice along any `or` path.
def xa_mac_pat_dup_loop(stk, seen, alts, allow_adt, stbl, brcnt, orsteps, steps):
    if (steps > 65536):
        raise RuntimeError("Match pattern complexity limit exceeded")
    else:
        nsteps = (steps + 1)
        if (stk is None):
            if (alts is None):
                return True
            else:
                nx = head(alts)
                return xa_mac_pat_dup_loop(head(nx), tail(nx), tail(alts), allow_adt, stbl, brcnt, orsteps, nsteps)
        else:
            p = head(stk)
            rem = tail(stk)
            if al_truthy((
                (
                    al_bool((xa_sb_has_p(("__data_var:" + string_downcase(str(p))), stbl) is None))
                    if al_truthy(allow_adt)
                    else True
                )
                if al_truthy(xa_mac_pat_is_var_p(p))
                else None
            )):
                nm = str(p)
                low = string_downcase(nm)
                if (not (xa_sb_has_p(low, seen) is None)):
                    raise RuntimeError(("Match error: duplicate pattern variable " + nm))
                else:
                    return xa_mac_pat_dup_loop(rem, xa_avl_put(low, True, seen), alts, allow_adt, stbl, brcnt, orsteps, nsteps)
            elif (pairp(p) is None):
                return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
            else:
                hd = head(p)
                if (symbolp(hd) is None):
                    return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
                else:
                    hn = string_downcase(str(hd))
                    if (xa_proper_list_p(tail(p)) is None):
                        raise RuntimeError(("match: invalid or pattern" if al_equal(hn, "or") else "match: invalid pattern list"))
                    elif al_equal(hn, "quote"):
                        if (pairp(tail(p)) and (tail(tail(p)) is None)):
                            return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
                        else:
                            raise RuntimeError("Match error: quote pattern expects 1 argument")
                    elif al_equal(hn, "__xa_vec_lit"):
                        return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)
                    elif al_equal(hn, "or"):
                        nos = (orsteps + 1)
                        if (nos > 512):
                            raise RuntimeError("Match error: pattern or-expansion limit exceeded")
                        elif (tail(p) is None):
                            return xa_mac_pat_dup_loop(rem, seen, alts, allow_adt, stbl, brcnt, nos, nsteps)
                        else:
                            pr = xa_mac_pat_dup_push_or(tail(tail(p)), rem, seen, alts, brcnt)
                            return xa_mac_pat_dup_loop(cons(head(tail(p)), rem), seen, head(pr), allow_adt, stbl, tail(pr), nos, nsteps)
                    else:
                        return xa_mac_pat_dup_loop(xa_rev_prepend(tail(p), rem), seen, alts, allow_adt, stbl, brcnt, orsteps, nsteps)

# Enforces duplicate-variable and `or`-variable-consistency invariants across every clause of a `match`.
def xa_mac_check_clause_dups(scls, allow_adt, stbl):
    if (scls is None):
        return True
    else:
        cl = head(scls)
        _ok = (xa_mac_pat_dup_loop([head(cl)], None, None, allow_adt, stbl, 1, 0, 0) if pairp(cl) else True)
        _orok = (xa_mac_check_or_vars_pat(head(cl), allow_adt, stbl) if pairp(cl) else True)
        return xa_mac_check_clause_dups(tail(scls), allow_adt, stbl)

# Tests whether an ADT `or`-pattern spans more than one variant, disabling single-variant `case` grouping.
def xa_mac_adt_or_multi_p(alts, seen):
    if (alts is None):
        return None
    else:
        p = head(alts)
        if (pairp(p) and symbolp(head(p))):
            hn = string_downcase(str(head(p)))
            if al_equal(hn, "or"):
                return xa_mac_adt_or_multi_p(xa_append_fast(tail(p), tail(alts)), seen)
            elif (seen is None):
                return xa_mac_adt_or_multi_p(tail(alts), hn)
            elif al_equal(hn, seen):
                return xa_mac_adt_or_multi_p(tail(alts), seen)
            else:
                return True
        elif symbolp(p):
            sn = string_downcase(str(p))
            if (seen is None):
                return xa_mac_adt_or_multi_p(tail(alts), sn)
            elif al_equal(sn, seen):
                return xa_mac_adt_or_multi_p(tail(alts), seen)
            else:
                return True
        else:
            return True

# Forces sequential lowering when grouping an OR arm by tag could change its guard or alternative order.
def xa_mac_adt_needs_sequential_or_p(vcls, stbl):
    if (vcls is None):
        return None
    else:
        pat = nth(0, head(vcls))
        if (pairp(pat) and symbolp(head(pat)) and al_equal(string_downcase(str(head(pat))), "or")):
            if (al_truthy(nth(1, head(vcls))) or al_truthy(xa_mac_adt_or_multi_p(tail(pat), None))):
                return True
            else:
                return xa_mac_adt_needs_sequential_or_p(tail(vcls), stbl)
        else:
            return xa_mac_adt_needs_sequential_or_p(tail(vcls), stbl)

# Counts unquoted occurrences of a placeholder symbol to check whether `case` arms fall back to the `else` expression.
def xa_mac_count_sym_loop(stk, target, cnt):
    if (stk is None):
        return cnt
    else:
        e = head(stk)
        rem = tail(stk)
        if al_eq(e, target):
            return xa_mac_count_sym_loop(rem, target, (cnt + 1))
        elif pairp(e):
            hd = head(e)
            if (symbolp(hd) and
                (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
                return xa_mac_count_sym_loop(rem, target, cnt)
            else:
                return xa_mac_count_sym_loop(cons(head(e), cons(tail(e), rem)), target, cnt)
        else:
            return xa_mac_count_sym_loop(rem, target, cnt)

# Explicit-stack rewriter substituting the `else` placeholder symbol inside generated ADT `case` arms.
def xa_mac_subst_sym_eval(expr, target, rep, kstk):
    if al_eq(expr, target):
        return xa_mac_subst_sym_cont(rep, target, rep, kstk)
    elif pairp(expr):
        hd = head(expr)
        if (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "quote") or al_equal(str(hd), "__xa_vec_lit"))):
            return xa_mac_subst_sym_cont(expr, target, rep, kstk)
        else:
            return xa_mac_subst_sym_eval(hd, target, rep, cons([0, tail(expr)], kstk))
    else:
        return xa_mac_subst_sym_cont(expr, target, rep, kstk)

# Continuation step of `xa-mac-subst-sym-eval` rebuilding cons cells bottom-up.
def xa_mac_subst_sym_cont(val, target, rep, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        if al_equal(head(fr), 0):
            return xa_mac_subst_sym_eval(nth(1, fr), target, rep, cons([1, val], rem))
        else:
            return xa_mac_subst_sym_cont(cons(nth(1, fr), val), target, rep, rem)

# Main `match` macro expander: typed matches and arms with record or type patterns go to `xa-mpat-expand-match`;
# every other match expands exactly as before through `xa-mac-expand-match-base`.
def xa_mac_expand_match(scrut, clauses, stbl, gid):
    scls = xa_mac_split_all_clauses(clauses, None)
    kind = xa_mpat_match_kind(scls, stbl)
    if (kind is None):
        return xa_mac_expand_match_base(scrut, xa_mpat_desyn_clauses(clauses, None), stbl, gid)
    else:
        return xa_mpat_expand_match(scrut, scls, stbl, gid, kind)

# Untyped `match` expander: validates patterns, checks ADT exhaustiveness, and emits a tag `case` table
# or `if` chain.
def xa_mac_expand_match_base(scrut, clauses, stbl0, gid0):
    scls0 = xa_mac_split_all_clauses(clauses, None)
    adt = xa_mac_adt_detect(clauses, stbl0)
    allow_adt = (True if (not (adt is None)) else xa_mac_has_any_adt_p(clauses, stbl0))
    _dup = xa_mac_check_clause_dups(scls0, allow_adt, stbl0)
    gp = xa_mac_gensym(gid0)
    vsym = head(gp)
    gid1 = tail(gp)
    srt = xa_mac_scrut_rawt(scrut, stbl0)
    stbl = (stbl0 if (srt is None) else xa_avl_put((" ?mvty:" + str(vsym)), srt, stbl0))
    res = (
        (
            lambda cr:
                cons([sym("let"), [[vsym, scrut]], head(cr)], tail(cr))
        )(xa_mac_match_scls_loop(reverse(scls0), vsym, allow_adt, stbl, gid1, None))
        if (adt is None)
        else (
            lambda tname:
                (
                    lambda vmeta:
                        (
                            lambda scls:
                                (
                                    lambda vres:
                                        (
                                            lambda seen:
                                                (
                                                    lambda haswild:
                                                        (
                                                            lambda canjtbl:
                                                                (
                                                                    lambda targs:
                                                                        (
                                                                            lambda _ok:
                                                                                (
                                                                                    lambda sp:
                                                                                        (
                                                                                            (
                                                                                                lambda cr:
                                                                                                    cons([sym("let"), [[vsym, scrut]], head(cr)], tail(cr))
                                                                                            )(xa_mac_match_scls_loop(reverse(scls), vsym, True, stbl, gid1, (None if al_truthy(haswild) else [sym("__xa_b_error"), "Match failure"])))
                                                                                            if ((canjtbl is None) or al_truthy(xa_mac_adt_needs_sequential_or_p(head(sp), stbl)))
                                                                                            else (
                                                                                                lambda vcls:
                                                                                                    (
                                                                                                        lambda wcls:
                                                                                                            (
                                                                                                                lambda egp:
                                                                                                                    (
                                                                                                                        lambda esym:
                                                                                                                            (
                                                                                                                                lambda ar:
                                                                                                                                    (
                                                                                                                                        lambda scnt:
                                                                                                                                            (
                                                                                                                                                (
                                                                                                                                                    lambda cr:
                                                                                                                                                        cons([sym("let"), [[vsym, scrut]], head(cr)], tail(cr))
                                                                                                                                                )(xa_mac_match_scls_loop(reverse(scls), vsym, True, stbl, tail(egp), (None if al_truthy(haswild) else [sym("__xa_b_error"), "Match failure"])))
                                                                                                                                                if ((scnt > 0) and (not (wcls is None)))
                                                                                                                                                else (
                                                                                                                                                    lambda er:
                                                                                                                                                        (
                                                                                                                                                            lambda elsebody:
                                                                                                                                                                (
                                                                                                                                                                    lambda arms2:
                                                                                                                                                                        (
                                                                                                                                                                            lambda tagexpr:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda caseexpr:
                                                                                                                                                                                        cons([sym("let"), [[vsym, scrut]], caseexpr], tail(er))
                                                                                                                                                                                )(cons(sym("case"), cons(tagexpr, xa_append_fast(arms2, [[sym("else"), elsebody]]))))
                                                                                                                                                                        )([
                                                                                                                                                                                sym("if"),
                                                                                                                                                                                [sym("and"), [sym("__xa_b_vecp"), vsym], [sym("__xa_b_fx>="), [sym("__xa_b_vec-len"), vsym], 1]],
                                                                                                                                                                                [sym("__xa_b_vec-ref"), vsym, 0],
                                                                                                                                                                                -1
                                                                                                                                                                            ])
                                                                                                                                                                )((head(ar) if al_equal(scnt, 0) else xa_mac_subst_sym_eval(head(ar), esym, elsebody, None)))
                                                                                                                                                        )(head(er))
                                                                                                                                                )((
                                                                                                                                                        cons([sym("__xa_b_error"), "Match failure"], tail(ar))
                                                                                                                                                        if (wcls is None)
                                                                                                                                                        else xa_mac_match_scls_loop(reverse(wcls), vsym, True, stbl, tail(ar), (None if al_truthy(haswild) else [sym("__xa_b_error"), "Match failure"]))
                                                                                                                                                    ))
                                                                                                                                            )
                                                                                                                                    )(xa_mac_count_sym_loop([head(ar)], esym, 0))
                                                                                                                            )(xa_mac_adt_build_arms(vmeta, vcls, vsym, stbl, esym, tail(egp), None))
                                                                                                                    )(head(egp))
                                                                                                            )(xa_mac_gensym(gid1))
                                                                                                    )(tail(sp))
                                                                                            )(head(sp))
                                                                                        )
                                                                                )((xa_mac_adt_split_wilds(scls, stbl, None) if al_truthy(canjtbl) else None))
                                                                        )((xa_mac_adt_check_exhaust(vmeta, seen, tname, scls, targs, stbl) if (haswild is None) else True))
                                                                )(xa_mac_scrut_targs(scrut, tname, stbl))
                                                        )(nth(2, vres))
                                                )(nth(1, vres))
                                        )(nth(0, vres))
                                )(xa_mac_adt_validate_scls(scls, tname, stbl, None, None, None, None, True))
                        )(xa_mac_adt_norm_scls(scls0, None))
                )(nth(1, adt))
        )(head(adt))
    )
    _chk = xa_mac_sbx_chk(head(res), stbl)
    return res

# Explicit-stack continuation helper recursively macro-expanding every element of a list.
def xa_mac_rw_list(xs, kstk, stbl, gid):
    if (xs is None):
        return xa_mac_rw_cont(None, kstk, stbl, gid)
    else:
        return xa_mac_rw_eval(head(xs), cons([0, None, tail(xs)], kstk), stbl, gid)

# Explicit-stack continuation helper macro-expanding `case` clause bodies while leaving key datums intact.
# Delegates to `xa-mac-rw-clauses-mode` with `pat-p` nil so literal `case` datum keys never shadow `map`.
def xa_mac_rw_clauses(cls, kstk, stbl, gid):
    if (cls is None):
        return xa_mac_rw_cont(None, kstk, stbl, gid)
    else:
        return xa_mac_rw_clauses_mode(cls, None, kstk, stbl, gid)

# Validates a typed `let`/`let*` binder `((x T) init)` and returns `(unique-base . raw-type)` so macro
# expansion preserves the declared type for `xa-gtyp-*` checking.
# Strips a leading `!` from a unique container type symbol or parameterized form (for `(? !T)` binders).
# local
def xa_strip_uniq_type(typ):
    if symbolp(typ):
        return string_to_symbol(al_sub(str(typ), 1, al_len(str(typ))))
    elif (pairp(typ) and symbolp(head(typ))):
        return cons(string_to_symbol(al_sub(str(head(typ)), 1, al_len(str(head(typ))))), tail(typ))
    else:
        return typ

# Validates a typed `let`/`let*` binder `((x T) init)` and returns `(cons utyp stripped-type)` (`utyp` is the
# base container name for `!T` and `(? !T)`, else nil).
def xa_mac_rw_bnd_type_in(b, stbl):
    if (pairp(b) and pairp(head(b))):
        lhs = head(b)
        if ((symbolp(head(lhs)) is None) or (pairp(tail(lhs)) is None) or (not (tail(tail(lhs)) is None))):
            raise RuntimeError("Invalid typed binding in let/let*")
        else:
            rawt = nth(1, lhs)
            _vchk = xa_chk_not_values_type(rawt)
            fntp = (
                None
                if (stbl is None)
                else (lambda h: (None if (h is None) else tail(h)))(xa_avl_get("__fn_tparams", stbl))
            )
            opt_u = (
                (
                    (
                        (
                            (xa_type_is_unique_p(nth(1, rawt)) if (tail(tail(rawt)) is None) else None)
                            if pairp(tail(rawt))
                            else None
                        )
                        if al_equal(str(head(rawt)), "?")
                        else None
                    )
                    if symbolp(head(rawt))
                    else None
                )
                if pairp(rawt)
                else None
            )
            chk_t = ([sym("?"), xa_strip_uniq_type(nth(1, rawt))] if al_truthy(opt_u) else rawt)
            _chk = xa_norm_type_val_in(chk_t, stbl, None, fntp, True)
            _bchk = xa_bor_chk_not_here(rawt)
            utyp = (xa_type_unique_base(nth(1, rawt)) if al_truthy(opt_u) else (xa_type_unique_base(rawt) if al_truthy(xa_type_is_unique_p(rawt)) else None))
            return cons(utyp, chk_t)
    else:
        return None

# Validates a typed `let`/`let*` binder `((x T) init)` and returns the base container name when `T` is `!T`.
def xa_mac_rw_bnd_unique_in(b, stbl):
    ti = xa_mac_rw_bnd_type_in(b, stbl)
    if (ti is None):
        return None
    else:
        return head(ti)

# Explicit-stack macro rewriter for `let`/`let*` that strips/checks binder types and tags `!T` bindings
# with `__xa_uniq`.
def xa_mac_rw_let(hd, args, kstk, stbl, gid):
    bnds = head(args)
    body = tail(args)
    if (bnds is None):
        return xa_mac_rw_list(body, cons([1, [hd, None]], kstk), stbl, gid)
    else:
        b0 = head(bnds)
        return xa_mac_rw_eval(
            nth(1, b0),
            cons([2, hd, None, tail(bnds), body, xa_mac_bnd_var(b0), xa_mac_rw_bnd_type_in(b0, stbl)], kstk),
            stbl,
            gid
        )

# Explicit-stack macro rewriter expanding all test and body expressions of a `cond` form.
def xa_mac_rw_cond(hd, args, kstk, stbl, gid):
    if (args is None):
        return xa_mac_rw_cont([hd], kstk, stbl, gid)
    else:
        k1 = cons([1, [hd]], kstk)
        return xa_mac_rw_list(head(args), cons([3, None, tail(args)], k1), stbl, gid)

# Parses `recv-match` clauses (patterns, `:when` guards, and final `((:after ms) ...)` timeout) with syntax checks.
def xa_mac_parse_recv_raw(clauses, seen_after, pcls, after_spec):
    if (clauses is None):
        if ((pcls is None) and (seen_after is None)):
            raise RuntimeError("recv-match: expected at least one clause")
        else:
            return [reverse(pcls), seen_after, after_spec]
    elif (pairp(clauses) is None):
        raise RuntimeError("Malformed recv-match: improper argument list")
    else:
        cl = head(clauses)
        if ((pairp(cl) is None) or (xa_proper_list_p(cl) is None)):
            raise RuntimeError("recv-match: invalid clause")
        elif al_truthy(seen_after):
            raise RuntimeError("recv-match: :after clause must be last")
        else:
            c0 = head(cl)
            if (symbolp(c0) and al_equal(string_downcase(str(c0)), ":after")):
                raise RuntimeError("recv-match: :after clause must be ((:after timeout-ms) body...)")
            elif (pairp(c0) and symbolp(head(c0)) and al_equal(string_downcase(str(head(c0))), ":after")):
                if ((pairp(tail(c0)) is None) or (not (tail(tail(c0)) is None))):
                    raise RuntimeError("recv-match: :after expects 1 timeout expression")
                else:
                    return xa_mac_parse_recv_raw(tail(clauses), True, pcls, cons(nth(1, c0), tail(cl)))
            else:
                crest = tail(cl)
                if (pairp(crest) and symbolp(head(crest)) and al_equal(string_downcase(str(head(crest))), ":when")):
                    if (pairp(tail(crest)) is None):
                        raise RuntimeError("recv-match: :when expects guard expression")
                    else:
                        item = [xa_mac_norm_top_else(c0), True, nth(1, crest), tail(tail(crest))]
                        return xa_mac_parse_recv_raw(tail(clauses), None, cons(item, pcls), after_spec)
                else:
                    item = [xa_mac_norm_top_else(c0), None, True, crest]
                    return xa_mac_parse_recv_raw(tail(clauses), None, cons(item, pcls), after_spec)

# Encodes parsed `recv-match` clauses as pseudo-clauses so `xa-mac-rw-clauses` expands guards and bodies uniformly.
def xa_mac_recv_to_clauses_loop(pcls, acc):
    if (pcls is None):
        return reverse(acc)
    else:
        cl = head(pcls)
        enc = cons([head(cl), nth(1, cl)], cons(nth(2, cl), nth(3, cl)))
        return xa_mac_recv_to_clauses_loop(tail(pcls), cons(enc, acc))

# Appends any `:after` timeout arm under `__xa_after_tag` onto the encoded `recv-match` clause list.
def xa_mac_recv_to_clauses(parsed):
    base = xa_mac_recv_to_clauses_loop(head(parsed), None)
    if al_truthy(nth(1, parsed)):
        return xa_append_fast(base, [cons([sym("__xa_after_tag")], nth(2, parsed))])
    else:
        return base

# Scans `recv-match` pattern heads for ADT variants to enable ADT pattern matching on mailbox messages.
def xa_mac_adt_detect_recv(pcls, stbl):
    if (pcls is None):
        return None
    else:
        cl = head(pcls)
        hit = xa_mac_adt_detect_pat([head(head(cl))], stbl)
        if (hit is None):
            return xa_mac_adt_detect_recv(tail(pcls), stbl)
        else:
            return hit

# Separates expanded `recv-match` pattern clauses from the optional `__xa_after_tag` timeout arm.
def xa_mac_recv_split_after(rws, pacc):
    if (rws is None):
        return [reverse(pacc), None, None]
    else:
        cl = head(rws)
        if al_equal(head(head(cl)), sym("__xa_after_tag")):
            return [reverse(pacc), True, tail(cl)]
        else:
            return xa_mac_recv_split_after(tail(rws), cons(cl, pacc))

# Emits the AST loop restoring skipped message envelopes to the actor stash in original arrival order.
def xa_mac_recv_stash_expr(qsym, sksym):
    return [
        sym("progn"),
        [
            sym("__xa_while"),
            [sym("__xa_b_pairp"), sksym],
            [
                sym("progn"),
                [sym("__xa_setq"), qsym, [sym("__xa_b_cons"), [sym("__xa_b_car"), sksym], qsym]],
                [sym("__xa_setq"), sksym, [sym("__xa_b_cdr"), sksym]]
            ]
        ],
        [sym("__xa_recv_stash_put"), qsym]
    ]

# Wraps a `recv-match` `:when` guard: installs the skipped, peeked and remaining stash envelopes in `TLS[65480]` FIFO
# order (enveloping an MPSC message once), then reconciles the post-guard stash purely by envelope identity. The
# installed view is cached in the view symbol (rsyms 10) and reused while it stays exact (skipping a message keeps
# its content), so a scan of N messages whose guards all run builds the view once instead of N times.
def xa_mac_recv_guard_wrap(rguard, rsyms, gid):
    mgsym = nth(0, rsyms)
    qsym = nth(1, rsyms)
    sksym = nth(2, rsyms)
    stlsym = nth(5, rsyms)
    q0oksym = nth(7, rsyms)
    mesym = nth(9, rsyms)
    vwsym = nth(10, rsyms)
    g0 = xa_mac_gensym(gid)
    accsym = head(g0)
    g1 = xa_mac_gensym(tail(g0))
    tmpsym = head(g1)
    g2 = xa_mac_gensym(tail(g1))
    savedsym = head(g2)
    g3 = xa_mac_gensym(tail(g2))
    gvsym = head(g3)
    g4 = xa_mac_gensym(tail(g3))
    postsym = head(g4)
    g5 = xa_mac_gensym(tail(g4))
    sfsym = head(g5)
    g6 = xa_mac_gensym(tail(g5))
    cursym = head(g6)
    g7 = xa_mac_gensym(tail(g6))
    nsksym = head(g7)
    build_saved = [
        sym("let"),
        [[accsym, [sym("__xa_b_cons"), mesym, qsym]], [tmpsym, sksym]],
        [
            sym("__xa_while"),
            [sym("__xa_b_pairp"), tmpsym],
            [
                sym("progn"),
                [sym("__xa_setq"), accsym, [sym("__xa_b_cons"), [sym("__xa_b_car"), tmpsym], accsym]],
                [sym("__xa_setq"), tmpsym, [sym("__xa_b_cdr"), tmpsym]]
            ]
        ],
        accsym
    ]
    reconcile = [
        sym("let"),
        [[sfsym, savedsym], [cursym, postsym], [nsksym, None]],
        [sym("__xa_setq"), q0oksym, None],
        [sym("__xa_setq"), vwsym, None],
        [
            sym("__xa_while"),
            [
                sym("and"),
                [sym("__xa_b_pairp"), cursym],
                [sym("__xa_b_not"), [sym("__xa_b_eq"), [sym("__xa_b_car"), sfsym], mesym]]
            ],
            [
                sym("if"),
                [sym("__xa_b_eq"), [sym("__xa_b_car"), cursym], [sym("__xa_b_car"), sfsym]],
                [
                    sym("progn"),
                    [sym("__xa_setq"), nsksym, [sym("__xa_b_cons"), [sym("__xa_b_car"), cursym], nsksym]],
                    [sym("__xa_setq"), cursym, [sym("__xa_b_cdr"), cursym]],
                    [sym("__xa_setq"), sfsym, [sym("__xa_b_cdr"), sfsym]]
                ],
                [sym("__xa_setq"), sfsym, [sym("__xa_b_cdr"), sfsym]]
            ]
        ],
        [sym("__xa_setq"), sksym, nsksym],
        [
            sym("if"),
            [sym("and"), [sym("__xa_b_pairp"), cursym], [sym("__xa_b_eq"), [sym("__xa_b_car"), cursym], mesym]],
            [sym("__xa_setq"), qsym, [sym("__xa_b_cdr"), cursym]],
            [sym("progn"), [sym("__xa_setq"), stlsym, True], [sym("__xa_setq"), qsym, cursym]]
        ]
    ]
    wrapped = [
        sym("progn"),
        [sym("if"), mesym, None, [sym("__xa_setq"), mesym, [sym("__xa_b_cons"), mgsym, None]]],
        [
            sym("let"),
            [[savedsym, [sym("progn"), [sym("if"), vwsym, None, [sym("__xa_setq"), vwsym, build_saved]], vwsym]]],
            [sym("__xa_recv_stash_put"), savedsym],
            [
                sym("let"),
                [[gvsym, rguard]],
                [
                    sym("let"),
                    [[postsym, [sym("__xa_recv_stash_take")]]],
                    [sym("if"), [sym("__xa_b_eq"), postsym, savedsym], None, reconcile]
                ],
                gvsym
            ]
        ]
    ]
    return cons(wrapped, tail(g7))

# Checks whether any parsed `recv-match` pattern clause carries a `:when` guard.
def xa_mac_recv_has_guard_p(pcls):
    if (pcls is None):
        return None
    elif al_truthy(nth(1, head(head(pcls)))):
        return True
    else:
        return xa_mac_recv_has_guard_p(tail(pcls))

# Returns list of pattern variable symbols for a `recv-match` pattern.
def xa_mac_recv_pvars(pat, allow_adt, stbl):
    return xa_mac_strs_to_syms(reverse(xa_mac_avl_vals_stk([xa_mac_pat_flat_vars_loop([pat], allow_adt, stbl, None)], None)), None)

# Generates gensym capture temporaries for each pattern variable.
def xa_mac_recv_gen_caps(pvars, gid, acc):
    if (pvars is None):
        return cons(reverse(acc), gid)
    else:
        g = xa_mac_gensym(gid)
        return xa_mac_recv_gen_caps(tail(pvars), tail(g), cons(head(g), acc))

# Builds `__xa_setq` capture chain copying pattern variables into their capture temps.
def xa_mac_recv_cap_setqs(pvars, caps, acc):
    if (pvars is None):
        return reverse(acc)
    else:
        return xa_mac_recv_cap_setqs(tail(pvars), tail(caps), cons([sym("__xa_setq"), head(caps), head(pvars)], acc))

# Accumulates `(cap nil)` let-bindings for capture temporaries.
def xa_mac_recv_acc_capbnds(caps, acc):
    if (caps is None):
        return acc
    else:
        return xa_mac_recv_acc_capbnds(tail(caps), cons([head(caps), None], acc))

# Zips pattern variable symbols and capture temps into `((v1 cap1) ...)` let-bindings.
def xa_mac_recv_zip_bnds(pvars, caps, acc):
    if (pvars is None):
        return reverse(acc)
    else:
        return xa_mac_recv_zip_bnds(tail(pvars), tail(caps), cons([head(pvars), head(caps)], acc))

# Wraps a clause body in a `let` rebinding pattern variables from their capture temporaries.
def xa_mac_recv_rebind_body(pvars, caps, bexpr):
    if (pvars is None):
        return bexpr
    else:
        return [sym("let"), xa_mac_recv_zip_bnds(pvars, caps, None), bexpr]

# Tail-recursively folds reversed dispatch entries into an `if`-chain dispatching on `armsym`.
def xa_mac_recv_build_dispatch_loop(rdinfo, armsym, acc):
    if (rdinfo is None):
        return acc
    else:
        entry = head(rdinfo)
        aidx = head(entry)
        pvars = nth(1, entry)
        caps = nth(2, entry)
        bexpr = nth(3, entry)
        rbody = xa_mac_recv_rebind_body(pvars, caps, bexpr)
        return xa_mac_recv_build_dispatch_loop(tail(rdinfo), armsym, [sym("if"), [sym("__xa_b_eq"), armsym, aidx], rbody, acc])

# Builds an `if`-chain dispatching on `armsym` to evaluate each clause body in tail position.
# When `has-fb` is nil, the last arm becomes the unconditional else branch (no dead-nil residual).
def xa_mac_recv_build_dispatch(dinfo, armsym, has_fb, fallback):
    if (dinfo is None):
        return fallback
    else:
        rd = reverse(dinfo)
        if al_truthy(has_fb):
            return xa_mac_recv_build_dispatch_loop(rd, armsym, fallback)
        else:
            last_e = head(rd)
            last_body = xa_mac_recv_rebind_body(nth(1, last_e), nth(2, last_e), nth(3, last_e))
            return xa_mac_recv_build_dispatch_loop(tail(rd), armsym, last_body)

# Compiles `recv-match` arms with TCO: pattern tests capture variables and set an arm index inside the loop,
# then clause bodies execute in tail position after the loop via dispatch on the arm index.
def xa_mac_recv_clauses_loop(rcls, rsyms, any_g, allow_adt, stbl, gid, acc, aidx, dacc, capbnds):
    if (rcls is None):
        mexpr = (None if (acc is None) else (head(acc) if (tail(acc) is None) else cons(sym("or"), acc)))
        return [mexpr, gid, reverse(dacc), reverse(capbnds)]
    else:
        mgsym = nth(0, rsyms)
        qsym = nth(1, rsyms)
        sksym = nth(2, rsyms)
        rssym = nth(3, rsyms)
        dnsym = nth(4, rsyms)
        stlsym = nth(5, rsyms)
        q0sym = nth(6, rsyms)
        q0oksym = nth(7, rsyms)
        fromqsym = nth(8, rsyms)
        cl = head(rcls)
        hdr = head(cl)
        pat = head(hdr)
        hasg = nth(1, hdr)
        rguard0 = head(tail(cl))
        rbody = tail(tail(cl))
        _dup = xa_mac_pat_dup_loop([pat], None, None, allow_adt, stbl, 1, 0, 0)
        _orok = xa_mac_check_or_vars_pat(pat, allow_adt, stbl)
        bexpr0 = xa_mac_mk_progn(rbody)
        pvars = xa_mac_recv_pvars(pat, allow_adt, stbl)
        gc = xa_mac_recv_gen_caps(pvars, gid, None)
        caps = head(gc)
        gid1 = tail(gc)
        cap_setqs = xa_mac_recv_cap_setqs(pvars, caps, None)
        act = cons(
            sym("progn"),
            cons(
                [
                    sym("if"),
                    [sym("and"), [sym("__xa_b_not"), fromqsym], q0oksym],
                    [sym("__xa_recv_stash_put"), q0sym],
                    xa_mac_recv_stash_expr(qsym, sksym)
                ],
                xa_append_fast(cap_setqs, [[sym("__xa_setq"), rssym, aidx], [sym("__xa_setq"), dnsym, True], True])
            )
        )
        gw = (xa_mac_recv_guard_wrap(rguard0, rsyms, gid1) if al_truthy(hasg) else cons(rguard0, gid1))
        mr = xa_mac_match_clause_one(pat, hasg, head(gw), act, mgsym, allow_adt, stbl, tail(gw), None)
        cl_expr = ([sym("if"), stlsym, None, head(mr)] if al_truthy(any_g) else head(mr))
        dentry = [aidx, pvars, caps, bexpr0]
        new_capbnds = xa_mac_recv_acc_capbnds(caps, capbnds)
        return xa_mac_recv_clauses_loop(tail(rcls), rsyms, any_g, allow_adt, stbl, tail(mr), cons(cl_expr, acc), (aidx + 1), cons(dentry, dacc), new_capbnds)

# Emits the guarded `recv-match` mailbox drain run after each blocking pull: it invalidates the cached guard view and
# moves up to 64 + (messages drained so far) further already-queued messages into the scan queue as envelopes, so the
# view is rebuilt once per batch rather than once per message. Draining stops at an empty mailbox (never blocks).
def xa_mac_recv_drain_exprs(qsym, q0oksym, vwsym, dtsym, dasym, dcsym, dmsym, dgsym):
    return [
        [sym("__xa_setq"), vwsym, None],
        [
            sym("let"),
            [[dasym, None], [dcsym, 0], [dmsym, True]],
            [
                sym("__xa_while"),
                dmsym,
                [
                    sym("if"),
                    [sym("__xa_b_fx<"), dcsym, [sym("__xa_b_fx+"), dtsym, 64]],
                    [
                        sym("let"),
                        [[dgsym, [sym("__xa_recv_mbox_raw"), 0]]],
                        [
                            sym("if"),
                            [sym("__xa_b_null"), dgsym],
                            [sym("__xa_setq"), dmsym, None],
                            [
                                sym("progn"),
                                [
                                    sym("__xa_setq"),
                                    dasym,
                                    [sym("__xa_b_cons"), [sym("__xa_b_cons"), [sym("__xa_b_cdr"), dgsym], None], dasym]
                                ],
                                [sym("__xa_setq"), dcsym, [sym("__xa_b_fx+"), dcsym, 1]]
                            ]
                        ]
                    ],
                    [sym("__xa_setq"), dmsym, None]
                ]
            ],
            [
                sym("if"),
                [sym("__xa_b_null"), dasym],
                None,
                [
                    sym("progn"),
                    [sym("__xa_setq"), qsym, [sym("__xa_b_reverse"), dasym]],
                    [sym("__xa_setq"), q0oksym, None],
                    [sym("__xa_setq"), dtsym, [sym("__xa_b_fx+"), dtsym, dcsym]]
                ]
            ]
        ]
    ]

# Lowers `recv-match` into an actor mailbox-scanning `__xa_while` loop with TCO: clause bodies execute in tail
# position after the loop via arm-index dispatch, enabling self-recursive actor loops without stack overflow.
def xa_mac_expand_recv_match(rws, stbl, gid):
    sp = xa_mac_recv_split_after(rws, None)
    pcls = head(sp)
    hasafter = nth(1, sp)
    aspec = nth(2, sp)
    any_g = xa_mac_recv_has_guard_p(pcls)
    allow_adt = (
        True
        if (not (xa_mac_adt_detect_recv(pcls, stbl) is None))
        else xa_mac_has_any_adt_recv(pcls, stbl)
    )
    g0 = xa_mac_gensym(gid)
    dlsym = head(g0)
    g1 = xa_mac_gensym(tail(g0))
    q0sym = head(g1)
    g2 = xa_mac_gensym(tail(g1))
    qsym = head(g2)
    g3 = xa_mac_gensym(tail(g2))
    q0oksym = head(g3)
    g4 = xa_mac_gensym(tail(g3))
    fromqsym = head(g4)
    g5 = xa_mac_gensym(tail(g4))
    sksym = head(g5)
    g6 = xa_mac_gensym(tail(g5))
    rssym = head(g6)
    g7 = xa_mac_gensym(tail(g6))
    dnsym = head(g7)
    g8 = xa_mac_gensym(tail(g7))
    hvsym = head(g8)
    g9 = xa_mac_gensym(tail(g8))
    mgsym = head(g9)
    g10 = xa_mac_gensym(tail(g9))
    gotsym = head(g10)
    g11 = xa_mac_gensym(tail(g10))
    stlsym = head(g11)
    g12 = xa_mac_gensym(tail(g11))
    mesym = head(g12)
    g13 = (xa_mac_gensym(tail(g12)) if al_truthy(any_g) else g12)
    vwsym = (head(g13) if al_truthy(any_g) else None)
    rsyms = [mgsym, qsym, sksym, rssym, dnsym, stlsym, q0sym, q0oksym, fromqsym, mesym, vwsym]
    cr = xa_mac_recv_clauses_loop(reverse(pcls), rsyms, any_g, allow_adt, stbl, tail(g13), None, 1, None, None)
    match_expr = head(cr)
    gd0 = (xa_mac_gensym(nth(1, cr)) if al_truthy(any_g) else None)
    dtsym = (head(gd0) if al_truthy(any_g) else None)
    gd1 = (xa_mac_gensym(tail(gd0)) if al_truthy(any_g) else None)
    dasym = (head(gd1) if al_truthy(any_g) else None)
    gd2 = (xa_mac_gensym(tail(gd1)) if al_truthy(any_g) else None)
    dcsym = (head(gd2) if al_truthy(any_g) else None)
    gd3 = (xa_mac_gensym(tail(gd2)) if al_truthy(any_g) else None)
    dmsym = (head(gd3) if al_truthy(any_g) else None)
    gd4 = (xa_mac_gensym(tail(gd3)) if al_truthy(any_g) else None)
    dgsym = (head(gd4) if al_truthy(any_g) else None)
    gid_f = (tail(gd4) if al_truthy(any_g) else nth(1, cr))
    dispatch_info = nth(2, cr)
    capture_bnds = nth(3, cr)
    ams = (head(aspec) if al_truthy(hasafter) else None)
    abody = (xa_mac_mk_progn(tail(aspec)) if al_truthy(hasafter) else None)
    after_fallback = (abody if al_truthy(hasafter) else None)
    dispatch = xa_mac_recv_build_dispatch(dispatch_info, rssym, hasafter, after_fallback)
    to_act = [
        sym("progn"),
        [
            sym("__xa_recv_stash_put"),
            [
                sym("if"),
                q0oksym,
                q0sym,
                [sym("if"), [sym("__xa_b_null"), sksym], None, [sym("__xa_b_reverse"), sksym]]
            ]
        ],
        [sym("__xa_setq"), rssym, 0],
        [sym("__xa_setq"), hvsym, None],
        [sym("__xa_setq"), dnsym, True]
    ]
    pop_or_wait = [
        sym("if"),
        [sym("__xa_b_pairp"), qsym],
        [
            sym("progn"),
            [sym("__xa_setq"), mesym, [sym("__xa_b_car"), qsym]],
            [sym("__xa_setq"), mgsym, [sym("__xa_b_car"), mesym]],
            [sym("__xa_setq"), qsym, [sym("__xa_b_cdr"), qsym]],
            [sym("__xa_setq"), fromqsym, True],
            [sym("__xa_setq"), stlsym, None],
            [sym("__xa_setq"), hvsym, True]
        ],
        [
            sym("let"),
            [[gotsym, [sym("__xa_recv_mbox_raw"), dlsym]]],
            [
                sym("if"),
                [sym("__xa_b_null"), gotsym],
                to_act,
                xa_append_fast(
                    [
                        sym("progn"),
                        [sym("__xa_setq"), mgsym, [sym("__xa_b_cdr"), gotsym]],
                        [sym("__xa_setq"), mesym, None],
                        [sym("__xa_setq"), fromqsym, None],
                        [sym("__xa_setq"), stlsym, None],
                        [sym("__xa_setq"), hvsym, True]
                    ],
                    (
                        xa_mac_recv_drain_exprs(qsym, q0oksym, vwsym, dtsym, dasym, dcsym, dmsym, dgsym)
                        if al_truthy(any_g)
                        else None
                    )
                )
            ]
        ]
    ]
    skip_act = [
        sym("progn"),
        [sym("if"), fromqsym, None, [sym("__xa_setq"), q0oksym, None]],
        [
            sym("__xa_setq"),
            sksym,
            [sym("__xa_b_cons"), [sym("if"), mesym, mesym, [sym("__xa_b_cons"), mgsym, None]], sksym]
        ]
    ]
    disp = (
        skip_act
        if (match_expr is None)
        else [
            sym("if"),
            match_expr,
            None,
            ([sym("if"), stlsym, None, skip_act] if al_truthy(any_g) else skip_act)
        ]
    )
    wloop = [
        sym("__xa_while"),
        [sym("__xa_b_not"), dnsym],
        [sym("progn"), pop_or_wait, [sym("if"), hvsym, disp, None]]
    ]
    form = [
        sym("let"),
        [[dlsym, [sym("__xa_recv_deadline"), ams]], [q0sym, [sym("__xa_recv_stash_take")]]],
        [
            sym("let"),
            xa_append_fast(
                [
                    [qsym, q0sym],
                    [q0oksym, True],
                    [fromqsym, None],
                    [sksym, None],
                    [dnsym, None],
                    [rssym, None],
                    [hvsym, None],
                    [mgsym, None],
                    [mesym, None],
                    [stlsym, None]
                ],
                xa_append_fast(([[vwsym, q0sym], [dtsym, 0]] if al_truthy(any_g) else None), capture_bnds)
            ),
            wloop,
            dispatch
        ]
    ]
    _chk = xa_mac_sbx_chk(form, stbl)
    return cons(form, gid_f)

# Validates `par-let` binding list shapes and any typed/`!T` binder annotations before thunk generation.
def xa_mac_par_validate_bnds(bnds, stbl):
    if (bnds is None):
        return True
    else:
        b = head(bnds)
        if ((pairp(b) is None) or
            (xa_proper_list_p(b) is None) or
            (pairp(tail(b)) is None) or
            (not (tail(tail(b)) is None))):
            raise RuntimeError("par-let: expected bindings and body")
        else:
            lhs = head(b)
            if symbolp(lhs):
                return xa_mac_par_validate_bnds(tail(bnds), stbl)
            elif pairp(lhs):
                _chk = xa_mac_rw_bnd_unique_in(b, stbl)
                return xa_mac_par_validate_bnds(tail(bnds), stbl)
            else:
                raise RuntimeError("par-let: expected bindings and body")

# Wraps each `par-let` initializer in a zero-arg lambda thunk (preserving `__xa_uniq` wrappers) for `__xa_par_run`.
def xa_mac_par_build_thunks(lhss, vals, stbl, acc):
    if (lhss is None):
        return reverse(acc)
    else:
        lhs = head(lhss)
        val0 = head(vals)
        tinfo = xa_mac_rw_bnd_type_in([lhs, None], stbl)
        tbody = (
            val0
            if (tinfo is None)
            else [sym("__xa_uniq"), head(tinfo), val0, [sym("quote"), tail(tinfo)]]
        )
        return xa_mac_par_build_thunks(tail(lhss), tail(vals), stbl, cons([sym("lambda"), None, tbody], acc))

# Builds `let` bindings extracting each `par-let` result via `__xa_par_ref` and re-applying `__xa_uniq` tags.
def xa_mac_par_build_extracts(lhss, gsym, idx, stbl, acc):
    if (lhss is None):
        return reverse(acc)
    else:
        lhs = head(lhss)
        rawrhs = [sym("__xa_par_ref"), gsym, idx]
        tinfo = xa_mac_rw_bnd_type_in([lhs, None], stbl)
        bvar = xa_mac_bnd_var([lhs, None])
        vrhs = (
            rawrhs
            if (tinfo is None)
            else [sym("__xa_uniq"), head(tinfo), rawrhs, [sym("quote"), tail(tinfo)]]
        )
        return xa_mac_par_build_extracts(tail(lhss), gsym, (idx + 1), stbl, cons([bvar, vrhs], acc))

# Explicit-stack macro rewriter lowering `par-let` into parallel thunk execution via `__xa_par_run`.
def xa_mac_rw_par_let(args, kstk, stbl, gid):
    if ((pairp(args) is None) or
        (xa_proper_list_p(args) is None) or
        (pairp(tail(args)) is None) or
        (xa_proper_list_p(head(args)) is None)):
        raise RuntimeError("par-let: expected bindings and body")
    else:
        bnds = head(args)
        body = tail(args)
        _ok = xa_mac_par_validate_bnds(bnds, stbl)
        if (bnds is None):
            return xa_mac_rw_list(body, cons([12, None, None], kstk), stbl, gid)
        else:
            b0 = head(bnds)
            return xa_mac_rw_eval(nth(1, b0), cons([11, None, tail(bnds), [head(b0)], body], kstk), stbl, gid)

# Explicit-stack macro rewriter validating 1-arg `(future e)` and lowering it to `(__xa_future (lambda () e))`.
def xa_mac_rw_future(args, kstk, stbl, gid):
    if ((pairp(args) is None) or (xa_proper_list_p(args) is None) or (not (tail(args) is None))):
        raise RuntimeError("future expects 1 argument")
    else:
        return xa_mac_rw_eval(head(args), cons([10], kstk), stbl, gid)

# Rejects special forms and macro/definition heads as `->>` pipeline steps (preserving One Reader parity).
def xa_mac_thread_bad_head_p(hn):
    return xa_str_in(
        hn,
        "quote",
        "__xa_vec_lit",
        "if",
        "cond",
        "case",
        "match",
        "recv-match",
        "let",
        "let*",
        "par-let",
        "mv-let",
        "bind",
        "lambda",
        "progn",
        "and",
        "or",
        "def",
        "defun",
        "def-",
        "defun-local",
        "struct",
        "defstruct",
        "data",
        "module",
        "import",
        "export",
        "setq",
        "defvar",
        "while",
        "with-arena",
        "catch-return",
        "return-val",
        "values",
        "future",
        "map",
        "->>",
        "quasiquote",
        "unquote",
        "unquote-splicing",
        "defmacro",
        "if-some",
        "when-some",
        "if-match",
        "when-match",
        "pack-dyn",
        "newtype"
    )

# Validates every `->>` pipeline step is a callable symbol or proper list with a non-special-form head.
def xa_chk_shape_thread_steps(steps):
    if (steps is None):
        return True
    else:
        st = head(steps)
        if symbolp(st):
            if ((st is None) or al_truthy(xa_mac_thread_bad_head_p(string_downcase(str(st))))):
                raise RuntimeError(("Invalid ->> step: " + format_sexp(st)))
            else:
                return xa_chk_shape_thread_steps(tail(steps))
        elif (pairp(st) and (xa_chk_plen(st, 0) > 0)):
            shd = head(st)
            if (pairp(shd) or (symbolp(shd) and (xa_mac_thread_bad_head_p(string_downcase(str(shd))) is None))):
                return xa_chk_shape_thread_steps(tail(steps))
            else:
                raise RuntimeError(("Invalid ->> step: " + format_sexp(st)))
        else:
            raise RuntimeError(("Invalid ->> step: " + format_sexp(st)))

# Appends the threaded temp after the shape pass has validated every pipeline step.
def xa_mac_thread_apply(step, tsym):
    if symbolp(step):
        return [step, tsym]
    else:
        return xa_append_fast(step, [tsym])

# Builds the `let*` chain threading a single hygienic `__th_` variable left-to-right through `->>` steps.
def xa_mac_thread_build(steps, tsym, acc):
    if (tail(steps) is None):
        return [sym("let*"), reverse(acc), xa_mac_thread_apply(head(steps), tsym)]
    else:
        return xa_mac_thread_build(tail(steps), tsym, cons([tsym, xa_mac_thread_apply(head(steps), tsym)], acc))

# Expands `->>` thread-last pipelines with sandbox size checks and recursively expands the result.
def xa_mac_rw_thread(args, kstk, stbl, gid):
    if ((pairp(args) is None) or (xa_proper_list_p(args) is None)):
        raise RuntimeError("Syntax error: ->> requires at least 1 argument")
    else:
        _chk = xa_chk_shape_thread_steps(tail(args))
        if (tail(args) is None):
            return xa_mac_rw_eval(head(args), kstk, stbl, gid)
        else:
            gs = xa_mac_gensym_pfx("__th_", gid)
            tsym = head(gs)
            gid1 = tail(gs)
            form = xa_mac_thread_build(tail(args), tsym, [[tsym, head(args)]])
            _sbx = xa_mac_sbx_chk(form, stbl)
            return xa_mac_rw_eval(form, kstk, stbl, gid1)

# Continuation helper for `case` (`pat-p` nil) and `match`/`recv-match` (`pat-p` t) clauses; when a pattern
# binds `map`, shadows `map` for that clause's guard and body while restoring the outer `stbl` before the next clause.
def xa_mac_rw_clauses_mode(cls, pat_p, kstk, stbl, gid):
    if (cls is None):
        return xa_mac_rw_cont(None, kstk, stbl, gid)
    else:
        cl0 = head(cls)
        k1 = cons([4, None, tail(cls), head(cl0), pat_p], kstk)
        sc = xa_mac_with_map_shad((xa_mac_pat_binds_map_p(head(cl0)) if al_truthy(pat_p) else None), stbl, k1)
        return xa_mac_rw_list(tail(cl0), tail(sc), head(sc), gid)

