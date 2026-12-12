# [Alien pure view (python) | 4 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Verifies ret operand count and types against the function's return signature (honoring var-results).
def xa_air_v_check_ret_types(targs, rets, var_results, idx, fn_name, blk_name, src, valtbl, errs):
    if ((targs is None) and (al_truthy(var_results) or (rets is None))):
        return errs
    elif ((targs is None) or (rets is None)):
        return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            "Return operand count does not match function signature"
        )
    else:
        aty = xa_air_v_op_type(head(targs), valtbl)
        rty = head(rets)
        e1 = (
            (
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Invalid ret operand #", str(idx), " for expected type ", format_sexp(rty))
                )
                if ((aty is None) and (not al_eq(xa_air_v_op_tag(head(targs)), sym("var"))))
                else errs
            )
            if ((aty is None) or
                (rty is None) or
                (not al_truthy(xa_air_type_valid_p(rty))) or
                al_truthy(xa_air_type_eq_p(aty, rty)))
            else xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(
                    "Return type mismatch at #",
                    str(idx),
                    ": expected ",
                    xa_cat3(format_sexp(rty), ", got ", format_sexp(aty))
                )
            )
        )
        return xa_air_v_check_ret_types(tail(targs), tail(rets), var_results, al_wrap((idx + 1)), fn_name, blk_name, src, valtbl, e1)

# Normalize a trap terminator kind operand exactly as every accepted spelling reads (`imm-kind`, `imm-sym`,
# `imm-str`, or a bare string/symbol), returning the kind string or nil.
def xa_air_v_trap_kind_norm(a0):
    tag = xa_air_v_op_tag(a0)
    if (al_eq(tag, sym("imm-kind")) or al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-str"))):
        return str(xa_air_v_op_arg1(a0))
    elif (stringp(a0) or symbolp(a0)):
        return str(a0)
    else:
        return None

# Verifies that a trap terminator supplies a recognized AIR runtime trap kind. The internal leaf-clone bailout kind
# `"leaf_bail"` (normalized over every accepted spelling) is accepted ONLY when `allow-leaf-bail-p` is `t` (the
# unprivileged leaf-clone entry `xa-air-v-verify-fn-opts2`), and then only with zero extra operands.
def xa_air_v_check_trap_term(targs, fn_name, blk_name, src, allow_leaf_bail_p, errs):
    if (targs is None):
        return xa_air_v_push_err(errs, fn_name, blk_name, src, "trap terminator missing kind operand")
    else:
        a0 = head(targs)
        k = xa_air_v_trap_kind_norm(a0)
        if (al_equal(k, "leaf_bail") and (not al_truthy(allow_leaf_bail_p))):
            return xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                "Trap kind leaf_bail is reserved for verified leaf clones"
            )
        elif al_equal(k, "leaf_bail"):
            if (tail(targs) is None):
                return errs
            else:
                return xa_air_v_push_err(errs, fn_name, blk_name, src, "Trap kind leaf_bail takes no extra operands")
        elif ((k is None) or (xa_air_trap_valid_p(k) is None)):
            return xa_air_v_push_err(errs, fn_name, blk_name, src, ("Invalid trap kind " + format_sexp(a0)))
        else:
            return errs

# Verifies that a switch terminator has unique arm keys and ends with a default blk-ref.
def xa_air_v_check_switch_arms(rest, seen_keys, fn_name, blk_name, src, errs):
    if (rest is None):
        return xa_air_v_push_err(errs, fn_name, blk_name, src, "switch missing default blk-ref")
    elif (tail(rest) is None):
        if al_eq(xa_air_v_op_tag(head(rest)), sym("blk-ref")):
            return errs
        else:
            return xa_air_v_push_err(errs, fn_name, blk_name, src, "switch final arg must be default blk-ref")
    else:
        a = head(rest)
        if (not al_eq(xa_air_v_op_tag(a), sym("sw-arm"))):
            return xa_air_v_push_err(errs, fn_name, blk_name, src, "switch arm must be sw-arm")
        else:
            k = xa_air_v_op_arg1(a)
            if al_truthy(xa_sb_has_p(k, seen_keys)):
                return xa_air_v_check_switch_arms(tail(rest), seen_keys, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, ("Duplicate switch arm key " + format_sexp(k))))
            else:
                return xa_air_v_check_switch_arms(tail(rest), xa_sb_put(k, True, seen_keys), fn_name, blk_name, src, errs)

