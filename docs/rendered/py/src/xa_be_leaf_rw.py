# [Alien pure view (python) | 116 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Block record of the replay state: `(name params insts term attrs)` with insts a list.
def xa_be_leaf_rb_mk(name, params, insts, term, attrs):
    return [name, params, insts, term, attrs]

def xa_be_leaf_rb_name(b):
    return nth(0, b)

def xa_be_leaf_rb_params(b):
    return nth(1, b)

def xa_be_leaf_rb_insts(b):
    return nth(2, b)

def xa_be_leaf_rb_term(b):
    return nth(3, b)

def xa_be_leaf_rb_attrs(b):
    return nth(3, tail(b))

# Convert an instruction vector or list to a list.
def xa_be_leaf_rw_insts_list(insts, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_be_leaf_rw_insts_list(insts, al_wrap((i + 1)), n, cons(xa_air_v_inst_at(insts, i), acc))

# Collect the blocks of AIR function blocks into `(order . blkmap)`.
def xa_be_leaf_rw_blks_of(blks, b, nb, order, m):
    if (b >= nb):
        return cons(reverse(order), m)
    else:
        blk = xa_air_v_blk_at(blks, b)
        nm = xa_air_blk_name(blk)
        is_ = xa_air_blk_insts(blk)
        return xa_be_leaf_rw_blks_of(blks, al_wrap((b + 1)), nb, cons(nm, order), map_put(m, nm, xa_be_leaf_rb_mk(nm, xa_air_blk_params(blk), xa_be_leaf_rw_insts_list(is_, 0, xa_air_v_ninsts(is_), None), xa_air_blk_term(blk), xa_air_blk_attrs(blk))))

# Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors) and C return type cret.
def xa_be_leaf_rw_of_fn(fn, cps, cret):
    blks = xa_air_fn_blocks(fn)
    ob = xa_be_leaf_rw_blks_of(blks, 0, xa_air_v_nblks(blks), None, {})
    return xa_be_leaf_iv_puts(
        {},
        [
            "name",
            xa_air_fn_name(fn),
            "params",
            xa_air_fn_params(fn),
            "rets",
            xa_air_fn_rets(fn),
            "eff",
            xa_air_fn_effects(fn),
            "caps",
            xa_air_fn_caps(fn),
            "attrs",
            xa_air_fn_attrs(fn),
            "order",
            head(ob),
            "blk",
            tail(ob),
            "tags",
            xa_be_leaf_rw_init_tags(xa_air_fn_params(fn), cps, {}),
            "rp",
            {},
            "nz",
            {},
            "log",
            None,
            "an",
            None,
            "dirty",
            True,
            "cps",
            cps,
            "cret",
            cret,
            "round",
            0,
            "fresh",
            0
        ]
    )

# Initial representation tag of every parameter from its C type (Section 3.4); `raw-u64-mod`, `raw-bool`, and
# `raw-f64` are only reached through an R11 transaction, so `u64`/`i64`/`int` start tagged and bool/f64 untagged.
def xa_be_leaf_rw_init_tags(fps, cps, m):
    if ((fps is None) or (cps is None)):
        return m
    else:
        fty = xa_be_x64_param_fty(head(cps))
        return xa_be_leaf_rw_init_tags(tail(fps), tail(cps), map_put(m, xa_air_v_param_name(head(fps)), ("tagged-61-signed" if (al_equal(fty, "i64") or al_equal(fty, "int")) else ("tagged-60-unsigned" if al_equal(fty, "u64") else ("tagged-56-ptr" if al_equal(fty, "c-ptr") else ("raw-i32" if al_equal(fty, "i32") else ("raw-u32" if al_equal(fty, "u32") else ("val-bool-pending" if al_equal(fty, "bool") else ("f64-pending" if al_equal(fty, "f64") else "unsupported")))))))))

# Rebuild an AIR-L function from replay state ref (blocks numbered by position).
def xa_be_leaf_rw_to_fn(ref):
    bl = xa_be_leaf_rw_mk_blks(ref, ref.get("order"), 0, None)
    bv = xa_air_list_to_vec(bl)
    f0 = xa_air_mk_fn(
        ref.get("name"),
        ref.get("params"),
        ref.get("rets"),
        ref.get("eff"),
        ref.get("caps"),
        bv,
        None,
        None,
        None,
        ref.get("attrs")
    )
    return xa_air_opt_rebuild_fn(f0, bv)

def xa_be_leaf_rw_mk_blks(ref, names, i, acc):
    if (names is None):
        return reverse(acc)
    else:
        b = xa_be_leaf_rw_blk(ref, head(names))
        return xa_be_leaf_rw_mk_blks(ref, tail(names), al_wrap((i + 1)), cons(
            xa_air_mk_blk(
                i,
                xa_be_leaf_rb_name(b),
                xa_be_leaf_rb_params(b),
                xa_air_list_to_vec(xa_be_leaf_rb_insts(b)),
                xa_be_leaf_rb_term(b),
                xa_be_leaf_rb_attrs(b)
            ),
            acc
        ))

# Block record of name nm, or nil.
def xa_be_leaf_rw_blk(ref, nm):
    m = ref.get("blk")
    if (nm in m):
        return m.get(nm)
    else:
        return None

# Replace (or add) block record b.
def xa_be_leaf_rw_put_blk(ref, b):
    return map_put(ref, "blk", map_put(ref.get("blk"), xa_be_leaf_rb_name(b), b))

# Mark ref dirty (its cached analysis must be recomputed before the next interval proof).
def xa_be_leaf_rw_dirty(ref):
    return map_put(map_put(ref, "dirty", True), "an", None)

# Append a deletion/rewrite record to the accounting log.
def xa_be_leaf_rw_log(ref, e):
    return map_put(ref, "log", cons(e, ref.get("log")))

# The analysis of the current ref (recomputed when dirty), or 'fail. Seeds come from the current tags.
def xa_be_leaf_rw_an(ref):
    if ((not al_truthy(ref.get("dirty"))) and (not (ref.get("an") is None))):
        return cons(ref, ref.get("an"))
    else:
        an = xa_be_leaf_iv_analyze(xa_be_leaf_rw_to_fn(ref), xa_be_leaf_rw_seeds(ref, ref.get("params"), {}))
        return cons(map_put(map_put(ref, "an", an), "dirty", None), an)

# Analysis seeds of the function parameters from their current representation tags.
def xa_be_leaf_rw_seeds(ref, ps, m):
    if (ps is None):
        return m
    else:
        pn = xa_air_v_param_name(head(ps))
        tg = ref.get("tags").get(pn)
        return xa_be_leaf_rw_seeds(ref, tail(ps), map_put(m, pn, xa_be_leaf_iv_seed(tg)))

# True when operand o is `(var nm)`.
def xa_be_leaf_rw_var_p(o, nm):
    return (pairp(o) and (al_eq(head(o), sym("var")) and al_equal(nth(1, o), nm)))

# SSA name of `(var x)` operand o, else nil.
def xa_be_leaf_rw_vname(o):
    if (pairp(o) and al_eq(head(o), sym("var")) and stringp(nth(1, o))):
        return nth(1, o)
    else:
        return None

# Count reads of nm inside operand list os (block-ref and switch-arm arguments included).
def xa_be_leaf_rw_count_ops(os, nm, n):
    if (os is None):
        return n
    elif (not pairp(head(os))):
        return xa_be_leaf_rw_count_ops(tail(os), nm, n)
    elif al_truthy(xa_be_leaf_rw_var_p(head(os), nm)):
        return xa_be_leaf_rw_count_ops(tail(os), nm, al_wrap((n + 1)))
    elif al_eq(head(head(os)), sym("blk-ref")):
        return xa_be_leaf_rw_count_ops(xa_append_fast(nth(2, head(os)), tail(os)), nm, n)
    elif al_eq(head(head(os)), sym("sw-arm")):
        return xa_be_leaf_rw_count_ops(xa_append_fast(tail(tail(head(os))), tail(os)), nm, n)
    else:
        return xa_be_leaf_rw_count_ops(tail(os), nm, n)

# Number of reads of SSA name nm anywhere in ref (instructions, terminators, edge arguments).
def xa_be_leaf_rw_nuses(ref, nm):
    return xa_be_leaf_rw_nuses_blks(ref, ref.get("order"), nm, 0)

def xa_be_leaf_rw_nuses_blks(ref, names, nm, n):
    if (names is None):
        return n
    else:
        b = xa_be_leaf_rw_blk(ref, head(names))
        return xa_be_leaf_rw_nuses_blks(ref, tail(names), nm, xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(b)), nm, xa_be_leaf_rw_nuses_insts(xa_be_leaf_rb_insts(b), nm, n)))

def xa_be_leaf_rw_nuses_insts(is_, nm, n):
    if (is_ is None):
        return n
    else:
        return xa_be_leaf_rw_nuses_insts(tail(is_), nm, xa_be_leaf_rw_count_ops(xa_air_inst_args(head(is_)), nm, n))

# Use sites of nm: list of `(blkname kind inst)` with kind 'inst (inst record) or 'term (terminator).
def xa_be_leaf_rw_sites(ref, nm):
    return xa_be_leaf_rw_sites_blks(ref, ref.get("order"), nm, None)

def xa_be_leaf_rw_sites_blks(ref, names, nm, acc):
    if (names is None):
        return reverse(acc)
    else:
        b = xa_be_leaf_rw_blk(ref, head(names))
        a1 = xa_be_leaf_rw_sites_insts(head(names), xa_be_leaf_rb_insts(b), nm, acc)
        a2 = (
            cons([head(names), sym("term"), xa_be_leaf_rb_term(b)], a1)
            if (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(b)), nm, 0) > 0)
            else a1
        )
        return xa_be_leaf_rw_sites_blks(ref, tail(names), nm, a2)

def xa_be_leaf_rw_sites_insts(bn, is_, nm, acc):
    if (is_ is None):
        return acc
    elif (xa_be_leaf_rw_count_ops(xa_air_inst_args(head(is_)), nm, 0) > 0):
        return xa_be_leaf_rw_sites_insts(bn, tail(is_), nm, cons([bn, sym("inst"), head(is_)], acc))
    else:
        return xa_be_leaf_rw_sites_insts(bn, tail(is_), nm, acc)

# Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil.
def xa_be_leaf_rw_def(ref, nm):
    return xa_be_leaf_rw_def_blks(ref, ref.get("order"), nm)

def xa_be_leaf_rw_def_blks(ref, names, nm):
    if (names is None):
        return None
    else:
        b = xa_be_leaf_rw_blk(ref, head(names))
        i = xa_be_leaf_rw_def_insts(xa_be_leaf_rb_insts(b), nm)
        if (not (i is None)):
            return cons(head(names), i)
        elif al_truthy(xa_be_x64_leaf_in_p(nm, xa_be_x64_leaf_names(xa_be_leaf_rb_params(b), None))):
            return cons(head(names), sym("param"))
        else:
            return xa_be_leaf_rw_def_blks(ref, tail(names), nm)

def xa_be_leaf_rw_def_insts(is_, nm):
    if (is_ is None):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(nm, xa_be_x64_leaf_names(xa_air_inst_dsts(head(is_)), None))):
        return head(is_)
    else:
        return xa_be_leaf_rw_def_insts(tail(is_), nm)

# Defining instruction of nm or nil.
def xa_be_leaf_rw_dinst(ref, nm):
    d = xa_be_leaf_rw_def(ref, nm)
    if (pairp(d) and (not al_eq(tail(d), sym("param")))):
        return tail(d)
    else:
        return None

# Opcode string of instruction ins.
def xa_be_leaf_rw_op(ins):
    return str(xa_air_inst_op(ins))

# First destination name of ins, or nil.
def xa_be_leaf_rw_d0(ins):
    ds = xa_air_inst_dsts(ins)
    if pairp(ds):
        return xa_air_v_dst_name(head(ds))
    else:
        return None

# First destination type string of ins, or "".
def xa_be_leaf_rw_dty(ins):
    ds = xa_air_inst_dsts(ins)
    if pairp(ds):
        return str(xa_air_v_dst_type(head(ds)))
    else:
        return ""

# Substitute operand o for every read of nm inside operand list os.
def xa_be_leaf_rw_subst_ops(os, nm, o):
    return xa_be_leaf_rw_subst_ops_acc(os, nm, o, None)

def xa_be_leaf_rw_subst_ops_acc(os, nm, o, acc):
    if (os is None):
        return reverse(acc)
    elif (not pairp(head(os))):
        return xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(head(os), acc))
    elif al_truthy(xa_be_leaf_rw_var_p(head(os), nm)):
        return xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(o, acc))
    elif al_eq(head(head(os)), sym("blk-ref")):
        return xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(
            [sym("blk-ref"), nth(1, head(os)), xa_be_leaf_rw_subst_flat(nth(2, head(os)), nm, o, None)],
            acc
        ))
    elif al_eq(head(head(os)), sym("sw-arm")):
        return xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(
            cons(sym("sw-arm"), cons(nth(1, head(os)), xa_be_leaf_rw_subst_ops(tail(tail(head(os))), nm, o))),
            acc
        ))
    else:
        return xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(head(os), acc))

# Substitute o for `(var nm)` in a flat operand list (block-reference arguments).
def xa_be_leaf_rw_subst_flat(os, nm, o, acc):
    if (os is None):
        return reverse(acc)
    elif al_truthy(xa_be_leaf_rw_var_p(head(os), nm)):
        return xa_be_leaf_rw_subst_flat(tail(os), nm, o, cons(o, acc))
    else:
        return xa_be_leaf_rw_subst_flat(tail(os), nm, o, cons(head(os), acc))

# Instruction ins with its operands rewritten by `(xa-be-leaf-rw-subst-ops args nm o)` (the identical record when
# it does not read nm, so instruction identity survives unrelated substitutions).
def xa_be_leaf_rw_subst_inst(ins, nm, o):
    if al_num_eq(xa_be_leaf_rw_count_ops(xa_air_inst_args(ins), nm, 0), 0):
        return ins
    else:
        return xa_be_leaf_rw_subst_inst1(ins, nm, o)

def xa_be_leaf_rw_subst_inst1(ins, nm, o):
    return xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        xa_be_leaf_rw_subst_ops(xa_air_inst_args(ins), nm, o),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
    )

# Terminator tm with operands rewritten (identical when it does not read nm).
def xa_be_leaf_rw_subst_term(tm, nm, o):
    if al_num_eq(xa_be_leaf_rw_count_ops(xa_air_term_args(tm), nm, 0), 0):
        return tm
    else:
        return xa_be_leaf_rw_subst_term1(tm, nm, o)

def xa_be_leaf_rw_subst_term1(tm, nm, o):
    return xa_air_mk_term(
        xa_air_term_op(tm),
        xa_be_leaf_rw_subst_ops(xa_air_term_args(tm), nm, o),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
    )

# Replace every read of nm in ref by operand o.
def xa_be_leaf_rw_subst(ref, nm, o):
    return xa_be_leaf_rw_subst_blks(ref, ref.get("order"), nm, o)

def xa_be_leaf_rw_subst_blks(ref, names, nm, o):
    if (names is None):
        return ref
    else:
        b = xa_be_leaf_rw_blk(ref, head(names))
        return xa_be_leaf_rw_subst_blks(xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(xa_be_leaf_rb_name(b), xa_be_leaf_rb_params(b), xa_be_leaf_rw_subst_is(xa_be_leaf_rb_insts(b), nm, o, None), xa_be_leaf_rw_subst_term(xa_be_leaf_rb_term(b), nm, o), xa_be_leaf_rb_attrs(b))), tail(names), nm, o)

def xa_be_leaf_rw_subst_is(is_, nm, o, acc):
    if (is_ is None):
        return reverse(acc)
    else:
        return xa_be_leaf_rw_subst_is(tail(is_), nm, o, cons(xa_be_leaf_rw_subst_inst(head(is_), nm, o), acc))

# Delete the instruction defining nm (logged as `(rule blk dst op)`), wherever it is.
def xa_be_leaf_rw_del_def(ref, nm, rule):
    d = xa_be_leaf_rw_def(ref, nm)
    if ((d is None) or al_eq(tail(d), sym("param"))):
        return ref
    else:
        b = xa_be_leaf_rw_blk(ref, head(d))
        return xa_be_leaf_rw_log(xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(xa_be_leaf_rb_name(b), xa_be_leaf_rb_params(b), xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(b), tail(d), None), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))), [rule, head(d), nm, xa_be_leaf_rw_op(tail(d))])

def xa_be_leaf_rw_rm_inst(is_, ins, acc):
    if (is_ is None):
        return reverse(acc)
    elif al_eq(head(is_), ins):
        return xa_append_fast(reverse(acc), tail(is_))
    else:
        return xa_be_leaf_rw_rm_inst(tail(is_), ins, cons(head(is_), acc))

# Replace instruction old (by identity) with new in ref.
def xa_be_leaf_rw_repl_inst(ref, bn, old, new):
    b = xa_be_leaf_rw_blk(ref, bn)
    return xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), xa_be_leaf_rw_repl_is(xa_be_leaf_rb_insts(b), old, new, None), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b)))

def xa_be_leaf_rw_repl_is(is_, old, new, acc):
    if (is_ is None):
        return reverse(acc)
    elif al_eq(head(is_), old):
        return xa_append_fast(reverse(cons(new, acc)), tail(is_))
    else:
        return xa_be_leaf_rw_repl_is(tail(is_), old, new, cons(head(is_), acc))

# Replace instruction old (by identity) with a list of instructions news in block bn of ref.
def xa_be_leaf_rw_repl_inst_many(ref, bn, old, news):
    b = xa_be_leaf_rw_blk(ref, bn)
    return xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), xa_be_leaf_rw_repl_is_many(xa_be_leaf_rb_insts(b), old, news, None), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b)))

def xa_be_leaf_rw_repl_is_many(is_, old, news, acc):
    if (is_ is None):
        return reverse(acc)
    elif al_eq(head(is_), old):
        return xa_rev_prepend(acc, xa_append_fast(news, tail(is_)))
    else:
        return xa_be_leaf_rw_repl_is_many(tail(is_), old, news, cons(head(is_), acc))

# Replace the terminator of block bn.
def xa_be_leaf_rw_set_term(ref, bn, tm):
    b = xa_be_leaf_rw_blk(ref, bn)
    return xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), xa_be_leaf_rb_insts(b), tm, xa_be_leaf_rb_attrs(b)))

# Every reference `(pblk slot args)` to block nm from the terminators of ref, in block order.
def xa_be_leaf_rw_refs_to(ref, nm):
    return xa_be_leaf_rw_refs_to_blks(ref, ref.get("order"), nm, None)

def xa_be_leaf_rw_refs_to_blks(ref, names, nm, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_be_leaf_rw_refs_to_blks(ref, tail(names), nm, xa_be_leaf_rw_refs_match(head(names), xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(names)))), nm, acc))

def xa_be_leaf_rw_refs_match(pb, rs, nm, acc):
    if (rs is None):
        return acc
    elif al_equal(nth(1, head(rs)), nm):
        return xa_be_leaf_rw_refs_match(pb, tail(rs), nm, cons([pb, nth(0, head(rs)), nth(2, head(rs))], acc))
    else:
        return xa_be_leaf_rw_refs_match(pb, tail(rs), nm, acc)

# True when block attrs carry `cold`.
def xa_be_leaf_rw_cold_p(b):
    return xa_air_v_has_attr_p(xa_be_leaf_rb_attrs(b), "cold")

# Terminator opcode string of block b.
def xa_be_leaf_rw_top(b):
    return str(xa_air_term_op(xa_be_leaf_rb_term(b)))

# Fresh SSA/block name derived from base that is unused in ref; returns `(name . ref)`.
def xa_be_leaf_rw_fresh(ref, base):
    k = ref.get("fresh")
    nm = (base + "__lf" + str(k))
    if (al_truthy(xa_be_leaf_rw_blk(ref, nm)) or
        al_truthy(xa_be_leaf_rw_def(ref, nm)) or
        (xa_be_leaf_rw_nuses(ref, nm) > 0)):
        return xa_be_leaf_rw_fresh(map_put(ref, "fresh", al_wrap((k + 1))), base)
    else:
        return cons(nm, map_put(ref, "fresh", al_wrap((k + 1))))

# Retarget slot `slot` of the terminator of block pb to block name tgt (keeping its arguments).
def xa_be_leaf_rw_retarget(ref, pb, slot, tgt):
    tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, pb))
    op = str(xa_air_term_op(tm))
    ta = xa_air_term_args(tm)
    return xa_be_leaf_rw_set_term(ref, pb, xa_air_mk_term(
        xa_air_term_op(tm),
        ([xa_be_leaf_rw_rename_bref(head(ta), tgt)] if al_equal(op, "jump") else ([
            head(ta),
            (xa_be_leaf_rw_rename_bref(nth(1, ta), tgt) if al_num_eq(slot, 1) else nth(1, ta)),
            (xa_be_leaf_rw_rename_bref(nth(2, ta), tgt) if al_num_eq(slot, 2) else nth(2, ta))
        ] if al_equal(op, "br") else cons(head(ta), xa_be_leaf_rw_retarget_sw(tail(ta), 3, slot, tgt)))),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
    ))

def xa_be_leaf_rw_rename_bref(r, tgt):
    return [sym("blk-ref"), tgt, nth(2, r)]

def xa_be_leaf_rw_retarget_sw(os, k, slot, tgt):
    return xa_be_leaf_rw_retarget_sw_acc(os, k, slot, tgt, None)

def xa_be_leaf_rw_retarget_sw_acc(os, k, slot, tgt, acc):
    if (os is None):
        return reverse(acc)
    elif (pairp(head(os)) and al_eq(head(head(os)), sym("blk-ref"))):
        return xa_be_leaf_rw_retarget_sw_acc(tail(os), al_wrap((k + 1)), slot, tgt, cons((xa_be_leaf_rw_rename_bref(head(os), tgt) if al_num_eq(k, slot) else head(os)), acc))
    elif (pairp(head(os)) and al_eq(head(head(os)), sym("sw-arm"))):
        return xa_be_leaf_rw_retarget_sw_acc(tail(os), al_wrap((k + 1)), slot, tgt, cons(
            (
                [sym("sw-arm"), nth(1, head(os)), xa_be_leaf_rw_rename_bref(nth(2, head(os)), tgt)]
                if al_num_eq(k, slot)
                else head(os)
            ),
            acc
        ))
    else:
        return xa_be_leaf_rw_retarget_sw_acc(tail(os), k, slot, tgt, cons(head(os), acc))

# Remove every block not reachable from entry in the current ref structurally (logged as `('prune blk)`).
def xa_be_leaf_rw_prune(ref):
    seen = xa_be_leaf_rw_reach(ref, [head(ref.get("order"))], {})
    dead = xa_be_leaf_rw_unseen(ref.get("order"), seen, None)
    return xa_be_leaf_rw_rm_blks(ref, dead)

def xa_be_leaf_rw_reach(ref, wl, seen):
    if (wl is None):
        return seen
    elif (head(wl) in seen):
        return xa_be_leaf_rw_reach(ref, tail(wl), seen)
    else:
        return xa_be_leaf_rw_reach(ref, xa_be_leaf_rw_ref_names(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(wl)))), tail(wl)), map_put(seen, head(wl), True))

def xa_be_leaf_rw_ref_names(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_rw_ref_names(tail(rs), cons(nth(1, head(rs)), acc))

def xa_be_leaf_rw_unseen(names, seen, acc):
    if (names is None):
        return reverse(acc)
    elif (head(names) in seen):
        return xa_be_leaf_rw_unseen(tail(names), seen, acc)
    else:
        return xa_be_leaf_rw_unseen(tail(names), seen, cons(head(names), acc))

def xa_be_leaf_rw_rm_blks(ref, dead):
    if (dead is None):
        return ref
    else:
        return xa_be_leaf_rw_rm_blks(xa_be_leaf_rw_log(map_put(map_put(ref, "order", xa_be_leaf_rw_list_rm(ref.get("order"), head(dead))), "blk", xa_be_leaf_rw_map_rm(ref.get("blk"), head(dead))), [sym("prune"), head(dead)]), tail(dead))

def xa_be_leaf_rw_list_rm(xs, x):
    return xa_be_leaf_rw_list_rm_acc(xs, x, None)

def xa_be_leaf_rw_list_rm_acc(xs, x, acc):
    if (xs is None):
        return reverse(acc)
    elif al_equal(head(xs), x):
        return xa_rev_prepend(acc, tail(xs))
    else:
        return xa_be_leaf_rw_list_rm_acc(tail(xs), x, cons(head(xs), acc))

def xa_be_leaf_rw_map_rm(m, k):
    return xa_be_leaf_rw_map_rm_ks(m, map_keys(m), k, {})

def xa_be_leaf_rw_map_rm_ks(m, ks, k, acc):
    if (ks is None):
        return acc
    elif al_equal(head(ks), k):
        return xa_be_leaf_rw_map_rm_ks(m, tail(ks), k, acc)
    else:
        return xa_be_leaf_rw_map_rm_ks(m, tail(ks), k, map_put(acc, head(ks), m.get(head(ks))))

# Positive whitelist PRE_OPS (Section 3.5); every other opcode is NON_PRE.
def xa_be_leaf_rw_pre_op_p(op):
    return xa_be_x64_leaf_in_p(
        op,
        [
            "h.refine",
            "l.val.bits",
            "l.fix.word",
            "l.add",
            "l.sub",
            "l.mul",
            "l.and",
            "l.or",
            "l.xor",
            "l.not",
            "l.neg",
            "l.shl",
            "l.shr",
            "l.sar",
            "l.rotr32",
            "l.bswap",
            "l.clz",
            "l.ctz",
            "l.umulh",
            "l.mulh",
            "l.add.c",
            "l.sub.c",
            "l.add.ovf",
            "l.sub.ovf",
            "l.mul.ovf",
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
            "l.sext",
            "l.zext",
            "l.trunc",
            "l.select",
            "l.i64.to.ptr"
        ]
    )

# True when instruction ins is in PRE_OPS: `h.const` only for an in-range `imm-i` (signed 61-bit) or `imm-nil`
# (NEVER `imm-data`, an out-of-range BigInt, or an uncanonicalized `imm-t`).
def xa_be_leaf_rw_pre_inst_p(ins):
    op = xa_be_leaf_rw_op(ins)
    a = xa_air_inst_args(ins)
    if al_equal(op, "h.const"):
        return (
            (
                al_or(
                    (xa_be_leaf_iv_fix_p(nth(1, head(a))) if al_eq(head(head(a)), sym("imm-i")) else None),
                    lambda: al_eq(head(head(a)), sym("imm-nil"))
                )
                if pairp(head(a))
                else None
            )
            if pairp(a)
            else None
        )
    else:
        return xa_be_leaf_rw_pre_op_p(op)

# True when block b contains a NON_PRE instruction.
def xa_be_leaf_rw_nonpre_blk_p(b):
    return xa_be_leaf_rw_any_nonpre_p(xa_be_leaf_rb_insts(b))

def xa_be_leaf_rw_any_nonpre_p(is_):
    if (is_ is None):
        return None
    elif (not al_truthy(xa_be_leaf_rw_pre_inst_p(head(is_)))):
        return True
    else:
        return xa_be_leaf_rw_any_nonpre_p(tail(is_))

# `touched-effect[b]` for every block: OR over ALL incoming edges of `touched-effect-out[pred]`, the entry block
# receiving ONE synthetic `false` edge (the C call); real backedges into entry are ordinary edges. Returns a map
# name -> t for every touched block.
def xa_be_leaf_rw_touched(ref):
    return xa_be_leaf_rw_touched_fix(ref, {}, al_wrap((al_wrap((2 * xa_list_len(ref.get("order")))) + 2)))

def xa_be_leaf_rw_touched_fix(ref, tm, fuel):
    r = xa_be_leaf_rw_touched_pass(ref, ref.get("order"), tm, None)
    if ((not al_truthy(tail(r))) or (fuel <= 0)):
        return head(r)
    else:
        return xa_be_leaf_rw_touched_fix(ref, head(r), al_wrap((fuel - 1)))

def xa_be_leaf_rw_touched_pass(ref, names, tm, chg):
    if (names is None):
        return cons(tm, chg)
    else:
        b = xa_be_leaf_rw_blk(ref, head(names))
        out = (True if (head(names) in tm) else xa_be_leaf_rw_nonpre_blk_p(b))
        tm1 = (
            xa_be_leaf_rw_mark_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), tm)
            if al_truthy(out)
            else tm
        )
        return xa_be_leaf_rw_touched_pass(ref, tail(names), tm1, (chg if al_truthy(chg) else al_bool((not al_num_eq(al_len(tm1), al_len(tm))))))

def xa_be_leaf_rw_mark_succs(rs, tm):
    if (rs is None):
        return tm
    else:
        return xa_be_leaf_rw_mark_succs(tail(rs), map_put(tm, nth(1, head(rs)), True))

# True when a `(trap "leaf_bail")` terminator tm is in its canonical form (kind operand only, no extra operands).
def xa_be_leaf_rw_bail_term_p(tm):
    return (
        al_equal(str(xa_air_term_op(tm)), "trap") and
        (
            al_equal(xa_air_v_trap_kind_norm(head(xa_air_term_args(tm))), "leaf_bail") and
            al_bool((tail(xa_air_term_args(tm)) is None))
        )
    )

# The canonical bailout terminator.
def xa_be_leaf_rw_bail_term():
    return xa_air_mk_term("trap", [[sym("imm-str"), "leaf_bail"]], None, None)

# Rename every destination and block parameter of block b with suffix sfx, returning the renamed block.
def xa_be_leaf_rw_rename_blk(b, sfx):
    names = xa_append_fast(
        xa_be_x64_leaf_names(xa_be_leaf_rb_params(b), None),
        xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(b), None)
    )
    b1 = xa_be_leaf_rb_mk((xa_be_leaf_rb_name(b) + sfx), xa_be_leaf_rw_rename_ps(xa_be_leaf_rb_params(b), sfx), xa_be_leaf_rw_rename_is(xa_be_leaf_rb_insts(b), sfx), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))
    return xa_be_leaf_rw_rename_uses(b1, names, sfx)

def xa_be_leaf_rw_blk_dsts(is_, acc):
    if (is_ is None):
        return reverse(acc)
    else:
        return xa_be_leaf_rw_blk_dsts(tail(is_), xa_rev_prepend(xa_be_x64_leaf_names(xa_air_inst_dsts(head(is_)), None), acc))

def xa_be_leaf_rw_rename_ps(ps, sfx):
    return xa_be_leaf_rw_rename_ps_acc(ps, sfx, None)

def xa_be_leaf_rw_rename_ps_acc(ps, sfx, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_be_leaf_rw_rename_ps_acc(tail(ps), sfx, cons(cons((head(head(ps)) + sfx), tail(head(ps))), acc))

def xa_be_leaf_rw_rename_is(is_, sfx):
    return xa_be_leaf_rw_rename_is_acc(is_, sfx, None)

def xa_be_leaf_rw_rename_is_acc(is_, sfx, acc):
    if (is_ is None):
        return reverse(acc)
    else:
        return xa_be_leaf_rw_rename_is_acc(tail(is_), sfx, cons(
            xa_air_mk_inst(
                xa_be_leaf_rw_rename_ps(xa_air_inst_dsts(head(is_)), sfx),
                xa_air_inst_op(head(is_)),
                xa_air_inst_args(head(is_)),
                xa_air_inst_facts(head(is_)),
                xa_air_inst_src(head(is_)),
                xa_air_inst_attrs(head(is_))
            ),
            acc
        ))

def xa_be_leaf_rw_rename_uses(b, names, sfx):
    if (names is None):
        return b
    else:
        o = [sym("var"), (head(names) + sfx)]
        return xa_be_leaf_rw_rename_uses(xa_be_leaf_rb_mk(xa_be_leaf_rb_name(b), xa_be_leaf_rb_params(b), xa_be_leaf_rw_subst_is(xa_be_leaf_rb_insts(b), head(names), o, None), xa_be_leaf_rw_subst_term(xa_be_leaf_rb_term(b), head(names), o), xa_be_leaf_rb_attrs(b)), tail(names), sfx)

# True when no value defined in block b (parameter or destination) is read outside b.
def xa_be_leaf_rw_local_defs_p(ref, b):
    return xa_be_leaf_rw_local_names_p(ref, xa_be_leaf_rb_name(b), xa_append_fast(
        xa_be_x64_leaf_names(xa_be_leaf_rb_params(b), None),
        xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(b), None)
    ))

def xa_be_leaf_rw_local_names_p(ref, bn, names):
    if (names is None):
        return True
    elif al_truthy(xa_be_leaf_rw_sites_all_in_p(xa_be_leaf_rw_sites(ref, head(names)), bn)):
        return xa_be_leaf_rw_local_names_p(ref, bn, tail(names))
    else:
        return None

def xa_be_leaf_rw_sites_all_in_p(ss, bn):
    if (ss is None):
        return True
    elif al_equal(nth(0, head(ss)), bn):
        return xa_be_leaf_rw_sites_all_in_p(tail(ss), bn)
    else:
        return None

# (R0) Split a shared `("cold")` block bn with multiple incoming references into one private copy per reference,
# each repeating the original body exactly (SSA names suffixed `__e<k>`), placed at bn's position.
def xa_be_leaf_rw_r0(ref, bn):
    b = xa_be_leaf_rw_blk(ref, bn)
    rs = (xa_be_leaf_rw_refs_to(ref, bn) if al_truthy(b) else None)
    if ((b is None) or
        (not al_truthy(xa_be_leaf_rw_cold_p(b))) or
        (xa_list_len(rs) < 2) or
        al_equal(bn, head(ref.get("order"))) or
        (not al_truthy(xa_be_leaf_rw_local_defs_p(ref, b)))):
        return sym("fail")
    else:
        return xa_be_leaf_rw_r0_copies(ref, b, rs, 0, None)

def xa_be_leaf_rw_r0_copies(ref, b, rs, k, names):
    if (rs is None):
        ord = xa_be_leaf_rw_splice(ref.get("order"), xa_be_leaf_rb_name(b), reverse(names))
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(map_put(map_put(ref, "order", ord), "blk", xa_be_leaf_rw_map_rm(ref.get("blk"), xa_be_leaf_rb_name(b))), [sym("r0"), xa_be_leaf_rb_name(b), reverse(names)]))
    else:
        sfx = ("__e" + str(k))
        c = xa_be_leaf_rw_rename_blk(b, sfx)
        if al_truthy(xa_be_leaf_rw_blk(ref, xa_be_leaf_rb_name(c))):
            return sym("fail")
        else:
            return xa_be_leaf_rw_r0_copies(xa_be_leaf_rw_retarget(xa_be_leaf_rw_put_blk(ref, c), nth(0, head(rs)), nth(1, head(rs)), xa_be_leaf_rb_name(c)), b, tail(rs), al_wrap((k + 1)), cons(xa_be_leaf_rb_name(c), names))

def xa_be_leaf_rw_splice(order, bn, names):
    return xa_be_leaf_rw_splice_acc(order, bn, names, None)

def xa_be_leaf_rw_splice_acc(order, bn, names, acc):
    if (order is None):
        return reverse(acc)
    elif al_equal(head(order), bn):
        return xa_rev_prepend(acc, xa_append_fast(names, tail(order)))
    else:
        return xa_be_leaf_rw_splice_acc(tail(order), bn, names, cons(head(order), acc))

# (R1) Fold the `br` of block bn to a `jump` on a b1 proved constant in the post-fixpoint of the CURRENT ref, then
# remove every block unreachable after the fold (prove before prune: the decision is computed before any removal).
def xa_be_leaf_rw_r1(ref, bn):
    ra = xa_be_leaf_rw_an(ref)
    ref1 = head(ra)
    an = tail(ra)
    b = xa_be_leaf_rw_blk(ref1, bn)
    bi = (None if (al_eq(an, sym("fail")) or (b is None)) else xa_be_leaf_iv_bidx(an, bn))
    d = (
        xa_be_leaf_iv_decision(an, bi)
        if (al_truthy(bi) and al_equal(xa_be_leaf_rw_top(b), "br"))
        else None
    )
    if (d is None):
        return sym("fail")
    else:
        ta = xa_air_term_args(xa_be_leaf_rb_term(b))
        keep = (nth(1, ta) if al_eq(d, sym("true")) else nth(2, ta))
        tm = xa_air_mk_term(
            "jump",
            [keep],
            xa_air_term_src(xa_be_leaf_rb_term(b)),
            xa_air_term_attrs(xa_be_leaf_rb_term(b))
        )
        return xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_set_term(ref1, bn, tm), [sym("r1"), bn, d]))

# (R2) Invariant I1 sandbox fold at the `br` of block bn: ONLY `(l.tc.load i64 sandbox) == 2 -> false` and
# `!= 2 -> true` (never `== 0`, `== 3`, or a bare value use), deleting the compare and, when its only use was that
# compare, the then-dead `l.tc.load`.
def xa_be_leaf_rw_r2(ref, bn):
    b = xa_be_leaf_rw_blk(ref, bn)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(b))
        if (al_truthy(b) and al_equal(xa_be_leaf_rw_top(b), "br"))
        else None
    )
    cn = (xa_be_leaf_rw_vname(head(ta)) if al_truthy(ta) else None)
    ci = (xa_be_leaf_rw_dinst(ref, cn) if al_truthy(cn) else None)
    cop = (xa_be_leaf_rw_op(ci) if al_truthy(ci) else "")
    tn = (xa_be_leaf_rw_sb_operand(ref, ci) if al_truthy(ci) else None)
    if ((tn is None) or
        (not (al_equal(cop, "l.eq") or al_equal(cop, "l.ne"))) or
        (not al_num_eq(xa_be_leaf_rw_nuses(ref, cn), 1))):
        return sym("fail")
    else:
        keep = (nth(2, ta) if al_equal(cop, "l.eq") else nth(1, ta))
        r1 = xa_be_leaf_rw_set_term(ref, bn, xa_air_mk_term("jump", [keep], xa_air_term_src(xa_be_leaf_rb_term(b)), None))
        r2 = xa_be_leaf_rw_del_def(r1, cn, sym("r2"))
        r3 = (xa_be_leaf_rw_del_def(r2, tn, sym("r2")) if al_num_eq(xa_be_leaf_rw_nuses(r2, tn), 0) else r2)
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_prune(xa_be_leaf_rw_log(r3, [sym("r2"), bn])))

# (R2z) Invariant I1 sandbox fold on a zext'd compare `z = (l.zext i64 (l.eq|l.ne (l.tc.load i64 sandbox) 2))`
# (emitted by `-O2` loop versioning): `== 2 -> 0`, `!= 2 -> 1`, deleting z, the compare, and the then-dead `l.tc.load`.
def xa_be_leaf_rw_r2z(ref, zn):
    zi = xa_be_leaf_rw_dop(ref, zn, "l.zext")
    zas = (xa_air_inst_args(zi) if al_truthy(zi) else None)
    cn = (
        xa_be_leaf_rw_vname(nth(1, zas))
        if (al_truthy(zi) and
            al_equal(xa_be_leaf_rw_dty(zi), "i64") and
            al_num_eq(xa_list_len(zas), 2) and
            pairp(head(zas)) and
            al_eq(head(head(zas)), sym("imm-type")) and
            al_equal(str(nth(1, head(zas))), "i64"))
        else None
    )
    ci = (xa_be_leaf_rw_dinst(ref, cn) if al_truthy(cn) else None)
    cop = (xa_be_leaf_rw_op(ci) if al_truthy(ci) else "")
    tn = (xa_be_leaf_rw_sb_operand(ref, ci) if al_truthy(ci) else None)
    if ((tn is None) or
        (not (al_equal(cop, "l.eq") or al_equal(cop, "l.ne"))) or
        (not al_num_eq(xa_be_leaf_rw_nuses(ref, cn), 1))):
        return sym("fail")
    else:
        imm = [sym("imm-i"), (0 if al_equal(cop, "l.eq") else 1)]
        r1 = xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref, zn, imm), zn, sym("r2"))
        r2 = xa_be_leaf_rw_del_def(r1, cn, sym("r2"))
        r3 = (xa_be_leaf_rw_del_def(r2, tn, sym("r2")) if al_num_eq(xa_be_leaf_rw_nuses(r2, tn), 0) else r2)
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, [sym("r2z"), zn]))

# Name of the `(l.tc.load (type i64) (sym sandbox))` operand of compare ci against the immediate 2, else nil.
def xa_be_leaf_rw_sb_operand(ref, ci):
    as_ = xa_air_inst_args(ci)
    a = (head(as_) if pairp(as_) else None)
    b = (nth(1, as_) if (pairp(as_) and pairp(tail(as_))) else None)
    vn = (xa_be_leaf_rw_vname(a) if (al_truthy(xa_be_leaf_rw_vname(a)) and al_equal(b, [sym("imm-i"), 2])) else (xa_be_leaf_rw_vname(b) if (al_truthy(xa_be_leaf_rw_vname(b)) and al_equal(a, [sym("imm-i"), 2])) else None))
    ti = (xa_be_leaf_rw_dinst(ref, vn) if al_truthy(vn) else None)
    if (al_truthy(ti) and
        al_equal(xa_be_leaf_rw_op(ti), "l.tc.load") and
        al_truthy(xa_be_leaf_rw_sb_load_p(ti))):
        return vn
    else:
        return None

def xa_be_leaf_rw_sb_load_p(ti):
    as_ = xa_air_inst_args(ti)
    return (
        al_equal(xa_be_leaf_rw_dty(ti), "i64") and
        (
            al_bool(al_num_eq(xa_list_len(as_), 2)) and
            (
                pairp(head(as_)) and
                (
                    al_eq(head(head(as_)), sym("imm-type")) and
                    (
                        al_equal(str(nth(1, head(as_))), "i64") and
                        (
                            pairp(nth(1, as_)) and
                            (al_eq(head(nth(1, as_)), sym("imm-sym")) and al_equal(str(nth(1, nth(1, as_))), "sandbox"))
                        )
                    )
                )
            )
        )
    )

# Positive purity whitelist (Sol R1 A2): the ONLY opcodes R10 and the transaction sweeps may delete once dead, and the
# only ones the Section 3.4 (b) effect trace omits. An opcode is pure only when it is listed here AND the AIR operation
# table (`xa-air-op-info`) gives it a zero effect mask, so an opcode whose AIR semantics allocate, read, write, trap,
# divide or synchronize (`l.xadd`, `l.cas`, `l.alloc.fill`, `l.sys`, `l.fence`, ...) and every unknown or future opcode
# is effectful. FP ops (status flags), `l.cvt.*` and `l.bitcast` stay effectful by design although their mask is 0.
def xa_be_leaf_rw_pure_op_p(op):
    return (
        (lambda oi: (pairp(oi) and al_equal(nth(4, oi), 0)))(xa_air_op_info(op))
        if al_truthy(xa_be_x64_leaf_in_p(
            op,
            [
                "h.const",
                "h.refine",
                "l.val.bits",
                "l.fix.word",
                "l.tag",
                "l.add",
                "l.sub",
                "l.mul",
                "l.and",
                "l.or",
                "l.xor",
                "l.not",
                "l.neg",
                "l.shl",
                "l.shr",
                "l.sar",
                "l.rotr32",
                "l.bswap",
                "l.clz",
                "l.ctz",
                "l.popcnt",
                "l.umulh",
                "l.mulh",
                "l.add.c",
                "l.sub.c",
                "l.add.ovf",
                "l.sub.ovf",
                "l.mul.ovf",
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
                "l.sext",
                "l.zext",
                "l.trunc",
                "l.select",
                "l.i64.to.ptr"
            ]
        ))
        else None
    )

# Conservative effect classifier of the independent replay effect accounting (Section 3.4 (b)): every opcode outside
# the purity whitelist is traced (allocation, memory, TC, calls, divisions, FP, atomics, syscalls, unknown ops).
def xa_be_leaf_rw_effect_op_p(op):
    return al_bool((not al_truthy(xa_be_leaf_rw_pure_op_p(op))))

# True when ins is a pure instruction R10 may delete once dead (never an effect-traced op or a trap).
def xa_be_leaf_rw_pure_p(ins):
    return xa_be_leaf_rw_pure_op_p(xa_be_leaf_rw_op(ins))

# (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use.
def xa_be_leaf_rw_r10(ref, nm):
    ins = xa_be_leaf_rw_dinst(ref, nm)
    if ((ins is None) or
        (not al_truthy(xa_be_leaf_rw_pure_p(ins))) or
        (not al_truthy(xa_be_leaf_rw_all_dead_p(ref, xa_be_x64_leaf_names(xa_air_inst_dsts(ins), None))))):
        return sym("fail")
    else:
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_del_def(ref, nm, sym("r10")))

def xa_be_leaf_rw_all_dead_p(ref, ns):
    if (ns is None):
        return True
    elif al_num_eq(xa_be_leaf_rw_nuses(ref, head(ns)), 0):
        return xa_be_leaf_rw_all_dead_p(ref, tail(ns))
    else:
        return None

# (R10) Prune the unused parameter at index j of non-entry block bn together with the matching argument of EVERY
# incoming CFG reference (every jump, both br targets, every switch target).
def xa_be_leaf_rw_r10p(ref, bn, j):
    b = xa_be_leaf_rw_blk(ref, bn)
    ps = (xa_be_leaf_rb_params(b) if al_truthy(b) else None)
    pn = (xa_air_v_param_name(nth(j, ps)) if (al_truthy(ps) and (j < xa_list_len(ps))) else None)
    if ((pn is None) or
        al_equal(bn, head(ref.get("order"))) or
        (not al_num_eq(xa_be_leaf_rw_nuses(ref, pn), 0))):
        return sym("fail")
    else:
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(xa_be_leaf_rw_drop_arg_refs(xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(bn, xa_be_leaf_rw_drop_nth(ps, j), xa_be_leaf_rb_insts(b), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))), ref.get("order"), bn, j), [sym("r10p"), bn, pn]))

def xa_be_leaf_rw_drop_nth(xs, j):
    return xa_be_leaf_rw_drop_nth_acc(xs, j, None)

def xa_be_leaf_rw_drop_nth_acc(xs, j, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(j, 0):
        return xa_rev_prepend(acc, tail(xs))
    else:
        return xa_be_leaf_rw_drop_nth_acc(tail(xs), al_wrap((j - 1)), cons(head(xs), acc))

def xa_be_leaf_rw_drop_arg_refs(ref, names, bn, j):
    if (names is None):
        return ref
    else:
        tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(names)))
        return xa_be_leaf_rw_drop_arg_refs(xa_be_leaf_rw_set_term(ref, head(names), xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_rw_drop_arg_ops(xa_air_term_args(tm), bn, j),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )), tail(names), bn, j)

def xa_be_leaf_rw_drop_arg_ops(os, bn, j):
    return xa_be_leaf_rw_drop_arg_acc(os, bn, j, None)

def xa_be_leaf_rw_drop_arg_acc(os, bn, j, acc):
    if (os is None):
        return reverse(acc)
    elif (pairp(head(os)) and al_eq(head(head(os)), sym("blk-ref")) and al_equal(nth(1, head(os)), bn)):
        return xa_be_leaf_rw_drop_arg_acc(tail(os), bn, j, cons([sym("blk-ref"), bn, xa_be_leaf_rw_drop_nth(nth(2, head(os)), j)], acc))
    elif (pairp(head(os)) and
        al_eq(head(head(os)), sym("sw-arm")) and
        pairp(nth(2, head(os))) and
        al_equal(nth(1, nth(2, head(os))), bn)):
        return xa_be_leaf_rw_drop_arg_acc(tail(os), bn, j, cons(
            [
                sym("sw-arm"),
                nth(1, head(os)),
                [sym("blk-ref"), bn, xa_be_leaf_rw_drop_nth(nth(2, nth(2, head(os))), j)]
            ],
            acc
        ))
    else:
        return xa_be_leaf_rw_drop_arg_acc(tail(os), bn, j, cons(head(os), acc))

# R8 footprint (Theorem 2 dead cold-boxing, Sol R1 A3, Sol R2-M1; Sections 3.4-3.5), checked over the WHOLE block:
# only PRE_OPS instructions and dead boxing (a fresh `l.alloc`, an `l.store` whose DESTINATION operand is such a box and
# whose type, offset and value operands name no box, an `l.tag` of a box) precede the single slow `call.rt`, which MUST
# be the block's LAST instruction, immediately before its `ret` / `jump` / `br` / `trap` terminator: no instruction,
# not even a pure one, follows the call. A block without a call must end in `trap`. Every box and tagged box stays
# private: read only by instructions of the block (its stores as their destination, its tag, the terminal call), never
# by a terminator or another block. Returns t or nil.
def xa_be_leaf_rw_r8_body_ok_p(ref, b):
    r = xa_be_leaf_rw_r8_scan(xa_be_leaf_rb_insts(b), None, None, None)
    return (
        (
            xa_be_leaf_rw_r8_private_p(ref, xa_be_leaf_rb_name(b), xa_append_fast(nth(1, r), nth(2, r)))
            if al_truthy((
                xa_be_x64_leaf_in_p(xa_be_leaf_rw_top(b), ["ret", "jump", "br", "trap"])
                if al_truthy(nth(0, r))
                else al_equal(xa_be_leaf_rw_top(b), "trap")
            ))
            else None
        )
        if (not al_eq(r, sym("fail")))
        else None
    )

# Scan state `(call-p boxes tags)` after instructions is, or 'fail (a second call, or any instruction after the call).
def xa_be_leaf_rw_r8_scan(is_, call_p, boxes, tags):
    if (is_ is None):
        return [call_p, boxes, tags]
    else:
        i = head(is_)
        op = xa_be_leaf_rw_op(i)
        as_ = xa_air_inst_args(i)
        bt = xa_append_fast(boxes, tags)
        if al_truthy(call_p):
            return sym("fail")
        elif al_equal(op, "call.rt"):
            return xa_be_leaf_rw_r8_scan(tail(is_), True, boxes, tags)
        elif al_truthy(xa_be_leaf_rw_pre_inst_p(i)):
            if al_truthy(xa_be_leaf_rw_names_any_p(as_, bt)):
                return sym("fail")
            else:
                return xa_be_leaf_rw_r8_scan(tail(is_), None, boxes, tags)
        elif (al_equal(op, "l.alloc") and
            (not al_truthy(xa_be_leaf_rw_names_any_p(as_, bt))) and
            al_truthy(xa_be_leaf_rw_d0(i))):
            return xa_be_leaf_rw_r8_scan(tail(is_), None, cons(xa_be_leaf_rw_d0(i), boxes), tags)
        elif (al_equal(op, "l.store") and
            al_num_eq(xa_list_len(as_), 4) and
            al_truthy(xa_be_leaf_rw_vname(nth(1, as_))) and
            al_truthy(member(xa_be_leaf_rw_vname(nth(1, as_)), boxes)) and
            (not al_truthy(xa_be_leaf_rw_names_any_p([nth(0, as_), nth(2, as_), nth(3, as_)], bt)))):
            return xa_be_leaf_rw_r8_scan(tail(is_), None, boxes, tags)
        elif (al_equal(op, "l.tag") and
            al_num_eq(xa_list_len(as_), 2) and
            al_truthy(xa_be_leaf_rw_vname(head(as_))) and
            al_truthy(member(xa_be_leaf_rw_vname(head(as_)), boxes)) and
            (not al_truthy(xa_be_leaf_rw_names_any_p(tail(as_), bt))) and
            al_truthy(xa_be_leaf_rw_d0(i))):
            return xa_be_leaf_rw_r8_scan(tail(is_), None, boxes, cons(xa_be_leaf_rw_d0(i), tags))
        else:
            return sym("fail")

# True when some operand of os reads a name of ns.
def xa_be_leaf_rw_names_any_p(os, ns):
    if (ns is None):
        return None
    elif (xa_be_leaf_rw_count_ops(os, head(ns), 0) > 0):
        return True
    else:
        return xa_be_leaf_rw_names_any_p(os, tail(ns))

# True when every read of every name of ns is an instruction of block bn (no terminator, no other block).
def xa_be_leaf_rw_r8_private_p(ref, bn, ns):
    if (ns is None):
        return True
    elif al_truthy(xa_be_leaf_rw_r8_sites_in_p(xa_be_leaf_rw_sites(ref, head(ns)), bn)):
        return xa_be_leaf_rw_r8_private_p(ref, bn, tail(ns))
    else:
        return None

def xa_be_leaf_rw_r8_sites_in_p(ss, bn):
    if (ss is None):
        return True
    elif (al_equal(nth(0, head(ss)), bn) and al_eq(nth(1, head(ss)), sym("inst"))):
        return xa_be_leaf_rw_r8_sites_in_p(tail(ss), bn)
    else:
        return None

# (R8) Rewrite the reachable `("cold")` or trap block bn with `touched-effect[bn] == false` (strictly inside PRE)
# from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing; the bailout re-runs the whole
# call on `xa_lf_slow_<c-sym>` from unchanged inputs (Theorem 2).
def xa_be_leaf_rw_r8(ref, bn):
    b = xa_be_leaf_rw_blk(ref, bn)
    tch = xa_be_leaf_rw_touched(ref)
    if ((b is None) or
        (bn in tch) or
        al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))) or
        (not (al_truthy(xa_be_leaf_rw_cold_p(b)) or al_equal(xa_be_leaf_rw_top(b), "trap"))) or
        (not al_truthy(xa_be_leaf_rw_r8_body_ok_p(ref, b)))):
        return sym("fail")
    else:
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), None, xa_be_leaf_rw_bail_term(), xa_be_leaf_rb_attrs(b))), [sym("r8"), bn])))

