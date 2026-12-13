// [Alien pure view (rust) | 253 fns, 0 structs | 0 effectful]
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

/// Single-pass `let` binding splitter for `xa-air-l-cw-ev-form`: returns `(names . rhss)` or `'bad` on malformed binding.
pub fn xa_air_l_cw_let_split(bs: Val, nacc: Val, racc: Val) -> Val {
    if bs.is_none() {
        cons(reverse(nacc), reverse(racc))
    } else if (!pairp(bs)) {
        sym("bad")
    } else {
        let p = xa_air_l_let_bind_name(head(bs));
        if p.is_none() {
            sym("bad")
        } else {
            xa_air_l_cw_let_split(tail(bs), cons(head(p), nacc), cons(nth(1, p), racc))
        }
    }
}

/// Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`) against symbol-keyed local scope `vm`.
pub fn xa_air_l_cw_cond_default_p(tst: Val, vm: Val, fn_sigs: Val) -> Val {
    if al_eq(tst, true) {
        ((!vm.contains_key(true)) && (!(al_truthy(&(xa_sb_has_p("t", fn_sigs))))))
    } else if al_eq(tst, sym("else")) {
        ((!vm.contains_key(sym("else"))) && (!(al_truthy(&(xa_sb_has_p("else", fn_sigs))))))
    } else if al_eq(tst, sym("otherwise")) {
        ((!vm.contains_key(sym("otherwise"))) && (!(al_truthy(&(xa_sb_has_p("otherwise", fn_sigs))))))
    } else {
        None
    }
}

/// Filter caller list `ks` to names present in `dm` so non-`dm` callers recorded by `xa-air-l-cwh-walk-ext` never enter `xa-air-l-cw-fix-loop`.
// local
fn xa_air_l_cwh_only_dm(ks: Val, dm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_l_cwh_only_dm(tail(ks), dm, (if al_truthy(&(xa_sb_has_p(head(ks), dm))) { cons(head(ks), acc) } else { acc }))
    }
}

/// Worklist fixpoint body of `xa-air-l-cw-fix` after optional initial queue ordering.
pub fn xa_air_l_cw_fix_loop(q: Val, qs: Val, dm: Val, ctx: Val, fuel: Val, logs: Val) -> Val {
    if q.is_none() {
        cons(ctx, logs)
    } else if (fuel <= 0) {
        cons(xa_air_l_cw_ctx_set(ctx, 4, xa_air_l_cw_none_kinds(map_keys(ctx[4]), ctx[4])), None)
    } else {
        let nm = head(q);
        let qs1 = map_del(qs, nm);
        let de = xa_sb_get_val(nm, dm);
        if de.is_none() {
            xa_air_l_cw_fix_loop(tail(q), qs1, dm, ctx, fuel, logs)
        } else {
            let r = xa_air_l_cw_walk_def_sq(
                head(de),
                tail(de),
                xa_air_l_cw_ctx_set(xa_air_l_cw_ctx_set(ctx, 6, nm), 7, vec![sym("log")])
            );
            let ctx1 = xa_air_l_cw_ctx_set(tail(r), 7, None);
            let nlogs = xa_sb_put(nm, cons(head(r), reverse(tail(tail(r)[7]))), logs);
            let old = xa_sb_get_val(nm, ctx1[4]);
            let nk = xa_air_l_cw_join(old, head(r));
            if (nk == old) {
                xa_air_l_cw_fix_loop(tail(q), qs1, dm, ctx1, al_wrap((fuel - 1)), nlogs)
            } else {
                let ctx2 = xa_air_l_cw_ctx_set(ctx1, 4, xa_sb_put(nm, nk, ctx1[4]));
                let cs = xa_sb_get_val(nm, ctx2[5]);
                let ks = (if cs.is_none() { None } else { xa_air_l_cwh_only_dm(map_keys(cs), dm, None) });
                let eq1 = xa_air_l_cw_enqueue(
                    if (al_truthy(&(xa_sb_has_p(nm, cs))) &&
                            (!al_truthy(&(xa_air_l_cw_mv_p(nk)))) &&
                            al_truthy(&(xa_air_l_cw_tail_self_p(nm, nth(4, head(de)))))) {
                        xa_air_l_cw_drop_name(ks, nm, None)
                    } else {
                        ks
                    },
                    tail(q),
                    qs1
                );
                xa_air_l_cw_fix_loop(head(eq1), tail(eq1), dm, ctx2, al_wrap((fuel - 1)), nlogs)
            }
        }
    }
}

/// Collect uniquely-named non-`dm` definitions (e.g. return-guarded defs) into `(ext-dm . ext-ord)` so `xa-air-l-cwh-solve-fast`
/// caches their call/escape event logs and `dm`-callee edges, avoiding repeated full AST walks across `iter-inc` rounds.
// local
// !unique: em: !map, dups: !map
fn xa_air_l_cwh_ext_defs(defs: Val, sqs: Val, dm: Val, em: HashMap<Val, Val>, dups: HashMap<Val, Val>, ord: Val) -> Val {
    if defs.is_none() {
        cons(em, reverse(ord))
    } else {
        let d = head(defs);
        let sq = head(sqs);
        let nm = nth(0, d);
        if ((!stringp(nm)) || al_truthy(&(xa_sb_has_p(nm, dm))) || dups.contains_key(nm)) {
            xa_air_l_cwh_ext_defs(tail(defs), tail(sqs), dm, em, dups, ord)
        } else if em.contains_key(nm) {
            xa_air_l_cwh_ext_defs(tail(defs), tail(sqs), dm, map_del(em, nm), map_put(dups, nm, true), ord)
        } else {
            xa_air_l_cwh_ext_defs(tail(defs), tail(sqs), dm, map_put(em, nm, cons(d, sq)), dups, cons(nm, ord))
        }
    }
}

/// Walk non-`dm` definitions `names` once with logging enabled (`cur-fn` set when `rec-callers` is true so `dm` callees
/// record their non-`dm` callers), returning `(ctx . ext-logs)`.
// local
fn xa_air_l_cwh_walk_ext(names: Val, ext_dm: Val, ctx: Val, ext_logs: Val, rec_callers: Val) -> Val {
    if names.is_none() {
        cons(ctx, ext_logs)
    } else {
        let nm = head(names);
        let de = xa_sb_get_val(nm, ext_dm);
        if de.is_none() {
            xa_air_l_cwh_walk_ext(tail(names), ext_dm, ctx, ext_logs, rec_callers)
        } else {
            let c0 = xa_air_l_cw_ctx_set(
                xa_air_l_cw_ctx_set(ctx, 6, (if al_truthy(&(rec_callers)) { nm } else { None })),
                7,
                vec![sym("log")]
            );
            let r = xa_air_l_cw_walk_def_sq(head(de), tail(de), c0);
            let ctx1 = xa_air_l_cw_ctx_set(xa_air_l_cw_ctx_set(tail(r), 7, None), 6, None);
            let nlogs = xa_sb_put(nm, cons(head(r), reverse(tail(tail(r)[7]))), ext_logs);
            xa_air_l_cwh_walk_ext(tail(names), ext_dm, ctx1, nlogs, rec_callers)
        }
    }
}

/// Replay cached event logs from both `logs` (`dm`) and `ext-logs` (`ext-dm`) in exact definition order, falling back to
/// `xa-air-l-cw-walk-def-sq` only for uncached or duplicate-named definitions.
// local
fn xa_air_l_cw_scan_logged2(defs: Val, sqs: Val, dm: Val, ext_dm: Val, logs: Val, ext_logs: Val, ctx: Val, bks: Val) -> Val {
    if defs.is_none() {
        cons(ctx, bks)
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let lg = (if stringp(nm) { xa_sb_get_val(nm, logs) } else { None });
        let de = (if lg.is_none() { None } else { xa_sb_get_val(nm, dm) });
        let elg = (if (pairp(de) && al_eq(head(de), d)) { None } else { (if stringp(nm) { xa_sb_get_val(nm, ext_logs) } else { None }) });
        let ede = (if elg.is_none() { None } else { xa_sb_get_val(nm, ext_dm) });
        let r = (if (pairp(de) && al_eq(head(de), d)) { cons(head(lg), xa_air_l_cw_replay(tail(lg), ctx)) } else { (if (pairp(ede) && al_eq(head(ede), d)) { cons(head(elg), xa_air_l_cw_replay(tail(elg), ctx)) } else { xa_air_l_cw_walk_def_sq(d, head(sqs), ctx) }) });
        xa_air_l_cw_scan_logged2(tail(defs), tail(sqs), dm, ext_dm, logs, ext_logs, tail(r), (if stringp(nm) { xa_sb_put(nm, head(r), bks) } else { bks }))
    }
}

/// Backward BFS over `callers0` restricted to `dm` from `hyps` keys, returning `(aff-list . aff-set)`.
// local
// !unique: seen: !map
fn xa_air_l_cwh_aff_bfs(wl: Val, q: Val, callers: Val, dm: Val, seen: HashMap<Val, Val>, acc: Val) -> Val {
    if wl.is_none() {
        if q.is_none() {
            cons(acc, seen)
        } else {
            xa_air_l_cwh_aff_bfs(reverse(q), None, callers, dm, seen, acc)
        }
    } else {
        let cs = xa_sb_get_val(head(wl), callers);
        let ks = (if cs.is_none() { None } else { map_keys(cs) });
        xa_air_l_cwh_aff_bfs_add(ks, tail(wl), q, callers, dm, seen, acc)
    }
}

/// Enqueue unseen `dm` callers `ks` onto the backward BFS frontier.
// local
// !unique: seen: !map
fn xa_air_l_cwh_aff_bfs_add(ks: Val, wl: Val, q: Val, callers: Val, dm: Val, seen: HashMap<Val, Val>, acc: Val) -> Val {
    if ks.is_none() {
        xa_air_l_cwh_aff_bfs(wl, q, callers, dm, seen, acc)
    } else {
        let c = head(ks);
        if (al_truthy(&(xa_sb_has_p(c, dm))) && (!seen.contains_key(c))) {
            xa_air_l_cwh_aff_bfs_add(tail(ks), wl, cons(c, q), callers, dm, map_put(seen, c, true), cons(c, acc))
        } else {
            xa_air_l_cwh_aff_bfs_add(tail(ks), wl, q, callers, dm, seen, acc)
        }
    }
}

/// Seed backward BFS with hypothesis targets in `dm`.
// local
// !unique: seen: !map
fn xa_air_l_cwh_aff_seed(ks: Val, callers: Val, dm: Val, wl: Val, seen: HashMap<Val, Val>) -> Val {
    if ks.is_none() {
        xa_air_l_cwh_aff_bfs(wl, None, callers, dm, seen, wl)
    } else {
        let nm = head(ks);
        if (al_truthy(&(xa_sb_has_p(nm, dm))) && (!seen.contains_key(nm))) {
            xa_air_l_cwh_aff_seed(tail(ks), callers, dm, cons(nm, wl), map_put(seen, nm, true))
        } else {
            xa_air_l_cwh_aff_seed(tail(ks), callers, dm, wl, seen)
        }
    }
}

/// Reset return kinds of affected `dm` names `xs` to `'bot`.
// local
fn xa_air_l_cwh_reset_rk(xs: Val, rk: Val) -> Val {
    if xs.is_none() {
        rk
    } else {
        xa_air_l_cwh_reset_rk(tail(xs), xa_sb_put(head(xs), sym("bot"), rk))
    }
}

/// Mark every `ext-dm` name in `ks` inside `dirty` and prepend unseen ones to `ord`.
// local
fn xa_air_l_cwh_mark_ext(ks: Val, ext_dm: Val, dirty: Val, ord: Val) -> Val {
    if ks.is_none() {
        cons(dirty, ord)
    } else {
        let nm = head(ks);
        if (al_truthy(&(xa_sb_has_p(nm, ext_dm))) && (!dirty.contains_key(nm))) {
            xa_air_l_cwh_mark_ext(tail(ks), ext_dm, map_put(dirty, nm, true), cons(nm, ord))
        } else {
            xa_air_l_cwh_mark_ext(tail(ks), ext_dm, dirty, ord)
        }
    }
}

/// Mark every `ext-dm` direct caller of an `aff` function whose inferred return kind changed between `rk0` and `rk1`.
// local
fn xa_air_l_cwh_dirty_ext_callers(aff: Val, rk0: Val, rk1: Val, callers0: Val, ext_dm: Val, dirty: Val, ord: Val) -> Val {
    if aff.is_none() {
        ord
    } else {
        let nm = head(aff);
        if (xa_sb_get_val(nm, rk1) == xa_sb_get_val(nm, rk0)) {
            xa_air_l_cwh_dirty_ext_callers(tail(aff), rk0, rk1, callers0, ext_dm, dirty, ord)
        } else {
            let cs = xa_sb_get_val(nm, callers0);
            let r = if cs.is_none() {
                cons(dirty, ord)
            } else {
                xa_air_l_cwh_mark_ext(map_keys(cs), ext_dm, dirty, ord)
            };
            xa_air_l_cwh_dirty_ext_callers(tail(aff), rk0, rk1, callers0, ext_dm, head(r), tail(r))
        }
    }
}

/// Base closed-world walk caching both `dm` logs and non-`dm` (`ext-dm`) logs + callers for incremental rounds.
// local
fn xa_air_l_cwh_pass_raw(defs: Val, sqs: Val, ir: Val, ext: Val, cands: Val, fn_sigs: Val, elig: Val) -> Val {
    let dm = head(ir);
    let names = tail(ir);
    let ext_dm = head(ext);
    let ext_ord = tail(ext);
    let bottoms = xa_air_l_cw_bot_kinds(names, HashMap::new());
    let eh = cons(elig, HashMap::new());
    let ctx0 = vec![
        cands,
        fn_sigs,
        HashMap::new(),
        HashMap::new(),
        bottoms,
        HashMap::new(),
        None,
        None,
        HashMap::new(),
        HashMap::new(),
        eh,
        HashMap::new(),
        HashMap::new()
    ];
    let fx = xa_air_l_cw_fix(
        names,
        bottoms,
        dm,
        ctx0,
        al_wrap((al_wrap((8 * xa_list_len(names))) + 64)),
        HashMap::new()
    );
    let ctx1 = head(fx);
    let logs0 = tail(fx);
    if logs0.is_none() {
        let sctx = vec![
            cands,
            fn_sigs,
            xa_air_l_cw_init_proofs(map_keys(cands), cands, HashMap::new()),
            HashMap::new(),
            ctx1[4],
            HashMap::new(),
            None,
            None,
            ctx1[8],
            ctx1[9],
            eh,
            HashMap::new(),
            HashMap::new()
        ];
        let sr = xa_air_l_cw_scan_defs(defs, sqs, sctx, HashMap::new());
        vec![sr, ctx1, None, None]
    } else {
        let er = xa_air_l_cwh_walk_ext(ext_ord, ext_dm, ctx1, HashMap::new(), true);
        let ctx2 = head(er);
        let ext_logs0 = tail(er);
        let sctx = vec![
            cands,
            fn_sigs,
            xa_air_l_cw_init_proofs(map_keys(cands), cands, HashMap::new()),
            HashMap::new(),
            ctx2[4],
            HashMap::new(),
            None,
            None,
            ctx2[8],
            ctx2[9],
            eh,
            HashMap::new(),
            HashMap::new()
        ];
        let sr = xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs0, ext_logs0, sctx, HashMap::new());
        vec![sr, ctx2, logs0, ext_logs0]
    }
}

/// Incremental closed-world walk under `hyps`: re-walks only affected `dm` defs and dirty `ext-dm` defs (those in `hyps`
/// or directly calling a `dm` function whose return kind changed), replaying all other cached logs in exact `defs` order.
// local
fn xa_air_l_cwh_pass_inc(defs: Val, sqs: Val, ir: Val, ext: Val, cands: Val, fn_sigs: Val, elig: Val, hyps: Val, base: Val) -> Val {
    let logs0 = nth(2, base);
    if logs0.is_none() {
        xa_cwh_pass(defs, sqs, ir, cands, fn_sigs, elig, hyps)
    } else {
        let dm = head(ir);
        let names = tail(ir);
        let ext_dm = head(ext);
        let ext_logs0 = nth(3, base);
        let ctx_b = nth(1, base);
        let rk0 = ctx_b[4];
        let callers0 = ctx_b[5];
        let bcache0 = ctx_b[8];
        let rcache0 = ctx_b[9];
        let aff = xa_air_l_cwh_aff_seed(map_keys(hyps), callers0, dm, None, HashMap::new());
        let aff_list = head(aff);
        let aff_set = tail(aff);
        let eh = cons(elig, hyps);
        let d0 = xa_air_l_cwh_mark_ext(map_keys(hyps), ext_dm, HashMap::new(), None);
        if aff_list.is_none() {
            let c0 = vec![
                cands,
                fn_sigs,
                HashMap::new(),
                HashMap::new(),
                rk0,
                HashMap::new(),
                None,
                None,
                bcache0,
                rcache0,
                eh,
                HashMap::new(),
                HashMap::new()
            ];
            let er = if tail(d0).is_none() {
                cons(c0, ext_logs0)
            } else {
                xa_air_l_cwh_walk_ext(tail(d0), ext_dm, c0, ext_logs0, None)
            };
            let c1 = head(er);
            let sctx = vec![
                cands,
                fn_sigs,
                xa_air_l_cw_init_proofs(map_keys(cands), cands, HashMap::new()),
                HashMap::new(),
                rk0,
                HashMap::new(),
                None,
                None,
                c1[8],
                c1[9],
                eh,
                HashMap::new(),
                HashMap::new()
            ];
            xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs0, tail(er), sctx, HashMap::new())
        } else {
            let rk_seed = xa_air_l_cwh_reset_rk(aff_list, rk0);
            let ctx0 = vec![
                cands,
                fn_sigs,
                HashMap::new(),
                HashMap::new(),
                rk_seed,
                callers0,
                None,
                None,
                bcache0,
                rcache0,
                eh,
                HashMap::new(),
                HashMap::new()
            ];
            let fx = xa_air_l_cw_fix(
                aff_list,
                aff_set,
                dm,
                ctx0,
                al_wrap((al_wrap((8 * xa_list_len(names))) + 64)),
                logs0
            );
            let ctx1 = head(fx);
            let logs1 = tail(fx);
            if logs1.is_none() {
                let sctx = vec![
                    cands,
                    fn_sigs,
                    xa_air_l_cw_init_proofs(map_keys(cands), cands, HashMap::new()),
                    HashMap::new(),
                    ctx1[4],
                    HashMap::new(),
                    None,
                    None,
                    ctx1[8],
                    ctx1[9],
                    eh,
                    HashMap::new(),
                    HashMap::new()
                ];
                xa_air_l_cw_scan_defs(defs, sqs, sctx, HashMap::new())
            } else {
                let rk1 = ctx1[4];
                let dord = xa_air_l_cwh_dirty_ext_callers(aff_list, rk0, rk1, callers0, ext_dm, head(d0), tail(d0));
                let er = if dord.is_none() {
                    cons(ctx1, ext_logs0)
                } else {
                    xa_air_l_cwh_walk_ext(dord, ext_dm, ctx1, ext_logs0, None)
                };
                let ctx2 = head(er);
                let sctx = vec![
                    cands,
                    fn_sigs,
                    xa_air_l_cw_init_proofs(map_keys(cands), cands, HashMap::new()),
                    HashMap::new(),
                    rk1,
                    HashMap::new(),
                    None,
                    None,
                    ctx2[8],
                    ctx2[9],
                    eh,
                    HashMap::new(),
                    HashMap::new()
                ];
                xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs1, tail(er), sctx, HashMap::new())
            }
        }
    }
}

/// Incremental hypothesis solver loop using cached `ext-dm` logs.
// local
fn xa_air_l_cwh_iter_fast(defs: Val, sqs: Val, ir: Val, ext: Val, cands: Val, fn_sigs: Val, elig: Val, hyps: Val, sr0: Val, b0: Val, round: Val) -> Val {
    let sr = xa_air_l_cwh_pass_inc(defs, sqs, ir, ext, cands, fn_sigs, elig, hyps, b0);
    let pr = xa_cwh_prune(map_keys(hyps), hyps, head(sr)[11], head(sr)[3], None);
    if (!al_truthy(&(tail(pr)))) {
        sr
    } else if ((round >= 4) || (head(pr).len() == 0)) {
        sr0
    } else {
        xa_air_l_cwh_iter_fast(defs, sqs, ir, ext, cands, fn_sigs, elig, head(pr), sr0, b0, al_wrap((round + 1)))
    }
}

/// Fast drop-in replacement for `xa-cwh-solve` caching both `dm` and return-guarded `ext-dm` event logs.
pub fn xa_air_l_cwh_solve_fast(defs: Val, sqs: Val, cands: Val, fn_sigs: Val, elig: Val) -> Val {
    let ir = xa_air_l_cw_infer_defs(defs, sqs, HashMap::new(), None);
    let ext = xa_air_l_cwh_ext_defs(defs, sqs, head(ir), HashMap::new(), HashMap::new(), None);
    let b0 = xa_air_l_cwh_pass_raw(defs, sqs, ir, ext, cands, fn_sigs, elig);
    let sr0 = nth(0, b0);
    let seeds = xa_cwh_seeds(defs, sqs, elig, head(sr0), HashMap::new());
    if (seeds.len() == 0) {
        sr0
    } else {
        xa_air_l_cwh_iter_fast(defs, sqs, ir, ext, cands, fn_sigs, elig, seeds, sr0, b0, 0)
    }
}

/// Filter `defs` to only definitions whose name is present in `pm`.
pub fn xa_air_l_rcc_filter_defs(defs: Val, pm: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        xa_air_l_rcc_filter_defs(tail(defs), pm, (if (stringp(nm) && al_truthy(&(xa_sb_has_p(nm, pm)))) { cons(d, acc) } else { acc }))
    }
}

/// Attach `(ptys . rty)` to the signature of every function with a raw parameter or return using `fn-sigs` arities directly.
pub fn xa_air_l_rcc_attach_direct(names: Val, pm: Val, rset: Val, fn_sigs: Val) -> Val {
    if names.is_none() {
        fn_sigs
    } else {
        let nm = head(names);
        let sig = xa_sb_get_val(nm, fn_sigs);
        if ((!pairp(sig)) || (xa_list_len(sig) < 5)) {
            xa_air_l_rcc_attach_direct(tail(names), pm, rset, fn_sigs)
        } else {
            let ptys0 = xa_sb_get_val(nm, pm);
            let ptys = (if ptys0.is_none() { xa_air_l_n_vals(nth(0, sig), None) } else { ptys0 });
            let rty = (if al_truthy(&(xa_sb_has_p(nm, rset))) { "f64" } else { "val" });
            xa_air_l_rcc_attach_direct(tail(names), pm, rset, xa_sb_put(
                nm,
                vec![nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), cons(ptys, rty)],
                fn_sigs
            ))
        }
    }
}

/// True when dual entries may be built: not for an `.xao` unit (other units call its names directly), `--lib`,
/// the sandbox (its step budget counts calls), `--profile` (counters are kept per name) or `--check-contracts`.
pub fn xa_air_l_dual_on_p(cmod: Val) -> Val {
    let op = xa_cmod_xcmobjpfx(cmod);
    let lp = xa_cmod_lib_prefix(cmod);
    (
        (op.is_none() || (op.len() == 0)) &&
        (
            (lp.is_none() || (lp.len() == 0)) &&
            (
                xa_cmod_xcmprof(cmod).is_none() &&
                ((!al_truthy(&(xa_cmod_sandbox_p(cmod)))) && (!al_truthy(&(xa_cmod_contracts_p(cmod)))))
            )
        )
    )
}

/// True when W13-B closed-world `raw-mv` / `raw-f64-v2` promotion is enabled for `cmod`: off for `.xao`, `--lib`,
/// JIT host builds, `--trace`, `--no-typecheck`, `--profile*`, `--check-contracts` and sandboxed builds.
pub fn xa_air_w13b_mode_on_p(cmod: Val) -> Val {
    if al_truthy(&(xa_air_l_dual_on_p(cmod))) {
        (
            xa_cmod_trace_fn(cmod).is_none() &&
            ((!al_truthy(&(xa_cmod_no_typecheck_p(cmod)))) && (!al_truthy(&(xa_air_m4b_pre_jit_p(cmod)))))
        )
    } else {
        None
    }
}

/// Name of the raw worker of dual-entry function `nm`.
pub fn xa_air_l_dual_wname(nm: Val) -> Val {
    concat("__air_lam_", concat(nm, "_f64"))
}

/// Worker the signature `sig` of a dual-entry function sends direct calls to (slots 6..7 `'dual W`), else nil.
pub fn xa_air_l_dual_target(sig: Val) -> Val {
    if al_eq(xa_air_l_nth_or_nil(sig, 6), sym("dual")) {
        xa_air_l_nth_or_nil(sig, 7)
    } else {
        None
    }
}

/// Lambda-lifting root of definition `fname`: a dual-entry worker lifts its lambdas as its wrapper's own, so they get
/// the wrapper's labels and backtrace name.
pub fn xa_air_l_dual_root(fname: Val, fn_sigs: Val) -> Val {
    let o = (if stringp(fname) { xa_air_lam_owner(fname) } else { None });
    if (stringp(o) && (xa_air_l_dual_target(xa_sb_get_val(o, fn_sigs)) == fname)) {
        o
    } else {
        fname
    }
}

/// True when definition `d` is a dual-entry candidate: visible outside its module, neither the entry, a main
/// definition nor a runtime hook, with an `f64` parameter guard or a single `f64` return guard, string parameter names,
/// a worker name free both as a definition and as a parameter (the wrapper's call of the worker would reach the
/// parameter), no local binding of an f64 builtin name (xa-air-l-dual-shadow-p), and not an -O2 inlinable struct field
/// accessor (7c inlines those instead).
pub fn xa_air_l_dual_cand_p(d: Val, locals: Val, exports: Val, fn_sigs: Val, cmod: Val, tfn: Val) -> Val {
    let nm = nth(0, d);
    let rg = nth(7, d);
    if stringp(nm) {
        if (nth(5, d)).is_none() {
            if (!(nm == tfn)) {
                if al_truthy(&((if (!(al_truthy(&(xa_sb_get_val(nm, locals))))) { true } else { xa_sb_has_p(nm, exports) }))) {
                    if (!al_truthy(&(xa_air_l_cw_hook_name_p(nm)))) {
                        if al_truthy(&(al_or(
                                xa_air_l_dual_f64_p(nth(6, d)),
                                || ((nth(2, d) == 1) && (pairp(rg) && (tail(rg).is_none() && (head(rg) == "f64"))))
                            ))) {
                            if al_truthy(&(xa_air_l_dual_names_p(nth(9, d), xa_list_len(nth(1, d))))) {
                                (
                                    (!(al_truthy(&(xa_sb_has_p(xa_air_l_dual_wname(nm), fn_sigs))))) &&
                                    (
                                        (!(al_truthy(&(xa_sb_has_p(
                                            xa_air_l_dual_wname(nm),
                                            xa_air_l_dual_bind_names(nth(9, d), xa_air_l_dual_bind_names(nth(1, d), HashMap::new()))
                                        ))))) &&
                                        (
                                            (!al_truthy(&(xa_air_l_dual_shadow_p(d)))) &&
                                            (!(al_truthy(&(xa_cmod_o2_p(cmod))) &&
                                                (!xa_cmod_typtbl(cmod).is_none()) &&
                                                (!((xa_air_l_sacc_entry(d, fn_sigs, cmod)).is_none()))))
                                        )
                                    )
                                )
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
}

/// True when `d` binds the name of an f64 builtin the unboxed convention reads as an unboxed use
/// (xa-air-l-rcc-f64-op-class) as a parameter, a `let`/`let*`/`bind`/`mv-let`/`lambda` binder or a `match` pattern
/// variable: a call of that local would get a raw parameter re-boxed, a new object in place of the caller's.
pub fn xa_air_l_dual_shadow_p(d: Val) -> Val {
    al_or(
        xa_air_l_dual_binders_op_p(nth(9, d)),
        || al_or(
            xa_air_l_dual_binders_op_p(nth(1, d)),
            || xa_air_l_dual_shadow_scan((if pairp(nth(4, d)) { nth(4, d) } else { None }))
        )
    )
}

/// True when a symbol or string anywhere in the worklist `stk` (a `match` pattern, deep) names an f64 builtin.
pub fn xa_air_l_dual_op_names_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)) {
        xa_air_l_dual_op_names_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    } else if al_truthy(&(xa_air_l_dual_op_name_p(head(stk)))) {
        true
    } else {
        xa_air_l_dual_op_names_p(tail(stk))
    }
}

/// True when binder `b` (a string or symbol) names an f64 builtin the unboxed convention reads as an unboxed use.
pub fn xa_air_l_dual_op_name_p(b: Val) -> Val {
    let h = (if stringp(b) { xa_bi_name(b) } else { (if (symbolp(b) && (!b.is_none())) { xa_bi_name(symbol_to_string(b)) } else { None }) });
    (
        stringp(h) &&
        (
            (xa_air_l_rcc_f64_op_class(h, None) > 0) ||
            (
                (h == "f64-vec-set") ||
                ((h == "f32-vec-set") || ((h == "ffi-write-f64") || (h == "ffi-write-f32")))
            )
        )
    )
}

/// True when a form of the worklist `stk` binds an f64 builtin name (xa-air-l-dual-shadow-p).
pub fn xa_air_l_dual_shadow_scan(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if (!pairp(head(stk))) {
        xa_air_l_dual_shadow_scan(tail(stk))
    } else {
        let e = head(stk);
        let h = (if (symbolp(head(e)) && (!head(e).is_none())) { symbol_to_string(head(e)) } else { "" });
        if (((h == "let") || (h == "let*") || (h == "bind") || (h == "mv-let") || (h == "lambda")) &&
            pairp(tail(e)) &&
            al_truthy(&(xa_air_l_dual_binders_op_p(nth(1, e))))) {
            true
        } else if ((h == "match") &&
            al_truthy(&(xa_air_l_dual_patterns_op_p((if pairp(tail(e)) { tail(tail(e)) } else { None }))))) {
            true
        } else {
            xa_air_l_dual_shadow_scan(xa_air_l_dual_push_all(e, tail(stk)))
        }
    }
}

/// True when a binder list `bs` (names, `(name init)` or `((name type) init)` forms) names an f64 builtin.
pub fn xa_air_l_dual_binders_op_p(bs: Val) -> Val {
    if (!pairp(bs)) {
        xa_air_l_dual_op_name_p(bs)
    } else if al_truthy(&(xa_air_l_dual_op_name_p((if (!pairp(head(bs))) { head(bs) } else { (if pairp(head(head(bs))) { head(head(head(bs))) } else { head(head(bs)) }) })))) {
        true
    } else {
        xa_air_l_dual_binders_op_p(tail(bs))
    }
}

/// True when the pattern of a `match` clause of `cls` holds an f64 builtin name (a pattern variable).
pub fn xa_air_l_dual_patterns_op_p(cls: Val) -> Val {
    if (!pairp(cls)) {
        None
    } else if (pairp(head(cls)) && al_truthy(&(xa_air_l_dual_op_names_p(vec![head(head(cls))])))) {
        true
    } else {
        xa_air_l_dual_patterns_op_p(tail(cls))
    }
}

/// Worklist `stk` plus the elements of the (possibly improper) list `xs`.
pub fn xa_air_l_dual_push_all(xs: Val, stk: Val) -> Val {
    if pairp(xs) {
        xa_air_l_dual_push_all(tail(xs), cons(head(xs), stk))
    } else {
        stk
    }
}

/// True when a guard list holds an `f64` scalar guard.
pub fn xa_air_l_dual_f64_p(gs: Val) -> Val {
    if (!pairp(gs)) {
        None
    } else if (head(gs) == "f64") {
        true
    } else {
        xa_air_l_dual_f64_p(tail(gs))
    }
}

/// True when `names` is a list of exactly `n` strings.
pub fn xa_air_l_dual_names_p(names: Val, n: Val) -> Val {
    if names.is_none() {
        (n == 0)
    } else if ((!pairp(names)) || (!stringp(head(names)))) {
        None
    } else {
        xa_air_l_dual_names_p(tail(names), al_wrap((n - 1)))
    }
}

/// Dual-entry candidates of `defs` (none in `cands`, the closed-world candidates), each mapped to its guard kinds as
/// xa-air-l-cw-cands maps a candidate. When W13-B closed-world promotion is active and `cands` is non-empty, records
/// a `"__w13b_cw__"` sentinel carrying `cands` so `xa-air-l-dual-finish` always runs (skipped by `xa-air-l-dual-merge`).
pub fn xa_air_l_dual_cands(defs: Val, locals: Val, exports: Val, fn_sigs: Val, cmod: Val, tfn: Val, cands: Val, acc: Val) -> Val {
    if defs.is_none() {
        if (al_truthy(&(xa_air_w13b_mode_on_p(cmod))) && (cands.len() > 0)) {
            xa_sb_put("__w13b_cw__", cands, acc)
        } else {
            acc
        }
    } else {
        let d = head(defs);
        xa_air_l_dual_cands(tail(defs), locals, exports, fn_sigs, cmod, tfn, cands, if (stringp(nth(0, d)) &&
                (!(al_truthy(&(xa_sb_has_p(nth(0, d), cands))))) &&
                (!(al_truthy(&(xa_sb_has_p(nth(0, d), acc))))) &&
                al_truthy(&(xa_air_l_dual_cand_p(d, locals, exports, fn_sigs, cmod, tfn)))) {
            xa_sb_put(nth(0, d), xa_air_l_cw_guards(d), acc)
        } else {
            acc
        })
    }
}

/// Map `m` with the entries of `src` named by `ks` added (skipping the `"__w13b_cw__"` sentinel).
pub fn xa_air_l_dual_merge(ks: Val, src: Val, m: Val) -> Val {
    if ks.is_none() {
        m
    } else if (head(ks) == "__w13b_cw__") {
        xa_air_l_dual_merge(tail(ks), src, m)
    } else {
        xa_air_l_dual_merge(tail(ks), src, xa_sb_put(head(ks), xa_sb_get_val(head(ks), src), m))
    }
}

/// Set `acc` plus each key of `ks` that set `b` holds (`in-p` true) or lacks (`in-p` nil).
pub fn xa_air_l_dual_filter(ks: Val, b: Val, in_p: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_l_dual_filter(tail(ks), b, in_p, if al_eq((!(al_truthy(&(xa_sb_has_p(head(ks), b))))), (!al_truthy(&(in_p)))) {
            xa_sb_put(head(ks), true, acc)
        } else {
            acc
        })
    }
}

/// Closed-world context `ctx` with escaped set (slot 3) `esc`, boxed-return set (slot 13) `noraw` and set (slot 14)
/// `skip` of the functions only ever entered from outside (xa-air-l-rcc-tail-map).
pub fn xa_air_l_dual_ctx(ctx: Val, esc: Val, noraw: Val, skip: Val) -> Val {
    vec![
        ctx[0],
        ctx[1],
        ctx[2],
        esc,
        ctx[4],
        ctx[5],
        ctx[6],
        ctx[7],
        ctx[8],
        ctx[9],
        ctx[10],
        ctx[11],
        ctx[12],
        noraw,
        skip
    ]
}

/// True when context `ctx` keeps dual-entry candidate `nm` boxed-return (used as a value, or not always fresh).
pub fn xa_air_l_dual_noraw_p(nm: Val, ctx: Val) -> Val {
    (if (ctx.len() > 13) { xa_sb_has_p(nm, ctx[13]) } else { None })
}

/// The set of functions only ever entered from outside that context `ctx` carries (slot 14), else nil.
pub fn xa_air_l_dual_skip(ctx: Val) -> Val {
    if (ctx.len() > 14) {
        ctx[14]
    } else {
        None
    }
}

/// Closed-world W13-B worker name for non-escaped `def-` function `nm` (`_rmv`, `_rmv6` on Win64, or `_cwv2`).
pub fn xa_air_w13b_cw_wname(nm: Val, sfx: Val) -> Val {
    concat("__air_lam_", concat(nm, sfx))
}

/// Collect closed-world `def-` functions in `cands0` (not in `esc`, not in `duals`, free worker name) eligible for
/// W13-B `raw-mv` (`2 <= retcnt <= 8`) or `raw-f64-v2` (`> 8` raw f64 params on non-Win64), returning `nm -> wname`.
pub fn xa_air_w13b_cw_workers(defs: Val, cands0: Val, esc: Val, duals: Val, fs: Val, win64_p: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let rc = nth(2, d);
        let rcc = (if stringp(nm) { xa_air_l_rcc_of(nm, fs) } else { None });
        let nf64 = (if (pairp(rcc) && pairp(head(rcc))) { xa_air_l_dual_count_f64(head(rcc), 0) } else { 0 });
        let rmv_p = (numberp(rc) && ((rc >= 2) && (rc <= 8)));
        let v2_p = ((!al_truthy(&(win64_p))) && (nf64 > 8));
        let sfx = (if (al_truthy(&(rmv_p)) && al_truthy(&(win64_p))) { "_rmv6" } else { (if al_truthy(&(rmv_p)) { "_rmv" } else { (if al_truthy(&(v2_p)) { "_cwv2" } else { None }) }) });
        let wn = (if sfx.is_none() { None } else { xa_air_w13b_cw_wname(nm, sfx) });
        let ok = if (!wn.is_none()) {
            if stringp(nm) {
                if al_truthy(&(xa_sb_has_p(nm, cands0))) {
                    (
                        (!(al_truthy(&(xa_sb_has_p(nm, esc))))) &&
                        (
                            (!(al_truthy(&(xa_sb_has_p(nm, duals))))) &&
                            (
                                (!(al_truthy(&(xa_sb_has_p(wn, fs))))) &&
                                (!(al_truthy(&(xa_sb_has_p(
                                    wn,
                                    xa_air_l_dual_bind_names(nth(9, d), xa_air_l_dual_bind_names(nth(1, d), HashMap::new()))
                                )))))
                            )
                        )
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
        xa_air_w13b_cw_workers(tail(defs), cands0, esc, duals, fs, win64_p, (if al_truthy(&(ok)) { xa_sb_put(nm, wn, acc) } else { acc }))
    }
}

/// Tag a worker function's `fn-sigs` entry with internal `'w13b-worker` marker and `kind` (never set on user fns).
pub fn xa_air_w13b_mark_worker_sig(sig: Val, kind: Val) -> Val {
    vec![
        nth(0, sig),
        nth(1, sig),
        nth(2, sig),
        nth(3, sig),
        nth(4, sig),
        nth(5, sig),
        sym("w13b-worker"),
        kind
    ]
}

/// Attach `"closed-world"` attribute to a lowered AIR-H function ONLY when its `fn-sigs` entry was marked by
/// `xa-air-w13b-cw-sigs` or `xa-air-l-dual-sigs-opts` (prevents arbitrary user functions named `__air_lam_*` from promoting).
pub fn xa_air_w13b_def_attrs(fname: Val, fnsigs: Val, attrs: Val) -> Val {
    let sig = xa_sb_get_val(fname, fnsigs);
    if (pairp(sig) && (xa_list_len(sig) > 7) && al_eq(nth(6, sig), sym("w13b-worker"))) {
        cons("closed-world", attrs)
    } else {
        attrs
    }
}

/// Redirect `fn-sigs` entries for closed-world `def-` workers `ks` (`nm -> wn`) via `'dual wn` (no boxed wrapper).
pub fn xa_air_w13b_cw_sigs(ks: Val, cwm: Val, fs: Val) -> Val {
    if ks.is_none() {
        fs
    } else {
        let nm = head(ks);
        let wn = xa_sb_get_val(nm, cwm);
        let sig = xa_sb_get_val(nm, fs);
        let kind = (if al_truthy(&(xa_air_w13b_ends_with_p(wn, "_rmv6"))) { sym("rmv6") } else { (if al_truthy(&(xa_air_w13b_ends_with_p(wn, "_rmv"))) { sym("rmv") } else { sym("cwv2") }) });
        xa_air_w13b_cw_sigs(tail(ks), cwm, xa_sb_put(
            nm,
            vec![nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), None, sym("dual"), wn],
            xa_sb_put(wn, xa_air_w13b_mark_worker_sig(sig, kind), fs)
        ))
    }
}

/// Build a list of `n` `nil` forms for an unreachable closed-world `def-` stub body.
pub fn xa_air_w13b_n_nils(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_air_w13b_n_nils(al_wrap((n - 1)), cons(None, acc))
    }
}

/// Tiny unreachable stub for a closed-world `def-` redirected to its worker `wn` (keeps `xfn_<fid>` defined for
/// static `fnclos` entries without calling `wn`).
pub fn xa_air_w13b_cw_stub(d: Val) -> Val {
    let rc = nth(2, d);
    let body = if (numberp(rc) && (rc >= 2)) {
        vec![cons(sym("values"), xa_air_w13b_n_nils(rc, None))]
    } else {
        vec![None]
    };
    xa_dws_def_keep(
        d,
        vec![nth(0, d), nth(1, d), rc, 0, body, None, None, None, nth(8, d), nth(9, d), None, None]
    )
}

/// Emit the unreachable stub + closed-world worker `wn` for every definition in `rdefs` whose name is in `cwm`.
pub fn xa_air_w13b_cw_rename_defs(rdefs: Val, cwm: Val, acc: Val) -> Val {
    if rdefs.is_none() {
        reverse(acc)
    } else {
        let nd = head(rdefs);
        let nm = nth(0, nd);
        let wn = (if stringp(nm) { xa_sb_get_val(nm, cwm) } else { None });
        xa_air_w13b_cw_rename_defs(tail(rdefs), cwm, if wn.is_none() {
            cons(nd, acc)
        } else {
            cons(cons(wn, tail(nd)), cons(xa_air_w13b_cw_stub(nd), acc))
        })
    }
}

/// Representations and rewritten definitions for the closed-world scan result `sr` (`(ctx . body-kinds)`) with the
/// dual-entry candidates of `dset` that have a direct call live (one only ever entered from outside gains nothing and,
/// when fresh, constrains no raw return, xa-air-l-rcc-tail-map), each one given a raw position split into its wrapper
/// and worker. A possibly shared definition that a candidate reaches through tail calls (`tr`) keeps a boxed return, as
/// the boxed candidate's tail call forces without dual entries. `sqs` are the definitions' setq sets
/// (xa-cwh-apply-defs). Returns `(fn-sigs defs)`.
pub fn xa_air_l_dual_finish(defs: Val, sqs: Val, sr: Val, dset: Val, fn_sigs: Val, cmod: Val, tfn: Val) -> Val {
    let cands0 = xa_sb_get_val("__w13b_cw__", dset);
    let dset0 = (if cands0.is_none() { dset } else { map_del(dset, "__w13b_cw__") });
    let ctx = head(sr);
    let esc = ctx[3];
    let rel = xa_air_l_dual_relevant(defs, map_keys(dset0));
    let sh = xa_air_l_dual_shared_set(rel);
    let tr = xa_air_l_dual_tail_reach(map_keys(dset0), xa_air_l_dual_tail_callees(rel, fn_sigs, HashMap::new()), HashMap::new());
    let eu = xa_air_l_dual_filter(map_keys(dset0), esc, None, esc);
    let live = xa_air_l_dual_filter(map_keys(dset0), ctx[12], true, HashMap::new());
    let outer = xa_air_l_dual_filter(map_keys(xa_air_l_dual_filter(map_keys(dset0), ctx[12], None, HashMap::new())), esc, None, HashMap::new());
    let fs0 = xa_air_l_rcc_apply(
        defs,
        xa_air_l_dual_ctx(ctx, xa_air_l_dual_filter(map_keys(eu), live, None, HashMap::new()), xa_air_l_dual_filter(map_keys(tr), sh, true, xa_air_l_dual_filter(map_keys(live), sh, true, xa_air_l_dual_filter(map_keys(esc), live, true, HashMap::new()))), xa_air_l_dual_filter(map_keys(outer), sh, None, HashMap::new())),
        xa_air_l_dual_fp_cap(cmod),
        fn_sigs
    );
    let fs = xa_air_l_dual_demote_t2_tails(defs, fs0, xa_air_l_dual_t1_cap(cmod));
    let duals = xa_air_l_dual_chosen(map_keys(live), fs, HashMap::new());
    let wctx = xa_air_l_dual_ctx(ctx, xa_air_l_dual_filter(map_keys(eu), duals, None, HashMap::new()), HashMap::new(), HashMap::new());
    let rdefs = xa_cwh_apply_defs(
        xa_air_l_cw_rewrite_defs(defs, wctx, tail(sr), cmod, tfn, None),
        sqs,
        ctx[10],
        None
    );
    let win64_p = xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod));
    let w13b_p = xa_air_w13b_mode_on_p(cmod);
    let cwm = if ((!cands0.is_none()) && al_truthy(&(w13b_p))) {
        xa_air_w13b_cw_workers(defs, cands0, esc, duals, fs, win64_p, HashMap::new())
    } else {
        HashMap::new()
    };
    let fs1 = (if (duals.len() == 0) { fs } else { xa_air_l_dual_sigs_opts(map_keys(duals), fs, w13b_p) });
    let defs1 = (if (duals.len() == 0) { rdefs } else { xa_air_l_dual_split(defs, rdefs, duals, cmod, None) });
    let fs2 = (if (cwm.len() == 0) { fs1 } else { xa_air_w13b_cw_sigs(map_keys(cwm), cwm, fs1) });
    let defs2 = (if (cwm.len() == 0) { defs1 } else { xa_air_w13b_cw_rename_defs(defs1, cwm, None) });
    vec![fs2, defs2]
}

/// Map of each string definition name of `defs` to the set of definitions its body tail-calls (xa-air-l-rcc-tails).
pub fn xa_air_l_dual_tail_callees(defs: Val, fn_sigs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let nm = nth(0, head(defs));
        xa_air_l_dual_tail_callees(tail(defs), fn_sigs, if stringp(nm) {
            xa_sb_put(
                nm,
                xa_air_l_rcc_tails(xa_air_l_rcc_push_last(nth(4, head(defs)), None), fn_sigs, HashMap::new()),
                acc
            )
        } else {
            acc
        })
    }
}

/// Set `seen` plus the names of worklist `ks` and, transitively, the definitions they tail-call (`tm`,
/// xa-air-l-dual-tail-callees).
pub fn xa_air_l_dual_tail_reach(ks: Val, tm: Val, seen: Val) -> Val {
    if ks.is_none() {
        seen
    } else if al_truthy(&(xa_sb_has_p(head(ks), seen))) {
        xa_air_l_dual_tail_reach(tail(ks), tm, seen)
    } else {
        let cs = xa_sb_get_val(head(ks), tm);
        xa_air_l_dual_tail_reach((if cs.is_none() { tail(ks) } else { xa_append_fast(map_keys(cs), tail(ks)) }), tm, xa_sb_put(head(ks), true, seen))
    }
}

/// The names among `ks` that the representation table `fs` gives a raw parameter or return, as a set.
pub fn xa_air_l_dual_chosen(ks: Val, fs: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_l_dual_chosen(tail(ks), fs, (if (xa_air_l_rcc_of(head(ks), fs)).is_none() { acc } else { xa_sb_put(head(ks), true, acc) }))
    }
}

/// Signatures with each dual-entry function `nm` of `ks` boxed again, its slots 6..7 (`'dual W`) sending direct calls
/// to the worker `W`, which carries `nm`'s representation (marked `'w13b-worker` only when `w13b-p` is true).
pub fn xa_air_l_dual_sigs_opts(ks: Val, fs: Val, w13b_p: Val) -> Val {
    if ks.is_none() {
        fs
    } else {
        let nm = head(ks);
        let sig = xa_sb_get_val(nm, fs);
        let w = xa_air_l_dual_wname(nm);
        xa_air_l_dual_sigs_opts(tail(ks), xa_sb_put(
            nm,
            vec![nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), None, sym("dual"), w],
            xa_sb_put(
                w,
                (if al_truthy(&(w13b_p)) { xa_air_w13b_mark_worker_sig(sig, sym("dual")) } else { sig }),
                fs
            )
        ), w13b_p)
    }
}

/// Definitions `rdefs` (rewritten from `defs`, in order) with each dual-entry function replaced by its wrapper and then
/// its worker, so the worker's code directly follows the wrapper's; the worker passes the shared W13-C guard-elision hook.
pub fn xa_air_l_dual_split(defs: Val, rdefs: Val, duals: Val, cmod: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else {
        let d = head(defs);
        let nd = head(rdefs);
        xa_air_l_dual_split(tail(defs), tail(rdefs), duals, cmod, if (stringp(nth(0, d)) && al_truthy(&(xa_sb_has_p(nth(0, d), duals)))) {
            cons(
                xa_air_l_worker_drop_guards(cons(xa_air_l_dual_wname(nth(0, d)), tail(nd))),
                cons(xa_air_l_dual_wrapper(d, cmod), acc)
            )
        } else {
            cons(nd, acc)
        })
    }
}

/// Boxed wrapper of dual-entry definition `d`: its parameters and scalar guards, its struct guards (field 12) around one
/// call of the worker, and no return guard (the worker's result is checked or proven; a raw one is boxed here).
pub fn xa_air_l_dual_wrapper(d: Val, cmod: Val) -> Val {
    let call = vec![cons(string_to_symbol(xa_air_l_dual_wname(nth(0, d))), xa_air_l_dual_syms(nth(9, d), None))];
    let sgi = (if (xa_list_len(d) > 12) { nth(12, d) } else { None });
    let body = if sgi.is_none() {
        call
    } else {
        xa_air_l_cw_rewrap_body(vec![call, nth(1, sgi), nth(2, sgi), nth(3, sgi), nth(4, sgi)], None, cmod)
    };
    xa_dws_def_keep(
        d,
        vec![
            nth(0, d),
            nth(1, d),
            nth(2, d),
            nth(3, d),
            body,
            None,
            nth(6, d),
            None,
            nth(8, d),
            nth(9, d),
            None,
            None
        ]
    )
}

/// Symbols of parameter names, in order.
pub fn xa_air_l_dual_syms(names: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_air_l_dual_syms(tail(names), cons(string_to_symbol(head(names)), acc))
    }
}

/// Set of the definitions of `defs` whose result may be an existing object (class not empty): the least fixpoint of the
/// classes, so a cycle of definitions with fresh leaves stays fresh. When the fuel runs out every definition counts.
pub fn xa_air_l_dual_shared_set(defs: Val) -> Val {
    let dn = xa_air_l_dual_def_set(defs, HashMap::new());
    let lk = xa_air_l_dual_leak_map(defs, dn, HashMap::new());
    let cls = xa_air_l_dual_class_fix(defs, dn, lk, HashMap::new(), al_wrap((al_wrap((2 * xa_list_len(defs))) + 4)));
    xa_air_l_dual_filter(map_keys(cls), cls, true, HashMap::new())
}

/// The definitions of `defs` whose classes those of the definitions named `ks` can depend on: those and, transitively,
/// every definition whose name occurs in their bodies.
pub fn xa_air_l_dual_relevant(defs: Val, ks: Val) -> Val {
    let dm = xa_air_l_dual_body_map(defs, HashMap::new());
    xa_air_l_dual_keep_defs(defs, xa_air_l_dual_reach(ks, dm, HashMap::new()), None)
}

/// Map of each string definition name of `defs` to the list of its bodies (a name may be defined twice).
pub fn xa_air_l_dual_body_map(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else if stringp(nth(0, head(defs))) {
        xa_air_l_dual_body_map(tail(defs), xa_sb_put(nth(0, head(defs)), cons(nth(4, head(defs)), xa_sb_get_val(nth(0, head(defs)), acc)), acc))
    } else {
        xa_air_l_dual_body_map(tail(defs), acc)
    }
}

/// Set `seen` plus the names of worklist `ks` and, transitively, every definition name of `dm` in their bodies.
pub fn xa_air_l_dual_reach(ks: Val, dm: Val, seen: Val) -> Val {
    if ks.is_none() {
        seen
    } else if (al_truthy(&(xa_sb_has_p(head(ks), seen))) || (!(al_truthy(&(xa_sb_has_p(head(ks), dm)))))) {
        xa_air_l_dual_reach(tail(ks), dm, seen)
    } else {
        xa_air_l_dual_reach(xa_air_l_dual_names_in(xa_sb_get_val(head(ks), dm), dm, seen, tail(ks)), dm, xa_sb_put(head(ks), true, seen))
    }
}

/// Worklist `ks` plus each definition name of `dm` not yet `seen` that occurs anywhere in the forms of worklist `stk`.
pub fn xa_air_l_dual_names_in(stk: Val, dm: Val, seen: Val, ks: Val) -> Val {
    if stk.is_none() {
        ks
    } else if pairp(head(stk)) {
        xa_air_l_dual_names_in(xa_air_l_dual_push_all(head(stk), tail(stk)), dm, seen, ks)
    } else if (symbolp(head(stk)) && (!head(stk).is_none())) {
        let n = symbol_to_string(head(stk));
        xa_air_l_dual_names_in(tail(stk), dm, seen, if (al_truthy(&(xa_sb_has_p(n, dm))) && (!(al_truthy(&(xa_sb_has_p(n, seen)))))) {
            cons(n, ks)
        } else {
            ks
        })
    } else {
        xa_air_l_dual_names_in(tail(stk), dm, seen, ks)
    }
}

/// The definitions of `defs` named in set `keep`, in order.
pub fn xa_air_l_dual_keep_defs(defs: Val, keep: Val, acc: Val) -> Val {
    if defs.is_none() {
        reverse(acc)
    } else if (stringp(nth(0, head(defs))) && al_truthy(&(xa_sb_has_p(nth(0, head(defs)), keep)))) {
        xa_air_l_dual_keep_defs(tail(defs), keep, cons(head(defs), acc))
    } else {
        xa_air_l_dual_keep_defs(tail(defs), keep, acc)
    }
}

/// Set of the string names of `defs`.
pub fn xa_air_l_dual_def_set(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else if stringp(nth(0, head(defs))) {
        xa_air_l_dual_def_set(tail(defs), xa_sb_put(nth(0, head(defs)), true, acc))
    } else {
        xa_air_l_dual_def_set(tail(defs), acc)
    }
}

/// Iterate xa-air-l-dual-class-round over `defs` (names `dn`, leaky parameters `lk`) until no class `cls` (name ->
/// non-empty index list or `'all`) grows.
pub fn xa_air_l_dual_class_fix(defs: Val, dn: Val, lk: Val, cls: Val, fuel: Val) -> Val {
    let r = xa_air_l_dual_class_round(defs, dn, lk, cls, None);
    if tail(r).is_none() {
        head(r)
    } else if (fuel <= 0) {
        xa_air_l_dual_all_map(map_keys(dn), HashMap::new())
    } else {
        xa_air_l_dual_class_fix(defs, dn, lk, head(r), al_wrap((fuel - 1)))
    }
}

/// Map of every name of `ks` to `'all`.
pub fn xa_air_l_dual_all_map(ks: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_l_dual_all_map(tail(ks), xa_sb_put(head(ks), sym("all"), acc))
    }
}

/// One round: reclass each definition of `defs` from the classes `cls` (`'all` for one that binds an f64 builtin name,
/// which the use counts of xa-air-l-dual-clear-p would misread). Returns `(cls . changed)`.
pub fn xa_air_l_dual_class_round(defs: Val, dn: Val, lk: Val, cls: Val, changed: Val) -> Val {
    if defs.is_none() {
        cons(cls, changed)
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        let old = (if stringp(nm) { xa_sb_get_val(nm, cls) } else { None });
        let new = (if ((!stringp(nm)) || al_eq(old, sym("all"))) { old } else { (if ((!(nth(3, d) == 0)) || al_truthy(&(xa_air_l_dual_shadow_p(d)))) { sym("all") } else { xa_air_l_dual_unleaked(xa_air_l_dual_class_p(xa_air_l_dual_tail_items(d), dn, cls, old), xa_sb_get_val(nm, lk)) }) });
        let grew = (!(new == old));
        xa_air_l_dual_class_round(tail(defs), dn, lk, (if al_truthy(&(grew)) { xa_sb_put(nm, new, cls) } else { cls }), (if al_truthy(&(changed)) { changed } else { grew }))
    }
}

/// Class `c`, or `'all` when it may hand back a parameter of `leaky` (indices, xa-air-l-dual-leak-map).
pub fn xa_air_l_dual_unleaked(c: Val, leaky: Val) -> Val {
    if (pairp(c) && al_truthy(&(xa_air_l_dual_any_ix_p(c, leaky)))) {
        sym("all")
    } else {
        c
    }
}

/// True when an index of list `xs` is in list `ys`.
pub fn xa_air_l_dual_any_ix_p(xs: Val, ys: Val) -> Val {
    if xs.is_none() {
        None
    } else if al_truthy(&(xa_air_l_dual_has_ix_p(head(xs), ys))) {
        true
    } else {
        xa_air_l_dual_any_ix_p(tail(xs), ys)
    }
}

/// Map of each string definition name of `defs` to the indices of the parameters its body may keep or pass on (a use
/// that is neither a tail result, an unboxed f64 operand nor an argument of a tail call of a definition of `dn`).
pub fn xa_air_l_dual_leak_map(defs: Val, dn: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let nm = nth(0, d);
        xa_air_l_dual_leak_map(tail(defs), dn, if stringp(nm) {
            xa_sb_put(
                nm,
                xa_air_l_dual_leaky(nth(9, d), (if pairp(nth(4, d)) { nth(4, d) } else { None }), dn, 0, xa_sb_get_val(nm, acc)),
                acc
            )
        } else {
            acc
        })
    }
}

/// Indices from `i` of the names of `names` with another use in the forms `body` (xa-air-l-dual-leak-map), onto `acc`.
pub fn xa_air_l_dual_leaky(names: Val, body: Val, dn: Val, i: Val, acc: Val) -> Val {
    if (!pairp(names)) {
        acc
    } else {
        xa_air_l_dual_leaky(tail(names), body, dn, al_wrap((i + 1)), if (stringp(head(names)) &&
                (!(xa_air_l_dual_occ(body, head(names), 0) == al_wrap((xa_air_l_dual_safe(body, head(names), dn, 0) + al_wrap((xa_air_l_dual_tailc(xa_air_l_dual_push_last(body, None), head(names), 0) + xa_air_l_dual_tailargs(xa_air_l_dual_push_last(body, None), head(names), dn, 0)))))))) {
            cons(i, acc)
        } else {
            acc
        })
    }
}

/// Arguments that are the symbol named `n` of the calls of definitions of `dn` in the tail positions of worklist `stk`
/// that end the function (not a `cond` test or an `and`/`or` operand before the last), onto `acc`: such a call hands
/// the argument back only as its callee's class says.
pub fn xa_air_l_dual_tailargs(stk: Val, n: Val, dn: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        let h = if (pairp(e) && symbolp(head(e)) && (!head(e).is_none())) {
            symbol_to_string(head(e))
        } else {
            ""
        };
        let args = (if pairp(e) { tail(e) } else { None });
        if (!pairp(e)) {
            xa_air_l_dual_tailargs(rem, n, dn, acc)
        } else if (h == "if") {
            xa_air_l_dual_tailargs(xa_air_l_dual_push_all((if pairp(args) { tail(args) } else { None }), rem), n, dn, acc)
        } else if (h == "cond") {
            xa_air_l_dual_tailargs(xa_air_l_dual_body_lasts(args, rem), n, dn, acc)
        } else if (h == "case") {
            xa_air_l_dual_tailargs(xa_air_l_dual_body_lasts((if pairp(args) { tail(args) } else { None }), rem), n, dn, acc)
        } else if ((h == "progn") || (h == "and") || (h == "or")) {
            xa_air_l_dual_tailargs(xa_air_l_dual_push_last(args, rem), n, dn, acc)
        } else if ((h == "when") || (h == "unless") || (h == "let") || (h == "let*")) {
            xa_air_l_dual_tailargs(xa_air_l_dual_push_last((if pairp(args) { tail(args) } else { None }), rem), n, dn, acc)
        } else if ((h == "mv-let") || (h == "bind")) {
            xa_air_l_dual_tailargs(xa_air_l_dual_push_last((if (pairp(args) && pairp(tail(args))) { tail(tail(args)) } else { None }), rem), n, dn, acc)
        } else if al_truthy(&(xa_sb_has_p(h, dn))) {
            xa_air_l_dual_tailargs(rem, n, dn, xa_air_l_dual_occ_args(args, n, acc))
        } else {
            xa_air_l_dual_tailargs(rem, n, dn, acc)
        }
    }
}

/// Worklist `stk` plus the last form of each clause of `cls` that has a body (a test-only `cond` clause has none).
pub fn xa_air_l_dual_body_lasts(cls: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else if (pairp(head(cls)) && pairp(tail(head(cls)))) {
        xa_air_l_dual_body_lasts(tail(cls), cons(head(reverse(head(cls))), stk))
    } else {
        xa_air_l_dual_body_lasts(tail(cls), stk)
    }
}

/// Worklist `((form . bound))` of definition `d`: its last body form, with each parameter bound to `(index . guard)`.
pub fn xa_air_l_dual_tail_items(d: Val) -> Val {
    if pairp(nth(4, d)) {
        vec![
            cons(
                head(reverse(nth(4, d))),
                xa_air_l_dual_param_guards(nth(9, d), nth(6, d), 0, xa_air_l_dual_bind_names(nth(1, d), HashMap::new()))
            )
        ]
    } else {
        None
    }
}

/// Map `acc` plus each parameter name of `names` (from index `i`) bound to `(i . guard)` (guard `t` when it has none).
pub fn xa_air_l_dual_param_guards(names: Val, gs: Val, i: Val, acc: Val) -> Val {
    if (!pairp(names)) {
        acc
    } else {
        xa_air_l_dual_param_guards(tail(names), (if pairp(gs) { tail(gs) } else { None }), al_wrap((i + 1)), if stringp(head(names)) {
            xa_sb_put(
                head(names),
                cons(i, (if (pairp(gs) && stringp(head(gs))) { head(gs) } else { true })),
                acc
            )
        } else {
            acc
        })
    }
}

/// Map `acc` plus the binder names of `xs` (strings, symbols, `(name init)` or `((name type) init)` forms) bound to `t`.
pub fn xa_air_l_dual_bind_names(xs: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        xa_air_l_dual_bind_names(tail(xs), xa_air_l_dual_bind_one(head(xs), acc))
    }
}

/// Map `acc` plus the name binder `b` introduces.
pub fn xa_air_l_dual_bind_one(b: Val, acc: Val) -> Val {
    if stringp(b) {
        xa_sb_put(b, true, acc)
    } else if (symbolp(b) && (!b.is_none())) {
        xa_sb_put(symbol_to_string(b), true, acc)
    } else if pairp(b) {
        xa_air_l_dual_bind_one(head(b), acc)
    } else {
        acc
    }
}

/// Class of the values the worklist `stk` of `(form . bound)` items may return, joined onto `acc` (an index list, or
/// `'all`), given the definition names `dn` and the classes `cls`; `bound` maps the names in scope (a parameter to
/// `(index . guard)`, a clear `let` local to `('let init . bound)` (xa-air-l-dual-let-binds), any other binder to `t`),
/// which also shadow call heads.
pub fn xa_air_l_dual_class_p(stk: Val, dn: Val, cls: Val, acc: Val) -> Val {
    if (stk.is_none() || al_eq(acc, sym("all"))) {
        acc
    } else {
        let e = head(head(stk));
        let bd = tail(head(stk));
        let hd = if (pairp(e) && symbolp(head(e)) && (!head(e).is_none())) {
            symbol_to_string(head(e))
        } else {
            None
        };
        let bn = (if hd.is_none() { None } else { xa_bi_name(hd) });
        if (numberp(e) || f64p(e)) {
            sym("all")
        } else if symbolp(e) {
            let v = (if e.is_none() { None } else { xa_sb_get_val(symbol_to_string(e), bd) });
            if (pairp(v) && numberp(head(v))) {
                xa_air_l_dual_class_p(tail(stk), dn, cls, xa_air_l_dual_add_ix(head(v), acc))
            } else if (pairp(v) && al_eq(head(v), sym("let"))) {
                xa_air_l_dual_class_p(cons(tail(v), tail(stk)), dn, cls, acc)
            } else {
                sym("all")
            }
        } else if (hd.is_none() || al_truthy(&(xa_sb_has_p(hd, bd)))) {
            sym("all")
        } else if al_truthy(&(xa_sb_has_p(hd, dn))) {
            let c = xa_sb_get_val(hd, cls);
            if al_eq(c, sym("all")) {
                sym("all")
            } else {
                xa_air_l_dual_class_p(xa_air_l_dual_arg_items(c, tail(e), bd, tail(stk)), dn, cls, acc)
            }
        } else if al_truthy(&(xa_air_l_dual_fresh_op_p(bn))) {
            xa_air_l_dual_class_p(tail(stk), dn, cls, acc)
        } else if (bn == "f64") {
            xa_air_l_dual_class_p(if al_truthy(&(xa_air_l_dual_int_p(xa_air_l_nth_or_nil(e, 1), bd, dn))) {
                tail(stk)
            } else {
                cons(cons(xa_air_l_nth_or_nil(e, 1), bd), tail(stk))
            }, dn, cls, acc)
        } else {
            let ks = xa_air_l_dual_tails(e, bn, bd, dn);
            if al_eq(ks, sym("bad")) {
                sym("all")
            } else {
                xa_air_l_dual_class_p(xa_append_fast(ks, tail(stk)), dn, cls, acc)
            }
        }
    }
}

/// Index list `acc` with `i` added.
pub fn xa_air_l_dual_add_ix(i: Val, acc: Val) -> Val {
    if al_truthy(&(xa_air_l_dual_has_ix_p(i, acc))) {
        acc
    } else {
        cons(i, acc)
    }
}

/// True when index `i` is in list `xs`.
pub fn xa_air_l_dual_has_ix_p(i: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (head(xs) == i) {
        true
    } else {
        xa_air_l_dual_has_ix_p(i, tail(xs))
    }
}

/// Worklist `stk` plus an item for each argument of `args` at an index of `ix` (a callee may hand those back).
pub fn xa_air_l_dual_arg_items(ix: Val, args: Val, bd: Val, stk: Val) -> Val {
    if ix.is_none() {
        stk
    } else {
        xa_air_l_dual_arg_items(tail(ix), args, bd, cons(cons(xa_air_l_nth_or_nil(args, head(ix)), bd), stk))
    }
}

/// True for a builtin whose every result is a newly boxed float, or that never returns (`error`).
pub fn xa_air_l_dual_fresh_op_p(bn: Val) -> Val {
    (
        stringp(bn) &&
        (
            (bn == "f64+") ||
            (
                (bn == "f64-") ||
                (
                    (bn == "f64*") ||
                    (
                        (bn == "f64/") ||
                        (
                            (bn == "f64sqrt") ||
                            (
                                (bn == "f64-floor") ||
                                (
                                    (bn == "f64-ceil") ||
                                    (
                                        (bn == "f64-trunc") ||
                                        (
                                            (bn == "f64-vec-ref") ||
                                            (
                                                (bn == "f32-vec-ref") ||
                                                (
                                                    (bn == "f64-vec-dot") ||
                                                    (
                                                        (bn == "f32-vec-dot") ||
                                                        (
                                                            (bn == "f32-vec-dot-at") ||
                                                            (
                                                                (bn == "f64-vec-sum") ||
                                                                (
                                                                    (bn == "f32-vec-sum") ||
                                                                    (
                                                                        (bn == "ext-bytes-f32-dot-at") ||
                                                                        (
                                                                            (bn == "ext-bytes-f32-l2-at") ||
                                                                            (
                                                                                (bn == "__xa_raw_f64_ref") ||
                                                                                (
                                                                                    (bn == "bits->f64") ||
                                                                                    (
                                                                                        (bn == "bytes-f64-at") ||
                                                                                        (
                                                                                            (bn == "ffi-read-f64") ||
                                                                                            ((bn == "ffi-read-f32") || ((bn == "ffi-f64-dot-ptr") || (bn == "error")))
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
}

/// True when `x` is never a float (so `(f64 x)` boxes a new one rather than returning `x`): an integer literal, a
/// parameter guarded as an integer, or a fixnum builtin call (no local or user definition `dn` of that name).
pub fn xa_air_l_dual_int_p(x: Val, bd: Val, dn: Val) -> Val {
    if numberp(x) {
        true
    } else if symbolp(x) {
        let v = (if x.is_none() { None } else { xa_sb_get_val(symbol_to_string(x), bd) });
        (
            pairp(v) &&
            (numberp(head(v)) && ((tail(v) == "i64") || ((tail(v) == "fix") || (tail(v) == "int"))))
        )
    } else if (pairp(x) &&
        symbolp(head(x)) &&
        (!head(x).is_none()) &&
        (!(al_truthy(&(xa_sb_has_p(symbol_to_string(head(x)), bd))))) &&
        (al_truthy(&(xa_bi_alias_p(symbol_to_string(head(x))))) ||
            (!(al_truthy(&(xa_sb_has_p(symbol_to_string(head(x)), dn))))))) {
        let h = xa_bi_name(symbol_to_string(head(x)));
        (
            (h == "fx+") ||
            ((h == "fx-") || ((h == "fx*") || ((h == "fx/") || ((h == "fxmod") || (h == "len")))))
        )
    } else {
        None
    }
}

/// Worklist items for the values form `e` (builtin head name `bn`, bound names `bd`, definition names `dn`) may return,
/// or `'bad` for a form this walk does not follow.
pub fn xa_air_l_dual_tails(e: Val, bn: Val, bd: Val, dn: Val) -> Val {
    if (bn == "if") {
        if (xa_list_len(e) == 4) {
            vec![cons(nth(2, e), bd), cons(nth(3, e), bd)]
        } else {
            sym("bad")
        }
    } else if (bn == "cond") {
        xa_air_l_dual_clause_tails(tail(e), bd, true, None)
    } else if (bn == "case") {
        xa_air_l_dual_clause_tails((if pairp(tail(e)) { tail(tail(e)) } else { None }), bd, None, None)
    } else if (bn == "progn") {
        xa_air_l_dual_last(tail(e), bd)
    } else if ((bn == "when") || (bn == "unless")) {
        xa_air_l_dual_last((if pairp(tail(e)) { tail(tail(e)) } else { None }), bd)
    } else if ((bn == "let") || (bn == "let*")) {
        let body = (if pairp(tail(e)) { tail(tail(e)) } else { None });
        xa_air_l_dual_last(body, xa_air_l_dual_let_binds(nth(1, e), body, (bn == "let*"), bd, bd, dn))
    } else if ((bn == "mv-let") || (bn == "bind")) {
        xa_air_l_dual_last((if (xa_list_len(e) >= 3) { tail(tail(tail(e))) } else { None }), xa_air_l_dual_bind_names(nth(1, e), bd))
    } else if ((bn == "and") || (bn == "or")) {
        xa_air_l_dual_items(tail(e), bd, None)
    } else if (bn == "->>") {
        if (!pairp(tail(e))) {
            sym("bad")
        } else if tail(tail(e)).is_none() {
            vec![cons(nth(1, e), bd)]
        } else {
            let s = head(reverse(e));
            vec![cons((if symbolp(s) { vec![s] } else { s }), bd)]
        }
    } else {
        sym("bad")
    }
}

/// Items for the last forms of `cond` (`test-p`: a clause without a body yields its test) or `case` clauses `cls`.
pub fn xa_air_l_dual_clause_tails(cls: Val, bd: Val, test_p: Val, acc: Val) -> Val {
    if cls.is_none() {
        acc
    } else if ((!pairp(head(cls))) || ((!al_truthy(&(test_p))) && (!pairp(tail(head(cls)))))) {
        sym("bad")
    } else {
        xa_air_l_dual_clause_tails(tail(cls), bd, test_p, cons(cons(head(reverse(head(cls))), bd), acc))
    }
}

/// One item for the last form of body `forms`, or `'bad` when it is empty.
pub fn xa_air_l_dual_last(forms: Val, bd: Val) -> Val {
    if pairp(forms) {
        vec![cons(head(reverse(forms)), bd)]
    } else {
        sym("bad")
    }
}

/// Items for every form of `xs` (each operand of `and`/`or` may be its value).
pub fn xa_air_l_dual_items(xs: Val, bd: Val, acc: Val) -> Val {
    if pairp(xs) {
        xa_air_l_dual_items(tail(xs), bd, cons(cons(head(xs), bd), acc))
    } else {
        acc
    }
}

/// Bound map for the body `body` of a `let` (or, with `star`, a `let*`) with binders `bs`, extending `bd` (`bd0` is the
/// map outside the form): a binder clear in its scope (xa-air-l-dual-clear-p) maps to `('let init . bound)`, so a
/// result through it is its initial form's, any other to `t`.
pub fn xa_air_l_dual_let_binds(bs: Val, body: Val, star: Val, bd0: Val, bd: Val, dn: Val) -> Val {
    if (!pairp(bs)) {
        bd
    } else {
        let b = head(bs);
        let n = xa_air_l_dual_binder_name(b);
        let v = if (stringp(n) &&
                pairp(b) &&
                pairp(tail(b)) &&
                tail(tail(b)).is_none() &&
                al_truthy(&(xa_air_l_dual_clear_p(n, xa_append_fast(tail(bs), body), body, dn)))) {
            cons(sym("let"), cons(nth(1, b), (if al_truthy(&(star)) { bd } else { bd0 })))
        } else {
            true
        };
        xa_air_l_dual_let_binds(tail(bs), body, star, bd0, (if stringp(n) { xa_sb_put(n, v, bd) } else { bd }), dn)
    }
}

/// Name a binder (`name`, `(name init)` or `((name type) init)`) introduces, or nil.
pub fn xa_air_l_dual_binder_name(b: Val) -> Val {
    if stringp(b) {
        b
    } else if (symbolp(b) && (!b.is_none())) {
        symbol_to_string(b)
    } else if pairp(b) {
        xa_air_l_dual_binder_name(head(b))
    } else {
        None
    }
}

/// True when every occurrence of the variable named `n` in the forms `scope` (the later binders and the body) is a
/// tail result of `body` or a direct operand of an unboxed f64 builtin, so its object can leave only as the result. Any
/// other use, a rebinding included, counts against it.
pub fn xa_air_l_dual_clear_p(n: Val, scope: Val, body: Val, dn: Val) -> Val {
    (xa_air_l_dual_occ(scope, n, 0) == al_wrap((xa_air_l_dual_safe(scope, n, dn, 0) + xa_air_l_dual_tailc(xa_air_l_dual_push_last(body, None), n, 0))))
}

/// Occurrences of the symbol named `n` anywhere in the forms of worklist `stk`, onto `acc`.
pub fn xa_air_l_dual_occ(stk: Val, n: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if pairp(head(stk)) {
        xa_air_l_dual_occ(xa_air_l_dual_push_all(head(stk), tail(stk)), n, acc)
    } else if al_truthy(&(xa_air_l_dual_sym_is_p(head(stk), n))) {
        xa_air_l_dual_occ(tail(stk), n, al_wrap((acc + 1)))
    } else {
        xa_air_l_dual_occ(tail(stk), n, acc)
    }
}

/// Occurrences of the symbol named `n` in the forms of worklist `stk` as a direct operand of an f64 builtin that the
/// unboxed convention consumes unboxed (xa-air-l-rcc-f64-op-class) and that neither keeps nor returns it.
pub fn xa_air_l_dual_safe(stk: Val, n: Val, dn: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else if (!pairp(head(stk))) {
        xa_air_l_dual_safe(tail(stk), n, dn, acc)
    } else {
        let e = head(stk);
        let hd = (if (symbolp(head(e)) && (!head(e).is_none())) { symbol_to_string(head(e)) } else { None });
        let k = if (stringp(hd) &&
                (!(al_truthy(&(xa_sb_has_p(hd, dn))))) &&
                (xa_air_l_rcc_f64_op_class(xa_bi_name(hd), None) > 0)) {
            xa_air_l_dual_occ_args(tail(e), n, 0)
        } else {
            0
        };
        xa_air_l_dual_safe(xa_air_l_dual_push_all(e, tail(stk)), n, dn, al_wrap((acc + k)))
    }
}

/// Elements of `xs` that are the symbol named `n`, onto `acc`.
pub fn xa_air_l_dual_occ_args(xs: Val, n: Val, acc: Val) -> Val {
    if (!pairp(xs)) {
        acc
    } else {
        xa_air_l_dual_occ_args(tail(xs), n, (if al_truthy(&(xa_air_l_dual_sym_is_p(head(xs), n))) { al_wrap((acc + 1)) } else { acc }))
    }
}

/// True when `x` is the symbol named `n`.
pub fn xa_air_l_dual_sym_is_p(x: Val, n: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (symbol_to_string(x) == n)))
}

/// Tail results of the forms of worklist `stk` that are the symbol named `n`, onto `acc` (the tail positions of
/// xa-air-l-dual-tails).
pub fn xa_air_l_dual_tailc(stk: Val, n: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let e = head(stk);
        let rem = tail(stk);
        let h = if (pairp(e) && symbolp(head(e)) && (!head(e).is_none())) {
            symbol_to_string(head(e))
        } else {
            ""
        };
        let args = (if pairp(e) { tail(e) } else { None });
        if (!pairp(e)) {
            xa_air_l_dual_tailc(rem, n, (if al_truthy(&(xa_air_l_dual_sym_is_p(e, n))) { al_wrap((acc + 1)) } else { acc }))
        } else if (h == "if") {
            xa_air_l_dual_tailc(xa_air_l_dual_push_all((if pairp(args) { tail(args) } else { None }), rem), n, acc)
        } else if (h == "cond") {
            xa_air_l_dual_tailc(xa_air_l_dual_clause_lasts(args, rem), n, acc)
        } else if (h == "case") {
            xa_air_l_dual_tailc(xa_air_l_dual_clause_lasts((if pairp(args) { tail(args) } else { None }), rem), n, acc)
        } else if (h == "progn") {
            xa_air_l_dual_tailc(xa_air_l_dual_push_last(args, rem), n, acc)
        } else if ((h == "when") || (h == "unless") || (h == "let") || (h == "let*")) {
            xa_air_l_dual_tailc(xa_air_l_dual_push_last((if pairp(args) { tail(args) } else { None }), rem), n, acc)
        } else if ((h == "mv-let") || (h == "bind")) {
            xa_air_l_dual_tailc(xa_air_l_dual_push_last((if (pairp(args) && pairp(tail(args))) { tail(tail(args)) } else { None }), rem), n, acc)
        } else if ((h == "and") || (h == "or")) {
            xa_air_l_dual_tailc(xa_air_l_dual_push_all(args, rem), n, acc)
        } else if ((h == "->>") && pairp(args) && tail(args).is_none()) {
            xa_air_l_dual_tailc(cons(head(args), rem), n, acc)
        } else {
            xa_air_l_dual_tailc(rem, n, acc)
        }
    }
}

/// Worklist `stk` plus the last form of each clause of `cls` (its test when it has no body).
pub fn xa_air_l_dual_clause_lasts(cls: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else if pairp(head(cls)) {
        xa_air_l_dual_clause_lasts(tail(cls), cons(head(reverse(head(cls))), stk))
    } else {
        xa_air_l_dual_clause_lasts(tail(cls), stk)
    }
}

/// Worklist `stk` plus the last form of `forms`.
pub fn xa_air_l_dual_push_last(forms: Val, stk: Val) -> Val {
    if pairp(forms) {
        cons(head(reverse(forms)), stk)
    } else {
        stk
    }
}

/// Raw `f64` parameter budget for dual-entry analysis: 6 on Win64, 32 (Tier 1 + Tier 2) when W13-B is active, else 8.
pub fn xa_air_l_dual_fp_cap(cmod: Val) -> Val {
    if al_truthy(&(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod)))) {
        6
    } else if al_truthy(&(xa_air_w13b_mode_on_p(cmod))) {
        32
    } else {
        8
    }
}

/// Tier-1 FP register ceiling (non-self tailcalls demote Tier-2 callees to this limit): 6 Win64, 16 AArch64, 15 SysV.
pub fn xa_air_l_dual_t1_cap(cmod: Val) -> Val {
    let td = xa_cmod_target_desc(cmod);
    if al_truthy(&(xa_tgt_win64_abi_p(td))) {
        6
    } else if ((!td.is_none()) && al_truthy(&(xa_tgt_a64_p(td)))) {
        16
    } else {
        15
    }
}

/// Collect `!map` of definitions whose `rcc` carries more than `t1-cap` raw `f64` parameters.
// local
// !unique: acc: !map, -> !map
fn xa_air_l_dual_t2_cands(defs: Val, fs: Val, t1_cap: i64, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if defs.is_none() {
        acc
    } else {
        let nm = nth(0, head(defs));
        let rcc = (if stringp(nm) { xa_air_l_rcc_of(nm, fs) } else { None });
        xa_air_l_dual_t2_cands(tail(defs), fs, t1_cap, if (pairp(rcc) && pairp(head(rcc)) && (xa_air_l_dual_count_f64(head(rcc), 0) > t1_cap)) {
            map_put(acc, nm, true)
        } else {
            acc
        })
    }
}

/// Build per-function `!map` from `defs` and `sqs` (`fname -> (or sq t)`) so `xa-air-l-lower-def` skips re-scanning `body`.
// !unique: acc: !map, -> !map
pub fn xa_air_l_cw_setq_map(defs: Val, sqs: Val, acc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if (defs.is_none() || sqs.is_none()) {
        acc
    } else {
        let nm = nth(0, head(defs));
        let sq = head(sqs);
        xa_air_l_cw_setq_map(tail(defs), tail(sqs), (if stringp(nm) { map_put(acc, nm, (if sq.is_none() { true } else { sq })) } else { acc }))
    }
}

/// Push pair elements of a (possibly improper) list onto a worklist, skipping atoms with zero allocation.
pub fn xa_air_l_rcc_push_items(e: Val, stk: Val) -> Val {
    if pairp(e) {
        xa_air_l_rcc_push_items(tail(e), (if pairp(head(e)) { cons(head(e), stk) } else { stk }))
    } else {
        stk
    }
}

/// Possibly-tail positions of an expression list body: push its last proper element without reversing.
pub fn xa_air_l_rcc_push_last(body: Val, stk: Val) -> Val {
    if (!pairp(body)) {
        stk
    } else if pairp(tail(body)) {
        xa_air_l_rcc_push_last(tail(body), stk)
    } else {
        cons(head(body), stk)
    }
}

/// Demote Tier-2 (`> t1-cap`) raw `f64` parameters on any callee reached by a non-self tail call in `defs`.
pub fn xa_air_l_dual_demote_t2_tails(defs: Val, fs: Val, t1_cap: Val) -> Val {
    let cands = xa_air_l_dual_t2_cands(defs, fs, t1_cap, HashMap::new());
    if (cands.len() == 0) {
        fs
    } else {
        let tmap = xa_air_l_rcc_tail_map(defs, cands, None, HashMap::new());
        let ks = map_keys(tmap);
        xa_air_l_dual_demote_t2_loop(ks, tmap, t1_cap, fs)
    }
}

/// Helper loop for xa-air-l-dual-demote-t2-tails: cap raw `f64` params of non-self tail-called callees at `t1-cap`.
pub fn xa_air_l_dual_demote_t2_loop(ks: Val, tmap: Val, t1_cap: Val, fs: Val) -> Val {
    if ks.is_none() {
        fs
    } else {
        let nm = head(ks);
        let callers = xa_sb_get_val(nm, tmap);
        let non_self = (if (!callers.is_none()) { xa_air_l_dual_has_other_key_p(map_keys(callers), nm) } else { None });
        let rcc = (if al_truthy(&(non_self)) { xa_air_l_rcc_of(nm, fs) } else { None });
        if (pairp(rcc) && pairp(head(rcc)) && (xa_air_l_dual_count_f64(head(rcc), 0) > t1_cap)) {
            let sig = xa_sb_get_val(nm, fs);
            let nptys = xa_air_l_rcc_cap_ptys(head(rcc), t1_cap, None);
            let nrcc = cons(nptys, tail(rcc));
            let nsig = vec![nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), nrcc];
            xa_air_l_dual_demote_t2_loop(tail(ks), tmap, t1_cap, xa_sb_put(nm, nsig, fs))
        } else {
            xa_air_l_dual_demote_t2_loop(tail(ks), tmap, t1_cap, fs)
        }
    }
}

/// True when list `ks` contains a name other than `self`.
pub fn xa_air_l_dual_has_other_key_p(ks: Val, self_: Val) -> Val {
    if ks.is_none() {
        None
    } else if (!(head(ks) == self_)) {
        true
    } else {
        xa_air_l_dual_has_other_key_p(tail(ks), self_)
    }
}

/// Count `"f64"` entries in representation list `ptys`.
pub fn xa_air_l_dual_count_f64(ptys: Val, acc: Val) -> Val {
    if ptys.is_none() {
        acc
    } else if (head(ptys) == "f64") {
        xa_air_l_dual_count_f64(tail(ptys), al_wrap((acc + 1)))
    } else {
        xa_air_l_dual_count_f64(tail(ptys), acc)
    }
}

/// Audited cold-block noreturn error routines eligible for B3 box-at-sink (never store or return their argument).
pub fn xa_air_dual_b3_sinks() -> Val {
    vec![
        "rt_err_expects",
        "rt_err_len_type",
        "rt_err_i64_val",
        "rt_err_type",
        "rt_err_not_num",
        "rt_err_not_str",
        "rt_err_not_vec",
        "rt_err_pair",
        "rt_err_arity",
        "rt_err_notfn",
        "rt_err_i64raw_ovf"
    ]
}

/// True when `name` is in the audited B3 cold-sink table.
pub fn xa_air_dual_b3_sink_p(name: Val) -> Val {
    xa_air_dual_str_mem_p(name, xa_air_dual_b3_sinks())
}

/// True when string `s` appears in string list `xs`.
pub fn xa_air_dual_str_mem_p(s: Val, xs: Val) -> Val {
    if xs.is_none() {
        None
    } else if (s == head(xs)) {
        true
    } else {
        xa_air_dual_str_mem_p(s, tail(xs))
    }
}

/// True when single convention atom `x` (symbol or string) equals `tag`.
pub fn xa_air_int_conv_atom_p(x: Val, tag: Val) -> Val {
    if symbolp(x) {
        (symbol_to_string(x) == tag)
    } else if stringp(x) {
        (x == tag)
    } else {
        None
    }
}

/// True when convention descriptor `conv` (symbol, string, or list of them) includes `tag`.
pub fn xa_air_int_conv_has_p(conv: Val, tag: Val) -> Val {
    if conv.is_none() {
        None
    } else if pairp(conv) {
        if al_truthy(&(xa_air_int_conv_atom_p(head(conv), tag))) {
            true
        } else {
            xa_air_int_conv_has_p(tail(conv), tag)
        }
    } else {
        xa_air_int_conv_atom_p(conv, tag)
    }
}

/// True when RA target `target` is AArch64.
pub fn xa_air_int_a64_p(target: Val) -> Val {
    (vecp(target) && (xa_air_ra_tgt_name(target) == "aarch64"))
}

/// True when RA target `target` is Windows x64 (`xmm0..xmm5` only).
pub fn xa_air_int_win64_p(target: Val) -> Val {
    (
        vecp(target) &&
        ((xa_air_ra_tgt_name(target) == "x86-64") && (xa_list_len(xa_air_ra_tgt_fp(target)) <= 6))
    )
}

/// True when any representation in `reps` is SIMD (disqualifies scalar `raw-f64-v2` layout).
pub fn xa_air_int_has_simd_p(reps: Val) -> Val {
    if reps.is_none() {
        None
    } else if al_eq(xa_air_ra_rep_kind(xa_air_ra_norm_rep(head(reps))), sym("simd")) {
        true
    } else {
        xa_air_int_has_simd_p(tail(reps))
    }
}

/// GPR argument registers the direct conventions fill before TC `extra-args` (8 on AArch64, 6 on x86-64).
pub fn xa_air_int_gpr_arg_count(target: Val) -> Val {
    if al_truthy(&(xa_air_int_a64_p(target))) {
        8
    } else {
        6
    }
}

/// FP argument registers the legacy conventions fill before TC `extra-args`: the first 8 FP registers of `target`, or
/// all of them when it has fewer (6 on Win64).
pub fn xa_air_int_fp_arg_count(target: Val) -> Val {
    let n = xa_list_len(xa_air_ra_tgt_fp(target));
    if (n < 8) {
        n
    } else {
        8
    }
}

/// FP argument register count under `raw-f64-v2`: 16 on AArch64 (`d0..d7, d16..d23`), 15 on x86-64 SysV
/// (`xmm0..xmm14`), 6 on Win64.
pub fn xa_air_int_fp_v2_count(target: Val) -> Val {
    if al_truthy(&(xa_air_int_win64_p(target))) {
        6
    } else if al_truthy(&(xa_air_int_a64_p(target))) {
        16
    } else {
        let n = xa_list_len(xa_air_ra_tgt_fp(target));
        if (n < 15) {
            n
        } else {
            15
        }
    }
}

/// Argument entries `(gpr I)`, `(fp REG)` or `(extra E RK)` of the ordered reps `reps` under legacy conventions.
pub fn xa_air_int_arg_entries(reps: Val, target: Val, gidx: Val, fidx: Val, eidx: Val, acc: Val) -> Val {
    if reps.is_none() {
        acc
    } else {
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(head(reps)));
        let fp_p = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
        if (al_truthy(&(fp_p)) && (fidx < xa_air_int_fp_arg_count(target))) {
            xa_air_int_arg_entries(tail(reps), target, gidx, al_wrap((fidx + 1)), eidx, cons(vec![sym("fp"), nth(fidx, xa_air_ra_tgt_fp(target))], acc))
        } else if al_truthy(&(fp_p)) {
            xa_air_int_arg_entries(tail(reps), target, gidx, al_wrap((fidx + 1)), al_wrap((eidx + (if al_eq(rk, sym("simd")) { 2 } else { 1 }))), cons(vec![sym("extra"), eidx, rk], acc))
        } else if (gidx < xa_air_int_gpr_arg_count(target)) {
            xa_air_int_arg_entries(tail(reps), target, al_wrap((gidx + 1)), fidx, eidx, cons(vec![sym("gpr"), gidx], acc))
        } else {
            xa_air_int_arg_entries(tail(reps), target, al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), cons(vec![sym("extra"), eidx, sym("gpr")], acc))
        }
    }
}

/// Argument entries under `raw-f64-v2`: Tier-1 FP regs up to `fcap`, Tier-2 `(tier2 J)` for `fcap..31`, `(boxed)` >= 32.
pub fn xa_air_int_arg_entries_v2(reps: Val, target: Val, fcap: Val, gcap: Val, gidx: Val, fidx: Val, t2idx: Val, eidx: Val, acc: Val) -> Val {
    if reps.is_none() {
        cons(acc, t2idx)
    } else {
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(head(reps)));
        let fp_p = al_eq(rk, sym("fp"));
        if (al_truthy(&(fp_p)) && (fidx < fcap)) {
            xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1)), t2idx, eidx, cons(vec![sym("fp"), nth(fidx, xa_air_ra_tgt_fp(target))], acc))
        } else if (al_truthy(&(fp_p)) && (fidx < 32)) {
            xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1)), al_wrap((t2idx + 1)), eidx, cons(vec![sym("tier2"), t2idx], acc))
        } else if al_truthy(&(fp_p)) {
            xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1)), t2idx, eidx, cons(vec![sym("boxed")], acc))
        } else if (gidx < gcap) {
            xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, al_wrap((gidx + 1)), fidx, t2idx, eidx, cons(vec![sym("gpr"), gidx], acc))
        } else {
            xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, al_wrap((gidx + 1)), fidx, t2idx, al_wrap((eidx + 1)), cons(vec![sym("extra"), eidx, sym("gpr")], acc))
        }
    }
}

/// Result entries `(gpr R)`, `(fp REG)`, `(mv-root K)` or overflow markers of ordered result reps `reps`.
pub fn xa_air_int_ret_entries_ex(reps: Val, target: Val, raw_mv_p: Val, fret_cap: Val, gidx: Val, fidx: Val, acc: Val) -> Val {
    if reps.is_none() {
        acc
    } else {
        let rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(head(reps)));
        let fp_p = (al_eq(rk, sym("fp")) || al_eq(rk, sym("simd")));
        let trets = xa_air_ra_tgt_rets(target);
        if al_truthy(&(fp_p)) {
            xa_air_int_ret_entries_ex(tail(reps), target, raw_mv_p, fret_cap, gidx, al_wrap((fidx + 1)), cons(
                if (fidx < fret_cap) {
                    vec![sym("fp"), nth(fidx, xa_air_ra_tgt_fp(target))]
                } else {
                    vec![sym("fp-overflow"), fidx]
                },
                acc
            ))
        } else if (gidx < xa_list_len(trets)) {
            xa_air_int_ret_entries_ex(tail(reps), target, raw_mv_p, fret_cap, al_wrap((gidx + 1)), fidx, cons(vec![sym("gpr"), nth(gidx, trets)], acc))
        } else if al_truthy(&(raw_mv_p)) {
            xa_air_int_ret_entries_ex(tail(reps), target, raw_mv_p, fret_cap, al_wrap((gidx + 1)), fidx, cons(vec![sym("gpr-overflow"), gidx], acc))
        } else {
            xa_air_int_ret_entries_ex(tail(reps), target, raw_mv_p, fret_cap, al_wrap((gidx + 1)), fidx, cons(vec![sym("mv-root"), al_wrap((gidx - xa_list_len(trets)))], acc))
        }
    }
}

/// Legacy wrapper for xa-air-int-ret-entries-ex.
pub fn xa_air_int_ret_entries(reps: Val, target: Val, gidx: Val, fidx: Val, acc: Val) -> Val {
    xa_air_int_ret_entries_ex(reps, target, None, xa_air_int_fp_arg_count(target), gidx, fidx, acc)
}

/// Layout `(args-vec rets-vec (n-fp-reg m-tier2 n-fp-ret))` of a signature under convention `conv` (`legacy`,
/// `raw-f64-v2`, `raw-mv`, or a list of conventions). SIMD params or Win64 keep legacy argument layout.
pub fn xa_air_int_arg_layout(target: Val, conv: Val, preps: Val, rreps: Val) -> Val {
    let v2_req = xa_air_int_conv_has_p(conv, "raw-f64-v2");
    let v2_p = if al_truthy(&(v2_req)) {
        ((!al_truthy(&(xa_air_int_win64_p(target)))) && (!al_truthy(&(xa_air_int_has_simd_p(preps)))))
    } else {
        None
    };
    let rmv_p = xa_air_int_conv_has_p(conv, "raw-mv");
    let fcap = if al_truthy(&(v2_p)) {
        xa_air_int_fp_v2_count(target)
    } else {
        xa_air_int_fp_arg_count(target)
    };
    let fret_cap = xa_air_int_fp_arg_count(target);
    let ares = if al_truthy(&(v2_p)) {
        xa_air_int_arg_entries_v2(preps, target, fcap, xa_air_int_gpr_arg_count(target), 0, 0, 0, 0, None)
    } else {
        cons(xa_air_int_arg_entries(preps, target, 0, 0, 0, None), 0)
    };
    let arents = xa_air_list_to_vec(reverse(head(ares)));
    let m_t2 = tail(ares);
    let rrents = xa_air_list_to_vec(reverse(xa_air_int_ret_entries_ex(rreps, target, rmv_p, fret_cap, 0, 0, None)));
    vec![arents, rrents, vec![fcap, m_t2, fret_cap]]
}

/// Argument entry of position `pos` in layout `lay`.
pub fn xa_air_int_arg_slot(lay: Val, pos: Val) -> Val {
    al_vec_ref(nth(0, lay), pos)
}

/// Result entry of position `pos` in layout `lay`.
pub fn xa_air_int_ret_slot(lay: Val, pos: Val) -> Val {
    al_vec_ref(nth(1, lay), pos)
}

/// Number of Tier-2 outgoing/incoming stack slots in layout `lay` (0 when nil or legacy).
pub fn xa_air_int_tier2_count(lay: Val) -> Val {
    if lay.is_none() {
        0
    } else {
        nth(1, nth(2, lay))
    }
}

/// 16-byte aligned stack area in bytes for `m` Tier-2 8-byte slots (0 when `m <= 0`).
pub fn xa_air_int_tier2_bytes(m: Val) -> Val {
    if (m <= 0) {
        0
    } else {
        al_wrap((al_wrap(al_div(al_wrap((al_wrap((m * 8)) + 15)), 16)) * 16))
    }
}

/// True when the `fidx`-th FP/SIMD-class argument travels in an FP register under layout `lay` (nil: today's rule).
pub fn xa_air_int_fp_arg_reg_p(lay: Val, fidx: Val) -> bool {
    (fidx < (if lay.is_none() { 8 } else { nth(0, nth(2, lay)) }))
}

/// True when the `fidx`-th FP/SIMD-class result returns in an FP register under layout `lay` (nil: today's rule).
pub fn xa_air_int_fp_ret_reg_p(lay: Val, fidx: Val) -> bool {
    (fidx < (if lay.is_none() { 8 } else { nth(2, nth(2, lay)) }))
}

/// Extract the `(convs (params ...) (rets ...))` payload of an instruction or terminator's `(attr abi ...)` clause.
pub fn xa_air_int_abi_attr(ins: Val) -> Val {
    let tag = (if vecp(ins) { ins[0] } else { (if pairp(ins) { head(ins) } else { None }) });
    if tag.is_none() {
        None
    } else {
        let attrs = (if al_eq(tag, sym("air-inst")) { xa_air_inst_attrs(ins) } else { (if al_eq(tag, sym("air-term")) { xa_air_term_attrs(ins) } else { None }) });
        let av = (if attrs.is_none() { None } else { xa_air_v_get_attr(attrs, "abi") });
        if (pairp(av) && pairp(tail(av))) {
            tail(av)
        } else {
            None
        }
    }
}

/// True when call instruction `ins` carries a `raw-mv` ABI clause.
pub fn xa_air_int_call_raw_mv_p(ins: Val) -> Val {
    let abi = xa_air_int_abi_attr(ins);
    (if pairp(abi) { xa_air_int_conv_has_p(nth(0, abi), "raw-mv") } else { None })
}

/// True when AIR function `air-fn` carries the `raw-mv` attribute.
pub fn xa_air_int_fn_raw_mv_p(air_fn: Val) -> Val {
    if pairp(air_fn) {
        if al_eq(head(air_fn), sym("air-fn")) {
            xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "raw-mv")
        } else {
            None
        }
    } else {
        None
    }
}

/// True when AIR function `air-fn` carries the `raw-f64-v2` attribute.
pub fn xa_air_int_fn_v2_p(air_fn: Val) -> Val {
    if pairp(air_fn) {
        if al_eq(head(air_fn), sym("air-fn")) {
            xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "raw-f64-v2")
        } else {
            None
        }
    } else {
        None
    }
}

/// Layout a call-side consumer derives from the call instruction `ins` alone (its `(attr abi ...)` clause), or nil
/// for today's legacy convention.
pub fn xa_air_int_call_layout(ins: Val, target: Val) -> Val {
    let abi = xa_air_int_abi_attr(ins);
    if (abi.is_none() || (!vecp(target))) {
        None
    } else {
        let convs = nth(0, abi);
        let preps = if (pairp(nth(1, abi)) && al_eq(head(nth(1, abi)), sym("params"))) {
            tail(nth(1, abi))
        } else {
            None
        };
        let rreps = if (pairp(nth(2, abi)) && al_eq(head(nth(2, abi)), sym("rets"))) {
            tail(nth(2, abi))
        } else {
            None
        };
        xa_air_int_arg_layout(target, convs, preps, rreps)
    }
}

/// Declared types of the AIR parameters `params` (untyped ones as "val"), onto `acc` (reversed).
pub fn xa_air_int_param_types(params: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let pty = xa_air_v_param_type(head(params));
        xa_air_int_param_types(tail(params), cons((if pty.is_none() { "val" } else { pty }), acc))
    }
}

/// Representations of the entry-block parameter vreg ids `params` in `vregs` (unknown ones as "val"), onto `acc`.
pub fn xa_air_int_mfn_param_reps(vregs: Val, params: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        let rep = xa_air_ra_vid_rep(vregs, head(params));
        xa_air_int_mfn_param_reps(vregs, tail(params), cons((if rep.is_none() { "val" } else { rep }), acc))
    }
}

/// Convention list derived from an AIR function's attributes (`raw-f64-v2` and/or `raw-mv`, or `'legacy`).
pub fn xa_air_int_fn_conv(attrs: Val) -> Val {
    let c0 = (if al_truthy(&(xa_air_v_has_attr_p(attrs, "raw-mv"))) { vec![sym("raw-mv")] } else { None });
    let c1 = if al_truthy(&(xa_air_v_has_attr_p(attrs, "raw-f64-v2"))) {
        cons(sym("raw-f64-v2"), c0)
    } else {
        c0
    };
    if c1.is_none() {
        sym("legacy")
    } else {
        c1
    }
}

/// Layout of the own signature of `fn` (an AIR function: parameters and results; an RA `ra-mfn`: its entry-block
/// parameters and function attributes from slot 6) under `target`, read by entry, return and RA-preference consumers;
/// nil without a function or target.
pub fn xa_air_int_fn_layout(fn_: Val, target: Val) -> Val {
    if (!vecp(target)) {
        None
    } else if (pairp(fn_) && al_eq(head(fn_), sym("air-fn"))) {
        xa_air_int_arg_layout(target, xa_air_int_fn_conv(xa_air_fn_attrs(fn_)), reverse(xa_air_int_param_types(xa_air_fn_params(fn_), None)), xa_air_fn_rets(fn_))
    } else if (vecp(fn_) && (fn_.len() > 3) && al_eq(fn_[0], sym("ra-mfn"))) {
        let blks = fn_[3];
        let preps = if (blks.len() > 0) {
            reverse(xa_air_int_mfn_param_reps(fn_[2], blks[0][3], None))
        } else {
            None
        };
        let attrs = (if (fn_.len() > 6) { fn_[6] } else { None });
        let conv = xa_air_int_fn_conv(attrs);
        xa_air_int_arg_layout(target, conv, preps, None)
    } else {
        None
    }
}

/// Layout a block terminator `tm` (op `tm-op`) passes its operands under: the function's own layout `fn-lay` for `ret`,
/// the call layout for `tailcall` / `tailcall.u`, else nil (today's convention).
pub fn xa_air_int_term_layout(tm: Val, tm_op: Val, fn_lay: Val, target: Val) -> Val {
    if (tm_op == "ret") {
        fn_lay
    } else if ((tm_op == "tailcall") || (tm_op == "tailcall.u")) {
        xa_air_int_call_layout(tm, target)
    } else {
        None
    }
}

/// Format ordered `(POS REP CLASS LOC)` rows for parameter or result vector `svec` and rep list `reps`.
pub fn xa_air_dual_desc_rows(reps: Val, svec: Val, pos: Val, acc: Val) -> Val {
    if (reps.is_none() || (pos >= svec.len())) {
        reverse(acc)
    } else {
        let slot = al_vec_ref(svec, pos);
        let cls = head(slot);
        let loc = (if al_eq(cls, sym("extra")) { vec![nth(1, slot), nth(2, slot)] } else { (if pairp(tail(slot)) { nth(1, slot) } else { None }) });
        xa_air_dual_desc_rows(tail(reps), svec, al_wrap((pos + 1)), cons(vec![pos, head(reps).to_string(), cls, loc], acc))
    }
}

/// Stage-0 32-bit FNV-1a hash of string `s` starting from seed `h` (used for deterministic 16-hex worker-sym aliases).
pub fn xa_air_dual_fnv32(s: Val, i: Val, n: Val, h: Val) -> Val {
    if (i >= n) {
        h
    } else {
        xa_air_dual_fnv32(s, al_wrap((i + 1)), n, (((h ^ al_at(s, i)) * 16777619) & 4294967295))
    }
}

/// Format unsigned 32-bit integer `v` as 8 lowercase hex characters.
pub fn xa_air_dual_hex8(v: Val, i: Val, acc: Val) -> Val {
    if (i >= 8) {
        acc
    } else {
        let d = ((v >> (al_wrap((al_wrap((7 - i)) * 4)) & 63)) & 15);
        let ch = (&"0123456789abcdef"[d..al_wrap((d + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        xa_air_dual_hex8(v, al_wrap((i + 1)), concat(acc, ch))
    }
}

/// Extract `(dropped-guards ...)` list recorded by `xa-air-l-worker-drop-guards` on `attrs`, or nil if none.
pub fn xa_air_dual_dropped_guards(attrs: Val) -> Val {
    if (!pairp(attrs)) {
        None
    } else if (pairp(head(attrs)) && (head(head(attrs)).to_string() == "dropped-guards")) {
        tail(head(attrs))
    } else {
        xa_air_dual_dropped_guards(tail(attrs))
    }
}

/// Extract explicit `(worker-sym "...")` attribute from `attrs`, or nil.
pub fn xa_air_dual_attr_wsym(attrs: Val) -> Val {
    if (!pairp(attrs)) {
        None
    } else if (pairp(head(attrs)) &&
        pairp(tail(head(attrs))) &&
        (head(head(attrs)).to_string() == "worker-sym") &&
        stringp(nth(1, head(attrs)))) {
        nth(1, head(attrs))
    } else {
        xa_air_dual_attr_wsym(tail(attrs))
    }
}

/// Derive hidden global worker alias `__air_w_<h16>_<name>` from worker function `fn`, target `tgt`, reps and dropped
/// guard set (uses explicit `(worker-sym ...)` attr when already attached).
pub fn xa_air_dual_worker_sym(fn_: Val, target: Val, preps: Val, rreps: Val, dropped: Val) -> Val {
    let ex = xa_air_dual_attr_wsym(xa_air_fn_attrs(fn_));
    if stringp(ex) {
        ex
    } else {
        let nm = xa_air_fn_name(fn_);
        let base = if ((nm.len() >= 14) &&
                al_truthy(&(string_eq_at(nm, 0, "__air_lam_"))) &&
                al_truthy(&(string_eq_at(nm, al_wrap((nm.len() - 4)), "_f64")))) {
            (&nm[10..al_wrap((nm.len() - 4))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            nm
        };
        let tstr = (if (pairp(target) && (xa_list_len(target) > 0)) { head(target).to_string() } else { "x64" });
        let canon = xa_std_format_sexp(vec![tstr, base, preps, rreps, dropped]);
        let n = canon.len();
        let h1 = xa_air_dual_fnv32(canon, 0, n, 2166136261);
        let h2 = xa_air_dual_fnv32(canon, 0, n, 3735928559);
        let h16 = concat(xa_air_dual_hex8(h1, 0, ""), xa_air_dual_hex8(h2, 0, ""));
        concat("__air_w_", concat(h16, concat("_", base)))
    }
}

/// Build exact Section 7.4 emitter-produced `(abi-desc "<worker-sym>" (params (POS REP CLASS LOC) ...) (rets ...)
/// (dropped-guards (I FACT) ...))` records for finalized internal `"closed-world"` workers of verified `lmod`.
pub fn xa_air_dual_abi_desc_records(fns: Val, target: Val, acc: Val) -> Val {
    if fns.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(fns);
        let is_w = if pairp(fn_) {
            if al_eq(head(fn_), sym("air-fn")) {
                if al_truthy(&(xa_air_v_has_attr_p(xa_air_fn_attrs(fn_), "closed-world"))) {
                    (xa_air_fn_blocks(fn_).len() > 0)
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        };
        if (!al_truthy(&(is_w))) {
            xa_air_dual_abi_desc_records(tail(fns), target, acc)
        } else {
            let lay = xa_air_int_fn_layout(fn_, target);
            let preps = reverse(xa_air_int_param_types(xa_air_fn_params(fn_), None));
            let rreps = xa_air_fn_rets(fn_);
            let prows = xa_air_dual_desc_rows(preps, nth(0, lay), 0, None);
            let rrows = xa_air_dual_desc_rows(rreps, nth(1, lay), 0, None);
            let dropped = xa_air_dual_dropped_guards(xa_air_fn_attrs(fn_));
            let wsym = xa_air_dual_worker_sym(fn_, target, preps, rreps, dropped);
            let rec = vec![
                sym("abi-desc"),
                wsym,
                cons(sym("params"), prows),
                cons(sym("rets"), rrows),
                cons(sym("dropped-guards"), dropped)
            ];
            xa_air_dual_abi_desc_records(tail(fns), target, cons(rec, acc))
        }
    }
}

/// Extract the serialized `abi-desc` payload string from an XAO1 text object (XAO7 stays unmodified until W13-Z), or nil.
pub fn xa_air_dual_abi_desc_extract(xao7_p: Val, obj: Val) -> Val {
    if ((!stringp(obj)) || al_truthy(&(xao7_p))) {
        None
    } else {
        let p = string_find(obj, "\n;; ABI-DESC ", 0);
        if (p.is_none() || (p < 0)) {
            None
        } else {
            let s = al_wrap((p + 13));
            let e = string_find(obj, "\n", s);
            if (e.is_none() || (e < 0)) {
                (&obj[s..obj.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                (&obj[s..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }
        }
    }
}

/// XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) of module `cmod` extended with one `(abi-desc ...)` record per
/// finalized, verified `"closed-world"` worker of AIR-L module `lmod`; XAO7 is left unmodified until W13-Z adds the named
/// section to `xal-xao7-sec-names` so `xal-decode-xao2` / `alien-link` always see valid XAO7 headers.
pub fn xa_air_dual_abi_desc(cmod: Val, lmod: Val, xao7_p: Val, obj: Val) -> Val {
    if (al_truthy(&(xao7_p)) ||
        lmod.is_none() ||
        (!(pairp(lmod) && al_eq(head(lmod), sym("air-mod")))) ||
        (!stringp(obj))) {
        obj
    } else {
        let td = (if cmod.is_none() { None } else { xa_cmod_target_desc(cmod) });
        let tgt = if ((!td.is_none()) && al_truthy(&(xa_tgt_a64_p(td)))) {
            xa_air_ra_target_a64()
        } else {
            xa_air_ra_target_for_x64_td(td)
        };
        let recs = xa_air_dual_abi_desc_records(xa_air_mod_funcs(lmod), tgt, None);
        if recs.is_none() {
            obj
        } else {
            let vok = (
                (!al_truthy(&(xa_air_err_p(xa_air_verify_mod(lmod))))) &&
                xa_air_w13b_verify_abi_mod(lmod).is_none()
            );
            if (!al_truthy(&(vok))) {
                obj
            } else {
                concat(obj, concat("\n;; ABI-DESC ", concat(xa_std_format_sexp(recs), "\n")))
            }
        }
    }
}

/// Safe map lookup returning nil when key `k` is absent from map `m`.
pub fn xa_air_w13b_mget(m: Val, k: Val) -> Val {
    if ((!m.is_none()) && m.contains_key(k)) {
        m.get(k)
    } else {
        None
    }
}

/// True when function `fn` has an attribute that disqualifies closed-world `raw-mv` / `raw-f64-v2` promotion.
pub fn xa_air_w13b_fn_esc_attr_p(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    al_or(
        xa_air_v_has_attr_p(attrs, "entry"),
        || al_or(
            xa_air_v_has_attr_p(attrs, "ffi-export"),
            || al_or(
                xa_air_v_has_attr_p(attrs, "prof"),
                || al_or(
                    xa_air_v_has_attr_p(attrs, "prof-id"),
                    || al_or(
                        xa_air_v_has_attr_p(attrs, "no-tc"),
                        || al_or(xa_air_v_has_attr_p(attrs, "isr"), || xa_air_v_has_attr_p(attrs, "abi-entry"))
                    )
                )
            )
        )
    )
}

/// Record any symbol operands referencing module functions in a flat operand list `ops` into `!map` `esc`.
// local
// !unique: esc: !map, -> !map
fn xa_air_w13b_esc_flat_u(ops: Val, fm: Val, esc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ops.is_none() {
        esc
    } else {
        let op = head(ops);
        if al_eq(xa_air_v_op_tag(op), sym("imm-sym")) {
            let s = xa_air_v_op_arg1(op).to_string();
            xa_air_w13b_esc_flat_u(tail(ops), fm, (if fm.contains_key(s) { map_put(esc, s, true) } else { esc }))
        } else {
            xa_air_w13b_esc_flat_u(tail(ops), fm, esc)
        }
    }
}

/// Record any symbol operands referencing module functions in `ops` (including `blk-ref`/`sw-arm` args) into `!map` `esc`.
// local
// !unique: esc: !map, -> !map
fn xa_air_w13b_esc_ops_u(ops: Val, fm: Val, esc: HashMap<Val, Val>) -> HashMap<Val, Val> {
    if ops.is_none() {
        esc
    } else {
        let op = head(ops);
        let tag = xa_air_v_op_tag(op);
        if al_eq(tag, sym("imm-sym")) {
            let s = xa_air_v_op_arg1(op).to_string();
            xa_air_w13b_esc_ops_u(tail(ops), fm, (if fm.contains_key(s) { map_put(esc, s, true) } else { esc }))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_w13b_esc_ops_u(tail(ops), fm, xa_air_w13b_esc_flat_u(xa_air_v_op_arg2(op), fm, esc))
        } else if (al_eq(tag, sym("sw-arm")) && al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), sym("blk-ref"))) {
            xa_air_w13b_esc_ops_u(tail(ops), fm, xa_air_w13b_esc_flat_u(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), fm, esc))
        } else {
            xa_air_w13b_esc_ops_u(tail(ops), fm, esc)
        }
    }
}

/// Fused in-place `!map` module/block/instruction scanner for W13-B (zero per-instruction state-list allocations).
// local
// !unique: esc: !map, nstail: !map, tedges: !map, bad_mv: !map
fn xa_air_w13b_scan_u(funcs: Val, blks: Val, b: i64, nb: i64, insts: Val, i: i64, ni: i64, fname: Val, fm: Val, esc: HashMap<Val, Val>, nstail: HashMap<Val, Val>, tedges: HashMap<Val, Val>, bad_mv: HashMap<Val, Val>) -> Val {
    if (i < ni) {
        let ins = al_vec_ref(insts, i);
        let isv = vecp(ins);
        let op0 = (if al_truthy(&(isv)) { ins[2] } else { xa_air_inst_op(ins) });
        let op = (if stringp(op0) { op0 } else { op0.to_string() });
        let args = (if al_truthy(&(isv)) { ins[3] } else { xa_air_inst_args(ins) });
        let is_dir = ((op == "call") || (op == "call.u"));
        let cname = if (al_truthy(&(is_dir)) && pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(args)).to_string()
        } else {
            None
        };
        let esc1: HashMap<Val, Val> = xa_air_w13b_esc_ops_u((if al_truthy(&(is_dir)) { (if pairp(args) { tail(args) } else { None }) } else { args }), fm, esc); // !unique
        let callee = (if cname.is_none() { None } else { fm.get(cname) });
        let esc2: HashMap<Val, Val> = if ((!callee.is_none()) && (!(xa_list_len(tail(args)) == xa_list_len(xa_air_fn_params(callee))))) {
            map_put(esc1, cname, true)
        } else {
            esc1
        }; // !unique
        let bad1: HashMap<Val, Val> = if (!callee.is_none()) {
            {
                let crets = xa_air_fn_rets(callee);
                if (pairp(crets) &&
                    pairp(tail(crets)) &&
                    (!(al_truthy(&(xa_air_w13b_dsts_match_p((if al_truthy(&(isv)) { ins[1] } else { xa_air_inst_dsts(ins) }), crets)))))) {
                    map_put(bad_mv, cname, true)
                } else {
                    bad_mv
                }
            }
        } else {
            bad_mv
        }; // !unique
        xa_air_w13b_scan_u(funcs, blks, b, nb, insts, al_wrap((i + 1)), ni, fname, fm, esc2, nstail, tedges, bad1)
    } else if (b < nb) {
        let blk = al_vec_ref(blks, b);
        let tm = xa_air_blk_term(blk);
        let top0 = xa_air_term_op(tm);
        let top = (if stringp(top0) { top0 } else { top0.to_string() });
        let targs = xa_air_term_args(tm);
        let is_tc = ((top == "tailcall") || (top == "tailcall.u"));
        let cname = if (al_truthy(&(is_tc)) && pairp(targs) && al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(targs)).to_string()
        } else {
            None
        };
        let esc1: HashMap<Val, Val> = xa_air_w13b_esc_ops_u((if al_truthy(&(is_tc)) { (if pairp(targs) { tail(targs) } else { None }) } else { targs }), fm, esc); // !unique
        let callee = (if cname.is_none() { None } else { fm.get(cname) });
        let esc2: HashMap<Val, Val> = if ((!callee.is_none()) && (!(xa_list_len(tail(targs)) == xa_list_len(xa_air_fn_params(callee))))) {
            map_put(esc1, cname, true)
        } else {
            esc1
        }; // !unique
        let ns_p = ((!cname.is_none()) && (!(cname == fname)));
        let nst1: HashMap<Val, Val> = (if al_truthy(&(ns_p)) { map_put(nstail, cname, true) } else { nstail }); // !unique
        let ted1: HashMap<Val, Val> = (if al_truthy(&(ns_p)) { map_put(tedges, fname, cons(cname, tedges.get(fname))) } else { (if ((top == "tailcall.clo") || (top == "tailcall.rt")) { map_put(tedges, fname, cons(sym("non-direct"), tedges.get(fname))) } else { tedges }) }); // !unique
        let has_catch = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
            || ((top == "h.catch.enter") || (top == "h.catch-ret"))
        );
        let bad1: HashMap<Val, Val> = (if al_truthy(&(has_catch)) { map_put(bad_mv, fname, true) } else { bad_mv }); // !unique
        let nb1 = al_wrap((b + 1));
        if (nb1 < nb) {
            let iv = xa_air_blk_insts(al_vec_ref(blks, nb1));
            xa_air_w13b_scan_u(funcs, blks, nb1, nb, iv, 0, iv.len(), fname, fm, esc2, nst1, ted1, bad1)
        } else {
            xa_air_w13b_scan_u(funcs, blks, nb1, nb, None, 0, 0, fname, fm, esc2, nst1, ted1, bad1)
        }
    } else if funcs.is_none() {
        vec![esc, nstail, tedges, bad_mv]
    } else {
        let fn_ = head(funcs);
        let nm = xa_air_fn_name(fn_);
        let esc0: HashMap<Val, Val> = (if al_truthy(&(xa_air_w13b_fn_esc_attr_p(fn_))) { map_put(esc, nm, true) } else { esc }); // !unique
        let nblks = xa_air_fn_blocks(fn_);
        let nnb = nblks.len();
        if (nnb > 0) {
            let iv = xa_air_blk_insts(nblks[0]);
            xa_air_w13b_scan_u(tail(funcs), nblks, 0, nnb, iv, 0, iv.len(), nm, fm, esc0, nstail, tedges, bad_mv)
        } else {
            xa_air_w13b_scan_u(tail(funcs), nblks, 0, 0, None, 0, 0, nm, fm, esc0, nstail, tedges, bad_mv)
        }
    }
}

/// True when destination bindings `dsts` match return rep list `crets` in exact length and type order.
pub fn xa_air_w13b_dsts_match_p(dsts: Val, crets: Val) -> Val {
    if (dsts.is_none() && crets.is_none()) {
        true
    } else if (dsts.is_none() || crets.is_none()) {
        None
    } else if (xa_air_v_dst_type(head(dsts)).to_string() == head(crets).to_string()) {
        xa_air_w13b_dsts_match_p(tail(dsts), tail(crets))
    } else {
        None
    }
}

/// Scan all functions of module `funcs` into `(esc nstail tedges bad-mv)`.
pub fn xa_air_w13b_scan_mod(funcs: Val, fm: Val, st: Val) -> Val {
    let e0 = nth(0, st);
    let n0 = nth(1, st);
    let t0 = nth(2, st);
    let b0 = nth(3, st);
    let esc: HashMap<Val, Val> = if (e0.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(e0), e0, HashMap::new())
    }; // !unique
    let nst: HashMap<Val, Val> = if (n0.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(n0), n0, HashMap::new())
    }; // !unique
    let ted: HashMap<Val, Val> = if (t0.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(t0), t0, HashMap::new())
    }; // !unique
    let bad: HashMap<Val, Val> = if (b0.len() == 0) {
        HashMap::new()
    } else {
        xa_air_copy_to_umap(map_keys(b0), b0, HashMap::new())
    }; // !unique
    xa_air_w13b_scan_u(funcs, None, 0, 0, None, 0, 0, "", fm, esc, nst, ted, bad)
}

/// True when `pname` is used ONLY as the operand of `h.f64.unbox` across all blocks of `fn` (and has >= 1 such use).
pub fn xa_air_w13b_param_only_unbox_p(blks: Val, b: Val, nb: Val, pname: Val, seen: Val) -> Val {
    if (b >= nb) {
        seen
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let r = xa_air_w13b_insts_only_unbox_p(insts, 0, insts.len(), pname, seen);
        if al_eq(r, sym("bad")) {
            None
        } else if al_truthy(&(xa_air_w13b_ops_has_var_p(xa_air_term_args(xa_air_blk_term(blk)), pname))) {
            None
        } else {
            xa_air_w13b_param_only_unbox_p(blks, al_wrap((b + 1)), nb, pname, r)
        }
    }
}

/// Helper for xa-air-w13b-param-only-unbox-p over one block's instructions; returns `'bad`, `t`, or `nil`.
pub fn xa_air_w13b_insts_only_unbox_p(insts: Val, i: Val, n: Val, pname: Val, seen: Val) -> Val {
    if (i >= n) {
        seen
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        if (!(al_truthy(&(xa_air_w13b_ops_has_var_p(args, pname))))) {
            xa_air_w13b_insts_only_unbox_p(insts, al_wrap((i + 1)), n, pname, seen)
        } else if ((op == "h.f64.unbox") &&
            (xa_list_len(args) == 1) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            (xa_air_v_op_arg1(head(args)) == pname)) {
            xa_air_w13b_insts_only_unbox_p(insts, al_wrap((i + 1)), n, pname, true)
        } else {
            sym("bad")
        }
    }
}

/// True when any flat operand in `ops` references SSA variable `vname`.
pub fn xa_air_w13b_flat_ops_has_var_p(ops: Val, vname: Val) -> Val {
    if ops.is_none() {
        None
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) && (xa_air_v_op_arg1(head(ops)) == vname)) {
        true
    } else {
        xa_air_w13b_flat_ops_has_var_p(tail(ops), vname)
    }
}

/// True when any operand (including `blk-ref` and `sw-arm` arg lists) in `ops` references SSA variable `vname`.
pub fn xa_air_w13b_ops_has_var_p(ops: Val, vname: Val) -> Val {
    if ops.is_none() {
        None
    } else {
        let op = head(ops);
        let tag = xa_air_v_op_tag(op);
        if (al_eq(tag, sym("var")) && (xa_air_v_op_arg1(op) == vname)) {
            true
        } else if (al_eq(tag, sym("blk-ref")) &&
            al_truthy(&(xa_air_w13b_flat_ops_has_var_p(xa_air_v_op_arg2(op), vname)))) {
            true
        } else if (al_eq(tag, sym("sw-arm")) &&
            al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), sym("blk-ref")) &&
            al_truthy(&(xa_air_w13b_flat_ops_has_var_p(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), vname)))) {
            true
        } else {
            xa_air_w13b_ops_has_var_p(tail(ops), vname)
        }
    }
}

/// True when entry parameter `p` carries a proven `(kind f64)` fact (so unboxing at callers never traps speculatively).
pub fn xa_air_w13b_param_f64_fact_p(p: Val) -> Val {
    let kf = xa_air_v_get_fact(xa_air_v_param_facts(p), "kind");
    (pairp(kf) && (tail(kf).to_string() == "f64"))
}

/// Select parameter indices of `fn` to promote from `"val"` to `"f64"` (up to `budget` new f64 params), returning
/// `(idx-map . total-f64)` where `idx-map` maps promoted param index -> param name.
pub fn xa_air_w13b_pick_f64_promos(params: Val, idx: Val, blks: Val, nb: Val, budget: Val, acc: Val, cnt: Val) -> Val {
    if (params.is_none() || (budget <= 0)) {
        cons(acc, cnt)
    } else {
        let p = head(params);
        let pnm = xa_air_v_param_name(p);
        let pty = xa_air_v_param_type(p).to_string();
        if ((pty == "val") &&
            al_truthy(&(xa_air_w13b_param_f64_fact_p(p))) &&
            al_truthy(&(xa_air_w13b_param_only_unbox_p(blks, 0, nb, pnm, None)))) {
            xa_air_w13b_pick_f64_promos(tail(params), al_wrap((idx + 1)), blks, nb, al_wrap((budget - 1)), map_put(acc, idx, pnm), al_wrap((cnt + 1)))
        } else {
            xa_air_w13b_pick_f64_promos(tail(params), al_wrap((idx + 1)), blks, nb, budget, acc, cnt)
        }
    }
}

/// Count GPR (`val`/`i64`) and FP (`f64`) return lanes of `rreps`, returning `(ok ng nf)`.
pub fn xa_air_w13b_ret_counts(rreps: Val, ng: Val, nf: Val) -> Val {
    if rreps.is_none() {
        vec![true, ng, nf]
    } else {
        let r = head(rreps).to_string();
        if ((r == "val") || (r == "i64")) {
            xa_air_w13b_ret_counts(tail(rreps), al_wrap((ng + 1)), nf)
        } else if (r == "f64") {
            xa_air_w13b_ret_counts(tail(rreps), ng, al_wrap((nf + 1)))
        } else {
            vec![None, 0, 0]
        }
    }
}

/// True when string `nm` ends with suffix `sfx`.
pub fn xa_air_w13b_ends_with_p(nm: Val, sfx: Val) -> Val {
    if stringp(nm) {
        if (nm.len() >= sfx.len()) {
            string_eq_at(nm, al_wrap((nm.len() - sfx.len())), sfx)
        } else {
            None
        }
    } else {
        None
    }
}

/// Closed-world worker kind of `fn`: accepts internal `"closed-world"` workers (set ONLY by `xa-air-w13b-cw-sigs` /
/// `xa-air-l-dual-sigs-opts`) and module-internal IPA clones (`ipa-owner`), classifying `'rmv6`/`'rmv`/`'cwv2`/`'dual`/`'ipa`.
pub fn xa_air_w13b_worker_kind(fn_: Val) -> Val {
    let attrs = xa_air_fn_attrs(fn_);
    let ioa = xa_air_v_get_attr(attrs, "ipa-owner");
    let io = (if (pairp(ioa) && stringp(tail(ioa))) { tail(ioa) } else { None });
    if al_truthy(&(xa_air_v_has_attr_p(attrs, "closed-world"))) {
        let nm = xa_air_fn_name(fn_);
        if al_truthy(&(xa_air_w13b_ends_with_p(nm, "_rmv6"))) {
            sym("rmv6")
        } else if al_truthy(&(xa_air_w13b_ends_with_p(nm, "_rmv"))) {
            sym("rmv")
        } else if al_truthy(&(xa_air_w13b_ends_with_p(nm, "_cwv2"))) {
            sym("cwv2")
        } else if al_truthy(&(xa_air_w13b_ends_with_p(nm, "_f64"))) {
            sym("dual")
        } else {
            sym("rmv")
        }
    } else if stringp(io) {
        if al_truthy(&(xa_air_w13b_ends_with_p(io, "_rmv6"))) {
            sym("rmv6")
        } else if al_truthy(&(xa_air_w13b_ends_with_p(io, "_rmv"))) {
            sym("rmv")
        } else {
            sym("ipa")
        }
    } else {
        None
    }
}

/// True when fact list `facts` contains a `(fix)` or fixnum-range `(range lo hi)` proof.
pub fn xa_air_w13b_facts_fix_p(facts: Val) -> Val {
    if (!pairp(facts)) {
        None
    } else if (pairp(head(facts)) &&
        ((head(head(facts)).to_string() == "fix") ||
            ((head(head(facts)).to_string() == "range") &&
                pairp(tail(head(facts))) &&
                pairp(tail(tail(head(facts)))) &&
                numberp(nth(1, head(facts))) &&
                numberp(nth(2, head(facts))) &&
                (nth(1, head(facts)) >= -1152921504606846976) &&
                (nth(2, head(facts)) <= 1152921504606846975)))) {
        true
    } else {
        xa_air_w13b_facts_fix_p(tail(facts))
    }
}

/// True when AIR op `op` produces a proven fixed-width `i64` representation.
pub fn xa_air_w13b_i64_op_p(op: Val) -> Val {
    al_or(
        (if (op.len() >= 2) { string_eq_at(op, 0, "l.") } else { None }),
        || ((op == "h.fix.unbox") || (op == "h.i64.unbox"))
    )
}

/// Collect proven `i64` SSA variable names across function `fn` (typed `i64` params, `fix`/`range` facts, or `l.*` ops).
pub fn xa_air_w13b_proven_i64_set(fn_: Val) -> Val {
    let m0 = xa_air_w13b_proven_i64_params(xa_air_fn_params(fn_), HashMap::new());
    let blks = xa_air_fn_blocks(fn_);
    xa_air_w13b_proven_i64_blks(blks, 0, blks.len(), m0)
}

/// Seed proven `i64` set from typed `i64` function parameters.
pub fn xa_air_w13b_proven_i64_params(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        acc
    } else {
        let p = head(ps);
        let ty = xa_air_v_param_type(p).to_string();
        xa_air_w13b_proven_i64_params(tail(ps), (if (ty == "i64") { map_put(acc, xa_air_v_param_name(p), true) } else { acc }))
    }
}

/// Scan blocks of `fn` to record proven `i64` SSA defs.
pub fn xa_air_w13b_proven_i64_blks(blks: Val, b: Val, nb: Val, acc: Val) -> Val {
    if (b >= nb) {
        acc
    } else {
        let blk = al_vec_ref(blks, b);
        let acc1 = xa_air_w13b_proven_i64_params(xa_air_blk_params(blk), acc);
        let insts = xa_air_blk_insts(blk);
        xa_air_w13b_proven_i64_blks(blks, al_wrap((b + 1)), nb, xa_air_w13b_proven_i64_insts(insts, 0, insts.len(), acc1))
    }
}

/// Scan one block's instructions for proven `i64` defs (`fix`/`range` fact or fixed-width `l.*` op).
pub fn xa_air_w13b_proven_i64_insts(insts: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let dsts = xa_air_inst_dsts(ins);
        let ok = al_or(xa_air_w13b_i64_op_p(op), || xa_air_w13b_facts_fix_p(xa_air_inst_facts(ins)));
        xa_air_w13b_proven_i64_insts(insts, al_wrap((i + 1)), n, if (al_truthy(&(ok)) && pairp(dsts) && (xa_air_v_dst_type(head(dsts)).to_string() == "i64")) {
            map_put(acc, xa_air_v_dst_name(head(dsts)), true)
        } else {
            acc
        })
    }
}

/// True when every `ret` in `fn` has proven representations for all `"i64"` lanes (Section 6.1).
pub fn xa_air_w13b_ret_lanes_proven_p(fn_: Val, rreps: Val) -> Val {
    let pi64 = xa_air_w13b_proven_i64_set(fn_);
    let blks = xa_air_fn_blocks(fn_);
    xa_air_w13b_ret_blks_proven_p(blks, 0, blks.len(), rreps, pi64)
}

/// Check every `ret` terminator in `blks` against `rreps` and proven-`i64` set `pi64`.
pub fn xa_air_w13b_ret_blks_proven_p(blks: Val, b: Val, nb: Val, rreps: Val, pi64: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blks, b));
        let top = xa_air_term_op(tm).to_string();
        if ((top == "ret") &&
            (!(al_truthy(&(xa_air_w13b_ret_ops_proven_p(xa_air_term_args(tm), rreps, pi64)))))) {
            None
        } else {
            xa_air_w13b_ret_blks_proven_p(blks, al_wrap((b + 1)), nb, rreps, pi64)
        }
    }
}

/// Check that each `"i64"` operand in `ops` is an integer immediate or in `pi64`.
pub fn xa_air_w13b_ret_ops_proven_p(ops: Val, rreps: Val, pi64: Val) -> Val {
    if (ops.is_none() && rreps.is_none()) {
        true
    } else if (ops.is_none() || rreps.is_none()) {
        None
    } else if (head(rreps).to_string() == "i64") {
        let op = head(ops);
        let tag = xa_air_v_op_tag(op);
        if (al_eq(tag, sym("imm-i")) ||
            (al_eq(tag, sym("var")) && pi64.contains_key(xa_air_v_op_arg1(op)))) {
            xa_air_w13b_ret_ops_proven_p(tail(ops), tail(rreps), pi64)
        } else {
            None
        }
    } else {
        xa_air_w13b_ret_ops_proven_p(tail(ops), tail(rreps), pi64)
    }
}

/// Build initial `v2-set` (`nm -> promo-idx-map` or `t`) and `rmv-set` (`nm -> rreps`) across `funcs`.
/// Strictly enforces Section 6.1: only closed-world `def-` workers (`_rmv`, `_rmv6`, `_cwv2`) and dual-entry `_f64`
/// workers (for `raw-f64-v2` only) are eligible; `closed` is required for `nf64 > 8`; `i64` lanes require proof;
/// `fp-lim` is target-aware via `xa-be-x64-raw-mv-fp-limit`.
pub fn xa_air_w13b_classify_fns(funcs: Val, esc: Val, nstail: Val, bad_mv: Val, v2m: Val, rmvm: Val) -> Val {
    if funcs.is_none() {
        cons(v2m, rmvm)
    } else {
        let fn_ = head(funcs);
        let nm = xa_air_fn_name(fn_);
        let wk = xa_air_w13b_worker_kind(fn_);
        let params = xa_air_fn_params(fn_);
        let preps = reverse(xa_air_int_param_types(params, None));
        let rreps = xa_air_fn_rets(fn_);
        let nf64 = xa_air_l_dual_count_f64(preps, 0);
        let no_simd = (!al_truthy(&(xa_air_int_has_simd_p(preps))));
        let closed = ((!wk.is_none()) && (!esc.contains_key(nm)));
        let win64_p = al_eq(wk, sym("rmv6"));
        let v2_entry = (if ((!al_truthy(&(closed))) || al_truthy(&(win64_p)) || (!al_truthy(&(no_simd)))) { None } else { (if (nf64 > 8) { true } else { (if ((nf64 == 8) && (!(al_eq(wk, sym("ipa"))))) { {
            let blks = xa_air_fn_blocks(fn_);
            let cap = (if nstail.contains_key(nm) { 15 } else { 32 });
            let pr = xa_air_w13b_pick_f64_promos(params, 0, blks, blks.len(), al_wrap((cap - 8)), HashMap::new(), 0);
            if (tail(pr) > 0) {
                head(pr)
            } else {
                None
            }
        } } else { None }) }) });
        let rc = xa_air_w13b_ret_counts(rreps, 0, 0);
        let k = xa_list_len(rreps);
        let fp_lim = xa_be_x64_raw_mv_fp_limit(win64_p);
        let rmv_ok = if al_truthy(&(closed)) {
            if (al_eq(wk, sym("rmv")) || al_eq(wk, sym("rmv6"))) {
                if (!bad_mv.contains_key(nm)) {
                    if (k >= 2) {
                        if (k <= 8) {
                            if al_truthy(&(nth(0, rc))) {
                                if (nth(1, rc) <= 4) {
                                    (if (nth(2, rc) <= fp_lim) { xa_air_w13b_ret_lanes_proven_p(fn_, rreps) } else { None })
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
        xa_air_w13b_classify_fns(tail(funcs), esc, nstail, bad_mv, (if v2_entry.is_none() { v2m } else { map_put(v2m, nm, v2_entry) }), (if al_truthy(&(rmv_ok)) { map_put(rmvm, nm, rreps) } else { rmvm }))
    }
}

/// Greatest fixpoint for `raw-mv` tail-edge consistency: demote any function whose tail callee or tail caller is not
/// `raw-mv` with the exact same return rep vector.
pub fn xa_air_w13b_rmv_fix(rmvm: Val, tedges: Val, fuel: Val) -> Val {
    if ((fuel <= 0) || (rmvm.len() == 0)) {
        rmvm
    } else {
        let r = xa_air_w13b_rmv_pass(map_keys(tedges), rmvm, tedges, rmvm, None);
        if al_truthy(&(tail(r))) {
            xa_air_w13b_rmv_fix(head(r), tedges, al_wrap((fuel - 1)))
        } else {
            head(r)
        }
    }
}

/// One pass of xa-air-w13b-rmv-fix over tail-edge callers `ks`.
pub fn xa_air_w13b_rmv_pass(ks: Val, rmv0: Val, tedges: Val, rmvm: Val, chg: Val) -> Val {
    if ks.is_none() {
        cons(rmvm, chg)
    } else {
        let caller = head(ks);
        let callees = tedges.get(caller);
        let r = xa_air_w13b_rmv_check_edges(caller, callees, rmvm, chg);
        xa_air_w13b_rmv_pass(tail(ks), rmv0, tedges, head(r), tail(r))
    }
}

/// Check all tailcall callees of `caller` against `rmvm`, demoting mismatched caller or callee.
pub fn xa_air_w13b_rmv_check_edges(caller: Val, callees: Val, rmvm: Val, chg: Val) -> Val {
    if callees.is_none() {
        cons(rmvm, chg)
    } else {
        let callee = head(callees);
        let c_in = rmvm.contains_key(caller);
        let g_in = (stringp(callee) && rmvm.contains_key(callee));
        let match_p = if al_truthy(&(c_in)) {
            (if al_truthy(&(g_in)) { (rmvm.get(caller) == rmvm.get(callee)) } else { None })
        } else {
            None
        };
        if ((!al_truthy(&(c_in))) && (!al_truthy(&(g_in)))) {
            xa_air_w13b_rmv_check_edges(caller, tail(callees), rmvm, chg)
        } else if al_truthy(&(match_p)) {
            xa_air_w13b_rmv_check_edges(caller, tail(callees), rmvm, chg)
        } else {
            let m1 = (if al_truthy(&(c_in)) { map_del(rmvm, caller) } else { rmvm });
            let m2 = (if al_truthy(&(g_in)) { map_del(m1, callee) } else { m1 });
            xa_air_w13b_rmv_check_edges(caller, tail(callees), m2, true)
        }
    }
}

/// Replace promoted `"val"` param types with `"f64"` in param list `params` according to index map `pm`.
pub fn xa_air_w13b_rewrite_params(params: Val, idx: Val, pm: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        let p = head(params);
        xa_air_w13b_rewrite_params(tail(params), al_wrap((idx + 1)), pm, cons((if pm.contains_key(idx) { vec![xa_air_v_param_name(p), "f64"] } else { p }), acc))
    }
}

/// Substitute SSA var names in a flat operand list `ops` using string map `sub`.
pub fn xa_air_w13b_subst_flat_ops(ops: Val, sub: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        xa_air_w13b_subst_flat_ops(tail(ops), sub, cons(
            if (al_eq(xa_air_v_op_tag(op), sym("var")) && sub.contains_key(xa_air_v_op_arg1(op))) {
                vec![sym("var"), sub.get(xa_air_v_op_arg1(op))]
            } else {
                op
            },
            acc
        ))
    }
}

/// Substitute SSA var names in operand list `ops` (including `blk-ref` and `sw-arm` arg lists) using string map `sub`.
pub fn xa_air_w13b_subst_ops(ops: Val, sub: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let op = head(ops);
        let tag = xa_air_v_op_tag(op);
        if (al_eq(tag, sym("var")) && sub.contains_key(xa_air_v_op_arg1(op))) {
            xa_air_w13b_subst_ops(tail(ops), sub, cons(vec![sym("var"), sub.get(xa_air_v_op_arg1(op))], acc))
        } else if al_eq(tag, sym("blk-ref")) {
            xa_air_w13b_subst_ops(tail(ops), sub, cons(
                vec![
                    sym("blk-ref"),
                    xa_air_v_op_arg1(op),
                    xa_air_w13b_subst_flat_ops(xa_air_v_op_arg2(op), sub, None)
                ],
                acc
            ))
        } else if (al_eq(tag, sym("sw-arm")) && al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), sym("blk-ref"))) {
            let br = xa_air_v_op_arg2(op);
            xa_air_w13b_subst_ops(tail(ops), sub, cons(
                vec![
                    sym("sw-arm"),
                    xa_air_v_op_arg1(op),
                    vec![
                        sym("blk-ref"),
                        xa_air_v_op_arg1(br),
                        xa_air_w13b_subst_flat_ops(xa_air_v_op_arg2(br), sub, None)
                    ]
                ],
                acc
            ))
        } else {
            xa_air_w13b_subst_ops(tail(ops), sub, cons(op, acc))
        }
    }
}

/// Build a name set of promoted parameters from index map `pm` (`idx -> pnm`).
pub fn xa_air_w13b_promo_name_set(ks: Val, pm: Val, acc: Val) -> Val {
    if ks.is_none() {
        acc
    } else {
        xa_air_w13b_promo_name_set(tail(ks), pm, map_put(acc, pm.get(head(ks)), true))
    }
}

/// Collect `unbox-dst -> param-name` substitution map for promoted parameters in `blks`.
pub fn xa_air_w13b_collect_unbox_sub(blks: Val, b: Val, nb: Val, pset: Val, sub: Val) -> Val {
    if (b >= nb) {
        sub
    } else {
        let insts = xa_air_blk_insts(al_vec_ref(blks, b));
        xa_air_w13b_collect_unbox_sub(blks, al_wrap((b + 1)), nb, pset, xa_air_w13b_collect_unbox_insts(insts, 0, insts.len(), pset, sub))
    }
}

/// Helper for xa-air-w13b-collect-unbox-sub over one block's instructions.
pub fn xa_air_w13b_collect_unbox_insts(insts: Val, i: Val, n: Val, pset: Val, sub: Val) -> Val {
    if (i >= n) {
        sub
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        if ((op == "h.f64.unbox") &&
            (xa_list_len(args) == 1) &&
            pairp(dsts) &&
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
            pset.contains_key(xa_air_v_op_arg1(head(args)))) {
            xa_air_w13b_collect_unbox_insts(insts, al_wrap((i + 1)), n, pset, map_put(sub, xa_air_v_dst_name(head(dsts)), xa_air_v_op_arg1(head(args))))
        } else {
            xa_air_w13b_collect_unbox_insts(insts, al_wrap((i + 1)), n, pset, sub)
        }
    }
}

/// Update or add an attribute `(k v)` in attribute list `attrs`.
pub fn xa_air_w13b_put_attr(attrs: Val, k: Val, v: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(cons(vec![k, v], acc))
    } else if (pairp(head(attrs)) && (head(head(attrs)).to_string() == k)) {
        xa_append_fast(reverse(acc), cons(vec![k, v], tail(attrs)))
    } else {
        xa_air_w13b_put_attr(tail(attrs), k, v, cons(head(attrs), acc))
    }
}

/// Drop any attribute `(k ...)` from attribute list `attrs`.
pub fn xa_air_w13b_drop_attr(attrs: Val, k: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if (pairp(head(attrs)) && (head(head(attrs)).to_string() == k)) {
        xa_air_w13b_drop_attr(tail(attrs), k, acc)
    } else {
        xa_air_w13b_drop_attr(tail(attrs), k, cons(head(attrs), acc))
    }
}

/// Drop bare symbol/string flag `flag` from function attributes `attrs`.
pub fn xa_air_w13b_drop_flag(attrs: Val, flag: Val, acc: Val) -> Val {
    if attrs.is_none() {
        reverse(acc)
    } else if ((!pairp(head(attrs))) && (head(attrs).to_string() == flag)) {
        xa_air_w13b_drop_flag(tail(attrs), flag, acc)
    } else {
        xa_air_w13b_drop_flag(tail(attrs), flag, cons(head(attrs), acc))
    }
}

/// True when any function in `funcs` already carries `raw-f64-v2` or `raw-mv` (so a demotion round must strip stale tags).
pub fn xa_air_w13b_any_tagged_p(funcs: Val) -> Val {
    if funcs.is_none() {
        None
    } else if al_truthy(&({
        let attrs = xa_air_fn_attrs(head(funcs));
        al_or(xa_air_v_has_attr_p(attrs, "raw-f64-v2"), || xa_air_v_has_attr_p(attrs, "raw-mv"))
    })) {
        true
    } else {
        xa_air_w13b_any_tagged_p(tail(funcs))
    }
}

/// Add bare symbol/string flag `flag` to function attributes `attrs` if not already present.
pub fn xa_air_w13b_add_flag(attrs: Val, flag: Val) -> Val {
    if al_truthy(&(xa_air_v_has_attr_p(attrs, flag))) {
        attrs
    } else {
        cons(flag, attrs)
    }
}

/// Verify call-vs-callee `(attr abi ...)` consistency across an AIR-L module `lmod`, returning nil or an error string.
pub fn xa_air_w13b_verify_abi_mod(lmod: Val) -> Val {
    if (!(pairp(lmod) && al_eq(head(lmod), sym("air-mod")))) {
        None
    } else {
        let fns = xa_air_mod_funcs(lmod);
        let fm = xa_air_sroa_fn_map(fns, HashMap::new());
        xa_air_w13b_verify_abi_fns(fns, fm)
    }
}

/// Check every function in `fns` for call-vs-callee `(attr abi ...)` agreement against `fm`.
pub fn xa_air_w13b_verify_abi_fns(fns: Val, fm: Val) -> Val {
    if fns.is_none() {
        None
    } else {
        let fn_ = head(fns);
        let blks0 = xa_air_fn_blocks(fn_);
        let blks = (if vecp(blks0) { blks0 } else { (if pairp(blks0) { xa_air_list_to_vec(blks0) } else { vec![] }) });
        let err = xa_air_w13b_verify_abi_blks(blks, 0, blks.len(), fm);
        if (!err.is_none()) {
            err
        } else {
            xa_air_w13b_verify_abi_fns(tail(fns), fm)
        }
    }
}

/// Check all blocks of one function for `(attr abi ...)` agreement.
pub fn xa_air_w13b_verify_abi_blks(blks: Val, b: Val, nb: Val, fm: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let blk = al_vec_ref(blks, b);
        let insts0 = xa_air_blk_insts(blk);
        let insts = (if vecp(insts0) { insts0 } else { (if pairp(insts0) { xa_air_list_to_vec(insts0) } else { vec![] }) });
        let e1 = xa_air_w13b_verify_abi_insts(insts, 0, insts.len(), fm);
        if (!e1.is_none()) {
            e1
        } else {
            let tm = xa_air_blk_term(blk);
            let top = (if (!tm.is_none()) { xa_air_term_op(tm).to_string() } else { "" });
            let e2 = if ((top == "tailcall") || (top == "tailcall.u")) {
                xa_air_w13b_verify_abi_site(tm, xa_air_term_args(tm), None, fm)
            } else {
                None
            };
            if (!e2.is_none()) {
                e2
            } else {
                xa_air_w13b_verify_abi_blks(blks, al_wrap((b + 1)), nb, fm)
            }
        }
    }
}

/// Check all instructions of one block for `(attr abi ...)` agreement.
pub fn xa_air_w13b_verify_abi_insts(insts: Val, i: Val, n: Val, fm: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let e = if ((op == "call") || (op == "call.u")) {
            xa_air_w13b_verify_abi_site(ins, xa_air_inst_args(ins), xa_air_inst_dsts(ins), fm)
        } else {
            None
        };
        if (!e.is_none()) {
            e
        } else {
            xa_air_w13b_verify_abi_insts(insts, al_wrap((i + 1)), n, fm)
        }
    }
}

/// True when string/symbol rep lists `a` and `b` have identical lengths and element names.
pub fn xa_air_w13b_reps_eq_p(a: Val, b: Val) -> Val {
    if (a.is_none() && b.is_none()) {
        true
    } else if (a.is_none() || b.is_none()) {
        None
    } else if (head(a).to_string() == head(b).to_string()) {
        xa_air_w13b_reps_eq_p(tail(a), tail(b))
    } else {
        None
    }
}

/// Verify one call or tailcall site `site` against its in-module callee's header in `fm`.
pub fn xa_air_w13b_verify_abi_site(site: Val, args: Val, dsts: Val, fm: Val) -> Val {
    if (!(pairp(args) && al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))) {
        None
    } else {
        let cname = xa_air_v_op_arg1(head(args)).to_string();
        if (!fm.contains_key(cname)) {
            None
        } else {
            let callee = fm.get(cname);
            let fconv = xa_air_int_fn_conv(xa_air_fn_attrs(callee));
            let need_p = (!(al_eq(fconv, sym("legacy"))));
            let abi = xa_air_int_abi_attr(site);
            if (al_truthy(&(need_p)) && abi.is_none()) {
                concat("missing (abi ...) clause on call to ", cname)
            } else if ((!al_truthy(&(need_p))) && (!abi.is_none())) {
                concat("unexpected (abi ...) clause on call to legacy callee ", cname)
            } else if abi.is_none() {
                None
            } else if (!(pairp(abi) &&
                pairp(tail(abi)) &&
                pairp(tail(tail(abi))) &&
                tail(tail(tail(abi))).is_none() &&
                pairp(nth(1, abi)) &&
                al_eq(head(nth(1, abi)), sym("params")) &&
                pairp(nth(2, abi)) &&
                al_eq(head(nth(2, abi)), sym("rets")))) {
                concat("malformed (abi ...) clause on call to ", cname)
            } else {
                let c_v2 = xa_air_int_conv_has_p(nth(0, abi), "raw-f64-v2");
                let c_rmv = xa_air_int_conv_has_p(nth(0, abi), "raw-mv");
                let f_v2 = xa_air_int_conv_has_p(fconv, "raw-f64-v2");
                let f_rmv = xa_air_int_conv_has_p(fconv, "raw-mv");
                let cpreps = reverse(xa_air_int_param_types(xa_air_fn_params(callee), None));
                let crreps = xa_air_fn_rets(callee);
                if ((!(al_eq(c_v2, f_v2))) || (!(al_eq(c_rmv, f_rmv)))) {
                    concat("CONVS mismatch on call to ", cname)
                } else if (!(al_truthy(&(xa_air_w13b_reps_eq_p(tail(nth(1, abi)), cpreps))))) {
                    concat("(abi ...) param reps mismatch on call to ", cname)
                } else if (!(al_truthy(&(xa_air_w13b_reps_eq_p(tail(nth(2, abi)), crreps))))) {
                    concat("(abi ...) ret reps mismatch on call to ", cname)
                } else if (al_truthy(&(f_rmv)) &&
                    (!dsts.is_none()) &&
                    (!(al_truthy(&(xa_air_w13b_dsts_match_p(dsts, crreps)))))) {
                    concat("raw-mv destination reps mismatch on call to ", cname)
                } else {
                    None
                }
            }
        }
    }
}

/// Allocate a fresh `__w13b_u_<n>` SSA name absent from `vt`, returning `(name . next-uid)`.
pub fn xa_air_w13b_fresh_unbox(vt: Val, uid: Val) -> Val {
    let nm = concat("__w13b_u_", uid.to_string());
    if ((!vt.is_none()) && vt.contains_key(nm)) {
        xa_air_w13b_fresh_unbox(vt, al_wrap((uid + 1)))
    } else {
        cons(nm, al_wrap((uid + 1)))
    }
}

/// Unbox promoted call arguments `cargs` at positions in index map `pm`, returning `(pre-insts-rev new-cargs next-uid)`.
/// Variables in `pset` were promoted to `"f64"` in this pass and are already unboxed even though `vt` predates promotion.
pub fn xa_air_w13b_unbox_call_args(cargs: Val, idx: Val, pm: Val, pset: Val, vt: Val, uid: Val, pre: Val, acc: Val) -> Val {
    if cargs.is_none() {
        vec![pre, reverse(acc), uid]
    } else {
        let arg = head(cargs);
        if (!pm.contains_key(idx)) {
            xa_air_w13b_unbox_call_args(tail(cargs), al_wrap((idx + 1)), pm, pset, vt, uid, pre, cons(arg, acc))
        } else {
            let already_f64 = (
                ((xa_air_v_op_type(arg, vt)).to_string() == "f64") ||
                (al_eq(xa_air_v_op_tag(arg), sym("var")) && pset.contains_key(xa_air_v_op_arg1(arg)))
            );
            if al_truthy(&(already_f64)) {
                xa_air_w13b_unbox_call_args(tail(cargs), al_wrap((idx + 1)), pm, pset, vt, uid, pre, cons(arg, acc))
            } else {
                let fr = xa_air_w13b_fresh_unbox(vt, uid);
                let unm = head(fr);
                let uins = xa_air_mk_inst(vec![vec![unm, "f64"]], "h.f64.unbox", vec![arg], None, None, None);
                xa_air_w13b_unbox_call_args(tail(cargs), al_wrap((idx + 1)), pm, pset, vt, tail(fr), cons(uins, pre), cons(vec![sym("var"), unm], acc))
            }
        }
    }
}

/// Rewrite one block's instructions: drop promoted-param unboxes, substitute `sub`, unbox promoted call args, and
/// attach (or clear stale) `(attr abi ...)` on direct calls targeting `abi-m` callees.
pub fn xa_air_w13b_rw_insts(insts: Val, i: Val, n: Val, pset: Val, sub: Val, promo_m: Val, abi_m: Val, vt: Val, uid: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(xa_air_list_to_vec(reverse(acc)), uid)
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args0 = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        if ((op == "h.f64.unbox") &&
            (xa_list_len(args0) == 1) &&
            al_eq(xa_air_v_op_tag(head(args0)), sym("var")) &&
            pset.contains_key(xa_air_v_op_arg1(head(args0)))) {
            xa_air_w13b_rw_insts(insts, al_wrap((i + 1)), n, pset, sub, promo_m, abi_m, vt, uid, acc)
        } else {
            let args1 = (if (sub.len() == 0) { args0 } else { xa_air_w13b_subst_ops(args0, sub, None) });
            let is_call = ((op == "call") || (op == "call.u"));
            let cname = if (al_truthy(&(is_call)) && pairp(args1) && al_eq(xa_air_v_op_tag(head(args1)), sym("imm-sym"))) {
                xa_air_v_op_arg1(head(args1)).to_string()
            } else {
                None
            };
            let pm = (if cname.is_none() { None } else { xa_air_w13b_mget(promo_m, cname) });
            let abiv = (if cname.is_none() { None } else { xa_air_w13b_mget(abi_m, cname) });
            let ur = if ((!pm.is_none()) && (!(al_eq(pm, true)))) {
                xa_air_w13b_unbox_call_args(tail(args1), 0, pm, pset, vt, uid, None, None)
            } else {
                vec![None, (if pairp(args1) { tail(args1) } else { None }), uid]
            };
            let args2 = (if ((!pm.is_none()) && (!(al_eq(pm, true)))) { cons(head(args1), nth(1, ur)) } else { args1 });
            let attrs0 = xa_air_inst_attrs(ins);
            let attrs1 = (if (!abiv.is_none()) { xa_air_w13b_put_attr(attrs0, "abi", abiv, None) } else { (if (al_truthy(&(is_call)) && (!((xa_air_v_get_attr(attrs0, "abi")).is_none()))) { xa_air_w13b_drop_attr(attrs0, "abi", None) } else { attrs0 }) });
            let nins = xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                args2,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                attrs1
            );
            let acc1 = (if (nth(0, ur)).is_none() { acc } else { xa_append_fast(nth(0, ur), acc) });
            xa_air_w13b_rw_insts(insts, al_wrap((i + 1)), n, pset, sub, promo_m, abi_m, vt, nth(2, ur), cons(nins, acc1))
        }
    }
}

/// Convert vector `v` from index `i` to `n` into a list.
pub fn xa_air_w13b_vec_to_list(v: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        reverse(acc)
    } else {
        xa_air_w13b_vec_to_list(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))
    }
}

/// Rewrite all blocks of function `fn` for W13-B promotion and `(attr abi ...)` call tagging.
pub fn xa_air_w13b_rw_blks(blks: Val, b: Val, nb: Val, pset: Val, sub: Val, pm_self: Val, promo_m: Val, abi_m: Val, vt: Val, uid: Val, acc: Val) -> Val {
    if (b >= nb) {
        xa_air_list_to_vec(reverse(acc))
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let bparams = if ((b == 0) && (!pm_self.is_none()) && (!(al_eq(pm_self, true)))) {
            xa_air_w13b_rewrite_params(xa_air_blk_params(blk), 0, pm_self, None)
        } else {
            xa_air_blk_params(blk)
        };
        let ir = xa_air_w13b_rw_insts(insts, 0, insts.len(), pset, sub, promo_m, abi_m, vt, uid, None);
        let tm = xa_air_blk_term(blk);
        let top = xa_air_term_op(tm).to_string();
        let targs0 = xa_air_term_args(tm);
        let targs1 = (if (sub.len() == 0) { targs0 } else { xa_air_w13b_subst_ops(targs0, sub, None) });
        let is_tc = ((top == "tailcall") || (top == "tailcall.u"));
        let cname = if (al_truthy(&(is_tc)) && pairp(targs1) && al_eq(xa_air_v_op_tag(head(targs1)), sym("imm-sym"))) {
            xa_air_v_op_arg1(head(targs1)).to_string()
        } else {
            None
        };
        let pm = (if cname.is_none() { None } else { xa_air_w13b_mget(promo_m, cname) });
        let abiv = (if cname.is_none() { None } else { xa_air_w13b_mget(abi_m, cname) });
        let ur = if ((!pm.is_none()) && (!(al_eq(pm, true)))) {
            xa_air_w13b_unbox_call_args(tail(targs1), 0, pm, pset, vt, tail(ir), None, None)
        } else {
            vec![None, (if pairp(targs1) { tail(targs1) } else { None }), tail(ir)]
        };
        let targs2 = if ((!pm.is_none()) && (!(al_eq(pm, true)))) {
            cons(head(targs1), nth(1, ur))
        } else {
            targs1
        };
        let tattrs0 = xa_air_term_attrs(tm);
        let tattrs1 = (if (!abiv.is_none()) { xa_air_w13b_put_attr(tattrs0, "abi", abiv, None) } else { (if (al_truthy(&(is_tc)) && (!((xa_air_v_get_attr(tattrs0, "abi")).is_none()))) { xa_air_w13b_drop_attr(tattrs0, "abi", None) } else { tattrs0 }) });
        let ntm = xa_air_mk_term(xa_air_term_op(tm), targs2, xa_air_term_src(tm), tattrs1);
        let ninsts = if (nth(0, ur)).is_none() {
            head(ir)
        } else {
            xa_air_list_to_vec(xa_append_fast(xa_air_w13b_vec_to_list(head(ir), 0, head(ir).len(), None), reverse(nth(0, ur))))
        };
        let nblk = xa_air_mk_blk(xa_air_blk_id(blk), xa_air_blk_name(blk), bparams, ninsts, ntm, xa_air_blk_attrs(blk));
        xa_air_w13b_rw_blks(blks, al_wrap((b + 1)), nb, pset, sub, pm_self, promo_m, abi_m, vt, nth(2, ur), cons(nblk, acc))
    }
}

/// Build `abi-m` (`callee-name -> (convs (params ...) (rets ...))`) from finalized `v2m` and `rmvm`.
pub fn xa_air_w13b_build_abi_map(funcs: Val, v2m: Val, rmvm: Val, acc: Val) -> Val {
    if funcs.is_none() {
        acc
    } else {
        let fn_ = head(funcs);
        let nm = xa_air_fn_name(fn_);
        let v2e = xa_air_w13b_mget(v2m, nm);
        let rmve = xa_air_w13b_mget(rmvm, nm);
        if (v2e.is_none() && rmve.is_none()) {
            xa_air_w13b_build_abi_map(tail(funcs), v2m, rmvm, acc)
        } else {
            let params = if ((!v2e.is_none()) && (!(al_eq(v2e, true)))) {
                xa_air_w13b_rewrite_params(xa_air_fn_params(fn_), 0, v2e, None)
            } else {
                xa_air_fn_params(fn_)
            };
            let preps = reverse(xa_air_int_param_types(params, None));
            let rreps = xa_air_fn_rets(fn_);
            let c0 = (if rmve.is_none() { None } else { vec![sym("raw-mv")] });
            let convs = (if v2e.is_none() { c0 } else { cons(sym("raw-f64-v2"), c0) });
            let abiv = vec![convs, cons(sym("params"), preps), cons(sym("rets"), rreps)];
            xa_air_w13b_build_abi_map(tail(funcs), v2m, rmvm, map_put(acc, nm, abiv))
        }
    }
}

/// Rewrite every function in `funcs` with W13-B attributes, promoted f64 params, and call-site `(attr abi ...)` clauses.
pub fn xa_air_w13b_rw_fns(funcs: Val, v2m: Val, rmvm: Val, abi_m: Val, acc: Val) -> Val {
    if funcs.is_none() {
        reverse(acc)
    } else {
        let fn_ = head(funcs);
        let nm = xa_air_fn_name(fn_);
        let v2e = xa_air_w13b_mget(v2m, nm);
        let rmve = xa_air_w13b_mget(rmvm, nm);
        let blks = xa_air_fn_blocks(fn_);
        let pset = if ((!v2e.is_none()) && (!(al_eq(v2e, true)))) {
            xa_air_w13b_promo_name_set(map_keys(v2e), v2e, HashMap::new())
        } else {
            HashMap::new()
        };
        let sub = if (pset.len() == 0) {
            HashMap::new()
        } else {
            xa_air_w13b_collect_unbox_sub(blks, 0, blks.len(), pset, HashMap::new())
        };
        let nblks = xa_air_w13b_rw_blks(blks, 0, blks.len(), pset, sub, v2e, v2m, abi_m, xa_air_fn_valtbl(fn_), 0, None);
        let nparams = if ((!v2e.is_none()) && (!(al_eq(v2e, true)))) {
            xa_air_w13b_rewrite_params(xa_air_fn_params(fn_), 0, v2e, None)
        } else {
            xa_air_fn_params(fn_)
        };
        let a0 = xa_air_fn_attrs(fn_);
        let a1 = (if (!v2e.is_none()) { xa_air_w13b_add_flag(a0, "raw-f64-v2") } else { (if al_truthy(&(xa_air_v_has_attr_p(a0, "raw-f64-v2"))) { xa_air_w13b_drop_flag(a0, "raw-f64-v2", None) } else { a0 }) });
        let a2 = (if (!rmve.is_none()) { xa_air_w13b_add_flag(xa_air_w13b_add_flag(a1, "closed-world"), "raw-mv") } else { (if al_truthy(&(xa_air_v_has_attr_p(a1, "raw-mv"))) { xa_air_w13b_drop_flag(a1, "raw-mv", None) } else { a1 }) });
        let fn1 = xa_air_mk_fn(
            nm,
            nparams,
            xa_air_fn_rets(fn_),
            xa_air_fn_effects(fn_),
            xa_air_fn_caps(fn_),
            nblks,
            xa_air_fn_valtbl(fn_),
            xa_air_fn_valord(fn_),
            xa_air_fn_blkidx(fn_),
            a2
        );
        let fn2 = xa_air_opt_rebuild_fn(fn1, nblks);
        xa_air_w13b_rw_fns(tail(funcs), v2m, rmvm, abi_m, cons(fn2, acc))
    }
}

/// Module-wide AIR-H W13-B promotion pass: promotes closed-world `>8 f64` (`raw-f64-v2`, Tier 1/Tier 2) and
/// direct-only multi-value (`raw-mv`) functions, and attaches `(attr abi ...)` to every direct call targeting them.
pub fn xa_air_w13b_promote_mod(funcs: Val, data_kinds: Val) -> Val {
    if funcs.is_none() {
        funcs
    } else {
        let fm = xa_air_sroa_fn_map(funcs, HashMap::new());
        let sc = xa_air_w13b_scan_mod(funcs, fm, vec![HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new()]);
        let cl = xa_air_w13b_classify_fns(funcs, nth(0, sc), nth(1, sc), nth(3, sc), HashMap::new(), HashMap::new());
        let v2m = head(cl);
        let rmvm = xa_air_w13b_rmv_fix(tail(cl), nth(2, sc), al_wrap((tail(cl).len() + 2)));
        if ((v2m.len() == 0) && (rmvm.len() == 0) && (!al_truthy(&(xa_air_w13b_any_tagged_p(funcs))))) {
            funcs
        } else {
            let abi_m = xa_air_w13b_build_abi_map(funcs, v2m, rmvm, HashMap::new());
            xa_air_w13b_rw_fns(funcs, v2m, rmvm, abi_m, None)
        }
    }
}

/// Audit one runtime AIR function `fn` for B3 cold-sink eligibility from its actual AIR-L body:
/// (1) returns `()` (noreturn error routine), (2) never stores any parameter (or alias) into heap memory via
/// `l.store` / `l.store.wb`, (3) never returns a parameter via `ret`.
pub fn xa_air_w13b_audit_sink_fn(fn_: Val) -> Val {
    if (!(pairp(fn_) && al_eq(head(fn_), sym("air-fn")) && xa_air_fn_rets(fn_).is_none())) {
        None
    } else {
        let pnames = xa_air_w13b_param_name_set(xa_air_fn_params(fn_), HashMap::new());
        let blks = xa_air_fn_blocks(fn_);
        xa_air_w13b_audit_sink_blks(blks, 0, blks.len(), pnames)
    }
}

/// Collect parameter names of `params` into a map.
pub fn xa_air_w13b_param_name_set(params: Val, acc: Val) -> Val {
    if params.is_none() {
        acc
    } else {
        xa_air_w13b_param_name_set(tail(params), map_put(acc, xa_air_v_param_name(head(params)).to_string(), true))
    }
}

/// Check all blocks of a candidate B3 sink AIR function: no heap store of a param/alias, no non-empty `ret`.
pub fn xa_air_w13b_audit_sink_blks(blks: Val, b: Val, nb: Val, pset: Val) -> Val {
    if (b >= nb) {
        true
    } else {
        let blk = al_vec_ref(blks, b);
        let insts = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let top = xa_air_term_op(tm).to_string();
        if ((top == "ret") && pairp(xa_air_term_args(tm))) {
            None
        } else if (!(al_truthy(&(xa_air_w13b_audit_sink_insts(insts, 0, insts.len(), pset))))) {
            None
        } else {
            xa_air_w13b_audit_sink_blks(blks, al_wrap((b + 1)), nb, pset)
        }
    }
}

/// Check one block's instructions for heap stores of any variable in `pset` (propagating aliases).
pub fn xa_air_w13b_audit_sink_insts(insts: Val, i: Val, n: Val, pset: Val) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        let args = xa_air_inst_args(ins);
        let dsts = xa_air_inst_dsts(ins);
        let is_store = ((op == "l.store") || (op == "l.store.wb"));
        let val_op = if (al_truthy(&(is_store)) && pairp(args) && pairp(tail(args)) && pairp(tail(tail(args)))) {
            nth(al_wrap((xa_list_len(args) - 1)), args)
        } else {
            None
        };
        let bad_store = (
            (!val_op.is_none()) &&
            (
                al_eq(xa_air_v_op_tag(val_op), sym("var")) &&
                pset.contains_key(xa_air_v_op_arg1(val_op).to_string())
            )
        );
        let is_alias = (
            ((op == "l.bitcast") || ((op == "l.val.bits") || (op == "h.refine"))) &&
            (
                pairp(args) &&
                (
                    al_eq(xa_air_v_op_tag(head(args)), sym("var")) &&
                    pset.contains_key(xa_air_v_op_arg1(head(args)).to_string())
                )
            )
        );
        let pset1 = if (al_truthy(&(is_alias)) && pairp(dsts)) {
            map_put(pset, xa_air_v_dst_name(head(dsts)).to_string(), true)
        } else {
            pset
        };
        if al_truthy(&(bad_store)) {
            None
        } else {
            xa_air_w13b_audit_sink_insts(insts, al_wrap((i + 1)), n, pset1)
        }
    }
}

/// Audit every routine in `sinks` against its real AIR-L body in `rt-fm`, returning list of failing names.
pub fn xa_air_w13b_audit_sink_list(sinks: Val, rt_fm: Val, errs: Val) -> Val {
    if sinks.is_none() {
        errs
    } else {
        let s = head(sinks);
        let fn_ = (if rt_fm.contains_key(s) { rt_fm.get(s) } else { None });
        xa_air_w13b_audit_sink_list(tail(sinks), rt_fm, if ((!fn_.is_none()) && al_truthy(&(xa_air_w13b_audit_sink_fn(fn_)))) {
            errs
        } else {
            cons(concat("b3-sink-air-audit-failed:", s), errs)
        })
    }
}

/// SSA variable name of operand `o`, or nil.
// local
fn xa_air_vsum_var(o: Val) -> Val {
    if (pairp(o) && al_eq(xa_air_v_op_tag(o), sym("var"))) {
        xa_air_v_op_arg1(o)
    } else {
        None
    }
}

/// Integer immediate value of operand `o` (non-f64), or nil.
// local
fn xa_air_vsum_imm(o: Val) -> Val {
    if (pairp(o) &&
        al_eq(xa_air_v_op_tag(o), sym("imm-i")) &&
        numberp(xa_air_v_op_arg1(o)) &&
        (!f64p(xa_air_v_op_arg1(o)))) {
        xa_air_v_op_arg1(o)
    } else {
        None
    }
}

/// `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
// local
fn xa_air_vsum_and_vk(ins: Val) -> Val {
    if (!(xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.and")) {
        None
    } else {
        let as_ = xa_air_inst_args(ins);
        let v0 = (if (xa_list_len(as_) == 2) { xa_air_vsum_var(nth(0, as_)) } else { None });
        let v1 = (if (xa_list_len(as_) == 2) { xa_air_vsum_var(nth(1, as_)) } else { None });
        let k0 = (if (xa_list_len(as_) == 2) { xa_air_vsum_imm(nth(0, as_)) } else { None });
        let k1 = (if (xa_list_len(as_) == 2) { xa_air_vsum_imm(nth(1, as_)) } else { None });
        if ((!v0.is_none()) && (!k1.is_none())) {
            cons(v0, k1)
        } else if ((!v1.is_none()) && (!k0.is_none())) {
            cons(v1, k0)
        } else {
            None
        }
    }
}

/// Header subtag (`hdr & 248`) of a heap-object kind string, or -1 for tag-only/unknown kinds.
// local
fn xa_air_licm_kind_subtag(k: Val) -> Val {
    if (k == "f64-vec") {
        56
    } else if (k == "f32-vec") {
        88
    } else if (k == "i64-vec") {
        136
    } else if (k == "i32-vec") {
        184
    } else if (k == "u8-vec") {
        248
    } else if (k == "map") {
        168
    } else if (k == "strbuf") {
        208
    } else {
        -1
    }
}

/// True when `c` tests `(l.eq (l.and (l.val.bits vn) 7) want-tag)` (or subtag `(l.load i64 vn' -5) & 248 == want-sub`).
// local
fn xa_air_licm_guard_proves_p(c: Val, vn: Val, want_tag: Val, want_sub: Val, blocks: Val, valtbl: Val) -> Val {
    let site = if al_truthy(&(xa_air_opt_licm_var_p(c))) {
        xa_air_opt_licm_site(nth(1, c), valtbl, blocks)
    } else {
        None
    };
    let ins = (if pairp(site) { nth(1, site) } else { None });
    let as_ = if ((!ins.is_none()) && (xa_air_opt_licm_opstr(xa_air_inst_op(ins)) == "l.eq")) {
        xa_air_inst_args(ins)
    } else {
        None
    };
    let want = (if (want_sub >= 0) { want_sub } else { want_tag });
    let x = (if (!(xa_list_len(as_) == 2)) { None } else { (if (xa_air_vsum_imm(nth(1, as_)) == want) { nth(0, as_) } else { (if (xa_air_vsum_imm(nth(0, as_)) == want) { nth(1, as_) } else { None }) }) });
    let asite = if al_truthy(&(xa_air_opt_licm_var_p(x))) {
        xa_air_opt_licm_site(nth(1, x), valtbl, blocks)
    } else {
        None
    };
    let ains = (if pairp(asite) { nth(1, asite) } else { None });
    let avk = (if ains.is_none() { None } else { xa_air_vsum_and_vk(ains) });
    let ssite = if ((!avk.is_none()) && (tail(avk) == (if (want_sub >= 0) { 248 } else { 7 }))) {
        xa_air_opt_licm_site(head(avk), valtbl, blocks)
    } else {
        None
    };
    let sins = (if pairp(ssite) { nth(1, ssite) } else { None });
    let sop = (if sins.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_inst_op(sins)) });
    let sas = (if sins.is_none() { None } else { xa_air_inst_args(sins) });
    if sins.is_none() {
        None
    } else if (want_sub < 0) {
        ((sop == "l.val.bits") && (xa_air_vsum_var(head(sas)) == vn))
    } else if ((sop == "l.load") &&
        (xa_list_len(sas) == 3) &&
        (xa_air_vsum_imm(nth(2, sas)) == -5) &&
        (!((xa_air_vsum_var(nth(1, sas))).is_none()))) {
        let lv = xa_air_vsum_var(nth(1, sas));
        let rs = (if (lv == vn) { None } else { xa_air_opt_licm_site(lv, valtbl, blocks) });
        let ri = (if pairp(rs) { nth(1, rs) } else { None });
        (
            (lv == vn) ||
            (
                (!ri.is_none()) &&
                (
                    (xa_air_opt_licm_opstr(xa_air_inst_op(ri)) == "h.refine") &&
                    (xa_air_vsum_var(head(xa_air_inst_args(ri))) == vn)
                )
            )
        )
    } else {
        None
    }
}

/// True when a strict dominator of block `b` proved tag/subtag fact `(want-tag, want-sub)` on `vn` along a sole-pred chain.
// local
fn xa_air_licm_dom_guard_p(vn: Val, want_tag: i64, want_sub: i64, b: i64, blocks: Val, blkidx: Val, preds_m: Val, idom: Val, valtbl: Val, n: i64) -> Val {
    let p = (if idom.is_none() { None } else { idom.get(b) });
    let tm = if (p.is_none() || (p == b) || (n <= 0)) {
        None
    } else {
        xa_air_blk_term(al_vec_ref(blocks, p))
    };
    let as_ = (if tm.is_none() { None } else { xa_air_term_args(tm) });
    if tm.is_none() {
        None
    } else if ((xa_air_opt_licm_opstr(xa_air_term_op(tm)) == "br") &&
        (xa_list_len(as_) == 3) &&
        pairp(nth(1, as_)) &&
        al_eq(head(nth(1, as_)), sym("blk-ref")) &&
        (blkidx.get(nth(1, nth(1, as_))) == b) &&
        (!(blkidx.get(nth(1, nth(2, as_))) == b)) &&
        (preds_m.get(b) == vec![p]) &&
        al_truthy(&(xa_air_licm_guard_proves_p(nth(0, as_), vn, want_tag, want_sub, blocks, valtbl)))) {
        true
    } else {
        xa_air_licm_dom_guard_p(vn, want_tag, want_sub, p, blocks, blkidx, preds_m, idom, valtbl, al_wrap((n - 1)))
    }
}

/// True when every fact in `need` is proven for preheader variable `vn` at `pre` by its own facts or a strict
/// dominating tag/subtag guard (never uses the header-parameter `pre-jump` shortcut).
// local
fn xa_air_opt_licm_facts_proved_at_pre_p(need: Val, vn: Val, pre: Val, blocks: Val, blkidx: Val, preds_m: Val, idom: Val, valtbl: Val) -> Val {
    let have = xa_air_opt_licm_facts_of(vn, valtbl);
    if al_truthy(&(xa_air_opt_licm_facts_sub_p(need, have))) {
        true
    } else if (idom.is_none() || (!numberp(pre))) {
        None
    } else {
        xa_air_licm_facts_dom_all_p(need, have, vn, pre, blocks, blkidx, preds_m, idom, valtbl)
    }
}

/// True when every fact in `need` holds for a loop-invariant header parameter's preheader value `vn` at `pre`.
pub fn xa_air_opt_licm_facts_at_pre_p(need: Val, vn: Val, pre: Val, blocks: Val, blkidx: Val, preds_m: Val, idom: Val, valtbl: Val) -> Val {
    if al_truthy(&(xa_air_opt_licm_facts_proved_at_pre_p(need, vn, pre, blocks, blkidx, preds_m, idom, valtbl))) {
        true
    } else if ((!idom.is_none()) &&
        numberp(pre) &&
        al_truthy(&(xa_air_opt_licm_pre_jump_p(pre, blocks))) &&
        (!(al_truthy(&(xa_air_opt_licm_tag_p(need, "len-of")))))) {
        true
    } else {
        None
    }
}

/// Check each fact of `need` against `have` or a strict dominating guard above `pre`.
// local
fn xa_air_licm_facts_dom_all_p(need: Val, have: Val, vn: Val, pre: i64, blocks: Val, blkidx: Val, preds_m: Val, idom: Val, valtbl: Val) -> Val {
    if need.is_none() {
        true
    } else {
        let f = head(need);
        let ok = (if al_truthy(&(xa_air_opt_list_has_eq_p(have, f))) { true } else { (if ((f == "fix") || (f == vec!["tag", 0])) { xa_air_licm_dom_guard_p(vn, 0, -1, pre, blocks, blkidx, preds_m, idom, valtbl, 32) } else { (if (pairp(f) && (head(f) == "kind") && pairp(tail(f))) { {
            let k = nth(1, f);
            if (k == "string") {
                xa_air_licm_dom_guard_p(vn, 2, -1, pre, blocks, blkidx, preds_m, idom, valtbl, 32)
            } else {
                let st = xa_air_licm_kind_subtag(k);
                if (st >= 0) {
                    xa_air_licm_dom_guard_p(vn, -1, st, pre, blocks, blkidx, preds_m, idom, valtbl, 32)
                } else {
                    None
                }
            }
        } } else { None }) }) });
        if al_truthy(&(ok)) {
            xa_air_licm_facts_dom_all_p(tail(need), have, vn, pre, blocks, blkidx, preds_m, idom, valtbl)
        } else {
            None
        }
    }
}

/// Proven container kind required by pure read-only vector-sum runtime callee `rtn`, else nil.
// local
fn xa_air_vsum_rt_kind(rtn: Val) -> Val {
    if (rtn == "rt_b_i64_vec_sum") {
        "i64-vec"
    } else if (rtn == "rt_b_i32_vec_sum") {
        "i32-vec"
    } else if ((rtn == "rt_b_f64_vec_sum") || (rtn == "rt_b_f64_vec_sum_u")) {
        "f64-vec"
    } else if (rtn == "rt_b_f32_vec_sum") {
        "f32-vec"
    } else if (rtn == "rt_b_u8_vec_sum") {
        "u8-vec"
    } else {
        None
    }
}

/// True when instruction `ins` is a 1-arg pure vector-sum `call.rt` returning a single value.
// local
fn xa_air_vsum_inst_p(ins: Val) -> Val {
    let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
    let as_ = xa_air_inst_args(ins);
    let ds = xa_air_inst_dsts(ins);
    if (op == "call.rt") {
        if (xa_list_len(as_) == 2) {
            if pairp(ds) {
                if tail(ds).is_none() {
                    if al_truthy(&(xa_air_opt_licm_var_p(nth(1, as_)))) {
                        (!xa_air_vsum_rt_kind(xa_air_v_callee_name(as_)).is_none())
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
}

/// Cheap pre-screen: true when any block of `blocks[b..nb)` contains a pure vector-sum `call.rt`.
// local
fn xa_air_vsum_any_p(blocks: Vec<Val>, b: i64, nb: i64, i: i64) -> Val {
    if (b >= nb) {
        None
    } else if (i >= (xa_air_blk_insts(al_vec_ref(blocks, b))).len()) {
        xa_air_vsum_any_p(blocks, al_wrap((b + 1)), nb, 0)
    } else if al_truthy(&(xa_air_vsum_inst_p(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), i)))) {
        true
    } else {
        xa_air_vsum_any_p(blocks, b, nb, al_wrap((i + 1)))
    }
}

/// True when every instruction in `bids` is read-only (no store/alloc/barrier/write-call; allows `vsum` & `hash_seed`).
// local
fn xa_air_vsum_ro_loop_p(bids: Val, blocks: Vec<Val>) -> Val {
    if bids.is_none() {
        true
    } else {
        let blk = al_vec_ref(blocks, head(bids));
        let is = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        let ti = (if tm.is_none() { None } else { xa_air_op_info(xa_air_opt_licm_opstr(xa_air_term_op(tm))) });
        if (!ti.is_none()) {
            if (nth(4, ti) == 0) {
                if al_truthy(&(xa_air_vsum_ro_insts_p(is, 0, is.len()))) {
                    xa_air_vsum_ro_loop_p(tail(bids), blocks)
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
}

/// Instruction loop backing `xa-air-vsum-ro-loop-p`.
// local
fn xa_air_vsum_ro_insts_p(is: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else {
        let ins = al_vec_ref(is, i);
        let op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        let info = xa_air_op_info(op);
        let ok = (if al_truthy(&(xa_air_vsum_inst_p(ins))) { true } else { (if ((op == "call.rt") && (xa_air_v_callee_name(xa_air_inst_args(ins)) == "rt_w1d_hash_seed")) { true } else { (if (info.is_none() || al_truthy(&(string_eq_at(op, 0, "call"))) || (!((nth(5, info) & 1022) == 0))) { None } else { ((nth(4, info) & 478) == 0) }) }) });
        if al_truthy(&(ok)) {
            xa_air_vsum_ro_insts_p(is, al_wrap((i + 1)), n)
        } else {
            None
        }
    }
}

/// True when every instruction in `is[i..n)` is pure and non-trapping (effect mask 0).
// local
fn xa_air_vsum_pure_insts_p(is: Vec<Val>, i: i64, n: i64) -> Val {
    if (i >= n) {
        true
    } else if al_truthy(&({
        let inf = xa_air_op_info(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(is, i))));
        ((!inf.is_none()) && ((nth(4, inf) == 0) && (nth(5, inf) == 0)))
    })) {
        xa_air_vsum_pure_insts_p(is, al_wrap((i + 1)), n)
    } else {
        None
    }
}

/// First hoistable `vsum` instruction index in `is[i..n)` ahead of any effectful op, else -1.
// local
fn xa_air_vsum_find_idx(is: Vec<Val>, i: i64, n: i64, ps: Val, body: Val, entry_p: Val, pre: Val, blocks: Val, blkidx: Val, preds_m: Val, idom: Val, valtbl: Val) -> i64 {
    if (i >= n) {
        -1
    } else {
        let ins = al_vec_ref(is, i);
        let inf = xa_air_op_info(xa_air_opt_licm_opstr(xa_air_inst_op(ins)));
        if al_truthy(&(xa_air_vsum_inst_p(ins))) {
            let vn = nth(1, nth(1, xa_air_inst_args(ins)));
            let knd = xa_air_vsum_rt_kind(xa_air_v_callee_name(xa_air_inst_args(ins)));
            let mo = (if ps.contains_key(vn) { ps.get(vn) } else { vec![sym("var"), vn] });
            let mv = (if al_truthy(&(xa_air_opt_licm_var_p(mo))) { nth(1, mo) } else { None });
            let db = if mv.is_none() {
                None
            } else {
                {
                    let s = xa_air_opt_licm_site(mv, valtbl, blocks);
                    if pairp(s) {
                        nth(0, s)
                    } else {
                        None
                    }
                }
            };
            let ok = if al_truthy(&(entry_p)) {
                if (!mv.is_none()) {
                    if ps.contains_key(vn) {
                        xa_air_opt_licm_facts_sub_p(vec![vec!["kind", knd]], xa_air_opt_licm_facts_of(mv, valtbl))
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                if (!mv.is_none()) {
                    if numberp(db) {
                        if (!body.contains_key(db)) {
                            xa_air_opt_licm_facts_proved_at_pre_p(vec![vec!["kind", knd]], mv, pre, blocks, blkidx, preds_m, idom, valtbl)
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            };
            if al_truthy(&(ok)) {
                i
            } else {
                -1
            }
        } else if ((!inf.is_none()) && (nth(4, inf) == 0) && (nth(5, inf) == 0)) {
            xa_air_vsum_find_idx(is, al_wrap((i + 1)), n, ps, body, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl)
        } else {
            -1
        }
    }
}

/// Clone pure instructions `is[i..n)` with fresh names (`pfx`), updating substitution `sm`: `(rev-insts . sm)`.
// local
fn xa_air_vsum_clone_insts(is: Vec<Val>, i: i64, n: i64, pfx: Val, valtbl: Val, sm: Val, acc: Val) -> Val {
    if (i >= n) {
        cons(reverse(acc), sm)
    } else {
        let ins = xa_air_opt_subst_inst(al_vec_ref(is, i), sm);
        let ds = xa_air_inst_dsts(ins);
        let d0 = (if pairp(ds) { head(ds) } else { None });
        let nn = (if d0.is_none() { None } else { xa_air_opt_licm_fresh(nth(0, d0), pfx, 0, valtbl, sm) });
        let nins = if d0.is_none() {
            ins
        } else {
            xa_air_mk_inst(
                vec![vec![nn, nth(1, d0)]],
                xa_air_inst_op(ins),
                xa_air_inst_args(ins),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        };
        xa_air_vsum_clone_insts(is, al_wrap((i + 1)), n, pfx, valtbl, (if d0.is_none() { sm } else { map_put(sm, nth(0, d0), vec![sym("var"), nn]) }), cons(nins, acc))
    }
}

/// Parameter substitution map binding header `params` to `eargs`.
// local
fn xa_air_vsum_bind_map(params: Val, eargs: Val, sm: Val) -> Val {
    if (params.is_none() || eargs.is_none()) {
        sm
    } else {
        xa_air_vsum_bind_map(tail(params), tail(eargs), map_put(sm, nth(0, head(params)), head(eargs)))
    }
}

/// Rewrite terminator `tm` replacing target block name `old-nm` with `(blk-ref new-nm nil)`.
// local
fn xa_air_vsum_retarget_term(tm: Val, old_nm: Val, new_nm: Val) -> Val {
    xa_air_mk_term(
        xa_air_term_op(tm),
        xa_air_vsum_retarget_ops(xa_air_term_args(tm), old_nm, new_nm, None),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
    )
}

/// Operand list helper for `xa-air-vsum-retarget-term` (retargets both direct `blk-ref` and `sw-arm` targets).
// local
fn xa_air_vsum_retarget_ops(ops: Val, old_nm: Val, new_nm: Val, acc: Val) -> Val {
    if ops.is_none() {
        reverse(acc)
    } else {
        let o = head(ops);
        let o2 = (if (pairp(o) && al_eq(head(o), sym("blk-ref")) && (nth(1, o) == old_nm)) { vec![sym("blk-ref"), new_nm, None] } else { (if (pairp(o) &&
            al_eq(head(o), sym("sw-arm")) &&
            pairp(nth(2, o)) &&
            al_eq(head(nth(2, o)), sym("blk-ref")) &&
            (nth(1, nth(2, o)) == old_nm)) { vec![sym("sw-arm"), nth(1, o), vec![sym("blk-ref"), new_nm, None]] } else { o }) });
        xa_air_vsum_retarget_ops(tail(ops), old_nm, new_nm, cons(o2, acc))
    }
}

/// Attempt zero-speculation guarded preheader hoisting of one pure `*_vec_sum` call in natural loop `h`.
// local
fn xa_air_vsum_try_loop(fn_: Val, h: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, idom: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    let body = xa_air_opt_licm_body_wl(hm.get(h), map_put(HashMap::new(), h, true), preds_m, rn);
    let bids = xa_air_opt_licm_body_order(rpo, body, None);
    let outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None);
    let entry_p = ((h == 0) && outs.is_none());
    let pre = (if al_truthy(&(entry_p)) { sym("entry") } else { (if ((!(h == 0)) && pairp(outs) && tail(outs).is_none()) { head(outs) } else { None }) });
    let hblk = al_vec_ref(blocks, h);
    let hnm = xa_air_blk_name(hblk);
    let htm = xa_air_blk_term(hblk);
    let htas = (if htm.is_none() { None } else { xa_air_term_args(htm) });
    let pre_args = (if numberp(pre) { xa_air_opt_licm_edge_args(vec![pre], blocks, hnm, None) } else { None });
    let br_ok = if al_truthy(&((if al_truthy(&(entry_p)) { entry_p } else { (numberp(pre) && (xa_list_len(pre_args) == 1)) }))) {
        if (!htm.is_none()) {
            if (xa_air_opt_licm_opstr(xa_air_term_op(htm)) == "br") {
                if (xa_list_len(htas) == 3) {
                    if (nth(2, nth(1, htas))).is_none() {
                        if (nth(2, nth(2, htas))).is_none() {
                            if al_truthy(&(xa_air_vsum_pure_insts_p(xa_air_blk_insts(hblk), 0, xa_air_blk_insts(hblk).len()))) {
                                xa_air_vsum_ro_loop_p(bids, blocks)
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
    let t1 = (if al_truthy(&(br_ok)) { blkidx.get(nth(1, nth(1, htas))) } else { None });
    let t2 = (if al_truthy(&(br_ok)) { blkidx.get(nth(1, nth(2, htas))) } else { None });
    let t1_exit = (numberp(t1) && ((!body.contains_key(t1)) && (numberp(t2) && body.contains_key(t2))));
    let t2_exit = (numberp(t2) && ((!body.contains_key(t2)) && (numberp(t1) && body.contains_key(t1))));
    let eid = (if al_truthy(&(t1_exit)) { t1 } else { (if al_truthy(&(t2_exit)) { t2 } else { None }) });
    let bid = (if al_truthy(&(t1_exit)) { t2 } else { (if al_truthy(&(t2_exit)) { t1 } else { None }) });
    if (eid.is_none() ||
        bid.is_none() ||
        (!(preds_m.get(bid) == vec![h])) ||
        pairp(xa_air_blk_params(al_vec_ref(blocks, bid))) ||
        pairp(xa_air_blk_params(al_vec_ref(blocks, eid)))) {
        None
    } else {
        let eblk = al_vec_ref(blocks, eid);
        let etm = xa_air_blk_term(eblk);
        let eop = (if etm.is_none() { "" } else { xa_air_opt_licm_opstr(xa_air_term_op(etm)) });
        let bblk = al_vec_ref(blocks, bid);
        let bis = xa_air_blk_insts(bblk);
        let ps = xa_air_opt_licm_inv_params(
            xa_air_blk_params(hblk),
            0,
            xa_air_opt_licm_edge_args(hm.get(h), blocks, hnm, None),
            pre_args,
            entry_p,
            pre,
            blocks,
            blkidx,
            preds_m,
            idom,
            valtbl,
            HashMap::new()
        );
        let exit_ok = (
            (eop == "ret") ||
            (
                (eop == "jump") &&
                ((xa_air_opt_loop_out_uses(
                    blocks,
                    0,
                    blocks.len(),
                    map_put(body, eid, true),
                    xa_air_opt_loop_defs(vec![h, eid], blocks, HashMap::new()),
                    HashMap::new()
                )).len() == 0)
            )
        );
        let vidx = if (al_truthy(&(exit_ok)) &&
                (xa_air_blk_insts(eblk).len() <= 4) &&
                al_truthy(&(xa_air_vsum_pure_insts_p(xa_air_blk_insts(eblk), 0, xa_air_blk_insts(eblk).len())))) {
            xa_air_vsum_find_idx(bis, 0, bis.len(), ps, body, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl)
        } else {
            -1
        };
        if (vidx < 0) {
            None
        } else {
            let vins = al_vec_ref(bis, vidx);
            let rdst = nth(0, head(xa_air_inst_dsts(vins)));
            let vn = nth(1, nth(1, xa_air_inst_args(vins)));
            let vpre = (if ps.contains_key(vn) { ps.get(vn) } else { vec![sym("var"), vn] });
            if ((xa_air_opt_loop_out_uses(
                blocks,
                0,
                blocks.len(),
                body,
                map_put(HashMap::new(), rdst, true),
                HashMap::new()
            )).len() > 0) {
                None
            } else if al_truthy(&(entry_p)) {
                xa_air_opt_licm_vsum_fn(xa_air_opt_rebuild_fn(
                    fn_,
                    xa_air_list_to_vec(
                        xa_air_opt_licm_entry_pre(
                            xa_air_opt_licm_vec_to_list(blocks, al_wrap((blocks.len() - 1)), None),
                            None,
                            blkidx,
                            valtbl
                        )
                    )
                ))
            } else {
                let pg_nm = xa_air_opt_licm_fresh_blk("vsum_g", 0, blkidx);
                let pe_nm = xa_air_opt_licm_fresh_blk("vsum_e", 0, map_put(blkidx, pg_nm, -1));
                let ph_nm = xa_air_opt_licm_fresh_blk("vsum_h", 0, map_put(map_put(blkidx, pg_nm, -1), pe_nm, -1));
                let sm0 = xa_air_vsum_bind_map(xa_air_blk_params(hblk), head(pre_args), HashMap::new());
                let ch = xa_air_vsum_clone_insts(xa_air_blk_insts(hblk), 0, xa_air_blk_insts(hblk).len(), "_vg", valtbl, sm0, None);
                let ce = xa_air_vsum_clone_insts(xa_air_blk_insts(eblk), 0, xa_air_blk_insts(eblk).len(), "_ve", valtbl, tail(ch), None);
                let cg = xa_air_opt_subst_op(nth(0, htas), tail(ch));
                let pg_blk = xa_air_mk_blk(
                    -1,
                    pg_nm,
                    None,
                    xa_air_list_to_vec(head(ch)),
                    xa_air_mk_term(
                        "br",
                        vec![
                            cg,
                            vec![sym("blk-ref"), (if al_truthy(&(t1_exit)) { pe_nm } else { ph_nm }), None],
                            vec![sym("blk-ref"), (if al_truthy(&(t1_exit)) { ph_nm } else { pe_nm }), None]
                        ],
                        None,
                        None
                    ),
                    None
                );
                let pe_blk = xa_air_mk_blk(
                    -1,
                    pe_nm,
                    None,
                    xa_air_list_to_vec(head(ce)),
                    xa_air_opt_subst_term(etm, tail(ce)),
                    None
                );
                let hvins = xa_air_mk_inst(
                    xa_air_inst_dsts(vins),
                    "call.rt",
                    vec![nth(0, xa_air_inst_args(vins)), vpre],
                    xa_air_inst_facts(vins),
                    xa_air_inst_src(vins),
                    xa_air_inst_attrs(vins)
                );
                let ph_blk = xa_air_mk_blk(
                    -1,
                    ph_nm,
                    None,
                    xa_air_list_to_vec(vec![hvins]),
                    xa_air_mk_term("jump", vec![vec![sym("blk-ref"), hnm, head(pre_args)]], None, None),
                    None
                );
                let pblk = al_vec_ref(blocks, pre);
                let pblk2 = xa_air_mk_blk(
                    xa_air_blk_id(pblk),
                    xa_air_blk_name(pblk),
                    xa_air_blk_params(pblk),
                    xa_air_blk_insts(pblk),
                    xa_air_vsum_retarget_term(xa_air_blk_term(pblk), hnm, pg_nm),
                    xa_air_blk_attrs(pblk)
                );
                let bblk2 = xa_air_mk_blk(
                    xa_air_blk_id(bblk),
                    xa_air_blk_name(bblk),
                    None,
                    xa_air_opt_licm_drop_insts(bis, 0, bis.len(), map_put(HashMap::new(), rdst, true), None, None),
                    xa_air_blk_term(bblk),
                    xa_air_blk_attrs(bblk)
                );
                let rm = map_put(map_put(HashMap::new(), pre, pblk2), bid, bblk2);
                xa_air_opt_rebuild_fn(
                    fn_,
                    xa_air_list_to_vec(xa_air_opt_loop_blk_list(blocks, 0, blocks.len(), rm, vec![pg_blk, pe_blk, ph_blk], None))
                )
            }
        }
    }
}

/// Hoist pure loop-invariant `*_vec_sum` calls out of read-only counted loops via zero-speculation guarded preheaders.
pub fn xa_air_opt_licm_vsum_fn(fn_: Val) -> Val {
    let blocks = xa_air_fn_blocks(fn_);
    let nb = (if vecp(blocks) { blocks.len() } else { 0 });
    let blkidx = xa_air_fn_blkidx(fn_);
    if ((nb <= 2) ||
        blkidx.is_none() ||
        (!(al_truthy(&(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))))) ||
        al_truthy(&(xa_air_opt_has_handler_p(blocks, 0, nb))) ||
        (!(al_truthy(&(xa_air_vsum_any_p(blocks, 0, nb, 0)))))) {
        fn_
    } else {
        let pri = xa_air_opt_blks_pri(blocks, blkidx);
        let preds_m = nth(0, pri);
        let rpo = nth(1, pri);
        let idom = nth(2, pri);
        let hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, HashMap::new());
        if (hm.len() == 0) {
            fn_
        } else {
            xa_air_vsum_try_hdrs(xa_air_opt_licm_headers(rpo, hm, None), fn_, hm, preds_m, xa_air_opt_build_rpo_num(rpo, 0, HashMap::new()), rpo, idom, blocks, blkidx, xa_air_fn_valtbl(fn_))
        }
    }
}

/// Try each natural loop header for `xa-air-opt-licm-vsum-fn`, returning after the first hoist (or original `fn`).
// local
fn xa_air_vsum_try_hdrs(hdrs: Val, fn_: Val, hm: Val, preds_m: Val, rn: Val, rpo: Val, idom: Val, blocks: Val, blkidx: Val, valtbl: Val) -> Val {
    if hdrs.is_none() {
        fn_
    } else {
        let r = xa_air_vsum_try_loop(fn_, head(hdrs), hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl);
        if (!r.is_none()) {
            r
        } else {
            xa_air_vsum_try_hdrs(tail(hdrs), fn_, hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl)
        }
    }
}

/// True when `vname` is passed on `lp`'s preheader edge into a header param whose facts prove packed-vector (`off=3`)
/// or string (`off=6`).
// local
fn xa_air_opt_loop_pre_kind_p(vname: Val, off: i64, hps: Val, pas: Val, valtbl: Val) -> Val {
    if (hps.is_none() || pas.is_none()) {
        None
    } else if ((head(pas) == vec![sym("var"), vname]) &&
        al_truthy(&({
            let f = xa_air_opt_licm_facts_of(nth(0, head(hps)), valtbl);
            if (off == 3) {
                xa_air_opt_licm_pvec_kind_p(f)
            } else {
                xa_air_opt_loop_kind_p(f, "string")
            }
        }))) {
        true
    } else {
        xa_air_opt_loop_pre_kind_p(vname, off, tail(hps), tail(pas), valtbl)
    }
}

/// True when a strict dominator of block `db` proves any packed-vector subtag (56/88/136/184/248) on `vname`.
// local
fn xa_air_licm_dom_pvec_p(vname: Val, db: i64, blocks: Val, blkidx: Val, preds_m: Val, idom: Val, valtbl: Val) -> Val {
    al_or(
        xa_air_licm_dom_guard_p(vname, -1, 248, db, blocks, blkidx, preds_m, idom, valtbl, 32),
        || al_or(
            xa_air_licm_dom_guard_p(vname, -1, 136, db, blocks, blkidx, preds_m, idom, valtbl, 32),
            || al_or(
                xa_air_licm_dom_guard_p(vname, -1, 56, db, blocks, blkidx, preds_m, idom, valtbl, 32),
                || al_or(
                    xa_air_licm_dom_guard_p(vname, -1, 184, db, blocks, blkidx, preds_m, idom, valtbl, 32),
                    || xa_air_licm_dom_guard_p(vname, -1, 88, db, blocks, blkidx, preds_m, idom, valtbl, 32)
                )
            )
        )
    )
}

/// True when `(l.load (type i64) V (i off))` defining `vn` reads a packed-vector (`off=3`) or string (`off=6`) length
/// hoisted out of `lp` onto a preheader value whose kind is proved by a dominating guard or `lp`'s header param facts.
pub fn xa_air_opt_loop_hoisted_len_p(vn: Val, op: Val, args: Val, lp: Val, fx: Val) -> Val {
    if (!((op == "l.load") &&
        (xa_list_len(args) == 3) &&
        pairp(nth(0, args)) &&
        al_eq(head(nth(0, args)), sym("imm-type")) &&
        ((nth(1, nth(0, args))).to_string() == "i64") &&
        al_truthy(&(xa_air_opt_licm_var_p(nth(1, args)))))) {
        None
    } else {
        let off = xa_air_opt_loop_imm(nth(2, args));
        let vname = nth(1, nth(1, args));
        let db = xa_air_opt_loop_dblk(vn, fx);
        if (!(numberp(db) && ((off == 3) || (off == 6)))) {
            None
        } else {
            let blocks = fx[0];
            let blkidx = fx[1];
            let valtbl = fx[2];
            let preds_m = fx[3];
            let idom = fx[5];
            let hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]));
            let pas = lp[7];
            al_or(
                (if pairp(pas) { xa_air_opt_loop_pre_kind_p(vname, off, hps, pas, valtbl) } else { None }),
                || if (off == 3) {
                    xa_air_licm_dom_pvec_p(vname, db, blocks, blkidx, preds_m, idom, valtbl)
                } else {
                    xa_air_licm_dom_guard_p(vname, 2, -1, db, blocks, blkidx, preds_m, idom, valtbl, 32)
                }
            )
        }
    }
}

/// Collect reverse CFG adjacency `preds-m` (`tid -> list of pred bids`).
// local
fn xa_air_r2u_add_preds(ops: Val, b: i64, blkidx: Val, pm: Val) -> Val {
    if ops.is_none() {
        pm
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("blk-ref")) {
            let tid = blkidx.get(xa_air_v_op_arg1(a));
            xa_air_r2u_add_preds(tail(ops), b, blkidx, (if tid.is_none() { pm } else { map_put(pm, tid, cons(b, pm.get(tid))) }))
        } else if al_eq(tg, sym("sw-arm")) {
            let br = xa_air_v_op_arg2(a);
            let tid = if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) {
                blkidx.get(xa_air_v_op_arg1(br))
            } else {
                None
            };
            xa_air_r2u_add_preds(tail(ops), b, blkidx, (if tid.is_none() { pm } else { map_put(pm, tid, cons(b, pm.get(tid))) }))
        } else {
            xa_air_r2u_add_preds(tail(ops), b, blkidx, pm)
        }
    }
}

pub fn xa_air_r2u_preds(blocks: Vec<Val>, b: i64, nb: i64, blkidx: Val, pm: Val) -> Val {
    if (b >= nb) {
        pm
    } else {
        let tm = xa_air_blk_term(al_vec_ref(blocks, b));
        xa_air_r2u_preds(blocks, al_wrap((b + 1)), nb, blkidx, (if tm.is_none() { pm } else { xa_air_r2u_add_preds(xa_air_term_args(tm), b, blkidx, pm) }))
    }
}

/// Backward BFS from `wl` (latches) stopping at `hbid` to collect natural loop body `lset`.
pub fn xa_air_r2u_bfs(wl: Val, hbid: i64, preds_m: Val, idom: Val, nb: i64, lset: Val) -> Val {
    if wl.is_none() {
        lset
    } else {
        let x = head(wl);
        if ((x == hbid) || lset.contains_key(x)) {
            xa_air_r2u_bfs(tail(wl), hbid, preds_m, idom, nb, lset)
        } else if (!(al_truthy(&(xa_air_r1_dom_p(hbid, x, idom, nb))))) {
            None
        } else {
            xa_air_r2u_bfs(xa_rev_prepend(preds_m.get(x), tail(wl)), hbid, preds_m, idom, nb, map_put(lset, x, true))
        }
    }
}

/// Verify loop body `lset` blocks are clean (`nogc`, no handlers/regions/switches/inst-tgts), count insts & nested headers.
// local
fn xa_air_r2u_body_ok_insts(insts: Vec<Val>, i: i64, n: i64, cold_trap_p: Val, defset: Val) -> Val {
    if (i >= n) {
        defset
    } else {
        let ins = al_vec_ref(insts, i);
        let op = xa_air_inst_op(ins).to_string();
        if ((op == "l.alloc") ||
            (op == "l.alloc.clo") ||
            (op == "call.ind") ||
            ((op == "call.rt") && (!al_truthy(&(cold_trap_p)))) ||
            (op == "h.case") ||
            (op == "h.arena.enter") ||
            (op == "h.arena.exit") ||
            (op == "h.catch.enter") ||
            (op == "h.catch.exit")) {
            None
        } else {
            xa_air_r2u_body_ok_insts(insts, al_wrap((i + 1)), n, cold_trap_p, xa_air_opt_loop_dset(xa_air_inst_dsts(ins), defset))
        }
    }
}

/// Include dominated non-loop `ret`/`trap`/`unreachable` leaf exit blocks (whose preds are all in `lset` and not header-exit `hexit`) in `lset`.
pub fn xa_air_r2u_add_exits(blocks: Vec<Val>, b: i64, nb: i64, hbid: i64, hexit: i64, preds_m: Val, idom: Val, lset: Val) -> Val {
    if (b >= nb) {
        lset
    } else if (lset.contains_key(b) || (b == hexit) || (!(al_truthy(&(xa_air_r1_dom_p(hbid, b, idom, nb)))))) {
        xa_air_r2u_add_exits(blocks, al_wrap((b + 1)), nb, hbid, hexit, preds_m, idom, lset)
    } else {
        let blk = al_vec_ref(blocks, b);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ps = preds_m.get(b);
        let ok = (
            pairp(ps) &&
            (
                (!(al_truthy(&(xa_air_r2u_has_ext_p(ps, lset))))) &&
                (
                    (!(al_truthy(&(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))) &&
                    (
                        (xa_air_blk_insts(blk).len() <= 6) &&
                        ((top == "ret") || ((top == "trap") || (top == "unreachable")))
                    )
                )
            )
        );
        xa_air_r2u_add_exits(blocks, al_wrap((b + 1)), nb, hbid, hexit, preds_m, idom, (if al_truthy(&(ok)) { map_put(lset, b, true) } else { lset }))
    }
}

pub fn xa_air_r2u_check_body(bids: Val, hbid: i64, blocks: Val, preds_m: Val, lset: Val, inst_tgts: Val, nins: i64, ninner: i64, defset: Val) -> Val {
    if bids.is_none() {
        vec![nins, ninner, defset]
    } else {
        let b = head(bids);
        let blk = al_vec_ref(blocks, b);
        let at = xa_air_blk_attrs(blk);
        let tm = xa_air_blk_term(blk);
        let top = (if tm.is_none() { "" } else { xa_air_term_op(tm).to_string() });
        let ps_in = (if (b == hbid) { None } else { preds_m.get(b) });
        let ext_in = xa_air_r2u_has_ext_p(ps_in, lset);
        let cold_trap_p = ((top == "trap") || (top == "unreachable"));
        if (al_truthy(&(ext_in)) ||
            al_truthy(&(xa_air_v_has_attr_p(at, "handler"))) ||
            inst_tgts.contains_key(xa_air_blk_name(blk).to_string()) ||
            (top == "switch") ||
            (top == "tailcall.ind") ||
            (top == "tailcall.rt")) {
            None
        } else {
            let iv = xa_air_blk_insts(blk);
            let ni = iv.len();
            let ds1 = xa_air_r2u_body_ok_insts(iv, 0, ni, cold_trap_p, xa_air_opt_loop_dset(xa_air_blk_params(blk), defset));
            if ds1.is_none() {
                None
            } else {
                xa_air_r2u_check_body(tail(bids), hbid, blocks, preds_m, lset, inst_tgts, al_wrap((nins + ni)), if ((!(b == hbid)) && al_truthy(&(xa_air_v_has_attr_p(at, "loop-header")))) {
                    al_wrap((ninner + 1))
                } else {
                    ninner
                }, ds1)
            }
        }
    }
}

// local
fn xa_air_r2u_has_ext_p(ps: Val, lset: Val) -> Val {
    if ps.is_none() {
        None
    } else if (!lset.contains_key(head(ps))) {
        true
    } else {
        xa_air_r2u_has_ext_p(tail(ps), lset)
    }
}

/// True when no block outside `lset` uses any SSA variable in `defset`.
// local
fn xa_air_r2u_no_esc_bargs(ops: Val, defset: Val) -> Val {
    if ops.is_none() {
        true
    } else if (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) &&
        defset.contains_key(xa_air_v_op_arg1(head(ops)))) {
        None
    } else {
        xa_air_r2u_no_esc_bargs(tail(ops), defset)
    }
}

pub fn xa_air_r2u_no_esc_ops(ops: Val, defset: Val) -> Val {
    if ops.is_none() {
        true
    } else {
        let a = head(ops);
        let tg = xa_air_v_op_tag(a);
        if al_eq(tg, sym("var")) {
            if defset.contains_key(xa_air_v_op_arg1(a)) {
                None
            } else {
                xa_air_r2u_no_esc_ops(tail(ops), defset)
            }
        } else if al_eq(tg, sym("blk-ref")) {
            if al_truthy(&(xa_air_r2u_no_esc_bargs(xa_air_v_op_arg2(a), defset))) {
                xa_air_r2u_no_esc_ops(tail(ops), defset)
            } else {
                None
            }
        } else if al_eq(tg, sym("sw-arm")) {
            let br = xa_air_v_op_arg2(a);
            if (al_eq(xa_air_v_op_tag(br), sym("blk-ref")) &&
                (!(al_truthy(&(xa_air_r2u_no_esc_bargs(xa_air_v_op_arg2(br), defset)))))) {
                None
            } else {
                xa_air_r2u_no_esc_ops(tail(ops), defset)
            }
        } else {
            xa_air_r2u_no_esc_ops(tail(ops), defset)
        }
    }
}

// local
fn xa_air_r2u_no_esc_insts(insts: Vec<Val>, i: i64, n: i64, defset: Val) -> Val {
    if (i >= n) {
        true
    } else if (!(al_truthy(&(xa_air_r2u_no_esc_ops(xa_air_inst_args(al_vec_ref(insts, i)), defset))))) {
        None
    } else {
        xa_air_r2u_no_esc_insts(insts, al_wrap((i + 1)), n, defset)
    }
}

pub fn xa_air_r2u_no_esc(blocks: Vec<Val>, b: i64, nb: i64, lset: Val, defset: Val) -> Val {
    if (b >= nb) {
        true
    } else if lset.contains_key(b) {
        xa_air_r2u_no_esc(blocks, al_wrap((b + 1)), nb, lset, defset)
    } else {
        let blk = al_vec_ref(blocks, b);
        let iv = xa_air_blk_insts(blk);
        let tm = xa_air_blk_term(blk);
        if (al_truthy(&(xa_air_r2u_no_esc_insts(iv, 0, iv.len(), defset))) &&
            (tm.is_none() || al_truthy(&(xa_air_r2u_no_esc_ops(xa_air_term_args(tm), defset))))) {
            xa_air_r2u_no_esc(blocks, al_wrap((b + 1)), nb, lset, defset)
        } else {
            None
        }
    }
}

/// Resolve constant initial `i64` (raw) or tagged `val` (`* 8`) value for `opnd`, returning `(cons is-val val-bits)` or nil.
// local
fn xa_air_r2u_init_const(opnd: Val, is_val: Val, def_m: Val, vt: Val) -> Val {
    if ((!al_truthy(&(is_val))) &&
        al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) &&
        al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(opnd)))) &&
        (xa_air_v_op_arg1(opnd) >= -1000000000000) &&
        (xa_air_v_op_arg1(opnd) <= 1000000000000)) {
        cons(None, xa_air_v_op_arg1(opnd))
    } else if ((!al_truthy(&(is_val))) && al_eq(xa_air_v_op_tag(opnd), sym("var"))) {
        let ins = def_m.get(xa_air_v_op_arg1(opnd));
        if ((!ins.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "l.sar") &&
            (xa_list_len(xa_air_inst_args(ins)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ins))), sym("imm-i")) &&
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ins))), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins)))))) &&
            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))) >= -1000000000000) &&
            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))) <= 1000000000000) &&
            (xa_air_v_op_arg1(nth(1, xa_air_inst_args(ins))) == 3)) {
            cons(None, (xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))) >> 3))
        } else {
            None
        }
    } else if (al_truthy(&(is_val)) && al_eq(xa_air_v_op_tag(opnd), sym("var"))) {
        let vn = xa_air_v_op_arg1(opnd);
        let ins = def_m.get(vn);
        let fs = xa_air_v_val_facts(vn, vt);
        let rg = if al_truthy(&(xa_air_opt_tags_has_p(fs, "fix"))) {
            xa_air_opt_bw_range_fact(fs)
        } else {
            None
        };
        if ((!ins.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "h.const") &&
            pairp(xa_air_inst_args(ins)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(xa_air_inst_args(ins)))))) &&
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) >= -100000000000) &&
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) <= 100000000000)) {
            cons(true, (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) * 8))
        } else if ((!ins.is_none()) &&
            (xa_air_inst_op(ins).to_string() == "l.fix.word") &&
            pairp(xa_air_inst_args(ins)) &&
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i")) &&
            al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(xa_air_inst_args(ins)))))) &&
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) >= -1000000000000) &&
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) <= 1000000000000)) {
            cons(true, xa_air_v_op_arg1(head(xa_air_inst_args(ins))))
        } else if ((!rg.is_none()) &&
            (head(rg) == tail(rg)) &&
            al_truthy(&(xa_air_s3_fixnum_p(head(rg)))) &&
            (head(rg) >= -1000000000) &&
            (head(rg) <= 1000000000)) {
            cons(sym("range"), (head(rg) * 8))
        } else {
            None
        }
    } else {
        None
    }
}

/// Match step `arg = iv-bits + K` (raw, wrapped in `l.fix.word`, or `(l.sar (l.add/l.sub (l.shl iv-bits 3) 8*K) 3)`).
// local
fn xa_air_r2u_step_of(arg: Val, is_val: Val, iv_bits: Val, def_m: Val) -> Val {
    if (!(al_eq(xa_air_v_op_tag(arg), sym("var")))) {
        None
    } else {
        let v0 = xa_air_v_op_arg1(arg);
        let ins0 = def_m.get(v0);
        let v1 = if (al_truthy(&(is_val)) &&
                (!ins0.is_none()) &&
                (xa_air_inst_op(ins0).to_string() == "l.fix.word") &&
                pairp(xa_air_inst_args(ins0)) &&
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins0))), sym("var"))) {
            xa_air_v_op_arg1(head(xa_air_inst_args(ins0)))
        } else {
            (if al_truthy(&(is_val)) { None } else { v0 })
        };
        let ins1 = (if v1.is_none() { None } else { def_m.get(v1) });
        if ins1.is_none() {
            None
        } else if ((xa_air_inst_op(ins1).to_string() == "l.add") || (xa_air_inst_op(ins1).to_string() == "l.sub")) {
            let as_ = xa_air_inst_args(ins1);
            let is_sub = (xa_air_inst_op(ins1).to_string() == "l.sub");
            if ((xa_list_len(as_) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) &&
                (xa_air_v_op_arg1(nth(0, as_)) == iv_bits) &&
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_)))))) {
                let k = xa_air_v_op_arg1(nth(1, as_));
                if al_truthy(&(is_sub)) {
                    al_wrap((0 - k))
                } else {
                    k
                }
            } else {
                None
            }
        } else if ((!al_truthy(&(is_val))) &&
            (xa_air_inst_op(ins1).to_string() == "l.sar") &&
            (xa_list_len(xa_air_inst_args(ins1)) == 2) &&
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ins1))), sym("var")) &&
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ins1))), sym("imm-i")) &&
            (xa_air_v_op_arg1(nth(1, xa_air_inst_args(ins1))) == 3)) {
            let a0 = def_m.get(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins1))));
            let aop = (if a0.is_none() { "" } else { xa_air_inst_op(a0).to_string() });
            let aas = (if a0.is_none() { None } else { xa_air_inst_args(a0) });
            if (((aop == "l.add") || (aop == "l.sub")) &&
                (xa_list_len(aas) == 2) &&
                al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) &&
                al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) &&
                al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas))))) &&
                ((xa_air_v_op_arg1(nth(1, aas)) & 7) == 0)) {
                let sh = def_m.get(xa_air_v_op_arg1(nth(0, aas)));
                let shas = if ((!sh.is_none()) && (xa_air_inst_op(sh).to_string() == "l.shl")) {
                    xa_air_inst_args(sh)
                } else {
                    None
                };
                if ((xa_list_len(shas) == 2) &&
                    al_eq(xa_air_v_op_tag(nth(0, shas)), sym("var")) &&
                    (xa_air_v_op_arg1(nth(0, shas)) == iv_bits) &&
                    al_eq(xa_air_v_op_tag(nth(1, shas)), sym("imm-i")) &&
                    (xa_air_v_op_arg1(nth(1, shas)) == 3)) {
                    let k = (xa_air_v_op_arg1(nth(1, aas)) >> 3);
                    if (aop == "l.sub") {
                        al_wrap((0 - k))
                    } else {
                        k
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
    }
}

/// Verify every back-edge to `hname` passes the exact same constant step `K != 0` at param `pos`.
// local
fn xa_air_r2u_all_steps(eds: Val, pre_bid: i64, is_val: Val, iv_bits: Val, def_m: Val, stp: Val) -> Val {
    if eds.is_none() {
        stp
    } else {
        let eb = head(head(eds));
        let ea = tail(head(eds));
        if (eb == pre_bid) {
            xa_air_r2u_all_steps(tail(eds), pre_bid, is_val, iv_bits, def_m, stp)
        } else {
            let k = xa_air_r2u_step_of(ea, is_val, iv_bits, def_m);
            if (k.is_none() || (k == 0)) {
                None
            } else if stp.is_none() {
                xa_air_r2u_all_steps(tail(eds), pre_bid, is_val, iv_bits, def_m, k)
            } else if (k == stp) {
                xa_air_r2u_all_steps(tail(eds), pre_bid, is_val, iv_bits, def_m, stp)
            } else {
                None
            }
        }
    }
}

/// Evaluate exact trip count `T` (`2 <= T <= max-t`) by direct bounded simulation (100% immune to off-by-one/overflow).
// local
fn xa_air_r2u_sim_trip(cur: i64, step: i64, op: Val, lim: i64, exit_on_true: Val, k: i64, max_t: i64) -> i64 {
    let cmp = (if (op == "l.ge") { (cur >= lim) } else { (if (op == "l.gt") { (cur > lim) } else { (if (op == "l.le") { (cur <= lim) } else { (if (op == "l.lt") { (cur < lim) } else { None }) }) }) });
    let exits = (if al_truthy(&(exit_on_true)) { cmp } else { (!al_truthy(&(cmp))) });
    if al_truthy(&(exits)) {
        if (k >= 1) {
            k
        } else {
            -1
        }
    } else if (k >= max_t) {
        -1
    } else if ((cur < -1000000000000) ||
        (cur > 1000000000000) ||
        (step < -1000000000000) ||
        (step > 1000000000000)) {
        -1
    } else {
        xa_air_r2u_sim_trip((cur + step), step, op, lim, exit_on_true, al_wrap((k + 1)), max_t)
    }
}

pub fn xa_air_r2u_part_preds(ps: Val, hbid: i64, idom: Val, nb: i64, exts: Val, lats: Val) -> Val {
    if ps.is_none() {
        cons(exts, lats)
    } else {
        let p = head(ps);
        if al_truthy(&(xa_air_r1_dom_p(hbid, p, idom, nb))) {
            xa_air_r2u_part_preds(tail(ps), hbid, idom, nb, exts, cons(p, lats))
        } else {
            xa_air_r2u_part_preds(tail(ps), hbid, idom, nb, cons(p, exts), lats)
        }
    }
}

pub fn xa_air_r2u_match_iv(fn_: Val, blocks: Val, hbid: i64, pre_bid: i64, lbids: Val, lset: Val, defset: Val, max_t: i64, def_m: Val, vt: Val) -> Val {
    let hblk = al_vec_ref(blocks, hbid);
    let hname = xa_air_blk_name(hblk).to_string();
    let htm = xa_air_blk_term(hblk);
    let htas = (if htm.is_none() { None } else { xa_air_term_args(htm) });
    let blkidx = xa_air_fn_blkidx(fn_);
    if (htm.is_none() ||
        (!(xa_air_term_op(htm).to_string() == "br")) ||
        (xa_list_len(htas) < 3) ||
        (!(al_eq(xa_air_v_op_tag(nth(0, htas)), sym("var")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(1, htas)), sym("blk-ref")))) ||
        (!(al_eq(xa_air_v_op_tag(nth(2, htas)), sym("blk-ref"))))) {
        None
    } else {
        let tbid = blkidx.get(xa_air_v_op_arg1(nth(1, htas)));
        let fbid = blkidx.get(xa_air_v_op_arg1(nth(2, htas)));
        let t_in = ((!tbid.is_none()) && lset.contains_key(tbid));
        let f_in = ((!fbid.is_none()) && lset.contains_key(fbid));
        let cins = def_m.get(xa_air_v_op_arg1(nth(0, htas)));
        let cop = (if cins.is_none() { "" } else { xa_air_inst_op(cins).to_string() });
        let cas = (if cins.is_none() { None } else { xa_air_inst_args(cins) });
        if (al_eq(t_in, f_in) ||
            (!((cop == "l.ge") || (cop == "l.gt") || (cop == "l.le") || (cop == "l.lt"))) ||
            (!(xa_list_len(cas) == 2)) ||
            (!(al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var")))) ||
            (!(al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i")))) ||
            (!(al_truthy(&(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))))))) {
            None
        } else {
            let iv_bits = xa_air_v_op_arg1(nth(0, cas));
            let lim = xa_air_v_op_arg1(nth(1, cas));
            let exit_on_true = (!al_truthy(&(t_in)));
            let hps = xa_air_blk_params(hblk);
            let pos_iv = xa_air_r2u_find_iv_param(hps, 0, iv_bits, xa_air_blk_insts(hblk));
            if pos_iv.is_none() {
                None
            } else {
                let pos = head(pos_iv);
                let is_val = tail(pos_iv);
                let eds = xa_air_uiv_in_edges(blocks, 0, blocks.len(), hname, pos, None);
                let p_op = xa_air_r2u_edge_for(eds, pre_bid);
                let ic = (if p_op.is_none() { None } else { xa_air_r2u_init_const(p_op, is_val, def_m, vt) });
                let stp = if ic.is_none() {
                    None
                } else {
                    xa_air_r2u_all_steps(eds, pre_bid, is_val, iv_bits, def_m, None)
                };
                let trip = if stp.is_none() {
                    -1
                } else {
                    xa_air_r2u_sim_trip(tail(ic), stp, cop, lim, exit_on_true, 0, max_t)
                };
                if (trip < 1) {
                    None
                } else {
                    xa_air_r2u_emit(
                        fn_,
                        blocks,
                        hbid,
                        pre_bid,
                        lbids,
                        lset,
                        defset,
                        trip,
                        pos,
                        ic,
                        stp,
                        iv_bits,
                        exit_on_true,
                        (if al_truthy(&(exit_on_true)) { tbid } else { fbid }),
                        vt
                    )
                }
            }
        }
    }
}

// local
fn xa_air_r2u_edge_for(eds: Val, bid: i64) -> Val {
    if eds.is_none() {
        None
    } else if (head(head(eds)) == bid) {
        tail(head(eds))
    } else {
        xa_air_r2u_edge_for(tail(eds), bid)
    }
}

// local
fn xa_air_r2u_find_iv_param(ps: Val, i: i64, iv_bits: Val, hinsts: Val) -> Val {
    if ps.is_none() {
        None
    } else {
        let p = head(ps);
        let pn = xa_air_v_param_name(p);
        let pt = xa_air_v_param_type(p).to_string();
        if ((pt == "i64") && (pn == iv_bits)) {
            cons(i, None)
        } else if ((pt == "val") && (xa_air_uiv_find_vbits(hinsts, 0, hinsts.len(), pn) == iv_bits)) {
            cons(i, true)
        } else {
            xa_air_r2u_find_iv_param(tail(ps), al_wrap((i + 1)), iv_bits, hinsts)
        }
    }
}

// local
fn xa_air_r2u_scan_fn(fn_: Val, b: i64, nb: i64, preds_m: Val, idom: Val, inst_tgts: Val, def_m: Val, vt: Val) -> Val {
    if (b >= nb) {
        None
    } else {
        let r = xa_air_r2u_try_header(fn_, xa_air_fn_blocks(fn_), b, preds_m, idom, inst_tgts, def_m, vt);
        if r.is_none() {
            xa_air_r2u_scan_fn(fn_, al_wrap((b + 1)), nb, preds_m, idom, inst_tgts, def_m, vt)
        } else {
            r
        }
    }
}

pub fn xa_air_r2u_rounds(fn_: Val, rem: i64) -> Val {
    if (rem <= 0) {
        fn_
    } else {
        let blocks = xa_air_fn_blocks(fn_);
        let nb = blocks.len();
        if (nb < 3) {
            fn_
        } else {
            let blkidx = xa_air_fn_blkidx(fn_);
            let vt = xa_air_fn_valtbl(fn_);
            let idom = nth(2, xa_air_opt_blks_pri(blocks, blkidx));
            let preds_m = xa_air_r2u_preds(blocks, 0, nb, blkidx, HashMap::new());
            let inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, HashMap::new());
            let def_m = nth(
                0,
                xa_air_r1_scan_blks(blocks, 0, nb, HashMap::new(), HashMap::new(), HashMap::new(), HashMap::new())
            );
            let r = xa_air_r2u_scan_fn(fn_, 1, nb, preds_m, idom, inst_tgts, def_m, vt);
            if r.is_none() {
                fn_
            } else {
                xa_air_r2u_rounds(r, al_wrap((rem - 1)))
            }
        }
    }
}

