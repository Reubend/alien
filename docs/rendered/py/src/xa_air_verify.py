# [Alien pure view (python) | 126 fns, 0 structs | 0 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Validates every refinement fact in a list against xa-air-fact-valid-p, recording verifier errors.
def xa_air_v_check_facts_list(facts, fn_name, blk_name, src, ctx, errs):
    if (facts is None):
        return errs
    else:
        f = head(facts)
        if al_truthy(xa_air_fact_valid_p(f)):
            return xa_air_v_check_facts_list(tail(facts), fn_name, blk_name, src, ctx, errs)
        else:
            return xa_air_v_check_facts_list(tail(facts), fn_name, blk_name, src, ctx, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Invalid fact ", format_sexp(f), " on ", ctx)
            ))

# Validates function parameter uniqueness, types, and facts, rejecting imported young or unique facts.
def xa_air_v_check_fn_params(params, seen, fn_name, errs):
    if (params is None):
        return errs
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = xa_air_v_param_type(p)
        facts = xa_air_v_param_facts(p)
        e0 = (
            errs
            if (not al_truthy(xa_sb_has_p(nm, seen)))
            else xa_air_v_push_err(errs, fn_name, None, None, ("Duplicate function param " + str(nm)))
        )
        e1 = (
            e0
            if al_truthy(xa_air_type_valid_p(ty))
            else xa_air_v_push_err(
                e0,
                fn_name,
                None,
                None,
                xa_cat4("Invalid type on function param ", str(nm), ": ", format_sexp(ty))
            )
        )
        e2 = xa_air_v_check_facts_list(facts, fn_name, None, None, ("function param " + str(nm)), e1)
        e3 = (
            xa_air_v_push_err(
                e2,
                fn_name,
                None,
                None,
                ("Function param " + (str(nm) + " cannot carry imported young fact"))
            )
            if al_truthy(xa_air_v_has_fact_p(facts, "young"))
            else e2
        )
        e4 = (
            xa_air_v_push_err(
                e3,
                fn_name,
                None,
                None,
                ("Function param " + (str(nm) + " cannot carry imported unique fact"))
            )
            if al_truthy(xa_air_v_has_fact_p(facts, "unique"))
            else e3
        )
        return xa_air_v_check_fn_params(tail(params), xa_sb_put(nm, True, seen), fn_name, e4)

# Validates that every declared return type in a function signature is a well-formed AIR type.
def xa_air_v_check_fn_rets(rets, idx, fn_name, errs):
    if (rets is None):
        return errs
    else:
        ty = head(rets)
        e1 = (
            errs
            if al_truthy(xa_air_type_valid_p(ty))
            else xa_air_v_push_err(
                errs,
                fn_name,
                None,
                None,
                xa_cat4("Invalid return type #", str(idx), ": ", format_sexp(ty))
            )
        )
        return xa_air_v_check_fn_rets(tail(rets), al_wrap((idx + 1)), fn_name, e1)

# Checks whether every refinement fact in the first list is structurally present in the second.
def xa_air_v_fact_set_eq_loop(fs, other):
    if (fs is None):
        return True
    elif al_truthy(xa_air_v_in_list_p(head(fs), other)):
        return xa_air_v_fact_set_eq_loop(tail(fs), other)
    else:
        return None

# Tests order-independent set equality between two refinement fact lists.
def xa_air_v_facts_eq_p(f1, f2):
    return (xa_air_v_fact_set_eq_loop(f2, f1) if al_truthy(xa_air_v_fact_set_eq_loop(f1, f2)) else None)

# Verifies that the entry block's parameters match the function signature in count, names, types, and facts.
def xa_air_v_check_entry_params_loop(fparams, eparams, idx, fn_name, blk_name, errs):
    if ((fparams is None) and (eparams is None)):
        return errs
    elif ((fparams is None) or (eparams is None)):
        return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            None,
            "Entry block parameter count does not match function parameter count"
        )
    else:
        fp = head(fparams)
        ep = head(eparams)
        fnm = xa_air_v_param_name(fp)
        fty = xa_air_v_param_type(fp)
        ffacts = xa_air_v_param_facts(fp)
        enm = xa_air_v_param_name(ep)
        ety = xa_air_v_param_type(ep)
        efacts = xa_air_v_param_facts(ep)
        e1 = (
            errs
            if al_equal(fnm, enm)
            else xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                None,
                xa_cat4(
                    "Entry block param #",
                    str(idx),
                    " name ",
                    xa_cat3(str(enm), " does not match function param ", str(fnm))
                )
            )
        )
        e2 = (
            e1
            if (al_truthy(xa_air_type_valid_p(fty)) and
                al_truthy(xa_air_type_valid_p(ety)) and
                al_truthy(xa_air_type_eq_p(fty, ety)))
            else xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                None,
                xa_cat4(
                    "Entry block param ",
                    str(enm),
                    " type ",
                    xa_cat3(format_sexp(ety), " does not match function param type ", format_sexp(fty))
                )
            )
        )
        e3 = (
            e2
            if al_truthy(xa_air_v_facts_eq_p(ffacts, efacts))
            else xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                None,
                ("Entry block param " + (str(enm) + " facts do not match function param facts"))
            )
        )
        return xa_air_v_check_entry_params_loop(tail(fparams), tail(eparams), al_wrap((idx + 1)), fn_name, blk_name, e3)

# Verifies that every valtbl entry has a valid type, valid facts, and a live defining site in the CFG.
def xa_air_v_check_valtbl_entries(vnames, valtbl, seen_defs, fn_name, errs):
    if (vnames is None):
        return errs
    else:
        vn = head(vnames)
        e = xa_air_v_val_entry(vn, valtbl)
        if (e is None):
            return xa_air_v_check_valtbl_entries(tail(vnames), valtbl, seen_defs, fn_name, xa_air_v_push_err(errs, fn_name, None, None, ("Missing valtbl entry for " + str(vn))))
        else:
            ty = nth(1, e)
            facts = nth(2, e)
            e1 = (
                errs
                if al_truthy(xa_air_type_valid_p(ty))
                else xa_air_v_push_err(
                    errs,
                    fn_name,
                    None,
                    None,
                    xa_cat4("Invalid valtbl type for ", str(vn), ": ", format_sexp(ty))
                )
            )
            e2 = xa_air_v_check_facts_list(facts, fn_name, None, None, ("value " + str(vn)), e1)
            e3 = (
                xa_air_v_push_err(
                    e2,
                    fn_name,
                    None,
                    None,
                    ("Orphan valtbl entry without defining site: " + str(vn))
                )
                if (not al_truthy(xa_sb_has_p(vn, seen_defs)))
                else e2
            )
            return xa_air_v_check_valtbl_entries(tail(vnames), valtbl, seen_defs, fn_name, e3)

# Checks block-argument arity and type compatibility along a CFG edge into a target block.
def xa_air_v_check_edge_args(arg_ops, bparams, idx, bname, blocks, blkidx, valtbl, fn_name, blk_name, src, errs):
    if ((arg_ops is None) and (bparams is None)):
        return errs
    elif ((arg_ops is None) or (bparams is None)):
        return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4(
                "Block-param arity mismatch on edge to block ",
                str(bname),
                xa_cat3(" (got ", str(al_wrap((idx + xa_list_len(arg_ops)))), ", expected "),
                (str(al_wrap((idx + xa_list_len(bparams)))) + ")")
            )
        )
    else:
        aop = head(arg_ops)
        bp = head(bparams)
        pty = xa_air_v_param_type(bp)
        aty = xa_air_v_op_type(aop, valtbl)
        e1 = (
            (
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4(
                        "Invalid operand on edge to ",
                        str(bname),
                        (" param " + str(xa_air_v_param_name(bp))),
                        (" for expected type " + format_sexp(pty))
                    )
                )
                if ((aty is None) and (not al_eq(xa_air_v_op_tag(aop), sym("var"))))
                else errs
            )
            if ((aty is None) or
                (pty is None) or
                (not al_truthy(xa_air_type_valid_p(pty))) or
                al_truthy(xa_air_type_eq_p(aty, pty)))
            else xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(
                    "Block-param type mismatch on edge to ",
                    str(bname),
                    xa_cat3(" param ", str(xa_air_v_param_name(bp)), ": expected "),
                    xa_cat3(format_sexp(pty), ", got ", format_sexp(aty))
                )
            )
        )
        return xa_air_v_check_edge_args(tail(arg_ops), tail(bparams), al_wrap((idx + 1)), bname, blocks, blkidx, valtbl, fn_name, blk_name, src, e1)

# Tests whether every parameter of a block has type val (required for omitted-arg catch handlers).
def xa_air_v_all_val_params_p(bparams):
    if (bparams is None):
        return True
    elif al_equal(xa_air_v_param_type(head(bparams)), "val"):
        return xa_air_v_all_val_params_p(tail(bparams))
    else:
        return None

# Verifies that a block reference names an existing block and satisfies handler or normal edge-arg rules.
def xa_air_v_check_blkref(bname, arg_ops, blocks, blkidx, valtbl, fn_name, blk_name, src, allow_handler_omit_p, errs):
    tid = xa_sb_get_val(bname, blkidx)
    if (tid is None):
        return xa_air_v_push_err(errs, fn_name, blk_name, src, ("Unknown target block " + str(bname)))
    else:
        tblk = xa_air_v_blk_at(blocks, tid)
        bparams = xa_air_blk_params(tblk)
        is_hnd = xa_air_v_has_attr_p(xa_air_blk_attrs(tblk), "handler")
        if al_truthy(allow_handler_omit_p):
            if (not al_truthy(is_hnd)):
                return xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    ("h.catch.enter target block must carry (attrs handler): " + str(bname))
                )
            elif ((arg_ops is None) and al_truthy(xa_air_v_all_val_params_p(bparams))):
                return errs
            else:
                return xa_air_v_check_edge_args(arg_ops, bparams, 0, bname, blocks, blkidx, valtbl, fn_name, blk_name, src, errs)
        else:
            return xa_air_v_check_edge_args(arg_ops, bparams, 0, bname, blocks, blkidx, valtbl, fn_name, blk_name, src, errs)

# Recursively validates all operands in an instruction or terminator (vars, types, facts, data, block refs).
def xa_air_v_check_op_list(ops, blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs):
    if (ops is None):
        return errs
    else:
        op = head(ops)
        tag = xa_air_v_op_tag(op)
        if al_eq(tag, sym("var")):
            vn = xa_air_v_op_arg1(op)
            if (not al_truthy(xa_sb_has_p(vn, valtbl))):
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, xa_air_v_push_err(errs, fn_name, blk_name, src, ("Undefined variable " + str(vn))))
            else:
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
        elif al_eq(tag, sym("imm-type")):
            ty = xa_air_v_op_arg1(op)
            if (xa_air_type_valid_p(ty) is None):
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, xa_air_v_push_err(errs, fn_name, blk_name, src, ("Invalid imm-type " + format_sexp(ty))))
            else:
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
        elif al_eq(tag, sym("imm-fact")):
            f = xa_air_v_op_arg1(op)
            if (xa_air_fact_valid_p(f) is None):
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, xa_air_v_push_err(errs, fn_name, blk_name, src, ("Invalid imm-fact " + format_sexp(f))))
            else:
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
        elif al_eq(tag, sym("imm-data")):
            lbl = str(xa_air_v_op_arg1(op))
            if (not al_truthy(xa_sb_has_p(lbl, data_map))):
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, xa_air_v_push_err(errs, fn_name, blk_name, src, ("Unknown data label " + lbl)))
            else:
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)
        elif al_eq(tag, sym("blk-ref")):
            bname = xa_air_v_op_arg1(op)
            arg_ops = xa_air_v_op_arg2(op)
            e1 = xa_air_v_check_blkref(bname, arg_ops, blocks, blkidx, valtbl, fn_name, blk_name, src, allow_handler_omit_p, errs)
            return xa_air_v_check_op_list(xa_append_fast(arg_ops, tail(ops)), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, None, e1)
        elif al_eq(tag, sym("sw-arm")):
            bref = xa_air_v_op_arg2(op)
            if al_eq(xa_air_v_op_tag(bref), sym("blk-ref")):
                bname = xa_air_v_op_arg1(bref)
                arg_ops = xa_air_v_op_arg2(bref)
                e1 = xa_air_v_check_blkref(bname, arg_ops, blocks, blkidx, valtbl, fn_name, blk_name, src, None, errs)
                return xa_air_v_check_op_list(xa_append_fast(arg_ops, tail(ops)), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, None, e1)
            else:
                return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, None, xa_air_v_push_err(errs, fn_name, blk_name, src, "Invalid sw-arm target (expected blk-ref)"))
        else:
            return xa_air_v_check_op_list(tail(ops), blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, allow_handler_omit_p, errs)

# Lists AIR opcodes that allocate or tag fresh storage eligible to introduce a unique fact.
def xa_air_v_unique_alloc_op_p(opstr):
    return (
        al_equal(opstr, "h.cons") or
        (
            al_equal(opstr, "h.vec.new") or
            (
                al_equal(opstr, "h.vec.set") or
                (
                    al_equal(opstr, "h.vec.set.reuse") or
                    (
                        al_equal(opstr, "h.map.put") or
                        (
                            al_equal(opstr, "h.map.put.reuse") or
                            (
                                al_equal(opstr, "h.rev.reuse") or
                                (
                                    al_equal(opstr, "h.str.cat") or
                                    (
                                        al_equal(opstr, "h.struct.new") or
                                        (
                                            al_equal(opstr, "h.clo.new") or
                                            (
                                                al_equal(opstr, "h.f64.box") or
                                                (al_equal(opstr, "l.alloc") or (al_equal(opstr, "l.alloc.fill") or al_equal(opstr, "l.tag")))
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

# Fresh-allocating runtime calls (results never alias an input)
def xa_air_v_unique_alloc_rt_p(cname):
    return (
        al_equal(cname, "rt_b_map_put") or
        (
            al_equal(cname, "rt_b_vec_set") or
            (
                al_equal(cname, "rt_b_vec") or
                (
                    al_equal(cname, "rt_b_vec_make") or
                    (
                        al_equal(cname, "rt_b_vecx_append") or
                        (
                            al_equal(cname, "rt_b_vecx_push") or
                            (
                                al_equal(cname, "rt_b_vecx_sub") or
                                (
                                    al_equal(cname, "rt_b_vecx_take") or
                                    (
                                        al_equal(cname, "rt_b_vecx_drop") or
                                        (
                                            al_equal(cname, "rt_b_vecx_tail") or
                                            (
                                                al_equal(cname, "rt_b_list_to_vec") or
                                                (
                                                    al_equal(cname, "rt_b_f64_vec_make") or
                                                    (
                                                        al_equal(cname, "rt_str_append2") or
                                                        (al_equal(cname, "rt_b_string_append") or al_equal(cname, "rt_f64_box"))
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

# In-place FBIP runtime calls: may only produce unique when marked consuming (reuse)
def xa_air_v_fbip_rt_p(cname):
    return (
        al_equal(cname, "rt_fbip_map_put") or
        (al_equal(cname, "rt_fbip_vec_set") or al_equal(cname, "rt_fbip_reverse"))
    )

# Tests whether an instruction's attributes mark it as in-place consuming via (reuse t) or reuse.
def xa_air_v_reuse_attr_p(attrs):
    rattr = xa_air_v_get_attr(attrs, "reuse")
    return (
        True
        if ((not (rattr is None)) and (not (tail(rattr) is None)))
        else al_or(xa_air_v_in_list_p("reuse", attrs), lambda: xa_air_v_in_list_p(sym("reuse"), attrs))
    )

# Checks whether an instruction (AIR op or fresh/FBIP call.rt) may legally produce a unique result.
def xa_air_v_unique_alloc_inst_p(opstr, args, attrs):
    return al_or(
        xa_air_v_unique_alloc_op_p(opstr),
        lambda: (
            (
                lambda cn:
                    (
                        al_or(
                            xa_air_v_unique_alloc_rt_p(cn),
                            lambda: (xa_air_v_reuse_attr_p(attrs) if al_truthy(xa_air_v_fbip_rt_p(cn)) else None)
                        )
                        if stringp(cn)
                        else None
                    )
            )(xa_air_v_callee_name(args))
            if al_equal(opstr, "call.rt")
            else None
        )
    )

# Verifies that the defining site of a unique-annotated SSA value is a legal fresh or consuming allocation.
def xa_air_v_unique_def_ok_p(e, blocks):
    def_op = str(nth(5, e))
    if al_truthy(xa_air_v_unique_alloc_op_p(def_op)):
        return True
    elif (al_equal(def_op, "call.rt") and (not (blocks is None))):
        b = nth(3, e)
        i = nth(4, e)
        if ((b >= 0) and (b < xa_air_v_nblks(blocks))):
            insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, b))
            if ((i >= 0) and (i < xa_air_v_ninsts(insts))):
                ins = xa_air_v_inst_at(insts, i)
                return xa_air_v_unique_alloc_inst_p(def_op, xa_air_inst_args(ins), xa_air_inst_attrs(ins))
            else:
                return None
        else:
            return None
    else:
        return None

# Audits valtbl entries to reject illegal unique facts on constants, entry params, h.refine, or non-alloc ops.
def xa_air_v_check_unique_const_valtbl_blks(vnames, valtbl, blocks, fn_name, errs):
    if (vnames is None):
        return errs
    else:
        vn = head(vnames)
        e = xa_air_v_val_entry(vn, valtbl)
        if (e is None):
            return xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, errs)
        else:
            facts = nth(2, e)
            def_op = str(nth(5, e))
            if al_truthy(xa_air_v_has_fact_p(facts, "unique")):
                if (al_equal(def_op, "h.const") or al_equal(def_op, "imm-data") or al_equal(def_op, "h.refine")):
                    return xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, xa_air_v_push_err(
                        errs,
                        fn_name,
                        None,
                        None,
                        xa_cat3("Illegal unique fact on ", def_op, (" value " + str(vn)))
                    ))
                elif al_equal(def_op, "param"):
                    if (nth(3, e) <= 0):
                        return xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, xa_air_v_push_err(errs, fn_name, None, None, ("Illegal unique fact on param value " + str(vn))))
                    else:
                        return xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, errs)
                elif (not al_truthy(xa_air_v_unique_def_ok_p(e, blocks))):
                    return xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, xa_air_v_push_err(
                        errs,
                        fn_name,
                        None,
                        None,
                        xa_cat3("Illegal unique fact on non-allocating op ", def_op, (" value " + str(vn)))
                    ))
                else:
                    return xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, errs)
            else:
                return xa_air_v_check_unique_const_valtbl_blks(tail(vnames), valtbl, blocks, fn_name, errs)

# Convenience wrapper invoking xa-air-v-check-unique-const-valtbl-blks without block lookup.
def xa_air_v_check_unique_const_valtbl(vnames, valtbl, fn_name, errs):
    return xa_air_v_check_unique_const_valtbl_blks(vnames, valtbl, None, fn_name, errs)

# Identifies fixed-offset AIR-L memory and atomic instructions subject to constant-offset bounds checking.
def xa_air_v_mem_op_p(opstr):
    return (
        al_equal(opstr, "l.load") or
        (
            al_equal(opstr, "l.load.imm") or
            (
                al_equal(opstr, "l.load.vol") or
                (
                    al_equal(opstr, "l.store") or
                    (
                        al_equal(opstr, "l.store.vol") or
                        (
                            al_equal(opstr, "l.store.wb") or
                            (
                                al_equal(opstr, "v.load") or
                                (
                                    al_equal(opstr, "v.store") or
                                    (
                                        al_equal(opstr, "l.load.acq") or
                                        (
                                            al_equal(opstr, "l.load.sc") or
                                            (
                                                al_equal(opstr, "l.store.rel") or
                                                (
                                                    al_equal(opstr, "l.store.sc") or
                                                    (al_equal(opstr, "l.cas") or (al_equal(opstr, "l.xchg") or al_equal(opstr, "l.xadd")))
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

# Normalizes memory instruction operands into (imm-type base offset val) with or without a leading type.
def xa_air_v_mem_operands(args):
    if (args is None):
        return [None, None, None, None]
    elif al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")):
        return [
            xa_air_v_op_arg1(head(args)),
            (nth(1, args) if pairp(tail(args)) else None),
            (nth(2, args) if pairp(tail(tail(args))) else None),
            (nth(3, args) if pairp(tail(tail(tail(args)))) else None)
        ]
    else:
        return [
            None,
            head(args),
            (nth(1, args) if pairp(tail(args)) else None),
            (nth(2, args) if pairp(tail(tail(args))) else None)
        ]

# Resolves the heap-layout window governing a constant-offset access on a val base: the nearest `kind`
# refinement, or only the header word of a tag-N object when a `tag` refinement contradicts that kind. Facts that
# disagree describe a path no value takes, and the one access the compiler emits there is a union member guard
# reading the header of a tag-5 object it statically knows as a string, so every other offset fails closed and a
# contradicting non-pointer tag (0 or 7) admits none. Returns `(name tag min-off max-off var-size-p)`, or nil when
# no layout is known.
def xa_air_v_offset_window(bname, valtbl, blocks):
    kf = xa_air_v_chain_get_fact_loop(bname, "kind", valtbl, blocks, {}, 0)
    if (kf is None):
        return None
    else:
        kname = tail(kf)
        kinfo = xa_air_kind_info(kname)
        if (kinfo is None):
            return None
        else:
            tf = xa_air_v_chain_get_fact_loop(bname, "tag", valtbl, blocks, {}, 0)
            tg = (None if (tf is None) else tail(tf))
            if ((not numberp(tg)) or al_num_eq(tg, nth(1, kinfo))):
                return [kname, nth(1, kinfo), nth(2, kinfo), nth(3, kinfo), nth(4, kinfo)]
            elif ((tg >= 1) and (tg <= 6)):
                return [(kname + (" refined to tag " + str(tg))), tg, (0 - tg), (0 - tg), None]
            else:
                return [(kname + (" refined to non-pointer tag " + str(tg))), tg, 0, -8, None]

# Verifies constant byte offsets against known heap object kind bounds (min-off..max-off) and access width.
def xa_air_v_check_const_offset(opstr, args, valtbl, blocks, fn_name, blk_name, src, errs):
    if (xa_air_v_mem_op_p(opstr) is None):
        return errs
    else:
        mops = xa_air_v_mem_operands(args)
        mty = nth(0, mops)
        base_op = nth(1, mops)
        off_op = nth(2, mops)
        if (al_eq(xa_air_v_op_tag(base_op), sym("var")) and al_eq(xa_air_v_op_tag(off_op), sym("imm-i"))):
            bname = xa_air_v_op_arg1(base_op)
            bty = xa_air_v_val_type(bname, valtbl)
            off = xa_air_v_op_arg1(off_op)
            win = xa_air_v_offset_window(bname, valtbl, blocks)
            if (win is None):
                return errs
            else:
                kname = nth(0, win)
                tag = nth(1, win)
                min_off = nth(2, win)
                max_off = nth(3, win)
                var_p = nth(4, win)
                tb = (8 if (mty is None) else xa_air_type_bytes(mty))
                w = (tb if (tb > 0) else 8)
                lo = ((min_off + tag) if al_truthy(xa_air_v_type_is_p(bty, "ptr")) else min_off)
                hi_end = (((max_off + tag) + 8) if al_truthy(xa_air_v_type_is_p(bty, "ptr")) else (max_off + 8))
                if ((off < lo) or ((var_p is None) and ((off + w) > hi_end))):
                    return xa_air_v_push_err(
                        errs,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat5(
                            "Constant offset ",
                            str(off),
                            " (width ",
                            str(w),
                            xa_cat5(") out of bounds for kind ", str(kname), " [", str(lo), (".." + (str((hi_end - w)) + "]")))
                        )
                    )
                else:
                    return errs
        else:
            return errs

# Extracts the thread-context slot name string from a symbol, string, or kind immediate operand.
def xa_air_v_tc_slot_name(slot_op):
    stag = xa_air_v_op_tag(slot_op)
    if (al_eq(stag, sym("imm-sym")) or al_eq(stag, sym("imm-str")) or al_eq(stag, sym("imm-kind"))):
        return str(xa_air_v_op_arg1(slot_op))
    elif (stringp(slot_op) or symbolp(slot_op)):
        return str(slot_op)
    else:
        return None

# Validates an indexed TC slot access (i64 index, array-sized slot, bounds check, privileged dynamic index).
def xa_air_v_check_tc_idx(idx_op, opstr, sname, qwords, priv_p, valtbl, fn_name, blk_name, src, errs):
    ity = xa_air_v_op_type(idx_op, valtbl)
    e0 = (
        errs
        if al_truthy(xa_air_v_type_is_p(ity, "i64"))
        else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " index must have type i64"))
    )
    if al_num_eq(qwords, 1):
        return xa_air_v_push_err(
            e0,
            fn_name,
            blk_name,
            src,
            (opstr + (" indexed form not allowed on scalar slot " + sname))
        )
    elif al_eq(xa_air_v_op_tag(idx_op), sym("imm-i")):
        k = xa_air_v_op_arg1(idx_op)
        if ((k < 0) or (k >= qwords)):
            return xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " index out of bounds for TC slot ", sname, (": " + str(k)))
            )
        else:
            return e0
    elif (priv_p is None):
        return xa_air_v_push_err(
            e0,
            fn_name,
            blk_name,
            src,
            (opstr + " dynamic TC index requires privileged module")
        )
    else:
        return e0

# Loads that copy a memory word into their destination (plain, indexed, ordered, TC, and atomic old-value reads).
def xa_air_v_ptr_mem_load_op_p(opstr):
    return (
        al_equal(opstr, "l.load") or
        (
            al_equal(opstr, "l.load.imm") or
            (
                al_equal(opstr, "l.load.vol") or
                (
                    al_equal(opstr, "l.load.acq") or
                    (
                        al_equal(opstr, "l.load.sc") or
                        (
                            al_equal(opstr, "l.loadx") or
                            (
                                al_equal(opstr, "l.tc.load") or
                                (al_equal(opstr, "l.cas") or (al_equal(opstr, "l.xchg") or al_equal(opstr, "l.xadd")))
                            )
                        )
                    )
                )
            )
        )
    )

# Stores and atomics whose last operand is the word written to memory (plain, indexed, ordered, and TC stores).
def xa_air_v_ptr_mem_store_op_p(opstr):
    return (
        al_equal(opstr, "l.store") or
        (
            al_equal(opstr, "l.store.vol") or
            (
                al_equal(opstr, "l.storex") or
                (
                    al_equal(opstr, "l.store.rel") or
                    (
                        al_equal(opstr, "l.store.sc") or
                        (
                            al_equal(opstr, "l.tc.store") or
                            (al_equal(opstr, "l.cas") or (al_equal(opstr, "l.xchg") or al_equal(opstr, "l.xadd")))
                        )
                    )
                )
            )
        )
    )

# Returns the last operand of an operand list (the value a store or atomic writes), or nil when empty.
def xa_air_v_last_arg(args):
    if (not pairp(args)):
        return None
    elif (tail(args) is None):
        return head(args)
    else:
        return xa_air_v_last_arg(tail(args))

# True when any instruction destination is declared with type `ptr`.
def xa_air_v_any_ptr_dst_p(dsts):
    if (dsts is None):
        return None
    elif al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), "ptr")):
        return True
    else:
        return xa_air_v_any_ptr_dst_p(tail(dsts))

# Rejects a raw `ptr` moved through memory (a `(type ptr)` access, a ptr loaded into a dst, or a ptr operand stored)
# outside privileged modules: Rule P1 sees only SSA values there (mirrors alien-ir-verify; lowering never emits one).
def xa_air_v_check_ptr_mem(opstr, args, dsts, valtbl, priv_p, fn_name, blk_name, src, errs):
    if (al_truthy(priv_p) or
        (not (al_truthy(xa_air_v_ptr_mem_load_op_p(opstr)) or al_truthy(xa_air_v_ptr_mem_store_op_p(opstr))))):
        return errs
    else:
        mty = (
            xa_air_v_op_arg1(head(args))
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            else None
        )
        ld_ptr = (xa_air_v_any_ptr_dst_p(dsts) if al_truthy(xa_air_v_ptr_mem_load_op_p(opstr)) else None)
        st_ptr = (
            xa_air_v_type_is_p(xa_air_v_op_type(xa_air_v_last_arg(args), valtbl), "ptr")
            if al_truthy(xa_air_v_ptr_mem_store_op_p(opstr))
            else None
        )
        if (al_truthy(xa_air_v_type_is_p(mty, "ptr")) or al_truthy(ld_ptr) or al_truthy(st_ptr)):
            return xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                (opstr + " moves a raw ptr through memory, which requires a privileged module (Rule P1 cannot track it)")
            )
        else:
            return errs

# Verifies l.tc.load/l.tc.store slot existence, privilege level, GC-scanned val typing, and index bounds.
# Sandboxed builtin fast paths may read the sandbox mode, but only privileged code can write it.
def xa_air_v_check_tc_op(opstr, args, dsts, valtbl, priv_p, fn_name, blk_name, src, errs):
    if (not (al_equal(opstr, "l.tc.load") or al_equal(opstr, "l.tc.store"))):
        return errs
    else:
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        slot_op = (head(rem) if pairp(rem) else None)
        sname = xa_air_v_tc_slot_name(slot_op)
        sinfo = (None if (sname is None) else xa_air_tc_slot_info(sname))
        if (sinfo is None):
            return xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                ("Unknown or invalid TC slot in " + (opstr + (": " + format_sexp(slot_op))))
            )
        else:
            scanned_p = nth(1, sinfo)
            qwords = xa_air_tc_slot_qwords(sname)
            nrem = xa_list_len(rem)
            read_sandbox_p = (
                (
                    (
                        (xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), "i64") if pairp(dsts) else None)
                        if al_num_eq(nrem, 1)
                        else None
                    )
                    if al_equal(opstr, "l.tc.load")
                    else None
                )
                if al_equal(sname, "sandbox")
                else None
            )
            ep = (
                xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    ("l.tc.load/store on privileged TC slot requires privileged module: " + sname)
                )
                if ((priv_p is None) and (xa_air_tc_slot_public_p(sname) is None) and (read_sandbox_p is None))
                else errs
            )
            if al_equal(opstr, "l.tc.load"):
                e1 = (
                    ep
                    if al_equal(xa_list_len(dsts), 1)
                    else xa_air_v_push_err(ep, fn_name, blk_name, src, "l.tc.load must have 1 dst")
                )
                e2 = (
                    (
                        lambda dty:
                            (
                                lambda ea:
                                    (
                                        xa_air_v_push_err(
                                            ea,
                                            fn_name,
                                            blk_name,
                                            src,
                                            ("GC-scanned TC slot " + (sname + " requires val dst"))
                                        )
                                        if (al_truthy(scanned_p) and (xa_air_v_type_is_p(dty, "val") is None))
                                        else ea
                                    )
                            )((
                                    e1
                                    if ((not al_truthy(xa_air_v_type_is_p(dty, "ptr"))) and
                                        ((mty is None) or al_truthy(xa_air_type_eq_p(dty, mty))))
                                    else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.tc.load dst type mismatches imm-type")
                                ))
                    )(xa_air_v_dst_type(head(dsts)))
                    if pairp(dsts)
                    else e1
                )
                if al_num_eq(nrem, 1):
                    return e2
                elif al_num_eq(nrem, 2):
                    return xa_air_v_check_tc_idx(nth(1, rem), opstr, sname, qwords, priv_p, valtbl, fn_name, blk_name, src, e2)
                else:
                    return xa_air_v_push_err(e2, fn_name, blk_name, src, "Malformed l.tc.load operands")
            else:
                e0 = (
                    ep
                    if (dsts is None)
                    else xa_air_v_push_err(ep, fn_name, blk_name, src, "l.tc.store cannot have dsts")
                )
                if al_num_eq(nrem, 2):
                    val_op = nth(1, rem)
                    vty = xa_air_v_op_type(val_op, valtbl)
                    e1 = (
                        e0
                        if ((not (vty is None)) and
                            (not al_truthy(xa_air_v_type_is_p(vty, "ptr"))) and
                            ((mty is None) or al_truthy(xa_air_type_eq_p(vty, mty))))
                        else xa_air_v_push_err(e0, fn_name, blk_name, src, "l.tc.store value type mismatches imm-type")
                    )
                    if (al_truthy(scanned_p) and ((vty is None) or (xa_air_v_type_is_p(vty, "val") is None))):
                        return xa_air_v_push_err(
                            e1,
                            fn_name,
                            blk_name,
                            src,
                            xa_cat4("Cannot store non-val type ", format_sexp(vty), " into GC-scanned TC slot ", sname)
                        )
                    else:
                        return e1
                elif al_num_eq(nrem, 3):
                    idx_op = nth(1, rem)
                    val_op = nth(2, rem)
                    vty = xa_air_v_op_type(val_op, valtbl)
                    e1 = xa_air_v_check_tc_idx(idx_op, opstr, sname, qwords, priv_p, valtbl, fn_name, blk_name, src, e0)
                    e2 = (
                        e1
                        if ((not (vty is None)) and
                            (not al_truthy(xa_air_v_type_is_p(vty, "ptr"))) and
                            ((mty is None) or al_truthy(xa_air_type_eq_p(vty, mty))))
                        else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.tc.store value type mismatches imm-type")
                    )
                    if (al_truthy(scanned_p) and ((vty is None) or (xa_air_v_type_is_p(vty, "val") is None))):
                        return xa_air_v_push_err(
                            e2,
                            fn_name,
                            blk_name,
                            src,
                            xa_cat4("Cannot store non-val type ", format_sexp(vty), " into GC-scanned TC slot ", sname)
                        )
                    else:
                        return e2
                else:
                    return xa_air_v_push_err(e0, fn_name, blk_name, src, "Malformed l.tc.store operands")

# Rejects memory orderings that are semantically illegal for a specific atomic load, store, or fence op.
def xa_air_v_atomic_ord_bad_p(opstr, ostr):
    if al_truthy(xa_air_io_ord_p(ostr)):
        return al_bool((not al_equal(opstr, "l.fence")))
    elif al_equal(opstr, "l.load.acq"):
        return (
            al_equal(ostr, "rel") or
            (
                al_equal(ostr, "release") or
                (
                    al_equal(ostr, "acqrel") or
                    (al_equal(ostr, "acq_rel") or (al_equal(ostr, "rlx") or al_equal(ostr, "relaxed")))
                )
            )
        )
    elif al_equal(opstr, "l.load.sc"):
        return (
            al_equal(ostr, "rel") or
            (
                al_equal(ostr, "release") or
                (
                    al_equal(ostr, "acqrel") or
                    (
                        al_equal(ostr, "acq_rel") or
                        (
                            al_equal(ostr, "acq") or
                            (al_equal(ostr, "acquire") or (al_equal(ostr, "rlx") or al_equal(ostr, "relaxed")))
                        )
                    )
                )
            )
        )
    elif al_equal(opstr, "l.store.rel"):
        return (
            al_equal(ostr, "acq") or
            (
                al_equal(ostr, "acquire") or
                (
                    al_equal(ostr, "acqrel") or
                    (al_equal(ostr, "acq_rel") or (al_equal(ostr, "rlx") or al_equal(ostr, "relaxed")))
                )
            )
        )
    elif al_equal(opstr, "l.store.sc"):
        return (
            al_equal(ostr, "acq") or
            (
                al_equal(ostr, "acquire") or
                (
                    al_equal(ostr, "acqrel") or
                    (
                        al_equal(ostr, "acq_rel") or
                        (
                            al_equal(ostr, "rel") or
                            (al_equal(ostr, "release") or (al_equal(ostr, "rlx") or al_equal(ostr, "relaxed")))
                        )
                    )
                )
            )
        )
    elif al_equal(opstr, "l.fence"):
        return (al_equal(ostr, "rlx") or al_equal(ostr, "relaxed"))
    else:
        return None

# Extracts the byte-offset operand from an atomic memory instruction's remaining arguments.
def xa_air_v_atomic_off_op(opstr, rem):
    n = xa_list_len(rem)
    if (al_equal(opstr, "l.load.acq") or al_equal(opstr, "l.load.sc")):
        if (n >= 2):
            return nth(1, rem)
        else:
            return None
    elif (al_equal(opstr, "l.store.rel") or
        al_equal(opstr, "l.store.sc") or
        al_equal(opstr, "l.xchg") or
        al_equal(opstr, "l.xadd")):
        if (n >= 3):
            return nth(1, rem)
        else:
            return None
    elif al_equal(opstr, "l.cas"):
        if (n >= 4):
            return nth(1, rem)
        else:
            return None
    else:
        return None

# Identifies atomic RMW and fence ops (l.cas, l.xchg, l.xadd, l.fence) requiring an explicit (ord ...) clause.
def xa_air_v_atomic_needs_ord_p(opstr):
    return (
        al_equal(opstr, "l.cas") or
        (al_equal(opstr, "l.xchg") or (al_equal(opstr, "l.xadd") or al_equal(opstr, "l.fence")))
    )

# Resolves the 3-bit runtime pointer tag for a val base from its tag or kind refinement chain.
def xa_air_v_val_tag_num(bname, valtbl, blocks):
    th = xa_air_v_chain_get_fact_loop(bname, "tag", valtbl, blocks, {}, 0)
    if (not (th is None)):
        return tail(th)
    else:
        kh = xa_air_v_chain_get_fact_loop(bname, "kind", valtbl, blocks, {}, 0)
        if (kh is None):
            return None
        else:
            ki = xa_air_kind_info(tail(kh))
            if (ki is None):
                return None
            else:
                return nth(1, ki)

# Resolves the order attribute or the legacy positional fence operand, returning an attribute pair.
def xa_air_v_explicit_ord(opstr, args, attrs):
    oa1 = xa_air_v_get_attr(attrs, "ord")
    oa2 = (xa_air_v_get_attr(attrs, "ordering") if (oa1 is None) else oa1)
    if ((oa2 is None) and
        al_equal(opstr, "l.fence") and
        pairp(args) and
        (al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) or
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-str")))):
        return cons(True, xa_air_v_op_arg1(head(args)))
    else:
        return oa2

# Returns the hardware I/O fence order for both canonical attributes and positional spelling.
def xa_air_v_io_fence_ord(args, attrs):
    oa = xa_air_v_explicit_ord("l.fence", args, attrs)
    ord = (None if (oa is None) else str(tail(oa)))
    if al_truthy(xa_air_io_ord_p(ord)):
        return ord
    else:
        return None

# Count both spellings so extra ordering clauses cannot be silently ignored.
def xa_air_v_ord_attr_count(attrs):
    return al_wrap((xa_air_v_count_tag(attrs, "ord", 0) + xa_air_v_count_tag(attrs, "ordering", 0)))

# Verifies atomic ordering clauses and natural alignment of constant offsets (accounting for tagged val pointers).
def xa_air_v_check_atomic(opstr, flags, args, attrs, valtbl, blocks, fn_name, blk_name, src, errs):
    if al_num_eq((flags & 8), 0):
        if (pairp(attrs) and (xa_air_v_ord_attr_count(attrs) > 0)):
            return xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                "Ordering attributes are only valid on atomic ops and l.fence"
            )
        else:
            return errs
    else:
        ord_cnt = xa_air_v_ord_attr_count(attrs)
        e0 = (xa_air_v_push_err(errs, fn_name, blk_name, src, ("Duplicate ord attribute on atomic op " + opstr)) if (ord_cnt > 1) else (xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            "l.fence cannot mix a positional ordering and an ordering attribute"
        ) if (al_equal(opstr, "l.fence") and pairp(args) and (ord_cnt > 0)) else errs))
        oa = xa_air_v_explicit_ord(opstr, args, attrs)
        e1 = ((
            xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                src,
                ("Atomic op " + (opstr + " requires explicit ordering (ord ...)"))
            )
            if al_truthy(xa_air_v_atomic_needs_ord_p(opstr))
            else e0
        ) if (oa is None) else (
            lambda ord:
                (xa_air_v_push_err(e0, fn_name, blk_name, src, ("Invalid atomic ordering " + format_sexp(ord))) if (xa_air_ord_valid_p(ord) is None) else (xa_air_v_push_err(
                    e0,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Illegal ordering ", str(ord), " for atomic op ", opstr)
                ) if al_truthy(xa_air_v_atomic_ord_bad_p(opstr, str(ord))) else e0))
        )(tail(oa)))
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        tb = (8 if (mty is None) else xa_air_type_bytes(mty))
        align = (tb if (tb > 0) else 8)
        rem = (tail(args) if al_truthy(has_ty) else args)
        base_op = (head(rem) if pairp(rem) else None)
        off_op = xa_air_v_atomic_off_op(opstr, rem)
        if (al_eq(xa_air_v_op_tag(base_op), sym("var")) and al_eq(xa_air_v_op_tag(off_op), sym("imm-i"))):
            bname = xa_air_v_op_arg1(base_op)
            bty = xa_air_v_val_type(bname, valtbl)
            off = xa_air_v_op_arg1(off_op)
            if al_truthy(xa_air_v_type_is_p(bty, "ptr")):
                if (not al_num_eq((off % align), 0)):
                    return xa_air_v_push_err(
                        e1,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat5("Misaligned atomic offset ", str(off), " (align ", str(align), (") on ptr in " + opstr))
                    )
                else:
                    return e1
            elif al_truthy(xa_air_v_type_is_p(bty, "val")):
                tg = xa_air_v_val_tag_num(bname, valtbl, blocks)
                if (tg is None):
                    return xa_air_v_push_err(
                        e1,
                        fn_name,
                        blk_name,
                        src,
                        ("Atomic op on val base without known tag/kind in " + opstr)
                    )
                elif (not al_num_eq(((off + tg) % align), 0)):
                    return xa_air_v_push_err(
                        e1,
                        fn_name,
                        blk_name,
                        src,
                        xa_cat5(
                            "Misaligned atomic offset ",
                            str(off),
                            " (tag ",
                            str(tg),
                            (", align " + (str(align) + (") on val in " + opstr)))
                        )
                    )
                else:
                    return e1
            else:
                return e1
        else:
            return e1

# Verifies that every operand in a list has the exact expected AIR type.
def xa_air_v_check_all_args_type(args, expected, valtbl, fn_name, blk_name, src, opstr, errs):
    if (args is None):
        return errs
    else:
        aty = xa_air_v_op_type(head(args), valtbl)
        if ((not (aty is None)) and al_truthy(xa_air_type_eq_p(aty, expected))):
            return xa_air_v_check_all_args_type(tail(args), expected, valtbl, fn_name, blk_name, src, opstr, errs)
        else:
            return xa_air_v_check_all_args_type(tail(args), expected, valtbl, fn_name, blk_name, src, opstr, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat5(opstr, " expects arg of type ", format_sexp(expected), ", got ", format_sexp(aty))
            ))

# Verifies that every operand in a list has an unboxed raw integer type (i8..i64).
def xa_air_v_check_all_args_raw_int(args, valtbl, fn_name, blk_name, src, opstr, errs):
    if (args is None):
        return errs
    else:
        aty = xa_air_v_op_type(head(args), valtbl)
        if ((not (aty is None)) and al_truthy(xa_air_v_raw_int_type_p(aty))):
            return xa_air_v_check_all_args_raw_int(tail(args), valtbl, fn_name, blk_name, src, opstr, errs)
        else:
            return xa_air_v_check_all_args_raw_int(tail(args), valtbl, fn_name, blk_name, src, opstr, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " expects raw integer arg, got ", format_sexp(aty), "")
            ))

# Verifies that every operand in a list has a raw integer or ptr type for low-level comparisons.
def xa_air_v_check_all_args_int_or_ptr(args, valtbl, fn_name, blk_name, src, opstr, errs):
    if (args is None):
        return errs
    else:
        aty = xa_air_v_op_type(head(args), valtbl)
        if ((not (aty is None)) and
            (al_truthy(xa_air_v_raw_int_type_p(aty)) or al_truthy(xa_air_v_type_is_p(aty, "ptr")))):
            return xa_air_v_check_all_args_int_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, errs)
        else:
            return xa_air_v_check_all_args_int_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " expects raw integer or ptr arg, got ", format_sexp(aty), "")
            ))

# Checks direct call argument count and types against the callee function's declared parameters.
def xa_air_v_check_call_sig_args(cargs, fparams, idx, cname, valtbl, fn_name, blk_name, src, opstr, errs):
    if ((cargs is None) and (fparams is None)):
        return errs
    elif ((cargs is None) or (fparams is None)):
        return xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat4(opstr, " to ", cname, " arity mismatch"))
    else:
        aty = xa_air_v_op_type(head(cargs), valtbl)
        pty = xa_air_v_param_type(head(fparams))
        e1 = (
            errs
            if ((not (aty is None)) and (not (pty is None)) and al_truthy(xa_air_type_eq_p(aty, pty)))
            else xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat5(
                    opstr,
                    " to ",
                    cname,
                    " arg #",
                    xa_cat3(str(idx), " type mismatch: expected ", format_sexp(pty))
                )
            )
        )
        return xa_air_v_check_call_sig_args(tail(cargs), tail(fparams), al_wrap((idx + 1)), cname, valtbl, fn_name, blk_name, src, opstr, e1)

# Checks direct call destination count and types against the callee function's declared return types.
def xa_air_v_check_call_sig_rets(dsts, frets, idx, cname, fn_name, blk_name, src, opstr, errs):
    if ((dsts is None) and (frets is None)):
        return errs
    elif ((dsts is None) or (frets is None)):
        return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4(opstr, " to ", cname, " return arity mismatch")
        )
    else:
        dty = xa_air_v_dst_type(head(dsts))
        rty = head(frets)
        e1 = (
            errs
            if ((not (dty is None)) and (not (rty is None)) and al_truthy(xa_air_type_eq_p(dty, rty)))
            else xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat5(
                    opstr,
                    " to ",
                    cname,
                    " ret #",
                    xa_cat3(str(idx), " type mismatch: expected ", format_sexp(rty))
                )
            )
        )
        return xa_air_v_check_call_sig_rets(tail(dsts), tail(frets), al_wrap((idx + 1)), cname, fn_name, blk_name, src, opstr, e1)

# Verifies that a tail-callee's return type list matches the enclosing caller's return signature.
def xa_air_v_check_type_lists_match(t1, t2, idx, cname, fn_name, blk_name, src, opstr, errs):
    if ((t1 is None) and (t2 is None)):
        return errs
    elif ((t1 is None) or (t2 is None)):
        return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            xa_cat4(opstr, " to ", cname, " return arity does not match caller")
        )
    else:
        e1 = (
            errs
            if al_truthy(xa_air_type_eq_p(head(t1), head(t2)))
            else xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat5(opstr, " to ", cname, " ret #", (str(idx) + " does not match caller return type"))
            )
        )
        return xa_air_v_check_type_lists_match(tail(t1), tail(t2), al_wrap((idx + 1)), cname, fn_name, blk_name, src, opstr, e1)

# Verifies that syscall arguments passed to l.sys are all i64 or ptr.
def xa_air_v_check_all_args_i64_or_ptr(args, valtbl, fn_name, blk_name, src, opstr, errs):
    if (args is None):
        return errs
    else:
        aty = xa_air_v_op_type(head(args), valtbl)
        if ((not (aty is None)) and
            (al_truthy(xa_air_v_type_is_p(aty, "i64")) or al_truthy(xa_air_v_type_is_p(aty, "ptr")))):
            return xa_air_v_check_all_args_i64_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, errs)
        else:
            return xa_air_v_check_all_args_i64_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " expects i64 or ptr arg, got ", format_sexp(aty), "")
            ))

# Whitelists the supported Linux x86-64 syscall names permitted in l.sys instructions.
def xa_air_v_known_sys_p(sname):
    return (
        al_equal(sname, "read") or
        (
            al_equal(sname, "write") or
            (
                al_equal(sname, "open") or
                (
                    al_equal(sname, "close") or
                    (
                        al_equal(sname, "stat") or
                        (
                            al_equal(sname, "fstat") or
                            (
                                al_equal(sname, "lstat") or
                                (
                                    al_equal(sname, "poll") or
                                    (
                                        al_equal(sname, "lseek") or
                                        (
                                            al_equal(sname, "mmap") or
                                            (
                                                al_equal(sname, "mprotect") or
                                                (
                                                    al_equal(sname, "munmap") or
                                                    (
                                                        al_equal(sname, "madvise") or
                                                        (
                                                            al_equal(sname, "mlock") or
                                                            (
                                                                al_equal(sname, "brk") or
                                                                (
                                                                    al_equal(sname, "rt_sigaction") or
                                                                    (
                                                                        al_equal(sname, "ioctl") or
                                                                        (
                                                                            al_equal(sname, "pread64") or
                                                                            (
                                                                                al_equal(sname, "pwrite64") or
                                                                                (
                                                                                    al_equal(sname, "pipe") or
                                                                                    (
                                                                                        al_equal(sname, "sched_yield") or
                                                                                        (
                                                                                            al_equal(sname, "dup") or
                                                                                            (
                                                                                                al_equal(sname, "dup2") or
                                                                                                (
                                                                                                    al_equal(sname, "nanosleep") or
                                                                                                    (
                                                                                                        al_equal(sname, "getpid") or
                                                                                                        (
                                                                                                            al_equal(sname, "socket") or
                                                                                                            (
                                                                                                                al_equal(sname, "connect") or
                                                                                                                (
                                                                                                                    al_equal(sname, "accept") or
                                                                                                                    (
                                                                                                                        al_equal(sname, "sendto") or
                                                                                                                        (
                                                                                                                            al_equal(sname, "recvfrom") or
                                                                                                                            (
                                                                                                                                al_equal(sname, "shutdown") or
                                                                                                                                (
                                                                                                                                    al_equal(sname, "bind") or
                                                                                                                                    (
                                                                                                                                        al_equal(sname, "listen") or
                                                                                                                                        (
                                                                                                                                            al_equal(sname, "setsockopt") or
                                                                                                                                            (
                                                                                                                                                al_equal(sname, "getsockopt") or
                                                                                                                                                (
                                                                                                                                                    al_equal(sname, "clone") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(sname, "fork") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(sname, "execve") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(sname, "exit") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(sname, "wait4") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(sname, "waitid") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(sname, "kill") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(sname, "setpgid") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(sname, "fcntl") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(sname, "flock") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(sname, "fsync") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(sname, "fdatasync") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(sname, "ftruncate") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(sname, "fallocate") or
                                                                                                                                                                                                        (
                                                                                                                                                                                                            al_equal(sname, "getcwd") or
                                                                                                                                                                                                            (
                                                                                                                                                                                                                al_equal(sname, "chdir") or
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    al_equal(sname, "rename") or
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        al_equal(sname, "mkdir") or
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            al_equal(sname, "rmdir") or
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                al_equal(sname, "unlink") or
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    al_equal(sname, "readlink") or
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        al_equal(sname, "chmod") or
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            al_equal(sname, "umask") or
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                al_equal(sname, "getrlimit") or
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    al_equal(sname, "getuid") or
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        al_equal(sname, "getgid") or
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            al_equal(sname, "geteuid") or
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                al_equal(sname, "getegid") or
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    al_equal(sname, "getppid") or
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        al_equal(sname, "arch_prctl") or
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            al_equal(sname, "gettid") or
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                al_equal(sname, "futex") or
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    al_equal(sname, "getdents64") or
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        al_equal(sname, "clock_gettime") or
                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                            al_equal(sname, "exit_group") or
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                al_equal(sname, "openat") or
                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                    al_equal(sname, "mkdirat") or
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        al_equal(sname, "newfstatat") or
                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                            al_equal(sname, "unlinkat") or
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                al_equal(sname, "readlinkat") or
                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                    al_equal(sname, "renameat") or
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        al_equal(sname, "fchmodat") or
                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                            al_equal(sname, "ppoll") or
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                al_equal(sname, "dup3") or
                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                    al_equal(sname, "pipe2") or
                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                        al_equal(sname, "renameat2") or
                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                            al_equal(sname, "getrandom") or
                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                al_equal(sname, "statx") or
                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                    al_equal(sname, "prctl") or
                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                        al_equal(sname, "accept4") or
                                                                                                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                                                                                                            al_equal(sname, "prlimit64") or
                                                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                                                al_equal(sname, "seccomp") or
                                                                                                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                                                                                                    al_equal(sname, "close_range") or
                                                                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                                                                        al_equal(sname, "fchmod") or
                                                                                                                                                                                                                                                                                                                                                                        (al_equal(sname, "io_uring_setup") or al_equal(sname, "io_uring_enter"))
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
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Checks whether an operand refers to static imm-data or an immutable SSA value.
def xa_air_v_op_immutable_p(op, valtbl, blocks):
    return (
        True
        if al_eq(xa_air_v_op_tag(op), sym("imm-data"))
        else (
            xa_air_v_val_immutable_p(xa_air_v_op_arg1(op), valtbl, blocks)
            if al_eq(xa_air_v_op_tag(op), sym("var"))
            else None
        )
    )

# Selects the memory typing checker for loads, stores, and barriered stores.
def xa_air_v_typing_mem_op_p(opstr) -> bool:
    return (
        al_equal(opstr, "l.load") or
        (
            al_equal(opstr, "l.load.imm") or
            (
                al_equal(opstr, "l.load.vol") or
                (
                    al_equal(opstr, "l.load.acq") or
                    (
                        al_equal(opstr, "l.load.sc") or
                        (
                            al_equal(opstr, "l.loadx") or
                            (
                                al_equal(opstr, "l.store") or
                                (
                                    al_equal(opstr, "l.store.vol") or
                                    (
                                        al_equal(opstr, "l.store.rel") or
                                        (
                                            al_equal(opstr, "l.store.sc") or
                                            (al_equal(opstr, "l.storex") or al_equal(opstr, "l.store.wb"))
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

# Memory loads, stores, and write-barrier stores.
def xa_air_v_check_inst_typing_mem(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ndsts = xa_list_len(dsts)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    if (al_equal(opstr, "l.load") or
        al_equal(opstr, "l.load.imm") or
        al_equal(opstr, "l.load.vol") or
        al_equal(opstr, "l.load.acq") or
        al_equal(opstr, "l.load.sc")):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        base_op = (head(rem) if pairp(rem) else None)
        off_op = (nth(1, rem) if (pairp(rem) and pairp(tail(rem))) else None)
        bty = xa_air_v_op_type(base_op, valtbl)
        oty = xa_air_v_op_type(off_op, valtbl)
        e1 = (
            errs
            if al_num_eq(ndsts, 1)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " requires 1 dst"))
        )
        e2 = (
            e1
            if ((mty is None) or (d0ty is None) or al_truthy(xa_air_type_eq_p(d0ty, mty)))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " dst type mismatches imm-type"))
        )
        e3 = (
            e2
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, (opstr + " base must be val or ptr"))
        )
        e4 = (
            e3
            if ((not (oty is None)) and al_truthy(xa_air_v_type_is_p(oty, "i64")))
            else xa_air_v_push_err(e3, fn_name, blk_name, src, (opstr + " offset must be i64"))
        )
        if al_equal(opstr, "l.load.imm"):
            if (al_eq(xa_air_v_op_tag(base_op), sym("var")) and
                al_truthy(xa_air_v_val_immutable_p(xa_air_v_op_arg1(base_op), valtbl, blocks))):
                return e4
            elif al_eq(xa_air_v_op_tag(base_op), sym("imm-data")):
                return e4
            else:
                return xa_air_v_push_err(e4, fn_name, blk_name, src, "l.load.imm requires immutable or constant base")
        else:
            return e4
    elif al_equal(opstr, "l.loadx"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        bty = (xa_air_v_op_type(head(rem), valtbl) if pairp(rem) else None)
        ity = (xa_air_v_op_type(nth(1, rem), valtbl) if (pairp(rem) and pairp(tail(rem))) else None)
        e1 = (
            errs
            if al_num_eq(ndsts, 1)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.loadx requires 1 dst")
        )
        e2 = (
            e1
            if ((mty is None) or (d0ty is None) or al_truthy(xa_air_type_eq_p(d0ty, mty)))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.loadx dst type mismatches imm-type")
        )
        e3 = (
            e2
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, "l.loadx base must be val or ptr")
        )
        return xa_air_v_check_idx_tail(
            rem,
            None,
            valtbl,
            fn_name,
            blk_name,
            src,
            "l.loadx",
            (
                e3
                if ((not (ity is None)) and al_truthy(xa_air_v_type_is_p(ity, "i64")))
                else xa_air_v_push_err(e3, fn_name, blk_name, src, "l.loadx index must be i64")
            )
        )
    elif (al_equal(opstr, "l.store") or
        al_equal(opstr, "l.store.vol") or
        al_equal(opstr, "l.store.rel") or
        al_equal(opstr, "l.store.sc")):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        bop = (head(rem) if pairp(rem) else None)
        bty = (xa_air_v_op_type(bop, valtbl) if pairp(rem) else None)
        oty = (xa_air_v_op_type(nth(1, rem), valtbl) if (pairp(rem) and pairp(tail(rem))) else None)
        vop = (nth(2, rem) if (pairp(rem) and pairp(tail(tail(rem)))) else None)
        vty = xa_air_v_op_type(vop, valtbl)
        e1 = (
            errs
            if al_num_eq(ndsts, 0)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " cannot have dsts"))
        )
        e2 = (
            e1
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " base must be val or ptr"))
        )
        e3 = (
            e2
            if ((not (oty is None)) and al_truthy(xa_air_v_type_is_p(oty, "i64")))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, (opstr + " offset must be i64"))
        )
        e4 = xa_air_v_check_mut_base(
            bop,
            priv_p,
            fn_name,
            blk_name,
            src,
            opstr,
            (
                e3
                if ((not (vty is None)) and ((mty is None) or al_truthy(xa_air_type_eq_p(vty, mty))))
                else xa_air_v_push_err(e3, fn_name, blk_name, src, (opstr + " stored value mismatches imm-type"))
            )
        )
        if (al_truthy(xa_air_v_type_is_p(mty, "val")) and
            (not al_truthy(xa_air_v_op_is_val_p(vop, valtbl, data_map)))):
            return xa_air_v_push_err(e4, fn_name, blk_name, src, (opstr + " val store requires tagged val operand"))
        else:
            return e4
    elif al_equal(opstr, "l.storex"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        bop = (head(rem) if pairp(rem) else None)
        bty = (xa_air_v_op_type(bop, valtbl) if pairp(rem) else None)
        ity = (xa_air_v_op_type(nth(1, rem), valtbl) if (pairp(rem) and pairp(tail(rem))) else None)
        vop = (head(reverse(rem)) if pairp(rem) else None)
        vty = xa_air_v_op_type(vop, valtbl)
        e1 = (
            errs
            if al_num_eq(ndsts, 0)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.storex cannot have dsts")
        )
        e2 = (
            e1
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.storex base must be val or ptr")
        )
        e3 = xa_air_v_check_idx_tail(
            rem,
            True,
            valtbl,
            fn_name,
            blk_name,
            src,
            "l.storex",
            (
                e2
                if ((not (ity is None)) and al_truthy(xa_air_v_type_is_p(ity, "i64")))
                else xa_air_v_push_err(e2, fn_name, blk_name, src, "l.storex index must be i64")
            )
        )
        e4 = xa_air_v_check_mut_base(
            bop,
            priv_p,
            fn_name,
            blk_name,
            src,
            "l.storex",
            (
                e3
                if ((not (vty is None)) and ((mty is None) or al_truthy(xa_air_type_eq_p(vty, mty))))
                else xa_air_v_push_err(e3, fn_name, blk_name, src, "l.storex stored value mismatches imm-type")
            )
        )
        if (al_truthy(xa_air_v_type_is_p(mty, "val")) and
            (not al_truthy(xa_air_v_op_is_val_p(vop, valtbl, data_map)))):
            return xa_air_v_push_err(e4, fn_name, blk_name, src, "l.storex val store requires tagged val operand")
        else:
            return e4
    elif al_equal(opstr, "l.store.wb"):
        mops = xa_air_v_mem_operands(args)
        mty = nth(0, mops)
        base_op = nth(1, mops)
        off_op = nth(2, mops)
        val_op = nth(3, mops)
        bty = xa_air_v_op_type(base_op, valtbl)
        oty = xa_air_v_op_type(off_op, valtbl)
        e1 = (
            errs
            if al_num_eq(ndsts, 0)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.store.wb cannot have dsts")
        )
        e2 = (
            e1
            if ((mty is None) or al_truthy(xa_air_v_type_is_p(mty, "val")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.store.wb imm-type must be val")
        )
        e3 = (
            e2
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, "l.store.wb base must be val or ptr")
        )
        e4 = (
            e3
            if ((not (oty is None)) and al_truthy(xa_air_v_type_is_p(oty, "i64")))
            else xa_air_v_push_err(e3, fn_name, blk_name, src, "l.store.wb offset must be i64")
        )
        e5 = (
            e4
            if al_truthy(xa_air_v_op_is_val_p(val_op, valtbl, data_map))
            else xa_air_v_push_err(e4, fn_name, blk_name, src, "l.store.wb value must have tagged val type")
        )
        if (al_eq(xa_air_v_op_tag(base_op), sym("imm-data")) or
            (al_eq(xa_air_v_op_tag(base_op), sym("var")) and
                al_truthy(xa_air_v_val_immutable_p(xa_air_v_op_arg1(base_op), valtbl, blocks)))):
            return xa_air_v_push_err(e5, fn_name, blk_name, src, "l.store.wb illegal on immutable or constant base")
        else:
            return e5
    else:
        return errs

# True for opcodes handled by xa-air-v-check-inst-typing-conv.
def xa_air_v_typing_conv_op_p(opstr) -> bool:
    return (
        al_equal(opstr, "l.bitcast") or
        (
            al_equal(opstr, "l.val.bits") or
            (
                al_equal(opstr, "l.fix.word") or
                (
                    al_equal(opstr, "l.alloc") or
                    (
                        al_equal(opstr, "l.alloc.fill") or
                        (
                            al_equal(opstr, "l.tag") or
                            (
                                al_equal(opstr, "l.addr") or
                                (
                                    al_equal(opstr, "l.add") or
                                    (
                                        al_equal(opstr, "l.sub") or
                                        (
                                            al_equal(opstr, "l.mul") or
                                            (
                                                al_equal(opstr, "l.and") or
                                                (
                                                    al_equal(opstr, "l.or") or
                                                    (
                                                        al_equal(opstr, "l.xor") or
                                                        (
                                                            al_equal(opstr, "l.shl") or
                                                            (
                                                                al_equal(opstr, "l.shr") or
                                                                (
                                                                    al_equal(opstr, "l.sar") or
                                                                    (
                                                                        al_equal(opstr, "l.sdiv") or
                                                                        (
                                                                            al_equal(opstr, "l.udiv") or
                                                                            (
                                                                                al_equal(opstr, "l.srem") or
                                                                                (
                                                                                    al_equal(opstr, "l.urem") or
                                                                                    (
                                                                                        al_equal(opstr, "l.mulh") or
                                                                                        (
                                                                                            al_equal(opstr, "l.umulh") or
                                                                                            (
                                                                                                al_equal(opstr, "l.not") or
                                                                                                (
                                                                                                    al_equal(opstr, "l.neg") or
                                                                                                    (
                                                                                                        al_equal(opstr, "l.popcnt") or
                                                                                                        (
                                                                                                            al_equal(opstr, "l.clz") or
                                                                                                            (
                                                                                                                al_equal(opstr, "l.ctz") or
                                                                                                                (
                                                                                                                    al_equal(opstr, "l.bswap") or
                                                                                                                    (
                                                                                                                        al_equal(opstr, "l.rotr32") or
                                                                                                                        (
                                                                                                                            al_equal(opstr, "l.zext") or
                                                                                                                            (
                                                                                                                                al_equal(opstr, "l.sext") or
                                                                                                                                (
                                                                                                                                    al_equal(opstr, "l.trunc") or
                                                                                                                                    (
                                                                                                                                        al_equal(opstr, "l.add.ovf") or
                                                                                                                                        (
                                                                                                                                            al_equal(opstr, "l.sub.ovf") or
                                                                                                                                            (al_equal(opstr, "l.mul.ovf") or (al_equal(opstr, "l.add.c") or al_equal(opstr, "l.sub.c")))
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
                            )
                        )
                    )
                )
            )
        )
    )

# Bitcasts, scalar conversions, allocations, tags, and raw-integer ALU ops.
def xa_air_v_check_inst_typing_conv(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ndsts = xa_list_len(dsts)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    if al_equal(opstr, "l.bitcast"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        src_op = ((nth(1, args) if pairp(tail(args)) else None) if al_truthy(has_ty) else head(args))
        sty = xa_air_v_op_type(src_op, valtbl)
        e1 = (
            errs
            if al_num_eq(ndsts, 1)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.bitcast requires 1 dst")
        )
        e2 = (
            e1
            if ((mty is None) or (d0ty is None) or al_truthy(xa_air_type_eq_p(d0ty, mty)))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.bitcast dst type mismatches imm-type")
        )
        bad_d = (
            True
            if (d0ty is None)
            else al_or(
                xa_air_v_type_is_p(d0ty, "val"),
                lambda: al_or(
                    xa_air_v_type_is_p(d0ty, "ptr"),
                    lambda: al_or(xa_air_v_type_is_p(d0ty, "b1"), lambda: xa_air_v_vec_type_p(d0ty))
                )
            )
        )
        bad_s = (
            True
            if (sty is None)
            else al_or(
                xa_air_v_type_is_p(sty, "val"),
                lambda: al_or(
                    xa_air_v_type_is_p(sty, "ptr"),
                    lambda: al_or(xa_air_v_type_is_p(sty, "b1"), lambda: xa_air_v_vec_type_p(sty))
                )
            )
        )
        if (al_truthy(bad_d) or
            al_truthy(bad_s) or
            (not al_num_eq(xa_air_type_bytes(d0ty), xa_air_type_bytes(sty)))):
            return xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                src,
                xa_cat4("Illegal l.bitcast between ", format_sexp(sty), " and ", format_sexp(d0ty))
            )
        else:
            return e2
    elif al_equal(opstr, "l.val.bits"):
        vty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "i64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.val.bits must produce 1 i64 dst")
        )
        if ((not (vty is None)) and al_truthy(xa_air_v_type_is_p(vty, "val"))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.val.bits arg0 must have type val")
    elif al_equal(opstr, "l.fix.word"):
        wty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "val")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.fix.word must produce 1 val dst")
        )
        if ((not (wty is None)) and al_truthy(xa_air_v_type_is_p(wty, "i64"))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.fix.word arg0 must have type i64")
    elif (al_equal(opstr, "l.alloc") or al_equal(opstr, "l.alloc.fill")):
        nty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        hty = (xa_air_v_op_type(nth(1, args), valtbl) if (pairp(args) and pairp(tail(args))) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "ptr")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 ptr dst"))
        )
        e2 = (
            e1
            if ((not (nty is None)) and al_truthy(xa_air_v_type_is_p(nty, "i64")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " size must be i64"))
        )
        e3 = (
            e2
            if ((not (hty is None)) and al_truthy(xa_air_v_type_is_p(hty, "i64")))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, (opstr + " header must be i64"))
        )
        if al_equal(opstr, "l.alloc.fill"):
            fty = (xa_air_v_op_type(nth(2, args), valtbl) if (pairp(args) and pairp(tail(tail(args)))) else None)
            if ((fty is None) or
                al_truthy(xa_air_v_vec_type_p(fty)) or
                al_truthy(xa_air_v_type_is_p(fty, "ptr"))):
                return xa_air_v_push_err(
                    e3,
                    fn_name,
                    blk_name,
                    src,
                    "l.alloc.fill fill operand must be a non-ptr scalar or val"
                )
            else:
                return e3
        else:
            return e3
    elif al_equal(opstr, "l.tag"):
        pty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        t_op = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "val")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.tag must produce 1 val dst")
        )
        e2 = (
            e1
            if ((not (pty is None)) and al_truthy(xa_air_v_type_is_p(pty, "ptr")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.tag arg0 must have type ptr")
        )
        if al_eq(xa_air_v_op_tag(t_op), sym("imm-i")):
            tg = xa_air_v_op_arg1(t_op)
            if ((tg >= 1) and (tg <= 6)):
                return e2
            else:
                return xa_air_v_push_err(
                    e2,
                    fn_name,
                    blk_name,
                    src,
                    ("l.tag immediate tag must be in 1..6, got " + str(tg))
                )
        else:
            return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.tag arg1 must be imm-i in 1..6")
    elif al_equal(opstr, "l.addr"):
        vty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "ptr")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.addr must produce 1 ptr dst")
        )
        if ((not (vty is None)) and al_truthy(xa_air_v_type_is_p(vty, "val"))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.addr arg0 must have type val")
    elif (al_equal(opstr, "l.add") or
        al_equal(opstr, "l.sub") or
        al_equal(opstr, "l.mul") or
        al_equal(opstr, "l.and") or
        al_equal(opstr, "l.or") or
        al_equal(opstr, "l.xor") or
        al_equal(opstr, "l.shl") or
        al_equal(opstr, "l.shr") or
        al_equal(opstr, "l.sar") or
        al_equal(opstr, "l.sdiv") or
        al_equal(opstr, "l.udiv") or
        al_equal(opstr, "l.srem") or
        al_equal(opstr, "l.urem") or
        al_equal(opstr, "l.mulh") or
        al_equal(opstr, "l.umulh") or
        al_equal(opstr, "l.not") or
        al_equal(opstr, "l.neg") or
        al_equal(opstr, "l.popcnt") or
        al_equal(opstr, "l.clz") or
        al_equal(opstr, "l.ctz") or
        al_equal(opstr, "l.bswap") or
        al_equal(opstr, "l.rotr32")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_raw_int_type_p(d0ty)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 raw integer dst"))
        )
        return xa_air_v_check_all_args_raw_int(args, valtbl, fn_name, blk_name, src, opstr, e1)
    elif (al_equal(opstr, "l.zext") or al_equal(opstr, "l.sext") or al_equal(opstr, "l.trunc")):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        src_op = ((nth(1, args) if pairp(tail(args)) else None) if al_truthy(has_ty) else head(args))
        sty = xa_air_v_op_type(src_op, valtbl)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_raw_int_type_p(d0ty)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 raw integer dst"))
        )
        e2 = (
            e1
            if ((mty is None) or (d0ty is None) or al_truthy(xa_air_type_eq_p(d0ty, mty)))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " dst type mismatches imm-type"))
        )
        if ((not (sty is None)) and
            (al_truthy(xa_air_v_raw_int_type_p(sty)) or
                (al_equal(opstr, "l.zext") and al_truthy(xa_air_v_type_is_p(sty, "b1"))))):
            return e2
        else:
            return xa_air_v_push_err(e2, fn_name, blk_name, src, (opstr + " invalid source type " + format_sexp(sty)))
    elif (al_equal(opstr, "l.add.ovf") or
        al_equal(opstr, "l.sub.ovf") or
        al_equal(opstr, "l.mul.ovf") or
        al_equal(opstr, "l.add.c") or
        al_equal(opstr, "l.sub.c")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 2) and
                al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(nth(0, dsts)), "i64")) and
                al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(nth(1, dsts)), "b1")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must have dsts (i64 b1)"))
        )
        return xa_air_v_check_all_args_type(args, "i64", valtbl, fn_name, blk_name, src, opstr, e1)
    else:
        return errs

# True for opcodes handled by xa-air-v-check-inst-typing-cmp.
def xa_air_v_typing_cmp_op_p(opstr) -> bool:
    return (
        al_equal(opstr, "l.eq") or
        (
            al_equal(opstr, "l.ne") or
            (
                al_equal(opstr, "l.lt") or
                (
                    al_equal(opstr, "l.le") or
                    (
                        al_equal(opstr, "l.gt") or
                        (
                            al_equal(opstr, "l.ge") or
                            (
                                al_equal(opstr, "l.ult") or
                                (
                                    al_equal(opstr, "l.ule") or
                                    (
                                        al_equal(opstr, "l.ugt") or
                                        (
                                            al_equal(opstr, "l.uge") or
                                            (
                                                al_equal(opstr, "l.fcmp") or
                                                (
                                                    al_equal(opstr, "l.select") or
                                                    (
                                                        al_equal(opstr, "l.fadd") or
                                                        (
                                                            al_equal(opstr, "l.fsub") or
                                                            (
                                                                al_equal(opstr, "l.fmul") or
                                                                (
                                                                    al_equal(opstr, "l.fdiv") or
                                                                    (
                                                                        al_equal(opstr, "l.fsqrt") or
                                                                        (
                                                                            al_equal(opstr, "l.ffloor") or
                                                                            (
                                                                                al_equal(opstr, "l.fceil") or
                                                                                (
                                                                                    al_equal(opstr, "l.ftrunc") or
                                                                                    (
                                                                                        al_equal(opstr, "l.fma") or
                                                                                        (
                                                                                            al_equal(opstr, "l.fmsub") or
                                                                                            (
                                                                                                al_equal(opstr, "l.fmin") or
                                                                                                (
                                                                                                    al_equal(opstr, "l.fmax") or
                                                                                                    (
                                                                                                        al_equal(opstr, "l.cvt.i64.f64") or
                                                                                                        (
                                                                                                            al_equal(opstr, "l.cvt.f64.i64") or
                                                                                                            (
                                                                                                                al_equal(opstr, "l.cvt.f32.f64") or
                                                                                                                (
                                                                                                                    al_equal(opstr, "l.cvt.f64.f32") or
                                                                                                                    (al_equal(opstr, "l.cas") or (al_equal(opstr, "l.xchg") or al_equal(opstr, "l.xadd")))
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
    )

# Comparisons, float arithmetic, conversions, and atomic compare-exchange ops.
def xa_air_v_check_inst_typing_cmp(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ndsts = xa_list_len(dsts)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    if (al_equal(opstr, "l.eq") or
        al_equal(opstr, "l.ne") or
        al_equal(opstr, "l.lt") or
        al_equal(opstr, "l.le") or
        al_equal(opstr, "l.gt") or
        al_equal(opstr, "l.ge") or
        al_equal(opstr, "l.ult") or
        al_equal(opstr, "l.ule") or
        al_equal(opstr, "l.ugt") or
        al_equal(opstr, "l.uge")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "b1")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 b1 dst"))
        )
        return xa_air_v_check_all_args_int_or_ptr(args, valtbl, fn_name, blk_name, src, opstr, e1)
    elif al_equal(opstr, "l.fcmp"):
        return xa_air_v_check_fcmp(args, ndsts, d0ty, valtbl, fn_name, blk_name, src, errs)
    elif al_equal(opstr, "l.select"):
        cty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        t1 = (xa_air_v_op_type(nth(1, args), valtbl) if (pairp(args) and pairp(tail(args))) else None)
        t2 = (xa_air_v_op_type(nth(2, args), valtbl) if (pairp(args) and pairp(tail(tail(args)))) else None)
        e1 = (
            errs
            if al_num_eq(ndsts, 1)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.select requires 1 dst")
        )
        e2 = (
            e1
            if ((not (cty is None)) and al_truthy(xa_air_v_type_is_p(cty, "b1")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.select cond must be b1")
        )
        if ((not (d0ty is None)) and
            (not (t1 is None)) and
            (not (t2 is None)) and
            al_truthy(xa_air_type_eq_p(d0ty, t1)) and
            al_truthy(xa_air_type_eq_p(d0ty, t2))):
            return e2
        else:
            return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.select arm types must match dst type")
    elif (al_equal(opstr, "l.fadd") or
        al_equal(opstr, "l.fsub") or
        al_equal(opstr, "l.fmul") or
        al_equal(opstr, "l.fdiv") or
        al_equal(opstr, "l.fsqrt") or
        al_equal(opstr, "l.fma") or
        al_equal(opstr, "l.fmsub")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_float_type_p(d0ty)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 float dst"))
        )
        return xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1)
    elif (al_equal(opstr, "l.fmin") or
        al_equal(opstr, "l.fmax") or
        al_equal(opstr, "l.ffloor") or
        al_equal(opstr, "l.fceil") or
        al_equal(opstr, "l.ftrunc")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "f64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 f64 dst"))
        )
        return xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1)
    elif al_equal(opstr, "l.cvt.i64.f64"):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "i64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.i64.f64 must produce i64")
        )
        return xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1)
    elif al_equal(opstr, "l.cvt.f64.i64"):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "f64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f64.i64 must produce f64")
        )
        return xa_air_v_check_all_args_type(args, "i64", valtbl, fn_name, blk_name, src, opstr, e1)
    elif al_equal(opstr, "l.cvt.f32.f64"):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "f32")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f32.f64 must produce f32")
        )
        return xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1)
    elif al_equal(opstr, "l.cvt.f64.f32"):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "f64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cvt.f64.f32 must produce f64")
        )
        return xa_air_v_check_all_args_type(args, "f32", valtbl, fn_name, blk_name, src, opstr, e1)
    elif al_equal(opstr, "l.cas"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        bty = (xa_air_v_op_type(nth(0, rem), valtbl) if pairp(rem) else None)
        oty = (xa_air_v_op_type(nth(1, rem), valtbl) if (pairp(rem) and pairp(tail(rem))) else None)
        oldty = (xa_air_v_op_type(nth(2, rem), valtbl) if (pairp(rem) and pairp(tail(tail(rem)))) else None)
        newty = (
            xa_air_v_op_type(nth(3, rem), valtbl)
            if (pairp(rem) and pairp(tail(tail(tail(rem)))))
            else None
        )
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) or al_num_eq(ndsts, 2))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.cas must have 1 or 2 dsts")
        )
        e2 = (
            e1
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.cas base must be val or ptr")
        )
        e3 = (
            e2
            if ((not (oty is None)) and al_truthy(xa_air_v_type_is_p(oty, "i64")))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, "l.cas offset must be i64")
        )
        e3b = xa_air_v_check_mut_base(
            (nth(0, rem) if pairp(rem) else None),
            priv_p,
            fn_name,
            blk_name,
            src,
            "l.cas",
            e3
        )
        if ((not (mty is None)) and
            (not (oldty is None)) and
            (not (newty is None)) and
            al_truthy(xa_air_type_eq_p(oldty, mty)) and
            al_truthy(xa_air_type_eq_p(newty, mty))):
            return e3b
        else:
            return xa_air_v_push_err(e3b, fn_name, blk_name, src, "l.cas old/new types must match imm-type")
    elif (al_equal(opstr, "l.xchg") or al_equal(opstr, "l.xadd")):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        bty = (xa_air_v_op_type(nth(0, rem), valtbl) if pairp(rem) else None)
        oty = (xa_air_v_op_type(nth(1, rem), valtbl) if (pairp(rem) and pairp(tail(rem))) else None)
        vty = (xa_air_v_op_type(nth(2, rem), valtbl) if (pairp(rem) and pairp(tail(tail(rem)))) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and ((mty is None) or al_truthy(xa_air_type_eq_p(d0ty, mty))))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " dst must match imm-type"))
        )
        e2 = (
            e1
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " base must be val or ptr"))
        )
        e3 = (
            e2
            if ((not (oty is None)) and al_truthy(xa_air_v_type_is_p(oty, "i64")))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, (opstr + " offset must be i64"))
        )
        e3b = xa_air_v_check_mut_base(
            (nth(0, rem) if pairp(rem) else None),
            priv_p,
            fn_name,
            blk_name,
            src,
            opstr,
            e3
        )
        if ((not (vty is None)) and ((mty is None) or al_truthy(xa_air_type_eq_p(vty, mty)))):
            return e3b
        else:
            return xa_air_v_push_err(e3b, fn_name, blk_name, src, (opstr + " value must match imm-type"))
    else:
        return errs

# True for opcodes handled by xa-air-v-check-inst-typing-h.
def xa_air_v_typing_h_op_p(opstr) -> bool:
    return (
        al_equal(opstr, "h.refine") or
        (
            al_equal(opstr, "h.f64.unbox") or
            (
                al_equal(opstr, "h.f64.box") or
                (
                    al_equal(opstr, "h.is") or
                    (
                        al_equal(opstr, "h.null?") or
                        (
                            al_equal(opstr, "h.fx.eq") or
                            (
                                al_equal(opstr, "h.fx.lt") or
                                (
                                    al_equal(opstr, "h.fx.le") or
                                    (
                                        al_equal(opstr, "h.fx.gt") or
                                        (
                                            al_equal(opstr, "h.fx.ge") or
                                            (
                                                al_equal(opstr, "h.num.eq") or
                                                (
                                                    al_equal(opstr, "h.lt") or
                                                    (
                                                        al_equal(opstr, "h.le") or
                                                        (
                                                            al_equal(opstr, "h.gt") or
                                                            (
                                                                al_equal(opstr, "h.ge") or
                                                                (
                                                                    al_equal(opstr, "h.eq") or
                                                                    (
                                                                        al_equal(opstr, "h.ne") or
                                                                        (
                                                                            al_equal(opstr, "h.equal") or
                                                                            (
                                                                                al_equal(opstr, "h.const") or
                                                                                (
                                                                                    al_equal(opstr, "h.check") or
                                                                                    (
                                                                                        al_equal(opstr, "h.add") or
                                                                                        (
                                                                                            al_equal(opstr, "h.sub") or
                                                                                            (
                                                                                                al_equal(opstr, "h.mul") or
                                                                                                (
                                                                                                    al_equal(opstr, "h.div") or
                                                                                                    (
                                                                                                        al_equal(opstr, "h.mod") or
                                                                                                        (
                                                                                                            al_equal(opstr, "h.fx.add") or
                                                                                                            (
                                                                                                                al_equal(opstr, "h.fx.sub") or
                                                                                                                (
                                                                                                                    al_equal(opstr, "h.fx.mul") or
                                                                                                                    (
                                                                                                                        al_equal(opstr, "h.fx.div") or
                                                                                                                        (
                                                                                                                            al_equal(opstr, "h.fx.mod") or
                                                                                                                            (
                                                                                                                                al_equal(opstr, "h.fx.and") or
                                                                                                                                (
                                                                                                                                    al_equal(opstr, "h.fx.or") or
                                                                                                                                    (
                                                                                                                                        al_equal(opstr, "h.fx.xor") or
                                                                                                                                        (
                                                                                                                                            al_equal(opstr, "h.fx.shl") or
                                                                                                                                            (
                                                                                                                                                al_equal(opstr, "h.fx.shr") or
                                                                                                                                                (
                                                                                                                                                    al_equal(opstr, "h.cons") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(opstr, "h.car") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(opstr, "h.cdr") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(opstr, "h.vec.new") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(opstr, "h.vec.len") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(opstr, "h.str.len") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(opstr, "h.str.cat") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(opstr, "h.map.get") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(opstr, "h.map.put") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(opstr, "h.map.put.reuse") or
                                                                                                                                                                                        (
                                                                                                                                                                                            al_equal(opstr, "h.rev.reuse") or
                                                                                                                                                                                            (
                                                                                                                                                                                                al_equal(opstr, "h.vec.ref") or
                                                                                                                                                                                                (
                                                                                                                                                                                                    al_equal(opstr, "h.vec.set") or
                                                                                                                                                                                                    (
                                                                                                                                                                                                        al_equal(opstr, "h.vec.set.reuse") or
                                                                                                                                                                                                        (al_equal(opstr, "h.str.byte") or al_equal(opstr, "h.arena.exit"))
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

# AIR-H value, unboxing, checked, vector, and arena-exit ops.
def xa_air_v_check_inst_typing_h(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ndsts = xa_list_len(dsts)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    if al_equal(opstr, "h.refine"):
        a0 = (nth(0, args) if pairp(args) else None)
        a1 = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
        a0ty = xa_air_v_op_type(a0, valtbl)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and (not (a0ty is None)) and al_truthy(xa_air_type_eq_p(d0ty, a0ty)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "h.refine dst type must match input type")
        )
        if (al_eq(xa_air_v_op_tag(a1), sym("imm-fact")) and
            al_truthy(xa_air_fact_dyn_p(xa_air_v_op_arg1(a1)))):
            return e1
        else:
            return xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                "h.refine fact must be dynamically checkable (unique/young/immutable/noescape forbidden)"
            )
    elif al_equal(opstr, "h.f64.unbox"):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "f64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "h.f64.unbox must produce f64")
        )
        return xa_air_v_check_all_args_type(args, "val", valtbl, fn_name, blk_name, src, opstr, e1)
    elif al_equal(opstr, "h.f64.box"):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "val")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "h.f64.box must produce val")
        )
        return xa_air_v_check_all_args_type(args, "f64", valtbl, fn_name, blk_name, src, opstr, e1)
    elif (al_equal(opstr, "h.is") or
        al_equal(opstr, "h.null?") or
        al_equal(opstr, "h.fx.eq") or
        al_equal(opstr, "h.fx.lt") or
        al_equal(opstr, "h.fx.le") or
        al_equal(opstr, "h.fx.gt") or
        al_equal(opstr, "h.fx.ge") or
        al_equal(opstr, "h.num.eq") or
        al_equal(opstr, "h.lt") or
        al_equal(opstr, "h.le") or
        al_equal(opstr, "h.gt") or
        al_equal(opstr, "h.ge") or
        al_equal(opstr, "h.eq") or
        al_equal(opstr, "h.ne") or
        al_equal(opstr, "h.equal")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "b1")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce b1"))
        )
        vargs = (
            tail(args)
            if (al_equal(opstr, "h.is") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind")))
            else args
        )
        return xa_air_v_check_all_args_type(vargs, "val", valtbl, fn_name, blk_name, src, opstr, e1)
    elif al_equal(opstr, "h.const"):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "val")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "h.const must produce 1 val dst")
        )
        a0 = (head(args) if pairp(args) else None)
        if ((priv_p is None) and al_eq(xa_air_v_op_tag(a0), sym("imm-data"))):
            dk = xa_sb_get_val(xa_air_v_op_arg1(a0), data_map)
            if (al_truthy(xa_air_v_data_kind_val_p(dk)) or al_equal(dk, "f64")):
                return e1
            else:
                return xa_air_v_push_err(e1, fn_name, blk_name, src, ("h.const cannot load non-val data kind " + str(dk)))
        else:
            return e1
    elif (al_equal(opstr, "h.check") or
        al_equal(opstr, "h.add") or
        al_equal(opstr, "h.sub") or
        al_equal(opstr, "h.mul") or
        al_equal(opstr, "h.div") or
        al_equal(opstr, "h.mod") or
        al_equal(opstr, "h.fx.add") or
        al_equal(opstr, "h.fx.sub") or
        al_equal(opstr, "h.fx.mul") or
        al_equal(opstr, "h.fx.div") or
        al_equal(opstr, "h.fx.mod") or
        al_equal(opstr, "h.fx.and") or
        al_equal(opstr, "h.fx.or") or
        al_equal(opstr, "h.fx.xor") or
        al_equal(opstr, "h.fx.shl") or
        al_equal(opstr, "h.fx.shr") or
        al_equal(opstr, "h.cons") or
        al_equal(opstr, "h.car") or
        al_equal(opstr, "h.cdr") or
        al_equal(opstr, "h.vec.new") or
        al_equal(opstr, "h.vec.len") or
        al_equal(opstr, "h.str.len") or
        al_equal(opstr, "h.str.cat") or
        al_equal(opstr, "h.map.get") or
        al_equal(opstr, "h.map.put") or
        al_equal(opstr, "h.map.put.reuse") or
        al_equal(opstr, "h.rev.reuse")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "val")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 val dst"))
        )
        vargs = (
            tail(args)
            if (al_equal(opstr, "h.check") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind")))
            else args
        )
        return xa_air_v_check_all_args_type(vargs, "val", valtbl, fn_name, blk_name, src, opstr, e1)
    elif (al_equal(opstr, "h.vec.ref") or
        al_equal(opstr, "h.vec.set") or
        al_equal(opstr, "h.vec.set.reuse") or
        al_equal(opstr, "h.str.byte")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "val")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 val dst"))
        )
        a0ty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        a1ty = (xa_air_v_op_type(nth(1, args), valtbl) if (pairp(args) and pairp(tail(args))) else None)
        e2 = (
            e1
            if ((not (a0ty is None)) and al_truthy(xa_air_v_type_is_p(a0ty, "val")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " arg0 must be val"))
        )
        e3 = (
            e2
            if ((not (a1ty is None)) and
                (al_truthy(xa_air_v_type_is_p(a1ty, "val")) or al_truthy(xa_air_v_type_is_p(a1ty, "i64"))))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, (opstr + " index must be val or i64"))
        )
        if (al_equal(opstr, "h.vec.set") or al_equal(opstr, "h.vec.set.reuse")):
            a2ty = (xa_air_v_op_type(nth(2, args), valtbl) if (pairp(args) and pairp(tail(tail(args)))) else None)
            if ((not (a2ty is None)) and al_truthy(xa_air_v_type_is_p(a2ty, "val"))):
                return e3
            else:
                return xa_air_v_push_err(e3, fn_name, blk_name, src, (opstr + " elem must be val"))
        else:
            return e3
    elif al_equal(opstr, "h.arena.exit"):
        e1 = (
            errs
            if al_num_eq(ndsts, xa_list_len(args))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "h.arena.exit dst count must equal arg count")
        )
        return xa_air_v_check_all_args_type(args, "val", valtbl, fn_name, blk_name, src, opstr, e1)
    else:
        return errs

# True for opcodes handled by xa-air-v-check-inst-typing-vec-a.
def xa_air_v_typing_vec_a_op_p(opstr) -> bool:
    return (
        al_equal(opstr, "v.load") or
        (
            al_equal(opstr, "v.store") or
            (
                al_equal(opstr, "v.add") or
                (
                    al_equal(opstr, "v.sub") or
                    (
                        al_equal(opstr, "v.mul") or
                        (
                            al_equal(opstr, "v.min") or
                            (
                                al_equal(opstr, "v.max") or
                                (
                                    al_equal(opstr, "v.fma") or
                                    (
                                        al_equal(opstr, "v.cmpeq") or
                                        (
                                            al_equal(opstr, "v.cmpgt") or
                                            (
                                                al_equal(opstr, "v.or") or
                                                (
                                                    al_equal(opstr, "v.and") or
                                                    (
                                                        al_equal(opstr, "v.xor") or
                                                        (
                                                            al_equal(opstr, "v.broadcast") or
                                                            (
                                                                al_equal(opstr, "v.pack") or
                                                                (
                                                                    al_equal(opstr, "v.packh") or
                                                                    (al_equal(opstr, "v.widen") or (al_equal(opstr, "v.div") or al_equal(opstr, "v.sqrt")))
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

# SIMD loads, stores, arithmetic, broadcast, and widen ops.
def xa_air_v_check_inst_typing_vec_a(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ndsts = xa_list_len(dsts)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    if al_equal(opstr, "v.load"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        bty = (xa_air_v_op_type(nth(0, rem), valtbl) if pairp(rem) else None)
        oty = (xa_air_v_op_type(nth(1, rem), valtbl) if (pairp(rem) and pairp(tail(rem))) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_vec_type_p(d0ty)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "v.load must produce vec dst")
        )
        e2 = (
            e1
            if ((mty is None) or (d0ty is None) or al_truthy(xa_air_type_eq_p(d0ty, mty)))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "v.load dst mismatches imm-type")
        )
        e3 = (
            e2
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, "v.load base must be val or ptr")
        )
        if ((not (oty is None)) and al_truthy(xa_air_v_type_is_p(oty, "i64"))):
            return e3
        else:
            return xa_air_v_push_err(e3, fn_name, blk_name, src, "v.load offset must be i64")
    elif al_equal(opstr, "v.store"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        bty = (xa_air_v_op_type(nth(0, rem), valtbl) if pairp(rem) else None)
        oty = (xa_air_v_op_type(nth(1, rem), valtbl) if (pairp(rem) and pairp(tail(rem))) else None)
        vty = (xa_air_v_op_type(nth(2, rem), valtbl) if (pairp(rem) and pairp(tail(tail(rem)))) else None)
        e1 = (
            errs
            if al_num_eq(ndsts, 0)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "v.store cannot have dsts")
        )
        e2 = (
            e1
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "val")) or al_truthy(xa_air_v_type_is_p(bty, "ptr"))))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "v.store base must be val or ptr")
        )
        e3 = (
            e2
            if ((not (oty is None)) and al_truthy(xa_air_v_type_is_p(oty, "i64")))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, "v.store offset must be i64")
        )
        e3b = xa_air_v_check_mut_base(
            (nth(0, rem) if pairp(rem) else None),
            priv_p,
            fn_name,
            blk_name,
            src,
            "v.store",
            e3
        )
        if (al_truthy(xa_air_v_vec_type_p(vty)) and
            ((mty is None) or al_truthy(xa_air_type_eq_p(vty, mty)))):
            return e3b
        else:
            return xa_air_v_push_err(e3b, fn_name, blk_name, src, "v.store value must be vec matching imm-type")
    elif (al_equal(opstr, "v.add") or
        al_equal(opstr, "v.sub") or
        al_equal(opstr, "v.mul") or
        al_equal(opstr, "v.min") or
        al_equal(opstr, "v.max") or
        al_equal(opstr, "v.fma") or
        al_equal(opstr, "v.cmpeq") or
        al_equal(opstr, "v.cmpgt") or
        al_equal(opstr, "v.or") or
        al_equal(opstr, "v.and") or
        al_equal(opstr, "v.xor")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_vec_type_p(d0ty)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce vec dst"))
        )
        return xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1)
    elif (al_equal(opstr, "v.div") or al_equal(opstr, "v.sqrt")):
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and
                al_truthy(xa_air_v_vec_type_p(d0ty)) and
                al_equal(str(nth(1, d0ty)), "f64") and
                (al_equal(nth(2, d0ty), 2) or al_equal(nth(2, d0ty), 4)))
            else xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                (opstr + " must produce one (vec f64 2) or (vec f64 4) dst")
            )
        )
        return xa_air_v_check_all_args_type(args, d0ty, valtbl, fn_name, blk_name, src, opstr, e1)
    elif (al_equal(opstr, "v.pack") or al_equal(opstr, "v.packh")):
        return xa_air_v_check_pack(opstr, ndsts, d0ty, args, valtbl, fn_name, blk_name, src, errs)
    elif al_equal(opstr, "v.broadcast"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        src_op = ((nth(1, args) if pairp(tail(args)) else None) if al_truthy(has_ty) else head(args))
        sty = xa_air_v_op_type(src_op, valtbl)
        ety = (nth(1, d0ty) if al_truthy(xa_air_v_vec_type_p(d0ty)) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_vec_type_p(d0ty)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "v.broadcast must produce vec dst")
        )
        if ((not (ety is None)) and
            (not (sty is None)) and
            (al_truthy(xa_air_type_eq_p(sty, ety)) or
                (al_truthy(xa_air_v_type_is_p(sty, "i64")) and
                    (al_equal(ety, "i8") or al_equal(ety, "i16") or al_equal(ety, "i32"))) or
                (al_equal(ety, "f32") and al_eq(xa_air_v_op_tag(src_op), sym("imm-f"))))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "v.broadcast arg must match vec element type")
    elif al_equal(opstr, "v.widen"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        src_op = (head(rem) if pairp(rem) else None)
        sty = xa_air_v_op_type(src_op, valtbl)
        pair_ok = (
            (
                (
                    (
                        (al_equal(nth(1, sty), "f32") and al_equal(nth(1, d0ty), "f64")) or
                        (al_equal(nth(1, sty), "i32") and al_equal(nth(1, d0ty), "i64"))
                    ) and
                    al_bool((nth(2, sty) >= nth(2, d0ty)))
                )
                if al_truthy(xa_air_v_vec_type_p(d0ty))
                else None
            )
            if al_truthy(xa_air_v_vec_type_p(sty))
            else None
        )
        e0 = (
            errs
            if (pairp(rem) and (tail(rem) is None))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "v.widen expects exactly 1 vector operand")
        )
        e1 = (
            e0
            if al_num_eq(ndsts, 1)
            else xa_air_v_push_err(e0, fn_name, blk_name, src, "v.widen must produce one vec dst")
        )
        e2 = (
            e1
            if ((mty is None) or (d0ty is None) or al_truthy(xa_air_type_eq_p(d0ty, mty)))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "v.widen dst mismatches imm-type")
        )
        if al_truthy(pair_ok):
            return e2
        else:
            return xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                src,
                "v.widen needs (vec f32 M)->(vec f64 N) or (vec i32 M)->(vec i64 N), M >= N"
            )
    else:
        return errs

# True for opcodes handled by xa-air-v-check-inst-typing-vec-b.
def xa_air_v_typing_vec_b_op_p(opstr) -> bool:
    return (
        al_equal(opstr, "v.extract") or
        (
            al_equal(opstr, "v.zeroupper") or
            (al_equal(opstr, "v.movemask") or al_equal(opstr, "v.reduce"))
        )
    )

# SIMD extract, zeroupper, movemask, and reduce ops.
def xa_air_v_check_inst_typing_vec_b(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ndsts = xa_list_len(dsts)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    if al_equal(opstr, "v.extract"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        src_op = (head(rem) if pairp(rem) else None)
        k_op = (nth(1, rem) if (pairp(rem) and pairp(tail(rem))) else None)
        sty = xa_air_v_op_type(src_op, valtbl)
        k = (
            xa_air_v_op_arg1(k_op)
            if ((not (k_op is None)) and al_eq(xa_air_v_op_tag(k_op), sym("imm-i")))
            else -1
        )
        e0 = (
            errs
            if (al_truthy(has_ty) and
                al_num_eq(ndsts, 1) and
                (not (d0ty is None)) and
                al_truthy(xa_air_type_eq_p(d0ty, mty)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "v.extract needs one dst of its imm-type")
        )
        e1 = (
            e0
            if (pairp(rem) and pairp(tail(rem)) and (tail(tail(rem)) is None) and (k >= 0))
            else xa_air_v_push_err(e0, fn_name, blk_name, src, "v.extract expects a vector and an immediate index")
        )
        if (not al_truthy(xa_air_v_vec_type_p(sty))):
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "v.extract arg must be vec")
        elif al_truthy(xa_air_v_vec_type_p(d0ty)):
            if (al_equal(nth(1, d0ty), nth(1, sty)) and
                (al_wrap((nth(2, d0ty) * al_wrap((k + 1)))) <= nth(2, sty)) and
                al_truthy(xa_air_v_extract_part_bytes_ok_p(d0ty))):
                return e1
            else:
                return xa_air_v_push_err(
                    e1,
                    fn_name,
                    blk_name,
                    src,
                    "v.extract sub-vector out of range, element mismatch, or not 4, 8 or 16 bytes"
                )
        elif ((not (d0ty is None)) and al_truthy(xa_air_type_eq_p(d0ty, nth(1, sty))) and (k < nth(2, sty))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "v.extract lane out of range or element mismatch")
    elif al_equal(opstr, "v.zeroupper"):
        if (al_num_eq(ndsts, 0) and (args is None)):
            return errs
        else:
            return xa_air_v_push_err(errs, fn_name, blk_name, src, "v.zeroupper takes no operands and no dsts")
    elif al_equal(opstr, "v.movemask"):
        has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(args)) if al_truthy(has_ty) else None)
        rem = (tail(args) if al_truthy(has_ty) else args)
        src_op = (head(rem) if pairp(rem) else None)
        sty = xa_air_v_op_type(src_op, valtbl)
        e0 = (
            errs
            if (pairp(rem) and (tail(rem) is None))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "v.movemask expects exactly 1 vector operand")
        )
        e1 = (
            e0
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "i64")))
            else xa_air_v_push_err(e0, fn_name, blk_name, src, "v.movemask must produce i64 dst")
        )
        e2 = (
            e1
            if ((mty is None) or (sty is None) or al_truthy(xa_air_type_eq_p(sty, mty)))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "v.movemask arg mismatches imm-type")
        )
        if al_truthy(xa_air_v_vec_type_p(sty)):
            return e2
        else:
            return xa_air_v_push_err(e2, fn_name, blk_name, src, "v.movemask arg must be vec")
    elif al_equal(opstr, "v.reduce"):
        has_rop = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        rop = (string_downcase(xa_air_v_op_arg1(head(args))) if al_truthy(has_rop) else "add")
        rem0 = (tail(args) if al_truthy(has_rop) else args)
        has_ty = (pairp(rem0) and al_eq(xa_air_v_op_tag(head(rem0)), sym("imm-type")))
        mty = (xa_air_v_op_arg1(head(rem0)) if al_truthy(has_ty) else None)
        rem = (tail(rem0) if al_truthy(has_ty) else rem0)
        src_op = (head(rem) if pairp(rem) else None)
        sty = xa_air_v_op_type(src_op, valtbl)
        e0 = (
            errs
            if (pairp(rem) and (tail(rem) is None))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "v.reduce expects exactly 1 vector operand")
        )
        e1 = (
            e0
            if ((mty is None) or (sty is None) or al_truthy(xa_air_type_eq_p(sty, mty)))
            else xa_air_v_push_err(e0, fn_name, blk_name, src, "v.reduce arg mismatches imm-type")
        )
        ety = (nth(1, sty) if al_truthy(xa_air_v_vec_type_p(sty)) else None)
        rop_ok = (True if (al_equal(rop, "add") or al_equal(rop, "mul") or al_equal(rop, "min") or al_equal(rop, "max")) else (al_bool((not al_truthy(xa_air_v_float_type_p(ety)))) if (al_equal(rop, "and") or al_equal(rop, "or") or al_equal(rop, "xor")) else None))
        e2 = (
            e1
            if ((ety is None) or al_truthy(rop_ok))
            else xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                xa_cat4("v.reduce invalid reduction op ", rop, " for element type ", str(ety))
            )
        )
        if (al_num_eq(ndsts, 1) and
            al_truthy(xa_air_v_vec_type_p(sty)) and
            al_truthy(xa_air_type_eq_p(d0ty, ety))):
            return e2
        else:
            return xa_air_v_push_err(e2, fn_name, blk_name, src, "v.reduce dst must match vec element type")
    else:
        return errs

# True for opcodes handled by xa-air-v-check-inst-typing-misc.
def xa_air_v_typing_misc_op_p(opstr) -> bool:
    return (
        al_equal(opstr, "l.clo.self") or
        (
            al_equal(opstr, "l.ptr.to.i64") or
            (
                al_equal(opstr, "l.i64.to.ptr") or
                (
                    al_equal(opstr, "l.ptr.add") or
                    (
                        al_equal(opstr, "l.val.from.i64") or
                        (
                            al_equal(opstr, "l.hp.get") or
                            (
                                al_equal(opstr, "l.hl.get") or
                                (
                                    al_equal(opstr, "l.fp.get") or
                                    (
                                        al_equal(opstr, "l.hp.set") or
                                        (
                                            al_equal(opstr, "l.hl.set") or
                                            (
                                                al_equal(opstr, "l.sym.addr") or
                                                (al_equal(opstr, "l.alloca") or (al_equal(opstr, "l.icache.flush") or al_equal(opstr, "l.isa")))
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

# Closure, pointer, header-pointer, symbol, alloca, and cache-flush ops.
def xa_air_v_check_inst_typing_misc(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ndsts = xa_list_len(dsts)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    if al_equal(opstr, "l.clo.self"):
        if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "val"))):
            return errs
        else:
            return xa_air_v_push_err(errs, fn_name, blk_name, src, "l.clo.self must produce 1 val dst")
    elif al_equal(opstr, "l.ptr.to.i64"):
        pty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "i64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.ptr.to.i64 must produce 1 i64 dst")
        )
        if ((not (pty is None)) and al_truthy(xa_air_v_type_is_p(pty, "ptr"))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.ptr.to.i64 arg0 must have type ptr")
    elif al_equal(opstr, "l.i64.to.ptr"):
        ity = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "ptr")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.i64.to.ptr must produce 1 ptr dst")
        )
        if ((not (ity is None)) and al_truthy(xa_air_v_type_is_p(ity, "i64"))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.i64.to.ptr arg0 must have type i64")
    elif al_equal(opstr, "l.ptr.add"):
        pty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        ity = (xa_air_v_op_type(nth(1, args), valtbl) if (pairp(args) and pairp(tail(args))) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "ptr")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.ptr.add must produce 1 ptr dst")
        )
        e2 = (
            e1
            if ((not (pty is None)) and al_truthy(xa_air_v_type_is_p(pty, "ptr")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.ptr.add arg0 must have type ptr")
        )
        if ((not (ity is None)) and al_truthy(xa_air_v_type_is_p(ity, "i64"))):
            return e2
        else:
            return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.ptr.add arg1 must have type i64")
    elif al_equal(opstr, "l.val.from.i64"):
        wty = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "val")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.val.from.i64 must produce 1 val dst")
        )
        if ((not (wty is None)) and al_truthy(xa_air_v_type_is_p(wty, "i64"))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.val.from.i64 arg0 must have type i64")
    elif (al_equal(opstr, "l.hp.get") or al_equal(opstr, "l.hl.get") or al_equal(opstr, "l.fp.get")):
        if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "i64"))):
            return errs
        else:
            return xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " must produce 1 i64 dst"))
    elif (al_equal(opstr, "l.hp.set") or al_equal(opstr, "l.hl.set")):
        ity = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        e1 = (
            errs
            if al_num_eq(ndsts, 0)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " cannot have dsts"))
        )
        if ((not (ity is None)) and al_truthy(xa_air_v_type_is_p(ity, "i64"))):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " arg0 must have type i64"))
    elif al_equal(opstr, "l.sym.addr"):
        a0 = (nth(0, args) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "i64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.sym.addr must produce 1 i64 dst")
        )
        if al_eq(xa_air_v_op_tag(a0), sym("imm-sym")):
            return e1
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.sym.addr arg0 must be (sym LABEL)")
    elif al_equal(opstr, "l.alloca"):
        a0 = (nth(0, args) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "ptr")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.alloca must produce 1 ptr dst")
        )
        if al_eq(xa_air_v_op_tag(a0), sym("imm-i")):
            n = xa_air_v_op_arg1(a0)
            if (numberp(n) and (not f64p(n)) and (n >= 1) and (n <= 65536)):
                return e1
            else:
                return xa_air_v_push_err(e1, fn_name, blk_name, src, ("l.alloca size must be in 1..65536, got " + str(n)))
        else:
            return xa_air_v_push_err(e1, fn_name, blk_name, src, "l.alloca arg0 must be (i N) in 1..65536")
    elif al_equal(opstr, "l.icache.flush"):
        t0 = (xa_air_v_op_type(nth(0, args), valtbl) if pairp(args) else None)
        t1 = (xa_air_v_op_type(nth(1, args), valtbl) if (pairp(args) and pairp(tail(args))) else None)
        e1 = (
            errs
            if al_num_eq(ndsts, 0)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.icache.flush cannot have dsts")
        )
        e2 = (
            e1
            if ((not (t0 is None)) and al_truthy(xa_air_v_type_is_p(t0, "i64")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.icache.flush arg0 must have type i64")
        )
        if ((not (t1 is None)) and al_truthy(xa_air_v_type_is_p(t1, "i64"))):
            return e2
        else:
            return xa_air_v_push_err(e2, fn_name, blk_name, src, "l.icache.flush arg1 must have type i64")
    elif al_equal(opstr, "l.isa"):
        return xa_air_v_check_isa_inst(inst, valtbl, fn_name, blk_name, errs)
    else:
        return errs

# True for opcodes handled by xa-air-v-check-inst-typing-sys.
def xa_air_v_typing_sys_op_p(opstr) -> bool:
    return (
        True
        if al_equal(opstr, "l.sys")
        else (
            True
            if al_equal(opstr, "l.memcpy")
            else (True if al_equal(opstr, "l.memset") else xa_air_v_any_call_op_p(opstr))
        )
    )

# System, memory-copy, memory-set, and call ops.
def xa_air_v_check_inst_typing_sys(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    args = xa_air_inst_args(inst)
    dsts = xa_air_inst_dsts(inst)
    src = xa_air_inst_src(inst)
    ndsts = xa_list_len(dsts)
    d0ty = (xa_air_v_dst_type(head(dsts)) if pairp(dsts) else None)
    if al_equal(opstr, "l.sys"):
        a0 = (nth(0, args) if pairp(args) else None)
        e1 = (
            errs
            if (al_num_eq(ndsts, 1) and al_truthy(xa_air_v_type_is_p(d0ty, "i64")))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.sys must produce 1 i64 dst")
        )
        e2 = (xa_air_v_push_err(e1, fn_name, blk_name, src, "l.sys arg0 must be syscall symbol") if (not al_eq(xa_air_v_op_tag(a0), sym("imm-sym"))) else (xa_air_v_push_err(
            e1,
            fn_name,
            blk_name,
            src,
            ("Unknown syscall name in l.sys: " + str(xa_air_v_op_arg1(a0)))
        ) if (not al_truthy(xa_air_v_known_sys_p(str(xa_air_v_op_arg1(a0))))) else e1))
        if pairp(args):
            return xa_air_v_check_all_args_i64_or_ptr(tail(args), valtbl, fn_name, blk_name, src, opstr, e2)
        else:
            return e2
    elif al_equal(opstr, "l.memcpy"):
        dst_op = (nth(0, args) if pairp(args) else None)
        src_op = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
        dty = xa_air_v_op_type(dst_op, valtbl)
        sty = xa_air_v_op_type(src_op, valtbl)
        nty = (xa_air_v_op_type(nth(2, args), valtbl) if (pairp(args) and pairp(tail(tail(args)))) else None)
        e1 = (
            errs
            if al_num_eq(ndsts, 0)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.memcpy cannot have dsts")
        )
        e2 = (
            e1
            if ((not (dty is None)) and al_truthy(xa_air_v_type_is_p(dty, "ptr")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.memcpy dst must be ptr")
        )
        e2b = (
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.memcpy dst cannot be immutable or constant")
            if al_truthy(xa_air_v_op_immutable_p(dst_op, valtbl, blocks))
            else e2
        )
        e3 = (
            e2b
            if ((not (sty is None)) and al_truthy(xa_air_v_type_is_p(sty, "ptr")))
            else xa_air_v_push_err(e2b, fn_name, blk_name, src, "l.memcpy src must be ptr")
        )
        if ((not (nty is None)) and al_truthy(xa_air_v_type_is_p(nty, "i64"))):
            return e3
        else:
            return xa_air_v_push_err(e3, fn_name, blk_name, src, "l.memcpy size must be i64")
    elif al_equal(opstr, "l.memset"):
        dst_op = (nth(0, args) if pairp(args) else None)
        dty = xa_air_v_op_type(dst_op, valtbl)
        bty = (xa_air_v_op_type(nth(1, args), valtbl) if (pairp(args) and pairp(tail(args))) else None)
        nty = (xa_air_v_op_type(nth(2, args), valtbl) if (pairp(args) and pairp(tail(tail(args)))) else None)
        e1 = (
            errs
            if al_num_eq(ndsts, 0)
            else xa_air_v_push_err(errs, fn_name, blk_name, src, "l.memset cannot have dsts")
        )
        e2 = (
            e1
            if ((not (dty is None)) and al_truthy(xa_air_v_type_is_p(dty, "ptr")))
            else xa_air_v_push_err(e1, fn_name, blk_name, src, "l.memset dst must be ptr")
        )
        e2b = (
            xa_air_v_push_err(e2, fn_name, blk_name, src, "l.memset dst cannot be immutable or constant")
            if al_truthy(xa_air_v_op_immutable_p(dst_op, valtbl, blocks))
            else e2
        )
        e3 = (
            e2b
            if ((not (bty is None)) and
                (al_truthy(xa_air_v_type_is_p(bty, "i64")) or al_truthy(xa_air_v_type_is_p(bty, "i8"))))
            else xa_air_v_push_err(e2b, fn_name, blk_name, src, "l.memset byte must be i64 or i8")
        )
        if ((not (nty is None)) and al_truthy(xa_air_v_type_is_p(nty, "i64"))):
            return e3
        else:
            return xa_air_v_push_err(e3, fn_name, blk_name, src, "l.memset size must be i64")
    elif al_truthy(xa_air_v_any_call_op_p(opstr)):
        if (al_equal(opstr, "call.ext") or al_equal(opstr, "call.ext.raw")):
            return xa_air_v_check_inst_types_call_ext_hook(opstr, args, dsts, valtbl, fn_name, blk_name, src, errs)
        else:
            mvc = xa_air_v_count_mv_dsts(dsts, 0, 0)
            e0 = xa_air_v_check_mv_counts(head(mvc), tail(mvc), (opstr + " result"), fn_name, blk_name, src, errs)
            xargs = ((
                tail(tail(args))
                if (al_equal(xa_air_v_callee_name(args), "rt_b_funcall") and pairp(args) and pairp(tail(args)))
                else None
            ) if al_equal(opstr, "call.rt") else (tail(args) if pairp(args) else None))
            exqw = (0 if (xargs is None) else xa_air_v_extra_qwords_ops(xargs, valtbl, 0, 0, 0))
            e1 = xa_air_v_check_extra_args(exqw, opstr, fn_name, blk_name, src, e0)
            if (al_equal(opstr, "call") or al_equal(opstr, "call.u")):
                cname = xa_air_v_callee_name(args)
                callee = (None if (cname is None) else xa_sb_get_val(cname, fn_map))
                if (callee is None):
                    return e1
                else:
                    e2 = xa_air_v_check_call_sig_args(tail(args), xa_air_fn_params(callee), 0, cname, valtbl, fn_name, blk_name, src, opstr, e1)
                    return xa_air_v_check_call_sig_rets(dsts, xa_air_fn_rets(callee), 0, cname, fn_name, blk_name, src, opstr, e2)
            else:
                return e1
    else:
        return errs

# Check that a uniform-result operation defines only values of the requested type.
def xa_air_v_uniform_dsts_p(dsts, ty):
    if (dsts is None):
        return True
    elif al_truthy(xa_air_v_type_is_p(xa_air_v_dst_type(head(dsts)), ty)):
        return xa_air_v_uniform_dsts_p(tail(dsts), ty)
    else:
        return None

# Validate operands before they cross a boxed ABI, including the kind of static-data references.
def xa_air_v_operands_typed_p(args, ty, valtbl, data_map):
    if (args is None):
        return True
    elif al_truthy((
        xa_air_v_op_is_val_p(head(args), valtbl, data_map)
        if al_equal(ty, "val")
        else xa_air_v_type_is_p(xa_air_v_op_type(head(args), valtbl), ty)
    )):
        return xa_air_v_operands_typed_p(tail(args), ty, valtbl, data_map)
    else:
        return None

# Match the 45 canonical __acr_b_* builtin closure symbols emitted by xa-acr-pass.
# local
def xa_air_v_acr_clo_target_p(name):
    return (
        (
            lambda s:
                (
                    al_equal(s, "self") or
                    (
                        al_equal(s, "spawn") or
                        (
                            al_equal(s, "send") or
                            (
                                al_equal(s, "recv") or
                                (
                                    al_equal(s, "recv_timeout") or
                                    (
                                        al_equal(s, "recv_mbox_raw") or
                                        (
                                            al_equal(s, "monitor") or
                                            (
                                                al_equal(s, "read_file") or
                                                (
                                                    al_equal(s, "write_file") or
                                                    (
                                                        al_equal(s, "append_file") or
                                                        (
                                                            al_equal(s, "bytes_write_file") or
                                                            (
                                                                al_equal(s, "fd_flock") or
                                                                (
                                                                    al_equal(s, "fd_fdatasync") or
                                                                    (
                                                                        al_equal(s, "fd_fsync_dir") or
                                                                        (
                                                                            al_equal(s, "sys_stat") or
                                                                            (
                                                                                al_equal(s, "sys_mkdir") or
                                                                                (
                                                                                    al_equal(s, "sys_rename") or
                                                                                    (
                                                                                        al_equal(s, "sys_unlink") or
                                                                                        (
                                                                                            al_equal(s, "read_line") or
                                                                                            (
                                                                                                al_equal(s, "sys_exec") or
                                                                                                (
                                                                                                    al_equal(s, "proc_spawn") or
                                                                                                    (
                                                                                                        al_equal(s, "proc_write") or
                                                                                                        (
                                                                                                            al_equal(s, "proc_read_line") or
                                                                                                            (
                                                                                                                al_equal(s, "proc_wait") or
                                                                                                                (
                                                                                                                    al_equal(s, "sys_lstat") or
                                                                                                                    (
                                                                                                                        al_equal(s, "sys_readlink") or
                                                                                                                        (
                                                                                                                            al_equal(s, "sys_getcwd") or
                                                                                                                            (
                                                                                                                                al_equal(s, "sys_readdir") or
                                                                                                                                (
                                                                                                                                    al_equal(s, "unix_listen") or
                                                                                                                                    (
                                                                                                                                        al_equal(s, "unix_connect") or
                                                                                                                                        (
                                                                                                                                            al_equal(s, "unix_accept") or
                                                                                                                                            (
                                                                                                                                                al_equal(s, "unix_read_line") or
                                                                                                                                                (
                                                                                                                                                    al_equal(s, "unix_read_line_bounded") or
                                                                                                                                                    (
                                                                                                                                                        al_equal(s, "unix_write") or
                                                                                                                                                        (
                                                                                                                                                            al_equal(s, "unix_write_bounded") or
                                                                                                                                                            (
                                                                                                                                                                al_equal(s, "unix_close") or
                                                                                                                                                                (
                                                                                                                                                                    al_equal(s, "future") or
                                                                                                                                                                    (
                                                                                                                                                                        al_equal(s, "force") or
                                                                                                                                                                        (
                                                                                                                                                                            al_equal(s, "pmap") or
                                                                                                                                                                            (
                                                                                                                                                                                al_equal(s, "pmap_vec") or
                                                                                                                                                                                (
                                                                                                                                                                                    al_equal(s, "pfold") or
                                                                                                                                                                                    (
                                                                                                                                                                                        al_equal(s, "par_run") or
                                                                                                                                                                                        (al_equal(s, "node_listen") or (al_equal(s, "node_connect") or al_equal(s, "shm_ring_call")))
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
        )(al_sub(name, 8, al_len(name)))
        if al_truthy(string_eq_at(name, 0, "__acr_b_"))
        else None
    )

# Require a known local target, or a capture-free registered builtin, ACR builtin, or XAO sibling.
def xa_air_v_boxed_clo_target_p(args, fn_map):
    name = xa_air_v_op_arg1(head(args))
    if (not stringp(name)):
        return None
    else:
        alias = string_eq_at(name, 0, "__xa_b_")
        fn = xa_air_v_clo_local(name, fn_map)
        if (fn is None):
            return (
                al_or(
                    xa_air_v_acr_clo_target_p(name),
                    lambda: (
                        True
                        if (not (xa_air_v_clo_ext(name, fn_map) is None))
                        else (
                            lambda bi:
                                (pairp(bi) and al_bool((not (nth(2, bi) is None))))
                        )(xa_builtin_info((al_sub(name, 7, al_len(name)) if al_truthy(alias) else name)))
                    )
                )
                if (tail(args) is None)
                else None
            )
        else:
            return True

# Resolve an explicit struct layout to the ABI type of its fields.
def xa_air_v_struct_field_type(op):
    if al_eq(xa_air_v_op_tag(op), sym("imm-kind")):
        k = xa_air_v_op_arg1(op)
        if al_equal(k, "raw-i64-struct"):
            return "i64"
        elif al_equal(k, "raw-f64-struct"):
            return "f64"
        elif (al_equal(k, "struct") or al_equal(k, "vec")):
            return "val"
        else:
            return None
    else:
        return None

# Match construction and field access to the tagged or raw struct layout.
def xa_air_v_struct_typing_p(op, args, dsts, valtbl, data_map):
    new_p = al_equal(op, "h.struct.new")
    kind_p = (
        al_eq(xa_air_v_op_tag(head(args)), sym("imm-kind"))
        if al_truthy(new_p)
        else al_bool(al_num_eq(xa_list_len(args), 3))
    )
    field = (xa_air_v_struct_field_type(head(args)) if al_truthy(kind_p) else "val")
    rem = (tail(args) if al_truthy(kind_p) else args)
    return (
        (
            (
                (
                    (
                        xa_air_v_operands_typed_p(rem, field, valtbl, data_map)
                        if al_truthy(new_p)
                        else (
                            (
                                (
                                    (
                                        (
                                            lambda idx:
                                                al_or(xa_air_v_type_is_p(idx, "val"), lambda: xa_air_v_type_is_p(idx, "i64"))
                                        )(xa_air_v_op_type(nth(1, rem), valtbl))
                                        if al_truthy(xa_air_v_op_is_val_p(head(rem), valtbl, data_map))
                                        else None
                                    )
                                    if (tail(tail(rem)) is None)
                                    else None
                                )
                                if pairp(tail(rem))
                                else None
                            )
                            if pairp(rem)
                            else None
                        )
                    )
                    if al_truthy(xa_air_v_uniform_dsts_p(dsts, ("val" if al_truthy(new_p) else field)))
                    else None
                )
                if (tail(dsts) is None)
                else None
            )
            if pairp(dsts)
            else None
        )
        if (not (field is None))
        else None
    )

# Match boxed closure ABI, structured control results, and machine intrinsic types.
# Generic instruction validation also checks opcode arity and operand shape.
def xa_air_v_extra_typing_p(op, args, dsts, valtbl, data_map, fn_map):
    if (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")):
        return (
            (
                xa_air_v_operands_typed_p(args, "val", valtbl, data_map)
                if al_truthy(xa_air_v_uniform_dsts_p(dsts, "val"))
                else None
            )
            if pairp(args)
            else None
        )
    elif al_equal(op, "h.clo.new"):
        return (
            (
                (
                    (
                        (
                            (
                                xa_air_v_boxed_clo_target_p(args, fn_map)
                                if al_truthy(xa_air_v_operands_typed_p(tail(args), "val", valtbl, data_map))
                                else None
                            )
                            if al_truthy(xa_air_v_uniform_dsts_p(dsts, "val"))
                            else None
                        )
                        if (tail(dsts) is None)
                        else None
                    )
                    if pairp(dsts)
                    else None
                )
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                else None
            )
            if pairp(args)
            else None
        )
    elif (al_equal(op, "h.struct.new") or al_equal(op, "h.struct.get")):
        return xa_air_v_struct_typing_p(op, args, dsts, valtbl, data_map)
    elif al_equal(op, "h.case"):
        return (
            (
                xa_air_v_uniform_dsts_p(dsts, "val")
                if al_truthy(xa_air_v_op_is_val_p(head(args), valtbl, data_map))
                else None
            )
            if pairp(args)
            else None
        )
    elif al_equal(op, "h.catch.enter"):
        return (
            al_bool((dsts is None)) and
            (
                pairp(args) and
                (al_bool((tail(args) is None)) and al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")))
            )
        )
    elif al_equal(op, "h.catch.exit"):
        return (xa_air_v_operands_typed_p(args, "val", valtbl, data_map) if (dsts is None) else None)
    elif al_equal(op, "h.fuel"):
        return (
            (True if (args is None) else xa_air_v_type_is_p(xa_air_v_op_type(head(args), valtbl), "i64"))
            if (dsts is None)
            else None
        )
    elif (al_equal(op, "h.arena.enter") or al_equal(op, "l.spin-hint")):
        return (al_bool((dsts is None)) and al_bool((args is None)))
    elif al_equal(op, "l.cycles"):
        return (
            (
                (xa_air_v_uniform_dsts_p(dsts, "i64") if (tail(dsts) is None) else None)
                if pairp(dsts)
                else None
            )
            if (args is None)
            else None
        )
    elif al_equal(op, "l.cpu.has"):
        return (
            (
                (
                    (
                        (
                            lambda ty:
                                al_or(xa_air_v_type_is_p(ty, "b1"), lambda: xa_air_v_raw_int_type_p(ty))
                        )(xa_air_v_dst_type(head(dsts)))
                        if (tail(dsts) is None)
                        else None
                    )
                    if pairp(dsts)
                    else None
                )
                if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                else None
            )
            if pairp(args)
            else None
        )
    else:
        return None

# Identify the boxed control and machine operations checked by the extra typing rules.
def xa_air_v_extra_typing_op_p(op):
    return (
        al_equal(op, "call.clo") or
        (
            al_equal(op, "h.mv.call") or
            (
                al_equal(op, "h.clo.new") or
                (
                    al_equal(op, "h.struct.new") or
                    (
                        al_equal(op, "h.struct.get") or
                        (
                            al_equal(op, "h.case") or
                            (
                                al_equal(op, "h.catch.enter") or
                                (
                                    al_equal(op, "h.catch.exit") or
                                    (
                                        al_equal(op, "h.fuel") or
                                        (
                                            al_equal(op, "h.arena.enter") or
                                            (al_equal(op, "l.spin-hint") or (al_equal(op, "l.cycles") or al_equal(op, "l.cpu.has")))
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

# Dispatch operand, result and call-signature checks, rejecting operations without a typing rule.
def xa_air_v_check_inst_typing(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs):
    opstr = str(xa_air_inst_op(inst))
    if al_equal(opstr, "l.fence"):
        if (xa_air_inst_dsts(inst) is None):
            return errs
        else:
            return xa_air_v_push_err(errs, fn_name, blk_name, xa_air_inst_src(inst), "l.fence cannot have dsts")
    elif al_truthy(xa_air_v_typing_mem_op_p(opstr)):
        return xa_air_v_check_inst_typing_mem(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    elif al_truthy(xa_air_v_typing_conv_op_p(opstr)):
        return xa_air_v_check_inst_typing_conv(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    elif al_truthy(xa_air_v_typing_cmp_op_p(opstr)):
        return xa_air_v_check_inst_typing_cmp(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    elif al_truthy(xa_air_v_typing_h_op_p(opstr)):
        return xa_air_v_check_inst_typing_h(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    elif al_truthy(xa_air_v_typing_vec_a_op_p(opstr)):
        return xa_air_v_check_inst_typing_vec_a(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    elif al_truthy(xa_air_v_typing_vec_b_op_p(opstr)):
        return xa_air_v_check_inst_typing_vec_b(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    elif al_truthy(xa_air_v_typing_misc_op_p(opstr)):
        return xa_air_v_check_inst_typing_misc(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    elif al_truthy(xa_air_v_typing_w13_op_p(opstr)):
        return xa_air_v_check_inst_typing_w13(inst, valtbl, fn_name, blk_name, errs)
    elif (al_equal(opstr, "l.tc.load") or al_equal(opstr, "l.tc.store")):
        return xa_air_v_check_tc_op(opstr, xa_air_inst_args(inst), xa_air_inst_dsts(inst), valtbl, priv_p, fn_name, blk_name, xa_air_inst_src(inst), errs)
    elif al_truthy(xa_air_v_extra_typing_op_p(opstr)):
        if al_truthy(xa_air_v_extra_typing_p(opstr, xa_air_inst_args(inst), xa_air_inst_dsts(inst), valtbl, data_map, fn_map)):
            if al_truthy(xa_air_v_any_call_op_p(opstr)):
                return xa_air_v_check_inst_typing_sys(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
            else:
                return errs
        else:
            return xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                xa_air_inst_src(inst),
                ("Invalid operands or destinations for " + opstr)
            )
    elif al_truthy(xa_air_v_typing_sys_op_p(opstr)):
        return xa_air_v_check_inst_typing_sys(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, errs)
    else:
        return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            xa_air_inst_src(inst),
            ("No typing rule for AIR opcode " + opstr)
        )

# Validate that every argument of call.ext/call.ext.raw is a raw machine scalar (never val), and variadic tail args are promoted (i64/ptr/f64).
def xa_air_v_check_ext_args(cargs, idx, nfixed, valtbl, fn_name, blk_name, src, opstr, errs):
    if (cargs is None):
        return errs
    else:
        a = head(cargs)
        aty = xa_air_v_op_type(a, valtbl)
        raw_ok = (
            al_or(
                xa_air_v_type_is_p(aty, "i64"),
                lambda: al_or(
                    xa_air_v_type_is_p(aty, "ptr"),
                    lambda: al_or(xa_air_v_type_is_p(aty, "f64"), lambda: xa_air_v_type_is_p(aty, "f32"))
                )
            )
            if (not (aty is None))
            else None
        )
        e1 = (
            errs
            if al_truthy(raw_ok)
            else xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                (opstr + " arg must be raw i64/ptr/f64/f32 (never val)")
            )
        )
        e2 = (
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                (opstr + " variadic arg must be promoted (i64/ptr/f64, not f32)")
            )
            if ((nfixed > 0) and
                (idx >= nfixed) and
                (not (aty is None)) and
                al_truthy(xa_air_v_type_is_p(aty, "f32")))
            else e1
        )
        return xa_air_v_check_ext_args(tail(cargs), al_wrap((idx + 1)), nfixed, valtbl, fn_name, blk_name, src, opstr, e2)

# Validate call.ext / call.ext.raw metadata (sym name, non-negative i nfixed), raw args, and optional single raw return.
def xa_air_v_check_ext_call(args, dsts, valtbl, fn_name, blk_name, src, opstr, errs):
    a0 = (head(args) if pairp(args) else None)
    a1 = (nth(1, args) if (pairp(args) and pairp(tail(args))) else None)
    e0 = (
        errs
        if ((not (a0 is None)) and al_eq(xa_air_v_op_tag(a0), sym("imm-sym")))
        else xa_air_v_push_err(errs, fn_name, blk_name, src, (opstr + " arg0 must be (sym C_NAME)"))
    )
    nf_ok = (
        al_bool((not (a1 is None))) and
        (
            al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
            (numberp(xa_air_v_op_arg1(a1)) and al_bool((xa_air_v_op_arg1(a1) >= 0)))
        )
    )
    nfixed = (xa_air_v_op_arg1(a1) if al_truthy(nf_ok) else 0)
    e1 = (
        e0
        if al_truthy(nf_ok)
        else xa_air_v_push_err(e0, fn_name, blk_name, src, (opstr + " arg1 must be non-negative (i nfixed)"))
    )
    e2 = (xa_air_v_push_err(e1, fn_name, blk_name, src, (opstr + " supports at most 1 return value")) if (pairp(dsts) and pairp(tail(dsts))) else ((
        lambda rty:
            (
                e1
                if (al_truthy(xa_air_v_type_is_p(rty, "i64")) or
                    al_truthy(xa_air_v_type_is_p(rty, "ptr")) or
                    al_truthy(xa_air_v_type_is_p(rty, "f64")) or
                    al_truthy(xa_air_v_type_is_p(rty, "f32")))
                else xa_air_v_push_err(
                    e1,
                    fn_name,
                    blk_name,
                    src,
                    (opstr + " return must be raw i64/ptr/f64/f32 (never val)")
                )
            )
    )(xa_air_v_dst_type(head(dsts))) if pairp(dsts) else e1))
    cargs = (tail(tail(args)) if (pairp(args) and pairp(tail(args))) else None)
    return xa_air_v_check_ext_args(cargs, 0, nfixed, valtbl, fn_name, blk_name, src, opstr, e2)

# Verifies instruction operand/result types across arithmetic, memory, control, and call operations.
def xa_air_v_check_inst_types_call_ext_hook(opstr, args, dsts, valtbl, fn_name, blk_name, src, errs):
    if (al_equal(opstr, "call.ext") or al_equal(opstr, "call.ext.raw")):
        return xa_air_v_check_ext_call(args, dsts, valtbl, fn_name, blk_name, src, opstr, errs)
    else:
        return errs

# Computes a feature bitmask (ptr, young, unique) over a parameter list to gate optional verifier passes.
def xa_air_v_params_feat_mask(params, valtbl, mask):
    if (params is None):
        return mask
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = xa_air_v_param_type(p)
        facts = xa_air_v_param_facts(p)
        vty = xa_air_v_val_type(nm, valtbl)
        vfacts = xa_air_v_val_facts(nm, valtbl)
        b2 = (
            2
            if (al_truthy(xa_air_v_type_is_p(ty, "ptr")) or al_truthy(xa_air_v_type_is_p(vty, "ptr")))
            else 0
        )
        b4 = (
            4
            if (al_truthy(xa_air_v_has_fact_p(facts, "young")) or
                al_truthy(xa_air_v_has_fact_p(vfacts, "young")))
            else 0
        )
        b16 = (
            16
            if (al_truthy(xa_air_v_has_fact_p(facts, "unique")) or
                al_truthy(xa_air_v_has_fact_p(vfacts, "unique")))
            else 0
        )
        return xa_air_v_params_feat_mask(tail(params), valtbl, (mask | ((b2 | b4) | b16)))

# Validates block parameters for SSA uniqueness, valid types/facts, valtbl consistency, and entry unique bans.
def xa_air_v_reg_check_blk_params(params, b, valtbl, seen_defs, fmask, fn_name, blk_name, errs):
    if (params is None):
        return [seen_defs, errs, fmask]
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = xa_air_v_param_type(p)
        facts = xa_air_v_param_facts(p)
        e0 = (
            errs
            if (not al_truthy(xa_sb_has_p(nm, seen_defs)))
            else xa_air_v_push_err(errs, fn_name, blk_name, None, ("Duplicate SSA definition of " + str(nm)))
        )
        ns = (
            xa_sb_put(nm, [ty, b, -1], seen_defs)
            if (not al_truthy(xa_sb_has_p(nm, seen_defs)))
            else seen_defs
        )
        e1 = (
            e0
            if al_truthy(xa_air_type_valid_p(ty))
            else xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                None,
                xa_cat4("Invalid block param type on ", str(nm), ": ", format_sexp(ty))
            )
        )
        e2 = xa_air_v_check_facts_list(facts, fn_name, blk_name, None, ("block param " + str(nm)), e1)
        ve = xa_air_v_val_entry(nm, valtbl)
        e2u = (
            xa_air_v_push_err(
                e2,
                fn_name,
                blk_name,
                None,
                ("Entry block param " + (str(nm) + " cannot carry imported unique fact"))
            )
            if (al_num_eq(b, 0) and
                (al_truthy(xa_air_v_has_fact_p(facts, "unique")) or
                    ((not (ve is None)) and al_truthy(xa_air_v_has_fact_p(nth(2, ve), "unique")))))
            else e2
        )
        e3 = (xa_air_v_push_err(e2u, fn_name, blk_name, None, ("Block param missing from valtbl: " + str(nm))) if (ve is None) else (e2u if (((not al_truthy(xa_air_type_valid_p(ty))) or
                (not al_truthy(xa_air_type_valid_p(nth(1, ve)))) or
                al_truthy(xa_air_type_eq_p(ty, nth(1, ve)))) and
            al_num_eq(nth(3, ve), b) and
            ((nth(4, ve) < 0) or al_equal(str(nth(5, ve)), "param"))) else xa_air_v_push_err(
            e2u,
            fn_name,
            blk_name,
            None,
            ("valtbl metadata mismatch for block param " + str(nm))
        )))
        b2 = (
            2
            if (al_truthy(xa_air_v_type_is_p(ty, "ptr")) or
                ((not (ve is None)) and al_truthy(xa_air_v_type_is_p(nth(1, ve), "ptr"))))
            else 0
        )
        b4 = (
            4
            if (al_truthy(xa_air_v_has_fact_p(facts, "young")) or
                ((not (ve is None)) and al_truthy(xa_air_v_has_fact_p(nth(2, ve), "young"))))
            else 0
        )
        b16 = (
            16
            if (al_truthy(xa_air_v_has_fact_p(facts, "unique")) or
                ((not (ve is None)) and al_truthy(xa_air_v_has_fact_p(nth(2, ve), "unique"))))
            else 0
        )
        nmask = (fmask | ((b2 | b4) | b16))
        return xa_air_v_reg_check_blk_params(tail(params), b, valtbl, ns, nmask, fn_name, blk_name, e3)

# Validates instruction destinations for SSA uniqueness, valid types, valtbl consistency, and feature flags.
def xa_air_v_reg_check_dsts(dsts, b, i, valtbl, seen_defs, fmask, fn_name, blk_name, src, errs):
    if (dsts is None):
        return [seen_defs, errs, fmask]
    else:
        d = head(dsts)
        nm = xa_air_v_dst_name(d)
        ty = xa_air_v_dst_type(d)
        e0 = (
            errs
            if (not al_truthy(xa_sb_has_p(nm, seen_defs)))
            else xa_air_v_push_err(errs, fn_name, blk_name, src, ("Duplicate SSA definition of " + str(nm)))
        )
        ns = (
            xa_sb_put(nm, [ty, b, i], seen_defs)
            if (not al_truthy(xa_sb_has_p(nm, seen_defs)))
            else seen_defs
        )
        e1 = (
            e0
            if al_truthy(xa_air_type_valid_p(ty))
            else xa_air_v_push_err(
                e0,
                fn_name,
                blk_name,
                src,
                xa_cat4("Invalid dst type on ", str(nm), ": ", format_sexp(ty))
            )
        )
        ve = xa_air_v_val_entry(nm, valtbl)
        e2 = (xa_air_v_push_err(e1, fn_name, blk_name, src, ("Dst variable missing from valtbl: " + str(nm))) if (ve is None) else (e1 if (((not al_truthy(xa_air_type_valid_p(ty))) or
                (not al_truthy(xa_air_type_valid_p(nth(1, ve)))) or
                al_truthy(xa_air_type_eq_p(ty, nth(1, ve)))) and
            al_num_eq(nth(3, ve), b) and
            al_num_eq(nth(4, ve), i)) else xa_air_v_push_err(e1, fn_name, blk_name, src, ("valtbl metadata mismatch for dst " + str(nm)))))
        b2 = (
            2
            if (al_truthy(xa_air_v_type_is_p(ty, "ptr")) or
                ((not (ve is None)) and al_truthy(xa_air_v_type_is_p(nth(1, ve), "ptr"))))
            else 0
        )
        b4 = (4 if ((not (ve is None)) and al_truthy(xa_air_v_has_fact_p(nth(2, ve), "young"))) else 0)
        b16 = (16 if ((not (ve is None)) and al_truthy(xa_air_v_has_fact_p(nth(2, ve), "unique"))) else 0)
        nmask = (fmask | ((b2 | b4) | b16))
        return xa_air_v_reg_check_dsts(tail(dsts), b, i, valtbl, ns, nmask, fn_name, blk_name, src, e2)

# Rejects unique facts attached to destinations of h.const, h.refine, or imm-data operations.
def xa_air_v_check_unique_const_dsts(dsts, valtbl, fn_name, blk_name, src, errs):
    if (dsts is None):
        return errs
    else:
        nm = xa_air_v_dst_name(head(dsts))
        facts = xa_air_v_val_facts(nm, valtbl)
        if al_truthy(xa_air_v_has_fact_p(facts, "unique")):
            return xa_air_v_check_unique_const_dsts(tail(dsts), valtbl, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                ("Illegal unique fact on constant/refined value " + str(nm))
            ))
        else:
            return xa_air_v_check_unique_const_dsts(tail(dsts), valtbl, fn_name, blk_name, src, errs)

# Rejects unique facts attached to destinations of non-allocating instructions.
def xa_air_v_check_unique_nonalloc_dsts(dsts, opstr, valtbl, fn_name, blk_name, src, errs):
    if (dsts is None):
        return errs
    else:
        nm = xa_air_v_dst_name(head(dsts))
        facts = xa_air_v_val_facts(nm, valtbl)
        if al_truthy(xa_air_v_has_fact_p(facts, "unique")):
            return xa_air_v_check_unique_nonalloc_dsts(tail(dsts), opstr, valtbl, fn_name, blk_name, src, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Illegal unique fact on non-allocating op ", opstr, " value ", str(nm))
            ))
        else:
            return xa_air_v_check_unique_nonalloc_dsts(tail(dsts), opstr, valtbl, fn_name, blk_name, src, errs)

# Walks a block's instructions checking op validity, arity, prefix pinning, unique, TC, offsets, atomics, and typing.
def xa_air_v_check_insts_struct(insts, i, n, b, seen_non_refine, blocks, blkidx, valtbl, data_map, fn_map, seen_defs, fmask, fn_name, blk_name, priv_p, errs):
    if (i >= n):
        return [seen_defs, errs, fmask]
    else:
        inst = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(inst)
        opstr = str(op)
        args = xa_air_inst_args(inst)
        dsts = xa_air_inst_dsts(inst)
        facts = xa_air_inst_facts(inst)
        attrs = xa_air_inst_attrs(inst)
        src = xa_air_inst_src(inst)
        info = xa_air_op_info(op)
        nargs = xa_list_len(args)
        e1 = (
            xa_air_v_push_err(errs, fn_name, blk_name, src, ("Unknown instruction op " + opstr))
            if (info is None)
            else (
                lambda catstr:
                    (
                        lambda min_a:
                            (
                                lambda max_a:
                                    (
                                        lambda ea:
                                            (
                                                lambda eb:
                                                    eb
                                            )((
                                                    ea
                                                    if ((nargs >= min_a) and ((max_a is None) or (max_a < 0) or (nargs <= max_a)))
                                                    else xa_air_v_push_err(
                                                        ea,
                                                        fn_name,
                                                        blk_name,
                                                        src,
                                                        xa_cat5(
                                                            "Arg count mismatch for ",
                                                            opstr,
                                                            ": got ",
                                                            str(nargs),
                                                            xa_cat5(", expected [", str(min_a), "..", str(max_a), "]")
                                                        )
                                                    )
                                                ))
                                    )((
                                            errs
                                            if al_equal(catstr, "op")
                                            else xa_air_v_push_err(
                                                errs,
                                                fn_name,
                                                blk_name,
                                                src,
                                                xa_cat4("Expected op category \"op\" for ", opstr, ", got ", catstr)
                                            )
                                        ))
                            )(nth(3, info))
                    )(nth(2, info))
            )(str(nth(1, info)))
        )
        flags = xa_air_v_op_flags(info)
        is_refine = (al_equal(opstr, "h.refine") or al_bool((not al_num_eq((flags & 4), 0))))
        e2 = (
            xa_air_v_push_err(
                e1,
                fn_name,
                blk_name,
                src,
                ("Pinned op " + opstr + " must appear only in the leading prefix of block")
            )
            if (al_truthy(is_refine) and al_truthy(seen_non_refine))
            else e1
        )
        next_non_refine = (seen_non_refine if al_truthy(is_refine) else True)
        dres = xa_air_v_reg_check_dsts(dsts, b, i, valtbl, seen_defs, fmask, fn_name, blk_name, src, e2)
        ns = nth(0, dres)
        e3 = nth(1, dres)
        fmask1 = nth(2, dres)
        is_catch_ent = (al_bool((not al_num_eq((flags & 128), 0))) or al_equal(opstr, "h.catch.enter"))
        b32 = (32 if al_truthy(is_catch_ent) else 0)
        b64 = (64 if ((not al_num_eq((flags & 256), 0)) or al_equal(opstr, "h.catch.exit")) else 0)
        b1 = (
            1
            if ((not al_num_eq((flags & 96), 0)) or
                al_equal(opstr, "h.arena.enter") or
                al_equal(opstr, "h.arena.exit"))
            else 0
        )
        is_ptr_op = (
            al_equal(opstr, "l.alloc") or
            (al_equal(opstr, "l.alloc.fill") or (al_equal(opstr, "l.addr") or al_equal(opstr, "l.tag")))
        )
        b2 = (2 if al_truthy(is_ptr_op) else 0)
        b4 = (
            4
            if (al_truthy(is_ptr_op) or
                al_truthy(xa_air_v_wb_op_p(opstr)) or
                al_truthy(xa_air_v_has_fact_p(facts, "young")) or
                (al_equal(opstr, "h.refine") and al_truthy(xa_air_v_args_have_young_fact_p(args))))
            else 0
        )
        b8 = (8 if al_truthy(xa_air_v_consuming_op_p(opstr, flags, attrs)) else 0)
        unique_fact_p = xa_air_v_has_fact_p(facts, "unique")
        b16 = (16 if al_truthy(unique_fact_p) else 0)
        nmask = (fmask1 | ((b1 | b2) | ((b4 | b8) | (b16 | (b32 | b64)))))
        e4a = (
            e3
            if (facts is None)
            else xa_air_v_check_facts_list(facts, fn_name, blk_name, src, ("inst " + opstr), e3)
        )
        e4 = (
            e4a
            if (xa_air_v_get_attr(attrs, "ret-guard") is None)
            else xa_air_v_push_err(
                e4a,
                fn_name,
                blk_name,
                src,
                ("ret-guard attribute is only valid on tailcall terminators, not " + opstr)
            )
        )
        e5 = xa_air_v_check_op_list(args, blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, is_catch_ent, e4)
        e6 = ((
            lambda ea:
                (
                    xa_air_v_push_err(ea, fn_name, blk_name, src, ("Illegal unique fact on " + opstr))
                    if al_truthy(unique_fact_p)
                    else ea
                )
        )(xa_air_v_check_unique_const_dsts(dsts, valtbl, fn_name, blk_name, src, e5)) if (al_equal(opstr, "h.const") or
            al_equal(opstr, "h.refine") or
            (al_truthy(xa_air_v_has_imm_data_arg_p(args)) and
                (al_equal(opstr, "l.addr") or al_equal(opstr, "l.tag") or al_equal(opstr, "l.copy")))) else ((
            lambda ea:
                (
                    xa_air_v_push_err(ea, fn_name, blk_name, src, ("Illegal unique fact on non-allocating op " + opstr))
                    if al_truthy(unique_fact_p)
                    else ea
                )
        )(xa_air_v_check_unique_nonalloc_dsts(dsts, opstr, valtbl, fn_name, blk_name, src, e5)) if (not al_truthy(xa_air_v_unique_alloc_inst_p(opstr, args, attrs))) else e5))
        __th_1 = (
            (
                e6
                if (al_num_eq(nargs, 1) and al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")))
                else xa_air_v_push_err(
                    e6,
                    fn_name,
                    blk_name,
                    src,
                    "h.catch.enter requires exactly 1 (blk HANDLER) argument"
                )
            )
            if al_truthy(is_catch_ent)
            else e6
        )
        __th_2 = xa_air_v_check_ptr_mem(opstr, args, dsts, valtbl, priv_p, fn_name, blk_name, src, __th_1)
        __th_3 = xa_air_v_check_const_offset(opstr, args, valtbl, blocks, fn_name, blk_name, src, __th_2)
        __th_4 = xa_air_v_check_atomic(opstr, flags, args, attrs, valtbl, blocks, fn_name, blk_name, src, __th_3)
        __th_5 = xa_air_v_check_inst_typing(inst, valtbl, blocks, data_map, fn_map, priv_p, fn_name, blk_name, __th_4)
        return xa_air_v_check_insts_struct(insts, al_wrap((i + 1)), n, b, next_non_refine, blocks, blkidx, valtbl, data_map, fn_map, ns, nmask, fn_name, blk_name, priv_p, __th_5)

# Returns true when every element of a return/parameter type list is tagged `val`.
def xa_air_v_all_val_types_p(ts):
    if (ts is None):
        return True
    elif al_truthy(xa_air_v_type_is_p(head(ts), "val")):
        return xa_air_v_all_val_types_p(tail(ts))
    else:
        return None

# Validates a tailcall `(attr ret-guard <kind>)` descriptor against the supported runtime guard codes.
def xa_air_v_ret_guard_kind_valid_p(k):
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

# Verifies that a `tailcall.rt` target with `(attr ret-guard ...)` returns tagged `val` results.
def xa_air_v_rt_returns_val_p(cname, fn_map):
    callee = (None if (cname is None) else xa_sb_get_val(cname, fn_map))
    if (not (callee is None)):
        return xa_air_v_all_val_types_p(xa_air_fn_rets(callee))
    elif (not stringp(cname)):
        return None
    elif (al_equal(cname, "rt_call_clo") or al_equal(cname, "rt_call_clo_vec")):
        return True
    elif ((al_len(cname) >= 5) and al_equal(al_sub(cname, 0, 5), "rt_b_")):
        return True
    else:
        return None

# Checks a tail call's `(attr ret-guard K)`: `rt_tail_guard` checks and returns one tagged value, so K must be a known
# guard kind and the caller must return exactly one `val` (not var-results).
def xa_air_v_check_tailcall_rg(rk, opstr, fn_map, fn_rets, fn_name, blk_name, src, errs):
    cur_fn = xa_sb_get_val(fn_name, fn_map)
    vr_p = (None if (cur_fn is None) else xa_air_v_has_attr_p(xa_air_fn_attrs(cur_fn), "var-results"))
    if (not al_truthy(xa_air_v_ret_guard_kind_valid_p(rk))):
        return xa_air_v_push_err(errs, fn_name, blk_name, src, ("Invalid ret-guard kind on " + opstr))
    elif (al_truthy(vr_p) or
        (not (pairp(fn_rets) and
            (tail(fn_rets) is None) and
            al_truthy(xa_air_v_type_is_p(head(fn_rets), "val"))))):
        return xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            (opstr + " ret-guard requires single val return signature")
        )
    else:
        return errs

# Checks that the results `cre-ts` of an unguarded tail callee `cname` (a module function) are results the caller can
# hand back unchanged: identical types, or no more `val`s than an all-`val` caller returns.
def xa_air_v_check_tailcall_rets(cname, cre_ts, fn_rets, fn_name, blk_name, src, opstr, errs):
    if (al_truthy(xa_air_v_all_val_types_p(cre_ts)) and
        al_truthy(xa_air_v_all_val_types_p(fn_rets)) and
        (xa_list_len(cre_ts) <= xa_list_len(fn_rets))):
        return errs
    else:
        return xa_air_v_check_type_lists_match(cre_ts, fn_rets, 0, cname, fn_name, blk_name, src, opstr, errs)

# Checks a direct `tailcall`/`tailcall.u` to module function `callee`: its parameter types, and results the caller can
# hand back unchanged (xa-air-v-check-tailcall-rets; all `val` behind a `ret-guard`).
def xa_air_v_check_tailcall_direct(cname, callee, args, rg_a, valtbl, fn_rets, fn_name, blk_name, src, opstr, errs):
    eb = xa_air_v_check_call_sig_args(tail(args), xa_air_fn_params(callee), 0, cname, valtbl, fn_name, blk_name, src, opstr, errs)
    cre_ts = xa_air_fn_rets(callee)
    if (not (rg_a is None)):
        if al_truthy(xa_air_v_all_val_types_p(cre_ts)):
            return eb
        else:
            return xa_air_v_push_err(
                eb,
                fn_name,
                blk_name,
                src,
                xa_cat4(opstr, " to ", cname, " ret-guard callee must return val results")
            )
    else:
        return xa_air_v_check_tailcall_rets(cname, cre_ts, fn_rets, fn_name, blk_name, src, opstr, eb)

# True when the `tailcall.rt` target `cname` outside the module is a runtime routine returning tagged values: a closure
# dispatcher or an `rt_b_*` builtin other than `rt_b_error`, which never returns.
def xa_air_v_rt_tagged_val_name_p(cname):
    return (
        stringp(cname) and
        (
            al_bool((not al_equal(cname, "rt_b_error"))) and
            (
                al_equal(cname, "rt_call_clo") or
                (
                    al_equal(cname, "rt_call_clo_vec") or
                    (al_bool((al_len(cname) >= 5)) and al_equal(al_sub(cname, 0, 5), "rt_b_"))
                )
            )
        )
    )

# Error text for a closure or tagged-`val` runtime tail call from a caller whose results are not one or more `val`s.
def xa_air_v_tailcall_val_ret_msg(head_2, fn_rets):
    return (head_2 + (
        " requires an all-val caller return signature (the caller returns no values)"
        if (fn_rets is None)
        else " requires an all-val caller return signature"
    ))

# Verifies a tail-call terminator: its TC extra arguments, its `ret-guard`, a direct or module-defined `tailcall.rt`
# callee's signature, and the caller's results for a closure or tagged-`val` runtime target: the caller hands them back
# unchanged, so its results must be one or more `val`s (not an unboxed `f64`, not none).
def xa_air_v_check_tailcall_term(term, opstr, args, valtbl, fn_map, fn_rets, fn_name, blk_name, src, errs):
    xargs = ((
        tail(tail(args))
        if (al_equal(xa_air_v_callee_name(args), "rt_b_funcall") and pairp(args) and pairp(tail(args)))
        else None
    ) if al_equal(opstr, "tailcall.rt") else (tail(args) if pairp(args) else None))
    exqw = (0 if (xargs is None) else xa_air_v_extra_qwords_ops(xargs, valtbl, 0, 0, 0))
    ea0 = xa_air_v_check_extra_args(exqw, opstr, fn_name, blk_name, src, errs)
    rg_a = xa_air_v_get_attr(xa_air_term_attrs(term), "ret-guard")
    ea = (
        ea0
        if (rg_a is None)
        else xa_air_v_check_tailcall_rg(tail(rg_a), opstr, fn_map, fn_rets, fn_name, blk_name, src, ea0)
    )
    cname = xa_air_v_callee_name(args)
    callee = (None if (cname is None) else xa_sb_get_val(cname, fn_map))
    if (al_equal(opstr, "tailcall") or al_equal(opstr, "tailcall.u")):
        if (callee is None):
            return ea
        else:
            return xa_air_v_check_tailcall_direct(cname, callee, args, rg_a, valtbl, fn_rets, fn_name, blk_name, src, opstr, ea)
    elif (al_equal(opstr, "tailcall.rt") and (not (rg_a is None))):
        if al_truthy(xa_air_v_rt_returns_val_p(cname, fn_map)):
            return ea
        else:
            return xa_air_v_push_err(
                ea,
                fn_name,
                blk_name,
                src,
                ("tailcall.rt ret-guard target must return tagged val: " + str(cname))
            )
    elif (al_equal(opstr, "tailcall.rt") and (not (callee is None))):
        return xa_air_v_check_tailcall_rets(cname, xa_air_fn_rets(callee), fn_rets, fn_name, blk_name, src, opstr, ea)
    elif ((not (rg_a is None)) or (pairp(fn_rets) and al_truthy(xa_air_v_all_val_types_p(fn_rets)))):
        return ea
    elif al_equal(opstr, "tailcall.clo"):
        return xa_air_v_push_err(
            ea,
            fn_name,
            blk_name,
            src,
            xa_air_v_tailcall_val_ret_msg("tailcall.clo", fn_rets)
        )
    elif (al_equal(opstr, "tailcall.rt") and al_truthy(xa_air_v_rt_tagged_val_name_p(cname))):
        return xa_air_v_push_err(
            ea,
            fn_name,
            blk_name,
            src,
            xa_air_v_tailcall_val_ret_msg(("tailcall.rt to " + cname), fn_rets)
        )
    else:
        return ea

# Verifies a block's terminator opcode, arity, operands, ret/catch-ret ABI limits, br/switch/trap, and tailcall sigs.
def xa_air_v_check_term_struct(term, blocks, blkidx, valtbl, data_map, fn_map, fn_rets, fn_name, blk_name, allow_leaf_bail_p, errs):
    if (term is None):
        return xa_air_v_push_err(errs, fn_name, blk_name, None, "Block is missing a terminator")
    else:
        op = xa_air_term_op(term)
        opstr = str(op)
        args = xa_air_term_args(term)
        src = xa_air_term_src(term)
        info = xa_air_op_info(op)
        nargs = xa_list_len(args)
        e1 = (
            xa_air_v_push_err(errs, fn_name, blk_name, src, ("Unknown terminator op " + opstr))
            if (info is None)
            else (
                lambda catstr:
                    (
                        lambda min_a:
                            (
                                lambda max_a:
                                    (
                                        lambda ea:
                                            (
                                                lambda eb:
                                                    eb
                                            )((
                                                    ea
                                                    if ((nargs >= min_a) and ((max_a is None) or (max_a < 0) or (nargs <= max_a)))
                                                    else xa_air_v_push_err(
                                                        ea,
                                                        fn_name,
                                                        blk_name,
                                                        src,
                                                        xa_cat5(
                                                            "Terminator arg count mismatch for ",
                                                            opstr,
                                                            ": got ",
                                                            str(nargs),
                                                            xa_cat5(", expected [", str(min_a), "..", str(max_a), "]")
                                                        )
                                                    )
                                                ))
                                    )((
                                            errs
                                            if al_equal(catstr, "term")
                                            else xa_air_v_push_err(
                                                errs,
                                                fn_name,
                                                blk_name,
                                                src,
                                                xa_cat4("Expected term category \"term\" for ", opstr, ", got ", catstr)
                                            )
                                        ))
                            )(nth(3, info))
                    )(nth(2, info))
            )(str(nth(1, info)))
        )
        attrs = xa_air_term_attrs(term)
        e1a = (
            xa_air_v_push_err(e1, fn_name, blk_name, src, "Ordering attributes are not valid on terminators")
            if (pairp(attrs) and (xa_air_v_ord_attr_count(attrs) > 0))
            else e1
        )
        e2a = xa_air_v_check_op_list(args, blocks, blkidx, valtbl, data_map, fn_name, blk_name, src, None, e1a)
        e2 = (
            xa_air_v_push_err(
                e2a,
                fn_name,
                blk_name,
                src,
                ("ret-guard attribute is only valid on tailcall terminators, not " + opstr)
            )
            if ((not al_truthy(xa_air_v_tailcall_op_p(opstr))) and
                (not (xa_air_v_get_attr(xa_air_term_attrs(term), "ret-guard") is None)))
            else e2a
        )
        e3 = ((
            lambda mvc:
                (
                    lambda ea:
                        xa_air_v_check_ret_types(
                            args,
                            fn_rets,
                            xa_air_v_has_attr_p(xa_air_fn_attrs(xa_sb_get_val(fn_name, fn_map)), "var-results"),
                            0,
                            fn_name,
                            blk_name,
                            src,
                            valtbl,
                            ea
                        )
                )(xa_air_v_check_mv_counts(head(mvc), tail(mvc), "ret", fn_name, blk_name, src, e2))
        )(xa_air_v_count_mv_ops(args, valtbl, 0, 0)) if al_equal(opstr, "ret") else ((
            lambda mvc:
                (
                    lambda ea:
                        (
                            xa_air_v_push_err(ea, fn_name, blk_name, src, "h.catch-ret does not support FP/SIMD operands")
                            if (tail(mvc) > 0)
                            else ea
                        )
                )(xa_air_v_check_mv_counts(head(mvc), 0, "h.catch-ret", fn_name, blk_name, src, e2))
        )(xa_air_v_count_mv_ops(args, valtbl, 0, 0)) if al_equal(opstr, "h.catch-ret") else ((
            e2
            if (al_num_eq(nargs, 1) and al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref")))
            else xa_air_v_push_err(e2, fn_name, blk_name, src, "jump requires single blk-ref argument")
        ) if al_equal(opstr, "jump") else ((
            lambda ea:
                (
                    ea
                    if (al_num_eq(nargs, 3) and
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("blk-ref")) and
                        al_eq(xa_air_v_op_tag(nth(2, args)), sym("blk-ref")))
                    else xa_air_v_push_err(ea, fn_name, blk_name, src, "br requires two blk-ref targets")
                )
        )((
                (
                    lambda cty:
                        (
                            e2
                            if ((not (cty is None)) and al_truthy(xa_air_v_type_is_p(cty, "b1")))
                            else xa_air_v_push_err(
                                e2,
                                fn_name,
                                blk_name,
                                src,
                                ("br condition must have type b1, got " + format_sexp(cty))
                            )
                        )
                )(xa_air_v_op_type(head(args), valtbl))
                if al_num_eq(nargs, 3)
                else e2
            )) if al_equal(opstr, "br") else ((
            (
                lambda sty:
                    (
                        lambda ea:
                            xa_air_v_check_switch_arms(tail(args), {}, fn_name, blk_name, src, ea)
                    )((
                            e2
                            if ((not (sty is None)) and
                                (al_truthy(xa_air_v_type_is_p(sty, "val")) or al_truthy(xa_air_v_raw_int_type_p(sty))))
                            else xa_air_v_push_err(
                                e2,
                                fn_name,
                                blk_name,
                                src,
                                ("switch scrutinee must be val or raw integer, got " + format_sexp(sty))
                            )
                        ))
            )(xa_air_v_op_type(head(args), valtbl))
            if pairp(args)
            else e2
        ) if al_equal(opstr, "switch") else (xa_air_v_check_trap_term(args, fn_name, blk_name, src, allow_leaf_bail_p, e2) if al_equal(opstr, "trap") else (xa_air_v_check_tailcall_term(term, opstr, args, valtbl, fn_map, fn_rets, fn_name, blk_name, src, e2) if al_truthy(xa_air_v_tailcall_op_p(opstr)) else e2)))))))
        return e3

# Iterates over all basic blocks to verify blkidx consistency, block params, instructions, and terminators.
# `allow-leaf-bail-p` is carried unchanged into every terminator check (xa-air-v-check-trap-term).
def xa_air_v_check_blks_struct(blocks, b, nb, blkidx, valtbl, data_map, fn_map, fn_rets, seen_defs, fmask, fn_name, priv_p, allow_leaf_bail_p, errs):
    if (b >= nb):
        return [seen_defs, errs, fmask]
    else:
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        bid0 = xa_sb_get_val(bname, blkidx)
        e1 = (
            xa_air_v_push_err(errs, fn_name, bname, None, "Block index mismatch in blkidx")
            if ((bid0 is None) or (not al_num_eq(bid0, b)))
            else errs
        )
        pres = xa_air_v_reg_check_blk_params(xa_air_blk_params(blk), b, valtbl, seen_defs, fmask, fn_name, bname, e1)
        ns1 = nth(0, pres)
        e2 = nth(1, pres)
        fm1 = nth(2, pres)
        ires = xa_air_v_check_insts_struct(insts, 0, xa_air_v_ninsts(insts), b, None, blocks, blkidx, valtbl, data_map, fn_map, ns1, fm1, fn_name, bname, priv_p, e2)
        ns2 = nth(0, ires)
        fm2 = nth(2, ires)
        __th_1 = ires
        __th_2 = nth(1, __th_1)
        __th_3 = xa_air_v_check_term_struct(xa_air_blk_term(blk), blocks, blkidx, valtbl, data_map, fn_map, fn_rets, fn_name, bname, allow_leaf_bail_p, __th_2)
        return xa_air_v_check_blks_struct(blocks, al_wrap((b + 1)), nb, blkidx, valtbl, data_map, fn_map, fn_rets, ns2, fm2, fn_name, priv_p, allow_leaf_bail_p, __th_3)

# Converts a list of capability names or bitmasks into a combined mask, reporting unknown capabilities.
def xa_air_v_caps_to_mask(caps, acc, fn_name, blk_name, src, errs):
    if (caps is None):
        return cons(acc, errs)
    else:
        c = head(caps)
        if numberp(c):
            return xa_air_v_caps_to_mask(tail(caps), (acc | c), fn_name, blk_name, src, errs)
        else:
            b = xa_air_cap_bit(str(c))
            if (numberp(b) and (not al_num_eq(b, 0))):
                return xa_air_v_caps_to_mask(tail(caps), (acc | b), fn_name, blk_name, src, errs)
            else:
                return xa_air_v_caps_to_mask(tail(caps), acc, fn_name, blk_name, src, xa_air_v_push_err(errs, fn_name, blk_name, src, ("Unknown capability " + str(c))))

# Verifies each required capability in a list against a function's allowed capability set.
def xa_air_v_check_req_cap_list(reqs, allowed, fn_name, blk_name, src, ctx, errs):
    if (reqs is None):
        return errs
    else:
        r = head(reqs)
        if numberp(r):
            if (al_num_eq(r, 0) or al_truthy(xa_air_cap_allowed_p(r, allowed))):
                return xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, errs)
            else:
                return xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Capability violation in ", ctx, ": requires ", str(r))
                ))
        elif al_num_eq(xa_air_cap_bit(str(r)), 0):
            return xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, xa_air_v_push_err(errs, fn_name, blk_name, src, xa_cat4("Unknown capability ", str(r), " in ", ctx)))
        elif al_truthy(xa_air_cap_allowed_p(str(r), allowed)):
            return xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, errs)
        else:
            return xa_air_v_check_req_cap_list(tail(reqs), allowed, fn_name, blk_name, src, ctx, xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Capability violation in ", ctx, ": requires ", str(r))
            ))

# Checks whether a single capability, list, or bitmask is permitted by a function's declared capabilities.
def xa_air_v_check_cap_allowed(req, allowed, fn_name, blk_name, src, ctx, errs):
    if ((req is None) or al_equal(req, 0)):
        return errs
    elif numberp(allowed):
        if numberp(req):
            if (al_num_eq(req, 0) or al_truthy(xa_air_cap_allowed_p(req, allowed))):
                return errs
            else:
                return xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Capability violation in ", ctx, ": requires ", format_sexp(req))
                )
        elif pairp(req):
            mr = xa_air_v_caps_to_mask(req, 0, fn_name, blk_name, src, errs)
            rmask = head(mr)
            e1 = tail(mr)
            if (al_num_eq(rmask, 0) or al_truthy(xa_air_cap_allowed_p(rmask, allowed))):
                return e1
            else:
                return xa_air_v_push_err(
                    e1,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Capability violation in ", ctx, ": requires ", format_sexp(req))
                )
        else:
            rmask = xa_air_cap_bit(str(req))
            if ((rmask is None) or al_num_eq(rmask, 0)):
                return xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Unknown capability ", str(req), " in ", ctx)
                )
            elif al_truthy(xa_air_cap_allowed_p(rmask, allowed)):
                return errs
            else:
                return xa_air_v_push_err(
                    errs,
                    fn_name,
                    blk_name,
                    src,
                    xa_cat4("Capability violation in ", ctx, ": requires ", str(req))
                )
    elif pairp(req):
        return xa_air_v_check_req_cap_list(req, allowed, fn_name, blk_name, src, ctx, errs)
    else:
        if al_num_eq(xa_air_cap_bit(str(req)), 0):
            return xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Unknown capability ", str(req), " in ", ctx)
            )
        elif al_truthy(xa_air_cap_allowed_p(str(req), allowed)):
            return errs
        else:
            return xa_air_v_push_err(
                errs,
                fn_name,
                blk_name,
                src,
                xa_cat4("Capability violation in ", ctx, ": requires ", str(req))
            )

# Validates (cap ...) and (caps ...) instruction/terminator attributes against the function's capabilities.
def xa_air_v_check_attr_caps(attrs, allowed, fn_name, blk_name, src, opstr, errs, has_cap):
    if (attrs is None):
        return cons(has_cap, errs)
    else:
        a = head(attrs)
        if (pairp(a) and al_equal(str(head(a)), "cap") and pairp(tail(a))):
            e1 = xa_air_v_check_cap_allowed(nth(1, a), allowed, fn_name, blk_name, src, opstr, errs)
            return xa_air_v_check_attr_caps(tail(attrs), allowed, fn_name, blk_name, src, opstr, e1, True)
        elif (pairp(a) and al_equal(str(head(a)), "caps")):
            e1 = xa_air_v_check_cap_allowed(tail(a), allowed, fn_name, blk_name, src, opstr, errs)
            return xa_air_v_check_attr_caps(tail(attrs), allowed, fn_name, blk_name, src, opstr, e1, (has_cap if al_truthy(has_cap) else al_bool((not (tail(a) is None)))))
        else:
            return xa_air_v_check_attr_caps(tail(attrs), allowed, fn_name, blk_name, src, opstr, errs, has_cap)

# `(own . deps)` plus one op's charges (what xa-air-v-check-op-caps-eff requires of it, a module callee or closure
# target counted as a dependency instead of by its caps, its declared caps forgiven on the closure's caps attrs, and
# no (dyn Trait) thunk charged), or 'unk once a direct call leaves the module.
def xa_air_v_eff_add(acc, op, args, attrs, fn_map):
    if al_eq(acc, sym("unk")):
        return acc
    else:
        opstr = str(op)
        cn = xa_air_v_callee_name(args)
        dep = xa_air_v_eff_dep(opstr, args, fn_map)
        pa = xa_air_v_get_attr(attrs, "pure")
        am = xa_air_v_cap_minus(xa_air_v_attrs_req_mask(attrs, 0), xa_air_v_clo_decl_mask(opstr, args, fn_map))
        ext = (
            xa_air_v_clo_ext(cn, fn_map)
            if (al_equal(opstr, "h.clo.new") and (not al_truthy(xa_air_v_dyn_thunk_p(cn))))
            else None
        )
        if ((dep is None) and al_truthy(xa_air_v_call_op_p(opstr)) and stringp(cn)):
            return sym("unk")
        else:
            return cons(
                ((head(acc) | xa_air_v_req_mask(xa_air_v_op_extra_cap(xa_air_op_info(op)), 0)) | ((am | xa_air_v_req_mask((None if (ext is None) else nth(2, ext)), 0)) | (
                    256
                    if ((al_equal(opstr, "call.clo") or al_equal(opstr, "tailcall.clo") or al_equal(opstr, "h.mv.call")) and
                        ((pa is None) or (tail(pa) is None)))
                    else 0
                ))),
                (tail(acc) if (dep is None) else cons(dep, tail(acc)))
            )

# `(own . deps)` charges of insts[i..n) onto `acc` (xa-air-v-eff-add).
def xa_air_v_eff_insts(insts, i, n, fn_map, acc):
    if (al_eq(acc, sym("unk")) or (i >= n)):
        return acc
    else:
        ins = xa_air_v_inst_at(insts, i)
        return xa_air_v_eff_insts(insts, al_wrap((i + 1)), n, fn_map, xa_air_v_eff_add(acc, xa_air_inst_op(ins), xa_air_inst_args(ins), xa_air_inst_attrs(ins), fn_map))

# `(own . deps)` charges of the instructions and terminators of blocks[b..) onto `acc`, or 'unk.
def xa_air_v_eff_blks(blocks, b, nb, fn_map, acc):
    if (al_eq(acc, sym("unk")) or (b >= nb)):
        return acc
    else:
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        a1 = xa_air_v_eff_insts(insts, 0, xa_air_v_ninsts(insts), fn_map, acc)
        tm = xa_air_blk_term(blk)
        return xa_air_v_eff_blks(blocks, al_wrap((b + 1)), nb, fn_map, (
            a1
            if (tm is None)
            else xa_air_v_eff_add(a1, xa_air_term_op(tm), xa_air_term_args(tm), xa_air_term_attrs(tm), fn_map)
        ))

# Checks privilege/capability constraints for one op or terminator and accumulates its effect bitmask.
def xa_air_v_check_op_caps_eff(op, args, attrs, src, priv_p, fn_caps, fn_map, fn_name, blk_name, used_eff, errs):
    opstr = str(op)
    info = xa_air_op_info(op)
    op_eff = xa_air_v_op_eff(info)
    op_flags = xa_air_v_op_flags(info)
    aeres = xa_air_v_attr_eff_mask(attrs, 0, None)
    has_attr_eff = head(aeres)
    attr_eff = tail(aeres)
    extra_cap = xa_air_v_op_extra_cap(info)
    ffi_i2p_p = (
        lambda ca:
            (
                (
                    (
                        True
                        if al_equal(opstr, "l.i64.to.ptr")
                        else (
                            True
                            if al_equal(opstr, "call.ext")
                            else (
                                (
                                    (
                                        (
                                            lambda sn:
                                                (string_eq_at(sn, 0, "__alien_cb_") if (al_len(sn) >= 11) else None)
                                        )(str(xa_air_v_op_arg1(head(args))))
                                        if al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))
                                        else None
                                    )
                                    if pairp(args)
                                    else None
                                )
                                if al_equal(opstr, "l.sym.addr")
                                else None
                            )
                        )
                    )
                    if al_equal(str(tail(ca)), "ffi")
                    else None
                )
                if (not (ca is None))
                else None
            )
    )(xa_air_v_get_attr(attrs, "cap"))
    e0 = (
        xa_air_v_push_err(
            errs,
            fn_name,
            blk_name,
            src,
            ("Privileged op " + (opstr + " requires privileged module"))
        )
        if ((priv_p is None) and (ffi_i2p_p is None) and (not al_num_eq((op_flags & 1024), 0)))
        else errs
    )
    e1 = (
        e0
        if al_truthy(priv_p)
        else (
            lambda ea:
                (
                    lambda cr:
                        (
                            lambda has_cap:
                                (
                                    lambda eb:
                                        (
                                            lambda ec:
                                                ((
                                                    lambda pa:
                                                        (
                                                            ec
                                                            if ((not (pa is None)) and (not (tail(pa) is None)))
                                                            else xa_air_v_check_cap_allowed("dyn", fn_caps, fn_name, blk_name, src, opstr, ec)
                                                        )
                                                )(xa_air_v_get_attr(attrs, "pure")) if (al_equal(opstr, "call.clo") or al_equal(opstr, "tailcall.clo") or al_equal(opstr, "h.mv.call")) else ((
                                                    lambda cname:
                                                        (
                                                            lambda local:
                                                                (
                                                                    lambda ext:
                                                                        (
                                                                            xa_air_v_check_cap_allowed((xa_air_v_fn_eff_caps(cname, local, fn_map) if al_truthy(local) else nth(2, ext)), fn_caps, fn_name, blk_name, src, xa_cat3(opstr, " ", cname), ec)
                                                                            if ((al_truthy(local) or al_truthy(ext)) and (not al_truthy(xa_air_v_dyn_thunk_p(cname))))
                                                                            else ec
                                                                        )
                                                                )(xa_air_v_clo_ext(cname, fn_map))
                                                        )(xa_air_v_clo_local(cname, fn_map))
                                                )(xa_air_v_callee_name(args)) if al_equal(opstr, "h.clo.new") else ec))
                                        )((
                                                xa_air_v_push_err(
                                                    eb,
                                                    fn_name,
                                                    blk_name,
                                                    src,
                                                    "l.sys requires explicit (cap ...) attribute in non-privileged module"
                                                )
                                                if (al_equal(opstr, "l.sys") and (has_cap is None))
                                                else eb
                                            ))
                                )(tail(cr))
                        )(head(cr))
                )(xa_air_v_check_attr_caps(attrs, xa_air_v_attr_allowed(opstr, args, fn_caps, fn_map), fn_name, blk_name, src, opstr, ea, None))
        )(xa_air_v_check_cap_allowed(extra_cap, fn_caps, fn_name, blk_name, src, opstr, e0))
    )
    rg_a = xa_air_v_get_attr(attrs, "ret-guard")
    rg_trap = (32 if ((not (rg_a is None)) and (not al_equal(tail(rg_a), "any"))) else 0)
    if al_truthy(xa_air_v_call_op_p(opstr)):
        cname = xa_air_v_callee_name(args)
        is_nontail = (al_equal(opstr, "call") or al_equal(opstr, "call.u"))
        call_trap = ((32 if al_truthy(is_nontail) else 0) | rg_trap)
        callee = (None if (cname is None) else xa_sb_get_val(cname, fn_map))
        rec_div = (64 if al_equal(cname, fn_name) else 0)
        if (callee is None):
            return cons((((used_eff | op_eff) | attr_eff) | call_trap), e1)
        else:
            ceff = (lambda ce: (0 if (ce is None) else ce))(xa_air_fn_effects(callee))
            u2 = ((((used_eff | ceff) | attr_eff) | call_trap) | rec_div)
            e2 = (
                e1
                if al_truthy(priv_p)
                else xa_air_v_check_cap_allowed(xa_air_v_fn_eff_caps(cname, callee, fn_map), fn_caps, fn_name, blk_name, src, xa_cat3(opstr, " ", cname), e1)
            )
            return cons(u2, e2)
    elif (al_equal(opstr, "call.rt") or al_equal(opstr, "tailcall.rt")):
        call_trap = ((32 if al_equal(opstr, "call.rt") else 0) | rg_trap)
        u1 = (
            ((used_eff | attr_eff) | call_trap)
            if (al_truthy(priv_p) and al_truthy(has_attr_eff))
            else (((used_eff | op_eff) | attr_eff) | call_trap)
        )
        return cons(u1, e1)
    elif (al_equal(opstr, "call.clo") or al_equal(opstr, "h.mv.call")):
        return cons((((used_eff | op_eff) | attr_eff) | 32), e1)
    else:
        return cons((((used_eff | op_eff) | attr_eff) | rg_trap), e1)

# Accumulates effect masks and checks privilege/capability rules across all instructions in a block.
def xa_air_v_caps_eff_insts(insts, i, n, priv_p, fn_caps, fn_map, fn_name, blk_name, used_eff, errs):
    if (i >= n):
        return cons(used_eff, errs)
    else:
        inst = xa_air_v_inst_at(insts, i)
        res = xa_air_v_check_op_caps_eff(xa_air_inst_op(inst), xa_air_inst_args(inst), xa_air_inst_attrs(inst), xa_air_inst_src(inst), priv_p, fn_caps, fn_map, fn_name, blk_name, used_eff, errs)
        return xa_air_v_caps_eff_insts(insts, al_wrap((i + 1)), n, priv_p, fn_caps, fn_map, fn_name, blk_name, head(res), tail(res))

# Accumulates effect masks and checks privilege/capability rules across all blocks' instructions and terminators.
def xa_air_v_caps_eff_blks(blocks, b, nb, priv_p, fn_caps, fn_map, fn_name, used_eff, errs):
    if (b >= nb):
        return cons(used_eff, errs)
    else:
        blk = xa_air_v_blk_at(blocks, b)
        bname = xa_air_blk_name(blk)
        insts = xa_air_blk_insts(blk)
        r1 = xa_air_v_caps_eff_insts(insts, 0, xa_air_v_ninsts(insts), priv_p, fn_caps, fn_map, fn_name, bname, used_eff, errs)
        term = xa_air_blk_term(blk)
        r2 = (
            r1
            if (term is None)
            else xa_air_v_check_op_caps_eff(xa_air_term_op(term), xa_air_term_args(term), xa_air_term_attrs(term), xa_air_term_src(term), priv_p, fn_caps, fn_map, fn_name, bname, head(r1), tail(r1))
        )
        return xa_air_v_caps_eff_blks(blocks, al_wrap((b + 1)), nb, priv_p, fn_caps, fn_map, fn_name, head(r2), tail(r2))

# Tests whether any successor block has an RPO index <= the predecessor's (indicating a CFG back-edge).
def xa_air_v_has_back_edge_succs(succs, pred_rpo, rpo_num):
    if (succs is None):
        return None
    else:
        srpo = xa_sb_get_val(head(succs), rpo_num)
        if ((not (srpo is None)) and (srpo <= pred_rpo)):
            return True
        else:
            return xa_air_v_has_back_edge_succs(tail(succs), pred_rpo, rpo_num)

# Detects whether a function's reachable CFG contains any loop back-edge (requiring div unless total).
def xa_air_v_has_back_edge_p(rpo, succs_m, rpo_num):
    if (rpo is None):
        return None
    else:
        b = head(rpo)
        brpo = xa_sb_get_val(b, rpo_num)
        succs = xa_sb_get_val(b, succs_m)
        if ((not (succs is None)) and al_truthy(xa_air_v_has_back_edge_succs(succs, brpo, rpo_num))):
            return True
        else:
            return xa_air_v_has_back_edge_p(tail(rpo), succs_m, rpo_num)

# Verifies that declared function effects cover all body, callee, and loop effects and that capability checks hold.
def xa_air_v_check_caps_and_effects(fn, mod_attrs, allow_priv_p, fn_map, rpo, succs_m, rpo_num, errs):
    fn_name = xa_air_fn_name(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    priv_p = (xa_air_v_has_attr_p(mod_attrs, "privileged") if al_truthy(allow_priv_p) else None)
    fn_caps = xa_air_fn_caps(fn)
    decl_eff = (lambda de: (0 if (de is None) else de))(xa_air_fn_effects(fn))
    res = xa_air_v_caps_eff_blks(blocks, 0, nb, priv_p, fn_caps, fn_map, fn_name, 0, errs)
    loop_div = (
        64
        if ((xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "total") is None) and
            al_truthy(xa_air_v_has_back_edge_p(rpo, succs_m, rpo_num)))
        else 0
    )
    used_eff = (head(res) | loop_div)
    e1 = tail(res)
    if al_num_eq((used_eff & decl_eff), used_eff):
        return e1
    else:
        missing = al_wrap(((used_eff | decl_eff) - decl_eff))
        return xa_air_v_push_err(
            e1,
            fn_name,
            None,
            None,
            xa_cat4(
                "Effect summary mismatch: declared mask ",
                str(decl_eff),
                " does not cover used effects ",
                (str(used_eff) + (" (missing bits " + (str(missing) + ")")))
            )
        )

# Runs the full target-neutral AIR verifier pipeline on one function (structure, SSA, dom, regions, P1, alloc, reuse, caps).
# Unchanged 5-argument entry: delegates with `allow-leaf-bail-p = nil`, so any `"leaf_bail"` trap is rejected.
def xa_air_v_verify_fn_opts(fn, mod_attrs, fn_map, data_map, allow_priv_p):
    return xa_air_v_verify_fn_opts2(fn, mod_attrs, fn_map, data_map, allow_priv_p, None)

# Internal entry (docs/ALIEN-LEAF-CABI-DESIGN.md Section 5.1): leaf clones call it with `allow-priv-p = nil` and
# `allow-leaf-bail-p = t`; unprivileged `"noguard"` and `"no-tc"` are each rejected regardless of the flag.
def xa_air_v_verify_fn_opts2(fn, mod_attrs, fn_map, data_map, allow_priv_p, allow_leaf_bail_p):
    fn_name = xa_air_fn_name(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    valtbl = xa_air_fn_valtbl(fn)
    blkidx = xa_air_fn_blkidx(fn)
    fparams = xa_air_fn_params(fn)
    frets = xa_air_fn_rets(fn)
    ordered_vars = xa_air_v_ordered_vars(fn)
    priv_p = (xa_air_v_has_attr_p(mod_attrs, "privileged") if al_truthy(allow_priv_p) else None)
    fattrs = xa_air_fn_attrs(fn)
    e0 = xa_air_v_check_fn_params(fparams, {}, fn_name, None)
    e0p = xa_air_v_check_extra_args(
        xa_air_v_extra_qwords_params(fparams, 0, 0, 0),
        "Function parameters",
        fn_name,
        None,
        None,
        e0
    )
    e0a = (
        xa_air_v_push_err(e0p, fn_name, None, None, "Function attr noguard requires privileged module")
        if ((priv_p is None) and al_truthy(xa_air_v_has_attr_p(fattrs, "noguard")))
        else e0p
    )
    e0t = (
        xa_air_v_push_err(e0a, fn_name, None, None, "Function attr no-tc requires privileged module")
        if ((priv_p is None) and al_truthy(xa_air_v_has_attr_p(fattrs, "no-tc")))
        else e0a
    )
    e0b = (
        xa_air_v_push_err(e0t, fn_name, None, None, "Function attr entry requires privileged module")
        if ((priv_p is None) and al_truthy(xa_air_v_has_attr_p(fattrs, "entry")))
        else e0t
    )
    e0c = (
        xa_air_v_push_err(
            e0b,
            fn_name,
            None,
            None,
            "Function attr hw-sha1/a64-aead-hw requires privileged module"
        )
        if ((priv_p is None) and
            (al_truthy(xa_air_v_has_attr_p(fattrs, "hw-sha1")) or
                al_truthy(xa_air_v_has_attr_p(fattrs, "a64-aead-hw"))))
        else e0b
    )
    e1a = xa_air_v_check_fn_rets(frets, 0, fn_name, e0c)
    rmvc = xa_air_v_count_mv_types(frets, 0, 0)
    e1b = (
        xa_air_v_push_err(
            e1a,
            fn_name,
            None,
            None,
            "Function attr var-results requires eight val result slots"
        )
        if (al_truthy(xa_air_v_has_attr_p(fattrs, "var-results")) and
            (not al_equal(frets, ["val", "val", "val", "val", "val", "val", "val", "val"])))
        else e1a
    )
    e1 = xa_air_v_check_mv_counts(
        head(rmvc),
        tail(rmvc),
        "Function return signature",
        fn_name,
        None,
        None,
        e1b
    )
    if (nb <= 0):
        errs = reverse(xa_air_v_push_err(e1, fn_name, None, None, "Function has no basic blocks"))
        return [al_bool((errs is None)), errs]
    else:
        blk0 = xa_air_v_blk_at(blocks, 0)
        e2 = xa_air_v_check_entry_params_loop(fparams, xa_air_blk_params(blk0), 0, fn_name, xa_air_blk_name(blk0), e1)
        feat_mask0 = xa_air_v_params_feat_mask(fparams, valtbl, 0)
        sres = xa_air_v_check_blks_struct(blocks, 0, nb, blkidx, valtbl, data_map, fn_map, frets, {}, feat_mask0, fn_name, priv_p, allow_leaf_bail_p, e2)
        seen_defs = nth(0, sres)
        e3 = nth(1, sres)
        feat_mask = nth(2, sres)
        e4 = xa_air_v_check_valtbl_entries(ordered_vars, valtbl, seen_defs, fn_name, e3)
        e5 = xa_air_v_check_unique_const_valtbl_blks(ordered_vars, valtbl, blocks, fn_name, e4)
        cfg = xa_air_v_build_cfg_opts(
            blocks,
            0,
            nb,
            blkidx,
            {},
            {},
            {},
            {},
            {},
            al_bool((not al_num_eq((feat_mask & 32), 0)))
        )
        edges_m = nth(0, cfg)
        succs_m = nth(1, cfg)
        preds_m = nth(2, cfg)
        in_edges_m = nth(3, cfg)
        htargets_m = nth(4, cfg)
        s0 = xa_sb_get_val(0, succs_m)
        rpo = xa_air_v_dfs_rpo_loop([cons(0, s0)], xa_sb_put(0, True, {}), None, succs_m)
        rpo_num = xa_air_v_build_rpo_num(rpo, 0, {})
        idom = xa_air_v_compute_idom_loop(rpo, preds_m, xa_sb_put(0, 0, {}), rpo_num)
        e6 = xa_air_v_check_dom_blks(blocks, 0, nb, rpo_num, valtbl, idom, htargets_m, fn_name, e5)
        uses_m = (
            xa_air_v_count_fn_uses(blocks, 0, nb, valtbl, {})
            if (not al_num_eq((feat_mask & 24), 0))
            else {}
        )
        e7 = xa_air_v_check_unique_blks_uses(blocks, 0, nb, in_edges_m, valtbl, uses_m, fn_name, e6)
        rres = (
            cons({}, e7)
            if ((e7 is None) and al_num_eq((feat_mask & 97), 0))
            else xa_air_v_check_regions_cfg(
                fn,
                ordered_vars,
                al_bool((not al_num_eq((feat_mask & 1), 0))),
                succs_m,
                e7
            )
        )
        rstack_m = head(rres)
        e8 = tail(rres)
        do_young_wb = (allow_priv_p if al_truthy(allow_priv_p) else al_bool((not al_num_eq((feat_mask & 4), 0))))
        do_p1 = (allow_priv_p if al_truthy(allow_priv_p) else al_bool((not al_num_eq((feat_mask & 2), 0))))
        hptrs = (xa_air_v_compute_heap_ptrs(blocks, edges_m) if al_truthy(do_young_wb) else {})
        e9 = (
            xa_air_v_check_young_and_wb(
                fn,
                rpo,
                rpo_num,
                succs_m,
                in_edges_m,
                hptrs,
                fn_map,
                priv_p,
                ordered_vars,
                e8
            )
            if al_truthy(do_young_wb)
            else e8
        )
        e10 = xa_air_v_check_p1_and_alloc_ext(
            fn,
            rpo_num,
            rstack_m,
            data_map,
            fn_map,
            priv_p,
            ordered_vars,
            do_p1,
            do_young_wb,
            e9
        )
        e11 = (
            xa_air_v_check_consume_uses(fn, rpo_num, rstack_m, ordered_vars, uses_m, e10)
            if (not al_num_eq((feat_mask & 8), 0))
            else e10
        )
        e12 = xa_air_v_check_caps_and_effects(fn, mod_attrs, allow_priv_p, fn_map, rpo, succs_m, rpo_num, e11)
        errs = reverse(e12)
        return [al_bool((errs is None)), errs]

# Verifies a single AIR function with privileged mode enabled and an empty static data map.
def xa_air_verify_fn(fn, mod_attrs, fn_map):
    return xa_air_v_verify_fn_opts(fn, mod_attrs, fn_map, {}, True)

# Builds the module's static data label map while checking for duplicate labels, valid kinds, and valid payloads.
def xa_air_v_build_data_map_opts(data_list, data_map, priv_p, errs):
    if (data_list is None):
        return cons(data_map, errs)
    else:
        d = head(data_list)
        lbl = str(nth(0, d))
        kind = str(nth(1, d))
        has_pl = (pairp(tail(d)) and pairp(tail(tail(d))))
        payload = (nth(2, d) if al_truthy(has_pl) else None)
        e1 = (
            errs
            if (not al_truthy(xa_sb_has_p(lbl, data_map)))
            else xa_air_v_push_err(errs, "<module>", None, None, ("Duplicate data label " + lbl))
        )
        e2 = (
            e1
            if (al_truthy(xa_air_data_kind_valid_p(kind)) or al_truthy(xa_air_type_valid_p(kind)))
            else xa_air_v_push_err(e1, "<module>", None, None, xa_cat4("Invalid data kind ", kind, " on ", lbl))
        )
        e3 = (
            e2
            if ((has_pl is None) or al_truthy(xa_air_v_data_payload_ok_p(kind, payload)))
            else xa_air_v_push_err(e2, "<module>", None, None, xa_cat4("Invalid ", kind, " data payload on ", lbl))
        )
        e4 = (
            xa_air_v_push_err(
                e3,
                "<module>",
                None,
                None,
                ("Raw data section requires privileged module on " + lbl)
            )
            if ((priv_p is None) and al_equal(kind, "raw"))
            else e3
        )
        return xa_air_v_build_data_map_opts(tail(data_list), xa_sb_put(lbl, kind, data_map), priv_p, e4)

# Builds the module static-data kind map with privileged data kinds enabled by default.
def xa_air_v_build_data_map(data_list, data_map, errs):
    return xa_air_v_build_data_map_opts(data_list, data_map, True, errs)

# Builds the module's function lookup table while rejecting duplicate function names.
def xa_air_v_build_fn_map(funcs, fn_map, errs):
    if (funcs is None):
        return cons(fn_map, errs)
    else:
        fn = head(funcs)
        nm = xa_air_fn_name(fn)
        if (not al_truthy(xa_sb_has_p(nm, fn_map))):
            return xa_air_v_build_fn_map(tail(funcs), xa_sb_put(nm, fn, fn_map), errs)
        else:
            return xa_air_v_build_fn_map(tail(funcs), fn_map, xa_air_v_push_err(errs, nm, None, None, "Duplicate function name in module"))

# Identifies runtime-reserved linker labels (_start, rt_gc_entry, xa_init_program) forbidden as entry aliases.
def xa_air_v_reserved_entry_lbl_p(lbl):
    return (al_equal(lbl, "_start") or (al_equal(lbl, "rt_gc_entry") or al_equal(lbl, "xa_init_program")))

# Validates exported (entry ...) alias names against duplicates, function names, and reserved labels.
def xa_air_v_check_entry_names_loop(xs, fn_name, fn_map, seen_aliases, errs):
    if (xs is None):
        return cons(seen_aliases, errs)
    else:
        x = head(xs)
        if (stringp(x) or symbolp(x)):
            anm = (x if stringp(x) else symbol_to_string(x))
            e1 = (
                errs
                if (not al_truthy(xa_sb_has_p(anm, seen_aliases)))
                else xa_air_v_push_err(errs, fn_name, None, None, ("Duplicate entry alias " + anm))
            )
            e2 = (
                e1
                if (not al_truthy(xa_sb_has_p(anm, fn_map)))
                else xa_air_v_push_err(e1, fn_name, None, None, ("Entry alias collides with function name " + anm))
            )
            e3 = (
                e2
                if (xa_air_v_reserved_entry_lbl_p(anm) is None)
                else xa_air_v_push_err(e2, fn_name, None, None, ("Entry alias collides with reserved label " + anm))
            )
            nsa = (
                xa_sb_put(anm, True, seen_aliases)
                if (not al_truthy(xa_sb_has_p(anm, seen_aliases)))
                else seen_aliases
            )
            return xa_air_v_check_entry_names_loop(tail(xs), fn_name, fn_map, nsa, e3)
        elif (pairp(x) and al_truthy(xa_air_proper_list_p(x))):
            return xa_air_v_check_entry_names_loop(xa_append_fast(x, tail(xs)), fn_name, fn_map, seen_aliases, errs)
        else:
            return xa_air_v_check_entry_names_loop(tail(xs), fn_name, fn_map, seen_aliases, errs)

# Scans a function's attribute list to verify all (entry ...) alias declarations.
def xa_air_v_check_fn_entry_aliases(attrs, fn_name, fn_map, seen_aliases, errs):
    if (attrs is None):
        return cons(seen_aliases, errs)
    else:
        it = head(attrs)
        if (pairp(it) and al_equal(string_downcase(str(head(it))), "entry") and pairp(tail(it))):
            res = xa_air_v_check_entry_names_loop(tail(it), fn_name, fn_map, seen_aliases, errs)
            return xa_air_v_check_fn_entry_aliases(tail(attrs), fn_name, fn_map, head(res), tail(res))
        else:
            return xa_air_v_check_fn_entry_aliases(tail(attrs), fn_name, fn_map, seen_aliases, errs)

# Verifies uniqueness and non-collision of (entry ...) aliases across every function in a module.
def xa_air_v_check_all_entry_aliases(funcs, fn_map, seen_aliases, errs):
    if (funcs is None):
        return errs
    else:
        fn = head(funcs)
        res = xa_air_v_check_fn_entry_aliases(xa_air_fn_attrs(fn), xa_air_fn_name(fn), fn_map, seen_aliases, errs)
        return xa_air_v_check_all_entry_aliases(tail(funcs), fn_map, head(res), tail(res))

# Verifies every function in a module sequentially and accumulates all verifier diagnostics.
def xa_air_v_verify_funcs_loop(funcs, mod_attrs, fn_map, data_map, allow_priv_p, acc_errs):
    if (funcs is None):
        return acc_errs
    else:
        res = xa_air_v_verify_fn_opts(head(funcs), mod_attrs, fn_map, data_map, allow_priv_p)
        ferrs = nth(1, res)
        return xa_air_v_verify_funcs_loop(tail(funcs), mod_attrs, fn_map, data_map, allow_priv_p, xa_rev_prepend(ferrs, acc_errs))

# Verifies an AIR module's attributes, static data, entry aliases, and functions with optional privilege allowance.
def xa_air_verify_mod_opts(mod, allow_priv_p):
    return xa_air_verify_mod_ext_opts(mod, allow_priv_p, None)

# Verify a module with optional compiler-validated sibling closure signatures; AIR names are string keys. The W13-C
# backstop (xa-air-wproof-verify-mod) rejects unproven worker calls and leaked claim facts.
def xa_air_verify_mod_ext_opts(mod, allow_priv_p, ext_sigs):
    funcs = xa_air_mod_funcs(mod)
    mod_attrs = xa_air_mod_attrs(mod)
    data_list = xa_air_mod_data(mod)
    ep = (
        [("[AIR verify] " + (str(xa_air_mod_name(mod)) + ": Module declares privileged attr without allow-privileged-p"))]
        if ((allow_priv_p is None) and al_truthy(xa_air_v_has_attr_p(mod_attrs, "privileged")))
        else None
    )
    mod_priv_p = (xa_air_v_has_attr_p(mod_attrs, "privileged") if al_truthy(allow_priv_p) else None)
    dm_res = xa_air_v_build_data_map_opts(data_list, {}, mod_priv_p, ep)
    data_map = head(dm_res)
    e0 = tail(dm_res)
    fm_res = xa_air_v_build_fn_map(funcs, {}, e0)
    fn_map0 = (
        map_put(head(fm_res), sym("xa-verify-extern-sigs"), ext_sigs)
        if al_truthy(ext_sigs)
        else head(fm_res)
    )
    fn_map = xa_air_v_attach_eff_caps(funcs, fn_map0, mod_priv_p)
    e1 = tail(fm_res)
    e1b = xa_air_v_check_all_entry_aliases(funcs, fn_map, {}, e1)
    e2 = xa_air_wproof_verify_mod(
        funcs,
        xa_air_v_verify_funcs_loop(funcs, mod_attrs, fn_map, data_map, allow_priv_p, e1b)
    )
    abi_err = xa_air_w13b_verify_abi_mod(mod)
    e3 = (
        e2
        if (abi_err is None)
        else cons(("[AIR verify] " + (str(xa_air_mod_name(mod)) + (": " + abi_err))), e2)
    )
    errs = reverse(e3)
    return [al_bool((errs is None)), errs]

# Public entry point verifying an unprivileged air-mod record.
def xa_air_verify_mod(mod):
    return xa_air_verify_mod_opts(mod, None)

# Parses and verifies textual AIR source as an unprivileged module.
def xa_air_verify_str(src):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        return [None, [tail(pr)]]
    else:
        return xa_air_verify_mod(tail(pr))

# Parses and verifies textual AIR source with privileged module features permitted.
def xa_air_verify_str_priv(src):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        return [None, [tail(pr)]]
    else:
        return xa_air_verify_mod_opts(tail(pr), True)

# True when every `tag0` attr key on instructions in `iv[i..n)` is a string (never a symbol).
# local
def xa_air_r12fs_tag0_str_iv(iv: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return True
    else:
        at = xa_air_inst_attrs(al_vec_ref(iv, i))
        bad = (
            (pairp(head(at)) and al_bool((not stringp(head(head(at))))))
            if al_truthy(xa_air_v_has_attr_p(at, "tag0"))
            else None
        )
        if al_truthy(bad):
            return None
        else:
            return xa_air_r12fs_tag0_str_iv(iv, al_wrap((i + 1)), n)

# Direct AIR-L text harness for R12-1 `tag0` string-key and falsy-`tag0` soundness unit tests.
def xa_air_opt_r12_unbox_fix_sel_text(src: str):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        m = tail(pr)
        f = head(xa_air_mod_funcs(m))
        f1 = xa_air_opt_r12_unbox_fix_sel_fn(f)
        m1 = xa_air_mk_mod(xa_air_mod_name(m), xa_air_mod_data(m), [f1], xa_air_mod_attrs(m))
        vr = xa_air_verify_mod(m1)
        b0 = xa_air_fn_blocks(f1)[0]
        iv = xa_air_blk_insts(b0)
        return [head(vr), xa_air_r12fs_tag0_str_iv(iv, 0, al_len(iv)), xa_air_print_mod(m1)]

# Tags each function in `fns` with `mod-local` for `xa-air-r7m-dead-ptw-text`.
# local
def xa_air_r7m_tag_ml(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        f = head(fns)
        return xa_air_r7m_tag_ml(tail(fns), cons(
            xa_air_mk_fn(
                xa_air_fn_name(f),
                xa_air_fn_params(f),
                xa_air_fn_rets(f),
                xa_air_fn_effects(f),
                xa_air_fn_caps(f),
                xa_air_fn_blocks(f),
                xa_air_fn_valtbl(f),
                xa_air_fn_valord(f),
                xa_air_fn_blkidx(f),
                cons("mod-local", xa_air_fn_attrs(f))
            ),
            acc
        ))

# Direct AIR-L text harness verifying `xa-air-r7m-ptw-wrappers` and `xa-air-r7m-dead-ptw-map-data`.
def xa_air_r7m_dead_ptw_text(src: str):
    pr = xa_air_parse_str(src)
    if (head(pr) is None):
        raise RuntimeError(tail(pr))
    else:
        m = tail(pr)
        fns = xa_air_r7m_tag_ml(xa_air_mod_funcs(m), None)
        ptw_m = xa_air_r3_ptw_twins_map(fns)
        wr_m = xa_air_r7m_ptw_wrappers(map_keys(ptw_m), ptw_m, {})
        dm = xa_air_r7m_dead_ptw_map_data(fns, ptw_m, xa_air_mod_data(m))
        return [map_keys(wr_m), map_keys(dm)]

