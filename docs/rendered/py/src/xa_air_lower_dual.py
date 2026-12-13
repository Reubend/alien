# [Alien pure view (python) | 253 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Single-pass `let` binding splitter for `xa-air-l-cw-ev-form`: returns `(names . rhss)` or `'bad` on malformed binding.
def xa_air_l_cw_let_split(bs, nacc, racc):
    if (bs is None):
        return cons(reverse(nacc), reverse(racc))
    elif (not pairp(bs)):
        return sym("bad")
    else:
        p = xa_air_l_let_bind_name(head(bs))
        if (p is None):
            return sym("bad")
        else:
            return xa_air_l_cw_let_split(tail(bs), cons(head(p), nacc), cons(nth(1, p), racc))

# Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`) against symbol-keyed local scope `vm`.
def xa_air_l_cw_cond_default_p(tst, vm, fn_sigs):
    if al_eq(tst, True):
        return (al_bool((not (True in vm))) and al_bool((not al_truthy(xa_sb_has_p("t", fn_sigs)))))
    elif al_eq(tst, sym("else")):
        return (al_bool((not (sym("else") in vm))) and al_bool((not al_truthy(xa_sb_has_p("else", fn_sigs)))))
    elif al_eq(tst, sym("otherwise")):
        return (
            al_bool((not (sym("otherwise") in vm))) and
            al_bool((not al_truthy(xa_sb_has_p("otherwise", fn_sigs))))
        )
    else:
        return None

# Filter caller list `ks` to names present in `dm` so non-`dm` callers recorded by `xa-air-l-cwh-walk-ext` never enter `xa-air-l-cw-fix-loop`.
# local
def xa_air_l_cwh_only_dm(ks, dm, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_l_cwh_only_dm(tail(ks), dm, (cons(head(ks), acc) if al_truthy(xa_sb_has_p(head(ks), dm)) else acc))

# Worklist fixpoint body of `xa-air-l-cw-fix` after optional initial queue ordering.
def xa_air_l_cw_fix_loop(q, qs, dm, ctx, fuel, logs):
    if (q is None):
        return cons(ctx, logs)
    elif (fuel <= 0):
        return cons(xa_air_l_cw_ctx_set(ctx, 4, xa_air_l_cw_none_kinds(map_keys(ctx[4]), ctx[4])), None)
    else:
        nm = head(q)
        qs1 = map_del(qs, nm)
        de = xa_sb_get_val(nm, dm)
        if (de is None):
            return xa_air_l_cw_fix_loop(tail(q), qs1, dm, ctx, fuel, logs)
        else:
            r = xa_air_l_cw_walk_def_sq(
                head(de),
                tail(de),
                xa_air_l_cw_ctx_set(xa_air_l_cw_ctx_set(ctx, 6, nm), 7, [sym("log")])
            )
            ctx1 = xa_air_l_cw_ctx_set(tail(r), 7, None)
            nlogs = xa_sb_put(nm, cons(head(r), reverse(tail(tail(r)[7]))), logs)
            old = xa_sb_get_val(nm, ctx1[4])
            nk = xa_air_l_cw_join(old, head(r))
            if al_equal(nk, old):
                return xa_air_l_cw_fix_loop(tail(q), qs1, dm, ctx1, al_wrap((fuel - 1)), nlogs)
            else:
                ctx2 = xa_air_l_cw_ctx_set(ctx1, 4, xa_sb_put(nm, nk, ctx1[4]))
                cs = xa_sb_get_val(nm, ctx2[5])
                ks = (None if (cs is None) else xa_air_l_cwh_only_dm(map_keys(cs), dm, None))
                eq1 = xa_air_l_cw_enqueue(
                    (
                        xa_air_l_cw_drop_name(ks, nm, None)
                        if (al_truthy(xa_sb_has_p(nm, cs)) and
                            (not al_truthy(xa_air_l_cw_mv_p(nk))) and
                            al_truthy(xa_air_l_cw_tail_self_p(nm, nth(4, head(de)))))
                        else ks
                    ),
                    tail(q),
                    qs1
                )
                return xa_air_l_cw_fix_loop(head(eq1), tail(eq1), dm, ctx2, al_wrap((fuel - 1)), nlogs)

# Collect uniquely-named non-`dm` definitions (e.g. return-guarded defs) into `(ext-dm . ext-ord)` so `xa-air-l-cwh-solve-fast`
# caches their call/escape event logs and `dm`-callee edges, avoiding repeated full AST walks across `iter-inc` rounds.
# local
# !unique: em: !map, dups: !map
def xa_air_l_cwh_ext_defs(defs, sqs, dm, em: dict[Any, Any], dups: dict[Any, Any], ord):
    if (defs is None):
        return cons(em, reverse(ord))
    else:
        d = head(defs)
        sq = head(sqs)
        nm = nth(0, d)
        if ((not stringp(nm)) or al_truthy(xa_sb_has_p(nm, dm)) or (nm in dups)):
            return xa_air_l_cwh_ext_defs(tail(defs), tail(sqs), dm, em, dups, ord)
        elif (nm in em):
            return xa_air_l_cwh_ext_defs(tail(defs), tail(sqs), dm, map_del(em, nm), map_put(dups, nm, True), ord)
        else:
            return xa_air_l_cwh_ext_defs(tail(defs), tail(sqs), dm, map_put(em, nm, cons(d, sq)), dups, cons(nm, ord))

# Walk non-`dm` definitions `names` once with logging enabled (`cur-fn` set when `rec-callers` is true so `dm` callees
# record their non-`dm` callers), returning `(ctx . ext-logs)`.
# local
def xa_air_l_cwh_walk_ext(names, ext_dm, ctx, ext_logs, rec_callers):
    if (names is None):
        return cons(ctx, ext_logs)
    else:
        nm = head(names)
        de = xa_sb_get_val(nm, ext_dm)
        if (de is None):
            return xa_air_l_cwh_walk_ext(tail(names), ext_dm, ctx, ext_logs, rec_callers)
        else:
            c0 = xa_air_l_cw_ctx_set(
                xa_air_l_cw_ctx_set(ctx, 6, (nm if al_truthy(rec_callers) else None)),
                7,
                [sym("log")]
            )
            r = xa_air_l_cw_walk_def_sq(head(de), tail(de), c0)
            ctx1 = xa_air_l_cw_ctx_set(xa_air_l_cw_ctx_set(tail(r), 7, None), 6, None)
            nlogs = xa_sb_put(nm, cons(head(r), reverse(tail(tail(r)[7]))), ext_logs)
            return xa_air_l_cwh_walk_ext(tail(names), ext_dm, ctx1, nlogs, rec_callers)

# Replay cached event logs from both `logs` (`dm`) and `ext-logs` (`ext-dm`) in exact definition order, falling back to
# `xa-air-l-cw-walk-def-sq` only for uncached or duplicate-named definitions.
# local
def xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs, ext_logs, ctx, bks):
    if (defs is None):
        return cons(ctx, bks)
    else:
        d = head(defs)
        nm = nth(0, d)
        lg = (xa_sb_get_val(nm, logs) if stringp(nm) else None)
        de = (None if (lg is None) else xa_sb_get_val(nm, dm))
        elg = (None if (pairp(de) and al_eq(head(de), d)) else (xa_sb_get_val(nm, ext_logs) if stringp(nm) else None))
        ede = (None if (elg is None) else xa_sb_get_val(nm, ext_dm))
        r = (cons(head(lg), xa_air_l_cw_replay(tail(lg), ctx)) if (pairp(de) and al_eq(head(de), d)) else (cons(head(elg), xa_air_l_cw_replay(tail(elg), ctx)) if (pairp(ede) and al_eq(head(ede), d)) else xa_air_l_cw_walk_def_sq(d, head(sqs), ctx)))
        return xa_air_l_cw_scan_logged2(tail(defs), tail(sqs), dm, ext_dm, logs, ext_logs, tail(r), (xa_sb_put(nm, head(r), bks) if stringp(nm) else bks))

# Backward BFS over `callers0` restricted to `dm` from `hyps` keys, returning `(aff-list . aff-set)`.
# local
# !unique: seen: !map
def xa_air_l_cwh_aff_bfs(wl, q, callers, dm, seen: dict[Any, Any], acc):
    if (wl is None):
        if (q is None):
            return cons(acc, seen)
        else:
            return xa_air_l_cwh_aff_bfs(reverse(q), None, callers, dm, seen, acc)
    else:
        cs = xa_sb_get_val(head(wl), callers)
        ks = (None if (cs is None) else map_keys(cs))
        return xa_air_l_cwh_aff_bfs_add(ks, tail(wl), q, callers, dm, seen, acc)

# Enqueue unseen `dm` callers `ks` onto the backward BFS frontier.
# local
# !unique: seen: !map
def xa_air_l_cwh_aff_bfs_add(ks, wl, q, callers, dm, seen: dict[Any, Any], acc):
    if (ks is None):
        return xa_air_l_cwh_aff_bfs(wl, q, callers, dm, seen, acc)
    else:
        c = head(ks)
        if (al_truthy(xa_sb_has_p(c, dm)) and (not (c in seen))):
            return xa_air_l_cwh_aff_bfs_add(tail(ks), wl, cons(c, q), callers, dm, map_put(seen, c, True), cons(c, acc))
        else:
            return xa_air_l_cwh_aff_bfs_add(tail(ks), wl, q, callers, dm, seen, acc)

# Seed backward BFS with hypothesis targets in `dm`.
# local
# !unique: seen: !map
def xa_air_l_cwh_aff_seed(ks, callers, dm, wl, seen: dict[Any, Any]):
    if (ks is None):
        return xa_air_l_cwh_aff_bfs(wl, None, callers, dm, seen, wl)
    else:
        nm = head(ks)
        if (al_truthy(xa_sb_has_p(nm, dm)) and (not (nm in seen))):
            return xa_air_l_cwh_aff_seed(tail(ks), callers, dm, cons(nm, wl), map_put(seen, nm, True))
        else:
            return xa_air_l_cwh_aff_seed(tail(ks), callers, dm, wl, seen)

# Reset return kinds of affected `dm` names `xs` to `'bot`.
# local
def xa_air_l_cwh_reset_rk(xs, rk):
    if (xs is None):
        return rk
    else:
        return xa_air_l_cwh_reset_rk(tail(xs), xa_sb_put(head(xs), sym("bot"), rk))

# Mark every `ext-dm` name in `ks` inside `dirty` and prepend unseen ones to `ord`.
# local
def xa_air_l_cwh_mark_ext(ks, ext_dm, dirty, ord):
    if (ks is None):
        return cons(dirty, ord)
    else:
        nm = head(ks)
        if (al_truthy(xa_sb_has_p(nm, ext_dm)) and (not (nm in dirty))):
            return xa_air_l_cwh_mark_ext(tail(ks), ext_dm, map_put(dirty, nm, True), cons(nm, ord))
        else:
            return xa_air_l_cwh_mark_ext(tail(ks), ext_dm, dirty, ord)

# Mark every `ext-dm` direct caller of an `aff` function whose inferred return kind changed between `rk0` and `rk1`.
# local
def xa_air_l_cwh_dirty_ext_callers(aff, rk0, rk1, callers0, ext_dm, dirty, ord):
    if (aff is None):
        return ord
    else:
        nm = head(aff)
        if al_equal(xa_sb_get_val(nm, rk1), xa_sb_get_val(nm, rk0)):
            return xa_air_l_cwh_dirty_ext_callers(tail(aff), rk0, rk1, callers0, ext_dm, dirty, ord)
        else:
            cs = xa_sb_get_val(nm, callers0)
            r = (cons(dirty, ord) if (cs is None) else xa_air_l_cwh_mark_ext(map_keys(cs), ext_dm, dirty, ord))
            return xa_air_l_cwh_dirty_ext_callers(tail(aff), rk0, rk1, callers0, ext_dm, head(r), tail(r))

# Base closed-world walk caching both `dm` logs and non-`dm` (`ext-dm`) logs + callers for incremental rounds.
# local
def xa_air_l_cwh_pass_raw(defs, sqs, ir, ext, cands, fn_sigs, elig):
    dm = head(ir)
    names = tail(ir)
    ext_dm = head(ext)
    ext_ord = tail(ext)
    bottoms = xa_air_l_cw_bot_kinds(names, {})
    eh = cons(elig, {})
    ctx0 = [cands, fn_sigs, {}, {}, bottoms, {}, None, None, {}, {}, eh, {}, {}]
    fx = xa_air_l_cw_fix(names, bottoms, dm, ctx0, al_wrap((al_wrap((8 * xa_list_len(names))) + 64)), {})
    ctx1 = head(fx)
    logs0 = tail(fx)
    if (logs0 is None):
        sctx = [
            cands,
            fn_sigs,
            xa_air_l_cw_init_proofs(map_keys(cands), cands, {}),
            {},
            ctx1[4],
            {},
            None,
            None,
            ctx1[8],
            ctx1[9],
            eh,
            {},
            {}
        ]
        sr = xa_air_l_cw_scan_defs(defs, sqs, sctx, {})
        return [sr, ctx1, None, None]
    else:
        er = xa_air_l_cwh_walk_ext(ext_ord, ext_dm, ctx1, {}, True)
        ctx2 = head(er)
        ext_logs0 = tail(er)
        sctx = [
            cands,
            fn_sigs,
            xa_air_l_cw_init_proofs(map_keys(cands), cands, {}),
            {},
            ctx2[4],
            {},
            None,
            None,
            ctx2[8],
            ctx2[9],
            eh,
            {},
            {}
        ]
        sr = xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs0, ext_logs0, sctx, {})
        return [sr, ctx2, logs0, ext_logs0]

# Incremental closed-world walk under `hyps`: re-walks only affected `dm` defs and dirty `ext-dm` defs (those in `hyps`
# or directly calling a `dm` function whose return kind changed), replaying all other cached logs in exact `defs` order.
# local
def xa_air_l_cwh_pass_inc(defs, sqs, ir, ext, cands, fn_sigs, elig, hyps, base):
    logs0 = nth(2, base)
    if (logs0 is None):
        return xa_cwh_pass(defs, sqs, ir, cands, fn_sigs, elig, hyps)
    else:
        dm = head(ir)
        names = tail(ir)
        ext_dm = head(ext)
        ext_logs0 = nth(3, base)
        ctx_b = nth(1, base)
        rk0 = ctx_b[4]
        callers0 = ctx_b[5]
        bcache0 = ctx_b[8]
        rcache0 = ctx_b[9]
        aff = xa_air_l_cwh_aff_seed(map_keys(hyps), callers0, dm, None, {})
        aff_list = head(aff)
        aff_set = tail(aff)
        eh = cons(elig, hyps)
        d0 = xa_air_l_cwh_mark_ext(map_keys(hyps), ext_dm, {}, None)
        if (aff_list is None):
            c0 = [cands, fn_sigs, {}, {}, rk0, {}, None, None, bcache0, rcache0, eh, {}, {}]
            er = (
                cons(c0, ext_logs0)
                if (tail(d0) is None)
                else xa_air_l_cwh_walk_ext(tail(d0), ext_dm, c0, ext_logs0, None)
            )
            c1 = head(er)
            sctx = [
                cands,
                fn_sigs,
                xa_air_l_cw_init_proofs(map_keys(cands), cands, {}),
                {},
                rk0,
                {},
                None,
                None,
                c1[8],
                c1[9],
                eh,
                {},
                {}
            ]
            return xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs0, tail(er), sctx, {})
        else:
            rk_seed = xa_air_l_cwh_reset_rk(aff_list, rk0)
            ctx0 = [cands, fn_sigs, {}, {}, rk_seed, callers0, None, None, bcache0, rcache0, eh, {}, {}]
            fx = xa_air_l_cw_fix(
                aff_list,
                aff_set,
                dm,
                ctx0,
                al_wrap((al_wrap((8 * xa_list_len(names))) + 64)),
                logs0
            )
            ctx1 = head(fx)
            logs1 = tail(fx)
            if (logs1 is None):
                sctx = [
                    cands,
                    fn_sigs,
                    xa_air_l_cw_init_proofs(map_keys(cands), cands, {}),
                    {},
                    ctx1[4],
                    {},
                    None,
                    None,
                    ctx1[8],
                    ctx1[9],
                    eh,
                    {},
                    {}
                ]
                return xa_air_l_cw_scan_defs(defs, sqs, sctx, {})
            else:
                rk1 = ctx1[4]
                dord = xa_air_l_cwh_dirty_ext_callers(aff_list, rk0, rk1, callers0, ext_dm, head(d0), tail(d0))
                er = (
                    cons(ctx1, ext_logs0)
                    if (dord is None)
                    else xa_air_l_cwh_walk_ext(dord, ext_dm, ctx1, ext_logs0, None)
                )
                ctx2 = head(er)
                sctx = [
                    cands,
                    fn_sigs,
                    xa_air_l_cw_init_proofs(map_keys(cands), cands, {}),
                    {},
                    rk1,
                    {},
                    None,
                    None,
                    ctx2[8],
                    ctx2[9],
                    eh,
                    {},
                    {}
                ]
                return xa_air_l_cw_scan_logged2(defs, sqs, dm, ext_dm, logs1, tail(er), sctx, {})

# Incremental hypothesis solver loop using cached `ext-dm` logs.
# local
def xa_air_l_cwh_iter_fast(defs, sqs, ir, ext, cands, fn_sigs, elig, hyps, sr0, b0, round):
    sr = xa_air_l_cwh_pass_inc(defs, sqs, ir, ext, cands, fn_sigs, elig, hyps, b0)
    pr = xa_cwh_prune(map_keys(hyps), hyps, head(sr)[11], head(sr)[3], None)
    if (not al_truthy(tail(pr))):
        return sr
    elif ((round >= 4) or al_num_eq(al_len(head(pr)), 0)):
        return sr0
    else:
        return xa_air_l_cwh_iter_fast(defs, sqs, ir, ext, cands, fn_sigs, elig, head(pr), sr0, b0, al_wrap((round + 1)))

# Fast drop-in replacement for `xa-cwh-solve` caching both `dm` and return-guarded `ext-dm` event logs.
def xa_air_l_cwh_solve_fast(defs, sqs, cands, fn_sigs, elig):
    ir = xa_air_l_cw_infer_defs(defs, sqs, {}, None)
    ext = xa_air_l_cwh_ext_defs(defs, sqs, head(ir), {}, {}, None)
    b0 = xa_air_l_cwh_pass_raw(defs, sqs, ir, ext, cands, fn_sigs, elig)
    sr0 = nth(0, b0)
    seeds = xa_cwh_seeds(defs, sqs, elig, head(sr0), {})
    if al_num_eq(al_len(seeds), 0):
        return sr0
    else:
        return xa_air_l_cwh_iter_fast(defs, sqs, ir, ext, cands, fn_sigs, elig, seeds, sr0, b0, 0)

# Filter `defs` to only definitions whose name is present in `pm`.
def xa_air_l_rcc_filter_defs(defs, pm, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        nm = nth(0, d)
        return xa_air_l_rcc_filter_defs(tail(defs), pm, (cons(d, acc) if (stringp(nm) and al_truthy(xa_sb_has_p(nm, pm))) else acc))

# Attach `(ptys . rty)` to the signature of every function with a raw parameter or return using `fn-sigs` arities directly.
def xa_air_l_rcc_attach_direct(names, pm, rset, fn_sigs):
    if (names is None):
        return fn_sigs
    else:
        nm = head(names)
        sig = xa_sb_get_val(nm, fn_sigs)
        if ((not pairp(sig)) or (xa_list_len(sig) < 5)):
            return xa_air_l_rcc_attach_direct(tail(names), pm, rset, fn_sigs)
        else:
            ptys0 = xa_sb_get_val(nm, pm)
            ptys = (xa_air_l_n_vals(nth(0, sig), None) if (ptys0 is None) else ptys0)
            rty = ("f64" if al_truthy(xa_sb_has_p(nm, rset)) else "val")
            return xa_air_l_rcc_attach_direct(tail(names), pm, rset, xa_sb_put(
                nm,
                [nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), cons(ptys, rty)],
                fn_sigs
            ))

# True when dual entries may be built: not for an `.xao` unit (other units call its names directly), `--lib`,
# the sandbox (its step budget counts calls), `--profile` (counters are kept per name) or `--check-contracts`.
def xa_air_l_dual_on_p(cmod):
    op = xa_cmod_xcmobjpfx(cmod)
    lp = xa_cmod_lib_prefix(cmod)
    return (
        (al_bool((op is None)) or al_equal(al_len(op), 0)) and
        (
            (al_bool((lp is None)) or al_equal(al_len(lp), 0)) and
            (
                al_bool((xa_cmod_xcmprof(cmod) is None)) and
                (
                    al_bool((not al_truthy(xa_cmod_sandbox_p(cmod)))) and
                    al_bool((not al_truthy(xa_cmod_contracts_p(cmod))))
                )
            )
        )
    )

# True when W13-B closed-world `raw-mv` / `raw-f64-v2` promotion is enabled for `cmod`: off for `.xao`, `--lib`,
# JIT host builds, `--trace`, `--no-typecheck`, `--profile*`, `--check-contracts` and sandboxed builds.
def xa_air_w13b_mode_on_p(cmod):
    return (
        (
            al_bool((xa_cmod_trace_fn(cmod) is None)) and
            (
                al_bool((not al_truthy(xa_cmod_no_typecheck_p(cmod)))) and
                al_bool((not al_truthy(xa_air_m4b_pre_jit_p(cmod))))
            )
        )
        if al_truthy(xa_air_l_dual_on_p(cmod))
        else None
    )

# Name of the raw worker of dual-entry function `nm`.
def xa_air_l_dual_wname(nm):
    return ("__air_lam_" + (nm + "_f64"))

# Worker the signature `sig` of a dual-entry function sends direct calls to (slots 6..7 `'dual W`), else nil.
def xa_air_l_dual_target(sig):
    if al_eq(xa_air_l_nth_or_nil(sig, 6), sym("dual")):
        return xa_air_l_nth_or_nil(sig, 7)
    else:
        return None

# Lambda-lifting root of definition `fname`: a dual-entry worker lifts its lambdas as its wrapper's own, so they get
# the wrapper's labels and backtrace name.
def xa_air_l_dual_root(fname, fn_sigs):
    o = (xa_air_lam_owner(fname) if stringp(fname) else None)
    if (stringp(o) and al_equal(xa_air_l_dual_target(xa_sb_get_val(o, fn_sigs)), fname)):
        return o
    else:
        return fname

# True when definition `d` is a dual-entry candidate: visible outside its module, neither the entry, a main
# definition nor a runtime hook, with an `f64` parameter guard or a single `f64` return guard, string parameter names,
# a worker name free both as a definition and as a parameter (the wrapper's call of the worker would reach the
# parameter), no local binding of an f64 builtin name (xa-air-l-dual-shadow-p), and not an -O2 inlinable struct field
# accessor (7c inlines those instead).
def xa_air_l_dual_cand_p(d, locals, exports, fn_sigs, cmod, tfn):
    nm = nth(0, d)
    rg = nth(7, d)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    al_bool((not al_truthy(xa_sb_has_p(xa_air_l_dual_wname(nm), fn_sigs)))) and
                                    (
                                        al_bool((not al_truthy(xa_sb_has_p(
                                            xa_air_l_dual_wname(nm),
                                            xa_air_l_dual_bind_names(nth(9, d), xa_air_l_dual_bind_names(nth(1, d), {}))
                                        )))) and
                                        (
                                            al_bool((not al_truthy(xa_air_l_dual_shadow_p(d)))) and
                                            al_bool((not (al_truthy(xa_cmod_o2_p(cmod)) and
                                                (not (xa_cmod_typtbl(cmod) is None)) and
                                                (not (xa_air_l_sacc_entry(d, fn_sigs, cmod) is None)))))
                                        )
                                    )
                                )
                                if al_truthy(xa_air_l_dual_names_p(nth(9, d), xa_list_len(nth(1, d))))
                                else None
                            )
                            if al_truthy(al_or(
                                xa_air_l_dual_f64_p(nth(6, d)),
                                lambda: (
                                    al_equal(nth(2, d), 1) and
                                    (pairp(rg) and (al_bool((tail(rg) is None)) and al_equal(head(rg), "f64")))
                                )
                            ))
                            else None
                        )
                        if (not al_truthy(xa_air_l_cw_hook_name_p(nm)))
                        else None
                    )
                    if al_truthy((True if (not al_truthy(xa_sb_get_val(nm, locals))) else xa_sb_has_p(nm, exports)))
                    else None
                )
                if (not al_equal(nm, tfn))
                else None
            )
            if (nth(5, d) is None)
            else None
        )
        if stringp(nm)
        else None
    )

# True when `d` binds the name of an f64 builtin the unboxed convention reads as an unboxed use
# (xa-air-l-rcc-f64-op-class) as a parameter, a `let`/`let*`/`bind`/`mv-let`/`lambda` binder or a `match` pattern
# variable: a call of that local would get a raw parameter re-boxed, a new object in place of the caller's.
def xa_air_l_dual_shadow_p(d):
    return al_or(
        xa_air_l_dual_binders_op_p(nth(9, d)),
        lambda: al_or(
            xa_air_l_dual_binders_op_p(nth(1, d)),
            lambda: xa_air_l_dual_shadow_scan((nth(4, d) if pairp(nth(4, d)) else None))
        )
    )

# True when a symbol or string anywhere in the worklist `stk` (a `match` pattern, deep) names an f64 builtin.
def xa_air_l_dual_op_names_p(stk):
    if (stk is None):
        return None
    elif pairp(head(stk)):
        return xa_air_l_dual_op_names_p(cons(head(head(stk)), cons(tail(head(stk)), tail(stk))))
    elif al_truthy(xa_air_l_dual_op_name_p(head(stk))):
        return True
    else:
        return xa_air_l_dual_op_names_p(tail(stk))

# True when binder `b` (a string or symbol) names an f64 builtin the unboxed convention reads as an unboxed use.
def xa_air_l_dual_op_name_p(b):
    h = (xa_bi_name(b) if stringp(b) else (xa_bi_name(symbol_to_string(b)) if (symbolp(b) and (not (b is None))) else None))
    return (
        stringp(h) and
        (
            al_bool((xa_air_l_rcc_f64_op_class(h, None) > 0)) or
            (
                al_equal(h, "f64-vec-set") or
                (al_equal(h, "f32-vec-set") or (al_equal(h, "ffi-write-f64") or al_equal(h, "ffi-write-f32")))
            )
        )
    )

# True when a form of the worklist `stk` binds an f64 builtin name (xa-air-l-dual-shadow-p).
def xa_air_l_dual_shadow_scan(stk):
    if (stk is None):
        return None
    elif (not pairp(head(stk))):
        return xa_air_l_dual_shadow_scan(tail(stk))
    else:
        e = head(stk)
        h = (symbol_to_string(head(e)) if (symbolp(head(e)) and (not (head(e) is None))) else "")
        if ((al_equal(h, "let") or
                al_equal(h, "let*") or
                al_equal(h, "bind") or
                al_equal(h, "mv-let") or
                al_equal(h, "lambda")) and
            pairp(tail(e)) and
            al_truthy(xa_air_l_dual_binders_op_p(nth(1, e)))):
            return True
        elif (al_equal(h, "match") and
            al_truthy(xa_air_l_dual_patterns_op_p((tail(tail(e)) if pairp(tail(e)) else None)))):
            return True
        else:
            return xa_air_l_dual_shadow_scan(xa_air_l_dual_push_all(e, tail(stk)))

# True when a binder list `bs` (names, `(name init)` or `((name type) init)` forms) names an f64 builtin.
def xa_air_l_dual_binders_op_p(bs):
    if (not pairp(bs)):
        return xa_air_l_dual_op_name_p(bs)
    elif al_truthy(xa_air_l_dual_op_name_p((head(bs) if (not pairp(head(bs))) else (head(head(head(bs))) if pairp(head(head(bs))) else head(head(bs)))))):
        return True
    else:
        return xa_air_l_dual_binders_op_p(tail(bs))

# True when the pattern of a `match` clause of `cls` holds an f64 builtin name (a pattern variable).
def xa_air_l_dual_patterns_op_p(cls):
    if (not pairp(cls)):
        return None
    elif (pairp(head(cls)) and al_truthy(xa_air_l_dual_op_names_p([head(head(cls))]))):
        return True
    else:
        return xa_air_l_dual_patterns_op_p(tail(cls))

# Worklist `stk` plus the elements of the (possibly improper) list `xs`.
def xa_air_l_dual_push_all(xs, stk):
    if pairp(xs):
        return xa_air_l_dual_push_all(tail(xs), cons(head(xs), stk))
    else:
        return stk

# True when a guard list holds an `f64` scalar guard.
def xa_air_l_dual_f64_p(gs):
    if (not pairp(gs)):
        return None
    elif al_equal(head(gs), "f64"):
        return True
    else:
        return xa_air_l_dual_f64_p(tail(gs))

# True when `names` is a list of exactly `n` strings.
def xa_air_l_dual_names_p(names, n):
    if (names is None):
        return al_bool(al_num_eq(n, 0))
    elif ((not pairp(names)) or (not stringp(head(names)))):
        return None
    else:
        return xa_air_l_dual_names_p(tail(names), al_wrap((n - 1)))

# Dual-entry candidates of `defs` (none in `cands`, the closed-world candidates), each mapped to its guard kinds as
# xa-air-l-cw-cands maps a candidate. When W13-B closed-world promotion is active and `cands` is non-empty, records
# a `"__w13b_cw__"` sentinel carrying `cands` so `xa-air-l-dual-finish` always runs (skipped by `xa-air-l-dual-merge`).
def xa_air_l_dual_cands(defs, locals, exports, fn_sigs, cmod, tfn, cands, acc):
    if (defs is None):
        if (al_truthy(xa_air_w13b_mode_on_p(cmod)) and (al_len(cands) > 0)):
            return xa_sb_put("__w13b_cw__", cands, acc)
        else:
            return acc
    else:
        d = head(defs)
        return xa_air_l_dual_cands(tail(defs), locals, exports, fn_sigs, cmod, tfn, cands, (
            xa_sb_put(nth(0, d), xa_air_l_cw_guards(d), acc)
            if (stringp(nth(0, d)) and
                (not al_truthy(xa_sb_has_p(nth(0, d), cands))) and
                (not al_truthy(xa_sb_has_p(nth(0, d), acc))) and
                al_truthy(xa_air_l_dual_cand_p(d, locals, exports, fn_sigs, cmod, tfn)))
            else acc
        ))

# Map `m` with the entries of `src` named by `ks` added (skipping the `"__w13b_cw__"` sentinel).
def xa_air_l_dual_merge(ks, src, m):
    if (ks is None):
        return m
    elif al_equal(head(ks), "__w13b_cw__"):
        return xa_air_l_dual_merge(tail(ks), src, m)
    else:
        return xa_air_l_dual_merge(tail(ks), src, xa_sb_put(head(ks), xa_sb_get_val(head(ks), src), m))

# Set `acc` plus each key of `ks` that set `b` holds (`in-p` true) or lacks (`in-p` nil).
def xa_air_l_dual_filter(ks, b, in_p, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_l_dual_filter(tail(ks), b, in_p, (
            xa_sb_put(head(ks), True, acc)
            if al_eq(al_bool((not al_truthy(xa_sb_has_p(head(ks), b)))), al_bool((not al_truthy(in_p))))
            else acc
        ))

# Closed-world context `ctx` with escaped set (slot 3) `esc`, boxed-return set (slot 13) `noraw` and set (slot 14)
# `skip` of the functions only ever entered from outside (xa-air-l-rcc-tail-map).
def xa_air_l_dual_ctx(ctx, esc, noraw, skip):
    return [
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

# True when context `ctx` keeps dual-entry candidate `nm` boxed-return (used as a value, or not always fresh).
def xa_air_l_dual_noraw_p(nm, ctx):
    return (xa_sb_has_p(nm, ctx[13]) if (al_len(ctx) > 13) else None)

# The set of functions only ever entered from outside that context `ctx` carries (slot 14), else nil.
def xa_air_l_dual_skip(ctx):
    if (al_len(ctx) > 14):
        return ctx[14]
    else:
        return None

# Closed-world W13-B worker name for non-escaped `def-` function `nm` (`_rmv`, `_rmv6` on Win64, or `_cwv2`).
def xa_air_w13b_cw_wname(nm, sfx):
    return ("__air_lam_" + (nm + sfx))

# Collect closed-world `def-` functions in `cands0` (not in `esc`, not in `duals`, free worker name) eligible for
# W13-B `raw-mv` (`2 <= retcnt <= 8`) or `raw-f64-v2` (`> 8` raw f64 params on non-Win64), returning `nm -> wname`.
def xa_air_w13b_cw_workers(defs, cands0, esc, duals, fs, win64_p, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        nm = nth(0, d)
        rc = nth(2, d)
        rcc = (xa_air_l_rcc_of(nm, fs) if stringp(nm) else None)
        nf64 = (xa_air_l_dual_count_f64(head(rcc), 0) if (pairp(rcc) and pairp(head(rcc))) else 0)
        rmv_p = (numberp(rc) and (al_bool((rc >= 2)) and al_bool((rc <= 8))))
        v2_p = (al_bool((not al_truthy(win64_p))) and al_bool((nf64 > 8)))
        sfx = ("_rmv6" if (al_truthy(rmv_p) and al_truthy(win64_p)) else ("_rmv" if al_truthy(rmv_p) else ("_cwv2" if al_truthy(v2_p) else None)))
        wn = (None if (sfx is None) else xa_air_w13b_cw_wname(nm, sfx))
        ok = (
            (
                (
                    (
                        al_bool((not al_truthy(xa_sb_has_p(nm, esc)))) and
                        (
                            al_bool((not al_truthy(xa_sb_has_p(nm, duals)))) and
                            (
                                al_bool((not al_truthy(xa_sb_has_p(wn, fs)))) and
                                al_bool((not al_truthy(xa_sb_has_p(wn, xa_air_l_dual_bind_names(nth(9, d), xa_air_l_dual_bind_names(nth(1, d), {}))))))
                            )
                        )
                    )
                    if al_truthy(xa_sb_has_p(nm, cands0))
                    else None
                )
                if stringp(nm)
                else None
            )
            if (not (wn is None))
            else None
        )
        return xa_air_w13b_cw_workers(tail(defs), cands0, esc, duals, fs, win64_p, (xa_sb_put(nm, wn, acc) if al_truthy(ok) else acc))

# Tag a worker function's `fn-sigs` entry with internal `'w13b-worker` marker and `kind` (never set on user fns).
def xa_air_w13b_mark_worker_sig(sig, kind):
    return [
        nth(0, sig),
        nth(1, sig),
        nth(2, sig),
        nth(3, sig),
        nth(4, sig),
        nth(5, sig),
        sym("w13b-worker"),
        kind
    ]

# Attach `"closed-world"` attribute to a lowered AIR-H function ONLY when its `fn-sigs` entry was marked by
# `xa-air-w13b-cw-sigs` or `xa-air-l-dual-sigs-opts` (prevents arbitrary user functions named `__air_lam_*` from promoting).
def xa_air_w13b_def_attrs(fname, fnsigs, attrs):
    sig = xa_sb_get_val(fname, fnsigs)
    if (pairp(sig) and (xa_list_len(sig) > 7) and al_eq(nth(6, sig), sym("w13b-worker"))):
        return cons("closed-world", attrs)
    else:
        return attrs

# Redirect `fn-sigs` entries for closed-world `def-` workers `ks` (`nm -> wn`) via `'dual wn` (no boxed wrapper).
def xa_air_w13b_cw_sigs(ks, cwm, fs):
    if (ks is None):
        return fs
    else:
        nm = head(ks)
        wn = xa_sb_get_val(nm, cwm)
        sig = xa_sb_get_val(nm, fs)
        kind = (sym("rmv6") if al_truthy(xa_air_w13b_ends_with_p(wn, "_rmv6")) else (sym("rmv") if al_truthy(xa_air_w13b_ends_with_p(wn, "_rmv")) else sym("cwv2")))
        return xa_air_w13b_cw_sigs(tail(ks), cwm, xa_sb_put(
            nm,
            [nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), None, sym("dual"), wn],
            xa_sb_put(wn, xa_air_w13b_mark_worker_sig(sig, kind), fs)
        ))

# Build a list of `n` `nil` forms for an unreachable closed-world `def-` stub body.
def xa_air_w13b_n_nils(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_air_w13b_n_nils(al_wrap((n - 1)), cons(None, acc))

# Tiny unreachable stub for a closed-world `def-` redirected to its worker `wn` (keeps `xfn_<fid>` defined for
# static `fnclos` entries without calling `wn`).
def xa_air_w13b_cw_stub(d):
    rc = nth(2, d)
    body = ([cons(sym("values"), xa_air_w13b_n_nils(rc, None))] if (numberp(rc) and (rc >= 2)) else [None])
    return xa_dws_def_keep(
        d,
        [nth(0, d), nth(1, d), rc, 0, body, None, None, None, nth(8, d), nth(9, d), None, None]
    )

# Emit the unreachable stub + closed-world worker `wn` for every definition in `rdefs` whose name is in `cwm`.
def xa_air_w13b_cw_rename_defs(rdefs, cwm, acc):
    if (rdefs is None):
        return reverse(acc)
    else:
        nd = head(rdefs)
        nm = nth(0, nd)
        wn = (xa_sb_get_val(nm, cwm) if stringp(nm) else None)
        return xa_air_w13b_cw_rename_defs(tail(rdefs), cwm, (
            cons(nd, acc)
            if (wn is None)
            else cons(cons(wn, tail(nd)), cons(xa_air_w13b_cw_stub(nd), acc))
        ))

# Representations and rewritten definitions for the closed-world scan result `sr` (`(ctx . body-kinds)`) with the
# dual-entry candidates of `dset` that have a direct call live (one only ever entered from outside gains nothing and,
# when fresh, constrains no raw return, xa-air-l-rcc-tail-map), each one given a raw position split into its wrapper
# and worker. A possibly shared definition that a candidate reaches through tail calls (`tr`) keeps a boxed return, as
# the boxed candidate's tail call forces without dual entries. `sqs` are the definitions' setq sets
# (xa-cwh-apply-defs). Returns `(fn-sigs defs)`.
def xa_air_l_dual_finish(defs, sqs, sr, dset, fn_sigs, cmod, tfn):
    cands0 = xa_sb_get_val("__w13b_cw__", dset)
    dset0 = (dset if (cands0 is None) else map_del(dset, "__w13b_cw__"))
    ctx = head(sr)
    esc = ctx[3]
    rel = xa_air_l_dual_relevant(defs, map_keys(dset0))
    sh = xa_air_l_dual_shared_set(rel)
    tr = xa_air_l_dual_tail_reach(map_keys(dset0), xa_air_l_dual_tail_callees(rel, fn_sigs, {}), {})
    eu = xa_air_l_dual_filter(map_keys(dset0), esc, None, esc)
    live = xa_air_l_dual_filter(map_keys(dset0), ctx[12], True, {})
    outer = xa_air_l_dual_filter(map_keys(xa_air_l_dual_filter(map_keys(dset0), ctx[12], None, {})), esc, None, {})
    fs0 = xa_air_l_rcc_apply(
        defs,
        xa_air_l_dual_ctx(ctx, xa_air_l_dual_filter(map_keys(eu), live, None, {}), xa_air_l_dual_filter(map_keys(tr), sh, True, xa_air_l_dual_filter(map_keys(live), sh, True, xa_air_l_dual_filter(map_keys(esc), live, True, {}))), xa_air_l_dual_filter(map_keys(outer), sh, None, {})),
        xa_air_l_dual_fp_cap(cmod),
        fn_sigs
    )
    fs = xa_air_l_dual_demote_t2_tails(defs, fs0, xa_air_l_dual_t1_cap(cmod))
    duals = xa_air_l_dual_chosen(map_keys(live), fs, {})
    wctx = xa_air_l_dual_ctx(ctx, xa_air_l_dual_filter(map_keys(eu), duals, None, {}), {}, {})
    rdefs = xa_cwh_apply_defs(
        xa_air_l_cw_rewrite_defs(defs, wctx, tail(sr), cmod, tfn, None),
        sqs,
        ctx[10],
        None
    )
    win64_p = xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))
    w13b_p = xa_air_w13b_mode_on_p(cmod)
    cwm = (
        xa_air_w13b_cw_workers(defs, cands0, esc, duals, fs, win64_p, {})
        if ((not (cands0 is None)) and al_truthy(w13b_p))
        else {}
    )
    fs1 = (fs if al_num_eq(al_len(duals), 0) else xa_air_l_dual_sigs_opts(map_keys(duals), fs, w13b_p))
    defs1 = (rdefs if al_num_eq(al_len(duals), 0) else xa_air_l_dual_split(defs, rdefs, duals, cmod, None))
    fs2 = (fs1 if al_num_eq(al_len(cwm), 0) else xa_air_w13b_cw_sigs(map_keys(cwm), cwm, fs1))
    defs2 = (defs1 if al_num_eq(al_len(cwm), 0) else xa_air_w13b_cw_rename_defs(defs1, cwm, None))
    return [fs2, defs2]

# Map of each string definition name of `defs` to the set of definitions its body tail-calls (xa-air-l-rcc-tails).
def xa_air_l_dual_tail_callees(defs, fn_sigs, acc):
    if (defs is None):
        return acc
    else:
        nm = nth(0, head(defs))
        return xa_air_l_dual_tail_callees(tail(defs), fn_sigs, (
            xa_sb_put(
                nm,
                xa_air_l_rcc_tails(xa_air_l_rcc_push_last(nth(4, head(defs)), None), fn_sigs, {}),
                acc
            )
            if stringp(nm)
            else acc
        ))

# Set `seen` plus the names of worklist `ks` and, transitively, the definitions they tail-call (`tm`,
# xa-air-l-dual-tail-callees).
def xa_air_l_dual_tail_reach(ks, tm, seen):
    if (ks is None):
        return seen
    elif al_truthy(xa_sb_has_p(head(ks), seen)):
        return xa_air_l_dual_tail_reach(tail(ks), tm, seen)
    else:
        cs = xa_sb_get_val(head(ks), tm)
        return xa_air_l_dual_tail_reach((tail(ks) if (cs is None) else xa_append_fast(map_keys(cs), tail(ks))), tm, xa_sb_put(head(ks), True, seen))

# The names among `ks` that the representation table `fs` gives a raw parameter or return, as a set.
def xa_air_l_dual_chosen(ks, fs, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_l_dual_chosen(tail(ks), fs, (acc if (xa_air_l_rcc_of(head(ks), fs) is None) else xa_sb_put(head(ks), True, acc)))

# Signatures with each dual-entry function `nm` of `ks` boxed again, its slots 6..7 (`'dual W`) sending direct calls
# to the worker `W`, which carries `nm`'s representation (marked `'w13b-worker` only when `w13b-p` is true).
def xa_air_l_dual_sigs_opts(ks, fs, w13b_p):
    if (ks is None):
        return fs
    else:
        nm = head(ks)
        sig = xa_sb_get_val(nm, fs)
        w = xa_air_l_dual_wname(nm)
        return xa_air_l_dual_sigs_opts(tail(ks), xa_sb_put(
            nm,
            [nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), None, sym("dual"), w],
            xa_sb_put(w, (xa_air_w13b_mark_worker_sig(sig, sym("dual")) if al_truthy(w13b_p) else sig), fs)
        ), w13b_p)

# Definitions `rdefs` (rewritten from `defs`, in order) with each dual-entry function replaced by its wrapper and then
# its worker, so the worker's code directly follows the wrapper's; the worker passes the shared W13-C guard-elision hook.
def xa_air_l_dual_split(defs, rdefs, duals, cmod, acc):
    if (defs is None):
        return reverse(acc)
    else:
        d = head(defs)
        nd = head(rdefs)
        return xa_air_l_dual_split(tail(defs), tail(rdefs), duals, cmod, (
            cons(
                xa_air_l_worker_drop_guards(cons(xa_air_l_dual_wname(nth(0, d)), tail(nd))),
                cons(xa_air_l_dual_wrapper(d, cmod), acc)
            )
            if (stringp(nth(0, d)) and al_truthy(xa_sb_has_p(nth(0, d), duals)))
            else cons(nd, acc)
        ))

# Boxed wrapper of dual-entry definition `d`: its parameters and scalar guards, its struct guards (field 12) around one
# call of the worker, and no return guard (the worker's result is checked or proven; a raw one is boxed here).
def xa_air_l_dual_wrapper(d, cmod):
    call = [cons(string_to_symbol(xa_air_l_dual_wname(nth(0, d))), xa_air_l_dual_syms(nth(9, d), None))]
    sgi = (nth(12, d) if (xa_list_len(d) > 12) else None)
    body = (
        call
        if (sgi is None)
        else xa_air_l_cw_rewrap_body([call, nth(1, sgi), nth(2, sgi), nth(3, sgi), nth(4, sgi)], None, cmod)
    )
    return xa_dws_def_keep(
        d,
        [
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

# Symbols of parameter names, in order.
def xa_air_l_dual_syms(names, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_air_l_dual_syms(tail(names), cons(string_to_symbol(head(names)), acc))

# Set of the definitions of `defs` whose result may be an existing object (class not empty): the least fixpoint of the
# classes, so a cycle of definitions with fresh leaves stays fresh. When the fuel runs out every definition counts.
def xa_air_l_dual_shared_set(defs):
    dn = xa_air_l_dual_def_set(defs, {})
    lk = xa_air_l_dual_leak_map(defs, dn, {})
    cls = xa_air_l_dual_class_fix(defs, dn, lk, {}, al_wrap((al_wrap((2 * xa_list_len(defs))) + 4)))
    return xa_air_l_dual_filter(map_keys(cls), cls, True, {})

# The definitions of `defs` whose classes those of the definitions named `ks` can depend on: those and, transitively,
# every definition whose name occurs in their bodies.
def xa_air_l_dual_relevant(defs, ks):
    dm = xa_air_l_dual_body_map(defs, {})
    return xa_air_l_dual_keep_defs(defs, xa_air_l_dual_reach(ks, dm, {}), None)

# Map of each string definition name of `defs` to the list of its bodies (a name may be defined twice).
def xa_air_l_dual_body_map(defs, acc):
    if (defs is None):
        return acc
    elif stringp(nth(0, head(defs))):
        return xa_air_l_dual_body_map(tail(defs), xa_sb_put(nth(0, head(defs)), cons(nth(4, head(defs)), xa_sb_get_val(nth(0, head(defs)), acc)), acc))
    else:
        return xa_air_l_dual_body_map(tail(defs), acc)

# Set `seen` plus the names of worklist `ks` and, transitively, every definition name of `dm` in their bodies.
def xa_air_l_dual_reach(ks, dm, seen):
    if (ks is None):
        return seen
    elif (al_truthy(xa_sb_has_p(head(ks), seen)) or (not al_truthy(xa_sb_has_p(head(ks), dm)))):
        return xa_air_l_dual_reach(tail(ks), dm, seen)
    else:
        return xa_air_l_dual_reach(xa_air_l_dual_names_in(xa_sb_get_val(head(ks), dm), dm, seen, tail(ks)), dm, xa_sb_put(head(ks), True, seen))

# Worklist `ks` plus each definition name of `dm` not yet `seen` that occurs anywhere in the forms of worklist `stk`.
def xa_air_l_dual_names_in(stk, dm, seen, ks):
    if (stk is None):
        return ks
    elif pairp(head(stk)):
        return xa_air_l_dual_names_in(xa_air_l_dual_push_all(head(stk), tail(stk)), dm, seen, ks)
    elif (symbolp(head(stk)) and (not (head(stk) is None))):
        n = symbol_to_string(head(stk))
        return xa_air_l_dual_names_in(tail(stk), dm, seen, (
            cons(n, ks)
            if (al_truthy(xa_sb_has_p(n, dm)) and (not al_truthy(xa_sb_has_p(n, seen))))
            else ks
        ))
    else:
        return xa_air_l_dual_names_in(tail(stk), dm, seen, ks)

# The definitions of `defs` named in set `keep`, in order.
def xa_air_l_dual_keep_defs(defs, keep, acc):
    if (defs is None):
        return reverse(acc)
    elif (stringp(nth(0, head(defs))) and al_truthy(xa_sb_has_p(nth(0, head(defs)), keep))):
        return xa_air_l_dual_keep_defs(tail(defs), keep, cons(head(defs), acc))
    else:
        return xa_air_l_dual_keep_defs(tail(defs), keep, acc)

# Set of the string names of `defs`.
def xa_air_l_dual_def_set(defs, acc):
    if (defs is None):
        return acc
    elif stringp(nth(0, head(defs))):
        return xa_air_l_dual_def_set(tail(defs), xa_sb_put(nth(0, head(defs)), True, acc))
    else:
        return xa_air_l_dual_def_set(tail(defs), acc)

# Iterate xa-air-l-dual-class-round over `defs` (names `dn`, leaky parameters `lk`) until no class `cls` (name ->
# non-empty index list or `'all`) grows.
def xa_air_l_dual_class_fix(defs, dn, lk, cls, fuel):
    r = xa_air_l_dual_class_round(defs, dn, lk, cls, None)
    if (tail(r) is None):
        return head(r)
    elif (fuel <= 0):
        return xa_air_l_dual_all_map(map_keys(dn), {})
    else:
        return xa_air_l_dual_class_fix(defs, dn, lk, head(r), al_wrap((fuel - 1)))

# Map of every name of `ks` to `'all`.
def xa_air_l_dual_all_map(ks, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_l_dual_all_map(tail(ks), xa_sb_put(head(ks), sym("all"), acc))

# One round: reclass each definition of `defs` from the classes `cls` (`'all` for one that binds an f64 builtin name,
# which the use counts of xa-air-l-dual-clear-p would misread). Returns `(cls . changed)`.
def xa_air_l_dual_class_round(defs, dn, lk, cls, changed):
    if (defs is None):
        return cons(cls, changed)
    else:
        d = head(defs)
        nm = nth(0, d)
        old = (xa_sb_get_val(nm, cls) if stringp(nm) else None)
        new = (old if ((not stringp(nm)) or al_eq(old, sym("all"))) else (sym("all") if ((not al_equal(nth(3, d), 0)) or al_truthy(xa_air_l_dual_shadow_p(d))) else xa_air_l_dual_unleaked(xa_air_l_dual_class_p(xa_air_l_dual_tail_items(d), dn, cls, old), xa_sb_get_val(nm, lk))))
        grew = al_bool((not al_equal(new, old)))
        return xa_air_l_dual_class_round(tail(defs), dn, lk, (xa_sb_put(nm, new, cls) if al_truthy(grew) else cls), (changed if al_truthy(changed) else grew))

# Class `c`, or `'all` when it may hand back a parameter of `leaky` (indices, xa-air-l-dual-leak-map).
def xa_air_l_dual_unleaked(c, leaky):
    if (pairp(c) and al_truthy(xa_air_l_dual_any_ix_p(c, leaky))):
        return sym("all")
    else:
        return c

# True when an index of list `xs` is in list `ys`.
def xa_air_l_dual_any_ix_p(xs, ys):
    if (xs is None):
        return None
    elif al_truthy(xa_air_l_dual_has_ix_p(head(xs), ys)):
        return True
    else:
        return xa_air_l_dual_any_ix_p(tail(xs), ys)

# Map of each string definition name of `defs` to the indices of the parameters its body may keep or pass on (a use
# that is neither a tail result, an unboxed f64 operand nor an argument of a tail call of a definition of `dn`).
def xa_air_l_dual_leak_map(defs, dn, acc):
    if (defs is None):
        return acc
    else:
        d = head(defs)
        nm = nth(0, d)
        return xa_air_l_dual_leak_map(tail(defs), dn, (
            xa_sb_put(
                nm,
                xa_air_l_dual_leaky(nth(9, d), (nth(4, d) if pairp(nth(4, d)) else None), dn, 0, xa_sb_get_val(nm, acc)),
                acc
            )
            if stringp(nm)
            else acc
        ))

# Indices from `i` of the names of `names` with another use in the forms `body` (xa-air-l-dual-leak-map), onto `acc`.
def xa_air_l_dual_leaky(names, body, dn, i, acc):
    if (not pairp(names)):
        return acc
    else:
        return xa_air_l_dual_leaky(tail(names), body, dn, al_wrap((i + 1)), (
            cons(i, acc)
            if (stringp(head(names)) and
                (not al_num_eq(xa_air_l_dual_occ(body, head(names), 0), al_wrap((xa_air_l_dual_safe(body, head(names), dn, 0) + al_wrap((xa_air_l_dual_tailc(xa_air_l_dual_push_last(body, None), head(names), 0) + xa_air_l_dual_tailargs(xa_air_l_dual_push_last(body, None), head(names), dn, 0))))))))
            else acc
        ))

# Arguments that are the symbol named `n` of the calls of definitions of `dn` in the tail positions of worklist `stk`
# that end the function (not a `cond` test or an `and`/`or` operand before the last), onto `acc`: such a call hands
# the argument back only as its callee's class says.
def xa_air_l_dual_tailargs(stk, n, dn, acc):
    if (stk is None):
        return acc
    else:
        e = head(stk)
        rem = tail(stk)
        h = (
            symbol_to_string(head(e))
            if (pairp(e) and symbolp(head(e)) and (not (head(e) is None)))
            else ""
        )
        args = (tail(e) if pairp(e) else None)
        if (not pairp(e)):
            return xa_air_l_dual_tailargs(rem, n, dn, acc)
        elif al_equal(h, "if"):
            return xa_air_l_dual_tailargs(xa_air_l_dual_push_all((tail(args) if pairp(args) else None), rem), n, dn, acc)
        elif al_equal(h, "cond"):
            return xa_air_l_dual_tailargs(xa_air_l_dual_body_lasts(args, rem), n, dn, acc)
        elif al_equal(h, "case"):
            return xa_air_l_dual_tailargs(xa_air_l_dual_body_lasts((tail(args) if pairp(args) else None), rem), n, dn, acc)
        elif (al_equal(h, "progn") or al_equal(h, "and") or al_equal(h, "or")):
            return xa_air_l_dual_tailargs(xa_air_l_dual_push_last(args, rem), n, dn, acc)
        elif (al_equal(h, "when") or al_equal(h, "unless") or al_equal(h, "let") or al_equal(h, "let*")):
            return xa_air_l_dual_tailargs(xa_air_l_dual_push_last((tail(args) if pairp(args) else None), rem), n, dn, acc)
        elif (al_equal(h, "mv-let") or al_equal(h, "bind")):
            return xa_air_l_dual_tailargs(xa_air_l_dual_push_last((tail(tail(args)) if (pairp(args) and pairp(tail(args))) else None), rem), n, dn, acc)
        elif al_truthy(xa_sb_has_p(h, dn)):
            return xa_air_l_dual_tailargs(rem, n, dn, xa_air_l_dual_occ_args(args, n, acc))
        else:
            return xa_air_l_dual_tailargs(rem, n, dn, acc)

# Worklist `stk` plus the last form of each clause of `cls` that has a body (a test-only `cond` clause has none).
def xa_air_l_dual_body_lasts(cls, stk):
    if (not pairp(cls)):
        return stk
    elif (pairp(head(cls)) and pairp(tail(head(cls)))):
        return xa_air_l_dual_body_lasts(tail(cls), cons(head(reverse(head(cls))), stk))
    else:
        return xa_air_l_dual_body_lasts(tail(cls), stk)

# Worklist `((form . bound))` of definition `d`: its last body form, with each parameter bound to `(index . guard)`.
def xa_air_l_dual_tail_items(d):
    if pairp(nth(4, d)):
        return [
            cons(
                head(reverse(nth(4, d))),
                xa_air_l_dual_param_guards(nth(9, d), nth(6, d), 0, xa_air_l_dual_bind_names(nth(1, d), {}))
            )
        ]
    else:
        return None

# Map `acc` plus each parameter name of `names` (from index `i`) bound to `(i . guard)` (guard `t` when it has none).
def xa_air_l_dual_param_guards(names, gs, i, acc):
    if (not pairp(names)):
        return acc
    else:
        return xa_air_l_dual_param_guards(tail(names), (tail(gs) if pairp(gs) else None), al_wrap((i + 1)), (
            xa_sb_put(head(names), cons(i, (head(gs) if (pairp(gs) and stringp(head(gs))) else True)), acc)
            if stringp(head(names))
            else acc
        ))

# Map `acc` plus the binder names of `xs` (strings, symbols, `(name init)` or `((name type) init)` forms) bound to `t`.
def xa_air_l_dual_bind_names(xs, acc):
    if (not pairp(xs)):
        return acc
    else:
        return xa_air_l_dual_bind_names(tail(xs), xa_air_l_dual_bind_one(head(xs), acc))

# Map `acc` plus the name binder `b` introduces.
def xa_air_l_dual_bind_one(b, acc):
    if stringp(b):
        return xa_sb_put(b, True, acc)
    elif (symbolp(b) and (not (b is None))):
        return xa_sb_put(symbol_to_string(b), True, acc)
    elif pairp(b):
        return xa_air_l_dual_bind_one(head(b), acc)
    else:
        return acc

# Class of the values the worklist `stk` of `(form . bound)` items may return, joined onto `acc` (an index list, or
# `'all`), given the definition names `dn` and the classes `cls`; `bound` maps the names in scope (a parameter to
# `(index . guard)`, a clear `let` local to `('let init . bound)` (xa-air-l-dual-let-binds), any other binder to `t`),
# which also shadow call heads.
def xa_air_l_dual_class_p(stk, dn, cls, acc):
    if ((stk is None) or al_eq(acc, sym("all"))):
        return acc
    else:
        e = head(head(stk))
        bd = tail(head(stk))
        hd = (
            symbol_to_string(head(e))
            if (pairp(e) and symbolp(head(e)) and (not (head(e) is None)))
            else None
        )
        bn = (None if (hd is None) else xa_bi_name(hd))
        if (numberp(e) or f64p(e)):
            return sym("all")
        elif symbolp(e):
            v = (None if (e is None) else xa_sb_get_val(symbol_to_string(e), bd))
            if (pairp(v) and numberp(head(v))):
                return xa_air_l_dual_class_p(tail(stk), dn, cls, xa_air_l_dual_add_ix(head(v), acc))
            elif (pairp(v) and al_eq(head(v), sym("let"))):
                return xa_air_l_dual_class_p(cons(tail(v), tail(stk)), dn, cls, acc)
            else:
                return sym("all")
        elif ((hd is None) or al_truthy(xa_sb_has_p(hd, bd))):
            return sym("all")
        elif al_truthy(xa_sb_has_p(hd, dn)):
            c = xa_sb_get_val(hd, cls)
            if al_eq(c, sym("all")):
                return sym("all")
            else:
                return xa_air_l_dual_class_p(xa_air_l_dual_arg_items(c, tail(e), bd, tail(stk)), dn, cls, acc)
        elif al_truthy(xa_air_l_dual_fresh_op_p(bn)):
            return xa_air_l_dual_class_p(tail(stk), dn, cls, acc)
        elif al_equal(bn, "f64"):
            return xa_air_l_dual_class_p((
                tail(stk)
                if al_truthy(xa_air_l_dual_int_p(xa_air_l_nth_or_nil(e, 1), bd, dn))
                else cons(cons(xa_air_l_nth_or_nil(e, 1), bd), tail(stk))
            ), dn, cls, acc)
        else:
            ks = xa_air_l_dual_tails(e, bn, bd, dn)
            if al_eq(ks, sym("bad")):
                return sym("all")
            else:
                return xa_air_l_dual_class_p(xa_append_fast(ks, tail(stk)), dn, cls, acc)

# Index list `acc` with `i` added.
def xa_air_l_dual_add_ix(i, acc):
    if al_truthy(xa_air_l_dual_has_ix_p(i, acc)):
        return acc
    else:
        return cons(i, acc)

# True when index `i` is in list `xs`.
def xa_air_l_dual_has_ix_p(i, xs):
    if (xs is None):
        return None
    elif al_num_eq(head(xs), i):
        return True
    else:
        return xa_air_l_dual_has_ix_p(i, tail(xs))

# Worklist `stk` plus an item for each argument of `args` at an index of `ix` (a callee may hand those back).
def xa_air_l_dual_arg_items(ix, args, bd, stk):
    if (ix is None):
        return stk
    else:
        return xa_air_l_dual_arg_items(tail(ix), args, bd, cons(cons(xa_air_l_nth_or_nil(args, head(ix)), bd), stk))

# True for a builtin whose every result is a newly boxed float, or that never returns (`error`).
def xa_air_l_dual_fresh_op_p(bn):
    return (
        stringp(bn) and
        (
            al_equal(bn, "f64+") or
            (
                al_equal(bn, "f64-") or
                (
                    al_equal(bn, "f64*") or
                    (
                        al_equal(bn, "f64/") or
                        (
                            al_equal(bn, "f64sqrt") or
                            (
                                al_equal(bn, "f64-floor") or
                                (
                                    al_equal(bn, "f64-ceil") or
                                    (
                                        al_equal(bn, "f64-trunc") or
                                        (
                                            al_equal(bn, "f64-vec-ref") or
                                            (
                                                al_equal(bn, "f32-vec-ref") or
                                                (
                                                    al_equal(bn, "f64-vec-dot") or
                                                    (
                                                        al_equal(bn, "f32-vec-dot") or
                                                        (
                                                            al_equal(bn, "f32-vec-dot-at") or
                                                            (
                                                                al_equal(bn, "f64-vec-sum") or
                                                                (
                                                                    al_equal(bn, "f32-vec-sum") or
                                                                    (
                                                                        al_equal(bn, "ext-bytes-f32-dot-at") or
                                                                        (
                                                                            al_equal(bn, "ext-bytes-f32-l2-at") or
                                                                            (
                                                                                al_equal(bn, "__xa_raw_f64_ref") or
                                                                                (
                                                                                    al_equal(bn, "bits->f64") or
                                                                                    (
                                                                                        al_equal(bn, "bytes-f64-at") or
                                                                                        (
                                                                                            al_equal(bn, "ffi-read-f64") or
                                                                                            (al_equal(bn, "ffi-read-f32") or (al_equal(bn, "ffi-f64-dot-ptr") or al_equal(bn, "error")))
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

# True when `x` is never a float (so `(f64 x)` boxes a new one rather than returning `x`): an integer literal, a
# parameter guarded as an integer, or a fixnum builtin call (no local or user definition `dn` of that name).
def xa_air_l_dual_int_p(x, bd, dn):
    if numberp(x):
        return True
    elif symbolp(x):
        v = (None if (x is None) else xa_sb_get_val(symbol_to_string(x), bd))
        return (
            pairp(v) and
            (
                numberp(head(v)) and
                (al_equal(tail(v), "i64") or (al_equal(tail(v), "fix") or al_equal(tail(v), "int")))
            )
        )
    elif (pairp(x) and
        symbolp(head(x)) and
        (not (head(x) is None)) and
        (not al_truthy(xa_sb_has_p(symbol_to_string(head(x)), bd))) and
        (al_truthy(xa_bi_alias_p(symbol_to_string(head(x)))) or
            (not al_truthy(xa_sb_has_p(symbol_to_string(head(x)), dn))))):
        h = xa_bi_name(symbol_to_string(head(x)))
        return (
            al_equal(h, "fx+") or
            (
                al_equal(h, "fx-") or
                (al_equal(h, "fx*") or (al_equal(h, "fx/") or (al_equal(h, "fxmod") or al_equal(h, "len"))))
            )
        )
    else:
        return None

# Worklist items for the values form `e` (builtin head name `bn`, bound names `bd`, definition names `dn`) may return,
# or `'bad` for a form this walk does not follow.
def xa_air_l_dual_tails(e, bn, bd, dn):
    if al_equal(bn, "if"):
        if al_num_eq(xa_list_len(e), 4):
            return [cons(nth(2, e), bd), cons(nth(3, e), bd)]
        else:
            return sym("bad")
    elif al_equal(bn, "cond"):
        return xa_air_l_dual_clause_tails(tail(e), bd, True, None)
    elif al_equal(bn, "case"):
        return xa_air_l_dual_clause_tails((tail(tail(e)) if pairp(tail(e)) else None), bd, None, None)
    elif al_equal(bn, "progn"):
        return xa_air_l_dual_last(tail(e), bd)
    elif (al_equal(bn, "when") or al_equal(bn, "unless")):
        return xa_air_l_dual_last((tail(tail(e)) if pairp(tail(e)) else None), bd)
    elif (al_equal(bn, "let") or al_equal(bn, "let*")):
        body = (tail(tail(e)) if pairp(tail(e)) else None)
        return xa_air_l_dual_last(body, xa_air_l_dual_let_binds(nth(1, e), body, al_equal(bn, "let*"), bd, bd, dn))
    elif (al_equal(bn, "mv-let") or al_equal(bn, "bind")):
        return xa_air_l_dual_last((tail(tail(tail(e))) if (xa_list_len(e) >= 3) else None), xa_air_l_dual_bind_names(nth(1, e), bd))
    elif (al_equal(bn, "and") or al_equal(bn, "or")):
        return xa_air_l_dual_items(tail(e), bd, None)
    elif al_equal(bn, "->>"):
        if (not pairp(tail(e))):
            return sym("bad")
        elif (tail(tail(e)) is None):
            return [cons(nth(1, e), bd)]
        else:
            s = head(reverse(e))
            return [cons(([s] if symbolp(s) else s), bd)]
    else:
        return sym("bad")

# Items for the last forms of `cond` (`test-p`: a clause without a body yields its test) or `case` clauses `cls`.
def xa_air_l_dual_clause_tails(cls, bd, test_p, acc):
    if (cls is None):
        return acc
    elif ((not pairp(head(cls))) or ((not al_truthy(test_p)) and (not pairp(tail(head(cls)))))):
        return sym("bad")
    else:
        return xa_air_l_dual_clause_tails(tail(cls), bd, test_p, cons(cons(head(reverse(head(cls))), bd), acc))

# One item for the last form of body `forms`, or `'bad` when it is empty.
def xa_air_l_dual_last(forms, bd):
    if pairp(forms):
        return [cons(head(reverse(forms)), bd)]
    else:
        return sym("bad")

# Items for every form of `xs` (each operand of `and`/`or` may be its value).
def xa_air_l_dual_items(xs, bd, acc):
    if pairp(xs):
        return xa_air_l_dual_items(tail(xs), bd, cons(cons(head(xs), bd), acc))
    else:
        return acc

# Bound map for the body `body` of a `let` (or, with `star`, a `let*`) with binders `bs`, extending `bd` (`bd0` is the
# map outside the form): a binder clear in its scope (xa-air-l-dual-clear-p) maps to `('let init . bound)`, so a
# result through it is its initial form's, any other to `t`.
def xa_air_l_dual_let_binds(bs, body, star, bd0, bd, dn):
    if (not pairp(bs)):
        return bd
    else:
        b = head(bs)
        n = xa_air_l_dual_binder_name(b)
        v = (
            cons(sym("let"), cons(nth(1, b), (bd if al_truthy(star) else bd0)))
            if (stringp(n) and
                pairp(b) and
                pairp(tail(b)) and
                (tail(tail(b)) is None) and
                al_truthy(xa_air_l_dual_clear_p(n, xa_append_fast(tail(bs), body), body, dn)))
            else True
        )
        return xa_air_l_dual_let_binds(tail(bs), body, star, bd0, (xa_sb_put(n, v, bd) if stringp(n) else bd), dn)

# Name a binder (`name`, `(name init)` or `((name type) init)`) introduces, or nil.
def xa_air_l_dual_binder_name(b):
    if stringp(b):
        return b
    elif (symbolp(b) and (not (b is None))):
        return symbol_to_string(b)
    elif pairp(b):
        return xa_air_l_dual_binder_name(head(b))
    else:
        return None

# True when every occurrence of the variable named `n` in the forms `scope` (the later binders and the body) is a
# tail result of `body` or a direct operand of an unboxed f64 builtin, so its object can leave only as the result. Any
# other use, a rebinding included, counts against it.
def xa_air_l_dual_clear_p(n, scope, body, dn):
    return al_bool(al_num_eq(xa_air_l_dual_occ(scope, n, 0), al_wrap((xa_air_l_dual_safe(scope, n, dn, 0) + xa_air_l_dual_tailc(xa_air_l_dual_push_last(body, None), n, 0)))))

# Occurrences of the symbol named `n` anywhere in the forms of worklist `stk`, onto `acc`.
def xa_air_l_dual_occ(stk, n, acc):
    if (stk is None):
        return acc
    elif pairp(head(stk)):
        return xa_air_l_dual_occ(xa_air_l_dual_push_all(head(stk), tail(stk)), n, acc)
    elif al_truthy(xa_air_l_dual_sym_is_p(head(stk), n)):
        return xa_air_l_dual_occ(tail(stk), n, al_wrap((acc + 1)))
    else:
        return xa_air_l_dual_occ(tail(stk), n, acc)

# Occurrences of the symbol named `n` in the forms of worklist `stk` as a direct operand of an f64 builtin that the
# unboxed convention consumes unboxed (xa-air-l-rcc-f64-op-class) and that neither keeps nor returns it.
def xa_air_l_dual_safe(stk, n, dn, acc):
    if (stk is None):
        return acc
    elif (not pairp(head(stk))):
        return xa_air_l_dual_safe(tail(stk), n, dn, acc)
    else:
        e = head(stk)
        hd = (symbol_to_string(head(e)) if (symbolp(head(e)) and (not (head(e) is None))) else None)
        k = (
            xa_air_l_dual_occ_args(tail(e), n, 0)
            if (stringp(hd) and
                (not al_truthy(xa_sb_has_p(hd, dn))) and
                (xa_air_l_rcc_f64_op_class(xa_bi_name(hd), None) > 0))
            else 0
        )
        return xa_air_l_dual_safe(xa_air_l_dual_push_all(e, tail(stk)), n, dn, al_wrap((acc + k)))

# Elements of `xs` that are the symbol named `n`, onto `acc`.
def xa_air_l_dual_occ_args(xs, n, acc):
    if (not pairp(xs)):
        return acc
    else:
        return xa_air_l_dual_occ_args(tail(xs), n, (al_wrap((acc + 1)) if al_truthy(xa_air_l_dual_sym_is_p(head(xs), n)) else acc))

# True when `x` is the symbol named `n`.
def xa_air_l_dual_sym_is_p(x, n):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(symbol_to_string(x), n)))

# Tail results of the forms of worklist `stk` that are the symbol named `n`, onto `acc` (the tail positions of
# xa-air-l-dual-tails).
def xa_air_l_dual_tailc(stk, n, acc):
    if (stk is None):
        return acc
    else:
        e = head(stk)
        rem = tail(stk)
        h = (
            symbol_to_string(head(e))
            if (pairp(e) and symbolp(head(e)) and (not (head(e) is None)))
            else ""
        )
        args = (tail(e) if pairp(e) else None)
        if (not pairp(e)):
            return xa_air_l_dual_tailc(rem, n, (al_wrap((acc + 1)) if al_truthy(xa_air_l_dual_sym_is_p(e, n)) else acc))
        elif al_equal(h, "if"):
            return xa_air_l_dual_tailc(xa_air_l_dual_push_all((tail(args) if pairp(args) else None), rem), n, acc)
        elif al_equal(h, "cond"):
            return xa_air_l_dual_tailc(xa_air_l_dual_clause_lasts(args, rem), n, acc)
        elif al_equal(h, "case"):
            return xa_air_l_dual_tailc(xa_air_l_dual_clause_lasts((tail(args) if pairp(args) else None), rem), n, acc)
        elif al_equal(h, "progn"):
            return xa_air_l_dual_tailc(xa_air_l_dual_push_last(args, rem), n, acc)
        elif (al_equal(h, "when") or al_equal(h, "unless") or al_equal(h, "let") or al_equal(h, "let*")):
            return xa_air_l_dual_tailc(xa_air_l_dual_push_last((tail(args) if pairp(args) else None), rem), n, acc)
        elif (al_equal(h, "mv-let") or al_equal(h, "bind")):
            return xa_air_l_dual_tailc(xa_air_l_dual_push_last((tail(tail(args)) if (pairp(args) and pairp(tail(args))) else None), rem), n, acc)
        elif (al_equal(h, "and") or al_equal(h, "or")):
            return xa_air_l_dual_tailc(xa_air_l_dual_push_all(args, rem), n, acc)
        elif (al_equal(h, "->>") and pairp(args) and (tail(args) is None)):
            return xa_air_l_dual_tailc(cons(head(args), rem), n, acc)
        else:
            return xa_air_l_dual_tailc(rem, n, acc)

# Worklist `stk` plus the last form of each clause of `cls` (its test when it has no body).
def xa_air_l_dual_clause_lasts(cls, stk):
    if (not pairp(cls)):
        return stk
    elif pairp(head(cls)):
        return xa_air_l_dual_clause_lasts(tail(cls), cons(head(reverse(head(cls))), stk))
    else:
        return xa_air_l_dual_clause_lasts(tail(cls), stk)

# Worklist `stk` plus the last form of `forms`.
def xa_air_l_dual_push_last(forms, stk):
    if pairp(forms):
        return cons(head(reverse(forms)), stk)
    else:
        return stk

# Raw `f64` parameter budget for dual-entry analysis: 6 on Win64, 32 (Tier 1 + Tier 2) when W13-B is active, else 8.
def xa_air_l_dual_fp_cap(cmod):
    if al_truthy(xa_tgt_win64_abi_p(xa_cmod_target_desc(cmod))):
        return 6
    elif al_truthy(xa_air_w13b_mode_on_p(cmod)):
        return 32
    else:
        return 8

# Tier-1 FP register ceiling (non-self tailcalls demote Tier-2 callees to this limit): 6 Win64, 16 AArch64, 15 SysV.
def xa_air_l_dual_t1_cap(cmod):
    td = xa_cmod_target_desc(cmod)
    if al_truthy(xa_tgt_win64_abi_p(td)):
        return 6
    elif ((not (td is None)) and al_truthy(xa_tgt_a64_p(td))):
        return 16
    else:
        return 15

# Collect `!map` of definitions whose `rcc` carries more than `t1-cap` raw `f64` parameters.
# local
# !unique: acc: !map, -> !map
def xa_air_l_dual_t2_cands(defs, fs, t1_cap: int, acc: dict[Any, Any]) -> dict[Any, Any]:
    if (defs is None):
        return acc
    else:
        nm = nth(0, head(defs))
        rcc = (xa_air_l_rcc_of(nm, fs) if stringp(nm) else None)
        return xa_air_l_dual_t2_cands(tail(defs), fs, t1_cap, (
            map_put(acc, nm, True)
            if (pairp(rcc) and pairp(head(rcc)) and (xa_air_l_dual_count_f64(head(rcc), 0) > t1_cap))
            else acc
        ))

# Build per-function `!map` from `defs` and `sqs` (`fname -> (or sq t)`) so `xa-air-l-lower-def` skips re-scanning `body`.
# !unique: acc: !map, -> !map
def xa_air_l_cw_setq_map(defs, sqs, acc: dict[Any, Any]) -> dict[Any, Any]:
    if ((defs is None) or (sqs is None)):
        return acc
    else:
        nm = nth(0, head(defs))
        sq = head(sqs)
        return xa_air_l_cw_setq_map(tail(defs), tail(sqs), (map_put(acc, nm, (True if (sq is None) else sq)) if stringp(nm) else acc))

# Push pair elements of a (possibly improper) list onto a worklist, skipping atoms with zero allocation.
def xa_air_l_rcc_push_items(e, stk):
    if pairp(e):
        return xa_air_l_rcc_push_items(tail(e), (cons(head(e), stk) if pairp(head(e)) else stk))
    else:
        return stk

# Possibly-tail positions of an expression list body: push its last proper element without reversing.
def xa_air_l_rcc_push_last(body, stk):
    if (not pairp(body)):
        return stk
    elif pairp(tail(body)):
        return xa_air_l_rcc_push_last(tail(body), stk)
    else:
        return cons(head(body), stk)

# Demote Tier-2 (`> t1-cap`) raw `f64` parameters on any callee reached by a non-self tail call in `defs`.
def xa_air_l_dual_demote_t2_tails(defs, fs, t1_cap):
    cands = xa_air_l_dual_t2_cands(defs, fs, t1_cap, {})
    if al_num_eq(al_len(cands), 0):
        return fs
    else:
        tmap = xa_air_l_rcc_tail_map(defs, cands, None, {})
        ks = map_keys(tmap)
        return xa_air_l_dual_demote_t2_loop(ks, tmap, t1_cap, fs)

# Helper loop for xa-air-l-dual-demote-t2-tails: cap raw `f64` params of non-self tail-called callees at `t1-cap`.
def xa_air_l_dual_demote_t2_loop(ks, tmap, t1_cap, fs):
    if (ks is None):
        return fs
    else:
        nm = head(ks)
        callers = xa_sb_get_val(nm, tmap)
        non_self = (xa_air_l_dual_has_other_key_p(map_keys(callers), nm) if (not (callers is None)) else None)
        rcc = (xa_air_l_rcc_of(nm, fs) if al_truthy(non_self) else None)
        if (pairp(rcc) and pairp(head(rcc)) and (xa_air_l_dual_count_f64(head(rcc), 0) > t1_cap)):
            sig = xa_sb_get_val(nm, fs)
            nptys = xa_air_l_rcc_cap_ptys(head(rcc), t1_cap, None)
            nrcc = cons(nptys, tail(rcc))
            nsig = [nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), nrcc]
            return xa_air_l_dual_demote_t2_loop(tail(ks), tmap, t1_cap, xa_sb_put(nm, nsig, fs))
        else:
            return xa_air_l_dual_demote_t2_loop(tail(ks), tmap, t1_cap, fs)

# True when list `ks` contains a name other than `self`.
def xa_air_l_dual_has_other_key_p(ks, self):
    if (ks is None):
        return None
    elif (not al_equal(head(ks), self)):
        return True
    else:
        return xa_air_l_dual_has_other_key_p(tail(ks), self)

# Count `"f64"` entries in representation list `ptys`.
def xa_air_l_dual_count_f64(ptys, acc):
    if (ptys is None):
        return acc
    elif al_equal(head(ptys), "f64"):
        return xa_air_l_dual_count_f64(tail(ptys), al_wrap((acc + 1)))
    else:
        return xa_air_l_dual_count_f64(tail(ptys), acc)

# Audited cold-block noreturn error routines eligible for B3 box-at-sink (never store or return their argument).
def xa_air_dual_b3_sinks():
    return [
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

# True when `name` is in the audited B3 cold-sink table.
def xa_air_dual_b3_sink_p(name):
    return xa_air_dual_str_mem_p(name, xa_air_dual_b3_sinks())

# True when string `s` appears in string list `xs`.
def xa_air_dual_str_mem_p(s, xs):
    if (xs is None):
        return None
    elif al_equal(s, head(xs)):
        return True
    else:
        return xa_air_dual_str_mem_p(s, tail(xs))

# True when single convention atom `x` (symbol or string) equals `tag`.
def xa_air_int_conv_atom_p(x, tag):
    if symbolp(x):
        return al_equal(symbol_to_string(x), tag)
    elif stringp(x):
        return al_equal(x, tag)
    else:
        return None

# True when convention descriptor `conv` (symbol, string, or list of them) includes `tag`.
def xa_air_int_conv_has_p(conv, tag):
    if (conv is None):
        return None
    elif pairp(conv):
        if al_truthy(xa_air_int_conv_atom_p(head(conv), tag)):
            return True
        else:
            return xa_air_int_conv_has_p(tail(conv), tag)
    else:
        return xa_air_int_conv_atom_p(conv, tag)

# True when RA target `target` is AArch64.
def xa_air_int_a64_p(target):
    return (vecp(target) and al_equal(xa_air_ra_tgt_name(target), "aarch64"))

# True when RA target `target` is Windows x64 (`xmm0..xmm5` only).
def xa_air_int_win64_p(target):
    return (
        vecp(target) and
        (
            al_equal(xa_air_ra_tgt_name(target), "x86-64") and
            al_bool((xa_list_len(xa_air_ra_tgt_fp(target)) <= 6))
        )
    )

# True when any representation in `reps` is SIMD (disqualifies scalar `raw-f64-v2` layout).
def xa_air_int_has_simd_p(reps):
    if (reps is None):
        return None
    elif al_eq(xa_air_ra_rep_kind(xa_air_ra_norm_rep(head(reps))), sym("simd")):
        return True
    else:
        return xa_air_int_has_simd_p(tail(reps))

# GPR argument registers the direct conventions fill before TC `extra-args` (8 on AArch64, 6 on x86-64).
def xa_air_int_gpr_arg_count(target):
    if al_truthy(xa_air_int_a64_p(target)):
        return 8
    else:
        return 6

# FP argument registers the legacy conventions fill before TC `extra-args`: the first 8 FP registers of `target`, or
# all of them when it has fewer (6 on Win64).
def xa_air_int_fp_arg_count(target):
    n = xa_list_len(xa_air_ra_tgt_fp(target))
    if (n < 8):
        return n
    else:
        return 8

# FP argument register count under `raw-f64-v2`: 16 on AArch64 (`d0..d7, d16..d23`), 15 on x86-64 SysV
# (`xmm0..xmm14`), 6 on Win64.
def xa_air_int_fp_v2_count(target):
    if al_truthy(xa_air_int_win64_p(target)):
        return 6
    elif al_truthy(xa_air_int_a64_p(target)):
        return 16
    else:
        n = xa_list_len(xa_air_ra_tgt_fp(target))
        if (n < 15):
            return n
        else:
            return 15

# Argument entries `(gpr I)`, `(fp REG)` or `(extra E RK)` of the ordered reps `reps` under legacy conventions.
def xa_air_int_arg_entries(reps, target, gidx, fidx, eidx, acc):
    if (reps is None):
        return acc
    else:
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(head(reps)))
        fp_p = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        if (al_truthy(fp_p) and (fidx < xa_air_int_fp_arg_count(target))):
            return xa_air_int_arg_entries(tail(reps), target, gidx, al_wrap((fidx + 1)), eidx, cons([sym("fp"), nth(fidx, xa_air_ra_tgt_fp(target))], acc))
        elif al_truthy(fp_p):
            return xa_air_int_arg_entries(tail(reps), target, gidx, al_wrap((fidx + 1)), al_wrap((eidx + (2 if al_eq(rk, sym("simd")) else 1))), cons([sym("extra"), eidx, rk], acc))
        elif (gidx < xa_air_int_gpr_arg_count(target)):
            return xa_air_int_arg_entries(tail(reps), target, al_wrap((gidx + 1)), fidx, eidx, cons([sym("gpr"), gidx], acc))
        else:
            return xa_air_int_arg_entries(tail(reps), target, al_wrap((gidx + 1)), fidx, al_wrap((eidx + 1)), cons([sym("extra"), eidx, sym("gpr")], acc))

# Argument entries under `raw-f64-v2`: Tier-1 FP regs up to `fcap`, Tier-2 `(tier2 J)` for `fcap..31`, `(boxed)` >= 32.
def xa_air_int_arg_entries_v2(reps, target, fcap, gcap, gidx, fidx, t2idx, eidx, acc):
    if (reps is None):
        return cons(acc, t2idx)
    else:
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(head(reps)))
        fp_p = al_eq(rk, sym("fp"))
        if (al_truthy(fp_p) and (fidx < fcap)):
            return xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1)), t2idx, eidx, cons([sym("fp"), nth(fidx, xa_air_ra_tgt_fp(target))], acc))
        elif (al_truthy(fp_p) and (fidx < 32)):
            return xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1)), al_wrap((t2idx + 1)), eidx, cons([sym("tier2"), t2idx], acc))
        elif al_truthy(fp_p):
            return xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, gidx, al_wrap((fidx + 1)), t2idx, eidx, cons([sym("boxed")], acc))
        elif (gidx < gcap):
            return xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, al_wrap((gidx + 1)), fidx, t2idx, eidx, cons([sym("gpr"), gidx], acc))
        else:
            return xa_air_int_arg_entries_v2(tail(reps), target, fcap, gcap, al_wrap((gidx + 1)), fidx, t2idx, al_wrap((eidx + 1)), cons([sym("extra"), eidx, sym("gpr")], acc))

# Result entries `(gpr R)`, `(fp REG)`, `(mv-root K)` or overflow markers of ordered result reps `reps`.
def xa_air_int_ret_entries_ex(reps, target, raw_mv_p, fret_cap, gidx, fidx, acc):
    if (reps is None):
        return acc
    else:
        rk = xa_air_ra_rep_kind(xa_air_ra_norm_rep(head(reps)))
        fp_p = (al_eq(rk, sym("fp")) or al_eq(rk, sym("simd")))
        trets = xa_air_ra_tgt_rets(target)
        if al_truthy(fp_p):
            return xa_air_int_ret_entries_ex(tail(reps), target, raw_mv_p, fret_cap, gidx, al_wrap((fidx + 1)), cons(
                (
                    [sym("fp"), nth(fidx, xa_air_ra_tgt_fp(target))]
                    if (fidx < fret_cap)
                    else [sym("fp-overflow"), fidx]
                ),
                acc
            ))
        elif (gidx < xa_list_len(trets)):
            return xa_air_int_ret_entries_ex(tail(reps), target, raw_mv_p, fret_cap, al_wrap((gidx + 1)), fidx, cons([sym("gpr"), nth(gidx, trets)], acc))
        elif al_truthy(raw_mv_p):
            return xa_air_int_ret_entries_ex(tail(reps), target, raw_mv_p, fret_cap, al_wrap((gidx + 1)), fidx, cons([sym("gpr-overflow"), gidx], acc))
        else:
            return xa_air_int_ret_entries_ex(tail(reps), target, raw_mv_p, fret_cap, al_wrap((gidx + 1)), fidx, cons([sym("mv-root"), al_wrap((gidx - xa_list_len(trets)))], acc))

# Legacy wrapper for xa-air-int-ret-entries-ex.
def xa_air_int_ret_entries(reps, target, gidx, fidx, acc):
    return xa_air_int_ret_entries_ex(reps, target, None, xa_air_int_fp_arg_count(target), gidx, fidx, acc)

# Layout `(args-vec rets-vec (n-fp-reg m-tier2 n-fp-ret))` of a signature under convention `conv` (`legacy`,
# `raw-f64-v2`, `raw-mv`, or a list of conventions). SIMD params or Win64 keep legacy argument layout.
def xa_air_int_arg_layout(target, conv, preps, rreps):
    v2_req = xa_air_int_conv_has_p(conv, "raw-f64-v2")
    v2_p = (
        (
            al_bool((not al_truthy(xa_air_int_win64_p(target)))) and
            al_bool((not al_truthy(xa_air_int_has_simd_p(preps))))
        )
        if al_truthy(v2_req)
        else None
    )
    rmv_p = xa_air_int_conv_has_p(conv, "raw-mv")
    fcap = (xa_air_int_fp_v2_count(target) if al_truthy(v2_p) else xa_air_int_fp_arg_count(target))
    fret_cap = xa_air_int_fp_arg_count(target)
    ares = (
        xa_air_int_arg_entries_v2(preps, target, fcap, xa_air_int_gpr_arg_count(target), 0, 0, 0, 0, None)
        if al_truthy(v2_p)
        else cons(xa_air_int_arg_entries(preps, target, 0, 0, 0, None), 0)
    )
    arents = xa_air_list_to_vec(reverse(head(ares)))
    m_t2 = tail(ares)
    rrents = xa_air_list_to_vec(reverse(xa_air_int_ret_entries_ex(rreps, target, rmv_p, fret_cap, 0, 0, None)))
    return [arents, rrents, [fcap, m_t2, fret_cap]]

# Argument entry of position `pos` in layout `lay`.
def xa_air_int_arg_slot(lay, pos):
    return al_vec_ref(nth(0, lay), pos)

# Result entry of position `pos` in layout `lay`.
def xa_air_int_ret_slot(lay, pos):
    return al_vec_ref(nth(1, lay), pos)

# Number of Tier-2 outgoing/incoming stack slots in layout `lay` (0 when nil or legacy).
def xa_air_int_tier2_count(lay):
    if (lay is None):
        return 0
    else:
        return nth(1, nth(2, lay))

# 16-byte aligned stack area in bytes for `m` Tier-2 8-byte slots (0 when `m <= 0`).
def xa_air_int_tier2_bytes(m):
    if (m <= 0):
        return 0
    else:
        return al_wrap((al_wrap((al_wrap((al_wrap((m * 8)) + 15)) // 16)) * 16))

# True when the `fidx`-th FP/SIMD-class argument travels in an FP register under layout `lay` (nil: today's rule).
def xa_air_int_fp_arg_reg_p(lay, fidx) -> bool:
    return al_bool((fidx < (8 if (lay is None) else nth(0, nth(2, lay)))))

# True when the `fidx`-th FP/SIMD-class result returns in an FP register under layout `lay` (nil: today's rule).
def xa_air_int_fp_ret_reg_p(lay, fidx) -> bool:
    return al_bool((fidx < (8 if (lay is None) else nth(2, nth(2, lay)))))

# Extract the `(convs (params ...) (rets ...))` payload of an instruction or terminator's `(attr abi ...)` clause.
def xa_air_int_abi_attr(ins):
    tag = (ins[0] if vecp(ins) else (head(ins) if pairp(ins) else None))
    if (tag is None):
        return None
    else:
        attrs = (xa_air_inst_attrs(ins) if al_eq(tag, sym("air-inst")) else (xa_air_term_attrs(ins) if al_eq(tag, sym("air-term")) else None))
        av = (None if (attrs is None) else xa_air_v_get_attr(attrs, "abi"))
        if (pairp(av) and pairp(tail(av))):
            return tail(av)
        else:
            return None

# True when call instruction `ins` carries a `raw-mv` ABI clause.
def xa_air_int_call_raw_mv_p(ins):
    abi = xa_air_int_abi_attr(ins)
    return (xa_air_int_conv_has_p(nth(0, abi), "raw-mv") if pairp(abi) else None)

# True when AIR function `air-fn` carries the `raw-mv` attribute.
def xa_air_int_fn_raw_mv_p(air_fn):
    return (
        (
            xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "raw-mv")
            if al_eq(head(air_fn), sym("air-fn"))
            else None
        )
        if pairp(air_fn)
        else None
    )

# True when AIR function `air-fn` carries the `raw-f64-v2` attribute.
def xa_air_int_fn_v2_p(air_fn):
    return (
        (
            xa_air_v_has_attr_p(xa_air_fn_attrs(air_fn), "raw-f64-v2")
            if al_eq(head(air_fn), sym("air-fn"))
            else None
        )
        if pairp(air_fn)
        else None
    )

# Layout a call-side consumer derives from the call instruction `ins` alone (its `(attr abi ...)` clause), or nil
# for today's legacy convention.
def xa_air_int_call_layout(ins, target):
    abi = xa_air_int_abi_attr(ins)
    if ((abi is None) or (not vecp(target))):
        return None
    else:
        convs = nth(0, abi)
        preps = (
            tail(nth(1, abi))
            if (pairp(nth(1, abi)) and al_eq(head(nth(1, abi)), sym("params")))
            else None
        )
        rreps = (tail(nth(2, abi)) if (pairp(nth(2, abi)) and al_eq(head(nth(2, abi)), sym("rets"))) else None)
        return xa_air_int_arg_layout(target, convs, preps, rreps)

# Declared types of the AIR parameters `params` (untyped ones as "val"), onto `acc` (reversed).
def xa_air_int_param_types(params, acc):
    if (params is None):
        return acc
    else:
        pty = xa_air_v_param_type(head(params))
        return xa_air_int_param_types(tail(params), cons(("val" if (pty is None) else pty), acc))

# Representations of the entry-block parameter vreg ids `params` in `vregs` (unknown ones as "val"), onto `acc`.
def xa_air_int_mfn_param_reps(vregs, params, acc):
    if (params is None):
        return acc
    else:
        rep = xa_air_ra_vid_rep(vregs, head(params))
        return xa_air_int_mfn_param_reps(vregs, tail(params), cons(("val" if (rep is None) else rep), acc))

# Convention list derived from an AIR function's attributes (`raw-f64-v2` and/or `raw-mv`, or `'legacy`).
def xa_air_int_fn_conv(attrs):
    c0 = ([sym("raw-mv")] if al_truthy(xa_air_v_has_attr_p(attrs, "raw-mv")) else None)
    c1 = (cons(sym("raw-f64-v2"), c0) if al_truthy(xa_air_v_has_attr_p(attrs, "raw-f64-v2")) else c0)
    if (c1 is None):
        return sym("legacy")
    else:
        return c1

# Layout of the own signature of `fn` (an AIR function: parameters and results; an RA `ra-mfn`: its entry-block
# parameters and function attributes from slot 6) under `target`, read by entry, return and RA-preference consumers;
# nil without a function or target.
def xa_air_int_fn_layout(fn, target):
    if (not vecp(target)):
        return None
    elif (pairp(fn) and al_eq(head(fn), sym("air-fn"))):
        return xa_air_int_arg_layout(target, xa_air_int_fn_conv(xa_air_fn_attrs(fn)), reverse(xa_air_int_param_types(xa_air_fn_params(fn), None)), xa_air_fn_rets(fn))
    elif (vecp(fn) and (al_len(fn) > 3) and al_eq(fn[0], sym("ra-mfn"))):
        blks = fn[3]
        preps = (reverse(xa_air_int_mfn_param_reps(fn[2], blks[0][3], None)) if (al_len(blks) > 0) else None)
        attrs = (fn[6] if (al_len(fn) > 6) else None)
        conv = xa_air_int_fn_conv(attrs)
        return xa_air_int_arg_layout(target, conv, preps, None)
    else:
        return None

# Layout a block terminator `tm` (op `tm-op`) passes its operands under: the function's own layout `fn-lay` for `ret`,
# the call layout for `tailcall` / `tailcall.u`, else nil (today's convention).
def xa_air_int_term_layout(tm, tm_op, fn_lay, target):
    if al_equal(tm_op, "ret"):
        return fn_lay
    elif (al_equal(tm_op, "tailcall") or al_equal(tm_op, "tailcall.u")):
        return xa_air_int_call_layout(tm, target)
    else:
        return None

# Format ordered `(POS REP CLASS LOC)` rows for parameter or result vector `svec` and rep list `reps`.
def xa_air_dual_desc_rows(reps, svec, pos, acc):
    if ((reps is None) or (pos >= al_len(svec))):
        return reverse(acc)
    else:
        slot = al_vec_ref(svec, pos)
        cls = head(slot)
        loc = ([nth(1, slot), nth(2, slot)] if al_eq(cls, sym("extra")) else (nth(1, slot) if pairp(tail(slot)) else None))
        return xa_air_dual_desc_rows(tail(reps), svec, al_wrap((pos + 1)), cons([pos, str(head(reps)), cls, loc], acc))

# Stage-0 32-bit FNV-1a hash of string `s` starting from seed `h` (used for deterministic 16-hex worker-sym aliases).
def xa_air_dual_fnv32(s, i, n, h):
    if (i >= n):
        return h
    else:
        return xa_air_dual_fnv32(s, al_wrap((i + 1)), n, (((h ^ al_at(s, i)) * 16777619) & 4294967295))

# Format unsigned 32-bit integer `v` as 8 lowercase hex characters.
def xa_air_dual_hex8(v, i, acc):
    if (i >= 8):
        return acc
    else:
        d = ((v >> (al_wrap((al_wrap((7 - i)) * 4)) & 63)) & 15)
        ch = al_sub("0123456789abcdef", d, al_wrap((d + 1)))
        return xa_air_dual_hex8(v, al_wrap((i + 1)), (acc + ch))

# Extract `(dropped-guards ...)` list recorded by `xa-air-l-worker-drop-guards` on `attrs`, or nil if none.
def xa_air_dual_dropped_guards(attrs):
    if (not pairp(attrs)):
        return None
    elif (pairp(head(attrs)) and al_equal(str(head(head(attrs))), "dropped-guards")):
        return tail(head(attrs))
    else:
        return xa_air_dual_dropped_guards(tail(attrs))

# Extract explicit `(worker-sym "...")` attribute from `attrs`, or nil.
def xa_air_dual_attr_wsym(attrs):
    if (not pairp(attrs)):
        return None
    elif (pairp(head(attrs)) and
        pairp(tail(head(attrs))) and
        al_equal(str(head(head(attrs))), "worker-sym") and
        stringp(nth(1, head(attrs)))):
        return nth(1, head(attrs))
    else:
        return xa_air_dual_attr_wsym(tail(attrs))

# Derive hidden global worker alias `__air_w_<h16>_<name>` from worker function `fn`, target `tgt`, reps and dropped
# guard set (uses explicit `(worker-sym ...)` attr when already attached).
def xa_air_dual_worker_sym(fn, target, preps, rreps, dropped):
    ex = xa_air_dual_attr_wsym(xa_air_fn_attrs(fn))
    if stringp(ex):
        return ex
    else:
        nm = xa_air_fn_name(fn)
        base = (
            al_sub(nm, 10, al_wrap((al_len(nm) - 4)))
            if ((al_len(nm) >= 14) and
                al_truthy(string_eq_at(nm, 0, "__air_lam_")) and
                al_truthy(string_eq_at(nm, al_wrap((al_len(nm) - 4)), "_f64")))
            else nm
        )
        tstr = (str(head(target)) if (pairp(target) and (xa_list_len(target) > 0)) else "x64")
        canon = xa_std_format_sexp([tstr, base, preps, rreps, dropped])
        n = al_len(canon)
        h1 = xa_air_dual_fnv32(canon, 0, n, 2166136261)
        h2 = xa_air_dual_fnv32(canon, 0, n, 3735928559)
        h16 = (xa_air_dual_hex8(h1, 0, "") + xa_air_dual_hex8(h2, 0, ""))
        return ("__air_w_" + (h16 + ("_" + base)))

# Build exact Section 7.4 emitter-produced `(abi-desc "<worker-sym>" (params (POS REP CLASS LOC) ...) (rets ...)
# (dropped-guards (I FACT) ...))` records for finalized internal `"closed-world"` workers of verified `lmod`.
def xa_air_dual_abi_desc_records(fns, target, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        is_w = (
            (
                (
                    al_bool((al_len(xa_air_fn_blocks(fn)) > 0))
                    if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "closed-world"))
                    else None
                )
                if al_eq(head(fn), sym("air-fn"))
                else None
            )
            if pairp(fn)
            else None
        )
        if (not al_truthy(is_w)):
            return xa_air_dual_abi_desc_records(tail(fns), target, acc)
        else:
            lay = xa_air_int_fn_layout(fn, target)
            preps = reverse(xa_air_int_param_types(xa_air_fn_params(fn), None))
            rreps = xa_air_fn_rets(fn)
            prows = xa_air_dual_desc_rows(preps, nth(0, lay), 0, None)
            rrows = xa_air_dual_desc_rows(rreps, nth(1, lay), 0, None)
            dropped = xa_air_dual_dropped_guards(xa_air_fn_attrs(fn))
            wsym = xa_air_dual_worker_sym(fn, target, preps, rreps, dropped)
            rec = [
                sym("abi-desc"),
                wsym,
                cons(sym("params"), prows),
                cons(sym("rets"), rrows),
                cons(sym("dropped-guards"), dropped)
            ]
            return xa_air_dual_abi_desc_records(tail(fns), target, cons(rec, acc))

# Extract the serialized `abi-desc` payload string from an XAO1 text object (XAO7 stays unmodified until W13-Z), or nil.
def xa_air_dual_abi_desc_extract(xao7_p, obj):
    if ((not stringp(obj)) or al_truthy(xao7_p)):
        return None
    else:
        p = string_find(obj, "\n;; ABI-DESC ", 0)
        if ((p is None) or (p < 0)):
            return None
        else:
            s = al_wrap((p + 13))
            e = string_find(obj, "\n", s)
            if ((e is None) or (e < 0)):
                return al_sub(obj, s, al_len(obj))
            else:
                return al_sub(obj, s, e)

# XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) of module `cmod` extended with one `(abi-desc ...)` record per
# finalized, verified `"closed-world"` worker of AIR-L module `lmod`; XAO7 is left unmodified until W13-Z adds the named
# section to `xal-xao7-sec-names` so `xal-decode-xao2` / `alien-link` always see valid XAO7 headers.
def xa_air_dual_abi_desc(cmod, lmod, xao7_p, obj):
    if (al_truthy(xao7_p) or
        (lmod is None) or
        (not (pairp(lmod) and al_eq(head(lmod), sym("air-mod")))) or
        (not stringp(obj))):
        return obj
    else:
        td = (None if (cmod is None) else xa_cmod_target_desc(cmod))
        tgt = (
            xa_air_ra_target_a64()
            if ((not (td is None)) and al_truthy(xa_tgt_a64_p(td)))
            else xa_air_ra_target_for_x64_td(td)
        )
        recs = xa_air_dual_abi_desc_records(xa_air_mod_funcs(lmod), tgt, None)
        if (recs is None):
            return obj
        else:
            vok = (
                al_bool((not al_truthy(xa_air_err_p(xa_air_verify_mod(lmod))))) and
                al_bool((xa_air_w13b_verify_abi_mod(lmod) is None))
            )
            if (not al_truthy(vok)):
                return obj
            else:
                return (obj + ("\n;; ABI-DESC " + (xa_std_format_sexp(recs) + "\n")))

# Safe map lookup returning nil when key `k` is absent from map `m`.
def xa_air_w13b_mget(m, k):
    if ((not (m is None)) and (k in m)):
        return m.get(k)
    else:
        return None

# True when function `fn` has an attribute that disqualifies closed-world `raw-mv` / `raw-f64-v2` promotion.
def xa_air_w13b_fn_esc_attr_p(fn):
    attrs = xa_air_fn_attrs(fn)
    return al_or(
        xa_air_v_has_attr_p(attrs, "entry"),
        lambda: al_or(
            xa_air_v_has_attr_p(attrs, "ffi-export"),
            lambda: al_or(
                xa_air_v_has_attr_p(attrs, "prof"),
                lambda: al_or(
                    xa_air_v_has_attr_p(attrs, "prof-id"),
                    lambda: al_or(
                        xa_air_v_has_attr_p(attrs, "no-tc"),
                        lambda: al_or(xa_air_v_has_attr_p(attrs, "isr"), lambda: xa_air_v_has_attr_p(attrs, "abi-entry"))
                    )
                )
            )
        )
    )

# Record any symbol operands referencing module functions in a flat operand list `ops` into `!map` `esc`.
# local
# !unique: esc: !map, -> !map
def xa_air_w13b_esc_flat_u(ops, fm, esc: dict[Any, Any]) -> dict[Any, Any]:
    if (ops is None):
        return esc
    else:
        op = head(ops)
        if al_eq(xa_air_v_op_tag(op), sym("imm-sym")):
            s = str(xa_air_v_op_arg1(op))
            return xa_air_w13b_esc_flat_u(tail(ops), fm, (map_put(esc, s, True) if (s in fm) else esc))
        else:
            return xa_air_w13b_esc_flat_u(tail(ops), fm, esc)

# Record any symbol operands referencing module functions in `ops` (including `blk-ref`/`sw-arm` args) into `!map` `esc`.
# local
# !unique: esc: !map, -> !map
def xa_air_w13b_esc_ops_u(ops, fm, esc: dict[Any, Any]) -> dict[Any, Any]:
    if (ops is None):
        return esc
    else:
        op = head(ops)
        tag = xa_air_v_op_tag(op)
        if al_eq(tag, sym("imm-sym")):
            s = str(xa_air_v_op_arg1(op))
            return xa_air_w13b_esc_ops_u(tail(ops), fm, (map_put(esc, s, True) if (s in fm) else esc))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_w13b_esc_ops_u(tail(ops), fm, xa_air_w13b_esc_flat_u(xa_air_v_op_arg2(op), fm, esc))
        elif (al_eq(tag, sym("sw-arm")) and al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), sym("blk-ref"))):
            return xa_air_w13b_esc_ops_u(tail(ops), fm, xa_air_w13b_esc_flat_u(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), fm, esc))
        else:
            return xa_air_w13b_esc_ops_u(tail(ops), fm, esc)

# Fused in-place `!map` module/block/instruction scanner for W13-B (zero per-instruction state-list allocations).
# local
# !unique: esc: !map, nstail: !map, tedges: !map, bad_mv: !map
def xa_air_w13b_scan_u(funcs, blks, b: int, nb: int, insts, i: int, ni: int, fname, fm, esc: dict[Any, Any], nstail: dict[Any, Any], tedges: dict[Any, Any], bad_mv: dict[Any, Any]):
    if (i < ni):
        ins = al_vec_ref(insts, i)
        isv = vecp(ins)
        op0 = (ins[2] if al_truthy(isv) else xa_air_inst_op(ins))
        op = (op0 if stringp(op0) else str(op0))
        args = (ins[3] if al_truthy(isv) else xa_air_inst_args(ins))
        is_dir = (al_equal(op, "call") or al_equal(op, "call.u"))
        cname = (
            str(xa_air_v_op_arg1(head(args)))
            if (al_truthy(is_dir) and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else None
        )
        esc1: dict[Any, Any] = xa_air_w13b_esc_ops_u(((tail(args) if pairp(args) else None) if al_truthy(is_dir) else args), fm, esc)  # !unique
        callee = (None if (cname is None) else fm.get(cname))
        esc2: dict[Any, Any] = (
            map_put(esc1, cname, True)
            if ((not (callee is None)) and
                (not al_num_eq(xa_list_len(tail(args)), xa_list_len(xa_air_fn_params(callee)))))
            else esc1
        )  # !unique
        bad1: dict[Any, Any] = (
            (
                lambda crets:
                    (
                        map_put(bad_mv, cname, True)
                        if (pairp(crets) and
                            pairp(tail(crets)) and
                            (not al_truthy(xa_air_w13b_dsts_match_p((ins[1] if al_truthy(isv) else xa_air_inst_dsts(ins)), crets))))
                        else bad_mv
                    )
            )(xa_air_fn_rets(callee))
            if (not (callee is None))
            else bad_mv
        )  # !unique
        return xa_air_w13b_scan_u(funcs, blks, b, nb, insts, al_wrap((i + 1)), ni, fname, fm, esc2, nstail, tedges, bad1)
    elif (b < nb):
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        top0 = xa_air_term_op(tm)
        top = (top0 if stringp(top0) else str(top0))
        targs = xa_air_term_args(tm)
        is_tc = (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))
        cname = (
            str(xa_air_v_op_arg1(head(targs)))
            if (al_truthy(is_tc) and pairp(targs) and al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
            else None
        )
        esc1: dict[Any, Any] = xa_air_w13b_esc_ops_u(((tail(targs) if pairp(targs) else None) if al_truthy(is_tc) else targs), fm, esc)  # !unique
        callee = (None if (cname is None) else fm.get(cname))
        esc2: dict[Any, Any] = (
            map_put(esc1, cname, True)
            if ((not (callee is None)) and
                (not al_num_eq(xa_list_len(tail(targs)), xa_list_len(xa_air_fn_params(callee)))))
            else esc1
        )  # !unique
        ns_p = (al_bool((not (cname is None))) and al_bool((not al_equal(cname, fname))))
        nst1: dict[Any, Any] = (map_put(nstail, cname, True) if al_truthy(ns_p) else nstail)  # !unique
        ted1: dict[Any, Any] = (map_put(tedges, fname, cons(cname, tedges.get(fname))) if al_truthy(ns_p) else (map_put(tedges, fname, cons(sym("non-direct"), tedges.get(fname))) if (al_equal(top, "tailcall.clo") or al_equal(top, "tailcall.rt")) else tedges))  # !unique
        has_catch = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"),
            lambda: (al_equal(top, "h.catch.enter") or al_equal(top, "h.catch-ret"))
        )
        bad1: dict[Any, Any] = (map_put(bad_mv, fname, True) if al_truthy(has_catch) else bad_mv)  # !unique
        nb1 = al_wrap((b + 1))
        if (nb1 < nb):
            iv = xa_air_blk_insts(al_vec_ref(blks, nb1))
            return xa_air_w13b_scan_u(funcs, blks, nb1, nb, iv, 0, al_len(iv), fname, fm, esc2, nst1, ted1, bad1)
        else:
            return xa_air_w13b_scan_u(funcs, blks, nb1, nb, None, 0, 0, fname, fm, esc2, nst1, ted1, bad1)
    elif (funcs is None):
        return [esc, nstail, tedges, bad_mv]
    else:
        fn = head(funcs)
        nm = xa_air_fn_name(fn)
        esc0: dict[Any, Any] = (map_put(esc, nm, True) if al_truthy(xa_air_w13b_fn_esc_attr_p(fn)) else esc)  # !unique
        nblks = xa_air_fn_blocks(fn)
        nnb = al_len(nblks)
        if (nnb > 0):
            iv = xa_air_blk_insts(nblks[0])
            return xa_air_w13b_scan_u(tail(funcs), nblks, 0, nnb, iv, 0, al_len(iv), nm, fm, esc0, nstail, tedges, bad_mv)
        else:
            return xa_air_w13b_scan_u(tail(funcs), nblks, 0, 0, None, 0, 0, nm, fm, esc0, nstail, tedges, bad_mv)

# True when destination bindings `dsts` match return rep list `crets` in exact length and type order.
def xa_air_w13b_dsts_match_p(dsts, crets):
    if ((dsts is None) and (crets is None)):
        return True
    elif ((dsts is None) or (crets is None)):
        return None
    elif al_equal(str(xa_air_v_dst_type(head(dsts))), str(head(crets))):
        return xa_air_w13b_dsts_match_p(tail(dsts), tail(crets))
    else:
        return None

# Scan all functions of module `funcs` into `(esc nstail tedges bad-mv)`.
def xa_air_w13b_scan_mod(funcs, fm, st):
    e0 = nth(0, st)
    n0 = nth(1, st)
    t0 = nth(2, st)
    b0 = nth(3, st)
    esc: dict[Any, Any] = ({} if al_num_eq(al_len(e0), 0) else xa_air_copy_to_umap(map_keys(e0), e0, {}))  # !unique
    nst: dict[Any, Any] = ({} if al_num_eq(al_len(n0), 0) else xa_air_copy_to_umap(map_keys(n0), n0, {}))  # !unique
    ted: dict[Any, Any] = ({} if al_num_eq(al_len(t0), 0) else xa_air_copy_to_umap(map_keys(t0), t0, {}))  # !unique
    bad: dict[Any, Any] = ({} if al_num_eq(al_len(b0), 0) else xa_air_copy_to_umap(map_keys(b0), b0, {}))  # !unique
    return xa_air_w13b_scan_u(funcs, None, 0, 0, None, 0, 0, "", fm, esc, nst, ted, bad)

# True when `pname` is used ONLY as the operand of `h.f64.unbox` across all blocks of `fn` (and has >= 1 such use).
def xa_air_w13b_param_only_unbox_p(blks, b, nb, pname, seen):
    if (b >= nb):
        return seen
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        r = xa_air_w13b_insts_only_unbox_p(insts, 0, al_len(insts), pname, seen)
        if al_eq(r, sym("bad")):
            return None
        elif al_truthy(xa_air_w13b_ops_has_var_p(xa_air_term_args(xa_air_blk_term(blk)), pname)):
            return None
        else:
            return xa_air_w13b_param_only_unbox_p(blks, al_wrap((b + 1)), nb, pname, r)

# Helper for xa-air-w13b-param-only-unbox-p over one block's instructions; returns `'bad`, `t`, or `nil`.
def xa_air_w13b_insts_only_unbox_p(insts, i, n, pname, seen):
    if (i >= n):
        return seen
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (not al_truthy(xa_air_w13b_ops_has_var_p(args, pname))):
            return xa_air_w13b_insts_only_unbox_p(insts, al_wrap((i + 1)), n, pname, seen)
        elif (al_equal(op, "h.f64.unbox") and
            al_num_eq(xa_list_len(args), 1) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(head(args)), pname)):
            return xa_air_w13b_insts_only_unbox_p(insts, al_wrap((i + 1)), n, pname, True)
        else:
            return sym("bad")

# True when any flat operand in `ops` references SSA variable `vname`.
def xa_air_w13b_flat_ops_has_var_p(ops, vname):
    if (ops is None):
        return None
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and al_equal(xa_air_v_op_arg1(head(ops)), vname)):
        return True
    else:
        return xa_air_w13b_flat_ops_has_var_p(tail(ops), vname)

# True when any operand (including `blk-ref` and `sw-arm` arg lists) in `ops` references SSA variable `vname`.
def xa_air_w13b_ops_has_var_p(ops, vname):
    if (ops is None):
        return None
    else:
        op = head(ops)
        tag = xa_air_v_op_tag(op)
        if (al_eq(tag, sym("var")) and al_equal(xa_air_v_op_arg1(op), vname)):
            return True
        elif (al_eq(tag, sym("blk-ref")) and
            al_truthy(xa_air_w13b_flat_ops_has_var_p(xa_air_v_op_arg2(op), vname))):
            return True
        elif (al_eq(tag, sym("sw-arm")) and
            al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), sym("blk-ref")) and
            al_truthy(xa_air_w13b_flat_ops_has_var_p(xa_air_v_op_arg2(xa_air_v_op_arg2(op)), vname))):
            return True
        else:
            return xa_air_w13b_ops_has_var_p(tail(ops), vname)

# True when entry parameter `p` carries a proven `(kind f64)` fact (so unboxing at callers never traps speculatively).
def xa_air_w13b_param_f64_fact_p(p):
    kf = xa_air_v_get_fact(xa_air_v_param_facts(p), "kind")
    return (pairp(kf) and al_equal(str(tail(kf)), "f64"))

# Select parameter indices of `fn` to promote from `"val"` to `"f64"` (up to `budget` new f64 params), returning
# `(idx-map . total-f64)` where `idx-map` maps promoted param index -> param name.
def xa_air_w13b_pick_f64_promos(params, idx, blks, nb, budget, acc, cnt):
    if ((params is None) or (budget <= 0)):
        return cons(acc, cnt)
    else:
        p = head(params)
        pnm = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        if (al_equal(pty, "val") and
            al_truthy(xa_air_w13b_param_f64_fact_p(p)) and
            al_truthy(xa_air_w13b_param_only_unbox_p(blks, 0, nb, pnm, None))):
            return xa_air_w13b_pick_f64_promos(tail(params), al_wrap((idx + 1)), blks, nb, al_wrap((budget - 1)), map_put(acc, idx, pnm), al_wrap((cnt + 1)))
        else:
            return xa_air_w13b_pick_f64_promos(tail(params), al_wrap((idx + 1)), blks, nb, budget, acc, cnt)

# Count GPR (`val`/`i64`) and FP (`f64`) return lanes of `rreps`, returning `(ok ng nf)`.
def xa_air_w13b_ret_counts(rreps, ng, nf):
    if (rreps is None):
        return [True, ng, nf]
    else:
        r = str(head(rreps))
        if (al_equal(r, "val") or al_equal(r, "i64")):
            return xa_air_w13b_ret_counts(tail(rreps), al_wrap((ng + 1)), nf)
        elif al_equal(r, "f64"):
            return xa_air_w13b_ret_counts(tail(rreps), ng, al_wrap((nf + 1)))
        else:
            return [None, 0, 0]

# True when string `nm` ends with suffix `sfx`.
def xa_air_w13b_ends_with_p(nm, sfx):
    return (
        (
            string_eq_at(nm, al_wrap((al_len(nm) - al_len(sfx))), sfx)
            if (al_len(nm) >= al_len(sfx))
            else None
        )
        if stringp(nm)
        else None
    )

# Closed-world worker kind of `fn`: accepts internal `"closed-world"` workers (set ONLY by `xa-air-w13b-cw-sigs` /
# `xa-air-l-dual-sigs-opts`) and module-internal IPA clones (`ipa-owner`), classifying `'rmv6`/`'rmv`/`'cwv2`/`'dual`/`'ipa`.
def xa_air_w13b_worker_kind(fn):
    attrs = xa_air_fn_attrs(fn)
    ioa = xa_air_v_get_attr(attrs, "ipa-owner")
    io = (tail(ioa) if (pairp(ioa) and stringp(tail(ioa))) else None)
    if al_truthy(xa_air_v_has_attr_p(attrs, "closed-world")):
        nm = xa_air_fn_name(fn)
        if al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv6")):
            return sym("rmv6")
        elif al_truthy(xa_air_w13b_ends_with_p(nm, "_rmv")):
            return sym("rmv")
        elif al_truthy(xa_air_w13b_ends_with_p(nm, "_cwv2")):
            return sym("cwv2")
        elif al_truthy(xa_air_w13b_ends_with_p(nm, "_f64")):
            return sym("dual")
        else:
            return sym("rmv")
    elif stringp(io):
        if al_truthy(xa_air_w13b_ends_with_p(io, "_rmv6")):
            return sym("rmv6")
        elif al_truthy(xa_air_w13b_ends_with_p(io, "_rmv")):
            return sym("rmv")
        else:
            return sym("ipa")
    else:
        return None

# True when fact list `facts` contains a `(fix)` or fixnum-range `(range lo hi)` proof.
def xa_air_w13b_facts_fix_p(facts):
    if (not pairp(facts)):
        return None
    elif (pairp(head(facts)) and
        (al_equal(str(head(head(facts))), "fix") or
            (al_equal(str(head(head(facts))), "range") and
                pairp(tail(head(facts))) and
                pairp(tail(tail(head(facts)))) and
                numberp(nth(1, head(facts))) and
                numberp(nth(2, head(facts))) and
                (nth(1, head(facts)) >= -1152921504606846976) and
                (nth(2, head(facts)) <= 1152921504606846975)))):
        return True
    else:
        return xa_air_w13b_facts_fix_p(tail(facts))

# True when AIR op `op` produces a proven fixed-width `i64` representation.
def xa_air_w13b_i64_op_p(op):
    return al_or(
        (string_eq_at(op, 0, "l.") if (al_len(op) >= 2) else None),
        lambda: (al_equal(op, "h.fix.unbox") or al_equal(op, "h.i64.unbox"))
    )

# Collect proven `i64` SSA variable names across function `fn` (typed `i64` params, `fix`/`range` facts, or `l.*` ops).
def xa_air_w13b_proven_i64_set(fn):
    m0 = xa_air_w13b_proven_i64_params(xa_air_fn_params(fn), {})
    blks = xa_air_fn_blocks(fn)
    return xa_air_w13b_proven_i64_blks(blks, 0, al_len(blks), m0)

# Seed proven `i64` set from typed `i64` function parameters.
def xa_air_w13b_proven_i64_params(ps, acc):
    if (ps is None):
        return acc
    else:
        p = head(ps)
        ty = str(xa_air_v_param_type(p))
        return xa_air_w13b_proven_i64_params(tail(ps), (map_put(acc, xa_air_v_param_name(p), True) if al_equal(ty, "i64") else acc))

# Scan blocks of `fn` to record proven `i64` SSA defs.
def xa_air_w13b_proven_i64_blks(blks, b, nb, acc):
    if (b >= nb):
        return acc
    else:
        blk = al_vec_ref(blks, b)
        acc1 = xa_air_w13b_proven_i64_params(xa_air_blk_params(blk), acc)
        insts = xa_air_blk_insts(blk)
        return xa_air_w13b_proven_i64_blks(blks, al_wrap((b + 1)), nb, xa_air_w13b_proven_i64_insts(insts, 0, al_len(insts), acc1))

# Scan one block's instructions for proven `i64` defs (`fix`/`range` fact or fixed-width `l.*` op).
def xa_air_w13b_proven_i64_insts(insts, i, n, acc):
    if (i >= n):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        ok = al_or(xa_air_w13b_i64_op_p(op), lambda: xa_air_w13b_facts_fix_p(xa_air_inst_facts(ins)))
        return xa_air_w13b_proven_i64_insts(insts, al_wrap((i + 1)), n, (
            map_put(acc, xa_air_v_dst_name(head(dsts)), True)
            if (al_truthy(ok) and pairp(dsts) and al_equal(str(xa_air_v_dst_type(head(dsts))), "i64"))
            else acc
        ))

# True when every `ret` in `fn` has proven representations for all `"i64"` lanes (Section 6.1).
def xa_air_w13b_ret_lanes_proven_p(fn, rreps):
    pi64 = xa_air_w13b_proven_i64_set(fn)
    blks = xa_air_fn_blocks(fn)
    return xa_air_w13b_ret_blks_proven_p(blks, 0, al_len(blks), rreps, pi64)

# Check every `ret` terminator in `blks` against `rreps` and proven-`i64` set `pi64`.
def xa_air_w13b_ret_blks_proven_p(blks, b, nb, rreps, pi64):
    if (b >= nb):
        return True
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        top = str(xa_air_term_op(tm))
        if (al_equal(top, "ret") and
            (not al_truthy(xa_air_w13b_ret_ops_proven_p(xa_air_term_args(tm), rreps, pi64)))):
            return None
        else:
            return xa_air_w13b_ret_blks_proven_p(blks, al_wrap((b + 1)), nb, rreps, pi64)

# Check that each `"i64"` operand in `ops` is an integer immediate or in `pi64`.
def xa_air_w13b_ret_ops_proven_p(ops, rreps, pi64):
    if ((ops is None) and (rreps is None)):
        return True
    elif ((ops is None) or (rreps is None)):
        return None
    elif al_equal(str(head(rreps)), "i64"):
        op = head(ops)
        tag = xa_air_v_op_tag(op)
        if (al_eq(tag, sym("imm-i")) or (al_eq(tag, sym("var")) and (xa_air_v_op_arg1(op) in pi64))):
            return xa_air_w13b_ret_ops_proven_p(tail(ops), tail(rreps), pi64)
        else:
            return None
    else:
        return xa_air_w13b_ret_ops_proven_p(tail(ops), tail(rreps), pi64)

# Build initial `v2-set` (`nm -> promo-idx-map` or `t`) and `rmv-set` (`nm -> rreps`) across `funcs`.
# Strictly enforces Section 6.1: only closed-world `def-` workers (`_rmv`, `_rmv6`, `_cwv2`) and dual-entry `_f64`
# workers (for `raw-f64-v2` only) are eligible; `closed` is required for `nf64 > 8`; `i64` lanes require proof;
# `fp-lim` is target-aware via `xa-be-x64-raw-mv-fp-limit`.
def xa_air_w13b_classify_fns(funcs, esc, nstail, bad_mv, v2m, rmvm):
    if (funcs is None):
        return cons(v2m, rmvm)
    else:
        fn = head(funcs)
        nm = xa_air_fn_name(fn)
        wk = xa_air_w13b_worker_kind(fn)
        params = xa_air_fn_params(fn)
        preps = reverse(xa_air_int_param_types(params, None))
        rreps = xa_air_fn_rets(fn)
        nf64 = xa_air_l_dual_count_f64(preps, 0)
        no_simd = al_bool((not al_truthy(xa_air_int_has_simd_p(preps))))
        closed = (al_bool((not (wk is None))) and al_bool((not (nm in esc))))
        win64_p = al_eq(wk, sym("rmv6"))
        v2_entry = (None if ((not al_truthy(closed)) or al_truthy(win64_p) or (not al_truthy(no_simd))) else (True if (nf64 > 8) else ((
            lambda blks:
                (
                    lambda cap:
                        (
                            lambda pr:
                                (head(pr) if (tail(pr) > 0) else None)
                        )(xa_air_w13b_pick_f64_promos(params, 0, blks, al_len(blks), al_wrap((cap - 8)), {}, 0))
                )((15 if (nm in nstail) else 32))
        )(xa_air_fn_blocks(fn)) if (al_num_eq(nf64, 8) and (not al_eq(wk, sym("ipa")))) else None)))
        rc = xa_air_w13b_ret_counts(rreps, 0, 0)
        k = xa_list_len(rreps)
        fp_lim = xa_be_x64_raw_mv_fp_limit(win64_p)
        rmv_ok = (
            (
                (
                    (
                        (
                            (
                                (
                                    (xa_air_w13b_ret_lanes_proven_p(fn, rreps) if (nth(2, rc) <= fp_lim) else None)
                                    if (nth(1, rc) <= 4)
                                    else None
                                )
                                if al_truthy(nth(0, rc))
                                else None
                            )
                            if (k <= 8)
                            else None
                        )
                        if (k >= 2)
                        else None
                    )
                    if (not (nm in bad_mv))
                    else None
                )
                if (al_eq(wk, sym("rmv")) or al_eq(wk, sym("rmv6")))
                else None
            )
            if al_truthy(closed)
            else None
        )
        return xa_air_w13b_classify_fns(tail(funcs), esc, nstail, bad_mv, (v2m if (v2_entry is None) else map_put(v2m, nm, v2_entry)), (map_put(rmvm, nm, rreps) if al_truthy(rmv_ok) else rmvm))

# Greatest fixpoint for `raw-mv` tail-edge consistency: demote any function whose tail callee or tail caller is not
# `raw-mv` with the exact same return rep vector.
def xa_air_w13b_rmv_fix(rmvm, tedges, fuel):
    if ((fuel <= 0) or al_num_eq(al_len(rmvm), 0)):
        return rmvm
    else:
        r = xa_air_w13b_rmv_pass(map_keys(tedges), rmvm, tedges, rmvm, None)
        if al_truthy(tail(r)):
            return xa_air_w13b_rmv_fix(head(r), tedges, al_wrap((fuel - 1)))
        else:
            return head(r)

# One pass of xa-air-w13b-rmv-fix over tail-edge callers `ks`.
def xa_air_w13b_rmv_pass(ks, rmv0, tedges, rmvm, chg):
    if (ks is None):
        return cons(rmvm, chg)
    else:
        caller = head(ks)
        callees = tedges.get(caller)
        r = xa_air_w13b_rmv_check_edges(caller, callees, rmvm, chg)
        return xa_air_w13b_rmv_pass(tail(ks), rmv0, tedges, head(r), tail(r))

# Check all tailcall callees of `caller` against `rmvm`, demoting mismatched caller or callee.
def xa_air_w13b_rmv_check_edges(caller, callees, rmvm, chg):
    if (callees is None):
        return cons(rmvm, chg)
    else:
        callee = head(callees)
        c_in = al_bool((caller in rmvm))
        g_in = (stringp(callee) and al_bool((callee in rmvm)))
        match_p = (
            (al_equal(rmvm.get(caller), rmvm.get(callee)) if al_truthy(g_in) else None)
            if al_truthy(c_in)
            else None
        )
        if ((not al_truthy(c_in)) and (not al_truthy(g_in))):
            return xa_air_w13b_rmv_check_edges(caller, tail(callees), rmvm, chg)
        elif al_truthy(match_p):
            return xa_air_w13b_rmv_check_edges(caller, tail(callees), rmvm, chg)
        else:
            m1 = (map_del(rmvm, caller) if al_truthy(c_in) else rmvm)
            m2 = (map_del(m1, callee) if al_truthy(g_in) else m1)
            return xa_air_w13b_rmv_check_edges(caller, tail(callees), m2, True)

# Replace promoted `"val"` param types with `"f64"` in param list `params` according to index map `pm`.
def xa_air_w13b_rewrite_params(params, idx, pm, acc):
    if (params is None):
        return reverse(acc)
    else:
        p = head(params)
        return xa_air_w13b_rewrite_params(tail(params), al_wrap((idx + 1)), pm, cons(([xa_air_v_param_name(p), "f64"] if (idx in pm) else p), acc))

# Substitute SSA var names in a flat operand list `ops` using string map `sub`.
def xa_air_w13b_subst_flat_ops(ops, sub, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        return xa_air_w13b_subst_flat_ops(tail(ops), sub, cons(
            (
                [sym("var"), sub.get(xa_air_v_op_arg1(op))]
                if (al_eq(xa_air_v_op_tag(op), sym("var")) and (xa_air_v_op_arg1(op) in sub))
                else op
            ),
            acc
        ))

# Substitute SSA var names in operand list `ops` (including `blk-ref` and `sw-arm` arg lists) using string map `sub`.
def xa_air_w13b_subst_ops(ops, sub, acc):
    if (ops is None):
        return reverse(acc)
    else:
        op = head(ops)
        tag = xa_air_v_op_tag(op)
        if (al_eq(tag, sym("var")) and (xa_air_v_op_arg1(op) in sub)):
            return xa_air_w13b_subst_ops(tail(ops), sub, cons([sym("var"), sub.get(xa_air_v_op_arg1(op))], acc))
        elif al_eq(tag, sym("blk-ref")):
            return xa_air_w13b_subst_ops(tail(ops), sub, cons(
                [sym("blk-ref"), xa_air_v_op_arg1(op), xa_air_w13b_subst_flat_ops(xa_air_v_op_arg2(op), sub, None)],
                acc
            ))
        elif (al_eq(tag, sym("sw-arm")) and al_eq(xa_air_v_op_tag(xa_air_v_op_arg2(op)), sym("blk-ref"))):
            br = xa_air_v_op_arg2(op)
            return xa_air_w13b_subst_ops(tail(ops), sub, cons(
                [
                    sym("sw-arm"),
                    xa_air_v_op_arg1(op),
                    [sym("blk-ref"), xa_air_v_op_arg1(br), xa_air_w13b_subst_flat_ops(xa_air_v_op_arg2(br), sub, None)]
                ],
                acc
            ))
        else:
            return xa_air_w13b_subst_ops(tail(ops), sub, cons(op, acc))

# Build a name set of promoted parameters from index map `pm` (`idx -> pnm`).
def xa_air_w13b_promo_name_set(ks, pm, acc):
    if (ks is None):
        return acc
    else:
        return xa_air_w13b_promo_name_set(tail(ks), pm, map_put(acc, pm.get(head(ks)), True))

# Collect `unbox-dst -> param-name` substitution map for promoted parameters in `blks`.
def xa_air_w13b_collect_unbox_sub(blks, b, nb, pset, sub):
    if (b >= nb):
        return sub
    else:
        insts = xa_air_blk_insts(al_vec_ref(blks, b))
        return xa_air_w13b_collect_unbox_sub(blks, al_wrap((b + 1)), nb, pset, xa_air_w13b_collect_unbox_insts(insts, 0, al_len(insts), pset, sub))

# Helper for xa-air-w13b-collect-unbox-sub over one block's instructions.
def xa_air_w13b_collect_unbox_insts(insts, i, n, pset, sub):
    if (i >= n):
        return sub
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        if (al_equal(op, "h.f64.unbox") and
            al_num_eq(xa_list_len(args), 1) and
            pairp(dsts) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            (xa_air_v_op_arg1(head(args)) in pset)):
            return xa_air_w13b_collect_unbox_insts(insts, al_wrap((i + 1)), n, pset, map_put(sub, xa_air_v_dst_name(head(dsts)), xa_air_v_op_arg1(head(args))))
        else:
            return xa_air_w13b_collect_unbox_insts(insts, al_wrap((i + 1)), n, pset, sub)

# Update or add an attribute `(k v)` in attribute list `attrs`.
def xa_air_w13b_put_attr(attrs, k, v, acc):
    if (attrs is None):
        return reverse(cons([k, v], acc))
    elif (pairp(head(attrs)) and al_equal(str(head(head(attrs))), k)):
        return xa_append_fast(reverse(acc), cons([k, v], tail(attrs)))
    else:
        return xa_air_w13b_put_attr(tail(attrs), k, v, cons(head(attrs), acc))

# Drop any attribute `(k ...)` from attribute list `attrs`.
def xa_air_w13b_drop_attr(attrs, k, acc):
    if (attrs is None):
        return reverse(acc)
    elif (pairp(head(attrs)) and al_equal(str(head(head(attrs))), k)):
        return xa_air_w13b_drop_attr(tail(attrs), k, acc)
    else:
        return xa_air_w13b_drop_attr(tail(attrs), k, cons(head(attrs), acc))

# Drop bare symbol/string flag `flag` from function attributes `attrs`.
def xa_air_w13b_drop_flag(attrs, flag, acc):
    if (attrs is None):
        return reverse(acc)
    elif ((not pairp(head(attrs))) and al_equal(str(head(attrs)), flag)):
        return xa_air_w13b_drop_flag(tail(attrs), flag, acc)
    else:
        return xa_air_w13b_drop_flag(tail(attrs), flag, cons(head(attrs), acc))

# True when any function in `funcs` already carries `raw-f64-v2` or `raw-mv` (so a demotion round must strip stale tags).
def xa_air_w13b_any_tagged_p(funcs):
    if (funcs is None):
        return None
    elif al_truthy((
        lambda attrs:
            al_or(xa_air_v_has_attr_p(attrs, "raw-f64-v2"), lambda: xa_air_v_has_attr_p(attrs, "raw-mv"))
    )(xa_air_fn_attrs(head(funcs)))):
        return True
    else:
        return xa_air_w13b_any_tagged_p(tail(funcs))

# Add bare symbol/string flag `flag` to function attributes `attrs` if not already present.
def xa_air_w13b_add_flag(attrs, flag):
    if al_truthy(xa_air_v_has_attr_p(attrs, flag)):
        return attrs
    else:
        return cons(flag, attrs)

# Verify call-vs-callee `(attr abi ...)` consistency across an AIR-L module `lmod`, returning nil or an error string.
def xa_air_w13b_verify_abi_mod(lmod):
    if (not (pairp(lmod) and al_eq(head(lmod), sym("air-mod")))):
        return None
    else:
        fns = xa_air_mod_funcs(lmod)
        fm = xa_air_sroa_fn_map(fns, {})
        return xa_air_w13b_verify_abi_fns(fns, fm)

# Check every function in `fns` for call-vs-callee `(attr abi ...)` agreement against `fm`.
def xa_air_w13b_verify_abi_fns(fns, fm):
    if (fns is None):
        return None
    else:
        fn = head(fns)
        blks0 = xa_air_fn_blocks(fn)
        blks = (blks0 if vecp(blks0) else (xa_air_list_to_vec(blks0) if pairp(blks0) else []))
        err = xa_air_w13b_verify_abi_blks(blks, 0, al_len(blks), fm)
        if (not (err is None)):
            return err
        else:
            return xa_air_w13b_verify_abi_fns(tail(fns), fm)

# Check all blocks of one function for `(attr abi ...)` agreement.
def xa_air_w13b_verify_abi_blks(blks, b, nb, fm):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        insts0 = xa_air_blk_insts(blk)
        insts = (insts0 if vecp(insts0) else (xa_air_list_to_vec(insts0) if pairp(insts0) else []))
        e1 = xa_air_w13b_verify_abi_insts(insts, 0, al_len(insts), fm)
        if (not (e1 is None)):
            return e1
        else:
            tm = xa_air_blk_term(blk)
            top = (str(xa_air_term_op(tm)) if (not (tm is None)) else "")
            e2 = (
                xa_air_w13b_verify_abi_site(tm, xa_air_term_args(tm), None, fm)
                if (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))
                else None
            )
            if (not (e2 is None)):
                return e2
            else:
                return xa_air_w13b_verify_abi_blks(blks, al_wrap((b + 1)), nb, fm)

# Check all instructions of one block for `(attr abi ...)` agreement.
def xa_air_w13b_verify_abi_insts(insts, i, n, fm):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        e = (
            xa_air_w13b_verify_abi_site(ins, xa_air_inst_args(ins), xa_air_inst_dsts(ins), fm)
            if (al_equal(op, "call") or al_equal(op, "call.u"))
            else None
        )
        if (not (e is None)):
            return e
        else:
            return xa_air_w13b_verify_abi_insts(insts, al_wrap((i + 1)), n, fm)

# True when string/symbol rep lists `a` and `b` have identical lengths and element names.
def xa_air_w13b_reps_eq_p(a, b):
    if ((a is None) and (b is None)):
        return True
    elif ((a is None) or (b is None)):
        return None
    elif al_equal(str(head(a)), str(head(b))):
        return xa_air_w13b_reps_eq_p(tail(a), tail(b))
    else:
        return None

# Verify one call or tailcall site `site` against its in-module callee's header in `fm`.
def xa_air_w13b_verify_abi_site(site, args, dsts, fm):
    if (not (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))):
        return None
    else:
        cname = str(xa_air_v_op_arg1(head(args)))
        if (not (cname in fm)):
            return None
        else:
            callee = fm.get(cname)
            fconv = xa_air_int_fn_conv(xa_air_fn_attrs(callee))
            need_p = al_bool((not al_eq(fconv, sym("legacy"))))
            abi = xa_air_int_abi_attr(site)
            if (al_truthy(need_p) and (abi is None)):
                return ("missing (abi ...) clause on call to " + cname)
            elif ((not al_truthy(need_p)) and (not (abi is None))):
                return ("unexpected (abi ...) clause on call to legacy callee " + cname)
            elif (abi is None):
                return None
            elif (not (pairp(abi) and
                pairp(tail(abi)) and
                pairp(tail(tail(abi))) and
                (tail(tail(tail(abi))) is None) and
                pairp(nth(1, abi)) and
                al_eq(head(nth(1, abi)), sym("params")) and
                pairp(nth(2, abi)) and
                al_eq(head(nth(2, abi)), sym("rets")))):
                return ("malformed (abi ...) clause on call to " + cname)
            else:
                c_v2 = xa_air_int_conv_has_p(nth(0, abi), "raw-f64-v2")
                c_rmv = xa_air_int_conv_has_p(nth(0, abi), "raw-mv")
                f_v2 = xa_air_int_conv_has_p(fconv, "raw-f64-v2")
                f_rmv = xa_air_int_conv_has_p(fconv, "raw-mv")
                cpreps = reverse(xa_air_int_param_types(xa_air_fn_params(callee), None))
                crreps = xa_air_fn_rets(callee)
                if ((not al_eq(c_v2, f_v2)) or (not al_eq(c_rmv, f_rmv))):
                    return ("CONVS mismatch on call to " + cname)
                elif (not al_truthy(xa_air_w13b_reps_eq_p(tail(nth(1, abi)), cpreps))):
                    return ("(abi ...) param reps mismatch on call to " + cname)
                elif (not al_truthy(xa_air_w13b_reps_eq_p(tail(nth(2, abi)), crreps))):
                    return ("(abi ...) ret reps mismatch on call to " + cname)
                elif (al_truthy(f_rmv) and
                    (not (dsts is None)) and
                    (not al_truthy(xa_air_w13b_dsts_match_p(dsts, crreps)))):
                    return ("raw-mv destination reps mismatch on call to " + cname)
                else:
                    return None

# Allocate a fresh `__w13b_u_<n>` SSA name absent from `vt`, returning `(name . next-uid)`.
def xa_air_w13b_fresh_unbox(vt, uid):
    nm = ("__w13b_u_" + str(uid))
    if ((not (vt is None)) and (nm in vt)):
        return xa_air_w13b_fresh_unbox(vt, al_wrap((uid + 1)))
    else:
        return cons(nm, al_wrap((uid + 1)))

# Unbox promoted call arguments `cargs` at positions in index map `pm`, returning `(pre-insts-rev new-cargs next-uid)`.
# Variables in `pset` were promoted to `"f64"` in this pass and are already unboxed even though `vt` predates promotion.
def xa_air_w13b_unbox_call_args(cargs, idx, pm, pset, vt, uid, pre, acc):
    if (cargs is None):
        return [pre, reverse(acc), uid]
    else:
        arg = head(cargs)
        if (not (idx in pm)):
            return xa_air_w13b_unbox_call_args(tail(cargs), al_wrap((idx + 1)), pm, pset, vt, uid, pre, cons(arg, acc))
        else:
            already_f64 = (
                al_equal(str(xa_air_v_op_type(arg, vt)), "f64") or
                (al_eq(xa_air_v_op_tag(arg), sym("var")) and al_bool((xa_air_v_op_arg1(arg) in pset)))
            )
            if al_truthy(already_f64):
                return xa_air_w13b_unbox_call_args(tail(cargs), al_wrap((idx + 1)), pm, pset, vt, uid, pre, cons(arg, acc))
            else:
                fr = xa_air_w13b_fresh_unbox(vt, uid)
                unm = head(fr)
                uins = xa_air_mk_inst([[unm, "f64"]], "h.f64.unbox", [arg], None, None, None)
                return xa_air_w13b_unbox_call_args(tail(cargs), al_wrap((idx + 1)), pm, pset, vt, tail(fr), cons(uins, pre), cons([sym("var"), unm], acc))

# Rewrite one block's instructions: drop promoted-param unboxes, substitute `sub`, unbox promoted call args, and
# attach (or clear stale) `(attr abi ...)` on direct calls targeting `abi-m` callees.
def xa_air_w13b_rw_insts(insts, i, n, pset, sub, promo_m, abi_m, vt, uid, acc):
    if (i >= n):
        return cons(xa_air_list_to_vec(reverse(acc)), uid)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args0 = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        if (al_equal(op, "h.f64.unbox") and
            al_num_eq(xa_list_len(args0), 1) and
            al_eq(xa_air_v_op_tag(head(args0)), sym("var")) and
            (xa_air_v_op_arg1(head(args0)) in pset)):
            return xa_air_w13b_rw_insts(insts, al_wrap((i + 1)), n, pset, sub, promo_m, abi_m, vt, uid, acc)
        else:
            args1 = (args0 if al_num_eq(al_len(sub), 0) else xa_air_w13b_subst_ops(args0, sub, None))
            is_call = (al_equal(op, "call") or al_equal(op, "call.u"))
            cname = (
                str(xa_air_v_op_arg1(head(args1)))
                if (al_truthy(is_call) and pairp(args1) and al_eq(xa_air_v_op_tag(head(args1)), sym("imm-sym")))
                else None
            )
            pm = (None if (cname is None) else xa_air_w13b_mget(promo_m, cname))
            abiv = (None if (cname is None) else xa_air_w13b_mget(abi_m, cname))
            ur = (
                xa_air_w13b_unbox_call_args(tail(args1), 0, pm, pset, vt, uid, None, None)
                if ((not (pm is None)) and (not al_eq(pm, True)))
                else [None, (tail(args1) if pairp(args1) else None), uid]
            )
            args2 = (cons(head(args1), nth(1, ur)) if ((not (pm is None)) and (not al_eq(pm, True))) else args1)
            attrs0 = xa_air_inst_attrs(ins)
            attrs1 = (xa_air_w13b_put_attr(attrs0, "abi", abiv, None) if (not (abiv is None)) else (xa_air_w13b_drop_attr(attrs0, "abi", None) if (al_truthy(is_call) and (not (xa_air_v_get_attr(attrs0, "abi") is None))) else attrs0))
            nins = xa_air_mk_inst(
                dsts,
                xa_air_inst_op(ins),
                args2,
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                attrs1
            )
            acc1 = (acc if (nth(0, ur) is None) else xa_append_fast(nth(0, ur), acc))
            return xa_air_w13b_rw_insts(insts, al_wrap((i + 1)), n, pset, sub, promo_m, abi_m, vt, nth(2, ur), cons(nins, acc1))

# Convert vector `v` from index `i` to `n` into a list.
def xa_air_w13b_vec_to_list(v, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_air_w13b_vec_to_list(v, al_wrap((i + 1)), n, cons(al_vec_ref(v, i), acc))

# Rewrite all blocks of function `fn` for W13-B promotion and `(attr abi ...)` call tagging.
def xa_air_w13b_rw_blks(blks, b, nb, pset, sub, pm_self, promo_m, abi_m, vt, uid, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        bparams = (
            xa_air_w13b_rewrite_params(xa_air_blk_params(blk), 0, pm_self, None)
            if (al_num_eq(b, 0) and (not (pm_self is None)) and (not al_eq(pm_self, True)))
            else xa_air_blk_params(blk)
        )
        ir = xa_air_w13b_rw_insts(insts, 0, al_len(insts), pset, sub, promo_m, abi_m, vt, uid, None)
        tm = xa_air_blk_term(blk)
        top = str(xa_air_term_op(tm))
        targs0 = xa_air_term_args(tm)
        targs1 = (targs0 if al_num_eq(al_len(sub), 0) else xa_air_w13b_subst_ops(targs0, sub, None))
        is_tc = (al_equal(top, "tailcall") or al_equal(top, "tailcall.u"))
        cname = (
            str(xa_air_v_op_arg1(head(targs1)))
            if (al_truthy(is_tc) and pairp(targs1) and al_eq(xa_air_v_op_tag(head(targs1)), sym("imm-sym")))
            else None
        )
        pm = (None if (cname is None) else xa_air_w13b_mget(promo_m, cname))
        abiv = (None if (cname is None) else xa_air_w13b_mget(abi_m, cname))
        ur = (
            xa_air_w13b_unbox_call_args(tail(targs1), 0, pm, pset, vt, tail(ir), None, None)
            if ((not (pm is None)) and (not al_eq(pm, True)))
            else [None, (tail(targs1) if pairp(targs1) else None), tail(ir)]
        )
        targs2 = (cons(head(targs1), nth(1, ur)) if ((not (pm is None)) and (not al_eq(pm, True))) else targs1)
        tattrs0 = xa_air_term_attrs(tm)
        tattrs1 = (xa_air_w13b_put_attr(tattrs0, "abi", abiv, None) if (not (abiv is None)) else (xa_air_w13b_drop_attr(tattrs0, "abi", None) if (al_truthy(is_tc) and (not (xa_air_v_get_attr(tattrs0, "abi") is None))) else tattrs0))
        ntm = xa_air_mk_term(xa_air_term_op(tm), targs2, xa_air_term_src(tm), tattrs1)
        ninsts = (
            head(ir)
            if (nth(0, ur) is None)
            else xa_air_list_to_vec(xa_append_fast(xa_air_w13b_vec_to_list(head(ir), 0, al_len(head(ir)), None), reverse(nth(0, ur))))
        )
        nblk = xa_air_mk_blk(xa_air_blk_id(blk), xa_air_blk_name(blk), bparams, ninsts, ntm, xa_air_blk_attrs(blk))
        return xa_air_w13b_rw_blks(blks, al_wrap((b + 1)), nb, pset, sub, pm_self, promo_m, abi_m, vt, nth(2, ur), cons(nblk, acc))

# Build `abi-m` (`callee-name -> (convs (params ...) (rets ...))`) from finalized `v2m` and `rmvm`.
def xa_air_w13b_build_abi_map(funcs, v2m, rmvm, acc):
    if (funcs is None):
        return acc
    else:
        fn = head(funcs)
        nm = xa_air_fn_name(fn)
        v2e = xa_air_w13b_mget(v2m, nm)
        rmve = xa_air_w13b_mget(rmvm, nm)
        if ((v2e is None) and (rmve is None)):
            return xa_air_w13b_build_abi_map(tail(funcs), v2m, rmvm, acc)
        else:
            params = (
                xa_air_w13b_rewrite_params(xa_air_fn_params(fn), 0, v2e, None)
                if ((not (v2e is None)) and (not al_eq(v2e, True)))
                else xa_air_fn_params(fn)
            )
            preps = reverse(xa_air_int_param_types(params, None))
            rreps = xa_air_fn_rets(fn)
            c0 = (None if (rmve is None) else [sym("raw-mv")])
            convs = (c0 if (v2e is None) else cons(sym("raw-f64-v2"), c0))
            abiv = [convs, cons(sym("params"), preps), cons(sym("rets"), rreps)]
            return xa_air_w13b_build_abi_map(tail(funcs), v2m, rmvm, map_put(acc, nm, abiv))

# Rewrite every function in `funcs` with W13-B attributes, promoted f64 params, and call-site `(attr abi ...)` clauses.
def xa_air_w13b_rw_fns(funcs, v2m, rmvm, abi_m, acc):
    if (funcs is None):
        return reverse(acc)
    else:
        fn = head(funcs)
        nm = xa_air_fn_name(fn)
        v2e = xa_air_w13b_mget(v2m, nm)
        rmve = xa_air_w13b_mget(rmvm, nm)
        blks = xa_air_fn_blocks(fn)
        pset = (
            xa_air_w13b_promo_name_set(map_keys(v2e), v2e, {})
            if ((not (v2e is None)) and (not al_eq(v2e, True)))
            else {}
        )
        sub = (
            {}
            if al_num_eq(al_len(pset), 0)
            else xa_air_w13b_collect_unbox_sub(blks, 0, al_len(blks), pset, {})
        )
        nblks = xa_air_w13b_rw_blks(blks, 0, al_len(blks), pset, sub, v2e, v2m, abi_m, xa_air_fn_valtbl(fn), 0, None)
        nparams = (
            xa_air_w13b_rewrite_params(xa_air_fn_params(fn), 0, v2e, None)
            if ((not (v2e is None)) and (not al_eq(v2e, True)))
            else xa_air_fn_params(fn)
        )
        a0 = xa_air_fn_attrs(fn)
        a1 = (xa_air_w13b_add_flag(a0, "raw-f64-v2") if (not (v2e is None)) else (xa_air_w13b_drop_flag(a0, "raw-f64-v2", None) if al_truthy(xa_air_v_has_attr_p(a0, "raw-f64-v2")) else a0))
        a2 = (xa_air_w13b_add_flag(xa_air_w13b_add_flag(a1, "closed-world"), "raw-mv") if (not (rmve is None)) else (xa_air_w13b_drop_flag(a1, "raw-mv", None) if al_truthy(xa_air_v_has_attr_p(a1, "raw-mv")) else a1))
        fn1 = xa_air_mk_fn(
            nm,
            nparams,
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            nblks,
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            a2
        )
        fn2 = xa_air_opt_rebuild_fn(fn1, nblks)
        return xa_air_w13b_rw_fns(tail(funcs), v2m, rmvm, abi_m, cons(fn2, acc))

# Module-wide AIR-H W13-B promotion pass: promotes closed-world `>8 f64` (`raw-f64-v2`, Tier 1/Tier 2) and
# direct-only multi-value (`raw-mv`) functions, and attaches `(attr abi ...)` to every direct call targeting them.
def xa_air_w13b_promote_mod(funcs, data_kinds):
    if (funcs is None):
        return funcs
    else:
        fm = xa_air_sroa_fn_map(funcs, {})
        sc = xa_air_w13b_scan_mod(funcs, fm, [{}, {}, {}, {}])
        cl = xa_air_w13b_classify_fns(funcs, nth(0, sc), nth(1, sc), nth(3, sc), {}, {})
        v2m = head(cl)
        rmvm = xa_air_w13b_rmv_fix(tail(cl), nth(2, sc), al_wrap((al_len(tail(cl)) + 2)))
        if (al_num_eq(al_len(v2m), 0) and
            al_num_eq(al_len(rmvm), 0) and
            (not al_truthy(xa_air_w13b_any_tagged_p(funcs)))):
            return funcs
        else:
            abi_m = xa_air_w13b_build_abi_map(funcs, v2m, rmvm, {})
            return xa_air_w13b_rw_fns(funcs, v2m, rmvm, abi_m, None)

# Audit one runtime AIR function `fn` for B3 cold-sink eligibility from its actual AIR-L body:
# (1) returns `()` (noreturn error routine), (2) never stores any parameter (or alias) into heap memory via
# `l.store` / `l.store.wb`, (3) never returns a parameter via `ret`.
def xa_air_w13b_audit_sink_fn(fn):
    if (not (pairp(fn) and al_eq(head(fn), sym("air-fn")) and (xa_air_fn_rets(fn) is None))):
        return None
    else:
        pnames = xa_air_w13b_param_name_set(xa_air_fn_params(fn), {})
        blks = xa_air_fn_blocks(fn)
        return xa_air_w13b_audit_sink_blks(blks, 0, al_len(blks), pnames)

# Collect parameter names of `params` into a map.
def xa_air_w13b_param_name_set(params, acc):
    if (params is None):
        return acc
    else:
        return xa_air_w13b_param_name_set(tail(params), map_put(acc, str(xa_air_v_param_name(head(params))), True))

# Check all blocks of a candidate B3 sink AIR function: no heap store of a param/alias, no non-empty `ret`.
def xa_air_w13b_audit_sink_blks(blks, b, nb, pset):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = str(xa_air_term_op(tm))
        if (al_equal(top, "ret") and pairp(xa_air_term_args(tm))):
            return None
        elif (not al_truthy(xa_air_w13b_audit_sink_insts(insts, 0, al_len(insts), pset))):
            return None
        else:
            return xa_air_w13b_audit_sink_blks(blks, al_wrap((b + 1)), nb, pset)

# Check one block's instructions for heap stores of any variable in `pset` (propagating aliases).
def xa_air_w13b_audit_sink_insts(insts, i, n, pset):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        is_store = (al_equal(op, "l.store") or al_equal(op, "l.store.wb"))
        val_op = (
            nth(al_wrap((xa_list_len(args) - 1)), args)
            if (al_truthy(is_store) and pairp(args) and pairp(tail(args)) and pairp(tail(tail(args))))
            else None
        )
        bad_store = (
            al_bool((not (val_op is None))) and
            (
                al_eq(xa_air_v_op_tag(val_op), sym("var")) and
                al_bool((str(xa_air_v_op_arg1(val_op)) in pset))
            )
        )
        is_alias = (
            (al_equal(op, "l.bitcast") or (al_equal(op, "l.val.bits") or al_equal(op, "h.refine"))) and
            (
                pairp(args) and
                (
                    al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                    al_bool((str(xa_air_v_op_arg1(head(args))) in pset))
                )
            )
        )
        pset1 = (
            map_put(pset, str(xa_air_v_dst_name(head(dsts))), True)
            if (al_truthy(is_alias) and pairp(dsts))
            else pset
        )
        if al_truthy(bad_store):
            return None
        else:
            return xa_air_w13b_audit_sink_insts(insts, al_wrap((i + 1)), n, pset1)

# Audit every routine in `sinks` against its real AIR-L body in `rt-fm`, returning list of failing names.
def xa_air_w13b_audit_sink_list(sinks, rt_fm, errs):
    if (sinks is None):
        return errs
    else:
        s = head(sinks)
        fn = (rt_fm.get(s) if (s in rt_fm) else None)
        return xa_air_w13b_audit_sink_list(tail(sinks), rt_fm, (
            errs
            if ((not (fn is None)) and al_truthy(xa_air_w13b_audit_sink_fn(fn)))
            else cons(("b3-sink-air-audit-failed:" + s), errs)
        ))

# SSA variable name of operand `o`, or nil.
# local
def xa_air_vsum_var(o):
    if (pairp(o) and al_eq(xa_air_v_op_tag(o), sym("var"))):
        return xa_air_v_op_arg1(o)
    else:
        return None

# Integer immediate value of operand `o` (non-f64), or nil.
# local
def xa_air_vsum_imm(o):
    if (pairp(o) and
        al_eq(xa_air_v_op_tag(o), sym("imm-i")) and
        numberp(xa_air_v_op_arg1(o)) and
        (not f64p(xa_air_v_op_arg1(o)))):
        return xa_air_v_op_arg1(o)
    else:
        return None

# `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
# local
def xa_air_vsum_and_vk(ins):
    if (not al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.and")):
        return None
    else:
        as_ = xa_air_inst_args(ins)
        v0 = (xa_air_vsum_var(nth(0, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        v1 = (xa_air_vsum_var(nth(1, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        k0 = (xa_air_vsum_imm(nth(0, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        k1 = (xa_air_vsum_imm(nth(1, as_)) if al_num_eq(xa_list_len(as_), 2) else None)
        if ((not (v0 is None)) and (not (k1 is None))):
            return cons(v0, k1)
        elif ((not (v1 is None)) and (not (k0 is None))):
            return cons(v1, k0)
        else:
            return None

# Header subtag (`hdr & 248`) of a heap-object kind string, or -1 for tag-only/unknown kinds.
# local
def xa_air_licm_kind_subtag(k):
    if al_equal(k, "f64-vec"):
        return 56
    elif al_equal(k, "f32-vec"):
        return 88
    elif al_equal(k, "i64-vec"):
        return 136
    elif al_equal(k, "i32-vec"):
        return 184
    elif al_equal(k, "u8-vec"):
        return 248
    elif al_equal(k, "map"):
        return 168
    elif al_equal(k, "strbuf"):
        return 208
    else:
        return -1

# True when `c` tests `(l.eq (l.and (l.val.bits vn) 7) want-tag)` (or subtag `(l.load i64 vn' -5) & 248 == want-sub`).
# local
def xa_air_licm_guard_proves_p(c, vn, want_tag, want_sub, blocks, valtbl):
    site = (
        xa_air_opt_licm_site(nth(1, c), valtbl, blocks)
        if al_truthy(xa_air_opt_licm_var_p(c))
        else None
    )
    ins = (nth(1, site) if pairp(site) else None)
    as_ = (
        xa_air_inst_args(ins)
        if ((not (ins is None)) and al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.eq"))
        else None
    )
    want = (want_sub if (want_sub >= 0) else want_tag)
    x = (None if (not al_num_eq(xa_list_len(as_), 2)) else (nth(0, as_) if al_equal(xa_air_vsum_imm(nth(1, as_)), want) else (nth(1, as_) if al_equal(xa_air_vsum_imm(nth(0, as_)), want) else None)))
    asite = (
        xa_air_opt_licm_site(nth(1, x), valtbl, blocks)
        if al_truthy(xa_air_opt_licm_var_p(x))
        else None
    )
    ains = (nth(1, asite) if pairp(asite) else None)
    avk = (None if (ains is None) else xa_air_vsum_and_vk(ains))
    ssite = (
        xa_air_opt_licm_site(head(avk), valtbl, blocks)
        if ((not (avk is None)) and al_equal(tail(avk), (248 if (want_sub >= 0) else 7)))
        else None
    )
    sins = (nth(1, ssite) if pairp(ssite) else None)
    sop = ("" if (sins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(sins)))
    sas = (None if (sins is None) else xa_air_inst_args(sins))
    if (sins is None):
        return None
    elif (want_sub < 0):
        return (al_equal(sop, "l.val.bits") and al_equal(xa_air_vsum_var(head(sas)), vn))
    elif (al_equal(sop, "l.load") and
        al_num_eq(xa_list_len(sas), 3) and
        al_equal(xa_air_vsum_imm(nth(2, sas)), -5) and
        (not (xa_air_vsum_var(nth(1, sas)) is None))):
        lv = xa_air_vsum_var(nth(1, sas))
        rs = (None if al_equal(lv, vn) else xa_air_opt_licm_site(lv, valtbl, blocks))
        ri = (nth(1, rs) if pairp(rs) else None)
        return (
            al_equal(lv, vn) or
            (
                al_bool((not (ri is None))) and
                (
                    al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ri)), "h.refine") and
                    al_equal(xa_air_vsum_var(head(xa_air_inst_args(ri))), vn)
                )
            )
        )
    else:
        return None

# True when a strict dominator of block `b` proved tag/subtag fact `(want-tag, want-sub)` on `vn` along a sole-pred chain.
# local
def xa_air_licm_dom_guard_p(vn, want_tag: int, want_sub: int, b: int, blocks, blkidx, preds_m, idom, valtbl, n: int):
    p = (None if (idom is None) else idom.get(b))
    tm = (
        None
        if ((p is None) or al_num_eq(p, b) or (n <= 0))
        else xa_air_blk_term(al_vec_ref(blocks, p))
    )
    as_ = (None if (tm is None) else xa_air_term_args(tm))
    if (tm is None):
        return None
    elif (al_equal(xa_air_opt_licm_opstr(xa_air_term_op(tm)), "br") and
        al_num_eq(xa_list_len(as_), 3) and
        pairp(nth(1, as_)) and
        al_eq(head(nth(1, as_)), sym("blk-ref")) and
        al_equal(blkidx.get(nth(1, nth(1, as_))), b) and
        (not al_equal(blkidx.get(nth(1, nth(2, as_))), b)) and
        al_equal(preds_m.get(b), [p]) and
        al_truthy(xa_air_licm_guard_proves_p(nth(0, as_), vn, want_tag, want_sub, blocks, valtbl))):
        return True
    else:
        return xa_air_licm_dom_guard_p(vn, want_tag, want_sub, p, blocks, blkidx, preds_m, idom, valtbl, al_wrap((n - 1)))

# True when every fact in `need` is proven for preheader variable `vn` at `pre` by its own facts or a strict
# dominating tag/subtag guard (never uses the header-parameter `pre-jump` shortcut).
# local
def xa_air_opt_licm_facts_proved_at_pre_p(need, vn, pre, blocks, blkidx, preds_m, idom, valtbl):
    have = xa_air_opt_licm_facts_of(vn, valtbl)
    if al_truthy(xa_air_opt_licm_facts_sub_p(need, have)):
        return True
    elif ((idom is None) or (not numberp(pre))):
        return None
    else:
        return xa_air_licm_facts_dom_all_p(need, have, vn, pre, blocks, blkidx, preds_m, idom, valtbl)

# True when every fact in `need` holds for a loop-invariant header parameter's preheader value `vn` at `pre`.
def xa_air_opt_licm_facts_at_pre_p(need, vn, pre, blocks, blkidx, preds_m, idom, valtbl):
    if al_truthy(xa_air_opt_licm_facts_proved_at_pre_p(need, vn, pre, blocks, blkidx, preds_m, idom, valtbl)):
        return True
    elif ((not (idom is None)) and
        numberp(pre) and
        al_truthy(xa_air_opt_licm_pre_jump_p(pre, blocks)) and
        (not al_truthy(xa_air_opt_licm_tag_p(need, "len-of")))):
        return True
    else:
        return None

# Check each fact of `need` against `have` or a strict dominating guard above `pre`.
# local
def xa_air_licm_facts_dom_all_p(need, have, vn, pre: int, blocks, blkidx, preds_m, idom, valtbl):
    if (need is None):
        return True
    else:
        f = head(need)
        ok = (True if al_truthy(xa_air_opt_list_has_eq_p(have, f)) else (xa_air_licm_dom_guard_p(vn, 0, -1, pre, blocks, blkidx, preds_m, idom, valtbl, 32) if (al_equal(f, "fix") or al_equal(f, ["tag", 0])) else ((
            lambda k:
                (
                    xa_air_licm_dom_guard_p(vn, 2, -1, pre, blocks, blkidx, preds_m, idom, valtbl, 32)
                    if al_equal(k, "string")
                    else (
                        lambda st:
                            (
                                xa_air_licm_dom_guard_p(vn, -1, st, pre, blocks, blkidx, preds_m, idom, valtbl, 32)
                                if (st >= 0)
                                else None
                            )
                    )(xa_air_licm_kind_subtag(k))
                )
        )(nth(1, f)) if (pairp(f) and al_equal(head(f), "kind") and pairp(tail(f))) else None)))
        if al_truthy(ok):
            return xa_air_licm_facts_dom_all_p(tail(need), have, vn, pre, blocks, blkidx, preds_m, idom, valtbl)
        else:
            return None

# Proven container kind required by pure read-only vector-sum runtime callee `rtn`, else nil.
# local
def xa_air_vsum_rt_kind(rtn):
    if al_equal(rtn, "rt_b_i64_vec_sum"):
        return "i64-vec"
    elif al_equal(rtn, "rt_b_i32_vec_sum"):
        return "i32-vec"
    elif (al_equal(rtn, "rt_b_f64_vec_sum") or al_equal(rtn, "rt_b_f64_vec_sum_u")):
        return "f64-vec"
    elif al_equal(rtn, "rt_b_f32_vec_sum"):
        return "f32-vec"
    elif al_equal(rtn, "rt_b_u8_vec_sum"):
        return "u8-vec"
    else:
        return None

# True when instruction `ins` is a 1-arg pure vector-sum `call.rt` returning a single value.
# local
def xa_air_vsum_inst_p(ins):
    op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    ds = xa_air_inst_dsts(ins)
    return (
        (
            (
                (
                    (
                        al_bool((not (xa_air_vsum_rt_kind(xa_air_v_callee_name(as_)) is None)))
                        if al_truthy(xa_air_opt_licm_var_p(nth(1, as_)))
                        else None
                    )
                    if (tail(ds) is None)
                    else None
                )
                if pairp(ds)
                else None
            )
            if al_num_eq(xa_list_len(as_), 2)
            else None
        )
        if al_equal(op, "call.rt")
        else None
    )

# Cheap pre-screen: true when any block of `blocks[b..nb)` contains a pure vector-sum `call.rt`.
# local
def xa_air_vsum_any_p(blocks: list[Any], b: int, nb: int, i: int):
    if (b >= nb):
        return None
    elif (i >= al_len(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return xa_air_vsum_any_p(blocks, al_wrap((b + 1)), nb, 0)
    elif al_truthy(xa_air_vsum_inst_p(al_vec_ref(xa_air_blk_insts(al_vec_ref(blocks, b)), i))):
        return True
    else:
        return xa_air_vsum_any_p(blocks, b, nb, al_wrap((i + 1)))

# True when every instruction in `bids` is read-only (no store/alloc/barrier/write-call; allows `vsum` & `hash_seed`).
# local
def xa_air_vsum_ro_loop_p(bids, blocks: list[Any]):
    if (bids is None):
        return True
    else:
        blk = al_vec_ref(blocks, head(bids))
        is_ = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        ti = (None if (tm is None) else xa_air_op_info(xa_air_opt_licm_opstr(xa_air_term_op(tm))))
        return (
            (
                (
                    xa_air_vsum_ro_loop_p(tail(bids), blocks)
                    if al_truthy(xa_air_vsum_ro_insts_p(is_, 0, al_len(is_)))
                    else None
                )
                if al_num_eq(nth(4, ti), 0)
                else None
            )
            if (not (ti is None))
            else None
        )

# Instruction loop backing `xa-air-vsum-ro-loop-p`.
# local
def xa_air_vsum_ro_insts_p(is_: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(is_, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        info = xa_air_op_info(op)
        ok = (True if al_truthy(xa_air_vsum_inst_p(ins)) else (True if (al_equal(op, "call.rt") and
            al_equal(xa_air_v_callee_name(xa_air_inst_args(ins)), "rt_w1d_hash_seed")) else (None if ((info is None) or
            al_truthy(string_eq_at(op, 0, "call")) or
            (not al_num_eq((nth(5, info) & 1022), 0))) else al_bool(al_num_eq((nth(4, info) & 478), 0)))))
        if al_truthy(ok):
            return xa_air_vsum_ro_insts_p(is_, al_wrap((i + 1)), n)
        else:
            return None

# True when every instruction in `is[i..n)` is pure and non-trapping (effect mask 0).
# local
def xa_air_vsum_pure_insts_p(is_: list[Any], i: int, n: int):
    if (i >= n):
        return True
    elif al_truthy((
        lambda inf:
            (
                al_bool((not (inf is None))) and
                (al_bool(al_num_eq(nth(4, inf), 0)) and al_bool(al_num_eq(nth(5, inf), 0)))
            )
    )(xa_air_op_info(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(is_, i)))))):
        return xa_air_vsum_pure_insts_p(is_, al_wrap((i + 1)), n)
    else:
        return None

# First hoistable `vsum` instruction index in `is[i..n)` ahead of any effectful op, else -1.
# local
def xa_air_vsum_find_idx(is_: list[Any], i: int, n: int, ps, body, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl) -> int:
    if (i >= n):
        return -1
    else:
        ins = al_vec_ref(is_, i)
        inf = xa_air_op_info(xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
        if al_truthy(xa_air_vsum_inst_p(ins)):
            vn = nth(1, nth(1, xa_air_inst_args(ins)))
            knd = xa_air_vsum_rt_kind(xa_air_v_callee_name(xa_air_inst_args(ins)))
            mo = (ps.get(vn) if (vn in ps) else [sym("var"), vn])
            mv = (nth(1, mo) if al_truthy(xa_air_opt_licm_var_p(mo)) else None)
            db = (
                None
                if (mv is None)
                else (lambda s: (nth(0, s) if pairp(s) else None))(xa_air_opt_licm_site(mv, valtbl, blocks))
            )
            ok = (
                (
                    (
                        xa_air_opt_licm_facts_sub_p([["kind", knd]], xa_air_opt_licm_facts_of(mv, valtbl))
                        if (vn in ps)
                        else None
                    )
                    if (not (mv is None))
                    else None
                )
                if al_truthy(entry_p)
                else (
                    (
                        (
                            xa_air_opt_licm_facts_proved_at_pre_p([["kind", knd]], mv, pre, blocks, blkidx, preds_m, idom, valtbl)
                            if (not (db in body))
                            else None
                        )
                        if numberp(db)
                        else None
                    )
                    if (not (mv is None))
                    else None
                )
            )
            if al_truthy(ok):
                return i
            else:
                return -1
        elif ((not (inf is None)) and al_num_eq(nth(4, inf), 0) and al_num_eq(nth(5, inf), 0)):
            return xa_air_vsum_find_idx(is_, al_wrap((i + 1)), n, ps, body, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl)
        else:
            return -1

# Clone pure instructions `is[i..n)` with fresh names (`pfx`), updating substitution `sm`: `(rev-insts . sm)`.
# local
def xa_air_vsum_clone_insts(is_: list[Any], i: int, n: int, pfx, valtbl, sm, acc):
    if (i >= n):
        return cons(reverse(acc), sm)
    else:
        ins = xa_air_opt_subst_inst(al_vec_ref(is_, i), sm)
        ds = xa_air_inst_dsts(ins)
        d0 = (head(ds) if pairp(ds) else None)
        nn = (None if (d0 is None) else xa_air_opt_licm_fresh(nth(0, d0), pfx, 0, valtbl, sm))
        nins = (
            ins
            if (d0 is None)
            else xa_air_mk_inst(
                [[nn, nth(1, d0)]],
                xa_air_inst_op(ins),
                xa_air_inst_args(ins),
                xa_air_inst_facts(ins),
                xa_air_inst_src(ins),
                xa_air_inst_attrs(ins)
            )
        )
        return xa_air_vsum_clone_insts(is_, al_wrap((i + 1)), n, pfx, valtbl, (sm if (d0 is None) else map_put(sm, nth(0, d0), [sym("var"), nn])), cons(nins, acc))

# Parameter substitution map binding header `params` to `eargs`.
# local
def xa_air_vsum_bind_map(params, eargs, sm):
    if ((params is None) or (eargs is None)):
        return sm
    else:
        return xa_air_vsum_bind_map(tail(params), tail(eargs), map_put(sm, nth(0, head(params)), head(eargs)))

# Rewrite terminator `tm` replacing target block name `old-nm` with `(blk-ref new-nm nil)`.
# local
def xa_air_vsum_retarget_term(tm, old_nm, new_nm):
    return xa_air_mk_term(
        xa_air_term_op(tm),
        xa_air_vsum_retarget_ops(xa_air_term_args(tm), old_nm, new_nm, None),
        xa_air_term_src(tm),
        xa_air_term_attrs(tm)
    )

# Operand list helper for `xa-air-vsum-retarget-term` (retargets both direct `blk-ref` and `sw-arm` targets).
# local
def xa_air_vsum_retarget_ops(ops, old_nm, new_nm, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        o2 = ([sym("blk-ref"), new_nm, None] if (pairp(o) and al_eq(head(o), sym("blk-ref")) and al_equal(nth(1, o), old_nm)) else ([sym("sw-arm"), nth(1, o), [sym("blk-ref"), new_nm, None]] if (pairp(o) and
            al_eq(head(o), sym("sw-arm")) and
            pairp(nth(2, o)) and
            al_eq(head(nth(2, o)), sym("blk-ref")) and
            al_equal(nth(1, nth(2, o)), old_nm)) else o))
        return xa_air_vsum_retarget_ops(tail(ops), old_nm, new_nm, cons(o2, acc))

# Attempt zero-speculation guarded preheader hoisting of one pure `*_vec_sum` call in natural loop `h`.
# local
def xa_air_vsum_try_loop(fn, h, hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl):
    body = xa_air_opt_licm_body_wl(hm.get(h), map_put({}, h, True), preds_m, rn)
    bids = xa_air_opt_licm_body_order(rpo, body, None)
    outs = xa_air_opt_licm_outside_preds(preds_m.get(h), body, None)
    entry_p = (al_bool(al_num_eq(h, 0)) and al_bool((outs is None)))
    pre = (sym("entry") if al_truthy(entry_p) else (head(outs) if ((not al_num_eq(h, 0)) and pairp(outs) and (tail(outs) is None)) else None))
    hblk = al_vec_ref(blocks, h)
    hnm = xa_air_blk_name(hblk)
    htm = xa_air_blk_term(hblk)
    htas = (None if (htm is None) else xa_air_term_args(htm))
    pre_args = (xa_air_opt_licm_edge_args([pre], blocks, hnm, None) if numberp(pre) else None)
    br_ok = (
        (
            (
                (
                    (
                        (
                            (
                                xa_air_vsum_ro_loop_p(bids, blocks)
                                if al_truthy(xa_air_vsum_pure_insts_p(xa_air_blk_insts(hblk), 0, al_len(xa_air_blk_insts(hblk))))
                                else None
                            )
                            if (nth(2, nth(2, htas)) is None)
                            else None
                        )
                        if (nth(2, nth(1, htas)) is None)
                        else None
                    )
                    if al_num_eq(xa_list_len(htas), 3)
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_term_op(htm)), "br")
                else None
            )
            if (not (htm is None))
            else None
        )
        if al_truthy((
            entry_p
            if al_truthy(entry_p)
            else (numberp(pre) and al_bool(al_num_eq(xa_list_len(pre_args), 1)))
        ))
        else None
    )
    t1 = (blkidx.get(nth(1, nth(1, htas))) if al_truthy(br_ok) else None)
    t2 = (blkidx.get(nth(1, nth(2, htas))) if al_truthy(br_ok) else None)
    t1_exit = (numberp(t1) and (al_bool((not (t1 in body))) and (numberp(t2) and al_bool((t2 in body)))))
    t2_exit = (numberp(t2) and (al_bool((not (t2 in body))) and (numberp(t1) and al_bool((t1 in body)))))
    eid = (t1 if al_truthy(t1_exit) else (t2 if al_truthy(t2_exit) else None))
    bid = (t2 if al_truthy(t1_exit) else (t1 if al_truthy(t2_exit) else None))
    if ((eid is None) or
        (bid is None) or
        (not al_equal(preds_m.get(bid), [h])) or
        pairp(xa_air_blk_params(al_vec_ref(blocks, bid))) or
        pairp(xa_air_blk_params(al_vec_ref(blocks, eid)))):
        return None
    else:
        eblk = al_vec_ref(blocks, eid)
        etm = xa_air_blk_term(eblk)
        eop = ("" if (etm is None) else xa_air_opt_licm_opstr(xa_air_term_op(etm)))
        bblk = al_vec_ref(blocks, bid)
        bis = xa_air_blk_insts(bblk)
        ps = xa_air_opt_licm_inv_params(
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
            {}
        )
        exit_ok = (
            al_equal(eop, "ret") or
            (
                al_equal(eop, "jump") and
                al_bool(al_num_eq(al_len(xa_air_opt_loop_out_uses(
                    blocks,
                    0,
                    al_len(blocks),
                    map_put(body, eid, True),
                    xa_air_opt_loop_defs([h, eid], blocks, {}),
                    {}
                )), 0))
            )
        )
        vidx = (
            xa_air_vsum_find_idx(bis, 0, al_len(bis), ps, body, entry_p, pre, blocks, blkidx, preds_m, idom, valtbl)
            if (al_truthy(exit_ok) and
                (al_len(xa_air_blk_insts(eblk)) <= 4) and
                al_truthy(xa_air_vsum_pure_insts_p(xa_air_blk_insts(eblk), 0, al_len(xa_air_blk_insts(eblk)))))
            else -1
        )
        if (vidx < 0):
            return None
        else:
            vins = al_vec_ref(bis, vidx)
            rdst = nth(0, head(xa_air_inst_dsts(vins)))
            vn = nth(1, nth(1, xa_air_inst_args(vins)))
            vpre = (ps.get(vn) if (vn in ps) else [sym("var"), vn])
            if (al_len(xa_air_opt_loop_out_uses(blocks, 0, al_len(blocks), body, map_put({}, rdst, True), {})) > 0):
                return None
            elif al_truthy(entry_p):
                return xa_air_opt_licm_vsum_fn(xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_list_to_vec(
                        xa_air_opt_licm_entry_pre(
                            xa_air_opt_licm_vec_to_list(blocks, al_wrap((al_len(blocks) - 1)), None),
                            None,
                            blkidx,
                            valtbl
                        )
                    )
                ))
            else:
                pg_nm = xa_air_opt_licm_fresh_blk("vsum_g", 0, blkidx)
                pe_nm = xa_air_opt_licm_fresh_blk("vsum_e", 0, map_put(blkidx, pg_nm, -1))
                ph_nm = xa_air_opt_licm_fresh_blk("vsum_h", 0, map_put(map_put(blkidx, pg_nm, -1), pe_nm, -1))
                sm0 = xa_air_vsum_bind_map(xa_air_blk_params(hblk), head(pre_args), {})
                ch = xa_air_vsum_clone_insts(xa_air_blk_insts(hblk), 0, al_len(xa_air_blk_insts(hblk)), "_vg", valtbl, sm0, None)
                ce = xa_air_vsum_clone_insts(xa_air_blk_insts(eblk), 0, al_len(xa_air_blk_insts(eblk)), "_ve", valtbl, tail(ch), None)
                cg = xa_air_opt_subst_op(nth(0, htas), tail(ch))
                pg_blk = xa_air_mk_blk(
                    -1,
                    pg_nm,
                    None,
                    xa_air_list_to_vec(head(ch)),
                    xa_air_mk_term(
                        "br",
                        [
                            cg,
                            [sym("blk-ref"), (pe_nm if al_truthy(t1_exit) else ph_nm), None],
                            [sym("blk-ref"), (ph_nm if al_truthy(t1_exit) else pe_nm), None]
                        ],
                        None,
                        None
                    ),
                    None
                )
                pe_blk = xa_air_mk_blk(
                    -1,
                    pe_nm,
                    None,
                    xa_air_list_to_vec(head(ce)),
                    xa_air_opt_subst_term(etm, tail(ce)),
                    None
                )
                hvins = xa_air_mk_inst(
                    xa_air_inst_dsts(vins),
                    "call.rt",
                    [nth(0, xa_air_inst_args(vins)), vpre],
                    xa_air_inst_facts(vins),
                    xa_air_inst_src(vins),
                    xa_air_inst_attrs(vins)
                )
                ph_blk = xa_air_mk_blk(
                    -1,
                    ph_nm,
                    None,
                    xa_air_list_to_vec([hvins]),
                    xa_air_mk_term("jump", [[sym("blk-ref"), hnm, head(pre_args)]], None, None),
                    None
                )
                pblk = al_vec_ref(blocks, pre)
                pblk2 = xa_air_mk_blk(
                    xa_air_blk_id(pblk),
                    xa_air_blk_name(pblk),
                    xa_air_blk_params(pblk),
                    xa_air_blk_insts(pblk),
                    xa_air_vsum_retarget_term(xa_air_blk_term(pblk), hnm, pg_nm),
                    xa_air_blk_attrs(pblk)
                )
                bblk2 = xa_air_mk_blk(
                    xa_air_blk_id(bblk),
                    xa_air_blk_name(bblk),
                    None,
                    xa_air_opt_licm_drop_insts(bis, 0, al_len(bis), map_put({}, rdst, True), None, None),
                    xa_air_blk_term(bblk),
                    xa_air_blk_attrs(bblk)
                )
                rm = map_put(map_put({}, pre, pblk2), bid, bblk2)
                return xa_air_opt_rebuild_fn(
                    fn,
                    xa_air_list_to_vec(xa_air_opt_loop_blk_list(blocks, 0, al_len(blocks), rm, [pg_blk, pe_blk, ph_blk], None))
                )

# Hoist pure loop-invariant `*_vec_sum` calls out of read-only counted loops via zero-speculation guarded preheaders.
def xa_air_opt_licm_vsum_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    blkidx = xa_air_fn_blkidx(fn)
    if ((nb <= 2) or
        (blkidx is None) or
        (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        (not al_truthy(xa_air_vsum_any_p(blocks, 0, nb, 0)))):
        return fn
    else:
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, {})
        if al_num_eq(al_len(hm), 0):
            return fn
        else:
            return xa_air_vsum_try_hdrs(xa_air_opt_licm_headers(rpo, hm, None), fn, hm, preds_m, xa_air_opt_build_rpo_num(rpo, 0, {}), rpo, idom, blocks, blkidx, xa_air_fn_valtbl(fn))

# Try each natural loop header for `xa-air-opt-licm-vsum-fn`, returning after the first hoist (or original `fn`).
# local
def xa_air_vsum_try_hdrs(hdrs, fn, hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl):
    if (hdrs is None):
        return fn
    else:
        r = xa_air_vsum_try_loop(fn, head(hdrs), hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl)
        if (not (r is None)):
            return r
        else:
            return xa_air_vsum_try_hdrs(tail(hdrs), fn, hm, preds_m, rn, rpo, idom, blocks, blkidx, valtbl)

# True when `vname` is passed on `lp`'s preheader edge into a header param whose facts prove packed-vector (`off=3`)
# or string (`off=6`).
# local
def xa_air_opt_loop_pre_kind_p(vname, off: int, hps, pas, valtbl):
    if ((hps is None) or (pas is None)):
        return None
    elif (al_equal(head(pas), [sym("var"), vname]) and
        al_truthy((
            lambda f:
                (xa_air_opt_licm_pvec_kind_p(f) if al_num_eq(off, 3) else xa_air_opt_loop_kind_p(f, "string"))
        )(xa_air_opt_licm_facts_of(nth(0, head(hps)), valtbl)))):
        return True
    else:
        return xa_air_opt_loop_pre_kind_p(vname, off, tail(hps), tail(pas), valtbl)

# True when a strict dominator of block `db` proves any packed-vector subtag (56/88/136/184/248) on `vname`.
# local
def xa_air_licm_dom_pvec_p(vname, db: int, blocks, blkidx, preds_m, idom, valtbl):
    return al_or(
        xa_air_licm_dom_guard_p(vname, -1, 248, db, blocks, blkidx, preds_m, idom, valtbl, 32),
        lambda: al_or(
            xa_air_licm_dom_guard_p(vname, -1, 136, db, blocks, blkidx, preds_m, idom, valtbl, 32),
            lambda: al_or(
                xa_air_licm_dom_guard_p(vname, -1, 56, db, blocks, blkidx, preds_m, idom, valtbl, 32),
                lambda: al_or(
                    xa_air_licm_dom_guard_p(vname, -1, 184, db, blocks, blkidx, preds_m, idom, valtbl, 32),
                    lambda: xa_air_licm_dom_guard_p(vname, -1, 88, db, blocks, blkidx, preds_m, idom, valtbl, 32)
                )
            )
        )
    )

# True when `(l.load (type i64) V (i off))` defining `vn` reads a packed-vector (`off=3`) or string (`off=6`) length
# hoisted out of `lp` onto a preheader value whose kind is proved by a dominating guard or `lp`'s header param facts.
def xa_air_opt_loop_hoisted_len_p(vn, op, args, lp, fx):
    if (not (al_equal(op, "l.load") and
        al_num_eq(xa_list_len(args), 3) and
        pairp(nth(0, args)) and
        al_eq(head(nth(0, args)), sym("imm-type")) and
        al_equal(str(nth(1, nth(0, args))), "i64") and
        al_truthy(xa_air_opt_licm_var_p(nth(1, args))))):
        return None
    else:
        off = xa_air_opt_loop_imm(nth(2, args))
        vname = nth(1, nth(1, args))
        db = xa_air_opt_loop_dblk(vn, fx)
        if (not (numberp(db) and (al_equal(off, 3) or al_equal(off, 6)))):
            return None
        else:
            blocks = fx[0]
            blkidx = fx[1]
            valtbl = fx[2]
            preds_m = fx[3]
            idom = fx[5]
            hps = xa_air_blk_params(al_vec_ref(blocks, lp[0]))
            pas = lp[7]
            return al_or(
                (xa_air_opt_loop_pre_kind_p(vname, off, hps, pas, valtbl) if pairp(pas) else None),
                lambda: (
                    xa_air_licm_dom_pvec_p(vname, db, blocks, blkidx, preds_m, idom, valtbl)
                    if al_equal(off, 3)
                    else xa_air_licm_dom_guard_p(vname, 2, -1, db, blocks, blkidx, preds_m, idom, valtbl, 32)
                )
            )

# Collect reverse CFG adjacency `preds-m` (`tid -> list of pred bids`).
# local
def xa_air_r2u_add_preds(ops, b: int, blkidx, pm):
    if (ops is None):
        return pm
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("blk-ref")):
            tid = blkidx.get(xa_air_v_op_arg1(a))
            return xa_air_r2u_add_preds(tail(ops), b, blkidx, (pm if (tid is None) else map_put(pm, tid, cons(b, pm.get(tid)))))
        elif al_eq(tg, sym("sw-arm")):
            br = xa_air_v_op_arg2(a)
            tid = (blkidx.get(xa_air_v_op_arg1(br)) if al_eq(xa_air_v_op_tag(br), sym("blk-ref")) else None)
            return xa_air_r2u_add_preds(tail(ops), b, blkidx, (pm if (tid is None) else map_put(pm, tid, cons(b, pm.get(tid)))))
        else:
            return xa_air_r2u_add_preds(tail(ops), b, blkidx, pm)

def xa_air_r2u_preds(blocks: list[Any], b: int, nb: int, blkidx, pm):
    if (b >= nb):
        return pm
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_r2u_preds(blocks, al_wrap((b + 1)), nb, blkidx, (pm if (tm is None) else xa_air_r2u_add_preds(xa_air_term_args(tm), b, blkidx, pm)))

# Backward BFS from `wl` (latches) stopping at `hbid` to collect natural loop body `lset`.
def xa_air_r2u_bfs(wl, hbid: int, preds_m, idom, nb: int, lset):
    if (wl is None):
        return lset
    else:
        x = head(wl)
        if (al_num_eq(x, hbid) or (x in lset)):
            return xa_air_r2u_bfs(tail(wl), hbid, preds_m, idom, nb, lset)
        elif (not al_truthy(xa_air_r1_dom_p(hbid, x, idom, nb))):
            return None
        else:
            return xa_air_r2u_bfs(xa_rev_prepend(preds_m.get(x), tail(wl)), hbid, preds_m, idom, nb, map_put(lset, x, True))

# Verify loop body `lset` blocks are clean (`nogc`, no handlers/regions/switches/inst-tgts), count insts & nested headers.
# local
def xa_air_r2u_body_ok_insts(insts: list[Any], i: int, n: int, cold_trap_p, defset):
    if (i >= n):
        return defset
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        if (al_equal(op, "l.alloc") or
            al_equal(op, "l.alloc.clo") or
            al_equal(op, "call.ind") or
            (al_equal(op, "call.rt") and (not al_truthy(cold_trap_p))) or
            al_equal(op, "h.case") or
            al_equal(op, "h.arena.enter") or
            al_equal(op, "h.arena.exit") or
            al_equal(op, "h.catch.enter") or
            al_equal(op, "h.catch.exit")):
            return None
        else:
            return xa_air_r2u_body_ok_insts(insts, al_wrap((i + 1)), n, cold_trap_p, xa_air_opt_loop_dset(xa_air_inst_dsts(ins), defset))

# Include dominated non-loop `ret`/`trap`/`unreachable` leaf exit blocks (whose preds are all in `lset` and not header-exit `hexit`) in `lset`.
def xa_air_r2u_add_exits(blocks: list[Any], b: int, nb: int, hbid: int, hexit: int, preds_m, idom, lset):
    if (b >= nb):
        return lset
    elif ((b in lset) or al_num_eq(b, hexit) or (not al_truthy(xa_air_r1_dom_p(hbid, b, idom, nb)))):
        return xa_air_r2u_add_exits(blocks, al_wrap((b + 1)), nb, hbid, hexit, preds_m, idom, lset)
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ps = preds_m.get(b)
        ok = (
            pairp(ps) and
            (
                al_bool((not al_truthy(xa_air_r2u_has_ext_p(ps, lset)))) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")))) and
                    (
                        al_bool((al_len(xa_air_blk_insts(blk)) <= 6)) and
                        (al_equal(top, "ret") or (al_equal(top, "trap") or al_equal(top, "unreachable")))
                    )
                )
            )
        )
        return xa_air_r2u_add_exits(blocks, al_wrap((b + 1)), nb, hbid, hexit, preds_m, idom, (map_put(lset, b, True) if al_truthy(ok) else lset))

def xa_air_r2u_check_body(bids, hbid: int, blocks, preds_m, lset, inst_tgts, nins: int, ninner: int, defset):
    if (bids is None):
        return [nins, ninner, defset]
    else:
        b = head(bids)
        blk = al_vec_ref(blocks, b)
        at = xa_air_blk_attrs(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ps_in = (None if al_num_eq(b, hbid) else preds_m.get(b))
        ext_in = xa_air_r2u_has_ext_p(ps_in, lset)
        cold_trap_p = (al_equal(top, "trap") or al_equal(top, "unreachable"))
        if (al_truthy(ext_in) or
            al_truthy(xa_air_v_has_attr_p(at, "handler")) or
            (str(xa_air_blk_name(blk)) in inst_tgts) or
            al_equal(top, "switch") or
            al_equal(top, "tailcall.ind") or
            al_equal(top, "tailcall.rt")):
            return None
        else:
            iv = xa_air_blk_insts(blk)
            ni = al_len(iv)
            ds1 = xa_air_r2u_body_ok_insts(iv, 0, ni, cold_trap_p, xa_air_opt_loop_dset(xa_air_blk_params(blk), defset))
            if (ds1 is None):
                return None
            else:
                return xa_air_r2u_check_body(tail(bids), hbid, blocks, preds_m, lset, inst_tgts, al_wrap((nins + ni)), (
                    al_wrap((ninner + 1))
                    if ((not al_num_eq(b, hbid)) and al_truthy(xa_air_v_has_attr_p(at, "loop-header")))
                    else ninner
                ), ds1)

# local
def xa_air_r2u_has_ext_p(ps, lset):
    if (ps is None):
        return None
    elif (not (head(ps) in lset)):
        return True
    else:
        return xa_air_r2u_has_ext_p(tail(ps), lset)

# True when no block outside `lset` uses any SSA variable in `defset`.
# local
def xa_air_r2u_no_esc_bargs(ops, defset):
    if (ops is None):
        return True
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("var")) and (xa_air_v_op_arg1(head(ops)) in defset)):
        return None
    else:
        return xa_air_r2u_no_esc_bargs(tail(ops), defset)

def xa_air_r2u_no_esc_ops(ops, defset):
    if (ops is None):
        return True
    else:
        a = head(ops)
        tg = xa_air_v_op_tag(a)
        if al_eq(tg, sym("var")):
            if (xa_air_v_op_arg1(a) in defset):
                return None
            else:
                return xa_air_r2u_no_esc_ops(tail(ops), defset)
        elif al_eq(tg, sym("blk-ref")):
            if al_truthy(xa_air_r2u_no_esc_bargs(xa_air_v_op_arg2(a), defset)):
                return xa_air_r2u_no_esc_ops(tail(ops), defset)
            else:
                return None
        elif al_eq(tg, sym("sw-arm")):
            br = xa_air_v_op_arg2(a)
            if (al_eq(xa_air_v_op_tag(br), sym("blk-ref")) and
                (not al_truthy(xa_air_r2u_no_esc_bargs(xa_air_v_op_arg2(br), defset)))):
                return None
            else:
                return xa_air_r2u_no_esc_ops(tail(ops), defset)
        else:
            return xa_air_r2u_no_esc_ops(tail(ops), defset)

# local
def xa_air_r2u_no_esc_insts(insts: list[Any], i: int, n: int, defset):
    if (i >= n):
        return True
    elif (not al_truthy(xa_air_r2u_no_esc_ops(xa_air_inst_args(al_vec_ref(insts, i)), defset))):
        return None
    else:
        return xa_air_r2u_no_esc_insts(insts, al_wrap((i + 1)), n, defset)

def xa_air_r2u_no_esc(blocks: list[Any], b: int, nb: int, lset, defset):
    if (b >= nb):
        return True
    elif (b in lset):
        return xa_air_r2u_no_esc(blocks, al_wrap((b + 1)), nb, lset, defset)
    else:
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if (al_truthy(xa_air_r2u_no_esc_insts(iv, 0, al_len(iv), defset)) and
            ((tm is None) or al_truthy(xa_air_r2u_no_esc_ops(xa_air_term_args(tm), defset)))):
            return xa_air_r2u_no_esc(blocks, al_wrap((b + 1)), nb, lset, defset)
        else:
            return None

# Resolve constant initial `i64` (raw) or tagged `val` (`* 8`) value for `opnd`, returning `(cons is-val val-bits)` or nil.
# local
def xa_air_r2u_init_const(opnd, is_val, def_m, vt):
    if ((not al_truthy(is_val)) and
        al_eq(xa_air_v_op_tag(opnd), sym("imm-i")) and
        al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(opnd))) and
        (xa_air_v_op_arg1(opnd) >= -1000000000000) and
        (xa_air_v_op_arg1(opnd) <= 1000000000000)):
        return cons(None, xa_air_v_op_arg1(opnd))
    elif ((not al_truthy(is_val)) and al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        ins = def_m.get(xa_air_v_op_arg1(opnd))
        if ((not (ins is None)) and
            al_equal(str(xa_air_inst_op(ins)), "l.sar") and
            al_num_eq(xa_list_len(xa_air_inst_args(ins)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ins))), sym("imm-i")) and
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ins))), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))))) and
            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))) >= -1000000000000) and
            (xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))) <= 1000000000000) and
            al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(ins))), 3)):
            return cons(None, (xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins))) >> 3))
        else:
            return None
    elif (al_truthy(is_val) and al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        vn = xa_air_v_op_arg1(opnd)
        ins = def_m.get(vn)
        fs = xa_air_v_val_facts(vn, vt)
        rg = (xa_air_opt_bw_range_fact(fs) if al_truthy(xa_air_opt_tags_has_p(fs, "fix")) else None)
        if ((not (ins is None)) and
            al_equal(str(xa_air_inst_op(ins)), "h.const") and
            pairp(xa_air_inst_args(ins)) and
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(xa_air_inst_args(ins))))) and
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) >= -100000000000) and
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) <= 100000000000)):
            return cons(True, (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) * 8))
        elif ((not (ins is None)) and
            al_equal(str(xa_air_inst_op(ins)), "l.fix.word") and
            pairp(xa_air_inst_args(ins)) and
            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins))), sym("imm-i")) and
            al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(head(xa_air_inst_args(ins))))) and
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) >= -1000000000000) and
            (xa_air_v_op_arg1(head(xa_air_inst_args(ins))) <= 1000000000000)):
            return cons(True, xa_air_v_op_arg1(head(xa_air_inst_args(ins))))
        elif ((not (rg is None)) and
            al_equal(head(rg), tail(rg)) and
            al_truthy(xa_air_s3_fixnum_p(head(rg))) and
            (head(rg) >= -1000000000) and
            (head(rg) <= 1000000000)):
            return cons(sym("range"), (head(rg) * 8))
        else:
            return None
    else:
        return None

# Match step `arg = iv-bits + K` (raw, wrapped in `l.fix.word`, or `(l.sar (l.add/l.sub (l.shl iv-bits 3) 8*K) 3)`).
# local
def xa_air_r2u_step_of(arg, is_val, iv_bits, def_m):
    if (not al_eq(xa_air_v_op_tag(arg), sym("var"))):
        return None
    else:
        v0 = xa_air_v_op_arg1(arg)
        ins0 = def_m.get(v0)
        v1 = (
            xa_air_v_op_arg1(head(xa_air_inst_args(ins0)))
            if (al_truthy(is_val) and
                (not (ins0 is None)) and
                al_equal(str(xa_air_inst_op(ins0)), "l.fix.word") and
                pairp(xa_air_inst_args(ins0)) and
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(ins0))), sym("var")))
            else (None if al_truthy(is_val) else v0)
        )
        ins1 = (None if (v1 is None) else def_m.get(v1))
        if (ins1 is None):
            return None
        elif (al_equal(str(xa_air_inst_op(ins1)), "l.add") or al_equal(str(xa_air_inst_op(ins1)), "l.sub")):
            as_ = xa_air_inst_args(ins1)
            is_sub = al_equal(str(xa_air_inst_op(ins1)), "l.sub")
            if (al_num_eq(xa_list_len(as_), 2) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(0, as_)), iv_bits) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, as_))))):
                k = xa_air_v_op_arg1(nth(1, as_))
                if al_truthy(is_sub):
                    return al_wrap((0 - k))
                else:
                    return k
            else:
                return None
        elif ((not al_truthy(is_val)) and
            al_equal(str(xa_air_inst_op(ins1)), "l.sar") and
            al_num_eq(xa_list_len(xa_air_inst_args(ins1)), 2) and
            al_eq(xa_air_v_op_tag(nth(0, xa_air_inst_args(ins1))), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, xa_air_inst_args(ins1))), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, xa_air_inst_args(ins1))), 3)):
            a0 = def_m.get(xa_air_v_op_arg1(nth(0, xa_air_inst_args(ins1))))
            aop = ("" if (a0 is None) else str(xa_air_inst_op(a0)))
            aas = (None if (a0 is None) else xa_air_inst_args(a0))
            if ((al_equal(aop, "l.add") or al_equal(aop, "l.sub")) and
                al_num_eq(xa_list_len(aas), 2) and
                al_eq(xa_air_v_op_tag(nth(0, aas)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, aas)), sym("imm-i")) and
                al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, aas)))) and
                al_num_eq((xa_air_v_op_arg1(nth(1, aas)) & 7), 0)):
                sh = def_m.get(xa_air_v_op_arg1(nth(0, aas)))
                shas = (
                    xa_air_inst_args(sh)
                    if ((not (sh is None)) and al_equal(str(xa_air_inst_op(sh)), "l.shl"))
                    else None
                )
                if (al_num_eq(xa_list_len(shas), 2) and
                    al_eq(xa_air_v_op_tag(nth(0, shas)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, shas)), iv_bits) and
                    al_eq(xa_air_v_op_tag(nth(1, shas)), sym("imm-i")) and
                    al_equal(xa_air_v_op_arg1(nth(1, shas)), 3)):
                    k = (xa_air_v_op_arg1(nth(1, aas)) >> 3)
                    if al_equal(aop, "l.sub"):
                        return al_wrap((0 - k))
                    else:
                        return k
                else:
                    return None
            else:
                return None
        else:
            return None

# Verify every back-edge to `hname` passes the exact same constant step `K != 0` at param `pos`.
# local
def xa_air_r2u_all_steps(eds, pre_bid: int, is_val, iv_bits, def_m, stp):
    if (eds is None):
        return stp
    else:
        eb = head(head(eds))
        ea = tail(head(eds))
        if al_num_eq(eb, pre_bid):
            return xa_air_r2u_all_steps(tail(eds), pre_bid, is_val, iv_bits, def_m, stp)
        else:
            k = xa_air_r2u_step_of(ea, is_val, iv_bits, def_m)
            if ((k is None) or al_num_eq(k, 0)):
                return None
            elif (stp is None):
                return xa_air_r2u_all_steps(tail(eds), pre_bid, is_val, iv_bits, def_m, k)
            elif al_num_eq(k, stp):
                return xa_air_r2u_all_steps(tail(eds), pre_bid, is_val, iv_bits, def_m, stp)
            else:
                return None

# Evaluate exact trip count `T` (`2 <= T <= max-t`) by direct bounded simulation (100% immune to off-by-one/overflow).
# local
def xa_air_r2u_sim_trip(cur: int, step: int, op, lim: int, exit_on_true, k: int, max_t: int) -> int:
    cmp = (al_bool((cur >= lim)) if al_equal(op, "l.ge") else (al_bool((cur > lim)) if al_equal(op, "l.gt") else (al_bool((cur <= lim)) if al_equal(op, "l.le") else (al_bool((cur < lim)) if al_equal(op, "l.lt") else None))))
    exits = (cmp if al_truthy(exit_on_true) else al_bool((not al_truthy(cmp))))
    if al_truthy(exits):
        if (k >= 1):
            return k
        else:
            return -1
    elif (k >= max_t):
        return -1
    elif ((cur < -1000000000000) or
        (cur > 1000000000000) or
        (step < -1000000000000) or
        (step > 1000000000000)):
        return -1
    else:
        return xa_air_r2u_sim_trip((cur + step), step, op, lim, exit_on_true, al_wrap((k + 1)), max_t)

def xa_air_r2u_part_preds(ps, hbid: int, idom, nb: int, exts, lats):
    if (ps is None):
        return cons(exts, lats)
    else:
        p = head(ps)
        if al_truthy(xa_air_r1_dom_p(hbid, p, idom, nb)):
            return xa_air_r2u_part_preds(tail(ps), hbid, idom, nb, exts, cons(p, lats))
        else:
            return xa_air_r2u_part_preds(tail(ps), hbid, idom, nb, cons(p, exts), lats)

def xa_air_r2u_match_iv(fn, blocks, hbid: int, pre_bid: int, lbids, lset, defset, max_t: int, def_m, vt):
    hblk = al_vec_ref(blocks, hbid)
    hname = str(xa_air_blk_name(hblk))
    htm = xa_air_blk_term(hblk)
    htas = (None if (htm is None) else xa_air_term_args(htm))
    blkidx = xa_air_fn_blkidx(fn)
    if ((htm is None) or
        (not al_equal(str(xa_air_term_op(htm)), "br")) or
        (xa_list_len(htas) < 3) or
        (not al_eq(xa_air_v_op_tag(nth(0, htas)), sym("var"))) or
        (not al_eq(xa_air_v_op_tag(nth(1, htas)), sym("blk-ref"))) or
        (not al_eq(xa_air_v_op_tag(nth(2, htas)), sym("blk-ref")))):
        return None
    else:
        tbid = blkidx.get(xa_air_v_op_arg1(nth(1, htas)))
        fbid = blkidx.get(xa_air_v_op_arg1(nth(2, htas)))
        t_in = (al_bool((not (tbid is None))) and al_bool((tbid in lset)))
        f_in = (al_bool((not (fbid is None))) and al_bool((fbid in lset)))
        cins = def_m.get(xa_air_v_op_arg1(nth(0, htas)))
        cop = ("" if (cins is None) else str(xa_air_inst_op(cins)))
        cas = (None if (cins is None) else xa_air_inst_args(cins))
        if (al_eq(t_in, f_in) or
            (not (al_equal(cop, "l.ge") or
                al_equal(cop, "l.gt") or
                al_equal(cop, "l.le") or
                al_equal(cop, "l.lt"))) or
            (not al_num_eq(xa_list_len(cas), 2)) or
            (not al_eq(xa_air_v_op_tag(nth(0, cas)), sym("var"))) or
            (not al_eq(xa_air_v_op_tag(nth(1, cas)), sym("imm-i"))) or
            (not al_truthy(xa_air_s3_fixnum_p(xa_air_v_op_arg1(nth(1, cas)))))):
            return None
        else:
            iv_bits = xa_air_v_op_arg1(nth(0, cas))
            lim = xa_air_v_op_arg1(nth(1, cas))
            exit_on_true = al_bool((not al_truthy(t_in)))
            hps = xa_air_blk_params(hblk)
            pos_iv = xa_air_r2u_find_iv_param(hps, 0, iv_bits, xa_air_blk_insts(hblk))
            if (pos_iv is None):
                return None
            else:
                pos = head(pos_iv)
                is_val = tail(pos_iv)
                eds = xa_air_uiv_in_edges(blocks, 0, al_len(blocks), hname, pos, None)
                p_op = xa_air_r2u_edge_for(eds, pre_bid)
                ic = (None if (p_op is None) else xa_air_r2u_init_const(p_op, is_val, def_m, vt))
                stp = (None if (ic is None) else xa_air_r2u_all_steps(eds, pre_bid, is_val, iv_bits, def_m, None))
                trip = (-1 if (stp is None) else xa_air_r2u_sim_trip(tail(ic), stp, cop, lim, exit_on_true, 0, max_t))
                if (trip < 1):
                    return None
                else:
                    return xa_air_r2u_emit(
                        fn,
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
                        (tbid if al_truthy(exit_on_true) else fbid),
                        vt
                    )

# local
def xa_air_r2u_edge_for(eds, bid: int):
    if (eds is None):
        return None
    elif al_num_eq(head(head(eds)), bid):
        return tail(head(eds))
    else:
        return xa_air_r2u_edge_for(tail(eds), bid)

# local
def xa_air_r2u_find_iv_param(ps, i: int, iv_bits, hinsts):
    if (ps is None):
        return None
    else:
        p = head(ps)
        pn = xa_air_v_param_name(p)
        pt = str(xa_air_v_param_type(p))
        if (al_equal(pt, "i64") and al_equal(pn, iv_bits)):
            return cons(i, None)
        elif (al_equal(pt, "val") and
            al_equal(xa_air_uiv_find_vbits(hinsts, 0, al_len(hinsts), pn), iv_bits)):
            return cons(i, True)
        else:
            return xa_air_r2u_find_iv_param(tail(ps), al_wrap((i + 1)), iv_bits, hinsts)

# local
def xa_air_r2u_scan_fn(fn, b: int, nb: int, preds_m, idom, inst_tgts, def_m, vt):
    if (b >= nb):
        return None
    else:
        r = xa_air_r2u_try_header(fn, xa_air_fn_blocks(fn), b, preds_m, idom, inst_tgts, def_m, vt)
        if (r is None):
            return xa_air_r2u_scan_fn(fn, al_wrap((b + 1)), nb, preds_m, idom, inst_tgts, def_m, vt)
        else:
            return r

def xa_air_r2u_rounds(fn, rem: int):
    if (rem <= 0):
        return fn
    else:
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        if (nb < 3):
            return fn
        else:
            blkidx = xa_air_fn_blkidx(fn)
            vt = xa_air_fn_valtbl(fn)
            idom = nth(2, xa_air_opt_blks_pri(blocks, blkidx))
            preds_m = xa_air_r2u_preds(blocks, 0, nb, blkidx, {})
            inst_tgts = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
            def_m = nth(0, xa_air_r1_scan_blks(blocks, 0, nb, {}, {}, {}, {}))
            r = xa_air_r2u_scan_fn(fn, 1, nb, preds_m, idom, inst_tgts, def_m, vt)
            if (r is None):
                return fn
            else:
                return xa_air_r2u_rounds(r, al_wrap((rem - 1)))

