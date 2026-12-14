# [Alien pure view (python) | 248 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Finds the instruction index defining SSA variable `nm` in `insts`, or -1.
def xa_air_ipa_find_def_idx(insts, i: int, n: int, nm):
    if (i >= n):
        return -1
    elif al_equal(xa_air_sroa_dst1(al_vec_ref(insts, i)), nm):
        return i
    else:
        return xa_air_ipa_find_def_idx(insts, al_wrap((i + 1)), n, nm)

# Resolves `opnd` to a constant symbol name if defined in `fn` by `(h.const (sym S))`, else nil.
def xa_air_ipa_const_sym_of(opnd, fn):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        ve = xa_air_fn_valtbl(fn).get(xa_air_v_op_arg1(opnd))
        if ((ve is None) or (not al_equal(nth(5, ve), "h.const"))):
            return None
        else:
            ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(fn), nth(3, ve))), nth(4, ve))
            args = xa_air_inst_args(ins)
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))):
                return str(xa_air_v_op_arg1(head(args)))
            else:
                return None

# Scans the instructions between `alloc-idx+1` and `tag-idx-1` for the stores of raw struct `pnm` whose `nf` fields
# have type `fty`. Returns `(sym-name slots-map del-map store-cnt)` or nil on any other use.
def xa_air_ipa_scan_raw_stores(insts, i: int, end: int, pnm, nf: int, fty, fn, sym_nm, slots, dels, scnt: int):
    if (i >= end):
        if ((not (sym_nm is None)) and al_num_eq(al_len(slots), nf) and al_num_eq(scnt, al_wrap((nf + 1)))):
            return [sym_nm, slots, dels, scnt]
        else:
            return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        p_used = xa_air_ipa_ops_ref_p(args, map_put({}, pnm, True))
        if (not al_truthy(p_used)):
            return xa_air_ipa_scan_raw_stores(insts, al_wrap((i + 1)), end, pnm, nf, fty, fn, sym_nm, slots, dels, scnt)
        elif (not (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(args), 4) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(1, args)), pnm) and
            (not al_truthy(xa_air_ipa_ops_ref_p([nth(3, args)], map_put({}, pnm, True)))))):
            return None
        else:
            sty = xa_air_sroa_imm_type(nth(0, args))
            off = xa_air_sroa_imm_int(nth(2, args))
            val_op = nth(3, args)
            if (al_equal(sty, "val") and (not (off is None)) and al_num_eq(off, 8) and (sym_nm is None)):
                sn = xa_air_ipa_const_sym_of(val_op, fn)
                if (sn is None):
                    return None
                else:
                    return xa_air_ipa_scan_raw_stores(insts, al_wrap((i + 1)), end, pnm, nf, fty, fn, sn, slots, map_put(dels, i, True), al_wrap((scnt + 1)))
            elif (al_equal(sty, fty) and
                (not (off is None)) and
                (off >= 16) and
                al_num_eq((al_wrap((off - 16)) % 8), 0)):
                slot = al_wrap((al_wrap((off - 16)) // 8))
                if ((slot < 0) or (slot >= nf) or (slot in slots)):
                    return None
                else:
                    return xa_air_ipa_scan_raw_stores(insts, al_wrap((i + 1)), end, pnm, nf, fty, fn, sym_nm, map_put(slots, slot, val_op), map_put(dels, i, True), al_wrap((scnt + 1)))
            else:
                return None

# Collects ordered slot operands `0..nf-1` from `slots-map`.
def xa_air_ipa_slots_list(slots, k: int, nf: int, acc):
    if (k >= nf):
        return reverse(acc)
    else:
        return xa_air_ipa_slots_list(slots, al_wrap((k + 1)), nf, cons(slots.get(k), acc))

# Recognizes a fresh raw `i64` (header subtag 152) or `f64` (120) struct of 1..4 fields tagged at `tag-idx` of
# `insts`, returning the site record `('raw fops fty (size hdr sym) nil dels)` or nil.
def xa_air_ipa_match_raw_ret(insts, tag_idx: int, tag_ins, fn, use_cnt):
    targs = xa_air_inst_args(tag_ins)
    if (not (al_num_eq(xa_list_len(targs), 2) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("var")) and
        al_equal(xa_air_sroa_imm_int(nth(1, targs)), 5))):
        return None
    else:
        pnm = xa_air_v_op_arg1(head(targs))
        aidx = xa_air_ipa_find_def_idx(insts, 0, tag_idx, pnm)
        if (aidx < 0):
            return None
        else:
            ains = al_vec_ref(insts, aidx)
            aop = str(xa_air_inst_op(ains))
            aargs = xa_air_inst_args(ains)
            sz = (
                xa_air_sroa_imm_int(nth(0, aargs))
                if (al_equal(aop, "l.alloc") and al_num_eq(xa_list_len(aargs), 2))
                else None
            )
            hdr = (xa_air_sroa_imm_int(nth(1, aargs)) if (not (sz is None)) else None)
            sub = (-1 if (hdr is None) else (hdr & 255))
            fty = ("i64" if al_num_eq(sub, 152) else ("f64" if al_num_eq(sub, 120) else None))
            nf = (
                al_wrap((al_wrap((sz - 16)) // 8))
                if ((not (sz is None)) and (sz >= 24) and al_num_eq((al_wrap((sz - 16)) % 8), 0))
                else -1
            )
            if ((nf < 1) or
                (nf > 4) or
                (fty is None) or
                (not al_num_eq(xa_air_ipa_get_cnt(use_cnt, pnm), al_wrap((nf + 2))))):
                return None
            else:
                sr = xa_air_ipa_scan_raw_stores(insts, al_wrap((aidx + 1)), tag_idx, pnm, nf, fty, fn, None, {}, map_put(map_put({}, aidx, True), tag_idx, True), 0)
                if (sr is None):
                    return None
                else:
                    return [
                        sym("raw"),
                        xa_air_ipa_slots_list(nth(1, sr), 0, nf, None),
                        fty,
                        [sz, hdr, nth(0, sr)],
                        None,
                        nth(2, sr)
                    ]

# True when `ops` are exactly `(var p)` of the parameters `ps`, in order.
def xa_air_ipa_ops_are_params_p(ops, ps):
    if ((ops is None) and (ps is None)):
        return True
    elif ((ops is None) or (ps is None)):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(ops)), xa_air_v_param_name(head(ps)))):
        return xa_air_ipa_ops_are_params_p(tail(ops), tail(ps))
    else:
        return None

# Return-join role of block `b` for `n` return slots: `t` for a root (an instruction-free, non-entry, non-handler block
# of `n` parameters whose `ret` returns exactly them), the parent block name for an inner join (one that `jump`s
# exactly its parameters to another block), or nil.
def xa_air_ipa_rj_role(blk, b: int, n: int):
    term = xa_air_blk_term(blk)
    op = ("" if (term is None) else str(xa_air_term_op(term)))
    ps = xa_air_blk_params(blk)
    targs = (None if (term is None) else xa_air_term_args(term))
    if (al_num_eq(b, 0) or
        (al_len(xa_air_blk_insts(blk)) > 0) or
        (not al_num_eq(xa_list_len(ps), n)) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))):
        return None
    elif al_equal(op, "ret"):
        if al_truthy(xa_air_ipa_ops_are_params_p(targs, ps)):
            return True
        else:
            return None
    elif (al_equal(op, "jump") and
        pairp(targs) and
        (tail(targs) is None) and
        al_eq(xa_air_v_op_tag(head(targs)), sym("blk-ref")) and
        al_truthy(xa_air_ipa_ops_are_params_p(xa_air_v_op_arg2(head(targs)), ps))):
        return xa_air_v_op_arg1(head(targs))
    else:
        return None

# Records each block-reference target of the operands `ops` of block `b` in `inc` (name -> list of `(b kind args)`,
# `kind` 'j for a `jump` and 'o for any other terminator or instruction).
def xa_air_ipa_inc_ops(ops, b: int, kind, inc):
    if (ops is None):
        return inc
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")):
        nm = xa_air_v_op_arg1(head(ops))
        return xa_air_ipa_inc_ops(tail(ops), b, kind, map_put(inc, nm, cons([b, kind, xa_air_v_op_arg2(head(ops))], inc.get(nm))))
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("sw-arm")):
        return xa_air_ipa_inc_ops(cons(nth(2, head(ops)), tail(ops)), b, kind, inc)
    else:
        return xa_air_ipa_inc_ops(tail(ops), b, kind, inc)

# Incoming edges of every block (`xa-air-ipa-inc-ops`); targets of instruction operands (handlers, `h.case` arms) get
# `(-1 o nil)` edges, so they never count as return joins or single-edge blocks.
def xa_air_ipa_inc_blks(blocks, b: int, nb: int, inc):
    if (b >= nb):
        return inc
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        k = (
            sym("j")
            if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "jump"))
            else sym("o")
        )
        inc1 = (inc if (term is None) else xa_air_ipa_inc_ops(xa_air_term_args(term), b, k, inc))
        return xa_air_ipa_inc_blks(blocks, al_wrap((b + 1)), nb, xa_air_ipa_inc_insts(xa_air_blk_insts(blk), 0, inc1))

# Records the block-reference targets of instruction operands as `(-1 o nil)` edges.
def xa_air_ipa_inc_insts(insts, i: int, inc):
    if (i >= al_len(insts)):
        return inc
    else:
        return xa_air_ipa_inc_insts(insts, al_wrap((i + 1)), xa_air_ipa_inc_ops(xa_air_inst_args(al_vec_ref(insts, i)), -1, sym("o"), inc))

# True when every edge of `es` comes from a `jump` terminator.
def xa_air_ipa_all_jumps_p(es):
    if (es is None):
        return True
    elif (not al_eq(nth(1, head(es)), sym("j"))):
        return None
    else:
        return xa_air_ipa_all_jumps_p(tail(es))

# Candidate return joins of `blocks` from `b`: block name -> role for each block with a role whose incoming edges are
# all `jump`s.
def xa_air_ipa_rj_cands(blocks, b: int, nb: int, n: int, inc, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        role = xa_air_ipa_rj_role(blk, b, n)
        es = (None if (role is None) else inc.get(xa_air_blk_name(blk)))
        return xa_air_ipa_rj_cands(blocks, al_wrap((b + 1)), nb, n, inc, (
            map_put(acc, xa_air_blk_name(blk), role)
            if ((not (role is None)) and pairp(es) and al_truthy(xa_air_ipa_all_jumps_p(es)))
            else acc
        ))

# True when following the parent roles from join `nm` reaches a root within `fuel` steps.
def xa_air_ipa_rj_rooted_p(nm, cands, fuel: int):
    role = cands.get(nm)
    if al_eq(role, True):
        return True
    elif ((role is None) or (fuel <= 0)):
        return None
    else:
        return xa_air_ipa_rj_rooted_p(role, cands, al_wrap((fuel - 1)))

# The candidate joins of `ks` whose parent chain reaches a root.
def xa_air_ipa_rj_keep(ks, cands, fuel: int, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_ipa_rj_keep(tail(ks), cands, fuel, (
            map_put(acc, head(ks), cands.get(head(ks)))
            if al_truthy(xa_air_ipa_rj_rooted_p(head(ks), cands, fuel))
            else acc
        ))

# Return sites of `blocks` from `b`: returns `(sites fwds)` with sites `(b ops)` (the block whose `ret`, or `jump` into
# a return join of `joins`, supplies the slot operands `ops`) and fwds `(b callee args)` (a plain `tailcall` of a
# direct callee), or nil when a path ends in any other terminator.
def xa_air_ipa_ret_sites(blocks, b: int, nb: int, joins, sites, fwds):
    if (b >= nb):
        return [sites, fwds]
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        op = ("" if (term is None) else str(xa_air_term_op(term)))
        targs = (None if (term is None) else xa_air_term_args(term))
        j_p = al_bool((xa_air_blk_name(blk) in joins))
        if (al_equal(op, "trap") or
            al_equal(op, "unreachable") or
            al_equal(op, "br") or
            al_equal(op, "switch")):
            return xa_air_ipa_ret_sites(blocks, al_wrap((b + 1)), nb, joins, sites, fwds)
        elif al_equal(op, "jump"):
            tgt = xa_air_v_op_arg1(head(targs))
            return xa_air_ipa_ret_sites(blocks, al_wrap((b + 1)), nb, joins, (
                cons([b, xa_air_v_op_arg2(head(targs))], sites)
                if ((tgt in joins) and (not al_truthy(j_p)))
                else sites
            ), fwds)
        elif al_equal(op, "ret"):
            return xa_air_ipa_ret_sites(blocks, al_wrap((b + 1)), nb, joins, (sites if al_truthy(j_p) else cons([b, targs], sites)), fwds)
        elif (al_equal(op, "tailcall") and
            (xa_air_term_attrs(term) is None) and
            pairp(targs) and
            al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))):
            return xa_air_ipa_ret_sites(blocks, al_wrap((b + 1)), nb, joins, sites, cons([b, str(xa_air_v_op_arg1(head(targs))), tail(targs)], fwds))
        else:
            return None

# Sole incoming argument lists: block name -> arguments, for every non-entry block of `ks` with exactly one incoming
# terminator edge.
def xa_air_ipa_inc1(ks, inc, entry, acc):
    if (ks is None):
        return acc
    else:
        es = inc.get(head(ks))
        return xa_air_ipa_inc1(tail(ks), inc, entry, (
            map_put(acc, head(ks), nth(2, head(es)))
            if (pairp(es) and
                (tail(es) is None) and
                (nth(0, head(es)) >= 0) and
                (not al_equal(head(ks), entry)))
            else acc
        ))

# Index of parameter `nm` in `ps`, or -1.
def xa_air_ipa_param_idx(ps, nm, j: int):
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), nm):
        return j
    else:
        return xa_air_ipa_param_idx(tail(ps), nm, al_wrap((j + 1)))

# Defining instruction of variable `nm` under value table `vt` (nil for a parameter or an unknown name).
def xa_air_ipa_def_inst(nm, vt, blocks):
    ve = vt.get(nm)
    if ((ve is None) or
        (not numberp(nth(4, ve))) or
        (nth(4, ve) < 0) or
        (nth(3, ve) >= al_len(blocks))):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, nth(3, ve)))
        if (nth(4, ve) >= al_len(insts)):
            return None
        else:
            return al_vec_ref(insts, nth(4, ve))

# Operand whose value `op` carries: walks `h.check` / `h.refine` sources and the parameters of single-edge blocks
# (`inc1`) for at most `fuel` steps.
def xa_air_ipa_resolve(op, vt, blocks, inc1, fuel: int):
    if ((fuel <= 0) or (not al_eq(xa_air_v_op_tag(op), sym("var")))):
        return op
    else:
        nm = xa_air_v_op_arg1(op)
        ve = vt.get(nm)
        dop = ("" if (ve is None) else nth(5, ve))
        if al_equal(dop, "param"):
            blk = al_vec_ref(blocks, nth(3, ve))
            args = inc1.get(xa_air_blk_name(blk))
            j = (-1 if (args is None) else xa_air_ipa_param_idx(xa_air_blk_params(blk), nm, 0))
            if ((j < 0) or (j >= xa_list_len(args))):
                return op
            else:
                return xa_air_ipa_resolve(nth(j, args), vt, blocks, inc1, al_wrap((fuel - 1)))
        elif (al_equal(dop, "h.check") or al_equal(dop, "h.refine")):
            ins = xa_air_ipa_def_inst(nm, vt, blocks)
            args = (None if (ins is None) else xa_air_inst_args(ins))
            src = (nth(1, args) if al_equal(dop, "h.check") else head(args))
            if (src is None):
                return op
            else:
                return xa_air_ipa_resolve(src, vt, blocks, inc1, al_wrap((fuel - 1)))
        else:
            return op

# Box class of slot operand `op` (`ctx` = `(vt blocks inc1 dk use-cnt)`): 'fresh for a single-use `h.f64.box` result
# or an `f64` runtime result that H-to-L boxes (`rt_b_f64*`, `rt_b_f32_vec*`), 'const for a single-use `f64` datum,
# 'f64 for any other proven `f64` (a shared box or datum, parameter, or field whose box already exists), or nil.
def xa_air_ipa_f64_class(op, ctx):
    r = xa_air_ipa_resolve(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), 16)
    if (not al_eq(xa_air_v_op_tag(r), sym("var"))):
        return None
    else:
        nm = xa_air_v_op_arg1(r)
        ve = (nth(0, ctx)).get(nm)
        ins = xa_air_ipa_def_inst(nm, nth(0, ctx), nth(1, ctx))
        if (ve is None):
            return None
        elif (ins is None):
            if al_truthy(xa_air_opt_h_facts_satisfy_p(nth(2, ve), "f64")):
                return sym("f64")
            else:
                return None
        else:
            opstr = str(xa_air_inst_op(ins))
            args = xa_air_inst_args(ins)
            if (not al_truthy(xa_air_sroa_bx_def_f64_p(ins, opstr, args, nth(3, ctx)))):
                return None
            elif (al_equal(opstr, "h.f64.box") or
                (al_equal(opstr, "call.rt") and al_truthy(xa_air_sroa_bx_raw_def_p(opstr, args, True)))):
                return xa_air_ipa_fresh_cls(op, ctx)
            elif al_equal(opstr, "h.const"):
                if al_eq(xa_air_ipa_fresh_cls(op, ctx), sym("fresh")):
                    return sym("const")
                else:
                    return sym("f64")
            else:
                return sym("f64")

# True when an operand of box class `c` may travel as a raw `f64` lane in an aggregate record: only a fresh private
# box (`'fresh`) may be unboxed and re-boxed without breaking `eq` identity against interned `.rodata` `f64` datums.
def xa_air_ipa_unboxable_p(c):
    return al_eq(c, sym("fresh"))

# Constant immediate a field operand stands for (a fixnum, symbol, nil or t immediate, or the `h.const` of one), or nil.
def xa_air_ipa_const_imm(op, ctx):
    tag = xa_air_v_op_tag(op)
    if (al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-nil")) or al_eq(tag, sym("imm-t"))):
        return op
    elif al_eq(tag, sym("imm-i")):
        if (xa_air_sroa_imm_int(op) is None):
            return None
        else:
            return op
    elif al_eq(tag, sym("var")):
        ins = xa_air_ipa_def_inst(xa_air_v_op_arg1(op), nth(0, ctx), nth(1, ctx))
        if ((not (ins is None)) and
            al_equal(str(xa_air_inst_op(ins)), "h.const") and
            pairp(xa_air_inst_args(ins)) and
            (not al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("var")))):
            return xa_air_ipa_const_imm(head(xa_air_inst_args(ins)), ctx)
        else:
            return None
    else:
        return None

# Record a site returns in its single slot: `(kind fops fty rinfo nil dels)` for an `h.cons` (`pair`), an
# `h.vec.new` of 1..8 elements (`vec`) or a raw struct (`raw`), defined in the site block `b` and used only by the
# site; `dels` holds the indices of its construction. Nil otherwise.
def xa_air_ipa_site_rec(op, b: int, fn, use_cnt):
    nm = (xa_air_v_op_arg1(op) if al_eq(xa_air_v_op_tag(op), sym("var")) else None)
    ve = (None if (nm is None) else xa_air_fn_valtbl(fn).get(nm))
    if ((ve is None) or
        (not al_equal(nth(3, ve), b)) or
        (not numberp(nth(4, ve))) or
        (nth(4, ve) < 0) or
        (not al_num_eq(xa_air_ipa_get_cnt(use_cnt, nm), 1))):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(xa_air_fn_blocks(fn), b))
        didx = nth(4, ve)
        ins = al_vec_ref(insts, didx)
        opstr = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        na = xa_list_len(args)
        if (al_equal(opstr, "h.cons") and al_num_eq(na, 2)):
            return [sym("pair"), args, None, None, None, map_put({}, didx, True)]
        elif (al_equal(opstr, "h.vec.new") and (na >= 1) and (na <= 8)):
            return [sym("vec"), args, None, None, None, map_put({}, didx, True)]
        elif al_equal(opstr, "l.tag"):
            return xa_air_ipa_match_raw_ret(insts, didx, ins, fn, use_cnt)
        else:
            return None

# Site records of every site of `sites` (in order), or nil when one site returns no fresh record of the first one's
# kind, arity and raw layout.
def xa_air_ipa_site_recs(sites, fn, use_cnt, r0, acc):
    if (sites is None):
        return reverse(acc)
    else:
        s = head(sites)
        ops = nth(1, s)
        r = (
            xa_air_ipa_site_rec(head(ops), nth(0, s), fn, use_cnt)
            if (pairp(ops) and (tail(ops) is None))
            else None
        )
        if ((r is None) or
            ((not (r0 is None)) and
                (not (al_eq(nth(0, r), nth(0, r0)) and
                    al_num_eq(xa_list_len(nth(1, r)), xa_list_len(nth(1, r0))) and
                    al_equal(nth(2, r), nth(2, r0)) and
                    al_equal(nth(3, r), nth(3, r0)))))):
            return None
        else:
            return xa_air_ipa_site_recs(tail(sites), fn, use_cnt, (r if (r0 is None) else r0), cons(r, acc))

# Field operands `k` of every site record of `recs`.
def xa_air_ipa_field_ops(recs, k: int, acc):
    if (recs is None):
        return reverse(acc)
    else:
        return xa_air_ipa_field_ops(tail(recs), k, cons(nth(k, nth(1, head(recs))), acc))

# True when every element of `xs` is non-nil and `equal` to `x0`.
def xa_air_ipa_all_same_p(xs, x0):
    if (xs is None):
        return True
    elif ((head(xs) is None) or (not al_equal(head(xs), x0))):
        return None
    else:
        return xa_air_ipa_all_same_p(tail(xs), x0)

# True when no element of `xs` is nil.
def xa_air_ipa_all_some_p(xs):
    if (xs is None):
        return True
    elif (head(xs) is None):
        return None
    else:
        return xa_air_ipa_all_some_p(tail(xs))

# Mapping over `ops`: the constant immediate of each operand (`xa-air-ipa-const-imm`).
def xa_air_ipa_map_const(ops, ctx, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_ipa_map_const(tail(ops), ctx, cons(xa_air_ipa_const_imm(head(ops), ctx), acc))

# Mapping over `ops`: `t` for each operand that may travel as a raw `f64` lane (`xa-air-ipa-unboxable-p`), else nil.
def xa_air_ipa_map_f64(ops, ctx, acc):
    if (ops is None):
        return reverse(acc)
    else:
        return xa_air_ipa_map_f64(tail(ops), ctx, cons(xa_air_ipa_unboxable_p(xa_air_ipa_f64_class(head(ops), ctx)), acc))

# Tags (`tags`, one per site) whose sites hold an unboxable `f64` (`fs`) when the tags decide the class consistently:
# returns `(ftags . ok)`.
def xa_air_ipa_mix_tags(tags, fs, ftags, vtags):
    if (tags is None):
        return cons(ftags, True)
    elif (not (head(fs) is None)):
        if al_truthy(xa_air_v_in_list_p(head(tags), vtags)):
            return cons(None, None)
        else:
            return xa_air_ipa_mix_tags(tail(tags), tail(fs), (ftags if al_truthy(xa_air_v_in_list_p(head(tags), ftags)) else cons(head(tags), ftags)), vtags)
    else:
        if al_truthy(xa_air_v_in_list_p(head(tags), ftags)):
            return cons(None, None)
        else:
            return xa_air_ipa_mix_tags(tail(tags), tail(fs), ftags, (vtags if al_truthy(xa_air_v_in_list_p(head(tags), vtags)) else cons(head(tags), vtags)))

# Class of field `k` of record kind `kind` over the site operands `ops` (`tags` = the per-site constant tags of field
# 0, or nil when one is not constant).
def xa_air_ipa_field_cls(kind, k: int, fty, ops, tags, ctx):
    if al_eq(kind, sym("raw")):
        if al_equal(fty, "i64"):
            return [sym("i64")]
        else:
            return [sym("rf64")]
    else:
        cs = xa_air_ipa_map_const(ops, ctx, None)
        fs = xa_air_ipa_map_f64(ops, ctx, None)
        if al_truthy(xa_air_ipa_all_same_p(cs, head(cs))):
            return [sym("const"), head(cs)]
        elif al_truthy(xa_air_ipa_all_some_p(fs)):
            return [sym("f64")]
        elif (al_eq(kind, sym("vec")) and
            (k > 0) and
            al_truthy(xa_air_ipa_all_some_p(tags)) and
            (not al_truthy(xa_air_ipa_all_same_p(tags, head(tags))))):
            mt = xa_air_ipa_mix_tags(tags, fs, None, None)
            if (al_truthy(tail(mt)) and pairp(head(mt))):
                return [sym("mix"), head(mt)]
            else:
                return [sym("val")]
        else:
            return [sym("val")]

# Classes of fields `k..nf-1` of the site records `recs`.
def xa_air_ipa_fields_cls(recs, kind, k: int, nf: int, fty, tags, ctx, acc):
    if (k >= nf):
        return reverse(acc)
    else:
        return xa_air_ipa_fields_cls(recs, kind, al_wrap((k + 1)), nf, fty, tags, ctx, cons(xa_air_ipa_field_cls(kind, k, fty, xa_air_ipa_field_ops(recs, k, None), tags, ctx), acc))

# Distinct elements of `xs` in first-seen order.
def xa_air_ipa_distinct(xs, acc):
    if (xs is None):
        return reverse(acc)
    elif al_truthy(xa_air_v_in_list_p(head(xs), acc)):
        return xa_air_ipa_distinct(tail(xs), acc)
    else:
        return xa_air_ipa_distinct(tail(xs), cons(head(xs), acc))

# True when some field class of `fcls` is `mix`.
def xa_air_ipa_has_mix_p(fcls):
    if (fcls is None):
        return None
    elif al_eq(head(head(fcls)), sym("mix")):
        return True
    else:
        return xa_air_ipa_has_mix_p(tail(fcls))

# Return lane types of a spec: one per `val` / `f64` / `i64` / `rf64` lane, two for `mix`, none for `const`.
def xa_air_ipa_spec_rets(sp):
    if al_eq(head(sp), sym("mv")):
        return xa_air_ipa_mv_rets(nth(1, sp), None)
    else:
        return xa_air_ipa_agg_rets(nth(3, sp), None)

# Lane types of `mv` slot classes.
def xa_air_ipa_mv_rets(cls, acc):
    if (cls is None):
        return reverse(acc)
    else:
        return xa_air_ipa_mv_rets(tail(cls), cons(("f64" if al_eq(head(cls), sym("f64")) else "val"), acc))

# Lane types of aggregate field classes.
def xa_air_ipa_agg_rets(fcls, acc):
    if (fcls is None):
        return reverse(acc)
    else:
        c = head(head(fcls))
        return xa_air_ipa_agg_rets(tail(fcls), (acc if al_eq(c, sym("const")) else (cons("f64", cons("val", acc)) if al_eq(c, sym("mix")) else (cons("f64", acc) if (al_eq(c, sym("f64")) or al_eq(c, sym("rf64"))) else (cons("i64", acc) if al_eq(c, sym("i64")) else cons("val", acc))))))

# Number of lanes of type `f64` (`fp` true) or of any other type among `rets`.
def xa_air_ipa_count_lanes(rets, fp, n: int):
    if (rets is None):
        return n
    else:
        return xa_air_ipa_count_lanes(tail(rets), fp, (al_wrap((n + 1)) if al_eq(al_equal(head(rets), "f64"), fp) else n))

# True when the lanes of spec `sp` fit every target's return registers (1..4 GPR-class and 0..4 `f64` lanes; the
# x86-64, AArch64 and wasm32 conventions all return up to 4 of each without spilling).
def xa_air_ipa_lanes_ok_p(sp):
    rets = xa_air_ipa_spec_rets(sp)
    return (
        pairp(rets) and
        (
            al_bool((xa_air_ipa_count_lanes(rets, None, 0) <= 4)) and
            al_bool((xa_air_ipa_count_lanes(rets, True, 0) <= 4))
        )
    )

# Per-site tags `cs` when every one is a fixnum immediate (an ADT constructor tag, compared by value), else nil, so a
# `mix` field never has to tell two spellings of one symbol apart.
def xa_air_ipa_fix_tags(cs, acc):
    if (cs is None):
        return reverse(acc)
    elif (not al_eq(xa_air_v_op_tag(head(cs)), sym("imm-i"))):
        return None
    else:
        return xa_air_ipa_fix_tags(tail(cs), cons(head(cs), acc))

# Aggregate spec of the site records `recs`, or nil (more than 4 tags, or no lane to return).
def xa_air_ipa_agg_spec(recs, ctx):
    r0 = head(recs)
    kind = nth(0, r0)
    nf = xa_list_len(nth(1, r0))
    tags = (
        xa_air_ipa_fix_tags(xa_air_ipa_map_const(xa_air_ipa_field_ops(recs, 0, None), ctx, None), None)
        if al_eq(kind, sym("vec"))
        else None
    )
    fcls = xa_air_ipa_fields_cls(recs, kind, 0, nf, nth(2, r0), tags, ctx, None)
    dtags = (xa_air_ipa_distinct(tags, None) if al_truthy(xa_air_ipa_has_mix_p(fcls)) else None)
    sp = [sym("agg"), kind, nf, fcls, nth(3, r0), dtags]
    if ((xa_list_len(dtags) > 4) or (not al_truthy(xa_air_ipa_lanes_ok_p(sp)))):
        return None
    else:
        return sp

# Slot classes of an `mv` spec over `sites` from slot `j`: 'f64 when every site's operand is a fresh box.
def xa_air_ipa_mv_cls(sites, j: int, n: int, ctx, acc):
    if (j >= n):
        return reverse(acc)
    else:
        return xa_air_ipa_mv_cls(sites, al_wrap((j + 1)), n, ctx, cons((sym("f64") if al_truthy(xa_air_ipa_sites_fresh_p(sites, j, ctx)) else sym("val")), acc))

# True when slot `j` of every site of `sites` is a fresh `f64` box.
def xa_air_ipa_sites_fresh_p(sites, j: int, ctx):
    if (sites is None):
        return True
    elif (not al_eq(xa_air_ipa_f64_class(nth(j, nth(1, head(sites))), ctx), sym("fresh"))):
        return None
    else:
        return xa_air_ipa_sites_fresh_p(tail(sites), j, ctx)

# True when every site of `sites` supplies exactly `n` operands.
def xa_air_ipa_sites_arity_p(sites, n: int):
    if (sites is None):
        return True
    elif (not al_num_eq(xa_list_len(nth(1, head(sites))), n)):
        return None
    else:
        return xa_air_ipa_sites_arity_p(tail(sites), n)

# Spec of the local return sites `sites` of a function with `n` slots: an aggregate spec when `n` = 1 and every site
# returns a fresh record, else an `mv` spec when some slot unboxes; nil otherwise.
def xa_air_ipa_sites_spec(sites, n: int, fn, use_cnt, ctx):
    if (not al_truthy(xa_air_ipa_sites_arity_p(sites, n))):
        return None
    else:
        recs = (xa_air_ipa_site_recs(sites, fn, use_cnt, None, None) if al_num_eq(n, 1) else None)
        if pairp(recs):
            return xa_air_ipa_agg_spec(recs, ctx)
        else:
            cls = xa_air_ipa_mv_cls(sites, 0, n, ctx, None)
            sp = [sym("mv"), cls]
            if (al_truthy(xa_air_v_in_list_p(sym("f64"), cls)) and al_truthy(xa_air_ipa_lanes_ok_p(sp))):
                return sp
            else:
                return None

# Local return analysis of `fn`: `(sites fwds joins spec ctx use-cnt)` (`spec` from the local sites alone, nil when they
# do not agree on one), or nil when `fn` returns a non-`val` slot, holds a handler, exceeds 600 instructions or ends a
# path in an unsupported terminator.
def xa_air_ipa_ret_local(fn, dk):
    rets = xa_air_fn_rets(fn)
    if ((rets is None) or
        (not al_truthy(xa_air_ipa_all_val_p(rets))) or
        (xa_list_len(rets) > 4) or
        (not al_truthy(xa_air_ipa_callee_ok_p(fn, 600)))):
        return None
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        n = xa_list_len(rets)
        inc = xa_air_ipa_inc_blks(blocks, 0, nb, {})
        rc = xa_air_ipa_rj_cands(blocks, 0, nb, n, inc, {})
        joins = xa_air_ipa_rj_keep(map_keys(rc), rc, al_wrap((al_len(rc) + 1)), {})
        sf = xa_air_ipa_ret_sites(blocks, 0, nb, joins, None, None)
        if ((sf is None) or ((nth(0, sf) is None) and (nth(1, sf) is None))):
            return None
        else:
            vt = xa_air_fn_valtbl(fn)
            use_cnt = xa_air_opt_count_uses_blks(blocks, 0, nb, {})
            ctx = [vt, blocks, xa_air_ipa_inc1(map_keys(inc), inc, xa_air_blk_name(blocks[0]), {}), dk, use_cnt]
            sp = (None if (nth(0, sf) is None) else xa_air_ipa_sites_spec(nth(0, sf), n, fn, use_cnt, ctx))
            return [nth(0, sf), nth(1, sf), joins, sp, ctx, use_cnt]

# True when every type of `tys` is `val`.
def xa_air_ipa_all_val_p(tys):
    if (tys is None):
        return True
    elif (not al_equal(str(head(tys)), "val")):
        return None
    else:
        return xa_air_ipa_all_val_p(tail(tys))

# Spec of a function from its local analysis `lc` and the specs `specs` known so far: 'pending while a forwarding
# target is unresolved, 'none when no spec exists, else the spec its own sites and every target agree on.
def xa_air_ipa_fn_spec(nm, lc, specs, fm, lcs):
    fw = xa_air_ipa_fwd_spec(nth(1, lc), nm, specs, fm, lcs, None)
    own = nth(3, lc)
    if al_eq(fw, sym("none")):
        return sym("none")
    elif al_eq(fw, sym("pending")):
        return sym("pending")
    elif (fw is None):
        if (own is None):
            return sym("none")
        else:
            return own
    elif (nth(0, lc) is None):
        return fw
    elif al_equal(own, fw):
        return fw
    else:
        return sym("none")

# Common spec of the forwarding sites `fwds` of function `nm` (self-forwards skipped): nil without other targets,
# 'pending while one is unknown, 'none when one disagrees or is ineligible, else the spec.
def xa_air_ipa_fwd_spec(fwds, nm, specs, fm, lcs, acc):
    if (fwds is None):
        return acc
    else:
        g = nth(1, head(fwds))
        gs = specs.get(g)
        gfn = fm.get(g)
        if al_equal(g, nm):
            return xa_air_ipa_fwd_spec(tail(fwds), nm, specs, fm, lcs, acc)
        elif ((gfn is None) or
            (lcs.get(g) is None) or
            al_eq(gs, sym("none")) or
            (not al_equal(xa_air_fn_rets(gfn), xa_air_fn_rets(fm.get(nm)))) or
            (not al_truthy(xa_air_opt_h_inline_args_match_p(
                nth(2, head(fwds)),
                xa_air_fn_params(gfn),
                xa_air_fn_valtbl(fm.get(nm))
            )))):
            return sym("none")
        elif ((gs is None) or al_eq(gs, sym("pending"))):
            return sym("pending")
        elif ((not (acc is None)) and (not al_equal(acc, gs))):
            return sym("none")
        else:
            return xa_air_ipa_fwd_spec(tail(fwds), nm, specs, fm, lcs, gs)

# Direct callees named by `call` instructions of the `loop-opt` functions of `fs` (the only sites Pass B rewrites).
def xa_air_ipa_called_names(fs, acc):
    if (fs is None):
        return acc
    else:
        fn = head(fs)
        return xa_air_ipa_called_names(tail(fs), (
            xa_air_ipa_called_blks(xa_air_fn_blocks(fn), 0, al_len(xa_air_fn_blocks(fn)), acc)
            if al_truthy(xa_air_ipa_loop_opt_p(fn))
            else acc
        ))

# Adds the direct `call` callees of `blocks` from `b` to the set `acc`.
def xa_air_ipa_called_blks(blocks, b: int, nb: int, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_ipa_called_blks(blocks, al_wrap((b + 1)), nb, xa_air_ipa_called_insts(insts, 0, al_len(insts), acc))

# Adds the direct `call` callees of `insts` from `i` to the set `acc`.
def xa_air_ipa_called_insts(insts, i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        args = xa_air_inst_args(ins)
        return xa_air_ipa_called_insts(insts, al_wrap((i + 1)), n, (
            map_put(acc, str(xa_air_v_op_arg1(head(args))), True)
            if (al_equal(str(xa_air_inst_op(ins)), "call") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else acc
        ))

# Local analyses of the functions named in `work` and, transitively, of their forwarding targets: name -> analysis
# (absent when ineligible). `seen` bounds the walk.
def xa_air_ipa_ret_locals(work, fm, dk, seen, acc):
    if (work is None):
        return acc
    elif (head(work) in seen):
        return xa_air_ipa_ret_locals(tail(work), fm, dk, seen, acc)
    else:
        nm = head(work)
        fn = fm.get(nm)
        lc = (None if (fn is None) else xa_air_ipa_ret_local(fn, dk))
        return xa_air_ipa_ret_locals((tail(work) if (lc is None) else xa_air_ipa_fwd_names(nth(1, lc), tail(work))), fm, dk, map_put(seen, nm, True), (acc if (lc is None) else map_put(acc, nm, lc)))

# Pushes the forwarding target names of `fwds` onto `work`.
def xa_air_ipa_fwd_names(fwds, work):
    if (fwds is None):
        return work
    else:
        return xa_air_ipa_fwd_names(tail(fwds), cons(nth(1, head(fwds)), work))

# One resolution round over `ks`: records every spec or 'none that can now be decided. Returns `(specs . changed)`.
def xa_air_ipa_spec_round(ks, lcs, specs, fm, chg):
    if (ks is None):
        return cons(specs, chg)
    else:
        nm = head(ks)
        cur = specs.get(nm)
        if ((not (cur is None)) and (not al_eq(cur, sym("pending")))):
            return xa_air_ipa_spec_round(tail(ks), lcs, specs, fm, chg)
        else:
            sp = xa_air_ipa_fn_spec(nm, lcs.get(nm), specs, fm, lcs)
            return xa_air_ipa_spec_round(tail(ks), lcs, map_put(specs, nm, sp), fm, (chg if al_truthy(chg) else al_bool((not al_equal(sp, cur)))))

# Specs of every analyzed function: rounds until stable (bounded by `fuel`); a still-pending forwarder gets 'none.
def xa_air_ipa_spec_fix(ks, lcs, specs, fm, fuel: int):
    r = xa_air_ipa_spec_round(ks, lcs, specs, fm, None)
    if (al_truthy(tail(r)) and (fuel > 0)):
        return xa_air_ipa_spec_fix(ks, lcs, head(r), fm, al_wrap((fuel - 1)))
    else:
        return xa_air_ipa_spec_settle(ks, head(r))

# Replaces every 'pending spec of `ks` by 'none.
def xa_air_ipa_spec_settle(ks, specs):
    if (ks is None):
        return specs
    elif al_eq(specs.get(head(ks)), sym("pending")):
        return xa_air_ipa_spec_settle(tail(ks), map_put(specs, head(ks), sym("none")))
    else:
        return xa_air_ipa_spec_settle(tail(ks), specs)

# Fresh SSA name `base` + n in neither `vt` nor `taken`; returns `(name . taken2)`.
def xa_air_ipa_fresh(base, vt, taken):
    nm = xa_air_opt_licm_fresh(base, "", 0, vt, taken)
    return cons(nm, map_put(taken, nm, True))

# Unboxes operand `op` into a fresh `f64` lane. Returns `(lane-op insts-rev taken)`.
def xa_air_ipa_unbox_lane(op, src, vt, taken, acc):
    fr = xa_air_ipa_fresh("ipa_u", vt, taken)
    return [
        [sym("var"), head(fr)],
        cons(xa_air_mk_inst([[head(fr), "f64"]], "h.f64.unbox", [op], None, src, None), acc),
        tail(fr)
    ]

# Materializes a raw `0.0` lane (the unused `f64` lane of a `mix` field holding a `val`). Returns `(lane-op insts-rev
# taken)`.
def xa_air_ipa_zero_lane(src, vt, taken, acc):
    fr = xa_air_ipa_fresh("ipa_z", vt, taken)
    return [
        [sym("var"), head(fr)],
        cons(
            xa_air_mk_inst(
                [[head(fr), "f64"]],
                "l.bitcast",
                [[sym("imm-type"), "f64"], [sym("imm-i"), 0]],
                None,
                src,
                None
            ),
            acc
        ),
        tail(fr)
    ]

# Lanes of an `mv` site: slot operands `ops` under classes `cls`. Returns `(lanes-rev insts-rev taken)`.
def xa_air_ipa_mv_lanes(cls, ops, src, vt, taken, lanes, acc):
    if (cls is None):
        return [lanes, acc, taken]
    elif al_eq(head(cls), sym("f64")):
        u = xa_air_ipa_unbox_lane(head(ops), src, vt, taken, acc)
        return xa_air_ipa_mv_lanes(tail(cls), tail(ops), src, vt, nth(2, u), cons(nth(0, u), lanes), nth(1, u))
    else:
        return xa_air_ipa_mv_lanes(tail(cls), tail(ops), src, vt, taken, cons(head(ops), lanes), acc)

# Lanes of an aggregate site: the field operands `fops` under the field classes `fcls` (`ctx` decides each `mix`
# operand's lane). Returns `(lanes-rev insts-rev taken)`.
def xa_air_ipa_agg_lanes(fcls, fops, ctx, src, vt, taken, lanes, acc):
    if (fcls is None):
        return [lanes, acc, taken]
    else:
        c = head(head(fcls))
        o = head(fops)
        if al_eq(c, sym("const")):
            return xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, taken, lanes, acc)
        elif al_eq(c, sym("f64")):
            u = xa_air_ipa_unbox_lane(o, src, vt, taken, acc)
            return xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, nth(2, u), cons(nth(0, u), lanes), nth(1, u))
        elif al_eq(c, sym("mix")):
            if (not al_truthy(xa_air_ipa_unboxable_p(xa_air_ipa_f64_class(o, ctx)))):
                z = xa_air_ipa_zero_lane(src, vt, taken, acc)
                return xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, nth(2, z), cons(nth(0, z), cons(o, lanes)), nth(1, z))
            else:
                u = xa_air_ipa_unbox_lane(o, src, vt, taken, acc)
                return xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, nth(2, u), cons(nth(0, u), cons([sym("imm-nil")], lanes)), nth(1, u))
        else:
            return xa_air_ipa_agg_lanes(tail(fcls), tail(fops), ctx, src, vt, taken, cons(o, lanes), acc)

# Rewrites site block `blk` (index `b`, slot operands `ops`) of the clone: the record construction is dropped and its
# terminator returns or forwards the lanes of spec `sp`. Returns `(block . taken)`.
def xa_air_ipa_clone_site(blk, b: int, ops, sp, lc, fn, taken):
    vt = xa_air_fn_valtbl(fn)
    term = xa_air_blk_term(blk)
    src = xa_air_term_src(term)
    agg_p = al_eq(head(sp), sym("agg"))
    rec = (xa_air_ipa_site_rec(head(ops), b, fn, nth(5, lc)) if al_truthy(agg_p) else None)
    lr = (
        xa_air_ipa_agg_lanes(nth(3, sp), nth(1, rec), nth(4, lc), src, vt, taken, None, None)
        if al_truthy(agg_p)
        else xa_air_ipa_mv_lanes(nth(1, sp), ops, src, vt, taken, None, None)
    )
    insts = xa_air_blk_insts(blk)
    kept = (
        xa_air_ipa_drop_inst_idxs(insts, 0, al_len(insts), nth(5, rec), None)
        if al_truthy(agg_p)
        else insts
    )
    ninsts = xa_air_list_to_vec(
        xa_append_fast(
            xa_air_opt_licm_vec_to_list(kept, al_wrap((al_len(kept) - 1)), None),
            reverse(nth(1, lr))
        )
    )
    lanes = reverse(nth(0, lr))
    targs = xa_air_term_args(term)
    nterm = (
        xa_air_mk_term("ret", lanes, src, None)
        if al_equal(str(xa_air_term_op(term)), "ret")
        else xa_air_mk_term("jump", [[sym("blk-ref"), xa_air_v_op_arg1(head(targs)), lanes]], src, None)
    )
    return cons(
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ninsts,
            nterm,
            xa_air_blk_attrs(blk)
        ),
        nth(2, lr)
    )

# Fresh return-join parameters for the lane types `tys`. Returns `(params vars taken)`.
def xa_air_ipa_join_params(tys, vt, taken, ps, vs):
    if (tys is None):
        return [reverse(ps), reverse(vs), taken]
    else:
        fr = xa_air_ipa_fresh("ipa_j", vt, taken)
        return xa_air_ipa_join_params(tail(tys), vt, tail(fr), cons([head(fr), head(tys)], ps), cons([sym("var"), head(fr)], vs))

# Rewrites return join `blk` (role `role`) of the clone to carry the lanes `tys`. Returns `(block . taken)`.
def xa_air_ipa_clone_join(blk, role, tys, vt, taken):
    jp = xa_air_ipa_join_params(tys, vt, taken, None, None)
    src = xa_air_term_src(xa_air_blk_term(blk))
    nterm = (
        xa_air_mk_term("ret", nth(1, jp), src, None)
        if al_eq(role, True)
        else xa_air_mk_term("jump", [[sym("blk-ref"), role, nth(1, jp)]], src, None)
    )
    return cons(
        xa_air_mk_blk(
            xa_air_blk_id(blk),
            xa_air_blk_name(blk),
            nth(0, jp),
            xa_air_blk_insts(blk),
            nterm,
            xa_air_blk_attrs(blk)
        ),
        nth(2, jp)
    )

# Map of the blocks of `xs` (`(b ...)` records) by block index.
def xa_air_ipa_by_blk(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_ipa_by_blk(tail(xs), map_put(acc, nth(0, head(xs)), head(xs)))

# Rewrites every block of `fn` from `b` for its clone: sites (`sm`), return joins (`joins`) and forwarding tail calls
# (`fwm`, retargeted through `names`). Returns the block list (reversed in `acc`).
def xa_air_ipa_clone_blks(blocks, b: int, nb: int, fn, sp, lc, sm, fwm, names, tys, taken, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blocks, b)
        site = sm.get(b)
        fwd = fwm.get(b)
        role = (nth(2, lc)).get(xa_air_blk_name(blk))
        r = (xa_air_ipa_clone_site(blk, b, nth(1, site), sp, lc, fn, taken) if (not (site is None)) else (xa_air_ipa_clone_join(blk, role, tys, xa_air_fn_valtbl(fn), taken) if (not (role is None)) else ((
            lambda t0:
                cons(
                    xa_air_mk_blk(
                        xa_air_blk_id(blk),
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        xa_air_blk_insts(blk),
                        xa_air_mk_term(
                            "tailcall",
                            cons([sym("imm-sym"), names.get(nth(1, fwd))], nth(2, fwd)),
                            xa_air_term_src(t0),
                            None
                        ),
                        xa_air_blk_attrs(blk)
                    ),
                    taken
                )
        )(xa_air_blk_term(blk)) if (not (fwd is None)) else cons(blk, taken))))
        return xa_air_ipa_clone_blks(blocks, al_wrap((b + 1)), nb, fn, sp, lc, sm, fwm, names, tys, tail(r), cons(head(r), acc))

# Clones `fn` (local analysis `lc`, spec `sp`) into `new-name` returning the lanes of `sp`; forwarding tail calls
# target the clones named in `names` (original name -> clone name).
def xa_air_ipa_ret_clone(fn, new_name, sp, lc, names, caller_attrs):
    blocks = xa_air_fn_blocks(fn)
    tys = xa_air_ipa_spec_rets(sp)
    nblks = xa_air_ipa_clone_blks(blocks, 0, al_len(blocks), fn, sp, lc, xa_air_ipa_by_blk(nth(0, lc), {}), xa_air_ipa_by_blk(nth(1, lc), {}), names, tys, {}, None)
    nattrs = xa_air_ipa_clone_attrs(xa_air_fn_attrs(fn), caller_attrs, xa_air_ipa_origin_name(fn))
    return xa_air_opt_rebuild_fn(
        xa_air_mk_fn(
            new_name,
            xa_air_fn_params(fn),
            tys,
            (
                (xa_air_fn_effects(fn) | xa_air_eff_bit("trap"))
                if al_truthy(xa_air_ipa_spec_unbox_p(sp))
                else xa_air_fn_effects(fn)
            ),
            xa_air_fn_caps(fn),
            nblks,
            {},
            None,
            {},
            nattrs
        ),
        nblks
    )

# True when a clone under spec `sp` unboxes a site value into an `f64` lane (`h.f64.unbox`, which carries the trap
# effect): an `f64` slot of an `mv` spec, or an `f64` or `mix` field of an aggregate one.
def xa_air_ipa_spec_unbox_p(sp):
    if al_eq(head(sp), sym("mv")):
        return al_bool((not (xa_air_ipa_memq_sym(sym("f64"), nth(1, sp)) is None)))
    else:
        return xa_air_ipa_fcls_unbox_p(nth(3, sp))

# True when a field class of `fcls` is `f64` or `mix`.
def xa_air_ipa_fcls_unbox_p(fcls):
    if (fcls is None):
        return None
    elif (al_eq(head(head(fcls)), sym("f64")) or al_eq(head(head(fcls)), sym("mix"))):
        return True
    else:
        return xa_air_ipa_fcls_unbox_p(tail(fcls))

# Tail of `xs` starting at the symbol `x`, or nil.
def xa_air_ipa_memq_sym(x, xs):
    if (xs is None):
        return None
    elif al_eq(head(xs), x):
        return xs
    else:
        return xa_air_ipa_memq_sym(x, tail(xs))

# Drops instruction indices in `dels` from `insts`.
def xa_air_ipa_drop_inst_idxs(insts, i: int, n: int, dels, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_ipa_drop_inst_idxs(insts, al_wrap((i + 1)), n, dels, (acc if (i in dels) else cons(al_vec_ref(insts, i), acc)))

# Names of `fs` not yet cloned (`rc`) plus, transitively, their forwarding targets, in discovery order.
def xa_air_ipa_clone_closure(work, lcs, rc, seen, acc):
    if (work is None):
        return reverse(acc)
    elif ((head(work) in seen) or (head(work) in rc)):
        return xa_air_ipa_clone_closure(tail(work), lcs, rc, seen, acc)
    else:
        lc = lcs.get(head(work))
        return xa_air_ipa_clone_closure(xa_air_ipa_fwd_names(nth(1, lc), tail(work)), lcs, rc, map_put(seen, head(work), True), cons(head(work), acc))

# Total instruction count of the functions named by `ns`.
def xa_air_ipa_names_insts(ns, fm, acc: int):
    if (ns is None):
        return acc
    else:
        blks = xa_air_fn_blocks(fm.get(head(ns)))
        return xa_air_ipa_names_insts(tail(ns), fm, al_wrap((acc + xa_air_opt_h_inline_count_insts_blks(blks, 0, al_len(blks), 0))))

# Allocates a fresh clone name for each of `ns`. Returns `(names . next-id)`.
def xa_air_ipa_alloc_names(ns, fm, names, id: int):
    if (ns is None):
        return cons(names, id)
    else:
        fr = xa_air_ipa_fresh_name("ret", id, fm)
        return xa_air_ipa_alloc_names(tail(ns), map_put(fm, head(fr), True), map_put(names, head(ns), head(fr)), tail(fr))

# Builds the clones of `ns` under `names`, adding them to `fm` and `new-fns`. Returns `(fm . new-fns)`.
def xa_air_ipa_build_clones(ns, st, names, caller_attrs, fm, new_fns):
    if (ns is None):
        return cons(fm, new_fns)
    else:
        nm = head(ns)
        cf = xa_air_ipa_ret_clone((nth(0, st)).get(nm), names.get(nm), (nth(1, st)).get(nm), (nth(7, st)).get(nm), names, caller_attrs)
        return xa_air_ipa_build_clones(tail(ns), st, names, caller_attrs, map_put(fm, xa_air_fn_name(cf), cf), cons(cf, new_fns))

# Obtains or builds the unboxed clone of `hname` (and of the forwarding targets it reaches) in state
# `st = (fm specs rcache nclones ninsts next-id new-fns lcs)`, within 64 clones and 24000 cloned instructions per module.
# Returns `(clone-name . st2)` or nil.
def xa_air_ipa_get_ret_spec(hname, caller_attrs, st):
    hit = (nth(2, st)).get(hname)
    if (not (hit is None)):
        return cons(hit, st)
    else:
        ns = xa_air_ipa_clone_closure([hname], nth(7, st), nth(2, st), {}, None)
        ni = xa_air_ipa_names_insts(ns, nth(0, st), 0)
        if ((al_wrap((nth(3, st) + xa_list_len(ns))) > 64) or (al_wrap((nth(4, st) + ni)) > 24000)):
            return None
        else:
            an = xa_air_ipa_alloc_names(ns, nth(0, st), nth(2, st), nth(5, st))
            bc = xa_air_ipa_build_clones(ns, st, head(an), caller_attrs, nth(0, st), nth(6, st))
            return cons(
                head(an).get(hname),
                [
                    head(bc),
                    nth(1, st),
                    head(an),
                    al_wrap((nth(3, st) + xa_list_len(ns))),
                    al_wrap((nth(4, st) + ni)),
                    tail(an),
                    tail(bc),
                    nth(7, st)
                ]
            )

# True when `nm` immediately escapes in `insts` (passed to any call or compared by `h.eq`).
def xa_air_ipa_var_escapes_insts_p(insts, i: int, n: int, vset):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        if ((al_equal(op, "call") or
                al_equal(op, "call.u") or
                al_equal(op, "call.rt") or
                al_equal(op, "call.clo") or
                al_equal(op, "h.mv.call") or
                al_equal(op, "h.eq")) and
            al_truthy(xa_air_ipa_ops_ref_p(xa_air_inst_args(ins), vset))):
            return True
        else:
            return xa_air_ipa_var_escapes_insts_p(insts, al_wrap((i + 1)), n, vset)

# True when `nm` immediately escapes in non-cold `blocks` (direct `ret`, `tailcall*`, call arg, or `h.eq`).
def xa_air_ipa_var_escapes_p(blocks, b: int, nb: int, vset):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")
        insts = xa_air_blk_insts(blk)
        term = xa_air_blk_term(blk)
        top = ("" if (term is None) else str(xa_air_term_op(term)))
        if ((not al_truthy(cold_p)) and
            (al_truthy(xa_air_ipa_var_escapes_insts_p(insts, 0, al_len(insts), vset)) or
                ((al_equal(top, "ret") or
                        al_equal(top, "tailcall") or
                        al_equal(top, "tailcall.u") or
                        al_equal(top, "tailcall.clo")) and
                    al_truthy(xa_air_ipa_ops_ref_p(xa_air_term_args(term), vset))))):
            return True
        else:
            return xa_air_ipa_var_escapes_p(blocks, al_wrap((b + 1)), nb, vset)

# Allocates fresh SSA destination specs `(name ty)` for each lane type in `ftys`.
def xa_air_ipa_fresh_dsts(ftys, used, cnt: int, dsts, vars):
    if (ftys is None):
        return [reverse(dsts), reverse(vars), used, cnt]
    else:
        fr = xa_air_opt_fresh_var("ipa_f", cnt, used)
        nm = head(fr)
        ncnt = tail(fr)
        return xa_air_ipa_fresh_dsts(tail(ftys), map_put(used, nm, True), ncnt, cons([nm, head(ftys)], dsts), cons([sym("var"), nm], vars))

# Element of field class `c` rebuilt from `lanes`: a fresh `h.const` for `const`, a fresh box for `f64`, else the lane.
# Returns `(elem lanes-rest insts-rev used cnt)`.
def xa_air_ipa_recon_elem(c, lanes, src, used, cnt: int, acc):
    k = head(c)
    if al_eq(k, sym("const")):
        fr = xa_air_opt_fresh_var("ipa_s", cnt, used)
        return [
            [sym("var"), head(fr)],
            lanes,
            cons(xa_air_mk_inst([[head(fr), "val"]], "h.const", [nth(1, c)], None, src, None), acc),
            map_put(used, head(fr), True),
            tail(fr)
        ]
    elif al_eq(k, sym("f64")):
        fr = xa_air_opt_fresh_var("ipa_b", cnt, used)
        return [
            [sym("var"), head(fr)],
            tail(lanes),
            cons(
                xa_air_mk_inst([[head(fr), "val"]], "h.f64.box", [head(lanes)], [["kind", "f64"]], src, None),
                acc
            ),
            map_put(used, head(fr), True),
            tail(fr)
        ]
    else:
        return [head(lanes), tail(lanes), acc, used, cnt]

# Elements of a record rebuilt from `lanes` under the field classes `fcls`; the constant `tag` of a dispatch arm (or
# nil) decides each `mix` field. Returns `(elems insts-rev used cnt)`.
def xa_air_ipa_recon_elems(fcls, lanes, tag, src, used, cnt: int, elems, acc):
    if (fcls is None):
        return [reverse(elems), acc, used, cnt]
    else:
        c = head(fcls)
        mix_p = al_eq(head(c), sym("mix"))
        r = (xa_air_ipa_recon_elem(c, lanes, src, used, cnt, acc) if (not al_truthy(mix_p)) else (xa_air_ipa_recon_elem([sym("f64")], tail(lanes), src, used, cnt, acc) if al_truthy(xa_air_v_in_list_p(tag, nth(1, c))) else [head(lanes), tail(tail(lanes)), acc, used, cnt]))
        return xa_air_ipa_recon_elems(tail(fcls), nth(1, r), tag, src, nth(3, r), nth(4, r), cons(nth(0, r), elems), nth(2, r))

# Emits raw struct field stores of type `fty` at offsets `16 + 8k` onto reversed `acc`.
def xa_air_ipa_emit_raw_stores(fvars, pvar, k: int, fty, src, acc):
    if (fvars is None):
        return acc
    else:
        return xa_air_ipa_emit_raw_stores(tail(fvars), pvar, al_wrap((k + 1)), fty, src, cons(
            xa_air_mk_inst(
                None,
                "l.store",
                [[sym("imm-type"), fty], pvar, [sym("imm-i"), al_wrap((16 + al_wrap((k * 8))))], head(fvars)],
                None,
                src,
                None
            ),
            acc
        ))

# Instructions (reversed onto `acc`) rebuilding record `r-dst` of aggregate spec `sp` from `elems`. Returns
# `(insts-rev used cnt)`.
def xa_air_ipa_recon_rec(sp, r_dst, elems, src, used, cnt: int, acc):
    kind = nth(1, sp)
    if al_eq(kind, sym("pair")):
        return [cons(xa_air_mk_inst([r_dst], "h.cons", elems, None, src, None), acc), used, cnt]
    elif al_eq(kind, sym("vec")):
        return [cons(xa_air_mk_inst([r_dst], "h.vec.new", elems, None, src, None), acc), used, cnt]
    else:
        ri = nth(4, sp)
        f1 = xa_air_opt_fresh_var("ipa_s", cnt, used)
        u1 = map_put(used, head(f1), True)
        f2 = xa_air_opt_fresh_var("ipa_p", tail(f1), u1)
        pvar = [sym("var"), head(f2)]
        fty = ("i64" if al_eq(head(head(nth(3, sp))), sym("i64")) else "f64")
        cins = xa_air_mk_inst([[head(f1), "val"]], "h.const", [[sym("imm-sym"), nth(2, ri)]], None, src, None)
        ains = xa_air_mk_inst(
            [[head(f2), "ptr"]],
            "l.alloc",
            [[sym("imm-i"), nth(0, ri)], [sym("imm-i"), nth(1, ri)]],
            None,
            src,
            None
        )
        s0 = xa_air_mk_inst(
            None,
            "l.store",
            [[sym("imm-type"), "val"], pvar, [sym("imm-i"), 8], [sym("var"), head(f1)]],
            None,
            src,
            None
        )
        acc1 = xa_air_ipa_emit_raw_stores(elems, pvar, 0, fty, src, cons(s0, cons(ains, cons(cins, acc))))
        return [
            cons(xa_air_mk_inst([r_dst], "l.tag", [pvar, [sym("imm-i"), 5]], None, src, None), acc1),
            map_put(u1, head(f2), True),
            tail(f2)
        ]

# Destinations of an `mv` call (the original `dsts`, with a fresh `f64` lane for each unboxed slot) and the re-boxing
# of those slots. Returns `(dsts insts-rev used cnt)`.
def xa_air_ipa_mv_dsts(cls, dsts, src, used, cnt: int, nd, acc):
    if (cls is None):
        return [reverse(nd), acc, used, cnt]
    elif al_eq(head(cls), sym("f64")):
        fr = xa_air_opt_fresh_var("ipa_f", cnt, used)
        return xa_air_ipa_mv_dsts(tail(cls), tail(dsts), src, map_put(used, head(fr), True), tail(fr), cons([head(fr), "f64"], nd), cons(
            xa_air_mk_inst(
                [[xa_air_v_dst_name(head(dsts)), "val"]],
                "h.f64.box",
                [[sym("var"), head(fr)]],
                [["kind", "f64"]],
                src,
                None
            ),
            acc
        ))
    else:
        return xa_air_ipa_mv_dsts(tail(cls), tail(dsts), src, used, cnt, cons(head(dsts), nd), acc)

# Call-site entry of `ins` in caller `caller`: `(callee spec)` for a plain direct `call` of a callee with a spec other
# than `caller` itself, whose capabilities, arguments and `val` results match, or nil.
def xa_air_ipa_site_spec(ins, caller, vt, ccaps, st):
    args = xa_air_inst_args(ins)
    hname = (
        str(xa_air_v_op_arg1(head(args)))
        if (al_equal(str(xa_air_inst_op(ins)), "call") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        else None
    )
    sp = (
        None
        if ((hname is None) or al_equal(hname, xa_air_fn_name(caller)))
        else (nth(1, st)).get(hname)
    )
    hfn = (
        None
        if ((not pairp(sp)) or al_eq(sp, sym("none")) or al_eq(sp, sym("pending")))
        else (nth(0, st)).get(hname)
    )
    if ((not (hfn is None)) and
        al_truthy(xa_air_ipa_call_ok_p(ins, vt)) and
        al_truthy(xa_air_cap_allowed_p((lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(hfn)), ccaps)) and
        al_truthy(xa_air_opt_h_inline_args_match_p(tail(args), xa_air_fn_params(hfn), vt)) and
        al_truthy(xa_air_opt_h_inline_dsts_match_p(xa_air_inst_dsts(ins), xa_air_fn_rets(hfn)))):
        return [hname, sp]
    else:
        return None

# Block under construction `(name params attrs insts-rev)` with `ins` appended.
def xa_air_ipa_rc_push(cur, ins):
    return [nth(0, cur), nth(1, cur), nth(2, cur), cons(ins, nth(3, cur))]

# Block under construction with the reversed instructions `insts-rev` appended.
def xa_air_ipa_rc_push_all(cur, insts_rev):
    return [nth(0, cur), nth(1, cur), nth(2, cur), xa_append_fast(insts_rev, nth(3, cur))]

# Finished block of `cur` ending in `term` (the rebuild renumbers ids).
def xa_air_ipa_rc_close(cur, term):
    return xa_air_mk_blk(
        0,
        nth(0, cur),
        nth(1, cur),
        xa_air_list_to_vec(reverse(nth(3, cur))),
        term,
        nth(2, cur)
    )

# Fresh block names for `k` blocks. Returns `(names used cnt)`.
def xa_air_ipa_fresh_blks(k: int, used, cnt: int, acc):
    if (k <= 0):
        return [reverse(acc), used, cnt]
    else:
        fr = xa_air_opt_fresh_var("ipa_rb", cnt, used)
        return xa_air_ipa_fresh_blks(al_wrap((k - 1)), map_put(used, head(fr), True), tail(fr), cons(head(fr), acc))

# Dispatch arm rebuilding the `mix` record with constant `tag` from the call `lanes` (the tag lane first) and jumping
# to `kname` with it. Returns `(block used cnt)`.
def xa_air_ipa_rc_arm(sp, tag, lanes, aname, kname, src, attrs, used, cnt: int):
    er = xa_air_ipa_recon_elems(cons([sym("const"), tag], tail(nth(3, sp))), tail(lanes), tag, src, used, cnt, None, None)
    fr = xa_air_opt_fresh_var("ipa_r", nth(3, er), nth(2, er))
    rr = xa_air_ipa_recon_rec(sp, [head(fr), "val"], nth(0, er), src, map_put(nth(2, er), head(fr), True), tail(fr), nth(1, er))
    term = xa_air_mk_term("jump", [[sym("blk-ref"), kname, [[sym("var"), head(fr)]]]], src, None)
    return [xa_air_ipa_rc_close([aname, None, attrs, nth(0, rr)], term), nth(1, rr), nth(2, rr)]

# Test instructions (reversed onto `acc`) and branch of one dispatch step: `tag-lane == tag` goes to `then`.
# Returns `(insts-rev term used cnt)`.
def xa_air_ipa_rc_test(tag, tag_lane, then, els, src, used, cnt: int, acc):
    f1 = xa_air_opt_fresh_var("ipa_k", cnt, used)
    u1 = map_put(used, head(f1), True)
    f2 = xa_air_opt_fresh_var("ipa_q", tail(f1), u1)
    return [
        cons(
            xa_air_mk_inst([[head(f2), "b1"]], "h.eq", [tag_lane, [sym("var"), head(f1)]], None, src, None),
            cons(xa_air_mk_inst([[head(f1), "val"]], "h.const", [tag], None, src, None), acc)
        ),
        xa_air_mk_term(
            "br",
            [[sym("var"), head(f2)], [sym("blk-ref"), then, None], [sym("blk-ref"), els, None]],
            src,
            None
        ),
        map_put(u1, head(f2), True),
        tail(f2)
    ]

# Emits the dispatch of the remaining tags `tags` (arm names `anames`, test block names `tnames`): `cur` is closed with
# the test of the first tag, the later tests and every arm are added to `out`. Returns `(out used cnt)`.
def xa_air_ipa_rc_chain(sp, tags, anames, tnames, lanes, kname, cur, out, src, attrs, used, cnt: int):
    ar = xa_air_ipa_rc_arm(sp, head(tags), lanes, head(anames), kname, src, attrs, used, cnt)
    if (tail(tags) is None):
        return [
            cons(
                nth(0, ar),
                cons(
                    xa_air_ipa_rc_close(cur, xa_air_mk_term("jump", [[sym("blk-ref"), head(anames), None]], src, None)),
                    out
                )
            ),
            nth(1, ar),
            nth(2, ar)
        ]
    else:
        els = (head(tail(anames)) if (tail(tail(tags)) is None) else head(tnames))
        tr = xa_air_ipa_rc_test(head(tags), head(lanes), head(anames), els, src, nth(1, ar), nth(2, ar), nth(3, cur))
        closed = xa_air_ipa_rc_close([nth(0, cur), nth(1, cur), nth(2, cur), nth(0, tr)], nth(1, tr))
        out1 = cons(nth(0, ar), cons(closed, out))
        if (tail(tail(tags)) is None):
            lr = xa_air_ipa_rc_arm(sp, head(tail(tags)), lanes, head(tail(anames)), kname, src, attrs, nth(2, tr), nth(3, tr))
            return [cons(nth(0, lr), out1), nth(1, lr), nth(2, lr)]
        else:
            return xa_air_ipa_rc_chain(sp, tail(tags), tail(anames), tail(tnames), lanes, kname, [head(tnames), None, attrs, None], out1, src, attrs, nth(2, tr), nth(3, tr))

# Rewrites call `ins` (callee `snm`, spec `sp`) onto block `cur`: an `mv` or plain aggregate site in place; a `mix`
# site closes `cur` with its tag dispatch and continues in a fresh block taking the record. Returns
# `(cur out used cnt)`.
def xa_air_ipa_rc_site(ins, snm, sp, cur, out, attrs, used, cnt: int):
    dsts = xa_air_inst_dsts(ins)
    src = xa_air_inst_src(ins)
    tys = xa_air_ipa_spec_rets(sp)
    cattrs = ([["mv-exact", True]] if (xa_list_len(tys) >= 2) else None)
    cargs = cons([sym("imm-sym"), snm], tail(xa_air_inst_args(ins)))
    if al_eq(head(sp), sym("mv")):
        md = xa_air_ipa_mv_dsts(nth(1, sp), dsts, src, used, cnt, None, None)
        cins = xa_air_mk_inst(nth(0, md), "call", cargs, None, src, cattrs)
        return [xa_air_ipa_rc_push_all(cur, xa_append_fast(nth(1, md), [cins])), out, nth(2, md), nth(3, md)]
    else:
        fd = xa_air_ipa_fresh_dsts(tys, used, cnt, None, None)
        cins = xa_air_mk_inst(nth(0, fd), "call", cargs, None, src, cattrs)
        cur1 = xa_air_ipa_rc_push(cur, cins)
        if (nth(5, sp) is None):
            er = xa_air_ipa_recon_elems(nth(3, sp), nth(1, fd), None, src, nth(2, fd), nth(3, fd), None, None)
            rr = xa_air_ipa_recon_rec(sp, head(dsts), nth(0, er), src, nth(2, er), nth(3, er), nth(1, er))
            return [xa_air_ipa_rc_push_all(cur1, nth(0, rr)), out, nth(1, rr), nth(2, rr)]
        else:
            m = xa_list_len(nth(5, sp))
            bn = xa_air_ipa_fresh_blks(al_wrap((al_wrap((m + al_wrap((m - 2)))) + 1)), nth(2, fd), nth(3, fd), None)
            names = nth(0, bn)
            kname = head(names)
            anames = xa_air_ipa_take(tail(names), m, None)
            tnames = xa_air_ipa_drop(tail(names), m)
            cr = xa_air_ipa_rc_chain(sp, nth(5, sp), anames, tnames, nth(1, fd), kname, cur1, out, src, attrs, nth(1, bn), nth(2, bn))
            return [[kname, [[xa_air_v_dst_name(head(dsts)), "val"]], attrs, None], nth(0, cr), nth(1, cr), nth(2, cr)]

# First `k` elements of `xs`.
def xa_air_ipa_take(xs, k: int, acc):
    if ((k <= 0) or (xs is None)):
        return reverse(acc)
    else:
        return xa_air_ipa_take(tail(xs), al_wrap((k - 1)), cons(head(xs), acc))

# `xs` without its first `k` elements.
def xa_air_ipa_drop(xs, k: int):
    if ((k <= 0) or (xs is None)):
        return xs
    else:
        return xa_air_ipa_drop(tail(xs), al_wrap((k - 1)))

# True when an aggregate call site with destination record `r` may be rewritten under spec `sp` in caller context `cx`:
# the record must not escape, and a `mix` site needs a caller whose blocks may be split.
def xa_air_ipa_agg_site_ok_p(sp, r, cx):
    return (
        (True if (nth(5, sp) is None) else nth(5, cx))
        if (not al_truthy(xa_air_ipa_var_escapes_p(nth(2, cx), 0, nth(3, cx), map_put({}, r, True))))
        else None
    )

# Rewrites the call sites of `insts` from `i` in the non-cold caller block `blk` (`cx` = `(caller ccaps cblocks cnb vt
# split-ok)`): `cur` is the block being built `(name params attrs insts-rev)` and `out` the finished blocks
# (reversed). Returns `(out st used cnt chg)`.
def xa_air_ipa_rc_insts(insts, i: int, n: int, blk, cx, cur, out, st, used, cnt: int, chg):
    if (i >= n):
        return [cons(xa_air_ipa_rc_close(cur, xa_air_blk_term(blk)), out), st, used, cnt, chg]
    else:
        ins = al_vec_ref(insts, i)
        ss = (
            None
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))
            else xa_air_ipa_site_spec(ins, nth(0, cx), nth(4, cx), nth(1, cx), st)
        )
        sp = (None if (ss is None) else nth(1, ss))
        ok = (
            (
                True
                if al_eq(head(sp), sym("mv"))
                else xa_air_ipa_agg_site_ok_p(sp, xa_air_v_dst_name(head(xa_air_inst_dsts(ins))), cx)
            )
            if (not (sp is None))
            else None
        )
        sr = (
            xa_air_ipa_get_ret_spec(nth(0, ss), xa_air_fn_attrs(nth(0, cx)), st)
            if al_truthy(ok)
            else None
        )
        if (sr is None):
            return xa_air_ipa_rc_insts(insts, al_wrap((i + 1)), n, blk, cx, xa_air_ipa_rc_push(cur, ins), out, st, used, cnt, chg)
        else:
            r = xa_air_ipa_rc_site(ins, head(sr), sp, cur, out, (["cold"] if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) else None), used, cnt)
            return xa_air_ipa_rc_insts(insts, al_wrap((i + 1)), n, blk, cx, nth(0, r), nth(1, r), tail(sr), nth(2, r), nth(3, r), True)

# Rewrites the call sites of every block of the caller from `b`. Returns `(blocks-rev st used cnt chg)`.
def xa_air_ipa_rc_blks(blocks, b: int, nb: int, cx, st, used, cnt: int, acc, chg):
    if (b >= nb):
        return [acc, st, used, cnt, chg]
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_ipa_rc_insts(insts, 0, al_len(insts), blk, cx, [xa_air_blk_name(blk), xa_air_blk_params(blk), xa_air_blk_attrs(blk), None], None, st, used, cnt, None)
        return xa_air_ipa_rc_blks(blocks, al_wrap((b + 1)), nb, cx, nth(1, r), nth(2, r), nth(3, r), (xa_append_fast(nth(0, r), acc) if al_truthy(nth(4, r)) else cons(blk, acc)), (chg if al_truthy(chg) else nth(4, r)))

# True when a caller may have blocks split at call sites: no handler block and no catch, arena or `h.case` op.
def xa_air_ipa_split_ok_p(blocks, b: int, nb: int):
    if (b >= nb):
        return True
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler")):
        return None
    elif al_truthy(xa_air_ipa_region_insts_p(xa_air_blk_insts(al_vec_ref(blocks, b)), 0)):
        return None
    else:
        return xa_air_ipa_split_ok_p(blocks, al_wrap((b + 1)), nb)

# True when an instruction of `insts` from `i` opens or closes a catch or arena region or is an `h.case`.
def xa_air_ipa_region_insts_p(insts, i: int):
    if (i >= al_len(insts)):
        return None
    elif al_truthy((
        lambda op:
            al_or(xa_air_sroa_bx_region_op_p(op), lambda: al_equal(op, "h.case"))
    )(str(xa_air_inst_op(al_vec_ref(insts, i))))):
        return True
    else:
        return xa_air_ipa_region_insts_p(insts, al_wrap((i + 1)))

# Adds every block name of `blocks` from `b` to the name set `used`.
def xa_air_ipa_blk_names(blocks, b: int, nb: int, used):
    if (b >= nb):
        return used
    else:
        return xa_air_ipa_blk_names(blocks, al_wrap((b + 1)), nb, map_put(used, xa_air_blk_name(al_vec_ref(blocks, b)), True))

# Applies return-value rewriting to the call sites of one `-O2` (`loop-opt`) caller.
def xa_air_ipa_ret_caller(fn, st):
    if (not al_truthy(xa_air_ipa_loop_opt_p(fn))):
        return cons(fn, st)
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        vt = xa_air_fn_valtbl(fn)
        ccaps = (lambda c: (c if numberp(c) else 0))(xa_air_fn_caps(fn))
        cx = [fn, ccaps, blocks, nb, vt, xa_air_ipa_split_ok_p(blocks, 0, nb)]
        used = xa_air_ipa_blk_names(blocks, 0, nb, (vt if mapp(vt) else {}))
        r = xa_air_ipa_rc_blks(blocks, 0, nb, cx, st, used, 0, None, None)
        if al_truthy(nth(4, r)):
            return cons(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(reverse(nth(0, r)))), nth(1, r))
        else:
            return cons(fn, nth(1, r))

# True when a block of `blocks` from `b` is a `loop-header` (the caller is a loop).
def xa_air_ipa_loop_fn_p(blocks, b: int, nb: int):
    if (b >= nb):
        return None
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header")):
        return True
    else:
        return xa_air_ipa_loop_fn_p(blocks, al_wrap((b + 1)), nb)

# One Pass B sweep over `fs` rewriting the callers whose loop-ness is `loops` (loops first, so the module clone
# budget goes to the call sites that repeat). Returns `(funcs st changed)`.
def xa_air_ipa_ret_sroa_loop(fs, loops, st, acc, chg):
    if (fs is None):
        return [reverse(acc), st, chg]
    else:
        fn = head(fs)
        blks = xa_air_fn_blocks(fn)
        r = (
            xa_air_ipa_ret_caller(fn, st)
            if al_eq(loops, xa_air_ipa_loop_fn_p(blks, 0, al_len(blks)))
            else cons(fn, st)
        )
        nfn = head(r)
        return xa_air_ipa_ret_sroa_loop(tail(fs), loops, tail(r), cons(nfn, acc), (chg if al_truthy(chg) else al_bool((not al_eq(nfn, fn)))))

# True when some name of `ks` has a spec in `specs`.
def xa_air_ipa_any_spec_p(ks, specs):
    if (ks is None):
        return None
    elif pairp(specs.get(head(ks))):
        return True
    else:
        return xa_air_ipa_any_spec_p(tail(ks), specs)

# Pass B entry point: unboxes the returns of the callees of `-O2` (`loop-opt`) callers (module data kinds
# `data-kinds` name the `f64` literals).
def xa_air_ipa_ret_sroa(funcs, data_kinds):
    if (pairp(funcs) and al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "wasm-compact"))):
        return funcs
    else:
        fm = xa_air_sroa_fn_map(funcs, {})
        lcs = xa_air_ipa_ret_locals(map_keys(xa_air_ipa_called_names(funcs, {})), fm, data_kinds, {}, {})
        if al_num_eq(al_len(lcs), 0):
            return funcs
        else:
            specs = xa_air_ipa_spec_fix(map_keys(lcs), lcs, {}, fm, al_wrap((al_len(lcs) + 1)))
            if (not al_truthy(xa_air_ipa_any_spec_p(map_keys(specs), specs))):
                return funcs
            else:
                p1 = xa_air_ipa_ret_sroa_loop(funcs, True, [fm, specs, {}, 0, 0, 0, None, lcs], None, None)
                p2 = xa_air_ipa_ret_sroa_loop(nth(0, p1), None, nth(1, p1), None, None)
                c1 = reverse(nth(6, nth(1, p2)))
                st2 = xa_air_ipa_st_new_fns(nth(1, p2), None)
                p3 = xa_air_ipa_ret_sroa_loop(c1, True, st2, None, None)
                p4 = xa_air_ipa_ret_sroa_loop(nth(0, p3), None, nth(1, p3), None, None)
                if (al_truthy(nth(2, p1)) or al_truthy(nth(2, p2))):
                    return xa_append_fast(nth(0, p2), xa_append_fast(nth(0, p4), reverse(nth(6, nth(1, p4)))))
                else:
                    return funcs

# Pass B state `st` with its list of new clones replaced by `fns`.
def xa_air_ipa_st_new_fns(st, fns):
    return [nth(0, st), nth(1, st), nth(2, st), nth(3, st), nth(4, st), nth(5, st), fns, nth(7, st)]

# Operand `op` as a comparable immediate (a fixnum, symbol, `nil` or `t`), or nil.
def xa_air_sroa_tt_imm(op):
    tag = (head(op) if pairp(op) else None)
    if al_eq(tag, sym("imm-i")):
        if (xa_air_sroa_imm_int(op) is None):
            return None
        else:
            return op
    elif (al_eq(tag, sym("imm-sym")) or al_eq(tag, sym("imm-nil")) or al_eq(tag, sym("imm-t"))):
        return op
    else:
        return None

# Value of operand `op` during a thread walk: its binding in `env` (an operand, `(cst imm)` for a skipped `h.const`, or
# 'true / 'false for a decided test), then the `h.const` immediate `cvm` records for a variable, else the operand.
def xa_air_sroa_tt_val(op, env, cvm):
    nm = xa_air_sroa_vname(op)
    v0 = (env.get(nm) if ((not (nm is None)) and (nm in env)) else op)
    v = (nth(1, v0) if (pairp(v0) and al_eq(head(v0), sym("cst"))) else v0)
    vn = (None if symbolp(v) else xa_air_sroa_vname(v))
    if ((not (vn is None)) and (vn in cvm)):
        return cvm.get(vn)
    else:
        return v

# Truth ('true / 'false) of `h.eq` on two walk values, decided like AIR-H constant folding (`xa-air-opt-h-eval-eq`:
# symbols compare case-insensitively and `t` is the symbol `t`), or nil unless both are comparable immediates.
def xa_air_sroa_tt_eq(a, b):
    ia = (None if symbolp(a) else xa_air_sroa_tt_imm(a))
    ib = (None if symbolp(b) else xa_air_sroa_tt_imm(b))
    if ((ia is None) or (ib is None)):
        return None
    else:
        r = xa_air_opt_h_eval_eq(ia, ib, {})
        if (r is None):
            return None
        elif al_truthy(tail(r)):
            return sym("true")
        else:
            return sym("false")

# Walk environment after the constant and test instructions of a skipped block: constants bind `(cst imm)` (their
# immediate for tests only: an edge argument never becomes an immediate, which a `val` parameter would read as a raw
# word), decided tests their truth and undecided ones their own name. Returns nil at any other instruction (the walk
# stops before such a block).
def xa_air_sroa_tt_insts(insts, i, n, env, cvm):
    if (i >= n):
        return env
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        d = xa_air_sroa_dst1(ins)
        args = xa_air_inst_args(ins)
        if ((d is None) or (not pairp(args))):
            return None
        elif al_equal(op, "h.const"):
            c = xa_air_sroa_tt_imm(head(args))
            return xa_air_sroa_tt_insts(insts, al_wrap((i + 1)), n, map_put(env, d, ([sym("var"), d] if (c is None) else [sym("cst"), c])), cvm)
        elif ((al_equal(op, "h.eq") or al_equal(op, "h.ne")) and pairp(tail(args))):
            r = xa_air_sroa_tt_eq(xa_air_sroa_tt_val(nth(0, args), env, cvm), xa_air_sroa_tt_val(nth(1, args), env, cvm))
            return xa_air_sroa_tt_insts(insts, al_wrap((i + 1)), n, map_put(env, d, ([sym("var"), d] if (r is None) else (r if al_equal(op, "h.eq") else (sym("false") if al_eq(r, sym("true")) else sym("true"))))), cvm)
        else:
            return None

# Edge arguments `args` under the walk environment (a decided test or a skipped constant stands for its own,
# region-local, name, which the safety check then rejects).
def xa_air_sroa_tt_args(args, env, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        nm = xa_air_sroa_vname(a)
        v = (env.get(nm) if ((not (nm is None)) and (nm in env)) else a)
        return xa_air_sroa_tt_args(tail(args), env, cons((a if (symbolp(v) or al_eq(head(v), sym("cst"))) else v), acc))

# Successor edge `(name args decided)` of a skipped block's terminator under `env`: a `jump`, or the arm of a `br`
# whose condition the walk decided. Nil for any other terminator or an undecided `br`.
def xa_air_sroa_tt_next(term, env):
    op = str(xa_air_term_op(term))
    args = xa_air_term_args(term)
    c = (xa_air_sroa_tt_val(head(args), env, {}) if (al_equal(op, "br") and pairp(args)) else None)
    e = (head(args) if al_equal(op, "jump") else (nth(1, args) if al_eq(c, sym("true")) else (nth(2, args) if al_eq(c, sym("false")) else None)))
    if al_eq(xa_air_v_op_tag(e), sym("blk-ref")):
        return [nth(1, e), xa_air_sroa_tt_args(nth(2, e), env, None), al_bool((not al_equal(op, "jump")))]
    else:
        return None

# Binds block parameters to the walk values of their edge arguments.
def xa_air_sroa_tt_bind(ps, args, env):
    if ((ps is None) or (args is None)):
        return env
    else:
        return xa_air_sroa_tt_bind(tail(ps), tail(args), map_put(env, xa_air_v_param_name(head(ps)), head(args)))

# Follows the edge into block `name` carrying `args` (`cx` = `(blocks blkidx inc badt cvm)`). The first block (the
# join) may have any number of predecessors; each later one is skipped only when the previous block is its sole
# predecessor and it holds nothing but constants and tests. Returns `(target targs decided region)` for the first block
# the walk cannot skip, or nil to abort (a loop header, a special block, an arity mismatch, a cycle, or too long a
# chain). A loop header is never walked through: the retargeted edge would enter its loop below the header, leaving a
# cycle without one.
def xa_air_sroa_tt_walk(name, args, env, cx, steps: int, decided, region):
    bi = (nth(1, cx)).get(name)
    blk = (None if (bi is None) else al_vec_ref(nth(0, cx), bi))
    first = al_bool(al_num_eq(al_len(region), 0))
    if ((blk is None) or
        (name in nth(3, cx)) or
        (name in region) or
        (steps <= 0) or
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "loop-header")) or
        (not al_num_eq(xa_list_len(xa_air_blk_params(blk)), xa_list_len(args)))):
        return None
    else:
        single = (first if al_truthy(first) else al_bool(al_num_eq(xa_list_len((nth(2, cx)).get(name)), 1)))
        insts = xa_air_blk_insts(blk)
        env1 = xa_air_sroa_tt_bind(xa_air_blk_params(blk), args, env)
        env2 = (xa_air_sroa_tt_insts(insts, 0, al_len(insts), env1, nth(4, cx)) if al_truthy(single) else None)
        nx = (None if (env2 is None) else xa_air_sroa_tt_next(xa_air_blk_term(blk), env2))
        if (not (nx is None)):
            return xa_air_sroa_tt_walk(nth(0, nx), nth(1, nx), env2, cx, al_wrap((steps - 1)), (decided if al_truthy(decided) else nth(2, nx)), map_put(region, name, True))
        elif al_truthy(first):
            return None
        else:
            return [name, args, decided, region]

# Adds the parameters and destinations of the region blocks `names` to the set `s`.
def xa_air_sroa_tt_defs(names, cx, s):
    if (names is None):
        return s
    else:
        blk = al_vec_ref(nth(0, cx), (nth(1, cx)).get(head(names)))
        return xa_air_sroa_tt_defs(tail(names), cx, xa_air_sroa_defs_insts(
            xa_air_blk_insts(blk),
            0,
            al_len(xa_air_blk_insts(blk)),
            xa_air_sroa_defs_dsts(xa_air_blk_params(blk), s)
        ))

# True when an operand of `ops` (block-reference arguments included) names a member of `rn`.
def xa_air_sroa_tt_ops_use_p(ops, rn):
    if (ops is None):
        return None
    else:
        op = head(ops)
        tag = (head(op) if pairp(op) else None)
        if (al_eq(tag, sym("var")) and (nth(1, op) in rn)):
            return True
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_sroa_tt_ops_use_p(xa_append_fast(nth(2, op), tail(ops)), rn)
        elif al_eq(tag, sym("sw-arm")):
            return xa_air_sroa_tt_ops_use_p(cons(nth(2, op), tail(ops)), rn)
        else:
            return xa_air_sroa_tt_ops_use_p(tail(ops), rn)

# True when a `len-of` fact of `facts` names a member of `rn`.
def xa_air_sroa_tt_facts_use_p(facts, rn):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and al_equal(head(head(facts)), "len-of") and (nth(1, head(facts)) in rn)):
        return True
    else:
        return xa_air_sroa_tt_facts_use_p(tail(facts), rn)

# True when an instruction of `insts` from `i` reads a member of `rn`.
def xa_air_sroa_tt_insts_use_p(insts, i, n, rn):
    if (i >= n):
        return None
    elif (al_truthy(xa_air_sroa_tt_ops_use_p(xa_air_inst_args(al_vec_ref(insts, i)), rn)) or
        al_truthy(xa_air_sroa_tt_facts_use_p(xa_air_inst_facts(al_vec_ref(insts, i)), rn))):
        return True
    else:
        return xa_air_sroa_tt_insts_use_p(insts, al_wrap((i + 1)), n, rn)

# True when the facts of a block parameter of `ps` name a member of `rn` (a `len-of` fact).
def xa_air_sroa_tt_params_use_p(ps, rn):
    if (ps is None):
        return None
    elif al_truthy(xa_air_sroa_tt_facts_use_p((nth(2, head(ps)) if (pairp(tail(head(ps))) and pairp(tail(tail(head(ps))))) else None), rn)):
        return True
    else:
        return xa_air_sroa_tt_params_use_p(tail(ps), rn)

# Worklist search from the thread target: true when a block reachable without entering the region reads a region
# name in an instruction, a terminator or a parameter fact (the retargeted edge would bypass its definition).
def xa_air_sroa_tt_unsafe_p(work, cx, region, rn, seen):
    if (work is None):
        return None
    else:
        nm = head(work)
        bi = (nth(1, cx)).get(nm)
        if ((nm in seen) or (nm in region) or (bi is None)):
            return xa_air_sroa_tt_unsafe_p(tail(work), cx, region, rn, seen)
        else:
            blk = al_vec_ref(nth(0, cx), bi)
            insts = xa_air_blk_insts(blk)
            if (al_truthy(xa_air_sroa_tt_insts_use_p(insts, 0, al_len(insts), rn)) or
                al_truthy(xa_air_sroa_tt_params_use_p(xa_air_blk_params(blk), rn)) or
                al_truthy(xa_air_sroa_tt_ops_use_p(xa_air_term_args(xa_air_blk_term(blk)), rn))):
                return True
            else:
                return xa_air_sroa_tt_unsafe_p(xa_append_fast(xa_air_sroa_succ_names(blk, {}), tail(work)), cx, region, rn, map_put(seen, nm, True))

# Threaded replacement of the edge `e` leaving block `pname`, or nil: the walk must decide a branch, end at an
# ordinary block other than `pname` that is not a loop header, pass it only values defined outside the region, and no
# block it reaches without re-entering the region may read a region name.
def xa_air_sroa_tt_edge(e, pname, cx):
    w = (
        xa_air_sroa_tt_walk(nth(1, e), nth(2, e), {}, cx, 12, None, {})
        if al_eq(xa_air_v_op_tag(e), sym("blk-ref"))
        else None
    )
    if ((w is None) or
        (not al_truthy(nth(2, w))) or
        al_equal(nth(0, w), pname) or
        (pname in nth(3, w))):
        return None
    else:
        tb = al_vec_ref(nth(0, cx), (nth(1, cx)).get(nth(0, w)))
        rn = xa_air_sroa_tt_defs(map_keys(nth(3, w)), cx, {})
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "loop-header")) or
            al_truthy(xa_air_sroa_tt_ops_use_p(nth(1, w), rn)) or
            al_truthy(xa_air_sroa_tt_unsafe_p([nth(0, w)], cx, nth(3, w), rn, {}))):
            return None
        else:
            return [sym("blk-ref"), nth(0, w), nth(1, w)]

# Terminator arguments `ops` with the first threadable block reference replaced. Returns `(ops . changed)`.
def xa_air_sroa_tt_term_ops(ops, pname, cx, acc):
    if (ops is None):
        return cons(reverse(acc), None)
    else:
        ne = xa_air_sroa_tt_edge(head(ops), pname, cx)
        if (ne is None):
            return xa_air_sroa_tt_term_ops(tail(ops), pname, cx, cons(head(ops), acc))
        else:
            return cons(xa_append_fast(reverse(acc), cons(ne, tail(ops))), True)

# Blocks with the first threadable `jump` / `br` edge (from block `b`) retargeted, or nil when no edge threads.
def xa_air_sroa_tt_scan(blocks, b: int, nb: int, cx):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        term = xa_air_blk_term(blk)
        op = str(xa_air_term_op(term))
        r = (
            xa_air_sroa_tt_term_ops(xa_air_term_args(term), xa_air_blk_name(blk), cx, None)
            if (al_equal(op, "jump") or al_equal(op, "br"))
            else None
        )
        if ((r is None) or (not al_truthy(tail(r)))):
            return xa_air_sroa_tt_scan(blocks, al_wrap((b + 1)), nb, cx)
        else:
            return xa_air_opt_h_merge_blks(
                blocks,
                0,
                nb,
                map_put({}, b, xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    xa_air_blk_insts(blk),
                    xa_air_mk_term(op, head(r), xa_air_term_src(term), xa_air_term_attrs(term)),
                    xa_air_blk_attrs(blk)
                )),
                None
            )

# Threads up to `fuel` edges, one per round over a freshly indexed CFG. Returns the new blocks, or nil if none threads.
def xa_air_sroa_tt_loop(blocks, nb: int, blkidx, cvm, fuel: int, chg):
    if (fuel <= 0):
        if al_truthy(chg):
            return blocks
        else:
            return None
    else:
        cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, {}, {})
        r = xa_air_sroa_tt_scan(blocks, 0, nb, [blocks, blkidx, head(cfg), tail(cfg), cvm])
        if (r is None):
            if al_truthy(chg):
                return blocks
            else:
                return None
        else:
            return xa_air_sroa_tt_loop(r, nb, blkidx, cvm, al_wrap((fuel - 1)), True)

# Constant-tag jump threading of a handler-free function of at most 600 blocks (`fn` itself when nothing threads).
def xa_air_sroa_tt_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if ((nb < 3) or (nb > 600) or al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))):
        return fn
    else:
        r = xa_air_sroa_tt_loop(blocks, nb, xa_air_sroa_blkidx(blocks, 0, nb, {}), xa_air_sroa_cv_scan(blocks, 0, nb, {}), 8, None)
        if (r is None):
            return fn
        else:
            return xa_air_opt_rebuild_fn(fn, r)

# Adds, for each fact-free parameter of `ps` whose argument is a variable, `param -> argument` to `subst` and its index
# to the dropped list of block `bname` in `drop`. Returns `(subst . drop)`.
def xa_air_sroa_f1_params(ps, args, j: int, bname, acc):
    if ((ps is None) or (args is None)):
        return acc
    else:
        p = head(ps)
        a = head(args)
        ok = (
            al_bool(((nth(2, p) if (pairp(tail(p)) and pairp(tail(tail(p)))) else None) is None)) and
            (
                al_bool((not (xa_air_sroa_vname(a) is None))) and
                al_bool((not al_equal(xa_air_sroa_vname(a), xa_air_v_param_name(p))))
            )
        )
        return xa_air_sroa_f1_params(tail(ps), tail(args), al_wrap((j + 1)), bname, (
            cons(
                map_put(head(acc), xa_air_v_param_name(p), a),
                map_put(tail(acc), bname, cons(j, tail(acc).get(bname)))
            )
            if al_truthy(ok)
            else acc
        ))

# Folding plan of blocks `b`.. with exactly one incoming terminator edge (`inc` maps a block to its incoming argument
# lists; entry, handler and instruction-target blocks excluded). Returns `(subst . drop)`.
def xa_air_sroa_f1_plan(blocks, b: int, nb: int, inc, badt, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        nm = xa_air_blk_name(blk)
        es = inc.get(nm)
        return xa_air_sroa_f1_plan(blocks, al_wrap((b + 1)), nb, inc, badt, (
            acc
            if ((xa_air_blk_params(blk) is None) or
                (nm in badt) or
                (not pairp(es)) or
                (not (tail(es) is None)))
            else xa_air_sroa_f1_params(xa_air_blk_params(blk), head(es), 0, nm, acc)
        ))

# Final operand of the substitution chain from `op` (at most `fuel` steps), or nil when the chain does not end within
# them (a cycle).
def xa_air_sroa_f1_final(op, subst, fuel: int):
    nm = xa_air_sroa_vname(op)
    rep = (None if (nm is None) else subst.get(nm))
    if (rep is None):
        return op
    elif (fuel <= 0):
        return None
    else:
        return xa_air_sroa_f1_final(rep, subst, al_wrap((fuel - 1)))

# `subst` with every chain of `keys` resolved to its final operand, or nil when one does not end. Flattening first
# keeps the rewrite independent of `xa-air-sroa-resolve`'s fixed step bound, which a longer chain of folded
# single-predecessor parameters would exceed and leave a dropped parameter in use.
def xa_air_sroa_f1_flatten(keys, subst, out):
    if (keys is None):
        return out
    else:
        fin = xa_air_sroa_f1_final(subst.get(head(keys)), subst, al_len(subst))
        if (fin is None):
            return None
        else:
            return xa_air_sroa_f1_flatten(tail(keys), subst, map_put(out, head(keys), fin))

# Replaces the fact-free parameters of every single-predecessor block by the arguments of its incoming edge (`fn`
# itself when none folds, or when a substitution chain is cyclic: unreachable blocks are pruned first, so none is).
def xa_air_sroa_f1_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    cfg = xa_air_sroa_cfg_loop(blocks, 0, nb, {}, {})
    pl = xa_air_sroa_f1_plan(blocks, 1, nb, head(cfg), tail(cfg), cons({}, {}))
    flat = (
        None
        if al_num_eq(al_len(head(pl)), 0)
        else xa_air_sroa_f1_flatten(map_keys(head(pl)), head(pl), {})
    )
    if (flat is None):
        return fn
    else:
        return xa_air_opt_rebuild_fn(
            fn,
            xa_air_sroa_rw_blocks(
                blocks,
                0,
                nb,
                xa_air_sroa_blkidx(blocks, 0, nb, {}),
                {},
                [{}, flat, {}, tail(pl), {}, None],
                None
            )
        )

# Parameter folding, constant folding and pruning, repeated (at most `fuel` more times) while one of them changes
# the function: a dispatch whose tag a fold made constant then loses its dead arm and its join a predecessor.
def xa_air_sroa_tt_settle(fn, fuel: int):
    f1 = xa_air_sroa_f1_fn(fn)
    cf = xa_air_opt_h_cfold(f1)
    pr = xa_air_opt_prune_unreachable(cf)
    if ((fuel <= 0) or (al_eq(f1, fn) and al_eq(cf, f1) and al_eq(pr, cf))):
        return pr
    else:
        return xa_air_sroa_tt_settle(pr, al_wrap((fuel - 1)))

# Constant-tag threading of `fn` followed by the settle loop, or `fn` itself when nothing threads.
def xa_air_sroa_tt_clean(fn):
    t1 = xa_air_sroa_tt_fn(fn)
    if al_eq(t1, fn):
        return fn
    else:
        return xa_air_sroa_tt_settle(xa_air_opt_prune_unreachable(t1), 4)

# Self-test fixture functions, part 1: an `f64` pair returner, its tailcall forwarder and their callers (unboxed
# `(f64 f64)` lanes), and a raw-f64-struct constructor read field by field (unboxed fields, no allocation left).
def xa_air_ipa_ret_st_src_a():
    lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    return ("  (func rmv_loop ((a f64) (b f64)) -> (val val)\n" + lo + "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" + "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" + "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n" + "      (ret bx by)))\n" + "  (func rmv_fwd ((a f64) (b f64)) -> (val val)\n" + lo + "    (block entry ((a f64) (b f64))\n      (tailcall (sym rmv_loop) a b)))\n" + "  (func use_rmv ((a f64) (b f64)) -> (f64)\n" + lo + "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_fwd) a b) (attr mv-exact t))\n" + "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n" + "  (func rv2_loop ((a f64) (b f64)) -> (val)\n" + lo + "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" + "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (x1 f64) (l.fmul x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" + "    (block dn ()\n      (= (s val) (h.const (sym __struct_v2)))\n      (= (p ptr) (l.alloc (i 32) (i 8312)))\n" + "      (l.store (type val) p (i 8) s)\n      (l.store (type f64) p (i 16) x)\n      (l.store (type f64) p (i 24) y)\n" + "      (= (r val) (l.tag p (i 5)))\n      (ret r)))\n" + "  (func use_rv2 ((a f64) (b f64)) -> (f64)\n" + lo + "    (block entry ((a f64) (b f64))\n      (= (r val) (call (sym rv2_loop) a b))\n" + "      (= (x f64) (l.load (type f64) r (i 11)))\n      (= (y f64) (l.load (type f64) r (i 19)))\n" + "      (= (z f64) (l.fadd x y))\n      (ret z)))\n")

# Self-test fixture functions, part 2: a `Result`-shaped returner (`Ok` tag 7 with a fresh `f64` box, `Err` tag 8 with
# a symbol) read by a caller (a `(val val f64)` clone and a tag dispatch at the call site), the same returner whose
# record escapes (kept), and a join of two such records dispatched on their constant tags (threaded: no box left).
def xa_air_ipa_ret_st_src_b():
    lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    return ("  (func rres_loop ((a f64) (n i64)) -> (val)\n" + lo + "    (block entry ((a f64) (n i64))\n      (jump lp a n))\n" + "    (block lp ((x f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (k1 i64) (l.sub k (i 1)))\n      (= (ng b1) (l.lt k1 (i 0)))\n      (br ng er lp2))\n" + "    (block lp2 ()\n      (jump lp x k1))\n" + "    (block er ()\n      (= (te val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n" + "      (= (e val) (h.vec.new te m))\n      (ret e))\n" + "    (block dn ()\n      (= (to val) (h.const (i 7)))\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n" + "      (= (o val) (h.vec.new to bx))\n      (ret o)))\n" + "  (func use_rres ((a f64)) -> (val)\n" + lo + "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n" + "      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n      (ret pv)))\n" + "  (func use_rres_esc ((a f64)) -> (val)\n" + lo + "    (block entry ((a f64))\n      (= (r val) (call (sym rres_loop) a (i 2)))\n      (ret r)))\n" + "  (func tt_join ((a f64) (f b1)) -> (f64)\n" + lo + "    (block entry ((a f64) (f b1))\n      (br f ok er))\n" + "    (block ok ()\n      (= (t1 val) (h.const (i 7)))\n      (= (bx val) (h.f64.box a) (facts (kind f64)))\n" + "      (= (r1 val) (h.vec.new t1 bx))\n      (jump j r1))\n" + "    (block er ()\n      (= (t2 val) (h.const (i 8)))\n      (= (m val) (h.const (sym oops)))\n" + "      (= (r2 val) (h.vec.new t2 m))\n      (jump j r2))\n" + "    (block j ((r val))\n      (= (i0 val) (h.const (i 0)))\n      (= (tg val) (h.vec.ref r i0))\n      (jump d tg))\n" + "    (block d ((g val))\n      (= (k7 val) (h.const (i 7)))\n      (= (c b1) (h.eq g k7))\n      (br c hit miss))\n" + "    (block hit ()\n      (= (i1 val) (h.const (i 1)))\n      (= (pv val) (h.vec.ref r i1))\n" + "      (= (u f64) (h.f64.unbox pv))\n      (ret u))\n" + "    (block miss ()\n      (= (w f64) (l.fadd a a))\n      (ret w))))\n")

# Self-test fixture functions, part 3: a loop whose back edge passes the constant its header dispatches on (never
# threaded past the header), a dispatch whose target block carries a `len-of` fact on a join parameter (never
# threaded), and an `f64` pair returner declared without the trap effect (its clone unboxes, so it gains it).
def xa_air_ipa_ret_st_src_c():
    lo = "    (attrs (effects read write alloc move hp trap div) loop-opt)\n"
    return ("  (func tt_work ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div))\n" + "    (block entry ((x val))\n      (ret x)))\n" + "  (func tt_hdr ((k val) (tag val)) -> (val)\n" + lo + "    (block entry ((k val) (tag val))\n      (jump hd k tag))\n" + "    (block hd ((a val) (tv val))\n      (attrs loop-header)\n      (= (g val) (h.const (sym go)))\n" + "      (= (c b1) (h.eq tv g))\n      (br c th el))\n" + "    (block th ()\n      (= (z val) (h.const (i 0)))\n      (= (r val) (call (sym tt_work) z))\n" + "      (= (n val) (h.const (i 999)))\n      (= (d b1) (h.eq r n))\n      (br d dn bk))\n" + "    (block dn ()\n      (ret r))\n" + "    (block bk ()\n      (= (o val) (h.const (i 1)))\n      (= (g2 val) (h.const (sym go)))\n      (jump hd o g2))\n" + "    (block el ()\n      (= (q val) (h.const (i 0)))\n      (ret q)))\n" + "  (func tt_lenf ((x val) (c b1)) -> (val)\n" + lo + "    (block entry ((x val) (c b1))\n      (br c pa pb))\n" + "    (block pa ()\n      (= (k7 val) (h.const (i 7)))\n      (jump jn k7 x))\n" + "    (block pb ()\n      (= (k8 val) (h.const (i 8)))\n      (jump jn k8 x))\n" + "    (block jn ((tv val) (v val))\n      (= (s7 val) (h.const (i 7)))\n      (= (e b1) (h.eq tv s7))\n" + "      (br e (tg x) (ot x)))\n" + "    (block tg ((w val ((len-of v))))\n      (ret w))\n" + "    (block ot ((u val))\n      (ret u)))\n" + "  (func rmv_nt ((a f64) (b f64)) -> (val val)\n    (attrs (effects read write alloc move hp div) loop-opt)\n" + "    (block entry ((a f64) (b f64))\n      (jump lp a b (i 2)))\n" + "    (block lp ((x f64) (y f64) (k i64))\n      (attrs loop-header)\n      (= (z b1) (l.eq k (i 0)))\n      (br z dn bd))\n" + "    (block bd ()\n      (= (x1 f64) (l.fadd x y))\n      (= (k1 i64) (l.sub k (i 1)))\n      (jump lp x1 y k1))\n" + "    (block dn ()\n      (= (bx val) (h.f64.box x) (facts (kind f64)))\n      (= (by val) (h.f64.box y) (facts (kind f64)))\n" + "      (ret bx by)))\n" + "  (func use_rmv_nt ((a f64) (b f64)) -> (f64)\n" + lo + "    (block entry ((a f64) (b f64))\n      (= ((p val) (q val)) (call (sym rmv_nt) a b) (attr mv-exact t))\n" + "      (= (u f64) (h.f64.unbox p))\n      (= (w f64) (h.f64.unbox q))\n      (= (s f64) (l.fadd u w))\n      (ret s)))\n")

# Blocks `c<k>`..`c<n>` of the chain fixture, each passing its parameter to the next and the last returning it.
def xa_air_ipa_ret_st_chain_blks(k: int, n: int, acc):
    if (k > n):
        return acc
    else:
        ks = str(k)
        hdr = ("    (block c" + (ks + (" ((p" + (ks + " val))\n"))))
        term = (
            ("      (ret p" + (ks + ")))\n"))
            if al_num_eq(k, n)
            else ("      (jump c" + (str(al_wrap((k + 1))) + (" p" + (ks + "))\n"))))
        )
        return xa_air_ipa_ret_st_chain_blks(al_wrap((k + 1)), n, (acc + (hdr + term)))

# Self-test fixture: `f1_chain`, a chain of `n` single-predecessor blocks each forwarding one parameter, longer than
# the step bound of `xa-air-sroa-resolve`, so folding them must flatten the substitution first.
def xa_air_ipa_ret_st_chain_src(n: int):
    return ("  (func f1_chain ((x val)) -> (val)\n    (attrs (effects read write alloc move hp trap div) loop-opt)\n" + ("    (block entry ((x val))\n      (jump c1 x))\n" + xa_air_ipa_ret_st_chain_blks(1, n, "")))

# First block-reference target of the terminator of block `bname` in `fn`, or nil.
def xa_air_ipa_ret_st_target(fn, bname):
    blocks = xa_air_fn_blocks(fn)
    bi = (xa_air_sroa_blkidx(blocks, 0, al_len(blocks), {})).get(bname)
    ops = (None if (bi is None) else xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, bi))))
    ref = xa_air_ipa_ret_st_first_ref(ops)
    if (ref is None):
        return None
    else:
        return nth(1, ref)

# First block reference among the terminator operands `ops`, or nil.
def xa_air_ipa_ret_st_first_ref(ops):
    if (ops is None):
        return None
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")):
        return head(ops)
    else:
        return xa_air_ipa_ret_st_first_ref(tail(ops))

# Operand returned by the last block of `fn`.
def xa_air_ipa_ret_st_last_ret(fn):
    blocks = xa_air_fn_blocks(fn)
    return head(xa_air_term_args(xa_air_blk_term(al_vec_ref(blocks, al_wrap((al_len(blocks) - 1))))))

# Second half of the return-slot self-test: a 75-block parameter chain folds to the entry parameter and verifies,
# threading never passes a loop header or a `len-of` parameter fact naming a skipped value, and a clone that unboxes
# declares the trap effect. Returns the failing check names consed onto `acc`.
def xa_air_ipa_ret_selftest_b(acc):
    pr = xa_air_parse_str(("(air-module st_ipa_ret_b\n" + (xa_air_ipa_ret_st_src_c() + (xa_air_ipa_ret_st_chain_src(75) + ")\n"))))
    if al_truthy(xa_air_err_p(pr)):
        return cons(("ipa-ret-b-parse: " + str(tail(pr))), acc)
    else:
        m0 = tail(pr)
        ch = xa_air_sroa_f1_fn(xa_air_opt_licm_st_find_fn(m0, "f1_chain"))
        hd = xa_air_sroa_tt_clean(xa_air_opt_licm_st_find_fn(m0, "tt_hdr"))
        lf = xa_air_sroa_tt_clean(xa_air_opt_licm_st_find_fn(m0, "tt_lenf"))
        f1 = xa_air_ipa_ret_sroa(xa_air_mod_funcs(m0), {})
        nt = xa_air_ipa_ret_st_clone(f1, "rmv_nt")
        v0 = xa_air_verify_mod(m0)
        v1 = xa_air_verify_mod(xa_air_ipa_ret_st_mod(m0, [xa_air_opt_licm_st_find_fn(m0, "tt_work"), ch, hd, lf]))
        v2 = xa_air_verify_mod(xa_air_ipa_ret_st_mod(m0, f1))
        return xa_append_fast(
            xa_air_opt_licm_st_fails(
                [
                    xa_air_opt_licm_st_check(al_bool((not (head(v0) is None))), "ipa-ret-b-fixture-verify"),
                    xa_air_opt_licm_st_check(
                        al_equal(xa_air_ipa_ret_st_last_ret(ch), [sym("var"), "x"]),
                        "ipa-ret-f1-chain75-flattened"
                    ),
                    xa_air_opt_licm_st_check(al_bool((not (head(v1) is None))), "ipa-ret-f1-thread-verify"),
                    xa_air_opt_licm_st_check(
                        al_equal(xa_air_ipa_ret_st_target(hd, "bk"), "hd"),
                        "ipa-ret-thread-keeps-loop-header"
                    ),
                    xa_air_opt_licm_st_check(
                        al_equal(xa_air_ipa_ret_st_target(lf, "pa"), "jn"),
                        "ipa-ret-thread-param-fact-use"
                    ),
                    xa_air_opt_licm_st_check(
                        (
                            al_bool((not (nt is None))) and
                            al_bool((not al_num_eq((xa_air_fn_effects(nt) & xa_air_eff_bit("trap")), 0)))
                        ),
                        "ipa-ret-clone-trap-effect"
                    ),
                    xa_air_opt_licm_st_check(al_bool((not (head(v2) is None))), "ipa-ret-b-out-verify")
                ],
                None
            ),
            acc
        )

# Module `m0` with its functions replaced by `fs`.
def xa_air_ipa_ret_st_mod(m0, fs):
    return xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), fs, xa_air_mod_attrs(m0))

# First Pass B clone in `fns` whose `ipa-owner` is `owner`, or nil.
def xa_air_ipa_ret_st_clone(fns, owner):
    if (fns is None):
        return None
    elif al_equal(xa_air_v_get_attr(xa_air_fn_attrs(head(fns)), "ipa-owner"), cons(True, owner)):
        return head(fns)
    else:
        return xa_air_ipa_ret_st_clone(tail(fns), owner)

# Return types of the first function of `fns` whose `ipa-owner` attribute is `owner` (a Pass B clone), or nil.
def xa_air_ipa_ret_st_rets(fns, owner):
    if (fns is None):
        return None
    elif al_equal(xa_air_v_get_attr(xa_air_fn_attrs(head(fns)), "ipa-owner"), cons(True, owner)):
        return xa_air_fn_rets(head(fns))
    else:
        return xa_air_ipa_ret_st_rets(tail(fns), owner)

# Runs the return-slot self-test: Pass B over the fixtures (clone lane types, rewritten and kept call sites), SROA
# after it (no allocation left in the readers), the threading pipeline on the merged dispatch, and the AIR verifier on
# every result. Returns nil on success or a list of failing check names.
def xa_air_ipa_ret_selftest():
    pr = xa_air_parse_str(("(air-module st_ipa_ret\n" + (xa_air_ipa_ret_st_src_a() + xa_air_ipa_ret_st_src_b())))
    if al_truthy(xa_air_err_p(pr)):
        return [("ipa-ret-parse: " + str(tail(pr)))]
    else:
        m0 = tail(pr)
        f1 = xa_air_ipa_ret_sroa(xa_air_mod_funcs(m0), {})
        f2 = xa_air_sroa_st_map(f1, None)
        mb = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f1, xa_air_mod_attrs(m0))
        m = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), f2, xa_air_mod_attrs(m0))
        tj = xa_air_opt_h_fn_dk(xa_air_opt_licm_st_find_fn(m0, "tt_join"), {})
        mt = xa_air_mk_mod(xa_air_mod_name(m0), xa_air_mod_data(m0), [tj], xa_air_mod_attrs(m0))
        v0 = xa_air_verify_mod(m0)
        v1 = xa_air_verify_mod(m)
        v2 = xa_air_verify_mod(mt)
        return xa_air_opt_licm_st_fails(
            [
                xa_air_opt_licm_st_check(al_bool((not (head(v0) is None))), "ipa-ret-fixture-verify"),
                xa_air_opt_licm_st_check(al_bool((not (head(v1) is None))), "ipa-ret-out-verify"),
                xa_air_opt_licm_st_check(
                    al_equal(xa_air_ipa_ret_st_rets(f1, "rmv_loop"), ["f64", "f64"]),
                    "ipa-ret-mv-f64-lanes"
                ),
                xa_air_opt_licm_st_check(
                    al_equal(xa_air_ipa_ret_st_rets(f1, "rmv_fwd"), ["f64", "f64"]),
                    "ipa-ret-mv-forwarder"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "use_rmv", "call"), 1)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(m, "use_rmv", "h.f64.box"), 0))
                    ),
                    "ipa-ret-mv-caller-unboxed"
                ),
                xa_air_opt_licm_st_check(
                    al_equal(xa_air_ipa_ret_st_rets(f1, "rv2_loop"), ["f64", "f64"]),
                    "ipa-ret-raw-f64-lanes"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "use_rv2", "l.alloc"), 0)),
                    "ipa-ret-raw-f64-zero-alloc"
                ),
                xa_air_opt_licm_st_check(
                    al_equal(xa_air_ipa_ret_st_rets(f1, "rres_loop"), ["val", "val", "f64"]),
                    "ipa-ret-mix-lanes"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(mb, "use_rres", "h.vec.new"), 2)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(mb, "use_rres", "h.eq"), 1))
                    ),
                    "ipa-ret-mix-tag-dispatch"
                ),
                xa_air_opt_licm_st_check(
                    al_bool(al_num_eq(xa_air_sroa_st_n(m, "use_rres", "h.vec.new"), 0)),
                    "ipa-ret-mix-record-gone"
                ),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(mb, "use_rres_esc", "h.vec.new"), 0)) and
                        al_eq(xa_air_opt_licm_st_find_fn(mb, "use_rres_esc"), xa_air_opt_licm_st_find_fn(m0, "use_rres_esc"))
                    ),
                    "ipa-ret-mix-escape-not-rewritten"
                ),
                xa_air_opt_licm_st_check(al_bool((not (head(v2) is None))), "ipa-ret-thread-verify"),
                xa_air_opt_licm_st_check(
                    (
                        al_bool(al_num_eq(xa_air_sroa_st_n(mt, "tt_join", "h.f64.box"), 0)) and
                        al_bool(al_num_eq(xa_air_sroa_st_n(mt, "tt_join", "h.vec.new"), 0))
                    ),
                    "ipa-ret-thread-box-gone"
                )
            ],
            xa_air_opt_ll_sb_selftest(xa_air_ipa_ret_selftest_b(None))
        )

# AIR-L fixture for Pass E forwarding-block dominance preservation (r13 defined in `fwd` and read in `hot`).
# local
def xa_air_opt_sb_st_fwd_src():
    return ("(air-module st_sb_fwd\n" + "  (func f_sb ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) -> (val)\n" + "    (attrs (effects read trap noreturn) loop-opt)\n" + "    (block entry ((s val ((kind string))) (i val (fix)) (n val (fix)) (f b1)) (br f chk pre2))\n" + "    (block chk () (= (ib i64) (l.val.bits i)) (= (ix i64) (l.sar ib (i 3))) (= (sl i64) (l.load (type i64) s (i 6))) (= (ok b1) (l.ult ix sl)) (br ok pre1 pre2))\n" + "    (block pre1 () (= (b8 i8) (l.loadx (type i8) s ix (i 1) (i 14))) (= (bz i64) (l.zext (type i64) b8)) (jump (fwd i)))\n" + "    (block pre2 () (jump (fwd n)))\n" + "    (block fwd ((r13 val)) (jump (join r13)))\n" + "    (block join ((p0 val)) (= (pb i64) (l.val.bits p0)) (= (nb i64) (l.val.bits n)) (= (rc b1) (l.lt pb nb)) (br rc bchk (done p0)))\n" + "    (block bchk () (= (px i64) (l.sar pb (i 3))) (= (sl2 i64) (l.load (type i64) s (i 6))) (= (u2 b1) (l.ult px sl2)) (br u2 bload oob))\n" + "    (block bload () (= (l8 i8) (l.loadx (type i8) s px (i 1) (i 14))) (= (lz i64) (l.zext (type i64) l8)) (= (ls i64) (l.shl lz (i 3))) (= (eq b1) (l.eq ls (i 472))) (br eq (done p0) hot))\n" + "    (block hot () (ret r13))\n" + "    (block oob () (attrs cold) (trap (sym bounds)))\n" + "    (block done ((rv val)) (ret rv))))\n")

# AIR-H fixture for Pass C relational `len-of` collision and cycle `div` effect-mask guards.
# local
def xa_air_opt_ll_st_guard_src():
    return ("(air-module st_ll_guard\n" + "  (func leaf_len ((x val ((kind vec))) (n i64)) -> (val)\n" + "    (attrs (effects read div) loop-opt)\n" + "    (block h ((x val ((kind vec))) (n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n" + "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h x n1)))\n" + "    (block done () (= (r val) (h.const (i 0)) (facts (len-of x))) (ret r)))\n" + "  (func c_lenof ((x val ((kind vec))) (y val ((kind vec)))) -> (val)\n" + "    (attrs (effects read trap div) loop-opt)\n" + "    (block b0 ((x val ((kind vec))) (y val ((kind vec)))) (= (res val) (call (sym leaf_len) y (i 5)) (facts (len-of x))) (ret res)))\n" + "  (func leaf_tot ((n i64)) -> (val)\n" + "    (attrs (effects read) total loop-opt)\n" + "    (block h ((n i64)) (attrs loop-header) (= (c b1) (l.le n (i 0))) (br c done step))\n" + "    (block step () (= (n1 i64) (l.sub n (i 1))) (jump (h n1)))\n" + "    (block done () (= (r val) (h.const (i 0))) (ret r)))\n" + "  (func c_nodiv () -> (val)\n" + "    (attrs (effects read trap) loop-opt)\n" + "    (block b0 () (= (res val) (call (sym leaf_tot) (i 3))) (ret res))))\n")

# Self-test pinning Pass C (`len-of` collision, `div` effect mask) and Pass E (`peel-fwd` dominance).
# local
def xa_air_opt_ll_sb_selftest(acc):
    ps = xa_air_parse_str(xa_air_opt_sb_st_fwd_src())
    ms = (tail(ps) if al_truthy(head(ps)) else None)
    fs1 = (xa_air_opt_l_str_bypass_fn(head(xa_air_mod_funcs(ms))) if al_truthy(ms) else None)
    ms1 = (
        xa_air_mk_mod(xa_air_mod_name(ms), xa_air_mod_data(ms), [fs1], xa_air_mod_attrs(ms))
        if al_truthy(fs1)
        else None
    )
    pl = xa_air_parse_str(xa_air_opt_ll_st_guard_src())
    ml = (tail(pl) if al_truthy(head(pl)) else None)
    fl1 = (xa_air_opt_h_inline_leaf_loops_fns(xa_air_mod_funcs(ml), {}) if al_truthy(ml) else None)
    ml1 = (
        xa_air_mk_mod(xa_air_mod_name(ml), xa_air_mod_data(ml), fl1, xa_air_mod_attrs(ml))
        if al_truthy(fl1)
        else None
    )
    fc1 = (xa_air_opt_licm_st_find_fn(ml1, "c_lenof") if al_truthy(ml1) else None)
    fc2 = (xa_air_opt_licm_st_find_fn(ml1, "c_nodiv") if al_truthy(ml1) else None)
    return xa_air_opt_licm_st_fails(
        [
            xa_air_opt_licm_st_check(
                (al_bool((not (ms1 is None))) and al_bool((not (head(xa_air_verify_mod(ms1)) is None)))),
                "sb-peel-fwd-dom"
            ),
            xa_air_opt_licm_st_check(
                (al_bool((not (ml1 is None))) and al_bool((not (head(xa_air_verify_mod(ml1)) is None)))),
                "ll-guard-verify"
            ),
            xa_air_opt_licm_st_check(
                (al_bool((not (fc1 is None))) and al_bool(al_num_eq(al_len(xa_air_fn_blocks(fc1)), 1))),
                "ll-lenof-reject"
            ),
            xa_air_opt_licm_st_check(
                (al_bool((not (fc2 is None))) and al_bool((not al_num_eq((xa_air_fn_effects(fc2) & 64), 0)))),
                "ll-div-eff-prop"
            )
        ],
        acc
    )

# True when block parameters `ps` carry no ownership/allocation-site or relational (`len-of`) fact.
def xa_air_opt_ll_params_ok_p(ps):
    if (ps is None):
        return True
    else:
        fs = xa_air_v_param_facts(head(ps))
        if (al_truthy(xa_air_v_has_fact_p(fs, "unique")) or
            al_truthy(xa_air_v_has_fact_p(fs, "young")) or
            al_truthy(xa_air_v_has_fact_p(fs, "consuming")) or
            al_truthy(xa_air_v_has_fact_p(fs, "noescape")) or
            al_truthy(xa_air_v_has_fact_p(fs, "len-of"))):
            return None
        else:
            return xa_air_opt_ll_params_ok_p(tail(ps))

# local
def xa_air_opt_ll_pure_rt_p(rtn):
    return (
        al_equal(rtn, "rt_b_i64_vec_ref") or
        (
            al_equal(rtn, "rt_b_i32_vec_ref") or
            (
                al_equal(rtn, "rt_b_i64_vec_set") or
                (
                    al_equal(rtn, "rt_b_i32_vec_set") or
                    (
                        al_equal(rtn, "rt_fbip_i64_vec_set") or
                        (
                            al_equal(rtn, "rt_fbip_i32_vec_set") or
                            (al_equal(rtn, "rt_b_i64_vec_len") or al_equal(rtn, "rt_b_i32_vec_len"))
                        )
                    )
                )
            )
        )
    )

# True when instruction `ins` is pure read-only leaf AIR-H (under `-O2` without `keep-frames`, single-caller leaf
# loops also admit integer typed-vector ref/set/len primitive ops without `unique`/`consuming`/`ret-guard`/`caps`).
# local
def xa_air_opt_ll_inst_ok_p(ins, valtbl, data_kinds, cname, vec_ok):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    info = xa_air_op_info(op)
    as_ = xa_air_inst_args(ins)
    at = xa_air_inst_attrs(ins)
    s_f64_ok = (
        (
            (
                (
                    xa_air_opt_ll_pure_rt_p(str(xa_air_v_op_arg1(head(as_))))
                    if al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))
                    else None
                )
                if pairp(as_)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        )
        if al_truthy(vec_ok)
        else None
    )
    return (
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
                                                xa_air_opt_h_inline_data_ok_p(as_, data_kinds)
                                                if (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), valtbl)))
                                                else None
                                            )
                                            if (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique")))
                                            else None
                                        )
                                        if (xa_air_v_get_attr(at, "cap") is None)
                                        else None
                                    )
                                    if (not al_truthy(xa_air_v_has_attr_p(at, "safepoint")))
                                    else None
                                )
                                if (not al_truthy(xa_air_v_has_attr_p(at, "caps")))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(at, "noinline")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(at, "handler")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "ret-guard")))
                    else None
                )
                if (not al_truthy(xa_air_v_is_consuming_p(ins)))
                else None
            )
            if al_truthy(s_f64_ok)
            else (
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
                                                                        xa_air_opt_h_inline_inst_ok_p(ins, valtbl, data_kinds, True, cname)
                                                                        if al_num_eq((nth(5, info) & 193), 0)
                                                                        else None
                                                                    )
                                                                    if al_num_eq((nth(4, info) & 158), 0)
                                                                    else None
                                                                )
                                                                if (not al_equal(op, "l.alloca"))
                                                                else None
                                                            )
                                                            if (not al_equal(op, "l.tc.store"))
                                                            else None
                                                        )
                                                        if (not al_equal(op, "l.store.wb"))
                                                        else None
                                                    )
                                                    if (not al_equal(op, "l.storex"))
                                                    else None
                                                )
                                                if (not al_equal(op, "l.store"))
                                                else None
                                            )
                                            if (not al_equal(op, "l.alloc"))
                                            else None
                                        )
                                        if (not al_equal(op, "h.pvec.new"))
                                        else None
                                    )
                                    if (not al_equal(op, "h.vec.make"))
                                    else None
                                )
                                if (not al_equal(op, "h.clo.new"))
                                else None
                            )
                            if (not al_equal(op, "h.f64.box"))
                            else None
                        )
                        if (not al_equal(op, "h.vec.new"))
                        else None
                    )
                    if (not al_equal(op, "h.cons"))
                    else None
                )
                if (not al_truthy(xa_air_v_any_call_op_p(op)))
                else None
            )
        )
        if (not (info is None))
        else None
    )

# Validates every instruction in `insts[i..n)` as pure read-only leaf AIR-H.
def xa_air_opt_ll_insts_ok_p(insts: list[Any], i: int, n: int, valtbl, data_kinds, cname, single_p):
    if (i >= n):
        return True
    elif (not al_truthy(xa_air_opt_ll_inst_ok_p(al_vec_ref(insts, i), valtbl, data_kinds, cname, single_p))):
        return None
    else:
        return xa_air_opt_ll_insts_ok_p(insts, al_wrap((i + 1)), n, valtbl, data_kinds, cname, single_p)

# Validates every block `b..nb-1` of a candidate leaf-loop callee; returns total instruction count or -1 on reject.
# local
def xa_air_opt_ll_blks_ok(blocks: list[Any], b: int, nb: int, valtbl, blkidx, data_kinds, cname, single_p, ni: int, nret: int, max_i: int):
    if (b >= nb):
        if (nret >= 1):
            return ni
        else:
            return -1
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        k = al_len(insts)
        ni1 = al_wrap((ni + k))
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else xa_air_opt_licm_opstr(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        tm_ok = (
            (
                (
                    (
                        (
                            True
                            if al_equal(top, "jump")
                            else (
                                True
                                if al_equal(top, "br")
                                else (
                                    True
                                    if al_equal(top, "switch")
                                    else al_or(
                                        xa_air_opt_nonuser_trap_p(top, tas),
                                        lambda: (
                                            (xa_air_opt_licm_var_p(head(tas)) if al_num_eq(xa_list_len(tas), 1) else None)
                                            if al_equal(top, "ret")
                                            else None
                                        )
                                    )
                                )
                            )
                        )
                        if (xa_air_term_attrs(tm) is None)
                        else None
                    )
                    if al_truthy(xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx))
                    else None
                )
                if al_truthy(xa_air_opt_h_inline_data_ok_p(tas, data_kinds))
                else None
            )
            if (not (tm is None))
            else None
        )
        if ((ni1 <= max_i) and
            al_truthy(tm_ok) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
            al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl)) and
            al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk))) and
            al_truthy(xa_air_opt_ll_insts_ok_p(insts, 0, k, valtbl, data_kinds, cname, single_p))):
            return xa_air_opt_ll_blks_ok(blocks, al_wrap((b + 1)), nb, valtbl, blkidx, data_kinds, cname, single_p, ni1, (al_wrap((nret + 1)) if al_equal(top, "ret") else nret), max_i)
        else:
            return -1

# Counts direct `call`/`call.u`/`tailcall`/`tailcall.u` references to each function across the module.
# local
def xa_air_opt_ll_cnt_insts(insts: list[Any], i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        return xa_air_opt_ll_cnt_insts(insts, al_wrap((i + 1)), n, (
            (
                lambda nm:
                    (lambda old: map_put(acc, nm, (1 if (old is None) else al_wrap((old + 1)))))(acc.get(nm))
            )(str(xa_air_v_op_arg1(head(as_))))
            if ((al_equal(op, "call") or al_equal(op, "call.u")) and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")))
            else acc
        ))

# Counts direct calls across blocks `b..nb-1` of one function.
# local
def xa_air_opt_ll_cnt_blks(blocks: list[Any], b: int, nb: int, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blocks, b)
        a1 = xa_air_opt_ll_cnt_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), acc)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else xa_air_opt_licm_opstr(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        a2 = (
            (
                lambda nm:
                    (lambda old: map_put(a1, nm, (1 if (old is None) else al_wrap((old + 1)))))(a1.get(nm))
            )(str(xa_air_v_op_arg1(head(tas))))
            if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                pairp(tas) and
                al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")))
            else a1
        )
        return xa_air_opt_ll_cnt_blks(blocks, al_wrap((b + 1)), nb, a2)

def xa_air_opt_ll_cnt_fns(fns, acc):
    if (fns is None):
        return acc
    else:
        blks = xa_air_fn_blocks(head(fns))
        return xa_air_opt_ll_cnt_fns(tail(fns), xa_air_opt_ll_cnt_blks(blks, 0, al_len(blks), acc))

# local
def xa_air_opt_ll_one_lh_p(blocks: list[Any], b: int, nb: int, cnt: int):
    if (cnt > 1):
        return None
    elif (b >= nb):
        return True
    else:
        return xa_air_opt_ll_one_lh_p(blocks, al_wrap((b + 1)), nb, (
            al_wrap((cnt + 1))
            if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "loop-header"))
            else cnt
        ))

# Collects eligible tiny pure leaf-loop callees (`<= 8` blocks, `<= 16` insts, e.g. `memq`, `list-len-loop`,
# `find-bs-before`, `scan-fixnum`, `all-digits`). Returns map `fname -> (fn . ninsts)`.
# local
def xa_air_opt_ll_build_cands(fns, data_kinds, cnts, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        attrs = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        sites = (lambda c: (0 if (c is None) else c))(cnts.get(nm))
        size_p = al_or(
            xa_air_v_has_attr_p(attrs, "opt-size"),
            lambda: xa_air_v_has_attr_p(attrs, "wasm-compact")
        )
        single_p = (
            al_bool(al_num_eq(sites, 1)) and
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) and
                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export"))))
            )
        )
        vec_ok = (
            (al_bool((data_kinds.get(sym("keep-frames")) is None)) and al_bool((not al_truthy(size_p))))
            if al_truthy(single_p)
            else None
        )
        ok0 = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                al_bool((not al_truthy(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn)))))
                                                if al_truthy(xa_air_opt_ll_one_lh_p(blocks, 0, nb, 0))
                                                else None
                                            )
                                            if al_num_eq(xa_list_len(xa_air_blk_params(blocks[0])), xa_list_len(xa_air_fn_params(fn)))
                                            else None
                                        )
                                        if al_truthy((al_bool(al_num_eq(sites, 1)) if al_truthy(size_p) else al_bool((sites >= 1))))
                                        else None
                                    )
                                    if (nb <= (14 if (al_truthy(single_p) and al_truthy(vec_ok)) else 8))
                                    else None
                                )
                                if (nb >= 2)
                                else None
                            )
                            if al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)
                            else None
                        )
                        if al_equal(xa_air_fn_caps(fn), 0)
                        else None
                    )
                    if (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)))
                    else None
                )
                if (not al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body")))
                else None
            )
            if al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt"))
            else None
        )
        ni = (
            xa_air_opt_ll_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), map_put(data_kinds, sym("trap-ok"), True), nm, vec_ok, 0, 0, ((32 if al_truthy(vec_ok) else 24) if al_truthy(single_p) else 16))
            if al_truthy(ok0)
            else -1
        )
        return xa_air_opt_ll_build_cands(tail(fns), data_kinds, cnts, (map_put(acc, nm, cons(fn, ni)) if (ni >= 0) else acc))

# Returns proven facts of call-site argument `opnd` in `caller`: `valtbl` facts plus `h.const` / `imm-i` fixnum fact.
# local
def xa_air_opt_ll_arg_facts(opnd, valtbl, blocks):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        if al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(opnd))):
            return ["fix"]
        else:
            return None
    elif al_eq(tg, sym("imm-nil")):
        return [["tag", 7]]
    elif al_eq(tg, sym("var")):
        vn = xa_air_v_op_arg1(opnd)
        ve = xa_air_v_val_entry(vn, valtbl)
        fs = (None if (ve is None) else nth(2, ve))
        b = (-1 if (ve is None) else nth(3, ve))
        idx = (-1 if (ve is None) else nth(4, ve))
        if (numberp(b) and (b >= 0) and numberp(idx) and (idx >= 0)):
            ins = al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), idx)
            op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
            as_ = xa_air_inst_args(ins)
            pf = ((
                lambda rn:
                    ("fix" if (al_equal(rn, "rt_b_bytes_find_byte") or
                        al_equal(rn, "rt_b_bytes_skip_ws") or
                        al_equal(rn, "rt_b_bytes_scan_atom") or
                        al_equal(rn, "rt_b_bytes_find_json_special")) else (["kind", "f64-vec"] if (al_equal(rn, "rt_fbip_f64_vec_set") or al_equal(rn, "rt_b_f64_vec_set")) else (["kind", "f32-vec"] if (al_equal(rn, "rt_fbip_f32_vec_set") or al_equal(rn, "rt_b_f32_vec_set")) else (["kind", "i64-vec"] if (al_equal(rn, "rt_fbip_i64_vec_set") or al_equal(rn, "rt_b_i64_vec_set")) else (["kind", "i32-vec"] if (al_equal(rn, "rt_fbip_i32_vec_set") or al_equal(rn, "rt_b_i32_vec_set")) else (["kind", "u8-vec"] if (al_equal(rn, "rt_fbip_u8_vec_set") or al_equal(rn, "rt_b_u8_vec_set")) else xa_air_opt_h_def_proven_fact(op, as_)))))))
            )(str(xa_air_v_op_arg1(head(as_)))) if (al_equal(op, "call.rt") and pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym"))) else (["range", xa_air_v_op_arg1(head(as_)), xa_air_v_op_arg1(head(as_))] if (al_equal(op, "h.const") and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
                al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(head(as_))))) else ((lambda kv: ["range", kv, kv])(al_div(xa_air_v_op_arg1(head(as_)), 8)) if (al_equal(op, "l.fix.word") and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(as_)))) and
                al_num_eq((xa_air_v_op_arg1(head(as_)) & 7), 0) and
                al_truthy(xa_air_l_fixnum_fits(al_div(xa_air_v_op_arg1(head(as_)), 8)))) else (["range", -2147483648, 2147483647] if (al_equal(op, "l.fix.word") and
                pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                al_truthy(xa_air_opt_r16_fixword_i32_p(xa_air_v_op_arg1(head(as_)), valtbl, blocks))) else ("fix" if al_truthy(xa_air_opt_r16_fixword_tag0_p(ins)) else xa_air_opt_h_def_proven_fact(op, as_))))))
            fs1 = (fs if (pf is None) else xa_air_opt_facts_add(fs, pf))
            if (pairp(pf) and al_equal(head(pf), "range")):
                return xa_air_opt_facts_add(fs1, "fix")
            else:
                return fs1
        else:
            return fs
    else:
        return None

def xa_air_opt_ll_facts_cover_p(need, have):
    if (need is None):
        return True
    elif al_truthy(xa_air_opt_licm_facts_sub_p([head(need)], have)):
        return xa_air_opt_ll_facts_cover_p(tail(need), have)
    elif (pairp(head(need)) and
        al_equal(str(head(head(need))), "range") and
        al_num_eq(xa_list_len(head(need)), 3)):
        hr = xa_air_opt_bw_range_fact(have)
        if ((not (hr is None)) and (nth(1, head(need)) <= head(hr)) and (tail(hr) <= nth(2, head(need)))):
            return xa_air_opt_ll_facts_cover_p(tail(need), have)
        else:
            return None
    else:
        return None

def xa_air_opt_ll_args_ok_p(cargs, cparams, valtbl, blocks):
    if ((cargs is None) and (cparams is None)):
        return True
    elif ((cargs is None) or (cparams is None)):
        return None
    else:
        a = head(cargs)
        p = head(cparams)
        aty = xa_air_v_op_type(a, valtbl)
        pfs = xa_air_v_param_facts(p)
        if ((not (aty is None)) and
            al_truthy(xa_air_type_eq_p(aty, xa_air_v_param_type(p))) and
            ((pfs is None) or
                al_truthy(xa_air_opt_ll_facts_cover_p(pfs, xa_air_opt_ll_arg_facts(a, valtbl, blocks))))):
            return xa_air_opt_ll_args_ok_p(tail(cargs), tail(cparams), valtbl, blocks)
        else:
            return None

# local
def xa_air_opt_ll_rets_cover_p(cblocks: list[Any], b: int, nb: int, cvaltbl, need_facts):
    if ((need_facts is None) or (b >= nb)):
        return True
    else:
        tm = xa_air_blk_term(al_vec_ref(cblocks, b))
        if ((not (tm is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "ret")):
            if al_truthy(xa_air_opt_ll_facts_cover_p(need_facts, xa_air_opt_ll_arg_facts(head(xa_air_term_args(tm)), cvaltbl, cblocks))):
                return xa_air_opt_ll_rets_cover_p(cblocks, al_wrap((b + 1)), nb, cvaltbl, need_facts)
            else:
                return None
        else:
            return xa_air_opt_ll_rets_cover_p(cblocks, al_wrap((b + 1)), nb, cvaltbl, need_facts)

# Picks a fresh `ll<k>#` prefix unused by any block name in `blkidx` or SSA name in `valtbl`.
# local
def xa_air_opt_ll_find_free(k: int, used_m):
    pfx = ("ll" + str(k) + "#")
    if (pfx in used_m):
        return xa_air_opt_ll_find_free(al_wrap((k + 1)), used_m)
    else:
        return pfx

def xa_air_opt_ll_pick_pfx(k: int, blkidx, valtbl):
    return xa_air_opt_ll_find_free(k, xa_air_r5_ll_used_pfx(valtbl, xa_air_r5_ll_used_pfx(blkidx, {})))

# Builds `(vren . bren)` renaming maps for cloning every block, block param, and instruction dst of `cblocks`.
def xa_air_opt_ll_ren_maps(cblocks: list[Any], b: int, nb: int, pfx, vren, bren):
    if (b >= nb):
        return cons(vren, bren)
    else:
        blk = al_vec_ref(cblocks, b)
        v1 = xa_air_opt_ll_ren_ps(xa_air_blk_params(blk), pfx, vren)
        v2 = xa_air_opt_ll_ren_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), pfx, v1)
        return xa_air_opt_ll_ren_maps(cblocks, al_wrap((b + 1)), nb, pfx, v2, map_put(bren, xa_air_blk_name(blk), (pfx + xa_air_blk_name(blk))))

# local
def xa_air_opt_ll_ren_ps(ps, pfx, vren):
    if (ps is None):
        return vren
    else:
        nm = head(head(ps))
        return xa_air_opt_ll_ren_ps(tail(ps), pfx, map_put(vren, nm, [sym("var"), (pfx + nm)]))

# local
def xa_air_opt_ll_ren_is(insts: list[Any], i: int, n: int, pfx, vren):
    if (i >= n):
        return vren
    else:
        return xa_air_opt_ll_ren_is(insts, al_wrap((i + 1)), n, pfx, xa_air_opt_ll_ren_ps(xa_air_inst_dsts(al_vec_ref(insts, i)), pfx, vren))

# Materializes any non-var `val` argument in `cargs` as an `h.const` temp; returns `(arg-ops . const-insts)`.
def xa_air_opt_ll_prep_args(cargs, cparams, pfx, j: int, src, ops_acc, ins_acc):
    if (cargs is None):
        return cons(reverse(ops_acc), reverse(ins_acc))
    else:
        a = head(cargs)
        pty = str(xa_air_v_param_type(head(cparams)))
        if ((not al_truthy(xa_air_opt_licm_var_p(a))) and al_equal(pty, "val")):
            tn = (pfx + "a" + str(j))
            pf = xa_air_opt_h_def_proven_fact("h.const", [a])
            ci = xa_air_mk_inst([[tn, "val"]], "h.const", [a], (None if (pf is None) else [pf]), src, None)
            return xa_air_opt_ll_prep_args(tail(cargs), tail(cparams), pfx, al_wrap((j + 1)), src, cons([sym("var"), tn], ops_acc), cons(ci, ins_acc))
        else:
            return xa_air_opt_ll_prep_args(tail(cargs), tail(cparams), pfx, al_wrap((j + 1)), src, cons(a, ops_acc), ins_acc)

# Clones callee blocks `b..nb-1`, rewriting `ret r0` to `jump (post-name r0)` when `post-name` is non-empty.
# local
def xa_air_opt_ll_clone_blks(cblocks: list[Any], b: int, nb: int, vren, bren, post_name, call_src, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(cblocks, b)
        tm = xa_air_blk_term(blk)
        top = xa_air_opt_licm_opstr(xa_air_term_op(tm))
        tsrc = (lambda s: (call_src if (s is None) else s))(xa_air_term_src(tm))
        ntm = (
            (
                lambda rv:
                    xa_air_mk_term("jump", [[sym("blk-ref"), post_name, [rv]]], tsrc, None)
            )(xa_air_opt_bw_ren_op(head(xa_air_term_args(tm)), vren, bren))
            if (al_equal(top, "ret") and (al_len(post_name) > 0))
            else xa_air_opt_bw_ren_term(tm, vren, bren, "", None)
        )
        nblk = xa_air_mk_blk(
            -1,
            bren.get(xa_air_blk_name(blk)),
            xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, None),
            xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), 0, vren, bren, None),
            ntm,
            xa_air_blk_attrs(blk)
        )
        return xa_air_opt_ll_clone_blks(cblocks, al_wrap((b + 1)), nb, vren, bren, post_name, call_src, cons(nblk, acc))

# Copies instructions `insts[i..end)` into a fresh vector.
# local
def xa_air_opt_ll_vec_slice(insts: list[Any], i: int, end: int, acc):
    if (i >= end):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_opt_ll_vec_slice(insts, al_wrap((i + 1)), end, cons(al_vec_ref(insts, i), acc))

# Updates `fn`'s effect mask to cover inlined cyclic callee `cfn` (including cycle `div` bit 64 unless `fn` is `total`).
def xa_air_opt_ll_merge_eff(fn, cfn):
    fe = (lambda e: (e if numberp(e) else 0))(xa_air_fn_effects(fn))
    ce = (lambda e: (e if numberp(e) else 0))(xa_air_fn_effects(cfn))
    dv = (0 if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "total")) else 64)
    ne = (fe | (ce | dv))
    if al_num_eq(ne, fe):
        return fn
    else:
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            ne,
            xa_air_fn_caps(fn),
            xa_air_fn_blocks(fn),
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            xa_air_fn_attrs(fn)
        )

# Enforce effect-mask subsumption when inlining a callee with write/alloc/move/hp bits (bits 2|4|8|16 = 30):
# every effect bit of `cfn` must already be present in the caller's effect mask `ceff` (which also runs `ll-merge-eff`).
# local
def xa_air_opt_ll_eff_ok_p(cfn, ceff: int):
    e = (lambda v: (v if numberp(v) else 0))(xa_air_fn_effects(cfn))
    return (al_bool(al_num_eq((e & 30), 0)) or al_bool(al_num_eq((e & ceff), e)))

# Finds the first eligible leaf-loop call or tailcall in block `b`'s instructions/terminator.
# Returns `('call b idx callee-fn ninsts)` or `('tc b -1 callee-fn ninsts)` or nil.
# local
def xa_air_opt_ll_find_in_blk(b: int, caller_nm, caller_rets, ceff: int, blocks: list[Any], valtbl, cands, budget: int, nb: int, max_nb: int):
    blk = al_vec_ref(blocks, b)
    insts = xa_air_blk_insts(blk)
    hit = xa_air_opt_ll_find_inst(insts, 0, al_len(insts), b, caller_nm, ceff, blocks, valtbl, cands, budget, nb, max_nb)
    if (not (hit is None)):
        return hit
    else:
        tm = xa_air_blk_term(blk)
        if ((tm is None) or (not (xa_air_term_attrs(tm) is None))):
            return None
        else:
            top = xa_air_opt_licm_opstr(xa_air_term_op(tm))
            tas = xa_air_term_args(tm)
            if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                pairp(tas) and
                al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))):
                cnm = str(xa_air_v_op_arg1(head(tas)))
                cent = (None if al_equal(cnm, caller_nm) else cands.get(cnm))
                if ((not (cent is None)) and
                    (tail(cent) <= budget) and
                    al_truthy(xa_air_opt_ll_eff_ok_p(head(cent), ceff)) and
                    (al_wrap((nb + al_len(xa_air_fn_blocks(head(cent))))) <= max_nb) and
                    al_equal(caller_rets, xa_air_fn_rets(head(cent))) and
                    al_truthy(xa_air_opt_ll_args_ok_p(tail(tas), xa_air_fn_params(head(cent)), valtbl, blocks))):
                    return [sym("tc"), b, -1, head(cent), tail(cent)]
                else:
                    return None
            else:
                return None

# Scans `insts[i..n)` of block `b` for an eligible leaf-loop `call`/`call.u`.
# local
def xa_air_opt_ll_find_inst(insts: list[Any], i: int, n: int, b: int, caller_nm, ceff: int, blocks: list[Any], valtbl, cands, budget: int, nb: int, max_nb: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if ((al_equal(op, "call") or al_equal(op, "call.u")) and
            pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            (xa_air_v_get_attr(xa_air_inst_attrs(ins), "abi") is None) and
            al_truthy(xa_air_ipa_call_ok_p(ins, valtbl))):
            cnm = str(xa_air_v_op_arg1(head(as_)))
            cent = (None if al_equal(cnm, caller_nm) else cands.get(cnm))
            cfn = (None if (cent is None) else head(cent))
            cblks = (None if (cfn is None) else xa_air_fn_blocks(cfn))
            if ((not (cfn is None)) and
                (tail(cent) <= budget) and
                al_truthy(xa_air_opt_ll_eff_ok_p(cfn, ceff)) and
                (al_wrap((nb + al_wrap((al_len(cblks) + 1)))) <= max_nb) and
                al_truthy(xa_air_opt_h_inline_dsts_match_p(ds, xa_air_fn_rets(cfn))) and
                al_truthy(xa_air_opt_ll_params_ok_p([[xa_air_v_dst_name(head(ds)), xa_air_v_dst_type(head(ds)), xa_air_inst_facts(ins)]])) and
                al_truthy(xa_air_opt_ll_args_ok_p(tail(as_), xa_air_fn_params(cfn), valtbl, blocks)) and
                al_truthy(xa_air_r19ll_rets_cover_p(cfn, cblks, tail(as_), valtbl, blocks, xa_air_inst_facts(ins)))):
                return [sym("call"), b, i, cfn, tail(cent)]
            else:
                return xa_air_opt_ll_find_inst(insts, al_wrap((i + 1)), n, b, caller_nm, ceff, blocks, valtbl, cands, budget, nb, max_nb)
        else:
            return xa_air_opt_ll_find_inst(insts, al_wrap((i + 1)), n, b, caller_nm, ceff, blocks, valtbl, cands, budget, nb, max_nb)

# Finds the first eligible leaf-loop call site across blocks `b..nb-1` with explicit max-nb cap.
def xa_air_opt_ll_find_site_ex(b: int, nb: int, caller_nm, caller_rets, ceff: int, blocks: list[Any], valtbl, cands, budget: int, max_nb: int, hot_only_p):
    if (b >= nb):
        return None
    else:
        hit = (
            None
            if (al_truthy(hot_only_p) and
                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold")))
            else xa_air_opt_ll_find_in_blk(b, caller_nm, caller_rets, ceff, blocks, valtbl, cands, budget, nb, max_nb)
        )
        if (not (hit is None)):
            return hit
        else:
            return xa_air_opt_ll_find_site_ex(al_wrap((b + 1)), nb, caller_nm, caller_rets, ceff, blocks, valtbl, cands, budget, max_nb, hot_only_p)

# Inserts `extra` blocks right after block `b` (replacing `blocks[b]` with `new-b`), preserving hot block layout.
def xa_air_opt_ll_splice_blks(blocks: list[Any], i: int, nb: int, b: int, new_b, extra, acc):
    if (i >= nb):
        return xa_air_list_to_vec(reverse(acc))
    elif al_num_eq(i, b):
        return xa_air_opt_ll_splice_blks(blocks, al_wrap((i + 1)), nb, b, new_b, extra, xa_air_opt_bw_rev_onto(extra, cons(new_b, acc)))
    else:
        return xa_air_opt_ll_splice_blks(blocks, al_wrap((i + 1)), nb, b, new_b, extra, cons(al_vec_ref(blocks, i), acc))

# Applies one leaf-loop inline site `hit` to `fn` and returns the rebuilt function.
def xa_air_opt_ll_apply_pub(fn, hit):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    valtbl = xa_air_fn_valtbl(fn)
    kind = nth(0, hit)
    b = nth(1, hit)
    k = nth(2, hit)
    cfn = nth(3, hit)
    cblocks = xa_air_fn_blocks(cfn)
    cnb = al_len(cblocks)
    blk = al_vec_ref(blocks, b)
    insts = xa_air_blk_insts(blk)
    pfx = xa_air_opt_ll_pick_pfx(0, blkidx, valtbl)
    rm = xa_air_opt_ll_ren_maps(cblocks, 0, cnb, pfx, {}, {})
    vren = head(rm)
    bren = tail(rm)
    centry = bren.get(xa_air_blk_name(cblocks[0]))
    if al_eq(kind, sym("tc")):
        tm = xa_air_blk_term(blk)
        tsrc = xa_air_term_src(tm)
        pa = xa_air_opt_ll_prep_args(tail(xa_air_term_args(tm)), xa_air_fn_params(cfn), pfx, 0, tsrc, None, None)
        ninsts = (
            insts
            if (tail(pa) is None)
            else xa_air_opt_licm_vec_append(insts, 0, al_len(insts), tail(pa), None)
        )
        ntm = xa_air_mk_term("jump", [[sym("blk-ref"), centry, head(pa)]], tsrc, None)
        nblk = xa_air_mk_blk(-1, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, ntm, xa_air_blk_attrs(blk))
        cblks = xa_air_opt_ll_clone_blks(cblocks, 0, cnb, vren, bren, "", tsrc, None)
        return xa_air_opt_ll_merge_eff(xa_air_opt_rebuild_fn(fn, xa_air_opt_ll_splice_blks(blocks, 0, nb, b, nblk, cblks, None)), cfn)
    else:
        ins = al_vec_ref(insts, k)
        csrc = xa_air_inst_src(ins)
        d0 = head(xa_air_inst_dsts(ins))
        dfacts = xa_air_inst_facts(ins)
        pdef = (
            [xa_air_v_dst_name(d0), xa_air_v_dst_type(d0)]
            if (dfacts is None)
            else [xa_air_v_dst_name(d0), xa_air_v_dst_type(d0), dfacts]
        )
        pa = xa_air_opt_ll_prep_args(tail(xa_air_inst_args(ins)), xa_air_fn_params(cfn), pfx, 0, csrc, None, None)
        pre0 = xa_air_opt_ll_vec_slice(insts, 0, k, None)
        prei = (
            pre0
            if (tail(pa) is None)
            else xa_air_opt_licm_vec_append(pre0, 0, al_len(pre0), tail(pa), None)
        )
        post_nm = (pfx + "post")
        pre_blk = xa_air_mk_blk(
            -1,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            prei,
            xa_air_mk_term("jump", [[sym("blk-ref"), centry, head(pa)]], csrc, None),
            xa_air_blk_attrs(blk)
        )
        post_blk = xa_air_mk_blk(
            -1,
            post_nm,
            [pdef],
            xa_air_opt_ll_vec_slice(insts, al_wrap((k + 1)), al_len(insts), None),
            xa_air_blk_term(blk),
            None
        )
        cblks = xa_air_opt_ll_clone_blks(cblocks, 0, cnb, vren, bren, post_nm, csrc, None)
        return xa_air_opt_ll_merge_eff(xa_air_opt_rebuild_fn(
            fn,
            xa_air_opt_ll_splice_blks(blocks, 0, nb, b, pre_blk, xa_append_fast(cblks, [post_blk]), None)
        ), cfn)

def xa_air_opt_ll_fn_loop(fn, cands, rem: int, budget: int):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    ceff = (lambda v: (v if numberp(v) else 0))(xa_air_fn_effects(fn))
    if ((rem <= 0) or (budget <= 0) or (nb > 190)):
        return fn
    else:
        hit = xa_air_opt_ll_find_site_ex(0, nb, xa_air_fn_name(fn), xa_air_fn_rets(fn), ceff, blocks, xa_air_fn_valtbl(fn), cands, budget, 220, None)
        if (hit is None):
            return fn
        else:
            return xa_air_opt_ll_fn_loop(xa_air_opt_ll_apply_pub(fn, hit), cands, al_wrap((rem - 1)), al_wrap((budget - nth(4, hit))))

def xa_air_opt_ll_map_fns(fns, cands, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        attrs = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        nfn = (
            xa_air_opt_ll_fn_loop(fn, cands, 8, 140)
            if (al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt")) and
                (not al_truthy(xa_air_ipa_top_init_p(fn))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "pure"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "noalloc"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "total"))) and
                (not al_truthy(xa_air_opt_has_handler_p(blocks, 0, al_len(blocks)))))
            else fn
        )
        return xa_air_opt_ll_map_fns(tail(fns), cands, cons(nfn, acc))

# Count direct calls across live functions (including any closure/fn-ref `imm-sym` referenced function!).
# local
def xa_air_opt_ll_cnt_live_fns(fns, ref_m, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        at = xa_air_fn_attrs(fn)
        live = (
            True
            if (nm in ref_m)
            else al_or(
                xa_air_v_has_attr_p(at, "entry"),
                lambda: al_or(
                    xa_air_v_has_attr_p(at, "ffi-export"),
                    lambda: (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "mod-local")))) and
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "closed-world"))))
                    )
                )
            )
        )
        return xa_air_opt_ll_cnt_live_fns(tail(fns), ref_m, (
            (lambda blks: xa_air_opt_ll_cnt_blks(blks, 0, al_len(blks), acc))(xa_air_fn_blocks(fn))
            if al_truthy(live)
            else acc
        ))

# local
def xa_air_opt_ll_round(fns, data_kinds):
    ref_m = xa_air_r7m_ref_fns(fns, {})
    cnts = xa_air_opt_ll_cnt_live_fns(fns, ref_m, {})
    cands = xa_air_opt_ll_build_cands(fns, data_kinds, cnts, {})
    if al_num_eq(al_len(cands), 0):
        return fns
    else:
        return xa_air_opt_ll_map_fns(fns, cands, None)

def xa_air_opt_h_inline_leaf_loops_fns(fns, data_kinds):
    f1 = xa_air_opt_ll_round(fns, data_kinds)
    f2 = (fns if al_eq(f1, fns) else xa_air_opt_ll_round(f1, data_kinds))
    return xa_air_opt_h_fuse_mutual_tc_fns(f2, data_kinds)

# Recognizes a plain scalar instruction whose only destination is the requested SSA name.
# local
def xa_air_opt_l_guard_def_p(ins, name, op, ty):
    ds = xa_air_inst_dsts(ins)
    return (
        pairp(ds) and
        (
            al_bool((tail(ds) is None)) and
            (
                al_equal(xa_air_v_dst_name(head(ds)), name) and
                (
                    al_equal(xa_air_v_dst_type(head(ds)), ty) and
                    (
                        al_equal(xa_air_inst_op(ins), op) and
                        (al_bool((xa_air_inst_facts(ins) is None)) and al_bool((xa_air_inst_attrs(ins) is None)))
                    )
                )
            )
        )
    )

# Hoist `word & 7 == 1` past `word == 7`, moving the original nil comparison only when its old terminator is the sole user.
# local
def xa_air_opt_l_pair_first_rewrite(b, p, pi, pn, pa, n, s, si, st, blocks, blkidx, valtbl, nil_test):
    sn = al_len(si)
    ma = al_at(si, al_wrap((sn - 2)))
    te = al_at(si, al_wrap((sn - 1)))
    sa = xa_air_term_args(st)
    m = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(ma))
    c = xa_air_opt_l_kgf_var_imm(xa_air_inst_args(te))
    err = nth(2, sa)
    err_id = blkidx.get(xa_air_v_op_arg1(err))
    if (pairp(m) and
        al_equal(tail(m), 7) and
        pairp(c) and
        al_equal(tail(c), 1) and
        al_truthy((
            al_equal(head(m), head(n))
            if al_num_eq(sn, 2)
            else (
                lambda v, pv:
                    (
                        (
                            al_equal(xa_air_inst_args(v), xa_air_inst_args(pv))
                            if al_truthy(xa_air_opt_l_guard_def_p(pv, head(n), "l.val.bits", "i64"))
                            else None
                        )
                        if al_truthy(xa_air_opt_l_guard_def_p(v, head(m), "l.val.bits", "i64"))
                        else None
                    )
            )(al_at(si, 0), al_at(pi, al_wrap((pn - 2))))
        )) and
        al_equal(xa_air_v_val_type(head(n), valtbl), "i64") and
        al_truthy(xa_air_opt_l_guard_def_p(ma, head(c), "l.and", "i64")) and
        al_eq(xa_air_v_op_tag(head(sa)), sym("var")) and
        al_truthy(xa_air_opt_l_guard_def_p(te, xa_air_v_op_arg1(head(sa)), "l.eq", "b1")) and
        (not (err_id is None)) and
        (err_id > 0) and
        (not al_num_eq(err_id, b)) and
        (not al_equal(xa_air_v_op_arg1(nth(1, sa)), xa_air_v_op_arg1(err))) and
        al_truthy((
            lambda eb:
                (
                    al_bool(al_num_eq(al_len(xa_air_blk_insts(eb)), 0)) and
                    (
                        al_equal(xa_air_term_op(xa_air_blk_term(eb)), "trap") and
                        al_equal(xa_air_term_args(xa_air_blk_term(eb)), [[sym("imm-sym"), "pair"]])
                    )
                )
        )(al_at(blocks, err_id))) and
        al_truthy((
            lambda name:
                al_equal((xa_air_opt_l_fd_count_want(blocks, 0, al_len(blocks), map_put({}, name, True), {})).get(name), 1)
        )(xa_air_v_op_arg1(head(pa))))):
        src = xa_air_term_src(st)
        si1 = [nil_test]
        pi1 = xa_air_list_to_vec(reverse(xa_air_opt_vec_to_rev_list(si, 0, sn, xa_air_opt_vec_to_rev_list(pi, 0, al_wrap((pn - 1)), None))))
        pt1 = xa_air_mk_term("br", [head(sa), nth(1, sa), nth(2, pa)], src, None)
        st1 = xa_air_mk_term("br", [head(pa), nth(1, pa), err], src, None)
        p1 = xa_air_mk_blk(b, xa_air_blk_name(p), xa_air_blk_params(p), pi1, pt1, xa_air_blk_attrs(p))
        s1 = xa_air_mk_blk(xa_air_blk_id(s), xa_air_blk_name(s), None, si1, st1, ["cold"])
        return [p1, xa_air_blk_id(s), s1]
    else:
        return None

# Checks whether loop-header block `b` matches a nil-first list loop and returns `(p1 sid s1)` or nil.
# local
def xa_air_opt_l_pair_first_blk(b, blocks, blkidx, in_cnt, valtbl):
    p = al_at(blocks, b)
    pi = xa_air_blk_insts(p)
    pn = al_len(pi)
    pt = xa_air_blk_term(p)
    if ((pn >= 2) and
        al_equal(xa_air_term_op(pt), "br") and
        (xa_air_term_attrs(pt) is None) and
        al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(p), "loop-header"))):
        pa = xa_air_term_args(pt)
        nil_test = al_at(pi, al_wrap((pn - 1)))
        n = (
            xa_air_opt_l_kgf_var_imm(xa_air_inst_args(nil_test))
            if (al_eq(xa_air_v_op_tag(head(pa)), sym("var")) and
                al_truthy(xa_air_opt_l_guard_def_p(nil_test, xa_air_v_op_arg1(head(pa)), "l.eq", "b1")))
            else None
        )
        second = nth(2, pa)
        sid = (
            blkidx.get(xa_air_v_op_arg1(second))
            if (pairp(n) and
                al_equal(tail(n), 7) and
                (xa_air_v_op_arg2(second) is None) and
                (not al_equal(xa_air_v_op_arg1(nth(1, pa)), xa_air_v_op_arg1(second))))
            else None
        )
        if ((not (sid is None)) and (sid > 0) and (not al_num_eq(sid, b)) and al_equal(in_cnt.get(sid), 1)):
            s = al_at(blocks, sid)
            si = xa_air_blk_insts(s)
            st = xa_air_blk_term(s)
            if ((al_num_eq(al_len(si), 2) or al_num_eq(al_len(si), 3)) and
                (xa_air_blk_params(s) is None) and
                (xa_air_blk_attrs(s) is None) and
                al_equal(xa_air_term_op(st), "br") and
                (xa_air_term_attrs(st) is None)):
                return xa_air_opt_l_pair_first_rewrite(b, p, pi, pn, pa, n, s, si, st, blocks, blkidx, valtbl, nil_test)
            else:
                return None
        else:
            return None
    else:
        return None

# Loops over all blocks `b..nb-1` collecting disjoint pair-first loop-header rewrites into `acc`.
# local
def xa_air_opt_l_pair_first_loop(b, nb, blocks, blkidx, in_cnt, valtbl, acc):
    if (b >= nb):
        if al_num_eq(al_len(acc), 0):
            return None
        else:
            return acc
    else:
        r = (None if (b in acc) else xa_air_opt_l_pair_first_blk(b, blocks, blkidx, in_cnt, valtbl))
        return xa_air_opt_l_pair_first_loop(al_wrap((b + 1)), nb, blocks, blkidx, in_cnt, valtbl, (
            map_put(map_put(acc, b, nth(0, r)), nth(1, r), nth(2, r))
            if ((not (r is None)) and (not (nth(1, r) in acc)))
            else acc
        ))

# Public entry flipping every eligible nil-first list loop header in `blocks` to pair-first.
def xa_air_opt_l_pair_first(blocks, blkidx, in_cnt, valtbl):
    return xa_air_opt_l_pair_first_loop(0, al_len(blocks), blocks, blkidx, in_cnt, valtbl, {})

# Builds `var-name -> (blk-id . inst)` for every single-result instruction across blocks `b..nb-1`.
# local
def xa_air_opt_sb_defs_is(insts: list[Any], i: int, n: int, b: int, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        return xa_air_opt_sb_defs_is(insts, al_wrap((i + 1)), n, b, (
            map_put(acc, xa_air_v_dst_name(head(ds)), cons(b, ins))
            if (pairp(ds) and (tail(ds) is None))
            else acc
        ))

# Walks blocks `b..nb-1` collecting single-result instruction definitions.
# local
def xa_air_opt_sb_defs_bs(blocks: list[Any], b: int, nb: int, acc):
    if (b >= nb):
        return acc
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_air_opt_sb_defs_bs(blocks, al_wrap((b + 1)), nb, xa_air_opt_sb_defs_is(insts, 0, al_len(insts), b, acc))

# True when `ln` is `(l.load (type i64) (var s-nm) (i 6))`.
# local
def xa_air_opt_sb_str_len_p(ln, s_nm, def_m):
    e = def_m.get(ln)
    if (e is None):
        return None
    else:
        ins = tail(e)
        as_ = xa_air_inst_args(ins)
        return (
            (
                (
                    (
                        (
                            (
                                (al_equal(nth(1, nth(1, as_)), s_nm) and al_equal(xa_air_opt_loop_imm(nth(2, as_)), 6))
                                if al_truthy(xa_air_opt_licm_var_p(nth(1, as_)))
                                else None
                            )
                            if al_equal(str(nth(1, nth(0, as_))), "i64")
                            else None
                        )
                        if al_eq(head(nth(0, as_)), sym("imm-type"))
                        else None
                    )
                    if pairp(nth(0, as_))
                    else None
                )
                if al_num_eq(xa_list_len(as_), 3)
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.load")
            else None
        )

# True when `cn` is `(l.ult (var idx-nm) (var len-nm))` against `s-nm`'s length.
# local
def xa_air_opt_sb_ult_len_p(cn, idx_nm, s_nm, def_m):
    e = def_m.get(cn)
    if (e is None):
        return None
    else:
        ins = tail(e)
        as_ = xa_air_inst_args(ins)
        return (
            (
                (
                    (
                        (
                            xa_air_opt_sb_str_len_p(nth(1, nth(1, as_)), s_nm, def_m)
                            if al_truthy(xa_air_opt_licm_var_p(nth(1, as_)))
                            else None
                        )
                        if al_equal(nth(1, nth(0, as_)), idx_nm)
                        else None
                    )
                    if al_truthy(xa_air_opt_licm_var_p(nth(0, as_)))
                    else None
                )
                if al_num_eq(xa_list_len(as_), 2)
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.ult")
            else None
        )

# True when `cn` is `(l.eq (l.and (var bits-nm) (i 7)) (i 0))`.
# local
def xa_air_opt_sb_fix_chk_p(cn, bits_nm, def_m):
    e = def_m.get(cn)
    if (e is None):
        return None
    else:
        ins = tail(e)
        as_ = xa_air_inst_args(ins)
        return (
            (
                (
                    (
                        (
                            lambda me:
                                (
                                    (
                                        (
                                            lambda mas:
                                                (
                                                    (
                                                        (al_equal(nth(1, nth(0, mas)), bits_nm) and al_equal(xa_air_opt_loop_imm(nth(1, mas)), 7))
                                                        if al_truthy(xa_air_opt_licm_var_p(nth(0, mas)))
                                                        else None
                                                    )
                                                    if al_num_eq(xa_list_len(mas), 2)
                                                    else None
                                                )
                                        )(xa_air_inst_args(tail(me)))
                                        if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(me))), "l.and")
                                        else None
                                    )
                                    if (not (me is None))
                                    else None
                                )
                        )(def_m.get(nth(1, nth(0, as_))))
                        if al_equal(xa_air_opt_loop_imm(nth(1, as_)), 0)
                        else None
                    )
                    if al_truthy(xa_air_opt_licm_var_p(nth(0, as_)))
                    else None
                )
                if al_num_eq(xa_list_len(as_), 2)
                else None
            )
            if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.eq")
            else None
        )

# True when `b` is strictly dominated by the true arm of a `br` satisfying `kind` (`'ult` or `'fix`).
# local
def xa_air_opt_sb_dom_true_p(b: int, blocks: list[Any], blkidx, preds_m, idom, def_m, kind, a, b_arg, steps: int):
    p = idom.get(b)
    if ((p is None) or al_num_eq(p, b) or (steps <= 0)):
        return None
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, p))
        hit = (
            (
                (
                    (
                        lambda tas:
                            (
                                lambda c:
                                    (
                                        lambda tr:
                                            (
                                                lambda fr:
                                                    (
                                                        (
                                                            (
                                                                (
                                                                    (
                                                                        (
                                                                            xa_air_opt_sb_ult_len_p(nth(1, c), a, b_arg, def_m)
                                                                            if al_eq(kind, sym("ult"))
                                                                            else xa_air_opt_sb_fix_chk_p(nth(1, c), a, def_m)
                                                                        )
                                                                        if (not al_equal(blkidx.get(nth(1, fr)), b))
                                                                        else None
                                                                    )
                                                                    if al_equal(blkidx.get(nth(1, tr)), b)
                                                                    else None
                                                                )
                                                                if al_truthy(xa_air_opt_loop_ref_p(fr))
                                                                else None
                                                            )
                                                            if al_truthy(xa_air_opt_loop_ref_p(tr))
                                                            else None
                                                        )
                                                        if al_truthy(xa_air_opt_licm_var_p(c))
                                                        else None
                                                    )
                                            )(nth(2, tas))
                                    )(nth(1, tas))
                            )(nth(0, tas))
                    )(xa_air_term_args(tm))
                    if al_equal(preds_m.get(b), [p])
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")
                else None
            )
            if (not (tm is None))
            else None
        )
        if al_truthy(hit):
            return True
        else:
            return xa_air_opt_sb_dom_true_p(p, blocks, blkidx, preds_m, idom, def_m, kind, a, b_arg, al_wrap((steps - 1)))

# True when `vn` is proven a fixnum at block `b`.
# local
def xa_air_opt_sb_proven_fix_p(vn, bits_nm, b: int, blocks: list[Any], blkidx, preds_m, idom, def_m, valtbl):
    return al_or(
        xa_air_v_has_fact_p(xa_air_opt_licm_facts_of(vn, valtbl), "fix"),
        lambda: xa_air_opt_sb_dom_true_p(b, blocks, blkidx, preds_m, idom, def_m, sym("fix"), bits_nm, None, 8)
    )

# Returns `(arg-bits-var)` when `arg-nm` matches untagged `idx-nm` at block `b` (delta 0 or 1..8), else nil.
# local
def xa_air_opt_sb_match_idx(arg_nm, idx_nm, b: int, blocks: list[Any], blkidx, preds_m, idom, def_m, valtbl):
    ie = def_m.get(idx_nm)
    if (ie is None):
        return None
    else:
        iins = tail(ie)
        iop = xa_air_opt_licm_opstr(xa_air_inst_op(iins))
        ias = xa_air_inst_args(iins)
        if (al_equal(iop, "l.sar") and
            al_num_eq(xa_list_len(ias), 2) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, ias))) and
            al_equal(xa_air_opt_loop_imm(nth(1, ias)), 3)):
            bnm = nth(1, nth(0, ias))
            be = def_m.get(bnm)
            if ((not (be is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(be))), "l.val.bits") and
                al_truthy((
                    lambda bas:
                        (
                            (
                                (
                                    xa_air_opt_sb_proven_fix_p(arg_nm, bnm, b, blocks, blkidx, preds_m, idom, def_m, valtbl)
                                    if al_equal(nth(1, head(bas)), arg_nm)
                                    else None
                                )
                                if al_truthy(xa_air_opt_licm_var_p(head(bas)))
                                else None
                            )
                            if al_num_eq(xa_list_len(bas), 1)
                            else None
                        )
                )(xa_air_inst_args(tail(be))))):
                return bnm
            else:
                return None
        elif (al_equal(iop, "l.add") and
            al_num_eq(xa_list_len(ias), 2) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, ias))) and
            al_truthy((
                lambda d:
                    (numberp(d) and (al_bool((d >= 1)) and al_bool((d <= 8))))
            )(xa_air_opt_loop_imm(nth(1, ias))))):
            d = xa_air_opt_loop_imm(nth(1, ias))
            s0e = def_m.get(nth(1, nth(0, ias)))
            ae = def_m.get(arg_nm)
            if ((s0e is None) or
                (ae is None) or
                (not al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(s0e))), "l.sar")) or
                (not al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(ae))), "l.fix.word"))):
                return None
            else:
                s0as = xa_air_inst_args(tail(s0e))
                aas = xa_air_inst_args(tail(ae))
                sumnm = (
                    nth(1, head(aas))
                    if (al_num_eq(xa_list_len(aas), 1) and al_truthy(xa_air_opt_licm_var_p(head(aas))))
                    else None
                )
                sume = (None if (sumnm is None) else def_m.get(sumnm))
                if ((sume is None) or
                    (not al_num_eq(xa_list_len(s0as), 2)) or
                    (not al_equal(xa_air_opt_loop_imm(nth(1, s0as)), 3)) or
                    (not al_truthy(xa_air_opt_licm_var_p(nth(0, s0as)))) or
                    (not al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(sume))), "l.add"))):
                    return None
                else:
                    bnm = nth(1, nth(0, s0as))
                    sumas = xa_air_inst_args(tail(sume))
                    be = def_m.get(bnm)
                    if (al_num_eq(xa_list_len(sumas), 2) and
                        al_truthy(xa_air_opt_licm_var_p(nth(0, sumas))) and
                        al_equal(nth(1, nth(0, sumas)), bnm) and
                        al_equal(xa_air_opt_loop_imm(nth(1, sumas)), al_wrap((d * 8))) and
                        (not (be is None)) and
                        al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(be))), "l.val.bits") and
                        al_truthy((
                            lambda bas:
                                (
                                    (
                                        xa_air_opt_sb_proven_fix_p(nth(1, head(bas)), bnm, b, blocks, blkidx, preds_m, idom, def_m, valtbl)
                                        if al_truthy(xa_air_opt_licm_var_p(head(bas)))
                                        else None
                                    )
                                    if al_num_eq(xa_list_len(bas), 1)
                                    else None
                                )
                        )(xa_air_inst_args(tail(be))))):
                        return sumnm
                    else:
                        return None
        else:
            return None

# Scans block `cur` for `(l.zext i64 (l.loadx i8 s-nm idx 1 14))` matching `arg-nm` at pred `p`; returns `(b-var . bits-var)`.
# local
def xa_air_opt_sb_scan_pre(insts: list[Any], i: int, n: int, s_nm, arg_nm, p: int, blocks: list[Any], blkidx, preds_m, idom, def_m, valtbl):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if (al_equal(op, "l.zext") and
            pairp(ds) and
            (tail(ds) is None) and
            al_num_eq(xa_list_len(as_), 2) and
            pairp(nth(0, as_)) and
            al_equal(str(nth(1, nth(0, as_))), "i64") and
            al_truthy(xa_air_opt_licm_var_p(nth(1, as_)))):
            le = def_m.get(nth(1, nth(1, as_)))
            if ((not (le is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(le))), "l.loadx")):
                las = xa_air_inst_args(tail(le))
                idx_nm = (
                    nth(1, nth(2, las))
                    if (al_num_eq(xa_list_len(las), 5) and
                        pairp(nth(0, las)) and
                        al_equal(str(nth(1, nth(0, las))), "i8") and
                        al_truthy(xa_air_opt_licm_var_p(nth(1, las))) and
                        al_equal(nth(1, nth(1, las)), s_nm) and
                        al_truthy(xa_air_opt_licm_var_p(nth(2, las))) and
                        al_equal(xa_air_opt_loop_imm(nth(3, las)), 1) and
                        al_equal(xa_air_opt_loop_imm(nth(4, las)), 14))
                    else None
                )
                bv = (
                    xa_air_opt_sb_match_idx(arg_nm, idx_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)
                    if ((not (idx_nm is None)) and
                        al_truthy(xa_air_opt_sb_dom_true_p(p, blocks, blkidx, preds_m, idom, def_m, sym("ult"), idx_nm, s_nm, 6)))
                    else None
                )
                if (not (bv is None)):
                    return cons(xa_air_v_dst_name(head(ds)), bv)
                else:
                    return xa_air_opt_sb_scan_pre(insts, al_wrap((i + 1)), n, s_nm, arg_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)
            else:
                return xa_air_opt_sb_scan_pre(insts, al_wrap((i + 1)), n, s_nm, arg_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)
        else:
            return xa_air_opt_sb_scan_pre(insts, al_wrap((i + 1)), n, s_nm, arg_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)

# Walks up `cur`'s dominator chain (<= 6 steps) seeking `(b-var . bits-var)` for `(s-nm, arg-nm)`.
# local
def xa_air_opt_sb_find_pre(cur: int, p: int, s_nm, arg_nm, blocks: list[Any], blkidx, preds_m, idom, def_m, valtbl, steps: int):
    insts = xa_air_blk_insts(al_vec_ref(blocks, cur))
    hit = xa_air_opt_sb_scan_pre(insts, 0, al_len(insts), s_nm, arg_nm, p, blocks, blkidx, preds_m, idom, def_m, valtbl)
    if (not (hit is None)):
        return hit
    else:
        par = idom.get(cur)
        if ((par is None) or al_num_eq(par, cur) or (steps <= 0)):
            return None
        else:
            return xa_air_opt_sb_find_pre(par, p, s_nm, arg_nm, blocks, blkidx, preds_m, idom, def_m, valtbl, al_wrap((steps - 1)))

# Resolves optional 1-param empty forwarding jump `b -> target` (such as `lb_5 ((r13 val)) (jump cdj_5 r13)`),
# only when its parameter has a single use (the forwarding jump itself) so bypassing `b` preserves SSA dominance.
# local
def xa_air_opt_sb_peel_fwd(b: int, blocks: list[Any], blkidx):
    blk = al_vec_ref(blocks, b)
    ps = xa_air_blk_params(blk)
    tm = xa_air_blk_term(blk)
    if ((b > 0) and
        al_num_eq(al_len(xa_air_blk_insts(blk)), 0) and
        (xa_air_blk_attrs(blk) is None) and
        pairp(ps) and
        (tail(ps) is None) and
        (not (tm is None)) and
        al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "jump") and
        al_truthy((
            lambda ref:
                (
                    lambda eas:
                        (
                            lambda pnm:
                                (
                                    (
                                        (
                                            (
                                                al_equal(nth(1, head(eas)), pnm) and
                                                al_equal((xa_air_opt_l_fd_count_want(blocks, 0, al_len(blocks), map_put({}, pnm, True), {})).get(pnm), 1)
                                            )
                                            if al_truthy(xa_air_opt_licm_var_p(head(eas)))
                                            else None
                                        )
                                        if (tail(eas) is None)
                                        else None
                                    )
                                    if pairp(eas)
                                    else None
                                )
                        )(xa_air_v_param_name(head(ps)))
                )((nth(2, ref) if al_truthy(xa_air_opt_loop_ref_p(ref)) else None))
        )(head(xa_air_term_args(tm))))):
        tid = blkidx.get(nth(1, head(xa_air_term_args(tm))))
        if (numberp(tid) and (not al_num_eq(tid, b))):
            return tid
        else:
            return b
    else:
        return b

# Matches `B_load` ending in `(l.loadx i8) -> (l.zext i64) -> [(l.shl 3) -> [l.fix.word]] -> (l.eq _ K|8*K) -> br`.
# Returns `(b-load K t-ref f-ref bval-nm bz-nm bsh-nm)` or nil.
# local
def xa_air_opt_sb_match_load(b_load: int, s_nm, idx_v, tr_args, blocks: list[Any], blkidx):
    lblk = al_vec_ref(blocks, b_load)
    lps = xa_air_blk_params(lblk)
    linsts = xa_air_blk_insts(lblk)
    ni = al_len(linsts)
    tm = xa_air_blk_term(lblk)
    idx_ref = (idx_v if (lps is None) else (xa_air_v_param_name(head(lps)) if (pairp(lps) and
        (tail(lps) is None) and
        al_equal(str(xa_air_v_param_type(head(lps))), "i64") and
        pairp(tr_args) and
        (tail(tr_args) is None) and
        al_truthy(xa_air_opt_licm_var_p(head(tr_args))) and
        al_equal(nth(1, head(tr_args)), idx_v)) else None))
    if ((idx_ref is None) or
        (ni < 3) or
        (ni > 5) or
        (tm is None) or
        (not al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br")) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(lblk), "handler")) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(lblk), "loop-header"))):
        return None
    else:
        i0 = linsts[0]
        i1 = linsts[1]
        i_cmp = al_vec_ref(linsts, al_wrap((ni - 1)))
        d0 = xa_air_inst_dsts(i0)
        a0 = xa_air_inst_args(i0)
        d1 = xa_air_inst_dsts(i1)
        a1 = xa_air_inst_args(i1)
        b8 = (
            xa_air_v_dst_name(head(d0))
            if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.loadx") and
                pairp(d0) and
                (tail(d0) is None) and
                al_num_eq(xa_list_len(a0), 5) and
                pairp(nth(0, a0)) and
                al_equal(str(nth(1, nth(0, a0))), "i8") and
                al_truthy(xa_air_opt_licm_var_p(nth(1, a0))) and
                al_equal(nth(1, nth(1, a0)), s_nm) and
                al_truthy(xa_air_opt_licm_var_p(nth(2, a0))) and
                al_equal(nth(1, nth(2, a0)), idx_ref) and
                al_equal(xa_air_opt_loop_imm(nth(3, a0)), 1) and
                al_equal(xa_air_opt_loop_imm(nth(4, a0)), 14))
            else None
        )
        bz = (
            xa_air_v_dst_name(head(d1))
            if ((not (b8 is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.zext") and
                pairp(d1) and
                (tail(d1) is None) and
                al_num_eq(xa_list_len(a1), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(1, a1))) and
                al_equal(nth(1, nth(1, a1)), b8))
            else None
        )
        bsh = (
            (
                lambda i2:
                    (
                        lambda d2:
                            (
                                lambda a2:
                                    (
                                        xa_air_v_dst_name(head(d2))
                                        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i2)), "l.shl") and
                                            pairp(d2) and
                                            (tail(d2) is None) and
                                            al_num_eq(xa_list_len(a2), 2) and
                                            al_truthy(xa_air_opt_licm_var_p(nth(0, a2))) and
                                            al_equal(nth(1, nth(0, a2)), bz) and
                                            al_equal(xa_air_opt_loop_imm(nth(1, a2)), 3))
                                        else sym("bad")
                                    )
                            )(xa_air_inst_args(i2))
                    )(xa_air_inst_dsts(i2))
            )(linsts[2])
            if ((not (bz is None)) and (ni >= 4))
            else None
        )
        bval = (
            (
                lambda i3:
                    (
                        lambda d3:
                            (
                                lambda a3:
                                    (
                                        xa_air_v_dst_name(head(d3))
                                        if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i3)), "l.fix.word") and
                                            pairp(d3) and
                                            (tail(d3) is None) and
                                            al_num_eq(xa_list_len(a3), 1) and
                                            al_truthy(xa_air_opt_licm_var_p(head(a3))) and
                                            al_equal(nth(1, head(a3)), bsh))
                                        else sym("bad")
                                    )
                            )(xa_air_inst_args(i3))
                    )(xa_air_inst_dsts(i3))
            )(linsts[3])
            if ((not (bsh is None)) and (not al_eq(bsh, sym("bad"))) and al_num_eq(ni, 5))
            else None
        )
        dc = xa_air_inst_dsts(i_cmp)
        ac = xa_air_inst_args(i_cmp)
        tas = xa_air_term_args(tm)
        cvar = (
            nth(1, nth(0, ac))
            if ((not (bz is None)) and
                (not al_eq(bsh, sym("bad"))) and
                (not al_eq(bval, sym("bad"))) and
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i_cmp)), "l.eq") and
                pairp(dc) and
                (tail(dc) is None) and
                al_num_eq(xa_list_len(ac), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, ac))) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, tas))) and
                al_equal(nth(1, nth(0, tas)), xa_air_v_dst_name(head(dc))))
            else None
        )
        kv = (
            lambda imm:
                ((imm >> 3) if ((not (bsh is None)) and
                    al_equal(cvar, bsh) and
                    numberp(imm) and
                    (imm >= 0) and
                    (imm <= 2040) and
                    al_num_eq((imm % 8), 0)) else (imm if (al_equal(cvar, bz) and numberp(imm) and (imm >= 0) and (imm <= 255)) else None))
        )((None if (cvar is None) else xa_air_opt_loop_imm(nth(1, ac))))
        if (numberp(kv) and
            al_truthy(xa_air_opt_loop_ref_p(nth(1, tas))) and
            al_truthy(xa_air_opt_loop_ref_p(nth(2, tas)))):
            return [b_load, kv, nth(1, tas), nth(2, tas), bval, bz, bsh]
        else:
            return None

# Collects all blocks reachable from `wl` without entering `stop-b` into `vis`.
# local
def xa_air_opt_sb_reach(wl, stop_b: int, blocks: list[Any], blkidx, vis):
    if (wl is None):
        return vis
    elif (al_num_eq(head(wl), stop_b) or (head(wl) in vis)):
        return xa_air_opt_sb_reach(tail(wl), stop_b, blocks, blkidx, vis)
    else:
        ss = xa_air_opt_blk_succs(al_vec_ref(blocks, head(wl)), blkidx)
        return xa_air_opt_sb_reach(xa_append_fast(ss, tail(wl)), stop_b, blocks, blkidx, map_put(vis, head(wl), True))

# True when no block in `bids` reads any SSA variable in `def-set`.
# local
def xa_air_opt_sb_clean_reads_p(bids, blocks: list[Any], def_set):
    if (bids is None):
        return True
    else:
        blk = al_vec_ref(blocks, head(bids))
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (al_truthy(xa_air_opt_sb_reads_insts_p(insts, 0, al_len(insts), def_set)) or
            ((not (tm is None)) and al_truthy(xa_air_opt_sb_reads_ops_p(xa_air_term_args(tm), def_set)))):
            return None
        else:
            return xa_air_opt_sb_clean_reads_p(tail(bids), blocks, def_set)

# True when any instruction in `insts[i..n)` reads a variable in `def-set`.
# local
def xa_air_opt_sb_reads_insts_p(insts: list[Any], i: int, n: int, def_set):
    if (i >= n):
        return None
    elif al_truthy(xa_air_opt_sb_reads_ops_p(xa_air_inst_args(al_vec_ref(insts, i)), def_set)):
        return True
    else:
        return xa_air_opt_sb_reads_insts_p(insts, al_wrap((i + 1)), n, def_set)

# True when any operand in `ops` (including `blk-ref` and `sw-arm` args) reads a variable in `def-set`.
# local
def xa_air_opt_sb_reads_ops_p(ops, def_set):
    if (not pairp(ops)):
        return None
    else:
        o = head(ops)
        if (al_truthy(xa_air_opt_licm_var_p(o)) and (nth(1, o) in def_set)):
            return True
        elif al_truthy(xa_air_opt_loop_ref_p(o)):
            return xa_air_opt_sb_reads_ops_p(xa_append_fast(nth(2, o), tail(ops)), def_set)
        elif (pairp(o) and al_eq(head(o), sym("sw-arm"))):
            return xa_air_opt_sb_reads_ops_p(xa_append_fast(tail(tail(o)), tail(ops)), def_set)
        else:
            return xa_air_opt_sb_reads_ops_p(tail(ops), def_set)

# Collects every SSA name defined (params + inst dsts) across block ids `bids` into `acc`.
# local
def xa_air_opt_sb_collect_defs(bids, blocks: list[Any], acc):
    if (bids is None):
        return acc
    else:
        blk = al_vec_ref(blocks, head(bids))
        a1 = xa_air_opt_sb_add_ps(xa_air_blk_params(blk), acc)
        insts = xa_air_blk_insts(blk)
        return xa_air_opt_sb_collect_defs(tail(bids), blocks, xa_air_opt_sb_add_is(insts, 0, al_len(insts), a1))

# Adds param/dst names in `ps` to set `acc`.
# local
def xa_air_opt_sb_add_ps(ps, acc):
    if (ps is None):
        return acc
    else:
        return xa_air_opt_sb_add_ps(tail(ps), map_put(acc, head(head(ps)), True))

# Adds instruction dst names in `insts[i..n)` to set `acc`.
# local
def xa_air_opt_sb_add_is(insts: list[Any], i: int, n: int, acc):
    if (i >= n):
        return acc
    else:
        return xa_air_opt_sb_add_is(insts, al_wrap((i + 1)), n, xa_air_opt_sb_add_ps(xa_air_inst_dsts(al_vec_ref(insts, i)), acc))

# Checks whether `b-chk` is a valid `(sar bits 3) <u len(s)` block feeding `b-load` matching `xa-air-opt-sb-match-load`.
# Returns `(s-nm load-match)` or nil.
# local
def xa_air_opt_sb_match_chk(b_chk: int, bits_v, j: int, blocks: list[Any], blkidx, pred_cnt, idom, def_m, valtbl):
    blk = al_vec_ref(blocks, b_chk)
    insts = xa_air_blk_insts(blk)
    ni = al_len(insts)
    tm = xa_air_blk_term(blk)
    if ((not al_equal(pred_cnt.get(b_chk), 1)) or
        pairp(xa_air_blk_params(blk)) or
        (not (xa_air_blk_attrs(blk) is None)) or
        (ni < 2) or
        (ni > 3) or
        (tm is None) or
        (not al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br"))):
        return None
    else:
        tas = xa_air_term_args(tm)
        c = nth(0, tas)
        tr = nth(1, tas)
        i0 = insts[0]
        d0 = xa_air_inst_dsts(i0)
        a0 = xa_air_inst_args(i0)
        idx_v = (
            xa_air_v_dst_name(head(d0))
            if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.sar") and
                pairp(d0) and
                (tail(d0) is None) and
                al_num_eq(xa_list_len(a0), 2) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, a0))) and
                al_equal(nth(1, nth(0, a0)), bits_v) and
                al_equal(xa_air_opt_loop_imm(nth(1, a0)), 3))
            else None
        )
        iu = al_vec_ref(insts, al_wrap((ni - 1)))
        du = xa_air_inst_dsts(iu)
        au = xa_air_inst_args(iu)
        ok_u = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (xa_air_opt_loop_ref_p(tr) if al_equal(nth(1, c), xa_air_v_dst_name(head(du))) else None)
                                            if al_truthy(xa_air_opt_licm_var_p(c))
                                            else None
                                        )
                                        if al_truthy(xa_air_opt_licm_var_p(nth(1, au)))
                                        else None
                                    )
                                    if al_equal(nth(1, nth(0, au)), idx_v)
                                    else None
                                )
                                if al_truthy(xa_air_opt_licm_var_p(nth(0, au)))
                                else None
                            )
                            if al_num_eq(xa_list_len(au), 2)
                            else None
                        )
                        if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(iu)), "l.ult")
                        else None
                    )
                    if (tail(du) is None)
                    else None
                )
                if pairp(du)
                else None
            )
            if (not (idx_v is None))
            else None
        )
        sle = (def_m.get(nth(1, nth(1, au))) if al_truthy(ok_u) else None)
        s_nm = (
            (
                lambda las:
                    (
                        nth(1, nth(1, las))
                        if (al_num_eq(xa_list_len(las), 3) and
                            pairp(nth(0, las)) and
                            al_equal(str(nth(1, nth(0, las))), "i64") and
                            al_truthy(xa_air_opt_licm_var_p(nth(1, las))) and
                            al_equal(xa_air_opt_loop_imm(nth(2, las)), 6))
                        else None
                    )
            )(xa_air_inst_args(tail(sle)))
            if ((not (sle is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(sle))), "l.load"))
            else None
        )
        se = (None if (s_nm is None) else xa_air_v_val_entry(s_nm, valtbl))
        mid_ok = (
            True
            if al_num_eq(ni, 2)
            else (
                lambda i1:
                    (
                        lambda a1:
                            (
                                (
                                    (
                                        (
                                            (
                                                (al_equal(nth(1, nth(1, a1)), s_nm) and al_equal(xa_air_opt_loop_imm(nth(2, a1)), 6))
                                                if al_truthy(xa_air_opt_licm_var_p(nth(1, a1)))
                                                else None
                                            )
                                            if al_equal(str(nth(1, nth(0, a1))), "i64")
                                            else None
                                        )
                                        if pairp(nth(0, a1))
                                        else None
                                    )
                                    if al_num_eq(xa_list_len(a1), 3)
                                    else None
                                )
                                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i1)), "l.load")
                                else None
                            )
                    )(xa_air_inst_args(i1))
            )(insts[1])
        )
        b_load = (blkidx.get(nth(1, tr)) if al_truthy(ok_u) else None)
        if ((s_nm is None) or
            (se is None) or
            (not al_truthy(mid_ok)) or
            (b_load is None) or
            al_num_eq(b_load, j) or
            al_num_eq(b_load, b_chk) or
            (not al_truthy(xa_air_opt_licm_str_kind_p(nth(2, se)))) or
            (not (numberp(nth(3, se)) and al_truthy(xa_air_v_dom_p(nth(3, se), j, idom))))):
            return None
        else:
            lm = xa_air_opt_sb_match_load(b_load, s_nm, idx_v, nth(2, tr), blocks, blkidx)
            if (lm is None):
                return None
            else:
                return cons(s_nm, lm)

# Extracts `(rng-op lim-val-var rng-true-is-chk)` from a range check `(cmp bits-v (val.bits lim-val))` in `rblk`.
# local
def xa_air_opt_sb_rng_info(rblk, bits_v, b_chk_nm, j: int, idom, def_m, valtbl):
    tm = xa_air_blk_term(rblk)
    tas = (None if (tm is None) else xa_air_term_args(tm))
    ce = (
        def_m.get(nth(1, nth(0, tas)))
        if ((not (tm is None)) and
            al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") and
            al_truthy(xa_air_opt_licm_var_p(nth(0, tas))) and
            al_truthy(xa_air_opt_loop_ref_p(nth(1, tas))) and
            al_truthy(xa_air_opt_loop_ref_p(nth(2, tas))))
        else None
    )
    if (ce is None):
        return None
    else:
        cins = tail(ce)
        cop = xa_air_opt_licm_opstr(xa_air_inst_op(cins))
        cas = xa_air_inst_args(cins)
        tr_is_chk = al_equal(nth(1, nth(1, tas)), b_chk_nm)
        fr_is_chk = al_equal(nth(1, nth(2, tas)), b_chk_nm)
        if ((al_equal(cop, "l.lt") or
                al_equal(cop, "l.ge") or
                al_equal(cop, "l.le") or
                al_equal(cop, "l.gt")) and
            (al_truthy(tr_is_chk) or al_truthy(fr_is_chk)) and
            (not (al_truthy(tr_is_chk) and al_truthy(fr_is_chk))) and
            al_num_eq(xa_list_len(cas), 2) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, cas))) and
            al_equal(nth(1, nth(0, cas)), bits_v) and
            al_truthy(xa_air_opt_licm_var_p(nth(1, cas)))):
            lbe = def_m.get(nth(1, nth(1, cas)))
            lim_v = (
                (
                    lambda las:
                        (
                            nth(1, head(las))
                            if (al_num_eq(xa_list_len(las), 1) and al_truthy(xa_air_opt_licm_var_p(head(las))))
                            else None
                        )
                )(xa_air_inst_args(tail(lbe)))
                if ((not (lbe is None)) and
                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(tail(lbe))), "l.val.bits"))
                else None
            )
            le = (None if (lim_v is None) else xa_air_v_val_entry(lim_v, valtbl))
            if ((not (le is None)) and
                numberp(nth(3, le)) and
                (not al_num_eq(nth(3, le), j)) and
                al_truthy(xa_air_v_dom_p(nth(3, le), j, idom))):
                return [cop, lim_v, tr_is_chk]
            else:
                return None
        else:
            return None

# True when every instruction in `insts[i..n)` is pure and trap-free (so bypassing the block skips no side effect).
# local
def xa_air_opt_sb_pure_insts_p(insts: list[Any], i: int, n: int, valtbl):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ok = (
            True
            if al_equal(op, "l.val.bits")
            else (
                True
                if al_equal(op, "l.and")
                else (
                    True
                    if al_equal(op, "l.eq")
                    else (
                        True
                        if al_equal(op, "l.ne")
                        else (
                            True
                            if al_equal(op, "l.lt")
                            else (
                                True
                                if al_equal(op, "l.le")
                                else (
                                    True
                                    if al_equal(op, "l.gt")
                                    else (
                                        True
                                        if al_equal(op, "l.ge")
                                        else (
                                            xa_air_opt_licm_vec_len_args_p(xa_air_inst_args(ins), valtbl)
                                            if al_equal(op, "l.load")
                                            else None
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
        if al_truthy(ok):
            return xa_air_opt_sb_pure_insts_p(insts, al_wrap((i + 1)), n, valtbl)
        else:
            return None

# True when every variable in `eas` (other than `p0` and `bval`) is defined in a block dominating `b`.
# local
def xa_air_opt_sb_args_dom_p(eas, p0, bval, b: int, valtbl, idom):
    if (eas is None):
        return True
    else:
        a = head(eas)
        if (al_truthy(xa_air_opt_licm_var_p(a)) and
            (not al_equal(nth(1, a), p0)) and
            (not (stringp(bval) and al_equal(nth(1, a), bval)))):
            e = xa_air_v_val_entry(nth(1, a), valtbl)
            if ((not (e is None)) and numberp(nth(3, e)) and al_truthy(xa_air_v_dom_p(nth(3, e), b, idom))):
                return xa_air_opt_sb_args_dom_p(tail(eas), p0, bval, b, valtbl, idom)
            else:
                return None
        else:
            return xa_air_opt_sb_args_dom_p(tail(eas), p0, bval, b, valtbl, idom)

# Checks if join `j` matches a bypassable string-byte dispatch spine; returns a plan vector or nil.
# Plan: #(j p0 s-nm rng-info b-load K hot-is-true hot-ref hot-tgt bval-nm need-p0-param spine-set)
# local
def xa_air_opt_sb_plan_join(j: int, blocks: list[Any], blkidx, pred_cnt, idom, def_m, valtbl):
    jblk = al_vec_ref(blocks, j)
    jps = xa_air_blk_params(jblk)
    jinsts = xa_air_blk_insts(jblk)
    jni = al_len(jinsts)
    jtm = xa_air_blk_term(jblk)
    if ((j <= 0) or
        (not pairp(jps)) or
        (not (tail(jps) is None)) or
        (not al_equal(str(xa_air_v_param_type(head(jps))), "val")) or
        (not al_truthy(xa_air_opt_ll_params_ok_p(jps))) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(jblk), "handler")) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(jblk), "loop-header")) or
        (jni < 2) or
        (jtm is None) or
        (not al_equal(xa_air_opt_licm_opstr(xa_air_term_op(jtm)), "br")) or
        (not al_truthy(xa_air_opt_sb_pure_insts_p(jinsts, 0, jni, valtbl)))):
        return None
    else:
        p0 = xa_air_v_param_name(head(jps))
        i0 = jinsts[0]
        d0 = xa_air_inst_dsts(i0)
        a0 = xa_air_inst_args(i0)
        bits_v = (
            xa_air_v_dst_name(head(d0))
            if (al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(i0)), "l.val.bits") and
                pairp(d0) and
                (tail(d0) is None) and
                al_num_eq(xa_list_len(a0), 1) and
                al_truthy(xa_air_opt_licm_var_p(head(a0))) and
                al_equal(nth(1, head(a0)), p0))
            else None
        )
        jtas = xa_air_term_args(jtm)
        tid = (
            blkidx.get(nth(1, nth(1, jtas)))
            if ((not (bits_v is None)) and
                al_truthy(xa_air_opt_loop_ref_p(nth(1, jtas))) and
                (nth(2, nth(1, jtas)) is None))
            else None
        )
        fid = (
            blkidx.get(nth(1, nth(2, jtas)))
            if ((not (bits_v is None)) and
                al_truthy(xa_air_opt_loop_ref_p(nth(2, jtas))) and
                (nth(2, nth(2, jtas)) is None))
            else None
        )
        if (bits_v is None):
            return None
        else:
            ca_t = (
                xa_air_opt_sb_match_chk(tid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
                if numberp(tid)
                else None
            )
            ca_f = (
                xa_air_opt_sb_match_chk(fid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
                if ((ca_t is None) and numberp(fid))
                else None
            )
            found = ([
                -1,
                tid,
                ca_t,
                xa_air_opt_sb_rng_info(jblk, bits_v, xa_air_blk_name(al_vec_ref(blocks, tid)), j, idom, def_m, valtbl)
            ] if (not (ca_t is None)) else ([
                -1,
                fid,
                ca_f,
                xa_air_opt_sb_rng_info(jblk, bits_v, xa_air_blk_name(al_vec_ref(blocks, fid)), j, idom, def_m, valtbl)
            ] if (not (ca_f is None)) else ((
                lambda rblk:
                    (
                        lambda rinsts:
                            (
                                lambda rtm:
                                    (
                                        lambda rtas:
                                            (
                                                lambda rtid:
                                                    (
                                                        lambda rfid:
                                                            (
                                                                lambda cb_t:
                                                                    (
                                                                        lambda cb_f:
                                                                            ([
                                                                                tid,
                                                                                rtid,
                                                                                cb_t,
                                                                                xa_air_opt_sb_rng_info(rblk, bits_v, xa_air_blk_name(al_vec_ref(blocks, rtid)), j, idom, def_m, valtbl)
                                                                            ] if (not (cb_t is None)) else ([
                                                                                tid,
                                                                                rfid,
                                                                                cb_f,
                                                                                xa_air_opt_sb_rng_info(rblk, bits_v, xa_air_blk_name(al_vec_ref(blocks, rfid)), j, idom, def_m, valtbl)
                                                                            ] if (not (cb_f is None)) else None))
                                                                    )((
                                                                            xa_air_opt_sb_match_chk(rfid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
                                                                            if ((cb_t is None) and numberp(rfid))
                                                                            else None
                                                                        ))
                                                            )((
                                                                    xa_air_opt_sb_match_chk(rtid, bits_v, j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
                                                                    if numberp(rtid)
                                                                    else None
                                                                ))
                                                    )((
                                                            blkidx.get(nth(1, nth(2, rtas)))
                                                            if ((not (rtas is None)) and
                                                                al_truthy(xa_air_opt_loop_ref_p(nth(2, rtas))) and
                                                                (nth(2, nth(2, rtas)) is None))
                                                            else None
                                                        ))
                                            )((
                                                    blkidx.get(nth(1, nth(1, rtas)))
                                                    if ((not (rtas is None)) and
                                                        al_truthy(xa_air_opt_loop_ref_p(nth(1, rtas))) and
                                                        (nth(2, nth(1, rtas)) is None))
                                                    else None
                                                ))
                                    )((
                                            xa_air_term_args(rtm)
                                            if ((not (rtm is None)) and
                                                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(rtm)), "br") and
                                                al_truthy(xa_air_opt_sb_pure_insts_p(rinsts, 0, al_len(rinsts), valtbl)))
                                            else None
                                        ))
                            )(xa_air_blk_term(rblk))
                    )(xa_air_blk_insts(rblk))
            )(al_vec_ref(blocks, tid)) if ((jni >= 3) and
                al_truthy(xa_air_opt_licm_var_p(nth(0, jtas))) and
                al_truthy(xa_air_opt_sb_fix_chk_p(nth(1, nth(0, jtas)), bits_v, def_m)) and
                numberp(tid) and
                al_equal(pred_cnt.get(tid), 1)) else None)))
            if ((found is None) or (nth(3, found) is None)):
                return None
            else:
                return xa_air_opt_sb_pick_hot(j, p0, nth(0, found), nth(1, found), nth(2, found), nth(3, found), blocks, blkidx)

# Verifies whether one arm (`tref` or `fref`) of `b-load`'s branch is a clean direct-bypass target; returns plan vec or nil.
# local
def xa_air_opt_sb_pick_hot(j: int, p0, b_rng: int, b_chk: int, chkm, rng_info, blocks: list[Any], blkidx):
    s_nm = head(chkm)
    lm = tail(chkm)
    b_load = nth(0, lm)
    k_val = nth(1, lm)
    tref = nth(2, lm)
    fref = nth(3, lm)
    bval = nth(4, lm)
    sbids = ([j, b_rng, b_chk, b_load] if (b_rng >= 0) else [j, b_chk, b_load])
    spine_m = xa_air_opt_sb_list_set(sbids, {})
    def_set = xa_air_opt_sb_collect_defs(sbids, blocks, {})
    rf = xa_air_opt_sb_arm_ok(fref, j, p0, bval, def_set, blocks, blkidx)
    rt = (
        None
        if (not (rf is None))
        else xa_air_opt_sb_arm_ok(tref, j, p0, bval, def_set, blocks, blkidx)
    )
    if (not (rf is None)):
        return [j, p0, s_nm, rng_info, b_load, k_val, None, fref, rf, bval, spine_m]
    elif (not (rt is None)):
        return [j, p0, s_nm, rng_info, b_load, k_val, True, tref, rt, bval, spine_m]
    else:
        return None

# Builds a membership map from integer list `xs`.
# local
def xa_air_opt_sb_list_set(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_air_opt_sb_list_set(tail(xs), map_put(acc, head(xs), True))

# True when `hot-ref` is a clean bypass target (reads zero SSA defs from `def-set`); returns `hot-tgt` or nil.
# local
def xa_air_opt_sb_arm_ok(hot_ref, j: int, p0, bval, def_set, blocks: list[Any], blkidx):
    tid = blkidx.get(nth(1, hot_ref))
    eas = nth(2, hot_ref)
    if ((tid is None) or
        al_num_eq(tid, j) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "cold")) or
        al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")) or
        (not al_truthy(xa_air_opt_sb_hot_args_ok_p(eas, p0, bval, def_set)))):
        return None
    else:
        reach = xa_air_opt_sb_reach([tid], j, blocks, blkidx, {})
        if al_truthy(xa_air_opt_sb_clean_reads_p(map_keys(reach), blocks, def_set)):
            return tid
        else:
            return None

# True when every edge argument in `eas` is either `p0`, `bval`, or defined outside `def-set`.
# local
def xa_air_opt_sb_hot_args_ok_p(eas, p0, bval, def_set):
    if (eas is None):
        return True
    else:
        a = head(eas)
        if (al_truthy(xa_air_opt_licm_var_p(a)) and
            (nth(1, a) in def_set) and
            (not al_equal(nth(1, a), p0)) and
            (not (stringp(bval) and al_equal(nth(1, a), bval)))):
            return None
        else:
            return xa_air_opt_sb_hot_args_ok_p(tail(eas), p0, bval, def_set)

# Finds preloaded edges `(pred-b slot arg-nm b-var bits-var orig-ref)` targeting `j` outside `spine-m`.
# local
def xa_air_opt_sb_find_edges(blocks: list[Any], b: int, nb: int, plan, blkidx, preds_m, idom, def_m, valtbl, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            (b in al_at(plan, 10)) or
            al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold"))):
            return xa_air_opt_sb_find_edges(blocks, al_wrap((b + 1)), nb, plan, blkidx, preds_m, idom, def_m, valtbl, acc)
        else:
            top = xa_air_opt_licm_opstr(xa_air_term_op(tm))
            tas = xa_air_term_args(tm)
            if (al_equal(top, "jump") and al_num_eq(xa_list_len(tas), 1)):
                hit = xa_air_opt_sb_edge_match(b, 0, head(tas), plan, blocks, blkidx, preds_m, idom, def_m, valtbl)
                return xa_air_opt_sb_find_edges(blocks, al_wrap((b + 1)), nb, plan, blkidx, preds_m, idom, def_m, valtbl, (acc if (hit is None) else cons(hit, acc)))
            elif (al_equal(top, "br") and al_num_eq(xa_list_len(tas), 3)):
                h1 = xa_air_opt_sb_edge_match(b, 1, nth(1, tas), plan, blocks, blkidx, preds_m, idom, def_m, valtbl)
                a1 = (acc if (h1 is None) else cons(h1, acc))
                h2 = xa_air_opt_sb_edge_match(b, 2, nth(2, tas), plan, blocks, blkidx, preds_m, idom, def_m, valtbl)
                return xa_air_opt_sb_find_edges(blocks, al_wrap((b + 1)), nb, plan, blkidx, preds_m, idom, def_m, valtbl, (a1 if (h2 is None) else cons(h2, a1)))
            else:
                return xa_air_opt_sb_find_edges(blocks, al_wrap((b + 1)), nb, plan, blkidx, preds_m, idom, def_m, valtbl, acc)

# True when every param of `hot-tgt` corresponding to a rewritten `p0` or `bval` edge arg has facts covered on the bypass.
# local
def xa_air_opt_sb_hot_pfacts_ok_p(eas, hps, p0, bval, anm, valtbl):
    if ((eas is None) or (hps is None)):
        return True
    else:
        a = head(eas)
        pfs = xa_air_v_param_facts(head(hps))
        ok = (True if (pfs is None) else (xa_air_opt_licm_facts_sub_p(pfs, xa_air_opt_facts_add(xa_air_opt_licm_facts_of(anm, valtbl), "fix")) if (al_truthy(xa_air_opt_licm_var_p(a)) and al_equal(nth(1, a), p0)) else (xa_air_opt_licm_facts_sub_p(pfs, ["fix"]) if (al_truthy(xa_air_opt_licm_var_p(a)) and stringp(bval) and al_equal(nth(1, a), bval)) else True)))
        if al_truthy(ok):
            return xa_air_opt_sb_hot_pfacts_ok_p(tail(eas), tail(hps), p0, bval, anm, valtbl)
        else:
            return None

# Checks one outgoing `blk-ref` of block `b` (at arg slot `slot`) against `plan`, verifying full dominance at `b`.
# local
def xa_air_opt_sb_edge_match(b: int, slot: int, ref, plan, blocks: list[Any], blkidx, preds_m, idom, def_m, valtbl):
    if (not (al_truthy(xa_air_opt_loop_ref_p(ref)) and
        pairp(nth(2, ref)) and
        (tail(nth(2, ref)) is None) and
        al_truthy(xa_air_opt_licm_var_p(head(nth(2, ref)))))):
        return None
    else:
        j = al_at(plan, 0)
        s_nm = al_at(plan, 2)
        lim_v = nth(1, al_at(plan, 3))
        raw_tid = blkidx.get(nth(1, ref))
        tgt = (xa_air_opt_sb_peel_fwd(raw_tid, blocks, blkidx) if numberp(raw_tid) else -1)
        se = xa_air_v_val_entry(s_nm, valtbl)
        le = xa_air_v_val_entry(lim_v, valtbl)
        anm = nth(1, head(nth(2, ref)))
        htgt = al_at(plan, 8)
        if ((not al_num_eq(tgt, j)) or
            (se is None) or
            (le is None) or
            (not (numberp(nth(3, se)) and al_truthy(xa_air_v_dom_p(nth(3, se), b, idom)))) or
            (not (numberp(nth(3, le)) and al_truthy(xa_air_v_dom_p(nth(3, le), b, idom)))) or
            (not al_truthy(xa_air_opt_sb_args_dom_p(nth(2, al_at(plan, 7)), al_at(plan, 1), al_at(plan, 9), b, valtbl, idom))) or
            (not al_truthy(xa_air_opt_sb_hot_pfacts_ok_p(nth(2, al_at(plan, 7)), xa_air_blk_params(al_vec_ref(blocks, htgt)), al_at(plan, 1), al_at(plan, 9), anm, valtbl)))):
            return None
        else:
            pre = xa_air_opt_sb_find_pre(b, b, s_nm, anm, blocks, blkidx, preds_m, idom, def_m, valtbl, 6)
            if (pre is None):
                return None
            else:
                return [b, slot, anm, head(pre), tail(pre), ref]

# Rewrites `hot-ref`'s argument list for a bypass edge, mapping `p0 -> arg-nm` and `bval -> bval-new`.
# local
def xa_air_opt_sb_map_hot_args(eas, p0, bval, arg_nm, bval_new, acc):
    if (eas is None):
        return reverse(acc)
    else:
        a = head(eas)
        return xa_air_opt_sb_map_hot_args(tail(eas), p0, bval, arg_nm, bval_new, cons(
            ([sym("var"), arg_nm] if (al_truthy(xa_air_opt_licm_var_p(a)) and al_equal(nth(1, a), p0)) else ([sym("var"), bval_new] if (al_truthy(xa_air_opt_licm_var_p(a)) and stringp(bval) and al_equal(nth(1, a), bval)) else a)),
            acc
        ))

# Builds the 2 or 3 tiny inline bypass blocks for one preloaded edge `ed`; returns `(entry-bname . new-blks)`.
# Emits an explicit `(attrs cold)` fallback block so hot `br` arms stay 0-arg fallthroughs with zero trampolines.
# local
def xa_air_opt_sb_mk_bypass(ed, idx: int, plan, pfx):
    p0 = al_at(plan, 1)
    rng = al_at(plan, 3)
    k_val = al_at(plan, 5)
    hot_t = al_at(plan, 6)
    hot_ref = al_at(plan, 7)
    bval = al_at(plan, 9)
    anm = nth(2, ed)
    bvar = nth(3, ed)
    bitsv = nth(4, ed)
    orig_ref = nth(5, ed)
    epfx = (pfx + "e" + str(idx) + "_")
    b0_nm = (epfx + "r")
    b1_nm = (epfx + "c")
    b2_nm = (epfx + "v")
    fb_nm = (epfx + "fb")
    nb_v = (epfx + "nb")
    rc_v = (epfx + "rc")
    cc_v = (epfx + "cc")
    sh_v = (epfx + "sh")
    fv_v = (epfx + "fv")
    fb_ref = [sym("blk-ref"), fb_nm, None]
    fb_blk = xa_air_mk_blk(-1, fb_nm, None, [], xa_air_mk_term("jump", [orig_ref], None, None), ["cold"])
    i_nb = xa_air_mk_inst([[nb_v, "i64"]], "l.val.bits", [[sym("var"), nth(1, rng)]], None, None, None)
    i_rc = xa_air_mk_inst(
        [[rc_v, "b1"]],
        nth(0, rng),
        [[sym("var"), bitsv], [sym("var"), nb_v]],
        None,
        None,
        None
    )
    r_tr = ([sym("blk-ref"), b1_nm, None] if al_truthy(nth(2, rng)) else fb_ref)
    r_fr = (fb_ref if al_truthy(nth(2, rng)) else [sym("blk-ref"), b1_nm, None])
    blk0 = xa_air_mk_blk(
        -1,
        b0_nm,
        None,
        [i_nb, i_rc],
        xa_air_mk_term("br", [[sym("var"), rc_v], r_tr, r_fr], None, None),
        None
    )
    need_v = (xa_air_opt_sb_hot_args_uses_p(nth(2, hot_ref), bval) if stringp(bval) else None)
    hargs = xa_air_opt_sb_map_hot_args(nth(2, hot_ref), p0, bval, anm, fv_v, None)
    href_new = [sym("blk-ref"), nth(1, hot_ref), hargs]
    i_cc = xa_air_mk_inst(
        [[cc_v, "b1"]],
        "l.eq",
        [[sym("var"), bvar], [sym("imm-i"), k_val]],
        None,
        None,
        None
    )
    need_b2 = (need_v if al_truthy(need_v) else pairp(hargs))
    htgt = ([sym("blk-ref"), b2_nm, None] if al_truthy(need_b2) else href_new)
    c_tr = (htgt if al_truthy(hot_t) else fb_ref)
    c_fr = (fb_ref if al_truthy(hot_t) else htgt)
    blk1 = xa_air_mk_blk(
        -1,
        b1_nm,
        None,
        [i_cc],
        xa_air_mk_term("br", [[sym("var"), cc_v], c_tr, c_fr], None, None),
        None
    )
    if al_truthy(need_v):
        i_sh = xa_air_mk_inst([[sh_v, "i64"]], "l.shl", [[sym("var"), bvar], [sym("imm-i"), 3]], None, None, None)
        i_fv = xa_air_mk_inst([[fv_v, "val"]], "l.fix.word", [[sym("var"), sh_v]], ["fix"], None, [["tag0", True]])
        blk2 = xa_air_mk_blk(-1, b2_nm, None, [i_sh, i_fv], xa_air_mk_term("jump", [href_new], None, None), None)
        return cons(b0_nm, [blk0, blk1, blk2, fb_blk])
    elif al_truthy(need_b2):
        return cons(
            b0_nm,
            [
                blk0,
                blk1,
                xa_air_mk_blk(-1, b2_nm, None, [], xa_air_mk_term("jump", [href_new], None, None), None),
                fb_blk
            ]
        )
    else:
        return cons(b0_nm, [blk0, blk1, fb_blk])

# True when operand list `eas` references `vn`.
# local
def xa_air_opt_sb_hot_args_uses_p(eas, vn):
    if (eas is None):
        return None
    elif (al_truthy(xa_air_opt_licm_var_p(head(eas))) and al_equal(nth(1, head(eas)), vn)):
        return True
    else:
        return xa_air_opt_sb_hot_args_uses_p(tail(eas), vn)

# Builds `pred-blk-id -> ((slot . bypass-bname) ...)` and collects all new bypass blocks per pred.
# local
def xa_air_opt_sb_build_bypasses(edges, idx: int, plan, pfx, redir_m, blks_m):
    if (edges is None):
        return cons(redir_m, blks_m)
    else:
        ed = head(edges)
        pb = nth(0, ed)
        slot = nth(1, ed)
        mk = xa_air_opt_sb_mk_bypass(ed, idx, plan, pfx)
        old_r = redir_m.get(pb)
        old_b = blks_m.get(pb)
        return xa_air_opt_sb_build_bypasses(tail(edges), al_wrap((idx + 1)), plan, pfx, map_put(redir_m, pb, cons(cons(slot, head(mk)), (None if (old_r is None) else old_r))), map_put(blks_m, pb, xa_append_fast((None if (old_b is None) else old_b), tail(mk))))

# Rewrites terminator of block `b` redirecting any bypassed `(slot . bname)` entries to `(blk-ref bname nil)`.
# local
def xa_air_opt_sb_redir_term(tm, rlist):
    top = xa_air_opt_licm_opstr(xa_air_term_op(tm))
    tas = xa_air_term_args(tm)
    if al_equal(top, "jump"):
        h = assoc(0, rlist)
        if (h is None):
            return tm
        else:
            return xa_air_mk_term(
                "jump",
                [[sym("blk-ref"), tail(h), None]],
                xa_air_term_src(tm),
                xa_air_term_attrs(tm)
            )
    elif al_equal(top, "br"):
        h1 = assoc(1, rlist)
        h2 = assoc(2, rlist)
        nt = (nth(1, tas) if (h1 is None) else [sym("blk-ref"), tail(h1), None])
        nf = (nth(2, tas) if (h2 is None) else [sym("blk-ref"), tail(h2), None])
        return xa_air_mk_term("br", [nth(0, tas), nt, nf], xa_air_term_src(tm), xa_air_term_attrs(tm))
    else:
        return tm

# Applies one verified string-byte bypass plan `plan` + `edges` to `fn` and cleans up via `xa-air-opt-l-fn-core`.
# local
def xa_air_opt_sb_apply(fn, plan, edges):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    pfx = xa_air_opt_sb_pick_pfx(0, xa_air_fn_blkidx(fn), xa_air_fn_valtbl(fn))
    built = xa_air_opt_sb_build_bypasses(edges, 0, plan, pfx, {}, {})
    nblks = xa_air_opt_sb_emit_blks(blocks, 0, nb, head(built), tail(built), None)
    return xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(nblks)))

# Picks a fresh `bp<k>#` prefix unused in `blkidx` and `valtbl`.
# local
def xa_air_opt_sb_pick_pfx(k: int, blkidx, valtbl):
    pfx = ("bp" + str(k) + "#")
    if (al_truthy(xa_air_opt_bw_pfx_free_m(blkidx, pfx)) and
        al_truthy(xa_air_opt_bw_pfx_free_m(valtbl, pfx))):
        return pfx
    else:
        return xa_air_opt_sb_pick_pfx(al_wrap((k + 1)), blkidx, valtbl)

# Assembles all blocks, inserting bypass blocks right after each matched predecessor for tight fallthrough locality.
# local
def xa_air_opt_sb_emit_blks(blocks: list[Any], b: int, nb: int, redir_m, blks_m, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(blocks, b)
        tm0 = xa_air_blk_term(blk)
        rlist = redir_m.get(b)
        tm1 = (
            xa_air_opt_sb_redir_term(tm0, rlist)
            if ((not (rlist is None)) and (not (tm0 is None)))
            else tm0
        )
        nblk = xa_air_mk_blk(
            -1,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            xa_air_blk_insts(blk),
            tm1,
            xa_air_blk_attrs(blk)
        )
        extra = blks_m.get(b)
        acc1 = (cons(nblk, acc) if (extra is None) else xa_air_opt_bw_rev_onto(extra, cons(nblk, acc)))
        return xa_air_opt_sb_emit_blks(blocks, al_wrap((b + 1)), nb, redir_m, blks_m, acc1)

# Tries each RPO block not in `done-j` as a bypassable string-byte join; returns `(updated-fn . jname)` or nil.
# local
def xa_air_opt_sb_try_rpo(fn, rpo, blocks: list[Any], blkidx, preds_m, pred_cnt, idom, def_m, valtbl, done_j):
    if (rpo is None):
        return None
    else:
        j = head(rpo)
        jnm = xa_air_blk_name(al_vec_ref(blocks, j))
        plan = (
            None
            if (jnm in done_j)
            else xa_air_opt_sb_plan_join(j, blocks, blkidx, pred_cnt, idom, def_m, valtbl)
        )
        if (plan is None):
            return xa_air_opt_sb_try_rpo(fn, tail(rpo), blocks, blkidx, preds_m, pred_cnt, idom, def_m, valtbl, done_j)
        else:
            edges = xa_air_opt_sb_find_edges(blocks, 0, al_len(blocks), plan, blkidx, preds_m, idom, def_m, valtbl, None)
            if (edges is None):
                return xa_air_opt_sb_try_rpo(fn, tail(rpo), blocks, blkidx, preds_m, pred_cnt, idom, def_m, valtbl, done_j)
            else:
                return cons(xa_air_opt_sb_apply(fn, plan, edges), jnm)

# Bounded driver (up to `rem` distinct joins per function; `done-j` prevents re-matching cold fallback edges).
# local
def xa_air_opt_sb_rounds(fn, rem: int, done_j):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    blkidx = xa_air_fn_blkidx(fn)
    if ((rem <= 0) or
        (nb < 5) or
        (blkidx is None) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks))):
        return fn
    else:
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
        res = xa_air_opt_sb_try_rpo(fn, nth(1, pri), blocks, blkidx, nth(0, pri), pred_cnt, nth(2, pri), xa_air_opt_sb_defs_bs(blocks, 0, nb, {}), xa_air_fn_valtbl(fn), done_j)
        if (res is None):
            return fn
        else:
            return xa_air_opt_sb_rounds(head(res), al_wrap((rem - 1)), map_put(done_j, tail(res), True))

# Public `-O2` zero-trampoline post-join immutable string-byte bypass pass for `loop-opt` functions.
def xa_air_opt_l_str_bypass_fn(fn):
    attrs = xa_air_fn_attrs(fn)
    if ((not al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt"))) or
        al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body"))):
        return fn
    else:
        return xa_air_opt_sb_rounds(fn, 4, {})

# True when any function in `fns` contains an AIR-H `h.str.len` or `h.fx.sub` instruction (fast skip on AIR-L modules).
# local
def xa_air_ipa_hrel_any_h_p(fns):
    if (fns is None):
        return None
    else:
        blks = xa_air_fn_blocks(head(fns))
        nb = al_len(blks)
        if al_truthy(xa_air_ipa_hrel_any_blks(blks, 0, nb)):
            return True
        else:
            return xa_air_ipa_hrel_any_h_p(tail(fns))

# Returns true if any block in `blks[b..nb)` contains an AIR-H opcode eligible for `hrel` IPA.
# local
def xa_air_ipa_hrel_any_blks(blks, b: int, nb: int):
    if (b >= nb):
        return None
    else:
        is_ = xa_air_blk_insts(al_vec_ref(blks, b))
        if al_truthy(xa_air_ipa_hrel_any_is(is_, 0, al_len(is_))):
            return True
        else:
            return xa_air_ipa_hrel_any_blks(blks, al_wrap((b + 1)), nb)

# Scans one instruction vector for `h.fx.*`, `h.str.len`, or `h.refine` opcodes.
# local
def xa_air_ipa_hrel_any_is(is_, i: int, n: int):
    if (i >= n):
        return None
    else:
        op = str(xa_air_inst_op(al_vec_ref(is_, i)))
        if (al_equal(op, "h.str.len") or al_equal(op, "h.fx.sub")):
            return True
        else:
            return xa_air_ipa_hrel_any_is(is_, al_wrap((i + 1)), n)

# Map AIR-H fixnum comparison opcode to AIR-L equivalent for `xa-air-ipa-lr-edge-rm`, else nil.
# local
def xa_air_ipa_hrel_cmp(op):
    if al_equal(op, "h.fx.gt"):
        return "l.gt"
    elif al_equal(op, "h.fx.ge"):
        return "l.ge"
    elif al_equal(op, "h.fx.lt"):
        return "l.lt"
    elif al_equal(op, "h.fx.le"):
        return "l.le"
    elif al_equal(op, "h.fx.eq"):
        return "l.eq"
    elif al_equal(op, "h.fx.ne"):
        return "l.ne"
    else:
        return None

# Range-only argument merger for AIR-H IPA (never touches `plen`, avoiding spurious length-change flags).
# local
def xa_air_ipa_hrel_merge_args(tgt, blk_edge_p, args, ps, idx: int, vrm, nprng, widen_p, chg):
    if (ps is None):
        return cons(nprng, chg)
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        pfs = xa_air_v_param_facts(p)
        k = (tgt + ":" + str(idx))
        has_a = pairp(args)
        a = (head(args) if al_truthy(has_a) else None)
        self_id = (
            (
                (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pn))
                if al_truthy(has_a)
                else None
            )
            if al_truthy(blk_edge_p)
            else None
        )
        old_r = nprng.get(k)
        new_r = (old_r if al_truthy(self_id) else (xa_air_ipa_lr_rng_join(
            old_r,
            (xa_air_ipa_lr_val_rng(a, vrm) if al_truthy(has_a) else sym("top")),
            widen_p
        ) if (al_equal(pty, "val") and (al_truthy(blk_edge_p) or al_truthy(xa_air_v_has_fact_p(pfs, "fix")))) else sym("top")))
        r_chg = al_bool((not al_equal(old_r, new_r)))
        return xa_air_ipa_hrel_merge_args(tgt, blk_edge_p, (tail(args) if al_truthy(has_a) else None), tail(ps), al_wrap((idx + 1)), vrm, (map_put(nprng, k, new_r) if al_truthy(r_chg) else nprng), widen_p, (chg if al_truthy(chg) else r_chg))

# Merges call-site arguments into candidate `tgt`'s parameter range map during AIR-H IPA.
# local
def xa_air_ipa_hrel_merge_site(tgt, args, cands, vrm, nprng, widen_p, chg):
    cfn = cands.get(tgt)
    r1 = (
        cons(nprng, chg)
        if (cfn is None)
        else xa_air_ipa_hrel_merge_args(tgt, None, args, xa_air_fn_params(cfn), 0, vrm, nprng, widen_p, chg)
    )
    pt = xa_air_wproof_partner(tgt)
    pfn = (None if (pt is None) else cands.get(pt))
    if (pfn is None):
        return r1
    else:
        return xa_air_ipa_hrel_merge_args(pt, None, args, xa_air_fn_params(pfn), 0, vrm, head(r1), widen_p, tail(r1))

# Transfer one AIR-H block's instructions for relational `len-sub` + interval IPA.
# local
def xa_air_ipa_hrel_insts(insts, i: int, n: int, valtbl, cands, vrm, st, cm, nprng, nrel, widen_p, chg):
    if (i >= n):
        return [vrm, st, cm, nprng, nrel, chg]
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        is_call = (
            (al_equal(op, "call") or al_equal(op, "call.u")) and
            (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        )
        tgt = (str(xa_air_v_op_arg1(head(args))) if al_truthy(is_call) else None)
        mr = (
            cons(nprng, chg)
            if (tgt is None)
            else xa_air_ipa_hrel_merge_site(tgt, tail(args), cands, vrm, nprng, widen_p, chg)
        )
        lr = (
            cons(nrel, tail(mr))
            if (tgt is None)
            else xa_air_ipa_lsub_site(tgt, tail(args), cands, st, nrel, tail(mr))
        )
        rtn = (
            str(xa_air_v_op_arg1(head(args)))
            if (al_equal(op, "call.rt") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else ""
        )
        pvlen_p = (
            True
            if al_equal(rtn, "rt_b_i32_vec_len")
            else (
                True
                if al_equal(rtn, "rt_b_i64_vec_len")
                else (
                    True
                    if al_equal(rtn, "rt_b_u8_vec_len")
                    else (
                        True
                        if al_equal(rtn, "rt_b_f64_vec_len")
                        else (
                            True
                            if al_equal(rtn, "rt_b_f32_vec_len")
                            else (
                                (
                                    (
                                        (
                                            lambda fs:
                                                al_or(xa_air_opt_licm_str_kind_p(fs), lambda: xa_air_opt_licm_pvec_kind_p(fs))
                                        )(xa_air_v_val_facts(xa_air_v_op_arg1(nth(1, args)), valtbl))
                                        if al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))
                                        else None
                                    )
                                    if pairp(tail(args))
                                    else None
                                )
                                if al_equal(rtn, "rt_b_len")
                                else None
                            )
                        )
                    )
                )
            )
        )
        ctz_p = (
            al_equal(rtn, "rt_b_i64_ctz") or
            (
                al_equal(rtn, "rt_b_i64_clz") or
                (
                    al_equal(rtn, "rt_b_i64_popcnt") or
                    (
                        al_equal(rtn, "rt_b_u64_ctz") or
                        (al_equal(rtn, "rt_b_u64_clz") or al_equal(rtn, "rt_b_u64_popcnt"))
                    )
                )
            )
        )
        vrm1 = (vrm if (not al_truthy(one)) else ((
            lambda k:
                (
                    map_put(vrm, d0, cons(k, k))
                    if (al_truthy(xa_air_opt_kb_word_p(k)) and
                        (k >= -1152921504606846976) and
                        (k <= 1152921504606846975))
                    else vrm
                )
        )(xa_air_v_op_arg1(head(args))) if (al_equal(op, "h.const") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-i"))) else (map_put(vrm, d0, cons(0, 1152921504606846975)) if (al_equal(op, "h.str.len") or al_truthy(pvlen_p)) else (map_put(vrm, d0, cons(0, 64)) if al_truthy(ctz_p) else (map_put(vrm, d0, cons(-2147483648, 2147483647)) if al_equal(rtn, "rt_b_i32_vec_ref") else (map_put(vrm, d0, cons(0, 255)) if (al_equal(rtn, "rt_b_u8_vec_ref") or
            al_equal(rtn, "rt_b_char_code_at") or
            al_equal(rtn, "rt_b_bytes_u8_at")) else (map_put(vrm, d0, cons(0, 65535)) if al_equal(rtn, "rt_b_bytes_u16_at") else (map_put(vrm, d0, cons(0, 4294967295)) if al_equal(rtn, "rt_b_bytes_u32_at") else ((
            lambda r:
                (map_put(vrm, d0, r) if (al_eq(r, sym("bot")) or pairp(r)) else vrm)
        )(xa_air_ipa_lr_val_rng(head(args), vrm)) if (al_equal(op, "h.refine") and pairp(args)) else ((
            lambda ra, rb:
                (map_put(vrm, d0, sym("bot")) if (al_eq(ra, sym("bot")) or al_eq(rb, sym("bot"))) else ((
                    lambda sp:
                        (
                            lambda lo0:
                                (
                                    lambda hi0:
                                        (
                                            map_put(vrm, d0, cons(lo0, hi0))
                                            if ((lo0 >= -1152921504606846976) and (hi0 <= 1152921504606846975))
                                            else vrm
                                        )
                                )(((tail(ra) - head(rb)) if al_truthy(sp) else (tail(ra) + tail(rb))))
                        )(((head(ra) - tail(rb)) if al_truthy(sp) else (head(ra) + head(rb))))
                )(al_equal(op, "h.fx.sub")) if (pairp(ra) and
                    pairp(rb) and
                    (not (head(ra) is None)) and
                    (not (tail(ra) is None)) and
                    (not (head(rb) is None)) and
                    (not (tail(rb) is None))) else vrm))
        )(xa_air_ipa_lr_val_rng(nth(0, args), vrm), xa_air_ipa_lr_val_rng(nth(1, args), vrm)) if ((al_equal(op, "h.fx.add") or al_equal(op, "h.fx.sub")) and pairp(args) and pairp(tail(args))) else ((
            lambda ra, rb:
                (map_put(vrm, d0, sym("bot")) if (al_eq(ra, sym("bot")) or al_eq(rb, sym("bot"))) else ((
                    lambda lo0, hi0:
                        (map_put(vrm, d0, cons(lo0, hi0)) if al_truthy(xa_air_ipa_lr_rng_ok_p(lo0, hi0)) else vrm)
                )((None if (head(ra) is None) else xa_air_dp_sar_exact(head(ra), head(rb))), (None if (tail(ra) is None) else xa_air_dp_sar_exact(tail(ra), head(rb)))) if (pairp(ra) and
                    pairp(rb) and
                    (not (head(rb) is None)) and
                    al_equal(head(rb), tail(rb)) and
                    (head(rb) >= 0) and
                    (head(rb) <= 60)) else vrm))
        )(xa_air_ipa_lr_val_rng(nth(0, args), vrm), xa_air_ipa_lr_val_rng(nth(1, args), vrm)) if (al_equal(op, "h.fx.shr") and pairp(args) and pairp(tail(args))) else ((
            lambda r0:
                (
                    lambda r1:
                        (
                            lambda nn0:
                                (
                                    lambda nn1:
                                        (
                                            lambda hi0:
                                                (
                                                    lambda hi1:
                                                        (
                                                            lambda nhi:
                                                                (map_put(vrm, d0, cons(0, nhi)) if (al_truthy(nn0) or al_truthy(nn1)) else vrm)
                                                        )(((hi0 if (hi0 < hi1) else hi1) if ((not (hi0 is None)) and (not (hi1 is None))) else (hi0 if (not (hi0 is None)) else hi1)))
                                                )((tail(r1) if (al_truthy(nn1) and (not (tail(r1) is None))) else None))
                                        )((tail(r0) if (al_truthy(nn0) and (not (tail(r0) is None))) else None))
                                )((pairp(r1) and (al_bool((not (head(r1) is None))) and al_bool((head(r1) >= 0)))))
                        )((pairp(r0) and (al_bool((not (head(r0) is None))) and al_bool((head(r0) >= 0)))))
                )(xa_air_ipa_lr_val_rng(nth(1, args), vrm))
        )(xa_air_ipa_lr_val_rng(nth(0, args), vrm)) if (al_equal(op, "h.fx.and") and pairp(args) and pairp(tail(args))) else vrm))))))))))))
        st1 = (st if (not al_truthy(one)) else (map_put(st, ("lbv:" + d0), cons(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(head(args)), st), 0)) if (al_equal(op, "h.str.len") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else (map_put(st, ("lbv:" + d0), cons(xa_air_opt_dp_ref_get(xa_air_v_op_arg1(nth(1, args)), st), 0)) if (al_truthy(pvlen_p) and pairp(tail(args)) and al_eq(xa_air_v_op_tag(nth(1, args)), sym("var"))) else ((
            lambda av:
                (
                    lambda s1:
                        (lambda lb: (s1 if (lb is None) else map_put(s1, ("lbv:" + d0), lb)))(st.get(("lbv:" + av)))
                )(map_put(st, ("ref:" + d0), xa_air_opt_dp_ref_get(av, st)))
        )(xa_air_v_op_arg1(head(args))) if (al_equal(op, "h.refine") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else ((
            lambda lb:
                (
                    lambda ra:
                        (
                            lambda rb:
                                (
                                    lambda k:
                                        (
                                            lambda no_wrap:
                                                (
                                                    map_put(st, ("lbv:" + d0), cons(head(lb), (tail(lb) + k)))
                                                    if (pairp(lb) and al_truthy(no_wrap) and ((tail(lb) + k) >= 0) and ((tail(lb) + k) <= 64))
                                                    else st
                                                )
                                        )((
                                                al_bool((not (k is None))) and
                                                (
                                                    pairp(ra) and
                                                    (
                                                        al_bool((not (head(ra) is None))) and
                                                        (
                                                            al_bool(((head(ra) - k) >= -1152921504606846976)) and
                                                            (
                                                                al_bool((k >= 0)) or
                                                                (al_bool((not (tail(ra) is None))) and al_bool(((tail(ra) - k) <= 1152921504606846975)))
                                                            )
                                                        )
                                                    )
                                                )
                                            ))
                                )((
                                        head(rb)
                                        if (pairp(rb) and (not (head(rb) is None)) and al_equal(head(rb), tail(rb)))
                                        else None
                                    ))
                        )(xa_air_ipa_lr_val_rng(nth(1, args), vrm))
                )(xa_air_ipa_lr_val_rng(nth(0, args), vrm))
        )(st.get(("lbv:" + xa_air_v_op_arg1(nth(0, args))))) if (al_equal(op, "h.fx.sub") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var"))) else st)))))
        cop = (xa_air_ipa_hrel_cmp(op) if (al_truthy(one) and pairp(args) and pairp(tail(args))) else None)
        cm1 = (cm if (cop is None) else map_put(cm, d0, [cop, nth(0, args), nth(1, args)]))
        return xa_air_ipa_hrel_insts(insts, al_wrap((i + 1)), n, valtbl, cands, vrm1, st1, cm1, head(mr), head(lr), widen_p, tail(lr))

# Push one block-ref edge for AIR-H relational + interval IPA (back-edges to `b=0` merge into `nprng`/`nrel` too!).
# local
def xa_air_ipa_hrel_push(nm, op, blkidx, blks, cands, vrm, st, nprng, nbrng, nrel, pst, widen_p, chg):
    if (not al_eq(xa_air_v_op_tag(op), sym("blk-ref"))):
        return [nprng, nbrng, nrel, pst, chg]
    else:
        tbn = str(xa_air_v_op_arg1(op))
        tbi = blkidx.get(tbn)
        if (tbi is None):
            return [nprng, nbrng, nrel, pst, chg]
        else:
            ea = xa_air_v_op_arg2(op)
            bps = xa_air_blk_params(al_vec_ref(blks, tbi))
            b0_c = (al_bool(al_num_eq(tbi, 0)) and al_bool((nm in cands)))
            mr = (
                xa_air_ipa_hrel_merge_args(nm, True, ea, bps, 0, vrm, nprng, widen_p, chg)
                if al_truthy(b0_c)
                else xa_air_ipa_hrel_merge_args((nm + ":" + tbn), True, ea, bps, 0, vrm, nbrng, widen_p, chg)
            )
            lr = (
                xa_air_ipa_lsub_site(nm, ea, cands, st, nrel, tail(mr))
                if al_truthy(b0_c)
                else cons(nrel, tail(mr))
            )
            old = pst.get(tbi)
            pst1 = (map_put(pst, tbi, cons(vrm, st)) if (old is None) else (pst if al_eq(old, sym("multi")) else map_put(pst, tbi, sym("multi"))))
            return [
                (head(mr) if al_truthy(b0_c) else nprng),
                (nbrng if al_truthy(b0_c) else head(mr)),
                head(lr),
                pst1,
                tail(lr)
            ]

# Pushes every `sw-arm` and `default` target of an AIR-H `switch` terminator through `xa-air-ipa-hrel-push`.
# local
def xa_air_ipa_hrel_push_sw(ops, nm, blkidx, blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1):
    if (ops is None):
        return [np1, nbrng, nr1, pst, ch1]
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        tgt = (nth(2, op) if al_eq(tg, sym("sw-arm")) else (op if al_eq(tg, sym("blk-ref")) else None))
        if (tgt is None):
            return xa_air_ipa_hrel_push_sw(tail(ops), nm, blkidx, blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1)
        else:
            e = xa_air_ipa_hrel_push(nm, tgt, blkidx, blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1)
            return xa_air_ipa_hrel_push_sw(tail(ops), nm, blkidx, blks, cands, vr1, st1, nth(0, e), nth(1, e), nth(2, e), nth(3, e), widen_p, nth(4, e))

# Transfer one AIR-H function in RPO during one IPA round.
# local
def xa_air_ipa_hrel_rpo(fn, rpo, pi, cands, prng, brng, rel_m, pst, ex, nprng, nbrng, nrel, widen_p, chg):
    if (rpo is None):
        return [nprng, nbrng, nrel, chg]
    else:
        b = head(rpo)
        nm = str(xa_air_fn_name(fn))
        blks = xa_air_fn_blocks(fn)
        blk = al_vec_ref(blks, b)
        bn = str(xa_air_blk_name(blk))
        idom = nth(1, pi)
        be_m = nth(2, pi)
        it = nth(3, pi)
        is_be = al_bool((b in be_m))
        bad = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), lambda: al_bool((bn in it)))
        p0 = pst.get(b)
        inh = (None if al_truthy(bad) else (p0 if ((not al_truthy(is_be)) and pairp(p0)) else ((lambda d: (None if (d is None) else ex.get(d)))(idom.get(b)) if (b > 0) else None)))
        v0 = (head(inh) if pairp(inh) else {})
        s0 = (tail(inh) if pairp(inh) else {})
        v1 = (tail(xa_air_ipa_lr_load_entry(
            nm,
            (al_bool((nm in cands)) and al_bool((not al_truthy(bad)))),
            xa_air_blk_params(blk),
            0,
            {},
            prng,
            {},
            v0
        )) if al_num_eq(b, 0) else (tail(xa_air_ipa_lr_load_bp((nm + ":" + (bn + ":")), bad, xa_air_blk_params(blk), 0, {}, brng, {}, v0)) if al_truthy(is_be) else tail(xa_air_ipa_lr_load_bp((nm + ":" + (bn + ":")), bad, xa_air_blk_params(blk), 0, {}, nbrng, {}, v0))))
        s1 = (
            xa_air_ipa_lsub_seed_ps(nm, xa_air_blk_params(blk), 0, xa_air_blk_params(blk), rel_m, True, s0)
            if (al_num_eq(b, 0) and (nm in cands) and (not al_truthy(bad)))
            else s0
        )
        ir = xa_air_ipa_hrel_insts(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), xa_air_fn_valtbl(fn), cands, v1, s1, {}, nprng, nrel, widen_p, chg)
        vr1 = nth(0, ir)
        st1 = nth(1, ir)
        cm1 = nth(2, ir)
        np1 = nth(3, ir)
        nr1 = nth(4, ir)
        ch1 = nth(5, ir)
        ex1 = map_put(ex, b, cons(vr1, st1))
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if (al_equal(top, "br") and pairp(tas) and pairp(tail(tas)) and pairp(tail(tail(tas)))):
            ci = (
                cm1.get(xa_air_v_op_arg1(nth(0, tas)))
                if al_eq(xa_air_v_op_tag(nth(0, tas)), sym("var"))
                else None
            )
            vt = xa_air_ipa_lr_edge_rm(ci, True, vr1, {})
            vf = xa_air_ipa_lr_edge_rm(ci, None, vr1, {})
            e1 = xa_air_ipa_hrel_push(nm, nth(1, tas), xa_air_fn_blkidx(fn), blks, cands, vt, st1, np1, nbrng, nr1, pst, widen_p, ch1)
            e2 = xa_air_ipa_hrel_push(nm, nth(2, tas), xa_air_fn_blkidx(fn), blks, cands, vf, st1, nth(0, e1), nth(1, e1), nth(2, e1), nth(3, e1), widen_p, nth(4, e1))
            return xa_air_ipa_hrel_rpo(fn, tail(rpo), pi, cands, prng, brng, rel_m, nth(3, e2), ex1, nth(0, e2), nth(1, e2), nth(2, e2), widen_p, nth(4, e2))
        elif (al_equal(top, "jump") and pairp(tas)):
            e1 = xa_air_ipa_hrel_push(nm, nth(0, tas), xa_air_fn_blkidx(fn), blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1)
            return xa_air_ipa_hrel_rpo(fn, tail(rpo), pi, cands, prng, brng, rel_m, nth(3, e1), ex1, nth(0, e1), nth(1, e1), nth(2, e1), widen_p, nth(4, e1))
        elif (al_equal(top, "switch") and pairp(tas)):
            e1 = xa_air_ipa_hrel_push_sw(tail(tas), nm, xa_air_fn_blkidx(fn), blks, cands, vr1, st1, np1, nbrng, nr1, pst, widen_p, ch1)
            return xa_air_ipa_hrel_rpo(fn, tail(rpo), pi, cands, prng, brng, rel_m, nth(3, e1), ex1, nth(0, e1), nth(1, e1), nth(2, e1), widen_p, nth(4, e1))
        elif ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
            pairp(tas) and
            al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))):
            tgt = str(xa_air_v_op_arg1(head(tas)))
            mr = xa_air_ipa_hrel_merge_site(tgt, tail(tas), cands, vr1, np1, widen_p, ch1)
            lr = xa_air_ipa_lsub_site(tgt, tail(tas), cands, st1, nr1, tail(mr))
            return xa_air_ipa_hrel_rpo(fn, tail(rpo), pi, cands, prng, brng, rel_m, pst, ex1, head(mr), nbrng, head(lr), widen_p, tail(lr))
        else:
            return xa_air_ipa_hrel_rpo(fn, tail(rpo), pi, cands, prng, brng, rel_m, pst, ex1, np1, nbrng, nr1, widen_p, ch1)

# Runs one whole-module AIR-H relational and interval IPA transfer round across `fns`.
# local
def xa_air_ipa_hrel_round(fns, pris, cands, prng, brng, rel_m, nprng, nbrng, nrel, widen_p, chg):
    if (fns is None):
        return [nprng, nbrng, nrel, chg]
    else:
        fn = head(fns)
        pi = pris.get(str(xa_air_fn_name(fn)))
        r = (
            [nprng, nbrng, nrel, chg]
            if (pi is None)
            else xa_air_ipa_hrel_rpo(fn, nth(0, pi), pi, cands, prng, brng, rel_m, {}, {}, nprng, nbrng, nrel, widen_p, chg)
        )
        return xa_air_ipa_hrel_round(tail(fns), pris, cands, prng, brng, rel_m, nth(0, r), nth(1, r), nth(2, r), widen_p, nth(3, r))

# Narrows converged AIR-H parameter and block-parameter intervals up to `rem` rounds.
# local
def xa_air_ipa_hrel_narrow(fns, pris, cands, prng, brng, rel_m, rem: int):
    if (rem <= 0):
        return cons(prng, rel_m)
    else:
        nr = xa_air_ipa_hrel_round(fns, pris, cands, prng, brng, rel_m, {}, {}, rel_m, None, None)
        pr1 = xa_air_ipa_lr_narrow_inter(map_keys(prng), prng, nth(0, nr), {})
        br1 = (None if (pr1 is None) else xa_air_ipa_lr_narrow_inter(map_keys(brng), brng, nth(1, nr), {}))
        if ((pr1 is None) or (br1 is None)):
            return cons({}, rel_m)
        else:
            return xa_air_ipa_hrel_narrow(fns, pris, cands, pr1, br1, rel_m, al_wrap((rem - 1)))

# Iterates AIR-H relational and interval IPA to fixpoint (fail-closed at 36 rounds) then narrows.
# local
def xa_air_ipa_hrel_fp(fns, pris, cands, prng, brng, rel_m, rnd: int):
    if (rnd >= 36):
        return None
    else:
        r = xa_air_ipa_hrel_round(fns, pris, cands, prng, brng, rel_m, prng, brng, rel_m, al_bool((rnd >= 12)), None)
        if al_truthy(nth(3, r)):
            return xa_air_ipa_hrel_fp(fns, pris, cands, nth(0, r), nth(1, r), nth(2, r), al_wrap((rnd + 1)))
        else:
            return xa_air_ipa_hrel_narrow(fns, pris, cands, nth(0, r), nth(1, r), nth(2, r), 8)

# Whole-module AIR-H relational `len(s) - K` + `(range lo hi)` IPA (returns `(prng . lsub)` or nil).
def xa_air_ipa_hrel_mod(fns, data):
    if ((fns is None) or (not al_truthy(xa_air_ipa_hrel_any_h_p(fns)))):
        return None
    else:
        sc = xa_air_ipa2_scan_fns(fns, xa_air_ipa2_scan_data(data, {}), {})
        cands = xa_air_ipa2_build_cands(fns, head(sc), tail(sc), {})
        if al_num_eq(al_len(cands), 0):
            return None
        else:
            res = xa_air_ipa_hrel_fp(fns, xa_air_ipa_lr_pris(fns, {}), cands, {}, {}, {}, 0)
            if ((res is None) or (al_num_eq(al_len(head(res)), 0) and al_num_eq(al_len(tail(res)), 0))):
                return None
            else:
                return res

# Intra-procedural AIR-L interval propagation for already-loop-converted candidate `fn` (`b0` params already stamped).
# local
def xa_air_ipa_hrel_loop_fp(fns, pris, blen, brng, rnd: int):
    if (rnd >= 24):
        return None
    else:
        r = xa_air_ipa_lr_round(
            fns,
            pris,
            {},
            {},
            {},
            {},
            blen,
            {},
            brng,
            {},
            {},
            {},
            blen,
            {},
            brng,
            {},
            al_bool((rnd >= 8)),
            None
        )
        if al_truthy(nth(6, r)):
            return xa_air_ipa_hrel_loop_fp(fns, pris, nth(2, r), nth(4, r), al_wrap((rnd + 1)))
        else:
            return nth(4, xa_air_ipa_lr_narrow(fns, pris, {}, {}, {}, {}, nth(2, r), {}, nth(4, r), {}, 6))

# Stamps intra-procedural AIR-L loop-header parameter ranges onto an already-loop-converted candidate.
# local
def xa_air_ipa_hrel_stamp_loops(fn):
    nm = str(xa_air_fn_name(fn))
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    pris = xa_air_ipa_lr_pris([fn], {})
    pi = pris.get(nm)
    if ((pi is None) or al_num_eq(al_len(nth(2, pi)), 0)):
        return fn
    else:
        brng = xa_air_ipa_hrel_loop_fp([fn], pris, {}, {}, 0)
        if ((brng is None) or al_num_eq(al_len(brng), 0)):
            return fn
        else:
            ed = xa_air_ipa_lr_stamp_blks(nm, blks, 1, nb, True, nth(3, pi), {}, {}, {}, brng, {})
            if al_num_eq(al_len(ed), 0):
                return fn
            else:
                return xa_air_opt_rebuild_fn(fn, xa_air_opt_h_merge_blks(blks, 0, nb, ed, None))

# Apply converged AIR-H `(prng . lsub)` seeds under key `knm` (base fn name for `__pwf` twins) to AIR-L candidate `fn`.
def xa_air_ipa_hrel_apply_one(fn, knm, hrel):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if (al_num_eq(nb, 0) or (not al_truthy(xa_air_opt_loop_enabled_p(fn)))):
        return fn
    else:
        b0 = blks[0]
        b0n = str(xa_air_blk_name(b0))
        it = xa_air_dbp_inst_tgts_blks(blks, 0, nb, {})
        if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b0), "handler")) or (b0n in it)):
            return fn
        else:
            prng = head(hrel)
            rel_m = tail(hrel)
            fp_r = xa_air_ipa_lr_stamp_ps(xa_air_fn_params(fn), knm, 0, {}, prng, None, None)
            bp_r = xa_air_ipa_lr_stamp_ps(xa_air_blk_params(b0), knm, 0, {}, prng, None, None)
            rseed = xa_air_ipa_lsub_seed_ps(knm, head(bp_r), 0, head(bp_r), rel_m, None, {})
            has_rel = al_bool((al_len(rseed) > 0))
            if ((not al_truthy(tail(fp_r))) and (not al_truthy(tail(bp_r))) and (not al_truthy(has_rel))):
                return fn
            else:
                nb0 = (
                    xa_air_mk_blk(
                        0,
                        xa_air_blk_name(b0),
                        head(bp_r),
                        xa_air_blk_insts(b0),
                        xa_air_blk_term(b0),
                        xa_air_blk_attrs(b0)
                    )
                    if al_truthy(tail(bp_r))
                    else b0
                )
                nblks = (
                    xa_air_opt_h_merge_blks(blks, 0, nb, map_put({}, 0, nb0), None)
                    if al_truthy(tail(bp_r))
                    else blks
                )
                fn1 = (
                    xa_air_opt_rebuild_fn(
                        xa_air_mk_fn(
                            xa_air_fn_name(fn),
                            head(fp_r),
                            xa_air_fn_rets(fn),
                            xa_air_fn_effects(fn),
                            xa_air_fn_caps(fn),
                            nblks,
                            {},
                            None,
                            {},
                            xa_air_fn_attrs(fn)
                        ),
                        nblks
                    )
                    if (al_truthy(tail(fp_r)) or al_truthy(tail(bp_r)))
                    else fn
                )
                fn2 = (xa_air_ipa_hrel_stamp_loops(fn1) if (nb > 1) else fn1)
                if al_truthy(has_rel):
                    return xa_air_opt_licm_fn(xa_air_opt_l_dom_prop_core_rel(xa_air_opt_l_sr(fn2), rseed))
                elif (al_truthy(tail(fp_r)) or al_truthy(tail(bp_r))):
                    return xa_air_opt_licm_fn(xa_air_opt_l_dom_prop_core(xa_air_opt_l_sr(fn2)))
                else:
                    return fn2

