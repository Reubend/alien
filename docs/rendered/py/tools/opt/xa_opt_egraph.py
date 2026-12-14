# [Alien pure view (python) | 122 fns, 0 structs | 0 effectful]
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
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Construct an empty 8-slot HAMT-backed e-graph state vector.
def xao_eg_empty():
    return [0, {}, {}, {}, {}, None, {}, {}]

# Return the next fresh e-node ID counter from an e-graph.
def xao_eg_next(eg: list[Any]) -> int:
    return al_at(eg, 0)

# Return the union-find parent HAMT from an e-graph.
def xao_eg_uf(eg: list[Any]) -> XaoIntMap:
    return al_at(eg, 1)

# Return the node-ID to node-data HAMT from an e-graph.
def xao_eg_raw(eg: list[Any]) -> XaoRawTable:
    return al_at(eg, 2)

# Return the canonical e-node hash-consing HAMT from an e-graph.
def xao_eg_hcons(eg: list[Any]) -> XaoHconsMap:
    return al_at(eg, 3)

# Return the root class-ID to member node-ID list HAMT from an e-graph.
def xao_eg_classes(eg: list[Any]) -> XaoClassMap:
    return al_at(eg, 4)

# Return the accumulated proof-edge list recording every union and congruence merge.
def xao_eg_pedges(eg: list[Any]) -> list[list[Any]]:
    return al_at(eg, 5)

# Return the HAMT of node IDs marked reduced by directional rewrites (for extraction tie-breaking).
def xao_eg_reduced(eg: list[Any]) -> XaoIntSet:
    return al_at(eg, 6)

# Return the operator-indexed HAMT mapping op symbols to canonical node IDs for fast e-matching.
def xao_eg_opnids(eg: list[Any]) -> XaoOpnidsMap:
    return al_at(eg, 7)

# Return the (leaf ...) or (app op args) e-node shape from a node-data record.
def xao_nd_enode(nd: list[Any]):
    return al_at(nd, 0)

# Return the concrete representative S-expression stored in a node-data record.
def xao_nd_expr(nd: list[Any]):
    return al_at(nd, 1)

# Return the cached AST size stored in a node-data record.
def xao_nd_size(nd: list[Any]) -> int:
    return al_at(nd, 2)

# Return the cached purity flag stored in a node-data record.
def xao_nd_pure(nd: list[Any]):
    return al_at(nd, 3)

# Follow union-find parent links in the HAMT to find an e-class's canonical root ID.
def xao_find(cid: int, uf: XaoIntMap) -> int:
    par = uf.get(cid)
    if (par is None):
        return cid
    else:
        return xao_find(par, uf)

# Inline fast-path exact list-length check for arities 0..3 (falling back to `xao-list-len-eq`) used heavily during e-matching.
def xao_list_len_eq_fast(xs, n: int) -> bool:
    if al_num_eq(n, 2):
        return (pairp(xs) and (pairp(tail(xs)) and al_bool((tail(tail(xs)) is None))))
    elif al_num_eq(n, 1):
        return (pairp(xs) and al_bool((tail(xs) is None)))
    elif al_num_eq(n, 3):
        return (
            pairp(xs) and
            (pairp(tail(xs)) and (pairp(tail(tail(xs))) and al_bool((tail(tail(tail(xs))) is None))))
        )
    elif al_num_eq(n, 0):
        return al_bool((xs is None))
    else:
        return xao_list_len_eq(xs, n)

# Return true when every e-class ID in `args` is already a union-find root, letting e-node canonicalization skip list allocation.
def xao_canon_args_same_p(args: XaoIntList, uf: XaoIntMap) -> bool:
    if (args is None):
        return True
    elif (not (head(args) in uf)):
        return xao_canon_args_same_p(tail(args), uf)
    else:
        return None

# Canonicalize a list of child e-node IDs via union-find lookup.
def xao_canon_args_loop(args: XaoIntList, uf: XaoIntMap, acc: XaoIntList) -> XaoIntList:
    if (args is None):
        return reverse(acc)
    else:
        return xao_canon_args_loop(tail(args), uf, cons(xao_find(head(args), uf), acc))

# Canonicalize common unary and binary nodes in one root pass; retain the original key if nothing changes.
def xao_canon_enode(enode, uf: XaoIntMap):
    if (al_eq(head(enode), sym("leaf")) or al_num_eq(al_len(uf), 0)):
        return enode
    else:
        args = head(tail(tail(enode)))
        if (args is None):
            return enode
        elif (tail(args) is None):
            a = head(args)
            r = xao_find(a, uf)
            if al_num_eq(a, r):
                return enode
            else:
                return [sym("app"), head(tail(enode)), [r]]
        elif (tail(tail(args)) is None):
            a = head(args)
            b = head(tail(args))
            ra = xao_find(a, uf)
            rb = xao_find(b, uf)
            if (al_num_eq(a, ra) and al_num_eq(b, rb)):
                return enode
            else:
                return [sym("app"), head(tail(enode)), [ra, rb]]
        elif al_truthy(xao_canon_args_same_p(args, uf)):
            return enode
        else:
            return [sym("app"), head(tail(enode)), xao_canon_args_loop(args, uf, None)]

# Reconstruct argument expressions, total AST size, and combined purity from child node IDs.
def xao_build_expr_args(cids: XaoIntList, rawtbl: XaoRawTable, acc_exprs: list[Any], acc_sz: int, all_pure) -> tuple[list[Any], int, Any]:
    if (cids is None):
        return (reverse(acc_exprs), acc_sz, all_pure)
    else:
        nd = rawtbl.get(head(cids))
        nsz = xao_nd_size(nd)
        np = xao_nd_pure(nd)
        next_sz = (-1 if ((acc_sz < 0) or (nsz < 0)) else al_wrap((acc_sz + nsz)))
        next_p = (None if ((all_pure is None) or (np is None)) else (sym("lazy") if (al_eq(all_pure, sym("lazy")) or al_eq(np, sym("lazy"))) else True))
        return xao_build_expr_args(tail(cids), rawtbl, cons(xao_nd_expr(nd), acc_exprs), next_sz, next_p)

# Build a node-data vector (enode, concrete expr, AST size, purity) for a newly interned e-node.
def xao_enode_to_ndata(enode, rawtbl: XaoRawTable, impure_fns, shadow: XaoShadowSet) -> list[Any]:
    if al_eq(head(enode), sym("leaf")):
        v = tail(enode)
        if (not pairp(v)):
            return [enode, v, 1, True]
        else:
            return [enode, v, -1, sym("lazy")]
    else:
        op = nth(1, enode)
        cids = nth(2, enode)
        aexprs, asz, apure = xao_build_expr_args(cids, rawtbl, None, 1, True)
        expr = cons(op, aexprs)
        op_pure = (
            (
                (
                    al_or(
                        xao_pure_op_p(op),
                        lambda: (
                            (
                                xao_nonzero_int_lit_p(head(tail(aexprs)))
                                if al_truthy(xao_list_len_eq_fast(aexprs, 2))
                                else None
                            )
                            if (al_eq(op, sym("/")) or al_eq(op, sym("mod")))
                            else None
                        )
                    )
                    if (not ((not (impure_fns is None)) and (op in impure_fns)))
                    else None
                )
                if (not (op in shadow))
                else None
            )
            if (not (apure is None))
            else None
        )
        pure = (apure if al_truthy(op_pure) else None)
        return [enode, expr, asz, pure]

# Register a newly interned operator application node ID in the op-indexed HAMT.
def xao_add_opnid(op: str, nid: int, op_nids: XaoOpnidsMap) -> XaoOpnidsMap:
    old = al_map_get_or(op_nids, op, None)
    return map_put(op_nids, op, cons(nid, old))

# Linear-map variant registering an operator node ID during congruence-closure rebuild.
def xao_add_opnid_lin(op: str, nid: int, op_nids: XaoUniqOpnidsMap) -> XaoUniqOpnidsMap:
    old = al_map_get_or(op_nids, op, None)
    return map_put(op_nids, op, cons(nid, old))

# Allocate a new e-node ID and singleton e-class when hash-consing finds no canonical match.
def xao_intern_fresh(enode, cn, eg: list[Any], impure_fns, shadow: XaoShadowSet) -> tuple[int, list[Any]]:
    nid = xao_eg_next(eg)
    nd = xao_enode_to_ndata(enode, xao_eg_raw(eg), impure_fns, shadow)
    nraw = map_put(xao_eg_raw(eg), nid, nd)
    nhc = map_put(xao_eg_hcons(eg), cn, nid)
    ncls = map_put(xao_eg_classes(eg), nid, [nid])
    nop = (
        xao_add_opnid(nth(1, enode), nid, xao_eg_opnids(eg))
        if al_eq(head(enode), sym("app"))
        else xao_eg_opnids(eg)
    )
    neg = [al_wrap((nid + 1)), xao_eg_uf(eg), nraw, nhc, ncls, xao_eg_pedges(eg), xao_eg_reduced(eg), nop]
    return (nid, neg)

# Reuse an existing hash-consed node ID, or link a congruent concrete term with a 'cong proof edge.
def xao_intern_existing(enode, oldnid: int, eg: list[Any], impure_fns, shadow: XaoShadowSet) -> tuple[int, list[Any]]:
    if al_eq(head(enode), sym("leaf")):
        return (oldnid, eg)
    else:
        rawtbl = xao_eg_raw(eg)
        oldnd = rawtbl.get(oldnid)
        if al_equal(xao_nd_enode(oldnd), enode):
            return (oldnid, eg)
        else:
            nd = xao_enode_to_ndata(enode, rawtbl, impure_fns, shadow)
            if al_equal(xao_nd_expr(oldnd), xao_nd_expr(nd)):
                return (oldnid, eg)
            else:
                nid = xao_eg_next(eg)
                uf = xao_eg_uf(eg)
                root = xao_find(oldnid, uf)
                nuf = map_put(uf, nid, root)
                nraw = map_put(rawtbl, nid, nd)
                edge = [nid, oldnid, sym("cong"), None, None]
                npf = cons(edge, xao_eg_pedges(eg))
                neg = [
                    al_wrap((nid + 1)),
                    nuf,
                    nraw,
                    xao_eg_hcons(eg),
                    xao_eg_classes(eg),
                    npf,
                    xao_eg_reduced(eg),
                    xao_eg_opnids(eg)
                ]
                return (nid, neg)

# Hash-cons an e-node into the e-graph, recording a congruence proof edge when shapes differ.
def xao_intern_raw(enode, eg: list[Any], impure_fns, shadow: XaoShadowSet) -> tuple[int, list[Any]]:
    cn = xao_canon_enode(enode, xao_eg_uf(eg))
    hit = al_map_get_or(xao_eg_hcons(eg), cn, -1)
    if (hit >= 0):
        return xao_intern_existing(enode, hit, eg, impure_fns, shadow)
    else:
        return xao_intern_fresh(enode, cn, eg, impure_fns, shadow)

# Recognize scoping, control, quoting, and mutation forms kept as opaque leaves inside the e-graph.
def xao_special_opaque_head_p(sym_2):
    __xar_case_k = sym_2
    if al_equal(__xar_case_k, sym("quote")):
        return True
    elif al_equal(__xar_case_k, sym("quasiquote")):
        return True
    elif al_equal(__xar_case_k, sym("unquote")):
        return True
    elif al_equal(__xar_case_k, sym("unquote-splicing")):
        return True
    elif al_equal(__xar_case_k, sym("let")):
        return True
    elif al_equal(__xar_case_k, sym("par-let")):
        return True
    elif al_equal(__xar_case_k, sym("let*")):
        return True
    elif al_equal(__xar_case_k, sym("->>")):
        return True
    elif al_equal(__xar_case_k, sym("pack-dyn")):
        return True
    elif al_equal(__xar_case_k, sym("future")):
        return True
    elif al_equal(__xar_case_k, sym("lambda")):
        return True
    elif al_equal(__xar_case_k, sym("mv-let")):
        return True
    elif al_equal(__xar_case_k, sym("bind")):
        return True
    elif al_equal(__xar_case_k, sym("match")):
        return True
    elif al_equal(__xar_case_k, sym("recv-match")):
        return True
    elif al_equal(__xar_case_k, sym("if-some")):
        return True
    elif al_equal(__xar_case_k, sym("when-some")):
        return True
    elif al_equal(__xar_case_k, sym("if-match")):
        return True
    elif al_equal(__xar_case_k, sym("when-match")):
        return True
    elif al_equal(__xar_case_k, sym("with-arena")):
        return True
    elif al_equal(__xar_case_k, sym("module")):
        return True
    elif al_equal(__xar_case_k, sym("import")):
        return True
    elif al_equal(__xar_case_k, sym("cond")):
        return True
    elif al_equal(__xar_case_k, sym("case")):
        return True
    elif al_equal(__xar_case_k, sym("progn")):
        return True
    elif al_equal(__xar_case_k, sym("while")):
        return True
    elif al_equal(__xar_case_k, sym("catch-return")):
        return True
    elif al_equal(__xar_case_k, sym("return-val")):
        return True
    elif al_equal(__xar_case_k, sym("setq")):
        return True
    elif al_equal(__xar_case_k, sym("defvar")):
        return True
    else:
        return None

# Recursively intern a list of argument expressions into the e-graph.
def xao_add_expr_list(args, eg, impure_fns, shadow, acc):
    if (args is None):
        return (reverse(acc), eg)
    else:
        cid, eg1 = xao_add_expr(head(args), eg, impure_fns, shadow)
        return xao_add_expr_list(tail(args), eg1, impure_fns, shadow, cons(cid, acc))

# Lower a concrete S-expression bottom-up into e-nodes, stopping at opaque or shadowed heads.
def xao_add_expr(expr, eg, impure_fns, shadow):
    if ((not pairp(expr)) or
        (not symbolp(head(expr))) or
        (not al_truthy(xao_proper_list_p(expr))) or
        al_truthy(xao_special_opaque_head_p(head(expr))) or
        (head(expr) in shadow)):
        return xao_intern_raw(cons(sym("leaf"), expr), eg, impure_fns, shadow)
    else:
        op = head(expr)
        args = tail(expr)
        cids, eg1 = xao_add_expr_list(args, eg, impure_fns, shadow, None)
        return xao_intern_raw([sym("app"), op, cids], eg1, impure_fns, shadow)

# Link distinct, already resolved roots without repeating union-find lookups. Keep the lowest root ID.
def xao_union_roots(r1: int, r2: int, edge, eg: list[Any]) -> list[Any]:
    uf = xao_eg_uf(eg)
    nuf = (map_put(uf, r2, r1) if (r1 < r2) else map_put(uf, r1, r2))
    npf = cons(edge, xao_eg_pedges(eg))
    return [
        xao_eg_next(eg),
        nuf,
        xao_eg_raw(eg),
        xao_eg_hcons(eg),
        xao_eg_classes(eg),
        npf,
        xao_eg_reduced(eg),
        xao_eg_opnids(eg)
    ]

# Merge congruent nodes unless an earlier merge in the same batch already linked their roots.
def xao_union(u: int, v: int, edge, eg: list[Any]) -> list[Any]:
    uf = xao_eg_uf(eg)
    r1 = xao_find(u, uf)
    r2 = xao_find(v, uf)
    if al_num_eq(r1, r2):
        return eg
    else:
        return xao_union_roots(r1, r2, edge, eg)

# Congruence closure rebuild (HAMT-accelerated, 100% tail-recursive)
# Compress all union-find parent pointers directly to their canonical roots after congruence closure.
def xao_flatten_uf_loop(keys: XaoIntList, uf: XaoIntMap, acc: XaoUniqIntMap) -> XaoUniqIntMap:
    if (keys is None):
        return acc
    else:
        k = head(keys)
        r = xao_find(k, uf)
        if al_num_eq(k, r):
            return xao_flatten_uf_loop(tail(keys), uf, acc)
        else:
            return xao_flatten_uf_loop(tail(keys), uf, map_put(acc, k, r))

# Enqueue a congruence merge pair when two colliding canonical e-nodes belong to different classes.
def xao_maybe_queue_merge(kept: int, dup: int, uf: XaoIntMap, merges: list[tuple[int, int]]) -> list[tuple[int, int]]:
    r1 = xao_find(kept, uf)
    r2 = xao_find(dup, uf)
    if al_num_eq(r1, r2):
        return merges
    else:
        return cons(cons(kept, dup), merges)

# Re-canonicalize old keys, propagating reduced flags and collecting collisions in the same order.
# Resolving a previously resolved child is equivalent because unions only link roots.
def xao_rebuild_scan_loop(keys: list[Any], oldhc: XaoHconsMap, uf: XaoIntMap, newhc: XaoUniqHconsMap, merges: list[tuple[int, int]], red: XaoIntSet) -> tuple[XaoHconsMap, list[tuple[int, int]], XaoIntSet]:
    if (keys is None):
        return (newhc, merges, red)
    else:
        k = head(keys)
        nid = oldhc.get(k)
        cn = xao_canon_enode(k, uf)
        hit = newhc.get(cn)
        if (hit is None):
            return xao_rebuild_scan_loop(tail(keys), oldhc, uf, map_put(newhc, cn, nid), merges, red)
        elif (nid < hit):
            newhc2: XaoUniqHconsMap = map_put(newhc, cn, nid)
            nred = (map_put(red, nid, True) if (hit in red) else red)
            nmerges = xao_maybe_queue_merge(nid, hit, uf, merges)
            return xao_rebuild_scan_loop(tail(keys), oldhc, uf, newhc2, nmerges, nred)
        else:
            nred = (map_put(red, hit, True) if (nid in red) else red)
            nmerges = xao_maybe_queue_merge(hit, nid, uf, merges)
            return xao_rebuild_scan_loop(tail(keys), oldhc, uf, newhc, nmerges, nred)

# Union every colliding node pair discovered during rebuild with an explicit 'cong proof edge.
def xao_apply_cong_merges(merges: list[tuple[int, int]], eg: list[Any]) -> list[Any]:
    if (merges is None):
        return eg
    else:
        mp = head(merges)
        u = head(mp)
        v = tail(mp)
        edge = [u, v, sym("cong"), None, None]
        eg1 = xao_union(u, v, edge, eg)
        return xao_apply_cong_merges(tail(merges), eg1)

# Rebuild class and operator buckets directly from canonical keys, keeping their member order.
def xao_build_classes_loop(keys: list[Any], hc: XaoHconsMap, uf: XaoIntMap, cls: XaoUniqClassMap, opnids: XaoUniqOpnidsMap) -> tuple[XaoClassMap, XaoOpnidsMap]:
    if (keys is None):
        return (cls, opnids)
    else:
        k = head(keys)
        nid = hc.get(k)
        cid = xao_find(nid, uf)
        old_c = cls.get(cid)
        ncls: XaoUniqClassMap = map_put(cls, cid, cons(nid, old_c))
        nop: XaoUniqOpnidsMap = (xao_add_opnid_lin(head(tail(k)), nid, opnids) if al_eq(head(k), sym("app")) else opnids)
        return xao_build_classes_loop(tail(keys), hc, uf, ncls, nop)

# Restore e-graph hash-cons and congruence invariants iteratively until no new merges occur.
def xao_rebuild(eg: list[Any]) -> list[Any]:
    uf = xao_eg_uf(eg)
    hc = xao_eg_hcons(eg)
    rawtbl = xao_eg_raw(eg)
    newhc, merges, nred = xao_rebuild_scan_loop(map_keys(hc), hc, uf, {}, None, xao_eg_reduced(eg))
    eg1 = [xao_eg_next(eg), uf, rawtbl, newhc, xao_eg_classes(eg), xao_eg_pedges(eg), nred, xao_eg_opnids(eg)]
    if (not (merges is None)):
        return xao_rebuild(xao_apply_cong_merges(merges, eg1))
    else:
        flatuf = xao_flatten_uf_loop(map_keys(uf), uf, {})
        ncls, nop = xao_build_classes_loop(map_keys(newhc), newhc, flatuf, {}, {})
        return [xao_eg_next(eg1), flatuf, rawtbl, newhc, ncls, xao_eg_pedges(eg1), nred, nop]

# E-matching (op-indexed via HAMT op-nids!)
# Bind or unify a pattern variable against an e-class ID during e-matching.
def xao_ematch_pvar(v: str, cid: int, env: XaoSymIntMap) -> list[XaoSymIntMap]:
    hit = env.get(v)
    if (hit is None):
        return [map_put(env, v, cid)]
    elif al_num_eq(hit, cid):
        return [env]
    else:
        return None

# Match a literal leaf pattern against an e-class via hash-cons lookup.
def xao_ematch_plit(val, cid: int, env: XaoSymIntMap, eg: list[Any]) -> list[XaoSymIntMap]:
    hit = al_map_get_or(xao_eg_hcons(eg), cons(sym("leaf"), val), -1)
    if (hit < 0):
        return None
    elif al_num_eq(xao_find(hit, xao_eg_uf(eg)), cid):
        return [env]
    else:
        return None

# Extend a list of partial match environments against one argument pattern and child e-class.
def xao_ematch_arg_envs(pat, cid: int, envs: list[XaoSymIntMap], eg: list[Any], acc: list[XaoSymIntMap]) -> list[XaoSymIntMap]:
    if (envs is None):
        return acc
    else:
        hits = xao_ematch_pat(pat, cid, head(envs), eg)
        return xao_ematch_arg_envs(pat, cid, tail(envs), eg, xao_rev_append(hits, acc))

# E-match a sequence of argument patterns against an e-node's child e-classes.
def xao_ematch_args(pats: list[Any], cids: XaoIntList, envs: list[XaoSymIntMap], eg: list[Any]) -> list[XaoSymIntMap]:
    if ((pats is None) and (cids is None)):
        return envs
    elif ((pats is None) or (cids is None) or (envs is None)):
        return None
    elif (tail(envs) is None):
        pat = head(pats)
        tag = head(pat)
        env = head(envs)
        uf = xao_eg_uf(eg)
        rc = xao_find(head(cids), uf)
        if al_eq(tag, sym("pvar")):
            v = tail(pat)
            hit = env.get(v)
            if (hit is None):
                return xao_ematch_args(tail(pats), tail(cids), [map_put(env, v, rc)], eg)
            elif al_num_eq(hit, rc):
                return xao_ematch_args(tail(pats), tail(cids), envs, eg)
            else:
                return None
        elif al_eq(tag, sym("plit")):
            hit = al_map_get_or(xao_eg_hcons(eg), cons(sym("leaf"), tail(pat)), -1)
            if ((hit >= 0) and al_num_eq(xao_find(hit, uf), rc)):
                return xao_ematch_args(tail(pats), tail(cids), envs, eg)
            else:
                return None
        else:
            nenvs = xao_ematch_pat(pat, rc, env, eg)
            return xao_ematch_args(tail(pats), tail(cids), nenvs, eg)
    else:
        rc = xao_find(head(cids), xao_eg_uf(eg))
        nenvs = xao_ematch_arg_envs(head(pats), rc, envs, eg, None)
        return xao_ematch_args(tail(pats), tail(cids), nenvs, eg)

# Scan member e-nodes of an e-class matching a nested operator application pattern.
def xao_ematch_app_nids(op: str, pargs: list[Any], parglen: int, nids: XaoIntList, env: XaoSymIntMap, eg: list[Any], acc: list[XaoSymIntMap]) -> list[XaoSymIntMap]:
    if (nids is None):
        return acc
    else:
        nid = head(nids)
        enode = xao_nd_enode(xao_eg_raw(eg).get(nid))
        if (al_eq(head(enode), sym("app")) and
            al_eq(nth(1, enode), op) and
            al_truthy(xao_list_len_eq_fast(nth(2, enode), parglen))):
            hits = xao_ematch_args(pargs, nth(2, enode), [env], eg)
            return xao_ematch_app_nids(op, pargs, parglen, tail(nids), env, eg, xao_rev_append(hits, acc))
        else:
            return xao_ematch_app_nids(op, pargs, parglen, tail(nids), env, eg, acc)

# E-match a compiled pattern node against an e-class, returning all consistent variable bindings.
def xao_ematch_pat(pat, cid: int, env: XaoSymIntMap, eg: list[Any]) -> list[XaoSymIntMap]:
    tag = head(pat)
    if al_eq(tag, sym("pvar")):
        return xao_ematch_pvar(tail(pat), cid, env)
    elif al_eq(tag, sym("plit")):
        return xao_ematch_plit(tail(pat), cid, env, eg)
    elif al_eq(tag, sym("papp")):
        op = head(tail(pat))
        pargs = head(tail(tail(pat)))
        nids = al_map_get_or(xao_eg_classes(eg), cid, None)
        if (nids is None):
            return None
        else:
            return xao_ematch_app_nids(op, pargs, xao_proper_list_len(pargs), nids, env, eg, None)
    else:
        return None

# Look up existing canonical e-class IDs for every argument of a candidate RHS pattern.
def xao_rhs_resolve_args(pats: list[Any], env: XaoSymIntMap, eg: list[Any], acc: XaoIntList) -> tuple[bool, XaoIntList]:
    if (pats is None):
        return cons(True, reverse(acc))
    else:
        rc = xao_rhs_resolve(head(pats), env, eg)
        if (rc is None):
            return cons(None, None)
        else:
            return xao_rhs_resolve_args(tail(pats), env, eg, cons(rc, acc))

# Check whether a matched rewrite's RHS already exists in the e-graph so redundant matches are skipped.
def xao_rhs_resolve(repl, env: XaoSymIntMap, eg: list[Any]):
    tag = head(repl)
    if al_eq(tag, sym("pvar")):
        c = al_map_get_or(env, tail(repl), -1)
        if (c < 0):
            return None
        else:
            return xao_find(c, xao_eg_uf(eg))
    elif al_eq(tag, sym("plit")):
        hit = al_map_get_or(xao_eg_hcons(eg), cons(sym("leaf"), tail(repl)), -1)
        if (hit < 0):
            return None
        else:
            return xao_find(hit, xao_eg_uf(eg))
    elif al_eq(tag, sym("papp")):
        ra = xao_rhs_resolve_args(nth(2, repl), env, eg, None)
        if (head(ra) is None):
            return None
        else:
            hit = al_map_get_or(xao_eg_hcons(eg), [sym("app"), nth(1, repl), tail(ra)], -1)
            if (hit < 0):
                return None
            else:
                return xao_find(hit, xao_eg_uf(eg))
    else:
        return None

# Match record: (vec cid env pat repl rname dir is-bidi pure-vars int-reqs)
def xao_queue_envs(envs, cid, pat, repl, rname, dir, is_bidi, pure_vars, reqs, eg, acc):
    if (envs is None):
        return acc
    else:
        env = head(envs)
        rcid = xao_rhs_resolve(repl, env, eg)
        if ((not (rcid is None)) and al_num_eq(rcid, cid)):
            return xao_queue_envs(tail(envs), cid, pat, repl, rname, dir, is_bidi, pure_vars, reqs, eg, acc)
        else:
            m = [cid, env, pat, repl, rname, dir, is_bidi, pure_vars, reqs]
            return xao_queue_envs(tail(envs), cid, pat, repl, rname, dir, is_bidi, pure_vars, reqs, eg, cons(m, acc))

# Run e-matching from every op-indexed root e-node matching a law's top-level operator.
def xao_ematch_root_nids(nids, pargs, parglen, pat, repl, rname, dir, is_bidi, pure_vars, reqs, empty_env, eg, acc):
    if (nids is None):
        return acc
    else:
        nid = head(nids)
        enode = xao_nd_enode(xao_eg_raw(eg).get(nid))
        args = head(tail(tail(enode)))
        if al_truthy(xao_list_len_eq_fast(args, parglen)):
            cid = xao_find(nid, xao_eg_uf(eg))
            envs = xao_ematch_args(pargs, args, [empty_env], eg)
            nacc = xao_queue_envs(envs, cid, pat, repl, rname, dir, is_bidi, pure_vars, reqs, eg, acc)
            return xao_ematch_root_nids(tail(nids), pargs, parglen, pat, repl, rname, dir, is_bidi, pure_vars, reqs, empty_env, eg, nacc)
        else:
            return xao_ematch_root_nids(tail(nids), pargs, parglen, pat, repl, rname, dir, is_bidi, pure_vars, reqs, empty_env, eg, acc)

# Collect non-redundant matches, skipping unavailable heads or literals before scanning e-classes.
def xao_ematch_rule_dir(dr: list[Any], empty_env: XaoSymIntMap, eg: list[Any], shadow: XaoShadowSet) -> list[list[Any]]:
    pat = al_at(dr, 2)
    tag = head(pat)
    hc = xao_eg_hcons(eg)
    repl = al_at(dr, 3)
    if al_eq(tag, sym("papp")):
        nids = xao_eg_opnids(eg).get(head(tail(pat)))
        if ((nids is None) or
            (not al_truthy(xao_all_match_literals_p(al_at(dr, 10), hc))) or
            (not al_truthy(xao_match_heads_present_p(al_at(dr, 11), xao_eg_opnids(eg)))) or
            al_truthy(xao_pat_uses_shadow_p(pat, shadow)) or
            al_truthy(xao_pat_uses_shadow_p(repl, shadow))):
            return None
        else:
            return xao_ematch_root_nids(nids, head(tail(tail(pat))), al_at(dr, 9), pat, repl, al_at(dr, 4), al_at(dr, 5), al_at(dr, 6), al_at(dr, 7), al_at(dr, 8), empty_env, eg, None)
    elif al_eq(tag, sym("plit")):
        hit = hc.get(cons(sym("leaf"), tail(pat)))
        if ((hit is None) or
            al_truthy(xao_pat_uses_shadow_p(pat, shadow)) or
            al_truthy(xao_pat_uses_shadow_p(repl, shadow))):
            return None
        else:
            cid = xao_find(hit, xao_eg_uf(eg))
            return xao_queue_envs([empty_env], cid, pat, repl, al_at(dr, 4), al_at(dr, 5), al_at(dr, 6), al_at(dr, 7), al_at(dr, 8), eg, None)
    else:
        return None

# Detect symmetric binary commutativity laws (op x y) <-> (op y x) to avoid redundant backward matching.
def xao_comm_swap_p(lhs, rhs) -> bool:
    if (not (al_eq(head(lhs), sym("papp")) and
        al_eq(head(rhs), sym("papp")) and
        al_eq(nth(1, lhs), nth(1, rhs)))):
        return None
    else:
        la = nth(2, lhs)
        ra = nth(2, rhs)
        return (
            (
                (
                    al_eq(head(nth(0, la)), sym("pvar")) and
                    (
                        al_eq(head(nth(1, la)), sym("pvar")) and
                        (al_equal(nth(0, la), nth(1, ra)) and al_equal(nth(1, la), nth(0, ra)))
                    )
                )
                if al_truthy(xao_list_len_eq_fast(ra, 2))
                else None
            )
            if al_truthy(xao_list_len_eq_fast(la, 2))
            else None
        )

# Pre-indexed law bundle (vec 'law-idx op-rules lit-rules rel-ops law-map empty-map):
# eliminates O(|laws|) scans per saturation iteration while preserving exact rule order.
def xao_rule_tier(is_bidi: bool, lsz: int, rsz: int) -> int:
    if (not al_truthy(is_bidi)):
        return 1
    elif (rsz <= lsz):
        return 2
    else:
        return 3

# Record cheap atomic literal keys that must exist before an application pattern can match.
# Leave compound literals to the matcher so a precheck cannot force a deep structural lookup.
def xao_dir_literal_keys(pats: list[Any], acc: list[Any]) -> list[Any]:
    if (pats is None):
        return acc
    else:
        p = head(pats)
        __xar_case_k = head(p)
        if al_equal(__xar_case_k, sym("plit")):
            v = tail(p)
            return xao_dir_literal_keys(tail(pats), (
                cons(cons(sym("leaf"), v), acc)
                if (symbolp(v) or numberp(v) or (v is None) or al_eq(v, True))
                else acc
            ))
        elif al_equal(__xar_case_k, sym("papp")):
            return xao_dir_literal_keys(tail(pats), xao_dir_literal_keys(head(tail(tail(p))), acc))
        else:
            return xao_dir_literal_keys(tail(pats), acc)

# A missing literal prevents all matches; present literals still need the normal class and shadow checks.
def xao_all_match_literals_p(keys: list[Any], hc: XaoHconsMap) -> bool:
    return (
        True
        if (keys is None)
        else (xao_all_match_literals_p(tail(keys), hc) if (head(keys) in hc) else None)
    )

# Record operators required by nested application patterns, not heads from the replacement.
# local
def xao_dir_match_heads(pats: list[Any], acc: XaoSymList) -> XaoSymList:
    if (pats is None):
        return acc
    else:
        p = head(pats)
        if al_eq(head(p), sym("papp")):
            return xao_dir_match_heads(tail(pats), xao_dir_match_heads(head(tail(tail(p))), cons(head(tail(p)), acc)))
        else:
            return xao_dir_match_heads(tail(pats), acc)

# A nested application cannot match unless its head occurs in some canonical e-node.
# local
def xao_match_heads_present_p(heads: XaoSymList, opnids: XaoOpnidsMap) -> bool:
    return (
        True
        if (heads is None)
        else (xao_match_heads_present_p(tail(heads), opnids) if (head(heads) in opnids) else None)
    )

# Pack one directed rewrite rule with its precomputed arity, literal keys and nested heads.
def xao_make_dir_rule(ridx: int, tier: int, pat, repl, rname: str, dir: str, is_bidi: bool, pure_vars: XaoSymList, reqs: XaoReqList) -> list[Any]:
    pargs = (head(tail(tail(pat))) if al_eq(head(pat), sym("papp")) else None)
    return [
        ridx,
        tier,
        pat,
        repl,
        rname,
        dir,
        is_bidi,
        pure_vars,
        reqs,
        xao_proper_list_len(pargs),
        xao_dir_literal_keys(pargs, None),
        xao_dir_match_heads(pargs, None)
    ]

# Insert a directed rule into the operator-keyed map (for `'papp` patterns) or literal-rule list (for `'plit` patterns) and mark its head op relevant.
def xao_index_add_dr(dr: list[Any], op_rules: XaoOpRulesMap, lit_rules: list[list[Any]], rel_ops: XaoSymSet) -> tuple[XaoOpRulesMap, list[list[Any]], XaoSymSet]:
    pat = al_at(dr, 2)
    tag = head(pat)
    if al_eq(tag, sym("papp")):
        op = nth(1, pat)
        old = al_map_get_or(op_rules, op, None)
        return (map_put(op_rules, op, cons(dr, old)), lit_rules, map_put(rel_ops, op, True))
    elif al_eq(tag, sym("plit")):
        return (op_rules, cons(dr, lit_rules), rel_ops)
    else:
        return (op_rules, lit_rules, rel_ops)

# Reverse every bucket list in `src` into `dst` so indexed rules stay in original declaration order.
# !unique: dst: (!map k (list v)), -> (!map k (list v))
def xao_reverse_map_lists[K, V](ks: list[K], src: dict[K, list[V]], dst: dict[K, list[V]]) -> dict[K, list[V]]:
    if (ks is None):
        return dst
    else:
        key = head(ks)
        return xao_reverse_map_lists(tail(ks), src, map_put(dst, key, reverse(al_map_get_or(src, key, None))))

# Seed the relevant-operator map with the constant-foldable fixnum ops (`fx+`, `fx-`, `fx*`) so pure fixnum
# arithmetic always enters the e-graph.
def xao_add_cf_ops(m: XaoSymSet) -> XaoSymSet:
    return map_put(map_put(map_put(m, sym("fx+"), True), sym("fx-"), True), sym("fx*"), True)

# Compile parsed laws into forward and (for non-swap bidirectional laws) backward directed rules indexed by head operator and law name.
def xao_build_law_index_loop(laws: list[list[Any]], ridx: int, op_rules: XaoOpRulesMap, lit_rules: list[list[Any]], rel_ops: XaoSymSet, law_map: XaoUniqLawMap) -> list[Any]:
    if (laws is None):
        rev_op = xao_reverse_map_lists(map_keys(op_rules), op_rules, {})
        return [sym("law-idx"), rev_op, reverse(lit_rules), xao_add_cf_ops(rel_ops), law_map, {}]
    else:
        law = head(laws)
        rname = xao_law_name(law)
        is_bidi = xao_law_bidi(law)
        lhs = xao_law_lhs(law)
        rhs = xao_law_rhs(law)
        lsz = xao_law_lhs_sz(law)
        rsz = xao_law_rhs_sz(law)
        lm1: XaoUniqLawMap = map_put(law_map, rname, law)
        dr_fwd = xao_make_dir_rule(ridx, xao_rule_tier(is_bidi, lsz, rsz), lhs, rhs, rname, sym("fwd"), is_bidi, xao_law_fwd_pure(law), xao_law_fwd_reqs(law))
        or1, lr1, ro1 = xao_index_add_dr(dr_fwd, op_rules, lit_rules, rel_ops)
        if (al_truthy(is_bidi) and (not al_truthy(xao_comm_swap_p(lhs, rhs)))):
            dr_bwd = xao_make_dir_rule(al_wrap((ridx + 1)), xao_rule_tier(True, rsz, lsz), rhs, lhs, rname, sym("bwd"), True, xao_law_bwd_pure(law), xao_law_bwd_reqs(law))
            or2, lr2, ro2 = xao_index_add_dr(dr_bwd, or1, lr1, ro1)
            return xao_build_law_index_loop(tail(laws), al_wrap((ridx + 2)), or2, lr2, ro2, lm1)
        else:
            return xao_build_law_index_loop(tail(laws), al_wrap((ridx + 2)), or1, lr1, ro1, lm1)

# Build the `'law-idx` dispatch structure indexing all active laws by head operator, literal patterns, relevant ops, and name.
def xao_build_law_index(laws: list[list[Any]]) -> list[Any]:
    return xao_build_law_index_loop(laws, 0, {}, None, {}, {})

# Return `laws` unchanged if already indexed as a `'law-idx` vector, otherwise build the index on demand.
def xao_ensure_law_index(laws) -> list[Any]:
    if (vecp(laws) and al_eq(al_at(laws, 0), sym("law-idx"))):
        return laws
    else:
        return xao_build_law_index(laws)

# Merge two rule-index-sorted directed-rule lists while preserving deterministic declaration order across operators.
def xao_merge_two_dr(a: list[list[Any]], b: list[list[Any]], acc: list[list[Any]]) -> list[list[Any]]:
    if (a is None):
        return xao_rev_append(acc, b)
    elif (b is None):
        return xao_rev_append(acc, a)
    elif (al_at(head(a), 0) < al_at(head(b), 0)):
        return xao_merge_two_dr(tail(a), b, cons(head(a), acc))
    else:
        return xao_merge_two_dr(a, tail(b), cons(head(b), acc))

# K-way fold that merges active per-operator directed-rule lists into one index-ordered stream.
def xao_merge_dr_lists(lists: list[list[list[Any]]], acc: list[list[Any]]) -> list[list[Any]]:
    if (lists is None):
        return acc
    else:
        return xao_merge_dr_lists(tail(lists), xao_merge_two_dr(acc, head(lists), None))

# Gather directed-rule buckets for unshadowed operators actually present in the current e-graph.
def xao_collect_active_dr_lists(ops: XaoSymList, op_rules: XaoOpRulesMap, shadow: XaoShadowSet, acc: list[list[list[Any]]]) -> list[list[list[Any]]]:
    if (ops is None):
        return acc
    else:
        op = head(ops)
        if (op in shadow):
            return xao_collect_active_dr_lists(tail(ops), op_rules, shadow, acc)
        else:
            rs = al_map_get_or(op_rules, op, None)
            if (rs is None):
                return xao_collect_active_dr_lists(tail(ops), op_rules, shadow, acc)
            else:
                return xao_collect_active_dr_lists(tail(ops), op_rules, shadow, cons(rs, acc))

# Run e-matching over the active directed rules and bucket hits into shrinking (tier 1), neutral (tier 2), and expanding (tier 3) priority queues.
def xao_match_active_drs(drs, empty_env, eg, shadow, t1, t2, t3):
    if (drs is None):
        if ((t1 is None) and (t2 is None) and (t3 is None)):
            return None
        else:
            return xao_rev_append(t1, xao_rev_append(t2, reverse(t3)))
    else:
        dr = head(drs)
        tier = al_at(dr, 1)
        hits = xao_ematch_rule_dir(dr, empty_env, eg, shadow)
        if (hits is None):
            return xao_match_active_drs(tail(drs), empty_env, eg, shadow, t1, t2, t3)
        elif al_num_eq(tier, 1):
            return xao_match_active_drs(tail(drs), empty_env, eg, shadow, xao_rev_append(hits, t1), t2, t3)
        elif al_num_eq(tier, 2):
            return xao_match_active_drs(tail(drs), empty_env, eg, shadow, t1, xao_rev_append(hits, t2), t3)
        else:
            return xao_match_active_drs(tail(drs), empty_env, eg, shadow, t1, t2, xao_rev_append(hits, t3))

# Collect all tiered e-graph rewrite matches for the current iteration using only literal rules and unshadowed operators present in `eg`.
def xao_collect_matches_indexed(law_idx, eg, shadow):
    op_rules = al_at(law_idx, 1)
    lit_rules = al_at(law_idx, 2)
    empty_env = al_at(law_idx, 5)
    rlists0 = (None if (lit_rules is None) else [lit_rules])
    rlists = xao_collect_active_dr_lists(map_keys(xao_eg_opnids(eg)), op_rules, shadow, rlists0)
    if (rlists is None):
        return None
    elif (tail(rlists) is None):
        return xao_match_active_drs(head(rlists), empty_env, eg, shadow, None, None, None)
    else:
        merged = xao_merge_dr_lists(tail(rlists), head(rlists))
        return xao_match_active_drs(merged, empty_env, eg, shadow, None, None, None)

# Concretize matched env vars -> smallest AST-size nid in each e-class
def xao_nd_size_eval(nd):
    sz = xao_nd_size(nd)
    if (sz >= 0):
        return sz
    else:
        return xao_ast_size(xao_nd_expr(nd))

# Select the smallest AST-size concrete node ID in an e-class (breaking ties by lower ID).
def xao_scan_min_nid(nids: XaoIntList, bnid: int, bsz: int, rawtbl: XaoRawTable) -> int:
    if (nids is None):
        return bnid
    else:
        n = head(nids)
        sz = xao_nd_size_eval(rawtbl.get(n))
        if ((sz < bsz) or (al_num_eq(sz, bsz) and (n < bnid))):
            return xao_scan_min_nid(tail(nids), n, sz, rawtbl)
        else:
            return xao_scan_min_nid(tail(nids), bnid, bsz, rawtbl)

# Pick the minimal-AST concrete representative node ID from an e-class for proof-safe instantiation.
def xao_pick_min_nid(cid: int, eg: list[Any]) -> int:
    rcid = xao_find(cid, xao_eg_uf(eg))
    nids = al_map_get_or(xao_eg_classes(eg), rcid, None)
    if (nids is None):
        return rcid
    elif (tail(nids) is None):
        return head(nids)
    else:
        rawtbl = xao_eg_raw(eg)
        n0 = head(nids)
        return xao_scan_min_nid(tail(nids), n0, xao_nd_size_eval(rawtbl.get(n0)), rawtbl)

# Map every matched pattern variable from its e-class ID to a minimal concrete node ID.
def xao_concretize_env_loop(keys: XaoSymList, env: XaoSymIntMap, eg: list[Any], acc: XaoUniqSymIntMap) -> XaoUniqSymIntMap:
    if (keys is None):
        return acc
    else:
        v = head(keys)
        cid = env.get(v)
        nid = xao_pick_min_nid(cid, eg)
        return xao_concretize_env_loop(tail(keys), env, eg, map_put(acc, v, nid))

# Verify cached purity of all concretized pattern variables required pure by a rewrite rule under `tctx`.
def xao_check_cenv_pure_ctx(pvars: XaoSymList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, impure_fns, tctx) -> bool:
    if (pvars is None):
        return True
    else:
        v = head(pvars)
        nid = al_map_get_or(cenv, v, -1)
        if (nid < 0):
            return None
        else:
            nd = rawtbl.get(nid)
            p = xao_nd_pure(nd)
            if al_eq(p, True):
                return xao_check_cenv_pure_ctx(tail(pvars), cenv, rawtbl, shadow, impure_fns, tctx)
            elif ((p is None) and (tctx is None)):
                return None
            elif al_truthy(xao_pure_expr_sh_ctx_p(xao_nd_expr(nd), shadow, impure_fns, tctx)):
                return xao_check_cenv_pure_ctx(tail(pvars), cenv, rawtbl, shadow, impure_fns, tctx)
            else:
                return None

# Verify cached purity of all concretized pattern variables required pure by a rewrite rule.
def xao_check_cenv_pure(pvars: XaoSymList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, impure_fns) -> bool:
    return xao_check_cenv_pure_ctx(pvars, cenv, rawtbl, shadow, impure_fns, None)

# Verify type and totality guards on the concrete expressions chosen for a matched rewrite under `tctx`.
def xao_check_cenv_reqs_ctx(reqs: XaoReqList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, tctx) -> bool:
    if (reqs is None):
        return True
    else:
        rq = head(reqs)
        v = head(rq)
        kind = tail(rq)
        nid = al_map_get_or(cenv, v, -1)
        if (nid < 0):
            return None
        else:
            nd = rawtbl.get(nid)
            if (nd is None):
                return None
            elif al_truthy(xao_expr_satisfies_req_ctx_p(xao_nd_expr(nd), kind, shadow, int_vars, tctx)):
                return xao_check_cenv_reqs_ctx(tail(reqs), cenv, rawtbl, shadow, int_vars, tctx)
            else:
                return None

# Verify type and totality guards on the concrete expressions chosen for a matched rewrite.
def xao_check_cenv_reqs(reqs: XaoReqList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap) -> bool:
    return xao_check_cenv_reqs_ctx(reqs, cenv, rawtbl, shadow, int_vars, None)

# Concrete expression of every bound law variable of a concretized e-match.
def xao_cenv_exprs(ks, cenv: XaoSymIntMap, rawtbl: XaoRawTable, acc):
    if (ks is None):
        return acc
    else:
        nd = rawtbl.get(cenv.get(head(ks)))
        return xao_cenv_exprs(tail(ks), cenv, rawtbl, (acc if (nd is None) else map_put(acc, head(ks), xao_nd_expr(nd))))

# Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
def xao_cenv_has_non_int_ctx_p(ks, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, tctx) -> bool:
    if (ks is None):
        return None
    else:
        nd = rawtbl.get(cenv.get(head(ks)))
        if ((not (nd is None)) and
            al_truthy(xao_expr_may_be_non_int_ctx_p(xao_nd_expr(nd), shadow, int_vars, tctx))):
            return True
        else:
            return xao_cenv_has_non_int_ctx_p(tail(ks), cenv, rawtbl, shadow, int_vars, tctx)

# Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow` and `int-vars`.
def xao_cenv_has_non_int_p(ks, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap) -> bool:
    return xao_cenv_has_non_int_ctx_p(ks, cenv, rawtbl, shadow, int_vars, None)

# Return true if any concretized e-match variable mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
def xao_cenv_has_nonfix_typed_ctx_p(ks, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, tctx) -> bool:
    if (ks is None):
        return None
    else:
        nd = rawtbl.get(cenv.get(head(ks)))
        if ((not (nd is None)) and
            al_truthy(xao_expr_has_nonfix_typed_ctx_p(xao_nd_expr(nd), shadow, int_vars, tctx))):
            return True
        else:
            return xao_cenv_has_nonfix_typed_ctx_p(tail(ks), cenv, rawtbl, shadow, int_vars, tctx)

# Return true if any concretized e-match variable mentions an `int`- or `num`-typed value.
def xao_cenv_has_nonfix_typed_p(ks, cenv: XaoSymIntMap, rawtbl: XaoRawTable, int_vars: XaoSymAnyMap) -> bool:
    return xao_cenv_has_nonfix_typed_ctx_p(ks, cenv, rawtbl, {}, int_vars, None)

# E-graph form of xao-law-type-ok-k-ctx-p on the match's concrete expressions under `tctx`, with the same
# fail-closed T11 exact-int gate in front of the i64 guard.
def xao_match_type_ok_ctx_p(rname, repl, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, k, tctx) -> bool:
    if ((not al_truthy(xao_exact_int_safe_law_p(rname))) and
        al_truthy(xao_cenv_has_nonfix_typed_ctx_p(map_keys(cenv), cenv, rawtbl, shadow, int_vars, tctx))):
        return None
    elif (al_truthy(xao_i64_law_p(rname)) and
        al_truthy(xao_cenv_has_non_int_ctx_p(map_keys(cenv), cenv, rawtbl, shadow, int_vars, tctx))):
        return None
    elif (al_truthy(xao_type_narrowing_law_p(rname)) and (k is None)):
        return None
    elif (al_truthy(xao_type_narrowing_law_p(rname)) or
        al_eq(rname, sym("if-true")) or
        al_eq(rname, sym("if-false"))):
        xenv = xao_cenv_exprs(map_keys(cenv), cenv, rawtbl, {})
        res = xao_subst_sexp(repl, xenv)
        return (
            xao_law_type_ok_k_ctx_p(rname, xenv, tail(res), shadow, int_vars, k, tctx)
            if al_truthy(head(res))
            else None
        )
    else:
        return True

# E-graph form of xao-law-type-ok-k-p without extra effect/alias context.
def xao_match_type_ok_p(rname, repl, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, k) -> bool:
    return xao_match_type_ok_ctx_p(rname, repl, cenv, rawtbl, shadow, int_vars, k, None)

# Recursively intern substituted argument patterns into the e-graph.
def xao_intern_subst_list(pats: list[Any], cenv: XaoSymIntMap, eg: list[Any], impure_fns, shadow: XaoShadowSet, acc: XaoIntList) -> tuple[XaoIntList, list[Any]]:
    if (pats is None):
        return (reverse(acc), eg)
    else:
        cid, eg1 = xao_intern_subst(head(pats), cenv, eg, impure_fns, shadow)
        return xao_intern_subst_list(tail(pats), cenv, eg1, impure_fns, shadow, cons(cid, acc))

# Instantiate and intern a compiled pattern under a concrete node-ID substitution.
def xao_intern_subst(pat, cenv: XaoSymIntMap, eg: list[Any], impure_fns, shadow: XaoShadowSet) -> tuple[int, list[Any]]:
    tag = head(pat)
    if al_eq(tag, sym("pvar")):
        return (cenv.get(tail(pat)), eg)
    elif al_eq(tag, sym("plit")):
        return xao_intern_raw(cons(sym("leaf"), tail(pat)), eg, impure_fns, shadow)
    elif al_eq(tag, sym("papp")):
        cids, eg1 = xao_intern_subst_list(nth(2, pat), cenv, eg, impure_fns, shadow, None)
        return xao_intern_raw([sym("app"), nth(1, pat), cids], eg1, impure_fns, shadow)
    else:
        return (0, eg)

# Tag a node's canonical hash-cons entry as reduced so extraction prefers the simplified result on cost ties.
def xao_mark_reduced(nid: int, eg: list[Any]) -> list[Any]:
    nd = xao_eg_raw(eg).get(nid)
    cn = xao_canon_enode(xao_nd_enode(nd), xao_eg_uf(eg))
    target = al_map_get_or(xao_eg_hcons(eg), cn, nid)
    return [
        xao_eg_next(eg),
        xao_eg_uf(eg),
        xao_eg_raw(eg),
        xao_eg_hcons(eg),
        xao_eg_classes(eg),
        xao_eg_pedges(eg),
        map_put(xao_eg_reduced(eg), target, True),
        xao_eg_opnids(eg)
    ]

# Guard-check, concretize, intern, and union one e-match under the node cap and effect/alias context `tctx`.
def xao_apply_one_match_ctx(m, node_cap, eg, impure_fns, shadow, int_vars, rctx, tctx):
    hardcap = al_wrap((node_cap * 4))
    if ((node_cap <= 0) or (xao_eg_next(eg) >= hardcap)):
        return (None, eg)
    else:
        cid = xao_find(al_at(m, 0), xao_eg_uf(eg))
        env = al_at(m, 1)
        pat = al_at(m, 2)
        repl = al_at(m, 3)
        rname = al_at(m, 4)
        dir = al_at(m, 5)
        is_bidi = al_at(m, 6)
        pvars = al_at(m, 7)
        reqs = al_at(m, 8)
        rcid = xao_rhs_resolve(repl, env, eg)
        if ((not (rcid is None)) and al_num_eq(rcid, cid)):
            return (None, eg)
        elif ((rcid is None) and (al_len(xao_eg_hcons(eg)) >= node_cap)):
            return (None, eg)
        else:
            cenv = xao_concretize_env_loop(map_keys(env), env, eg, {})
            if (not (al_truthy(xao_check_cenv_pure_ctx(pvars, cenv, xao_eg_raw(eg), shadow, impure_fns, tctx)) and
                al_truthy(xao_check_cenv_reqs_ctx(reqs, cenv, xao_eg_raw(eg), shadow, int_vars, tctx)) and
                al_truthy(xao_match_type_ok_ctx_p(rname, repl, cenv, xao_eg_raw(eg), shadow, int_vars, (
                    tail(rctx)
                    if ((not (rctx is None)) and al_num_eq(cid, xao_find(head(rctx), xao_eg_uf(eg))))
                    else None
                ), tctx)))):
                return (None, eg)
            else:
                nidl, eg1 = xao_intern_subst(pat, cenv, eg, impure_fns, shadow)
                nidr, eg2 = xao_intern_subst(repl, cenv, eg1, impure_fns, shadow)
                eg3 = (eg2 if al_truthy(is_bidi) else xao_mark_reduced(nidl, eg2))
                rl = xao_find(nidl, xao_eg_uf(eg3))
                rr = xao_find(nidr, xao_eg_uf(eg3))
                if al_num_eq(rl, rr):
                    return (None, eg3)
                else:
                    edge = [nidl, nidr, sym("rule"), rname, dir]
                    return (True, xao_union_roots(rl, rr, edge, eg3))

# Guard-check, concretize, intern, and union one e-match without extra effect/alias context.
def xao_apply_one_match(m, node_cap, eg, impure_fns, shadow, int_vars, rctx):
    return xao_apply_one_match_ctx(m, node_cap, eg, impure_fns, shadow, int_vars, rctx, None)

# Apply a batch of tiered e-matches to the e-graph under `tctx` and report whether any union occurred.
def xao_apply_matches_loop_ctx(matches, node_cap, eg, impure_fns, shadow, int_vars, rctx, tctx, chg):
    if (matches is None):
        return (chg, eg)
    else:
        schg, eg1 = xao_apply_one_match_ctx(head(matches), node_cap, eg, impure_fns, shadow, int_vars, rctx, tctx)
        return xao_apply_matches_loop_ctx(tail(matches), node_cap, eg1, impure_fns, shadow, int_vars, rctx, tctx, (chg if al_truthy(chg) else schg))

# Apply a batch of tiered e-matches to the e-graph and report whether any union occurred.
def xao_apply_matches_loop(matches, node_cap, eg, impure_fns, shadow, int_vars, rctx, chg):
    return xao_apply_matches_loop_ctx(matches, node_cap, eg, impure_fns, shadow, int_vars, rctx, None, chg)

# Safe constant folding pass inside e-graph saturation
# Find an exact integer literal leaf node inside an e-class for constant folding.
def xao_find_num_nid(nids: XaoIntList, rawtbl: XaoRawTable):
    if (nids is None):
        return None
    else:
        nid = head(nids)
        enode = xao_nd_enode(rawtbl.get(nid))
        if (al_eq(head(enode), sym("leaf")) and al_truthy(xao_int_lit_p(tail(enode)))):
            return nid
        else:
            return xao_find_num_nid(tail(nids), rawtbl)

# Constant-fold a binary arithmetic e-node when both child classes contain exact integer literals.
def xao_try_fold_nid(op: str, nid: int, node_cap: int, eg: list[Any], impure_fns, shadow: XaoShadowSet) -> tuple[bool, list[Any]]:
    return xao_try_fold_nid_g(op, nid, node_cap, eg, impure_fns, shadow, None)

# Constant-fold one e-node; gen selects the generic + - * evaluator (root exception only) over the fixnum one.
def xao_try_fold_nid_g(op: str, nid: int, node_cap: int, eg: list[Any], impure_fns, shadow: XaoShadowSet, gen) -> tuple[bool, list[Any]]:
    if ((node_cap <= 0) or (op in shadow) or (xao_eg_next(eg) >= al_wrap((node_cap * 4)))):
        return (None, eg)
    else:
        enode = xao_nd_enode(xao_eg_raw(eg).get(nid))
        args = nth(2, enode)
        if (not al_truthy(xao_list_len_eq(args, 2))):
            return (None, eg)
        else:
            uf = xao_eg_uf(eg)
            cls = xao_eg_classes(eg)
            rawtbl = xao_eg_raw(eg)
            c1 = xao_find(nth(0, args), uf)
            c2 = xao_find(nth(1, args), uf)
            n1 = xao_find_num_nid(al_map_get_or(cls, c1, None), rawtbl)
            n2 = xao_find_num_nid(al_map_get_or(cls, c2, None), rawtbl)
            if ((n1 is None) or (n2 is None)):
                return (None, eg)
            else:
                v1 = xao_nd_expr(rawtbl.get(n1))
                v2 = xao_nd_expr(rawtbl.get(n2))
                ev = (xao_eval_generic_fold(op, v1, v2) if al_truthy(gen) else xao_eval_const_fold(op, v1, v2))
                if (head(ev) is None):
                    return (None, eg)
                else:
                    res = tail(ev)
                    rcid = xao_find(nid, uf)
                    hit = al_map_get_or(xao_eg_hcons(eg), cons(sym("leaf"), res), -1)
                    if ((hit >= 0) and al_num_eq(xao_find(hit, uf), rcid)):
                        return (None, eg)
                    elif ((hit < 0) and (al_len(xao_eg_hcons(eg)) >= node_cap)):
                        return (None, eg)
                    else:
                        nidl, eg1 = xao_intern_raw([sym("app"), op, [n1, n2]], eg, impure_fns, shadow)
                        nidr, eg2 = xao_intern_raw(cons(sym("leaf"), res), eg1, impure_fns, shadow)
                        eg3 = xao_mark_reduced(nidl, eg2)
                        rl = xao_find(nidl, xao_eg_uf(eg3))
                        rr = xao_find(nidr, xao_eg_uf(eg3))
                        if al_num_eq(rl, rr):
                            return (None, eg3)
                        else:
                            edge = [nidl, nidr, sym("const-fold"), sym("const-fold"), sym("fwd")]
                            return (True, xao_union_roots(rl, rr, edge, eg3))

# Attempt constant folding across all e-nodes indexed under one arithmetic operator.
def xao_fold_op_nids(op: str, nids: XaoIntList, node_cap: int, eg: list[Any], impure_fns, shadow: XaoShadowSet, chg: bool) -> tuple[bool, list[Any]]:
    if (nids is None):
        return (chg, eg)
    else:
        schg, eg1 = xao_try_fold_nid(op, head(nids), node_cap, eg, impure_fns, shadow)
        return xao_fold_op_nids(op, tail(nids), node_cap, eg1, impure_fns, shadow, (chg if al_truthy(chg) else schg))

# Run constant folding across all foldable unshadowed arithmetic operators.
def xao_const_fold_ops_loop(ops: XaoSymList, node_cap: int, eg: list[Any], impure_fns, shadow: XaoShadowSet, chg: bool) -> tuple[bool, list[Any]]:
    if (ops is None):
        return (chg, eg)
    else:
        op = head(ops)
        nids = (None if (op in shadow) else al_map_get_or(xao_eg_opnids(eg), op, None))
        if (nids is None):
            return xao_const_fold_ops_loop(tail(ops), node_cap, eg, impure_fns, shadow, chg)
        else:
            schg, eg1 = xao_fold_op_nids(op, nids, node_cap, eg, impure_fns, shadow, None)
            return xao_const_fold_ops_loop(tail(ops), node_cap, eg1, impure_fns, shadow, (chg if al_truthy(chg) else schg))

# Execute one saturation constant-folding pass over the fixnum ops fx+, fx- and fx* (see xao-const-fold-op-p).
def xao_const_fold_pass(node_cap: int, eg: list[Any], impure_fns, shadow: XaoShadowSet) -> tuple[bool, list[Any]]:
    return xao_const_fold_ops_loop([sym("fx+"), sym("fx-"), sym("fx*")], node_cap, eg, impure_fns, shadow, None)

# Generic + - * folding restricted to the root e-class of a def body root whose declared return class is i64.
def xao_root_fold_pass(rctx, node_cap: int, eg: list[Any], impure_fns, shadow: XaoShadowSet) -> tuple[bool, list[Any]]:
    if ((rctx is None) or (not al_eq(tail(rctx), sym("i64")))):
        return (None, eg)
    else:
        return xao_root_fold_ops([sym("+"), sym("-"), sym("*")], head(rctx), node_cap, eg, impure_fns, shadow, None)

# Fold the root-class nodes of each unshadowed generic op in turn.
def xao_root_fold_ops(ops, root_nid: int, node_cap: int, eg: list[Any], impure_fns, shadow: XaoShadowSet, chg: bool) -> tuple[bool, list[Any]]:
    if (ops is None):
        return (chg, eg)
    else:
        nids = (None if (head(ops) in shadow) else al_map_get_or(xao_eg_opnids(eg), head(ops), None))
        schg, eg1 = xao_root_fold_nids(head(ops), nids, root_nid, node_cap, eg, impure_fns, shadow, None)
        return xao_root_fold_ops(tail(ops), root_nid, node_cap, eg1, impure_fns, shadow, (chg if al_truthy(chg) else schg))

# Fold only those nodes of one generic op that sit in the root e-class.
def xao_root_fold_nids(op: str, nids: XaoIntList, root_nid: int, node_cap: int, eg: list[Any], impure_fns, shadow: XaoShadowSet, chg: bool) -> tuple[bool, list[Any]]:
    if (nids is None):
        return (chg, eg)
    elif al_num_eq(xao_find(head(nids), xao_eg_uf(eg)), xao_find(root_nid, xao_eg_uf(eg))):
        schg, eg1 = xao_try_fold_nid_g(op, head(nids), node_cap, eg, impure_fns, shadow, True)
        return xao_root_fold_nids(op, tail(nids), root_nid, node_cap, eg1, impure_fns, shadow, (chg if al_truthy(chg) else schg))
    else:
        return xao_root_fold_nids(op, tail(nids), root_nid, node_cap, eg, impure_fns, shadow, chg)

# Check if an e-class already contains an unreduced leaf node (minimum possible cost).
def xao_root_const_opt_loop(nids: XaoIntList, rawtbl: XaoRawTable, red: XaoIntSet) -> bool:
    if (nids is None):
        return None
    else:
        nid = head(nids)
        enode = xao_nd_enode(rawtbl.get(nid))
        if (al_eq(head(enode), sym("leaf")) and (not (nid in red))):
            return True
        else:
            return xao_root_const_opt_loop(tail(nids), rawtbl, red)

# Short-circuit saturation early once the root e-class contains an irreducible leaf.
def xao_root_optimal_p(root_nid: int, eg: list[Any]) -> bool:
    rcid = xao_find(root_nid, xao_eg_uf(eg))
    nids = al_map_get_or(xao_eg_classes(eg), rcid, None)
    return xao_root_const_opt_loop(nids, xao_eg_raw(eg), xao_eg_reduced(eg))

# Drive equality saturation under effect/alias context `tctx` until fixed point, leaf optimality, or cap.
def xao_sat_loop_ctx(eg, root_nid, law_idx, iter, max_iters, node_cap, impure_fns, shadow, int_vars, rctx, tctx):
    if ((max_iters <= 0) or (node_cap <= 0) or (iter >= max_iters)):
        return (iter, eg)
    elif al_truthy(xao_root_optimal_p(root_nid, eg)):
        return (iter, eg)
    else:
        matches = xao_collect_matches_indexed(law_idx, eg, shadow)
        fchg0, eg0 = xao_const_fold_pass(node_cap, eg, impure_fns, shadow)
        gchg, eg1 = xao_root_fold_pass(rctx, node_cap, eg0, impure_fns, shadow)
        mchg, eg2 = xao_apply_matches_loop_ctx(matches, node_cap, eg1, impure_fns, shadow, int_vars, rctx, tctx, None)
        if (not (al_truthy(fchg0) or al_truthy(gchg) or al_truthy(mchg))):
            return (iter, eg2)
        else:
            eg3 = xao_rebuild(eg2)
            return xao_sat_loop_ctx(eg3, root_nid, law_idx, al_wrap((iter + 1)), max_iters, node_cap, impure_fns, shadow, int_vars, rctx, tctx)

# Drive equality saturation without extra effect/alias context.
def xao_sat_loop(eg, root_nid, law_idx, iter, max_iters, node_cap, impure_fns, shadow, int_vars, rctx):
    return xao_sat_loop_ctx(eg, root_nid, law_idx, iter, max_iters, node_cap, impure_fns, shadow, int_vars, rctx, None)

# Cost model (scaled x10 so directional reduced tie-break +1 never alters real costs):
#   leaf/constants: 10 (1)
#   fxshl/fxshr:    10 (1)
#   cheap ALU ops:  20 (2) (+, -, fx+, fx-, fxand, fxor, fxxor, not, car, cdr)
#   general calls:  30 (3)
#   expensive ops:  40 (4) (fx*, *, /, mod, fx/, fxmod, reverse, append)
def xao_op_cost(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("fxshl")) or al_equal(__xar_case_k, sym("fxshr")):
        return 10
    elif al_equal(__xar_case_k, sym("+")) or al_equal(__xar_case_k, sym("-")) or al_equal(__xar_case_k, sym("fx+")) or al_equal(__xar_case_k, sym("fx-")) or al_equal(__xar_case_k, sym("fxand")) or al_equal(__xar_case_k, sym("fxor")) or al_equal(__xar_case_k, sym("fxxor")) or al_equal(__xar_case_k, sym("not")) or al_equal(__xar_case_k, sym("car")) or al_equal(__xar_case_k, sym("cdr")):
        return 20
    elif al_equal(__xar_case_k, sym("fx*")) or al_equal(__xar_case_k, sym("*")) or al_equal(__xar_case_k, sym("/")) or al_equal(__xar_case_k, sym("mod")) or al_equal(__xar_case_k, sym("fx/")) or al_equal(__xar_case_k, sym("fxmod")) or al_equal(__xar_case_k, sym("reverse")) or al_equal(__xar_case_k, sym("append")):
        return 40
    else:
        return 30

# Generate packed and sparse relaxation from one class/member traversal.
# Only cost lookup and updates differ; both preserve tail calls and the node ID tie-break.
# macro
def xao_define_cost_relax(name, cost_type, packed):
    skip = [name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0, None, -1, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]
    total = (
        [
            [sym("cost"), [sym("at"), sym("costs"), [sym("fx*"), sym("rc"), 2]]],
            [sym("sum"), [sym("fx+"), sym("cur-acc"), sym("cost")]]
        ]
        if al_truthy(packed)
        else [
            [sym("entry"), [sym("get"), sym("costs"), sym("rc")]],
            [
                sym("sum"),
                [
                    sym("if"),
                    [sym("null"), sym("entry")],
                    -1,
                    [sym("fx+"), sym("cur-acc"), [sym("car"), sym("entry")]]
                ]
            ]
        ]
    )
    best = (
        [
            [sym("slot"), [sym("fx*"), sym("cid"), 2]],
            [sym("cur"), [sym("at"), sym("costs"), sym("slot")]],
            [sym("best-slot"), [sym("fx+"), sym("slot"), 1]]
        ]
        if al_truthy(packed)
        else [[sym("cur"), [sym("get"), sym("costs"), sym("cid")]]]
    )
    return [sym("def"), name, [[sym("all-ckeys"), sym("xao-int-list")], [sym("ckeys"), sym("xao-int-list")], [sym("nids"), sym("xao-int-list")], [sym("cid"), sym("i64")], [sym("cur-nid"), sym("i64")], [sym("cur-args"), sym("xao-int-list")], [sym("cur-acc"), sym("i64")], [sym("cls"), sym("xao-class-map")], [sym("costs"), cost_type], [sym("uf"), sym("xao-int-map")], [sym("rawtbl"), sym("xao-raw-table")], [sym("red"), sym("xao-int-set")], [sym("chg"), sym("bool")], [sym("lim"), sym("i64")]], sym("->"), cost_type, [sym("cond"), [[sym("not"), [sym("null"), sym("cur-args")]], [sym("let*"), [[sym("rc"), [sym("xao-find"), [sym("car"), sym("cur-args")], sym("uf")]], *total], [sym("if"), (
        [sym("or"), [sym("fx<"), sym("cost"), 0], [sym("fx<"), sym("sum"), 0]]
        if al_truthy(packed)
        else [sym("fx<"), sym("sum"), 0]
    ), skip, [name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), sym("cur-nid"), [sym("cdr"), sym("cur-args")], sym("sum"), sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]]], [[sym("fx>="), sym("cur-acc"), 0], [sym("let*"), best, [sym("if"), (
        [
            sym("or"),
            [sym("fx<"), sym("cur"), 0],
            [sym("fx<"), sym("cur-acc"), sym("cur")],
            [
                sym("and"),
                [sym("fx="), sym("cur-acc"), sym("cur")],
                [sym("fx<"), sym("cur-nid"), [sym("at"), sym("costs"), sym("best-slot")]]
            ]
        ]
        if al_truthy(packed)
        else [
            sym("or"),
            [sym("null"), sym("cur")],
            [sym("fx<"), sym("cur-acc"), [sym("car"), sym("cur")]],
            [
                sym("and"),
                [sym("fx="), sym("cur-acc"), [sym("car"), sym("cur")]],
                [sym("fx<"), sym("cur-nid"), [sym("cdr"), sym("cur")]]
            ]
        ]
    ), (
        [sym("let"), [[[sym("c1"), sym("!i64-vec")], [sym("put"), sym("costs"), sym("slot"), sym("cur-acc")]]], [name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0, None, -1, sym("cls"), [sym("put"), sym("c1"), sym("best-slot"), sym("cur-nid")], sym("uf"), sym("rawtbl"), sym("red"), True, sym("lim")]]
        if al_truthy(packed)
        else [name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0, None, -1, sym("cls"), [sym("put"), sym("costs"), sym("cid"), [sym("cons"), sym("cur-acc"), sym("cur-nid")]], sym("uf"), sym("rawtbl"), sym("red"), True, sym("lim")]
    ), skip]]], [[sym("not"), [sym("null"), sym("nids")]], [sym("let*"), [[sym("nid"), [sym("car"), sym("nids")]], [sym("enode"), [sym("xao-nd-enode"), [sym("get"), sym("rawtbl"), sym("nid")]]], [sym("pen"), [sym("if"), [sym("has"), sym("red"), sym("nid")], 1, 0]]], [sym("if"), [sym("eq"), [sym("car"), sym("enode")], [sym("quote"), sym("leaf")]], [name, sym("all-ckeys"), sym("ckeys"), [sym("cdr"), sym("nids")], sym("cid"), sym("nid"), None, [sym("fx+"), 10, sym("pen")], sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")], [sym("let"), [[sym("base"), [sym("fx+"), [sym("xao-op-cost"), [sym("cadr"), sym("enode")]], sym("pen")]]], [name, sym("all-ckeys"), sym("ckeys"), [sym("cdr"), sym("nids")], sym("cid"), sym("nid"), [sym("car"), [sym("cddr"), sym("enode")]], sym("base"), sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]]]], [[sym("not"), [sym("null"), sym("ckeys")]], [sym("let"), [[sym("ncid"), [sym("car"), sym("ckeys")]]], [name, sym("all-ckeys"), [sym("cdr"), sym("ckeys")], [sym("get"), sym("cls"), sym("ncid")], sym("ncid"), 0, None, -1, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]], [[sym("or"), [sym("null"), sym("chg")], [sym("fx<="), sym("lim"), 1]], sym("costs")], [True, [name, sym("all-ckeys"), sym("all-ckeys"), None, 0, 0, None, -1, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), None, [sym("fx-"), sym("lim"), 1]]]]]

xao_define_cost_relax(xao_cost_relax_all, _bangi64_vec, True)

xao_define_cost_relax(xao_cost_relax_sparse, xao_uniq_sparse_costs, None)

# Use two packed slots per node ID for ordinary graphs; keep a sparse fallback for large inputs.
def xao_compute_costs(eg: list[Any]) -> Any:
    cls = xao_eg_classes(eg)
    ckeys = map_keys(cls)
    lim = al_wrap((al_len(cls) + 2))
    n = xao_eg_next(eg)
    uf = xao_eg_uf(eg)
    raw = xao_eg_raw(eg)
    red = xao_eg_reduced(eg)
    if (n > 65536):
        return xao_cost_relax_sparse(ckeys, ckeys, None, 0, 0, None, -1, cls, {}, uf, raw, red, None, lim)
    else:
        costs: list[int] = ([-1] * (al_wrap((n * 2))))  # !unique
        return xao_cost_relax_all(ckeys, ckeys, None, 0, 0, None, -1, cls, costs, uf, raw, red, None, lim)

# Read the chosen node from either representation, or -1 when no candidate resolved.
def xao_cost_best_nid(costs, cid: int) -> int:
    if isinstance(costs, list):
        slot = al_wrap((al_wrap((cid * 2)) + 1))
        if (slot < al_len(costs)):
            return al_at(costs, slot)
        else:
            return -1
    else:
        entry = costs.get(cid)
        if (entry is None):
            return -1
        else:
            return tail(entry)

# Cycle-safe recursive extraction (interns best concrete node into eg for explanation)
# Recursively extract optimal concrete child node IDs for an extracted operator application.
def xao_extract_args_loop(args: XaoIntList, costs: Any, eg: list[Any], vis: XaoIntSet, impure_fns, shadow: XaoShadowSet, acc: XaoIntList) -> tuple[XaoIntList, list[Any]]:
    if (args is None):
        return (reverse(acc), eg)
    else:
        bcid, eg1 = xao_extract_best(head(args), costs, eg, vis, impure_fns, shadow)
        return xao_extract_args_loop(tail(args), costs, eg1, vis, impure_fns, shadow, cons(bcid, acc))

# Extract a cycle-safe minimum-cost concrete node from an e-class and intern it for proof explanation.
def xao_extract_best(cid: int, costs: Any, eg: list[Any], vis: XaoIntSet, impure_fns, shadow: XaoShadowSet) -> tuple[int, list[Any]]:
    rcid = xao_find(cid, xao_eg_uf(eg))
    bnid = xao_cost_best_nid(costs, rcid)
    if ((bnid < 0) or (rcid in vis)):
        return (xao_pick_min_nid(rcid, eg), eg)
    else:
        nd = xao_eg_raw(eg).get(bnid)
        if (nd is None):
            return (xao_pick_min_nid(rcid, eg), eg)
        else:
            enode = xao_nd_enode(nd)
            if al_eq(head(enode), sym("leaf")):
                return (bnid, eg)
            else:
                vis2 = map_put(vis, rcid, True)
                bcids, eg1 = xao_extract_args_loop(nth(2, enode), costs, eg, vis2, impure_fns, shadow, None)
                return xao_intern_raw([sym("app"), nth(1, enode), bcids], eg1, impure_fns, shadow)

# Spanning-forest proof explanation (HAMT adjacency + BFS + general N-ary congruence lifting)
# Invert a rule direction ('fwd <-> 'bwd) when traversing a proof edge in reverse.
def xao_flip_dir(dir: str) -> str:
    if al_eq(dir, sym("fwd")):
        return sym("bwd")
    else:
        return sym("fwd")

# Add a directed edge entry to the proof-graph adjacency map.
def xao_add_adj(u: int, v: int, fwd_p: bool, edge: list[Any], adj: XaoAdjMap) -> XaoAdjMap:
    old = al_map_get_or(adj, u, None)
    return map_put(adj, u, cons([v, fwd_p, edge], old))

# Linear-map variant adding a directed edge entry while constructing the proof-graph adjacency table.
def xao_add_adj_lin(u: int, v: int, fwd_p: bool, edge: list[Any], adj: XaoUniqAdjMap) -> XaoUniqAdjMap:
    old = al_map_get_or(adj, u, None)
    return map_put(adj, u, cons([v, fwd_p, edge], old))

# Build an undirected adjacency HAMT from all recorded rule, const-fold, and congruence proof edges.
def xao_build_adj_loop(pf: list[list[Any]], adj: XaoUniqAdjMap) -> XaoUniqAdjMap:
    if (pf is None):
        return adj
    else:
        edge = head(pf)
        u = al_at(edge, 0)
        v = al_at(edge, 1)
        adj1: XaoUniqAdjMap = xao_add_adj_lin(u, v, True, edge, adj)
        adj2: XaoUniqAdjMap = xao_add_adj_lin(v, u, None, edge, adj1)
        return xao_build_adj_loop(tail(pf), adj2)

# Reconstruct the shortest proof-edge path from BFS parent pointers.
def xao_trace_bfs(node: int, par: XaoBfsParMap, acc: list[tuple[bool, list[Any]]]) -> list[tuple[bool, list[Any]]]:
    hit = par.get(node)
    if (hit is None):
        return acc
    else:
        return xao_trace_bfs(head(hit), par, cons(tail(hit), acc))

# Two-stack BFS loop over the e-graph proof adjacency graph to find a shortest rewrite witness path from source to extracted e-node.
def xao_bfs_step(nbrs: list[list[Any]], cur: int, qfront: XaoIntList, qback: XaoIntList, dst: int, adj: XaoAdjMap, vis: XaoUniqIntSet, par: XaoUniqBfsParMap) -> list[tuple[bool, list[Any]]]:
    if (not (nbrs is None)):
        rec = head(nbrs)
        nb = al_at(rec, 0)
        if (nb in vis):
            return xao_bfs_step(tail(nbrs), cur, qfront, qback, dst, adj, vis, par)
        else:
            nvis: XaoUniqIntSet = map_put(vis, nb, True)
            steprec = cons(cur, cons(al_at(rec, 1), al_at(rec, 2)))
            npar: XaoUniqBfsParMap = map_put(par, nb, steprec)
            if al_num_eq(nb, dst):
                return xao_trace_bfs(dst, npar, None)
            else:
                return xao_bfs_step(tail(nbrs), cur, qfront, cons(nb, qback), dst, adj, nvis, npar)
    elif (not (qfront is None)):
        ncur = head(qfront)
        return xao_bfs_step(al_map_get_or(adj, ncur, None), ncur, tail(qfront), qback, dst, adj, vis, par)
    elif (not (qback is None)):
        nf = reverse(qback)
        return xao_bfs_step(al_map_get_or(adj, head(nf), None), head(nf), tail(nf), None, dst, adj, vis, par)
    else:
        return None

# Find a shortest sequence of proof edges connecting two node IDs in the proof forest.
def xao_bfs_path(src: int, dst: int, adj: XaoAdjMap) -> list[tuple[bool, list[Any]]]:
    if al_num_eq(src, dst):
        return None
    else:
        v0: XaoUniqIntSet = map_put({}, src, True)
        return xao_bfs_step(al_map_get_or(adj, src, None), src, None, None, dst, adj, v0, {})

# Resolve a list of e-node IDs to their concrete S-expressions for congruence step lifting.
def xao_exprs_of_nids(nids, rawtbl, acc):
    if (nids is None):
        return reverse(acc)
    else:
        return xao_exprs_of_nids(tail(nids), rawtbl, cons(xao_nd_expr(rawtbl.get(head(nids))), acc))

# Lift sub-expression rewrite steps into an enclosing N-ary operator application context.
def xao_lift_arg_steps(op, rev_prefix, suffix, steps, acc):
    if (steps is None):
        return reverse(acc)
    else:
        st = head(steps)
        sfrom = nth(0, st)
        sto = nth(1, st)
        srule = nth(2, st)
        sdir = nth(3, st)
        nfrom = cons(op, xao_rev_append(rev_prefix, cons(sfrom, suffix)))
        nto = cons(op, xao_rev_append(rev_prefix, cons(sto, suffix)))
        return xao_lift_arg_steps(op, rev_prefix, suffix, tail(steps), cons([nfrom, nto, srule, sdir], acc))

# Lift only changed arguments, carrying a reversed output list so each lifted step is appended once.
def xao_expand_cong_args(op, a_rem, b_rem, rev_prefix, adj, rawtbl, depth, rev_steps):
    if ((a_rem is None) or (b_rem is None)):
        return reverse(rev_steps)
    else:
        ai = head(a_rem)
        bi = head(b_rem)
        tail_a = tail(a_rem)
        tail_b = tail(b_rem)
        sub = xao_explain_nodes(ai, bi, adj, rawtbl, al_wrap((depth - 1)))
        next = (
            rev_steps
            if (sub is None)
            else xao_rev_append(
                xao_lift_arg_steps(op, rev_prefix, xao_exprs_of_nids(tail_a, rawtbl, None), sub, None),
                rev_steps
            )
        )
        bexpr = xao_nd_expr(rawtbl.get(bi))
        return xao_expand_cong_args(op, tail_a, tail_b, cons(bexpr, rev_prefix), adj, rawtbl, depth, next)

# Expand one proof-forest edge into concrete rewrite steps (direct rule/fold or congruence expansion).
def xao_expand_one_edge(fwd_p, edge, adj, rawtbl, depth):
    kind = al_at(edge, 2)
    u = al_at(edge, 0)
    v = al_at(edge, 1)
    if (al_eq(kind, sym("rule")) or al_eq(kind, sym("const-fold"))):
        src = (u if al_truthy(fwd_p) else v)
        dst = (v if al_truthy(fwd_p) else u)
        rname = al_at(edge, 3)
        dir = (al_at(edge, 4) if al_truthy(fwd_p) else xao_flip_dir(al_at(edge, 4)))
        tu = xao_nd_expr(rawtbl.get(src))
        tv = xao_nd_expr(rawtbl.get(dst))
        if al_equal(tu, tv):
            return None
        else:
            return [[tu, tv, rname, dir]]
    else:
        n1 = (u if al_truthy(fwd_p) else v)
        n2 = (v if al_truthy(fwd_p) else u)
        e1 = xao_nd_enode(rawtbl.get(n1))
        e2 = xao_nd_enode(rawtbl.get(n2))
        if (al_eq(head(e1), sym("app")) and al_eq(head(e2), sym("app"))):
            return xao_expand_cong_args(nth(1, e1), nth(2, e1), nth(2, e2), None, adj, rawtbl, depth, None)
        else:
            return None

# Flatten proof edges in order without re-copying the accumulated prefix on each edge.
def xao_expand_path(path, adj, rawtbl, depth, rev_steps):
    if (path is None):
        return reverse(rev_steps)
    else:
        rec = head(path)
        sub = xao_expand_one_edge(head(rec), tail(rec), adj, rawtbl, depth)
        return xao_expand_path(tail(path), adj, rawtbl, depth, xao_rev_append(sub, rev_steps))

# Generate an equational rewrite step sequence between two e-node IDs up to a recursion depth cap.
def xao_explain_nodes(u, v, adj, rawtbl, depth):
    if (al_num_eq(u, v) or (depth <= 0)):
        return None
    else:
        tu = xao_nd_expr(rawtbl.get(u))
        tv = xao_nd_expr(rawtbl.get(v))
        if al_equal(tu, tv):
            return None
        else:
            path = xao_bfs_path(u, v, adj)
            return xao_expand_path(path, adj, rawtbl, depth, None)

# Record each step's destination expression mapped to its latest `(index . tail)` for O(K) cycle pruning.
# local
def xao_index_step_tails(steps, idx: int, acc):
    if (steps is None):
        return acc
    else:
        st = head(steps)
        return xao_index_step_tails(tail(steps), al_wrap((idx + 1)), map_put(acc, nth(1, st), cons(idx, tail(steps))))

# Single-pass O(K) loop excision jumping directly past the last step that returns to `src`.
# local
def xao_prune_steps_indexed(steps, idx: int, last_tail, acc):
    if (steps is None):
        return reverse(acc)
    else:
        st = head(steps)
        hit = al_map_get_or(last_tail, nth(0, st), None)
        if ((not (hit is None)) and (head(hit) >= idx)):
            return xao_prune_steps_indexed(tail(hit), al_wrap((head(hit) + 1)), last_tail, acc)
        else:
            return xao_prune_steps_indexed(tail(steps), al_wrap((idx + 1)), last_tail, cons(st, acc))

# Excise redundant rewrite loops from a generated proof step chain in O(K) time.
def xao_prune_steps(steps, acc):
    if (steps is None):
        return reverse(acc)
    else:
        return xao_prune_steps_indexed(steps, 0, xao_index_step_tails(steps, 0, {}), acc)

# Extract a pruned, shortest-path equational proof certificate between original and extracted e-nodes.
def xao_explain(src, dst, eg):
    adj = xao_build_adj_loop(xao_eg_pedges(eg), {})
    rawsteps = xao_explain_nodes(src, dst, adj, xao_eg_raw(eg), 64)
    return xao_prune_steps(rawsteps, None)

