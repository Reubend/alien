// [Alien pure view (rust) | 214 fns, 0 structs | 5 effectful]
// effects: sys-exec=2
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Append unique elements of `xs` onto `acc` (preserving order of first appearance).
// local
fn xa_be_wasm_scfg_uniq(xs: Val, seen: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (!seen.get(head(xs)).is_none()) {
        xa_be_wasm_scfg_uniq(tail(xs), seen, acc)
    } else {
        xa_be_wasm_scfg_uniq(tail(xs), map_put(seen, head(xs), true), cons(head(xs), acc))
    }
}

/// Build unique block-index successor map `bi -> (list succ-idx ...)` for blocks `i..nb-1`.
// local
fn xa_be_wasm_scfg_succs(blks: Val, i: Val, nb: Val, bidx: Val, m: Val) -> Val {
    if (i >= nb) {
        m
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
        let s0 = if tm.is_none() {
            None
        } else {
            xa_be_wasm_names_to_idx(xa_be_wasm_term_succs(tm), bidx, None)
        };
        xa_be_wasm_scfg_succs(blks, al_wrap((i + 1)), nb, bidx, map_put(m, i, xa_be_wasm_scfg_uniq(s0, HashMap::new(), None)))
    }
}

/// Push unvisited children of `u` onto DFS stack and record active-stack back-edges `(u . v)`.
// local
fn xa_be_wasm_scfg_dfs_kids(u: Val, kids: Val, vis: Val, on_stk: Val, push_rev: Val, back: Val) -> Val {
    if kids.is_none() {
        cons(push_rev, back)
    } else {
        let v = head(kids);
        if (!on_stk.get(v).is_none()) {
            xa_be_wasm_scfg_dfs_kids(u, tail(kids), vis, on_stk, push_rev, cons(cons(u, v), back))
        } else if vis.get(v).is_none() {
            xa_be_wasm_scfg_dfs_kids(u, tail(kids), vis, on_stk, cons(cons(sym("enter"), v), push_rev), back)
        } else {
            xa_be_wasm_scfg_dfs_kids(u, tail(kids), vis, on_stk, push_rev, back)
        }
    }
}

/// Prepend reversed list `xs` onto `ys` (preserving original order of `xs` at front of `ys`).
// local
fn xa_be_wasm_scfg_push_rev(xs: Val, ys: Val) -> Val {
    if xs.is_none() {
        ys
    } else {
        xa_be_wasm_scfg_push_rev(tail(xs), cons(head(xs), ys))
    }
}

/// Iterative DFS from block 0 producing `(list rpo vis back-edges)`.
// local
fn xa_be_wasm_scfg_dfs(stk: Val, succs: Val, vis: Val, on_stk: Val, rpo: Val, back: Val) -> Val {
    if stk.is_none() {
        vec![rpo, vis, back]
    } else {
        let top = head(stk);
        let rem = tail(stk);
        let tag = head(top);
        let u = tail(top);
        if al_eq(tag, sym("exit")) {
            xa_be_wasm_scfg_dfs(rem, succs, vis, map_put(on_stk, u, None), cons(u, rpo), back)
        } else if (!vis.get(u).is_none()) {
            xa_be_wasm_scfg_dfs(rem, succs, vis, on_stk, rpo, back)
        } else {
            let vis1 = map_put(vis, u, true);
            let on1 = map_put(on_stk, u, true);
            let kr = xa_be_wasm_scfg_dfs_kids(u, succs.get(u), vis1, on1, None, back);
            let stk1 = xa_be_wasm_scfg_push_rev(reverse(head(kr)), cons(cons(sym("exit"), u), rem));
            xa_be_wasm_scfg_dfs(stk1, succs, vis1, on1, rpo, tail(kr))
        }
    }
}

/// Map each reachable block index in `rpo` to its RPO number `0..nr-1`, returning the `orig-bi -> rpo-idx` map.
// local
fn xa_be_wasm_scfg_rpo_pos(rpo: Val, i: Val, m: Val) -> Val {
    if rpo.is_none() {
        m
    } else {
        xa_be_wasm_scfg_rpo_pos(tail(rpo), al_wrap((i + 1)), map_put(m, head(rpo), i))
    }
}

/// Remap a single successor list from original block indices to RPO indices.
// local
fn xa_be_wasm_scfg_map_idxs(xs: Val, rpos: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ri = rpos.get(head(xs));
        xa_be_wasm_scfg_map_idxs(tail(xs), rpos, (if ri.is_none() { acc } else { cons(ri, acc) }))
    }
}

/// Record RPO predecessor `u` onto every RPO successor in `vs` inside `rpreds`.
// local
fn xa_be_wasm_scfg_add_preds(u: Val, vs: Val, rpreds: Val) -> Val {
    if vs.is_none() {
        rpreds
    } else {
        let v = head(vs);
        let cur = rpreds.get(v);
        xa_be_wasm_scfg_add_preds(u, tail(vs), map_put(rpreds, v, cons(u, (if cur.is_none() { None } else { cur }))))
    }
}

/// Populate RPO-indexed `rsuccs` and `rpreds` across `rpo` list from index `ri`.
// local
fn xa_be_wasm_scfg_rgraph(rpo: Val, ri: Val, rpos: Val, succs: Val, rsuccs: Val, rpreds: Val) -> Val {
    if rpo.is_none() {
        cons(rsuccs, rpreds)
    } else {
        let vs = xa_be_wasm_scfg_map_idxs(succs.get(head(rpo)), rpos, None);
        xa_be_wasm_scfg_rgraph(tail(rpo), al_wrap((ri + 1)), rpos, succs, map_put(rsuccs, ri, vs), xa_be_wasm_scfg_add_preds(ri, vs, rpreds))
    }
}

/// Intersect two dominator tree paths in RPO indices (`a`, `b`) until they meet.
// local
fn xa_be_wasm_scfg_dom_inter(a: Val, b: Val, idom: Val) -> Val {
    if (a == b) {
        a
    } else if (a > b) {
        xa_be_wasm_scfg_dom_inter(idom.get(a), b, idom)
    } else {
        xa_be_wasm_scfg_dom_inter(a, idom.get(b), idom)
    }
}

/// Compute candidate immediate dominator of RPO node `i` from its processed predecessors `ps`.
// local
fn xa_be_wasm_scfg_idom_node(ps: Val, idom: Val, cur: Val) -> Val {
    if ps.is_none() {
        cur
    } else {
        let p = head(ps);
        if idom.get(p).is_none() {
            xa_be_wasm_scfg_idom_node(tail(ps), idom, cur)
        } else if cur.is_none() {
            xa_be_wasm_scfg_idom_node(tail(ps), idom, p)
        } else {
            xa_be_wasm_scfg_idom_node(tail(ps), idom, xa_be_wasm_scfg_dom_inter(p, cur, idom))
        }
    }
}

/// One Cooper-Harvey-Kennedy sweep updating `idom` across RPO indices `1..nr-1`.
// local
fn xa_be_wasm_scfg_idom_sweep(i: Val, nr: Val, rpreds: Val, idom: Val, changed: Val) -> Val {
    if (i >= nr) {
        cons(idom, changed)
    } else {
        let ni = xa_be_wasm_scfg_idom_node(rpreds.get(i), idom, None);
        let old = idom.get(i);
        let ch = ((!ni.is_none()) && (!(ni == old)));
        xa_be_wasm_scfg_idom_sweep(al_wrap((i + 1)), nr, rpreds, (if al_truthy(&(ch)) { map_put(idom, i, ni) } else { idom }), (if al_truthy(&(changed)) { changed } else { ch }))
    }
}

/// Iterate dominator sweeps until fixed point.
// local
fn xa_be_wasm_scfg_idom_fix(nr: Val, rpreds: Val, idom: Val) -> Val {
    let r = xa_be_wasm_scfg_idom_sweep(1, nr, rpreds, idom, None);
    if al_truthy(&(tail(r))) {
        xa_be_wasm_scfg_idom_fix(nr, rpreds, head(r))
    } else {
        head(r)
    }
}

/// True when RPO node `a` dominates RPO node `b` in dominator tree `idom`.
// local
fn xa_be_wasm_scfg_dom_p(a: Val, b: Val, idom: Val) -> Val {
    if (a == b) {
        true
    } else if ((b < a) || (b == 0)) {
        None
    } else {
        xa_be_wasm_scfg_dom_p(a, idom.get(b), idom)
    }
}

/// Verify reducibility: every DFS retreating edge `(u . v)` must have `v` dominating `u`.
// local
fn xa_be_wasm_scfg_red_p(back: Val, rpos: Val, idom: Val) -> Val {
    if back.is_none() {
        true
    } else if al_truthy(&(xa_be_wasm_scfg_dom_p(rpos.get(tail(head(back))), rpos.get(head(head(back))), idom))) {
        xa_be_wasm_scfg_red_p(tail(back), rpos, idom)
    } else {
        None
    }
}

/// Partition outgoing edges of RPO node `u` into DAG edges (`dsuccs`/`indeg`) and natural back-edges (`nbacks`).
// local
fn xa_be_wasm_scfg_split_u(u: Val, vs: Val, idom: Val, dacc: Val, indeg: Val, nbacks: Val) -> Val {
    if vs.is_none() {
        vec![reverse(dacc), indeg, nbacks]
    } else {
        let v = head(vs);
        if al_truthy(&(xa_be_wasm_scfg_dom_p(v, u, idom))) {
            xa_be_wasm_scfg_split_u(u, tail(vs), idom, dacc, indeg, cons(cons(u, v), nbacks))
        } else {
            let c = indeg.get(v);
            xa_be_wasm_scfg_split_u(u, tail(vs), idom, cons(v, dacc), map_put(indeg, v, (if c.is_none() { 1 } else { al_wrap((c + 1)) })), nbacks)
        }
    }
}

/// Partition all edges across RPO nodes `i..nr-1` into `(list dsuccs indeg nbacks)`.
// local
fn xa_be_wasm_scfg_split_edges(i: Val, nr: Val, rsuccs: Val, idom: Val, dsuccs: Val, indeg: Val, nbacks: Val) -> Val {
    if (i >= nr) {
        vec![dsuccs, indeg, nbacks]
    } else {
        let r = xa_be_wasm_scfg_split_u(i, rsuccs.get(i), idom, None, indeg, nbacks);
        xa_be_wasm_scfg_split_edges(al_wrap((i + 1)), nr, rsuccs, idom, map_put(dsuccs, i, nth(0, r)), nth(1, r), nth(2, r))
    }
}

/// Backward BFS collecting all RPO nodes belonging to the natural loop of `(u -> h)` into `body`.
// local
fn xa_be_wasm_scfg_loop_bfs(wl: Val, rpreds: Val, body: Val) -> Val {
    if wl.is_none() {
        body
    } else {
        let ps = rpreds.get(head(wl));
        xa_be_wasm_scfg_loop_bfs_ps(ps, tail(wl), rpreds, body)
    }
}

/// Push unvisited predecessors `ps` onto backward BFS worklist `wl` and `body` set.
// local
fn xa_be_wasm_scfg_loop_bfs_ps(ps: Val, wl: Val, rpreds: Val, body: Val) -> Val {
    if ps.is_none() {
        xa_be_wasm_scfg_loop_bfs(wl, rpreds, body)
    } else {
        let p = head(ps);
        if body.get(p).is_none() {
            xa_be_wasm_scfg_loop_bfs_ps(tail(ps), cons(p, wl), rpreds, map_put(body, p, true))
        } else {
            xa_be_wasm_scfg_loop_bfs_ps(tail(ps), wl, rpreds, body)
        }
    }
}

/// Build natural loop body sets `loops[h]` for every natural back-edge `(u . h)` in `nbacks`.
// local
fn xa_be_wasm_scfg_build_loops(nbacks: Val, rpreds: Val, loops: Val) -> Val {
    if nbacks.is_none() {
        loops
    } else {
        let u = head(head(nbacks));
        let h = tail(head(nbacks));
        let cur = {
            let b = loops.get(h);
            if b.is_none() {
                map_put(HashMap::new(), h, true)
            } else {
                b
            }
        };
        let b1 = if cur.get(u).is_none() {
            xa_be_wasm_scfg_loop_bfs(vec![u], rpreds, map_put(cur, u, true))
        } else {
            cur
        };
        xa_be_wasm_scfg_build_loops(tail(nbacks), rpreds, map_put(loops, h, b1))
    }
}

/// Find the innermost enclosing loop header `h != x` containing `x` (or -1 if top-level).
// local
fn xa_be_wasm_scfg_parent_of(x: Val, hs: Val, loops: Val, best: Val, best_sz: Val) -> Val {
    if hs.is_none() {
        best
    } else {
        let h = head(hs);
        let b = loops.get(h);
        let sz = b.len();
        if ((!(h == x)) && (!b.get(x).is_none()) && (sz < best_sz)) {
            xa_be_wasm_scfg_parent_of(x, tail(hs), loops, h, sz)
        } else {
            xa_be_wasm_scfg_parent_of(x, tail(hs), loops, best, best_sz)
        }
    }
}

/// Map every RPO node `0..nr-1` to its innermost enclosing scope (`-1` or parent loop header).
// local
fn xa_be_wasm_scfg_parents(i: Val, nr: Val, hs: Val, loops: Val, m: Val) -> Val {
    if (i >= nr) {
        m
    } else {
        xa_be_wasm_scfg_parents(al_wrap((i + 1)), nr, hs, loops, map_put(m, i, xa_be_wasm_scfg_parent_of(i, hs, loops, -1, 1000000000)))
    }
}

/// Pick the best ready node from queue `rq`: defer cold dead-end blocks (`dsuccs == nil`), else smallest RPO index.
// local
fn xa_be_wasm_scfg_pick_best(rq: Val, cold: Val, dsuccs: Val, best: Val) -> Val {
    if rq.is_none() {
        best
    } else {
        let x = head(rq);
        let xc = ((!cold.get(x).is_none()) && dsuccs.get(x).is_none());
        let bc = if best.is_none() {
            true
        } else {
            ((!cold.get(best).is_none()) && dsuccs.get(best).is_none())
        };
        let better = if best.is_none() {
            true
        } else {
            al_or((if (!al_truthy(&(xc))) { bc } else { None }), || (al_eq(xc, bc) && (x < best)))
        };
        xa_be_wasm_scfg_pick_best(tail(rq), cold, dsuccs, (if al_truthy(&(better)) { x } else { best }))
    }
}

/// Remove element `target` from list `xs`.
// local
fn xa_be_wasm_scfg_del(xs: Val, target: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == target) {
        xa_be_wasm_scfg_push_rev(acc, tail(xs))
    } else {
        xa_be_wasm_scfg_del(tail(xs), target, cons(head(xs), acc))
    }
}

/// Decrement DAG in-degrees of `vs` and enqueue newly zero-in-degree nodes into their scope's ready queue.
// local
fn xa_be_wasm_scfg_release(vs: Val, indeg: Val, ready: Val, parents: Val) -> Val {
    if vs.is_none() {
        cons(indeg, ready)
    } else {
        let v = head(vs);
        let d = al_wrap((indeg.get(v) - 1));
        let ind1 = map_put(indeg, v, d);
        if (d == 0) {
            let sc = parents.get(v);
            let rq = ready.get(sc);
            xa_be_wasm_scfg_release(tail(vs), ind1, map_put(ready, sc, cons(v, (if rq.is_none() { None } else { rq }))), parents)
        } else {
            xa_be_wasm_scfg_release(tail(vs), ind1, ready, parents)
        }
    }
}

/// Scope-respecting Kahn topological sort emitting every natural loop contiguously: `(list ord lstart lend)`.
// local
fn xa_be_wasm_scfg_kahn(active: Val, ready: Val, indeg: Val, dsuccs: Val, loops: Val, parents: Val, cold: Val, pos: Val, emitted: Val, lstart: Val, lend: Val) -> Val {
    if active.is_none() {
        vec![reverse(emitted), lstart, lend]
    } else {
        let sc = head(active);
        let rq = ready.get(sc);
        if rq.is_none() {
            xa_be_wasm_scfg_kahn(tail(active), ready, indeg, dsuccs, loops, parents, cold, pos, emitted, lstart, (if (sc >= 0) { map_put(lend, sc, al_wrap((pos - 1))) } else { lend }))
        } else {
            let u = xa_be_wasm_scfg_pick_best(rq, cold, dsuccs, None);
            let rdy0 = map_put(ready, sc, xa_be_wasm_scfg_del(rq, u, None));
            let rel = xa_be_wasm_scfg_release(dsuccs.get(u), indeg, rdy0, parents);
            let is_hdr = (!loops.get(u).is_none());
            xa_be_wasm_scfg_kahn((if al_truthy(&(is_hdr)) { cons(u, active) } else { active }), tail(rel), head(rel), dsuccs, loops, parents, cold, al_wrap((pos + 1)), cons(u, emitted), (if al_truthy(&(is_hdr)) { map_put(lstart, u, pos) } else { lstart }), lend)
        }
    }
}

/// Map RPO indices `0..nr-1` to whether the corresponding original block carries `(attrs cold)`.
// local
fn xa_be_wasm_scfg_cold_map(rpo: Val, ri: Val, blks: Val, m: Val) -> Val {
    if rpo.is_none() {
        m
    } else {
        let b = xa_air_v_blk_at(blks, head(rpo));
        xa_be_wasm_scfg_cold_map(tail(rpo), al_wrap((ri + 1)), blks, if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold"))) {
            map_put(m, ri, true)
        } else {
            m
        })
    }
}

/// Build reordered block list from Kahn RPO order `ord` and RPO-to-orig vector `rpo-vec`.
// local
fn xa_be_wasm_scfg_reorder_blks(ord: Val, rpo_vec: Val, blks: Val, acc: Val) -> Val {
    if ord.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_be_wasm_scfg_reorder_blks(tail(ord), rpo_vec, blks, cons(xa_air_v_blk_at(blks, al_vec_ref(rpo_vec, head(ord))), acc))
    }
}

/// Translate `lstart`/`lend` from RPO header keys to new emitted positions `new-pos -> new-end`.
// local
fn xa_be_wasm_scfg_remap_loops(hs: Val, lstart: Val, lend: Val, m: Val) -> Val {
    if hs.is_none() {
        m
    } else {
        let h = head(hs);
        let s = lstart.get(h);
        let e = lend.get(h);
        xa_be_wasm_scfg_remap_loops(tail(hs), lstart, lend, (if (s.is_none() || e.is_none()) { m } else { map_put(m, s, e) }))
    }
}

/// Certify every edge `u -> v` of `blks1` is either strictly forward (`v > u`) or a back-edge inside `[v, lend[v]]`.
// local
fn xa_be_wasm_scfg_cert_vs(u: Val, vs: Val, lend: Val) -> Val {
    if vs.is_none() {
        true
    } else if (head(vs) > u) {
        xa_be_wasm_scfg_cert_vs(u, tail(vs), lend)
    } else if al_truthy(&({
        let e = lend.get(head(vs));
        ((!e.is_none()) && (u <= e))
    })) {
        xa_be_wasm_scfg_cert_vs(u, tail(vs), lend)
    } else {
        None
    }
}

/// Certify all blocks `i..nr-1` in `blks1` satisfy the structured edge invariant.
// local
fn xa_be_wasm_scfg_cert_edges(i: Val, nr: Val, succs1: Val, lend: Val) -> Val {
    if (i >= nr) {
        true
    } else if al_truthy(&(xa_be_wasm_scfg_cert_vs(i, succs1.get(i), lend))) {
        xa_be_wasm_scfg_cert_edges(al_wrap((i + 1)), nr, succs1, lend)
    } else {
        None
    }
}

/// Certify loop intervals `lend` are pairwise disjoint or strictly nested (`h1 < h2` -> `e1 < h2` or `e2 <= e1`).
// local
fn xa_be_wasm_scfg_cert_pair(h1: Val, e1: Val, hs: Val, lend: Val) -> Val {
    if hs.is_none() {
        true
    } else {
        let h2 = head(hs);
        let e2 = lend.get(h2);
        let ok = (if (h1 == h2) { true } else { (if (h1 < h2) { ((e1 < h2) || (e2 <= e1)) } else { ((e2 < h1) || (e1 <= e2)) }) });
        if al_truthy(&(ok)) {
            xa_be_wasm_scfg_cert_pair(h1, e1, tail(hs), lend)
        } else {
            None
        }
    }
}

/// Certify all loop intervals in `hs` are properly nested.
// local
fn xa_be_wasm_scfg_cert_loops(hs: Val, all_hs: Val, lend: Val) -> Val {
    if hs.is_none() {
        true
    } else if al_truthy(&(xa_be_wasm_scfg_cert_pair(head(hs), lend.get(head(hs)), all_hs, lend))) {
        xa_be_wasm_scfg_cert_loops(tail(hs), all_hs, lend)
    } else {
        None
    }
}

/// Mark forward targets `j >= min-j` in `blks1` needing a structured `(block` label, skipping inlined diamond joins.
// local
fn xa_be_wasm_scfg_mark_vs(vs: Val, min_j: Val, skip_j: Val, m: Val) -> Val {
    if vs.is_none() {
        m
    } else {
        let v = head(vs);
        xa_be_wasm_scfg_mark_vs(tail(vs), min_j, skip_j, (if ((v >= min_j) && (!(v == skip_j))) { map_put(m, v, true) } else { m }))
    }
}

/// Collect all forward label targets across blocks `i..nr-1` of `blks1`.
// local
fn xa_be_wasm_scfg_need_lbls(blks1: Val, succs1: Val, inlif: Val, i: Val, nr: Val, m: Val) -> Val {
    if (i >= nr) {
        m
    } else {
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks1, i));
        let min_j = if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "switch")) {
            al_wrap((i + 1))
        } else {
            al_wrap((i + 2))
        };
        let il = inlif.get(i);
        let is2 = ((!il.is_none()) && pairp(tail(tail(tail(tail(il))))));
        let m1 = if al_truthy(&(is2)) {
            m
        } else {
            xa_be_wasm_scfg_mark_vs(succs1.get(i), min_j, (if il.is_none() { None } else { nth(1, il) }), m)
        };
        xa_be_wasm_scfg_need_lbls(blks1, succs1, inlif, (if al_truthy(&(is2)) { al_wrap((i + 3)) } else { al_wrap((i + 1)) }), nr, m1)
    }
}

/// Build a set of block indices that are the closing end of any loop in `lend`.
// local
fn xa_be_wasm_scfg_end_set(hs: Val, lend: Val, m: Val) -> Val {
    if hs.is_none() {
        m
    } else {
        xa_be_wasm_scfg_end_set(tail(hs), lend, map_put(m, lend.get(head(hs)), true))
    }
}

/// True when `mid`'s terminator can be emitted cleanly inline inside `(if 64 ... end)` falling through to `join`.
// local
fn xa_be_wasm_scfg_inlif_tm_ok_p(tm: Val, bidx1: Val, mid: Val, join: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        if ((op == "trap") || (op == "ret") || (op == "unreachable")) {
            true
        } else if (op == "jump") {
            (bidx1.get(xa_air_v_op_arg1(head(args))) == join)
        } else if (op == "br") {
            let bt = nth(1, args);
            let bf = nth(2, args);
            let ti = bidx1.get(xa_air_v_op_arg1(bt));
            let fi = bidx1.get(xa_air_v_op_arg1(bf));
            (
                ((ti == join) && ((!(fi == join)) && ((!(fi == mid)) && xa_air_v_op_arg2(bf).is_none()))) ||
                ((fi == join) && ((!(ti == join)) && ((!(ti == mid)) && xa_air_v_op_arg2(bt).is_none())))
            )
        } else {
            None
        }
    }
}

/// Detect 1-block acyclic `if` diamonds `(bi, mid=bi+1, join=bi+2)` eligible for inline `(if 64 ... end)` emission.
// local
fn xa_be_wasm_scfg_inlif_scan(blks1: Val, bidx1: Val, preds1: Val, lend: Val, ends: Val, i: Val, nr: Val, inlif: Val, skip: Val) -> Val {
    if (al_wrap((i + 2)) >= nr) {
        cons(inlif, skip)
    } else if (!skip.get(i).is_none()) {
        xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1)), nr, inlif, skip)
    } else {
        let bi = i;
        let mid = al_wrap((i + 1));
        let join = al_wrap((i + 2));
        let tm = xa_air_blk_term(xa_air_v_blk_at(blks1, bi));
        let ok0 = if (!tm.is_none()) {
            if (xa_air_term_op(tm).to_string() == "br") {
                if (preds1.get(mid) == vec![bi]) {
                    if (xa_air_blk_params(xa_air_v_blk_at(blks1, mid))).is_none() {
                        if lend.get(mid).is_none() {
                            if lend.get(join).is_none() {
                                if ends.get(bi).is_none() {
                                    if ends.get(mid).is_none() {
                                        xa_be_wasm_scfg_inlif_tm_ok_p(xa_air_blk_term(xa_air_v_blk_at(blks1, mid)), bidx1, mid, join)
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(ok0))) {
            let il2 = xa_be_wasm_scfg_inlif2_try(blks1, bidx1, preds1, lend, ends, bi, nr);
            if (!il2.is_none()) {
                xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 3)), nr, map_put(inlif, bi, il2), map_put(map_put(skip, al_wrap((bi + 1)), true), al_wrap((bi + 2)), true))
            } else {
                xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1)), nr, inlif, skip)
            }
        } else {
            let args = xa_air_term_args(tm);
            let bt = nth(1, args);
            let bf = nth(2, args);
            let ti = bidx1.get(xa_air_v_op_arg1(bt));
            let fi = bidx1.get(xa_air_v_op_arg1(bf));
            let case1 = ((ti == join) && ((fi == mid) && xa_air_v_op_arg2(bf).is_none()));
            let case2 = ((fi == join) && ((ti == mid) && xa_air_v_op_arg2(bt).is_none()));
            if (al_truthy(&(case1)) || al_truthy(&(case2))) {
                let ej = (if al_truthy(&(case1)) { bt } else { bf });
                let inv_p = case1;
                xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 2)), nr, map_put(inlif, bi, vec![mid, join, ej, inv_p]), map_put(skip, mid, true))
            } else {
                xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, al_wrap((i + 1)), nr, inlif, skip)
            }
        }
    }
}

/// Build `(cons inlif inlif-skip)` map of inlineable 1-block acyclic `if` diamonds for `blks1`.
// local
fn xa_be_wasm_scfg_inlif_plan(blks1: Val, bidx1: Val, succs1: Val, lend: Val, nr: Val) -> Val {
    let preds1 = xa_be_wasm_scfg_preds_from_succs(0, nr, succs1, HashMap::new());
    let ends = xa_be_wasm_scfg_end_set(map_keys(lend), lend, HashMap::new());
    xa_be_wasm_scfg_inlif_scan(blks1, bidx1, preds1, lend, ends, 0, nr, HashMap::new(), HashMap::new())
}

/// Build predecessor map `preds[v]` from successor map `succs[i]` across `i..nr-1`.
// local
fn xa_be_wasm_scfg_preds_from_succs(i: Val, nr: Val, succs: Val, preds: Val) -> Val {
    if (i >= nr) {
        preds
    } else {
        xa_be_wasm_scfg_preds_from_succs(al_wrap((i + 1)), nr, succs, xa_be_wasm_scfg_add_preds(i, succs.get(i), preds))
    }
}

/// Emit the terminator of an inlined `mid` block inside `(if 64 ... end)` at nesting offset `d = 1`, falling out to `join`.
// local
fn xa_be_wasm_scfg_emit_mid_term(tm: Val, mid: Val, join: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let op = xa_air_term_op(tm).to_string();
    let args = xa_air_term_args(tm);
    if (op == "jump") {
        xa_be_wasm_edge_copy(head(args), join, fx, mc, acc)
    } else if (op == "br") {
        let c0 = nth(0, args);
        let bt = nth(1, args);
        let bf = nth(2, args);
        let ti = xa_be_wasm_edge_idx(bt, fx);
        let other = (if (ti == join) { bf } else { bt });
        let jedge = (if (ti == join) { bt } else { bf });
        let r0 = xa_be_wasm_push_br_cond(c0, (ti == join), fx, mc, acc);
        let a1 = xa_be_wasm_brif(other, mid, 1, fx, head(r0));
        xa_be_wasm_edge_copy(jedge, join, fx, tail(r0), a1)
    } else {
        xa_be_wasm_lower_term(tm, mid, fx, mc, acc)
    }
}

/// Emit block `bi` together with its inlined 1-arm or 2-arm diamond (`select` when pure 1-param, else `if 64`).
pub fn xa_be_wasm_scfg_emit_inlif(blks: Val, bi: Val, il: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if pairp(tail(tail(tail(tail(il))))) {
        xa_be_wasm_scfg_emit_inlif2(blks, bi, il, fx, mc, acc)
    } else {
        let mid = nth(0, il);
        let join = nth(1, il);
        let ej = nth(2, il);
        let inv_p = nth(3, il);
        let b0 = xa_air_v_blk_at(blks, bi);
        let i0 = xa_air_blk_insts(b0);
        let r0 = xa_be_wasm_emit_insts(i0, 0, xa_air_v_ninsts(i0), bi, fx, mc, acc);
        let bm = xa_air_v_blk_at(blks, mid);
        let c0 = nth(0, xa_air_term_args(xa_air_blk_term(b0)));
        let sel = xa_be_wasm_scfg_try_select(bm, join, ej, c0, inv_p, fx, tail(r0), head(r0));
        if (!sel.is_none()) {
            sel
        } else {
            let r1 = xa_be_wasm_edge_copy(ej, join, fx, tail(r0), head(r0));
            let r2 = xa_be_wasm_push_br_cond(c0, inv_p, fx, tail(r1), head(r1));
            let im = xa_air_blk_insts(bm);
            let r3 = xa_be_wasm_emit_insts(
                im,
                0,
                xa_air_v_ninsts(im),
                mid,
                map_put(fx, "cur-bi", mid),
                tail(r2),
                xa_obj_wasm_if(64, head(r2))
            );
            let r4 = xa_be_wasm_scfg_emit_mid_term(xa_air_blk_term(bm), mid, join, map_put(fx, "cur-bi", mid), tail(r3), head(r3));
            cons(xa_obj_wasm_end(head(r4)), tail(r4))
        }
    }
}

/// Find largest loop header `h < t` with `t <= lend[h]`, or `-1` if `t` belongs to root scope.
// local
fn xa_be_wasm_scfg_owner(t0: Val, hs: Val, lend: Val, best: Val) -> Val {
    if hs.is_none() {
        best
    } else {
        let h = head(hs);
        let e = lend.get(h);
        xa_be_wasm_scfg_owner(t0, tail(hs), lend, (if ((h < t0) && (t0 <= e) && (h > best)) { h } else { best }))
    }
}

/// Insert integer `x` into descending-sorted list `xs`.
// local
fn xa_be_wasm_scfg_ins_desc(x: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        xa_be_wasm_scfg_push_rev(acc, vec![x])
    } else if (x > head(xs)) {
        xa_be_wasm_scfg_push_rev(acc, cons(x, xs))
    } else {
        xa_be_wasm_scfg_ins_desc(x, tail(xs), cons(head(xs), acc))
    }
}

/// Group forward target blocks `ts` into `scope-targets[owner]`, sorted descending (largest opened outermost).
// local
fn xa_be_wasm_scfg_scope_tgts(ts: Val, hs: Val, lend: Val, m: Val) -> Val {
    if ts.is_none() {
        m
    } else {
        let t0 = head(ts);
        let ow = xa_be_wasm_scfg_owner(t0, hs, lend, -1);
        let cur = {
            let c = m.get(ow);
            if c.is_none() {
                None
            } else {
                c
            }
        };
        xa_be_wasm_scfg_scope_tgts(tail(ts), hs, lend, map_put(m, ow, xa_be_wasm_scfg_ins_desc(t0, cur, None)))
    }
}

/// Mark all non-cold blocks inside any loop `[h, lend[h]]` into `m`.
// local
fn xa_be_wasm_scfg_in_loop_range(i: Val, e: Val, blks1: Val, m: Val) -> Val {
    if (i > e) {
        m
    } else {
        let b = xa_air_v_blk_at(blks1, i);
        xa_be_wasm_scfg_in_loop_range(al_wrap((i + 1)), e, blks1, if al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(b), "cold"))) {
            m
        } else {
            map_put(m, i, true)
        })
    }
}

/// Build set of non-cold loop blocks across all loop headers `hs`.
// local
fn xa_be_wasm_scfg_in_loops(hs: Val, lend: Val, blks1: Val, m: Val) -> Val {
    if hs.is_none() {
        m
    } else {
        xa_be_wasm_scfg_in_loops(tail(hs), lend, blks1, xa_be_wasm_scfg_in_loop_range(head(hs), lend.get(head(hs)), blks1, m))
    }
}

/// Plan reducible structured CFG for `blks`: returns `(list blks1 lend need-lbl scope-tgts in-loop-blks)` or `nil`.
pub fn xa_be_wasm_scfg_plan(blks: Val, nb: Val, has_hnd: Val) -> Val {
    if (al_truthy(&(has_hnd)) || (nb <= 0)) {
        None
    } else {
        let bidx0 = xa_be_wasm_bidx_loop(blks, 0, nb, HashMap::new());
        let succs0 = xa_be_wasm_scfg_succs(blks, 0, nb, bidx0, HashMap::new());
        let dr = xa_be_wasm_scfg_dfs(vec![cons(sym("enter"), 0)], succs0, HashMap::new(), HashMap::new(), None, None);
        let rpo = nth(0, dr);
        let nr = xa_list_len(rpo);
        let rpos = xa_be_wasm_scfg_rpo_pos(rpo, 0, HashMap::new());
        let rg = xa_be_wasm_scfg_rgraph(rpo, 0, rpos, succs0, HashMap::new(), HashMap::new());
        let idom = xa_be_wasm_scfg_idom_fix(nr, tail(rg), map_put(HashMap::new(), 0, 0));
        if (!(al_truthy(&(xa_be_wasm_scfg_red_p(nth(2, dr), rpos, idom))))) {
            None
        } else {
            let sp = xa_be_wasm_scfg_split_edges(0, nr, head(rg), idom, HashMap::new(), HashMap::new(), None);
            let loops = xa_be_wasm_scfg_build_loops(nth(2, sp), tail(rg), HashMap::new());
            let hs = map_keys(loops);
            let parents = xa_be_wasm_scfg_parents(0, nr, hs, loops, HashMap::new());
            let cold = xa_be_wasm_scfg_cold_map(rpo, 0, blks, HashMap::new());
            let kr = xa_be_wasm_scfg_kahn(vec![-1], map_put(HashMap::new(), -1, vec![0]), nth(1, sp), nth(0, sp), loops, parents, cold, 0, None, HashMap::new(), HashMap::new());
            let ord = nth(0, kr);
            if (!((xa_list_len(ord) == nr) && pairp(ord) && (head(ord) == 0))) {
                None
            } else {
                let blks1 = xa_be_wasm_scfg_reorder_blks(ord, xa_air_list_to_vec(rpo), blks, None);
                let lend = xa_be_wasm_scfg_remap_loops(hs, nth(1, kr), nth(2, kr), HashMap::new());
                let bidx1 = xa_be_wasm_bidx_loop(blks1, 0, nr, HashMap::new());
                let succs1 = xa_be_wasm_scfg_succs(blks1, 0, nr, bidx1, HashMap::new());
                let lhs = map_keys(lend);
                if (al_truthy(&(xa_be_wasm_scfg_cert_edges(0, nr, succs1, lend))) &&
                    al_truthy(&(xa_be_wasm_scfg_cert_loops(lhs, lhs, lend)))) {
                    let ilp = xa_be_wasm_scfg_inlif_plan(blks1, bidx1, succs1, lend, nr);
                    let nlbl = xa_be_wasm_scfg_need_lbls(blks1, succs1, head(ilp), 0, nr, HashMap::new());
                    let stgts = xa_be_wasm_scfg_scope_tgts(map_keys(nlbl), lhs, lend, HashMap::new());
                    let ilb = xa_be_wasm_scfg_in_loops(lhs, lend, blks1, HashMap::new());
                    vec![blks1, lend, nlbl, stgts, ilb, head(ilp), tail(ilp)]
                } else {
                    None
                }
            }
        }
    }
}

/// Look up Wasm branch depth of `(cons kind target)` on label stack `lstack`, adding nesting offset `d`.
pub fn xa_be_wasm_scfg_depth(kind: Val, target: Val, d: Val, lstack: Val) -> Val {
    if lstack.is_none() {
        panic!("{}", concat("xa-be-wasm: missing structured label ", target.to_string()));
    } else if (al_eq(head(head(lstack)), kind) && (tail(head(lstack)) == target)) {
        d
    } else {
        xa_be_wasm_scfg_depth(kind, target, al_wrap((d + 1)), tail(lstack))
    }
}

/// Open `(block 64)` for each target in `ts` (already descending), pushing `(cons 'blk t)` onto `lstack`.
pub fn xa_be_wasm_scfg_open_blks(ts: Val, lstack: Val, acc: Val) -> Val {
    if ts.is_none() {
        cons(lstack, acc)
    } else {
        xa_be_wasm_scfg_open_blks(tail(ts), cons(cons(sym("blk"), head(ts)), lstack), xa_obj_wasm_block(64, acc))
    }
}

/// Close any loops on top of `lstack` whose `lend` equals `bi`.
pub fn xa_be_wasm_scfg_close_loops(bi: Val, lend: Val, lstack: Val, acc: Val) -> Val {
    if (pairp(lstack) &&
        al_eq(head(head(lstack)), sym("loop")) &&
        (lend.get(tail(head(lstack))) == bi)) {
        xa_be_wasm_scfg_close_loops(bi, lend, tail(lstack), xa_obj_wasm_end(acc))
    } else {
        cons(lstack, acc)
    }
}

/// Emit a 2-version guarded SIMD loop (`if (all_in_bounds) { unchecked } else { checked } end`) for blocks `bi, bi+1`.
// local
fn xa_be_wasm_scfg_emit_vlh(blks: Val, bi: Val, ve: Val, ls1: Val, a1: Val, fx: Val, mc: Val) -> Val {
    let gr = xa_be_wasm_vlh_emit_guard(tail(ve), fx, mc, a1);
    let ls_if = cons(cons(sym("if"), -1), ls1);
    let ls_lp = cons(cons(sym("loop"), bi), ls_if);
    let a_if = xa_obj_wasm_loop(64, xa_obj_wasm_if(64, head(gr)));
    let fskip = xa_be_wasm_vlh_merge_skip(map_keys(head(ve)), head(ve), fx.get("mchk-skip"));
    let fx_f = map_put(map_put(fx, "mchk-skip", fskip), "lstack", ls_lp);
    let rf0 = xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, bi), bi, map_put(fx_f, "cur-bi", bi), tail(gr), a_if);
    let rf1 = xa_be_wasm_emit_blk(
        xa_air_v_blk_at(blks, al_wrap((bi + 1))),
        al_wrap((bi + 1)),
        map_put(fx_f, "cur-bi", al_wrap((bi + 1))),
        tail(rf0),
        head(rf0)
    );
    let a_el = xa_obj_wasm_loop(64, xa_obj_wasm_else(xa_obj_wasm_end(head(rf1))));
    let fx_s = map_put(fx, "lstack", ls_lp);
    let rs0 = xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, bi), bi, map_put(fx_s, "cur-bi", bi), tail(rf1), a_el);
    let rs1 = xa_be_wasm_emit_blk(
        xa_air_v_blk_at(blks, al_wrap((bi + 1))),
        al_wrap((bi + 1)),
        map_put(fx_s, "cur-bi", al_wrap((bi + 1))),
        tail(rs0),
        head(rs0)
    );
    cons(xa_obj_wasm_end(xa_obj_wasm_end(head(rs1))), tail(rs1))
}

/// Emit blocks `bi..nb-1` of a certified structured CFG, maintaining exact Wasm label stack `lstack`.
// local
fn xa_be_wasm_scfg_emit_blks(blks: Val, bi: Val, nb: Val, lend: Val, nlbl: Val, stgts: Val, inlif: Val, iskip: Val, lstack: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if (bi >= nb) {
        if lstack.is_none() {
            cons(acc, mc)
        } else {
            panic!("{}", "xa-be-wasm: unclosed structured CFG labels at end of function");
        }
    } else if (!iskip.get(bi).is_none()) {
        xa_be_wasm_scfg_emit_blks(blks, al_wrap((bi + 1)), nb, lend, nlbl, stgts, inlif, iskip, lstack, fx, mc, acc)
    } else {
        let close_b = (pairp(lstack) && (al_eq(head(head(lstack)), sym("blk")) && (tail(head(lstack)) == bi)));
        let _chk = if ((!nlbl.get(bi).is_none()) && (!al_truthy(&(close_b)))) {
            panic!("{}", "xa-be-wasm: misaligned structured block label")
        } else {
            true
        };
        let ls1 = (if al_truthy(&(close_b)) { tail(lstack) } else { lstack });
        let a1 = (if al_truthy(&(close_b)) { xa_obj_wasm_end(acc) } else { acc });
        let is_lp = (!lend.get(bi).is_none());
        let sp = (if al_truthy(&(is_lp)) { fx.get("mchk-span") } else { None });
        let gh = if (al_truthy(&(is_lp)) && (!sp.is_none()) && (!(al_truthy(&(xa_be_wasm_o(mc, "compact")))))) {
            {
                let gm = sp.get("ghoist");
                if gm.is_none() {
                    None
                } else {
                    gm.get(bi)
                }
            }
        } else {
            None
        };
        let hlst = if (al_truthy(&(is_lp)) && (!sp.is_none())) {
            {
                let lh = sp.get("lhoist");
                if lh.is_none() {
                    None
                } else {
                    lh.get(bi)
                }
            }
        } else {
            None
        };
        let ve = if (al_truthy(&(is_lp)) &&
                gh.is_none() &&
                hlst.is_none() &&
                (!(al_truthy(&(xa_be_wasm_o(mc, "compact"))))) &&
                (!sp.is_none()) &&
                inlif.get(bi).is_none() &&
                (inlif.get(al_wrap((bi + 1)))).is_none() &&
                (nlbl.get(al_wrap((bi + 1)))).is_none()) {
            {
                let vlh = sp.get("vlh");
                if vlh.is_none() {
                    None
                } else {
                    vlh.get(bi)
                }
            }
        } else {
            None
        };
        if (!gh.is_none()) {
            let le = lend.get(bi);
            let gr = xa_be_wasm_scfg_emit_guarded_loop(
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
            );
            xa_be_wasm_scfg_emit_blks(blks, al_wrap((le + 1)), nb, lend, nlbl, stgts, inlif, iskip, nth(0, gr), fx, nth(2, gr), nth(1, gr))
        } else if (!ve.is_none()) {
            let vr = xa_be_wasm_scfg_emit_vlh(blks, bi, ve, ls1, a1, fx, mc);
            let vcl = xa_be_wasm_scfg_close_loops(al_wrap((bi + 1)), lend, ls1, head(vr));
            xa_be_wasm_scfg_emit_blks(blks, al_wrap((bi + 2)), nb, lend, nlbl, stgts, inlif, iskip, head(vcl), fx, tail(vr), tail(vcl))
        } else {
            let hr = (if hlst.is_none() { cons(a1, mc) } else { xa_be_wasm_lhoist_emit_list(hlst, fx, mc, a1) });
            let ls2 = (if al_truthy(&(is_lp)) { cons(cons(sym("loop"), bi), ls1) } else { ls1 });
            let a2 = (if al_truthy(&(is_lp)) { xa_obj_wasm_loop(64, head(hr)) } else { head(hr) });
            let opn = if al_truthy(&(is_lp)) {
                xa_be_wasm_scfg_open_blks(stgts.get(bi), ls2, a2)
            } else {
                cons(ls2, a2)
            };
            let fx1 = map_put(map_put(fx, "lstack", head(opn)), "cur-bi", bi);
            let il = inlif.get(bi);
            let r = if il.is_none() {
                xa_be_wasm_emit_blk(xa_air_v_blk_at(blks, bi), bi, fx1, tail(hr), tail(opn))
            } else {
                xa_be_wasm_scfg_emit_inlif(blks, bi, il, fx1, tail(hr), tail(opn))
            };
            let cl = xa_be_wasm_scfg_close_loops(bi, lend, head(opn), head(r));
            xa_be_wasm_scfg_emit_blks(blks, al_wrap((bi + 1)), nb, lend, nlbl, stgts, inlif, iskip, head(cl), fx, tail(r), tail(cl))
        }
    }
}

/// Emit a function body using its certified reducible structured CFG plan (zero `$tpc`, zero `br_table`).
pub fn xa_be_wasm_scfg_emit_body(fn_: Val, fx: Val, mc: Val) -> Val {
    let scfg = fx.get("scfg");
    let blks = nth(0, scfg);
    let lend = nth(1, scfg);
    let nlbl = nth(2, scfg);
    let stgts = nth(3, scfg);
    let inlif = nth(5, scfg);
    let iskip = nth(6, scfg);
    let a0 = xa_be_wasm_init_slot_params(
        fn_,
        fx,
        xa_be_wasm_pro(fx, mc, xa_be_wasm_alloc_pro(xa_air_fn_name(fn_), mc, None))
    );
    let a0b = if al_truthy(&(fx.get("use-tlim8"))) {
        xa_obj_wasm_local_set(fx.get("tlim8"), xa_obj_wasm_global_get(xa_be_wasm_g_lim(8), a0))
    } else {
        a0
    };
    let opn = xa_be_wasm_scfg_open_blks(stgts.get(-1), None, a0b);
    let r = xa_be_wasm_scfg_emit_blks(blks, 0, fx.get("nb"), lend, nlbl, stgts, inlif, iskip, head(opn), fx, mc, tail(opn));
    cons(xa_obj_wasm_unreachable(head(r)), tail(r))
}

/// AIR fixture testing 2-deep nested natural loops, phi-swap diamonds, and 2-entry irreducible CFG fallback.
// local
fn xa_be_wasm_scfg_fixture() -> Val {
    vec![
        sym("air-module"),
        sym("wasmscfg"),
        vec![
            sym("func"),
            sym("nested2"),
            vec![vec![sym("n"), sym("i64")], vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("div")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("n"), sym("i64")], vec![sym("m"), sym("i64")]],
                vec![sym("jump"), vec![sym("outer"), vec![sym("i"), 0], vec![sym("i"), 0]]]
            ],
            vec![
                sym("block"),
                sym("outer"),
                vec![vec![sym("i"), sym("i64")], vec![sym("acc"), sym("i64")]],
                vec![sym("="), vec![sym("co"), sym("b1")], vec![sym("l.lt"), sym("i"), sym("n")]],
                vec![
                    sym("br"),
                    sym("co"),
                    vec![sym("inner"), vec![sym("i"), 0], sym("acc")],
                    vec![sym("done"), sym("acc")]
                ]
            ],
            vec![
                sym("block"),
                sym("inner"),
                vec![vec![sym("j"), sym("i64")], vec![sym("s"), sym("i64")]],
                vec![sym("="), vec![sym("ci"), sym("b1")], vec![sym("l.lt"), sym("j"), sym("m")]],
                vec![sym("br"), sym("ci"), sym("step"), sym("next")]
            ],
            vec![
                sym("block"),
                sym("step"),
                None,
                vec![sym("="), vec![sym("p"), sym("i64")], vec![sym("l.mul"), sym("i"), sym("j")]],
                vec![sym("="), vec![sym("s1"), sym("i64")], vec![sym("l.add"), sym("s"), sym("p")]],
                vec![sym("="), vec![sym("j1"), sym("i64")], vec![sym("l.add"), sym("j"), vec![sym("i"), 1]]],
                vec![sym("jump"), vec![sym("inner"), sym("j1"), sym("s1")]]
            ],
            vec![
                sym("block"),
                sym("next"),
                None,
                vec![sym("="), vec![sym("i1"), sym("i64")], vec![sym("l.add"), sym("i"), vec![sym("i"), 1]]],
                vec![sym("jump"), vec![sym("outer"), sym("i1"), sym("s")]]
            ],
            vec![sym("block"), sym("done"), vec![vec![sym("r"), sym("i64")]], vec![sym("ret"), sym("r")]]
        ],
        vec![
            sym("func"),
            sym("irred"),
            vec![vec![sym("c"), sym("b1")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("div")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("c"), sym("b1")], vec![sym("n"), sym("i64")]],
                vec![
                    sym("br"),
                    sym("c"),
                    vec![sym("ba"), sym("n"), vec![sym("i"), 1]],
                    vec![sym("bb"), sym("n"), vec![sym("i"), 2]]
                ]
            ],
            vec![
                sym("block"),
                sym("ba"),
                vec![vec![sym("ka"), sym("i64")], vec![sym("sa"), sym("i64")]],
                vec![sym("="), vec![sym("da"), sym("b1")], vec![sym("l.le"), sym("ka"), vec![sym("i"), 0]]],
                vec![sym("="), vec![sym("ka1"), sym("i64")], vec![sym("l.sub"), sym("ka"), vec![sym("i"), 1]]],
                vec![sym("="), vec![sym("sa1"), sym("i64")], vec![sym("l.add"), sym("sa"), vec![sym("i"), 10]]],
                vec![sym("br"), sym("da"), vec![sym("exit"), sym("sa")], vec![sym("bb"), sym("ka1"), sym("sa1")]]
            ],
            vec![
                sym("block"),
                sym("bb"),
                vec![vec![sym("kb"), sym("i64")], vec![sym("sb"), sym("i64")]],
                vec![sym("="), vec![sym("db"), sym("b1")], vec![sym("l.le"), sym("kb"), vec![sym("i"), 0]]],
                vec![sym("="), vec![sym("kb1"), sym("i64")], vec![sym("l.sub"), sym("kb"), vec![sym("i"), 1]]],
                vec![sym("="), vec![sym("sb1"), sym("i64")], vec![sym("l.add"), sym("sb"), vec![sym("i"), 3]]],
                vec![sym("br"), sym("db"), vec![sym("exit"), sym("sb")], vec![sym("ba"), sym("kb1"), sym("sb1")]]
            ],
            vec![sym("block"), sym("exit"), vec![vec![sym("r"), sym("i64")]], vec![sym("ret"), sym("r")]]
        ],
        vec![
            sym("func"),
            sym("phi_swap"),
            vec![vec![sym("n"), sym("i64")], vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("div")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("n"), sym("i64")], vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
                vec![sym("jump"), vec![sym("hdr"), sym("n"), sym("a"), sym("b")]]
            ],
            vec![
                sym("block"),
                sym("hdr"),
                vec![vec![sym("k"), sym("i64")], vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
                vec![sym("="), vec![sym("z"), sym("b1")], vec![sym("l.le"), sym("k"), vec![sym("i"), 0]]],
                vec![sym("br"), sym("z"), sym("done"), sym("step")]
            ],
            vec![
                sym("block"),
                sym("step"),
                None,
                vec![sym("="), vec![sym("k1"), sym("i64")], vec![sym("l.sub"), sym("k"), vec![sym("i"), 1]]],
                vec![sym("="), vec![sym("ny"), sym("i64")], vec![sym("l.add"), sym("x"), sym("y")]],
                vec![sym("jump"), vec![sym("hdr"), sym("k1"), sym("y"), sym("ny")]]
            ],
            vec![sym("block"), sym("done"), None, vec![sym("ret"), sym("x")]]
        ]
    ]
}

/// Lower one fixture function from `xa-be-wasm-scfg-fixture`, verifying expected structured-vs-fallback dispatch mode.
// local
fn xa_be_wasm_scfg_fixture_fn(fn_: Val, type_i: Val, expect_scfg: Val) -> Val {
    let mc = map_put(HashMap::new(), "nogc", HashMap::new());
    let fx = xa_be_wasm_mk_fx(fn_, None, None, None, mc);
    let has_scfg = (!fx.get("scfg").is_none());
    let has_disp = (!fx.get("dispatch-depths").is_none());
    let _ = if (al_eq(has_scfg, expect_scfg) && al_eq(has_disp, (!al_truthy(&(expect_scfg))))) {
        true
    } else {
        panic!("{}", concat("scfg fixture mode mismatch for ", xa_air_fn_name(fn_).to_string()))
    };
    let r = xa_be_wasm_emit_body(fn_, fx, mc);
    let pv = xa_be_wasm_param_vts(xa_air_fn_params(fn_), None);
    let pp = xa_obj_wasm_pp_body(reverse(head(r)), xa_list_len(pv), reverse(fx.get("ltypes")), vec![126], 0);
    vec![type_i, nth(2, pp), xa_obj_wasm_pp_fix(nth(0, pp), HashMap::new(), nth(3, pp), None)]
}

/// Emit the structured-CFG + irreducible-fallback selftest Wasm module to the path passed after `--`.
// !caps: (!io !fs)
pub fn xa_be_wasm_scfg_selftest_cli() -> Val {
    let av = xa_obj_cli_after_dd(sys_argv());
    let parsed = xa_air_parse_mod(xa_be_wasm_scfg_fixture());
    let m = (if al_truthy(&(xa_air_err_p(parsed))) { panic!("{}", tail(parsed)) } else { tail(parsed) });
    let chk = xa_air_verify_mod_opts(m, true);
    let fs = if al_truthy(&(head(chk))) {
        xa_air_mod_funcs(m)
    } else {
        panic!("{}", xa_air_drv_join_errs(nth(1, chk), ""))
    };
    let bytes = xa_obj_wasm_emit(
        vec![
            cons(
                sym("types"),
                vec![
                    vec![vec![126, 126], vec![126]],
                    vec![vec![127, 126], vec![126]],
                    vec![vec![126, 126, 126], vec![126]]
                ]
            ),
            cons(
                sym("funcs"),
                vec![
                    xa_be_wasm_scfg_fixture_fn(nth(0, fs), 0, true),
                    xa_be_wasm_scfg_fixture_fn(nth(1, fs), 1, None),
                    xa_be_wasm_scfg_fixture_fn(nth(2, fs), 2, true)
                ]
            ),
            cons(sym("memory"), vec![1, 1]),
            cons(sym("globals"), xa_be_wasm_globals(61440, 0, 0, HashMap::new())),
            cons(
                sym("exports"),
                vec![vec!["nested2", 0, 0], vec!["irred", 0, 1], vec!["phi_swap", 0, 2], vec!["memory", 2, 0]]
            )
        ]
    );
    xa_obj_write_file(head(av), bytes);
    0
}

/// True when instruction `ins` may grow linear memory (requiring `$tlim8` refresh when hoisted).
pub fn xa_be_wasm_may_grow_p(ins: Val, ng: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    if al_truthy(&(xa_be_wasm_safepoint_p(ins, ng))) {
        true
    } else if (((op == "call") || (op == "call.u") || (op == "call.rt")) &&
        (!ng.get(xa_air_v_callee_name(xa_air_inst_args(ins))).is_none())) {
        None
    } else if ((op == "call.ext.raw") ||
        (op == "l.sys") ||
        (op == "l.store.wb") ||
        (op == "call") ||
        (op == "call.u") ||
        (op == "call.clo")) {
        true
    } else if (op == "call.rt") {
        let nm = xa_air_v_callee_name(xa_air_inst_args(ins));
        (!((nm == "rt_w1d_vec_writable") || (nm == "rt_w1d_in_nursery") || (nm == "rt_w1d_hash_seed")))
    } else {
        None
    }
}

/// Key string for an indexed `l.loadx`/`l.storex` access `(base, idx, scale)` in `mchk` maps (NUL-separated).
// local
fn xa_be_wasm_mchk_xkey(bnm: Val, inm: Val, sc: Val) -> Val {
    concat(bnm.to_string(), concat(bytes_byte(0), concat(inm.to_string(), concat(bytes_byte(0), sc.to_string()))))
}

/// Record 64-bit SSA affine index aliases (`l.val.bits`, `l.val.from.i64`, `l.mov`, `(tag0)` `l.fix.word`, `l.add`/`l.sub` with small const) into `aff`.
// local
fn xa_be_wasm_mchk_aff_inst(ins: Val, aff: Val) -> Val {
    let dsts = xa_air_inst_dsts(ins);
    if (dsts.is_none() ||
        pairp(tail(dsts)) ||
        (!al_truthy(&(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(head(dsts))))))) {
        aff
    } else {
        let dn = xa_air_v_dst_name(head(dsts)).to_string();
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if ((op == "l.val.bits") ||
            (op == "l.val.from.i64") ||
            (op == "l.mov") ||
            ((op == "l.fix.word") && al_truthy(&(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))))) {
            if (pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("var"))) {
                let vn = xa_air_v_op_arg1(head(args)).to_string();
                let p = aff.get(vn);
                map_put(aff, dn, (if p.is_none() { cons(vn, 0) } else { p }))
            } else {
                aff
            }
        } else if ((op == "l.add") || (op == "l.sub")) {
            if (!(pairp(args) && pairp(tail(args)))) {
                aff
            } else {
                let a0 = nth(0, args);
                let a1 = nth(1, args);
                let t0 = xa_air_v_op_tag(a0);
                let t1 = xa_air_v_op_tag(a1);
                let sub_p = (op == "l.sub");
                let vop = (if (al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) { a0 } else { (if ((!al_truthy(&(sub_p))) && al_eq(t0, sym("imm-i")) && al_eq(t1, sym("var"))) { a1 } else { None }) });
                let c0 = (if (al_eq(t0, sym("var")) && al_eq(t1, sym("imm-i"))) { xa_air_v_op_arg1(a1) } else { (if ((!al_truthy(&(sub_p))) && al_eq(t0, sym("imm-i")) && al_eq(t1, sym("var"))) { xa_air_v_op_arg1(a0) } else { 0 }) });
                let c = (if al_truthy(&(sub_p)) { (0 - c0) } else { c0 });
                if ((!vop.is_none()) && (c >= -4096) && (c <= 4096)) {
                    let vn = xa_air_v_op_arg1(vop).to_string();
                    let p = aff.get(vn);
                    let rn = (if p.is_none() { vn } else { head(p) });
                    let d = ((if p.is_none() { 0 } else { tail(p) }) + c);
                    if ((d >= -4096) && (d <= 4096)) {
                        map_put(aff, dn, cons(rn, d))
                    } else {
                        aff
                    }
                } else {
                    aff
                }
            }
        } else {
            aff
        }
    }
}

/// Collect SSA affine index map across instructions `ii..n-1` of a block.
// local
fn xa_be_wasm_mchk_aff_insts(insts: Val, ii: Val, n: Val, aff: Val) -> Val {
    if (ii >= n) {
        aff
    } else {
        xa_be_wasm_mchk_aff_insts(insts, al_wrap((ii + 1)), n, xa_be_wasm_mchk_aff_inst(xa_air_v_inst_at(insts, ii), aff))
    }
}

/// Collect SSA affine index map across blocks `bi..nb-1`.
// local
fn xa_be_wasm_mchk_aff_blks(blks: Val, bi: Val, nb: Val, aff: Val) -> Val {
    if (bi >= nb) {
        aff
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        xa_be_wasm_mchk_aff_blks(blks, al_wrap((bi + 1)), nb, xa_be_wasm_mchk_aff_insts(insts, 0, xa_air_v_ninsts(insts), aff))
    }
}

/// Normalize `(inm0, sc, k0)` through affine map `aff` into `(cons norm-inm eff-k)`.
// local
fn xa_be_wasm_mchk_norm_idx(inm0: Val, sc: Val, k0: Val, aff: Val) -> Val {
    let ap = if ((!aff.is_none()) && ((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8))) {
        aff.get(inm0)
    } else {
        None
    };
    if ap.is_none() {
        cons(inm0, k0)
    } else {
        cons(head(ap), (k0 + (tail(ap) * sc)))
    }
}

/// Extract `(list key eff-off width is-load raw-off)` for a fixed-offset or indexed `l.load*`/`l.store*`, or `nil`.
// local
fn xa_be_wasm_mchk_access(ins: Val, valtbl: Val, aff: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    if ((op == "l.load") || (op == "l.load.imm") || (op == "l.load.acq") || (op == "l.load.sc")) {
        let args = xa_air_inst_args(ins);
        let ty = xa_be_wasm_imm_type(args);
        let rest = (if ty.is_none() { args } else { tail(args) });
        let bop = nth(0, rest);
        let off = (if pairp(tail(rest)) { nth(1, rest) } else { vec![sym("imm-i"), 0] });
        let d = head(xa_air_inst_dsts(ins));
        let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_dst_type(d)) } else { ty });
        if (al_eq(xa_air_v_op_tag(bop), sym("var")) &&
            al_eq(xa_air_v_op_tag(off), sym("imm-i")) &&
            (xa_air_v_op_arg1(off) >= -2147483648) &&
            (xa_air_v_op_arg1(off) <= 2147483647)) {
            let k = xa_air_v_op_arg1(off);
            vec![xa_air_v_op_arg1(bop).to_string(), k, xa_be_wasm_mem_width(mty), true, k]
        } else {
            None
        }
    } else if ((op == "l.store") || (op == "l.store.rel") || (op == "l.store.sc")) {
        let args = xa_air_inst_args(ins);
        let ty = xa_be_wasm_imm_type(args);
        let rest = (if ty.is_none() { args } else { tail(args) });
        let bop = nth(0, rest);
        let off = nth(1, rest);
        let vop = nth(2, rest);
        let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_op_type(vop, valtbl)) } else { ty });
        if (al_eq(xa_air_v_op_tag(bop), sym("var")) &&
            al_eq(xa_air_v_op_tag(off), sym("imm-i")) &&
            (xa_air_v_op_arg1(off) >= -2147483648) &&
            (xa_air_v_op_arg1(off) <= 2147483647)) {
            let k = xa_air_v_op_arg1(off);
            vec![xa_air_v_op_arg1(bop).to_string(), k, xa_be_wasm_mem_width(mty), None, k]
        } else {
            None
        }
    } else if (op == "l.loadx") {
        let args = xa_air_inst_args(ins);
        let ty = xa_be_wasm_imm_type(args);
        let rest = (if ty.is_none() { args } else { tail(args) });
        let bop = nth(0, rest);
        let iop = nth(1, rest);
        let sop = nth(2, rest);
        let off = (if (xa_list_len(rest) >= 4) { nth(3, rest) } else { vec![sym("imm-i"), 0] });
        let d = head(xa_air_inst_dsts(ins));
        let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_dst_type(d)) } else { ty });
        if (al_eq(xa_air_v_op_tag(bop), sym("var")) &&
            al_eq(xa_air_v_op_tag(iop), sym("var")) &&
            al_eq(xa_air_v_op_tag(sop), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(off), sym("imm-i"))) {
            let sc = xa_air_v_op_arg1(sop);
            let k0 = xa_air_v_op_arg1(off);
            let nm = xa_be_wasm_mchk_norm_idx(xa_air_v_op_arg1(iop).to_string(), sc, k0, aff);
            let k = tail(nm);
            if ((k >= -2147483648) && (k <= 2147483647)) {
                vec![
                    xa_be_wasm_mchk_xkey(xa_air_v_op_arg1(bop), head(nm), sc),
                    k,
                    xa_be_wasm_mem_width(mty),
                    true,
                    k0
                ]
            } else {
                None
            }
        } else {
            None
        }
    } else if (op == "l.storex") {
        let args = xa_air_inst_args(ins);
        let ty = xa_be_wasm_imm_type(args);
        let rest = (if ty.is_none() { args } else { tail(args) });
        let n = xa_list_len(rest);
        let bop = nth(0, rest);
        let iop = nth(1, rest);
        let sop = nth(2, rest);
        let off = (if (n >= 5) { nth(3, rest) } else { vec![sym("imm-i"), 0] });
        let vop = nth(al_wrap((n - 1)), rest);
        let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_op_type(vop, valtbl)) } else { ty });
        if (al_eq(xa_air_v_op_tag(bop), sym("var")) &&
            al_eq(xa_air_v_op_tag(iop), sym("var")) &&
            al_eq(xa_air_v_op_tag(sop), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(off), sym("imm-i"))) {
            let sc = xa_air_v_op_arg1(sop);
            let k0 = xa_air_v_op_arg1(off);
            let nm = xa_be_wasm_mchk_norm_idx(xa_air_v_op_arg1(iop).to_string(), sc, k0, aff);
            let k = tail(nm);
            if ((k >= -2147483648) && (k <= 2147483647)) {
                vec![
                    xa_be_wasm_mchk_xkey(xa_air_v_op_arg1(bop), head(nm), sc),
                    k,
                    xa_be_wasm_mem_width(mty),
                    None,
                    k0
                ]
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    }
}

/// True when offset map `om` (`off -> width`) covers `[k, k + w)`.
// local
fn xa_be_wasm_mchk_covered_p(ks: Val, om: Val, k: Val, w: Val) -> Val {
    if ks.is_none() {
        None
    } else {
        let k0 = head(ks);
        let w0 = om.get(k0);
        if ((k0 <= k) && ((k + w) <= (k0 + w0))) {
            true
        } else {
            xa_be_wasm_mchk_covered_p(tail(ks), om, k, w)
        }
    }
}

/// Record proven checked span `[k, k + w)` for base `bnm` in check map `cm`.
// local
fn xa_be_wasm_mchk_add(cm: Val, bnm: Val, k: Val, w: Val) -> Val {
    let om = {
        let v = cm.get(bnm);
        if v.is_none() {
            HashMap::new()
        } else {
            v
        }
    };
    let old = om.get(k);
    map_put(cm, bnm, map_put(om, k, (if (old.is_none() || (w > old)) { w } else { old })))
}

/// Intersect two offset maps `om1` and `om2` (`off -> min(w1, w2)`).
// local
fn xa_be_wasm_mchk_inter_om(ks: Val, om1: Val, om2: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let w1 = om1.get(k);
        let w2 = om2.get(k);
        xa_be_wasm_mchk_inter_om(tail(ks), om1, om2, (if w2.is_none() { acc } else { map_put(acc, k, (if (w1 < w2) { w1 } else { w2 })) }))
    }
}

/// Intersect two base-check maps `cm1` and `cm2`.
// local
fn xa_be_wasm_mchk_inter(ks: Val, cm1: Val, cm2: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let b = head(ks);
        let om2 = cm2.get(b);
        if om2.is_none() {
            xa_be_wasm_mchk_inter(tail(ks), cm1, cm2, acc)
        } else {
            let om = xa_be_wasm_mchk_inter_om(map_keys(cm1.get(b)), cm1.get(b), om2, HashMap::new());
            xa_be_wasm_mchk_inter(tail(ks), cm1, cm2, (if (om.len() > 0) { map_put(acc, b, om) } else { acc }))
        }
    }
}

/// Meet proven check maps across all strictly-preceding predecessors `ps` of block `bi`.
// local
fn xa_be_wasm_mchk_meet(ps: Val, bi: Val, outs: Val, found: Val, cur: Val) -> Val {
    if ps.is_none() {
        if al_truthy(&(found)) {
            cur
        } else {
            HashMap::new()
        }
    } else {
        let p = head(ps);
        if (p >= bi) {
            HashMap::new()
        } else {
            let om = outs.get(p);
            if om.is_none() {
                HashMap::new()
            } else {
                xa_be_wasm_mchk_meet(tail(ps), bi, outs, true, if (!al_truthy(&(found))) {
                    om
                } else {
                    xa_be_wasm_mchk_inter(map_keys(cur), cur, om, HashMap::new())
                })
            }
        }
    }
}

/// True when `ins` is a pure, non-trapping, non-memory instruction safe to cross when coalescing loads on one base.
// local
fn xa_be_wasm_mchk_pure_p(ins: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    xa_be_wasm_str_case(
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
        ))(true),
        else_(None)
    )
}

/// Look ahead across consecutive pure ops and loads on the same base `bnm` to compute coalescable `[lo, hi)`.
// local
fn xa_be_wasm_mchk_span_ahead(insts: Val, j: Val, n: Val, bnm: Val, lo: Val, hi: Val, cnt: Val, valtbl: Val, aff: Val) -> Val {
    if (j >= n) {
        if ((cnt >= 2) && ((hi - lo) <= 4096)) {
            cons(lo, (hi - lo))
        } else {
            None
        }
    } else {
        let ins = xa_air_v_inst_at(insts, j);
        let acc = xa_be_wasm_mchk_access(ins, valtbl, aff);
        if ((!acc.is_none()) && al_truthy(&(nth(3, acc))) && (nth(0, acc) == bnm)) {
            let k = nth(1, acc);
            let e = (k + nth(2, acc));
            let nlo = (if (k < lo) { k } else { lo });
            let nhi = (if (e > hi) { e } else { hi });
            if ((nhi - nlo) <= 4096) {
                xa_be_wasm_mchk_span_ahead(insts, al_wrap((j + 1)), n, bnm, nlo, nhi, al_wrap((cnt + 1)), valtbl, aff)
            } else if (cnt >= 2) {
                cons(lo, (hi - lo))
            } else {
                None
            }
        } else if al_truthy(&(xa_be_wasm_mchk_pure_p(ins))) {
            xa_be_wasm_mchk_span_ahead(insts, al_wrap((j + 1)), n, bnm, lo, hi, cnt, valtbl, aff)
        } else {
            if ((cnt >= 2) && ((hi - lo) <= 4096)) {
                cons(lo, (hi - lo))
            } else {
                None
            }
        }
    }
}

/// Scan instructions `ii..n-1` of block `bi` recording redundant checks (`skip`) and coalesced spans (`spans`).
// local
fn xa_be_wasm_mchk_insts(insts: Val, ii: Val, n: Val, bi: Val, cur: Val, skip: Val, spans: Val, ng: Val, valtbl: Val, aff: Val) -> Val {
    if (ii >= n) {
        vec![cur, skip, spans]
    } else {
        let ins = xa_air_v_inst_at(insts, ii);
        if al_truthy(&(xa_be_wasm_safepoint_p(ins, ng))) {
            xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, xa_be_wasm_mchk_alloc_seed(ins), skip, spans, ng, valtbl, aff)
        } else {
            let acc = xa_be_wasm_mchk_access(ins, valtbl, aff);
            if acc.is_none() {
                xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, cur, skip, spans, ng, valtbl, aff)
            } else {
                let bnm = nth(0, acc);
                let k = nth(1, acc);
                let w = nth(2, acc);
                let is_ld = nth(3, acc);
                let k0 = nth(4, acc);
                let om = cur.get(bnm);
                let key = al_wrap((al_wrap((bi * 4294967296)) + ii));
                if (!skip.get(key).is_none()) {
                    xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, xa_be_wasm_mchk_add(cur, bnm, k, w), skip, spans, ng, valtbl, aff)
                } else if ((!om.is_none()) && al_truthy(&(xa_be_wasm_mchk_covered_p(map_keys(om), om, k, w)))) {
                    xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, cur, map_put(skip, key, true), spans, ng, valtbl, aff)
                } else {
                    let sp = if al_truthy(&(is_ld)) {
                        xa_be_wasm_mchk_span_ahead(insts, al_wrap((ii + 1)), n, bnm, k, (k + w), 1, valtbl, aff)
                    } else {
                        None
                    };
                    if ((!sp.is_none()) && (tail(sp) > w)) {
                        let kmin = (k0 + (head(sp) - k));
                        xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, xa_be_wasm_mchk_add(cur, bnm, head(sp), tail(sp)), skip, map_put(spans, key, cons(kmin, tail(sp))), ng, valtbl, aff)
                    } else {
                        xa_be_wasm_mchk_insts(insts, al_wrap((ii + 1)), n, bi, xa_be_wasm_mchk_add(cur, bnm, k, w), skip, spans, ng, valtbl, aff)
                    }
                }
            }
        }
    }
}

/// Run forward bounds-check elimination and intra-block load-span coalescing across blocks `bi..nb-1`.
// local
fn xa_be_wasm_mchk_blks(blks: Val, bi: Val, nb: Val, preds: Val, lend: Val, outs: Val, skip: Val, spans: Val, ng: Val, valtbl: Val, aff: Val) -> Val {
    if (bi >= nb) {
        cons(skip, spans)
    } else {
        let in_m = if ((bi == 0) || (!lend.get(bi).is_none())) {
            HashMap::new()
        } else {
            xa_be_wasm_mchk_meet(preds.get(bi), bi, outs, None, HashMap::new())
        };
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        let r = xa_be_wasm_mchk_insts(insts, 0, xa_air_v_ninsts(insts), bi, in_m, skip, spans, ng, valtbl, aff);
        xa_be_wasm_mchk_blks(blks, al_wrap((bi + 1)), nb, preds, lend, map_put(outs, bi, nth(0, r)), nth(1, r), nth(2, r), ng, valtbl, aff)
    }
}

/// Scan instructions in `H..E` checking zero safepoints/growth, recording defined vars, stores, and trapping ops.
// local
fn xa_be_wasm_lh_scan_insts(insts: Val, ii: Val, n: Val, ng: Val, defs: Val, has_st: Val, has_trap: Val) -> Val {
    if (ii >= n) {
        vec![true, defs, has_st, has_trap]
    } else {
        let ins = xa_air_v_inst_at(insts, ii);
        let op = xa_air_inst_op(ins).to_string();
        if (al_truthy(&(xa_be_wasm_safepoint_p(ins, ng))) || al_truthy(&(xa_be_wasm_may_grow_p(ins, ng)))) {
            vec![None, defs, has_st, has_trap]
        } else {
            let call_p = ((op == "call") || ((op == "call.u") || (op == "call.rt")));
            let st2 = if al_truthy(&(has_st)) {
                has_st
            } else {
                if al_truthy(&(call_p)) {
                    call_p
                } else {
                    (
                        (op == "l.store") ||
                        (
                            (op == "l.store.rel") ||
                            (
                                (op == "l.store.sc") ||
                                (
                                    (op == "l.store.vol") ||
                                    (
                                        (op == "l.storex") ||
                                        (
                                            (op == "v.store") ||
                                            (
                                                (op == "l.tc.store") ||
                                                (
                                                    (op == "l.memcpy") ||
                                                    (
                                                        (op == "l.memset") ||
                                                        (
                                                            (op == "l.cas") ||
                                                            ((op == "l.xchg") || ((op == "l.xadd") || ((op == "l.hp.set") || (op == "l.hl.set"))))
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                }
            };
            let tr2 = if al_truthy(&(has_trap)) {
                has_trap
            } else {
                if al_truthy(&(call_p)) {
                    call_p
                } else {
                    ((op == "l.sdiv") || ((op == "l.srem") || ((op == "l.udiv") || (op == "l.urem"))))
                }
            };
            let defs2 = xa_be_wasm_lh_add_params(xa_air_inst_dsts(ins), defs);
            xa_be_wasm_lh_scan_insts(insts, al_wrap((ii + 1)), n, ng, defs2, st2, tr2)
        }
    }
}

/// True when terminator `tm` has no hidden back-edges (`jump`/`br`/`ret`/`tailcall`/`trap`/`unreachable`).
// local
fn xa_be_wasm_lh_term_safe_p(tm: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        let op = xa_air_term_op(tm).to_string();
        (
            (op == "jump") ||
            (
                (op == "br") ||
                ((op == "ret") || ((op == "tailcall") || ((op == "trap") || (op == "unreachable"))))
            )
        )
    }
}

/// Scan blocks `bi..le` for purity/no-grow, collecting `(list ok defs has-st has-early has-trap ninsts)`.
// local
fn xa_be_wasm_lh_scan_blks(blks: Val, bi: Val, lh: Val, le: Val, bidx: Val, ng: Val, defs: Val, has_st: Val, has_early: Val, has_trap: Val, ninsts: Val) -> Val {
    if (bi > le) {
        vec![true, defs, has_st, has_early, has_trap, ninsts]
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let ni = xa_air_v_ninsts(insts);
        let defs0 = (if (bi == lh) { defs } else { xa_be_wasm_lh_add_params(xa_air_blk_params(b), defs) });
        let ir = xa_be_wasm_lh_scan_insts(insts, 0, ni, ng, defs0, has_st, has_trap);
        if (!(al_truthy(&(nth(0, ir))))) {
            vec![None, defs, has_st, has_early, has_trap, ninsts]
        } else {
            let tm = xa_air_blk_term(b);
            let safe_tm = (if (bi == lh) { true } else { xa_be_wasm_lh_term_safe_p(tm) });
            if (!al_truthy(&(safe_tm))) {
                vec![None, defs, has_st, has_early, has_trap, ninsts]
            } else {
                let early2 = if al_truthy(&(has_early)) {
                    has_early
                } else {
                    ((!(bi == lh)) && (!(al_truthy(&(xa_be_wasm_lh_term_in_loop_p(tm, lh, le, bidx))))))
                };
                xa_be_wasm_lh_scan_blks(blks, al_wrap((bi + 1)), lh, le, bidx, ng, nth(1, ir), nth(2, ir), early2, nth(3, ir), al_wrap((ninsts + ni)))
            }
        }
    }
}

/// Add destination/parameter names `ps` to defined-in-loop map `defs`.
pub fn xa_be_wasm_lh_add_params(ps: Val, defs: Val) -> Val {
    if ps.is_none() {
        defs
    } else {
        xa_be_wasm_lh_add_params(tail(ps), map_put(defs, xa_air_v_dst_name(head(ps)).to_string(), true))
    }
}

/// Extract the list of target operands from a `jump` or `br` terminator `tm`, or `nil`.
// local
fn xa_be_wasm_lh_term_tgts(tm: Val) -> Val {
    if tm.is_none() {
        None
    } else {
        let op = xa_air_term_op(tm).to_string();
        let args = xa_air_term_args(tm);
        if (op == "jump") {
            vec![nth(0, args)]
        } else if (op == "br") {
            vec![nth(1, args), nth(2, args)]
        } else {
            None
        }
    }
}

/// True when terminator `tm` only branches/jumps to blocks within `[lh, le]` (no `ret`/`trap`/`tailcall`/external exit).
// local
fn xa_be_wasm_lh_term_in_loop_p(tm: Val, lh: Val, le: Val, bidx: Val) -> Val {
    let ts = xa_be_wasm_lh_term_tgts(tm);
    if ts.is_none() {
        None
    } else {
        xa_be_wasm_lh_tgts_in_p(ts, lh, le, bidx)
    }
}

/// True when every target label in `ts` resolves to a block index in `[lh, le]`.
// local
fn xa_be_wasm_lh_tgts_in_p(ts: Val, lh: Val, le: Val, bidx: Val) -> Val {
    if ts.is_none() {
        true
    } else {
        let ti = bidx.get(xa_air_v_op_arg1(head(ts)).to_string());
        if ((!ti.is_none()) && (ti >= lh) && (ti <= le)) {
            xa_be_wasm_lh_tgts_in_p(tail(ts), lh, le, bidx)
        } else {
            None
        }
    }
}

/// Find index of block parameter named `nm` in `ps`, or -1.
// local
fn xa_be_wasm_lh_param_idx(ps: Val, nm: Val, i: Val) -> Val {
    if ps.is_none() {
        -1
    } else if (xa_air_v_dst_name(head(ps)).to_string() == nm) {
        i
    } else {
        xa_be_wasm_lh_param_idx(tail(ps), nm, al_wrap((i + 1)))
    }
}

/// Find instruction defining `nm` in `insts`, or `nil`.
// local
fn xa_be_wasm_lh_find_def(insts: Val, ii: Val, n: Val, nm: Val) -> Val {
    if (ii >= n) {
        None
    } else {
        let ins = xa_air_v_inst_at(insts, ii);
        let ds = xa_air_inst_dsts(ins);
        if (pairp(ds) && (xa_air_v_dst_name(head(ds)).to_string() == nm)) {
            ins
        } else {
            xa_be_wasm_lh_find_def(insts, al_wrap((ii + 1)), n, nm)
        }
    }
}

/// True when `st` is a supported power-of-two positive loop induction step (`1`, `8`, `16`, or `32`).
// local
fn xa_be_wasm_lh_step_ok_p(st: Val) -> Val {
    ((st == 1) || ((st == 8) || ((st == 16) || (st == 32))))
}

/// Record `(l.sar x (i 3))` affine untagging in `sar3` (`dst -> (cons root-nm delta-untagged)`).
// local
fn xa_be_wasm_lh_sar3_inst(ins: Val, aff: Val, sar3: Val) -> Val {
    if (!(xa_air_inst_op(ins).to_string() == "l.sar")) {
        sar3
    } else {
        let ds = xa_air_inst_dsts(ins);
        let args = xa_air_inst_args(ins);
        if (!(pairp(ds) &&
            tail(ds).is_none() &&
            al_truthy(&(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(head(ds))))) &&
            pairp(args) &&
            pairp(tail(args)))) {
            sar3
        } else {
            let a0 = nth(0, args);
            let a1 = nth(1, args);
            if (!(al_eq(xa_air_v_op_tag(a0), sym("var")) &&
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) &&
                (xa_air_v_op_arg1(a1) == 3))) {
                sar3
            } else {
                let dn = xa_air_v_dst_name(head(ds)).to_string();
                let vn = xa_air_v_op_arg1(a0).to_string();
                let p = aff.get(vn);
                if p.is_none() {
                    map_put(sar3, dn, cons(vn, 0))
                } else if ((al_div(tail(p), 8) * 8) == tail(p)) {
                    map_put(sar3, dn, cons(head(p), al_div(tail(p), 8)))
                } else {
                    sar3
                }
            }
        }
    }
}

/// Collect `(l.sar x (i 3))` untagging entries across instructions `ii..n-1` of a block.
// local
fn xa_be_wasm_lh_sar3_insts(insts: Val, ii: Val, n: Val, aff: Val, sar3: Val) -> Val {
    if (ii >= n) {
        sar3
    } else {
        xa_be_wasm_lh_sar3_insts(insts, al_wrap((ii + 1)), n, aff, xa_be_wasm_lh_sar3_inst(xa_air_v_inst_at(insts, ii), aff, sar3))
    }
}

/// Collect `(l.sar x (i 3))` untagging entries across blocks `bi..nb-1`.
// local
fn xa_be_wasm_lh_sar3_blks(blks: Val, bi: Val, nb: Val, aff: Val, sar3: Val) -> Val {
    if (bi >= nb) {
        sar3
    } else {
        let insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi));
        xa_be_wasm_lh_sar3_blks(blks, al_wrap((bi + 1)), nb, aff, xa_be_wasm_lh_sar3_insts(insts, 0, xa_air_v_ninsts(insts), aff, sar3))
    }
}

/// Keep only zero pre-shift delta `sar3` entries (sound for Mode 1 `lhoist` over all signed 64-bit `iv`).
pub fn xa_be_wasm_lh_sar3_zero(ks: Val, sar3: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        let v = sar3.get(k);
        xa_be_wasm_lh_sar3_zero(tail(ks), sar3, (if (pairp(v) && (tail(v) == 0)) { map_put(acc, k, v) } else { acc }))
    }
}

/// Check whether a single back-edge arg list `args` increments `iv-nm` (at `iv-pi`) by a uniform power-of-two step
/// (`1`, `8`, `16`, or `32`) and intersect `inv-map` to keep only loop-invariant header params.
// local
fn xa_be_wasm_lh_chk_edge(args: Val, iv_pi: Val, iv_nm: Val, hps: Val, aff: Val, inv_map: Val, want_step: Val) -> Val {
    if (iv_pi >= xa_list_len(args)) {
        None
    } else {
        let a = nth(iv_pi, args);
        if (!(al_eq(xa_air_v_op_tag(a), sym("var")))) {
            None
        } else {
            let ap = aff.get(xa_air_v_op_arg1(a).to_string());
            if ((!ap.is_none()) &&
                (head(ap) == iv_nm) &&
                al_truthy(&(xa_be_wasm_lh_step_ok_p(tail(ap)))) &&
                ((want_step == 0) || (tail(ap) == want_step))) {
                cons(tail(ap), xa_be_wasm_lh_keep_inv(hps, args, inv_map))
            } else {
                None
            }
        }
    }
}

/// Keep only header params in `inv-map` whose incoming back-edge arg is that exact same param var.
// local
fn xa_be_wasm_lh_keep_inv(hps: Val, args: Val, inv_map: Val) -> Val {
    if (hps.is_none() || args.is_none()) {
        inv_map
    } else {
        let pn = xa_air_v_dst_name(head(hps)).to_string();
        let a = head(args);
        let same = (al_eq(xa_air_v_op_tag(a), sym("var")) && (xa_air_v_op_arg1(a).to_string() == pn));
        xa_be_wasm_lh_keep_inv(tail(hps), tail(args), (if al_truthy(&(same)) { inv_map } else { map_put(inv_map, pn, None) }))
    }
}

/// Collect all back-edge arg lists targeting block label `hlbl` across blocks `bi..le` (chasing 1 trivial latch hop).
// local
fn xa_be_wasm_lh_back_args(blks: Val, bi: Val, le: Val, hlbl: Val, acc: Val) -> Val {
    if (bi > le) {
        acc
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let tm = xa_air_blk_term(b);
        xa_be_wasm_lh_back_args(blks, al_wrap((bi + 1)), le, hlbl, xa_be_wasm_lh_tgt_args(xa_be_wasm_lh_term_tgts(tm), hlbl, acc))
    }
}

/// Append arg lists of targets matching `hlbl`.
// local
fn xa_be_wasm_lh_tgt_args(ts: Val, hlbl: Val, acc: Val) -> Val {
    if ts.is_none() {
        acc
    } else {
        let t0 = head(ts);
        xa_be_wasm_lh_tgt_args(tail(ts), hlbl, (if (xa_air_v_op_arg1(t0).to_string() == hlbl) { cons(xa_air_v_op_arg2(t0), acc) } else { acc }))
    }
}

/// Resolve a trivial jump-only latch block (`0` insts, single `(jump hlbl ...)`) back 1 hop to its incoming edges.
// local
fn xa_be_wasm_lh_resolve_latch(blks: Val, lh: Val, le: Val, hlbl: Val, bidx: Val) -> Val {
    let direct = xa_be_wasm_lh_back_args(blks, lh, le, hlbl, None);
    if (!(pairp(direct) && tail(direct).is_none())) {
        direct
    } else {
        let latch = xa_be_wasm_lh_find_latch(blks, lh, le, hlbl);
        if latch.is_none() {
            direct
        } else {
            let lb = xa_air_v_blk_at(blks, latch);
            let lps = xa_air_blk_params(lb);
            let largs = head(direct);
            let inc = xa_be_wasm_lh_back_args(blks, lh, le, xa_air_blk_name(lb).to_string(), None);
            if inc.is_none() {
                direct
            } else {
                xa_be_wasm_lh_subst_edges(inc, lps, largs, None)
            }
        }
    }
}

/// Find a jump-only latch block in `[lh+1, le]` whose sole terminator is `(jump hlbl ...)`.
// local
fn xa_be_wasm_lh_find_latch(blks: Val, bi: Val, le: Val, hlbl: Val) -> Val {
    if (bi > le) {
        None
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let tm = xa_air_blk_term(b);
        if ((xa_air_v_ninsts(xa_air_blk_insts(b)) == 0) &&
            (!tm.is_none()) &&
            (xa_air_term_op(tm).to_string() == "jump") &&
            ((xa_air_v_op_arg1(nth(0, xa_air_term_args(tm)))).to_string() == hlbl)) {
            bi
        } else {
            xa_be_wasm_lh_find_latch(blks, al_wrap((bi + 1)), le, hlbl)
        }
    }
}

/// Substitute latch params `lps` with each incoming edge's args in `largs`.
// local
fn xa_be_wasm_lh_subst_edges(inc: Val, lps: Val, largs: Val, acc: Val) -> Val {
    if inc.is_none() {
        acc
    } else {
        let pm = xa_be_wasm_lh_zip_pm(lps, head(inc), HashMap::new());
        xa_be_wasm_lh_subst_edges(tail(inc), lps, largs, cons(xa_be_wasm_lh_subst_args(largs, pm, None), acc))
    }
}

/// Zip latch param names to incoming arg operands.
// local
fn xa_be_wasm_lh_zip_pm(ps: Val, xs: Val, m: Val) -> Val {
    if (ps.is_none() || xs.is_none()) {
        m
    } else {
        xa_be_wasm_lh_zip_pm(tail(ps), tail(xs), map_put(m, xa_air_v_dst_name(head(ps)).to_string(), head(xs)))
    }
}

/// Substitute latch param vars in `args` through `pm`.
// local
fn xa_be_wasm_lh_subst_args(args: Val, pm: Val, acc: Val) -> Val {
    if args.is_none() {
        reverse(acc)
    } else {
        let a = head(args);
        let rep = if al_eq(xa_air_v_op_tag(a), sym("var")) {
            pm.get(xa_air_v_op_arg1(a).to_string())
        } else {
            None
        };
        xa_be_wasm_lh_subst_args(tail(args), pm, cons((if rep.is_none() { a } else { rep }), acc))
    }
}

/// Validate all back-edges in `edges` for a uniform power-of-two positive `iv-nm` step, returning `(cons step inv-map)`.
// local
fn xa_be_wasm_lh_chk_edges(edges: Val, iv_pi: Val, iv_nm: Val, hps: Val, aff: Val, inv_map: Val, want_step: Val) -> Val {
    if edges.is_none() {
        if (want_step == 0) {
            None
        } else {
            cons(want_step, inv_map)
        }
    } else {
        let r = xa_be_wasm_lh_chk_edge(head(edges), iv_pi, iv_nm, hps, aff, inv_map, want_step);
        if r.is_none() {
            None
        } else {
            xa_be_wasm_lh_chk_edges(tail(edges), iv_pi, iv_nm, hps, aff, tail(r), head(r))
        }
    }
}

/// True when variable `nm` is loop-invariant in `H..E` (either invariant header param or defined outside `H..E`).
pub fn xa_be_wasm_lh_inv_p(nm: Val, defs: Val, hpm: Val, inv_map: Val) -> Val {
    if (!hpm.get(nm).is_none()) {
        (!inv_map.get(nm).is_none())
    } else {
        defs.get(nm).is_none()
    }
}

/// Match index var `inm` against loop counter `iv-nm` either directly (`sh = 0`) or via `(l.sar iv 3)` (`sh = 3`).
pub fn xa_be_wasm_lh_match_idx(inm: Val, sc: Val, off_val: Val, iv_nm: Val, aff: Val, sar3: Val) -> Val {
    let nm = xa_be_wasm_mchk_norm_idx(inm, sc, off_val, aff);
    if (head(nm) == iv_nm) {
        cons(0, tail(nm))
    } else {
        let ap0 = aff.get(inm);
        let u = (if ap0.is_none() { inm } else { head(ap0) });
        let du = (if ap0.is_none() { 0 } else { tail(ap0) });
        let sp = sar3.get(u);
        if ((!sp.is_none()) && (head(sp) == iv_nm)) {
            cons(3, (off_val + ((tail(sp) + du) * sc)))
        } else {
            None
        }
    }
}

/// Follow unconditional strictly-forward `(jump nxt ...)` chain from `cur` inside `[lh+1, le]` collecting hoistable accesses.
pub fn xa_be_wasm_lh_collect_chain(blks: Val, cur: Val, lh: Val, le: Val, bidx: Val, iv_nm: Val, defs: Val, hpm: Val, inv_map: Val, valtbl: Val, aff: Val, sar3: Val, vp_pos: Val, cands: Val) -> Val {
    let b = xa_air_v_blk_at(blks, cur);
    let insts = xa_air_blk_insts(b);
    let c2 = xa_be_wasm_lh_collect_insts(insts, 0, xa_air_v_ninsts(insts), cur, true, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands);
    let tm = xa_air_blk_term(b);
    if ((!tm.is_none()) && (xa_air_term_op(tm).to_string() == "jump")) {
        let nxt = bidx.get((xa_air_v_op_arg1(nth(0, xa_air_term_args(tm)))).to_string());
        if ((!nxt.is_none()) && (nxt > cur) && (nxt <= le)) {
            xa_be_wasm_lh_collect_chain(blks, nxt, lh, le, bidx, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, c2)
        } else {
            c2
        }
    } else {
        c2
    }
}

/// Scan instructions `ii..n-1` of block `bi` collecting hoistable `(base, iv-nm, scale, sh)` indexed & 32B-`vpair` accesses.
pub fn xa_be_wasm_lh_collect_insts(insts: Val, ii: Val, n: Val, bi: Val, is_body: Val, iv_nm: Val, defs: Val, hpm: Val, inv_map: Val, valtbl: Val, aff: Val, sar3: Val, vp_pos: Val, cands: Val) -> Val {
    if (ii >= n) {
        cands
    } else {
        let ins = xa_air_v_inst_at(insts, ii);
        let op = xa_air_inst_op(ins).to_string();
        if ((op == "v.load") || (op == "v.store")) {
            let vc = xa_be_wasm_lh_match_vpair(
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
            );
            if (!vc.is_none()) {
                xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 2)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, vc)
            } else {
                let vc1 = xa_be_wasm_lh_match_v128(ins, ii, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, cands);
                xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, (if vc1.is_none() { cands } else { vc1 }))
            }
        } else if (!((op == "l.loadx") || (op == "l.storex"))) {
            xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands)
        } else {
            let args = xa_air_inst_args(ins);
            let ty = xa_be_wasm_imm_type(args);
            let rest = (if ty.is_none() { args } else { tail(args) });
            let bop = nth(0, rest);
            let iop = nth(1, rest);
            let sop = nth(2, rest);
            let rn = xa_list_len(rest);
            let off = (if ((op == "l.loadx") && (rn >= 4)) { nth(3, rest) } else { (if ((op == "l.storex") && (rn >= 5)) { nth(3, rest) } else { vec![sym("imm-i"), 0] }) });
            let mty = if ty.is_none() {
                if (op == "l.loadx") {
                    xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))))
                } else {
                    xa_be_wasm_tyname(xa_air_v_op_type(nth(al_wrap((rn - 1)), rest), valtbl))
                }
            } else {
                ty
            };
            if (!(al_eq(xa_air_v_op_tag(bop), sym("var")) &&
                al_eq(xa_air_v_op_tag(iop), sym("var")) &&
                al_eq(xa_air_v_op_tag(sop), sym("imm-i")) &&
                al_eq(xa_air_v_op_tag(off), sym("imm-i")))) {
                xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands)
            } else {
                let bsym = xa_air_v_op_arg1(bop);
                let bnm = bsym.to_string();
                let sc = xa_air_v_op_arg1(sop);
                let mt = if ((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8)) {
                    xa_be_wasm_lh_match_idx(xa_air_v_op_arg1(iop).to_string(), sc, xa_air_v_op_arg1(off), iv_nm, aff, sar3)
                } else {
                    None
                };
                if ((!mt.is_none()) && al_truthy(&(xa_be_wasm_lh_inv_p(bnm, defs, hpm, inv_map)))) {
                    let sh = head(mt);
                    let k = tail(mt);
                    let e = (k + xa_be_wasm_mem_width(mty));
                    let ck = concat(bnm, concat(bytes_byte(0), concat(sc.to_string(), concat(":", sh.to_string()))));
                    let prev = cands.get(ck);
                    let key = al_wrap((al_wrap((bi * 4294967296)) + ii));
                    let ent = if prev.is_none() {
                        vec![bsym, sc, sh, k, e, vec![key], is_body, None]
                    } else {
                        vec![
                            bsym,
                            sc,
                            sh,
                            (if (k < nth(3, prev)) { k } else { nth(3, prev) }),
                            (if (e > nth(4, prev)) { e } else { nth(4, prev) }),
                            cons(key, nth(5, prev)),
                            al_or(nth(6, prev), || is_body),
                            nth(7, prev)
                        ]
                    };
                    xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, map_put(cands, ck, ent))
                } else {
                    xa_be_wasm_lh_collect_insts(insts, al_wrap((ii + 1)), n, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, vp_pos, cands)
                }
            }
        }
    }
}

/// Mark all instruction keys in `ks` in `skip`.
pub fn xa_be_wasm_lh_mark_skip(ks: Val, skip: Val) -> Val {
    if ks.is_none() {
        skip
    } else {
        xa_be_wasm_lh_mark_skip(tail(ks), map_put(skip, head(ks), true))
    }
}

/// Analyze one certified loop `lh..le` for Mode 1 or Mode 2 bounds-check hoisting, returning `(list skip vp-skip lhoist ghoist)`.
// local
fn xa_be_wasm_lh_one_loop(blks: Val, lh: Val, le: Val, all_hs: Val, bidx: Val, ng: Val, valtbl: Val, aff: Val, sar3: Val, vp_pos: Val, skip: Val, vp_skip: Val, lhoist: Val, ghoist: Val) -> Val {
    let hb = xa_air_v_blk_at(blks, lh);
    let tm = xa_air_blk_term(hb);
    let unch = vec![skip, vp_skip, lhoist, ghoist];
    if (tm.is_none() || (!(xa_air_term_op(tm).to_string() == "br"))) {
        unch
    } else {
        let targs = xa_air_term_args(tm);
        let ti0 = bidx.get((xa_air_v_op_arg1(nth(1, targs))).to_string());
        let ti1 = bidx.get((xa_air_v_op_arg1(nth(2, targs))).to_string());
        let exit0 = ((!ti0.is_none()) && ((ti0 < lh) || (ti0 > le)));
        let exit1 = ((!ti1.is_none()) && ((ti1 < lh) || (ti1 > le)));
        let in0 = ((!ti0.is_none()) && ((ti0 > lh) && (ti0 <= le)));
        let in1 = ((!ti1.is_none()) && ((ti1 > lh) && (ti1 <= le)));
        let exit_true = (if al_truthy(&(exit0)) { in1 } else { None });
        let body_true = (if al_truthy(&(exit1)) { in0 } else { None });
        let body_bi = (if al_truthy(&(exit_true)) { ti1 } else { (if al_truthy(&(body_true)) { ti0 } else { -1 }) });
        if (body_bi < 0) {
            unch
        } else {
            let hinsts = xa_air_blk_insts(hb);
            let ca = head(xa_air_term_args(tm));
            let cins = if ((!ca.is_none()) && al_eq(xa_air_v_op_tag(ca), sym("var"))) {
                xa_be_wasm_lh_find_def(hinsts, 0, xa_air_v_ninsts(hinsts), xa_air_v_op_arg1(ca).to_string())
            } else {
                None
            };
            let cop = (if cins.is_none() { "" } else { xa_air_inst_op(cins).to_string() });
            let lt_p = al_or(
                (if al_truthy(&(exit_true)) { (cop == "l.ge") } else { None }),
                || (if al_truthy(&(body_true)) { (cop == "l.lt") } else { None })
            );
            let le_p = al_or(
                (if al_truthy(&(exit_true)) { (cop == "l.gt") } else { None }),
                || (if al_truthy(&(body_true)) { (cop == "l.le") } else { None })
            );
            if (!(al_truthy(&(lt_p)) || al_truthy(&(le_p)))) {
                unch
            } else {
                let cargs = xa_air_inst_args(cins);
                let lhs = nth(0, cargs);
                let lim_op = nth(1, cargs);
                let iv_ap = if al_eq(xa_air_v_op_tag(lhs), sym("var")) {
                    xa_be_wasm_mchk_norm_idx(xa_air_v_op_arg1(lhs).to_string(), 1, 0, aff)
                } else {
                    None
                };
                let hps = xa_air_blk_params(hb);
                let iv_nm = (if ((!iv_ap.is_none()) && (tail(iv_ap) == 0)) { head(iv_ap) } else { None });
                let iv_pi = (if iv_nm.is_none() { -1 } else { xa_be_wasm_lh_param_idx(hps, iv_nm, 0) });
                if ((iv_pi < 0) || (!(al_truthy(&(xa_be_wasm_vlh_i64_ty_p(xa_air_v_dst_type(nth(iv_pi, hps)))))))) {
                    unch
                } else {
                    let sc = xa_be_wasm_lh_scan_blks(blks, lh, lh, le, bidx, ng, HashMap::new(), None, None, None, 0);
                    let is_wfh = xa_air_v_has_attr_p(xa_air_blk_attrs(hb), "lv-wfh");
                    if (!(al_truthy(&(nth(0, sc))))) {
                        unch
                    } else {
                        let defs = nth(1, sc);
                        let hpm = xa_be_wasm_lh_add_params(hps, HashMap::new());
                        let edges = xa_be_wasm_lh_resolve_latch(blks, lh, le, xa_air_blk_name(hb).to_string(), bidx);
                        let er = if edges.is_none() {
                            None
                        } else {
                            xa_be_wasm_lh_chk_edges(edges, iv_pi, iv_nm, hps, aff, hpm, 0)
                        };
                        let step = (if er.is_none() { 0 } else { head(er) });
                        let inv_map = (if er.is_none() { None } else { tail(er) });
                        let lim_norm = if ((!inv_map.is_none()) && al_eq(xa_air_v_op_tag(lim_op), sym("var"))) {
                            {
                                let lnm = xa_air_v_op_arg1(lim_op).to_string();
                                let lap = aff.get(lnm);
                                if ((!lap.is_none()) &&
                                    (tail(lap) == 0) &&
                                    al_truthy(&(xa_be_wasm_lh_inv_p(head(lap), defs, hpm, inv_map)))) {
                                    let nm = head(lap);
                                    if (!valtbl.get(nm).is_none()) {
                                        vec![sym("var"), nm]
                                    } else if (!valtbl.get(string_to_symbol(nm)).is_none()) {
                                        vec![sym("var"), string_to_symbol(nm)]
                                    } else {
                                        lim_op
                                    }
                                } else {
                                    lim_op
                                }
                            }
                        } else {
                            lim_op
                        };
                        let lim_ok = if (!inv_map.is_none()) {
                            al_or(
                                if al_eq(xa_air_v_op_tag(lim_norm), sym("imm-i")) {
                                    if al_truthy(&(if al_truthy(&(le_p)) {
                                            (xa_air_v_op_arg1(lim_norm) >= -34359738368)
                                        } else {
                                            (xa_air_v_op_arg1(lim_norm) > -34359738368)
                                        })) {
                                        (xa_air_v_op_arg1(lim_norm) <= 34359738368)
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                },
                                || if al_eq(xa_air_v_op_tag(lim_norm), sym("var")) {
                                    if al_truthy(&(xa_be_wasm_vlh_i64_ty_p(xa_air_v_op_type(lim_norm, valtbl)))) {
                                        xa_be_wasm_lh_inv_p(xa_air_v_op_arg1(lim_norm).to_string(), defs, hpm, inv_map)
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            )
                        } else {
                            None
                        };
                        if (!al_truthy(&(lim_ok))) {
                            unch
                        } else {
                            let iv_sym = xa_air_v_dst_name(nth(iv_pi, hps));
                            let trap_ok = if (!(al_truthy(&(nth(3, sc))))) {
                                if (!(al_truthy(&(nth(4, sc))))) {
                                    (if al_truthy(&(is_wfh)) { is_wfh } else { (!(al_truthy(&(nth(2, sc))))) })
                                } else {
                                    None
                                }
                            } else {
                                None
                            };
                            xa_be_wasm_lh_plan_loop(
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
                        }
                    }
                }
            }
        }
    }
}

/// Run loop-invariant indexed bounds-check hoisting across all loops in `lend`.
// local
fn xa_be_wasm_lh_all_loops(hs: Val, all_hs: Val, blks: Val, lend: Val, bidx: Val, ng: Val, valtbl: Val, aff: Val, sar3: Val, vp_pos: Val, skip: Val, vp_skip: Val, lhoist: Val, ghoist: Val) -> Val {
    if hs.is_none() {
        vec![skip, vp_skip, lhoist, ghoist]
    } else {
        let lh = head(hs);
        let r = xa_be_wasm_lh_one_loop(blks, lh, lend.get(lh), all_hs, bidx, ng, valtbl, aff, sar3, vp_pos, skip, vp_skip, lhoist, ghoist);
        xa_be_wasm_lh_all_loops(tail(hs), all_hs, blks, lend, bidx, ng, valtbl, aff, sar3, vp_pos, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
    }
}

/// Map block name strings to block indices `0..nb-1`.
// local
fn xa_be_wasm_lh_bidx(blks: Val, bi: Val, nb: Val, m: Val) -> Val {
    if (bi >= nb) {
        m
    } else {
        xa_be_wasm_lh_bidx(blks, al_wrap((bi + 1)), nb, map_put(m, (xa_air_blk_name(xa_air_v_blk_at(blks, bi))).to_string(), bi))
    }
}

/// Apply optional arithmetic shift right by 3 (`sh = 3`) and power-of-two stride `sc` (`1`, `2`, `4`, or `8`) to `i64`.
pub fn xa_be_wasm_lhoist_scale(sc: Val, sh: Val, acc: Val) -> Val {
    let a0 = (if (sh == 3) { xa_obj_wasm_op(135, xa_obj_wasm_i64_const(3, acc)) } else { acc });
    if (sc == 1) {
        a0
    } else if (sc == 2) {
        xa_obj_wasm_op(134, xa_obj_wasm_i64_const(1, a0))
    } else if (sc == 4) {
        xa_obj_wasm_op(134, xa_obj_wasm_i64_const(2, a0))
    } else {
        xa_obj_wasm_op(134, xa_obj_wasm_i64_const(3, a0))
    }
}

/// Push exact last loop-counter value `iv_max` (`hi - ((hi - iv_0) & (step - 1))`, where `hi = lim` if `le-p` else `lim - 1`).
pub fn xa_be_wasm_lhoist_push_ivmax(iv_op: Val, lim_op: Val, step: Val, le_p: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_op(lim_op, 126, None, fx, mc, acc);
    let a0 = if al_truthy(&(le_p)) {
        head(r0)
    } else {
        xa_obj_wasm_op(125, xa_obj_wasm_i64_const(1, head(r0)))
    };
    if (step == 1) {
        cons(a0, tail(r0))
    } else {
        let r1 = xa_be_wasm_op(lim_op, 126, None, fx, tail(r0), a0);
        let a1 = if al_truthy(&(le_p)) {
            head(r1)
        } else {
            xa_obj_wasm_op(125, xa_obj_wasm_i64_const(1, head(r1)))
        };
        let r2 = xa_be_wasm_op(iv_op, 126, None, fx, tail(r1), a1);
        let a2 = {
            let __th_1 = head(r2);
            let __th_2 = xa_obj_wasm_op(125, __th_1);
            let __th_3 = xa_obj_wasm_i64_const((step - 1), __th_2);
            let __th_4 = xa_obj_wasm_op(131, __th_3);
            xa_obj_wasm_op(125, __th_4)
        };
        cons(a2, tail(r2))
    }
}

/// Emit one hoisted pre-loop bounds check for `(list base-sym iv-sym lim-op sc sh step lo hi le-p)` before `loop`.
// local
fn xa_be_wasm_lhoist_emit_one(ent: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let base_op = vec![sym("var"), nth(0, ent)];
    let iv_op = vec![sym("var"), nth(1, ent)];
    let lim_op = nth(2, ent);
    let sc = nth(3, ent);
    let sh = nth(4, ent);
    let step = nth(5, ent);
    let lo = nth(6, ent);
    let hi = nth(7, ent);
    let le_p = nth(8, ent);
    let span = (hi - lo);
    let tb = fx.get("tb");
    let r0 = xa_be_wasm_op(iv_op, 126, None, fx, mc, acc);
    let r1 = xa_be_wasm_op(lim_op, 126, None, fx, tail(r0), head(r0));
    let a1 = xa_obj_wasm_if(64, xa_obj_wasm_op((if al_truthy(&(le_p)) { 87 } else { 83 }), head(r1)));
    let rmx = xa_be_wasm_lhoist_push_ivmax(iv_op, lim_op, step, le_p, fx, tail(r1), a1);
    let amx = xa_obj_wasm_local_tee(tb, head(rmx));
    let r2 = xa_be_wasm_op(iv_op, 126, None, fx, tail(rmx), amx);
    let a2 = {
        let __th_1 = head(r2);
        let __th_2 = xa_obj_wasm_op(125, __th_1);
        let __th_3 = xa_obj_wasm_i64_const(34359738368, __th_2);
        let __th_4 = xa_obj_wasm_op(86, __th_3);
        let __th_5 = xa_be_wasm_oob_br(__th_4);
        let __th_6 = xa_obj_wasm_local_get(tb, __th_5);
        let __th_7 = xa_obj_wasm_i64_const((9223372036854775807 - step), __th_6);
        let __th_8 = xa_obj_wasm_op(85, __th_7);
        xa_be_wasm_oob_br(__th_8)
    };
    let r4a = xa_be_wasm_op(base_op, 126, None, fx, tail(r2), a2);
    let r4b = xa_be_wasm_op(iv_op, 126, None, fx, tail(r4a), head(r4a));
    let a4 = {
        let __th_1 = xa_be_wasm_lhoist_scale(sc, sh, head(r4b));
        let __th_2 = xa_obj_wasm_op(124, __th_1);
        let __th_3 = xa_obj_wasm_i64_const((lo - 4096), __th_2);
        let __th_4 = xa_obj_wasm_op(124, __th_3);
        let __th_5 = xa_be_wasm_chk_limit_fx(span, fx, __th_4);
        xa_be_wasm_oob_br(__th_5)
    };
    let r5 = xa_be_wasm_op(base_op, 126, None, fx, tail(r4b), a4);
    let a6 = {
        let __th_1 = xa_be_wasm_lhoist_scale(sc, sh, xa_obj_wasm_local_get(tb, head(r5)));
        let __th_2 = xa_obj_wasm_op(124, __th_1);
        let __th_3 = xa_obj_wasm_i64_const((lo - 4096), __th_2);
        let __th_4 = xa_obj_wasm_op(124, __th_3);
        let __th_5 = xa_be_wasm_chk_limit_fx(span, fx, __th_4);
        let __th_6 = xa_be_wasm_oob_br(__th_5);
        xa_obj_wasm_end(__th_6)
    };
    cons(a6, tail(r5))
}

/// Emit all hoisted pre-loop bounds checks in `hlst` before entering `loop`.
// local
fn xa_be_wasm_lhoist_emit_list(hlst: Val, fx: Val, mc: Val, acc: Val) -> Val {
    if hlst.is_none() {
        cons(acc, mc)
    } else {
        let r = xa_be_wasm_lhoist_emit_one(head(hlst), fx, mc, acc);
        xa_be_wasm_lhoist_emit_list(tail(hlst), fx, tail(r), head(r))
    }
}

/// Build `(cons skip-chk span-chk)` bounds-check plan (with affine index coalescing and loop hoisting) for a function.
pub fn xa_be_wasm_mchk_plan(blks: Val, infos: Val, nb: Val, scfg: Val, ng: Val, valtbl: Val, vp_pos: Val) -> Val {
    let preds = xa_be_wasm_ssync_preds(infos, 0, nb, HashMap::new());
    let lend = (if scfg.is_none() { HashMap::new() } else { nth(1, scfg) });
    let lhs = (if (scfg.is_none() || (lend.len() == 0)) { None } else { map_keys(lend) });
    let aff = xa_be_wasm_mchk_aff_blks(blks, 0, nb, HashMap::new());
    let sar3 = if lhs.is_none() {
        HashMap::new()
    } else {
        xa_be_wasm_lh_sar3_blks(blks, 0, nb, aff, HashMap::new())
    };
    let lh_r = if lhs.is_none() {
        vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]
    } else {
        xa_be_wasm_lh_all_loops(lhs, lhs, blks, lend, xa_be_wasm_lh_bidx(blks, 0, nb, HashMap::new()), ng, valtbl, aff, sar3, vp_pos, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
    };
    let res = xa_be_wasm_mchk_blks(blks, 0, nb, preds, lend, HashMap::new(), nth(0, lh_r), HashMap::new(), ng, valtbl, aff);
    let vlh = xa_be_wasm_vlh_plan(blks, nb, scfg, ng, valtbl, aff);
    let sp0 = tail(res);
    let sp1 = (if ((nth(1, lh_r)).len() > 0) { map_put(sp0, "vp-skip", nth(1, lh_r)) } else { sp0 });
    let sp2 = (if ((nth(2, lh_r)).len() > 0) { map_put(sp1, "lhoist", nth(2, lh_r)) } else { sp1 });
    let sp3 = (if ((nth(3, lh_r)).len() > 0) { map_put(sp2, "ghoist", nth(3, lh_r)) } else { sp2 });
    let sp4 = (if (vlh.len() > 0) { map_put(sp3, "vlh", vlh) } else { sp3 });
    let sp5 = (if (aff.len() > 0) { map_put(sp4, "aff", aff) } else { sp4 });
    cons(head(res), sp5)
}

/// True when the current block should emit inline biased bounds checks rather than outlined `__wasm_chk*`/`ld64` calls.
pub fn xa_be_wasm_inline_mem_p(bi: Val, fx: Val, mc: Val) -> Val {
    if (!(al_truthy(&(xa_be_wasm_o(mc, "compact"))))) {
        if (!al_truthy(&(fx.get("rt-p")))) {
            al_or(
                {
                    let ilb = fx.get("in-loop-blks");
                    ((!ilb.is_none()) && (!ilb.get(bi).is_none()))
                },
                || if al_truthy(&(fx.get("use-tlim8"))) {
                    {
                        let scfg = fx.get("scfg");
                        (
                            (!scfg.is_none()) &&
                            (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(nth(0, scfg), bi)), "cold")))))
                        )
                    }
                } else {
                    None
                }
            )
        } else {
            None
        }
    } else {
        None
    }
}

/// Compare `addr - 4096` on the stack against the `nb`-byte limit, reading hoisted `$tlim8` when active.
pub fn xa_be_wasm_chk_limit_fx(nb: Val, fx: Val, acc: Val) -> Val {
    if ((nb == 8) && al_truthy(&(fx.get("use-tlim8")))) {
        xa_obj_wasm_op(86, xa_obj_wasm_local_get(fx.get("tlim8"), acc))
    } else {
        xa_be_wasm_chk_limit(nb, xa_be_wasm_g_lim(nb), acc)
    }
}

/// Inline biased address check using `$tlim8` when hoisted: leaves biased i32 (`addr - 4096` if `bias-p`, else `addr`).
pub fn xa_be_wasm_addr_inline(base: Val, off: Val, nb: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let ta = fx.get("ta");
    if al_truthy(&(xa_be_wasm_bias_p(off))) {
        let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
        cons(
            {
                let __th_1 = head(r0);
                let __th_2 = xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - 4096), __th_1);
                let __th_3 = xa_obj_wasm_op(124, __th_2);
                let __th_4 = xa_obj_wasm_local_tee(ta, __th_3);
                let __th_5 = xa_be_wasm_chk_limit_fx(nb, fx, __th_4);
                let __th_6 = xa_be_wasm_oob_br(__th_5);
                let __th_7 = xa_obj_wasm_local_get(ta, __th_6);
                xa_obj_wasm_op(167, __th_7)
            },
            tail(r0)
        )
    } else {
        let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
        let r1 = if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
            r0
        } else {
            {
                let ro = xa_be_wasm_op(off, 126, None, fx, tail(r0), head(r0));
                cons(cons(124, head(ro)), tail(ro))
            }
        };
        cons(
            {
                let __th_1 = head(r1);
                let __th_2 = xa_obj_wasm_local_tee(ta, __th_1);
                let __th_3 = xa_obj_wasm_i64_const(4096, __th_2);
                let __th_4 = xa_obj_wasm_op(125, __th_3);
                let __th_5 = xa_be_wasm_chk_limit_fx(nb, fx, __th_4);
                let __th_6 = xa_be_wasm_oob_br(__th_5);
                let __th_7 = xa_obj_wasm_local_get(ta, __th_6);
                xa_obj_wasm_op(167, __th_7)
            },
            tail(r1)
        )
    }
}

/// Inline indexed address check (`base + idx*scale + off`) using `$tlim8` when hoisted and biased memarg offset.
pub fn xa_be_wasm_addrx_inline(base: Val, idx: Val, scale: Val, off: Val, nb: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let ta = fx.get("ta");
    let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
    let r1 = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0));
    let sk = (if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) { xa_air_v_op_arg1(scale) } else { 0 });
    let r2 = (if (sk == 1) { r1 } else { (if (sk == 2) { cons(cons(134, xa_obj_wasm_i64_const(1, head(r1))), tail(r1)) } else { (if (sk == 4) { cons(cons(134, xa_obj_wasm_i64_const(2, head(r1))), tail(r1)) } else { (if (sk == 8) { cons(cons(134, xa_obj_wasm_i64_const(3, head(r1))), tail(r1)) } else { {
        let rs = xa_be_wasm_op(scale, 126, None, fx, tail(r1), head(r1));
        cons(cons(126, head(rs)), tail(rs))
    } }) }) }) });
    let a2 = cons(124, head(r2));
    if al_truthy(&(xa_be_wasm_bias_p(off))) {
        cons(
            {
                let __th_1 = a2;
                let __th_2 = xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - 4096), __th_1);
                let __th_3 = xa_obj_wasm_op(124, __th_2);
                let __th_4 = xa_obj_wasm_local_tee(ta, __th_3);
                let __th_5 = xa_be_wasm_chk_limit_fx(nb, fx, __th_4);
                let __th_6 = xa_be_wasm_oob_br(__th_5);
                let __th_7 = xa_obj_wasm_local_get(ta, __th_6);
                xa_obj_wasm_op(167, __th_7)
            },
            tail(r2)
        )
    } else {
        let r3 = if (al_eq(xa_air_v_op_tag(off), sym("imm-i")) && (xa_air_v_op_arg1(off) == 0)) {
            cons(a2, tail(r2))
        } else {
            {
                let ro = xa_be_wasm_op(off, 126, None, fx, tail(r2), a2);
                cons(cons(124, head(ro)), tail(ro))
            }
        };
        cons(
            {
                let __th_1 = head(r3);
                let __th_2 = xa_obj_wasm_local_tee(ta, __th_1);
                let __th_3 = xa_obj_wasm_i64_const(4096, __th_2);
                let __th_4 = xa_obj_wasm_op(125, __th_3);
                let __th_5 = xa_be_wasm_chk_limit_fx(nb, fx, __th_4);
                let __th_6 = xa_be_wasm_oob_br(__th_5);
                let __th_7 = xa_obj_wasm_local_get(ta, __th_6);
                xa_obj_wasm_op(167, __th_7)
            },
            tail(r3)
        )
    }
}

/// Push an already-proven-safe i32 address; when `0 <= k <= 4096`, `k` folds into the Wasm memarg offset (0 extra ops).
// local
fn xa_be_wasm_unchecked_addr(base: Val, k: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
    let a1 = xa_obj_wasm_op(167, head(r0));
    cons(
        (if ((k >= 0) && (k <= 4096)) { a1 } else { xa_obj_wasm_op(106, xa_obj_wasm_i32_const(k, a1)) }),
        tail(r0)
    )
}

/// Memarg offset paired with `xa-be-wasm-unchecked-addr` / `xa-be-wasm-unchecked-addrx`.
// local
fn xa_be_wasm_unchecked_moff(k: Val) -> Val {
    if ((k >= 0) && (k <= 4096)) {
        k
    } else {
        0
    }
}

/// Push an already-proven-safe i32 indexed address `(wrap(base) + wrap(idx)*scale)` (+ k when outside 0..4096).
/// Reuses preheader-hoisted `i32` base/IV locals from `b32-map` when available to avoid redundant `i32.wrap_i64` ops.
// local
fn xa_be_wasm_unchecked_addrx(base: Val, idx: Val, scale: Val, k: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let bm = fx.get("b32-map");
    let bl = if ((!bm.is_none()) && al_eq(xa_air_v_op_tag(base), sym("var"))) {
        bm.get(xa_air_v_op_arg1(base).to_string())
    } else {
        None
    };
    let r0 = if (!bl.is_none()) {
        cons(xa_obj_wasm_local_get(bl, acc), mc)
    } else {
        {
            let rb = xa_be_wasm_op(base, 126, None, fx, mc, acc);
            cons(xa_obj_wasm_op(167, head(rb)), tail(rb))
        }
    };
    let il = if ((!bm.is_none()) && al_eq(xa_air_v_op_tag(idx), sym("var"))) {
        bm.get(xa_air_v_op_arg1(idx).to_string())
    } else {
        None
    };
    let r1 = if (!il.is_none()) {
        cons(xa_obj_wasm_local_get(il, head(r0)), tail(r0))
    } else {
        {
            let ri = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0));
            cons(xa_obj_wasm_op(167, head(ri)), tail(ri))
        }
    };
    let a1 = head(r1);
    let sk = (if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) { xa_air_v_op_arg1(scale) } else { 0 });
    let a2 = (if (sk == 1) { a1 } else { (if (sk == 2) { xa_obj_wasm_op(116, xa_obj_wasm_i32_const(1, a1)) } else { (if (sk == 4) { xa_obj_wasm_op(116, xa_obj_wasm_i32_const(2, a1)) } else { (if (sk == 8) { xa_obj_wasm_op(116, xa_obj_wasm_i32_const(3, a1)) } else { xa_obj_wasm_op(108, xa_obj_wasm_i32_const(sk, a1)) }) }) }) });
    let a3 = xa_obj_wasm_op(106, a2);
    cons(
        (if ((k >= 0) && (k <= 4096)) { a3 } else { xa_obj_wasm_op(106, xa_obj_wasm_i32_const(k, a3)) }),
        tail(r1)
    )
}

/// Check coalesced span `[base + k-min, base + k-min + span)` once and return biased i32 `wrap(base + k-min - 4096)`.
// local
fn xa_be_wasm_span_addr(base: Val, k_min: Val, span: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let ta = fx.get("ta");
    let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
    let a1 = {
        let __th_1 = head(r0);
        let __th_2 = xa_obj_wasm_i64_const((k_min - 4096), __th_1);
        let __th_3 = xa_obj_wasm_op(124, __th_2);
        let __th_4 = xa_obj_wasm_local_tee(ta, __th_3);
        let __th_5 = xa_be_wasm_chk_limit_fx(span, fx, __th_4);
        let __th_6 = xa_be_wasm_oob_br(__th_5);
        let __th_7 = xa_obj_wasm_local_get(ta, __th_6);
        xa_obj_wasm_op(167, __th_7)
    };
    cons(a1, tail(r0))
}

/// Check coalesced indexed span `[base + idx*scale + k-min, +span)` once, returning biased i32 `wrap(addr - 4096)`.
// local
fn xa_be_wasm_span_addrx(base: Val, idx: Val, scale: Val, k_min: Val, span: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let ta = fx.get("ta");
    let r0 = xa_be_wasm_op(base, 126, None, fx, mc, acc);
    let r1 = xa_be_wasm_op(idx, 126, None, fx, tail(r0), head(r0));
    let sk = (if al_eq(xa_air_v_op_tag(scale), sym("imm-i")) { xa_air_v_op_arg1(scale) } else { 0 });
    let r2 = (if (sk == 1) { r1 } else { (if (sk == 2) { cons(cons(134, xa_obj_wasm_i64_const(1, head(r1))), tail(r1)) } else { (if (sk == 4) { cons(cons(134, xa_obj_wasm_i64_const(2, head(r1))), tail(r1)) } else { (if (sk == 8) { cons(cons(134, xa_obj_wasm_i64_const(3, head(r1))), tail(r1)) } else { {
        let rs = xa_be_wasm_op(scale, 126, None, fx, tail(r1), head(r1));
        cons(cons(126, head(rs)), tail(rs))
    } }) }) }) });
    let a2 = {
        let __th_1 = cons(124, head(r2));
        let __th_2 = xa_obj_wasm_i64_const((k_min - 4096), __th_1);
        let __th_3 = xa_obj_wasm_op(124, __th_2);
        let __th_4 = xa_obj_wasm_local_tee(ta, __th_3);
        let __th_5 = xa_be_wasm_chk_limit_fx(span, fx, __th_4);
        let __th_6 = xa_be_wasm_oob_br(__th_5);
        let __th_7 = xa_obj_wasm_local_get(ta, __th_6);
        xa_obj_wasm_op(167, __th_7)
    };
    cons(a2, tail(r2))
}

/// Optimized `l.load*` lowering: skips dominated redundant checks, coalesces same-base spans, inlines in hot loops.
pub fn xa_be_wasm_emit_load_opt(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rest = (if ty.is_none() { args } else { tail(args) });
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let sk = xa_be_wasm_slot_of(dn, fx);
    let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_dst_type(d)) } else { ty });
    let off = (if pairp(tail(rest)) { nth(1, rest) } else { vec![sym("imm-i"), 0] });
    let key = al_wrap((al_wrap((bi * 4294967296)) + ii));
    let skip = fx.get("mchk-skip");
    let spans = fx.get("mchk-span");
    if ((!skip.is_none()) && (!skip.get(key).is_none())) {
        let k = xa_air_v_op_arg1(off);
        let r = xa_be_wasm_unchecked_addr(nth(0, rest), k, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
        cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_unchecked_moff(k), head(r))
            ),
            tail(r)
        )
    } else if ((!spans.is_none()) && (!spans.get(key).is_none())) {
        let sp = spans.get(key);
        let r = xa_be_wasm_span_addr(nth(0, rest), head(sp), tail(sp), fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
        let mo = (4096 + (xa_air_v_op_arg1(off) - head(sp)));
        cons(
            xa_be_wasm_set_pre(dn, sk, xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty_o(mty, mo, head(r))),
            tail(r)
        )
    } else if al_truthy(&(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
        let r = xa_be_wasm_addr_inline(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
        cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), head(r))
            ),
            tail(r)
        )
    } else {
        xa_be_wasm_emit_load(ins, fx, mc, acc)
    }
}

/// Optimized `l.store*` lowering: skips dominated redundant checks and inlines bounds checks in hot loops.
pub fn xa_be_wasm_emit_store_opt(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rest = (if ty.is_none() { args } else { tail(args) });
    let off = nth(1, rest);
    let vop = nth(2, rest);
    let mty = (if ty.is_none() { xa_be_wasm_opty(vop, fx) } else { ty });
    let key = al_wrap((al_wrap((bi * 4294967296)) + ii));
    let skip = fx.get("mchk-skip");
    if ((!skip.is_none()) &&
        (!skip.get(key).is_none()) &&
        (!(al_truthy(&(xa_be_wasm_o(mc, "compact"))) &&
            (xa_be_wasm_mem_vt(mty) == 126) &&
            (xa_be_wasm_mem_width(mty) == 8) &&
            (!xa_be_wasm_st64_off_stub(xa_air_v_op_arg1(off)).is_none())))) {
        let k = xa_air_v_op_arg1(off);
        let r0 = xa_be_wasm_unchecked_addr(nth(0, rest), k, fx, mc, acc);
        let r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_unchecked_moff(k), head(r1)), tail(r1))
    } else if al_truthy(&(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
        let r0 = xa_be_wasm_addr_inline(nth(0, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc);
        let r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), head(r1)), tail(r1))
    } else {
        xa_be_wasm_emit_store(ins, fx, mc, acc)
    }
}

/// Optimized `l.loadx` lowering: skips dominated redundant indexed checks, coalesces spans, and inlines in hot loops.
pub fn xa_be_wasm_emit_loadx_opt(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rest = (if ty.is_none() { args } else { tail(args) });
    let d = head(xa_air_inst_dsts(ins));
    let dn = xa_air_v_dst_name(d);
    let sk = xa_be_wasm_slot_of(dn, fx);
    let mty = (if ty.is_none() { xa_be_wasm_tyname(xa_air_v_dst_type(d)) } else { ty });
    let off = (if (xa_list_len(rest) >= 4) { nth(3, rest) } else { vec![sym("imm-i"), 0] });
    let key = al_wrap((al_wrap((bi * 4294967296)) + ii));
    let skip = fx.get("mchk-skip");
    let spans = fx.get("mchk-span");
    if ((!skip.is_none()) && (!skip.get(key).is_none())) {
        let k = xa_air_v_op_arg1(off);
        let r = xa_be_wasm_unchecked_addrx(nth(0, rest), nth(1, rest), nth(2, rest), k, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
        cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_unchecked_moff(k), head(r))
            ),
            tail(r)
        )
    } else if ((!spans.is_none()) && (!spans.get(key).is_none())) {
        let sp = spans.get(key);
        let r = xa_be_wasm_span_addrx(nth(0, rest), nth(1, rest), nth(2, rest), head(sp), tail(sp), fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
        let mo = (4096 + (xa_air_v_op_arg1(off) - head(sp)));
        cons(
            xa_be_wasm_set_pre(dn, sk, xa_be_wasm_mem_vt(mty), fx, xa_be_wasm_load_ty_o(mty, mo, head(r))),
            tail(r)
        )
    } else if al_truthy(&(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
        let r = xa_be_wasm_addrx_inline(nth(0, rest), nth(1, rest), nth(2, rest), off, xa_be_wasm_mem_width(mty), fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
        cons(
            xa_be_wasm_set_pre(
                dn,
                sk,
                xa_be_wasm_mem_vt(mty),
                fx,
                xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), head(r))
            ),
            tail(r)
        )
    } else {
        xa_be_wasm_emit_loadx_diet(ins, fx, mc, acc)
    }
}

/// Optimized `l.storex` lowering: skips dominated redundant indexed checks and inlines checks in hot loops.
pub fn xa_be_wasm_emit_storex_opt(ins: Val, bi: Val, ii: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let args = xa_air_inst_args(ins);
    let ty = xa_be_wasm_imm_type(args);
    let rest = (if ty.is_none() { args } else { tail(args) });
    let n = xa_list_len(rest);
    let vop = nth(al_wrap((n - 1)), rest);
    let off = (if (n >= 5) { nth(3, rest) } else { vec![sym("imm-i"), 0] });
    let mty = (if ty.is_none() { xa_be_wasm_opty(vop, fx) } else { ty });
    let key = al_wrap((al_wrap((bi * 4294967296)) + ii));
    let skip = fx.get("mchk-skip");
    if ((!skip.is_none()) && (!skip.get(key).is_none())) {
        let k = xa_air_v_op_arg1(off);
        let r0 = xa_be_wasm_unchecked_addrx(nth(0, rest), nth(1, rest), nth(2, rest), k, fx, mc, acc);
        let r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_unchecked_moff(k), head(r1)), tail(r1))
    } else if al_truthy(&(xa_be_wasm_inline_mem_p(bi, fx, mc))) {
        let r0 = xa_be_wasm_addrx_inline(nth(0, rest), nth(1, rest), nth(2, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc);
        let r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), None, fx, tail(r0), head(r0));
        cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), head(r1)), tail(r1))
    } else {
        xa_be_wasm_emit_storex_diet(ins, fx, mc, acc)
    }
}

/// Inline Wasm32 fast path for `call.rt rt_w1d_vec_writable(obj)` and `rt_w1d_in_nursery(obj)` (zero call overhead).
/// Semantics match `src/xa_air_rt_w1_data.aln` exactly (with Wasm32 `tc[sandbox] == 0`); returns `(acc . mc)` or `nil`.
pub fn xa_be_wasm_emit_call_inline(ins: Val, bi: Val, fx: Val, mc: Val, acc: Val) -> Val {
    let op = xa_air_inst_op(ins).to_string();
    let args = xa_air_inst_args(ins);
    let nm = xa_air_v_callee_name(args);
    let ds = xa_air_inst_dsts(ins);
    let vw_p = (nm == "rt_w1d_vec_writable");
    let in_p = (nm == "rt_w1d_in_nursery");
    if ((op == "call.rt") &&
        (al_truthy(&(vw_p)) || al_truthy(&(in_p))) &&
        (xa_list_len(args) == 2) &&
        pairp(ds) &&
        tail(ds).is_none() &&
        (!(al_truthy(&(xa_be_wasm_o(mc, "compact"))))) &&
        (!al_truthy(&(fx.get("rt-p"))))) {
        let ta = fx.get("ta");
        let tb = fx.get("tb");
        let b0 = xa_be_wasm_tc_base();
        let ns = (b0 + nth(0, xa_air_tc_slot_info("nursery-start")));
        let ab = (b0 + nth(0, xa_air_tc_slot_info("arena-base")));
        let ne = (b0 + nth(0, xa_air_tc_slot_info("nursery-end")));
        let ad = (b0 + nth(0, xa_air_tc_slot_info("arena-depth")));
        let os = (b0 + nth(0, xa_air_tc_slot_info("old-start")));
        let ob = (b0 + nth(0, xa_air_tc_slot_info("old-bump")));
        let r0 = xa_be_wasm_op(nth(1, args), 126, None, fx, mc, acc);
        let a_nur = xa_be_wasm_asm(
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
        );
        let a_res = if al_truthy(&(in_p)) {
            xa_obj_wasm_op(173, a_nur)
        } else {
            xa_be_wasm_asm(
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
        };
        cons(xa_be_wasm_set(xa_air_v_dst_name(head(ds)), 126, fx, a_res), tail(r0))
    } else {
        None
    }
}

/// Push `(cons (fx+ d 1) elem)` onto `stk` for each element of a quoted list spine `xs`.
// local
fn xa_be_wasm_q_need_list(xs: Val, d: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_be_wasm_q_need_list(tail(xs), d, cons(cons(al_wrap((d + 1)), head(xs)), stk))
    }
}

/// Push `(cons k elem)` for each element of a quoted vector `xs` from slot `k` upward.
// local
fn xa_be_wasm_q_need_vec(xs: Val, k: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else {
        xa_be_wasm_q_need_vec(tail(xs), al_wrap((k + 1)), cons(cons(k, head(xs)), stk))
    }
}

/// Push `(visit (d+1) elem)` + `(vset d i)` tasks for an in-place O(1)-slot quoted vector (`rev-elems` is reversed).
pub fn xa_be_wasm_q_vec_fill(rev_elems: Val, d: Val, i: Val, rest: Val) -> Val {
    if rev_elems.is_none() {
        rest
    } else {
        xa_be_wasm_q_vec_fill(tail(rev_elems), d, al_wrap((i - 1)), cons(vec![sym("visit"), al_wrap((d + 1)), head(rev_elems)], cons(vec![sym("vset"), d, i], rest)))
    }
}

/// Fail closed at compile time if `nslots` startup shadow slots exceed usable Wasm32 shadow-stack capacity.
pub fn xa_be_wasm_q_check_cap(nslots: Val, mc: Val) -> Val {
    let need = al_wrap((8 * al_wrap((nslots + 2))));
    let avail = al_wrap((al_wrap((xa_be_wasm_shadow_hi(mc) - xa_be_wasm_shadow_soft_mc(mc))) - 16384));
    if (need > avail) {
        panic!("{}", concat("unsupported on wasm32: quoted literal requires ", nslots.to_string(), " startup shadow slots (exceeds shadow stack capacity)"));
    } else {
        true
    }
}

/// Tail-recursive worklist computing peak startup shadow-slot count needed by `xa-be-wasm-q-work`.
// local
fn xa_be_wasm_q_need_loop(stk: Val, mx: Val) -> Val {
    if stk.is_none() {
        mx
    } else {
        let top = head(stk);
        let d = head(top);
        let qv = tail(top);
        let rem = tail(stk);
        let mx1 = (if (al_wrap((d + 1)) > mx) { al_wrap((d + 1)) } else { mx });
        if (pairp(qv) && al_eq(head(qv), sym("__xa_vec_lit"))) {
            if (!al_truthy(&(xa_air_proper_list_p(tail(qv))))) {
                panic!("{}", "Malformed vector literal: improper argument list");
            } else {
                let n = xa_list_len(tail(qv));
                if (n >= 32) {
                    let mx2 = (if (al_wrap((d + 2)) > mx1) { al_wrap((d + 2)) } else { mx1 });
                    xa_be_wasm_q_need_loop(xa_be_wasm_q_need_list(tail(qv), d, rem), mx2)
                } else {
                    let need = al_wrap((al_wrap((d + n)) + 1));
                    let mx2 = (if (need > mx1) { need } else { mx1 });
                    xa_be_wasm_q_need_loop(xa_be_wasm_q_need_vec(tail(qv), al_wrap((d + 1)), rem), mx2)
                }
            }
        } else if (pairp(qv) && al_eq(head(qv), sym("__xa_map_lit"))) {
            xa_be_wasm_q_need_loop(cons(cons(al_wrap((d + 1)), tail(qv)), rem), mx1)
        } else if pairp(qv) {
            let sp = xa_qpair_split(qv, None);
            xa_be_wasm_q_need_loop(cons(cons(d, tail(sp)), xa_be_wasm_q_need_list(head(sp), d, rem)), mx1)
        } else {
            xa_be_wasm_q_need_loop(rem, mx1)
        }
    }
}

/// Compute exact startup shadow-slot count (minimum 16) needed across eager quotes `quos`.
pub fn xa_be_wasm_q_need_slots(quos: Val) -> Val {
    xa_be_wasm_q_need_all(quos, 16)
}

/// Accumulate peak shadow-slot count across quote entries `quos` into `mx`.
// local
fn xa_be_wasm_q_need_all(quos: Val, mx: Val) -> Val {
    if quos.is_none() {
        mx
    } else {
        xa_be_wasm_q_need_all(tail(quos), xa_be_wasm_q_need_loop(vec![cons(0, tail(head(quos)))], mx))
    }
}

/// Intern a Wasm32 static-quote source label into `st`, returning `(u32-word . st2)` with `(idx << 3) | tag`.
/// `st` is `#(mod src-map src-rev nsrc wide-map wide-rev nwide f64-map f64-rev nf64 hc-fast hc-slow bytes-rev ncells)`.
// local
fn xa_be_wasm_qs_src_word(lbl: Val, tag: Val, st: Val) -> Val {
    let hit = (al_at(st, 1)).get(lbl);
    if hit.is_none() {
        let idx = al_at(st, 3);
        if (idx >= 536870912) {
            panic!("{}", "xa-be-wasm-qs: source table exceeds 29-bit index limit");
        } else {
            let st1 = map_put(map_put(map_put(st, 1, map_put(al_at(st, 1), lbl, idx)), 2, cons(lbl, al_at(st, 2))), 3, al_wrap((idx + 1)));
            cons((al_wrap((idx << 3)) | tag), st1)
        }
    } else {
        cons((al_wrap((hit << 3)) | tag), st)
    }
}

/// Intern a wide 61-bit fixnum into a deduplicated 8-byte data slot `xqw_<i>` for Wasm32 static quotes.
// local
fn xa_be_wasm_qs_wide_word(x: Val, st: Val) -> Val {
    let hit = (al_at(st, 4)).get(x);
    if (!hit.is_none()) {
        xa_be_wasm_qs_src_word(hit, 2, st)
    } else {
        let wi = al_at(st, 6);
        let lbl = xa_obj_sym("xqw_", wi, al_at(st, 0));
        let st1 = map_put(map_put(map_put(st, 4, map_put(al_at(st, 4), x, lbl)), 5, cons(cons(lbl, (x * 8)), al_at(st, 5))), 6, al_wrap((wi + 1)));
        xa_be_wasm_qs_src_word(lbl, 2, st1)
    }
}

/// Intern a static boxed f64 `(4312, bits)` into `xbw_qsf64_<i>`, returning tag-5 source word `(word . st2)`.
// local
fn xa_be_wasm_qs_f64_word(x: Val, st: Val) -> Val {
    let bits = xa_be_a64_f64_to_bits(x);
    let hit = (al_at(st, 7)).get(bits);
    if (!hit.is_none()) {
        xa_be_wasm_qs_src_word(hit, 5, st)
    } else {
        let fi = al_at(st, 9);
        let lbl = xa_obj_sym("xbw_qsf64_", fi, al_at(st, 0));
        let st1 = map_put(map_put(map_put(st, 7, map_put(al_at(st, 7), bits, lbl)), 8, cons(cons(lbl, bits), al_at(st, 8))), 9, al_wrap((fi + 1)));
        xa_be_wasm_qs_src_word(lbl, 5, st1)
    }
}

/// Encode one non-pair atom into a 32-bit Wasm32 DAG field word (`0..2^32-1`), returning `(word . st2)`.
// local
fn xa_be_wasm_qs_enc_atom(x: Val, st: Val) -> Val {
    if x.is_none() {
        cons(7, st)
    } else if f64p(x) {
        xa_be_wasm_qs_f64_word(x, st)
    } else if numberp(x) {
        if ((x >= -268435456) && (x <= 268435455)) {
            let w0 = al_wrap((x * 8));
            cons((if (w0 < 0) { (w0 + 4294967296) } else { w0 }), st)
        } else if al_truthy(&(xa_be_a64_fixnum_fits(x))) {
            xa_be_wasm_qs_wide_word(x, st)
        } else {
            let pr = xa_cmod_intern_big(number_to_string(x), al_at(st, 0));
            xa_be_wasm_qs_src_word(xa_obj_sym("xbig_", head(pr), tail(pr)), 2, map_put(st, 0, tail(pr)))
        }
    } else if stringp(x) {
        if (x.len() == 0) {
            xa_be_wasm_qs_src_word("rt_val_empty_str", 2, st)
        } else {
            let pr = xa_cmod_intern_str(x, al_at(st, 0));
            xa_be_wasm_qs_src_word(xa_obj_sym("xstr_", head(pr), tail(pr)), 4, map_put(st, 0, tail(pr)))
        }
    } else {
        let low = string_downcase(x.to_string());
        if (low == "t") {
            xa_be_wasm_qs_src_word("rt_val_t", 2, st)
        } else {
            let pr = xa_cmod_intern_sym(low, al_at(st, 0));
            xa_be_wasm_qs_src_word(xa_obj_sym("xsym_", head(pr), tail(pr)), 2, map_put(st, 0, tail(pr)))
        }
    }
}

/// Append packed 8-byte little-endian `[car-w LE32][cdr-w LE32]` onto reversed chunk list `acc`.
// local
fn xa_be_wasm_qs_push_cell(car_w: Val, cdr_w: Val, acc: Val) -> Val {
    if (cdr_w < 268435456) {
        cons(bytes_u64((car_w | al_wrap((cdr_w << 32)))), acc)
    } else {
        cons(bytes_u32(cdr_w), cons(bytes_u32(car_w), acc))
    }
}

/// Hash-cons one pair `(car-w, cdr-w)` into the Wasm32 global DAG in `st`, returning `(cell-field-word . st2)`.
// local
fn xa_be_wasm_qs_intern_pair(car_w: Val, cdr_w: Val, st: Val) -> Val {
    let fast_p = ((car_w < 1073741824) && (cdr_w < 1073741824));
    let k = if al_truthy(&(fast_p)) {
        (al_wrap((car_w << 30)) | cdr_w)
    } else {
        ((car_w * 4294967296) + cdr_w)
    };
    let slot = (if al_truthy(&(fast_p)) { 10 } else { 11 });
    let tbl = al_at(st, slot);
    let hit = tbl.get(k);
    if (!hit.is_none()) {
        cons((al_wrap((hit << 3)) | 1), st)
    } else {
        let idx = al_at(st, 13);
        if (idx >= 536870912) {
            panic!("{}", "xa-be-wasm-qs: static DAG exceeds 29-bit cell limit");
        } else {
            let b1 = xa_be_wasm_qs_push_cell(car_w, cdr_w, al_at(st, 12));
            let st1 = map_put(map_put(map_put(st, slot, map_put(tbl, k, idx)), 12, b1), 13, al_wrap((idx + 1)));
            cons((al_wrap((idx << 3)) | 1), st1)
        }
    }
}

/// Bottom-up iterative postorder hash-consing of one static quote into the Wasm32 DAG; returns `(root-idx . st2)`.
// local
fn xa_be_wasm_qs_hc_loop(stk: Val, w_stk: Val, st: Val) -> Val {
    if stk.is_none() {
        cons((head(w_stk) >> 3), st)
    } else {
        let top = head(stk);
        let rem = tail(stk);
        if (head(top) == 0) {
            let x = tail(top);
            if pairp(x) {
                xa_be_wasm_qs_hc_loop(cons(cons(0, head(x)), cons(cons(0, tail(x)), cons(cons(1, None), rem))), w_stk, st)
            } else {
                let r = xa_be_wasm_qs_enc_atom(x, st);
                xa_be_wasm_qs_hc_loop(rem, cons(head(r), w_stk), tail(r))
            }
        } else {
            let cdr_w = head(w_stk);
            let car_w = head(tail(w_stk));
            let r = xa_be_wasm_qs_intern_pair(car_w, cdr_w, st);
            xa_be_wasm_qs_hc_loop(rem, cons(head(r), tail(tail(w_stk))), tail(r))
        }
    }
}

/// Hash-cons every static quote of `sq` into one shared Wasm32 DAG; returns `(cons roots-fwd st)`.
// local
fn xa_be_wasm_qs_images_loop(sq: Val, roots_rev: Val, st: Val) -> Val {
    if sq.is_none() {
        cons(reverse(roots_rev), st)
    } else {
        let ent = head(sq);
        let r = xa_be_wasm_qs_hc_loop(vec![cons(0, tail(ent))], None, st);
        xa_be_wasm_qs_images_loop(tail(sq), cons(cons(head(ent), head(r)), roots_rev), tail(r))
    }
}

/// Prepend wide-fixnum 8-byte slots onto reversed data accumulator `acc`.
// local
fn xa_be_wasm_qs_wide_items(ws: Val, acc: Val) -> Val {
    if ws.is_none() {
        acc
    } else {
        let w = head(ws);
        xa_be_wasm_qs_wide_items(tail(ws), cons(vec![48, xa_qs_word_bytes(tail(w))], cons(vec![0, head(w)], acc)))
    }
}

/// Prepend static boxed f64 `(4312, bits)` records onto reversed data accumulator `acc`.
// local
fn xa_be_wasm_qs_f64_items(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        acc
    } else {
        let f = head(fs);
        xa_be_wasm_qs_f64_items(tail(fs), cons(vec![46, tail(f)], cons(vec![46, 4312], cons(vec![0, head(f)], cons(vec![50], acc)))))
    }
}

/// Prepend `(root-byte-off+1, &xq_<qid>)` quad pairs onto reversed data accumulator `acc`.
// local
fn xa_be_wasm_qs_root_items(roots: Val, mod_: Val, acc: Val) -> Val {
    if roots.is_none() {
        acc
    } else {
        let r = head(roots);
        xa_be_wasm_qs_root_items(tail(roots), mod_, cons(
            vec![47, xa_obj_sym("xq_", head(r), mod_)],
            cons(vec![46, al_wrap((al_wrap((tail(r) * 24)) + 1))], acc)
        ))
    }
}

/// Build Wasm32 static-quote DAG plan for live quotes `lquos`.
/// Returns `(list equos qs-bss-rev qs-data-rev ncells nroots mc2)` (`ncells = 0` when no quotes qualify).
pub fn xa_be_wasm_qs_build(lquos: Val, mc: Val) -> Val {
    let sq = xa_qs_static_quos(lquos, None);
    if sq.is_none() {
        vec![lquos, None, None, 0, 0, mc]
    } else {
        let sqm = xa_be_wasm_qs_qid_map(sq, HashMap::new());
        let equos = xa_qs_eager_quos(lquos, sqm, None);
        let st0 = vec![
            mc.get("cmod"),
            HashMap::new(),
            None,
            0,
            HashMap::new(),
            None,
            0,
            HashMap::new(),
            None,
            0,
            HashMap::new(),
            HashMap::new(),
            None,
            0
        ];
        let res = xa_be_wasm_qs_images_loop(sq, None, st0);
        let roots = head(res);
        let st = tail(res);
        let mod_ = al_at(st, 0);
        let ncells = al_at(st, 13);
        let nroots = xa_list_len(roots);
        let bss_bytes = (al_wrap((al_wrap((ncells * 24)) + 15)) & -16);
        let packed = bytes_concat(reverse(al_at(st, 12)));
        let qbss = vec![vec![49, bss_bytes], vec![0, "xa_qs_cells"], vec![51]];
        let qdata = {
            let __th_1 = vec![vec![50]];
            let __th_2 = xa_be_wasm_qs_wide_items(reverse(al_at(st, 5)), __th_1);
            let __th_3 = xa_be_wasm_qs_f64_items(reverse(al_at(st, 8)), __th_2);
            let __th_4 = cons(vec![50], __th_3);
            let __th_5 = cons(vec![0, "xa_qs_src"], __th_4);
            let __th_6 = xa_qs_src_items(reverse(al_at(st, 2)), __th_5);
            let __th_7 = cons(vec![0, "xa_qs_roots"], __th_6);
            let __th_8 = xa_be_wasm_qs_root_items(roots, mod_, __th_7);
            let __th_9 = cons(vec![0, "xqp_all"], __th_8);
            cons(vec![48, packed], __th_9)
        };
        vec![equos, qbss, qdata, ncells, nroots, map_put(mc, "cmod", mod_)]
    }
}

/// Build QID lookup map for static quote entries `sq`.
// local
fn xa_be_wasm_qs_qid_map(sq: Val, m: Val) -> Val {
    if sq.is_none() {
        m
    } else {
        xa_be_wasm_qs_qid_map(tail(sq), map_put(m, head(head(sq)), true))
    }
}

/// Emit one field decode of `rt_wasm_qs_unpack`: load u32 `[xqp+src-off]`, decode tag 1/2/4/5/0/7, store at `[dst+dst-off]`.
/// Params: 0=cells_p, 1=xqp_p, 2=ncells, 3=src_p, 4=roots_p, 5=nroots. Locals: 6=dst, 7=w, 8=tag, 9=k.
// local
fn xa_be_wasm_qs_unpack_field(src_off: Val, dst_off: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_obj_wasm_local_get(6, __th_1);
    let __th_3 = xa_obj_wasm_local_get(1, __th_2);
    let __th_4 = xa_obj_wasm_mem(40, 2, src_off, __th_3);
    let __th_5 = xa_obj_wasm_local_tee(7, __th_4);
    let __th_6 = xa_obj_wasm_i32_const(7, __th_5);
    let __th_7 = xa_obj_wasm_op(113, __th_6);
    let __th_8 = xa_obj_wasm_local_tee(8, __th_7);
    let __th_9 = xa_obj_wasm_i32_const(1, __th_8);
    let __th_10 = xa_obj_wasm_op(70, __th_9);
    let __th_11 = xa_obj_wasm_if(126, __th_10);
    let __th_12 = xa_obj_wasm_local_get(0, __th_11);
    let __th_13 = xa_obj_wasm_local_get(7, __th_12);
    let __th_14 = xa_obj_wasm_i32_const(3, __th_13);
    let __th_15 = xa_obj_wasm_op(118, __th_14);
    let __th_16 = xa_obj_wasm_i32_const(24, __th_15);
    let __th_17 = xa_obj_wasm_op(108, __th_16);
    let __th_18 = xa_obj_wasm_op(106, __th_17);
    let __th_19 = xa_obj_wasm_op(173, __th_18);
    let __th_20 = xa_obj_wasm_i64_const(1, __th_19);
    let __th_21 = xa_obj_wasm_op(132, __th_20);
    let __th_22 = xa_obj_wasm_else(__th_21);
    let __th_23 = xa_obj_wasm_local_get(8, __th_22);
    let __th_24 = xa_obj_wasm_i32_const(2, __th_23);
    let __th_25 = xa_obj_wasm_op(70, __th_24);
    let __th_26 = xa_obj_wasm_if(126, __th_25);
    let __th_27 = xa_obj_wasm_local_get(3, __th_26);
    let __th_28 = xa_obj_wasm_local_get(7, __th_27);
    let __th_29 = xa_obj_wasm_i32_const(-8, __th_28);
    let __th_30 = xa_obj_wasm_op(113, __th_29);
    let __th_31 = xa_obj_wasm_op(106, __th_30);
    let __th_32 = xa_obj_wasm_mem(40, 2, 0, __th_31);
    let __th_33 = xa_obj_wasm_mem(41, 3, 0, __th_32);
    let __th_34 = xa_obj_wasm_else(__th_33);
    let __th_35 = xa_obj_wasm_local_get(8, __th_34);
    let __th_36 = xa_obj_wasm_i32_const(4, __th_35);
    let __th_37 = xa_obj_wasm_op(70, __th_36);
    let __th_38 = xa_obj_wasm_if(126, __th_37);
    let __th_39 = xa_obj_wasm_local_get(3, __th_38);
    let __th_40 = xa_obj_wasm_local_get(7, __th_39);
    let __th_41 = xa_obj_wasm_i32_const(-8, __th_40);
    let __th_42 = xa_obj_wasm_op(113, __th_41);
    let __th_43 = xa_obj_wasm_op(106, __th_42);
    let __th_44 = xa_obj_wasm_mem(40, 2, 0, __th_43);
    let __th_45 = xa_obj_wasm_op(173, __th_44);
    let __th_46 = xa_obj_wasm_i64_const(2, __th_45);
    let __th_47 = xa_obj_wasm_op(132, __th_46);
    let __th_48 = xa_obj_wasm_else(__th_47);
    let __th_49 = xa_obj_wasm_local_get(8, __th_48);
    let __th_50 = xa_obj_wasm_i32_const(5, __th_49);
    let __th_51 = xa_obj_wasm_op(70, __th_50);
    let __th_52 = xa_obj_wasm_if(126, __th_51);
    let __th_53 = xa_obj_wasm_local_get(3, __th_52);
    let __th_54 = xa_obj_wasm_local_get(7, __th_53);
    let __th_55 = xa_obj_wasm_i32_const(-8, __th_54);
    let __th_56 = xa_obj_wasm_op(113, __th_55);
    let __th_57 = xa_obj_wasm_op(106, __th_56);
    let __th_58 = xa_obj_wasm_mem(40, 2, 0, __th_57);
    let __th_59 = xa_obj_wasm_op(173, __th_58);
    let __th_60 = xa_obj_wasm_i64_const(5, __th_59);
    let __th_61 = xa_obj_wasm_op(132, __th_60);
    let __th_62 = xa_obj_wasm_else(__th_61);
    let __th_63 = xa_obj_wasm_local_get(7, __th_62);
    let __th_64 = xa_obj_wasm_op(172, __th_63);
    let __th_65 = xa_obj_wasm_end(__th_64);
    let __th_66 = xa_obj_wasm_end(__th_65);
    let __th_67 = xa_obj_wasm_end(__th_66);
    let __th_68 = xa_obj_wasm_end(__th_67);
    xa_obj_wasm_mem(55, 3, dst_off, __th_68)
}

/// Wasm32 stub body of `rt_wasm_qs_unpack(cells_p, xqp_p, ncells, src_p, roots_p, nroots)` (zero GC/allocs).
pub fn xa_be_wasm_qs_unpack_body() -> Val {
    let a0 = {
        let __th_1 = None;
        let __th_2 = xa_obj_wasm_local_get(0, __th_1);
        let __th_3 = xa_obj_wasm_local_set(6, __th_2);
        let __th_4 = xa_obj_wasm_local_get(2, __th_3);
        let __th_5 = xa_obj_wasm_local_set(9, __th_4);
        let __th_6 = xa_obj_wasm_block(64, __th_5);
        let __th_7 = xa_obj_wasm_loop(64, __th_6);
        let __th_8 = xa_obj_wasm_local_get(9, __th_7);
        let __th_9 = xa_obj_wasm_op(69, __th_8);
        let __th_10 = xa_obj_wasm_br_if(1, __th_9);
        let __th_11 = xa_obj_wasm_local_get(6, __th_10);
        let __th_12 = xa_obj_wasm_i64_const(6152, __th_11);
        xa_obj_wasm_mem(55, 3, 0, __th_12)
    };
    let a1 = xa_be_wasm_qs_unpack_field(4, 16, xa_be_wasm_qs_unpack_field(0, 8, a0));
    let a2 = {
        let __th_1 = a1;
        let __th_2 = xa_obj_wasm_local_get(1, __th_1);
        let __th_3 = xa_obj_wasm_i32_const(8, __th_2);
        let __th_4 = xa_obj_wasm_op(106, __th_3);
        let __th_5 = xa_obj_wasm_local_set(1, __th_4);
        let __th_6 = xa_obj_wasm_local_get(6, __th_5);
        let __th_7 = xa_obj_wasm_i32_const(24, __th_6);
        let __th_8 = xa_obj_wasm_op(106, __th_7);
        let __th_9 = xa_obj_wasm_local_set(6, __th_8);
        let __th_10 = xa_obj_wasm_local_get(9, __th_9);
        let __th_11 = xa_obj_wasm_i32_const(1, __th_10);
        let __th_12 = xa_obj_wasm_op(107, __th_11);
        let __th_13 = xa_obj_wasm_local_set(9, __th_12);
        let __th_14 = xa_obj_wasm_br(0, __th_13);
        let __th_15 = xa_obj_wasm_end(__th_14);
        let __th_16 = xa_obj_wasm_end(__th_15);
        let __th_17 = xa_obj_wasm_local_get(5, __th_16);
        let __th_18 = xa_obj_wasm_local_set(9, __th_17);
        let __th_19 = xa_obj_wasm_block(64, __th_18);
        let __th_20 = xa_obj_wasm_loop(64, __th_19);
        let __th_21 = xa_obj_wasm_local_get(9, __th_20);
        let __th_22 = xa_obj_wasm_op(69, __th_21);
        let __th_23 = xa_obj_wasm_br_if(1, __th_22);
        let __th_24 = xa_obj_wasm_local_get(4, __th_23);
        let __th_25 = xa_obj_wasm_mem(40, 2, 8, __th_24);
        let __th_26 = xa_obj_wasm_local_get(0, __th_25);
        let __th_27 = xa_obj_wasm_local_get(4, __th_26);
        let __th_28 = xa_obj_wasm_mem(40, 2, 0, __th_27);
        let __th_29 = xa_obj_wasm_op(106, __th_28);
        let __th_30 = xa_obj_wasm_op(173, __th_29);
        let __th_31 = xa_obj_wasm_mem(55, 3, 0, __th_30);
        let __th_32 = xa_obj_wasm_local_get(4, __th_31);
        let __th_33 = xa_obj_wasm_i32_const(16, __th_32);
        let __th_34 = xa_obj_wasm_op(106, __th_33);
        let __th_35 = xa_obj_wasm_local_set(4, __th_34);
        let __th_36 = xa_obj_wasm_local_get(9, __th_35);
        let __th_37 = xa_obj_wasm_i32_const(1, __th_36);
        let __th_38 = xa_obj_wasm_op(107, __th_37);
        let __th_39 = xa_obj_wasm_local_set(9, __th_38);
        let __th_40 = xa_obj_wasm_br(0, __th_39);
        let __th_41 = xa_obj_wasm_end(__th_40);
        xa_obj_wasm_end(__th_41)
    };
    vec![vec![127, 127, 127, 127], a2]
}

/// Intern string `s` into `.debug_str` state `(list tbl parts-rev pos)`, returning `(cons off st2)`.
// local
fn xa_be_wasm_dw_str(s: Val, st: Val) -> Val {
    let hit = (nth(0, st)).get(s);
    if (!hit.is_none()) {
        cons(hit, st)
    } else {
        let pos = nth(2, st);
        let cs = xa_dw_cstr(s);
        let st1 = vec![map_put(nth(0, st), s, pos), cons(cs, nth(1, st)), al_wrap((pos + cs.len()))];
        cons(pos, st1)
    }
}

/// Map surviving pre-shake user function indices `[i, end)` through `remap` into a post-shake membership set.
// local
fn xa_be_wasm_dw_user_set(i: Val, end: Val, remap: Val, m: Val) -> Val {
    if (i >= end) {
        m
    } else {
        let ni = remap.get(i);
        xa_be_wasm_dw_user_set(al_wrap((i + 1)), end, remap, (if ni.is_none() { m } else { map_put(m, ni, true) }))
    }
}

/// Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`, returning `nil` if unresolved.
// local
fn xa_be_wasm_dw_fl(nm: Val, lmap: Val) -> Val {
    let k = xa_dw_line_key(nm);
    let h = lmap.get(nm);
    if h.is_none() {
        lmap.get(k)
    } else {
        h
    }
}

/// Build DWARF subprogram records `(list name file line low-pc size stmts)` strictly for resolved user functions.
// local
fn xa_be_wasm_dw_subs(spans: Val, names: Val, drows: Val, user_set: Val, lmap: Val, idx: Val, acc: Val) -> Val {
    if spans.is_none() {
        reverse(acc)
    } else {
        let sp = head(spans);
        let low = head(sp);
        let sz = tail(sp);
        let nm = (if pairp(names) { head(names) } else { None });
        let stmts = (if pairp(drows) { head(drows) } else { None });
        let fl = if ((!user_set.get(idx).is_none()) && stringp(nm) && (sz > 0)) {
            xa_be_wasm_dw_fl(nm, lmap)
        } else {
            None
        };
        xa_be_wasm_dw_subs(tail(spans), (if pairp(names) { tail(names) } else { None }), (if pairp(drows) { tail(drows) } else { None }), user_set, lmap, al_wrap((idx + 1)), (if fl.is_none() { acc } else { cons(vec![nm, head(fl), tail(fl), low, sz, stmts], acc) }))
    }
}

/// Compute `(cons min-low max-end)` across subprogram records `subs`.
// local
fn xa_be_wasm_dw_bounds(subs: Val, lo: Val, hi: Val) -> Val {
    if subs.is_none() {
        cons(lo, hi)
    } else {
        let s = head(subs);
        let a = nth(3, s);
        let b = al_wrap((a + nth(4, s)));
        xa_be_wasm_dw_bounds(tail(subs), (if (a < lo) { a } else { lo }), (if (b > hi) { b } else { hi }))
    }
}

/// Standard DWARF v4 `.debug_abbrev` for WebAssembly (`DW_TAG_compile_unit` + `DW_TAG_subprogram`, 32-bit PCs).
// local
fn xa_be_wasm_dw_abbrev() -> Val {
    xa_dw_join(
        vec![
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
}

/// Encode all `DW_TAG_subprogram` DIEs into reversed byte-string chunks, updating `.debug_str` state `st`.
// local
fn xa_be_wasm_dw_sub_dies(subs: Val, st: Val, acc: Val) -> Val {
    if subs.is_none() {
        cons(reverse(acc), st)
    } else {
        let s = head(subs);
        let sr = xa_be_wasm_dw_str(nth(0, s), st);
        let die = xa_dw_join(
            vec![
                xa_dw_u8(2),
                xa_dw_u32(head(sr)),
                xa_dw_u32(nth(1, s)),
                xa_dw_u32(nth(2, s)),
                xa_dw_u32(nth(3, s)),
                xa_dw_u32(nth(4, s))
            ]
        );
        xa_be_wasm_dw_sub_dies(tail(subs), tail(sr), cons(die, acc))
    }
}

/// Emit statement-level line-program opcodes for one subprogram's exact `(rel-off . src)` list.
// local
fn xa_be_wasm_dw_line_stmts(stmts: Val, sz: Val, cur_rel: Val, cur_file: Val, cur_line: Val, acc: Val) -> Val {
    if stmts.is_none() {
        cons(cur_rel, acc)
    } else {
        let r = head(stmts);
        let ro = head(r);
        let src = tail(r);
        let f = xa_dws_src_file(src);
        let l = xa_dws_src_line(src);
        if ((ro <= cur_rel) || (ro >= sz) || (f <= 0) || (l <= 0) || ((f == cur_file) && (l == cur_line))) {
            xa_be_wasm_dw_line_stmts(tail(stmts), sz, cur_rel, cur_file, cur_line, acc)
        } else {
            let a1 = (if (f == cur_file) { acc } else { cons(xa_dw_uleb(f), cons(xa_dw_u8(4), acc)) });
            let a2 = if (l == cur_line) {
                a1
            } else {
                cons(xa_dw_sleb(al_wrap((l - cur_line))), cons(xa_dw_u8(3), a1))
            };
            let a3 = cons(xa_dw_u8(1), cons(xa_dw_uleb(al_wrap((ro - cur_rel))), cons(xa_dw_u8(2), a2)));
            xa_be_wasm_dw_line_stmts(tail(stmts), sz, ro, f, l, a3)
        }
    }
}

/// Emit `.debug_line` sequences for all subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
// local
fn xa_be_wasm_dw_line_seqs(subs: Val, acc: Val) -> Val {
    if subs.is_none() {
        xa_dw_join(reverse(acc))
    } else {
        let s = head(subs);
        let f = nth(1, s);
        let l = nth(2, s);
        let low = nth(3, s);
        let sz = nth(4, s);
        let stmts = nth(5, s);
        let a0 = cons(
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
        );
        let sr = xa_be_wasm_dw_line_stmts(stmts, sz, 0, f, l, a0);
        let a1 = cons(
            xa_dw_u8(1),
            cons(
                xa_dw_u8(1),
                cons(xa_dw_u8(0), cons(xa_dw_uleb(al_wrap((sz - head(sr)))), cons(xa_dw_u8(2), tail(sr))))
            )
        );
        xa_be_wasm_dw_line_seqs(tail(subs), a1)
    }
}

/// Build DWARF v4 `.debug_line` payload for `subs` and source file list `usrcs`.
// local
fn xa_be_wasm_dw_line(subs: Val, usrcs: Val) -> Val {
    let files = (if usrcs.is_none() { vec!["<alien>"] } else { usrcs });
    let pro = xa_dw_join(
        vec![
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
    );
    let prog = xa_be_wasm_dw_line_seqs(subs, None);
    let ulen = al_wrap((al_wrap((6 + pro.len())) + prog.len()));
    xa_dw_join(vec![xa_dw_u32(ulen), xa_dw_u16(4), xa_dw_u32(pro.len()), pro, prog])
}

/// Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
/// when `-g` (`dbg`) is active; returns `nil` (zero bytes) when `dbg` is `nil`.
// !caps: (!fs-ro !try)
pub fn xa_be_wasm_dwarf_customs(funcs: Val, all_names: Val, dbg_rows: Val, nimp: Val, u_start: Val, u_end: Val, remap: Val, dbg: Val) -> Val {
    if dbg.is_none() {
        None
    } else {
        let disp = xa_dw_display(dbg);
        let cdir = al_at(disp, 0);
        let usrcs = al_at(disp, 1);
        let scan = xa_dw_scan_sources(nth(1, dbg));
        let lmap = al_at(scan, 0);
        let spans = xa_obj_wasm_code_spans(funcs);
        let kept = xa_be_wasm_keep_names(all_names, 0, remap, None);
        let fnames = xa_be_wasm_drop_n(kept, nimp);
        let uset = xa_be_wasm_dw_user_set(u_start, u_end, remap, HashMap::new());
        let subs = xa_be_wasm_dw_subs(spans, fnames, dbg_rows, uset, lmap, nimp, None);
        let bnds = (if subs.is_none() { cons(0, 0) } else { xa_be_wasm_dw_bounds(subs, nth(3, head(subs)), 0) });
        let cu_lo = head(bnds);
        let cu_sz = al_wrap((tail(bnds) - cu_lo));
        let st0 = vec![map_put(HashMap::new(), "", 0), vec![xa_dw_u8(0)], 1];
        let p0 = xa_be_wasm_dw_str(xa_dw_producer(), st0);
        let p1 = xa_be_wasm_dw_str((if pairp(usrcs) { head(usrcs) } else { "<alien>" }), tail(p0));
        let p2 = xa_be_wasm_dw_str(cdir, tail(p1));
        let sd = xa_be_wasm_dw_sub_dies(subs, tail(p2), None);
        let cu_die = xa_dw_join(
            vec![
                xa_dw_u8(1),
                xa_dw_u32(head(p0)),
                xa_dw_u16(xa_dw_lang()),
                xa_dw_u32(head(p1)),
                xa_dw_u32(head(p2)),
                xa_dw_u32(0),
                xa_dw_u32(cu_lo),
                xa_dw_u32(cu_sz)
            ]
        );
        let body = xa_dw_join(cons(cu_die, xa_append_fast(head(sd), vec![xa_dw_u8(0)])));
        let info = xa_dw_join(vec![xa_dw_u32(al_wrap((7 + body.len()))), xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(4), body]);
        let abbrev = xa_be_wasm_dw_abbrev();
        let line = xa_be_wasm_dw_line(subs, usrcs);
        let dstr = xa_dw_join(reverse(nth(1, tail(sd))));
        vec![
            vec![".debug_abbrev", abbrev],
            vec![".debug_info", info],
            vec![".debug_line", line],
            vec![".debug_str", dstr]
        ]
    }
}

/// AIR fixture testing indexed `mchk-skip` firing on same-width RMW and NOT firing on mixed-width accesses.
// local
fn xa_be_wasm_p4_mchk_fixture() -> Val {
    vec![
        sym("air-module"),
        sym("wasmp4mchk"),
        vec![
            sym("func"),
            sym("rmw_same"),
            vec![vec![sym("p"), sym("ptr")], vec![sym("i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("read"), sym("write"), sym("trap")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("p"), sym("ptr")], vec![sym("i"), sym("i64")]],
                vec![
                    sym("="),
                    vec![sym("x"), sym("i64")],
                    vec![
                        sym("l.loadx"),
                        vec![sym("type"), sym("i64")],
                        sym("p"),
                        sym("i"),
                        vec![sym("i"), 8],
                        vec![sym("i"), 16]
                    ]
                ],
                vec![sym("="), vec![sym("y"), sym("i64")], vec![sym("l.add"), sym("x"), vec![sym("i"), 1]]],
                vec![
                    sym("l.storex"),
                    vec![sym("type"), sym("i64")],
                    sym("p"),
                    sym("i"),
                    vec![sym("i"), 8],
                    vec![sym("i"), 16],
                    sym("y")
                ],
                vec![sym("ret"), sym("y")]
            ]
        ],
        vec![
            sym("func"),
            sym("rmw_diff"),
            vec![vec![sym("p"), sym("ptr")], vec![sym("i"), sym("i64")], vec![sym("j"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("read"), sym("write"), sym("trap")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("p"), sym("ptr")], vec![sym("i"), sym("i64")], vec![sym("j"), sym("i64")]],
                vec![
                    sym("="),
                    vec![sym("x"), sym("i64")],
                    vec![
                        sym("l.loadx"),
                        vec![sym("type"), sym("i64")],
                        sym("p"),
                        sym("i"),
                        vec![sym("i"), 8],
                        vec![sym("i"), 16]
                    ]
                ],
                vec![sym("="), vec![sym("y"), sym("i64")], vec![sym("l.add"), sym("x"), vec![sym("i"), 1]]],
                vec![
                    sym("l.storex"),
                    vec![sym("type"), sym("i64")],
                    sym("p"),
                    sym("j"),
                    vec![sym("i"), 8],
                    vec![sym("i"), 16],
                    sym("y")
                ],
                vec![sym("ret"), sym("y")]
            ]
        ],
        vec![
            sym("func"),
            sym("mix_idx"),
            vec![vec![sym("p"), sym("ptr")], vec![sym("i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("read"), sym("write"), sym("trap")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("p"), sym("ptr")], vec![sym("i"), sym("i64")]],
                vec![
                    sym("="),
                    vec![sym("b"), sym("i8")],
                    vec![
                        sym("l.loadx"),
                        vec![sym("type"), sym("i8")],
                        sym("p"),
                        sym("i"),
                        vec![sym("i"), 1],
                        vec![sym("i"), 16]
                    ]
                ],
                vec![
                    sym("="),
                    vec![sym("x"), sym("i64")],
                    vec![sym("l.zext"), vec![sym("type"), sym("i64")], sym("b")]
                ],
                vec![
                    sym("l.storex"),
                    vec![sym("type"), sym("i64")],
                    sym("p"),
                    sym("i"),
                    vec![sym("i"), 1],
                    vec![sym("i"), 16],
                    sym("x")
                ],
                vec![sym("ret"), sym("x")]
            ]
        ],
        vec![
            sym("func"),
            sym("mix_fix"),
            vec![vec![sym("p"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), vec![sym("effects"), sym("read"), sym("write"), sym("trap")], vec![sym("caps")]],
            vec![
                sym("block"),
                sym("entry"),
                vec![vec![sym("p"), sym("ptr")]],
                vec![
                    sym("="),
                    vec![sym("b"), sym("i8")],
                    vec![sym("l.load"), vec![sym("type"), sym("i8")], sym("p"), vec![sym("i"), 16]]
                ],
                vec![
                    sym("="),
                    vec![sym("x"), sym("i64")],
                    vec![sym("l.zext"), vec![sym("type"), sym("i64")], sym("b")]
                ],
                vec![sym("l.store"), vec![sym("type"), sym("i64")], sym("p"), vec![sym("i"), 16], sym("x")],
                vec![sym("ret"), sym("x")]
            ]
        ]
    ]
}

/// Count `mchk-skip` entries for AIR function `fn`.
// local
fn xa_be_wasm_p4_skip_cnt(fn_: Val) -> Val {
    let mc = map_put(HashMap::new(), "nogc", HashMap::new());
    let fx = xa_be_wasm_mk_fx(fn_, None, None, None, mc);
    let sk = fx.get("mchk-skip");
    if sk.is_none() {
        0
    } else {
        sk.len()
    }
}

/// Unit self-test for `xa-be-wasm-peep-opt` (`prev-bool` soundness) and `xa-be-wasm-dedup-loop` (strict immutable allowlist).
// local
fn xa_be_wasm_p6_peep_dedup_selftest() -> Val {
    let p1 = xa_be_wasm_peep_opt(vec![32, 69, 65, 0, 114, 69, 69, 11], 70);
    let p2 = xa_be_wasm_peep_opt(vec![65, 69, 65, 0, 26, 69, 69, 11], 1);
    let p3 = xa_be_wasm_peep_opt(vec![32, 0, 40, 2, 80, 65, 0, 106, 69, 69, 11], 1);
    let p4 = xa_be_wasm_peep_opt(vec![32, 0, 32, 1, 72, vec![sym("tbr")], 69, 69, 11], 2);
    let p5 = xa_be_wasm_peep_opt(vec![32, 0, 65, 0, 70, 69, 69, 11], 1);
    let p6 = xa_be_wasm_peep_opt(vec![32, 0, 65, 0, 70, vec![sym("dbg"), 42], 69, 69, 11], 1);
    let dd = xa_be_wasm_dedup_loop(
        vec![
            vec![50],
            vec![0, "rt_d_aead_hw_flags"],
            vec![46, 0],
            vec![50],
            vec![0, "rt_d_sha512_hw_flags"],
            vec![46, 0],
            vec![50],
            vec![0, "rt_d_sslot_hdr"],
            vec![46, 0],
            vec![50],
            vec![0, "rt_d_sym_t_obj"],
            vec![46, 0],
            vec![50],
            vec![0, "xbw_dr_0"],
            vec![46, 0],
            vec![50],
            vec![0, "xbw_dr_1"],
            vec![46, 0],
            vec![50],
            vec![0, "xstr_1"],
            vec![46, 42],
            vec![50],
            vec![0, "xstr_2"],
            vec![46, 42],
            vec![50],
            vec![0, "xbw_df64_0"],
            vec![46, 123],
            vec![50],
            vec![0, "xbw_df64_1"],
            vec![46, 123]
        ],
        0,
        HashMap::new(),
        HashMap::new(),
        None
    );
    let al = tail(dd);
    if (!(p1 == vec![32, 69, 69, 69, 11])) {
        panic!("{}", concat("p6 peep M1 local.get 69 failed: ", format_sexp(p1)));
    } else if (!(p2 == vec![65, 69, 69, 69, 11])) {
        panic!("{}", concat("p6 peep M1 i32.const -59 failed: ", format_sexp(p2)));
    } else if (!(p3 == vec![32, 0, 40, 2, 80, 69, 69, 11])) {
        panic!("{}", concat("p6 peep M1 i32.load off=80 failed: ", format_sexp(p3)));
    } else if (!(p4 == vec![32, 0, 32, 1, 72, vec![sym("tbr")], 69, 69, 11])) {
        panic!("{}", concat("p6 peep M1 tbr failed: ", format_sexp(p4)));
    } else if (!(p5 == vec![32, 0, 69, 11])) {
        panic!("{}", concat("p6 peep M1 genuine i32.eq fold failed: ", format_sexp(p5)));
    } else if (!(p6 == vec![32, 0, 69, vec![sym("dbg"), 42], 11])) {
        panic!("{}", concat("p6 peep M1 dbg fold failed: ", format_sexp(p6)));
    } else if ((!al.get("rt_d_sha512_hw_flags").is_none()) ||
        (!al.get("rt_d_sslot_hdr").is_none()) ||
        (!al.get("rt_d_sym_t_obj").is_none()) ||
        (!al.get("xbw_dr_1").is_none())) {
        panic!("{}", concat("p6 dedup M2 collapsed mutable data: ", format_sexp(al)));
    } else if (!((al.get("xstr_2") == "xstr_1") && (al.get("xbw_df64_1") == "xbw_df64_0"))) {
        panic!("{}", concat("p6 dedup M2 missed immutable dedup: ", format_sexp(al)));
    } else if (!al_truthy(&(xa_be_wasm_wave2_selftest()))) {
        panic!("{}", "wasm wave2 selftest failed");
    } else {
        true
    }
}

/// CLI self-test (`alien-compiler --call xa-be-wasm-p4-selftest-cli`) verifying indexed check skip, mixed-width guard,
/// compile-time shadow-stack capacity fail-closed check, peephole `prev-bool` soundness, and strict immutable dedup.
// !caps: (!io !try)
pub fn xa_be_wasm_p4_selftest_cli() -> Val {
    let parsed = xa_air_parse_mod(xa_be_wasm_p4_mchk_fixture());
    let m = (if al_truthy(&(xa_air_err_p(parsed))) { panic!("{}", tail(parsed)) } else { tail(parsed) });
    let chk = xa_air_verify_mod_opts(m, true);
    let fs = if al_truthy(&(head(chk))) {
        xa_air_mod_funcs(m)
    } else {
        panic!("{}", xa_air_drv_join_errs(nth(1, chk), ""))
    };
    let c_same = xa_be_wasm_p4_skip_cnt(nth(0, fs));
    let c_diff = xa_be_wasm_p4_skip_cnt(nth(1, fs));
    let c_mixi = xa_be_wasm_p4_skip_cnt(nth(2, fs));
    let c_mixf = xa_be_wasm_p4_skip_cnt(nth(3, fs));
    let mc_cmp = map_put(HashMap::new(), "wo", map_put(HashMap::new(), "compact", true));
    let mc_def = map_put(HashMap::new(), "wo", HashMap::new());
    let _1 = if ((c_same == 1) && (c_diff == 0) && (c_mixi == 0) && (c_mixf == 0)) {
        true
    } else {
        panic!("{}", concat("p4 mchk-skip mismatch: ", format_sexp(vec![c_same, c_diff, c_mixi, c_mixf])))
    };
    let _2 = xa_be_wasm_q_check_cap(16, mc_cmp);
    let _3 = xa_be_wasm_q_check_cap(20000, mc_def);
    let _4 = xa_be_wasm_p6_peep_dedup_selftest();
    let r_cmp = xa_try(
        (|| {
            xa_be_wasm_q_check_cap(20000, mc_cmp)
        })
    );
    let r_def = xa_try(
        (|| {
            xa_be_wasm_q_check_cap(150000, mc_def)
        })
    );
    if (al_eq(al_at(r_cmp, 0), sym("err")) && al_eq(al_at(r_def, 0), sym("err"))) {
        print("[PASS] wasm p4 mchk-skip + mixed-width + shadow-cap + p6 peep/dedup self-test");
        0
    } else {
        panic!("{}", concat("p4 shadow-cap guard did not fail closed: ", format_sexp(vec![r_cmp, r_def])));
    }
}

/// Scan NUL-separated `/proc/self/environ` buffer `buf` for `key` (including `=`) and return its value or nil.
// local
fn xa_be_wasm_env_find(buf: Val, pos: Val, n: Val, key: Val, klen: Val) -> Val {
    if (pos >= n) {
        None
    } else {
        let z = string_find(buf, bytes_byte(0), pos);
        let end = (if (z < 0) { n } else { z });
        if ((al_wrap((end - pos)) >= klen) && al_truthy(&(string_eq_at(buf, pos, key)))) {
            (&buf[al_wrap((pos + klen))..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            xa_be_wasm_env_find(buf, al_wrap((end + 1)), n, key, klen)
        }
    }
}

/// Overflow-safe decimal integer parser returning -1 on empty/non-digit, saturating above 64 to 65.
// local
fn xa_be_wasm_parse_u64_pos(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        if (n == 0) {
            -1
        } else {
            acc
        }
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            let nxt = (if (acc > 64) { 65 } else { al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))) });
            xa_be_wasm_parse_u64_pos(s, al_wrap((i + 1)), n, nxt)
        } else {
            -1
        }
    }
}

/// Strip trailing ASCII whitespace/CR/LF bytes from string `s`.
// local
fn xa_be_wasm_trim_ws(s: Val) -> Val {
    let n = s.len();
    if ((n > 0) &&
        al_truthy(&({
            let c = al_at(s, al_wrap((n - 1)));
            ((c == 10) || ((c == 13) || ((c == 32) || (c == 9))))
        }))) {
        xa_be_wasm_trim_ws((&s[0..al_wrap((n - 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        s
    }
}

/// Detect host CPU count on Darwin via `sysctl -n hw.ncpu` when `/proc/cpuinfo` is absent (0 on Linux/failure).
// !caps: (!fs-ro !exec !try)
pub fn xa_be_wasm_detect_darwin_cpus() -> Val {
    let ci = xa_try(
        (|| {
            read_file("/proc/cpuinfo")
        })
    );
    if (al_eq(al_at(ci, 0), sym("ok")) && stringp(al_at(ci, 1))) {
        0
    } else {
        let sr = xa_try(
            (|| {
                sys_exec(vec!["/usr/sbin/sysctl", "-n", "hw.ncpu"], "")
            })
        );
        if (!(al_eq(al_at(sr, 0), sym("ok")) && (al_at(al_at(sr, 1), 0) == 0))) {
            0
        } else {
            let s = xa_be_wasm_trim_ws(al_at(al_at(sr, 1), 1));
            let n = xa_be_wasm_parse_u64_pos(s, 0, s.len(), 0);
            if (n < 1) {
                0
            } else if (n > 16) {
                16
            } else {
                n
            }
        }
    }
}

/// Read `ALIEN_PAR_WORKERS` (via `/proc/self/environ` on Linux or `/bin/sh` when procfs is absent) with Darwin `sysctl` fallback.
// !caps: (!fs-ro !exec !try)
pub fn xa_be_wasm_read_par_workers() -> Val {
    let pr = xa_try(
        (|| {
            read_file("/proc/self/environ")
        })
    );
    let v = if (al_eq(al_at(pr, 0), sym("ok")) && stringp(al_at(pr, 1))) {
        xa_be_wasm_env_find(al_at(pr, 1), 0, (al_at(pr, 1)).len(), "ALIEN_PAR_WORKERS=", 18)
    } else {
        {
            let sr = xa_try(
                (|| {
                    sys_exec(vec!["/bin/sh", "-c", "printf '%s' \"$ALIEN_PAR_WORKERS\""], "")
                })
            );
            if (al_eq(al_at(sr, 0), sym("ok")) && (al_at(al_at(sr, 1), 0) == 0)) {
                al_at(al_at(sr, 1), 1)
            } else {
                None
            }
        }
    };
    let n = (if (v.is_none() || (v.len() == 0)) { 0 } else { xa_be_wasm_parse_u64_pos(v, 0, v.len(), 0) });
    if (n > 64) {
        64
    } else if (n >= 1) {
        n
    } else {
        xa_be_wasm_detect_darwin_cpus()
    }
}

/// Choose parallel worker count for `n` Wasm32 work items honoring `par-workers` in `mc`.
// local
fn xa_be_wasm_choose_workers(n: Val, mc: Val) -> Val {
    let w = mc.get("par-workers");
    if (numberp(w) && (w == 1)) {
        1
    } else if (numberp(w) && (w >= 2)) {
        if (w < n) {
            w
        } else {
            n
        }
    } else {
        xa_air_choose_nchunks(n, None)
    }
}

/// Pre-intern one AIR operand into `mc` so parallel workers share read-only constant tables.
// local
fn xa_be_wasm_preintern_op(op: Val, boxed: Val, dm: Val, rt_p: Val, mc: Val) -> Val {
    let tag = xa_air_v_op_tag(op);
    let a1 = xa_air_v_op_arg1(op);
    if (al_eq(tag, sym("imm-i")) && al_truthy(&(boxed)) && (!al_truthy(&(xa_be_a64_fixnum_fits(a1))))) {
        tail(xa_be_wasm_int_val(a1, mc, None))
    } else if (al_eq(tag, sym("imm-f")) && al_truthy(&(boxed))) {
        tail(xa_be_wasm_static_f64_box(xa_be_wasm_fbits(a1), mc, None))
    } else if al_eq(tag, sym("imm-sym")) {
        tail(xa_be_wasm_sym_const(a1.to_string(), mc, None))
    } else if al_eq(tag, sym("imm-str")) {
        tail(xa_be_wasm_str_const(a1, mc, None))
    } else if al_eq(tag, sym("imm-data")) {
        let entry = (if dm.is_none() { None } else { dm.get(a1) });
        if entry.is_none() {
            mc
        } else {
            let k = nth(0, entry);
            if ((k == "u8-vec") || (k == "i32-vec") || (k == "i64-vec")) {
                mc
            } else {
                tail(xa_be_wasm_data_const(a1, boxed, map_put(map_put(HashMap::new(), "dm", dm), "rt-p", rt_p), mc, None))
            }
        }
    } else {
        mc
    }
}

/// Pre-intern a list of AIR operands into `mc`.
// local
fn xa_be_wasm_preintern_ops(ops: Val, boxed: Val, dm: Val, rt_p: Val, mc: Val) -> Val {
    if ops.is_none() {
        mc
    } else {
        xa_be_wasm_preintern_ops(tail(ops), boxed, dm, rt_p, xa_be_wasm_preintern_op(head(ops), boxed, dm, rt_p, mc))
    }
}

/// Pre-intern constant operands of block instructions `i..n-1` into `mc`.
// local
fn xa_be_wasm_preintern_insts(insts: Val, i: Val, n: Val, dm: Val, rt_p: Val, mc: Val) -> Val {
    if (i >= n) {
        mc
    } else {
        let ins = xa_air_v_inst_at(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let boxed = ((op == "h.const") || (op == "h.box"));
        xa_be_wasm_preintern_insts(insts, al_wrap((i + 1)), n, dm, rt_p, xa_be_wasm_preintern_ops(xa_air_inst_args(ins), boxed, dm, rt_p, mc))
    }
}

/// Pre-intern constant operands across blocks `bi..nb-1` of one function into `mc`.
// local
fn xa_be_wasm_preintern_blks(blks: Val, bi: Val, nb: Val, dm: Val, rt_p: Val, mc: Val) -> Val {
    if (bi >= nb) {
        mc
    } else {
        let b = xa_air_v_blk_at(blks, bi);
        let insts = xa_air_blk_insts(b);
        let mc1 = xa_be_wasm_preintern_insts(insts, 0, xa_air_v_ninsts(insts), dm, rt_p, mc);
        let tm = xa_air_blk_term(b);
        let mc2 = if tm.is_none() {
            mc1
        } else {
            xa_be_wasm_preintern_ops(xa_air_term_args(tm), None, dm, rt_p, mc1)
        };
        xa_be_wasm_preintern_blks(blks, al_wrap((bi + 1)), nb, dm, rt_p, mc2)
    }
}

/// Deterministically pre-intern constant operands across `fns` in module order before parallel lowering.
// local
fn xa_be_wasm_preintern_fns(fns: Val, dm: Val, rt_p: Val, mc: Val) -> Val {
    if fns.is_none() {
        mc
    } else {
        let blks = xa_air_fn_blocks(head(fns));
        xa_be_wasm_preintern_fns(tail(fns), dm, rt_p, xa_be_wasm_preintern_blks(blks, 0, xa_air_v_nblks(blks), dm, rt_p, mc))
    }
}

/// Worker inner loop compiling one LPT bucket of `(idx . fn)` pairs against read-only `mc`.
// local
fn xa_be_wasm_par_compile_loop(items: Val, dm: Val, flm: Val, rt_p: Val, mc: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        let r = xa_be_wasm_compile_fn(tail(it), dm, flm, rt_p, mc);
        xa_be_wasm_par_compile_loop(tail(items), dm, flm, rt_p, mc, cons(cons(head(it), (if al_eq(tail(r), mc) { head(r) } else { None })), acc))
    }
}

/// `pmap-vec` worker compiling one LPT chunk of AIR functions into Wasm records.
pub fn xa_be_wasm_par_compile_chunk(task: Val) -> Val {
    let sh = tail(task);
    xa_be_wasm_par_compile_loop(head(task), nth(0, sh), nth(1, sh), nth(2, sh), nth(3, sh), None)
}

/// Collect non-empty index-sorted chunk result lists from a `pmap-vec` output vector.
// local
fn xa_be_wasm_par_collect_runs(res_vec: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        let ps = al_vec_ref(res_vec, i);
        xa_be_wasm_par_collect_runs(res_vec, al_wrap((i + 1)), n, (if ps.is_none() { acc } else { cons(ps, acc) }))
    }
}

/// Reassemble compiled records in `0..n-1` order, recompiling any rare `mc`-mutating function sequentially.
// local
fn xa_be_wasm_par_merge_compile(pairs: Val, fns_vec: Val, dm: Val, flm: Val, rt_p: Val, mc: Val, acc: Val) -> Val {
    if pairs.is_none() {
        cons(acc, mc)
    } else {
        let p = head(pairs);
        let rec = tail(p);
        if (!rec.is_none()) {
            xa_be_wasm_par_merge_compile(tail(pairs), fns_vec, dm, flm, rt_p, mc, cons(rec, acc))
        } else {
            let r = xa_be_wasm_compile_fn(al_vec_ref(fns_vec, head(p)), dm, flm, rt_p, mc);
            xa_be_wasm_par_merge_compile(tail(pairs), fns_vec, dm, flm, rt_p, tail(r), cons(head(r), acc))
        }
    }
}

/// Compile AIR functions to Wasm records using deterministic LPT `pmap-vec` waves when large enough.
pub fn xa_be_wasm_compile_fns_par(fns: Val, dm: Val, flm: Val, rt_p: Val, mc: Val) -> Val {
    if fns.is_none() {
        cons(None, mc)
    } else {
        let tg = xa_air_opt_par_tag_all(fns, 0, None, 0);
        let n = nth(1, tg);
        let tw = nth(2, tg);
        if ((n < 16) || (tw < 160)) {
            xa_be_wasm_compile_fns(fns, dm, flm, rt_p, mc, None)
        } else {
            let mc1 = xa_be_wasm_preintern_fns(fns, dm, rt_p, mc);
            let nw = xa_be_wasm_choose_workers(n, mc1);
            if (nw <= 1) {
                xa_be_wasm_compile_fns(fns, dm, flm, rt_p, mc1, None)
            } else {
                let buckets = xa_air_opt_par_lpt_buckets(nth(0, tg), nw);
                let tasks = xa_air_opt_par_mk_tasks(buckets, vec![dm, flm, rt_p, mc1], None);
                let res_vec = pmap_vec(xa_be_wasm_par_compile_chunk, tasks);
                let merged = xa_air_opt_par_merge_runs_idx(xa_be_wasm_par_collect_runs(res_vec, 0, res_vec.len(), None));
                xa_be_wasm_par_merge_compile(merged, xa_air_list_to_vec(fns), dm, flm, rt_p, mc1, None)
            }
        }
    }
}

/// True for pure side-effect-free 1-push opcodes whose output followed by `drop` can be elided.
// local
fn xa_be_wasm_peep_pure_push_p(op: Val) -> Val {
    ((op == 32) || ((op == 35) || ((op >= 65) && (op <= 68))))
}

/// Match `i32.const 0` (`65 0`) followed (across `(dbg src)`) by `i32.eq`, identity binop, `i32.ne+(br_if|if)`, or `drop`.
// local
fn xa_be_wasm_peep_i32z(rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
    let r = head(sk);
    if (!(pairp(r) && (!pairp(head(r))))) {
        None
    } else {
        let op2 = head(r);
        if (op2 == 70) {
            vec![tail(r), sym("eqz"), cons(69, tail(sk))]
        } else if ((op2 == 106) ||
            (op2 == 107) ||
            (op2 == 114) ||
            (op2 == 115) ||
            (op2 == 116) ||
            (op2 == 117) ||
            (op2 == 118) ||
            (op2 == 26)) {
            vec![tail(r), None, tail(sk)]
        } else if (op2 == 71) {
            let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r), tail(sk));
            let r2 = head(sk2);
            if (pairp(r2) && (!pairp(head(r2))) && ((head(r2) == 13) || (head(r2) == 4))) {
                vec![r2, None, tail(sk2)]
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Match `i64.const 0` (`66 0`) followed (across `(dbg src)`) by `i64.eq`, `i64.ne` (+ `i32.eqz`/`if..else`), identity binop, or `drop`.
// local
fn xa_be_wasm_peep_i64z(rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
    let r = head(sk);
    if (!(pairp(r) && (!pairp(head(r))))) {
        None
    } else {
        let op2 = head(r);
        if (op2 == 81) {
            vec![tail(r), sym("bool"), cons(80, tail(sk))]
        } else if ((op2 == 124) ||
            (op2 == 125) ||
            (op2 == 132) ||
            (op2 == 133) ||
            (op2 == 134) ||
            (op2 == 135) ||
            (op2 == 136) ||
            (op2 == 26)) {
            vec![tail(r), None, tail(sk)]
        } else if (op2 == 82) {
            let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r), tail(sk));
            let r2 = head(sk2);
            if (pairp(r2) && (!pairp(head(r2))) && (head(r2) == 69)) {
                vec![tail(r2), sym("bool"), cons(80, tail(sk2))]
            } else if (pairp(r2) &&
                (!pairp(head(r2))) &&
                (head(r2) == 4) &&
                pairp(tail(r2)) &&
                (!pairp(head(tail(r2))))) {
                let sp = xa_be_wasm_peep_split_if(tail(tail(r2)), 0, None, None, None);
                if sp.is_none() {
                    vec![tail(r), sym("i64ne0"), cons(82, cons(0, cons(66, tail(sk))))]
                } else {
                    let reord = xa_append_fast(nth(1, sp), cons(5, xa_append_fast(nth(0, sp), cons(11, nth(2, sp)))));
                    vec![cons(4, cons(head(tail(r2)), reord)), sym("bool"), cons(80, tail(sk2))]
                }
            } else {
                vec![tail(r), sym("i64ne0"), cons(82, cons(0, cons(66, tail(sk))))]
            }
        } else {
            None
        }
    }
}

/// Match `i32.eqz; i32.eqz` when top-of-stack is already boolean (`0`/`1`), preserving `(dbg src)` markers.
// local
fn xa_be_wasm_peep_eqz_bool(rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
    let r = head(sk);
    if (pairp(r) && (!pairp(head(r))) && (head(r) == 69)) {
        vec![tail(r), sym("bool"), tail(sk)]
    } else {
        None
    }
}

/// Match `i32.eqz; i32.eqz` followed (across `(dbg src)`) by `br_if` or `if`.
// local
fn xa_be_wasm_peep_eqz2(rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
    let r = head(sk);
    if (!(pairp(r) && (!pairp(head(r))) && (head(r) == 69))) {
        None
    } else {
        let sk2 = xa_obj_wasm_pp_skip_dbg(tail(r), tail(sk));
        let r2 = head(sk2);
        if (pairp(r2) && (!pairp(head(r2))) && ((head(r2) == 13) || (head(r2) == 4))) {
            vec![r2, None, tail(sk2)]
        } else {
            None
        }
    }
}

/// Split body after `if <bt>` into `(list A-fwd B-fwd after-end)` if a depth-0 `else` exists, else `nil`.
// local
fn xa_be_wasm_peep_split_if(xs: Val, d: Val, has_else: Val, a_rev: Val, cur: Val) -> Val {
    if xs.is_none() {
        None
    } else if pairp(head(xs)) {
        xa_be_wasm_peep_split_if(tail(xs), d, has_else, a_rev, cons(head(xs), cur))
    } else {
        let op = head(xs);
        if ((d == 0) && (op == 5)) {
            if al_truthy(&(has_else)) {
                None
            } else {
                xa_be_wasm_peep_split_if(tail(xs), 0, true, cur, None)
            }
        } else if ((d == 0) && (op == 11)) {
            if al_truthy(&(has_else)) {
                vec![reverse(a_rev), reverse(cur), tail(xs)]
            } else {
                None
            }
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(op, tail(xs), cons(op, cur));
            let d2 = (if ((op == 2) || (op == 3) || (op == 4) || (op == 6)) { al_wrap((d + 1)) } else { (if ((op == 11) || (op == 24)) { al_wrap((d - 1)) } else { d }) });
            xa_be_wasm_peep_split_if(head(cp), d2, has_else, a_rev, tail(cp))
        }
    }
}

/// Match `i32.eqz; if <bt> A else B end` -> `if <bt> B else A end`, splicing `if <bt>` back into `xs` for `cstk` parity.
// local
fn xa_be_wasm_peep_eqz_if(rest: Val, acc: Val) -> Val {
    let sk = xa_obj_wasm_pp_skip_dbg(rest, acc);
    let r = head(sk);
    if (!(pairp(r) && (!pairp(head(r))) && (head(r) == 4) && pairp(tail(r)) && (!pairp(head(tail(r)))))) {
        None
    } else {
        let sp = xa_be_wasm_peep_split_if(tail(tail(r)), 0, None, None, None);
        if sp.is_none() {
            None
        } else {
            let reord = xa_append_fast(nth(1, sp), cons(5, xa_append_fast(nth(0, sp), cons(11, nth(2, sp)))));
            vec![cons(4, cons(head(tail(r)), reord)), None, tail(sk)]
        }
    }
}

/// True when `prev-op` proves top-of-stack is already a `0`/`1` boolean.
// local
fn xa_be_wasm_peep_bool_p(prev_op: Val) -> Val {
    (
        al_eq(prev_op, sym("bool")) ||
        (
            al_eq(prev_op, sym("eqz")) ||
            (al_eq(prev_op, sym("i64ne0")) || (pairp(prev_op) && al_eq(head(prev_op), sym("inv"))))
        )
    )
}

/// Classify normal emitted opcode `op` for downstream peepholes without ever inspecting raw immediate bytes.
// local
fn xa_be_wasm_peep_next_prev(op: Val) -> Val {
    if (op == 69) {
        sym("eqz")
    } else if (xa_obj_wasm_pp_inv_cmp(op) >= 0) {
        cons(sym("inv"), op)
    } else if ((op >= 69) && (op <= 102)) {
        sym("bool")
    } else if al_truthy(&(xa_obj_wasm_pp_noreturn_p(op))) {
        sym("noret")
    } else {
        None
    }
}

/// Pass 2 of bytecode peephole: fold zero/tag comparisons, extends, `if; br; end`, `br_if 0; br L; end`, `unreachable`, `nop`, and pure-push+`drop`.
// local
fn xa_be_wasm_peep_bytes(xs: Val, prev_op: Val, cstk: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if pairp(head(xs)) {
        xa_be_wasm_peep_bytes(tail(xs), (if al_eq(head(head(xs)), sym("dbg")) { prev_op } else { None }), cstk, cons(head(xs), acc))
    } else if (head(xs) == 1) {
        xa_be_wasm_peep_bytes(tail(xs), prev_op, cstk, acc)
    } else if ((head(xs) == 0) && al_eq(prev_op, sym("noret"))) {
        xa_be_wasm_peep_bytes(tail(xs), sym("noret"), cstk, acc)
    } else {
        let op = head(xs);
        let rest = tail(xs);
        let m = (if ((op == 65) && pairp(rest) && (!pairp(head(rest))) && (head(rest) == 0)) { xa_be_wasm_peep_i32z(tail(rest), acc) } else { (if ((op == 65) &&
            pairp(rest) &&
            (!pairp(head(rest))) &&
            (((head(rest) == 1) && al_truthy(&(xa_be_wasm_peep_bool_p(prev_op)))) || (head(rest) == 127))) { xa_be_wasm_peep_and_id(113, (if (head(rest) == 1) { prev_op } else { None }), tail(rest), acc) } else { (if ((op == 66) && pairp(rest) && (!pairp(head(rest))) && (head(rest) == 0)) { {
            let m0 = xa_be_wasm_peep_i64z(tail(rest), acc);
            if (!m0.is_none()) {
                m0
            } else {
                xa_be_wasm_peep_i64_const(rest, acc)
            }
        } } else { (if ((op == 66) && pairp(rest) && (!pairp(head(rest))) && (head(rest) == 127)) { {
            let m0 = xa_be_wasm_peep_and_id(131, None, tail(rest), acc);
            if (!m0.is_none()) {
                m0
            } else {
                xa_be_wasm_peep_i64_const(rest, acc)
            }
        } } else { (if (op == 66) { {
            let m0 = xa_be_wasm_peep_i64and_ne0(rest, acc);
            if (!m0.is_none()) {
                vec![head(m0), None, tail(m0)]
            } else {
                xa_be_wasm_peep_i64_const(rest, acc)
            }
        } } else { (if (op == 167) { xa_be_wasm_peep_wrap_ext(rest, acc) } else { (if ((op == 172) || (op == 173)) { {
            let m0 = xa_be_wasm_peep_ext_z(rest, acc);
            if (!m0.is_none()) {
                vec![head(m0), head(tail(m0)), tail(tail(m0))]
            } else {
                let m1 = xa_be_wasm_peep_ext_dup(op, rest, acc);
                if (!m1.is_none()) {
                    m1
                } else {
                    xa_be_wasm_peep_narrow_unscale(rest, cons(op, acc))
                }
            }
        } } else { (if ((op >= 48) && (op <= 53)) { xa_be_wasm_peep_narrow_load(op, rest, acc) } else { (if ((op >= 194) && (op <= 196)) { xa_be_wasm_peep_ext_dup(op, rest, acc) } else { (if ((op == 91) || (op == 92) || (op == 97) || (op == 98)) { xa_be_wasm_peep_feq_eqz(op, rest, acc) } else { (if (op == 4) { xa_be_wasm_peep_if_br(rest, prev_op, acc) } else { (if (op == 13) { {
            let m0 = xa_be_wasm_peep_brif0_br(rest, cstk, prev_op, acc);
            if m0.is_none() {
                None
            } else {
                vec![head(m0), None, tail(m0)]
            }
        } } else { (if (op == 69) { {
            let m0 = if al_truthy(&(xa_be_wasm_peep_bool_p(prev_op))) {
                xa_be_wasm_peep_eqz_bool(rest, acc)
            } else {
                None
            };
            if (!m0.is_none()) {
                m0
            } else {
                let m1 = xa_be_wasm_peep_eqz2(rest, acc);
                if (!m1.is_none()) {
                    m1
                } else {
                    xa_be_wasm_peep_eqz_if(rest, acc)
                }
            }
        } } else { None }) }) }) }) }) }) }) }) }) }) }) }) });
        if (!m.is_none()) {
            xa_be_wasm_peep_bytes(nth(0, m), nth(1, m), cstk, nth(2, m))
        } else if al_truthy(&(xa_be_wasm_peep_pure_push_p(op))) {
            let after = head(xa_obj_wasm_pp_copy_imm(op, rest, None));
            let sk = xa_obj_wasm_pp_skip_dbg(after, acc);
            let r = head(sk);
            let pd = if (pairp(r) && (!pairp(head(r))) && (head(r) == 26)) {
                cons(tail(r), tail(sk))
            } else {
                xa_be_wasm_peep_push_drop(after, acc)
            };
            if (!pd.is_none()) {
                xa_be_wasm_peep_bytes(head(pd), None, cstk, tail(pd))
            } else {
                let cp = xa_obj_wasm_pp_copy_imm(op, rest, cons(op, acc));
                xa_be_wasm_peep_bytes(head(cp), None, cstk, tail(cp))
            }
        } else {
            let cp = xa_obj_wasm_pp_copy_imm(op, rest, cons(op, acc));
            let cstk2 = (if (op == 2) { cons((if (pairp(rest) && (!pairp(head(rest))) && (head(rest) == 64)) { 0 } else { 2 }), cstk) } else { (if (op == 3) { cons(1, cstk) } else { (if ((op == 4) || (op == 6)) { cons(2, cstk) } else { (if ((op == 11) || (op == 24)) { (if pairp(cstk) { tail(cstk) } else { None }) } else { cstk }) }) }) });
            xa_be_wasm_peep_bytes(head(cp), xa_be_wasm_peep_next_prev(op), cstk2, tail(cp))
        }
    }
}

/// Run sound post-lowering bytecode peepholes, common-suffix hoisting, and dead-void-block stripping on a resolved Wasm body.
pub fn xa_be_wasm_peep_opt(body: Val, np: Val) -> Val {
    let b0 = xa_be_wasm_peep_copy_fwd(body, np);
    let cnt = xa_be_wasm_peep_count(b0, HashMap::new(), HashMap::new(), HashMap::new());
    let b1 = xa_be_wasm_hoist_blk_suf(xa_be_wasm_peep_dead_rw(b0, np, nth(0, cnt), nth(1, cnt), nth(2, cnt), None));
    let b2 = xa_be_wasm_peep_bytes(b1, None, None, None);
    xa_be_wasm_peep_dead_blocks(b2)
}

/// Map local index `idx + k` -> valtype from declared local type list `locals`.
// local
fn xa_be_wasm_clr_lvt_map(locals: Val, idx: Val, m: Val) -> Val {
    if locals.is_none() {
        m
    } else {
        xa_be_wasm_clr_lvt_map(tail(locals), al_wrap((idx + 1)), map_put(m, idx, head(locals)))
    }
}

/// Intersect keys `ks` of definite-assignment map `m1` against `m2` into `acc`.
// local
fn xa_be_wasm_clr_inter_loop(ks: Val, m1: Val, m2: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let k = head(ks);
        xa_be_wasm_clr_inter_loop(tail(ks), m1, m2, (if m2.get(k).is_none() { acc } else { map_put(acc, k, true) }))
    }
}

/// Lattice meet of two definite-assignment sets (`'top` = unreachable/identity, else map `v -> t`).
// local
fn xa_be_wasm_clr_inter(m1: Val, m2: Val) -> Val {
    if al_eq(m1, sym("top")) {
        m2
    } else if al_eq(m2, sym("top")) {
        m1
    } else if al_eq(m1, m2) {
        m1
    } else if ((m1.len() == 0) || (m2.len() == 0)) {
        HashMap::new()
    } else if (m1.len() <= m2.len()) {
        xa_be_wasm_clr_inter_loop(map_keys(m1), m1, m2, HashMap::new())
    } else {
        xa_be_wasm_clr_inter_loop(map_keys(m2), m2, m1, HashMap::new())
    }
}

/// Record a reachable branch targeting depth `d` on control stack `stk`, intersecting `cdef` into non-loop `exit-def`.
// local
fn xa_be_wasm_clr_br_loop(stk: Val, d: Val, cdef: Val, prev: Val) -> Val {
    if (stk.is_none() || tail(stk).is_none()) {
        xa_rev_prepend(prev, stk)
    } else if (d == 0) {
        let fr = head(stk);
        if (nth(0, fr) == 1) {
            xa_rev_prepend(prev, stk)
        } else {
            let fr2 = vec![
                nth(0, fr),
                nth(1, fr),
                nth(2, fr),
                nth(3, fr),
                nth(4, fr),
                xa_be_wasm_clr_inter(nth(5, fr), cdef),
                nth(6, fr)
            ];
            xa_rev_prepend(prev, cons(fr2, tail(stk)))
        }
    } else {
        xa_be_wasm_clr_br_loop(tail(stk), al_wrap((d - 1)), cdef, cons(head(stk), prev))
    }
}

/// Record a branch targeting depth `d` if current point is reachable (`not cdead`).
// local
fn xa_be_wasm_clr_br(stk: Val, d: Val, cdef: Val, cdead: Val) -> Val {
    if al_truthy(&(cdead)) {
        stk
    } else {
        xa_be_wasm_clr_br_loop(stk, d, cdef, None)
    }
}

/// Record all `rem` ULEB target depths of `br_table` from `xs` into `stk`.
// local
fn xa_be_wasm_clr_br_table(xs: Val, rem: Val, stk: Val, cdef: Val, cdead: Val) -> Val {
    if (rem <= 0) {
        stk
    } else {
        let r = xa_obj_wasm_pp_uleb(xs, 0, 1);
        xa_be_wasm_clr_br_table(tail(r), al_wrap((rem - 1)), xa_be_wasm_clr_br(stk, head(r), cdef, cdead), cdef, cdead)
    }
}

/// Record one `(loc op v)` access at `pos` under definite-assignment state `(cdef, cdead)`, returning `(cdef2 . linfo2)`.
// local
fn xa_be_wasm_clr_touch(v: Val, op: Val, pos: Val, cdef: Val, cdead: Val, linfo: Val) -> Val {
    let is_r = (op == 32);
    let is_w = ((op == 33) || (op == 34));
    let bad_r = (if al_truthy(&(is_r)) { ((!al_truthy(&(cdead))) && cdef.get(v).is_none()) } else { None });
    let prev = linfo.get(v);
    let li2 = if prev.is_none() {
        map_put(linfo, v, vec![pos, pos, bad_r])
    } else {
        map_put(linfo, v, vec![nth(0, prev), pos, al_or(nth(2, prev), || bad_r)])
    };
    let cd2 = (if (al_truthy(&(is_w)) && (!al_truthy(&(cdead)))) { map_put(cdef, v, true) } else { cdef });
    cons(cd2, li2)
}

/// Handle `else` (5), `catch` (7), or `catch_all` (25): save prior arm fallthrough into `alt-def` and restore entry state.
// local
fn xa_be_wasm_clr_alt(stk: Val, cdef: Val, cdead: Val) -> Val {
    if tail(stk).is_none() {
        vec![stk, cdef, cdead]
    } else {
        let top = head(stk);
        let fdef = (if al_truthy(&(cdead)) { sym("top") } else { cdef });
        let top2 = vec![
            nth(0, top),
            nth(1, top),
            nth(2, top),
            nth(3, top),
            xa_be_wasm_clr_inter(nth(4, top), fdef),
            nth(5, top),
            true
        ];
        vec![cons(top2, tail(stk)), nth(2, top), nth(3, top)]
    }
}

/// Handle `end` (11) or `delegate` (24): merge all paths exiting the closing structured frame and record loop spans.
// local
fn xa_be_wasm_clr_end(stk: Val, pos: Val, cdef: Val, cdead: Val, loops: Val) -> Val {
    if tail(stk).is_none() {
        vec![stk, cdef, cdead, loops]
    } else {
        let top = head(stk);
        let kind = nth(0, top);
        let fdef = (if al_truthy(&(cdead)) { sym("top") } else { cdef });
        let loops2 = (if (kind == 1) { cons(cons(nth(1, top), pos), loops) } else { loops });
        let merged = (if (kind == 2) { {
            let td = (if al_truthy(&(nth(6, top))) { nth(4, top) } else { fdef });
            let ed = (if al_truthy(&(nth(6, top))) { fdef } else { (if al_truthy(&(nth(3, top))) { sym("top") } else { nth(2, top) }) });
            xa_be_wasm_clr_inter(xa_be_wasm_clr_inter(td, ed), nth(5, top))
        } } else { (if (kind == 3) { xa_be_wasm_clr_inter(xa_be_wasm_clr_inter(nth(4, top), fdef), nth(5, top)) } else { (if (kind == 1) { fdef } else { xa_be_wasm_clr_inter(fdef, nth(5, top)) }) }) });
        let ndead = al_eq(merged, sym("top"));
        let ndef = (if al_truthy(&(ndead)) { HashMap::new() } else { merged });
        vec![tail(stk), ndef, ndead, loops2]
    }
}

/// Scan forward post-`pp-body-rw` stream for exact structured-CFG definite-assignment liveness and loop spans.
// local
fn xa_be_wasm_clr_scan(xs: Val, np: Val, pos: Val, stk: Val, cdef: Val, cdead: Val, loops: Val, linfo: Val) -> Val {
    if xs.is_none() {
        cons(loops, linfo)
    } else {
        let x = head(xs);
        if pairp(x) {
            if al_eq(head(x), sym("dbg")) {
                xa_be_wasm_clr_scan(tail(xs), np, pos, stk, cdef, cdead, loops, linfo)
            } else if al_eq(head(x), sym("loc")) {
                let v = nth(2, x);
                if (v >= np) {
                    let tr = xa_be_wasm_clr_touch(v, nth(1, x), pos, cdef, cdead, linfo);
                    xa_be_wasm_clr_scan(tail(xs), np, al_wrap((pos + 1)), stk, head(tr), cdead, loops, tail(tr))
                } else {
                    xa_be_wasm_clr_scan(tail(xs), np, al_wrap((pos + 1)), stk, cdef, cdead, loops, linfo)
                }
            } else {
                xa_be_wasm_clr_scan(tail(xs), np, al_wrap((pos + 1)), stk, cdef, cdead, loops, linfo)
            }
        } else {
            let rest = head(xa_obj_wasm_pp_copy_imm(x, tail(xs), None));
            if ((x == 2) || (x == 3) || (x == 4) || (x == 6)) {
                let kind = (if (x == 3) { 1 } else { (if (x == 4) { 2 } else { (if (x == 6) { 3 } else { 0 }) }) });
                let sp = (if (x == 3) { pos } else { -1 });
                xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), cons(vec![kind, sp, cdef, cdead, sym("top"), sym("top"), None], stk), cdef, cdead, loops, linfo)
            } else if ((x == 5) || (x == 7) || (x == 25)) {
                let ar = xa_be_wasm_clr_alt(stk, cdef, cdead);
                xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), nth(0, ar), nth(1, ar), nth(2, ar), loops, linfo)
            } else if ((x == 11) || (x == 24)) {
                let er = xa_be_wasm_clr_end(stk, pos, cdef, cdead, loops);
                xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), nth(0, er), nth(1, er), nth(2, er), nth(3, er), linfo)
            } else if (x == 12) {
                let d = head(xa_obj_wasm_pp_uleb(tail(xs), 0, 1));
                xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), xa_be_wasm_clr_br(stk, d, cdef, cdead), HashMap::new(), true, loops, linfo)
            } else if (x == 13) {
                let d = head(xa_obj_wasm_pp_uleb(tail(xs), 0, 1));
                xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), xa_be_wasm_clr_br(stk, d, cdef, cdead), cdef, cdead, loops, linfo)
            } else if (x == 14) {
                let rn = xa_obj_wasm_pp_uleb(tail(xs), 0, 1);
                let stk2 = xa_be_wasm_clr_br_table(tail(rn), al_wrap((head(rn) + 1)), stk, cdef, cdead);
                xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), stk2, HashMap::new(), true, loops, linfo)
            } else if ((x == 0) || (x == 8) || (x == 9) || (x == 15)) {
                xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), stk, HashMap::new(), true, loops, linfo)
            } else {
                xa_be_wasm_clr_scan(rest, np, al_wrap((pos + 1)), stk, cdef, cdead, loops, linfo)
            }
        }
    }
}

/// Extend interval end `e` past every loop `(ls . le)` that the live range enters from before `ls`.
// local
fn xa_be_wasm_clr_ext_loops(loops: Val, s: Val, e: Val) -> Val {
    if loops.is_none() {
        e
    } else {
        let lp = head(loops);
        let ls = head(lp);
        let le = tail(lp);
        let e2 = (if ((s < ls) && (e >= ls) && (le > e)) { le } else { e });
        xa_be_wasm_clr_ext_loops(tail(loops), s, e2)
    }
}

/// Group exact definite-assignment `(sort-key . (s v e))` live intervals by valtype.
// local
fn xa_be_wasm_clr_group_ivs(ks: Val, linfo: Val, loops: Val, lvt: Val, by_vt: Val) -> Val {
    if ks.is_none() {
        by_vt
    } else {
        let v = head(ks);
        let info = linfo.get(v);
        let vt = lvt.get(v);
        if vt.is_none() {
            xa_be_wasm_clr_group_ivs(tail(ks), linfo, loops, lvt, by_vt)
        } else {
            let s = (if al_truthy(&(nth(2, info))) { -1 } else { nth(0, info) });
            let e = xa_be_wasm_clr_ext_loops(loops, s, nth(1, info));
            let key = al_wrap((al_wrap((al_wrap((s + 1)) * 1048576)) + v));
            let cur = by_vt.get(vt);
            xa_be_wasm_clr_group_ivs(tail(ks), linfo, loops, lvt, map_put(by_vt, vt, cons(cons(key, vec![s, v, e]), cur)))
        }
    }
}

/// Find first color bucket with `end < s` to reuse, or open a new bucket for `v`. Returns `(color . new-buckets)`.
// local
fn xa_be_wasm_clr_alloc_one(s: Val, v: Val, e: Val, buckets: Val, prev: Val) -> Val {
    if buckets.is_none() {
        cons(v, xa_rev_prepend(prev, vec![cons(e, v)]))
    } else {
        let b = head(buckets);
        if (head(b) < s) {
            cons(tail(b), xa_rev_prepend(prev, cons(cons(e, tail(b)), tail(buckets))))
        } else {
            xa_be_wasm_clr_alloc_one(s, v, e, tail(buckets), cons(b, prev))
        }
    }
}

/// Greedy linear-scan local coloring for one valtype's start-sorted interval list.
// local
fn xa_be_wasm_clr_assign_vt(ivs: Val, buckets: Val, cmap: Val, changed: Val) -> Val {
    if ivs.is_none() {
        cons(cmap, changed)
    } else {
        let iv = tail(head(ivs));
        let s = nth(0, iv);
        let v = nth(1, iv);
        let e = nth(2, iv);
        let al = xa_be_wasm_clr_alloc_one(s, v, e, buckets, None);
        let c = head(al);
        xa_be_wasm_clr_assign_vt(tail(ivs), tail(al), map_put(cmap, v, c), (if al_truthy(&(changed)) { changed } else { (!(c == v)) }))
    }
}

/// Run linear-scan local coloring across all Wasm valtypes.
// local
fn xa_be_wasm_clr_assign_all(vts: Val, by_vt: Val, cmap: Val, changed: Val) -> Val {
    if vts.is_none() {
        cons(cmap, changed)
    } else {
        let ivs = by_vt.get(head(vts));
        if (ivs.is_none() || tail(ivs).is_none()) {
            xa_be_wasm_clr_assign_all(tail(vts), by_vt, cmap, changed)
        } else {
            let r = xa_be_wasm_clr_assign_vt(xa_air_ra_sort_car(ivs), None, cmap, changed);
            xa_be_wasm_clr_assign_all(tail(vts), by_vt, head(r), tail(r))
        }
    }
}

/// Rewrite `(loc op v)` placeholders in `rev` through color map `cmap`, keeping parameter indices unchanged.
// local
fn xa_be_wasm_clr_rewrite(rev: Val, np: Val, cmap: Val, acc: Val) -> Val {
    if rev.is_none() {
        reverse(acc)
    } else {
        let x = head(rev);
        if (pairp(x) && al_eq(head(x), sym("loc")) && (nth(2, x) >= np)) {
            let c = cmap.get(nth(2, x));
            xa_be_wasm_clr_rewrite(tail(rev), np, cmap, cons((if c.is_none() { x } else { vec![sym("loc"), nth(1, x), c] }), acc))
        } else {
            xa_be_wasm_clr_rewrite(tail(rev), np, cmap, cons(x, acc))
        }
    }
}

/// Color non-interfering same-type Wasm locals with copy-affinity coalescing and dead-param reuse: `(crev . cmap)`.
// local
fn xa_be_wasm_color_locals_map(body_rev: Val, np: Val, pvts: Val, locals: Val) -> Val {
    if (locals.is_none() || (tail(locals).is_none() && pvts.is_none())) {
        cons(body_rev, None)
    } else {
        let lvt = xa_be_wasm_clr_lvt_map(locals, np, HashMap::new());
        let sc = xa_be_wasm_clr_scan(reverse(body_rev), np, 0, vec![vec![0, -1, HashMap::new(), None, sym("top"), sym("top"), None]], HashMap::new(), None, None, HashMap::new());
        let linfo = tail(sc);
        if ((linfo.len() == 0) || ((linfo.len() <= 1) && pvts.is_none())) {
            cons(body_rev, None)
        } else {
            let pa = xa_be_wasm_clr_scan_aff(reverse(body_rev), np, 0, -1, HashMap::new(), HashMap::new());
            let by_vt = xa_be_wasm_clr_group_ivs(map_keys(linfo), linfo, head(sc), lvt, HashMap::new());
            let asgn = xa_be_wasm_clr_assign_aff(
                vec![127, 126, 125, 124, 123],
                by_vt,
                pvts,
                head(pa),
                tail(pa),
                head(sc),
                np,
                HashMap::new(),
                None
            );
            if (!al_truthy(&(tail(asgn)))) {
                cons(body_rev, None)
            } else {
                cons(xa_be_wasm_clr_rewrite(body_rev, np, head(asgn), None), head(asgn))
            }
        }
    }
}

/// Color non-interfering same-type Wasm locals in post-`pp-body-rw` reversed body `body-rev`.
pub fn xa_be_wasm_color_locals(body_rev: Val, np: Val, locals: Val) -> Val {
    head(xa_be_wasm_color_locals_map(body_rev, np, None, locals))
}

/// Compose coloring map `cmap` (`old -> colored`) into relocal map `lmap` (`colored -> final`) for `-g` local lookup.
// local
fn xa_be_wasm_clr_compose_lmap(ks: Val, cmap: Val, lmap: Val, np: Val) -> Val {
    if ks.is_none() {
        lmap
    } else {
        let k = head(ks);
        let c = cmap.get(k);
        let f = (if c.is_none() { None } else { (if (c < np) { c } else { lmap.get(c) }) });
        xa_be_wasm_clr_compose_lmap(tail(ks), cmap, (if f.is_none() { lmap } else { map_put(lmap, k, f) }), np)
    }
}

/// Finish one live function record through resolve, peepholes, stub-folding, `pp-body-rw`, coloring, and relocal.
// local
fn xa_be_wasm_finish_one(r: Val, tidx: Val, amap: Val, thunks: Val, trap_fn: Val, stub_m: Val) -> Val {
    let np = xa_obj_wasm_len(nth(1, r));
    let res0 = xa_be_wasm_peep_opt(xa_be_wasm_resolve_body(nth(4, r), amap, thunks, None), np);
    let fnm = nth(0, r);
    let res1 = if (stringp(fnm) && al_truthy(&(string_eq_at(fnm, 0, "__wasm_")))) {
        res0
    } else {
        xa_be_wasm_peep_stub_loads(
            res0,
            stub_m,
            (!(stringp(fnm) && al_truthy(&(string_eq_at(fnm, 0, "rt_")))))
        )
    };
    let rw = xa_obj_wasm_pp_body_rw(res1, np, nth(3, r), nth(2, r), trap_fn);
    let cp = xa_be_wasm_color_locals_map(head(rw), np, nth(1, r), nth(3, r));
    let crev = xa_be_wasm_pcp_ext(xa_be_wasm_post_color_peep(head(cp)), np, stub_m);
    let cmap = tail(cp);
    let lr = xa_be_wasm_relocal_freq(crev, np, nth(3, r));
    let nspec = (if pairp(tail(tail(tail(tail(tail(r)))))) { nth(5, r) } else { None });
    let crev2 = if nspec.is_none() {
        crev
    } else {
        xa_be_wasm_patch_nat(crev, np, xa_obj_wasm_len(head(lr)), nspec)
    };
    let lmap = if mapp(cmap) {
        xa_be_wasm_clr_compose_lmap(map_keys(cmap), cmap, tail(lr), np)
    } else {
        tail(lr)
    };
    vec![tidx, head(lr), crev2, tail(rw), lmap]
}

/// Pre-intern function types sequentially and tag live records as `(weight . (pos tidx rec))` for LPT finishing.
// local
fn xa_be_wasm_finish_prep(recs: Val, idx: Val, thunk_base: Val, live_seen: Val, mc: Val, pos: Val, witems: Val, live_cnt: Val, names: Val) -> Val {
    if recs.is_none() {
        vec![mc, reverse(names), reverse(witems), live_cnt, pos]
    } else {
        let r = head(recs);
        if ((idx < thunk_base) && live_seen.get(idx).is_none()) {
            xa_be_wasm_finish_prep(tail(recs), al_wrap((idx + 1)), thunk_base, live_seen, mc, al_wrap((pos + 1)), witems, live_cnt, cons(nth(0, r), names))
        } else {
            let tr = xa_be_wasm_type_idx(nth(1, r), nth(2, r), mc);
            let w = al_wrap((1 + xa_list_len(nth(4, r))));
            xa_be_wasm_finish_prep(tail(recs), al_wrap((idx + 1)), thunk_base, live_seen, tail(tr), al_wrap((pos + 1)), cons(cons(w, vec![pos, head(tr), r]), witems), al_wrap((live_cnt + 1)), cons(nth(0, r), names))
        }
    }
}

/// Worker inner loop finishing one LPT bucket of `(pos tidx rec)` items.
// local
fn xa_be_wasm_finish_loop(items: Val, amap: Val, thunks: Val, trap_fn: Val, stub_m: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        xa_be_wasm_finish_loop(tail(items), amap, thunks, trap_fn, stub_m, cons(
            cons(nth(0, it), xa_be_wasm_finish_one(nth(2, it), nth(1, it), amap, thunks, trap_fn, stub_m)),
            acc
        ))
    }
}

/// `pmap-vec` worker finishing one LPT chunk of live Wasm functions.
pub fn xa_be_wasm_finish_chunk(task: Val) -> Val {
    let sh = tail(task);
    xa_be_wasm_finish_loop(head(task), nth(0, sh), nth(1, sh), nth(2, sh), nth(3, sh), None)
}

/// Reassemble finished live records and empty stubs for dead records in exact `0..total-1` order.
// local
fn xa_be_wasm_finish_assemble(pos: Val, total: Val, live_pairs: Val, acc: Val) -> Val {
    if (pos >= total) {
        reverse(acc)
    } else if (pairp(live_pairs) && (head(head(live_pairs)) == pos)) {
        xa_be_wasm_finish_assemble(al_wrap((pos + 1)), total, tail(live_pairs), cons(tail(head(live_pairs)), acc))
    } else {
        xa_be_wasm_finish_assemble(al_wrap((pos + 1)), total, live_pairs, cons(vec![0, None, None, None, None], acc))
    }
}

/// Finish live Wasm records in parallel LPT waves (or sequentially when small / `ALIEN_PAR_WORKERS=1`).
pub fn xa_be_wasm_finish_funcs_live_par(recs: Val, idx: Val, thunk_base: Val, live_seen: Val, amap: Val, mc: Val) -> Val {
    let stub_m = xa_be_wasm_stub_peep_map(mc);
    let seen2 = xa_be_wasm_stub_peep_live(stub_m, live_seen);
    let prep = xa_be_wasm_finish_prep(recs, idx, thunk_base, seen2, mc, 0, None, 0, None);
    let mc2 = nth(0, prep);
    let names = nth(1, prep);
    let witems = nth(2, prep);
    let live_cnt = nth(3, prep);
    let total = nth(4, prep);
    let thunks = mc2.get("thunks");
    let trap_fn = xa_be_wasm_fidx("rt_wasm_oob_trap", mc2);
    let nw = xa_be_wasm_choose_workers(live_cnt, mc2);
    let live_pairs = if ((live_cnt < 16) || (nw <= 1)) {
        xa_be_wasm_finish_loop(xa_be_wasm_strip_weights(witems, None), amap, thunks, trap_fn, stub_m, None)
    } else {
        {
            let buckets = xa_air_opt_par_lpt_buckets(witems, nw);
            let tasks = xa_air_opt_par_mk_tasks(buckets, vec![amap, thunks, trap_fn, stub_m], None);
            let res_vec = pmap_vec(xa_be_wasm_finish_chunk, tasks);
            xa_air_opt_par_merge_runs_idx(xa_be_wasm_par_collect_runs(res_vec, 0, res_vec.len(), None))
        }
    };
    vec![xa_be_wasm_finish_assemble(0, total, live_pairs, None), mc2, names]
}

/// Strip `(weight . item)` wrappers from `witems` while preserving sequential order.
// local
fn xa_be_wasm_strip_weights(witems: Val, acc: Val) -> Val {
    if witems.is_none() {
        reverse(acc)
    } else {
        xa_be_wasm_strip_weights(tail(witems), cons(tail(head(witems)), acc))
    }
}

