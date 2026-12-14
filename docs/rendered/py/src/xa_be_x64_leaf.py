# [Alien pure view (python) | 225 fns, 0 structs | 0 effectful]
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
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Report whether an FFI scalar type is one the leaf entry tags in place: i64/int and u64/c-ptr after a 61-bit range
# check, i32/u32 always.
def xa_be_x64_leaf_int_fty_p(fty):
    return (
        al_equal(fty, "i64") or
        (
            al_equal(fty, "int") or
            (
                al_equal(fty, "u64") or
                (al_equal(fty, "c-ptr") or (al_equal(fty, "i32") or al_equal(fty, "u32")))
            )
        )
    )

# Check an export-c signature against the leaf entry: at most 6 integer/pointer/bool params (all in rdi..r9) and an
# i64/int/bool/void return; f64/f32/c-str params or returns keep the general trampoline.
def xa_be_x64_leaf_sig_ok_p(params, ret_ty, n):
    if (params is None):
        return (
            al_equal(ret_ty, "i64") or
            (al_equal(ret_ty, "int") or (al_equal(ret_ty, "bool") or al_equal(ret_ty, "void")))
        )
    else:
        fty = xa_be_x64_param_fty(head(params))
        if ((n < 6) and (al_truthy(xa_be_x64_leaf_int_fty_p(fty)) or al_equal(fty, "bool"))):
            return xa_be_x64_leaf_sig_ok_p(tail(params), ret_ty, al_wrap((n + 1)))
        else:
            return None

# Return the SysV argument registers holding tagged fixnums once the leaf entry tagged the integer/pointer params
# (bool params hold nil/t and are left out).
def xa_be_x64_leaf_fix_regs(params, gi, acc):
    if (params is None):
        return acc
    else:
        return xa_be_x64_leaf_fix_regs(tail(params), al_wrap((gi + 1)), (
            cons(nth(gi, [7, 6, 2, 1, 8, 9]), acc)
            if al_truthy(xa_be_x64_leaf_int_fty_p(xa_be_x64_param_fty(head(params))))
            else acc
        ))

# Tail-recursively test whether x is equal to an element of xs.
def xa_be_x64_leaf_in_p(x, xs):
    if (xs is None):
        return None
    elif al_equal(x, head(xs)):
        return True
    else:
        return xa_be_x64_leaf_in_p(x, tail(xs))

# Report whether an AIR-L opcode may appear in a leaf body: constants, pinned refinements, tag/untag, select,
# integer ALU, bit counts and compares (no memory, TC, allocation, call, division, overflow branch or check).
def xa_be_x64_leaf_air_op_ok_p(op):
    return xa_be_x64_leaf_in_p(op, [
        "h.const",
        "h.refine",
        "l.val.bits",
        "l.fix.word",
        "l.select",
        "l.add",
        "l.sub",
        "l.mul",
        "l.and",
        "l.or",
        "l.xor",
        "l.shl",
        "l.shr",
        "l.sar",
        "l.neg",
        "l.not",
        "l.clz",
        "l.ctz",
        "l.popcnt",
        "l.bswap",
        "l.rotr32",
        "l.eq",
        "l.ne",
        "l.lt",
        "l.le",
        "l.gt",
        "l.ge",
        "l.ult",
        "l.ule",
        "l.ugt",
        "l.uge",
        "l.zext",
        "l.sext",
        "l.trunc"
    ])

# Add every SSA name defined by dsts (instruction destinations or block parameters) to defs, returning 'fail when a
# name is missing or already defined.
def xa_be_x64_leaf_add_defs(dsts, defs):
    if (dsts is None):
        return defs
    else:
        nm = xa_air_v_dst_name(head(dsts))
        if ((nm is None) or (nm in defs)):
            return sym("fail")
        else:
            return xa_be_x64_leaf_add_defs(tail(dsts), map_put(defs, nm, True))

# Return the SSA names of a parameter list in order.
def xa_be_x64_leaf_names(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_x64_leaf_names(tail(ps), cons(xa_air_v_param_name(head(ps)), acc))

# Prepend the fixnum rule (dst . source operands) of one leaf instruction onto rules: l.fix.word and an in-range
# integer h.const always yield a tagged fixnum, h.refine and l.select do when every source does.
def xa_be_x64_leaf_inst_rule(op, args, d0, rules):
    a0 = (head(args) if pairp(args) else None)
    if (d0 is None):
        return rules
    elif al_equal(op, "l.fix.word"):
        return cons(cons(d0, None), rules)
    elif al_equal(op, "h.const"):
        if (pairp(a0) and
            al_eq(head(a0), sym("imm-i")) and
            numberp(nth(1, a0)) and
            al_truthy(xa_be_x64_fixnum_fits(nth(1, a0)))):
            return cons(cons(d0, None), rules)
        else:
            return rules
    elif (al_equal(op, "h.refine") and pairp(a0)):
        return cons(cons(d0, [a0]), rules)
    elif (al_equal(op, "l.select") and al_num_eq(xa_list_len(args), 3)):
        return cons(cons(d0, tail(args)), rules)
    else:
        return rules

# Scan instructions i..n-1 of one leaf candidate block into (defs rules), or 'fail when an instruction is not a
# whitelisted pure scalar op, an h.const is not an integer/nil/t immediate, or an SSA name is redefined.
def xa_be_x64_leaf_air_insts(insts, i, n, defs, rules):
    if (i >= n):
        return [defs, rules]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = xa_air_inst_op(ins)
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        a0 = (head(args) if pairp(args) else None)
        ndefs = xa_be_x64_leaf_add_defs(dsts, defs)
        if (not al_truthy(xa_be_x64_leaf_air_op_ok_p(op))):
            return sym("fail")
        elif (al_equal(op, "h.const") and
            (not (pairp(a0) and
                (al_eq(head(a0), sym("imm-i")) or
                    al_eq(head(a0), sym("imm-nil")) or
                    al_eq(head(a0), sym("imm-t")))))):
            return sym("fail")
        elif al_eq(ndefs, sym("fail")):
            return sym("fail")
        else:
            return xa_be_x64_leaf_air_insts(insts, al_wrap((i + 1)), n, ndefs, xa_be_x64_leaf_inst_rule(op, args, (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None), rules))

# Report whether an AIR-L terminator operand is a block reference (blk-ref name args).
def xa_be_x64_leaf_bref_p(o):
    return (pairp(o) and (al_eq(head(o), sym("blk-ref")) and pairp(tail(o))))

# Scan blocks b..nb-1 of a leaf candidate, threading st = (defs rules edges rets bparams pnames): instructions, non-entry
# block parameters as SSA definitions, jump/br edges as (target . args), ret operands, each non-entry block's
# parameter names, and all of them. Returns 'fail on any other terminator, a multi-value ret, an edge into entry or a
# block name defined twice (which would bind edges to the wrong parameters).
def xa_be_x64_leaf_air_blks(blks, b, nb, entry, st):
    if (b >= nb):
        return st
    else:
        blk = xa_air_v_blk_at(blks, b)
        dup = (
            al_bool((b > 0)) and
            (al_bool((xa_air_blk_name(blk) in nth(4, st))) or al_equal(xa_air_blk_name(blk), entry))
        )
        bps = (None if al_num_eq(b, 0) else xa_air_blk_params(blk))
        bnames = xa_be_x64_leaf_names(bps, None)
        defs1 = xa_be_x64_leaf_add_defs(bps, nth(0, st))
        insts = xa_air_blk_insts(blk)
        ir = (
            sym("fail")
            if al_eq(defs1, sym("fail"))
            else xa_be_x64_leaf_air_insts(insts, 0, xa_air_v_ninsts(insts), defs1, nth(1, st))
        )
        tm = xa_air_blk_term(blk)
        top = xa_air_term_op(tm)
        targs = xa_air_term_args(tm)
        bpm = (nth(4, st) if al_num_eq(b, 0) else map_put(nth(4, st), xa_air_blk_name(blk), bnames))
        pns = xa_rev_prepend(bnames, nth(5, st))
        edges = nth(2, st)
        rets = nth(3, st)
        rt = (nth(1, targs) if (al_equal(top, "br") and al_num_eq(xa_list_len(targs), 3)) else None)
        rf = (nth(2, targs) if (al_equal(top, "br") and al_num_eq(xa_list_len(targs), 3)) else None)
        rj = (head(targs) if (al_equal(top, "jump") and al_num_eq(xa_list_len(targs), 1)) else None)
        if (al_truthy(dup) or al_eq(ir, sym("fail"))):
            return sym("fail")
        elif (al_equal(top, "ret") and al_num_eq(xa_list_len(targs), 1)):
            return xa_be_x64_leaf_air_blks(blks, al_wrap((b + 1)), nb, entry, [nth(0, ir), nth(1, ir), edges, cons(head(targs), rets), bpm, pns])
        elif al_equal(top, "trap"):
            return xa_be_x64_leaf_air_blks(blks, al_wrap((b + 1)), nb, entry, [nth(0, ir), nth(1, ir), edges, rets, bpm, pns])
        elif (al_truthy(xa_be_x64_leaf_bref_p(rj)) and (not al_equal(nth(1, rj), entry))):
            return xa_be_x64_leaf_air_blks(blks, al_wrap((b + 1)), nb, entry, [nth(0, ir), nth(1, ir), cons(cons(nth(1, rj), nth(2, rj)), edges), rets, bpm, pns])
        elif (al_truthy(xa_be_x64_leaf_bref_p(rt)) and
            al_truthy(xa_be_x64_leaf_bref_p(rf)) and
            (not al_equal(nth(1, rt), entry)) and
            (not al_equal(nth(1, rf), entry))):
            return xa_be_x64_leaf_air_blks(blks, al_wrap((b + 1)), nb, entry, [
                nth(0, ir),
                nth(1, ir),
                cons(cons(nth(1, rt), nth(2, rt)), cons(cons(nth(1, rf), nth(2, rf)), edges)),
                rets,
                bpm,
                pns
            ])
        else:
            return sym("fail")

# Prepend each argument operand of one edge onto the source list of the target parameter at the same position.
def xa_be_x64_leaf_zip_srcs(pnames, args, srcs):
    if ((pnames is None) or (args is None)):
        return srcs
    else:
        return xa_be_x64_leaf_zip_srcs(tail(pnames), tail(args), map_put(srcs, head(pnames), cons(head(args), srcs.get(head(pnames)))))

# Collect the incoming operands of every non-entry block parameter from edges (target . args) into srcs
# (param -> operands); 'fail on an unknown target block or an argument-count mismatch.
def xa_be_x64_leaf_edge_srcs(edges, bpm, srcs):
    if (edges is None):
        return srcs
    else:
        e = head(edges)
        pnames = bpm.get(head(e))
        if ((head(e) in bpm) and al_num_eq(xa_list_len(pnames), xa_list_len(tail(e)))):
            return xa_be_x64_leaf_edge_srcs(tail(edges), bpm, xa_be_x64_leaf_zip_srcs(pnames, tail(e), srcs))
        else:
            return sym("fail")

# Prepend the rule (param . incoming operands) of every non-entry block parameter some edge reaches onto rules
# (a parameter with no incoming edge is never assumed to hold a fixnum).
def xa_be_x64_leaf_bparam_rules(pnames, srcs, rules):
    if (pnames is None):
        return rules
    else:
        ss = srcs.get(head(pnames))
        return xa_be_x64_leaf_bparam_rules(tail(pnames), srcs, (rules if (ss is None) else cons(cons(head(pnames), ss), rules)))

# Seed the rules with (param) for every Alien parameter whose FFI type the leaf entry tags as a fixnum.
def xa_be_x64_leaf_param_rules(fps, params, rules):
    if ((fps is None) or (params is None)):
        return rules
    else:
        return xa_be_x64_leaf_param_rules(tail(fps), tail(params), (
            cons(cons(xa_air_v_param_name(head(fps)), None), rules)
            if al_truthy(xa_be_x64_leaf_int_fty_p(xa_be_x64_param_fty(head(params))))
            else rules
        ))

# Report whether AIR-L operand o is a tagged fixnum val under the candidate map fm (SSA name -> t). An (i n) immediate
# is a raw i64 word, never a tagged val, so only SSA names count.
def xa_be_x64_leaf_fix_opnd_p(o, fm):
    return (pairp(o) and (al_eq(head(o), sym("var")) and al_bool((not (fm.get(nth(1, o)) is None)))))

# Report whether every operand of os is a tagged fixnum under fm.
def xa_be_x64_leaf_all_fix_p(os, fm):
    if (os is None):
        return True
    elif al_truthy(xa_be_x64_leaf_fix_opnd_p(head(os), fm)):
        return xa_be_x64_leaf_all_fix_p(tail(os), fm)
    else:
        return None

# Seed the candidate map with every rule head.
def xa_be_x64_leaf_fm_init(rules, fm):
    if (rules is None):
        return fm
    else:
        return xa_be_x64_leaf_fm_init(tail(rules), map_put(fm, head(head(rules)), True))

# One refinement sweep: drop every candidate that has a source operand which is not a fixnum under fm, returning
# (fm . changed-p).
def xa_be_x64_leaf_fm_sweep(rules, fm, changed):
    if (rules is None):
        return cons(fm, changed)
    else:
        r = head(rules)
        if (al_truthy(fm.get(head(r))) and (not al_truthy(xa_be_x64_leaf_all_fix_p(tail(r), fm)))):
            return xa_be_x64_leaf_fm_sweep(tail(rules), map_put(fm, head(r), None), True)
        else:
            return xa_be_x64_leaf_fm_sweep(tail(rules), fm, changed)

# Sweep to the greatest fixpoint: each surviving name is a tagged argument, an l.fix.word or in-range integer h.const
# result, or defined only from surviving names, so by induction over SSA execution it holds a tagged fixnum on every
# run. 'fail if fuel runs out.
def xa_be_x64_leaf_fm_fix(rules, fm, fuel):
    r = xa_be_x64_leaf_fm_sweep(rules, fm, None)
    if (not al_truthy(tail(r))):
        return head(r)
    elif (fuel <= 0):
        return sym("fail")
    else:
        return xa_be_x64_leaf_fm_fix(rules, head(r), al_wrap((fuel - 1)))

# Report whether every parameter of ps has AIR type val.
def xa_be_x64_leaf_all_val_p(ps):
    if (ps is None):
        return True
    elif al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(head(ps)), "val")):
        return xa_be_x64_leaf_all_val_p(tail(ps))
    else:
        return None

# AIR-L half of the leaf proof for export target fn: val parameters and one val result (what the trampoline passes
# and untags), SSA, whitelisted pure scalar instructions, jump/br/ret/trap terminators, no edge back into the entry
# block, one value per ret and, for an i64/int return, a tagged fixnum at every ret. Traps stay to
# xa-be-x64-leaf-clone-ir, which must prove each one unreachable.
def xa_be_x64_leaf_air_ok_p(fn, params, ret_ty):
    fps = xa_air_fn_params(fn)
    rets = xa_air_fn_rets(fn)
    blks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blks)
    b0 = (xa_air_v_blk_at(blks, 0) if (nb > 0) else None)
    defs0 = xa_be_x64_leaf_add_defs(fps, {})
    st = (
        sym("fail")
        if ((b0 is None) or
            al_eq(defs0, sym("fail")) or
            (not al_truthy(xa_be_x64_leaf_all_val_p(fps))) or
            (not (pairp(rets) and (tail(rets) is None) and al_truthy(xa_air_v_type_is_p(head(rets), "val")))) or
            (not al_num_eq(xa_list_len(fps), xa_list_len(params))) or
            (not al_equal(xa_be_x64_leaf_names(xa_air_blk_params(b0), None), xa_be_x64_leaf_names(fps, None))))
        else xa_be_x64_leaf_air_blks(blks, 0, nb, xa_air_blk_name(b0), [defs0, xa_be_x64_leaf_param_rules(fps, params, None), None, None, {}, None])
    )
    srcs = (
        sym("fail")
        if al_eq(st, sym("fail"))
        else xa_be_x64_leaf_edge_srcs(nth(2, st), nth(4, st), {})
    )
    rules = (
        None
        if al_eq(srcs, sym("fail"))
        else xa_be_x64_leaf_bparam_rules(nth(5, st), srcs, nth(1, st))
    )
    fm = (
        sym("fail")
        if al_eq(srcs, sym("fail"))
        else xa_be_x64_leaf_fm_fix(rules, xa_be_x64_leaf_fm_init(rules, {}), al_wrap((xa_list_len(rules) + 1)))
    )
    if al_eq(fm, sym("fail")):
        return None
    elif (al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")):
        return xa_be_x64_leaf_all_fix_p(nth(3, st), fm)
    else:
        return True

# Report whether r is a caller-saved GPR a leaf clone may touch: SysV rax/rcx/rdx/rsi/rdi/r8..r11, or Win64
# rax/rcx/rdx/r8..r11 (rdi and rsi are callee-saved on Win64 and strictly forbidden there).
def xa_be_x64_leaf_reg_ok_p_win(r, win64_p):
    return (
        numberp(r) and
        (
            (al_bool((r >= 0)) and al_bool((r <= 2))) or
            (
                (al_bool((not al_truthy(win64_p))) and (al_bool(al_num_eq(r, 6)) or al_bool(al_num_eq(r, 7)))) or
                (al_bool((r >= 8)) and al_bool((r <= 11)))
            )
        )
    )

# Report whether r is a SysV caller-saved scratch GPR.
def xa_be_x64_leaf_reg_ok_p(r):
    return xa_be_x64_leaf_reg_ok_p_win(r, None)

# Report whether x is a caller-saved XMM register: xmm0..xmm15 on SysV, xmm0..xmm5 only on Win64 (xmm6..15 nonvol).
def xa_be_x64_leaf_xmm_ok_p(x, win64_p):
    return (numberp(x) and (al_bool((x >= 0)) and al_bool((x <= (5 if al_truthy(win64_p) else 15)))))

# Check one clone instruction: register-only integer or scalar SSE2 ops over ABI-volatile GPRs/XMMs, the RIP-relative
# load of rt_val_t, align16 padding, ret, and branches to clone labels (keys of lm). Any store, memory load, push/pop,
# rsp/rbp/callee-saved use, call, gs:/TC access, syscall, division, AVX or external branch fails.
def xa_be_x64_leaf_mins_ok_p_opts(ins, lm, win64_p):
    op = (head(ins) if pairp(ins) else None)
    if (not numberp(op)):
        return None
    elif (al_num_eq(op, 0) or al_num_eq(op, 21) or al_num_eq(op, 51) or al_num_eq(op, 191)):
        return True
    elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
        return (stringp(nth(1, ins)) and al_bool((nth(2, ins) in lm)))
    elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
        return al_bool((nth(1, ins) in lm))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [1, 14, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163, 263])):
        return (
            xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p)
            if al_truthy(xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p))
            else None
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 67, 137, 183, 138, 207, 141])):
        return xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p)
    elif al_num_eq(op, 148):
        return (
            (
                xa_be_x64_leaf_reg_ok_p_win(nth(3, ins), win64_p)
                if al_truthy(xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p))
                else None
            )
            if al_truthy(xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p))
            else None
        )
    elif al_num_eq(op, 76):
        return (
            xa_be_x64_leaf_reg_ok_p_win(nth(3, ins), win64_p)
            if al_truthy(xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p))
            else None
        )
    elif al_num_eq(op, 140):
        return xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p)
    elif al_num_eq(op, 145):
        return (
            (
                xa_be_x64_leaf_reg_ok_p_win(nth(3, ins), win64_p)
                if al_truthy(xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p))
                else None
            )
            if al_truthy(xa_be_x64_leaf_in_p(nth(1, ins), [8, 16, 32]))
            else None
        )
    elif al_num_eq(op, 16):
        return (
            al_equal(nth(2, ins), "rt_val_t")
            if al_truthy(xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p))
            else None
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [79, 92])):
        return (
            xa_be_x64_leaf_reg_ok_p_win(nth(2, ins), win64_p)
            if al_truthy(xa_be_x64_leaf_xmm_ok_p(nth(1, ins), win64_p))
            else None
        )
    elif al_num_eq(op, 80):
        return (
            xa_be_x64_leaf_xmm_ok_p(nth(2, ins), win64_p)
            if al_truthy(xa_be_x64_leaf_reg_ok_p_win(nth(1, ins), win64_p))
            else None
        )
    elif al_truthy(xa_be_x64_leaf_in_p(op, [83, 86, 87, 88, 89, 90, 91, 94, 152, 168, 184, 185, 195])):
        return (
            xa_be_x64_leaf_xmm_ok_p(nth(2, ins), win64_p)
            if al_truthy(xa_be_x64_leaf_xmm_ok_p(nth(1, ins), win64_p))
            else None
        )
    else:
        return None

# Check one SysV clone instruction against the register-only allowlist.
def xa_be_x64_leaf_mins_ok_p(ins, lm):
    return xa_be_x64_leaf_mins_ok_p_opts(ins, lm, None)

# Report whether IR instruction ins reads the flags (jcc, cmovcc, setcc, adc, sbb).
def xa_be_x64_leaf_flags_use_p(ins):
    return (xa_be_x64_leaf_in_p(head(ins), [5, 6, 29, 30, 76, 140]) if pairp(ins) else None)

# Return the reader-visible flags (CF PF ZF SF OF; AF is read only by LAHF/PUSHF, which no clone holds).
def xa_be_x64_leaf_all_flags():
    return ["cf", "pf", "zf", "sf", "of"]

# Return the flags clone instruction ins is architecturally guaranteed to define (SDM). A flag the op leaves
# undefined (OF after a multi-bit shift, SF/ZF/PF after imul, all but ZF after bsf/bsr) or unaffected (shift by a
# masked count of 0, any shift by cl, rotates' SF/ZF/PF) is not defined and may still hold its earlier value.
def xa_be_x64_leaf_flags_def(ins):
    op = head(ins)
    if al_truthy(xa_be_x64_leaf_in_p(op, [10, 11, 12, 13, 22, 23, 24, 25, 26, 27, 28, 31, 32, 33, 61, 69, 91, 163])):
        return xa_be_x64_leaf_all_flags()
    elif al_num_eq(op, 263):
        return ["cf", "of", "sf", "af", "pf"]
    elif (al_truthy(xa_be_x64_leaf_in_p(op, [34, 35, 36])) and numberp(nth(2, ins))):
        c = (nth(2, ins) & 63)
        if al_num_eq(c, 0):
            return None
        elif al_num_eq(c, 1):
            return xa_be_x64_leaf_all_flags()
        else:
            return ["cf", "pf", "zf", "sf"]
    elif al_truthy(xa_be_x64_leaf_in_p(op, [37, 77])):
        return ["cf", "of"]
    elif al_truthy(xa_be_x64_leaf_in_p(op, [78, 139])):
        return ["zf"]
    elif ((al_equal(op, 137) or al_equal(op, 183)) and numberp(nth(2, ins))):
        c = (nth(2, ins) & (31 if al_equal(op, 137) else 63))
        if al_num_eq(c, 0):
            return None
        elif al_num_eq(c, 1):
            return ["cf", "of"]
        else:
            return ["cf"]
    else:
        return None

# Return the elements of xs that are not in ys.
def xa_be_x64_leaf_minus(xs, ys, acc):
    if (xs is None):
        return reverse(acc)
    elif al_truthy(xa_be_x64_leaf_in_p(head(xs), ys)):
        return xa_be_x64_leaf_minus(tail(xs), ys, acc)
    else:
        return xa_be_x64_leaf_minus(tail(xs), ys, cons(head(xs), acc))

# Map each label of a body to the instructions that follow it, where a jump to it continues.
def xa_be_x64_leaf_label_tails(xs, m):
    if (xs is None):
        return m
    elif (pairp(head(xs)) and al_equal(head(head(xs)), 0)):
        return xa_be_x64_leaf_label_tails(tail(xs), map_put(m, nth(1, head(xs)), tail(xs)))
    else:
        return xa_be_x64_leaf_label_tails(tail(xs), m)

# Report whether the flags a dropped check left (live) are dead at the head of xs. Walk the one path execution takes
# (fall through labels, follow jmp via tails, never revisit a label in seen), clearing each flag an instruction is
# guaranteed to define; succeed once none is left or at ret. A flags reader first (every jcc is one, so the path
# never forks), a jump outside the body or revisit, an unmodelled op or the end of the body fails.
def xa_be_x64_leaf_flags_dead_p(xs, live, tails, seen):
    if (live is None):
        return True
    elif ((xs is None) or (not pairp(head(xs)))):
        return None
    elif al_equal(head(head(xs)), 21):
        return True
    elif al_equal(head(head(xs)), 0):
        if (nth(1, head(xs)) in seen):
            return None
        else:
            return xa_be_x64_leaf_flags_dead_p(tail(xs), live, tails, map_put(seen, nth(1, head(xs)), True))
    elif al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [7, 8])):
        if ((not (nth(1, head(xs)) in tails)) or (nth(1, head(xs)) in seen)):
            return None
        else:
            return xa_be_x64_leaf_flags_dead_p(tails.get(nth(1, head(xs))), live, tails, map_put(seen, nth(1, head(xs)), True))
    elif al_truthy(xa_be_x64_leaf_flags_use_p(head(xs))):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(head(head(xs)), [
        1,
        4,
        10,
        11,
        12,
        13,
        14,
        16,
        22,
        23,
        24,
        25,
        26,
        27,
        28,
        263,
        31,
        32,
        33,
        34,
        35,
        36,
        37,
        51,
        191,
        56,
        57,
        58,
        61,
        62,
        67,
        69,
        77,
        78,
        79,
        80,
        83,
        86,
        87,
        88,
        89,
        90,
        91,
        92,
        94,
        152,
        168,
        184,
        185,
        189,
        195,
        137,
        183,
        138,
        207,
        139,
        141,
        145,
        148,
        163
    ])):
        return xa_be_x64_leaf_flags_dead_p(tail(xs), xa_be_x64_leaf_minus(live, xa_be_x64_leaf_flags_def(head(xs)), None), tails, seen)
    else:
        return None

# Report whether clone instruction ins may read register r: sources of moves, loads, stores, lea, movsx, mul/div;
# every register operand of read-modify-write ALU ops, cmov and setcc; rcx for shifts by cl; implicit return regs
# (rax/rcx/rdx/r8) on ret (op 21). Unknown opcodes fail closed (return t).
def xa_be_x64_leaf_reads_reg_p(ins, r):
    op = (head(ins) if pairp(ins) else None)
    if (not numberp(op)):
        return True
    elif al_equal(op, 21):
        return xa_be_x64_leaf_in_p(r, [0, 1, 2, 8])
    elif al_truthy(xa_be_x64_leaf_in_p(op, [
        0,
        4,
        5,
        6,
        7,
        8,
        16,
        51,
        80,
        83,
        86,
        87,
        88,
        89,
        90,
        91,
        94,
        116,
        117,
        152,
        168,
        184,
        185,
        191,
        195
    ])):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(op, [1, 2, 14, 38, 56, 77, 79, 92, 95, 114, 135, 143, 245, 261])):
        return al_equal(nth(2, ins), r)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [3, 39, 136, 144])):
        return (al_equal(nth(1, ins), r) or al_equal(nth(3, ins), r))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [96, 115, 142])):
        return al_equal(nth(1, ins), r)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [40, 42, 44, 120, 148, 187, 196, 197, 246, 247])):
        return (al_equal(nth(2, ins), r) or al_equal(nth(3, ins), r))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [41, 43, 45, 188, 248])):
        return (al_equal(nth(1, ins), r) or (al_equal(nth(2, ins), r) or al_equal(nth(3, ins), r)))
    elif al_equal(op, 52):
        return al_equal(r, 0)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [63, 64])):
        return (al_equal(nth(1, ins), r) or al_equal(r, 0))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [65, 66])):
        return (al_equal(nth(1, ins), r) or (al_equal(r, 0) or al_equal(r, 2)))
    elif al_equal(op, 145):
        return al_equal(nth(3, ins), r)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [76, 140])):
        return xa_be_x64_leaf_in_p(r, tail(tail(ins)))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [57, 58, 67])):
        return (al_equal(nth(1, ins), r) or al_equal(r, 1))
    elif al_truthy(xa_be_x64_leaf_in_p(op, [10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 61, 62, 137, 183, 138, 207, 141])):
        return al_equal(nth(1, ins), r)
    elif al_truthy(xa_be_x64_leaf_in_p(op, [22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 69, 78, 139, 163, 189, 263])):
        return (al_equal(nth(1, ins), r) or al_equal(nth(2, ins), r))
    else:
        return True

# Report whether any instruction of xs may read register r.
def xa_be_x64_leaf_any_reads_p(xs, r):
    if (xs is None):
        return None
    elif (pairp(head(xs)) and al_truthy(xa_be_x64_leaf_reads_reg_p(head(xs), r))):
        return True
    else:
        return xa_be_x64_leaf_any_reads_p(tail(xs), r)

# Report whether xs starts with the entry stack-overflow guard mov r11, gs:[504]; cmp rsp, r11; jbe rt_sb_stack_err.
def xa_be_x64_leaf_stack_chk_p(xs):
    return (
        pairp(xs) and
        (
            pairp(tail(xs)) and
            (
                pairp(tail(tail(xs))) and
                (
                    al_equal(head(xs), [70, 11, 504]) and
                    (al_equal(nth(1, xs), [22, 4, 11]) and al_equal(nth(2, xs), [5, "be", "rt_sb_stack_err"]))
                )
            )
        )
    )

# Report whether xs starts with a fixnum tag check test r, 7; jne L of a register in fixr: its low 3 bits are known
# zero, so the branch is never taken.
def xa_be_x64_leaf_tag_chk_p(xs, fixr):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    al_equal(nth(1, nth(1, xs)), "ne")
                                    if al_truthy(xa_be_x64_leaf_in_p(head(nth(1, xs)), [5, 6]))
                                    else None
                                )
                                if al_truthy(xa_be_x64_leaf_in_p(nth(1, head(xs)), fixr))
                                else None
                            )
                            if al_equal(nth(2, head(xs)), 7)
                            else None
                        )
                        if al_equal(head(head(xs)), 13)
                        else None
                    )
                    if pairp(nth(1, xs))
                    else None
                )
                if pairp(head(xs))
                else None
            )
            if pairp(tail(xs))
            else None
        )
        if pairp(xs)
        else None
    )

# Remove register r from the register list xs.
def xa_be_x64_leaf_drop_reg(r, xs, acc):
    if (xs is None):
        return acc
    elif al_equal(head(xs), r):
        return xa_be_x64_leaf_drop_reg(r, tail(xs), acc)
    else:
        return xa_be_x64_leaf_drop_reg(r, tail(xs), cons(head(xs), acc))

# Drop the provably dead checks from the straight-line head of a clone body (before its first label or any other
# instruction): the stack guard only at function entry, before any kept instruction (the clone never touches the
# stack), and tag checks of registers in fixr. A dropped check needs its flags dead (xa-be-x64-leaf-flags-dead-p over
# the body's label tails). Register copies are kept and update fixr. Returns (stack-guard-dropped-p . body), or 'fail.
def xa_be_x64_leaf_strip_head(xs, fixr, acc, sd, tails):
    if ((acc is None) and al_truthy(xa_be_x64_leaf_stack_chk_p(xs))):
        rest = tail(tail(tail(xs)))
        if al_truthy(xa_be_x64_leaf_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, {})):
            return xa_be_x64_leaf_strip_head(rest, xa_be_x64_leaf_drop_reg(11, fixr, None), acc, True, tails)
        else:
            return sym("fail")
    elif al_truthy(xa_be_x64_leaf_tag_chk_p(xs, fixr)):
        rest = tail(tail(xs))
        if al_truthy(xa_be_x64_leaf_flags_dead_p(rest, xa_be_x64_leaf_all_flags(), tails, {})):
            return xa_be_x64_leaf_strip_head(rest, fixr, acc, sd, tails)
        else:
            return sym("fail")
    elif (pairp(xs) and pairp(head(xs)) and al_equal(head(head(xs)), 1)):
        fx2 = xa_be_x64_leaf_drop_reg(nth(1, head(xs)), fixr, None)
        return xa_be_x64_leaf_strip_head(tail(xs), (cons(nth(1, head(xs)), fx2) if al_truthy(xa_be_x64_leaf_in_p(nth(2, head(xs)), fixr)) else fx2), cons(head(xs), acc), sd, tails)
    else:
        return cons(sd, xa_rev_prepend(acc, xs))

# Remove zero-byte `-g` DWARF statement labels `(0 "xdbg_*")` before cloning so `-g` and non-`-g` produce
# byte-identical `.text`; any branch to a stripped label fails closed in `xa-be-x64-leaf-reach`.
def xa_be_x64_leaf_strip_dbg(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif (pairp(head(xs)) and
        al_equal(head(head(xs)), 0) and
        stringp(nth(1, head(xs))) and
        (al_len(nth(1, head(xs))) >= 5) and
        al_truthy(string_eq_at(nth(1, head(xs)), 0, "xdbg_"))):
        return xa_be_x64_leaf_strip_dbg(tail(xs), acc)
    else:
        return xa_be_x64_leaf_strip_dbg(tail(xs), cons(head(xs), acc))

# Remove every `mov qword gs:[224], 0` multi-value-count reset (TC state the C caller never reads).
def xa_be_x64_leaf_strip_gs224(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), [150, 224, 0]):
        return xa_be_x64_leaf_strip_gs224(tail(xs), acc)
    else:
        return xa_be_x64_leaf_strip_gs224(tail(xs), cons(head(xs), acc))

# Map every internal label of a function body to its clone label pfx<label>; 'fail on a nil label, a second
# definition of the entry label flbl, or a duplicate, judged on the emitted label string (used) so an integer label 9
# and a string label "9" can never share one clone label.
def xa_be_x64_leaf_label_map(xs, flbl, pfx, lm, used):
    if (xs is None):
        return lm
    elif (pairp(head(xs)) and al_equal(head(head(xs)), 0)):
        l = nth(1, head(xs))
        nl = ("" if (l is None) else (pfx + str(l)))
        if ((l is None) or al_equal(l, flbl) or (l in lm) or (nl in used)):
            return sym("fail")
        else:
            return xa_be_x64_leaf_label_map(tail(xs), flbl, pfx, map_put(lm, l, nl), map_put(used, nl, True))
    else:
        return xa_be_x64_leaf_label_map(tail(xs), flbl, pfx, lm, used)

# Report whether a non-label instruction of xs names label l (a branch, call or address of the function entry).
def xa_be_x64_leaf_refs_p(xs, l):
    if (xs is None):
        return None
    elif (pairp(head(xs)) and
        (not al_equal(head(head(xs)), 0)) and
        al_truthy(xa_be_x64_leaf_in_p(l, tail(head(xs))))):
        return True
    else:
        return xa_be_x64_leaf_refs_p(tail(xs), l)

# Split a body into layout-ordered blocks (label . instructions); the first block is labelled cur.
def xa_be_x64_leaf_split(xs, cur, insts, blks):
    if (xs is None):
        return reverse(cons(cons(cur, reverse(insts)), blks))
    elif (pairp(head(xs)) and al_equal(head(head(xs)), 0)):
        return xa_be_x64_leaf_split(tail(xs), nth(1, head(xs)), None, cons(cons(cur, reverse(insts)), blks))
    else:
        return xa_be_x64_leaf_split(tail(xs), cur, cons(head(xs), insts), blks)

# Index blocks by label: label -> instructions.
def xa_be_x64_leaf_blk_map(blks, bm):
    if (blks is None):
        return bm
    else:
        return xa_be_x64_leaf_blk_map(tail(blks), map_put(bm, head(head(blks)), tail(head(blks))))

# Map each block label to the label of the next block in layout order (its fallthrough successor).
def xa_be_x64_leaf_next_map(blks, nm):
    if ((blks is None) or (tail(blks) is None)):
        return nm
    else:
        return xa_be_x64_leaf_next_map(tail(blks), map_put(nm, head(head(blks)), head(head(tail(blks)))))

# Scan one block up to its first ret/jmp, returning (successor labels . falls-through-p), or 'fail on a branch to a
# label outside the clone (lm).
def xa_be_x64_leaf_blk_succs(xs, lm, acc):
    if (xs is None):
        return cons(acc, True)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if al_equal(op, 21):
            return cons(acc, None)
        elif (al_equal(op, 7) or al_equal(op, 8)):
            if (nth(1, ins) in lm):
                return cons(cons(nth(1, ins), acc), None)
            else:
                return sym("fail")
        elif (al_equal(op, 5) or al_equal(op, 6)):
            if (nth(2, ins) in lm):
                return xa_be_x64_leaf_blk_succs(tail(xs), lm, cons(nth(2, ins), acc))
            else:
                return sym("fail")
        else:
            return xa_be_x64_leaf_blk_succs(tail(xs), lm, acc)

# Mark every block reachable from the worklist wl in seen, following branches and fallthrough (nxt); 'fail when a
# reachable block falls off the end of the function or branches outside the clone.
def xa_be_x64_leaf_reach(wl, bm, nxt, lm, seen):
    if (wl is None):
        return seen
    elif al_truthy(seen.get(head(wl))):
        return xa_be_x64_leaf_reach(tail(wl), bm, nxt, lm, seen)
    else:
        sr = xa_be_x64_leaf_blk_succs(bm.get(head(wl)), lm, None)
        if al_eq(sr, sym("fail")):
            return sym("fail")
        elif (al_truthy(tail(sr)) and (not (head(wl) in nxt))):
            return sym("fail")
        else:
            return xa_be_x64_leaf_reach(xa_rev_prepend(head(sr), (cons(nxt.get(head(wl)), tail(wl)) if al_truthy(tail(sr)) else tail(wl))), bm, nxt, lm, map_put(seen, head(wl), True))

# Return the C return conversion placed before each clone ret: untag an i64/int fixnum (sar rax, 3) or map a bool to
# 0/1 (cmp rax, nil; setne al; movzx eax, al) exactly as the general trampoline unmarshals; void needs none.
def xa_be_x64_leaf_ret_conv(ret_ty):
    if (al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")):
        return [[36, 0, 3]]
    elif al_equal(ret_ty, "bool"):
        return [[10, 0, 7], [140, "ne", 0], [141, 0]]
    else:
        return None

# Copy one reachable block's instructions onto the reversed clone acc up to its first ret or jmp (later ones are dead;
# align16 padding is kept), renaming branch targets through lm with short branches widened to rel32 and conv placed
# before each ret. Returns 'fail when an instruction fails xa-be-x64-leaf-mins-ok-p-opts.
def xa_be_x64_leaf_emit_insts(xs, lm, conv, dead, win64_p, acc):
    if (xs is None):
        return acc
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else None)
        if al_truthy(dead):
            return xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, True, win64_p, (cons(ins, acc) if (al_equal(ins, [51]) or al_equal(ins, [191])) else acc))
        elif (not al_truthy(xa_be_x64_leaf_mins_ok_p_opts(ins, lm, win64_p))):
            return sym("fail")
        elif al_equal(op, 21):
            acc1 = (
                (
                    lambda prev:
                        (acc if (al_equal(prev, [27, 0, 0]) or al_equal(prev, [163, 0, 0])) else (cons([4, 0, al_div(nth(2, prev), 8)], tail(acc)) if (pairp(prev) and
                            al_equal(head(prev), 4) and
                            al_equal(nth(1, prev), 0) and
                            numberp(nth(2, prev)) and
                            al_num_eq((nth(2, prev) & 7), 0)) else xa_rev_prepend(conv, acc)))
                )(head(acc))
                if (al_equal(conv, [[36, 0, 3]]) and pairp(acc))
                else xa_rev_prepend(conv, acc)
            )
            return xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, True, win64_p, cons(ins, acc1))
        elif (al_equal(op, 7) or al_equal(op, 8)):
            return xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, True, win64_p, cons([7, lm.get(nth(1, ins))], acc))
        elif (al_equal(op, 5) or al_equal(op, 6)):
            return xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, None, win64_p, cons([5, nth(1, ins), lm.get(nth(2, ins))], acc))
        else:
            return xa_be_x64_leaf_emit_insts(tail(xs), lm, conv, None, win64_p, cons(ins, acc))

# Emit the reachable blocks of blks (layout order) onto the reversed clone acc under their clone labels (lm also maps
# the entry to the clone entry label); 'fail on a whitelist failure.
def xa_be_x64_leaf_emit_blks(blks, seen, lm, conv, win64_p, acc):
    if (blks is None):
        return acc
    elif (seen.get(head(head(blks))) is None):
        return xa_be_x64_leaf_emit_blks(tail(blks), seen, lm, conv, win64_p, acc)
    else:
        r = xa_be_x64_leaf_emit_insts(tail(head(blks)), lm, conv, None, win64_p, cons([0, lm.get(head(head(blks)))], acc))
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_x64_leaf_emit_blks(tail(blks), seen, lm, conv, win64_p, r)

# Report whether the reversed clone racc ends (past trailing align16 padding) in a ret or jmp, so it can never run
# into the general trampoline laid out after it.
def xa_be_x64_leaf_ends_p(racc):
    if (racc is None):
        return None
    elif (al_equal(head(racc), [51]) or al_equal(head(racc), [191])):
        return xa_be_x64_leaf_ends_p(tail(racc))
    else:
        return (pairp(head(racc)) and (al_equal(head(head(racc)), 21) or al_equal(head(head(racc)), 7)))

# Machine-level half of the leaf proof with Win64 volatile-register enforcement when `win64-p` is set.
def xa_be_x64_leaf_clone_ir_opts(u_ir, flbl, leaf_lbl, pfx, fixr, ret_ty, win64_p):
    ir = xa_norm_insts(u_ir)
    body0 = (
        xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(tail(ir), None), None)
        if (pairp(ir) and al_equal(head(ir), [0, flbl]))
        else sym("fail")
    )
    lm = (
        sym("fail")
        if al_eq(body0, sym("fail"))
        else xa_be_x64_leaf_label_map(body0, flbl, pfx, {}, {})
    )
    sh = (
        sym("fail")
        if (al_eq(lm, sym("fail")) or al_truthy(xa_be_x64_leaf_refs_p(body0, flbl)))
        else xa_be_x64_leaf_strip_head(body0, fixr, None, None, xa_be_x64_leaf_label_tails(body0, {}))
    )
    body = (sym("fail") if al_eq(sh, sym("fail")) else tail(sh))
    blks = (None if al_eq(body, sym("fail")) else xa_be_x64_leaf_split(body, flbl, None, None))
    seen = (
        sym("fail")
        if al_eq(body, sym("fail"))
        else xa_be_x64_leaf_reach([flbl], xa_be_x64_leaf_blk_map(blks, {}), xa_be_x64_leaf_next_map(blks, {}), lm, {})
    )
    r = (
        sym("fail")
        if al_eq(seen, sym("fail"))
        else xa_be_x64_leaf_emit_blks(blks, seen, map_put(lm, flbl, leaf_lbl), xa_be_x64_leaf_ret_conv(ret_ty), win64_p, None)
    )
    fwd = (None if al_eq(r, sym("fail")) else reverse(r))
    if ((not al_eq(r, sym("fail"))) and
        al_truthy(xa_be_x64_leaf_ends_p(r)) and
        ((not al_truthy(head(sh))) or
            al_truthy(xa_be_x64_leaf_r11_dead_p(fwd, 11, xa_be_x64_leaf_label_tails(fwd, {}), {})))):
        return fwd
    else:
        return None

# SysV wrapper for `xa-be-x64-leaf-clone-ir-opts`.
def xa_be_x64_leaf_clone_ir(u_ir, flbl, leaf_lbl, pfx, fixr, ret_ty):
    return xa_be_x64_leaf_clone_ir_opts(u_ir, flbl, leaf_lbl, pfx, fixr, ret_ty, None)

# Emit a SysV x86-64 --lib export-c trampoline with explicit `:on-error` sentinel that tries the leaf path first.
def xa_be_x64_emit_export_c_tramp_leaf_err(c_sym, alien_fn, params, ret_ty, on_err, clone):
    return xa_be_x64_leaf_emit_tramp_td(c_sym, alien_fn, params, ret_ty, on_err, clone, None)

# Emit a SysV x86-64 --lib export-c leaf-entry trampoline with default zero error sentinel.
def xa_be_x64_emit_export_c_tramp_leaf(c_sym, alien_fn, params, ret_ty, clone):
    return xa_be_x64_emit_export_c_tramp_leaf_err(c_sym, alien_fn, params, ret_ty, 0, clone)

# Report whether target descriptor td takes the leaf entry: all x86-64 --lib targets (Linux SysV, Android tc-r15, Win64).
def xa_be_x64_leaf_target_p(td):
    return (True if (td is None) else xa_tgt_x64_p(td))

# Leading entry label of compiled x86-64 IR list `ir` (skipping any leading alignment directives before `(0 lbl)`).
def xa_be_x64_leaf_first_lbl(ir):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_equal(head(head(ir)), 0) and stringp(nth(1, head(ir)))):
        return nth(1, head(ir))
    elif (pairp(head(ir)) and al_truthy(xa_be_x64_leaf_in_p(head(head(ir)), [50, 51, 191]))):
        return xa_be_x64_leaf_first_lbl(tail(ir))
    else:
        return None

# Index compiled user function IR lists by entry label, pairing each with its AIR-L function: label -> (fn . ir).
def xa_be_x64_leaf_index(funcs, irs, m):
    if ((funcs is None) or (irs is None)):
        return m
    else:
        ir = head(irs)
        lbl = xa_be_x64_leaf_first_lbl(ir)
        return xa_be_x64_leaf_index(tail(funcs), tail(irs), (map_put(m, lbl, cons(head(funcs), ir)) if stringp(lbl) else m))

# Tail-recursively emit each export's trampoline, emitting shared cold TC/gs helpers only when at least one declined
# export actually references them (`used-out-p`).
def xa_be_x64_emit_export_c_tramps_loop_opt(exps, lib_pfx, td, fn_lbl_map, idx, out_p, acc):
    return xa_be_x64_emit_export_c_tramps_loop_opt2(exps, lib_pfx, td, fn_lbl_map, idx, out_p, None, acc)

def xa_be_x64_emit_export_c_tramps_loop_opt2(exps, lib_pfx, td, fn_lbl_map, idx, out_p, used_out_p, acc):
    if (exps is None):
        base = xa_obj_flatten_irs_rev(reverse(acc), None)
        if (al_truthy(out_p) and al_truthy(used_out_p)):
            return xa_append_fast(
                base,
                xa_be_x64_tramp_shared_helpers((xa_tgt_tc_r15_p(td) if (not (td is None)) else None))
            )
        else:
            return base
    else:
        d = head(exps)
        flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map)
        lir = (None if (idx is None) else xa_ffi_cstr_leaf_or_scalar(d, flbl, fn_lbl_map, idx, td))
        tir = (
            xa_be_x64_emit_export_c_tramp_lbl_td_opt(d, lib_pfx, flbl, td, out_p)
            if (lir is None)
            else lir
        )
        return xa_be_x64_emit_export_c_tramps_loop_opt2(tail(exps), lib_pfx, td, fn_lbl_map, idx, out_p, (used_out_p if al_truthy(used_out_p) else al_bool((lir is None))), cons(tir, acc))

# Legacy wrapper for `xa-be-x64-emit-export-c-tramps-loop-opt`.
def xa_be_x64_emit_export_c_tramps_loop(exps, lib_pfx, td, fn_lbl_map, idx, acc):
    return xa_be_x64_emit_export_c_tramps_loop_opt(exps, lib_pfx, td, fn_lbl_map, idx, None, acc)

# Emit the export-c trampolines of an x86-64 relocatable object for target td: on x86-64 Linux --lib objects every
# qualifying export gets the TC-free leaf entry in front of its general trampoline, and non-Win64 objects share
# outlined cold TC save/restore and `gs:` restore helpers across exports.
def xa_be_x64_emit_export_c_tramps_td_data(exps, lib_pfx, td, fn_lbl_map, lib_p, funcs, irs, mod_data):
    out_p = (pairp(exps) and al_bool((not ((not (td is None)) and al_truthy(xa_tgt_win64_abi_p(td))))))
    idx0 = (
        xa_be_x64_leaf_index(funcs, irs, {})
        if (al_truthy(lib_p) and al_truthy(xa_be_x64_leaf_target_p(td)))
        else None
    )
    md = (xa_be_leaf_mod_data_pack(mod_data) if (al_truthy(idx0) and pairp(mod_data)) else None)
    idx = (map_put(idx0, sym("xa-leaf-mod-data"), md) if (al_truthy(idx0) and al_truthy(md)) else idx0)
    return xa_be_x64_emit_export_c_tramps_loop_opt(exps, lib_pfx, td, fn_lbl_map, idx, out_p, None)

def xa_be_x64_emit_export_c_tramps_td(exps, lib_pfx, td, fn_lbl_map, lib_p, funcs, irs):
    return xa_be_x64_emit_export_c_tramps_td_data(exps, lib_pfx, td, fn_lbl_map, lib_p, funcs, irs, None)

# Run the machine-level leaf clone of the self-test function "f" (clone label .Lleaf_t) with tagged registers fixr.
def xa_be_x64_leaf_st_clone(ir, fixr, ret_ty):
    return xa_be_x64_leaf_clone_ir(ir, "f", ".Lleaf_t", ".Llf_t_", fixr, ret_ty)

# Run the AIR-L leaf proof on the first function of AIR module text src for FFI params and return type ret-ty.
def xa_be_x64_leaf_st_air(src, params, ret_ty):
    pr = xa_air_parse_str(src)
    if al_truthy(xa_air_err_p(pr)):
        raise RuntimeError(("xa-be-x64-leaf-selftest: AIR parse failed: " + str(tail(pr))))
    else:
        return xa_be_x64_leaf_air_ok_p(head(xa_air_mod_funcs(tail(pr))), params, ret_ty)

# Self-test machine IR: the entry fixnum tag check of rdi, the body mid, then the cold trap block it guards.
def xa_be_x64_leaf_st_ir(mid):
    return xa_append_fast(
        [[0, "f"], [13, 7, 7], [5, "ne", 9]],
        xa_append_fast(
            mid,
            [
                [0, 9],
                [1, 6, 7],
                [70, 11, 504],
                [22, 4, 11],
                [5, "be", "rt_sb_stack_err"],
                [18, 5],
                [1, 5, 4],
                [9, "rt_err_i64_val"],
                [75]
            ]
        )
    )

# Self-test AIR-L text: a two-parameter counted loop whose header parameters come from entry-args and step-tail.
def xa_be_x64_leaf_st_loop_src(step_tail, entry_args):
    return ("(air-module m (func f ((n val) (a val)) -> (val) (block entry ((n val) (a val)) (jump hd " + (entry_args + (")) (block hd ((bn val) (ba val)) (= (w i64) (l.val.bits bn)) (= (c b1) (l.le w (i 0))) (br c done step))" + (" (block step () (= (w2 i64) (l.sub w (i 8))) (= (n2 val) (l.fix.word w2)) " + (step_tail + ") (block done () (ret ba))))")))))

# Self-test AIR-L function record defining w twice (the AIR parser already rejects that text, so build it directly).
def xa_be_x64_leaf_st_redef_fn():
    return xa_air_mk_fn(
        "f",
        [["x", "val", None]],
        ["val"],
        0,
        0,
        [
            xa_air_mk_blk(
                0,
                "entry",
                [["x", "val", None]],
                [
                    xa_air_mk_inst([["w", "i64"]], "l.val.bits", [[sym("var"), "x"]], None, None, None),
                    xa_air_mk_inst([["w", "i64"]], "l.add", [[sym("var"), "w"], [sym("imm-i"), 8]], None, None, None),
                    xa_air_mk_inst([["v", "val"]], "l.fix.word", [[sym("var"), "w"]], None, None, None)
                ],
                xa_air_mk_term("ret", [[sym("var"), "v"]], None, None),
                None
            )
        ],
        None,
        None,
        None,
        None
    )

# Self-test AIR-L function record with two blocks named b1 (also built directly): entry jumps to b1 with its fixnum
# argument; the first b1 traps, the second takes one parameter and returns it.
def xa_be_x64_leaf_st_dup_blk_fn():
    return xa_air_mk_fn(
        "f",
        [["x", "val", None]],
        ["val"],
        0,
        0,
        [
            xa_air_mk_blk(
                0,
                "entry",
                [["x", "val", None]],
                None,
                xa_air_mk_term("jump", [[sym("blk-ref"), "b1", [[sym("var"), "x"]]]], None, None),
                None
            ),
            xa_air_mk_blk(
                1,
                "b1",
                None,
                None,
                xa_air_mk_term("trap", [[sym("imm-sym"), "i64"], [sym("var"), "x"]], None, None),
                None
            ),
            xa_air_mk_blk(
                2,
                "b1",
                [["q", "val", None]],
                None,
                xa_air_mk_term("ret", [[sym("var"), "q"]], None, None),
                None
            )
        ],
        None,
        None,
        None,
        None
    )

# Check each self-test case (name actual expected), raising on the first mismatch; returns the number checked.
def xa_be_x64_leaf_st_loop(cases, n):
    if (cases is None):
        return n
    elif al_equal(nth(1, head(cases)), nth(2, head(cases))):
        return xa_be_x64_leaf_st_loop(tail(cases), al_wrap((n + 1)))
    else:
        raise RuntimeError(("xa-be-x64-leaf-selftest: case " + (nth(0, head(cases)) + (" got " + str(nth(1, head(cases)))))))

# Built-in self-test of both leaf proofs on hand-built hostile inputs the backend never emits for real exports
# (stores, calls, gs:, callee-saved or stack registers, external or entry branches, live traps, flags a dropped check
# left that a later reader could see, a dropped stack guard's r11, colliding labels, raw immediates into val
# parameters, non-val signatures, duplicate blocks, non-fixnum returns). Returns "OK <n>" or raises.
def xa_be_x64_leaf_selftest():
    trap = [
        [0, 9],
        [1, 6, 7],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [18, 5],
        [1, 5, 4],
        [9, "rt_err_i64_val"],
        [75]
    ]
    head_2 = [[0, "f"], [13, 7, 7], [5, "ne", 9]]
    good = xa_be_x64_leaf_st_ir([[14, 0, 7, 8], [150, 224, 0], [21]])
    exp_good = [[0, ".Lleaf_t"], [14, 0, 7, 8], [36, 0, 3], [21]]
    i64p = [cons("x", "i64")]
    add1 = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (l_0 i64) (l.val.bits x))" + (" (= (l_1 i64) (l.and l_0 (i 7))) (= (l_2 b1) (l.eq l_1 (i 0))) (br l_2 body_0 lb_1))" + (" (block lb_1 () (trap (sym i64) x)) (block body_0 () (= (l_4 i64) (l.add l_0 (i 8)))" + " (= (v3 val) (l.fix.word l_4)) (ret v3))))")))
    retnil = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const nil))" + " (ret v3))))")
    rett = ("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (v3 val) (h.const t))" + " (ret v3))))")
    ii = [cons("n", "i64"), cons("a", "i64")]
    ib = [cons("n", "i64"), cons("a", "bool")]
    cases = xa_append_fast(
        xa_be_x64_leaf_selftest_cases_m(good, exp_good, trap, head_2),
        xa_be_x64_leaf_selftest_cases_a(add1, retnil, rett, i64p, ii, ib)
    )
    return ("OK " + str(xa_be_x64_leaf_st_loop(cases, 0)))

# Machine-IR leaf-clone test cases for `xa-be-x64-leaf-selftest` (names starting with `M-`).
def xa_be_x64_leaf_selftest_cases_m(good, exp_good, trap, head_2):
    return [
        ["M-ok", xa_be_x64_leaf_st_clone(good, [7], "i64"), exp_good],
        [
            "M-ok-bool-ret",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 7], [21]]), [7], "bool"),
            [[0, ".Lleaf_t"], [1, 0, 7], [10, 0, 7], [140, "ne", 0], [141, 0], [21]]
        ],
        [
            "M-store",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [3, 4, 0, 7], [14, 0, 7, 8], [21]]), [7], "i64"),
            None
        ],
        [
            "M-call",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [9, "rt_x"], [21]]), [7], "i64"),
            None
        ],
        [
            "M-gs-load",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [70, 0, 8], [21]]), [7], "i64"),
            None
        ],
        [
            "M-gs-store",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [150, 216, 0], [21]]), [7], "i64"),
            None
        ],
        ["M-rbx-write", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 3, 7], [21]]), [7], "i64"), None],
        ["M-r12-read", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 12], [21]]), [7], "i64"), None],
        ["M-rsp", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[12, 4, 8], [21]]), [7], "i64"), None],
        [
            "M-push",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [18, 7], [21]]), [7], "i64"),
            None
        ],
        [
            "M-ext-jcc",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [5, "e", "rt_foo"], [21]]), [7], "i64"),
            None
        ],
        ["M-entry-loop", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[7, "f"]]), [7], "i64"), None],
        ["M-live-trap", xa_be_x64_leaf_st_clone(good, None, "i64"), None],
        [
            "M-flags-after-drop",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[76, "e", 0, 1], [21]]), [7], "i64"),
            None
        ],
        ["M-fall-off", xa_be_x64_leaf_st_clone(xa_append_fast(head_2, [[14, 0, 7, 8]]), [7], "i64"), None],
        [
            "M-idiv",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [66, 1], [21]]), [7], "i64"),
            None
        ],
        [
            "M-sse",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [95, 0, 7, 0], [21]]), [7], "i64"),
            None
        ],
        [
            "M-other-rip",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[16, 0, "rt_other"], [21]]), [7], "i64"),
            None
        ],
        [
            "M-rt-val-t",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[16, 0, "rt_val_t"], [21]]), [7], "i64"),
            [[0, ".Lleaf_t"], [16, 0, "rt_val_t"], [36, 0, 3], [21]]
        ],
        [
            "M-short-jmp",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [8, 20], [0, 20], [14, 0, 7, 8], [21]]), [7], "i64"),
            [[0, ".Lleaf_t"], [10, 7, 0], [7, ".Llf_t_20"], [0, ".Llf_t_20"], [14, 0, 7, 8], [36, 0, 3], [21]]
        ],
        [
            "M-stack-guard",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                [
                    [0, "f"],
                    [70, 11, 504],
                    [22, 4, 11],
                    [5, "be", "rt_sb_stack_err"],
                    [13, 7, 7],
                    [5, "ne", 9],
                    [14, 0, 7, 8],
                    [21]
                ],
                trap
            ), [7], "i64"),
            exp_good
        ],
        [
            "M-copy-check",
            xa_be_x64_leaf_st_clone(xa_append_fast([[0, "f"], [1, 0, 7], [13, 0, 7], [5, "ne", 9], [14, 0, 0, 8], [21]], trap), [7], "i64"),
            [[0, ".Lleaf_t"], [1, 0, 7], [14, 0, 0, 8], [36, 0, 3], [21]]
        ],
        [
            "M-killed-copy",
            xa_be_x64_leaf_st_clone(xa_append_fast([[0, "f"], [1, 7, 6], [13, 7, 7], [5, "ne", 9], [14, 0, 7, 8], [21]], trap), [7], "i64"),
            None
        ],
        [
            "M-r11-guard",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                [
                    [0, "f"],
                    [1, 11, 7],
                    [70, 11, 504],
                    [22, 4, 11],
                    [5, "be", "rt_sb_stack_err"],
                    [13, 11, 7],
                    [5, "ne", 9],
                    [14, 0, 7, 8],
                    [21]
                ],
                trap
            ), [7], "i64"),
            None
        ],
        ["M-dup-label", xa_be_x64_leaf_st_clone(xa_append_fast(good, [[0, 9], [21]]), [7], "i64"), None],
        ["M-wrong-entry", xa_be_x64_leaf_st_clone(cons([0, "g"], tail(good)), [7], "i64"), None],
        [
            "M-dead-after-ret",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[14, 0, 7, 8], [21], [9, "rt_x"], [51], [0, 30], [21]]), [7], "i64"),
            [[0, ".Lleaf_t"], [14, 0, 7, 8], [36, 0, 3], [21], [51]]
        ],
        [
            "M-flags-after-mov",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 7], [76, "e", 0, 1], [21]]), [7], "i64"),
            None
        ],
        [
            "M-flags-after-lea",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[14, 0, 7, 8], [140, "e", 0], [21]]), [7], "i64"),
            None
        ],
        [
            "M-flags-after-lbl",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[0, 20], [76, "e", 0, 1], [21]]), [7], "i64"),
            None
        ],
        [
            "M-flags-varshift",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[57, 0], [76, "e", 0, 1], [21]]), [7], "i64"),
            None
        ],
        [
            "M-flags-shift-of-live",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[36, 7, 3], [76, "o", 0, 1], [21]]), [7], "i64"),
            None
        ],
        [
            "M-flags-shift-count0",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[36, 7, 64], [140, "e", 0], [21]]), [7], "i64"),
            None
        ],
        [
            "M-flags-ror-partial",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[137, 0, 3], [140, "e", 0], [21]]), [7], "i64"),
            None
        ],
        [
            "M-flags-killed-ok",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 7], [22, 0, 1], [76, "e", 0, 1], [21]]), [7], "i64"),
            [[0, ".Lleaf_t"], [1, 0, 7], [22, 0, 1], [76, "e", 0, 1], [36, 0, 3], [21]]
        ],
        [
            "M-flags-sar-imul-ok",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[36, 7, 3], [37, 7, 6], [14, 0, 7, 8], [21]]), [7], "i64"),
            [[0, ".Lleaf_t"], [36, 7, 3], [37, 7, 6], [14, 0, 7, 8], [36, 0, 3], [21]]
        ],
        [
            "M-flags-jmp-ok",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 7], [7, 20], [51], [0, 20], [28, 7, 7], [76, "e", 0, 1], [21]]), [7], "i64"),
            [
                [0, ".Lleaf_t"],
                [1, 0, 7],
                [7, ".Llf_t_20"],
                [51],
                [0, ".Llf_t_20"],
                [28, 7, 7],
                [76, "e", 0, 1],
                [36, 0, 3],
                [21]
            ]
        ],
        [
            "M-flags-jmp-reader",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[1, 0, 7], [7, 20], [0, 20], [76, "e", 0, 1], [21]]), [7], "i64"),
            None
        ],
        [
            "M-flags-jmp-cycle",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[7, 20], [0, 20], [1, 0, 7], [7, 20]]), [7], "i64"),
            None
        ],
        ["M-flags-jmp-out", xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[7, "rt_x"]]), [7], "i64"), None],
        [
            "M-stack-after-mov",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                [[0, "f"], [1, 11, 7], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [1, 0, 11], [21]],
                trap
            ), [7], "i64"),
            None
        ],
        [
            "M-stack-r11-read",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                [[0, "f"], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [1, 0, 11], [21]],
                trap
            ), [7], "i64"),
            None
        ],
        [
            "M-mixed-label",
            xa_be_x64_leaf_st_clone(xa_be_x64_leaf_st_ir([[10, 7, 0], [5, "e", "9"], [14, 0, 7, 8], [21], [0, "9"], [21]]), [7], "i64"),
            None
        ],
        [
            "M-sse-reg-ok",
            xa_be_x64_leaf_st_clone([[0, "f"], [86, 0, 1], [21]], None, "f64"),
            [[0, ".Lleaf_t"], [86, 0, 1], [21]]
        ],
        [
            "M-win64-rdi-bad",
            xa_be_x64_leaf_clone_ir_opts([[0, "f"], [1, 0, 7], [21]], "f", ".Lleaf_t", ".Llf_t_", None, "i64", True),
            None
        ],
        [
            "M-win64-xmm6-bad",
            xa_be_x64_leaf_clone_ir_opts([[0, "f"], [86, 0, 6], [21]], "f", ".Lleaf_t", ".Llf_t_", None, "f64", True),
            None
        ],
        [
            "M-win64-ok",
            xa_be_x64_leaf_clone_ir_opts([[0, "f"], [86, 0, 1], [21]], "f", ".Lleaf_t", ".Llf_t_", None, "f64", True),
            [[0, ".Lleaf_t"], [86, 0, 1], [21]]
        ],
        [
            "M-dbg-transparent",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                [[0, "f"], [0, "xdbg_f_0"], [13, 7, 7], [5, "ne", 9], [0, "xdbg_f_1"], [14, 0, 7, 8], [21]],
                trap
            ), [7], "i64"),
            exp_good
        ],
        [
            "M-stack-r11-def-ok",
            xa_be_x64_leaf_st_clone(xa_append_fast(
                [[0, "f"], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [4, 11, 0], [79, 0, 11], [21]],
                trap
            ), None, "f64"),
            [[0, ".Lleaf_t"], [4, 11, 0], [79, 0, 11], [21]]
        ]
    ]

# AIR-source leaf-verifier test cases for `xa-be-x64-leaf-selftest` (names starting with `A-`).
def xa_be_x64_leaf_selftest_cases_a(add1, retnil, rett, i64p, ii, ib):
    return [
        ["A-add1", xa_be_x64_leaf_st_air(add1, i64p, "i64"), True],
        [
            "A-param-not-val",
            xa_be_x64_leaf_st_air(("(air-module m (func f ((x i64)) -> (val) (block entry ((x i64)) (= (v val) (l.fix.word x))" + " (ret v))))"), i64p, "i64"),
            None
        ],
        [
            "A-ret-not-val",
            xa_be_x64_leaf_st_air(("(air-module m (func f ((x val)) -> (i64) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (ret w))))"), i64p, "bool"),
            None
        ],
        ["A-dup-block", xa_be_x64_leaf_air_ok_p(xa_be_x64_leaf_st_dup_blk_fn(), i64p, "i64"), None],
        ["A-nil-ret-i64", xa_be_x64_leaf_st_air(retnil, i64p, "i64"), None],
        ["A-nil-ret-bool", xa_be_x64_leaf_st_air(retnil, i64p, "bool"), True],
        ["A-t-ret-bool", xa_be_x64_leaf_st_air(rett, i64p, "bool"), True],
        [
            "A-loop-fixpoint",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"), ii, "i64"),
            True
        ],
        [
            "A-loop-bool-src",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n a"), ib, "i64"),
            None
        ],
        [
            "A-raw-imm-src",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump hd n2 ba)", "n (i 5)"), ii, "i64"),
            None
        ],
        [
            "A-entry-edge",
            xa_be_x64_leaf_st_air(xa_be_x64_leaf_st_loop_src("(jump entry n2 ba)", "n a"), ii, "i64"),
            None
        ],
        ["A-arity", xa_be_x64_leaf_st_air(add1, ii, "i64"), None],
        [
            "A-call",
            xa_be_x64_leaf_st_air(("(air-module m (func f ((x val)) -> (val) (block entry ((x val))" + " (= (r val) (call.rt (sym rt_add2) x x)) (ret r))))"), i64p, "bool"),
            None
        ],
        [
            "A-div",
            xa_be_x64_leaf_st_air(("(air-module m (func f ((x val)) -> (val) (block entry ((x val)) (= (w i64) (l.val.bits x))" + " (= (q i64) (l.sdiv w (i 16))) (= (v val) (l.fix.word q)) (ret v))))"), i64p, "i64"),
            None
        ],
        ["A-ssa-redef", xa_be_x64_leaf_air_ok_p(xa_be_x64_leaf_st_redef_fn(), i64p, "i64"), None]
    ]

# Emit a Win64 C-ABI 0-arg lifecycle wrapper saving all Win64 nonvol GPRs + xmm6..15 around call target and
# preserving the caller's GetLastError value across the runtime call (design 5.2: every C-callable entrypoint).
def xa_be_x64_win64_life_wrap0(c_sym, rt_sym):
    a0 = xa_be_x64_win64_save_xmms(
        6,
        [
            [12, 4, 216],
            [18, 15],
            [18, 14],
            [18, 13],
            [18, 12],
            [18, 6],
            [18, 7],
            [18, 5],
            [18, 3],
            [0, c_sym]
        ]
    )
    a1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (lambda __th_7: cons([2, 0, 4, 200], __th_7))(cons([9, "SetLastError"], __th_6))
                                            )(cons([2, 1, 4, 192], __th_5))
                                    )(cons([3, 4, 200, 0], __th_4))
                            )(cons([9, rt_sym], __th_3))
                    )(cons([3, 4, 192, 0], __th_2))
            )(cons([9, "GetLastError"], __th_1))
    )(a0)
    a2 = xa_be_x64_win64_restore_xmms(6, a1)
    a3 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (
                                                                lambda __th_8:
                                                                    (
                                                                        lambda __th_9:
                                                                            (lambda __th_10: cons([21], __th_10))(cons([19, 3], __th_9))
                                                                    )(cons([19, 5], __th_8))
                                                            )(cons([19, 7], __th_7))
                                                    )(cons([19, 6], __th_6))
                                            )(cons([19, 12], __th_5))
                                    )(cons([19, 13], __th_4))
                            )(cons([19, 14], __th_3))
                    )(cons([19, 15], __th_2))
            )(cons([11, 4, 216], __th_1))
    )(a2)
    return reverse(a3)

# Emit POSIX tc-r15 internal rt_lib_enter and rt_lib_run_init_on_tc (zero gs:/rdgsbase/wrgsbase/arch_prctl).
def xa_be_x64_emit_tc_r15_lib_helpers():
    return xa_be_x64_emit_posix_r15_lib_helpers()

# Emit x86-64 library lifecycle wrappers for target descriptor td with optional R2 ext-bytes exports (`eb-p`).
def xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(lib_pfx, td, eb_p):
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    tc_r15_p = (xa_tgt_tc_r15_p(td) if (not (td is None)) else None)
    if al_truthy(win64_p):
        return xa_append_fast(
            [[0, (pfx + "alien_abi_version")], [4, 0, 1], [21]],
            xa_append_fast(
                xa_be_x64_win64_life_wrap0((pfx + "alien_lib_init"), "rt_lib_init"),
                xa_append_fast(
                    xa_be_x64_win64_life_wrap0((pfx + "alien_lib_thread_detach"), "rt_lib_thread_detach"),
                    xa_append_fast(
                        xa_be_x64_win64_life_wrap0((pfx + "alien_lib_shutdown"), "rt_lib_shutdown"),
                        xa_append_fast(
                            xa_be_x64_win64_life_wrap0((pfx + "alien_last_error"), "rt_lib_last_error"),
                            xa_be_x64_emit_win64_lib_helpers()
                        )
                    )
                )
            )
        )
    elif al_truthy(tc_r15_p):
        return xa_append_fast(
            xa_append_fast(
                (xa_be_x64_emit_eb_lifecycle_wrappers(pfx) if al_truthy(eb_p) else None),
                [
                    [0, (pfx + "alien_abi_version")],
                    [4, 0, 1],
                    [21],
                    [0, (pfx + "alien_lib_init")],
                    [7, "rt_lib_init"],
                    [0, (pfx + "alien_lib_thread_detach")],
                    [7, "rt_lib_thread_detach"],
                    [0, (pfx + "alien_lib_shutdown")],
                    [7, "rt_lib_shutdown"],
                    [0, (pfx + "alien_last_error")],
                    [7, "rt_lib_last_error"]
                ]
            ),
            xa_be_x64_emit_posix_r15_lib_helpers()
        )
    else:
        return xa_be_x64_emit_lib_lifecycle_wrappers_opt(lib_pfx, eb_p)

# Emit x86-64 library lifecycle wrappers for target descriptor td (SysV, Android-x64 tc-r15, Win64).
def xa_be_x64_emit_lib_lifecycle_wrappers_td(lib_pfx, td):
    return xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(lib_pfx, td, True)

# Emit x86-64 standalone C main wrapper for target descriptor td (SysV, Android-x64 tc-r15, Win64).
def xa_be_x64_emit_x64_c_main_td(entry_fn_lbl, td, nursery_bytes):
    win64_p = (xa_tgt_win64_abi_p(td) if (not (td is None)) else None)
    tc_r15_p = (xa_tgt_tc_r15_p(td) if (not (td is None)) else None)
    if al_truthy(win64_p):
        pro = xa_be_x64_win64_save_xmms(
            6,
            [
                [12, 4, 216],
                [18, 15],
                [18, 14],
                [18, 13],
                [18, 12],
                [18, 6],
                [18, 7],
                [18, 5],
                [18, 3],
                [0, "main"]
            ]
        )
        a0 = xa_append_fast(
            reverse(pro),
            [
                [1, 5, 4],
                [3, 4, 192, 1],
                [3, 4, 200, 2],
                [4, 7, 131072],
                [9, "rt_pal_mmap_anon_raw"],
                [10, 0, 0],
                [5, "le", ".Lx64_cmain_fail"],
                [1, 15, 0],
                [3, 15, 0, 15],
                [9, "rt_pal_stack_limit_raw"],
                [71, 504, 0],
                [2, 7, 4, 192],
                [2, 6, 4, 200],
                [4, 2, nursery_bytes],
                [9, "rt_init_main_tc"],
                [70, 12, 70016],
                [70, 13, 70024],
                [4, 3, 7],
                [4, 14, 7],
                [4, 11, 0],
                [3, 4, 0, 11],
                [20, 0],
                [20, 0],
                [9, "xa_init_program"]
            ]
        )
        a1 = (
            xa_append_fast(a0, [[9, "rt_freeze_const_globals"], [9, entry_fn_lbl]])
            if (stringp(entry_fn_lbl) and (al_len(entry_fn_lbl) > 0))
            else xa_append_fast(a0, [[163, 0, 0]])
        )
        epi_ok = reverse(xa_be_x64_win64_restore_xmms(6, None))
        epi_fl = reverse(xa_be_x64_win64_restore_xmms(6, None))
        a2 = xa_append_fast(
            [
                [1, 11, 0],
                [31, 11, 7],
                [10, 11, 0],
                [5, "ne", ".Lx64_cmain_zret"],
                [36, 0, 3],
                [7, ".Lx64_cmain_ret"],
                [0, ".Lx64_cmain_zret"],
                [163, 0, 0],
                [0, ".Lx64_cmain_ret"],
                [11, 4, 16]
            ],
            xa_append_fast(
                epi_ok,
                xa_append_fast(
                    [
                        [11, 4, 216],
                        [19, 15],
                        [19, 14],
                        [19, 13],
                        [19, 12],
                        [19, 6],
                        [19, 7],
                        [19, 5],
                        [19, 3],
                        [21],
                        [0, ".Lx64_cmain_fail"],
                        [4, 0, 1]
                    ],
                    xa_append_fast(
                        epi_fl,
                        [[11, 4, 216], [19, 15], [19, 14], [19, 13], [19, 12], [19, 6], [19, 7], [19, 5], [19, 3], [21]]
                    )
                )
            )
        )
        return xa_append_fast(a1, a2)
    elif al_truthy(tc_r15_p):
        a0 = [
            [0, "main"],
            [18, 3],
            [18, 5],
            [18, 12],
            [18, 13],
            [18, 14],
            [18, 15],
            [12, 4, 24],
            [3, 4, 0, 7],
            [3, 4, 8, 6],
            [4, 7, 131072],
            [9, "rt_pal_mmap_anon_raw"],
            [10, 0, 0],
            [5, "le", ".Lx64_cmain_fail"],
            [1, 15, 0],
            [3, 15, 0, 15],
            [1, 0, 4],
            [12, 0, 6291456],
            [71, 504, 0],
            [2, 7, 4, 0],
            [2, 6, 4, 8],
            [4, 2, nursery_bytes],
            [9, "rt_init_main_tc"],
            [70, 12, 70016],
            [70, 13, 70024],
            [4, 3, 7],
            [4, 14, 7],
            [20, 0],
            [1, 5, 4],
            [20, 0],
            [9, "xa_init_program"]
        ]
        a1 = (
            xa_append_fast(a0, [[9, "rt_freeze_const_globals"], [9, entry_fn_lbl]])
            if (stringp(entry_fn_lbl) and (al_len(entry_fn_lbl) > 0))
            else xa_append_fast(a0, [[163, 0, 0]])
        )
        a2 = [
            [1, 11, 0],
            [31, 11, 7],
            [10, 11, 0],
            [5, "ne", ".Lx64_cmain_zret"],
            [36, 0, 3],
            [7, ".Lx64_cmain_ret"],
            [0, ".Lx64_cmain_zret"],
            [163, 0, 0],
            [0, ".Lx64_cmain_ret"],
            [11, 4, 40],
            [19, 15],
            [19, 14],
            [19, 13],
            [19, 12],
            [19, 5],
            [19, 3],
            [21],
            [0, ".Lx64_cmain_fail"],
            [4, 0, 1],
            [11, 4, 24],
            [19, 15],
            [19, 14],
            [19, 13],
            [19, 12],
            [19, 5],
            [19, 3],
            [21]
        ]
        return xa_append_fast(a1, a2)
    else:
        return xa_be_x64_emit_x64_c_main(entry_fn_lbl, nursery_bytes)

# Resolve an Alien function name to its AIR label string using fn-lbl-map (with xfn_ fallback).
def xa_be_x64_resolve_cb_lbl(fn_name, fn_lbl_map):
    s = str(fn_name)
    h1 = (None if (fn_lbl_map is None) else xa_sb_get(s, fn_lbl_map))
    if (not (h1 is None)):
        return head(tail(h1))
    else:
        s2 = ("xfn_" + s)
        h2 = (None if (fn_lbl_map is None) else xa_sb_get(s2, fn_lbl_map))
        if (not (h2 is None)):
            return head(tail(h2))
        else:
            return s2

# Normalize frozen ffi-callback params shaped (name ty) or (name . ty) into (name . ty) pairs for every marshaller.
def xa_be_x64_cb_norm_params(params, acc):
    if (params is None):
        return reverse(acc)
    else:
        p = head(params)
        return xa_be_x64_cb_norm_params(tail(params), cons((cons(head(p), string_to_symbol(xa_be_x64_param_fty(p))) if pairp(p) else p), acc))

# Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors ((cb-label alien-fn params ret-ty) ...).
def xa_be_x64_emit_callback_tramps_loop(cbs, tgt_desc, fn_lbl_map, acc):
    if (cbs is None):
        return reverse(acc)
    else:
        cb = head(cbs)
        cb_lbl = str(nth(0, cb))
        afn = nth(1, cb)
        params = xa_be_x64_cb_norm_params(nth(2, cb), None)
        ret_ty = str(nth(3, cb))
        flbl = xa_be_x64_resolve_cb_lbl(afn, fn_lbl_map)
        decl = [sym("export-c"), cb_lbl, afn, params, ret_ty]
        tir = xa_be_x64_emit_export_c_tramp_lbl_td(decl, "", flbl, tgt_desc)
        return xa_be_x64_emit_callback_tramps_loop(tail(cbs), tgt_desc, fn_lbl_map, xa_rev_prepend(tir, acc))

# Emit x86-64 static C-ABI callback trampolines for ffi-callback descriptors.
def xa_be_x64_emit_callback_tramps(cbs, tgt_desc, fn_lbl_map):
    if (cbs is None):
        return None
    else:
        return xa_be_x64_emit_callback_tramps_loop(cbs, tgt_desc, fn_lbl_map, None)

# Opcode of a 16-byte baseline SSE/SSE2 register-register vector binop, or nil when handled by a multi-op helper.
def xa_be_x64_v_binop_opc_16(opstr, ety):
    if al_equal(opstr, "v.add"):
        if al_equal(ety, "f64"):
            return 99
        elif al_equal(ety, "f32"):
            return 169
        elif al_equal(ety, "i32"):
            return 154
        elif al_equal(ety, "i64"):
            return 192
        elif al_equal(ety, "i8"):
            return 179
        else:
            return None
    elif al_equal(opstr, "v.sub"):
        if al_equal(ety, "f64"):
            return 194
        elif al_equal(ety, "f32"):
            return 198
        elif al_equal(ety, "i32"):
            return 199
        elif al_equal(ety, "i64"):
            return 193
        else:
            return None
    elif al_equal(opstr, "v.mul"):
        if al_equal(ety, "f64"):
            return 100
        elif al_equal(ety, "f32"):
            return 170
        else:
            return None
    elif al_equal(opstr, "v.div"):
        if al_equal(ety, "f64"):
            return 208
        else:
            return None
    elif al_equal(opstr, "v.min"):
        if al_equal(ety, "f32"):
            return 200
        elif al_equal(ety, "f64"):
            return 201
        else:
            return None
    elif al_equal(opstr, "v.max"):
        if al_equal(ety, "f32"):
            return 202
        elif al_equal(ety, "f64"):
            return 203
        else:
            return None
    elif al_equal(opstr, "v.cmpeq"):
        if al_equal(ety, "i8"):
            return 82
        else:
            return None
    elif al_equal(opstr, "v.cmpgt"):
        if al_equal(ety, "i8"):
            return 181
        elif al_equal(ety, "i32"):
            return 204
        else:
            return None
    elif al_equal(opstr, "v.or"):
        return 83
    elif al_equal(opstr, "v.and"):
        return 195
    elif al_equal(opstr, "v.xor"):
        return 168
    else:
        return None

# Register-resident `v.sqrt` of a `(vec f64 2)` or `(vec f64 4)`: one `sqrtpd dst, src` (16 bytes) or AVX `vsqrtpd
# ymm_dst, ymm_src` (32 bytes, MIR 214), whose destination is write-only, so every register pair (aliased or not) is
# exact; nil when either side is spilled.
def xa_be_x64_v_fast_sqrt(src_op, d0_xloc, d0_ty, loc_map, vmap, fr, st):
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr)
    tb = xa_be_x64_v_bytes(d0_ty)
    if ((dx < 0) or (sx < 0)):
        return None
    elif al_num_eq(tb, 16):
        return xa_be_x64_emit([209, dx, sx], st)
    elif (al_num_eq(tb, 32) and al_equal(nth(0, xa_be_x64_vec_info(d0_ty)), "f64")):
        return xa_be_x64_emit([214, dx, sx], st)
    else:
        return None

# Memory-staged `v.sqrt` of a `(vec f64 2)` in any location: the source loads all 128 bits into the destination
# register (a spilled destination borrows a saved XMM temporary), `sqrtpd` runs in place and the result is stored.
def xa_be_x64_emit_v_sqrt_mem(d0_xloc, src_op, loc_map, vmap, fr, data_map, st):
    dx = xa_be_x64_op_xmm_id(d0_xloc)
    tx = (dx if (dx >= 0) else xa_be_x64_pick_xmm_temp(fr, None))
    tmp0 = xa_be_x64_fr_tmp0(fr)
    s0 = (xa_be_x64_emit_xmm_tmp_save_op(fr, 98, tmp0, tx, st) if (dx < 0) else st)
    s1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            xa_be_x64_store_xmm(d0_xloc, tx, fr, __th_3)
                    )(xa_be_x64_emit([209, tx, tx], __th_2))
            )(xa_be_x64_load_op_xmm(src_op, tx, loc_map, vmap, fr, data_map, __th_1))
    )(s0)
    if (dx < 0):
        return xa_be_x64_emit_xmm_tmp_rest_op(fr, 97, tx, tmp0, s1)
    else:
        return s1

# Address form of `base + off + disp` for a register-resident v.load / v.store from the base and offset GPR ids `bg`
# / `og` (-1 outside the general registers), whether the base is a variable (`b-var`), the offset's operand tag
# `otag`, the immediate offset with the tail displacement folded in (`oimm`, nil unless `otag` is 'imm-i) and that
# displacement `d0`: 'imm (GPR base + disp) or 'imm-r11 (spilled base loaded into r11), 'sib or 'sib-swap (GPR base and
# index, swapped for an rsp index), 'b11 or 'b11-swap (spilled base in r11 beside a GPR index), 'o11 (spilled offset in
# r11 as the index), or nil when no form applies. The emitter (xa-be-x64-v-mem-addr) and the AVX2 dual-width check
# (xa-be-x64-wide-unlowered-p) share this decision, so they cannot disagree.
def xa_be_x64_v_mem_form(bg: int, og: int, b_var, otag, oimm, d0):
    if (not (oimm is None)):
        if (not al_truthy(xa_be_x64_i32_fits(oimm))):
            return None
        elif (bg >= 0):
            return sym("imm")
        elif al_truthy(b_var):
            return sym("imm-r11")
        else:
            return None
    elif (not (al_eq(otag, sym("var")) and al_truthy(xa_be_x64_i32_fits(d0)))):
        return None
    elif ((bg >= 0) and (og >= 0)):
        if (not al_num_eq(og, 4)):
            return sym("sib")
        elif (not al_num_eq(bg, 4)):
            return sym("sib-swap")
        else:
            return None
    elif ((og >= 0) and al_truthy(b_var)):
        if al_num_eq(og, 4):
            return sym("b11-swap")
        else:
            return sym("b11")
    elif (bg >= 0):
        return sym("o11")
    else:
        return None

# Address `base + off + disp` of a register-resident v.load / v.store (`ext`: nil or the `((imm-i disp))` tail
# xa-be-x64-vsib-fold-fn appends) as `(list base idx disp sc st)` in the form xa-be-x64-v-mem-form picks: an immediate
# offset folds into disp (idx -1, a base+disp access), a GPR offset is the SIB index (an rsp index trades places with
# the base), and one spilled base or offset loads into scratch r11 first. nil when neither form applies (the
# memory-staged lowering takes over).
def xa_be_x64_v_mem_addr(op_base, op_off, ext, loc_map, vmap, fr, st):
    d0 = xa_be_x64_v_ext_disp(ext)
    bg = xa_be_x64_sel_op_gpr(op_base, loc_map, vmap, fr)
    og = xa_be_x64_sel_op_gpr(op_off, loc_map, vmap, fr)
    oimm = ((d0 + xa_air_v_op_arg1(op_off)) if al_eq(xa_air_v_op_tag(op_off), sym("imm-i")) else None)
    form = xa_be_x64_v_mem_form(bg, og, al_eq(xa_air_v_op_tag(op_base), sym("var")), xa_air_v_op_tag(op_off), oimm, d0)
    if (form is None):
        return None
    elif al_eq(form, sym("imm")):
        return [bg, -1, oimm, 0, st]
    elif al_eq(form, sym("imm-r11")):
        return [11, -1, oimm, 0, xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, None, st)]
    elif al_eq(form, sym("sib")):
        return [bg, og, d0, 0, st]
    elif al_eq(form, sym("sib-swap")):
        return [og, bg, d0, 0, st]
    elif al_eq(form, sym("b11")):
        return [11, og, d0, 0, xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, None, st)]
    elif al_eq(form, sym("b11-swap")):
        return [og, 11, d0, 0, xa_be_x64_load_op_gpr(op_base, 11, loc_map, vmap, fr, None, None, st)]
    else:
        return [bg, 11, d0, 0, xa_be_x64_load_op_gpr(op_off, 11, loc_map, vmap, fr, None, None, st)]

# GPR id of operand `op` under an allocation (`vmap`: AIR name -> vreg id, `loc-map`: vreg id -> location), -1 for a
# constant or a value outside the general registers: xa-be-x64-sel-op-gpr before the frame exists.
def xa_be_x64_ra_op_gpr(op, vmap, loc_map):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op))
        loc = (None if (vid is None) else loc_map.get(vid))
        if stringp(loc):
            return xa_be_x64_gpr_id(loc)
        else:
            return -1
    else:
        return -1

# XMM id of operand `op` under an allocation (as xa-be-x64-ra-op-gpr): -1 for a constant or a value placed outside
# the vector registers, -2 for a variable with no location at all.
def xa_be_x64_ra_op_xmm(op, vmap, loc_map):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        vid = xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op))
        loc = (None if (vid is None) else loc_map.get(vid))
        if (loc is None):
            return -2
        elif stringp(loc):
            return xa_be_x64_xmm_id(loc)
        else:
            return -1
    else:
        return -1

# True when 256-bit instruction `ins` of AIR-L function data `valtbl` has no register-resident lowering under the
# allocation (`vmap`, `loc-map`), mirroring the fast path's failure tests (xa-be-x64-emit-v-fast): a vector operand or
# result outside the vector registers, a v.load / v.store without an address form (xa-be-x64-v-mem-form: both its
# base and its variable offset outside the general registers, say), an add / sub / mul / div / xor / or without a VEX
# form for its lane type, a broadcast without a register-resident form (xa-be-x64-wide-bcast-bad-p), or any other
# 256-bit op (none occurs in a dual-width arm, so it fails safe). Non-256-bit instructions are never reported.
def xa_be_x64_wide_inst_bad_p(ins, valtbl, vmap, loc_map):
    opstr = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    d0_ty = (xa_air_v_dst_type(head(ds)) if pairp(ds) else None)
    has_ty = (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
    rem = (tail(args) if al_truthy(has_ty) else args)
    if (not ((al_len(opstr) > 2) and al_num_eq(al_at(opstr, 0), 118) and al_num_eq(al_at(opstr, 1), 46))):
        return None
    elif (not al_truthy(xa_be_x64_v_wide_inst_p(opstr, args, d0_ty, valtbl))):
        return None
    elif (al_equal(opstr, "v.extract") and
        pairp(d0_ty) and
        al_eq(head(d0_ty), sym("vec")) and
        al_num_eq(xa_be_x64_v_bytes(d0_ty), 16)):
        k = (xa_air_v_op_arg1(nth(1, rem)) if (pairp(rem) and pairp(tail(rem))) else -1)
        return (
            al_bool((not pairp(rem))) or
            (
                al_bool((xa_be_x64_ra_op_xmm(head(rem), vmap, loc_map) < 0)) or
                al_bool((not (al_equal(k, 0) or al_equal(k, 1))))
            )
        )
    elif al_equal(opstr, "v.movemask"):
        return (
            True
            if (not pairp(rem))
            else (
                True
                if (xa_be_x64_ra_op_xmm(head(rem), vmap, loc_map) < 0)
                else (
                    lambda ety:
                        al_bool((not (al_equal(ety, "i8") or al_equal(ety, "i32") or al_equal(ety, "f64"))))
                )(nth(0, xa_be_x64_vec_info(xa_air_v_op_type(head(rem), valtbl))))
            )
        )
    elif (pairp(ds) and
        al_num_eq(xa_be_x64_ra_op_xmm([sym("var"), xa_air_v_dst_name(head(ds))], vmap, loc_map), -1)):
        return True
    elif al_equal(opstr, "v.load"):
        return xa_be_x64_wide_mem_bad_p(rem, tail(tail(rem)), vmap, loc_map)
    elif al_equal(opstr, "v.store"):
        return (
            True
            if (not pairp(tail(tail(rem))))
            else (
                True
                if (xa_be_x64_ra_op_xmm(nth(2, rem), vmap, loc_map) < 0)
                else xa_be_x64_wide_mem_bad_p(rem, tail(tail(tail(rem))), vmap, loc_map)
            )
        )
    elif (al_equal(opstr, "v.add") or
        al_equal(opstr, "v.sub") or
        al_equal(opstr, "v.mul") or
        al_equal(opstr, "v.div") or
        al_equal(opstr, "v.cmpeq") or
        al_equal(opstr, "v.cmpgt") or
        al_equal(opstr, "v.xor") or
        al_equal(opstr, "v.or")):
        return (
            al_bool((not pairp(tail(args)))) or
            (
                al_bool((xa_be_x64_ra_op_xmm(nth(0, args), vmap, loc_map) < 0)) or
                (
                    al_bool((xa_be_x64_ra_op_xmm(nth(1, args), vmap, loc_map) < 0)) or
                    al_bool((xa_be_x64_v_binop_opc(opstr, nth(0, xa_be_x64_vec_info(d0_ty)), 32) is None))
                )
            )
        )
    elif al_equal(opstr, "v.fma"):
        return (
            al_bool((not pairp(tail(tail(args))))) or
            (
                al_bool((xa_be_x64_ra_op_xmm(nth(0, args), vmap, loc_map) < 0)) or
                (
                    al_bool((xa_be_x64_ra_op_xmm(nth(1, args), vmap, loc_map) < 0)) or
                    (
                        al_bool((xa_be_x64_ra_op_xmm(nth(2, args), vmap, loc_map) < 0)) or
                        al_bool((not (al_equal(nth(0, xa_be_x64_vec_info(d0_ty)), "f64") or
                            al_equal(nth(0, xa_be_x64_vec_info(d0_ty)), "f32"))))
                    )
                )
            )
        )
    elif al_equal(opstr, "v.sqrt"):
        return (al_bool((not pairp(rem))) or al_bool((xa_be_x64_ra_op_xmm(head(rem), vmap, loc_map) < 0)))
    elif al_equal(opstr, "v.pack"):
        return (
            al_bool((not pairp(tail(rem)))) or
            (
                al_bool((xa_be_x64_ra_op_xmm(nth(0, rem), vmap, loc_map) < 0)) or
                al_bool((xa_be_x64_ra_op_xmm(nth(1, rem), vmap, loc_map) < 0))
            )
        )
    elif al_equal(opstr, "v.extract"):
        return (al_bool((not pairp(rem))) or al_bool((xa_be_x64_ra_op_xmm(head(rem), vmap, loc_map) < 0)))
    elif al_equal(opstr, "v.broadcast"):
        return xa_be_x64_wide_bcast_bad_p(rem, d0_ty, vmap, loc_map)
    else:
        return True

# True when a 256-bit `v.broadcast` of the scalar operand `(car rem)` into `d0-ty` has no register-resident lowering
# under the allocation, mirroring the 32-byte cases of xa-be-x64-v-fast-broadcast: a zero splat always lowers, an
# `f64` lane takes a variable (in a register or a slot) or a literal, an `f32` lane a variable, an `i32` / `i64` lane a
# variable or an integer literal (through r11 when not in a general register), and an `i8` lane only a scalar held in a
# general register.
def xa_be_x64_wide_bcast_bad_p(rem, d0_ty, vmap, loc_map):
    if (not pairp(rem)):
        return True
    else:
        src = head(rem)
        tag = xa_air_v_op_tag(src)
        ety = nth(0, xa_be_x64_vec_info(d0_ty))
        if ((al_eq(tag, sym("imm-i")) and al_equal(xa_air_v_op_arg1(src), 0)) or
            (al_eq(tag, sym("imm-f")) and al_equal(xa_air_v_op_arg1(src), "0.0"))):
            return None
        elif al_equal(ety, "f64"):
            return al_bool((not (al_eq(tag, sym("var")) or al_eq(tag, sym("imm-f")))))
        elif al_equal(ety, "f32"):
            return al_bool((not al_eq(tag, sym("var"))))
        elif (al_equal(ety, "i32") or al_equal(ety, "i64")):
            return al_bool((not (al_eq(tag, sym("var")) or al_eq(tag, sym("imm-i")))))
        elif al_equal(ety, "i8"):
            return al_bool((xa_be_x64_ra_op_gpr(src, vmap, loc_map) < 0))
        else:
            return True

# True when the base and offset `rem` (then tail `ext`) of a 256-bit v.load / v.store have no address form
# (xa-be-x64-v-mem-form) under the allocation.
def xa_be_x64_wide_mem_bad_p(rem, ext, vmap, loc_map):
    if (not (pairp(rem) and pairp(tail(rem)))):
        return True
    else:
        ob = nth(0, rem)
        oo = nth(1, rem)
        d0 = xa_be_x64_v_ext_disp(ext)
        oimm = ((d0 + xa_air_v_op_arg1(oo)) if al_eq(xa_air_v_op_tag(oo), sym("imm-i")) else None)
        return al_bool((xa_be_x64_v_mem_form(xa_be_x64_ra_op_gpr(ob, vmap, loc_map), xa_be_x64_ra_op_gpr(oo, vmap, loc_map), al_eq(xa_air_v_op_tag(ob), sym("var")), xa_air_v_op_tag(oo), oimm, d0) is None))

# True when some 256-bit value of AIR-L function `air-fn` (a block parameter included, which moves on edges as a
# "ymmN" register) is placed outside the vector registers, or some 256-bit instruction has no register-resident
# lowering (xa-be-x64-wide-inst-bad-p), under the allocation (`vmap`, `loc-map`): a dual-width AVX2 function must then
# drop its 256-bit arms (xa-be-x64-ra-remat-ipra) instead of failing to compile.
def xa_be_x64_wide_unlowered_p(air_fn, vmap, loc_map):
    blocks = xa_air_fn_blocks(air_fn)
    valtbl = xa_air_fn_valtbl(air_fn)
    return al_or(
        xa_be_x64_wide_spill_loop((None if (valtbl is None) else map_keys(valtbl)), valtbl, vmap, loc_map),
        lambda: xa_be_x64_wide_unlowered_blks(blocks, 0, al_len(blocks), valtbl, vmap, loc_map)
    )

# True when a 256-bit value among the names `ns` has a location outside the vector registers.
def xa_be_x64_wide_spill_loop(ns, valtbl, vmap, loc_map):
    if (ns is None):
        return None
    elif (al_truthy(xa_be_x64_wide_ty_p(xa_air_v_val_type(head(ns), valtbl))) and
        al_num_eq(xa_be_x64_ra_op_xmm([sym("var"), head(ns)], vmap, loc_map), -1)):
        return True
    else:
        return xa_be_x64_wide_spill_loop(tail(ns), valtbl, vmap, loc_map)

# Scan of xa-be-x64-wide-unlowered-p over blocks b..nb-1.
def xa_be_x64_wide_unlowered_blks(blocks, b: int, nb: int, valtbl, vmap, loc_map):
    if (b >= nb):
        return None
    elif al_truthy(xa_be_x64_wide_unlowered_insts(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, valtbl, vmap, loc_map)):
        return True
    else:
        return xa_be_x64_wide_unlowered_blks(blocks, al_wrap((b + 1)), nb, valtbl, vmap, loc_map)

# Scan of xa-be-x64-wide-unlowered-p over the instructions i.. of one block.
def xa_be_x64_wide_unlowered_insts(insts, i: int, valtbl, vmap, loc_map):
    if (i >= al_len(insts)):
        return None
    elif al_truthy(xa_be_x64_wide_inst_bad_p(al_vec_ref(insts, i), valtbl, vmap, loc_map)):
        return True
    else:
        return xa_be_x64_wide_unlowered_insts(insts, al_wrap((i + 1)), valtbl, vmap, loc_map)

# SIB vector move kind (xa-enc-vsib-raw) of a `tb`-byte vector with float lanes `fl`: 0 movupd, 1 movdqu, 2 vmovupd,
# 3 vmovdqu.
def xa_be_x64_v_kind(tb, fl):
    return al_wrap(((2 if al_num_eq(tb, 32) else 0) + (0 if al_truthy(fl) else 1)))

# Displacement of a folded vector address tail (nil or `((imm-i disp))`, see xa-be-x64-vsib-fold-fn), else 0.
def xa_be_x64_v_ext_disp(ext):
    if pairp(ext):
        return xa_air_v_op_arg1(head(ext))
    else:
        return 0

# Emit a vector move of XMM/YMM register `x` for address `ad` (xa-be-x64-v-mem-addr): the base+disp opcode `opc`, or
# the SIB form of kind `k` (210 load, or 211 store when `st-p`; xa-enc-vsib-raw). nil when there is no address.
def xa_be_x64_v_mem_emit(ad, opc, x, k, st_p):
    if (ad is None):
        return None
    elif (nth(1, ad) < 0):
        return xa_be_x64_emit(
            ([opc, nth(0, ad), nth(2, ad), x] if al_truthy(st_p) else [opc, x, nth(0, ad), nth(2, ad)]),
            nth(4, ad)
        )
    elif al_truthy(st_p):
        return xa_be_x64_emit([211, nth(0, ad), nth(1, ad), x, nth(2, ad), nth(3, ad), k], nth(4, ad))
    else:
        return xa_be_x64_emit([210, x, nth(0, ad), nth(1, ad), nth(2, ad), nth(3, ad), k], nth(4, ad))

# Resolve a register-resident SIMD address (xa-be-x64-v-mem-addr) to `(list base-reg disp st)` for an op with only a
# base+disp memory form (the widening loads): a SIB address is first summed into scratch r11 with one lea.
def xa_be_x64_v_addr(op_base, op_off, ext, loc_map, vmap, fr, st):
    ad = xa_be_x64_v_mem_addr(op_base, op_off, ext, loc_map, vmap, fr, st)
    if (ad is None):
        return None
    elif (nth(1, ad) < 0):
        return [nth(0, ad), nth(2, ad), nth(4, ad)]
    else:
        return [11, 0, xa_be_x64_emit([148, 11, nth(0, ad), nth(1, ad), nth(3, ad), nth(2, ad)], nth(4, ad))]

# Baseline SSE2 4-wide `i32` multiply (pmuludq + pshufd + punpckldq, zero SSE4.1): dx = ax * bx (mod 2^32).
# Uses `dx` as the second working register when `dx` aliases neither input, so only `xmm15` (free scratch) is needed.
def xa_be_x64_v_fast_i32_mul(dx, ax, bx, fr, st):
    reuse_dx = (al_bool((not al_num_eq(dx, ax))) and al_bool((not al_num_eq(dx, bx))))
    t0 = xa_be_x64_pick_xmm_temp(fr, [dx, ax, bx])
    t1 = (dx if al_truthy(reuse_dx) else xa_be_x64_pick_xmm_temp(fr, [dx, ax, bx, t0]))
    tmp0 = xa_be_x64_fr_tmp0(fr)
    tmp1 = xa_be_x64_fr_tmp1(fr)
    s0 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, t0, st)
    s1 = (s0 if al_truthy(reuse_dx) else xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp1, t1, s0))
    s2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (
                                                lambda __th_6:
                                                    (
                                                        lambda __th_7:
                                                            (lambda __th_8: xa_be_x64_emit([206, t1, t0], __th_8))(xa_be_x64_emit([155, t0, t0, 8], __th_7))
                                                    )(xa_be_x64_emit([155, t1, t1, 8], __th_6))
                                            )(xa_be_x64_emit([205, t1, bx], __th_5))
                                    )(xa_be_x64_emit([152, t1, ax], __th_4))
                            )(xa_be_x64_emit([205, t0, t1], __th_3))
                    )(xa_be_x64_emit([155, t1, bx, 245], __th_2))
            )(xa_be_x64_emit([155, t0, ax, 245], __th_1))
    )(s1)
    s3 = (
        s2
        if al_truthy(reuse_dx)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit_xmm_tmp_rest(fr, t1, 5, tmp1, __th_2)
                )(xa_be_x64_emit([152, dx, t1], __th_1))
        )(s2)
    )
    return xa_be_x64_emit_xmm_tmp_rest(fr, t0, 5, tmp0, s3)

# Baseline SSE2 4-wide signed `i32` min (`min-p = t`) or max (`min-p = nil`) via pcmpgtd + pxor + pand (zero SSE4.1).
# Commutes operands when `dx == bx` so only a single scratch register (`xmm15`, free) is needed with zero spills.
def xa_be_x64_v_fast_i32_minmax(min_p, dx, ax, bx, fr, st):
    if al_num_eq(ax, bx):
        if al_num_eq(dx, ax):
            return st
        else:
            return xa_be_x64_emit([152, dx, ax], st)
    else:
        a = (bx if al_num_eq(dx, bx) else ax)
        b = (ax if al_num_eq(dx, bx) else bx)
        t0 = xa_be_x64_pick_xmm_temp(fr, [dx, a, b])
        tmp0 = xa_be_x64_fr_tmp0(fr)
        s0 = xa_be_x64_emit_xmm_tmp_save(fr, 5, tmp0, t0, st)
        s1 = (
            (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_emit([204, t0, a], __th_2))(xa_be_x64_emit([152, t0, b], __th_1))
            )(s0)
            if al_truthy(min_p)
            else (
                lambda __th_1:
                    (lambda __th_2: xa_be_x64_emit([204, t0, b], __th_2))(xa_be_x64_emit([152, t0, a], __th_1))
            )(s0)
        )
        s2 = (s1 if al_num_eq(dx, a) else xa_be_x64_emit([152, dx, a], s1))
        s3 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (lambda __th_3: xa_be_x64_emit([168, dx, b], __th_3))(xa_be_x64_emit([195, dx, t0], __th_2))
                )(xa_be_x64_emit([168, dx, b], __th_1))
        )(s2)
        return xa_be_x64_emit_xmm_tmp_rest(fr, t0, 5, tmp0, s3)

# Register-resident 16-byte `v.broadcast` for i8, i32, i64, f32, and f64 using baseline SSE2 instructions.
def xa_be_x64_v_fast_broadcast_16(ety, src_op, dx, loc_map, vmap, fr, st):
    tag = xa_air_v_op_tag(src_op)
    if al_equal(ety, "i8"):
        sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr)
        if (sg < 0):
            return None
        else:
            __th_1 = st
            __th_2 = xa_be_x64_emit([1, 11, sg], __th_1)
            __th_3 = xa_be_x64_emit([31, 11, 255], __th_2)
            __th_4 = xa_be_x64_emit([77, 11, 11, 16843009], __th_3)
            __th_5 = xa_be_x64_emit([79, dx, 11], __th_4)
            return xa_be_x64_emit([155, dx, dx, 0], __th_5)
    elif (al_equal(ety, "i32") or al_equal(ety, "i64")):
        sg = xa_be_x64_sel_op_gpr(src_op, loc_map, vmap, fr)
        shuf = (0 if al_equal(ety, "i32") else 68)
        if (sg >= 0):
            __th_1 = st
            __th_2 = xa_be_x64_emit([79, dx, sg], __th_1)
            return xa_be_x64_emit([155, dx, dx, shuf], __th_2)
        elif (al_eq(tag, sym("var")) or al_eq(tag, sym("imm-i"))):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_gpr(src_op, 11, loc_map, vmap, fr, None, None, __th_1)
            __th_3 = xa_be_x64_emit([79, dx, 11], __th_2)
            return xa_be_x64_emit([155, dx, dx, shuf], __th_3)
        else:
            return None
    elif al_equal(ety, "f64"):
        sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr)
        if (sx >= 0):
            if al_num_eq(sx, dx):
                return xa_be_x64_emit([101, dx, dx], st)
            else:
                __th_1 = st
                __th_2 = xa_be_x64_emit([152, dx, sx], __th_1)
                return xa_be_x64_emit([101, dx, dx], __th_2)
        elif al_eq(tag, sym("var")):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_xmm(src_op, dx, loc_map, vmap, fr, None, __th_1)
            return xa_be_x64_emit([101, dx, dx], __th_2)
        else:
            return None
    elif al_equal(ety, "f32"):
        sx = xa_be_x64_v_op_xid(src_op, loc_map, vmap, fr)
        if (sx >= 0):
            return xa_be_x64_emit([155, dx, sx, 0], st)
        elif al_eq(tag, sym("var")):
            __th_1 = st
            __th_2 = xa_be_x64_load_op_xmm_typed(src_op, "f32", dx, loc_map, vmap, fr, None, __th_1)
            return xa_be_x64_emit([155, dx, dx, 0], __th_2)
        else:
            return None
    else:
        return None

# Scalar lane emulation step for `v.min`/`v.max` on integer lanes (`rax`, `r11`) when a vector is spilled, 64-bit or
# narrower than 16 bytes: i8 / i16 / i32 lanes arrive zero-extended, so both are sign-extended first and the compare
# is signed like NEON `smin`/`smax`, wasm `min_s`/`max_s` and alien-air-eval.
def xa_be_x64_simd_int_minmax(opstr, ety, st):
    w = (8 if al_equal(ety, "i8") else (16 if al_equal(ety, "i16") else (32 if al_equal(ety, "i32") else 0)))
    s0 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([145, w, 11, 11], __th_2)
                )(xa_be_x64_emit([145, w, 0, 0], __th_1))
        )(st)
        if (w > 0)
        else st
    )
    cc = ("g" if al_equal(opstr, "v.min") else "l")
    __th_1 = s0
    __th_2 = xa_be_x64_emit([22, 0, 11], __th_1)
    return xa_be_x64_emit([76, cc, 0, 11], __th_2)

# SSE opcode of one emulated f32 (`addss`, `mulss`, or packed `subps`/`minps`/`maxps`, exact on a `movss`-loaded lane
# whose upper lanes are zero) or f64 (`addsd`/`subsd`/`mulsd`/`minsd`/`maxsd`) lane of `v.add`/`v.sub`/`v.mul`/
# `v.min`/`v.max`, or nil.
def xa_be_x64_simd_flt_lane_opc(opstr, ety):
    k = (0 if al_equal(opstr, "v.add") else (1 if al_equal(opstr, "v.sub") else (2 if al_equal(opstr, "v.mul") else (3 if al_equal(opstr, "v.min") else (4 if al_equal(opstr, "v.max") else -1)))))
    if (k < 0):
        return None
    elif al_equal(ety, "f32"):
        return nth(k, [118, 198, 119, 200, 202])
    elif al_equal(ety, "f64"):
        return nth(k, [86, 87, 88, 184, 185])
    else:
        return None

# One emulated f32/f64 lane `a op b` (opcode `opc`, operand order kept so NaN payloads and min/max selection match the
# native packed op): loads lane a at [rbp + d-a] into `tx` and lane b at [rbp + d-b] into `t2`, stores the result to d-a.
def xa_be_x64_simd_flt_lane_binop(opc, ety, d_a, d_b, tx, t2, st):
    f32_p = al_equal(ety, "f32")
    __th_1 = st
    __th_2 = xa_be_x64_emit([(114 if al_truthy(f32_p) else 95), tx, 5, d_a], __th_1)
    __th_3 = xa_be_x64_emit([(114 if al_truthy(f32_p) else 95), t2, 5, d_b], __th_2)
    __th_4 = xa_be_x64_emit([opc, tx, t2], __th_3)
    return xa_be_x64_emit([(115 if al_truthy(f32_p) else 96), 5, d_a, tx], __th_4)

# Zero-alloc pre-check: true iff `insts[i..n)` contains any `v.load` or `v.store` instruction.
# local
def xa_be_x64_vsf_insts_vmem_p(insts: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        op0 = xa_air_inst_op(al_vec_ref(insts, i))
        op = (op0 if stringp(op0) else str(op0))
        if ((al_len(op) >= 6) and
            al_num_eq(al_at(op, 0), 118) and
            (al_equal(op, "v.load") or al_equal(op, "v.store"))):
            return True
        else:
            return xa_be_x64_vsf_insts_vmem_p(insts, al_wrap((i + 1)), n)

# Zero-alloc pre-check across `blocks[b..nb)`: skips use-count map and pick passes on non-SIMD functions.
# local
def xa_be_x64_vsf_has_vmem_p(blocks: list[Any], b: int, nb: int) -> bool:
    if (b >= nb):
        return None
    elif al_truthy((
        lambda is_:
            xa_be_x64_vsf_insts_vmem_p(is_, 0, al_len(is_))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_be_x64_vsf_has_vmem_p(blocks, al_wrap((b + 1)), nb)

# Fold every `o = l.add x (i c)` (either operand order) or `o = l.sub x (i c)`, with o and x i64, into the v.load /
# v.store ops that take o as their byte offset when those are all of o's uses and sit in o's block: each then reads
# `[base + x + c]` (operands `base x (i c)`, a store's value before the tail; xa-be-x64-v-mem-addr) and o's add is
# gone. x is a raw word, never a GC root, and its live range only grows over o's, which disappears, so register
# pressure never rises. Runs right before MIR construction; the rebuilt value table keeps later def positions exact.
def xa_be_x64_vsib_fold_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    if (al_num_eq(nb, 0) or (not al_truthy(xa_be_x64_vsf_has_vmem_p(blocks, 0, nb)))):
        return fn
    else:
        nbs = xa_be_x64_vsf_blks(blocks, 0, nb, xa_air_fn_valtbl(fn), xa_be_x64_count_fn_uses(blocks, nb, None, 0), None, None)
        if (nbs is None):
            return fn
        else:
            return xa_air_opt_rebuild_fn_bi(fn, nbs, xa_air_fn_blkidx(fn))

# Blocks `blocks[b..)` with their vector addresses folded onto `acc`; nil when no block changed.
def xa_be_x64_vsf_blks(blocks, b, nb, valtbl, ucm, acc, chg):
    if (b >= nb):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        n = xa_air_v_ninsts(insts)
        fm = xa_be_x64_vsf_pick(insts, 0, n, valtbl, ucm, {}, {})
        ni = (
            None
            if al_num_eq(al_len(fm), 0)
            else xa_air_list_to_vec(xa_be_x64_vsf_insts(insts, 0, n, fm, None))
        )
        return xa_be_x64_vsf_blks(blocks, al_wrap((b + 1)), nb, valtbl, ucm, cons(
            (
                blk
                if (ni is None)
                else xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ni,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            ),
            acc
        ), (chg if al_truthy(chg) else al_bool((not (ni is None)))))

# Fold candidate of `ins` as `(o x . c)`: `o = l.add x (i c)` (either order) or `o = l.sub x (i c)` (c negated)
# with o and x i64 and c within i32; nil for anything else.
def xa_be_x64_vsf_cand(ins, valtbl):
    op = str(xa_air_inst_op(ins))
    dsts = xa_air_inst_dsts(ins)
    a = xa_air_inst_args(ins)
    if (not ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and
        pairp(dsts) and
        (tail(dsts) is None) and
        al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") and
        pairp(a) and
        pairp(tail(a)) and
        (tail(tail(a)) is None))):
        return None
    else:
        swap = (al_equal(op, "l.add") and al_eq(xa_air_v_op_tag(head(a)), sym("imm-i")))
        xo = (nth(1, a) if al_truthy(swap) else head(a))
        co = (head(a) if al_truthy(swap) else nth(1, a))
        c = (xa_air_v_op_arg1(co) if al_eq(xa_air_v_op_tag(co), sym("imm-i")) else None)
        d = (None if (not numberp(c)) else ((0 - c) if al_equal(op, "l.sub") else c))
        if ((not (d is None)) and
            al_eq(xa_air_v_op_tag(xo), sym("var")) and
            al_truthy(xa_be_x64_i32_fits(d)) and
            al_equal(str(xa_air_v_val_type(xa_air_v_op_arg1(xo), valtbl)), "i64")):
            return cons(xa_air_v_dst_name(head(dsts)), cons(xa_air_v_op_arg1(xo), d))
        else:
            return None

# The offset variable of a v.load `((type T)) base off` or v.store `((type T)) base off val` with no folded
# displacement yet, or nil.
def xa_be_x64_vsf_off_var(ins):
    op = str(xa_air_inst_op(ins))
    a = xa_air_inst_args(ins)
    rem = (tail(a) if (pairp(a) and al_eq(xa_air_v_op_tag(head(a)), sym("imm-type"))) else a)
    k = (2 if al_equal(op, "v.load") else (3 if al_equal(op, "v.store") else 0))
    if ((k > 0) and al_num_eq(xa_list_len(rem), k) and al_eq(xa_air_v_op_tag(nth(1, rem)), sym("var"))):
        return xa_air_v_op_arg1(nth(1, rem))
    else:
        return None

# Scan insts[i..n) collecting fold candidates `cm` (o -> (x . c)) and their vector-offset use counts `km`, then keep
# the candidates (map o -> (x . c)) whose every use (function-wide count `ucm`) is such an offset in this block.
def xa_be_x64_vsf_pick(insts, i, n, valtbl, ucm, cm, km):
    if (i >= n):
        return xa_be_x64_vsf_keep(map_keys(cm), cm, km, ucm, {})
    else:
        ins = xa_air_v_inst_at(insts, i)
        cd = xa_be_x64_vsf_cand(ins, valtbl)
        ov = xa_be_x64_vsf_off_var(ins)
        return xa_be_x64_vsf_pick(insts, al_wrap((i + 1)), n, valtbl, ucm, (cm if (cd is None) else map_put(cm, head(cd), tail(cd))), (
            map_put(km, ov, al_wrap((1 + (km.get(ov) if (ov in km) else 0))))
            if ((not (ov is None)) and (ov in cm))
            else km
        ))

# The candidates of `ks` whose vector-offset use count in `km` equals their whole use count in `ucm`.
def xa_be_x64_vsf_keep(ks, cm, km, ucm, acc):
    if (ks is None):
        return acc
    elif ((head(ks) in km) and al_equal(km.get(head(ks)), xa_be_x64_use_cnt(ucm, head(ks)))):
        return xa_be_x64_vsf_keep(tail(ks), cm, km, ucm, map_put(acc, head(ks), cm.get(head(ks))))
    else:
        return xa_be_x64_vsf_keep(tail(ks), cm, km, ucm, acc)

# insts[i..n) as a list with the folded offsets `fm` applied: their defs dropped, each vector use rewritten to
# `base x ... (i c)`.
def xa_be_x64_vsf_insts(insts, i, n, fm, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        ov = xa_be_x64_vsf_off_var(ins)
        if (pairp(ds) and (tail(ds) is None) and (xa_air_v_dst_name(head(ds)) in fm)):
            return xa_be_x64_vsf_insts(insts, al_wrap((i + 1)), n, fm, acc)
        elif ((not (ov is None)) and (ov in fm)):
            xc = fm.get(ov)
            a = xa_air_inst_args(ins)
            ty_p = al_eq(xa_air_v_op_tag(head(a)), sym("imm-type"))
            rem = (tail(a) if al_truthy(ty_p) else a)
            nrem = cons(head(rem), cons([sym("var"), head(xc)], append(tail(tail(rem)), [[sym("imm-i"), tail(xc)]])))
            return xa_be_x64_vsf_insts(insts, al_wrap((i + 1)), n, fm, cons(
                xa_air_mk_inst(
                    ds,
                    xa_air_inst_op(ins),
                    (cons(head(a), nrem) if al_truthy(ty_p) else nrem),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                ),
                acc
            ))
        else:
            return xa_be_x64_vsf_insts(insts, al_wrap((i + 1)), n, fm, cons(ins, acc))

# Maximum Tier-2 outgoing slot count across all instructions of block `insts` from `i` to `n`.
def xa_be_x64_tier2_max_insts(insts, i, n, tgt, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        m = (
            xa_air_int_tier2_count(xa_air_int_call_layout(ins, tgt))
            if (al_equal(op, "call") or al_equal(op, "call.u"))
            else 0
        )
        return xa_be_x64_tier2_max_insts(insts, al_wrap((i + 1)), n, tgt, (m if (m > acc) else acc))

# Maximum Tier-2 outgoing slot count across all blocks of `blks` from `b` to `nb`.
def xa_be_x64_tier2_max_blks(blks, b, nb, tgt, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        acc1 = xa_be_x64_tier2_max_insts(insts, 0, al_len(insts), tgt, acc)
        return xa_be_x64_tier2_max_blks(blks, al_wrap((b + 1)), nb, tgt, acc1)

# Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x` under `tgt`.
def xa_be_x64_tier2_out_bytes_tgt(x, tgt):
    if ((not (pairp(x) and al_eq(head(x), sym("air-fn")))) or al_truthy(xa_air_int_win64_p(tgt))):
        return 0
    else:
        blks = xa_air_fn_blocks(x)
        return xa_air_int_tier2_bytes(xa_be_x64_tier2_max_blks(blks, 0, al_len(blks), tgt, 0))

# Bytes of the outgoing Tier-2 argument area reserved at the bottom of the frame of AIR function `x`: the 16-byte
# rounded maximum over its Tier-2 call sites, stored in the frame record (`fr-tier2-out-bytes`).
def xa_be_x64_tier2_out_bytes(x):
    if (pairp(x) and
        al_eq(head(x), sym("air-fn")) and
        al_truthy(xa_air_w13b_ends_with_p(xa_air_fn_name(x), "_rmv6"))):
        return 0
    else:
        return xa_be_x64_tier2_out_bytes_tgt(x, xa_air_ra_target_x64())

# True when x86-64 MIR list `xs` loads any incoming Tier-2 parameter from `[rbp + disp]` (`disp >= 16`).
def xa_be_x64_ir_has_tier2_in_p(xs):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        if ((al_num_eq(op, 2) or al_num_eq(op, 95)) and
            pairp(tail(ins)) and
            pairp(tail(tail(ins))) and
            pairp(tail(tail(tail(ins)))) and
            al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) >= 16)):
            return True
        else:
            return xa_be_x64_ir_has_tier2_in_p(tail(xs))

# True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters under `tgt` and must stay framed.
def xa_be_x64_tier2_in_p_tgt(x, tgt):
    if (pairp(x) and al_eq(head(x), sym("air-fn"))):
        return (
            al_bool((not al_truthy(xa_air_int_win64_p(tgt)))) and
            al_bool((xa_air_int_tier2_count(xa_air_int_fn_layout(x, tgt)) > 0))
        )
    elif pairp(x):
        return xa_be_x64_ir_has_tier2_in_p(x)
    else:
        return None

# True when `x` (an AIR function or its MIR list) has incoming Tier-2 parameters and so must stay framed.
def xa_be_x64_tier2_in_p(x):
    if (pairp(x) and
        al_eq(head(x), sym("air-fn")) and
        al_truthy(xa_air_w13b_ends_with_p(xa_air_fn_name(x), "_rmv6"))):
        return None
    else:
        return xa_be_x64_tier2_in_p_tgt(x, xa_air_ra_target_x64())

# Split entry parameters under a `raw-f64-v2` layout `lay` into `(reg-pairs extras has-extra-p t2-loads)`.
def xa_be_x64_entry_split_v2(params, pos, lay, loc_map, vmap, live_m, target, reg_pairs, extras, t2_loads, has_ex):
    if (params is None):
        return [reverse(reg_pairs), reverse(extras), has_ex, reverse(t2_loads)]
    else:
        p = head(params)
        pname = xa_air_v_param_name(p)
        vid0 = xa_air_ra_vmap_get(vmap, pname)
        vid = (-1 if (vid0 is None) else vid0)
        live_p = (xa_be_x64_live_vid_p(live_m, vid) if (vid >= 0) else None)
        loc = (loc_map.get(vid) if al_truthy(live_p) else None)
        slot = xa_air_int_arg_slot(lay, pos)
        kind = head(slot)
        targs = xa_air_ra_tgt_args(target)
        if al_eq(kind, sym("gpr")):
            return xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, (reg_pairs if (loc is None) else cons(cons(loc, nth(nth(1, slot), targs)), reg_pairs)), extras, t2_loads, has_ex)
        elif al_eq(kind, sym("fp")):
            return xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, (reg_pairs if (loc is None) else cons(cons(loc, nth(1, slot)), reg_pairs)), extras, t2_loads, has_ex)
        elif al_eq(kind, sym("tier2")):
            return xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, extras, (t2_loads if (loc is None) else cons(cons(nth(1, slot), loc), t2_loads)), has_ex)
        elif al_eq(kind, sym("extra")):
            return xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, (extras if (loc is None) else cons([nth(1, slot), nth(2, slot), loc], extras)), t2_loads, True)
        else:
            return xa_be_x64_entry_split_v2(tail(params), al_wrap((pos + 1)), lay, loc_map, vmap, live_m, target, reg_pairs, extras, t2_loads, has_ex)

# Emit loads for incoming Tier-2 stack parameters from `[rbp + 16 + 8*j]` into their RA locations.
def xa_be_x64_load_tier2_params(t2_loads, fr, st):
    if (t2_loads is None):
        return st
    else:
        it = head(t2_loads)
        j = head(it)
        xloc = xa_be_x64_resolve_loc(tail(it), fr)
        disp = al_wrap((16 + al_wrap((8 * j))))
        st1 = (xa_be_x64_emit([95, tail(xloc), 5, disp], st) if al_eq(head(xloc), sym("xmm")) else (xa_be_x64_emit([2, tail(xloc), 5, disp], st) if al_eq(head(xloc), sym("gpr")) else (
            lambda __th_1:
                (lambda __th_2: xa_be_x64_store_gpr(xloc, 11, __th_2))(xa_be_x64_emit([2, 11, 5, disp], __th_1))
        )(st)))
        return xa_be_x64_load_tier2_params(tail(t2_loads), fr, st1)

# Emit entry parameter copies for a `raw-f64-v2` function (Tier-1 XMM8..14 + Tier-2 `[rbp + 16 + 8*j]`).
def xa_be_x64_emit_entry_params_v2(air_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, st):
    params = xa_air_fn_params(air_fn)
    live_m = xa_be_x64_fr_live_m(fr)
    lay = xa_air_int_fn_layout(air_fn, target)
    sp = xa_be_x64_entry_split_v2(params, 0, lay, loc_map, vmap, live_m, target, None, None, None, None)
    clo_pairs = xa_be_x64_clo_self_pairs(clo_self_vids, loc_map, live_m, None)
    reg_pairs = xa_append_fast(nth(0, sp), clo_pairs)
    extras = nth(1, sp)
    has_extra_p = nth(2, sp)
    t2_loads = nth(3, sp)
    movs = (None if (reg_pairs is None) else xa_be_x64_resolve_parcopy_fr(reg_pairs, fr))
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("Entry v2 parcopy error: " + nth(1, movs)))
    else:
        __th_1 = st
        __th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, __th_1)
        __th_3 = xa_be_x64_load_extra_params(has_extra_p, extras, fr, __th_2)
        return xa_be_x64_load_tier2_params(t2_loads, fr, __th_3)

# Split call arguments `args` under layout `lay` into `(reg-pairs imm-regs extras n-extra-qwords t2-stores)`.
def xa_be_x64_split_call_args_lay(args, pos, lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, t2_stores):
    if (args is None):
        return [reverse(reg_pairs), reverse(imm_regs), reverse(extras), max_e, reverse(t2_stores)]
    else:
        op = head(args)
        tag = xa_air_v_op_tag(op)
        slot = xa_air_int_arg_slot(lay, pos)
        kind = head(slot)
        targs = xa_air_ra_tgt_args(target)
        if (al_eq(kind, sym("gpr")) or al_eq(kind, sym("fp"))):
            dst_reg = (nth(nth(1, slot), targs) if al_eq(kind, sym("gpr")) else nth(1, slot))
            if al_eq(tag, sym("var")):
                loc = loc_map.get(xa_air_ra_vmap_get(vmap, xa_air_v_op_arg1(op)))
                return xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, cons(cons(dst_reg, loc), reg_pairs), imm_regs, extras, max_e, t2_stores)
            else:
                return xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, cons(cons(dst_reg, op), imm_regs), extras, max_e, t2_stores)
        elif al_eq(kind, sym("tier2")):
            return xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, cons(cons(nth(1, slot), op), t2_stores))
        elif al_eq(kind, sym("extra")):
            ei = nth(1, slot)
            rk = nth(2, slot)
            ne = al_wrap((ei + (2 if al_eq(rk, sym("simd")) else 1)))
            return xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, cons([ei, rk, op], extras), (ne if (ne > max_e) else max_e), t2_stores)
        else:
            return xa_be_x64_split_call_args_lay(tail(args), al_wrap((pos + 1)), lay, vmap, loc_map, target, reg_pairs, imm_regs, extras, max_e, t2_stores)

# Store Tier-2 call arguments into `[rsp + 8*j]` using only scratch `r11` (before Tier-1/ABI register parcopy).
def xa_be_x64_store_tier2_args(t2_stores, loc_map, vmap, fr, data_map, st):
    if (t2_stores is None):
        return st
    else:
        it = head(t2_stores)
        j = head(it)
        op = tail(it)
        disp = al_wrap((8 * j))
        var_p = al_eq(xa_air_v_op_tag(op), sym("var"))
        xloc = (xa_be_x64_vreg_loc(xa_air_v_op_arg1(op), loc_map, vmap, fr) if al_truthy(var_p) else None)
        st1 = (xa_be_x64_emit([96, 4, disp, tail(xloc)], st) if (al_truthy(var_p) and al_eq(head(xloc), sym("xmm"))) else ((
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([3, 4, disp, 11], __th_2)
                )(xa_be_x64_emit([2, 11, 5, tail(xloc)], __th_1))
        )(st) if (al_truthy(var_p) and al_eq(head(xloc), sym("mem"))) else (xa_be_x64_emit([3, 4, disp, tail(xloc)], st) if (al_truthy(var_p) and al_eq(head(xloc), sym("gpr"))) else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_emit([3, 4, disp, 11], __th_2)
                )(xa_be_x64_load_op_gpr(op, 11, loc_map, vmap, fr, None, data_map, __th_1))
        )(st))))
        return xa_be_x64_store_tier2_args(tail(t2_stores), loc_map, vmap, fr, data_map, st1)

# Set up arguments for a direct call or tailcall carrying `(attr abi ...)`: extras -> Tier-2 `[rsp+8j]` -> parcopy.
def xa_be_x64_emit_abi_args_setup(ins, args, extra_pairs, valtbl, loc_map, vmap, fr, data_map, td, is_tail_p, st):
    target = xa_air_ra_target_for_x64_td(td)
    lay = xa_air_int_call_layout(ins, target)
    if (lay is None):
        return xa_be_x64_emit_fixed_args_setup(args, extra_pairs, valtbl, loc_map, vmap, fr, data_map, st)
    else:
        _chk = (
            raise_err("x64 Tier-2 tailcall is forbidden (must demote)")
            if (al_truthy(is_tail_p) and (xa_air_int_tier2_count(lay) > 0))
            else None
        )
        sp = xa_be_x64_split_call_args_lay(args, 0, lay, vmap, loc_map, target, None, None, None, 0, None)
        reg_pairs = xa_append_fast(nth(0, sp), extra_pairs)
        imm_regs = nth(1, sp)
        extras = nth(2, sp)
        n_qwords = nth(3, sp)
        t2_stores = nth(4, sp)
        st1 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_store_tier2_args(t2_stores, loc_map, vmap, fr, data_map, __th_2)
                )(xa_be_x64_store_extra_call_args(extras, n_qwords, loc_map, vmap, fr, data_map, __th_1))
        )(st)
        movs = (None if (reg_pairs is None) else xa_be_x64_resolve_parcopy_fr(reg_pairs, fr))
        if (pairp(movs) and al_eq(head(movs), sym("err"))):
            raise RuntimeError(("ABI call parcopy error: " + nth(1, movs)))
        else:
            __th_1 = st1
            __th_2 = xa_be_x64_emit_parcopy_movs(movs, fr, __th_1)
            return xa_be_x64_load_imm_call_args(imm_regs, loc_map, vmap, fr, data_map, __th_2)

# Receive `raw-mv` call results directly from `xmm0..xmm7` and `rax/rdx/rcx/r8` via parallel copies (zero TC access,
# zero `mv-roots`, zero `gs:[224]` clear).
def xa_be_x64_emit_recv_raw_mv(dsts, loc_map, vmap, fr, st):
    sp = xa_be_x64_split_recv_dsts(dsts, loc_map, vmap, fr, 0, None, None, None, None)
    gpr_ra = nth(0, sp)
    gpr_live = nth(2, sp)
    fp_pairs = nth(3, sp)
    fp_movs = (None if (fp_pairs is None) else xa_be_x64_resolve_parcopy_fr(fp_pairs, fr))
    st1 = (
        raise_err(("raw-mv recv FP parcopy error: " + nth(1, fp_movs)))
        if (pairp(fp_movs) and al_eq(head(fp_movs), sym("err")))
        else xa_be_x64_emit_parcopy_movs(fp_movs, fr, st)
    )
    pairs = xa_be_x64_mv_build_parcopy_123(gpr_ra, gpr_live, 0, None)
    movs = (None if (pairs is None) else xa_air_ra_resolve_parcopy(pairs, "r11"))
    if (pairp(movs) and al_eq(head(movs), sym("err"))):
        raise RuntimeError(("raw-mv recv GPR parcopy error: " + nth(1, movs)))
    else:
        return xa_be_x64_emit_parcopy_movs(movs, fr, st1)

# Lower a direct `call` / `call.u` instruction carrying `(attr abi ...)` (`raw-f64-v2` and/or `raw-mv`).
def xa_be_x64_lower_abi_call(ins, ctx, st, args, dsts, data_map, loc_map, vmap, fr, valtbl):
    rdsts = xa_be_x64_mv_live_dsts(dsts, ctx[8])
    cname = xa_air_v_callee_name(args)
    flbl = xa_be_x64_fn_lbl(cname, ctx[0])
    td = (ctx[13] if (al_len(ctx) > 13) else None)
    rmv_p = xa_air_int_call_raw_mv_p(ins)
    exact_p = (
        al_bool((not al_truthy(rmv_p))) and
        (
            al_bool((xa_list_len(rdsts) > 1)) and
            al_bool((not (xa_air_v_get_attr(xa_air_inst_attrs(ins), "mv-exact") is None)))
        )
    )
    st0 = (
        xa_be_x64_emit([150, 224, 0], st)
        if ((xa_list_len(rdsts) > 1) and (not al_truthy(rmv_p)) and (not al_truthy(exact_p)))
        else st
    )
    st1 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_emit([9, flbl], __th_2)
            )(xa_be_x64_emit_abi_args_setup(ins, tail(args), None, valtbl, loc_map, vmap, fr, data_map, td, None, __th_1))
    )(st0)
    if al_truthy(rmv_p):
        return xa_be_x64_emit_recv_raw_mv(rdsts, loc_map, vmap, fr, st1)
    elif al_truthy(exact_p):
        return xa_be_x64_emit_recv_exact(rdsts, loc_map, vmap, fr, st1)
    else:
        return xa_be_x64_mv_post_clear(dsts, rdsts, xa_be_x64_emit_recv_results(rdsts, loc_map, vmap, fr, st1))

# Win64-aware FP return register ceiling for `raw-mv`: 6 on Win64 (`xmm0..xmm5`), 8 on SysV/Android.
def xa_be_x64_raw_mv_fp_limit(win64_p):
    if al_truthy(win64_p):
        return 6
    else:
        return 8

# Root symbol of x86-64 MIR dumps: versioned `-v2` with mandatory `(ev 1 (air-fn ...) (tier2-v1 ...))` evidence.
def xa_be_x64_mir_dump_root():
    return "xa-air-mir-dump-v2"

# Format a list of strings/symbols separated by spaces.
def xa_be_x64_t2_join(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_be_x64_t2_join(tail(xs), (head(xs) if al_equal(acc, "") else (acc + (" " + head(xs)))))

# Format `(POS REP CLASS LOC)` entries of layout `lay` for parameter reps `preps`.
def xa_be_x64_t2_fmt_layout(preps, lay, pos, acc):
    if (preps is None):
        return xa_be_x64_t2_join(reverse(acc), "")
    else:
        slot = xa_air_int_arg_slot(lay, pos)
        cls = str(head(slot))
        loc = (("(" + (str(nth(1, slot)) + (" " + (str(nth(2, slot)) + ")")))) if al_eq(head(slot), sym("extra")) else (str(nth(1, slot)) if pairp(tail(slot)) else "nil"))
        item = ("(" + (str(pos) + (" " + (str(head(preps)) + (" " + (cls + (" " + (loc + ")"))))))))
        return xa_be_x64_t2_fmt_layout(tail(preps), lay, al_wrap((pos + 1)), cons(item, acc))

# Scan x86-64 MIR `ninsts` before the first call for `[rbp + 16 + 8*j]` Tier-2 entry loads: `(start end (j idx) ...)`.
def xa_be_x64_t2_scan_entry(xs, idx, start, end, acc):
    if (xs is None):
        return [start, end, reverse(acc)]
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        if (al_num_eq(op, 9) or al_num_eq(op, 59)):
            return [start, end, reverse(acc)]
        elif ((al_num_eq(op, 2) or al_num_eq(op, 95)) and
            pairp(tail(tail(tail(ins)))) and
            al_num_eq(nth(2, ins), 5) and
            (nth(3, ins) >= 16) and
            al_num_eq((al_wrap((nth(3, ins) - 16)) % 8), 0)):
            j = al_wrap((al_wrap((nth(3, ins) - 16)) // 8))
            return xa_be_x64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), (idx if (start < 0) else start), al_wrap((idx + 1)), cons([j, idx, nth(1, ins)], acc))
        else:
            return xa_be_x64_t2_scan_entry(tail(xs), al_wrap((idx + 1)), start, end, acc)

# Scan x86-64 MIR `ninsts` for Tier-2 call sites: `(call-idx callee (j store-idx) ...)`.
def xa_be_x64_t2_scan_calls(xs, idx, cur_stores, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        if ((al_num_eq(op, 3) or al_num_eq(op, 96)) and
            pairp(tail(tail(ins))) and
            al_num_eq(nth(1, ins), 4) and
            (nth(2, ins) >= 0) and
            al_num_eq((nth(2, ins) % 8), 0)):
            j = al_wrap((nth(2, ins) // 8))
            return xa_be_x64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cons(cons(j, idx), cur_stores), acc)
        elif (al_num_eq(op, 9) and pairp(tail(ins))):
            return xa_be_x64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), None, (acc if (cur_stores is None) else cons([idx, str(nth(1, ins)), reverse(cur_stores)], acc)))
        elif (al_num_eq(op, 0) or
            al_num_eq(op, 5) or
            al_num_eq(op, 7) or
            al_num_eq(op, 21) or
            al_num_eq(op, 59) or
            al_num_eq(op, 60)):
            return xa_be_x64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), None, acc)
        else:
            return xa_be_x64_t2_scan_calls(tail(xs), al_wrap((idx + 1)), cur_stores, acc)

# Build map `j -> param-name` for incoming Tier-2 slots of `afn` under layout `lay`.
def xa_be_t2_in_vid_map(params, lay, pos, acc):
    if (params is None):
        return acc
    else:
        slot = xa_air_int_arg_slot(lay, pos)
        return xa_be_t2_in_vid_map(tail(params), lay, al_wrap((pos + 1)), (
            map_put(acc, nth(1, slot), str(xa_air_v_param_name(head(params))))
            if (pairp(slot) and al_eq(head(slot), sym("tier2")))
            else acc
        ))

# Printable AIR operand identifier (`var` name or `"_imm"` for immediates) for `tier2-v1` call slot bindings.
def xa_be_t2_op_vid(op):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return str(xa_air_v_op_arg1(op))
    else:
        return "_imm"

# Build map `j -> air-vid` for outgoing Tier-2 argument slots of call args `args` under layout `lay`.
def xa_be_t2_call_vid_map(args, lay, pos, acc):
    if (args is None):
        return acc
    else:
        slot = xa_air_int_arg_slot(lay, pos)
        return xa_be_t2_call_vid_map(tail(args), lay, al_wrap((pos + 1)), (
            map_put(acc, nth(1, slot), xa_be_t2_op_vid(head(args)))
            if (pairp(slot) and al_eq(head(slot), sym("tier2")))
            else acc
        ))

# Collect ordered list of Tier-2 call `j -> air-vid` maps across all blocks of `afn` under `tgt`.
def xa_be_t2_collect_air_calls(blks, b, nb, tgt, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        acc1 = xa_be_t2_collect_air_calls_i(insts, 0, al_len(insts), tgt, acc)
        return xa_be_t2_collect_air_calls(blks, al_wrap((b + 1)), nb, tgt, acc1)

# Helper for xa-be-t2-collect-air-calls over one block's instructions.
def xa_be_t2_collect_air_calls_i(insts, i, n, tgt, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        lay = (xa_air_int_call_layout(ins, tgt) if (al_equal(op, "call") or al_equal(op, "call.u")) else None)
        return xa_be_t2_collect_air_calls_i(insts, al_wrap((i + 1)), n, tgt, (
            cons(xa_be_t2_call_vid_map(tail(xa_air_inst_args(ins)), lay, 0, {}), acc)
            if ((not (lay is None)) and (xa_air_int_tier2_count(lay) > 0))
            else acc
        ))

# Format `(entry-copy START END (J AIR-VID MACH-IDX LOC) ...)` rows from entry-scan output and `in-vmap`.
def xa_be_x64_t2_fmt_entry_rows(rows, in_vmap, acc):
    if (rows is None):
        return xa_be_x64_t2_join(reverse(acc), "")
    else:
        r = head(rows)
        j = nth(0, r)
        vid = (in_vmap.get(j) if (j in in_vmap) else "_")
        return xa_be_x64_t2_fmt_entry_rows(tail(rows), in_vmap, cons(
            ("(" + (str(j) + (" " + (xa_ir_sexp_esc(vid) + (" " + (str(nth(1, r)) + (" " + (str(nth(2, r)) + ")")))))))),
            acc
        ))

# Format `(J AIR-VID MACH-IDX)` slot entries of one call using `cvmap`.
def xa_be_x64_t2_fmt_call_slots(ss, cvmap, acc):
    if (ss is None):
        return xa_be_x64_t2_join(reverse(acc), "")
    else:
        s = head(ss)
        j = head(s)
        vid = (cvmap.get(j) if ((not (cvmap is None)) and (j in cvmap)) else "_")
        return xa_be_x64_t2_fmt_call_slots(tail(ss), cvmap, cons(("(" + (str(j) + (" " + (xa_ir_sexp_esc(vid) + (" " + (str(tail(s)) + ")")))))), acc))

# Format call list entries `(BL-INDEX CALLEE M-CALL (J AIR-VID MACH-IDX) ...)` for `tier2-v1`.
def xa_be_x64_t2_fmt_calls(cs, air_cs, acc):
    if (cs is None):
        return xa_be_x64_t2_join(reverse(acc), "")
    else:
        c = head(cs)
        ss = nth(2, c)
        cvmap = (head(air_cs) if pairp(air_cs) else None)
        sstr = xa_be_x64_t2_fmt_call_slots(ss, cvmap, None)
        item = ("(" + (str(nth(0, c)) + (" \"" + (nth(1, c) + ("\" " + (str(xa_list_len(ss)) + (")" if al_equal(sstr, "") else (" " + (sstr + ")")))))))))
        return xa_be_x64_t2_fmt_calls(tail(cs), (tail(air_cs) if pairp(air_cs) else None), cons(item, acc))

# Build `(tier2-v1 ...)` text for AIR function `afn`, target `tgt`, out-bytes `ob`, entry-scan `ec` and call-scan `cs`.
def xa_be_t2_fmt_section(afn, tgt, ob, ec, cs):
    preps = reverse(xa_air_int_param_types(xa_air_fn_params(afn), None))
    rreps = xa_air_fn_rets(afn)
    conv = xa_air_int_fn_conv(xa_air_fn_attrs(afn))
    lay = xa_air_int_fn_layout(afn, tgt)
    m_in = xa_air_int_tier2_count(lay)
    in_vmap = (xa_be_t2_in_vid_map(xa_air_fn_params(afn), lay, 0, {}) if (m_in > 0) else {})
    blks = xa_air_fn_blocks(afn)
    air_cs = (xa_be_t2_collect_air_calls(blks, 0, al_len(blks), tgt, None) if (ob > 0) else None)
    pstr = xa_be_x64_t2_join(xa_be_t2_str_list(preps, None), "")
    rstr = xa_be_x64_t2_join(xa_be_t2_str_list(rreps, None), "")
    lstr = xa_be_x64_t2_fmt_layout(preps, lay, 0, None)
    s0 = (0 if (nth(0, ec) < 0) else nth(0, ec))
    e0 = nth(1, ec)
    erows = xa_be_x64_t2_fmt_entry_rows(nth(2, ec), in_vmap, None)
    crows = xa_be_x64_t2_fmt_calls(cs, air_cs, None)
    return ("(tier2-v1 (sig (params" + (("" if al_equal(pstr, "") else (" " + pstr)) + (") (rets" + (("" if al_equal(rstr, "") else (" " + rstr)) + (") " + (xa_std_format_sexp(conv) + (") (layout" + (("" if al_equal(lstr, "") else (" " + lstr)) + (") " + (str(m_in) + (" " + (str(ob) + (" (entry-copy " + (str(s0) + (" " + (str(e0) + (("" if al_equal(erows, "") else (" " + erows)) + (") (calls" + (("" if al_equal(crows, "") else (" " + crows)) + "))")))))))))))))))))))

# Convert rep list `xs` into printable strings.
def xa_be_t2_str_list(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_be_t2_str_list(tail(xs), cons(xa_air_fmt_type(head(xs)), acc))

# Collect all RIP-relative rodata labels referenced by `movdqu xmm, [rip+lbl]` (op 180) in `ninsts`.
def xa_be_x64_t2_collect_ro_lbls(insts, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        return xa_be_x64_t2_collect_ro_lbls(tail(insts), (
            map_put(acc, nth(2, ins), True)
            if (pairp(ins) and
                al_equal(head(ins), 180) and
                pairp(tail(ins)) and
                pairp(tail(tail(ins))) and
                stringp(nth(2, ins)))
            else acc
        ))

# Scan reversed `xcmdata` for immutable 16B rodata pool entries `(50) (0 lbl) (46 lo) (46 hi)` whose `lbl` is in `want`.
def xa_be_x64_t2_rodata_scan(xs, want, seen, acc):
    if (xs is None):
        return acc
    else:
        d0 = head(xs)
        r1 = tail(xs)
        if (pairp(d0) and
            al_eq(head(d0), 46) and
            pairp(r1) and
            pairp(head(r1)) and
            al_eq(head(head(r1)), 46) and
            numberp(head(tail(head(r1))))):
            r2 = tail(r1)
            if (pairp(r2) and
                pairp(head(r2)) and
                al_eq(head(head(r2)), 0) and
                stringp(head(tail(head(r2)))) and
                (head(tail(head(r2))) in want) and
                (not (head(tail(head(r2))) in seen)) and
                pairp(tail(r2)) and
                al_equal(head(tail(r2)), [50])):
                lbl = head(tail(head(r2)))
                lo = head(tail(head(r1)))
                row = (" (" + (xa_ir_sexp_esc(lbl) + (" " + (str(lo) + ")"))))
                return xa_be_x64_t2_rodata_scan(tail(r2), want, map_put(seen, lbl, True), (row + acc))
            else:
                return xa_be_x64_t2_rodata_scan(r1, want, seen, acc)
        else:
            return xa_be_x64_t2_rodata_scan(r1, want, seen, acc)

# Format optional ` (rodata (LBL BITS) ...)` evidence section for rodata constants referenced in `ninsts`.
def xa_be_x64_t2_fmt_rodata(ninsts, xcmdata):
    if (xcmdata is None):
        return ""
    else:
        want = xa_be_x64_t2_collect_ro_lbls(ninsts, {})
        if al_num_eq(al_len(want), 0):
            return ""
        else:
            rows = xa_be_x64_t2_rodata_scan(xcmdata, want, {}, "")
            if al_equal(rows, ""):
                return ""
            else:
                return (" (rodata" + (rows + ")"))

# Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts`, target `tgt`,
# and optional `xcmdata` for exact rodata constant pool resolution.
def xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, tgt, xcmdata):
    ob = xa_be_x64_tier2_out_bytes_tgt(afn, tgt)
    m_in = xa_air_int_tier2_count(xa_air_int_fn_layout(afn, tgt))
    ec = (xa_be_x64_t2_scan_entry(ninsts, 0, -1, 0, None) if (m_in > 0) else [0, 0, None])
    cs = (xa_be_x64_t2_scan_calls(ninsts, 0, None, None) if (ob > 0) else None)
    afn_sec = ("(air-fn " + (xa_ir_sexp_esc(xa_air_fn_name(afn)) + ") "))
    ro_sec = (xa_be_x64_t2_fmt_rodata(ninsts, xcmdata) if (ob > 0) else "")
    return (" (ev 1 " + (afn_sec + (xa_be_t2_fmt_section(afn, tgt, ob, ec, cs) + (ro_sec + ")"))))

# Text of the evidence element of one x86-64 `-v2` dump entry for AIR function `afn`, MIR `ninsts` and target `tgt`.
def xa_be_x64_tier2_dump_ev_tgt(afn, ninsts, tgt):
    return xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, tgt, None)

# Text of the evidence element of one x86-64 dump entry for AIR function `afn`, final MIR `ninsts` and `xcmdata`.
def xa_be_x64_tier2_dump_ev_data(afn, ninsts, xcmdata):
    return xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, xa_air_ra_target_x64(), xcmdata)

# Text of the evidence element of one x86-64 dump entry for AIR function `afn` and its final MIR `ninsts`.
def xa_be_x64_tier2_dump_ev(afn, ninsts):
    return xa_be_x64_tier2_dump_ev_tgt_data(afn, ninsts, xa_air_ra_target_x64(), None)

# Resolves the `i`-th destination `xloc` of a multi-dst `l.isa` instruction.
# local
def xa_be_x64_isa_dst_xloc(dsts, i, loc_map, vmap, fr):
    return xa_be_x64_vreg_loc(xa_air_v_dst_name(nth(i, dsts)), loc_map, vmap, fr)

# Lowers x86-64 port I/O (`in8/16/32`, `out8/16/32`) and MSR (`rdmsr`, `wrmsr`) `l.isa` ops.
# local
def xa_be_x64_lower_isa_io(kind, dsts, args, loc_map, vmap, fr, data_map, st):
    if (al_equal(kind, "x64-in8") or al_equal(kind, "x64-in16") or al_equal(kind, "x64-in32")):
        d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr)
        op = (227 if al_equal(kind, "x64-in8") else (228 if al_equal(kind, "x64-in16") else 229))
        s1 = xa_be_x64_load_op_gpr(nth(0, args), 2, loc_map, vmap, fr, None, data_map, st)
        s2 = (s1 if al_num_eq(op, 229) else xa_be_x64_emit([163, 0, 0], s1))
        __th_1 = s2
        __th_2 = xa_be_x64_emit([op], __th_1)
        return xa_be_x64_store_gpr(d0, 0, __th_2)
    elif (al_equal(kind, "x64-out8") or al_equal(kind, "x64-out16") or al_equal(kind, "x64-out32")):
        op = (230 if al_equal(kind, "x64-out8") else (231 if al_equal(kind, "x64-out16") else 232))
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(nth(1, args), 11, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_load_op_gpr(nth(0, args), 2, loc_map, vmap, fr, None, data_map, __th_2)
        __th_4 = xa_be_x64_emit([1, 0, 11], __th_3)
        return xa_be_x64_emit([op], __th_4)
    elif al_equal(kind, "x64-rdmsr"):
        d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr)
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(nth(0, args), 1, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_emit([233], __th_2)
        __th_4 = xa_be_x64_emit([34, 2, 32], __th_3)
        __th_5 = xa_be_x64_emit([25, 0, 2], __th_4)
        return xa_be_x64_store_gpr(d0, 0, __th_5)
    else:
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(nth(1, args), 11, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_load_op_gpr(nth(0, args), 1, loc_map, vmap, fr, None, data_map, __th_2)
        __th_4 = xa_be_x64_emit([1, 0, 11], __th_3)
        __th_5 = xa_be_x64_emit([1, 2, 11], __th_4)
        __th_6 = xa_be_x64_emit([35, 2, 32], __th_5)
        return xa_be_x64_emit([234], __th_6)

# Lowers privileged & ISA x86-64 `l.isa` instructions (`in/out`, `rdmsr/wrmsr`, `cpuid`, `rdtsc`, `rdrand/rdseed`, `hlt`);
# fails closed on any non-x86-64 or unknown ISA kind.
def xa_be_x64_lower_isa(ins, dsts, args, loc_map, vmap, fr, data_map, st):
    ka = xa_air_v_get_attr(xa_air_inst_attrs(ins), "isa")
    kind = (tail(ka) if ((not (ka is None)) and stringp(tail(ka))) else "")
    if (al_equal(kind, "x64-in8") or
        al_equal(kind, "x64-in16") or
        al_equal(kind, "x64-in32") or
        al_equal(kind, "x64-out8") or
        al_equal(kind, "x64-out16") or
        al_equal(kind, "x64-out32") or
        al_equal(kind, "x64-rdmsr") or
        al_equal(kind, "x64-wrmsr")):
        return xa_be_x64_lower_isa_io(kind, dsts, args, loc_map, vmap, fr, data_map, st)
    elif al_equal(kind, "x64-rdtsc"):
        d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr)
        __th_1 = st
        __th_2 = xa_be_x64_emit([68], __th_1)
        __th_3 = xa_be_x64_emit([34, 2, 32], __th_2)
        __th_4 = xa_be_x64_emit([25, 0, 2], __th_3)
        return xa_be_x64_store_gpr(d0, 0, __th_4)
    elif (al_equal(kind, "x64-rdrand") or al_equal(kind, "x64-rdseed")):
        d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr)
        d1 = xa_be_x64_isa_dst_xloc(dsts, 1, loc_map, vmap, fr)
        op = (235 if al_equal(kind, "x64-rdrand") else 236)
        __th_1 = st
        __th_2 = xa_be_x64_emit([op, 0], __th_1)
        __th_3 = xa_be_x64_emit([140, "b", 2], __th_2)
        __th_4 = xa_be_x64_emit([141, 2], __th_3)
        __th_5 = xa_be_x64_emit([1, 11, 2], __th_4)
        __th_6 = xa_be_x64_emit([61, 11], __th_5)
        __th_7 = xa_be_x64_emit([26, 0, 11], __th_6)
        __th_8 = xa_be_x64_emit([1, 11, 2], __th_7)
        __th_9 = xa_be_x64_store_gpr(d0, 0, __th_8)
        return xa_be_x64_store_gpr(d1, 11, __th_9)
    elif al_equal(kind, "x64-cpuid"):
        d0 = xa_be_x64_isa_dst_xloc(dsts, 0, loc_map, vmap, fr)
        d1 = xa_be_x64_isa_dst_xloc(dsts, 1, loc_map, vmap, fr)
        d2 = xa_be_x64_isa_dst_xloc(dsts, 2, loc_map, vmap, fr)
        d3 = xa_be_x64_isa_dst_xloc(dsts, 3, loc_map, vmap, fr)
        t0 = xa_be_x64_fr_tmp0(fr)
        t1 = xa_be_x64_fr_tmp1(fr)
        t2 = xa_be_x64_fr_tmp2(fr)
        __th_1 = st
        __th_2 = xa_be_x64_load_op_gpr(nth(1, args), 11, loc_map, vmap, fr, None, data_map, __th_1)
        __th_3 = xa_be_x64_load_op_gpr(nth(0, args), 0, loc_map, vmap, fr, None, data_map, __th_2)
        __th_4 = xa_be_x64_emit([1, 1, 11], __th_3)
        __th_5 = xa_be_x64_emit([3, 5, t0, 3], __th_4)
        __th_6 = xa_be_x64_emit([103], __th_5)
        __th_7 = xa_be_x64_emit([1, 11, 3], __th_6)
        __th_8 = xa_be_x64_emit([2, 3, 5, t0], __th_7)
        __th_9 = xa_be_x64_emit([3, 5, t2, 11], __th_8)
        __th_10 = xa_be_x64_emit([3, 5, t0, 1], __th_9)
        __th_11 = xa_be_x64_emit([3, 5, t1, 2], __th_10)
        __th_12 = xa_be_x64_store_gpr(d0, 0, __th_11)
        __th_13 = xa_be_x64_emit([2, 11, 5, t2], __th_12)
        __th_14 = xa_be_x64_store_gpr(d1, 11, __th_13)
        __th_15 = xa_be_x64_emit([2, 11, 5, t0], __th_14)
        __th_16 = xa_be_x64_store_gpr(d2, 11, __th_15)
        __th_17 = xa_be_x64_emit([2, 11, 5, t1], __th_16)
        return xa_be_x64_store_gpr(d3, 11, __th_17)
    elif al_equal(kind, "x64-hlt"):
        return xa_be_x64_emit([237], st)
    else:
        raise RuntimeError(("xa_be_x64: unsupported or wrong-arch l.isa kind: " + kind))

# Concatenate a list of raw byte integers into a binary string for `(ascii ...)`.
# local
def xa_md_bytes_loop(bs, acc):
    if (bs is None):
        return bytes_concat(reverse(acc))
    else:
        return xa_md_bytes_loop(tail(bs), cons(bytes_byte(head(bs)), acc))

# Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
# local
def xa_md_emit_bytes(acc, bs):
    return xa_asm(acc, ascii(xa_md_bytes_loop(bs, None)))

# Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
# local
def xa_md_store_u32s(acc, tmp, off, ws):
    if (ws is None):
        return acc
    else:
        return xa_md_store_u32s(xa_asm(acc, mov_ri(tmp, head(ws)), mov_mr32(4, off, tmp)), tmp, (off + 4), tail(ws))

# Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
# local
def xa_md_load_xmm128(acc, xmm, tmp, off, ws):
    return xa_asm(xa_md_store_u32s(acc, tmp, off, ws), movdqu_xm(xmm, 4, off))

# Materialize a 256-bit constant via instructions into `[rsp + off]` and load into `ymm` (clobbers `tmp`).
# local
def xa_md_load_ymm256(acc, ymm, tmp, off, ws):
    return xa_asm(xa_md_store_u32s(acc, tmp, off, ws), vmovdqu_ym(ymm, 4, off))

# Compute optional REX prefix (0 when unnecessary) for two register indices (reg, rm).
# local
def xa_md_rex(reg, rm):
    r = (4 if (reg >= 8) else 0)
    b = (1 if (rm >= 8) else 0)
    if (al_num_eq(r, 0) and al_num_eq(b, 0)):
        return 0
    else:
        return (64 + r + b)

# Compute register-to-register ModRM byte (`11 reg[2:0] rm[2:0]`).
# local
def xa_md_modrm(reg, rm):
    return (192 + ((reg % 8) * 8) + (rm % 8))

# Emit `66 [REX] 0F opc2 ModRM` (pand=0xDB, pmaddwd=0xF5, psadbw=0xF6).
# local
def xa_md_sse2(acc, opc2, dst, src):
    rex = xa_md_rex(dst, src)
    m = xa_md_modrm(dst, src)
    return xa_md_emit_bytes(acc, ([102, 15, opc2, m] if al_num_eq(rex, 0) else [102, rex, 15, opc2, m]))

# Emit `66 [REX] 0F 38 opc3 ModRM` (pmaddubsw=0x04).
# local
def xa_md_sse38(acc, opc3, dst, src):
    rex = xa_md_rex(dst, src)
    m = xa_md_modrm(dst, src)
    return xa_md_emit_bytes(acc, ([102, 15, 56, opc3, m] if al_num_eq(rex, 0) else [102, rex, 15, 56, opc3, m]))

# Emit `pclmulqdq dst, src, imm8` (`66 [REX] 0F 3A 44 ModRM imm8`).
# local
def xa_md_pclmul(acc, dst, src, imm):
    rex = xa_md_rex(dst, src)
    m = xa_md_modrm(dst, src)
    return xa_md_emit_bytes(acc, ([102, 15, 58, 68, m, imm] if al_num_eq(rex, 0) else [102, rex, 15, 58, 68, m, imm]))

# Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslld=0x72/6, psrldq=0x73/3).
# local
def xa_md_sse_shift(acc, opc, ext, dst, imm):
    rex = xa_md_rex(0, dst)
    m = xa_md_modrm(ext, dst)
    return xa_md_emit_bytes(acc, ([102, 15, opc, m, imm] if al_num_eq(rex, 0) else [102, rex, 15, opc, m, imm]))

# Emit a 3-byte VEX instruction (pp=66) with explicit W, L, map (1=0F, 2=0F38, 3=0F3A), vvvv, opcode, reg, rm,
# and optional trailing imm8 (`imm < 0` omits imm8).
# local
def xa_md_vex(acc, mmmmm, w, l, vvvv, opc, reg, rm, imm):
    r_inv = (0 if (reg >= 8) else 128)
    b_inv = (0 if (rm >= 8) else 32)
    b1 = (r_inv + 64 + b_inv + mmmmm)
    b2 = ((w * 128) + ((15 - vvvv) * 8) + (l * 4) + 1)
    m = xa_md_modrm(reg, rm)
    return xa_md_emit_bytes(acc, ([196, b1, b2, opc, m] if (imm < 0) else [196, b1, b2, opc, m, imm]))

# Emit `rt_media_hw_probe(rdi=envp) -> rax`: bit 0 = 1 (probed), bit 1 = PCLMULQDQ, bit 2 = AVX2, bit 3 = SSSE3,
# bit 4 = VPCLMULQDQ (+ AVX2 + OSXSAVE YMM + PCLMULQDQ). `ALIEN_NO_HW_MEDIA=1` forces 1 (portable fallback only);
# `=2` clears AVX2 + VPCLMULQDQ (bits 2, 4) for SSE-only paths; `=3` clears VPCLMULQDQ (bit 4) only.
# local
def xa_rt_media_probe_x64_ir():
    return reverse(
        xa_asm(
            None,
            label("rt_media_hw_probe"),
            mov_ri(6, -1),
            cmp_ri(7, 0),
            jcc("e", 5),
            sub_ri(4, 24),
            mov_ri(0, 1162431553),
            mov_mr32(4, 0, 0),
            mov_ri(0, 1330536270),
            mov_mr32(4, 4, 0),
            mov_ri(0, 1599555679),
            mov_mr32(4, 8, 0),
            mov_ri(0, 1229210957),
            mov_mr32(4, 12, 0),
            mov_ri(0, 65),
            mov_mr8(4, 16, 0),
            mov_ri(0, 61),
            mov_mr8(4, 17, 0),
            mov_rr(8, 7),
            label(1),
            mov_rm(9, 8, 0),
            cmp_ri(9, 0),
            jcc("e", 4),
            add_ri(8, 8),
            mov_rr(10, 4),
            mov_ri(11, 18),
            label(2),
            cmp_ri(11, 0),
            jcc("e", 3),
            movzx_rm8(0, 9, 0),
            movzx_rm8(2, 10, 0),
            cmp_rr(0, 2),
            jcc("ne", 1),
            add_ri(9, 1),
            add_ri(10, 1),
            sub_ri(11, 1),
            jmp(2),
            label(3),
            movzx_rm8(0, 9, 0),
            cmp_ri(0, 0),
            jcc("e", 1),
            movzx_rm8(2, 9, 1),
            cmp_ri(2, 0),
            jcc("ne", 1),
            cmp_ri(0, 49),
            jcc("e", 9),
            cmp_ri(0, 50),
            jcc("e", 10),
            cmp_ri(0, 51),
            jcc("ne", 1),
            mov_ri(6, -17),
            jmp(4),
            label(10),
            mov_ri(6, -21),
            jmp(4),
            label(9),
            add_ri(4, 24),
            mov_ri(0, 1),
            ret(),
            label(4),
            add_ri(4, 24),
            label(5),
            push(3),
            mov_ri(8, 1),
            xor_rr(0, 0),
            cpuid(),
            mov_rr(11, 0),
            cmp_ri(11, 1),
            jcc("b", 8),
            mov_ri(0, 1),
            xor_rr(1, 1),
            cpuid(),
            mov_rr(9, 1),
            test_ri(9, 2),
            jcc("e", 6),
            or_ri(8, 2),
            label(6),
            test_ri(9, 512),
            jcc("e", 7),
            or_ri(8, 8),
            label(7),
            cmp_ri(11, 7),
            jcc("b", 8),
            mov_rr(10, 9),
            and_ri(10, 402653184),
            cmp_ri(10, 402653184),
            jcc("ne", 8),
            xor_rr(1, 1),
            xgetbv(),
            and_ri(0, 6),
            cmp_ri(0, 6),
            jcc("ne", 8),
            mov_ri(0, 7),
            xor_rr(1, 1),
            cpuid(),
            test_ri(3, 32),
            jcc("e", 8),
            or_ri(8, 4),
            test_ri(1, 1024),
            jcc("e", 8),
            test_ri(8, 2),
            jcc("e", 8),
            or_ri(8, 16),
            label(8),
            and_rr(8, 6),
            pop(3),
            mov_rr(0, 8),
            ret()
        )
    )

# Horizontally reduce 8x u32 lanes of `ymm` (0 or 1) into zero-extended 32-bit GPR `dst` (8 or 9) via VEX ops.
# local
def xa_md_adler_avx_hsum(acc, ymm, dst):
    a0 = xa_md_vex(acc, 3, 0, 1, 0, 57, ymm, 7, 1)
    a1 = xa_md_vex(a0, 1, 0, 0, ymm, 254, ymm, 7, -1)
    a2 = xa_md_vex(a1, 1, 0, 0, 0, 112, 7, ymm, 238)
    a3 = xa_md_vex(a2, 1, 0, 0, ymm, 254, ymm, 7, -1)
    a4 = xa_md_vex(a3, 1, 0, 0, 0, 112, 7, ymm, 85)
    a5 = xa_md_vex(a4, 1, 0, 0, ymm, 254, ymm, 7, -1)
    return xa_md_vex(a5, 1, 0, 0, 0, 126, ymm, dst, -1)

# Emit the AVX2 32-byte/iter body of `rt_adler32_hw` (r8=a, r9=b, rsi=ptr, rdx=len32 > 0); jumps to label 9 on exit.
# local
def xa_md_adler_avx_onto(acc):
    a0 = xa_md_load_ymm256(acc, 4, 0, 0, [488513312, 421141276, 353769240, 286397204, 219025168, 151653132, 84281096, 16909060])
    a1 = xa_md_load_ymm256(a0, 5, 0, 0, [65537, 65537, 65537, 65537, 65537, 65537, 65537, 65537])
    a2 = xa_asm(
        a1,
        vpxor_yyy(6, 6, 6),
        label(1),
        mov_rr(10, 2),
        shr_ri(10, 5),
        mov_ri(11, 128),
        cmp_rr(10, 11),
        cmovcc("a", 10, 11),
        mov_rr(11, 10),
        shl_ri(11, 5),
        sub_rr(2, 11)
    )
    a3 = xa_asm(
        xa_md_vex(xa_md_vex(a2, 1, 1, 0, 0, 110, 0, 8, -1), 1, 1, 0, 0, 110, 1, 9, -1),
        vpxor_yyy(2, 2, 2),
        label(2),
        vmovdqu_ym(3, 6, 0),
        vpaddd_yyy(2, 2, 0)
    )
    a4 = xa_md_vex(a3, 1, 0, 1, 3, 246, 7, 6, -1)
    a5 = xa_md_vex(xa_md_vex(xa_asm(a4, vpaddd_yyy(0, 0, 7)), 2, 0, 1, 3, 4, 3, 4, -1), 1, 0, 1, 3, 245, 3, 5, -1)
    a6 = xa_asm(a5, vpaddd_yyy(1, 1, 3), add_ri(6, 32), sub_ri(10, 1), jcc("ne", 2))
    a7 = xa_asm(xa_md_vex(a6, 1, 0, 1, 2, 114, 6, 2, 5), vpaddd_yyy(1, 1, 2))
    a8 = xa_md_adler_avx_hsum(xa_md_adler_avx_hsum(a7, 0, 8), 1, 9)
    return xa_asm(
        a8,
        mov_rr(1, 2),
        mov_ri(11, 65521),
        mov_rr(0, 8),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(8, 2),
        mov_rr(0, 9),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(9, 2),
        mov_rr(2, 1),
        cmp_ri(2, 0),
        jcc("ne", 1),
        vzeroupper(),
        jmp(9)
    )

# Emit the SSSE3 16-byte/iter body of `rt_adler32_hw` (label 5 entry, r8=a, r9=b, rsi=ptr, rdx=len16 > 0).
# local
def xa_md_adler_ssse3_onto(acc):
    a0 = xa_md_load_xmm128(xa_asm(acc, label(5)), 4, 0, 0, [219025168, 151653132, 84281096, 16909060])
    a1 = xa_md_load_xmm128(a0, 5, 0, 0, [65537, 65537, 65537, 65537])
    a2 = xa_asm(
        a1,
        pxor_xx(6, 6),
        label(6),
        mov_rr(10, 2),
        shr_ri(10, 4),
        mov_ri(11, 128),
        cmp_rr(10, 11),
        cmovcc("a", 10, 11),
        mov_rr(11, 10),
        shl_ri(11, 4),
        sub_rr(2, 11),
        movq_xr(0, 8),
        movq_xr(1, 9),
        pxor_xx(2, 2),
        label(7),
        movdqu_xm(3, 6, 0),
        paddd_xx(2, 0),
        movdqa_xx(7, 3)
    )
    a3 = xa_md_sse2(xa_md_sse38(xa_asm(xa_md_sse2(a2, 246, 7, 6), paddd_xx(0, 7)), 4, 3, 4), 245, 3, 5)
    a4 = xa_asm(
        xa_md_sse_shift(xa_asm(a3, paddd_xx(1, 3), add_ri(6, 16), sub_ri(10, 1), jcc("ne", 7)), 114, 6, 2, 4),
        paddd_xx(1, 2),
        pshufd_xxi(7, 0, 238),
        paddd_xx(0, 7),
        pshufd_xxi(7, 0, 85),
        paddd_xx(0, 7)
    )
    a5 = xa_md_emit_bytes(a4, [102, 65, 15, 126, 192])
    a6 = xa_asm(a5, pshufd_xxi(7, 1, 238), paddd_xx(1, 7), pshufd_xxi(7, 1, 85), paddd_xx(1, 7))
    a7 = xa_md_emit_bytes(a6, [102, 65, 15, 126, 201])
    return xa_asm(
        a7,
        mov_rr(1, 2),
        mov_ri(11, 65521),
        mov_rr(0, 8),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(8, 2),
        mov_rr(0, 9),
        xor_rr(2, 2),
        div_r(11),
        mov_rr(9, 2),
        mov_rr(2, 1),
        cmp_ri(2, 0),
        jcc("ne", 6)
    )

# Emit `rt_adler32_hw(rdi=state_u32, rsi=ptr, rdx=len, rcx=mode) -> rax=state_u32`.
# mode == 2 runs AVX2 32B/iter (len % 32 == 0, len >= 32); mode == 1 runs SSSE3 16B/iter (len % 16 == 0, len >= 16).
# local
def xa_rt_adler32_x64_ir():
    a0 = xa_asm(
        None,
        label("rt_adler32_hw"),
        sub_ri(4, 40),
        mov_rr(8, 7),
        and_ri(8, 65535),
        mov_rr(9, 7),
        shr_ri(9, 16),
        and_ri(9, 65535),
        cmp_ri(1, 2),
        jcc("ne", 5)
    )
    a1 = xa_md_adler_ssse3_onto(xa_md_adler_avx_onto(a0))
    return reverse(xa_asm(a1, label(9), shl_ri(9, 16), or_rr(9, 8), mov_rr(0, 9), add_ri(4, 40), ret()))

# Dispatch hand-assembled x86-64 SysV `x64-hw-leaf` runtime leaves by routine name.
def xa_x64_media_leaf_ir(fname):
    r4 = xa_x64_r4_media_leaf_ir(fname)
    if (not (r4 is None)):
        return r4
    elif al_equal(fname, "rt_media_hw_probe"):
        return xa_rt_media_probe_x64_ir()
    elif al_equal(fname, "rt_crc32_ieee_hw"):
        return xa_x64_crc32_ieee_ir()
    elif al_equal(fname, "rt_adler32_hw"):
        return xa_rt_adler32_x64_ir()
    else:
        raise RuntimeError(("xa-x64-media-leaf-ir: unknown x64-hw-leaf " + fname))

# Shift every numeric local label (0=label, 5=jcc, 7=jmp) in a media leaf IR by `base` so labels stay unique across chunks.
# local
def xa_md_rebase_lbls(ir, base, acc):
    if (ir is None):
        return reverse(acc)
    else:
        ins = head(ir)
        op = head(ins)
        ni = ([op, al_wrap((base + nth(1, ins)))] if ((al_num_eq(op, 0) or al_num_eq(op, 7)) and numberp(nth(1, ins))) else ([op, nth(1, ins), al_wrap((base + nth(2, ins)))] if (al_num_eq(op, 5) and numberp(nth(2, ins))) else ins))
        return xa_md_rebase_lbls(tail(ir), base, cons(ni, acc))

# Compile one `x64-hw-leaf` media routine, reserving 2048 unique numeric labels in `cmod` so XAO and .o bundles never collide.
def xa_x64_compile_media_leaf(fname, cmod):
    bl = xa_be_x64_reserve_blk_lbls(2048, cmod)
    base = head(bl)
    cmod2 = tail(bl)
    cmod3 = (xa_r5x_vp8_p4_shuf_data(cmod2) if al_equal(fname, "rt_r5_vp8_lpf_hw") else cmod2)
    ir = xa_md_rebase_lbls(xa_x64_media_leaf_ir(fname), base, None)
    return xa_air_ok([ir, cmod3, [0, 0, 0, sym("fast"), [None, 0, True, 0]]])

# Emit one 4-round Intel SHA-NI SHA-1 group g (0..19) with interleaved message-schedule expansion onto reversed acc.
# local
def xa_be_x64_sha1_group(g, acc):
    m0 = (3 + (g & 3))
    m1 = (3 + ((g + 1) & 3))
    m2 = (3 + ((g + 2) & 3))
    m3 = (3 + ((g + 3) & 3))
    e_cur = (1 if al_num_eq((g & 1), 0) else 2)
    e_nxt = (2 if al_num_eq((g & 1), 0) else 1)
    imm = al_div(g, 5)
    a1 = (cons([156, m0, 9], cons([81, m0, 6, (g * 16)], acc)) if (g < 4) else acc)
    a2 = (cons([154, 1, 3], a1) if al_num_eq(g, 0) else cons([240, e_cur, m0], a1))
    a3 = cons([152, e_nxt, 0], a2)
    a4 = (cons([242, m1, m0], a3) if ((g >= 3) and (g <= 18)) else a3)
    a5 = cons([239, 0, e_cur, imm], a4)
    a6 = (cons([241, m3, m0], a5) if ((g >= 1) and (g <= 16)) else a5)
    if ((g >= 2) and (g <= 17)):
        return cons([168, m2, m0], a6)
    else:
        return a6

# Tail-recursively emit all 20 4-round SHA-NI SHA-1 groups (rounds 0..79).
# local
def xa_be_x64_sha1_groups(g, acc):
    if (g >= 20):
        return acc
    else:
        return xa_be_x64_sha1_groups((g + 1), xa_be_x64_sha1_group(g, acc))

# Emit the frameless x86-64 SHA-NI multi-block SHA-1 leaf `rt_sha1_blocks_shani(rdi=st_u32x5, rsi=msg, rdx=nblks)`;
# preserves all callee-saved registers and zeroes rax and xmm0..xmm9 before returning.
def xa_be_x64_sha1_hw_ir(lbl, l_lp, l_ret):
    __th_1 = [
        [152, 8, 1],
        [152, 7, 0],
        [0, l_lp],
        [155, 9, 9, 27],
        [180, 9, "m4b_shani_shuf"],
        [155, 1, 1, 21],
        [79, 1, 0],
        [135, 0, 7, 16],
        [155, 0, 0, 27],
        [81, 0, 7, 0],
        [5, "le", l_ret],
        [10, 2, 0],
        [0, lbl]
    ]
    __th_2 = xa_be_x64_sha1_groups(0, __th_1)
    __th_3 = xa_rev_prepend(
        [
            [240, 1, 8],
            [154, 0, 7],
            [11, 6, 64],
            [12, 2, 1],
            [5, "ne", l_lp],
            [155, 0, 0, 27],
            [151, 7, 0, 0],
            [155, 1, 1, 27],
            [80, 0, 1],
            [136, 7, 16, 0],
            [163, 0, 0],
            [168, 0, 0],
            [168, 1, 1],
            [168, 2, 2],
            [168, 3, 3],
            [168, 4, 4],
            [168, 5, 5],
            [168, 6, 6],
            [168, 7, 7],
            [168, 8, 8],
            [168, 9, 9],
            [0, l_ret],
            [21]
        ],
        __th_2
    )
    return reverse(__th_3)

# Materialize the exact fallback as a normal ABI call, not an instruction-selection side effect.
# local
def xa_be_x64_fpx_cold(ins, ds, ptr, raw, ret):
    op = xa_air_inst_op(ins)
    ty = xa_air_v_dst_type(head(ds))
    packed = xa_air_v_vec_type_p(ty)
    nm = xa_air_fpx_soft_helper(
        op,
        (str(nth(1, ty)) if al_truthy(packed) else str(ty)),
        (nth(2, ty) if al_truthy(packed) else 1)
    )
    _ok = (True if al_truthy(nm) else raise_err(("no x64 FP software helper for " + op)))
    if al_truthy(packed):
        return xa_be_x64_fpx_scratch(ins, ds, ptr, raw, ret, nm)
    else:
        return [
            xa_air_mk_inst(
                ds,
                "call.rt",
                cons([sym("imm-sym"), nm], xa_air_inst_args(ins)),
                None,
                xa_air_inst_src(ins),
                [["nogc", True]]
            )
        ]

# Pass a dispatch-arm result to the original SSA destination, now a parameter of the join block.
# local
def xa_be_x64_fpx_jump(join, value):
    return xa_air_mk_term("jump", [[sym("blk-ref"), join, [[sym("var"), value]]]], None, None)

# Append the guard and two arms, retaining the original block's entry identity and its handler/cold metadata. The
# guard reads `feature`'s cached flag right before its test, so no call separates them (byte-grounded guard dataflow).
# local
def xa_be_x64_fpx_split(ins, marker, fn, n, blk, rev, out, feature):
    r = xa_be_x64_fpx_fresh("w13f_", n, fn)
    h = xa_be_x64_fpx_fresh("w13h_", tail(r), fn)
    c = xa_be_x64_fpx_fresh("w13c_", tail(h), fn)
    j = xa_be_x64_fpx_fresh("w13j_", tail(c), fn)
    hv = xa_be_x64_fpx_fresh("w13hv_", tail(j), fn)
    cv = xa_be_x64_fpx_fresh("w13cv_", tail(hv), fn)
    p = xa_be_x64_fpx_fresh("w13p_", tail(cv), fn)
    raw = xa_be_x64_fpx_fresh("w13raw_", tail(p), fn)
    g = xa_be_x64_fpx_fresh("w13g_", tail(raw), fn)
    q = xa_be_x64_fpx_fresh("w13q_", tail(g), fn)
    qp = xa_be_x64_fpx_fresh("w13qp_", tail(q), fn)
    n1 = tail(qp)
    ds = xa_air_inst_dsts(ins)
    ty = xa_air_v_dst_type(head(ds))
    ha = [[head(hv), ty]]
    ca = [[head(cv), ty]]
    src = xa_air_inst_src(ins)
    attrs = xa_air_blk_attrs(blk)
    test = xa_air_mk_inst(
        [[head(r), "b1"]],
        "l.ne",
        [[sym("var"), head(g)], [sym("imm-i"), 0]],
        None,
        None,
        None
    )
    tm = xa_air_mk_term(
        "br",
        [[sym("var"), head(r)], [sym("blk-ref"), head(h), None], [sym("blk-ref"), head(c), None]],
        src,
        None
    )
    entry = xa_air_mk_blk(
        -1,
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_list_to_vec(reverse(cons(test, cons(xa_be_x64_fpx_read(head(g), feature), rev)))),
        tm,
        attrs
    )
    hot = xa_air_mk_blk(
        -1,
        head(h),
        None,
        [xa_air_mk_inst(ha, xa_air_inst_op(ins), xa_air_inst_args(ins), None, src, [[marker]])],
        xa_be_x64_fpx_jump(head(j), head(hv)),
        None
    )
    cold = xa_air_mk_blk(
        -1,
        head(c),
        None,
        xa_air_list_to_vec(xa_be_x64_fpx_cold(ins, ca, head(p), head(raw), cons(head(q), head(qp)))),
        xa_be_x64_fpx_jump(head(j), head(cv)),
        ["cold"]
    )
    join = xa_air_mk_blk(
        -1,
        head(j),
        ds,
        None,
        xa_air_blk_term(blk),
        (["cold"] if al_truthy(xa_air_v_has_attr_p(attrs, "cold")) else None)
    )
    return [join, n1, cons(cold, cons(hot, cons(entry, out)))]

# Scalarize sub-128-bit FP vectors, exposing each fused lane to legalization: `(vec n lane-insts stores)`, reversed.
# local
def xa_be_x64_fpx_lanes(ins, fn, lane, ety, nb, p, n, rev, stores):
    if (al_wrap((lane * nb)) >= xa_be_x64_fpx_width(ins)):
        return [n, rev, stores]
    else:
        a = xa_be_x64_fpx_fresh("w13a_", n, fn)
        b = xa_be_x64_fpx_fresh("w13b_", tail(a), fn)
        c = xa_be_x64_fpx_fresh("w13d_", tail(b), fn)
        r = xa_be_x64_fpx_fresh("w13r_", tail(c), fn)
        args = xa_air_inst_args(ins)
        ty = [sym("imm-type"), ety]
        idx = [sym("imm-i"), lane]
        ia = xa_air_mk_inst([[head(a), ety]], "v.extract", [ty, head(args), idx], None, None, None)
        ib = xa_air_mk_inst([[head(b), ety]], "v.extract", [ty, nth(1, args), idx], None, None, None)
        ic = xa_air_mk_inst([[head(c), ety]], "v.extract", [ty, nth(2, args), idx], None, None, None)
        rv = [sym("var"), head(r)]
        f = xa_air_mk_inst(
            [[head(r), ety]],
            "l.fma",
            [[sym("var"), head(a)], [sym("var"), head(b)], [sym("var"), head(c)]],
            None,
            xa_air_inst_src(ins),
            None
        )
        s = xa_air_mk_inst(None, "l.store", [ty, p, [sym("imm-i"), al_wrap((lane * nb))], rv], None, None, None)
        return xa_be_x64_fpx_lanes(ins, fn, al_wrap((lane + 1)), ety, nb, p, tail(r), cons(f, cons(ic, cons(ib, cons(ia, rev)))), cons(s, stores))

# Reserve a new stack slot per scalarized vector so the final reload can recover the original vector result. The slot
# is taken after every lane is fused, so its address never lives across a lane's software fallback call.
# local
def xa_be_x64_fpx_scalarize(ins, fn, n):
    ds = xa_air_inst_dsts(ins)
    ty = xa_air_v_dst_type(head(ds))
    ety = str(nth(1, ty))
    p = xa_be_x64_fpx_fresh("w13p_", n, fn)
    v = [sym("var"), head(p)]
    alloc = xa_air_mk_inst([[head(p), "ptr"]], "l.alloca", [[sym("imm-i"), 16]], None, None, None)
    r = xa_be_x64_fpx_lanes(ins, fn, 0, ety, (4 if al_equal(ety, "f32") else 8), v, tail(p), None, None)
    ld = xa_air_mk_inst(ds, "v.load", [[sym("imm-type"), ty], v, [sym("imm-i"), 0]], None, None, None)
    return cons(
        al_at(r, 0),
        xa_append_fast(reverse(al_at(r, 1)), cons(alloc, xa_append_fast(reverse(al_at(r, 2)), [ld])))
    )

# Consume one original block's instructions, splicing in cold calls and SSA joins as necessary.
# local
def xa_be_x64_fpx_rewrite(is_, fn, blk, flags, n, rev, out):
    if (is_ is None):
        return [
            n,
            cons(
                xa_air_mk_blk(
                    -1,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_list_to_vec(reverse(rev)),
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                ),
                out
            )
        ]
    else:
        ins = head(is_)
        op = xa_air_inst_op(ins)
        w = xa_be_x64_fpx_width(ins)
        marker = xa_be_x64_fpx_marker(op, w)
        if al_truthy(marker):
            r = xa_be_x64_fpx_split(ins, marker, fn, n, blk, rev, out, al_at(flags, (1 if al_equal(marker, "f16c") else (2 if al_equal(marker, "sse41") else 0))))
            return xa_be_x64_fpx_rewrite(tail(is_), fn, al_at(r, 0), flags, al_at(r, 1), None, al_at(r, 2))
        elif ((w > 0) and (w < 16)):
            r = xa_be_x64_fpx_scalarize(ins, fn, n)
            return xa_be_x64_fpx_rewrite(xa_append_fast(tail(r), tail(is_)), fn, blk, flags, head(r), rev, out)
        elif ((w > 0) and (not al_num_eq(w, 32))):
            raise RuntimeError("x64 FP FMA vector width is not representable")
        else:
            return xa_be_x64_fpx_rewrite(tail(is_), fn, blk, flags, n, cons(ins, rev), out)

# Cache definitions needed to recognize both direct CPU queries and compares with a folded offset-zero load.
# local
def xa_be_x64_fpx_defs(bs, b, i, defs, mask):
    if (b >= xa_air_v_nblks(bs)):
        return cons(defs, mask)
    else:
        is_ = xa_air_blk_insts(xa_air_v_blk_at(bs, b))
        if (i >= xa_air_v_ninsts(is_)):
            return xa_be_x64_fpx_defs(bs, al_wrap((b + 1)), 0, defs, mask)
        else:
            in_ = xa_air_v_inst_at(is_, i)
            op = xa_air_inst_op(in_)
            w = xa_be_x64_fpx_width(in_)
            marker = xa_be_x64_fpx_marker(op, w)
            d = (
                xa_sb_put(xa_air_v_dst_name(head(xa_air_inst_dsts(in_))), in_, defs)
                if (al_equal(op, "l.ne") or al_equal(op, "l.eq") or al_equal(op, "l.cpu.has"))
                else defs
            )
            bit = (2 if al_equal(marker, "f16c") else (8 if al_equal(marker, "sse41") else (1 if (al_truthy(marker) or ((w > 0) and (w < 16))) else (4 if (al_equal(op, "l.cpu.has") and al_truthy(xa_be_x64_cpu_has_flag_p(xa_air_inst_args(in_)))) else 0))))
            return xa_be_x64_fpx_defs(bs, b, al_wrap((i + 1)), d, (mask | (bit & (mask | 15))))

# Is this SSA operand the result of the canonical AVX2/FMA flag read?
# local
def xa_be_x64_fpx_avx_read_p(a, defs):
    v = xa_be_x64_fpx_var(a)
    if (v is None):
        return None
    else:
        in_ = xa_sb_get_val(v, defs)
        return (
            (
                (
                    lambda f:
                        (stringp(f) and al_equal(string_downcase(f), "avx2-fma"))
                )(xa_air_v_op_arg1(head(xa_air_inst_args(in_))))
                if al_equal(xa_air_inst_op(in_), "l.cpu.has")
                else None
            )
            if al_truthy(in_)
            else None
        )

# Return the proven edge's position in a branch, allowing either operand order in the zero comparison.
# local
def xa_be_x64_fpx_guard_edge(tm, defs):
    a = xa_air_term_args(tm)
    v = xa_be_x64_fpx_var(head(a))
    if ((v is None) or (not al_equal(xa_air_term_op(tm), "br"))):
        return None
    else:
        in_ = xa_sb_get_val(v, defs)
        op = (xa_air_inst_op(in_) if al_truthy(in_) else None)
        as_ = (xa_air_inst_args(in_) if al_truthy(in_) else None)
        if al_truthy(xa_be_x64_fpx_avx_read_p(head(a), defs)):
            return 1
        elif ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            ((al_equal(head(as_), [sym("imm-i"), 0]) and
                    al_truthy(xa_be_x64_fpx_avx_read_p(nth(1, as_), defs))) or
                (al_equal(nth(1, as_), [sym("imm-i"), 0]) and
                    al_truthy(xa_be_x64_fpx_avx_read_p(head(as_), defs))))):
            if al_equal(op, "l.ne"):
                return 1
            else:
                return 2
        else:
            return None

# Compute reachability after removing feature-true edges. Handler entries are independent conservative roots.
# local
def xa_be_x64_fpx_unproven(wl, seen, bs, bi, defs):
    if (wl is None):
        return seen
    else:
        b = head(wl)
        if al_truthy(xa_sb_get_val(b, seen)):
            return xa_be_x64_fpx_unproven(tail(wl), seen, bs, bi, defs)
        else:
            blk = xa_air_v_blk_at(bs, b)
            tm = xa_air_blk_term(blk)
            edge = xa_be_x64_fpx_guard_edge(tm, defs)
            succ = (
                (
                    lambda r:
                        (
                            lambda k:
                                (
                                    lambda is_:
                                        (
                                            lambda old:
                                                xa_air_opt_blk_succs_insts(
                                                    is_,
                                                    0,
                                                    xa_air_v_ninsts(is_),
                                                    bi,
                                                    old,
                                                    None,
                                                    (1 if al_truthy(old) else 0)
                                                )
                                        )((None if (k is None) else [k]))
                                )(xa_air_blk_insts(blk))
                        )(xa_sb_get_val(xa_air_v_op_arg1(r), bi))
                )(nth(al_wrap((3 - edge)), xa_air_term_args(tm)))
                if al_truthy(edge)
                else xa_air_opt_blk_succs(blk, bi)
            )
            return xa_be_x64_fpx_unproven(xa_append_fast(succ, tail(wl)), xa_sb_put(b, True, seen), bs, bi, defs)

# Seed all exceptional entries, even if their only normal predecessor holds a proof.
# local
def xa_be_x64_fpx_entries(bs, b, rev):
    if (b >= xa_air_v_nblks(bs)):
        return rev
    else:
        return xa_be_x64_fpx_entries(bs, al_wrap((b + 1)), (
            cons(b, rev)
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(bs, b)), "handler"))
            else rev
        ))

# Record potential address references, independent of guard dominance.
# local
def xa_be_x64_fpx_symbol_refs(a, rev):
    if (a is None):
        return rev
    else:
        o = head(a)
        tag = xa_air_v_op_tag(o)
        if (al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-data"))):
            return xa_be_x64_fpx_symbol_refs(tail(a), cons(xa_air_v_op_arg1(o), rev))
        elif al_eq(tag, sym("blk-ref")):
            return xa_be_x64_fpx_symbol_refs(xa_append_fast(xa_air_v_op_arg2(o), tail(a)), rev)
        elif al_eq(tag, sym("sw-arm")):
            return xa_be_x64_fpx_symbol_refs(cons(xa_air_v_op_arg2(o), tail(a)), rev)
        else:
            return xa_be_x64_fpx_symbol_refs(tail(a), rev)

# Byte width of an AIR `(vec elem n)` type, or 0 for non-vector types.
# local
def xa_be_x64_fpx_vec_bytes(ty):
    if (not al_truthy(xa_air_v_vec_type_p(ty))):
        return 0
    else:
        e = str(nth(1, ty))
        n = nth(2, ty)
        return al_wrap((n * (8 if (al_equal(e, "f64") or al_equal(e, "i64") or al_equal(e, "u64")) else (4 if (al_equal(e, "f32") or al_equal(e, "i32") or al_equal(e, "u32")) else (2 if (al_equal(e, "i16") or al_equal(e, "u16") or al_equal(e, "f16")) else (1 if (al_equal(e, "i8") or al_equal(e, "u8")) else 0))))))

# True when a runtime AIR instruction uses a 256-bit (32-byte) vector type (AVX2 YMM), requiring `avx2-fma`.
# local
def xa_be_x64_fpx_avx2_seed_p(ins):
    op = xa_air_inst_op(ins)
    return (
        (
            (
                (
                    (
                        lambda ds, as_:
                            (
                                (pairp(ds) and al_bool(al_num_eq(xa_be_x64_fpx_vec_bytes(xa_air_v_dst_type(head(ds))), 32))) or
                                (
                                    pairp(as_) and
                                    (
                                        al_eq(xa_air_v_op_tag(head(as_)), sym("imm-type")) and
                                        al_bool(al_num_eq(xa_be_x64_fpx_vec_bytes(xa_air_v_op_arg1(head(as_))), 32))
                                    )
                                )
                            )
                    )(xa_air_inst_dsts(ins), xa_air_inst_args(ins))
                    if al_num_eq(al_at(op, 1), 46)
                    else None
                )
                if al_num_eq(al_at(op, 0), 118)
                else None
            )
            if (al_len(op) >= 2)
            else None
        )
        if stringp(op)
        else None
    )

# Collect seeds, unproven direct calls, and forbidden address references from one program point.
# local
def xa_be_x64_fpx_summary_op(op, a, ins, unproven, runtime, r):
    rt = (al_equal(op, "call.rt") or al_equal(op, "tailcall.rt"))
    direct = (
        rt
        if al_truthy(rt)
        else (
            al_equal(op, "call") or
            (al_equal(op, "call.u") or (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")))
        )
    )
    target = (xa_air_v_callee_name(a) if al_truthy(direct) else None)
    seed = (
        (
            (
                True
                if al_num_eq(xa_be_x64_fpx_width(ins), 32)
                else (xa_be_x64_fpx_avx2_seed_p(ins) if al_truthy(runtime) else None)
            )
            if al_truthy(ins)
            else None
        )
        if al_truthy(unproven)
        else None
    )
    cl = (
        (target if al_truthy((rt if al_truthy(rt) else runtime)) else None)
        if al_truthy(unproven)
        else None
    )
    refs = xa_be_x64_fpx_symbol_refs((tail(a) if al_truthy(target) else a), al_at(r, 2))
    if (al_truthy(seed) or al_truthy(cl) or (not al_eq(refs, al_at(r, 2)))):
        return [
            al_or(al_at(r, 0), lambda: seed),
            (cons(target, al_at(r, 1)) if al_truthy(cl) else al_at(r, 1)),
            refs
        ]
    else:
        return r

# Build the precondition summary without trusting labels, routine suffixes or already attached fpre attributes.
# local
def xa_be_x64_fpx_summary_walk(bs, b, i, unproven, reachable, runtime, r):
    if (b >= xa_air_v_nblks(bs)):
        return r
    else:
        blk = xa_air_v_blk_at(bs, b)
        is_ = xa_air_blk_insts(blk)
        u = (
            True
            if (reachable is None)
            else al_or(xa_sb_get_val(b, unproven), lambda: al_bool((not al_truthy(xa_sb_get_val(b, reachable)))))
        )
        if (i >= xa_air_v_ninsts(is_)):
            tm = xa_air_blk_term(blk)
            return xa_be_x64_fpx_summary_walk(bs, al_wrap((b + 1)), 0, unproven, reachable, runtime, xa_be_x64_fpx_summary_op(xa_air_term_op(tm), xa_air_term_args(tm), None, u, runtime, r))
        else:
            in_ = xa_air_v_inst_at(is_, i)
            return xa_be_x64_fpx_summary_walk(bs, b, al_wrap((i + 1)), unproven, reachable, runtime, xa_be_x64_fpx_summary_op(xa_air_inst_op(in_), xa_air_inst_args(in_), in_, u, runtime, r))

# Derive a conservative feature requirement even for dead code, which is still selected and may be emitted.
# local
def xa_be_x64_fpx_summary(fn, info, runtime):
    bs = xa_air_fn_blocks(fn)
    initial = [None, None, None]
    if al_num_eq((tail(info) & 4), 0):
        return xa_be_x64_fpx_summary_walk(bs, 0, 0, None, None, runtime, initial)
    else:
        bi = xa_air_fn_blkidx(fn)
        entries = xa_be_x64_fpx_entries(bs, 0, [0])
        reachable = xa_be_x64_fpx_unproven(entries, {}, bs, bi, None)
        u = xa_be_x64_fpx_unproven(entries, {}, bs, bi, head(info))
        return xa_be_x64_fpx_summary_walk(bs, 0, 0, u, reachable, runtime, initial)

# Summarize all internal runtime bodies before computing the backwards closure of unguarded calls.
# local
def xa_be_x64_fpx_summaries(fns, rev):
    if (fns is None):
        return rev
    else:
        orig = head(fns)
        fn = xa_be_x64_fpx_fold(orig)
        info = xa_be_x64_fpx_defs(xa_air_fn_blocks(fn), 0, 0, None, 0)
        return xa_be_x64_fpx_summaries(tail(fns), cons(cons(orig, xa_be_x64_fpx_summary(fn, info, True)), rev))

# Find a referenced member of the current closure, or nil.
# local
def xa_be_x64_fpx_member(xs, members):
    if (xs is None):
        return None
    elif al_truthy(xa_sb_get_val(head(xs), members)):
        return head(xs)
    else:
        return xa_be_x64_fpx_member(tail(xs), members)

# One monotone pass adds direct FMA seeds and callers whose unproven paths already reach a seed.
# local
def xa_be_x64_fpx_grow(rows, p):
    if (rows is None):
        return p
    else:
        r = tail(head(rows))
        nm = xa_air_fn_name(head(head(rows)))
        return xa_be_x64_fpx_grow(tail(rows), (
            xa_sb_put(nm, True, p)
            if (al_truthy(al_at(r, 0)) or al_truthy(xa_be_x64_fpx_member(al_at(r, 1), p)))
            else p
        ))

# Finish the closure; an address use or alternate/external entry invalidates a computed precondition.
# local
def xa_be_x64_fpx_close(rows, p):
    next = xa_be_x64_fpx_grow(rows, p)
    if al_num_eq(al_len(p), al_len(next)):
        return next
    else:
        return xa_be_x64_fpx_close(rows, next)

# Refuse any address reference to a restricted entry, including pointers held in runtime data.
# local
def xa_be_x64_fpx_data_check(tree, p, stk):
    if pairp(tree):
        return xa_be_x64_fpx_data_check(head(tree), p, cons(tail(tree), stk))
    elif ((stringp(tree) or symbolp(tree)) and al_truthy(xa_sb_get_val(str(tree), p))):
        raise RuntimeError(("address taken for restricted x64 runtime entry: " + str(tree)))
    elif (stk is None):
        return True
    else:
        return xa_be_x64_fpx_data_check(head(stk), p, tail(stk))

# Public entry families are ineligible for a caller-only proof, even if not currently referenced by a wrapper.
# local
def xa_be_x64_fpx_private_label_p(nm):
    return (
        (
            al_bool((not (al_truthy(string_eq_at(nm, 0, "rt_b_")) or
                al_truthy(string_eq_at(nm, 0, "rt_fbip_")) or
                al_truthy(string_eq_at(nm, 0, "rt_lib_")) or
                al_truthy(string_eq_at(nm, 0, "rt_clo_")))))
            if al_truthy(string_eq_at(nm, 0, "rt_"))
            else None
        )
        if stringp(nm)
        else None
    )

# Delay whole-runtime lookup for user functions that cannot reference any eligible internal label.
# local
def xa_be_x64_fpx_any_private_p(xs):
    return (
        al_or(xa_be_x64_fpx_private_label_p(head(xs)), lambda: xa_be_x64_fpx_any_private_p(tail(xs)))
        if pairp(xs)
        else None
    )

# Check alternate entry aliases and all references that could bypass the proven direct-call closure.
# local
def xa_be_x64_fpx_check_rows(rows, p):
    if (rows is None):
        return True
    else:
        fn = head(head(rows))
        r = tail(head(rows))
        attrs = xa_air_fn_attrs(fn)
        nm = xa_air_fn_name(fn)
        bad = xa_be_x64_fpx_member(al_at(r, 2), p)
        if (al_truthy(bad) or
            (al_truthy(xa_sb_get_val(nm, p)) and
                (al_truthy(xa_air_v_has_attr_p(attrs, "entry")) or
                    al_truthy(xa_air_v_has_attr_p(attrs, "export")) or
                    al_truthy(xa_air_v_has_attr_p(attrs, "export-c")) or
                    (not al_truthy(xa_be_x64_fpx_private_label_p(nm)))))):
            raise RuntimeError(("external or address-taken restricted x64 runtime entry: " + (bad if al_truthy(bad) else nm)))
        else:
            return xa_be_x64_fpx_check_rows(tail(rows), p)

# Compute allowed internal preconditions once over the complete lowered runtime, never one template at a time.
def xa_be_x64_fpx_preconds(rt_mod):
    rows = xa_be_x64_fpx_summaries(xa_air_mod_funcs(rt_mod), None)
    p = xa_be_x64_fpx_close(rows, {})
    root = xa_be_x64_fpx_member(xa_append_fast(xa_air_rt_shake_core_roots(), xa_air_rt_compact_lib_core_roots()), p)
    _r = (
        raise_err(("unguarded x64 runtime root: " + root))
        if al_truthy(root)
        else xa_be_x64_fpx_check_rows(rows, p)
    )
    _d = xa_be_x64_fpx_data_check(xa_air_mod_data(rt_mod), p, None)
    return p

# Re-coalesce newly split block fragments `cur` back to `prev` so no alloc-batch span crosses an FPX split/call.
# local
def xa_be_x64_fpx_fix_batches(cur, prev, acc):
    if al_eq(cur, prev):
        return xa_rev_prepend(acc, prev)
    else:
        return xa_be_x64_fpx_fix_batches(tail(cur), prev, cons(head(xa_air_opt_l_coalesce_blk(head(cur))), acc))

# Rebuild split blocks in original order; `flags` names the feature each dispatch kind reads at its own guard.
# local
def xa_be_x64_fpx_rewrite_blocks(bs, b, fn, flags, n, rev):
    if (b >= xa_air_v_nblks(bs)):
        return xa_air_list_to_vec(reverse(rev))
    else:
        blk = xa_air_v_blk_at(bs, b)
        is_ = xa_air_blk_insts(blk)
        r = xa_be_x64_fpx_rewrite(xa_be_x64_vec_to_list(is_), fn, blk, flags, n, None, rev)
        rev1 = al_at(r, 1)
        rev2 = (
            xa_be_x64_fpx_fix_batches(rev1, rev, None)
            if (pairp(rev1) and
                (not al_eq(tail(rev1), rev)) and
                al_truthy(xa_air_opt_l_has_batch_attr_p(is_, 0, al_len(is_))))
            else rev1
        )
        return xa_be_x64_fpx_rewrite_blocks(bs, al_wrap((b + 1)), fn, flags, al_at(r, 0), rev2)

# Generate a canonical RIP read, in an internal selector shared with the folded runtime reads.
# local
def xa_be_x64_fpx_read(dst, feature):
    return xa_air_mk_inst([[dst, "i64"]], "l.cpu.has", [[sym("imm-sym"), feature]], None, None, None)

# Reuse the checked whole-runtime result embedded in generated shards; a template-free build derives it live.
def xa_be_x64_fpx_user_table():
    p = xa_air_m4b_tmpl_fpre_only(xa_air_m4b_tmpl_texts(), {})
    if al_num_eq(al_len(p), 0):
        return xa_air_rt_fpre_table()
    else:
        return p

# Zero-alloc tail-recursive operand scan: true iff any operand (including blk-ref/sw-arm) names a private `rt_*` symbol.
# local
def xa_be_x64_fpx_args_priv_p(args, rem) -> bool:
    if (not pairp(args)):
        if (rem is None):
            return None
        else:
            return xa_be_x64_fpx_args_priv_p(head(rem), tail(rem))
    else:
        o = head(args)
        tag = (head(o) if pairp(o) else None)
        if (al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-data"))):
            nm = xa_air_v_op_arg1(o)
            if al_truthy(xa_be_x64_fpx_private_label_p((nm if stringp(nm) else str(nm)))):
                return True
            else:
                return xa_be_x64_fpx_args_priv_p(tail(args), rem)
        elif al_eq(tag, sym("blk-ref")):
            a2 = xa_air_v_op_arg2(o)
            if pairp(a2):
                return xa_be_x64_fpx_args_priv_p(a2, (cons(tail(args), rem) if pairp(tail(args)) else rem))
            else:
                return xa_be_x64_fpx_args_priv_p(tail(args), rem)
        elif al_eq(tag, sym("sw-arm")):
            br = xa_air_v_op_arg2(o)
            a2 = (xa_air_v_op_arg2(br) if (pairp(br) and al_eq(head(br), sym("blk-ref"))) else None)
            if pairp(a2):
                return xa_be_x64_fpx_args_priv_p(a2, (cons(tail(args), rem) if pairp(tail(args)) else rem))
            else:
                return xa_be_x64_fpx_args_priv_p(tail(args), rem)
        else:
            return xa_be_x64_fpx_args_priv_p(tail(args), rem)

# True when `op` can trigger FP feature legalization or cached-flag folding.
# local
def xa_be_x64_fpx_op_interesting_p(op0):
    op = (op0 if stringp(op0) else str(op0))
    return (
        (
            lambda c0, c2:
                (
                    (
                        al_bool(al_num_eq(c0, 118)) and
                        (
                            al_bool(al_num_eq(c2, 102)) and
                            (al_equal(op, "v.fma") or (al_equal(op, "v.f16.widen") or al_equal(op, "v.f16.narrow")))
                        )
                    ) or
                    (
                        al_bool(al_num_eq(c0, 108)) and
                        (
                            (
                                al_bool(al_num_eq(c2, 102)) and
                                (
                                    al_equal(op, "l.fma") or
                                    (
                                        al_equal(op, "l.fmsub") or
                                        (
                                            al_equal(op, "l.f16.widen") or
                                            (
                                                al_equal(op, "l.f16.narrow") or
                                                (al_equal(op, "l.ffloor") or (al_equal(op, "l.fceil") or al_equal(op, "l.ftrunc")))
                                            )
                                        )
                                    )
                                )
                            ) or
                            (
                                (al_bool(al_num_eq(c2, 99)) and al_equal(op, "l.cpu.has")) or
                                (al_bool(al_num_eq(c2, 115)) and al_equal(op, "l.sym.addr"))
                            )
                        )
                    )
                )
        )(al_at(op, 0), al_at(op, 2))
        if (al_len(op) >= 5)
        else None
    )

# One-pass zero-alloc gate for non-runtime user functions: returns t only when an FPX op or private `rt_*` symbol exists.
# local
def xa_be_x64_fpx_user_needs_p(bs, b: int, nb: int, is_, i: int, ni: int) -> bool:
    if (i < ni):
        in_ = al_vec_ref(is_, i)
        op = xa_air_inst_op(in_)
        if (al_truthy(xa_be_x64_fpx_op_interesting_p(op)) or
            al_truthy(xa_be_x64_fpx_args_priv_p(xa_air_inst_args(in_), None))):
            return True
        else:
            return xa_be_x64_fpx_user_needs_p(bs, b, nb, is_, al_wrap((i + 1)), ni)
    elif (b >= nb):
        return None
    else:
        blk = al_vec_ref(bs, b)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and al_truthy(xa_be_x64_fpx_args_priv_p(xa_air_term_args(tm), None))):
            return True
        else:
            nis = xa_air_blk_insts(blk)
            return xa_be_x64_fpx_user_needs_p(bs, al_wrap((b + 1)), nb, nis, 0, al_len(nis))

# Legalize final x86 AIR before MIR. Only trusted runtime compilation can inherit a computed precondition.
def xa_be_x64_legalize_fpx(orig, p, runtime):
    bs0 = xa_air_fn_blocks(orig)
    if ((runtime is None) and
        (p is None) and
        (not al_truthy(xa_be_x64_fpx_user_needs_p(bs0, 0, xa_air_v_nblks(bs0), None, 0, 0)))):
        return orig
    else:
        fn = xa_be_x64_fpx_fold(orig)
        bs = xa_air_fn_blocks(fn)
        d = xa_be_x64_fpx_defs(bs, 0, 0, None, 0)
        mask = (tail(d) & 11)
        r = xa_be_x64_fpx_summary(fn, d, runtime)
        nm = xa_air_fn_name(fn)
        fp = (p if (al_truthy(p) or al_truthy(runtime)) else (xa_be_x64_fpx_user_table() if (al_truthy(xa_be_x64_fpx_any_private_p(al_at(r, 1))) or
            al_truthy(xa_be_x64_fpx_any_private_p(al_at(r, 2)))) else None))
        own = ((xa_sb_get_val(nm, fp) if al_truthy(fp) else None) if al_truthy(runtime) else None)
        bad = (xa_be_x64_fpx_member(al_at(r, 2), fp) if al_truthy(fp) else None)
        need = al_or(al_at(r, 0), lambda: (xa_be_x64_fpx_member(al_at(r, 1), fp) if al_truthy(fp) else None))
        _check = (
            raise_err(("unproven x64 FP feature in " + nm))
            if (al_truthy(bad) or (al_truthy(need) and (not al_truthy(own))))
            else True
        )
        marked = (
            xa_air_mk_fn(
                nm,
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                bs,
                xa_air_fn_valtbl(fn),
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                cons(["fpre", "avx2-fma"], xa_air_fn_attrs(fn))
            )
            if al_truthy(own)
            else fn
        )
        if al_num_eq(mask, 0):
            return marked
        else:
            return xa_air_opt_rebuild_fn(
                marked,
                xa_be_x64_fpx_rewrite_blocks(bs, 0, fn, ["avx2-fma", "f16c", "sse41"], 1, None)
            )

# Lower a scalar `l.fma` / `l.fmsub` instruction `ins` (the lower-blk-insts fast path), with the block codegen
# context `ctx` (data map, loc map, vmap, frame), onto codegen state `st`.
def xa_be_x64_lower_fma_op(ins, opstr, ctx, st):
    args = xa_air_inst_args(ins)
    d0 = head(xa_air_inst_dsts(ins))
    d0_xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(d0), al_at(ctx, 2), al_at(ctx, 3), al_at(ctx, 4))
    xa_be_x64_fpx_require(ins, "fma3")
    return xa_be_x64_emit_hw_fma_ex(
        None,
        al_equal(opstr, "l.fmsub"),
        str(xa_air_v_dst_type(d0)),
        d0_xloc,
        head(args),
        nth(1, args),
        nth(2, args),
        al_at(ctx, 2),
        al_at(ctx, 3),
        al_at(ctx, 4),
        al_at(ctx, 1),
        st
    )

# Fail closed if a native op reaches isel without the backend's dispatch marker.
def xa_be_x64_fpx_require(ins, marker):
    if al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), marker)):
        return True
    else:
        raise RuntimeError(("unlegalized x64 FP operation: " + xa_air_inst_op(ins)))

# Widen a half of the signed-byte inputs in SSE2, then sum adjacent pairs as wrapping i32 lanes.
# local
def xa_be_x64_sdot_i8_half(unpack, a, b, st):
    __th_1 = st
    __th_2 = xa_be_x64_emit([unpack, a, a], __th_1)
    __th_3 = xa_be_x64_emit([unpack, b, b], __th_2)
    __th_4 = xa_be_x64_emit([220, a, 8], __th_3)
    __th_5 = xa_be_x64_emit([220, b, 8], __th_4)
    return xa_be_x64_emit([217, a, b], __th_5)

# Regroup four signed-byte products per output lane using two cross-register shuffles.
# local
def xa_be_x64_sdot_i8(a, b, hi_a, hi_b, st):
    __th_1 = st
    __th_2 = xa_be_x64_emit([152, hi_a, a], __th_1)
    __th_3 = xa_be_x64_emit([152, hi_b, b], __th_2)
    __th_4 = xa_be_x64_sdot_i8_half(218, a, b, __th_3)
    __th_5 = xa_be_x64_sdot_i8_half(219, hi_a, hi_b, __th_4)
    __th_6 = xa_be_x64_emit([152, b, a], __th_5)
    __th_7 = xa_be_x64_emit([221, b, hi_a, 136], __th_6)
    __th_8 = xa_be_x64_emit([221, a, hi_a, 221], __th_7)
    return xa_be_x64_emit([154, a, b], __th_8)

# Preserve the low 128 bits of borrowed registers; legacy SSE instructions preserve their high halves.
# local
def xa_be_x64_sdot_save(xs, off, store_p, st):
    if (xs is None):
        return st
    else:
        return xa_be_x64_sdot_save(tail(xs), al_wrap((off + 16)), store_p, xa_be_x64_emit(([98, 4, off, head(xs)] if al_truthy(store_p) else [97, head(xs), 4, off]), st))

# Four dot temporaries may need to avoid four live XMM locations, so use a wider pool than ordinary isel. Public:
# the FP16 narrowing in src/xa_be_x64_isel_b.aln shares it, and a per-module (XAO) build links the two modules.
def xa_be_x64_sdot_temp(avoid):
    return xa_be_x64_pick_temp_loop([15, 14, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13], avoid)

# Bitmask of XMM/YMM registers assigned to any vreg in frame xloc vector `xm`, or 65535 when `xm` is not a vector.
# local
def xa_be_x64_sdot_used_xmms(xm, i: int, n: int, mask: int):
    if (not vecp(xm)):
        return 65535
    elif (i >= n):
        return mask
    else:
        xl = al_vec_ref(xm, i)
        return xa_be_x64_sdot_used_xmms(xm, al_wrap((i + 1)), n, (
            (mask | al_wrap((1 << (tail(xl) & 63))))
            if (pairp(xl) and (al_eq(head(xl), sym("xmm")) or al_eq(head(xl), sym("ymm"))))
            else mask
        ))

# Pick an unused XMM temp outside `avoid` when `free15` holds, falling back to `xa-be-x64-sdot-temp`.
# local
def xa_be_x64_sdot_pick(pool, avoid, used: int):
    if (pool is None):
        return xa_be_x64_sdot_temp(avoid)
    elif ((not al_truthy(xa_be_x64_in_list_p(head(pool), avoid))) and
        (al_num_eq(head(pool), 15) or al_num_eq((used & al_wrap((1 << (head(pool) & 63)))), 0))):
        return head(pool)
    else:
        return xa_be_x64_sdot_pick(tail(pool), avoid, used)

# Subset of `temps` that may hold a live or callee-saved XMM value and must be preserved across `v.sdot`.
# local
def xa_be_x64_sdot_saves(temps, free15, used: int, acc):
    if (temps is None):
        return reverse(acc)
    else:
        r = head(temps)
        return xa_be_x64_sdot_saves(tail(temps), free15, used, (
            acc
            if (al_truthy(free15) and (al_num_eq(r, 15) or al_num_eq((used & al_wrap((1 << (r & 63)))), 0)))
            else cons(r, acc)
        ))

# Lower a signed dot without clobbering a live input, even when the destination aliases the accumulator.
# On SysV/Android (`xmm15` free, all XMMs caller-saved), picks unallocated XMM temps first to avoid stack spills.
def xa_be_x64_emit_vsdot(dst, args, valtbl, lm, vm, fr, dm, st):
    acc = head(args)
    a = nth(1, args)
    b = nth(2, args)
    i8_p = al_equal(nth(0, xa_be_x64_vec_info(xa_air_v_op_type(a, valtbl))), "i8")
    avoid = [
        xa_be_x64_op_xmm_id(dst),
        xa_be_x64_v_op_xid(acc, lm, vm, fr),
        xa_be_x64_v_op_xid(a, lm, vm, fr),
        xa_be_x64_v_op_xid(b, lm, vm, fr)
    ]
    free15 = xa_be_x64_xmm_free_p(fr, 15)
    xm = al_at(fr, 25)
    used = (
        xa_be_x64_sdot_used_xmms(xm, 0, (al_len(xm) if vecp(xm) else 0), 0)
        if al_truthy(free15)
        else 65535
    )
    pool = [15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0]
    ra = xa_be_x64_sdot_pick(pool, avoid, used)
    rb = xa_be_x64_sdot_pick(pool, cons(ra, avoid), used)
    ha = (xa_be_x64_sdot_pick(pool, cons(rb, cons(ra, avoid)), used) if al_truthy(i8_p) else None)
    hb = (
        xa_be_x64_sdot_pick(pool, cons(ha, cons(rb, cons(ra, avoid))), used)
        if al_truthy(i8_p)
        else None
    )
    temps = ([ra, rb, ha, hb] if al_truthy(i8_p) else [ra, rb])
    saves = xa_be_x64_sdot_saves(temps, free15, used, None)
    nb = al_wrap((xa_list_len(saves) * 16))
    s00 = (
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_be_x64_sdot_save(saves, 0, True, __th_2)
                )(xa_be_x64_emit([12, 4, nb], __th_1))
        )(st)
        if (nb > 0)
        else st
    )
    s0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_x64_load_op_xmm(b, rb, lm, vm, fr, dm, __th_2)
            )(xa_be_x64_load_op_xmm(a, ra, lm, vm, fr, dm, __th_1))
    )(s00)
    s1 = (
        xa_be_x64_sdot_i8(ra, rb, ha, hb, s0)
        if al_truthy(i8_p)
        else xa_be_x64_emit([217, ra, rb], s0)
    )
    s2 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (lambda __th_3: xa_be_x64_store_xmm(dst, ra, fr, __th_3))(xa_be_x64_emit([154, ra, rb], __th_2))
            )(xa_be_x64_load_op_xmm(acc, rb, lm, vm, fr, dm, __th_1))
    )(s1)
    if (nb > 0):
        __th_1 = s2
        __th_2 = xa_be_x64_sdot_save(saves, 0, None, __th_1)
        return xa_be_x64_emit([11, 4, nb], __th_2)
    else:
        return s2

# Text of `(rt-air-v1 ...)` appended to an x86-64 MIR dump, or "" for dump-only mode without a linked image.
def xa_be_x64_mir_dump_rt_air(lmod):
    if (vecp(lmod) and (al_len(lmod) > 0) and al_eq(al_at(lmod, 0), sym("rt-air-ctx"))):
        return xa_m4b_build_rt_air_v1(lmod)
    else:
        return ""

