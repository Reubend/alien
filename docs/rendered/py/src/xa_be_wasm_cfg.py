# [Alien pure view (python) | 214 fns, 0 structs | 5 effectful]
# effects: sys-exec=2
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Append unique elements of `xs` onto `acc` (preserving order of first appearance).
# local
def xa_be_wasm_scfg_uniq(xs, seen, acc):
    if (xs is None):
        return reverse(acc)
    elif (not (seen.get(head(xs)) is None)):
        return xa_be_wasm_scfg_uniq(tail(xs), seen, acc)
    else:
        return xa_be_wasm_scfg_uniq(tail(xs), map_put(seen, head(xs), True), cons(head(xs), acc))

# Build unique block-index successor map `bi -> (list succ-idx ...)` for blocks `i..nb-1`.
# local
def xa_be_wasm_scfg_succs(blks, i, nb, bidx, m):
    if (i >= nb):
        return m
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, i))
        s0 = (None if (tm is None) else xa_be_wasm_names_to_idx(xa_be_wasm_term_succs(tm), bidx, None))
        return xa_be_wasm_scfg_succs(blks, al_wrap((i + 1)), nb, bidx, map_put(m, i, xa_be_wasm_scfg_uniq(s0, {}, None)))

# Push unvisited children of `u` onto DFS stack and record active-stack back-edges `(u . v)`.
# local
def xa_be_wasm_scfg_dfs_kids(u, kids, vis, on_stk, push_rev, back):
    if (kids is None):
        return cons(push_rev, back)
    else:
        v = head(kids)
        if (not (on_stk.get(v) is None)):
            return xa_be_wasm_scfg_dfs_kids(u, tail(kids), vis, on_stk, push_rev, cons(cons(u, v), back))
        elif (vis.get(v) is None):
            return xa_be_wasm_scfg_dfs_kids(u, tail(kids), vis, on_stk, cons(cons(sym("enter"), v), push_rev), back)
        else:
            return xa_be_wasm_scfg_dfs_kids(u, tail(kids), vis, on_stk, push_rev, back)

# Prepend reversed list `xs` onto `ys` (preserving original order of `xs` at front of `ys`).
# local
def xa_be_wasm_scfg_push_rev(xs, ys):
    if (xs is None):
        return ys
    else:
        return xa_be_wasm_scfg_push_rev(tail(xs), cons(head(xs), ys))

# Iterative DFS from block 0 producing `(list rpo vis back-edges)`.
# local
def xa_be_wasm_scfg_dfs(stk, succs, vis, on_stk, rpo, back):
    if (stk is None):
        return [rpo, vis, back]
    else:
        top = head(stk)
        rem = tail(stk)
        tag = head(top)
        u = tail(top)
        if al_eq(tag, sym("exit")):
            return xa_be_wasm_scfg_dfs(rem, succs, vis, map_put(on_stk, u, None), cons(u, rpo), back)
        elif (not (vis.get(u) is None)):
            return xa_be_wasm_scfg_dfs(rem, succs, vis, on_stk, rpo, back)
        else:
            vis1 = map_put(vis, u, True)
            on1 = map_put(on_stk, u, True)
            kr = xa_be_wasm_scfg_dfs_kids(u, succs.get(u), vis1, on1, None, back)
            stk1 = xa_be_wasm_scfg_push_rev(reverse(head(kr)), cons(cons(sym("exit"), u), rem))
            return xa_be_wasm_scfg_dfs(stk1, succs, vis1, on1, rpo, tail(kr))

# Map each reachable block index in `rpo` to its RPO number `0..nr-1`, returning the `orig-bi -> rpo-idx` map.
# local
def xa_be_wasm_scfg_rpo_pos(rpo, i, m):
    if (rpo is None):
        return m
    else:
        return xa_be_wasm_scfg_rpo_pos(tail(rpo), al_wrap((i + 1)), map_put(m, head(rpo), i))

# Remap a single successor list from original block indices to RPO indices.
# local
def xa_be_wasm_scfg_map_idxs(xs, rpos, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ri = rpos.get(head(xs))
        return xa_be_wasm_scfg_map_idxs(tail(xs), rpos, (acc if (ri is None) else cons(ri, acc)))

# Record RPO predecessor `u` onto every RPO successor in `vs` inside `rpreds`.
# local
def xa_be_wasm_scfg_add_preds(u, vs, rpreds):
    if (vs is None):
        return rpreds
    else:
        v = head(vs)
        cur = rpreds.get(v)
        return xa_be_wasm_scfg_add_preds(u, tail(vs), map_put(rpreds, v, cons(u, (None if (cur is None) else cur))))

# Populate RPO-indexed `rsuccs` and `rpreds` across `rpo` list from index `ri`.
# local
def xa_be_wasm_scfg_rgraph(rpo, ri, rpos, succs, rsuccs, rpreds):
    if (rpo is None):
        return cons(rsuccs, rpreds)
    else:
        vs = xa_be_wasm_scfg_map_idxs(succs.get(head(rpo)), rpos, None)
        return xa_be_wasm_scfg_rgraph(tail(rpo), al_wrap((ri + 1)), rpos, succs, map_put(rsuccs, ri, vs), xa_be_wasm_scfg_add_preds(ri, vs, rpreds))

# Intersect two dominator tree paths in RPO indices (`a`, `b`) until they meet.
# local
def xa_be_wasm_scfg_dom_inter(a, b, idom):
    if al_num_eq(a, b):
        return a
    elif (a > b):
        return xa_be_wasm_scfg_dom_inter(idom.get(a), b, idom)
    else:
        return xa_be_wasm_scfg_dom_inter(a, idom.get(b), idom)

# Compute candidate immediate dominator of RPO node `i` from its processed predecessors `ps`.
# local
def xa_be_wasm_scfg_idom_node(ps, idom, cur):
    if (ps is None):
        return cur
    else:
        p = head(ps)
        if (idom.get(p) is None):
            return xa_be_wasm_scfg_idom_node(tail(ps), idom, cur)
        elif (cur is None):
            return xa_be_wasm_scfg_idom_node(tail(ps), idom, p)
        else:
            return xa_be_wasm_scfg_idom_node(tail(ps), idom, xa_be_wasm_scfg_dom_inter(p, cur, idom))

# One Cooper-Harvey-Kennedy sweep updating `idom` across RPO indices `1..nr-1`.
# local
def xa_be_wasm_scfg_idom_sweep(i, nr, rpreds, idom, changed):
    if (i >= nr):
        return cons(idom, changed)
    else:
        ni = xa_be_wasm_scfg_idom_node(rpreds.get(i), idom, None)
        old = idom.get(i)
        ch = (al_bool((not (ni is None))) and al_bool((not al_equal(ni, old))))
        return xa_be_wasm_scfg_idom_sweep(al_wrap((i + 1)), nr, rpreds, (map_put(idom, i, ni) if al_truthy(ch) else idom), (changed if al_truthy(changed) else ch))

# Iterate dominator sweeps until fixed point.
# local
def xa_be_wasm_scfg_idom_fix(nr, rpreds, idom):
    r = xa_be_wasm_scfg_idom_sweep(1, nr, rpreds, idom, None)
    if al_truthy(tail(r)):
        return xa_be_wasm_scfg_idom_fix(nr, rpreds, head(r))
    else:
        return head(r)

# True when RPO node `a` dominates RPO node `b` in dominator tree `idom`.
# local
def xa_be_wasm_scfg_dom_p(a, b, idom):
    if al_num_eq(a, b):
        return True
    elif ((b < a) or al_num_eq(b, 0)):
        return None
    else:
        return xa_be_wasm_scfg_dom_p(a, idom.get(b), idom)

# Verify reducibility: every DFS retreating edge `(u . v)` must have `v` dominating `u`.
# local
def xa_be_wasm_scfg_red_p(back, rpos, idom):
    if (back is None):
        return True
    elif al_truthy(xa_be_wasm_scfg_dom_p(rpos.get(tail(head(back))), rpos.get(head(head(back))), idom)):
        return xa_be_wasm_scfg_red_p(tail(back), rpos, idom)
    else:
        return None

# Partition outgoing edges of RPO node `u` into DAG edges (`dsuccs`/`indeg`) and natural back-edges (`nbacks`).
# local
def xa_be_wasm_scfg_split_u(u, vs, idom, dacc, indeg, nbacks):
    if (vs is None):
        return [reverse(dacc), indeg, nbacks]
    else:
        v = head(vs)
        if al_truthy(xa_be_wasm_scfg_dom_p(v, u, idom)):
            return xa_be_wasm_scfg_split_u(u, tail(vs), idom, dacc, indeg, cons(cons(u, v), nbacks))
        else:
            c = indeg.get(v)
            return xa_be_wasm_scfg_split_u(u, tail(vs), idom, cons(v, dacc), map_put(indeg, v, (1 if (c is None) else al_wrap((c + 1)))), nbacks)

# Partition all edges across RPO nodes `i..nr-1` into `(list dsuccs indeg nbacks)`.
# local
def xa_be_wasm_scfg_split_edges(i, nr, rsuccs, idom, dsuccs, indeg, nbacks):
    if (i >= nr):
        return [dsuccs, indeg, nbacks]
    else:
        r = xa_be_wasm_scfg_split_u(i, rsuccs.get(i), idom, None, indeg, nbacks)
        return xa_be_wasm_scfg_split_edges(al_wrap((i + 1)), nr, rsuccs, idom, map_put(dsuccs, i, nth(0, r)), nth(1, r), nth(2, r))

# Backward BFS collecting all RPO nodes belonging to the natural loop of `(u -> h)` into `body`.
# local
def xa_be_wasm_scfg_loop_bfs(wl, rpreds, body):
    if (wl is None):
        return body
    else:
        ps = rpreds.get(head(wl))
        return xa_be_wasm_scfg_loop_bfs_ps(ps, tail(wl), rpreds, body)

# Push unvisited predecessors `ps` onto backward BFS worklist `wl` and `body` set.
# local
def xa_be_wasm_scfg_loop_bfs_ps(ps, wl, rpreds, body):
    if (ps is None):
        return xa_be_wasm_scfg_loop_bfs(wl, rpreds, body)
    else:
        p = head(ps)
        if (body.get(p) is None):
            return xa_be_wasm_scfg_loop_bfs_ps(tail(ps), cons(p, wl), rpreds, map_put(body, p, True))
        else:
            return xa_be_wasm_scfg_loop_bfs_ps(tail(ps), wl, rpreds, body)

# Build natural loop body sets `loops[h]` for every natural back-edge `(u . h)` in `nbacks`.
# local
def xa_be_wasm_scfg_build_loops(nbacks, rpreds, loops):
    if (nbacks is None):
        return loops
    else:
        u = head(head(nbacks))
        h = tail(head(nbacks))
        cur = (lambda b: (map_put({}, h, True) if (b is None) else b))(loops.get(h))
        b1 = (xa_be_wasm_scfg_loop_bfs([u], rpreds, map_put(cur, u, True)) if (cur.get(u) is None) else cur)
        return xa_be_wasm_scfg_build_loops(tail(nbacks), rpreds, map_put(loops, h, b1))

# Find the innermost enclosing loop header `h != x` containing `x` (or -1 if top-level).
# local
def xa_be_wasm_scfg_parent_of(x, hs, loops, best, best_sz):
    if (hs is None):
        return best
    else:
        h = head(hs)
        b = loops.get(h)
        sz = al_len(b)
        if ((not al_num_eq(h, x)) and (not (b.get(x) is None)) and (sz < best_sz)):
            return xa_be_wasm_scfg_parent_of(x, tail(hs), loops, h, sz)
        else:
            return xa_be_wasm_scfg_parent_of(x, tail(hs), loops, best, best_sz)

# Map every RPO node `0..nr-1` to its innermost enclosing scope (`-1` or parent loop header).
# local
def xa_be_wasm_scfg_parents(i, nr, hs, loops, m):
    if (i >= nr):
        return m
    else:
        return xa_be_wasm_scfg_parents(al_wrap((i + 1)), nr, hs, loops, map_put(m, i, xa_be_wasm_scfg_parent_of(i, hs, loops, -1, 1000000000)))

# Pick the best ready node from queue `rq`: defer cold dead-end blocks (`dsuccs == nil`), else smallest RPO index.
# local
def xa_be_wasm_scfg_pick_best(rq, cold, dsuccs, best):
    if (rq is None):
        return best
    else:
        x = head(rq)
        xc = (al_bool((not (cold.get(x) is None))) and al_bool((dsuccs.get(x) is None)))
        bc = (
            True
            if (best is None)
            else (al_bool((not (cold.get(best) is None))) and al_bool((dsuccs.get(best) is None)))
        )
        better = (
            True
            if (best is None)
            else al_or((bc if (not al_truthy(xc)) else None), lambda: (al_eq(xc, bc) and al_bool((x < best))))
        )
        return xa_be_wasm_scfg_pick_best(tail(rq), cold, dsuccs, (x if al_truthy(better) else best))

# Remove element `target` from list `xs`.
# local
def xa_be_wasm_scfg_del(xs, target, acc):
    if (xs is None):
        return reverse(acc)
    elif al_num_eq(head(xs), target):
        return xa_be_wasm_scfg_push_rev(acc, tail(xs))
    else:
        return xa_be_wasm_scfg_del(tail(xs), target, cons(head(xs), acc))

# Decrement DAG in-degrees of `vs` and enqueue newly zero-in-degree nodes into their scope's ready queue.
# local
def xa_be_wasm_scfg_release(vs, indeg, ready, parents):
    if (vs is None):
        return cons(indeg, ready)
    else:
        v = head(vs)
        d = al_wrap((indeg.get(v) - 1))
        ind1 = map_put(indeg, v, d)
        if al_num_eq(d, 0):
            sc = parents.get(v)
            rq = ready.get(sc)
            return xa_be_wasm_scfg_release(tail(vs), ind1, map_put(ready, sc, cons(v, (None if (rq is None) else rq))), parents)
        else:
            return xa_be_wasm_scfg_release(tail(vs), ind1, ready, parents)

# Scope-respecting Kahn topological sort emitting every natural loop contiguously: `(list ord lstart lend)`.
# local
def xa_be_wasm_scfg_kahn(active, ready, indeg, dsuccs, loops, parents, cold, pos, emitted, lstart, lend):
    if (active is None):
        return [reverse(emitted), lstart, lend]
    else:
        sc = head(active)
        rq = ready.get(sc)
        if (rq is None):
            return xa_be_wasm_scfg_kahn(tail(active), ready, indeg, dsuccs, loops, parents, cold, pos, emitted, lstart, (map_put(lend, sc, al_wrap((pos - 1))) if (sc >= 0) else lend))
        else:
            u = xa_be_wasm_scfg_pick_best(rq, cold, dsuccs, None)
            rdy0 = map_put(ready, sc, xa_be_wasm_scfg_del(rq, u, None))
            rel = xa_be_wasm_scfg_release(dsuccs.get(u), indeg, rdy0, parents)
            is_hdr = al_bool((not (loops.get(u) is None)))
            return xa_be_wasm_scfg_kahn((cons(u, active) if al_truthy(is_hdr) else active), tail(rel), head(rel), dsuccs, loops, parents, cold, al_wrap((pos + 1)), cons(u, emitted), (map_put(lstart, u, pos) if al_truthy(is_hdr) else lstart), lend)

# Map RPO indices `0..nr-1` to whether the corresponding original block carries `(attrs cold)`.
# local
def xa_be_wasm_scfg_cold_map(rpo, ri, blks, m):
    if (rpo is None):
        return m
    else:
        b = xa_air_v_blk_at(blks, head(rpo))
        return xa_be_wasm_scfg_cold_map(tail(rpo), al_wrap((ri + 1)), blks, (map_put(m, ri, True) if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold")) else m))

# Build reordered block list from Kahn RPO order `ord` and RPO-to-orig vector `rpo-vec`.
# local
def xa_be_wasm_scfg_reorder_blks(ord, rpo_vec, blks, acc):
    if (ord is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_be_wasm_scfg_reorder_blks(tail(ord), rpo_vec, blks, cons(xa_air_v_blk_at(blks, al_vec_ref(rpo_vec, head(ord))), acc))

# Translate `lstart`/`lend` from RPO header keys to new emitted positions `new-pos -> new-end`.
# local
def xa_be_wasm_scfg_remap_loops(hs, lstart, lend, m):
    if (hs is None):
        return m
    else:
        h = head(hs)
        s = lstart.get(h)
        e = lend.get(h)
        return xa_be_wasm_scfg_remap_loops(tail(hs), lstart, lend, (m if ((s is None) or (e is None)) else map_put(m, s, e)))

# Certify every edge `u -> v` of `blks1` is either strictly forward (`v > u`) or a back-edge inside `[v, lend[v]]`.
# local
def xa_be_wasm_scfg_cert_vs(u, vs, lend):
    if (vs is None):
        return True
    elif (head(vs) > u):
        return xa_be_wasm_scfg_cert_vs(u, tail(vs), lend)
    elif al_truthy((lambda e: (al_bool((not (e is None))) and al_bool((u <= e))))(lend.get(head(vs)))):
        return xa_be_wasm_scfg_cert_vs(u, tail(vs), lend)
    else:
        return None

# Certify all blocks `i..nr-1` in `blks1` satisfy the structured edge invariant.
# local
def xa_be_wasm_scfg_cert_edges(i, nr, succs1, lend):
    if (i >= nr):
        return True
    elif al_truthy(xa_be_wasm_scfg_cert_vs(i, succs1.get(i), lend)):
        return xa_be_wasm_scfg_cert_edges(al_wrap((i + 1)), nr, succs1, lend)
    else:
        return None

# Certify loop intervals `lend` are pairwise disjoint or strictly nested (`h1 < h2` -> `e1 < h2` or `e2 <= e1`).
# local
def xa_be_wasm_scfg_cert_pair(h1, e1, hs, lend):
    if (hs is None):
        return True
    else:
        h2 = head(hs)
        e2 = lend.get(h2)
        ok = (True if al_num_eq(h1, h2) else ((al_bool((e1 < h2)) or al_bool((e2 <= e1))) if (h1 < h2) else (al_bool((e2 < h1)) or al_bool((e1 <= e2)))))
        if al_truthy(ok):
            return xa_be_wasm_scfg_cert_pair(h1, e1, tail(hs), lend)
        else:
            return None

# Certify all loop intervals in `hs` are properly nested.
# local
def xa_be_wasm_scfg_cert_loops(hs, all_hs, lend):
    if (hs is None):
        return True
    elif al_truthy(xa_be_wasm_scfg_cert_pair(head(hs), lend.get(head(hs)), all_hs, lend)):
        return xa_be_wasm_scfg_cert_loops(tail(hs), all_hs, lend)
    else:
        return None

# Mark forward targets `j >= min-j` in `blks1` needing a structured `(block` label, skipping inlined diamond joins.
# local
def xa_be_wasm_scfg_mark_vs(vs, min_j, skip_j, m):
    if (vs is None):
        return m
    else:
        v = head(vs)
        return xa_be_wasm_scfg_mark_vs(tail(vs), min_j, skip_j, (map_put(m, v, True) if ((v >= min_j) and (not al_equal(v, skip_j))) else m))

# Collect all forward label targets across blocks `i..nr-1` of `blks1`.
# local
def xa_be_wasm_scfg_need_lbls(blks1, succs1, inlif, i, nr, m):
    if (i >= nr):
        return m
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks1, i))
        min_j = (
            al_wrap((i + 1))
            if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "switch"))
            else al_wrap((i + 2))
        )
        il = inlif.get(i)
        is2 = (al_bool((not (il is None))) and pairp(tail(tail(tail(tail(il))))))
        m1 = (
            m
            if al_truthy(is2)
            else xa_be_wasm_scfg_mark_vs(succs1.get(i), min_j, (None if (il is None) else nth(1, il)), m)
        )
        return xa_be_wasm_scfg_need_lbls(blks1, succs1, inlif, (al_wrap((i + 3)) if al_truthy(is2) else al_wrap((i + 1))), nr, m1)

# Build a set of block indices that are the closing end of any loop in `lend`.
# local
def xa_be_wasm_scfg_end_set(hs, lend, m):
    if (hs is None):
        return m
    else:
        return xa_be_wasm_scfg_end_set(tail(hs), lend, map_put(m, lend.get(head(hs)), True))

# True when `mid`'s terminator can be emitted cleanly inline inside `(if 64 ... end)` falling through to `join`.
# local
def xa_be_wasm_scfg_inlif_tm_ok_p(tm, bidx1, mid, join):
    if (tm is None):
        return None
    else:
        op = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        if (al_equal(op, "trap") or al_equal(op, "ret") or al_equal(op, "unreachable")):
            return True
        elif al_equal(op, "jump"):
            return al_bool(al_num_eq(bidx1.get(xa_air_v_op_arg1(head(args))), join))
        elif al_equal(op, "br"):
            bt = nth(1, args)
            bf = nth(2, args)
            ti = bidx1.get(xa_air_v_op_arg1(bt))
            fi = bidx1.get(xa_air_v_op_arg1(bf))
            return (
                (
                    al_bool(al_num_eq(ti, join)) and
                    (
                        al_bool((not al_num_eq(fi, join))) and
                        (al_bool((not al_num_eq(fi, mid))) and al_bool((xa_air_v_op_arg2(bf) is None)))
                    )
                ) or
                (
                    al_bool(al_num_eq(fi, join)) and
                    (
                        al_bool((not al_num_eq(ti, join))) and
                        (al_bool((not al_num_eq(ti, mid))) and al_bool((xa_air_v_op_arg2(bt) is None)))
                    )
                )
            )
        else:
            return None

# Detect 1-block acyclic `if` diamonds `(bi, mid=bi+1, join=bi+2)` eligible for inline `(if 64 ... end)` emission.
# local
def xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, i, nr, inlif, skip):
    if (al_wrap((i + 2)) >= nr):
        return cons(inlif, skip)
    elif (not (skip.get(i) is None)):
        return xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1)), nr, inlif, skip)
    else:
        bi = i
        mid = al_wrap((i + 1))
        join = al_wrap((i + 2))
        tm = xa_air_blk_term(xa_air_v_blk_at(blks1, bi))
        ok0 = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_be_wasm_scfg_inlif_tm_ok_p(xa_air_blk_term(xa_air_v_blk_at(blks1, mid)), bidx1, mid, join)
                                        if (ends.get(mid) is None)
                                        else None
                                    )
                                    if (ends.get(bi) is None)
                                    else None
                                )
                                if (lend.get(join) is None)
                                else None
                            )
                            if (lend.get(mid) is None)
                            else None
                        )
                        if (xa_air_blk_params(xa_air_v_blk_at(blks1, mid)) is None)
                        else None
                    )
                    if al_equal(preds1.get(mid), [bi])
                    else None
                )
                if al_equal(str(xa_air_term_op(tm)), "br")
                else None
            )
            if (not (tm is None))
            else None
        )
        if (not al_truthy(ok0)):
            il2 = xa_be_wasm_scfg_inlif2_try(blks1, bidx1, preds1, lend, ends, bi, nr)
            if (not (il2 is None)):
                return xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 3)), nr, map_put(inlif, bi, il2), map_put(map_put(skip, al_wrap((bi + 1)), True), al_wrap((bi + 2)), True))
            else:
                return xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1)), nr, inlif, skip)
        else:
            args = xa_air_term_args(tm)
            bt = nth(1, args)
            bf = nth(2, args)
            ti = bidx1.get(xa_air_v_op_arg1(bt))
            fi = bidx1.get(xa_air_v_op_arg1(bf))
            case1 = (
                al_bool(al_num_eq(ti, join)) and
                (al_bool(al_num_eq(fi, mid)) and al_bool((xa_air_v_op_arg2(bf) is None)))
            )
            case2 = (
                al_bool(al_num_eq(fi, join)) and
                (al_bool(al_num_eq(ti, mid)) and al_bool((xa_air_v_op_arg2(bt) is None)))
            )
            if (al_truthy(case1) or al_truthy(case2)):
                ej = (bt if al_truthy(case1) else bf)
                inv_p = case1
                return xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 2)), nr, map_put(inlif, bi, [mid, join, ej, inv_p]), map_put(skip, mid, True))
            else:
                return xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1)), nr, inlif, skip)

# Build `(cons inlif inlif-skip)` map of inlineable 1-block acyclic `if` diamonds for `blks1`.
# local
def xa_be_wasm_scfg_inlif_plan(blks1, bidx1, succs1, lend, nr):
    preds1 = xa_be_wasm_scfg_preds_from_succs(0, nr, succs1, {})
    ends = xa_be_wasm_scfg_end_set(map_keys(lend), lend, {})
    return xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, 0, nr, {}, {})

# Build predecessor map `preds[v]` from successor map `succs[i]` across `i..nr-1`.
# local
def xa_be_wasm_scfg_preds_from_succs(i, nr, succs, preds):
    if (i >= nr):
        return preds
    else:
        return xa_be_wasm_scfg_preds_from_succs(al_wrap((i + 1)), nr, succs, xa_be_wasm_scfg_add_preds(i, succs.get(i), preds))

# Emit the terminator of an inlined `mid` block inside `(if 64 ... end)` at nesting offset `d = 1`, falling out to `join`.
# local
def xa_be_wasm_scfg_emit_mid_term(tm, mid, join, fx, mc, acc):
    op = str(xa_air_term_op(tm))
    args = xa_air_term_args(tm)
    if al_equal(op, "jump"):
        return xa_be_wasm_edge_copy(head(args), join, fx, mc, acc)
    elif al_equal(op, "br"):
        c0 = nth(0, args)
        bt = nth(1, args)
        bf = nth(2, args)
        ti = xa_be_wasm_edge_idx(bt, fx)
        other = (bf if al_num_eq(ti, join) else bt)
        jedge = (bt if al_num_eq(ti, join) else bf)
        r0 = xa_be_wasm_push_br_cond(c0, al_bool(al_num_eq(ti, join)), fx, mc, acc)
        a1 = xa_be_wasm_brif(other, mid, 1, fx, head(r0))
        return xa_be_wasm_edge_copy(jedge, join, fx, tail(r0), a1)
    else:
        return xa_be_wasm_lower_term(tm, mid, fx, mc, acc)

# Emit block `bi` together with its inlined 1-arm or 2-arm diamond (`select` when pure 1-param, else `if 64`).
def xa_be_wasm_scfg_emit_inlif(blks, bi, il, fx, mc, acc):
    if pairp(tail(tail(tail(tail(il))))):
        return xa_be_wasm_scfg_emit_inlif2(blks, bi, il, fx, mc, acc)
    else:
        mid = nth(0, il)
        join = nth(1, il)
        ej = nth(2, il)
        inv_p = nth(3, il)
        b0 = xa_air_v_blk_at(blks, bi)
        i0 = xa_air_blk_insts(b0)
        r0 = xa_be_wasm_emit_insts(i0, 0, xa_air_v_ninsts(i0), bi, fx, mc, acc)
        bm = xa_air_v_blk_at(blks, mid)
        c0 = nth(0, xa_air_term_args(xa_air_blk_term(b0)))
        sel = xa_be_wasm_scfg_try_select(bm, join, ej, c0, inv_p, fx, tail(r0), head(r0))
        if (not (sel is None)):
            return sel
        else:
            r1 = xa_be_wasm_edge_copy(ej, join, fx, tail(r0), head(r0))
            r2 = xa_be_wasm_push_br_cond(c0, inv_p, fx, tail(r1), head(r1))
            im = xa_air_blk_insts(bm)
            r3 = xa_be_wasm_emit_insts(
                im,
                0,
                xa_air_v_ninsts(im),
                mid,
                map_put(fx, "cur-bi", mid),
                tail(r2),
                xa_obj_wasm_if(64, head(r2))
            )
            r4 = xa_be_wasm_scfg_emit_mid_term(xa_air_blk_term(bm), mid, join, map_put(fx, "cur-bi", mid), tail(r3), head(r3))
            return cons(xa_obj_wasm_end(head(r4)), tail(r4))

# Find largest loop header `h < t` with `t <= lend[h]`, or `-1` if `t` belongs to root scope.
# local
def xa_be_wasm_scfg_owner(t0, hs, lend, best):
    if (hs is None):
        return best
    else:
        h = head(hs)
        e = lend.get(h)
        return xa_be_wasm_scfg_owner(t0, tail(hs), lend, (h if ((h < t0) and (t0 <= e) and (h > best)) else best))

# Insert integer `x` into descending-sorted list `xs`.
# local
def xa_be_wasm_scfg_ins_desc(x, xs, acc):
    if (xs is None):
        return xa_be_wasm_scfg_push_rev(acc, [x])
    elif (x > head(xs)):
        return xa_be_wasm_scfg_push_rev(acc, cons(x, xs))
    else:
        return xa_be_wasm_scfg_ins_desc(x, tail(xs), cons(head(xs), acc))

# Group forward target blocks `ts` into `scope-targets[owner]`, sorted descending (largest opened outermost).
# local
def xa_be_wasm_scfg_scope_tgts(ts, hs, lend, m):
    if (ts is None):
        return m
    else:
        t0 = head(ts)
        ow = xa_be_wasm_scfg_owner(t0, hs, lend, -1)
        cur = (lambda c: (None if (c is None) else c))(m.get(ow))
        return xa_be_wasm_scfg_scope_tgts(tail(ts), hs, lend, map_put(m, ow, xa_be_wasm_scfg_ins_desc(t0, cur, None)))

# Mark all non-cold blocks inside any loop `[h, lend[h]]` into `m`.
# local
def xa_be_wasm_scfg_in_loop_range(i, e, blks1, m):
    if (i > e):
        return m
    else:
        b = xa_air_v_blk_at(blks1, i)
        return xa_be_wasm_scfg_in_loop_range(al_wrap((i + 1)), e, blks1, (m if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold")) else map_put(m, i, True)))

# Build set of non-cold loop blocks across all loop headers `hs`.
# local
def xa_be_wasm_scfg_in_loops(hs, lend, blks1, m):
    if (hs is None):
        return m
    else:
        return xa_be_wasm_scfg_in_loops(tail(hs), lend, blks1, xa_be_wasm_scfg_in_loop_range(head(hs), lend.get(head(hs)), blks1, m))

# Plan reducible structured CFG for `blks`: returns `(list blks1 lend need-lbl scope-tgts in-loop-blks)` or `nil`.
def xa_be_wasm_scfg_plan(blks, nb, has_hnd):
    if (al_truthy(has_hnd) or (nb <= 0)):
        return None
    else:
        bidx0 = xa_be_wasm_bidx_loop(blks, 0, nb, {})
        succs0 = xa_be_wasm_scfg_succs(blks, 0, nb, bidx0, {})
        dr = xa_be_wasm_scfg_dfs([cons(sym("enter"), 0)], succs0, {}, {}, None, None)
        rpo = nth(0, dr)
        nr = xa_list_len(rpo)
        rpos = xa_be_wasm_scfg_rpo_pos(rpo, 0, {})
        rg = xa_be_wasm_scfg_rgraph(rpo, 0, rpos, succs0, {}, {})
        idom = xa_be_wasm_scfg_idom_fix(nr, tail(rg), map_put({}, 0, 0))
        if (not al_truthy(xa_be_wasm_scfg_red_p(nth(2, dr), rpos, idom))):
            return None
        else:
            sp = xa_be_wasm_scfg_split_edges(0, nr, head(rg), idom, {}, {}, None)
            loops = xa_be_wasm_scfg_build_loops(nth(2, sp), tail(rg), {})
            hs = map_keys(loops)
            parents = xa_be_wasm_scfg_parents(0, nr, hs, loops, {})
            cold = xa_be_wasm_scfg_cold_map(rpo, 0, blks, {})
            kr = xa_be_wasm_scfg_kahn([-1], map_put({}, -1, [0]), nth(1, sp), nth(0, sp), loops, parents, cold, 0, None, {}, {})
            ord = nth(0, kr)
            if (not (al_num_eq(xa_list_len(ord), nr) and pairp(ord) and al_num_eq(head(ord), 0))):
                return None
            else:
                blks1 = xa_be_wasm_scfg_reorder_blks(ord, xa_air_list_to_vec(rpo), blks, None)
                lend = xa_be_wasm_scfg_remap_loops(hs, nth(1, kr), nth(2, kr), {})
                bidx1 = xa_be_wasm_bidx_loop(blks1, 0, nr, {})
                succs1 = xa_be_wasm_scfg_succs(blks1, 0, nr, bidx1, {})
                lhs = map_keys(lend)
                if (al_truthy(xa_be_wasm_scfg_cert_edges(0, nr, succs1, lend)) and
                    al_truthy(xa_be_wasm_scfg_cert_loops(lhs, lhs, lend))):
                    ilp = xa_be_wasm_scfg_inlif_plan(blks1, bidx1, succs1, lend, nr)
                    nlbl = xa_be_wasm_scfg_need_lbls(blks1, succs1, head(ilp), 0, nr, {})
                    stgts = xa_be_wasm_scfg_scope_tgts(map_keys(nlbl), lhs, lend, {})
                    ilb = xa_be_wasm_scfg_in_loops(lhs, lend, blks1, {})
                    return [blks1, lend, nlbl, stgts, ilb, head(ilp), tail(ilp)]
                else:
                    return None

# Look up Wasm branch depth of `(cons kind target)` on label stack `lstack`, adding nesting offset `d`.
def xa_be_wasm_scfg_depth(kind, target, d, lstack):
    if (lstack is None):
        raise RuntimeError(("xa-be-wasm: missing structured label " + str(target)))
    elif (al_eq(head(head(lstack)), kind) and al_num_eq(tail(head(lstack)), target)):
        return d
    else:
        return xa_be_wasm_scfg_depth(kind, target, al_wrap((d + 1)), tail(lstack))

# Open `(block 64)` for each target in `ts` (already descending), pushing `(cons 'blk t)` onto `lstack`.
def xa_be_wasm_scfg_open_blks(ts, lstack, acc):
    if (ts is None):
        return cons(lstack, acc)
    else:
        return xa_be_wasm_scfg_open_blks(tail(ts), cons(cons(sym("blk"), head(ts)), lstack), xa_obj_wasm_block(64, acc))

# Close any loops on top of `lstack` whose `lend` equals `bi`.
def xa_be_wasm_scfg_close_loops(bi, lend, lstack, acc):
    if (pairp(lstack) and
        al_eq(head(head(lstack)), sym("loop")) and
        al_num_eq(lend.get(tail(head(lstack))), bi)):
        return xa_be_wasm_scfg_close_loops(bi, lend, tail(lstack), xa_obj_wasm_end(acc))
    else:
        return cons(lstack, acc)

# Emit a 2-version guarded SIMD loop (`if (all_in_bounds) { unchecked } else { checked } end`) for blocks `bi, bi+1`.
# local
def xa_be_wasm_scfg_emit_vlh(blks, bi, ve, ls1, a1, fx, mc):
    gr = xa_be_wasm_vlh_emit_guard(tail(ve), fx, mc, a1)
    ls_if = cons(cons(sym("if"), -1), ls1)
    ls_lp = cons(cons(sym("loop"), bi), ls_if)
    a_if = xa_obj_wasm_loop(64, xa_obj_wasm_if(64, head(gr)))
    fskip = xa_be_wasm_vlh_merge_skip(map_keys(head(ve)), head(ve), fx.get("mchk-skip"))
    fx_f = map_put(map_put(fx, "mchk-skip", fskip), "lstack", ls_lp)
    rf0 = xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, bi), bi, map_put(fx_f, "cur-bi", bi), tail(gr), a_if)
    rf1 = xa_be_wasm_emit_blk(
        xa_air_v_blk_at(blks, al_wrap((bi + 1))),
        al_wrap((bi + 1)),
        map_put(fx_f, "cur-bi", al_wrap((bi + 1))),
        tail(rf0),
        head(rf0)
    )
    a_el = xa_obj_wasm_loop(64, xa_obj_wasm_else(xa_obj_wasm_end(head(rf1))))
    fx_s = map_put(fx, "lstack", ls_lp)
    rs0 = xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, bi), bi, map_put(fx_s, "cur-bi", bi), tail(rf1), a_el)
    rs1 = xa_be_wasm_emit_blk(
        xa_air_v_blk_at(blks, al_wrap((bi + 1))),
        al_wrap((bi + 1)),
        map_put(fx_s, "cur-bi", al_wrap((bi + 1))),
        tail(rs0),
        head(rs0)
    )
    return cons(xa_obj_wasm_end(xa_obj_wasm_end(head(rs1))), tail(rs1))

# Emit blocks `bi..nb-1` of a certified structured CFG, maintaining exact Wasm label stack `lstack`.
# local
def xa_be_wasm_scfg_emit_blks(blks, bi, nb, lend, nlbl, stgts, inlif, iskip, lstack, fx, mc, acc):
    if (bi >= nb):
        if (lstack is None):
            return cons(acc, mc)
        else:
            raise RuntimeError("xa-be-wasm: unclosed structured CFG labels at end of function")
    elif (not (iskip.get(bi) is None)):
        return xa_be_wasm_scfg_emit_blks(blks, al_wrap((bi + 1)), nb, lend, nlbl, stgts, inlif, iskip, lstack, fx, mc, acc)
    else:
        close_b = (
            pairp(lstack) and
            (al_eq(head(head(lstack)), sym("blk")) and al_bool(al_num_eq(tail(head(lstack)), bi)))
        )
        _chk = (
            raise_err("xa-be-wasm: misaligned structured block label")
            if ((not (nlbl.get(bi) is None)) and (not al_truthy(close_b)))
            else True
        )
        ls1 = (tail(lstack) if al_truthy(close_b) else lstack)
        a1 = (xa_obj_wasm_end(acc) if al_truthy(close_b) else acc)
        is_lp = al_bool((not (lend.get(bi) is None)))
        sp = (fx.get("mchk-span") if al_truthy(is_lp) else None)
        gh = (
            (lambda gm: (None if (gm is None) else gm.get(bi)))(sp.get("ghoist"))
            if (al_truthy(is_lp) and (not (sp is None)) and (not al_truthy(xa_be_wasm_o(mc, "compact"))))
            else None
        )
        hlst = (
            (lambda lh: (None if (lh is None) else lh.get(bi)))(sp.get("lhoist"))
            if (al_truthy(is_lp) and (not (sp is None)))
            else None
        )
        ve = (
            (lambda vlh: (None if (vlh is None) else vlh.get(bi)))(sp.get("vlh"))
            if (al_truthy(is_lp) and
                (gh is None) and
                (hlst is None) and
                (not al_truthy(xa_be_wasm_o(mc, "compact"))) and
                (not (sp is None)) and
                (inlif.get(bi) is None) and
                (inlif.get(al_wrap((bi + 1))) is None) and
                (nlbl.get(al_wrap((bi + 1))) is None))
            else None
        )
        if (not (gh is None)):
            le = lend.get(bi)
            gr = xa_be_wasm_scfg_emit_guarded_loop(
                blks,
                bi,
                le,
                lend,
                nlbl,
                stgts,
                inlif,
                iskip,
                gh,
                ls1,
                fx,
                mc,
                a1
            )
            return xa_be_wasm_scfg_emit_blks(blks, al_wrap((le + 1)), nb, lend, nlbl, stgts, inlif, iskip, nth(0, gr), fx, nth(2, gr), nth(1, gr))
        elif (not (ve is None)):
            vr = xa_be_wasm_scfg_emit_vlh(blks, bi, ve, ls1, a1, fx, mc)
            vcl = xa_be_wasm_scfg_close_loops(al_wrap((bi + 1)), lend, ls1, head(vr))
            return xa_be_wasm_scfg_emit_blks(blks, al_wrap((bi + 2)), nb, lend, nlbl, stgts, inlif, iskip, head(vcl), fx, tail(vr), tail(vcl))
        else:
            hr = (cons(a1, mc) if (hlst is None) else xa_be_wasm_lhoist_emit_list(hlst, fx, mc, a1))
            ls2 = (cons(cons(sym("loop"), bi), ls1) if al_truthy(is_lp) else ls1)
            a2 = (xa_obj_wasm_loop(64, head(hr)) if al_truthy(is_lp) else head(hr))
            opn = (xa_be_wasm_scfg_open_blks(stgts.get(bi), ls2, a2) if al_truthy(is_lp) else cons(ls2, a2))
            fx1 = map_put(map_put(fx, "lstack", head(opn)), "cur-bi", bi)
            il = inlif.get(bi)
            r = (
                xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, bi), bi, fx1, tail(hr), tail(opn))
                if (il is None)
                else xa_be_wasm_scfg_emit_inlif(blks, bi, il, fx1, tail(hr), tail(opn))
            )
            cl = xa_be_wasm_scfg_close_loops(bi, lend, head(opn), head(r))
            return xa_be_wasm_scfg_emit_blks(blks, al_wrap((bi + 1)), nb, lend, nlbl, stgts, inlif, iskip, head(cl), fx, tail(r), tail(cl))

# Emit a function body using its certified reducible structured CFG plan (zero `$tpc`, zero `br_table`).
def xa_be_wasm_scfg_emit_body(fn, fx, mc):
    scfg = fx.get("scfg")
    blks = nth(0, scfg)
    lend = nth(1, scfg)
    nlbl = nth(2, scfg)
    stgts = nth(3, scfg)
    inlif = nth(5, scfg)
    iskip = nth(6, scfg)
    a0 = xa_be_wasm_init_slot_params(
        fn,
        fx,
        xa_be_wasm_pro(fx, mc, xa_be_wasm_alloc_pro(xa_air_fn_name(fn), mc, None))
    )
    a0b = (
        xa_obj_wasm_local_set(fx.get("tlim8"), xa_obj_wasm_global_get(xa_be_wasm_g_lim(8), a0))
        if al_truthy(fx.get("use-tlim8"))
        else a0
    )
    opn = xa_be_wasm_scfg_open_blks(stgts.get(-1), None, a0b)
    r = xa_be_wasm_scfg_emit_blks(blks, 0, fx.get("nb"), lend, nlbl, stgts, inlif, iskip, head(opn), fx, mc, tail(opn))
    return cons(xa_obj_wasm_unreachable(head(r)), tail(r))

# AIR fixture testing 2-deep nested natural loops, phi-swap diamonds, and 2-entry irreducible CFG fallback.
# local
def xa_be_wasm_scfg_fixture():
    return [
        sym("air-module"),
        sym("wasmscfg"),
        [
            sym("func"),
            sym("nested2"),
            [[sym("n"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("n"), sym("i64")], [sym("m"), sym("i64")]],
                [sym("jump"), [sym("outer"), [sym("i"), 0], [sym("i"), 0]]]
            ],
            [
                sym("block"),
                sym("outer"),
                [[sym("i"), sym("i64")], [sym("acc"), sym("i64")]],
                [sym("="), [sym("co"), sym("b1")], [sym("l.lt"), sym("i"), sym("n")]],
                [sym("br"), sym("co"), [sym("inner"), [sym("i"), 0], sym("acc")], [sym("done"), sym("acc")]]
            ],
            [
                sym("block"),
                sym("inner"),
                [[sym("j"), sym("i64")], [sym("s"), sym("i64")]],
                [sym("="), [sym("ci"), sym("b1")], [sym("l.lt"), sym("j"), sym("m")]],
                [sym("br"), sym("ci"), sym("step"), sym("next")]
            ],
            [
                sym("block"),
                sym("step"),
                None,
                [sym("="), [sym("p"), sym("i64")], [sym("l.mul"), sym("i"), sym("j")]],
                [sym("="), [sym("s1"), sym("i64")], [sym("l.add"), sym("s"), sym("p")]],
                [sym("="), [sym("j1"), sym("i64")], [sym("l.add"), sym("j"), [sym("i"), 1]]],
                [sym("jump"), [sym("inner"), sym("j1"), sym("s1")]]
            ],
            [
                sym("block"),
                sym("next"),
                None,
                [sym("="), [sym("i1"), sym("i64")], [sym("l.add"), sym("i"), [sym("i"), 1]]],
                [sym("jump"), [sym("outer"), sym("i1"), sym("s")]]
            ],
            [sym("block"), sym("done"), [[sym("r"), sym("i64")]], [sym("ret"), sym("r")]]
        ],
        [
            sym("func"),
            sym("irred"),
            [[sym("c"), sym("b1")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("c"), sym("b1")], [sym("n"), sym("i64")]],
                [sym("br"), sym("c"), [sym("ba"), sym("n"), [sym("i"), 1]], [sym("bb"), sym("n"), [sym("i"), 2]]]
            ],
            [
                sym("block"),
                sym("ba"),
                [[sym("ka"), sym("i64")], [sym("sa"), sym("i64")]],
                [sym("="), [sym("da"), sym("b1")], [sym("l.le"), sym("ka"), [sym("i"), 0]]],
                [sym("="), [sym("ka1"), sym("i64")], [sym("l.sub"), sym("ka"), [sym("i"), 1]]],
                [sym("="), [sym("sa1"), sym("i64")], [sym("l.add"), sym("sa"), [sym("i"), 10]]],
                [sym("br"), sym("da"), [sym("exit"), sym("sa")], [sym("bb"), sym("ka1"), sym("sa1")]]
            ],
            [
                sym("block"),
                sym("bb"),
                [[sym("kb"), sym("i64")], [sym("sb"), sym("i64")]],
                [sym("="), [sym("db"), sym("b1")], [sym("l.le"), sym("kb"), [sym("i"), 0]]],
                [sym("="), [sym("kb1"), sym("i64")], [sym("l.sub"), sym("kb"), [sym("i"), 1]]],
                [sym("="), [sym("sb1"), sym("i64")], [sym("l.add"), sym("sb"), [sym("i"), 3]]],
                [sym("br"), sym("db"), [sym("exit"), sym("sb")], [sym("ba"), sym("kb1"), sym("sb1")]]
            ],
            [sym("block"), sym("exit"), [[sym("r"), sym("i64")]], [sym("ret"), sym("r")]]
        ],
        [
            sym("func"),
            sym("phi_swap"),
            [[sym("n"), sym("i64")], [sym("a"), sym("i64")], [sym("b"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("div")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("n"), sym("i64")], [sym("a"), sym("i64")], [sym("b"), sym("i64")]],
                [sym("jump"), [sym("hdr"), sym("n"), sym("a"), sym("b")]]
            ],
            [
                sym("block"),
                sym("hdr"),
                [[sym("k"), sym("i64")], [sym("x"), sym("i64")], [sym("y"), sym("i64")]],
                [sym("="), [sym("z"), sym("b1")], [sym("l.le"), sym("k"), [sym("i"), 0]]],
                [sym("br"), sym("z"), sym("done"), sym("step")]
            ],
            [
                sym("block"),
                sym("step"),
                None,
                [sym("="), [sym("k1"), sym("i64")], [sym("l.sub"), sym("k"), [sym("i"), 1]]],
                [sym("="), [sym("ny"), sym("i64")], [sym("l.add"), sym("x"), sym("y")]],
                [sym("jump"), [sym("hdr"), sym("k1"), sym("y"), sym("ny")]]
            ],
            [sym("block"), sym("done"), None, [sym("ret"), sym("x")]]
        ]
    ]

# Lower one fixture function from `xa-be-wasm-scfg-fixture`, verifying expected structured-vs-fallback dispatch mode.
# local
def xa_be_wasm_scfg_fixture_fn(fn, type_i, expect_scfg):
    mc = map_put({}, "nogc", {})
    fx = xa_be_wasm_mk_fx(fn, None, None, None, mc)
    has_scfg = al_bool((not (fx.get("scfg") is None)))
    has_disp = al_bool((not (fx.get("dispatch-depths") is None)))
    _ = (
        True
        if (al_eq(has_scfg, expect_scfg) and al_eq(has_disp, al_bool((not al_truthy(expect_scfg)))))
        else raise_err(("scfg fixture mode mismatch for " + str(xa_air_fn_name(fn))))
    )
    r = xa_be_wasm_emit_body(fn, fx, mc)
    pv = xa_be_wasm_param_vts(xa_air_fn_params(fn), None)
    pp = xa_obj_wasm_pp_body(reverse(head(r)), xa_list_len(pv), reverse(fx.get("ltypes")), [126], 0)
    return [type_i, nth(2, pp), xa_obj_wasm_pp_fix(nth(0, pp), {}, nth(3, pp), None)]

# Emit the structured-CFG + irreducible-fallback selftest Wasm module to the path passed after `--`.
# !caps: (!io !fs)
def xa_be_wasm_scfg_selftest_cli():
    av = xa_obj_cli_after_dd(sys_argv())
    parsed = xa_air_parse_mod(xa_be_wasm_scfg_fixture())
    m = (raise_err(tail(parsed)) if al_truthy(xa_air_err_p(parsed)) else tail(parsed))
    chk = xa_air_verify_mod_opts(m, True)
    fs = (
        xa_air_mod_funcs(m)
        if al_truthy(head(chk))
        else raise_err(xa_air_drv_join_errs(nth(1, chk), ""))
    )
    bytes = xa_obj_wasm_emit(
        [
            cons(sym("types"), [[[126, 126], [126]], [[127, 126], [126]], [[126, 126, 126], [126]]]),
            cons(
                sym("funcs"),
                [
                    xa_be_wasm_scfg_fixture_fn(nth(0, fs), 0, True),
                    xa_be_wasm_scfg_fixture_fn(nth(1, fs), 1, None),
                    xa_be_wasm_scfg_fixture_fn(nth(2, fs), 2, True)
                ]
            ),
            cons(sym("memory"), [1, 1]),
            cons(sym("globals"), xa_be_wasm_globals(61440, 0, 0, {})),
            cons(sym("exports"), [["nested2", 0, 0], ["irred", 0, 1], ["phi_swap", 0, 2], ["memory", 2, 0]])
        ]
    )
    xa_obj_write_file(head(av), bytes)
    return 0

# True when instruction `ins` may grow linear memory (requiring `$tlim8` refresh when hoisted).
def xa_be_wasm_may_grow_p(ins, ng):
    op = str(xa_air_inst_op(ins))
    if al_truthy(xa_be_wasm_safepoint_p(ins, ng)):
        return True
    elif ((al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) and
        (not (ng.get(xa_air_v_callee_name(xa_air_inst_args(ins))) is None))):
        return None
    elif (al_equal(op, "call.ext.raw") or
        al_equal(op, "l.sys") or
        al_equal(op, "l.store.wb") or
        al_equal(op, "call") or
        al_equal(op, "call.u") or
        al_equal(op, "call.clo")):
        return True
    elif al_equal(op, "call.rt"):
        nm = xa_air_v_callee_name(xa_air_inst_args(ins))
        return al_bool((not (al_equal(nm, "rt_w1d_vec_writable") or
            al_equal(nm, "rt_w1d_in_nursery") or
            al_equal(nm, "rt_w1d_hash_seed"))))
    else:
        return None

# Key string for an indexed `l.loadx`/`l.storex` access `(base, idx, scale)` in `mchk` maps (NUL-separated).
# local
def xa_be_wasm_mchk_xkey(bnm, inm, sc):
    return (str(bnm) + (bytes_byte(0) + (str(inm) + (bytes_byte(0) + str(sc)))))

# Record 64-bit SSA affine index aliases (`l.val.bits`, `l.val.from.i64`, `l.mov`, `(tag0)` `l.fix.word`, `l.add`/`l.sub` with small const) into `aff`.
# local
def xa_be_wasm_mchk_aff_inst(ins, aff):
    dsts = xa_air_inst_dsts(ins)
    if ((dsts is None) or
        pairp(tail(dsts)) or
        (not al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(head(dsts)))))):
        return aff
    else:
        dn = str(xa_air_v_dst_name(head(dsts)))
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (al_equal(op, "l.val.bits") or
            al_equal(op, "l.val.from.i64") or
            al_equal(op, "l.mov") or
            (al_equal(op, "l.fix.word") and
                al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0")))):
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
                vn = str(xa_air_v_op_arg1(head(args)))
                p = aff.get(vn)
                return map_put(aff, dn, (cons(vn, 0) if (p is None) else p))
            else:
                return aff
        elif (al_equal(op, "l.add") or al_equal(op, "l.sub")):
            if (not (pairp(args) and pairp(tail(args)))):
                return aff
            else:
                a0 = nth(0, args)
                a1 = nth(1, args)
                t0 = xa_air_v_op_tag(a0)
                t1 = xa_air_v_op_tag(a1)
                sub_p = al_equal(op, "l.sub")
                vop = (a0 if (al_eq(t0, sym("var")) and al_eq(t1, sym("imm-i"))) else (a1 if ((not al_truthy(sub_p)) and al_eq(t0, sym("imm-i")) and al_eq(t1, sym("var"))) else None))
                c0 = (xa_air_v_op_arg1(a1) if (al_eq(t0, sym("var")) and al_eq(t1, sym("imm-i"))) else (xa_air_v_op_arg1(a0) if ((not al_truthy(sub_p)) and al_eq(t0, sym("imm-i")) and al_eq(t1, sym("var"))) else 0))
                c = ((0 - c0) if al_truthy(sub_p) else c0)
                if ((not (vop is None)) and (c >= -4096) and (c <= 4096)):
                    vn = str(xa_air_v_op_arg1(vop))
                    p = aff.get(vn)
                    rn = (vn if (p is None) else head(p))
                    d = ((0 if (p is None) else tail(p)) + c)
                    if ((d >= -4096) and (d <= 4096)):
                        return map_put(aff, dn, cons(rn, d))
                    else:
                        return aff
                else:
                    return aff
        else:
            return aff

# Collect SSA affine index map across instructions `ii..n-1` of a block.
# local
def xa_be_wasm_mchk_aff_insts(insts, ii, n, aff):
    if (ii >= n):
        return aff
    else:
        return xa_be_wasm_mchk_aff_insts(insts, al_wrap((ii + 1)), n, xa_be_wasm_mchk_aff_inst(xa_air_v_inst_at(insts, ii), aff))

# Collect SSA affine index map across blocks `bi..nb-1`.
# local
def xa_be_wasm_mchk_aff_blks(blks, bi, nb, aff):
    if (bi >= nb):
        return aff
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        return xa_be_wasm_mchk_aff_blks(blks, al_wrap((bi + 1)), nb, xa_be_wasm_mchk_aff_insts(insts, 0, xa_air_v_ninsts(insts), aff))

# Normalize `(inm0, sc, k0)` through affine map `aff` into `(cons norm-inm eff-k)`.
# local
def xa_be_wasm_mchk_norm_idx(inm0, sc, k0, aff):
    ap = (
        aff.get(inm0)
        if ((not (aff is None)) and
            (al_num_eq(sc, 1) or al_num_eq(sc, 2) or al_num_eq(sc, 4) or al_num_eq(sc, 8)))
        else None
    )
    if (ap is None):
        return cons(inm0, k0)
    else:
        return cons(head(ap), (k0 + (tail(ap) * sc)))

# Extract `(list key eff-off width is-load raw-off)` for a fixed-offset or indexed `l.load*`/`l.store*`, or `nil`.
# local
def xa_be_wasm_mchk_access(ins, valtbl, aff):
    op = str(xa_air_inst_op(ins))
    if (al_equal(op, "l.load") or
        al_equal(op, "l.load.imm") or
        al_equal(op, "l.load.acq") or
        al_equal(op, "l.load.sc")):
        args = xa_air_inst_args(ins)
        ty = xa_be_wasm_imm_type(args)
        rest = (args if (ty is None) else tail(args))
        bop = nth(0, rest)
        off = (nth(1, rest) if pairp(tail(rest)) else [sym("imm-i"), 0])
        d = head(xa_air_inst_dsts(ins))
        mty = (xa_be_wasm_tyname(xa_air_v_dst_type(d)) if (ty is None) else ty)
        if (al_eq(xa_air_v_op_tag(bop), sym("var")) and
            al_eq(xa_air_v_op_tag(off), sym("imm-i")) and
            (xa_air_v_op_arg1(off) >= -2147483648) and
            (xa_air_v_op_arg1(off) <= 2147483647)):
            k = xa_air_v_op_arg1(off)
            return [str(xa_air_v_op_arg1(bop)), k, xa_be_wasm_mem_width(mty), True, k]
        else:
            return None
    elif (al_equal(op, "l.store") or al_equal(op, "l.store.rel") or al_equal(op, "l.store.sc")):
        args = xa_air_inst_args(ins)
        ty = xa_be_wasm_imm_type(args)
        rest = (args if (ty is None) else tail(args))
        bop = nth(0, rest)
        off = nth(1, rest)
        vop = nth(2, rest)
        mty = (xa_be_wasm_tyname(xa_air_v_op_type(vop, valtbl)) if (ty is None) else ty)
        if (al_eq(xa_air_v_op_tag(bop), sym("var")) and
            al_eq(xa_air_v_op_tag(off), sym("imm-i")) and
            (xa_air_v_op_arg1(off) >= -2147483648) and
            (xa_air_v_op_arg1(off) <= 2147483647)):
            k = xa_air_v_op_arg1(off)
            return [str(xa_air_v_op_arg1(bop)), k, xa_be_wasm_mem_width(mty), None, k]
        else:
            return None
    elif al_equal(op, "l.loadx"):
        args = xa_air_inst_args(ins)
        ty = xa_be_wasm_imm_type(args)
        rest = (args if (ty is None) else tail(args))
        bop = nth(0, rest)
        iop = nth(1, rest)
        sop = nth(2, rest)
        off = (nth(3, rest) if (xa_list_len(rest) >= 4) else [sym("imm-i"), 0])
        d = head(xa_air_inst_dsts(ins))
        mty = (xa_be_wasm_tyname(xa_air_v_dst_type(d)) if (ty is None) else ty)
        if (al_eq(xa_air_v_op_tag(bop), sym("var")) and
            al_eq(xa_air_v_op_tag(iop), sym("var")) and
            al_eq(xa_air_v_op_tag(sop), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(off), sym("imm-i"))):
            sc = xa_air_v_op_arg1(sop)
            k0 = xa_air_v_op_arg1(off)
            nm = xa_be_wasm_mchk_norm_idx(str(xa_air_v_op_arg1(iop)), sc, k0, aff)
            k = tail(nm)
            if ((k >= -2147483648) and (k <= 2147483647)):
                return [xa_be_wasm_mchk_xkey(xa_air_v_op_arg1(bop), head(nm), sc), k, xa_be_wasm_mem_width(mty), True, k0]
            else:
                return None
        else:
            return None
    elif al_equal(op, "l.storex"):
        args = xa_air_inst_args(ins)
        ty = xa_be_wasm_imm_type(args)
        rest = (args if (ty is None) else tail(args))
        n = xa_list_len(rest)
        bop = nth(0, rest)
        iop = nth(1, rest)
        sop = nth(2, rest)
        off = (nth(3, rest) if (n >= 5) else [sym("imm-i"), 0])
        vop = nth(al_wrap((n - 1)), rest)
        mty = (xa_be_wasm_tyname(xa_air_v_op_type(vop, valtbl)) if (ty is None) else ty)
        if (al_eq(xa_air_v_op_tag(bop), sym("var")) and
            al_eq(xa_air_v_op_tag(iop), sym("var")) and
            al_eq(xa_air_v_op_tag(sop), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(off), sym("imm-i"))):
            sc = xa_air_v_op_arg1(sop)
            k0 = xa_air_v_op_arg1(off)
            nm = xa_be_wasm_mchk_norm_idx(str(xa_air_v_op_arg1(iop)), sc, k0, aff)
            k = tail(nm)
            if ((k >= -2147483648) and (k <= 2147483647)):
                return [xa_be_wasm_mchk_xkey(xa_air_v_op_arg1(bop), head(nm), sc), k, xa_be_wasm_mem_width(mty), None, k0]
            else:
                return None
        else:
            return None
    else:
        return None

# True when offset map `om` (`off -> width`) covers `[k, k + w)`.
# local
def xa_be_wasm_mchk_covered_p(ks, om, k, w):
    if (ks is None):
        return None
    else:
        k0 = head(ks)
        w0 = om.get(k0)
        if ((k0 <= k) and ((k + w) <= (k0 + w0))):
            return True
        else:
            return xa_be_wasm_mchk_covered_p(tail(ks), om, k, w)

# Record proven checked span `[k, k + w)` for base `bnm` in check map `cm`.
# local
def xa_be_wasm_mchk_add(cm, bnm, k, w):
    om = (lambda v: ({} if (v is None) else v))(cm.get(bnm))
    old = om.get(k)
    return map_put(cm, bnm, map_put(om, k, (w if ((old is None) or (w > old)) else old)))

# Intersect two offset maps `om1` and `om2` (`off -> min(w1, w2)`).
# local
def xa_be_wasm_mchk_inter_om(ks, om1, om2, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        w1 = om1.get(k)
        w2 = om2.get(k)
        return xa_be_wasm_mchk_inter_om(tail(ks), om1, om2, (acc if (w2 is None) else map_put(acc, k, (w1 if (w1 < w2) else w2))))

# Intersect two base-check maps `cm1` and `cm2`.
# local
def xa_be_wasm_mchk_inter(ks, cm1, cm2, acc):
    if (ks is None):
        return acc
    else:
        b = head(ks)
        om2 = cm2.get(b)
        if (om2 is None):
            return xa_be_wasm_mchk_inter(tail(ks), cm1, cm2, acc)
        else:
            om = xa_be_wasm_mchk_inter_om(map_keys(cm1.get(b)), cm1.get(b), om2, {})
            return xa_be_wasm_mchk_inter(tail(ks), cm1, cm2, (map_put(acc, b, om) if (al_len(om) > 0) else acc))

# Meet proven check maps across all strictly-preceding predecessors `ps` of block `bi`.
# local
def xa_be_wasm_mchk_meet(ps, bi, outs, found, cur):
    if (ps is None):
        if al_truthy(found):
            return cur
        else:
            return {}
    else:
        p = head(ps)
        if (p >= bi):
            return {}
        else:
            om = outs.get(p)
            if (om is None):
                return {}
            else:
                return xa_be_wasm_mchk_meet(tail(ps), bi, outs, True, (om if (not al_truthy(found)) else xa_be_wasm_mchk_inter(map_keys(cur), cur, om, {})))

# True when `ins` is a pure, non-trapping, non-memory instruction safe to cross when coalescing loads on one base.
# local
def xa_be_wasm_mchk_pure_p(ins):
    op = str(xa_air_inst_op(ins))
    return xa_be_wasm_str_case(
        op,
        ("h.const"(
            "h.refine",
            "l.mov",
            "l.val.bits",
            "l.fix.word",
            "l.tag",
            "l.untag",
            "l.addr",
            "l.ptr.add",
            "l.i64.to.ptr",
            "l.ptr.to.i64",
            "l.add",
            "l.sub",
            "l.mul",
            "l.and",
            "l.or",
            "l.xor",
            "l.shl",
            "l.shr",
            "l.sar",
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
            "l.select",
            "l.zext",
            "l.sext",
            "l.trunc",
            "l.bitcast",
            "l.not",
            "l.neg",
            "l.clz",
            "l.ctz",
            "l.popcnt",
            "l.bswap",
            "l.fadd",
            "l.fsub",
            "l.fmul",
            "l.fdiv",
            "l.fcmp",
            "l.fmin",
            "l.fmax",
            "l.fsqrt",
            "l.ffloor",
            "l.fceil",
            "l.ftrunc",
            "l.cvt.i64.f64",
            "l.cvt.f64.i64",
            "l.cvt.f32.f64",
            "l.cvt.f64.f32",
            "l.tc.load",
            "l.cpu.has"
        ))(True),
        else_(None)
    )

# Look ahead across consecutive pure ops and loads on the same base `bnm` to compute coalescable `[lo, hi)`.
# local
def xa_be_wasm_mchk_span_ahead(insts, j, n, bnm, lo, hi, cnt, valtbl, aff):
    if (j >= n):
        if ((cnt >= 2) and ((hi - lo) <= 4096)):
            return cons(lo, (hi - lo))
        else:
            return None
    else:
        ins = xa_air_v_inst_at(insts, j)
        acc = xa_be_wasm_mchk_access(ins, valtbl, aff)
        if ((not (acc is None)) and al_truthy(nth(3, acc)) and al_equal(nth(0, acc), bnm)):
            k = nth(1, acc)
            e = (k + nth(2, acc))
            nlo = (k if (k < lo) else lo)
            nhi = (e if (e > hi) else hi)
            if ((nhi - nlo) <= 4096):
                return xa_be_wasm_mchk_span_ahead(insts, al_wrap((j + 1)), n, bnm, nlo, nhi, al_wrap((cnt + 1)), valtbl, aff)
            elif (cnt >= 2):
                return cons(lo, (hi - lo))
            else:
                return None
        elif al_truthy(xa_be_wasm_mchk_pure_p(ins)):
            return xa_be_wasm_mchk_span_ahead(insts, al_wrap((j + 1)), n, bnm, lo, hi, cnt, valtbl, aff)
        else:
            if ((cnt >= 2) and ((hi - lo) <= 4096)):
                return cons(lo, (hi - lo))
            else:
                return None

# Scan instructions `ii..n-1` of block `bi` recording redundant checks (`skip`) and coalesced spans (`spans`).
# local
def xa_be_wasm_mchk_insts(insts, ii, n, bi, cur, skip, spans, ng, valtbl, aff):
    if (ii >= n):
        return [cur, skip, spans]
    else:
        ins = xa_air_v_inst_at(insts, ii)
        if al_truthy(xa_be_wasm_safepoint_p(ins, ng)):
            return xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, xa_be_wasm_mchk_alloc_seed(ins), skip, spans, ng, valtbl, aff)
        else:
            acc = xa_be_wasm_mchk_access(ins, valtbl, aff)
            if (acc is None):
                return xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, cur, skip, spans, ng, valtbl, aff)
            else:
                bnm = nth(0, acc)
                k = nth(1, acc)
                w = nth(2, acc)
                is_ld = nth(3, acc)
                k0 = nth(4, acc)
                om = cur.get(bnm)
                key = al_wrap((al_wrap((bi * 4294967296)) + ii))
                if (not (skip.get(key) is None)):
                    return xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, xa_be_wasm_mchk_add(cur, bnm, k, w), skip, spans, ng, valtbl, aff)
                elif ((not (om is None)) and al_truthy(xa_be_wasm_mchk_covered_p(map_keys(om), om, k, w))):
                    return xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, cur, map_put(skip, key, True), spans, ng, valtbl, aff)
                else:
                    sp = (
                        xa_be_wasm_mchk_span_ahead(insts, al_wrap((ii + 1)), n, bnm, k, (k + w), 1, valtbl, aff)
                        if al_truthy(is_ld)
                        else None
                    )
                    if ((not (sp is None)) and (tail(sp) > w)):
                        kmin = (k0 + (head(sp) - k))
                        return xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, xa_be_wasm_mchk_add(cur, bnm, head(sp), tail(sp)), skip, map_put(spans, key, cons(kmin, tail(sp))), ng, valtbl, aff)
                    else:
                        return xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, xa_be_wasm_mchk_add(cur, bnm, k, w), skip, spans, ng, valtbl, aff)

# Run forward bounds-check elimination and intra-block load-span coalescing across blocks `bi..nb-1`.
# local
def xa_be_wasm_mchk_blks(blks, bi, nb, preds, lend, outs, skip, spans, ng, valtbl, aff):
    if (bi >= nb):
        return cons(skip, spans)
    else:
        in_m = (
            {}
            if (al_num_eq(bi, 0) or (not (lend.get(bi) is None)))
            else xa_be_wasm_mchk_meet(preds.get(bi), bi, outs, None, {})
        )
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        r = xa_be_wasm_mchk_insts(insts, 0, xa_air_v_ninsts(insts), bi, in_m, skip, spans, ng, valtbl, aff)
        return xa_be_wasm_mchk_blks(blks, al_wrap((bi + 1)), nb, preds, lend, map_put(outs, bi, nth(0, r)), nth(1, r), nth(2, r), ng, valtbl, aff)

# Scan instructions in `H..E` checking zero safepoints/growth, recording defined vars, stores, and trapping ops.
# local
def xa_be_wasm_lh_scan_insts(insts, ii, n, ng, defs, has_st, has_trap):
    if (ii >= n):
        return [True, defs, has_st, has_trap]
    else:
        ins = xa_air_v_inst_at(insts, ii)
        op = str(xa_air_inst_op(ins))
        if (al_truthy(xa_be_wasm_safepoint_p(ins, ng)) or al_truthy(xa_be_wasm_may_grow_p(ins, ng))):
            return [None, defs, has_st, has_trap]
        else:
            call_p = (al_equal(op, "call") or (al_equal(op, "call.u") or al_equal(op, "call.rt")))
            st2 = (
                has_st
                if al_truthy(has_st)
                else (
                    call_p
                    if al_truthy(call_p)
                    else (
                        al_equal(op, "l.store") or
                        (
                            al_equal(op, "l.store.rel") or
                            (
                                al_equal(op, "l.store.sc") or
                                (
                                    al_equal(op, "l.store.vol") or
                                    (
                                        al_equal(op, "l.storex") or
                                        (
                                            al_equal(op, "v.store") or
                                            (
                                                al_equal(op, "l.tc.store") or
                                                (
                                                    al_equal(op, "l.memcpy") or
                                                    (
                                                        al_equal(op, "l.memset") or
                                                        (
                                                            al_equal(op, "l.cas") or
                                                            (
                                                                al_equal(op, "l.xchg") or
                                                                (al_equal(op, "l.xadd") or (al_equal(op, "l.hp.set") or al_equal(op, "l.hl.set")))
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            tr2 = (
                has_trap
                if al_truthy(has_trap)
                else (
                    call_p
                    if al_truthy(call_p)
                    else (
                        al_equal(op, "l.sdiv") or
                        (al_equal(op, "l.srem") or (al_equal(op, "l.udiv") or al_equal(op, "l.urem")))
                    )
                )
            )
            defs2 = xa_be_wasm_lh_add_params(xa_air_inst_dsts(ins), defs)
            return xa_be_wasm_lh_scan_insts(insts, al_wrap((ii + 1)), n, ng, defs2, st2, tr2)

# True when terminator `tm` has no hidden back-edges (`jump`/`br`/`ret`/`tailcall`/`trap`/`unreachable`).
# local
def xa_be_wasm_lh_term_safe_p(tm):
    if (tm is None):
        return None
    else:
        op = str(xa_air_term_op(tm))
        return (
            al_equal(op, "jump") or
            (
                al_equal(op, "br") or
                (
                    al_equal(op, "ret") or
                    (al_equal(op, "tailcall") or (al_equal(op, "trap") or al_equal(op, "unreachable")))
                )
            )
        )

# Scan blocks `bi..le` for purity/no-grow, collecting `(list ok defs has-st has-early has-trap ninsts)`.
# local
def xa_be_wasm_lh_scan_blks(blks, bi, lh, le, bidx, ng, defs, has_st, has_early, has_trap, ninsts):
    if (bi > le):
        return [True, defs, has_st, has_early, has_trap, ninsts]
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        ni = xa_air_v_ninsts(insts)
        defs0 = (defs if al_num_eq(bi, lh) else xa_be_wasm_lh_add_params(xa_air_blk_params(b), defs))
        ir = xa_be_wasm_lh_scan_insts(insts, 0, ni, ng, defs0, has_st, has_trap)
        if (not al_truthy(nth(0, ir))):
            return [None, defs, has_st, has_early, has_trap, ninsts]
        else:
            tm = xa_air_blk_term(b)
            safe_tm = (True if al_num_eq(bi, lh) else xa_be_wasm_lh_term_safe_p(tm))
            if (not al_truthy(safe_tm)):
                return [None, defs, has_st, has_early, has_trap, ninsts]
            else:
                early2 = (
                    has_early
                    if al_truthy(has_early)
                    else (
                        al_bool((not al_num_eq(bi, lh))) and
                        al_bool((not al_truthy(xa_be_wasm_lh_term_in_loop_p(tm, lh, le, bidx))))
                    )
                )
                return xa_be_wasm_lh_scan_blks(blks, al_wrap((bi + 1)), lh, le, bidx, ng, nth(1, ir), nth(2, ir), early2, nth(3, ir), al_wrap((ninsts + ni)))

# Add destination/parameter names `ps` to defined-in-loop map `defs`.
def xa_be_wasm_lh_add_params(ps, defs):
    if (ps is None):
        return defs
    else:
        return xa_be_wasm_lh_add_params(tail(ps), map_put(defs, str(xa_air_v_dst_name(head(ps))), True))

# Extract the list of target operands from a `jump` or `br` terminator `tm`, or `nil`.
# local
def xa_be_wasm_lh_term_tgts(tm):
    if (tm is None):
        return None
    else:
        op = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        if al_equal(op, "jump"):
            return [nth(0, args)]
        elif al_equal(op, "br"):
            return [nth(1, args), nth(2, args)]
        else:
            return None

# True when terminator `tm` only branches/jumps to blocks within `[lh, le]` (no `ret`/`trap`/`tailcall`/external exit).
# local
def xa_be_wasm_lh_term_in_loop_p(tm, lh, le, bidx):
    ts = xa_be_wasm_lh_term_tgts(tm)
    if (ts is None):
        return None
    else:
        return xa_be_wasm_lh_tgts_in_p(ts, lh, le, bidx)

# True when every target label in `ts` resolves to a block index in `[lh, le]`.
# local
def xa_be_wasm_lh_tgts_in_p(ts, lh, le, bidx):
    if (ts is None):
        return True
    else:
        ti = bidx.get(str(xa_air_v_op_arg1(head(ts))))
        if ((not (ti is None)) and (ti >= lh) and (ti <= le)):
            return xa_be_wasm_lh_tgts_in_p(tail(ts), lh, le, bidx)
        else:
            return None

# Find index of block parameter named `nm` in `ps`, or -1.
# local
def xa_be_wasm_lh_param_idx(ps, nm, i):
    if (ps is None):
        return -1
    elif al_equal(str(xa_air_v_dst_name(head(ps))), nm):
        return i
    else:
        return xa_be_wasm_lh_param_idx(tail(ps), nm, al_wrap((i + 1)))

# Find instruction defining `nm` in `insts`, or `nil`.
# local
def xa_be_wasm_lh_find_def(insts, ii, n, nm):
    if (ii >= n):
        return None
    else:
        ins = xa_air_v_inst_at(insts, ii)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and al_equal(str(xa_air_v_dst_name(head(ds))), nm)):
            return ins
        else:
            return xa_be_wasm_lh_find_def(insts, al_wrap((ii + 1)), n, nm)

# True when `st` is a supported power-of-two positive loop induction step (`1`, `8`, `16`, or `32`).
# local
def xa_be_wasm_lh_step_ok_p(st):
    return (
        al_bool(al_num_eq(st, 1)) or
        (al_bool(al_num_eq(st, 8)) or (al_bool(al_num_eq(st, 16)) or al_bool(al_num_eq(st, 32))))
    )

# Record `(l.sar x (i 3))` affine untagging in `sar3` (`dst -> (cons root-nm delta-untagged)`).
# local
def xa_be_wasm_lh_sar3_inst(ins, aff, sar3):
    if (not al_equal(str(xa_air_inst_op(ins)), "l.sar")):
        return sar3
    else:
        ds = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        if (not (pairp(ds) and
            (tail(ds) is None) and
            al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(head(ds)))) and
            pairp(args) and
            pairp(tail(args)))):
            return sar3
        else:
            a0 = nth(0, args)
            a1 = nth(1, args)
            if (not (al_eq(xa_air_v_op_tag(a0), sym("var")) and
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                al_num_eq(xa_air_v_op_arg1(a1), 3))):
                return sar3
            else:
                dn = str(xa_air_v_dst_name(head(ds)))
                vn = str(xa_air_v_op_arg1(a0))
                p = aff.get(vn)
                if (p is None):
                    return map_put(sar3, dn, cons(vn, 0))
                elif al_num_eq((al_div(tail(p), 8) * 8), tail(p)):
                    return map_put(sar3, dn, cons(head(p), al_div(tail(p), 8)))
                else:
                    return sar3

# Collect `(l.sar x (i 3))` untagging entries across instructions `ii..n-1` of a block.
# local
def xa_be_wasm_lh_sar3_insts(insts, ii, n, aff, sar3):
    if (ii >= n):
        return sar3
    else:
        return xa_be_wasm_lh_sar3_insts(insts, al_wrap((ii + 1)), n, aff, xa_be_wasm_lh_sar3_inst(xa_air_v_inst_at(insts, ii), aff, sar3))

# Collect `(l.sar x (i 3))` untagging entries across blocks `bi..nb-1`.
# local
def xa_be_wasm_lh_sar3_blks(blks, bi, nb, aff, sar3):
    if (bi >= nb):
        return sar3
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        return xa_be_wasm_lh_sar3_blks(blks, al_wrap((bi + 1)), nb, aff, xa_be_wasm_lh_sar3_insts(insts, 0, xa_air_v_ninsts(insts), aff, sar3))

# Keep only zero pre-shift delta `sar3` entries (sound for Mode 1 `lhoist` over all signed 64-bit `iv`).
def xa_be_wasm_lh_sar3_zero(ks, sar3, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        v = sar3.get(k)
        return xa_be_wasm_lh_sar3_zero(tail(ks), sar3, (map_put(acc, k, v) if (pairp(v) and al_num_eq(tail(v), 0)) else acc))

# Check whether a single back-edge arg list `args` increments `iv-nm` (at `iv-pi`) by a uniform power-of-two step
# (`1`, `8`, `16`, or `32`) and intersect `inv-map` to keep only loop-invariant header params.
# local
def xa_be_wasm_lh_chk_edge(args, iv_pi, iv_nm, hps, aff, inv_map, want_step):
    if (iv_pi >= xa_list_len(args)):
        return None
    else:
        a = nth(iv_pi, args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return None
        else:
            ap = aff.get(str(xa_air_v_op_arg1(a)))
            if ((not (ap is None)) and
                al_equal(head(ap), iv_nm) and
                al_truthy(xa_be_wasm_lh_step_ok_p(tail(ap))) and
                (al_num_eq(want_step, 0) or al_num_eq(tail(ap), want_step))):
                return cons(tail(ap), xa_be_wasm_lh_keep_inv(hps, args, inv_map))
            else:
                return None

# Keep only header params in `inv-map` whose incoming back-edge arg is that exact same param var.
# local
def xa_be_wasm_lh_keep_inv(hps, args, inv_map):
    if ((hps is None) or (args is None)):
        return inv_map
    else:
        pn = str(xa_air_v_dst_name(head(hps)))
        a = head(args)
        same = (al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(str(xa_air_v_op_arg1(a)), pn))
        return xa_be_wasm_lh_keep_inv(tail(hps), tail(args), (inv_map if al_truthy(same) else map_put(inv_map, pn, None)))

# Collect all back-edge arg lists targeting block label `hlbl` across blocks `bi..le` (chasing 1 trivial latch hop).
# local
def xa_be_wasm_lh_back_args(blks, bi, le, hlbl, acc):
    if (bi > le):
        return acc
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        return xa_be_wasm_lh_back_args(blks, al_wrap((bi + 1)), le, hlbl, xa_be_wasm_lh_tgt_args(xa_be_wasm_lh_term_tgts(tm), hlbl, acc))

# Append arg lists of targets matching `hlbl`.
# local
def xa_be_wasm_lh_tgt_args(ts, hlbl, acc):
    if (ts is None):
        return acc
    else:
        t0 = head(ts)
        return xa_be_wasm_lh_tgt_args(tail(ts), hlbl, (cons(xa_air_v_op_arg2(t0), acc) if al_equal(str(xa_air_v_op_arg1(t0)), hlbl) else acc))

# Resolve a trivial jump-only latch block (`0` insts, single `(jump hlbl ...)`) back 1 hop to its incoming edges.
# local
def xa_be_wasm_lh_resolve_latch(blks, lh, le, hlbl, bidx):
    direct = xa_be_wasm_lh_back_args(blks, lh, le, hlbl, None)
    if (not (pairp(direct) and (tail(direct) is None))):
        return direct
    else:
        latch = xa_be_wasm_lh_find_latch(blks, lh, le, hlbl)
        if (latch is None):
            return direct
        else:
            lb = xa_air_v_blk_at(blks, latch)
            lps = xa_air_blk_params(lb)
            largs = head(direct)
            inc = xa_be_wasm_lh_back_args(blks, lh, le, str(xa_air_blk_name(lb)), None)
            if (inc is None):
                return direct
            else:
                return xa_be_wasm_lh_subst_edges(inc, lps, largs, None)

# Find a jump-only latch block in `[lh+1, le]` whose sole terminator is `(jump hlbl ...)`.
# local
def xa_be_wasm_lh_find_latch(blks, bi, le, hlbl):
    if (bi > le):
        return None
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        if (al_num_eq(xa_air_v_ninsts(xa_air_blk_insts(b)), 0) and
            (not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "jump") and
            al_equal(str(xa_air_v_op_arg1(nth(0, xa_air_term_args(tm)))), hlbl)):
            return bi
        else:
            return xa_be_wasm_lh_find_latch(blks, al_wrap((bi + 1)), le, hlbl)

# Substitute latch params `lps` with each incoming edge's args in `largs`.
# local
def xa_be_wasm_lh_subst_edges(inc, lps, largs, acc):
    if (inc is None):
        return acc
    else:
        pm = xa_be_wasm_lh_zip_pm(lps, head(inc), {})
        return xa_be_wasm_lh_subst_edges(tail(inc), lps, largs, cons(xa_be_wasm_lh_subst_args(largs, pm, None), acc))

# Zip latch param names to incoming arg operands.
# local
def xa_be_wasm_lh_zip_pm(ps, xs, m):
    if ((ps is None) or (xs is None)):
        return m
    else:
        return xa_be_wasm_lh_zip_pm(tail(ps), tail(xs), map_put(m, str(xa_air_v_dst_name(head(ps))), head(xs)))

# Substitute latch param vars in `args` through `pm`.
# local
def xa_be_wasm_lh_subst_args(args, pm, acc):
    if (args is None):
        return reverse(acc)
    else:
        a = head(args)
        rep = (pm.get(str(xa_air_v_op_arg1(a))) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        return xa_be_wasm_lh_subst_args(tail(args), pm, cons((a if (rep is None) else rep), acc))

# Validate all back-edges in `edges` for a uniform power-of-two positive `iv-nm` step, returning `(cons step inv-map)`.
# local
def xa_be_wasm_lh_chk_edges(edges, iv_pi, iv_nm, hps, aff, inv_map, want_step):
    if (edges is None):
        if al_num_eq(want_step, 0):
            return None
        else:
            return cons(want_step, inv_map)
    else:
        r = xa_be_wasm_lh_chk_edge(head(edges), iv_pi, iv_nm, hps, aff, inv_map, want_step)
        if (r is None):
            return None
        else:
            return xa_be_wasm_lh_chk_edges(tail(edges), iv_pi, iv_nm, hps, aff, tail(r), head(r))

# True when variable `nm` is loop-invariant in `H..E` (either invariant header param or defined outside `H..E`).
def xa_be_wasm_lh_inv_p(nm, defs, hpm, inv_map):
    if (not (hpm.get(nm) is None)):
        return al_bool((not (inv_map.get(nm) is None)))
    else:
        return al_bool((defs.get(nm) is None))

# Match index var `inm` against loop counter `iv-nm` either directly (`sh = 0`) or via `(l.sar iv 3)` (`sh = 3`).
def xa_be_wasm_lh_match_idx(inm, sc, off_val, iv_nm, aff, sar3):
    nm = xa_be_wasm_mchk_norm_idx(inm, sc, off_val, aff)
    if al_equal(head(nm), iv_nm):
        return cons(0, tail(nm))
    else:
        ap0 = aff.get(inm)
        u = (inm if (ap0 is None) else head(ap0))
        du = (0 if (ap0 is None) else tail(ap0))
        sp = sar3.get(u)
        if ((not (sp is None)) and al_equal(head(sp), iv_nm)):
            return cons(3, (off_val + ((tail(sp) + du) * sc)))
        else:
            return None

# Follow unconditional strictly-forward `(jump nxt ...)` chain from `cur` inside `[lh+1, le]` collecting hoistable accesses.
def xa_be_wasm_lh_collect_chain(blks, cur, lh, le, bidx, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands):
    b = xa_air_v_blk_at(blks, cur)
    insts = xa_air_blk_insts(b)
    c2 = xa_be_wasm_lh_collect_insts(insts, 0, xa_air_v_ninsts(insts), cur, True, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands)
    tm = xa_air_blk_term(b)
    if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "jump")):
        nxt = bidx.get(str(xa_air_v_op_arg1(nth(0, xa_air_term_args(tm)))))
        if ((not (nxt is None)) and (nxt > cur) and (nxt <= le)):
            return xa_be_wasm_lh_collect_chain(blks, nxt, lh, le, bidx, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, c2)
        else:
            return c2
    else:
        return c2

# Scan instructions `ii..n-1` of block `bi` collecting hoistable `(base, iv-nm, scale, sh)` indexed & 32B-`vpair` accesses.
def xa_be_wasm_lh_collect_insts(insts, ii, n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands):
    if (ii >= n):
        return cands
    else:
        ins = xa_air_v_inst_at(insts, ii)
        op = str(xa_air_inst_op(ins))
        if (al_equal(op, "v.load") or al_equal(op, "v.store")):
            vc = xa_be_wasm_lh_match_vpair(
                insts,
                ii,
                n,
                bi,
                is_body,
                iv_nm,
                defs,
                hpm,
                inv_map,
                valtbl,
                aff,
                sar3,
                vp_pos,
                cands
            )
            if (not (vc is None)):
                return xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 2)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, vc)
            else:
                vc1 = xa_be_wasm_lh_match_v128(ins, ii, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, cands)
                return xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, (cands if (vc1 is None) else vc1))
        elif (not (al_equal(op, "l.loadx") or al_equal(op, "l.storex"))):
            return xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands)
        else:
            args = xa_air_inst_args(ins)
            ty = xa_be_wasm_imm_type(args)
            rest = (args if (ty is None) else tail(args))
            bop = nth(0, rest)
            iop = nth(1, rest)
            sop = nth(2, rest)
            rn = xa_list_len(rest)
            off = (nth(3, rest) if (al_equal(op, "l.loadx") and (rn >= 4)) else (nth(3, rest) if (al_equal(op, "l.storex") and (rn >= 5)) else [sym("imm-i"), 0]))
            mty = (
                (
                    xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))))
                    if al_equal(op, "l.loadx")
                    else xa_be_wasm_tyname(xa_air_v_op_type(nth(al_wrap((rn - 1)), rest), valtbl))
                )
                if (ty is None)
                else ty
            )
            if (not (al_eq(xa_air_v_op_tag(bop), sym("var")) and
                al_eq(xa_air_v_op_tag(iop), sym("var")) and
                al_eq(xa_air_v_op_tag(sop), sym("imm-i")) and
                al_eq(xa_air_v_op_tag(off), sym("imm-i")))):
                return xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands)
            else:
                bsym = xa_air_v_op_arg1(bop)
                bnm = str(bsym)
                sc = xa_air_v_op_arg1(sop)
                mt = (
                    xa_be_wasm_lh_match_idx(str(xa_air_v_op_arg1(iop)), sc, xa_air_v_op_arg1(off), iv_nm, aff, sar3)
                    if (al_num_eq(sc, 1) or al_num_eq(sc, 2) or al_num_eq(sc, 4) or al_num_eq(sc, 8))
                    else None
                )
                if ((not (mt is None)) and al_truthy(xa_be_wasm_lh_inv_p(bnm, defs, hpm, inv_map))):
                    sh = head(mt)
                    k = tail(mt)
                    e = (k + xa_be_wasm_mem_width(mty))
                    ck = (bnm + (bytes_byte(0) + (str(sc) + (":" + str(sh)))))
                    prev = cands.get(ck)
                    key = al_wrap((al_wrap((bi * 4294967296)) + ii))
                    ent = (
                        [bsym, sc, sh, k, e, [key], is_body, None]
                        if (prev is None)
                        else [
                            bsym,
                            sc,
                            sh,
                            (k if (k < nth(3, prev)) else nth(3, prev)),
                            (e if (e > nth(4, prev)) else nth(4, prev)),
                            cons(key, nth(5, prev)),
                            al_or(nth(6, prev), lambda: is_body),
                            nth(7, prev)
                        ]
                    )
                    return xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, map_put(cands, ck, ent))
                else:
                    return xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands)

# Mark all instruction keys in `ks` in `skip`.
def xa_be_wasm_lh_mark_skip(ks, skip):
    if (ks is None):
        return skip
    else:
        return xa_be_wasm_lh_mark_skip(tail(ks), map_put(skip, head(ks), True))

# Analyze one certified loop `lh..le` for Mode 1 or Mode 2 bounds-check hoisting, returning `(list skip vp-skip lhoist ghoist)`.
# local
def xa_be_wasm_lh_one_loop(blks, lh, le, all_hs, bidx, ng, valtbl, aff, sar3, vp_pos, skip, vp_skip, lhoist, ghoist):
    hb = xa_air_v_blk_at(blks, lh)
    tm = xa_air_blk_term(hb)
    unch = [skip, vp_skip, lhoist, ghoist]
    if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
        return unch
    else:
        targs = xa_air_term_args(tm)
        ti0 = bidx.get(str(xa_air_v_op_arg1(nth(1, targs))))
        ti1 = bidx.get(str(xa_air_v_op_arg1(nth(2, targs))))
        exit0 = (al_bool((not (ti0 is None))) and (al_bool((ti0 < lh)) or al_bool((ti0 > le))))
        exit1 = (al_bool((not (ti1 is None))) and (al_bool((ti1 < lh)) or al_bool((ti1 > le))))
        in0 = (al_bool((not (ti0 is None))) and (al_bool((ti0 > lh)) and al_bool((ti0 <= le))))
        in1 = (al_bool((not (ti1 is None))) and (al_bool((ti1 > lh)) and al_bool((ti1 <= le))))
        exit_true = (in1 if al_truthy(exit0) else None)
        body_true = (in0 if al_truthy(exit1) else None)
        body_bi = (ti1 if al_truthy(exit_true) else (ti0 if al_truthy(body_true) else -1))
        if (body_bi < 0):
            return unch
        else:
            hinsts = xa_air_blk_insts(hb)
            ca = head(xa_air_term_args(tm))
            cins = (
                xa_be_wasm_lh_find_def(hinsts, 0, xa_air_v_ninsts(hinsts), str(xa_air_v_op_arg1(ca)))
                if ((not (ca is None)) and al_eq(xa_air_v_op_tag(ca), sym("var")))
                else None
            )
            cop = ("" if (cins is None) else str(xa_air_inst_op(cins)))
            lt_p = al_or(
                (al_equal(cop, "l.ge") if al_truthy(exit_true) else None),
                lambda: (al_equal(cop, "l.lt") if al_truthy(body_true) else None)
            )
            le_p = al_or(
                (al_equal(cop, "l.gt") if al_truthy(exit_true) else None),
                lambda: (al_equal(cop, "l.le") if al_truthy(body_true) else None)
            )
            if (not (al_truthy(lt_p) or al_truthy(le_p))):
                return unch
            else:
                cargs = xa_air_inst_args(cins)
                lhs = nth(0, cargs)
                lim_op = nth(1, cargs)
                iv_ap = (
                    xa_be_wasm_mchk_norm_idx(str(xa_air_v_op_arg1(lhs)), 1, 0, aff)
                    if al_eq(xa_air_v_op_tag(lhs), sym("var"))
                    else None
                )
                hps = xa_air_blk_params(hb)
                iv_nm = (head(iv_ap) if ((not (iv_ap is None)) and al_num_eq(tail(iv_ap), 0)) else None)
                iv_pi = (-1 if (iv_nm is None) else xa_be_wasm_lh_param_idx(hps, iv_nm, 0))
                if ((iv_pi < 0) or (not al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(nth(iv_pi, hps)))))):
                    return unch
                else:
                    sc = xa_be_wasm_lh_scan_blks(blks, lh, lh, le, bidx, ng, {}, None, None, None, 0)
                    is_wfh = xa_air_v_has_attr_p(xa_air_blk_attrs(hb), "lv-wfh")
                    if (not al_truthy(nth(0, sc))):
                        return unch
                    else:
                        defs = nth(1, sc)
                        hpm = xa_be_wasm_lh_add_params(hps, {})
                        edges = xa_be_wasm_lh_resolve_latch(blks, lh, le, str(xa_air_blk_name(hb)), bidx)
                        er = (None if (edges is None) else xa_be_wasm_lh_chk_edges(edges, iv_pi, iv_nm, hps, aff, hpm, 0))
                        step = (0 if (er is None) else head(er))
                        inv_map = (None if (er is None) else tail(er))
                        lim_norm = (
                            (
                                lambda lnm:
                                    (
                                        lambda lap:
                                            (
                                                (
                                                    lambda nm:
                                                        ([sym("var"), nm] if (not (valtbl.get(nm) is None)) else ([sym("var"), string_to_symbol(nm)] if (not (valtbl.get(string_to_symbol(nm)) is None)) else lim_op))
                                                )(head(lap))
                                                if ((not (lap is None)) and
                                                    al_num_eq(tail(lap), 0) and
                                                    al_truthy(xa_be_wasm_lh_inv_p(head(lap), defs, hpm, inv_map)))
                                                else lim_op
                                            )
                                    )(aff.get(lnm))
                            )(str(xa_air_v_op_arg1(lim_op)))
                            if ((not (inv_map is None)) and al_eq(xa_air_v_op_tag(lim_op), sym("var")))
                            else lim_op
                        )
                        lim_ok = (
                            al_or(
                                (
                                    (
                                        al_bool((xa_air_v_op_arg1(lim_norm) <= 34359738368))
                                        if al_truthy((
                                            al_bool((xa_air_v_op_arg1(lim_norm) >= -34359738368))
                                            if al_truthy(le_p)
                                            else al_bool((xa_air_v_op_arg1(lim_norm) > -34359738368))
                                        ))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(lim_norm), sym("imm-i"))
                                    else None
                                ),
                                lambda: (
                                    (
                                        xa_be_wasm_lh_inv_p(str(xa_air_v_op_arg1(lim_norm)), defs, hpm, inv_map)
                                        if al_truthy(xa_be_wasm_vlh_i64_ty_p(xa_air_v_op_type(lim_norm, valtbl)))
                                        else None
                                    )
                                    if al_eq(xa_air_v_op_tag(lim_norm), sym("var"))
                                    else None
                                )
                            )
                            if (not (inv_map is None))
                            else None
                        )
                        if (not al_truthy(lim_ok)):
                            return unch
                        else:
                            iv_sym = xa_air_v_dst_name(nth(iv_pi, hps))
                            trap_ok = (
                                (
                                    (is_wfh if al_truthy(is_wfh) else al_bool((not al_truthy(nth(2, sc)))))
                                    if (not al_truthy(nth(4, sc)))
                                    else None
                                )
                                if (not al_truthy(nth(3, sc)))
                                else None
                            )
                            return xa_be_wasm_lh_plan_loop(
                                blks,
                                lh,
                                le,
                                body_bi,
                                bidx,
                                all_hs,
                                iv_sym,
                                iv_nm,
                                lim_norm,
                                step,
                                le_p,
                                trap_ok,
                                nth(5, sc),
                                defs,
                                hpm,
                                inv_map,
                                valtbl,
                                aff,
                                sar3,
                                vp_pos,
                                skip,
                                vp_skip,
                                lhoist,
                                ghoist
                            )

# Run loop-invariant indexed bounds-check hoisting across all loops in `lend`.
# local
def xa_be_wasm_lh_all_loops(hs, all_hs, blks, lend, bidx, ng, valtbl, aff, sar3, vp_pos, skip, vp_skip, lhoist, ghoist):
    if (hs is None):
        return [skip, vp_skip, lhoist, ghoist]
    else:
        lh = head(hs)
        r = xa_be_wasm_lh_one_loop(blks, lh, lend.get(lh), all_hs, bidx, ng, valtbl, aff, sar3, vp_pos, skip, vp_skip, lhoist, ghoist)
        return xa_be_wasm_lh_all_loops(tail(hs), all_hs, blks, lend, bidx, ng, valtbl, aff, sar3, vp_pos, nth(0, r), nth(1, r), nth(2, r), nth(3, r))

# Map block name strings to block indices `0..nb-1`.
# local
def xa_be_wasm_lh_bidx(blks, bi, nb, m):
    if (bi >= nb):
        return m
    else:
        return xa_be_wasm_lh_bidx(blks, al_wrap((bi + 1)), nb, map_put(m, str(xa_air_blk_name(xa_air_v_blk_at(blks, bi))), bi))

# Apply optional arithmetic shift right by 3 (`sh = 3`) and power-of-two stride `sc` (`1`, `2`, `4`, or `8`) to `i64`.
def xa_be_wasm_lhoist_scale(sc, sh, acc):
    a0 = (xa_obj_wasm_op(135, xa_obj_wasm_i64_const(3, acc)) if al_num_eq(sh, 3) else acc)
    if al_num_eq(sc, 1):
        return a0
    elif al_num_eq(sc, 2):
        return xa_obj_wasm_op(134, xa_obj_wasm_i64_const(1, a0))
    elif al_num_eq(sc, 4):
        return xa_obj_wasm_op(134, xa_obj_wasm_i64_const(2, a0))
    else:
        return xa_obj_wasm_op(134, xa_obj_wasm_i64_const(3, a0))

# Push exact last loop-counter value `iv_max` (`hi - ((hi - iv_0) & (step - 1))`, where `hi = lim` if `le-p` else `lim - 1`).
def xa_be_wasm_lhoist_push_ivmax(iv_op, lim_op, step, le_p, fx, mc, acc):
    r0 = xa_be_wasm_op(lim_op, 126, None, fx, mc, acc)
    a0 = (head(r0) if al_truthy(le_p) else xa_obj_wasm_op(125, xa_obj_wasm_i64_const(1, head(r0))))
    if al_num_eq(step, 1):
        return cons(a0, tail(r0))
    else:
        r1 = xa_be_wasm_op(lim_op, 126, None, fx, tail(r0), a0)
        a1 = (head(r1) if al_truthy(le_p) else xa_obj_wasm_op(125, xa_obj_wasm_i64_const(1, head(r1))))
        r2 = xa_be_wasm_op(iv_op, 126, None, fx, tail(r1), a1)
        a2 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (lambda __th_4: xa_obj_wasm_op(125, __th_4))(xa_obj_wasm_op(131, __th_3))
                        )(xa_obj_wasm_i64_const((step - 1), __th_2))
                )(xa_obj_wasm_op(125, __th_1))
        )(head(r2))
        return cons(a2, tail(r2))

# Emit one hoisted pre-loop bounds check for `(list base-sym iv-sym lim-op sc sh step lo hi le-p)` before `loop`.
# local
def xa_be_wasm_lhoist_emit_one(ent, fx, mc, acc):
    base_op = [sym("var"), nth(0, ent)]
    iv_op = [sym("var"), nth(1, ent)]
    lim_op = nth(2, ent)
    sc = nth(3, ent)
    sh = nth(4, ent)
    step = nth(5, ent)
    lo = nth(6, ent)
    hi = nth(7, ent)
    le_p = nth(8, ent)
    span = (hi - lo)
    tb = fx.get("tb")
    r0 = xa_be_wasm_op(iv_op, 126, None, fx, mc, acc)
    r1 = xa_be_wasm_op(lim_op, 126, None, fx, tail(r0), head(r0))
    a1 = xa_obj_wasm_if(64, xa_obj_wasm_op((87 if al_truthy(le_p) else 83), head(r1)))
    rmx = xa_be_wasm_lhoist_push_ivmax(iv_op, lim_op, step, le_p, fx, tail(r1), a1)
    amx = xa_obj_wasm_local_tee(tb, head(rmx))
    r2 = xa_be_wasm_op(iv_op, 126, None, fx, tail(rmx), amx)
    a2 = (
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
                                                            (lambda __th_8: xa_be_wasm_oob_br(__th_8))(xa_obj_wasm_op(85, __th_7))
                                                    )(xa_obj_wasm_i64_const((9223372036854775807 - step), __th_6))
                                            )(xa_obj_wasm_local_get(tb, __th_5))
                                    )(xa_be_wasm_oob_br(__th_4))
                            )(xa_obj_wasm_op(86, __th_3))
                    )(xa_obj_wasm_i64_const(34359738368, __th_2))
            )(xa_obj_wasm_op(125, __th_1))
    )(head(r2))
    r4a = xa_be_wasm_op(base_op, 126, None, fx, tail(r2), a2)
    r4b = xa_be_wasm_op(iv_op, 126, None, fx, tail(r4a), head(r4a))
    a4 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (lambda __th_5: xa_be_wasm_oob_br(__th_5))(xa_be_wasm_chk_limit_fx(span, fx, __th_4))
                            )(xa_obj_wasm_op(124, __th_3))
                    )(xa_obj_wasm_i64_const((lo - 4096), __th_2))
            )(xa_obj_wasm_op(124, __th_1))
    )(xa_be_wasm_lhoist_scale(sc, sh, head(r4b)))
    r5 = xa_be_wasm_op(base_op, 126, None, fx, tail(r4b), a4)
    a6 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (lambda __th_6: xa_obj_wasm_end(__th_6))(xa_be_wasm_oob_br(__th_5))
                                    )(xa_be_wasm_chk_limit_fx(span, fx, __th_4))
                            )(xa_obj_wasm_op(124, __th_3))
                    )(xa_obj_wasm_i64_const((lo - 4096), __th_2))
            )(xa_obj_wasm_op(124, __th_1))
    )(xa_be_wasm_lhoist_scale(sc, sh, xa_obj_wasm_local_get(tb, head(r5))))
    return cons(a6, tail(r5))

# Emit all hoisted pre-loop bounds checks in `hlst` before entering `loop`.
# local
def xa_be_wasm_lhoist_emit_list(hlst, fx, mc, acc):
    if (hlst is None):
        return cons(acc, mc)
    else:
        r = xa_be_wasm_lhoist_emit_one(head(hlst), fx, mc, acc)
        return xa_be_wasm_lhoist_emit_list(tail(hlst), fx, tail(r), head(r))

# Build `(cons skip-chk span-chk)` bounds-check plan (with affine index coalescing and loop hoisting) for a function.
def xa_be_wasm_mchk_plan(blks, infos, nb, scfg, ng, valtbl, vp_pos):
    preds = xa_be_wasm_ssync_preds(infos, 0, nb, {})
    lend = ({} if (scfg is None) else nth(1, scfg))
    lhs = (None if ((scfg is None) or al_num_eq(al_len(lend), 0)) else map_keys(lend))
    aff = xa_be_wasm_mchk_aff_blks(blks, 0, nb, {})
    sar3 = ({} if (lhs is None) else xa_be_wasm_lh_sar3_blks(blks, 0, nb, aff, {}))
    lh_r = (
        [{}, {}, {}, {}]
        if (lhs is None)
        else xa_be_wasm_lh_all_loops(lhs, lhs, blks, lend, xa_be_wasm_lh_bidx(blks, 0, nb, {}), ng, valtbl, aff, sar3, vp_pos, {}, {}, {}, {})
    )
    res = xa_be_wasm_mchk_blks(blks, 0, nb, preds, lend, {}, nth(0, lh_r), {}, ng, valtbl, aff)
    vlh = xa_be_wasm_vlh_plan(blks, nb, scfg, ng, valtbl, aff)
    sp0 = tail(res)
    sp1 = (map_put(sp0, "vp-skip", nth(1, lh_r)) if (al_len(nth(1, lh_r)) > 0) else sp0)
    sp2 = (map_put(sp1, "lhoist", nth(2, lh_r)) if (al_len(nth(2, lh_r)) > 0) else sp1)
    sp3 = (map_put(sp2, "ghoist", nth(3, lh_r)) if (al_len(nth(3, lh_r)) > 0) else sp2)
    sp4 = (map_put(sp3, "vlh", vlh) if (al_len(vlh) > 0) else sp3)
    sp5 = (map_put(sp4, "aff", aff) if (al_len(aff) > 0) else sp4)
    return cons(head(res), sp5)

# True when the current block should emit inline biased bounds checks rather than outlined `__wasm_chk*`/`ld64` calls.
def xa_be_wasm_inline_mem_p(bi, fx, mc):
    return (
        (
            al_or(
                (
                    lambda ilb:
                        (al_bool((not (ilb is None))) and al_bool((not (ilb.get(bi) is None))))
                )(fx.get("in-loop-blks")),
                lambda: (
                    (
                        lambda scfg:
                            (
                                al_bool((not (scfg is None))) and
                                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(nth(0, scfg), bi)), "cold"))))
                            )
                    )(fx.get("scfg"))
                    if al_truthy(fx.get("use-tlim8"))
                    else None
                )
            )
            if (not al_truthy(fx.get("rt-p")))
            else None
        )
        if (not al_truthy(xa_be_wasm_o(mc, "compact")))
        else None
    )

# Compare `addr - 4096` on the stack against the `nb`-byte limit, reading hoisted `$tlim8` when active.
def xa_be_wasm_chk_limit_fx(nb, fx, acc):
    if (al_num_eq(nb, 8) and al_truthy(fx.get("use-tlim8"))):
        return xa_obj_wasm_op(86, xa_obj_wasm_local_get(fx.get("tlim8"), acc))
    else:
        return xa_be_wasm_chk_limit(nb, xa_be_wasm_g_lim(nb), acc)

# Inline biased address check using `$tlim8` when hoisted: leaves biased i32 (`addr - 4096` if `bias-p`, else `addr`).
def xa_be_wasm_addr_inline(base, off, nb, fx, mc, acc):
    ta = fx.get("ta")
    if al_truthy(xa_be_wasm_bias_p(off)):
        r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
        return cons(
            (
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
                                                            (lambda __th_7: xa_obj_wasm_op(167, __th_7))(xa_obj_wasm_local_get(ta, __th_6))
                                                    )(xa_be_wasm_oob_br(__th_5))
                                            )(xa_be_wasm_chk_limit_fx(nb, fx, __th_4))
                                    )(xa_obj_wasm_local_tee(ta, __th_3))
                            )(xa_obj_wasm_op(124, __th_2))
                    )(xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - 4096), __th_1))
            )(head(r0)),
            tail(r0)
        )
    else:
        r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
        r1 = (
            r0
            if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0))
            else (
                lambda ro:
                    cons(cons(124, head(ro)), tail(ro))
            )(xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0)))
        )
        return cons(
            (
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
                                                            (lambda __th_7: xa_obj_wasm_op(167, __th_7))(xa_obj_wasm_local_get(ta, __th_6))
                                                    )(xa_be_wasm_oob_br(__th_5))
                                            )(xa_be_wasm_chk_limit_fx(nb, fx, __th_4))
                                    )(xa_obj_wasm_op(125, __th_3))
                            )(xa_obj_wasm_i64_const(4096, __th_2))
                    )(xa_obj_wasm_local_tee(ta, __th_1))
            )(head(r1)),
            tail(r1)
        )

# Inline indexed address check (`base + idx*scale + off`) using `$tlim8` when hoisted and biased memarg offset.
def xa_be_wasm_addrx_inline(base, idx, scale, off, nb, fx, mc, acc):
    ta = fx.get("ta")
    r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
    r1 = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0))
    sk = (xa_air_v_op_arg1(scale) if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) else 0)
    r2 = (r1 if al_num_eq(sk, 1) else (cons(cons(134, xa_obj_wasm_i64_const(1, head(r1))), tail(r1)) if al_num_eq(sk, 2) else (cons(cons(134, xa_obj_wasm_i64_const(2, head(r1))), tail(r1)) if al_num_eq(sk, 4) else (cons(cons(134, xa_obj_wasm_i64_const(3, head(r1))), tail(r1)) if al_num_eq(sk, 8) else (
        lambda rs:
            cons(cons(126, head(rs)), tail(rs))
    )(xa_be_wasm_op(scale, 126, None, fx, tail(r1), head(r1)))))))
    a2 = cons(124, head(r2))
    if al_truthy(xa_be_wasm_bias_p(off)):
        return cons(
            (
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
                                                            (lambda __th_7: xa_obj_wasm_op(167, __th_7))(xa_obj_wasm_local_get(ta, __th_6))
                                                    )(xa_be_wasm_oob_br(__th_5))
                                            )(xa_be_wasm_chk_limit_fx(nb, fx, __th_4))
                                    )(xa_obj_wasm_local_tee(ta, __th_3))
                            )(xa_obj_wasm_op(124, __th_2))
                    )(xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - 4096), __th_1))
            )(a2),
            tail(r2)
        )
    else:
        r3 = (
            cons(a2, tail(r2))
            if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) and al_num_eq(xa_air_v_op_arg1(off), 0))
            else (
                lambda ro:
                    cons(cons(124, head(ro)), tail(ro))
            )(xa_be_wasm_op(off, 126, None, fx, tail(r2), a2))
        )
        return cons(
            (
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
                                                            (lambda __th_7: xa_obj_wasm_op(167, __th_7))(xa_obj_wasm_local_get(ta, __th_6))
                                                    )(xa_be_wasm_oob_br(__th_5))
                                            )(xa_be_wasm_chk_limit_fx(nb, fx, __th_4))
                                    )(xa_obj_wasm_op(125, __th_3))
                            )(xa_obj_wasm_i64_const(4096, __th_2))
                    )(xa_obj_wasm_local_tee(ta, __th_1))
            )(head(r3)),
            tail(r3)
        )

# Push an already-proven-safe i32 address; when `0 <= k <= 4096`, `k` folds into the Wasm memarg offset (0 extra ops).
# local
def xa_be_wasm_unchecked_addr(base, k, fx, mc, acc):
    r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
    a1 = xa_obj_wasm_op(167, head(r0))
    return cons(
        (a1 if ((k >= 0) and (k <= 4096)) else xa_obj_wasm_op(106, xa_obj_wasm_i32_const(k, a1))),
        tail(r0)
    )

# Memarg offset paired with `xa-be-wasm-unchecked-addr` / `xa-be-wasm-unchecked-addrx`.
# local
def xa_be_wasm_unchecked_moff(k):
    if ((k >= 0) and (k <= 4096)):
        return k
    else:
        return 0

# Push an already-proven-safe i32 indexed address `(wrap(base) + wrap(idx)*scale)` (+ k when outside 0..4096).
# Reuses preheader-hoisted `i32` base/IV locals from `b32-map` when available to avoid redundant `i32.wrap_i64` ops.
# local
def xa_be_wasm_unchecked_addrx(base, idx, scale, k, fx, mc, acc):
    bm = fx.get("b32-map")
    bl = (
        bm.get(str(xa_air_v_op_arg1(base)))
        if ((not (bm is None)) and al_eq(xa_air_v_op_tag(base), sym("var")))
        else None
    )
    r0 = (
        cons(xa_obj_wasm_local_get(bl, acc), mc)
        if (not (bl is None))
        else (
            lambda rb:
                cons(xa_obj_wasm_op(167, head(rb)), tail(rb))
        )(xa_be_wasm_op(base, 126, None, fx, mc, acc))
    )
    il = (
        bm.get(str(xa_air_v_op_arg1(idx)))
        if ((not (bm is None)) and al_eq(xa_air_v_op_tag(idx), sym("var")))
        else None
    )
    r1 = (
        cons(xa_obj_wasm_local_get(il, head(r0)), tail(r0))
        if (not (il is None))
        else (
            lambda ri:
                cons(xa_obj_wasm_op(167, head(ri)), tail(ri))
        )(xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0)))
    )
    a1 = head(r1)
    sk = (xa_air_v_op_arg1(scale) if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) else 0)
    a2 = (a1 if al_num_eq(sk, 1) else (xa_obj_wasm_op(116, xa_obj_wasm_i32_const(1, a1)) if al_num_eq(sk, 2) else (xa_obj_wasm_op(116, xa_obj_wasm_i32_const(2, a1)) if al_num_eq(sk, 4) else (xa_obj_wasm_op(116, xa_obj_wasm_i32_const(3, a1)) if al_num_eq(sk, 8) else xa_obj_wasm_op(108, xa_obj_wasm_i32_const(sk, a1))))))
    a3 = xa_obj_wasm_op(106, a2)
    return cons(
        (a3 if ((k >= 0) and (k <= 4096)) else xa_obj_wasm_op(106, xa_obj_wasm_i32_const(k, a3))),
        tail(r1)
    )

# Check coalesced span `[base + k-min, base + k-min + span)` once and return biased i32 `wrap(base + k-min - 4096)`.
# local
def xa_be_wasm_span_addr(base, k_min, span, fx, mc, acc):
    ta = fx.get("ta")
    r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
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
                                                    (lambda __th_7: xa_obj_wasm_op(167, __th_7))(xa_obj_wasm_local_get(ta, __th_6))
                                            )(xa_be_wasm_oob_br(__th_5))
                                    )(xa_be_wasm_chk_limit_fx(span, fx, __th_4))
                            )(xa_obj_wasm_local_tee(ta, __th_3))
                    )(xa_obj_wasm_op(124, __th_2))
            )(xa_obj_wasm_i64_const((k_min - 4096), __th_1))
    )(head(r0))
    return cons(a1, tail(r0))

# Check coalesced indexed span `[base + idx*scale + k-min, +span)` once, returning biased i32 `wrap(addr - 4096)`.
# local
def xa_be_wasm_span_addrx(base, idx, scale, k_min, span, fx, mc, acc):
    ta = fx.get("ta")
    r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc)
    r1 = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0))
    sk = (xa_air_v_op_arg1(scale) if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) else 0)
    r2 = (r1 if al_num_eq(sk, 1) else (cons(cons(134, xa_obj_wasm_i64_const(1, head(r1))), tail(r1)) if al_num_eq(sk, 2) else (cons(cons(134, xa_obj_wasm_i64_const(2, head(r1))), tail(r1)) if al_num_eq(sk, 4) else (cons(cons(134, xa_obj_wasm_i64_const(3, head(r1))), tail(r1)) if al_num_eq(sk, 8) else (
        lambda rs:
            cons(cons(126, head(rs)), tail(rs))
    )(xa_be_wasm_op(scale, 126, None, fx, tail(r1), head(r1)))))))
    a2 = (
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
                                                    (lambda __th_7: xa_obj_wasm_op(167, __th_7))(xa_obj_wasm_local_get(ta, __th_6))
                                            )(xa_be_wasm_oob_br(__th_5))
                                    )(xa_be_wasm_chk_limit_fx(span, fx, __th_4))
                            )(xa_obj_wasm_local_tee(ta, __th_3))
                    )(xa_obj_wasm_op(124, __th_2))
            )(xa_obj_wasm_i64_const((k_min - 4096), __th_1))
    )(cons(124, head(r2)))
    return cons(a2, tail(r2))

# Optimized `l.load*` lowering: skips dominated redundant checks, coalesces same-base spans, inlines in hot loops.
def xa_be_wasm_emit_load_opt(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rest = (args if (ty is None) else tail(args))
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    sk = xa_be_wasm_slot_of(dn, fx)
    mty = (xa_be_wasm_tyname(xa_air_v_dst_type(d)) if (ty is None) else ty)
    off = (nth(1, rest) if pairp(tail(rest)) else [sym("imm-i"), 0])
    key = al_wrap((al_wrap((bi * 4294967296)) + ii))
    skip = fx.get("mchk-skip")
    spans = fx.get("mchk-span")
    if ((not (skip is None)) and (not (skip.get(key) is None))):
        k = xa_air_v_op_arg1(off)
        r = xa_be_wasm_unchecked_addr(nth(0, rest), k, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        return cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_unchecked_moff(k), head(r))
            ),
            tail(r)
        )
    elif ((not (spans is None)) and (not (spans.get(key) is None))):
        sp = spans.get(key)
        r = xa_be_wasm_span_addr(nth(0, rest), head(sp), tail(sp), fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        mo = (4096 + (xa_air_v_op_arg1(off) - head(sp)))
        return cons(
            xa_be_wasm_set_pre(dn, sk, xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty_o(mty, mo, head(r))),
            tail(r)
        )
    elif al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc)):
        r = xa_be_wasm_addr_inline(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        return cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), head(r))
            ),
            tail(r)
        )
    else:
        return xa_be_wasm_emit_load(ins, fx, mc, acc)

# Optimized `l.store*` lowering: skips dominated redundant checks and inlines bounds checks in hot loops.
def xa_be_wasm_emit_store_opt(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rest = (args if (ty is None) else tail(args))
    off = nth(1, rest)
    vop = nth(2, rest)
    mty = (xa_be_wasm_opty(vop, fx) if (ty is None) else ty)
    key = al_wrap((al_wrap((bi * 4294967296)) + ii))
    skip = fx.get("mchk-skip")
    if ((not (skip is None)) and
        (not (skip.get(key) is None)) and
        (not (al_truthy(xa_be_wasm_o(mc, "compact")) and
            al_num_eq(xa_be_wasm_mem_vt(mty), 126) and
            al_num_eq(xa_be_wasm_mem_width(mty), 8) and
            (not (xa_be_wasm_st64_off_stub(xa_air_v_op_arg1(off)) is None))))):
        k = xa_air_v_op_arg1(off)
        r0 = xa_be_wasm_unchecked_addr(nth(0, rest), k, fx, mc, acc)
        r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_unchecked_moff(k), head(r1)), tail(r1))
    elif al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc)):
        r0 = xa_be_wasm_addr_inline(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc)
        r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), head(r1)), tail(r1))
    else:
        return xa_be_wasm_emit_store(ins, fx, mc, acc)

# Optimized `l.loadx` lowering: skips dominated redundant indexed checks, coalesces spans, and inlines in hot loops.
def xa_be_wasm_emit_loadx_opt(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rest = (args if (ty is None) else tail(args))
    d = head(xa_air_inst_dsts(ins))
    dn = xa_air_v_dst_name(d)
    sk = xa_be_wasm_slot_of(dn, fx)
    mty = (xa_be_wasm_tyname(xa_air_v_dst_type(d)) if (ty is None) else ty)
    off = (nth(3, rest) if (xa_list_len(rest) >= 4) else [sym("imm-i"), 0])
    key = al_wrap((al_wrap((bi * 4294967296)) + ii))
    skip = fx.get("mchk-skip")
    spans = fx.get("mchk-span")
    if ((not (skip is None)) and (not (skip.get(key) is None))):
        k = xa_air_v_op_arg1(off)
        r = xa_be_wasm_unchecked_addrx(nth(0, rest), nth(1, rest), nth(2, rest), k, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        return cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_unchecked_moff(k), head(r))
            ),
            tail(r)
        )
    elif ((not (spans is None)) and (not (spans.get(key) is None))):
        sp = spans.get(key)
        r = xa_be_wasm_span_addrx(nth(0, rest), nth(1, rest), nth(2, rest), head(sp), tail(sp), fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        mo = (4096 + (xa_air_v_op_arg1(off) - head(sp)))
        return cons(
            xa_be_wasm_set_pre(dn, sk, xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty_o(mty, mo, head(r))),
            tail(r)
        )
    elif al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc)):
        r = xa_be_wasm_addrx_inline(nth(0, rest), nth(1, rest), nth(2, rest), off, xa_be_wasm_mem_width(mty), fx, mc, xa_be_wasm_slot_pre(sk, fx, acc))
        return cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), head(r))
            ),
            tail(r)
        )
    else:
        return xa_be_wasm_emit_loadx_diet(ins, fx, mc, acc)

# Optimized `l.storex` lowering: skips dominated redundant indexed checks and inlines checks in hot loops.
def xa_be_wasm_emit_storex_opt(ins, bi, ii, fx, mc, acc):
    args = xa_air_inst_args(ins)
    ty = xa_be_wasm_imm_type(args)
    rest = (args if (ty is None) else tail(args))
    n = xa_list_len(rest)
    vop = nth(al_wrap((n - 1)), rest)
    off = (nth(3, rest) if (n >= 5) else [sym("imm-i"), 0])
    mty = (xa_be_wasm_opty(vop, fx) if (ty is None) else ty)
    key = al_wrap((al_wrap((bi * 4294967296)) + ii))
    skip = fx.get("mchk-skip")
    if ((not (skip is None)) and (not (skip.get(key) is None))):
        k = xa_air_v_op_arg1(off)
        r0 = xa_be_wasm_unchecked_addrx(nth(0, rest), nth(1, rest), nth(2, rest), k, fx, mc, acc)
        r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_unchecked_moff(k), head(r1)), tail(r1))
    elif al_truthy(xa_be_wasm_inline_mem_p(bi, fx, mc)):
        r0 = xa_be_wasm_addrx_inline(nth(0, rest), nth(1, rest), nth(2, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc)
        r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), head(r1)), tail(r1))
    else:
        return xa_be_wasm_emit_storex_diet(ins, fx, mc, acc)

# Inline Wasm32 fast path for `call.rt rt_w1d_vec_writable(obj)` and `rt_w1d_in_nursery(obj)` (zero call overhead).
# Semantics match `src/xa_air_rt_w1_data.aln` exactly (with Wasm32 `tc[sandbox] == 0`); returns `(acc . mc)` or `nil`.
def xa_be_wasm_emit_call_inline(ins, bi, fx, mc, acc):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    nm = xa_air_v_callee_name(args)
    ds = xa_air_inst_dsts(ins)
    vw_p = al_equal(nm, "rt_w1d_vec_writable")
    in_p = al_equal(nm, "rt_w1d_in_nursery")
    if (al_equal(op, "call.rt") and
        (al_truthy(vw_p) or al_truthy(in_p)) and
        al_num_eq(xa_list_len(args), 2) and
        pairp(ds) and
        (tail(ds) is None) and
        (not al_truthy(xa_be_wasm_o(mc, "compact"))) and
        (not al_truthy(fx.get("rt-p")))):
        ta = fx.get("ta")
        tb = fx.get("tb")
        b0 = xa_be_wasm_tc_base()
        ns = (b0 + nth(0, xa_air_tc_slot_info("nursery-start")))
        ab = (b0 + nth(0, xa_air_tc_slot_info("arena-base")))
        ne = (b0 + nth(0, xa_air_tc_slot_info("nursery-end")))
        ad = (b0 + nth(0, xa_air_tc_slot_info("arena-depth")))
        os = (b0 + nth(0, xa_air_tc_slot_info("old-start")))
        ob = (b0 + nth(0, xa_air_tc_slot_info("old-bump")))
        r0 = xa_be_wasm_op(nth(1, args), 126, None, fx, mc, acc)
        a_nur = xa_be_wasm_asm(
            head(r0),
            ltee(ta),
            i32(ns),
            mem(41, 3, 0),
            op(90),
            lget(ta),
            i32(ab),
            mem(41, 3, 0),
            ltee(tb),
            op(90),
            op(113),
            lget(ta),
            i32(ne),
            mem(41, 3, 0),
            op(84),
            op(113)
        )
        a_res = (
            xa_obj_wasm_op(173, a_nur)
            if al_truthy(in_p)
            else xa_be_wasm_asm(
                a_nur,
                if_(126),
                i64(1),
                else_(),
                lget(tb),
                i32(ad),
                mem(41, 3, 0),
                op(132),
                op(80),
                lget(ta),
                i32(os),
                mem(41, 3, 0),
                op(90),
                op(113),
                lget(ta),
                i32(ob),
                mem(41, 3, 0),
                op(84),
                op(113),
                op(173),
                end()
            )
        )
        return cons(xa_be_wasm_set(xa_air_v_dst_name(head(ds)), 126, fx, a_res), tail(r0))
    else:
        return None

# Push `(cons (fx+ d 1) elem)` onto `stk` for each element of a quoted list spine `xs`.
# local
def xa_be_wasm_q_need_list(xs, d, stk):
    if (xs is None):
        return stk
    else:
        return xa_be_wasm_q_need_list(tail(xs), d, cons(cons(al_wrap((d + 1)), head(xs)), stk))

# Push `(cons k elem)` for each element of a quoted vector `xs` from slot `k` upward.
# local
def xa_be_wasm_q_need_vec(xs, k, stk):
    if (xs is None):
        return stk
    else:
        return xa_be_wasm_q_need_vec(tail(xs), al_wrap((k + 1)), cons(cons(k, head(xs)), stk))

# Push `(visit (d+1) elem)` + `(vset d i)` tasks for an in-place O(1)-slot quoted vector (`rev-elems` is reversed).
def xa_be_wasm_q_vec_fill(rev_elems, d, i, rest):
    if (rev_elems is None):
        return rest
    else:
        return xa_be_wasm_q_vec_fill(tail(rev_elems), d, al_wrap((i - 1)), cons([sym("visit"), al_wrap((d + 1)), head(rev_elems)], cons([sym("vset"), d, i], rest)))

# Fail closed at compile time if `nslots` startup shadow slots exceed usable Wasm32 shadow-stack capacity.
def xa_be_wasm_q_check_cap(nslots, mc):
    need = al_wrap((8 * al_wrap((nslots + 2))))
    avail = al_wrap((al_wrap((xa_be_wasm_shadow_hi(mc) - xa_be_wasm_shadow_soft_mc(mc))) - 16384))
    if (need > avail):
        raise RuntimeError(("unsupported on wasm32: quoted literal requires " + str(nslots) + " startup shadow slots (exceeds shadow stack capacity)"))
    else:
        return True

# Tail-recursive worklist computing peak startup shadow-slot count needed by `xa-be-wasm-q-work`.
# local
def xa_be_wasm_q_need_loop(stk, mx):
    if (stk is None):
        return mx
    else:
        top = head(stk)
        d = head(top)
        qv = tail(top)
        rem = tail(stk)
        mx1 = (al_wrap((d + 1)) if (al_wrap((d + 1)) > mx) else mx)
        if (pairp(qv) and al_eq(head(qv), sym("__xa_vec_lit"))):
            if (not al_truthy(xa_air_proper_list_p(tail(qv)))):
                raise RuntimeError("Malformed vector literal: improper argument list")
            else:
                n = xa_list_len(tail(qv))
                if (n >= 32):
                    mx2 = (al_wrap((d + 2)) if (al_wrap((d + 2)) > mx1) else mx1)
                    return xa_be_wasm_q_need_loop(xa_be_wasm_q_need_list(tail(qv), d, rem), mx2)
                else:
                    need = al_wrap((al_wrap((d + n)) + 1))
                    mx2 = (need if (need > mx1) else mx1)
                    return xa_be_wasm_q_need_loop(xa_be_wasm_q_need_vec(tail(qv), al_wrap((d + 1)), rem), mx2)
        elif (pairp(qv) and al_eq(head(qv), sym("__xa_map_lit"))):
            return xa_be_wasm_q_need_loop(cons(cons(al_wrap((d + 1)), tail(qv)), rem), mx1)
        elif pairp(qv):
            sp = xa_qpair_split(qv, None)
            return xa_be_wasm_q_need_loop(cons(cons(d, tail(sp)), xa_be_wasm_q_need_list(head(sp), d, rem)), mx1)
        else:
            return xa_be_wasm_q_need_loop(rem, mx1)

# Compute exact startup shadow-slot count (minimum 16) needed across eager quotes `quos`.
def xa_be_wasm_q_need_slots(quos):
    return xa_be_wasm_q_need_all(quos, 16)

# Accumulate peak shadow-slot count across quote entries `quos` into `mx`.
# local
def xa_be_wasm_q_need_all(quos, mx):
    if (quos is None):
        return mx
    else:
        return xa_be_wasm_q_need_all(tail(quos), xa_be_wasm_q_need_loop([cons(0, tail(head(quos)))], mx))

# Intern a Wasm32 static-quote source label into `st`, returning `(u32-word . st2)` with `(idx << 3) | tag`.
# `st` is `#(mod src-map src-rev nsrc wide-map wide-rev nwide f64-map f64-rev nf64 hc-fast hc-slow bytes-rev ncells)`.
# local
def xa_be_wasm_qs_src_word(lbl, tag, st):
    hit = (al_at(st, 1)).get(lbl)
    if (hit is None):
        idx = al_at(st, 3)
        if (idx >= 536870912):
            raise RuntimeError("xa-be-wasm-qs: source table exceeds 29-bit index limit")
        else:
            st1 = map_put(map_put(map_put(st, 1, map_put(al_at(st, 1), lbl, idx)), 2, cons(lbl, al_at(st, 2))), 3, al_wrap((idx + 1)))
            return cons((al_wrap((idx << 3)) | tag), st1)
    else:
        return cons((al_wrap((hit << 3)) | tag), st)

# Intern a wide 61-bit fixnum into a deduplicated 8-byte data slot `xqw_<i>` for Wasm32 static quotes.
# local
def xa_be_wasm_qs_wide_word(x, st):
    hit = (al_at(st, 4)).get(x)
    if (not (hit is None)):
        return xa_be_wasm_qs_src_word(hit, 2, st)
    else:
        wi = al_at(st, 6)
        lbl = xa_obj_sym("xqw_", wi, al_at(st, 0))
        st1 = map_put(map_put(map_put(st, 4, map_put(al_at(st, 4), x, lbl)), 5, cons(cons(lbl, (x * 8)), al_at(st, 5))), 6, al_wrap((wi + 1)))
        return xa_be_wasm_qs_src_word(lbl, 2, st1)

# Intern a static boxed f64 `(4312, bits)` into `xbw_qsf64_<i>`, returning tag-5 source word `(word . st2)`.
# local
def xa_be_wasm_qs_f64_word(x, st):
    bits = xa_be_a64_f64_to_bits(x)
    hit = (al_at(st, 7)).get(bits)
    if (not (hit is None)):
        return xa_be_wasm_qs_src_word(hit, 5, st)
    else:
        fi = al_at(st, 9)
        lbl = xa_obj_sym("xbw_qsf64_", fi, al_at(st, 0))
        st1 = map_put(map_put(map_put(st, 7, map_put(al_at(st, 7), bits, lbl)), 8, cons(cons(lbl, bits), al_at(st, 8))), 9, al_wrap((fi + 1)))
        return xa_be_wasm_qs_src_word(lbl, 5, st1)

# Encode one non-pair atom into a 32-bit Wasm32 DAG field word (`0..2^32-1`), returning `(word . st2)`.
# local
def xa_be_wasm_qs_enc_atom(x, st):
    if (x is None):
        return cons(7, st)
    elif f64p(x):
        return xa_be_wasm_qs_f64_word(x, st)
    elif numberp(x):
        if ((x >= -268435456) and (x <= 268435455)):
            w0 = al_wrap((x * 8))
            return cons(((w0 + 4294967296) if (w0 < 0) else w0), st)
        elif al_truthy(xa_be_a64_fixnum_fits(x)):
            return xa_be_wasm_qs_wide_word(x, st)
        else:
            pr = xa_cmod_intern_big(number_to_string(x), al_at(st, 0))
            return xa_be_wasm_qs_src_word(xa_obj_sym("xbig_", head(pr), tail(pr)), 2, map_put(st, 0, tail(pr)))
    elif stringp(x):
        if al_num_eq(al_len(x), 0):
            return xa_be_wasm_qs_src_word("rt_val_empty_str", 2, st)
        else:
            pr = xa_cmod_intern_str(x, al_at(st, 0))
            return xa_be_wasm_qs_src_word(xa_obj_sym("xstr_", head(pr), tail(pr)), 4, map_put(st, 0, tail(pr)))
    else:
        low = string_downcase(str(x))
        if al_equal(low, "t"):
            return xa_be_wasm_qs_src_word("rt_val_t", 2, st)
        else:
            pr = xa_cmod_intern_sym(low, al_at(st, 0))
            return xa_be_wasm_qs_src_word(xa_obj_sym("xsym_", head(pr), tail(pr)), 2, map_put(st, 0, tail(pr)))

# Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
# local
def xa_be_wasm_qs_push_cell(car_w, cdr_w, acc):
    if (cdr_w < 268435456):
        return cons(bytes_u64((car_w | al_wrap((cdr_w << 32)))), acc)
    else:
        return cons(bytes_u32(cdr_w), cons(bytes_u32(car_w), acc))

# Hash-cons one pair `(car-w, cdr-w)` into the Wasm32 global DAG in `st`, returning `(cell-field-word . st2)`.
# local
def xa_be_wasm_qs_intern_pair(car_w, cdr_w, st):
    fast_p = (al_bool((car_w < 1073741824)) and al_bool((cdr_w < 1073741824)))
    k = ((al_wrap((car_w << 30)) | cdr_w) if al_truthy(fast_p) else ((car_w * 4294967296) + cdr_w))
    slot = (10 if al_truthy(fast_p) else 11)
    tbl = al_at(st, slot)
    hit = tbl.get(k)
    if (not (hit is None)):
        return cons((al_wrap((hit << 3)) | 1), st)
    else:
        idx = al_at(st, 13)
        if (idx >= 536870912):
            raise RuntimeError("xa-be-wasm-qs: static DAG exceeds 29-bit cell limit")
        else:
            b1 = xa_be_wasm_qs_push_cell(car_w, cdr_w, al_at(st, 12))
            st1 = map_put(map_put(map_put(st, slot, map_put(tbl, k, idx)), 12, b1), 13, al_wrap((idx + 1)))
            return cons((al_wrap((idx << 3)) | 1), st1)

# Bottom-up iterative postorder hash-consing of one static quote into the Wasm32 DAG; returns `(root-idx . st2)`.
# local
def xa_be_wasm_qs_hc_loop(stk, w_stk, st):
    if (stk is None):
        return cons((head(w_stk) >> 3), st)
    else:
        top = head(stk)
        rem = tail(stk)
        if al_num_eq(head(top), 0):
            x = tail(top)
            if pairp(x):
                return xa_be_wasm_qs_hc_loop(cons(cons(0, head(x)), cons(cons(0, tail(x)), cons(cons(1, None), rem))), w_stk, st)
            else:
                r = xa_be_wasm_qs_enc_atom(x, st)
                return xa_be_wasm_qs_hc_loop(rem, cons(head(r), w_stk), tail(r))
        else:
            cdr_w = head(w_stk)
            car_w = head(tail(w_stk))
            r = xa_be_wasm_qs_intern_pair(car_w, cdr_w, st)
            return xa_be_wasm_qs_hc_loop(rem, cons(head(r), tail(tail(w_stk))), tail(r))

# Hash-cons every static quote of `sq` into one shared Wasm32 DAG; returns `(cons roots-fwd st)`.
# local
def xa_be_wasm_qs_images_loop(sq, roots_rev, st):
    if (sq is None):
        return cons(reverse(roots_rev), st)
    else:
        ent = head(sq)
        r = xa_be_wasm_qs_hc_loop([cons(0, tail(ent))], None, st)
        return xa_be_wasm_qs_images_loop(tail(sq), cons(cons(head(ent), head(r)), roots_rev), tail(r))

# Prepend wide-fixnum 8-byte slots onto reversed data accumulator `acc`.
# local
def xa_be_wasm_qs_wide_items(ws, acc):
    if (ws is None):
        return acc
    else:
        w = head(ws)
        return xa_be_wasm_qs_wide_items(tail(ws), cons([48, xa_qs_word_bytes(tail(w))], cons([0, head(w)], acc)))

# Prepend static boxed f64 `(4312, bits)` records onto reversed data accumulator `acc`.
# local
def xa_be_wasm_qs_f64_items(fs, acc):
    if (fs is None):
        return acc
    else:
        f = head(fs)
        return xa_be_wasm_qs_f64_items(tail(fs), cons([46, tail(f)], cons([46, 4312], cons([0, head(f)], cons([50], acc)))))

# Prepend `(root-byte-off+1, &xq_<qid>)` quad pairs onto reversed data accumulator `acc`.
# local
def xa_be_wasm_qs_root_items(roots, mod, acc):
    if (roots is None):
        return acc
    else:
        r = head(roots)
        return xa_be_wasm_qs_root_items(tail(roots), mod, cons([47, xa_obj_sym("xq_", head(r), mod)], cons([46, al_wrap((al_wrap((tail(r) * 24)) + 1))], acc)))

# Build Wasm32 static-quote DAG plan for live quotes `lquos`.
# Returns `(list equos qs-bss-rev qs-data-rev ncells nroots mc2)` (`ncells = 0` when no quotes qualify).
def xa_be_wasm_qs_build(lquos, mc):
    sq = xa_qs_static_quos(lquos, None)
    if (sq is None):
        return [lquos, None, None, 0, 0, mc]
    else:
        sqm = xa_be_wasm_qs_qid_map(sq, {})
        equos = xa_qs_eager_quos(lquos, sqm, None)
        st0 = [mc.get("cmod"), {}, None, 0, {}, None, 0, {}, None, 0, {}, {}, None, 0]
        res = xa_be_wasm_qs_images_loop(sq, None, st0)
        roots = head(res)
        st = tail(res)
        mod = al_at(st, 0)
        ncells = al_at(st, 13)
        nroots = xa_list_len(roots)
        bss_bytes = (al_wrap((al_wrap((ncells * 24)) + 15)) & -16)
        packed = bytes_concat(reverse(al_at(st, 12)))
        qbss = [[49, bss_bytes], [0, "xa_qs_cells"], [51]]
        qdata = (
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
                                                                        (lambda __th_9: cons([48, packed], __th_9))(cons([0, "xqp_all"], __th_8))
                                                                )(xa_be_wasm_qs_root_items(roots, mod, __th_7))
                                                        )(cons([0, "xa_qs_roots"], __th_6))
                                                )(xa_qs_src_items(reverse(al_at(st, 2)), __th_5))
                                        )(cons([0, "xa_qs_src"], __th_4))
                                )(cons([50], __th_3))
                        )(xa_be_wasm_qs_f64_items(reverse(al_at(st, 8)), __th_2))
                )(xa_be_wasm_qs_wide_items(reverse(al_at(st, 5)), __th_1))
        )([[50]])
        return [equos, qbss, qdata, ncells, nroots, map_put(mc, "cmod", mod)]

# Build QID lookup map for static quote entries `sq`.
# local
def xa_be_wasm_qs_qid_map(sq, m):
    if (sq is None):
        return m
    else:
        return xa_be_wasm_qs_qid_map(tail(sq), map_put(m, head(head(sq)), True))

# Emit one field decode of `rt_wasm_qs_unpack`: load u32 `[xqp+src-off]`, decode tag 1/2/4/5/0/7, store at `[dst+dst-off]`.
# Params: 0=cells_p, 1=xqp_p, 2=ncells, 3=src_p, 4=roots_p, 5=nroots. Locals: 6=dst, 7=w, 8=tag, 9=k.
# local
def xa_be_wasm_qs_unpack_field(src_off, dst_off, acc):
    __th_1 = acc
    __th_2 = xa_obj_wasm_local_get(6, __th_1)
    __th_3 = xa_obj_wasm_local_get(1, __th_2)
    __th_4 = xa_obj_wasm_mem(40, 2, src_off, __th_3)
    __th_5 = xa_obj_wasm_local_tee(7, __th_4)
    __th_6 = xa_obj_wasm_i32_const(7, __th_5)
    __th_7 = xa_obj_wasm_op(113, __th_6)
    __th_8 = xa_obj_wasm_local_tee(8, __th_7)
    __th_9 = xa_obj_wasm_i32_const(1, __th_8)
    __th_10 = xa_obj_wasm_op(70, __th_9)
    __th_11 = xa_obj_wasm_if(126, __th_10)
    __th_12 = xa_obj_wasm_local_get(0, __th_11)
    __th_13 = xa_obj_wasm_local_get(7, __th_12)
    __th_14 = xa_obj_wasm_i32_const(3, __th_13)
    __th_15 = xa_obj_wasm_op(118, __th_14)
    __th_16 = xa_obj_wasm_i32_const(24, __th_15)
    __th_17 = xa_obj_wasm_op(108, __th_16)
    __th_18 = xa_obj_wasm_op(106, __th_17)
    __th_19 = xa_obj_wasm_op(173, __th_18)
    __th_20 = xa_obj_wasm_i64_const(1, __th_19)
    __th_21 = xa_obj_wasm_op(132, __th_20)
    __th_22 = xa_obj_wasm_else(__th_21)
    __th_23 = xa_obj_wasm_local_get(8, __th_22)
    __th_24 = xa_obj_wasm_i32_const(2, __th_23)
    __th_25 = xa_obj_wasm_op(70, __th_24)
    __th_26 = xa_obj_wasm_if(126, __th_25)
    __th_27 = xa_obj_wasm_local_get(3, __th_26)
    __th_28 = xa_obj_wasm_local_get(7, __th_27)
    __th_29 = xa_obj_wasm_i32_const(-8, __th_28)
    __th_30 = xa_obj_wasm_op(113, __th_29)
    __th_31 = xa_obj_wasm_op(106, __th_30)
    __th_32 = xa_obj_wasm_mem(40, 2, 0, __th_31)
    __th_33 = xa_obj_wasm_mem(41, 3, 0, __th_32)
    __th_34 = xa_obj_wasm_else(__th_33)
    __th_35 = xa_obj_wasm_local_get(8, __th_34)
    __th_36 = xa_obj_wasm_i32_const(4, __th_35)
    __th_37 = xa_obj_wasm_op(70, __th_36)
    __th_38 = xa_obj_wasm_if(126, __th_37)
    __th_39 = xa_obj_wasm_local_get(3, __th_38)
    __th_40 = xa_obj_wasm_local_get(7, __th_39)
    __th_41 = xa_obj_wasm_i32_const(-8, __th_40)
    __th_42 = xa_obj_wasm_op(113, __th_41)
    __th_43 = xa_obj_wasm_op(106, __th_42)
    __th_44 = xa_obj_wasm_mem(40, 2, 0, __th_43)
    __th_45 = xa_obj_wasm_op(173, __th_44)
    __th_46 = xa_obj_wasm_i64_const(2, __th_45)
    __th_47 = xa_obj_wasm_op(132, __th_46)
    __th_48 = xa_obj_wasm_else(__th_47)
    __th_49 = xa_obj_wasm_local_get(8, __th_48)
    __th_50 = xa_obj_wasm_i32_const(5, __th_49)
    __th_51 = xa_obj_wasm_op(70, __th_50)
    __th_52 = xa_obj_wasm_if(126, __th_51)
    __th_53 = xa_obj_wasm_local_get(3, __th_52)
    __th_54 = xa_obj_wasm_local_get(7, __th_53)
    __th_55 = xa_obj_wasm_i32_const(-8, __th_54)
    __th_56 = xa_obj_wasm_op(113, __th_55)
    __th_57 = xa_obj_wasm_op(106, __th_56)
    __th_58 = xa_obj_wasm_mem(40, 2, 0, __th_57)
    __th_59 = xa_obj_wasm_op(173, __th_58)
    __th_60 = xa_obj_wasm_i64_const(5, __th_59)
    __th_61 = xa_obj_wasm_op(132, __th_60)
    __th_62 = xa_obj_wasm_else(__th_61)
    __th_63 = xa_obj_wasm_local_get(7, __th_62)
    __th_64 = xa_obj_wasm_op(172, __th_63)
    __th_65 = xa_obj_wasm_end(__th_64)
    __th_66 = xa_obj_wasm_end(__th_65)
    __th_67 = xa_obj_wasm_end(__th_66)
    __th_68 = xa_obj_wasm_end(__th_67)
    return xa_obj_wasm_mem(55, 3, dst_off, __th_68)

# Wasm32 stub body of `rt_wasm_qs_unpack(cells_p, xqp_p, ncells, src_p, roots_p, nroots)` (zero GC/allocs).
def xa_be_wasm_qs_unpack_body():
    a0 = (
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
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (lambda __th_12: xa_obj_wasm_mem(55, 3, 0, __th_12))(xa_obj_wasm_i64_const(6152, __th_11))
                                                                                    )(xa_obj_wasm_local_get(6, __th_10))
                                                                            )(xa_obj_wasm_br_if(1, __th_9))
                                                                    )(xa_obj_wasm_op(69, __th_8))
                                                            )(xa_obj_wasm_local_get(9, __th_7))
                                                    )(xa_obj_wasm_loop(64, __th_6))
                                            )(xa_obj_wasm_block(64, __th_5))
                                    )(xa_obj_wasm_local_set(9, __th_4))
                            )(xa_obj_wasm_local_get(2, __th_3))
                    )(xa_obj_wasm_local_set(6, __th_2))
            )(xa_obj_wasm_local_get(0, __th_1))
    )(None)
    a1 = xa_be_wasm_qs_unpack_field(4, 16, xa_be_wasm_qs_unpack_field(0, 8, a0))
    a2 = (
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
                                                                            (
                                                                                lambda __th_10:
                                                                                    (
                                                                                        lambda __th_11:
                                                                                            (
                                                                                                lambda __th_12:
                                                                                                    (
                                                                                                        lambda __th_13:
                                                                                                            (
                                                                                                                lambda __th_14:
                                                                                                                    (
                                                                                                                        lambda __th_15:
                                                                                                                            (
                                                                                                                                lambda __th_16:
                                                                                                                                    (
                                                                                                                                        lambda __th_17:
                                                                                                                                            (
                                                                                                                                                lambda __th_18:
                                                                                                                                                    (
                                                                                                                                                        lambda __th_19:
                                                                                                                                                            (
                                                                                                                                                                lambda __th_20:
                                                                                                                                                                    (
                                                                                                                                                                        lambda __th_21:
                                                                                                                                                                            (
                                                                                                                                                                                lambda __th_22:
                                                                                                                                                                                    (
                                                                                                                                                                                        lambda __th_23:
                                                                                                                                                                                            (
                                                                                                                                                                                                lambda __th_24:
                                                                                                                                                                                                    (
                                                                                                                                                                                                        lambda __th_25:
                                                                                                                                                                                                            (
                                                                                                                                                                                                                lambda __th_26:
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        lambda __th_27:
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                lambda __th_28:
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        lambda __th_29:
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                lambda __th_30:
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        lambda __th_31:
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                lambda __th_32:
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        lambda __th_33:
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                lambda __th_34:
                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                        lambda __th_35:
                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                lambda __th_36:
                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                        lambda __th_37:
                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                lambda __th_38:
                                                                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                                                                        lambda __th_39:
                                                                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                                                                lambda __th_40:
                                                                                                                                                                                                                                                                                                                                    (lambda __th_41: xa_obj_wasm_end(__th_41))(xa_obj_wasm_end(__th_40))
                                                                                                                                                                                                                                                                                                                            )(xa_obj_wasm_br(0, __th_39))
                                                                                                                                                                                                                                                                                                                    )(xa_obj_wasm_local_set(9, __th_38))
                                                                                                                                                                                                                                                                                                            )(xa_obj_wasm_op(107, __th_37))
                                                                                                                                                                                                                                                                                                    )(xa_obj_wasm_i32_const(1, __th_36))
                                                                                                                                                                                                                                                                                            )(xa_obj_wasm_local_get(9, __th_35))
                                                                                                                                                                                                                                                                                    )(xa_obj_wasm_local_set(4, __th_34))
                                                                                                                                                                                                                                                                            )(xa_obj_wasm_op(106, __th_33))
                                                                                                                                                                                                                                                                    )(xa_obj_wasm_i32_const(16, __th_32))
                                                                                                                                                                                                                                                            )(xa_obj_wasm_local_get(4, __th_31))
                                                                                                                                                                                                                                                    )(xa_obj_wasm_mem(55, 3, 0, __th_30))
                                                                                                                                                                                                                                            )(xa_obj_wasm_op(173, __th_29))
                                                                                                                                                                                                                                    )(xa_obj_wasm_op(106, __th_28))
                                                                                                                                                                                                                            )(xa_obj_wasm_mem(40, 2, 0, __th_27))
                                                                                                                                                                                                                    )(xa_obj_wasm_local_get(4, __th_26))
                                                                                                                                                                                                            )(xa_obj_wasm_local_get(0, __th_25))
                                                                                                                                                                                                    )(xa_obj_wasm_mem(40, 2, 8, __th_24))
                                                                                                                                                                                            )(xa_obj_wasm_local_get(4, __th_23))
                                                                                                                                                                                    )(xa_obj_wasm_br_if(1, __th_22))
                                                                                                                                                                            )(xa_obj_wasm_op(69, __th_21))
                                                                                                                                                                    )(xa_obj_wasm_local_get(9, __th_20))
                                                                                                                                                            )(xa_obj_wasm_loop(64, __th_19))
                                                                                                                                                    )(xa_obj_wasm_block(64, __th_18))
                                                                                                                                            )(xa_obj_wasm_local_set(9, __th_17))
                                                                                                                                    )(xa_obj_wasm_local_get(5, __th_16))
                                                                                                                            )(xa_obj_wasm_end(__th_15))
                                                                                                                    )(xa_obj_wasm_end(__th_14))
                                                                                                            )(xa_obj_wasm_br(0, __th_13))
                                                                                                    )(xa_obj_wasm_local_set(9, __th_12))
                                                                                            )(xa_obj_wasm_op(107, __th_11))
                                                                                    )(xa_obj_wasm_i32_const(1, __th_10))
                                                                            )(xa_obj_wasm_local_get(9, __th_9))
                                                                    )(xa_obj_wasm_local_set(6, __th_8))
                                                            )(xa_obj_wasm_op(106, __th_7))
                                                    )(xa_obj_wasm_i32_const(24, __th_6))
                                            )(xa_obj_wasm_local_get(6, __th_5))
                                    )(xa_obj_wasm_local_set(1, __th_4))
                            )(xa_obj_wasm_op(106, __th_3))
                    )(xa_obj_wasm_i32_const(8, __th_2))
            )(xa_obj_wasm_local_get(1, __th_1))
    )(a1)
    return [[127, 127, 127, 127], a2]

# Intern string `s` into `.debug_str` state `(list tbl parts-rev pos)`, returning `(cons off st2)`.
# local
def xa_be_wasm_dw_str(s, st):
    hit = (nth(0, st)).get(s)
    if (not (hit is None)):
        return cons(hit, st)
    else:
        pos = nth(2, st)
        cs = xa_dw_cstr(s)
        st1 = [map_put(nth(0, st), s, pos), cons(cs, nth(1, st)), al_wrap((pos + al_len(cs)))]
        return cons(pos, st1)

# Map surviving pre-shake user function indices `[i, end)` through `remap` into a post-shake membership set.
# local
def xa_be_wasm_dw_user_set(i, end, remap, m):
    if (i >= end):
        return m
    else:
        ni = remap.get(i)
        return xa_be_wasm_dw_user_set(al_wrap((i + 1)), end, remap, (m if (ni is None) else map_put(m, ni, True)))

# Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`, returning `nil` if unresolved.
# local
def xa_be_wasm_dw_fl(nm, lmap):
    k = xa_dw_line_key(nm)
    h = lmap.get(nm)
    if (h is None):
        return lmap.get(k)
    else:
        return h

# Build DWARF subprogram records `(list name file line low-pc size stmts)` strictly for resolved user functions.
# local
def xa_be_wasm_dw_subs(spans, names, drows, user_set, lmap, idx, acc):
    if (spans is None):
        return reverse(acc)
    else:
        sp = head(spans)
        low = head(sp)
        sz = tail(sp)
        nm = (head(names) if pairp(names) else None)
        stmts = (head(drows) if pairp(drows) else None)
        fl = (
            xa_be_wasm_dw_fl(nm, lmap)
            if ((not (user_set.get(idx) is None)) and stringp(nm) and (sz > 0))
            else None
        )
        return xa_be_wasm_dw_subs(tail(spans), (tail(names) if pairp(names) else None), (tail(drows) if pairp(drows) else None), user_set, lmap, al_wrap((idx + 1)), (acc if (fl is None) else cons([nm, head(fl), tail(fl), low, sz, stmts], acc)))

# Compute `(cons min-low max-end)` across subprogram records `subs`.
# local
def xa_be_wasm_dw_bounds(subs, lo, hi):
    if (subs is None):
        return cons(lo, hi)
    else:
        s = head(subs)
        a = nth(3, s)
        b = al_wrap((a + nth(4, s)))
        return xa_be_wasm_dw_bounds(tail(subs), (a if (a < lo) else lo), (b if (b > hi) else hi))

# Standard DWARF v4 `.debug_abbrev` for WebAssembly (`DW_TAG_compile_unit` + `DW_TAG_subprogram`, 32-bit PCs).
# local
def xa_be_wasm_dw_abbrev():
    return xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u8(17),
            xa_dw_u8(1),
            xa_dw_u8(37),
            xa_dw_u8(14),
            xa_dw_u8(19),
            xa_dw_u8(5),
            xa_dw_u8(3),
            xa_dw_u8(14),
            xa_dw_u8(27),
            xa_dw_u8(14),
            xa_dw_u8(16),
            xa_dw_u8(23),
            xa_dw_u8(17),
            xa_dw_u8(1),
            xa_dw_u8(18),
            xa_dw_u8(6),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(2),
            xa_dw_u8(46),
            xa_dw_u8(0),
            xa_dw_u8(3),
            xa_dw_u8(14),
            xa_dw_u8(58),
            xa_dw_u8(6),
            xa_dw_u8(59),
            xa_dw_u8(6),
            xa_dw_u8(17),
            xa_dw_u8(1),
            xa_dw_u8(18),
            xa_dw_u8(6),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(0)
        ]
    )

# Encode all `DW_TAG_subprogram` DIEs into reversed byte-string chunks, updating `.debug_str` state `st`.
# local
def xa_be_wasm_dw_sub_dies(subs, st, acc):
    if (subs is None):
        return cons(reverse(acc), st)
    else:
        s = head(subs)
        sr = xa_be_wasm_dw_str(nth(0, s), st)
        die = xa_dw_join(
            [
                xa_dw_u8(2),
                xa_dw_u32(head(sr)),
                xa_dw_u32(nth(1, s)),
                xa_dw_u32(nth(2, s)),
                xa_dw_u32(nth(3, s)),
                xa_dw_u32(nth(4, s))
            ]
        )
        return xa_be_wasm_dw_sub_dies(tail(subs), tail(sr), cons(die, acc))

# Emit statement-level line-program opcodes for one subprogram's exact `(rel-off . src)` list.
# local
def xa_be_wasm_dw_line_stmts(stmts, sz, cur_rel, cur_file, cur_line, acc):
    if (stmts is None):
        return cons(cur_rel, acc)
    else:
        r = head(stmts)
        ro = head(r)
        src = tail(r)
        f = xa_dws_src_file(src)
        l = xa_dws_src_line(src)
        if ((ro <= cur_rel) or
            (ro >= sz) or
            (f <= 0) or
            (l <= 0) or
            (al_num_eq(f, cur_file) and al_num_eq(l, cur_line))):
            return xa_be_wasm_dw_line_stmts(tail(stmts), sz, cur_rel, cur_file, cur_line, acc)
        else:
            a1 = (acc if al_num_eq(f, cur_file) else cons(xa_dw_uleb(f), cons(xa_dw_u8(4), acc)))
            a2 = (
                a1
                if al_num_eq(l, cur_line)
                else cons(xa_dw_sleb(al_wrap((l - cur_line))), cons(xa_dw_u8(3), a1))
            )
            a3 = cons(xa_dw_u8(1), cons(xa_dw_uleb(al_wrap((ro - cur_rel))), cons(xa_dw_u8(2), a2)))
            return xa_be_wasm_dw_line_stmts(tail(stmts), sz, ro, f, l, a3)

# Emit `.debug_line` sequences for all subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
# local
def xa_be_wasm_dw_line_seqs(subs, acc):
    if (subs is None):
        return xa_dw_join(reverse(acc))
    else:
        s = head(subs)
        f = nth(1, s)
        l = nth(2, s)
        low = nth(3, s)
        sz = nth(4, s)
        stmts = nth(5, s)
        a0 = cons(
            xa_dw_u8(1),
            cons(
                xa_dw_sleb(al_wrap((l - 1))),
                cons(
                    xa_dw_u8(3),
                    cons(
                        xa_dw_uleb(f),
                        cons(
                            xa_dw_u8(4),
                            cons(xa_dw_u32(low), cons(xa_dw_u8(2), cons(xa_dw_u8(5), cons(xa_dw_u8(0), acc))))
                        )
                    )
                )
            )
        )
        sr = xa_be_wasm_dw_line_stmts(stmts, sz, 0, f, l, a0)
        a1 = cons(
            xa_dw_u8(1),
            cons(
                xa_dw_u8(1),
                cons(xa_dw_u8(0), cons(xa_dw_uleb(al_wrap((sz - head(sr)))), cons(xa_dw_u8(2), tail(sr))))
            )
        )
        return xa_be_wasm_dw_line_seqs(tail(subs), a1)

# Build DWARF v4 `.debug_line` payload for `subs` and source file list `usrcs`.
# local
def xa_be_wasm_dw_line(subs, usrcs):
    files = (["<alien>"] if (usrcs is None) else usrcs)
    pro = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(251),
            xa_dw_u8(14),
            xa_dw_u8(13),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_line_files(files, None)
        ]
    )
    prog = xa_be_wasm_dw_line_seqs(subs, None)
    ulen = al_wrap((al_wrap((6 + al_len(pro))) + al_len(prog)))
    return xa_dw_join([xa_dw_u32(ulen), xa_dw_u16(4), xa_dw_u32(al_len(pro)), pro, prog])

# Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
# when `-g` (`dbg`) is active; returns `nil` (zero bytes) when `dbg` is `nil`.
# !caps: (!fs-ro !try)
def xa_be_wasm_dwarf_customs(funcs, all_names, dbg_rows, nimp, u_start, u_end, remap, dbg):
    if (dbg is None):
        return None
    else:
        disp = xa_dw_display(dbg)
        cdir = al_at(disp, 0)
        usrcs = al_at(disp, 1)
        scan = xa_dw_scan_sources(nth(1, dbg))
        lmap = al_at(scan, 0)
        spans = xa_obj_wasm_code_spans(funcs)
        kept = xa_be_wasm_keep_names(all_names, 0, remap, None)
        fnames = xa_be_wasm_drop_n(kept, nimp)
        uset = xa_be_wasm_dw_user_set(u_start, u_end, remap, {})
        subs = xa_be_wasm_dw_subs(spans, fnames, dbg_rows, uset, lmap, nimp, None)
        bnds = (cons(0, 0) if (subs is None) else xa_be_wasm_dw_bounds(subs, nth(3, head(subs)), 0))
        cu_lo = head(bnds)
        cu_sz = al_wrap((tail(bnds) - cu_lo))
        st0 = [map_put({}, "", 0), [xa_dw_u8(0)], 1]
        p0 = xa_be_wasm_dw_str(xa_dw_producer(), st0)
        p1 = xa_be_wasm_dw_str((head(usrcs) if pairp(usrcs) else "<alien>"), tail(p0))
        p2 = xa_be_wasm_dw_str(cdir, tail(p1))
        sd = xa_be_wasm_dw_sub_dies(subs, tail(p2), None)
        cu_die = xa_dw_join(
            [
                xa_dw_u8(1),
                xa_dw_u32(head(p0)),
                xa_dw_u16(xa_dw_lang()),
                xa_dw_u32(head(p1)),
                xa_dw_u32(head(p2)),
                xa_dw_u32(0),
                xa_dw_u32(cu_lo),
                xa_dw_u32(cu_sz)
            ]
        )
        body = xa_dw_join(cons(cu_die, xa_append_fast(head(sd), [xa_dw_u8(0)])))
        info = xa_dw_join([xa_dw_u32(al_wrap((7 + al_len(body)))), xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(4), body])
        abbrev = xa_be_wasm_dw_abbrev()
        line = xa_be_wasm_dw_line(subs, usrcs)
        dstr = xa_dw_join(reverse(nth(1, tail(sd))))
        return [[".debug_abbrev", abbrev], [".debug_info", info], [".debug_line", line], [".debug_str", dstr]]

# AIR fixture testing indexed `mchk-skip` firing on same-width RMW and NOT firing on mixed-width accesses.
# local
def xa_be_wasm_p4_mchk_fixture():
    return [
        sym("air-module"),
        sym("wasmp4mchk"),
        [
            sym("func"),
            sym("rmw_same"),
            [[sym("p"), sym("ptr")], [sym("i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("read"), sym("write"), sym("trap")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("p"), sym("ptr")], [sym("i"), sym("i64")]],
                [
                    sym("="),
                    [sym("x"), sym("i64")],
                    [sym("l.loadx"), [sym("type"), sym("i64")], sym("p"), sym("i"), [sym("i"), 8], [sym("i"), 16]]
                ],
                [sym("="), [sym("y"), sym("i64")], [sym("l.add"), sym("x"), [sym("i"), 1]]],
                [
                    sym("l.storex"),
                    [sym("type"), sym("i64")],
                    sym("p"),
                    sym("i"),
                    [sym("i"), 8],
                    [sym("i"), 16],
                    sym("y")
                ],
                [sym("ret"), sym("y")]
            ]
        ],
        [
            sym("func"),
            sym("rmw_diff"),
            [[sym("p"), sym("ptr")], [sym("i"), sym("i64")], [sym("j"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("read"), sym("write"), sym("trap")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("p"), sym("ptr")], [sym("i"), sym("i64")], [sym("j"), sym("i64")]],
                [
                    sym("="),
                    [sym("x"), sym("i64")],
                    [sym("l.loadx"), [sym("type"), sym("i64")], sym("p"), sym("i"), [sym("i"), 8], [sym("i"), 16]]
                ],
                [sym("="), [sym("y"), sym("i64")], [sym("l.add"), sym("x"), [sym("i"), 1]]],
                [
                    sym("l.storex"),
                    [sym("type"), sym("i64")],
                    sym("p"),
                    sym("j"),
                    [sym("i"), 8],
                    [sym("i"), 16],
                    sym("y")
                ],
                [sym("ret"), sym("y")]
            ]
        ],
        [
            sym("func"),
            sym("mix_idx"),
            [[sym("p"), sym("ptr")], [sym("i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("read"), sym("write"), sym("trap")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("p"), sym("ptr")], [sym("i"), sym("i64")]],
                [
                    sym("="),
                    [sym("b"), sym("i8")],
                    [sym("l.loadx"), [sym("type"), sym("i8")], sym("p"), sym("i"), [sym("i"), 1], [sym("i"), 16]]
                ],
                [sym("="), [sym("x"), sym("i64")], [sym("l.zext"), [sym("type"), sym("i64")], sym("b")]],
                [
                    sym("l.storex"),
                    [sym("type"), sym("i64")],
                    sym("p"),
                    sym("i"),
                    [sym("i"), 1],
                    [sym("i"), 16],
                    sym("x")
                ],
                [sym("ret"), sym("x")]
            ]
        ],
        [
            sym("func"),
            sym("mix_fix"),
            [[sym("p"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), [sym("effects"), sym("read"), sym("write"), sym("trap")], [sym("caps")]],
            [
                sym("block"),
                sym("entry"),
                [[sym("p"), sym("ptr")]],
                [
                    sym("="),
                    [sym("b"), sym("i8")],
                    [sym("l.load"), [sym("type"), sym("i8")], sym("p"), [sym("i"), 16]]
                ],
                [sym("="), [sym("x"), sym("i64")], [sym("l.zext"), [sym("type"), sym("i64")], sym("b")]],
                [sym("l.store"), [sym("type"), sym("i64")], sym("p"), [sym("i"), 16], sym("x")],
                [sym("ret"), sym("x")]
            ]
        ]
    ]

# Count `mchk-skip` entries for AIR function `fn`.
# local
def xa_be_wasm_p4_skip_cnt(fn):
    mc = map_put({}, "nogc", {})
    fx = xa_be_wasm_mk_fx(fn, None, None, None, mc)
    sk = fx.get("mchk-skip")
    if (sk is None):
        return 0
    else:
        return al_len(sk)

# Unit self-test for `xa-be-wasm-peep-opt` (`prev-bool` soundness) and `xa-be-wasm-dedup-loop` (strict immutable allowlist).
# local
def xa_be_wasm_p6_peep_dedup_selftest():
    p1 = xa_be_wasm_peep_opt([32, 69, 65, 0, 114, 69, 69, 11], 70)
    p2 = xa_be_wasm_peep_opt([65, 69, 65, 0, 26, 69, 69, 11], 1)
    p3 = xa_be_wasm_peep_opt([32, 0, 40, 2, 80, 65, 0, 106, 69, 69, 11], 1)
    p4 = xa_be_wasm_peep_opt([32, 0, 32, 1, 72, [sym("tbr")], 69, 69, 11], 2)
    p5 = xa_be_wasm_peep_opt([32, 0, 65, 0, 70, 69, 69, 11], 1)
    p6 = xa_be_wasm_peep_opt([32, 0, 65, 0, 70, [sym("dbg"), 42], 69, 69, 11], 1)
    dd = xa_be_wasm_dedup_loop(
        [
            [50],
            [0, "rt_d_aead_hw_flags"],
            [46, 0],
            [50],
            [0, "rt_d_sha512_hw_flags"],
            [46, 0],
            [50],
            [0, "rt_d_sslot_hdr"],
            [46, 0],
            [50],
            [0, "rt_d_sym_t_obj"],
            [46, 0],
            [50],
            [0, "xbw_dr_0"],
            [46, 0],
            [50],
            [0, "xbw_dr_1"],
            [46, 0],
            [50],
            [0, "xstr_1"],
            [46, 42],
            [50],
            [0, "xstr_2"],
            [46, 42],
            [50],
            [0, "xbw_df64_0"],
            [46, 123],
            [50],
            [0, "xbw_df64_1"],
            [46, 123]
        ],
        0,
        {},
        {},
        None
    )
    al = tail(dd)
    if (not al_equal(p1, [32, 69, 69, 69, 11])):
        raise RuntimeError(("p6 peep M1 local.get 69 failed: " + format_sexp(p1)))
    elif (not al_equal(p2, [65, 69, 69, 69, 11])):
        raise RuntimeError(("p6 peep M1 i32.const -59 failed: " + format_sexp(p2)))
    elif (not al_equal(p3, [32, 0, 40, 2, 80, 69, 69, 11])):
        raise RuntimeError(("p6 peep M1 i32.load off=80 failed: " + format_sexp(p3)))
    elif (not al_equal(p4, [32, 0, 32, 1, 72, [sym("tbr")], 69, 69, 11])):
        raise RuntimeError(("p6 peep M1 tbr failed: " + format_sexp(p4)))
    elif (not al_equal(p5, [32, 0, 69, 11])):
        raise RuntimeError(("p6 peep M1 genuine i32.eq fold failed: " + format_sexp(p5)))
    elif (not al_equal(p6, [32, 0, 69, [sym("dbg"), 42], 11])):
        raise RuntimeError(("p6 peep M1 dbg fold failed: " + format_sexp(p6)))
    elif ((not (al.get("rt_d_sha512_hw_flags") is None)) or
        (not (al.get("rt_d_sslot_hdr") is None)) or
        (not (al.get("rt_d_sym_t_obj") is None)) or
        (not (al.get("xbw_dr_1") is None))):
        raise RuntimeError(("p6 dedup M2 collapsed mutable data: " + format_sexp(al)))
    elif (not (al_equal(al.get("xstr_2"), "xstr_1") and al_equal(al.get("xbw_df64_1"), "xbw_df64_0"))):
        raise RuntimeError(("p6 dedup M2 missed immutable dedup: " + format_sexp(al)))
    elif (not al_truthy(xa_be_wasm_wave2_selftest())):
        raise RuntimeError("wasm wave2 selftest failed")
    else:
        return True

# CLI self-test (`alien-compiler --call xa-be-wasm-p4-selftest-cli`) verifying indexed check skip, mixed-width guard,
# compile-time shadow-stack capacity fail-closed check, peephole `prev-bool` soundness, and strict immutable dedup.
# !caps: (!io !try)
def xa_be_wasm_p4_selftest_cli():
    parsed = xa_air_parse_mod(xa_be_wasm_p4_mchk_fixture())
    m = (raise_err(tail(parsed)) if al_truthy(xa_air_err_p(parsed)) else tail(parsed))
    chk = xa_air_verify_mod_opts(m, True)
    fs = (
        xa_air_mod_funcs(m)
        if al_truthy(head(chk))
        else raise_err(xa_air_drv_join_errs(nth(1, chk), ""))
    )
    c_same = xa_be_wasm_p4_skip_cnt(nth(0, fs))
    c_diff = xa_be_wasm_p4_skip_cnt(nth(1, fs))
    c_mixi = xa_be_wasm_p4_skip_cnt(nth(2, fs))
    c_mixf = xa_be_wasm_p4_skip_cnt(nth(3, fs))
    mc_cmp = map_put({}, "wo", map_put({}, "compact", True))
    mc_def = map_put({}, "wo", {})
    _1 = (
        True
        if (al_num_eq(c_same, 1) and
            al_num_eq(c_diff, 0) and
            al_num_eq(c_mixi, 0) and
            al_num_eq(c_mixf, 0))
        else raise_err(("p4 mchk-skip mismatch: " + format_sexp([c_same, c_diff, c_mixi, c_mixf])))
    )
    _2 = xa_be_wasm_q_check_cap(16, mc_cmp)
    _3 = xa_be_wasm_q_check_cap(20000, mc_def)
    _4 = xa_be_wasm_p6_peep_dedup_selftest()
    r_cmp = xa_try((lambda : xa_be_wasm_q_check_cap(20000, mc_cmp)))
    r_def = xa_try((lambda : xa_be_wasm_q_check_cap(150000, mc_def)))
    if (al_eq(al_at(r_cmp, 0), sym("err")) and al_eq(al_at(r_def, 0), sym("err"))):
        print("[PASS] wasm p4 mchk-skip + mixed-width + shadow-cap + p6 peep/dedup self-test")
        return 0
    else:
        raise RuntimeError(("p4 shadow-cap guard did not fail closed: " + format_sexp([r_cmp, r_def])))

# Scan NUL-separated `/proc/self/environ` buffer `buf` for `key` (including `=`) and return its value or nil.
# local
def xa_be_wasm_env_find(buf, pos, n, key, klen):
    if (pos >= n):
        return None
    else:
        z = string_find(buf, bytes_byte(0), pos)
        end = (n if (z < 0) else z)
        if ((al_wrap((end - pos)) >= klen) and al_truthy(string_eq_at(buf, pos, key))):
            return al_sub(buf, al_wrap((pos + klen)), end)
        else:
            return xa_be_wasm_env_find(buf, al_wrap((end + 1)), n, key, klen)

# Overflow-safe decimal integer parser returning -1 on empty/non-digit, saturating above 64 to 65.
# local
def xa_be_wasm_parse_u64_pos(s, i, n, acc):
    if (i >= n):
        if al_num_eq(n, 0):
            return -1
        else:
            return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            nxt = (65 if (acc > 64) else al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
            return xa_be_wasm_parse_u64_pos(s, al_wrap((i + 1)), n, nxt)
        else:
            return -1

# Strip trailing ASCII whitespace/CR/LF bytes from string `s`.
# local
def xa_be_wasm_trim_ws(s):
    n = al_len(s)
    if ((n > 0) and
        al_truthy((
            lambda c:
                (
                    al_bool(al_num_eq(c, 10)) or
                    (al_bool(al_num_eq(c, 13)) or (al_bool(al_num_eq(c, 32)) or al_bool(al_num_eq(c, 9))))
                )
        )(al_at(s, al_wrap((n - 1)))))):
        return xa_be_wasm_trim_ws(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return s

# Detect host CPU count on Darwin via `sysctl -n hw.ncpu` when `/proc/cpuinfo` is absent (0 on Linux/failure).
# !caps: (!fs-ro !exec !try)
def xa_be_wasm_detect_darwin_cpus():
    ci = xa_try((lambda : read_file("/proc/cpuinfo")))
    if (al_eq(al_at(ci, 0), sym("ok")) and stringp(al_at(ci, 1))):
        return 0
    else:
        sr = xa_try((lambda : sys_exec(["/usr/sbin/sysctl", "-n", "hw.ncpu"], "")))
        if (not (al_eq(al_at(sr, 0), sym("ok")) and al_num_eq(al_at(al_at(sr, 1), 0), 0))):
            return 0
        else:
            s = xa_be_wasm_trim_ws(al_at(al_at(sr, 1), 1))
            n = xa_be_wasm_parse_u64_pos(s, 0, al_len(s), 0)
            if (n < 1):
                return 0
            elif (n > 16):
                return 16
            else:
                return n

# Read `ALIEN_PAR_WORKERS` (via `/proc/self/environ` on Linux or `/bin/sh` when procfs is absent) with Darwin `sysctl` fallback.
# !caps: (!fs-ro !exec !try)
def xa_be_wasm_read_par_workers():
    pr = xa_try((lambda : read_file("/proc/self/environ")))
    v = (
        xa_be_wasm_env_find(al_at(pr, 1), 0, al_len(al_at(pr, 1)), "ALIEN_PAR_WORKERS=", 18)
        if (al_eq(al_at(pr, 0), sym("ok")) and stringp(al_at(pr, 1)))
        else (
            lambda sr:
                (
                    al_at(al_at(sr, 1), 1)
                    if (al_eq(al_at(sr, 0), sym("ok")) and al_num_eq(al_at(al_at(sr, 1), 0), 0))
                    else None
                )
        )(xa_try((lambda : sys_exec(["/bin/sh", "-c", "printf '%s' \"$ALIEN_PAR_WORKERS\""], ""))))
    )
    n = (
        0
        if ((v is None) or al_num_eq(al_len(v), 0))
        else xa_be_wasm_parse_u64_pos(v, 0, al_len(v), 0)
    )
    if (n > 64):
        return 64
    elif (n >= 1):
        return n
    else:
        return xa_be_wasm_detect_darwin_cpus()

# Choose parallel worker count for `n` Wasm32 work items honoring `par-workers` in `mc`.
# local
def xa_be_wasm_choose_workers(n, mc):
    w = mc.get("par-workers")
    if (numberp(w) and al_num_eq(w, 1)):
        return 1
    elif (numberp(w) and (w >= 2)):
        if (w < n):
            return w
        else:
            return n
    else:
        return xa_air_choose_nchunks(n, None)

# Pre-intern one AIR operand into `mc` so parallel workers share read-only constant tables.
# local
def xa_be_wasm_preintern_op(op, boxed, dm, rt_p, mc):
    tag = xa_air_v_op_tag(op)
    a1 = xa_air_v_op_arg1(op)
    if (al_eq(tag, sym("imm-i")) and al_truthy(boxed) and (not al_truthy(xa_be_a64_fixnum_fits(a1)))):
        return tail(xa_be_wasm_int_val(a1, mc, None))
    elif (al_eq(tag, sym("imm-f")) and al_truthy(boxed)):
        return tail(xa_be_wasm_static_f64_box(xa_be_wasm_fbits(a1), mc, None))
    elif al_eq(tag, sym("imm-sym")):
        return tail(xa_be_wasm_sym_const(str(a1), mc, None))
    elif al_eq(tag, sym("imm-str")):
        return tail(xa_be_wasm_str_const(a1, mc, None))
    elif al_eq(tag, sym("imm-data")):
        entry = (None if (dm is None) else dm.get(a1))
        if (entry is None):
            return mc
        else:
            k = nth(0, entry)
            if (al_equal(k, "u8-vec") or al_equal(k, "i32-vec") or al_equal(k, "i64-vec")):
                return mc
            else:
                return tail(xa_be_wasm_data_const(a1, boxed, map_put(map_put({}, "dm", dm), "rt-p", rt_p), mc, None))
    else:
        return mc

# Pre-intern a list of AIR operands into `mc`.
# local
def xa_be_wasm_preintern_ops(ops, boxed, dm, rt_p, mc):
    if (ops is None):
        return mc
    else:
        return xa_be_wasm_preintern_ops(tail(ops), boxed, dm, rt_p, xa_be_wasm_preintern_op(head(ops), boxed, dm, rt_p, mc))

# Pre-intern constant operands of block instructions `i..n-1` into `mc`.
# local
def xa_be_wasm_preintern_insts(insts, i, n, dm, rt_p, mc):
    if (i >= n):
        return mc
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        boxed = (al_equal(op, "h.const") or al_equal(op, "h.box"))
        return xa_be_wasm_preintern_insts(insts, al_wrap((i + 1)), n, dm, rt_p, xa_be_wasm_preintern_ops(xa_air_inst_args(ins), boxed, dm, rt_p, mc))

# Pre-intern constant operands across blocks `bi..nb-1` of one function into `mc`.
# local
def xa_be_wasm_preintern_blks(blks, bi, nb, dm, rt_p, mc):
    if (bi >= nb):
        return mc
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        mc1 = xa_be_wasm_preintern_insts(insts, 0, xa_air_v_ninsts(insts), dm, rt_p, mc)
        tm = xa_air_blk_term(b)
        mc2 = (mc1 if (tm is None) else xa_be_wasm_preintern_ops(xa_air_term_args(tm), None, dm, rt_p, mc1))
        return xa_be_wasm_preintern_blks(blks, al_wrap((bi + 1)), nb, dm, rt_p, mc2)

# Deterministically pre-intern constant operands across `fns` in module order before parallel lowering.
# local
def xa_be_wasm_preintern_fns(fns, dm, rt_p, mc):
    if (fns is None):
        return mc
    else:
        blks = xa_air_fn_blocks(head(fns))
        return xa_be_wasm_preintern_fns(tail(fns), dm, rt_p, xa_be_wasm_preintern_blks(blks, 0, xa_air_v_nblks(blks), dm, rt_p, mc))

# Worker inner loop compiling one LPT bucket of `(idx . fn)` pairs against read-only `mc`.
# local
def xa_be_wasm_par_compile_loop(items, dm, flm, rt_p, mc, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        r = xa_be_wasm_compile_fn(tail(it), dm, flm, rt_p, mc)
        return xa_be_wasm_par_compile_loop(tail(items), dm, flm, rt_p, mc, cons(cons(head(it), (head(r) if al_eq(tail(r), mc) else None)), acc))

# `pmap-vec` worker compiling one LPT chunk of AIR functions into Wasm records.
def xa_be_wasm_par_compile_chunk(task):
    sh = tail(task)
    return xa_be_wasm_par_compile_loop(head(task), nth(0, sh), nth(1, sh), nth(2, sh), nth(3, sh), None)

# Collect non-empty index-sorted chunk result lists from a `pmap-vec` output vector.
# local
def xa_be_wasm_par_collect_runs(res_vec, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ps = al_vec_ref(res_vec, i)
        return xa_be_wasm_par_collect_runs(res_vec, al_wrap((i + 1)), n, (acc if (ps is None) else cons(ps, acc)))

# Reassemble compiled records in `0..n-1` order, recompiling any rare `mc`-mutating function sequentially.
# local
def xa_be_wasm_par_merge_compile(pairs, fns_vec, dm, flm, rt_p, mc, acc):
    if (pairs is None):
        return cons(acc, mc)
    else:
        p = head(pairs)
        rec = tail(p)
        if (not (rec is None)):
            return xa_be_wasm_par_merge_compile(tail(pairs), fns_vec, dm, flm, rt_p, mc, cons(rec, acc))
        else:
            r = xa_be_wasm_compile_fn(al_vec_ref(fns_vec, head(p)), dm, flm, rt_p, mc)
            return xa_be_wasm_par_merge_compile(tail(pairs), fns_vec, dm, flm, rt_p, tail(r), cons(head(r), acc))

# Compile AIR functions to Wasm records using deterministic LPT `pmap-vec` waves when large enough.
def xa_be_wasm_compile_fns_par(fns, dm, flm, rt_p, mc):
    if (fns is None):
        return cons(None, mc)
    else:
        tg = xa_air_opt_par_tag_all(fns, 0, None, 0)
        n = nth(1, tg)
        tw = nth(2, tg)
        if ((n < 16) or (tw < 160)):
            return xa_be_wasm_compile_fns(fns, dm, flm, rt_p, mc, None)
        else:
            mc1 = xa_be_wasm_preintern_fns(fns, dm, rt_p, mc)
            nw = xa_be_wasm_choose_workers(n, mc1)
            if (nw <= 1):
                return xa_be_wasm_compile_fns(fns, dm, flm, rt_p, mc1, None)
            else:
                buckets = xa_air_opt_par_lpt_buckets(nth(0, tg), nw)
                tasks = xa_air_opt_par_mk_tasks(buckets, [dm, flm, rt_p, mc1], None)
                res_vec = pmap_vec(xa_be_wasm_par_compile_chunk, tasks)
                merged = xa_air_opt_par_merge_runs_idx(xa_be_wasm_par_collect_runs(res_vec, 0, al_len(res_vec), None))
                return xa_be_wasm_par_merge_compile(merged, xa_air_list_to_vec(fns), dm, flm, rt_p, mc1, None)

# True for pure side-effect-free 1-push opcodes whose output followed by `drop` can be elided.
# local
def xa_be_wasm_peep_pure_push_p(op):
    return (
        al_bool(al_num_eq(op, 32)) or
        (al_bool(al_num_eq(op, 35)) or (al_bool((op >= 65)) and al_bool((op <= 68))))
    )

# Match `i32.const 0` (`65 0`) followed (across `(dbg src)`) by `i32.eq`, identity binop, `i32.ne+(br_if|if)`, or `drop`.
# local
def xa_be_wasm_peep_i32z(rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r = head(sk)
    if (not (pairp(r) and (not pairp(head(r))))):
        return None
    else:
        op2 = head(r)
        if al_num_eq(op2, 70):
            return [tail(r), sym("eqz"), cons(69, tail(sk))]
        elif (al_num_eq(op2, 106) or
            al_num_eq(op2, 107) or
            al_num_eq(op2, 114) or
            al_num_eq(op2, 115) or
            al_num_eq(op2, 116) or
            al_num_eq(op2, 117) or
            al_num_eq(op2, 118) or
            al_num_eq(op2, 26)):
            return [tail(r), None, tail(sk)]
        elif al_num_eq(op2, 71):
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(r), tail(sk))
            r2 = head(sk2)
            if (pairp(r2) and (not pairp(head(r2))) and (al_num_eq(head(r2), 13) or al_num_eq(head(r2), 4))):
                return [r2, None, tail(sk2)]
            else:
                return None
        else:
            return None

# Match `i64.const 0` (`66 0`) followed (across `(dbg src)`) by `i64.eq`, `i64.ne` (+ `i32.eqz`/`if..else`), identity binop, or `drop`.
# local
def xa_be_wasm_peep_i64z(rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r = head(sk)
    if (not (pairp(r) and (not pairp(head(r))))):
        return None
    else:
        op2 = head(r)
        if al_num_eq(op2, 81):
            return [tail(r), sym("bool"), cons(80, tail(sk))]
        elif (al_num_eq(op2, 124) or
            al_num_eq(op2, 125) or
            al_num_eq(op2, 132) or
            al_num_eq(op2, 133) or
            al_num_eq(op2, 134) or
            al_num_eq(op2, 135) or
            al_num_eq(op2, 136) or
            al_num_eq(op2, 26)):
            return [tail(r), None, tail(sk)]
        elif al_num_eq(op2, 82):
            sk2 = xa_obj_wasm_pp_skip_dbg(tail(r), tail(sk))
            r2 = head(sk2)
            if (pairp(r2) and (not pairp(head(r2))) and al_num_eq(head(r2), 69)):
                return [tail(r2), sym("bool"), cons(80, tail(sk2))]
            elif (pairp(r2) and
                (not pairp(head(r2))) and
                al_num_eq(head(r2), 4) and
                pairp(tail(r2)) and
                (not pairp(head(tail(r2))))):
                sp = xa_be_wasm_peep_split_if(tail(tail(r2)), 0, None, None, None)
                if (sp is None):
                    return [tail(r), sym("i64ne0"), cons(82, cons(0, cons(66, tail(sk))))]
                else:
                    reord = xa_append_fast(nth(1, sp), cons(5, xa_append_fast(nth(0, sp), cons(11, nth(2, sp)))))
                    return [cons(4, cons(head(tail(r2)), reord)), sym("bool"), cons(80, tail(sk2))]
            else:
                return [tail(r), sym("i64ne0"), cons(82, cons(0, cons(66, tail(sk))))]
        else:
            return None

# Match `i32.eqz; i32.eqz` when top-of-stack is already boolean (`0`/`1`), preserving `(dbg src)` markers.
# local
def xa_be_wasm_peep_eqz_bool(rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r = head(sk)
    if (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), 69)):
        return [tail(r), sym("bool"), tail(sk)]
    else:
        return None

# Match `i32.eqz; i32.eqz` followed (across `(dbg src)`) by `br_if` or `if`.
# local
def xa_be_wasm_peep_eqz2(rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r = head(sk)
    if (not (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), 69))):
        return None
    else:
        sk2 = xa_obj_wasm_pp_skip_dbg(tail(r), tail(sk))
        r2 = head(sk2)
        if (pairp(r2) and (not pairp(head(r2))) and (al_num_eq(head(r2), 13) or al_num_eq(head(r2), 4))):
            return [r2, None, tail(sk2)]
        else:
            return None

# Split body after `if <bt>` into `(list A-fwd B-fwd after-end)` if a depth-0 `else` exists, else `nil`.
# local
def xa_be_wasm_peep_split_if(xs, d, has_else, a_rev, cur):
    if (xs is None):
        return None
    elif pairp(head(xs)):
        return xa_be_wasm_peep_split_if(tail(xs), d, has_else, a_rev, cons(head(xs), cur))
    else:
        op = head(xs)
        if (al_num_eq(d, 0) and al_num_eq(op, 5)):
            if al_truthy(has_else):
                return None
            else:
                return xa_be_wasm_peep_split_if(tail(xs), 0, True, cur, None)
        elif (al_num_eq(d, 0) and al_num_eq(op, 11)):
            if al_truthy(has_else):
                return [reverse(a_rev), reverse(cur), tail(xs)]
            else:
                return None
        else:
            cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, cur))
            d2 = (al_wrap((d + 1)) if (al_num_eq(op, 2) or al_num_eq(op, 3) or al_num_eq(op, 4) or al_num_eq(op, 6)) else (al_wrap((d - 1)) if (al_num_eq(op, 11) or al_num_eq(op, 24)) else d))
            return xa_be_wasm_peep_split_if(head(cp), d2, has_else, a_rev, tail(cp))

# Match `i32.eqz; if <bt> A else B end` -> `if <bt> B else A end`, splicing `if <bt>` back into `xs` for `cstk` parity.
# local
def xa_be_wasm_peep_eqz_if(rest, acc):
    sk = xa_obj_wasm_pp_skip_dbg(rest, acc)
    r = head(sk)
    if (not (pairp(r) and
        (not pairp(head(r))) and
        al_num_eq(head(r), 4) and
        pairp(tail(r)) and
        (not pairp(head(tail(r)))))):
        return None
    else:
        sp = xa_be_wasm_peep_split_if(tail(tail(r)), 0, None, None, None)
        if (sp is None):
            return None
        else:
            reord = xa_append_fast(nth(1, sp), cons(5, xa_append_fast(nth(0, sp), cons(11, nth(2, sp)))))
            return [cons(4, cons(head(tail(r)), reord)), None, tail(sk)]

# True when `prev-op` proves top-of-stack is already a `0`/`1` boolean.
# local
def xa_be_wasm_peep_bool_p(prev_op):
    return (
        al_eq(prev_op, sym("bool")) or
        (
            al_eq(prev_op, sym("eqz")) or
            (al_eq(prev_op, sym("i64ne0")) or (pairp(prev_op) and al_eq(head(prev_op), sym("inv"))))
        )
    )

# Classify normal emitted opcode `op` for downstream peepholes without ever inspecting raw immediate bytes.
# local
def xa_be_wasm_peep_next_prev(op):
    if al_num_eq(op, 69):
        return sym("eqz")
    elif (xa_obj_wasm_pp_inv_cmp(op) >= 0):
        return cons(sym("inv"), op)
    elif ((op >= 69) and (op <= 102)):
        return sym("bool")
    elif al_truthy(xa_obj_wasm_pp_noreturn_p(op)):
        return sym("noret")
    else:
        return None

# Pass 2 of bytecode peephole: fold zero/tag comparisons, extends, `if; br; end`, `br_if 0; br L; end`, `unreachable`, `nop`, and pure-push+`drop`.
# local
def xa_be_wasm_peep_bytes(xs, prev_op, cstk, acc):
    if (xs is None):
        return reverse(acc)
    elif pairp(head(xs)):
        return xa_be_wasm_peep_bytes(tail(xs), (prev_op if al_eq(head(head(xs)), sym("dbg")) else None), cstk, cons(head(xs), acc))
    elif al_num_eq(head(xs), 1):
        return xa_be_wasm_peep_bytes(tail(xs), prev_op, cstk, acc)
    elif (al_num_eq(head(xs), 0) and al_eq(prev_op, sym("noret"))):
        return xa_be_wasm_peep_bytes(tail(xs), sym("noret"), cstk, acc)
    else:
        op = head(xs)
        rest = tail(xs)
        m = (xa_be_wasm_peep_i32z(tail(rest), acc) if (al_num_eq(op, 65) and pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 0)) else (xa_be_wasm_peep_and_id(113, (prev_op if al_num_eq(head(rest), 1) else None), tail(rest), acc) if (al_num_eq(op, 65) and
            pairp(rest) and
            (not pairp(head(rest))) and
            ((al_num_eq(head(rest), 1) and al_truthy(xa_be_wasm_peep_bool_p(prev_op))) or
                al_num_eq(head(rest), 127))) else ((
            lambda m0:
                (m0 if (not (m0 is None)) else xa_be_wasm_peep_i64_const(rest, acc))
        )(xa_be_wasm_peep_i64z(tail(rest), acc)) if (al_num_eq(op, 66) and pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 0)) else ((
            lambda m0:
                (m0 if (not (m0 is None)) else xa_be_wasm_peep_i64_const(rest, acc))
        )(xa_be_wasm_peep_and_id(131, None, tail(rest), acc)) if (al_num_eq(op, 66) and pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 127)) else ((
            lambda m0:
                ([head(m0), None, tail(m0)] if (not (m0 is None)) else xa_be_wasm_peep_i64_const(rest, acc))
        )(xa_be_wasm_peep_i64and_ne0(rest, acc)) if al_num_eq(op, 66) else (xa_be_wasm_peep_wrap_ext(rest, acc) if al_num_eq(op, 167) else ((
            lambda m0:
                (
                    [head(m0), head(tail(m0)), tail(tail(m0))]
                    if (not (m0 is None))
                    else (
                        lambda m1:
                            (m1 if (not (m1 is None)) else xa_be_wasm_peep_narrow_unscale(rest, cons(op, acc)))
                    )(xa_be_wasm_peep_ext_dup(op, rest, acc))
                )
        )(xa_be_wasm_peep_ext_z(rest, acc)) if (al_num_eq(op, 172) or al_num_eq(op, 173)) else (xa_be_wasm_peep_narrow_load(op, rest, acc) if ((op >= 48) and (op <= 53)) else (xa_be_wasm_peep_ext_dup(op, rest, acc) if ((op >= 194) and (op <= 196)) else (xa_be_wasm_peep_feq_eqz(op, rest, acc) if (al_num_eq(op, 91) or al_num_eq(op, 92) or al_num_eq(op, 97) or al_num_eq(op, 98)) else (xa_be_wasm_peep_if_br(rest, prev_op, acc) if al_num_eq(op, 4) else ((
            lambda m0:
                (None if (m0 is None) else [head(m0), None, tail(m0)])
        )(xa_be_wasm_peep_brif0_br(rest, cstk, prev_op, acc)) if al_num_eq(op, 13) else ((
            lambda m0:
                (
                    m0
                    if (not (m0 is None))
                    else (
                        lambda m1:
                            (m1 if (not (m1 is None)) else xa_be_wasm_peep_eqz_if(rest, acc))
                    )(xa_be_wasm_peep_eqz2(rest, acc))
                )
        )((xa_be_wasm_peep_eqz_bool(rest, acc) if al_truthy(xa_be_wasm_peep_bool_p(prev_op)) else None)) if al_num_eq(op, 69) else None)))))))))))))
        if (not (m is None)):
            return xa_be_wasm_peep_bytes(nth(0, m), nth(1, m), cstk, nth(2, m))
        elif al_truthy(xa_be_wasm_peep_pure_push_p(op)):
            after = head(xa_obj_wasm_pp_copy_imm(op, rest, None))
            sk = xa_obj_wasm_pp_skip_dbg(after, acc)
            r = head(sk)
            pd = (
                cons(tail(r), tail(sk))
                if (pairp(r) and (not pairp(head(r))) and al_num_eq(head(r), 26))
                else xa_be_wasm_peep_push_drop(after, acc)
            )
            if (not (pd is None)):
                return xa_be_wasm_peep_bytes(head(pd), None, cstk, tail(pd))
            else:
                cp = xa_obj_wasm_pp_copy_imm(op, rest, cons(op, acc))
                return xa_be_wasm_peep_bytes(head(cp), None, cstk, tail(cp))
        else:
            cp = xa_obj_wasm_pp_copy_imm(op, rest, cons(op, acc))
            cstk2 = (cons((0 if (pairp(rest) and (not pairp(head(rest))) and al_num_eq(head(rest), 64)) else 2), cstk) if al_num_eq(op, 2) else (cons(1, cstk) if al_num_eq(op, 3) else (cons(2, cstk) if (al_num_eq(op, 4) or al_num_eq(op, 6)) else ((tail(cstk) if pairp(cstk) else None) if (al_num_eq(op, 11) or al_num_eq(op, 24)) else cstk))))
            return xa_be_wasm_peep_bytes(head(cp), xa_be_wasm_peep_next_prev(op), cstk2, tail(cp))

# Run sound post-lowering bytecode peepholes, common-suffix hoisting, and dead-void-block stripping on a resolved Wasm body.
def xa_be_wasm_peep_opt(body, np):
    b0 = xa_be_wasm_peep_copy_fwd(body, np)
    cnt = xa_be_wasm_peep_count(b0, {}, {}, {})
    b1 = xa_be_wasm_hoist_blk_suf(xa_be_wasm_peep_dead_rw(b0, np, nth(0, cnt), nth(1, cnt), nth(2, cnt), None))
    b2 = xa_be_wasm_peep_bytes(b1, None, None, None)
    return xa_be_wasm_peep_dead_blocks(b2)

# Map local index `idx + k` -> valtype from declared local type list `locals`.
# local
def xa_be_wasm_clr_lvt_map(locals, idx, m):
    if (locals is None):
        return m
    else:
        return xa_be_wasm_clr_lvt_map(tail(locals), al_wrap((idx + 1)), map_put(m, idx, head(locals)))

# Intersect keys `ks` of definite-assignment map `m1` against `m2` into `acc`.
# local
def xa_be_wasm_clr_inter_loop(ks, m1, m2, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        return xa_be_wasm_clr_inter_loop(tail(ks), m1, m2, (acc if (m2.get(k) is None) else map_put(acc, k, True)))

# Lattice meet of two definite-assignment sets (`'top` = unreachable/identity, else map `v -> t`).
# local
def xa_be_wasm_clr_inter(m1, m2):
    if al_eq(m1, sym("top")):
        return m2
    elif al_eq(m2, sym("top")):
        return m1
    elif al_eq(m1, m2):
        return m1
    elif (al_num_eq(al_len(m1), 0) or al_num_eq(al_len(m2), 0)):
        return {}
    elif (al_len(m1) <= al_len(m2)):
        return xa_be_wasm_clr_inter_loop(map_keys(m1), m1, m2, {})
    else:
        return xa_be_wasm_clr_inter_loop(map_keys(m2), m2, m1, {})

# Record a reachable branch targeting depth `d` on control stack `stk`, intersecting `cdef` into non-loop `exit-def`.
# local
def xa_be_wasm_clr_br_loop(stk, d, cdef, prev):
    if ((stk is None) or (tail(stk) is None)):
        return xa_rev_prepend(prev, stk)
    elif al_num_eq(d, 0):
        fr = head(stk)
        if al_num_eq(nth(0, fr), 1):
            return xa_rev_prepend(prev, stk)
        else:
            fr2 = [
                nth(0, fr),
                nth(1, fr),
                nth(2, fr),
                nth(3, fr),
                nth(4, fr),
                xa_be_wasm_clr_inter(nth(5, fr), cdef),
                nth(6, fr)
            ]
            return xa_rev_prepend(prev, cons(fr2, tail(stk)))
    else:
        return xa_be_wasm_clr_br_loop(tail(stk), al_wrap((d - 1)), cdef, cons(head(stk), prev))

# Record a branch targeting depth `d` if current point is reachable (`not cdead`).
# local
def xa_be_wasm_clr_br(stk, d, cdef, cdead):
    if al_truthy(cdead):
        return stk
    else:
        return xa_be_wasm_clr_br_loop(stk, d, cdef, None)

# Record all `rem` ULEB target depths of `br_table` from `xs` into `stk`.
# local
def xa_be_wasm_clr_br_table(xs, rem, stk, cdef, cdead):
    if (rem <= 0):
        return stk
    else:
        r = xa_obj_wasm_pp_uleb(xs, 0, 1)
        return xa_be_wasm_clr_br_table(tail(r), al_wrap((rem - 1)), xa_be_wasm_clr_br(stk, head(r), cdef, cdead), cdef, cdead)

# Record one `(loc op v)` access at `pos` under definite-assignment state `(cdef, cdead)`, returning `(cdef2 . linfo2)`.
# local
def xa_be_wasm_clr_touch(v, op, pos, cdef, cdead, linfo):
    is_r = al_bool(al_num_eq(op, 32))
    is_w = (al_bool(al_num_eq(op, 33)) or al_bool(al_num_eq(op, 34)))
    bad_r = (
        (al_bool((not al_truthy(cdead))) and al_bool((cdef.get(v) is None)))
        if al_truthy(is_r)
        else None
    )
    prev = linfo.get(v)
    li2 = (
        map_put(linfo, v, [pos, pos, bad_r])
        if (prev is None)
        else map_put(linfo, v, [nth(0, prev), pos, al_or(nth(2, prev), lambda: bad_r)])
    )
    cd2 = (map_put(cdef, v, True) if (al_truthy(is_w) and (not al_truthy(cdead))) else cdef)
    return cons(cd2, li2)

# Handle `else` (5), `catch` (7), or `catch_all` (25): save prior arm fallthrough into `alt-def` and restore entry state.
# local
def xa_be_wasm_clr_alt(stk, cdef, cdead):
    if (tail(stk) is None):
        return [stk, cdef, cdead]
    else:
        top = head(stk)
        fdef = (sym("top") if al_truthy(cdead) else cdef)
        top2 = [
            nth(0, top),
            nth(1, top),
            nth(2, top),
            nth(3, top),
            xa_be_wasm_clr_inter(nth(4, top), fdef),
            nth(5, top),
            True
        ]
        return [cons(top2, tail(stk)), nth(2, top), nth(3, top)]

# Handle `end` (11) or `delegate` (24): merge all paths exiting the closing structured frame and record loop spans.
# local
def xa_be_wasm_clr_end(stk, pos, cdef, cdead, loops):
    if (tail(stk) is None):
        return [stk, cdef, cdead, loops]
    else:
        top = head(stk)
        kind = nth(0, top)
        fdef = (sym("top") if al_truthy(cdead) else cdef)
        loops2 = (cons(cons(nth(1, top), pos), loops) if al_num_eq(kind, 1) else loops)
        merged = ((
            lambda td, ed:
                xa_be_wasm_clr_inter(xa_be_wasm_clr_inter(td, ed), nth(5, top))
        )((nth(4, top) if al_truthy(nth(6, top)) else fdef), (fdef if al_truthy(nth(6, top)) else (sym("top") if al_truthy(nth(3, top)) else nth(2, top)))) if al_num_eq(kind, 2) else (xa_be_wasm_clr_inter(xa_be_wasm_clr_inter(nth(4, top), fdef), nth(5, top)) if al_num_eq(kind, 3) else (fdef if al_num_eq(kind, 1) else xa_be_wasm_clr_inter(fdef, nth(5, top)))))
        ndead = al_eq(merged, sym("top"))
        ndef = ({} if al_truthy(ndead) else merged)
        return [tail(stk), ndef, ndead, loops2]

# Scan forward post-`pp-body-rw` stream for exact structured-CFG definite-assignment liveness and loop spans.
# local
def xa_be_wasm_clr_scan(xs, np, pos, stk, cdef, cdead, loops, linfo):
    if (xs is None):
        return cons(loops, linfo)
    else:
        x = head(xs)
        if pairp(x):
            if al_eq(head(x), sym("dbg")):
                return xa_be_wasm_clr_scan(tail(xs), np, pos, stk, cdef, cdead, loops, linfo)
            elif al_eq(head(x), sym("loc")):
                v = nth(2, x)
                if (v >= np):
                    tr = xa_be_wasm_clr_touch(v, nth(1, x), pos, cdef, cdead, linfo)
                    return xa_be_wasm_clr_scan(tail(xs), np, al_wrap((pos + 1)), stk, head(tr), cdead, loops, tail(tr))
                else:
                    return xa_be_wasm_clr_scan(tail(xs), np, al_wrap((pos + 1)), stk, cdef, cdead, loops, linfo)
            else:
                return xa_be_wasm_clr_scan(tail(xs), np, al_wrap((pos + 1)), stk, cdef, cdead, loops, linfo)
        else:
            rest = head(xa_obj_wasm_pp_copy_imm(x, tail(xs), None))
            if (al_num_eq(x, 2) or al_num_eq(x, 3) or al_num_eq(x, 4) or al_num_eq(x, 6)):
                kind = (1 if al_num_eq(x, 3) else (2 if al_num_eq(x, 4) else (3 if al_num_eq(x, 6) else 0)))
                sp = (pos if al_num_eq(x, 3) else -1)
                return xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), cons([kind, sp, cdef, cdead, sym("top"), sym("top"), None], stk), cdef, cdead, loops, linfo)
            elif (al_num_eq(x, 5) or al_num_eq(x, 7) or al_num_eq(x, 25)):
                ar = xa_be_wasm_clr_alt(stk, cdef, cdead)
                return xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), nth(0, ar), nth(1, ar), nth(2, ar), loops, linfo)
            elif (al_num_eq(x, 11) or al_num_eq(x, 24)):
                er = xa_be_wasm_clr_end(stk, pos, cdef, cdead, loops)
                return xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), nth(0, er), nth(1, er), nth(2, er), nth(3, er), linfo)
            elif al_num_eq(x, 12):
                d = head(xa_obj_wasm_pp_uleb(tail(xs), 0, 1))
                return xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), xa_be_wasm_clr_br(stk, d, cdef, cdead), {}, True, loops, linfo)
            elif al_num_eq(x, 13):
                d = head(xa_obj_wasm_pp_uleb(tail(xs), 0, 1))
                return xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), xa_be_wasm_clr_br(stk, d, cdef, cdead), cdef, cdead, loops, linfo)
            elif al_num_eq(x, 14):
                rn = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
                stk2 = xa_be_wasm_clr_br_table(tail(rn), al_wrap((head(rn) + 1)), stk, cdef, cdead)
                return xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), stk2, {}, True, loops, linfo)
            elif (al_num_eq(x, 0) or al_num_eq(x, 8) or al_num_eq(x, 9) or al_num_eq(x, 15)):
                return xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), stk, {}, True, loops, linfo)
            else:
                return xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), stk, cdef, cdead, loops, linfo)

# Extend interval end `e` past every loop `(ls . le)` that the live range enters from before `ls`.
# local
def xa_be_wasm_clr_ext_loops(loops, s, e):
    if (loops is None):
        return e
    else:
        lp = head(loops)
        ls = head(lp)
        le = tail(lp)
        e2 = (le if ((s < ls) and (e >= ls) and (le > e)) else e)
        return xa_be_wasm_clr_ext_loops(tail(loops), s, e2)

# Group exact definite-assignment `(sort-key . (s v e))` live intervals by valtype.
# local
def xa_be_wasm_clr_group_ivs(ks, linfo, loops, lvt, by_vt):
    if (ks is None):
        return by_vt
    else:
        v = head(ks)
        info = linfo.get(v)
        vt = lvt.get(v)
        if (vt is None):
            return xa_be_wasm_clr_group_ivs(tail(ks), linfo, loops, lvt, by_vt)
        else:
            s = (-1 if al_truthy(nth(2, info)) else nth(0, info))
            e = xa_be_wasm_clr_ext_loops(loops, s, nth(1, info))
            key = al_wrap((al_wrap((al_wrap((s + 1)) * 1048576)) + v))
            cur = by_vt.get(vt)
            return xa_be_wasm_clr_group_ivs(tail(ks), linfo, loops, lvt, map_put(by_vt, vt, cons(cons(key, [s, v, e]), cur)))

# Find first color bucket with `end < s` to reuse, or open a new bucket for `v`. Returns `(color . new-buckets)`.
# local
def xa_be_wasm_clr_alloc_one(s, v, e, buckets, prev):
    if (buckets is None):
        return cons(v, xa_rev_prepend(prev, [cons(e, v)]))
    else:
        b = head(buckets)
        if (head(b) < s):
            return cons(tail(b), xa_rev_prepend(prev, cons(cons(e, tail(b)), tail(buckets))))
        else:
            return xa_be_wasm_clr_alloc_one(s, v, e, tail(buckets), cons(b, prev))

# Greedy linear-scan local coloring for one valtype's start-sorted interval list.
# local
def xa_be_wasm_clr_assign_vt(ivs, buckets, cmap, changed):
    if (ivs is None):
        return cons(cmap, changed)
    else:
        iv = tail(head(ivs))
        s = nth(0, iv)
        v = nth(1, iv)
        e = nth(2, iv)
        al = xa_be_wasm_clr_alloc_one(s, v, e, buckets, None)
        c = head(al)
        return xa_be_wasm_clr_assign_vt(tail(ivs), tail(al), map_put(cmap, v, c), (changed if al_truthy(changed) else al_bool((not al_num_eq(c, v)))))

# Run linear-scan local coloring across all Wasm valtypes.
# local
def xa_be_wasm_clr_assign_all(vts, by_vt, cmap, changed):
    if (vts is None):
        return cons(cmap, changed)
    else:
        ivs = by_vt.get(head(vts))
        if ((ivs is None) or (tail(ivs) is None)):
            return xa_be_wasm_clr_assign_all(tail(vts), by_vt, cmap, changed)
        else:
            r = xa_be_wasm_clr_assign_vt(xa_air_ra_sort_car(ivs), None, cmap, changed)
            return xa_be_wasm_clr_assign_all(tail(vts), by_vt, head(r), tail(r))

# Rewrite `(loc op v)` placeholders in `rev` through color map `cmap`, keeping parameter indices unchanged.
# local
def xa_be_wasm_clr_rewrite(rev, np, cmap, acc):
    if (rev is None):
        return reverse(acc)
    else:
        x = head(rev)
        if (pairp(x) and al_eq(head(x), sym("loc")) and (nth(2, x) >= np)):
            c = cmap.get(nth(2, x))
            return xa_be_wasm_clr_rewrite(tail(rev), np, cmap, cons((x if (c is None) else [sym("loc"), nth(1, x), c]), acc))
        else:
            return xa_be_wasm_clr_rewrite(tail(rev), np, cmap, cons(x, acc))

# Color non-interfering same-type Wasm locals with copy-affinity coalescing and dead-param reuse: `(crev . cmap)`.
# local
def xa_be_wasm_color_locals_map(body_rev, np, pvts, locals):
    if ((locals is None) or ((tail(locals) is None) and (pvts is None))):
        return cons(body_rev, None)
    else:
        lvt = xa_be_wasm_clr_lvt_map(locals, np, {})
        sc = xa_be_wasm_clr_scan(reverse(body_rev), np, 0, [[0, -1, {}, None, sym("top"), sym("top"), None]], {}, None, None, {})
        linfo = tail(sc)
        if (al_num_eq(al_len(linfo), 0) or ((al_len(linfo) <= 1) and (pvts is None))):
            return cons(body_rev, None)
        else:
            pa = xa_be_wasm_clr_scan_aff(reverse(body_rev), np, 0, -1, {}, {})
            by_vt = xa_be_wasm_clr_group_ivs(map_keys(linfo), linfo, head(sc), lvt, {})
            asgn = xa_be_wasm_clr_assign_aff(
                [127, 126, 125, 124, 123],
                by_vt,
                pvts,
                head(pa),
                tail(pa),
                head(sc),
                np,
                {},
                None
            )
            if (not al_truthy(tail(asgn))):
                return cons(body_rev, None)
            else:
                return cons(xa_be_wasm_clr_rewrite(body_rev, np, head(asgn), None), head(asgn))

# Color non-interfering same-type Wasm locals in post-`pp-body-rw` reversed body `body-rev`.
def xa_be_wasm_color_locals(body_rev, np, locals):
    return head(xa_be_wasm_color_locals_map(body_rev, np, None, locals))

# Compose coloring map `cmap` (`old -> colored`) into relocal map `lmap` (`colored -> final`) for `-g` local lookup.
# local
def xa_be_wasm_clr_compose_lmap(ks, cmap, lmap, np):
    if (ks is None):
        return lmap
    else:
        k = head(ks)
        c = cmap.get(k)
        f = (None if (c is None) else (c if (c < np) else lmap.get(c)))
        return xa_be_wasm_clr_compose_lmap(tail(ks), cmap, (lmap if (f is None) else map_put(lmap, k, f)), np)

# Finish one live function record through resolve, peepholes, stub-folding, `pp-body-rw`, coloring, and relocal.
# local
def xa_be_wasm_finish_one(r, tidx, amap, thunks, trap_fn, stub_m):
    np = xa_obj_wasm_len(nth(1, r))
    res0 = xa_be_wasm_peep_opt(xa_be_wasm_resolve_body(nth(4, r), amap, thunks, None), np)
    fnm = nth(0, r)
    res1 = (
        res0
        if (stringp(fnm) and al_truthy(string_eq_at(fnm, 0, "__wasm_")))
        else xa_be_wasm_peep_stub_loads(
            res0,
            stub_m,
            al_bool((not (stringp(fnm) and al_truthy(string_eq_at(fnm, 0, "rt_")))))
        )
    )
    rw = xa_obj_wasm_pp_body_rw(res1, np, nth(3, r), nth(2, r), trap_fn)
    cp = xa_be_wasm_color_locals_map(head(rw), np, nth(1, r), nth(3, r))
    crev = xa_be_wasm_pcp_ext(xa_be_wasm_post_color_peep(head(cp)), np, stub_m)
    cmap = tail(cp)
    lr = xa_be_wasm_relocal_freq(crev, np, nth(3, r))
    nspec = (nth(5, r) if pairp(tail(tail(tail(tail(tail(r)))))) else None)
    crev2 = (crev if (nspec is None) else xa_be_wasm_patch_nat(crev, np, xa_obj_wasm_len(head(lr)), nspec))
    lmap = (xa_be_wasm_clr_compose_lmap(map_keys(cmap), cmap, tail(lr), np) if mapp(cmap) else tail(lr))
    return [tidx, head(lr), crev2, tail(rw), lmap]

# Pre-intern function types sequentially and tag live records as `(weight . (pos tidx rec))` for LPT finishing.
# local
def xa_be_wasm_finish_prep(recs, idx, thunk_base, live_seen, mc, pos, witems, live_cnt, names):
    if (recs is None):
        return [mc, reverse(names), reverse(witems), live_cnt, pos]
    else:
        r = head(recs)
        if ((idx < thunk_base) and (live_seen.get(idx) is None)):
            return xa_be_wasm_finish_prep(tail(recs), al_wrap((idx + 1)), thunk_base, live_seen, mc, al_wrap((pos + 1)), witems, live_cnt, cons(nth(0, r), names))
        else:
            tr = xa_be_wasm_type_idx(nth(1, r), nth(2, r), mc)
            w = al_wrap((1 + xa_list_len(nth(4, r))))
            return xa_be_wasm_finish_prep(tail(recs), al_wrap((idx + 1)), thunk_base, live_seen, tail(tr), al_wrap((pos + 1)), cons(cons(w, [pos, head(tr), r]), witems), al_wrap((live_cnt + 1)), cons(nth(0, r), names))

# Worker inner loop finishing one LPT bucket of `(pos tidx rec)` items.
# local
def xa_be_wasm_finish_loop(items, amap, thunks, trap_fn, stub_m, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        return xa_be_wasm_finish_loop(tail(items), amap, thunks, trap_fn, stub_m, cons(
            cons(nth(0, it), xa_be_wasm_finish_one(nth(2, it), nth(1, it), amap, thunks, trap_fn, stub_m)),
            acc
        ))

# `pmap-vec` worker finishing one LPT chunk of live Wasm functions.
def xa_be_wasm_finish_chunk(task):
    sh = tail(task)
    return xa_be_wasm_finish_loop(head(task), nth(0, sh), nth(1, sh), nth(2, sh), nth(3, sh), None)

# Reassemble finished live records and empty stubs for dead records in exact `0..total-1` order.
# local
def xa_be_wasm_finish_assemble(pos, total, live_pairs, acc):
    if (pos >= total):
        return reverse(acc)
    elif (pairp(live_pairs) and al_num_eq(head(head(live_pairs)), pos)):
        return xa_be_wasm_finish_assemble(al_wrap((pos + 1)), total, tail(live_pairs), cons(tail(head(live_pairs)), acc))
    else:
        return xa_be_wasm_finish_assemble(al_wrap((pos + 1)), total, live_pairs, cons([0, None, None, None, None], acc))

# Finish live Wasm records in parallel LPT waves (or sequentially when small / `ALIEN_PAR_WORKERS=1`).
def xa_be_wasm_finish_funcs_live_par(recs, idx, thunk_base, live_seen, amap, mc):
    stub_m = xa_be_wasm_stub_peep_map(mc)
    seen2 = xa_be_wasm_stub_peep_live(stub_m, live_seen)
    prep = xa_be_wasm_finish_prep(recs, idx, thunk_base, seen2, mc, 0, None, 0, None)
    mc2 = nth(0, prep)
    names = nth(1, prep)
    witems = nth(2, prep)
    live_cnt = nth(3, prep)
    total = nth(4, prep)
    thunks = mc2.get("thunks")
    trap_fn = xa_be_wasm_fidx("rt_wasm_oob_trap", mc2)
    nw = xa_be_wasm_choose_workers(live_cnt, mc2)
    live_pairs = (
        xa_be_wasm_finish_loop(xa_be_wasm_strip_weights(witems, None), amap, thunks, trap_fn, stub_m, None)
        if ((live_cnt < 16) or (nw <= 1))
        else (
            lambda buckets:
                (
                    lambda tasks:
                        (
                            lambda res_vec:
                                xa_air_opt_par_merge_runs_idx(xa_be_wasm_par_collect_runs(res_vec, 0, al_len(res_vec), None))
                        )(pmap_vec(xa_be_wasm_finish_chunk, tasks))
                )(xa_air_opt_par_mk_tasks(buckets, [amap, thunks, trap_fn, stub_m], None))
        )(xa_air_opt_par_lpt_buckets(witems, nw))
    )
    return [xa_be_wasm_finish_assemble(0, total, live_pairs, None), mc2, names]

# Strip `(weight . item)` wrappers from `witems` while preserving sequential order.
# local
def xa_be_wasm_strip_weights(witems, acc):
    if (witems is None):
        return reverse(acc)
    else:
        return xa_be_wasm_strip_weights(tail(witems), cons(tail(head(witems)), acc))

