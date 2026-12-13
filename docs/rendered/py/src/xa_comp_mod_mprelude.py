# [Alien pure view (python) | 220 fns, 0 structs | 39 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Record `<mod>/<sym>` entries from a module `(export ...)` clause into the unit's exported-symbol AVL set.
def xa_xao_add_mod_exps(mname, syms, acc):
    if (pairp(syms) is None):
        return acc
    else:
        s = head(syms)
        if symbolp(s):
            return xa_xao_add_mod_exps(mname, tail(syms), xa_avl_put((mname + ("/" + string_downcase(str(s)))), True, acc))
        else:
            return xa_xao_add_mod_exps(mname, tail(syms), acc)

# Scan a `(module <name> ...)` body for `(export ...)` clauses to determine which macros are exported.
def xa_xao_scan_mod_exps(mname, body, acc):
    if (pairp(body) is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "export")):
            return xa_xao_scan_mod_exps(mname, tail(body), xa_xao_add_mod_exps(mname, tail(f), acc))
        else:
            return xa_xao_scan_mod_exps(mname, tail(body), acc)

# Collect all exported `<mod>/<sym>` names across every `(module ...)` block in a compilation unit.
def xa_xao_unit_mod_exports(forms, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            symbolp(nth(1, f))):
            return xa_xao_unit_mod_exports(tail(forms), xa_xao_scan_mod_exps(string_downcase(str(nth(1, f))), tail(tail(f)), acc))
        else:
            return xa_xao_unit_mod_exports(tail(forms), acc)

# Build the per-unit mangling map (`name -> __xam_p<uid>_<name>`) for pure private helpers (`def-`/`defun-local`).
def xa_xao_collect_priv_rmap(forms, uid, rmap):
    if (pairp(forms) is None):
        return rmap
    else:
        f = head(forms)
        fn = (
            xa_def_hdr_name(nth(1, f))
            if (pairp(f) and al_truthy(xa_proper_list_p(f)) and symbolp(head(f)) and (xa_list_len(f) >= 4))
            else None
        )
        if (not (fn is None)):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "def-") or al_equal(hn, "defun-local")):
                sig = xa_split_defun_sig(tail(tail(tail(f))))
                nm = string_downcase(str(fn))
                if al_truthy(nth(2, sig)):
                    return xa_xao_collect_priv_rmap(tail(forms), uid, rmap)
                else:
                    mangled = string_to_symbol(("__xam_p" + (str(uid) + ("_" + nm))))
                    return xa_xao_collect_priv_rmap(tail(forms), uid, xa_avl_put(nm, mangled, rmap))
            else:
                return xa_xao_collect_priv_rmap(tail(forms), uid, rmap)
        else:
            return xa_xao_collect_priv_rmap(tail(forms), uid, rmap)

# CPS helper alpha-renaming elements of a proper or dotted list during cross-unit XAO macro prelude mangling.
def xa_xao_arw_list(xs, rmap, lex, kstk):
    if (xs is None):
        return xa_xao_arw_co(None, kstk)
    elif pairp(xs):
        return xa_xao_arw_ev(head(xs), rmap, lex, cons([0, None, tail(xs), rmap, lex], kstk))
    else:
        return xa_xao_arw_ev(xs, rmap, lex, kstk)

# Element-by-element XAO alpha-renamer for `__xa_vec_lit` inside quasiquote templates.
def xa_xao_arw_qq_vec(xs, depth, rmap, lex, kstk):
    if (pairp(xs) is None):
        return xa_xao_arw_co(xs, kstk)
    else:
        return xa_xao_arw_qq(head(xs), depth, rmap, lex, cons([14, tail(xs), depth, rmap, lex], kstk))

# CPS helper alpha-renaming only unquoted expressions inside `quasiquote` templates for XAO macro preludes.
def xa_xao_arw_qq(form, depth, rmap, lex, kstk):
    if (pairp(form) is None):
        return xa_xao_arw_co(form, kstk)
    else:
        hd = head(form)
        tl = tail(form)
        if (symbolp(hd) and al_equal(string_downcase(str(hd)), "__xa_vec_lit")):
            return xa_xao_arw_qq_vec(tl, depth, rmap, lex, cons([4, hd], kstk))
        elif (symbolp(hd) and
            (al_equal(string_downcase(str(hd)), "unquote") or
                al_equal(string_downcase(str(hd)), "unquote-splicing")) and
            pairp(tl) and
            (tail(tl) is None)):
            if al_equal(depth, 0):
                return xa_xao_arw_ev(head(tl), rmap, lex, cons([5, hd], kstk))
            else:
                return xa_xao_arw_qq(head(tl), (depth - 1), rmap, lex, cons([5, hd], kstk))
        elif (symbolp(hd) and
            al_equal(string_downcase(str(hd)), "quasiquote") and
            pairp(tl) and
            (tail(tl) is None)):
            return xa_xao_arw_qq(head(tl), (depth + 1), rmap, lex, cons([5, hd], kstk))
        else:
            return xa_xao_arw_qq(hd, depth, rmap, lex, cons([3, tl, depth, rmap, lex], kstk))

# CPS helper alpha-renaming `let`/`let*`/`par-let` binding RHSs and bodies while respecting lexical shadowing.
def xa_xao_arw_let_step(hd, nd, td, body, blex, is_st, olex, rmap, kstk):
    if (td is None):
        return xa_xao_arw_list(body, rmap, blex, cons([1, [hd, reverse(nd)]], kstk))
    else:
        b0 = head(td)
        nlex = (blex if al_truthy(is_st) else olex)
        if (pairp(b0) and pairp(tail(b0)) and (tail(tail(b0)) is None)):
            return xa_xao_arw_ev(nth(1, b0), rmap, nlex, cons(
                [2, hd, nd, tail(td), body, head(b0), xa_umac_bind_one_avl(head(b0), blex), is_st, olex, rmap],
                kstk
            ))
        elif (pairp(b0) and (tail(b0) is None)):
            return xa_xao_arw_let_step(hd, cons(b0, nd), tail(td), body, xa_umac_bind_one_avl(head(b0), blex), is_st, olex, rmap, kstk)
        elif symbolp(b0):
            return xa_xao_arw_let_step(hd, cons(b0, nd), tail(td), body, xa_umac_bind_one_avl(b0, blex), is_st, olex, rmap, kstk)
        else:
            return xa_xao_arw_list(body, rmap, blex, cons([1, [hd, xa_append_fast(reverse(nd), td)]], kstk))

# CPS helper alpha-renaming `case` clause bodies while leaving datum heads untouched.
def xa_xao_arw_case(cls, rmap, lex, kstk):
    if (pairp(cls) is None):
        return xa_xao_arw_co(cls, kstk)
    else:
        cl = head(cls)
        if pairp(cl):
            return xa_xao_arw_list(tail(cl), rmap, lex, cons([6, None, tail(cls), head(cl), rmap, lex], kstk))
        else:
            return xa_xao_arw_co(cls, kstk)

# CPS helper alpha-renaming `match`/`recv-match` clauses while shadowing pattern-bound variables.
def xa_xao_arw_match_cl(cl, done, rest, isrecv, rmap, lex, kstk):
    if ((pairp(cl) is None) or (pairp(tail(cl)) is None)):
        return xa_xao_arw_co(cl, cons([8, done, rest, isrecv, rmap, lex], kstk))
    else:
        pat = head(cl)
        crem = tail(cl)
        if (al_truthy(isrecv) and
            pairp(pat) and
            symbolp(head(pat)) and
            al_equal(string_downcase(str(head(pat))), ":after") and
            pairp(tail(pat))):
            return xa_xao_arw_ev(nth(1, pat), rmap, lex, cons([9, done, rest, head(pat), crem, isrecv, rmap, lex], kstk))
        else:
            nlex = xa_umac_clause_pat_lex_avl(pat, lex)
            return xa_xao_arw_list(crem, rmap, nlex, cons([7, done, rest, pat, isrecv, rmap, lex], kstk))

# CPS-style AST alpha-renamer substituting unit-mangled `__xam_p<uid>_<name>` helper names across macro/helper bodies.
def xa_xao_arw_ev(expr, rmap, lex, kstk):
    if symbolp(expr):
        sn = string_downcase(str(expr))
        if (xa_avl_get(sn, lex) is None):
            hit = xa_avl_get(sn, rmap)
            return xa_xao_arw_co((expr if (hit is None) else tail(hit)), kstk)
        else:
            return xa_xao_arw_co(expr, kstk)
    elif (pairp(expr) is None):
        return xa_xao_arw_co(expr, kstk)
    elif (symbolp(head(expr)) is None):
        return xa_xao_arw_list(expr, rmap, lex, kstk)
    else:
        hd = head(expr)
        args = tail(expr)
        hn = string_downcase(str(head(expr)))
        if (al_equal(hn, "quote") or al_equal(hn, "__xa_vec_lit")):
            return xa_xao_arw_co(expr, kstk)
        elif (al_equal(hn, "quasiquote") and pairp(args) and (tail(args) is None)):
            return xa_xao_arw_qq(head(args), 0, rmap, lex, cons([5, hd], kstk))
        elif ((al_equal(hn, "let") or al_equal(hn, "par-let") or al_equal(hn, "let*")) and pairp(args)):
            if pairp(head(args)):
                return xa_xao_arw_let_step(hd, None, head(args), tail(args), lex, al_equal(hn, "let*"), lex, rmap, kstk)
            else:
                return xa_xao_arw_list(tail(args), rmap, lex, cons([1, [hd, head(args)]], kstk))
        elif ((al_equal(hn, "bind") or al_equal(hn, "mv-let")) and pairp(args) and pairp(tail(args))):
            nlex = xa_umac_bind_ps_avl(head(args), lex)
            return xa_xao_arw_ev(nth(1, args), rmap, lex, cons([10, hd, head(args), tail(tail(args)), rmap, nlex], kstk))
        elif (al_equal(hn, "lambda") and pairp(args)):
            nlex = xa_umac_bind_ps_avl(head(args), lex)
            return xa_xao_arw_list(tail(args), rmap, nlex, cons([1, [hd, head(args)]], kstk))
        elif (al_equal(hn, "case") and pairp(args)):
            return xa_xao_arw_ev(head(args), rmap, lex, cons([11, hd, tail(args), rmap, lex], kstk))
        elif (al_equal(hn, "match") and pairp(args)):
            return xa_xao_arw_ev(head(args), rmap, lex, cons([12, hd, tail(args), rmap, lex], kstk))
        elif al_equal(hn, "recv-match"):
            if pairp(args):
                return xa_xao_arw_match_cl(head(args), None, tail(args), True, rmap, lex, cons([1, [hd]], kstk))
            else:
                return xa_xao_arw_co(expr, kstk)
        else:
            hit = (xa_avl_get(hn, rmap) if (xa_avl_get(hn, lex) is None) else None)
            nhd = (hd if (hit is None) else tail(hit))
            return xa_xao_arw_list(args, rmap, lex, cons([1, [nhd]], kstk))

# Continuation dispatcher for the CPS XAO macro-prelude alpha-renamer.
def xa_xao_arw_co(val, kstk):
    if (kstk is None):
        return val
    else:
        fr = head(kstk)
        rem = tail(kstk)
        k = head(fr)
        if al_equal(k, 0):
            nd = cons(val, nth(1, fr))
            td = nth(2, fr)
            if (td is None):
                return xa_xao_arw_co(reverse(nd), rem)
            elif pairp(td):
                return xa_xao_arw_ev(head(td), nth(3, fr), nth(4, fr), cons([0, nd, tail(td), nth(3, fr), nth(4, fr)], rem))
            else:
                return xa_xao_arw_ev(td, nth(3, fr), nth(4, fr), cons([13, reverse(nd)], rem))
        elif al_equal(k, 1):
            return xa_xao_arw_co(xa_append_fast(nth(1, fr), val), rem)
        elif al_equal(k, 2):
            return xa_xao_arw_let_step(nth(1, fr), cons([nth(5, fr), val], nth(2, fr)), nth(3, fr), nth(4, fr), nth(6, fr), nth(7, fr), nth(8, fr), nth(9, fr), rem)
        elif al_equal(k, 3):
            return xa_xao_arw_qq(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), cons([4, val], rem))
        elif al_equal(k, 4):
            return xa_xao_arw_co(cons(nth(1, fr), val), rem)
        elif al_equal(k, 5):
            return xa_xao_arw_co([nth(1, fr), val], rem)
        elif al_equal(k, 6):
            nd = cons(cons(nth(3, fr), val), nth(1, fr))
            td = nth(2, fr)
            if (pairp(td) is None):
                return xa_xao_arw_co(reverse(nd), rem)
            else:
                cl = head(td)
                if pairp(cl):
                    return xa_xao_arw_list(tail(cl), nth(4, fr), nth(5, fr), cons([6, nd, tail(td), head(cl), nth(4, fr), nth(5, fr)], rem))
                else:
                    return xa_xao_arw_co(xa_append_fast(reverse(nd), td), rem)
        elif al_equal(k, 7):
            nd = cons(cons(nth(3, fr), val), nth(1, fr))
            td = nth(2, fr)
            if (pairp(td) is None):
                return xa_xao_arw_co(reverse(nd), rem)
            else:
                return xa_xao_arw_match_cl(head(td), nd, tail(td), nth(4, fr), nth(5, fr), nth(6, fr), rem)
        elif al_equal(k, 8):
            nd = cons(val, nth(1, fr))
            td = nth(2, fr)
            if (pairp(td) is None):
                return xa_xao_arw_co(reverse(nd), rem)
            else:
                return xa_xao_arw_match_cl(head(td), nd, tail(td), nth(3, fr), nth(4, fr), nth(5, fr), rem)
        elif al_equal(k, 9):
            return xa_xao_arw_list(nth(4, fr), nth(6, fr), nth(7, fr), cons([7, nth(1, fr), nth(2, fr), [nth(3, fr), val], nth(5, fr), nth(6, fr), nth(7, fr)], rem))
        elif al_equal(k, 10):
            return xa_xao_arw_list(nth(3, fr), nth(4, fr), nth(5, fr), cons([1, [nth(1, fr), nth(2, fr), val]], rem))
        elif al_equal(k, 11):
            return xa_xao_arw_case(nth(2, fr), nth(3, fr), nth(4, fr), cons([1, [nth(1, fr), val]], rem))
        elif al_equal(k, 12):
            cls = nth(2, fr)
            if pairp(cls):
                return xa_xao_arw_match_cl(head(cls), None, tail(cls), None, nth(3, fr), nth(4, fr), cons([1, [nth(1, fr), val]], rem))
            else:
                return xa_xao_arw_co([nth(1, fr), val], rem)
        elif al_equal(k, 14):
            return xa_xao_arw_qq_vec(nth(1, fr), nth(2, fr), nth(3, fr), nth(4, fr), cons([4, val], rem))
        else:
            return xa_xao_arw_co(xa_xao_append_dotted(nth(1, fr), val), rem)

# Prepend a proper list prefix onto an arbitrary (possibly dotted) tail.
def xa_xao_append_dotted(xs, tl):
    return xa_xao_rev_dotted(reverse(xs), tl)

# Tail-recursive helper reversing a prefix onto a possibly improper tail.
def xa_xao_rev_dotted(rxs, acc):
    if (rxs is None):
        return acc
    else:
        return xa_xao_rev_dotted(tail(rxs), cons(head(rxs), acc))

# Alpha-rename a sequence of expressions under a unit's mangling map and lexical scope.
def xa_xao_arw_exprs(exprs, rmap, lex, acc):
    if (exprs is None):
        return reverse(acc)
    else:
        return xa_xao_arw_exprs(tail(exprs), rmap, lex, cons(xa_xao_arw_ev(head(exprs), rmap, lex, None), acc))

# Alpha-rename refinement-predicate expressions inside a parameter list while preserving dotted tails.
def xa_xao_arw_params_loop(ps, rmap, lex, acc):
    if (pairp(ps) is None):
        if (ps is None):
            return reverse(acc)
        else:
            return xa_xao_append_dotted(reverse(acc), ps)
    else:
        p = head(ps)
        if (pairp(p) and pairp(tail(p)) and pairp(tail(tail(p)))):
            np = [head(p), nth(1, p), xa_xao_arw_ev(nth(2, p), rmap, lex, None)]
            return xa_xao_arw_params_loop(tail(ps), rmap, lex, cons(np, acc))
        else:
            return xa_xao_arw_params_loop(tail(ps), rmap, lex, cons(p, acc))

# Alpha-rename a return-type refinement predicate (with `result` shadowed).
def xa_xao_arw_ret(rt, rmap, lex):
    if al_truthy(xa_umac_ret_ref_p(rt)):
        return [head(rt), xa_xao_arw_ev(nth(1, rt), rmap, xa_avl_put("result", True, lex), None)]
    else:
        return rt

# Rewrite a unit helper function definition to its mangled `__xam_p<uid>_<name>` symbol and alpha-rename its body.
def xa_xao_arw_def_form(f, rmap):
    if (rmap is None):
        return f
    else:
        hdr = nth(1, f)
        fn = xa_def_hdr_name(hdr)
        nm = string_downcase(str(fn))
        hit = xa_avl_get(nm, rmap)
        out_hd = (head(f) if (hit is None) else sym("def"))
        out_hdr = (hdr if (hit is None) else (cons(tail(hit), tail(hdr)) if pairp(hdr) else tail(hit)))
        ps = nth(2, f)
        lex = xa_umac_bind_ps_avl(ps, None)
        nps = xa_xao_arw_params_loop(ps, rmap, lex, None)
        sig = xa_split_defun_sig(tail(tail(tail(f))))
        nret = (xa_xao_arw_ret(nth(1, sig), rmap, lex) if al_truthy(head(sig)) else None)
        nbody = xa_xao_arw_exprs(nth(4, sig), rmap, lex, None)
        withcap = (cons(nth(3, sig), nbody) if al_truthy(nth(2, sig)) else nbody)
        nrest = (cons(sym("->"), cons(nret, withcap)) if al_truthy(head(sig)) else withcap)
        return cons(out_hd, cons(out_hdr, cons(nps, nrest)))

# Alpha-rename a `defmacro` body so references to unit helpers target their mangled prelude copies.
def xa_xao_arw_mac_form(mf, rmap):
    if (rmap is None):
        return mf
    else:
        ps = nth(2, mf)
        lex = xa_umac_bind_ps_avl(ps, None)
        nbody = xa_xao_arw_exprs(tail(tail(tail(mf))), rmap, lex, None)
        return cons(sym("defmacro"), cons(nth(1, mf), cons(ps, nbody)))

# Check whether a `defmacro` is globally visible (top-level or explicitly exported from its `module`).
def xa_xao_mac_exported_p(mf, mod_exps):
    mnm = string_downcase(str(nth(1, mf)))
    sl = string_find(mnm, "/", 0)
    if (sl < 0):
        return True
    else:
        return al_bool((not (xa_avl_get(mnm, mod_exps) is None)))

# Build the mangling map (`name -> __xam_p<uid>_<name>`) for pure public functions across XAO units.
def xa_xao_collect_pub_rmap(forms, uid, rmap):
    if (pairp(forms) is None):
        return rmap
    else:
        f = head(forms)
        fn = (
            xa_def_hdr_name(nth(1, f))
            if (pairp(f) and al_truthy(xa_proper_list_p(f)) and symbolp(head(f)) and (xa_list_len(f) >= 4))
            else None
        )
        if (not (fn is None)):
            hn = string_downcase(str(head(f)))
            if (al_equal(hn, "def") or al_equal(hn, "defun")):
                sig = xa_split_defun_sig(tail(tail(tail(f))))
                nm = string_downcase(str(fn))
                if al_truthy(nth(2, sig)):
                    return xa_xao_collect_pub_rmap(tail(forms), uid, rmap)
                else:
                    mangled = string_to_symbol(("__xam_p" + (str(uid) + ("_" + nm))))
                    return xa_xao_collect_pub_rmap(tail(forms), uid, xa_avl_put(nm, mangled, rmap))
            else:
                return xa_xao_collect_pub_rmap(tail(forms), uid, rmap)
        else:
            return xa_xao_collect_pub_rmap(tail(forms), uid, rmap)

# Copy entries for `ks` from one AVL map into another.
def xa_xao_merge_avl_keys(ks, src, dst):
    if (ks is None):
        return dst
    else:
        k = head(ks)
        hit = xa_avl_get(k, src)
        return xa_xao_merge_avl_keys(tail(ks), src, (dst if (hit is None) else xa_avl_put(k, tail(hit), dst)))

# Overlay a unit's private mangling map on top of the shared public mangling map.
def xa_xao_merge_avl(over, base):
    if (over is None):
        return base
    else:
        return xa_xao_merge_avl_keys(xa_avl_keys_stk([over], None), over, base)

# Partition a unit's forms into module-private macros, exported macros, and non-macro forms.
def xa_xao_split_unit_macs(forms, mod_exps, priv_macs, exp_macs, other_forms):
    if (forms is None):
        return [reverse(priv_macs), reverse(exp_macs), reverse(other_forms)]
    else:
        f = head(forms)
        if (al_truthy(xa_umac_form_is_defmacro_p(f)) and
            al_truthy(xa_proper_list_p(f)) and
            (xa_list_len(f) >= 4) and
            symbolp(nth(1, f))):
            if al_truthy(xa_xao_mac_exported_p(f, mod_exps)):
                return xa_xao_split_unit_macs(tail(forms), mod_exps, priv_macs, cons(f, exp_macs), other_forms)
            else:
                return xa_xao_split_unit_macs(tail(forms), mod_exps, cons(f, priv_macs), exp_macs, other_forms)
        else:
            return xa_xao_split_unit_macs(tail(forms), mod_exps, priv_macs, exp_macs, cons(f, other_forms))

# Filter a form list down to `defmacro` forms whose names appear in `mset`.
def xa_xao_pick_mset_macs(forms, mset, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (al_truthy(xa_umac_form_is_defmacro_p(f)) and
            pairp(tail(f)) and
            symbolp(nth(1, f)) and
            (not (xa_avl_get(string_downcase(str(nth(1, f))), mset) is None))):
            return xa_xao_pick_mset_macs(tail(forms), mset, cons(f, acc))
        else:
            return xa_xao_pick_mset_macs(tail(forms), mset, acc)

# Iteratively expand a fixed subset (`base-mset`) of macros in sandbox waves until none of them remain active.
# !caps: !jit
def xa_xao_run_base_waves(forms, base_mset, start_id, pass_num, allow_pre, left):
    act_macs = xa_xao_pick_mset_macs(forms, base_mset, None)
    if (act_macs is None):
        return cons(True, forms)
    elif (pass_num >= 16):
        return cons(None, "Macro expansion meta-pass limit exceeded (max 16)")
    else:
        col = xa_umac_collect_macros(act_macs, None, None)
        all_mset = head(col)
        macs = tail(col)
        hm = xa_umac_index_helpers_in(forms, None, None, allow_pre)
        sp = xa_umac_split_ready(macs, all_mset, head(hm), tail(hm), None, None, cons(None, None), None)
        ready = nth(0, sp)
        helpers = nth(2, sp)
        if (ready is None):
            return cons(
                None,
                "Macro dependency cycle: no defmacro can compile without expanding another active defmacro"
            )
        else:
            _xchk1 = xa_umac_chk_no_xam_in(ready, allow_pre)
            _xchk2 = xa_umac_chk_no_xam_in(helpers, allow_pre)
            pm_info = xa_mod_find_privmeta(forms, None, None, None, None)
            privmap = nth(1, pm_info)
            hasauth = nth(2, pm_info)
            authcounts = (nth(3, pm_info) if al_truthy(hasauth) else None)
            pre_mset = (xa_xao_before_sep_macs(forms, None) if al_truthy(allow_pre) else None)
            cr_macs = xa_umac_compile_ready(
                ready,
                0,
                None,
                None,
                None,
                None,
                privmap,
                hasauth,
                authcounts,
                pre_mset,
                None,
                xa_umac_mres_table(forms, ready, pre_mset)
            )
            mac_fns = head(cr_macs)
            forms2 = (xa_mod_update_privmeta(forms, tail(cr_macs), None) if al_truthy(hasauth) else forms)
            walker = xa_std_parse_lisp(xa_umac_walker_src())
            bundle = xa_append_fast(helpers, xa_append_fast(mac_fns, walker))
            rset = xa_umac_ready_set(ready, None)
            part = xa_umac_partition(forms2, rset, 0, None, None)
            smgs = xa_umac_mg_uniq_loop([forms], None, None)
            bres = xa_umac_exec_batches(bundle, tail(part), start_id, 0, None, True, 512, left, rset, smgs)
            if (head(bres) is None):
                return bres
            else:
                bo = tail(bres)
                nforms = xa_umac_splice_skel(head(part), nth(0, bo), None)
                nid = nth(1, bo)
                return xa_xao_run_base_waves(nforms, base_mset, nid, (pass_num + 1), allow_pre, nth(3, bo))

# Expand module-private macros inside their defining XAO unit with optional sibling pure helpers (`sib-forms`) bound.
# !caps: !jit
def xa_xao_expand_priv_mod_macs_with(um, mod_exps, sib_forms):
    sp = xa_xao_split_unit_macs(um, mod_exps, None, None, None)
    pmacs = nth(0, sp)
    emacs = nth(1, sp)
    others = nth(2, sp)
    if (pmacs is None):
        return um
    else:
        pmset = head(xa_umac_collect_macros(pmacs, None, None))
        if (al_or(xa_umac_mentions_any(emacs, pmset), lambda: xa_umac_mentions_any(others, pmset)) is None):
            return um
        else:
            start_id = (xa_umac_max_mg_loop([sib_forms, um], 0) + 1)
            pre = (pmacs if (sib_forms is None) else xa_append_fast(sib_forms, pmacs))
            comb = xa_append_fast(pre, cons([sym("__xa_xao_unit_sep__")], xa_append_fast(others, emacs)))
            res = xa_xao_run_base_waves(comb, pmset, start_id, 0, al_bool((not (sib_forms is None))), xa_umac_total_fuel())
            if (head(res) is None):
                raise RuntimeError(("Macro expansion error: " + tail(res)))
            else:
                new_after = xa_xao_after_sep(tail(res))
                return xa_append_fast(pmacs, new_after)

# Expand module-private macros inside their defining XAO unit before exporting the unit's macros to sibling units.
# !caps: !jit
def xa_xao_expand_priv_mod_macs(um, mod_exps):
    return xa_xao_expand_priv_mod_macs_with(um, mod_exps, None)

# Index one XAO unit's mangled `def`/`struct`/`data` helpers and raw alias metadata for cross-unit macro prelude construction.
def xa_xao_index_unit_helpers(forms, uid, rmap, hmap, tmap, priv_raw, pub_raw):
    if (forms is None):
        return [hmap, tmap, cons(priv_raw, pub_raw)]
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xa_proper_list_p(f)) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                (xa_list_len(f) >= 4) and
                (not (xa_def_hdr_name(nth(1, f)) is None))):
                sig = xa_split_defun_sig(tail(tail(tail(f))))
                if al_truthy(nth(2, sig)):
                    return xa_xao_index_unit_helpers(tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw)
                else:
                    orig_nm = string_downcase(str(xa_def_hdr_name(nth(1, f))))
                    is_pub = (al_equal(hn, "def") or al_equal(hn, "defun"))
                    is_mod_priv = (al_bool((is_pub is None)) and al_bool((string_find(orig_nm, "/", 0) >= 0)))
                    nf = xa_xao_arw_def_form(f, rmap)
                    nfn = xa_def_hdr_name(nth(1, nf))
                    nm = string_downcase(str(nfn))
                    entry = [uid, orig_nm, nth(2, f), nfn]
                    pr1 = (
                        priv_raw
                        if (al_truthy(is_pub) or al_truthy(is_mod_priv))
                        else xa_avl_put((str(uid) + (":" + orig_nm)), entry, priv_raw)
                    )
                    pu1 = (xa_avl_put(orig_nm, entry, pub_raw) if al_truthy(is_pub) else pub_raw)
                    return xa_xao_index_unit_helpers(tail(forms), uid, rmap, xa_avl_put(nm, cons(uid, nf), hmap), tmap, pr1, pu1)
            elif ((al_equal(hn, "struct") or al_equal(hn, "defstruct")) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                sn = nth(0, hinfo)
                tpset = xa_str_list_to_avl(nth(2, hinfo), None)
                fields = xa_mac_struct_fields_in_with(f, None, tpset)
                tagf = cons(uid, f)
                h1 = xa_avl_put(("make-" + sn), tagf, xa_avl_put((sn + "-p"), tagf, hmap))
                h2 = xa_umac_add_struct_ops(sn, fields, tagf, h1)
                t1 = xa_avl_put(sn, tagf, tmap)
                return xa_xao_index_unit_helpers(tail(forms), uid, rmap, h2, t1, priv_raw, pub_raw)
            elif (al_equal(hn, "data") and
                (xa_list_len(f) >= 3) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                tn = nth(0, hinfo)
                tagf = cons(uid, f)
                h1 = xa_avl_put((tn + "-p"), tagf, hmap)
                h2 = xa_umac_add_data_ops(tail(tail(f)), tagf, h1)
                t1 = xa_avl_put(tn, tagf, tmap)
                return xa_xao_index_unit_helpers(tail(forms), uid, rmap, h2, t1, priv_raw, pub_raw)
            elif (al_equal(hn, "type") and
                al_equal(xa_list_len(f), 3) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Type error")
                tn = nth(0, hinfo)
                tagf = cons(uid, f)
                t1 = xa_avl_put(tn, tagf, tmap)
                return xa_xao_index_unit_helpers(tail(forms), uid, rmap, hmap, t1, priv_raw, pub_raw)
            else:
                return xa_xao_index_unit_helpers(tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw)
        else:
            return xa_xao_index_unit_helpers(tail(forms), uid, rmap, hmap, tmap, priv_raw, pub_raw)

# Validate and collect exported `defmacro` definitions from one XAO unit with their bodies alpha-renamed.
def xa_xao_collect_unit_macs(forms, uid, mod_exps, rmap, mset, macs_acc):
    if (forms is None):
        return cons(mset, macs_acc)
    else:
        f = head(forms)
        if al_truthy(xa_umac_form_is_defmacro_p(f)):
            if ((xa_proper_list_p(f) is None) or (xa_list_len(f) < 4) or (symbolp(nth(1, f)) is None)):
                raise RuntimeError("Malformed defmacro: expected (defmacro name (params...) body...)")
            else:
                mnm = string_downcase(str(nth(1, f)))
                body = tail(tail(tail(f)))
                if al_truthy(xa_umac_reserved_p(mnm)):
                    raise RuntimeError(("Cannot define defmacro with reserved name: " + mnm))
                elif (not (xa_avl_get(mnm, mset) is None)):
                    raise RuntimeError(("Duplicate defmacro: " + mnm))
                elif (pairp(tail(body)) and al_truthy(xa_umac_cap_spec_p(head(body)))):
                    raise RuntimeError(("defmacro must be pure; capability annotations are not allowed on " + mnm))
                else:
                    _pchk = xa_umac_parse_params_loop(nth(2, f), None, None, mnm)
                    if al_truthy(xa_xao_mac_exported_p(f, mod_exps)):
                        nf = xa_xao_arw_mac_form(f, rmap)
                        return xa_xao_collect_unit_macs(tail(forms), uid, mod_exps, rmap, xa_avl_put(mnm, True, mset), cons(cons(uid, nf), macs_acc))
                    else:
                        return xa_xao_collect_unit_macs(tail(forms), uid, mod_exps, rmap, mset, macs_acc)
        else:
            return xa_xao_collect_unit_macs(tail(forms), uid, mod_exps, rmap, mset, macs_acc)

# Collect global type headers before the macro pass flattens any unit's modules.
def xa_xao_prescan_types(units, acc):
    if (units is None):
        return acc
    else:
        return xa_xao_prescan_types(tail(units), xa_mod_prescan_types(head(units), acc))

# Convert a list of `(__xa_mod_meta mname exps typs nullaries macs)` records into prelude-safe tuples without internal symbols.
def xa_xao_mod_metas_to_entries(ms, acc):
    if (ms is None):
        return reverse(acc)
    else:
        m = head(ms)
        return xa_xao_mod_metas_to_entries(tail(ms), cons(tail(m), acc))

# Merge one unit's extracted module interfaces into the manifest-wide `seed-mods` AVL map, rejecting duplicate module names.
def xa_xao_merge_unit_mods(ms, seen, acc):
    if (ms is None):
        return cons(seen, acc)
    else:
        m = head(ms)
        mnm = string_downcase(nth(1, m))
        if (not (xa_sb_has_p(mnm, seen) is None)):
            raise RuntimeError(("Module error: duplicate module " + mnm))
        else:
            return xa_xao_merge_unit_mods(tail(ms), xa_avl_put(mnm, True, seen), cons(m, acc))

# Prescan every unit in a macro-prelude manifest to collect all `(module ...)` interfaces for cross-unit `(import ...)`.
def xa_xao_prescan_mods(units, seen, acc):
    if (units is None):
        return reverse(acc)
    else:
        u = head(units)
        if al_truthy(xa_mod_has_forms_p(u)):
            uif = xa_mod_unit_iface(u, None)
            mr = xa_xao_merge_unit_mods(head(uif), seen, acc)
            return xa_xao_prescan_mods(tail(units), head(mr), tail(mr))
        else:
            return xa_xao_prescan_mods(tail(units), seen, acc)

# Filter `all-mods` to sibling `__xa_mod_meta` records not declared directly in `forms`.
def xa_xao_other_mod_metas(forms, all_mods, acc):
    if (all_mods is None):
        return reverse(acc)
    else:
        m = head(all_mods)
        mnm = string_downcase(nth(1, m))
        if al_truthy(xa_xao_unit_defines_mod_p(forms, mnm)):
            return xa_xao_other_mod_metas(forms, tail(all_mods), acc)
        else:
            return xa_xao_other_mod_metas(forms, tail(all_mods), cons(m, acc))

# Build a `seed-mods` AVL map containing every sibling module interface except those defined locally in `forms`.
def xa_xao_other_mods_for_unit(forms, all_mods, acc):
    return xa_mod_ifm_mods(xa_xao_other_mod_metas(forms, all_mods, acc), None)

# Check whether `forms` directly declares a top-level `(module <mnm> ...)`.
def xa_xao_unit_defines_mod_p(forms, mnm):
    if (forms is None):
        return None
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            symbolp(nth(1, f)) and
            al_equal(string_downcase(str(nth(1, f))), mnm)):
            return True
        else:
            return xa_xao_unit_defines_mod_p(tail(forms), mnm)

# Collect alpha-renamed module-private `defmacro` definitions from one XAO unit as `(uid . form)` pairs.
def xa_xao_collect_unit_priv_macs(forms, uid, mod_exps, rmap, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (al_truthy(xa_umac_form_is_defmacro_p(f)) and
            al_truthy(xa_proper_list_p(f)) and
            (xa_list_len(f) >= 4) and
            symbolp(nth(1, f)) and
            (xa_xao_mac_exported_p(f, mod_exps) is None)):
            return xa_xao_collect_unit_priv_macs(tail(forms), uid, mod_exps, rmap, cons(cons(uid, xa_xao_arw_mac_form(f, rmap)), acc))
        else:
            return xa_xao_collect_unit_priv_macs(tail(forms), uid, mod_exps, rmap, acc)

# Keep only tagged `(uid . form)` helpers owned by a unit other than `self-uid`.
def xa_xao_filter_other_uid(tforms, self_uid, acc):
    if (tforms is None):
        return reverse(acc)
    else:
        it = head(tforms)
        return xa_xao_filter_other_uid(tail(tforms), self_uid, (acc if al_equal(head(it), self_uid) else cons(it, acc)))

# Extract the raw `def` form from each `(xao-pre-alias uid name form)` record.
def xa_xao_strip_alias_defs(aliases, acc):
    if (aliases is None):
        return reverse(acc)
    else:
        return xa_xao_strip_alias_defs(tail(aliases), cons(nth(3, head(aliases)), acc))

# Deduplicate `(uid . form)` helper entries by `(kind:uid:name)` (separating type and value namespaces) in order.
def xa_xao_dedup_tagged_helpers(tforms, seen, acc):
    if (tforms is None):
        return cons(seen, reverse(acc))
    else:
        it = head(tforms)
        uid = head(it)
        hf = tail(it)
        hhd = (string_downcase(str(head(hf))) if (pairp(hf) and symbolp(head(hf))) else "")
        kind = (
            "T:"
            if (al_equal(hhd, "struct") or
                al_equal(hhd, "defstruct") or
                al_equal(hhd, "data") or
                al_equal(hhd, "type"))
            else "V:"
        )
        hnm0 = (
            (lambda h1: string_downcase(str((head(h1) if pairp(h1) else h1))))(nth(1, hf))
            if (pairp(hf) and pairp(tail(hf)))
            else ""
        )
        k = (kind + (str(uid) + (":" + hnm0)))
        if (not (xa_avl_get(k, seen) is None)):
            return xa_xao_dedup_tagged_helpers(tail(tforms), seen, acc)
        else:
            return xa_xao_dedup_tagged_helpers(tail(tforms), xa_avl_put(k, True, seen), cons(it, acc))

# Compute raw sibling pure helper defs + forwarding aliases needed by unit `uid`'s private macros `pmacs`.
def xa_xao_sib_forms_for_unit(uid, pmacs, hmap, tmap, pub_raw):
    if (pmacs is None):
        return None
    else:
        mmap = xa_xao_index_mac_map(pmacs, None)
        todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, None)
        h0 = xa_xao_reach_all(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None)
        sib_h = xa_xao_filter_other_uid(h0, uid, None)
        if (sib_h is None):
            return None
        else:
            pal = tail(xa_xao_collect_pub_aliases(sib_h, pub_raw, None, None))
            return xa_append_fast(xa_xao_strip_tags(sib_h, None), xa_xao_strip_alias_defs(pal, None))

# Pass 1a of XAO macro-prelude extraction: normalize, module-flatten, and collect initial mangling maps without
# expanding private module macros yet (so sibling pure helpers from all units can be indexed first).
def xa_xao_pass1a_units(units, uid, pub_rmap, uinfo_acc, outer_types, outer_mods):
    if (units is None):
        return cons(pub_rmap, reverse(uinfo_acc))
    else:
        u0 = xa_norm_vec_lits(head(units))
        _chk1 = xa_check_no_internal_syms_only(u0)
        _chk2 = xa_mod_chk_nested_modimp(u0)
        _chk3 = xa_umac_chk_no_xam_pre_only(u0)
        hasm = xa_mod_has_forms_p(u0)
        mod_exps = (xa_xao_unit_mod_exports(u0, None) if al_truthy(hasm) else None)
        seed_mods = (
            xa_xao_other_mods_for_unit(u0, outer_mods, None)
            if (al_truthy(hasm) and (not (outer_mods is None)))
            else None
        )
        um0 = (
            xa_mod_enforce_privs(xa_expand_modules_with_mods_opt(u0, outer_types, seed_mods, None))
            if al_truthy(hasm)
            else u0
        )
        priv_rmap = xa_xao_collect_priv_rmap(um0, uid, None)
        pub_rmap1 = xa_xao_collect_pub_rmap(um0, uid, pub_rmap)
        return xa_xao_pass1a_units(tail(units), (uid + 1), pub_rmap1, cons([uid, mod_exps, um0, priv_rmap, hasm], uinfo_acc), outer_types, outer_mods)

# Index pure helpers across all Pass-1a flattened units so private macros can call imported sibling pure helpers.
def xa_xao_index_pass1a(uinfos, pub_rmap, hmap, tmap, pub_raw):
    if (uinfos is None):
        return [hmap, tmap, pub_raw]
    else:
        ui = head(uinfos)
        uid = nth(0, ui)
        um0 = nth(2, ui)
        rmap = xa_xao_merge_avl(nth(3, ui), pub_rmap)
        hr = xa_xao_index_unit_helpers(um0, uid, rmap, hmap, tmap, None, pub_raw)
        return xa_xao_index_pass1a(tail(uinfos), pub_rmap, nth(0, hr), nth(1, hr), tail(nth(2, hr)))

# Collect unit ids whose pure helpers are reached by any other unit's macros (exported or private).
def xa_xao_mark_uids(tforms, self_uid, acc):
    if (tforms is None):
        return acc
    else:
        u = head(head(tforms))
        return xa_xao_mark_uids(tail(tforms), self_uid, (acc if al_equal(u, self_uid) else xa_avl_put(str(u), True, acc)))

# Collect every unit id that either exports a macro or supplies a pure helper reached by another unit's macro.
def xa_xao_pass1b_needed_uids(uinfos, pub_rmap0, hmap, tmap, acc):
    if (uinfos is None):
        return acc
    else:
        ui = head(uinfos)
        uid = nth(0, ui)
        mod_exps = nth(1, ui)
        um0 = nth(2, ui)
        rmap = xa_xao_merge_avl(nth(3, ui), pub_rmap0)
        sp = xa_xao_split_unit_macs(um0, mod_exps, None, None, None)
        emacs_raw = nth(1, sp)
        acc1 = (acc if (emacs_raw is None) else xa_avl_put(str(uid), True, acc))
        pmacs = xa_xao_collect_unit_priv_macs(um0, uid, mod_exps, rmap, None)
        emacs = xa_xao_arw_mac_list(emacs_raw, uid, rmap, None)
        allm = xa_append_fast(pmacs, emacs)
        if (allm is None):
            return xa_xao_pass1b_needed_uids(tail(uinfos), pub_rmap0, hmap, tmap, acc1)
        else:
            mmap = xa_xao_index_mac_map(allm, None)
            todo = xa_xao_seed_mac_syms(allm, hmap, tmap, None)
            h0 = xa_xao_reach_all(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None)
            return xa_xao_pass1b_needed_uids(tail(uinfos), pub_rmap0, hmap, tmap, xa_xao_mark_uids(h0, uid, acc1))

# Alpha-rename a list of `defmacro` forms under `rmap` and tag each with `uid`.
def xa_xao_arw_mac_list(ms, uid, rmap, acc):
    if (ms is None):
        return reverse(acc)
    else:
        return xa_xao_arw_mac_list(tail(ms), uid, rmap, cons(cons(uid, xa_xao_arw_mac_form(head(ms), rmap)), acc))

# True if any tagged helper in `tforms` is owned by a unit still pending expansion in `pending` (other than `self-uid`).
def xa_xao_has_pending_sib_p(tforms, self_uid, pending):
    if (tforms is None):
        return None
    elif ((not al_equal(head(head(tforms)), self_uid)) and
        (not (xa_avl_get(str(head(head(tforms))), pending) is None))):
        return True
    else:
        return xa_xao_has_pending_sib_p(tail(tforms), self_uid, pending)

# Return the subset of `need-uids` whose units actually have module-private macros requiring Pass-1b expansion.
def xa_xao_pass1b_pending_init(uinfos, need_uids, acc):
    if (uinfos is None):
        return acc
    else:
        ui = head(uinfos)
        uid = nth(0, ui)
        mod_exps = nth(1, ui)
        um0 = nth(2, ui)
        hasm = nth(4, ui)
        has_pm = (
            (
                al_bool((not (xa_avl_get(str(uid), need_uids) is None))) and
                al_bool((not (nth(0, xa_xao_split_unit_macs(um0, mod_exps, None, None, None)) is None)))
            )
            if al_truthy(hasm)
            else None
        )
        return xa_xao_pass1b_pending_init(tail(uinfos), need_uids, (xa_avl_put(str(uid), True, acc) if al_truthy(has_pm) else acc))

# One wave of Pass 1b: expand every pending unit whose sibling helpers are already expanded (or all remaining if `force`).
# Returns `(list uinfos2 new-pending changed-p)`.
# !caps: !jit
def xa_xao_pass1b_wave(uinfos, pub_rmap0, hmap, tmap, pub_raw, pending, force_2, pend_acc, chg, acc):
    if (uinfos is None):
        return [reverse(acc), pend_acc, chg]
    else:
        ui = head(uinfos)
        uid = nth(0, ui)
        mod_exps = nth(1, ui)
        um0 = nth(2, ui)
        priv_rmap0 = nth(3, ui)
        hasm = nth(4, ui)
        if (xa_avl_get(str(uid), pending) is None):
            return xa_xao_pass1b_wave(tail(uinfos), pub_rmap0, hmap, tmap, pub_raw, pending, force_2, pend_acc, chg, cons(ui, acc))
        else:
            rmap = xa_xao_merge_avl(priv_rmap0, pub_rmap0)
            pmacs = xa_xao_collect_unit_priv_macs(um0, uid, mod_exps, rmap, None)
            mmap = xa_xao_index_mac_map(pmacs, None)
            todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, None)
            h0 = head(xa_xao_reach_all_ext(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None, None, rmap))
            blocked = (xa_xao_has_pending_sib_p(h0, uid, pending) if (force_2 is None) else None)
            if al_truthy(blocked):
                return xa_xao_pass1b_wave(tail(uinfos), pub_rmap0, hmap, tmap, pub_raw, pending, force_2, xa_avl_put(str(uid), True, pend_acc), chg, cons(ui, acc))
            else:
                sib_h = xa_xao_filter_other_uid(h0, uid, None)
                sib_forms = (
                    None
                    if (sib_h is None)
                    else (
                        lambda pal:
                            xa_append_fast(xa_xao_strip_tags(sib_h, None), xa_xao_strip_alias_defs(pal, None))
                    )(tail(xa_xao_collect_pub_aliases(sib_h, pub_raw, None, None)))
                )
                um = xa_xao_expand_priv_mod_macs_with(um0, mod_exps, sib_forms)
                priv_rmap1 = (priv_rmap0 if al_eq(um, um0) else xa_xao_collect_priv_rmap(um, uid, None))
                return xa_xao_pass1b_wave(tail(uinfos), pub_rmap0, hmap, tmap, pub_raw, pending, force_2, pend_acc, True, cons([uid, mod_exps, um, priv_rmap1, hasm], acc))

# Rebuild the shared public mangling map across all units after Pass 1b waves finish.
def xa_xao_pass1b_finish(uinfos, pub_rmap, acc):
    if (uinfos is None):
        return cons(pub_rmap, reverse(acc))
    else:
        ui = head(uinfos)
        uid = nth(0, ui)
        um = nth(2, ui)
        return xa_xao_pass1b_finish(tail(uinfos), xa_xao_collect_pub_rmap(um, uid, pub_rmap), cons([uid, nth(1, ui), um, nth(3, ui)], acc))

# Iterate Pass-1b waves in dependency order, re-indexing expanded supplier helpers between waves so a private macro
# can call a sibling helper whose own body relies on that sibling's private macro.
# !caps: !jit
def xa_xao_pass1b_fixpt(uinfos, pub_rmap0, hmap, tmap, pub_raw, pending, round):
    if ((pending is None) or (round >= 16)):
        return uinfos
    else:
        w = xa_xao_pass1b_wave(uinfos, pub_rmap0, hmap, tmap, pub_raw, pending, None, None, None, None)
        uinfos1 = nth(0, w)
        pend1 = nth(1, w)
        chg = nth(2, w)
        if (pend1 is None):
            return uinfos1
        elif (chg is None):
            return nth(0, xa_xao_pass1b_wave(uinfos, pub_rmap0, hmap, tmap, pub_raw, pending, True, None, None, None))
        else:
            pub1 = head(xa_xao_pass1b_finish(uinfos1, None, None))
            idx1 = xa_xao_index_pass1a(uinfos1, pub1, None, None, None)
            return xa_xao_pass1b_fixpt(uinfos1, pub1, nth(0, idx1), nth(1, idx1), nth(2, idx1), pend1, (round + 1))

# Pass 1 of XAO macro-prelude extraction: normalize, expand modules and needed private macros in dependency order
# (with cross-unit pure helpers visible), and collect per-unit/public mangling maps.
# !caps: !jit
def xa_xao_pass1_units(units, uid, pub_rmap, uinfo_acc, outer_types, outer_mods):
    p1a = xa_xao_pass1a_units(units, uid, pub_rmap, None, outer_types, outer_mods)
    pub0 = head(p1a)
    uinfos0 = tail(p1a)
    idx = xa_xao_index_pass1a(uinfos0, pub0, None, None, None)
    need_uids = xa_xao_pass1b_needed_uids(uinfos0, pub0, nth(0, idx), nth(1, idx), None)
    pending0 = xa_xao_pass1b_pending_init(uinfos0, need_uids, None)
    uinfos1 = xa_xao_pass1b_fixpt(uinfos0, pub0, nth(0, idx), nth(1, idx), nth(2, idx), pending0, 0)
    fin = xa_xao_pass1b_finish(uinfos1, pub_rmap, None)
    return cons(head(fin), xa_append_fast(reverse(uinfo_acc), tail(fin)))

# Collect deduplicated cross-unit helpers reachable from any unit's module-private `defmacro`s, expanding sibling
# exported macros (`emmap`) a private macro's helpers call while being defined.
def xa_xao_collect_priv_ext_helpers(uinfos, rmaps, hmap, tmap, emmap, seen, acc):
    if (uinfos is None):
        return acc
    else:
        ui = head(uinfos)
        uid = nth(0, ui)
        mod_exps = nth(1, ui)
        um = nth(2, ui)
        rhit = xa_avl_get(str(uid), rmaps)
        rmap = (None if (rhit is None) else tail(rhit))
        pmacs = xa_xao_collect_unit_priv_macs(um, uid, mod_exps, rmap, None)
        if (pmacs is None):
            return xa_xao_collect_priv_ext_helpers(tail(uinfos), rmaps, hmap, tmap, emmap, seen, acc)
        else:
            mmap = xa_xao_merge_avl(xa_xao_index_mac_map(pmacs, None), emmap)
            todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, None)
            h0 = head(xa_xao_reach_all_ext(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None, None, rmap))
            sib_h = xa_xao_filter_other_uid(h0, uid, None)
            dd = xa_xao_dedup_tagged_helpers(sib_h, seen, None)
            return xa_xao_collect_priv_ext_helpers(tail(uinfos), rmaps, hmap, tmap, emmap, head(dd), xa_append_fast(acc, tail(dd)))

# Collect non-local evaluated references of module-private `defmacro`s (and their local pure helpers and reached
# local macros) in one unit, plus whether full-prelude extraction is required; returns `(cons ext-refs need-full)`.
def xa_xao_priv_mac_ext_refs(u0, types_avl):
    um0 = xa_expand_modules_with_mods_opt(u0, types_avl, None, True)
    mod_exps = xa_xao_unit_mod_exports(u0, None)
    hr = xa_xao_index_unit_helpers(um0, 0, None, None, None, None, None)
    hmap = nth(0, hr)
    tmap = nth(1, hr)
    pmacs = xa_xao_collect_unit_priv_macs(um0, 0, mod_exps, None, None)
    if (pmacs is None):
        return cons(None, None)
    else:
        mmap = xa_xao_index_mac_map(pmacs, None)
        todo = xa_xao_seed_mac_syms(pmacs, hmap, tmap, None)
        rr = xa_xao_reach_all_ext(todo, hmap, tmap, mmap, cons(None, None), cons(None, None), None, None, None, None)
        helpers = head(rr)
        ext0 = xa_xao_collect_mac_type_ext_refs(pmacs, hmap, tmap, tail(rr))
        ext_refs = xa_xao_collect_helpers_ext_refs(helpers, hmap, tmap, mmap, ext0)
        need_full = (
            True
            if (not (xa_xao_macgen_set(pmacs, None) is None))
            else (xa_xao_unit_has_unqual_import_stk([u0]) if (not (ext_refs is None)) else None)
        )
        return cons(ext_refs, need_full)

# Tail-recursively test whether a unit contains any unqualified `(import M)` (without `:as` alias).
def xa_xao_unit_has_unqual_import_stk(stk):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_xao_unit_has_unqual_import_stk(tail(stk))
    else:
        f = head(head(stk))
        rest = tail(head(stk))
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "import")):
            if al_truthy(xa_xao_imp_has_as_p(tail(tail(f)))):
                return xa_xao_unit_has_unqual_import_stk(cons(rest, tail(stk)))
            else:
                return True
        elif (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f))):
            return xa_xao_unit_has_unqual_import_stk(cons(tail(tail(f)), cons(rest, tail(stk))))
        else:
            return xa_xao_unit_has_unqual_import_stk(cons(rest, tail(stk)))

# True when an `(import M ...)` option list carries `:as`.
def xa_xao_imp_has_as_p(opts):
    if (pairp(opts) is None):
        return None
    elif (symbolp(head(opts)) and al_equal(string_downcase(str(head(opts))), ":as")):
        return True
    else:
        return xa_xao_imp_has_as_p(tail(opts))

# Pass 2 of XAO macro-prelude extraction: index all unit helpers and collect all alpha-renamed exported macros.
def xa_xao_pass2_units(uinfos, pub_rmap, mset, macs_acc, hmap, tmap, raw_pair, rmaps_acc):
    if (uinfos is None):
        return [reverse(macs_acc), hmap, tmap, raw_pair, rmaps_acc]
    else:
        ui = head(uinfos)
        uid = nth(0, ui)
        mod_exps = nth(1, ui)
        um = nth(2, ui)
        priv_rmap = nth(3, ui)
        rmap = xa_xao_merge_avl(priv_rmap, pub_rmap)
        hr = xa_xao_index_unit_helpers(um, uid, rmap, hmap, tmap, head(raw_pair), tail(raw_pair))
        mr = xa_xao_collect_unit_macs(um, uid, mod_exps, rmap, mset, macs_acc)
        return xa_xao_pass2_units(tail(uinfos), pub_rmap, head(mr), tail(mr), nth(0, hr), nth(1, hr), nth(2, hr), xa_avl_put(str(uid), rmap, rmaps_acc))

# Index tagged `(uid . defmacro)` entries by lowercase macro name into an AVL map.
def xa_xao_index_mac_map(tmacs, acc):
    if (tmacs is None):
        return acc
    else:
        mf = tail(head(tmacs))
        mnm = string_downcase(str(nth(1, mf)))
        return xa_xao_index_mac_map(tail(tmacs), xa_avl_put(mnm, mf, acc))

# Linear membership test checking whether `target` occurs in a list of lowercase symbol strings.
def xa_xao_sym_in_list_p(target: str, xs: XaCompStrList) -> bool:
    if (xs is None):
        return None
    elif al_equal(head(xs), target):
        return True
    else:
        return xa_xao_sym_in_list_p(target, tail(xs))

# Filter symbols down to ADT constructors registered in the unit-tagged helper map.
def xa_xao_filter_tagged_data_syms(syms, hmap, acc):
    if (syms is None):
        return acc
    else:
        nm = head(syms)
        hit = xa_avl_get(nm, hmap)
        if ((not (hit is None)) and
            pairp(tail(hit)) and
            pairp(tail(tail(hit))) and
            symbolp(head(tail(tail(hit)))) and
            al_equal(string_downcase(str(head(tail(tail(hit))))), "data")):
            return xa_xao_filter_tagged_data_syms(tail(syms), hmap, cons(cons(None, nm), acc))
        else:
            return xa_xao_filter_tagged_data_syms(tail(syms), hmap, acc)

# Gather initial helper and type-alias dependency symbols from all exported macros (pulling all symbols if a macro generates `defmacro`).
def xa_xao_seed_mac_syms(tmacs, hmap, tmap, acc):
    if (tmacs is None):
        return acc
    else:
        mf = tail(head(tmacs))
        body = tail(tail(tail(mf)))
        mlex = xa_umac_bind_ps_avl(nth(2, mf), None)
        bsyms = xa_umac_scan_eval_syms(xa_umac_push_lex_list(body, mlex, None), None)
        all_s = xa_umac_all_syms_loop([body], None)
        acc0 = xa_umac_tag_val_syms(bsyms, acc)
        acc1 = xa_xao_filter_tagged_data_syms(all_s, hmap, acc0)
        acc1b = xa_umac_filter_type_syms(all_s, tmap, acc1)
        acc2 = (
            xa_umac_tag_val_syms(all_s, acc1b)
            if al_truthy(xa_xao_sym_in_list_p("defmacro", all_s))
            else acc1b
        )
        return xa_xao_seed_mac_syms(tail(tmacs), hmap, tmap, acc2)

# Collect type, refinement, and ADT-constructor dependencies for a unit-tagged helper form.
def xa_xao_tagged_extra_syms(hf, hmap):
    hhd = string_downcase(str(head(hf)))
    if (al_equal(hhd, "struct") or al_equal(hhd, "defstruct")):
        return xa_umac_struct_field_type_syms(tail(tail(hf)), None)
    elif al_equal(hhd, "data"):
        return xa_umac_data_var_type_syms(tail(tail(hf)), None)
    elif al_equal(hhd, "type"):
        return xa_umac_tag_type_syms(xa_umac_all_syms_loop([nth(2, hf)], None), None)
    elif (al_equal(hhd, "def") or
        al_equal(hhd, "defun") or
        al_equal(hhd, "def-") or
        al_equal(hhd, "defun-local")):
        sig = xa_split_defun_sig(tail(tail(tail(hf))))
        hlex = xa_umac_bind_ps_avl(nth(2, hf), None)
        ts1 = xa_umac_param_type_syms(nth(2, hf), None)
        ts2 = (xa_umac_ret_type_syms(nth(1, sig), ts1) if al_truthy(head(sig)) else ts1)
        rstk0 = xa_umac_param_ref_evals(nth(2, hf), hlex, None)
        rstk = (xa_umac_ret_ref_evals(nth(1, sig), hlex, rstk0) if al_truthy(head(sig)) else rstk0)
        rsyms = xa_umac_tag_val_syms(xa_umac_scan_eval_syms(rstk, None), ts2)
        hbody = nth(4, sig)
        return xa_xao_filter_tagged_data_syms(xa_umac_all_syms_loop([hbody], None), hmap, rsyms)
    else:
        return None

# Record an unresolved type reference into `ext` unless it is a builtin type name.
# local
def xa_xao_ext_put_type(nm, ext):
    if al_truthy(xa_str_in(
        nm,
        "i64",
        "f64",
        "bool",
        "str",
        "sym",
        "any",
        "vec",
        "list",
        "map",
        "pair",
        "pvec",
        "slice",
        "fn"
    )):
        return ext
    else:
        return xa_avl_put(nm, True, ext)

# Record an unresolved value reference into `ext` unless it is a non-overridable special form.
# local
def xa_xao_ext_put_val(nm, ext):
    if al_truthy(xa_xao_special_form_p(nm)):
        return ext
    else:
        return xa_avl_put(nm, True, ext)

# Tag macro body symbols as value requirements, resolving unmangled quoted names through `rmap` into `hmap` keys.
# local
def xa_xao_tag_mac_syms(syms, mmap, rmap, acc):
    if (syms is None):
        return acc
    else:
        nm = head(syms)
        rhit = (None if (rmap is None) else xa_avl_get(nm, rmap))
        if (rhit is None):
            return xa_xao_tag_mac_syms(tail(syms), mmap, rmap, cons(cons(None, nm), acc))
        elif (xa_avl_get(nm, mmap) is None):
            return xa_xao_tag_mac_syms(tail(syms), mmap, rmap, cons(cons(None, string_downcase(str(tail(rhit)))), acc))
        else:
            return xa_xao_tag_mac_syms(tail(syms), mmap, rmap, cons(cons(None, string_downcase(str(tail(rhit)))), cons(cons(None, nm), acc)))

# Transitive reachability closure collecting reached helpers/types and all unresolved external refs (including symbols
# surfaced when expanding macros in `mmap`, resolved through `rmap`), returning `(cons helpers ext-avl)`.
def xa_xao_reach_all_ext(todo, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap):
    if (todo is None):
        return cons(reverse(facc), ext)
    else:
        it = head(todo)
        is_treq = head(it)
        nm = tail(it)
        rem = tail(todo)
        if al_truthy(is_treq):
            tvis = head(tseen)
            temit = tail(tseen)
            if (not (xa_avl_get(nm, tvis) is None)):
                return xa_xao_reach_all_ext(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap)
            else:
                hit = xa_avl_get(nm, tmap)
                if (hit is None):
                    return xa_xao_reach_all_ext(rem, hmap, tmap, mmap, vseen, cons(xa_avl_put(nm, True, tvis), temit), mseen, facc, xa_xao_ext_put_type(nm, ext), rmap)
                else:
                    tagf = tail(hit)
                    uid = head(tagf)
                    hf = tail(tagf)
                    hnm0 = string_downcase(str((head(nth(1, hf)) if pairp(nth(1, hf)) else nth(1, hf))))
                    tkey = (str(uid) + (":" + hnm0))
                    already = al_bool((not (xa_avl_get(tkey, temit) is None)))
                    tseen1 = cons(xa_avl_put(nm, True, tvis), xa_avl_put(tkey, True, temit))
                    facc1 = (facc if al_truthy(already) else cons(tagf, facc))
                    hsyms = (None if al_truthy(already) else xa_xao_tagged_extra_syms(hf, hmap))
                    return xa_xao_reach_all_ext(xa_rev_prepend(hsyms, rem), hmap, tmap, mmap, vseen, tseen1, mseen, facc1, ext, rmap)
        else:
            vvis = head(vseen)
            vemit = tail(vseen)
            if (not (xa_avl_get(nm, vvis) is None)):
                return xa_xao_reach_all_ext(rem, hmap, tmap, mmap, vseen, tseen, mseen, facc, ext, rmap)
            else:
                mhit = xa_avl_get(nm, mmap)
                if ((not (mhit is None)) and (xa_avl_get(nm, mseen) is None)):
                    mf = tail(mhit)
                    msyms = xa_xao_tag_mac_syms(xa_umac_all_syms_loop([tail(tail(tail(mf)))], None), mmap, rmap, None)
                    dhit = xa_avl_get(nm, hmap)
                    is_data = (
                        al_bool((not (dhit is None))) and
                        (
                            pairp(tail(dhit)) and
                            (
                                pairp(tail(tail(dhit))) and
                                (
                                    symbolp(head(tail(tail(dhit)))) and
                                    al_equal(string_downcase(str(head(tail(tail(dhit))))), "data")
                                )
                            )
                        )
                    )
                    todo1 = xa_rev_prepend(msyms, rem)
                    return xa_xao_reach_all_ext((cons(it, todo1) if al_truthy(is_data) else todo1), hmap, tmap, mmap, (vseen if al_truthy(is_data) else cons(xa_avl_put(nm, True, vvis), vemit)), tseen, xa_avl_put(nm, True, mseen), facc, ext, rmap)
                else:
                    hit = xa_avl_get(nm, hmap)
                    if (hit is None):
                        return xa_xao_reach_all_ext(rem, hmap, tmap, mmap, cons(xa_avl_put(nm, True, vvis), vemit), tseen, mseen, facc, xa_xao_ext_put_val(nm, ext), rmap)
                    else:
                        tagf = tail(hit)
                        uid = head(tagf)
                        hf = tail(tagf)
                        hhd = string_downcase(str(head(hf)))
                        is_type = (
                            al_equal(hhd, "struct") or
                            (al_equal(hhd, "defstruct") or (al_equal(hhd, "data") or al_equal(hhd, "type")))
                        )
                        hnm0 = string_downcase(str((head(nth(1, hf)) if pairp(nth(1, hf)) else nth(1, hf))))
                        fkey = (str(uid) + (":" + hnm0))
                        if al_truthy(is_type):
                            tvis = head(tseen)
                            temit = tail(tseen)
                            already = al_bool((not (xa_avl_get(fkey, temit) is None)))
                            vseen1 = cons(xa_avl_put(nm, True, vvis), vemit)
                            tseen1 = cons(tvis, xa_avl_put(fkey, True, temit))
                            facc1 = (facc if al_truthy(already) else cons(tagf, facc))
                            hsyms = (None if al_truthy(already) else xa_xao_tagged_extra_syms(hf, hmap))
                            return xa_xao_reach_all_ext(xa_rev_prepend(hsyms, rem), hmap, tmap, mmap, vseen1, tseen1, mseen, facc1, ext, rmap)
                        else:
                            already = al_bool((not (xa_avl_get(fkey, vemit) is None)))
                            vseen1 = cons(xa_avl_put(nm, True, vvis), xa_avl_put(fkey, True, vemit))
                            facc1 = (facc if al_truthy(already) else cons(tagf, facc))
                            is_def = (
                                al_equal(hhd, "def") or
                                (al_equal(hhd, "defun") or (al_equal(hhd, "def-") or al_equal(hhd, "defun-local")))
                            )
                            hbody = (
                                nth(4, xa_split_defun_sig(tail(tail(tail(hf)))))
                                if (al_truthy(is_def) and (already is None))
                                else None
                            )
                            hlex = (xa_umac_bind_ps_avl(nth(2, hf), None) if (al_truthy(is_def) and (already is None)) else None)
                            hsyms0 = (
                                None
                                if al_truthy(already)
                                else xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, None), None), None)
                            )
                            hsyms = (None if al_truthy(already) else xa_rev_prepend(xa_xao_tagged_extra_syms(hf, hmap), hsyms0))
                            return xa_xao_reach_all_ext(xa_rev_prepend(hsyms, rem), hmap, tmap, mmap, vseen1, tseen, mseen, facc1, ext, rmap)

# Transitive reachability closure across all XAO units collecting every helper and type needed by exported macros.
def xa_xao_reach_all(todo, hmap, tmap, mmap, vseen, tseen, mseen, facc):
    return head(xa_xao_reach_all_ext(todo, hmap, tmap, mmap, vseen, tseen, mseen, facc, None, None))

# Identify macro-generating macros (macros whose bodies mention `defmacro`) requiring pre-harvesting across units.
def xa_xao_macgen_set(tmacs, acc):
    if (tmacs is None):
        return acc
    else:
        mf = tail(head(tmacs))
        mnm = string_downcase(str(nth(1, mf)))
        all_s = xa_umac_all_syms_loop([tail(tail(tail(mf)))], None)
        if al_truthy(xa_xao_sym_in_list_p("defmacro", all_s)):
            return xa_xao_macgen_set(tail(tmacs), xa_avl_put(mnm, True, acc))
        else:
            return xa_xao_macgen_set(tail(tmacs), acc)

# Find top-level calls to macro-generating macros in a unit so their generated `defmacro`s can be harvested.
def xa_xao_pick_top_calls(forms, mgset, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (not (xa_avl_get(string_downcase(str(head(f))), mgset) is None))):
            return xa_xao_pick_top_calls(tail(forms), mgset, cons(f, acc))
        else:
            return xa_xao_pick_top_calls(tail(forms), mgset, acc)

# Strip leading unit-id tags from `(uid . form)` pairs.
def xa_xao_strip_tags(tforms, acc):
    if (tforms is None):
        return reverse(acc)
    else:
        return xa_xao_strip_tags(tail(tforms), cons(tail(head(tforms)), acc))

# Validate and collect exported `defmacro` forms produced by expanding macro-generating calls in a unit.
def xa_xao_pick_gen_macs(forms, uid, mod_exps, rmap, mset, acc):
    if (forms is None):
        return cons(mset, acc)
    else:
        f = head(forms)
        if al_truthy(xa_umac_form_is_defmacro_p(f)):
            if ((xa_proper_list_p(f) is None) or (xa_list_len(f) < 4) or (symbolp(nth(1, f)) is None)):
                raise RuntimeError("Malformed defmacro: expected (defmacro name (params...) body...)")
            else:
                mnm = string_downcase(str(nth(1, f)))
                body = tail(tail(tail(f)))
                if al_truthy(xa_umac_reserved_p(mnm)):
                    raise RuntimeError(("Cannot define defmacro with reserved name: " + mnm))
                elif (not (xa_avl_get(mnm, mset) is None)):
                    raise RuntimeError(("Duplicate defmacro: " + mnm))
                elif (pairp(tail(body)) and al_truthy(xa_umac_cap_spec_p(head(body)))):
                    raise RuntimeError(("defmacro must be pure; capability annotations are not allowed on " + mnm))
                else:
                    _pchk = xa_umac_parse_params_loop(nth(2, f), None, None, mnm)
                    if al_truthy(xa_xao_mac_exported_p(f, mod_exps)):
                        nf = xa_xao_arw_mac_form(f, rmap)
                        return xa_xao_pick_gen_macs(tail(forms), uid, mod_exps, rmap, xa_avl_put(mnm, True, mset), cons(cons(uid, nf), acc))
                    else:
                        return xa_xao_pick_gen_macs(tail(forms), uid, mod_exps, rmap, mset, acc)
        else:
            return xa_xao_pick_gen_macs(tail(forms), uid, mod_exps, rmap, mset, acc)

# Expand top-level macro-generating calls across all XAO units to harvest dynamically generated cross-unit `defmacro`s.
# !caps: !jit
def xa_xao_harvest_macgen_units(uinfos, mgset, base_forms, base_mset, rmaps, mset, acc):
    if (uinfos is None):
        return acc
    else:
        ui = head(uinfos)
        uid = nth(0, ui)
        mod_exps = nth(1, ui)
        uforms = nth(2, ui)
        calls = xa_xao_pick_top_calls(uforms, mgset, None)
        if (calls is None):
            return xa_xao_harvest_macgen_units(tail(uinfos), mgset, base_forms, base_mset, rmaps, mset, acc)
        else:
            start_id = (xa_umac_max_mg_loop([base_forms, calls], 0) + 1)
            combined = xa_append_fast(base_forms, cons([sym("__xa_xao_unit_sep__")], calls))
            res = xa_xao_run_base_waves(combined, base_mset, start_id, 0, True, xa_umac_total_fuel())
            if (head(res) is None):
                raise RuntimeError(("Macro expansion error: " + tail(res)))
            else:
                out = xa_xao_after_sep(tail(res))
                rhit = xa_avl_get(str(uid), rmaps)
                urmap = (None if (rhit is None) else tail(rhit))
                pk = xa_xao_pick_gen_macs(out, uid, mod_exps, urmap, mset, acc)
                return xa_xao_harvest_macgen_units(tail(uinfos), mgset, base_forms, base_mset, rmaps, head(pk), tail(pk))

# Strip type/refinement wrappers from a parameter list to build forwarding alias definitions.
def xa_xao_param_names_only(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_xao_param_names_only(tail(ps), cons((head(p) if pairp(p) else p), acc))

# Argument list a forwarding alias passes on: the bound parameter names only. The `&rest` marker names no
# value, so it is dropped here while the alias keeps it in its own parameter list, and the rest parameter
# (`&rest (xs (list T))` -> `xs`) forwards as the one positional slot that holds its list.
def xa_xao_param_args_only(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    elif al_truthy(xa_xif_rest_marker_p(head(ps))):
        return xa_xao_param_args_only(tail(ps), acc)
    else:
        p = head(ps)
        return xa_xao_param_args_only(tail(ps), cons((head(p) if pairp(p) else p), acc))

# Body a forwarding alias calls its target with. A variadic alias forwards through `apply` so the rest
# list it received is spread back into the target's rest slot; a plain call would hand that list on as
# one more extra argument and the variadic lowering would pack it a second time.
def xa_xao_alias_call(msym, ps, pargs):
    if (xa_rest_marker_idx(ps, 0) < 0):
        return cons(msym, pargs)
    else:
        return cons(sym("apply"), cons(msym, pargs))

# Generate `xao-pre-alias` forwarding stubs for public helpers referenced by macro-generating macros.
def xa_xao_collect_mg_pub_syms(syms, pub_raw, seen, extra_todo, aliases):
    if (syms is None):
        return [seen, extra_todo, aliases]
    else:
        nm = head(syms)
        if (not (xa_avl_get(nm, seen) is None)):
            return xa_xao_collect_mg_pub_syms(tail(syms), pub_raw, seen, extra_todo, aliases)
        else:
            hit = xa_avl_get(nm, pub_raw)
            if (hit is None):
                return xa_xao_collect_mg_pub_syms(tail(syms), pub_raw, seen, extra_todo, aliases)
            else:
                info = tail(hit)
                huid = nth(0, info)
                onm = nth(1, info)
                ps = xa_xao_param_names_only(nth(2, info), None)
                pargs = xa_xao_param_args_only(nth(2, info), None)
                msym = nth(3, info)
                fdef = [sym("def"), string_to_symbol(onm), ps, xa_xao_alias_call(msym, ps, pargs)]
                aitem = [sym("xao-pre-alias"), huid, onm, fdef]
                return xa_xao_collect_mg_pub_syms(tail(syms), pub_raw, xa_avl_put(nm, True, seen), cons(cons(None, string_downcase(str(msym))), extra_todo), cons(aitem, aliases))

# Collect public helper forwarding aliases across all macro-generating macros.
def xa_xao_collect_mg_pub(tmacs, mgset, pub_raw, seen, extra_todo, aliases):
    if (tmacs is None):
        return [seen, extra_todo, aliases]
    else:
        tm = head(tmacs)
        mf = tail(tm)
        mnm = string_downcase(str(nth(1, mf)))
        if (xa_avl_get(mnm, mgset) is None):
            return xa_xao_collect_mg_pub(tail(tmacs), mgset, pub_raw, seen, extra_todo, aliases)
        else:
            all_s = xa_umac_all_syms_loop([tail(tail(tail(mf)))], None)
            r = xa_xao_collect_mg_pub_syms(all_s, pub_raw, seen, extra_todo, aliases)
            return xa_xao_collect_mg_pub(tail(tmacs), mgset, pub_raw, nth(0, r), nth(1, r), nth(2, r))

# Generate `xao-pre-alias` forwarding stubs for unambiguous unit-private helpers referenced by macro-generating macros.
def xa_xao_collect_mg_priv_syms(syms, muid, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases):
    if (syms is None):
        return [seen, priv_owners, extra_todo, aliases]
    else:
        nm = head(syms)
        phit = xa_avl_get((str(muid) + (":" + nm)), priv_raw)
        if ((phit is None) or (not (xa_avl_get(nm, pub_raw) is None))):
            return xa_xao_collect_mg_priv_syms(tail(syms), muid, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases)
        else:
            info = tail(phit)
            huid = nth(0, info)
            ohit = xa_avl_get(nm, priv_owners)
            if ((not (ohit is None)) and (not al_equal(tail(ohit), huid))):
                raise RuntimeError(("Ambiguous cross-unit private macro-generator helper: " + nm))
            elif (not (xa_avl_get(nm, seen) is None)):
                return xa_xao_collect_mg_priv_syms(tail(syms), muid, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases)
            else:
                onm = nth(1, info)
                ps = xa_xao_param_names_only(nth(2, info), None)
                pargs = xa_xao_param_args_only(nth(2, info), None)
                msym = nth(3, info)
                fdef = [sym("def"), string_to_symbol(onm), ps, xa_xao_alias_call(msym, ps, pargs)]
                aitem = [sym("xao-pre-alias"), huid, onm, fdef]
                return xa_xao_collect_mg_priv_syms(tail(syms), muid, priv_raw, pub_raw, xa_avl_put(nm, True, seen), xa_avl_put(nm, huid, priv_owners), cons(cons(None, string_downcase(str(msym))), extra_todo), cons(aitem, aliases))

# Collect private helper forwarding aliases across all macro-generating macros.
def xa_xao_collect_mg_priv(tmacs, mgset, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases):
    if (tmacs is None):
        return cons(extra_todo, reverse(aliases))
    else:
        tm = head(tmacs)
        muid = head(tm)
        mf = tail(tm)
        mnm = string_downcase(str(nth(1, mf)))
        if (xa_avl_get(mnm, mgset) is None):
            return xa_xao_collect_mg_priv(tail(tmacs), mgset, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases)
        else:
            all_s = xa_umac_all_syms_loop([tail(tail(tail(mf)))], None)
            r = xa_xao_collect_mg_priv_syms(all_s, muid, priv_raw, pub_raw, seen, priv_owners, extra_todo, aliases)
            return xa_xao_collect_mg_priv(tail(tmacs), mgset, priv_raw, pub_raw, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Collect both public and private forwarding aliases needed by macro-generating macros.
def xa_xao_collect_mg_aliases(tmacs, mgset, priv_raw, pub_raw):
    pr = xa_xao_collect_mg_pub(tmacs, mgset, pub_raw, None, None, None)
    return xa_xao_collect_mg_priv(tmacs, mgset, priv_raw, pub_raw, nth(0, pr), None, nth(1, pr), nth(2, pr))

# Wrap unit-tagged prelude forms as `(xao-pre-item uid form)` records for per-unit filtering.
def xa_xao_wrap_pre_items(tforms, acc):
    if (tforms is None):
        return reverse(acc)
    else:
        it = head(tforms)
        return xa_xao_wrap_pre_items(tail(tforms), cons([sym("xao-pre-item"), head(it), tail(it)], acc))

# Build an AVL set of lowercase macro names from unit-tagged macro records.
def xa_xao_mac_names_set(tmacs, acc):
    if (tmacs is None):
        return acc
    else:
        mnm = string_downcase(str(nth(1, tail(head(tmacs)))))
        return xa_xao_mac_names_set(tail(tmacs), xa_avl_put(mnm, True, acc))

# Recover the original unmangled function name from a `__xam_p<uid>_<name>` prelude helper symbol.
def xa_xao_mangled_orig_name(s):
    low = string_downcase(s)
    n = al_len(low)
    if al_truthy(xa_umac_xam_pre_p(low)):
        us = string_find(low, "_", 7)
        if ((us > 7) and ((us + 1) < n)):
            return al_sub(low, (us + 1), n)
        else:
            return None
    else:
        return None

# Build `xao-pre-alias` stubs so unmangled public helper names remain callable in macro-expanded code across units.
def xa_xao_collect_pub_aliases(helpers, pub_raw, seen, acc):
    if (helpers is None):
        return cons(seen, reverse(acc))
    else:
        it = head(helpers)
        hf = tail(it)
        if al_truthy(xa_xao_is_mangled_helper_p(hf)):
            onm = xa_xao_mangled_orig_name(str(xa_def_hdr_name(nth(1, hf))))
            if ((onm is None) or (not (xa_avl_get(onm, seen) is None))):
                return xa_xao_collect_pub_aliases(tail(helpers), pub_raw, seen, acc)
            else:
                hit = xa_avl_get(onm, pub_raw)
                if ((hit is None) or (not al_equal(nth(0, tail(hit)), head(it)))):
                    return xa_xao_collect_pub_aliases(tail(helpers), pub_raw, seen, acc)
                else:
                    info = tail(hit)
                    huid = nth(0, info)
                    ps = xa_xao_param_names_only(nth(2, info), None)
                    pargs = xa_xao_param_args_only(nth(2, info), None)
                    msym = nth(3, info)
                    fdef = [sym("def"), string_to_symbol(onm), ps, xa_xao_alias_call(msym, ps, pargs)]
                    aitem = [sym("xao-pre-alias"), huid, onm, fdef]
                    return xa_xao_collect_pub_aliases(tail(helpers), pub_raw, xa_avl_put(onm, True, seen), cons(aitem, acc))
        else:
            return xa_xao_collect_pub_aliases(tail(helpers), pub_raw, seen, acc)

# Encode the outer namespace as plain reader data: module flattening needs names/arities, not an AVL object.
def xa_xao_pre_type_entries(keys, types, acc):
    if (keys is None):
        return reverse(acc)
    else:
        key = head(keys)
        return xa_xao_pre_type_entries(tail(keys), types, cons([key, tail(xa_avl_get(key, types))], acc))

# Include the outer type and module headers in the prelude so consumers use the same struct field syntax and cross-unit imports as prelude extraction.
# !caps: !jit
def xa_xao_macro_prelude(units):
    outer_types = xa_xao_prescan_types(units, None)
    outer_mods = xa_xao_prescan_mods(units, None, None)
    items0 = xa_xao_macro_prelude_with_types(units, outer_types, outer_mods)
    items1 = (
        cons([sym("xao-pre-mods"), xa_xao_mod_metas_to_entries(outer_mods, None)], items0)
        if (al_truthy(items0) and al_truthy(outer_mods))
        else items0
    )
    if (al_truthy(items1) and al_truthy(outer_types)):
        return cons(
            [
                sym("xao-pre-types"),
                xa_xao_pre_type_entries(xa_avl_keys_stk([outer_types], None), outer_types, None)
            ],
            items1
        )
    else:
        return items1

# Build the shared cross-unit macro prelude (`xao-pre-item`/`xao-pre-alias` records) for incremental multi-file XAO builds,
# including cross-unit pure helpers called by module-private `defmacro`s.
# !caps: !jit
def xa_xao_macro_prelude_with_types(units, outer_types, outer_mods):
    p1 = xa_xao_pass1_units(units, 0, None, None, outer_types, outer_mods)
    pub_rmap = head(p1)
    uinfos = tail(p1)
    p2 = xa_xao_pass2_units(uinfos, pub_rmap, None, None, None, None, cons(None, None), None)
    tmacs0 = nth(0, p2)
    hmap = nth(1, p2)
    tmap = nth(2, p2)
    raw_pair = nth(3, p2)
    priv_raw = head(raw_pair)
    pub_raw = tail(raw_pair)
    rmaps = nth(4, p2)
    mmap0 = xa_xao_index_mac_map(tmacs0, None)
    priv_ext_h = xa_xao_collect_priv_ext_helpers(uinfos, rmaps, hmap, tmap, mmap0, None, None)
    if ((tmacs0 is None) and (priv_ext_h is None)):
        return None
    else:
        todo0 = xa_xao_seed_mac_syms(tmacs0, hmap, tmap, None)
        helpers0a = head(xa_xao_reach_all_ext(todo0, hmap, tmap, mmap0, cons(None, None), cons(None, None), None, None, None, pub_rmap))
        helpers0 = (
            helpers0a
            if (priv_ext_h is None)
            else tail(xa_xao_dedup_tagged_helpers(xa_append_fast(helpers0a, priv_ext_h), None, None))
        )
        mgset = xa_xao_macgen_set(tmacs0, None)
        if (mgset is None):
            pal = xa_xao_collect_pub_aliases(helpers0, pub_raw, None, None)
            items = xa_xao_wrap_pre_items(xa_append_fast(helpers0, tmacs0), None)
            return xa_append_fast(items, tail(pal))
        else:
            alr = xa_xao_collect_mg_aliases(tmacs0, mgset, priv_raw, pub_raw)
            al_todo = head(alr)
            mg_aliases = tail(alr)
            base_forms = xa_append_fast(xa_xao_strip_tags(helpers0, None), xa_xao_strip_tags(tmacs0, None))
            mset0 = xa_xao_mac_names_set(tmacs0, None)
            extra_tmacs = xa_xao_harvest_macgen_units(uinfos, mgset, base_forms, mset0, rmaps, mset0, None)
            tmacs1 = (tmacs0 if (extra_tmacs is None) else xa_append_fast(tmacs0, reverse(extra_tmacs)))
            mmap1 = xa_xao_index_mac_map(tmacs1, None)
            todo1 = xa_rev_prepend(al_todo, xa_xao_seed_mac_syms(tmacs1, hmap, tmap, None))
            helpers1a = head(xa_xao_reach_all_ext(todo1, hmap, tmap, mmap1, cons(None, None), cons(None, None), None, None, None, pub_rmap))
            helpers1 = (
                helpers1a
                if (priv_ext_h is None)
                else tail(xa_xao_dedup_tagged_helpers(xa_append_fast(helpers1a, priv_ext_h), None, None))
            )
            mg_seen = xa_xao_alias_names_set(mg_aliases, None)
            pal = xa_xao_collect_pub_aliases(helpers1, pub_raw, mg_seen, None)
            items = xa_xao_wrap_pre_items(xa_append_fast(helpers1, tmacs1), None)
            return xa_append_fast(items, xa_append_fast(mg_aliases, tail(pal)))

# Validate that every entry in `srcs` is a string and count the list length before parallel parsing.
def xa_xao_check_unit_srcs(srcs, n):
    if (srcs is None):
        return n
    elif (pairp(srcs) is None):
        raise RuntimeError("Malformed XAO unit source entry")
    elif (stringp(head(srcs)) is None):
        raise RuntimeError("Malformed XAO unit source entry")
    else:
        return xa_xao_check_unit_srcs(tail(srcs), al_wrap((n + 1)))

# Worker parsing one XAO unit source string, returning sentinel `'__xa_deep_unit` when AST nesting exceeds safe IPC depth 200.
def xa_xao_parse_unit_worker(s):
    parsed = xa_std_parse_lisp(s)
    if al_truthy(xa_ast_exceeds_depth_p(parsed, 200)):
        return sym("__xa_deep_unit")
    else:
        return parsed

# Reconstruct parsed unit list from worker results, sequentially re-parsing any unit flagged `'__xa_deep_unit` on the main thread.
def xa_xao_vec_to_list_rev(v, srcv, i, acc):
    if (i < 0):
        return acc
    else:
        it = al_at(v, i)
        val = (xa_std_parse_lisp(al_at(srcv, i)) if al_eq(it, sym("__xa_deep_unit")) else it)
        return xa_xao_vec_to_list_rev(v, srcv, al_wrap((i - 1)), cons(val, acc))

# Parse a list of unit source strings into S-expression lists for `xa-xao-macro-prelude-srcs`, using `pmap-vec` for >=4 units.
def xa_xao_parse_unit_srcs(srcs, acc):
    if ((acc is None) and pairp(srcs)):
        n = xa_xao_check_unit_srcs(srcs, 0)
        if (n >= 4):
            srcv = xa_air_list_to_vec(srcs)
            pv = pmap_vec(xa_xao_parse_unit_worker, srcv)
            return xa_xao_vec_to_list_rev(pv, srcv, al_wrap((al_len(pv) - 1)), None)
        else:
            return xa_xao_parse_unit_srcs_seq(srcs, None)
    else:
        return xa_xao_parse_unit_srcs_seq(srcs, acc)

# Sequential fallback parsing unit source strings into S-expression lists.
def xa_xao_parse_unit_srcs_seq(srcs, acc):
    if (srcs is None):
        return reverse(acc)
    elif (pairp(srcs) is None):
        raise RuntimeError("Malformed XAO unit source entry")
    else:
        s = head(srcs)
        if (stringp(s) is None):
            raise RuntimeError("Malformed XAO unit source entry")
        else:
            return xa_xao_parse_unit_srcs_seq(tail(srcs), cons(xa_std_parse_lisp(s), acc))

# Convenience entrypoint building the cross-unit XAO macro prelude directly from raw source strings.
# !caps: !jit
def xa_xao_macro_prelude_srcs(unit_srcs):
    return xa_xao_macro_prelude(xa_xao_parse_unit_srcs(unit_srcs, None))

# Build an AVL set of original function names covered by a list of `xao-pre-alias` items.
def xa_xao_alias_names_set(aliases, acc):
    if (aliases is None):
        return acc
    else:
        return xa_xao_alias_names_set(tail(aliases), xa_avl_put(nth(2, head(aliases)), True, acc))

# Slice a combined prelude+unit form list to return only the expanded forms following `__xa_xao_unit_sep__`.
def xa_xao_after_sep(forms):
    if (forms is None):
        raise RuntimeError("Internal error: XAO macro unit separator missing")
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "__xa_xao_unit_sep__")):
            return tail(forms)
        else:
            return xa_xao_after_sep(tail(forms))

# Collect all function, struct-op, and data-op names locally defined in a unit to avoid colliding with prelude aliases.
def xa_xao_unit_fn_names(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xa_proper_list_p(f)) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "def") or
                    al_equal(hn, "defun") or
                    al_equal(hn, "def-") or
                    al_equal(hn, "defun-local")) and
                (not (xa_def_hdr_name(nth(1, f)) is None))):
                return xa_xao_unit_fn_names(tail(forms), xa_avl_put(string_downcase(str(xa_def_hdr_name(nth(1, f)))), True, acc))
            elif ((al_equal(hn, "struct") or al_equal(hn, "defstruct")) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                sn = nth(0, hinfo)
                tpset = xa_str_list_to_avl(nth(2, hinfo), None)
                fields = xa_mac_struct_fields_in_with(f, None, tpset)
                __th_1 = xa_avl_put(("make-" + sn), True, xa_avl_put((sn + "-p"), True, acc))
                __th_2 = xa_umac_add_struct_ops(sn, fields, True, __th_1)
                return xa_xao_unit_fn_names(tail(forms), __th_2)
            elif (al_equal(hn, "data") and
                (xa_list_len(f) >= 3) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Data error")
                tn = nth(0, hinfo)
                __th_1 = acc
                __th_2 = xa_avl_put((tn + "-p"), True, __th_1)
                __th_3 = xa_umac_add_data_ops(tail(tail(f)), True, __th_2)
                return xa_xao_unit_fn_names(tail(forms), __th_3)
            else:
                return xa_xao_unit_fn_names(tail(forms), acc)
        else:
            return xa_xao_unit_fn_names(tail(forms), acc)

# Check whether a form is a mangled `(def __xam_p<uid>_<name> ...)` prelude helper definition.
def xa_xao_is_mangled_helper_p(f):
    fn = (
        xa_def_hdr_name(nth(1, f))
        if (pairp(f) and
            symbolp(head(f)) and
            pairp(tail(f)) and
            al_equal(string_downcase(str(head(f))), "def"))
        else None
    )
    return (xa_umac_xam_pre_p(str(fn)) if (not (fn is None)) else None)

# Filter cross-unit prelude items for a specific unit, dropping its own non-mangled items and any shadowed aliases.
def xa_xao_extract_other_prelude(pitems, uid_str, ufn_names, acc):
    if (pitems is None):
        return reverse(acc)
    else:
        it = head(pitems)
        if (pairp(it) and al_truthy(xa_proper_list_p(it)) and symbolp(head(it))):
            tag = string_downcase(str(head(it)))
            if (al_equal(tag, "xao-pre-item") and al_equal(xa_list_len(it), 3)):
                form = nth(2, it)
                if (al_equal(str(nth(1, it)), uid_str) and (xa_xao_is_mangled_helper_p(form) is None)):
                    return xa_xao_extract_other_prelude(tail(pitems), uid_str, ufn_names, acc)
                else:
                    return xa_xao_extract_other_prelude(tail(pitems), uid_str, ufn_names, cons(form, acc))
            elif (al_equal(tag, "xao-pre-alias") and al_equal(xa_list_len(it), 4)):
                if (al_equal(str(nth(1, it)), uid_str) or
                    (not (xa_avl_get(string_downcase(str(nth(2, it))), ufn_names) is None))):
                    return xa_xao_extract_other_prelude(tail(pitems), uid_str, ufn_names, acc)
                else:
                    return xa_xao_extract_other_prelude(tail(pitems), uid_str, ufn_names, cons(nth(3, it), acc))
            else:
                raise RuntimeError("Malformed XAO macro prelude item")
        else:
            raise RuntimeError("Malformed XAO macro prelude item")

# Decode only well-formed (name arity) headers before the macro pass uses them for field disambiguation.
def xa_xao_read_pre_types(entries, acc):
    if (entries is None):
        return acc
    elif (not pairp(entries)):
        raise RuntimeError("Malformed XAO macro prelude type headers")
    else:
        e = head(entries)
        if (pairp(e) and
            stringp(head(e)) and
            pairp(tail(e)) and
            (tail(tail(e)) is None) and
            numberp(nth(1, e)) and
            al_truthy(xa_fixnum_fits(nth(1, e))) and
            (nth(1, e) >= 0)):
            return xa_xao_read_pre_types(tail(entries), xa_avl_put(string_downcase(head(e)), nth(1, e), acc))
        else:
            raise RuntimeError("Malformed XAO macro prelude type header")

# Decode validated `(mname exps typs nullaries macs)` entries from `xao-pre-mods` back into `__xa_mod_meta` records.
def xa_xao_read_pre_mods(entries, acc):
    if (entries is None):
        return reverse(acc)
    elif (not pairp(entries)):
        raise RuntimeError("Malformed XAO macro prelude module headers")
    else:
        m = cons(sym("__xa_mod_meta"), head(entries))
        if al_truthy(xa_mod_valid_meta_p(m)):
            return xa_xao_read_pre_mods(tail(entries), cons(m, acc))
        else:
            raise RuntimeError("Malformed XAO macro prelude module header")

# Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude, checking per-wave and
# post-wave trait collisions against all active macros and unqualified imports; returns `(forms mac-names imp-names)`.
# !caps: !jit
def xa_xao_expand_unit_core(unit_forms, prelude_items, unit_idx_str):
    uforms = xa_norm_vec_lits(unit_forms)
    prelude = xa_norm_vec_lits(prelude_items)
    _chk1 = xa_check_no_internal_syms_only(uforms)
    _chk2 = xa_check_no_internal_syms_only(prelude)
    has_types = (
        pairp(prelude) and
        (pairp(head(prelude)) and al_equal(head(head(prelude)), sym("xao-pre-types")))
    )
    _thdr = (
        raise_err("Malformed XAO macro prelude type headers")
        if (al_truthy(has_types) and
            (not (pairp(tail(head(prelude))) and (tail(tail(head(prelude))) is None))))
        else True
    )
    outer_types = (xa_xao_read_pre_types(nth(1, head(prelude)), None) if al_truthy(has_types) else None)
    pitems0 = (tail(prelude) if al_truthy(has_types) else prelude)
    has_mods = (
        pairp(pitems0) and
        (pairp(head(pitems0)) and al_equal(head(head(pitems0)), sym("xao-pre-mods")))
    )
    _mhdr = (
        raise_err("Malformed XAO macro prelude module headers")
        if (al_truthy(has_mods) and
            (not (pairp(tail(head(pitems0))) and (tail(tail(head(pitems0))) is None))))
        else True
    )
    outer_mods = (xa_xao_read_pre_mods(nth(1, head(pitems0)), None) if al_truthy(has_mods) else None)
    pitems = (tail(pitems0) if al_truthy(has_mods) else pitems0)
    _chk3 = xa_umac_chk_no_xam_pre_only(uforms)
    _chk3b = xa_umac_chk_no_xam_defs(uforms)
    _chk3p = xa_umac_chk_no_xam_in(pitems, True)
    _nchk = xa_mod_chk_nested_modimp(uforms)
    hasm = xa_mod_has_forms_p(uforms)
    other_mods = (
        xa_xao_other_mod_metas(uforms, outer_mods, None)
        if (al_truthy(hasm) and (not (outer_mods is None)))
        else None
    )
    seed_mods = (None if (other_mods is None) else xa_mod_ifm_mods(other_mods, None))
    mres = (
        xa_expand_modules_with_mods_ext(uforms, outer_types, seed_mods, None, None)
        if al_truthy(hasm)
        else cons(uforms, None)
    )
    umforms = head(mres)
    top_unqual = tail(mres)
    imp_names = (None if (top_unqual is None) else xa_avl_keys_stk([top_unqual], None))
    umchk = (xa_mod_enforce_privs(umforms) if al_truthy(hasm) else umforms)
    ufn_names = xa_xao_unit_fn_names(umchk, None)
    other_p = xa_xao_extract_other_prelude(pitems, unit_idx_str, ufn_names, None)
    pcol = xa_umac_collect_macros(other_p, None, None)
    pmset = head(pcol)
    if ((xa_umac_has_defmacro_p(uforms) is None) and
        (hasm is None) and
        (xa_umac_mentions_any(uforms, pmset) is None)):
        return [uforms, None, None, None, None]
    else:
        _clash0 = xa_umac_chk_fn_macro_clash(umforms, xa_umac_top_macro_names(umforms, None))
        start_id = (xa_umac_max_mg_loop([other_p, umforms], 0) + 1)
        combined = xa_append_fast(other_p, cons([sym("__xa_xao_unit_sep__")], umforms))
        res = xa_umac_run_pass_core(
            combined,
            start_id,
            0,
            True,
            None,
            xa_umac_total_fuel(),
            None,
            None,
            top_unqual
        )
        if (head(res) is None):
            raise RuntimeError(("Macro expansion error: " + tail(res)))
        else:
            uout0 = xa_xao_after_sep(nth(0, tail(res)))
            hset = nth(1, tail(res))
            seen_unit = nth(2, tail(res))
            mac_names = (None if (seen_unit is None) else xa_avl_keys_stk([seen_unit], None))
            uout1 = (xa_mod_enforce_privs(xa_mh_strip(uout0)) if al_truthy(hasm) else uout0)
            _chk4 = xa_check_no_internal_ops(uout1)
            return [
                xa_umac_prune_dead_helpers(uout1, hset),
                mac_names,
                imp_names,
                xa_umac_out_privmap(hasm, uout0),
                (head(xa_mod_unit_iface(uforms, other_mods)) if al_truthy(hasm) else None)
            ]

# Add `"@t:<sym>"` tags for every symbol in `syms` that is not a unit-local helper or type, constructors named like a
# special form, builtin type or local macro included, so slicing takes the full prelude whenever a sibling defines it.
# A unit-local `type` alias declares no constructor, so its name still records `"@c:<sym>"` for a sibling constructor.
def xa_xao_put_type_ext_syms(syms, hmap, tmap, acc):
    if (syms is None):
        return acc
    else:
        nm = head(syms)
        thit = xa_avl_get(nm, tmap)
        tag = (None if (not (xa_avl_get(nm, hmap) is None)) else (("@t:" + nm) if (thit is None) else (("@c:" + nm) if al_truthy(xa_xao_alias_hit_p(thit)) else None)))
        return xa_xao_put_type_ext_syms(tail(syms), hmap, tmap, (acc if (tag is None) else xa_avl_put(tag, True, acc)))

# True when a unit-local `tmap` hit is a `type` alias (no generated constructor or predicate that could clash at link).
def xa_xao_alias_hit_p(hit):
    return (
        pairp(hit) and
        (
            pairp(tail(hit)) and
            (
                pairp(tail(tail(hit))) and
                (
                    symbolp(head(tail(tail(hit)))) and
                    al_equal(string_downcase(str(head(tail(tail(hit))))), "type")
                )
            )
        )
    )

# Collect `"@t:<sym>"` tags over every symbol in exported macro bodies for cross-unit ADT/type fallback matching.
def xa_xao_collect_mac_type_ext_refs(tmacs, hmap, tmap, acc):
    if (tmacs is None):
        return acc
    else:
        all_s = xa_umac_all_syms_loop([tail(tail(tail(tail(head(tmacs)))))], None)
        return xa_xao_collect_mac_type_ext_refs(tail(tmacs), hmap, tmap, xa_xao_put_type_ext_syms(all_s, hmap, tmap, acc))

# Add `"@t:<ctor>"` and constructor-only `"@c:<ctor>"` tags for every ADT variant of a top-level `data` form.
def xa_xao_add_data_type_tags(vars, acc):
    if (vars is None):
        return acc
    else:
        v = head(vars)
        vn = string_downcase(str((head(v) if pairp(v) else v)))
        return xa_xao_add_data_type_tags(tail(vars), xa_avl_put(("@c:" + vn), True, xa_avl_put(("@t:" + vn), True, acc)))

# Expand all macros in one XAO compilation unit against the shared cross-unit macro prelude and prune dead helpers.
# !caps: !jit
def xa_xao_expand_unit(unit_forms, prelude_items, unit_idx_str):
    return nth(0, xa_xao_expand_unit_core(unit_forms, prelude_items, unit_idx_str))

# Concatenate a list or single AIR verification/lowering error into a semicolon-separated diagnostic string.
def xa_air_drv_join_errs(errs, acc):
    if (errs is None):
        return acc
    elif pairp(errs):
        hd = head(errs)
        s = (hd if stringp(hd) else str(hd))
        nxt = (s if al_equal(acc, "") else xa_cat3(acc, "; ", s))
        return xa_air_drv_join_errs(tail(errs), nxt)
    else:
        s = (errs if stringp(errs) else str(errs))
        if al_equal(acc, ""):
            return s
        else:
            return xa_cat3(acc, "; ", s)

# Pick a collision-free synthetic top-level init function name (`__air_top_init[_N]`) not present in `funs`.
def xa_air_pick_top_fn(funs, idx):
    cand = ("__air_top_init" if al_num_eq(idx, 0) else ("__air_top_init_" + str(idx)))
    if (xa_sb_get(cand, funs) is None):
        return cand
    else:
        return xa_air_pick_top_fn(funs, al_wrap((idx + 1)))

# Pick a collision-free XAO top-level init name (`pfx`, then `pfx_N`) absent from both the module's own `funs`
# and the external-label map, so a user def or import named like the synthetic `xa_top_<obj>` never aliases it.
def xa_air_pick_top_fn_pfx(funs, ext_map, pfx, idx):
    cand = (pfx if al_num_eq(idx, 0) else (pfx + ("_" + str(idx))))
    if ((xa_sb_get(cand, funs) is None) and ((ext_map is None) or (xa_sb_get(cand, ext_map) is None))):
        return cand
    else:
        return xa_air_pick_top_fn_pfx(funs, ext_map, pfx, al_wrap((idx + 1)))

# Build a map from function name to `(fn-label clo-label arity)` for AIR code generation.
def xa_air_build_fn_lbl_map_loop(names, cmod, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        fhit = xa_sb_get(fname, xa_cmod_xcmfuns(cmod))
        if (fhit is None):
            return xa_air_build_fn_lbl_map_loop(tail(names), cmod, acc)
        else:
            frec = tail(fhit)
            fid = head(frec)
            arity = nth(1, frec)
            flbl = xa_fn_lbl_of(fid, fname, cmod)
            clbl = xa_clo_lbl_of(fid, fname, cmod)
            return xa_air_build_fn_lbl_map_loop(tail(names), cmod, xa_sb_put(fname, [flbl, clbl, arity, fid], acc))

# Build the complete AIR function-label map, adding the synthetic top-level init function when top-level forms exist.
def xa_air_build_fn_lbl_map(cmod, top_fn):
    m0 = xa_air_build_fn_lbl_map_loop(xa_cmod_xcmfunord(cmod), cmod, {})
    if (xa_cmod_xcmtops(cmod) is None):
        return m0
    else:
        return xa_sb_put(top_fn, [("xfn_" + top_fn), ("xclo_" + top_fn), 0, None], m0)

# Gives every scanned definition missing from a function-label map (the Wave-T15 record guard predicates
# `__xa_recg_*` the scan synthesizes, the dual-entry workers) a global label, so a parallel fused chunk never
# mistakes one for a chunk-local lifted lambda that callers in other chunks cannot reach. An error scan is ignored.
def xa_air_add_scan_def_lbls(sr, lbl_map):
    if al_truthy(xa_air_err_p(sr)):
        return lbl_map
    else:
        return xa_air_add_def_lbls_loop(nth(1, tail(sr)), nth(0, tail(sr)), lbl_map)

# Worker of `xa-air-add-scan-def-lbls` over scanned `(name params ...)` definitions (signatures `sigs`): `xfn_<name>` /
# `xclo_<name>`, but a dual-entry worker of an owner with function id `f` gets the lambda pair `xfn_lam_<f>` /
# `xclo_lam_f<f>_<f>`, whose closure record (xa-air-emit-lam-clos-loop) gives backtraces and `-g` symbols the owner's
# name wherever the chunks place it.
def xa_air_add_def_lbls_loop(defs, sigs, m):
    if (defs is None):
        return m
    elif al_truthy(xa_sb_has_p(nth(0, head(defs)), m)):
        return xa_air_add_def_lbls_loop(tail(defs), sigs, m)
    else:
        n = nth(0, head(defs))
        o = (xa_air_lam_owner(n) if stringp(n) else None)
        oe = (
            xa_sb_get_val(o, m)
            if (stringp(o) and al_equal(xa_air_l_dual_target(xa_sb_get_val(o, sigs)), n))
            else None
        )
        f = (xa_air_l_nth_or_nil(oe, 3) if pairp(oe) else None)
        k = (str(f) if numberp(f) else None)
        return xa_air_add_def_lbls_loop(tail(defs), sigs, xa_sb_put(
            n,
            [
                (("xfn_" + n) if (k is None) else ("xfn_lam_" + k)),
                (("xclo_" + n) if (k is None) else xa_cat4("xclo_lam_f", k, "_", k)),
                xa_list_len(nth(1, head(defs))),
                None
            ],
            m
        ))

# Index AIR module data items by label into `(kind payload)` entries for backend data lowering.
def xa_air_build_data_map_loop(items, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        lbl = nth(0, it)
        kind = nth(1, it)
        payload = nth(2, it)
        return xa_air_build_data_map_loop(tail(items), xa_sb_put(lbl, [kind, payload], acc))

# Identify the six additional public stdlib result/lookup helpers retained when referenced in AIR builds.
def xa_air_extra_pub_std_p(nm):
    return (
        al_equal(nm, "map-get-or") or
        (
            al_equal(nm, "get-or") or
            (
                al_equal(nm, "vec-get-or") or
                (
                    al_equal(nm, "pvec-get-or") or
                    (al_equal(nm, "list-head-or") or al_equal(nm, "try-parse-lisp"))
                )
            )
        )
    )

# Identify embedded stdlib (`xa-std-*`, private `xa-pvec-*` locals or library entry points, or public stdlib)
# functions vs user-defined roots.
def xa_air_embedded_std_fn_p(nm, locals):
    n = al_len(nm)
    return (
        True
        if ((n >= 7) and al_equal(al_sub(nm, 0, 7), "xa-std-"))
        else al_or(
            (
                (xa_sb_get_val(nm, locals) if al_equal(al_sub(nm, 0, 8), "xa-pvec-") else None)
                if (n >= 8)
                else None
            ),
            lambda: al_or(
                xa_std_twin_name_p(nm),
                lambda: al_or(xa_pub_std_name_p(nm), lambda: xa_air_extra_pub_std_p(nm))
            )
        )
    )

# Collect non-stdlib user function names as reachability roots for AIR dead-function shaking.
def xa_air_collect_user_roots(names, locals, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        return xa_air_collect_user_roots(tail(names), locals, (acc if al_truthy(xa_air_embedded_std_fn_p(nm, locals)) else cons(nm, acc)))

# Set bit flags indicating which runtime-to-stdlib hooks (`parse-lisp`, `format-program`, `map-keys`, `eval`/`xa-jit-*`, `pvec`) a
# symbol needs; 64 marks a direct reference to an embedded stdlib function (`xa-std-*`), which needs the stdlib embedded.
def xa_air_hook_mask_sym(sn0, mask):
    sn = xa_bi_name(sn0)
    if al_equal(sn, "parse-lisp"):
        return (mask | 1)
    elif al_equal(sn, "format-program"):
        return (mask | 2)
    elif al_equal(sn, "map-keys"):
        return (mask | 4)
    elif (al_equal(sn, "eval") or ((al_len(sn) >= 7) and al_equal(al_sub(sn, 0, 7), "xa-jit-"))):
        return (mask | 16)
    elif (al_equal(sn, "try-parse-lisp") or al_equal(sn, "xa-std-parse-lisp-try")):
        return (mask | 33)
    elif al_truthy(xa_std_twin_name_p(sn)):
        return (mask | 32)
    elif (al_truthy(xa_pub_std_name_p(sn)) or
        al_truthy(xa_air_extra_pub_std_p(sn)) or
        al_equal(sn, "unquote-splicing")):
        return (mask | 32)
    elif ((al_len(sn) >= 7) and al_equal(al_sub(sn, 0, 7), "xa-std-")):
        return (mask | 64)
    else:
        return mask

# Walk expanded forms (including raw `#(...)` vector literals) until all requested hooks are found, caching each symbol's name-only bits in `memo`.
def xa_air_hook_mask_walk(x, stk, mask, want, memo):
    if al_num_eq((mask & want), want):
        return mask
    elif pairp(x):
        return xa_air_hook_mask_walk(head(x), cons(tail(x), stk), mask, want, memo)
    elif vecp(x):
        return xa_air_hook_mask_walk(xa_qq_vec_to_list(x, (al_len(x) - 1), None), stk, mask, want, memo)
    else:
        hit = (memo.get(x) if (symbolp(x) and (not (x is None))) else 0)
        bits = (xa_air_hook_mask_sym(str(x), 0) if (hit is None) else hit)
        if (stk is None):
            return (mask | bits)
        else:
            return xa_air_hook_mask_walk(head(stk), tail(stk), (mask | bits), want, (map_put(memo, x, bits) if (hit is None) else memo))

# Scan just the hooks this backend can use; explicit stdlib definitions make the scan unnecessary.
def xa_air_needed_hook_mask(forms, no_std_hooks_p, has_user_std):
    if al_truthy(has_user_std):
        return 0
    else:
        return xa_air_hook_mask_walk(forms, None, 0, (96 if al_truthy(no_std_hooks_p) else 117), {})

# Walks forms (including raw `#(...)` vectors before normalization) for a reference to `apply`, the only head
# whose variadic lowering can emit a runtime proper-list guard; quasiquoted vector templates evaluate unquoted
# elements, so raw vectors are searched too.
def xa_air_has_apply_loop(stk):
    if (stk is None):
        return None
    else:
        e = head(stk)
        rem = tail(stk)
        if al_eq(e, sym("apply")):
            return True
        elif pairp(e):
            return xa_air_has_apply_loop(cons(head(e), cons(tail(e), rem)))
        elif vecp(e):
            return xa_air_has_apply_loop(cons(xa_qq_vec_to_list(e, (al_len(e) - 1), None), rem))
        else:
            return xa_air_has_apply_loop(rem)

# True when a program can make the variadic lowering emit its runtime proper-list guard, which calls the
# embedded `xa-std-proper-list-p`: that happens only for an `apply` whose callee is a `&rest` function or
# lambda, so a program carrying both a `&rest` marker and an `apply` has to keep the prelude alive.
def xa_air_rest_apply_plp_p(forms):
    return (xa_air_has_apply_loop([forms]) if al_truthy(xa_rstl_has_rest_loop([forms])) else None)

# Derive the minimal list of embedded stdlib root functions to keep alive during AIR tree-shaking.
def xa_air_std_roots(no_std_hooks_p, mask, tfn):
    r0 = (["xa-std-json-str"] if ((not (tfn is None)) and (al_len(tfn) > 0)) else None)
    r1 = (
        cons("xa-std-sort-keys", r0)
        if ((no_std_hooks_p is None) and
            ((not al_num_eq((mask & 4), 0)) or (not al_num_eq((mask & 16), 0))))
        else r0
    )
    r2 = (cons("xa-std-format-program", r1) if (no_std_hooks_p is None) else r1)
    r3 = (
        cons("xa-std-parse-lisp", r2)
        if ((no_std_hooks_p is None) and
            ((not al_num_eq((mask & 1), 0)) or (not al_num_eq((mask & 16), 0))))
        else r2
    )
    r4 = (cons("xa-std-f64-parse", cons("xa-std-format-sexp", r3)) if (no_std_hooks_p is None) else r3)
    if (not al_num_eq((mask & 32), 0)):
        return cons(
            "pvec-empty",
            cons(
                "pvecp",
                cons(
                    "pvec-len",
                    cons(
                        "pvec-ref",
                        cons(
                            "pvec-set",
                            cons(
                                "pvec-push",
                                cons(
                                    "map-get-or",
                                    cons(
                                        "get-or",
                                        cons("vec-get-or", cons("pvec-get-or", cons("list-head-or", cons("try-parse-lisp", r4))))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    else:
        return r4

# Seed and visit public roots, stopping when every definition is already proven reachable.
def xa_air_shake_all_loop(work, funs, vis, remaining):
    if al_num_eq(al_len(vis), remaining):
        return None
    elif (work is None):
        return vis
    else:
        frec = xa_sb_get_val(head(work), funs)
        res = xa_ref_scan_loop(nth(3, frec), funs, vis, tail(work))
        return xa_air_shake_all_loop(tail(res), funs, head(res), remaining)

# Use a saturated reachable set to retain the original function order without walking every public body.
# Delegates reachability scanning to the symbol-cached `!map` BFS helper `xa-air-shake-seed2-u`.
def xa_air_shake_all_std(mod):
    funs = xa_cmod_xcmfuns(mod)
    if (funs is None):
        return mod
    else:
        names = xa_cmod_xcmfunord(mod)
        pubs = xa_append_fast(
            xa_shake_collect_pub(names, xa_cmod_xcmlocals(mod), None),
            xa_trm_impl_roots(names, None)
        )
        stds = [
            "xa-std-parse-lisp",
            "xa-std-format-sexp",
            "xa-std-format-program",
            "xa-std-sort-keys",
            "xa-std-f64-parse"
        ]
        tfn = xa_cmod_trace_fn(mod)
        roots = (cons("xa-std-json-str", stds) if ((not (tfn is None)) and (al_len(tfn) > 0)) else stds)
        vis = xa_air_shake_seed2_u(roots, pubs, xa_cmod_xcmtops(mod), funs, {}, None, al_len(funs))
        if (vis is None):
            return mod
        else:
            kept = xa_shake_filter_ord(names, vis, None)
            v = tail(tail(tail(mod)))
            return xa_cmod_with_v(mod, map_put(v, 1, kept))

# Root user exports and implicit trait dispatch, but not compiler-injected stdlib helpers merely because
# their definitions are public. A user override of a public stdlib name remains a normal export.
def xa_air_shake_pub_roots(names, locals, st, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        local_p = xa_sb_get_val(nm, locals)
        keep = al_or(
            xa_trm_impl_fn_p(nm),
            lambda: (
                (
                    True
                    if (not al_truthy(xa_air_embedded_std_fn_p(nm, locals)))
                    else (xa_sb_get_val((" ?user_std:" + nm), st) if al_truthy(xa_pub_std_name_p(nm)) else None)
                )
                if (local_p is None)
                else None
            )
        )
        return xa_air_shake_pub_roots(tail(names), locals, st, (cons(nm, acc) if al_truthy(keep) else acc))

# Tree-shake a scanned module for AIR compilation, retaining user roots (or explicit exports) plus required
# stdlib hook roots, and every lowered Wave-T9C impl method the unit defines.
def xa_air_shake_mod(mod, force_2, std_roots, keep_all_std_p):
    mod1 = xa_trm_keep_impls(mod)
    if al_truthy(keep_all_std_p):
        if (al_truthy(force_2) and
            (xa_cmod_xcmexports(mod1) is None) and
            (not (xa_cmod_xcmfuns(mod1) is None))):
            return xa_air_shake_all_std(mod1)
        else:
            return xa_shake_mod_opts(mod1, force_2, True)
    else:
        exps = xa_cmod_xcmexports(mod1)
        if ((exps is None) and (force_2 is None)):
            return xa_air_shake_finish_u(mod1, xa_air_collect_user_roots(xa_cmod_xcmfunord(mod1), xa_cmod_xcmlocals(mod1), None), std_roots)
        elif (exps is None):
            tt = xa_cmod_typtbl(mod1)
            st = (None if (tt is None) else head(tail(tt)))
            pubs = xa_air_shake_pub_roots(xa_cmod_xcmfunord(mod1), xa_cmod_xcmlocals(mod1), st, None)
            return xa_air_shake_finish_u(mod1, pubs, std_roots)
        else:
            return xa_air_shake_finish_u(mod1, exps, std_roots)

# Collect, in source order, user functions missing from the retained subsequence. A user override of a
# prelude name is still user code and must go through the same dead-definition checking.
def xa_air_dropped_user_fns(names, kept, locals, st, acc):
    if (names is None):
        return reverse(acc)
    elif (pairp(kept) and al_equal(head(names), head(kept))):
        return xa_air_dropped_user_fns(tail(names), tail(kept), locals, st, acc)
    elif (al_truthy(xa_air_embedded_std_fn_p(head(names), locals)) and
        (not al_truthy(xa_sb_get_val((" ?user_std:" + head(names)), st)))):
        return xa_air_dropped_user_fns(tail(names), kept, locals, st, acc)
    else:
        return xa_air_dropped_user_fns(tail(names), kept, locals, st, cons(head(names), acc))

# Check user defs the reachability shake dropped (`-O1` name/arity checks, static types, `--strict-types`) like
# `--no-shake` and `--jit-aln`; an explicit `(export ...)` list drops unexported defs in every mode, so it is skipped.
# The type pass also covers every function the dropped defs reach (in source order), so their callees' inferred
# results and body-proven bottom slots (`" ?bot:<fn>"`) match the whole-module pass: without them `(Ok "x")` left
# its error slot `any`, which no effect-annotated function type admits.
# !caps: !try
def xa_air_check_dropped_user_fns(mod1u, mod1s):
    names = xa_cmod_xcmfunord(mod1u)
    kept = xa_cmod_xcmfunord(mod1s)
    if (al_eq(names, kept) or (not (xa_cmod_xcmexports(mod1u) is None))):
        return True
    else:
        tt = xa_cmod_typtbl(mod1u)
        st = (None if (tt is None) else head(tail(tt)))
        dead = xa_air_dropped_user_fns(names, kept, xa_cmod_xcmlocals(mod1u), st, None)
        if (dead is None):
            return True
        else:
            funs = xa_cmod_xcmfuns(mod1u)
            _pre = xa_o2_pre_check_defuns_with(dead, funs, xa_cmod_xcmglobs(mod1u), None, {})
            seed = xa_shake_seed_names(dead, funs, None, None)
            reach = xa_shake_filter_ord(names, xa_shake_bfs_loop(tail(seed), funs, head(seed)), None)
            v = tail(tail(tail(mod1u)))
            rmod = xa_cmod_with_v(mod1u, map_put(map_put(v, 1, reach), 4, None))
            r = xa_try((lambda : xa_infer_types_mod_chk_subset(rmod, dead)))
            if (al_equal(al_at(r, 0), sym("ok")) and (not (al_at(r, 1) is None))):
                return True
            else:
                _ty = xa_infer_types_mod_opts(rmod, True, None)
                return True

# Typecheck mode from process argv: `nil`, `t` (`--no-typecheck`) or `'strict` (`--strict-types`), rejecting both.
# !caps: (!io !try)
def xa_air_cli_tc_mode():
    no_tc = xa_cli_no_typecheck_p()
    strict_tc = xa_cli_strict_types_p()
    if (al_truthy(no_tc) and al_truthy(strict_tc)):
        raise RuntimeError("CLI error: --strict-types cannot be combined with --no-typecheck")
    elif al_truthy(no_tc):
        return True
    elif al_truthy(strict_tc):
        return sym("strict")
    else:
        return None

# Run the shared frontend (macro expand, conditional stdlib embed, scan, uniqueness/caps, shake, `-O2` precheck/transforms, types) for AIR.
# !caps: (!jit !io !try)
def xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p):
    return xa_xao_cmod_fp_contract(xa_air_prep_cmod_tc(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, xa_air_cli_tc_mode(), None))

# `xa-air-prep-cmod-opts` with an explicit typecheck mode (`nil`, `t` for `--no-typecheck`, or `'strict` for `--strict-types`)
# instead of reading process argv (so it needs no `!io`), and a non-nil `pre-p` for pre-macro-expanded forms: `t`, or
# the module privacy map their expansion enforced (`xa-expand-user-macros-try`).
# !caps: (!jit !try)
def xa_air_prep_cmod_tc(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, tc_mode, pre_p):
    return xa_air_prep_cmod_core(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, tc_mode, pre_p, None, None)

# AIR frontend preparation shared by every x86-64 / AArch64 build; `allow-stash` admits the host actor stash ops
# (`__xa_recv_stash_take` / `__xa_recv_stash_put`) for the trusted `tools/xa_eval_ext.aln` evaluator build only;
# `mt-opts` (xa-mt-opts-mk, or nil for a stock static ELF64) selects a multi-target object build.
# !caps: (!jit !try)
def xa_air_prep_cmod_core(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, tc_mode, pre_p, allow_stash, mt_opts):
    hd = xa_air_prep_cmod_head(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, tc_mode, pre_p, allow_stash, mt_opts)
    return xa_air_prep_cmod_canon_tail(al_at(hd, 0), al_at(hd, 1), o2)

# Canonical frontend after `xa-air-prep-cmod-head`: the `-O2` declared-type precheck, then `-O2` precheck/transforms and
# the final type pass with every check inline, in sequential order. Besides `xa-air-prep-cmod-core`, it is the fallback
# that gives `xa-compile-air-m4b-elf-full-prof` its canonical errors.
# !caps: (!jit !try)
def xa_air_prep_cmod_canon_tail(mod1c, mres0, o2):
    prety = (xa_o2_precheck_types_with(mod1c, mres0) if al_truthy(o2) else None)
    return head(xa_air_prep_cmod_tail(mod1c, mres0, o2, al_bool((not (prety is None))), None))

# Frontend through the caps check (plus the `-O2` `mres` table), returning `#(mod1c mres0)` for `xa-air-prep-cmod-tail`;
# the declared-type `-O2` precheck sits between the two halves so a caller may run it later. A non-nil `mt-opts` records
# the object target (FFI validation, target capability denials) and roots export-c / ffi-callback functions like
# `xa-air-prep-cmod-mt`.
# !caps: (!jit !try)
def xa_air_prep_cmod_head(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, no_std_hooks_p, tc_mode, pre_p, allow_stash, mt_opts):
    cspec = xa_parse_caps_spec(caps_str)
    tfn = (trace_fn if (stringp(trace_fn) and (al_len(trace_fn) > 0)) else None)
    cflags0 = (
        [contracts, cspec, None, tfn]
        if (al_truthy(contracts) or (not (cspec is None)) or (not (tfn is None)))
        else None
    )
    strict_tc = al_eq(tc_mode, sym("strict"))
    no_tc = (al_bool((not al_truthy(strict_tc))) and al_bool((not (tc_mode is None))))
    cflags = xa_cflags_with_mt(xa_cflags_with_tc(cflags0, no_tc, strict_tc), mt_opts)
    upm = (
        cons(xa_nt_desugar_forms(forms), (None if al_eq(pre_p, True) else pre_p))
        if al_truthy(pre_p)
        else xa_expand_user_macros_pm(forms, allow_stash, None)
    )
    uforms = head(upm)
    has_user_std = al_bool((not (xa_prep_user_std_defs(uforms, None) is None)))
    hmask = xa_air_needed_hook_mask(uforms, no_std_hooks_p, has_user_std)
    needs_plp = xa_air_rest_apply_plp_p(uforms)
    need_embed = (
        True
        if (no_std_hooks_p is None)
        else (
            has_user_std
            if al_truthy(has_user_std)
            else (
                needs_plp
                if al_truthy(needs_plp)
                else (al_bool((not (tfn is None))) or al_bool((not al_num_eq((hmask & 96), 0))))
            )
        )
    )
    pforms = xa_mod_localize_gen_privs(xa_prep_forms_opts(uforms, need_embed, allow_stash), tail(upm))
    std_roots0 = xa_air_std_roots(no_std_hooks_p, (0 if (al_truthy(shk) and al_truthy(no_std_hooks_p)) else hmask), tfn)
    std_roots = (cons("xa-std-proper-list-p", std_roots0) if al_truthy(needs_plp) else std_roots0)
    mod0a = xa_cmod_new()
    xcmo2 = ([o2, None, None, cflags] if (al_truthy(o2) or (not (cflags is None))) else None)
    mod0 = xa_cmod_upd(mod0a, _prof, prof, _pure, (True if al_truthy(pure) else True), _o2, xcmo2)
    mod1r = xa_scan_top_loop_pre(pforms, mod0)
    mod1 = xa_rstl_lower_cmod(mod1r)
    mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, al_bool((shk is None))))
    mod1s = xa_air_shake_mod(mod1u, shk, xa_air_mt_std_roots(mt_opts, mod1, std_roots), has_user_std)
    _dead = xa_air_check_dropped_user_fns(mod1u, mod1s)
    mod1c = xa_check_caps_mod(
        (
            mod1s
            if ((shk is None) or (xa_cmod_caps(mod1s) is None))
            else xa_check_fn_caps_mod(mod1s, True)
        )
    )
    mres0 = (
        xa_o2_mres_build(xa_cmod_xcmfunord(mod1c), xa_cmod_xcmfuns(mod1c), None)
        if al_truthy(o2)
        else None
    )
    return [mod1c, mres0]

# Shake roots for a multi-target object frontend: export-c and ffi-callback functions (plus the CLI entry points for
# non-library objects), as in `xa-air-prep-cmod-mt`; a stock build (nil mt-opts) keeps std-roots.
def xa_air_mt_std_roots(mt_opts, mod, std_roots):
    if (mt_opts is None):
        return std_roots
    else:
        ffi = xa_cmod_ffi(mod)
        exps = (tail(ffi) if pairp(ffi) else None)
        exp_roots = xa_obj_export_fn_names(exps, None)
        cb_roots = xa_obj_cb_fn_names(xa_ffi_collect_callbacks(mod), None)
        ent_roots = (["xa-cli-main", "main"] if (nth(2, mt_opts) is None) else None)
        return xa_append_fast(ent_roots, xa_append_fast(cb_roots, xa_append_fast(exp_roots, std_roots)))

# Frontend after the `-O2` declared-type precheck (`pre-done` tells whether it ran or is deferred): `-O2` precheck and
# transforms, then the final type pass; returns `(module . deferred-check)`, where `defer-gtyp` hands back the
# final pass's generic checker (see `xa-infer-types-mod-core`). A deferred check has not run yet when the annotation
# strip and later steps here raise, so only a caller that falls back to the canonical order may defer.
# !caps: (!jit !try)
def xa_air_prep_cmod_tail(mod1c, mres0, o2, pre_done, defer_gtyp):
    tr = xa_nte_stage(mod1c, mres0, o2, pre_done, defer_gtyp)
    return cons(xa_trace_cache_retcounts(head(tr)), tail(tr))

# Standard AIR frontend preparation wrapper with stdlib hooks enabled.
# !caps: (!jit !io !try)
def xa_air_prep_cmod(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn):
    return xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, None)

# Fused per-function AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over a module's functions.
def xa_air_opt_hl_fns_loop(fns, data_kinds, kd_ctx, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_air_opt_hl_fns_loop(tail(fns), data_kinds, kd_ctx, cons(
            xa_air_opt_l_fn_pre(
                xa_air_opt_kd_apply_one(
                    xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(head(fns), data_kinds), data_kinds),
                    kd_ctx
                )
            ),
            acc
        ))

# Worker inner loop running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L pre-opt on one LPT bucket.
# local
def xa_air_opt_hl_par_loop(items, dk, kd_ctx, acc):
    if (items is None):
        return cons(True, reverse(acc))
    else:
        it = head(items)
        nfn = xa_air_opt_l_fn_pre(xa_air_opt_kd_apply_one(xa_air_h2l_fn_with_data(xa_air_opt_h_fn_dk(tail(it), dk), dk), kd_ctx))
        return xa_air_opt_hl_par_loop(tail(items), dk, kd_ctx, cons(cons(head(it), nfn), acc))

# Parallel worker running fused AIR-H opt -> H-to-L -> closed-world KD seed -> AIR-L opt over one LPT bucket.
def xa_air_opt_hl_par_chunk(task):
    sh = tail(task)
    return xa_air_opt_hl_par_loop(head(task), head(sh), tail(sh), None)

# Build contiguous order-preserving chunks of functions paired with shared payload `shared` for `pmap-vec`.
def xa_air_opt_hl_split_loop(fns, k, nworkers, q, r, shared, acc):
    if (k >= nworkers):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ck = al_wrap((q + (1 if (k < r) else 0)))
        pr = xa_take_drop(fns, ck, None)
        return xa_air_opt_hl_split_loop(tail(pr), al_wrap((k + 1)), nworkers, q, r, shared, cons(cons(head(pr), shared), acc))

# Flatten ordered chunk result lists back into module function order.
def xa_air_opt_hl_merge_loop(res_vec, idx, n, acc_rev):
    if (idx >= n):
        return reverse(acc_rev)
    else:
        return xa_air_opt_hl_merge_loop(res_vec, al_wrap((idx + 1)), n, xa_rev_prepend(al_at(res_vec, idx), acc_rev))

# True when function `fn` carries an attribute or worker name incompatible with Proven-Writable Fast Twin wrapping
# (`raw-f64-v2`/`raw-mv` non-legacy ABIs, W13-C `wproof-body` twins, `no-tc`/`isr`/`noguard`/`abi-entry`, or profiling).
def xa_air_ptw_forbid_attr_p(fn):
    attrs = xa_air_fn_attrs(fn)
    fname = xa_air_fn_name(fn)
    return al_or(
        xa_air_v_has_attr_p(attrs, "raw-f64-v2"),
        lambda: al_or(
            xa_air_v_has_attr_p(attrs, "raw-mv"),
            lambda: al_or(
                xa_air_v_has_attr_p(attrs, "wproof-body"),
                lambda: al_or(
                    xa_air_v_has_attr_p(attrs, "no-tc"),
                    lambda: al_or(
                        xa_air_v_has_attr_p(attrs, "isr"),
                        lambda: al_or(
                            xa_air_v_has_attr_p(attrs, "noguard"),
                            lambda: al_or(
                                xa_air_v_has_attr_p(attrs, "abi-entry"),
                                lambda: al_or(
                                    xa_air_v_has_attr_p(attrs, "prof"),
                                    lambda: al_or(
                                        xa_air_v_has_attr_p(attrs, "prof-id"),
                                        lambda: al_or(
                                            xa_air_v_has_attr_p(attrs, "prof-fid"),
                                            lambda: al_or(xa_air_v_has_attr_p(attrs, "trace"), lambda: xa_air_wproof_worker_sym_p(fname))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Mask PTW-incompatible functions with a temporary `ffi-export` attribute before `xa-air-ptw-mod-pass`, returning
# `(masked-fns . orig-map)` so name collision tables and callee pruning stay exact.
# local
def xa_air_ptw_mask_fns(fns, acc, origs):
    if (fns is None):
        return cons(reverse(acc), origs)
    else:
        fn = head(fns)
        attrs = xa_air_fn_attrs(fn)
        if (al_truthy(xa_air_ptw_forbid_attr_p(fn)) and
            (not al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))):
            mfn = xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_air_fn_blocks(fn),
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                cons("ffi-export", attrs)
            )
            return xa_air_ptw_mask_fns(tail(fns), cons(mfn, acc), map_put(origs, xa_air_fn_name(fn), fn))
        else:
            return xa_air_ptw_mask_fns(tail(fns), cons(fn, acc), origs)

# Restore the original untouched function records for every function masked by `xa-air-ptw-mask-fns`.
# local
def xa_air_ptw_unmask_fns(fns, origs, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        orig = origs.get(xa_air_fn_name(fn))
        return xa_air_ptw_unmask_fns(tail(fns), origs, cons((fn if (orig is None) else orig), acc))

# Guarded entry to `xa-air-ptw-mod-pass` that keeps non-legacy ABI (`raw-f64-v2`/`raw-mv`), W13-C `wproof-body`
# twins, and TC-free/instrumented functions untouched so synthesized `ptw_go` tailcalls never violate ABI or wproof rules.
def xa_air_ptw_mod_pass_safe(fns, mod_data):
    mr = xa_air_ptw_mask_fns(fns, None, {})
    origs = tail(mr)
    if al_num_eq(al_len(origs), 0):
        return xa_air_ptw_mod_pass(fns, mod_data)
    else:
        return xa_air_ptw_unmask_fns(xa_air_ptw_mod_pass(head(mr), mod_data), origs, None)

# Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions with configurable LPT parallel thresholds.
def xa_air_opt_hl_fns_opts(fns0, data_kinds0, mod_data, min_n: int, min_w: int):
    wcr = xa_air_wproof_certify_fns_opt(fns0, data_kinds0)
    fns = head(wcr)
    data_kinds = tail(wcr)
    kd_ctx = xa_air_opt_kd_collect_seeds(fns, mod_data)
    tg = xa_air_opt_par_tag_all(fns, 0, None, 0)
    n = nth(1, tg)
    tw = nth(2, tg)
    pre = (
        xa_air_opt_hl_fns_loop(fns, data_kinds, kd_ctx, None)
        if ((n < min_n) or (tw < min_w))
        else (
            lambda buckets:
                (
                    lambda tasks:
                        (
                            lambda m:
                                xa_air_opt_par_strip_idx(tail(m), None)
                        )(xa_air_opt_par_merge_res(pmap_vec(xa_air_opt_hl_par_chunk, tasks)))
                )(xa_air_opt_par_mk_tasks(buckets, cons(data_kinds, kd_ctx), None))
        )(xa_air_opt_par_lpt_buckets(nth(0, tg), xa_air_choose_nchunks(n, None)))
    )
    return xa_air_ptw_post_fns_data(xa_air_ptw_mod_pass_safe(pre, mod_data), mod_data)

# Run fused AIR-H opt -> H-to-L -> AIR-L opt across functions, using LPT `pmap-vec` for >= 24 functions and >= 200 inst weight;
# the module-wide W13-C certifier and closed-world `mod-local` seed scan run first, before any split.
def xa_air_opt_hl_fns(fns0, data_kinds0, mod_data):
    return xa_air_opt_hl_fns_opts(fns0, data_kinds0, mod_data, 24, 200)

# Run AIR-H optimization, H-to-L lowering, and AIR-L optimization (skipping opt passes when `fast-p` is set).
# The optimizing path fuses the per-function passes and runs the interprocedural effect fixpoint once on the
# final AIR-L functions: the intermediate H/H2L fixpoints only rewrite function effect masks, which no pass
# before the final fixpoint reads and which the fixpoint recomputes from instructions alone.
def xa_air_opt_compile_hmod_opts(fast_p, hmod, no_inline_p):
    if al_truthy(fast_p):
        hlr = xa_air_h2l_mod(hmod)
        if al_truthy(xa_air_err_p(hlr)):
            raise RuntimeError(tail(hlr))
        else:
            return tail(hlr)
    elif (not (pairp(hmod) and al_eq(head(hmod), sym("air-mod")))):
        raise RuntimeError("xa-air-opt-h-mod: expected air-mod record")
    else:
        hmod1 = (hmod if al_truthy(no_inline_p) else xa_air_opt_h_inline_mod(hmod))
        data_kinds = xa_air_h2l_build_data_kinds(xa_air_mod_data(hmod1), {})
        priv_p = xa_air_v_has_attr_p(xa_air_mod_attrs(hmod1), "privileged")
        lfns = xa_air_l_fix_effects_opts(
            xa_air_opt_hl_fns(xa_air_mod_funcs(hmod1), data_kinds, xa_air_mod_data(hmod1)),
            priv_p
        )
        return xa_air_mk_mod(xa_air_mod_name(hmod1), xa_air_mod_data(hmod1), lfns, xa_air_mod_attrs(hmod1))

# Optimize and lower an AIR-H module to AIR-L with inlining enabled.
def xa_air_opt_compile_hmod(fast_p, hmod):
    return xa_air_opt_compile_hmod_opts(fast_p, hmod, None)

# Optimize, verify AIR-H, lower H-to-L, optimize AIR-L, and verify AIR-L (enforcing verifier checks for sandbox/caps builds).
def xa_air_opt_verify_hmod_opts(sb, hmod, no_inline_p):
    hor = (xa_air_ok(hmod) if al_truthy(sb) else xa_air_opt_h_mod_opts(hmod, no_inline_p))
    if al_truthy(xa_air_err_p(hor)):
        raise RuntimeError(tail(hor))
    else:
        hmod1 = tail(hor)
        vr1 = xa_air_verify_mod(hmod1)
        if (head(vr1) is None):
            raise RuntimeError(xa_air_drv_join_errs(nth(1, vr1), ""))
        else:
            hlr = xa_air_h2l_mod(hmod1)
            if al_truthy(xa_air_err_p(hlr)):
                raise RuntimeError(tail(hlr))
            else:
                lor = (hlr if al_truthy(sb) else xa_air_opt_l_mod(tail(hlr)))
                if al_truthy(xa_air_err_p(lor)):
                    raise RuntimeError(tail(lor))
                else:
                    lmod = tail(lor)
                    vr2 = xa_air_verify_mod(lmod)
                    if (head(vr2) is None):
                        raise RuntimeError(xa_air_drv_join_errs(nth(1, vr2), ""))
                    else:
                        return lmod

# Optimize, lower, and verify an AIR-H module with inlining enabled.
def xa_air_opt_verify_hmod(sb, hmod):
    return xa_air_opt_verify_hmod_opts(sb, hmod, None)

# Find the last index `<= i` in `s` whose byte equals `ch`, returning `-1` if absent.
def xa_str_last_byte(s, ch, i):
    if (i < 0):
        return -1
    elif al_equal(al_at(s, i), ch):
        return i
    else:
        return xa_str_last_byte(s, ch, (i - 1))

# True when every byte of `s` from `i` to `n - 1` is an ASCII decimal digit (`0`..`9`).
def xa_str_digits_from_p(s, i, n):
    if (i >= n):
        return True
    elif al_truthy((lambda c: (al_bool((c >= 48)) and al_bool((c <= 57))))(al_at(s, i))):
        return xa_str_digits_from_p(s, al_wrap((i + 1)), n)
    else:
        return None

# Strip any trailing `__sroa_env<digits>` suffix(es) from `fname`, returning the base name.
def xa_air_strip_sroa_env(fname):
    n = al_len(fname)
    us = xa_str_last_byte(fname, 95, al_wrap((n - 1)))
    p = al_wrap((us - 6))
    if ((p > 0) and
        (al_wrap((us + 4)) < n) and
        al_truthy(string_eq_at(fname, p, "__sroa_env")) and
        al_truthy(xa_str_digits_from_p(fname, al_wrap((us + 4)), n))):
        return xa_air_strip_sroa_env(al_sub(fname, 0, p))
    else:
        return fname

# Extract the enclosing owner function name from a lifted-lambda symbol `__air_lam_<owner>_<id>`, or `nil`.
def xa_air_lam_owner(fname):
    base = xa_air_strip_sroa_env(fname)
    n = al_len(base)
    if ((n > 10) and al_equal(al_sub(base, 0, 10), "__air_lam_")):
        us = xa_str_last_byte(base, 95, al_wrap((n - 1)))
        if (us > 10):
            return al_sub(base, 10, us)
        else:
            return None
    else:
        return None

# Return the integer function id for `name` in `fn-lbl-map` when it is a user function, else `nil`.
def xa_air_lbl_user_fid(name, fn_lbl_map):
    hit = (None if ((name is None) or (fn_lbl_map is None)) else xa_sb_get(name, fn_lbl_map))
    if ((not (hit is None)) and pairp(tail(tail(tail(tail(hit)))))):
        return nth(3, tail(hit))
    else:
        return None

# Extract the originating source function name from an AIR function's `(ipa-owner ...)` attribute or lifted-lambda
# name, skipping `xa-air-lam-owner` stripping whenever the name is a user function in `funs`.
def xa_air_fn_bt_owner(afn, funs):
    fname = xa_air_fn_name(afn)
    a = xa_air_v_get_attr(xa_air_fn_attrs(afn), "ipa-owner")
    io = (tail(a) if (pairp(a) and stringp(tail(a))) else None)
    if stringp(io):
        if ((not (funs is None)) and (not (xa_sb_get(io, funs) is None))):
            return io
        else:
            lo = xa_air_lam_owner(io)
            if stringp(lo):
                return lo
            else:
                return io
    elif ((not (funs is None)) and (not (xa_sb_get(fname, funs) is None))):
        return None
    else:
        return xa_air_lam_owner(fname)

# Assign `(xfn_lam_*, xclo_lam_*, arity)` entries in `fn-lbl-map` for lambda functions lifted by AIR lowering.
def xa_air_reg_lifted_lams_pfx_loop(funcs, fn_lbl_map, objpfx, idx):
    if (funcs is None):
        return fn_lbl_map
    else:
        afn = head(funcs)
        fname = xa_air_fn_name(afn)
        if (xa_sb_get(fname, fn_lbl_map) is None):
            a = xa_air_v_get_attr(xa_air_fn_attrs(afn), "ipa-owner")
            io = (tail(a) if (pairp(a) and stringp(tail(a))) else None)
            ofid0 = (xa_air_lbl_user_fid(io, fn_lbl_map) if stringp(io) else None)
            owner = (io if (not (ofid0 is None)) else (xa_air_lam_owner(io) if stringp(io) else xa_air_lam_owner(fname)))
            ofid = (ofid0 if (not (ofid0 is None)) else xa_air_lbl_user_fid(owner, fn_lbl_map))
            flbl = xa_cat3(objpfx, "xfn_lam_", str(idx))
            clbl = (
                xa_cat3(objpfx, "xclo_lam_t_", str(idx))
                if (ofid is None)
                else xa_cat4(objpfx, "xclo_lam_f", str(ofid), ("_" + str(idx)))
            )
            arity = xa_list_len(xa_air_fn_params(afn))
            return xa_air_reg_lifted_lams_pfx_loop(tail(funcs), xa_sb_put(fname, [flbl, clbl, arity], fn_lbl_map), objpfx, (idx + 1))
        else:
            return xa_air_reg_lifted_lams_pfx_loop(tail(funcs), fn_lbl_map, objpfx, idx)

# Register lifted AIR lambda labels with an empty object prefix.
def xa_air_reg_lifted_lams_loop(funcs, fn_lbl_map, idx):
    return xa_air_reg_lifted_lams_pfx_loop(funcs, fn_lbl_map, "", idx)

# Emit static closure records (`xclo_lam_*`) in `.data` for lifted AIR lambda functions, and for the functions of
# `funs` given a global lambda pair (the dual-entry workers of xa-air-add-def-lbls-loop).
def xa_air_emit_lam_clos_loop(funcs, fn_lbl_map, top_fn, funs, dacc):
    if (funcs is None):
        return dacc
    else:
        afn = head(funcs)
        fname = xa_air_fn_name(afn)
        if (((xa_sb_get(fname, funs) is None) or
                al_truthy(xa_air_lam_pair_p(xa_sb_get_val(fname, fn_lbl_map)))) and
            (not al_equal(fname, top_fn))):
            hit = xa_sb_get(fname, fn_lbl_map)
            if (hit is None):
                return xa_air_emit_lam_clos_loop(tail(funcs), fn_lbl_map, top_fn, funs, dacc)
            else:
                spec = tail(hit)
                flbl = nth(0, spec)
                clbl = nth(1, spec)
                arity = nth(2, spec)
                return xa_air_emit_lam_clos_loop(tail(funcs), fn_lbl_map, top_fn, funs, xa_rt_data_bclo(clbl, flbl, arity, dacc))
        else:
            return xa_air_emit_lam_clos_loop(tail(funcs), fn_lbl_map, top_fn, funs, dacc)

# True when label entry `e` (`(fn-label clo-label arity ...)`) carries an unprefixed lambda closure label.
def xa_air_lam_pair_p(e):
    return (
        (
            (
                (string_eq_at(nth(1, e), 0, "xclo_lam_f") if (al_len(nth(1, e)) > 10) else None)
                if stringp(nth(1, e))
                else None
            )
            if pairp(tail(e))
            else None
        )
        if pairp(e)
        else None
    )

# Append static closure records for all lifted AIR lambdas onto `cmod`'s data section.
def xa_air_emit_lam_clos(funcs, fn_lbl_map, top_fn, cmod):
    dacc = xa_air_emit_lam_clos_loop(funcs, fn_lbl_map, top_fn, xa_cmod_xcmfuns(cmod), xa_cmod_xcmdata(cmod))
    return xa_cmod_upd(cmod, _data, dacc)

# Attach a `("prof-fid" fid)` attribute to an AIR function so the x86-64 AIR backend emits `--profile` counters.
def xa_air_attach_prof_fid_one(afn, funs, top_fn):
    fname = xa_air_fn_name(afn)
    fhit = (None if al_equal(fname, top_fn) else xa_sb_get(fname, funs))
    if (fhit is None):
        return afn
    else:
        return xa_air_mk_fn(
            xa_air_fn_name(afn),
            xa_air_fn_params(afn),
            xa_air_fn_rets(afn),
            xa_air_fn_effects(afn),
            xa_air_fn_caps(afn),
            xa_air_fn_blocks(afn),
            xa_air_fn_valtbl(afn),
            xa_air_fn_valord(afn),
            xa_air_fn_blkidx(afn),
            cons(["prof-fid", head(tail(fhit))], xa_air_fn_attrs(afn))
        )

# Attach profiling function IDs across a list of AIR functions.
def xa_air_attach_prof_fids_loop(funcs, funs, top_fn, acc):
    if (funcs is None):
        return reverse(acc)
    else:
        return xa_air_attach_prof_fids_loop(tail(funcs), funs, top_fn, cons(xa_air_attach_prof_fid_one(head(funcs), funs, top_fn), acc))

# Pre-intern AIR module strings, symbols, bignums and quoted vectors (one quote per `vec` label) before workers fork.
def xa_air_preintern_data_loop(items, mod):
    if (items is None):
        return mod
    else:
        it = head(items)
        kind = nth(1, it)
        payload = nth(2, it)
        if (al_equal(kind, "string") or (al_equal(kind, "bytes") and stringp(payload))):
            if (al_len(payload) > 0):
                return xa_air_preintern_data_loop(tail(items), tail(xa_cmod_intern_str(payload, mod)))
            else:
                return xa_air_preintern_data_loop(tail(items), mod)
        elif al_equal(kind, "symbol"):
            low = string_downcase(str(payload))
            if al_equal(low, "t"):
                return xa_air_preintern_data_loop(tail(items), mod)
            else:
                return xa_air_preintern_data_loop(tail(items), tail(xa_cmod_intern_sym(low, mod)))
        elif al_equal(kind, "bigint"):
            dec = (payload if stringp(payload) else number_to_string(payload))
            return xa_air_preintern_data_loop(tail(items), tail(xa_cmod_intern_big(dec, mod)))
        else:
            return xa_air_preintern_data_loop(tail(items), xa_cmod_prereg_quote_item(it, mod))

# Compile forms through the AIR frontend, verify AIR-H, and print the textual AIR-H module (`--emit-air`).
# !caps: (!jit !io !try)
def xa_emit_air_text(forms, caps_str, shk, o2):
    cmod = xa_air_prep_cmod_opts(forms, caps_str, shk, None, True, o2, None, None, True)
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0)
    lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, ["module", True, None])
    if al_truthy(xa_air_err_p(lr)):
        raise RuntimeError(tail(lr))
    else:
        hmod = tail(lr)
        vr = xa_air_verify_mod(hmod)
        if (head(vr) is None):
            raise RuntimeError(xa_air_drv_join_errs(nth(1, vr), ""))
        else:
            return xa_air_print_mod(hmod)

# Compile forms through AIR-H, H-to-L lowering, optimization, and verification, printing textual AIR-L (`--emit-air-l`).
# !caps: (!jit !io !try)
def xa_emit_air_l_text(forms, caps_str, shk, o2):
    cmod = xa_air_prep_cmod_opts(forms, caps_str, shk, None, True, o2, None, None, True)
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod), 0)
    lr = xa_air_l_lower_mod_cmod_opts(cmod, top_fn, ["module", True, None])
    if al_truthy(xa_air_err_p(lr)):
        raise RuntimeError(tail(lr))
    else:
        lmod = xa_air_opt_verify_hmod(xa_cmod_sandbox_p(cmod), tail(lr))
        return xa_air_print_mod(lmod)

# Parse textual AIR-H, verify it, lower to AIR-L, verify AIR-L, and print the resulting AIR-L text.
def xa_air_h2l_text(src):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        hmod = tail(pr)
        vr1 = xa_air_verify_mod(hmod)
        if (head(vr1) is None):
            raise RuntimeError(xa_air_drv_join_errs(nth(1, vr1), ""))
        else:
            lr = xa_air_h2l_mod(hmod)
            if al_truthy(xa_air_err_p(lr)):
                raise RuntimeError(tail(lr))
            else:
                lmod = tail(lr)
                vr2 = xa_air_verify_mod(lmod)
                if (head(vr2) is None):
                    raise RuntimeError(xa_air_drv_join_errs(nth(1, vr2), ""))
                else:
                    return xa_air_print_mod(lmod)

# Convenience wrapper lowering raw Alien source text directly to textual AIR-H.
def xa_air_lower_src_h_text(src):
    r = xa_air_lower_to_text("src_mod", src)
    if al_truthy(xa_air_err_p(r)):
        raise RuntimeError(tail(r))
    else:
        return tail(r)

# Convenience wrapper lowering raw Alien source text directly to textual AIR-L.
def xa_air_lower_src_l_text(src):
    r = xa_air_lower_to_l_text("src_mod", src)
    if al_truthy(xa_air_err_p(r)):
        raise RuntimeError(tail(r))
    else:
        return tail(r)

# Walk newly prepended cmod .data entries (from cur down to stop-tail) and extract each emitted `xjtbl_*`
# jump table as `(jtbl-lbl slot0 slot1 ...)` preserving every slot in `.data` emission order (including duplicates)
# so `alien-ir-verify` derives exact table span from the slot manifest length.
def xa_dump_air_mir_extract_jtbls(cur, stop_tail, tgts, tseen, acc):
    if ((cur is None) or al_eq(cur, stop_tail)):
        return acc
    else:
        it = head(cur)
        op = (head(it) if (pairp(it) and numberp(head(it))) else -1)
        if (al_num_eq(op, 47) and pairp(tail(it)) and stringp(nth(1, it))):
            tgt = nth(1, it)
            return xa_dump_air_mir_extract_jtbls(tail(cur), stop_tail, cons(tgt, tgts), tseen, acc)
        elif (al_num_eq(op, 0) and
            pairp(tail(it)) and
            stringp(nth(1, it)) and
            al_truthy((lambda s: (al_bool((al_len(s) >= 6)) and al_equal(al_sub(s, 0, 6), "xjtbl_")))(nth(1, it)))):
            return xa_dump_air_mir_extract_jtbls(tail(cur), stop_tail, None, {}, cons(cons(nth(1, it), tgts), acc))
        else:
            return xa_dump_air_mir_extract_jtbls(tail(cur), stop_tail, None, {}, acc)

# Serialize a list of escaped string labels as space-separated S-expression elements, closing with `)`.
def xa_dump_air_mir_jtbl_strs(xs, acc):
    if (xs is None):
        return xa_join_rev(cons(")", acc))
    else:
        return xa_dump_air_mir_jtbl_strs(tail(xs), cons(xa_ir_sexp_esc(head(xs)), cons(" ", acc)))

# Serialize extracted jump-table entries `((jtbl-lbl tgt ...) ...)` for one MIR function entry.
def xa_dump_air_mir_jtbls_sexp_loop(jtbls, acc):
    if (jtbls is None):
        return xa_join_rev(cons(")", acc))
    else:
        jt = head(jtbls)
        item = xa_cat3("(", xa_ir_sexp_esc(head(jt)), xa_dump_air_mir_jtbl_strs(tail(jt), None))
        return xa_dump_air_mir_jtbls_sexp_loop(tail(jtbls), cons(item, (acc if (tail(acc) is None) else cons(" ", acc))))

# Serialize a function's emitted jump-table target lists (`nil` when none) for `(xa-air-mir-dump ...)`.
def xa_dump_air_mir_jtbls_sexp(jtbls):
    if (jtbls is None):
        return "nil"
    else:
        return xa_dump_air_mir_jtbls_sexp_loop(jtbls, ["("])

# Dump AIR-H, AIR-L, and AIR-lowered x86-64 MIR for external machine verification (alien-ir-verify --file).
# Format:
#   (xa-air-mir-dump <mode-str> <air-h-mod> <air-l-mod> ((<fn-lbl> <n-gc-slots> <tot-bytes> <noguard-p> <insts> <jtbls>) ...))
def xa_dump_air_mir_fns_loop(funcs, fn_lbl_map, data_map, cmod, facts, ipra, acc):
    if (funcs is None):
        return xa_join_rev(cons(")", acc))
    else:
        afn = head(funcs)
        old_data = xa_cmod_xcmdata(cmod)
        res = (
            xa_be_x64_compile_fn_opts(afn, fn_lbl_map, data_map, cmod, None, True)
            if (facts is None)
            else xa_be_x64_compile_fn_with_facts_ipra(
                afn,
                fn_lbl_map,
                data_map,
                cmod,
                None,
                True,
                nth(0, facts),
                nth(1, facts),
                nth(2, facts),
                nth(3, facts),
                (None if (ipra is None) else al_at(ipra, 1))
            )
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_cmod = nth(1, payload)
            meta = nth(2, payload)
            n_gc_slots = nth(1, meta)
            tot_bytes = nth(2, meta)
            noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard")
            opt = xa_peephole_for_mod(xa_be_x64_ipra_align(ipra, afn, ir_list), new_cmod)
            ninsts = xa_norm_insts(opt)
            flbl = xa_be_x64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map)
            jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, {}, None)
            entry = xa_cat5(
                xa_cat5("(", xa_ir_sexp_esc(flbl), " ", str(n_gc_slots), " "),
                str(tot_bytes),
                (" t\n" if al_truthy(noguard_p) else " nil\n"),
                xa_ir_sexp_list(ninsts),
                xa_cat4(
                    " ",
                    xa_dump_air_mir_jtbls_sexp(jtbls),
                    xa_be_x64_tier2_dump_ev_data(afn, ninsts, xa_cmod_xcmdata(new_cmod)),
                    ")\n"
                )
            )
            return xa_dump_air_mir_fns_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, facts, xa_be_x64_ipra_record(ipra, afn, ir_list), cons(entry, acc))

# Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, returning chunk strings for streaming output.
# !caps: (!jit !io !try)
def xa_dump_air_mir_sexp_chunks(forms, m4b_p, o2):
    cmod0 = (
        xa_air_prep_cmod_opts(forms, "all", True, None, True, o2, None, None, True)
        if al_truthy(m4b_p)
        else xa_air_prep_cmod(forms, "all", None, None, True, o2, None, None)
    )
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    mod_data = xa_air_mod_data(hmod)
    data_map = xa_air_build_data_map_loop(mod_data, {})
    lmod0 = xa_air_opt_compile_hmod(None, hmod)
    lfuncs0 = xa_air_mod_funcs(lmod0)
    fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs0, fn_lbl_map0, 0)
    cmod0b = xa_air_emit_lam_clos(lfuncs0, fn_lbl_map, top_fn, cmod0)
    lmod = (
        xa_air_opt_no_sb2_mod(lmod0)
        if (al_truthy(m4b_p) and
            (xa_cmod_sandbox_p(cmod0b) is None) and
            (not al_truthy(xa_air_m4b_mod_uses_jit_p(lmod0, xa_air_rt_collect_bclo_refs(lmod0, cmod0b)))))
        else lmod0
    )
    lfuncs = xa_air_mod_funcs(lmod)
    sh = xa_air_print_mod(hmod)
    sl = xa_air_print_mod(lmod)
    production_p = (o2 if al_truthy(m4b_p) else None)
    target = xa_air_ra_target_x64()
    nhr = (xa_be_x64_mk_nhr_ctx(lfuncs, target) if al_truthy(production_p) else None)
    facts = (
        [target, xa_be_x64_compute_sv_lbls(lfuncs, fn_lbl_map), xa_be_x64_compute_nogc_fns(lfuncs), nhr]
        if al_truthy(production_p)
        else None
    )
    smir = xa_dump_air_mir_fns_loop(lfuncs, fn_lbl_map, data_map, cmod0b, facts, (xa_be_x64_ipra_init(lfuncs, nhr) if al_truthy(production_p) else None), cons("(\n", None))
    mode_str = (("\"air-m4b-o2\"" if al_truthy(o2) else "\"air-m4b\"") if al_truthy(m4b_p) else ("\"air-o2\"" if al_truthy(o2) else "\"air\""))
    return [
        xa_cat5("(", xa_be_x64_mir_dump_root(), " ", mode_str, "\n"),
        sh,
        "\n",
        sl,
        "\n",
        smir,
        xa_be_x64_mir_dump_rt_air(lmod),
        ")\n"
    ]

# Lower and optimize a module through AIR-H, AIR-L, and x86-64 MIR, serializing into one S-expression string.
# !caps: (!jit !io !try)
def xa_dump_air_mir_sexp_core(forms, m4b_p, o2):
    cs = xa_dump_air_mir_sexp_chunks(forms, m4b_p, o2)
    return xa_cat5(
        xa_cat3(nth(0, cs), nth(1, cs), nth(2, cs)),
        nth(3, cs),
        nth(4, cs),
        nth(5, cs),
        (nth(6, cs) + nth(7, cs))
    )

# Dump default `-O1` AIR-H/AIR-L/MIR verification S-expressions to `out-path` (used by `alien-ir-verify`).
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_mir_to(forms, out_path):
    return xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, None, None))

# Dump `-O2` AIR-H/AIR-L/MIR verification S-expressions to `out-path` for independent `-O2` auditing.
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_mir_o2_to(forms, out_path):
    return xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, None, True))

# Dump M4b-enabled AIR-H/AIR-L/MIR verification S-expressions to `out-path` for M4b backend checks.
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_m4b_mir_to(forms, out_path):
    return xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, True, None))

# Dump the shaken M4b -O2 path for independent production AIR/MIR checks.
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_m4b_mir_o2_to(forms, out_path):
    return xa_dump_air_a64_write(out_path, xa_dump_air_mir_sexp_chunks(forms, True, True))

# Format one symbolic AArch64 MIR instruction tuple as a single-line S-expression.
def xa_dump_air_a64_inst(ins):
    op = head(ins)
    args = tail(ins)
    if (args is None):
        return xa_cat3("(", str(op), ")\n")
    else:
        return xa_ir_sexp_args_loop(args, cons(str(op), cons("(", None)))

# Serialize a list of symbolic AArch64 MIR instructions into an S-expression list body.
def xa_dump_air_a64_insts_loop(insts, acc):
    if (insts is None):
        return xa_join_rev(cons(")", acc))
    else:
        return xa_dump_air_a64_insts_loop(tail(insts), cons(xa_dump_air_a64_inst(head(insts)), acc))

# Serialize a symbolic AArch64 MIR instruction sequence as a parenthesized S-expression list.
def xa_dump_air_a64_insts(insts):
    if (insts is None):
        return "()"
    else:
        return xa_dump_air_a64_insts_loop(insts, cons("(\n", None))

# Compile each AIR-L function to symbolic AArch64 MIR (with module no-heap-regs facts `nhr`, nil to disable) and
# serialize `(fn-lbl n-gc tot-bytes noguard insts jtbls)`.
def xa_dump_air_a64_fns_loop(funcs, fn_lbl_map, data_map, cmod, target, sv_m, nhr, acc):
    if (funcs is None):
        return xa_join_rev(cons(")", acc))
    else:
        afn = head(funcs)
        old_data = xa_cmod_xcmdata(cmod)
        res = xa_be_a64_compile_fn_with_tgt_sv_nhr(afn, fn_lbl_map, data_map, cmod, None, True, target, sv_m, nhr)
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_cmod = nth(1, payload)
            meta = nth(2, payload)
            n_gc_slots = nth(1, meta)
            tot_bytes = nth(2, meta)
            noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard")
            flbl = xa_be_a64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map)
            jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, {}, None)
            entry = xa_cat5(
                xa_cat5("(", xa_ir_sexp_esc(flbl), " ", str(n_gc_slots), " "),
                str(tot_bytes),
                (" t\n" if al_truthy(noguard_p) else " nil\n"),
                xa_dump_air_a64_insts(ir_list),
                xa_cat4(
                    " ",
                    xa_dump_air_mir_jtbls_sexp(jtbls),
                    xa_be_a64_mir_dump_ev_data(afn, ir_list, xa_cmod_xcmdata(new_cmod)),
                    ")\n"
                )
            )
            return xa_dump_air_a64_fns_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, target, sv_m, nhr, cons(entry, acc))

# Evidence-bound variant of xa-dump-air-a64-fns-loop for a `-v2` dump with AIR-L: each function is compiled with
# xa-be-a64-compile-fn-ev, so its entry carries the `csp-v1` binding to the compiled AIR-L function; returns
# `(entry-texts-reversed . compiled-fns)`, the compiled functions in order for the dump's AIR-L section.
def xa_dump_air_a64_fns_ev_loop(funcs, fn_lbl_map, data_map, cmod, target, sv_m, nhr, acc, fns):
    if (funcs is None):
        return cons(acc, reverse(fns))
    else:
        afn = head(funcs)
        old_data = xa_cmod_xcmdata(cmod)
        res = xa_be_a64_compile_fn_ev(afn, fn_lbl_map, data_map, cmod, target, sv_m, nhr)
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_cmod = nth(1, payload)
            flbl = xa_be_a64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map)
            jtbls = xa_dump_air_mir_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, {}, None)
            entry = xa_cat5(
                xa_cat5("(", xa_ir_sexp_esc(flbl), " ", str(nth(1, nth(2, payload))), " "),
                str(nth(2, nth(2, payload))),
                (" t\n" if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "noguard")) else " nil\n"),
                xa_dump_air_a64_insts(ir_list),
                xa_cat4(" ", xa_dump_air_mir_jtbls_sexp(jtbls), nth(3, payload), ")\n")
            )
            return xa_dump_air_a64_fns_ev_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, target, sv_m, nhr, cons(entry, acc), cons(nth(4, payload), fns))

# Lower and optimize a module through AIR-H, AIR-L, and AArch64 MIR, serializing all three stages into one
# `(xa-air-a64-mir-dump-v2 <mode> <air-h> <air-l> <mir-fns>)` S-expression for `alien-ir-verify`, returned as its text
# chunks in order (a large module's dump exceeds the single-string limit; xa-dump-air-a64-write writes the chunks).
# !caps: (!jit !io !try)
def xa_dump_air_a64_mir_sexp_core(forms, o2):
    cmod0 = xa_air_prep_cmod_opts(forms, "all", True, None, True, o2, None, None, True)
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    mod_data = xa_air_mod_data(hmod)
    data_map = xa_air_build_data_map_loop(mod_data, {})
    lmod = xa_air_opt_compile_hmod(None, hmod)
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0)
    cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0)
    sv_m = xa_be_a64_compute_sv_lbls(lfuncs, fn_lbl_map)
    sh = xa_air_print_mod(hmod)
    er = xa_dump_air_a64_fns_ev_loop(lfuncs, fn_lbl_map, data_map, cmod0b, xa_air_ra_target_a64(), sv_m, xa_be_a64_user_nhr_fns(lfuncs, cmod0b), None, None)
    sl = xa_air_print_mod(xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), tail(er), xa_air_mod_attrs(lmod)))
    mode_str = ("\"a64-o2\"" if al_truthy(o2) else "\"a64\"")
    return cons(
        xa_cat5("(", xa_be_a64_mir_dump_root(), " ", mode_str, "\n"),
        cons(sh, cons("\n", cons(sl, cons("\n(\n", reverse(cons("))\n", head(er)))))))
    )

# Write the dump text chunks `chunks` to `out-path` in order.
# !caps: (!fs-rw !io !try)
def xa_dump_air_a64_write(out_path, chunks):
    _w = write_file(out_path, "")
    return xa_dump_air_a64_append(out_path, chunks)

# Append each chunk of `chunks` to `out-path`, returning "OK".
# !caps: (!fs-rw !io !try)
def xa_dump_air_a64_append(out_path, chunks):
    if (chunks is None):
        return "OK"
    else:
        _a = append_file(out_path, head(chunks))
        return xa_dump_air_a64_append(out_path, tail(chunks))

# Dump default `-O1` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` (used by `alien-ir-verify --arch aarch64`).
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_a64_mir_to(forms, out_path):
    return xa_dump_air_a64_write(out_path, xa_dump_air_a64_mir_sexp_core(forms, None))

# Dump `-O2` AIR-H/AIR-L/AArch64-MIR S-expressions to `out-path` for independent AArch64 `-O2` auditing.
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_a64_mir_o2_to(forms, out_path):
    return xa_dump_air_a64_write(out_path, xa_dump_air_a64_mir_sexp_core(forms, True))

# Build a direct `(name -> (name nil arity))` label map for a Typed Alien-S routine list.
def xa_dump_air_a64_s_lbls(routines, m):
    if (routines is None):
        return m
    else:
        hdr = xa_air_rt_parse_routine_hdr(head(routines))
        nm = nth(0, hdr)
        arity = xa_list_len(nth(1, hdr))
        return xa_dump_air_a64_s_lbls(tail(routines), xa_sb_put(nm, [nm, None, arity], m))

# Expand, lower, optimize, AIR-verify (Layer-0 privileged leaves), and dump a Typed Alien-S module's AArch64 MIR.
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_a64_s_mir_to(s_forms, out_path):
    routines = xa_air_rt_s_expand_mod(s_forms)
    m0 = xa_air_rt_lower_mod("alien_s_a64", routines, "aarch64")
    opt = xa_air_opt_l_mod(m0)
    lmod = (raise_err(tail(opt)) if al_truthy(xa_air_err_p(opt)) else tail(opt))
    vr = xa_air_verify_mod_opts(lmod, True)
    _chk = (raise_err(xa_air_drv_join_errs(nth(1, vr), "")) if (head(vr) is None) else True)
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map = xa_dump_air_a64_s_lbls(routines, {})
    smir = xa_dump_air_a64_fns_loop(lfuncs, fn_lbl_map, {}, xa_cmod_new(), xa_air_ra_target_a64(), None, None, cons("(\n", None))
    src = xa_cat3(xa_be_a64_mir_dump_head("a64-alien-s", None, lmod), smir, ")\n")
    _ = write_file(out_path, src)
    return "OK"

# AIR-L fixture typing each reserved W13-D op once, plus a reserved trailing clause, attr key or function attribute
# selected by `variant` (0: clean, 3: mistyped `v.sdot`, others: see `xa-w13-st-fn-attrs` / `xa-w13-st-ret-line`).
def xa_w13_st_src(variant):
    return ("(air-module w13st (attrs privileged)\n" + "  (func w13_ops ((p ptr) (h i64) (x f32)) -> (i64)\n" + "    (attrs (effects read write) noguard" + xa_w13_st_fn_attrs(variant) + ")\n" + "    (block b0 ((p ptr) (h i64) (x f32))\n" + "      (= (acc (vec i32 4)) (v.load (type (vec i32 4)) p (i 0)))\n" + "      (= (a (vec i16 8)) (v.load (type (vec i16 8)) p (i 16)))\n" + "      (= (b (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n" + (
        "      (= (d (vec i32 4)) (v.sdot acc a b))\n"
        if al_num_eq(variant, 3)
        else "      (= (d (vec i32 4)) (v.sdot acc a a))\n"
    ) + "      (= (w (vec f32 4)) (v.f16.widen a (i 1)))\n" + "      (= (n (vec i16 8)) (v.f16.narrow w w))\n" + "      (v.store (type (vec i32 4)) p (i 48) d)\n" + "      (v.store (type (vec i16 8)) p (i 64) n)\n" + "      (= (s f32) (l.f16.widen h))\n" + "      (= (r i64) (l.f16.narrow s)" + xa_w13_st_ret_line(variant) + ")\n" + "      (ret r))))\n")

# Reserved function attribute appended to the fixture's `(attrs ...)` (2: `h-final`, 6: `(h-final)`, 7: `fpre`,
# 8: `wproof-body`), else none.
def xa_w13_st_fn_attrs(variant):
    if al_num_eq(variant, 2):
        return " h-final"
    elif al_num_eq(variant, 6):
        return " (h-final)"
    elif al_num_eq(variant, 7):
        return " fpre"
    elif al_num_eq(variant, 8):
        return " wproof-body"
    else:
        return ""

# Reserved trailing clause on the `l.f16.narrow` line (1: `(abi ...)`, 4: `(attr wproof (1))`, 5: `(attr fma3 t)`).
def xa_w13_st_ret_line(variant):
    if al_num_eq(variant, 1):
        return " (abi (raw-mv))"
    elif al_num_eq(variant, 4):
        return " (attr wproof (1))"
    elif al_num_eq(variant, 5):
        return " (attr fma3 t)"
    else:
        return ""

# Failing labels of the reserved-input fixtures `cases` (`(variant needle label)`) that parse or miss `needle`.
def xa_w13_st_reject_checks(cases, bad):
    if (cases is None):
        return bad
    else:
        c = head(cases)
        p = xa_air_parse_str(xa_w13_st_src(nth(0, c)))
        return xa_w13_st_reject_checks(tail(cases), (
            bad
            if (al_truthy(xa_air_err_p(p)) and al_truthy(xa_w13_st_has_p(str(tail(p)), nth(1, c))))
            else cons(nth(2, c), bad)
        ))

# Failing check labels of the W13-0 op table, fact schema, reserved parser clauses and verifier typing, onto `bad`.
def xa_w13_st_air_checks(bad):
    ops = [
        cons("v.sdot", 3),
        cons("v.f16.widen", 2),
        cons("v.f16.narrow", 2),
        cons("l.f16.widen", 1),
        cons("l.f16.narrow", 1)
    ]
    b0 = (bad if al_truthy(xa_w13_st_ops_ok_p(ops)) else cons(sym("op-table"), bad))
    good = [["len-lin", 3], ["len-lin", -4, [2, "n"], [1, "m"]], ["shape", "pt"]]
    badf = [
        ["len-lin", -1],
        ["len-lin", 1099511627776],
        ["len-lin", 0, [0, "n"]],
        ["len-lin", 0, [1, "a"], [1, "b"], [1, "c"], [1, "d"], [1, "e"]],
        ["shape", ""]
    ]
    b1 = (
        b0
        if (al_truthy(xa_w13_st_all_p(good, True)) and al_truthy(xa_w13_st_all_p(badf, None)))
        else cons(sym("fact-schema"), b0)
    )
    b2 = (
        b1
        if (al_truthy(xa_air_fact_dyn_p(["shape", "pt"])) and
            (not al_truthy(xa_air_fact_dyn_p(["len-lin", 3]))) and
            al_truthy(xa_air_fact_peer_p(["len-lin", 0, [1, "n"]])) and
            (not al_truthy(xa_air_fact_peer_p(["len-lin", 3]))))
        else cons(sym("fact-dyn-peer"), b1)
    )
    p0 = xa_air_parse_str(xa_w13_st_src(0))
    b3 = (
        b2
        if (al_truthy(head(p0)) and al_truthy(head(xa_air_verify_mod_opts(tail(p0), True))))
        else cons(sym("clean-fixture"), b2)
    )
    b5 = xa_w13_st_reject_checks([
        [1, "reserved (abi ...) clause", sym("abi-clause")],
        [2, "reserved (h-final ...) clause", sym("h-final")],
        [4, "reserved attr key wproof", sym("attr-wproof")],
        [5, "reserved attr key fma3", sym("attr-fma3")],
        [6, "reserved (h-final ...) clause", sym("h-final-list")],
        [7, "reserved (fpre ...) clause", sym("fpre-atom")],
        [8, "reserved (wproof-body ...) clause", sym("wproof-body-atom")]
    ], b3)
    p3 = xa_air_parse_str(xa_w13_st_src(3))
    if (al_truthy(head(p3)) and (not al_truthy(head(xa_air_verify_mod_opts(tail(p3), True))))):
        return b5
    else:
        return cons(sym("sdot-typing"), b5)

# True when every reserved op of `ops` has its op-table arity.
def xa_w13_st_ops_ok_p(ops):
    if (ops is None):
        return True
    elif al_truthy((
        lambda oi:
            (pairp(oi) and al_equal(nth(2, oi), tail(head(ops))))
    )(xa_air_op_info(head(head(ops))))):
        return xa_w13_st_ops_ok_p(tail(ops))
    else:
        return None

# True when every fact of `fs` has validity `want`.
def xa_w13_st_all_p(fs, want):
    if (fs is None):
        return True
    elif al_eq(al_bool((not (xa_air_fact_valid_p(head(fs)) is None))), want):
        return xa_w13_st_all_p(tail(fs), want)
    else:
        return None

# True when `s` contains `needle`.
def xa_w13_st_has_p(s: str, needle: str) -> bool:
    return al_bool((string_find(s, needle, 0) >= 0))

# True when thunk `f` raises an error whose text contains `needle` (the fail-closed backend and encoder stubs).
# !caps: (!try)
def xa_w13_st_raises_p(f, needle: str):
    r = xa_try(f)
    return (xa_w13_st_has_p(str(al_at(r, 1)), needle) if (not al_eq(al_at(r, 0), sym("ok"))) else None)

# Checks that the W13-D instruction shapes reach the size table, encoder and GAS printer.
def xa_w13_st_mir_forms_p(forms):
    if (forms is None):
        return True
    else:
        ins = head(forms)
        return (
            (
                (
                    (xa_w13_st_mir_forms_p(tail(forms)) if (al_len(xa_gas_inst(ins)) > 0) else None)
                    if pairp(xa_enc_inst_raw(ins, 0, {}, None))
                    else None
                )
                if (xa_inst_size(ins, 0) > 0)
                else None
            )
            if (xa_be_x64_chk_one_inst(ins, 0, None) is None)
            else None
        )

# Check MIR integration and ABI layouts; lowered FP16 and signed dot are covered by the end-to-end fixture.
# !caps: (!io !try)
def xa_w13_st_be_checks(bad):
    b2 = (
        bad
        if (al_equal(xa_op_id("vfnmadd231sd-xxx"), 215) and
            al_equal(xa_op_id("pmaddwd-xx"), 217) and
            al_equal(xa_op_id("shufps-xxi"), 221) and
            al_equal(xa_op_id("cmpps-xxi"), 223) and
            al_equal(xa_op_id("vcvtps2ph-xxi"), 226))
        else cons(sym("mir-names"), bad)
    )
    forms = [
        [215, 15, 8, 2],
        [216, 2, 9, 12],
        [217, 10, 1],
        [218, 11, 3],
        [219, 2, 12],
        [220, 13, 8],
        [221, 0, 15, 221],
        [222, 15, 14],
        [223, 8, 9, 3],
        [224, 9, 15],
        [225, 10, 2],
        [226, 15, 8, 0]
    ]
    b3 = (
        b2
        if (al_truthy(xa_w13_st_mir_forms_p(forms)) and
            pairp(xa_be_x64_chk_one_inst([215, 0, 1], 0, None)) and
            pairp(xa_be_x64_chk_one_inst([217, 0, 16], 0, None)) and
            pairp(xa_be_x64_chk_one_inst([220, 0, 256], 0, None)) and
            pairp(xa_be_x64_chk_one_inst([221, 0, 1, -1], 0, None)) and
            pairp(xa_be_x64_chk_one_inst([223, 0, 1, 3, 4], 0, None)) and
            pairp(xa_be_x64_chk_one_inst(cons(225, cons(0, 1)), 0, None)) and
            pairp(xa_be_x64_chk_one_inst([226, 0, 1, 1], 0, None)) and
            pairp(xa_be_x64_chk_one_inst([999, 0, 1], 0, None)))
        else cons(sym("mir-shapes"), b2)
    )
    b4 = (
        b3
        if (al_truthy(xa_w13_st_raises_p((lambda : xa_inst_size([999, 0, 1], 0)), "Unknown x86-64 MIR opcode: 999")) and
            al_truthy(xa_w13_st_raises_p((lambda : xa_enc_inst_raw([999, 0, 1, 0], 0, {}, None)), "Unknown x86-64 MIR opcode")) and
            al_truthy(xa_w13_st_raises_p((lambda : xa_enc_inst_raw([146, 0, 1], 0, {}, None)), "Unknown x86-64 MIR opcode")) and
            al_truthy(xa_w13_st_raises_p((lambda : xa_enc_inst_raw([-1, 0], 0, {}, None)), "Unknown x86-64 MIR opcode")) and
            al_truthy(xa_w13_st_raises_p((lambda : xa_gas_inst([999, 0, 1, 2])), "Unknown x86-64 MIR opcode")) and
            al_num_eq(xa_inst_size([66, 1], 0), 3) and
            al_num_eq(xa_enc_chunks_len(xa_enc_inst_raw([66, 1], 0, {}, None), 0), 3) and
            al_equal(xa_gas_inst([37, 1, 2]), "  imul rcx, rdx\n"))
        else cons(sym("mir-unknown"), b3)
    )
    return xa_w13_st_hook_checks(xa_w13_st_layout_checks(b4))

# Failing check labels of the legacy argument and result layouts (GPR, FP and SIMD overflow, mixed order) onto `bad`.
def xa_w13_st_layout_checks(bad):
    a64 = xa_air_ra_target_a64()
    x64 = xa_air_ra_target_x64()
    reps = [
        "val",
        "f64",
        "i64",
        "simd",
        "f64",
        "f64",
        "f64",
        "f64",
        "f64",
        "f64",
        "simd",
        "f64",
        "val",
        "val",
        "val",
        "val",
        "val",
        "val",
        "val"
    ]
    la = xa_air_int_arg_layout(a64, sym("legacy"), reps, ["val", "f64", "i64"])
    lx = xa_air_int_arg_layout(x64, sym("raw-f64-v2"), reps, ["val", "val", "val", "val", "val", "f64"])
    ok = (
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
                                                                            al_bool((not al_truthy(xa_air_int_fp_ret_reg_p(la, 8)))) and
                                                                            al_bool((xa_air_int_call_layout(None, a64) is None))
                                                                        )
                                                                        if al_truthy(xa_air_int_fp_arg_reg_p(la, 7))
                                                                        else None
                                                                    )
                                                                    if (not al_truthy(xa_air_int_fp_arg_reg_p(None, 8)))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_air_int_fp_arg_reg_p(None, 7))
                                                                else None
                                                            )
                                                            if al_equal(xa_air_int_ret_slot(lx, 5), [sym("fp"), "xmm0"])
                                                            else None
                                                        )
                                                        if al_equal(xa_air_int_ret_slot(lx, 4), [sym("mv-root"), 0])
                                                        else None
                                                    )
                                                    if al_equal(xa_air_int_ret_slot(la, 2), [sym("gpr"), "x1"])
                                                    else None
                                                )
                                                if al_equal(xa_air_int_ret_slot(la, 1), [sym("fp"), "d0"])
                                                else None
                                            )
                                            if al_equal(xa_air_int_arg_slot(lx, 18), [sym("extra"), 5, sym("gpr")])
                                            else None
                                        )
                                        if al_equal(xa_air_int_arg_slot(lx, 16), [sym("extra"), 3, sym("gpr")])
                                        else None
                                    )
                                    if al_equal(xa_air_int_arg_slot(la, 18), [sym("extra"), 3, sym("gpr")])
                                    else None
                                )
                                if al_equal(xa_air_int_arg_slot(la, 17), [sym("gpr"), 7])
                                else None
                            )
                            if al_equal(xa_air_int_arg_slot(la, 11), [sym("extra"), 2, sym("fp")])
                            else None
                        )
                        if al_equal(xa_air_int_arg_slot(la, 10), [sym("extra"), 0, sym("simd")])
                        else None
                    )
                    if al_equal(xa_air_int_arg_slot(la, 9), [sym("fp"), "d7"])
                    else None
                )
                if al_equal(xa_air_int_arg_slot(la, 3), [sym("fp"), "d1"])
                else None
            )
            if al_equal(xa_air_int_arg_slot(la, 1), [sym("fp"), "d0"])
            else None
        )
        if al_equal(xa_air_int_arg_slot(la, 0), [sym("gpr"), 0])
        else None
    )
    if al_truthy(ok):
        return bad
    else:
        return cons(sym("legacy-layout"), bad)

# Failing check labels of the R1 hook plumbing (function and terminator layouts, the Win64 FP bound, frame Tier-2
# slots, the `--fp-contract` cmod record and the XAO descriptor / stale-record hooks) onto `bad`.
# !caps: (!io !try)
def xa_w13_st_hook_checks(bad):
    a64 = xa_air_ra_target_a64()
    fn = head(xa_air_mod_funcs(tail(xa_air_parse_str(xa_w13_st_src(0)))))
    fl = xa_air_int_fn_layout(fn, a64)
    w7 = xa_air_int_arg_layout(
        xa_air_ra_target_win64(),
        sym("legacy"),
        ["f64", "f64", "f64", "f64", "f64", "f64", "f64"],
        None
    )
    fr26 = xa_air_list_to_vec(cons(sym("x64-frame"), xa_w13_st_nils(25, None)))
    frs = xa_be_x64_fr_with_scratch(fr26, xa_air_ra_target_x64())
    ok = (
        al_equal(xa_air_int_arg_slot(fl, 0), [sym("gpr"), 0]) and
        (
            al_equal(xa_air_int_arg_slot(fl, 2), [sym("fp"), "d0"]) and
            (
                al_equal(xa_air_int_ret_slot(fl, 0), [sym("gpr"), "x0"]) and
                (
                    al_bool((xa_air_int_fn_layout(fn, None) is None)) and
                    (
                        al_eq(xa_air_int_term_layout(None, "ret", fl, a64), fl) and
                        (
                            al_bool((xa_air_int_term_layout(None, "tailcall.rt", fl, a64) is None)) and
                            (
                                al_equal(xa_air_int_arg_slot(w7, 5), [sym("fp"), "xmm5"]) and
                                (
                                    al_equal(xa_air_int_arg_slot(w7, 6), [sym("extra"), 0, sym("fp")]) and
                                    (
                                        al_bool(al_num_eq(xa_be_x64_fr_tier2_out_bytes(fr26), 0)) and
                                        (
                                            al_bool(al_num_eq(al_len(frs), 29)) and
                                            (
                                                al_bool(al_num_eq(frs[27], 0)) and
                                                (
                                                    al_bool(al_num_eq(xa_be_a64_fr_tier2_out_bytes(fr26), 0)) and
                                                    (
                                                        al_equal(xa_cmod_fp_contract_key(xa_xao_cmod_fp_contract(xa_cmod_new())), "") and
                                                        (
                                                            al_equal(xa_nth_safe(11, xa_xao_cflags_put11([1, 2], 0, "fp-contract=fast", None)), "fp-contract=fast") and
                                                            (
                                                                al_equal(xa_xao_abi_desc_emit(None, None, True, "obj"), "obj") and
                                                                al_equal(xa_xao_abi_entry_stale_rebuild([1, 2]), [1, 2])
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )
    return xa_w13_st_cflags_checks((bad if al_truthy(ok) else cons(sym("hook-plumbing"), bad)))

# Failing check label when a `cflags` rebuilder (declared return counts, pending contracts, type-check, multi-target,
# strict-drop or ACR preemption slots) drops slot 10 (`acr-preempt`) or slot 11 (`fp-contract=fast`), or grows a default flag list, onto `bad`.
def xa_w13_st_cflags_checks(bad):
    fk = "fp-contract=fast"
    cf = xa_xao_cflags_put11(None, 0, fk, None)
    mf = xa_cmod_set_cflags(xa_cmod_new(), cf)
    ma = xa_cmod_with_acr_preempt(xa_cmod_new())
    ok = (
        (
            (
                (
                    (
                        al_equal(xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_tc(cf, True, None))), fk) and
                        (
                            al_equal(xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_tc(cf, None, True))), fk) and
                            (
                                al_equal(xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_with_mt(cf, [None]))), fk) and
                                (
                                    al_equal(xa_cmod_fp_contract_key(xa_cmod_set_cflags(mf, xa_cflags_drop_strict(cf))), fk) and
                                    (
                                        al_equal(xa_cmod_fp_contract_key(xa_cmod_with_acr_preempt(mf)), fk) and
                                        (
                                            al_bool(al_num_eq(xa_list_len(xa_cflags_with_tc(None, True, None)), 7)) and
                                            al_bool(al_num_eq(xa_list_len(xa_cflags_drop_strict([1, 2])), 8))
                                        )
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(xa_cmod_acr_preempt_p(xa_scan_record_pending_contract("f", [None, None], ma)))
                    else None
                )
                if al_truthy(xa_cmod_acr_preempt_p(xa_scan_record_declared_retcnt("f", True, sym("f64"), ma)))
                else None
            )
            if al_equal(xa_cmod_fp_contract_key(xa_scan_record_pending_contract("f", [None, None], mf)), fk)
            else None
        )
        if al_equal(xa_cmod_fp_contract_key(xa_scan_record_declared_retcnt("f", True, sym("f64"), mf)), fk)
        else None
    )
    if al_truthy(ok):
        return bad
    else:
        return cons(sym("cflags-slot11"), bad)

# `acc` with `n` nil elements prepended.
def xa_w13_st_nils(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_w13_st_nils(al_wrap((n - 1)), cons(None, acc))

# W13 scaffolding selftest: check AIR typing, fail-closed parsing, x86-64 MIR
# opcode integration, unknown-opcode rejection, and legacy ABI layout conventions.
# Returns t or raises with the failing labels.
# !caps: (!io !try)
def xa_w13_scaffold_selftest():
    bad = xa_w13_st_be_checks(xa_w13_st_air_checks(None))
    if (bad is None):
        return True
    else:
        raise RuntimeError(("W13-0 scaffold selftest failed: " + format_sexp(reverse(bad))))

# Push every element of `xs` onto `stk` without reversing (order-independent reachability walk).
# local
def xa_air_shake_push_all(xs, stk):
    if pairp(xs):
        return xa_air_shake_push_all(tail(xs), cons(head(xs), stk))
    else:
        return stk

# Push `case` clause bodies onto `stk`, skipping datum keys.
# local
def xa_air_shake_push_case(cls, stk):
    if pairp(cls):
        cl = head(cls)
        return xa_air_shake_push_case(tail(cls), (xa_air_shake_push_all(tail(cl), stk) if pairp(cl) else stk))
    else:
        return stk

# Push `cond` clause forms onto `stk`.
# local
def xa_air_shake_push_cond(cls, stk):
    if pairp(cls):
        cl = head(cls)
        return xa_air_shake_push_cond(tail(cls), (xa_air_shake_push_all(cl, stk) if pairp(cl) else stk))
    else:
        return stk

# Push `let`/`let*` binding RHSs onto `stk` matching `xa-push-mc-rhss`.
# local
def xa_air_shake_push_let_rhss(bnds, stk):
    if pairp(bnds):
        b = head(bnds)
        return xa_air_shake_push_let_rhss(tail(bnds), (cons(nth(1, b), stk) if (pairp(b) and pairp(tail(b))) else stk))
    else:
        return stk

# Fast `!map`-backed reachability scanner caching every checked symbol pointer in `seen` so each distinct symbol
# undergoes `symbol-to-string` and `funs` lookup at most once across the entire module; tail-calls `xa-air-shake-bfs-u`.
# local
# !unique: vis: !map, seen: !map
def xa_air_shake_scan_u(stk, work, funs, vis: dict[Any, Any], seen: dict[Any, Any], stop_at: int):
    if (stk is None):
        return xa_air_shake_bfs_u(work, funs, vis, seen, stop_at)
    else:
        expr = head(stk)
        rem = tail(stk)
        if symbolp(expr):
            if ((expr is None) or (expr in seen)):
                return xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at)
            else:
                nm = symbol_to_string(expr)
                ns: dict[Any, Any] = map_put(seen, expr, True)  # !unique
                if (al_truthy(xa_sb_has_p(nm, funs)) and (not (nm in vis))):
                    return xa_air_shake_scan_u(rem, cons(nm, work), funs, map_put(vis, nm, True), ns, stop_at)
                else:
                    return xa_air_shake_scan_u(rem, work, funs, vis, ns, stop_at)
        elif (not pairp(expr)):
            return xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at)
        else:
            hd = head(expr)
            args = tail(expr)
            if (not symbolp(hd)):
                return xa_air_shake_scan_u(xa_air_shake_push_all(expr, rem), work, funs, vis, seen, stop_at)
            elif (al_eq(hd, sym("quote")) or al_eq(hd, sym("__xa_vec_lit"))):
                return xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at)
            elif (al_eq(hd, sym("__xa_ffi_cb")) and pairp(args) and stringp(head(args))):
                nm = head(args)
                if (al_truthy(xa_sb_has_p(nm, funs)) and (not (nm in vis))):
                    return xa_air_shake_scan_u(rem, cons(nm, work), funs, map_put(vis, nm, True), seen, stop_at)
                else:
                    return xa_air_shake_scan_u(rem, work, funs, vis, seen, stop_at)
            elif al_eq(hd, sym("__xa_uniq")):
                return xa_air_shake_scan_u((cons(nth(1, args), rem) if pairp(tail(args)) else rem), work, funs, vis, seen, stop_at)
            elif al_eq(hd, sym("case")):
                return xa_air_shake_scan_u(cons(head(args), xa_air_shake_push_case(tail(args), rem)), work, funs, vis, seen, stop_at)
            elif (al_eq(hd, sym("let")) or al_eq(hd, sym("let*"))):
                return xa_air_shake_scan_u(xa_air_shake_push_all(tail(args), xa_air_shake_push_let_rhss(head(args), rem)), work, funs, vis, seen, stop_at)
            elif al_eq(hd, sym("mv-let")):
                return xa_air_shake_scan_u(xa_air_shake_push_all(tail(args), rem), work, funs, vis, seen, stop_at)
            elif al_eq(hd, sym("lambda")):
                return xa_air_shake_scan_u(xa_air_shake_push_all(nth(4, xa_parse_lambda_hdr(args)), rem), work, funs, vis, seen, stop_at)
            elif al_eq(hd, sym("cond")):
                return xa_air_shake_scan_u(xa_air_shake_push_cond(args, rem), work, funs, vis, seen, stop_at)
            else:
                s1 = xa_air_shake_push_all(args, rem)
                if ((hd is None) or (hd in seen)):
                    return xa_air_shake_scan_u(s1, work, funs, vis, seen, stop_at)
                else:
                    nm = symbol_to_string(hd)
                    ns: dict[Any, Any] = map_put(seen, hd, True)  # !unique
                    if (al_truthy(xa_sb_has_p(nm, funs)) and (not (nm in vis))):
                        return xa_air_shake_scan_u(s1, cons(nm, work), funs, map_put(vis, nm, True), ns, stop_at)
                    else:
                        return xa_air_shake_scan_u(s1, work, funs, vis, ns, stop_at)

# Seed `names1` then `names2` present in `funs` into `(vis !map)` and `work`, then start scanning `tops`.
# local
# !unique: vis: !map
def xa_air_shake_seed2_u(names1, names2, tops, funs, vis: dict[Any, Any], work, stop_at: int):
    if pairp(names1):
        nm = head(names1)
        if (al_truthy(xa_sb_has_p(nm, funs)) and (not (nm in vis))):
            return xa_air_shake_seed2_u(tail(names1), names2, tops, funs, map_put(vis, nm, True), cons(nm, work), stop_at)
        else:
            return xa_air_shake_seed2_u(tail(names1), names2, tops, funs, vis, work, stop_at)
    elif pairp(names2):
        nm = head(names2)
        if (al_truthy(xa_sb_has_p(nm, funs)) and (not (nm in vis))):
            return xa_air_shake_seed2_u(None, tail(names2), tops, funs, map_put(vis, nm, True), cons(nm, work), stop_at)
        else:
            return xa_air_shake_seed2_u(None, tail(names2), tops, funs, vis, work, stop_at)
    else:
        return xa_air_shake_scan_u(tops, work, funs, vis, {}, stop_at)

# BFS reachability closure over `funs` with early stop when all `stop-at` functions are visited (`stop-at > 0`).
# local
# !unique: vis: !map, seen: !map
def xa_air_shake_bfs_u(work, funs, vis: dict[Any, Any], seen: dict[Any, Any], stop_at: int):
    if ((stop_at > 0) and al_num_eq(al_len(vis), stop_at)):
        return None
    elif (work is None):
        return vis
    else:
        frec = xa_sb_get_val(head(work), funs)
        if (frec is None):
            return xa_air_shake_bfs_u(tail(work), funs, vis, seen, stop_at)
        else:
            return xa_air_shake_scan_u(nth(3, frec), tail(work), funs, vis, seen, stop_at)

# Finish AIR tree-shaking from root lists `roots` and `std-roots` using the symbol-cached `!map` BFS scanner.
# local
def xa_air_shake_finish_u(mod, roots, std_roots):
    funs = xa_cmod_xcmfuns(mod)
    if (funs is None):
        return mod
    else:
        names = xa_cmod_xcmfunord(mod)
        vis = xa_air_shake_seed2_u(std_roots, roots, xa_cmod_xcmtops(mod), funs, {}, None, al_len(funs))
        if (vis is None):
            return mod
        else:
            kept = xa_shake_filter_ord(names, vis, None)
            v = tail(tail(tail(mod)))
            return xa_cmod_with_v(mod, map_put(v, 1, kept))

