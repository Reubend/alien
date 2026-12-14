# [Alien pure view (python) | 160 fns, 0 structs | 0 effectful]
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

# Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors), C return type cret, and optional
# immutable module BigInt map `bigs` (`sym -> exact-int` outside 61-bit fixnum range). Maintains exact incremental
# indexes (`defm`, `uc`, `useb`, `pc`, `preds`) across all block mutations so def/use/pred lookups stay O(1).
def xa_be_leaf_rw_of_fn_ex(fn, cps, cret, bigs):
    blks = xa_air_fn_blocks(fn)
    ob = xa_be_leaf_rw_blks_of(blks, 0, xa_air_v_nblks(blks), None, {})
    r0 = xa_be_leaf_iv_puts(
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
            "bigs",
            (bigs if mapp(bigs) else {}),
            "defm",
            {},
            "uc",
            {},
            "useb",
            {},
            "pc",
            {},
            "preds",
            {},
            "tch",
            None,
            "tch-stale",
            None,
            "log",
            None,
            "an",
            None,
            "r6-an",
            None,
            "r6-tch",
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
    return xa_be_leaf_rw_idx_init(r0, head(ob))

# Populate incremental def/use/pred indexes across initial block list ns in O(N).
def xa_be_leaf_rw_idx_init(ref, ns):
    if (ns is None):
        return ref
    else:
        return xa_be_leaf_rw_idx_init(xa_be_leaf_rw_idx_blk_delta(ref, xa_be_leaf_rw_blk(ref, head(ns)), 1), tail(ns))

# Incremental index helpers: update `uc`/`useb` for one var use, operand lists, instructions, `defm`, and `pc`/`preds`.
def xa_be_leaf_rw_idx_uop(st, bn, nm, d):
    uc = head(st)
    ub = tail(st)
    c = al_wrap(((uc.get(nm) if (nm in uc) else 0) + d))
    uc1 = (map_put(uc, nm, c) if (c > 0) else map_del(uc, nm))
    bm = (ub.get(nm) if (nm in ub) else {})
    bc = al_wrap(((bm.get(bn) if (bn in bm) else 0) + d))
    bm1 = (map_put(bm, bn, bc) if (bc > 0) else map_del(bm, bn))
    ub1 = (map_put(ub, nm, bm1) if (al_len(bm1) > 0) else map_del(ub, nm))
    return cons(uc1, ub1)

def xa_be_leaf_rw_idx_ops(st, bn, os, d):
    if (os is None):
        return st
    elif (not pairp(head(os))):
        return xa_be_leaf_rw_idx_ops(st, bn, tail(os), d)
    elif (al_eq(head(head(os)), sym("var")) and stringp(nth(1, head(os)))):
        return xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_uop(st, bn, nth(1, head(os)), d), bn, tail(os), d)
    elif al_eq(head(head(os)), sym("blk-ref")):
        return xa_be_leaf_rw_idx_ops(st, bn, xa_append_fast(nth(2, head(os)), tail(os)), d)
    elif al_eq(head(head(os)), sym("sw-arm")):
        return xa_be_leaf_rw_idx_ops(st, bn, xa_append_fast(tail(tail(head(os))), tail(os)), d)
    else:
        return xa_be_leaf_rw_idx_ops(st, bn, tail(os), d)

def xa_be_leaf_rw_idx_insts_u(st, bn, is_, d):
    if (is_ is None):
        return st
    else:
        return xa_be_leaf_rw_idx_insts_u(xa_be_leaf_rw_idx_ops(st, bn, xa_air_inst_args(head(is_)), d), bn, tail(is_), d)

def xa_be_leaf_rw_idx_defs_ps(dm, bn, ps, add_p):
    if (ps is None):
        return dm
    else:
        nm = head(head(ps))
        return xa_be_leaf_rw_idx_defs_ps((map_put(dm, nm, cons(bn, sym("param"))) if al_truthy(add_p) else map_del(dm, nm)), bn, tail(ps), add_p)

def xa_be_leaf_rw_idx_defs_ds(dm, bn, ins, ds, add_p):
    if (ds is None):
        return dm
    else:
        nm = xa_air_v_dst_name(head(ds))
        return xa_be_leaf_rw_idx_defs_ds((map_put(dm, nm, cons(bn, ins)) if al_truthy(add_p) else map_del(dm, nm)), bn, ins, tail(ds), add_p)

def xa_be_leaf_rw_idx_defs_is(dm, bn, is_, add_p):
    if (is_ is None):
        return dm
    else:
        return xa_be_leaf_rw_idx_defs_is(xa_be_leaf_rw_idx_defs_ds(dm, bn, head(is_), xa_air_inst_dsts(head(is_)), add_p), bn, tail(is_), add_p)

def xa_be_leaf_rw_idx_edges(st, bn, rs, d):
    if (rs is None):
        return st
    else:
        pc = head(st)
        pr = tail(st)
        tgt = nth(1, head(rs))
        c = al_wrap(((pc.get(tgt) if (tgt in pc) else 0) + d))
        pc1 = (map_put(pc, tgt, c) if (c > 0) else map_del(pc, tgt))
        pm = (pr.get(tgt) if (tgt in pr) else {})
        ec = al_wrap(((pm.get(bn) if (bn in pm) else 0) + d))
        pm1 = (map_put(pm, bn, ec) if (ec > 0) else map_del(pm, bn))
        pr1 = (map_put(pr, tgt, pm1) if (al_len(pm1) > 0) else map_del(pr, tgt))
        return xa_be_leaf_rw_idx_edges(cons(pc1, pr1), bn, tail(rs), d)

def xa_be_leaf_rw_idx_blk_delta(ref, b, d):
    bn = xa_be_leaf_rb_name(b)
    add_p = al_bool((d > 0))
    dm1 = xa_be_leaf_rw_idx_defs_is(xa_be_leaf_rw_idx_defs_ps(ref.get("defm"), bn, xa_be_leaf_rb_params(b), add_p), bn, xa_be_leaf_rb_insts(b), add_p)
    u0 = cons(ref.get("uc"), ref.get("useb"))
    u1 = xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_insts_u(u0, bn, xa_be_leaf_rb_insts(b), d), bn, xa_air_term_args(xa_be_leaf_rb_term(b)), d)
    e1 = xa_be_leaf_rw_idx_edges(cons(ref.get("pc"), ref.get("preds")), bn, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), d)
    return xa_be_leaf_iv_puts(
        ref,
        ["defm", dm1, "uc", head(u1), "useb", tail(u1), "pc", head(e1), "preds", tail(e1)]
    )

# Legacy 3-arg wrapper without module BigInt map.
def xa_be_leaf_rw_of_fn(fn, cps, cret):
    return xa_be_leaf_rw_of_fn_ex(fn, cps, cret, None)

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

# Replace (or add) block record b, incrementally updating `defm`/`uc`/`useb`/`pc`/`preds` on changed parts only.
def xa_be_leaf_rw_put_blk(ref, b):
    bn = xa_be_leaf_rb_name(b)
    old = xa_be_leaf_rw_blk(ref, bn)
    if (old is None):
        return map_put(xa_be_leaf_rw_idx_blk_delta(ref, b, 1), "blk", map_put(ref.get("blk"), bn, b))
    else:
        p_chg = al_bool((not al_eq(xa_be_leaf_rb_params(old), xa_be_leaf_rb_params(b))))
        i_chg = al_bool((not al_eq(xa_be_leaf_rb_insts(old), xa_be_leaf_rb_insts(b))))
        t_chg = al_bool((not al_eq(xa_be_leaf_rb_term(old), xa_be_leaf_rb_term(b))))
        dm0 = ref.get("defm")
        dm1 = (
            xa_be_leaf_rw_idx_defs_ps(dm0, bn, xa_be_leaf_rb_params(old), None)
            if al_truthy(p_chg)
            else dm0
        )
        dm2 = (
            xa_be_leaf_rw_idx_defs_is(dm1, bn, xa_be_leaf_rb_insts(old), None)
            if al_truthy(i_chg)
            else dm1
        )
        dm3 = (xa_be_leaf_rw_idx_defs_ps(dm2, bn, xa_be_leaf_rb_params(b), True) if al_truthy(p_chg) else dm2)
        dm4 = (xa_be_leaf_rw_idx_defs_is(dm3, bn, xa_be_leaf_rb_insts(b), True) if al_truthy(i_chg) else dm3)
        u0 = cons(ref.get("uc"), ref.get("useb"))
        u1 = (
            xa_be_leaf_rw_idx_insts_u(xa_be_leaf_rw_idx_insts_u(u0, bn, xa_be_leaf_rb_insts(old), -1), bn, xa_be_leaf_rb_insts(b), 1)
            if al_truthy(i_chg)
            else u0
        )
        u2 = (
            xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_ops(u1, bn, xa_air_term_args(xa_be_leaf_rb_term(old)), -1), bn, xa_air_term_args(xa_be_leaf_rb_term(b)), 1)
            if al_truthy(t_chg)
            else u1
        )
        e0 = cons(ref.get("pc"), ref.get("preds"))
        e1 = (
            xa_be_leaf_rw_idx_edges(xa_be_leaf_rw_idx_edges(e0, bn, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(old)), -1), bn, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), 1)
            if al_truthy(t_chg)
            else e0
        )
        return xa_be_leaf_iv_puts(
            ref,
            [
                "blk",
                map_put(ref.get("blk"), bn, b),
                "defm",
                dm4,
                "uc",
                head(u2),
                "useb",
                tail(u2),
                "pc",
                head(e1),
                "preds",
                tail(e1)
            ]
        )

# Remove block record named bn and subtract its defs/uses/edges from incremental indexes.
def xa_be_leaf_rw_del_blk(ref, bn):
    old = xa_be_leaf_rw_blk(ref, bn)
    if (old is None):
        return ref
    else:
        return map_put(xa_be_leaf_rw_idx_blk_delta(ref, old, -1), "blk", map_del(ref.get("blk"), bn))

# Mark ref dirty (its cached analysis and `touched` map must be recomputed before the next interval/PRE proof).
def xa_be_leaf_rw_dirty(ref):
    return xa_be_leaf_iv_puts(
        ref,
        ["dirty", True, "an", None, "r6-an", None, "r6-tch", None, "tch", None, "tch-stale", None]
    )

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

# Number of reads of SSA name nm anywhere in ref (O(1) via incremental `uc` index).
def xa_be_leaf_rw_nuses(ref, nm):
    uc = ref.get("uc")
    if (nm in uc):
        return uc.get(nm)
    else:
        return 0

# Use sites of nm: list of `(blkname kind inst)` with kind 'inst or 'term, scanning only blocks in `useb[nm]`.
def xa_be_leaf_rw_sites(ref, nm):
    ub = ref.get("useb")
    bm = (ub.get(nm) if (nm in ub) else None)
    if (bm is None):
        return None
    else:
        return xa_be_leaf_rw_sites_blks(ref, map_keys(bm), nm, None)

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

# Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil (O(1) via `defm`).
def xa_be_leaf_rw_def(ref, nm):
    dm = ref.get("defm")
    if (al_truthy(nm) and (nm in dm)):
        return dm.get(nm)
    else:
        return None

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

# Replace every read of nm in ref by operand o, visiting only blocks in `useb[nm]`.
def xa_be_leaf_rw_subst(ref, nm, o):
    ub = ref.get("useb")
    bm = (ub.get(nm) if (nm in ub) else None)
    if (bm is None):
        return ref
    else:
        return xa_be_leaf_rw_subst_blks(ref, map_keys(bm), nm, o)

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

# Delete the instruction defining nm (logged as `(rule blk dst op)`): O(1) index lookup/delta on `defm`/`uc`/`useb`,
# plus O(I) instruction-list prefix scan and rebuild via `xa-be-leaf-rw-rm-inst` (up to O(I^2) for I dead defs in one block).
def xa_be_leaf_rw_del_def(ref, nm, rule):
    d = xa_be_leaf_rw_def(ref, nm)
    if ((d is None) or al_eq(tail(d), sym("param"))):
        return ref
    else:
        bn = head(d)
        ins = tail(d)
        b = xa_be_leaf_rw_blk(ref, bn)
        nb = xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(b), ins, None), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))
        dm1 = xa_be_leaf_rw_idx_defs_ds(ref.get("defm"), bn, ins, xa_air_inst_dsts(ins), None)
        u1 = xa_be_leaf_rw_idx_ops(cons(ref.get("uc"), ref.get("useb")), bn, xa_air_inst_args(ins), -1)
        return xa_be_leaf_rw_log(xa_be_leaf_iv_puts(
            ref,
            ["blk", map_put(ref.get("blk"), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
        ), [rule, bn, nm, xa_be_leaf_rw_op(ins)])

def xa_be_leaf_rw_rm_inst(is_, ins, acc):
    if (is_ is None):
        return reverse(acc)
    elif al_eq(head(is_), ins):
        return xa_append_fast(reverse(acc), tail(is_))
    else:
        return xa_be_leaf_rw_rm_inst(tail(is_), ins, cons(head(is_), acc))

# Replace instruction old (by identity) with new in ref, applying the index delta only when old was found in block bn.
def xa_be_leaf_rw_repl_inst(ref, bn, old, new):
    b = xa_be_leaf_rw_blk(ref, bn)
    nis = (xa_be_leaf_rw_repl_is(xa_be_leaf_rb_insts(b), old, new, None) if al_truthy(b) else None)
    if (nis is None):
        return ref
    else:
        nb = xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), nis, xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))
        dm1 = xa_be_leaf_rw_idx_defs_ds(xa_be_leaf_rw_idx_defs_ds(ref.get("defm"), bn, old, xa_air_inst_dsts(old), None), bn, new, xa_air_inst_dsts(new), True)
        u1 = xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_ops(cons(ref.get("uc"), ref.get("useb")), bn, xa_air_inst_args(old), -1), bn, xa_air_inst_args(new), 1)
        return xa_be_leaf_iv_puts(
            ref,
            ["blk", map_put(ref.get("blk"), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
        )

def xa_be_leaf_rw_repl_is(is_, old, new, acc):
    if (is_ is None):
        return None
    elif al_eq(head(is_), old):
        return xa_append_fast(reverse(cons(new, acc)), tail(is_))
    else:
        return xa_be_leaf_rw_repl_is(tail(is_), old, new, cons(head(is_), acc))

# Replace instruction old (by identity) with a list of instructions news in block bn of ref.
def xa_be_leaf_rw_repl_inst_many(ref, bn, old, news):
    b = xa_be_leaf_rw_blk(ref, bn)
    nb = xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), xa_be_leaf_rw_repl_is_many(xa_be_leaf_rb_insts(b), old, news, None), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))
    dm1 = xa_be_leaf_rw_idx_defs_is(xa_be_leaf_rw_idx_defs_ds(ref.get("defm"), bn, old, xa_air_inst_dsts(old), None), bn, news, True)
    u1 = xa_be_leaf_rw_idx_insts_u(xa_be_leaf_rw_idx_ops(cons(ref.get("uc"), ref.get("useb")), bn, xa_air_inst_args(old), -1), bn, news, 1)
    return xa_be_leaf_iv_puts(
        ref,
        ["blk", map_put(ref.get("blk"), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
    )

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

# Every reference `(pblk slot args)` to block nm from terminators of ref, in block order: avoids an `order` scan when
# nm has 0 or 1 distinct predecessor via `preds[nm]` (scanned predecessor terminators and returned edges still cost
# work), and scans `order` (O(V)) when nm has >= 2 distinct predecessor blocks to preserve block order.
def xa_be_leaf_rw_refs_to(ref, nm):
    pr = ref.get("preds")
    pm = (pr.get(nm) if (nm in pr) else None)
    if (pm is None):
        return None
    elif al_num_eq(al_len(pm), 1):
        return xa_be_leaf_rw_refs_to_blks(ref, map_keys(pm), nm, None)
    else:
        return xa_be_leaf_rw_refs_to_in(ref, ref.get("order"), pm, nm, None)

def xa_be_leaf_rw_refs_to_blks(ref, names, nm, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_be_leaf_rw_refs_to_blks(ref, tail(names), nm, xa_be_leaf_rw_refs_match(head(names), xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(names)))), nm, acc))

def xa_be_leaf_rw_refs_to_in(ref, names, pm, nm, acc):
    if (names is None):
        return reverse(acc)
    elif (head(names) in pm):
        return xa_be_leaf_rw_refs_to_in(ref, tail(names), pm, nm, xa_be_leaf_rw_refs_match(head(names), xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(names)))), nm, acc))
    else:
        return xa_be_leaf_rw_refs_to_in(ref, tail(names), pm, nm, acc)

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
        dm = xa_be_leaf_rw_set_add({}, dead)
        return xa_be_leaf_rw_rm_blks_log(map_put(xa_be_leaf_rw_del_blks(ref, dead), "order", xa_be_leaf_rw_order_keep(ref.get("order"), dm, None)), dead)

def xa_be_leaf_rw_del_blks(ref, dead):
    if (dead is None):
        return ref
    else:
        return xa_be_leaf_rw_del_blks(xa_be_leaf_rw_del_blk(ref, head(dead)), tail(dead))

def xa_be_leaf_rw_order_keep(ord, dm, acc):
    if (ord is None):
        return reverse(acc)
    elif (head(ord) in dm):
        return xa_be_leaf_rw_order_keep(tail(ord), dm, acc)
    else:
        return xa_be_leaf_rw_order_keep(tail(ord), dm, cons(head(ord), acc))

def xa_be_leaf_rw_rm_blks_log(ref, dead):
    if (dead is None):
        return ref
    else:
        return xa_be_leaf_rw_rm_blks_log(xa_be_leaf_rw_log(ref, [sym("prune"), head(dead)]), tail(dead))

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
    return map_del(m, k)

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

# True when ins is a pure immutable module BigInt constant `(h.const (data sym))` with `sym` in `bigs`.
def xa_be_leaf_rw_pre_big_p(ref, ins):
    bigs = ref.get("bigs")
    a = xa_air_inst_args(ins)
    return (
        mapp(bigs) and
        (
            al_bool((al_len(bigs) > 0)) and
            (
                al_equal(xa_be_leaf_rw_op(ins), "h.const") and
                (
                    pairp(a) and
                    (
                        pairp(head(a)) and
                        (al_eq(head(head(a)), sym("imm-data")) and al_bool((str(nth(1, head(a))) in bigs)))
                    )
                )
            )
        )
    )

# True when block b contains a NON_PRE instruction under `ref` (divisions are NON_PRE here; read-only module
# BigInt constants in `bigs` are side-effect-free in PRE, while `lfn-unpriv` still enforces empty `data-map`).
def xa_be_leaf_rw_nonpre_blk_ref_p(ref, b):
    return xa_be_leaf_rw_any_nonpre_ref_p(ref, xa_be_leaf_rb_insts(b))

def xa_be_leaf_rw_any_nonpre_ref_p(ref, is_):
    if (is_ is None):
        return None
    elif (al_truthy(xa_be_leaf_rw_pre_inst_p(head(is_))) or
        al_truthy(xa_be_leaf_rw_pre_big_p(ref, head(is_)))):
        return xa_be_leaf_rw_any_nonpre_ref_p(ref, tail(is_))
    else:
        return True

# True when block b contains a NON_PRE instruction (context-free opcode check; divisions are NON_PRE here).
def xa_be_leaf_rw_nonpre_blk_p(b):
    return xa_be_leaf_rw_any_nonpre_p(xa_be_leaf_rb_insts(b))

def xa_be_leaf_rw_any_nonpre_p(is_):
    if (is_ is None):
        return None
    elif (not al_truthy(xa_be_leaf_rw_pre_inst_p(head(is_)))):
        return True
    else:
        return xa_be_leaf_rw_any_nonpre_p(tail(is_))

# True when block bn contains a NON_PRE instruction under analysis an: a 64-bit integer division (`l.sdiv`/`l.srem`/
# `l.udiv`/`l.urem`) is replayable in PRE ONLY when it already has a re-derived W1/W2 nonzero divisor witness
# (every idiv is either guarded or has a proven non-INT64_MIN dividend, and the MIR re-verifies every division `#DE`-free).
def xa_be_leaf_rw_nonpre_blk_at_p(ref, an, bn, b):
    return xa_be_leaf_rw_any_nonpre_at_p(ref, an, bn, xa_be_leaf_rb_insts(b))

def xa_be_leaf_rw_any_nonpre_at_p(ref, an, bn, is_):
    if (is_ is None):
        return None
    elif (al_truthy(xa_be_leaf_rw_pre_inst_p(head(is_))) or
        al_truthy(xa_be_leaf_rw_pre_big_p(ref, head(is_)))):
        return xa_be_leaf_rw_any_nonpre_at_p(ref, an, bn, tail(is_))
    elif ((not al_eq(an, sym("fail"))) and (not (xa_be_leaf_rw_div_wit(ref, an, bn, head(is_)) is None))):
        return xa_be_leaf_rw_any_nonpre_at_p(ref, an, bn, tail(is_))
    else:
        return True

# Indexed variant of `nonpre-blk-at-p` using precomputed W2 witness index `wm` (alias resolution + `idom` walks per div).
def xa_be_leaf_rw_nonpre_blk_wm_p(ref, an, wm, bn, b):
    return xa_be_leaf_rw_any_nonpre_wm_p(ref, an, wm, bn, xa_be_leaf_rb_insts(b))

def xa_be_leaf_rw_any_nonpre_wm_p(ref, an, wm, bn, is_):
    if (is_ is None):
        return None
    elif (al_truthy(xa_be_leaf_rw_pre_inst_p(head(is_))) or
        al_truthy(xa_be_leaf_rw_pre_big_p(ref, head(is_)))):
        return xa_be_leaf_rw_any_nonpre_wm_p(ref, an, wm, bn, tail(is_))
    elif ((not al_eq(an, sym("fail"))) and
        (not (xa_be_leaf_rw_div_wit_wm(ref, an, wm, bn, head(is_)) is None))):
        return xa_be_leaf_rw_any_nonpre_wm_p(ref, an, wm, bn, tail(is_))
    else:
        return True

# True when any instruction of ref is a 64-bit integer division (`l.sdiv`/`l.srem`/`l.udiv`/`l.urem`).
def xa_be_leaf_rw_has_div_p(ref):
    return xa_be_leaf_rw_has_div_ns(ref, ref.get("order"))

def xa_be_leaf_rw_has_div_ns(ref, ns):
    if (ns is None):
        return None
    elif al_truthy(xa_be_leaf_rw_has_div_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))))):
        return True
    else:
        return xa_be_leaf_rw_has_div_ns(ref, tail(ns))

def xa_be_leaf_rw_has_div_is(is_):
    if (is_ is None):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(head(is_)), ["l.sdiv", "l.srem", "l.udiv", "l.urem"])):
        return True
    else:
        return xa_be_leaf_rw_has_div_is(tail(is_))

# Incremental use-count map `ssa-name -> count` across all instructions and terminators of ref (O(1) lookup).
def xa_be_leaf_rw_use_counts(ref):
    return ref.get("uc")

# Incremental incoming CFG reference count map `blk-name -> count` across all terminators of ref (O(1) lookup).
def xa_be_leaf_rw_pred_counts(ref):
    return ref.get("pc")

# Conservative cached `touched-effect` map `(ref1 . tm)`: OR over all incoming edges of `touched-effect-out[pred]`,
# entry receiving one synthetic `false` edge. Cost separates into optional `iv-analyze`, W2 witness index construction
# (`single-entry-p`/`refs-to` can scan `order` on multi-pred joins), NON_PRE seed classification (`alias-src` + `idom`
# chain walks per division), and O(V + E) BFS worklist reachability propagation. Cached `tch` is a conservative
# over-approximation: R10 deleting a dead pure non-PRE `h.const` can leave a stale positive bit that only declines a
# subsequent R8 (never falsely authorizes a bailout) and is cleared on round reset or invalidation.
def xa_be_leaf_rw_touched_res(ref):
    if (not (ref.get("tch") is None)):
        return cons(ref, ref.get("tch"))
    else:
        div_p = xa_be_leaf_rw_has_div_p(ref)
        ra = (xa_be_leaf_rw_an(ref) if al_truthy(div_p) else cons(ref, None))
        ref1 = head(ra)
        an = tail(ra)
        wm = (
            xa_be_leaf_rw_w2_index(ref1, an)
            if (al_truthy(div_p) and (not al_eq(an, sym("fail"))))
            else None
        )
        tm = xa_be_leaf_rw_touched_wl(ref1, an, wm)
        return cons(map_put(map_put(ref1, "tch", tm), "tch-stale", None), tm)

def xa_be_leaf_rw_touched(ref):
    return tail(xa_be_leaf_rw_touched_res(ref))

def xa_be_leaf_rw_touched_wl(ref, an, wm):
    seed = xa_be_leaf_rw_touched_seed(ref, an, wm, ref.get("order"), {}, None)
    return xa_be_leaf_rw_touched_bfs(ref, tail(seed), head(seed))

def xa_be_leaf_rw_touched_seed(ref, an, wm, ns, tm, wl):
    if (ns is None):
        return cons(tm, wl)
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        np = (
            xa_be_leaf_rw_nonpre_blk_ref_p(ref, b)
            if (an is None)
            else xa_be_leaf_rw_nonpre_blk_wm_p(ref, an, wm, bn, b)
        )
        if al_truthy(np):
            st = xa_be_leaf_rw_push_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), tm, wl)
            return xa_be_leaf_rw_touched_seed(ref, an, wm, tail(ns), head(st), tail(st))
        else:
            return xa_be_leaf_rw_touched_seed(ref, an, wm, tail(ns), tm, wl)

def xa_be_leaf_rw_touched_bfs(ref, wl, tm):
    if (wl is None):
        return tm
    else:
        b = xa_be_leaf_rw_blk(ref, head(wl))
        st = (
            xa_be_leaf_rw_push_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), tm, tail(wl))
            if al_truthy(b)
            else cons(tm, tail(wl))
        )
        return xa_be_leaf_rw_touched_bfs(ref, tail(st), head(st))

def xa_be_leaf_rw_push_succs(rs, tm, wl):
    if (rs is None):
        return cons(tm, wl)
    else:
        t0 = nth(1, head(rs))
        if (t0 in tm):
            return xa_be_leaf_rw_push_succs(tail(rs), tm, wl)
        else:
            return xa_be_leaf_rw_push_succs(tail(rs), map_put(tm, t0, True), cons(t0, wl))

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
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(map_put(xa_be_leaf_rw_del_blk(ref, xa_be_leaf_rb_name(b)), "order", ord), [sym("r0"), xa_be_leaf_rb_name(b), reverse(names)]))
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
# prune unreachable blocks via a CFG walk (prove before prune: the decision is computed before any removal).
# Keeps cached `an` valid within the current round (dead edges pruned) and clears cached `tch` so subsequent R8 sees
# newly-untouched blocks immediately.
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
        return xa_be_leaf_iv_puts(
            xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_set_term(ref1, bn, tm), [sym("r1"), bn, d])),
            ["tch", None, "tch-stale", None]
        )

# (R1b) Constant-BigInt comparison collapse at block hn: checks structural `H -> (F, C)` + `bigs` match FIRST
# before computing/reading the post-fixpoint `an` to prove `Z(x) == true`.
def xa_be_leaf_rw_r1b(ref, hn):
    bigs = ref.get("bigs")
    m = (xa_be_leaf_rw_r1b_match(ref, bigs, hn) if (mapp(bigs) and (al_len(bigs) > 0)) else None)
    if (m is None):
        return sym("fail")
    else:
        ra = xa_be_leaf_rw_an(ref)
        ref1 = head(ra)
        an = tail(ra)
        xn = nth(3, m)
        if (al_eq(an, sym("fail")) or
            (not al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, hn, [sym("var"), xn]))))):
            return sym("fail")
        else:
            keep = nth(0, m)
            sw = nth(1, m)
            sym_2 = nth(2, m)
            r1 = xa_be_leaf_rw_set_term(ref1, hn, xa_air_mk_term("jump", [keep], None, None))
            r2 = xa_be_leaf_rw_prune(r1)
            r3 = xa_be_leaf_rw_sweep(r2, sw)
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, [sym("r1b"), hn, sym_2]))

# True when every instruction in list is is pure.
def xa_be_leaf_rw_all_pure_p(is_):
    if (is_ is None):
        return True
    elif al_truthy(xa_be_leaf_rw_pure_p(head(is_))):
        return xa_be_leaf_rw_all_pure_p(tail(is_))
    else:
        return None

# Exact boolean result of comparing any 61-bit fixnum `x in [-2^60, 2^60 - 1]` against exact BigInt B outside that range.
def xa_be_leaf_rw_big_cmp_eval(rtsym, bval, swapped):
    bpos = al_bool((bval > 1152921504606846975))
    if al_equal(rtsym, "rt_b_num_eq"):
        return None
    elif (al_equal(rtsym, "rt_b_lt") or al_equal(rtsym, "rt_b_le")):
        if al_truthy(swapped):
            return al_bool((not al_truthy(bpos)))
        else:
            return bpos
    elif (al_equal(rtsym, "rt_b_gt") or al_equal(rtsym, "rt_b_ge")):
        if al_truthy(swapped):
            return bpos
        else:
            return al_bool((not al_truthy(bpos)))
    else:
        return None

# Structural match of the R1b constant-BigInt comparison diamond headed by hn: `(keep-bref sweep-names sym xname)` or nil.
def xa_be_leaf_rw_r1b_match(ref, bigs, hn):
    hb = xa_be_leaf_rw_blk(ref, hn)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(hb))
        if (al_truthy(hb) and al_equal(xa_be_leaf_rw_top(hb), "br"))
        else None
    )
    c = (xa_be_leaf_rw_vname(head(ta)) if al_truthy(ta) else None)
    fn = (nth(1, nth(1, ta)) if al_truthy(ta) else None)
    cn = (nth(1, nth(2, ta)) if al_truthy(ta) else None)
    fb = (xa_be_leaf_rw_blk(ref, fn) if al_truthy(fn) else None)
    cb = (xa_be_leaf_rw_blk(ref, cn) if al_truthy(cn) else None)
    if (not (al_truthy(c) and
        al_truthy(fb) and
        al_truthy(cb) and
        (not al_equal(fn, cn)) and
        (nth(2, nth(1, ta)) is None) and
        (nth(2, nth(2, ta)) is None) and
        al_truthy(xa_be_leaf_rw_cold_p(cb)) and
        al_num_eq(xa_list_len(xa_be_leaf_rb_insts(cb)), 3) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, fn, hn, 1)) and
        al_truthy(xa_be_leaf_rw_single_entry_p(ref, cn, hn, 2)) and
        al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb))) and
        al_truthy(xa_be_leaf_rw_local_defs_p(ref, fb)) and
        al_truthy(xa_be_leaf_rw_local_defs_p(ref, cb)))):
        return None
    else:
        cis = xa_be_leaf_rb_insts(cb)
        ctm = xa_be_leaf_rb_term(cb)
        cta = (xa_air_term_args(ctm) if al_equal(xa_be_leaf_rw_top(cb), "br") else None)
        i0 = (nth(0, cis) if al_truthy(cta) else None)
        i1 = (nth(1, cis) if al_truthy(i0) else None)
        i2 = (nth(2, cis) if al_truthy(i0) else None)
        rts = (xa_be_leaf_rw_rt_sym(i0) if al_truthy(i0) else "")
        c_ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    xa_be_leaf_rw_var_p(head(cta), xa_be_leaf_rw_d0(i2))
                                    if al_truthy(al_or(
                                        (
                                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, 1), 7)
                                            if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, 0), xa_be_leaf_rw_d0(i1)))
                                            else None
                                        ),
                                        lambda: (
                                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, 0), 7)
                                            if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, 1), xa_be_leaf_rw_d0(i1)))
                                            else None
                                        )
                                    ))
                                    else None
                                )
                                if al_equal(xa_be_leaf_rw_op(i2), "l.ne")
                                else None
                            )
                            if al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, 0), xa_be_leaf_rw_d0(i0)))
                            else None
                        )
                        if al_equal(xa_be_leaf_rw_op(i1), "l.val.bits")
                        else None
                    )
                    if al_num_eq(xa_list_len(xa_air_inst_args(i0)), 3)
                    else None
                )
                if al_truthy(xa_be_x64_leaf_in_p(rts, ["rt_b_lt", "rt_b_le", "rt_b_gt", "rt_b_ge", "rt_b_num_eq"]))
                else None
            )
            if al_truthy(i0)
            else None
        )
        a1 = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 1)) if al_truthy(c_ok) else None)
        a2 = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 2)) if al_truthy(c_ok) else None)
        k1 = (xa_be_leaf_rw_r1b_big_sym(ref, bigs, a1) if al_truthy(a1) else None)
        k2 = (xa_be_leaf_rw_r1b_big_sym(ref, bigs, a2) if al_truthy(a2) else None)
        sw = (al_bool((k2 is None)) if al_truthy(k1) else None)
        kn = (a2 if (al_truthy(k2) and (k1 is None)) else (a1 if al_truthy(sw) else None))
        sym_2 = (k2 if (al_truthy(k2) and (k1 is None)) else (k1 if al_truthy(sw) else None))
        xn = (a1 if (al_truthy(k2) and (k1 is None)) else (a2 if al_truthy(sw) else None))
        swp = (
            xa_be_leaf_rw_r1b_tag_chain(ref, c, kn)
            if (al_truthy(kn) and al_truthy(xn) and al_equal(xa_be_leaf_rw_ty(ref, xn), "val"))
            else None
        )
        if (swp is None):
            return None
        else:
            return [
                (
                    nth(1, cta)
                    if al_truthy(xa_be_leaf_rw_big_cmp_eval(rts, bigs.get(sym_2), sw))
                    else nth(2, cta)
                ),
                xa_append_fast(swp, [kn]),
                sym_2,
                xn
            ]

# Immutable module BigInt symbol of `(h.const (data sym))` value vn when `bigs[sym]` is outside 61-bit fixnum range.
def xa_be_leaf_rw_r1b_big_sym(ref, bigs, vn):
    hi = xa_be_leaf_rw_dop(ref, vn, "h.const")
    a0 = (
        xa_be_leaf_rw_arg(hi, 0)
        if (al_truthy(hi) and al_equal(xa_be_leaf_rw_dty(hi), "val"))
        else None
    )
    sym_2 = (str(nth(1, a0)) if (pairp(a0) and al_eq(head(a0), sym("imm-data"))) else None)
    bv = (bigs.get(sym_2) if (al_truthy(sym_2) and (sym_2 in bigs)) else None)
    if (numberp(bv) and (not f64p(bv)) and (not al_truthy(xa_be_leaf_iv_fix_p(bv)))):
        return sym_2
    else:
        return None

# Verify `c = (l.eq (l.and (l.or _ wk | wk) 7) 0)` where `wk = (l.val.bits kn)`: returns dead chain names or nil.
def xa_be_leaf_rw_r1b_tag_chain(ref, c, kn):
    ci = xa_be_leaf_rw_dop(ref, c, "l.eq")
    tv = (None if (ci is None) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0)) if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 1)) if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 0), 0)) else None)))
    ti = xa_be_leaf_rw_dop(ref, tv, "l.and")
    mv = (None if (ti is None) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)) if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 1)) if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 0), 7)) else None)))
    oi = xa_be_leaf_rw_dop(ref, mv, "l.or")
    wk = (mv if (al_truthy(mv) and al_truthy(xa_be_leaf_rw_word_of_p(ref, mv, kn))) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)) if (al_truthy(oi) and
        al_truthy(xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)), kn))) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)) if (al_truthy(oi) and
        al_truthy(xa_be_leaf_rw_word_of_p(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)), kn))) else None)))
    if al_truthy(wk):
        return [c, tv, mv, wk]
    else:
        return None

# (R1bt) Constant-BigInt tag-6 non-fixnum branch fold at block hn: any `(br c T F)` where `c` is
# `(l.eq (l.and (l.or _ wk | wk) 7) 0)` and `wk = (l.val.bits kn)` for an immutable out-of-fixnum module BigInt
# constant `kn` (`bigs[sym]`) is unconditionally false (tag 6 sets bits 1..2), so `hn` folds to `(jump F)`.
def xa_be_leaf_rw_r1bt(ref, hn):
    bigs = ref.get("bigs")
    hb = (xa_be_leaf_rw_blk(ref, hn) if (mapp(bigs) and (al_len(bigs) > 0)) else None)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(hb))
        if (al_truthy(hb) and al_equal(xa_be_leaf_rw_top(hb), "br"))
        else None
    )
    c = (xa_be_leaf_rw_vname(head(ta)) if al_truthy(ta) else None)
    m = (xa_be_leaf_rw_r1bt_match(ref, bigs, c) if al_truthy(c) else None)
    if (m is None):
        return sym("fail")
    else:
        r1 = xa_be_leaf_rw_set_term(ref, hn, xa_air_mk_term("jump", [nth(2, ta)], None, None))
        r2 = xa_be_leaf_rw_prune(r1)
        r3 = xa_be_leaf_rw_sweep(r2, tail(m))
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, [sym("r1bt"), hn, head(m)]))

def xa_be_leaf_rw_r1bt_match(ref, bigs, c):
    ci = xa_be_leaf_rw_dop(ref, c, "l.eq")
    tv = (None if (ci is None) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0)) if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0)) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 1)) if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 0), 0)) else None)))
    ti = xa_be_leaf_rw_dop(ref, tv, "l.and")
    mv = (None if (ti is None) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)) if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7)) else (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 1)) if al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 0), 7)) else None)))
    oi = xa_be_leaf_rw_dop(ref, mv, "l.or")
    hit = (None if (mv is None) else (cons(mv, xa_be_leaf_rw_r1bt_word(ref, bigs, mv)) if al_truthy(xa_be_leaf_rw_r1bt_word(ref, bigs, mv)) else (cons(
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)),
        xa_be_leaf_rw_r1bt_word(ref, bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)))
    ) if (al_truthy(oi) and
        al_truthy(xa_be_leaf_rw_r1bt_word(ref, bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0))))) else (cons(
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)),
        xa_be_leaf_rw_r1bt_word(ref, bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)))
    ) if (al_truthy(oi) and
        al_truthy(xa_be_leaf_rw_r1bt_word(ref, bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1))))) else None))))
    if al_truthy(hit):
        return cons(tail(tail(hit)), [c, tv, mv, head(hit), head(tail(hit))])
    else:
        return None

def xa_be_leaf_rw_r1bt_word(ref, bigs, w):
    wi = xa_be_leaf_rw_dop(ref, w, "l.val.bits")
    kn = (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, 0)) if al_truthy(wi) else None)
    sym_2 = (xa_be_leaf_rw_r1b_big_sym(ref, bigs, kn) if al_truthy(kn) else None)
    if al_truthy(sym_2):
        return cons(kn, sym_2)
    else:
        return None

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

# (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use (O(1) `defm`/`uc`
# lookup plus O(I) instruction-list prefix rebuild via `del-def`). Preserves live values, CFG edges, and dominance
# (`an` stays valid); cached `tch` stays a conservative over-approximation (deleting a dead pure non-PRE `h.const` can
# leave a stale positive bit that only declines a subsequent R8 until round reset/invalidation, never falsely allows one).
def xa_be_leaf_rw_r10(ref, nm):
    ins = xa_be_leaf_rw_dinst(ref, nm)
    if ((ins is None) or
        (not al_truthy(xa_be_leaf_rw_pure_p(ins))) or
        (not al_truthy(xa_be_leaf_rw_all_dead_p(ref, xa_be_x64_leaf_names(xa_air_inst_dsts(ins), None))))):
        return sym("fail")
    else:
        return xa_be_leaf_rw_del_def(ref, nm, sym("r10"))

def xa_be_leaf_rw_all_dead_p(ref, ns):
    if (ns is None):
        return True
    elif al_num_eq(xa_be_leaf_rw_nuses(ref, head(ns)), 0):
        return xa_be_leaf_rw_all_dead_p(ref, tail(ns))
    else:
        return None

# (R10p) Prune unused parameter j of non-entry block bn together with the matching argument of EVERY incoming CFG
# reference, touching only predecessor blocks in `preds[bn]` (work scales with target parameter width plus the total
# inspected predecessor terminator and operand size, including multi-arm switches, not the whole CFG). Preserves
# live values, CFG edges, dominance, and conservative `an`/`tch`.
# (R10s) Substitute and remove all block parameters of non-entry block `bn` when it has exactly one incoming edge
# `(pbn slot args)` with `pbn != bn` (so `pbn` strictly dominates `bn` and every `args[j]` dominates all uses of `ps[j]`).
def xa_be_leaf_rw_r10s(ref, bn):
    b = xa_be_leaf_rw_blk(ref, bn)
    ps = (xa_be_leaf_rb_params(b) if al_truthy(b) else None)
    rs = (
        xa_be_leaf_rw_refs_to(ref, bn)
        if (al_truthy(ps) and (not al_equal(bn, head(ref.get("order")))))
        else None
    )
    if (not (pairp(rs) and
        (tail(rs) is None) and
        (not al_equal(nth(0, head(rs)), bn)) and
        al_num_eq(xa_list_len(nth(2, head(rs))), xa_list_len(ps)))):
        return sym("fail")
    else:
        pbn = nth(0, head(rs))
        as_ = nth(2, head(rs))
        r1 = xa_be_leaf_rw_r10s_subst(ref, ps, as_)
        r2 = xa_be_leaf_rw_r10s_drop(r1, pbn, bn, al_wrap((xa_list_len(ps) - 1)))
        return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, [sym("r10s"), bn]))

def xa_be_leaf_rw_r10s_subst(ref, ps, as_):
    if ((ps is None) or (as_ is None)):
        return ref
    else:
        return xa_be_leaf_rw_r10s_subst(xa_be_leaf_rw_subst(ref, xa_air_v_param_name(head(ps)), head(as_)), tail(ps), tail(as_))

def xa_be_leaf_rw_r10s_drop(ref, pbn, bn, j):
    if (j < 0):
        return ref
    else:
        b = xa_be_leaf_rw_blk(ref, bn)
        return xa_be_leaf_rw_r10s_drop(xa_be_leaf_rw_drop_arg_refs(xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(bn, xa_be_leaf_rw_drop_nth(xa_be_leaf_rb_params(b), j), xa_be_leaf_rb_insts(b), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))), [pbn], bn, j), pbn, bn, al_wrap((j - 1)))

def xa_be_leaf_rw_r10p(ref, bn, j):
    b = xa_be_leaf_rw_blk(ref, bn)
    ps = (xa_be_leaf_rb_params(b) if al_truthy(b) else None)
    pn = (xa_air_v_param_name(nth(j, ps)) if (al_truthy(ps) and (j < xa_list_len(ps))) else None)
    if ((pn is None) or
        al_equal(bn, head(ref.get("order"))) or
        (not al_num_eq(xa_be_leaf_rw_nuses(ref, pn), 0))):
        return sym("fail")
    else:
        pr = ref.get("preds")
        pns = (map_keys(pr.get(bn)) if (bn in pr) else None)
        return xa_be_leaf_rw_log(xa_be_leaf_rw_drop_arg_refs(xa_be_leaf_rw_put_blk(ref, xa_be_leaf_rb_mk(bn, xa_be_leaf_rw_drop_nth(ps, j), xa_be_leaf_rb_insts(b), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))), pns, bn, j), [sym("r10p"), bn, pn])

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

# (R10m) Merge non-cold single-predecessor jump successor `tgt` into non-cold block `pn` when `pn` ends in
# `(jump tgt args)` (all block-arg values are `var`s so R6/R9 operand forms stay intact, `tgt != pn`, `tgt != entry`,
# `tgt` is non-cold and not a `trap` block, and `tgt`'s sole incoming CFG reference is `pn` slot 0). Eliminates
# trivial straight-line jump chains left behind by folded fixnum/FFI/sandbox guards before the post-unbox block cap.
def xa_be_leaf_rw_r10m(ref, pn):
    pb = xa_be_leaf_rw_blk(ref, pn)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(pb))
        if (al_truthy(pb) and
            (not al_truthy(xa_be_leaf_rw_cold_p(pb))) and
            al_equal(xa_be_leaf_rw_top(pb), "jump"))
        else None
    )
    bref = (
        head(ta)
        if (pairp(ta) and pairp(head(ta)) and al_eq(head(head(ta)), sym("blk-ref")))
        else None
    )
    tgt = (nth(1, bref) if al_truthy(bref) else None)
    jargs = (nth(2, bref) if al_truthy(bref) else None)
    tb = (
        xa_be_leaf_rw_blk(ref, tgt)
        if (al_truthy(tgt) and (not al_equal(tgt, pn)) and (not al_equal(tgt, head(ref.get("order")))))
        else None
    )
    rs = (xa_be_leaf_rw_refs_to(ref, tgt) if al_truthy(tb) else None)
    tps = (xa_be_leaf_rb_params(tb) if al_truthy(tb) else None)
    cv = ref.get("conv")
    if (not (al_truthy(tb) and
        (not al_truthy(xa_be_leaf_rw_cold_p(tb))) and
        (not al_equal(xa_be_leaf_rw_top(tb), "trap")) and
        (not (mapp(cv) and ((pn in cv) or (tgt in cv)))) and
        pairp(rs) and
        (tail(rs) is None) and
        al_equal(nth(0, head(rs)), pn) and
        al_num_eq(nth(1, head(rs)), 0) and
        al_num_eq(xa_list_len(tps), xa_list_len(jargs)) and
        al_truthy(xa_be_leaf_rw_all_vars_p(jargs)) and
        (not al_truthy(xa_be_leaf_rw_names_any_p(jargs, xa_be_x64_leaf_names(tps, None)))))):
        return sym("fail")
    else:
        r1 = xa_be_leaf_rw_r10m_subst(ref, tps, jargs)
        if al_eq(r1, sym("fail")):
            return sym("fail")
        else:
            pb1 = xa_be_leaf_rw_blk(r1, pn)
            tb1 = xa_be_leaf_rw_blk(r1, tgt)
            mb = xa_be_leaf_rb_mk(pn, xa_be_leaf_rb_params(pb1), xa_append_fast(xa_be_leaf_rb_insts(pb1), xa_be_leaf_rb_insts(tb1)), xa_be_leaf_rb_term(tb1), xa_be_leaf_rb_attrs(pb1))
            r2 = map_put(xa_be_leaf_rw_put_blk(xa_be_leaf_rw_del_blk(r1, tgt), mb), "order", xa_be_leaf_rw_list_rm(r1.get("order"), tgt))
            return xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, [sym("r10m"), pn, tgt]))

# True when every operand in os is a `(var nm)`.
def xa_be_leaf_rw_all_vars_p(os):
    if (os is None):
        return True
    elif al_truthy(xa_be_leaf_rw_vname(head(os))):
        return xa_be_leaf_rw_all_vars_p(tail(os))
    else:
        return None

# Substitute merged block parameters `tps` with their single-edge `var` arguments `jargs`, propagating `vb`/`rp`.
def xa_be_leaf_rw_r10m_subst(ref, tps, jargs):
    if (tps is None):
        return ref
    else:
        pnm = head(head(tps))
        anm = xa_be_leaf_rw_vname(head(jargs))
        rp = ref.get("rp")
        vb = ({} if (ref.get("vb") is None) else ref.get("vb"))
        prp = (rp.get(pnm) if (al_truthy(rp) and (pnm in rp)) else None)
        arp = (rp.get(anm) if (al_truthy(rp) and (anm in rp)) else None)
        if (al_truthy(prp) and al_truthy(arp) and (not al_eq(prp, arp))):
            return sym("fail")
        else:
            r1 = xa_be_leaf_rw_subst(ref, pnm, head(jargs))
            r2 = (
                map_put(r1, "rp", map_put(r1.get("rp"), anm, prp))
                if (al_truthy(prp) and (arp is None))
                else r1
            )
            r3 = (map_put(r2, "vb", map_put(vb, anm, True)) if (pnm in vb) else r2)
            return xa_be_leaf_rw_r10m_subst(r3, tail(tps), tail(jargs))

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
# from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing (pruning unreachable blocks via
# a CFG walk on success). Checks body shape FIRST before computing/reading conservative cached `tch`. Within a round,
# keeps `an` and over-approximating `tch`, marking `"tch-stale"` when `bn` had outgoing edges so any later `R8` in the
# same round hitting a positive `tch` entry refreshes `tch` once (reusing cached `an`, zero extra `iv-analyze`).
def xa_be_leaf_rw_r8(ref, bn):
    b = xa_be_leaf_rw_blk(ref, bn)
    if ((b is None) or
        al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))) or
        (not (al_truthy(xa_be_leaf_rw_cold_p(b)) or al_equal(xa_be_leaf_rw_top(b), "trap"))) or
        (not al_truthy(xa_be_leaf_rw_r8_body_ok_p(ref, b)))):
        return sym("fail")
    else:
        rt0 = xa_be_leaf_rw_touched_res(ref)
        rt = (
            xa_be_leaf_rw_touched_res(map_put(map_put(head(rt0), "tch", None), "tch-stale", None))
            if ((bn in tail(rt0)) and al_truthy(head(rt0).get("tch-stale")))
            else rt0
        )
        ref1 = head(rt)
        tch = tail(rt)
        if (bn in tch):
            return sym("fail")
        else:
            had_out = pairp(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)))
            r2 = xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_put_blk(ref1, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), None, xa_be_leaf_rw_bail_term(), xa_be_leaf_rb_attrs(b))), [sym("r8"), bn]))
            if al_truthy(had_out):
                return map_put(r2, "tch-stale", True)
            else:
                return r2

# True when ref has at least one reachable block ending in `ret`.
def xa_be_leaf_rw_has_ret_p(ref):
    return xa_be_leaf_rw_has_ret_ns(ref, ref.get("order"))

def xa_be_leaf_rw_has_ret_ns(ref, ns):
    if (ns is None):
        return None
    elif al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, head(ns))), "ret"):
        return True
    else:
        return xa_be_leaf_rw_has_ret_ns(ref, tail(ns))

# True when block b contains at least one instruction not admitted by `xa-be-leaf-ub-inst-ok-p` or ends in a non-bail trap.
def xa_be_leaf_rw_has_irred_p(ref, b):
    return (
        True
        if (al_equal(xa_be_leaf_rw_top(b), "trap") and
            (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))))
        else xa_be_leaf_rw_any_irred_is(ref, xa_be_leaf_rb_insts(b))
    )

def xa_be_leaf_rw_any_irred_is(ref, is_):
    if (is_ is None):
        return None
    elif al_truthy((
        lambda i:
            (
                lambda a0:
                    (
                        al_bool((not al_truthy(xa_be_leaf_ub_inst_ok_p(ref, i)))) and
                        al_bool((not (pairp(a0) and (al_eq(head(a0), sym("imm-nil")) or al_eq(head(a0), sym("imm-t"))))))
                    )
            )((xa_be_leaf_rw_arg(i, 0) if al_equal(xa_be_leaf_rw_op(i), "h.const") else None))
    )(head(is_))):
        return True
    else:
        return xa_be_leaf_rw_any_irred_is(ref, tail(is_))

# (R8nc) Late Theorem-2 bailout of a non-entry (possibly non-cold) block bn strictly inside PRE (`touched-effect[bn] == false`):
# replaces the whole block from its entry by `(trap "leaf_bail")` (zero instructions of bn execute before bailout), prunes
# unreachable blocks, and requires at least one `ret` block to remain reachable so no degenerate all-bailout leaf is ever emitted.
def xa_be_leaf_rw_r8nc(ref, bn):
    ord = ref.get("order")
    b = (xa_be_leaf_rw_blk(ref, bn) if (pairp(ord) and (not al_equal(bn, head(ord)))) else None)
    if ((b is None) or al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))):
        return sym("fail")
    else:
        rt0 = xa_be_leaf_rw_touched_res(ref)
        rt = (
            xa_be_leaf_rw_touched_res(map_put(map_put(head(rt0), "tch", None), "tch-stale", None))
            if ((bn in tail(rt0)) and al_truthy(head(rt0).get("tch-stale")))
            else rt0
        )
        ref1 = head(rt)
        tch = tail(rt)
        if (bn in tch):
            return sym("fail")
        else:
            had_out = pairp(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)))
            r2 = xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_put_blk(ref1, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), None, xa_be_leaf_rw_bail_term(), xa_be_leaf_rb_attrs(b))), [sym("r8"), bn]))
            if (not al_truthy(xa_be_leaf_rw_has_ret_p(r2))):
                return sym("fail")
            elif al_truthy(had_out):
                return map_put(r2, "tch-stale", True)
            else:
                return r2

