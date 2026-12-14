// [Alien pure view (rust) | 160 fns, 0 structs | 0 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Block record of the replay state: `(name params insts term attrs)` with insts a list.
pub fn xa_be_leaf_rb_mk(name: Val, params: Val, insts: Val, term: Val, attrs: Val) -> Val {
    vec![name, params, insts, term, attrs]
}

pub fn xa_be_leaf_rb_name(b: Val) -> Val {
    nth(0, b)
}

pub fn xa_be_leaf_rb_params(b: Val) -> Val {
    nth(1, b)
}

pub fn xa_be_leaf_rb_insts(b: Val) -> Val {
    nth(2, b)
}

pub fn xa_be_leaf_rb_term(b: Val) -> Val {
    nth(3, b)
}

pub fn xa_be_leaf_rb_attrs(b: Val) -> Val {
    nth(3, tail(b))
}

/// Convert an instruction vector or list to a list.
pub fn xa_be_leaf_rw_insts_list(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_be_leaf_rw_insts_list(insts, al_wrap((i + 1)), n, cons(xa_air_v_inst_at(insts, i), acc))
    }
}

/// Collect the blocks of AIR function blocks into `(order . blkmap)`.
pub fn xa_be_leaf_rw_blks_of(blks: Val, b: Val, nb: Val, order: Val, m: Val) -> Val {
    if (b >= nb) {
        cons(reverse(order), m)
    } else {
        let blk = xa_air_v_blk_at(blks, b);
        let nm = xa_air_blk_name(blk);
        let is = xa_air_blk_insts(blk);
        xa_be_leaf_rw_blks_of(blks, al_wrap((b + 1)), nb, cons(nm, order), map_put(m, nm, xa_be_leaf_rb_mk(nm, xa_air_blk_params(blk), xa_be_leaf_rw_insts_list(is, 0, xa_air_v_ninsts(is), None), xa_air_blk_term(blk), xa_air_blk_attrs(blk))))
    }
}

/// Initial replay state `ref := fn-pre` for C parameters cps (FFI descriptors), C return type cret, and optional
/// immutable module BigInt map `bigs` (`sym -> exact-int` outside 61-bit fixnum range). Maintains exact incremental
/// indexes (`defm`, `uc`, `useb`, `pc`, `preds`) across all block mutations so def/use/pred lookups stay O(1).
pub fn xa_be_leaf_rw_of_fn_ex(fn_: Val, cps: Val, cret: Val, bigs: Val) -> Val {
    let blks = xa_air_fn_blocks(fn_);
    let ob = xa_be_leaf_rw_blks_of(blks, 0, xa_air_v_nblks(blks), None, HashMap::new());
    let r0 = xa_be_leaf_iv_puts(
        HashMap::new(),
        vec![
            "name",
            xa_air_fn_name(fn_),
            "params",
            xa_air_fn_params(fn_),
            "rets",
            xa_air_fn_rets(fn_),
            "eff",
            xa_air_fn_effects(fn_),
            "caps",
            xa_air_fn_caps(fn_),
            "attrs",
            xa_air_fn_attrs(fn_),
            "order",
            head(ob),
            "blk",
            tail(ob),
            "tags",
            xa_be_leaf_rw_init_tags(xa_air_fn_params(fn_), cps, HashMap::new()),
            "rp",
            HashMap::new(),
            "nz",
            HashMap::new(),
            "bigs",
            (if mapp(bigs) { bigs } else { HashMap::new() }),
            "defm",
            HashMap::new(),
            "uc",
            HashMap::new(),
            "useb",
            HashMap::new(),
            "pc",
            HashMap::new(),
            "preds",
            HashMap::new(),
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
            true,
            "cps",
            cps,
            "cret",
            cret,
            "round",
            0,
            "fresh",
            0
        ]
    );
    xa_be_leaf_rw_idx_init(r0, head(ob))
}

/// Populate incremental def/use/pred indexes across initial block list ns in O(N).
pub fn xa_be_leaf_rw_idx_init(ref_: Val, ns: Val) -> Val {
    if ns.is_none() {
        ref_
    } else {
        xa_be_leaf_rw_idx_init(xa_be_leaf_rw_idx_blk_delta(ref_, xa_be_leaf_rw_blk(ref_, head(ns)), 1), tail(ns))
    }
}

/// Incremental index helpers: update `uc`/`useb` for one var use, operand lists, instructions, `defm`, and `pc`/`preds`.
pub fn xa_be_leaf_rw_idx_uop(st: Val, bn: Val, nm: Val, d: Val) -> Val {
    let uc = head(st);
    let ub = tail(st);
    let c = al_wrap(((if uc.contains_key(nm) { uc.get(nm) } else { 0 }) + d));
    let uc1 = (if (c > 0) { map_put(uc, nm, c) } else { map_del(uc, nm) });
    let bm = (if ub.contains_key(nm) { ub.get(nm) } else { HashMap::new() });
    let bc = al_wrap(((if bm.contains_key(bn) { bm.get(bn) } else { 0 }) + d));
    let bm1 = (if (bc > 0) { map_put(bm, bn, bc) } else { map_del(bm, bn) });
    let ub1 = (if (bm1.len() > 0) { map_put(ub, nm, bm1) } else { map_del(ub, nm) });
    cons(uc1, ub1)
}

pub fn xa_be_leaf_rw_idx_ops(st: Val, bn: Val, os: Val, d: Val) -> Val {
    if os.is_none() {
        st
    } else if (!pairp(head(os))) {
        xa_be_leaf_rw_idx_ops(st, bn, tail(os), d)
    } else if (al_eq(head(head(os)), sym("var")) && stringp(nth(1, head(os)))) {
        xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_uop(st, bn, nth(1, head(os)), d), bn, tail(os), d)
    } else if al_eq(head(head(os)), sym("blk-ref")) {
        xa_be_leaf_rw_idx_ops(st, bn, xa_append_fast(nth(2, head(os)), tail(os)), d)
    } else if al_eq(head(head(os)), sym("sw-arm")) {
        xa_be_leaf_rw_idx_ops(st, bn, xa_append_fast(tail(tail(head(os))), tail(os)), d)
    } else {
        xa_be_leaf_rw_idx_ops(st, bn, tail(os), d)
    }
}

pub fn xa_be_leaf_rw_idx_insts_u(st: Val, bn: Val, is: Val, d: Val) -> Val {
    if is.is_none() {
        st
    } else {
        xa_be_leaf_rw_idx_insts_u(xa_be_leaf_rw_idx_ops(st, bn, xa_air_inst_args(head(is)), d), bn, tail(is), d)
    }
}

pub fn xa_be_leaf_rw_idx_defs_ps(dm: Val, bn: Val, ps: Val, add_p: Val) -> Val {
    if ps.is_none() {
        dm
    } else {
        let nm = head(head(ps));
        xa_be_leaf_rw_idx_defs_ps((if al_truthy(&(add_p)) { map_put(dm, nm, cons(bn, sym("param"))) } else { map_del(dm, nm) }), bn, tail(ps), add_p)
    }
}

pub fn xa_be_leaf_rw_idx_defs_ds(dm: Val, bn: Val, ins: Val, ds: Val, add_p: Val) -> Val {
    if ds.is_none() {
        dm
    } else {
        let nm = xa_air_v_dst_name(head(ds));
        xa_be_leaf_rw_idx_defs_ds((if al_truthy(&(add_p)) { map_put(dm, nm, cons(bn, ins)) } else { map_del(dm, nm) }), bn, ins, tail(ds), add_p)
    }
}

pub fn xa_be_leaf_rw_idx_defs_is(dm: Val, bn: Val, is: Val, add_p: Val) -> Val {
    if is.is_none() {
        dm
    } else {
        xa_be_leaf_rw_idx_defs_is(xa_be_leaf_rw_idx_defs_ds(dm, bn, head(is), xa_air_inst_dsts(head(is)), add_p), bn, tail(is), add_p)
    }
}

pub fn xa_be_leaf_rw_idx_edges(st: Val, bn: Val, rs: Val, d: Val) -> Val {
    if rs.is_none() {
        st
    } else {
        let pc = head(st);
        let pr = tail(st);
        let tgt = nth(1, head(rs));
        let c = al_wrap(((if pc.contains_key(tgt) { pc.get(tgt) } else { 0 }) + d));
        let pc1 = (if (c > 0) { map_put(pc, tgt, c) } else { map_del(pc, tgt) });
        let pm = (if pr.contains_key(tgt) { pr.get(tgt) } else { HashMap::new() });
        let ec = al_wrap(((if pm.contains_key(bn) { pm.get(bn) } else { 0 }) + d));
        let pm1 = (if (ec > 0) { map_put(pm, bn, ec) } else { map_del(pm, bn) });
        let pr1 = (if (pm1.len() > 0) { map_put(pr, tgt, pm1) } else { map_del(pr, tgt) });
        xa_be_leaf_rw_idx_edges(cons(pc1, pr1), bn, tail(rs), d)
    }
}

pub fn xa_be_leaf_rw_idx_blk_delta(ref_: Val, b: Val, d: Val) -> Val {
    let bn = xa_be_leaf_rb_name(b);
    let add_p = (d > 0);
    let dm1 = xa_be_leaf_rw_idx_defs_is(xa_be_leaf_rw_idx_defs_ps(ref_.get("defm"), bn, xa_be_leaf_rb_params(b), add_p), bn, xa_be_leaf_rb_insts(b), add_p);
    let u0 = cons(ref_.get("uc"), ref_.get("useb"));
    let u1 = xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_insts_u(u0, bn, xa_be_leaf_rb_insts(b), d), bn, xa_air_term_args(xa_be_leaf_rb_term(b)), d);
    let e1 = xa_be_leaf_rw_idx_edges(cons(ref_.get("pc"), ref_.get("preds")), bn, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), d);
    xa_be_leaf_iv_puts(
        ref_,
        vec!["defm", dm1, "uc", head(u1), "useb", tail(u1), "pc", head(e1), "preds", tail(e1)]
    )
}

/// Legacy 3-arg wrapper without module BigInt map.
pub fn xa_be_leaf_rw_of_fn(fn_: Val, cps: Val, cret: Val) -> Val {
    xa_be_leaf_rw_of_fn_ex(fn_, cps, cret, None)
}

/// Initial representation tag of every parameter from its C type (Section 3.4); `raw-u64-mod`, `raw-bool`, and
/// `raw-f64` are only reached through an R11 transaction, so `u64`/`i64`/`int` start tagged and bool/f64 untagged.
pub fn xa_be_leaf_rw_init_tags(fps: Val, cps: Val, m: Val) -> Val {
    if (fps.is_none() || cps.is_none()) {
        m
    } else {
        let fty = xa_be_x64_param_fty(head(cps));
        xa_be_leaf_rw_init_tags(tail(fps), tail(cps), map_put(m, xa_air_v_param_name(head(fps)), (if ((fty == "i64") || (fty == "int")) { "tagged-61-signed" } else { (if (fty == "u64") { "tagged-60-unsigned" } else { (if (fty == "c-ptr") { "tagged-56-ptr" } else { (if (fty == "i32") { "raw-i32" } else { (if (fty == "u32") { "raw-u32" } else { (if (fty == "bool") { "val-bool-pending" } else { (if (fty == "f64") { "f64-pending" } else { "unsupported" }) }) }) }) }) }) })))
    }
}

/// Rebuild an AIR-L function from replay state ref (blocks numbered by position).
pub fn xa_be_leaf_rw_to_fn(ref_: Val) -> Val {
    let bl = xa_be_leaf_rw_mk_blks(ref_, ref_.get("order"), 0, None);
    let bv = xa_air_list_to_vec(bl);
    let f0 = xa_air_mk_fn(
        ref_.get("name"),
        ref_.get("params"),
        ref_.get("rets"),
        ref_.get("eff"),
        ref_.get("caps"),
        bv,
        None,
        None,
        None,
        ref_.get("attrs")
    );
    xa_air_opt_rebuild_fn(f0, bv)
}

pub fn xa_be_leaf_rw_mk_blks(ref_: Val, names: Val, i: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(names));
        xa_be_leaf_rw_mk_blks(ref_, tail(names), al_wrap((i + 1)), cons(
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
    }
}

/// Block record of name nm, or nil.
pub fn xa_be_leaf_rw_blk(ref_: Val, nm: Val) -> Val {
    let m = ref_.get("blk");
    if m.contains_key(nm) {
        m.get(nm)
    } else {
        None
    }
}

/// Replace (or add) block record b, incrementally updating `defm`/`uc`/`useb`/`pc`/`preds` on changed parts only.
pub fn xa_be_leaf_rw_put_blk(ref_: Val, b: Val) -> Val {
    let bn = xa_be_leaf_rb_name(b);
    let old = xa_be_leaf_rw_blk(ref_, bn);
    if old.is_none() {
        map_put(xa_be_leaf_rw_idx_blk_delta(ref_, b, 1), "blk", map_put(ref_.get("blk"), bn, b))
    } else {
        let p_chg = (!(al_eq(xa_be_leaf_rb_params(old), xa_be_leaf_rb_params(b))));
        let i_chg = (!(al_eq(xa_be_leaf_rb_insts(old), xa_be_leaf_rb_insts(b))));
        let t_chg = (!(al_eq(xa_be_leaf_rb_term(old), xa_be_leaf_rb_term(b))));
        let dm0 = ref_.get("defm");
        let dm1 = if al_truthy(&(p_chg)) {
            xa_be_leaf_rw_idx_defs_ps(dm0, bn, xa_be_leaf_rb_params(old), None)
        } else {
            dm0
        };
        let dm2 = if al_truthy(&(i_chg)) {
            xa_be_leaf_rw_idx_defs_is(dm1, bn, xa_be_leaf_rb_insts(old), None)
        } else {
            dm1
        };
        let dm3 = if al_truthy(&(p_chg)) {
            xa_be_leaf_rw_idx_defs_ps(dm2, bn, xa_be_leaf_rb_params(b), true)
        } else {
            dm2
        };
        let dm4 = if al_truthy(&(i_chg)) {
            xa_be_leaf_rw_idx_defs_is(dm3, bn, xa_be_leaf_rb_insts(b), true)
        } else {
            dm3
        };
        let u0 = cons(ref_.get("uc"), ref_.get("useb"));
        let u1 = if al_truthy(&(i_chg)) {
            xa_be_leaf_rw_idx_insts_u(xa_be_leaf_rw_idx_insts_u(u0, bn, xa_be_leaf_rb_insts(old), -1), bn, xa_be_leaf_rb_insts(b), 1)
        } else {
            u0
        };
        let u2 = if al_truthy(&(t_chg)) {
            xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_ops(u1, bn, xa_air_term_args(xa_be_leaf_rb_term(old)), -1), bn, xa_air_term_args(xa_be_leaf_rb_term(b)), 1)
        } else {
            u1
        };
        let e0 = cons(ref_.get("pc"), ref_.get("preds"));
        let e1 = if al_truthy(&(t_chg)) {
            xa_be_leaf_rw_idx_edges(xa_be_leaf_rw_idx_edges(e0, bn, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(old)), -1), bn, xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), 1)
        } else {
            e0
        };
        xa_be_leaf_iv_puts(
            ref_,
            vec![
                "blk",
                map_put(ref_.get("blk"), bn, b),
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
    }
}

/// Remove block record named bn and subtract its defs/uses/edges from incremental indexes.
pub fn xa_be_leaf_rw_del_blk(ref_: Val, bn: Val) -> Val {
    let old = xa_be_leaf_rw_blk(ref_, bn);
    if old.is_none() {
        ref_
    } else {
        map_put(xa_be_leaf_rw_idx_blk_delta(ref_, old, -1), "blk", map_del(ref_.get("blk"), bn))
    }
}

/// Mark ref dirty (its cached analysis and `touched` map must be recomputed before the next interval/PRE proof).
pub fn xa_be_leaf_rw_dirty(ref_: Val) -> Val {
    xa_be_leaf_iv_puts(
        ref_,
        vec!["dirty", true, "an", None, "r6-an", None, "r6-tch", None, "tch", None, "tch-stale", None]
    )
}

/// Append a deletion/rewrite record to the accounting log.
pub fn xa_be_leaf_rw_log(ref_: Val, e: Val) -> Val {
    map_put(ref_, "log", cons(e, ref_.get("log")))
}

/// The analysis of the current ref (recomputed when dirty), or 'fail. Seeds come from the current tags.
pub fn xa_be_leaf_rw_an(ref_: Val) -> Val {
    if ((!al_truthy(&(ref_.get("dirty")))) && (!ref_.get("an").is_none())) {
        cons(ref_, ref_.get("an"))
    } else {
        let an = xa_be_leaf_iv_analyze(
            xa_be_leaf_rw_to_fn(ref_),
            xa_be_leaf_rw_seeds(ref_, ref_.get("params"), HashMap::new())
        );
        cons(map_put(map_put(ref_, "an", an), "dirty", None), an)
    }
}

/// Analysis seeds of the function parameters from their current representation tags.
pub fn xa_be_leaf_rw_seeds(ref_: Val, ps: Val, m: Val) -> Val {
    if ps.is_none() {
        m
    } else {
        let pn = xa_air_v_param_name(head(ps));
        let tg = ref_.get("tags").get(pn);
        xa_be_leaf_rw_seeds(ref_, tail(ps), map_put(m, pn, xa_be_leaf_iv_seed(tg)))
    }
}

/// True when operand o is `(var nm)`.
pub fn xa_be_leaf_rw_var_p(o: Val, nm: Val) -> Val {
    (pairp(o) && (al_eq(head(o), sym("var")) && (nth(1, o) == nm)))
}

/// SSA name of `(var x)` operand o, else nil.
pub fn xa_be_leaf_rw_vname(o: Val) -> Val {
    if (pairp(o) && al_eq(head(o), sym("var")) && stringp(nth(1, o))) {
        nth(1, o)
    } else {
        None
    }
}

/// Count reads of nm inside operand list os (block-ref and switch-arm arguments included).
pub fn xa_be_leaf_rw_count_ops(os: Val, nm: Val, n: Val) -> Val {
    if os.is_none() {
        n
    } else if (!pairp(head(os))) {
        xa_be_leaf_rw_count_ops(tail(os), nm, n)
    } else if al_truthy(&(xa_be_leaf_rw_var_p(head(os), nm))) {
        xa_be_leaf_rw_count_ops(tail(os), nm, al_wrap((n + 1)))
    } else if al_eq(head(head(os)), sym("blk-ref")) {
        xa_be_leaf_rw_count_ops(xa_append_fast(nth(2, head(os)), tail(os)), nm, n)
    } else if al_eq(head(head(os)), sym("sw-arm")) {
        xa_be_leaf_rw_count_ops(xa_append_fast(tail(tail(head(os))), tail(os)), nm, n)
    } else {
        xa_be_leaf_rw_count_ops(tail(os), nm, n)
    }
}

/// Number of reads of SSA name nm anywhere in ref (O(1) via incremental `uc` index).
pub fn xa_be_leaf_rw_nuses(ref_: Val, nm: Val) -> Val {
    let uc = ref_.get("uc");
    if uc.contains_key(nm) {
        uc.get(nm)
    } else {
        0
    }
}

/// Use sites of nm: list of `(blkname kind inst)` with kind 'inst or 'term, scanning only blocks in `useb[nm]`.
pub fn xa_be_leaf_rw_sites(ref_: Val, nm: Val) -> Val {
    let ub = ref_.get("useb");
    let bm = (if ub.contains_key(nm) { ub.get(nm) } else { None });
    if bm.is_none() {
        None
    } else {
        xa_be_leaf_rw_sites_blks(ref_, map_keys(bm), nm, None)
    }
}

pub fn xa_be_leaf_rw_sites_blks(ref_: Val, names: Val, nm: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(names));
        let a1 = xa_be_leaf_rw_sites_insts(head(names), xa_be_leaf_rb_insts(b), nm, acc);
        let a2 = if (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(b)), nm, 0) > 0) {
            cons(vec![head(names), sym("term"), xa_be_leaf_rb_term(b)], a1)
        } else {
            a1
        };
        xa_be_leaf_rw_sites_blks(ref_, tail(names), nm, a2)
    }
}

pub fn xa_be_leaf_rw_sites_insts(bn: Val, is: Val, nm: Val, acc: Val) -> Val {
    if is.is_none() {
        acc
    } else if (xa_be_leaf_rw_count_ops(xa_air_inst_args(head(is)), nm, 0) > 0) {
        xa_be_leaf_rw_sites_insts(bn, tail(is), nm, cons(vec![bn, sym("inst"), head(is)], acc))
    } else {
        xa_be_leaf_rw_sites_insts(bn, tail(is), nm, acc)
    }
}

/// Defining `(blkname . inst)` of SSA name nm, `(blkname . 'param)` for a block parameter, or nil (O(1) via `defm`).
pub fn xa_be_leaf_rw_def(ref_: Val, nm: Val) -> Val {
    let dm = ref_.get("defm");
    if (al_truthy(&(nm)) && dm.contains_key(nm)) {
        dm.get(nm)
    } else {
        None
    }
}

/// Defining instruction of nm or nil.
pub fn xa_be_leaf_rw_dinst(ref_: Val, nm: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, nm);
    if (pairp(d) && (!(al_eq(tail(d), sym("param"))))) {
        tail(d)
    } else {
        None
    }
}

/// Opcode string of instruction ins.
pub fn xa_be_leaf_rw_op(ins: Val) -> Val {
    xa_air_inst_op(ins).to_string()
}

/// First destination name of ins, or nil.
pub fn xa_be_leaf_rw_d0(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if pairp(ds) {
        xa_air_v_dst_name(head(ds))
    } else {
        None
    }
}

/// First destination type string of ins, or "".
pub fn xa_be_leaf_rw_dty(ins: Val) -> Val {
    let ds = xa_air_inst_dsts(ins);
    if pairp(ds) {
        xa_air_v_dst_type(head(ds)).to_string()
    } else {
        ""
    }
}

/// Substitute operand o for every read of nm inside operand list os.
pub fn xa_be_leaf_rw_subst_ops(os: Val, nm: Val, o: Val) -> Val {
    xa_be_leaf_rw_subst_ops_acc(os, nm, o, None)
}

pub fn xa_be_leaf_rw_subst_ops_acc(os: Val, nm: Val, o: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if (!pairp(head(os))) {
        xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(head(os), acc))
    } else if al_truthy(&(xa_be_leaf_rw_var_p(head(os), nm))) {
        xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(o, acc))
    } else if al_eq(head(head(os)), sym("blk-ref")) {
        xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(
            vec![sym("blk-ref"), nth(1, head(os)), xa_be_leaf_rw_subst_flat(nth(2, head(os)), nm, o, None)],
            acc
        ))
    } else if al_eq(head(head(os)), sym("sw-arm")) {
        xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(
            cons(sym("sw-arm"), cons(nth(1, head(os)), xa_be_leaf_rw_subst_ops(tail(tail(head(os))), nm, o))),
            acc
        ))
    } else {
        xa_be_leaf_rw_subst_ops_acc(tail(os), nm, o, cons(head(os), acc))
    }
}

/// Substitute o for `(var nm)` in a flat operand list (block-reference arguments).
pub fn xa_be_leaf_rw_subst_flat(os: Val, nm: Val, o: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_be_leaf_rw_var_p(head(os), nm))) {
        xa_be_leaf_rw_subst_flat(tail(os), nm, o, cons(o, acc))
    } else {
        xa_be_leaf_rw_subst_flat(tail(os), nm, o, cons(head(os), acc))
    }
}

/// Instruction ins with its operands rewritten by `(xa-be-leaf-rw-subst-ops args nm o)` (the identical record when
/// it does not read nm, so instruction identity survives unrelated substitutions).
pub fn xa_be_leaf_rw_subst_inst(ins: Val, nm: Val, o: Val) -> Val {
    if (xa_be_leaf_rw_count_ops(xa_air_inst_args(ins), nm, 0) == 0) {
        ins
    } else {
        xa_be_leaf_rw_subst_inst1(ins, nm, o)
    }
}

pub fn xa_be_leaf_rw_subst_inst1(ins: Val, nm: Val, o: Val) -> Val {
    xa_air_mk_inst(
        xa_air_inst_dsts(ins),
        xa_air_inst_op(ins),
        xa_be_leaf_rw_subst_ops(xa_air_inst_args(ins), nm, o),
        xa_air_inst_facts(ins),
        xa_air_inst_src(ins),
        xa_air_inst_attrs(ins)
    )
}

/// Terminator tm with operands rewritten (identical when it does not read nm).
pub fn xa_be_leaf_rw_subst_term(tm: Val, nm: Val, o: Val) -> Val {
    if (xa_be_leaf_rw_count_ops(xa_air_term_args(tm), nm, 0) == 0) {
        tm
    } else {
        xa_be_leaf_rw_subst_term1(tm, nm, o)
    }
}

pub fn xa_be_leaf_rw_subst_term1(tm: Val, nm: Val, o: Val) -> Val {
    xa_air_mk_term(
        xa_air_term_op(tm),
        xa_be_leaf_rw_subst_ops(xa_air_term_args(tm), nm, o),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
    )
}

/// Replace every read of nm in ref by operand o, visiting only blocks in `useb[nm]`.
pub fn xa_be_leaf_rw_subst(ref_: Val, nm: Val, o: Val) -> Val {
    let ub = ref_.get("useb");
    let bm = (if ub.contains_key(nm) { ub.get(nm) } else { None });
    if bm.is_none() {
        ref_
    } else {
        xa_be_leaf_rw_subst_blks(ref_, map_keys(bm), nm, o)
    }
}

pub fn xa_be_leaf_rw_subst_blks(ref_: Val, names: Val, nm: Val, o: Val) -> Val {
    if names.is_none() {
        ref_
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(names));
        xa_be_leaf_rw_subst_blks(xa_be_leaf_rw_put_blk(ref_, xa_be_leaf_rb_mk(xa_be_leaf_rb_name(b), xa_be_leaf_rb_params(b), xa_be_leaf_rw_subst_is(xa_be_leaf_rb_insts(b), nm, o, None), xa_be_leaf_rw_subst_term(xa_be_leaf_rb_term(b), nm, o), xa_be_leaf_rb_attrs(b))), tail(names), nm, o)
    }
}

pub fn xa_be_leaf_rw_subst_is(is: Val, nm: Val, o: Val, acc: Val) -> Val {
    if is.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_rw_subst_is(tail(is), nm, o, cons(xa_be_leaf_rw_subst_inst(head(is), nm, o), acc))
    }
}

/// Delete the instruction defining nm (logged as `(rule blk dst op)`): O(1) index lookup/delta on `defm`/`uc`/`useb`,
/// plus O(I) instruction-list prefix scan and rebuild via `xa-be-leaf-rw-rm-inst` (up to O(I^2) for I dead defs in one block).
pub fn xa_be_leaf_rw_del_def(ref_: Val, nm: Val, rule: Val) -> Val {
    let d = xa_be_leaf_rw_def(ref_, nm);
    if (d.is_none() || al_eq(tail(d), sym("param"))) {
        ref_
    } else {
        let bn = head(d);
        let ins = tail(d);
        let b = xa_be_leaf_rw_blk(ref_, bn);
        let nb = xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), xa_be_leaf_rw_rm_inst(xa_be_leaf_rb_insts(b), ins, None), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b));
        let dm1 = xa_be_leaf_rw_idx_defs_ds(ref_.get("defm"), bn, ins, xa_air_inst_dsts(ins), None);
        let u1 = xa_be_leaf_rw_idx_ops(cons(ref_.get("uc"), ref_.get("useb")), bn, xa_air_inst_args(ins), -1);
        xa_be_leaf_rw_log(xa_be_leaf_iv_puts(
            ref_,
            vec!["blk", map_put(ref_.get("blk"), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
        ), vec![rule, bn, nm, xa_be_leaf_rw_op(ins)])
    }
}

pub fn xa_be_leaf_rw_rm_inst(is: Val, ins: Val, acc: Val) -> Val {
    if is.is_none() {
        reverse(acc)
    } else if al_eq(head(is), ins) {
        xa_append_fast(reverse(acc), tail(is))
    } else {
        xa_be_leaf_rw_rm_inst(tail(is), ins, cons(head(is), acc))
    }
}

/// Replace instruction old (by identity) with new in ref, applying the index delta only when old was found in block bn.
pub fn xa_be_leaf_rw_repl_inst(ref_: Val, bn: Val, old: Val, new: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let nis = if al_truthy(&(b)) {
        xa_be_leaf_rw_repl_is(xa_be_leaf_rb_insts(b), old, new, None)
    } else {
        None
    };
    if nis.is_none() {
        ref_
    } else {
        let nb = xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), nis, xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b));
        let dm1 = xa_be_leaf_rw_idx_defs_ds(xa_be_leaf_rw_idx_defs_ds(ref_.get("defm"), bn, old, xa_air_inst_dsts(old), None), bn, new, xa_air_inst_dsts(new), true);
        let u1 = xa_be_leaf_rw_idx_ops(xa_be_leaf_rw_idx_ops(cons(ref_.get("uc"), ref_.get("useb")), bn, xa_air_inst_args(old), -1), bn, xa_air_inst_args(new), 1);
        xa_be_leaf_iv_puts(
            ref_,
            vec!["blk", map_put(ref_.get("blk"), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
        )
    }
}

pub fn xa_be_leaf_rw_repl_is(is: Val, old: Val, new: Val, acc: Val) -> Val {
    if is.is_none() {
        None
    } else if al_eq(head(is), old) {
        xa_append_fast(reverse(cons(new, acc)), tail(is))
    } else {
        xa_be_leaf_rw_repl_is(tail(is), old, new, cons(head(is), acc))
    }
}

/// Replace instruction old (by identity) with a list of instructions news in block bn of ref.
pub fn xa_be_leaf_rw_repl_inst_many(ref_: Val, bn: Val, old: Val, news: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let nb = xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), xa_be_leaf_rw_repl_is_many(xa_be_leaf_rb_insts(b), old, news, None), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b));
    let dm1 = xa_be_leaf_rw_idx_defs_is(xa_be_leaf_rw_idx_defs_ds(ref_.get("defm"), bn, old, xa_air_inst_dsts(old), None), bn, news, true);
    let u1 = xa_be_leaf_rw_idx_insts_u(xa_be_leaf_rw_idx_ops(cons(ref_.get("uc"), ref_.get("useb")), bn, xa_air_inst_args(old), -1), bn, news, 1);
    xa_be_leaf_iv_puts(
        ref_,
        vec!["blk", map_put(ref_.get("blk"), bn, nb), "defm", dm1, "uc", head(u1), "useb", tail(u1)]
    )
}

pub fn xa_be_leaf_rw_repl_is_many(is: Val, old: Val, news: Val, acc: Val) -> Val {
    if is.is_none() {
        reverse(acc)
    } else if al_eq(head(is), old) {
        xa_rev_prepend(acc, xa_append_fast(news, tail(is)))
    } else {
        xa_be_leaf_rw_repl_is_many(tail(is), old, news, cons(head(is), acc))
    }
}

/// Replace the terminator of block bn.
pub fn xa_be_leaf_rw_set_term(ref_: Val, bn: Val, tm: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    xa_be_leaf_rw_put_blk(ref_, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), xa_be_leaf_rb_insts(b), tm, xa_be_leaf_rb_attrs(b)))
}

/// Every reference `(pblk slot args)` to block nm from terminators of ref, in block order: avoids an `order` scan when
/// nm has 0 or 1 distinct predecessor via `preds[nm]` (scanned predecessor terminators and returned edges still cost
/// work), and scans `order` (O(V)) when nm has >= 2 distinct predecessor blocks to preserve block order.
pub fn xa_be_leaf_rw_refs_to(ref_: Val, nm: Val) -> Val {
    let pr = ref_.get("preds");
    let pm = (if pr.contains_key(nm) { pr.get(nm) } else { None });
    if pm.is_none() {
        None
    } else if (pm.len() == 1) {
        xa_be_leaf_rw_refs_to_blks(ref_, map_keys(pm), nm, None)
    } else {
        xa_be_leaf_rw_refs_to_in(ref_, ref_.get("order"), pm, nm, None)
    }
}

pub fn xa_be_leaf_rw_refs_to_blks(ref_: Val, names: Val, nm: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_rw_refs_to_blks(ref_, tail(names), nm, xa_be_leaf_rw_refs_match(head(names), xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, head(names)))), nm, acc))
    }
}

pub fn xa_be_leaf_rw_refs_to_in(ref_: Val, names: Val, pm: Val, nm: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else if pm.contains_key(head(names)) {
        xa_be_leaf_rw_refs_to_in(ref_, tail(names), pm, nm, xa_be_leaf_rw_refs_match(head(names), xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, head(names)))), nm, acc))
    } else {
        xa_be_leaf_rw_refs_to_in(ref_, tail(names), pm, nm, acc)
    }
}

pub fn xa_be_leaf_rw_refs_match(pb: Val, rs: Val, nm: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else if (nth(1, head(rs)) == nm) {
        xa_be_leaf_rw_refs_match(pb, tail(rs), nm, cons(vec![pb, nth(0, head(rs)), nth(2, head(rs))], acc))
    } else {
        xa_be_leaf_rw_refs_match(pb, tail(rs), nm, acc)
    }
}

/// True when block attrs carry `cold`.
pub fn xa_be_leaf_rw_cold_p(b: Val) -> Val {
    xa_air_v_has_attr_p(xa_be_leaf_rb_attrs(b), "cold")
}

/// Terminator opcode string of block b.
pub fn xa_be_leaf_rw_top(b: Val) -> Val {
    xa_air_term_op(xa_be_leaf_rb_term(b)).to_string()
}

/// Fresh SSA/block name derived from base that is unused in ref; returns `(name . ref)`.
pub fn xa_be_leaf_rw_fresh(ref_: Val, base: Val) -> Val {
    let k = ref_.get("fresh");
    let nm = concat(base, "__lf", k.to_string());
    if (al_truthy(&(xa_be_leaf_rw_blk(ref_, nm))) ||
        al_truthy(&(xa_be_leaf_rw_def(ref_, nm))) ||
        (xa_be_leaf_rw_nuses(ref_, nm) > 0)) {
        xa_be_leaf_rw_fresh(map_put(ref_, "fresh", al_wrap((k + 1))), base)
    } else {
        cons(nm, map_put(ref_, "fresh", al_wrap((k + 1))))
    }
}

/// Retarget slot `slot` of the terminator of block pb to block name tgt (keeping its arguments).
pub fn xa_be_leaf_rw_retarget(ref_: Val, pb: Val, slot: Val, tgt: Val) -> Val {
    let tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, pb));
    let op = xa_air_term_op(tm).to_string();
    let ta = xa_air_term_args(tm);
    xa_be_leaf_rw_set_term(ref_, pb, xa_air_mk_term(
        xa_air_term_op(tm),
        (if (op == "jump") { vec![xa_be_leaf_rw_rename_bref(head(ta), tgt)] } else { (if (op == "br") { vec![
            head(ta),
            (if (slot == 1) { xa_be_leaf_rw_rename_bref(nth(1, ta), tgt) } else { nth(1, ta) }),
            (if (slot == 2) { xa_be_leaf_rw_rename_bref(nth(2, ta), tgt) } else { nth(2, ta) })
        ] } else { cons(head(ta), xa_be_leaf_rw_retarget_sw(tail(ta), 3, slot, tgt)) }) }),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
    ))
}

pub fn xa_be_leaf_rw_rename_bref(r: Val, tgt: Val) -> Val {
    vec![sym("blk-ref"), tgt, nth(2, r)]
}

pub fn xa_be_leaf_rw_retarget_sw(os: Val, k: Val, slot: Val, tgt: Val) -> Val {
    xa_be_leaf_rw_retarget_sw_acc(os, k, slot, tgt, None)
}

pub fn xa_be_leaf_rw_retarget_sw_acc(os: Val, k: Val, slot: Val, tgt: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if (pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref"))) {
        xa_be_leaf_rw_retarget_sw_acc(tail(os), al_wrap((k + 1)), slot, tgt, cons((if (k == slot) { xa_be_leaf_rw_rename_bref(head(os), tgt) } else { head(os) }), acc))
    } else if (pairp(head(os)) && al_eq(head(head(os)), sym("sw-arm"))) {
        xa_be_leaf_rw_retarget_sw_acc(tail(os), al_wrap((k + 1)), slot, tgt, cons(
            if (k == slot) {
                vec![sym("sw-arm"), nth(1, head(os)), xa_be_leaf_rw_rename_bref(nth(2, head(os)), tgt)]
            } else {
                head(os)
            },
            acc
        ))
    } else {
        xa_be_leaf_rw_retarget_sw_acc(tail(os), k, slot, tgt, cons(head(os), acc))
    }
}

/// Remove every block not reachable from entry in the current ref structurally (logged as `('prune blk)`).
pub fn xa_be_leaf_rw_prune(ref_: Val) -> Val {
    let seen = xa_be_leaf_rw_reach(ref_, vec![head(ref_.get("order"))], HashMap::new());
    let dead = xa_be_leaf_rw_unseen(ref_.get("order"), seen, None);
    xa_be_leaf_rw_rm_blks(ref_, dead)
}

pub fn xa_be_leaf_rw_reach(ref_: Val, wl: Val, seen: Val) -> Val {
    if wl.is_none() {
        seen
    } else if seen.contains_key(head(wl)) {
        xa_be_leaf_rw_reach(ref_, tail(wl), seen)
    } else {
        xa_be_leaf_rw_reach(ref_, xa_be_leaf_rw_ref_names(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, head(wl)))), tail(wl)), map_put(seen, head(wl), true))
    }
}

pub fn xa_be_leaf_rw_ref_names(rs: Val, acc: Val) -> Val {
    if rs.is_none() {
        acc
    } else {
        xa_be_leaf_rw_ref_names(tail(rs), cons(nth(1, head(rs)), acc))
    }
}

pub fn xa_be_leaf_rw_unseen(names: Val, seen: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else if seen.contains_key(head(names)) {
        xa_be_leaf_rw_unseen(tail(names), seen, acc)
    } else {
        xa_be_leaf_rw_unseen(tail(names), seen, cons(head(names), acc))
    }
}

pub fn xa_be_leaf_rw_rm_blks(ref_: Val, dead: Val) -> Val {
    if dead.is_none() {
        ref_
    } else {
        let dm = xa_be_leaf_rw_set_add(HashMap::new(), dead);
        xa_be_leaf_rw_rm_blks_log(map_put(xa_be_leaf_rw_del_blks(ref_, dead), "order", xa_be_leaf_rw_order_keep(ref_.get("order"), dm, None)), dead)
    }
}

pub fn xa_be_leaf_rw_del_blks(ref_: Val, dead: Val) -> Val {
    if dead.is_none() {
        ref_
    } else {
        xa_be_leaf_rw_del_blks(xa_be_leaf_rw_del_blk(ref_, head(dead)), tail(dead))
    }
}

pub fn xa_be_leaf_rw_order_keep(ord: Val, dm: Val, acc: Val) -> Val {
    if ord.is_none() {
        reverse(acc)
    } else if dm.contains_key(head(ord)) {
        xa_be_leaf_rw_order_keep(tail(ord), dm, acc)
    } else {
        xa_be_leaf_rw_order_keep(tail(ord), dm, cons(head(ord), acc))
    }
}

pub fn xa_be_leaf_rw_rm_blks_log(ref_: Val, dead: Val) -> Val {
    if dead.is_none() {
        ref_
    } else {
        xa_be_leaf_rw_rm_blks_log(xa_be_leaf_rw_log(ref_, vec![sym("prune"), head(dead)]), tail(dead))
    }
}

pub fn xa_be_leaf_rw_list_rm(xs: Val, x: Val) -> Val {
    xa_be_leaf_rw_list_rm_acc(xs, x, None)
}

pub fn xa_be_leaf_rw_list_rm_acc(xs: Val, x: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (head(xs) == x) {
        xa_rev_prepend(acc, tail(xs))
    } else {
        xa_be_leaf_rw_list_rm_acc(tail(xs), x, cons(head(xs), acc))
    }
}

pub fn xa_be_leaf_rw_map_rm(m: Val, k: Val) -> Val {
    map_del(m, k)
}

/// Positive whitelist PRE_OPS (Section 3.5); every other opcode is NON_PRE.
pub fn xa_be_leaf_rw_pre_op_p(op: Val) -> Val {
    xa_be_x64_leaf_in_p(
        op,
        vec![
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
}

/// True when instruction ins is in PRE_OPS: `h.const` only for an in-range `imm-i` (signed 61-bit) or `imm-nil`
/// (NEVER `imm-data`, an out-of-range BigInt, or an uncanonicalized `imm-t`).
pub fn xa_be_leaf_rw_pre_inst_p(ins: Val) -> Val {
    let op = xa_be_leaf_rw_op(ins);
    let a = xa_air_inst_args(ins);
    if (op == "h.const") {
        if pairp(a) {
            if pairp(head(a)) {
                al_or(
                    (if al_eq(head(head(a)), sym("imm-i")) { xa_be_leaf_iv_fix_p(nth(1, head(a))) } else { None }),
                    || al_eq(head(head(a)), sym("imm-nil"))
                )
            } else {
                None
            }
        } else {
            None
        }
    } else {
        xa_be_leaf_rw_pre_op_p(op)
    }
}

/// True when ins is a pure immutable module BigInt constant `(h.const (data sym))` with `sym` in `bigs`.
pub fn xa_be_leaf_rw_pre_big_p(ref_: Val, ins: Val) -> Val {
    let bigs = ref_.get("bigs");
    let a = xa_air_inst_args(ins);
    (
        mapp(bigs) &&
        (
            (bigs.len() > 0) &&
            (
                (xa_be_leaf_rw_op(ins) == "h.const") &&
                (
                    pairp(a) &&
                    (
                        pairp(head(a)) &&
                        (al_eq(head(head(a)), sym("imm-data")) && bigs.contains_key((nth(1, head(a))).to_string()))
                    )
                )
            )
        )
    )
}

/// True when block b contains a NON_PRE instruction under `ref` (divisions are NON_PRE here; read-only module
/// BigInt constants in `bigs` are side-effect-free in PRE, while `lfn-unpriv` still enforces empty `data-map`).
pub fn xa_be_leaf_rw_nonpre_blk_ref_p(ref_: Val, b: Val) -> Val {
    xa_be_leaf_rw_any_nonpre_ref_p(ref_, xa_be_leaf_rb_insts(b))
}

pub fn xa_be_leaf_rw_any_nonpre_ref_p(ref_: Val, is: Val) -> Val {
    if is.is_none() {
        None
    } else if (al_truthy(&(xa_be_leaf_rw_pre_inst_p(head(is)))) ||
        al_truthy(&(xa_be_leaf_rw_pre_big_p(ref_, head(is))))) {
        xa_be_leaf_rw_any_nonpre_ref_p(ref_, tail(is))
    } else {
        true
    }
}

/// True when block b contains a NON_PRE instruction (context-free opcode check; divisions are NON_PRE here).
pub fn xa_be_leaf_rw_nonpre_blk_p(b: Val) -> Val {
    xa_be_leaf_rw_any_nonpre_p(xa_be_leaf_rb_insts(b))
}

pub fn xa_be_leaf_rw_any_nonpre_p(is: Val) -> Val {
    if is.is_none() {
        None
    } else if (!al_truthy(&(xa_be_leaf_rw_pre_inst_p(head(is))))) {
        true
    } else {
        xa_be_leaf_rw_any_nonpre_p(tail(is))
    }
}

/// True when block bn contains a NON_PRE instruction under analysis an: a 64-bit integer division (`l.sdiv`/`l.srem`/
/// `l.udiv`/`l.urem`) is replayable in PRE ONLY when it already has a re-derived W1/W2 nonzero divisor witness
/// (every idiv is either guarded or has a proven non-INT64_MIN dividend, and the MIR re-verifies every division `#DE`-free).
pub fn xa_be_leaf_rw_nonpre_blk_at_p(ref_: Val, an: Val, bn: Val, b: Val) -> Val {
    xa_be_leaf_rw_any_nonpre_at_p(ref_, an, bn, xa_be_leaf_rb_insts(b))
}

pub fn xa_be_leaf_rw_any_nonpre_at_p(ref_: Val, an: Val, bn: Val, is: Val) -> Val {
    if is.is_none() {
        None
    } else if (al_truthy(&(xa_be_leaf_rw_pre_inst_p(head(is)))) ||
        al_truthy(&(xa_be_leaf_rw_pre_big_p(ref_, head(is))))) {
        xa_be_leaf_rw_any_nonpre_at_p(ref_, an, bn, tail(is))
    } else if ((!(al_eq(an, sym("fail")))) && (!((xa_be_leaf_rw_div_wit(ref_, an, bn, head(is))).is_none()))) {
        xa_be_leaf_rw_any_nonpre_at_p(ref_, an, bn, tail(is))
    } else {
        true
    }
}

/// Indexed variant of `nonpre-blk-at-p` using precomputed W2 witness index `wm` (alias resolution + `idom` walks per div).
pub fn xa_be_leaf_rw_nonpre_blk_wm_p(ref_: Val, an: Val, wm: Val, bn: Val, b: Val) -> Val {
    xa_be_leaf_rw_any_nonpre_wm_p(ref_, an, wm, bn, xa_be_leaf_rb_insts(b))
}

pub fn xa_be_leaf_rw_any_nonpre_wm_p(ref_: Val, an: Val, wm: Val, bn: Val, is: Val) -> Val {
    if is.is_none() {
        None
    } else if (al_truthy(&(xa_be_leaf_rw_pre_inst_p(head(is)))) ||
        al_truthy(&(xa_be_leaf_rw_pre_big_p(ref_, head(is))))) {
        xa_be_leaf_rw_any_nonpre_wm_p(ref_, an, wm, bn, tail(is))
    } else if ((!(al_eq(an, sym("fail")))) &&
        (!((xa_be_leaf_rw_div_wit_wm(ref_, an, wm, bn, head(is))).is_none()))) {
        xa_be_leaf_rw_any_nonpre_wm_p(ref_, an, wm, bn, tail(is))
    } else {
        true
    }
}

/// True when any instruction of ref is a 64-bit integer division (`l.sdiv`/`l.srem`/`l.udiv`/`l.urem`).
pub fn xa_be_leaf_rw_has_div_p(ref_: Val) -> Val {
    xa_be_leaf_rw_has_div_ns(ref_, ref_.get("order"))
}

pub fn xa_be_leaf_rw_has_div_ns(ref_: Val, ns: Val) -> Val {
    if ns.is_none() {
        None
    } else if al_truthy(&(xa_be_leaf_rw_has_div_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref_, head(ns)))))) {
        true
    } else {
        xa_be_leaf_rw_has_div_ns(ref_, tail(ns))
    }
}

pub fn xa_be_leaf_rw_has_div_is(is: Val) -> Val {
    if is.is_none() {
        None
    } else if al_truthy(&(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(head(is)), vec!["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) {
        true
    } else {
        xa_be_leaf_rw_has_div_is(tail(is))
    }
}

/// Incremental use-count map `ssa-name -> count` across all instructions and terminators of ref (O(1) lookup).
pub fn xa_be_leaf_rw_use_counts(ref_: Val) -> Val {
    ref_.get("uc")
}

/// Incremental incoming CFG reference count map `blk-name -> count` across all terminators of ref (O(1) lookup).
pub fn xa_be_leaf_rw_pred_counts(ref_: Val) -> Val {
    ref_.get("pc")
}

/// Conservative cached `touched-effect` map `(ref1 . tm)`: OR over all incoming edges of `touched-effect-out[pred]`,
/// entry receiving one synthetic `false` edge. Cost separates into optional `iv-analyze`, W2 witness index construction
/// (`single-entry-p`/`refs-to` can scan `order` on multi-pred joins), NON_PRE seed classification (`alias-src` + `idom`
/// chain walks per division), and O(V + E) BFS worklist reachability propagation. Cached `tch` is a conservative
/// over-approximation: R10 deleting a dead pure non-PRE `h.const` can leave a stale positive bit that only declines a
/// subsequent R8 (never falsely authorizes a bailout) and is cleared on round reset or invalidation.
pub fn xa_be_leaf_rw_touched_res(ref_: Val) -> Val {
    if (!ref_.get("tch").is_none()) {
        cons(ref_, ref_.get("tch"))
    } else {
        let div_p = xa_be_leaf_rw_has_div_p(ref_);
        let ra = (if al_truthy(&(div_p)) { xa_be_leaf_rw_an(ref_) } else { cons(ref_, None) });
        let ref1 = head(ra);
        let an = tail(ra);
        let wm = if (al_truthy(&(div_p)) && (!(al_eq(an, sym("fail"))))) {
            xa_be_leaf_rw_w2_index(ref1, an)
        } else {
            None
        };
        let tm = xa_be_leaf_rw_touched_wl(ref1, an, wm);
        cons(map_put(map_put(ref1, "tch", tm), "tch-stale", None), tm)
    }
}

pub fn xa_be_leaf_rw_touched(ref_: Val) -> Val {
    tail(xa_be_leaf_rw_touched_res(ref_))
}

pub fn xa_be_leaf_rw_touched_wl(ref_: Val, an: Val, wm: Val) -> Val {
    let seed = xa_be_leaf_rw_touched_seed(ref_, an, wm, ref_.get("order"), HashMap::new(), None);
    xa_be_leaf_rw_touched_bfs(ref_, tail(seed), head(seed))
}

pub fn xa_be_leaf_rw_touched_seed(ref_: Val, an: Val, wm: Val, ns: Val, tm: Val, wl: Val) -> Val {
    if ns.is_none() {
        cons(tm, wl)
    } else {
        let bn = head(ns);
        let b = xa_be_leaf_rw_blk(ref_, bn);
        let np = if an.is_none() {
            xa_be_leaf_rw_nonpre_blk_ref_p(ref_, b)
        } else {
            xa_be_leaf_rw_nonpre_blk_wm_p(ref_, an, wm, bn, b)
        };
        if al_truthy(&(np)) {
            let st = xa_be_leaf_rw_push_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), tm, wl);
            xa_be_leaf_rw_touched_seed(ref_, an, wm, tail(ns), head(st), tail(st))
        } else {
            xa_be_leaf_rw_touched_seed(ref_, an, wm, tail(ns), tm, wl)
        }
    }
}

pub fn xa_be_leaf_rw_touched_bfs(ref_: Val, wl: Val, tm: Val) -> Val {
    if wl.is_none() {
        tm
    } else {
        let b = xa_be_leaf_rw_blk(ref_, head(wl));
        let st = if al_truthy(&(b)) {
            xa_be_leaf_rw_push_succs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)), tm, tail(wl))
        } else {
            cons(tm, tail(wl))
        };
        xa_be_leaf_rw_touched_bfs(ref_, tail(st), head(st))
    }
}

pub fn xa_be_leaf_rw_push_succs(rs: Val, tm: Val, wl: Val) -> Val {
    if rs.is_none() {
        cons(tm, wl)
    } else {
        let t0 = nth(1, head(rs));
        if tm.contains_key(t0) {
            xa_be_leaf_rw_push_succs(tail(rs), tm, wl)
        } else {
            xa_be_leaf_rw_push_succs(tail(rs), map_put(tm, t0, true), cons(t0, wl))
        }
    }
}

/// True when a `(trap "leaf_bail")` terminator tm is in its canonical form (kind operand only, no extra operands).
pub fn xa_be_leaf_rw_bail_term_p(tm: Val) -> Val {
    (
        (xa_air_term_op(tm).to_string() == "trap") &&
        (
            (xa_air_v_trap_kind_norm(head(xa_air_term_args(tm))) == "leaf_bail") &&
            tail(xa_air_term_args(tm)).is_none()
        )
    )
}

/// The canonical bailout terminator.
pub fn xa_be_leaf_rw_bail_term() -> Val {
    xa_air_mk_term("trap", vec![vec![sym("imm-str"), "leaf_bail"]], None, None)
}

/// Rename every destination and block parameter of block b with suffix sfx, returning the renamed block.
pub fn xa_be_leaf_rw_rename_blk(b: Val, sfx: Val) -> Val {
    let names = xa_append_fast(
        xa_be_x64_leaf_names(xa_be_leaf_rb_params(b), None),
        xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(b), None)
    );
    let b1 = xa_be_leaf_rb_mk(concat(xa_be_leaf_rb_name(b), sfx), xa_be_leaf_rw_rename_ps(xa_be_leaf_rb_params(b), sfx), xa_be_leaf_rw_rename_is(xa_be_leaf_rb_insts(b), sfx), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b));
    xa_be_leaf_rw_rename_uses(b1, names, sfx)
}

pub fn xa_be_leaf_rw_blk_dsts(is: Val, acc: Val) -> Val {
    if is.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_rw_blk_dsts(tail(is), xa_rev_prepend(xa_be_x64_leaf_names(xa_air_inst_dsts(head(is)), None), acc))
    }
}

pub fn xa_be_leaf_rw_rename_ps(ps: Val, sfx: Val) -> Val {
    xa_be_leaf_rw_rename_ps_acc(ps, sfx, None)
}

pub fn xa_be_leaf_rw_rename_ps_acc(ps: Val, sfx: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_rw_rename_ps_acc(tail(ps), sfx, cons(cons(concat(head(head(ps)), sfx), tail(head(ps))), acc))
    }
}

pub fn xa_be_leaf_rw_rename_is(is: Val, sfx: Val) -> Val {
    xa_be_leaf_rw_rename_is_acc(is, sfx, None)
}

pub fn xa_be_leaf_rw_rename_is_acc(is: Val, sfx: Val, acc: Val) -> Val {
    if is.is_none() {
        reverse(acc)
    } else {
        xa_be_leaf_rw_rename_is_acc(tail(is), sfx, cons(
            xa_air_mk_inst(
                xa_be_leaf_rw_rename_ps(xa_air_inst_dsts(head(is)), sfx),
                xa_air_inst_op(head(is)),
                xa_air_inst_args(head(is)),
                xa_air_inst_facts(head(is)),
                xa_air_inst_src(head(is)),
                xa_air_inst_attrs(head(is))
            ),
            acc
        ))
    }
}

pub fn xa_be_leaf_rw_rename_uses(b: Val, names: Val, sfx: Val) -> Val {
    if names.is_none() {
        b
    } else {
        let o = vec![sym("var"), concat(head(names), sfx)];
        xa_be_leaf_rw_rename_uses(xa_be_leaf_rb_mk(xa_be_leaf_rb_name(b), xa_be_leaf_rb_params(b), xa_be_leaf_rw_subst_is(xa_be_leaf_rb_insts(b), head(names), o, None), xa_be_leaf_rw_subst_term(xa_be_leaf_rb_term(b), head(names), o), xa_be_leaf_rb_attrs(b)), tail(names), sfx)
    }
}

/// True when no value defined in block b (parameter or destination) is read outside b.
pub fn xa_be_leaf_rw_local_defs_p(ref_: Val, b: Val) -> Val {
    xa_be_leaf_rw_local_names_p(ref_, xa_be_leaf_rb_name(b), xa_append_fast(
        xa_be_x64_leaf_names(xa_be_leaf_rb_params(b), None),
        xa_be_leaf_rw_blk_dsts(xa_be_leaf_rb_insts(b), None)
    ))
}

pub fn xa_be_leaf_rw_local_names_p(ref_: Val, bn: Val, names: Val) -> Val {
    if names.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_sites_all_in_p(xa_be_leaf_rw_sites(ref_, head(names)), bn))) {
        xa_be_leaf_rw_local_names_p(ref_, bn, tail(names))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_sites_all_in_p(ss: Val, bn: Val) -> Val {
    if ss.is_none() {
        true
    } else if (nth(0, head(ss)) == bn) {
        xa_be_leaf_rw_sites_all_in_p(tail(ss), bn)
    } else {
        None
    }
}

/// (R0) Split a shared `("cold")` block bn with multiple incoming references into one private copy per reference,
/// each repeating the original body exactly (SSA names suffixed `__e<k>`), placed at bn's position.
pub fn xa_be_leaf_rw_r0(ref_: Val, bn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let rs = (if al_truthy(&(b)) { xa_be_leaf_rw_refs_to(ref_, bn) } else { None });
    if (b.is_none() ||
        (!al_truthy(&(xa_be_leaf_rw_cold_p(b)))) ||
        (xa_list_len(rs) < 2) ||
        (bn == head(ref_.get("order"))) ||
        (!(al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, b)))))) {
        sym("fail")
    } else {
        xa_be_leaf_rw_r0_copies(ref_, b, rs, 0, None)
    }
}

pub fn xa_be_leaf_rw_r0_copies(ref_: Val, b: Val, rs: Val, k: Val, names: Val) -> Val {
    if rs.is_none() {
        let ord = xa_be_leaf_rw_splice(ref_.get("order"), xa_be_leaf_rb_name(b), reverse(names));
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(map_put(xa_be_leaf_rw_del_blk(ref_, xa_be_leaf_rb_name(b)), "order", ord), vec![sym("r0"), xa_be_leaf_rb_name(b), reverse(names)]))
    } else {
        let sfx = concat("__e", k.to_string());
        let c = xa_be_leaf_rw_rename_blk(b, sfx);
        if al_truthy(&(xa_be_leaf_rw_blk(ref_, xa_be_leaf_rb_name(c)))) {
            sym("fail")
        } else {
            xa_be_leaf_rw_r0_copies(xa_be_leaf_rw_retarget(xa_be_leaf_rw_put_blk(ref_, c), nth(0, head(rs)), nth(1, head(rs)), xa_be_leaf_rb_name(c)), b, tail(rs), al_wrap((k + 1)), cons(xa_be_leaf_rb_name(c), names))
        }
    }
}

pub fn xa_be_leaf_rw_splice(order: Val, bn: Val, names: Val) -> Val {
    xa_be_leaf_rw_splice_acc(order, bn, names, None)
}

pub fn xa_be_leaf_rw_splice_acc(order: Val, bn: Val, names: Val, acc: Val) -> Val {
    if order.is_none() {
        reverse(acc)
    } else if (head(order) == bn) {
        xa_rev_prepend(acc, xa_append_fast(names, tail(order)))
    } else {
        xa_be_leaf_rw_splice_acc(tail(order), bn, names, cons(head(order), acc))
    }
}

/// (R1) Fold the `br` of block bn to a `jump` on a b1 proved constant in the post-fixpoint of the CURRENT ref, then
/// prune unreachable blocks via a CFG walk (prove before prune: the decision is computed before any removal).
/// Keeps cached `an` valid within the current round (dead edges pruned) and clears cached `tch` so subsequent R8 sees
/// newly-untouched blocks immediately.
pub fn xa_be_leaf_rw_r1(ref_: Val, bn: Val) -> Val {
    let ra = xa_be_leaf_rw_an(ref_);
    let ref1 = head(ra);
    let an = tail(ra);
    let b = xa_be_leaf_rw_blk(ref1, bn);
    let bi = (if (al_eq(an, sym("fail")) || b.is_none()) { None } else { xa_be_leaf_iv_bidx(an, bn) });
    let d = if (al_truthy(&(bi)) && (xa_be_leaf_rw_top(b) == "br")) {
        xa_be_leaf_iv_decision(an, bi)
    } else {
        None
    };
    if d.is_none() {
        sym("fail")
    } else {
        let ta = xa_air_term_args(xa_be_leaf_rb_term(b));
        let keep = (if al_eq(d, sym("true")) { nth(1, ta) } else { nth(2, ta) });
        let tm = xa_air_mk_term(
            "jump",
            vec![keep],
            xa_air_term_src(xa_be_leaf_rb_term(b)),
            xa_air_term_attrs(xa_be_leaf_rb_term(b))
        );
        xa_be_leaf_iv_puts(
            xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_set_term(ref1, bn, tm), vec![sym("r1"), bn, d])),
            vec!["tch", None, "tch-stale", None]
        )
    }
}

/// (R1b) Constant-BigInt comparison collapse at block hn: checks structural `H -> (F, C)` + `bigs` match FIRST
/// before computing/reading the post-fixpoint `an` to prove `Z(x) == true`.
pub fn xa_be_leaf_rw_r1b(ref_: Val, hn: Val) -> Val {
    let bigs = ref_.get("bigs");
    let m = (if (mapp(bigs) && (bigs.len() > 0)) { xa_be_leaf_rw_r1b_match(ref_, bigs, hn) } else { None });
    if m.is_none() {
        sym("fail")
    } else {
        let ra = xa_be_leaf_rw_an(ref_);
        let ref1 = head(ra);
        let an = tail(ra);
        let xn = nth(3, m);
        if (al_eq(an, sym("fail")) ||
            (!(al_truthy(&(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, hn, vec![sym("var"), xn]))))))) {
            sym("fail")
        } else {
            let keep = nth(0, m);
            let sw = nth(1, m);
            let sym_2 = nth(2, m);
            let r1 = xa_be_leaf_rw_set_term(ref1, hn, xa_air_mk_term("jump", vec![keep], None, None));
            let r2 = xa_be_leaf_rw_prune(r1);
            let r3 = xa_be_leaf_rw_sweep(r2, sw);
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, vec![sym("r1b"), hn, sym_2]))
        }
    }
}

/// True when every instruction in list is is pure.
pub fn xa_be_leaf_rw_all_pure_p(is: Val) -> Val {
    if is.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_pure_p(head(is)))) {
        xa_be_leaf_rw_all_pure_p(tail(is))
    } else {
        None
    }
}

/// Exact boolean result of comparing any 61-bit fixnum `x in [-2^60, 2^60 - 1]` against exact BigInt B outside that range.
pub fn xa_be_leaf_rw_big_cmp_eval(rtsym: Val, bval: Val, swapped: Val) -> Val {
    let bpos = (bval > 1152921504606846975);
    if (rtsym == "rt_b_num_eq") {
        None
    } else if ((rtsym == "rt_b_lt") || (rtsym == "rt_b_le")) {
        if al_truthy(&(swapped)) {
            (!al_truthy(&(bpos)))
        } else {
            bpos
        }
    } else if ((rtsym == "rt_b_gt") || (rtsym == "rt_b_ge")) {
        if al_truthy(&(swapped)) {
            bpos
        } else {
            (!al_truthy(&(bpos)))
        }
    } else {
        None
    }
}

/// Structural match of the R1b constant-BigInt comparison diamond headed by hn: `(keep-bref sweep-names sym xname)` or nil.
pub fn xa_be_leaf_rw_r1b_match(ref_: Val, bigs: Val, hn: Val) -> Val {
    let hb = xa_be_leaf_rw_blk(ref_, hn);
    let ta = if (al_truthy(&(hb)) && (xa_be_leaf_rw_top(hb) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(hb))
    } else {
        None
    };
    let c = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let fn_ = (if al_truthy(&(ta)) { nth(1, nth(1, ta)) } else { None });
    let cn = (if al_truthy(&(ta)) { nth(1, nth(2, ta)) } else { None });
    let fb = (if al_truthy(&(fn_)) { xa_be_leaf_rw_blk(ref_, fn_) } else { None });
    let cb = (if al_truthy(&(cn)) { xa_be_leaf_rw_blk(ref_, cn) } else { None });
    if (!(al_truthy(&(c)) &&
        al_truthy(&(fb)) &&
        al_truthy(&(cb)) &&
        (!(fn_ == cn)) &&
        (nth(2, nth(1, ta))).is_none() &&
        (nth(2, nth(2, ta))).is_none() &&
        al_truthy(&(xa_be_leaf_rw_cold_p(cb))) &&
        (xa_list_len(xa_be_leaf_rb_insts(cb)) == 3) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, fn_, hn, 1))) &&
        al_truthy(&(xa_be_leaf_rw_single_entry_p(ref_, cn, hn, 2))) &&
        al_truthy(&(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(fb)))) &&
        al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, fb))) &&
        al_truthy(&(xa_be_leaf_rw_local_defs_p(ref_, cb))))) {
        None
    } else {
        let cis = xa_be_leaf_rb_insts(cb);
        let ctm = xa_be_leaf_rb_term(cb);
        let cta = (if (xa_be_leaf_rw_top(cb) == "br") { xa_air_term_args(ctm) } else { None });
        let i0 = (if al_truthy(&(cta)) { nth(0, cis) } else { None });
        let i1 = (if al_truthy(&(i0)) { nth(1, cis) } else { None });
        let i2 = (if al_truthy(&(i0)) { nth(2, cis) } else { None });
        let rts = (if al_truthy(&(i0)) { xa_be_leaf_rw_rt_sym(i0) } else { "" });
        let c_ok = if al_truthy(&(i0)) {
            if al_truthy(&(xa_be_x64_leaf_in_p(rts, vec!["rt_b_lt", "rt_b_le", "rt_b_gt", "rt_b_ge", "rt_b_num_eq"]))) {
                if (xa_list_len(xa_air_inst_args(i0)) == 3) {
                    if (xa_be_leaf_rw_op(i1) == "l.val.bits") {
                        if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i1, 0), xa_be_leaf_rw_d0(i0)))) {
                            if (xa_be_leaf_rw_op(i2) == "l.ne") {
                                if al_truthy(&(al_or(
                                        if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, 0), xa_be_leaf_rw_d0(i1)))) {
                                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, 1), 7)
                                        } else {
                                            None
                                        },
                                        || if al_truthy(&(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(i2, 1), xa_be_leaf_rw_d0(i1)))) {
                                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(i2, 0), 7)
                                        } else {
                                            None
                                        }
                                    ))) {
                                    xa_be_leaf_rw_var_p(head(cta), xa_be_leaf_rw_d0(i2))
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
        let a1 = (if al_truthy(&(c_ok)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 1)) } else { None });
        let a2 = (if al_truthy(&(c_ok)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i0, 2)) } else { None });
        let k1 = (if al_truthy(&(a1)) { xa_be_leaf_rw_r1b_big_sym(ref_, bigs, a1) } else { None });
        let k2 = (if al_truthy(&(a2)) { xa_be_leaf_rw_r1b_big_sym(ref_, bigs, a2) } else { None });
        let sw = (if al_truthy(&(k1)) { k2.is_none() } else { None });
        let kn = (if (al_truthy(&(k2)) && k1.is_none()) { a2 } else { (if al_truthy(&(sw)) { a1 } else { None }) });
        let sym_2 = (if (al_truthy(&(k2)) && k1.is_none()) { k2 } else { (if al_truthy(&(sw)) { k1 } else { None }) });
        let xn = (if (al_truthy(&(k2)) && k1.is_none()) { a1 } else { (if al_truthy(&(sw)) { a2 } else { None }) });
        let swp = if (al_truthy(&(kn)) && al_truthy(&(xn)) && (xa_be_leaf_rw_ty(ref_, xn) == "val")) {
            xa_be_leaf_rw_r1b_tag_chain(ref_, c, kn)
        } else {
            None
        };
        if swp.is_none() {
            None
        } else {
            vec![
                if al_truthy(&(xa_be_leaf_rw_big_cmp_eval(rts, bigs.get(sym_2), sw))) {
                    nth(1, cta)
                } else {
                    nth(2, cta)
                },
                xa_append_fast(swp, vec![kn]),
                sym_2,
                xn
            ]
        }
    }
}

/// Immutable module BigInt symbol of `(h.const (data sym))` value vn when `bigs[sym]` is outside 61-bit fixnum range.
pub fn xa_be_leaf_rw_r1b_big_sym(ref_: Val, bigs: Val, vn: Val) -> Val {
    let hi = xa_be_leaf_rw_dop(ref_, vn, "h.const");
    let a0 = if (al_truthy(&(hi)) && (xa_be_leaf_rw_dty(hi) == "val")) {
        xa_be_leaf_rw_arg(hi, 0)
    } else {
        None
    };
    let sym_2 = (if (pairp(a0) && al_eq(head(a0), sym("imm-data"))) { (nth(1, a0)).to_string() } else { None });
    let bv = (if (al_truthy(&(sym_2)) && bigs.contains_key(sym_2)) { bigs.get(sym_2) } else { None });
    if (numberp(bv) && (!f64p(bv)) && (!al_truthy(&(xa_be_leaf_iv_fix_p(bv))))) {
        sym_2
    } else {
        None
    }
}

/// Verify `c = (l.eq (l.and (l.or _ wk | wk) 7) 0)` where `wk = (l.val.bits kn)`: returns dead chain names or nil.
pub fn xa_be_leaf_rw_r1b_tag_chain(ref_: Val, c: Val, kn: Val) -> Val {
    let ci = xa_be_leaf_rw_dop(ref_, c, "l.eq");
    let tv = (if ci.is_none() { None } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0)) } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 0), 0))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 1)) } else { None }) }) });
    let ti = xa_be_leaf_rw_dop(ref_, tv, "l.and");
    let mv = (if ti.is_none() { None } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)) } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 0), 7))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 1)) } else { None }) }) });
    let oi = xa_be_leaf_rw_dop(ref_, mv, "l.or");
    let wk = (if (al_truthy(&(mv)) && al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, mv, kn)))) { mv } else { (if (al_truthy(&(oi)) &&
        al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)), kn)))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)) } else { (if (al_truthy(&(oi)) &&
        al_truthy(&(xa_be_leaf_rw_word_of_p(ref_, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)), kn)))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)) } else { None }) }) });
    if al_truthy(&(wk)) {
        vec![c, tv, mv, wk]
    } else {
        None
    }
}

/// (R1bt) Constant-BigInt tag-6 non-fixnum branch fold at block hn: any `(br c T F)` where `c` is
/// `(l.eq (l.and (l.or _ wk | wk) 7) 0)` and `wk = (l.val.bits kn)` for an immutable out-of-fixnum module BigInt
/// constant `kn` (`bigs[sym]`) is unconditionally false (tag 6 sets bits 1..2), so `hn` folds to `(jump F)`.
pub fn xa_be_leaf_rw_r1bt(ref_: Val, hn: Val) -> Val {
    let bigs = ref_.get("bigs");
    let hb = (if (mapp(bigs) && (bigs.len() > 0)) { xa_be_leaf_rw_blk(ref_, hn) } else { None });
    let ta = if (al_truthy(&(hb)) && (xa_be_leaf_rw_top(hb) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(hb))
    } else {
        None
    };
    let c = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let m = (if al_truthy(&(c)) { xa_be_leaf_rw_r1bt_match(ref_, bigs, c) } else { None });
    if m.is_none() {
        sym("fail")
    } else {
        let r1 = xa_be_leaf_rw_set_term(ref_, hn, xa_air_mk_term("jump", vec![nth(2, ta)], None, None));
        let r2 = xa_be_leaf_rw_prune(r1);
        let r3 = xa_be_leaf_rw_sweep(r2, tail(m));
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, vec![sym("r1bt"), hn, head(m)]))
    }
}

pub fn xa_be_leaf_rw_r1bt_match(ref_: Val, bigs: Val, c: Val) -> Val {
    let ci = xa_be_leaf_rw_dop(ref_, c, "l.eq");
    let tv = (if ci.is_none() { None } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 1), 0))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 0)) } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ci, 0), 0))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ci, 1)) } else { None }) }) });
    let ti = xa_be_leaf_rw_dop(ref_, tv, "l.and");
    let mv = (if ti.is_none() { None } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 1), 7))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 0)) } else { (if al_truthy(&(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(ti, 0), 7))) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(ti, 1)) } else { None }) }) });
    let oi = xa_be_leaf_rw_dop(ref_, mv, "l.or");
    let hit = (if mv.is_none() { None } else { (if al_truthy(&(xa_be_leaf_rw_r1bt_word(ref_, bigs, mv))) { cons(mv, xa_be_leaf_rw_r1bt_word(ref_, bigs, mv)) } else { (if (al_truthy(&(oi)) &&
        al_truthy(&(xa_be_leaf_rw_r1bt_word(ref_, bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)))))) { cons(
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)),
        xa_be_leaf_rw_r1bt_word(ref_, bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 0)))
    ) } else { (if (al_truthy(&(oi)) &&
        al_truthy(&(xa_be_leaf_rw_r1bt_word(ref_, bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)))))) { cons(
        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)),
        xa_be_leaf_rw_r1bt_word(ref_, bigs, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(oi, 1)))
    ) } else { None }) }) }) });
    if al_truthy(&(hit)) {
        cons(tail(tail(hit)), vec![c, tv, mv, head(hit), head(tail(hit))])
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r1bt_word(ref_: Val, bigs: Val, w: Val) -> Val {
    let wi = xa_be_leaf_rw_dop(ref_, w, "l.val.bits");
    let kn = (if al_truthy(&(wi)) { xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(wi, 0)) } else { None });
    let sym_2 = (if al_truthy(&(kn)) { xa_be_leaf_rw_r1b_big_sym(ref_, bigs, kn) } else { None });
    if al_truthy(&(sym_2)) {
        cons(kn, sym_2)
    } else {
        None
    }
}

/// (R2) Invariant I1 sandbox fold at the `br` of block bn: ONLY `(l.tc.load i64 sandbox) == 2 -> false` and
/// `!= 2 -> true` (never `== 0`, `== 3`, or a bare value use), deleting the compare and, when its only use was that
/// compare, the then-dead `l.tc.load`.
pub fn xa_be_leaf_rw_r2(ref_: Val, bn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let ta = if (al_truthy(&(b)) && (xa_be_leaf_rw_top(b) == "br")) {
        xa_air_term_args(xa_be_leaf_rb_term(b))
    } else {
        None
    };
    let cn = (if al_truthy(&(ta)) { xa_be_leaf_rw_vname(head(ta)) } else { None });
    let ci = (if al_truthy(&(cn)) { xa_be_leaf_rw_dinst(ref_, cn) } else { None });
    let cop = (if al_truthy(&(ci)) { xa_be_leaf_rw_op(ci) } else { "" });
    let tn = (if al_truthy(&(ci)) { xa_be_leaf_rw_sb_operand(ref_, ci) } else { None });
    if (tn.is_none() ||
        (!((cop == "l.eq") || (cop == "l.ne"))) ||
        (!(xa_be_leaf_rw_nuses(ref_, cn) == 1))) {
        sym("fail")
    } else {
        let keep = (if (cop == "l.eq") { nth(2, ta) } else { nth(1, ta) });
        let r1 = xa_be_leaf_rw_set_term(ref_, bn, xa_air_mk_term("jump", vec![keep], xa_air_term_src(xa_be_leaf_rb_term(b)), None));
        let r2 = xa_be_leaf_rw_del_def(r1, cn, sym("r2"));
        let r3 = (if (xa_be_leaf_rw_nuses(r2, tn) == 0) { xa_be_leaf_rw_del_def(r2, tn, sym("r2")) } else { r2 });
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_prune(xa_be_leaf_rw_log(r3, vec![sym("r2"), bn])))
    }
}

/// (R2z) Invariant I1 sandbox fold on a zext'd compare `z = (l.zext i64 (l.eq|l.ne (l.tc.load i64 sandbox) 2))`
/// (emitted by `-O2` loop versioning): `== 2 -> 0`, `!= 2 -> 1`, deleting z, the compare, and the then-dead `l.tc.load`.
pub fn xa_be_leaf_rw_r2z(ref_: Val, zn: Val) -> Val {
    let zi = xa_be_leaf_rw_dop(ref_, zn, "l.zext");
    let zas = (if al_truthy(&(zi)) { xa_air_inst_args(zi) } else { None });
    let cn = if (al_truthy(&(zi)) &&
            (xa_be_leaf_rw_dty(zi) == "i64") &&
            (xa_list_len(zas) == 2) &&
            pairp(head(zas)) &&
            al_eq(head(head(zas)), sym("imm-type")) &&
            ((nth(1, head(zas))).to_string() == "i64")) {
        xa_be_leaf_rw_vname(nth(1, zas))
    } else {
        None
    };
    let ci = (if al_truthy(&(cn)) { xa_be_leaf_rw_dinst(ref_, cn) } else { None });
    let cop = (if al_truthy(&(ci)) { xa_be_leaf_rw_op(ci) } else { "" });
    let tn = (if al_truthy(&(ci)) { xa_be_leaf_rw_sb_operand(ref_, ci) } else { None });
    if (tn.is_none() ||
        (!((cop == "l.eq") || (cop == "l.ne"))) ||
        (!(xa_be_leaf_rw_nuses(ref_, cn) == 1))) {
        sym("fail")
    } else {
        let imm = vec![sym("imm-i"), (if (cop == "l.eq") { 0 } else { 1 })];
        let r1 = xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(ref_, zn, imm), zn, sym("r2"));
        let r2 = xa_be_leaf_rw_del_def(r1, cn, sym("r2"));
        let r3 = (if (xa_be_leaf_rw_nuses(r2, tn) == 0) { xa_be_leaf_rw_del_def(r2, tn, sym("r2")) } else { r2 });
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r3, vec![sym("r2z"), zn]))
    }
}

/// Name of the `(l.tc.load (type i64) (sym sandbox))` operand of compare ci against the immediate 2, else nil.
pub fn xa_be_leaf_rw_sb_operand(ref_: Val, ci: Val) -> Val {
    let as_ = xa_air_inst_args(ci);
    let a = (if pairp(as_) { head(as_) } else { None });
    let b = (if (pairp(as_) && pairp(tail(as_))) { nth(1, as_) } else { None });
    let vn = (if (al_truthy(&(xa_be_leaf_rw_vname(a))) && (b == vec![sym("imm-i"), 2])) { xa_be_leaf_rw_vname(a) } else { (if (al_truthy(&(xa_be_leaf_rw_vname(b))) && (a == vec![sym("imm-i"), 2])) { xa_be_leaf_rw_vname(b) } else { None }) });
    let ti = (if al_truthy(&(vn)) { xa_be_leaf_rw_dinst(ref_, vn) } else { None });
    if (al_truthy(&(ti)) &&
        (xa_be_leaf_rw_op(ti) == "l.tc.load") &&
        al_truthy(&(xa_be_leaf_rw_sb_load_p(ti)))) {
        vn
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_sb_load_p(ti: Val) -> Val {
    let as_ = xa_air_inst_args(ti);
    (
        (xa_be_leaf_rw_dty(ti) == "i64") &&
        (
            (xa_list_len(as_) == 2) &&
            (
                pairp(head(as_)) &&
                (
                    al_eq(head(head(as_)), sym("imm-type")) &&
                    (
                        ((nth(1, head(as_))).to_string() == "i64") &&
                        (
                            pairp(nth(1, as_)) &&
                            (al_eq(head(nth(1, as_)), sym("imm-sym")) && ((nth(1, nth(1, as_))).to_string() == "sandbox"))
                        )
                    )
                )
            )
        )
    )
}

/// Positive purity whitelist (Sol R1 A2): the ONLY opcodes R10 and the transaction sweeps may delete once dead, and the
/// only ones the Section 3.4 (b) effect trace omits. An opcode is pure only when it is listed here AND the AIR operation
/// table (`xa-air-op-info`) gives it a zero effect mask, so an opcode whose AIR semantics allocate, read, write, trap,
/// divide or synchronize (`l.xadd`, `l.cas`, `l.alloc.fill`, `l.sys`, `l.fence`, ...) and every unknown or future opcode
/// is effectful. FP ops (status flags), `l.cvt.*` and `l.bitcast` stay effectful by design although their mask is 0.
pub fn xa_be_leaf_rw_pure_op_p(op: Val) -> Val {
    if al_truthy(&(xa_be_x64_leaf_in_p(
            op,
            vec![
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
        ))) {
        {
            let oi = xa_air_op_info(op);
            (pairp(oi) && (nth(4, oi) == 0))
        }
    } else {
        None
    }
}

/// Conservative effect classifier of the independent replay effect accounting (Section 3.4 (b)): every opcode outside
/// the purity whitelist is traced (allocation, memory, TC, calls, divisions, FP, atomics, syscalls, unknown ops).
pub fn xa_be_leaf_rw_effect_op_p(op: Val) -> Val {
    (!al_truthy(&(xa_be_leaf_rw_pure_op_p(op))))
}

/// True when ins is a pure instruction R10 may delete once dead (never an effect-traced op or a trap).
pub fn xa_be_leaf_rw_pure_p(ins: Val) -> Val {
    xa_be_leaf_rw_pure_op_p(xa_be_leaf_rw_op(ins))
}

/// (R10) Delete the pure instruction defining nm when none of its destinations has a remaining use (O(1) `defm`/`uc`
/// lookup plus O(I) instruction-list prefix rebuild via `del-def`). Preserves live values, CFG edges, and dominance
/// (`an` stays valid); cached `tch` stays a conservative over-approximation (deleting a dead pure non-PRE `h.const` can
/// leave a stale positive bit that only declines a subsequent R8 until round reset/invalidation, never falsely allows one).
pub fn xa_be_leaf_rw_r10(ref_: Val, nm: Val) -> Val {
    let ins = xa_be_leaf_rw_dinst(ref_, nm);
    if (ins.is_none() ||
        (!al_truthy(&(xa_be_leaf_rw_pure_p(ins)))) ||
        (!(al_truthy(&(xa_be_leaf_rw_all_dead_p(ref_, xa_be_x64_leaf_names(xa_air_inst_dsts(ins), None))))))) {
        sym("fail")
    } else {
        xa_be_leaf_rw_del_def(ref_, nm, sym("r10"))
    }
}

pub fn xa_be_leaf_rw_all_dead_p(ref_: Val, ns: Val) -> Val {
    if ns.is_none() {
        true
    } else if (xa_be_leaf_rw_nuses(ref_, head(ns)) == 0) {
        xa_be_leaf_rw_all_dead_p(ref_, tail(ns))
    } else {
        None
    }
}

/// (R10p) Prune unused parameter j of non-entry block bn together with the matching argument of EVERY incoming CFG
/// reference, touching only predecessor blocks in `preds[bn]` (work scales with target parameter width plus the total
/// inspected predecessor terminator and operand size, including multi-arm switches, not the whole CFG). Preserves
/// live values, CFG edges, dominance, and conservative `an`/`tch`.
/// (R10s) Substitute and remove all block parameters of non-entry block `bn` when it has exactly one incoming edge
/// `(pbn slot args)` with `pbn != bn` (so `pbn` strictly dominates `bn` and every `args[j]` dominates all uses of `ps[j]`).
pub fn xa_be_leaf_rw_r10s(ref_: Val, bn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let ps = (if al_truthy(&(b)) { xa_be_leaf_rb_params(b) } else { None });
    let rs = if (al_truthy(&(ps)) && (!(bn == head(ref_.get("order"))))) {
        xa_be_leaf_rw_refs_to(ref_, bn)
    } else {
        None
    };
    if (!(pairp(rs) &&
        tail(rs).is_none() &&
        (!(nth(0, head(rs)) == bn)) &&
        (xa_list_len(nth(2, head(rs))) == xa_list_len(ps)))) {
        sym("fail")
    } else {
        let pbn = nth(0, head(rs));
        let as_ = nth(2, head(rs));
        let r1 = xa_be_leaf_rw_r10s_subst(ref_, ps, as_);
        let r2 = xa_be_leaf_rw_r10s_drop(r1, pbn, bn, al_wrap((xa_list_len(ps) - 1)));
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, vec![sym("r10s"), bn]))
    }
}

pub fn xa_be_leaf_rw_r10s_subst(ref_: Val, ps: Val, as_: Val) -> Val {
    if (ps.is_none() || as_.is_none()) {
        ref_
    } else {
        xa_be_leaf_rw_r10s_subst(xa_be_leaf_rw_subst(ref_, xa_air_v_param_name(head(ps)), head(as_)), tail(ps), tail(as_))
    }
}

pub fn xa_be_leaf_rw_r10s_drop(ref_: Val, pbn: Val, bn: Val, j: Val) -> Val {
    if (j < 0) {
        ref_
    } else {
        let b = xa_be_leaf_rw_blk(ref_, bn);
        xa_be_leaf_rw_r10s_drop(xa_be_leaf_rw_drop_arg_refs(xa_be_leaf_rw_put_blk(ref_, xa_be_leaf_rb_mk(bn, xa_be_leaf_rw_drop_nth(xa_be_leaf_rb_params(b), j), xa_be_leaf_rb_insts(b), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))), vec![pbn], bn, j), pbn, bn, al_wrap((j - 1)))
    }
}

pub fn xa_be_leaf_rw_r10p(ref_: Val, bn: Val, j: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    let ps = (if al_truthy(&(b)) { xa_be_leaf_rb_params(b) } else { None });
    let pn = if (al_truthy(&(ps)) && (j < xa_list_len(ps))) {
        xa_air_v_param_name(nth(j, ps))
    } else {
        None
    };
    if (pn.is_none() || (bn == head(ref_.get("order"))) || (!(xa_be_leaf_rw_nuses(ref_, pn) == 0))) {
        sym("fail")
    } else {
        let pr = ref_.get("preds");
        let pns = (if pr.contains_key(bn) { map_keys(pr.get(bn)) } else { None });
        xa_be_leaf_rw_log(xa_be_leaf_rw_drop_arg_refs(xa_be_leaf_rw_put_blk(ref_, xa_be_leaf_rb_mk(bn, xa_be_leaf_rw_drop_nth(ps, j), xa_be_leaf_rb_insts(b), xa_be_leaf_rb_term(b), xa_be_leaf_rb_attrs(b))), pns, bn, j), vec![sym("r10p"), bn, pn])
    }
}

pub fn xa_be_leaf_rw_drop_nth(xs: Val, j: Val) -> Val {
    xa_be_leaf_rw_drop_nth_acc(xs, j, None)
}

pub fn xa_be_leaf_rw_drop_nth_acc(xs: Val, j: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else if (j == 0) {
        xa_rev_prepend(acc, tail(xs))
    } else {
        xa_be_leaf_rw_drop_nth_acc(tail(xs), al_wrap((j - 1)), cons(head(xs), acc))
    }
}

pub fn xa_be_leaf_rw_drop_arg_refs(ref_: Val, names: Val, bn: Val, j: Val) -> Val {
    if names.is_none() {
        ref_
    } else {
        let tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref_, head(names)));
        xa_be_leaf_rw_drop_arg_refs(xa_be_leaf_rw_set_term(ref_, head(names), xa_air_mk_term(
            xa_air_term_op(tm),
            xa_be_leaf_rw_drop_arg_ops(xa_air_term_args(tm), bn, j),
            xa_air_term_src(tm),
            xa_air_term_attrs(tm)
        )), tail(names), bn, j)
    }
}

pub fn xa_be_leaf_rw_drop_arg_ops(os: Val, bn: Val, j: Val) -> Val {
    xa_be_leaf_rw_drop_arg_acc(os, bn, j, None)
}

pub fn xa_be_leaf_rw_drop_arg_acc(os: Val, bn: Val, j: Val, acc: Val) -> Val {
    if os.is_none() {
        reverse(acc)
    } else if (pairp(head(os)) && al_eq(head(head(os)), sym("blk-ref")) && (nth(1, head(os)) == bn)) {
        xa_be_leaf_rw_drop_arg_acc(tail(os), bn, j, cons(vec![sym("blk-ref"), bn, xa_be_leaf_rw_drop_nth(nth(2, head(os)), j)], acc))
    } else if (pairp(head(os)) &&
        al_eq(head(head(os)), sym("sw-arm")) &&
        pairp(nth(2, head(os))) &&
        (nth(1, nth(2, head(os))) == bn)) {
        xa_be_leaf_rw_drop_arg_acc(tail(os), bn, j, cons(
            vec![
                sym("sw-arm"),
                nth(1, head(os)),
                vec![sym("blk-ref"), bn, xa_be_leaf_rw_drop_nth(nth(2, nth(2, head(os))), j)]
            ],
            acc
        ))
    } else {
        xa_be_leaf_rw_drop_arg_acc(tail(os), bn, j, cons(head(os), acc))
    }
}

/// (R10m) Merge non-cold single-predecessor jump successor `tgt` into non-cold block `pn` when `pn` ends in
/// `(jump tgt args)` (all block-arg values are `var`s so R6/R9 operand forms stay intact, `tgt != pn`, `tgt != entry`,
/// `tgt` is non-cold and not a `trap` block, and `tgt`'s sole incoming CFG reference is `pn` slot 0). Eliminates
/// trivial straight-line jump chains left behind by folded fixnum/FFI/sandbox guards before the post-unbox block cap.
pub fn xa_be_leaf_rw_r10m(ref_: Val, pn: Val) -> Val {
    let pb = xa_be_leaf_rw_blk(ref_, pn);
    let ta = if (al_truthy(&(pb)) &&
            (!al_truthy(&(xa_be_leaf_rw_cold_p(pb)))) &&
            (xa_be_leaf_rw_top(pb) == "jump")) {
        xa_air_term_args(xa_be_leaf_rb_term(pb))
    } else {
        None
    };
    let bref = if (pairp(ta) && pairp(head(ta)) && al_eq(head(head(ta)), sym("blk-ref"))) {
        head(ta)
    } else {
        None
    };
    let tgt = (if al_truthy(&(bref)) { nth(1, bref) } else { None });
    let jargs = (if al_truthy(&(bref)) { nth(2, bref) } else { None });
    let tb = if (al_truthy(&(tgt)) && (!(tgt == pn)) && (!(tgt == head(ref_.get("order"))))) {
        xa_be_leaf_rw_blk(ref_, tgt)
    } else {
        None
    };
    let rs = (if al_truthy(&(tb)) { xa_be_leaf_rw_refs_to(ref_, tgt) } else { None });
    let tps = (if al_truthy(&(tb)) { xa_be_leaf_rb_params(tb) } else { None });
    let cv = ref_.get("conv");
    if (!(al_truthy(&(tb)) &&
        (!al_truthy(&(xa_be_leaf_rw_cold_p(tb)))) &&
        (!(xa_be_leaf_rw_top(tb) == "trap")) &&
        (!(mapp(cv) && (cv.contains_key(pn) || cv.contains_key(tgt)))) &&
        pairp(rs) &&
        tail(rs).is_none() &&
        (nth(0, head(rs)) == pn) &&
        (nth(1, head(rs)) == 0) &&
        (xa_list_len(tps) == xa_list_len(jargs)) &&
        al_truthy(&(xa_be_leaf_rw_all_vars_p(jargs))) &&
        (!(al_truthy(&(xa_be_leaf_rw_names_any_p(jargs, xa_be_x64_leaf_names(tps, None)))))))) {
        sym("fail")
    } else {
        let r1 = xa_be_leaf_rw_r10m_subst(ref_, tps, jargs);
        if al_eq(r1, sym("fail")) {
            sym("fail")
        } else {
            let pb1 = xa_be_leaf_rw_blk(r1, pn);
            let tb1 = xa_be_leaf_rw_blk(r1, tgt);
            let mb = xa_be_leaf_rb_mk(pn, xa_be_leaf_rb_params(pb1), xa_append_fast(xa_be_leaf_rb_insts(pb1), xa_be_leaf_rb_insts(tb1)), xa_be_leaf_rb_term(tb1), xa_be_leaf_rb_attrs(pb1));
            let r2 = map_put(xa_be_leaf_rw_put_blk(xa_be_leaf_rw_del_blk(r1, tgt), mb), "order", xa_be_leaf_rw_list_rm(r1.get("order"), tgt));
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(r2, vec![sym("r10m"), pn, tgt]))
        }
    }
}

/// True when every operand in os is a `(var nm)`.
pub fn xa_be_leaf_rw_all_vars_p(os: Val) -> Val {
    if os.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_vname(head(os)))) {
        xa_be_leaf_rw_all_vars_p(tail(os))
    } else {
        None
    }
}

/// Substitute merged block parameters `tps` with their single-edge `var` arguments `jargs`, propagating `vb`/`rp`.
pub fn xa_be_leaf_rw_r10m_subst(ref_: Val, tps: Val, jargs: Val) -> Val {
    if tps.is_none() {
        ref_
    } else {
        let pnm = head(head(tps));
        let anm = xa_be_leaf_rw_vname(head(jargs));
        let rp = ref_.get("rp");
        let vb = (if ref_.get("vb").is_none() { HashMap::new() } else { ref_.get("vb") });
        let prp = (if (al_truthy(&(rp)) && rp.contains_key(pnm)) { rp.get(pnm) } else { None });
        let arp = (if (al_truthy(&(rp)) && rp.contains_key(anm)) { rp.get(anm) } else { None });
        if (al_truthy(&(prp)) && al_truthy(&(arp)) && (!(al_eq(prp, arp)))) {
            sym("fail")
        } else {
            let r1 = xa_be_leaf_rw_subst(ref_, pnm, head(jargs));
            let r2 = if (al_truthy(&(prp)) && arp.is_none()) {
                map_put(r1, "rp", map_put(r1.get("rp"), anm, prp))
            } else {
                r1
            };
            let r3 = (if vb.contains_key(pnm) { map_put(r2, "vb", map_put(vb, anm, true)) } else { r2 });
            xa_be_leaf_rw_r10m_subst(r3, tail(tps), tail(jargs))
        }
    }
}

/// R8 footprint (Theorem 2 dead cold-boxing, Sol R1 A3, Sol R2-M1; Sections 3.4-3.5), checked over the WHOLE block:
/// only PRE_OPS instructions and dead boxing (a fresh `l.alloc`, an `l.store` whose DESTINATION operand is such a box and
/// whose type, offset and value operands name no box, an `l.tag` of a box) precede the single slow `call.rt`, which MUST
/// be the block's LAST instruction, immediately before its `ret` / `jump` / `br` / `trap` terminator: no instruction,
/// not even a pure one, follows the call. A block without a call must end in `trap`. Every box and tagged box stays
/// private: read only by instructions of the block (its stores as their destination, its tag, the terminal call), never
/// by a terminator or another block. Returns t or nil.
pub fn xa_be_leaf_rw_r8_body_ok_p(ref_: Val, b: Val) -> Val {
    let r = xa_be_leaf_rw_r8_scan(xa_be_leaf_rb_insts(b), None, None, None);
    if (!(al_eq(r, sym("fail")))) {
        if al_truthy(&(if al_truthy(&(nth(0, r))) {
                xa_be_x64_leaf_in_p(xa_be_leaf_rw_top(b), vec!["ret", "jump", "br", "trap"])
            } else {
                (xa_be_leaf_rw_top(b) == "trap")
            })) {
            xa_be_leaf_rw_r8_private_p(ref_, xa_be_leaf_rb_name(b), xa_append_fast(nth(1, r), nth(2, r)))
        } else {
            None
        }
    } else {
        None
    }
}

/// Scan state `(call-p boxes tags)` after instructions is, or 'fail (a second call, or any instruction after the call).
pub fn xa_be_leaf_rw_r8_scan(is: Val, call_p: Val, boxes: Val, tags: Val) -> Val {
    if is.is_none() {
        vec![call_p, boxes, tags]
    } else {
        let i = head(is);
        let op = xa_be_leaf_rw_op(i);
        let as_ = xa_air_inst_args(i);
        let bt = xa_append_fast(boxes, tags);
        if al_truthy(&(call_p)) {
            sym("fail")
        } else if (op == "call.rt") {
            xa_be_leaf_rw_r8_scan(tail(is), true, boxes, tags)
        } else if al_truthy(&(xa_be_leaf_rw_pre_inst_p(i))) {
            if al_truthy(&(xa_be_leaf_rw_names_any_p(as_, bt))) {
                sym("fail")
            } else {
                xa_be_leaf_rw_r8_scan(tail(is), None, boxes, tags)
            }
        } else if ((op == "l.alloc") &&
            (!(al_truthy(&(xa_be_leaf_rw_names_any_p(as_, bt))))) &&
            al_truthy(&(xa_be_leaf_rw_d0(i)))) {
            xa_be_leaf_rw_r8_scan(tail(is), None, cons(xa_be_leaf_rw_d0(i), boxes), tags)
        } else if ((op == "l.store") &&
            (xa_list_len(as_) == 4) &&
            al_truthy(&(xa_be_leaf_rw_vname(nth(1, as_)))) &&
            al_truthy(&(member(xa_be_leaf_rw_vname(nth(1, as_)), boxes))) &&
            (!(al_truthy(&(xa_be_leaf_rw_names_any_p(vec![nth(0, as_), nth(2, as_), nth(3, as_)], bt)))))) {
            xa_be_leaf_rw_r8_scan(tail(is), None, boxes, tags)
        } else if ((op == "l.tag") &&
            (xa_list_len(as_) == 2) &&
            al_truthy(&(xa_be_leaf_rw_vname(head(as_)))) &&
            al_truthy(&(member(xa_be_leaf_rw_vname(head(as_)), boxes))) &&
            (!(al_truthy(&(xa_be_leaf_rw_names_any_p(tail(as_), bt))))) &&
            al_truthy(&(xa_be_leaf_rw_d0(i)))) {
            xa_be_leaf_rw_r8_scan(tail(is), None, boxes, cons(xa_be_leaf_rw_d0(i), tags))
        } else {
            sym("fail")
        }
    }
}

/// True when some operand of os reads a name of ns.
pub fn xa_be_leaf_rw_names_any_p(os: Val, ns: Val) -> Val {
    if ns.is_none() {
        None
    } else if (xa_be_leaf_rw_count_ops(os, head(ns), 0) > 0) {
        true
    } else {
        xa_be_leaf_rw_names_any_p(os, tail(ns))
    }
}

/// True when every read of every name of ns is an instruction of block bn (no terminator, no other block).
pub fn xa_be_leaf_rw_r8_private_p(ref_: Val, bn: Val, ns: Val) -> Val {
    if ns.is_none() {
        true
    } else if al_truthy(&(xa_be_leaf_rw_r8_sites_in_p(xa_be_leaf_rw_sites(ref_, head(ns)), bn))) {
        xa_be_leaf_rw_r8_private_p(ref_, bn, tail(ns))
    } else {
        None
    }
}

pub fn xa_be_leaf_rw_r8_sites_in_p(ss: Val, bn: Val) -> Val {
    if ss.is_none() {
        true
    } else if ((nth(0, head(ss)) == bn) && al_eq(nth(1, head(ss)), sym("inst"))) {
        xa_be_leaf_rw_r8_sites_in_p(tail(ss), bn)
    } else {
        None
    }
}

/// (R8) Rewrite the reachable `("cold")` or trap block bn with `touched-effect[bn] == false` (strictly inside PRE)
/// from its entry to the single terminator `(trap "leaf_bail")`, dropping dead boxing (pruning unreachable blocks via
/// a CFG walk on success). Checks body shape FIRST before computing/reading conservative cached `tch`. Within a round,
/// keeps `an` and over-approximating `tch`, marking `"tch-stale"` when `bn` had outgoing edges so any later `R8` in the
/// same round hitting a positive `tch` entry refreshes `tch` once (reusing cached `an`, zero extra `iv-analyze`).
pub fn xa_be_leaf_rw_r8(ref_: Val, bn: Val) -> Val {
    let b = xa_be_leaf_rw_blk(ref_, bn);
    if (b.is_none() ||
        al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))) ||
        (!(al_truthy(&(xa_be_leaf_rw_cold_p(b))) || (xa_be_leaf_rw_top(b) == "trap"))) ||
        (!(al_truthy(&(xa_be_leaf_rw_r8_body_ok_p(ref_, b)))))) {
        sym("fail")
    } else {
        let rt0 = xa_be_leaf_rw_touched_res(ref_);
        let rt = if (tail(rt0).contains_key(bn) && al_truthy(&(head(rt0).get("tch-stale")))) {
            xa_be_leaf_rw_touched_res(map_put(map_put(head(rt0), "tch", None), "tch-stale", None))
        } else {
            rt0
        };
        let ref1 = head(rt);
        let tch = tail(rt);
        if tch.contains_key(bn) {
            sym("fail")
        } else {
            let had_out = pairp(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)));
            let r2 = xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_put_blk(ref1, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), None, xa_be_leaf_rw_bail_term(), xa_be_leaf_rb_attrs(b))), vec![sym("r8"), bn]));
            if al_truthy(&(had_out)) {
                map_put(r2, "tch-stale", true)
            } else {
                r2
            }
        }
    }
}

/// True when ref has at least one reachable block ending in `ret`.
pub fn xa_be_leaf_rw_has_ret_p(ref_: Val) -> Val {
    xa_be_leaf_rw_has_ret_ns(ref_, ref_.get("order"))
}

pub fn xa_be_leaf_rw_has_ret_ns(ref_: Val, ns: Val) -> Val {
    if ns.is_none() {
        None
    } else if (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref_, head(ns))) == "ret") {
        true
    } else {
        xa_be_leaf_rw_has_ret_ns(ref_, tail(ns))
    }
}

/// True when block b contains at least one instruction not admitted by `xa-be-leaf-ub-inst-ok-p` or ends in a non-bail trap.
pub fn xa_be_leaf_rw_has_irred_p(ref_: Val, b: Val) -> Val {
    if ((xa_be_leaf_rw_top(b) == "trap") &&
            (!al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))))) {
        true
    } else {
        xa_be_leaf_rw_any_irred_is(ref_, xa_be_leaf_rb_insts(b))
    }
}

pub fn xa_be_leaf_rw_any_irred_is(ref_: Val, is: Val) -> Val {
    if is.is_none() {
        None
    } else if al_truthy(&({
        let i = head(is);
        let a0 = (if (xa_be_leaf_rw_op(i) == "h.const") { xa_be_leaf_rw_arg(i, 0) } else { None });
        (
            (!(al_truthy(&(xa_be_leaf_ub_inst_ok_p(ref_, i))))) &&
            (!(pairp(a0) && (al_eq(head(a0), sym("imm-nil")) || al_eq(head(a0), sym("imm-t")))))
        )
    })) {
        true
    } else {
        xa_be_leaf_rw_any_irred_is(ref_, tail(is))
    }
}

/// (R8nc) Late Theorem-2 bailout of a non-entry (possibly non-cold) block bn strictly inside PRE (`touched-effect[bn] == false`):
/// replaces the whole block from its entry by `(trap "leaf_bail")` (zero instructions of bn execute before bailout), prunes
/// unreachable blocks, and requires at least one `ret` block to remain reachable so no degenerate all-bailout leaf is ever emitted.
pub fn xa_be_leaf_rw_r8nc(ref_: Val, bn: Val) -> Val {
    let ord = ref_.get("order");
    let b = (if (pairp(ord) && (!(bn == head(ord)))) { xa_be_leaf_rw_blk(ref_, bn) } else { None });
    if (b.is_none() || al_truthy(&(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))))) {
        sym("fail")
    } else {
        let rt0 = xa_be_leaf_rw_touched_res(ref_);
        let rt = if (tail(rt0).contains_key(bn) && al_truthy(&(head(rt0).get("tch-stale")))) {
            xa_be_leaf_rw_touched_res(map_put(map_put(head(rt0), "tch", None), "tch-stale", None))
        } else {
            rt0
        };
        let ref1 = head(rt);
        let tch = tail(rt);
        if tch.contains_key(bn) {
            sym("fail")
        } else {
            let had_out = pairp(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(b)));
            let r2 = xa_be_leaf_rw_prune(xa_be_leaf_rw_log(xa_be_leaf_rw_put_blk(ref1, xa_be_leaf_rb_mk(bn, xa_be_leaf_rb_params(b), None, xa_be_leaf_rw_bail_term(), xa_be_leaf_rb_attrs(b))), vec![sym("r8"), bn]));
            if (!al_truthy(&(xa_be_leaf_rw_has_ret_p(r2)))) {
                sym("fail")
            } else if al_truthy(&(had_out)) {
                map_put(r2, "tch-stale", true)
            } else {
                r2
            }
        }
    }
}

