# [Alien pure view (python) | 17 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Classify effect arguments without mistaking !vec-style target types for effects.
def xao_t18b_eff_token_p(x) -> bool:
    return (
        True
        if (symbolp(x) and al_equal(string_downcase(str(x)), "!pure"))
        else al_or(xao_valid_cap_sym_p(x), lambda: xao_eparam_sym_p(x))
    )

# Recognize a non-empty grouped effect specification without treating a type application as an effect.
def xao_t18b_eff_arg_p(x) -> bool:
    return al_or(
        xao_t18b_eff_token_p(x),
        lambda: (xao_proper_list_all_p(x, xao_t18b_eff_token_p) if pairp(x) else None)
    )

# Check a trailing effect argument list once type positions have ended.
def xao_t18b_eff_tail_p(xs) -> bool:
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif ((head(xs) is None) or al_truthy(xao_t18b_eff_arg_p(head(xs)))):
        return xao_t18b_eff_tail_p(tail(xs))
    else:
        return None

# Check the type sequence and optional effect tail of a trait constraint or impl application.
def xao_t18b_trait_args_ok_p(xs, valid_type, have_type: bool) -> bool:
    if (xs is None):
        return have_type
    elif (not pairp(xs)):
        return None
    elif ((head(xs) is None) or al_truthy(xao_t18b_eff_arg_p(head(xs)))):
        return (xao_t18b_eff_tail_p(xs) if al_truthy(have_type) else None)
    elif al_truthy(valid_type(head(xs))):
        return xao_t18b_trait_args_ok_p(tail(xs), valid_type, True)
    else:
        return None

# Check trait header entries without widening associated-type bounds to accept effect parameters.
def xao_t18b_trait_params_ok_p(xs, seen: XaoStrSet, have_type: bool) -> bool:
    if (xs is None):
        return have_type
    elif (not pairp(xs)):
        return None
    else:
        x = head(xs)
        is_type = xao_t15_tvar_p(x)
        name = (string_downcase(str(x)) if symbolp(x) else "")
        return (
            (
                (
                    xao_t18b_trait_params_ok_p(tail(xs), map_put(seen, name, True), (have_type if al_truthy(have_type) else is_type))
                    if (not (name in seen))
                    else None
                )
                if (not al_equal(name, "!unique"))
                else None
            )
            if al_truthy((is_type if al_truthy(is_type) else xao_eparam_sym_p(x)))
            else None
        )

# Record whether any top-level trait header entries represent an effect parameter or binding.
def xao_t18b_has_effect_p(xs) -> bool:
    return (
        (
            True
            if (head(xs) is None)
            else al_or(xao_t18b_eff_arg_p(head(xs)), lambda: xao_t18b_has_effect_p(tail(xs)))
        )
        if pairp(xs)
        else None
    )

# Put effect-trait metadata beside operator-shadow information, under a non-user type name.
# local
def xao_t18b_trait_key(name) -> str:
    low = string_downcase(str(name))
    base = xao_t15_name_tail(low, 0, 0)
    return string_to_symbol((al_sub(low, 0, al_wrap((al_len(low) - al_len(base)))) + " xao:effect-trait:" + base))

# Track local effect traits so impls that omit their pure bindings also pass through untouched.
def xao_t18b_shadow_trait(f, acc: XaoUniqShadowSet) -> XaoUniqShadowSet:
    hdr = head(tail(f))
    if (pairp(hdr) and al_truthy(xao_t18b_has_effect_p(tail(hdr)))):
        return map_put(acc, xao_t18b_trait_key(head(hdr)), sym("type"))
    else:
        return acc

# Preserve effect-aware impls as source forms without changing the existing optimizer for T15 impl members.
def xao_t18b_preserve_impl_p(f, shadow: XaoShadowSet) -> bool:
    return (
        (
            (
                (
                    lambda parameterized:
                        (
                            lambda hdr:
                                (
                                    (
                                        True
                                        if (xao_t18b_trait_key(head(hdr)) in shadow)
                                        else al_or(
                                            xao_t18b_has_effect_p(tail(hdr)),
                                            lambda: (
                                                al_or(
                                                    xao_t18b_has_effect_p(xao_t15_hdr_pre(head(tail(f)))),
                                                    lambda: xao_t18b_effect_constraints_p(xao_t15_hdr_where(head(tail(f))))
                                                )
                                                if al_truthy(parameterized)
                                                else None
                                            )
                                        )
                                    )
                                    if pairp(hdr)
                                    else None
                                )
                        )((nth(2, f) if al_truthy(parameterized) else head(tail(f))))
                )(xao_t15_pimpl_shape_p(f))
                if pairp(tail(f))
                else None
            )
            if al_eq(head(f), sym("impl"))
            else None
        )
        if pairp(f)
        else None
    )

# Detect effect arguments supplied only in a parameterized impl's constraints.
# local
def xao_t18b_effect_constraints_p(cs) -> bool:
    return (
        al_or(
            (
                (xao_t18b_has_effect_p(tail(head(cs))) if (not al_eq(head(head(cs)), sym("="))) else None)
                if pairp(head(cs))
                else None
            ),
            lambda: xao_t18b_effect_constraints_p(tail(cs))
        )
        if pairp(cs)
        else None
    )

# Validate a dyn associated binding and return its type payload for ordinary type validation.
# local
def xao_t18b_dyn_assoc_p(x) -> bool:
    return (
        (
            (xao_t15_chead_p(head(head(tail(x)))) if al_truthy(xao_list_len_eq(head(tail(x)), 1)) else None)
            if al_eq(head(x), sym("="))
            else None
        )
        if al_truthy(xao_list_len_eq(x, 3))
        else None
    )

# Collect associated types from a dyn spec, rejecting misplaced effects and malformed bindings.
# local
def xao_t18b_dyn_payload(xs, assoc_seen: bool, acc: list[Any]):
    if (xs is None):
        return acc
    elif (not pairp(xs)):
        return sym("bad")
    elif al_truthy(xao_t18b_dyn_assoc_p(head(xs))):
        return xao_t18b_dyn_payload(tail(xs), True, cons(nth(2, head(xs)), acc))
    elif ((not al_truthy(assoc_seen)) and
        ((head(xs) is None) or al_truthy(xao_t18b_eff_arg_p(head(xs))))):
        return xao_t18b_dyn_payload(tail(xs), None, acc)
    else:
        return sym("bad")

# Validate a dyn type while keeping trait names and erased effects out of ordinary type argument traversal.
def xao_t18b_dyn_types(args):
    if (not al_truthy(xao_list_len_eq(args, 1))):
        return sym("bad")
    else:
        spec = head(args)
        if al_truthy(xao_t15_chead_p(spec)):
            return None
        elif (pairp(spec) and al_truthy(xao_t15_chead_p(head(spec)))):
            return xao_t18b_dyn_payload(tail(spec), None, None)
        else:
            return sym("bad")

# Depth-bounded literal-get rewrite on the value operand of pack-dyn without traversing the static trait spec.
def xao_t18b_litget_pack_d(e, shadow, int_vars, impure_fns, depth: int):
    if al_truthy(xao_list_len_eq(e, 3)):
        out = xao_t15_lg_expr_d(nth(2, e), shadow, int_vars, impure_fns, depth)
        if al_num_eq(tail(out), 0):
            return cons(e, 0)
        else:
            return cons([sym("pack-dyn"), head(tail(e)), head(out)], tail(out))
    else:
        return cons(e, 0)

# Rewrite literal map accesses in the receiver without traversing the static trait specification.
def xao_t18b_litget_pack(e, shadow, int_vars, impure_fns):
    return xao_t18b_litget_pack_d(e, shadow, int_vars, impure_fns, 0)

# Depth-bounded rewrite of only the value operand of pack-dyn: its trait spec is data, not an e-graph law node.
def xao_t18b_opt_pack_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, depth: int):
    if al_truthy(xao_list_len_eq(expr, 3)):
        value, _steps, ok, changed, _cert = xao_optimize_expr_rec_d(
    nth(2, expr),
    laws,
    max_iters,
    node_cap,
    impure_fns,
    shadow,
    int_vars,
    has_setq,
    epset,
    depth
)
        return (([sym("pack-dyn"), head(tail(expr)), value] if al_truthy(changed) else expr), None, ok, changed, None)
    else:
        return (expr, None, True, None, None)

# Rewrite only the value operand of pack-dyn: its trait spec is data, and the pack is not an e-graph law node.
def xao_t18b_opt_pack(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset):
    return xao_t18b_opt_pack_d(expr, laws, max_iters, node_cap, impure_fns, shadow, int_vars, has_setq, epset, 0)

