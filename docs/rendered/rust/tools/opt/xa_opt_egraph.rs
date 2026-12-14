// [Alien pure view (rust) | 122 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Construct an empty 8-slot HAMT-backed e-graph state vector.
pub fn xao_eg_empty() -> Val {
    vec![
        0,
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        HashMap::new(),
        None,
        HashMap::new(),
        HashMap::new()
    ]
}

/// Return the next fresh e-node ID counter from an e-graph.
pub fn xao_eg_next(eg: Vec<Val>) -> i64 {
    al_at(eg, 0)
}

/// Return the union-find parent HAMT from an e-graph.
pub fn xao_eg_uf(eg: Vec<Val>) -> XaoIntMap {
    al_at(eg, 1)
}

/// Return the node-ID to node-data HAMT from an e-graph.
pub fn xao_eg_raw(eg: Vec<Val>) -> XaoRawTable {
    al_at(eg, 2)
}

/// Return the canonical e-node hash-consing HAMT from an e-graph.
pub fn xao_eg_hcons(eg: Vec<Val>) -> XaoHconsMap {
    al_at(eg, 3)
}

/// Return the root class-ID to member node-ID list HAMT from an e-graph.
pub fn xao_eg_classes(eg: Vec<Val>) -> XaoClassMap {
    al_at(eg, 4)
}

/// Return the accumulated proof-edge list recording every union and congruence merge.
pub fn xao_eg_pedges(eg: Vec<Val>) -> Vec<Vec<Val>> {
    al_at(eg, 5)
}

/// Return the HAMT of node IDs marked reduced by directional rewrites (for extraction tie-breaking).
pub fn xao_eg_reduced(eg: Vec<Val>) -> XaoIntSet {
    al_at(eg, 6)
}

/// Return the operator-indexed HAMT mapping op symbols to canonical node IDs for fast e-matching.
pub fn xao_eg_opnids(eg: Vec<Val>) -> XaoOpnidsMap {
    al_at(eg, 7)
}

/// Return the (leaf ...) or (app op args) e-node shape from a node-data record.
pub fn xao_nd_enode(nd: Vec<Val>) -> Val {
    al_at(nd, 0)
}

/// Return the concrete representative S-expression stored in a node-data record.
pub fn xao_nd_expr(nd: Vec<Val>) -> Val {
    al_at(nd, 1)
}

/// Return the cached AST size stored in a node-data record.
pub fn xao_nd_size(nd: Vec<Val>) -> i64 {
    al_at(nd, 2)
}

/// Return the cached purity flag stored in a node-data record.
pub fn xao_nd_pure(nd: Vec<Val>) -> Val {
    al_at(nd, 3)
}

/// Follow union-find parent links in the HAMT to find an e-class's canonical root ID.
pub fn xao_find(cid: i64, uf: XaoIntMap) -> i64 {
    let par = uf.get(cid);
    if par.is_none() {
        cid
    } else {
        xao_find(par, uf)
    }
}

/// Inline fast-path exact list-length check for arities 0..3 (falling back to `xao-list-len-eq`) used heavily during e-matching.
pub fn xao_list_len_eq_fast(xs: Val, n: i64) -> bool {
    if (n == 2) {
        (pairp(xs) && (pairp(tail(xs)) && tail(tail(xs)).is_none()))
    } else if (n == 1) {
        (pairp(xs) && tail(xs).is_none())
    } else if (n == 3) {
        (pairp(xs) && (pairp(tail(xs)) && (pairp(tail(tail(xs))) && tail(tail(tail(xs))).is_none())))
    } else if (n == 0) {
        xs.is_none()
    } else {
        xao_list_len_eq(xs, n)
    }
}

/// Return true when every e-class ID in `args` is already a union-find root, letting e-node canonicalization skip list allocation.
pub fn xao_canon_args_same_p(args: XaoIntList, uf: XaoIntMap) -> bool {
    if args.is_none() {
        true
    } else if (!uf.contains_key(head(args))) {
        xao_canon_args_same_p(tail(args), uf)
    } else {
        None
    }
}

/// Canonicalize a list of child e-node IDs via union-find lookup.
pub fn xao_canon_args_loop(args: XaoIntList, uf: XaoIntMap, acc: XaoIntList) -> XaoIntList {
    if args.is_none() {
        reverse(acc)
    } else {
        xao_canon_args_loop(tail(args), uf, cons(xao_find(head(args), uf), acc))
    }
}

/// Canonicalize common unary and binary nodes in one root pass; retain the original key if nothing changes.
pub fn xao_canon_enode(enode: Val, uf: XaoIntMap) -> Val {
    if (al_eq(head(enode), sym("leaf")) || (uf.len() == 0)) {
        enode
    } else {
        let args = head(tail(tail(enode)));
        if args.is_none() {
            enode
        } else if tail(args).is_none() {
            let a = head(args);
            let r = xao_find(a, uf);
            if (a == r) {
                enode
            } else {
                vec![sym("app"), head(tail(enode)), vec![r]]
            }
        } else if tail(tail(args)).is_none() {
            let a = head(args);
            let b = head(tail(args));
            let ra = xao_find(a, uf);
            let rb = xao_find(b, uf);
            if ((a == ra) && (b == rb)) {
                enode
            } else {
                vec![sym("app"), head(tail(enode)), vec![ra, rb]]
            }
        } else if al_truthy(&(xao_canon_args_same_p(args, uf))) {
            enode
        } else {
            vec![sym("app"), head(tail(enode)), xao_canon_args_loop(args, uf, None)]
        }
    }
}

/// Reconstruct argument expressions, total AST size, and combined purity from child node IDs.
pub fn xao_build_expr_args(cids: XaoIntList, rawtbl: XaoRawTable, acc_exprs: Vec<Val>, acc_sz: i64, all_pure: Val) -> (Vec<Val>, i64, Val) {
    if cids.is_none() {
        (reverse(acc_exprs), acc_sz, all_pure)
    } else {
        let nd = rawtbl.get(head(cids));
        let nsz = xao_nd_size(nd);
        let np = xao_nd_pure(nd);
        let next_sz = (if ((acc_sz < 0) || (nsz < 0)) { -1 } else { al_wrap((acc_sz + nsz)) });
        let next_p = (if (all_pure.is_none() || np.is_none()) { None } else { (if (al_eq(all_pure, sym("lazy")) || al_eq(np, sym("lazy"))) { sym("lazy") } else { true }) });
        xao_build_expr_args(tail(cids), rawtbl, cons(xao_nd_expr(nd), acc_exprs), next_sz, next_p)
    }
}

/// Build a node-data vector (enode, concrete expr, AST size, purity) for a newly interned e-node.
pub fn xao_enode_to_ndata(enode: Val, rawtbl: XaoRawTable, impure_fns: Val, shadow: XaoShadowSet) -> Vec<Val> {
    if al_eq(head(enode), sym("leaf")) {
        let v = tail(enode);
        if (!pairp(v)) {
            vec![enode, v, 1, true]
        } else {
            vec![enode, v, -1, sym("lazy")]
        }
    } else {
        let op = nth(1, enode);
        let cids = nth(2, enode);
        let (aexprs, asz, apure) = xao_build_expr_args(cids, rawtbl, None, 1, true);
        let expr = cons(op, aexprs);
        let op_pure = if (!apure.is_none()) {
            if (!shadow.contains_key(op)) {
                if (!((!impure_fns.is_none()) && impure_fns.contains_key(op))) {
                    al_or(
                        xao_pure_op_p(op),
                        || if (al_eq(op, sym("/")) || al_eq(op, sym("mod"))) {
                            if al_truthy(&(xao_list_len_eq_fast(aexprs, 2))) {
                                xao_nonzero_int_lit_p(head(tail(aexprs)))
                            } else {
                                None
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
        } else {
            None
        };
        let pure = (if al_truthy(&(op_pure)) { apure } else { None });
        vec![enode, expr, asz, pure]
    }
}

/// Register a newly interned operator application node ID in the op-indexed HAMT.
pub fn xao_add_opnid(op: Symbol, nid: i64, op_nids: XaoOpnidsMap) -> XaoOpnidsMap {
    let old = al_map_get_or(op_nids, op, None);
    map_put(op_nids, op, cons(nid, old))
}

/// Linear-map variant registering an operator node ID during congruence-closure rebuild.
pub fn xao_add_opnid_lin(op: Symbol, nid: i64, op_nids: XaoUniqOpnidsMap) -> XaoUniqOpnidsMap {
    let old = al_map_get_or(op_nids, op, None);
    map_put(op_nids, op, cons(nid, old))
}

/// Allocate a new e-node ID and singleton e-class when hash-consing finds no canonical match.
pub fn xao_intern_fresh(enode: Val, cn: Val, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet) -> (i64, Vec<Val>) {
    let nid = xao_eg_next(eg);
    let nd = xao_enode_to_ndata(enode, xao_eg_raw(eg), impure_fns, shadow);
    let nraw = map_put(xao_eg_raw(eg), nid, nd);
    let nhc = map_put(xao_eg_hcons(eg), cn, nid);
    let ncls = map_put(xao_eg_classes(eg), nid, vec![nid]);
    let nop = if al_eq(head(enode), sym("app")) {
        xao_add_opnid(nth(1, enode), nid, xao_eg_opnids(eg))
    } else {
        xao_eg_opnids(eg)
    };
    let neg = vec![al_wrap((nid + 1)), xao_eg_uf(eg), nraw, nhc, ncls, xao_eg_pedges(eg), xao_eg_reduced(eg), nop];
    (nid, neg)
}

/// Reuse an existing hash-consed node ID, or link a congruent concrete term with a 'cong proof edge.
pub fn xao_intern_existing(enode: Val, oldnid: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet) -> (i64, Vec<Val>) {
    if al_eq(head(enode), sym("leaf")) {
        (oldnid, eg)
    } else {
        let rawtbl = xao_eg_raw(eg);
        let oldnd = rawtbl.get(oldnid);
        if (xao_nd_enode(oldnd) == enode) {
            (oldnid, eg)
        } else {
            let nd = xao_enode_to_ndata(enode, rawtbl, impure_fns, shadow);
            if (xao_nd_expr(oldnd) == xao_nd_expr(nd)) {
                (oldnid, eg)
            } else {
                let nid = xao_eg_next(eg);
                let uf = xao_eg_uf(eg);
                let root = xao_find(oldnid, uf);
                let nuf = map_put(uf, nid, root);
                let nraw = map_put(rawtbl, nid, nd);
                let edge = vec![nid, oldnid, sym("cong"), None, None];
                let npf = cons(edge, xao_eg_pedges(eg));
                let neg = vec![
                    al_wrap((nid + 1)),
                    nuf,
                    nraw,
                    xao_eg_hcons(eg),
                    xao_eg_classes(eg),
                    npf,
                    xao_eg_reduced(eg),
                    xao_eg_opnids(eg)
                ];
                (nid, neg)
            }
        }
    }
}

/// Hash-cons an e-node into the e-graph, recording a congruence proof edge when shapes differ.
pub fn xao_intern_raw(enode: Val, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet) -> (i64, Vec<Val>) {
    let cn = xao_canon_enode(enode, xao_eg_uf(eg));
    let hit = al_map_get_or(xao_eg_hcons(eg), cn, -1);
    if (hit >= 0) {
        xao_intern_existing(enode, hit, eg, impure_fns, shadow)
    } else {
        xao_intern_fresh(enode, cn, eg, impure_fns, shadow)
    }
}

/// Recognize scoping, control, quoting, and mutation forms kept as opaque leaves inside the e-graph.
pub fn xao_special_opaque_head_p(sym_2: Val) -> Val {
    let __xar_case_k = sym_2;
    if __xar_case_k == sym("quote") {
        true
    } else if __xar_case_k == sym("quasiquote") {
        true
    } else if __xar_case_k == sym("unquote") {
        true
    } else if __xar_case_k == sym("unquote-splicing") {
        true
    } else if __xar_case_k == sym("let") {
        true
    } else if __xar_case_k == sym("par-let") {
        true
    } else if __xar_case_k == sym("let*") {
        true
    } else if __xar_case_k == sym("->>") {
        true
    } else if __xar_case_k == sym("pack-dyn") {
        true
    } else if __xar_case_k == sym("future") {
        true
    } else if __xar_case_k == sym("lambda") {
        true
    } else if __xar_case_k == sym("mv-let") {
        true
    } else if __xar_case_k == sym("bind") {
        true
    } else if __xar_case_k == sym("match") {
        true
    } else if __xar_case_k == sym("recv-match") {
        true
    } else if __xar_case_k == sym("if-some") {
        true
    } else if __xar_case_k == sym("when-some") {
        true
    } else if __xar_case_k == sym("if-match") {
        true
    } else if __xar_case_k == sym("when-match") {
        true
    } else if __xar_case_k == sym("with-arena") {
        true
    } else if __xar_case_k == sym("module") {
        true
    } else if __xar_case_k == sym("import") {
        true
    } else if __xar_case_k == sym("cond") {
        true
    } else if __xar_case_k == sym("case") {
        true
    } else if __xar_case_k == sym("progn") {
        true
    } else if __xar_case_k == sym("while") {
        true
    } else if __xar_case_k == sym("catch-return") {
        true
    } else if __xar_case_k == sym("return-val") {
        true
    } else if __xar_case_k == sym("setq") {
        true
    } else if __xar_case_k == sym("defvar") {
        true
    } else {
        None
    }
}

/// Recursively intern a list of argument expressions into the e-graph.
pub fn xao_add_expr_list(args: Val, eg: Val, impure_fns: Val, shadow: Val, acc: Val) -> Val {
    if args.is_none() {
        (reverse(acc), eg)
    } else {
        let (cid, eg1) = xao_add_expr(head(args), eg, impure_fns, shadow);
        xao_add_expr_list(tail(args), eg1, impure_fns, shadow, cons(cid, acc))
    }
}

/// Lower a concrete S-expression bottom-up into e-nodes, stopping at opaque or shadowed heads.
pub fn xao_add_expr(expr: Val, eg: Val, impure_fns: Val, shadow: Val) -> Val {
    if ((!pairp(expr)) ||
        (!symbolp(head(expr))) ||
        (!al_truthy(&(xao_proper_list_p(expr)))) ||
        al_truthy(&(xao_special_opaque_head_p(head(expr)))) ||
        shadow.contains_key(head(expr))) {
        xao_intern_raw(cons(sym("leaf"), expr), eg, impure_fns, shadow)
    } else {
        let op = head(expr);
        let args = tail(expr);
        let (cids, eg1) = xao_add_expr_list(args, eg, impure_fns, shadow, None);
        xao_intern_raw(vec![sym("app"), op, cids], eg1, impure_fns, shadow)
    }
}

/// Link distinct, already resolved roots without repeating union-find lookups. Keep the lowest root ID.
pub fn xao_union_roots(r1: i64, r2: i64, edge: Val, eg: Vec<Val>) -> Vec<Val> {
    let uf = xao_eg_uf(eg);
    let nuf = (if (r1 < r2) { map_put(uf, r2, r1) } else { map_put(uf, r1, r2) });
    let npf = cons(edge, xao_eg_pedges(eg));
    vec![
        xao_eg_next(eg),
        nuf,
        xao_eg_raw(eg),
        xao_eg_hcons(eg),
        xao_eg_classes(eg),
        npf,
        xao_eg_reduced(eg),
        xao_eg_opnids(eg)
    ]
}

/// Merge congruent nodes unless an earlier merge in the same batch already linked their roots.
pub fn xao_union(u: i64, v: i64, edge: Val, eg: Vec<Val>) -> Vec<Val> {
    let uf = xao_eg_uf(eg);
    let r1 = xao_find(u, uf);
    let r2 = xao_find(v, uf);
    if (r1 == r2) {
        eg
    } else {
        xao_union_roots(r1, r2, edge, eg)
    }
}

/// Congruence closure rebuild (HAMT-accelerated, 100% tail-recursive)
/// Compress all union-find parent pointers directly to their canonical roots after congruence closure.
pub fn xao_flatten_uf_loop(keys: XaoIntList, uf: XaoIntMap, acc: XaoUniqIntMap) -> XaoUniqIntMap {
    if keys.is_none() {
        acc
    } else {
        let k = head(keys);
        let r = xao_find(k, uf);
        if (k == r) {
            xao_flatten_uf_loop(tail(keys), uf, acc)
        } else {
            xao_flatten_uf_loop(tail(keys), uf, map_put(acc, k, r))
        }
    }
}

/// Enqueue a congruence merge pair when two colliding canonical e-nodes belong to different classes.
pub fn xao_maybe_queue_merge(kept: i64, dup: i64, uf: XaoIntMap, merges: Vec<(i64, i64)>) -> Vec<(i64, i64)> {
    let r1 = xao_find(kept, uf);
    let r2 = xao_find(dup, uf);
    if (r1 == r2) {
        merges
    } else {
        cons(cons(kept, dup), merges)
    }
}

/// Re-canonicalize old keys, propagating reduced flags and collecting collisions in the same order.
/// Resolving a previously resolved child is equivalent because unions only link roots.
pub fn xao_rebuild_scan_loop(keys: Vec<Val>, oldhc: XaoHconsMap, uf: XaoIntMap, newhc: XaoUniqHconsMap, merges: Vec<(i64, i64)>, red: XaoIntSet) -> (XaoHconsMap, Vec<(i64, i64)>, XaoIntSet) {
    if keys.is_none() {
        (newhc, merges, red)
    } else {
        let k = head(keys);
        let nid = oldhc.get(k);
        let cn = xao_canon_enode(k, uf);
        let hit = newhc.get(cn);
        if hit.is_none() {
            xao_rebuild_scan_loop(tail(keys), oldhc, uf, map_put(newhc, cn, nid), merges, red)
        } else if (nid < hit) {
            let newhc2: XaoUniqHconsMap = map_put(newhc, cn, nid);
            let nred = (if red.contains_key(hit) { map_put(red, nid, true) } else { red });
            let nmerges = xao_maybe_queue_merge(nid, hit, uf, merges);
            xao_rebuild_scan_loop(tail(keys), oldhc, uf, newhc2, nmerges, nred)
        } else {
            let nred = (if red.contains_key(nid) { map_put(red, hit, true) } else { red });
            let nmerges = xao_maybe_queue_merge(hit, nid, uf, merges);
            xao_rebuild_scan_loop(tail(keys), oldhc, uf, newhc, nmerges, nred)
        }
    }
}

/// Union every colliding node pair discovered during rebuild with an explicit 'cong proof edge.
pub fn xao_apply_cong_merges(merges: Vec<(i64, i64)>, eg: Vec<Val>) -> Vec<Val> {
    if merges.is_none() {
        eg
    } else {
        let mp = head(merges);
        let u = head(mp);
        let v = tail(mp);
        let edge = vec![u, v, sym("cong"), None, None];
        let eg1 = xao_union(u, v, edge, eg);
        xao_apply_cong_merges(tail(merges), eg1)
    }
}

/// Rebuild class and operator buckets directly from canonical keys, keeping their member order.
pub fn xao_build_classes_loop(keys: Vec<Val>, hc: XaoHconsMap, uf: XaoIntMap, cls: XaoUniqClassMap, opnids: XaoUniqOpnidsMap) -> (XaoClassMap, XaoOpnidsMap) {
    if keys.is_none() {
        (cls, opnids)
    } else {
        let k = head(keys);
        let nid = hc.get(k);
        let cid = xao_find(nid, uf);
        let old_c = cls.get(cid);
        let ncls: XaoUniqClassMap = map_put(cls, cid, cons(nid, old_c));
        let nop: XaoUniqOpnidsMap = if al_eq(head(k), sym("app")) {
            xao_add_opnid_lin(head(tail(k)), nid, opnids)
        } else {
            opnids
        };
        xao_build_classes_loop(tail(keys), hc, uf, ncls, nop)
    }
}

/// Restore e-graph hash-cons and congruence invariants iteratively until no new merges occur.
pub fn xao_rebuild(eg: Vec<Val>) -> Vec<Val> {
    let uf = xao_eg_uf(eg);
    let hc = xao_eg_hcons(eg);
    let rawtbl = xao_eg_raw(eg);
    let (newhc, merges, nred) = xao_rebuild_scan_loop(map_keys(hc), hc, uf, HashMap::new(), None, xao_eg_reduced(eg));
    let eg1 = vec![
        xao_eg_next(eg),
        uf,
        rawtbl,
        newhc,
        xao_eg_classes(eg),
        xao_eg_pedges(eg),
        nred,
        xao_eg_opnids(eg)
    ];
    if (!merges.is_none()) {
        xao_rebuild(xao_apply_cong_merges(merges, eg1))
    } else {
        let flatuf = xao_flatten_uf_loop(map_keys(uf), uf, HashMap::new());
        let (ncls, nop) = xao_build_classes_loop(map_keys(newhc), newhc, flatuf, HashMap::new(), HashMap::new());
        vec![xao_eg_next(eg1), flatuf, rawtbl, newhc, ncls, xao_eg_pedges(eg1), nred, nop]
    }
}

/// E-matching (op-indexed via HAMT op-nids!)
/// Bind or unify a pattern variable against an e-class ID during e-matching.
pub fn xao_ematch_pvar(v: Symbol, cid: i64, env: XaoSymIntMap) -> Vec<XaoSymIntMap> {
    let hit = env.get(v);
    if hit.is_none() {
        vec![map_put(env, v, cid)]
    } else if (hit == cid) {
        vec![env]
    } else {
        None
    }
}

/// Match a literal leaf pattern against an e-class via hash-cons lookup.
pub fn xao_ematch_plit(val: Val, cid: i64, env: XaoSymIntMap, eg: Vec<Val>) -> Vec<XaoSymIntMap> {
    let hit = al_map_get_or(xao_eg_hcons(eg), cons(sym("leaf"), val), -1);
    if (hit < 0) {
        None
    } else if (xao_find(hit, xao_eg_uf(eg)) == cid) {
        vec![env]
    } else {
        None
    }
}

/// Extend a list of partial match environments against one argument pattern and child e-class.
pub fn xao_ematch_arg_envs(pat: Val, cid: i64, envs: Vec<XaoSymIntMap>, eg: Vec<Val>, acc: Vec<XaoSymIntMap>) -> Vec<XaoSymIntMap> {
    if envs.is_none() {
        acc
    } else {
        let hits = xao_ematch_pat(pat, cid, head(envs), eg);
        xao_ematch_arg_envs(pat, cid, tail(envs), eg, xao_rev_append(hits, acc))
    }
}

/// E-match a sequence of argument patterns against an e-node's child e-classes.
pub fn xao_ematch_args(pats: Vec<Val>, cids: XaoIntList, envs: Vec<XaoSymIntMap>, eg: Vec<Val>) -> Vec<XaoSymIntMap> {
    if (pats.is_none() && cids.is_none()) {
        envs
    } else if (pats.is_none() || cids.is_none() || envs.is_none()) {
        None
    } else if tail(envs).is_none() {
        let pat = head(pats);
        let tag = head(pat);
        let env = head(envs);
        let uf = xao_eg_uf(eg);
        let rc = xao_find(head(cids), uf);
        if al_eq(tag, sym("pvar")) {
            let v = tail(pat);
            let hit = env.get(v);
            if hit.is_none() {
                xao_ematch_args(tail(pats), tail(cids), vec![map_put(env, v, rc)], eg)
            } else if (hit == rc) {
                xao_ematch_args(tail(pats), tail(cids), envs, eg)
            } else {
                None
            }
        } else if al_eq(tag, sym("plit")) {
            let hit = al_map_get_or(xao_eg_hcons(eg), cons(sym("leaf"), tail(pat)), -1);
            if ((hit >= 0) && (xao_find(hit, uf) == rc)) {
                xao_ematch_args(tail(pats), tail(cids), envs, eg)
            } else {
                None
            }
        } else {
            let nenvs = xao_ematch_pat(pat, rc, env, eg);
            xao_ematch_args(tail(pats), tail(cids), nenvs, eg)
        }
    } else {
        let rc = xao_find(head(cids), xao_eg_uf(eg));
        let nenvs = xao_ematch_arg_envs(head(pats), rc, envs, eg, None);
        xao_ematch_args(tail(pats), tail(cids), nenvs, eg)
    }
}

/// Scan member e-nodes of an e-class matching a nested operator application pattern.
pub fn xao_ematch_app_nids(op: Symbol, pargs: Vec<Val>, parglen: i64, nids: XaoIntList, env: XaoSymIntMap, eg: Vec<Val>, acc: Vec<XaoSymIntMap>) -> Vec<XaoSymIntMap> {
    if nids.is_none() {
        acc
    } else {
        let nid = head(nids);
        let enode = xao_nd_enode(xao_eg_raw(eg).get(nid));
        if (al_eq(head(enode), sym("app")) &&
            al_eq(nth(1, enode), op) &&
            al_truthy(&(xao_list_len_eq_fast(nth(2, enode), parglen)))) {
            let hits = xao_ematch_args(pargs, nth(2, enode), vec![env], eg);
            xao_ematch_app_nids(op, pargs, parglen, tail(nids), env, eg, xao_rev_append(hits, acc))
        } else {
            xao_ematch_app_nids(op, pargs, parglen, tail(nids), env, eg, acc)
        }
    }
}

/// E-match a compiled pattern node against an e-class, returning all consistent variable bindings.
pub fn xao_ematch_pat(pat: Val, cid: i64, env: XaoSymIntMap, eg: Vec<Val>) -> Vec<XaoSymIntMap> {
    let tag = head(pat);
    if al_eq(tag, sym("pvar")) {
        xao_ematch_pvar(tail(pat), cid, env)
    } else if al_eq(tag, sym("plit")) {
        xao_ematch_plit(tail(pat), cid, env, eg)
    } else if al_eq(tag, sym("papp")) {
        let op = head(tail(pat));
        let pargs = head(tail(tail(pat)));
        let nids = al_map_get_or(xao_eg_classes(eg), cid, None);
        if nids.is_none() {
            None
        } else {
            xao_ematch_app_nids(op, pargs, xao_proper_list_len(pargs), nids, env, eg, None)
        }
    } else {
        None
    }
}

/// Look up existing canonical e-class IDs for every argument of a candidate RHS pattern.
pub fn xao_rhs_resolve_args(pats: Vec<Val>, env: XaoSymIntMap, eg: Vec<Val>, acc: XaoIntList) -> (bool, XaoIntList) {
    if pats.is_none() {
        cons(true, reverse(acc))
    } else {
        let rc = xao_rhs_resolve(head(pats), env, eg);
        if rc.is_none() {
            cons(None, None)
        } else {
            xao_rhs_resolve_args(tail(pats), env, eg, cons(rc, acc))
        }
    }
}

/// Check whether a matched rewrite's RHS already exists in the e-graph so redundant matches are skipped.
pub fn xao_rhs_resolve(repl: Val, env: XaoSymIntMap, eg: Vec<Val>) -> Val {
    let tag = head(repl);
    if al_eq(tag, sym("pvar")) {
        let c = al_map_get_or(env, tail(repl), -1);
        if (c < 0) {
            None
        } else {
            xao_find(c, xao_eg_uf(eg))
        }
    } else if al_eq(tag, sym("plit")) {
        let hit = al_map_get_or(xao_eg_hcons(eg), cons(sym("leaf"), tail(repl)), -1);
        if (hit < 0) {
            None
        } else {
            xao_find(hit, xao_eg_uf(eg))
        }
    } else if al_eq(tag, sym("papp")) {
        let ra = xao_rhs_resolve_args(nth(2, repl), env, eg, None);
        if head(ra).is_none() {
            None
        } else {
            let hit = al_map_get_or(xao_eg_hcons(eg), vec![sym("app"), nth(1, repl), tail(ra)], -1);
            if (hit < 0) {
                None
            } else {
                xao_find(hit, xao_eg_uf(eg))
            }
        }
    } else {
        None
    }
}

/// Match record: (vec cid env pat repl rname dir is-bidi pure-vars int-reqs)
pub fn xao_queue_envs(envs: Val, cid: Val, pat: Val, repl: Val, rname: Val, dir: Val, is_bidi: Val, pure_vars: Val, reqs: Val, eg: Val, acc: Val) -> Val {
    if envs.is_none() {
        acc
    } else {
        let env = head(envs);
        let rcid = xao_rhs_resolve(repl, env, eg);
        if ((!rcid.is_none()) && (rcid == cid)) {
            xao_queue_envs(tail(envs), cid, pat, repl, rname, dir, is_bidi, pure_vars, reqs, eg, acc)
        } else {
            let m = vec![cid, env, pat, repl, rname, dir, is_bidi, pure_vars, reqs];
            xao_queue_envs(tail(envs), cid, pat, repl, rname, dir, is_bidi, pure_vars, reqs, eg, cons(m, acc))
        }
    }
}

/// Run e-matching from every op-indexed root e-node matching a law's top-level operator.
pub fn xao_ematch_root_nids(nids: Val, pargs: Val, parglen: Val, pat: Val, repl: Val, rname: Val, dir: Val, is_bidi: Val, pure_vars: Val, reqs: Val, empty_env: Val, eg: Val, acc: Val) -> Val {
    if nids.is_none() {
        acc
    } else {
        let nid = head(nids);
        let enode = xao_nd_enode(xao_eg_raw(eg).get(nid));
        let args = head(tail(tail(enode)));
        if al_truthy(&(xao_list_len_eq_fast(args, parglen))) {
            let cid = xao_find(nid, xao_eg_uf(eg));
            let envs = xao_ematch_args(pargs, args, vec![empty_env], eg);
            let nacc = xao_queue_envs(envs, cid, pat, repl, rname, dir, is_bidi, pure_vars, reqs, eg, acc);
            xao_ematch_root_nids(tail(nids), pargs, parglen, pat, repl, rname, dir, is_bidi, pure_vars, reqs, empty_env, eg, nacc)
        } else {
            xao_ematch_root_nids(tail(nids), pargs, parglen, pat, repl, rname, dir, is_bidi, pure_vars, reqs, empty_env, eg, acc)
        }
    }
}

/// Collect non-redundant matches, skipping unavailable heads or literals before scanning e-classes.
pub fn xao_ematch_rule_dir(dr: Vec<Val>, empty_env: XaoSymIntMap, eg: Vec<Val>, shadow: XaoShadowSet) -> Vec<Vec<Val>> {
    let pat = al_at(dr, 2);
    let tag = head(pat);
    let hc = xao_eg_hcons(eg);
    let repl = al_at(dr, 3);
    if al_eq(tag, sym("papp")) {
        let nids = xao_eg_opnids(eg).get(head(tail(pat)));
        if (nids.is_none() ||
            (!(al_truthy(&(xao_all_match_literals_p(al_at(dr, 10), hc))))) ||
            (!(al_truthy(&(xao_match_heads_present_p(al_at(dr, 11), xao_eg_opnids(eg)))))) ||
            al_truthy(&(xao_pat_uses_shadow_p(pat, shadow))) ||
            al_truthy(&(xao_pat_uses_shadow_p(repl, shadow)))) {
            None
        } else {
            xao_ematch_root_nids(nids, head(tail(tail(pat))), al_at(dr, 9), pat, repl, al_at(dr, 4), al_at(dr, 5), al_at(dr, 6), al_at(dr, 7), al_at(dr, 8), empty_env, eg, None)
        }
    } else if al_eq(tag, sym("plit")) {
        let hit = hc.get(cons(sym("leaf"), tail(pat)));
        if (hit.is_none() ||
            al_truthy(&(xao_pat_uses_shadow_p(pat, shadow))) ||
            al_truthy(&(xao_pat_uses_shadow_p(repl, shadow)))) {
            None
        } else {
            let cid = xao_find(hit, xao_eg_uf(eg));
            xao_queue_envs(vec![empty_env], cid, pat, repl, al_at(dr, 4), al_at(dr, 5), al_at(dr, 6), al_at(dr, 7), al_at(dr, 8), eg, None)
        }
    } else {
        None
    }
}

/// Detect symmetric binary commutativity laws (op x y) <-> (op y x) to avoid redundant backward matching.
pub fn xao_comm_swap_p(lhs: Val, rhs: Val) -> bool {
    if (!(al_eq(head(lhs), sym("papp")) &&
        al_eq(head(rhs), sym("papp")) &&
        al_eq(nth(1, lhs), nth(1, rhs)))) {
        None
    } else {
        let la = nth(2, lhs);
        let ra = nth(2, rhs);
        if al_truthy(&(xao_list_len_eq_fast(la, 2))) {
            if al_truthy(&(xao_list_len_eq_fast(ra, 2))) {
                (
                    al_eq(head(nth(0, la)), sym("pvar")) &&
                    (
                        al_eq(head(nth(1, la)), sym("pvar")) &&
                        ((nth(0, la) == nth(1, ra)) && (nth(1, la) == nth(0, ra)))
                    )
                )
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Pre-indexed law bundle (vec 'law-idx op-rules lit-rules rel-ops law-map empty-map):
/// eliminates O(|laws|) scans per saturation iteration while preserving exact rule order.
pub fn xao_rule_tier(is_bidi: bool, lsz: i64, rsz: i64) -> i64 {
    if (!al_truthy(&(is_bidi))) {
        1
    } else if (rsz <= lsz) {
        2
    } else {
        3
    }
}

/// Record cheap atomic literal keys that must exist before an application pattern can match.
/// Leave compound literals to the matcher so a precheck cannot force a deep structural lookup.
pub fn xao_dir_literal_keys(pats: Vec<Val>, acc: Vec<Val>) -> Vec<Val> {
    if pats.is_none() {
        acc
    } else {
        let p = head(pats);
        let __xar_case_k = head(p);
        if __xar_case_k == sym("plit") {
            let v = tail(p);
            xao_dir_literal_keys(tail(pats), if (symbolp(v) || numberp(v) || v.is_none() || al_eq(v, true)) {
                cons(cons(sym("leaf"), v), acc)
            } else {
                acc
            })
        } else if __xar_case_k == sym("papp") {
            xao_dir_literal_keys(tail(pats), xao_dir_literal_keys(head(tail(tail(p))), acc))
        } else {
            xao_dir_literal_keys(tail(pats), acc)
        }
    }
}

/// A missing literal prevents all matches; present literals still need the normal class and shadow checks.
pub fn xao_all_match_literals_p(keys: Vec<Val>, hc: XaoHconsMap) -> bool {
    if keys.is_none() {
        true
    } else {
        (if hc.contains_key(head(keys)) { xao_all_match_literals_p(tail(keys), hc) } else { None })
    }
}

/// Record operators required by nested application patterns, not heads from the replacement.
// local
fn xao_dir_match_heads(pats: Vec<Val>, acc: XaoSymList) -> XaoSymList {
    if pats.is_none() {
        acc
    } else {
        let p = head(pats);
        if al_eq(head(p), sym("papp")) {
            xao_dir_match_heads(tail(pats), xao_dir_match_heads(head(tail(tail(p))), cons(head(tail(p)), acc)))
        } else {
            xao_dir_match_heads(tail(pats), acc)
        }
    }
}

/// A nested application cannot match unless its head occurs in some canonical e-node.
// local
fn xao_match_heads_present_p(heads: XaoSymList, opnids: XaoOpnidsMap) -> bool {
    if heads.is_none() {
        true
    } else {
        if opnids.contains_key(head(heads)) {
            xao_match_heads_present_p(tail(heads), opnids)
        } else {
            None
        }
    }
}

/// Pack one directed rewrite rule with its precomputed arity, literal keys and nested heads.
pub fn xao_make_dir_rule(ridx: i64, tier: i64, pat: Val, repl: Val, rname: Symbol, dir: Symbol, is_bidi: bool, pure_vars: XaoSymList, reqs: XaoReqList) -> Vec<Val> {
    let pargs = (if al_eq(head(pat), sym("papp")) { head(tail(tail(pat))) } else { None });
    vec![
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
}

/// Insert a directed rule into the operator-keyed map (for `'papp` patterns) or literal-rule list (for `'plit` patterns) and mark its head op relevant.
pub fn xao_index_add_dr(dr: Vec<Val>, op_rules: XaoOpRulesMap, lit_rules: Vec<Vec<Val>>, rel_ops: XaoSymSet) -> (XaoOpRulesMap, Vec<Vec<Val>>, XaoSymSet) {
    let pat = al_at(dr, 2);
    let tag = head(pat);
    if al_eq(tag, sym("papp")) {
        let op = nth(1, pat);
        let old = al_map_get_or(op_rules, op, None);
        (map_put(op_rules, op, cons(dr, old)), lit_rules, map_put(rel_ops, op, true))
    } else if al_eq(tag, sym("plit")) {
        (op_rules, cons(dr, lit_rules), rel_ops)
    } else {
        (op_rules, lit_rules, rel_ops)
    }
}

/// Reverse every bucket list in `src` into `dst` so indexed rules stay in original declaration order.
// !unique: dst: (!map k (list v)), -> (!map k (list v))
pub fn xao_reverse_map_lists<K, V>(ks: Vec<K>, src: HashMap<K, Vec<V>>, dst: HashMap<K, Vec<V>>) -> HashMap<K, Vec<V>> {
    if ks.is_none() {
        dst
    } else {
        let key = head(ks);
        xao_reverse_map_lists(tail(ks), src, map_put(dst, key, reverse(al_map_get_or(src, key, None))))
    }
}

/// Seed the relevant-operator map with the constant-foldable fixnum ops (`fx+`, `fx-`, `fx*`) so pure fixnum
/// arithmetic always enters the e-graph.
pub fn xao_add_cf_ops(m: XaoSymSet) -> XaoSymSet {
    map_put(map_put(map_put(m, sym("fx+"), true), sym("fx-"), true), sym("fx*"), true)
}

/// Compile parsed laws into forward and (for non-swap bidirectional laws) backward directed rules indexed by head operator and law name.
pub fn xao_build_law_index_loop(laws: Vec<Vec<Val>>, ridx: i64, op_rules: XaoOpRulesMap, lit_rules: Vec<Vec<Val>>, rel_ops: XaoSymSet, law_map: XaoUniqLawMap) -> Vec<Val> {
    if laws.is_none() {
        let rev_op = xao_reverse_map_lists(map_keys(op_rules), op_rules, HashMap::new());
        vec![sym("law-idx"), rev_op, reverse(lit_rules), xao_add_cf_ops(rel_ops), law_map, HashMap::new()]
    } else {
        let law = head(laws);
        let rname = xao_law_name(law);
        let is_bidi = xao_law_bidi(law);
        let lhs = xao_law_lhs(law);
        let rhs = xao_law_rhs(law);
        let lsz = xao_law_lhs_sz(law);
        let rsz = xao_law_rhs_sz(law);
        let lm1: XaoUniqLawMap = map_put(law_map, rname, law);
        let dr_fwd = xao_make_dir_rule(ridx, xao_rule_tier(is_bidi, lsz, rsz), lhs, rhs, rname, sym("fwd"), is_bidi, xao_law_fwd_pure(law), xao_law_fwd_reqs(law));
        let (or1, lr1, ro1) = xao_index_add_dr(dr_fwd, op_rules, lit_rules, rel_ops);
        if (al_truthy(&(is_bidi)) && (!(al_truthy(&(xao_comm_swap_p(lhs, rhs)))))) {
            let dr_bwd = xao_make_dir_rule(al_wrap((ridx + 1)), xao_rule_tier(true, rsz, lsz), rhs, lhs, rname, sym("bwd"), true, xao_law_bwd_pure(law), xao_law_bwd_reqs(law));
            let (or2, lr2, ro2) = xao_index_add_dr(dr_bwd, or1, lr1, ro1);
            xao_build_law_index_loop(tail(laws), al_wrap((ridx + 2)), or2, lr2, ro2, lm1)
        } else {
            xao_build_law_index_loop(tail(laws), al_wrap((ridx + 2)), or1, lr1, ro1, lm1)
        }
    }
}

/// Build the `'law-idx` dispatch structure indexing all active laws by head operator, literal patterns, relevant ops, and name.
pub fn xao_build_law_index(laws: Vec<Vec<Val>>) -> Vec<Val> {
    xao_build_law_index_loop(laws, 0, HashMap::new(), None, HashMap::new(), HashMap::new())
}

/// Return `laws` unchanged if already indexed as a `'law-idx` vector, otherwise build the index on demand.
pub fn xao_ensure_law_index(laws: Val) -> Vec<Val> {
    if (vecp(laws) && al_eq(al_at(laws, 0), sym("law-idx"))) {
        laws
    } else {
        xao_build_law_index(laws)
    }
}

/// Merge two rule-index-sorted directed-rule lists while preserving deterministic declaration order across operators.
pub fn xao_merge_two_dr(a: Vec<Vec<Val>>, b: Vec<Vec<Val>>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if a.is_none() {
        xao_rev_append(acc, b)
    } else if b.is_none() {
        xao_rev_append(acc, a)
    } else if (al_at(head(a), 0) < al_at(head(b), 0)) {
        xao_merge_two_dr(tail(a), b, cons(head(a), acc))
    } else {
        xao_merge_two_dr(a, tail(b), cons(head(b), acc))
    }
}

/// K-way fold that merges active per-operator directed-rule lists into one index-ordered stream.
pub fn xao_merge_dr_lists(lists: Vec<Vec<Vec<Val>>>, acc: Vec<Vec<Val>>) -> Vec<Vec<Val>> {
    if lists.is_none() {
        acc
    } else {
        xao_merge_dr_lists(tail(lists), xao_merge_two_dr(acc, head(lists), None))
    }
}

/// Gather directed-rule buckets for unshadowed operators actually present in the current e-graph.
pub fn xao_collect_active_dr_lists(ops: XaoSymList, op_rules: XaoOpRulesMap, shadow: XaoShadowSet, acc: Vec<Vec<Vec<Val>>>) -> Vec<Vec<Vec<Val>>> {
    if ops.is_none() {
        acc
    } else {
        let op = head(ops);
        if shadow.contains_key(op) {
            xao_collect_active_dr_lists(tail(ops), op_rules, shadow, acc)
        } else {
            let rs = al_map_get_or(op_rules, op, None);
            if rs.is_none() {
                xao_collect_active_dr_lists(tail(ops), op_rules, shadow, acc)
            } else {
                xao_collect_active_dr_lists(tail(ops), op_rules, shadow, cons(rs, acc))
            }
        }
    }
}

/// Run e-matching over the active directed rules and bucket hits into shrinking (tier 1), neutral (tier 2), and expanding (tier 3) priority queues.
pub fn xao_match_active_drs(drs: Val, empty_env: Val, eg: Val, shadow: Val, t1: Val, t2: Val, t3: Val) -> Val {
    if drs.is_none() {
        if (t1.is_none() && t2.is_none() && t3.is_none()) {
            None
        } else {
            xao_rev_append(t1, xao_rev_append(t2, reverse(t3)))
        }
    } else {
        let dr = head(drs);
        let tier = al_at(dr, 1);
        let hits = xao_ematch_rule_dir(dr, empty_env, eg, shadow);
        if hits.is_none() {
            xao_match_active_drs(tail(drs), empty_env, eg, shadow, t1, t2, t3)
        } else if (tier == 1) {
            xao_match_active_drs(tail(drs), empty_env, eg, shadow, xao_rev_append(hits, t1), t2, t3)
        } else if (tier == 2) {
            xao_match_active_drs(tail(drs), empty_env, eg, shadow, t1, xao_rev_append(hits, t2), t3)
        } else {
            xao_match_active_drs(tail(drs), empty_env, eg, shadow, t1, t2, xao_rev_append(hits, t3))
        }
    }
}

/// Collect all tiered e-graph rewrite matches for the current iteration using only literal rules and unshadowed operators present in `eg`.
pub fn xao_collect_matches_indexed(law_idx: Val, eg: Val, shadow: Val) -> Val {
    let op_rules = al_at(law_idx, 1);
    let lit_rules = al_at(law_idx, 2);
    let empty_env = al_at(law_idx, 5);
    let rlists0 = (if lit_rules.is_none() { None } else { vec![lit_rules] });
    let rlists = xao_collect_active_dr_lists(map_keys(xao_eg_opnids(eg)), op_rules, shadow, rlists0);
    if rlists.is_none() {
        None
    } else if tail(rlists).is_none() {
        xao_match_active_drs(head(rlists), empty_env, eg, shadow, None, None, None)
    } else {
        let merged = xao_merge_dr_lists(tail(rlists), head(rlists));
        xao_match_active_drs(merged, empty_env, eg, shadow, None, None, None)
    }
}

/// Concretize matched env vars -> smallest AST-size nid in each e-class
pub fn xao_nd_size_eval(nd: Val) -> Val {
    let sz = xao_nd_size(nd);
    if (sz >= 0) {
        sz
    } else {
        xao_ast_size(xao_nd_expr(nd))
    }
}

/// Select the smallest AST-size concrete node ID in an e-class (breaking ties by lower ID).
pub fn xao_scan_min_nid(nids: XaoIntList, bnid: i64, bsz: i64, rawtbl: XaoRawTable) -> i64 {
    if nids.is_none() {
        bnid
    } else {
        let n = head(nids);
        let sz = xao_nd_size_eval(rawtbl.get(n));
        if ((sz < bsz) || ((sz == bsz) && (n < bnid))) {
            xao_scan_min_nid(tail(nids), n, sz, rawtbl)
        } else {
            xao_scan_min_nid(tail(nids), bnid, bsz, rawtbl)
        }
    }
}

/// Pick the minimal-AST concrete representative node ID from an e-class for proof-safe instantiation.
pub fn xao_pick_min_nid(cid: i64, eg: Vec<Val>) -> i64 {
    let rcid = xao_find(cid, xao_eg_uf(eg));
    let nids = al_map_get_or(xao_eg_classes(eg), rcid, None);
    if nids.is_none() {
        rcid
    } else if tail(nids).is_none() {
        head(nids)
    } else {
        let rawtbl = xao_eg_raw(eg);
        let n0 = head(nids);
        xao_scan_min_nid(tail(nids), n0, xao_nd_size_eval(rawtbl.get(n0)), rawtbl)
    }
}

/// Map every matched pattern variable from its e-class ID to a minimal concrete node ID.
pub fn xao_concretize_env_loop(keys: XaoSymList, env: XaoSymIntMap, eg: Vec<Val>, acc: XaoUniqSymIntMap) -> XaoUniqSymIntMap {
    if keys.is_none() {
        acc
    } else {
        let v = head(keys);
        let cid = env.get(v);
        let nid = xao_pick_min_nid(cid, eg);
        xao_concretize_env_loop(tail(keys), env, eg, map_put(acc, v, nid))
    }
}

/// Verify cached purity of all concretized pattern variables required pure by a rewrite rule under `tctx`.
pub fn xao_check_cenv_pure_ctx(pvars: XaoSymList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, impure_fns: Val, tctx: Val) -> bool {
    if pvars.is_none() {
        true
    } else {
        let v = head(pvars);
        let nid = al_map_get_or(cenv, v, -1);
        if (nid < 0) {
            None
        } else {
            let nd = rawtbl.get(nid);
            let p = xao_nd_pure(nd);
            if al_eq(p, true) {
                xao_check_cenv_pure_ctx(tail(pvars), cenv, rawtbl, shadow, impure_fns, tctx)
            } else if (p.is_none() && tctx.is_none()) {
                None
            } else if al_truthy(&(xao_pure_expr_sh_ctx_p(xao_nd_expr(nd), shadow, impure_fns, tctx))) {
                xao_check_cenv_pure_ctx(tail(pvars), cenv, rawtbl, shadow, impure_fns, tctx)
            } else {
                None
            }
        }
    }
}

/// Verify cached purity of all concretized pattern variables required pure by a rewrite rule.
pub fn xao_check_cenv_pure(pvars: XaoSymList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, impure_fns: Val) -> bool {
    xao_check_cenv_pure_ctx(pvars, cenv, rawtbl, shadow, impure_fns, None)
}

/// Verify type and totality guards on the concrete expressions chosen for a matched rewrite under `tctx`.
pub fn xao_check_cenv_reqs_ctx(reqs: XaoReqList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    if reqs.is_none() {
        true
    } else {
        let rq = head(reqs);
        let v = head(rq);
        let kind = tail(rq);
        let nid = al_map_get_or(cenv, v, -1);
        if (nid < 0) {
            None
        } else {
            let nd = rawtbl.get(nid);
            if nd.is_none() {
                None
            } else if al_truthy(&(xao_expr_satisfies_req_ctx_p(xao_nd_expr(nd), kind, shadow, int_vars, tctx))) {
                xao_check_cenv_reqs_ctx(tail(reqs), cenv, rawtbl, shadow, int_vars, tctx)
            } else {
                None
            }
        }
    }
}

/// Verify type and totality guards on the concrete expressions chosen for a matched rewrite.
pub fn xao_check_cenv_reqs(reqs: XaoReqList, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap) -> bool {
    xao_check_cenv_reqs_ctx(reqs, cenv, rawtbl, shadow, int_vars, None)
}

/// Concrete expression of every bound law variable of a concretized e-match.
pub fn xao_cenv_exprs(ks: Val, cenv: XaoSymIntMap, rawtbl: XaoRawTable, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        let nd = rawtbl.get(cenv.get(head(ks)));
        xao_cenv_exprs(tail(ks), cenv, rawtbl, (if nd.is_none() { acc } else { map_put(acc, head(ks), xao_nd_expr(nd)) }))
    }
}

/// Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow`, `int-vars`, and `tctx`.
pub fn xao_cenv_has_non_int_ctx_p(ks: Val, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    if ks.is_none() {
        None
    } else {
        let nd = rawtbl.get(cenv.get(head(ks)));
        if ((!nd.is_none()) &&
            al_truthy(&(xao_expr_may_be_non_int_ctx_p(xao_nd_expr(nd), shadow, int_vars, tctx)))) {
            true
        } else {
            xao_cenv_has_non_int_ctx_p(tail(ks), cenv, rawtbl, shadow, int_vars, tctx)
        }
    }
}

/// Return true if any concretized e-match variable maps to a potentially non-i64 expression under `shadow` and `int-vars`.
pub fn xao_cenv_has_non_int_p(ks: Val, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap) -> bool {
    xao_cenv_has_non_int_ctx_p(ks, cenv, rawtbl, shadow, int_vars, None)
}

/// Return true if any concretized e-match variable mentions an `int`- or `num`-typed value under `shadow` and `tctx`.
pub fn xao_cenv_has_nonfix_typed_ctx_p(ks: Val, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, tctx: Val) -> bool {
    if ks.is_none() {
        None
    } else {
        let nd = rawtbl.get(cenv.get(head(ks)));
        if ((!nd.is_none()) &&
            al_truthy(&(xao_expr_has_nonfix_typed_ctx_p(xao_nd_expr(nd), shadow, int_vars, tctx)))) {
            true
        } else {
            xao_cenv_has_nonfix_typed_ctx_p(tail(ks), cenv, rawtbl, shadow, int_vars, tctx)
        }
    }
}

/// Return true if any concretized e-match variable mentions an `int`- or `num`-typed value.
pub fn xao_cenv_has_nonfix_typed_p(ks: Val, cenv: XaoSymIntMap, rawtbl: XaoRawTable, int_vars: XaoSymAnyMap) -> bool {
    xao_cenv_has_nonfix_typed_ctx_p(ks, cenv, rawtbl, HashMap::new(), int_vars, None)
}

/// E-graph form of xao-law-type-ok-k-ctx-p on the match's concrete expressions under `tctx`, with the same
/// fail-closed T11 exact-int gate in front of the i64 guard.
pub fn xao_match_type_ok_ctx_p(rname: Val, repl: Val, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, k: Val, tctx: Val) -> bool {
    if ((!al_truthy(&(xao_exact_int_safe_law_p(rname)))) &&
        al_truthy(&(xao_cenv_has_nonfix_typed_ctx_p(map_keys(cenv), cenv, rawtbl, shadow, int_vars, tctx)))) {
        None
    } else if (al_truthy(&(xao_i64_law_p(rname))) &&
        al_truthy(&(xao_cenv_has_non_int_ctx_p(map_keys(cenv), cenv, rawtbl, shadow, int_vars, tctx)))) {
        None
    } else if (al_truthy(&(xao_type_narrowing_law_p(rname))) && k.is_none()) {
        None
    } else if (al_truthy(&(xao_type_narrowing_law_p(rname))) ||
        al_eq(rname, sym("if-true")) ||
        al_eq(rname, sym("if-false"))) {
        let xenv = xao_cenv_exprs(map_keys(cenv), cenv, rawtbl, HashMap::new());
        let res = xao_subst_sexp(repl, xenv);
        if al_truthy(&(head(res))) {
            xao_law_type_ok_k_ctx_p(rname, xenv, tail(res), shadow, int_vars, k, tctx)
        } else {
            None
        }
    } else {
        true
    }
}

/// E-graph form of xao-law-type-ok-k-p without extra effect/alias context.
pub fn xao_match_type_ok_p(rname: Val, repl: Val, cenv: XaoSymIntMap, rawtbl: XaoRawTable, shadow: XaoShadowSet, int_vars: XaoSymAnyMap, k: Val) -> bool {
    xao_match_type_ok_ctx_p(rname, repl, cenv, rawtbl, shadow, int_vars, k, None)
}

/// Recursively intern substituted argument patterns into the e-graph.
pub fn xao_intern_subst_list(pats: Vec<Val>, cenv: XaoSymIntMap, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet, acc: XaoIntList) -> (XaoIntList, Vec<Val>) {
    if pats.is_none() {
        (reverse(acc), eg)
    } else {
        let (cid, eg1) = xao_intern_subst(head(pats), cenv, eg, impure_fns, shadow);
        xao_intern_subst_list(tail(pats), cenv, eg1, impure_fns, shadow, cons(cid, acc))
    }
}

/// Instantiate and intern a compiled pattern under a concrete node-ID substitution.
pub fn xao_intern_subst(pat: Val, cenv: XaoSymIntMap, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet) -> (i64, Vec<Val>) {
    let tag = head(pat);
    if al_eq(tag, sym("pvar")) {
        (cenv.get(tail(pat)), eg)
    } else if al_eq(tag, sym("plit")) {
        xao_intern_raw(cons(sym("leaf"), tail(pat)), eg, impure_fns, shadow)
    } else if al_eq(tag, sym("papp")) {
        let (cids, eg1) = xao_intern_subst_list(nth(2, pat), cenv, eg, impure_fns, shadow, None);
        xao_intern_raw(vec![sym("app"), nth(1, pat), cids], eg1, impure_fns, shadow)
    } else {
        (0, eg)
    }
}

/// Tag a node's canonical hash-cons entry as reduced so extraction prefers the simplified result on cost ties.
pub fn xao_mark_reduced(nid: i64, eg: Vec<Val>) -> Vec<Val> {
    let nd = xao_eg_raw(eg).get(nid);
    let cn = xao_canon_enode(xao_nd_enode(nd), xao_eg_uf(eg));
    let target = al_map_get_or(xao_eg_hcons(eg), cn, nid);
    vec![
        xao_eg_next(eg),
        xao_eg_uf(eg),
        xao_eg_raw(eg),
        xao_eg_hcons(eg),
        xao_eg_classes(eg),
        xao_eg_pedges(eg),
        map_put(xao_eg_reduced(eg), target, true),
        xao_eg_opnids(eg)
    ]
}

/// Guard-check, concretize, intern, and union one e-match under the node cap and effect/alias context `tctx`.
pub fn xao_apply_one_match_ctx(m: Val, node_cap: Val, eg: Val, impure_fns: Val, shadow: Val, int_vars: Val, rctx: Val, tctx: Val) -> Val {
    let hardcap = al_wrap((node_cap * 4));
    if ((node_cap <= 0) || (xao_eg_next(eg) >= hardcap)) {
        (None, eg)
    } else {
        let cid = xao_find(al_at(m, 0), xao_eg_uf(eg));
        let env = al_at(m, 1);
        let pat = al_at(m, 2);
        let repl = al_at(m, 3);
        let rname = al_at(m, 4);
        let dir = al_at(m, 5);
        let is_bidi = al_at(m, 6);
        let pvars = al_at(m, 7);
        let reqs = al_at(m, 8);
        let rcid = xao_rhs_resolve(repl, env, eg);
        if ((!rcid.is_none()) && (rcid == cid)) {
            (None, eg)
        } else if (rcid.is_none() && (xao_eg_hcons(eg).len() >= node_cap)) {
            (None, eg)
        } else {
            let cenv = xao_concretize_env_loop(map_keys(env), env, eg, HashMap::new());
            if (!(al_truthy(&(xao_check_cenv_pure_ctx(pvars, cenv, xao_eg_raw(eg), shadow, impure_fns, tctx))) &&
                al_truthy(&(xao_check_cenv_reqs_ctx(reqs, cenv, xao_eg_raw(eg), shadow, int_vars, tctx))) &&
                al_truthy(&(xao_match_type_ok_ctx_p(rname, repl, cenv, xao_eg_raw(eg), shadow, int_vars, if ((!rctx.is_none()) && (cid == xao_find(head(rctx), xao_eg_uf(eg)))) {
                    tail(rctx)
                } else {
                    None
                }, tctx))))) {
                (None, eg)
            } else {
                let (nidl, eg1) = xao_intern_subst(pat, cenv, eg, impure_fns, shadow);
                let (nidr, eg2) = xao_intern_subst(repl, cenv, eg1, impure_fns, shadow);
                let eg3 = (if al_truthy(&(is_bidi)) { eg2 } else { xao_mark_reduced(nidl, eg2) });
                let rl = xao_find(nidl, xao_eg_uf(eg3));
                let rr = xao_find(nidr, xao_eg_uf(eg3));
                if (rl == rr) {
                    (None, eg3)
                } else {
                    let edge = vec![nidl, nidr, sym("rule"), rname, dir];
                    (true, xao_union_roots(rl, rr, edge, eg3))
                }
            }
        }
    }
}

/// Guard-check, concretize, intern, and union one e-match without extra effect/alias context.
pub fn xao_apply_one_match(m: Val, node_cap: Val, eg: Val, impure_fns: Val, shadow: Val, int_vars: Val, rctx: Val) -> Val {
    xao_apply_one_match_ctx(m, node_cap, eg, impure_fns, shadow, int_vars, rctx, None)
}

/// Apply a batch of tiered e-matches to the e-graph under `tctx` and report whether any union occurred.
pub fn xao_apply_matches_loop_ctx(matches: Val, node_cap: Val, eg: Val, impure_fns: Val, shadow: Val, int_vars: Val, rctx: Val, tctx: Val, chg: Val) -> Val {
    if matches.is_none() {
        (chg, eg)
    } else {
        let (schg, eg1) = xao_apply_one_match_ctx(head(matches), node_cap, eg, impure_fns, shadow, int_vars, rctx, tctx);
        xao_apply_matches_loop_ctx(tail(matches), node_cap, eg1, impure_fns, shadow, int_vars, rctx, tctx, (if al_truthy(&(chg)) { chg } else { schg }))
    }
}

/// Apply a batch of tiered e-matches to the e-graph and report whether any union occurred.
pub fn xao_apply_matches_loop(matches: Val, node_cap: Val, eg: Val, impure_fns: Val, shadow: Val, int_vars: Val, rctx: Val, chg: Val) -> Val {
    xao_apply_matches_loop_ctx(matches, node_cap, eg, impure_fns, shadow, int_vars, rctx, None, chg)
}

/// Safe constant folding pass inside e-graph saturation
/// Find an exact integer literal leaf node inside an e-class for constant folding.
pub fn xao_find_num_nid(nids: XaoIntList, rawtbl: XaoRawTable) -> Val {
    if nids.is_none() {
        None
    } else {
        let nid = head(nids);
        let enode = xao_nd_enode(rawtbl.get(nid));
        if (al_eq(head(enode), sym("leaf")) && al_truthy(&(xao_int_lit_p(tail(enode))))) {
            nid
        } else {
            xao_find_num_nid(tail(nids), rawtbl)
        }
    }
}

/// Constant-fold a binary arithmetic e-node when both child classes contain exact integer literals.
pub fn xao_try_fold_nid(op: Symbol, nid: i64, node_cap: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet) -> (bool, Vec<Val>) {
    xao_try_fold_nid_g(op, nid, node_cap, eg, impure_fns, shadow, None)
}

/// Constant-fold one e-node; gen selects the generic + - * evaluator (root exception only) over the fixnum one.
pub fn xao_try_fold_nid_g(op: Symbol, nid: i64, node_cap: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet, gen: Val) -> (bool, Vec<Val>) {
    if ((node_cap <= 0) || shadow.contains_key(op) || (xao_eg_next(eg) >= al_wrap((node_cap * 4)))) {
        (None, eg)
    } else {
        let enode = xao_nd_enode(xao_eg_raw(eg).get(nid));
        let args = nth(2, enode);
        if (!(al_truthy(&(xao_list_len_eq(args, 2))))) {
            (None, eg)
        } else {
            let uf = xao_eg_uf(eg);
            let cls = xao_eg_classes(eg);
            let rawtbl = xao_eg_raw(eg);
            let c1 = xao_find(nth(0, args), uf);
            let c2 = xao_find(nth(1, args), uf);
            let n1 = xao_find_num_nid(al_map_get_or(cls, c1, None), rawtbl);
            let n2 = xao_find_num_nid(al_map_get_or(cls, c2, None), rawtbl);
            if (n1.is_none() || n2.is_none()) {
                (None, eg)
            } else {
                let v1 = xao_nd_expr(rawtbl.get(n1));
                let v2 = xao_nd_expr(rawtbl.get(n2));
                let ev = if al_truthy(&(gen)) {
                    xao_eval_generic_fold(op, v1, v2)
                } else {
                    xao_eval_const_fold(op, v1, v2)
                };
                if head(ev).is_none() {
                    (None, eg)
                } else {
                    let res = tail(ev);
                    let rcid = xao_find(nid, uf);
                    let hit = al_map_get_or(xao_eg_hcons(eg), cons(sym("leaf"), res), -1);
                    if ((hit >= 0) && (xao_find(hit, uf) == rcid)) {
                        (None, eg)
                    } else if ((hit < 0) && (xao_eg_hcons(eg).len() >= node_cap)) {
                        (None, eg)
                    } else {
                        let (nidl, eg1) = xao_intern_raw(vec![sym("app"), op, vec![n1, n2]], eg, impure_fns, shadow);
                        let (nidr, eg2) = xao_intern_raw(cons(sym("leaf"), res), eg1, impure_fns, shadow);
                        let eg3 = xao_mark_reduced(nidl, eg2);
                        let rl = xao_find(nidl, xao_eg_uf(eg3));
                        let rr = xao_find(nidr, xao_eg_uf(eg3));
                        if (rl == rr) {
                            (None, eg3)
                        } else {
                            let edge = vec![nidl, nidr, sym("const-fold"), sym("const-fold"), sym("fwd")];
                            (true, xao_union_roots(rl, rr, edge, eg3))
                        }
                    }
                }
            }
        }
    }
}

/// Attempt constant folding across all e-nodes indexed under one arithmetic operator.
pub fn xao_fold_op_nids(op: Symbol, nids: XaoIntList, node_cap: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet, chg: bool) -> (bool, Vec<Val>) {
    if nids.is_none() {
        (chg, eg)
    } else {
        let (schg, eg1) = xao_try_fold_nid(op, head(nids), node_cap, eg, impure_fns, shadow);
        xao_fold_op_nids(op, tail(nids), node_cap, eg1, impure_fns, shadow, (if al_truthy(&(chg)) { chg } else { schg }))
    }
}

/// Run constant folding across all foldable unshadowed arithmetic operators.
pub fn xao_const_fold_ops_loop(ops: XaoSymList, node_cap: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet, chg: bool) -> (bool, Vec<Val>) {
    if ops.is_none() {
        (chg, eg)
    } else {
        let op = head(ops);
        let nids = (if shadow.contains_key(op) { None } else { al_map_get_or(xao_eg_opnids(eg), op, None) });
        if nids.is_none() {
            xao_const_fold_ops_loop(tail(ops), node_cap, eg, impure_fns, shadow, chg)
        } else {
            let (schg, eg1) = xao_fold_op_nids(op, nids, node_cap, eg, impure_fns, shadow, None);
            xao_const_fold_ops_loop(tail(ops), node_cap, eg1, impure_fns, shadow, (if al_truthy(&(chg)) { chg } else { schg }))
        }
    }
}

/// Execute one saturation constant-folding pass over the fixnum ops fx+, fx- and fx* (see xao-const-fold-op-p).
pub fn xao_const_fold_pass(node_cap: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet) -> (bool, Vec<Val>) {
    xao_const_fold_ops_loop(vec![sym("fx+"), sym("fx-"), sym("fx*")], node_cap, eg, impure_fns, shadow, None)
}

/// Generic + - * folding restricted to the root e-class of a def body root whose declared return class is i64.
pub fn xao_root_fold_pass(rctx: Val, node_cap: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet) -> (bool, Vec<Val>) {
    if (rctx.is_none() || (!(al_eq(tail(rctx), sym("i64"))))) {
        (None, eg)
    } else {
        xao_root_fold_ops(vec![sym("+"), sym("-"), sym("*")], head(rctx), node_cap, eg, impure_fns, shadow, None)
    }
}

/// Fold the root-class nodes of each unshadowed generic op in turn.
pub fn xao_root_fold_ops(ops: Val, root_nid: i64, node_cap: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet, chg: bool) -> (bool, Vec<Val>) {
    if ops.is_none() {
        (chg, eg)
    } else {
        let nids = if shadow.contains_key(head(ops)) {
            None
        } else {
            al_map_get_or(xao_eg_opnids(eg), head(ops), None)
        };
        let (schg, eg1) = xao_root_fold_nids(head(ops), nids, root_nid, node_cap, eg, impure_fns, shadow, None);
        xao_root_fold_ops(tail(ops), root_nid, node_cap, eg1, impure_fns, shadow, (if al_truthy(&(chg)) { chg } else { schg }))
    }
}

/// Fold only those nodes of one generic op that sit in the root e-class.
pub fn xao_root_fold_nids(op: Symbol, nids: XaoIntList, root_nid: i64, node_cap: i64, eg: Vec<Val>, impure_fns: Val, shadow: XaoShadowSet, chg: bool) -> (bool, Vec<Val>) {
    if nids.is_none() {
        (chg, eg)
    } else if (xao_find(head(nids), xao_eg_uf(eg)) == xao_find(root_nid, xao_eg_uf(eg))) {
        let (schg, eg1) = xao_try_fold_nid_g(op, head(nids), node_cap, eg, impure_fns, shadow, true);
        xao_root_fold_nids(op, tail(nids), root_nid, node_cap, eg1, impure_fns, shadow, (if al_truthy(&(chg)) { chg } else { schg }))
    } else {
        xao_root_fold_nids(op, tail(nids), root_nid, node_cap, eg, impure_fns, shadow, chg)
    }
}

/// Check if an e-class already contains an unreduced leaf node (minimum possible cost).
pub fn xao_root_const_opt_loop(nids: XaoIntList, rawtbl: XaoRawTable, red: XaoIntSet) -> bool {
    if nids.is_none() {
        None
    } else {
        let nid = head(nids);
        let enode = xao_nd_enode(rawtbl.get(nid));
        if (al_eq(head(enode), sym("leaf")) && (!red.contains_key(nid))) {
            true
        } else {
            xao_root_const_opt_loop(tail(nids), rawtbl, red)
        }
    }
}

/// Short-circuit saturation early once the root e-class contains an irreducible leaf.
pub fn xao_root_optimal_p(root_nid: i64, eg: Vec<Val>) -> bool {
    let rcid = xao_find(root_nid, xao_eg_uf(eg));
    let nids = al_map_get_or(xao_eg_classes(eg), rcid, None);
    xao_root_const_opt_loop(nids, xao_eg_raw(eg), xao_eg_reduced(eg))
}

/// Drive equality saturation under effect/alias context `tctx` until fixed point, leaf optimality, or cap.
pub fn xao_sat_loop_ctx(eg: Val, root_nid: Val, law_idx: Val, iter: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, rctx: Val, tctx: Val) -> Val {
    if ((max_iters <= 0) || (node_cap <= 0) || (iter >= max_iters)) {
        (iter, eg)
    } else if al_truthy(&(xao_root_optimal_p(root_nid, eg))) {
        (iter, eg)
    } else {
        let matches = xao_collect_matches_indexed(law_idx, eg, shadow);
        let (fchg0, eg0) = xao_const_fold_pass(node_cap, eg, impure_fns, shadow);
        let (gchg, eg1) = xao_root_fold_pass(rctx, node_cap, eg0, impure_fns, shadow);
        let (mchg, eg2) = xao_apply_matches_loop_ctx(matches, node_cap, eg1, impure_fns, shadow, int_vars, rctx, tctx, None);
        if (!(al_truthy(&(fchg0)) || al_truthy(&(gchg)) || al_truthy(&(mchg)))) {
            (iter, eg2)
        } else {
            let eg3 = xao_rebuild(eg2);
            xao_sat_loop_ctx(eg3, root_nid, law_idx, al_wrap((iter + 1)), max_iters, node_cap, impure_fns, shadow, int_vars, rctx, tctx)
        }
    }
}

/// Drive equality saturation without extra effect/alias context.
pub fn xao_sat_loop(eg: Val, root_nid: Val, law_idx: Val, iter: Val, max_iters: Val, node_cap: Val, impure_fns: Val, shadow: Val, int_vars: Val, rctx: Val) -> Val {
    xao_sat_loop_ctx(eg, root_nid, law_idx, iter, max_iters, node_cap, impure_fns, shadow, int_vars, rctx, None)
}

/// Cost model (scaled x10 so directional reduced tie-break +1 never alters real costs):
///   leaf/constants: 10 (1)
///   fxshl/fxshr:    10 (1)
///   cheap ALU ops:  20 (2) (+, -, fx+, fx-, fxand, fxor, fxxor, not, car, cdr)
///   general calls:  30 (3)
///   expensive ops:  40 (4) (fx*, *, /, mod, fx/, fxmod, reverse, append)
pub fn xao_op_cost(op: Val) -> Val {
    let __xar_case_k = op;
    if __xar_case_k == sym("fxshl") || __xar_case_k == sym("fxshr") {
        10
    } else if __xar_case_k == sym("+") || __xar_case_k == sym("-") || __xar_case_k == sym("fx+") || __xar_case_k == sym("fx-") || __xar_case_k == sym("fxand") || __xar_case_k == sym("fxor") || __xar_case_k == sym("fxxor") || __xar_case_k == sym("not") || __xar_case_k == sym("car") || __xar_case_k == sym("cdr") {
        20
    } else if __xar_case_k == sym("fx*") || __xar_case_k == sym("*") || __xar_case_k == sym("/") || __xar_case_k == sym("mod") || __xar_case_k == sym("fx/") || __xar_case_k == sym("fxmod") || __xar_case_k == sym("reverse") || __xar_case_k == sym("append") {
        40
    } else {
        30
    }
}

/// Generate packed and sparse relaxation from one class/member traversal.
/// Only cost lookup and updates differ; both preserve tail calls and the node ID tie-break.
// macro
pub fn xao_define_cost_relax(name: Val, cost_type: Val, packed: Val) -> Val {
    let skip = vec![name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0, None, -1, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")];
    let total = if al_truthy(&(packed)) {
        vec![
            vec![sym("cost"), vec![sym("at"), sym("costs"), vec![sym("fx*"), sym("rc"), 2]]],
            vec![sym("sum"), vec![sym("fx+"), sym("cur-acc"), sym("cost")]]
        ]
    } else {
        vec![
            vec![sym("entry"), vec![sym("get"), sym("costs"), sym("rc")]],
            vec![
                sym("sum"),
                vec![
                    sym("if"),
                    vec![sym("null"), sym("entry")],
                    -1,
                    vec![sym("fx+"), sym("cur-acc"), vec![sym("car"), sym("entry")]]
                ]
            ]
        ]
    };
    let best = if al_truthy(&(packed)) {
        vec![
            vec![sym("slot"), vec![sym("fx*"), sym("cid"), 2]],
            vec![sym("cur"), vec![sym("at"), sym("costs"), sym("slot")]],
            vec![sym("best-slot"), vec![sym("fx+"), sym("slot"), 1]]
        ]
    } else {
        vec![vec![sym("cur"), vec![sym("get"), sym("costs"), sym("cid")]]]
    };
    vec![sym("def"), name, vec![vec![sym("all-ckeys"), sym("xao-int-list")], vec![sym("ckeys"), sym("xao-int-list")], vec![sym("nids"), sym("xao-int-list")], vec![sym("cid"), sym("i64")], vec![sym("cur-nid"), sym("i64")], vec![sym("cur-args"), sym("xao-int-list")], vec![sym("cur-acc"), sym("i64")], vec![sym("cls"), sym("xao-class-map")], vec![sym("costs"), cost_type], vec![sym("uf"), sym("xao-int-map")], vec![sym("rawtbl"), sym("xao-raw-table")], vec![sym("red"), sym("xao-int-set")], vec![sym("chg"), sym("bool")], vec![sym("lim"), sym("i64")]], sym("->"), cost_type, vec![sym("cond"), vec![vec![sym("not"), vec![sym("null"), sym("cur-args")]], vec![sym("let*"), vec![vec![sym("rc"), vec![sym("xao-find"), vec![sym("car"), sym("cur-args")], sym("uf")]], unquote_splicing(total)], vec![sym("if"), if al_truthy(&(packed)) {
        vec![sym("or"), vec![sym("fx<"), sym("cost"), 0], vec![sym("fx<"), sym("sum"), 0]]
    } else {
        vec![sym("fx<"), sym("sum"), 0]
    }, skip, vec![name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), sym("cur-nid"), vec![sym("cdr"), sym("cur-args")], sym("sum"), sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]]], vec![vec![sym("fx>="), sym("cur-acc"), 0], vec![sym("let*"), best, vec![sym("if"), if al_truthy(&(packed)) {
        vec![
            sym("or"),
            vec![sym("fx<"), sym("cur"), 0],
            vec![sym("fx<"), sym("cur-acc"), sym("cur")],
            vec![
                sym("and"),
                vec![sym("fx="), sym("cur-acc"), sym("cur")],
                vec![sym("fx<"), sym("cur-nid"), vec![sym("at"), sym("costs"), sym("best-slot")]]
            ]
        ]
    } else {
        vec![
            sym("or"),
            vec![sym("null"), sym("cur")],
            vec![sym("fx<"), sym("cur-acc"), vec![sym("car"), sym("cur")]],
            vec![
                sym("and"),
                vec![sym("fx="), sym("cur-acc"), vec![sym("car"), sym("cur")]],
                vec![sym("fx<"), sym("cur-nid"), vec![sym("cdr"), sym("cur")]]
            ]
        ]
    }, if al_truthy(&(packed)) {
        vec![sym("let"), vec![vec![vec![sym("c1"), sym("!i64-vec")], vec![sym("put"), sym("costs"), sym("slot"), sym("cur-acc")]]], vec![name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0, None, -1, sym("cls"), vec![sym("put"), sym("c1"), sym("best-slot"), sym("cur-nid")], sym("uf"), sym("rawtbl"), sym("red"), true, sym("lim")]]
    } else {
        vec![name, sym("all-ckeys"), sym("ckeys"), sym("nids"), sym("cid"), 0, None, -1, sym("cls"), vec![sym("put"), sym("costs"), sym("cid"), vec![sym("cons"), sym("cur-acc"), sym("cur-nid")]], sym("uf"), sym("rawtbl"), sym("red"), true, sym("lim")]
    }, skip]]], vec![vec![sym("not"), vec![sym("null"), sym("nids")]], vec![sym("let*"), vec![vec![sym("nid"), vec![sym("car"), sym("nids")]], vec![sym("enode"), vec![sym("xao-nd-enode"), vec![sym("get"), sym("rawtbl"), sym("nid")]]], vec![sym("pen"), vec![sym("if"), vec![sym("has"), sym("red"), sym("nid")], 1, 0]]], vec![sym("if"), vec![sym("eq"), vec![sym("car"), sym("enode")], vec![sym("quote"), sym("leaf")]], vec![name, sym("all-ckeys"), sym("ckeys"), vec![sym("cdr"), sym("nids")], sym("cid"), sym("nid"), None, vec![sym("fx+"), 10, sym("pen")], sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")], vec![sym("let"), vec![vec![sym("base"), vec![sym("fx+"), vec![sym("xao-op-cost"), vec![sym("cadr"), sym("enode")]], sym("pen")]]], vec![name, sym("all-ckeys"), sym("ckeys"), vec![sym("cdr"), sym("nids")], sym("cid"), sym("nid"), vec![sym("car"), vec![sym("cddr"), sym("enode")]], sym("base"), sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]]]], vec![vec![sym("not"), vec![sym("null"), sym("ckeys")]], vec![sym("let"), vec![vec![sym("ncid"), vec![sym("car"), sym("ckeys")]]], vec![name, sym("all-ckeys"), vec![sym("cdr"), sym("ckeys")], vec![sym("get"), sym("cls"), sym("ncid")], sym("ncid"), 0, None, -1, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), sym("chg"), sym("lim")]]], vec![vec![sym("or"), vec![sym("null"), sym("chg")], vec![sym("fx<="), sym("lim"), 1]], sym("costs")], vec![true, vec![name, sym("all-ckeys"), sym("all-ckeys"), None, 0, 0, None, -1, sym("cls"), sym("costs"), sym("uf"), sym("rawtbl"), sym("red"), None, vec![sym("fx-"), sym("lim"), 1]]]]]
}

/// Use two packed slots per node ID for ordinary graphs; keep a sparse fallback for large inputs.
pub fn xao_compute_costs(eg: Vec<Val>) -> Val {
    let cls = xao_eg_classes(eg);
    let ckeys = map_keys(cls);
    let lim = al_wrap((cls.len() + 2));
    let n = xao_eg_next(eg);
    let uf = xao_eg_uf(eg);
    let raw = xao_eg_raw(eg);
    let red = xao_eg_reduced(eg);
    if (n > 65536) {
        xao_cost_relax_sparse(
            ckeys,
            ckeys,
            None,
            0,
            0,
            None,
            -1,
            cls,
            HashMap::new(),
            uf,
            raw,
            red,
            None,
            lim
        )
    } else {
        let costs: Vec<i64> = vec![-1; (al_wrap((n * 2))) as usize]; // !unique
        xao_cost_relax_all(ckeys, ckeys, None, 0, 0, None, -1, cls, costs, uf, raw, red, None, lim)
    }
}

/// Read the chosen node from either representation, or -1 when no candidate resolved.
pub fn xao_cost_best_nid(costs: Val, cid: i64) -> i64 {
    if i64_vecp(costs) {
        let slot = al_wrap((al_wrap((cid * 2)) + 1));
        if (slot < costs.len()) {
            al_at(costs, slot)
        } else {
            -1
        }
    } else {
        let entry = costs.get(cid);
        if entry.is_none() {
            -1
        } else {
            tail(entry)
        }
    }
}

/// Cycle-safe recursive extraction (interns best concrete node into eg for explanation)
/// Recursively extract optimal concrete child node IDs for an extracted operator application.
pub fn xao_extract_args_loop(args: XaoIntList, costs: Val, eg: Vec<Val>, vis: XaoIntSet, impure_fns: Val, shadow: XaoShadowSet, acc: XaoIntList) -> (XaoIntList, Vec<Val>) {
    if args.is_none() {
        (reverse(acc), eg)
    } else {
        let (bcid, eg1) = xao_extract_best(head(args), costs, eg, vis, impure_fns, shadow);
        xao_extract_args_loop(tail(args), costs, eg1, vis, impure_fns, shadow, cons(bcid, acc))
    }
}

/// Extract a cycle-safe minimum-cost concrete node from an e-class and intern it for proof explanation.
pub fn xao_extract_best(cid: i64, costs: Val, eg: Vec<Val>, vis: XaoIntSet, impure_fns: Val, shadow: XaoShadowSet) -> (i64, Vec<Val>) {
    let rcid = xao_find(cid, xao_eg_uf(eg));
    let bnid = xao_cost_best_nid(costs, rcid);
    if ((bnid < 0) || vis.contains_key(rcid)) {
        (xao_pick_min_nid(rcid, eg), eg)
    } else {
        let nd = xao_eg_raw(eg).get(bnid);
        if nd.is_none() {
            (xao_pick_min_nid(rcid, eg), eg)
        } else {
            let enode = xao_nd_enode(nd);
            if al_eq(head(enode), sym("leaf")) {
                (bnid, eg)
            } else {
                let vis2 = map_put(vis, rcid, true);
                let (bcids, eg1) = xao_extract_args_loop(nth(2, enode), costs, eg, vis2, impure_fns, shadow, None);
                xao_intern_raw(vec![sym("app"), nth(1, enode), bcids], eg1, impure_fns, shadow)
            }
        }
    }
}

/// Spanning-forest proof explanation (HAMT adjacency + BFS + general N-ary congruence lifting)
/// Invert a rule direction ('fwd <-> 'bwd) when traversing a proof edge in reverse.
pub fn xao_flip_dir(dir: Symbol) -> Symbol {
    if al_eq(dir, sym("fwd")) {
        sym("bwd")
    } else {
        sym("fwd")
    }
}

/// Add a directed edge entry to the proof-graph adjacency map.
pub fn xao_add_adj(u: i64, v: i64, fwd_p: bool, edge: Vec<Val>, adj: XaoAdjMap) -> XaoAdjMap {
    let old = al_map_get_or(adj, u, None);
    map_put(adj, u, cons(vec![v, fwd_p, edge], old))
}

/// Linear-map variant adding a directed edge entry while constructing the proof-graph adjacency table.
pub fn xao_add_adj_lin(u: i64, v: i64, fwd_p: bool, edge: Vec<Val>, adj: XaoUniqAdjMap) -> XaoUniqAdjMap {
    let old = al_map_get_or(adj, u, None);
    map_put(adj, u, cons(vec![v, fwd_p, edge], old))
}

/// Build an undirected adjacency HAMT from all recorded rule, const-fold, and congruence proof edges.
pub fn xao_build_adj_loop(pf: Vec<Vec<Val>>, adj: XaoUniqAdjMap) -> XaoUniqAdjMap {
    if pf.is_none() {
        adj
    } else {
        let edge = head(pf);
        let u = al_at(edge, 0);
        let v = al_at(edge, 1);
        let adj1: XaoUniqAdjMap = xao_add_adj_lin(u, v, true, edge, adj);
        let adj2: XaoUniqAdjMap = xao_add_adj_lin(v, u, None, edge, adj1);
        xao_build_adj_loop(tail(pf), adj2)
    }
}

/// Reconstruct the shortest proof-edge path from BFS parent pointers.
pub fn xao_trace_bfs(node: i64, par: XaoBfsParMap, acc: Vec<(bool, Vec<Val>)>) -> Vec<(bool, Vec<Val>)> {
    let hit = par.get(node);
    if hit.is_none() {
        acc
    } else {
        xao_trace_bfs(head(hit), par, cons(tail(hit), acc))
    }
}

/// Two-stack BFS loop over the e-graph proof adjacency graph to find a shortest rewrite witness path from source to extracted e-node.
pub fn xao_bfs_step(nbrs: Vec<Vec<Val>>, cur: i64, qfront: XaoIntList, qback: XaoIntList, dst: i64, adj: XaoAdjMap, vis: XaoUniqIntSet, par: XaoUniqBfsParMap) -> Vec<(bool, Vec<Val>)> {
    if (!nbrs.is_none()) {
        let rec = head(nbrs);
        let nb = al_at(rec, 0);
        if vis.contains_key(nb) {
            xao_bfs_step(tail(nbrs), cur, qfront, qback, dst, adj, vis, par)
        } else {
            let nvis: XaoUniqIntSet = map_put(vis, nb, true);
            let steprec = cons(cur, cons(al_at(rec, 1), al_at(rec, 2)));
            let npar: XaoUniqBfsParMap = map_put(par, nb, steprec);
            if (nb == dst) {
                xao_trace_bfs(dst, npar, None)
            } else {
                xao_bfs_step(tail(nbrs), cur, qfront, cons(nb, qback), dst, adj, nvis, npar)
            }
        }
    } else if (!qfront.is_none()) {
        let ncur = head(qfront);
        xao_bfs_step(al_map_get_or(adj, ncur, None), ncur, tail(qfront), qback, dst, adj, vis, par)
    } else if (!qback.is_none()) {
        let nf = reverse(qback);
        xao_bfs_step(al_map_get_or(adj, head(nf), None), head(nf), tail(nf), None, dst, adj, vis, par)
    } else {
        None
    }
}

/// Find a shortest sequence of proof edges connecting two node IDs in the proof forest.
pub fn xao_bfs_path(src: i64, dst: i64, adj: XaoAdjMap) -> Vec<(bool, Vec<Val>)> {
    if (src == dst) {
        None
    } else {
        let v0: XaoUniqIntSet = map_put(HashMap::new(), src, true);
        xao_bfs_step(al_map_get_or(adj, src, None), src, None, None, dst, adj, v0, HashMap::new())
    }
}

/// Resolve a list of e-node IDs to their concrete S-expressions for congruence step lifting.
pub fn xao_exprs_of_nids(nids: Val, rawtbl: Val, acc: Val) -> Val {
    if nids.is_none() {
        reverse(acc)
    } else {
        xao_exprs_of_nids(tail(nids), rawtbl, cons(xao_nd_expr(rawtbl.get(head(nids))), acc))
    }
}

/// Lift sub-expression rewrite steps into an enclosing N-ary operator application context.
pub fn xao_lift_arg_steps(op: Val, rev_prefix: Val, suffix: Val, steps: Val, acc: Val) -> Val {
    if steps.is_none() {
        reverse(acc)
    } else {
        let st = head(steps);
        let sfrom = nth(0, st);
        let sto = nth(1, st);
        let srule = nth(2, st);
        let sdir = nth(3, st);
        let nfrom = cons(op, xao_rev_append(rev_prefix, cons(sfrom, suffix)));
        let nto = cons(op, xao_rev_append(rev_prefix, cons(sto, suffix)));
        xao_lift_arg_steps(op, rev_prefix, suffix, tail(steps), cons(vec![nfrom, nto, srule, sdir], acc))
    }
}

/// Lift only changed arguments, carrying a reversed output list so each lifted step is appended once.
pub fn xao_expand_cong_args(op: Val, a_rem: Val, b_rem: Val, rev_prefix: Val, adj: Val, rawtbl: Val, depth: Val, rev_steps: Val) -> Val {
    if (a_rem.is_none() || b_rem.is_none()) {
        reverse(rev_steps)
    } else {
        let ai = head(a_rem);
        let bi = head(b_rem);
        let tail_a = tail(a_rem);
        let tail_b = tail(b_rem);
        let sub = xao_explain_nodes(ai, bi, adj, rawtbl, al_wrap((depth - 1)));
        let next = if sub.is_none() {
            rev_steps
        } else {
            xao_rev_append(
                xao_lift_arg_steps(op, rev_prefix, xao_exprs_of_nids(tail_a, rawtbl, None), sub, None),
                rev_steps
            )
        };
        let bexpr = xao_nd_expr(rawtbl.get(bi));
        xao_expand_cong_args(op, tail_a, tail_b, cons(bexpr, rev_prefix), adj, rawtbl, depth, next)
    }
}

/// Expand one proof-forest edge into concrete rewrite steps (direct rule/fold or congruence expansion).
pub fn xao_expand_one_edge(fwd_p: Val, edge: Val, adj: Val, rawtbl: Val, depth: Val) -> Val {
    let kind = al_at(edge, 2);
    let u = al_at(edge, 0);
    let v = al_at(edge, 1);
    if (al_eq(kind, sym("rule")) || al_eq(kind, sym("const-fold"))) {
        let src = (if al_truthy(&(fwd_p)) { u } else { v });
        let dst = (if al_truthy(&(fwd_p)) { v } else { u });
        let rname = al_at(edge, 3);
        let dir = (if al_truthy(&(fwd_p)) { al_at(edge, 4) } else { xao_flip_dir(al_at(edge, 4)) });
        let tu = xao_nd_expr(rawtbl.get(src));
        let tv = xao_nd_expr(rawtbl.get(dst));
        if (tu == tv) {
            None
        } else {
            vec![vec![tu, tv, rname, dir]]
        }
    } else {
        let n1 = (if al_truthy(&(fwd_p)) { u } else { v });
        let n2 = (if al_truthy(&(fwd_p)) { v } else { u });
        let e1 = xao_nd_enode(rawtbl.get(n1));
        let e2 = xao_nd_enode(rawtbl.get(n2));
        if (al_eq(head(e1), sym("app")) && al_eq(head(e2), sym("app"))) {
            xao_expand_cong_args(nth(1, e1), nth(2, e1), nth(2, e2), None, adj, rawtbl, depth, None)
        } else {
            None
        }
    }
}

/// Flatten proof edges in order without re-copying the accumulated prefix on each edge.
pub fn xao_expand_path(path: Val, adj: Val, rawtbl: Val, depth: Val, rev_steps: Val) -> Val {
    if path.is_none() {
        reverse(rev_steps)
    } else {
        let rec = head(path);
        let sub = xao_expand_one_edge(head(rec), tail(rec), adj, rawtbl, depth);
        xao_expand_path(tail(path), adj, rawtbl, depth, xao_rev_append(sub, rev_steps))
    }
}

/// Generate an equational rewrite step sequence between two e-node IDs up to a recursion depth cap.
pub fn xao_explain_nodes(u: Val, v: Val, adj: Val, rawtbl: Val, depth: Val) -> Val {
    if ((u == v) || (depth <= 0)) {
        None
    } else {
        let tu = xao_nd_expr(rawtbl.get(u));
        let tv = xao_nd_expr(rawtbl.get(v));
        if (tu == tv) {
            None
        } else {
            let path = xao_bfs_path(u, v, adj);
            xao_expand_path(path, adj, rawtbl, depth, None)
        }
    }
}

/// Record each step's destination expression mapped to its latest `(index . tail)` for O(K) cycle pruning.
// local
fn xao_index_step_tails(steps: Val, idx: i64, acc: Val) -> Val {
    if steps.is_none() {
        acc
    } else {
        let st = head(steps);
        xao_index_step_tails(tail(steps), al_wrap((idx + 1)), map_put(acc, nth(1, st), cons(idx, tail(steps))))
    }
}

/// Single-pass O(K) loop excision jumping directly past the last step that returns to `src`.
// local
fn xao_prune_steps_indexed(steps: Val, idx: i64, last_tail: Val, acc: Val) -> Val {
    if steps.is_none() {
        reverse(acc)
    } else {
        let st = head(steps);
        let hit = al_map_get_or(last_tail, nth(0, st), None);
        if ((!hit.is_none()) && (head(hit) >= idx)) {
            xao_prune_steps_indexed(tail(hit), al_wrap((head(hit) + 1)), last_tail, acc)
        } else {
            xao_prune_steps_indexed(tail(steps), al_wrap((idx + 1)), last_tail, cons(st, acc))
        }
    }
}

/// Excise redundant rewrite loops from a generated proof step chain in O(K) time.
pub fn xao_prune_steps(steps: Val, acc: Val) -> Val {
    if steps.is_none() {
        reverse(acc)
    } else {
        xao_prune_steps_indexed(steps, 0, xao_index_step_tails(steps, 0, HashMap::new()), acc)
    }
}

/// Extract a pruned, shortest-path equational proof certificate between original and extracted e-nodes.
pub fn xao_explain(src: Val, dst: Val, eg: Val) -> Val {
    let adj = xao_build_adj_loop(xao_eg_pedges(eg), HashMap::new());
    let rawsteps = xao_explain_nodes(src, dst, adj, xao_eg_raw(eg), 64);
    xao_prune_steps(rawsteps, None)
}

pub fn al_toplevel() {
    xao_define_cost_relax(xao_cost_relax_all, _bangi64_vec, true);
    xao_define_cost_relax(xao_cost_relax_sparse, xao_uniq_sparse_costs, None);
}

