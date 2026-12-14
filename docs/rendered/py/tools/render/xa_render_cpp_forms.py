# [Alien pure view (python) | 113 fns, 0 structs | 0 effectful]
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
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Compile a `(vec ...)` match pattern into a C++20 `al_is_vec` + length check conjoined with element predicates.
def xar_cpp_pat_vec(pats, idx, n, scrut, env, stbl, acc):
    if (not pairp(pats)):
        hdr = ("al_is_vec(" + scrut + ") && (al_len(" + scrut + ") == " + xar_cpp_int_lit(n) + ")")
        return ("(" + string_join(cons(hdr, reverse(acc)), " && ") + ")")
    else:
        return xar_cpp_pat_vec(tail(pats), al_wrap((idx + 1)), n, scrut, env, stbl, cons(xar_cpp_pat_cond(head(pats), ("al_at_c<" + str(idx) + ">(" + scrut + ")"), env, stbl), acc))

# Check whether a C++20 scrutinee variable has a known static `std::variant` ADT type owning variant `hn`.
def xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl):
    if (stbl is None):
        return None
    else:
        ak, _bk, _m, _tm = xar_resolve_adt_var(hn, env, stbl)
        adt_tname = (None if (ak is None) else stbl.get(("__cpp_vowner_" + ak)))
        lt = stbl.get(("__cpp_ltype_" + scrut))
        return (
            (
                (xar_cpp_type_matches_p(lt, adt_tname) if (not (("__cpp_single_" + ak) in stbl)) else None)
                if stringp(lt)
                else None
            )
            if stringp(adt_tname)
            else None
        )

# Format a C++20 field access over a pointer `v->field` or value `v.field`.
def xar_cpp_field_access(base, is_ptr, raw_field, kw):
    return (base + ("->" if al_truthy(is_ptr) else ".") + xar_cpp_sanitize_ident(raw_field, kw))

# Test whether field `raw-field` on struct/variant `hn` was boxed in `AlBox<T>` during prescan.
def xar_cpp_pat_field_boxed_p(hn, raw_field, env, stbl):
    if ((stbl is None) or (hn is None)):
        return None
    else:
        bx = stbl.get("__cpp_acc_boxed")
        if (bx is None):
            return None
        else:
            flow = string_downcase(raw_field)
            cm = xar_env_curmod(env)
            tmod, mem = xar_resolve_mod_sym(hn, True, env, stbl)
            base = (
                (tmod + "/" + string_downcase(mem) + "-" + flow)
                if (not (tmod is None))
                else (string_downcase(hn) + "-" + flow)
            )
            cm_key = (None if ((not (tmod is None)) or (cm is None)) else (cm + "/" + base))
            return (al_bool((base in bx)) or (al_bool((not (cm_key is None))) and al_bool((cm_key in bx))))

# Compile struct/ADT pattern sub-patterns into C++20 field predicates over a bound pointer or direct struct.
def xar_cpp_pat_struct_fields_direct(fields, args, base, is_ptr, env, stbl, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return reverse(acc)
    else:
        facc = xar_cpp_field_access(base, is_ptr, str(head(fields)), xar_cpp_stbl_kw(stbl))
        sub = xar_cpp_pat_cond(head(args), facc, env, stbl)
        return xar_cpp_pat_struct_fields_direct(tail(fields), tail(args), base, is_ptr, env, stbl, (acc if al_equal(sub, "true") else cons(sub, acc)))

# Compile a nested struct/ADT variant pattern into a C++20 `al_get_if<T>` predicate conjoined with field predicates.
def xar_cpp_pat_struct(hn, fields, args, scrut, env, stbl):
    kw = xar_cpp_stbl_kw(stbl)
    sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw)
    is_single = xar_cpp_single_adt_p(hn, env, stbl)
    direct = (xar_cpp_scrut_is_struct_p(scrut, sname, stbl) if al_truthy(is_single) else None)
    use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl)
    get_expr = (
        ("std::get_if<" + sname + ">(&" + scrut + ")")
        if al_truthy(use_std)
        else ("al_get_if<" + sname + ">(" + scrut + ")")
    )
    hdr = ("true" if al_truthy(direct) else ("(" + get_expr + " != nullptr)"))
    base = (scrut if al_truthy(direct) else ("(*" + get_expr + ")"))
    subs = xar_cpp_pat_struct_fields_direct(fields, args, base, None, env, stbl, None)
    if (subs is None):
        return hdr
    elif al_truthy(direct):
        if (tail(subs) is None):
            return head(subs)
        else:
            return ("(" + string_join(subs, " && ") + ")")
    else:
        return ("(" + string_join(cons(hdr, subs), " && ") + ")")

# Compile a quoted literal pattern into a C++20 equality test.
def xar_cpp_pat_quote_eq(q, scrut):
    if (q is None):
        return ("al_is_null(" + scrut + ")")
    elif al_eq(q, True):
        return ("al_eq(" + scrut + ", true)")
    elif (numberp(q) or al_truthy(xar_finite_f64_p(q)) or stringp(q) or symbolp(q)):
        return ("al_eq(" + scrut + ", " + xar_cpp_render_quote(q) + ")")
    else:
        return ("al_equal(" + scrut + ", " + xar_cpp_render_quote(q) + ")")

# Compile a single Alien `match` pattern into a C++20 boolean predicate expression over `scrut`, using `al_eq` for literal arms.
def xar_cpp_pat_cond(pat, scrut, env, stbl):
    null_fn = (
        "al_list_empty("
        if ((not (stbl is None)) and al_truthy(stbl.get(("__cpp_is_list_" + scrut))))
        else "al_is_null("
    )
    if (pat is None):
        return (null_fn + scrut + ")")
    elif al_eq(pat, True):
        return ("al_eq(" + scrut + ", true)")
    elif numberp(pat):
        return ("al_eq(" + scrut + ", " + xar_cpp_int_lit(pat) + ")")
    elif f64p(pat):
        if al_truthy(xar_finite_f64_p(pat)):
            return ("al_eq(" + scrut + ", " + xar_cpp_f64_lit(pat) + ")")
        else:
            return ("al_equal(" + scrut + ", " + xar_cpp_f64_lit(pat) + ")")
    elif stringp(pat):
        return ("al_equal(" + scrut + ", " + xar_cpp_escape_str(pat) + ")")
    elif symbolp(pat):
        nm = str(pat)
        if al_equal(nm, "nil"):
            return (null_fn + scrut + ")")
        elif al_equal(nm, "t"):
            return ("al_eq(" + scrut + ", true)")
        elif al_truthy(xar_cpp_keyword_sym_p(nm)):
            return ("al_eq(" + scrut + ", al_sym(" + xar_cpp_escape_str(nm) + "))")
        elif al_truthy(xar_adt_zero_field_in_p(pat, env, stbl)):
            return xar_cpp_pat_struct(nm, None, None, scrut, env, stbl)
        else:
            return "true"
    elif (not pairp(pat)):
        return "true"
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("quote"))):
        if (head(tail(pat)) is None):
            return (null_fn + scrut + ")")
        else:
            return xar_cpp_pat_quote_eq(head(tail(pat)), scrut)
    elif (symbolp(head(pat)) and al_eq(head(pat), sym("__xa_vec_lit"))):
        return ("al_equal(" + scrut + ", " + xar_cpp_render_quote(pat) + ")")
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if al_equal(hn, "or"):
            return xar_cpp_pat_or(args, scrut, env, stbl, None)
        elif al_equal(hn, "cons"):
            if al_num_eq(xar_proper_list_len(args), 2):
                return ("(al_is_pair(" + scrut + ") && " + xar_cpp_pat_cond(head(args), ("al_head(" + scrut + ")"), env, stbl) + " && " + xar_cpp_pat_cond(head(tail(args)), ("al_tail(" + scrut + ")"), env, stbl) + ")")
            else:
                return "false"
        elif al_equal(hn, "list"):
            return xar_cpp_pat_list(args, scrut, env, stbl)
        elif al_equal(hn, "vec"):
            return xar_cpp_pat_vec(args, 0, xar_proper_list_len(args), scrut, env, stbl, None)
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            return xar_cpp_pat_struct(hn, xar_stbl_get_fields_in(hn, env, stbl), args, scrut, env, stbl)
        else:
            return "false"
    else:
        return "false"

# Collect pattern variable bindings from a `(vec ...)` pattern using indexed `al_at_c<idx>(scrut)` accessors.
def xar_cpp_pat_collect_vec_binds(pats, idx, access, env, stbl, acc):
    if (not pairp(pats)):
        return acc
    else:
        return xar_cpp_pat_collect_vec_binds(tail(pats), al_wrap((idx + 1)), access, env, stbl, xar_cpp_pat_collect_binds(head(pats), ("al_at_c<" + str(idx) + ">(" + access + ")"), env, stbl, acc))

# Collect pattern variable bindings from struct/ADT fields over a bound pointer (`v->f`) or value (`v.f`), marking boxed fields.
def xar_cpp_pat_collect_struct_binds_direct(hn, fields, args, base, is_ptr, env, stbl, acc):
    if ((not pairp(fields)) or (not pairp(args))):
        return acc
    else:
        fraw = str(head(fields))
        facc = xar_cpp_field_access(base, is_ptr, fraw, xar_cpp_stbl_kw(stbl))
        p = head(args)
        acc2 = (
            cons([p, facc, xar_cpp_pat_field_boxed_p(hn, fraw, env, stbl)], acc)
            if (symbolp(p) and
                (not al_equal(str(p), "_")) and
                (not al_equal(str(p), "nil")) and
                (not al_equal(str(p), "t")) and
                (not al_truthy(xar_cpp_keyword_sym_p(str(p)))) and
                (not al_truthy(xar_adt_zero_field_in_p(p, env, stbl))))
            else xar_cpp_pat_collect_binds(p, facc, env, stbl, acc)
        )
        return xar_cpp_pat_collect_struct_binds_direct(hn, tail(fields), tail(args), base, is_ptr, env, stbl, acc2)

# Walk a `match` pattern and accumulate `#(var access-expr is-boxed)` triples for every non-wildcard pattern variable.
def xar_cpp_pat_collect_binds(pat, access, env, stbl, acc):
    if ((pat is None) or al_eq(pat, True) or numberp(pat) or f64p(pat) or stringp(pat)):
        return acc
    elif symbolp(pat):
        nm = str(pat)
        if (al_equal(nm, "_") or
            al_equal(nm, "nil") or
            al_equal(nm, "t") or
            al_truthy(xar_cpp_keyword_sym_p(nm)) or
            al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))):
            return acc
        else:
            return cons([pat, access, None], acc)
    elif (not pairp(pat)):
        return acc
    elif (symbolp(head(pat)) and
        (al_eq(head(pat), sym("quote")) or
            al_eq(head(pat), sym("__xa_vec_lit")) or
            al_eq(head(pat), sym("or")))):
        return acc
    elif symbolp(head(pat)):
        hn = str(head(pat))
        args = tail(pat)
        if (al_equal(hn, "cons") and al_num_eq(xar_proper_list_len(args), 2)):
            return xar_cpp_pat_collect_binds(head(tail(args)), ("al_tail(" + access + ")"), env, stbl, xar_cpp_pat_collect_binds(head(args), ("al_head(" + access + ")"), env, stbl, acc))
        elif al_equal(hn, "list"):
            return xar_cpp_pat_collect_list_binds(args, access, env, stbl, acc)
        elif al_equal(hn, "vec"):
            return xar_cpp_pat_collect_vec_binds(args, 0, access, env, stbl, acc)
        elif al_truthy(xar_stbl_has_in_p(hn, env, stbl)):
            sname = xar_cpp_pat_struct_name(hn, access, env, stbl, xar_cpp_stbl_kw(stbl))
            is_single = xar_cpp_single_adt_p(hn, env, stbl)
            direct = (xar_cpp_scrut_is_struct_p(access, sname, stbl) if al_truthy(is_single) else None)
            use_std = xar_cpp_scrut_is_variant_p(access, hn, env, stbl)
            base = (access if al_truthy(direct) else (("(*std::get_if<" + sname + ">(&" + access + "))") if al_truthy(use_std) else ("(*al_get_if<" + sname + ">(" + access + "))")))
            return xar_cpp_pat_collect_struct_binds_direct(hn, xar_stbl_get_fields_in(hn, env, stbl), args, base, None, env, stbl, acc)
        else:
            return acc
    else:
        return acc

# Test whether raw symbol name starts with `_` (intentional unused binder convention) so C++20 emits `[[maybe_unused]]`.
def xar_cpp_under_prefixed_p(sym_2):
    return (
        (lambda s: (al_bool((al_len(s) > 1)) and al_bool(al_num_eq(al_at(s, 0), 95))))(str(sym_2))
        if symbolp(sym_2)
        else None
    )

# Emit pattern variable bindings for a C++20 `match` arm, unwrapping `AlBox<std::variant<...>>` via `al_unbox` and respecting `setq` mutability and `[[maybe_unused]]`.
def xar_cpp_emit_pat_binds(bnds, lvl, env, stbl, body_refs, acc):
    if (bnds is None):
        return (env, stbl, bytes_concat(reverse(acc)))
    else:
        b = head(bnds)
        sym_2 = al_at(b, 0)
        rhs0 = al_at(b, 1)
        is_box = al_at(b, 2)
        rhs = (("al_unbox(" + rhs0 + ")") if al_truthy(is_box) else rhs0)
        pad = xar_cpp_indent(lvl)
        is_mut = xar_cpp_sym_mut_in_p(sym_2, stbl)
        is_unused = al_or(
            xar_cpp_under_prefixed_p(sym_2),
            lambda: (
                al_bool((not (body_refs is None))) and
                (symbolp(sym_2) and al_bool((not (str(sym_2) in body_refs))))
            )
        )
        mu_pfx = ("[[maybe_unused]] " if al_truthy(is_unused) else "")
        c_pfx = ("" if al_truthy(is_mut) else "const ")
        nm, env2 = xar_cpp_env_alloc(sym_2, env)
        stbl2 = (
            map_put(stbl, ("__cpp_ltype_" + nm), "AlBox<>")
            if (al_truthy(is_box) and (not (stbl is None)))
            else stbl
        )
        return xar_cpp_emit_pat_binds(tail(bnds), lvl, env2, stbl2, body_refs, cons((pad + mu_pfx + c_pfx + "auto " + nm + " = " + rhs + ";\n"), acc))

# Inspect whether a top-level `match` pattern is a direct struct or ADT variant pattern for `std::get_if`/`al_get_if`.
def xar_cpp_match_struct_pat_info(pat, scrut, env, stbl):
    kw = xar_cpp_stbl_kw(stbl)
    if (symbolp(pat) and al_truthy(xar_adt_zero_field_in_p(pat, env, stbl))):
        hn = str(pat)
        sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw)
        is_single = xar_cpp_single_adt_p(hn, env, stbl)
        direct = (xar_cpp_scrut_is_struct_p(scrut, sname, stbl) if al_truthy(is_single) else None)
        use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl)
        return (True, hn, sname, None, None, direct, use_std)
    elif (pairp(pat) and symbolp(head(pat)) and al_truthy(xar_stbl_has_in_p(str(head(pat)), env, stbl))):
        hn = str(head(pat))
        sname = xar_cpp_pat_struct_name(hn, scrut, env, stbl, kw)
        fields = xar_stbl_get_fields_in(hn, env, stbl)
        is_single = xar_cpp_single_adt_p(hn, env, stbl)
        direct = (xar_cpp_scrut_is_struct_p(scrut, sname, stbl) if al_truthy(is_single) else None)
        use_std = xar_cpp_scrut_is_variant_p(scrut, hn, env, stbl)
        return (True, hn, sname, fields, tail(pat), direct, use_std)
    else:
        return (None, None, None, None, None, None, None)

# Non-truncating whitespace flattener for inline C++20 guard lambdas that preserves spaces inside string literals.
def xar_cpp_flatten_ws_loop(s, i, n, seg, in_str, esc, in_ws, acc):
    if (i >= n):
        acc2 = (cons(al_sub(s, seg, i), acc) if ((not al_truthy(in_ws)) and (i > seg)) else acc)
        acc3 = (tail(acc2) if (pairp(acc2) and al_equal(head(acc2), " ")) else acc2)
        return bytes_concat(reverse(acc3))
    else:
        cc = al_at(s, i)
        if al_truthy(in_str):
            if al_truthy(esc):
                return xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, True, None, None, acc)
            elif al_num_eq(cc, 92):
                return xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, True, True, None, acc)
            elif al_num_eq(cc, 34):
                return xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, None, None, None, acc)
            else:
                return xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, True, None, None, acc)
        elif al_num_eq(cc, 34):
            return xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, seg, True, None, None, acc)
        elif (al_num_eq(cc, 10) or al_num_eq(cc, 13)):
            acc2 = (cons(al_sub(s, seg, i), acc) if ((not al_truthy(in_ws)) and (i > seg)) else acc)
            acc3 = (acc2 if (al_truthy(in_ws) or (acc2 is None)) else cons(" ", acc2))
            return xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), None, None, True, acc3)
        elif (al_truthy(in_ws) and (al_num_eq(cc, 32) or al_num_eq(cc, 9))):
            return xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, al_wrap((i + 1)), None, None, True, acc)
        else:
            return xar_cpp_flatten_ws_loop(s, al_wrap((i + 1)), n, (i if al_truthy(in_ws) else seg), None, None, None, acc)

# Flatten multi-line C++20 statements onto a single line without any length truncation.
def xar_cpp_flatten_ws(s):
    return xar_cpp_flatten_ws_loop(s, 0, al_len(s), 0, None, None, True, None)

# Render a `:when` guard expression with pattern bindings available inside a non-truncating C++20 IIFE predicate.
def xar_cpp_render_guard_with_binds(guard, bnds, env, stbl):
    if (bnds is None):
        return xar_cpp_render_cond(guard, env, stbl)
    else:
        grefs = xar_cpp_collect_form_refs(guard, {})
        cap = xar_cpp_cap_ref(stbl)
        stbl_in = xar_cpp_stbl_in_fn(stbl)
        env2, stbl2, bnd_s = xar_cpp_emit_pat_binds(bnds, 0, env, stbl_in, grefs, None)
        gstr = xar_cpp_render_cond(guard, env2, stbl2)
        return (cap + "() -> bool { " + xar_cpp_flatten_ws(bnd_s) + " return " + gstr + "; }()")

# Emit a C++20 fallback statement when a `match`, `cond`, or `if` block ends without matching in return mode.
def xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, _multi_ret):
    pad = xar_cpp_indent(lvl)
    rty0 = (None if (stbl is None) else stbl.get("__cpp_cur_ret_ty"))
    rty = xar_cpp_resolve_alias(rty0, env, stbl)
    if al_equal(mode, "void"):
        return ""
    elif (stringp(rty) and al_truthy(string_eq_at(rty, 0, "std::optional<"))):
        return (pad + "return std::nullopt;\n")
    elif (stringp(rty) and al_equal(rty, "bool")):
        return (pad + "return false;\n")
    elif al_equal(mode, "ret-typed"):
        return (pad + "return {};\n")
    else:
        return (pad + "return nullptr;\n")

# Emit C++20 `if` arms for expanded alternatives of a guarded `(or ...)` pattern.
def xar_cpp_render_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, first, is_adt, multi_ret, done_var, prev_conds, acc):
    if (alts is None):
        acc2 = (acc if al_truthy(first) else cons((xar_cpp_indent(lvl) + "}\n"), acc))
        return xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, acc2)
    else:
        pat = head(alts)
        is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
        cond_base = ("true" if al_truthy(is_wild) else xar_cpp_pat_cond(pat, scrut, env, stbl))
        base_true = al_equal(cond_base, "true")
        pad = xar_cpp_indent(lvl)
        bnds = (
            None
            if al_truthy(is_wild)
            else reverse(xar_cpp_pat_collect_binds(pat, scrut, env, stbl, None))
        )
        brefs = xar_cpp_collect_form_refs(body, {})
        env2, stbl2, bnd_s = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None)
        gstr = xar_cpp_render_guard_with_binds(guard, bnds, env, stbl)
        c1 = (gstr if al_truthy(base_true) else (cond_base + " && " + gstr))
        c2 = xar_prepend_prev_negs(prev_conds, c1, "go")
        c3 = (c2 if (done_var is None) else ("!" + done_var + " && (" + c2 + ")"))
        cond_s = xar_indent_cont(c3, pad)
        mark = ("" if (done_var is None) else (xar_cpp_indent(al_wrap((lvl + 1))) + done_var + " = true;\n"))
        bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None)
        hdr = (pad + ("if (" if al_truthy(first) else "} else if (") + cond_s + ") {\n")
        return xar_cpp_render_match_or_guarded(scrut, tail(alts), guard, body, rem, mode, lvl, env, stbl, None, is_adt, multi_ret, done_var, cons(cond_base, prev_conds), cons(bstr, cons(mark, cons(bnd_s, cons(hdr, acc)))))

# Check whether any clause in a `match` clause list carries a `:when` guard (used to add `done` flag in void mode).
def xar_cpp_match_has_guard_p(clauses):
    if (not pairp(clauses)):
        return None
    elif (not pairp(head(clauses))):
        return xar_cpp_match_has_guard_p(tail(clauses))
    else:
        _p, has_g, _g, _b = xar_split_match_clause(head(clauses))
        if al_truthy(has_g):
            return True
        else:
            return xar_cpp_match_has_guard_p(tail(clauses))

# Emit sequential C++20 `if` blocks for `match` clauses using `std::get_if<...>(&scrut)` / `al_get_if<...>(scrut)`.
def xar_cpp_render_match_clauses_loop(scrut, clauses, mode, lvl, env, stbl, is_adt, multi_ret, done_var, acc):
    if (not pairp(clauses)):
        return bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, acc)
        else:
            pat, has_g, guard, raw_body = xar_split_match_clause(cl)
            body = ([None] if (raw_body is None) else raw_body)
            if al_truthy(xar_pat_has_or_binds_in_p(pat, env, stbl)):
                alts = xar_pat_expand_ors_in(pat, env, stbl)
                if al_truthy(has_g):
                    return xar_cpp_render_match_or_guarded(scrut, alts, guard, body, rem, mode, lvl, env, stbl, True, is_adt, multi_ret, done_var, None, acc)
                else:
                    return xar_cpp_render_match_clauses_loop(scrut, xar_or_plain_clauses(alts, body, rem), mode, lvl, env, stbl, is_adt, multi_ret, done_var, acc)
            else:
                is_wild = (True if al_eq(pat, sym("_")) else (al_eq(pat, True) if al_truthy(is_adt) else None))
                pad = xar_cpp_indent(lvl)
                pad1 = xar_cpp_indent(al_wrap((lvl + 1)))
                pad2 = xar_cpp_indent(al_wrap((lvl + 2)))
                mark1 = ("" if (done_var is None) else (pad1 + done_var + " = true;\n"))
                mark2 = ("" if (done_var is None) else (pad2 + done_var + " = true;\n"))
                done_pfx = ("" if (done_var is None) else ("!" + done_var + " && "))
                brefs = ({} if al_truthy(is_wild) else (xar_cpp_collect_form_refs(guard, xar_cpp_collect_form_refs(body, {})) if al_truthy(has_g) else xar_cpp_collect_form_refs(body, {})))
                is_sp, sp_hn, sname, fields, pargs, direct, use_std = (
    (None, None, None, None, None, None, None)
    if al_truthy(is_wild)
    else xar_cpp_match_struct_pat_info(pat, scrut, env, stbl)
)
                if al_truthy(is_sp):
                    if al_truthy(direct):
                        sub_conds = xar_cpp_pat_struct_fields_direct(fields, pargs, scrut, None, env, stbl, None)
                        bnds = reverse(xar_cpp_pat_collect_struct_binds_direct(sp_hn, fields, pargs, scrut, None, env, stbl, None))
                        if ((sub_conds is None) and (not al_truthy(has_g)) and (done_var is None)):
                            env2, stbl2, bs0 = xar_cpp_emit_pat_binds(bnds, lvl, env, stbl, brefs, None)
                            b0 = xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, None)
                            return bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                        else:
                            sub_c = ("true" if (sub_conds is None) else string_join(sub_conds, " && "))
                            full_c = (sub_c if (done_var is None) else (("!" + done_var) if al_equal(sub_c, "true") else ("!" + done_var + " && (" + sub_c + ")")))
                            env2, stbl2, bnd_s = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None)
                            inner = (
                                (
                                    lambda gstr:
                                        (
                                            lambda bstr:
                                                (bnd_s + pad1 + "if (" + gstr + ") {\n" + mark2 + bstr + pad1 + "}\n")
                                        )(xar_cpp_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl2, multi_ret, None))
                                )(xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)), pad1))
                                if al_truthy(has_g)
                                else (bnd_s + mark1 + xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None))
                            )
                            blk = (pad + "if (" + xar_indent_cont(full_c, pad) + ") {\n" + inner + pad + "}\n")
                            return xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, cons(blk, acc))
                    else:
                        sv, env_s = xar_cpp_env_alloc(sym("xar_v"), env)
                        get_call = (
                            ("std::get_if<" + sname + ">(&" + scrut + ")")
                            if al_truthy(use_std)
                            else ("al_get_if<" + sname + ">(" + scrut + ")")
                        )
                        sub_conds = xar_cpp_pat_struct_fields_direct(fields, pargs, sv, True, env, stbl, None)
                        bnds = reverse(xar_cpp_pat_collect_struct_binds_direct(sp_hn, fields, pargs, sv, True, env, stbl, None))
                        need_void = (al_bool((sub_conds is None)) and al_bool((bnds is None)))
                        cond_tail = ("" if ((done_var is None) and (sub_conds is None)) else (("; !" + done_var + " && " + sv + " != nullptr") if (sub_conds is None) else ("; " + done_pfx + sv + " != nullptr && " + (head(sub_conds) if (tail(sub_conds) is None) else ("(" + string_join(sub_conds, " && ") + ")")))))
                        hdr = (pad + "if (const auto* " + sv + " = " + get_call + cond_tail + ") {\n")
                        env2, stbl2, bnd_s = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env_s, stbl, brefs, None)
                        vvoid = ((pad1 + "(void)" + sv + ";\n") if al_truthy(need_void) else "")
                        inner = (
                            (
                                lambda gstr:
                                    (
                                        lambda bstr:
                                            (vvoid + bnd_s + pad1 + "if (" + gstr + ") {\n" + mark2 + bstr + pad1 + "}\n")
                                    )(xar_cpp_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl2, multi_ret, None))
                            )(xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)), pad1))
                            if al_truthy(has_g)
                            else (vvoid + bnd_s + mark1 + xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None))
                        )
                        blk = (hdr + inner + pad + "}\n")
                        return xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, cons(blk, acc))
                else:
                    cond_base = ("true" if al_truthy(is_wild) else xar_cpp_pat_cond(pat, scrut, env, stbl))
                    base_true = al_equal(cond_base, "true")
                    bnds = (
                        None
                        if al_truthy(is_wild)
                        else reverse(xar_cpp_pat_collect_binds(pat, scrut, env, stbl, None))
                    )
                    if (al_truthy(base_true) and (not al_truthy(has_g)) and (done_var is None)):
                        env2, stbl2, bs0 = xar_cpp_emit_pat_binds(bnds, lvl, env, stbl, brefs, None)
                        b0 = xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, None)
                        return bytes_concat(reverse(cons(b0, cons(bs0, acc))))
                    elif (al_truthy(base_true) and (not al_truthy(has_g))):
                        env2, stbl2, bnd_s = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None)
                        bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None)
                        blk = (pad + "if (!" + done_var + ") {\n" + bnd_s + mark1 + bstr + pad + "}\n")
                        return bytes_concat(reverse(cons(blk, acc)))
                    elif al_truthy(base_true):
                        env2, stbl2, bnd_s = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None)
                        gstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)), pad1)
                        bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl2, multi_ret, None)
                        blk = (
                            (pad + "{\n" + bnd_s + pad1 + "if (" + gstr + ") {\n" + bstr + pad1 + "}\n" + pad + "}\n")
                            if (done_var is None)
                            else (pad + "if (!" + done_var + ") {\n" + bnd_s + pad1 + "if (" + gstr + ") {\n" + mark2 + bstr + pad1 + "}\n" + pad + "}\n")
                        )
                        return xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, cons(blk, acc))
                    else:
                        full_c = (cond_base if (done_var is None) else ("!" + done_var + " && (" + cond_base + ")"))
                        env2, stbl2, bnd_s = xar_cpp_emit_pat_binds(bnds, al_wrap((lvl + 1)), env, stbl, brefs, None)
                        inner = (
                            (
                                lambda gstr:
                                    (
                                        lambda bstr:
                                            (bnd_s + pad1 + "if (" + gstr + ") {\n" + mark2 + bstr + pad1 + "}\n")
                                    )(xar_cpp_render_stmts(body, mode, al_wrap((lvl + 2)), env2, stbl2, multi_ret, None))
                            )(xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(guard, env2, stbl2)), pad1))
                            if al_truthy(has_g)
                            else (bnd_s + mark1 + xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env2, stbl2, multi_ret, None))
                        )
                        blk = (pad + "if (" + xar_indent_cont(xar_cpp_strip_outer_parens(full_c), pad) + ") {\n" + inner + pad + "}\n")
                        return xar_cpp_render_match_clauses_loop(scrut, rem, mode, lvl, env, stbl, is_adt, multi_ret, done_var, cons(blk, acc))

# Emit all clauses for a C++20 `match` statement, introducing a `done` flag when in void mode.
def xar_cpp_render_match_clauses(scrut, clauses, mode, lvl, env, stbl, is_adt, multi_ret):
    if (al_equal(mode, "void") and
        (pairp(tail(clauses)) or al_truthy(xar_cpp_match_has_guard_p(clauses)))):
        dv, env2 = xar_cpp_env_alloc(sym("xar_mdone"), env)
        return (xar_cpp_indent(lvl) + "bool " + dv + " = false;\n" + xar_cpp_render_match_clauses_loop(scrut, clauses, mode, lvl, env2, stbl, is_adt, multi_ret, dv, None))
    else:
        return xar_cpp_render_match_clauses_loop(scrut, clauses, mode, lvl, env, stbl, is_adt, multi_ret, None, None)

# Pre-scan an AST body once to collect every `(setq sym ...)` target symbol string into a HAMT map for O(1) mutability checks.
def xar_cpp_collect_muts(forms, acc):
    if (not pairp(forms)):
        return acc
    else:
        a = head(forms)
        if symbolp(a):
            if (al_eq(a, sym("quote")) or al_eq(a, sym("quasiquote"))):
                return acc
            elif (al_eq(a, sym("setq")) and pairp(tail(forms)) and symbolp(head(tail(forms)))):
                s = str(head(tail(forms)))
                acc1 = (acc if (s in acc) else map_put(acc, s, True))
                return xar_cpp_collect_muts(tail(tail(forms)), acc1)
            else:
                return xar_cpp_collect_muts(tail(forms), acc)
        elif pairp(a):
            return xar_cpp_collect_muts(tail(forms), xar_cpp_collect_muts(a, acc))
        else:
            return xar_cpp_collect_muts(tail(forms), acc)

# O(1) mutability lookup against the function body's pre-scanned `setq` target map stored in `stbl`.
def xar_cpp_sym_mut_in_p(sym_2, stbl):
    return (
        (
            (lambda m: (al_bool((not (m is None))) and al_bool((str(sym_2) in m))))(stbl.get("__cpp_muts"))
            if (not (stbl is None))
            else None
        )
        if symbolp(sym_2)
        else None
    )

# Emit a rendered C++20 expression as a `return expr;` statement or a void statement.
def xar_cpp_emit_ret_str(s, mode, lvl, _multi_ret):
    pad = xar_cpp_indent(lvl)
    s2 = xar_indent_cont(s, pad)
    if al_equal(mode, "void"):
        return (pad + "(void)(" + s2 + ");\n")
    else:
        return (pad + "return " + s2 + ";\n")

# Format a single C++20 local binding, widening mutable `nullptr` to `AlVal` and marking `_`-prefixed bindings `[[maybe_unused]]`.
def xar_cpp_emit_let_line(nm, rstr, ty_s, is_mut, is_u, is_unused, pad):
    r2 = xar_indent_cont(rstr, pad)
    mu_pfx = ("[[maybe_unused]] " if al_truthy(is_unused) else "")
    c_pfx = ("" if al_truthy(is_mut) else "const ")
    ucmt = (" // !unique" if al_truthy(is_u) else "")
    if al_equal(nm, "_"):
        return (pad + "(void)(" + r2 + ");" + ucmt + "\n")
    elif (not (ty_s is None)):
        return (pad + mu_pfx + c_pfx + ty_s + " " + nm + " = " + r2 + ";" + ucmt + "\n")
    elif (al_truthy(is_mut) and al_equal(rstr, "nullptr")):
        return (pad + mu_pfx + "AlVal " + nm + " = nullptr;" + ucmt + "\n")
    else:
        return (pad + mu_pfx + c_pfx + "auto " + nm + " = " + r2 + ";" + ucmt + "\n")

# Check whether an expression is a call to a prescanned `-> (? T)` function or a `__xar_t15_call` returning `(? T)` so unannotated `let` bindings track `std::optional<>` for narrowing.
def xar_cpp_expr_is_opt_call_p(e, env, stbl):
    if ((stbl is None) or (not (pairp(e) and symbolp(head(e))))):
        return None
    elif (al_equal(str(head(e)), "__xar_t15_call") and pairp(tail(e)) and pairp(head(tail(e)))):
        return xar_ty_opt_p(nth(5, head(tail(e))))
    else:
        ofns = stbl.get("__cpp_fn_opt")
        if (ofns is None):
            return None
        else:
            hn = str(head(e))
            cm = xar_env_curmod(env)
            low = string_downcase(hn)
            return (
                (al_bool((not (cm is None))) and al_bool(((cm + "/" + low) in ofns))) or
                al_bool((low in ofns))
            )

# Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh C++20 names.
def xar_cpp_let_prep_loop(bnds, _body, outer_env, env, stbl, acc):
    if (bnds is None):
        return (reverse(acc), env, stbl)
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ty_s = (xar_cpp_render_type(ty, xar_env_kw(env), outer_env, stbl) if al_truthy(has_ty) else None)
        rstr = (
            xar_cpp_render_typed_expr(rhs, ty_s, outer_env, stbl)
            if (not (ty_s is None))
            else xar_cpp_render_expr(rhs, outer_env, stbl)
        )
        is_mut = xar_cpp_sym_mut_in_p(sym_2, stbl)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        is_unused = xar_cpp_under_prefixed_p(sym_2)
        is_bx = (xar_cpp_expr_is_boxed_p(rhs, outer_env, stbl) if (ty_s is None) else None)
        is_opt = (
            (xar_cpp_expr_is_opt_call_p(rhs, outer_env, stbl) if (not al_truthy(is_bx)) else None)
            if (ty_s is None)
            else None
        )
        is_lst = (
            xar_cpp_alien_ty_is_list_p(ty, outer_env, stbl)
            if al_truthy(has_ty)
            else xar_cpp_expr_is_list_p(rhs, outer_env, stbl)
        )
        nm, env2 = xar_cpp_env_alloc_wild(sym_2, env)
        stbl1 = (map_put(stbl, ("__cpp_ltype_" + nm), ty_s) if ((not al_equal(nm, "_")) and stringp(ty_s) and (not (stbl is None))) else (map_put(stbl, ("__cpp_ltype_" + nm), "AlBox<>") if ((not al_equal(nm, "_")) and al_truthy(is_bx) and (not (stbl is None))) else (map_put(stbl, ("__cpp_ltype_" + nm), "std::optional<>") if ((not al_equal(nm, "_")) and al_truthy(is_opt) and (not (stbl is None))) else stbl)))
        stbl2 = (
            map_put(stbl1, ("__cpp_is_list_" + nm), True)
            if ((not al_equal(nm, "_")) and al_truthy(is_lst) and (not (stbl1 is None)))
            else stbl1
        )
        return xar_cpp_let_prep_loop(tail(bnds), _body, outer_env, env2, stbl2, cons([nm, rstr, ty_s, is_mut, is_u, is_unused], acc))

# Emit prepared `let`/`par-let` variable declarations at the requested C++20 indentation level.
def xar_cpp_emit_let_bnds(pbnds, lvl, acc):
    if (pbnds is None):
        return bytes_concat(reverse(acc))
    else:
        b = head(pbnds)
        line = xar_cpp_emit_let_line(al_at(b, 0), al_at(b, 1), al_at(b, 2), al_at(b, 3), al_at(b, 4), al_at(b, 5), xar_cpp_indent(lvl))
        return xar_cpp_emit_let_bnds(tail(pbnds), lvl, cons(line, acc))

# Emit sequential `let*` bindings in C++20, extending the lexical scope and local type table after each binding.
def xar_cpp_letstar_emit_loop(bnds, _body, lvl, env, stbl, acc):
    if (bnds is None):
        return (env, stbl, bytes_concat(reverse(acc)))
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ty_s = (xar_cpp_render_type(ty, xar_env_kw(env), env, stbl) if al_truthy(has_ty) else None)
        rstr = (
            xar_cpp_render_typed_expr(rhs, ty_s, env, stbl)
            if (not (ty_s is None))
            else xar_cpp_render_expr(rhs, env, stbl)
        )
        is_mut = xar_cpp_sym_mut_in_p(sym_2, stbl)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        is_unused = xar_cpp_under_prefixed_p(sym_2)
        is_bx = (xar_cpp_expr_is_boxed_p(rhs, env, stbl) if (ty_s is None) else None)
        is_opt = (
            (xar_cpp_expr_is_opt_call_p(rhs, env, stbl) if (not al_truthy(is_bx)) else None)
            if (ty_s is None)
            else None
        )
        is_lst = (
            xar_cpp_alien_ty_is_list_p(ty, env, stbl)
            if al_truthy(has_ty)
            else xar_cpp_expr_is_list_p(rhs, env, stbl)
        )
        nm, env2 = xar_cpp_env_alloc_wild(sym_2, env)
        stbl1 = (map_put(stbl, ("__cpp_ltype_" + nm), ty_s) if ((not al_equal(nm, "_")) and stringp(ty_s) and (not (stbl is None))) else (map_put(stbl, ("__cpp_ltype_" + nm), "AlBox<>") if ((not al_equal(nm, "_")) and al_truthy(is_bx) and (not (stbl is None))) else (map_put(stbl, ("__cpp_ltype_" + nm), "std::optional<>") if ((not al_equal(nm, "_")) and al_truthy(is_opt) and (not (stbl is None))) else stbl)))
        stbl2 = (
            map_put(stbl1, ("__cpp_is_list_" + nm), True)
            if ((not al_equal(nm, "_")) and al_truthy(is_lst) and (not (stbl1 is None)))
            else stbl1
        )
        line = xar_cpp_emit_let_line(nm, rstr, ty_s, is_mut, is_u, is_unused, xar_cpp_indent(lvl))
        return xar_cpp_letstar_emit_loop(tail(bnds), _body, lvl, env2, stbl2, cons(line, acc))

# Allocate unique C++20 target variable names for `mv-let`/`bind` structured bindings, tracking mutability and discarded `_` slots.
def xar_cpp_mvlet_bind_loop(vars, env, stbl, acc_n, acc_m, acc_u, acc_disc):
    if (vars is None):
        return (reverse(acc_n), reverse(acc_m), reverse(acc_u), reverse(acc_disc), env)
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(vars))
        is_wild = (symbolp(sym_2) and al_equal(str(sym_2), "_"))
        alloc_sym = (sym("xar_unused") if al_truthy(is_wild) else sym_2)
        is_mut = (xar_cpp_sym_mut_in_p(sym_2, stbl) if (not al_truthy(is_wild)) else None)
        is_un = (is_wild if al_truthy(is_wild) else xar_cpp_under_prefixed_p(sym_2))
        nm, env2 = xar_cpp_env_alloc(alloc_sym, env)
        return xar_cpp_mvlet_bind_loop(tail(vars), env2, stbl, cons(nm, acc_n), cons(is_mut, acc_m), cons(is_un, acc_u), (cons(nm, acc_disc) if al_truthy(is_wild) else acc_disc))

# Check whether any boolean in a list is truthy.
def xar_cpp_any_true_p(xs):
    if (xs is None):
        return None
    elif al_truthy(head(xs)):
        return True
    else:
        return xar_cpp_any_true_p(tail(xs))

# Emit `(void)nm;` suppression lines for discarded `_` structured-binding slots so `-Werror=unused-variable` never triggers.
def xar_cpp_emit_void_lines(nms, pad, acc):
    if (nms is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_cpp_emit_void_lines(tail(nms), pad, cons((pad + "(void)" + head(nms) + ";\n"), acc))

# Emit individual `const auto v = e;` (or `auto v = e;`) bindings when `mv-let`/`bind` unpacks a direct `(values ...)` producer, evaluating any surplus values for side effects.
def xar_cpp_emit_mvlet_direct(nms, muts, unuses, vars, exprs, pad, acc):
    if (exprs is None):
        return bytes_concat(reverse(acc))
    elif (nms is None):
        return xar_cpp_emit_mvlet_direct(None, None, None, None, tail(exprs), pad, cons((pad + "(void)(" + xar_indent_cont(head(exprs), pad) + ");\n"), acc))
    else:
        sym_2, _ht, _ty = xar_split_let_lhs(head(vars))
        is_wild = (symbolp(sym_2) and al_equal(str(sym_2), "_"))
        e2 = xar_indent_cont(head(exprs), pad)
        line = (
            (pad + "(void)(" + e2 + ");\n")
            if al_truthy(is_wild)
            else (
                lambda mu, cp:
                    (
                        (pad + mu + "AlVal " + head(nms) + " = nullptr;\n")
                        if (al_truthy(head(muts)) and al_equal(head(exprs), "nullptr"))
                        else (pad + mu + cp + "auto " + head(nms) + " = " + e2 + ";\n")
                    )
            )(("[[maybe_unused]] " if al_truthy(head(unuses)) else ""), ("" if al_truthy(head(muts)) else "const "))
        )
        return xar_cpp_emit_mvlet_direct(tail(nms), tail(muts), tail(unuses), tail(vars), tail(exprs), pad, cons(line, acc))

# Test whether `prod` is a scalar literal that can never evaluate to a multi-value `std::tuple`.
def xar_cpp_scalar_lit_p(prod):
    return (
        al_bool((prod is None)) or
        (al_eq(prod, True) or (numberp(prod) or (f64p(prod) or stringp(prod))))
    )

# Emit a C++20 `bind`/`mv-let` binding: 1-var `bind` unwraps `std::tuple` via `al_first_val` while passing scalars through, direct bindings for `(values ...)`, or structured binding with `setq` mutability.
def xar_cpp_emit_mvlet(vars, prod, lvl, env, stbl):
    pad = xar_cpp_indent(lvl)
    if ((vars is None) or (not al_truthy(xar_proper_list_p(vars)))):
        return (env, stbl, xar_cpp_emit_ret_str(xar_cpp_render_expr(prod, env, stbl), "void", lvl, None))
    elif (tail(vars) is None):
        sym_2, has_ty, ty = xar_split_let_lhs(head(vars))
        ty_s = (xar_cpp_render_type(ty, xar_env_kw(env), env, stbl) if al_truthy(has_ty) else None)
        is_mut = xar_cpp_sym_mut_in_p(sym_2, stbl)
        is_u = (xar_ty_is_unique_p(ty) if al_truthy(has_ty) else None)
        is_un = xar_cpp_under_prefixed_p(sym_2)
        nm, env2 = xar_cpp_env_alloc_wild(sym_2, env)
        stbl2 = (
            map_put(stbl, ("__cpp_ltype_" + nm), ty_s)
            if ((not al_equal(nm, "_")) and stringp(ty_s) and (not (stbl is None)))
            else stbl
        )
        if (pairp(prod) and symbolp(head(prod)) and al_eq(head(prod), sym("values"))):
            vargs = tail(prod)
            e0 = ((
                xar_cpp_render_typed_expr(head(vargs), ty_s, env, stbl)
                if (not (ty_s is None))
                else xar_cpp_render_expr(head(vargs), env, stbl)
            ) if pairp(vargs) else (xar_cpp_render_typed_expr(None, ty_s, env, stbl) if (not (ty_s is None)) else "nullptr"))
            extras = (
                xar_cpp_emit_mvlet_direct(None, None, None, None, xar_cpp_render_expr_list(tail(vargs), env, stbl, None), pad, None)
                if (pairp(vargs) and pairp(tail(vargs)))
                else ""
            )
            return (env2, stbl2, (xar_cpp_emit_let_line(nm, e0, ty_s, is_mut, is_u, is_un, pad) + extras))
        else:
            rstr0 = (
                xar_cpp_render_typed_expr(prod, ty_s, env, stbl)
                if (not (ty_s is None))
                else xar_cpp_render_expr(prod, env, stbl)
            )
            no_wrap = al_or(
                xar_cpp_scalar_lit_p(prod),
                lambda: (al_equal(rstr0, "{}") or al_equal(rstr0, "std::nullopt"))
            )
            rstr = (rstr0 if al_truthy(no_wrap) else ("al_first_val(" + rstr0 + ")"))
            return (env2, stbl2, xar_cpp_emit_let_line(nm, rstr, ty_s, is_mut, is_u, is_un, pad))
    else:
        nms, muts, unuses, discs, env2 = xar_cpp_mvlet_bind_loop(vars, env, stbl, None, None, None, None)
        if (pairp(prod) and
            symbolp(head(prod)) and
            al_eq(head(prod), sym("values")) and
            (xar_proper_list_len(tail(prod)) >= xar_proper_list_len(nms))):
            return (env2, stbl, xar_cpp_emit_mvlet_direct(nms, muts, unuses, vars, xar_cpp_render_expr_list(tail(prod), env, stbl, None), pad, None))
        else:
            raw_rhs = (
                xar_cpp_render_iife_ret(
                    prod,
                    xar_cpp_tuple_alval_loop(xar_proper_list_len(nms), None),
                    True,
                    env,
                    stbl
                )
                if al_truthy(xar_cpp_compound_form_p(prod))
                else xar_cpp_render_expr(prod, env, stbl)
            )
            rhs = xar_indent_cont(raw_rhs, pad)
            any_mut = xar_cpp_any_true_p(muts)
            c_pfx = ("" if al_truthy(any_mut) else "const ")
            voids = xar_cpp_emit_void_lines(discs, pad, None)
            return (env2, stbl, (pad + c_pfx + "auto [" + string_join(nms, ", ") + "] = " + rhs + ";\n" + voids))

# Check whether an outer `(...)` pair spans the entire string `s` (matching depth stays > 0 until the final byte).
def xar_cpp_wrapped_parens_loop(s, i, last, depth, in_str, esc):
    if (i >= last):
        return al_bool(al_num_eq(depth, 1))
    else:
        c = al_at(s, i)
        if al_truthy(in_str):
            if al_truthy(esc):
                return xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, True, None)
            elif al_num_eq(c, 92):
                return xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, True, True)
            elif al_num_eq(c, 34):
                return xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, None, None)
            else:
                return xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, True, None)
        elif al_num_eq(c, 34):
            return xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, True, None)
        elif al_num_eq(c, 40):
            return xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, al_wrap((depth + 1)), None, None)
        elif al_num_eq(c, 41):
            nd = al_wrap((depth - 1))
            if (nd <= 0):
                return None
            else:
                return xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, nd, None, None)
        else:
            return xar_cpp_wrapped_parens_loop(s, al_wrap((i + 1)), last, depth, None, None)

# Strip redundant outermost `(...)` around an `if`/`while` condition so Clang `-Werror=parentheses-equality` never triggers.
def xar_cpp_strip_outer_parens(s):
    n = al_len(s)
    if ((n >= 2) and
        al_num_eq(al_at(s, 0), 40) and
        al_num_eq(al_at(s, al_wrap((n - 1))), 41) and
        al_truthy(xar_cpp_wrapped_parens_loop(s, 1, al_wrap((n - 1)), 1, None, None))):
        return xar_cpp_strip_outer_parens(al_sub(s, 1, al_wrap((n - 1))))
    else:
        return s

# Tail-recursively render arbitrarily deep nested C++20 `if`/`cond` statements in O(1) stack and O(N) time.
# local
def xar_cpp_ifcond_loop(work, mode, stbl, multi_ret, acc) -> str:
    if (work is None):
        return bytes_concat(reverse(acc))
    else:
        fr = head(work)
        rem = tail(work)
        tag = al_at(fr, 0)
        if al_eq(tag, sym("raw")):
            return xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, cons(al_at(fr, 1), acc))
        elif al_eq(tag, sym("stmts")):
            return xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, cons(
                xar_cpp_render_stmts(al_at(fr, 1), mode, al_at(fr, 2), al_at(fr, 3), stbl, multi_ret, None),
                acc
            ))
        elif al_eq(tag, sym("stmt")):
            e = al_at(fr, 1)
            lvl = al_at(fr, 2)
            env = al_at(fr, 3)
            ip = xar_if_parts(e)
            if (not (ip is None)):
                return xar_cpp_ifcond_loop(cons([sym("if-chain"), al_at(ip, 0), al_at(ip, 1), al_at(ip, 2), lvl, True, env], rem), mode, stbl, multi_ret, acc)
            elif (pairp(e) and symbolp(head(e)) and al_eq(head(e), sym("cond"))):
                return xar_cpp_ifcond_loop(cons([sym("cond-chain"), tail(e), lvl, True, env], rem), mode, stbl, multi_ret, acc)
            else:
                return xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, cons(xar_cpp_render_stmts([e], mode, lvl, env, stbl, multi_ret, None), acc))
        elif al_eq(tag, sym("if-chain")):
            tst = al_at(fr, 1)
            thn = al_at(fr, 2)
            els = al_at(fr, 3)
            lvl = al_at(fr, 4)
            is_first = al_at(fr, 5)
            env = al_at(fr, 6)
            pad = xar_cpp_indent(lvl)
            cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(tst, env, stbl)), pad)
            hdr = (pad + ("if (" if al_truthy(is_first) else "} else if (") + cstr + ") {\n")
            eip = xar_if_parts(els)
            after = (cons([sym("if-chain"), al_at(eip, 0), al_at(eip, 1), al_at(eip, 2), lvl, None, env], rem) if (not (eip is None)) else (cons([sym("raw"), (pad + "}\n")], rem) if ((els is None) and al_equal(mode, "void")) else (cons(
                [
                    sym("raw"),
                    (pad + "} else {\n" + xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret) + pad + "}\n")
                ],
                rem
            ) if ((els is None) and al_equal(mode, "ret-typed")) else cons(
                [sym("raw"), (pad + "} else {\n")],
                cons([sym("stmt"), els, al_wrap((lvl + 1)), env], cons([sym("raw"), (pad + "}\n")], rem))
            ))))
            return xar_cpp_ifcond_loop(cons([sym("stmt"), thn, al_wrap((lvl + 1)), env], after), mode, stbl, multi_ret, cons(hdr, acc))
        else:
            clauses = al_at(fr, 1)
            lvl = al_at(fr, 2)
            is_first = al_at(fr, 3)
            env = al_at(fr, 4)
            if (not pairp(clauses)):
                tail_2 = ((
                    lambda pad:
                        (
                            xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret)
                            if al_truthy(is_first)
                            else (pad + "} else {\n" + xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret) + pad + "}\n")
                        )
                )(xar_cpp_indent(lvl)) if (not al_equal(mode, "void")) else ("" if al_truthy(is_first) else (xar_cpp_indent(lvl) + "}\n")))
                return xar_cpp_ifcond_loop(rem, mode, stbl, multi_ret, (acc if al_num_eq(al_len(tail_2), 0) else cons(tail_2, acc)))
            else:
                cl = head(clauses)
                crem = tail(clauses)
                if (not pairp(cl)):
                    return xar_cpp_ifcond_loop(cons([sym("cond-chain"), crem, lvl, is_first, env], rem), mode, stbl, multi_ret, acc)
                else:
                    tst = head(cl)
                    no_body = al_bool((tail(cl) is None))
                    body = ([tst] if al_truthy(no_body) else tail(cl))
                    is_else = (
                        (al_eq(tst, True) and al_bool((xar_env_rmap(env).get("t") is None))) or
                        (pairp(tst) and (al_eq(head(tst), sym("quote")) and al_eq(head(tail(tst)), True)))
                    )
                    pad = xar_cpp_indent(lvl)
                    bfr = (
                        [
                            sym("stmt"),
                            head(body),
                            (lvl if (al_truthy(is_else) and al_truthy(is_first)) else al_wrap((lvl + 1))),
                            env
                        ]
                        if (pairp(body) and (tail(body) is None))
                        else [
                            sym("stmts"),
                            body,
                            (lvl if (al_truthy(is_else) and al_truthy(is_first)) else al_wrap((lvl + 1))),
                            env
                        ]
                    )
                    if al_truthy(is_else):
                        if al_truthy(is_first):
                            return xar_cpp_ifcond_loop(cons(bfr, rem), mode, stbl, multi_ret, acc)
                        else:
                            return xar_cpp_ifcond_loop(cons(bfr, cons([sym("raw"), (pad + "}\n")], rem)), mode, stbl, multi_ret, cons((pad + "} else {\n"), acc))
                    elif al_truthy(no_body):
                        cv, env2 = xar_cpp_env_alloc(sym("xar_cond"), env)
                        tstr = xar_indent_cont(xar_cpp_render_expr(tst, env, stbl), pad)
                        tchk = (
                            ("!al_list_empty(" + cv + ")")
                            if al_truthy(xar_cpp_expr_is_list_p(tst, env, stbl))
                            else ("al_truthy(" + cv + ")")
                        )
                        hdr = (pad + ("if (" if al_truthy(is_first) else "} else if (") + "const auto " + cv + " = " + tstr + "; " + tchk + ") {\n")
                        bstr = xar_cpp_emit_ret_str(cv, mode, al_wrap((lvl + 1)), multi_ret)
                        return xar_cpp_ifcond_loop(cons([sym("cond-chain"), crem, lvl, None, env2], rem), mode, stbl, multi_ret, cons(bstr, cons(hdr, acc)))
                    else:
                        cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(tst, env, stbl)), pad)
                        hdr = (pad + ("if (" if al_truthy(is_first) else "} else if (") + cstr + ") {\n")
                        return xar_cpp_ifcond_loop(cons(bfr, cons([sym("cond-chain"), crem, lvl, None, env], rem)), mode, stbl, multi_ret, cons(hdr, acc))

# Render nested `(if ...)` trees as flat C++20 `if (...) { ... } else if (...) { ... } else { ... }` chains.
def xar_cpp_render_if_chain(tst, thn, els, mode, lvl, env, stbl, is_first, multi_ret, acc):
    return xar_cpp_ifcond_loop([[sym("if-chain"), tst, thn, els, lvl, is_first, env]], mode, stbl, multi_ret, acc)

# Render `(cond ...)` clauses as C++20 `if / else if / else` statements, preserving single-eval test-only clauses.
def xar_cpp_render_cond_chain(clauses, mode, lvl, env, stbl, is_first, multi_ret, acc):
    return xar_cpp_ifcond_loop([[sym("cond-chain"), clauses, lvl, is_first, env]], mode, stbl, multi_ret, acc)

# Check whether every non-default key in a `(case ...)` clause list is a unique 64-bit integer safe for C++ `switch`.
def xar_cpp_case_keys_int_p(ks, seen):
    if (ks is None):
        return (True, seen)
    elif (not pairp(ks)):
        return (None, seen)
    elif (numberp(head(ks)) and
        (head(ks) <= 9223372036854775807) and
        (head(ks) >= -9223372036854775808) and
        (not (str(head(ks)) in seen))):
        return xar_cpp_case_keys_int_p(tail(ks), map_put(seen, str(head(ks)), True))
    else:
        return (None, seen)

# Check whether all clauses in a `(case ...)` expression can be lowered to a native C++ `switch`.
def xar_cpp_case_all_int_p(clauses, seen, has_key):
    if (not pairp(clauses)):
        return has_key
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_cpp_case_all_int_p(tail(clauses), seen, has_key)
        else:
            kpat = head(cl)
            if al_truthy(xar_case_default_p(kpat)):
                return has_key
            else:
                keys = xar_case_keys(kpat)
                ok, seen2 = xar_cpp_case_keys_int_p(keys, seen)
                if al_truthy(ok):
                    return xar_cpp_case_all_int_p(tail(clauses), seen2, (has_key if al_truthy(has_key) else al_bool((not (keys is None)))))
                else:
                    return None

# Emit `case K:` labels for a list of integer keys inside a C++20 `switch` statement.
def xar_cpp_switch_case_labels(ks, pad, acc):
    if (not pairp(ks)):
        return bytes_concat(reverse(acc))
    else:
        return xar_cpp_switch_case_labels(tail(ks), pad, cons((pad + "case " + xar_cpp_int_lit(head(ks)) + ":\n"), acc))

# Split `(case ...)` clauses into non-default integer clauses and an optional default clause body.
def xar_cpp_split_case_default(clauses, acc):
    if (not pairp(clauses)):
        return (reverse(acc), None, None)
    else:
        cl = head(clauses)
        if (not pairp(cl)):
            return xar_cpp_split_case_default(tail(clauses), acc)
        elif al_truthy(xar_case_default_p(head(cl))):
            return (reverse(acc), True, ([None] if (tail(cl) is None) else tail(cl)))
        else:
            return xar_cpp_split_case_default(tail(clauses), cons(cl, acc))

# Emit C++20 `switch` `case`/`default` arms with `{ ... break; }` scoping and optional `hit-var` tracking.
def xar_cpp_render_switch_clauses_opt(clauses, mode, lvl, env, stbl, has_def, multi_ret, hit_var, emit_break_def, acc):
    if (not pairp(clauses)):
        acc2 = (cons((xar_cpp_indent(lvl) + "default: break;\n"), acc) if al_truthy(emit_break_def) else (cons(
            (xar_cpp_indent(lvl) + "default: {\n" + xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret) + xar_cpp_indent(lvl) + "}\n"),
            acc
        ) if ((not al_truthy(has_def)) and (not al_equal(mode, "void"))) else acc))
        return bytes_concat(reverse(acc2))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_cpp_render_switch_clauses_opt(rem, mode, lvl, env, stbl, has_def, multi_ret, hit_var, emit_break_def, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pad = xar_cpp_indent(lvl)
            pad1 = xar_cpp_indent(al_wrap((lvl + 1)))
            keys = (None if al_truthy(is_else) else xar_case_keys(kpat))
            if ((not al_truthy(is_else)) and (keys is None)):
                return xar_cpp_render_switch_clauses_opt(rem, mode, lvl, env, stbl, has_def, multi_ret, hit_var, emit_break_def, acc)
            elif (al_truthy(is_else) and al_truthy(has_def)):
                return xar_cpp_render_switch_clauses_opt(None, mode, lvl, env, stbl, has_def, multi_ret, hit_var, emit_break_def, acc)
            else:
                lbl = (
                    (pad + "default: {\n")
                    if al_truthy(is_else)
                    else (xar_cpp_switch_case_labels(keys, pad, None) + pad + "{\n")
                )
                mark = ("" if (hit_var is None) else (pad1 + hit_var + " = true;\n"))
                bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None)
                brk = ((pad1 + "break;\n") if al_equal(mode, "void") else "")
                arm = (lbl + mark + bstr + brk + pad + "}\n")
                return xar_cpp_render_switch_clauses_opt((None if al_truthy(is_else) else rem), mode, lvl, env, stbl, (has_def if al_truthy(has_def) else is_else), multi_ret, hit_var, emit_break_def, cons(arm, acc))

# Build an `||`-joined C++20 equality test comparing `kv` against each non-integer `case` key.
def xar_cpp_case_if_cond(kv, keys, acc):
    if (not pairp(keys)):
        return string_join(reverse(acc), " || ")
    else:
        return xar_cpp_case_if_cond(kv, tail(keys), cons(("al_equal(" + kv + ", " + xar_cpp_render_quote(head(keys)) + ")"), acc))

# Emit C++20 `if / else if / else` arms for `(case ...)` forms with symbol, string, or mixed keys.
def xar_cpp_render_case_if_clauses(kv, clauses, mode, lvl, env, stbl, is_first, multi_ret, acc):
    if (not pairp(clauses)):
        if (not al_equal(mode, "void")):
            pad = xar_cpp_indent(lvl)
            tail_2 = (
                xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret)
                if al_truthy(is_first)
                else (pad + "} else {\n" + xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret) + pad + "}\n")
            )
            return bytes_concat(reverse(cons(tail_2, acc)))
        elif al_truthy(is_first):
            return bytes_concat(reverse(acc))
        else:
            return bytes_concat(reverse(cons((xar_cpp_indent(lvl) + "}\n"), acc)))
    else:
        cl = head(clauses)
        rem = tail(clauses)
        if (not pairp(cl)):
            return xar_cpp_render_case_if_clauses(kv, rem, mode, lvl, env, stbl, is_first, multi_ret, acc)
        else:
            kpat = head(cl)
            body = ([None] if (tail(cl) is None) else tail(cl))
            is_else = xar_case_default_p(kpat)
            pad = xar_cpp_indent(lvl)
            keys = (None if al_truthy(is_else) else xar_case_keys(kpat))
            if ((not al_truthy(is_else)) and (keys is None)):
                return xar_cpp_render_case_if_clauses(kv, rem, mode, lvl, env, stbl, is_first, multi_ret, acc)
            elif al_truthy(is_else):
                if al_truthy(is_first):
                    return bytes_concat(reverse(cons(xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, None), acc)))
                else:
                    hdr = (pad + "} else {\n")
                    bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None)
                    return bytes_concat(reverse(cons((pad + "}\n"), cons(bstr, cons(hdr, acc)))))
            else:
                cstr = xar_cpp_case_if_cond(kv, keys, None)
                hdr = (pad + ("if (" if al_truthy(is_first) else "} else if (") + cstr + ") {\n")
                bstr = xar_cpp_render_stmts(body, mode, al_wrap((lvl + 1)), env, stbl, multi_ret, None)
                return xar_cpp_render_case_if_clauses(kv, rem, mode, lvl, env, stbl, None, multi_ret, cons(bstr, cons(hdr, acc)))

# Check whether a `case` key expression is statically known to have a C++20 integral type (no `al_is_int` runtime guard needed).
def xar_cpp_static_int_key_p(key, kstr, env, stbl):
    if numberp(key):
        return True
    elif (symbolp(key) and (not (stbl is None))):
        lt = xar_cpp_resolve_alias(stbl.get(("__cpp_ltype_" + kstr)), env, stbl)
        return (
            al_equal(lt, "int64_t") or
            (
                al_equal(lt, "int32_t") or
                (al_equal(lt, "uint32_t") or (al_equal(lt, "uint64_t") or al_equal(lt, "uint8_t")))
            )
        )
    else:
        return None

# Render `(case ...)` as a native C++20 `switch` for integer keys (guarded by `al_is_int` on dynamic `AlVal` keys) or `if`/`else if`.
def xar_cpp_render_case_stmt(key, clauses, mode, lvl, env, stbl, multi_ret):
    pad = xar_cpp_indent(lvl)
    pad1 = xar_cpp_indent(al_wrap((lvl + 1)))
    kstr = xar_indent_cont(xar_cpp_render_expr(key, env, stbl), pad)
    kv, env2 = xar_cpp_env_alloc(sym("xar_case_k"), env)
    if al_truthy(xar_cpp_case_all_int_p(clauses, {}, None)):
        if al_truthy(xar_cpp_static_int_key_p(key, kstr, env, stbl)):
            return (pad + "const auto " + kv + " = " + kstr + ";\n" + pad + "switch (al_int(" + kv + ")) {\n" + xar_cpp_render_switch_clauses_opt(clauses, mode, al_wrap((lvl + 1)), env2, stbl, None, multi_ret, None, None, None) + pad + "}\n")
        else:
            int_cls, has_def, def_body = xar_cpp_split_case_default(clauses, None)
            if al_equal(mode, "void"):
                if al_truthy(has_def):
                    hv, env3 = xar_cpp_env_alloc(sym("xar_case_hit"), env2)
                    return (pad + "const auto " + kv + " = " + kstr + ";\n" + pad + "bool " + hv + " = false;\n" + pad + "if (al_is_int(" + kv + ")) {\n" + pad1 + "switch (al_int(" + kv + ")) {\n" + xar_cpp_render_switch_clauses_opt(int_cls, mode, al_wrap((lvl + 2)), env3, stbl, True, multi_ret, hv, True, None) + pad1 + "}\n" + pad + "}\n" + pad + "if (!" + hv + ") {\n" + xar_cpp_render_stmts(def_body, mode, al_wrap((lvl + 1)), env3, stbl, multi_ret, None) + pad + "}\n")
                else:
                    return (pad + "const auto " + kv + " = " + kstr + ";\n" + pad + "if (al_is_int(" + kv + ")) {\n" + pad1 + "switch (al_int(" + kv + ")) {\n" + xar_cpp_render_switch_clauses_opt(int_cls, mode, al_wrap((lvl + 2)), env2, stbl, True, multi_ret, None, True, None) + pad1 + "}\n" + pad + "}\n")
            else:
                return (pad + "const auto " + kv + " = " + kstr + ";\n" + pad + "if (al_is_int(" + kv + ")) {\n" + pad1 + "switch (al_int(" + kv + ")) {\n" + xar_cpp_render_switch_clauses_opt(int_cls, mode, al_wrap((lvl + 2)), env2, stbl, True, multi_ret, None, True, None) + pad1 + "}\n" + pad + "}\n" + (
                    xar_cpp_render_stmts(def_body, mode, lvl, env2, stbl, multi_ret, None)
                    if al_truthy(has_def)
                    else xar_cpp_emit_nil_fallback(mode, lvl, env2, stbl, multi_ret)
                ))
    else:
        return (pad + "const auto " + kv + " = " + kstr + ";\n" + xar_cpp_render_case_if_clauses(kv, clauses, mode, lvl, env2, stbl, True, multi_ret, None))

# Render `(match ...)` in C++20 by binding the scrutinee once by value (`const auto`) and emitting `std::get_if`/`al_get_if` chains.
def xar_cpp_render_match_stmt(scrut, clauses, mode, lvl, env, stbl, multi_ret):
    pad = xar_cpp_indent(lvl)
    sstr = xar_indent_cont(xar_cpp_render_expr(scrut, env, stbl), pad)
    is_adt = xar_match_adt_in_p(clauses, env, stbl)
    mv, env2 = xar_cpp_env_alloc(sym("xar_m"), env)
    slt = (stbl.get(("__cpp_ltype_" + sstr)) if (symbolp(scrut) and (not (stbl is None))) else None)
    stbl1 = (map_put(stbl, ("__cpp_ltype_" + mv), slt) if stringp(slt) else stbl)
    stbl2 = (
        map_put(stbl1, ("__cpp_is_list_" + mv), True)
        if ((not (stbl1 is None)) and al_truthy(xar_cpp_expr_is_list_p(scrut, env, stbl)))
        else stbl1
    )
    mstr = xar_cpp_render_match_clauses(mv, clauses, mode, lvl, env2, stbl2, is_adt, multi_ret)
    bind_s = (
        (pad + "(void)(" + sstr + ");\n")
        if (not al_truthy(xar_str_contains_p(mstr, mv)))
        else (pad + "const auto " + mv + " = " + sstr + ";\n")
    )
    return (bind_s + mstr)

# Render `(recv-match ...)` in C++20 using `al_recv()` or `al_recv_timeout(...)`.
def xar_cpp_render_recv_match_stmt(clauses, mode, lvl, env, stbl, multi_ret):
    pcls, has_after, to_e, abody = xar_split_recv_clauses(clauses, None)
    pad = xar_cpp_indent(lvl)
    is_adt = xar_match_adt_in_p(pcls, env, stbl)
    if (not al_truthy(has_after)):
        mv, env2 = xar_cpp_env_alloc(sym("xar_msg"), env)
        return (pad + "const auto " + mv + " = al_recv(); // recv-match\n" + (
            xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret)
            if (pcls is None)
            else xar_cpp_render_match_clauses(mv, pcls, mode, lvl, env2, stbl, is_adt, multi_ret)
        ))
    else:
        msgv, env1 = xar_cpp_env_alloc(sym("xar_msg"), env)
        mv, env2 = xar_cpp_env_alloc(sym("xar_m"), env1)
        tstr = xar_cpp_render_expr(to_e, env, stbl)
        pad1 = xar_cpp_indent(al_wrap((lvl + 1)))
        astr = xar_cpp_render_stmts(abody, mode, al_wrap((lvl + 1)), env1, stbl, multi_ret, None)
        mstr = (
            xar_cpp_emit_nil_fallback(mode, al_wrap((lvl + 1)), env, stbl, multi_ret)
            if (pcls is None)
            else xar_cpp_render_match_clauses(mv, pcls, mode, al_wrap((lvl + 1)), env2, stbl, is_adt, multi_ret)
        )
        return (pad + "const auto " + msgv + " = al_recv_timeout(" + tstr + "); // recv-match\n" + pad + "if (al_is_null(" + msgv + ")) {\n" + astr + pad + "} else {\n" + ("" if (pcls is None) else (pad1 + "const auto " + mv + " = al_at_c<1>(" + msgv + ");\n")) + mstr + pad + "}\n")

# Render a sequence of Alien body forms into C++20 statements in `ret`, `ret-typed`, or `void` mode.
def xar_cpp_render_stmts(stmts, mode, lvl, env, stbl, multi_ret, acc):
    if (not pairp(stmts)):
        return bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
    else:
        cur = head(stmts)
        rem = tail(stmts)
        if pairp(rem):
            s1 = (
                (
                    lambda pad:
                        (pad + "{\n" + xar_cpp_render_stmts([cur], "void", al_wrap((lvl + 1)), env, stbl, None, None) + pad + "}\n")
                )(xar_cpp_indent(lvl))
                if al_truthy(xar_stmt_needs_block_p(cur, True))
                else xar_cpp_render_stmts([cur], "void", lvl, env, stbl, None, None)
            )
            return xar_cpp_render_stmts(rem, mode, lvl, env, stbl, multi_ret, cons(s1, acc))
        elif (pairp(cur) and symbolp(head(cur))):
            hn = str(head(cur))
            args = tail(cur)
            if al_equal(hn, "progn"):
                if (args is None):
                    return bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
                else:
                    return xar_cpp_render_stmts(args, mode, lvl, env, stbl, multi_ret, acc)
            elif al_equal(hn, "with-arena"):
                pad = xar_cpp_indent(lvl)
                cbody = ([None] if (args is None) else args)
                return bytes_concat(
                    reverse(
                        cons(
                            (pad + "// with-arena\n" + xar_cpp_render_stmts(cbody, mode, lvl, env, stbl, multi_ret, None)),
                            acc
                        )
                    )
                )
            elif (al_truthy(xar_str_eq2(hn, "let", "par-let")) and pairp(args)):
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                is_par = al_equal(hn, "par-let")
                pad = xar_cpp_indent(lvl)
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc)
                else:
                    pbnds, env2, stbl2 = xar_cpp_let_prep_loop(bnds, body, env, env, stbl, None)
                    cmt = ((pad + "// par-let\n") if al_truthy(is_par) else "")
                    bstr = (cmt + xar_cpp_emit_let_bnds(pbnds, lvl, None))
                    return xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
            elif (al_equal(hn, "let*") and pairp(args)):
                bnds = head(args)
                body = ([None] if (tail(args) is None) else tail(args))
                if (not al_truthy(xar_proper_list_p(bnds))):
                    return xar_cpp_render_stmts(body, mode, lvl, env, stbl, multi_ret, acc)
                else:
                    env2, stbl2, bstr = xar_cpp_letstar_emit_loop(bnds, body, lvl, env, stbl, None)
                    return xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
            elif (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) and pairp(args) and pairp(tail(args))):
                vars = head(args)
                prod = head(tail(args))
                body = ([None] if (tail(tail(args)) is None) else tail(tail(args)))
                env2, stbl2, bstr = xar_cpp_emit_mvlet(vars, prod, lvl, env, stbl)
                return xar_cpp_render_stmts(body, mode, lvl, env2, stbl2, multi_ret, cons(bstr, acc))
            elif al_equal(hn, "if"):
                n = xar_proper_list_len(args)
                if (n < 2):
                    return bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
                else:
                    tst = head(args)
                    thn = head(tail(args))
                    els = (head(tail(tail(args))) if (n >= 3) else None)
                    s = xar_cpp_render_if_chain(tst, thn, els, mode, lvl, env, stbl, True, multi_ret, None)
                    return bytes_concat(reverse(cons(s, acc)))
            elif al_equal(hn, "cond"):
                return bytes_concat(reverse(cons(xar_cpp_render_cond_chain(args, mode, lvl, env, stbl, True, multi_ret, None), acc)))
            elif al_equal(hn, "->>"):
                return xar_cpp_render_stmts([xar_desugar_thread(args, env)], mode, lvl, env, stbl, multi_ret, acc)
            elif (al_equal(hn, "case") and pairp(args)):
                return bytes_concat(reverse(cons(xar_cpp_render_case_stmt(head(args), tail(args), mode, lvl, env, stbl, multi_ret), acc)))
            elif (al_equal(hn, "match") and pairp(args)):
                return bytes_concat(reverse(cons(xar_cpp_render_match_stmt(head(args), tail(args), mode, lvl, env, stbl, multi_ret), acc)))
            elif (al_equal(hn, "recv-match") and pairp(args)):
                return bytes_concat(reverse(cons(xar_cpp_render_recv_match_stmt(args, mode, lvl, env, stbl, multi_ret), acc)))
            elif al_equal(hn, "error"):
                pad = xar_cpp_indent(lvl)
                vals = xar_cpp_render_expr_list(args, env, stbl, None)
                arg_s = al_list_head_or(vals, "\"error\"")
                return bytes_concat(reverse(cons((pad + "throw std::runtime_error(al_str(" + arg_s + "));\n"), acc)))
            elif (al_equal(hn, "setq") and al_num_eq(xar_proper_list_len(args), 2) and symbolp(head(args))):
                pad = xar_cpp_indent(lvl)
                vnm = xar_cpp_env_lookup(str(head(args)), env, stbl)
                val = xar_indent_cont(xar_cpp_render_expr(head(tail(args)), env, stbl), pad)
                asgn = (pad + vnm + " = " + val + ";\n")
                tail_2 = ("" if al_equal(mode, "void") else (pad + "return " + vnm + ";\n"))
                return bytes_concat(reverse(cons((asgn + tail_2), acc)))
            elif (al_equal(hn, "while") and pairp(args)):
                pad = xar_cpp_indent(lvl)
                cstr = xar_indent_cont(xar_cpp_strip_outer_parens(xar_cpp_render_cond(head(args), env, stbl)), pad)
                bstr = xar_cpp_render_stmts(tail(args), "void", al_wrap((lvl + 1)), env, stbl, None, None)
                loop_s = (pad + "while (" + cstr + ") {\n" + bstr + pad + "}\n")
                tail_2 = ("" if al_equal(mode, "void") else xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret))
                return bytes_concat(reverse(cons((loop_s + tail_2), acc)))
            elif al_equal(hn, "catch-return"):
                pad = xar_cpp_indent(lvl)
                cap = xar_cpp_cap_ref(stbl)
                cbody = ([None] if (args is None) else args)
                stbl_any = map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_cur_ret_ty", None)
                bstr = xar_cpp_render_stmts(cbody, "ret", al_wrap((lvl + 1)), env, stbl_any, None, None)
                call = ("al_catch_return(" + cap + "() -> AlVal {\n" + bstr + pad + "})")
                return bytes_concat(reverse(cons(xar_cpp_emit_ret_str(call, mode, lvl, multi_ret), acc)))
            elif al_equal(hn, "return-val"):
                pad = xar_cpp_indent(lvl)
                vstr = (
                    "nullptr"
                    if (args is None)
                    else xar_indent_cont(xar_cpp_render_expr(head(args), env, stbl), pad)
                )
                return bytes_concat(reverse(cons((pad + "al_return_val(" + vstr + ");\n"), acc)))
            elif al_equal(hn, "values"):
                rty_cur = (
                    None
                    if ((not al_truthy(multi_ret)) or (stbl is None))
                    else xar_cpp_resolve_alias(stbl.get("__cpp_cur_ret_ty"), env, stbl)
                )
                tup_ets = xar_cpp_tuple_elem_tys(rty_cur)
                vals = (
                    xar_cpp_render_tuple_args(args, tup_ets, env, stbl, None)
                    if (al_truthy(multi_ret) and (not (tup_ets is None)))
                    else xar_cpp_render_expr_list(args, env, stbl, None)
                )
                n = xar_proper_list_len(vals)
                pad = xar_cpp_indent(lvl)
                if al_equal(mode, "void"):
                    return bytes_concat(reverse(cons((pad + "(void)al_values(" + xar_indent_cont(string_join(vals, ", "), pad) + ");\n"), acc)))
                elif al_num_eq(n, 0):
                    return bytes_concat(reverse(cons(xar_cpp_emit_nil_fallback(mode, lvl, env, stbl, multi_ret), acc)))
                elif al_num_eq(n, 1):
                    return bytes_concat(reverse(cons((pad + "return " + xar_indent_cont(head(vals), pad) + ";\n"), acc)))
                elif al_truthy(multi_ret):
                    return bytes_concat(
                        reverse(
                            cons(
                                (pad + "return std::make_tuple(" + xar_indent_cont(string_join(vals, ", "), pad) + ");\n"),
                                acc
                            )
                        )
                    )
                else:
                    return bytes_concat(reverse(cons((pad + "return al_values(" + xar_indent_cont(string_join(vals, ", "), pad) + ");\n"), acc)))
            else:
                estr = (
                    xar_cpp_render_expr(cur, env, stbl)
                    if al_equal(mode, "void")
                    else xar_cpp_render_ret_expr(cur, env, stbl)
                )
                return bytes_concat(reverse(cons(xar_cpp_emit_ret_str(estr, mode, lvl, multi_ret), acc)))
        else:
            estr = (
                xar_cpp_render_expr(cur, env, stbl)
                if al_equal(mode, "void")
                else xar_cpp_render_ret_expr(cur, env, stbl)
            )
            return bytes_concat(reverse(cons(xar_cpp_emit_ret_str(estr, mode, lvl, multi_ret), acc)))

# Extract raw parameter name strings matching `xar-cpp-bind-params-loop` order (its `&rest` tail binds one name, macro or not) for unused-parameter detection.
def xar_cpp_raw_param_names_loop(ps, is_macro, acc):
    if (ps is None):
        return reverse(acc)
    elif (pairp(ps) and symbolp(head(ps)) and al_equal(string_downcase(str(head(ps))), "&rest")):
        if pairp(tail(ps)):
            sym_2, _ht, _ty, _hp, _pr = xar_split_typed_param(head(tail(ps)))
            return reverse(cons((str(sym_2) if symbolp(sym_2) else "_"), acc))
        else:
            return reverse(acc)
    elif pairp(ps):
        sym_2, _ht, _ty, _hp, _pr = xar_split_typed_param(head(ps))
        return xar_cpp_raw_param_names_loop(tail(ps), is_macro, cons((str(sym_2) if symbolp(sym_2) else "_"), acc))
    elif symbolp(ps):
        return reverse(cons(str(ps), acc))
    else:
        return reverse(acc)

# Check whether any type expression in a list mentions a template parameter in `tpset`.
def xar_ty_list_mentions_tpset_p(xs, tpset) -> bool:
    if (not pairp(xs)):
        return None
    elif al_truthy(xar_ty_mentions_tpset_p(head(xs), tpset)):
        return True
    else:
        return xar_ty_list_mentions_tpset_p(tail(xs), tpset)

# Check whether a raw type expression mentions any template type parameter in `tpset`, used by
# C++20 to wrap generic `std::function<...>` parameters in `std::type_identity_t<...>` so lambdas
# do not block template argument deduction.
def xar_ty_mentions_tpset_p(ty, tpset) -> bool:
    if (tpset is None):
        return None
    elif symbolp(ty):
        _isb, nm = xar_strip_bang(string_downcase(str(ty)))
        return al_bool((nm in tpset))
    elif (pairp(ty) and symbolp(head(ty))):
        _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        if al_truthy(xar_str_eq2(hn, "fn", "function")):
            args = tail(ty)
            return al_or(
                (xar_ty_list_mentions_tpset_p(head(args), tpset) if pairp(args) else None),
                lambda: (
                    (xar_ty_mentions_tpset_p(head(tail(args)), tpset) if pairp(tail(args)) else None)
                    if pairp(args)
                    else None
                )
            )
        else:
            return xar_ty_list_mentions_tpset_p(tail(ty), tpset)
    elif pairp(ty):
        return xar_ty_list_mentions_tpset_p(ty, tpset)
    else:
        return None

# Render a C++20 parameter type, wrapping `std::function<...>` in `std::type_identity_t<...>` when
# it references an enclosing template parameter so callers can pass lambdas directly.
def xar_cpp_render_param_type(ty, kw, env, stbl) -> str:
    if al_truthy(xar_t21_bor_type_p(ty)):
        return xar_t21_bor_view_cpp(ty, kw, env, stbl)
    else:
        base = xar_cpp_render_type(ty, kw, env, stbl)
        tpset = xar_eff_tpset(None, stbl)
        if (al_truthy(xar_ty_is_fn_p(ty)) and
            (not (tpset is None)) and
            al_truthy(xar_ty_mentions_tpset_p(ty, tpset))):
            return ("std::type_identity_t<" + base + ">")
        else:
            return base

# Record rendered C++20 parameter types in `stbl` so `match` knows static `std::variant` and struct scrutinees.
def xar_cpp_record_param_types(pnames, ptypes, stbl):
    if ((pnames is None) or (ptypes is None)):
        return stbl
    else:
        nm = head(pnames)
        ty = head(ptypes)
        return xar_cpp_record_param_types(tail(pnames), tail(ptypes), (
            (
                map_put(stbl, ("__cpp_vty_" + nm), ty)
                if (al_equal(ty, "AlVal") or al_equal(ty, "auto"))
                else map_put(map_put(stbl, ("__cpp_ltype_" + nm), ty), ("__cpp_vty_" + nm), ty)
            )
            if (stringp(ty) and (not al_equal(nm, "_")))
            else stbl
        ))

# Record which bound parameters have static Alien `list` types (including `&rest` tails) so `(null xs)` distinguishes empty lists from empty vectors.
def xar_cpp_record_param_lists(pnames, raw_params, is_macro, env, stbl):
    if ((pnames is None) or (raw_params is None)):
        return stbl
    elif (pairp(raw_params) and
        symbolp(head(raw_params)) and
        al_equal(string_downcase(str(head(raw_params))), "&rest")):
        nm = head(pnames)
        if al_equal(nm, "_"):
            return stbl
        else:
            return map_put(stbl, ("__cpp_is_list_" + nm), True)
    elif pairp(raw_params):
        _sym, has_ty, ty, _hp, _pr = xar_split_typed_param(head(raw_params))
        nm = head(pnames)
        st2 = (
            map_put(stbl, ("__cpp_is_list_" + nm), True)
            if ((not al_equal(nm, "_")) and
                al_truthy(has_ty) and
                al_truthy(xar_cpp_alien_ty_is_list_p(ty, env, stbl)))
            else stbl
        )
        return xar_cpp_record_param_lists(tail(pnames), tail(raw_params), is_macro, env, st2)
    elif (symbolp(raw_params) and al_truthy(is_macro)):
        nm = head(pnames)
        if al_equal(nm, "_"):
            return stbl
        else:
            return map_put(stbl, ("__cpp_is_list_" + nm), True)
    else:
        return stbl

# Format bound parameter names and C++20 types for forward prototypes, collecting a variadic `&rest`
# tail into one `const std::vector<T>& nm` parameter (`T` is `AlVal` when the tail is untyped) and
# emitting unnamed types for `_`.
def xar_cpp_fmt_params(pnames, ptypes, has_rest, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        is_last = al_bool((tail(pnames) is None))
        rest_ty = ("AlVal" if ((ty is None) or al_equal(ty, "auto")) else ty)
        entry = (("const std::vector<" + rest_ty + ">&" + ("" if al_equal(nm, "_") else (" " + nm))) if (al_truthy(has_rest) and al_truthy(is_last)) else (ty if al_equal(nm, "_") else (ty + " " + nm)))
        return xar_cpp_fmt_params(tail(pnames), tail(ptypes), has_rest, cons(entry, acc))

# Format parameter declarations for function/lambda definitions, marking unused parameters `[[maybe_unused]]` for `-Werror=unused-parameter` and keeping the typed `&rest` element type the prototype declares.
def xar_cpp_fmt_params_def_loop(pnames, ptypes, raws, has_rest, used_syms, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        nm = head(pnames)
        ty = head(ptypes)
        raw = (head(raws) if pairp(raws) else "_")
        rem_r = (tail(raws) if pairp(raws) else None)
        is_last = al_bool((tail(pnames) is None))
        rest_ty = ("AlVal" if ((ty is None) or al_equal(ty, "auto")) else ty)
        is_unused = (
            al_bool((not al_equal(nm, "_"))) and
            (al_bool((not (used_syms is None))) and al_bool((not (raw in used_syms))))
        )
        mu = ("[[maybe_unused]] " if al_truthy(is_unused) else "")
        elide_wild = (al_equal(nm, "_") and (al_bool((used_syms is None)) or al_bool((not (raw in used_syms)))))
        entry = ((("" if al_truthy(elide_wild) else mu) + "const std::vector<" + rest_ty + ">&" + ("" if al_truthy(elide_wild) else (" " + nm))) if (al_truthy(has_rest) and al_truthy(is_last)) else (ty if al_truthy(elide_wild) else (mu + ty + " " + nm)))
        return xar_cpp_fmt_params_def_loop(tail(pnames), tail(ptypes), rem_r, has_rest, used_syms, cons(entry, acc))

# Format function or lambda definition parameters with `[[maybe_unused]]` on parameters absent from `used-syms`.
def xar_cpp_fmt_params_def(pnames, ptypes, raw_params, has_rest, used_syms, is_macro):
    raws = xar_cpp_raw_param_names_loop(raw_params, is_macro, None)
    return xar_cpp_fmt_params_def_loop(pnames, ptypes, raws, has_rest, used_syms, None)

# Inspect a list of `cond`/`case`/`match` clauses for a multi-value `(values ...)` tail arity >= 2.
def xar_cpp_clauses_values_arity(clauses, is_match):
    if (not pairp(clauses)):
        return 0
    else:
        cl = head(clauses)
        a = (0 if (not pairp(cl)) else ((lambda _p, _hg, _g, b: xar_cpp_body_values_arity(b))(*(xar_split_match_clause(cl))) if al_truthy(is_match) else (xar_cpp_body_values_arity(tail(cl)) if pairp(tail(cl)) else 0)))
        if (a >= 2):
            return a
        else:
            return xar_cpp_clauses_values_arity(tail(clauses), is_match)

# Inspect a single expression in tail position to infer multi-return `(values ...)` arity (including `cond`/`case`/`match`).
def xar_cpp_expr_values_arity(e):
    if (not (pairp(e) and symbolp(head(e)))):
        return 0
    else:
        hn = str(head(e))
        args = tail(e)
        if al_equal(hn, "values"):
            return xar_proper_list_len(args)
        elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
            if (pairp(args) and pairp(tail(args))):
                return xar_cpp_body_values_arity(tail(args))
            else:
                return 0
        elif (al_equal(hn, "mv-let") or al_equal(hn, "bind")):
            if (pairp(args) and pairp(tail(args)) and pairp(tail(tail(args)))):
                return xar_cpp_body_values_arity(tail(tail(args)))
            else:
                return 0
        elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
            return xar_cpp_body_values_arity(args)
        elif (al_equal(hn, "if") and (xar_proper_list_len(args) >= 2)):
            a1 = xar_cpp_expr_values_arity(head(tail(args)))
            if (a1 >= 2):
                return a1
            elif pairp(tail(tail(args))):
                return xar_cpp_expr_values_arity(head(tail(tail(args))))
            else:
                return 0
        elif al_equal(hn, "cond"):
            return xar_cpp_clauses_values_arity(args, None)
        elif (al_equal(hn, "case") and pairp(args)):
            return xar_cpp_clauses_values_arity(tail(args), None)
        elif (al_equal(hn, "match") and pairp(args)):
            return xar_cpp_clauses_values_arity(tail(args), True)
        else:
            return 0

# Render the prototype line for a C++20 function or macro, using concrete `std::tuple<AlVal, ...>` (never deduced `auto`) for inferred multi-return.
def xar_cpp_render_defun_proto(form, kind_tag, env0, stbl):
    _fn_sym, fn_raw, tparams0 = xar_split_fn_hdr(head(tail(form)))
    tparams_all, evars = xar_partition_tparams(tparams0)
    lenvs = xar_t12_len_tparams(form, tparams_all)
    tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None)
    params = head(tail(tail(form)))
    rest = tail(tail(tail(form)))
    kw = xar_env_kw(env0)
    cm = xar_env_curmod(env0)
    fn_name = xar_cpp_fn_name_for(fn_raw, cm, kw)
    mod_ctx = xar_env_to_mod_ctx(env0)
    if (not ((params is None) or pairp(params) or symbolp(params))):
        return ""
    else:
        tvars, tpset0 = xar_cpp_disambig_tparams(tparams, kw, env0, stbl, None)
        tpset = xar_t12_tpset_with_lens(tpset0, lenvs)
        bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(head(tail(form))), None)
        evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
        stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset)
        tdecl = (xar_t15_cpp_tparams_decl(head(tail(form)), tvars, bounds, env0, stbl_tp, kw, tpset) if (not (xar_t15_where(head(tail(form))) is None)) else (xar_cpp_tparams_decl_b(tvars, bounds, env0, stbl, kw, None, None) if al_truthy(xar_any_bounds_p(bounds)) else xar_cpp_fmt_tparams_decl_opts(tvars, True, None)))
        has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body = xar_split_defun_parts_ev(rest, evset)
        ret_ty_expr, _hrp, _rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
        pnames, ptypes, has_rest, _pr, _up, env1 = xar_cpp_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_tp)
        inferred_mv = (0 if al_truthy(has_ret) else xar_cpp_body_values_arity(body))
        ret_ann = (xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_tp, tpset) if al_truthy(has_ret) else (xar_cpp_tuple_alval_loop(inferred_mv, None) if (inferred_mv >= 2) else "AlVal"))
        pstr = xar_cpp_fmt_params(pnames, ptypes, has_rest, None)
        return (tdecl + "[[nodiscard]] " + ret_ann + " " + fn_name + "(" + pstr + ");\n")

# Collect non-quoted symbols inside a quasiquote template matching `want` (or all when `want` is `nil`), skipping leaf atoms inline.
def xar_cpp_collect_qq_refs_in(expr, depth, want, acc):
    if (not pairp(expr)):
        return acc
    else:
        a = head(expr)
        if (symbolp(a) and
            (al_eq(a, sym("unquote")) or al_eq(a, sym("unquote-splicing"))) and
            pairp(tail(expr))):
            if al_num_eq(depth, 1):
                return xar_cpp_collect_form_refs_in(head(tail(expr)), want, acc)
            else:
                return xar_cpp_collect_qq_refs_in(head(tail(expr)), al_wrap((depth - 1)), want, acc)
        elif (symbolp(a) and al_eq(a, sym("quasiquote")) and pairp(tail(expr))):
            return xar_cpp_collect_qq_refs_in(head(tail(expr)), al_wrap((depth + 1)), want, acc)
        elif pairp(a):
            return xar_cpp_collect_qq_refs_in(tail(expr), depth, want, xar_cpp_collect_qq_refs_in(a, depth, want, acc))
        else:
            return xar_cpp_collect_qq_refs_in(tail(expr), depth, want, acc)

# Single-pass filtered symbol collector inserting referenced symbols matching `want` (or all when `nil`) into `acc`, handling leaf atoms inline.
def xar_cpp_collect_form_refs_in(expr, want, acc):
    if pairp(expr):
        a = head(expr)
        if symbolp(a):
            if al_eq(a, sym("quote")):
                return acc
            elif al_eq(a, sym("quasiquote")):
                if pairp(tail(expr)):
                    return xar_cpp_collect_qq_refs_in(head(tail(expr)), 1, want, acc)
                else:
                    return acc
            else:
                s = str(a)
                acc1 = (map_put(acc, s, True) if (((want is None) or (s in want)) and (not (s in acc))) else acc)
                return xar_cpp_collect_form_refs_in(tail(expr), want, acc1)
        elif pairp(a):
            return xar_cpp_collect_form_refs_in(tail(expr), want, xar_cpp_collect_form_refs_in(a, want, acc))
        else:
            return xar_cpp_collect_form_refs_in(tail(expr), want, acc)
    elif symbolp(expr):
        s = str(expr)
        if (((want is None) or (s in want)) and (not (s in acc))):
            return map_put(acc, s, True)
        else:
            return acc
    else:
        return acc

# Single-pass symbol collector inserting every referenced symbol name in `expr` into HAMT set `acc` (O(|expr|)).
def xar_cpp_collect_form_refs(expr, acc):
    return xar_cpp_collect_form_refs_in(expr, None, acc)

# Fused single-pass AST walk collecting both `(setq sym ...)` targets and referenced symbols in `want` (when non-nil).
def xar_cpp_collect_muts_and_used(expr, want, muts, used):
    if pairp(expr):
        a = head(expr)
        if symbolp(a):
            if al_eq(a, sym("quote")):
                return (muts, used)
            elif al_eq(a, sym("quasiquote")):
                if ((not (want is None)) and pairp(tail(expr))):
                    return (muts, xar_cpp_collect_qq_refs_in(head(tail(expr)), 1, want, used))
                else:
                    return (muts, used)
            elif (al_eq(a, sym("setq")) and pairp(tail(expr)) and symbolp(head(tail(expr)))):
                sv = str(head(tail(expr)))
                m1 = (muts if (sv in muts) else map_put(muts, sv, True))
                u1 = (
                    map_put(used, sv, True)
                    if ((not (want is None)) and (sv in want) and (not (sv in used)))
                    else used
                )
                u2 = (
                    map_put(u1, "setq", True)
                    if ((not (want is None)) and ("setq" in want) and (not ("setq" in u1)))
                    else u1
                )
                return xar_cpp_collect_muts_and_used(tail(tail(expr)), want, m1, u2)
            else:
                u1 = (
                    (lambda s: (map_put(used, s, True) if ((s in want) and (not (s in used))) else used))(str(a))
                    if (not (want is None))
                    else used
                )
                return xar_cpp_collect_muts_and_used(tail(expr), want, muts, u1)
        elif pairp(a):
            m1, u1 = xar_cpp_collect_muts_and_used(a, want, muts, used)
            return xar_cpp_collect_muts_and_used(tail(expr), want, m1, u1)
        else:
            return xar_cpp_collect_muts_and_used(tail(expr), want, muts, used)
    elif ((not (want is None)) and symbolp(expr)):
        s = str(expr)
        if ((s in want) and (not (s in used))):
            return (muts, map_put(used, s, True))
        else:
            return (muts, used)
    else:
        return (muts, used)

# Check whether a form is a `def`/`defun`/`def-`/`defun-local`/`defmacro` callable declaration.
def xar_cpp_is_fn_or_macro_p(f):
    return (
        (
            (
                al_or(
                    (
                        xar_fn_hdr_p(head(tail(f)))
                        if (al_eq(head(f), sym("def")) or
                            al_eq(head(f), sym("defun")) or
                            al_eq(head(f), sym("def-")) or
                            al_eq(head(f), sym("defun-local")))
                        else None
                    ),
                    lambda: (al_eq(head(f), sym("defmacro")) and symbolp(head(tail(f))))
                )
                if (xar_proper_list_len(f) >= 3)
                else None
            )
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Extract the raw name and kind tag of a `def`/`defmacro` form, or `nil`.
def xar_cpp_fn_form_info(f):
    if (not al_truthy(xar_cpp_is_fn_or_macro_p(f))):
        return (None, None)
    else:
        hn = head(f)
        if al_eq(hn, sym("defmacro")):
            return (str(head(tail(f))), "macro")
        else:
            _fsym, fraw, _tps = xar_split_fn_hdr(head(tail(f)))
            return (fraw, ("local" if (al_eq(hn, sym("def-")) or al_eq(hn, sym("defun-local"))) else "pub"))

# Emit `struct Name;` forward declarations for surviving structs in `forms` right before function prototypes.
def xar_cpp_collect_struct_fwds_loop(forms, idx, last_ty, env, stbl, acc):
    if (forms is None):
        return bytes_concat(reverse(acc))
    else:
        f = head(forms)
        rem = tail(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            (al_eq(head(f), sym("struct")) or al_eq(head(f), sym("defstruct"))) and
            pairp(tail(f)) and
            (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
            _ssym, sname_raw, tparams = xar_split_type_hdr(head(tail(f)))
            kw = xar_env_kw(env)
            cm = xar_env_curmod(env)
            cname = xar_cpp_decl_pascal(sname_raw, cm, stbl, kw)
            if (not al_equal(last_ty.get(cname), idx)):
                return xar_cpp_collect_struct_fwds_loop(rem, al_wrap((idx + 1)), last_ty, env, stbl, acc)
            else:
                tvars, _tpset = xar_cpp_disambig_tparams(tparams, kw, env, stbl, [cname])
                tdecl = xar_cpp_fmt_tparams_decl(tvars, None)
                return xar_cpp_collect_struct_fwds_loop(rem, al_wrap((idx + 1)), last_ty, env, stbl, cons((tdecl + "struct " + cname + ";\n"), acc))
        else:
            return xar_cpp_collect_struct_fwds_loop(rem, al_wrap((idx + 1)), last_ty, env, stbl, acc)

# Collect forward declarations and the set of forward-declared C++ function names in O(N).
def xar_cpp_collect_fwd_decls_loop(forms, idx, last_val, want_fns, seen_refs, env, stbl, acc, fwd_set):
    if (forms is None):
        return (("" if (acc is None) else (bytes_concat(reverse(acc)) + "\n")), fwd_set)
    else:
        f = head(forms)
        rem = tail(forms)
        skip_seen = (
            pairp(f) and
            (symbolp(head(f)) and (al_eq(head(f), sym("export")) or al_eq(head(f), sym("import"))))
        )
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        fraw, ktag = xar_cpp_fn_form_info(f)
        cn = (None if (fraw is None) else xar_cpp_fn_name_for(fraw, cm, kw))
        is_surv = (True if (fraw is None) else al_equal(last_val.get(cn), idx))
        needs_fwd = (
            (al_bool((fraw in seen_refs)) if al_truthy(is_surv) else None)
            if (not (fraw is None))
            else None
        )
        proto = (xar_cpp_render_defun_proto(f, ktag, env, stbl) if al_truthy(needs_fwd) else "")
        has_p = al_bool((al_len(proto) > 0))
        acc2 = (cons(proto, acc) if al_truthy(has_p) else acc)
        fwd2 = (map_put(fwd_set, cn, True) if al_truthy(has_p) else fwd_set)
        seen2 = (
            seen_refs
            if (al_truthy(skip_seen) or (not al_truthy(is_surv)))
            else xar_cpp_collect_form_refs_in(f, want_fns, seen_refs)
        )
        return xar_cpp_collect_fwd_decls_loop(rem, al_wrap((idx + 1)), last_val, want_fns, seen2, env, stbl, acc2, fwd2)

# Render a top-level or namespace `def`/`defun`/`def-`/`defmacro` as a clean C++20 function or `inline const auto`.
def xar_cpp_render_defun_env(form, kind_tag, env0, stbl):
    _fn_sym, fn_raw, tparams0 = xar_split_fn_hdr(head(tail(form)))
    tparams_all, evars = xar_partition_tparams(tparams0)
    lenvs = xar_t12_len_tparams(form, tparams_all)
    tparams = xar_t12_strip_len_tps(tparams_all, lenvs, None)
    params = head(tail(tail(form)))
    rest = tail(tail(tail(form)))
    kw = xar_env_kw(env0)
    cm = xar_env_curmod(env0)
    fn_name = xar_cpp_fn_name_for(fn_raw, cm, kw)
    mod_ctx = xar_env_to_mod_ctx(env0)
    fwd_fns = stbl.get("__cpp_fwd_fns")
    was_fwd = (al_bool((not (fwd_fns is None))) and al_bool((fn_name in fwd_fns)))
    tvars, tpset0 = xar_cpp_disambig_tparams(tparams, kw, env0, stbl, None)
    tpset = xar_t12_tpset_with_lens(tpset0, lenvs)
    bounds = xar_tparam_bounds(tparams, xar_hdr_constraints(head(tail(form))), None)
    evset = (None if (evars is None) else xar_tparam_strs_to_set(evars, {}))
    stbl_tp = xar_stbl_with_evset(xar_stbl_with_tpset(stbl, tpset), evset)
    tdecl = (xar_t15_cpp_tparams_decl(head(tail(form)), tvars, bounds, env0, stbl_tp, kw, tpset) if (not (xar_t15_where(head(tail(form))) is None)) else (xar_cpp_tparams_decl_b(tvars, bounds, env0, stbl, kw, None, None) if al_truthy(xar_any_bounds_p(bounds)) else xar_cpp_fmt_tparams_decl_opts(tvars, al_bool((not al_truthy(was_fwd))), None)))
    if (not ((params is None) or pairp(params) or symbolp(params))):
        return ("inline const auto " + fn_name + " = " + xar_cpp_render_expr(params, env0, stbl) + ";\n\n")
    else:
        has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body = xar_split_defun_parts_ev(rest, evset)
        ret_ty_expr, has_rpred, rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
        pnames, ptypes, has_rest, param_reqs, uniq_ps, env1 = xar_cpp_bind_params(params, al_equal(kind_tag, "macro"), env0, stbl_tp)
        is_mac = al_equal(kind_tag, "macro")
        reqs = xar_append_fast(param_reqs, reqs0)
        ens = (cons(rpred, ens0) if al_truthy(has_rpred) else ens0)
        want_ps = (None if (params is None) else xar_cpp_param_raw_set(params, is_mac, {}))
        muts0, used0 = xar_cpp_collect_muts_and_used(body, want_ps, {}, {})
        muts = (None if al_num_eq(al_len(map_keys(muts0)), 0) else muts0)
        stbl_in = map_put(map_put(xar_cpp_stbl_in_fn(stbl_tp), "__cpp_muts", muts), "__cpp_cur_ret_ty", None)
        stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, stbl_in)
        stbl_fn = xar_cpp_record_param_lists(pnames, params, is_mac, env1, stbl_fn0)
        inferred_mv = (0 if al_truthy(has_ret) else xar_cpp_body_values_arity(body))
        multi_ret = al_or(
            (xar_cpp_multi_ret_ty_p(ret_ty_expr) if al_truthy(has_ret) else None),
            lambda: al_bool((inferred_mv >= 2))
        )
        ret_ann = (xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset) if al_truthy(has_ret) else (xar_cpp_tuple_alval_loop(inferred_mv, None) if (inferred_mv >= 2) else "AlVal"))
        ret_mode = ("ret" if (al_equal(ret_ann, "AlVal") or al_num_eq(al_len(ret_ann), 0)) else "ret-typed")
        stbl_body = (
            map_put(stbl_fn, "__cpp_cur_ret_ty", ret_ann)
            if al_equal(ret_mode, "ret-typed")
            else map_put(stbl_fn, "__cpp_cur_ret_ty", None)
        )
        uniq_all = (
            xar_append_fast(uniq_ps, [("-> " + str(ret_ty_expr))])
            if (al_truthy(has_ret) and al_truthy(xar_ty_is_unique_p(ret_ty_expr)))
            else uniq_ps
        )
        cap_s = (xar_fmt_cap_spec(cap_spec) if al_truthy(has_cap) else (string_join(evars, " ") if (not (evars is None)) else None))
        kind_cmt = ("// local\n" if al_equal(kind_tag, "local") else ("// macro\n" if al_truthy(is_mac) else ""))
        cap_cmt = ("" if (cap_s is None) else ("// effects: " + xar_cpp_sanitize_comment(cap_s, None) + "\n"))
        uniq_cmt = (
            ""
            if (uniq_all is None)
            else ("// !unique: " + xar_cpp_sanitize_comment(string_join(uniq_all, ", "), None) + "\n")
        )
        used1 = (
            used0
            if ((want_ps is None) or (reqs is None))
            else xar_cpp_collect_form_refs_in(reqs, want_ps, used0)
        )
        used2 = (
            used1
            if ((want_ps is None) or (ens is None))
            else xar_cpp_collect_form_refs_in(ens, want_ps, used1)
        )
        used_syms = (
            used2
            if ((want_ps is None) or (decs is None))
            else xar_cpp_collect_form_refs_in(decs, want_ps, used2)
        )
        dec_s = xar_cpp_render_contract_comments(decs, "decreases", env1, stbl_fn, None)
        req_s = xar_cpp_render_contract_asserts(reqs, "requires", env1, stbl_fn, None)
        pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, is_mac)
        bstr = (xar_cpp_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None) if (ens is None) else ((xar_cpp_render_contract_comments(ens, "ensures", env1, stbl_fn, None) + xar_cpp_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None)) if al_truthy(multi_ret) else (
            lambda res_nm, env_ens:
                (
                    lambda stbl_ens:
                        (
                            lambda res_bind:
                                (res_bind + xar_cpp_render_contract_asserts(ens, "ensures", env_ens, stbl_ens, None) + "  return " + res_nm + ";\n")
                        )((
                                ("  const " + ret_ann + " " + res_nm + " = " + xar_cpp_render_ret_expr(head(body), env1, stbl_body) + ";\n")
                                if (pairp(body) and (tail(body) is None) and (not al_truthy(xar_cpp_compound_form_p(head(body)))))
                                else ("  const " + ret_ann + " " + res_nm + " = [&]() -> " + ret_ann + " {\n" + xar_cpp_render_stmts(body, ret_mode, 2, env1, stbl_body, None, None) + "  }();\n")
                            ))
                )((
                        map_put(stbl_fn, ("__cpp_ltype_" + res_nm), ret_ann)
                        if (stringp(ret_ann) and (not al_equal(ret_ann, "AlVal")))
                        else stbl_fn
                    ))
        )(*(xar_cpp_env_alloc(sym("result"), env1)))))
        return (kind_cmt + cap_cmt + uniq_cmt + tdecl + "[[nodiscard]] " + ret_ann + " " + fn_name + "(" + pstr + ") {\n" + dec_s + req_s + bstr + "}\n\n")

# Prepare deduplicated C++20 struct field names, constructor param names, and field types (boxing recursive/incomplete types in `AlBox<T>`).
def xar_cpp_prep_struct_fields(fields, env, stbl, kw, tpset, box_set, acc_fn, acc_pn, acc_t, seen_f):
    if (not pairp(fields)):
        return (reverse(acc_fn), reverse(acc_pn), reverse(acc_t))
    else:
        fsym, has_ty, ty = xar_split_typed_item(head(fields))
        fbase = xar_cpp_sanitize_ident(str(fsym), kw)
        fnm = (xar_mangle_fresh(fbase, 2, seen_f, seen_f) if (fbase in seen_f) else fbase)
        pnm = fnm
        stbl_b = (stbl if ((box_set is None) or (stbl is None)) else map_put(stbl, "__cpp_box_types", box_set))
        fty = (xar_cpp_render_type_tp(ty, kw, env, stbl_b, tpset) if al_truthy(has_ty) else "AlVal")
        return xar_cpp_prep_struct_fields(tail(fields), env, stbl, kw, tpset, box_set, cons(fnm, acc_fn), cons(pnm, acc_pn), cons(fty, acc_t), map_put(seen_f, fnm, True))

# Format C++20 struct member declarations as 2-space indented `Type field;` lines.
def xar_cpp_struct_field_lines(fnames, ftypes, acc):
    if (fnames is None):
        return bytes_concat(reverse(acc))
    else:
        return xar_cpp_struct_field_lines(tail(fnames), tail(ftypes), cons(("  " + head(ftypes) + " " + head(fnames) + ";\n"), acc))

# Format brace-initializer arguments as comma-separated `std::move(param)` items for C++20 constructors.
def xar_cpp_ctor_inits(pnames, acc):
    if (pnames is None):
        return string_join(reverse(acc), ", ")
    else:
        return xar_cpp_ctor_inits(tail(pnames), cons(("std::move(" + head(pnames) + ")"), acc))

# Render `(struct ...)` / `(defstruct ...)` as a C++20 `struct Name { ... };` plus an inline `make_name` constructor unless user-defined.
def xar_cpp_render_defstruct_env(form, env, stbl, fwd_types, box_set):
    _ssym, sname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    slow = string_downcase(sname_raw)
    cname = xar_cpp_decl_pascal(sname_raw, cm, stbl, kw)
    was_fwd = (al_bool((not (fwd_types is None))) and al_bool((slow in fwd_types)))
    tvars, tpset = xar_cpp_disambig_tparams(tparams, kw, env, stbl, [cname])
    tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, al_bool((not al_truthy(was_fwd))), None)
    tdecl_ctor = xar_cpp_fmt_tparams_decl(tvars, None)
    tuse = xar_cpp_fmt_tparams_use(tvars)
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    fields = xar_struct_fields_ctx(form, stbl_tp, ({} if (tpset is None) else tpset), xar_env_to_mod_ctx(env))
    bset = map_put(({} if (box_set is None) else box_set), slow, True)
    fnames, pnames, ftypes = xar_cpp_prep_struct_fields(fields, env, stbl_tp, kw, tpset, bset, None, None, None, {})
    sdef = (
        (tdecl + "struct " + cname + " {};\n\n")
        if (fnames is None)
        else (tdecl + "struct " + cname + " {\n" + xar_cpp_struct_field_lines(fnames, ftypes, None) + "};\n\n")
    )
    make_raw = ("make-" + sname_raw)
    user_has_make = al_bool((not (xar_env_rmap(env).get(make_raw) is None)))
    make_fn = xar_cpp_sanitize_ident(make_raw, kw)
    ctor = (
        ""
        if al_truthy(user_has_make)
        else (tdecl_ctor + "[[nodiscard]] inline " + cname + tuse + " " + make_fn + "(" + xar_cpp_ctor_params(pnames, ftypes, None) + ") {\n" + "  return " + cname + tuse + "{" + xar_cpp_ctor_inits(pnames, None) + "};\n" + "}\n\n")
    )
    return (sdef + ctor)

# Collect PascalCase names of a `data`/`deftype` ADT and all its variants for seeding template-parameter disambiguation.
def xar_cpp_data_decl_names(variants, tname, cm, stbl, kw, single_same, acc):
    if (variants is None):
        return cons(tname, acc)
    else:
        v = head(variants)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw)
        vname = ((vname0 + "Variant") if ((not al_truthy(single_same)) and al_equal(vname0, tname)) else vname0)
        return xar_cpp_data_decl_names(tail(variants), tname, cm, stbl, kw, single_same, cons(vname, cons(vname0, acc)))

# Check whether a type AST expression references any type name in `tset` (for recursive or forward-referenced types).
def xar_cpp_ty_refs_set_p(ty, tset):
    if (tset is None):
        return None
    elif symbolp(ty):
        _isb, nm = xar_strip_bang(string_downcase(str(ty)))
        return al_bool((nm in tset))
    elif (pairp(ty) and symbolp(head(ty))):
        _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        if (hn in tset):
            return True
        elif (al_equal(hn, "?") or al_equal(hn, "tuple") or al_equal(hn, "pair") or al_equal(hn, "struct")):
            return xar_cpp_ty_list_refs_set_p(tail(ty), tset)
        else:
            return None
    else:
        return None

# Check whether any type expression in a list references a type in `tset`.
def xar_cpp_ty_list_refs_set_p(tys, tset):
    if (not pairp(tys)):
        return None
    elif al_truthy(xar_cpp_ty_refs_set_p(head(tys), tset)):
        return True
    else:
        return xar_cpp_ty_list_refs_set_p(tail(tys), tset)

# Collect into `acc` every type name from `cand-set` referenced directly (or inside `?`/`pair`/`tuple`) by `ty`.
def xar_cpp_collect_ty_refs(ty, cand_set, acc):
    if (cand_set is None):
        return acc
    elif symbolp(ty):
        _isb, nm = xar_strip_bang(string_downcase(str(ty)))
        if (nm in cand_set):
            return map_put(acc, nm, True)
        else:
            return acc
    elif (pairp(ty) and symbolp(head(ty))):
        _isb, hn = xar_strip_bang(string_downcase(str(head(ty))))
        a1 = (map_put(acc, hn, True) if (hn in cand_set) else acc)
        return xar_cpp_collect_ty_list_refs(tail(ty), cand_set, a1)
    else:
        return acc

# Collect type references across a list of type expressions.
def xar_cpp_collect_ty_list_refs(tys, cand_set, acc):
    if (not pairp(tys)):
        return acc
    else:
        return xar_cpp_collect_ty_list_refs(tail(tys), cand_set, xar_cpp_collect_ty_refs(head(tys), cand_set, acc))

# Collect type references from a list of struct/variant field descriptors.
def xar_cpp_collect_fields_ty_refs(fields, cand_set, acc):
    if (not pairp(fields)):
        return acc
    else:
        _fs, has_ty, ty = xar_split_typed_item(head(fields))
        return xar_cpp_collect_fields_ty_refs(tail(fields), cand_set, (xar_cpp_collect_ty_refs(ty, cand_set, acc) if al_truthy(has_ty) else acc))

# Collect type references across all variants of a `(data ...)` / `(deftype ...)` form.
def xar_cpp_collect_variants_ty_refs(vs, cand_set, acc):
    if (not pairp(vs)):
        return acc
    else:
        v = head(vs)
        return xar_cpp_collect_variants_ty_refs(tail(vs), cand_set, (xar_cpp_collect_fields_ty_refs(tail(v), cand_set, acc) if pairp(v) else acc))

# Test whether any variant field in a `(data ...)` / `(deftype ...)` form references `tlow` (self-recursive ADT).
def xar_cpp_fields_ref_self_p(fields, tlow):
    if (not pairp(fields)):
        return None
    else:
        _fs, has_ty, ty = xar_split_typed_item(head(fields))
        if (al_truthy(has_ty) and al_truthy(xar_cpp_ty_refs_set_p(ty, map_put({}, tlow, True)))):
            return True
        else:
            return xar_cpp_fields_ref_self_p(tail(fields), tlow)

# Test whether any variant of an ADT is self-recursive.
def xar_cpp_data_is_self_rec_p(variants, tlow):
    if (not pairp(variants)):
        return None
    else:
        v = head(variants)
        if (pairp(v) and al_truthy(xar_cpp_fields_ref_self_p(tail(v), tlow))):
            return True
        else:
            return xar_cpp_data_is_self_rec_p(tail(variants), tlow)

# Collect variant type expressions (`Variant` or `Variant<A>`) for `using Name = std::variant<...>;`.
def xar_cpp_data_variant_types(variants, tname, tvars, cm, stbl, kw, single_same, acc):
    if (variants is None):
        return reverse(acc)
    else:
        v = head(variants)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw)
        vname = ((vname0 + "Variant") if ((not al_truthy(single_same)) and al_equal(vname0, tname)) else vname0)
        tuse = xar_cpp_fmt_tparams_use(tvars)
        return xar_cpp_data_variant_types(tail(variants), tname, tvars, cm, stbl, kw, single_same, cons((vname + tuse), acc))

# Emit forward `struct Variant;` declarations (with `= AlVal` defaults on first decl) for recursive or forward-referenced C++20 ADTs.
def xar_cpp_render_data_fwd_decls(variants, tname, tvars, cm, stbl, kw, single_same, acc):
    if (variants is None):
        return bytes_concat(reverse(acc))
    else:
        v = head(variants)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vname0 = xar_cpp_decl_pascal(vraw, cm, stbl, kw)
        vname = ((vname0 + "Variant") if ((not al_truthy(single_same)) and al_equal(vname0, tname)) else vname0)
        tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, True, None)
        return xar_cpp_render_data_fwd_decls(tail(variants), tname, tvars, cm, stbl, kw, single_same, cons((tdecl + "struct " + vname + ";\n"), acc))

# Render each `(data ...)` / `(deftype ...)` ADT variant as a C++20 `struct` definition.
def xar_cpp_render_data_variants(variants, env, tname, tvars, tpset, stbl, kw, single_same, with_defs, box_set, acc):
    if (variants is None):
        return bytes_concat(reverse(acc))
    else:
        v = head(variants)
        vraw = (str(head(v)) if pairp(v) else str(v))
        vname0 = xar_cpp_decl_pascal(vraw, xar_env_curmod(env), stbl, kw)
        vname = ((vname0 + "Variant") if ((not al_truthy(single_same)) and al_equal(vname0, tname)) else vname0)
        fields = (tail(v) if pairp(v) else None)
        tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, with_defs, None)
        fnames, _pnames, ftypes = xar_cpp_prep_struct_fields(fields, env, stbl, kw, tpset, box_set, None, None, None, {})
        vdef = (
            (tdecl + "struct " + vname + " {};\n\n")
            if (fnames is None)
            else (tdecl + "struct " + vname + " {\n" + xar_cpp_struct_field_lines(fnames, ftypes, None) + "};\n\n")
        )
        return xar_cpp_render_data_variants(tail(variants), env, tname, tvars, tpset, stbl, kw, single_same, with_defs, box_set, cons(vdef, acc))

# Render an algebraic `(data ...)` / `(deftype ...)` type as variant structs + `using Name = std::variant<...>;` (or `std::monostate` when empty).
def xar_cpp_render_data_env(form, env, stbl, fwd_types, box_set):
    _tsym, tname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    tlow = string_downcase(tname_raw)
    tname = xar_cpp_decl_pascal(tname_raw, cm, stbl, kw)
    vs = tail(tail(form))
    single_same = (
        (
            (
                lambda v0:
                    (
                        lambda vraw:
                            al_equal(xar_cpp_decl_pascal(vraw, cm, stbl, kw), tname)
                    )((str(head(v0)) if pairp(v0) else str(v0)))
            )(head(vs))
            if (tail(vs) is None)
            else None
        )
        if pairp(vs)
        else None
    )
    decl_names = xar_cpp_data_decl_names(vs, tname, cm, stbl, kw, single_same, None)
    was_fwd = (al_bool((not (fwd_types is None))) and al_bool((tlow in fwd_types)))
    tvars, tpset = xar_cpp_disambig_tparams(tparams, kw, env, stbl, decl_names)
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    tdecl_def = xar_cpp_fmt_tparams_decl_opts(tvars, True, None)
    is_rec = (
        (xar_cpp_data_is_self_rec_p(vs, tlow) if (not (vs is None)) else None)
        if (not al_truthy(single_same))
        else None
    )
    vtypes = xar_cpp_data_variant_types(vs, tname, tvars, cm, stbl, kw, single_same, None)
    bset = map_put(({} if (box_set is None) else box_set), tlow, True)
    alias_def = ("" if al_truthy(single_same) else ((tdecl_def + "using " + tname + " = std::monostate;\n\n") if (vtypes is None) else (tdecl_def + "using " + tname + " = std::variant<" + string_join(vtypes, ", ") + ">;\n\n")))
    if al_truthy(was_fwd):
        return xar_cpp_render_data_variants(vs, env, tname, tvars, tpset, stbl_tp, kw, single_same, None, bset, None)
    elif al_truthy(is_rec):
        return (xar_cpp_render_data_fwd_decls(vs, tname, tvars, cm, stbl, kw, single_same, None) + alias_def + xar_cpp_render_data_variants(vs, env, tname, tvars, tpset, stbl_tp, kw, single_same, None, bset, None))
    else:
        return (xar_cpp_render_data_variants(vs, env, tname, tvars, tpset, stbl_tp, kw, single_same, True, bset, None) + alias_def)

# Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` declaration as a C++20 `using` alias.
def xar_cpp_render_type_alias_env(form, env, stbl):
    _tsym, tname_raw, tparams = xar_split_type_hdr(head(tail(form)))
    kw = xar_env_kw(env)
    cname = xar_cpp_decl_pascal(tname_raw, xar_env_curmod(env), stbl, kw)
    tvars, tpset = xar_cpp_disambig_tparams(tparams, kw, env, stbl, [cname])
    tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, True, None)
    stbl_tp = xar_stbl_with_hdr_params(stbl, tpset, tparams)
    rhs = xar_cpp_render_type_tp(head(tail(tail(form))), kw, env, stbl_tp, tpset)
    return (tdecl + "using " + cname + " = " + rhs + ";\n\n")

# Render `(import ...)` forms as clean C++20 `// using ...` / `// namespace ...` comments.
def xar_cpp_render_import(args, kw):
    if ((args is None) or (not symbolp(head(args)))):
        return ""
    else:
        mraw = str(head(args))
        ns = xar_cpp_fmt_mod_path(mraw, kw)
        has_al, alias, has_on, onlys = xar_parse_import_opts(tail(args), None, None, None, None)
        if (al_truthy(has_on) and al_truthy(xar_proper_list_p(onlys))):
            return ("// using " + xar_cpp_sanitize_comment(
                (ns + "::{" + string_join(xar_export_names(onlys, None), ", ") + "}"),
                None
            ) + "\n")
        elif al_truthy(has_al):
            return ("// namespace " + xar_cpp_sanitize_comment((xar_cpp_sanitize_ident(str(alias), kw) + " = " + ns), None) + "  (import " + xar_cpp_sanitize_comment(mraw, None) + ")\n")
        else:
            return ("// using namespace " + xar_cpp_sanitize_comment(ns, None) + "  (import " + xar_cpp_sanitize_comment(mraw, None) + ")\n")

# Compute last-definition indices for value/type deduplication plus the set of raw value names defined in this scope.
def xar_cpp_scope_last_defs(forms, idx, env, stbl, last_val, last_ty, all_tys, raw_vals):
    if (forms is None):
        return (last_val, last_ty, all_tys, raw_vals)
    else:
        f = head(forms)
        rem = tail(forms)
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        if (not (pairp(f) and symbolp(head(f)))):
            return xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, last_val, last_ty, all_tys, raw_vals)
        else:
            hn = str(head(f))
            flen = xar_proper_list_len(f)
            if al_truthy(xar_cpp_is_fn_or_macro_p(f)):
                fraw, _kt = xar_cpp_fn_form_info(f)
                cn = xar_cpp_fn_name_for(fraw, cm, kw)
                return xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, map_put(last_val, cn, idx), last_ty, all_tys, map_put(raw_vals, fraw, True))
            elif (al_equal(hn, "defvar") and (flen >= 2) and symbolp(head(tail(f)))):
                raw = str(head(tail(f)))
                vn = xar_cpp_sanitize_ident(raw, kw)
                return xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, map_put(last_val, vn, idx), last_ty, all_tys, map_put(raw_vals, raw, True))
            elif ((al_truthy(xar_str_eq2(hn, "struct", "defstruct")) or
                    al_truthy(xar_str_eq2(hn, "data", "deftype")) or
                    al_equal(hn, "type") or
                    al_equal(hn, "newtype")) and
                (flen >= 2) and
                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))):
                _ts, traw, _tps = xar_split_type_hdr(head(tail(f)))
                cn = xar_cpp_decl_pascal(traw, cm, stbl, kw)
                tlow = string_downcase(traw)
                return xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, last_val, map_put(last_ty, cn, idx), (all_tys if al_equal(hn, "type") else map_put(all_tys, tlow, True)), raw_vals)
            else:
                return xar_cpp_scope_last_defs(rem, al_wrap((idx + 1)), env, stbl, last_val, last_ty, all_tys, raw_vals)

# Collect raw names of functions, macros, and `defvar`s directly defined inside a module body.
def xar_cpp_mod_local_vals(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        rem = tail(forms)
        if al_truthy(xar_cpp_is_fn_or_macro_p(f)):
            fraw, _kt = xar_cpp_fn_form_info(f)
            return xar_cpp_mod_local_vals(rem, map_put(acc, fraw, True))
        elif (pairp(f) and
            symbolp(head(f)) and
            al_eq(head(f), sym("defvar")) and
            pairp(tail(f)) and
            symbolp(head(tail(f)))):
            return xar_cpp_mod_local_vals(rem, map_put(acc, str(head(tail(f))), True))
        else:
            return xar_cpp_mod_local_vals(rem, acc)

# Check whether an expression references any symbol in `outer-vals` that is not shadowed by `local-vals`.
def xar_cpp_expr_refs_outer_p(expr, outer_vals, local_vals):
    if symbolp(expr):
        s = str(expr)
        return (al_bool((s in outer_vals)) and al_bool((not (s in local_vals))))
    elif (not pairp(expr)):
        return None
    elif (symbolp(head(expr)) and
        (al_eq(head(expr), sym("quote")) or al_eq(head(expr), sym("quasiquote")))):
        return None
    else:
        return al_or(
            xar_cpp_expr_refs_outer_p(head(expr), outer_vals, local_vals),
            lambda: xar_cpp_expr_refs_outer_p(tail(expr), outer_vals, local_vals)
        )

# Check whether an inline `(module ...)` body references any enclosing-scope `def`/`defmacro`/`defvar`.
def xar_cpp_mod_refs_outer_p(mod_body, raw_vals):
    if al_num_eq(al_len(map_keys(raw_vals)), 0):
        return None
    else:
        lvals = xar_cpp_mod_local_vals(mod_body, {})
        return xar_cpp_expr_refs_outer_p(mod_body, raw_vals, lvals)

# Test whether a top-level/module form is a type declaration (`struct`/`defstruct`/`data`/`deftype`/`type`).
def xar_cpp_type_decl_form_p(f):
    return (
        (
            (
                lambda hn, flen:
                    al_or(
                        (
                            (
                                al_bool((flen >= 2)) and
                                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))
                            )
                            if al_truthy(al_or(xar_str_eq2(hn, "struct", "defstruct"), lambda: xar_str_eq2(hn, "data", "deftype")))
                            else None
                        ),
                        lambda: (
                            (al_equal(hn, "type") or al_equal(hn, "newtype")) and
                            (
                                al_bool((flen >= 3)) and
                                (symbolp(head(tail(f))) or (pairp(head(tail(f))) and symbolp(head(head(tail(f))))))
                            )
                        )
                    )
            )(str(head(f)), xar_proper_list_len(f))
            if symbolp(head(f))
            else None
        )
        if pairp(f)
        else None
    )

# Collect type references from an impl's member parameter and return annotations for C++20 forward decls.
def xar_cpp_impl_ty_refs_loop(ds, all_tys, acc):
    if (ds is None):
        return acc
    else:
        params, has_ret, ret = xar_def_sig_parts(head(ds))
        a1 = xar_cpp_collect_fields_ty_refs(params, all_tys, acc)
        a2 = (xar_cpp_collect_ty_refs(ret, all_tys, a1) if al_truthy(has_ret) else a1)
        return xar_cpp_impl_ty_refs_loop(tail(ds), all_tys, a2)

# Identify sibling `struct`/`data` types referenced before their definition (including top-level types
# used in caller-side impl prototypes hoisted into an earlier module namespace) so they get forward decls.
def xar_cpp_find_fwd_types(forms, idx, last_ty, all_tys, defined, env, stbl, need_fwd):
    if (forms is None):
        return need_fwd
    else:
        f = head(forms)
        rem = tail(forms)
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        if (pairp(f) and symbolp(head(f)) and al_equal(str(head(f)), "import")):
            return xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, defined, xar_cpp_env_apply_import(env, f, stbl), stbl, need_fwd)
        elif al_truthy(xar_impl_form_p(f)):
            traw, ty = xar_impl_hdr(f)
            tkey = xar_resolve_trait_key_env(traw, env, stbl)
            tmod = xar_trait_key_mod(tkey, stbl)
            hoisted = (
                (al_bool((cm is None)) and al_bool((not (tmod is None)))) or
                (al_equal(cm, tmod) and al_bool((not (xar_trait_form_of(tkey, stbl) is None))))
            )
            nf2 = (
                (
                    lambda refs:
                        xar_cpp_mark_undef_refs(map_keys(refs), {}, "", need_fwd)
                )(xar_cpp_impl_ty_refs_loop(xar_impl_members(f), all_tys, xar_cpp_collect_ty_refs(ty, all_tys, {})))
                if al_truthy(hoisted)
                else need_fwd
            )
            return xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, defined, env, stbl, nf2)
        elif (not al_truthy(xar_cpp_type_decl_form_p(f))):
            return xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, defined, env, stbl, need_fwd)
        else:
            hn = str(head(f))
            _ts, traw, _tps = xar_split_type_hdr(head(tail(f)))
            cn = xar_cpp_decl_pascal(traw, cm, stbl, kw)
            tlow = string_downcase(traw)
            if (not al_equal(last_ty.get(cn), idx)):
                return xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, defined, env, stbl, need_fwd)
            else:
                refs = ((
                    lambda fields:
                        xar_cpp_collect_fields_ty_refs(fields, all_tys, {})
                )(xar_struct_fields_ctx(f, stbl, {}, xar_env_to_mod_ctx(env))) if al_truthy(xar_str_eq2(hn, "struct", "defstruct")) else (xar_cpp_collect_variants_ty_refs(tail(tail(f)), all_tys, {}) if al_truthy(xar_str_eq2(hn, "data", "deftype")) else (xar_cpp_collect_ty_refs(head(tail(tail(f))), all_tys, {}) if (al_equal(hn, "type") or al_equal(hn, "newtype")) else {})))
                nf2 = xar_cpp_mark_undef_refs(map_keys(refs), defined, tlow, need_fwd)
                return xar_cpp_find_fwd_types(rem, al_wrap((idx + 1)), last_ty, all_tys, map_put(defined, tlow, True), env, stbl, nf2)

# Add any referenced type in `ks` that is neither already defined nor equal to `self-low` into `need-fwd`.
def xar_cpp_mark_undef_refs(ks, defined, self_low, need_fwd):
    if (ks is None):
        return need_fwd
    else:
        k = head(ks)
        return xar_cpp_mark_undef_refs(tail(ks), defined, self_low, (need_fwd if (al_equal(k, self_low) or (k in defined)) else map_put(need_fwd, k, True)))

# Emit forward declarations (`struct B;` or variant structs + `using B = std::variant<...>;`) for sibling types referenced before definition.
def xar_cpp_emit_fwd_types_loop(forms, idx, last_ty, need_fwd, env, stbl, acc):
    if (forms is None):
        if (acc is None):
            return ""
        else:
            return (bytes_concat(reverse(acc)) + "\n")
    else:
        f = head(forms)
        rem = tail(forms)
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        if (not al_truthy(xar_cpp_type_decl_form_p(f))):
            return xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, acc)
        else:
            hn = str(head(f))
            _ts, traw, tparams = xar_split_type_hdr(head(tail(f)))
            cn = xar_cpp_decl_pascal(traw, cm, stbl, kw)
            tlow = string_downcase(traw)
            if ((not al_equal(last_ty.get(cn), idx)) or (not (tlow in need_fwd))):
                return xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, acc)
            elif al_truthy(xar_str_eq2(hn, "struct", "defstruct")):
                tvars, _tpset = xar_cpp_disambig_tparams(tparams, kw, env, stbl, [cn])
                tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, True, None)
                return xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, cons((tdecl + "struct " + cn + ";\n"), acc))
            elif al_truthy(xar_str_eq2(hn, "data", "deftype")):
                vs = tail(tail(f))
                single_same = (
                    (
                        (
                            lambda v0:
                                (
                                    lambda vraw:
                                        al_equal(xar_cpp_decl_pascal(vraw, cm, stbl, kw), cn)
                                )((str(head(v0)) if pairp(v0) else str(v0)))
                        )(head(vs))
                        if (tail(vs) is None)
                        else None
                    )
                    if pairp(vs)
                    else None
                )
                decl_names = xar_cpp_data_decl_names(vs, cn, cm, stbl, kw, single_same, None)
                tvars, _tpset = xar_cpp_disambig_tparams(tparams, kw, env, stbl, decl_names)
                tdecl = xar_cpp_fmt_tparams_decl_opts(tvars, True, None)
                vtypes = xar_cpp_data_variant_types(vs, cn, tvars, cm, stbl, kw, single_same, None)
                vfwds = xar_cpp_render_data_fwd_decls(vs, cn, tvars, cm, stbl, kw, single_same, None)
                alias = ("" if al_truthy(single_same) else ((tdecl + "using " + cn + " = std::monostate;\n") if (vtypes is None) else (tdecl + "using " + cn + " = std::variant<" + string_join(vtypes, ", ") + ">;\n")))
                return xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, cons((vfwds + alias), acc))
            else:
                return xar_cpp_emit_fwd_types_loop(rem, al_wrap((idx + 1)), last_ty, need_fwd, env, stbl, acc)

# Partition `forms` into Pass 1 (exports, imports, types, and modules in source order) and Pass 2 (`def`/`defmacro`/`defvar`/split module values/exprs).
def xar_cpp_partition_scope(forms, idx, raw_vals, p1, p2, split_mods):
    if (forms is None):
        return (reverse(p1), reverse(p2), split_mods)
    else:
        f = head(forms)
        rem = tail(forms)
        is_pair = (pairp(f) and symbolp(head(f)))
        hn = (str(head(f)) if al_truthy(is_pair) else "")
        flen = (xar_proper_list_len(f) if al_truthy(is_pair) else 0)
        is_mod = (
            (al_equal(hn, "module") and (al_bool((flen >= 2)) and symbolp(head(tail(f)))))
            if al_truthy(is_pair)
            else None
        )
        if al_truthy(is_mod):
            if al_truthy(xar_cpp_mod_refs_outer_p(tail(tail(f)), raw_vals)):
                return xar_cpp_partition_scope(rem, al_wrap((idx + 1)), raw_vals, cons(cons(idx, f), p1), cons(cons(idx, f), p2), map_put(split_mods, idx, True))
            else:
                return xar_cpp_partition_scope(rem, al_wrap((idx + 1)), raw_vals, cons(cons(idx, f), p1), p2, split_mods)
        elif (al_truthy(xar_cpp_type_decl_form_p(f)) or
            al_truthy(xar_trait_form_p(f)) or
            (al_truthy(is_pair) and
                (al_equal(hn, "import") or
                    al_equal(hn, "export") or
                    al_equal(hn, "extern-c") or
                    al_equal(hn, "export-c")))):
            return xar_cpp_partition_scope(rem, al_wrap((idx + 1)), raw_vals, cons(cons(idx, f), p1), p2, split_mods)
        else:
            return xar_cpp_partition_scope(rem, al_wrap((idx + 1)), raw_vals, p1, cons(cons(idx, f), p2), split_mods)

# Build the set of `all-tys` minus `defined` (i.e. types in this scope not yet defined at the current Pass-1 point).
def xar_cpp_diff_sets(ks, defined, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xar_cpp_diff_sets(tail(ks), defined, (acc if (k in defined) else map_put(acc, k, True)))

# Render the Pass 1 (type/import/export) half of a split `(module ...)` and return saved state for its Pass 2 half.
def xar_cpp_render_module_p1(form, env, stbl, annotate, docmap, doc_pfx):
    mname = str(head(tail(form)))
    mlow = string_downcase(mname)
    kw = xar_env_kw(env)
    ns = xar_cpp_fmt_mod_path(mname, kw)
    body = tail(tail(form))
    menv0 = xar_env_with_mod(xar_env_with_used(xar_cpp_env_empty(stbl), xar_env_used(env)), mlow, {}, {})
    menv = xar_cpp_env_seed_top_defs(body, menv0)
    last_val, last_ty, all_tys, raw_vals = xar_cpp_scope_last_defs(body, 0, menv, stbl, {}, {}, {}, {})
    mp1, mp2, msplit = xar_cpp_partition_scope(body, 0, raw_vals, None, None, {})
    need_fwd = xar_cpp_find_fwd_types(body, 0, last_ty, all_tys, {}, menv, stbl, {})
    type_fwds = xar_cpp_emit_fwd_types_loop(body, 0, last_ty, need_fwd, menv, stbl, None)
    menv1, mp1_str, msplit_st = xar_cpp_render_pass1(mp1, last_ty, all_tys, need_fwd, {}, msplit, {}, stbl, annotate, menv, docmap, doc_pfx, None)
    p1_inner = (type_fwds + mp1_str)
    p1_code = (
        ""
        if al_num_eq(al_len(p1_inner), 0)
        else ("namespace " + ns + " {\n\n" + p1_inner + "}  // namespace " + ns + "\n\n")
    )
    state = [ns, body, menv1, last_val, mp2, msplit, msplit_st, doc_pfx, al_bool((al_len(p1_code) > 0))]
    return (p1_code, state)

# Render Pass 1 forms (exports, imports, types, and modules in source order) before function forward decls.
def xar_cpp_render_pass1(items, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, acc):
    if (items is None):
        return (env, bytes_concat(reverse(acc)), split_states)
    else:
        item = head(items)
        idx = head(item)
        f = tail(item)
        rem = tail(items)
        hn = (str(head(f)) if (pairp(f) and symbolp(head(f))) else "")
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        if al_equal(hn, "import"):
            env2 = xar_cpp_env_apply_import(env, f, stbl)
            code = xar_cpp_render_import(tail(f), kw)
            next_is_imp = (
                pairp(rem) and
                (
                    pairp(tail(head(rem))) and
                    (symbolp(head(tail(head(rem)))) and al_equal(str(head(tail(head(rem)))), "import"))
                )
            )
            code2 = ((code + "\n") if ((not al_truthy(next_is_imp)) and (al_len(code) > 0)) else code)
            ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
            return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env2, docmap, doc_pfx, cons(code2, cons(ann, acc)))
        elif al_equal(hn, "export"):
            code = ("// export: " + xar_cpp_sanitize_comment(string_join(xar_export_names(tail(f), None), ", "), None) + "\n\n")
            ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
            return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(ann, acc)))
        elif al_equal(hn, "extern-c"):
            code = xar_render_extern_c(f, env, "cpp")
            ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
            return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(ann, acc)))
        elif al_equal(hn, "export-c"):
            code = xar_render_export_c(f, env, "cpp")
            ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
            return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(ann, acc)))
        elif al_truthy(xar_trait_form_p(f)):
            code = xar_cpp_render_trait_env(f, env, stbl)
            ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
            doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
            return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
        elif al_equal(hn, "module"):
            cpfx = (("m:" + str(idx) + ":") if al_equal(doc_pfx, "t:") else "")
            if (idx in split_mods):
                p1_code, mstate = xar_cpp_render_module_p1(f, env, stbl, annotate, docmap, cpfx)
                ann = (xar_cpp_annotate_line(f) if (al_truthy(annotate) and (al_len(p1_code) > 0)) else "")
                doc = (xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx) if (al_len(p1_code) > 0) else "")
                acc2 = (cons(p1_code, cons(doc, cons(ann, acc))) if (al_len(p1_code) > 0) else acc)
                return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, map_put(split_states, idx, mstate), stbl, annotate, env, docmap, doc_pfx, acc2)
            else:
                code = xar_cpp_render_module_env(f, env, stbl, annotate, docmap, cpfx)
                ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
                doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
                return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
        else:
            _ts, traw, _tps = xar_split_type_hdr(head(tail(f)))
            cn = xar_cpp_decl_pascal(traw, cm, stbl, kw)
            tlow = string_downcase(traw)
            if (not al_equal(last_ty.get(cn), idx)):
                return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, defined, split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, acc)
            else:
                undef_set = xar_cpp_diff_sets(map_keys(all_tys), defined, {})
                code = (xar_cpp_render_defstruct_env(f, env, stbl, fwd_types, undef_set) if al_truthy(xar_str_eq2(hn, "struct", "defstruct")) else (xar_cpp_render_data_env(f, env, stbl, fwd_types, undef_set) if al_truthy(xar_str_eq2(hn, "data", "deftype")) else (xar_t21a_render_cpp_decl(f, env, stbl) if al_equal(hn, "newtype") else xar_cpp_render_type_alias_env(f, env, stbl))))
                ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
                doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
                return xar_cpp_render_pass1(rem, last_ty, all_tys, fwd_types, map_put(defined, tlow, True), split_mods, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))

# Add both bare symbol and trailing `/member` suffix into `acc` so cross-module references match split-module forward decls.
def xar_cpp_add_member_refs(ks, acc):
    if (ks is None):
        return acc
    else:
        s = head(ks)
        sl = xar_last_slash_loop(s, 0, al_len(s), -1)
        a1 = map_put(acc, s, True)
        a2 = (
            map_put(a1, al_sub(s, al_wrap((sl + 1)), al_len(s)), True)
            if ((sl > 0) and (al_wrap((sl + 1)) < al_len(s)))
            else a1
        )
        return xar_cpp_add_member_refs(tail(ks), a2)

# Collect prototypes for functions inside a split module referenced by any earlier form in the enclosing scope.
def xar_cpp_collect_mod_needed_protos(body, idx, last_val, want_refs, menv, stbl, acc):
    if (body is None):
        return bytes_concat(reverse(acc))
    else:
        f = head(body)
        kw = xar_env_kw(menv)
        cm = xar_env_curmod(menv)
        fraw, ktag = xar_cpp_fn_form_info(f)
        is_surv = (
            al_bool((not (fraw is None))) and
            al_equal(last_val.get(xar_cpp_fn_name_for(fraw, cm, kw)), idx)
        )
        proto = (
            xar_cpp_render_defun_proto(f, ktag, menv, stbl)
            if (al_truthy(is_surv) and (fraw in want_refs))
            else ""
        )
        acc2 = (cons(proto, acc) if (al_len(proto) > 0) else acc)
        return xar_cpp_collect_mod_needed_protos(tail(body), al_wrap((idx + 1)), last_val, want_refs, menv, stbl, acc2)

# Emit `namespace M { protos... }` forward decls for split modules whose functions are referenced by earlier enclosing forms.
def xar_cpp_emit_split_mod_fwds(forms, idx, split_mods, split_states, seen_refs, stbl, acc):
    if (forms is None):
        return bytes_concat(reverse(acc))
    else:
        f = head(forms)
        rem = tail(forms)
        if (idx in split_mods):
            st = split_states.get(idx)
            ns = al_at(st, 0)
            body = al_at(st, 1)
            menv1 = al_at(st, 2)
            mlast_val = al_at(st, 3)
            want = xar_cpp_add_member_refs(map_keys(seen_refs), {})
            protos = xar_cpp_collect_mod_needed_protos(body, 0, mlast_val, want, menv1, stbl, None)
            blk = (
                ""
                if al_num_eq(al_len(protos), 0)
                else ("namespace " + ns + " {\n" + protos + "}  // namespace " + ns + "\n\n")
            )
            seen2 = xar_cpp_collect_form_refs(f, seen_refs)
            return xar_cpp_emit_split_mod_fwds(rem, al_wrap((idx + 1)), split_mods, split_states, seen2, stbl, (cons(blk, acc) if (al_len(blk) > 0) else acc))
        else:
            skip = (
                pairp(f) and
                (symbolp(head(f)) and (al_eq(head(f), sym("export")) or al_eq(head(f), sym("import"))))
            )
            seen2 = (seen_refs if al_truthy(skip) else xar_cpp_collect_form_refs(f, seen_refs))
            return xar_cpp_emit_split_mod_fwds(rem, al_wrap((idx + 1)), split_mods, split_states, seen2, stbl, acc)

# Render the Pass 2 (value definitions, internal forward decls, and init blocks) half of a split `(module ...)`.
def xar_cpp_render_module_p2(mstate, stbl, annotate, docmap):
    ns = al_at(mstate, 0)
    body = al_at(mstate, 1)
    menv1 = al_at(mstate, 2)
    mlast_val = al_at(mstate, 3)
    mp2 = al_at(mstate, 4)
    msplit = al_at(mstate, 5)
    msplit_st = al_at(mstate, 6)
    cpfx = al_at(mstate, 7)
    mfn_fwds, mfwd_set = xar_cpp_collect_fwd_decls_loop(body, 0, mlast_val, None, {}, menv1, stbl, None, {})
    msplit_fwds = (
        ""
        if al_num_eq(al_len(map_keys(msplit)), 0)
        else xar_cpp_emit_split_mod_fwds(body, 0, msplit, msplit_st, {}, stbl, None)
    )
    mp2_str = xar_cpp_render_pass2(mp2, mlast_val, msplit_st, map_put(stbl, "__cpp_fwd_fns", mfwd_set), annotate, menv1, docmap, cpfx, None)
    inner = (mfn_fwds + msplit_fwds + mp2_str)
    if al_num_eq(al_len(inner), 0):
        return ""
    else:
        return ("namespace " + ns + " {\n\n" + inner + "}  // namespace " + ns + "\n\n")

# Render Pass 2 forms (`def`/`defmacro`/`defvar`/split module values/top-level exprs) skipping shadowed redefinitions.
def xar_cpp_render_pass2(items, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, acc):
    if (items is None):
        return bytes_concat(reverse(acc))
    else:
        item = head(items)
        idx = head(item)
        f = tail(item)
        rem = tail(items)
        kw = xar_env_kw(env)
        cm = xar_env_curmod(env)
        if al_truthy(xar_impl_form_p(f)):
            code = xar_cpp_render_impl_env(f, env, stbl)
            ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
            doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
            return xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
        elif al_truthy(xar_cpp_is_fn_or_macro_p(f)):
            fraw, ktag = xar_cpp_fn_form_info(f)
            cn = xar_cpp_fn_name_for(fraw, cm, kw)
            if (not al_equal(last_val.get(cn), idx)):
                return xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, acc)
            else:
                code = xar_cpp_render_defun_env(f, ktag, env, stbl)
                ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
                doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
                return xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
        elif (pairp(f) and
            symbolp(head(f)) and
            al_equal(str(head(f)), "defvar") and
            (xar_proper_list_len(f) >= 2) and
            symbolp(head(tail(f)))):
            vn = xar_cpp_sanitize_ident(str(head(tail(f))), kw)
            if (not al_equal(last_val.get(vn), idx)):
                return xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, acc)
            else:
                vval = (
                    xar_cpp_render_expr(head(tail(tail(f))), env, stbl)
                    if (xar_proper_list_len(f) >= 3)
                    else "nullptr"
                )
                ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
                doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
                return xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(("inline auto " + vn + " = " + vval + ";\n\n"), cons(doc, cons(ann, acc))))
        elif (pairp(f) and
            symbolp(head(f)) and
            al_equal(str(head(f)), "module") and
            (xar_proper_list_len(f) >= 2) and
            symbolp(head(tail(f)))):
            mstate = (None if (split_states is None) else split_states.get(idx))
            if (not (mstate is None)):
                code = xar_cpp_render_module_p2(mstate, stbl, annotate, docmap)
                had_p1 = al_at(mstate, 8)
                ann = (
                    xar_cpp_annotate_line(f)
                    if (al_truthy(annotate) and (not al_truthy(had_p1)) and (al_len(code) > 0))
                    else ""
                )
                doc = (
                    xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
                    if ((not al_truthy(had_p1)) and (al_len(code) > 0))
                    else ""
                )
                acc2 = (cons(code, cons(doc, cons(ann, acc))) if (al_len(code) > 0) else acc)
                return xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, acc2)
            else:
                cpfx = (("m:" + str(idx) + ":") if al_equal(doc_pfx, "t:") else "")
                code = xar_cpp_render_module_env(f, env, stbl, annotate, docmap, cpfx)
                ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
                doc = xar_cpp_render_docblock_for(f, docmap, doc_pfx, idx)
                return xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(doc, cons(ann, acc))))
        else:
            muts0 = xar_cpp_collect_muts(f, {})
            muts = (None if al_num_eq(al_len(map_keys(muts0)), 0) else muts0)
            stbl_in = map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_muts", muts)
            code = ("[[maybe_unused]] static const int xar_init_" + str(idx) + " = []() -> int {\n" + xar_cpp_render_stmts([f], "void", 1, env, stbl_in, None, None) + "  return 0;\n}();\n\n")
            ann = (xar_cpp_annotate_line(f) if al_truthy(annotate) else "")
            return xar_cpp_render_pass2(rem, last_val, split_states, stbl, annotate, env, docmap, doc_pfx, cons(code, cons(ann, acc)))

# Render a full C++20 scope (top-level or namespace): type forward decls -> Pass 1 types/imports/modules -> O(N) struct/fn/macro/split-mod forward decls -> Pass 2 defs/inits.
def xar_cpp_render_scope(forms, env, stbl, annotate, docmap, doc_pfx):
    last_val, last_ty, all_tys, raw_vals = xar_cpp_scope_last_defs(forms, 0, env, stbl, {}, {}, {}, {})
    p1, p2, split_mods = xar_cpp_partition_scope(forms, 0, raw_vals, None, None, {})
    need_fwd = xar_cpp_find_fwd_types(forms, 0, last_ty, all_tys, {}, env, stbl, {})
    type_fwds = xar_cpp_emit_fwd_types_loop(forms, 0, last_ty, need_fwd, env, stbl, None)
    env1, p1_str, split_states = xar_cpp_render_pass1(p1, last_ty, all_tys, need_fwd, {}, split_mods, {}, stbl, annotate, env, docmap, doc_pfx, None)
    t15_specs = xar_t15_cpp_collect_impl_decls(forms, env1, stbl, None)
    fn_fwds0, fwd_set = xar_cpp_collect_fwd_decls_loop(forms, 0, last_val, raw_vals, {}, env1, stbl, None, {})
    fn_fwds = (
        ""
        if al_num_eq(al_len(fn_fwds0), 0)
        else (xar_cpp_collect_struct_fwds_loop(forms, 0, last_ty, env1, stbl, None) + fn_fwds0)
    )
    split_fwds = (
        ""
        if al_num_eq(al_len(map_keys(split_mods)), 0)
        else xar_cpp_emit_split_mod_fwds(forms, 0, split_mods, split_states, {}, stbl, None)
    )
    p2_str = xar_cpp_render_pass2(p2, last_val, split_states, map_put(stbl, "__cpp_fwd_fns", fwd_set), annotate, env1, docmap, doc_pfx, None)
    return (type_fwds + p1_str + t15_specs + fn_fwds + split_fwds + p2_str)

# Render a `(module ...)` block as a C++20 `namespace mod::path { ... }  // namespace mod::path` block.
def xar_cpp_render_module_env(form, env, stbl, annotate, docmap, doc_pfx):
    mname = str(head(tail(form)))
    mlow = string_downcase(mname)
    kw = xar_env_kw(env)
    ns = xar_cpp_fmt_mod_path(mname, kw)
    body = tail(tail(form))
    menv0 = xar_env_with_mod(xar_env_with_used(xar_cpp_env_empty(stbl), xar_env_used(env)), mlow, {}, {})
    menv = xar_cpp_env_seed_top_defs(body, menv0)
    bstr = xar_cpp_render_scope(body, menv, stbl, annotate, docmap, doc_pfx)
    return ("namespace " + ns + " {\n\n" + bstr + "}  // namespace " + ns + "\n\n")

