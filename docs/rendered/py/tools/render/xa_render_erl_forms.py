# [Alien pure view (python) | 51 fns, 0 structs | 0 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_int(x):  # int: integers unchanged, f64 truncated toward zero, strings parsed leniently (leading space/tab/CR/LF skipped; "12abc" -> 12, "abc" -> 0)
    if type(x) is int: return x
    if type(x) is float:
        if x != x or x == float("inf") or x == float("-inf"): raise ValueError("int of a non-finite float")
        return int(x)
    if type(x) is str:
        i, n = 0, len(x)
        while i < n and x[i] in " \t\n\r": i += 1
        j = i + 1 if i < n and x[i] in "+-" else i
        k = j
        while k < n and "0" <= x[k] <= "9": k += 1
        return int(x[i:k]) if k > j else 0
    raise TypeError("int: unsupported operand")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_vec_get_or(v, i, d):  # negative i counts from the end; out of range returns default
    if not isinstance(v, list): raise TypeError("vec-get-or: expected vec")
    if type(i) is not int: raise TypeError("index must be an integer")
    k = i + len(v) if i < 0 else i
    return v[k] if 0 <= k < len(v) else d
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits
def al_f64_trunc(x):
    import math
    if not math.isfinite(x) or x == 0.0: return x
    r = float(math.trunc(x))
    return -0.0 if (r == 0.0 and x < 0.0) else r

# Render termination `(decreases ...)` measures as indented `% decreases:` comments inside Erlang function bodies.
def xar_erl_render_decreases(decs, env, stbl, acc):
    if (decs is None):
        return bytes_concat(reverse(acc))
    else:
        es, _u = xar_erl_expr(head(decs), env, stbl, None, 0)
        return xar_erl_render_decreases(tail(decs), env, stbl, cons(("    % decreases: " + xar_sanitize_comment(es, None) + "\n"), acc))

# Format parameter type annotations into a comma-separated Erlang `-spec` argument list, defaulting untyped slots to `any()`.
def xar_erl_fmt_spec_params(ptypes, acc):
    if (ptypes is None):
        return string_join(reverse(acc), ", ")
    else:
        return xar_erl_fmt_spec_params(tail(ptypes), cons(("any()" if (head(ptypes) is None) else head(ptypes)), acc))

# Check whether at least one parameter carries a type annotation so `-spec` comments are emitted only when typed.
def xar_erl_has_any_type_p(ptypes):
    if (ptypes is None):
        return None
    elif (not (head(ptypes) is None)):
        return True
    else:
        return xar_erl_has_any_type_p(tail(ptypes))

# Render a `def`/`defun`/`def-`/`defmacro` as an Erlang function clause with docblocks, `-spec` comments, contracts, and `Result` postcondition checks.
def xar_erl_render_defun(form, is_local, is_macro, env0, stbl, doc, annotate):
    _fn_sym, raw_fn, tparams0 = xar_split_fn_hdr(head(tail(form)))
    tparams_all, evars = xar_partition_tparams(tparams0)
    lenvs = xar_t12_len_tparams(form, tparams_all)
    tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None)
    raw_ps = head(tail(tail(form)))
    params = xar_append_fast(
        xar_t15_erl_where_params(head(tail(form))),
        (raw_ps if al_truthy(xar_proper_list_p(raw_ps)) else None)
    )
    rest = tail(tail(tail(form)))
    kw = xar_erl_env_kw(env0)
    cm = xar_erl_env_curmod(env0)
    fn_name = xar_erl_flat_fn_name(raw_fn, cm, kw, stbl)
    mod_ctx = xar_env_to_mod_ctx(xar_env_with_mod(xar_env_empty("py"), cm, xar_erl_env_aliases(env0), xar_erl_env_unqual(env0)))
    tpset = xar_t12_tpset_with_lens((None if (tparams is None) else xar_tparam_strs_to_set(tparams, {})), lenvs)
    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
    stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset)
    ann = (xar_erl_annotate_line(form) if al_truthy(annotate) else "")
    has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body = xar_split_defun_parts_ev(rest, evset)
    ret_ty_expr, has_rpred, rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
    fn_env0 = xar_erl_env_make(
        {},
        {},
        kw,
        cm,
        xar_erl_env_aliases(env0),
        xar_erl_env_unqual(env0),
        xar_erl_env_funs(env0),
        xar_erl_env_vars(env0)
    )
    pnames, ptypes, param_reqs, uniq_ps, env1 = xar_erl_bind_params_ex(params, is_macro, fn_env0, stbl_tp, None, None, None, None)
    reqs = xar_append_fast(param_reqs, reqs0)
    ens = (cons(rpred, ens0) if al_truthy(has_rpred) else ens0)
    ret_ty = (xar_erl_render_type(ret_ty_expr, env1, stbl_tp, tpset) if al_truthy(has_ret) else None)
    uniq_all = (
        xar_append_fast(uniq_ps, [("-> " + str(ret_ty_expr))])
        if (al_truthy(has_ret) and al_truthy(xar_ty_is_unique_p(ret_ty_expr)))
        else uniq_ps
    )
    spec_cmt = (
        ("% -spec " + fn_name + "(" + xar_erl_fmt_spec_params(ptypes, None) + ") -> " + (ret_ty if al_truthy(has_ret) else "any()") + ".\n")
        if (al_truthy(has_ret) or al_truthy(xar_erl_has_any_type_p(ptypes)))
        else ""
    )
    bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(head(tail(form))), None)
    benv = [{}, {}, kw, cm, xar_erl_env_aliases(env0), xar_erl_env_unqual(env0)]
    req_cmt = ((
        ("% requires: " + xar_sanitize_comment(
            xar_bounds_note_in(xar_pascal_tparams(tparams, kw, None), bounds, benv, stbl, kw, "py", None),
            None
        ) + "\n")
        if al_truthy(xar_any_bounds_p(bounds))
        else ""
    ) + xar_t15_erl_where_comment(head(tail(form)), env1, stbl_tp))
    loc_cmt = ("% @macro\n" if al_truthy(is_macro) else ("% local\n" if al_truthy(is_local) else ""))
    cap_s = (xar_fmt_cap_spec(cap_spec) if al_truthy(has_cap) else (string_join(evars, " ") if (not (evars is None)) else None))
    cap_cmt = ("" if (cap_s is None) else ("% !caps: " + xar_sanitize_comment(cap_s, None) + "\n"))
    uniq_cmt = (
        ""
        if (uniq_all is None)
        else ("% !unique: " + xar_sanitize_comment(string_join(uniq_all, ", "), None) + "\n")
    )
    bor_cmt = xar_t21_bor_comment(params, pnames, "% &borrow: ")
    dec_s = xar_erl_render_decreases(decs, env1, stbl_tp, None)
    req_lines, u1 = xar_erl_render_asserts(reqs, "requires", env1, stbl_tp, None)
    env2 = xar_erl_env_with_used(env1, u1)
    req_pfx = ("" if (req_lines is None) else (string_join(req_lines, ",\n") + ",\n"))
    if (ens is None):
        bstr, _u2 = xar_erl_render_body(body, env2, stbl_tp, True, 1)
        return (ann + doc + loc_cmt + cap_cmt + uniq_cmt + bor_cmt + req_cmt + spec_cmt + fn_name + "(" + string_join(pnames, ", ") + ") ->\n" + dec_s + req_pfx + "    " + bstr + ".\n\n")
    else:
        rvar, env3 = xar_erl_fresh_tmp("Result", env2)
        bstr, u2 = xar_erl_render_body(body, env3, stbl_tp, None, 1)
        ens_env = xar_erl_env_make(
            map_put(xar_erl_env_rmap(env3), "result", rvar),
            u2,
            kw,
            cm,
            xar_erl_env_aliases(env3),
            xar_erl_env_unqual(env3),
            xar_erl_env_funs(env3),
            xar_erl_env_vars(env3)
        )
        ens_lines, _u3 = xar_erl_render_asserts(ens, "ensures", ens_env, stbl_tp, None)
        return (ann + doc + loc_cmt + cap_cmt + uniq_cmt + bor_cmt + req_cmt + spec_cmt + fn_name + "(" + string_join(pnames, ", ") + ") ->\n" + dec_s + req_pfx + "    " + rvar + " = " + bstr + ",\n" + string_join(ens_lines, ",\n") + ",\n" + "    " + rvar + ".\n\n")

# Struct -> -record(name, {f1, f2}). + non-colliding make_/p/getter/with_ helpers
# Collect `(raw-field-str . mangled-field-atom)` pairs so getters/updaters derive names from raw
# Alien field spellings while record patterns match the mangled Erlang field atoms.
def xar_erl_struct_field_pairs(fields, kw, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        fsym, _ht, _ty = xar_split_typed_item(head(fields))
        raw = str(fsym)
        return xar_erl_struct_field_pairs(tail(fields), kw, cons(cons(raw, xar_erl_atom_ident(raw, kw)), acc))

# Extract the mangled Erlang field atom list from `(raw . atom)` struct field pairs.
def xar_erl_pair_cdrs(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xar_erl_pair_cdrs(tail(ps), cons(tail(head(ps)), acc))

# Build deduplicated Erlang constructor variable names and `field = Var` record initializer pairs from
# a struct's field atoms so distinct fields like `a-1` and `a1` never collide in the head pattern.
def xar_erl_struct_ctor_args(fatoms, used, acc_v, acc_p):
    if (fatoms is None):
        return (reverse(acc_v), reverse(acc_p))
    else:
        fa = head(fatoms)
        base = xar_erl_var_base(fa)
        vn = (xar_erl_fresh_var_loop(base, 1, used) if (base in used) else base)
        return xar_erl_struct_ctor_args(tail(fatoms), map_put(used, vn, True), cons(vn, acc_v), cons((fa + " = " + vn), acc_p))

# Emit non-colliding per-field record getter and functional-update (`with_`) helper functions for an
# Erlang `-record`, deriving function names from raw Alien field names and threading `seen`.
def xar_erl_struct_field_helpers(rname, sraw, curmod, fentries, kw, stbl, seen, acc):
    if (fentries is None):
        return (bytes_concat(reverse(acc)), seen)
    else:
        fraw = head(head(fentries))
        fa = tail(head(fentries))
        gfn = xar_erl_flat_fn_name((sraw + "-" + fraw), curmod, kw, stbl)
        wfn = xar_erl_flat_fn_name((sraw + "-with-" + fraw), curmod, kw, stbl)
        gkey = ("__def_" + gfn + "/1")
        wkey = ("__def_" + wfn + "/2")
        has_g = al_bool((gkey in seen))
        gline = ("" if al_truthy(has_g) else (gfn + "(#" + rname + "{" + fa + " = Val}) -> Val.\n"))
        seen1 = (seen if al_truthy(has_g) else map_put(seen, gkey, True))
        has_w = al_bool((wkey in seen1))
        wline = ("" if al_truthy(has_w) else (wfn + "(Rec, Val) -> Rec#" + rname + "{" + fa + " = Val}.\n"))
        seen2 = (seen1 if al_truthy(has_w) else map_put(seen1, wkey, True))
        return xar_erl_struct_field_helpers(rname, sraw, curmod, tail(fentries), kw, stbl, seen2, cons((gline + wline), acc))

# Render `(struct ...)` / `(defstruct ...)` as an Erlang `-record(...)` declaration plus non-colliding
# `make_*`, `*_p`, getter, and updater helpers (giving a field named `p` priority over `s_p/1` as in Alien).
def xar_erl_render_struct(form, env, stbl, doc, annotate):
    _ssym, sname_raw, tparams0 = xar_split_type_hdr(head(tail(form)))
    tparams, _evs = xar_partition_tparams(tparams0)
    kw = xar_erl_env_kw(env)
    cm = xar_erl_env_curmod(env)
    rname = xar_erl_flat_fn_name(sname_raw, cm, kw, stbl)
    mod_ctx = xar_env_to_mod_ctx(xar_env_with_mod(xar_env_empty("py"), cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env)))
    tpset = xar_tparam_strs_to_set(tparams, {})
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0)
    fields = xar_struct_fields_ctx(form, stbl_tp, tpset, mod_ctx)
    fentries = xar_erl_struct_field_pairs(fields, kw, None)
    fatoms = xar_erl_pair_cdrs(fentries, None)
    ann = (xar_erl_annotate_line(form) if al_truthy(annotate) else "")
    rec_decl = (ann + doc + "-record(" + rname + ", {" + string_join(fatoms, ", ") + "}).\n\n")
    funs = xar_erl_env_funs(env)
    nfields = xar_proper_list_len(fatoms)
    mk_fn = xar_erl_flat_fn_name(("make-" + sname_raw), cm, kw, stbl)
    p_fn = xar_erl_flat_fn_name((sname_raw + "-p"), cm, kw, stbl)
    mk_key = ("__def_" + mk_fn + "/" + str(nfields))
    p_key = ("__def_" + p_fn + "/1")
    vargs, fpairs = xar_erl_struct_ctor_args(fatoms, {}, None, None)
    has_mk = al_bool((mk_key in funs))
    mk_line = (
        ""
        if al_truthy(has_mk)
        else (mk_fn + "(" + string_join(vargs, ", ") + ") -> #" + rname + "{" + string_join(fpairs, ", ") + "}.\n")
    )
    seen1 = (funs if al_truthy(has_mk) else map_put(funs, mk_key, True))
    flines, seen2 = xar_erl_struct_field_helpers(rname, sname_raw, cm, fentries, kw, stbl, seen1, None)
    has_p = al_bool((p_key in seen2))
    p_line = ("" if al_truthy(has_p) else (p_fn + "(X) -> is_record(X, " + rname + ").\n"))
    seen3 = (seen2 if al_truthy(has_p) else map_put(seen2, p_key, True))
    hblock = (mk_line + p_line + flines)
    return (rec_decl, ("" if al_num_eq(al_len(hblock), 0) else (hblock + "\n")), seen3)

# Data ADT -> tagged tuple -type comment/spec
def xar_erl_data_var_type(v, env, stbl, tpset):
    kw = xar_erl_env_kw(env)
    if symbolp(v):
        return ("{" + xar_erl_adt_tag(str(v), kw) + "}")
    elif (not pairp(v)):
        return "any()"
    else:
        vraw = str(head(v))
        tag = xar_erl_adt_tag(vraw, kw)
        ftys = xar_erl_data_field_types(tail(v), env, stbl, tpset, None)
        if (ftys is None):
            return ("{" + tag + "}")
        else:
            return ("{" + tag + ", " + string_join(ftys, ", ") + "}")

# Render the field types of an ADT variant into Erlang Dialyzer type strings, defaulting untyped fields to `any()`.
def xar_erl_data_field_types(fields, env, stbl, tpset, acc):
    if (not pairp(fields)):
        return reverse(acc)
    else:
        _fsym, has_ty, ty = xar_split_typed_item(head(fields))
        return xar_erl_data_field_types(tail(fields), env, stbl, tpset, cons((xar_erl_render_type(ty, env, stbl, tpset) if al_truthy(has_ty) else "any()"), acc))

# Render all variants of a `(data ...)` sum type into `{tag, ...}` Erlang tagged-tuple type expressions.
def xar_erl_data_variants_types(vs, env, stbl, tpset, acc):
    if (not pairp(vs)):
        return reverse(acc)
    else:
        return xar_erl_data_variants_types(tail(vs), env, stbl, tpset, cons(xar_erl_data_var_type(head(vs), env, stbl, tpset), acc))

# Convert generic type parameter names into Erlang capitalized type variables for `%% -type` comments.
def xar_erl_tparams_vars(tps, acc):
    if (tps is None):
        return reverse(acc)
    else:
        return xar_erl_tparams_vars(tail(tps), cons(xar_erl_tvar_name(head(tps)), acc))

# Render an algebraic `(data ...)` type as a `%% -type name(Params) :: {tag, ...} | ...` tagged-tuple specification comment.
def xar_erl_render_data(form, env, stbl, doc, annotate):
    _tsym, tname_raw, tparams0 = xar_split_type_hdr(head(tail(form)))
    tparams, _evs = xar_partition_tparams(tparams0)
    kw = xar_erl_env_kw(env)
    cm = xar_erl_env_curmod(env)
    tatom = xar_erl_flat_fn_name(tname_raw, cm, kw, stbl)
    tpset = xar_tparam_strs_to_set(tparams, {})
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0)
    tvars = xar_erl_tparams_vars(tparams, None)
    vstrs = xar_erl_data_variants_types(tail(tail(form)), env, stbl_tp, tpset, None)
    ann = (xar_erl_annotate_line(form) if al_truthy(annotate) else "")
    rhs = ("none()" if (vstrs is None) else string_join(vstrs, " | "))
    return (ann + doc + "%% -type " + tatom + "(" + string_join(tvars, ", ") + ") :: " + rhs + ".\n\n")

# Recognize Alien primitive/container names that translate directly to built-in Erlang Dialyzer types.
def xar_erl_prim_type_p(nm):
    return (
        al_equal(nm, "i64") or
        (
            al_equal(nm, "int") or
            (
                al_equal(nm, "fixnum") or
                (
                    al_equal(nm, "num") or
                    (
                        al_equal(nm, "f64") or
                        (
                            al_equal(nm, "float") or
                            (
                                al_equal(nm, "bool") or
                                (
                                    al_equal(nm, "boolean") or
                                    (
                                        al_equal(nm, "str") or
                                        (
                                            al_equal(nm, "string") or
                                            (
                                                al_equal(nm, "slice") or
                                                (
                                                    al_equal(nm, "sym") or
                                                    (
                                                        al_equal(nm, "symbol") or
                                                        (
                                                            al_equal(nm, "pid") or
                                                            (
                                                                al_equal(nm, "any") or
                                                                (
                                                                    al_equal(nm, "val") or
                                                                    (
                                                                        al_equal(nm, "t") or
                                                                        (
                                                                            al_equal(nm, "f64-vec") or
                                                                            (
                                                                                al_equal(nm, "f32-vec") or
                                                                                (
                                                                                    al_equal(nm, "i64-vec") or
                                                                                    (
                                                                                        al_equal(nm, "i32-vec") or
                                                                                        (
                                                                                            al_equal(nm, "u8-vec") or
                                                                                            (
                                                                                                al_equal(nm, "list") or
                                                                                                (
                                                                                                    al_equal(nm, "vec") or
                                                                                                    (
                                                                                                        al_equal(nm, "vector") or
                                                                                                        (
                                                                                                            al_equal(nm, "pvec") or
                                                                                                            (
                                                                                                                al_equal(nm, "map") or
                                                                                                                (al_equal(nm, "pair") or (al_equal(nm, "tuple") or al_equal(nm, "future")))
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

# Return the set of built-in Erlang `name/arity` type keys that must not be redefined by user `-type` attributes.
def xar_erl_builtin_type_set():
    return xar_list_to_set(
        [
            "integer/0",
            "string/0",
            "list/0",
            "list/1",
            "map/0",
            "boolean/0",
            "term/0",
            "number/0",
            "node/0",
            "timeout/0",
            "byte/0",
            "char/0",
            "any/0",
            "none/0",
            "tuple/0",
            "atom/0",
            "float/0",
            "binary/0",
            "bitstring/0",
            "pid/0",
            "port/0",
            "reference/0",
            "function/0",
            "fun/0",
            "iolist/0",
            "iodata/0",
            "module/0",
            "mfa/0",
            "arity/0",
            "identifier/0",
            "no_return/0",
            "pos_integer/0",
            "neg_integer/0",
            "non_neg_integer/0",
            "nonempty_list/0",
            "nonempty_list/1",
            "maybe_improper_list/0",
            "maybe_improper_list/2",
            "nonempty_improper_list/2",
            "nonempty_maybe_improper_list/0",
            "nonempty_maybe_improper_list/2",
            "nonempty_string/0",
            "nonempty_binary/0",
            "nonempty_bitstring/0",
            "nil/0",
            "dynamic/0"
        ]
    )

# Check whether a list of type parameter names contains duplicate Erlang variable spellings.
def xar_erl_tparams_dup_p(tps, seen):
    if (tps is None):
        return None
    else:
        v = xar_erl_tvar_name(head(tps))
        if (v in seen):
            return True
        else:
            return xar_erl_tparams_dup_p(tail(tps), map_put(seen, v, True))

# Check whether a lowercased type parameter occurs anywhere inside a proper list of Alien type expressions.
def xar_erl_tvar_used_list_p(tp, xs):
    if (xs is None):
        return None
    elif pairp(xs):
        if al_truthy(xar_erl_tvar_used_p(tp, head(xs))):
            return True
        else:
            return xar_erl_tvar_used_list_p(tp, tail(xs))
    else:
        return None

# Check whether a lowercased type parameter is actually emitted by `xar-erl-render-type` for `ty`, matching its exact arity rules so unused Erlang `-type` params get `_`-prefixed.
def xar_erl_tvar_used_p(tp, ty):
    if al_truthy(xar_t15_record_p(ty)):
        return xar_t15_erl_record_tvar_used_p(tp, ty)
    elif al_truthy(xar_t18b_dyn_type_p(ty)):
        return None
    elif symbolp(ty):
        _isb, nm = xar_strip_bang(string_downcase(str(ty)))
        return al_equal(nm, tp)
    elif (pairp(ty) and symbolp(head(ty))):
        _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        args = tail(ty)
        if (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "pvec") or al_equal(hn, "?")):
            return (xar_erl_tvar_used_p(tp, head(args)) if pairp(args) else None)
        elif al_truthy(xar_str_eq2(hn, "map", "pair")):
            return al_or(
                (xar_erl_tvar_used_p(tp, head(args)) if pairp(args) else None),
                lambda: (
                    (xar_erl_tvar_used_p(tp, head(tail(args))) if pairp(tail(args)) else None)
                    if pairp(args)
                    else None
                )
            )
        elif al_truthy(xar_str_eq2(hn, "values", "tuple")):
            return (xar_erl_tvar_used_list_p(tp, args) if al_truthy(xar_proper_list_p(args)) else None)
        elif al_equal(hn, "future"):
            return None
        elif al_truthy(xar_str_eq2(hn, "fn", "function")):
            return al_or(
                (
                    (xar_erl_tvar_used_list_p(tp, head(args)) if al_truthy(xar_proper_list_p(head(args))) else None)
                    if pairp(args)
                    else None
                ),
                lambda: (
                    (xar_erl_tvar_used_p(tp, head(tail(args))) if pairp(tail(args)) else None)
                    if pairp(args)
                    else None
                )
            )
        elif al_equal(hn, "struct"):
            return (
                (xar_erl_tvar_used_p(tp, head(args)) if (tail(args) is None) else None)
                if pairp(args)
                else None
            )
        elif al_equal(hn, "or"):
            return (xar_erl_tvar_used_list_p(tp, args) if al_truthy(xar_proper_list_p(args)) else None)
        elif al_equal(hn, "pid"):
            return None
        else:
            return (xar_erl_tvar_used_list_p(tp, args) if al_truthy(xar_proper_list_p(args)) else None)
    else:
        return None

# Format generic type parameters for an Erlang `-type` header, mapping bare `_` to `_V` and prefixing `_` on parameters unused in the RHS so `erlc` accepts them.
def xar_erl_alias_tparams_vars(tps, ty, acc):
    if (tps is None):
        return reverse(acc)
    else:
        tp = head(tps)
        v0 = xar_erl_tvar_name(tp)
        v = (
            v0
            if (al_truthy(xar_erl_tvar_used_p(tp, ty)) or ((al_len(v0) > 0) and al_num_eq(al_at(v0, 0), 95)))
            else ("_" + v0)
        )
        return xar_erl_alias_tparams_vars(tail(tps), ty, cons(v, acc))

# Validate that every type expression in a list is safe to emit inside a real Erlang `-type` attribute.
def xar_erl_type_safe_list_p(xs, env, stbl, tpset, safe_set):
    if (xs is None):
        return True
    elif pairp(xs):
        if al_truthy(xar_erl_type_safe_p(head(xs), env, stbl, tpset, safe_set)):
            return xar_erl_type_safe_list_p(tail(xs), env, stbl, tpset, safe_set)
        else:
            return None
    else:
        return None

# Check whether an Alien type expression references only built-in Erlang types, scoped type vars, and declared safe `-type` aliases.
def xar_erl_type_safe_p(ty, env, stbl, tpset, safe_set):
    if al_truthy(xar_t15_record_p(ty)):
        return xar_t15_erl_record_safe_p(ty, env, stbl, tpset, safe_set)
    elif al_truthy(xar_t18b_dyn_type_p(ty)):
        return True
    elif al_truthy(xar_t15_projection_trait(ty, stbl)):
        return True
    elif symbolp(ty):
        isb, nm = xar_strip_bang(string_downcase(str(ty)))
        raw_sym = (al_sub(str(ty), 1, al_len(str(ty))) if al_truthy(isb) else str(ty))
        if ((not (tpset is None)) and (nm in tpset)):
            return True
        elif al_truthy(xar_erl_prim_type_p(nm)):
            return True
        else:
            tatom, is_rem = xar_erl_resolve_type_atom(raw_sym, env, stbl)
            return (al_bool((not al_truthy(is_rem))) and al_bool(((tatom + "/0") in safe_set)))
    elif (pairp(ty) and symbolp(head(ty))):
        isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        args = tail(ty)
        raw_hd = (al_sub(str(head(ty)), 1, al_len(str(head(ty)))) if al_truthy(isb) else str(head(ty)))
        if (al_equal(hn, "list") or al_equal(hn, "vec") or al_equal(hn, "pvec") or al_equal(hn, "?")):
            if pairp(args):
                return xar_erl_type_safe_p(head(args), env, stbl, tpset, safe_set)
            else:
                return True
        elif al_truthy(xar_str_eq2(hn, "map", "pair")):
            return (
                (
                    xar_erl_type_safe_p(head(tail(args)), env, stbl, tpset, safe_set)
                    if (pairp(args) and pairp(tail(args)))
                    else True
                )
                if al_truthy((xar_erl_type_safe_p(head(args), env, stbl, tpset, safe_set) if pairp(args) else True))
                else None
            )
        elif al_truthy(xar_str_eq2(hn, "values", "tuple")):
            return (
                xar_erl_type_safe_list_p(args, env, stbl, tpset, safe_set)
                if al_truthy(xar_proper_list_p(args))
                else None
            )
        elif al_equal(hn, "future"):
            return True
        elif al_truthy(xar_str_eq2(hn, "fn", "function")):
            return (
                (
                    xar_erl_type_safe_p(head(tail(args)), env, stbl, tpset, safe_set)
                    if (pairp(args) and pairp(tail(args)))
                    else True
                )
                if al_truthy((
                    xar_erl_type_safe_list_p(head(args), env, stbl, tpset, safe_set)
                    if (pairp(args) and al_truthy(xar_proper_list_p(head(args))))
                    else True
                ))
                else None
            )
        elif al_equal(hn, "struct"):
            if (pairp(args) and (tail(args) is None)):
                return xar_erl_type_safe_p(head(args), env, stbl, tpset, safe_set)
            else:
                return True
        elif al_equal(hn, "or"):
            return (
                xar_erl_type_safe_list_p(args, env, stbl, tpset, safe_set)
                if al_truthy(xar_proper_list_p(args))
                else None
            )
        elif al_equal(hn, "pid"):
            return True
        elif al_truthy(xar_prim_vec_head_p(hn)):
            return al_bool((xar_prim_vec_len(args) >= 0))
        else:
            tatom, is_rem = xar_erl_resolve_type_atom(raw_hd, env, stbl)
            vargs = xar_strip_eff_type_args(args, string_downcase(str(head(ty))), stbl, xar_env_to_mod_ctx(env))
            n = xar_proper_list_len(vargs)
            return (
                (
                    (
                        xar_erl_type_safe_list_p(vargs, env, stbl, tpset, safe_set)
                        if ((tatom + "/" + str(n)) in safe_set)
                        else None
                    )
                    if (n >= 0)
                    else None
                )
                if (not al_truthy(is_rem))
                else None
            )
    else:
        return True

# Collect all `(type ...)` alias declarations across top-level and module forms, skipping duplicates and built-in Erlang type keys.
def xar_erl_collect_type_aliases_loop(forms, env, stbl, pos_pfx, idx, builtins, seen, acc):
    if (forms is None):
        return (reverse(acc), seen)
    else:
        f = head(forms)
        rem = tail(forms)
        nidx = al_wrap((idx + 1))
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc)
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            if al_equal(hn, "import"):
                return xar_erl_collect_type_aliases_loop(rem, xar_erl_env_apply_import(env, f, stbl), stbl, pos_pfx, nidx, builtins, seen, acc)
            elif (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                mlow = string_downcase(str(head(tail(f))))
                cpfx = (("m:" + str(idx) + ":") if al_equal(pos_pfx, "t:") else (pos_pfx + str(idx) + ":"))
                menv = xar_erl_env_with_mod(env, mlow, {}, {})
                sub_entries, seen1 = xar_erl_collect_type_aliases_loop(tail(tail(f)), menv, stbl, cpfx, 0, builtins, seen, None)
                return xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen1, xar_rev_append(sub_entries, acc))
            elif ((al_equal(hn, "type") or al_equal(hn, "newtype")) and
                (flen >= 3) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _tsym, traw, tparams0 = xar_split_type_hdr(head(tail(f)))
                tparams, _evs = xar_partition_tparams(tparams0)
                kw = xar_erl_env_kw(env)
                cm = xar_erl_env_curmod(env)
                tatom = xar_erl_flat_fn_name(traw, cm, kw, stbl)
                arity = xar_proper_list_len(tparams)
                ta_key = (tatom + "/" + str(arity))
                pos_key = (pos_pfx + str(idx))
                dup_tp = xar_erl_tparams_dup_p(tparams, {})
                raw_tgt = head(tail(tail(f)))
                tgt = (
                    (lambda bc, _a: bc)(*(xar_t21a_unwrap_base(raw_tgt, stbl, xar_env_to_mod_ctx(env))))
                    if al_equal(hn, "newtype")
                    else raw_tgt
                )
                if (al_truthy(dup_tp) or (ta_key in seen) or (ta_key in builtins)):
                    return xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc)
                else:
                    return xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, map_put(seen, ta_key, True), cons([ta_key, pos_key, tparams, tgt, env, tparams0], acc))
            else:
                return xar_erl_collect_type_aliases_loop(rem, env, stbl, pos_pfx, nidx, builtins, seen, acc)

# Run one filtering pass over collected Erlang type aliases, retaining only those whose RHS is `erlc`-safe under `safe-set`.
def xar_erl_filter_safe_once(entries, stbl, safe_set, next_set, dropped):
    if (entries is None):
        return (next_set, dropped)
    else:
        e = head(entries)
        ta_key = al_at(e, 0)
        tparams = al_at(e, 2)
        target = al_at(e, 3)
        eenv = al_at(e, 4)
        tparams0 = (al_at(e, 5) if (al_len(e) > 5) else tparams)
        if (not (ta_key in safe_set)):
            return xar_erl_filter_safe_once(tail(entries), stbl, safe_set, next_set, dropped)
        else:
            tpset = (None if (tparams is None) else xar_tparam_strs_to_set(tparams, {}))
            stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0)
            if al_truthy(xar_erl_type_safe_p(target, eenv, stbl_tp, tpset, safe_set)):
                return xar_erl_filter_safe_once(tail(entries), stbl, safe_set, map_put(next_set, ta_key, True), dropped)
            else:
                return xar_erl_filter_safe_once(tail(entries), stbl, safe_set, next_set, True)

# Compute the greatest fixed point of mutually `erlc`-safe Erlang `-type` aliases.
def xar_erl_compute_safe_types(entries, stbl, safe_set):
    next_set, dropped = xar_erl_filter_safe_once(entries, stbl, safe_set, {}, None)
    if al_truthy(dropped):
        return xar_erl_compute_safe_types(entries, stbl, next_set)
    else:
        return next_set

# Extract positional keys and ordered `atom/arity` export entries for all `erlc`-safe Erlang type aliases.
def xar_erl_finalize_safe_types(entries, safe_set, safe_pos, exp_acc):
    if (entries is None):
        return (safe_pos, reverse(exp_acc))
    else:
        e = head(entries)
        ta_key = al_at(e, 0)
        pos_key = al_at(e, 1)
        if (ta_key in safe_set):
            return xar_erl_finalize_safe_types(tail(entries), safe_set, map_put(safe_pos, pos_key, True), cons(ta_key, exp_acc))
        else:
            return xar_erl_finalize_safe_types(tail(entries), safe_set, safe_pos, exp_acc)

# Render a `(type Alias Target)` or `(type (Alias tp1 ...) Target)` form as a real Erlang `-type` attribute when `erlc`-safe, or a `%% -type` comment otherwise.
def xar_erl_render_type_alias(form, env, stbl, doc, annotate, pos_key):
    _tsym, tname_raw, tparams0 = xar_split_type_hdr(head(tail(form)))
    tparams, _evs = xar_partition_tparams(tparams0)
    target_ty = head(tail(tail(form)))
    kw = xar_erl_env_kw(env)
    cm = xar_erl_env_curmod(env)
    tatom = xar_erl_flat_fn_name(tname_raw, cm, kw, stbl)
    tpset = (None if (tparams is None) else xar_tparam_strs_to_set(tparams, {}))
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams0)
    tvars = xar_erl_alias_tparams_vars(tparams, target_ty, None)
    rhs = xar_erl_render_type(target_ty, env, stbl_tp, tpset)
    ann = (xar_erl_annotate_line(form) if al_truthy(annotate) else "")
    note = (
        ("% " + xar_t12_refine_note(target_ty) + "\n")
        if al_truthy(xar_t12_refine_p(target_ty, stbl, xar_env_to_mod_ctx(env)))
        else ""
    )
    spos = (None if (stbl is None) else stbl.get("__erl_safe_pos"))
    pfx = ("-type " if ((not (spos is None)) and (pos_key in spos)) else "%% -type ")
    return (ann + doc + note + pfx + tatom + "(" + string_join(tvars, ", ") + ") :: " + rhs + ".\n\n")

# Apply (import ...) to Erlang env
def xar_erl_env_apply_import(env, f, stbl):
    if (not (pairp(tail(f)) and symbolp(head(tail(f))))):
        return env
    else:
        tm = string_downcase(str(head(tail(f))))
        has_al, alias, has_on, onlys = xar_parse_import_opts(tail(tail(f)), None, None, None, None)
        apfx = (string_downcase(str(alias)) if al_truthy(has_al) else tm)
        al1 = map_put(xar_erl_env_aliases(env), apfx, tm)
        uq0 = xar_erl_env_unqual(env)
        uq1 = (xar_env_add_only(uq0, tm, onlys) if (al_truthy(has_on) and al_truthy(xar_proper_list_p(onlys))) else (uq0 if al_truthy(has_al) else (
            lambda exp_all:
                (
                    lambda exps:
                        (
                            xar_env_add_keys(uq0, tm, map_keys(exps))
                            if ((not al_truthy(exp_all)) and (not (exps is None)))
                            else (
                                lambda defs:
                                    (uq0 if (defs is None) else xar_env_add_keys(uq0, tm, map_keys(defs)))
                            )((None if (stbl is None) else stbl.get(("__mod_defs_" + tm))))
                        )
                )((None if (stbl is None) else stbl.get(("__mod_exps_" + tm))))
        )((None if (stbl is None) else stbl.get(("__mod_exp_all_" + tm))))))
        return xar_erl_env_with_mod(env, xar_erl_env_curmod(env), al1, uq1)

# Top-level walk collecting records, type specs, functions, and stray expressions with positional docblocks and recursive `pos-pfx` keys.
def xar_erl_render_forms_loop(forms, env, stbl, docs, doc_pfx, pos_pfx, idx, annotate, rec_acc, type_acc, fn_acc, top_acc):
    if (forms is None):
        return (rec_acc, type_acc, fn_acc, top_acc)
    else:
        f = head(forms)
        rem = tail(forms)
        nidx = al_wrap((idx + 1))
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, fn_acc, cons(f, top_acc))
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            doc = xar_render_docblock_for(f, docs, doc_pfx, idx, "erl")
            if ((flen >= 3) and
                (((al_equal(hn, "def") or
                            al_equal(hn, "defun") or
                            al_equal(hn, "def-") or
                            al_equal(hn, "defun-local")) and
                        al_truthy(xar_fn_hdr_p(head(tail(f))))) or
                    (al_equal(hn, "defmacro") and symbolp(head(tail(f)))))):
                code = xar_erl_render_defun(f, xar_str_eq2(hn, "def-", "defun-local"), al_equal(hn, "defmacro"), env, stbl, doc, annotate)
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            elif (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) and
                (flen >= 2) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                rdecl, hcode, funs2 = xar_erl_render_struct(f, env, stbl, doc, annotate)
                env2 = xar_erl_env_make(
                    xar_erl_env_rmap(env),
                    xar_erl_env_used(env),
                    xar_erl_env_kw(env),
                    xar_erl_env_curmod(env),
                    xar_erl_env_aliases(env),
                    xar_erl_env_unqual(env),
                    funs2,
                    xar_erl_env_vars(env)
                )
                return xar_erl_render_forms_loop(rem, env2, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, cons(rdecl, rec_acc), type_acc, (fn_acc if al_num_eq(al_len(hcode), 0) else cons(hcode, fn_acc)), top_acc)
            elif (al_equal(hn, "data") and
                (flen >= 2) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                tdecl = xar_erl_render_data(f, env, stbl, doc, annotate)
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, cons(tdecl, type_acc), fn_acc, top_acc)
            elif (al_equal(hn, "type") and
                (flen >= 3) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                tdecl = xar_erl_render_type_alias(f, env, stbl, doc, annotate, (pos_pfx + str(idx)))
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, cons(tdecl, type_acc), fn_acc, top_acc)
            elif al_truthy(xar_t21a_newtype_form_p(f)):
                tdecl = xar_t21a_render_erl_decl(f, env, stbl, doc, annotate, (pos_pfx + str(idx)))
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, cons(tdecl, type_acc), fn_acc, top_acc)
            elif (al_equal(hn, "defvar") and (flen >= 2) and symbolp(head(tail(f)))):
                raw = str(head(tail(f)))
                kw = xar_erl_env_kw(env)
                cm = xar_erl_env_curmod(env)
                vfn = xar_erl_flat_fn_name(raw, cm, kw, stbl)
                init = (head(tail(tail(f))) if (flen >= 3) else None)
                ann = (xar_erl_annotate_line(f) if al_truthy(annotate) else "")
                istr, _u = xar_erl_expr(init, env, stbl, True, 1)
                code = (ann + vfn + "() ->\n    " + istr + ".\n\n")
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            elif al_truthy(xar_trait_form_p(f)):
                tdecl = xar_erl_render_trait(f, env, stbl, doc, annotate)
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, cons(tdecl, type_acc), fn_acc, top_acc)
            elif al_truthy(xar_impl_form_p(f)):
                code = xar_erl_render_impl(f, env, stbl, doc, annotate)
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            elif al_equal(hn, "export"):
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, fn_acc, top_acc)
            elif al_equal(hn, "extern-c"):
                code = (doc + xar_render_extern_c(f, xar_env_empty_s("erl", stbl), "erl"))
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            elif al_equal(hn, "export-c"):
                code = (doc + xar_render_export_c(f, xar_env_empty_s("erl", stbl), "erl"))
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, cons(code, fn_acc), top_acc)
            elif al_equal(hn, "import"):
                env2 = xar_erl_env_apply_import(env, f, stbl)
                return xar_erl_render_forms_loop(rem, env2, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, fn_acc, top_acc)
            elif (al_equal(hn, "module") and (flen >= 2) and symbolp(head(tail(f)))):
                mraw = str(head(tail(f)))
                mlow = string_downcase(mraw)
                cpfx = (("m:" + str(idx) + ":") if al_equal(doc_pfx, "t:") else "")
                pcpfx = (("m:" + str(idx) + ":") if al_equal(pos_pfx, "t:") else (pos_pfx + str(idx) + ":"))
                mhdr = (doc + "% module " + xar_sanitize_comment(mraw, None) + "\n\n")
                menv = xar_erl_env_with_mod(env, mlow, {}, {})
                r1, t1, f1, top1 = xar_erl_render_forms_loop(tail(tail(f)), menv, stbl, docs, cpfx, pcpfx, 0, annotate, rec_acc, type_acc, cons(mhdr, fn_acc), top_acc)
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, r1, t1, f1, top1)
            else:
                return xar_erl_render_forms_loop(rem, env, stbl, docs, doc_pfx, pos_pfx, nidx, annotate, rec_acc, type_acc, fn_acc, cons(f, top_acc))

# Scan rendered Erlang code for referenced `al_*` helpers and close transitive helper dependencies (`al_assert` -> `al_truthy`, `al_f64` -> `al_int`).
def xar_erl_helpers_used(body):
    u0 = xar_list_to_set(xar_helpers_used_loop(xar_erl_helper_names(), body, None))
    u1 = (map_put(u0, "al_truthy", True) if ("al_assert" in u0) else u0)
    u2 = (map_put(u1, "al_int", True) if ("al_f64" in u1) else u1)
    return u2

# Emit minimal Erlang definitions for only the `al_*` Alien semantics helper functions referenced in the rendered module.
def xar_erl_render_helpers(body):
    used = xar_erl_helpers_used(body)
    if (map_keys(used) is None):
        return ""
    else:
        return ("%% Alien semantics helpers\n\n" + xar_cge_m_prelude(
            used,
            "al_truthy"(
                "al_truthy(nil) -> false;\n",
                "al_truthy(false) -> false;\n",
                "al_truthy(_) -> true.\n\n"
            ),
            "al_assert"(
                "al_assert(Cond, Kind) ->\n",
                "    case al_truthy(Cond) of\n",
                "        true -> ok;\n",
                "        false -> erlang:error({contract_failed, Kind})\n",
                "    end.\n\n"
            ),
            "al_div"(
                "al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n",
                "    Q = A div B,\n",
                "    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of\n",
                "        true -> Q - 1;\n",
                "        false -> Q\n",
                "    end;\n",
                "al_div(A, B) when is_float(A), is_float(B) ->\n",
                "    A / B.\n\n"
            ),
            "al_mod"(
                "al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n",
                "    M = A rem B,\n",
                "    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of\n",
                "        true -> M + B;\n",
                "        false -> M\n",
                "    end.\n\n"
            ),
            "al_wrap"(
                "al_wrap(X) when is_integer(X) ->\n",
                "    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).\n\n"
            ),
            "al_equal"("al_equal(A, B) -> A =:= B.\n\n"),
            "al_eq"("al_eq(A, B) -> A =:= B.\n\n"),
            "al_vec"("al_vec(Xs) -> {al_vec, Xs}.\n\n"),
            "al_at"(
                "al_at(nil, _) -> nil;\n",
                "al_at({al_vec, L}, I) ->\n",
                "    Len = length(L),\n",
                "    K = case I < 0 of true -> Len + I; false -> I end,\n",
                "    lists:nth(K + 1, L);\n",
                "al_at(L, I) when is_list(L) ->\n",
                "    Len = length(L),\n",
                "    K = case I < 0 of true -> Len + I; false -> I end,\n",
                "    lists:nth(K + 1, L).\n\n"
            ),
            "al_map_get_or"(
                "al_map_get_or(M, K, D) when is_map(M) ->\n",
                "    case maps:find(K, M) of\n",
                "        {ok, V} -> V;\n",
                "        error -> D\n",
                "    end;\n",
                "al_map_get_or(_, _, _) -> erlang:error(badarg).\n\n"
            ),
            "al_map_fold"(
                "al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->\n",
                "    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);\n",
                "al_map_fold(_, _, _) -> erlang:error(badarg).\n\n"
            ),
            "al_vec_get_or"(
                "al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->\n",
                "    Len = length(L),\n",
                "    K = case I < 0 of true -> Len + I; false -> I end,\n",
                "    case K >= 0 andalso K < Len of\n",
                "        true -> lists:nth(K + 1, L);\n",
                "        false -> D\n",
                "    end;\n",
                "al_vec_get_or(_, _, _) -> erlang:error(badarg).\n\n"
            ),
            "al_list_head_or"(
                "al_list_head_or(nil, D) -> D;\n",
                "al_list_head_or([], D) -> D;\n",
                "al_list_head_or([H | _], _) -> H;\n",
                "al_list_head_or(_, _) -> erlang:error(badarg).\n\n"
            ),
            "al_try_parse_lisp"(
                "al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);\n",
                "al_try_parse_lisp(_) -> erlang:error(badarg).\n\n"
            ),
            "al_put"(
                "al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);\n",
                "al_put({al_vec, L}, I, V) ->\n",
                "    Len = length(L),\n",
                "    K = case I < 0 of true -> Len + I; false -> I end,\n",
                "    {Prefix, [_ | Suffix]} = lists:split(K, L),\n",
                "    {al_vec, Prefix ++ [V | Suffix]}.\n\n"
            ),
            "al_len"(
                "al_len(nil) -> 0;\n",
                "al_len({al_vec, L}) -> length(L);\n",
                "al_len(M) when is_map(M) -> map_size(M);\n",
                "al_len(L) when is_list(L) -> length(L);\n",
                "al_len(B) when is_binary(B) -> byte_size(B).\n\n"
            ),
            "al_sub"(
                "al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};\n",
                "al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).\n\n"
            ),
            "al_nth"(
                "al_nth(I, L) when is_list(L), I >= 0 ->\n",
                "    case I < length(L) of\n",
                "        true -> lists:nth(I + 1, L);\n",
                "        false -> nil\n",
                "    end;\n",
                "al_nth(_, _) -> nil.\n\n"
            ),
            "al_cons"("al_cons(H, nil) -> [H];\n", "al_cons(H, T) -> [H | T].\n\n"),
            "al_car"("al_car([H | _]) -> H;\n", "al_car(_) -> nil.\n\n"),
            "al_cdr"("al_cdr([_ | T]) -> T;\n", "al_cdr(_) -> nil.\n\n"),
            "al_str"(
                "al_str(X) when is_integer(X) -> integer_to_list(X);\n",
                "al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);\n",
                "al_str(X) when is_atom(X) -> atom_to_list(X);\n",
                "al_str(X) when is_list(X) -> X;\n",
                "al_str(X) -> lists:flatten(io_lib:format(\"~p\", [X])).\n\n"
            ),
            "al_int"(
                "al_int(X) when is_integer(X) -> X;\n",
                "al_int(X) when is_float(X) -> trunc(X);\n",
                "al_int(S) when is_list(S) ->\n",
                "    case string:to_integer(string:trim(S, leading)) of\n",
                "        {N, _} when is_integer(N) -> N;\n",
                "        _ -> 0\n",
                "    end.\n\n"
            ),
            "al_f64"(
                "al_f64(X) when is_float(X) -> X;\n",
                "al_f64(X) when is_integer(X) ->\n",
                "    try float(X)\n",
                "    catch\n",
                "        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;\n",
                "        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end\n",
                "    end;\n",
                "al_f64(S) when is_list(S) ->\n",
                "    case string:to_float(S) of\n",
                "        {F, _} when is_float(F) -> F;\n",
                "        _ -> al_f64(al_int(S))\n",
                "    end.\n\n"
            ),
            "al_f64_trunc"(
                "al_f64_trunc(X) when X == 0.0 -> X;\n",
                "al_f64_trunc(X) when X < 0.0 -> math:ceil(X);\n",
                "al_f64_trunc(X) -> math:floor(X).\n\n"
            ),
            "al_sym"("al_sym(S) when is_list(S) -> list_to_atom(S);\n", "al_sym(A) when is_atom(A) -> A.\n\n"),
            "al_vec_sum"(
                "al_vec_sum({al_vec, L}) -> lists:sum(L);\n",
                "al_vec_sum(L) when is_list(L) -> lists:sum(L).\n\n"
            ),
            "al_apply"("al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).\n\n"),
            "al_future"(
                "al_future(Thunk) ->\n",
                "    Ref = make_ref(),\n",
                "    Parent = self(),\n",
                "    spawn(fun() -> Parent ! {Ref, Thunk()} end),\n",
                "    {al_future, Ref}.\n\n"
            ),
            "al_force"("al_force({al_future, Ref}) ->\n", "    receive {Ref, Val} -> Val end.\n\n"),
            "al_try"(
                "al_try(Thunk) ->\n",
                "    try {al_vec, [ok, Thunk()]}\n",
                "    catch _:Reason -> {al_vec, [err, Reason]}\n",
                "    end.\n\n"
            ),
            "al_while"(
                "al_while(Cond, Body) ->\n",
                "    case Cond() of\n",
                "        true -> Body(), al_while(Cond, Body);\n",
                "        false -> nil\n",
                "    end.\n\n"
            ),
            "al_pairp"("al_pairp([_ | _]) -> true;\n", "al_pairp(_) -> false.\n\n"),
            "al_null"("al_null(nil) -> true;\n", "al_null([]) -> true;\n", "al_null(_) -> false.\n\n"),
            "al_vecp"("al_vecp({al_vec, _}) -> true;\n", "al_vecp(_) -> false.\n\n"),
            "al_futurep"("al_futurep({al_future, _}) -> true;\n", "al_futurep(_) -> false.\n\n")
        ))

# Render the parameter types of a trait method header for an Erlang callback comment.
def xar_erl_trait_ptys(params, env, stbl, tpset, acc: XarStrlist) -> str:
    if (not pairp(params)):
        return string_join(reverse(acc), ", ")
    else:
        _ps, has_ty, ty = xar_split_typed_item(head(params))
        return xar_erl_trait_ptys(tail(params), env, stbl, tpset, cons((xar_erl_render_type(ty, env, stbl, tpset) if al_truthy(has_ty) else "any()"), acc))

# Emit one `-callback` comment per trait method, the Erlang reading of the contract each impl meets.
def xar_erl_trait_callbacks(ms, env, stbl, kw, tpset, acc: XarStrlist) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        return xar_erl_trait_callbacks(tail(ms), env, stbl, kw, tpset, cons(
            ("% -callback " + xar_erl_flat_fn_name(mraw, xar_erl_env_curmod(env), kw, stbl) + "(" + xar_erl_trait_ptys(params, env, stbl, tpset, None) + ") -> " + (xar_erl_render_type(ret, env, stbl, tpset) if al_truthy(has_ret) else "any()") + ".\n"),
            acc
        ))

# Render a Wave-T9C trait in Erlang: a commented callback block with supertrait and default notes,
# since the dispatch itself is resolved before any Erlang code exists.
def xar_erl_render_trait(f, env, stbl, doc, annotate):
    if al_truthy(xar_t15_trait_p(f)):
        return xar_t15_erl_render_trait(f, env, stbl, doc, annotate)
    else:
        traw, tyvar = xar_trait_hdr(f)
        kw = xar_erl_env_kw(env)
        cm = xar_erl_env_curmod(env)
        tkey = xar_resolve_trait_key_raw(traw, cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env), stbl)
        tbase = al_map_get_or(stbl, ("__trait_pascal_" + tkey), xar_trait_key_base(tkey, stbl))
        tname = (
            (xar_erl_mod_atom(cm, kw) + "__" + tbase)
            if ((not (cm is None)) and (not al_truthy(xar_erl_is_single_mod_p(cm, stbl))))
            else tbase
        )
        tpset = (None if al_equal(tyvar, "") else xar_tparam_strs_to_set([tyvar], {}))
        stbl_tp = xar_stbl_with_tpset(stbl, tpset)
        ann = (xar_erl_annotate_line(f) if al_truthy(annotate) else "")
        return (doc + ann + "% " + xar_sanitize_comment(xar_trait_note(tname), None) + "\n" + xar_t18b_trait_eff_comment(f, "% ") + xar_erl_trait_supers_note(f, tname, stbl) + xar_erl_trait_callbacks(xar_trait_methods(f), env, stbl_tp, kw, tpset, None) + xar_erl_trait_defaults_note(f, kw, stbl) + "\n")

# Comment recording a trait's supertraits: every impl of the trait also implements each of them.
def xar_erl_trait_supers_note(f, tname: str, stbl) -> str:
    sups = xar_map_list(
        xar_trait_super_raws(f),
        (lambda r: al_map_get_or(stbl, ("__trait_pascal_" + string_downcase(r)), r))
    )
    if (sups is None):
        return ""
    else:
        return ("% Supertraits: " + string_join(sups, ", ") + " (every " + tname + " impl also implements each).\n")

# Comment marking a trait's default methods as optional callbacks and naming the shared default
# function an impl that omits one falls back to.
def xar_erl_trait_defaults_note(f, kw, stbl) -> str:
    ds = xar_trait_defaults(f)
    if (ds is None):
        return ""
    else:
        traw, _tv = xar_trait_hdr(f)
        tlow = string_downcase(traw)
        arity = (lambda d: str(xar_proper_list_len(xar_strip_rest_marker(head(tail(tail(d))), None))))
        opts = xar_map_list(
            ds,
            (lambda d: (xar_erl_flat_fn_name(str(head(tail(d))), None, kw, stbl) + "/" + arity(d)))
        )
        dfl = xar_map_list(
            ds,
            (lambda d: (xar_erl_flat_fn_name(
                str(xar_trait_default_ref(f, string_downcase(str(head(tail(d)))))),
                None,
                kw,
                stbl
            ) + "/" + arity(d)))
        )
        return ("% -optional_callbacks([" + string_join(opts, ", ") + "]).\n" + "% Defaults: an impl omitting a method falls back to " + string_join(dfl, ", ") + ".\n")

# Append an Erlang first-element guard on `{al_vec, L}` containers so `(vec i64 4)` and
# `(f64-vec 4)` stay disjoint regardless of impl declaration order.
def xar_erl_vec_elem_guard(base: str, vn: str, elem: str) -> str:
    if al_equal(elem, "f64"):
        return (base + ", (element(2, " + vn + ") =:= [] orelse is_float(hd(element(2, " + vn + "))))")
    elif al_equal(elem, "i64"):
        return (base + ", (element(2, " + vn + ") =:= [] orelse is_integer(hd(element(2, " + vn + "))))")
    elif al_equal(elem, "bool"):
        return (base + ", (element(2, " + vn + ") =:= [] orelse is_boolean(hd(element(2, " + vn + "))) orelse hd(element(2, " + vn + ")) =:= nil)")
    elif al_equal(elem, "str"):
        return (base + ", (element(2, " + vn + ") =:= [] orelse is_list(hd(element(2, " + vn + "))))")
    else:
        return base

# Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
# ADT key in `stbl` using Erlang's module scope, aliases, and unqualified imports.
def xar_erl_impl_resolve_tkey(tlab: str, env, stbl):
    if ((stbl is None) or al_num_eq(al_len(tlab), 0)):
        return None
    else:
        n = al_len(tlab)
        sl = xar_last_slash_loop(tlab, 0, n, -1)
        if ((sl > 0) and (al_wrap((sl + 1)) < n)):
            pfx = string_downcase(al_sub(tlab, 0, sl))
            meml = string_downcase(al_sub(tlab, al_wrap((sl + 1)), n))
            al = (None if (env is None) else xar_erl_env_aliases(env))
            tm = (pfx if (al is None) else al_map_get_or(al, pfx, pfx))
            qk = (tm + "/" + meml)
            if ((("__is_struct_" + qk) in stbl) or (("__adt_vraws_" + qk) in stbl)):
                return qk
            else:
                return None
        else:
            cm = (None if (env is None) else xar_erl_env_curmod(env))
            uq = (None if (env is None) else xar_erl_env_unqual(env))
            tm = (None if (uq is None) else uq.get(tlab))
            ck = (None if (cm is None) else (cm + "/" + tlab))
            uk = (None if (tm is None) else (tm + "/" + tlab))
            if ((not (ck is None)) and ((("__is_struct_" + ck) in stbl) or (("__adt_vraws_" + ck) in stbl))):
                return ck
            elif ((not (uk is None)) and ((("__is_struct_" + uk) in stbl) or (("__adt_vraws_" + uk) in stbl))):
                return uk
            elif ((("__is_struct_" + tlab) in stbl) or (("__adt_vraws_" + tlab) in stbl)):
                return tlab
            else:
                return None

# Build `element(1, X) =:= <tag>` disjuncts for every variant of an Erlang ADT tuple guard.
def xar_erl_adt_tag_checks(vraws, vn: str, kw, acc):
    if (not pairp(vraws)):
        return reverse(acc)
    else:
        tag = xar_erl_adt_tag(head(vraws), kw)
        return xar_erl_adt_tag_checks(tail(vraws), vn, kw, cons(("element(1, " + vn + ") =:= " + tag), acc))

# Compute the Erlang record atom for a resolved struct key (`point` or `m/point`).
def xar_erl_struct_key_atom(tkey: str, kw, stbl) -> str:
    sl = xar_last_slash_loop(tkey, 0, al_len(tkey), -1)
    if ((sl > 0) and
        (al_wrap((sl + 1)) < al_len(tkey)) and
        al_truthy(xar_mod_has_type_p(al_sub(tkey, 0, sl), al_sub(tkey, al_wrap((sl + 1)), al_len(tkey)), stbl))):
        return xar_erl_flat_fn_name(al_sub(tkey, al_wrap((sl + 1)), al_len(tkey)), al_sub(tkey, 0, sl), kw, stbl)
    else:
        return xar_erl_flat_fn_name(tkey, None, kw, stbl)

# Erlang guard testing one impl's concrete type (including primitives, nil-inclusive booleans,
# non-boolean symbols, structs, ADTs, `{al_vec, L}` vectors, and length-indexed vectors), or `""`
# when the type has no cheap guard and becomes the catch-all.
def xar_erl_type_guard(ty, vn: str, env, stbl) -> str:
    tlab = xar_ty_head_label(ty)
    vlen = xar_ty_sized_len(ty)
    elem = xar_ty_elem_head(ty)
    kw = (None if (env is None) else xar_erl_env_kw(env))
    tkey = xar_erl_impl_resolve_tkey(tlab, env, stbl)
    vraws = (None if (tkey is None) else stbl.get(("__adt_vraws_" + tkey)))
    is_struct = (al_bool((not (tkey is None))) and al_bool((("__is_struct_" + tkey) in stbl)))
    if al_truthy(xar_str_eq2(tlab, "i64", "int")):
        return ("is_integer(" + vn + ")")
    elif al_truthy(xar_str_eq2(tlab, "num", "number")):
        return ("is_number(" + vn + ")")
    elif al_equal(tlab, "f64"):
        return ("is_float(" + vn + ")")
    elif al_equal(tlab, "bool"):
        return ("(is_boolean(" + vn + ") orelse " + vn + " =:= nil)")
    elif (al_equal(tlab, "f64-vec") or al_equal(tlab, "f32-vec")):
        base = ("is_tuple(" + vn + "), tuple_size(" + vn + ") =:= 2, element(1, " + vn + ") =:= al_vec, is_list(element(2, " + vn + "))")
        lchk = ((", length(element(2, " + vn + ")) =:= " + str(vlen)) if (vlen >= 0) else "")
        return xar_erl_vec_elem_guard((base + lchk), vn, "f64")
    elif (al_equal(tlab, "i64-vec") or al_equal(tlab, "i32-vec") or al_equal(tlab, "u8-vec")):
        base = ("is_tuple(" + vn + "), tuple_size(" + vn + ") =:= 2, element(1, " + vn + ") =:= al_vec, is_list(element(2, " + vn + "))")
        lchk = ((", length(element(2, " + vn + ")) =:= " + str(vlen)) if (vlen >= 0) else "")
        return xar_erl_vec_elem_guard((base + lchk), vn, "i64")
    elif (al_equal(tlab, "vec") or al_equal(tlab, "pvec")):
        base = ("is_tuple(" + vn + "), tuple_size(" + vn + ") =:= 2, element(1, " + vn + ") =:= al_vec, is_list(element(2, " + vn + "))")
        lchk = ((", length(element(2, " + vn + ")) =:= " + str(vlen)) if (vlen >= 0) else "")
        return xar_erl_vec_elem_guard((base + lchk), vn, elem)
    elif (al_equal(tlab, "str") or al_equal(tlab, "list")):
        return ("is_list(" + vn + ")")
    elif al_equal(tlab, "sym"):
        return ("is_atom(" + vn + ") andalso not is_boolean(" + vn + ") andalso " + vn + " =/= nil")
    elif al_equal(tlab, "map"):
        return ("is_map(" + vn + ")")
    elif al_truthy(is_struct):
        rname = xar_erl_struct_key_atom(tkey, kw, stbl)
        return ("is_tuple(" + vn + "), tuple_size(" + vn + ") >= 1, element(1, " + vn + ") =:= " + rname)
    elif (not (vraws is None)):
        chks = xar_erl_adt_tag_checks(vraws, vn, kw, None)
        if (chks is None):
            return ""
        elif (tail(chks) is None):
            return ("is_tuple(" + vn + "), tuple_size(" + vn + ") >= 1, " + head(chks))
        else:
            return ("is_tuple(" + vn + "), tuple_size(" + vn + ") >= 1, (" + string_join(chks, " orelse ") + ")")
    else:
        return ""

# Split Erlang impl records into those with a guard and those without, resolving each impl's target
# type in its own module scope so the unguarded catch-all lands last.
def xar_erl_split_guarded(recs, vn: str, env, stbl, acc_g, acc_u):
    if (recs is None):
        return (reverse(acc_g), reverse(acc_u))
    else:
        rec = head(recs)
        ienv = xar_erl_env_with_mod(env, xar_impl_rec_mod(rec), xar_impl_rec_al(rec), xar_impl_rec_uq(rec))
        _tr, ty = xar_impl_hdr(xar_impl_rec_form(rec))
        if al_num_eq(al_len(xar_erl_type_guard(ty, vn, ienv, stbl)), 0):
            return xar_erl_split_guarded(tail(recs), vn, env, stbl, acc_g, cons(rec, acc_u))
        else:
            return xar_erl_split_guarded(tail(recs), vn, env, stbl, cons(rec, acc_g), acc_u)

# Order Erlang dispatch impl records: every guarded clause first (a `num` impl after the `int`/`i64`/`f64`
# impls it subsumes), then the single catch-all clause.
def xar_erl_order_impls(recs, vn: str, env, stbl):
    g, u = xar_erl_split_guarded(recs, vn, env, stbl, None, None)
    g2 = xar_num_impls_last(
        g,
        (lambda r: (lambda _tr, ty: xar_ty_head_label(ty))(*(xar_impl_hdr(xar_impl_rec_form(r)))))
    )
    if (u is None):
        return g2
    else:
        return xar_append_fast(g2, [head(u)])

# Erlang variable names of a parameter list, the arguments a dispatch clause threads through.
def xar_erl_param_vars(params, acc: XarStrlist) -> XarStrlist:
    if (not pairp(params)):
        return reverse(acc)
    else:
        psym, _ht, _ty = xar_split_typed_item(head(params))
        return xar_erl_param_vars(tail(params), cons(xar_erl_var_base(str(psym)), acc))

# Emit the guarded clauses of an Erlang trait-method dispatcher, resolving each impl record's guard
# and helper function in that impl's own module scope.
def xar_erl_dispatch_clauses(nm: str, tkey: str, mlow: str, recs, vars: XarStrlist, vn: str, env, kw, stbl, acc: XarStrlist) -> str:
    if (recs is None):
        return bytes_concat(reverse(acc))
    else:
        rec = head(recs)
        f = xar_impl_rec_form(rec)
        imod = xar_impl_rec_mod(rec)
        ienv = xar_erl_env_with_mod(env, imod, xar_impl_rec_al(rec), xar_impl_rec_uq(rec))
        _traw, ty = xar_impl_hdr(f)
        last = al_bool((tail(recs) is None))
        g = ("" if al_truthy(last) else xar_erl_type_guard(ty, vn, ienv, stbl))
        call = (xar_erl_flat_fn_name((xar_impl_base_raw_in(tkey, imod, ty) + "-" + mlow), imod, kw, stbl) + "(" + string_join(vars, ", ") + ")")
        head_2 = (nm + "(" + string_join(vars, ", ") + ")" + ("" if al_num_eq(al_len(g), 0) else (" when " + g)) + " ->\n    " + call + (".\n\n" if al_truthy(last) else ";\n"))
        return xar_erl_dispatch_clauses(nm, tkey, mlow, tail(recs), vars, vn, env, kw, stbl, cons(head_2, acc))

# Render the Erlang dispatchers of a trait's multi-impl methods under the trait's declaring module.
def xar_erl_trait_dispatchers(mlows, tkey: str, recs, env, stbl, acc: XarStrlist) -> str:
    if (mlows is None):
        return bytes_concat(reverse(acc))
    else:
        mlow = head(mlows)
        tmod = xar_trait_key_mod(tkey, stbl)
        kw = xar_erl_env_kw(env)
        defs = xar_filter(recs, (lambda r: xar_impl_has_member_p(xar_impl_rec_form(r), mlow)))
        return xar_erl_trait_dispatchers(tail(mlows), tkey, recs, env, stbl, (
            acc
            if ((defs is None) or
                (tail(defs) is None) or
                (not al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl))))
            else (
                lambda d:
                    (
                        lambda params, _hr, _rt:
                            (
                                lambda vars:
                                    (
                                        lambda didx:
                                            (
                                                lambda vn:
                                                    (
                                                        lambda ordered:
                                                            cons(
                                                                ("% " + xar_sanitize_comment(
                                                                    ("Alien resolves trait method " + mlow + " statically; this view dispatches on the implementing argument."),
                                                                    None
                                                                ) + "\n" + xar_erl_dispatch_clauses(xar_erl_flat_fn_name(mlow, tmod, kw, stbl), tkey, mlow, ordered, vars, (("X" if (vars is None) else head(vars)) if al_equal(vn, "") else vn), env, kw, stbl, None)),
                                                                acc
                                                            )
                                                    )(([head(defs)] if al_equal(vn, "") else xar_erl_order_impls(defs, vn, env, stbl)))
                                            )(("" if ((didx < 0) or (didx >= xar_proper_list_len(vars))) else nth(didx, vars)))
                                    )(xar_trait_dispatch_idx(mlow, xar_trait_form_of(tkey, stbl)))
                            )(xar_erl_param_vars(params, None))
                    )(*(xar_def_sig_parts(d)))
            )(head(xar_filter(
                    xar_impl_members(xar_impl_rec_form(head(defs))),
                    (lambda m: al_equal(string_downcase(xar_impl_member_name(m)), mlow))
                )))
        ))

# Render every definition one impl expands to with the ordinary Erlang function renderer.
def xar_erl_render_impl_defs(ds, env, stbl, annotate, acc: XarStrlist) -> str:
    if (ds is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_erl_render_impl_defs(tail(ds), env, stbl, annotate, cons(
            xar_erl_render_defun(head(ds), None, None, env, stbl, "", (al_bool((not al_truthy(xar_erl_stub_def_p(head(ds), stbl)))) if al_truthy(annotate) else None)),
            acc
        ))

# True when an expanded impl member is a synthesized default stub (named after one of its impl's
# inherited defaults), which `--annotate` must not present as user source.
def xar_erl_stub_def_p(d, stbl) -> bool:
    nm = string_downcase(xar_impl_member_name(d))
    return al_map_get_or(({} if (stbl is None) else stbl), ("__stub_def_" + nm), None)

# Render a Wave-T9C impl in Erlang: the per-impl functions in their own module plus, at the trait's
# last impl, the monomorphic forwarders under the trait's declaring module.
def xar_erl_render_impl(f, env, stbl, doc, annotate):
    if al_truthy(xar_t15_impl_p(f, env, stbl)):
        cm = xar_erl_env_curmod(env)
        tkey = xar_resolve_trait_key_raw(
            str(xar_t15_impl_trait(f)),
            cm,
            xar_erl_env_aliases(env),
            xar_erl_env_unqual(env),
            stbl
        )
        recs = xar_trait_impl_recs(tkey, stbl)
        ddisp = (
            xar_t18b_erl_dyn_dispatchers(tkey, recs, env, stbl)
            if al_truthy(xar_impl_is_last_rec_p(f, cm, recs))
            else ""
        )
        return (xar_t15_erl_render_impl(f, env, stbl, doc, annotate) + ddisp)
    else:
        traw, ty = xar_impl_hdr(f)
        cm = xar_erl_env_curmod(env)
        kw = xar_erl_env_kw(env)
        tkey = xar_resolve_trait_key_raw(traw, cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env), stbl)
        tmod = xar_trait_key_mod(tkey, stbl)
        tbase = al_map_get_or(stbl, ("__trait_pascal_" + tkey), xar_trait_key_base(tkey, stbl))
        tname = (
            (xar_erl_mod_atom(tmod, kw) + "__" + tbase)
            if ((not (tmod is None)) and (not al_truthy(xar_erl_is_single_mod_p(tmod, stbl))))
            else tbase
        )
        recs = xar_trait_impl_recs(tkey, stbl)
        impls = xar_trait_impls(tkey, stbl)
        is_last = xar_impl_is_last_rec_p(f, cm, recs)
        ann = (xar_erl_annotate_line(f) if al_truthy(annotate) else "")
        mems = xar_impl_renamed_members_in(f, tkey, cm)
        fwds = (xar_trait_forwarder_defs(tkey, stbl) if al_truthy(is_last) else None)
        fwd_env = xar_erl_env_with_mod(env, tmod, xar_erl_env_aliases(env), xar_erl_env_unqual(env))
        disp = (
            xar_erl_trait_dispatchers(xar_trait_method_lows(xar_trait_form_of(tkey, stbl), impls), tkey, recs, env, stbl, None)
            if al_truthy(is_last)
            else ""
        )
        ddisp = (xar_t18b_erl_dyn_dispatchers(tkey, recs, env, stbl) if al_truthy(is_last) else "")
        return (doc + ann + "% " + xar_sanitize_comment(("Alien impl (" + tname + " " + xar_ty_expr_label(ty) + ")"), None) + "\n" + xar_erl_render_impl_defs(mems, env, stbl, annotate, None) + xar_erl_render_impl_defs(fwds, fwd_env, stbl, annotate, None) + disp + ddisp)

# Full Erlang rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling,
# single-module naming, records, functions, `al_toplevel/0`, and selective (and checked `num`) helpers.
def xar_render_erl_program_docs(forms0, annotate, cases, docs):
    r = (
        lambda forms, info:
            (
                lambda stats:
                    (
                        lambda df:
                            (
                                lambda st:
                                    (
                                        lambda ef:
                                            (
                                                lambda kw:
                                                    (
                                                        lambda smod:
                                                            (
                                                                lambda stbl0:
                                                                    (
                                                                        lambda stbl:
                                                                            (
                                                                                lambda mod_name:
                                                                                    (
                                                                                        lambda eff:
                                                                                            (
                                                                                                lambda banner:
                                                                                                    (
                                                                                                        lambda funs, vars, exps:
                                                                                                            (
                                                                                                                lambda env0:
                                                                                                                    (
                                                                                                                        lambda ta_entries, ta_seen:
                                                                                                                            (
                                                                                                                                lambda safe_keys:
                                                                                                                                    (
                                                                                                                                        lambda safe_pos, exp_types:
                                                                                                                                            (
                                                                                                                                                lambda stbl2:
                                                                                                                                                    (
                                                                                                                                                        lambda rec_acc, type_acc, fn_acc, top_acc:
                                                                                                                                                            (
                                                                                                                                                                lambda top_exprs:
                                                                                                                                                                    (
                                                                                                                                                                        lambda top_fn:
                                                                                                                                                                            (
                                                                                                                                                                                lambda exps_all:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda exp_type_line:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda mod_hdr:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda rec_str:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda type_str:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda fn_str:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda helper_str:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda out:
                                                                                                                                                                                                                                            [out, df, st, ef, xar_count_lines(out)]
                                                                                                                                                                                                                                    )(xar_go_fix_utf8((banner + mod_hdr + rec_str + type_str + fn_str + helper_str)))
                                                                                                                                                                                                                            )((xar_erl_render_helpers(fn_str) + xar_t11_erl_num_helpers(info) + xar_t21_erl_prelude(fn_str)))
                                                                                                                                                                                                                    )((bytes_concat(reverse(fn_acc)) + top_fn))
                                                                                                                                                                                                            )(bytes_concat(reverse(type_acc)))
                                                                                                                                                                                                    )(bytes_concat(reverse(rec_acc)))
                                                                                                                                                                                            )(("-module(" + mod_name + ").\n" + (
                                                                                                                                                                                                    "-export([]).\n"
                                                                                                                                                                                                    if (exps_all is None)
                                                                                                                                                                                                    else ("-export([" + string_join(exps_all, ", ") + "]).\n")
                                                                                                                                                                                                ) + exp_type_line + "\n"))
                                                                                                                                                                                    )(("" if (exp_types is None) else ("-export_type([" + string_join(exp_types, ", ") + "]).\n")))
                                                                                                                                                                            )((exps if (top_exprs is None) else xar_append_fast(exps, ["al_toplevel/0"])))
                                                                                                                                                                    )((
                                                                                                                                                                            ""
                                                                                                                                                                            if (top_exprs is None)
                                                                                                                                                                            else (
                                                                                                                                                                                lambda tb, _u:
                                                                                                                                                                                    ("al_toplevel() ->\n    " + tb + ".\n\n")
                                                                                                                                                                            )(*(xar_erl_render_body(top_exprs, env0, stbl2, True, 1)))
                                                                                                                                                                        ))
                                                                                                                                                            )(reverse(top_acc))
                                                                                                                                                    )(*(xar_erl_render_forms_loop(forms, env0, stbl2, docs, "t:", "t:", 0, annotate, None, None, None, None)))
                                                                                                                                            )(map_put(stbl, "__erl_safe_pos", safe_pos))
                                                                                                                                    )(*(xar_erl_finalize_safe_types(ta_entries, safe_keys, {}, None)))
                                                                                                                            )(xar_erl_compute_safe_types(ta_entries, stbl, ta_seen))
                                                                                                                    )(*(xar_erl_collect_type_aliases_loop(forms, env0, stbl, "t:", 0, xar_erl_builtin_type_set(), {}, None)))
                                                                                                            )(xar_erl_env_make({}, {}, kw, None, {}, {}, funs, vars))
                                                                                                    )(*(xar_erl_collect_funs_loop(forms, None, xar_mod_ctx_empty(None), kw, stbl, {}, {}, None, {})))
                                                                                            )(("% [Alien pure view (erlang) | " + str(df) + " fns, " + str(st) + " structs | " + str(ef) + " effectful]\n" + ("" if (eff is None) else ("% effects: " + eff + "\n"))))
                                                                                    )(xar_format_effects(stats))
                                                                            )(("alien_mod" if (smod is None) else xar_erl_mod_atom(smod, kw)))
                                                                    )((stbl0 if (smod is None) else map_put(stbl0, "__erl_single_mod", smod)))
                                                            )(map_put(al_at(stats, 7), "__kw_erl", kw))
                                                    )(xar_erl_single_mod(forms))
                                            )(xar_erl_build_mangle(forms, al_at(stats, 7)))
                                    )(al_at(stats, 2))
                            )(al_at(stats, 1))
                    )(al_at(stats, 0))
            )(xar_prescan_with_cases(forms, cases))
    )(*(xar_t11_prepare(forms0, "erl")))
    return (al_at(r, 0), al_at(r, 1), al_at(r, 2), al_at(r, 3), al_at(r, 4))

# Render parsed Alien forms to Erlang without raw-source docblocks.
def xar_render_erl_program(forms, annotate, cases):
    return xar_render_erl_program_docs(forms, annotate, cases, {})

