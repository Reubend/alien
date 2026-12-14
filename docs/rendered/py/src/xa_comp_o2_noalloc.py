# [Alien pure view (python) | 163 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Scans all module functions to detect whether any raw unboxed struct is constructed.
def xa_o2_has_raw_struct_defuns(names, funs):
    if (names is None):
        return None
    else:
        frec = tail(xa_sb_get(head(names), funs))
        if al_truthy(xa_o2_has_raw_struct_loop(nth(3, frec))):
            return True
        else:
            return xa_o2_has_raw_struct_defuns(tail(names), funs)

# Reports whether the module (or separate `.xao` build) may hold raw unboxed structs, guarding generic
# `vec-ref` assumptions.
def xa_o2_mod_has_raw_struct_p(mod):
    return (
        True
        if (al_len(xa_cmod_xcmobjpfx(mod)) > 0)
        else al_or(
            xa_o2_has_raw_struct_defuns(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod)),
            lambda: xa_o2_has_raw_struct_loop(xa_cmod_xcmtops(mod))
        )
    )

# Unary builtins guaranteed never to allocate heap memory or trigger GC.
def xa_o2_noalloc_builtin1_p(hn):
    return xa_str_in(
        hn,
        "car",
        "cdr",
        "cadr",
        "cddr",
        "caar",
        "cdar",
        "null",
        "not",
        "pairp",
        "symbolp",
        "stringp",
        "numberp",
        "vecp",
        "__xa_plain_vec_p",
        "mapp",
        "slicep",
        "pidp",
        "f64p",
        "i64-vecp",
        "f64-vecp",
        "f32-vecp",
        "i32-vecp",
        "u8-vecp",
        "functionp",
        "futurep",
        "fx-",
        "string-length",
        "vec-len",
        "map-len",
        "slice-len",
        "i64-vec-len",
        "f64-vec-len",
        "f32-vec-len",
        "i32-vec-len",
        "u8-vec-len",
        "u8-vec-sum",
        "len",
        "length",
        "char-code"
    )

# Binary builtins guaranteed never to allocate heap memory (limiting `vec-ref` to slot 0 tag reads where
# boxing cannot occur).
def xa_o2_noalloc_builtin2_p(hn, args, hasraw):
    if al_equal(hn, "vec-ref"):
        return al_equal(nth(1, args), 0)
    else:
        return al_or(
            xa_word_pure2_p(hn),
            lambda: xa_str_in(
                hn,
                "eq",
                "fx+",
                "fx-",
                "fx*",
                "fx/",
                "fxmod",
                "fx<",
                "fx>",
                "fx<=",
                "fx>=",
                "fx=",
                "fxand",
                "fxor",
                "fxxor",
                "fxshl",
                "fxshr",
                "char-code-at",
                "byte",
                "bytes-skip-ws",
                "bytes-scan-atom",
                "bytes-find-html-special",
                "i32-vec-ref",
                "u8-vec-ref"
            )
        )

# Dispatches non-allocating builtin checks by arity (1-arg, 2-arg, and 3-arg byte/u8-vec find).
def xa_o2_noalloc_builtin_p(hn, args, hasraw):
    argc = xa_list_len(args)
    if al_equal(argc, 1):
        return xa_o2_noalloc_builtin1_p(hn)
    elif al_equal(argc, 2):
        return xa_o2_noalloc_builtin2_p(hn, args, hasraw)
    elif (al_equal(argc, 5) and al_equal(hn, "u8-vec-eq-range")):
        return True
    else:
        return (
            xa_str_in(hn, "bytes-find-byte", "u8-vec-find", "__xa_raw_f64_struct_p", "__xa_raw_i64_struct_p")
            if al_equal(argc, 3)
            else None
        )

# Validates and pushes all `cond` test and body expressions onto the `-O2` non-allocating checker stack.
def xa_o2_noalloc_push_cond(cls, shad, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            return xa_o2_noalloc_push_cond(tail(cls), shad, xa_push_exprs_with(shad, stk, cl))

# Validates and pushes all `case` clause bodies onto the `-O2` non-allocating checker stack.
def xa_o2_noalloc_push_case(cls, shad, stk):
    if (cls is None):
        return cons(True, stk)
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return None
        else:
            return xa_o2_noalloc_push_case(tail(cls), shad, xa_push_exprs_with(shad, stk, tail(cl)))

# Sequentially pushes `let*` RHSs and extends `shad` for `-O2` non-allocating body analysis.
def xa_o2_noalloc_letstar_step(bnds, lbody, shad, rem):
    if (bnds is None):
        return cons(True, xa_push_exprs_with(shad, rem, lbody))
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (symbolp(head(b0)) is None) or (pairp(tail(b0)) is None)):
            return None
        else:
            nshad = xa_avl_put(str(head(b0)), True, shad)
            return xa_o2_noalloc_letstar_step(tail(bnds), lbody, nshad, cons(cons(nth(1, b0), shad), rem))

# Explicit-stack verifier checking that every call in a function body is a non-allocating builtin or in `curset`.
def xa_o2_noalloc_body_loop(stk, funs, curset, hasraw):
    if (stk is None):
        return True
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        shad = tail(top)
        if (pairp(expr) is None):
            return xa_o2_noalloc_body_loop(rem, funs, curset, hasraw)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return None
            else:
                hn = str(hd)
                if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
                    return xa_o2_noalloc_body_loop(rem, funs, curset, hasraw)
                elif (al_equal(hn, "if") or
                    al_equal(hn, "progn") or
                    al_equal(hn, "and") or
                    al_equal(hn, "or") or
                    al_equal(hn, "values") or
                    al_equal(hn, "__xa_while")):
                    return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw)
                elif al_equal(hn, "cond"):
                    cr = xa_o2_noalloc_push_cond(args, shad, rem)
                    if (cr is None):
                        return None
                    else:
                        return xa_o2_noalloc_body_loop(tail(cr), funs, curset, hasraw)
                elif al_equal(hn, "case"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        cr = xa_o2_noalloc_push_case(tail(args), shad, cons(cons(head(args), shad), rem))
                        if (cr is None):
                            return None
                        else:
                            return xa_o2_noalloc_body_loop(tail(cr), funs, curset, hasraw)
                elif al_equal(hn, "let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (xa_o2_vlin_let_bnds_ok_p(head(args)) is None)):
                        return None
                    else:
                        bnds = head(args)
                        s1 = xa_push_let_rhss(bnds, shad, rem)
                        nshad = xa_sym_set_add_list(xa_cap_let_names(bnds, None), shad)
                        return xa_o2_noalloc_body_loop(xa_push_exprs_with(nshad, s1, tail(args)), funs, curset, hasraw)
                elif al_equal(hn, "let*"):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return None
                    else:
                        lr = xa_o2_noalloc_letstar_step(head(args), tail(args), shad, rem)
                        if (lr is None):
                            return None
                        else:
                            return xa_o2_noalloc_body_loop(tail(lr), funs, curset, hasraw)
                elif al_equal(hn, "mv-let"):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (pairp(tail(tail(args))) is None) or
                        (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return None
                    else:
                        nshad = xa_sym_set_add_list(head(args), shad)
                        s1 = xa_push_exprs_with(nshad, cons(cons(nth(1, args), shad), rem), tail(tail(args)))
                        return xa_o2_noalloc_body_loop(s1, funs, curset, hasraw)
                elif al_equal(hn, "__xa_setq"):
                    if ((pairp(args) is None) or
                        (symbolp(head(args)) is None) or
                        (pairp(tail(args)) is None) or
                        (not (tail(tail(args)) is None))):
                        return None
                    else:
                        return xa_o2_noalloc_body_loop(cons(cons(nth(1, args), shad), rem), funs, curset, hasraw)
                elif (al_equal(hn, "lambda") or
                    al_equal(hn, "catch-return") or
                    al_equal(hn, "return-val") or
                    al_equal(hn, "funcall") or
                    al_equal(hn, "apply")):
                    return None
                elif (not (xa_sb_has_p(hn, shad) is None)):
                    return None
                else:
                    frec = xa_sb_get_val(hn, funs)
                    if (not (frec is None)):
                        if (not al_equal(xa_list_len(args), nth(1, frec))):
                            return None
                        elif (curset is None):
                            if ((not al_equal(head(frec), 0)) and (not (nth(3, frec) is None))):
                                return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw)
                            else:
                                return None
                        elif al_truthy(xa_sb_has_p(hn, curset)):
                            return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw)
                        else:
                            return None
                    elif al_truthy(xa_o2_noalloc_builtin_p(hn, args, hasraw)):
                        return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad, rem, args), funs, curset, hasraw)
                    else:
                        return None

# Checks whether a function body performs zero heap allocations under the current candidate `noalloc` set.
def xa_o2_noalloc_body_ok_p(params, body, funs, curset, hasraw):
    shad0 = xa_sym_set_add_list(params, None)
    return xa_o2_noalloc_body_loop(xa_push_exprs_with(shad0, None, body), funs, curset, hasraw)

# Builds a per-function `(boxed cset mset)` cache table once for all non-empty function bodies in the module.
def xa_o2_mres_build(names, funs, acc):
    if (names is None):
        return acc
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        body = (None if (frec is None) else nth(3, frec))
        if (body is None):
            return xa_o2_mres_build(tail(names), funs, acc)
        else:
            return xa_o2_mres_build(tail(names), funs, xa_sb_put(fn, xa_analyze_fn_body_with(nth(2, frec), body), acc))

# Optimistically seeds unmutated, uncaptured functions whose bodies use only non-allocating builtins and
# direct user calls, reusing precomputed `mres-tbl` entries when available.
def xa_o2_noalloc_seed_with(names, funs, hasraw, mres_tbl, cands, candlist):
    if (names is None):
        return cons(cands, candlist)
    else:
        fn = head(names)
        if al_equal(al_len(fn), 0):
            return xa_o2_noalloc_seed_with(tail(names), funs, hasraw, mres_tbl, cands, candlist)
        else:
            frec = xa_sb_get_val(fn, funs)
            if (al_equal(head(frec), 0) or (nth(3, frec) is None)):
                return xa_o2_noalloc_seed_with(tail(names), funs, hasraw, mres_tbl, cands, candlist)
            else:
                params = nth(2, frec)
                body = nth(3, frec)
                mhit = xa_sb_get_val(fn, mres_tbl)
                mres = (mhit if (not (mhit is None)) else xa_analyze_fn_body_with(params, body))
                if ((head(mres) is None) and
                    (nth(1, mres) is None) and
                    al_truthy(xa_o2_noalloc_body_ok_p(params, body, funs, None, hasraw))):
                    return xa_o2_noalloc_seed_with(tail(names), funs, hasraw, mres_tbl, xa_sb_put(fn, True, cands), cons(fn, candlist))
                else:
                    return xa_o2_noalloc_seed_with(tail(names), funs, hasraw, mres_tbl, cands, candlist)

# Prunes any candidate function that calls a callee no longer in the `noalloc` set, tracking whether the set shrank.
def xa_o2_noalloc_fixpt_step(todo, funs, curset, hasraw, nextset, nextlist, changed):
    if (todo is None):
        if al_truthy(changed):
            return xa_o2_noalloc_fixpt(nextlist, funs, nextset, hasraw)
        else:
            return curset
    else:
        fn = head(todo)
        frec = xa_sb_get_val(fn, funs)
        if al_truthy(xa_o2_noalloc_body_ok_p(nth(2, frec), nth(3, frec), funs, curset, hasraw)):
            return xa_o2_noalloc_fixpt_step(tail(todo), funs, curset, hasraw, xa_sb_put(fn, True, nextset), cons(fn, nextlist), changed)
        else:
            return xa_o2_noalloc_fixpt_step(tail(todo), funs, curset, hasraw, nextset, nextlist, True)

# Greatest-fixpoint loop converging on the exact set of inter-procedurally non-allocating functions.
def xa_o2_noalloc_fixpt(candlist, funs, curset, hasraw):
    if (candlist is None):
        return None
    else:
        return xa_o2_noalloc_fixpt_step(candlist, funs, curset, hasraw, None, None, None)

# Top-level `-O2` non-allocating function analysis (`noalloc`) reusing precomputed `mres-tbl` entries.
def xa_o2_compute_noalloc_with(mod, hasraw, mres_tbl):
    sr = xa_o2_noalloc_seed_with(xa_cmod_xcmfunord(mod), xa_cmod_xcmfuns(mod), hasraw, mres_tbl, None, None)
    return xa_o2_noalloc_fixpt(tail(sr), xa_cmod_xcmfuns(mod), head(sr), hasraw)

# Seeds pure, unmutated, uncaptured functions whose return types match their bodies into the totality worklist,
# reusing precomputed `mres-tbl` entries when available.
def xa_o2_total_seed_cands_with(names, funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc):
    if (names is None):
        return reverse(acc)
    else:
        fn = head(names)
        if (xa_o2_funs_pure_raw_p(fn, funs, fncaps, globs, tfn) is None):
            return xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc)
        else:
            frec = xa_sb_get_val(fn, funs)
            params = nth(2, frec)
            body = nth(3, frec)
            if (xa_asm_proper_list_p(body) is None):
                return xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc)
            else:
                mhit = xa_sb_get_val(fn, mres_tbl)
                mres = (mhit if (not (mhit is None)) else xa_analyze_fn_body_with(params, body))
                if ((not (head(mres) is None)) or (not (nth(1, mres) is None)) or (not (nth(2, mres) is None))):
                    return xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc)
                else:
                    fhit = xa_sb_get_val(fn, ftypes)
                    ptypes = (None if (fhit is None) else head(fhit))
                    rtype = (0 if (fhit is None) else tail(fhit))
                    tenv0 = xa_typ_env_bind_params(params, ptypes, None)
                    retok = (
                        True
                        if ((rtype is None) or al_equal(rtype, 0) or al_equal(rtype, "bool"))
                        else al_equal(xa_typ_infer_val(
                            xa_typ_last_expr(body),
                            tenv0,
                            [fn, ftypes, stypes, nth(2, mres), sym("sound"), funs]
                        ), rtype)
                    )
                    if (retok is None):
                        return xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, acc)
                    else:
                        lex0 = xa_sym_set_add_list(params, None)
                        allowbig = xa_o2_raw_i64_ctor_body_p(fn, body, [ftypes, stypes])
                        sfenv0 = xa_o2_sfenv_init_params(params, ptypes, allowbig, None, None)
                        return xa_o2_total_seed_cands_with(tail(names), funs, fncaps, globs, tfn, ftypes, stypes, mres_tbl, cons([fn, body, lex0, tenv0, sfenv0, rtype], acc))

# Build a lookup set of all candidate function names for monotonic upper-bound filtering before least-fixpoint iteration.
def xa_o2_total_candset_loop(cands, acc):
    if (cands is None):
        return acc
    else:
        return xa_o2_total_candset_loop(tail(cands), xa_sb_put(nth(0, head(cands)), True, acc))

# Test whether one totality candidate is trap-free (and strict-fixnum if returning `i64`) under `tset`.
def xa_o2_total_cand_ok_p(it, tset, funs, ftypes, stypes, globs):
    fn = nth(0, it)
    body = nth(1, it)
    lex0 = nth(2, it)
    tenv0 = nth(3, it)
    sfenv0 = nth(4, it)
    rtype = nth(5, it)
    tstate = [fn, ftypes, stypes, None, sym("sound"), funs]
    return (
        (
            True
            if (not al_equal(rtype, 1))
            else xa_o2_strict_fixnum_p(xa_typ_last_expr(body), sfenv0, lex0, tenv0, tstate, tset, globs)
        )
        if al_truthy(xa_o2_tf_loop(
            xa_o2_tf_push_xs(body, lex0, tenv0, sfenv0, None),
            tset,
            tstate,
            funs,
            ftypes,
            stypes,
            globs,
            None
        ))
        else None
    )

# Single-pass monotonic upper-bound pre-filter: excludes self-calls (via `tstate` `curfn`) and drops every
# permanently-trapping or self-recursive candidate in one walk instead of up to 8 fixpoint rounds.
def xa_o2_total_prefilter(cands, candset, funs, ftypes, stypes, globs, acc):
    if (cands is None):
        return reverse(acc)
    else:
        it = head(cands)
        if al_truthy(xa_o2_total_cand_ok_p(it, candset, funs, ftypes, stypes, globs)):
            return xa_o2_total_prefilter(tail(cands), candset, funs, ftypes, stypes, globs, cons(it, acc))
        else:
            return xa_o2_total_prefilter(tail(cands), candset, funs, ftypes, stypes, globs, acc)

# Promotes candidate functions whose bodies are provably trap-free (and strict-fixnum if returning `i64`)
# into `totaltbl`.
def xa_o2_total_round_step(todo, curset, funs, ftypes, stypes, globs, nextset, remcands, changed):
    if (todo is None):
        return [changed, nextset, reverse(remcands)]
    else:
        it = head(todo)
        fn = nth(0, it)
        if al_truthy(xa_o2_total_cand_ok_p(it, curset, funs, ftypes, stypes, globs)):
            return xa_o2_total_round_step(tail(todo), curset, funs, ftypes, stypes, globs, xa_sb_put(fn, True, nextset), remcands, True)
        else:
            return xa_o2_total_round_step(tail(todo), curset, funs, ftypes, stypes, globs, nextset, cons(it, remcands), changed)

# Least-fixpoint loop (up to 8 rounds) growing the set of inter-procedurally total, trap-free pure functions.
def xa_o2_total_rounds(todo, curset, round, funs, ftypes, stypes, globs):
    if ((todo is None) or (round >= 8)):
        return curset
    else:
        sr = xa_o2_total_round_step(todo, curset, funs, ftypes, stypes, globs, curset, None, None)
        if (nth(0, sr) is None):
            return nth(1, sr)
        else:
            return xa_o2_total_rounds(nth(2, sr), nth(1, sr), (round + 1), funs, ftypes, stypes, globs)

# Top-level `-O2` totality analysis (`totaltbl`) using two-pass self-excluding monotonic upper-bound pre-filtering
# before least-fixpoint rounds.
def xa_o2_compute_totaltbl_with(mod, mres_tbl):
    names = xa_cmod_xcmfunord(mod)
    funs = xa_cmod_xcmfuns(mod)
    globs = xa_cmod_xcmglobs(mod)
    tt = xa_cmod_typtbl(mod)
    ftypes = (None if (tt is None) else head(tt))
    stypes = (None if (tt is None) else head(tail(tt)))
    cands = xa_o2_total_seed_cands_with(names, funs, xa_cmod_fncaps(mod), globs, xa_cmod_trace_fn(mod), ftypes, stypes, mres_tbl, None)
    if (cands is None):
        return None
    else:
        candset = xa_o2_total_candset_loop(cands, None)
        viable1 = xa_o2_total_prefilter(cands, candset, funs, ftypes, stypes, globs, None)
        if (viable1 is None):
            return None
        else:
            candset2 = xa_o2_total_candset_loop(viable1, None)
            viable2 = xa_o2_total_prefilter(viable1, candset2, funs, ftypes, stypes, globs, None)
            if (viable2 is None):
                return None
            else:
                return xa_o2_total_rounds(viable2, None, 0, funs, ftypes, stypes, globs)

# True iff no declared parameter type in `ptypes` carries a runtime guard: absent or `0` is `any`, and `bool`
# accepts every value, so the compiled entry checks nothing.
def xa_o2_ptypes_guard_free_p(ptypes):
    if (ptypes is None):
        return True
    elif ((head(ptypes) is None) or al_equal(head(ptypes), 0) or al_equal(head(ptypes), "bool")):
        return xa_o2_ptypes_guard_free_p(tail(ptypes))
    else:
        return None

# Restricts `totaltbl` to callees whose declared parameters carry no runtime guard. A `--no-typecheck` rewriter
# runs without a type table, so it cannot match call arguments against parameter guards that every compiled
# build still emits; a call to a guarded total function stays (its guard may trap) instead of being dropped.
def xa_o2_total_guard_free(names, totaltbl, ftypes, acc):
    if (names is None):
        return acc
    else:
        fn = head(names)
        fhit = xa_sb_get_val(fn, ftypes)
        keep = (
            xa_o2_ptypes_guard_free_p((None if (fhit is None) else head(fhit)))
            if al_truthy(xa_sb_has_p(fn, totaltbl))
            else None
        )
        return xa_o2_total_guard_free(tail(names), totaltbl, ftypes, (xa_sb_put(fn, True, acc) if al_truthy(keep) else acc))

# Recognizes indexed container types (`str`, `vec`, typed numeric vecs, `slice`) tracked by `-O2`
# bounds-check elimination.
def xa_o2_bce_ctr_typ_p(tp):
    return (
        al_equal(tp, "str") or
        (
            al_equal(tp, "vec") or
            (
                al_equal(tp, "i64-vec") or
                (
                    al_equal(tp, "f64-vec") or
                    (
                        al_equal(tp, "f32-vec") or
                        (al_equal(tp, "i32-vec") or (al_equal(tp, "u8-vec") or al_equal(tp, "slice")))
                    )
                )
            )
        )
    )

# Maps each length builtin to the container type whose length it returns (`"any"` for polymorphic `len`).
def xa_o2_bce_len_op_typ(hn):
    if al_equal(hn, "len"):
        return "any"
    elif al_equal(hn, "string-length"):
        return "str"
    elif al_equal(hn, "vec-len"):
        return "vec"
    elif al_equal(hn, "i64-vec-len"):
        return "i64-vec"
    elif al_equal(hn, "f64-vec-len"):
        return "f64-vec"
    elif al_equal(hn, "f32-vec-len"):
        return "f32-vec"
    elif al_equal(hn, "i32-vec-len"):
        return "i32-vec"
    elif al_equal(hn, "u8-vec-len"):
        return "u8-vec"
    elif al_equal(hn, "slice-len"):
        return "slice"
    else:
        return None

# Identifies length builtins (`*-len`, `string-length`, `map-len`) whose result is guaranteed `>= 0`.
def xa_o2_bce_ge0_len_op_p(hn):
    return (al_bool((not (xa_o2_bce_len_op_typ(hn) is None))) or al_equal(hn, "map-len"))

# Verifies a builtin name is shadowed by neither local binders nor user function definitions during BCE.
def xa_o2_bce_unshad_bi_p(hn, shad, funs):
    return (al_bool((xa_sb_has_p(hn, shad) is None)) and al_bool((xa_sb_has_p(hn, funs) is None)))

# Tests whether an AVL map entry exists and stores a non-nil boolean fact.
def xa_o2_bce_avl_true(nm, set_2):
    return al_bool((not (xa_sb_get_val(nm, set_2) is None)))

# Removes a key from a BCE fact map if present and collapses an empty result back to `nil` to keep empty tables canonical.
def xa_o2_bce_del_key(m, nm):
    if (m is None):
        return None
    elif (nm in m):
        m2 = map_del(m, nm)
        if al_num_eq(al_len(m2), 0):
            return None
        else:
            return m2
    else:
        return m

# Extracts the shadowed-names AVL set from slot 0 of a BCE refinement environment (`benv`).
def xa_o2_bce_env_shad(benv):
    return nth(0, benv)

# Extracts the local gradual type environment from slot 1 of a BCE environment (`benv`).
def xa_o2_bce_env_tenv(benv):
    return nth(1, benv)

# Extracts the proven non-negative (`>= 0`) variable set from slot 2 of a BCE environment (`benv`).
def xa_o2_bce_env_ge0(benv):
    return nth(2, benv)

# Extracts the `var <= (len ctr)` relation map from slot 3 of a BCE environment (`benv`).
def xa_o2_bce_env_lelen(benv):
    return nth(3, benv)

# Extracts the strict upper-bound (`var < bnd`) map from slot 4 of a BCE environment (`benv`).
def xa_o2_bce_env_ltbnd(benv):
    return nth(4, benv)

# Extracts the proven constant upper-bound (`var <= k`) map from slot 5 of a BCE environment (`benv`).
def xa_o2_bce_env_maxk(benv):
    return nth(5, benv)

# Constructs a 6-slot BCE path-refinement environment `(shad tenv ge0 lelen ltbnd maxk)`.
def xa_o2_bce_env_mk(shad, tenv, ge0, lelen, ltbnd, maxk):
    return [shad, tenv, ge0, lelen, ltbnd, maxk]

# Maps container type predicates (`stringp`, `vecp`, `*-vecp`, `slicep`) to the container type they refine
# on true paths.
def xa_o2_bce_pred_typ(hn):
    if al_equal(hn, "stringp"):
        return "str"
    elif al_equal(hn, "vecp"):
        return "vec"
    elif al_equal(hn, "i64-vecp"):
        return "i64-vec"
    elif al_equal(hn, "f64p"):
        return "f64"
    elif al_equal(hn, "f64-vecp"):
        return "f64-vec"
    elif al_equal(hn, "f32-vecp"):
        return "f32-vec"
    elif al_equal(hn, "i32-vecp"):
        return "i32-vec"
    elif al_equal(hn, "u8-vecp"):
        return "u8-vec"
    elif al_equal(hn, "slicep"):
        return "slice"
    else:
        return None

# Records a strict upper-bound relation `nm < bnd` (`('var . v)` or `('len . ctr)`) in `ltbnd`.
def xa_o2_bce_add_ltbnd(nm, bnd, ltbnd):
    cur = xa_sb_get_val(nm, ltbnd)
    return xa_avl_put(nm, cons(bnd, cur), ltbnd)

# Records that integer variable `nm <= (len vk)` in `lelen`, deduplicating container names.
def xa_o2_bce_add_lelen(nm, vk, lelen):
    cur = xa_sb_get_val(nm, lelen)
    if al_truthy(xa_str_in_list_p(vk, cur)):
        return lelen
    else:
        return xa_avl_put(nm, cons(vk, cur), lelen)

# Tightens a variable's proven constant upper bound `nm <= k` in `maxk` when `k` is within safe fixnum limits.
def xa_o2_bce_add_maxk(nm, k, maxk):
    if ((numberp(k) is None) or (k < -1048576) or (k > 1000000000)):
        return maxk
    else:
        v = xa_sb_get_val(nm, maxk)
        if ((not (v is None)) and numberp(v) and (v <= k)):
            return maxk
        else:
            return xa_avl_put(nm, k, maxk)

# Normalizes comparison ops (`<`, `<=`, `>`, `>=`, `=`, and `fx*` variants) under branch truth polarity `wt`.
def xa_o2_bce_cmp_op(hn, wt):
    if (al_equal(hn, "fx<") or al_equal(hn, "<")):
        if al_truthy(wt):
            return sym("lt")
        else:
            return sym("ge")
    elif (al_equal(hn, "fx<=") or al_equal(hn, "<=")):
        if al_truthy(wt):
            return sym("le")
        else:
            return sym("gt")
    elif (al_equal(hn, "fx>") or al_equal(hn, ">")):
        if al_truthy(wt):
            return sym("gt")
        else:
            return sym("le")
    elif (al_equal(hn, "fx>=") or al_equal(hn, ">=")):
        if al_truthy(wt):
            return sym("ge")
        else:
            return sym("lt")
    elif (al_truthy(wt) and (al_equal(hn, "fx=") or al_equal(hn, "="))):
        return sym("eq")
    else:
        return None

# Tests whether a comparison builtin is a fixnum-only `fx*` comparison (which also refines operands to `i64`).
def xa_o2_bce_fx_cmp_op_p(hn):
    return (
        al_equal(hn, "fx<") or
        (al_equal(hn, "fx<=") or (al_equal(hn, "fx>") or (al_equal(hn, "fx>=") or al_equal(hn, "fx="))))
    )

# Checks whether a variable is already proven to be a fixnum (via `tenv=1` or membership in `ge0`).
def xa_o2_bce_known_fix_p(nm, benv):
    return (
        True
        if al_equal(xa_typ_env_get(nm, xa_o2_bce_env_tenv(benv)), 1)
        else xa_o2_bce_avl_true(nm, xa_o2_bce_env_ge0(benv))
    )

# Recognizes an unshadowed `(<len-op> ctr)` call on an unmutated variable and returns `(ctr-type . var-name)`.
def xa_o2_bce_len_call_var(expr, shad, funs, mset):
    if (pairp(expr) and symbolp(head(expr)) and pairp(tail(expr)) and (tail(tail(expr)) is None)):
        hn = str(head(expr))
        a0 = nth(1, expr)
        ltp = xa_o2_bce_len_op_typ(hn)
        if ((not (ltp is None)) and
            al_truthy(xa_o2_bce_unshad_bi_p(hn, shad, funs)) and
            symbolp(a0) and
            (not al_equal(str(a0), "t")) and
            (not al_equal(str(a0), "nil")) and
            (xa_sb_has_p(str(a0), mset) is None)):
            return cons(ltp, str(a0))
        else:
            return None
    else:
        return None

# Path-refines `benv` from an `e1 < e2` or `e1 <= e2` fact (deriving `ge0`, `maxk`, `lelen`, and `ltbnd`
# including `len - k`).
def xa_o2_bce_narrow_cmp_lt(cop, isfx, e1, e2, benv, funs, mset):
    shad = xa_o2_bce_env_shad(benv)
    tenv = xa_o2_bce_env_tenv(benv)
    ge0 = xa_o2_bce_env_ge0(benv)
    lelen = xa_o2_bce_env_lelen(benv)
    ltbnd = xa_o2_bce_env_ltbnd(benv)
    maxk = xa_o2_bce_env_maxk(benv)
    if (numberp(e1) and al_truthy(xa_fixnum_fits(e1))):
        if (symbolp(e2) and (xa_sb_has_p(str(e2), mset) is None)):
            nm2 = str(e2)
            ntenv2 = (xa_avl_put(nm2, 1, tenv) if al_truthy(isfx) else tenv)
            nge2 = (
                xa_avl_put(nm2, True, ge0)
                if ((al_truthy(isfx) or al_truthy(xa_o2_bce_known_fix_p(nm2, benv))) and
                    ((al_eq(cop, sym("lt")) and (e1 >= -1)) or (al_eq(cop, sym("le")) and (e1 >= 0))))
                else ge0
            )
            return xa_o2_bce_env_mk(shad, ntenv2, nge2, lelen, ltbnd, maxk)
        else:
            return benv
    elif ((symbolp(e1) is None) or (not (xa_sb_has_p(str(e1), mset) is None))):
        return benv
    else:
        nm = str(e1)
        ntenv = (xa_avl_put(nm, 1, tenv) if al_truthy(isfx) else tenv)
        isfix = (isfx if al_truthy(isfx) else xa_o2_bce_known_fix_p(nm, benv))
        if (numberp(e2) and al_truthy(xa_fixnum_fits(e2))):
            ub = ((e2 - 1) if al_eq(cop, sym("lt")) else e2)
            return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, (xa_o2_bce_add_maxk(nm, ub, maxk) if al_truthy(isfix) else maxk))
        elif symbolp(e2):
            nltb = (
                xa_o2_bce_add_ltbnd(nm, cons(sym("var"), str(e2)), ltbnd)
                if (xa_sb_has_p(str(e2), mset) is None)
                else ltbnd
            )
            return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, nltb, maxk)
        else:
            lc = xa_o2_bce_len_call_var(e2, shad, funs, mset)
            if (not (lc is None)):
                nlel = (xa_o2_bce_add_lelen(nm, tail(lc), lelen) if al_truthy(isfix) else lelen)
                return xa_o2_bce_env_mk(shad, ntenv, ge0, nlel, xa_o2_bce_add_ltbnd(nm, cons(sym("len"), tail(lc)), ltbnd), maxk)
            elif (pairp(e2) and symbolp(head(e2)) and al_equal(xa_list_len(tail(e2)), 2)):
                rhn = str(head(e2))
                if ((al_equal(rhn, "fx-") or al_equal(rhn, "-")) and
                    al_truthy(xa_o2_bce_unshad_bi_p(rhn, shad, funs))):
                    ra0 = nth(1, e2)
                    rk = nth(2, e2)
                    if (numberp(rk) and (rk >= 0) and al_truthy(xa_fixnum_fits(rk))):
                        rlc = xa_o2_bce_len_call_var(ra0, shad, funs, mset)
                        if (not (rlc is None)):
                            nlel = (xa_o2_bce_add_lelen(nm, tail(rlc), lelen) if al_truthy(isfix) else lelen)
                            return xa_o2_bce_env_mk(shad, ntenv, ge0, nlel, xa_o2_bce_add_ltbnd(nm, cons(sym("len"), tail(rlc)), ltbnd), maxk)
                        elif (symbolp(ra0) and
                            (xa_sb_has_p(str(ra0), mset) is None) and
                            al_truthy(xa_o2_bce_avl_true(str(ra0), ge0))):
                            return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, xa_o2_bce_add_ltbnd(nm, cons(sym("var"), str(ra0)), ltbnd), maxk)
                        else:
                            return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk)
                    else:
                        return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk)
                else:
                    return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk)
            else:
                return xa_o2_bce_env_mk(shad, ntenv, ge0, lelen, ltbnd, maxk)

# Path-refines `benv` from an `e1 = e2` equality against a non-negative constant or container `(len ctr)`.
def xa_o2_bce_narrow_cmp_eq(isfx, e1, e2, benv, funs, mset):
    shad = xa_o2_bce_env_shad(benv)
    tenv = xa_o2_bce_env_tenv(benv)
    ge0 = xa_o2_bce_env_ge0(benv)
    lelen = xa_o2_bce_env_lelen(benv)
    maxk = xa_o2_bce_env_maxk(benv)
    if (symbolp(e1) and
        (xa_sb_has_p(str(e1), mset) is None) and
        numberp(e2) and
        (e2 >= 0) and
        al_truthy(xa_fixnum_fits(e2))):
        nm = str(e1)
        ntenv = (xa_avl_put(nm, 1, tenv) if al_truthy(isfx) else tenv)
        if (al_truthy(isfx) or al_truthy(xa_o2_bce_known_fix_p(nm, benv))):
            return xa_o2_bce_env_mk(shad, ntenv, xa_avl_put(nm, True, ge0), lelen, xa_o2_bce_env_ltbnd(benv), xa_o2_bce_add_maxk(nm, e2, maxk))
        else:
            return benv
    elif (symbolp(e2) and
        (xa_sb_has_p(str(e2), mset) is None) and
        numberp(e1) and
        (e1 >= 0) and
        al_truthy(xa_fixnum_fits(e1))):
        nm = str(e2)
        ntenv = (xa_avl_put(nm, 1, tenv) if al_truthy(isfx) else tenv)
        if (al_truthy(isfx) or al_truthy(xa_o2_bce_known_fix_p(nm, benv))):
            return xa_o2_bce_env_mk(shad, ntenv, xa_avl_put(nm, True, ge0), lelen, xa_o2_bce_env_ltbnd(benv), xa_o2_bce_add_maxk(nm, e1, maxk))
        else:
            return benv
    else:
        lc2 = (
            xa_o2_bce_len_call_var(e2, shad, funs, mset)
            if (symbolp(e1) and (xa_sb_has_p(str(e1), mset) is None))
            else None
        )
        if (not (lc2 is None)):
            nm = str(e1)
            ntenv = (xa_avl_put(nm, 1, tenv) if al_truthy(isfx) else tenv)
            if (al_truthy(isfx) or al_truthy(xa_o2_bce_known_fix_p(nm, benv))):
                return xa_o2_bce_env_mk(shad, ntenv, xa_avl_put(nm, True, ge0), xa_o2_bce_add_lelen(nm, tail(lc2), lelen), xa_o2_bce_env_ltbnd(benv), maxk)
            else:
                return benv
        else:
            lc1 = (
                xa_o2_bce_len_call_var(e1, shad, funs, mset)
                if (symbolp(e2) and (xa_sb_has_p(str(e2), mset) is None))
                else None
            )
            if (not (lc1 is None)):
                nm = str(e2)
                ntenv = (xa_avl_put(nm, 1, tenv) if al_truthy(isfx) else tenv)
                if (al_truthy(isfx) or al_truthy(xa_o2_bce_known_fix_p(nm, benv))):
                    return xa_o2_bce_env_mk(shad, ntenv, xa_avl_put(nm, True, ge0), xa_o2_bce_add_lelen(nm, tail(lc1), lelen), xa_o2_bce_env_ltbnd(benv), maxk)
                else:
                    return benv
            else:
                return benv

# Explicit-stack path-refiner propagating `and`/`or`/`not`, container predicates, and integer comparisons into `benv`.
def xa_o2_bce_narrow_loop(wl, benv, funs, mset):
    if (wl is None):
        return benv
    else:
        it = head(wl)
        rem = tail(wl)
        e = head(it)
        wt = tail(it)
        if ((pairp(e) is None) or (symbolp(head(e)) is None)):
            return xa_o2_bce_narrow_loop(rem, benv, funs, mset)
        else:
            hn = str(head(e))
            args = tail(e)
            shad = xa_o2_bce_env_shad(benv)
            if (al_truthy(wt) and al_equal(hn, "and")):
                return xa_o2_bce_narrow_loop(xa_air_opt_kd_add_ref_aliases(reverse(args), True, rem), benv, funs, mset)
            elif ((wt is None) and al_equal(hn, "or")):
                return xa_o2_bce_narrow_loop(xa_air_opt_kd_add_ref_aliases(reverse(args), None, rem), benv, funs, mset)
            elif ((al_equal(hn, "not") or al_equal(hn, "null")) and
                pairp(args) and
                (tail(args) is None) and
                al_truthy(xa_o2_bce_unshad_bi_p(hn, shad, funs))):
                return xa_o2_bce_narrow_loop(cons(cons(head(args), al_bool((wt is None))), rem), benv, funs, mset)
            elif (xa_o2_bce_unshad_bi_p(hn, shad, funs) is None):
                return xa_o2_bce_narrow_loop(rem, benv, funs, mset)
            else:
                pt = (xa_o2_bce_pred_typ(hn) if (al_truthy(wt) and pairp(args) and (tail(args) is None)) else None)
                if ((not (pt is None)) and symbolp(head(args)) and (xa_sb_has_p(str(head(args)), mset) is None)):
                    nbenv = xa_o2_bce_env_mk(shad, xa_avl_put(str(head(args)), pt, xa_o2_bce_env_tenv(benv)), xa_o2_bce_env_ge0(benv), xa_o2_bce_env_lelen(benv), xa_o2_bce_env_ltbnd(benv), xa_o2_bce_env_maxk(benv))
                    return xa_o2_bce_narrow_loop(rem, nbenv, funs, mset)
                elif al_equal(xa_list_len(args), 2):
                    cop = xa_o2_bce_cmp_op(hn, wt)
                    if (cop is None):
                        return xa_o2_bce_narrow_loop(rem, benv, funs, mset)
                    else:
                        isfx = xa_o2_bce_fx_cmp_op_p(hn)
                        nbenv = (xa_o2_bce_narrow_cmp_lt(cop, isfx, head(args), nth(1, args), benv, funs, mset) if (al_eq(cop, sym("lt")) or al_eq(cop, sym("le"))) else (xa_o2_bce_narrow_cmp_lt(sym("lt"), isfx, nth(1, args), head(args), benv, funs, mset) if al_eq(cop, sym("gt")) else (xa_o2_bce_narrow_cmp_lt(sym("le"), isfx, nth(1, args), head(args), benv, funs, mset) if al_eq(cop, sym("ge")) else xa_o2_bce_narrow_cmp_eq(isfx, head(args), nth(1, args), benv, funs, mset))))
                        return xa_o2_bce_narrow_loop(rem, nbenv, funs, mset)
                else:
                    return xa_o2_bce_narrow_loop(rem, benv, funs, mset)

# Refines `benv` along the true (`wt=t`) or false (`wt=nil`) branch of a condition expression `tst`.
def xa_o2_bce_narrow(tst, wt, benv, funs, mset):
    return xa_o2_bce_narrow_loop([cons(tst, wt)], benv, funs, mset)

# Checks whether a variable has an upper bound (`lelen`, `maxk`, or `ltbnd`) preventing `i + k` fixnum overflow.
def xa_o2_bce_var_bounded_p(nm, benv):
    if (al_truthy(xa_o2_bce_avl_true(nm, xa_o2_bce_env_lelen(benv))) or
        al_truthy(xa_o2_bce_avl_true(nm, xa_o2_bce_env_maxk(benv)))):
        return True
    else:
        hit = xa_avl_get(nm, xa_o2_bce_env_ltbnd(benv))
        if ((hit is None) or (tail(hit) is None)):
            return None
        else:
            return xa_o2_bce_ltbnd_bounded_p(tail(hit), benv)

# Checks whether any `ltbnd` target of a variable is a container length or itself upper-bounded in `lelen`/`maxk`.
def xa_o2_bce_ltbnd_bounded_p(bnds, benv):
    if (bnds is None):
        return None
    else:
        b = head(bnds)
        if al_eq(head(b), sym("len")):
            return True
        else:
            bnm = tail(b)
            if (al_truthy(xa_o2_bce_avl_true(bnm, xa_o2_bce_env_lelen(benv))) or
                al_truthy(xa_o2_bce_avl_true(bnm, xa_o2_bce_env_maxk(benv)))):
                return True
            else:
                return xa_o2_bce_ltbnd_bounded_p(tail(bnds), benv)

# Checks whether an operand is bounded above (safe fixnum constant, bounded variable, or length call) so `+
# k` cannot overflow.
def xa_o2_bce_expr_bounded_p(expr, benv, funs, mset):
    if numberp(expr):
        return (al_bool((expr <= 1000000000000)) if al_truthy(xa_fixnum_fits(expr)) else None)
    elif symbolp(expr):
        return xa_o2_bce_var_bounded_p(str(expr), benv)
    elif (pairp(expr) and symbolp(head(expr)) and pairp(tail(expr)) and (tail(tail(expr)) is None)):
        hn = str(head(expr))
        return (
            xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs)
            if al_truthy(xa_o2_bce_ge0_len_op_p(hn))
            else None
        )
    else:
        return None

# Proves `(+ a k) >= 0` without fixnum overflow when `a` is non-negative/bounded and `0 <= k <= 1024`.
def xa_o2_bce_add_ge0_pair_p(a, k, benv, funs, mset):
    if ((numberp(k) is None) or (k < 0) or (xa_fixnum_fits(k) is None)):
        return None
    elif numberp(a):
        return (
            (
                (lambda s: (xa_fixnum_fits(s) if (s >= 0) else None))((a + k))
                if al_truthy(xa_fixnum_fits(a))
                else None
            )
            if (a >= 0)
            else None
        )
    else:
        return (
            (
                (xa_o2_bce_avl_true(str(a), xa_o2_bce_env_ge0(benv)) if symbolp(a) else pairp(a))
                if al_truthy(xa_o2_bce_expr_bounded_p(a, benv, funs, mset))
                else None
            )
            if (k <= 1024)
            else None
        )

# Proves an argument expression is statically `>= 0` (non-negative constant, `ge0` var, length call, or
# bounded `a + k`).
def xa_o2_bce_arg_ge0_p(expr, benv, funs, mset):
    if numberp(expr):
        return (xa_fixnum_fits(expr) if (expr >= 0) else None)
    elif symbolp(expr):
        return xa_o2_bce_avl_true(str(expr), xa_o2_bce_env_ge0(benv))
    elif ((pairp(expr) is None) or (symbolp(head(expr)) is None)):
        return None
    else:
        hn = str(head(expr))
        args = tail(expr)
        argc = xa_list_len(args)
        if (xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs) is None):
            return None
        elif al_equal(argc, 1):
            return xa_o2_bce_ge0_len_op_p(hn)
        elif (al_equal(argc, 2) and (al_equal(hn, "fx+") or al_equal(hn, "+"))):
            return al_or(
                xa_o2_bce_add_ge0_pair_p(head(args), nth(1, args), benv, funs, mset),
                lambda: xa_o2_bce_add_ge0_pair_p(nth(1, args), head(args), benv, funs, mset)
            )
        else:
            return None

# Collects `(ctr-type . ctr-var)` pairs proving `expr <= (len ctr)` (handling `(len v)`, `lelen` vars, and `x - c`).
def xa_o2_bce_expr_lelen_pairs(expr, benv, funs, mset):
    lc = xa_o2_bce_len_call_var(expr, xa_o2_bce_env_shad(benv), funs, mset)
    if (not (lc is None)):
        return [lc]
    elif symbolp(expr):
        hit = xa_avl_get(str(expr), xa_o2_bce_env_lelen(benv))
        if (hit is None):
            return None
        else:
            return xa_o2_bce_wrap_any_vars(tail(hit), None)
    elif (pairp(expr) and symbolp(head(expr)) and al_equal(xa_list_len(tail(expr)), 2)):
        hn = str(head(expr))
        if ((al_equal(hn, "fx-") or al_equal(hn, "-")) and
            al_truthy(xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs))):
            c = nth(2, expr)
            if (numberp(c) and (c >= 0) and (c <= 1024)):
                a0 = nth(1, expr)
                lc0 = xa_o2_bce_len_call_var(a0, xa_o2_bce_env_shad(benv), funs, mset)
                if (not (lc0 is None)):
                    return [lc0]
                elif symbolp(a0):
                    hit = xa_avl_get(str(a0), xa_o2_bce_env_lelen(benv))
                    if ((not (hit is None)) and al_truthy(xa_o2_bce_avl_true(str(a0), xa_o2_bce_env_ge0(benv)))):
                        return xa_o2_bce_wrap_any_vars(tail(hit), None)
                    else:
                        return None
                else:
                    return None
            else:
                return None
        else:
            return None
    else:
        return None

# Wraps bare container variable names as `("any" . var)` pairs for uniform `lelen` matching.
def xa_o2_bce_wrap_any_vars(vs, acc):
    if (vs is None):
        return acc
    else:
        return xa_o2_bce_wrap_any_vars(tail(vs), cons(cons("any", head(vs)), acc))

# Verifies an argument's `lelen` proof matches container argument `vnm` and confirms `vnm` has a valid
# indexed container type.
def xa_o2_bce_lelen_match_vk_p(pairs, vnm, pt_k, tenv):
    if (pairs is None):
        return None
    else:
        p = head(pairs)
        ltp = head(p)
        lvn = tail(p)
        if al_equal(lvn, vnm):
            if al_truthy(xa_o2_bce_ctr_typ_p(pt_k)):
                return True
            elif ((not al_equal(ltp, "any")) and al_truthy(xa_o2_bce_ctr_typ_p(ltp))):
                return True
            else:
                thit = xa_avl_get(vnm, tenv)
                return (xa_o2_bce_ctr_typ_p(tail(thit)) if (not (thit is None)) else None)
        else:
            return xa_o2_bce_lelen_match_vk_p(tail(pairs), vnm, pt_k, tenv)

# Builds an AVL set of shadowed variable names to purge stale relational BCE facts.
def xa_o2_bce_names_to_set(names, acc):
    if ((names is None) or (pairp(names) is None)):
        return acc
    else:
        x = head(names)
        nacc = (xa_avl_put(str(x), True, acc) if symbolp(x) else (xa_avl_put(x, True, acc) if stringp(x) else acc))
        return xa_o2_bce_names_to_set(tail(names), nacc)

# Removes shadowed container variable names from one variable's `lelen` target list.
def xa_o2_bce_filter_lelen_vals(vs, badset, acc):
    if (vs is None):
        return reverse(acc)
    else:
        v = head(vs)
        return xa_o2_bce_filter_lelen_vals(tail(vs), badset, (cons(v, acc) if (xa_sb_has_p(v, badset) is None) else acc))

# Removes bounds referencing shadowed variables from one variable's `ltbnd` target list.
def xa_o2_bce_filter_ltbnd_vals(bs, badset, acc):
    if (bs is None):
        return reverse(acc)
    else:
        b = head(bs)
        return xa_o2_bce_filter_ltbnd_vals(tail(bs), badset, (cons(b, acc) if (xa_sb_has_p(tail(b), badset) is None) else acc))

# Prunes invalidated variables from each key's `ltbnd` or `lelen` fact list in a BCE map, dropping keys whose entries empty out.
def xa_o2_bce_purge_keys(ks, tr, islt, badset, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        val = tr.get(k)
        if (val is None):
            return xa_o2_bce_purge_keys(tail(ks), tr, islt, badset, acc)
        else:
            fval = (
                xa_o2_bce_filter_ltbnd_vals(val, badset, None)
                if al_truthy(islt)
                else xa_o2_bce_filter_lelen_vals(val, badset, None)
            )
            nacc = (acc if al_equal(fval, val) else (xa_o2_bce_del_key(acc, k) if (fval is None) else xa_avl_put(k, fval, acc)))
            return xa_o2_bce_purge_keys(tail(ks), tr, islt, badset, nacc)

# Purges all relational `lelen`/`ltbnd` facts targeting any variable in `names` when those names are rebound.
def xa_o2_bce_purge_targets_benv(names, benv):
    olel = xa_o2_bce_env_lelen(benv)
    oltb = xa_o2_bce_env_ltbnd(benv)
    if ((olel is None) and (oltb is None)):
        return benv
    else:
        badset = xa_o2_bce_names_to_set(names, None)
        if (badset is None):
            return benv
        else:
            nlel = (None if (olel is None) else xa_o2_bce_purge_keys(map_keys(olel), olel, None, badset, olel))
            nltb = (None if (oltb is None) else xa_o2_bce_purge_keys(map_keys(oltb), oltb, True, badset, oltb))
            if (al_eq(nlel, olel) and al_eq(nltb, oltb)):
                return benv
            else:
                return xa_o2_bce_env_mk(xa_o2_bce_env_shad(benv), xa_o2_bce_env_tenv(benv), xa_o2_bce_env_ge0(benv), nlel, nltb, xa_o2_bce_env_maxk(benv))

# Clears all direct `tenv`/`ge0`/`lelen`/`ltbnd`/`maxk` facts for newly bound/shadowed variable names in `benv`.
def xa_o2_bce_clear_names_benv(names, benv):
    if ((names is None) or (pairp(names) is None)):
        return benv
    else:
        x = head(names)
        nm = (str(x) if symbolp(x) else (x if stringp(x) else None))
        if (nm is None):
            return xa_o2_bce_clear_names_benv(tail(names), benv)
        else:
            nshad = xa_avl_put(nm, True, xa_o2_bce_env_shad(benv))
            ntenv = xa_avl_put(nm, 0, xa_o2_bce_env_tenv(benv))
            nge0 = xa_o2_bce_del_key(xa_o2_bce_env_ge0(benv), nm)
            nlel = xa_o2_bce_del_key(xa_o2_bce_env_lelen(benv), nm)
            nltb = xa_o2_bce_del_key(xa_o2_bce_env_ltbnd(benv), nm)
            nmx = xa_o2_bce_del_key(xa_o2_bce_env_maxk(benv), nm)
            return xa_o2_bce_clear_names_benv(tail(names), xa_o2_bce_env_mk(nshad, ntenv, nge0, nlel, nltb, nmx))

# Soundly updates `benv` on lexical rebinding by clearing direct facts and purging relational bounds on shadowed names.
def xa_o2_bce_shadow_names_benv(names, mset, benv):
    return xa_o2_bce_purge_targets_benv(names, xa_o2_bce_clear_names_benv(names, benv))

# Propagates gradual type, `ge0`, `lelen`, `ltbnd`, and `maxk` facts from an unmutated `let`/`let*` RHS
# into `cur-benv`.
def xa_o2_bce_bind_one_fact(vn, rhs, outer_benv, cur_benv, tstate, funs, mset):
    if (not (xa_sb_has_p(vn, mset) is None)):
        return cur_benv
    else:
        rt = xa_typ_infer_val(rhs, xa_o2_bce_env_tenv(outer_benv), tstate)
        ntenv = xa_avl_put(vn, rt, xa_o2_bce_env_tenv(cur_benv))
        nge0 = (
            xa_avl_put(vn, True, xa_o2_bce_env_ge0(cur_benv))
            if al_truthy(xa_o2_bce_arg_ge0_p(rhs, outer_benv, funs, mset))
            else xa_o2_bce_env_ge0(cur_benv)
        )
        ps = xa_o2_bce_expr_lelen_pairs(rhs, outer_benv, funs, mset)
        nlel = xa_o2_bce_add_lelen_list(vn, ps, xa_o2_bce_env_lelen(cur_benv))
        nltb = (
            (
                lambda rhit:
                    (
                        xa_o2_bce_env_ltbnd(cur_benv)
                        if ((rhit is None) or (tail(rhit) is None))
                        else xa_avl_put(vn, tail(rhit), xa_o2_bce_env_ltbnd(cur_benv))
                    )
            )(xa_avl_get(str(rhs), xa_o2_bce_env_ltbnd(outer_benv)))
            if (symbolp(rhs) and (xa_sb_has_p(str(rhs), mset) is None))
            else xa_o2_bce_env_ltbnd(cur_benv)
        )
        nmx = (xa_o2_bce_add_maxk(vn, rhs, xa_o2_bce_env_maxk(cur_benv)) if (numberp(rhs) and al_truthy(xa_fixnum_fits(rhs))) else ((
            lambda mhit:
                (
                    xa_o2_bce_add_maxk(vn, tail(mhit), xa_o2_bce_env_maxk(cur_benv))
                    if ((not (mhit is None)) and numberp(tail(mhit)))
                    else xa_o2_bce_env_maxk(cur_benv)
                )
        )(xa_avl_get(str(rhs), xa_o2_bce_env_maxk(outer_benv))) if (symbolp(rhs) and (xa_sb_has_p(str(rhs), mset) is None)) else xa_o2_bce_env_maxk(cur_benv)))
        return xa_o2_bce_env_mk(xa_o2_bce_env_shad(cur_benv), ntenv, nge0, nlel, nltb, nmx)

# Inserts every container variable from a list of `lelen` pairs into `vn`'s `lelen` entry.
def xa_o2_bce_add_lelen_list(vn, ps, lelen):
    if (ps is None):
        return lelen
    else:
        return xa_o2_bce_add_lelen_list(vn, tail(ps), xa_o2_bce_add_lelen(vn, tail(head(ps)), lelen))

# Counts occurrences of variable `nm` in a `let` binding list to guard against duplicate-binder unsoundness.
def xa_o2_bce_count_bnd(bnds, nm, cnt):
    if (bnds is None):
        return cnt
    elif al_equal(str(xa_mac_bnd_var(head(bnds))), nm):
        return xa_o2_bce_count_bnd(tail(bnds), nm, (cnt + 1))
    else:
        return xa_o2_bce_count_bnd(tail(bnds), nm, cnt)

# Propagates BCE facts across all non-duplicate parallel `let` bindings.
def xa_o2_bce_bind_let_facts(bnds, allb, outer_benv, cur_benv, tstate, funs, mset):
    if (bnds is None):
        return cur_benv
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (pairp(tail(b0)) is None)):
            return xa_o2_bce_bind_let_facts(tail(bnds), allb, outer_benv, cur_benv, tstate, funs, mset)
        else:
            vn = str(xa_mac_bnd_var(b0))
            nb = (
                cur_benv
                if (xa_o2_bce_count_bnd(allb, vn, 0) > 1)
                else xa_o2_bce_bind_one_fact(vn, nth(1, b0), outer_benv, cur_benv, tstate, funs, mset)
            )
            return xa_o2_bce_bind_let_facts(tail(bnds), allb, outer_benv, nb, tstate, funs, mset)

# Checks that a self-recursive call passes both bound parameter `j` and container parameter `k` unchanged
# and unshadowed.
def xa_o2_bce_self_pair_ok_p(args, pnames, j, k, pshad):
    pnj = nth(j, pnames)
    pnk = nth(k, pnames)
    aj = nth(j, args)
    ak = nth(k, args)
    return (
        symbolp(aj) and
        (
            al_equal(str(aj), pnj) and
            (
                al_bool((xa_sb_has_p(pnj, pshad) is None)) and
                (symbolp(ak) and (al_equal(str(ak), pnk) and al_bool((xa_sb_has_p(pnk, pshad) is None))))
            )
        )
    )

# Retains only `(j . k)` `lelen` candidate pairs that a self-recursive call preserves unchanged.
def xa_o2_bce_self_filter_lelen(pairs, args, pnames, pshad, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        pr = head(pairs)
        if al_truthy(xa_o2_bce_self_pair_ok_p(args, pnames, head(pr), tail(pr), pshad)):
            return xa_o2_bce_self_filter_lelen(tail(pairs), args, pnames, pshad, cons(pr, acc))
        else:
            return xa_o2_bce_self_filter_lelen(tail(pairs), args, pnames, pshad, acc)

# Filters `(j . k)` `lelen` candidate pairs against an external call site's proven `arg_j <= (len arg_k)` facts.
def xa_o2_bce_filter_ext_lelen(pairs, args, ptypes, benv, funs, mset, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        pr = head(pairs)
        j = head(pr)
        k = tail(pr)
        ak = nth(k, args)
        ok = (
            (
                lambda vnm:
                    (
                        (
                            (
                                (
                                    lambda ps:
                                        (
                                            lambda pt_k:
                                                xa_o2_bce_lelen_match_vk_p(ps, vnm, pt_k, xa_o2_bce_env_tenv(benv))
                                        )((0 if (ptypes is None) else nth(k, ptypes)))
                                )(xa_o2_bce_expr_lelen_pairs(nth(j, args), benv, funs, mset))
                                if (xa_sb_has_p(vnm, mset) is None)
                                else None
                            )
                            if (not al_equal(vnm, "nil"))
                            else None
                        )
                        if (not al_equal(vnm, "t"))
                        else None
                    )
            )(str(ak))
            if symbolp(ak)
            else None
        )
        if al_truthy(ok):
            return xa_o2_bce_filter_ext_lelen(tail(pairs), args, ptypes, benv, funs, mset, cons(pr, acc))
        else:
            return xa_o2_bce_filter_ext_lelen(tail(pairs), args, ptypes, benv, funs, mset, acc)

# Verifies an incremented loop index `i + k` is guarded by `i < (len ctr)` or `i < bound_j` for a proven `lelen` pair.
def xa_o2_bce_self_lelen_ub_p(ltb, pshad, ge0, lepairs, pnames):
    if (ltb is None):
        return None
    else:
        b = head(ltb)
        if al_eq(head(b), sym("len")):
            if (al_truthy(xa_str_in_list_p(tail(b), pnames)) and (xa_sb_has_p(tail(b), pshad) is None)):
                return True
            else:
                return xa_o2_bce_self_lelen_ub_p(tail(ltb), pshad, ge0, lepairs, pnames)
        else:
            bj = tail(b)
            if ((xa_sb_has_p(bj, pshad) is None) and
                al_truthy(xa_o2_bce_avl_true(bj, ge0)) and
                al_truthy(xa_o2_bce_has_pj_in_pairs_p(bj, pnames, lepairs))):
                return True
            else:
                return xa_o2_bce_self_lelen_ub_p(tail(ltb), pshad, ge0, lepairs, pnames)

# Checks whether parameter name `pj` is the upper-bound variable of any active `(j . k)` `lelen` pair.
def xa_o2_bce_has_pj_in_pairs_p(pj, pnames, lepairs):
    if (lepairs is None):
        return None
    else:
        pr = head(lepairs)
        if al_equal(nth(head(pr), pnames), pj):
            return True
        else:
            return xa_o2_bce_has_pj_in_pairs_p(pj, pnames, tail(lepairs))

# Proves a self-recursive step `(fx+ i k)` (`1 <= k <= 1024`) stays `>= 0` without overflow because `i` is
# `ge0` and upper-bounded (by a parameter's length, a bounded parameter, or a constant `maxk`).
def xa_o2_bce_self_step_ge0_p(arg, pn, pshad, benv, lepairs, funs, pnames):
    if ((pairp(arg) is None) or (symbolp(head(arg)) is None)):
        return None
    else:
        hn = str(head(arg))
        args = tail(arg)
        if ((not al_equal(xa_list_len(args), 2)) or
            (xa_o2_bce_unshad_bi_p(hn, xa_o2_bce_env_shad(benv), funs) is None)):
            return None
        elif (al_equal(hn, "fx+") or al_equal(hn, "+")):
            a0 = head(args)
            a1 = nth(1, args)
            k = (a1 if (symbolp(a0) and al_equal(str(a0), pn) and (xa_sb_has_p(pn, pshad) is None)) else (a0 if (symbolp(a1) and al_equal(str(a1), pn) and (xa_sb_has_p(pn, pshad) is None)) else None))
            if (numberp(k) and (k >= 1) and (k <= 1024)):
                lhit = xa_avl_get(pn, xa_o2_bce_env_ltbnd(benv))
                ge0 = xa_o2_bce_env_ge0(benv)
                return (
                    al_or(
                        xa_o2_bce_avl_true(pn, xa_o2_bce_env_maxk(benv)),
                        lambda: (
                            xa_o2_bce_self_lelen_ub_p(tail(lhit), pshad, ge0, lepairs, pnames)
                            if (not (lhit is None))
                            else None
                        )
                    )
                    if al_truthy(xa_o2_bce_avl_true(pn, ge0))
                    else None
                )
            else:
                return None
        else:
            return None

# Intersects `ge0` parameter flags on a self-recursive call, allowing unchanged pass-through, `>= 0` const,
# or guarded `i + k` steps. `ps` walks the parameter names in step with `flags` and `args`; `pnames` stays the
# whole list, which the step bound check searches.
def xa_o2_bce_merge_self_ge0(flags, args, ps, pnames, pshad, benv, lepairs, funs, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        if al_equal(flg, 0):
            return xa_o2_bce_merge_self_ge0(tail(flags), tail(args), tail(ps), pnames, pshad, benv, lepairs, funs, cons(0, acc))
        else:
            a0 = head(args)
            pn = head(ps)
            ok = (
                True
                if (symbolp(a0) and al_equal(str(a0), pn) and (xa_sb_has_p(pn, pshad) is None))
                else al_or(
                    ((xa_fixnum_fits(a0) if (a0 >= 0) else None) if numberp(a0) else None),
                    lambda: xa_o2_bce_self_step_ge0_p(a0, pn, pshad, benv, lepairs, funs, pnames)
                )
            )
            return xa_o2_bce_merge_self_ge0(tail(flags), tail(args), tail(ps), pnames, pshad, benv, lepairs, funs, cons((1 if al_truthy(ok) else 0), acc))

# Intersects `ge0` parameter flags on an external call site using `xa-o2-bce-arg-ge0-p`.
def xa_o2_bce_merge_ext_ge0(flags, args, benv, funs, mset, acc):
    if (flags is None):
        return reverse(acc)
    else:
        flg = head(flags)
        if al_equal(flg, 0):
            return xa_o2_bce_merge_ext_ge0(tail(flags), tail(args), benv, funs, mset, cons(0, acc))
        else:
            ok = xa_o2_bce_arg_ge0_p(head(args), benv, funs, mset)
            return xa_o2_bce_merge_ext_ge0(tail(flags), tail(args), benv, funs, mset, cons((1 if al_truthy(ok) else 0), acc))

# Marks a function as escaped (first-class value or arity mismatch) in the BCE table, clearing all its
# range invariants.
def xa_o2_bce_mark_esc(nm, tbl):
    ent = xa_sb_get_val(nm, tbl)
    if (ent is None):
        return tbl
    elif al_truthy(nth(0, ent)):
        return tbl
    else:
        return xa_sb_put(nm, [True, nth(1, ent), None, None, None, None], tbl)

# Return true if every flag in a BCE `ge0` flag list is already `0`.
def xa_o2_bce_flags_all_zero_p(fs):
    if (fs is None):
        return True
    elif al_equal(head(fs), 1):
        return None
    else:
        return xa_o2_bce_flags_all_zero_p(tail(fs))

# Records a direct call site against the BCE table in `lelen`, `ge0`, or `both` mode for fixpoint convergence.
def xa_o2_bce_record_call(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl):
    ent = xa_sb_get_val(hn, tbl)
    if (ent is None):
        return tbl
    elif al_truthy(nth(0, ent)):
        return tbl
    else:
        frec = xa_sb_get_val(hn, funs)
        if (not al_equal(xa_list_len(args), nth(1, frec))):
            return xa_o2_bce_mark_esc(hn, tbl)
        else:
            olel = nth(2, ent)
            oge0 = nth(3, ent)
            oseen = nth(1, ent)
            if (al_truthy(oseen) and
                (olel is None) and
                al_truthy(xa_o2_bce_flags_all_zero_p(oge0)) and
                (nth(4, ent) is None) and
                (nth(5, ent) is None)):
                return tbl
            else:
                fi = xa_sb_get_val(hn, finfo)
                pnames = nth(0, fi)
                ptypes = nth(1, fi)
                rel = xa_o2_bce_rel_merge(hn, args, curfn, ent, pshad, mset, funs, finfo, tstate)
                if al_eq(mode, sym("both")):
                    nlel = (None if (olel is None) else (xa_o2_bce_self_filter_lelen(olel, args, pnames, pshad, None) if al_equal(hn, curfn) else xa_o2_bce_filter_ext_lelen(olel, args, ptypes, benv, funs, mset, None)))
                    nge0 = (
                        xa_o2_bce_merge_self_ge0(oge0, args, pnames, pnames, pshad, benv, nlel, funs, None)
                        if al_equal(hn, curfn)
                        else xa_o2_bce_merge_ext_ge0(oge0, args, benv, funs, mset, None)
                    )
                    nseen = (oseen if al_truthy(oseen) else al_bool((not al_equal(hn, curfn))))
                    return xa_sb_put(hn, xa_append_fast([None, nseen, nlel, nge0], rel), tbl)
                elif al_eq(mode, sym("lelen")):
                    nlel = (None if (olel is None) else (xa_o2_bce_self_filter_lelen(olel, args, pnames, pshad, None) if al_equal(hn, curfn) else xa_o2_bce_filter_ext_lelen(olel, args, ptypes, benv, funs, mset, None)))
                    nseen = (oseen if al_truthy(oseen) else al_bool((not al_equal(hn, curfn))))
                    return xa_sb_put(hn, xa_append_fast([None, nseen, nlel, oge0], rel), tbl)
                else:
                    nge0 = (
                        xa_o2_bce_merge_self_ge0(oge0, args, pnames, pnames, pshad, benv, olel, funs, None)
                        if al_equal(hn, curfn)
                        else xa_o2_bce_merge_ext_ge0(oge0, args, benv, funs, mset, None)
                    )
                    nseen = (oseen if al_truthy(oseen) else al_bool((not al_equal(hn, curfn))))
                    return xa_sb_put(hn, xa_append_fast([None, nseen, olel, nge0], rel), tbl)

# Pushes `and`/`or` operands onto the BCE stack, refining `benv` across short-circuiting left-to-right conditions.
def xa_o2_bce_push_andor(args, isand, benv, pshad, funs, mset, stk):
    if (args is None):
        return stk
    elif (tail(args) is None):
        return cons([head(args), benv, pshad], stk)
    else:
        a0 = head(args)
        nb = xa_o2_bce_narrow(a0, isand, benv, funs, mset)
        return xa_o2_bce_push_andor(tail(args), isand, nb, pshad, funs, mset, cons([a0, benv, pshad], stk))

# Pushes `cond` clauses onto the BCE stack, refining each body with its test true and later clauses with
# earlier tests false.
def xa_o2_bce_push_cond(cls, benv, pshad, funs, globs, mset, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if (pairp(cl) is None):
            return xa_o2_bce_push_cond(tail(cls), benv, pshad, funs, globs, mset, stk)
        else:
            tst = head(cl)
            cbody = tail(cl)
            isdef = xa_o2_tf_cond_kw_p(tst, xa_o2_bce_env_shad(benv), funs, globs)
            tbenv = (benv if al_truthy(isdef) else xa_o2_bce_narrow(tst, True, benv, funs, mset))
            nbenv = (
                benv
                if (al_truthy(isdef) or
                    al_truthy(xa_cond_is_default_p(tst, xa_avl_get("t", xa_o2_bce_env_shad(benv)))))
                else xa_o2_bce_narrow(tst, None, benv, funs, mset)
            )
            s1 = xa_pure_push_items(cbody, tbenv, pshad, stk)
            s2 = (s1 if al_truthy(isdef) else cons([tst, benv, pshad], s1))
            return xa_o2_bce_push_cond(tail(cls), nbenv, pshad, funs, globs, mset, s2)

# Pushes `case` clause bodies onto the BCE call-site scanner stack.
def xa_o2_bce_push_case(cls, benv, pshad, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        s1 = (xa_pure_push_items(tail(cl), benv, pshad, stk) if pairp(cl) else stk)
        return xa_o2_bce_push_case(tail(cls), benv, pshad, s1)

# Sequentially pushes `let*` RHSs, shadowing and propagating BCE facts into each subsequent binding and body.
def xa_o2_bce_push_letstar(bnds, lbody, benv, pshad, tstate, funs, mset, stk):
    if (bnds is None):
        return xa_pure_push_items(lbody, benv, pshad, stk)
    else:
        b0 = head(bnds)
        if ((pairp(b0) is None) or (pairp(tail(b0)) is None) or (symbolp(xa_mac_bnd_var(b0)) is None)):
            return xa_o2_bce_push_letstar(tail(bnds), lbody, benv, pshad, tstate, funs, mset, stk)
        else:
            vsym = xa_mac_bnd_var(b0)
            vn = str(vsym)
            rhs = nth(1, b0)
            s1 = cons([rhs, benv, pshad], stk)
            b1 = xa_o2_bce_shadow_names_benv([vsym], mset, benv)
            nb0 = xa_o2_bce_bind_one_fact(vn, rhs, benv, b1, tstate, funs, mset)
            nb = xa_o2_bce_purge_targets_benv([vn], nb0)
            return xa_o2_bce_push_letstar(tail(bnds), lbody, nb, xa_avl_put(vn, True, pshad), tstate, funs, mset, s1)

# Pushes only compound expressions and symbols present in `tbl` onto the BCE call-site scanner stack.
def xa_o2_bce_push_list_tbl(xs, benv, pshad, tbl, stk):
    if (xs is None):
        return stk
    else:
        x = head(xs)
        return xa_o2_bce_push_list_tbl(tail(xs), benv, pshad, tbl, (
            cons([x, benv, pshad], stk)
            if (pairp(x) or (symbolp(x) and al_truthy(xa_sb_has_p(str(x), tbl))))
            else stk
        ))

# Explicit-stack BCE call-site scanner tracking flow-sensitive `>= 0` and `< (len c)` facts across `if`, `cond`,
# `and`/`or`, `let`/`let*`, and `while`.
def xa_o2_bce_scan_loop(stk, curfn, mode, tstate, funs, globs, mset, finfo, tbl):
    if (stk is None):
        return tbl
    else:
        top = head(stk)
        rem = tail(stk)
        expr = nth(0, top)
        benv = nth(1, top)
        pshad = nth(2, top)
        shad = xa_o2_bce_env_shad(benv)
        if symbolp(expr):
            nm = str(expr)
            if (al_truthy(xa_sb_has_p(nm, tbl)) and (xa_sb_has_p(nm, shad) is None)):
                return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, xa_o2_bce_mark_esc(nm, tbl))
            else:
                return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
        elif (pairp(expr) is None):
            return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
        else:
            hd = head(expr)
            args = tail(expr)
            if (symbolp(hd) is None):
                return xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(expr, benv, pshad, tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("if")):
                    argc = xa_list_len(args)
                    if ((argc < 2) or (argc > 3)):
                        return xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(args, benv, pshad, tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    else:
                        tst = head(args)
                        s1 = (
                            (
                                lambda e2:
                                    (
                                        cons([e2, xa_o2_bce_narrow(tst, None, benv, funs, mset), pshad], rem)
                                        if (pairp(e2) or (symbolp(e2) and al_truthy(xa_sb_has_p(str(e2), tbl))))
                                        else rem
                                    )
                            )(nth(2, args))
                            if al_num_eq(argc, 3)
                            else rem
                        )
                        e1 = nth(1, args)
                        s2 = (
                            cons([e1, xa_o2_bce_narrow(tst, True, benv, funs, mset), pshad], s1)
                            if (pairp(e1) or (symbolp(e1) and al_truthy(xa_sb_has_p(str(e1), tbl))))
                            else s1
                        )
                        return xa_o2_bce_scan_loop((
                            cons([tst, benv, pshad], s2)
                            if (pairp(tst) or (symbolp(tst) and al_truthy(xa_sb_has_p(str(tst), tbl))))
                            else s2
                        ), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("and")):
                    return xa_o2_bce_scan_loop(xa_o2_bce_push_andor(args, True, benv, pshad, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("or")):
                    return xa_o2_bce_scan_loop(xa_o2_bce_push_andor(args, None, benv, pshad, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_o2_bce_scan_loop(xa_o2_bce_push_cond(args, benv, pshad, funs, globs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("case")):
                    s1 = (
                        cons([head(args), benv, pshad], xa_o2_bce_push_case(tail(args), benv, pshad, rem))
                        if pairp(args)
                        else rem
                    )
                    return xa_o2_bce_scan_loop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("let")):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (xa_o2_sc_let_bnds_ok_p(head(args)) is None)):
                        return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    else:
                        bnds = head(args)
                        bnames = xa_cap_let_names(bnds, None)
                        b1 = xa_o2_bce_shadow_names_benv(bnames, mset, benv)
                        nb0 = xa_o2_bce_bind_let_facts(bnds, bnds, benv, b1, tstate, funs, mset)
                        nb = xa_o2_bce_purge_targets_benv(bnames, nb0)
                        s1 = xa_o2_bce_push_list_tbl(tail(args), nb, xa_sym_set_add_list(bnames, pshad), tbl, rem)
                        return xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(xa_o2_collect_rhss(bnds, None), benv, pshad, tbl, s1), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("let*")):
                    if ((pairp(args) is None) or (pairp(tail(args)) is None)):
                        return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    else:
                        return xa_o2_bce_scan_loop(xa_o2_bce_push_letstar(head(args), tail(args), benv, pshad, tstate, funs, mset, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("mv-let")):
                    if ((pairp(args) is None) or
                        (pairp(tail(args)) is None) or
                        (xa_asm_proper_list_p(head(args)) is None) or
                        (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    else:
                        vars = head(args)
                        nb = xa_o2_bce_shadow_names_benv(vars, mset, benv)
                        s1 = cons(
                            [nth(1, args), benv, pshad],
                            xa_o2_bce_push_list_tbl(tail(tail(args)), nb, xa_sym_set_add_list(vars, pshad), tbl, rem)
                        )
                        return xa_o2_bce_scan_loop(s1, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                elif al_equal(__xar_case_k, sym("lambda")):
                    if ((pairp(args) is None) or
                        (xa_asm_proper_list_p(head(args)) is None) or
                        (xa_o2_sc_all_syms_p(head(args)) is None)):
                        return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                    else:
                        ps = head(args)
                        nb = xa_o2_bce_shadow_names_benv(ps, mset, benv)
                        return xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(tail(args), nb, xa_sym_set_add_list(ps, pshad), tbl, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                else:
                    hn = str(hd)
                    if ((al_len(hn) > 0) and al_num_eq(al_at(hn, 0), 95)):
                        if al_equal(hn, "__xa_vec_lit"):
                            return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                        elif al_equal(hn, "__xa_while"):
                            if (pairp(args) is None):
                                return xa_o2_bce_scan_loop(rem, curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                            else:
                                s1 = xa_o2_bce_push_list_tbl(tail(args), xa_o2_bce_narrow(head(args), True, benv, funs, mset), pshad, tbl, rem)
                                return xa_o2_bce_scan_loop(cons([head(args), benv, pshad], s1), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                        elif (al_equal(hn, "__xa_setq") or al_equal(hn, "__xa_uniq")):
                            return xa_o2_bce_scan_loop((cons([nth(1, args), benv, pshad], rem) if pairp(tail(args)) else rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl)
                        else:
                            tbl2 = (
                                xa_o2_bce_record_call(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl)
                                if (al_truthy(xa_sb_has_p(hn, tbl)) and (xa_sb_has_p(hn, shad) is None))
                                else tbl
                            )
                            return xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(args, benv, pshad, tbl2, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl2)
                    else:
                        tbl2 = (
                            xa_o2_bce_record_call(hn, args, curfn, mode, benv, pshad, mset, funs, finfo, tstate, tbl)
                            if (al_truthy(xa_sb_has_p(hn, tbl)) and (xa_sb_has_p(hn, shad) is None))
                            else tbl
                        )
                        return xa_o2_bce_scan_loop(xa_o2_bce_push_list_tbl(args, benv, pshad, tbl2, rem), curfn, mode, tstate, funs, globs, mset, finfo, tbl2)

# Generates all candidate `(bound-param-idx . ctr-param-idx)` `lelen` pairs for unmutated parameters of a
# `def-` function.
def xa_o2_bce_seed_lelen(pnames, ptypes, idx, allnames, alltypes, mset, seen, acc):
    if (pnames is None):
        return reverse(acc)
    else:
        pn = head(pnames)
        pt = (0 if (ptypes is None) else head(ptypes))
        rpt = (None if (ptypes is None) else tail(ptypes))
        okj = (
            al_bool((not al_equal(pn, "nil"))) and
            (
                al_bool((not al_equal(pn, "t"))) and
                (
                    al_bool((xa_sb_has_p(pn, seen) is None)) and
                    (al_bool((xa_sb_has_p(pn, mset) is None)) and (al_equal(pt, 0) or al_equal(pt, 1)))
                )
            )
        )
        nacc = (xa_o2_bce_seed_lelen_k(idx, pn, allnames, alltypes, 0, mset, acc) if al_truthy(okj) else acc)
        return xa_o2_bce_seed_lelen(tail(pnames), rpt, (idx + 1), allnames, alltypes, mset, xa_avl_put(pn, True, seen), nacc)

# Pairs candidate bound parameter `j` with every distinct unmutated container-compatible parameter `k`.
def xa_o2_bce_seed_lelen_k(j, pnj, klist, ktypes, k, mset, acc):
    if (klist is None):
        return acc
    else:
        pnk = head(klist)
        ptk = (0 if (ktypes is None) else head(ktypes))
        rptk = (None if (ktypes is None) else tail(ktypes))
        okk = (
            (
                (
                    (
                        (True if al_equal(ptk, 0) else xa_o2_bce_ctr_typ_p(ptk))
                        if (xa_sb_has_p(pnk, mset) is None)
                        else None
                    )
                    if (not al_equal(pnk, "t"))
                    else None
                )
                if (not al_equal(pnk, "nil"))
                else None
            )
            if (not al_equal(j, k))
            else None
        )
        return xa_o2_bce_seed_lelen_k(j, pnj, tail(klist), rptk, (k + 1), mset, (cons(cons(j, k), acc) if al_truthy(okk) else acc))

# Initializes per-parameter `ge0` candidate flags (`1` for unique unmutated `any`/`i64` params, `0` otherwise).
def xa_o2_bce_seed_ge0(pnames, ptypes, mset, seen, acc):
    if (pnames is None):
        return reverse(acc)
    else:
        pn = head(pnames)
        pt = (0 if (ptypes is None) else head(ptypes))
        rpt = (None if (ptypes is None) else tail(ptypes))
        ok = (
            al_bool((not al_equal(pn, "nil"))) and
            (
                al_bool((not al_equal(pn, "t"))) and
                (
                    al_bool((xa_sb_has_p(pn, seen) is None)) and
                    (al_bool((xa_sb_has_p(pn, mset) is None)) and (al_equal(pt, 0) or al_equal(pt, 1)))
                )
            )
        )
        return xa_o2_bce_seed_ge0(tail(pnames), rpt, mset, xa_avl_put(pn, True, seen), cons((1 if al_truthy(ok) else 0), acc))

# True for a parameter type that may hold a vector (untyped, an indexed container, or a length-indexed vector).
def xa_o2_bce_vec_typ_p(pt):
    return (
        True
        if al_equal(pt, 0)
        else al_or(xa_o2_bce_ctr_typ_p(pt), lambda: (xa_typ_is_vecn_p(pt) if stringp(pt) else None))
    )

# Candidate `eql` pairs over the unique, unmutated vector-typed parameters (none past 8 parameters).
def xa_o2_bce_seed_eql(pnames, ptypes, mset):
    if (xa_list_len(pnames) > 8):
        return None
    else:
        return xa_o2_bce_seed_eql_j(pnames, ptypes, 0, pnames, ptypes, mset, None)

# Pairs parameter `j` (and each later one) with every later vector-typed parameter.
def xa_o2_bce_seed_eql_j(ps, pts, j, allnames, alltypes, mset, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_o2_bce_seed_eql_j(tail(ps), (tail(pts) if pairp(pts) else None), al_wrap((j + 1)), allnames, alltypes, mset, (
            xa_o2_bce_seed_eql_k(tail(ps), (tail(pts) if pairp(pts) else None), j, al_wrap((j + 1)), allnames, mset, acc)
            if al_truthy(xa_o2_bce_rel_param_ok_p(head(ps), (head(pts) if pairp(pts) else 0), allnames, mset))
            else acc
        ))

# Adds the pairs `(j . k)` for every eligible parameter `k` of `ps`.
def xa_o2_bce_seed_eql_k(ps, pts, j, k, allnames, mset, acc):
    if (ps is None):
        return acc
    else:
        return xa_o2_bce_seed_eql_k(tail(ps), (tail(pts) if pairp(pts) else None), j, al_wrap((k + 1)), allnames, mset, (
            cons(cons(j, k), acc)
            if al_truthy(xa_o2_bce_rel_param_ok_p(head(ps), (head(pts) if pairp(pts) else 0), allnames, mset))
            else acc
        ))

# A parameter may carry a length relation: a vector-typed name occurring once and never mutated.
def xa_o2_bce_rel_param_ok_p(pn, pt, allnames, mset):
    return (
        (
            (
                (xa_o2_bce_vec_typ_p(pt) if al_num_eq(xa_o2_bce_name_count(pn, allnames, 0), 1) else None)
                if (xa_sb_has_p(pn, mset) is None)
                else None
            )
            if (not al_equal(pn, "t"))
            else None
        )
        if (not al_equal(pn, "nil"))
        else None
    )

# Occurrences of name `nm` in a parameter name list.
def xa_o2_bce_name_count(nm, names, n):
    if (names is None):
        return n
    elif al_equal(head(names), nm):
        return xa_o2_bce_name_count(nm, tail(names), al_wrap((n + 1)))
    else:
        return xa_o2_bce_name_count(nm, tail(names), n)

# Candidate `lenk` entries `(j . nil)` over the eligible vector-typed parameters.
def xa_o2_bce_seed_lenk(ps, pts, j, allnames, mset, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_o2_bce_seed_lenk(tail(ps), (tail(pts) if pairp(pts) else None), al_wrap((j + 1)), allnames, mset, (
            cons(cons(j, None), acc)
            if al_truthy(xa_o2_bce_rel_param_ok_p(head(ps), (head(pts) if pairp(pts) else 0), allnames, mset))
            else acc
        ))

# `(pnames . ptypes)` of the calling definition `curfn` (nil at top level or without a type table).
def xa_o2_bce_caller_info(curfn, tstate, funs):
    frec = (None if al_equal(curfn, "") else xa_sb_get_val(curfn, funs))
    fth = (None if (frec is None) else xa_sb_get_val(curfn, nth(1, tstate)))
    if ((frec is None) or (fth is None)):
        return None
    else:
        return cons(xa_be_leaf_sp_ty_list(nth(2, frec), None), head(fth))

# Declared type of the caller parameter that argument `arg` names, when the name is a unique caller parameter that
# no inner binder (`pshad`) or assignment (`mset`) rebinds; else nil.
def xa_o2_bce_arg_ptype(arg, pshad, mset, cinfo):
    if ((cinfo is None) or (symbolp(arg) is None)):
        return None
    else:
        nm = str(arg)
        if (al_truthy(xa_sb_has_p(nm, pshad)) or
            al_truthy(xa_sb_has_p(nm, mset)) or
            (not al_num_eq(xa_o2_bce_name_count(nm, head(cinfo), 0), 1))):
            return None
        else:
            return xa_o2_bce_ptype_of(nm, head(cinfo), tail(cinfo))

# Type paired with name `nm` in parallel name/type lists.
def xa_o2_bce_ptype_of(nm, pnames, ptypes):
    if ((pnames is None) or (not pairp(ptypes))):
        return None
    elif al_equal(head(pnames), nm):
        return head(ptypes)
    else:
        return xa_o2_bce_ptype_of(nm, tail(pnames), tail(ptypes))

# True when two call arguments are the same unmutated variable.
def xa_o2_bce_same_var_p(a1, a2, mset):
    return (
        symbolp(a1) and
        (
            symbolp(a2) and
            (
                al_equal(str(a1), str(a2)) and
                (
                    al_bool((not al_equal(str(a1), "nil"))) and
                    (al_bool((not al_equal(str(a1), "t"))) and al_bool((xa_sb_has_p(str(a1), mset) is None)))
                )
            )
        )
    )

# True when an outside call's arguments `a1`, `a2` are provably equally long (see the section comment).
def xa_o2_bce_ext_eql_p(a1, a2, pshad, mset, cinfo):
    return al_or(
        xa_o2_bce_same_var_p(a1, a2, mset),
        lambda: (
            lambda t1, t2:
                (
                    (
                        (
                            lambda s1, s2, l1, l2:
                                (
                                    (stringp(s1) and al_equal(s1, s2)) or
                                    (numberp(l1) and (numberp(l2) and al_bool(al_num_eq(l1, l2))))
                                )
                        )(xa_vecn_desc_sym_name(t1), xa_vecn_desc_sym_name(t2), xa_typ_vecn_len(t1), xa_typ_vecn_len(t2))
                        if stringp(t2)
                        else None
                    )
                    if stringp(t1)
                    else None
                )
        )(xa_o2_bce_arg_ptype(a1, pshad, mset, cinfo), xa_o2_bce_arg_ptype(a2, pshad, mset, cinfo))
    )

# True when a self call passes parameter `j` through unchanged (its own unrebound name).
def xa_o2_bce_self_pass_p(args, pnames, j, pshad):
    a = nth(j, args)
    pn = nth(j, pnames)
    return (symbolp(a) and (al_equal(str(a), pn) and al_bool((xa_sb_has_p(pn, pshad) is None))))

# `eql` pairs one call keeps.
def xa_o2_bce_eql_filter(prs, args, pnames, self, pshad, mset, cinfo, acc):
    if (prs is None):
        return reverse(acc)
    else:
        j = head(head(prs))
        k = tail(head(prs))
        ok = (
            al_or(
                (
                    xa_o2_bce_self_pass_p(args, pnames, k, pshad)
                    if al_truthy(xa_o2_bce_self_pass_p(args, pnames, j, pshad))
                    else None
                ),
                lambda: xa_o2_bce_same_var_p(nth(j, args), nth(k, args), mset)
            )
            if al_truthy(self)
            else xa_o2_bce_ext_eql_p(nth(j, args), nth(k, args), pshad, mset, cinfo)
        )
        return xa_o2_bce_eql_filter(tail(prs), args, pnames, self, pshad, mset, cinfo, (cons(head(prs), acc) if al_truthy(ok) else acc))

# `lenk` entries one call keeps: a self call must pass the parameter through, and an outside call must pass a caller
# parameter of literal length `L`, which fixes an unset `K` and must equal a set one.
def xa_o2_bce_lenk_filter(ens, args, pnames, self, pshad, mset, cinfo, acc):
    if (ens is None):
        return reverse(acc)
    else:
        j = head(head(ens))
        k = tail(head(ens))
        l = (
            None
            if al_truthy(self)
            else (
                lambda pt:
                    (xa_typ_vecn_len(pt) if stringp(pt) else None)
            )(xa_o2_bce_arg_ptype(nth(j, args), pshad, mset, cinfo))
        )
        nk = ((cons(sym("keep"), k) if al_truthy(xa_o2_bce_self_pass_p(args, pnames, j, pshad)) else None) if al_truthy(self) else (None if (not numberp(l)) else (cons(sym("keep"), l) if (k is None) else (cons(sym("keep"), k) if al_num_eq(k, l) else None))))
        return xa_o2_bce_lenk_filter(tail(ens), args, pnames, self, pshad, mset, cinfo, (acc if (nk is None) else cons(cons(j, tail(nk)), acc)))

# New `(eql lenk)` slots of callee entry `ent` after one direct call `(hn args...)` from `curfn`.
def xa_o2_bce_rel_merge(hn, args, curfn, ent, pshad, mset, funs, finfo, tstate):
    oeq = nth(4, ent)
    olk = nth(5, ent)
    if ((oeq is None) and (olk is None)):
        return [None, None]
    else:
        pnames = nth(0, xa_sb_get_val(hn, finfo))
        self = al_equal(hn, curfn)
        cinfo = (None if al_truthy(self) else xa_o2_bce_caller_info(curfn, tstate, funs))
        return [
            xa_o2_bce_eql_filter(oeq, args, pnames, self, pshad, mset, cinfo, None),
            xa_o2_bce_lenk_filter(olk, args, pnames, self, pshad, mset, cinfo, None)
        ]

# Maps finalized `eql` index pairs to parameter-name pairs.
def xa_o2_bce_collect_eql(pnames, prs, acc):
    if (prs is None):
        return reverse(acc)
    else:
        return xa_o2_bce_collect_eql(pnames, tail(prs), cons(cons(nth(head(head(prs)), pnames), nth(tail(head(prs)), pnames)), acc))

# Maps finalized `lenk` entries with a fixed length to `(param-name . K)`.
def xa_o2_bce_collect_lenk(pnames, ens, acc):
    if (ens is None):
        return reverse(acc)
    elif numberp(tail(head(ens))):
        return xa_o2_bce_collect_lenk(pnames, tail(ens), cons(cons(nth(head(head(ens)), pnames), tail(head(ens))), acc))
    else:
        return xa_o2_bce_collect_lenk(pnames, tail(ens), acc)

# Seeds untraced, non-exported `defun-local` functions with initial `lelen` and `ge0` candidate invariants for BCE,
# skipping functions with no candidate facts and reusing precomputed `mres-tbl` entries when available.
def xa_o2_bce_init_cands_with(names, mod, hasexps, expset, tfn, funs, ftypes, mres_tbl, finfo, tbl):
    if (names is None):
        return cons(finfo, tbl)
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        if (frec is None):
            return xa_o2_bce_init_cands_with(tail(names), mod, hasexps, expset, tfn, funs, ftypes, mres_tbl, finfo, tbl)
        else:
            fid = head(frec)
            arity = nth(1, frec)
            params = nth(2, frec)
            body = nth(3, frec)
            lhit = xa_sb_get(fn, xa_cmod_xcmlocals(mod))
            isloc = (tail(lhit) if (not (lhit is None)) else None)
            isexp = al_bool((not (xa_sb_has_p(fn, expset) is None)))
            if ((isloc is None) or
                al_truthy(isexp) or
                (fid <= 0) or
                (arity <= 0) or
                (body is None) or
                al_truthy(xa_trace_matches_p(tfn, fn)) or
                al_equal(fn, "xa-std-lparen") or
                al_equal(fn, "xa-std-rparen") or
                al_truthy(xa_air_l_cw_hook_name_p(fn))):
                return xa_o2_bce_init_cands_with(tail(names), mod, hasexps, expset, tfn, funs, ftypes, mres_tbl, finfo, tbl)
            else:
                mhit = xa_sb_get_val(fn, mres_tbl)
                mres = (mhit if (not (mhit is None)) else xa_analyze_fn_body_with(params, body))
                mset = nth(2, mres)
                pnames = xa_be_leaf_sp_ty_list(params, None)
                fthit = xa_sb_get_val(fn, ftypes)
                ptypes = (None if (fthit is None) else head(fthit))
                le0 = xa_o2_bce_seed_lelen(pnames, ptypes, 0, pnames, ptypes, mset, None, None)
                ge0 = xa_o2_bce_seed_ge0(pnames, ptypes, mset, None, None)
                eq0 = xa_o2_bce_seed_eql(pnames, ptypes, mset)
                lk0 = xa_o2_bce_seed_lenk(pnames, ptypes, 0, pnames, mset, None)
                if ((le0 is None) and (xa_typ_has_one_p(ge0) is None) and (eq0 is None) and (lk0 is None)):
                    return xa_o2_bce_init_cands_with(tail(names), mod, hasexps, expset, tfn, funs, ftypes, mres_tbl, finfo, tbl)
                else:
                    shad0 = xa_sym_set_add_list(params, None)
                    tenv0 = xa_typ_env_bind_params(params, ptypes, None)
                    nfinfo = xa_sb_put(fn, [pnames, ptypes, mset, shad0, tenv0], finfo)
                    ntbl = xa_sb_put(fn, [None, None, le0, ge0, eq0, lk0], tbl)
                    return xa_o2_bce_init_cands_with(tail(names), mod, hasexps, expset, tfn, funs, ftypes, mres_tbl, nfinfo, ntbl)

# Populates a function's entry `benv` `lelen` map from its currently proven `(j . k)` parameter pairs.
def xa_o2_bce_seed_fn_lelen(pairs, pnames, lelen):
    if (pairs is None):
        return lelen
    else:
        pr = head(pairs)
        return xa_o2_bce_seed_fn_lelen(tail(pairs), pnames, xa_o2_bce_add_lelen(nth(head(pr), pnames), nth(tail(pr), pnames), lelen))

# Populates a function's entry `benv` `ge0` set from its currently proven `ge0` parameter flags.
def xa_o2_bce_seed_fn_ge0(pnames, flags, ge0):
    if ((pnames is None) or (flags is None)):
        return ge0
    elif al_equal(head(flags), 1):
        return xa_o2_bce_seed_fn_ge0(tail(pnames), tail(flags), xa_avl_put(head(pnames), True, ge0))
    else:
        return xa_o2_bce_seed_fn_ge0(tail(pnames), tail(flags), ge0)

# Constructs a function's entry BCE environment (`benv`) combining parameter types with current
# inter-procedural `ge0`/`lelen` proofs.
def xa_o2_bce_fn_benv0(fn, funs, ftypes, tbl, finfo):
    fi = xa_sb_get_val(fn, finfo)
    if (not (fi is None)):
        pnames = nth(0, fi)
        shad0 = nth(3, fi)
        tenv0 = nth(4, fi)
        ent = xa_sb_get_val(fn, tbl)
        if ((ent is None) or al_truthy(nth(0, ent))):
            return xa_o2_bce_env_mk(shad0, tenv0, None, None, None, None)
        else:
            ge0 = xa_o2_bce_seed_fn_ge0(pnames, nth(3, ent), None)
            lelen = xa_o2_bce_seed_fn_lelen(nth(2, ent), pnames, None)
            return xa_o2_bce_env_mk(shad0, tenv0, ge0, lelen, None, None)
    else:
        frec = xa_sb_get_val(fn, funs)
        params = nth(2, frec)
        fthit = xa_sb_get_val(fn, ftypes)
        ptypes = (None if (fthit is None) else head(fthit))
        shad0 = xa_sym_set_add_list(params, None)
        tenv0 = xa_typ_env_bind_params(params, ptypes, None)
        return xa_o2_bce_env_mk(shad0, tenv0, None, None, None, None)

# Runs one BCE call-site/escape scan sweep across function bodies mentioning any BCE candidate, reusing `mres-tbl`.
def xa_o2_bce_scan_defuns_with(names, mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl):
    if (names is None):
        return tbl
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        body = nth(3, frec)
        if ((body is None) or (xa_o2_body_mentions_tbl_loop(body, tbl) is None)):
            return xa_o2_bce_scan_defuns_with(tail(names), mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl)
        else:
            params = nth(2, frec)
            fi = xa_sb_get_val(fn, finfo)
            mset = (nth(2, fi) if (not (fi is None)) else (nth(2, xa_sb_get_val(fn, mres_tbl)) if (not (xa_sb_get_val(fn, mres_tbl) is None)) else nth(2, xa_analyze_fn_body_with(params, body))))
            benv0 = xa_o2_bce_fn_benv0(fn, funs, ftypes, tbl, finfo)
            tstate = [fn, ftypes, stypes, mset, sym("sound"), funs]
            ntbl = xa_o2_bce_scan_loop(xa_pure_push_items(body, benv0, None, None), fn, mode, tstate, funs, globs, mset, finfo, tbl)
            return xa_o2_bce_scan_defuns_with(tail(names), mode, funs, globs, ftypes, stypes, finfo, mres_tbl, ntbl)

# Executes one full BCE analysis sweep across all module functions and top-level forms with optional `mres-tbl`.
def xa_o2_bce_run_pass_with(names, tops, mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl):
    t1 = xa_o2_bce_scan_defuns_with(names, mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl)
    if ((tops is None) or (xa_o2_body_mentions_tbl_loop(tops, t1) is None)):
        return t1
    else:
        tmset = xa_typ_scan_mset_loop(tops, None)
        benv0 = xa_o2_bce_env_mk(None, None, None, None, None, None)
        tstate = ["", ftypes, stypes, tmset, sym("sound"), funs]
        return xa_o2_bce_scan_loop(xa_pure_push_items(tops, benv0, None, None), "", mode, tstate, funs, globs, tmset, finfo, t1)

# Diffs two BCE summary tables over the function list and returns names whose entry-env facts (`esc`, `lelen`, `ge0`)
# actually changed (ignoring the `called` bit, which does not affect `xa-o2-bce-fn-benv0`).
def xa_o2_bce_changed_names(names, t1, t2, acc):
    if (names is None):
        return reverse(acc)
    else:
        fn = head(names)
        h1 = xa_sb_get_val(fn, t1)
        h2 = xa_sb_get_val(fn, t2)
        if (al_equal(h1, h2) or
            ((not (h1 is None)) and
                (not (h2 is None)) and
                al_equal(nth(0, h1), nth(0, h2)) and
                al_equal(nth(2, h1), nth(2, h2)) and
                al_equal(nth(3, h1), nth(3, h2)) and
                al_equal(nth(4, h1), nth(4, h2)) and
                al_equal(nth(5, h1), nth(5, h2)))):
            return xa_o2_bce_changed_names(tail(names), t1, t2, acc)
        else:
            return xa_o2_bce_changed_names(tail(names), t1, t2, cons(fn, acc))

# Iterates BCE inter-procedural analysis over only the dirty function subset (up to 64 rounds), reusing `mres-tbl`.
def xa_o2_bce_fixpt_dirty_with(allnames, dirty, mode, round, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl):
    if (round >= 64):
        return None
    else:
        ntbl = xa_o2_bce_scan_defuns_with(dirty, mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl)
        ndirty = xa_o2_bce_changed_names(allnames, tbl, ntbl, None)
        if (ndirty is None):
            return ntbl
        else:
            return xa_o2_bce_fixpt_dirty_with(allnames, ndirty, mode, (round + 1), funs, globs, ftypes, stypes, finfo, mres_tbl, ntbl)

# Iterates `xa-o2-bce-run-pass-with` up to 64 rounds until inter-procedural `ge0`/`lelen` invariants stabilize.
def xa_o2_bce_fixpt_with(names, tops, mode, round, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl):
    if (round >= 64):
        return None
    else:
        ntbl = xa_o2_bce_run_pass_with(names, tops, mode, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl)
        dirty = xa_o2_bce_changed_names(names, tbl, ntbl, None)
        if (dirty is None):
            return ntbl
        else:
            return xa_o2_bce_fixpt_dirty_with(names, dirty, mode, (round + 1), funs, globs, ftypes, stypes, finfo, mres_tbl, ntbl)

# Extracts parameter names whose finalized BCE `ge0` flag remained `1`.
def xa_o2_bce_collect_ge0(pnames, flags, acc):
    if ((pnames is None) or (flags is None)):
        return reverse(acc)
    else:
        return xa_o2_bce_collect_ge0(tail(pnames), tail(flags), (cons(head(pnames), acc) if al_equal(head(flags), 1) else acc))

# Maps finalized `(bound-idx . ctr-idx)` BCE `lelen` pairs into `(bound-name . ctr-name)` pairs.
def xa_o2_bce_collect_lelen(pnames, pairs, acc):
    if (pairs is None):
        return reverse(acc)
    else:
        pr = head(pairs)
        return xa_o2_bce_collect_lelen(pnames, tail(pairs), cons(cons(nth(head(pr), pnames), nth(tail(pr), pnames)), acc))

# Builds the final `bcetbl` mapping called, non-escaped local functions to `(ge0-params lelen-pairs eql-pairs lenk-pairs)`.
def xa_o2_bce_finalize(names, tbl, finfo, out):
    if (names is None):
        return out
    else:
        fn = head(names)
        ent = xa_sb_get_val(fn, tbl)
        if (ent is None):
            return xa_o2_bce_finalize(tail(names), tbl, finfo, out)
        elif (al_truthy(nth(0, ent)) or (nth(1, ent) is None)):
            return xa_o2_bce_finalize(tail(names), tbl, finfo, out)
        else:
            pnames = nth(0, xa_sb_get_val(fn, finfo))
            ge0s = xa_o2_bce_collect_ge0(pnames, nth(3, ent), None)
            lelens = xa_o2_bce_collect_lelen(pnames, nth(2, ent), None)
            eqls = xa_o2_bce_collect_eql(pnames, nth(4, ent), None)
            lenks = xa_o2_bce_collect_lenk(pnames, nth(5, ent), None)
            if ((ge0s is None) and (lelens is None) and (eqls is None) and (lenks is None)):
                return xa_o2_bce_finalize(tail(names), tbl, finfo, out)
            else:
                return xa_o2_bce_finalize(tail(names), tbl, finfo, xa_sb_put(fn, [ge0s, lelens, eqls, lenks], out))

# Top-level `-O2` inter-procedural BCE analysis reusing precomputed `expset` and `mres-tbl`.
def xa_o2_compute_bcetbl_with(mod, hasexps, expset, mres_tbl):
    names = xa_cmod_xcmfunord(mod)
    funs = xa_cmod_xcmfuns(mod)
    globs = xa_cmod_xcmglobs(mod)
    tt = xa_cmod_typtbl(mod)
    ftypes = (None if (tt is None) else head(tt))
    stypes = (None if (tt is None) else head(tail(tt)))
    sr = xa_o2_bce_init_cands_with(names, mod, hasexps, expset, xa_cmod_trace_fn(mod), funs, ftypes, mres_tbl, None, None)
    finfo = head(sr)
    tbl0 = tail(sr)
    if (tbl0 is None):
        return None
    else:
        tops = xa_cmod_xcmtops(mod)
        tbl1 = xa_o2_bce_fixpt_with(names, tops, sym("both"), 0, funs, globs, ftypes, stypes, finfo, mres_tbl, tbl0)
        if (tbl1 is None):
            return None
        else:
            return xa_o2_bce_finalize(names, tbl1, finfo, None)

# Single-pass bitmask-filtered FBIP candidate seeder populating `cons`, `vec`, `map`, and `rev` candidate tables
# simultaneously while reusing `fseed` and cached `mres-tbl`.
def xa_o2_fbip_seed_all(names, mod, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, c0, v0, m0, r0):
    if (names is None):
        return [c0, v0, m0, r0]
    else:
        fn = head(names)
        if (xa_fp_can_seed_p(fn, mod, hasexps, expset) is None):
            return xa_o2_fbip_seed_all(tail(names), mod, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, c0, v0, m0, r0)
        else:
            frec = xa_sb_get_val(fn, funs)
            arity = nth(1, frec)
            if al_equal(arity, 0):
                return xa_o2_fbip_seed_all(tail(names), mod, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, c0, v0, m0, r0)
            else:
                params = nth(2, frec)
                body = nth(3, frec)
                mask = xa_o2_fbip_body_mask_loop(body, fn, 0)
                need_c = (al_bool(al_num_eq((mask & 3), 3)) if al_truthy(do_c) else None)
                need_v = al_bool(al_num_eq((mask & 5), 5))
                need_m = al_bool(al_num_eq((mask & 9), 9))
                need_r = (al_bool((not al_num_eq((mask & 16), 0))) if al_truthy(do_r) else None)
                if ((
                    need_c
                    if al_truthy(need_c)
                    else (need_v if al_truthy(need_v) else (need_m if al_truthy(need_m) else need_r))
                ) is None):
                    return xa_o2_fbip_seed_all(tail(names), mod, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, c0, v0, m0, r0)
                else:
                    mhit = xa_sb_get_val(fn, mres_tbl)
                    mres = (mhit if (not (mhit is None)) else xa_analyze_fn_body_with(params, body))
                    cset = nth(1, mres)
                    mset = nth(2, mres)
                    nc = (
                        (
                            lambda bs:
                                (
                                    lambda fres:
                                        (c0 if (fres is None) else xa_sb_put(fn, [0, 0, tail(fres)], c0))
                                )(xa_o2_lin_init_flags(fn, arity, params, 0, params, body, mset, cset, None, None, bs))
                        )(xa_o2_bshad_loop(body, xa_o2_bshad_names(params, fseed)))
                        if al_truthy(need_c)
                        else c0
                    )
                    nv = (
                        (
                            lambda fres:
                                (v0 if (fres is None) else xa_sb_put(fn, [0, 0, tail(fres)], v0))
                        )(xa_o2_vlin_init_flags(fn, arity, params, 0, params, body, mset, cset, None, funs, None))
                        if al_truthy(need_v)
                        else v0
                    )
                    bmset = (xa_o2_borrow_mset(fn, params, mod, mset) if (al_truthy(need_m) or al_truthy(need_r)) else mset)
                    nm = (
                        (
                            lambda fres:
                                (m0 if (fres is None) else xa_sb_put(fn, [0, 0, tail(fres)], m0))
                        )(xa_o2_mlin_init_flags(fn, arity, params, 0, params, body, bmset, cset, None, funs, None))
                        if al_truthy(need_m)
                        else m0
                    )
                    nr = (
                        (
                            lambda fres:
                                (r0 if (fres is None) else xa_sb_put(fn, [0, 0, tail(fres)], r0))
                        )(xa_o2_rlin_init_flags(fn, arity, params, 0, params, body, bmset, cset, None, None))
                        if al_truthy(need_r)
                        else r0
                    )
                    return xa_o2_fbip_seed_all(tail(names), mod, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, nc, nv, nm, nr)

# Build union lookup table of all seeded FBIP candidates (`ccand`, `vcand`, `mcand`, `rcand`) for single-pass caller filtering.
def xa_o2_fbip_union_cands(names, ccand, vcand, mcand, rcand, acc):
    if (names is None):
        return acc
    else:
        fn = head(names)
        if ((al_truthy(ccand) and al_truthy(xa_sb_has_p(fn, ccand))) or
            (al_truthy(vcand) and al_truthy(xa_sb_has_p(fn, vcand))) or
            (al_truthy(mcand) and al_truthy(xa_sb_has_p(fn, mcand))) or
            (al_truthy(rcand) and al_truthy(xa_sb_has_p(fn, rcand)))):
            return xa_o2_fbip_union_cands(tail(names), ccand, vcand, mcand, rcand, xa_sb_put(fn, True, acc))
        else:
            return xa_o2_fbip_union_cands(tail(names), ccand, vcand, mcand, rcand, acc)

# Pre-filter module functions once to those whose body mentions any FBIP candidate, avoiding up to 4 full-module AST scans.
def xa_o2_fbip_filter_callers(names, funs, union_tbl, acc):
    if (names is None):
        return reverse(acc)
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        body = (None if (frec is None) else nth(3, frec))
        if ((not (body is None)) and al_truthy(xa_o2_body_mentions_tbl_loop(body, union_tbl))):
            return xa_o2_fbip_filter_callers(tail(names), funs, union_tbl, cons(fn, acc))
        else:
            return xa_o2_fbip_filter_callers(tail(names), funs, union_tbl, acc)

# FBIP linearity tables `(ctbl vtbl mtbl rtbl)` from unified single-pass seeding and caller pre-filtering, reusing the
# precomputed `fseed`/`mres-tbl`.
def xa_o2_lintbl_fbip(mod, names, funs, tops, hasexps, expset, fseed, mres_tbl):
    do_c = al_bool((xa_o2_lin_ops_shadowed_p(funs) is None))
    do_r = al_bool((xa_o2_rlin_ops_shadowed_p(funs) is None))
    seeds = xa_o2_fbip_seed_all(names, mod, funs, hasexps, expset, fseed, do_c, do_r, mres_tbl, None, None, None, None)
    ccand = nth(0, seeds)
    vcand = nth(1, seeds)
    mcand = nth(2, seeds)
    rcand = nth(3, seeds)
    n_active = al_wrap(((0 if (ccand is None) else 1) + al_wrap(((0 if (vcand is None) else 1) + al_wrap(((0 if (mcand is None) else 1) + (0 if (rcand is None) else 1)))))))
    scan_names = (
        xa_o2_fbip_filter_callers(names, funs, xa_o2_fbip_union_cands(names, ccand, vcand, mcand, rcand, None), None)
        if (n_active >= 2)
        else names
    )
    ctbl = (
        None
        if (ccand is None)
        else (
            lambda t1:
                (
                    lambda t2:
                        xa_o2_lin_finalize(names, funs, t2, None)
                )((
                        t1
                        if ((tops is None) or (xa_o2_body_mentions_tbl_loop(tops, t1) is None))
                        else xa_o2_lin_scan_loop(xa_push_exprs_with(None, None, tops), "", mod, t1)
                    ))
        )(xa_o2_lin_scan_defuns(scan_names, mod, ccand))
    )
    vtbl = (
        None
        if (vcand is None)
        else (
            lambda t1:
                (
                    lambda t2:
                        xa_o2_lin_finalize(names, funs, t2, None)
                )((
                        t1
                        if ((tops is None) or (xa_o2_body_mentions_tbl_loop(tops, t1) is None))
                        else xa_o2_vlin_scan_loop(xa_pure_push_items(tops, None, None, None), "", mod, t1)
                    ))
        )(xa_o2_vlin_scan_defuns(scan_names, mod, vcand))
    )
    mtbl = (
        None
        if (mcand is None)
        else (
            lambda t1:
                (
                    lambda t2:
                        xa_o2_lin_finalize(names, funs, t2, None)
                )((
                        t1
                        if ((tops is None) or (xa_o2_body_mentions_tbl_loop(tops, t1) is None))
                        else xa_o2_mlin_scan_loop(xa_pure_push_items(tops, None, None, None), "", mod, t1)
                    ))
        )(xa_o2_mlin_scan_defuns(scan_names, mod, mcand))
    )
    rtbl = (
        None
        if (rcand is None)
        else (
            lambda t1:
                (
                    lambda t2:
                        xa_o2_lin_finalize(names, funs, t2, None)
                )((
                        t1
                        if ((tops is None) or (xa_o2_body_mentions_tbl_loop(tops, t1) is None))
                        else xa_o2_rlin_scan_loop(xa_pure_push_items(tops, None, None, None), "", mod, t1)
                    ))
        )(xa_o2_rlin_scan_defuns(scan_names, mod, rcand))
    )
    return [ctbl, vtbl, mtbl, rtbl]

# `pmap-vec` worker running one independent `-O2` lintbl analysis: the FBIP tables, `noalloc`, `totaltbl`, the
# bounds-check table, or a no-op filler (`nil`) that keeps the wave at the pool's 4-task minimum.
def xa_o2_lintbl_task(task):
    tag = head(task)
    a = tail(task)
    if al_eq(tag, sym("fbip")):
        return xa_o2_lintbl_fbip(nth(0, a), nth(1, a), nth(2, a), nth(3, a), nth(4, a), nth(5, a), nth(6, a), nth(7, a))
    elif al_eq(tag, sym("na")):
        return xa_o2_compute_noalloc_with(nth(0, a), nth(1, a), nth(2, a))
    elif al_eq(tag, sym("tt")):
        return xa_o2_compute_totaltbl_with(nth(0, a), nth(1, a))
    elif al_eq(tag, sym("bce")):
        return xa_o2_compute_bcetbl_with(nth(0, a), nth(1, a), nth(2, a), nth(3, a))
    else:
        return None

# Builds the 7-table `-O2` inter-procedural analysis bundle (FBIP linearity, `noalloc`, `totaltbl`, `bcetbl`),
# using unified single-pass FBIP seeding and caller pre-filtering, precomputed `fseed`/`hasraw`/`mres-tbl`, and reusing
# `noalloc`/`totaltbl` when AST rewriting made no changes. The analyses are mutually independent, so non-sandbox
# modules with >=32 defs run them as one 4-task `pmap-vec` wave (in sequential order, so traps keep their precedence).
def xa_o2_compute_lintbl_mres(mod, reuse, noalloc0, totaltbl0, fseed, hasraw, mres_tbl):
    names = xa_cmod_xcmfunord(mod)
    funs = xa_cmod_xcmfuns(mod)
    tops = xa_cmod_xcmtops(mod)
    exps = xa_cmod_xcmexports(mod)
    hasexps = al_bool((al_bool((exps is None)) is None))
    expset = xa_str_list_to_avl(exps, None)
    par_p = (al_bool((xa_cmod_sandbox_p(mod) is None)) and al_bool((xa_list_len(names) >= 32)))
    rv = (
        pmap_vec(
            xa_o2_lintbl_task,
            [
                [sym("fbip"), mod, names, funs, tops, hasexps, expset, fseed, mres_tbl],
                ([sym("nop")] if al_truthy(reuse) else [sym("na"), mod, hasraw, mres_tbl]),
                ([sym("nop")] if al_truthy(reuse) else [sym("tt"), mod, mres_tbl]),
                [sym("bce"), mod, hasexps, expset, mres_tbl]
            ]
        )
        if al_truthy(par_p)
        else None
    )
    fb = (
        al_at(rv, 0)
        if al_truthy(par_p)
        else xa_o2_lintbl_fbip(mod, names, funs, tops, hasexps, expset, fseed, mres_tbl)
    )
    ctbl = nth(0, fb)
    vtbl = nth(1, fb)
    mtbl = nth(2, fb)
    rtbl = nth(3, fb)
    noalloc = (noalloc0 if al_truthy(reuse) else (al_at(rv, 1) if al_truthy(par_p) else xa_o2_compute_noalloc_with(mod, hasraw, mres_tbl)))
    totaltbl = (totaltbl0 if al_truthy(reuse) else (al_at(rv, 2) if al_truthy(par_p) else xa_o2_compute_totaltbl_with(mod, mres_tbl)))
    bcetbl = (
        al_at(rv, 3)
        if al_truthy(par_p)
        else xa_o2_compute_bcetbl_with(mod, hasexps, expset, mres_tbl)
    )
    if ((ctbl is None) and
        (vtbl is None) and
        (mtbl is None) and
        (rtbl is None) and
        (noalloc is None) and
        (totaltbl is None) and
        (bcetbl is None)):
        return None
    else:
        return [ctbl, vtbl, mtbl, rtbl, noalloc, totaltbl, bcetbl]

# Push all elements of a vector onto the depth-check worklist at depth `d`.
def xa_ast_depth_push_vec(v, i, d, stk):
    if (i < 0):
        return stk
    else:
        return xa_ast_depth_push_vec(v, al_wrap((i - 1)), d, cons(cons(al_at(v, i), d), stk))

# Walk a list spine iteratively at depth `d` (matching `rt_msg_encode`/`rt_w2p_enc_val` spine encoding),
# pushing nested pair/vector elements at depth `d + 1` onto `stk`.
def xa_ast_depth_scan_list(xs, d, lim, stk):
    if pairp(xs):
        hd = head(xs)
        if (pairp(hd) or vecp(hd)):
            if (d >= lim):
                return True
            else:
                return xa_ast_depth_scan_list(tail(xs), d, lim, cons(cons(hd, al_wrap((d + 1))), stk))
        else:
            return xa_ast_depth_scan_list(tail(xs), d, lim, stk)
    elif vecp(xs):
        if (d >= lim):
            return True
        else:
            return xa_ast_depth_loop(cons(cons(xs, al_wrap((d + 1))), stk), lim)
    else:
        return xa_ast_depth_loop(stk, lim)

# Explicit-stack traversal checking whether an S-expression / vector tree exceeds `lim` IPC nesting depth.
def xa_ast_depth_loop(stk, lim):
    if (stk is None):
        return None
    else:
        it = head(stk)
        rem = tail(stk)
        x = head(it)
        d = tail(it)
        if (d > lim):
            return True
        elif pairp(x):
            return xa_ast_depth_scan_list(x, d, lim, rem)
        elif vecp(x):
            if (d >= lim):
                return True
            else:
                return xa_ast_depth_loop(xa_ast_depth_push_vec(x, al_wrap((al_len(x) - 1)), al_wrap((d + 1)), rem), lim)
        else:
            return xa_ast_depth_loop(rem, lim)

# Return true if `x` exceeds `lim` nesting depth (matching `pmap-vec` IPC's spine-iterative encoding).
def xa_ast_exceeds_depth_p(x, lim):
    if (pairp(x) or vecp(x)):
        return xa_ast_depth_loop([cons(x, 0)], lim)
    else:
        return None

# Explicit-stack structural equality step for arbitrarily deep ASTs, avoiding runtime `equal`'s 512-level cap.
def xa_ast_equal_step(a, b, stk):
    if al_eq(a, b):
        if f64p(a):
            if al_equal(a, b):
                if (stk is None):
                    return True
                else:
                    return xa_ast_equal_step(head(head(stk)), tail(head(stk)), tail(stk))
            else:
                return None
        elif (stk is None):
            return True
        else:
            return xa_ast_equal_step(head(head(stk)), tail(head(stk)), tail(stk))
    elif (pairp(a) and pairp(b)):
        ha = head(a)
        hb = head(b)
        ta = tail(a)
        tb = tail(b)
        if al_eq(ha, hb):
            if f64p(ha):
                if al_equal(ha, hb):
                    return xa_ast_equal_step(ta, tb, stk)
                else:
                    return None
            else:
                return xa_ast_equal_step(ta, tb, stk)
        elif ((pairp(ha) and pairp(hb)) or (vecp(ha) and vecp(hb))):
            if ((ta is None) and (tb is None)):
                return xa_ast_equal_step(ha, hb, stk)
            else:
                return xa_ast_equal_step(ha, hb, cons(cons(ta, tb), stk))
        elif (pairp(ha) or pairp(hb) or vecp(ha) or vecp(hb)):
            return None
        elif al_equal(ha, hb):
            return xa_ast_equal_step(ta, tb, stk)
        else:
            return None
    elif (vecp(a) and vecp(b)):
        na = al_len(a)
        if (not al_num_eq(na, al_len(b))):
            return None
        else:
            nstk = xa_std_push_elems(a, b, al_wrap((na - 1)), stk)
            if (nstk is None):
                return True
            else:
                return xa_ast_equal_step(head(head(nstk)), tail(head(nstk)), tail(nstk))
    elif (pairp(a) or pairp(b) or vecp(a) or vecp(b)):
        return None
    elif al_equal(a, b):
        if (stk is None):
            return True
        else:
            return xa_ast_equal_step(head(head(stk)), tail(head(stk)), tail(stk))
    else:
        return None

# Structural equality for AST expressions and bodies of arbitrary depth without hitting `equal`'s 512-level cap.
def xa_ast_equal_p(a, b):
    return xa_ast_equal_step(a, b, None)

# Decide whether a function's 1-expression body may be inlined by `xa-o2-try-inline-ctor-acc` or `xa-typ-fn-returns-raw-i64-p`
# so `stub-funs` retains it verbatim for parallel `-O2` workers while stripping all other function bodies.
def xa_o2_rw_keep_frec_p(frec):
    body = nth(3, frec)
    if ((body is None) or (not (tail(body) is None))):
        return None
    else:
        b0 = head(body)
        if ((pairp(b0) is None) or (symbolp(head(b0)) is None)):
            return None
        else:
            bh = str(head(b0))
            arity = nth(1, frec)
            params = nth(2, frec)
            if (al_equal(bh, "vec") or
                al_equal(bh, "__xa_raw_f64_struct") or
                al_equal(bh, "__xa_raw_i64_struct") or
                al_equal(bh, "vec-ref") or
                al_equal(bh, "__xa_raw_f64_ref") or
                al_equal(bh, "__xa_raw_i64_ref")):
                return al_bool((xa_ast_exceeds_depth_p(body, 200) is None))
            elif (al_equal(arity, 1) and
                pairp(params) and
                symbolp(head(params)) and
                (al_truthy(xa_o2_adt_acc_body_p(b0, str(head(params)), None)) or
                    al_truthy(xa_o2_pred_body_p(b0, str(head(params)), None)))):
                return al_bool((xa_ast_exceeds_depth_p(body, 200) is None))
            else:
                return None

# Build a compact stub function table for parallel `-O2` rewrite workers (keeping inlineable ctor/acc/pred bodies,
# stripping all other AST bodies to `(list 0)` so IPC never ships the full module AST to every worker).
def xa_o2_rw_build_stubs(names, funs, acc):
    if (names is None):
        return acc
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        if (frec is None):
            return xa_o2_rw_build_stubs(tail(names), funs, acc)
        else:
            stub = (
                frec
                if al_truthy(xa_o2_rw_keep_frec_p(frec))
                else [head(frec), nth(1, frec), None, (None if (nth(3, frec) is None) else [0])]
            )
            return xa_o2_rw_build_stubs(tail(names), funs, xa_sb_put(fn, stub, acc))

# Precompute single-return status (`1` vs `2`) for every `noalloc0` function so parallel CSE never needs callee AST bodies.
def xa_o2_precompute_noalloc_retcnts(names, noalloc0, funs, globs, retcnts):
    if (names is None):
        return retcnts
    else:
        fn = head(names)
        if (al_truthy(xa_sb_has_p(fn, noalloc0)) and (xa_sb_get_val(fn, retcnts) is None)):
            v = (1 if al_truthy(xa_o2_function_single_ret_p(fn, funs, globs, retcnts)) else 2)
            return xa_o2_precompute_noalloc_retcnts(tail(names), noalloc0, funs, globs, xa_sb_put(fn, v, retcnts))
        else:
            return xa_o2_precompute_noalloc_retcnts(tail(names), noalloc0, funs, globs, retcnts)

# Partition functions into depth-safe `(fn frec mres)` items (<=200) for parallel `-O2` rewriting and `deep` names for sequential fallback.
def xa_o2_rw_collect_items(names, funs, mres_tbl, safe, deep):
    if (names is None):
        return cons(reverse(safe), reverse(deep))
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        body = (None if (frec is None) else nth(3, frec))
        if ((frec is None) or (body is None)):
            return xa_o2_rw_collect_items(tail(names), funs, mres_tbl, safe, deep)
        elif al_truthy(xa_ast_exceeds_depth_p(body, 200)):
            return xa_o2_rw_collect_items(tail(names), funs, mres_tbl, safe, cons(fn, deep))
        else:
            return xa_o2_rw_collect_items(tail(names), funs, mres_tbl, cons([fn, frec, xa_sb_get_val(fn, mres_tbl)], safe), deep)

# Worker running `-O2` AST rewrites over one chunk of `(fn frec mres)` items using compact `stub-funs` and computing
# updated `mres` in parallel; returns `(fn nfrec nmres)` or `(deep . fn)` for >200-deep rewritten bodies.
def xa_o2_rw_chunk_loop(items, stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        fn = nth(0, it)
        frec = nth(1, it)
        mhit = nth(2, it)
        params = nth(2, frec)
        body = nth(3, frec)
        ft0 = (None if (typtbl is None) else head(typtbl))
        fhit = xa_sb_get_val(fn, ft0)
        ptypes = (None if (fhit is None) else head(fhit))
        mset = nth(2, (mhit if (not (mhit is None)) else xa_analyze_fn_body_with(params, body)))
        allowbig = xa_o2_raw_i64_ctor_body_p(fn, body, typtbl)
        tenv0 = xa_typ_env_bind_params(params, ptypes, None)
        sfenv0 = xa_o2_sfenv_init_params(params, ptypes, allowbig, mset, None)
        ctxinfo = [
            fn,
            stubs,
            tfn,
            typtbl,
            totaltbl0,
            noalloc0,
            fncaps,
            globs,
            hasraw,
            retcnts,
            xa_o2_fn_uniq_names(fn, params, body, utbl)
        ]
        pseed = xa_o2_bshad_names(params, xa_sym_set_add_list(params, fseed))
        rw = xa_o2_rw_fixpt_pseed(body, pseed, stubs, mset, globs, ctxinfo, tenv0, sfenv0, 0, None)
        nbody = head(rw)
        fchg = tail(rw)
        nacc = (
            (
                cons(cons(sym("deep"), fn), acc)
                if al_truthy(xa_ast_exceeds_depth_p(nbody, 200))
                else (
                    lambda nfrec, nmres:
                        cons([fn, nfrec, nmres], acc)
                )([nth(0, frec), nth(1, frec), params, nbody], xa_analyze_fn_body_with(params, nbody))
            )
            if al_truthy(fchg)
            else acc
        )
        return xa_o2_rw_chunk_loop(tail(items), stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl, nacc)

# `pmap-vec` worker entry rewriting one slice of functions under `-O2`.
def xa_o2_rw_chunk_worker(task):
    return xa_o2_rw_chunk_loop(nth(0, task), nth(1, task), nth(2, task), nth(3, task), nth(4, task), nth(5, task), nth(6, task), nth(7, task), nth(8, task), nth(9, task), nth(10, task), nth(11, task), None)

# Split a name list into `k` contiguous slices for parallel `-O2` AST rewriting.
def xa_o2_split_names_loop(names, remk, q, r, acc):
    if (remk <= 0):
        return reverse(acc)
    else:
        sz = al_wrap((q + (1 if (r > 0) else 0)))
        sp = xa_be_a64_par_take_drop(names, sz, None)
        return xa_o2_split_names_loop(tail(sp), al_wrap((remk - 1)), q, (al_wrap((r - 1)) if (r > 0) else 0), cons(head(sp), acc))

# Build a vector of parallel worker tasks from split `(fn frec mres)` chunks and compact `stub-funs`.
def xa_o2_mk_rw_tasks_loop(chunks, stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl, acc):
    if (chunks is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_o2_mk_rw_tasks_loop(tail(chunks), stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl, cons(
            [head(chunks), stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, utbl],
            acc
        ))

# Apply one worker's `(fn nfrec nmres)` updates onto `funs` and `mres`, collecting `(deep . fn)` names for sequential fallback.
def xa_o2_apply_rw_updates_mres(upds, funs, mres, chg, deep):
    if (upds is None):
        return [funs, chg, deep, mres]
    else:
        u = head(upds)
        if al_eq(head(u), sym("deep")):
            return xa_o2_apply_rw_updates_mres(tail(upds), funs, mres, True, cons(tail(u), deep))
        else:
            fn = nth(0, u)
            nfrec = nth(1, u)
            wmr = nth(2, u)
            nmres = (None if (mres is None) else xa_sb_put(fn, wmr, mres))
            return xa_o2_apply_rw_updates_mres(tail(upds), xa_sb_put(fn, nfrec, funs), nmres, True, deep)

# Merge all parallel `-O2` worker update lists into `funs` and `mres` in deterministic chunk order.
def xa_o2_merge_rw_vec_mres(res_vec, idx, n, funs, mres, chg, deep):
    if (idx >= n):
        return [funs, chg, reverse(deep), mres]
    else:
        pr = xa_o2_apply_rw_updates_mres(al_at(res_vec, idx), funs, mres, chg, deep)
        return xa_o2_merge_rw_vec_mres(res_vec, al_wrap((idx + 1)), n, nth(0, pr), nth(3, pr), nth(1, pr), nth(2, pr))

# Run `-O2` AST rewrites across all functions (parallelizing via `pmap-vec` with compact `stub-funs` and 4/8/16 workers
# for non-sandbox modules with >=160 defs), reusing and updating `mres-tbl` and returning `(list funs chg mres1)`.
# The two paths are not interchangeable: the sequential loop lets later functions see earlier rewritten bodies (e.g.
# generated constructors/accessors), while workers see the original stubs, so moving this threshold changes `-O2` code.
def xa_o2_rw_defuns_par_mres(names, funs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts, mres_tbl, sb, utbl):
    n = xa_list_len(names)
    if ((sb is None) and (n >= 160)):
        pr = xa_o2_rw_collect_items(names, funs, mres_tbl, None, None)
        safe = head(pr)
        deep0 = tail(pr)
        ns = xa_list_len(safe)
        if (ns < 80):
            return xa_o2_rw_defuns_loop_mres(
                names,
                funs,
                globs,
                fseed,
                tfn,
                typtbl,
                totaltbl0,
                noalloc0,
                fncaps,
                hasraw,
                retcnts,
                mres_tbl,
                None,
                utbl
            )
        else:
            stubs = xa_o2_rw_build_stubs(names, funs, None)
            retcnts1 = (
                retcnts
                if (noalloc0 is None)
                else xa_o2_precompute_noalloc_retcnts(names, noalloc0, funs, globs, retcnts)
            )
            nw = (16 if (ns >= 640) else (8 if (ns >= 320) else 4))
            chunks = xa_o2_split_names_loop(safe, nw, al_wrap((ns // nw)), (ns % nw), None)
            tasks = xa_o2_mk_rw_tasks_loop(chunks, stubs, globs, fseed, tfn, typtbl, totaltbl0, noalloc0, fncaps, hasraw, retcnts1, utbl, None)
            res_vec = pmap_vec(xa_o2_rw_chunk_worker, tasks)
            mr = xa_o2_merge_rw_vec_mres(res_vec, 0, al_len(res_vec), funs, mres_tbl, None, None)
            funs1 = nth(0, mr)
            chg1 = nth(1, mr)
            deep = xa_append_fast(deep0, nth(2, mr))
            mres1 = nth(3, mr)
            if (deep is None):
                return [funs1, chg1, mres1]
            else:
                return xa_o2_rw_defuns_loop_mres(
                    deep,
                    funs1,
                    globs,
                    fseed,
                    tfn,
                    typtbl,
                    totaltbl0,
                    noalloc0,
                    fncaps,
                    hasraw,
                    retcnts1,
                    mres1,
                    chg1,
                    utbl
                )
    else:
        return xa_o2_rw_defuns_loop_mres(
            names,
            funs,
            globs,
            fseed,
            tfn,
            typtbl,
            totaltbl0,
            noalloc0,
            fncaps,
            hasraw,
            retcnts,
            mres_tbl,
            None,
            utbl
        )

# Top-level `-O2` AST optimization driver reusing precomputed `mres0` (also after a stripping pass that left the function
# table and order untouched), optionally skipping redundant generic pre-check when callers already ran
# `xa-o2-precheck-types-with`, and returning `(list mod2 rwchg mres1)`.
def xa_o2_transform_mod_mres_opts(mod0, mres0, skip_gchk):
    tt0 = xa_cmod_typtbl(mod0)
    st0 = (None if (tt0 is None) else head(tail(tt0)))
    notc = al_bool((not (xa_nth_safe(6, xa_cmod_cflags(mod0)) is None)))
    hasgen0 = al_or(
        xa_cmod_strict_types_p(mod0),
        lambda: (
            al_or(
                xa_sb_has_p(" ?has_gen", st0),
                lambda: al_or(
                    (
                        (
                            al_bool((not al_truthy(xa_typ_table_empty_p(tt0)))) or
                            al_bool((xa_cmod_sandbox_p(mod0) is None))
                        )
                        if al_truthy(xa_sb_has_p(" ?has_ho_strong", st0))
                        else None
                    ),
                    lambda: (
                        al_bool((not al_truthy(xa_typ_table_empty_p(tt0))))
                        if al_truthy(xa_sb_has_p(" ?has_ho", st0))
                        else None
                    )
                )
            )
            if (not (st0 is None))
            else None
        )
    )
    _gchk = (
        xa_infer_types_mod_opts(xa_infer_fixparams_with(mod0, mres0), True, None)
        if ((skip_gchk is None) and
            (notc is None) and
            al_truthy(hasgen0) and
            (xa_sb_has_p(" ?o2_transformed", st0) is None))
        else None
    )
    mod = xa_strip_let_ann_mod(mod0)
    names = xa_cmod_xcmfunord(mod)
    funs0 = xa_cmod_xcmfuns(mod)
    sb = xa_cmod_sandbox_p(mod)
    mr0 = (
        mres0
        if ((not (mres0 is None)) and
            (al_eq(mod, mod0) or
                (al_eq(funs0, xa_cmod_xcmfuns(mod0)) and al_eq(names, xa_cmod_xcmfunord(mod0)))))
        else xa_o2_mres_build(names, funs0, None)
    )
    fseed = xa_o2_bshad_fns(names, None)
    totaltbl0 = xa_o2_compute_totaltbl_with(mod, mr0)
    rw_total = (
        (
            lambda tt:
                xa_o2_total_guard_free(names, totaltbl0, (None if (tt is None) else head(tt)), None)
        )(xa_cmod_typtbl(mod))
        if al_truthy(notc)
        else totaltbl0
    )
    hasraw = xa_o2_mod_has_raw_struct_p(mod)
    sr0 = xa_o2_noalloc_seed_with(names, funs0, hasraw, mr0, None, None)
    noalloc0 = xa_o2_noalloc_fixpt(tail(sr0), funs0, head(sr0), hasraw)
    rwr = xa_o2_rw_defuns_par_mres(names, funs0, xa_cmod_xcmglobs(mod), fseed, xa_cmod_trace_fn(mod), (None if al_truthy(notc) else xa_cmod_typtbl(mod)), rw_total, noalloc0, xa_cmod_fncaps(mod), hasraw, xa_nth_safe(5, xa_cmod_cflags(mod)), mr0, sb, xa_cmod_utbl(mod))
    nfuns = nth(0, rwr)
    rwchg = nth(1, rwr)
    mres1 = nth(2, rwr)
    v = tail(tail(tail(mod)))
    mod1a = (xa_cmod_with_v(mod, map_put(v, 0, nfuns)) if al_truthy(rwchg) else mod)
    tt1 = xa_cmod_typtbl(mod1a)
    st1 = (None if (tt1 is None) else head(tail(tt1)))
    mod1 = (
        xa_cmod_set_typtbl(mod1a, [head(tt1), xa_sb_put(" ?o2_transformed", True, st1)])
        if ((not (st1 is None)) and al_truthy(hasgen0))
        else mod1a
    )
    lintbl = xa_o2_compute_lintbl_mres(mod1, al_bool((rwchg is None)), noalloc0, totaltbl0, fseed, hasraw, mres1)
    mod2 = xa_cmod_set_lintbl(
        xa_cmod_set_o2(
            mod1,
            [
                True,
                None,
                xa_cmod_typtbl(mod1),
                xa_cmod_cflags(mod1),
                xa_cmod_retguard(mod1),
                xa_cmod_extra(mod1)
            ]
        ),
        lintbl
    )
    return [mod2, rwchg, mres1]

# Queries whether a function parameter is certified for FBIP in-place HAMT map updates in `lintbl` (never a `&`
# borrow parameter, whose caller still owns the map).
def xa_o2_param_mlin_p(fname, pname, mod):
    mtbl = xa_lintbl_map(xa_cmod_lintbl(mod))
    if (mtbl is None):
        return None
    else:
        hit = xa_sb_get_val(fname, mtbl)
        return (
            (
                al_bool((xa_o2_param_borrow_p(fname, pname, mod) is None))
                if al_truthy(xa_str_in_list_p(pname, hit))
                else None
            )
            if (not (hit is None))
            else None
        )

# Queries whether a function parameter is certified for FBIP in-place destructive `reverse` in `lintbl` (never a `&`
# borrow parameter).
def xa_o2_param_rlin_p(fname, pname, mod):
    rtbl = xa_lintbl_rev(xa_cmod_lintbl(mod))
    if (rtbl is None):
        return None
    else:
        hit = xa_sb_get_val(fname, rtbl)
        return (
            (
                al_bool((xa_o2_param_borrow_p(fname, pname, mod) is None))
                if al_truthy(xa_str_in_list_p(pname, hit))
                else None
            )
            if (not (hit is None))
            else None
        )

# True when a declared raw parameter type is a `&` borrow (Wave-T18): a symbol named exactly one of the borrow
# container types, or a list headed by one. Whole names only, so `&rest`, `&open` and other markers never match.
def xa_o2_borrow_rawt_p(rawt):
    h = (head(rawt) if pairp(rawt) else rawt)
    return (
        (
            xa_str_in(
                string_downcase(str(h)),
                "&vec",
                "&map",
                "&record",
                "&strbuf",
                "&i64-vec",
                "&f64-vec",
                "&f32-vec",
                "&i32-vec",
                "&u8-vec"
            )
            if (not (h is None))
            else None
        )
        if symbolp(h)
        else None
    )

# Element `i` of a list, or nil past its end (or for a non-list).
def xa_o2_nth_or_nil(xs, i):
    if (pairp(xs) is None):
        return None
    elif (i <= 0):
        return head(xs)
    else:
        return xa_o2_nth_or_nil(tail(xs), (i - 1))

# Index of the parameter named `pname` in `params` from `i`, or -1.
def xa_o2_param_index(params, pname, i):
    if (pairp(params) is None):
        return -1
    elif al_equal(str(head(params)), pname):
        return i
    else:
        return xa_o2_param_index(tail(params), pname, (i + 1))

# True when parameter `pname` of module function `fname` is a `&` borrow: its uniqueness slot is `(bor . base)`, or
# its raw type (kept under `" ?gfn:<name>"` in generic modules) is a borrow type (xa-o2-borrow-rawt-p).
def xa_o2_param_borrow_p(fname, pname, mod):
    frec = xa_sb_get_val(fname, xa_cmod_xcmfuns(mod))
    idx = (xa_o2_param_index(nth(2, frec), pname, 0) if pairp(frec) else -1)
    uh = xa_uq_utbl_get(fname, xa_cmod_utbl(mod))
    slot = (xa_o2_nth_or_nil(head(tail(uh)), idx) if (pairp(uh) and pairp(tail(uh))) else None)
    tt = xa_cmod_typtbl(mod)
    st = (head(tail(tt)) if pairp(tt) else None)
    gf = (None if (st is None) else xa_sb_get_val((" ?gfn:" + fname), st))
    return (
        (
            True
            if (pairp(slot) and al_eq(head(slot), sym("bor")))
            else (xa_o2_borrow_rawt_p(xa_o2_nth_or_nil(head(gf), idx)) if pairp(gf) else None)
        )
        if (idx >= 0)
        else None
    )

# `mset` extended with every `&` borrow parameter of `fname` (xa-o2-param-borrow-p), so the HAMT map and `reverse`
# linear-ownership seeds (xa-o2-mlin-init-flags, xa-o2-rlin-init-flags) never take a borrowed parameter as a candidate.
def xa_o2_borrow_mset(fname, params, mod, mset):
    if (pairp(params) is None):
        return mset
    elif al_truthy(xa_o2_param_borrow_p(fname, str(head(params)), mod)):
        return xa_o2_borrow_mset(fname, tail(params), mod, xa_avl_put(str(head(params)), True, mset))
    else:
        return xa_o2_borrow_mset(fname, tail(params), mod, mset)

# Enforces static `--caps` permission for a builtin during `-O2` precheck to match `-O1` codegen rejections.
def xa_o2_pre_cap_guard(hname, cspec):
    if (cspec is None):
        return True
    else:
        rc = xa_op_required_cap(hname)
        if ((not (rc is None)) and (xa_cap_allowed_p(rc, tail(cspec)) is None)):
            raise RuntimeError(("Capability error in codegen: " + (hname + (" requires capability " + rc))))
        else:
            return True

# `xa-o2-pre-cap-guard` for a direct builtin call, using its call-site capability (`xa-op-call-required-cap`).
def xa_o2_pre_call_cap_guard(hname, args, cspec):
    if (cspec is None):
        return True
    else:
        rc = xa_op_call_required_cap(hname, args)
        if ((not (rc is None)) and (xa_cap_allowed_p(rc, tail(cspec)) is None)):
            raise RuntimeError(("Capability error in codegen: " + (hname + (" requires capability " + rc))))
        else:
            return True

# Validates `let`/`let*` binding lists are proper lists of 2-element `(sym expr)` pairs during `-O2` precheck.
def xa_o2_pre_let_bnds_ok_p(bnds):
    if (bnds is None):
        return True
    elif (pairp(bnds) is None):
        return None
    else:
        b = head(bnds)
        if (pairp(b) and
            al_truthy(xa_asm_proper_list_p(b)) and
            symbolp(head(b)) and
            pairp(tail(b)) and
            (tail(tail(b)) is None)):
            return xa_o2_pre_let_bnds_ok_p(tail(bnds))
        else:
            return None

# Queues `let*` RHSs and body with sequentially extended lexical scope for `-O2` precheck.
def xa_o2_pre_push_letstar(bnds, body, lex, stk):
    if (bnds is None):
        return xa_push_exprs_with(lex, stk, body)
    else:
        b = head(bnds)
        s1 = cons(cons(nth(1, b), lex), stk)
        return xa_o2_pre_push_letstar(tail(bnds), body, xa_avl_put(str(head(b)), True, lex), s1)

# Validates `cond` clauses and queues expressions up to the first unconditional catch-all (`t`/`else`/`otherwise`).
def xa_o2_pre_push_cond(cls, lex, funs, globs, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (xa_asm_proper_list_p(cl) is None)):
            raise RuntimeError("Malformed cond clause")
        else:
            tst = head(cl)
            iscatch = (
                True
                if (al_equal(tst, True) and (xa_sb_has_p("t", lex) is None))
                else (
                    xa_o2_tf_cond_kw_p(tst, lex, funs, globs)
                    if (al_equal(tst, sym("else")) or al_equal(tst, sym("otherwise")))
                    else None
                )
            )
            if al_truthy(iscatch):
                return xa_push_exprs_with(lex, stk, tail(cl))
            else:
                return xa_o2_pre_push_cond(tail(cls), lex, funs, globs, xa_push_exprs_with(lex, stk, cl))

# Validates `case` clauses and queues bodies up to the first default arm (`else`/`t`) during `-O2` precheck.
def xa_o2_pre_push_case(cls, lex, stk):
    if (cls is None):
        return stk
    else:
        cl = head(cls)
        if ((pairp(cl) is None) or (xa_asm_proper_list_p(cl) is None)):
            raise RuntimeError("Malformed case clause")
        else:
            s1 = xa_push_exprs_with(lex, stk, tail(cl))
            if al_truthy(xa_case_is_def_head_p(head(cl))):
                return s1
            else:
                return xa_o2_pre_push_case(tail(cls), lex, s1)

# Whitelist of compiler-synthesized internal range/paren/subtag helpers accepted by `-O2` precheck at fixed arities.
def xa_o2_pre_special_call_p(hn, argc):
    return (
        (al_equal(hn, "xa-std-lparen") and al_equal(argc, 0)) or
        (
            (al_equal(hn, "xa-std-rparen") and al_equal(argc, 0)) or
            (
                (al_equal(hn, "__xa_plain_vec_p") and al_equal(argc, 1)) or
                (
                    (al_equal(hn, "__xa_raw_f64_struct_p") and al_equal(argc, 3)) or
                    (
                        (al_equal(hn, "__xa_raw_i64_struct_p") and al_equal(argc, 3)) or
                        (
                            (al_equal(hn, "__xa_str_range_to_sym") and al_equal(argc, 3)) or
                            (
                                (al_equal(hn, "__xa_str_range_to_str") and al_equal(argc, 3)) or
                                (
                                    (al_equal(hn, "__xa_slice_chk") and al_equal(argc, 3)) or
                                    (
                                        (al_equal(hn, "__xa_map_get_str_range") and al_equal(argc, 4)) or
                                        (al_equal(hn, "__xa_str_range_eq") and al_equal(argc, 4))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Validates call arity (<=1030 args), capability permission, and binding existence for `-O2` == `-O1` error parity.
def xa_o2_pre_check_call(hn, args, argc, lex, rem, funs, globs, cspec, intop):
    if (al_equal(hn, "__xa_par_vec") or
        al_equal(hn, "__xa_par_ref") or
        al_equal(hn, "__xa_par_run") or
        al_equal(hn, "__xa_future") or
        al_equal(hn, "__xa_ffi_cb")):
        _ac = (True if al_equal(hn, "__xa_par_vec") else (xa_arity_check(hn, cons(2, 2), argc) if al_equal(hn, "__xa_par_ref") else ((xa_o2_pre_cap_guard(hn, cspec), xa_arity_check(hn, cons(3, 3), argc))[-1] if al_equal(hn, "__xa_ffi_cb") else xa_arity_check(hn, cons(1, 1), argc))))
        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
    elif (not (xa_sb_has_p(hn, lex) is None)):
        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
    elif (al_truthy(xa_nt_cast_head_p(hn)) and al_equal(argc, 2)):
        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, tail(args)), funs, globs, cspec, intop)
    elif al_truthy(xa_o2_pre_special_call_p(hn, argc)):
        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
    else:
        fhit = xa_sb_get(hn, funs)
        if (al_bool((fhit is None)) is None):
            frec = tail(fhit)
            ar = nth(1, frec)
            _ac = (True if (ar < 0) else xa_arity_check(hn, cons(ar, ar), argc))
            if (argc > 1030):
                raise RuntimeError("Too many call arguments (max 1030)")
            else:
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
        else:
            bn = xa_bi_name(hn)
            binfo = xa_builtin_info(bn)
            if (al_bool((binfo is None)) is None):
                _cg = xa_o2_pre_call_cap_guard(bn, args, cspec)
                _ac = xa_arity_check(bn, xa_builtin_arity_range(bn, head(binfo)), argc)
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
            elif (al_equal(hn, "t") or al_equal(hn, "nil")):
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
            else:
                raise RuntimeError(("Unbound variable: " + hn))

# Single-pass explicit-stack validator matching every `-O1` compile-time rejection before `-O2` DCE/folding
# can erase dead errors.
def xa_o2_pre_loop(stk, funs, globs, cspec, intop):
    if (stk is None):
        return True
    else:
        top = head(stk)
        rem = tail(stk)
        expr = head(top)
        lex = tail(top)
        if ((expr is None) or numberp(expr) or stringp(expr) or al_eq(expr, True)):
            return xa_o2_pre_loop(rem, funs, globs, cspec, intop)
        elif symbolp(expr):
            nm = str(expr)
            if (al_truthy(xa_sb_has_p(nm, lex)) or
                al_equal(nm, "t") or
                al_equal(nm, "nil") or
                al_truthy(xa_sb_has_p(nm, funs))):
                return xa_o2_pre_loop(rem, funs, globs, cspec, intop)
            else:
                bn = xa_bi_name(nm)
                if (not (xa_builtin_info(bn) is None)):
                    _cg = xa_o2_pre_cap_guard(bn, cspec)
                    return xa_o2_pre_loop(rem, funs, globs, cspec, intop)
                else:
                    raise RuntimeError(("Unbound variable: " + nm))
        elif (pairp(expr) is None):
            return xa_o2_pre_loop(rem, funs, globs, cspec, intop)
        else:
            hd = head(expr)
            args = tail(expr)
            argc = xa_chk_plen(args, 0)
            if (argc < 0):
                raise RuntimeError("Malformed form: improper list")
            elif (symbolp(hd) is None):
                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, expr), funs, globs, cspec, intop)
            else:
                __xar_case_k = hd
                if al_equal(__xar_case_k, sym("quote")):
                    if (not al_num_eq(argc, 1)):
                        raise RuntimeError("Malformed quote form")
                    else:
                        return xa_o2_pre_loop(rem, funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("if")):
                    if ((argc < 2) or (argc > 3)):
                        raise RuntimeError("Malformed if form")
                    else:
                        return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("let")):
                    if ((argc < 1) or (xa_o2_pre_let_bnds_ok_p(head(args)) is None)):
                        raise RuntimeError("Malformed let form")
                    else:
                        bnds = head(args)
                        s1 = xa_push_let_rhss(bnds, lex, rem)
                        nlex = xa_sym_set_add_list(xa_cap_let_names(bnds, None), lex)
                        return xa_o2_pre_loop(xa_push_exprs_with(nlex, s1, tail(args)), funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("let*")):
                    if ((argc < 1) or (xa_o2_pre_let_bnds_ok_p(head(args)) is None)):
                        raise RuntimeError("Malformed let* form")
                    else:
                        return xa_o2_pre_loop(xa_o2_pre_push_letstar(head(args), tail(args), lex, rem), funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("mv-let")):
                    if ((argc < 2) or (xa_asm_proper_list_p(head(args)) is None)):
                        raise RuntimeError("Malformed mv-let form")
                    else:
                        _idok = xa_pure_id_chk(head(args))
                        pns = xa_pure_param_names(head(args), None)
                        nlex = xa_sym_set_add_list(pns, lex)
                        return xa_o2_pre_loop(cons(cons(nth(1, args), lex), xa_push_exprs_with(nlex, rem, tail(tail(args)))), funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("lambda")):
                    if ((argc < 1) or (xa_asm_proper_list_p(head(args)) is None)):
                        raise RuntimeError("Malformed lambda form")
                    elif (xa_list_len(head(args)) > 1030):
                        raise RuntimeError("Too many function parameters (max 1030)")
                    else:
                        _idok = xa_pure_id_chk(head(args))
                        lh = xa_parse_lambda_hdr(args)
                        pns = nth(1, lh)
                        lbody = nth(4, lh)
                        _lmc = (
                            xa_analyze_fn_body_with(xa_append_fast(pns, xa_avl_keys_stk([lex], None)), lbody)
                            if al_truthy(intop)
                            else None
                        )
                        if (al_truthy(intop) and (al_bool((head(_lmc) is None)) is None)):
                            raise RuntimeError("Pure error: TAG_CELL mutable closure box is not supported")
                        else:
                            nlex = xa_sym_set_add_list(pns, lex)
                            return xa_o2_pre_loop(xa_push_exprs_with(nlex, rem, lbody), funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("case")):
                    if (argc < 1):
                        raise RuntimeError("Malformed case form")
                    else:
                        return xa_o2_pre_loop(xa_o2_pre_push_case(tail(args), lex, cons(cons(head(args), lex), rem)), funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("cond")):
                    return xa_o2_pre_loop(xa_o2_pre_push_cond(args, lex, funs, globs, rem), funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("setq")):
                    raise RuntimeError("Pure error: Alien is strictly pure; setq is not supported")
                elif al_equal(__xar_case_k, sym("while")):
                    raise RuntimeError("Pure error: Alien is strictly pure; while is not supported")
                elif al_equal(__xar_case_k, sym("defvar")):
                    raise RuntimeError("Pure error: Alien is strictly pure; defvar is not supported")
                elif al_equal(__xar_case_k, sym("return-val")):
                    return xa_o2_pre_loop((cons(cons(head(args), lex), rem) if pairp(args) else rem), funs, globs, cspec, intop)
                elif al_equal(__xar_case_k, sym("progn")) or al_equal(__xar_case_k, sym("and")) or al_equal(__xar_case_k, sym("or")) or al_equal(__xar_case_k, sym("values")) or al_equal(__xar_case_k, sym("with-arena")) or al_equal(__xar_case_k, sym("catch-return")):
                    return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                else:
                    hn = str(hd)
                    if ((al_len(hn) > 0) and al_num_eq(al_at(hn, 0), 95)):
                        if al_equal(hn, "__xa_vec_lit"):
                            return xa_o2_pre_loop(rem, funs, globs, cspec, intop)
                        elif al_equal(hn, "__xa_contract_fail"):
                            return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                        elif al_equal(hn, "__xa_contract_nonnegative"):
                            _ac = xa_arity_check(">=", cons(2, 2), argc)
                            return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                        elif (al_equal(hn, "__xa_raw_f64_struct") or al_equal(hn, "__xa_raw_i64_struct")):
                            if (argc < 1):
                                raise RuntimeError(("Malformed " + hn))
                            else:
                                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, tail(args)), funs, globs, cspec, intop)
                        elif (al_equal(hn, "__xa_raw_f64_ref") or al_equal(hn, "__xa_raw_i64_ref")):
                            if (not al_num_eq(argc, 2)):
                                raise RuntimeError(("Malformed " + hn))
                            else:
                                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                        elif al_equal(hn, "__xa_plain_vec_p"):
                            if (not al_num_eq(argc, 1)):
                                raise RuntimeError("Malformed __xa_plain_vec_p")
                            else:
                                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                        elif (al_equal(hn, "__xa_raw_f64_struct_p") or al_equal(hn, "__xa_raw_i64_struct_p")):
                            if (not al_num_eq(argc, 3)):
                                raise RuntimeError(("Malformed " + hn))
                            else:
                                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                        elif al_equal(hn, "__xa_lam_ret"):
                            if ((not al_num_eq(argc, 1)) or (stringp(head(args)) is None)):
                                raise RuntimeError("Malformed __xa_lam_ret")
                            else:
                                return xa_o2_pre_loop(rem, funs, globs, cspec, intop)
                        elif al_equal(hn, "__xa_setq"):
                            if ((not al_num_eq(argc, 2)) or (symbolp(head(args)) is None)):
                                raise RuntimeError("Malformed __xa_setq form")
                            else:
                                vnm = str(head(args))
                                if (xa_sb_has_p(vnm, lex) is None):
                                    raise RuntimeError(("Pure error: __xa_setq requires unboxed local slot: " + vnm))
                                else:
                                    return xa_o2_pre_loop(cons(cons(nth(1, args), lex), rem), funs, globs, cspec, intop)
                        elif al_equal(hn, "__xa_uniq"):
                            if ((argc < 2) or (argc > 4)):
                                raise RuntimeError("Malformed __xa_uniq form")
                            else:
                                return xa_o2_pre_loop(cons(cons(nth(1, args), lex), rem), funs, globs, cspec, intop)
                        elif al_equal(hn, "__xa_while"):
                            if (argc < 1):
                                raise RuntimeError("Malformed __xa_while form")
                            else:
                                return xa_o2_pre_loop(xa_push_exprs_with(lex, rem, args), funs, globs, cspec, intop)
                        else:
                            return xa_o2_pre_check_call(hn, args, argc, lex, rem, funs, globs, cspec, intop)
                    else:
                        return xa_o2_pre_check_call(hn, args, argc, lex, rem, funs, globs, cspec, intop)

# Validates parameter counts (<=1030), form shapes, `TAG_CELL` bans, and bodies for all module functions in
# `-O2` precheck, reusing precomputed `mres-tbl` entries when available.
def xa_o2_pre_check_defuns_with(names, funs, globs, cspec, mres_tbl):
    if (names is None):
        return True
    else:
        fn = head(names)
        frec = xa_sb_get_val(fn, funs)
        if (frec is None):
            return xa_o2_pre_check_defuns_with(tail(names), funs, globs, cspec, mres_tbl)
        else:
            params = nth(2, frec)
            body = nth(3, frec)
            if (body is None):
                return xa_o2_pre_check_defuns_with(tail(names), funs, globs, cspec, mres_tbl)
            elif (xa_list_len(params) > 1030):
                raise RuntimeError("Too many function parameters (max 1030)")
            elif ((xa_asm_proper_list_p(params) is None) or
                (xa_o2_sc_all_syms_p(params) is None) or
                (xa_asm_proper_list_p(body) is None)):
                raise RuntimeError(("Malformed defun form: " + fn))
            else:
                mhit = xa_sb_get_val(fn, mres_tbl)
                mc = (mhit if (not (mhit is None)) else xa_analyze_fn_body_with(params, body))
                if (al_bool((head(mc) is None)) is None):
                    raise RuntimeError("Pure error: TAG_CELL mutable closure box is not supported")
                else:
                    lex0 = xa_sym_set_add_list(params, None)
                    _ok = xa_o2_pre_loop(xa_push_exprs_with(lex0, None, body), funs, globs, cspec, None)
                    return xa_o2_pre_check_defuns_with(tail(names), funs, globs, cspec, mres_tbl)

# Seed -O2 pre-check function table with (extern-c ...) declarations so FFI calls validate arity cleanly.
def xa_o2_pre_seed_ffi_externs(exts, funs):
    if (exts is None):
        return funs
    else:
        d = head(exts)
        anm = xa_ffi_ext_alien_name(d)
        ar = xa_ffi_list_len(xa_ffi_ext_params(d))
        return xa_o2_pre_seed_ffi_externs(tail(exts), xa_sb_put(anm, [None, ar], funs))

# Entry point running `-O1`-equivalent compile-time validation reusing precomputed `mres-tbl`.
def xa_o2_precheck_mod_with(mod, mres_tbl):
    gord = xa_cmod_xcmglobord(mod)
    if (not (gord is None)):
        raise RuntimeError(("Pure error: mutable globals are not supported: " + tail(head(gord))))
    else:
        ffi = xa_cmod_ffi(mod)
        exts = (head(ffi) if pairp(ffi) else None)
        funs = xa_o2_pre_seed_ffi_externs(exts, xa_cmod_xcmfuns(mod))
        globs = xa_cmod_xcmglobs(mod)
        cspec = xa_cmod_caps(mod)
        _ok1 = xa_o2_pre_check_defuns_with(xa_cmod_xcmfunord(mod), funs, globs, cspec, mres_tbl)
        _ok2 = xa_o2_pre_loop(xa_push_exprs_with(None, None, xa_cmod_xcmtops(mod)), funs, globs, cspec, True)
        return mod

# Verifies a function has unique non-reserved parameter names and 1–4 `f64`-typed parameters for `$f64` ABI
# eligibility.
def xa_o2_f64abi_count_f64(params, ptypes, seen, nf64):
    if (params is None):
        return (al_bool((nf64 >= 1)) and al_bool((nf64 <= 4)))
    else:
        p = str(head(params))
        if (al_equal(p, "nil") or al_equal(p, "t") or (not (xa_sb_has_p(p, seen) is None))):
            return None
        else:
            pt = (0 if (ptypes is None) else head(ptypes))
            rpt = (None if (ptypes is None) else tail(ptypes))
            if al_equal(pt, "f64"):
                if (nf64 >= 4):
                    return None
                else:
                    return xa_o2_f64abi_count_f64(tail(params), rpt, xa_avl_put(p, True, seen), (nf64 + 1))
            else:
                return xa_o2_f64abi_count_f64(tail(params), rpt, xa_avl_put(p, True, seen), nf64)

