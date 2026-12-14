# [Alien pure view (python) | 173 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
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
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_list_head_or(xs, d):  # head of list or default when empty
    if xs is None: return d
    if not isinstance(xs, (list, tuple)): raise TypeError("list-head-or: expected list")
    return d if len(xs) == 0 else xs[0]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Normalize symbol/string identifier to lowercase string (nil for non-ident)
def xav_air_id(x):
    if symbolp(x):
        return str(x)
    elif stringp(x):
        return string_downcase(x)
    else:
        return None

# Recognized AIR block terminators
def xav_air_term_op_p(op) -> bool:
    return (
        stringp(op) and
        (
            al_equal(op, "jump") or
            (
                al_equal(op, "br") or
                (
                    al_equal(op, "switch") or
                    (
                        al_equal(op, "ret") or
                        (
                            al_equal(op, "tailcall") or
                            (
                                al_equal(op, "tailcall.u") or
                                (
                                    al_equal(op, "tailcall.clo") or
                                    (
                                        al_equal(op, "tailcall.rt") or
                                        (al_equal(op, "h.catch-ret") or (al_equal(op, "trap") or al_equal(op, "unreachable")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Tail clauses emitted at end of instructions / terminators by xa-air-print-mod
def xav_air_tail_clause_p(x) -> bool:
    return (
        (
            lambda h:
                (
                    al_bool((not (h is None))) and
                    (
                        al_equal(h, "facts") or
                        (
                            al_equal(h, "src") or
                            (
                                al_equal(h, "ord") or
                                (
                                    al_equal(h, "reuse") or
                                    (al_equal(h, "cap") or (al_equal(h, "eff") or (al_equal(h, "attr") or al_equal(h, "attrs"))))
                                )
                            )
                        )
                    )
                )
        )(xav_air_id(head(x)))
        if pairp(x)
        else None
    )

# Verify every element of a list of AIR clauses or subforms is either atomic or a proper list.
def xav_air_clauses_proper_p(cls) -> bool:
    if (cls is None):
        return True
    elif (not pairp(cls)):
        return None
    elif (pairp(head(cls)) and (xav_list_len(head(cls)) < 0)):
        return None
    else:
        return xav_air_clauses_proper_p(tail(cls))

# Strip trailing (facts ...) / (src ...) / (attr ...) clauses, returning (values ok-p core-args clauses err).
def xav_air_split_clauses_loop(xs: Any, args: list[Any], cls: list[Any]):
    if (xs is None):
        return (True, reverse(args), reverse(cls), None)
    elif (not pairp(xs)):
        return (None, None, None, "malformed AIR instruction (dotted tail)")
    else:
        x = head(xs)
        if al_truthy(xav_air_tail_clause_p(x)):
            if ((xav_list_len(x) < 1) or (not al_truthy(xav_air_clauses_proper_p(tail(x))))):
                return (None, None, None, "malformed AIR tail clause (dotted tail)")
            else:
                return xav_air_split_clauses_loop(tail(xs), args, cons(x, cls))
        elif (pairp(x) and
            (al_equal(xav_air_id(head(x)), "blk") or al_equal(xav_air_id(head(x)), "default")) and
            (xav_list_len(x) < 2)):
            return (None, None, None, "malformed AIR block/default operand (dotted tail)")
        else:
            return xav_air_split_clauses_loop(tail(xs), cons(x, args), cls)

# Check whether clause list contains (attr key val) or bare key inside (attrs ...).
def xav_air_clauses_has_attr_p(cls: Any, key: str) -> bool:
    if (not pairp(cls)):
        return None
    else:
        c = head(cls)
        h = (xav_air_id(head(c)) if pairp(c) else None)
        if (al_equal(h, "attr") and pairp(tail(c)) and al_equal(xav_air_id(nth(1, c)), key)):
            if pairp(tail(tail(c))):
                return al_bool((not (nth(2, c) is None)))
            else:
                return True
        elif (al_equal(h, "attrs") and pairp(tail(c))):
            if al_truthy(xav_air_list_has_id_p(tail(c), key)):
                return True
            else:
                return xav_air_clauses_has_attr_p(tail(cls), key)
        else:
            return xav_air_clauses_has_attr_p(tail(cls), key)

# Check whether an AIR attribute list contains `key` as a bare flag or as a truthy `(key val)` pair.
def xav_air_list_has_id_p(xs: Any, key: str) -> bool:
    if (not pairp(xs)):
        return None
    elif al_equal(xav_air_id(head(xs)), key):
        return True
    elif (pairp(head(xs)) and al_equal(xav_air_id(head(head(xs))), key)):
        if pairp(tail(head(xs))):
            return al_bool((not (nth(1, head(xs)) is None)))
        else:
            return True
    else:
        return xav_air_list_has_id_p(tail(xs), key)

# Extract effect names from function attrs list ((effects ...) ...).
def xav_air_fn_has_alloc_eff_p(attrs: Any) -> bool:
    if (not pairp(attrs)):
        return None
    else:
        a = head(attrs)
        h = (xav_air_id(head(a)) if pairp(a) else None)
        if al_equal(h, "effects"):
            return al_or(
                xav_air_list_has_id_p(tail(a), "alloc"),
                lambda: al_or(xav_air_list_has_id_p(tail(a), "move"), lambda: xav_air_list_has_id_p(tail(a), "hp"))
            )
        else:
            return xav_air_fn_has_alloc_eff_p(tail(attrs))

# Parse type forms, preserving lane type and count for vector operations with mixed shapes.
def xav_air_type_str(ty) -> str:
    if (symbolp(ty) or stringp(ty)):
        s = (str(ty) if symbolp(ty) else string_downcase(ty))
        if al_truthy(xav_air_vec_ty_p(s)):
            return "unknown"
        else:
            return s
    elif (pairp(ty) and
        al_num_eq(xav_list_len(ty), 3) and
        (al_equal(xav_air_id(head(ty)), "v") or al_equal(xav_air_id(head(ty)), "vec")) and
        al_truthy(xav_air_ty_in_p(xav_air_id(nth(1, ty)), "scalar")) and
        al_truthy(fixnump(nth(2, ty))) and
        (nth(2, ty) > 0)):
        return ("vec:" + xav_air_id(nth(1, ty)) + ":" + str(nth(2, ty)))
    else:
        return "unknown"

# Parse parameter list ((name ty ...) ...) -> (values ok-p ((name . ty-str) ...) err)
def xav_air_parse_params_loop(ps: Any, acc: XaiStrPairList):
    if (ps is None):
        return (True, reverse(acc), None)
    elif (not pairp(ps)):
        return (None, None, "malformed AIR parameter list (dotted tail)")
    else:
        p = head(ps)
        if (symbolp(p) and (not (p is None)) and (not al_eq(p, True))):
            return xav_air_parse_params_loop(tail(ps), cons(cons(str(p), "val"), acc))
        elif (pairp(p) and (xav_list_len(p) >= 2)):
            nm = xav_air_id(nth(0, p))
            if ((nm is None) or al_equal(nm, "t")):
                return (None, None, "invalid AIR parameter name")
            else:
                return xav_air_parse_params_loop(tail(ps), cons(cons(nm, xav_air_type_str(nth(1, p))), acc))
        else:
            return (None, None, "malformed AIR parameter")

# Parse instruction destination spec: either (v ty ...) or ((v1 t1 ...) (v2 t2 ...) ...)
def xav_air_parse_dsts(dspec):
    if (not pairp(dspec)):
        return (None, None, "malformed '=' destination")
    elif pairp(head(dspec)):
        return xav_air_parse_params_loop(dspec, None)
    else:
        if (xav_list_len(dspec) < 2):
            return (None, None, "malformed single '=' destination")
        else:
            nm = xav_air_id(nth(0, dspec))
            if ((nm is None) or al_equal(nm, "t")):
                return (None, None, "invalid '=' destination name")
            else:
                return (True, [cons(nm, xav_air_type_str(nth(1, dspec)))], None)

# Validate the 2 leading metadata operands `(sym C_NAME) (i nfixed)` for `call.ext` and `call.ext.raw`.
def xav_air_check_call_ext_args(op, args):
    if (not (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw"))):
        return None
    elif (xav_list_len(args) < 2):
        return (op + " requires at least 2 metadata operands: (sym C_NAME) (i nfixed)")
    else:
        a0 = nth(0, args)
        a1 = nth(1, args)
        if (not (pairp(a0) and
            al_equal(xav_air_id(head(a0)), "sym") and
            pairp(tail(a0)) and
            (tail(tail(a0)) is None) and
            (symbolp(nth(1, a0)) or stringp(nth(1, a0))))):
            return (op + " operand 0 must be (sym C_NAME)")
        elif (not (pairp(a1) and
            al_equal(xav_air_id(head(a1)), "i") and
            pairp(tail(a1)) and
            (tail(tail(a1)) is None) and
            numberp(nth(1, a1)) and
            (nth(1, a1) >= 0))):
            return (op + " operand 1 must be non-negative (i nfixed)")
        else:
            return None

# Parse a single AIR instruction form -> (values ok-p (list dsts op args clauses) err)
def xav_air_parse_inst(form):
    if ((not pairp(form)) or (xav_list_len(form) < 1)):
        return (None, None, "AIR instruction is not a proper list")
    else:
        hd = xav_air_id(head(form))
        if al_equal(hd, "="):
            if (xav_list_len(form) < 3):
                return (None, None, "malformed '=' instruction")
            else:
                ok_d, dsts, err_d = xav_air_parse_dsts(nth(1, form))
                if (ok_d is None):
                    return (None, None, err_d)
                else:
                    rhs = nth(2, form)
                    tcls = tail(tail(tail(form)))
                    if ((not pairp(rhs)) or (xav_list_len(rhs) < 1)):
                        return (None, None, "malformed '=' RHS")
                    elif (not al_truthy(xav_air_clauses_proper_p(tcls))):
                        return (None, None, "malformed '=' trailing clause (dotted tail)")
                    else:
                        op = xav_air_id(head(rhs))
                        if (op is None):
                            return (None, None, "missing op in '=' RHS")
                        else:
                            ok_s, args, cls0, err_s = xav_air_split_clauses_loop(tail(rhs), None, None)
                            if (ok_s is None):
                                return (None, None, err_s)
                            else:
                                ce_err = xav_air_check_call_ext_args(op, args)
                                if (not (ce_err is None)):
                                    return (None, None, ce_err)
                                else:
                                    return (True, [dsts, op, args, xav_append_fast(cls0, tcls)], None)
        elif (hd is None):
            return (None, None, "missing op in AIR instruction")
        else:
            ok_s, args, cls, err_s = xav_air_split_clauses_loop(tail(form), None, None)
            if (ok_s is None):
                return (None, None, err_s)
            else:
                ce_err = xav_air_check_call_ext_args(hd, args)
                if (not (ce_err is None)):
                    return (None, None, ce_err)
                else:
                    return (True, [None, hd, args, cls], None)

# Parse block-ref in br/switch: bare sym or (bname arg...) -> (values ok-p (cons bname args) err)
def xav_air_parse_blk_ref(x):
    if (symbolp(x) and (not (x is None)) and (not al_eq(x, True))):
        return (True, cons(str(x), None), None)
    elif (pairp(x) and (xav_list_len(x) >= 1) and (not (xav_air_id(head(x)) is None))):
        return (True, cons(xav_air_id(head(x)), tail(x)), None)
    else:
        return (None, None, "malformed block reference")

# Extract all SSA variable names (strings) referenced by a single AIR operand
def xav_air_opnd_vars(x, acc: XaiStrList) -> XaiStrList:
    if ((x is None) or al_eq(x, True) or numberp(x) or stringp(x)):
        return acc
    elif symbolp(x):
        return cons(str(x), acc)
    elif pairp(x):
        h = xav_air_id(head(x))
        if (al_equal(h, "i") or
            al_equal(h, "f") or
            al_equal(h, "sym") or
            al_equal(h, "str") or
            al_equal(h, "data") or
            al_equal(h, "type") or
            al_equal(h, "kind") or
            al_equal(h, "fact") or
            al_equal(h, "facts") or
            al_equal(h, "src") or
            al_equal(h, "ord") or
            al_equal(h, "reuse") or
            al_equal(h, "cap") or
            al_equal(h, "eff") or
            al_equal(h, "attr") or
            al_equal(h, "attrs")):
            return acc
        elif al_equal(h, "blk"):
            if (pairp(tail(x)) and pairp(tail(tail(x)))):
                return xav_air_opnds_vars_loop(tail(tail(x)), acc)
            else:
                return acc
        elif al_equal(h, "default"):
            if (pairp(tail(x)) and pairp(nth(1, x))):
                return xav_air_opnds_vars_loop(tail(nth(1, x)), acc)
            else:
                return acc
        else:
            return acc
    else:
        return acc

# Collect all SSA value-variable names referenced across a list of AIR instruction operands into `acc`.
def xav_air_opnds_vars_loop(xs: Any, acc: XaiStrList) -> XaiStrList:
    if (not pairp(xs)):
        return acc
    else:
        return xav_air_opnds_vars_loop(tail(xs), xav_air_opnd_vars(head(xs), acc))

# Extract all (blk bname arg...) handler/branch block refs embedded in instruction args
def xav_air_collect_blk_opnds_loop(args: Any, acc: list[tuple[str, list[Any]]]) -> list[tuple[str, list[Any]]]:
    if (not pairp(args)):
        return reverse(acc)
    else:
        x = head(args)
        if (pairp(x) and al_equal(xav_air_id(head(x)), "blk") and (xav_list_len(x) >= 2)):
            bn = xav_air_id(nth(1, x))
            return xav_air_collect_blk_opnds_loop(tail(args), (acc if (bn is None) else cons(cons(bn, tail(tail(x))), acc)))
        else:
            return xav_air_collect_blk_opnds_loop(tail(args), acc)

# Extract switch arm targets: ((k1 tgt1) ...) -> (values ok-p ((bname . args) ...) err)
def xav_air_parse_sw_arms(arms: Any, acc):
    if (arms is None):
        return (True, reverse(acc), None)
    elif (not pairp(arms)):
        return (None, None, "malformed switch arms list (dotted tail)")
    else:
        a = head(arms)
        if (not (pairp(a) and al_num_eq(xav_list_len(a), 2))):
            return (None, None, "malformed switch arm")
        else:
            ok_r, bref, err_r = xav_air_parse_blk_ref(nth(1, a))
            if (ok_r is None):
                return (None, None, err_r)
            else:
                return xav_air_parse_sw_arms(tail(arms), cons(bref, acc))

# Extract terminator CFG targets and value operands:
# Returns (values ok-p targets-list val-vars err)
# where targets-list is list of (cons bname arg-list)
def xav_air_term_info(term):
    op = nth(1, term)
    args = nth(2, term)
    if al_equal(op, "jump"):
        if (args is None):
            return (None, None, None, "jump missing target block")
        else:
            bn = xav_air_id(head(args))
            bargs = tail(args)
            if (bn is None):
                return (None, None, None, "jump target must be block name")
            else:
                return (True, [cons(bn, bargs)], xav_air_opnds_vars_loop(bargs, None), None)
    elif al_equal(op, "br"):
        if (not al_num_eq(xav_list_len(args), 3)):
            return (None, None, None, "br requires (br cond then-tgt else-tgt)")
        else:
            ok1, r1, e1 = xav_air_parse_blk_ref(nth(1, args))
            if (ok1 is None):
                return (None, None, None, ("br then target: " + e1))
            else:
                ok2, r2, e2 = xav_air_parse_blk_ref(nth(2, args))
                if (ok2 is None):
                    return (None, None, None, ("br else target: " + e2))
                else:
                    v0 = xav_air_opnd_vars(nth(0, args), None)
                    v1 = xav_air_opnds_vars_loop(tail(r1), v0)
                    v2 = xav_air_opnds_vars_loop(tail(r2), v1)
                    return (True, [r1, r2], v2, None)
    elif al_equal(op, "switch"):
        if (xav_list_len(args) < 3):
            return (None, None, None, "switch requires val, arms, and default")
        else:
            val_op = nth(0, args)
            arms_form = nth(1, args)
            def_form = nth(2, args)
            if (not (pairp(def_form) and al_equal(xav_air_id(head(def_form)), "default") and pairp(tail(def_form)))):
                return (None, None, None, "switch missing (default <blk>)")
            else:
                ok_a, arefs, err_a = ((True, None, None) if (arms_form is None) else xav_air_parse_sw_arms(arms_form, None))
                if (ok_a is None):
                    return (None, None, None, err_a)
                else:
                    ok_d, dref, err_d = xav_air_parse_blk_ref(nth(1, def_form))
                    if (ok_d is None):
                        return (None, None, None, ("switch default target: " + err_d))
                    else:
                        tgts = cons(dref, arefs)
                        v0 = xav_air_opnd_vars(val_op, None)
                        vs = xav_air_collect_tgts_vars(tgts, v0)
                        return (True, tgts, vs, None)
    elif (al_equal(op, "ret") or
        al_equal(op, "tailcall") or
        al_equal(op, "tailcall.u") or
        al_equal(op, "tailcall.clo") or
        al_equal(op, "tailcall.rt") or
        al_equal(op, "h.catch-ret") or
        al_equal(op, "trap") or
        al_equal(op, "unreachable")):
        return (True, None, xav_air_opnds_vars_loop(args, None), None)
    else:
        return (None, None, None, ("invalid terminator op: " + op))

# Collect all SSA argument variables passed along a terminator's list of `(target-block . args)` jump edges.
def xav_air_collect_tgts_vars(tgts: list[tuple[str, list[Any]]], acc: XaiStrList) -> XaiStrList:
    if (tgts is None):
        return acc
    else:
        return xav_air_collect_tgts_vars(tail(tgts), xav_air_opnds_vars_loop(tail(head(tgts)), acc))

# Parse all blocks of a function:
# Returns (values ok-p blks-list bname->id bname->arity err)
# Each parsed block is: (list bid bname bparams insts-list term)
def xav_air_parse_blk_body(forms: Any, insts_acc: list[Any], fn_name: str, bname: str):
    if (forms is None):
        return (None, None, None, (fn_name + "/" + bname + ": empty block missing terminator"))
    elif (not pairp(forms)):
        return (None, None, None, (fn_name + "/" + bname + ": malformed block body (dotted tail)"))
    else:
        f = head(forms)
        rem = tail(forms)
        ok_i, pi, err_i = xav_air_parse_inst(f)
        if (ok_i is None):
            return (None, None, None, (fn_name + "/" + bname + ": " + err_i))
        else:
            op = nth(1, pi)
            has_dsts = al_bool((not (nth(0, pi) is None)))
            if (rem is None):
                if (al_truthy(has_dsts) or (not al_truthy(xav_air_term_op_p(op)))):
                    return (None, None, None, (fn_name + "/" + bname + ": block does not end in a valid terminator (got " + op + ")"))
                else:
                    return (True, reverse(insts_acc), pi, None)
            elif (not pairp(rem)):
                return (None, None, None, (fn_name + "/" + bname + ": malformed block body (dotted tail)"))
            elif ((not al_truthy(has_dsts)) and al_truthy(xav_air_term_op_p(op))):
                return (None, None, None, (fn_name + "/" + bname + ": terminator '" + op + "' in middle of block"))
            else:
                return xav_air_parse_blk_body(rem, cons(pi, insts_acc), fn_name, bname)

# Return true when a block's `(attrs ...)` clause list contains the `handler` attribute.
def xav_air_battrs_has_handler_p(xs: list[Any]) -> bool:
    if (xs is None):
        return None
    elif al_truthy((
        lambda a:
            (al_equal(xav_air_id(a), "handler") or (pairp(a) and al_equal(xav_air_id(head(a)), "handler")))
    )(head(xs))):
        return True
    else:
        return xav_air_battrs_has_handler_p(tail(xs))

# Return true when every parsed block parameter `(name . ty-str)` has type `"val"`.
def xav_air_all_val_params_p(ps: XaiStrPairList) -> bool:
    if (ps is None):
        return True
    elif al_equal(tail(head(ps)), "val"):
        return xav_air_all_val_params_p(tail(ps))
    else:
        return None

# Parse an AIR function's `(block <name> (<params>...) ...)` list, rejecting duplicate names or empty functions
# while populating block ID, arity, and `(is-handler . all-val-p)` metadata maps.
def xav_air_parse_blocks_loop(forms: Any, bid: int, blks: list[Any], b2i: XaiStrIntMap, b2a: XaiStrIntMap, b2h: XaiBlkMetaMap, fn_name: str):
    if (forms is None):
        if al_num_eq(bid, 0):
            return (None, None, None, None, None, (fn_name + ": function has zero blocks"))
        else:
            return (True, reverse(blks), b2i, b2a, b2h, None)
    elif (not pairp(forms)):
        return (None, None, None, None, None, (fn_name + ": malformed block list (dotted tail)"))
    else:
        f = head(forms)
        if (not (pairp(f) and
            al_equal(xav_air_id(head(f)), "block") and
            pairp(tail(f)) and
            pairp(tail(tail(f))))):
            return (None, None, None, None, None, (fn_name + ": expected (block <name> (<params>...) ...)"))
        else:
            bname = xav_air_id(nth(1, f))
            pform = nth(2, f)
            body0 = tail(tail(tail(f)))
            if (bname is None):
                return (None, None, None, None, None, (fn_name + ": invalid block name"))
            elif (bname in b2i):
                return (None, None, None, None, None, (fn_name + ": duplicate block name " + bname))
            else:
                ok_p, bparams, err_p = ((True, None, None) if (pform is None) else xav_air_parse_params_loop(pform, None))
                if (ok_p is None):
                    return (None, None, None, None, None, (fn_name + "/" + bname + ": " + err_p))
                else:
                    has_battrs = (pairp(body0) and (pairp(head(body0)) and al_equal(xav_air_id(head(head(body0))), "attrs")))
                    if (al_truthy(has_battrs) and
                        ((xav_list_len(head(body0)) < 1) or
                            (not al_truthy(xav_air_clauses_proper_p(tail(head(body0))))))):
                        return (None, None, None, None, None, (fn_name + "/" + bname + ": malformed block (attrs ...)"))
                    else:
                        is_hnd = (xav_air_battrs_has_handler_p(tail(head(body0))) if al_truthy(has_battrs) else None)
                        all_val = xav_air_all_val_params_p(bparams)
                        body = (tail(body0) if al_truthy(has_battrs) else body0)
                        ok_b, insts, term, err_b = xav_air_parse_blk_body(body, None, fn_name, bname)
                        if (ok_b is None):
                            return (None, None, None, None, None, err_b)
                        else:
                            return xav_air_parse_blocks_loop(tail(forms), al_wrap((bid + 1)), cons([bid, bname, bparams, insts, term], blks), map_put(b2i, bname, bid), map_put(b2a, bname, xav_list_len(bparams)), map_put(b2h, bname, cons(is_hnd, all_val)), fn_name)

# Check all block targets in a block (terminator or embedded `(blk ...)` ops) & build succs/preds.
# When `allow-omit-p` is true (`h.catch.enter` handler targets), the target must carry `(attrs handler)`
# and an empty argument list is accepted only when every target block parameter has type `val`.
def xav_air_check_tgt_list(tgts: list[tuple[str, list[Any]]], b2i: XaiStrIntMap, b2a: XaiStrIntMap, b2h: XaiBlkMetaMap, fn_name: str, bname: str, allow_omit_p: bool, succs_acc: XaiIntList):
    if (tgts is None):
        return (True, reverse(succs_acc), None)
    else:
        t1 = head(tgts)
        tn = head(t1)
        targs = tail(t1)
        if (not (tn in b2i)):
            return (None, None, (fn_name + "/" + bname + ": branch/jump to non-existent block '" + tn + "'"))
        else:
            hm = al_map_get_or(b2h, tn, cons(None, None))
            if (al_truthy(allow_omit_p) and (not al_truthy(head(hm)))):
                return (None, None, (fn_name + "/" + bname + ": h.catch.enter target '" + tn + "' must carry (attrs handler)"))
            elif ((not (al_truthy(allow_omit_p) and (targs is None) and al_truthy(tail(hm)))) and
                (not al_num_eq(xav_list_len(targs), b2a.get(tn)))):
                return (None, None, (fn_name + "/" + bname + ": block arg arity mismatch to '" + tn + "' (got " + str(xav_list_len(targs)) + ", want " + str(b2a.get(tn)) + ")"))
            else:
                return xav_air_check_tgt_list(tail(tgts), b2i, b2a, b2h, fn_name, bname, allow_omit_p, cons(b2i.get(tn), succs_acc))

# Extract all block-reference operands (e.g. exception/catch handler targets) embedded inside a block's non-terminator instructions.
def xav_air_collect_inst_blk_refs(insts: list[Any], acc: list[tuple[str, list[Any]]]) -> list[tuple[str, list[Any]]]:
    if (insts is None):
        return acc
    else:
        return xav_air_collect_inst_blk_refs(tail(insts), xav_append_fast(xav_air_collect_blk_opnds_loop(nth(2, head(insts)), None), acc))

# Partition embedded `(blk ...)` operands in non-terminator instructions into `(catch-targets . other-targets)`.
def xav_air_partition_inst_blk_refs(insts: list[Any], hacc: list[tuple[str, list[Any]]], oacc: list[tuple[str, list[Any]]]) -> tuple[list[tuple[str, list[Any]]], list[tuple[str, list[Any]]]]:
    if (insts is None):
        return cons(hacc, oacc)
    else:
        ins = head(insts)
        op = nth(1, ins)
        refs = xav_air_collect_blk_opnds_loop(nth(2, ins), None)
        if al_equal(op, "h.catch.enter"):
            return xav_air_partition_inst_blk_refs(tail(insts), xav_append_fast(refs, hacc), oacc)
        else:
            return xav_air_partition_inst_blk_refs(tail(insts), hacc, xav_append_fast(refs, oacc))

# Validate every block's terminator and instruction block-references against `b2i`/`b2a`/`b2h` and build the CFG successor and predecessor maps.
def xav_air_build_cfg_loop(blks: list[Any], b2i: XaiStrIntMap, b2a: XaiStrIntMap, b2h: XaiBlkMetaMap, fn_name: str, succs_m: XaiIntListMap, preds_m: XaiIntListMap):
    if (blks is None):
        return (True, succs_m, preds_m, None)
    else:
        blk = head(blks)
        bid = nth(0, blk)
        bname = nth(1, blk)
        insts = nth(3, blk)
        term = nth(4, blk)
        ok_t, ttgts, _tv, err_t = xav_air_term_info(term)
        if (ok_t is None):
            return (None, succs_m, preds_m, (fn_name + "/" + bname + ": " + err_t))
        else:
            irefs = xav_air_partition_inst_blk_refs(insts, None, None)
            htgts = head(irefs)
            otgts = tail(irefs)
            ok_s, sids1, err_s = xav_air_check_tgt_list(xav_append_fast(ttgts, otgts), b2i, b2a, b2h, fn_name, bname, None, None)
            if (ok_s is None):
                return (None, succs_m, preds_m, err_s)
            else:
                ok_h, sids2, err_h = xav_air_check_tgt_list(htgts, b2i, b2a, b2h, fn_name, bname, True, None)
                if (ok_h is None):
                    return (None, succs_m, preds_m, err_h)
                else:
                    sids = xav_append_fast(sids1, sids2)
                    pm2 = xav_air_add_preds(sids, bid, preds_m)
                    return xav_air_build_cfg_loop(tail(blks), b2i, b2a, b2h, fn_name, map_put(succs_m, bid, sids), pm2)

# Record `from-b` as a CFG predecessor for each successor block ID in `sids`.
def xav_air_add_preds(sids: XaiIntList, from_b: int, preds_m: XaiIntListMap) -> XaiIntListMap:
    if (sids is None):
        return preds_m
    else:
        sb = head(sids)
        cur = al_map_get_or(preds_m, sb, None)
        return xav_air_add_preds(tail(sids), from_b, map_put(preds_m, sb, cons(from_b, cur)))

# `small` minus the keys absent from the other dominator set `big`, reusing unchanged trie nodes: an unordered
# zero-allocation traversal (map-fold), since a set intersection does not depend on the visiting order.
# local
def xav_air_inter_set(small: XaiIntSet, big: XaiIntSet) -> XaiIntSet:
    return al_map_fold((lambda acc, k, _v: (acc if (k in big) else map_del(acc, k))), small, small)

# Intersect the smaller dominator set with the larger one without rebuilding it.
def xav_air_map_inter(a: XaiIntSet, b: XaiIntSet) -> XaiIntSet:
    if al_eq(a, b):
        return a
    elif (al_len(a) <= al_len(b)):
        return xav_air_inter_set(a, b)
    else:
        return xav_air_inter_set(b, a)

# Initialize dominator sets for iterative dataflow: `{0}` for the entry block and the full reachable block set for all other blocks.
def xav_air_init_dom_loop(rblks: XaiIntList, all_reach: XaiIntSet, dom_m: XaiDomMap) -> XaiDomMap:
    if (rblks is None):
        return dom_m
    else:
        b = head(rblks)
        return xav_air_init_dom_loop(tail(rblks), all_reach, map_put(dom_m, b, (map_put({}, 0, True) if al_num_eq(b, 0) else all_reach)))

# Intersect the current dominator sets of all reachable predecessors of a block during dominator analysis.
def xav_air_inter_preds(preds: XaiIntList, reach: XaiIntSet, dom_m: XaiDomMap, acc):
    if (preds is None):
        return acc
    else:
        p = head(preds)
        if (not (p in reach)):
            return xav_air_inter_preds(tail(preds), reach, dom_m, acc)
        else:
            dp = dom_m.get(p)
            return xav_air_inter_preds(tail(preds), reach, dom_m, (dp if (acc is None) else xav_air_map_inter(acc, dp)))

# Run one iterative dominator update pass over reachable blocks in RPO order and report whether any block's dominator set shrank.
def xav_air_dom_pass(rblks: XaiIntList, reach: XaiIntSet, preds_m: XaiIntListMap, dom_m: XaiDomMap, changed: bool):
    if (rblks is None):
        return (dom_m, changed)
    else:
        b = head(rblks)
        if al_num_eq(b, 0):
            return xav_air_dom_pass(tail(rblks), reach, preds_m, dom_m, changed)
        else:
            inter = xav_air_inter_preds(al_map_get_or(preds_m, b, None), reach, dom_m, None)
            nd = map_put(({} if (inter is None) else inter), b, True)
            od = dom_m.get(b)
            if al_truthy(xav_set_eq_p(od, nd)):
                return xav_air_dom_pass(tail(rblks), reach, preds_m, dom_m, changed)
            else:
                return xav_air_dom_pass(tail(rblks), reach, preds_m, map_put(dom_m, b, nd), True)

# Iterative DFS to compute Reverse Postorder (RPO) over reachable blocks from entry 0.
# Stack frame: (cons bid succs-rem). Returns (values rpo-list reach-map).
def xav_air_rpo_loop(stk: list[XaiRpoFrame], succs_m: XaiIntListMap, vis: XaiIntSet, po: XaiIntList):
    if (stk is None):
        return (po, vis)
    else:
        top = head(stk)
        b = head(top)
        srem = tail(top)
        if (srem is None):
            return xav_air_rpo_loop(tail(stk), succs_m, vis, cons(b, po))
        else:
            s = head(srem)
            stk1 = cons(cons(b, tail(srem)), tail(stk))
            if (s in vis):
                return xav_air_rpo_loop(stk1, succs_m, vis, po)
            else:
                return xav_air_rpo_loop(cons(cons(s, al_map_get_or(succs_m, s, None)), stk1), succs_m, map_put(vis, s, True), po)

# Iterate `xav-air-dom-pass` until the AIR CFG dominator sets converge or fail closed if the iteration bound is exhausted.
def xav_air_dom_fixpt(rpo: XaiIntList, reach: XaiIntSet, preds_m: XaiIntListMap, dom_m: XaiDomMap, iters: int, fn_name: str):
    if (iters <= 0):
        return (None, dom_m, (fn_name + ": AIR dominator fixed-point did not converge"))
    else:
        dm2, ch = xav_air_dom_pass(rpo, reach, preds_m, dom_m, None)
        if (ch is None):
            return (True, dm2, None)
        else:
            return xav_air_dom_fixpt(rpo, reach, preds_m, dm2, al_wrap((iters - 1)), fn_name)

# Collect SSA defs across the function & reject duplicate defs.
# Entry block params may mirror function params (exact same names).
# Returns (values ok-p def-blk def-pos val-ty err)
def xav_air_reg_defs_loop(defs: XaiStrPairList, bid: int, pos: int, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, val_ty: XaiStrStrMap, fn_name: str, allow_dup_m: XaiStrSet):
    if (defs is None):
        return (True, def_blk, def_pos, val_ty, None)
    else:
        d = head(defs)
        nm = head(d)
        ty = tail(d)
        if ((nm in def_blk) and (not (nm in allow_dup_m))):
            return (None, def_blk, def_pos, val_ty, (fn_name + ": duplicate SSA definition of '" + nm + "'"))
        else:
            return xav_air_reg_defs_loop(tail(defs), bid, pos, map_put(def_blk, nm, bid), map_put(def_pos, nm, pos), map_put(val_ty, nm, ty), fn_name, allow_dup_m)

# Register every instruction destination in a block into the SSA definition block/position/type maps, rejecting duplicate SSA definitions.
def xav_air_reg_insts_defs(insts: list[Any], bid: int, idx: int, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, val_ty: XaiStrStrMap, fn_name: str):
    if (insts is None):
        return (True, def_blk, def_pos, val_ty, None)
    else:
        dsts = nth(0, head(insts))
        ok, db, dp, vt, err = xav_air_reg_defs_loop(dsts, bid, idx, def_blk, def_pos, val_ty, fn_name, {})
        if (ok is None):
            return (None, db, dp, vt, err)
        else:
            return xav_air_reg_insts_defs(tail(insts), bid, al_wrap((idx + 1)), db, dp, vt, fn_name)

# Register all block-parameter and instruction SSA definitions across a function (allowing entry block params to match function params).
def xav_air_collect_all_defs(blks: list[Any], fn_params_m: XaiStrSet, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, val_ty: XaiStrStrMap, fn_name: str):
    if (blks is None):
        return (True, def_blk, def_pos, val_ty, None)
    else:
        blk = head(blks)
        bid = nth(0, blk)
        bparams = nth(2, blk)
        insts = nth(3, blk)
        allow_m = (fn_params_m if al_num_eq(bid, 0) else {})
        ok1, db1, dp1, vt1, e1 = xav_air_reg_defs_loop(bparams, bid, -1, def_blk, def_pos, val_ty, fn_name, allow_m)
        if (ok1 is None):
            return (None, db1, dp1, vt1, e1)
        else:
            ok2, db2, dp2, vt2, e2 = xav_air_reg_insts_defs(insts, bid, 0, db1, dp1, vt1, fn_name)
            if (ok2 is None):
                return (None, db2, dp2, vt2, e2)
            else:
                return xav_air_collect_all_defs(tail(blks), fn_params_m, db2, dp2, vt2, fn_name)

# Check strict dominance of every SSA variable use in reachable blocks
def xav_air_check_uses_list(vars: XaiStrList, bid: int, pos: int, dom_b: XaiIntSet, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, fn_name: str, bname: str):
    if (vars is None):
        return None
    else:
        v = head(vars)
        if (not (v in def_blk)):
            return (fn_name + "/" + bname + ": use of undefined SSA value '" + v + "'")
        else:
            db = def_blk.get(v)
            dp = def_pos.get(v)
            if (al_num_eq(db, bid) and (dp < pos)):
                return xav_air_check_uses_list(tail(vars), bid, pos, dom_b, def_blk, def_pos, fn_name, bname)
            elif ((not al_num_eq(db, bid)) and (db in dom_b)):
                return xav_air_check_uses_list(tail(vars), bid, pos, dom_b, def_blk, def_pos, fn_name, bname)
            else:
                return (fn_name + "/" + bname + ": non-dominating SSA use of '" + v + "' (defined in blk#" + str(db) + ")")

# Verify that every SSA variable used by each instruction in a block is strictly dominated by its definition.
def xav_air_check_blk_dom_insts(insts: list[Any], bid: int, idx: int, dom_b: XaiIntSet, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, fn_name: str, bname: str):
    if (insts is None):
        return None
    else:
        ins = head(insts)
        uvs = (None if al_equal(nth(1, ins), "l.fence") else xav_air_opnds_vars_loop(nth(2, ins), None))
        e1 = xav_air_check_uses_list(uvs, bid, idx, dom_b, def_blk, def_pos, fn_name, bname)
        if (not (e1 is None)):
            return e1
        else:
            return xav_air_check_blk_dom_insts(tail(insts), bid, al_wrap((idx + 1)), dom_b, def_blk, def_pos, fn_name, bname)

# Verify strict SSA dominance for all instruction and terminator uses across every reachable block in an AIR function.
def xav_air_check_all_dom(blks: list[Any], reach: XaiIntSet, dom_m: XaiDomMap, def_blk: XaiStrIntMap, def_pos: XaiStrIntMap, fn_name: str):
    if (blks is None):
        return None
    else:
        blk = head(blks)
        bid = nth(0, blk)
        bname = nth(1, blk)
        insts = nth(3, blk)
        term = nth(4, blk)
        if (not (bid in reach)):
            return xav_air_check_all_dom(tail(blks), reach, dom_m, def_blk, def_pos, fn_name)
        else:
            dom_b = dom_m.get(bid)
            e1 = xav_air_check_blk_dom_insts(insts, bid, 0, dom_b, def_blk, def_pos, fn_name, bname)
            if (not (e1 is None)):
                return e1
            else:
                _ok, _tgts, tvs, _et = xav_air_term_info(term)
                e2 = xav_air_check_uses_list(tvs, bid, 1000000, dom_b, def_blk, def_pos, fn_name, bname)
                if (not (e2 is None)):
                    return e2
                else:
                    return xav_air_check_all_dom(tail(blks), reach, dom_m, def_blk, def_pos, fn_name)

# These operations safepoint independently of their operands, attributes and callees.
# local
def xav_air_op_always_sp_p(op: str) -> bool:
    return (
        al_equal(op, "call.clo") or
        (
            al_equal(op, "h.mv.call") or
            (
                al_equal(op, "tailcall.clo") or
                (
                    al_equal(op, "call.ext") or
                    (
                        al_equal(op, "l.alloc") or
                        (
                            al_equal(op, "l.alloc.fill") or
                            (
                                al_equal(op, "h.cons") or
                                (
                                    al_equal(op, "h.clo.new") or
                                    (
                                        al_equal(op, "h.add") or
                                        (
                                            al_equal(op, "h.sub") or
                                            (
                                                al_equal(op, "h.mul") or
                                                (
                                                    al_equal(op, "h.div") or
                                                    (
                                                        al_equal(op, "h.mod") or
                                                        (
                                                            al_equal(op, "h.f64.box") or
                                                            (
                                                                al_equal(op, "h.map.put") or
                                                                (
                                                                    al_equal(op, "h.map.put.reuse") or
                                                                    (
                                                                        al_equal(op, "h.rev.reuse") or
                                                                        (
                                                                            al_equal(op, "h.str.cat") or
                                                                            (
                                                                                al_equal(op, "h.struct.new") or
                                                                                (
                                                                                    al_equal(op, "h.vec.new") or
                                                                                    (
                                                                                        al_equal(op, "h.vec.set") or
                                                                                        (
                                                                                            al_equal(op, "h.vec.set.reuse") or
                                                                                            (al_equal(op, "h.arena.exit") or al_equal(op, "h.catch.exit"))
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

# Classify safepointing AIR instructions (matches src/xa_air.aln xa-air-v-is-safepoint-p for the unprivileged modules
# alien-ir-verify accepts: a `nogc` attribute is honored only in privileged modules, so every call.rt is a safepoint).
def xav_air_inst_is_safepoint_p(ins: list[Any], fn_eff_map: XaiStrSet) -> bool:
    op = nth(1, ins)
    args = nth(2, ins)
    cls = nth(3, ins)
    if (al_equal(op, "call") or al_equal(op, "call.u")):
        c0 = al_list_head_or(args, None)
        if (pairp(c0) and al_equal(xav_air_id(head(c0)), "sym") and pairp(tail(c0))):
            cn = xav_air_id(nth(1, c0))
            if ((not (cn is None)) and (cn in fn_eff_map)):
                return al_or(fn_eff_map.get(cn), lambda: xav_air_clauses_has_attr_p(cls, "safepoint"))
            else:
                return True
        else:
            return True
    elif (al_equal(op, "call.clo") or
        al_equal(op, "h.mv.call") or
        al_equal(op, "call.rt") or
        al_equal(op, "call.ext")):
        return True
    elif al_equal(op, "call.ext.raw"):
        return None
    else:
        return xav_air_op_always_sp_p(op)

# Return true when an AIR opcode is any call instruction (`call`, `call.u`, `call.clo`, `call.rt`, `call.ext`, `call.ext.raw`, `h.mv.call`) subject to Rule P1 call-argument checks.
def xav_air_is_any_call_p(op: str) -> bool:
    return (
        al_equal(op, "call") or
        (
            al_equal(op, "call.u") or
            (
                al_equal(op, "call.clo") or
                (
                    al_equal(op, "call.rt") or
                    (al_equal(op, "call.ext") or (al_equal(op, "call.ext.raw") or al_equal(op, "h.mv.call")))
                )
            )
        )
    )

# Rule P1 + Alloc->Init->Tag Forward CFG Dataflow
# State at each block: (list defd-ptrs poisoned-ptrs untagged-allocs)
def xav_air_p1_check_poisoned(vars: XaiStrList, pois: XaiStrSet, fn_name: str, bname: str):
    if (vars is None):
        return None
    elif (head(vars) in pois):
        return (fn_name + "/" + bname + ": Rule P1 violation: derived ptr '" + head(vars) + "' used after safepoint")
    else:
        return xav_air_p1_check_poisoned(tail(vars), pois, fn_name, bname)

# Enforce Rule P1 by rejecting any live raw heap `ptr` passed directly as an argument to a safepointing call or tailcall.
def xav_air_p1_check_call_args(vars: XaiStrList, defd: XaiStrSet, op: str, fn_name: str, bname: str):
    if (vars is None):
        return None
    elif (head(vars) in defd):
        return (fn_name + "/" + bname + ": Rule P1 violation: live heap ptr '" + head(vars) + "' passed to safepointing " + op)
    else:
        return xav_air_p1_check_call_args(tail(vars), defd, op, fn_name, bname)

# Record newly defined heap `ptr` results (excluding stack `l.alloca`) in `defd` and mark `l.alloc`/`l.alloc.fill` pointers as untagged until `l.tag`.
def xav_air_p1_add_dsts(dsts: XaiStrPairList, op: str, defd: XaiStrSet, untag: XaiStrSet) -> tuple[XaiStrSet, XaiStrSet]:
    if (dsts is None):
        return cons(defd, untag)
    else:
        d = head(dsts)
        nm = head(d)
        ty = tail(d)
        is_ptr = (al_equal(ty, "ptr") and al_bool((not al_equal(op, "l.alloca"))))
        is_alloc = (al_equal(op, "l.alloc") or al_equal(op, "l.alloc.fill"))
        return xav_air_p1_add_dsts(tail(dsts), op, (map_put(defd, nm, True) if al_truthy(is_ptr) else defd), (map_put(untag, nm, True) if (al_truthy(is_ptr) and al_truthy(is_alloc)) else untag))

# Abstractly step a block's instructions for Rule P1 and Alloc-Init-Tag: reject poisoned ptr uses, ptr call args, and untagged allocs at safepoints, poisoning live ptrs on GC.
def xav_air_p1_step_insts(insts: list[Any], defd: XaiStrSet, pois: XaiStrSet, untag: XaiStrSet, fn_eff_map: XaiStrSet, fn_name: str, bname: str):
    if (insts is None):
        return (True, [defd, pois, untag], None)
    else:
        ins = head(insts)
        dsts = nth(0, ins)
        op = nth(1, ins)
        args = nth(2, ins)
        sp_p = (
            xav_air_inst_is_safepoint_p(ins, fn_eff_map)
            if ((al_len(defd) > 0) or (al_len(untag) > 0))
            else None
        )
        check_call = (
            (al_bool((al_len(defd) > 0)) if al_truthy(xav_air_is_any_call_p(op)) else None)
            if al_truthy(sp_p)
            else None
        )
        uvs = (xav_air_opnds_vars_loop(args, None) if (al_truthy(check_call) or (al_len(pois) > 0)) else None)
        e1 = xav_air_p1_check_poisoned(uvs, pois, fn_name, bname)
        if (not (e1 is None)):
            return (None, None, e1)
        else:
            e2 = (xav_air_p1_check_call_args(uvs, defd, op, fn_name, bname) if al_truthy(check_call) else None)
            if (not (e2 is None)):
                return (None, None, e2)
            elif (al_truthy(sp_p) and (al_len(untag) > 0)):
                return (None, None, (fn_name + "/" + bname + ": Alloc-Init-Tag violation: untagged l.alloc ptr '" + head(map_keys(untag)) + "' live at safepoint " + op))
            else:
                untag1 = (
                    (lambda vn: (map_del(untag, vn) if (vn in untag) else untag))(str(head(args)))
                    if (al_equal(op, "l.tag") and pairp(args) and symbolp(head(args)))
                    else untag
                )
                pois1 = (xav_map_union(pois, defd) if al_truthy(sp_p) else pois)
                pois2 = xav_air_p1_del_dsts(dsts, pois1)
                defd1 = ({} if al_truthy(sp_p) else defd)
                du2 = xav_air_p1_add_dsts(dsts, op, defd1, untag1)
                return xav_air_p1_step_insts(tail(insts), head(du2), pois2, tail(du2), fn_eff_map, fn_name, bname)

# Clear poison bits for SSA names being freshly (re)defined by an instruction or block parameter list.
def xav_air_p1_del_dsts(dsts: XaiStrPairList, pois: XaiStrSet) -> XaiStrSet:
    if (dsts is None):
        return pois
    else:
        nm = head(head(dsts))
        return xav_air_p1_del_dsts(tail(dsts), (map_del(pois, nm) if (nm in pois) else pois))

# Join two Rule P1 abstract states at a CFG merge by unioning their live-ptr, poisoned-ptr, and untagged-alloc sets.
def xav_air_p1_st_merge(s1: XaiP1State, s2: XaiP1State) -> XaiP1State:
    return [
        xav_map_union(nth(0, s1), nth(0, s2)),
        xav_map_union(nth(1, s1), nth(1, s2)),
        xav_map_union(nth(2, s1), nth(2, s2))
    ]

# Check exact equality of two Rule P1 3-set abstract states to detect fixed-point convergence.
def xav_air_p1_st_eq_p(s1: XaiP1State, s2: XaiP1State) -> bool:
    return (
        (
            xav_set_eq_p(nth(2, s1), nth(2, s2))
            if al_truthy(xav_set_eq_p(nth(1, s1), nth(1, s2)))
            else None
        )
        if al_truthy(xav_set_eq_p(nth(0, s1), nth(0, s2)))
        else None
    )

# Insert any `ptr`-typed block parameters into the active live-heap-pointer set at block entry.
def xav_air_p1_add_param_ptrs(bparams: XaiStrPairList, defd: XaiStrSet) -> XaiStrSet:
    if (bparams is None):
        return defd
    else:
        p = head(bparams)
        return xav_air_p1_add_param_ptrs(tail(bparams), (map_put(defd, head(p), True) if al_equal(tail(p), "ptr") else defd))

# Propagate a block's Rule P1 exit state into successor blocks (poisoning live ptrs along exception-handler edges) and enqueue changed successors.
def xav_air_p1_prop_succs(sids: XaiIntList, out_st: XaiP1State, is_handler_p: bool, in_m: XaiP1StateMap, wl: XaiIntList):
    if (sids is None):
        return (in_m, wl)
    else:
        sb = head(sids)
        est = (
            [{}, xav_map_union(nth(1, out_st), nth(0, out_st)), nth(2, out_st)]
            if al_truthy(is_handler_p)
            else out_st
        )
        if (not (sb in in_m)):
            return xav_air_p1_prop_succs(tail(sids), out_st, is_handler_p, map_put(in_m, sb, est), cons(sb, wl))
        else:
            old = in_m.get(sb)
            mrg = xav_air_p1_st_merge(old, est)
            if al_truthy(xav_air_p1_st_eq_p(old, mrg)):
                return xav_air_p1_prop_succs(tail(sids), out_st, is_handler_p, in_m, wl)
            else:
                return xav_air_p1_prop_succs(tail(sids), out_st, is_handler_p, map_put(in_m, sb, mrg), cons(sb, wl))

# Determine whether an AIR terminator (`tailcall*`) can trigger GC using transitive callee effects and explicit
# `safepoint` attributes; as for call.rt, a `nogc` tailcall.rt still safepoints in an unprivileged module.
def xav_air_term_is_safepoint_p(term: list[Any], fn_eff_map: XaiStrSet) -> bool:
    op = nth(1, term)
    args = nth(2, term)
    cls = nth(3, term)
    if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")):
        c0 = al_list_head_or(args, None)
        if (pairp(c0) and al_equal(xav_air_id(head(c0)), "sym") and pairp(tail(c0))):
            cn = xav_air_id(nth(1, c0))
            if ((not (cn is None)) and (cn in fn_eff_map)):
                return al_or(fn_eff_map.get(cn), lambda: xav_air_clauses_has_attr_p(cls, "safepoint"))
            else:
                return True
        else:
            return True
    elif (al_equal(op, "tailcall.clo") or al_equal(op, "tailcall.rt")):
        return True
    else:
        return None

# Worklist step budget for the Rule P1 dataflow of an `nblks`-block function holding `nptr` ptr-typed values. The
# union lattice is monotone (a block's in-state grows at most 3 x `nptr` times), so the budget only guards against
# runaway input: per block, the larger of 64 visits (a 1047-block recv-match-heavy `xa-cli-main` converges in about
# 25k) and 2 + 3 x `nptr`, instead of a flat 20000 that falsely rejected valid large functions.
def xav_air_p1_step_bound(nblks: int, nptr: int) -> int:
    per = al_wrap((2 + al_wrap((3 * nptr))))
    return al_wrap((20000 + al_wrap((nblks * (per if (per > 64) else 64)))))

# Worklist dataflow driver verifying Rule P1 and Alloc-Init-Tag across all reachable blocks, terminators, and handler edges of an AIR function.
def xav_air_p1_wl_loop(wl: XaiIntList, blk_m: XaiInstMap, b2i: XaiStrIntMap, fn_eff_map: XaiStrSet, in_m: XaiP1StateMap, fn_name: str, steps: int):
    if (wl is None):
        return None
    elif (steps <= 0):
        return (fn_name + ": AIR P1 fixed-point exceeded iteration bound")
    else:
        bid = head(wl)
        rem = tail(wl)
        blk = blk_m.get(bid)
        bname = nth(1, blk)
        bparams = nth(2, blk)
        insts = nth(3, blk)
        term = nth(4, blk)
        ist = in_m.get(bid)
        defd0 = xav_air_p1_add_param_ptrs(bparams, nth(0, ist))
        pois0 = xav_air_p1_del_dsts(bparams, nth(1, ist))
        ok_s, out_st, err_s = xav_air_p1_step_insts(insts, defd0, pois0, nth(2, ist), fn_eff_map, fn_name, bname)
        if (ok_s is None):
            return err_s
        else:
            _ok, ttgts, tvs, _et = xav_air_term_info(term)
            e_tv = xav_air_p1_check_poisoned(tvs, nth(1, out_st), fn_name, bname)
            t_sp = xav_air_term_is_safepoint_p(term, fn_eff_map)
            e_tc = (e_tv if (not (e_tv is None)) else (None if (not al_truthy(t_sp)) else (xav_air_p1_check_call_args(tvs, nth(0, out_st), nth(1, term), fn_name, bname) if (not (xav_air_p1_check_call_args(tvs, nth(0, out_st), nth(1, term), fn_name, bname) is None)) else ((fn_name + "/" + bname + ": Alloc-Init-Tag violation: untagged l.alloc ptr '" + head(map_keys(nth(2, out_st))) + "' live at safepointing " + nth(1, term)) if (al_len(nth(2, out_st)) > 0) else None))))
            if (not (e_tc is None)):
                return e_tc
            else:
                tsids = xav_air_tgts_to_ids(ttgts, b2i, None)
                hsids = xav_air_tgts_to_ids(xav_air_collect_inst_blk_refs(insts, None), b2i, None)
                im1, wl1 = xav_air_p1_prop_succs(tsids, out_st, None, in_m, rem)
                im2, wl2 = xav_air_p1_prop_succs(hsids, out_st, True, im1, wl1)
                return xav_air_p1_wl_loop(wl2, blk_m, b2i, fn_eff_map, im2, fn_name, al_wrap((steps - 1)))

# Map a list of `(block-name . args)` edge targets to their numeric block IDs via `b2i`.
def xav_air_tgts_to_ids(tgts: list[tuple[str, list[Any]]], b2i: XaiStrIntMap, acc: XaiIntList) -> XaiIntList:
    if (tgts is None):
        return reverse(acc)
    else:
        return xav_air_tgts_to_ids(tail(tgts), b2i, cons(b2i.get(head(head(tgts))), acc))

# Build a block-ID-to-block-record lookup map for O(1) block access during worklist verification.
def xav_air_index_blks_m(blks: list[Any], m: XaiInstMap) -> XaiInstMap:
    if (blks is None):
        return m
    else:
        return xav_air_index_blks_m(tail(blks), map_put(m, nth(0, head(blks)), head(blks)))

# Count the SSA values declared `ptr` (an unordered map-fold: a count needs no sorted key list). The P1 merge only
# unions the live, poisoned and untagged sets (all ptr names), so each block's in-state grows at most 3x this many
# times: the worklist budget scales with it.
def xav_air_count_ptr_vals(val_ty: XaiStrStrMap) -> int:
    return al_map_fold((lambda acc, _k, v: (al_wrap((acc + 1)) if al_equal(v, "ptr") else acc)), 0, val_ty)

# AIR op table mirrored from xa-air-op-info (src/xa_air.aln): (name min-args max-args privileged-p); max -1 = unbounded.
# One deliberate difference: the C calls call.ext and call.ext.raw (privileged in the compiler, whose FFI lowering
# marks its module privileged) are admitted with the C callee trusted, typed by xav-air-ext-call-typing-err.
def xav_air_op_rows() -> list[Any]:
    return [
        ["h.fx.add", 2, 2, None],
        ["h.fx.sub", 2, 2, None],
        ["h.fx.mul", 2, 2, None],
        ["h.fx.div", 2, 2, None],
        ["h.fx.mod", 2, 2, None],
        ["h.fx.and", 2, 2, None],
        ["h.fx.or", 2, 2, None],
        ["h.fx.xor", 2, 2, None],
        ["h.fx.shl", 2, 2, None],
        ["h.fx.shr", 2, 2, None],
        ["h.fx.eq", 2, 2, None],
        ["h.fx.lt", 2, 2, None],
        ["h.fx.le", 2, 2, None],
        ["h.fx.gt", 2, 2, None],
        ["h.fx.ge", 2, 2, None],
        ["h.const", 1, 1, None],
        ["h.check", 2, 2, None],
        ["h.cons", 2, 2, None],
        ["h.car", 1, 1, None],
        ["h.cdr", 1, 1, None],
        ["h.clo.new", 1, -1, None],
        ["h.catch.enter", 1, 1, None],
        ["h.catch.exit", 0, -1, None],
        ["h.catch-ret", 0, -1, None],
        ["h.case", 2, -1, None],
        ["h.add", 2, 2, None],
        ["h.arena.enter", 0, 0, None],
        ["h.arena.exit", 1, -1, None],
        ["h.div", 2, 2, None],
        ["h.eq", 2, 2, None],
        ["h.equal", 2, 2, None],
        ["h.f64.box", 1, 1, None],
        ["h.f64.unbox", 1, 1, None],
        ["h.fuel", 0, 1, None],
        ["h.ge", 2, 2, None],
        ["h.gt", 2, 2, None],
        ["h.is", 2, 2, None],
        ["h.le", 2, 2, None],
        ["h.lt", 2, 2, None],
        ["h.mul", 2, 2, None],
        ["h.mod", 2, 2, None],
        ["h.map.get", 2, 2, None],
        ["h.map.put", 3, 3, None],
        ["h.map.put.reuse", 3, 3, None],
        ["h.mv.call", 1, -1, None],
        ["h.null?", 1, 1, None],
        ["h.num.eq", 2, 2, None],
        ["h.ne", 2, 2, None],
        ["h.refine", 2, 2, None],
        ["h.rev.reuse", 1, 2, None],
        ["h.sub", 2, 2, None],
        ["h.str.len", 1, 1, None],
        ["h.str.byte", 2, 2, None],
        ["h.str.cat", 2, -1, None],
        ["h.struct.new", 1, -1, None],
        ["h.struct.get", 2, 3, None],
        ["h.vec.new", 0, -1, None],
        ["h.vec.ref", 2, 2, None],
        ["h.vec.len", 1, 1, None],
        ["h.vec.set", 3, 3, None],
        ["h.vec.set.reuse", 3, 3, None],
        ["l.add", 2, 2, None],
        ["l.add.ovf", 2, 2, None],
        ["l.add.c", 2, 2, None],
        ["l.and", 2, 2, None],
        ["l.alloc", 2, 2, None],
        ["l.alloc.fill", 3, 3, None],
        ["l.addr", 1, 1, None],
        ["l.alloca", 1, 1, True],
        ["l.bitcast", 1, 2, None],
        ["l.bswap", 1, 1, None],
        ["l.cas", 5, 5, None],
        ["l.clz", 1, 1, None],
        ["l.ctz", 1, 1, None],
        ["l.cycles", 0, 0, None],
        ["l.clo.self", 0, 0, None],
        ["l.cpu.has", 1, 1, None],
        ["l.cvt.i64.f64", 1, 1, None],
        ["l.cvt.f64.i64", 1, 1, None],
        ["l.cvt.f32.f64", 1, 1, None],
        ["l.cvt.f64.f32", 1, 1, None],
        ["l.eq", 2, 2, None],
        ["l.fadd", 2, 2, None],
        ["l.fsub", 2, 2, None],
        ["l.fmul", 2, 2, None],
        ["l.fdiv", 2, 2, None],
        ["l.fsqrt", 1, 1, None],
        ["l.ffloor", 1, 1, None],
        ["l.fceil", 1, 1, None],
        ["l.ftrunc", 1, 1, None],
        ["l.fma", 3, 3, None],
        ["l.fmsub", 3, 3, None],
        ["l.fmin", 2, 2, None],
        ["l.fmax", 2, 2, None],
        ["l.fcmp", 2, 3, None],
        ["l.fence", 0, 1, None],
        ["l.fp.get", 0, 0, True],
        ["l.fix.word", 1, 1, None],
        ["l.ge", 2, 2, None],
        ["l.gt", 2, 2, None],
        ["l.hp.get", 0, 0, True],
        ["l.hp.set", 1, 1, True],
        ["l.hl.get", 0, 0, True],
        ["l.hl.set", 1, 1, True],
        ["l.i64.to.ptr", 1, 1, True],
        ["l.icache.flush", 2, 2, True],
        ["l.isa", 0, 4, True],
        ["l.le", 2, 2, None],
        ["l.lt", 2, 2, None],
        ["l.load", 3, 3, None],
        ["l.load.imm", 3, 3, None],
        ["l.load.vol", 3, 3, None],
        ["l.loadx", 4, 5, None],
        ["l.load.acq", 3, 3, None],
        ["l.load.sc", 3, 3, None],
        ["l.memcpy", 3, 3, None],
        ["l.memset", 3, 3, None],
        ["l.mul", 2, 2, None],
        ["l.mul.ovf", 2, 2, None],
        ["l.mulh", 2, 2, None],
        ["l.ne", 2, 2, None],
        ["l.neg", 1, 1, None],
        ["l.not", 1, 1, None],
        ["l.or", 2, 2, None],
        ["l.popcnt", 1, 1, None],
        ["l.ptr.to.i64", 1, 1, True],
        ["l.ptr.add", 2, 2, True],
        ["l.rotr32", 2, 2, None],
        ["l.sar", 2, 2, None],
        ["l.sdiv", 2, 2, None],
        ["l.select", 3, 3, None],
        ["l.sext", 1, 2, None],
        ["l.shl", 2, 2, None],
        ["l.shr", 2, 2, None],
        ["l.spin-hint", 0, 0, None],
        ["l.srem", 2, 2, None],
        ["l.store", 4, 4, None],
        ["l.storex", 5, 6, None],
        ["l.store.wb", 3, 4, None],
        ["l.store.rel", 4, 4, None],
        ["l.store.sc", 4, 4, None],
        ["l.store.vol", 4, 4, None],
        ["l.sub", 2, 2, None],
        ["l.sub.ovf", 2, 2, None],
        ["l.sub.c", 2, 2, None],
        ["l.sym.addr", 1, 1, True],
        ["l.sys", 1, 7, None],
        ["l.tag", 2, 2, None],
        ["l.tc.load", 1, 3, None],
        ["l.tc.store", 2, 4, None],
        ["l.trunc", 1, 2, None],
        ["l.udiv", 2, 2, None],
        ["l.uge", 2, 2, None],
        ["l.ugt", 2, 2, None],
        ["l.ule", 2, 2, None],
        ["l.ult", 2, 2, None],
        ["l.umulh", 2, 2, None],
        ["l.urem", 2, 2, None],
        ["l.val.bits", 1, 1, None],
        ["l.val.from.i64", 1, 1, True],
        ["l.xadd", 4, 4, None],
        ["l.xchg", 4, 4, None],
        ["l.xor", 2, 2, None],
        ["l.zext", 1, 2, None],
        ["v.load", 3, 3, None],
        ["v.store", 4, 4, None],
        ["v.add", 2, 2, None],
        ["v.sub", 2, 2, None],
        ["v.mul", 2, 2, None],
        ["v.min", 2, 2, None],
        ["v.max", 2, 2, None],
        ["v.div", 2, 2, None],
        ["v.sqrt", 1, 1, None],
        ["v.sdot", 3, 3, None],
        ["v.f16.widen", 2, 2, None],
        ["v.f16.narrow", 2, 2, None],
        ["l.f16.widen", 1, 1, None],
        ["l.f16.narrow", 1, 1, None],
        ["v.or", 2, 2, None],
        ["v.and", 2, 2, None],
        ["v.xor", 2, 2, None],
        ["v.fma", 3, 3, None],
        ["v.broadcast", 1, 2, None],
        ["v.pack", 3, 3, None],
        ["v.packh", 3, 3, None],
        ["v.cmpeq", 2, 2, None],
        ["v.cmpgt", 2, 2, None],
        ["v.movemask", 1, 2, None],
        ["v.reduce", 1, 3, None],
        ["v.widen", 1, 2, None],
        ["v.extract", 3, 3, None],
        ["v.zeroupper", 0, 0, None],
        ["call", 1, -1, None],
        ["call.u", 1, -1, None],
        ["call.clo", 1, -1, None],
        ["call.rt", 1, -1, None],
        ["call.ext", 2, -1, None],
        ["call.ext.raw", 2, -1, None],
        ["jump", 1, -1, None],
        ["br", 3, 3, None],
        ["switch", 2, -1, None],
        ["ret", 0, -1, None],
        ["tailcall", 1, -1, None],
        ["tailcall.u", 1, -1, None],
        ["tailcall.clo", 1, -1, None],
        ["tailcall.rt", 1, -1, None],
        ["trap", 1, -1, None],
        ["unreachable", 0, 0, None]
    ]

# Build the op-name -> (vec min-args max-args privileged-p) lookup map used by the type-discipline pass.
def xav_air_build_op_map(rows: list[Any], m: dict[str, list[Any]]) -> dict[str, list[Any]]:
    if (rows is None):
        return m
    else:
        r = head(rows)
        return xav_air_build_op_map(tail(rows), map_put(m, head(r), [nth(1, r), nth(2, r), nth(3, r)]))

# TC slot table mirrored from xa-air-tc-slot-info, xa-air-tc-slot-qwords and xa-air-tc-slot-public-p
# (src/xa_air.aln): (name gc-scanned-p qwords public-p).
def xav_air_tc_slot_rows() -> list[Any]:
    return [
        ["arena-base", None, 1, None],
        ["arena-depth", None, 1, None],
        ["arena-epoch", None, 1, None],
        ["arena-epoch-gen", None, 1, None],
        ["arena-epochs", None, 64, None],
        ["arena-stack", None, 256, None],
        ["base", None, 1, None],
        ["caps-mask", None, 1, None],
        ["catch-records", None, 6836, None],
        ["catch-top", None, 1, None],
        ["efw", None, 8, None],
        ["equal-depth", None, 1, None],
        ["errbuf", None, 128, None],
        ["extra-argc", None, 1, True],
        ["extra-args", True, 1024, True],
        ["ffi-cleanup-top", None, 1, None],
        ["ffi-depth", None, 1, None],
        ["ffi-host-gs", None, 1, None],
        ["ffi-last-err", None, 1, None],
        ["ffi-saved-fp", None, 1, None],
        ["ffi-saved-hl", None, 1, None],
        ["ffi-saved-hp", None, 1, None],
        ["ffi-tramp-prev", None, 1, None],
        ["fmt-depth", None, 1, None],
        ["gc-bytes-alloc", None, 1, None],
        ["gc-bytes-live", None, 1, None],
        ["gc-major-cnt", None, 1, None],
        ["gc-minor-cnt", None, 1, None],
        ["is-major", None, 1, None],
        ["jit-chain", True, 1, None],
        ["jit-roots", True, 2, None],
        ["mv-count", None, 1, True],
        ["mv-marker", None, 1, True],
        ["mv-roots", True, 4, True],
        ["non-main", None, 1, None],
        ["nursery-end", None, 1, None],
        ["nursery-size", None, 1, None],
        ["nursery-start", None, 1, None],
        ["old-alt-end", None, 1, None],
        ["old-alt-start", None, 1, None],
        ["old-bump", None, 1, None],
        ["old-end", None, 1, None],
        ["old-start", None, 1, None],
        ["remset-buf", None, 1, None],
        ["remset-cap", None, 1, None],
        ["remset-count", None, 1, None],
        ["root-stash", True, 1, None],
        ["sandbox", None, 10, None],
        ["sb-stack-limit", None, 1, None],
        ["semi-size", None, 1, None],
        ["stack-limit", None, 1, None],
        ["thread-kind", None, 1, None],
        ["weak-sym-dirty", None, 1, None],
        ["weak-sym-head", None, 1, None]
    ]

# Find the TC slot row named `name` in `rows`, or nil for an unknown slot.
def xav_air_tc_slot_row(name: str, rows: list[Any]) -> Any:
    if (rows is None):
        return None
    elif al_equal(head(head(rows)), name):
        return head(rows)
    else:
        return xav_air_tc_slot_row(name, tail(rows))

# Static builtin closure names, covering every xa-builtin-info entry (src/xa_comp_mac.aln) whose closure label
# xa-air-rt-bclo-table (src/xa_air_rt_link.aln) defines, plus the xa-air-l-builtin-sym-p helper tables
# (src/xa_air_lower.aln); every entry is a 0-capture runtime closure taking and returning tagged vals.
def xav_air_builtin_clo_names() -> XaiStrList:
    return [
        "*",
        "+",
        "-",
        "/",
        "<",
        "<=",
        "=",
        ">",
        ">=",
        "__xa_contract_fail",
        "__xa_contract_nonnegative",
        "__xa_fixp",
        "__xa_future",
        "__xa_map_get_str_range",
        "__xa_par_ref",
        "__xa_par_run",
        "__xa_par_vec",
        "__xa_recv_deadline",
        "__xa_recv_mbox_raw",
        "__xa_recv_stash_put",
        "__xa_recv_stash_take",
        "__xa_slice_chk",
        "__xa_str_range_eq",
        "__xa_str_range_to_str",
        "__xa_str_range_to_sym",
        "adler32-combine",
        "adler32-update",
        "append",
        "append-file",
        "apply",
        "assoc",
        "at",
        "bits->f64",
        "byte",
        "bytes-ascii-downcase",
        "bytes-ascii-upcase",
        "bytes-byte",
        "bytes-concat",
        "bytes-f32-at",
        "bytes-f64-at",
        "bytes-f64be-at",
        "bytes-find-byte",
        "bytes-find-byte-in",
        "bytes-find-html-special",
        "bytes-find-json-special",
        "bytes-find-non-ascii",
        "bytes-i64-at",
        "bytes-patch-u32",
        "bytes-scan-atom",
        "bytes-sha256-from-midstate",
        "bytes-sha256-midstate",
        "bytes-sha256-slice",
        "bytes-skip-json-ws",
        "bytes-skip-ws",
        "bytes-span-eq",
        "bytes-u16-at",
        "bytes-u16be-at",
        "bytes-u32",
        "bytes-u32-at",
        "bytes-u32be-at",
        "bytes-u56-at",
        "bytes-u64",
        "bytes-u64-at",
        "bytes-write-file",
        "bytes-xxh32",
        "bytes-xxh64",
        "bytes-xxh64-low",
        "caar",
        "cadr",
        "car",
        "cat",
        "cdar",
        "cddr",
        "cdr",
        "char-code",
        "char-code-at",
        "cli-args",
        "cons",
        "crc32-ieee-str",
        "crc32-ieee-u8-vec",
        "crc32c-str",
        "crc32c-u8-vec",
        "del",
        "elt",
        "eq",
        "equal",
        "error",
        "f16-bits->f32",
        "f32->f16-bits",
        "f32-fma",
        "f32-vec-add",
        "f32-vec-dot",
        "f32-vec-from-list",
        "f32-vec-len",
        "f32-vec-make",
        "f32-vec-ref",
        "f32-vec-scale",
        "f32-vec-set",
        "f32-vec-sum",
        "f32-vecp",
        "f64",
        "f64*",
        "f64+",
        "f64-",
        "f64->bits",
        "f64->int",
        "f64->str",
        "f64-fma",
        "f64-vec-add",
        "f64-vec-axpy",
        "f64-vec-dot",
        "f64-vec-from-list",
        "f64-vec-len",
        "f64-vec-make",
        "f64-vec-mul",
        "f64-vec-ref",
        "f64-vec-scale",
        "f64-vec-set",
        "f64-vec-sum",
        "f64-vecp",
        "f64/",
        "f64<",
        "f64=",
        "f64>",
        "f64p",
        "f64sqrt",
        "f64-floor",
        "f64-ceil",
        "f64-trunc",
        "fd-close",
        "fd-fallocate",
        "fd-fallocate-keep-size",
        "fd-fdatasync",
        "fd-flock",
        "fd-fsync-dir",
        "fd-ftruncate",
        "fd-mmap-len",
        "fd-mmap-read-f64-vec",
        "fd-mmap-read-i64",
        "fd-mmap-read-i64-vec",
        "fd-mmap-read-u8",
        "fd-mmap-ro",
        "fd-munmap",
        "fd-open",
        "fd-pread",
        "fd-pread-u8",
        "fd-pwrite",
        "fd-pwrite-u8",
        "fd-pwrite-u8-slice",
        "fd-size",
        "fd-write-append",
        "ffi-alloc-buf",
        "ffi-copy-at",
        "ffi-f64-dot-norm-ptr",
        "ffi-f64-dot-ptr",
        "ffi-find-json-special",
        "ffi-free-buf",
        "ffi-handle-free",
        "ffi-handle-get",
        "ffi-handle-new",
        "ffi-handle-poison",
        "ffi-handle-put",
        "ffi-handle-set",
        "ffi-handle-take",
        "ffi-handle-valid-p",
        "ext-bytes-cmp-str-range",
        "ext-bytes-crc32c",
        "ext-bytes-eq",
        "ext-bytes-eq-str-at",
        "ext-bytes-f32-beam-search",
        "ext-bytes-f32-certify-slab",
        "ext-bytes-f32-dot-at",
        "ext-bytes-f32-dot-batch",
        "ext-bytes-f32-l2-at",
        "ext-bytes-from-str",
        "ext-bytes-i64-at",
        "ext-bytes-len",
        "ext-bytes-p",
        "ext-bytes-slice",
        "ext-bytes-to-str",
        "ext-bytes-u16-at",
        "ext-bytes-u32-at",
        "ext-bytes-u64-at",
        "ext-bytes-u8-at",
        "ffi-ext-bytes-wrap",
        "mut-bytes-color-conv!",
        "mut-bytes-copy-from!",
        "mut-bytes-fill!",
        "mut-bytes-i64-at",
        "mut-bytes-len",
        "mut-bytes-p",
        "mut-bytes-png-unfilter-row!",
        "mut-bytes-set-i64!",
        "mut-bytes-set-u16!",
        "mut-bytes-set-u32!",
        "mut-bytes-set-u8!",
        "mut-bytes-swizzle4!",
        "mut-bytes-u16-at",
        "mut-bytes-u32-at",
        "mut-bytes-u8-at",
        "mut-bytes-yuv420-to-rgba!",
        "ffi-memcpy",
        "ffi-memeq",
        "ffi-memset",
        "ffi-parse-f64-to",
        "ffi-parse-i64-to",
        "ffi-read-i32",
        "ffi-read-i64-fx",
        "ffi-read-leb128-to",
        "ffi-read-u32",
        "ffi-read-zigzag-array",
        "ffi-read-zigzag-to",
        "ffi-scan-copy-json-str",
        "ffi-secret-alloc",
        "ffi-skip-json-ws",
        "ffi-span-eq",
        "ffi-state-get",
        "ffi-state-set",
        "ffi-write-i32",
        "ffi-write-i64-dec",
        "ffi-write-leb128",
        "ffi-write-zigzag",
        "ffi-write-zigzag-array",
        "ffi-write-zigzag-from",
        "ffi-null-ptr",
        "ffi-ptr-add",
        "ffi-ptr-null?",
        "ffi-read-bytes",
        "ffi-read-cstr",
        "ffi-read-f32",
        "ffi-read-f64",
        "ffi-read-f64-vec",
        "ffi-read-f64-vec-into!",
        "ffi-read-i64",
        "ffi-read-i64-vec",
        "ffi-read-str",
        "ffi-read-u32-be",
        "ffi-read-u64-be",
        "ffi-read-u8",
        "ffi-write-bytes",
        "ffi-write-f32",
        "ffi-write-f64",
        "ffi-write-f64-vec",
        "ffi-write-i64",
        "ffi-write-i64-vec",
        "ffi-write-u32-be",
        "ffi-write-u64-be",
        "ffi-write-u8",
        "ffi-zeroize!",
        "ffi-aes128-gcm-seal",
        "ffi-aes128-gcm-open",
        "ffi-aes256-gcm-seal",
        "ffi-aes256-gcm-open",
        "ffi-chacha20-poly1305-seal",
        "ffi-chacha20-poly1305-open",
        "ffi-sha256",
        "ffi-hmac-sha256",
        "force",
        "format-program",
        "format-sexp",
        "funcall",
        "functionp",
        "futurep",
        "fx*",
        "fx+",
        "fx-",
        "fx/",
        "fx<",
        "fx<=",
        "fx=",
        "fx>",
        "fx>=",
        "fxand",
        "fxmod",
        "fxmulhi",
        "fxor",
        "fxshl",
        "fxshr",
        "fxxor",
        "get",
        "has",
        "hmac-sha256",
        "i32-vec-add",
        "i32-vec-dot",
        "i32-vec-from-list",
        "i32-vec-jpeg-idct8x8",
        "i32-vec-len",
        "i32-vec-make",
        "i32-vec-ref",
        "i32-vec-set",
        "i32-vec-sum",
        "i32-vec-vp8l-xform",
        "i32-vecp",
        "i64-clz",
        "i64-ctz",
        "i64-popcnt",
        "i64-vec-from-list",
        "i64-vec-jpeg-fdct8x8",
        "i64-vec-len",
        "i64-vec-make",
        "i64-vec-ref",
        "i64-vec-set",
        "i64-vec-sum",
        "i64-vecp",
        "int",
        "integerp",
        "len",
        "length",
        "list",
        "make-map",
        "make-pid",
        "map",
        "map-del",
        "map-fold",
        "map-from-pairs",
        "map-get",
        "map-has",
        "map-keys",
        "map-len",
        "map-merge",
        "map-put",
        "mapp",
        "member",
        "mmap-file",
        "mod",
        "monitor",
        "node-connect",
        "node-listen",
        "not",
        "nth",
        "null",
        "number-to-string",
        "numberp",
        "pairp",
        "parse-lisp",
        "pfold",
        "pidp",
        "pmap",
        "pmap-vec",
        "print",
        "print-err",
        "proc-read-line",
        "proc-spawn",
        "proc-wait",
        "proc-write",
        "put",
        "read-file",
        "read-line",
        "recv",
        "recv-timeout",
        "reverse",
        "secret-slot-from-ffi",
        "self",
        "send",
        "sha256",
        "shm-ring-attach",
        "shm-ring-call",
        "shm-ring-close",
        "slice",
        "slice-eq",
        "slice-len",
        "slice-ref",
        "slice-to-string",
        "slice-to-symbol",
        "slicep",
        "spawn",
        "str",
        "strbuf-clear!",
        "strbuf-len",
        "strbuf-new",
        "strbuf-push-backref!",
        "strbuf-push-byte!",
        "strbuf-push-f32!",
        "strbuf-push-f64!",
        "strbuf-push-i64!",
        "strbuf-push-slice!",
        "strbuf-push-str!",
        "strbuf-push-u16!",
        "strbuf-push-u32!",
        "strbuf-push-u56!",
        "strbuf-push-u64!",
        "strbuf-to-str",
        "strbufp",
        "string-append",
        "string-downcase",
        "string-eq-at",
        "string-find",
        "string-join",
        "string-length",
        "string-ref",
        "string-to-number",
        "string-to-symbol",
        "stringp",
        "sub",
        "substring",
        "sym",
        "symbol-to-string",
        "symbolp",
        "sys-argv",
        "sys-exec",
        "sys-fd-read-bytes",
        "sys-fd-read-exact-ptr",
        "sys-fd-read-ptr",
        "sys-fd-write-bytes",
        "sys-fd-write-ptr",
        "sys-getcwd",
        "sys-lstat",
        "sys-mkdir",
        "sys-readdir",
        "sys-readlink",
        "sys-rename",
        "sys-stat",
        "sys-time-ns",
        "sys-unlink",
        "sys-wall-seconds",
        "u8-vec-byte-op",
        "u8-vec-copy-str",
        "u8-vec-deinterleave",
        "u8-vec-find",
        "u8-vec-from-list",
        "u8-vec-interleave",
        "u8-vec-len",
        "u8-vec-lut256",
        "u8-vec-macc-u8",
        "u8-vec-make",
        "u8-vec-png-unfilter-row",
        "u8-vec-ref",
        "u8-vec-resample-h",
        "u8-vec-resample-v16",
        "u8-vec-swizzle4",
        "u8-vec-vp8-lpf",
        "u8-vec-set",
        "u8-vec-sum",
        "u8-vecp",
        "unix-accept",
        "unix-close",
        "unix-connect",
        "unix-listen",
        "unix-read-line",
        "unix-read-line-bounded",
        "unix-write",
        "unix-write-bounded",
        "uring-batch-pread-u8",
        "uring-batch-pwrite-sync",
        "uring-probe",
        "vec",
        "vec-len",
        "vec-make",
        "vec-ref",
        "vec-set",
        "vecp",
        "write-file",
        "write-stdout",
        "xa-jit-call",
        "xa-jit-sandbox",
        "xa-jit-sandbox-isolated",
        "xa-jit-sandbox-stats",
        "xa-try",
        "xa-write-elf-raw",
        "bytes-aes128-cbc-mac",
        "bytes-aes128-ctr32be",
        "bytes-aes128-ecb-block",
        "bytes-aes128-ecb-decrypt-block",
        "bytes-aes256-ecb-block",
        "bytes-aes256-ecb-decrypt-block",
        "bytes-crc32c",
        "bytes-from-tvec",
        "bytes-to-f32-vec",
        "bytes-to-f64-vec",
        "bytes-to-i32-vec",
        "bytes-to-i64-vec",
        "f16-bits->f32",
        "f32->f16-bits",
        "f32-fma",
        "f64-fma",
        "f32-beam-search",
        "f32-beam-step",
        "f32-vec-dot-at",
        "f32-vec-dot-batch",
        "f32-vec-dot-rows",
        "f32-vec-rng-select",
        "f64-beam-merge",
        "f64-beam-pop",
        "f64-beam-reset",
        "f64-beam-sort",
        "f64-vec-dot-sel",
        "f64-vec-filter-sel",
        "f64-vec-mask-dot",
        "f64-vec-mask-filter",
        "f64-vec-mul-add1",
        "f64-vec-scatter-add",
        "f64-vec-scatter-add2",
        "fd-mmap-read-f32-vec",
        "fd-mmap-read-i32-vec",
        "i32-vec-filter-range",
        "i32-vec-filter-sel",
        "i32-vec-hist",
        "i32-vec-mask-range",
        "i32-vec-pack-cond",
        "i32-vec-argon2-fill-block",
        "i64-vec-count-distinct-sel",
        "i64-vec-ecc",
        "i64-vec-hash-sum",
        "i64-vec-ntt",
        "i64-vec-pqmul",
        "i64-vec-radix-part8",
        "u8-vec-adc-rows",
        "u8-vec-blit-2d",
        "u8-vec-copy",
        "u8-vec-copy-str-2d",
        "u8-vec-fill",
        "u8-vec-eq-range",
        "u8-vec-hamming-rows",
        "u8-vec-set-u16",
        "u8-vec-set-u32",
        "u8-vec-set-u56",
        "secret-slot-aead-seal-into",
        "secret-slot-aead-open-into",
        "secret-slot-quic-1rtt-seal-into",
        "secret-slot-quic-1rtt-open-into",
        "u64",
        "u64->i64",
        "u64-not",
        "u64-bswap",
        "u64+",
        "u64-",
        "u64*",
        "u64-mulhi",
        "u64-div",
        "u64-rem",
        "u64-add-carry",
        "u64-sub-borrow",
        "u64-and",
        "u64-or",
        "u64-xor",
        "u64-shl",
        "u64-shr",
        "u64-sar",
        "u64-rotl",
        "u64-rotr",
        "u64=",
        "u64<",
        "u64<=",
        "u64>",
        "u64>=",
        "u8-vec-u16-at",
        "u8-vec-u32-at",
        "u8-vec-u56-at",
        "i32-vec-jpeg-idct8x8",
        "i32-vec-vp8l-xform",
        "i64-vec-jpeg-fdct8x8",
        "u8-vec-png-unfilter-row",
        "u8-vec-vp8-lpf",
        "ext-bytes-f32-dot-at",
        "ext-bytes-f32-dot-batch",
        "ext-bytes-f32-l2-at",
        "uring-close",
        "uring-open",
        "uring-ring-pread-u8",
        "uring-ring-pwrite-sync",
        "vec-append",
        "vec-drop",
        "vec-push",
        "vec-sub",
        "vec-tail",
        "vec-take"
    ]

# Build a string lookup set from a list of names.
def xav_air_build_str_set(xs: XaiStrList, m: XaiStrSet) -> XaiStrSet:
    if (xs is None):
        return m
    else:
        return xav_air_build_str_set(tail(xs), map_put(m, head(xs), True))

# Tests whether `cn` uses the `__xa_b_` builtin-closure alias prefix.
def xav_air_bi_alias_p(cn: str) -> bool:
    return (al_bool((al_len(cn) >= 7)) and al_equal(al_sub(cn, 0, 7), "__xa_b_"))

# Tests whether an AIR operand names an SSA variable (a non-nil, non-t symbol).
def xav_air_var_opnd_p(x) -> bool:
    return (symbolp(x) and (al_bool((not (x is None))) and al_bool((not al_eq(x, True)))))

# Recognize canonical lane-typed vectors, excluding malformed vector type forms.
# local
def xav_air_vec_ty_p(ty) -> bool:
    return (xav_str_starts_with_p(ty, "vec:") if stringp(ty) else None)

# Canonical AIR value types: scalar machine types, boxed values, pointers and lane-typed vectors.
def xav_air_valid_ty_p(ty) -> bool:
    return (
        (
            True
            if al_equal(ty, "val")
            else (
                True
                if al_equal(ty, "ptr")
                else (
                    True
                    if al_equal(ty, "i64")
                    else (
                        True
                        if al_equal(ty, "i32")
                        else (
                            True
                            if al_equal(ty, "i16")
                            else (
                                True
                                if al_equal(ty, "i8")
                                else (
                                    True
                                    if al_equal(ty, "b1")
                                    else (True if al_equal(ty, "f64") else (True if al_equal(ty, "f32") else xav_air_vec_ty_p(ty)))
                                )
                            )
                        )
                    )
                )
            )
        )
        if stringp(ty)
        else None
    )

# Unboxed raw integer types i8..i64 (xa-air-v-raw-int-type-p).
def xav_air_raw_int_ty_p(ty) -> bool:
    return (al_equal(ty, "i64") or (al_equal(ty, "i32") or (al_equal(ty, "i16") or al_equal(ty, "i8"))))

# Byte width of a type that l.bitcast may reinterpret (i8..i64, f32, f64), or -1 for val, ptr, b1, vec and unknowns.
def xav_air_bitcast_bytes(ty) -> int:
    if (al_equal(ty, "i64") or al_equal(ty, "f64")):
        return 8
    elif (al_equal(ty, "i32") or al_equal(ty, "f32")):
        return 4
    elif al_equal(ty, "i16"):
        return 2
    elif al_equal(ty, "i8"):
        return 1
    else:
        return -1

# Whether type `ty` is in class `cls`: an exact type name, or "raw-int" (i8..i64), "float" (f32/f64), "scalar" (a raw
# integer or float), "mem-base" (val/ptr), "int-or-ptr", "i64-or-ptr", "val-or-i64", "val-or-raw-int",
# "b1-or-raw-int" or "i64-or-i8".
def xav_air_ty_in_p(ty, cls: str) -> bool:
    if (not stringp(ty)):
        return None
    elif al_equal(cls, "vec"):
        return xav_air_vec_ty_p(ty)
    elif al_equal(cls, "raw-int"):
        return xav_air_raw_int_ty_p(ty)
    elif al_equal(cls, "float"):
        return (al_equal(ty, "f64") or al_equal(ty, "f32"))
    elif al_equal(cls, "scalar"):
        return al_or(xav_air_raw_int_ty_p(ty), lambda: (al_equal(ty, "f64") or al_equal(ty, "f32")))
    elif al_equal(cls, "mem-base"):
        return (al_equal(ty, "val") or al_equal(ty, "ptr"))
    elif al_equal(cls, "int-or-ptr"):
        return al_or(xav_air_raw_int_ty_p(ty), lambda: al_equal(ty, "ptr"))
    elif al_equal(cls, "i64-or-ptr"):
        return (al_equal(ty, "i64") or al_equal(ty, "ptr"))
    elif al_equal(cls, "val-or-i64"):
        return (al_equal(ty, "val") or al_equal(ty, "i64"))
    elif al_equal(cls, "val-or-raw-int"):
        return (True if al_equal(ty, "val") else xav_air_raw_int_ty_p(ty))
    elif al_equal(cls, "b1-or-raw-int"):
        return (True if al_equal(ty, "b1") else xav_air_raw_int_ty_p(ty))
    elif al_equal(cls, "i64-or-i8"):
        return (al_equal(ty, "i64") or al_equal(ty, "i8"))
    else:
        return al_equal(ty, cls)

# Printable name of a possibly missing type.
def xav_air_ty_name(ty) -> str:
    if stringp(ty):
        return ty
    else:
        return "none"

# Type of an operand as xa-air-v-op-type infers it: an SSA variable's declared type, i64 for (i N), f64 for (f X),
# val for nil, t, (sym S), (str S), (data D) and string literals, and nil for non-value forms ((type T), blocks).
def xav_air_opnd_ty(x, val_ty: XaiStrStrMap) -> str | None:
    if al_truthy(xav_air_var_opnd_p(x)):
        return al_map_get_or(val_ty, str(x), None)
    elif ((x is None) or al_eq(x, True) or stringp(x)):
        return "val"
    elif f64p(x):
        return "f64"
    elif numberp(x):
        return "i64"
    elif pairp(x):
        h = xav_air_id(head(x))
        if al_equal(h, "i"):
            return "i64"
        elif al_equal(h, "f"):
            return "f64"
        elif (al_equal(h, "sym") or al_equal(h, "str") or al_equal(h, "data")):
            return "val"
        else:
            return None
    else:
        return None

# The i-th operand of `xs`, or an empty-vector placeholder (typed nil by xav-air-opnd-ty) when `xs` is too short, so a
# missing operand is never mistaken for the nil literal, which is a val.
def xav_air_nth_opnd(xs, i: int) -> Any:
    if (not pairp(xs)):
        return []
    elif (i <= 0):
        return head(xs)
    else:
        return xav_air_nth_opnd(tail(xs), al_wrap((i - 1)))

# Error unless operand `x` (described by `what`) has a type in class `cls`.
def xav_air_opnd_in_err(x, cls: str, val_ty: XaiStrStrMap, what: str) -> str | None:
    ty = xav_air_opnd_ty(x, val_ty)
    if al_truthy(xav_air_ty_in_p(ty, cls)):
        return None
    else:
        return (what + " must be " + cls + " (got " + xav_air_ty_name(ty) + ")")

# Error for the first operand of `xs` (numbered from `i`) whose type is outside class `cls`, or nil.
def xav_air_opnds_in_err(xs, cls: str, val_ty: XaiStrStrMap, op: str, i: int) -> str | None:
    if (not pairp(xs)):
        return None
    elif al_truthy(xav_air_ty_in_p(xav_air_opnd_ty(head(xs), val_ty), cls)):
        return xav_air_opnds_in_err(tail(xs), cls, val_ty, op, al_wrap((i + 1)))
    else:
        return xav_air_opnd_in_err(head(xs), cls, val_ty, (op + " operand " + str(i)))

# Error unless the instruction has exactly one destination and its type is in class `cls`.
def xav_air_dst1_err(dsts: XaiStrPairList, cls: str, op: str) -> str | None:
    if (pairp(dsts) and (tail(dsts) is None) and al_truthy(xav_air_ty_in_p(tail(head(dsts)), cls))):
        return None
    else:
        return (op + " must produce exactly 1 " + cls + " destination")

# Error for the first destination whose declared type is outside class `cls`, or nil.
def xav_air_dsts_in_err(dsts: XaiStrPairList, cls: str, op: str) -> str | None:
    if (dsts is None):
        return None
    elif al_truthy(xav_air_ty_in_p(tail(head(dsts)), cls)):
        return xav_air_dsts_in_err(tail(dsts), cls, op)
    else:
        return (op + " destination '" + head(head(dsts)) + "' must be " + cls + " (got " + tail(head(dsts)) + ")")

# Error unless the instruction has no destinations.
def xav_air_no_dst_err(dsts: XaiStrPairList, op: str) -> str | None:
    if (dsts is None):
        return None
    else:
        return (op + " cannot have destinations")

# Error for the first destination whose declared type is not a valid AIR type, or nil.
def xav_air_dsts_valid_err(dsts: XaiStrPairList, op: str) -> str | None:
    if (dsts is None):
        return None
    elif al_truthy(xav_air_valid_ty_p(tail(head(dsts)))):
        return xav_air_dsts_valid_err(tail(dsts), op)
    else:
        return (op + " destination '" + head(head(dsts)) + "' has invalid AIR type " + tail(head(dsts)))

# Tests whether any parsed `(name . type)` destination has type `ptr`.
def xav_air_has_ptr_dst_p(dsts: XaiStrPairList) -> bool:
    if (dsts is None):
        return None
    elif al_equal(tail(head(dsts)), "ptr"):
        return True
    else:
        return xav_air_has_ptr_dst_p(tail(dsts))

# The type of a leading (type T) operand (canonicalized by xav-air-type-str), or nil when there is none.
def xav_air_lead_ty(args) -> str | None:
    if (pairp(args) and
        pairp(head(args)) and
        al_equal(xav_air_id(head(head(args))), "type") and
        pairp(tail(head(args)))):
        return xav_air_type_str(nth(1, head(args)))
    else:
        return None

# The operands that follow an optional leading (type T).
def xav_air_after_ty(args) -> Any:
    if (xav_air_lead_ty(args) is None):
        return args
    else:
        return tail(args)

# Tests whether an operand is a (kind K) guard-kind immediate (the optional first operand of h.is and h.check).
def xav_air_kind_opnd_p(x) -> bool:
    return (pairp(x) and al_equal(xav_air_id(head(x)), "kind"))

# Extract an optional leading struct kind from `(kind K)` or a bare kind symbol not bound as an SSA variable.
def xav_air_struct_kind(x, val_ty: XaiStrStrMap) -> str | None:
    if (al_truthy(xav_air_kind_opnd_p(x)) and pairp(tail(x))):
        return xav_air_id(nth(1, x))
    elif (symbolp(x) and (not (x is None)) and (not al_eq(x, True)) and (not (str(x) in val_ty))):
        k = str(x)
        if (al_equal(k, "raw-i64-struct") or
            al_equal(k, "raw-f64-struct") or
            al_equal(k, "vec") or
            al_equal(k, "struct")):
            return k
        else:
            return None
    else:
        return None

# Tests whether an operand is a (sym S) immediate.
def xav_air_sym_opnd_p(x) -> bool:
    return (pairp(x) and (al_equal(xav_air_id(head(x)), "sym") and pairp(tail(x))))

# Tests whether an operand is an integer (i N) immediate.
def xav_air_int_imm_p(x) -> bool:
    return (
        pairp(x) and
        (
            al_equal(xav_air_id(head(x)), "i") and
            (pairp(tail(x)) and (numberp(nth(1, x)) and al_bool((not f64p(nth(1, x))))))
        )
    )

# Tests whether `op` starts with the two-character family prefix `pfx` ("h." or "v.").
def xav_air_op_family_p(op: str, pfx: str) -> bool:
    return (al_bool((al_len(op) >= 2)) and al_equal(al_sub(op, 0, 2), pfx))

# Memory and atomic ops whose first operand is a mandatory (type T) (xa-air-op-takes-type0-p).
def xav_air_type0_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.load") or
        (
            al_equal(op, "l.load.imm") or
            (
                al_equal(op, "l.load.vol") or
                (
                    al_equal(op, "l.loadx") or
                    (
                        al_equal(op, "l.store") or
                        (
                            al_equal(op, "l.store.vol") or
                            (
                                al_equal(op, "l.storex") or
                                (
                                    al_equal(op, "l.load.acq") or
                                    (
                                        al_equal(op, "l.load.sc") or
                                        (
                                            al_equal(op, "l.store.rel") or
                                            (
                                                al_equal(op, "l.store.sc") or
                                                (
                                                    al_equal(op, "l.cas") or
                                                    (
                                                        al_equal(op, "l.xchg") or
                                                        (al_equal(op, "l.xadd") or (al_equal(op, "v.load") or al_equal(op, "v.store")))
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

# Load ops whose first operand after the (type T) is the memory base.
def xav_air_mem_load_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.load") or
        (
            al_equal(op, "l.load.imm") or
            (
                al_equal(op, "l.load.vol") or
                (
                    al_equal(op, "l.load.acq") or
                    (al_equal(op, "l.load.sc") or (al_equal(op, "l.loadx") or al_equal(op, "v.load")))
                )
            )
        )
    )

# Memory ops (loads, stores and atomics) whose base operand must be a `val` or `ptr`.
def xav_air_mem_base_op_p(op: str) -> bool:
    return al_or(
        xav_air_mem_load_op_p(op),
        lambda: (
            al_equal(op, "l.store") or
            (
                al_equal(op, "l.store.vol") or
                (
                    al_equal(op, "l.storex") or
                    (
                        al_equal(op, "l.store.wb") or
                        (
                            al_equal(op, "l.store.rel") or
                            (
                                al_equal(op, "l.store.sc") or
                                (
                                    al_equal(op, "l.cas") or
                                    (al_equal(op, "l.xadd") or (al_equal(op, "l.xchg") or al_equal(op, "v.store")))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Raw-integer ALU ops taking and producing i8..i64 only (never a val or ptr, so neither can be laundered).
def xav_air_raw_int_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.mul") or
                (
                    al_equal(op, "l.and") or
                    (
                        al_equal(op, "l.or") or
                        (
                            al_equal(op, "l.xor") or
                            (
                                al_equal(op, "l.shl") or
                                (
                                    al_equal(op, "l.shr") or
                                    (
                                        al_equal(op, "l.sar") or
                                        (
                                            al_equal(op, "l.sdiv") or
                                            (
                                                al_equal(op, "l.udiv") or
                                                (
                                                    al_equal(op, "l.srem") or
                                                    (
                                                        al_equal(op, "l.urem") or
                                                        (
                                                            al_equal(op, "l.mulh") or
                                                            (
                                                                al_equal(op, "l.umulh") or
                                                                (
                                                                    al_equal(op, "l.not") or
                                                                    (
                                                                        al_equal(op, "l.neg") or
                                                                        (
                                                                            al_equal(op, "l.popcnt") or
                                                                            (
                                                                                al_equal(op, "l.clz") or
                                                                                (al_equal(op, "l.ctz") or (al_equal(op, "l.bswap") or al_equal(op, "l.rotr32")))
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

# Overflow and carry ops producing (i64 b1) from i64 operands.
def xav_air_ovf_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.add.ovf") or
        (
            al_equal(op, "l.sub.ovf") or
            (al_equal(op, "l.mul.ovf") or (al_equal(op, "l.add.c") or al_equal(op, "l.sub.c")))
        )
    )

# Integer and pointer comparisons producing a b1.
def xav_air_int_cmp_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.eq") or
        (
            al_equal(op, "l.ne") or
            (
                al_equal(op, "l.lt") or
                (
                    al_equal(op, "l.le") or
                    (
                        al_equal(op, "l.gt") or
                        (
                            al_equal(op, "l.ge") or
                            (
                                al_equal(op, "l.ult") or
                                (al_equal(op, "l.ule") or (al_equal(op, "l.ugt") or al_equal(op, "l.uge")))
                            )
                        )
                    )
                )
            )
        )
    )

# AIR-H predicates producing a b1 from val operands.
def xav_air_h_pred_op_p(op: str) -> bool:
    return (
        al_equal(op, "h.is") or
        (
            al_equal(op, "h.null?") or
            (
                al_equal(op, "h.fx.eq") or
                (
                    al_equal(op, "h.fx.lt") or
                    (
                        al_equal(op, "h.fx.le") or
                        (
                            al_equal(op, "h.fx.gt") or
                            (
                                al_equal(op, "h.fx.ge") or
                                (
                                    al_equal(op, "h.num.eq") or
                                    (
                                        al_equal(op, "h.lt") or
                                        (
                                            al_equal(op, "h.le") or
                                            (
                                                al_equal(op, "h.gt") or
                                                (
                                                    al_equal(op, "h.ge") or
                                                    (al_equal(op, "h.eq") or (al_equal(op, "h.ne") or al_equal(op, "h.equal")))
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

# AIR-H value ops producing one val from val operands.
def xav_air_h_val_op_p(op: str) -> bool:
    return (
        al_equal(op, "h.check") or
        (
            al_equal(op, "h.add") or
            (
                al_equal(op, "h.sub") or
                (
                    al_equal(op, "h.mul") or
                    (
                        al_equal(op, "h.div") or
                        (
                            al_equal(op, "h.mod") or
                            (
                                al_equal(op, "h.fx.add") or
                                (
                                    al_equal(op, "h.fx.sub") or
                                    (
                                        al_equal(op, "h.fx.mul") or
                                        (
                                            al_equal(op, "h.fx.div") or
                                            (
                                                al_equal(op, "h.fx.mod") or
                                                (
                                                    al_equal(op, "h.fx.and") or
                                                    (
                                                        al_equal(op, "h.fx.or") or
                                                        (
                                                            al_equal(op, "h.fx.xor") or
                                                            (
                                                                al_equal(op, "h.fx.shl") or
                                                                (
                                                                    al_equal(op, "h.fx.shr") or
                                                                    (
                                                                        al_equal(op, "h.cons") or
                                                                        (
                                                                            al_equal(op, "h.car") or
                                                                            (
                                                                                al_equal(op, "h.cdr") or
                                                                                (
                                                                                    al_equal(op, "h.vec.new") or
                                                                                    (
                                                                                        al_equal(op, "h.vec.len") or
                                                                                        (
                                                                                            al_equal(op, "h.str.len") or
                                                                                            (
                                                                                                al_equal(op, "h.str.cat") or
                                                                                                (
                                                                                                    al_equal(op, "h.map.get") or
                                                                                                    (al_equal(op, "h.map.put") or (al_equal(op, "h.map.put.reuse") or al_equal(op, "h.rev.reuse")))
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

# Tests whether an instruction carries a `(type ptr)` operand: a raw pointer stored to and reloaded from memory or
# the TC block leaves SSA, so Rule P1 could not see it cross a safepoint.
def xav_air_has_ptr_type_arg_p(args) -> bool:
    if (not pairp(args)):
        return None
    elif (pairp(head(args)) and
        al_equal(xav_air_id(head(head(args))), "type") and
        pairp(tail(head(args))) and
        al_equal(xav_air_type_str(nth(1, head(args))), "ptr")):
        return True
    else:
        return xav_air_has_ptr_type_arg_p(tail(args))

# Destination and stored-value typing of a memory op (xa-air-v-check-inst-typing) given its (type T) name `mty`
# ("none" if absent) and the operands `rem` after it: loads and l.xchg/l.xadd define exactly one value of type T,
# stores define nothing and store a T value (a val for l.store.wb, a vector for v.store), and l.cas swaps T values.
def xav_air_mem_value_err(dsts: XaiStrPairList, op: str, mty: str, rem, val_ty: XaiStrStrMap) -> str | None:
    d0 = (tail(head(dsts)) if pairp(dsts) else None)
    if al_truthy(xav_air_mem_load_op_p(op)):
        if (not (pairp(dsts) and (tail(dsts) is None))):
            return (op + " requires exactly 1 destination")
        elif (al_equal(op, "v.load") and (not al_truthy(xav_air_vec_ty_p(d0)))):
            return "v.load must produce a vec destination"
        elif (not al_equal(d0, mty)):
            return (op + " destination type " + xav_air_ty_name(d0) + " mismatches (type " + mty + ")")
        else:
            return None
    elif (al_equal(op, "l.store") or
        al_equal(op, "l.store.vol") or
        al_equal(op, "l.store.rel") or
        al_equal(op, "l.store.sc")):
        return al_or(
            xav_air_no_dst_err(dsts, op),
            lambda: xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), mty, val_ty, (op + " stored value"))
        )
    elif al_equal(op, "l.storex"):
        return al_or(
            xav_air_no_dst_err(dsts, op),
            lambda: xav_air_opnd_in_err(xav_air_nth_opnd(rem, al_wrap((xav_list_len(rem) - 1))), mty, val_ty, "l.storex stored value")
        )
    elif al_equal(op, "l.store.wb"):
        if (not (dsts is None)):
            return "l.store.wb cannot have destinations"
        elif (not (al_equal(mty, "none") or al_equal(mty, "val"))):
            return "l.store.wb (type T) must be val"
        elif (not al_num_eq(xav_list_len(rem), 3)):
            return "l.store.wb expects base, offset and value operands"
        else:
            return xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), "val", val_ty, "l.store.wb value")
    elif al_equal(op, "v.store"):
        return al_or(
            xav_air_no_dst_err(dsts, op),
            lambda: al_or(
                (None if al_truthy(xav_air_vec_ty_p(mty)) else "v.store (type T) must be a vector type"),
                lambda: xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), "vec", val_ty, "v.store value")
            )
        )
    elif al_equal(op, "l.cas"):
        if (not (al_num_eq(xav_list_len(dsts), 1) or al_num_eq(xav_list_len(dsts), 2))):
            return "l.cas must have 1 or 2 destinations"
        elif (not al_equal(d0, mty)):
            return "l.cas old-value destination must match its (type T)"
        elif (pairp(tail(dsts)) and (not al_truthy(xav_air_ty_in_p(tail(nth(1, dsts)), "b1-or-raw-int")))):
            return "l.cas success destination must be b1 or a raw integer"
        else:
            return al_or(
                xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), mty, val_ty, "l.cas expected value"),
                lambda: xav_air_opnd_in_err(xav_air_nth_opnd(rem, 3), mty, val_ty, "l.cas new value")
            )
    elif (al_equal(op, "l.xchg") or al_equal(op, "l.xadd")):
        if (pairp(dsts) and (tail(dsts) is None) and al_equal(d0, mty)):
            return xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), mty, val_ty, (op + " value"))
        else:
            return (op + " must produce exactly 1 destination of its (type T)")
    else:
        return None

# True when `op` writes memory (store or atomic RMW), forbidding static read-only `(data ...)` as its base.
# local
def xav_air_mem_write_op_p(op: str) -> bool:
    return (
        al_equal(op, "l.store") or
        (
            al_equal(op, "l.store.vol") or
            (
                al_equal(op, "l.store.rel") or
                (
                    al_equal(op, "l.store.sc") or
                    (
                        al_equal(op, "l.storex") or
                        (
                            al_equal(op, "l.store.wb") or
                            (
                                al_equal(op, "v.store") or
                                (al_equal(op, "l.cas") or (al_equal(op, "l.xchg") or al_equal(op, "l.xadd")))
                            )
                        )
                    )
                )
            )
        )
    )

# True when `x` is a static `(data ...)` operand.
# local
def xav_air_data_opnd_p(x) -> bool:
    return (pairp(x) and al_equal(xav_air_id(head(x)), "data"))

# Validate optional `scale` and `off` operands of `l.loadx` / `l.storex` are i64.
# local
def xav_air_idx_tail_err(op: str, rem, val_ty: XaiStrStrMap) -> str | None:
    st_p = al_equal(op, "l.storex")
    nrem = xav_list_len(rem)
    sc_err = (
        xav_air_opnd_in_err(xav_air_nth_opnd(rem, 2), "i64", val_ty, (op + " scale"))
        if (nrem >= (4 if al_truthy(st_p) else 3))
        else None
    )
    return (
        sc_err
        if al_truthy(sc_err)
        else (
            xav_air_opnd_in_err(xav_air_nth_opnd(rem, 3), "i64", val_ty, (op + " offset"))
            if (nrem >= (5 if al_truthy(st_p) else 4))
            else None
        )
    )

# Typing of memory and atomic ops (xa-air-v-check-inst-typing): a valid leading (type T) on every typed access (never
# ptr: a raw pointer that leaves SSA escapes Rule P1), T equal to the loaded or stored value type, a val/ptr base
# (never immutable `(data ...)` on writes), and i64 offset/index/scale operands.
def xav_air_mem_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    mty = xav_air_lead_ty(args)
    rem = xav_air_after_ty(args)
    base_op = xav_air_nth_opnd(rem, 0)
    if (al_truthy(xav_air_type0_op_p(op)) and (mty is None)):
        return (op + " requires a leading (type T) operand")
    elif ((not (mty is None)) and (not al_truthy(xav_air_valid_ty_p(mty)))):
        return (op + " has an invalid (type " + mty + ")")
    elif (al_truthy(xav_air_mem_write_op_p(op)) and al_truthy(xav_air_data_opnd_p(base_op))):
        return (op + " illegal on immutable static data base")
    else:
        return al_or(
            xav_air_opnd_in_err(base_op, "mem-base", val_ty, (op + " memory base")),
            lambda: al_or(
                xav_air_opnd_in_err(xav_air_nth_opnd(rem, 1), "i64", val_ty, (op + (" index" if (al_equal(op, "l.loadx") or al_equal(op, "l.storex")) else " offset"))),
                lambda: al_or(
                    (
                        xav_air_idx_tail_err(op, rem, val_ty)
                        if (al_equal(op, "l.loadx") or al_equal(op, "l.storex"))
                        else None
                    ),
                    lambda: xav_air_mem_value_err(dsts, op, xav_air_ty_name(mty), rem, val_ty)
                )
            )
        )

# The slot name a TC operand denotes ((sym S), (str S), (kind K) or a string literal, as xa-air-v-tc-slot-name).
def xav_air_tc_slot_name(x) -> str | None:
    if stringp(x):
        return x
    elif (pairp(x) and
        pairp(tail(x)) and
        (al_equal(xav_air_id(head(x)), "sym") or
            al_equal(xav_air_id(head(x)), "str") or
            al_equal(xav_air_id(head(x)), "kind"))):
        v = nth(1, x)
        if symbolp(v):
            return str(v)
        elif stringp(v):
            return v
        else:
            return None
    else:
        return None

# Index check of an indexed TC access in an unprivileged module (xa-air-v-check-tc-idx): an i64 immediate (a dynamic
# index needs a privileged module) within an array slot of `qwords` words.
def xav_air_tc_idx_err(x, op: str, sname: str, qwords: int, val_ty: XaiStrStrMap) -> str | None:
    if (not al_equal(xav_air_opnd_ty(x, val_ty), "i64")):
        return (op + " index must have type i64")
    elif al_num_eq(qwords, 1):
        return (op + " indexed form not allowed on scalar slot " + sname)
    elif (not al_truthy(xav_air_int_imm_p(x))):
        return (op + " dynamic TC index requires privileged module")
    elif ((nth(1, x) < 0) or (nth(1, x) >= qwords)):
        return (op + " index out of bounds for TC slot " + sname + ": " + str(nth(1, x)))
    else:
        return None

# Typing of l.tc.store's value operand `vx`: a (type T) match, never a raw ptr, and a val for a GC-scanned slot.
def xav_air_tc_store_val_err(vx, mty: str | None, scanned_p: bool, sname: str, val_ty: XaiStrStrMap) -> str | None:
    vty = xav_air_opnd_ty(vx, val_ty)
    if ((vty is None) or ((not (mty is None)) and (not al_equal(vty, mty)))):
        return "l.tc.store value type mismatches (type T)"
    elif al_equal(vty, "ptr"):
        return "l.tc.store cannot store a raw ptr (it would leave SSA and escape Rule P1)"
    elif (al_truthy(scanned_p) and (not al_equal(vty, "val"))):
        return ("Cannot store non-val type " + vty + " into GC-scanned TC slot " + sname)
    else:
        return None

# TC op typing in an unprivileged module (xa-air-v-check-tc-op): a known slot, public unless reading the sandbox mode
# into one i64, a (type T) matching the loaded or stored value, val values for GC-scanned slots, in-range immediate
# indices on array slots only, and never a raw ptr in or out of the TC block.
def xav_air_tc_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    mty = xav_air_lead_ty(args)
    rem = xav_air_after_ty(args)
    nrem = xav_list_len(rem)
    sname = xav_air_ty_name(xav_air_tc_slot_name(xav_air_nth_opnd(rem, 0)))
    row = xav_air_tc_slot_row(sname, xav_air_tc_slot_rows())
    load_p = al_equal(op, "l.tc.load")
    d0 = (tail(head(dsts)) if pairp(dsts) else None)
    if ((not (mty is None)) and (not al_truthy(xav_air_valid_ty_p(mty)))):
        return (op + " has an invalid (type " + mty + ")")
    elif (row is None):
        return ("Unknown or invalid TC slot in " + op)
    elif ((not al_truthy(nth(3, row))) and
        (not (al_truthy(load_p) and
            al_equal(sname, "sandbox") and
            al_num_eq(nrem, 1) and
            pairp(dsts) and
            (tail(dsts) is None) and
            al_equal(d0, "i64")))):
        return (op + " on privileged TC slot requires privileged module: " + sname)
    elif al_truthy(load_p):
        if (not (pairp(dsts) and (tail(dsts) is None))):
            return "l.tc.load must have 1 destination"
        elif ((not (mty is None)) and (not al_equal(d0, mty))):
            return "l.tc.load destination type mismatches (type T)"
        elif al_equal(d0, "ptr"):
            return "l.tc.load cannot define a ptr destination (a raw ptr never crosses the TC block)"
        elif (al_truthy(nth(1, row)) and (not al_equal(d0, "val"))):
            return ("GC-scanned TC slot " + sname + " requires a val destination")
        elif al_num_eq(nrem, 1):
            return None
        elif al_num_eq(nrem, 2):
            return xav_air_tc_idx_err(nth(1, rem), op, sname, nth(2, row), val_ty)
        else:
            return "Malformed l.tc.load operands"
    elif (not (dsts is None)):
        return "l.tc.store cannot have destinations"
    elif al_num_eq(nrem, 2):
        return xav_air_tc_store_val_err(nth(1, rem), mty, nth(1, row), sname, val_ty)
    elif al_num_eq(nrem, 3):
        return al_or(
            xav_air_tc_idx_err(nth(1, rem), op, sname, nth(2, row), val_ty),
            lambda: xav_air_tc_store_val_err(nth(2, rem), mty, nth(1, row), sname, val_ty)
        )
    else:
        return "Malformed l.tc.store operands"

# Typing of the AIR-L conversion ops l.zext/l.sext/l.trunc and l.bitcast (xa-air-v-check-inst-typing): integer
# widening and narrowing stays among raw integers (b1 may be zero-extended), and l.bitcast reinterprets only between
# equal-width i8..i64/f32/f64 types, never a val, ptr, b1 or vector.
def xav_air_conv_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    mty = xav_air_lead_ty(args)
    d0 = (tail(head(dsts)) if pairp(dsts) else None)
    sty = xav_air_opnd_ty(xav_air_nth_opnd(xav_air_after_ty(args), 0), val_ty)
    if (not (pairp(dsts) and (tail(dsts) is None))):
        return (op + " requires exactly 1 destination")
    elif ((not (mty is None)) and (not al_equal(d0, mty))):
        return (op + " destination type mismatches (type " + mty + ")")
    elif al_equal(op, "l.bitcast"):
        if ((xav_air_bitcast_bytes(d0) > 0) and
            al_num_eq(xav_air_bitcast_bytes(d0), xav_air_bitcast_bytes(sty))):
            return None
        else:
            return ("Illegal l.bitcast between " + xav_air_ty_name(sty) + " and " + xav_air_ty_name(d0))
    elif (not al_truthy(xav_air_raw_int_ty_p(d0))):
        return (op + " must produce exactly 1 raw-int destination")
    elif (al_truthy(xav_air_raw_int_ty_p(sty)) or (al_equal(op, "l.zext") and al_equal(sty, "b1"))):
        return None
    else:
        return (op + " invalid source type " + xav_air_ty_name(sty))

# Typing of the AIR-L float, select, pointer and system ops (xa-air-v-check-inst-typing), plus fixed raw
# destinations for l.cycles and l.cpu.has, which the compiler leaves unchecked.
def xav_air_l_misc_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    d0 = (tail(head(dsts)) if pairp(dsts) else None)
    a0 = xav_air_nth_opnd(args, 0)
    a1 = xav_air_nth_opnd(args, 1)
    a2 = xav_air_nth_opnd(args, 2)
    if al_equal(op, "l.select"):
        if (not (pairp(dsts) and (tail(dsts) is None))):
            return "l.select requires exactly 1 destination"
        elif (not al_equal(xav_air_opnd_ty(a0, val_ty), "b1")):
            return "l.select condition must be b1"
        elif (al_equal(xav_air_opnd_ty(a1, val_ty), d0) and al_equal(xav_air_opnd_ty(a2, val_ty), d0)):
            return None
        else:
            return "l.select arm types must match its destination type"
    elif al_equal(op, "l.fcmp"):
        has_p = xav_air_sym_opnd_p(a0)
        rem = (tail(args) if al_truthy(has_p) else args)
        p0 = (string_downcase(str(nth(1, a0))) if al_truthy(has_p) else "eq")
        pok = (
            al_equal(p0, "eq") or
            (
                al_equal(p0, "ne") or
                (
                    al_equal(p0, "lt") or
                    (
                        al_equal(p0, "le") or
                        (
                            al_equal(p0, "gt") or
                            (
                                al_equal(p0, "ge") or
                                (
                                    al_equal(p0, "oeq") or
                                    (
                                        al_equal(p0, "one") or
                                        (
                                            al_equal(p0, "olt") or
                                            (
                                                al_equal(p0, "ole") or
                                                (
                                                    al_equal(p0, "ogt") or
                                                    (
                                                        al_equal(p0, "oge") or
                                                        (
                                                            al_equal(p0, "ueq") or
                                                            (
                                                                al_equal(p0, "une") or
                                                                (
                                                                    al_equal(p0, "ult") or
                                                                    (
                                                                        al_equal(p0, "ule") or
                                                                        (
                                                                            al_equal(p0, "ugt") or
                                                                            (
                                                                                al_equal(p0, "uge") or
                                                                                (
                                                                                    al_equal(p0, "ord") or
                                                                                    (
                                                                                        al_equal(p0, "uno") or
                                                                                        (
                                                                                            al_equal(p0, "==") or
                                                                                            (
                                                                                                al_equal(p0, "!=") or
                                                                                                (al_equal(p0, "<") or (al_equal(p0, "<=") or (al_equal(p0, ">") or al_equal(p0, ">="))))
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
        t0 = xav_air_opnd_ty(xav_air_nth_opnd(rem, 0), val_ty)
        t1 = xav_air_opnd_ty(xav_air_nth_opnd(rem, 1), val_ty)
        return al_or(
            (None if al_truthy(pok) else ("l.fcmp unknown predicate: " + p0)),
            lambda: al_or(
                xav_air_dst1_err(dsts, "b1", op),
                lambda: (
                    None
                    if (al_truthy(xav_air_ty_in_p(t0, "float")) and al_equal(t0, t1))
                    else "l.fcmp expects matching float operands"
                )
            )
        )
    elif (al_equal(op, "l.fadd") or
        al_equal(op, "l.fsub") or
        al_equal(op, "l.fmul") or
        al_equal(op, "l.fdiv") or
        al_equal(op, "l.fsqrt") or
        al_equal(op, "l.fma") or
        al_equal(op, "l.fmsub")):
        return al_or(
            xav_air_dst1_err(dsts, "float", op),
            lambda: xav_air_opnds_in_err(args, d0, val_ty, op, 0)
        )
    elif (al_equal(op, "l.fmin") or
        al_equal(op, "l.fmax") or
        al_equal(op, "l.ffloor") or
        al_equal(op, "l.fceil") or
        al_equal(op, "l.ftrunc")):
        return al_or(
            xav_air_dst1_err(dsts, "f64", op),
            lambda: xav_air_opnds_in_err(args, "f64", val_ty, op, 0)
        )
    elif al_equal(op, "l.cvt.i64.f64"):
        return al_or(
            xav_air_dst1_err(dsts, "i64", op),
            lambda: xav_air_opnds_in_err(args, "f64", val_ty, op, 0)
        )
    elif al_equal(op, "l.cvt.f64.i64"):
        return al_or(
            xav_air_dst1_err(dsts, "f64", op),
            lambda: xav_air_opnds_in_err(args, "i64", val_ty, op, 0)
        )
    elif al_equal(op, "l.cvt.f32.f64"):
        return al_or(
            xav_air_dst1_err(dsts, "f32", op),
            lambda: xav_air_opnds_in_err(args, "f64", val_ty, op, 0)
        )
    elif al_equal(op, "l.cvt.f64.f32"):
        return al_or(
            xav_air_dst1_err(dsts, "f64", op),
            lambda: xav_air_opnds_in_err(args, "f32", val_ty, op, 0)
        )
    elif al_equal(op, "l.val.bits"):
        return al_or(
            xav_air_dst1_err(dsts, "i64", op),
            lambda: xav_air_opnd_in_err(a0, "val", val_ty, "l.val.bits operand")
        )
    elif al_equal(op, "l.fix.word"):
        return al_or(
            xav_air_dst1_err(dsts, "val", op),
            lambda: xav_air_opnd_in_err(a0, "i64", val_ty, "l.fix.word operand")
        )
    elif al_equal(op, "l.addr"):
        return al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            lambda: xav_air_opnd_in_err(a0, "val", val_ty, "l.addr operand")
        )
    elif al_equal(op, "l.i64.to.ptr"):
        return al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            lambda: xav_air_opnd_in_err(a0, "i64", val_ty, "l.i64.to.ptr operand")
        )
    elif al_equal(op, "l.ptr.to.i64"):
        return al_or(
            xav_air_dst1_err(dsts, "i64", op),
            lambda: xav_air_opnd_in_err(a0, "ptr", val_ty, "l.ptr.to.i64 operand")
        )
    elif al_equal(op, "l.ptr.add"):
        return al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            lambda: al_or(
                xav_air_opnd_in_err(a0, "ptr", val_ty, "l.ptr.add base"),
                lambda: xav_air_opnd_in_err(a1, "i64", val_ty, "l.ptr.add offset")
            )
        )
    elif al_equal(op, "l.alloca"):
        return al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            lambda: (
                None
                if (al_truthy(xav_air_int_imm_p(a0)) and (nth(1, a0) >= 1) and (nth(1, a0) <= 65536))
                else "l.alloca size must be (i N) in 1..65536"
            )
        )
    elif al_equal(op, "l.sym.addr"):
        return al_or(
            xav_air_dst1_err(dsts, "i64", op),
            lambda: (None if al_truthy(xav_air_sym_opnd_p(a0)) else "l.sym.addr expects a (sym NAME)")
        )
    elif (al_equal(op, "l.alloc") or al_equal(op, "l.alloc.fill")):
        return al_or(
            xav_air_dst1_err(dsts, "ptr", op),
            lambda: al_or(
                xav_air_opnd_in_err(a0, "i64", val_ty, (op + " size")),
                lambda: al_or(
                    xav_air_opnd_in_err(a1, "i64", val_ty, (op + " header")),
                    lambda: (
                        "l.alloc.fill fill operand must be a non-ptr scalar or val"
                        if (al_equal(op, "l.alloc.fill") and
                            (not (al_truthy(xav_air_ty_in_p(xav_air_opnd_ty(a2, val_ty), "scalar")) or
                                al_equal(xav_air_opnd_ty(a2, val_ty), "val") or
                                al_equal(xav_air_opnd_ty(a2, val_ty), "b1"))))
                        else None
                    )
                )
            )
        )
    elif al_equal(op, "l.tag"):
        return al_or(
            xav_air_dst1_err(dsts, "val", op),
            lambda: al_or(
                xav_air_opnd_in_err(a0, "ptr", val_ty, "l.tag operand"),
                lambda: (
                    None
                    if (al_truthy(xav_air_int_imm_p(a1)) and (nth(1, a1) >= 1) and (nth(1, a1) <= 6))
                    else "l.tag tag must be an (i N) in 1..6"
                )
            )
        )
    elif al_equal(op, "l.clo.self"):
        return xav_air_dst1_err(dsts, "val", op)
    elif al_equal(op, "l.cycles"):
        return xav_air_dst1_err(dsts, "i64", op)
    elif al_equal(op, "l.cpu.has"):
        return al_or(
            xav_air_dst1_err(dsts, "b1-or-raw-int", op),
            lambda: (None if al_truthy(xav_air_sym_opnd_p(a0)) else "l.cpu.has expects a (sym FEATURE)")
        )
    elif al_equal(op, "l.sys"):
        return al_or(
            xav_air_dst1_err(dsts, "i64", op),
            lambda: al_or(
                (None if al_truthy(xav_air_sym_opnd_p(a0)) else "l.sys operand 0 must be a (sym SYSCALL)"),
                lambda: xav_air_opnds_in_err(tail(args), "i64-or-ptr", val_ty, op, 1)
            )
        )
    elif al_equal(op, "l.memcpy"):
        return al_or(
            xav_air_no_dst_err(dsts, op),
            lambda: al_or(
                xav_air_opnd_in_err(a0, "ptr", val_ty, "l.memcpy destination"),
                lambda: al_or(
                    xav_air_opnd_in_err(a1, "ptr", val_ty, "l.memcpy source"),
                    lambda: xav_air_opnd_in_err(a2, "i64", val_ty, "l.memcpy size")
                )
            )
        )
    elif al_equal(op, "l.memset"):
        return al_or(
            xav_air_no_dst_err(dsts, op),
            lambda: al_or(
                xav_air_opnd_in_err(a0, "ptr", val_ty, "l.memset destination"),
                lambda: al_or(
                    xav_air_opnd_in_err(a1, "i64-or-i8", val_ty, "l.memset byte"),
                    lambda: xav_air_opnd_in_err(a2, "i64", val_ty, "l.memset size")
                )
            )
        )
    elif (al_equal(op, "l.fence") or al_equal(op, "l.spin-hint")):
        return xav_air_no_dst_err(dsts, op)
    else:
        return None

# Typing of the AIR-L integer ops (xa-air-v-check-inst-typing): raw-integer ALU ops, (i64 b1) overflow and carry ops
# on i64 operands, and b1 integer/pointer comparisons; the remaining AIR-L ops dispatch to the conversion and misc
# rules.
def xav_air_l_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    if al_truthy(xav_air_raw_int_op_p(op)):
        return al_or(
            xav_air_dst1_err(dsts, "raw-int", op),
            lambda: xav_air_opnds_in_err(args, "raw-int", val_ty, op, 0)
        )
    elif al_truthy(xav_air_ovf_op_p(op)):
        if (pairp(dsts) and
            pairp(tail(dsts)) and
            (tail(tail(dsts)) is None) and
            al_equal(tail(head(dsts)), "i64") and
            al_equal(tail(nth(1, dsts)), "b1")):
            return xav_air_opnds_in_err(args, "i64", val_ty, op, 0)
        else:
            return (op + " must have destinations (i64 b1)")
    elif al_truthy(xav_air_int_cmp_op_p(op)):
        return al_or(
            xav_air_dst1_err(dsts, "b1", op),
            lambda: xav_air_opnds_in_err(args, "int-or-ptr", val_ty, op, 0)
        )
    elif (al_equal(op, "l.zext") or
        al_equal(op, "l.sext") or
        al_equal(op, "l.trunc") or
        al_equal(op, "l.bitcast")):
        return xav_air_conv_typing_err(dsts, op, args, val_ty)
    else:
        return xav_air_l_misc_typing_err(dsts, op, args, val_ty)

# Typing of AIR-H ops (xa-air-v-check-inst-typing): val operands and destinations for the generic value ops, b1 for
# predicates, the f64 box/unbox pair, refine preserving its input type, val/i64 indices, arena exits passing vals
# through both operands and destinations, typed struct construction/field access, val h.case dispatch, a (blk HANDLER)
# catch entry, a val result for h.clo.new, and no result for the void catch, arena-entry and fuel ops.
def xav_air_h_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    d0 = (tail(head(dsts)) if pairp(dsts) else None)
    if al_equal(op, "h.refine"):
        if (pairp(dsts) and
            (tail(dsts) is None) and
            stringp(d0) and
            al_equal(d0, xav_air_opnd_ty(xav_air_nth_opnd(args, 0), val_ty))):
            return None
        else:
            return "h.refine destination type must match its input type"
    elif al_equal(op, "h.f64.unbox"):
        return al_or(
            xav_air_dst1_err(dsts, "f64", op),
            lambda: xav_air_opnds_in_err(args, "val", val_ty, op, 0)
        )
    elif al_equal(op, "h.f64.box"):
        return al_or(
            xav_air_dst1_err(dsts, "val", op),
            lambda: xav_air_opnds_in_err(args, "f64", val_ty, op, 0)
        )
    elif al_truthy(xav_air_h_pred_op_p(op)):
        return al_or(
            xav_air_dst1_err(dsts, "b1", op),
            lambda: xav_air_opnds_in_err((tail(args) if (al_equal(op, "h.is") and al_truthy(xav_air_kind_opnd_p(head(args)))) else args), "val", val_ty, op, 0)
        )
    elif al_equal(op, "h.const"):
        return xav_air_dst1_err(dsts, "val", op)
    elif al_truthy(xav_air_h_val_op_p(op)):
        return al_or(
            xav_air_dst1_err(dsts, "val", op),
            lambda: xav_air_opnds_in_err((
                tail(args)
                if (al_equal(op, "h.check") and al_truthy(xav_air_kind_opnd_p(head(args))))
                else args
            ), "val", val_ty, op, 0)
        )
    elif (al_equal(op, "h.vec.ref") or
        al_equal(op, "h.vec.set") or
        al_equal(op, "h.vec.set.reuse") or
        al_equal(op, "h.str.byte")):
        return al_or(
            xav_air_dst1_err(dsts, "val", op),
            lambda: al_or(
                xav_air_opnd_in_err(xav_air_nth_opnd(args, 0), "val", val_ty, (op + " operand 0")),
                lambda: al_or(
                    xav_air_opnd_in_err(xav_air_nth_opnd(args, 1), "val-or-i64", val_ty, (op + " index")),
                    lambda: (
                        xav_air_opnd_in_err(xav_air_nth_opnd(args, 2), "val", val_ty, (op + " element"))
                        if (al_equal(op, "h.vec.set") or al_equal(op, "h.vec.set.reuse"))
                        else None
                    )
                )
            )
        )
    elif al_equal(op, "h.arena.exit"):
        if al_num_eq(xav_list_len(dsts), xav_list_len(args)):
            return al_or(
                xav_air_dsts_in_err(dsts, "val", op),
                lambda: xav_air_opnds_in_err(args, "val", val_ty, op, 0)
            )
        else:
            return "h.arena.exit destination count must equal its operand count"
    elif al_equal(op, "h.clo.new"):
        return xav_air_dst1_err(dsts, "val", op)
    elif al_equal(op, "h.struct.new"):
        k = (xav_air_struct_kind(head(args), val_ty) if pairp(args) else None)
        rem = (args if (k is None) else tail(args))
        fcls = ("i64" if al_equal(k, "raw-i64-struct") else ("f64" if al_equal(k, "raw-f64-struct") else "val"))
        return al_or(
            xav_air_dst1_err(dsts, "val", op),
            lambda: xav_air_opnds_in_err(rem, fcls, val_ty, op, (0 if (k is None) else 1))
        )
    elif al_equal(op, "h.struct.get"):
        nargs = xav_list_len(args)
        k = (xav_air_struct_kind(head(args), val_ty) if al_num_eq(nargs, 3) else None)
        rem = (tail(args) if al_num_eq(nargs, 3) else args)
        dcls = ("i64" if al_equal(k, "raw-i64-struct") else ("f64" if al_equal(k, "raw-f64-struct") else "val"))
        if (al_num_eq(nargs, 3) and (k is None)):
            return "h.struct.get 3-operand form requires a valid struct kind"
        else:
            return al_or(
                xav_air_dst1_err(dsts, dcls, op),
                lambda: al_or(
                    xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "val", val_ty, "h.struct.get struct"),
                    lambda: xav_air_opnd_in_err(xav_air_nth_opnd(rem, 1), "val-or-i64", val_ty, "h.struct.get index")
                )
            )
    elif al_equal(op, "h.case"):
        return al_or(
            xav_air_dsts_in_err(dsts, "val", op),
            lambda: xav_air_opnd_in_err(xav_air_nth_opnd(args, 0), "val", val_ty, "h.case scrutinee")
        )
    elif al_equal(op, "h.catch.enter"):
        return al_or(
            xav_air_no_dst_err(dsts, op),
            lambda: (
                None
                if (pairp(args) and
                    (tail(args) is None) and
                    pairp(head(args)) and
                    al_equal(xav_air_id(head(head(args))), "blk"))
                else "h.catch.enter requires exactly 1 (blk HANDLER) argument"
            )
        )
    elif (al_equal(op, "h.catch.exit") or al_equal(op, "h.arena.enter") or al_equal(op, "h.fuel")):
        return xav_air_no_dst_err(dsts, op)
    else:
        return None

# Check the mixed-shape signed dot and binary16 forms without relying on a compiler-side type check.
# local
def xav_air_fpx_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    a = xav_air_nth_opnd(args, 0)
    b = xav_air_nth_opnd(args, 1)
    ty = xav_air_opnd_ty(b, val_ty)
    if al_equal(op, "l.f16.widen"):
        return al_or(xav_air_dst1_err(dsts, "f32", op), lambda: xav_air_opnd_in_err(a, "i64", val_ty, op))
    elif al_equal(op, "l.f16.narrow"):
        return al_or(xav_air_dst1_err(dsts, "i64", op), lambda: xav_air_opnd_in_err(a, "f32", val_ty, op))
    elif al_equal(op, "v.f16.widen"):
        return al_or(
            xav_air_dst1_err(dsts, "vec:f32:4", op),
            lambda: al_or(
                xav_air_opnd_in_err(a, "vec:i16:8", val_ty, op),
                lambda: (
                    None
                    if (al_truthy(xav_air_int_imm_p(b)) and
                        al_num_eq(xav_list_len(b), 2) and
                        (al_equal(nth(1, b), 0) or al_equal(nth(1, b), 1)))
                    else "v.f16.widen requires an (i 0) or (i 1) half selector"
                )
            )
        )
    elif al_equal(op, "v.f16.narrow"):
        return al_or(
            xav_air_dst1_err(dsts, "vec:i16:8", op),
            lambda: xav_air_opnds_in_err(args, "vec:f32:4", val_ty, op, 0)
        )
    else:
        return al_or(
            xav_air_dst1_err(dsts, "vec:i32:4", op),
            lambda: al_or(
                xav_air_opnd_in_err(a, "vec:i32:4", val_ty, op),
                lambda: (
                    None
                    if ((al_equal(ty, "vec:i16:8") or al_equal(ty, "vec:i8:16")) and
                        al_equal(ty, xav_air_opnd_ty(xav_air_nth_opnd(args, 2), val_ty)))
                    else "v.sdot requires matching i8x16 or i16x8 operands"
                )
            )
        )

# Typing of the SIMD ops: vector operands and destinations, scalar lanes in and out, and an i64 movemask.
def xav_air_v_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    mty = xav_air_lead_ty(args)
    rem = xav_air_after_ty(args)
    d0 = (tail(head(dsts)) if pairp(dsts) else None)
    if (al_equal(op, "v.add") or
        al_equal(op, "v.sub") or
        al_equal(op, "v.mul") or
        al_equal(op, "v.min") or
        al_equal(op, "v.max") or
        al_equal(op, "v.fma") or
        al_equal(op, "v.cmpeq") or
        al_equal(op, "v.cmpgt") or
        al_equal(op, "v.or") or
        al_equal(op, "v.and") or
        al_equal(op, "v.xor") or
        al_equal(op, "v.div") or
        al_equal(op, "v.sqrt")):
        return al_or(
            xav_air_dst1_err(dsts, "vec", op),
            lambda: xav_air_opnds_in_err(args, "vec", val_ty, op, 0)
        )
    elif al_equal(op, "v.broadcast"):
        return al_or(
            xav_air_dst1_err(dsts, "vec", op),
            lambda: xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "scalar", val_ty, "v.broadcast lane")
        )
    elif (al_equal(op, "v.pack") or al_equal(op, "v.packh")):
        t0 = xav_air_opnd_ty(xav_air_nth_opnd(rem, 0), val_ty)
        t1 = xav_air_opnd_ty(xav_air_nth_opnd(rem, 1), val_ty)
        if (not (stringp(mty) and
            (al_equal(mty, "vec:f64:2") or (al_equal(op, "v.pack") and al_equal(mty, "vec:f64:4"))))):
            return (op + " needs a leading (type (vec f64 2|4))")
        elif (not (pairp(dsts) and (tail(dsts) is None) and al_equal(d0, mty))):
            return (op + " needs one destination matching its (type T)")
        elif (al_equal(op, "v.packh") or al_equal(mty, "vec:f64:4")):
            if (al_equal(t0, "vec:f64:2") and al_equal(t1, "vec:f64:2")):
                return None
            else:
                return (op + " requires two (vec f64 2) operands")
        else:
            if ((al_equal(t0, "f64") and al_equal(t1, "f64")) or
                (al_equal(t0, "vec:f64:2") and al_equal(t1, "vec:f64:2"))):
                return None
            else:
                return "v.pack (vec f64 2) requires two f64 or two (vec f64 2) operands"
    elif al_equal(op, "v.widen"):
        return al_or(
            xav_air_dst1_err(dsts, "vec", op),
            lambda: xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "vec", val_ty, "v.widen operand")
        )
    elif al_equal(op, "v.movemask"):
        return al_or(
            xav_air_dst1_err(dsts, "i64", op),
            lambda: xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "vec", val_ty, "v.movemask operand")
        )
    elif al_equal(op, "v.extract"):
        if (not (stringp(mty) and
            (al_truthy(xav_air_vec_ty_p(mty)) or al_truthy(xav_air_ty_in_p(mty, "scalar"))))):
            return "v.extract needs a leading lane or vector (type T)"
        elif (not (pairp(dsts) and (tail(dsts) is None) and al_equal(d0, mty))):
            return "v.extract needs one destination of its (type T)"
        elif (not (al_truthy(xav_air_int_imm_p(xav_air_nth_opnd(rem, 1))) and
            (nth(1, xav_air_nth_opnd(rem, 1)) >= 0))):
            return "v.extract expects a vector and an immediate index"
        else:
            return xav_air_opnd_in_err(xav_air_nth_opnd(rem, 0), "vec", val_ty, "v.extract operand")
    elif al_equal(op, "v.reduce"):
        r1 = (tail(args) if al_truthy(xav_air_sym_opnd_p(head(args))) else args)
        r2 = xav_air_after_ty(r1)
        return al_or(
            xav_air_dst1_err(dsts, "scalar", op),
            lambda: xav_air_opnd_in_err(xav_air_nth_opnd(r2, 0), "vec", val_ty, "v.reduce operand")
        )
    elif al_equal(op, "v.zeroupper"):
        if ((dsts is None) and (args is None)):
            return None
        else:
            return "v.zeroupper takes no operands and no destinations"
    else:
        return None

# Check a list of operands against expected types for a call, edge or return, also requiring equal counts (a
# `var-results` return may stop early, as in xa-air-v-check-ret-types).
def xav_air_opnds_match_err(xs, tys: XaiStrList, val_ty: XaiStrStrMap, what: str, i: int, short_ok: bool) -> str | None:
    if ((xs is None) and (al_truthy(short_ok) or (tys is None))):
        return None
    elif ((xs is None) or (tys is None)):
        return (what + " operand count mismatch")
    else:
        return al_or(
            xav_air_opnd_in_err(head(xs), head(tys), val_ty, (what + " operand " + str(i))),
            lambda: xav_air_opnds_match_err(tail(xs), tail(tys), val_ty, what, al_wrap((i + 1)), short_ok)
        )

# Check call destinations against a callee's declared result types (count and order).
def xav_air_dsts_match_err(dsts: XaiStrPairList, tys: XaiStrList, what: str) -> str | None:
    if ((dsts is None) and (tys is None)):
        return None
    elif ((dsts is None) or (tys is None)):
        return (what + " result count mismatch")
    elif (not al_equal(tail(head(dsts)), head(tys))):
        return (what + " result '" + head(head(dsts)) + "' must have type " + head(tys) + " (got " + tail(head(dsts)) + ")")
    else:
        return xav_air_dsts_match_err(tail(dsts), tail(tys), what)

# The callee name of a call or tail call whose first operand is (sym F) or a string, or nil.
def xav_air_callee_name(args) -> str | None:
    c0 = xav_air_nth_opnd(args, 0)
    if stringp(c0):
        return c0
    elif al_truthy(xav_air_sym_opnd_p(c0)):
        return xav_air_id(nth(1, c0))
    else:
        return None

# Resolve the module signature `(param-types . result-types)` of a direct call or tail call callee, or nil.
def xav_air_direct_sig(op, args, sigm: dict[str, Any]) -> Any:
    if (al_equal(op, "call") or
        al_equal(op, "call.u") or
        al_equal(op, "tailcall") or
        al_equal(op, "tailcall.u")):
        cn = xav_air_callee_name(args)
        if (cn is None):
            return None
        else:
            return al_map_get_or(sigm, cn, None)
    else:
        return None

# Tests whether every type of a type list is val.
def xav_air_all_val_tys_p(tys: XaiStrList) -> bool:
    if (tys is None):
        return True
    elif al_equal(head(tys), "val"):
        return xav_air_all_val_tys_p(tail(tys))
    else:
        return None

# Check call.ext C arguments from index `i`: raw i64, ptr, f64 or f32 only (never a val), and no f32 at or past
# `nfixed` when `nfixed` > 0 (variadic arguments are promoted), as xa-air-v-check-ext-args.
def xav_air_ext_args_err(xs, i: int, nfixed: int, op: str, val_ty: XaiStrStrMap) -> str | None:
    if (not pairp(xs)):
        return None
    else:
        ty = xav_air_opnd_ty(head(xs), val_ty)
        if (not (al_equal(ty, "i64") or al_equal(ty, "ptr") or al_equal(ty, "f64") or al_equal(ty, "f32"))):
            return (op + " C argument " + str(i) + " must be raw i64/ptr/f64/f32 (got " + xav_air_ty_name(ty) + ")")
        elif ((nfixed > 0) and (i >= nfixed) and al_equal(ty, "f32")):
            return (op + " variadic C argument " + str(i) + " must be promoted to i64/ptr/f64 (got f32)")
        else:
            return xav_air_ext_args_err(tail(xs), al_wrap((i + 1)), nfixed, op, val_ty)

# Typing of call.ext / call.ext.raw after the `(sym C_NAME) (i nfixed)` metadata the parser checks
# (xa-air-v-check-ext-call): raw C arguments and at most one raw i64, f64 or f32 result. Unlike the compiler, no ptr
# result: a C return value is unchecked, so a ptr (and through l.tag a val) minted from it would forge provenance.
def xav_air_ext_call_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap) -> str | None:
    nf = xav_air_nth_opnd(args, 1)
    nfixed = (nth(1, nf) if al_truthy(xav_air_int_imm_p(nf)) else 0)
    d0 = (tail(head(dsts)) if pairp(dsts) else None)
    if (pairp(dsts) and pairp(tail(dsts))):
        return (op + " supports at most 1 return value")
    elif al_equal(d0, "ptr"):
        return (op + " cannot define a ptr destination (a C result is unchecked)")
    elif (pairp(dsts) and (not (al_equal(d0, "i64") or al_equal(d0, "f64") or al_equal(d0, "f32")))):
        return (op + " return must be raw i64/f64/f32 (got " + xav_air_ty_name(d0) + ")")
    else:
        return xav_air_ext_args_err((tail(tail(args)) if (pairp(args) and pairp(tail(args))) else None), 0, nfixed, op, val_ty)

# Typing of calls: a direct call must name a module function and match its signature (xa-air-v-check-call-sig-*),
# closure calls (call.clo and h.mv.call) take val callee/arguments and define only val destinations, C calls follow
# xav-air-ext-call-typing-err, and no call.rt whose result types are unchecked may define a raw ptr.
def xav_air_call_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap, sigm: dict[str, Any]) -> str | None:
    if (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw")):
        return xav_air_ext_call_typing_err(dsts, op, args, val_ty)
    elif (al_equal(op, "call") or al_equal(op, "call.u")):
        sig = xav_air_direct_sig(op, args, sigm)
        if (sig is None):
            return (op + " target must be a function of this module (got " + xav_air_ty_name(xav_air_callee_name(args)) + ")")
        else:
            return al_or(
                xav_air_opnds_match_err(tail(args), head(sig), val_ty, (op + " argument"), 0, None),
                lambda: xav_air_dsts_match_err(dsts, tail(sig), op)
            )
    elif (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")):
        return al_or(
            xav_air_dsts_in_err(dsts, "val", op),
            lambda: xav_air_opnds_in_err(args, "val", val_ty, op, 0)
        )
    elif al_truthy(xav_air_has_ptr_dst_p(dsts)):
        return (op + " cannot define a ptr destination (its result types are unchecked)")
    else:
        return None

# The ptr provenance and closure rules for h.clo.new: the target must be a module function whose parameters and
# results are all val or (with zero captures) a known static builtin closure (matching xa-be-x64-clo-lbl), and
# every captured env operand must be a val so no raw word or ptr enters the GC-scanned closure env.
def xav_air_clo_new_err(args, val_ty: XaiStrStrMap, sigm: dict[str, Any], bclos: XaiStrSet) -> str | None:
    cn = xav_air_callee_name(args)
    caps = (tail(args) if pairp(args) else None)
    sig = (None if (cn is None) else al_map_get_or(sigm, cn, None))
    if (cn is None):
        return "h.clo.new target must be a (sym FN)"
    elif al_truthy(xav_air_bi_alias_p(cn)):
        if ((caps is None) and (al_sub(cn, 7, al_len(cn)) in bclos)):
            return None
        else:
            return ("h.clo.new target must be a module function or 0-capture builtin closure (got " + cn + ")")
    elif (not (sig is None)):
        if (al_truthy(xav_air_all_val_tys_p(head(sig))) and al_truthy(xav_air_all_val_tys_p(tail(sig)))):
            return xav_air_opnds_in_err(caps, "val", val_ty, "h.clo.new", 1)
        else:
            return ("h.clo.new target " + cn + " must have an all-val signature (closure calls are untyped)")
    elif ((caps is None) and (cn in bclos)):
        return None
    else:
        return ("h.clo.new target must be a module function or 0-capture builtin closure (got " + cn + ")")

# Per-op typing dispatch (memory/atomic, TC, call, SIMD, AIR-H, AIR-L), or nil for ops with no typing rule.
def xav_air_op_typing_err(dsts: XaiStrPairList, op: str, args, val_ty: XaiStrStrMap, sigm: dict[str, Any], bclos: XaiStrSet) -> str | None:
    if al_truthy(xav_air_mem_base_op_p(op)):
        return xav_air_mem_typing_err(dsts, op, args, val_ty)
    elif (al_equal(op, "l.tc.load") or al_equal(op, "l.tc.store")):
        return xav_air_tc_typing_err(dsts, op, args, val_ty)
    elif al_truthy(xav_air_is_any_call_p(op)):
        return xav_air_call_typing_err(dsts, op, args, val_ty, sigm)
    elif al_equal(op, "h.clo.new"):
        return al_or(
            xav_air_h_typing_err(dsts, op, args, val_ty),
            lambda: xav_air_clo_new_err(args, val_ty, sigm, bclos)
        )
    elif (al_equal(op, "v.sdot") or
        al_equal(op, "v.f16.widen") or
        al_equal(op, "v.f16.narrow") or
        al_equal(op, "l.f16.widen") or
        al_equal(op, "l.f16.narrow")):
        return xav_air_fpx_typing_err(dsts, op, args, val_ty)
    elif al_truthy(xav_air_op_family_p(op, "v.")):
        return xav_air_v_typing_err(dsts, op, args, val_ty)
    elif al_truthy(xav_air_op_family_p(op, "h.")):
        return xav_air_h_typing_err(dsts, op, args, val_ty)
    else:
        return xav_air_l_typing_err(dsts, op, args, val_ty)

# Whether operand position `i` of `op` may hold a raw ptr: a memory base, the l.tag, l.memcpy and l.memset pointer
# operands, a comparison, a select arm, refine, an l.sys argument, or a call argument (typed by the callee signature,
# or refused at the call's safepoint by Rule P1).
def xav_air_ptr_opnd_pos_ok_p(op: str, args, i: int) -> bool:
    if al_truthy(xav_air_mem_base_op_p(op)):
        return al_bool(al_num_eq(i, (0 if (xav_air_lead_ty(args) is None) else 1)))
    elif (al_equal(op, "l.tag") or
        al_equal(op, "l.memset") or
        al_equal(op, "h.refine") or
        al_equal(op, "l.ptr.to.i64") or
        al_equal(op, "l.ptr.add")):
        return al_bool(al_num_eq(i, 0))
    elif al_equal(op, "l.memcpy"):
        return al_bool((i < 2))
    elif al_truthy(xav_air_int_cmp_op_p(op)):
        return True
    elif al_equal(op, "l.select"):
        return al_bool((i > 0))
    elif (al_equal(op, "l.sys") or al_truthy(xav_air_is_any_call_p(op))):
        return al_bool((i > 0))
    else:
        return None

# Error for the first ptr-typed SSA operand of `xs` (numbered from `i`) at a position that cannot hold a raw ptr.
def xav_air_ptr_opnds_err(op: str, args, xs: Any, val_ty: XaiStrStrMap, i: int) -> str | None:
    if (not pairp(xs)):
        return None
    elif (al_truthy(xav_air_var_opnd_p(head(xs))) and
        al_equal(al_map_get_or(val_ty, str(head(xs)), None), "ptr") and
        (not al_truthy(xav_air_ptr_opnd_pos_ok_p(op, args, i)))):
        return (op + " operand " + str(i) + " cannot be a raw ptr ('" + str(head(xs)) + "' would escape Rule P1 tracking)")
    else:
        return xav_air_ptr_opnds_err(op, args, tail(xs), val_ty, al_wrap((i + 1)))

# Ops that may define a raw ptr destination: l.addr, l.alloc and l.alloc.fill (the privileged producers never
# verify) and a select or refine of ptrs (each typed above). No call may: xav-air-fn-sig-err bars ptr results.
def xav_air_ptr_dst_ok_p(op: str, ffi_i2p_p: bool, priv_p: bool) -> bool:
    return (
        True
        if al_equal(op, "l.addr")
        else (
            True
            if al_equal(op, "l.alloc")
            else (
                True
                if al_equal(op, "l.alloc.fill")
                else (
                    True
                    if al_equal(op, "l.select")
                    else (
                        True
                        if al_equal(op, "h.refine")
                        else (
                            ffi_i2p_p
                            if al_truthy(ffi_i2p_p)
                            else (
                                (al_equal(op, "l.alloca") or (al_equal(op, "l.i64.to.ptr") or al_equal(op, "l.ptr.add")))
                                if al_truthy(priv_p)
                                else None
                            )
                        )
                    )
                )
            )
        )
    )

# True when clause list carries `(cap ffi)` / `(cap "ffi")` / `(attr cap "ffi")` (inline FFI ptr cast).
def xav_air_clauses_ffi_cap_p(cls) -> bool:
    if (not pairp(cls)):
        return None
    else:
        c = head(cls)
        h = (xav_air_id(head(c)) if pairp(c) else None)
        if (al_equal(h, "cap") and pairp(tail(c)) and al_equal(xav_air_id(nth(1, c)), "ffi")):
            return True
        elif (al_equal(h, "attr") and
            pairp(tail(c)) and
            pairp(tail(tail(c))) and
            al_equal(xav_air_id(nth(1, c)), "cap") and
            al_equal(xav_air_id(nth(2, c)), "ffi")):
            return True
        elif (al_equal(h, "attrs") and pairp(tail(c)) and al_truthy(xav_air_clauses_ffi_cap_p(tail(c)))):
            return True
        else:
            return xav_air_clauses_ffi_cap_p(tail(cls))

# True when function attrs carry `(caps ... ffi ...)` allowing inline `(cap ffi)` `l.i64.to.ptr`.
def xav_air_fn_has_ffi_cap_p(attrs) -> bool:
    if (not pairp(attrs)):
        return None
    else:
        a = head(attrs)
        h = (xav_air_id(head(a)) if pairp(a) else None)
        if (al_equal(h, "caps") and al_truthy(xav_air_list_has_id_p(tail(a), "ffi"))):
            return True
        else:
            return xav_air_fn_has_ffi_cap_p(tail(attrs))

# Check one non-terminator instruction: a known non-terminator op of the right arity needing no privilege
# (except `(cap ffi)` `l.i64.to.ptr` inside an `ffi`-capable fn, mirroring `src/xa_air_verify.aln`), no
# (type ptr) operand, valid destination types, its per-op typing, and the raw ptr operand and destination rules;
# `env` is (vec op-map sig-map val-ty block-param-types fn-results var-results-p builtin-clo-set fn-ffi-p).
def xav_air_check_inst_types(ins, env: list[Any], pfx: str) -> str | None:
    dsts = nth(0, ins)
    op = nth(1, ins)
    args = nth(2, ins)
    cls = nth(3, ins)
    val_ty = al_at(env, 2)
    info = al_map_get_or(al_at(env, 0), op, None)
    nargs = xav_list_len(args)
    priv_p = (al_at(env, 8) if (al_len(env) > 8) else None)
    ffi_i2p_p = (
        (xav_air_clauses_ffi_cap_p(cls) if al_truthy(al_at(env, 7)) else None)
        if al_equal(op, "l.i64.to.ptr")
        else None
    )
    e = (("unknown AIR op '" + op + "'") if (info is None) else (("terminator '" + op + "' used as an instruction") if al_truthy(xav_air_term_op_p(op)) else (("AIR op '" + op + "' arity mismatch (got " + str(nargs) + " operands)") if ((nargs < al_at(info, 0)) or ((al_at(info, 1) >= 0) and (nargs > al_at(info, 1)))) else (("privileged AIR op '" + op + "' requires a privileged module") if (al_truthy(al_at(info, 2)) and (not al_truthy(ffi_i2p_p)) and (not al_truthy(priv_p))) else ((op + " moves a raw ptr through memory or the TC block, which Rule P1 cannot track") if al_truthy(xav_air_has_ptr_type_arg_p(args)) else al_or(
        xav_air_dsts_valid_err(dsts, op),
        lambda: al_or(
            (
                xav_air_fence_order_err(op, args, xav_air_order_clauses(cls, None))
                if (pairp(cls) or al_equal(op, "l.fence"))
                else None
            ),
            lambda: al_or(
                xav_air_op_typing_err(dsts, op, args, val_ty, al_at(env, 1), al_at(env, 6)),
                lambda: al_or(
                    xav_air_ptr_opnds_err(op, args, args, val_ty, 0),
                    lambda: (
                        (op + " cannot define a ptr destination")
                        if (al_truthy(xav_air_has_ptr_dst_p(dsts)) and
                            (not al_truthy(xav_air_ptr_dst_ok_p(op, ffi_i2p_p, priv_p))))
                        else None
                    )
                )
            )
        )
    ))))))
    if (e is None):
        return None
    else:
        return (pfx + e)

# Check the argument list of every CFG edge against the target block's parameter types. A handler edge is entered
# after the unwind safepoint, so its target takes no raw ptr parameter, and it may omit its arguments only when every
# target parameter is a val (the unwinder delivers vals, as xa-air-v-check-edge-args).
def xav_air_edges_types_err(tgts: list[tuple[str, list[Any]]], b2p: dict[str, Any], allow_omit: bool, val_ty: XaiStrStrMap, pfx: str) -> str | None:
    if (tgts is None):
        return None
    else:
        tg = head(tgts)
        ptys = al_map_get_or(b2p, head(tg), None)
        return al_or(
            ((pfx + "handler block '" + head(tg) + "' cannot take a raw ptr parameter (it is entered after a safepoint)") if (al_truthy(allow_omit) and al_truthy(xav_air_has_ty_p(ptys, "ptr"))) else ((
                None
                if al_truthy(xav_air_all_val_tys_p(ptys))
                else (pfx + "handler edge to '" + head(tg) + "' omits its arguments but the target has non-val parameters")
            ) if (al_truthy(allow_omit) and (tail(tg) is None)) else xav_air_opnds_match_err(tail(tg), ptys, val_ty, (pfx + "edge to '" + head(tg) + "'"), 0, None))),
            lambda: xav_air_edges_types_err(tail(tgts), b2p, allow_omit, val_ty, pfx)
        )

# Tests whether a type list contains `ty`.
def xav_air_has_ty_p(tys: XaiStrList, ty: str) -> bool:
    if (tys is None):
        return None
    elif al_equal(head(tys), ty):
        return True
    else:
        return xav_air_has_ty_p(tail(tys), ty)

# Tests whether a tail-call `ret-guard` kind is one the runtime guards support (xa-air-v-ret-guard-kind-valid-p).
def xav_air_ret_guard_kind_p(k) -> bool:
    return (
        stringp(k) and
        (
            al_equal(k, "any") or
            (
                al_equal(k, "fix") or
                (
                    al_equal(k, "f64") or
                    (
                        al_equal(k, "string") or
                        (
                            al_equal(k, "symbol") or
                            (
                                al_equal(k, "pair") or
                                (
                                    al_equal(k, "list") or
                                    (
                                        al_equal(k, "vec") or
                                        (
                                            al_equal(k, "map") or
                                            (
                                                al_equal(k, "closure") or
                                                (
                                                    al_equal(k, "slice") or
                                                    (
                                                        al_equal(k, "pid") or
                                                        (
                                                            al_equal(k, "i64-vec") or
                                                            (
                                                                al_equal(k, "f64-vec") or
                                                                (
                                                                    al_equal(k, "f32-vec") or
                                                                    (
                                                                        al_equal(k, "i32-vec") or
                                                                        (
                                                                            al_equal(k, "u8-vec") or
                                                                            (
                                                                                al_equal(k, "number") or
                                                                                (
                                                                                    al_equal(k, "bigint") or
                                                                                    (
                                                                                        al_equal(k, "future") or
                                                                                        (
                                                                                            al_equal(k, "raw-f64-struct") or
                                                                                            (al_equal(k, "raw-i64-struct") or (al_equal(k, "ext-bytes") or al_equal(k, "mut-bytes")))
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

# The value of the first `(attr KEY V)` clause as `(found-p . V)`, with V nil when the key is absent.
def xav_air_clause_attr(cls, key: str) -> tuple[bool, Any]:
    if (not pairp(cls)):
        return cons(None, None)
    elif al_truthy((
        lambda c:
            (
                pairp(c) and
                (
                    al_equal(xav_air_id(head(c)), "attr") and
                    (pairp(tail(c)) and al_equal(xav_air_id(nth(1, c)), key))
                )
            )
    )(head(cls))):
        return cons(True, (nth(2, head(cls)) if pairp(tail(tail(head(cls)))) else None))
    else:
        return xav_air_clause_attr(tail(cls), key)

# Collect explicit order clauses, preserving missing values so malformed input cannot hide duplicates.
# local
def xav_air_order_clauses(cls, acc) -> list[Any]:
    if (not pairp(cls)):
        return acc
    else:
        c = head(cls)
        hd = (xav_air_id(head(c)) if pairp(c) else None)
        k = (xav_air_id(nth(1, c)) if (al_equal(hd, "attr") and pairp(tail(c))) else None)
        if (al_equal(hd, "ord") and pairp(tail(c)) and (tail(tail(c)) is None)):
            return xav_air_order_clauses(tail(cls), cons(nth(1, c), acc))
        elif ((al_equal(k, "ord") or al_equal(k, "ordering")) and
            pairp(tail(tail(c))) and
            (tail(tail(tail(c))) is None)):
            return xav_air_order_clauses(tail(cls), cons(nth(2, c), acc))
        elif (al_equal(hd, "ord") or al_equal(k, "ord") or al_equal(k, "ordering")):
            return xav_air_order_clauses(tail(cls), cons(None, acc))
        else:
            return xav_air_order_clauses(tail(cls), acc)

# Validate fence syntax and reserve I/O order names for fences, not atomics or plain ops.
# local
def xav_air_fence_order_err(op: str, args, orders: list[Any]) -> str | None:
    fence_p = al_equal(op, "l.fence")
    raw = (head(orders) if pairp(orders) else (head(args) if (al_truthy(fence_p) and pairp(args)) else None))
    ord = (
        xav_air_id(nth(1, raw))
        if (al_truthy(fence_p) and
            (orders is None) and
            pairp(raw) and
            pairp(tail(raw)) and
            (tail(tail(raw)) is None) and
            al_truthy(member(xav_air_id(head(raw)), ["sym", "str"])))
        else xav_air_id(raw)
    )
    io_p = member(ord, ["io-acq", "io-rel", "io-seq"])
    if (pairp(orders) and (pairp(tail(orders)) or (al_truthy(fence_p) and pairp(args)))):
        return "multiple ordering clauses"
    elif al_truthy(fence_p):
        if (al_truthy(io_p) or al_truthy(member(ord, ["acq", "rel", "acqrel", "sc"]))):
            return None
        else:
            return "invalid or missing l.fence ordering"
    elif al_truthy(io_p):
        return "I/O ordering is only valid on l.fence"
    elif (pairp(orders) and
        (not al_truthy(member(op, ["l.load.acq", "l.load.sc", "l.store.rel", "l.store.sc", "l.cas", "l.xchg", "l.xadd"])))):
        return "ordering attributes are only valid on atomic ops and l.fence"
    else:
        return None

# Whether a tailcall.rt ret-guard target returns a tagged val (xa-air-v-rt-returns-val-p): an all-val module
# function, rt_call_clo(_vec), or an rt_b_* builtin.
def xav_air_rt_returns_val_p(cn: str | None, sigm: dict[str, Any]) -> bool:
    if (cn is None):
        return None
    elif (cn in sigm):
        return xav_air_all_val_tys_p(tail(sigm.get(cn)))
    elif (al_equal(cn, "rt_call_clo") or al_equal(cn, "rt_call_clo_vec")):
        return True
    else:
        return (al_bool((al_len(cn) >= 5)) and al_equal(al_sub(cn, 0, 5), "rt_b_"))

# Whether a tailcall.rt target outside the module returns tagged values (xa-air-v-rt-tagged-val-name-p): a closure
# dispatcher or an rt_b_* builtin other than rt_b_error, which never returns.
# local
def xav_air_rt_tagged_val_name_p(cn: str | None) -> bool:
    return (
        stringp(cn) and
        (
            al_bool((not al_equal(cn, "rt_b_error"))) and
            (
                al_equal(cn, "rt_call_clo") or
                (
                    al_equal(cn, "rt_call_clo_vec") or
                    (al_bool((al_len(cn) >= 5)) and al_equal(al_sub(cn, 0, 5), "rt_b_"))
                )
            )
        )
    )

# Results `crets` of an unguarded tail callee (a direct or module-defined tailcall.rt target) the caller can hand back
# unchanged (xa-air-v-check-tailcall-rets): identical types, or no more vals than an all-val caller returns.
# local
def xav_air_tail_rets_err(op: str, cn, crets, frets) -> str | None:
    if (al_truthy(xav_air_all_val_tys_p(crets)) and
        al_truthy(xav_air_all_val_tys_p(frets)) and
        (xav_list_len(crets) <= xav_list_len(frets))):
        return None
    elif al_equal(crets, frets):
        return None
    else:
        return (op + " to " + xav_air_ty_name(cn) + " return types do not match the caller's result types")

# Error for a closure or tagged-val runtime tail call unless the caller returns one or more vals.
# local
def xav_air_tail_val_ret_err(head_2: str, frets) -> str | None:
    if (pairp(frets) and al_truthy(xav_air_all_val_tys_p(frets))):
        return None
    elif (frets is None):
        return (head_2 + " requires an all-val caller return signature (the caller returns no values)")
    else:
        return (head_2 + " requires an all-val caller return signature")

# Tail-call typing (xa-air-v-check-term-struct): a direct tail call names a module function, passes its parameter
# types and returns the caller's result types (an all-val callee may return fewer than an all-val caller), as does an
# unguarded tailcall.rt to a module function; a closure tail call takes val callee/arguments and needs a caller that
# returns one or more vals, as does a tailcall.rt to a tagged-val runtime target; a `ret-guard` needs a valid kind, a
# single-val caller and a val-returning target.
def xav_air_tailcall_types_err(op: str, args, cls, env: list[Any]) -> str | None:
    val_ty = al_at(env, 2)
    frets = al_at(env, 4)
    rg = xav_air_clause_attr(cls, "ret-guard")
    direct_p = (al_equal(op, "tailcall") or al_equal(op, "tailcall.u"))
    sig = xav_air_direct_sig(op, args, al_at(env, 1))
    cn = xav_air_callee_name(args)
    rt_sig = (
        al_map_get_or(al_at(env, 1), cn, None)
        if (al_equal(op, "tailcall.rt") and (not (cn is None)))
        else None
    )
    if (al_truthy(head(rg)) and (not al_truthy(xav_air_ret_guard_kind_p(tail(rg))))):
        return ("Invalid ret-guard kind on " + op)
    elif (al_truthy(head(rg)) and
        (al_truthy(al_at(env, 5)) or
            (not (pairp(frets) and (tail(frets) is None) and al_equal(head(frets), "val"))))):
        return (op + " ret-guard requires single val return signature")
    elif (al_truthy(direct_p) and (sig is None)):
        return (op + " target must be a function of this module (got " + xav_air_ty_name(cn) + ")")
    elif al_truthy(direct_p):
        return al_or(
            xav_air_opnds_match_err(tail(args), head(sig), val_ty, (op + " argument"), 0, None),
            lambda: (
                (
                    None
                    if al_truthy(xav_air_all_val_tys_p(tail(sig)))
                    else (op + " to " + xav_air_ty_name(cn) + " ret-guard callee must return val results")
                )
                if al_truthy(head(rg))
                else xav_air_tail_rets_err(op, cn, tail(sig), frets)
            )
        )
    elif al_equal(op, "tailcall.clo"):
        return al_or(
            xav_air_opnds_in_err(args, "val", val_ty, op, 0),
            lambda: (None if al_truthy(head(rg)) else xav_air_tail_val_ret_err(op, frets))
        )
    elif (al_truthy(head(rg)) and
        al_equal(op, "tailcall.rt") and
        (not al_truthy(xav_air_rt_returns_val_p(cn, al_at(env, 1))))):
        return ("tailcall.rt ret-guard target must return tagged val: " + xav_air_ty_name(cn))
    elif (al_truthy(head(rg)) or (not al_equal(op, "tailcall.rt"))):
        return None
    elif (not (rt_sig is None)):
        return xav_air_tail_rets_err(op, cn, tail(rt_sig), frets)
    elif al_truthy(xav_air_rt_tagged_val_name_p(cn)):
        return xav_air_tail_val_ret_err(("tailcall.rt to " + xav_air_ty_name(cn)), frets)
    else:
        return None

# Normalize one trap-kind operand over every accepted spelling (bare string or symbol, `(sym k)`, `(kind k)`,
# `(str "k")`), returning the lower-case kind string or nil.
def xav_air_trap_kind_norm(a) -> str | None:
    if (stringp(a) or symbolp(a)):
        return xav_air_id(a)
    elif (pairp(a) and pairp(tail(a)) and al_truthy(member(xav_air_id(head(a)), ["sym", "kind", "str"]))):
        k = nth(1, a)
        if (stringp(k) or symbolp(k)):
            return xav_air_id(k)
        else:
            return None
    else:
        return None

# alien-ir-verify never accepts the compiler-internal leaf-clone bailout trap kind `leaf_bail` (in any spelling):
# it is legal only inside a verified backend leaf clone, never in user/module AIR (ALIEN-LEAF-CABI-DESIGN 5.1).
def xav_air_leaf_bail_err(args: Any) -> str | None:
    if (pairp(args) and al_equal(xav_air_trap_kind_norm(head(args)), "leaf_bail")):
        return "trap kind leaf_bail is reserved for compiler leaf clones"
    else:
        return None

# Function attributes reserved for privileged runtime modules: alien-ir-verify checks unprivileged modules only, so
# `noguard` and `no-tc` are each rejected unconditionally (ALIEN-LEAF-CABI-DESIGN Section 5.1).
def xav_air_fn_priv_attr_err(fn_name: str, fn_attrs) -> str | None:
    if al_truthy(xav_air_list_has_id_p(fn_attrs, "noguard")):
        return (fn_name + ": function attr noguard requires a privileged module")
    elif al_truthy(xav_air_list_has_id_p(fn_attrs, "no-tc")):
        return (fn_name + ": function attr no-tc requires a privileged module")
    else:
        return None

# Check a terminator (xa-air-v-check-term-struct): a known terminator op of the right arity, a b1 br condition, a val
# or raw-integer switch scrutinee, val-only h.catch-ret values (the unwinder delivers them as vals), returns against
# the function results (a var-results function may return fewer), tail-call typing, no raw ptr outside a typed
# return, tail-call or jump position, and typed CFG edges.
def xav_air_check_term_types(term, env: list[Any], pfx: str) -> str | None:
    op = nth(1, term)
    args = nth(2, term)
    val_ty = al_at(env, 2)
    info = al_map_get_or(al_at(env, 0), op, None)
    nargs = xav_list_len(args)
    e = (("unknown AIR terminator '" + op + "'") if (info is None) else ("ordering attributes are not valid on terminators" if (pairp(nth(3, term)) and pairp(xav_air_order_clauses(nth(3, term), None))) else (("AIR terminator '" + op + "' arity mismatch (got " + str(nargs) + " operands)") if ((nargs < al_at(info, 0)) or ((al_at(info, 1) >= 0) and (nargs > al_at(info, 1)))) else (xav_air_opnd_in_err(xav_air_nth_opnd(args, 0), "b1", val_ty, "br condition") if al_equal(op, "br") else (xav_air_opnd_in_err(xav_air_nth_opnd(args, 0), "val-or-raw-int", val_ty, "switch scrutinee") if al_equal(op, "switch") else (xav_air_opnds_in_err(args, "val", val_ty, op, 0) if al_equal(op, "h.catch-ret") else (xav_air_opnds_match_err(args, al_at(env, 4), val_ty, "ret", 0, al_at(env, 5)) if al_equal(op, "ret") else (xav_air_tailcall_types_err(op, args, nth(3, term), env) if (al_equal(op, "tailcall") or
        al_equal(op, "tailcall.u") or
        al_equal(op, "tailcall.clo") or
        al_equal(op, "tailcall.rt")) else (None if al_equal(op, "jump") else (xav_air_leaf_bail_err(args) if (al_equal(op, "trap") and (not (xav_air_leaf_bail_err(args) is None))) else xav_air_ptr_opnds_err(op, args, args, val_ty, 0)))))))))))
    if (not (e is None)):
        return (pfx + e)
    else:
        ok, tgts, _vs, _e = xav_air_term_info(term)
        if al_truthy(ok):
            return xav_air_edges_types_err(tgts, al_at(env, 3), None, val_ty, pfx)
        else:
            return None

# Check every instruction, embedded block reference and terminator of every block (including unreachable blocks, so
# dead code cannot hide privileged ops, unknown ops, arity mismatches or type violations); first error or nil.
def xav_air_check_blks_types(blks: list[Any], env: list[Any], fn_name: str) -> str | None:
    if (blks is None):
        return None
    else:
        blk = head(blks)
        pfx = (fn_name + "/" + nth(1, blk) + ": ")
        insts = nth(3, blk)
        irefs = xav_air_partition_inst_blk_refs(insts, None, None)
        e1 = xav_air_check_insts_types(insts, env, pfx)
        return (
            e1
            if al_truthy(e1)
            else al_or(
                xav_air_edges_types_err(tail(irefs), al_at(env, 3), None, al_at(env, 2), pfx),
                lambda: al_or(
                    xav_air_edges_types_err(head(irefs), al_at(env, 3), True, al_at(env, 2), pfx),
                    lambda: al_or(
                        xav_air_check_term_types(nth(4, blk), env, pfx),
                        lambda: xav_air_check_blks_types(tail(blks), env, fn_name)
                    )
                )
            )
        )

# Check each instruction of a block in order, returning the first type-discipline violation or nil.
def xav_air_check_insts_types(insts: list[Any], env: list[Any], pfx: str) -> str | None:
    if (insts is None):
        return None
    else:
        return al_or(
            xav_air_check_inst_types(head(insts), env, pfx),
            lambda: xav_air_check_insts_types(tail(insts), env, pfx)
        )

# Project the type strings out of parsed `(name . type)` parameter pairs, preserving their order.
def xav_air_pair_tys(ps: XaiStrPairList, acc: XaiStrList) -> XaiStrList:
    if (ps is None):
        return reverse(acc)
    else:
        return xav_air_pair_tys(tail(ps), cons(tail(head(ps)), acc))

# Map every block name of a parsed function to the list of its parameter type strings.
def xav_air_blk_param_tys(blks: list[Any], m: dict[str, Any]) -> dict[str, Any]:
    if (blks is None):
        return m
    else:
        blk = head(blks)
        return xav_air_blk_param_tys(tail(blks), map_put(m, nth(1, blk), xav_air_pair_tys(nth(2, blk), None)))

# Parse a `(func ...)` result-type list into canonical type strings.
def xav_air_result_tys(rform, acc: XaiStrList) -> XaiStrList:
    if pairp(rform):
        return xav_air_result_tys(tail(rform), cons(xav_air_type_str(head(rform)), acc))
    else:
        return reverse(acc)

def xav_air_sig_tys_err_opts(tys: XaiStrList, what: str, priv_p: bool) -> str | None:
    if (tys is None):
        return None
    elif (not al_truthy(xav_air_valid_ty_p(head(tys)))):
        return (what + " has invalid AIR type " + head(tys))
    elif ((not al_truthy(priv_p)) and al_equal(head(tys), "ptr")):
        return (what + " cannot be a raw ptr (Rule P1 tracks ptrs within one function only)")
    else:
        return xav_air_sig_tys_err_opts(tail(tys), what, priv_p)

# Error for the first type of `tys` that is invalid or a raw `ptr` (a function boundary is no place for a derived
# pointer: closure and runtime calls are untyped), naming the signature part `what`.
def xav_air_sig_tys_err(tys: XaiStrList, what: str) -> str | None:
    return xav_air_sig_tys_err_opts(tys, what, None)

# Error for the first block whose parameter list holds an invalid AIR type, or nil.
def xav_air_blk_params_valid_err(blks: list[Any], fn_name: str) -> str | None:
    if (blks is None):
        return None
    else:
        e = xav_air_dsts_valid_err(nth(2, head(blks)), "block parameter")
        if (e is None):
            return xav_air_blk_params_valid_err(tail(blks), fn_name)
        else:
            return (fn_name + "/" + nth(1, head(blks)) + ": " + e)

def xav_air_fn_sig_err_opts(fn_name: str, ptys: XaiStrList, frets: XaiStrList, vr_p: bool, priv_p: bool) -> str | None:
    e = al_or(
        xav_air_sig_tys_err_opts(ptys, "function parameter", priv_p),
        lambda: al_or(
            xav_air_sig_tys_err_opts(frets, "function result", priv_p),
            lambda: (
                "var-results requires eight val result slots"
                if (al_truthy(vr_p) and
                    (not al_equal(frets, ["val", "val", "val", "val", "val", "val", "val", "val"])))
                else None
            )
        )
    )
    if (e is None):
        return None
    else:
        return (fn_name + ": " + e)

# Signature checks of one function: valid, ptr-free parameter and result types, and a var-results attribute only on
# the eight-val result signature the multiple-value protocol pads (xa-air-v-verify-fn-opts).
def xav_air_fn_sig_err(fn_name: str, ptys: XaiStrList, frets: XaiStrList, vr_p: bool) -> str | None:
    return xav_air_fn_sig_err_opts(fn_name, ptys, frets, vr_p, None)

# Collect each module function's `(param-types . result-types)` signature, rejecting duplicate function names.
def xav_air_collect_sigs(fns: list[Any], m: dict[str, Any]) -> tuple[bool, dict[str, Any], str | None]:
    if (fns is None):
        return (True, m, None)
    else:
        f = head(fns)
        nm = xav_air_id(nth(1, f))
        if (nm is None):
            return xav_air_collect_sigs(tail(fns), m)
        elif (nm in m):
            return (None, m, ("duplicate AIR function '" + nm + "'"))
        else:
            ok, ps, _e = ((True, None, None) if (nth(2, f) is None) else xav_air_parse_params_loop(nth(2, f), None))
            if (ok is None):
                return xav_air_collect_sigs(tail(fns), m)
            else:
                return xav_air_collect_sigs(tail(fns), map_put(m, nm, cons(xav_air_pair_tys(ps, None), xav_air_result_tys(nth(4, f), None))))

# Does any module-level `(attrs ...)` item of an air-module carry the `privileged` attribute (runtime modules only)?
def xav_air_mod_privileged_p(mod_form) -> bool:
    return xav_air_items_privileged_p(tail(tail(mod_form)))

# Scan module items for an `(attrs ... privileged ...)` item.
def xav_air_items_privileged_p(items) -> bool:
    if (not pairp(items)):
        return None
    elif (pairp(head(items)) and
        al_equal(xav_air_id(head(head(items))), "attrs") and
        al_truthy(xav_air_list_has_id_p(tail(head(items)), "privileged"))):
        return True
    else:
        return xav_air_items_privileged_p(tail(items))

# Verify a single parsed AIR (func ...) form; `menv` is (vec op-map sig-map builtin-clo-set) for the type-discipline pass.
def xav_air_verify_fn_form(fform, fn_eff_map: XaiStrSet, menv: list[Any]):
    if (not (pairp(fform) and
        al_equal(xav_air_id(head(fform)), "func") and
        pairp(tail(fform)) and
        pairp(tail(tail(fform))) and
        pairp(tail(tail(tail(fform)))) and
        pairp(tail(tail(tail(tail(fform))))) and
        pairp(tail(tail(tail(tail(tail(fform)))))))):
        return (None, "malformed (func ...) form")
    else:
        fn_name = xav_air_id(nth(1, fform))
        pform = nth(2, fform)
        arr = xav_air_id(nth(3, fform))
        body0 = tail(tail(tail(tail(tail(fform)))))
        if (fn_name is None):
            return (None, "invalid AIR function name")
        elif (not al_equal(arr, "->")):
            return (None, (fn_name + ": expected '->' in func signature"))
        else:
            ok_fp, fparams, err_fp = ((True, None, None) if (pform is None) else xav_air_parse_params_loop(pform, None))
            if (ok_fp is None):
                return (None, (fn_name + ": " + err_fp))
            else:
                bforms = (
                    tail(body0)
                    if (pairp(body0) and pairp(head(body0)) and al_equal(xav_air_id(head(head(body0))), "attrs"))
                    else body0
                )
                ok_bs, blks, b2i, b2a, b2h, err_bs = xav_air_parse_blocks_loop(bforms, 0, None, {}, {}, {}, fn_name)
                if (ok_bs is None):
                    return (None, err_bs)
                elif (not ((nth(2, head(blks)) is None) or al_equal(nth(2, head(blks)), fparams))):
                    return (None, (fn_name + ": entry block parameters must be empty or mirror the function parameters"))
                else:
                    ok_cfg, succs_m, preds_m, err_cfg = xav_air_build_cfg_loop(blks, b2i, b2a, b2h, fn_name, {}, {})
                    if (ok_cfg is None):
                        return (None, err_cfg)
                    else:
                        fp_m = xav_air_p1_add_param_ptrs_all(fparams, {})
                        init_db = xav_air_init_fp_map(fparams, 0, {})
                        init_dp = xav_air_init_fp_map(fparams, -1, {})
                        init_vt = xav_air_init_fp_ty(fparams, {})
                        ok_d, def_blk, def_pos, val_ty, err_d = xav_air_collect_all_defs(blks, fp_m, init_db, init_dp, init_vt, fn_name)
                        if (ok_d is None):
                            return (None, err_d)
                        else:
                            rpo, reach = xav_air_rpo_loop([cons(0, al_map_get_or(succs_m, 0, None))], succs_m, map_put({}, 0, True), None)
                            dom0 = xav_air_init_dom_loop(rpo, reach, {})
                            max_it = al_wrap((al_wrap((4 * xav_list_len(rpo))) + 64))
                            ok_dom, dom_m, dom_conv_err = xav_air_dom_fixpt(rpo, reach, preds_m, dom0, max_it, fn_name)
                            if (ok_dom is None):
                                return (None, dom_conv_err)
                            else:
                                dom_err = xav_air_check_all_dom(blks, reach, dom_m, def_blk, def_pos, fn_name)
                                frets = xav_air_result_tys(nth(4, fform), None)
                                fn_attrs = (
                                    tail(head(body0))
                                    if (pairp(body0) and pairp(head(body0)) and al_equal(xav_air_id(head(head(body0))), "attrs"))
                                    else None
                                )
                                vr_p = xav_air_list_has_id_p(fn_attrs, "var-results")
                                fn_ffi_p = xav_air_fn_has_ffi_cap_p(fn_attrs)
                                priv_p = (al_at(menv, 3) if (al_len(menv) > 3) else None)
                                no_tc_p = (xav_air_list_has_id_p(fn_attrs, "no-tc") if al_truthy(priv_p) else None)
                                tenv = [
                                    al_at(menv, 0),
                                    al_at(menv, 1),
                                    val_ty,
                                    xav_air_blk_param_tys(blks, {}),
                                    frets,
                                    vr_p,
                                    al_at(menv, 2),
                                    fn_ffi_p,
                                    priv_p
                                ]
                                ty_err = (
                                    al_or(
                                        (None if al_truthy(priv_p) else xav_air_fn_priv_attr_err(fn_name, fn_attrs)),
                                        lambda: al_or(
                                            xav_air_fn_sig_err_opts(fn_name, xav_air_pair_tys(fparams, None), frets, vr_p, priv_p),
                                            lambda: al_or(
                                                xav_air_blk_params_valid_err(blks, fn_name),
                                                lambda: xav_air_check_blks_types(blks, tenv, fn_name)
                                            )
                                        )
                                    )
                                    if (dom_err is None)
                                    else None
                                )
                                if (not (dom_err is None)):
                                    return (None, dom_err)
                                elif (not (ty_err is None)):
                                    return (None, ty_err)
                                elif al_truthy(no_tc_p):
                                    return (True, "OK")
                                else:
                                    nptrs = xav_air_count_ptr_vals(val_ty)
                                    if al_num_eq(nptrs, 0):
                                        return (True, "OK")
                                    else:
                                        blk_m = xav_air_index_blks_m(blks, {})
                                        e_defd = xav_air_p1_add_param_ptrs(fparams, {})
                                        in0 = map_put({}, 0, [e_defd, {}, {}])
                                        p1_steps = xav_air_p1_step_bound(xav_list_len(blks), nptrs)
                                        p1_err = xav_air_p1_wl_loop([0], blk_m, b2i, fn_eff_map, in0, fn_name, p1_steps)
                                        if (not (p1_err is None)):
                                            return (None, p1_err)
                                        else:
                                            return (True, "OK")

# Mark every parameter name in `ps` in a lookup set (used to identify entry function parameters).
def xav_air_p1_add_param_ptrs_all(ps: XaiStrPairList, m: XaiStrSet) -> XaiStrSet:
    return xav_list_fold((lambda acc, p: map_put(acc, head(p), True)), m, ps)

# Initialize an SSA metadata map (`def-blk` or `def-pos`) with a uniform value `val` for all function parameters.
def xav_air_init_fp_map[K, A, V](ps: list[tuple[K, A]], val: V, m: dict[K, V]) -> dict[K, V]:
    return xav_list_fold((lambda acc, p: map_put(acc, head(p), val)), m, ps)

# Seed the SSA value-type map with the declared types of all function parameters.
def xav_air_init_fp_ty(ps: XaiStrPairList, m: XaiStrStrMap) -> XaiStrStrMap:
    return xav_list_fold((lambda acc, p: map_put(acc, head(p), tail(p))), m, ps)

# Collect function effect summary map (fname -> alloc/move/hp-p) and list of func forms, rejecting dotted tails.
def xav_air_scan_mod_items(items: Any, fns: list[Any], fn_eff_map: XaiStrSet) -> tuple[bool, list[Any], XaiStrSet, str | None]:
    if (items is None):
        return (True, reverse(fns), fn_eff_map, None)
    elif (not pairp(items)):
        return (None, None, fn_eff_map, "malformed air-module item list (dotted tail)")
    else:
        it = head(items)
        if (pairp(it) and al_equal(xav_air_id(head(it)), "func")):
            if (xav_list_len(it) < 6):
                return (None, None, fn_eff_map, "malformed (func ...) form")
            else:
                fn_name = xav_air_id(nth(1, it))
                body0 = tail(tail(tail(tail(tail(it)))))
                has_attrs = (pairp(body0) and (pairp(head(body0)) and al_equal(xav_air_id(head(head(body0))), "attrs")))
                if (fn_name is None):
                    return (None, None, fn_eff_map, "invalid AIR function name")
                elif (fn_name in fn_eff_map):
                    return (None, None, fn_eff_map, ("duplicate AIR function name: " + fn_name))
                elif (al_truthy(has_attrs) and
                    ((xav_list_len(head(body0)) < 1) or
                        (not al_truthy(xav_air_clauses_proper_p(tail(head(body0))))))):
                    return (None, None, fn_eff_map, "malformed function (attrs ...) form")
                else:
                    alloc_p = (xav_air_fn_has_alloc_eff_p(tail(head(body0))) if al_truthy(has_attrs) else None)
                    return xav_air_scan_mod_items(tail(items), cons(it, fns), map_put(fn_eff_map, fn_name, alloc_p))
        elif (pairp(it) and
            (al_equal(xav_air_id(head(it)), "attrs") or al_equal(xav_air_id(head(it)), "data"))):
            return xav_air_scan_mod_items(tail(items), fns, fn_eff_map)
        else:
            return (None, None, fn_eff_map, ("unknown air-module item: " + xav_trunc(format_sexp(it), 80)))

# Verify every AIR `(func ...)` form in a module against `fn-eff-map`, stopping on the first failure and counting verified functions.
def xav_air_verify_fns_loop(fns: list[Any], fn_eff_map: XaiStrSet, cnt: int, menv: list[Any]) -> tuple[bool, str, int]:
    if (fns is None):
        return (True, "OK", cnt)
    else:
        ok, err = xav_air_verify_fn_form(head(fns), fn_eff_map, menv)
        if (ok is None):
            return (None, err, cnt)
        else:
            return xav_air_verify_fns_loop(tail(fns), fn_eff_map, al_wrap((cnt + 1)), menv)

# The effect pass only needs to parse operands and clauses for calls that may or may not safepoint.
# The later structural pass still parses and validates every statement, including faulting shapes here.
def xav_air_eff_raw_inst_sp_p(form, fn_eff_map: XaiStrSet) -> bool:
    if (not pairp(form)):
        return None
    else:
        head_2 = xav_air_id(head(form))
        rhs = (nth(2, form) if al_equal(head_2, "=") else None)
        op = ((xav_air_id(head(rhs)) if pairp(rhs) else None) if al_equal(head_2, "=") else head_2)
        if (op is None):
            return None
        elif al_truthy(xav_air_op_always_sp_p(op)):
            return True
        elif (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")):
            ok, ins, _e = xav_air_parse_inst(form)
            return (xav_air_inst_is_safepoint_p(ins, fn_eff_map) if al_truthy(ok) else None)
        elif (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt")):
            ok, ins, _e = xav_air_parse_inst(form)
            return (xav_air_term_is_safepoint_p(ins, fn_eff_map) if al_truthy(ok) else None)
        else:
            return None

# Scan a block's raw statements to detect whether any instruction or terminator may reach a GC safepoint under `fn-eff-map`.
def xav_air_eff_scan_stmts(stmts: Any, fn_eff_map: XaiStrSet) -> bool:
    if (not pairp(stmts)):
        return None
    elif al_truthy(xav_air_eff_raw_inst_sp_p(head(stmts), fn_eff_map)):
        return True
    else:
        return xav_air_eff_scan_stmts(tail(stmts), fn_eff_map)

# Scan all `(block ...)` forms of a function to test whether its body contains any direct or transitive safepoint.
def xav_air_eff_scan_blks(blks: Any, fn_eff_map: XaiStrSet) -> bool:
    if (not pairp(blks)):
        return None
    elif (pairp(head(blks)) and
        al_equal(xav_air_id(head(head(blks))), "block") and
        (xav_list_len(head(blks)) >= 4) and
        al_truthy(xav_air_eff_scan_stmts(tail(tail(tail(head(blks)))), fn_eff_map))):
        return True
    else:
        return xav_air_eff_scan_blks(tail(blks), fn_eff_map)

# Skip optional function `(attrs ...)` and check whether an AIR function's body can trigger a safepoint under the current effect map.
def xav_air_eff_fn_body_sp_p(fn_form, fn_eff_map: XaiStrSet) -> bool:
    if (not (pairp(fn_form) and (xav_list_len(fn_form) >= 6))):
        return None
    else:
        body0 = tail(tail(tail(tail(tail(fn_form)))))
        blks = (
            tail(body0)
            if (pairp(body0) and pairp(head(body0)) and al_equal(xav_air_id(head(head(body0))), "attrs"))
            else body0
        )
        return xav_air_eff_scan_blks(blks, fn_eff_map)

# Run one monotone pass marking AIR functions as safepointing whenever their bodies call an already-marked callee or allocating op.
def xav_air_eff_pass(fns: list[Any], fn_eff_map: XaiStrSet, changed: bool):
    if (fns is None):
        return (fn_eff_map, changed)
    else:
        fn_form = head(fns)
        fname = xav_air_id(nth(1, fn_form))
        if ((fname is None) or al_truthy(al_map_get_or(fn_eff_map, fname, None))):
            return xav_air_eff_pass(tail(fns), fn_eff_map, changed)
        elif al_truthy(xav_air_eff_fn_body_sp_p(fn_form, fn_eff_map)):
            return xav_air_eff_pass(tail(fns), map_put(fn_eff_map, fname, True), True)
        else:
            return xav_air_eff_pass(tail(fns), fn_eff_map, changed)

# Compute the transitive safepoint effect closure across all functions in an AIR module so callees cannot lie about `nogc`/purity.
def xav_air_eff_fixpt(fns: list[Any], fn_eff_map: XaiStrSet, iters: int):
    if (iters <= 0):
        return (None, fn_eff_map, "AIR transitive safepoint effect closure did not converge")
    else:
        m2, ch = xav_air_eff_pass(fns, fn_eff_map, None)
        if (ch is None):
            return (True, m2, None)
        else:
            return xav_air_eff_fixpt(fns, m2, al_wrap((iters - 1)))

# Verify a parsed (air-module ...) S-expression. Like xa-air-verify-str, only unprivileged modules verify: a module
# declaring the `privileged` attribute could otherwise use raw pointer ops the type discipline never admits.
def xav_air_verify_mod(mod_form):
    return xav_air_verify_mod_opts(mod_form, None)

# Verify a parsed (air-module ...) S-expression; `allow-empty` accepts zero functions and `allow-priv` (strictly
# opt-in for `--ct-rt` runtime audits) admits privileged runtime modules while enforcing all CFG/SSA/typing checks.
def xav_air_verify_mod_ex(mod_form, allow_empty: bool, allow_priv: bool):
    if ((not pairp(mod_form)) or
        (not al_equal(xav_air_id(head(mod_form)), "air-module")) or
        (xav_list_len(mod_form) < 2)):
        return (None, "expected (air-module <name> ...)", 0)
    else:
        ok_s, fns, fn_eff0, err_s = xav_air_scan_mod_items(tail(tail(mod_form)), None, {})
        if (ok_s is None):
            return (None, err_s, 0)
        elif ((not al_truthy(allow_priv)) and al_truthy(xav_air_mod_privileged_p(mod_form))):
            return (None, "air-module declares the privileged attr: alien-ir-verify checks unprivileged modules only", 0)
        elif ((fns is None) and al_truthy(allow_empty)):
            return (True, "OK", 0)
        elif (fns is None):
            return (None, "air-module contains zero functions", 0)
        else:
            ok_e, fn_eff_map, err_e = xav_air_eff_fixpt(fns, fn_eff0, al_wrap((xav_list_len(fns) + 4)))
            if (ok_e is None):
                return (None, err_e, 0)
            else:
                ok_g, sigm, err_g = xav_air_collect_sigs(fns, {})
                if (ok_g is None):
                    return (None, err_g, 0)
                else:
                    ok_f, msg_f, nf = xav_air_verify_fns_loop(fns, fn_eff_map, 0, [
    xav_air_build_op_map(xav_air_op_rows(), {}),
    sigm,
    xav_air_build_str_set(xav_air_builtin_clo_names(), {}),
    allow_priv
])
                    if (ok_f is None):
                        return (None, msg_f, nf)
                    elif al_truthy(allow_priv):
                        return (True, "OK", nf)
                    else:
                        ok_a, msg_a = xav_t2_check_air_abi_mod(mod_form)
                        if (ok_a is None):
                            return (None, msg_a, nf)
                        else:
                            return (True, "OK", nf)

# Verify a parsed (air-module ...) S-expression; `allow-empty` accepts a well-formed module with zero functions (a
# macro-only source whose dump has no MIR either, so nothing is left unverified) instead of rejecting it.
def xav_air_verify_mod_opts(mod_form, allow_empty: bool):
    return xav_air_verify_mod_ex(mod_form, allow_empty, None)

