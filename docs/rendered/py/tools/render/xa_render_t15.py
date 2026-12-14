# [Alien pure view (python) | 347 fns, 0 structs | 0 effectful]
from __future__ import annotations
from typing import TypeVar
" + string_join(all_tvs = TypeVar("" + string_join(all_tvs")
" = TypeVar(""")
") + " = TypeVar("") + "")
... = TypeVar("...")
pos)
    if (i < 0):
        return acc
    else:
        j = string_find(body = TypeVar("pos)
    if (i < 0):
        return acc
    else:
        j = string_find(body")
from typing import Annotated, Any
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# xa_render_t15.aln: surface grammar, structural record types and static witness selection.
# Identify a reserved keyword without confusing it with a type or declaration name.
# local
def xar_t15_keyword_p(x) -> bool:
    return ((string_eq_at(str(x), 0, ":") if (not (x is None)) else None) if symbolp(x) else None)

# Recognize all four definition spellings, including private impl methods.
# local
def xar_t15_def_head_p(x) -> bool:
    return (
        (
            lambda s:
                al_or(xar_str_eq2(s, "def", "def-"), lambda: xar_str_eq2(s, "defun", "defun-local"))
        )(xar_key_base(string_downcase(str(x))))
        if symbolp(x)
        else None
    )

# Normalize bare impl parameters to one-element shorthand groups for unary-era render helpers.
def xar_t15_impl_params(f):
    if al_truthy(xar_t15_param_impl_p(f)):
        return xar_map_list(head(tail(f)), (lambda p: (p if pairp(p) else [p])))
    else:
        return None

# Distinguish parameterized headers from ordinary definition and associated-type entries.
def xar_t15_param_impl_p(f) -> bool:
    h = nth(2, f)
    return (
        (
            (
                symbolp(head(h)) and
                (
                    al_bool((not (head(h) is None))) and
                    (
                        al_bool((not al_truthy(xar_t15_keyword_p(head(h))))) and
                        al_bool((not al_truthy(xar_t15_def_head_p(head(h)))))
                    )
                )
            )
            if al_truthy(xar_proper_list_p(h))
            else None
        )
        if pairp(h)
        else None
    )

# Stop header parameters at the first keyword, returning the separate constraint tail.
# local
def xar_t15_split_where(xs, acc):
    if (not pairp(xs)):
        return (reverse(acc), None)
    elif al_eq(head(xs), sym(":where")):
        return (reverse(acc), tail(xs))
    else:
        return xar_t15_split_where(tail(xs), cons(head(xs), acc))

# Return just the old-style type parameter declarations in a function header.
def xar_t15_header_params(hdr):
    if pairp(hdr):
        ps, _cs = xar_t15_split_where(tail(hdr), None)
        return ps
    else:
        return None

# Return explicit constraints without treating their heads as type parameters.
def xar_t15_where(hdr):
    if pairp(hdr):
        _ps, cs = xar_t15_split_where(tail(hdr), None)
        return cs
    else:
        return None

# Check the whole header, including the optional, nonempty constraint tail.
def xar_t15_fn_hdr_tail_p(xs) -> bool:
    if (not pairp(xs)):
        return al_bool((xs is None))
    elif al_eq(head(xs), sym(":where")):
        return (
            xar_all_p(
                tail(xs),
                (lambda c: (
                    ((symbolp(head(c)) and pairp(tail(c))) if al_truthy(xar_proper_list_p(c)) else None)
                    if pairp(c)
                    else None
                ))
            )
            if pairp(tail(xs))
            else None
        )
    elif al_truthy(xar_t15_keyword_p(head(xs))):
        return None
    elif (symbolp(head(xs)) or al_truthy(xar_tparam_constrained_p(head(xs)))):
        return xar_t15_fn_hdr_tail_p(tail(xs))
    else:
        return None

# Keep native AST symbols in the declaration order used by the witness tuple.
def xar_t15_trait_params(f):
    if pairp(head(tail(f))):
        return tail(head(tail(f)))
    else:
        return None

# Keep all target positions; the legacy unary accessor exposes only the first.
def xar_t15_impl_types(f):
    return tail((nth(2, f) if al_truthy(xar_t15_param_impl_p(f)) else head(tail(f))))

# Find the trait name without throwing away the original casing.
def xar_t15_impl_trait(f):
    return head((nth(2, f) if al_truthy(xar_t15_param_impl_p(f)) else head(tail(f))))

# Recognize associated declarations and bindings independently of method headers.
def xar_t15_assoc_p(x) -> bool:
    return (pairp(x) and (al_eq(head(x), sym(":type")) and (pairp(tail(x)) and symbolp(head(tail(x))))))

# Extract associated entries in source order, preserving declaration bounds or impl types.
def xar_t15_assocs(f):
    return xar_filter(
        (
            tail(tail(tail(f)))
            if (al_eq(head(f), sym("impl")) and al_truthy(xar_t15_param_impl_p(f)))
            else tail(tail(f))
        ),
        xar_t15_assoc_p
    )

# Select the T15 path while keeping unary traits without associated types on the old path.
def xar_t15_trait_p(f) -> bool:
    return (
        (pairp(tail(xar_t15_trait_params(f))) or pairp(xar_t15_assocs(f)))
        if al_truthy(xar_trait_form_p(f))
        else None
    )

# Identify impls which must never use the unary dispatcher or unary mangling.
def xar_t15_impl_p(f, env, stbl) -> bool:
    return (
        True
        if pairp(tail(xar_t15_impl_types(f)))
        else (
            True
            if pairp(xar_t15_assocs(f))
            else (
                xar_t15_trait_p(xar_trait_form_of(xar_resolve_trait_key_env(str(xar_t15_impl_trait(f)), env, stbl), stbl))
                if al_truthy(stbl)
                else None
            )
        )
    )

# Label a constructor pattern by its head, not its local type variable names.
# local
def xar_t15_pattern_label(ty) -> str:
    return xar_label_ident(string_downcase(str((head(ty) if pairp(ty) else ty))))

# Build a stable witness stem from every impl target position.
def xar_t15_witness_raw(trait, patterns) -> str:
    return (xar_label_ident(str(trait)) + "_" + string_join(xar_map_list(patterns, xar_t15_pattern_label), "_"))

# Identify record type syntax before generic application handling or uniqueness erasure.
def xar_t15_record_p(ty) -> bool:
    return (
        pairp(ty) and
        (
            al_eq(head(ty), sym("record")) or
            (al_eq(head(ty), sym("!record")) or al_eq(head(ty), sym("&record")))
        )
    )

# Distinguish an optional field from a required field whose value can be nil.
def xar_t15_record_optional_p(f) -> bool:
    return al_eq(head(tail(f)), sym(":opt"))

# Return the field's value type without interpreting an optional marker as a type.
def xar_t15_record_field_type(f):
    if al_truthy(xar_t15_record_optional_p(f)):
        return nth(2, f)
    else:
        return head(tail(f))

# Compare keyword labels bytewise for a stable field order independent of input order.
# local
def xar_t15_key_less_p(a: str, b: str, i: int) -> bool:
    if (i >= al_len(a)):
        return al_bool((i < al_len(b)))
    elif (i >= al_len(b)):
        return None
    elif (al_at(a, i) < al_at(b, i)):
        return True
    elif (al_at(a, i) > al_at(b, i)):
        return None
    else:
        return xar_t15_key_less_p(a, b, al_wrap((i + 1)))

# Insert one field into canonical order, rejecting repeated runtime key labels.
# local
def xar_t15_record_insert(f, fields, acc):
    if (not pairp(fields)):
        return xar_rev_append(acc, [f])
    else:
        a = string_downcase(str(head(f)))
        b = string_downcase(str(caar(fields)))
        if al_equal(a, b):
            raise RuntimeError(("render: duplicate record key " + a))
        elif al_truthy(xar_t15_key_less_p(a, b, 0)):
            return xar_rev_append(acc, cons(f, fields))
        else:
            return xar_t15_record_insert(f, tail(fields), cons(head(fields), acc))

# Validate field shapes and split the optional row tail away from canonical field data.
# local
def xar_t15_record_parts(xs, fields, unique):
    if (xs is None):
        return [fields, None, None, unique]
    elif (not pairp(xs)):
        raise RuntimeError("render: improper record type")
    elif al_eq(head(xs), sym("&open")):
        if ((tail(xs) is None) or
            (pairp(tail(xs)) and symbolp(head(tail(xs))) and (tail(tail(xs)) is None))):
            return [fields, True, head(tail(xs)), unique]
        else:
            raise RuntimeError("render: &open must be the last record item, optionally followed by a row variable")
    else:
        f = head(xs)
        n = xar_proper_list_len(f)
        if (pairp(f) and
            al_truthy(xar_t15_keyword_p(head(f))) and
            (al_len(str(head(f))) > 1) and
            al_truthy((
                al_bool(al_num_eq(n, 3))
                if al_truthy(xar_t15_record_optional_p(f))
                else al_bool(al_num_eq(n, 2))
            ))):
            return xar_t15_record_parts(tail(xs), xar_t15_record_insert(f, fields, None), unique)
        else:
            raise RuntimeError(("render: malformed record field " + format_sexp(f)))

# Resolve record aliases and return (sorted-fields open-p row-symbol unique-p).
def xar_t15_record_info(ty, env, stbl):
    rt = (xar_expand_ty_alias(ty, env, stbl, 8) if (al_truthy(stbl) and symbolp(ty)) else ty)
    if al_truthy(xar_t15_record_p(rt)):
        return xar_t15_record_parts(tail(rt), None, al_eq(head(rt), sym("!record")))
    else:
        return None

# Find a canonical field by its literal keyword label, or nil for a missing field.
def xar_t15_record_field(info, key):
    return xar_t15_record_field_loop(head(info), string_downcase(str(key)))

# Walk the canonical shape without sending labels through identifier sanitization.
# local
def xar_t15_record_field_loop(fs, key: str):
    if (not pairp(fs)):
        return None
    elif al_equal(string_downcase(str(caar(fs))), key):
        return head(fs)
    else:
        return xar_t15_record_field_loop(tail(fs), key)

# Render a field value with the same type printer used for normal parameters on its target.
def xar_t15_type_in(ty, lang: str, kw, env, stbl, tpset) -> str:
    if al_equal(lang, "go"):
        return xar_go_render_type_tp(ty, kw, env, stbl, tpset)
    elif al_equal(lang, "cpp"):
        return xar_cpp_render_type_tp(ty, kw, env, stbl, tpset)
    elif al_equal(lang, "erl"):
        return xar_erl_render_type(ty, env, stbl, tpset)
    elif al_equal(lang, "swift"):
        return xar_sw_render_type_tp(ty, kw, env, stbl, tpset)
    elif al_equal(lang, "kotlin"):
        return xar_kt_render_type_tp(ty, kw, env, stbl, tpset)
    else:
        return xar_render_type_in(ty, lang, kw, env, stbl)

# Keep embedded comment terminators, newlines and nested comments out of type comments.
# local
def xar_t15_comment_safe(s: str) -> str:
    return xar_cpp_sanitize_comment(xar_strip_blk_cmts(s), True)

# Format one field with target-specific required/optional notation.
# local
def xar_t15_record_field_text(f, lang: str, kw, env, stbl, tpset) -> str:
    key = str(head(f))
    ty = xar_t15_record_field_type(f)
    opt = xar_t15_record_optional_p(f)
    rt = xar_t15_type_in(ty, lang, kw, env, stbl, tpset)
    if al_equal(lang, "ts"):
        return (xar_escape_str(key) + ("?: " if al_truthy(opt) else ": ") + rt + (" | null" if (al_truthy(opt) and (not al_truthy(xar_ty_opt_p(ty)))) else ""))
    elif al_equal(lang, "py"):
        if al_truthy(opt):
            return (xar_escape_str(key) + "?: " + rt)
        else:
            return (key + " " + format_sexp(ty))
    elif al_equal(lang, "erl"):
        return (xar_erl_escape_atom_q(key) + (" => " if al_truthy(opt) else " := ") + rt)
    else:
        return (xar_t15_comment_safe(key) + ("?: " if al_truthy(opt) else (" " if al_equal(lang, "go") else ": ")) + xar_t15_comment_safe(rt))

# Project structural information while retaining the target's native heterogeneous map ABI.
def xar_t15_render_record(ty, lang: str, kw, env, stbl, tpset) -> str:
    info = xar_t15_record_info(ty, env, stbl)
    open = head(tail(info))
    uq = nth(3, info)
    if al_equal(lang, "js"):
        return "Map<symbol, *>"
    elif al_equal(lang, "compact"):
        return format_sexp(ty)
    elif (al_equal(lang, "ts") and al_truthy(open)):
        return (("/** @unique */ " if al_truthy(uq) else "") + "ReadonlyMap<unknown, unknown>")
    else:
        base = ("map[any]any" if al_equal(lang, "go") else ("HashMap<Val, Val>" if al_equal(lang, "rust") else ("AlMap" if al_equal(lang, "cpp") else ("[AnyHashable: Any]" if al_equal(lang, "swift") else "Map<Any, Any?>"))))
        fs = xar_map_list(head(info), (lambda f: xar_t15_record_field_text(f, lang, kw, env, stbl, tpset)))
        s = string_join(fs, ("; " if al_truthy(xar_str_eq2(lang, "ts", "go")) else ", "))
        if al_equal(lang, "ts"):
            return (("/** @unique */ " if al_truthy(uq) else "") + "AlRecord<{ " + s + " }>")
        elif al_equal(lang, "erl"):
            return ("#{" + s + ((", _ => term()" if al_truthy(fs) else "_ => term()") if al_truthy(open) else "") + "}")
        elif al_equal(lang, "py"):
            return ("Annotated[dict[" + ("Any" if al_truthy(open) else "_AlSym") + ", Any], " + xar_escape_str(("record " + s + (" open" if al_truthy(open) else "") + (" @unique" if al_truthy(uq) else ""))) + "]")
        else:
            return (base + " /* record {" + s + "}" + (" open" if al_truthy(open) else "") + (" inout" if (al_truthy(uq) and al_equal(lang, "swift")) else "") + " */")

# Collect row variables only from record row positions, never field labels or field types.
# local
def xar_t15_row_vars(todo, acc):
    if (not pairp(todo)):
        return acc
    else:
        x = head(todo)
        rest = tail(todo)
        if al_truthy(xar_t15_record_p(x)):
            info = xar_t15_record_parts(tail(x), None, al_eq(head(x), sym("!record")))
            return xar_t15_row_vars(xar_rev_append(xar_map_list(head(info), xar_t15_record_field_type), rest), (map_put(acc, str(nth(2, info)), True) if al_truthy(nth(2, info)) else acc))
        elif pairp(x):
            return xar_t15_row_vars(xar_push_list_rev(x, rest), acc)
        else:
            return xar_t15_row_vars(rest, acc)

# Detect a row variable used in a value type before erasing its target-side generic.
# local
def xar_t15_row_value_use(xs, rows):
    if (not pairp(xs)):
        return None
    else:
        x = head(xs)
        rest = tail(xs)
        if al_truthy(xar_t15_record_p(x)):
            fs = head(xar_t15_record_info(x, None, None))
            return xar_t15_row_value_use(xar_rev_append(xar_map_list(fs, xar_t15_record_field_type), rest), rows)
        elif pairp(x):
            return xar_t15_row_value_use(xar_push_list_rev(x, rest), rows)
        elif (symbolp(x) and (string_downcase(str(x)) in rows)):
            return x
        else:
            return xar_t15_row_value_use(rest, rows)

# Remove runtime-erased row variables without reordering type variables or constraints.
# local
def xar_t15_erase_row_header(hdr, typed_forms):
    if (not pairp(hdr)):
        return hdr
    else:
        rows = xar_t15_row_vars(typed_forms, {})
        ps = xar_filter(xar_t15_header_params(hdr), (lambda x: al_bool((not (xar_tparam_elt_name(x) in rows)))))
        cs = xar_t15_where(hdr)
        bad = (xar_t15_row_value_use(typed_forms, rows) if pairp(map_keys(rows)) else None)
        if al_truthy(bad):
            raise RuntimeError(("render: row variable " + str(bad) + " also occurs as a value type"))
        elif al_truthy(cs):
            return cons(head(hdr), xar_append_fast(ps, cons(sym(":where"), cs)))
        elif al_truthy(ps):
            return cons(head(hdr), ps)
        else:
            return head(hdr)

# Extract a shallow application head for the inference and registry passes.
# local
def xar_t15_head(x) -> str:
    if (pairp(x) and symbolp(head(x))):
        return string_downcase(str(head(x)))
    else:
        return ""

# Attach the lexical module to a local declaration key without double-qualifying imports.
# local
def xar_t15_key(scope: str, x) -> str:
    raw = string_downcase(str(x))
    if (al_equal(scope, "") or al_truthy(xar_key_mod(raw))):
        return raw
    else:
        return (scope + "/" + raw)

# Resolve the canonical declaration key through a scope's import aliases and unqualified imports.
# local
def xar_t15_import_key(rg, ns: str, x, scope: str, ctx) -> str:
    raw = string_downcase(str(x))
    home = xar_key_mod(raw)
    local = xar_t15_key(scope, x)
    member = xar_key_base(raw)
    if al_truthy(home):
        return (al_map_get_or(ctx, ("__al_" + home), home) + "/" + member)
    elif ((ns + local) in rg):
        return local
    else:
        from_ = ctx.get(("__uq_" + raw))
        if (al_truthy(from_) and ((ns + from_ + "/" + raw) in rg)):
            return (from_ + "/" + raw)
        else:
            return raw

# Look up a declaration in the current scope through one common import-resolution rule.
# local
def xar_t15_find(rg, ns: str, x, scope: str, ctx):
    return rg.get((ns + xar_t15_import_key(rg, ns, x, scope, ctx)))

# Read annotated parameter types without dropping untyped entries and their argument positions.
# local
def xar_t15_formal_types(ps):
    return xar_map_list(
        xar_strip_rest_marker(ps, None),
        (lambda p: (lambda _nm, _ht, ty: ty)(*(xar_split_typed_item(p))))
    )

# Read return annotations even on bodyless method forms.
# local
def xar_t15_return(xs):
    if (pairp(xs) and al_eq(head(xs), sym("->")) and pairp(tail(xs))):
        return head(tail(xs))
    else:
        return None

# Find a declaration header by method's unqualified source name.
# local
def xar_t15_method_decl(ds, method: str):
    if (not pairp(ds)):
        return None
    elif al_equal(xar_t15_bind_key(caar(ds)), method):
        return head(ds)
    else:
        return xar_t15_method_decl(tail(ds), method)

# Instantiate call parameter types for target-specific argument adaptation (pairs, optionals, records).
def xar_t15_call_formal_types(info, method, env, stbl):
    key = xar_resolve_trait_key_env(str(head(info)), env, stbl)
    tf = xar_trait_form_of(key, stbl)
    d = xar_t15_method_decl(xar_trait_methods(tf), xar_key_base(xar_t15_bind_key(method)))
    vars = xar_t15_zip_bindings(xar_t15_trait_params(tf), nth(2, info), {})
    if al_truthy(d):
        return xar_map_list(xar_t15_formal_types(head(tail(d))), (lambda ty: xar_t15_subst(ty, vars)))
    else:
        return None

# Find a declaration's trait methods and the owner of each associated type for late resolution.
# local
def xar_t15_index_trait(f, scope: str, rg):
    raw, _tp = xar_trait_hdr(f)
    key = xar_t15_key(scope, raw)
    __th_1 = f
    __th_2 = map_put(rg, ("trait/" + key), __th_1)
    __th_3 = xar_t15_index_methods(xar_trait_methods(f), key, scope, __th_2)
    return xar_t15_index_assocs(xar_t15_assocs(f), key, scope, __th_3)

# Key trait methods separately from ordinary call sites.
# local
def xar_t15_index_methods(ds, key: str, scope: str, rg):
    if (not pairp(ds)):
        return rg
    else:
        d = head(ds)
        return xar_t15_index_methods(tail(ds), key, scope, map_put(rg, ("method/" + xar_t15_key(scope, head(d))), [key, d]))

# Key associated types in the same lexical scope as their declaring trait.
# local
def xar_t15_index_assocs(ds, key: str, scope: str, rg):
    if (not pairp(ds)):
        return rg
    else:
        return xar_t15_index_assocs(tail(ds), key, scope, map_put(rg, ("assoc/" + xar_t15_key(scope, head(tail(head(ds))))), key))

# Index constructor parameter types so nested calls can use the enclosing field's expected type.
# local
def xar_t15_index_ctor(hdr, fs, scope: str, rg):
    nm = (head(hdr) if pairp(hdr) else hdr)
    sig = [hdr, xar_t15_formal_types(fs), hdr]
    key = xar_t15_key(scope, nm)
    mk = xar_t15_key(scope, ("make-" + str(nm)))
    return map_put(map_put(rg, ("sig/" + key), sig), ("sig/" + mk), sig)

# Record each ADT constructor with the owner type's annotated result.
# local
def xar_t15_index_variants(xs, hdr, scope: str, rg):
    if (not pairp(xs)):
        return rg
    else:
        v = head(xs)
        nm = (head(v) if pairp(v) else v)
        sig = [hdr, (xar_t15_formal_types(tail(v)) if pairp(v) else None), hdr]
        return xar_t15_index_variants(tail(xs), hdr, scope, map_put(rg, ("sig/" + xar_t15_key(scope, nm)), sig))

# Index one scope before rewriting expressions, so forward references resolve identically.
# local
def xar_t15_index(forms, scope: str, rg):
    if (not pairp(forms)):
        return rg
    else:
        f = head(forms)
        h = xar_t15_head(f)
        rg1 = (xar_t15_index(tail(tail(f)), xar_t15_key(scope, head(tail(f))), rg) if (al_equal(h, "module") and symbolp(head(tail(f)))) else (xar_t15_index_trait(f, scope, rg) if al_truthy(xar_trait_form_p(f)) else (rg if al_truthy(xar_impl_form_p(f)) else ((
            lambda hdr:
                (
                    lambda nm:
                        map_put(rg, ("sig/" + xar_t15_key(scope, nm)), [hdr, xar_t15_formal_types(nth(2, f)), xar_t15_return(tail(tail(tail(f))))])
                )((head(hdr) if pairp(hdr) else hdr))
        )(head(tail(f))) if (pairp(f) and
            al_truthy(xar_t15_def_head_p(head(f))) and
            pairp(tail(tail(f))) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))) else (map_put(rg, ("alias/" + xar_t15_key(scope, head(tail(f)))), nth(2, f)) if (al_equal(h, "type") and symbolp(head(tail(f))) and pairp(tail(tail(f)))) else (xar_t15_index_ctor(head(tail(f)), tail(tail(f)), scope, rg) if (al_truthy(xar_str_eq2(h, "struct", "defstruct")) and pairp(tail(f))) else (xar_t15_index_variants(tail(tail(f)), head(tail(f)), scope, rg) if (al_truthy(xar_str_eq2(h, "data", "deftype")) and pairp(tail(f))) else rg)))))))
        return xar_t15_index(tail(forms), scope, rg1)

# Build the ordinary stbl projection-owner entry during the renderer's trait prescan.
def xar_t15_register_projections(f, key: str, stbl):
    return xar_t15_register_projections_loop(xar_t15_assocs(f), string_to_symbol(key), stbl)

# Preserve raw owner names in the lookup consumed by target type printers.
# local
def xar_t15_register_projections_loop(as_, owner, stbl):
    if (not pairp(as_)):
        return stbl
    else:
        return xar_t15_register_projections_loop(tail(as_), owner, (
            lambda name:
                (
                    lambda home:
                        (
                            lambda table:
                                (map_put(table, ("__t15_assoc_" + home + "/" + name), owner) if al_truthy(home) else table)
                        )(map_put(stbl, ("__t15_assoc_" + name), owner))
                )(xar_key_mod(str(owner)))
        )(xar_t15_bind_key(head(tail(head(as_))))))

# Identify a projection in a type, leaving ordinary generic constructors alone.
def xar_t15_projection_trait(ty, stbl):
    if (al_truthy(stbl) and pairp(ty) and symbolp(head(ty))):
        return stbl.get(("__t15_assoc_" + string_downcase(str(head(ty)))))
    else:
        return None

# Spell projected types natively for Rust, as the in-scope trait assoc parameter when bound, else synthetic `ElemC`.
def xar_t15_render_projection(ty, lang: str, kw, env, stbl) -> str:
    owner = xar_t15_projection_trait(ty, stbl)
    tpset = xar_eff_tpset(None, stbl)
    bound = (None if (tpset is None) else tpset.get(string_downcase(str(head(ty)))))
    if (al_equal(lang, "rust") and pairp(tail(ty))):
        params = xar_render_type_list_in(tail(ty), lang, kw, env, stbl, None)
        name = xar_trait_pascal_in(str(owner), env, stbl, kw, lang)
        suffix = (("<" + string_join(tail(params), ", ") + ">") if pairp(tail(params)) else "")
        return ("<" + head(params) + " as " + name + suffix + ">::" + xar_pascal_ident(str(head(ty)), kw))
    elif (not (bound is None)):
        return bound
    else:
        return xar_t15_projection_param(ty)

# Name an unresolved abstract projection without confusing it with an application constructor.
def xar_t15_projection_param(ty) -> str:
    return bytes_concat(xar_map_list(ty, (lambda p: xar_pascal_ident(xar_ty_expr_label(p), {}))))

# Infer a declared field after a literal-key read, retaining the distinction between absence and nil.
# local
def xar_t15_infer_field(x, h: str, stbl):
    raw = xar_t15_infer(head(tail(x)), stbl)
    info = xar_t15_record_info(raw, None, stbl)
    k = xar_t15_quoted_key(nth(2, x))
    f = (xar_t15_record_field(info, k) if (al_truthy(info) and al_truthy(k)) else None)
    if (not al_truthy(f)):
        return None
    else:
        ty = xar_t15_record_field_type(f)
        if (al_truthy(xar_str_eq2(h, "get", "map-get")) and
            al_truthy(xar_t15_record_optional_p(f)) and
            (not al_truthy(xar_ty_opt_p(ty)))):
            return [sym("?"), ty]
        else:
            return ty

# Read a native pair element type while preserving dynamic fallback for proper lists.
def xar_t15_pair_item_type(expr, i: int, stbl):
    ty = xar_infer_arg_ty(expr, stbl)
    if al_equal(xar_t15_head(ty), "pair"):
        return nth(al_wrap((i + 1)), ty)
    else:
        return None

# Read native returns and record field types for backends that need typed map operations.
def xar_t15_infer(x, stbl):
    h = xar_t15_head(x)
    if al_equal(h, "__xar_t15_call"):
        return nth(5, head(tail(x)))
    elif (al_truthy(xar_str_eq2(h, "get", "map-get")) or
        al_truthy(xar_str_eq2(h, "get-or", "map-get-or"))):
        return xar_t15_infer_field(x, h, stbl)
    elif (al_truthy(xar_str_eq2(h, "put", "map-put")) or al_truthy(xar_str_eq2(h, "del", "map-del"))):
        return xar_t15_infer(head(tail(x)), stbl)
    elif (pairp(x) and symbolp(head(x))):
        return al_or(
            xar_infer_arg_ty(x, stbl),
            lambda: (stbl.get(("__t15_ret_" + h)) if al_truthy(stbl) else None)
        )
    else:
        return xar_infer_arg_ty(x, stbl)

# Keep known record returns available to later nested field reads.
def xar_t15_register_record_return(f, rt, stbl):
    if (al_truthy(rt) and al_truthy(xar_t15_record_info(rt, None, stbl))):
        _sym, raw, _tps = xar_split_fn_hdr(head(tail(f)))
        return map_put(stbl, ("__t15_ret_" + string_downcase(raw)), rt)
    else:
        return stbl

# Extract a declared variable name from either a bare declaration or shorthand bounds.
# local
def xar_t15_tp_sym(x):
    if pairp(x):
        return head(x)
    else:
        return x

# Keep bound lookup case-insensitive while preserving source AST on reconstruction.
# local
def xar_t15_bind_key(x) -> str:
    return string_downcase(str(x))

# Treat dynamic and unparameterized container types as evidence-free, not as bindings.
# local
def xar_t15_imprecise_p(x) -> bool:
    return (
        True
        if (x is None)
        else (
            (
                lambda n:
                    al_or(
                        xar_str_eq2(n, "any", "val"),
                        lambda: al_or(
                            xar_str_eq2(n, "map", "vec"),
                            lambda: al_or(xar_str_eq2(n, "list", "pvec"), lambda: al_equal(n, "pair"))
                        )
                    )
            )(xar_t15_bind_key(x))
            if symbolp(x)
            else None
        )
    )

# Canonicalize only interchangeable primitive spellings, never erase their Alien distinctions.
# local
def xar_t15_prim_key(x) -> str:
    n = xar_t15_bind_key(x)
    if al_equal(n, "fixnum"):
        return "i64"
    elif al_equal(n, "string"):
        return "str"
    elif al_equal(n, "float"):
        return "f64"
    elif al_equal(n, "boolean"):
        return "bool"
    elif al_equal(n, "symbol"):
        return "sym"
    else:
        return n

# Transform record fields while preserving the row tail as syntax.
# local
def xar_t15_map_record_items(xs, f):
    if ((not pairp(xs)) or al_eq(head(xs), sym("&open"))):
        return xs
    else:
        return cons(f(head(xs)), xar_t15_map_record_items(tail(xs), f))

# Apply an instance substitution through nested type expressions without replacing constructors.
# local
def xar_t15_subst(ty, bs):
    if symbolp(ty):
        return al_map_get_or(bs, xar_t15_bind_key(ty), ty)
    elif al_truthy(xar_t15_quoted_p(ty)):
        return ty
    elif al_truthy(xar_t15_record_p(ty)):
        return cons(head(ty), xar_t15_map_record_items(tail(ty), (lambda x: xar_t15_subst(x, bs))))
    elif pairp(ty):
        return cons(
            (head(ty) if symbolp(head(ty)) else xar_t15_subst(head(ty), bs)),
            xar_map_list(tail(ty), (lambda x: xar_t15_subst(x, bs)))
        )
    else:
        return ty

# Associate equal projections with their declared equality target.
# local
def xar_t15_equality(ty, cs):
    if (not pairp(cs)):
        return None
    elif (al_eq(caar(cs), sym("=")) and al_equal(ty, head(tail(head(cs))))):
        return nth(2, head(cs))
    else:
        return xar_t15_equality(ty, tail(cs))

# Normalize aliases and explicit projection equalities before matching shapes.
# local
def xar_t15_resolve_type(ty, st, depth: int):
    if ((ty is None) or (depth >= 16)):
        return ty
    else:
        rg = st.get("registry")
        sc = st.get("scope")
        ctx = st.get("imports")
        alias = (xar_t15_find(rg, "alias/", ty, sc, ctx) if symbolp(ty) else None)
        eqty = (xar_t15_equality(ty, st.get("where")) if pairp(ty) else None)
        projection = (xar_t15_find(rg, "assoc/", head(ty), sc, ctx) if (pairp(ty) and symbolp(head(ty))) else None)
        if al_truthy(xar_t12_refine_p(ty, st.get("renderer-stbl"), ctx)):
            return xar_t15_resolve_type(xar_t12_refine_base(ty), st, al_wrap((depth + 1)))
        elif al_truthy(eqty):
            return xar_t15_resolve_type(eqty, st, al_wrap((depth + 1)))
        elif al_truthy(alias):
            return xar_t15_resolve_type(alias, st, al_wrap((depth + 1)))
        elif (al_truthy(projection) and (not ("match-impl" in st))):
            fs = xar_t15_known_impls(projection, st)
            hit = xar_t15_select_impl(fs, tail(ty), st, None)
            binding = (xar_t15_find_binding(xar_t15_assocs(head(hit)), head(ty)) if pairp(hit) else None)
            if al_truthy(binding):
                return xar_t15_resolve_type(xar_t15_subst(binding, head(tail(hit))), st, al_wrap((depth + 1)))
            else:
                return ty
        elif al_truthy(xar_t15_record_p(ty)):
            return cons(
                head(ty),
                xar_t15_map_record_items(tail(ty), (lambda x: xar_t15_resolve_type(x, st, al_wrap((depth + 1)))))
            )
        elif (pairp(ty) and (not al_eq(head(ty), sym("quote"))) and al_truthy(xar_proper_list_p(ty))):
            return cons(
                (head(ty) if symbolp(head(ty)) else xar_t15_resolve_type(head(ty), st, al_wrap((depth + 1)))),
                xar_map_list(tail(ty), (lambda x: xar_t15_resolve_type(x, st, al_wrap((depth + 1)))))
            )
        else:
            return ty

# Read an associated type's binding from a selected impl.
# local
def xar_t15_find_binding(xs, name):
    if (not pairp(xs)):
        return None
    elif al_equal(xar_t15_bind_key(head(tail(head(xs)))), xar_key_base(xar_t15_bind_key(name))):
        return nth(2, head(xs))
    else:
        return xar_t15_find_binding(tail(xs), name)

# True for a quoted singleton symbol type `'circle`: a literal that names no alias or type variable, even when it
# case-folds to an alias name (matching it as a reference recursed through `(type Circle (record (:kind 'circle)))`).
# local
def xar_t15_quoted_p(x) -> bool:
    return (pairp(x) and al_eq(head(x), sym("quote")))

# Match checked constructor trees; nil is mismatch and a map is successful bindings.
# local
def xar_t15_match(p, actual, vars, bs, st):
    a = xar_t15_resolve_type(actual, st, 0)
    p_2 = (xar_t15_resolve_type(p, st, 0) if (symbolp(p) and (not (xar_t15_bind_key(p) in vars))) else p)
    if (bs is None):
        return None
    elif (al_truthy(xar_t15_imprecise_p(a)) or (p_2 is None)):
        return bs
    elif (al_truthy(xar_t15_quoted_p(p_2)) or al_truthy(xar_t15_quoted_p(a))):
        if al_equal(p_2, a):
            return bs
        else:
            return None
    elif (symbolp(p_2) and (xar_t15_bind_key(p_2) in vars)):
        k = xar_t15_bind_key(p_2)
        old = bs.get(k)
        if (old is None):
            return map_put(bs, k, a)
        else:
            return xar_t15_match(old, a, {}, bs, st)
    elif (symbolp(p_2) and symbolp(a)):
        if al_equal(xar_t15_prim_key(p_2), xar_t15_prim_key(a)):
            return bs
        else:
            return None
    elif (al_truthy(xar_t15_record_p(p_2)) and al_truthy(xar_t15_record_p(a))):
        pi = xar_t15_record_info(p_2, None, None)
        ai = xar_t15_record_info(a, None, None)
        if (al_eq(head(tail(pi)), head(tail(ai))) and al_eq(nth(3, pi), nth(3, ai))):
            return xar_t15_match_record_fields(head(pi), head(ai), vars, bs, st)
        else:
            return None
    elif (pairp(p_2) and
        al_truthy(xar_t15_find(st.get("registry"), "assoc/", head(p_2), st.get("scope"), st.get("imports")))):
        return bs
    elif (pairp(p_2) and pairp(a) and al_equal(xar_t15_head(p_2), xar_t15_head(a))):
        return xar_t15_match_list(tail(p_2), tail(a), vars, bs, st)
    elif al_equal(p_2, a):
        return bs
    else:
        return None

# Match record fields canonically while ignoring the erased row and ownership metadata.
# local
def xar_t15_match_record_fields(ps, as_, vars, bs, st):
    if (bs is None):
        return None
    elif ((ps is None) and (as_ is None)):
        return bs
    elif (pairp(ps) and
        pairp(as_) and
        al_equal(xar_t15_bind_key(caar(ps)), xar_t15_bind_key(caar(as_))) and
        al_eq(xar_t15_record_optional_p(head(ps)), xar_t15_record_optional_p(head(as_)))):
        return xar_t15_match_record_fields(tail(ps), tail(as_), vars, xar_t15_match(xar_t15_record_field_type(head(ps)), xar_t15_record_field_type(head(as_)), vars, bs, st), st)
    else:
        return None

# Check constructor arity and propagate repeated variable bindings across arguments.
# local
def xar_t15_match_list(ps, as_, vars, bs, st):
    if (bs is None):
        return None
    elif ((ps is None) and (as_ is None)):
        return bs
    elif (pairp(ps) and pairp(as_)):
        return xar_t15_match_list(tail(ps), tail(as_), vars, xar_t15_match(head(ps), head(as_), vars, bs, st), st)
    else:
        return None

# Build the type variable set shared by checked matching and expected-type substitution.
# local
def xar_t15_binding_set(tps):
    return xar_tparam_strs_to_set(xar_tparam_strs(tps, None), {})

# Use the renderer's prescanned impl records so module imports and external impl sites agree.
# local
def xar_t15_known_impls(key: str, st):
    return xar_map_list(xar_trait_impl_recs(key, st.get("renderer-stbl")), (lambda r: al_at(r, 0)))

# Only one checked impl may be selected for a fully determined tuple.
# local
def xar_t15_select_impl(fs, tuple_2, st, hit):
    if (not pairp(fs)):
        return hit
    else:
        f = head(fs)
        ps = xar_t15_impl_types(f)
        vars = xar_t15_binding_set(xar_impl_cons(f))
        bs = xar_t15_match_list(ps, tuple_2, vars, {}, map_put(map_put(st, "where", None), "match-impl", True))
        if (not al_truthy(bs)):
            return xar_t15_select_impl(tail(fs), tuple_2, st, hit)
        elif al_truthy(hit):
            return None
        else:
            return xar_t15_select_impl(tail(fs), tuple_2, st, [f, bs])

# Assign deterministic witness argument names to actual trait constraints, skipping equalities.
# local
def xar_t15_scope_constraints(xs, i: int, acc):
    if (not pairp(xs)):
        return reverse(acc)
    elif al_eq(caar(xs), sym("=")):
        return xar_t15_scope_constraints(tail(xs), i, acc)
    else:
        return xar_t15_scope_constraints(tail(xs), al_wrap((i + 1)), cons(cons(string_to_symbol(("__xar_w" + str(i))), head(xs)), acc))

# Find a unique scope witness by checking every known tuple position against the constraint.
# local
def xar_t15_scope_match(xs, key: str, tuple_2, st, hit):
    if (not pairp(xs)):
        return hit
    else:
        item = head(xs)
        c = tail(item)
        if (al_equal(xar_t15_trait_key(head(c), st), key) and
            al_truthy(xar_t15_match_list(tail(c), tuple_2, {}, {}, st))):
            if al_truthy(hit):
                return None
            else:
                return xar_t15_scope_match(tail(xs), key, tuple_2, st, item)
        else:
            return xar_t15_scope_match(tail(xs), key, tuple_2, st, hit)

# Resolve a selected generic impl's own bound witnesses, with a recursion cap on cyclic bounds.
# local
def xar_t15_impl_bound_info(cs, bs, st, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        c = head(cs)
        k = xar_t15_trait_key(head(c), st)
        tuple_2 = xar_map_list(tail(c), (lambda x: xar_t15_subst(x, bs)))
        info = xar_t15_call_info(k, tuple_2, None, st)
        if al_truthy(info):
            return xar_t15_impl_bound_info(tail(cs), bs, st, cons(info, acc))
        else:
            return xar_t15_witness_error(head(c), st)

# Tell target emitters exactly which dictionary or specialization to name.
# local
def xar_t15_call_info(key: str, tuple_2, ret, st):
    rg = st.get("registry")
    tf = rg.get(("trait/" + key))
    depth = al_map_get_or(st, "bound-depth", 0)
    trait = (string_to_symbol(key) if al_equal(st.get("lang"), "cpp") else (head(head(tail(tf))) if pairp(head(tail(tf))) else head(tail(tf))))
    scoped = xar_t15_scope_match(st.get("dictionaries"), key, tuple_2, st, None)
    chosen = (tail(tail(scoped)) if al_truthy(scoped) else tuple_2)
    if ((tf is None) or (depth >= 16)):
        return None
    elif (al_truthy(scoped) and al_truthy(head(scoped))):
        return [trait, chosen, chosen, None, head(scoped), ret, None]
    elif al_truthy(xar_all_p(chosen, (lambda a: al_bool((not al_truthy(xar_t15_imprecise_p(a))))))):
        hit = xar_t15_select_impl(xar_t15_known_impls(key, st), chosen, st, None)
        if al_truthy(hit):
            f = head(hit)
            bs = head(tail(hit))
            ps = xar_impl_cons(f)
            inst = xar_map_list(ps, (lambda p: bs.get(xar_t15_bind_key(xar_t15_tp_sym(p)))))
            cs = xar_t15_shorthand_where(ps, None)
            sub = xar_t15_impl_bound_info(cs, bs, map_put(st, "bound-depth", al_wrap((depth + 1))), None)
            return [trait, xar_t15_impl_types(f), chosen, inst, None, ret, sub]
        else:
            return None
    else:
        return None

# Preserve a literal keyword AST for record element selection.
# local
def xar_t15_quoted_key(x):
    if (pairp(x) and
        al_eq(head(x), sym("quote")) and
        pairp(tail(x)) and
        al_truthy(xar_t15_keyword_p(head(tail(x))))):
        return head(tail(x))
    else:
        return None

# Supply every constructor argument's structural expected type where the syntax determines it.
# local
def xar_t15_ctor_want(h: str, args, want, i: int):
    want_2 = (head(tail(want)) if (al_truthy(xar_ty_opt_p(want)) and (not al_equal(h, "?"))) else want)
    wh = xar_t15_head(want_2)
    if (al_equal(h, "cons") and al_equal(wh, "pair")):
        return nth(al_wrap((i + 1)), want_2)
    elif (al_equal(h, "cons") and al_equal(wh, "list")):
        if al_num_eq(i, 0):
            return head(tail(want_2))
        else:
            return want_2
    elif ((al_equal(h, "list") or al_equal(h, "vec") or al_equal(h, "pvec")) and
        (al_equal(wh, "list") or al_equal(wh, "vec") or al_equal(wh, "pvec"))):
        return head(tail(want_2))
    elif ((al_equal(h, "vec") or al_equal(h, "values") or al_equal(h, "tuple")) and
        (al_equal(wh, "tuple") or al_equal(wh, "values"))):
        return nth(al_wrap((i + 1)), want_2)
    elif (al_equal(h, "map") and al_num_eq((i % 2), 1) and al_truthy(xar_t15_record_p(want_2))):
        k = xar_t15_quoted_key(nth(al_wrap((i - 1)), args))
        f = (xar_t15_record_field(xar_t15_record_info(want_2, None, None), k) if al_truthy(k) else None)
        if al_truthy(f):
            return xar_t15_record_field_type(f)
        else:
            return None
    elif (al_equal(h, "map") and al_equal(wh, "map")):
        return nth(al_wrap(((i % 2) + 1)), want_2)
    elif (al_equal(h, "?") and al_equal(wh, "?")):
        return head(tail(want_2))
    else:
        return None

# Erase a callee's unbound variables before exposing its parameter type to a nested call.
# local
def xar_t15_want_subst(ty, vars, bs):
    if symbolp(ty):
        k = xar_t15_bind_key(ty)
        if (k in vars):
            if mapp(bs):
                return bs.get(k)
            else:
                return None
        else:
            return ty
    elif al_truthy(xar_t15_record_p(ty)):
        return cons(head(ty), xar_t15_map_record_items(tail(ty), (lambda x: xar_t15_want_subst(x, vars, bs))))
    elif pairp(ty):
        return cons(head(ty), xar_map_list(tail(ty), (lambda x: xar_t15_want_subst(x, vars, bs))))
    else:
        return ty

# Walk actual parameters once, checking each against the declared shape as information becomes available.
# local
def xar_t15_walk_args(xs, fs, vars, bs, st, whole, want, i: int, ea, ta):
    if (not pairp(xs)):
        return (reverse(ea), reverse(ta), bs)
    else:
        formal = (head(fs) if pairp(fs) else None)
        raw_want = (
            xar_t15_want_subst(formal, vars, bs)
            if al_truthy(formal)
            else xar_t15_ctor_want(xar_t15_head(whole), tail(whole), want, i)
        )
        e, ty = xar_t15_expr(head(xs), raw_want, st)
        bs1 = (xar_t15_match(formal, ty, vars, bs, st) if al_truthy(formal) else bs)
        bs2 = (bs1 if mapp(bs1) else bs)
        return xar_t15_walk_args(tail(xs), (tail(fs) if pairp(fs) else None), vars, bs2, st, whole, want, al_wrap((i + 1)), cons(e, ea), cons(ty, ta))

# Expose return-only errors at the renderer boundary instead of guessing from implementation count.
# local
def xar_t15_witness_error(method, st):
    raise RuntimeError(("render: return-only call to " + str(method) + " needs an explicit witness in " + st.get("lang")))

# Rewrite bare associated names in trait signatures into full projections before inference.
# local
def xar_t15_method_assocs(xs, tps, prefix, acc):
    if (not pairp(xs)):
        return acc
    else:
        a = head(tail(head(xs)))
        head_2 = (string_to_symbol((prefix + "/" + str(a))) if al_truthy(prefix) else a)
        return xar_t15_method_assocs(tail(xs), tps, prefix, map_put(acc, xar_t15_bind_key(a), cons(head_2, tps)))

# Resolve T15 methods using argument evidence, then return evidence, then scoped constraints.
# local
def xar_t15_walk_method(x, info, tf, want, st):
    key = head(info)
    d = head(tail(info))
    tps = xar_t15_trait_params(tf)
    prefix = (xar_key_mod(str(head(x))) if al_equal(st.get("lang"), "cpp") else None)
    vars = xar_t15_binding_set(tps)
    as_ = xar_t15_method_assocs(xar_t15_assocs(tf), tps, prefix, {})
    r = xar_t15_subst(xar_t15_return(tail(tail(d))), as_)
    ps = xar_map_list(xar_t15_formal_types(head(tail(d))), (lambda p: xar_t15_subst(p, as_)))
    resolved_want = xar_t15_resolve_type(want, st, 0)
    want_base = (head(tail(resolved_want)) if al_truthy(xar_ty_opt_p(resolved_want)) else resolved_want)
    expected = (
        want_base
        if ((not al_truthy(xar_ty_opt_p(r))) and al_truthy(xar_ty_opt_p(resolved_want)))
        else resolved_want
    )
    es, _tys, bs0 = xar_t15_walk_args(tail(x), ps, vars, {}, st, x, None, 0, None, None)
    bs = (xar_t15_match(r, expected, vars, bs0, st) if (al_truthy(bs0) and al_truthy(expected)) else bs0)
    tuple_2 = (xar_map_list(tps, (lambda p: bs.get(xar_t15_bind_key(p)))) if al_truthy(bs) else None)
    hit = (xar_t15_call_info(key, tuple_2, None, st) if al_truthy(bs) else None)
    if al_truthy(hit):
        chosen = nth(2, hit)
        sub = xar_t15_zip_bindings(tps, chosen, {})
        rr = xar_t15_resolve_type(xar_t15_subst(r, sub), st, 0)
        meta = [head(hit), head(tail(hit)), chosen, nth(3, hit), nth(4, hit), rr, nth(6, hit)]
        return (cons(sym("__xar_t15_call"), cons(meta, cons(head(x), es))), rr)
    else:
        return xar_t15_witness_error(head(x), st)

# Pair declaration-order parameters with their determined argument or return types.
# local
def xar_t15_zip_bindings(ps, ts, bs):
    if (pairp(ps) and pairp(ts)):
        return xar_t15_zip_bindings(tail(ps), tail(ts), map_put(bs, xar_t15_bind_key(head(ps)), head(ts)))
    else:
        return bs

# Determine every witness passed to a constrained generic without inventing a fallback.
# local
def xar_t15_generic_witnesses(cs, vars, bs, st, fn, acc):
    if (not pairp(cs)):
        return reverse(acc)
    elif al_eq(caar(cs), sym("=")):
        return xar_t15_generic_witnesses(tail(cs), vars, bs, st, fn, acc)
    else:
        c = head(cs)
        key = xar_t15_trait_key(head(c), st)
        tuple_2 = xar_map_list(tail(c), (lambda v: xar_t15_want_subst(v, vars, bs)))
        hit = xar_t15_call_info(key, tuple_2, None, st)
        if al_truthy(hit):
            return xar_t15_generic_witnesses(tail(cs), vars, bs, st, fn, cons(hit, acc))
        else:
            return xar_t15_witness_error(fn, st)

# Locate the owning trait key behind a local or qualified constraint head.
# local
def xar_t15_trait_key(x, st) -> str:
    return xar_t15_import_key(st.get("registry"), "trait/", x, st.get("scope"), st.get("imports"))

# Classify backends which materialize runtime dictionary parameters on generic declarations.
# local
def xar_t15_dictionary_target_p(lang: str) -> bool:
    return al_bool((not al_truthy(xar_str_eq2(lang, "rust", "cpp"))))

# Infer structural values and primitive operations not covered by the old local type inferencer.
# local
def xar_t15_application_result(x, tys, want, st):
    h = xar_t15_head(x)
    cty = head(tys)
    ch = xar_t15_head(cty)
    ctype = xar_t15_resolve_type(cty, st, 0)
    if al_equal(h, "cons"):
        if al_equal(xar_t15_head(want), "list"):
            return want
        elif (al_truthy(head(tys)) and al_truthy(head(tail(tys)))):
            return [sym("pair"), head(tys), head(tail(tys))]
        else:
            return None
    elif al_equal(h, "values"):
        return cons(sym("values"), tys)
    elif ((al_equal(h, "list") or al_equal(h, "vec") or al_equal(h, "pvec")) and
        al_truthy(head(tys)) and
        al_truthy(xar_all_p(tail(tys), (lambda ty: al_equal(ty, head(tys)))))):
        return [string_to_symbol(h), head(tys)]
    elif (al_equal(h, "car") and al_equal(ch, "pair")):
        return head(tail(cty))
    elif (al_equal(h, "cdr") and al_equal(ch, "pair")):
        return nth(2, cty)
    elif (al_equal(h, "has") or al_equal(h, "map-has") or al_equal(h, "mapp")):
        return sym("bool")
    elif (al_equal(h, "number-to-string") or al_equal(h, "str")):
        return sym("str")
    elif ((al_equal(h, "get") or
            al_equal(h, "map-get") or
            al_equal(h, "get-or") or
            al_equal(h, "map-get-or")) and
        al_truthy(xar_t15_record_p(ctype))):
        info = xar_t15_record_info(ctype, None, None)
        k = xar_t15_quoted_key(nth(2, x))
        f = (xar_t15_record_field(info, k) if al_truthy(k) else None)
        if al_truthy(f):
            rt = xar_t15_record_field_type(f)
            read = xar_str_eq2(h, "get", "map-get")
            fallback = nth(3, x)
            dt = nth(2, tys)
            if (al_truthy(xar_t15_record_optional_p(f)) and
                (not al_truthy(xar_ty_opt_p(rt))) and
                (al_truthy(read) or al_truthy(xar_ty_nil_member_p(fallback)))):
                return [sym("?"), rt]
            elif ((not al_truthy(read)) and
                al_truthy(xar_t15_record_optional_p(f)) and
                al_truthy(dt) and
                (not al_equal(dt, rt))):
                return [sym("or"), rt, dt]
            else:
                return rt
        else:
            return None
    elif (al_equal(h, "map") and al_truthy(xar_t15_record_p(want))):
        return want
    else:
        return xar_t15_infer(x, st)

# Materialize owned string literals before native deduction would infer a borrowed string type.
# local
def xar_t15_owned_args(es, formals, vars, bs, acc):
    if (not pairp(es)):
        return reverse(acc)
    else:
        e = head(es)
        formal = (head(formals) if pairp(formals) else None)
        ty = xar_t15_want_subst(formal, vars, bs)
        return xar_t15_owned_args(tail(es), (tail(formals) if pairp(formals) else None), vars, bs, cons(
            (
                [sym("str"), e]
                if (stringp(e) and symbolp(ty) and al_equal(xar_t15_prim_key(ty), "str"))
                else e
            ),
            acc
        ))

# Keep an owned Rust value available when a later constructor argument also references it.
# local
def xar_t15_rust_clone_constructor(x, args, st):
    a = head(args)
    if (al_equal(st.get("lang"), "rust") and
        al_equal(xar_t15_head(x), "cons") and
        symbolp(a) and
        al_truthy(xar_t15_rust_needs_clone_p(a, head(tail(args)), st))):
        return cons(sym("cons"), cons([sym("__xar_t15_clone"), a], tail(args)))
    else:
        return cons(head(x), args)

# Clone only a generic receiver whose Rust where clause supplies Clone.
# local
def xar_t15_rust_needs_clone_p(x, later, st) -> bool:
    ty = xar_infer_arg_ty(x, st)
    return (
        (
            (
                (
                    xar_t15_rust_type_bounded_p(ty, st.get("where"))
                    if al_truthy(member(x, tail(tail(tail(later)))))
                    else None
                )
                if al_equal(xar_t15_head(later), "__xar_t15_call")
                else None
            )
            if pairp(later)
            else None
        )
        if al_truthy(ty)
        else None
    )

# Look for the receiver type in an explicit trait constraint rather than in an equality.
# local
def xar_t15_rust_type_bounded_p(ty, cs) -> bool:
    if (not pairp(cs)):
        return None
    else:
        return (
            True
            if ((not al_eq(caar(cs), sym("="))) and al_equal(ty, head(tail(head(cs)))))
            else xar_t15_rust_type_bounded_p(ty, tail(cs))
        )

# Rewrite ordinary calls with instantiated argument expectations and optional witness arguments.
# local
def xar_t15_walk_call(x, sig, want, st):
    hdr = head(sig)
    decl = nth(2, sig)
    vars = xar_t15_binding_set(xar_t15_header_params(hdr))
    needed = xar_t15_resolve_type(want, st, 0)
    constraints = xar_t15_where(hdr)
    bs0 = al_or(
        (xar_t15_match(decl, needed, vars, {}, st) if (al_truthy(decl) and al_truthy(needed)) else None),
        lambda: {}
    )
    es, tys, bs = xar_t15_walk_args(tail(x), head(tail(sig)), vars, bs0, st, x, needed, 0, None, None)
    native = (xar_str_eq2(st.get("lang"), "rust", "cpp") if al_truthy(constraints) else None)
    es1 = (
        xar_t15_owned_args(es, head(tail(sig)), vars, (bs if al_truthy(bs) else bs0), None)
        if al_truthy(native)
        else es
    )
    e = xar_t15_rust_clone_constructor(x, es1, st)
    rt = (
        xar_t15_resolve_type(xar_t15_subst(decl, (bs if al_truthy(bs) else bs0)), st, 0)
        if al_truthy(decl)
        else xar_t15_application_result(e, tys, needed, st)
    )
    if (al_truthy(constraints) and al_truthy(xar_t15_dictionary_target_p(st.get("lang")))):
        info = xar_t15_generic_witnesses(constraints, vars, (bs if al_truthy(bs) else bs0), st, head(x), None)
        return ((cons(sym("__xar_t15_generic"), cons(head(x), cons(info, es))) if al_truthy(info) else e), rt)
    else:
        return (e, rt)

# Rewrite a sequence with an expected type only at its tail position.
# local
def xar_t15_walk_body(xs, want, st, acc):
    if (not pairp(xs)):
        return (reverse(acc), None)
    elif (tail(xs) is None):
        e, ty = xar_t15_expr(head(xs), want, st)
        return (reverse(cons(e, acc)), ty)
    else:
        e, _ty = xar_t15_expr(head(xs), None, st)
        return xar_t15_walk_body(tail(xs), want, st, cons(e, acc))

# Record a new binder even when its annotation and inferred type are unknown.
# local
def xar_t15_var(st, name, ty):
    vt = al_map_get_or(st, "__cur_var_tys", {})
    return map_put(st, "__cur_var_tys", map_put(vt, xar_t15_bind_key(name), ty))

# Type a parallel or sequential set of let initializers and preserve their original binder syntax.
# local
def xar_t15_walk_let(xs, outer, inner, star, acc):
    if (not pairp(xs)):
        return (reverse(acc), inner)
    else:
        b = head(xs)
        if (not (pairp(b) and pairp(tail(b)))):
            return xar_t15_walk_let(tail(xs), outer, inner, star, cons(b, acc))
        else:
            nm, _ht, ty = xar_split_let_lhs(head(b))
            e, inferred = xar_t15_expr(head(tail(b)), ty, (inner if al_truthy(star) else outer))
            return xar_t15_walk_let(tail(xs), outer, xar_t15_var(inner, nm, (ty if al_truthy(ty) else inferred)), star, cons([head(b), e], acc))

# Project bind annotations onto the producer's result tuple without mistaking binders for expressions.
# local
def xar_t15_bind_vars(vs, tys, st):
    if (not pairp(vs)):
        return st
    else:
        nm, _ht, ty = xar_split_let_lhs(head(vs))
        return xar_t15_bind_vars(tail(vs), (tail(tys) if pairp(tys) else None), xar_t15_var(st, nm, (ty if al_truthy(ty) else head(tys))))

# Keep branch patterns and case keys data while typing their body results (shadowing match pattern binders).
# local
def xar_t15_walk_clauses(xs, want, st, mode: str, acc):
    if (not pairp(xs)):
        return reverse(acc)
    else:
        c = head(xs)
        if (not pairp(c)):
            return xar_t15_walk_clauses(tail(xs), want, st, mode, cons(c, acc))
        else:
            hd, _ty = (xar_t15_expr(head(c), None, st) if al_equal(mode, "cond") else (head(c), None))
            bst = (xar_t15_match_pat_st(hd, st) if al_equal(mode, "match") else st)
            body, _rt = xar_t15_walk_body(tail(c), want, bst, None)
            return xar_t15_walk_clauses(tail(xs), want, st, mode, cons(cons(hd, body), acc))

# Check lexical binding before using a global function or method with the same name.
# local
def xar_t15_shadowed_p(x, st) -> bool:
    return al_bool((xar_t15_bind_key(x) in al_map_get_or(st, "__cur_var_tys", {})))

# Walk a typed lambda tail under its own parameters and return annotation.
# local
def xar_t15_lambda(x, st):
    ps = head(tail(x))
    rest = tail(tail(x))
    r = xar_t15_return(rest)
    bs = (tail(tail(rest)) if al_truthy(r) else rest)
    es, rt = xar_t15_walk_body(bs, r, xar_stbl_with_param_tys(st, ps), None)
    return (cons(head(x), cons(ps, (cons(sym("->"), cons(r, es)) if al_truthy(r) else es))), [sym("fn"), xar_t15_formal_types(ps), (r if al_truthy(r) else rt)])

# Carry constructor and lexical expected types without letting them leak to unrelated expressions.
# local
def xar_t15_expr(x, want, st):
    h = xar_t15_head(x)
    if ((not pairp(x)) or al_truthy(xar_str_eq2(h, "quote", "quasiquote"))):
        return (x, xar_t15_infer(x, st))
    elif (not al_truthy(xar_proper_list_p(x))):
        return (x, None)
    elif (al_equal(h, "let") or al_equal(h, "let*") or al_equal(h, "par-let")):
        bs, inner = xar_t15_walk_let(head(tail(x)), st, st, al_equal(h, "let*"), None)
        es, ty = xar_t15_walk_body(tail(tail(x)), want, inner, None)
        return (cons(head(x), cons(bs, es)), ty)
    elif (al_equal(h, "bind") or al_equal(h, "mv-let")):
        vs = head(tail(x))
        ts = xar_map_list(vs, (lambda v: (lambda _n, _ht, ty: ty)(*(xar_split_let_lhs(v)))))
        wt = (head(ts) if (pairp(ts) and (tail(ts) is None)) else cons(sym("values"), ts))
        producer, pt = xar_t15_expr(nth(2, x), wt, st)
        inner = xar_t15_bind_vars(vs, (tail(pt) if al_equal(xar_t15_head(pt), "values") else [pt]), st)
        es, ty = xar_t15_walk_body(tail(tail(tail(x))), want, inner, None)
        return (cons(head(x), cons(vs, cons(producer, es))), ty)
    elif al_truthy(xar_str_eq2(h, "lambda", "fn")):
        return xar_t15_lambda(x, st)
    elif al_equal(h, "progn"):
        es, ty = xar_t15_walk_body(tail(x), want, st, None)
        return (cons(head(x), es), ty)
    elif al_equal(h, "if"):
        c, _ct = xar_t15_expr(head(tail(x)), None, st)
        es, ty = xar_t15_walk_branches(tail(tail(x)), want, st, None, None)
        return (cons(head(x), cons(c, es)), ty)
    elif al_equal(h, "cond"):
        return (cons(head(x), xar_t15_walk_clauses(tail(x), want, st, h, None)), want)
    elif (al_equal(h, "case") or al_equal(h, "match")):
        e, _ty = xar_t15_expr(head(tail(x)), None, st)
        return (cons(head(x), cons(e, xar_t15_walk_clauses(tail(tail(x)), want, st, h, None))), want)
    elif al_truthy(xar_t18b_dyn_form_p(h)):
        return xar_t18b_walk_t15_dyn(x, (lambda e: (lambda e2, _t: e2)(*(xar_t15_expr(e, None, st)))))
    else:
        return xar_t15_ordinary_expr(x, want, st)

# Carry the same expected result into both branch values.
# local
def xar_t15_walk_branches(xs, want, st, acc, ty):
    if (not pairp(xs)):
        return (reverse(acc), (want if al_truthy(want) else ty))
    else:
        e, it = xar_t15_expr(head(xs), want, st)
        return xar_t15_walk_branches(tail(xs), want, st, cons(e, acc), (it if ((acc is None) or al_equal(ty, it)) else None))

# Apply trait resolution only to a known unshadowed method of a Wave-T15 declaration.
# local
def xar_t15_ordinary_expr(x, want, st):
    rg = st.get("registry")
    scope = st.get("scope")
    fn = head(x)
    free = (symbolp(fn) and al_bool((not al_truthy(xar_t15_shadowed_p(fn, st)))))
    mi = (xar_t15_find(rg, "method/", fn, scope, st.get("imports")) if al_truthy(free) else None)
    tf = (rg.get(("trait/" + head(mi))) if al_truthy(mi) else None)
    fs = (xar_t15_find(rg, "sig/", fn, scope, st.get("imports")) if al_truthy(free) else None)
    if (al_truthy(mi) and al_truthy(xar_t15_trait_p(tf))):
        return xar_t15_walk_method(x, mi, tf, want, st)
    else:
        return xar_t15_walk_call(x, fs, want, st)

# Keep the legacy path unchanged unless this file actually contains T15 syntax.
# local
def xar_t15_active_p(todo) -> bool:
    if (not pairp(todo)):
        return None
    else:
        x = head(todo)
        h = xar_t15_head(x)
        if (al_equal(h, "quote") or al_equal(h, "quasiquote")):
            return xar_t15_active_p(tail(todo))
        elif (al_truthy(xar_t15_record_p(x)) or
            al_truthy(xar_t15_trait_p(x)) or
            (pairp(x) and
                al_truthy(xar_t15_def_head_p(head(x))) and
                al_truthy(xar_t15_where(head(tail(x)))))):
            return True
        elif pairp(x):
            return xar_t15_active_p(xar_push_list_rev(x, tail(todo)))
        else:
            return xar_t15_active_p(tail(todo))

# Apply a trait impl's bare associated-type aliases to annotated parameter types.
# local
def xar_t15_annotate_params(ps, aliases):
    return xar_map_list(
        ps,
        (lambda p: (
            cons(head(p), cons(xar_t15_subst(head(tail(p)), aliases), tail(tail(p))))
            if (pairp(p) and pairp(tail(p)))
            else p
        ))
    )

# Index bare associated members within one impl without changing the declaration's bindings.
# local
def xar_t15_assoc_aliases(ds, out):
    if (not pairp(ds)):
        return out
    else:
        d = head(ds)
        return xar_t15_assoc_aliases(tail(ds), map_put(out, xar_t15_bind_key(head(tail(d))), nth(2, d)))

# Read explicit or shorthand constraints on a parameterized impl's own variables.
# local
def xar_t15_shorthand_where(ps, acc):
    if (not pairp(ps)):
        return reverse(acc)
    else:
        p = head(ps)
        return xar_t15_shorthand_where(tail(ps), (xar_rev_append(xar_map_list(tail(p), (lambda tr: [tr, head(p)])), acc) if pairp(p) else acc))

# Collect concrete self and supertrait tuples available inside an impl/default copy.
# local
def xar_t15_impl_scope(f, tf):
    if (not al_truthy(xar_t15_trait_p(tf))):
        return None
    else:
        ps = xar_t15_trait_params(tf)
        ts = xar_t15_impl_types(f)
        bs = xar_t15_zip_bindings(ps, ts, {})
        sup = xar_trait_supers(tf)
        return cons(
            cons(None, cons(xar_t15_impl_trait(f), ts)),
            xar_map_list(sup, (lambda s: cons(None, xar_t15_subst(s, bs))))
        )

# Rewrite definition tails with typed parameters, declared constraints and the annotated result.
# local
def xar_t15_walk_def(f, st, aliases, extra):
    hdr = head(tail(f))
    ps = xar_t15_annotate_params(nth(2, f), aliases)
    rest = tail(tail(tail(f)))
    rt = xar_t15_return(rest)
    r = xar_t15_subst(rt, aliases)
    raw_cs = xar_t15_where(hdr)
    cs = xar_append_fast(raw_cs, extra)
    local = xar_stbl_with_param_tys(
        map_put(map_put(st, "where", cs), "dictionaries", xar_append_fast(xar_t15_scope_constraints(raw_cs, 0, None), st.get("impl-scope"))),
        ps
    )
    r2 = xar_t15_resolve_type(r, local, 0)
    xs = (tail(tail(rest)) if al_truthy(rt) else rest)
    hd = xar_t15_erase_row_header(hdr, cons(r, xar_t15_formal_types(ps)))
    es, _tr = xar_t15_walk_body(xs, r2, local, None)
    return cons(head(f), cons(hd, cons(ps, (cons(sym("->"), cons(r, es)) if al_truthy(rt) else es))))

# Specialize omitted default definitions against the concrete impl tuple before resolving their calls.
# local
def xar_t15_fill_defaults(f, tf):
    ms = xar_map_list(xar_impl_members(f), (lambda d: string_downcase(xar_impl_member_name(d))))
    sub = xar_t15_zip_bindings(xar_t15_trait_params(tf), xar_t15_impl_types(f), {})
    ds = xar_filter(
        xar_trait_defaults(tf),
        (lambda d: al_bool((not al_truthy(xar_str_in_list_p(xar_t15_bind_key(head(tail(d))), ms)))))
    )
    return xar_append_fast(f, xar_map_list(ds, (lambda d: xar_t15_subst_default(d, sub))))

# Bind type positions in a copied default without replacing unrelated variable references.
# local
def xar_t15_subst_default(d, sub):
    ps = xar_t15_annotate_params(nth(2, d), sub)
    rest = tail(tail(tail(d)))
    r = xar_t15_return(rest)
    return cons(
        head(d),
        cons(
            head(tail(d)),
            cons(ps, (cons(sym("->"), cons(xar_t15_subst(r, sub), tail(tail(rest)))) if al_truthy(r) else rest))
        )
    )

# Keep T15 impl grammar intact, while making method bodies and missing defaults concrete enough to render.
# local
def xar_t15_walk_impl(f, st):
    key = xar_t15_trait_key(xar_t15_impl_trait(f), st)
    tf = st.get("registry").get(("trait/" + key))
    full = (xar_t15_fill_defaults(f, tf) if al_truthy(xar_t15_trait_p(tf)) else f)
    aliases = xar_t15_assoc_aliases(xar_t15_assocs(f), {})
    extra = xar_t15_shorthand_where(xar_impl_cons(f), None)
    inner = map_put(st, "impl-scope", xar_t15_impl_scope(f, tf))
    return cons(
        head(full),
        cons(
            head(tail(full)),
            xar_map_list(
                tail(tail(full)),
                (lambda d: (
                    xar_t15_walk_def(d, inner, aliases, extra)
                    if (pairp(d) and al_truthy(xar_t15_def_head_p(head(d))) and pairp(tail(tail(d))))
                    else d
                ))
            )
        )
    )

# Erase row binders on data/type declaration headers while keeping full record shape annotations.
# local
def xar_t15_walk_type_decl(f):
    return cons(head(f), cons(xar_t15_erase_row_header(head(tail(f)), tail(tail(f))), tail(tail(f))))

# Rewrite one top-level form without mixing a module's imports into its parent scope.
# local
def xar_t15_walk_form(f, st):
    h = xar_t15_head(f)
    if (al_equal(h, "module") and symbolp(head(tail(f)))):
        scope = xar_t15_key(st.get("scope"), head(tail(f)))
        inner = map_put(map_put(st, "scope", scope), "imports", xar_mod_ctx_empty(scope))
        return cons(head(f), cons(head(tail(f)), xar_t15_walk_forms(tail(tail(f)), inner, None)))
    elif (pairp(f) and
        al_truthy(xar_t15_def_head_p(head(f))) and
        pairp(tail(tail(f))) and
        al_truthy(xar_fn_hdr_p(head(tail(f))))):
        return xar_t15_walk_def(f, st, {}, None)
    elif al_truthy(xar_impl_form_p(f)):
        return xar_t15_walk_impl(f, st)
    elif (al_truthy(xar_str_eq2(h, "struct", "defstruct")) or
        al_truthy(xar_str_eq2(h, "data", "deftype")) or
        al_equal(h, "type")):
        return xar_t15_walk_type_decl(f)
    elif (al_truthy(xar_trait_form_p(f)) or
        al_equal(h, "export") or
        al_equal(h, "newtype") or
        al_equal(h, "defmacro") or
        al_truthy(xar_str_eq2(h, "defextern", "defvar"))):
        return f
    else:
        e, _ty = xar_t15_expr(f, None, st)
        return e

# Thread source-order imports while retaining declaration and docblock positions.
# local
def xar_t15_walk_forms(forms, st, acc):
    if (not pairp(forms)):
        return reverse(acc)
    else:
        f = head(forms)
        if al_equal(xar_t15_head(f), "import"):
            return xar_t15_walk_forms(tail(forms), map_put(st, "imports", xar_mod_ctx_apply_import(st.get("imports"), f, st.get("renderer-stbl"))), cons(f, acc))
        else:
            return xar_t15_walk_forms(tail(forms), st, cons(xar_t15_walk_form(f, st), acc))

# Compute language-sensitive signatures for native impls that lack explicit witness namespaces.
# local
def xar_t15_erased_type(ty, vars, st) -> str:
    resolved = xar_t15_resolve_type(ty, st, 0)
    lang = st.get("lang")
    r = xar_t15_type_in(resolved, lang, {}, None, xar_stbl_with_tpset({}, vars), vars)
    return xar_strip_blk_cmts(r)

# Detect erasure in the namespace the backend actually emits; named witnesses keep tuple distinctions.
# local
def xar_t15_erased_impl_key(rec, owner: str, st) -> str:
    f = xar_impl_rec_form(rec)
    lang = st.get("lang")
    ts = xar_t15_impl_types(f)
    stem = xar_t15_witness_raw(owner, ts)
    if al_equal(lang, "cpp"):
        return xar_cpp_erased_t15_impl_key(rec, owner, st)
    elif al_equal(lang, "rust"):
        vars = xar_t15_binding_set(xar_impl_cons(f))
        return (owner + "/" + string_join(xar_map_list(ts, (lambda ty: xar_t15_erased_type(ty, vars, st))), ","))
    elif (al_equal(lang, "go") or al_equal(lang, "kotlin")):
        return xar_name_norm(stem)
    else:
        return string_downcase(stem)

# Describe both source tuples when a target declaration would overwrite or duplicate another.
# local
def xar_t15_erasure_error(f, other, owner: str, st):
    raise RuntimeError(("render: impls " + str(xar_t15_impl_trait(other)) + " " + format_sexp(xar_t15_impl_types(other)) + " and " + str(xar_t15_impl_trait(f)) + " " + format_sexp(xar_t15_impl_types(f)) + " collide after erasure in " + st.get("lang")))

# Reject helper-name collisions before Python or Erlang can bind two methods to the same body.
# local
def xar_t15_check_method_names(ds, f, owner: str, st, seen):
    lang = st.get("lang")
    if (pairp(ds) and al_equal(lang, "py")):
        raw = xar_impl_member_name(head(ds))
        n = xar_sanitize_ident_base(raw, "py", {})
        previous = seen.get(n)
        if al_truthy(previous):
            raise RuntimeError(("render: impls " + owner + " " + format_sexp(xar_t15_impl_types(f)) + ": helpers " + previous + " and " + raw + " collide after erasure in " + lang))
        else:
            return xar_t15_check_method_names(tail(ds), f, owner, st, map_put(seen, n, raw))
    else:
        return seen

# Reject duplicate erased declarations before emitting code that cannot be compiled.
# local
def xar_t15_check_impls(fs, owner: str, st, seen):
    if (not pairp(fs)):
        return seen
    else:
        f = xar_impl_rec_form(head(fs))
        k = xar_t15_erased_impl_key(head(fs), owner, st)
        old = seen.get(k)
        if al_truthy(old):
            return xar_t15_erasure_error(f, old, owner, st)
        else:
            checked = xar_t15_check_method_names(xar_impl_members(f), f, owner, st, {})
            next = (map_put(seen, k, f) if al_truthy(checked) else seen)
            return xar_t15_check_impls(tail(fs), owner, st, (xar_cpp_check_t15_labels(f, owner, st, next) if al_equal(st.get("lang"), "cpp") else next))

# Check T15 impl declarations by canonical owner while preserving legacy unary behavior.
# local
def xar_t15_check_erasure(ks, st, seen):
    if (not pairp(ks)):
        return seen
    else:
        k = head(ks)
        rg = st.get("registry")
        if al_truthy(string_eq_at(k, 0, "trait/")):
            owner = al_sub(k, 6, al_len(k))
            tf = rg.get(k)
            fs = xar_trait_impl_recs(owner, st.get("renderer-stbl"))
            owner_st = map_put(st, "scope", al_or(xar_key_mod(owner), lambda: ""))
            return xar_t15_check_erasure(tail(ks), st, (xar_t15_check_impls(fs, owner, owner_st, seen) if al_truthy(xar_t15_trait_p(tf)) else seen))
        else:
            return xar_t15_check_erasure(tail(ks), st, seen)

# Resolve T15-only calls before language output; compact is intentionally not lowered.
def xar_t15_prepare(forms, lang: str):
    if (al_equal(lang, "compact") or (not al_truthy(xar_t15_active_p(forms)))):
        return forms
    else:
        rg = xar_t15_index(forms, "", {})
        stbl = al_at(xar_prescan_with_cases(forms, {}), 7)
        st = map_put(map_put(map_put(map_put(map_put({}, "scope", ""), "registry", rg), "lang", lang), "renderer-stbl", stbl), "imports", xar_mod_ctx_empty(None))
        checked = xar_t15_check_erasure(map_keys(rg), st, {})
        if al_truthy(checked):
            return xar_t15_walk_forms(forms, st, None)
        else:
            return forms

# Collect `(= proj rhs)` equality constraints from a `:where` list into a `projection-param -> rhs` map.
def xar_t15_nat_eq_map(cs, acc):
    if (not pairp(cs)):
        return acc
    elif (pairp(head(cs)) and
        al_eq(head(head(cs)), sym("=")) and
        pairp(tail(head(cs))) and
        pairp(tail(tail(head(cs)))) and
        pairp(head(tail(head(cs))))):
        return xar_t15_nat_eq_map(tail(cs), map_put(acc, xar_t15_projection_param(head(tail(head(cs)))), nth(2, head(cs))))
    else:
        return xar_t15_nat_eq_map(tail(cs), acc)

# Keep only trait constraints from a `:where` list, dropping `(= ...)` equality constraints.
def xar_t15_nat_non_eq_where(cs):
    return xar_filter(cs, (lambda c: (pairp(c) and al_bool((not al_eq(head(c), sym("=")))))))

# Resolve a trait symbol in `env`/`stbl` and return its raw trait form, or `nil` when absent.
def xar_t15_nat_trait_form(trait_sym, env, stbl):
    if ((stbl is None) or (trait_sym is None)):
        return None
    else:
        tkey = xar_resolve_trait_key_env(str(trait_sym), env, stbl)
        return xar_trait_form_of(tkey, stbl)

# Return the raw associated-type name symbols declared in a trait or impl form in source order.
def xar_t15_nat_trait_assoc_names(tf):
    if (tf is None):
        return None
    else:
        return xar_map_list(xar_t15_assocs(tf), (lambda a: head(tail(a))))

# Look up the RHS type bound to associated type `assoc-raw` in `impl-form`, or `nil` if unbound.
def xar_t15_nat_impl_assoc_binding(impl_form, assoc_raw):
    want = string_downcase(str(assoc_raw))
    return xar_t15_nat_find_assoc_loop(xar_t15_assocs(impl_form), want)

# Tail-recursive search over raw `(:type Name T)` impl entries.
# local
def xar_t15_nat_find_assoc_loop(as_, want: str):
    if (not pairp(as_)):
        return None
    elif (pairp(head(as_)) and
        pairp(tail(head(as_))) and
        pairp(tail(tail(head(as_)))) and
        al_equal(string_downcase(str(head(tail(head(as_))))), want)):
        return nth(2, head(as_))
    else:
        return xar_t15_nat_find_assoc_loop(tail(as_), want)

# Extract lowercased generic variable names declared on a parameterized impl in declaration order.
def xar_t15_nat_impl_cons_vars(f):
    return xar_map_list(xar_impl_cons(f), (lambda c: string_downcase(str((head(c) if pairp(c) else c)))))

# Extract shorthand trait constraints `((Show a) ...)` from a parameterized impl's variable header.
def xar_t15_nat_impl_cons_where(f):
    return xar_t15_nat_cons_where_loop(xar_impl_cons(f), None)

# Tail-recursive collector expanding `(a Show Eq)` impl headers into `((Show a) (Eq a))`.
# local
def xar_t15_nat_cons_where_loop(cs, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        c = head(cs)
        return xar_t15_nat_cons_where_loop(tail(cs), (
            xar_rev_append(xar_map_list(tail(c), (lambda tr: [tr, head(c)])), acc)
            if (pairp(c) and pairp(tail(c)))
            else acc
        ))

# Label one impl target position by its head identifier for witness and Erlang helper naming.
def xar_t15_nat_pattern_label(ty) -> str:
    return xar_label_ident(string_downcase(str((head(ty) if pairp(ty) else ty))))

# Pair lowercased variable names with replacement type ASTs into a substitution map.
def xar_t15_nat_zip_subst(vars, vals, acc):
    if (pairp(vars) and pairp(vals)):
        return xar_t15_nat_zip_subst(tail(vars), tail(vals), map_put(acc, string_downcase(str(head(vars))), head(vals)))
    else:
        return acc

# Substitute lowercased type variable symbols throughout a raw Alien type expression.
def xar_t15_nat_subst_ty(ty, bs):
    if (bs is None):
        return ty
    elif symbolp(ty):
        return al_map_get_or(bs, string_downcase(str(ty)), ty)
    elif pairp(ty):
        return cons(
            (head(ty) if symbolp(head(ty)) else xar_t15_nat_subst_ty(head(ty), bs)),
            xar_map_list(tail(ty), (lambda x: xar_t15_nat_subst_ty(x, bs)))
        )
    else:
        return ty

# Locate the impl form matching `(trait, patterns)` in `stbl`, or `nil` when not declared locally.
def xar_t15_nat_find_impl_for(trait, patterns, env, stbl):
    if ((stbl is None) or (trait is None)):
        return None
    else:
        tkey = xar_resolve_trait_key_env(str(trait), env, stbl)
        want = string_downcase(xar_t15_witness_raw(trait, patterns))
        return xar_t15_nat_find_impl_loop(xar_trait_impls(tkey, stbl), trait, want)

# Tail-recursive search over a trait's impl forms by canonical witness stem.
# local
def xar_t15_nat_find_impl_loop(impls, trait, want: str):
    if (not pairp(impls)):
        return None
    elif al_equal(string_downcase(xar_t15_witness_raw(trait, xar_t15_impl_types(head(impls)))), want):
        return head(impls)
    else:
        return xar_t15_nat_find_impl_loop(tail(impls), trait, want)

# Check whether an AST expression is a quoted keyword literal `':k` and return its symbol, else `nil`.
def xar_t15_nat_quoted_kw(x):
    if (pairp(x) and
        al_eq(head(x), sym("quote")) and
        pairp(tail(x)) and
        symbolp(head(tail(x))) and
        (al_len(str(head(tail(x)))) > 1) and
        al_num_eq(al_at(str(head(tail(x))), 0), 58)):
        return head(tail(x))
    else:
        return None

# Render a T15 trait method name in exported Go PascalCase (`convert` -> `Convert`, `seq-head` -> `SeqHead`).
def xar_t15_go_method_name(mraw: str, kw) -> str:
    return xar_go_field_name(mraw, kw)

# Convert an underscore-separated witness stem (`Convert_i64_str`) into lowerCamelCase Go identifier (`convertI64Str`).
# local
def xar_t15_go_camel_loop(s: str, i: int, n: int, cap_next: bool, acc) -> str:
    if (i >= n):
        return bytes_concat(reverse(acc))
    else:
        cc = al_at(s, i)
        if (al_num_eq(cc, 95) or al_num_eq(cc, 45)):
            return xar_t15_go_camel_loop(s, al_wrap((i + 1)), n, al_bool((not (acc is None))), acc)
        elif (acc is None):
            ch = (bytes_byte(al_wrap((cc + 32))) if ((cc >= 65) and (cc <= 90)) else bytes_byte(cc))
            return xar_t15_go_camel_loop(s, al_wrap((i + 1)), n, None, cons(ch, acc))
        elif (al_truthy(cap_next) and (cc >= 97) and (cc <= 122)):
            return xar_t15_go_camel_loop(s, al_wrap((i + 1)), n, None, cons(xar_cap_cc(cc), acc))
        else:
            return xar_t15_go_camel_loop(s, al_wrap((i + 1)), n, None, cons(bytes_byte(cc), acc))

# Build a collision-free Go witness struct identifier for a T15 impl (`Convert_i64_str` -> `convertI64Str`).
def xar_t15_go_witness_name(trait, patterns, kw, stbl) -> str:
    raw = xar_t15_witness_raw(trait, patterns)
    cam = xar_t15_go_camel_loop(raw, 0, al_len(raw), None, None)
    return xar_t11_fresh(xar_go_fix_head(cam, kw), stbl)

# Render a Go projection type `(Elem c)`, using in-scope trait assoc param or `:where` equality target before `ElemC`.
def xar_t15_go_proj_type(ty, kw, env, stbl, tpset) -> str:
    bound = (None if (tpset is None) else tpset.get(string_downcase(str(head(ty)))))
    pname = xar_t15_projection_param(ty)
    eqm = (None if (stbl is None) else stbl.get("__t15_go_eqs"))
    rhs = (None if (eqm is None) else eqm.get(pname))
    if (not (bound is None)):
        return bound
    elif (not (rhs is None)):
        return xar_go_render_type_tp(rhs, kw, env, stbl, tpset)
    else:
        return pname

# Render a Go interface constraint type `Trait[Arg1, ..., Assoc1, ...]` for a `:where` or impl bound.
def xar_t15_go_constraint_type(c, kw, env, stbl, tpset) -> str:
    tr = head(c)
    cargs = tail(c)
    tname = xar_go_trait_name_in(str(tr), env, stbl, kw)
    rargs = xar_strip_blk_cmts_list(xar_go_render_type_list(cargs, kw, env, stbl, tpset, None), None)
    tf = xar_t15_nat_trait_form(tr, env, stbl)
    assocs = xar_t15_nat_trait_assoc_names(tf)
    aparms = xar_map_list(assocs, (lambda a: xar_t15_go_proj_type(cons(a, cargs), kw, env, stbl, tpset)))
    all = xar_append_fast(rargs, aparms)
    if (all is None):
        return tname
    else:
        return (tname + "[" + string_join(all, ", ") + "]")

# Collect synthetic Go projection type parameters (`ElemC`, ...) introduced by `:where` constraints not fixed by `=`.
def xar_t15_go_extra_proj_params(cs, env, stbl, eqm, seen, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        c = head(cs)
        tf = (
            xar_t15_nat_trait_form(head(c), env, stbl)
            if (pairp(c) and (not al_eq(head(c), sym("="))))
            else None
        )
        assocs = xar_t15_nat_trait_assoc_names(tf)
        seen2, acc2 = xar_t15_go_add_proj_params(assocs, tail(c), eqm, seen, acc)
        return xar_t15_go_extra_proj_params(tail(cs), env, stbl, eqm, seen2, acc2)

# Append unseen, non-equated projection parameter names for one trait constraint.
# local
def xar_t15_go_add_proj_params(assocs, cargs, eqm, seen, acc):
    if (not pairp(assocs)):
        return (seen, acc)
    else:
        pn = xar_t15_projection_param(cons(head(assocs), cargs))
        if ((pn in eqm) or (pn in seen)):
            return xar_t15_go_add_proj_params(tail(assocs), cargs, eqm, seen, acc)
        else:
            return xar_t15_go_add_proj_params(tail(assocs), cargs, eqm, map_put(seen, pn, True), cons(pn, acc))

# Build Go witness parameter names (`__xar_w0`, ...) and interface types for non-equality `:where` constraints.
def xar_t15_go_dict_params(cs, kw, env, stbl, tpset, idx: int, acc_n, acc_t):
    if (not pairp(cs)):
        return (reverse(acc_n), reverse(acc_t))
    else:
        c = head(cs)
        nm = ("__xar_w" + str(idx))
        ty = xar_t15_go_constraint_type(c, kw, env, stbl, tpset)
        return xar_t15_go_dict_params(tail(cs), kw, env, stbl, tpset, al_wrap((idx + 1)), cons(nm, acc_n), cons(ty, acc_t))

# Compute extra Go projection type params, witness parameter names/types, and equality-annotated `stbl` for a `:where` header.
def xar_t15_go_defun_where(hdr, tvars, tpset, env, stbl):
    cs = xar_t15_where(hdr)
    if (cs is None):
        return (tvars, None, None, stbl)
    else:
        kw = xar_env_kw(env)
        eqm = xar_t15_nat_eq_map(cs, {})
        stbl1 = map_put(({} if (stbl is None) else stbl), "__t15_go_eqs", eqm)
        extras = xar_t15_go_extra_proj_params(cs, env, stbl1, eqm, {}, None)
        all_tvars = xar_append_fast(tvars, extras)
        tcs = xar_t15_nat_non_eq_where(cs)
        dnames, dtypes = xar_t15_go_dict_params(tcs, kw, env, stbl1, tpset, 0, None, None)
        return (all_tvars, dnames, dtypes, stbl1)

# Bind Go dictionary parameter names into an environment's local `rmap` and `used` sets.
def xar_t15_go_bind_dicts_env(dnames, env):
    if (not pairp(dnames)):
        return env
    else:
        dn = head(dnames)
        nrm = map_put(xar_env_rmap(env), dn, dn)
        nused = map_put(xar_env_used(env), dn, True)
        env2 = [nrm, nused, xar_env_kw(env), xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)]
        return xar_t15_go_bind_dicts_env(tail(dnames), env2)

# Bind Go witness struct fields (`__xar_w0` -> `__xar_self.__xar_w0`) into `env` for parameterized impl methods.
# local
def xar_t15_go_bind_self_dicts(dnames, env):
    if (not pairp(dnames)):
        return env
    else:
        dn = head(dnames)
        nrm = map_put(xar_env_rmap(env), dn, ("__xar_self." + dn))
        env2 = [
            nrm,
            xar_env_used(env),
            xar_env_kw(env),
            xar_env_curmod(env),
            xar_env_aliases(env),
            xar_env_unqual(env)
        ]
        return xar_t15_go_bind_self_dicts(tail(dnames), env2)

# Emit PascalCase method signatures for a Go Wave-T15 trait interface.
# local
def xar_t15_go_trait_methods(ms, env, stbl, kw, tpset, acc) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        return xar_t15_go_trait_methods(tail(ms), env, stbl, kw, tpset, cons(
            ("\t" + xar_t15_go_method_name(mraw, kw) + "(" + xar_go_sig_params(params, env, stbl, kw, tpset, None) + ") " + (xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "any") + "\n"),
            acc
        ))

# Format supertrait interface embeddings for a Go T15 trait, commenting out duplicate-method embeds that Go rejects.
# local
def xar_t15_go_trait_supers(supers, env, stbl, kw, tpset, seen_ms, acc) -> str:
    if (not pairp(supers)):
        return bytes_concat(reverse(acc))
    else:
        sup = head(supers)
        stype = xar_t15_go_constraint_type(sup, kw, env, stbl, tpset)
        stf = xar_t15_nat_trait_form(head(sup), env, stbl)
        mlows = (
            None
            if (stf is None)
            else xar_map_list(xar_trait_methods(stf), (lambda m: string_downcase(str(head(m)))))
        )
        clash = xar_t15_go_any_seen_p(mlows, seen_ms)
        seen2 = (seen_ms if al_truthy(clash) else xar_t15_go_add_seen(mlows, seen_ms))
        line = (("\t// super: " + stype + "\n") if al_truthy(clash) else ("\t" + stype + "\n"))
        return xar_t15_go_trait_supers(tail(supers), env, stbl, kw, tpset, seen2, cons(line, acc))

# Check whether any method name in `ms` is already present in `seen`.
# local
def xar_t15_go_any_seen_p(ms, seen) -> bool:
    if (not pairp(ms)):
        return None
    elif (head(ms) in seen):
        return True
    else:
        return xar_t15_go_any_seen_p(tail(ms), seen)

# Record a list of lowercased method names into `seen`.
# local
def xar_t15_go_add_seen(ms, seen):
    if (not pairp(ms)):
        return seen
    else:
        return xar_t15_go_add_seen(tail(ms), map_put(seen, head(ms), True))

# Render a Wave-T15 trait (multi-param or associated-type) as a parameterized Go interface.
def xar_t15_go_render_trait(f, env, stbl) -> str:
    traw, _tyvar = xar_trait_hdr(f)
    kw = xar_env_kw(env)
    tname = xar_go_trait_name_in(traw, env, stbl, kw)
    tps = xar_map_list(xar_t15_trait_params(f), (lambda p: string_downcase(str(p))))
    as_ = xar_map_list(xar_t15_nat_trait_assoc_names(f), (lambda a: string_downcase(str(a))))
    all_raw = xar_append_fast(tps, as_)
    tvars, tpset = xar_disambig_tparams(all_raw, kw, True)
    stbl_tp = xar_stbl_with_tpset(stbl, tpset)
    tdecl = xar_go_fmt_tparams_decl(tvars, None)
    sups = xar_t15_go_trait_supers(xar_trait_supers(f), env, stbl_tp, kw, tpset, {}, None)
    body = xar_t15_go_trait_methods(xar_trait_methods(f), env, stbl_tp, kw, tpset, None)
    return ("// Alien trait " + tname + xar_go_fmt_tparams_use(tvars) + "\n" + "type " + tname + tdecl + " interface {\n" + sups + body + "}\n\n")

# Render one T15 impl member directly as a Go method on the witness struct receiver.
# local
def xar_t15_go_render_impl_method(d, recv: str, dnames, env0, stbl) -> str:
    kw = xar_env_kw(env0)
    mname = xar_t15_go_method_name(xar_impl_member_name(d), kw)
    params = head(tail(tail(d)))
    rest = tail(tail(tail(d)))
    mod_ctx = xar_env_to_mod_ctx(env0)
    tpset = xar_eff_tpset(None, stbl)
    has_ret, raw_ret, _hc, _cs, reqs0, ens0, decs, body = xar_split_defun_parts_ev(rest, None)
    ret_ty_expr, has_rpred, rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
    pnames, ptypes, has_rest, param_reqs, _uniq, env1_raw = xar_go_bind_params(params, None, env0, stbl)
    env1 = xar_t15_go_bind_self_dicts(dnames, env1_raw)
    stbl_fn0 = xar_go_record_param_types(pnames, ptypes, stbl)
    stbl_fn = xar_t15_go_record_param_atys(pnames, params, stbl_fn0)
    reqs = xar_append_fast(param_reqs, reqs0)
    ens = (cons(rpred, ens0) if al_truthy(has_rpred) else ens0)
    inferred_mv = (0 if al_truthy(has_ret) else xar_go_body_values_arity(body))
    multi_ret = al_or(
        (xar_go_multi_ret_ty_p(ret_ty_expr) if al_truthy(has_ret) else None),
        lambda: al_bool((inferred_mv >= 2))
    )
    ret_ann = (xar_go_render_ret_type_tp(ret_ty_expr, kw, env1, stbl_fn, tpset) if al_truthy(has_ret) else (xar_go_any_tuple(inferred_mv, None) if (inferred_mv >= 2) else "any"))
    ret_mode = ("ret" if (al_equal(ret_ann, "any") or al_num_eq(al_len(ret_ann), 0)) else "ret-typed")
    stbl_body = (
        map_put(stbl_fn, "__go_cur_ret_ty", ret_ann)
        if (al_equal(ret_mode, "ret-typed") and (not al_truthy(multi_ret)))
        else map_put(stbl_fn, "__go_cur_ret_ty", None)
    )
    ret_sp = ("" if al_num_eq(al_len(ret_ann), 0) else (" " + ret_ann))
    dec_s = xar_go_render_contract_comments(decs, "decreases", env1, stbl_fn, None)
    req_s = xar_go_render_contract_asserts(reqs, "requires", env1, stbl_fn, None)
    pstr = xar_go_fmt_params(pnames, ptypes, has_rest, None)
    bstr = xar_go_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None)
    return ("func (" + recv + ") " + mname + "(" + pstr + ")" + ret_sp + " {\n" + dec_s + req_s + ("" if (ens is None) else xar_go_render_contract_comments(ens, "ensures", env1, stbl_fn, None)) + bstr + "}\n\n")

# Render all methods of a Go T15 witness struct in declaration order.
# local
def xar_t15_go_render_impl_methods(ds, recv: str, dnames, env, stbl, acc) -> str:
    if (not pairp(ds)):
        return bytes_concat(reverse(acc))
    else:
        return xar_t15_go_render_impl_methods(tail(ds), recv, dnames, env, stbl, cons(xar_t15_go_render_impl_method(head(ds), recv, dnames, env, stbl), acc))

# Render `// type Elem = int64` comments for an impl's associated type bindings in Go.
# local
def xar_t15_go_assoc_comments(as_, kw, env, stbl, tpset, acc) -> str:
    if (not pairp(as_)):
        return bytes_concat(reverse(acc))
    else:
        a = head(as_)
        anm = xar_go_pascal_ident(str(head(tail(a))), kw)
        aty = xar_go_render_type_tp(nth(2, a), kw, env, stbl, tpset)
        return xar_t15_go_assoc_comments(tail(as_), kw, env, stbl, tpset, cons(("// type " + anm + " = " + xar_sanitize_comment(aty, None) + "\n"), acc))

# Format dictionary fields inside a parameterized Go witness struct.
# local
def xar_t15_go_dict_fields(dnames, dtypes, acc) -> str:
    if (not pairp(dnames)):
        return bytes_concat(reverse(acc))
    else:
        return xar_t15_go_dict_fields(tail(dnames), tail(dtypes), cons(("\t" + head(dnames) + " " + head(dtypes) + "\n"), acc))

# Render a Wave-T15 impl in Go as a witness struct with methods and a compile-time interface check.
def xar_t15_go_render_impl(f, env, stbl) -> str:
    kw = xar_env_kw(env)
    trait = xar_t15_impl_trait(f)
    patterns = xar_t15_impl_types(f)
    tname = xar_go_trait_name_in(str(trait), env, stbl, kw)
    wname = xar_t15_go_witness_name(trait, patterns, kw, stbl)
    ivars = xar_t15_nat_impl_cons_vars(f)
    icons = xar_t15_nat_impl_cons_where(f)
    tf = xar_t15_nat_trait_form(trait, env, stbl)
    tvars0, tpset = xar_disambig_tparams(ivars, kw, True)
    stbl_ip = xar_stbl_with_tpset(stbl, tpset)
    extras = xar_t15_go_extra_proj_params(icons, env, stbl_ip, {}, {}, None)
    tvars = xar_append_fast(tvars0, extras)
    dnames, dtypes = xar_t15_go_dict_params(icons, kw, env, stbl_ip, tpset, 0, None, None)
    tdecl = xar_go_fmt_tparams_decl(tvars, None)
    tuse = xar_go_fmt_tparams_use(tvars)
    recv = ((wname + tuse) if (dnames is None) else ("__xar_self " + wname + tuse))
    sdef = (
        ("type " + wname + tdecl + " struct{}\n\n")
        if (dnames is None)
        else ("type " + wname + tdecl + " struct {\n" + xar_t15_go_dict_fields(dnames, dtypes, None) + "}\n\n")
    )
    acmt = xar_t15_go_assoc_comments(xar_t15_assocs(f), kw, env, stbl_ip, tpset, None)
    mcode = xar_t15_go_render_impl_methods(xar_impl_members(f), recv, dnames, env, stbl_ip, None)
    conf = (
        ""
        if ((tf is None) or (not (tvars is None)))
        else (
            lambda ptys:
                (
                    lambda atys:
                        (
                            lambda all:
                                ("var _ " + tname + "[" + string_join(all, ", ") + "] = " + wname + "{}\n\n")
                        )(xar_append_fast(ptys, atys))
                )(xar_map_list(
                        xar_t15_nat_trait_assoc_names(tf),
                        (lambda a: (
                            lambda b:
                                (
                                    "any"
                                    if (b is None)
                                    else xar_strip_blk_cmts(xar_go_render_type_tp(b, kw, env, stbl_ip, tpset))
                                )
                        )(xar_t15_nat_impl_assoc_binding(f, a)))
                    ))
        )(xar_strip_blk_cmts_list(xar_go_render_type_list(patterns, kw, env, stbl_ip, tpset, None), None))
    )
    return ("// Alien impl (" + tname + " " + xar_sanitize_comment(string_join(xar_map_list(patterns, xar_ty_expr_label), " "), None) + ")\n" + acmt + sdef + mcode + conf)

# Compute the concrete Go interface type `Trait[Tuple..., Assocs...]` for wrapping a witness argument.
# local
def xar_t15_go_iface_for_meta(meta, env, stbl) -> str:
    kw = xar_env_kw(env)
    trait = head(meta)
    patterns = head(tail(meta))
    tuple_2 = nth(2, meta)
    impl_types = nth(3, meta)
    tname = xar_go_trait_name_in(str(trait), env, stbl, kw)
    ttys = xar_strip_blk_cmts_list(xar_go_render_type_list(tuple_2, kw, env, stbl, None, None), None)
    tf = xar_t15_nat_trait_form(trait, env, stbl)
    assocs = xar_t15_nat_trait_assoc_names(tf)
    impl_f = (None if (assocs is None) else xar_t15_nat_find_impl_for(trait, patterns, env, stbl))
    bs = (
        xar_t15_nat_zip_subst(xar_t15_nat_impl_cons_vars(impl_f), impl_types, {})
        if ((not (impl_f is None)) and (not (impl_types is None)))
        else None
    )
    atys = xar_map_list(
        assocs,
        (lambda a: (
            lambda b:
                (
                    xar_t15_go_proj_type(cons(a, tuple_2), kw, env, stbl, None)
                    if (b is None)
                    else xar_strip_blk_cmts(xar_go_render_type_tp(xar_t15_nat_subst_ty(b, bs), kw, env, stbl, None))
                )
        )((None if (impl_f is None) else xar_t15_nat_impl_assoc_binding(impl_f, a))))
    )
    all = xar_append_fast(ttys, atys)
    if (all is None):
        return tname
    else:
        return (tname + "[" + string_join(all, ", ") + "]")

# Render a Go witness expression from a `__xar_t15_call` / `__xar_t15_generic` metadata tuple.
def xar_t15_go_witness_expr(meta, env, stbl, wrap_iface: bool) -> str:
    kw = xar_env_kw(env)
    trait = head(meta)
    patterns = head(tail(meta))
    impl_types = nth(3, meta)
    dict_2 = nth(4, meta)
    if (not (dict_2 is None)):
        return xar_go_env_lookup(str(dict_2), env, stbl)
    else:
        tf = xar_t15_nat_trait_form(trait, env, stbl)
        is_t15 = al_or(xar_t15_trait_p(tf), lambda: pairp(tail(patterns)))
        wname = (
            xar_t15_go_witness_name(trait, patterns, kw, stbl)
            if al_truthy(is_t15)
            else xar_t11_fresh(
                xar_go_fix_head(
                    (xar_go_trait_name_in(str(trait), env, stbl, kw) + xar_go_pascal_ident(xar_go_impl_ty_label(head(patterns), env, stbl), kw)),
                    kw
                ),
                stbl
            )
        )
        targs = (
            ""
            if (impl_types is None)
            else ("[" + string_join(
                xar_strip_blk_cmts_list(xar_go_render_type_list(impl_types, kw, env, stbl, None, None), None),
                ", "
            ) + "]")
        )
        wits = (nth(6, meta) if (xar_proper_list_len(meta) >= 7) else None)
        wstrs = (
            None
            if (wits is None)
            else xar_map_list(wits, (lambda w: xar_t15_go_witness_expr(w, env, stbl, None)))
        )
        lit = (wname + targs + "{" + string_join(wstrs, ", ") + "}")
        if al_truthy(wrap_iface):
            return (xar_t15_go_iface_for_meta(meta, env, stbl) + "(" + lit + ")")
        else:
            return lit

# Render a Go expression adapted to an expected Go type string (`struct{ Head ... }` for `cons`, `[]T{...}` for `list`/`vec`).
def xar_t15_go_render_typed_arg(arg, gty: str, env, stbl) -> str:
    gc = xar_strip_blk_cmts(gty)
    if (al_truthy(string_eq_at(gc, 0, "struct{ Head ")) and
        pairp(arg) and
        symbolp(head(arg)) and
        al_equal(str(head(arg)), "cons") and
        al_num_eq(xar_proper_list_len(tail(arg)), 2)):
        return (gc + "{Head: " + xar_go_render_expr(head(tail(arg)), env, stbl) + ", Tail: " + xar_go_render_expr(head(tail(tail(arg))), env, stbl) + "}")
    elif (al_truthy(string_eq_at(gc, 0, "[]")) and
        (not al_equal(gc, "[]any")) and
        pairp(arg) and
        symbolp(head(arg)) and
        (al_equal(str(head(arg)), "list") or
            al_equal(str(head(arg)), "vec") or
            al_equal(str(head(arg)), "__xa_vec_lit"))):
        vals = xar_go_render_expr_list(tail(arg), env, stbl, None)
        return xar_fmt_delim((gc + "{"), "}", vals, "\t", True, 96)
    else:
        return xar_go_render_expr(arg, env, stbl)

# Render a list of Go call arguments against optional expected Go type strings.
# local
def xar_t15_go_render_typed_args(args, gtys, env, stbl, acc):
    if (not pairp(args)):
        return reverse(acc)
    else:
        gt = (head(gtys) if pairp(gtys) else None)
        s = (
            xar_t15_go_render_typed_arg(head(args), gt, env, stbl)
            if (stringp(gt) and (al_len(gt) > 0))
            else xar_go_render_expr(head(args), env, stbl)
        )
        return xar_t15_go_render_typed_args(tail(args), (tail(gtys) if pairp(gtys) else None), env, stbl, cons(s, acc))

# Look up the declaring trait method's formal parameter types substituted with the call's `tuple`.
def xar_t15_nat_method_formal_tys(trait, tuple_2, method, env, stbl):
    tf = xar_t15_nat_trait_form(trait, env, stbl)
    mlow = string_downcase(str(method))
    decls = (
        None
        if (tf is None)
        else xar_filter(xar_trait_methods(tf), (lambda d: al_equal(string_downcase(str(head(d))), mlow)))
    )
    if (decls is None):
        return None
    else:
        _mr, params, _hr, _rt = xar_trait_method_parts(head(decls))
        bs = xar_t15_nat_zip_subst(xar_t15_trait_params(tf), tuple_2, {})
        return xar_map_list(
            params,
            (lambda p: (
                lambda _ps, has_ty, ty:
                    (xar_t15_nat_subst_ty(ty, bs) if al_truthy(has_ty) else None)
            )(*(xar_split_typed_item(p))))
        )

# Render a `(__xar_t15_call meta method arg...)` expression in Go via the resolved witness receiver.
def xar_t15_go_render_call(args, env, stbl) -> str:
    meta = head(args)
    method = head(tail(args))
    cargs = tail(tail(args))
    kw = xar_env_kw(env)
    trait = head(meta)
    patterns = head(tail(meta))
    tuple_2 = nth(2, meta)
    tf = xar_t15_nat_trait_form(trait, env, stbl)
    is_t15 = al_or(xar_t15_trait_p(tf), lambda: pairp(tail(patterns)))
    wexpr = xar_t15_go_witness_expr(meta, env, stbl, None)
    mname = (
        xar_t15_go_method_name(str(method), kw)
        if al_truthy(is_t15)
        else xar_go_sanitize_ident(str(method), kw)
    )
    ftys = xar_t15_nat_method_formal_tys(trait, tuple_2, method, env, stbl)
    gtys = xar_map_list(
        ftys,
        (lambda ty: ("" if (ty is None) else xar_go_render_type_tp(ty, kw, env, stbl, None)))
    )
    vals = xar_t15_go_render_typed_args(cargs, gtys, env, stbl, None)
    return (wexpr + "." + mname + "(" + string_join(vals, ", ") + ")")

# Build a type-variable substitution map for a `:where`-constrained callee from its witness `dinfos`.
# local
def xar_t15_nat_generic_subst(where_cs, dinfos, bs):
    if ((not pairp(where_cs)) or (not pairp(dinfos))):
        return bs
    else:
        c = head(where_cs)
        di = head(dinfos)
        tuple_2 = nth(2, di)
        return xar_t15_nat_generic_subst(tail(where_cs), tail(dinfos), xar_t15_nat_zip_subst(tail(c), tuple_2, bs))

# Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Go, injecting interface-typed witnesses first.
def xar_t15_go_render_generic(args, env, stbl) -> str:
    fn = head(args)
    dinfos = head(tail(args))
    oargs = tail(tail(args))
    kw = xar_env_kw(env)
    wexprs = xar_map_list(dinfos, (lambda di: xar_t15_go_witness_expr(di, env, stbl, True)))
    cm = xar_env_curmod(env)
    low = string_downcase(str(fn))
    ptys = (
        None
        if (stbl is None)
        else al_or(
            (None if (cm is None) else stbl.get(("__go_fn_ptys_" + cm + "/" + low))),
            lambda: stbl.get(("__go_fn_ptys_" + low))
        )
    )
    wcs = (
        None
        if (stbl is None)
        else al_or(
            (None if (cm is None) else stbl.get(("__go_fn_where_" + cm + "/" + low))),
            lambda: stbl.get(("__go_fn_where_" + low))
        )
    )
    bs = xar_t15_nat_generic_subst(xar_t15_nat_non_eq_where(wcs), dinfos, {})
    gtys = xar_map_list(
        ptys,
        (lambda ty: (
            ""
            if (ty is None)
            else xar_go_render_type_tp(xar_t15_nat_subst_ty(ty, bs), kw, env, stbl, None)
        ))
    )
    vals = xar_t15_go_render_typed_args(oargs, gtys, env, stbl, None)
    fn_str = xar_go_env_lookup(str(fn), env, stbl)
    return xar_fmt_delim((fn_str + "("), ")", xar_append_fast(wexprs, vals), "\t", True, 96)

# Record raw Alien parameter types in `stbl` so Go record `get` / `get-or` calls know their field types.
def xar_t15_go_record_param_atys(pnames, raw_params, stbl):
    if ((not pairp(pnames)) or (not pairp(raw_params)) or (stbl is None)):
        return stbl
    elif (symbolp(head(raw_params)) and al_equal(string_downcase(str(head(raw_params))), "&rest")):
        return xar_t15_go_record_param_atys(pnames, tail(raw_params), stbl)
    else:
        _ps, has_ty, ty, _hp, _pr = xar_split_typed_param(head(raw_params))
        nm = head(pnames)
        return xar_t15_go_record_param_atys(tail(pnames), tail(raw_params), (
            map_put(stbl, ("__go_aty_" + nm), ty)
            if (al_truthy(has_ty) and (not al_equal(nm, "_")))
            else stbl
        ))

# Infer the concrete Go type of a record `get` / `get-or` call when the receiver is a known record binding.
def xar_t15_go_record_op_ty(hn: str, args, env, stbl):
    if ((stbl is None) or (not pairp(args)) or (not pairp(tail(args))) or (not symbolp(head(args)))):
        return None
    else:
        vnm = xar_go_env_lookup(str(head(args)), env, stbl)
        aty = stbl.get(("__go_aty_" + vnm))
        info = (None if (aty is None) else xar_t15_record_info(aty, env, stbl))
        kw_sym = (None if (info is None) else xar_t15_nat_quoted_kw(head(tail(args))))
        fld = (None if (kw_sym is None) else xar_t15_record_field(info, kw_sym))
        if (fld is None):
            return None
        else:
            ft = xar_t15_record_field_type(fld)
            opt = xar_t15_record_optional_p(fld)
            is_get = xar_str_eq2(hn, "get", "map-get")
            def_nil = (
                al_bool((not al_truthy(is_get))) and
                (pairp(tail(tail(args))) and al_bool((head(tail(tail(args))) is None)))
            )
            res_ty = (
                [sym("?"), ft]
                if (al_truthy(opt) and
                    (al_truthy(is_get) or al_truthy(def_nil)) and
                    (not al_truthy(xar_ty_opt_p(ft))))
                else ft
            )
            gty = xar_strip_blk_cmts(xar_go_render_type_tp(res_ty, xar_env_kw(env), env, stbl, None))
            if (al_equal(gty, "any") or al_num_eq(al_len(gty), 0)):
                return None
            else:
                return gty

# Render a Go `get` / `map-get` / `get-or` / `map-get-or` call, supporting typed `map[K]V` reads and `alNarrow[T]` for records.
def xar_t15_go_render_map_read(hn: str, args, env, stbl) -> str:
    is_get = xar_str_eq2(hn, "get", "map-get")
    vals = xar_go_render_expr_list(args, env, stbl, None)
    lt = (
        stbl.get(("__go_ltype_" + xar_go_env_lookup(str(head(args)), env, stbl)))
        if (al_truthy(is_get) and pairp(args) and symbolp(head(args)) and (not (stbl is None)))
        else None
    )
    lt_c = (xar_strip_blk_cmts(lt) if stringp(lt) else "")
    if (al_truthy(string_eq_at(lt_c, 0, "map[")) and (not al_equal(lt_c, "map[any]any"))):
        return (head(vals) + "[" + head(tail(vals)) + "]")
    else:
        helper = ("alGet" if al_truthy(is_get) else "alMapGetOr")
        base = (helper + "(" + string_join(vals, ", ") + ")")
        gty = xar_t15_go_record_op_ty(hn, args, env, stbl)
        if (gty is None):
            return base
        else:
            return ("alNarrow[" + gty + "](" + base + ")")

# Narrow a Go tail return expression for typed pairs, typed maps, optional pointers (`*T`), slice heads, and map ops.
def xar_t15_go_render_ret_hook(expr, rty: str, env, stbl):
    rty_c = xar_strip_blk_cmts(rty)
    if (al_truthy(string_eq_at(rty_c, 0, "struct{ Head ")) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_equal(str(head(expr)), "cons") and
        al_num_eq(xar_proper_list_len(tail(expr)), 2)):
        return (rty_c + "{Head: " + xar_go_render_expr(head(tail(expr)), env, stbl) + ", Tail: " + xar_go_render_expr(head(tail(tail(expr))), env, stbl) + "}")
    elif (al_truthy(string_eq_at(rty_c, 0, "map[")) and
        (not al_equal(rty_c, "map[any]any")) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_equal(str(head(expr)), "map")):
        if (tail(expr) is None):
            return (rty_c + "{}")
        else:
            vals = xar_go_render_expr_list(tail(expr), env, stbl, None)
            pairs = xar_go_render_map_pairs(vals, None)
            return xar_fmt_delim((rty_c + "{"), "}", pairs, "\t", True, 96)
    elif (symbolp(expr) and (not (stbl is None))):
        vnm = xar_go_env_lookup(str(expr), env, stbl)
        lt = stbl.get(("__go_ltype_" + vnm))
        if (stringp(lt) and al_equal(lt, ("*" + rty_c))):
            return ("*" + vnm)
        else:
            return None
    elif (al_truthy(string_eq_at(rty_c, 0, "*")) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_equal(str(head(expr)), "car") and
        al_num_eq(xar_proper_list_len(tail(expr)), 1) and
        symbolp(head(tail(expr))) and
        (not (stbl is None)) and
        al_truthy((
            lambda lt:
                (string_eq_at(lt, 0, "[]") if stringp(lt) else None)
        )(stbl.get(("__go_ltype_" + xar_go_env_lookup(str(head(tail(expr))), env, stbl)))))):
        return ("alSliceHeadOpt(" + xar_go_render_expr(head(tail(expr)), env, stbl) + ")")
    elif ((al_len(rty_c) > 0) and
        (not al_equal(rty_c, "any")) and
        pairp(expr) and
        symbolp(head(expr)) and
        al_truthy((
            lambda hn:
                al_or(
                    xar_str_eq2(hn, "get", "map-get"),
                    lambda: al_or(
                        xar_str_eq2(hn, "get-or", "map-get-or"),
                        lambda: al_or(
                            xar_str_eq2(hn, "put", "map-put"),
                            lambda: al_or(
                                xar_str_eq2(hn, "del", "map-del"),
                                lambda: (
                                    (al_equal(hn, "at") or (al_equal(hn, "byte") or al_equal(hn, "char-code-at")))
                                    if al_truthy(string_eq_at(rty_c, 0, "*"))
                                    else None
                                )
                            )
                        )
                    )
                )
        )(str(head(expr))))):
        s = xar_go_render_expr(expr, env, stbl)
        if (al_truthy(string_eq_at(s, 0, "alNarrow[")) or
            al_truthy(string_eq_at(s, 0, "alTypedGetOr(")) or
            ((not al_truthy(string_eq_at(s, 0, "alGet("))) and
                (not al_truthy(string_eq_at(s, 0, "alMapGetOr("))) and
                (not al_truthy(string_eq_at(s, 0, "alPut("))) and
                (not al_truthy(string_eq_at(s, 0, "alDel("))) and
                (not al_truthy(string_eq_at(s, 0, "alAt("))))):
            return s
        else:
            return ("alNarrow[" + rty_c + "](" + s + ")")
    else:
        return None

# Infer the Go type string of a `let` RHS when it is a `__xar_t15_call` returning an optional type `(? T)`.
def xar_t15_go_let_inferred_ty(rhs, env, stbl):
    if (pairp(rhs) and
        symbolp(head(rhs)) and
        al_equal(str(head(rhs)), "__xar_t15_call") and
        pairp(tail(rhs)) and
        pairp(head(tail(rhs)))):
        rt = nth(5, head(tail(rhs)))
        if (rt is None):
            return None
        else:
            return xar_strip_blk_cmts(xar_go_render_type_tp(rt, xar_env_kw(env), env, stbl, None))
    else:
        return None

# Render `car`/`cdr` directly as `.Head`/`.Tail` on Go typed `struct{ Head A; Tail B }` pair variables.
def xar_t15_go_pair_field_access(hn: str, arg, env, stbl):
    if (symbolp(arg) and (not (stbl is None))):
        vnm = xar_go_env_lookup(str(arg), env, stbl)
        lt = stbl.get(("__go_ltype_" + vnm))
        if (stringp(lt) and al_truthy(string_eq_at(lt, 0, "struct{ Head "))):
            return (vnm + (".Head" if al_equal(hn, "car") else ".Tail"))
        else:
            return None
    else:
        return None

# Build a collision-free injective Erlang function name `<mangled-method>_<tuple-labels>` for a T15 impl method.
def xar_t15_erl_impl_fn_raw(method, patterns, kw, stbl) -> str:
    return xar_t11_fresh(
        (xar_erl_atom_ident(str(method), kw) + "_" + string_join(xar_map_list(patterns, xar_t15_nat_pattern_label), "_")),
        stbl
    )

# Format `% where Convert(A, B), Elem(C) = integer()` comments for Erlang generic functions.
def xar_t15_erl_where_comment(hdr, env, stbl) -> str:
    cs = xar_t15_where(hdr)
    if (cs is None):
        return ""
    else:
        return ("% where " + xar_sanitize_comment(
            string_join(xar_map_list(cs, (lambda c: xar_t15_erl_fmt_constraint(c, env, stbl, None))), ", "),
            None
        ) + "\n")

# Format one `:where` constraint for an Erlang `% where` or `% requires` comment.
# local
def xar_t15_erl_fmt_constraint(c, env, stbl, tpset) -> str:
    if (pairp(c) and al_eq(head(c), sym("=")) and pairp(tail(c)) and pairp(tail(tail(c)))):
        lhs = head(tail(c))
        rhs = nth(2, c)
        return ((
            (xar_pascal_ident(str(head(lhs)), {}) + "(" + string_join(xar_map_list(tail(lhs), (lambda x: xar_erl_render_type(x, env, stbl, tpset))), ", ") + ")")
            if pairp(lhs)
            else xar_erl_render_type(lhs, env, stbl, tpset)
        ) + " = " + xar_erl_render_type(rhs, env, stbl, tpset))
    else:
        return (xar_pascal_ident(str(head(c)), {}) + "(" + string_join(xar_map_list(tail(c), (lambda x: xar_erl_render_type(x, env, stbl, tpset))), ", ") + ")")

# Render a Wave-T15 trait in Erlang as `% trait Name(A, B)`, `% type Elem`, and `% -callback` comments.
def xar_t15_erl_render_trait(f, env, stbl, doc, annotate) -> str:
    traw, _tyvar = xar_trait_hdr(f)
    kw = xar_erl_env_kw(env)
    cm = xar_erl_env_curmod(env)
    tkey = xar_resolve_trait_key_raw(traw, cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env), stbl)
    tbase = al_map_get_or(stbl, ("__trait_pascal_" + tkey), xar_trait_key_base(tkey, stbl))
    tname = (
        (xar_erl_mod_atom(cm, kw) + "__" + tbase)
        if ((not (cm is None)) and (not al_truthy(xar_erl_is_single_mod_p(cm, stbl))))
        else tbase
    )
    tps = xar_map_list(xar_t15_trait_params(f), (lambda p: string_downcase(str(p))))
    as_ = xar_map_list(xar_t15_nat_trait_assoc_names(f), (lambda a: string_downcase(str(a))))
    tvs = xar_map_list(tps, xar_erl_tvar_name)
    tpset = xar_tparam_strs_to_set(xar_append_fast(tps, as_), {})
    stbl_tp = xar_stbl_with_tpset(stbl, tpset)
    ann = (xar_erl_annotate_line(f) if al_truthy(annotate) else "")
    acmt = bytes_concat(
        xar_map_list(
            xar_t15_nat_trait_assoc_names(f),
            (lambda a: ("% type " + xar_erl_tvar_name(string_downcase(str(a))) + "\n"))
        )
    )
    return (doc + ann + "% trait " + tname + "(" + string_join(tvs, ", ") + ")\n" + xar_erl_trait_supers_note(f, tname, stbl) + acmt + xar_erl_trait_callbacks(xar_trait_methods(f), env, stbl_tp, kw, tpset, None) + "\n")

# Rename every member of a T15 impl to `<mangled-method>_<tuple-labels>`, preserving impl generic vars for `-spec` formatting.
def xar_t15_erl_impl_renamed_members(f, kw, stbl):
    patterns = xar_t15_impl_types(f)
    ivars = xar_map_list(xar_t15_nat_impl_cons_vars(f), sym)
    return xar_map_list(
        xar_impl_members(f),
        (lambda d: (
            lambda nsym:
                (
                    lambda nhdr:
                        cons(head(d), cons(nhdr, tail(tail(d))))
                )((nsym if (ivars is None) else cons(nsym, ivars)))
        )(string_to_symbol(xar_t15_erl_impl_fn_raw(xar_impl_member_name(d), patterns, kw, stbl))))
    )

# Count non-equality `:where` constraints on a function header for Erlang witness parameter arity.
def xar_t15_erl_where_arity(hdr) -> int:
    return xar_proper_list_len(xar_t15_nat_non_eq_where(xar_t15_where(hdr)))

# Build typed `((__xar_w0 map) ...)` Erlang witness parameters for every non-equality `:where` constraint.
def xar_t15_erl_where_params(hdr):
    return xar_t15_erl_where_params_loop(xar_t15_nat_non_eq_where(xar_t15_where(hdr)), 0, None)

# Tail-recursive constructor for Erlang `__xar_wN` witness map parameter entries.
# local
def xar_t15_erl_where_params_loop(cs, i: int, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        return xar_t15_erl_where_params_loop(tail(cs), al_wrap((i + 1)), cons([string_to_symbol(("__xar_w" + str(i))), sym("map")], acc))

# Collect T15 impl member defs for `xar-erl-collect-funs-loop` without synthesizing ambiguous bare dispatchers.
def xar_t15_erl_collect_impl_funs(f, _tkey, _curmod, kw, stbl):
    return (xar_t15_erl_impl_renamed_members(f, kw, stbl), None)

# Render a Wave-T15 impl in Erlang with assoc/constraint comments and `<method>_<tuple>` functions.
def xar_t15_erl_render_impl(f, env, stbl, doc, annotate) -> str:
    cm = xar_erl_env_curmod(env)
    kw = xar_erl_env_kw(env)
    trait = xar_t15_impl_trait(f)
    patterns = xar_t15_impl_types(f)
    tkey = xar_resolve_trait_key_raw(str(trait), cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env), stbl)
    tmod = xar_trait_key_mod(tkey, stbl)
    tbase = al_map_get_or(stbl, ("__trait_pascal_" + tkey), xar_trait_key_base(tkey, stbl))
    tname = (
        (xar_erl_mod_atom(tmod, kw) + "__" + tbase)
        if ((not (tmod is None)) and (not al_truthy(xar_erl_is_single_mod_p(tmod, stbl))))
        else tbase
    )
    ann = (xar_erl_annotate_line(f) if al_truthy(annotate) else "")
    mems = xar_t15_erl_impl_renamed_members(f, kw, stbl)
    ivars = xar_t15_nat_impl_cons_vars(f)
    tpset = (None if (ivars is None) else xar_tparam_strs_to_set(ivars, {}))
    icons = xar_t15_nat_impl_cons_where(f)
    req_cmt = (
        ""
        if (icons is None)
        else ("% requires: " + xar_sanitize_comment(
            string_join(xar_map_list(icons, (lambda c: xar_t15_erl_fmt_constraint(c, env, stbl, tpset))), ", "),
            None
        ) + "\n")
    )
    acmt = bytes_concat(
        xar_map_list(
            xar_t15_assocs(f),
            (lambda a: ("% type " + xar_erl_tvar_name(string_downcase(str(head(tail(a))))) + " = " + xar_sanitize_comment(xar_erl_render_type(nth(2, a), env, stbl, tpset), None) + "\n"))
        )
    )
    return (doc + ann + "% Alien impl (" + tname + " " + xar_sanitize_comment(string_join(xar_map_list(patterns, xar_ty_expr_label), " "), None) + ") [" + string_downcase(xar_t15_witness_raw(trait, patterns)) + "]\n" + req_cmt + acmt + xar_erl_render_impl_defs(mems, env, stbl, annotate, None))

# Locate the impl record `(vec form mod al uq)` matching `(trait, patterns)` in `stbl`.
# local
def xar_t15_erl_find_impl_rec(recs, trait, want: str):
    if (not pairp(recs)):
        return None
    elif al_equal(string_downcase(xar_t15_witness_raw(trait, xar_t15_impl_types(xar_impl_rec_form(head(recs))))), want):
        return head(recs)
    else:
        return xar_t15_erl_find_impl_rec(tail(recs), trait, want)

# Format `method => fun impl_fn/arity` map entries for an Erlang runtime witness dictionary.
# local
def xar_t15_erl_witness_entries(ds, tkey: str, imod, patterns, is_t15: bool, kw, stbl, acc):
    if (not pairp(ds)):
        return reverse(acc)
    else:
        d = head(ds)
        mraw = xar_impl_member_name(d)
        matom = xar_erl_atom_ident(mraw, kw)
        arity = xar_erl_count_params_loop(head(tail(tail(d))), None, 0)
        fn_raw = (
            xar_t15_erl_impl_fn_raw(mraw, patterns, kw, stbl)
            if al_truthy(is_t15)
            else (xar_impl_base_raw_in(tkey, imod, head(patterns)) + "-" + string_downcase(mraw))
        )
        fn_name = xar_erl_flat_fn_name(fn_raw, imod, kw, stbl)
        return xar_t15_erl_witness_entries(tail(ds), tkey, imod, patterns, is_t15, kw, stbl, cons((matom + " => fun " + fn_name + "/" + str(arity)), acc))

# Render an Erlang runtime witness expression: scoped dict variable when forwarded, else `#{m => fun impl/N}`.
def xar_t15_erl_witness_expr(meta, env, stbl) -> str:
    kw = xar_erl_env_kw(env)
    cm = xar_erl_env_curmod(env)
    trait = head(meta)
    patterns = head(tail(meta))
    dict_2 = nth(4, meta)
    if (not (dict_2 is None)):
        lhit = xar_erl_env_rmap(env).get(str(dict_2))
        if (not (lhit is None)):
            return lhit
        else:
            return xar_erl_var_base(str(dict_2))
    else:
        tkey = xar_resolve_trait_key_raw(str(trait), cm, xar_erl_env_aliases(env), xar_erl_env_unqual(env), stbl)
        tf = xar_trait_form_of(tkey, stbl)
        is_t15 = al_or(xar_t15_trait_p(tf), lambda: pairp(tail(patterns)))
        want = string_downcase(xar_t15_witness_raw(trait, patterns))
        rec = xar_t15_erl_find_impl_rec(xar_trait_impl_recs(tkey, stbl), trait, want)
        impl_f = (None if (rec is None) else xar_impl_rec_form(rec))
        imod = (cm if (rec is None) else xar_impl_rec_mod(rec))
        entries = (
            xar_t15_erl_witness_entries(xar_impl_members(impl_f), tkey, imod, patterns, is_t15, kw, stbl, None)
            if (not (impl_f is None))
            else None
        )
        return ("#{" + string_join(entries, ", ") + "}")

# Render a `(__xar_t15_call meta method arg...)` call in Erlang via concrete impl or runtime witness map dispatch.
def xar_t15_erl_render_call(args, env, stbl, lvl):
    meta = head(args)
    method = head(tail(args))
    cargs = tail(tail(args))
    kw = xar_erl_env_kw(env)
    patterns = head(tail(meta))
    dict_2 = nth(4, meta)
    avals, u1 = xar_erl_expr_list(cargs, env, stbl, None)
    if (dict_2 is None):
        target = xar_erl_resolve_call_target(xar_t15_erl_impl_fn_raw(method, patterns, kw, stbl), env, stbl)
        return (xar_erl_fmt_delim((target + "("), ")", avals, lvl, 100), u1)
    else:
        lhit = xar_erl_env_rmap(env).get(str(dict_2))
        dvar = (lhit if (not (lhit is None)) else xar_erl_var_base(str(dict_2)))
        matom = xar_erl_atom_ident(str(method), kw)
        return (xar_erl_fmt_delim(("(maps:get(" + matom + ", " + dvar + "))("), ")", avals, lvl, 100), u1)

# Render a `(__xar_t15_generic fn dict-infos orig-args...)` call in Erlang, prepending runtime witness maps.
def xar_t15_erl_render_generic(args, env, stbl, lvl):
    fn = head(args)
    dinfos = head(tail(args))
    oargs = tail(tail(args))
    wvals = xar_map_list(dinfos, (lambda di: xar_t15_erl_witness_expr(di, env, stbl)))
    target = xar_erl_resolve_call_target(str(fn), env, stbl)
    avals, u1 = xar_erl_expr_list(oargs, env, stbl, None)
    return (xar_erl_fmt_delim((target + "("), ")", xar_append_fast(wvals, avals), lvl, 100), u1)

# Validate that every field value type of an Alien record is `erlc`-safe inside a real Erlang `-type` attribute.
def xar_t15_erl_record_safe_p(ty, env, stbl, tpset, safe_set) -> bool:
    info = xar_t15_record_info(ty, env, stbl)
    if (info is None):
        return None
    else:
        return xar_all_p(
            head(info),
            (lambda f: xar_erl_type_safe_p(xar_t15_record_field_type(f), env, stbl, tpset, safe_set))
        )

# Check whether a generic type parameter appears inside any field value type of an Alien record type.
def xar_t15_erl_record_tvar_used_p(tp, ty) -> bool:
    info = xar_t15_record_info(ty, None, None)
    if (info is None):
        return None
    else:
        return xar_t15_erl_any_field_uses_p(tp, head(info))

# Tail-recursive check over record fields for type variable usage.
# local
def xar_t15_erl_any_field_uses_p(tp, fs) -> bool:
    if (not pairp(fs)):
        return None
    elif al_truthy(xar_erl_tvar_used_p(tp, xar_t15_record_field_type(head(fs)))):
        return True
    else:
        return xar_t15_erl_any_field_uses_p(tp, tail(fs))

# Render a Wave-T15 trait in C++20 as a primary class template declaration `template <typename ...> struct Trait;`.
def xar_t15_cpp_render_trait(f, env, stbl) -> str:
    traw, _tyvar = xar_trait_hdr(f)
    kw = xar_env_kw(env)
    cname = xar_cpp_trait_name_in(traw, env, stbl, kw)
    tps = xar_map_list(xar_t15_trait_params(f), (lambda p: string_downcase(str(p))))
    as_ = xar_t15_nat_trait_assoc_names(f)
    tvars, _tpset = xar_cpp_disambig_tparams(tps, kw, env, stbl, [cname])
    acmt = (
        ""
        if (as_ is None)
        else (" (associated types: " + string_join(xar_map_list(as_, (lambda a: xar_cpp_pascal_ident(str(a), kw))), ", ") + ")")
    )
    return ("// Alien trait " + cname + xar_cpp_fmt_tparams_use(tvars) + acmt + "\n" + xar_cpp_fmt_tparams_decl(tvars, None) + "struct " + cname + ";\n\n")

# Build C++20 `requires` terms for a single T15 trait constraint `(Trait arg1 ... argN)` using `std::declval`.
# local
def xar_t15_cpp_t15_constraint_req(c, tf, kw, env, stbl, tpset) -> str:
    tname = xar_cpp_trait_name_in(str(head(c)), env, stbl, kw)
    cargs = tail(c)
    rargs = xar_strip_blk_cmts_list(xar_cpp_render_type_list(cargs, kw, env, stbl, tpset, None), None)
    spec = (tname + "<" + string_join(rargs, ", ") + ">")
    tps = (None if (tf is None) else xar_t15_trait_params(tf))
    as_ = xar_t15_nat_trait_assoc_names(tf)
    bs0 = xar_t15_nat_zip_subst(tps, cargs, {})
    bs = xar_t15_cpp_add_assoc_subst(as_, cargs, bs0)
    areqs = xar_map_list(as_, (lambda a: ("typename " + spec + "::" + xar_cpp_pascal_ident(str(a), kw) + ";")))
    mreqs = (
        None
        if (tf is None)
        else xar_map_list(
            xar_trait_methods(tf),
            (lambda m: xar_t15_cpp_method_req(spec, m, bs, kw, env, stbl, tpset))
        )
    )
    all = xar_append_fast(areqs, mreqs)
    if (all is None):
        return ("requires { sizeof(" + spec + ") > 0; }")
    else:
        return ("requires { " + string_join(all, " ") + " }")

# Map bare assoc names `elem` -> `(Elem cargs...)` so trait method signatures inside `requires` resolve cleanly.
# local
def xar_t15_cpp_add_assoc_subst(as_, cargs, bs):
    if (not pairp(as_)):
        return bs
    else:
        return xar_t15_cpp_add_assoc_subst(tail(as_), cargs, map_put(bs, string_downcase(str(head(as_))), cons(head(as_), cargs)))

# Format one static method call check `Spec::m(std::declval<T1>(), ...);` for a C++20 `requires` expression.
# local
def xar_t15_cpp_method_req(spec: str, m, bs, kw, env, stbl, tpset) -> str:
    mraw, params, _hr, _rt = xar_trait_method_parts(m)
    mnm = xar_cpp_sanitize_ident(mraw, kw)
    dargs = xar_map_list(
        params,
        (lambda p: (
            lambda _ps, has_ty, ty:
                (
                    lambda ct:
                        ("std::declval<" + ct + ">()")
                )((
                        xar_strip_blk_cmts(xar_cpp_render_type_tp(xar_t15_nat_subst_ty(ty, bs), kw, env, stbl, tpset))
                        if al_truthy(has_ty)
                        else "AlVal"
                    ))
        )(*(xar_split_typed_item(p))))
    )
    return (spec + "::" + mnm + "(" + string_join(dargs, ", ") + ");")

# Render one `:where` constraint (equality or trait) into a C++20 boolean requirement term.
# local
def xar_t15_cpp_where_term(c, kw, env, stbl, tpset) -> str:
    if (pairp(c) and al_eq(head(c), sym("=")) and pairp(tail(c)) and pairp(tail(tail(c)))):
        return ("std::same_as<" + xar_strip_blk_cmts(xar_cpp_render_type_tp(head(tail(c)), kw, env, stbl, tpset)) + ", " + xar_strip_blk_cmts(xar_cpp_render_type_tp(nth(2, c), kw, env, stbl, tpset)) + ">")
    elif pairp(c):
        tf = xar_t15_nat_trait_form(head(c), env, stbl)
        if (al_truthy(xar_t15_trait_p(tf)) or pairp(tail(tail(c)))):
            return xar_t15_cpp_t15_constraint_req(c, tf, kw, env, stbl, tpset)
        else:
            return (xar_cpp_trait_name_in(str(head(c)), env, stbl, kw) + "<" + xar_strip_blk_cmts(xar_cpp_render_type_tp(head(tail(c)), kw, env, stbl, tpset)) + ">")
    else:
        return "true"

# Format a C++20 template header with `:where` and shorthand constraints, identical for both prototype and definition.
def xar_t15_cpp_tparams_decl(hdr, tvars, bounds, env, stbl, kw, tpset) -> str:
    cs = xar_t15_where(hdr)
    bterms = (
        xar_cpp_requires_terms(tvars, bounds, env, stbl, kw, None)
        if al_truthy(xar_any_bounds_p(bounds))
        else None
    )
    wterms = xar_map_list(cs, (lambda c: xar_t15_cpp_where_term(c, kw, env, stbl, tpset)))
    all_terms = xar_append_fast(bterms, wterms)
    tdecl = xar_cpp_fmt_tparams_decl(tvars, None)
    if (all_terms is None):
        return tdecl
    else:
        return (tdecl + "requires (" + string_join(all_terms, " && ") + ")\n")

# Compute shared C++20 specialization header pieces for a T15 impl declaration and its out-of-line method definitions.
# local
def xar_t15_cpp_impl_parts(f, env, stbl):
    kw = xar_env_kw(env)
    cm = (None if (env is None) else xar_env_curmod(env))
    trait = xar_t15_impl_trait(f)
    patterns = xar_t15_impl_types(f)
    tkey = xar_resolve_trait_key_env(str(trait), env, stbl)
    tmod = xar_trait_key_mod(tkey, stbl)
    ns_wrap = (xar_cpp_fmt_mod_path(tmod, kw) if ((cm is None) and (not (tmod is None))) else None)
    tname = (
        xar_pascal_ident(
            al_map_get_or(stbl, ("__trait_pascal_" + tkey), xar_trait_key_base(tkey, stbl)),
            kw
        )
        if (not (ns_wrap is None))
        else xar_cpp_trait_name_in(str(trait), env, stbl, kw)
    )
    ivars = xar_t15_nat_impl_cons_vars(f)
    icons = xar_t15_nat_impl_cons_where(f)
    tvars, tpset = xar_cpp_disambig_tparams(ivars, kw, env, stbl, [tname])
    stbl_ip = xar_stbl_with_tpset(stbl, tpset)
    rterms = (
        None
        if (icons is None)
        else xar_map_list(icons, (lambda c: xar_t15_cpp_where_term(c, kw, env, stbl_ip, tpset)))
    )
    tpl_hdr = ("template <>\n" if (tvars is None) else (xar_cpp_fmt_tparams_decl(tvars, None) if (rterms is None) else (xar_cpp_fmt_tparams_decl(tvars, None) + "requires (" + string_join(rterms, " && ") + ")\n")))
    ptys = xar_strip_blk_cmts_list(xar_cpp_render_type_list(patterns, kw, env, stbl_ip, tpset, None), None)
    spec_ty = (tname + "<" + string_join(ptys, ", ") + ">")
    return (tpl_hdr, spec_ty, tvars, tpset, stbl_ip, ns_wrap)

# Format one `[[nodiscard]] static Ret method(Params...);` prototype inside a C++20 T15 specialization struct.
# local
def xar_t15_cpp_impl_member_proto(d, env, stbl, tpset) -> str:
    kw = xar_env_kw(env)
    mnm = xar_cpp_sanitize_ident(xar_impl_member_name(d), kw)
    params = head(tail(tail(d)))
    rest = tail(tail(tail(d)))
    mod_ctx = xar_env_to_mod_ctx(env)
    has_ret, raw_ret, _hc, _cs, _rq, _en, _dc, body = xar_split_defun_parts_ev(rest, None)
    ret_ty_expr, _hrp, _rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
    pnames, ptypes, has_rest, _pr, _up, env1 = xar_cpp_bind_params(params, None, env, stbl)
    inferred_mv = (0 if al_truthy(has_ret) else xar_cpp_body_values_arity(body))
    ret_ann = (xar_cpp_render_ret_type_tp(ret_ty_expr, kw, env1, stbl, tpset) if al_truthy(has_ret) else (xar_cpp_tuple_alval_loop(inferred_mv, None) if (inferred_mv >= 2) else "AlVal"))
    pstr = xar_cpp_fmt_params(pnames, ptypes, has_rest, None)
    return ("  [[nodiscard]] static " + ret_ann + " " + mnm + "(" + pstr + ");\n")

# Emit the C++20 specialization struct declaration (with `using Assoc = ...;` and static method prototypes) before `fn-fwds`.
def xar_t15_cpp_impl_decl(f, env, stbl) -> str:
    kw = xar_env_kw(env)
    tpl_hdr, spec_ty, _tvars, tpset, stbl_ip, ns_wrap = xar_t15_cpp_impl_parts(f, env, stbl)
    usings = bytes_concat(
        xar_map_list(
            xar_t15_assocs(f),
            (lambda a: ("  using " + xar_cpp_pascal_ident(str(head(tail(a))), kw) + " = " + xar_cpp_render_type_tp(nth(2, a), kw, env, stbl_ip, tpset) + ";\n"))
        )
    )
    protos = bytes_concat(xar_map_list(xar_impl_members(f), (lambda d: xar_t15_cpp_impl_member_proto(d, env, stbl_ip, tpset))))
    blk = (tpl_hdr + "struct " + spec_ty + " {\n" + usings + protos + "};\n\n")
    if (ns_wrap is None):
        return blk
    else:
        return ("namespace " + ns_wrap + " {\n\n" + blk + "}  // namespace " + ns_wrap + "\n\n")

# Emit C++20 T15 specialization struct declarations for every T15 impl in a scope before function forward decls.
def xar_t15_cpp_collect_impl_decls(forms, env, stbl, acc) -> str:
    if (not pairp(forms)):
        return bytes_concat(reverse(acc))
    else:
        f = head(forms)
        return xar_t15_cpp_collect_impl_decls(tail(forms), env, stbl, (
            cons(xar_t15_cpp_impl_decl(f, env, stbl), acc)
            if (al_truthy(xar_impl_form_p(f)) and al_truthy(xar_t15_impl_p(f, env, stbl)))
            else acc
        ))

# Render one out-of-line static member definition `Spec::method(...) { ... }` for a C++20 T15 impl.
# local
def xar_t15_cpp_impl_member_def(d, tpl_hdr: str, spec_ty: str, is_param: bool, env0, stbl, tpset) -> str:
    kw = xar_env_kw(env0)
    mnm = xar_cpp_sanitize_ident(xar_impl_member_name(d), kw)
    params = head(tail(tail(d)))
    rest = tail(tail(tail(d)))
    mod_ctx = xar_env_to_mod_ctx(env0)
    has_ret, raw_ret, _hc, _cs, reqs0, ens0, decs, body = xar_split_defun_parts_ev(rest, None)
    ret_ty_expr, has_rpred, rpred = (
    xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx)
    if al_truthy(has_ret)
    else (None, None, None)
)
    pnames, ptypes, has_rest, param_reqs, _uniq, env1 = xar_cpp_bind_params(params, None, env0, stbl)
    reqs = xar_append_fast(param_reqs, reqs0)
    ens = (cons(rpred, ens0) if al_truthy(has_rpred) else ens0)
    want_ps = (None if (params is None) else xar_cpp_param_raw_set(params, None, {}))
    muts0, used0 = xar_cpp_collect_muts_and_used(body, want_ps, {}, {})
    muts = (None if al_num_eq(al_len(map_keys(muts0)), 0) else muts0)
    stbl_in = map_put(map_put(xar_cpp_stbl_in_fn(stbl), "__cpp_muts", muts), "__cpp_cur_ret_ty", None)
    stbl_fn0 = xar_cpp_record_param_types(pnames, ptypes, stbl_in)
    stbl_fn = xar_cpp_record_param_lists(pnames, params, None, env1, stbl_fn0)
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
    pstr = xar_cpp_fmt_params_def(pnames, ptypes, params, has_rest, used_syms, None)
    bstr = xar_cpp_render_stmts(body, ret_mode, 1, env1, stbl_body, multi_ret, None)
    hdr_pfx = (tpl_hdr if al_truthy(is_param) else "")
    return (hdr_pfx + "[[nodiscard]] inline " + ret_ann + " " + spec_ty + "::" + mnm + "(" + pstr + ") {\n" + dec_s + req_s + ("" if (ens is None) else xar_cpp_render_contract_comments(ens, "ensures", env1, stbl_fn, None)) + bstr + "}\n\n")

# Render the Pass-2 out-of-line static method definitions for a C++20 Wave-T15 impl specialization.
def xar_t15_cpp_render_impl(f, env, stbl) -> str:
    tpl_hdr, spec_ty, tvars, tpset, stbl_ip, ns_wrap = xar_t15_cpp_impl_parts(f, env, stbl)
    is_param = al_bool((not (tvars is None)))
    defs = bytes_concat(
        xar_map_list(
            xar_impl_members(f),
            (lambda d: xar_t15_cpp_impl_member_def(d, tpl_hdr, spec_ty, is_param, env, stbl_ip, tpset))
        )
    )
    if (ns_wrap is None):
        return defs
    else:
        return ("namespace " + ns_wrap + " {\n\n" + defs + "}  // namespace " + ns_wrap + "\n\n")

# Render a C++20 call argument list against expected raw Alien types when known.
# local
def xar_t15_cpp_render_typed_args(args, ftys, env, stbl, acc):
    if (not pairp(args)):
        return reverse(acc)
    else:
        ft = (head(ftys) if pairp(ftys) else None)
        rty = (None if (ft is None) else xar_cpp_render_type(ft, xar_env_kw(env), env, stbl))
        s = (
            xar_cpp_render_typed_expr(head(args), rty, env, stbl)
            if (stringp(rty) and (al_len(rty) > 0))
            else xar_cpp_render_expr(head(args), env, stbl)
        )
        return xar_t15_cpp_render_typed_args(tail(args), (tail(ftys) if pairp(ftys) else None), env, stbl, cons(s, acc))

# Render a `(__xar_t15_call meta method arg...)` call in C++20 as `Trait<T1, ...>::method(args...)`.
def xar_t15_cpp_render_call(args, env, stbl) -> str:
    meta = head(args)
    method = head(tail(args))
    cargs = tail(tail(args))
    kw = xar_env_kw(env)
    trait = head(meta)
    tuple_2 = nth(2, meta)
    tname = xar_cpp_trait_name_in(str(trait), env, stbl, kw)
    ttys = xar_strip_blk_cmts_list(xar_cpp_render_type_list(tuple_2, kw, env, stbl, None, None), None)
    raw = xar_key_base(str(method))
    mname = xar_cpp_sanitize_ident(raw, kw)
    ftys = xar_t15_nat_method_formal_tys(trait, tuple_2, raw, env, stbl)
    vals = xar_t15_cpp_render_typed_args(cargs, ftys, env, stbl, None)
    return (tname + "<" + string_join(ttys, ", ") + ">::" + mname + "(" + string_join(vals, ", ") + ")")

# Match a declared return type AST against a rendered C++20 type string to bind template type variables.
# local
def xar_t15_cpp_match_ret_ty(pat, actual: str, vset, bs):
    ac = xar_strip_blk_cmts(actual)
    if (symbolp(pat) and (string_downcase(str(pat)) in vset)):
        return map_put(bs, string_downcase(str(pat)), ac)
    elif (pairp(pat) and symbolp(head(pat))):
        hn = string_downcase(str(head(pat)))
        lb = string_find(ac, "<", 0)
        if ((lb > 0) and al_num_eq(al_at(ac, al_wrap((al_len(ac) - 1))), 62)):
            return xar_t15_cpp_match_ret_list(tail(pat), xar_cpp_split_targs(al_sub(ac, lb, al_len(ac))), vset, bs)
        else:
            return bs
    else:
        return bs

# Pairwise match of return-type AST arguments against split C++20 template argument strings.
# local
def xar_t15_cpp_match_ret_list(ps, as_, vset, bs):
    if (pairp(ps) and pairp(as_)):
        return xar_t15_cpp_match_ret_list(tail(ps), tail(as_), vset, xar_t15_cpp_match_ret_ty(head(ps), head(as_), vset, bs))
    else:
        return bs

# Deduce explicit `<T1, T2>` template arguments for a C++20 call to a `:where` generic with return-only type params.
def xar_t15_cpp_generic_targs(hn: str, rty_res: str, env, stbl):
    if ((stbl is None) or (not stringp(rty_res)) or al_num_eq(al_len(rty_res), 0)):
        return None
    else:
        rmap = stbl.get("__cpp_fn_t15_ret")
        cm = (None if (env is None) else xar_env_curmod(env))
        low = string_downcase(hn)
        entry = (
            None
            if (rmap is None)
            else al_or((None if (cm is None) else rmap.get((cm + "/" + low))), lambda: rmap.get(low))
        )
        if (entry is None):
            return None
        else:
            vtps = al_at(entry, 0)
            ret_ast = al_at(entry, 1)
            vset = xar_tparam_strs_to_set(vtps, {})
            bs = xar_t15_cpp_match_ret_ty(ret_ast, rty_res, vset, {})
            resolved = xar_map_list(vtps, (lambda v: bs.get(v)))
            if al_truthy(xar_all_p(resolved, (lambda x: (stringp(x) and al_bool((al_len(x) > 0)))))):
                return ("<" + string_join(resolved, ", ") + ">")
            else:
                return None

# ---- Shared Swift/Kotlin Wave-T15 Helpers ----
# Locate the last `.` byte in a qualified target type name, or `-1` when unqualified.
# local
def xar_t15_sk_last_dot(s: str, i: int, n: int, best: int) -> int:
    if (i >= n):
        return best
    else:
        return xar_t15_sk_last_dot(s, al_wrap((i + 1)), n, (i if al_num_eq(al_at(s, i), 46) else best))

# Split a possibly module-qualified target type name into `(values "Mod." "Bare")` or `(values "" "Bare")`.
# local
def xar_t15_sk_split_qual(s: str):
    n = al_len(s)
    d = xar_t15_sk_last_dot(s, 0, n, -1)
    if (d < 0):
        return ("", s)
    else:
        return (al_sub(s, 0, al_wrap((d + 1))), al_sub(s, al_wrap((d + 1)), n))

# Join leading witness parameter declarations with an optional rendered user parameter string.
def xar_t15_sk_join_params(wparams, ustr: str) -> str:
    if (wparams is None):
        return ustr
    elif al_num_eq(al_len(ustr), 0):
        return string_join(wparams, ", ")
    else:
        return (string_join(wparams, ", ") + ", " + ustr)

# Trim one trailing blank line from a rendered method block inside a witness `enum`/`struct`/`object`/`class`.
# local
def xar_t15_sk_trim_trail_nl(s: str) -> str:
    n = al_len(s)
    if ((n >= 2) and
        al_num_eq(al_at(s, al_wrap((n - 1))), 10) and
        al_num_eq(al_at(s, al_wrap((n - 2))), 10)):
        return al_sub(s, 0, al_wrap((n - 1)))
    else:
        return s

# Count non-equality trait constraints in a `:where` tail to size witness names cleanly.
# local
def xar_t15_sk_count_where_traits(cs, acc: int) -> int:
    if (not pairp(cs)):
        return acc
    elif al_eq(caar(cs), sym("=")):
        return xar_t15_sk_count_where_traits(tail(cs), acc)
    else:
        return xar_t15_sk_count_where_traits(tail(cs), al_wrap((acc + 1)))

# Collect lowercased raw parameter names of a function so witness value params never shadow them.
# local
def xar_t15_sk_raw_param_set(params, acc) -> dict[Any, Any]:
    if (not pairp(params)):
        return acc
    elif (symbolp(head(params)) and al_equal(string_downcase(str(head(params))), "&rest")):
        return xar_t15_sk_raw_param_set(tail(params), acc)
    else:
        psym, _ht, _ty, _hp, _pr = xar_split_typed_param(head(params))
        return xar_t15_sk_raw_param_set(tail(params), (map_put(acc, string_downcase(str(psym)), True) if symbolp(psym) else acc))

# Pick the first numbered candidate `<base><k>` absent from `taken`.
# local
def xar_t15_sk_fresh_num(base: str, k: int, taken) -> str:
    cand = (base + str(k))
    if (cand in taken):
        return xar_t15_sk_fresh_num(base, al_wrap((k + 1)), taken)
    else:
        return cand

# Allocate a fresh witness type or value identifier (`base` when sole constraint, else `<base><wi>`).
# local
def xar_t15_sk_fresh_w(base: str, wi: int, nw: int, taken) -> str:
    if (al_num_eq(nw, 1) and (not (base in taken))):
        return base
    else:
        return xar_t15_sk_fresh_num(base, wi, taken)

# Compare two raw Alien type ASTs structurally with case-insensitive symbol matching.
# local
def xar_t15_sk_ty_eq_p(a, b) -> bool:
    if (symbolp(a) and symbolp(b)):
        return al_equal(string_downcase(str(a)), string_downcase(str(b)))
    elif (pairp(a) and pairp(b)):
        return (
            xar_t15_sk_ty_eq_p(tail(a), tail(b))
            if al_truthy(xar_t15_sk_ty_eq_p(head(a), head(b)))
            else None
        )
    else:
        return al_equal(a, b)

# Collect `(= proj target)` equality pairs from a `:where` constraint list.
# local
def xar_t15_sk_collect_eqs(cs, acc):
    if (not pairp(cs)):
        return reverse(acc)
    elif (pairp(head(cs)) and
        al_eq(caar(cs), sym("=")) and
        pairp(cdar(cs)) and
        pairp(tail(tail(head(cs))))):
        return xar_t15_sk_collect_eqs(tail(cs), cons(cons(head(tail(head(cs))), nth(2, head(cs))), acc))
    else:
        return xar_t15_sk_collect_eqs(tail(cs), acc)

# Look up an equality constraint binding for projection AST `ty`, or return `nil`.
# local
def xar_t15_sk_find_eq(ty, eqs):
    if (not pairp(eqs)):
        return None
    elif al_truthy(xar_t15_sk_ty_eq_p(ty, caar(eqs))):
        return cdar(eqs)
    else:
        return xar_t15_sk_find_eq(ty, tail(eqs))

# Merge an enclosing `stbl` type-parameter map with a declaration's own map (inner wins).
def xar_t15_sk_merge_tpset(outer, inner):
    if (outer is None):
        return inner
    elif (inner is None):
        return outer
    else:
        return xar_merge_map(outer, inner)

# Record a `let`/`let*` binding's declared or inferred raw Alien type in `stbl["__cur_var_tys"]`.
def xar_t15_sk_bind_var_ty(stbl, sym_2, has_ty, ty, rhs):
    if ((stbl is None) or (not symbolp(sym_2)) or al_equal(str(sym_2), "_")):
        return stbl
    else:
        ity = (ty if al_truthy(has_ty) else xar_t15_infer(rhs, stbl))
        vt = al_map_get_or(stbl, "__cur_var_tys", {})
        return map_put(stbl, "__cur_var_tys", map_put(vt, string_downcase(str(sym_2)), ity))

# Resolve the canonical record field entry for `(get m ':k)` / `(get-or m ':k d)`, expanding aliases.
def xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl):
    if (not (pairp(k_expr) and
        al_eq(head(k_expr), sym("quote")) and
        pairp(tail(k_expr)) and
        symbolp(head(tail(k_expr))) and
        al_truthy(string_eq_at(str(head(tail(k_expr))), 0, ":")))):
        return None
    else:
        mty0 = xar_t15_infer(m_expr, stbl)
        mty = (xar_expand_ty_alias(mty0, env, stbl, 8) if (al_truthy(stbl) and symbolp(mty0)) else mty0)
        rinfo = (None if (mty is None) else xar_t15_record_info(mty, env, stbl))
        if (rinfo is None):
            return None
        else:
            return xar_t15_record_field(rinfo, head(tail(k_expr)))

# Format a single-line comment describing a T15 trait's `:super` constraints, or `""` when none exist.
# local
def xar_t15_sk_supers_cmt(supers, pad: str) -> str:
    if (supers is None):
        return ""
    else:
        items = xar_map_list(
            supers,
            (lambda s: (str(head(s)) + "(" + string_join(xar_map_list(tail(s), (lambda x: str(x))), ", ") + ")"))
        )
        return (pad + "// supertraits: " + xar_sanitize_comment(string_join(items, ", "), None) + "\n")

# Find an impl's `(:type Name T)` entry matching lowercased associated type name `alow`.
# local
def xar_t15_sk_find_assoc_entry(alow: str, entries):
    if (not pairp(entries)):
        return None
    elif al_equal(string_downcase(str(head(tail(head(entries))))), alow):
        return head(entries)
    else:
        return xar_t15_sk_find_assoc_entry(alow, tail(entries))

# Order an impl's associated type bindings to match its trait's declaration order.
# local
def xar_t15_sk_ordered_assocs(tf, impl_assocs):
    decls = (None if (tf is None) else xar_t15_assocs(tf))
    if (decls is None):
        return impl_assocs
    else:
        return xar_t15_sk_order_assocs_loop(decls, impl_assocs, None)

# Tail-recursive alignment loop for `xar-t15-sk-ordered-assocs`.
# local
def xar_t15_sk_order_assocs_loop(decls, impl_assocs, acc):
    if (not pairp(decls)):
        return reverse(acc)
    else:
        hit = xar_t15_sk_find_assoc_entry(string_downcase(str(head(tail(head(decls))))), impl_assocs)
        return xar_t15_sk_order_assocs_loop(tail(decls), impl_assocs, (acc if (hit is None) else cons(hit, acc)))

# Seed a set map from a list of string keys.
# local
def xar_t15_sk_str_set(xs, acc) -> dict[Any, Any]:
    if (not pairp(xs)):
        return acc
    else:
        return xar_t15_sk_str_set(tail(xs), map_put(acc, head(xs), True))

# Extract a module qualifier prefix from a method symbol like `m/convert` when the trait name lacked one.
# local
def xar_t15_sk_method_mod_pfx(method, lang: str, env, kw) -> str:
    if (not symbolp(method)):
        return ""
    else:
        ms = str(method)
        sl = xar_last_slash_loop(ms, 0, al_len(ms), -1)
        if (sl <= 0):
            return ""
        else:
            mlow = string_downcase(al_sub(ms, 0, sl))
            cm = xar_env_curmod(env)
            if ((not (cm is None)) and al_equal(cm, mlow)):
                return ""
            else:
                return ((xar_sw_mod_ns(mlow, kw) if al_equal(lang, "swift") else xar_kt_mod_ns(mlow, kw)) + ".")

# Extract the base symbol name from a raw `impl` constraint entry (`a` or `(a Show ...)`).
# local
def xar_t15_sk_cons_sym(c):
    if pairp(c):
        return head(c)
    else:
        return c

# Format a `// requires: ...` note for parameterized impl shorthand bounds, or `""` when unconstrained.
# local
def xar_t15_sk_requires_cmt(cons_list, tpset, pad: str) -> str:
    parts = xar_t15_sk_req_parts(cons_list, tpset, None)
    if (parts is None):
        return ""
    else:
        return (pad + "// requires: " + xar_sanitize_comment(string_join(parts, ", "), None) + "\n")

# Collect `A: Show` constraint strings from a parameterized impl's constraint list.
# local
def xar_t15_sk_req_parts(cs, tpset, acc):
    if (not pairp(cs)):
        return reverse(acc)
    else:
        c = head(cs)
        if (pairp(c) and pairp(tail(c))):
            tv = al_map_get_or(tpset, string_downcase(str(head(c))), str(head(c)))
            bs = string_join(xar_map_list(tail(c), (lambda b: str(b))), " & ")
            return xar_t15_sk_req_parts(tail(cs), tpset, cons((tv + ": " + bs), acc))
        else:
            return xar_t15_sk_req_parts(tail(cs), tpset, acc)

# ---- Swift Wave-T15 Support ----
# Render a typed Swift record field read (`(c[":host"] as! String)` or `(c[":timeout"] as? Int64)`), or `nil`.
def xar_t15_sw_record_get(m_expr, k_expr, env, stbl):
    fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl)
    if (fld is None):
        return None
    else:
        opt = xar_t15_record_optional_p(fld)
        fty = xar_t15_record_field_type(fld)
        is_opt_ty = xar_ty_opt_p(fty)
        bty = (head(tail(fty)) if al_truthy(is_opt_ty) else fty)
        rty = xar_strip_blk_cmts(xar_sw_render_type_tp(bty, xar_env_kw(env), env, stbl, None))
        recv = xar_sw_wrap_recv(xar_sw_render_expr(m_expr, env, stbl))
        ks = xar_sw_render_expr(k_expr, env, stbl)
        base = (recv + "[" + ks + "]")
        if (al_equal(rty, "Any") or al_equal(rty, "Any?")):
            return base
        elif (al_truthy(opt) or al_truthy(is_opt_ty)):
            return ("(" + base + " as? " + rty + ")")
        else:
            return ("(" + base + " as! " + rty + ")")

# Render a typed Swift record `get-or` read preserving presence semantics for optional nullable fields, or `nil`.
def xar_t15_sw_record_get_or(m_expr, k_expr, d_expr, env, stbl):
    fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl)
    if (fld is None):
        return None
    else:
        fty = xar_t15_record_field_type(fld)
        is_opt_ty = xar_ty_opt_p(fty)
        bty = (head(tail(fty)) if al_truthy(is_opt_ty) else fty)
        rty = xar_strip_blk_cmts(xar_sw_render_type_tp(bty, xar_env_kw(env), env, stbl, None))
        recv = xar_sw_wrap_recv(xar_sw_render_expr(m_expr, env, stbl))
        ks = xar_sw_render_expr(k_expr, env, stbl)
        ds = xar_sw_render_expr(d_expr, env, stbl)
        if (al_equal(rty, "Any") or al_equal(rty, "Any?")):
            return None
        elif al_truthy(is_opt_ty):
            return ("(" + recv + ".index(forKey: " + ks + ") != nil ? (" + recv + "[" + ks + "] as? " + rty + ") : " + ds + ")")
        else:
            return ("(" + recv + "[" + ks + "] as? " + rty + " ?? " + ds + ")")

# Build the Swift witness type name (`Convert_i64_str` concrete, `ConvertPairStr` parameterized) with optional module prefix.
# local
def xar_t15_sw_witness_name(trait, patterns, is_param: bool, decl_p: bool, method, env, stbl) -> str:
    kw = xar_env_kw(env)
    bare_tr = string_to_symbol(xar_key_base(str(trait)))
    tqual = xar_sw_lookup_pascal(str(trait), env, stbl, kw)
    raw = xar_t15_witness_raw(bare_tr, patterns)
    mpfx0, bare = xar_t15_sk_split_qual(tqual)
    mpfx = ("" if al_truthy(decl_p) else (mpfx0 if (al_len(mpfx0) > 0) else xar_t15_sk_method_mod_pfx(method, "swift", env, kw)))
    if al_truthy(is_param):
        return (mpfx + xar_sw_pascal_ident(raw, kw))
    else:
        plen = al_len(xar_label_ident(str(bare_tr)))
        suf = (al_sub(raw, plen, al_len(raw)) if (plen < al_len(raw)) else "")
        return (mpfx + bare + suf)

# Render a Swift concrete or generic witness type expression (`Convert_i64_str` or `ConvertPairStr<Int64, String>`).
# local
def xar_t15_sw_witness_type(trait, patterns, impl_types, method, env, stbl) -> str:
    base = xar_t15_sw_witness_name(trait, patterns, pairp(impl_types), None, method, env, stbl)
    if pairp(impl_types):
        targs = xar_sw_render_type_list(impl_types, xar_env_kw(env), env, stbl, None, None)
        return (base + "<" + string_join(targs, ", ") + ">")
    else:
        return base

# Match a projection's owning trait and arguments against active Swift witness constraints in `stbl`.
# local
def xar_t15_sw_match_witness(wlist, owner: str, proj_args, exact_only):
    if (not pairp(wlist)):
        return None
    else:
        w = head(wlist)
        wkey = al_at(w, 1)
        same_tr = (al_equal(wkey, owner) or al_equal(xar_key_base(wkey), xar_key_base(owner)))
        if (al_truthy(same_tr) and
            ((not al_truthy(exact_only)) or al_truthy(xar_t15_sk_ty_eq_p(al_at(w, 2), proj_args)))):
            return al_at(w, 0)
        else:
            return xar_t15_sw_match_witness(tail(wlist), owner, proj_args, exact_only)

# Render a Wave-T15 associated type projection in Swift (`Elem` inside its protocol, `W.Elem` in generic scope).
def xar_t15_sw_render_projection(ty, kw, env, stbl, eff_tp) -> str:
    alow = xar_key_base(string_downcase(str(head(ty))))
    apas = xar_sw_pascal_ident(xar_key_base(str(head(ty))), kw)
    if ((not (eff_tp is None)) and (alow in eff_tp)):
        return eff_tp.get(alow)
    else:
        owner = xar_t15_projection_trait(ty, stbl)
        okey = ("" if (owner is None) else string_downcase(str(owner)))
        wlist = (None if (stbl is None) else stbl.get("__sw_t15_wlist"))
        hit = al_or(
            xar_t15_sw_match_witness(wlist, okey, tail(ty), True),
            lambda: xar_t15_sw_match_witness(wlist, okey, tail(ty), None)
        )
        if (not (hit is None)):
            return (hit + "." + apas)
        else:
            return xar_t15_projection_param(ty)

# Emit `associatedtype` lines for a Swift T15 protocol's own type parameters.
# local
def xar_t15_sw_tp_assoc_lines(tvars, lvl: int, acc) -> str:
    if (not pairp(tvars)):
        return bytes_concat(reverse(acc))
    else:
        return xar_t15_sw_tp_assoc_lines(tail(tvars), lvl, cons((xar_sw_indent(lvl) + "associatedtype " + head(tvars) + "\n"), acc))

# Emit `associatedtype` lines (with optional protocol bounds) for a trait's `(:type ...)` entries.
# local
def xar_t15_sw_assoc_lines(assocs, lvl: int, env, stbl, kw, acc) -> str:
    if (not pairp(assocs)):
        return bytes_concat(reverse(acc))
    else:
        a = head(assocs)
        aname = xar_sw_pascal_ident(str(head(tail(a))), kw)
        bs = xar_map_list(tail(tail(a)), (lambda b: xar_sw_lookup_pascal(str(b), env, stbl, kw)))
        bsuf = ("" if (bs is None) else (": " + string_join(bs, " & ")))
        return xar_t15_sw_assoc_lines(tail(assocs), lvl, env, stbl, kw, cons((xar_sw_indent(lvl) + "associatedtype " + aname + bsuf + "\n"), acc))

# Register a trait's associated type names in `tpset` so bare `Elem` resolves inside protocol method signatures.
# local
def xar_t15_sw_bind_assocs_tp(assocs, kw, tpset) -> dict[Any, Any]:
    if (not pairp(assocs)):
        return tpset
    else:
        nm = str(head(tail(head(assocs))))
        apas = xar_sw_pascal_ident(nm, kw)
        return xar_t15_sw_bind_assocs_tp(tail(assocs), kw, map_put(tpset, string_downcase(nm), apas))

# Render `static func` requirement lines for a Swift T15 witness protocol.
# local
def xar_t15_sw_trait_methods(ms, lvl: int, env, stbl, kw, tpset, acc) -> str:
    if (ms is None):
        return bytes_concat(reverse(acc))
    else:
        mraw, params, has_ret, ret = xar_trait_method_parts(head(ms))
        pn, pt, _hr, _pr, _uq, _e2 = xar_sw_bind_params(params, None, env, stbl)
        rty = (xar_sw_render_type_tp(ret, kw, env, stbl, tpset) if al_truthy(has_ret) else "Any")
        return xar_t15_sw_trait_methods(tail(ms), lvl, env, stbl, kw, tpset, cons(
            (xar_sw_indent(lvl) + "static func " + xar_sw_sanitize_ident(mraw, kw) + "(" + xar_sw_fmt_fn_params(pn, pt, None, None) + ") -> " + rty + "\n"),
            acc
        ))

# Render a multi-parameter or associated-type `(trait ...)` as a Swift witness `protocol`.
def xar_t15_sw_render_trait(f, lvl: int, env, stbl) -> str:
    traw, _tv = xar_trait_hdr(f)
    kw = xar_env_kw(env)
    pad = xar_sw_indent(lvl)
    tname = xar_sw_lookup_pascal(traw, env, stbl, kw)
    tps = xar_tparam_strs(xar_t15_trait_params(f), None)
    assocs = xar_t15_assocs(f)
    scmt = xar_t15_sk_supers_cmt(xar_trait_supers(f), pad)
    tvars, tpset0 = xar_disambig_tparams(tps, kw, True)
    tpset = xar_t15_sw_bind_assocs_tp(assocs, kw, ({} if (tpset0 is None) else tpset0))
    stbl_tp = xar_stbl_with_tpset(stbl, tpset)
    blvl = al_wrap((lvl + 1))
    return (scmt + pad + "protocol " + tname + " {\n" + xar_t15_sw_tp_assoc_lines(tvars, blvl, None) + xar_t15_sw_assoc_lines(assocs, blvl, env, stbl, kw, None) + xar_t15_sw_trait_methods(xar_trait_methods(f), blvl, env, stbl_tp, kw, tpset, None) + pad + "}\n\n")

# Keep only non-T15 protocol bounds for Swift generic witness struct constraints (`A: Show`).
# local
def xar_t15_sw_filter_proto_bounds(bs, env, stbl, kw, acc):
    if (not pairp(bs)):
        return reverse(acc)
    else:
        braw = str(head(bs))
        tf = xar_trait_form_of(xar_resolve_trait_key_env(braw, env, stbl), stbl)
        return xar_t15_sw_filter_proto_bounds(tail(bs), env, stbl, kw, (
            acc
            if ((not (tf is None)) and al_truthy(xar_t15_trait_p(tf)))
            else cons(xar_sw_lookup_pascal(braw, env, stbl, kw), acc)
        ))

# Build disambiguated Swift generic parameter declarations for a parameterized witness `struct`.
# local
def xar_t15_sw_impl_tparams_loop(cs, taken, kw, env, stbl, acc_d, acc_tp):
    if (not pairp(cs)):
        return (reverse(acc_d), acc_tp)
    else:
        c = head(cs)
        low = string_downcase(str(xar_t15_sk_cons_sym(c)))
        base = xar_sw_pascal_ident(low, kw)
        tv = (xar_tparam_fresh(base, 2, taken) if (base in taken) else base)
        bs = (
            xar_t15_sw_filter_proto_bounds(tail(c), env, stbl, kw, None)
            if (pairp(c) and pairp(tail(c)))
            else None
        )
        decl = (tv if (bs is None) else (tv + ": " + string_join(bs, " & ")))
        return xar_t15_sw_impl_tparams_loop(tail(cs), map_put(taken, tv, True), kw, env, stbl, cons(decl, acc_d), map_put(acc_tp, low, tv))

# Emit `typealias Name = Type` lines pairing protocol associatedtype names with impl types.
# local
def xar_t15_sw_typealias_lines(anames, tys, lvl: int, kw, env, stbl, tpset, acc) -> str:
    if ((not pairp(anames)) or (not pairp(tys))):
        return bytes_concat(reverse(acc))
    else:
        rhs = xar_sw_render_type_tp(head(tys), kw, env, stbl, tpset)
        return xar_t15_sw_typealias_lines(tail(anames), tail(tys), lvl, kw, env, stbl, tpset, cons((xar_sw_indent(lvl) + "typealias " + head(anames) + " = " + rhs + "\n"), acc))

# Emit `typealias Elem = Type` lines for an impl's `(:type Name T)` bindings.
# local
def xar_t15_sw_assoc_bindings(assocs, lvl: int, kw, env, stbl, tpset, acc) -> str:
    if (not pairp(assocs)):
        return bytes_concat(reverse(acc))
    else:
        a = head(assocs)
        aname = xar_sw_pascal_ident(str(head(tail(a))), kw)
        rhs = xar_sw_render_type_tp(nth(2, a), kw, env, stbl, tpset)
        return xar_t15_sw_assoc_bindings(tail(assocs), lvl, kw, env, stbl, tpset, cons((xar_sw_indent(lvl) + "typealias " + aname + " = " + rhs + "\n"), acc))

# Render each method of a Swift T15 witness `enum`/`struct` as a `static func`.
# local
def xar_t15_sw_impl_methods(ds, lvl: int, env, stbl, acc) -> str:
    if (not pairp(ds)):
        return xar_t15_sk_trim_trail_nl(bytes_concat(reverse(acc)))
    else:
        return xar_t15_sw_impl_methods(tail(ds), lvl, env, stbl, cons(xar_sw_render_defun_env(head(ds), "pub", lvl, True, env, stbl), acc))

# Render a Wave-T15 `(impl ...)` as a Swift witness `enum` (concrete) or generic `struct` (parameterized).
def xar_t15_sw_render_impl(f, lvl: int, env, stbl) -> str:
    kw = xar_env_kw(env)
    pad = xar_sw_indent(lvl)
    trait_sym = xar_t15_impl_trait(f)
    tname = xar_sw_lookup_pascal(str(trait_sym), env, stbl, kw)
    tf = xar_trait_form_of(xar_resolve_trait_key_env(str(trait_sym), env, stbl), stbl)
    impl_tys = xar_t15_impl_types(f)
    cons_list = xar_impl_cons(f)
    is_param = pairp(cons_list)
    wname = xar_t15_sw_witness_name(trait_sym, impl_tys, is_param, True, None, env, stbl)
    tf_tps = (None if (tf is None) else xar_tparam_strs(xar_t15_trait_params(tf), None))
    assocs = xar_t15_sk_ordered_assocs(tf, xar_t15_assocs(f))
    blvl = al_wrap((lvl + 1))
    proto_tvs, _ptm = xar_disambig_tparams(tf_tps, kw, True)
    taken0 = xar_t15_sk_str_set(xar_append_fast(
        proto_tvs,
        xar_map_list(assocs, (lambda a: xar_sw_pascal_ident(str(head(tail(a))), kw)))
    ), {})
    idecls, impl_tp = (
    xar_t15_sw_impl_tparams_loop(cons_list, taken0, kw, env, stbl, None, {})
    if al_truthy(is_param)
    else (None, None)
)
    tdecl = ("" if (idecls is None) else ("<" + string_join(idecls, ", ") + ">"))
    kw_decl = ("struct " if al_truthy(is_param) else "enum ")
    stbl_im = xar_stbl_with_tpset(stbl, impl_tp)
    return (pad + kw_decl + wname + tdecl + ": " + tname + " {\n" + xar_t15_sw_typealias_lines(proto_tvs, impl_tys, blvl, kw, env, stbl_im, impl_tp, None) + xar_t15_sw_assoc_bindings(assocs, blvl, kw, env, stbl_im, impl_tp, None) + xar_t15_sw_impl_methods(xar_impl_members(f), blvl, env, stbl_im, None) + pad + "}\n\n")

# Build `W.A == A`, `W.B == B` Swift `where` equalities pairing a protocol's associatedtypes with constraint args.
# local
def xar_t15_sw_where_trait_eqs(wname: str, proto_tvs, cargs, kw, env, stbl, tpset, acc):
    if ((not pairp(proto_tvs)) or (not pairp(cargs))):
        return reverse(acc)
    else:
        rhs = xar_sw_render_type_tp(head(cargs), kw, env, stbl, tpset)
        return xar_t15_sw_where_trait_eqs(wname, tail(proto_tvs), tail(cargs), kw, env, stbl, tpset, cons((wname + "." + head(proto_tvs) + " == " + rhs), acc))

# Walk `:where` trait constraints to synthesize Swift witness type/value parameters, `where` clauses, and lookup tables.
# local
def xar_t15_sw_prep_where_loop(cs, wi: int, nw: int, taken_t, taken_v, tpset, env, stbl, wtps, wps, wcls, dmap, wlist):
    if (not pairp(cs)):
        return (reverse(wtps), reverse(wps), reverse(wcls), dmap, reverse(wlist))
    else:
        c = head(cs)
        if al_eq(head(c), sym("=")):
            return xar_t15_sw_prep_where_loop(tail(cs), wi, nw, taken_t, taken_v, tpset, env, stbl, wtps, wps, wcls, dmap, wlist)
        else:
            kw = xar_env_kw(env)
            traw = str(head(c))
            pname = xar_sw_lookup_pascal(traw, env, stbl, kw)
            tkey = xar_resolve_trait_key_env(traw, env, stbl)
            tf = xar_trait_form_of(tkey, stbl)
            wty = xar_t15_sk_fresh_w("W", wi, nw, taken_t)
            wval = xar_t15_sk_fresh_w("w", wi, nw, taken_v)
            tf_tps = (None if (tf is None) else xar_tparam_strs(xar_t15_trait_params(tf), None))
            proto_tvs, _ptm = xar_disambig_tparams(tf_tps, kw, True)
            eqs = xar_t15_sw_where_trait_eqs(wty, proto_tvs, tail(c), kw, env, stbl, tpset, None)
            wcls2 = xar_rev_append(eqs, wcls)
            dmap2 = map_put(dmap, ("__xar_w" + str(wi)), [wty, wval])
            wlist2 = cons([wty, tkey, tail(c)], wlist)
            return xar_t15_sw_prep_where_loop(tail(cs), al_wrap((wi + 1)), nw, map_put(taken_t, wty, True), map_put(taken_v, wval, True), tpset, env, stbl, cons((wty + ": " + pname), wtps), cons(("_ " + wval + ": " + wty + ".Type"), wps), wcls2, dmap2, wlist2)

# Append rendered `(= proj target)` equalities (`W.Elem == Int64`) to a Swift `where` clause list.
# local
def xar_t15_sw_eq_clauses(eqs, kw, env, stbl, tpset, acc):
    if (not pairp(eqs)):
        return reverse(acc)
    else:
        p = head(eqs)
        ls = xar_sw_render_type_tp(head(p), kw, env, stbl, tpset)
        rs = xar_sw_render_type_tp(tail(p), kw, env, stbl, tpset)
        return xar_t15_sw_eq_clauses(tail(eqs), kw, env, stbl, tpset, cons((ls + " == " + rs), acc))

# Prepare Swift `:where` witness generics, leading witness parameters, `where` clause suffix, and scoped `stbl`.
def xar_t15_sw_prep_where(where_cs, tvars, raw_params, tpset, env, stbl):
    if (where_cs is None):
        return (tvars, None, "", stbl)
    else:
        nw = xar_t15_sk_count_where_traits(where_cs, 0)
        taken_t = xar_t15_sk_str_set(tvars, {})
        taken_v = xar_t15_sk_raw_param_set(raw_params, {})
        wtps, wps, wcls0, dmap, wlist = xar_t15_sw_prep_where_loop(where_cs, 0, nw, taken_t, taken_v, tpset, env, stbl, None, None, None, {}, None)
        stbl_w = map_put(map_put(stbl, "__sw_t15_dict_map", dmap), "__sw_t15_wlist", wlist)
        eqs = xar_t15_sk_collect_eqs(where_cs, None)
        eq_cls = xar_t15_sw_eq_clauses(eqs, xar_env_kw(env), env, stbl_w, tpset, None)
        all_cls = xar_append_fast(wcls0, eq_cls)
        wstr = ("" if (all_cls is None) else (" where " + string_join(all_cls, ", ")))
        return (xar_append_fast(tvars, wtps), wps, wstr, stbl_w)

# Render a Wave-T15 static or scoped witness method call in Swift (`Convert_i64_str.convert(x)` or `W.convert(x)`).
def xar_t15_sw_render_call(args, env, stbl) -> str:
    if (not (pairp(args) and pairp(tail(args)))):
        return "nil"
    else:
        info = head(args)
        method = head(tail(args))
        cargs = xar_sw_render_expr_list(tail(tail(args)), env, stbl, None)
        kw = xar_env_kw(env)
        mname = xar_sw_sanitize_ident(xar_key_base(str(method)), kw)
        dict_2 = nth(4, info)
        dmap = (None if (stbl is None) else stbl.get("__sw_t15_dict_map"))
        recv = (
            (
                lambda hit:
                    (al_at(hit, 0) if (not (hit is None)) else xar_sw_pascal_ident(str(dict_2), kw))
            )((None if (dmap is None) else dmap.get(str(dict_2))))
            if (not (dict_2 is None))
            else xar_t15_sw_witness_type(nth(0, info), nth(1, info), nth(3, info), method, env, stbl)
        )
        return xar_fmt_delim((recv + "." + mname + "("), ")", cargs, "    ", None, 96)

# Render one Swift witness metatype argument (`Convert_i64_str.self`, `SeqList<Int64>.self`, or scoped `w`).
# local
def xar_t15_sw_witness_arg(wi, fn, env, stbl) -> str:
    dict_2 = nth(4, wi)
    dmap = (None if (stbl is None) else stbl.get("__sw_t15_dict_map"))
    if (not (dict_2 is None)):
        hit = (None if (dmap is None) else dmap.get(str(dict_2)))
        if (not (hit is None)):
            return al_at(hit, 1)
        else:
            return xar_sw_sanitize_ident(str(dict_2), xar_env_kw(env))
    else:
        return (xar_t15_sw_witness_type(nth(0, wi), nth(1, wi), nth(3, wi), fn, env, stbl) + ".self")

# Render a call to a Swift constrained generic injecting witness metatype arguments before user arguments.
def xar_t15_sw_render_generic_call(args, env, stbl) -> str:
    if (not (pairp(args) and pairp(tail(args)))):
        return "nil"
    else:
        fn = head(args)
        infos = head(tail(args))
        wargs = xar_map_list(infos, (lambda wi: xar_t15_sw_witness_arg(wi, fn, env, stbl)))
        uargs = xar_sw_render_expr_list(tail(tail(args)), env, stbl, None)
        fname = xar_sw_env_lookup(str(fn), env, stbl)
        return xar_fmt_delim((fname + "("), ")", xar_append_fast(wargs, uargs), "    ", None, 96)

# ---- Kotlin Wave-T15 Support ----
# Check whether an expression is a Kotlin `Int`-returning length call needing `.toLong()` in `Long` return position.
def xar_t15_kt_len_call_p(expr) -> bool:
    return (
        (
            (
                (
                    lambda hn:
                        (
                            al_equal(hn, "len") or
                            (
                                al_equal(hn, "string-length") or
                                (
                                    al_equal(hn, "vec-len") or
                                    (
                                        al_equal(hn, "map-len") or
                                        (
                                            al_equal(hn, "length") or
                                            (
                                                al_equal(hn, "i64-vec-len") or
                                                (
                                                    al_equal(hn, "f64-vec-len") or
                                                    (al_equal(hn, "i32-vec-len") or (al_equal(hn, "f32-vec-len") or al_equal(hn, "u8-vec-len")))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                )(str(head(expr)))
                if al_num_eq(xar_proper_list_len(tail(expr)), 1)
                else None
            )
            if symbolp(head(expr))
            else None
        )
        if pairp(expr)
        else None
    )

# Render a typed Kotlin record field read (`(c[":host"] as String)` or `(c[":timeout"] as? Long)`), or `nil`.
def xar_t15_kt_record_get(m_expr, k_expr, env, stbl):
    fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl)
    if (fld is None):
        return None
    else:
        opt = xar_t15_record_optional_p(fld)
        fty = xar_t15_record_field_type(fld)
        is_opt_ty = xar_ty_opt_p(fty)
        bty = (head(tail(fty)) if al_truthy(is_opt_ty) else fty)
        rty = xar_strip_blk_cmts(xar_kt_render_type_tp(bty, xar_env_kw(env), env, stbl, None))
        recv = xar_kt_wrap_recv(xar_kt_render_expr(m_expr, env, stbl))
        ks = xar_kt_render_expr(k_expr, env, stbl)
        base = (recv + "[" + ks + "]")
        if (al_equal(rty, "Any") or al_equal(rty, "Any?")):
            return base
        elif (al_truthy(opt) or al_truthy(is_opt_ty)):
            return ("(" + base + " as? " + rty + ")")
        else:
            return ("(" + base + " as " + rty + ")")

# Render a typed Kotlin record `get-or` read preserving presence semantics for optional fields, or `nil`.
def xar_t15_kt_record_get_or(m_expr, k_expr, d_expr, env, stbl):
    fld = xar_t15_sk_record_field_for(m_expr, k_expr, env, stbl)
    if (fld is None):
        return None
    else:
        fty = xar_t15_record_field_type(fld)
        is_opt_ty = xar_ty_opt_p(fty)
        bty = (head(tail(fty)) if al_truthy(is_opt_ty) else fty)
        rty = xar_strip_blk_cmts(xar_kt_render_type_tp(bty, xar_env_kw(env), env, stbl, None))
        recv = xar_kt_wrap_recv(xar_kt_render_expr(m_expr, env, stbl))
        ks = xar_kt_render_expr(k_expr, env, stbl)
        ds = xar_kt_render_expr(d_expr, env, stbl)
        if (al_equal(rty, "Any") or al_equal(rty, "Any?")):
            return None
        elif al_truthy(is_opt_ty):
            return ("(if (" + recv + ".containsKey(" + ks + ")) (" + recv + "[" + ks + "] as? " + rty + ") else " + ds + ")")
        else:
            return ("(if (" + recv + ".containsKey(" + ks + ")) (" + recv + "[" + ks + "] as " + rty + ") else " + ds + ")")

# Build the Kotlin witness type name (`ConvertI64Str`, `ConvertPairStr`, `SeqList`) with optional module prefix.
# local
def xar_t15_kt_witness_name(trait, patterns, decl_p: bool, method, env, stbl) -> str:
    kw = xar_env_kw(env)
    bare_tr = string_to_symbol(xar_key_base(str(trait)))
    tqual = xar_kt_lookup_pascal(str(trait), env, stbl, kw)
    raw = xar_t15_witness_raw(bare_tr, patterns)
    mpfx0, _bare = xar_t15_sk_split_qual(tqual)
    mpfx = ("" if al_truthy(decl_p) else (mpfx0 if (al_len(mpfx0) > 0) else xar_t15_sk_method_mod_pfx(method, "kotlin", env, kw)))
    return (mpfx + xar_kt_pascal_ident(raw, kw))

# Render a Kotlin witness expression (`ConvertI64Str`, `SeqList<Long>()`, or scoped `w`).
# local
def xar_t15_kt_witness_expr(wi, method, env, stbl) -> str:
    dict_2 = nth(4, wi)
    kw = xar_env_kw(env)
    dmap = (None if (stbl is None) else stbl.get("__kt_t15_dict_map"))
    if (not (dict_2 is None)):
        hit = (None if (dmap is None) else dmap.get(str(dict_2)))
        if (not (hit is None)):
            return hit
        else:
            return xar_kt_sanitize_ident(str(dict_2), kw)
    else:
        base = xar_t15_kt_witness_name(nth(0, wi), nth(1, wi), None, method, env, stbl)
        ity = nth(3, wi)
        if pairp(ity):
            targs = xar_kt_render_type_list(ity, kw, env, stbl, None, None)
            return (base + "<" + string_join(targs, ", ") + ">()")
        else:
            return base

# Render a Wave-T15 associated type projection in Kotlin (`Elem` inside interface, target on `=`, else `ElemC`).
def xar_t15_kt_render_projection(ty, kw, env, stbl, eff_tp) -> str:
    alow = xar_key_base(string_downcase(str(head(ty))))
    if ((not (eff_tp is None)) and (alow in eff_tp)):
        return eff_tp.get(alow)
    else:
        eqs = (None if (stbl is None) else stbl.get("__kt_t15_eqs"))
        hit = (None if (eqs is None) else xar_t15_sk_find_eq(ty, eqs))
        if (not (hit is None)):
            return xar_kt_render_type_tp(hit, kw, env, stbl, eff_tp)
        else:
            return xar_t15_projection_param(ty)

# Format a comment noting any bounds declared on a trait's `(:type ...)` entries for Kotlin.
# local
def xar_t15_kt_assoc_bounds_cmt(assocs, pad: str, acc) -> str:
    if (not pairp(assocs)):
        return bytes_concat(reverse(acc))
    else:
        a = head(assocs)
        bs = tail(tail(a))
        return xar_t15_kt_assoc_bounds_cmt(tail(assocs), pad, (
            acc
            if (bs is None)
            else cons(
                (pad + "// assoc " + xar_sanitize_comment(str(head(tail(a))), None) + ": " + xar_sanitize_comment(string_join(xar_map_list(bs, (lambda b: str(b))), ", "), None) + "\n"),
                acc
            )
        ))

# Render a multi-parameter or associated-type `(trait ...)` as a Kotlin `interface<A, B, Elem>`.
def xar_t15_kt_render_trait(f, lvl: int, env, stbl) -> str:
    traw, _tv = xar_trait_hdr(f)
    kw = xar_env_kw(env)
    pad = xar_kt_indent(lvl)
    tname = xar_kt_lookup_pascal(traw, env, stbl, kw)
    tps = xar_tparam_strs(xar_t15_trait_params(f), None)
    assocs = xar_t15_assocs(f)
    atps = xar_map_list(assocs, (lambda a: string_downcase(str(head(tail(a))))))
    scmt = xar_t15_sk_supers_cmt(xar_trait_supers(f), pad)
    acmt = xar_t15_kt_assoc_bounds_cmt(assocs, pad, None)
    tvars, tpset = xar_disambig_tparams(xar_append_fast(tps, atps), kw, True)
    stbl_tp = xar_stbl_with_tpset(stbl, tpset)
    tdecl = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    return (scmt + acmt + pad + "interface " + tname + tdecl + " {\n" + xar_kt_trait_methods(xar_trait_methods(f), al_wrap((lvl + 1)), env, stbl_tp, kw, tpset, None) + pad + "}\n\n")

# Render each method of a Kotlin T15 witness `object`/`class` as an `override fun`.
# local
def xar_t15_kt_impl_methods(ds, lvl: int, env, stbl, acc) -> str:
    if (not pairp(ds)):
        return xar_t15_sk_trim_trail_nl(bytes_concat(reverse(acc)))
    else:
        return xar_t15_kt_impl_methods(tail(ds), lvl, env, stbl, cons(xar_kt_render_defun_env(head(ds), "override", lvl, env, stbl), acc))

# Render a Wave-T15 `(impl ...)` as a Kotlin `object` (concrete) or generic `class` (parameterized).
def xar_t15_kt_render_impl(f, lvl: int, env, stbl) -> str:
    kw = xar_env_kw(env)
    pad = xar_kt_indent(lvl)
    trait_sym = xar_t15_impl_trait(f)
    tname = xar_kt_lookup_pascal(str(trait_sym), env, stbl, kw)
    tf = xar_trait_form_of(xar_resolve_trait_key_env(str(trait_sym), env, stbl), stbl)
    impl_tys = xar_t15_impl_types(f)
    cons_list = xar_impl_cons(f)
    is_param = pairp(cons_list)
    wname = xar_t15_kt_witness_name(trait_sym, impl_tys, True, None, env, stbl)
    assocs = xar_t15_sk_ordered_assocs(tf, xar_t15_assocs(f))
    atys = xar_map_list(assocs, (lambda a: nth(2, a)))
    raw_tps = (
        xar_tparam_strs(xar_map_list(cons_list, xar_t15_sk_cons_sym), None)
        if al_truthy(is_param)
        else None
    )
    tvars, impl_tp = xar_disambig_tparams(raw_tps, kw, True)
    stbl_im = xar_stbl_with_tpset(stbl, impl_tp)
    iargs = xar_kt_render_type_list(xar_append_fast(impl_tys, atys), kw, env, stbl_im, impl_tp, None)
    tdecl = ("" if (tvars is None) else ("<" + string_join(tvars, ", ") + ">"))
    rcmt = (
        xar_t15_sk_requires_cmt(cons_list, ({} if (impl_tp is None) else impl_tp), pad)
        if al_truthy(is_param)
        else ""
    )
    kw_decl = ("class " if al_truthy(is_param) else "object ")
    return (rcmt + pad + kw_decl + wname + tdecl + " : " + tname + "<" + string_join(iargs, ", ") + "> {\n" + xar_t15_kt_impl_methods(xar_impl_members(f), al_wrap((lvl + 1)), env, stbl_im, None) + pad + "}\n\n")

# Render a constraint's associated type arguments for Kotlin, adding unresolved projections as synthetic type params.
# local
def xar_t15_kt_constraint_assocs(assocs, cargs, eqs, taken_t, kw, env, stbl, tpset, acc_args, acc_extra):
    if (not pairp(assocs)):
        return (reverse(acc_args), reverse(acc_extra), taken_t)
    else:
        asym = head(tail(head(assocs)))
        proj = cons(asym, cargs)
        eq_hit = xar_t15_sk_find_eq(proj, eqs)
        if (not (eq_hit is None)):
            ts = xar_kt_render_type_tp(eq_hit, kw, env, stbl, tpset)
            return xar_t15_kt_constraint_assocs(tail(assocs), cargs, eqs, taken_t, kw, env, stbl, tpset, cons(ts, acc_args), acc_extra)
        else:
            sp = xar_t15_projection_param(proj)
            add_p = al_bool((not (sp in taken_t)))
            return xar_t15_kt_constraint_assocs(tail(assocs), cargs, eqs, map_put(taken_t, sp, True), kw, env, stbl, tpset, cons(sp, acc_args), (cons(sp, acc_extra) if al_truthy(add_p) else acc_extra))

# Walk `:where` trait constraints to synthesize Kotlin dictionary parameters, synthetic projection type params, and dict map.
# local
def xar_t15_kt_prep_where_loop(cs, wi: int, nw: int, eqs, taken_t, taken_v, tpset, env, stbl, extra_t, wps, dmap):
    if (not pairp(cs)):
        return (reverse(extra_t), reverse(wps), dmap)
    else:
        c = head(cs)
        if al_eq(head(c), sym("=")):
            return xar_t15_kt_prep_where_loop(tail(cs), wi, nw, eqs, taken_t, taken_v, tpset, env, stbl, extra_t, wps, dmap)
        else:
            kw = xar_env_kw(env)
            traw = str(head(c))
            tname = xar_kt_lookup_pascal(traw, env, stbl, kw)
            tf = xar_trait_form_of(xar_resolve_trait_key_env(traw, env, stbl), stbl)
            assocs = (None if (tf is None) else xar_t15_assocs(tf))
            wval = xar_t15_sk_fresh_w("w", wi, nw, taken_v)
            rargs = xar_kt_render_type_list(tail(c), kw, env, stbl, tpset, None)
            aargs, ex2, taken_t2 = xar_t15_kt_constraint_assocs(assocs, tail(c), eqs, taken_t, kw, env, stbl, tpset, None, None)
            all_args = xar_append_fast(rargs, aargs)
            wdecl = (wval + ": " + tname + "<" + string_join(all_args, ", ") + ">")
            dmap2 = map_put(dmap, ("__xar_w" + str(wi)), wval)
            return xar_t15_kt_prep_where_loop(tail(cs), al_wrap((wi + 1)), nw, eqs, taken_t2, map_put(taken_v, wval, True), tpset, env, stbl, xar_rev_append(ex2, extra_t), cons(wdecl, wps), dmap2)

# Prepare Kotlin `:where` synthetic projection type params, leading dictionary params, and scoped `stbl`.
def xar_t15_kt_prep_where(where_cs, tvars, raw_params, tpset, env, stbl):
    if (where_cs is None):
        return (tvars, None, stbl)
    else:
        nw = xar_t15_sk_count_where_traits(where_cs, 0)
        eqs = xar_t15_sk_collect_eqs(where_cs, None)
        taken_t = xar_t15_sk_str_set(tvars, {})
        taken_v = xar_t15_sk_raw_param_set(raw_params, {})
        extra_t, wps, dmap = xar_t15_kt_prep_where_loop(where_cs, 0, nw, eqs, taken_t, taken_v, tpset, env, stbl, None, None, {})
        stbl_w = map_put(map_put(stbl, "__kt_t15_dict_map", dmap), "__kt_t15_eqs", eqs)
        return (xar_append_fast(tvars, extra_t), wps, stbl_w)

# Render a Wave-T15 static or scoped witness method call in Kotlin (`ConvertI64Str.convert(x)` or `w.convert(x)`).
def xar_t15_kt_render_call(args, env, stbl) -> str:
    if (not (pairp(args) and pairp(tail(args)))):
        return "null"
    else:
        info = head(args)
        method = head(tail(args))
        cargs = xar_kt_render_expr_list(tail(tail(args)), env, stbl, None)
        mname = xar_kt_sanitize_ident(xar_key_base(str(method)), xar_env_kw(env))
        recv = xar_t15_kt_witness_expr(info, method, env, stbl)
        return xar_fmt_delim((recv + "." + mname + "("), ")", cargs, "    ", None, 96)

# Render a call to a Kotlin constrained generic injecting witness arguments before user arguments.
def xar_t15_kt_render_generic_call(args, env, stbl) -> str:
    if (not (pairp(args) and pairp(tail(args)))):
        return "null"
    else:
        fn = head(args)
        infos = head(tail(args))
        wargs = xar_map_list(infos, (lambda wi: xar_t15_kt_witness_expr(wi, fn, env, stbl)))
        uargs = xar_kt_render_expr_list(tail(tail(args)), env, stbl, None)
        fname = xar_kt_env_lookup(str(fn), env, stbl)
        return xar_fmt_delim((fname + "("), ")", xar_append_fast(wargs, uargs), "    ", None, 96)

# Extract the lowercase identifier stem of one impl pattern position (constructor head or type).
# local
def xar_t15_pjtr_pat_label(ty) -> str:
    return xar_label_ident(string_downcase(str((head(ty) if pairp(ty) else ty))))

# Build a target-cased witness name (`Convert_i64_str`, `Convert_pair_str`, `Seq_list`) preserving
# module scoping and PascalCase trait spelling across Python, JS, and TypeScript.
def xar_t15_pjtr_witness_name(traw: str, patterns, env, stbl, kw, lang: str) -> str:
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tmod = xar_trait_key_mod(tkey, stbl)
    tbase = xar_trait_key_base(tkey, stbl)
    tname = xar_trait_pascal_in(traw, env, stbl, kw, lang)
    stem = (
        (
            lambda hit:
                (
                    lambda pbase:
                        xar_fix_ident_head((xar_mod_pascal_pfx(tmod, kw) + "__" + pbase), kw)
                )(xar_fix_ident_head(
                        (xar_pascal_loop(tbase, 0, al_len(tbase), True, None) if (hit is None) else hit),
                        kw
                    ))
        )((None if (stbl is None) else stbl.get(("__trait_pascal_" + tkey))))
        if (al_equal(lang, "ts") and (not (tmod is None)) and (not al_equal(xar_env_curmod(env), tmod)))
        else tname
    )
    psfx = string_join(xar_map_list(patterns, xar_t15_pjtr_pat_label), "_")
    return xar_t11_fresh((stem + "_" + psfx), stbl)

# Build the lowercase dashed function-name stem for a T15 impl's hoisted member helpers.
# local
def xar_t15_pjtr_impl_fn_base(tkey: str, imod, patterns) -> str:
    tmod = xar_key_mod(tkey)
    tbase = xar_key_base(tkey)
    tstem = (tbase if ((tmod is None) or al_equal(tmod, imod)) else xar_slash_to_dash(tkey))
    psfx = string_join(xar_map_list(patterns, xar_t15_pjtr_pat_label), "-")
    return (tstem + "-" + psfx)

# Extract raw `:super` applications `(Super tp1 ...)` from a trait form, supporting both single
# `(Super a b)` and list `((Super1 a b) (Super2 b a))` forms.
# local
def xar_t15_pjtr_trait_supers_loop(xs):
    if (not pairp(xs)):
        return None
    elif (symbolp(head(xs)) and al_equal(string_downcase(str(head(xs))), ":super") and pairp(tail(xs))):
        s = head(tail(xs))
        if (pairp(s) and pairp(head(s))):
            return s
        elif pairp(s):
            return [s]
        else:
            return None
    else:
        return xar_t15_pjtr_trait_supers_loop(tail(xs))

# Return the list of `:super` trait applications declared on trait form `f`.
# local
def xar_t15_pjtr_trait_supers(f):
    if pairp(tail(tail(f))):
        return xar_t15_pjtr_trait_supers_loop(tail(tail(f)))
    else:
        return None

# Extract the lowercased name of one impl parameter declaration (`a` or `(a Show ...)`).
# local
def xar_t15_pjtr_impl_tp_low(c) -> str:
    return string_downcase(str((head(c) if pairp(c) else c)))

# Extract the lowercased constraint list of one impl parameter declaration (`nil` for bare `a`).
# local
def xar_t15_pjtr_impl_tp_bounds(c):
    if pairp(c):
        return xar_map_list(tail(c), (lambda b: string_downcase(str(b))))
    else:
        return None

# Build `(values tvars bounds stbl-ip tpset)` for a T15 parameterized impl, handling bare and
# constrained type variables uniformly.
# local
def xar_t15_pjtr_impl_tparams(f, stbl, kw):
    cs = xar_impl_cons(f)
    tvars = xar_map_list(cs, (lambda c: xar_pascal_ident(xar_t15_pjtr_impl_tp_low(c), kw)))
    bounds = xar_map_list(cs, xar_t15_pjtr_impl_tp_bounds)
    tpset = xar_t15_pjtr_tpset_from_zip(xar_map_list(cs, xar_t15_pjtr_impl_tp_low), tvars, {})
    return (tvars, bounds, (stbl if (cs is None) else xar_stbl_with_tpset(stbl, tpset)), tpset)

# Insert paired lowercase keys and rendered type names into a `tpset` map.
# local
def xar_t15_pjtr_tpset_from_zip(ks, vs, m):
    if ((not pairp(ks)) or (not pairp(vs))):
        return m
    else:
        return xar_t15_pjtr_tpset_from_zip(tail(ks), tail(vs), map_put(m, head(ks), head(vs)))

# Strip shorthand bounds from impl constraint entries so TS impl member functions stay assignable
# to unconstrained generic factory signatures.
# local
def xar_t15_pjtr_bare_cons(cs):
    return xar_map_list(cs, (lambda c: (head(c) if pairp(c) else c)))

# Rename a T15 impl's member functions under a collision-free tuple stem so sibling impls and user defs never collide.
# local
def xar_t15_pjtr_renamed_members(f, tkey: str, cm, lang: str, kw, stbl):
    base = xar_t15_pjtr_impl_fn_base(tkey, cm, xar_t15_impl_types(f))
    cs0 = xar_impl_cons(f)
    cs = (xar_t15_pjtr_bare_cons(cs0) if al_equal(lang, "ts") else cs0)
    return xar_map_list(
        xar_impl_members(f),
        (lambda d: (
            lambda raw:
                (
                    lambda fnm:
                        (
                            lambda safe:
                                xar_impl_member_rename((base if al_equal(safe, fnm) else (base + "-xat")), d, cs)
                        )(xar_t11_fresh(fnm, stbl))
                )(xar_impl_fn_name_for(raw, cm, cm, lang, kw))
        )((base + "-" + string_downcase(xar_impl_member_name(d)))))
    )

# Build the collision-free rendered helper function names corresponding to a T15 impl's members.
# local
def xar_t15_pjtr_member_names(f, tkey: str, env, lang: str, kw, stbl) -> XarStrlist:
    cm = (None if (env is None) else xar_env_curmod(env))
    base = xar_t15_pjtr_impl_fn_base(tkey, cm, xar_t15_impl_types(f))
    return xar_map_list(
        xar_impl_members(f),
        (lambda d: (
            lambda mlow:
                (
                    lambda fnm:
                        (
                            lambda safe:
                                (
                                    fnm
                                    if al_equal(safe, fnm)
                                    else xar_impl_fn_name_for((base + "-xat-" + mlow), cm, cm, lang, kw)
                                )
                        )(xar_t11_fresh(fnm, stbl))
                )(xar_impl_fn_name_for((base + "-" + mlow), cm, cm, lang, kw))
        )(string_downcase(xar_impl_member_name(d))))
    )

# Build the scoped `tpset` and rendered parameter/associated-type lists for a T15 trait body.
# local
def xar_t15_pjtr_trait_scope(raw_tps, assocs, lang: str, kw):
    is_rs = al_equal(lang, "rust")
    tp_lows = xar_map_list(raw_tps, (lambda s: string_downcase(str(s))))
    tvars = (
        cons("Self", xar_map_list(tail(tp_lows), (lambda s: xar_pascal_ident(s, kw))))
        if (al_truthy(is_rs) and pairp(tp_lows))
        else xar_map_list(tp_lows, (lambda s: xar_pascal_ident(s, kw)))
    )
    a_lows = xar_map_list(assocs, (lambda a: string_downcase(str(head(tail(a))))))
    avars = xar_map_list(a_lows, (lambda s: xar_pascal_ident(s, kw)))
    a_vals = (xar_map_list(avars, (lambda v: ("Self::" + v))) if al_truthy(is_rs) else avars)
    m0 = xar_t15_pjtr_tpset_from_zip(tp_lows, tvars, {})
    m1 = xar_t15_pjtr_tpset_from_zip(a_lows, a_vals, m0)
    return (tvars, avars, m1)

# Render one supertrait application `(Super a b)` for Python (`Super[A, B]`) or JS/TS (`Super<A, B>`).
# local
def xar_t15_pjtr_render_super_app(sup, env, stbl_tp, kw, lang: str) -> str:
    sname = xar_trait_pascal_in(str(head(sup)), env, stbl_tp, kw, lang)
    args = xar_render_type_list_in(tail(sup), lang, kw, env, stbl_tp, None)
    op = ("[" if al_equal(lang, "py") else "<")
    cl = ("]" if al_equal(lang, "py") else ">")
    if (args is None):
        return sname
    else:
        return (sname + op + string_join(args, ", ") + cl)

# Partition Rust supertrait applications into `Self`-headed trait superbounds and `where` predicates.
# local
def xar_t15_pjtr_rust_supers(sups, env, stbl_tp, kw, self_acc, where_acc):
    if (not pairp(sups)):
        return (reverse(self_acc), reverse(where_acc))
    else:
        sup = head(sups)
        sname = xar_trait_pascal_in(str(head(sup)), env, stbl_tp, kw, "rust")
        args = xar_render_type_list_in(tail(sup), "rust", kw, env, stbl_tp, None)
        a0 = (head(args) if pairp(args) else "Self")
        arest = (tail(args) if pairp(args) else None)
        tapp = (sname if (arest is None) else (sname + "<" + string_join(arest, ", ") + ">"))
        if al_equal(a0, "Self"):
            return xar_t15_pjtr_rust_supers(tail(sups), env, stbl_tp, kw, cons(tapp, self_acc), where_acc)
        else:
            return xar_t15_pjtr_rust_supers(tail(sups), env, stbl_tp, kw, self_acc, cons((a0 + ": " + tapp), where_acc))

# Filter TS supertrait applications to distinct base trait names so conflicting same-trait extends
# (like `Bijection` extending both `Convert<A, B>` and `Convert<B, A>`) stay valid under `tsc`.
# local
def xar_t15_pjtr_ts_distinct_supers(sups, seen, acc):
    if (not pairp(sups)):
        return reverse(acc)
    else:
        k = string_downcase(str(head(head(sups))))
        if (k in seen):
            return xar_t15_pjtr_ts_distinct_supers(tail(sups), seen, acc)
        else:
            return xar_t15_pjtr_ts_distinct_supers(tail(sups), map_put(seen, k, True), cons(head(sups), acc))

# Render Rust `type Elem;` or `type Elem: Show + Eq;` items for a trait's associated types.
# local
def xar_t15_pjtr_rust_assoc_decls(assocs, env, stbl, kw, acc) -> str:
    if (not pairp(assocs)):
        return bytes_concat(reverse(acc))
    else:
        a = head(assocs)
        aname = xar_pascal_ident(string_downcase(str(head(tail(a)))), kw)
        bnds = xar_map_list(tail(tail(a)), (lambda b: xar_trait_pascal_in(str(b), env, stbl, kw, "rust")))
        line = ("    type " + aname + ("" if (bnds is None) else (": " + string_join(bnds, " + "))) + ";\n")
        return xar_t15_pjtr_rust_assoc_decls(tail(assocs), env, stbl, kw, cons(line, acc))

# Format TypeScript trait type parameters with `= unknown` defaults on trailing associated types.
# local
def xar_t15_pjtr_ts_trait_tparams(tvars, avars) -> str:
    all = xar_append_fast(tvars, xar_map_list(avars, (lambda v: (v + " = unknown"))))
    if (all is None):
        return ""
    else:
        return ("<" + string_join(all, ", ") + ">")

# Render a Wave-T15 multi-parameter or associated-type trait across Python, JS, TypeScript, and Rust.
def xar_t15_pjtr_trait(f, env, stbl, lang: str) -> str:
    kw = xar_env_kw(env)
    traw = str(head(head(tail(f))))
    tname = xar_trait_pascal_in(traw, env, stbl, kw, lang)
    raw_tps = xar_t15_trait_params(f)
    assocs = xar_t15_assocs(f)
    ms = xar_trait_methods(f)
    sups = xar_t15_pjtr_trait_supers(f)
    note = xar_sanitize_comment(xar_trait_note(tname), True)
    tvars, avars, tpset = xar_t15_pjtr_trait_scope(raw_tps, assocs, lang, kw)
    stbl_tp = xar_stbl_with_tpset(stbl, tpset)
    tp0_low = (string_downcase(str(head(raw_tps))) if pairp(raw_tps) else "")
    body = xar_pjtr_m_trait_methods(ms, tp0_low, env, stbl_tp, lang, kw, None)
    all_tvs = xar_append_fast(tvars, avars)
    if al_equal(lang, "py"):
        sup_s = xar_map_list(sups, (lambda s: xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "py")))
        proto = ("Protocol[" + string_join(all_tvs, ", ") + "]")
        bases = string_join(xar_append_fast(sup_s, [proto]), ", ")
        return ("# " + note + "\nclass " + tname + "(" + bases + "):\n" + ("    pass\n" if al_num_eq(al_len(body), 0) else body) + "\n")
    elif al_equal(lang, "js"):
        sup_lines = bytes_concat(
            xar_map_list(
                sups,
                (lambda s: (
                    lambda sn, sa:
                        (" * @see " + sn + " supertrait: every " + tname + " impl also implements " + xar_sanitize_comment(sa, True) + "\n")
                )(xar_trait_pascal_in(str(head(s)), env, stbl_tp, kw, "js"), xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "js")))
            )
        )
        return ("/**\n * " + note + "\n" + ("" if (all_tvs is None) else (" * @template " + string_join(all_tvs, ", ") + "\n")) + " * @typedef {Object} " + tname + "\n" + sup_lines + body + " */\n\n")
    elif al_equal(lang, "ts"):
        uniq_sups = xar_t15_pjtr_ts_distinct_supers(sups, {}, None)
        ext_s = (
            ""
            if (uniq_sups is None)
            else (" extends " + string_join(
                xar_map_list(uniq_sups, (lambda s: xar_t15_pjtr_render_super_app(s, env, stbl_tp, kw, "ts"))),
                ", "
            ))
        )
        return ("/** " + note + " */\nexport interface " + tname + xar_t15_pjtr_ts_trait_tparams(tvars, avars) + ext_s + " {\n" + body + "}\n\n")
    else:
        rs_sups, rs_wheres = xar_t15_pjtr_rust_supers(sups, env, stbl_tp, kw, None, None)
        rtps = (tail(tvars) if pairp(tvars) else None)
        tgen = ("" if (rtps is None) else ("<" + string_join(rtps, ", ") + ">"))
        sup_p = ("" if (rs_sups is None) else (": " + string_join(rs_sups, " + ")))
        wh_p = ("" if (rs_wheres is None) else (" where " + string_join(rs_wheres, ", ")))
        adecls = xar_t15_pjtr_rust_assoc_decls(assocs, env, stbl_tp, kw, None)
        return ("// " + note + "\npub trait " + tname + tgen + sup_p + wh_p + " {\n" + adecls + body + "}\n\n")

# Order an impl's associated-type bindings to match its trait's declaration order when available.
# local
def xar_t15_pjtr_ordered_assocs(f, tf):
    iassocs = xar_t15_assocs(f)
    if (tf is None):
        return iassocs
    else:
        tassocs = xar_t15_assocs(tf)
        return xar_filter(
            xar_map_list(
                tassocs,
                (lambda ta: (
                    lambda want:
                        head(xar_filter(iassocs, (lambda ia: al_equal(string_downcase(str(head(tail(ia)))), want))))
                )(string_downcase(str(head(tail(ta))))))
            ),
            (lambda x: al_bool((not (x is None))))
        )

# Render Rust `type Name = Ty;` associated-type bindings inside an `impl` block.
# local
def xar_t15_pjtr_rust_assoc_impls(assocs, env, stbl, kw, acc) -> str:
    if (not pairp(assocs)):
        return bytes_concat(reverse(acc))
    else:
        a = head(assocs)
        aname = xar_pascal_ident(string_downcase(str(head(tail(a)))), kw)
        ty_s = xar_render_type_in(nth(2, a), "rust", kw, env, xar_stbl_rust_dyn(stbl, "rust"))
        return xar_t15_pjtr_rust_assoc_impls(tail(assocs), env, stbl, kw, cons(("    type " + aname + " = " + ty_s + ";\n"), acc))

# Render the type-argument list of a T15 impl's trait annotation (target types plus assoc bindings).
# local
def xar_t15_pjtr_impl_targs(patterns, assocs, env, stbl_ip, kw, lang: str) -> XarStrlist:
    st = xar_stbl_rust_dyn(stbl_ip, lang)
    tlist = xar_render_type_list_in(patterns, lang, kw, env, st, None)
    alist = xar_map_list(assocs, (lambda a: xar_render_type_in(nth(2, a), lang, kw, env, st)))
    return xar_append_fast(tlist, alist)

# Format the human-readable comment header describing a T15 impl's full target tuple.
# local
def xar_t15_pjtr_impl_note(tname: str, patterns) -> str:
    return xar_sanitize_comment(
        ("Alien impl (" + tname + " " + string_join(xar_map_list(patterns, (lambda p: format_sexp(p))), " ") + ")"),
        True
    )

# Render a Wave-T15 impl declaration across Python, JS, TypeScript, and Rust without legacy
# unary forwarders.
def xar_t15_pjtr_impl(f, env, stbl, lang: str) -> str:
    kw = xar_env_kw(env)
    cm = xar_env_curmod(env)
    traw = str(xar_t15_impl_trait(f))
    patterns = xar_t15_impl_types(f)
    tkey = xar_resolve_trait_key_env(traw, env, stbl)
    tf = xar_trait_form_of(tkey, stbl)
    has_trait = al_bool((not (tf is None)))
    tname = xar_trait_pascal_in(traw, env, stbl, kw, lang)
    label = xar_t15_pjtr_witness_name(traw, patterns, env, stbl, kw, lang)
    ds = xar_impl_members(f)
    renamed = xar_t15_pjtr_renamed_members(f, tkey, cm, lang, kw, stbl)
    nms = xar_t15_pjtr_member_names(f, tkey, env, lang, kw, stbl)
    tbl = xar_impl_member_table(ds, nms, lang, kw, None)
    assocs = xar_t15_pjtr_ordered_assocs(f, tf)
    note = xar_t15_pjtr_impl_note(tname, patterns)
    tvars, bounds, stbl_ip, _tpset = xar_t15_pjtr_impl_tparams(f, stbl, kw)
    targs = xar_t15_pjtr_impl_targs(patterns, assocs, env, stbl_ip, kw, lang)
    targs_s = string_join(targs, ", ")
    cnote = (
        (" requires " + xar_bounds_note_in(tvars, bounds, env, stbl, kw, lang, None))
        if ((not (tvars is None)) and al_truthy(xar_any_bounds_p(bounds)))
        else ""
    )
    if al_equal(lang, "py"):
        bodies = xar_render_impl_bodies(renamed, env, stbl, "py", None)
        hdr = (
            ("class " + label + (("(" + tname + "[" + targs_s + "])") if al_truthy(has_trait) else "") + ":\n")
            if (tvars is None)
            else ("class " + label + xar_py_tgen(tvars, bounds, env, stbl, kw, None) + ":\n")
        )
        return (bodies + "# " + note + cnote + "\n" + hdr + ("    pass\n" if (tbl is None) else xar_impl_py_binds(tbl, None)) + "\n")
    elif al_equal(lang, "js"):
        bodies = xar_render_impl_bodies(renamed, env, stbl, "js", None)
        obj = ("Object.freeze({" + ("" if (tbl is None) else (" " + xar_impl_obj_entries(tbl, None) + " ")) + "})")
        if (tvars is None):
            return (bodies + "/** " + note + " @type {" + tname + "<" + xar_sanitize_comment(targs_s, True) + ">} */\n" + "const " + label + " = " + obj + ";\n\n")
        else:
            return (bodies + "/** " + note + xar_sanitize_comment(cnote, True) + " @template " + string_join(tvars, ", ") + " @returns {" + tname + "<" + xar_sanitize_comment(targs_s, True) + ">} */\n" + "const " + label + " = () => " + obj + ";\n\n")
    elif al_equal(lang, "ts"):
        bodies = xar_render_impl_bodies(renamed, env, stbl, "ts", None)
        ents = ("" if (tbl is None) else (" " + xar_impl_obj_entries(tbl, None) + " "))
        tann = ((": " + tname + "<" + targs_s + ">") if al_truthy(has_trait) else "")
        if (tvars is None):
            return (bodies + "/** " + note + " */\nexport const " + label + tann + " = {" + ents + "};\n\n")
        else:
            return (bodies + "/** " + note + xar_sanitize_comment(cnote, True) + " */\nexport const " + label + " = <" + string_join(tvars, ", ") + ">()" + tann + " => ({" + ents + "});\n\n")
    elif al_truthy(has_trait):
        st_d = xar_stbl_rust_dyn(stbl_ip, "rust")
        self_ty = xar_render_type_in(head(patterns), "rust", kw, env, st_d)
        rest_tys = xar_render_type_list_in(tail(patterns), "rust", kw, env, st_d, None)
        tapp = (tname if (rest_tys is None) else (tname + "<" + string_join(rest_tys, ", ") + ">"))
        aitems = xar_t15_pjtr_rust_assoc_impls(assocs, env, stbl_ip, kw, None)
        cs = xar_impl_cons(f)
        st_m = (stbl if (cs is None) else map_put(({} if (stbl is None) else stbl), "__outer_tparams", cs))
        mitems = xar_render_impl_rust_items(ds, env, st_m, None)
        return ("// " + note + "\nimpl" + xar_br_tgen(tvars, bounds, env, stbl, kw, "rust", None) + " " + tapp + " for " + self_ty + " {\n" + aitems + xar_trim_trailing_blank(mitems) + "}\n\n")
    else:
        return ("// " + note + " (trait " + tname + " not declared in this unit)\n" + xar_render_impl_bodies(renamed, env, stbl, "rust", None))

# Split raw `:where` constraints into trait constraints `(Trait T...)` and equality constraints
# `(= (Assoc T...) Target)`.
# local
def xar_t15_pjtr_split_where_cs(cs, tr_acc, eq_acc):
    if (not pairp(cs)):
        return (reverse(tr_acc), reverse(eq_acc))
    else:
        c = head(cs)
        if (pairp(c) and al_eq(head(c), sym("="))):
            return xar_t15_pjtr_split_where_cs(tail(cs), tr_acc, cons(c, eq_acc))
        else:
            return xar_t15_pjtr_split_where_cs(tail(cs), cons(c, tr_acc), eq_acc)

# Look up an explicit `(= proj Target)` equality constraint matching projection `proj`, or `nil`.
# local
def xar_t15_pjtr_find_eq(proj, eq_cs):
    if (not pairp(eq_cs)):
        return None
    elif al_equal(head(tail(head(eq_cs))), proj):
        return nth(2, head(eq_cs))
    else:
        return xar_t15_pjtr_find_eq(proj, tail(eq_cs))

# Compute rendered associated-type arguments and synthetic type parameters for one `:where` trait
# constraint `(Trait T1 ... Tn)` in Py/JS/TS.
# local
def xar_t15_pjtr_dict_assocs(assocs, cargs, eq_cs, env, stbl, kw, lang: str, arg_acc, synth_acc):
    if (not pairp(assocs)):
        return (reverse(arg_acc), reverse(synth_acc))
    else:
        aname = head(tail(head(assocs)))
        proj = cons(aname, cargs)
        eqty = xar_t15_pjtr_find_eq(proj, eq_cs)
        if al_truthy(eqty):
            return xar_t15_pjtr_dict_assocs(tail(assocs), cargs, eq_cs, env, stbl, kw, lang, cons(xar_render_type_in(eqty, lang, kw, env, stbl), arg_acc), synth_acc)
        else:
            synth = xar_t15_projection_param(proj)
            return xar_t15_pjtr_dict_assocs(tail(assocs), cargs, eq_cs, env, stbl, kw, lang, cons(synth, arg_acc), cons(synth, synth_acc))

# Append elements of `xs` into `acc` only when not already present, preserving order.
# local
def xar_t15_pjtr_dedup_add(xs, acc):
    if (not pairp(xs)):
        return acc
    else:
        return xar_t15_pjtr_dedup_add(tail(xs), (acc if al_truthy(xar_str_in_list_p(head(xs), acc)) else xar_append_fast(acc, [head(xs)])))

# Build dictionary parameters `(__xar_w0 ...)` and synthetic projection type variables for `:where`
# trait constraints on Py, JS, and TS.
# local
def xar_t15_pjtr_where_dicts(tr_cs, eq_cs, idx: int, env, stbl, kw, lang: str, p_acc, doc_acc, synth_acc):
    if (not pairp(tr_cs)):
        return (reverse(p_acc), reverse(doc_acc), synth_acc)
    else:
        c = head(tr_cs)
        traw = str(head(c))
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        tf = xar_trait_form_of(tkey, stbl)
        tname = xar_trait_pascal_in(traw, env, stbl, kw, lang)
        cargs = tail(c)
        targs = xar_render_type_list_in(cargs, lang, kw, env, stbl, None)
        assocs = (None if (tf is None) else xar_t15_assocs(tf))
        wname = ("__xar_w" + str(idx))
        aargs, synths = xar_t15_pjtr_dict_assocs(assocs, cargs, eq_cs, env, stbl, kw, lang, None, None)
        all_args = xar_append_fast(targs, aargs)
        op = ("[" if al_equal(lang, "py") else "<")
        cl = ("]" if al_equal(lang, "py") else ">")
        dty = (tname if (all_args is None) else (tname + op + string_join(all_args, ", ") + cl))
        param = (wname if al_equal(lang, "js") else (wname + ": " + dty))
        doc = ("@param {" + dty + "} " + wname)
        return xar_t15_pjtr_where_dicts(tail(tr_cs), eq_cs, al_wrap((idx + 1)), env, stbl, kw, lang, cons(param, p_acc), cons(doc, doc_acc), xar_t15_pjtr_dedup_add(synths, synth_acc))

# Build Rust `Elem = i64` equality bindings belonging to trait constraint `(Tr T1 ... Tn)`.
# local
def xar_t15_pjtr_rust_eq_binds(assocs, cargs, eq_cs, env, stbl, kw, acc):
    if (not pairp(assocs)):
        return reverse(acc)
    else:
        aname = head(tail(head(assocs)))
        eqty = xar_t15_pjtr_find_eq(cons(aname, cargs), eq_cs)
        return xar_t15_pjtr_rust_eq_binds(tail(assocs), cargs, eq_cs, env, stbl, kw, (
            cons(
                (xar_pascal_ident(string_downcase(str(aname)), kw) + " = " + xar_render_type_in(eqty, "rust", kw, env, xar_stbl_rust_dyn(stbl, "rust"))),
                acc
            )
            if al_truthy(eqty)
            else acc
        ))

# Build the Rust ` where ...` clause for `:where` trait and associated-type equality constraints.
# local
def xar_t15_pjtr_rust_where(tr_cs, eq_cs, env, stbl, kw, tpset, acc) -> str:
    if (not pairp(tr_cs)):
        if (acc is None):
            return ""
        else:
            return (" where " + string_join(reverse(acc), ", "))
    else:
        c = head(tr_cs)
        traw = str(head(c))
        tkey = xar_resolve_trait_key_env(traw, env, stbl)
        tf = xar_trait_form_of(tkey, stbl)
        tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust")
        cargs = tail(c)
        st_d = xar_stbl_rust_dyn(stbl, "rust")
        a0_raw = head(cargs)
        a0 = xar_render_type_in(a0_raw, "rust", kw, env, st_d)
        is_tv = (
            symbolp(a0_raw) and
            (al_bool((not (tpset is None))) and al_bool((string_downcase(str(a0_raw)) in tpset)))
        )
        rest_tys = xar_render_type_list_in(tail(cargs), "rust", kw, env, st_d, None)
        eq_binds = (
            None
            if (tf is None)
            else xar_t15_pjtr_rust_eq_binds(xar_t15_assocs(tf), cargs, eq_cs, env, stbl, kw, None)
        )
        targs = xar_append_fast(rest_tys, eq_binds)
        tapp = (tname if (targs is None) else (tname + "<" + string_join(targs, ", ") + ">"))
        pred = (a0 + ": " + tapp + (" + Clone" if al_truthy(is_tv) else ""))
        return xar_t15_pjtr_rust_where(tail(tr_cs), eq_cs, env, stbl, kw, tpset, cons(pred, acc))

# Append synthetic projection type parameters (`ElemC`) to an existing Python or TS generic header.
# local
def xar_t15_pjtr_append_tgen(tgen: str, synths, lang: str) -> str:
    if (synths is None):
        return tgen
    else:
        op = ("[" if al_equal(lang, "py") else "<")
        cl = ("]" if al_equal(lang, "py") else ">")
        extra = string_join(synths, ", ")
        if al_num_eq(al_len(tgen), 0):
            return (op + extra + cl)
        else:
            return (al_sub(tgen, 0, al_wrap((al_len(tgen) - 1))) + ", " + extra + cl)

# Prepend dictionary parameters `w-ps` before an existing rendered parameter list `pstr`.
def xar_t15_pjtr_prepend_params(w_ps, pstr: str) -> str:
    if (w_ps is None):
        return pstr
    else:
        ws = string_join(w_ps, ", ")
        if al_num_eq(al_len(pstr), 0):
            return ws
        else:
            return (ws + ", " + pstr)

# Return true when any parameter annotation in `params` uses a `(pair ...)` type.
# local
def xar_t15_pjtr_params_pair_p(params) -> bool:
    if (not pairp(params)):
        return None
    else:
        _s, has_ty, ty = xar_split_typed_item(head(params))
        if (al_truthy(has_ty) and
            pairp(ty) and
            symbolp(head(ty)) and
            al_equal(string_downcase(str(head(ty))), "pair")):
            return True
        else:
            return xar_t15_pjtr_params_pair_p(tail(params))

# Compute Wave-T15 `:where` additions for `xar-render-defun-env-ex`: updated generic parameter
# lists, leading dictionary parameters, JS JSDoc tags, Rust `where` clause, and param-typed `stbl`.
def xar_t15_pjtr_defun_where(hdr, params, env, stbl, lang: str, kw, tgen_py: str, tgen_ts: str, tpset):
    wcs = xar_t15_where(hdr)
    stbl2 = (
        xar_stbl_with_param_tys(stbl, params)
        if (al_equal(lang, "ts") or
            (not (wcs is None)) or
            (al_equal(lang, "rust") and (not (stbl is None)) and ("__in_trait_impl" in stbl)) or
            al_truthy(xar_t15_pjtr_params_pair_p(params)))
        else stbl
    )
    if (wcs is None):
        return (tgen_py, tgen_ts, None, None, "", stbl2)
    else:
        tr_cs, eq_cs = xar_t15_pjtr_split_where_cs(wcs, None, None)
        if al_equal(lang, "rust"):
            return (tgen_py, tgen_ts, None, None, xar_t15_pjtr_rust_where(tr_cs, eq_cs, env, stbl2, kw, tpset, None), stbl2)
        else:
            w_ps, w_docs, synths = xar_t15_pjtr_where_dicts(tr_cs, eq_cs, 0, env, stbl2, kw, lang, None, None, None)
            return (xar_t15_pjtr_append_tgen(tgen_py, synths, "py"), xar_t15_pjtr_append_tgen(tgen_ts, synths, "ts"), w_ps, (w_docs if (synths is None) else cons(("@template " + string_join(synths, ", ")), w_docs)), "", stbl2)

# Render a witness expression for Python, JS, or TS from a 6/7-slot T15 call metadata list.
def xar_t15_pjtr_witness_expr(meta, env, stbl, lang: str) -> str:
    trait = nth(0, meta)
    patterns = nth(1, meta)
    impl_types = nth(3, meta)
    dict_2 = nth(4, meta)
    if (not (dict_2 is None)):
        return str(dict_2)
    else:
        kw = xar_env_kw(env)
        wname = xar_t15_pjtr_witness_name(str(trait), patterns, env, stbl, kw, lang)
        if (impl_types is None):
            return wname
        elif al_equal(lang, "py"):
            return wname
        elif al_equal(lang, "js"):
            return (wname + "()")
        else:
            return (wname + "<" + string_join(xar_render_type_list_in(impl_types, "ts", kw, env, stbl, None), ", ") + ">()")

# Coerce Rust arguments for a T15 trait method call: `.to_string()` on string literals matching
# `String`, and `.clone()` only on bare bounded type-parameter identifiers (not projections).
# local
def xar_t15_pjtr_rust_call_args(raw_args, vals, is_scoped: bool, stbl, acc) -> XarStrlist:
    if (not pairp(vals)):
        return reverse(acc)
    else:
        v = head(vals)
        has_r = pairp(raw_args)
        r = (head(raw_args) if al_truthy(has_r) else None)
        rty = (xar_infer_arg_ty(r, stbl) if al_truthy(has_r) else None)
        tpset = xar_eff_tpset(None, stbl)
        is_tp = (
            symbolp(rty) and
            (al_bool((not (tpset is None))) and al_bool((string_downcase(str(rty)) in tpset)))
        )
        out = ((v + ".to_string()") if (al_truthy(has_r) and stringp(r)) else (("&" + v) if (al_truthy(is_scoped) and al_truthy(xar_ident_like_p(v)) and al_truthy(xar_ty_is_fn_p(rty))) else ((v + ".clone()") if (al_truthy(is_scoped) and al_truthy(xar_ident_like_p(v)) and al_truthy(is_tp)) else v)))
        return xar_t15_pjtr_rust_call_args((tail(raw_args) if al_truthy(has_r) else None), tail(vals), is_scoped, stbl, cons(out, acc))

# Render `(__xar_t15_call meta method arg...)` as `<Witness>.<method>(...)` in Py/JS/TS or
# `<SelfTy as Trait<...>>::<method>(...)` in Rust.
def xar_t15_pjtr_call(args, env, stbl, lang: str) -> str:
    meta = head(args)
    method = head(tail(args))
    margs = tail(tail(args))
    kw = xar_env_kw(env)
    mnm = xar_sanitize_ident(str(method), lang, kw)
    vals0 = xar_render_expr_list(margs, env, stbl, lang, None)
    if al_equal(lang, "rust"):
        trait = nth(0, meta)
        tuple_2 = nth(2, meta)
        is_scoped = al_bool((not (nth(4, meta) is None)))
        st_d = xar_stbl_rust_dyn(stbl, "rust")
        t0 = xar_render_type_in(head(tuple_2), "rust", kw, env, st_d)
        trest = xar_render_type_list_in(tail(tuple_2), "rust", kw, env, st_d, None)
        tname = xar_trait_pascal_in(str(trait), env, stbl, kw, "rust")
        tapp = (tname if (trest is None) else (tname + "<" + string_join(trest, ", ") + ">"))
        vals = xar_t15_pjtr_rust_call_args(margs, vals0, is_scoped, stbl, None)
        return xar_fmt_delim(
            ("<" + t0 + " as " + tapp + ">::" + mnm + "("),
            ")",
            vals,
            xar_lang_unit("rust"),
            None,
            100
        )
    else:
        wexpr = xar_t15_pjtr_witness_expr(meta, env, stbl, lang)
        return xar_fmt_delim((wexpr + "." + mnm + "("), ")", vals0, xar_lang_unit(lang), None, 100)

# Render `(__xar_t15_generic fn (meta...) arg...)` by injecting resolved witness expressions before
# the call's original arguments.
def xar_t15_pjtr_generic(args, env, stbl, lang: str) -> str:
    fn_sym = head(args)
    infos = head(tail(args))
    cargs = tail(tail(args))
    fn_str = xar_env_lookup_in_opt(str(fn_sym), env, stbl, lang, None)
    wstrs = xar_map_list(infos, (lambda m: xar_t15_pjtr_witness_expr(m, env, stbl, lang)))
    astrs = xar_render_expr_list(cargs, env, stbl, lang, None)
    return xar_fmt_delim((fn_str + "("), ")", xar_append_fast(wstrs, astrs), xar_lang_unit(lang), None, 100)

# Resolve a record type or alias to `(sorted-fields open-p row unique)` expanding aliases up to depth 8.
# local
def xar_t15_pjtr_rec_info(ty, env, stbl):
    rt = (xar_expand_ty_alias(ty, env, stbl, 8) if (al_truthy(stbl) and symbolp(ty)) else ty)
    return xar_t15_record_info(rt, env, stbl)

# Seed `:where`-constrained generic function names into `stbl` for Rust string-literal coercion.
def xar_t15_pjtr_seed_rust_stbl(forms, stbl):
    return xar_t15_pjtr_seed_rust_loop(forms, "", ({} if (stbl is None) else stbl))

# Walk top-level and module defs recording `__t15_wfn_<k>` for every `:where`-constrained function.
# local
def xar_t15_pjtr_seed_rust_loop(forms, scope: str, stbl):
    if (not pairp(forms)):
        return stbl
    else:
        f = head(forms)
        hn = (string_downcase(str(head(f))) if (pairp(f) and symbolp(head(f))) else "")
        st2 = ((
            lambda ns:
                xar_t15_pjtr_seed_rust_loop(tail(tail(f)), ns, stbl)
        )((
                string_downcase(str(head(tail(f))))
                if al_equal(scope, "")
                else (scope + "/" + string_downcase(str(head(tail(f)))))
            )) if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))) else ((
            lambda nm:
                (
                    lambda k:
                        map_put(stbl, ("__t15_wfn_" + k), True)
                )((nm if al_equal(scope, "") else (scope + "/" + nm)))
        )(string_downcase(str(head(head(tail(f)))))) if ((al_truthy(xar_str_eq2(hn, "def", "def-")) or
                al_truthy(xar_str_eq2(hn, "defun", "defun-local"))) and
            pairp(tail(tail(f))) and
            al_truthy(xar_fn_hdr_p(head(tail(f)))) and
            al_truthy(xar_t15_where(head(tail(f))))) else stbl))
        return xar_t15_pjtr_seed_rust_loop(tail(forms), scope, st2)

# Return true when `raw-hd` resolves to a `:where`-constrained generic function in `stbl`.
def xar_t15_pjtr_rust_where_fn_p(raw_hd: str, env, stbl) -> bool:
    if (stbl is None):
        return None
    else:
        low = string_downcase(raw_hd)
        cm = (None if (env is None) else xar_env_curmod(env))
        return (
            (al_bool((not (cm is None))) and al_bool((("__t15_wfn_" + cm + "/" + low) in stbl))) or
            al_bool((("__t15_wfn_" + low) in stbl))
        )

# Seed function parameter and return type annotations into `stbl` for TypeScript record-type
# inference across function calls and row-preserving updates.
def xar_t15_pjtr_seed_ts_stbl(forms, stbl):
    return xar_t15_pjtr_seed_ts_loop(forms, "", ({} if (stbl is None) else stbl))

# Walk top-level and inline-module definitions to record `__t15_fn_ret_<k>` and `__t15_fn_ps_<k>`.
# local
def xar_t15_pjtr_seed_ts_loop(forms, scope: str, stbl):
    if (not pairp(forms)):
        return stbl
    else:
        f = head(forms)
        hn = (string_downcase(str(head(f))) if (pairp(f) and symbolp(head(f))) else "")
        st2 = ((
            lambda ns:
                xar_t15_pjtr_seed_ts_loop(tail(tail(f)), ns, stbl)
        )((
                string_downcase(str(head(tail(f))))
                if al_equal(scope, "")
                else (scope + "/" + string_downcase(str(head(tail(f)))))
            )) if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))) else ((
            lambda hdr:
                (
                    lambda nm:
                        (
                            lambda k:
                                (
                                    lambda ps:
                                        (
                                            lambda rest:
                                                (
                                                    lambda rt:
                                                        (
                                                            map_put(map_put(stbl, ("__t15_fn_ret_" + k), rt), ("__t15_fn_ps_" + k), ps)
                                                            if al_truthy(rt)
                                                            else stbl
                                                        )
                                                )((
                                                        head(tail(rest))
                                                        if (pairp(rest) and al_eq(head(rest), sym("->")) and pairp(tail(rest)))
                                                        else None
                                                    ))
                                        )(tail(tail(tail(f))))
                                )(xar_map_list(
                                        xar_strip_rest_marker(nth(2, f), None),
                                        (lambda p: (lambda _n, _h, ty: ty)(*(xar_split_typed_item(p))))
                                    ))
                        )((nm if al_equal(scope, "") else (scope + "/" + nm)))
                )(string_downcase(str((head(hdr) if pairp(hdr) else hdr))))
        )(head(tail(f))) if ((al_truthy(xar_str_eq2(hn, "def", "def-")) or
                al_truthy(xar_str_eq2(hn, "defun", "defun-local"))) and
            pairp(tail(tail(f))) and
            al_truthy(xar_fn_hdr_p(head(tail(f))))) else stbl))
        return xar_t15_pjtr_seed_ts_loop(tail(forms), scope, st2)

# Track `let`/`let*`/`par-let` binding types in `stbl` for TypeScript (extending the Rust-only
# `xar-stbl-let-tys` helper so record-typed locals propagate to `(get ...)` call sites).
def xar_t15_pjtr_let_tys(stbl, bnds, is_star: bool, env, lang: str):
    if (al_equal(lang, "ts") and (not (stbl is None))):
        if al_truthy(is_star):
            return xar_t15_pjtr_letstar_tys_loop(bnds, env, stbl)
        else:
            vt = al_map_get_or(stbl, "__cur_var_tys", {})
            return map_put(stbl, "__cur_var_tys", xar_t15_pjtr_let_tys_loop(bnds, env, stbl, vt))
    else:
        return xar_stbl_let_tys(stbl, bnds, is_star, lang)

# Update `__cur_var_tys` in parallel for TS `let`/`par-let` bindings using record-aware inference.
# local
def xar_t15_pjtr_let_tys_loop(bnds, env, outer_stbl, acc):
    if (not pairp(bnds)):
        return acc
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ity = (ty if al_truthy(has_ty) else xar_t15_pjtr_infer_ty(rhs, env, outer_stbl))
        return xar_t15_pjtr_let_tys_loop(tail(bnds), env, outer_stbl, map_put(acc, string_downcase(str(sym_2)), ity))

# Update `__cur_var_tys` sequentially for TS `let*` bindings using record-aware inference.
# local
def xar_t15_pjtr_letstar_tys_loop(bnds, env, stbl):
    if (not pairp(bnds)):
        return stbl
    else:
        b = head(bnds)
        lhs = (head(b) if pairp(b) else b)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        sym_2, has_ty, ty = xar_split_let_lhs(lhs)
        ity = (ty if al_truthy(has_ty) else xar_t15_pjtr_infer_ty(rhs, env, stbl))
        vt = al_map_get_or(stbl, "__cur_var_tys", {})
        st2 = map_put(stbl, "__cur_var_tys", map_put(vt, string_downcase(str(sym_2)), ity))
        return xar_t15_pjtr_letstar_tys_loop(tail(bnds), env, st2)

# Track `mv-let`/`bind` binding types in `stbl` for TypeScript alongside Rust.
def xar_t15_pjtr_mvlet_tys(stbl, vars, prod, lang: str):
    if (al_equal(lang, "ts") and (not (stbl is None)) and al_truthy(xar_proper_list_p(vars))):
        vals = (tail(prod) if (pairp(prod) and symbolp(head(prod)) and al_equal(string_downcase(str(head(prod))), "values")) else ([prod] if (pairp(vars) and (tail(vars) is None)) else None))
        vt = al_map_get_or(stbl, "__cur_var_tys", {})
        return map_put(stbl, "__cur_var_tys", xar_stbl_mvlet_tys_loop(vars, vals, stbl, vt))
    else:
        return xar_stbl_mvlet_tys(stbl, vars, prod, lang)

# Track lambda parameter types in `stbl` for TypeScript alongside Rust.
def xar_t15_pjtr_lambda_tys(stbl, params, lang: str):
    if (al_equal(lang, "ts") and (not (stbl is None))):
        return xar_stbl_with_param_tys(stbl, params)
    else:
        return xar_stbl_lambda_tys(stbl, params, lang)

# Match a row-polymorphic function return against an actual argument sharing the same row variable.
# local
def xar_t15_pjtr_row_ret(rty, formal_ps, actual_args, env, stbl):
    rinfo = xar_t15_pjtr_rec_info(rty, env, stbl)
    if (al_truthy(rinfo) and al_truthy(nth(2, rinfo))):
        rv = string_downcase(str(nth(2, rinfo)))
        return xar_t15_pjtr_row_ret_loop(formal_ps, actual_args, rv, rty, env, stbl)
    else:
        return rty

# Scan formal/actual parameter pairs to inherit a concrete record type when row variables match.
# local
def xar_t15_pjtr_row_ret_loop(fps, args, rv: str, fallback, env, stbl):
    if ((not pairp(fps)) or (not pairp(args))):
        return fallback
    else:
        pinfo = xar_t15_pjtr_rec_info(head(fps), env, stbl)
        if (al_truthy(pinfo) and
            al_truthy(nth(2, pinfo)) and
            al_equal(string_downcase(str(nth(2, pinfo))), rv)):
            aty = xar_t15_pjtr_infer_ty(head(args), env, stbl)
            if (al_truthy(aty) and al_truthy(xar_t15_pjtr_rec_info(aty, env, stbl))):
                return aty
            else:
                return fallback
        else:
            return xar_t15_pjtr_row_ret_loop(tail(fps), tail(args), rv, fallback, env, stbl)

# Infer the raw Alien type of an expression for TS record accessor dispatch, handling variables,
# seeded function returns, row-preserving calls, `put`/`del`, nested `get`, and `if`/`progn`.
# local
def xar_t15_pjtr_infer_ty(e, env, stbl):
    if (stbl is None):
        return None
    elif (pairp(e) and symbolp(head(e))):
        hn = string_downcase(str(head(e)))
        args = tail(e)
        if al_equal(hn, "__xar_t15_call"):
            return nth(5, head(tail(e)))
        elif ((al_truthy(xar_str_eq2(hn, "put", "map-put")) or al_truthy(xar_str_eq2(hn, "del", "map-del"))) and
            pairp(args)):
            return xar_t15_pjtr_infer_ty(head(args), env, stbl)
        elif (al_truthy(xar_str_eq2(hn, "get", "map-get")) and pairp(args) and pairp(tail(args))):
            mty = xar_t15_pjtr_infer_ty(head(args), env, stbl)
            info = (xar_t15_pjtr_rec_info(mty, env, stbl) if al_truthy(mty) else None)
            k = head(tail(args))
            if (al_truthy(info) and
                pairp(k) and
                al_eq(head(k), sym("quote")) and
                pairp(tail(k)) and
                symbolp(head(tail(k)))):
                fld = xar_t15_record_field(info, head(tail(k)))
                if al_truthy(fld):
                    return xar_t15_record_field_type(fld)
                else:
                    return None
            else:
                return None
        elif (al_equal(hn, "if") and pairp(args) and pairp(tail(args))):
            return al_or(
                xar_t15_pjtr_infer_ty(head(tail(args)), env, stbl),
                lambda: (xar_t15_pjtr_infer_ty(head(tail(tail(args))), env, stbl) if pairp(tail(tail(args))) else None)
            )
        elif (al_equal(hn, "progn") and pairp(args)):
            return xar_t15_pjtr_infer_ty(xar_list_last(args), env, stbl)
        else:
            cm = (None if (env is None) else xar_env_curmod(env))
            k1 = (hn if (cm is None) else (cm + "/" + hn))
            rt = al_or(stbl.get(("__t15_fn_ret_" + k1)), lambda: stbl.get(("__t15_fn_ret_" + hn)))
            ps = al_or(stbl.get(("__t15_fn_ps_" + k1)), lambda: stbl.get(("__t15_fn_ps_" + hn)))
            if al_truthy(rt):
                return xar_t15_pjtr_row_ret(rt, ps, args, env, stbl)
            else:
                return xar_t15_infer(e, stbl)
    else:
        return xar_t15_infer(e, stbl)

# Deterministic 8-hex FNV-1a hash used to name inline TS record accessors without collisions.
# local
def xar_t15_pjtr_fnv_loop(s: str, i: int, n: int, h: int) -> int:
    if (i >= n):
        return h
    else:
        return xar_t15_pjtr_fnv_loop(s, al_wrap((i + 1)), n, (al_wrap(((h ^ al_at(s, i)) * 16777619)) & 4294967295))

# Format one 4-bit nibble as a lowercase hex digit.
# local
def xar_t15_pjtr_hex1(d: int) -> str:
    return al_sub("0123456789abcdef", d, al_wrap((d + 1)))

# Convert a 32-bit hash integer into an 8-character lowercase hex string.
# local
def xar_t15_pjtr_hex8(h: int, k: int, acc) -> str:
    if (k <= 0):
        return bytes_concat(acc)
    else:
        return xar_t15_pjtr_hex8((h >> 4), al_wrap((k - 1)), cons(xar_t15_pjtr_hex1((h & 15)), acc))

# Compute an 8-character lowercase hex digest for `s`.
# local
def xar_t15_pjtr_hash8(s: str) -> str:
    return xar_t15_pjtr_hex8(xar_t15_pjtr_fnv_loop(s, 0, al_len(s), 2166136261), 8, None)

# Test whether a raw type expression mentions any active generic type variable in `tpset`.
# local
def xar_t15_pjtr_has_tvar_p(ty, tpset) -> bool:
    if (tpset is None):
        return None
    elif symbolp(ty):
        return al_bool((string_downcase(str(ty)) in tpset))
    elif pairp(ty):
        return al_or(
            xar_t15_pjtr_has_tvar_p(head(ty), tpset),
            lambda: xar_t15_pjtr_has_tvar_p(tail(ty), tpset)
        )
    else:
        return None

# Build the TS typed record accessor descriptor `#(inline-p name rec-ts key-str ret-ts nullable-p)`
# for a `(get r ':k)` call, or `nil` when `r` is not a statically known record with declared `:k`.
# local
def xar_t15_pjtr_ts_get_spec(args, env, stbl):
    if (not (pairp(args) and pairp(tail(args)))):
        return None
    else:
        karg = head(tail(args))
        if (not (pairp(karg) and
            al_eq(head(karg), sym("quote")) and
            pairp(tail(karg)) and
            symbolp(head(tail(karg))) and
            al_truthy(string_eq_at(str(head(tail(karg))), 0, ":")))):
            return None
        else:
            mty = xar_t15_pjtr_infer_ty(head(args), env, stbl)
            info = (xar_t15_pjtr_rec_info(mty, env, stbl) if al_truthy(mty) else None)
            ksym = head(tail(karg))
            fld = (xar_t15_record_field(info, ksym) if al_truthy(info) else None)
            if (fld is None):
                return None
            else:
                kw = xar_env_kw(env)
                kstr = str(ksym)
                klow = string_downcase(kstr)
                kstem0 = xar_pascal_ident(al_sub(kstr, 1, al_len(kstr)), kw)
                kcoll = xar_t15_kstem_coll_p(head(info), klow, kstem0, kw)
                kstem = ((kstem0 + "_" + al_sub(xar_t15_pjtr_hash8(klow), 0, 4)) if al_truthy(kcoll) else kstem0)
                fty = xar_t15_record_field_type(fld)
                opt = xar_t15_record_optional_p(fld)
                is_null = (opt if al_truthy(opt) else xar_ty_opt_p(fty))
                rt0 = xar_render_type_in(fty, "ts", kw, env, stbl)
                ret_ts = (
                    (
                        ("(" + rt0 + ") | null")
                        if (al_truthy(xar_str_contains_p(rt0, "=>")) and (not al_truthy(xar_paren_wrapped_p(rt0))))
                        else (rt0 + " | null")
                    )
                    if (al_truthy(opt) and (not al_truthy(xar_ty_opt_p(fty))))
                    else rt0
                )
                in_mod = al_bool((not (xar_env_curmod(env) is None)))
                rec_ts = (
                    xar_render_type_in(mty, "ts", kw, env, stbl)
                    if (symbolp(mty) and (not al_truthy(in_mod)))
                    else xar_t15_render_record(mty, "ts", kw, env, stbl, None)
                )
                tpset = xar_eff_tpset(None, stbl)
                is_gen = al_or(xar_t15_pjtr_has_tvar_p(fty, tpset), lambda: xar_t15_pjtr_has_tvar_p(mty, tpset))
                nm0 = (
                    (xar_sanitize_ident(str(mty), "ts", kw) + "Get" + kstem)
                    if (symbolp(mty) and (not al_truthy(in_mod)))
                    else ("alRec" + xar_t15_pjtr_hash8((rec_ts + "|" + klow + "|" + ret_ts)) + "Get" + kstem)
                )
                nm = xar_t11_fresh(nm0, stbl)
                return [is_gen, nm, rec_ts, kstr, ret_ts, is_null]

# Render `(car x)` or `(cdr x)` using tuple indexing (`.0`/`.1` in Rust, `[0]`/`[1]` in Py/JS/TS)
# when `x` is statically typed as `(pair ...)`, preserving legacy `head(...)`/`tail(...)` otherwise.
def xar_t15_pjtr_render_carcdr(hn: str, arg, env, stbl, lang: str) -> str:
    e = xar_render_expr(arg, env, stbl, lang)
    ty = xar_infer_arg_ty(arg, stbl)
    is_pair = (pairp(ty) and (symbolp(head(ty)) and al_equal(string_downcase(str(head(ty))), "pair")))
    if (al_truthy(is_pair) and al_equal(lang, "rust")):
        return (xar_wrap_recv(e) + (".0" if al_equal(hn, "car") else ".1"))
    elif al_truthy(is_pair):
        return (xar_wrap_recv(e) + ("[0]" if al_equal(hn, "car") else "[1]"))
    else:
        return (("head(" if al_equal(hn, "car") else "tail(") + e + ")")

# Render `(get m k)` / `(map-get m k)` across Python, JS, TypeScript, and Rust: TypeScript routes
# statically known record reads through typed accessors, and JS/TS normalize missing keys to `null`.
def xar_t15_pjtr_render_get(args, env, stbl, lang: str) -> str:
    spec = (xar_t15_pjtr_ts_get_spec(args, env, stbl) if al_equal(lang, "ts") else None)
    if (not (spec is None)):
        mstr = xar_render_expr(head(args), env, stbl, "ts")
        if al_truthy(al_at(spec, 0)):
            acc_expr = (xar_wrap_recv(mstr) + ".get(sym(" + xar_escape_str(al_at(spec, 3)) + "))")
            if al_truthy(al_at(spec, 5)):
                return ("((" + acc_expr + " ?? null) as " + al_at(spec, 4) + ")")
            else:
                return ("(" + acc_expr + " as " + al_at(spec, 4) + ")")
        else:
            return (al_at(spec, 1) + "(" + mstr + ")")
    elif al_truthy(xar_str_eq2(lang, "js", "ts")):
        return ("(" + xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang)) + ".get(" + xar_render_expr(head(tail(args)), env, stbl, lang) + ") ?? null)")
    else:
        return (xar_wrap_recv(xar_render_expr(head(args), env, stbl, lang)) + ".get(" + xar_render_expr(head(tail(args)), env, stbl, lang) + ")")

# Emit one TypeScript typed record accessor function from its descriptor vector.
# local
def xar_t15_pjtr_fmt_ts_accessor(spec: list[Any]) -> str:
    nm = al_at(spec, 1)
    rec_ts = al_at(spec, 2)
    kstr = al_at(spec, 3)
    ret_ts = al_at(spec, 4)
    is_null = al_at(spec, 5)
    get_e = ("r.get(sym(" + xar_escape_str(kstr) + "))")
    body = (("(" + get_e + " ?? null) as " + ret_ts) if al_truthy(is_null) else (get_e + " as " + ret_ts))
    return ("function " + nm + "(r: " + rec_ts + "): " + ret_ts + " {\n  return " + body + ";\n}\n\n")

# Walk a list of expressions collecting deduplicated TS typed record accessor descriptors.
# local
def xar_t15_pjtr_ts_collect_list(xs, env, stbl, seen, acc):
    if (not pairp(xs)):
        return (seen, acc)
    else:
        s1, a1 = xar_t15_pjtr_ts_collect_expr(head(xs), env, stbl, seen, acc)
        return xar_t15_pjtr_ts_collect_list(tail(xs), env, stbl, s1, a1)

# Walk `let` / `let*` / `par-let` binding initializers while updating `stbl` identically to rendering.
# local
def xar_t15_pjtr_ts_collect_let(bnds, is_star: bool, env, outer, cur, seen, acc):
    if (not pairp(bnds)):
        return (cur, seen, acc)
    else:
        b = head(bnds)
        rhs = (head(tail(b)) if (pairp(b) and pairp(tail(b))) else None)
        eval_st = (cur if al_truthy(is_star) else outer)
        s1, a1 = xar_t15_pjtr_ts_collect_expr(rhs, env, eval_st, seen, acc)
        cur2 = xar_t15_pjtr_let_tys(cur, [b], True, env, "ts")
        return xar_t15_pjtr_ts_collect_let(tail(bnds), is_star, env, outer, cur2, s1, a1)

# Walk `cond` / `case` / `match` clauses collecting TS record accessors from guards and bodies.
# local
def xar_t15_pjtr_ts_collect_clauses(cls, is_cond: bool, env, stbl, seen, acc):
    if (not pairp(cls)):
        return (seen, acc)
    else:
        c = head(cls)
        if (not pairp(c)):
            return xar_t15_pjtr_ts_collect_clauses(tail(cls), is_cond, env, stbl, seen, acc)
        else:
            s1, a1 = (
    xar_t15_pjtr_ts_collect_expr(head(c), env, stbl, seen, acc)
    if al_truthy(is_cond)
    else (seen, acc)
)
            s2, a2 = xar_t15_pjtr_ts_collect_list(tail(c), env, stbl, s1, a1)
            return xar_t15_pjtr_ts_collect_clauses(tail(cls), is_cond, env, stbl, s2, a2)

# Collect TS record accessor descriptors from one expression AST, matching `xar-t15-pjtr-render-get`.
# local
def xar_t15_pjtr_ts_collect_expr(e, env, stbl, seen, acc):
    if ((not pairp(e)) or (not symbolp(head(e)))):
        if pairp(e):
            return xar_t15_pjtr_ts_collect_list(e, env, stbl, seen, acc)
        else:
            return (seen, acc)
    else:
        hn = string_downcase(str(head(e)))
        args = tail(e)
        if al_truthy(xar_str_eq2(hn, "quote", "quasiquote")):
            return (seen, acc)
        elif (al_truthy(xar_str_eq2(hn, "get", "map-get")) and al_num_eq(xar_proper_list_len(args), 2)):
            spec = xar_t15_pjtr_ts_get_spec(args, env, stbl)
            add = (
                (al_bool((not al_truthy(al_at(spec, 0)))) and al_bool((not (al_at(spec, 1) in seen))))
                if al_truthy(spec)
                else None
            )
            s1 = (map_put(seen, al_at(spec, 1), True) if al_truthy(add) else seen)
            a1 = (cons(spec, acc) if al_truthy(add) else acc)
            return xar_t15_pjtr_ts_collect_list(args, env, stbl, s1, a1)
        elif ((al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")) and pairp(args)):
            st2, s1, a1 = xar_t15_pjtr_ts_collect_let(head(args), al_equal(hn, "let*"), env, stbl, stbl, seen, acc)
            return xar_t15_pjtr_ts_collect_list(tail(args), env, st2, s1, a1)
        elif (al_truthy(xar_str_eq2(hn, "bind", "mv-let")) and pairp(args) and pairp(tail(args))):
            s1, a1 = xar_t15_pjtr_ts_collect_expr(head(tail(args)), env, stbl, seen, acc)
            st2 = xar_t15_pjtr_mvlet_tys(stbl, head(args), head(tail(args)), "ts")
            return xar_t15_pjtr_ts_collect_list(tail(tail(args)), env, st2, s1, a1)
        elif (al_truthy(xar_str_eq2(hn, "lambda", "fn")) and pairp(args)):
            st2 = xar_t15_pjtr_lambda_tys(stbl, head(args), "ts")
            return xar_t15_pjtr_ts_collect_list(tail(args), env, st2, seen, acc)
        elif al_equal(hn, "cond"):
            return xar_t15_pjtr_ts_collect_clauses(args, True, env, stbl, seen, acc)
        elif (al_truthy(xar_str_eq2(hn, "case", "match")) and pairp(args)):
            s1, a1 = xar_t15_pjtr_ts_collect_expr(head(args), env, stbl, seen, acc)
            return xar_t15_pjtr_ts_collect_clauses(tail(args), None, env, stbl, s1, a1)
        elif al_equal(hn, "__xar_t15_call"):
            return xar_t15_pjtr_ts_collect_list(tail(tail(args)), env, stbl, seen, acc)
        elif al_equal(hn, "__xar_t15_generic"):
            return xar_t15_pjtr_ts_collect_list(tail(tail(args)), env, stbl, seen, acc)
        else:
            return xar_t15_pjtr_ts_collect_list(args, env, stbl, seen, acc)

# Collect TS record accessors from one `def`/`def-`/`defun`/`defun-local` body under its param types.
# local
def xar_t15_pjtr_ts_collect_def(f, env, stbl, seen, acc):
    _fs, _fr, tparams0 = xar_split_fn_hdr(head(tail(f)))
    tparams, _ev = xar_partition_tparams(tparams0)
    _tvs, tpset = xar_disambig_tparams(tparams, xar_env_kw(env), None)
    st1 = xar_stbl_with_param_tys(xar_stbl_with_tpset(stbl, tpset), nth(2, f))
    rest = tail(tail(tail(f)))
    body = (
        tail(tail(rest))
        if (pairp(rest) and al_eq(head(rest), sym("->")) and pairp(tail(rest)))
        else rest
    )
    return xar_t15_pjtr_ts_collect_list(body, env, st1, seen, acc)

# Collect TS record accessors across top-level forms, inline modules, and impl member bodies.
# local
def xar_t15_pjtr_ts_collect_forms(forms, env, stbl, seen, acc):
    if (not pairp(forms)):
        return (seen, acc)
    else:
        f = head(forms)
        hn = (string_downcase(str(head(f))) if (pairp(f) and symbolp(head(f))) else "")
        s1, a1 = ((
    lambda cm:
        (
            lambda nm:
                (
                    lambda nmod:
                        (
                            lambda menv:
                                xar_t15_pjtr_ts_collect_forms(tail(tail(f)), menv, stbl, seen, acc)
                        )(xar_env_with_mod(env, nmod, xar_env_aliases(env), xar_env_unqual(env)))
                )((nm if (cm is None) else (cm + "/" + nm)))
        )(string_downcase(str(head(tail(f)))))
)(xar_env_curmod(env)) if (al_equal(hn, "module") and pairp(tail(f)) and symbolp(head(tail(f)))) else (xar_t15_pjtr_ts_collect_def(f, env, stbl, seen, acc) if ((al_truthy(xar_str_eq2(hn, "def", "def-")) or
        al_truthy(xar_str_eq2(hn, "defun", "defun-local"))) and
    pairp(tail(tail(f))) and
    al_truthy(xar_fn_hdr_p(head(tail(f))))) else (xar_t15_pjtr_ts_collect_forms(xar_impl_members(f), env, stbl, seen, acc) if al_truthy(xar_impl_form_p(f)) else ((seen, acc) if (al_truthy(xar_trait_form_p(f)) or
    al_truthy(xar_str_eq2(hn, "struct", "defstruct")) or
    al_truthy(xar_str_eq2(hn, "data", "type")) or
    al_truthy(xar_str_eq2(hn, "import", "export"))) else xar_t15_pjtr_ts_collect_expr(f, env, stbl, seen, acc)))))
        return xar_t15_pjtr_ts_collect_forms(tail(forms), env, stbl, s1, a1)

# Emit all deduplicated TypeScript typed record accessor functions needed by `forms`.
def xar_t15_pjtr_ts_accessors(forms, env, stbl) -> str:
    _seen, specs = xar_t15_pjtr_ts_collect_forms(forms, env, stbl, {}, None)
    if (specs is None):
        return ""
    else:
        return bytes_concat(xar_map_list(reverse(specs), xar_t15_pjtr_fmt_ts_accessor))

# Scan `body` for `Protocol[...]` clauses and collect the distinct TypeVar names they reference.
# local
def xar_t15_pjtr_py_proto_tvars_loop(body: str, pos: int, acc):
    i = string_find(body, "Protocol[", pos)
    if (i < 0):
        return acc
    else:
        j = string_find(body, "]", al_wrap((i + 9)))
        if (j < 0):
            return acc
        else:
            inner = al_sub(body, al_wrap((i + 9)), j)
            parts = xar_t15_pjtr_split_csv(inner, 0, al_len(inner), 0, None)
            return xar_t15_pjtr_py_proto_tvars_loop(body, al_wrap((j + 1)), xar_t15_pjtr_dedup_add(parts, acc))

# Strip leading ASCII whitespace from `s` so comma-separated Python TypeVar names never start with spaces.
# local
def xar_t15_pjtr_ltrim(s: str, i: int, n: int) -> str:
    if (i >= n):
        return ""
    elif (al_at(s, i) <= 32):
        return xar_t15_pjtr_ltrim(s, al_wrap((i + 1)), n)
    else:
        return al_sub(s, i, n)

# Split a comma-separated identifier list (`"A, B, Elem"`) trimming spaces around each entry.
# local
def xar_t15_pjtr_split_csv(s: str, i: int, n: int, st: int, acc):
    if (i >= n):
        tok = xar_trim(xar_t15_pjtr_ltrim(al_sub(s, st, n), 0, al_wrap((n - st))))
        return reverse((cons(tok, acc) if (al_len(tok) > 0) else acc))
    elif al_num_eq(al_at(s, i), 44):
        tok = xar_trim(xar_t15_pjtr_ltrim(al_sub(s, st, i), 0, al_wrap((i - st))))
        return xar_t15_pjtr_split_csv(s, al_wrap((i + 1)), n, al_wrap((i + 1)), (cons(tok, acc) if (al_len(tok) > 0) else acc))
    else:
        return xar_t15_pjtr_split_csv(s, al_wrap((i + 1)), n, st, acc)

# Emit Python `TypeVar`, `Annotated`, `Any`, and T15 helpers only when referenced in `body`.
# local
def xar_t15_pjtr_prelude_py(body: str) -> str:
    tvs = xar_t15_pjtr_py_proto_tvars_loop(body, 0, None)
    has_rec = xar_str_contains_p(body, "Annotated[dict[")
    has_t15 = (
        True
        if (not (tvs is None))
        else (has_rec if al_truthy(has_rec) else xar_str_contains_p(body, "__xar_w0"))
    )
    tv_s = (
        ""
        if (tvs is None)
        else ("from typing import TypeVar\n" + bytes_concat(xar_map_list(tvs, (lambda v: (v + " = TypeVar(\"" + v + "\")\n")))))
    )
    ann_s = ("from typing import Annotated, Any\n" if al_truthy(has_rec) else "")
    mput = (
        "def map_put(m, k, v): return {**m, k: v}\n"
        if (al_truthy(has_rec) and
            al_truthy(xar_str_contains_p(body, "map_put(")) and
            (not al_truthy(xar_str_contains_p(body, "def map_put("))))
        else ""
    )
    mdel = (
        "def map_del(m, k): return {kk: vv for kk, vv in m.items() if kk != k}\n"
        if (al_truthy(has_rec) and
            al_truthy(xar_str_contains_p(body, "map_del(")) and
            (not al_truthy(xar_str_contains_p(body, "def map_del("))))
        else ""
    )
    cons_s = (
        "def cons(a, b): return (a, b)\n"
        if (al_truthy(has_t15) and
            al_truthy(xar_str_contains_p(body, "cons(")) and
            (not al_truthy(xar_str_contains_p(body, "def cons("))))
        else ""
    )
    return (tv_s + ann_s + mput + mdel + cons_s)

# Emit TS `AlRecord<T>` alias and JS/TS T15 record/pair helpers only when referenced.
# local
def xar_t15_pjtr_prelude_jsts(body: str, is_ts: bool) -> str:
    has_alrec = (xar_str_contains_p(body, "AlRecord<") if al_truthy(is_ts) else None)
    has_rec = (
        has_alrec
        if al_truthy(has_alrec)
        else al_or(
            (xar_str_contains_p(body, "ReadonlyMap<unknown, unknown>") if al_truthy(is_ts) else None),
            lambda: (xar_str_contains_p(body, "Map<symbol, *>") if (not al_truthy(is_ts)) else None)
        )
    )
    has_t15 = (
        has_rec
        if al_truthy(has_rec)
        else al_or(
            xar_str_contains_p(body, "__xar_w0"),
            lambda: al_or(
                xar_str_contains_p(body, "Object.freeze({"),
                lambda: xar_str_contains_p(body, "export const ")
            )
        )
    )
    alrec_s = ("type AlRecord<T> = ReadonlyMap<symbol, T[keyof T]>;\n" if al_truthy(has_alrec) else "")
    a = (": any" if al_truthy(is_ts) else "")
    mput = (
        ("function mapPut(m" + a + ", k" + a + ", v" + a + ")" + a + " { const out = new Map(m); out.set(k, v); return out; }\n")
        if (al_truthy(has_rec) and
            al_truthy(xar_str_contains_p(body, "mapPut(")) and
            (not al_truthy(xar_str_contains_p(body, "function mapPut("))))
        else ""
    )
    mdel = (
        ("function mapDel(m" + a + ", k" + a + ")" + a + " { const out = new Map(m); out.delete(k); return out; }\n")
        if (al_truthy(has_rec) and
            al_truthy(xar_str_contains_p(body, "mapDel(")) and
            (not al_truthy(xar_str_contains_p(body, "function mapDel("))))
        else ""
    )
    cons_s = (
        (
            "function cons<A, B>(a: A, b: B): [A, B] { return [a, b]; }\n"
            if al_truthy(is_ts)
            else "function cons(a, b) { return [a, b]; }\n"
        )
        if (al_truthy(has_t15) and
            al_truthy(xar_str_contains_p(body, "cons(")) and
            (not al_truthy(xar_str_contains_p(body, "function cons"))))
        else ""
    )
    return (alrec_s + mput + mdel + cons_s)

# Emit Rust T15 `cons` and `concat` helpers only when T15 traits/impls reference them.
# local
def xar_t15_pjtr_prelude_rust(body: str) -> str:
    has_t15 = al_or(
        xar_str_contains_p(body, " where "),
        lambda: al_or(xar_str_contains_p(body, "> for "), lambda: xar_str_contains_p(body, ">::"))
    )
    cons_s = (
        "fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }\n"
        if (al_truthy(has_t15) and
            al_truthy(xar_str_contains_p(body, "cons(")) and
            (not al_truthy(xar_str_contains_p(body, "fn cons"))))
        else ""
    )
    cat_s = (
        "fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!(\"{}{}\", a.as_ref(), b.as_ref()) }\n"
        if (al_truthy(has_t15) and
            al_truthy(xar_str_contains_p(body, "concat(")) and
            (not al_truthy(xar_str_contains_p(body, "fn concat"))))
        else ""
    )
    return (cons_s + cat_s)

# Emit Wave-T15 target prelude additions needed by `body` (`AlRecord<T>`, Python `TypeVar`/`Annotated`/`Any`).
def xar_t15_pjtr_prelude(body: str, lang: str) -> str:
    if al_equal(lang, "py"):
        return xar_t15_pjtr_prelude_py(body)
    elif al_equal(lang, "ts"):
        return xar_t15_pjtr_prelude_jsts(body, True)
    elif al_equal(lang, "js"):
        return xar_t15_pjtr_prelude_jsts(body, None)
    elif al_equal(lang, "rust"):
        return xar_t15_pjtr_prelude_rust(body)
    else:
        return ""

# Format wrapped `(record ...)` / `(!record ...)` items with one field per line, keeping `&open [r]` together at the end.
# local
def xar_t15_compact_record_items(items, col: int, sep: str, acc) -> str:
    if (items is None):
        return bytes_concat(reverse(acc))
    elif (al_eq(head(items), sym("&open")) and pairp(tail(items))):
        return bytes_concat(reverse(cons((sep + "&open " + xar_fmt_compact_flat(head(tail(items)))), acc)))
    else:
        return xar_t15_compact_record_items(tail(items), col, sep, cons(xar_fmt_compact_node(head(items), col), cons(sep, acc)))

# Emit the generic Go `alNarrow[T]` helper for typed record field reads and optional pointer wrapping.
# local
def xar_t15_go_prelude_narrow(used: dict[Any, Any]) -> str:
    return xar_cge_m_prelude(
        used,
        "alNarrow"(
            "func alNarrow[T any](x any) T {\n",
            "\tvar zero T\n",
            "\tif x == nil { return zero }\n",
            "\tif v, ok := x.(T); ok { return v }\n",
            "\tswitch any(zero).(type) {\n",
            "\tcase int64:\n",
            "\t\tif n, ok := x.(int); ok { return any(int64(n)).(T) }\n",
            "\t\tif p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }\n",
            "\tcase *int64:\n",
            "\t\tswitch n := x.(type) {\n",
            "\t\tcase int64: return any(&n).(T)\n",
            "\t\tcase int: v := int64(n); return any(&v).(T)\n",
            "\t\t}\n",
            "\tcase *string:\n",
            "\t\tif s, ok := x.(string); ok { return any(&s).(T) }\n",
            "\tcase *bool:\n",
            "\t\tif b, ok := x.(bool); ok { return any(&b).(T) }\n",
            "\tcase *float64:\n",
            "\t\tif f, ok := x.(float64); ok { return any(&f).(T) }\n",
            "\t}\n",
            "\treturn x.(T)\n",
            "}\n"
        ),
        "alSliceHeadOpt"(
            "func alSliceHeadOpt[T any](xs []T) *T {\n",
            "\tif len(xs) == 0 { return nil }\n",
            "\tv := xs[0]\n",
            "\treturn &v\n",
            "}\n"
        )
    )

