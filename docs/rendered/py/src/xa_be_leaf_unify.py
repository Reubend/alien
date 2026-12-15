# [Alien pure view (python) | 213 fns, 0 structs | 0 effectful]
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
# of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
def xa_be_leaf_ub_step(ref, step):
    rnd = nth(0, step)
    rule = nth(1, step)
    a = nth(2, step)
    b = nth(3, step)
    ref0 = (
        lambda r0:
            (
                r0
                if (al_eq(rule, sym("r6")) or (r0.get("r6-an") is None))
                else map_put(map_put(r0, "r6-an", None), "r6-tch", None)
            )
    )((xa_be_leaf_rw_dirty(map_put(ref, "round", rnd)) if (rnd > ref.get("round")) else ref))
    if (rnd < ref.get("round")):
        return sym("fail")
    elif al_eq(rule, sym("r0")):
        return xa_be_leaf_rw_r0(ref0, a)
    elif al_eq(rule, sym("r1")):
        return xa_be_leaf_rw_r1(ref0, a)
    elif al_eq(rule, sym("r1b")):
        return xa_be_leaf_rw_r1b(ref0, a)
    elif al_eq(rule, sym("r1bt")):
        return xa_be_leaf_rw_r1bt(ref0, a)
    elif al_eq(rule, sym("r2")):
        return xa_be_leaf_rw_r2(ref0, a)
    elif al_eq(rule, sym("r2z")):
        return xa_be_leaf_rw_r2z(ref0, a)
    elif al_eq(rule, sym("r3")):
        return xa_be_leaf_rw_r3(ref0, a)
    elif al_eq(rule, sym("r3w")):
        return xa_be_leaf_rw_r3w(ref0, a)
    elif al_eq(rule, sym("r5")):
        return xa_be_leaf_rw_r5(ref0, a)
    elif al_eq(rule, sym("r5u")):
        return xa_be_leaf_rw_r5u(ref0, a)
    elif al_eq(rule, sym("r5u64")):
        return xa_be_leaf_rw_r5u64(ref0)
    elif al_eq(rule, sym("r5u64a")):
        return xa_be_leaf_rw_r5u64a(ref0)
    elif al_eq(rule, sym("r5f")):
        return xa_be_leaf_rw_r5f(ref0)
    elif al_eq(rule, sym("r5s")):
        return xa_be_leaf_rw_r5s(ref0, a)
    elif al_eq(rule, sym("r6")):
        return xa_be_leaf_rw_r6(ref0, a)
    elif al_eq(rule, sym("r6final")):
        return xa_be_leaf_rw_r6_final(ref0)
    elif al_eq(rule, sym("r7")):
        return xa_be_leaf_rw_r7(ref0, a)
    elif al_eq(rule, sym("r7b")):
        return xa_be_leaf_rw_r7b(ref0)
    elif al_eq(rule, sym("r8")):
        return xa_be_leaf_rw_r8(ref0, a)
    elif al_eq(rule, sym("r8nc")):
        return xa_be_leaf_rw_r8nc(ref0, a)
    elif al_eq(rule, sym("r9g")):
        return xa_be_leaf_rw_r9g(ref0, a)
    elif al_eq(rule, sym("r9")):
        return xa_be_leaf_rw_r9(ref0, a)
    elif al_eq(rule, sym("r10")):
        return xa_be_leaf_rw_r10(ref0, a)
    elif al_eq(rule, sym("r10p")):
        return xa_be_leaf_rw_r10p(ref0, a, b)
    elif al_eq(rule, sym("r10s")):
        return xa_be_leaf_rw_r10s(ref0, a)
    elif al_eq(rule, sym("r10m")):
        return xa_be_leaf_rw_r10m(ref0, a)
    elif al_eq(rule, sym("r11u")):
        return xa_be_leaf_rw_r11_u64(ref0, a)
    elif al_eq(rule, sym("r11b")):
        return xa_be_leaf_rw_r11_bool(ref0, a)
    elif al_eq(rule, sym("r11bj")):
        return xa_be_leaf_rw_r11_bool_joint(ref0)
    elif al_eq(rule, sym("r11f")):
        return xa_be_leaf_rw_r11_f64(ref0)
    elif al_eq(rule, sym("r11p")):
        return xa_be_leaf_rw_r11_ptr(ref0, a)
    elif al_eq(rule, sym("r12")):
        return xa_be_leaf_rw_r12_opt(ref0, a, None)
    elif al_eq(rule, sym("r12g")):
        return xa_be_leaf_rw_r12_opt(ref0, a, True)
    elif al_eq(rule, sym("r12w")):
        return xa_be_leaf_rw_dirty(ref0)
    elif al_eq(rule, sym("r13")):
        return xa_be_leaf_rw_r13(ref0, a)
    elif al_eq(rule, sym("r14")):
        return xa_be_leaf_rw_r14(ref0, a)
    else:
        return sym("fail")

# Search state `(ref script-rev applied-p budget)`: try step while budget > 0; on success record it.
def xa_be_leaf_ub_try(s, step):
    rem = nth(3, s)
    if (rem <= 0):
        return s
    else:
        r = xa_be_leaf_ub_step(nth(0, s), step)
        if al_eq(r, sym("fail")):
            return [nth(0, s), nth(1, s), nth(2, s), al_wrap((rem - 1))]
        else:
            return [r, cons(step, nth(1, s)), True, al_wrap((rem - 1))]

# Try `(rnd rule x)` for every x of xs, stopping early if the global work budget is exhausted.
def xa_be_leaf_ub_try_each(s, rnd, rule, xs):
    if ((xs is None) or (nth(3, s) <= 0)):
        return s
    else:
        return xa_be_leaf_ub_try_each(xa_be_leaf_ub_try(s, [rnd, rule, head(xs)]), rnd, rule, tail(xs))

# xa-be-leaf-ub-try-each that also stops once the clone exceeds the post-unbox block cap: each checked R6 return adds
# blocks and no later finish pass removes any, so such a clone can only decline and further analysis is wasted.
def xa_be_leaf_ub_try_each_capped(s, rnd, rule, xs):
    if ((xs is None) or
        (nth(3, s) <= 0) or
        (xa_list_len((nth(0, s)).get("order")) > xa_be_leaf_ub_max_blks())):
        return s
    else:
        return xa_be_leaf_ub_try_each_capped(xa_be_leaf_ub_try(s, [rnd, rule, head(xs)]), rnd, rule, tail(xs))

# Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates; O(N) via `pc`).
def xa_be_leaf_ub_shared_cold(ref, ns):
    return xa_be_leaf_ub_shared_cold_acc(ref, ns, xa_be_leaf_rw_pred_counts(ref), None)

def xa_be_leaf_ub_shared_cold_acc(ref, ns, pc, acc):
    if (ns is None):
        return reverse(acc)
    elif ((head(ns) in pc) and
        (pc.get(head(ns)) >= 2) and
        al_truthy(xa_be_leaf_rw_cold_p(xa_be_leaf_rw_blk(ref, head(ns))))):
        return xa_be_leaf_ub_shared_cold_acc(ref, tail(ns), pc, cons(head(ns), acc))
    else:
        return xa_be_leaf_ub_shared_cold_acc(ref, tail(ns), pc, acc)

# Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks.
def xa_be_leaf_ub_blks_by_top(ref, ns, top):
    return xa_be_leaf_ub_blks_by_top_acc(ref, ns, top, None)

def xa_be_leaf_ub_blks_by_top_acc(ref, ns, top, acc):
    if (ns is None):
        return reverse(acc)
    elif al_equal(xa_be_leaf_rw_top(xa_be_leaf_rw_blk(ref, head(ns))), top):
        return xa_be_leaf_ub_blks_by_top_acc(ref, tail(ns), top, cons(head(ns), acc))
    else:
        return xa_be_leaf_ub_blks_by_top_acc(ref, tail(ns), top, acc)

# True when `ref` has at least one static 64-bit BigInt constant in `[-2^63, 2^64 - 1]` (candidate for `R5u64a`).
def xa_be_leaf_ub_has_u64_big_p(ref):
    return xa_be_leaf_ub_has_u64_big_ks(ref.get("bigs"), map_keys(ref.get("bigs")))

def xa_be_leaf_ub_has_u64_big_ks(bm, ks):
    if (ks is None):
        return None
    elif al_truthy((
        lambda bv:
            (
                numberp(bv) and
                (al_bool((bv >= -9223372036854775808)) and al_bool((bv <= 18446744073709551615)))
            )
    )(bm.get(head(ks)))):
        return True
    else:
        return xa_be_leaf_ub_has_u64_big_ks(bm, tail(ks))

# True when block `b` contains a fresh `l.alloc`, static 64-bit BigInt constant, or 64-bit arithmetic fallback on a
# BigInt/u64 carrier that `R5s`/`R5u64a` may lower once ordinary cold fallbacks and error arms are pruned first.
def xa_be_leaf_ub_defer_r8_u64_p(ref, b):
    return xa_be_leaf_ub_defer_is_p(ref, xa_be_leaf_rb_insts(b), xa_be_leaf_ub_has_u64_big_p(ref))

def xa_be_leaf_ub_defer_is_p(ref, is_, has_bigs):
    if (is_ is None):
        return None
    elif al_truthy((
        lambda i:
            (
                lambda op:
                    (
                        lambda rs:
                            (
                                lambda a0:
                                    (
                                        True
                                        if al_equal(op, "l.alloc")
                                        else (
                                            al_or(
                                                (
                                                    (
                                                        (
                                                            lambda bv:
                                                                (
                                                                    numberp(bv) and
                                                                    (al_bool((bv >= -9223372036854775808)) and al_bool((bv <= 18446744073709551615)))
                                                                )
                                                        )(ref.get("bigs").get(str(nth(1, a0))))
                                                        if al_eq(head(a0), sym("imm-data"))
                                                        else None
                                                    )
                                                    if pairp(a0)
                                                    else None
                                                ),
                                                lambda: (
                                                    (
                                                        al_or(
                                                            xa_be_leaf_rw_r5u64a_big(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 1))),
                                                            lambda: xa_be_leaf_rw_r5u64a_big(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 2)))
                                                        )
                                                        if al_num_eq(xa_list_len(xa_air_inst_args(i)), 3)
                                                        else None
                                                    )
                                                    if al_truthy(xa_be_x64_leaf_in_p(rs, ["rt_div2", "rt_sub2", "rt_mul2", "rt_add2"]))
                                                    else None
                                                )
                                            )
                                            if al_truthy(has_bigs)
                                            else None
                                        )
                                    )
                            )((xa_be_leaf_rw_arg(i, 0) if al_equal(op, "h.const") else None))
                    )(xa_be_leaf_rw_rt_sym(i))
            )(xa_be_leaf_rw_op(i))
    )(head(is_))):
        return True
    else:
        return xa_be_leaf_ub_defer_is_p(ref, tail(is_), has_bigs)

def xa_be_leaf_ub_bail_cands_tch(ref, ns, tch, acc):
    all = xa_be_leaf_ub_bail_cands_raw(ref, ns, tch, None)
    non_def = xa_be_leaf_ub_r8nc_nondef(ref, all, None)
    if pairp(non_def):
        return cons(True, non_def)
    else:
        return cons(None, None)

def xa_be_leaf_ub_bail_cands_raw(ref, ns, tch, acc):
    if (ns is None):
        return reverse(acc)
    elif al_truthy((
        lambda b:
            (
                (
                    (
                        xa_be_leaf_rw_r8_body_ok_p(ref, b)
                        if al_truthy(al_or(xa_be_leaf_rw_cold_p(b), lambda: al_equal(xa_be_leaf_rw_top(b), "trap")))
                        else None
                    )
                    if (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))))
                    else None
                )
                if (not (head(ns) in tch))
                else None
            )
    )(xa_be_leaf_rw_blk(ref, head(ns)))):
        return xa_be_leaf_ub_bail_cands_raw(ref, tail(ns), tch, cons(head(ns), acc))
    else:
        return xa_be_leaf_ub_bail_cands_raw(ref, tail(ns), tch, acc)

# Iterate R8 bailouts within the current round, refreshing conservative `tch` (reusing cached `an`, zero extra
# `iv-analyze` calls) whenever bailing cold blocks remove outgoing edges that un-touch downstream cold blocks;
# yields back to the next round once non-deferred cold blocks finish and only deferred BigInt/alloc blocks remain.
def xa_be_leaf_ub_bail_step(s, r):
    return xa_be_leaf_ub_bail_fix(s, r, 64, None)

def xa_be_leaf_ub_bail_fix(s, r, fuel, did_nondef):
    if ((fuel <= 0) or (nth(3, s) <= 0)):
        return s
    else:
        ref0 = (
            map_put(map_put(nth(0, s), "tch", None), "tch-stale", None)
            if al_truthy((nth(0, s)).get("tch-stale"))
            else nth(0, s)
        )
        rt = xa_be_leaf_rw_touched_res(ref0)
        ref1 = head(rt)
        tch = tail(rt)
        cr = xa_be_leaf_ub_bail_cands_tch(ref1, ref1.get("order"), tch, None)
        nd_p = head(cr)
        cs = tail(cr)
        if ((cs is None) or (al_truthy(did_nondef) and (not al_truthy(nd_p)))):
            return [ref1, nth(1, s), nth(2, s), nth(3, s)]
        else:
            s1 = xa_be_leaf_ub_try_each([ref1, nth(1, s), None, nth(3, s)], r, sym("r8"), cs)
            s2 = [nth(0, s1), nth(1, s1), al_or(nth(2, s), lambda: nth(2, s1)), nth(3, s1)]
            over = al_bool((xa_be_leaf_ub_count_bails(nth(0, s2), (nth(0, s2)).get("order"), 0) >= 96))
            if ((not al_truthy(nth(2, s1))) or
                al_truthy(over) or
                (not al_truthy((nth(0, s2)).get("tch-stale")))):
                return s2
            else:
                return xa_be_leaf_ub_bail_fix(s2, r, al_wrap((fuel - 1)), (did_nondef if al_truthy(did_nondef) else nd_p))

# O(N) candidate pre-filters for R3, R3w, R5u, R7b, R5f (avoiding full-graph failed applier scans per round).
def xa_be_leaf_ub_has_rtsym_p(ref, ns, syms):
    if (ns is None):
        return None
    elif al_truthy(xa_be_leaf_ub_is_rtsym_p(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), syms)):
        return True
    else:
        return xa_be_leaf_ub_has_rtsym_p(ref, tail(ns), syms)

def xa_be_leaf_ub_is_rtsym_p(is_, syms):
    if (is_ is None):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_rt_sym(head(is_)), syms)):
        return True
    else:
        return xa_be_leaf_ub_is_rtsym_p(tail(is_), syms)

def xa_be_leaf_ub_r3_cands(ref):
    if (not al_truthy(xa_be_leaf_ub_has_rtsym_p(ref, ref.get("order"), ["rt_ffi_read_i64", "rt_ffi_read_u64_be"]))):
        return None
    else:
        return xa_be_leaf_ub_r3_cands_acc(ref, ref.get("order"), xa_be_leaf_rw_pred_counts(ref), None)

def xa_be_leaf_ub_r3_cands_acc(ref, ns, pc, acc):
    if (ns is None):
        return reverse(acc)
    elif ((head(ns) in pc) and
        al_num_eq(pc.get(head(ns)), 2) and
        al_num_eq(xa_list_len(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(ns)))), 1)):
        return xa_be_leaf_ub_r3_cands_acc(ref, tail(ns), pc, cons(head(ns), acc))
    else:
        return xa_be_leaf_ub_r3_cands_acc(ref, tail(ns), pc, acc)

def xa_be_leaf_ub_r3w_cands(ref):
    if (not al_truthy(xa_be_leaf_ub_has_rtsym_p(ref, ref.get("order"), ["rt_ffi_write_i64", "rt_ffi_write_u64_be"]))):
        return None
    else:
        return xa_be_leaf_ub_r3w_cands_acc(ref, ref.get("order"), xa_be_leaf_rw_pred_counts(ref), None)

def xa_be_leaf_ub_r3w_cands_acc(ref, ns, pc, acc):
    if (ns is None):
        return reverse(acc)
    elif ((head(ns) in pc) and
        (al_num_eq(pc.get(head(ns)), 2) or al_num_eq(pc.get(head(ns)), 3)) and
        (xa_list_len(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(ns)))) <= 1)):
        return xa_be_leaf_ub_r3w_cands_acc(ref, tail(ns), pc, cons(head(ns), acc))
    else:
        return xa_be_leaf_ub_r3w_cands_acc(ref, tail(ns), pc, acc)

def xa_be_leaf_ub_r5u_cands(ref, ns, acc):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_r5u_cands(ref, tail(ns), xa_be_leaf_ub_r5u_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), acc))

def xa_be_leaf_ub_r5u_is(is_, acc):
    if (is_ is None):
        return acc
    elif (al_truthy(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(head(is_)))) and
        al_equal(xa_be_leaf_rw_dty(head(is_)), "val")):
        return xa_be_leaf_ub_r5u_is(tail(is_), cons(xa_be_leaf_rw_d0(head(is_)), acc))
    else:
        return xa_be_leaf_ub_r5u_is(tail(is_), acc)

def xa_be_leaf_ub_has_bool_seed_p(ref):
    return (
        True
        if (mapp(ref.get("vb")) and (al_len(ref.get("vb")) > 0))
        else xa_be_leaf_ub_has_bconst_ns(ref, ref.get("order"))
    )

def xa_be_leaf_ub_has_bconst_ns(ref, ns):
    if (ns is None):
        return None
    elif al_truthy(xa_be_leaf_ub_has_bconst_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))))):
        return True
    else:
        return xa_be_leaf_ub_has_bconst_ns(ref, tail(ns))

def xa_be_leaf_ub_has_bconst_is(is_):
    if (is_ is None):
        return None
    elif (al_equal(xa_be_leaf_rw_op(head(is_)), "h.const") and
        (al_equal(xa_be_leaf_rw_arg(head(is_), 0), [sym("imm-t")]) or
            al_equal(xa_be_leaf_rw_arg(head(is_), 0), [sym("imm-nil")]))):
        return True
    else:
        return xa_be_leaf_ub_has_bconst_is(tail(is_))

def xa_be_leaf_ub_has_f64_box_p(ref):
    return xa_be_leaf_ub_has_fbox_ns(ref, ref.get("order"))

def xa_be_leaf_ub_has_fbox_ns(ref, ns):
    if (ns is None):
        return None
    elif al_truthy(xa_be_leaf_ub_has_fbox_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))))):
        return True
    else:
        return xa_be_leaf_ub_has_fbox_ns(ref, tail(ns))

def xa_be_leaf_ub_has_fbox_is(is_):
    if (is_ is None):
        return None
    elif (al_equal(xa_be_leaf_rw_rt_sym(head(is_)), "rt_f64_box") or
        (al_equal(xa_be_leaf_rw_op(head(is_)), "l.alloc") and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(is_), 0), 16)) and
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(head(is_), 1), 4312)))):
        return True
    else:
        return xa_be_leaf_ub_has_fbox_is(tail(is_))

# Destinations of every `val` select (R7 candidates) and every division (R9 candidates).
def xa_be_leaf_ub_insts_where(ref, ns, ops, ty, acc):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_insts_where(ref, tail(ns), ops, ty, xa_be_leaf_ub_iw(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), ops, ty, acc))

def xa_be_leaf_ub_iw(is_, ops, ty, acc):
    if (is_ is None):
        return acc
    elif (al_truthy(member(xa_be_leaf_rw_op(head(is_)), ops)) and
        ((ty is None) or al_equal(xa_be_leaf_rw_dty(head(is_)), ty))):
        return xa_be_leaf_ub_iw(tail(is_), ops, ty, cons(xa_be_leaf_rw_d0(head(is_)), acc))
    else:
        return xa_be_leaf_ub_iw(tail(is_), ops, ty, acc)

# Unused parameters `(blk . j)` of non-entry blocks (R10p all-edge prune candidates), highest index first, via O(1) `uc`.
def xa_be_leaf_ub_dead_params(ref, ns, acc):
    return xa_be_leaf_ub_dead_params_uc(ref, ns, xa_be_leaf_rw_use_counts(ref), acc)

def xa_be_leaf_ub_dead_params_uc(ref, ns, uc, acc):
    if (ns is None):
        return acc
    else:
        return xa_be_leaf_ub_dead_params_uc(ref, tail(ns), uc, xa_be_leaf_ub_dp(uc, head(ns), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(ns))), 0, acc))

def xa_be_leaf_ub_dp(uc, bn, ps, j, acc):
    if (ps is None):
        return acc
    elif (not (head(head(ps)) in uc)):
        return xa_be_leaf_ub_dp(uc, bn, tail(ps), al_wrap((j + 1)), cons(cons(bn, j), acc))
    else:
        return xa_be_leaf_ub_dp(uc, bn, tail(ps), al_wrap((j + 1)), acc)

def xa_be_leaf_ub_try_dps(s, rnd, dps):
    if ((dps is None) or (nth(3, s) <= 0)):
        return s
    else:
        return xa_be_leaf_ub_try_dps(xa_be_leaf_ub_try(s, [rnd, sym("r10p"), head(head(dps)), tail(head(dps))]), rnd, tail(dps))

# Collect dead pure instruction destination names in reverse order using the incremental `uc` map.
def xa_be_leaf_ub_dead_dsts(ref):
    return xa_be_leaf_ub_dd_blks(ref, ref.get("order"), xa_be_leaf_rw_use_counts(ref), None)

def xa_be_leaf_ub_dd_blks(ref, ns, uc, acc):
    if (ns is None):
        return acc
    else:
        return xa_be_leaf_ub_dd_blks(ref, tail(ns), uc, xa_be_leaf_ub_dd_is(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), uc, acc))

def xa_be_leaf_ub_dd_is(is_, uc, acc):
    if (is_ is None):
        return acc
    elif (al_truthy(xa_be_leaf_rw_pure_p(head(is_))) and
        al_truthy(xa_be_leaf_ub_dd_all_zero_p(xa_air_inst_dsts(head(is_)), uc)) and
        al_truthy(xa_be_leaf_rw_d0(head(is_)))):
        return xa_be_leaf_ub_dd_is(tail(is_), uc, cons(xa_be_leaf_rw_d0(head(is_)), acc))
    else:
        return xa_be_leaf_ub_dd_is(tail(is_), uc, acc)

def xa_be_leaf_ub_dd_all_zero_p(ds, uc):
    if (ds is None):
        return True
    elif (xa_air_v_dst_name(head(ds)) in uc):
        return None
    else:
        return xa_be_leaf_ub_dd_all_zero_p(tail(ds), uc)

# R10 to a fixpoint over every dead pure instruction: index lookups (`defm`/`uc`/`useb`) are O(1), while
# `xa-be-leaf-rw-del-def` / `xa-be-leaf-rw-rm-inst` scans and rebuilds the block's instruction-list prefix
# (O(I) per deletion, so up to O(I^2) for I dead defs in one block).
def xa_be_leaf_ub_dce(s, rnd, fuel):
    ds = (None if (nth(3, s) <= 0) else xa_be_leaf_ub_dead_dsts(nth(0, s)))
    s1 = (
        [nth(0, s), nth(1, s), None, nth(3, s)]
        if (ds is None)
        else xa_be_leaf_ub_try_each([nth(0, s), nth(1, s), None, nth(3, s)], rnd, sym("r10"), ds)
    )
    if ((not al_truthy(nth(2, s1))) or (fuel <= 0) or (nth(3, s1) <= 0)):
        return [nth(0, s1), nth(1, s1), al_or(nth(2, s), lambda: nth(2, s1)), nth(3, s1)]
    else:
        return xa_be_leaf_ub_dce([nth(0, s1), nth(1, s1), True, nth(3, s1)], rnd, al_wrap((fuel - 1)))

# Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
# and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
def xa_be_leaf_ub_phase0(s):
    ref = nth(0, s)
    s1 = xa_be_leaf_ub_try_each(s, 0, sym("r0"), xa_be_leaf_ub_shared_cold(ref, ref.get("order")))
    s2 = xa_be_leaf_ub_carriers(s1, (nth(0, s1)).get("params"))
    s2b = (
        xa_be_leaf_ub_try(s2, [0, sym("r11bj")])
        if pairp(xa_be_leaf_rw_pending_bool(nth(0, s2), (nth(0, s2)).get("params")))
        else s2
    )
    s3 = (
        xa_be_leaf_ub_try(s2b, [0, sym("r11f")])
        if pairp(xa_be_leaf_rw_pending_f64(nth(0, s2b), (nth(0, s2b)).get("params")))
        else s2b
    )
    s4 = xa_be_leaf_ub_try_each(s3, 0, sym("r2"), xa_be_leaf_ub_blks_by_top(nth(0, s3), (nth(0, s3)).get("order"), "br"))
    s4z = xa_be_leaf_ub_try_each(s4, 0, sym("r2z"), xa_be_leaf_ub_insts_where(nth(0, s4), (nth(0, s4)).get("order"), ["l.zext"], "i64", None))
    if al_truthy(xa_be_leaf_ub_has_f64_box_p(nth(0, s4z))):
        return xa_be_leaf_ub_try(s4z, [0, sym("r5f")])
    else:
        return s4z

def xa_be_leaf_ub_carriers(s, ps):
    if ((ps is None) or (nth(3, s) <= 0)):
        return s
    else:
        pn = head(head(ps))
        tg = ((nth(0, s)).get("tags")).get(pn)
        return xa_be_leaf_ub_carriers((xa_be_leaf_ub_try(s, [0, sym("r11b"), pn]) if al_equal(tg, "val-bool-pending") else (xa_be_leaf_ub_try(s, [0, sym("r11u"), pn]) if (al_equal(tg, "tagged-60-unsigned") or al_equal(tg, "tagged-61-signed")) else s)), tail(ps))

# Warm the cached analysis of search state s once (so failed `try` steps never discard `an` and re-run `iv-analyze`).
def xa_be_leaf_ub_warm(s):
    return [head(xa_be_leaf_rw_an(nth(0, s))), nth(1, s), nth(2, s), nth(3, s)]

# Precompute once per round the set of `br` blocks `tn` that are the SOLE surviving W2 nonzero witness for some
# reachable integer division in `ref` AND whose failing edge targets a cold block eligible for R8 bailout: R1 skips
# folding `tn` in the search so the 1-cycle zero-test survives for R9 and both MIR verifiers. Cost separates into
# `iv-analyze`, W2 index construction (`single-entry-p`/`refs-to` scans `order` on multi-pred joins), and per-division
# classification (`alias-src`, `idom` walks in `xa-be-leaf-iv-dom-p`, and cold-arm body checks).
def xa_be_leaf_ub_keep_w2_map(ref):
    if (not al_truthy(xa_be_leaf_rw_has_div_p(ref))):
        return {}
    else:
        ra = xa_be_leaf_rw_an(ref)
        ref1 = head(ra)
        an = tail(ra)
        if al_eq(an, sym("fail")):
            return {}
        else:
            return xa_be_leaf_ub_kw2_blks(ref1, an, xa_be_leaf_rw_w2_index(ref1, an), ref1.get("order"), {})

def xa_be_leaf_ub_kw2_blks(ref, an, wm, ns, km):
    if (ns is None):
        return km
    else:
        return xa_be_leaf_ub_kw2_blks(ref, an, wm, tail(ns), xa_be_leaf_ub_kw2_is(ref, an, wm, head(ns), xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), km))

def xa_be_leaf_ub_kw2_is(ref, an, wm, dbn, is_, km):
    if (is_ is None):
        return km
    else:
        i = head(is_)
        op = xa_be_leaf_rw_op(i)
        dv = (
            xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(i, 1))
            if (al_truthy(xa_be_x64_leaf_in_p(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) and
                al_equal(xa_be_leaf_rw_dty(i), "i64"))
            else None
        )
        dv0 = (xa_be_leaf_rw_alias_src(ref, dv, 8) if al_truthy(dv) else None)
        sole = (xa_be_leaf_rw_w2_sole_wm(ref, an, wm, dbn, dv0) if al_truthy(dv0) else None)
        km1 = (
            map_put(km, sole, True)
            if (al_truthy(sole) and (not (sole in km)) and al_truthy(xa_be_leaf_ub_kw2_arm_ok_p(ref, sole)))
            else km
        )
        return xa_be_leaf_ub_kw2_is(ref, an, wm, dbn, tail(is_), km1)

def xa_be_leaf_ub_kw2_arm_ok_p(ref, bn):
    b = xa_be_leaf_rw_blk(ref, bn)
    ta = (
        xa_air_term_args(xa_be_leaf_rb_term(b))
        if (al_truthy(b) and al_equal(xa_be_leaf_rw_top(b), "br"))
        else None
    )
    ci = (xa_be_leaf_rw_dinst(ref, xa_be_leaf_rw_vname(head(ta))) if al_truthy(ta) else None)
    cm = xa_be_leaf_rw_w2_cmp(ci)
    fsl = ((2 if al_num_eq(tail(cm), 1) else 1) if al_truthy(cm) else None)
    fb = (xa_be_leaf_rw_blk(ref, nth(1, nth(fsl, ta))) if al_truthy(fsl) else None)
    return (
        (
            al_or(
                xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(fb)),
                lambda: xa_be_leaf_rw_r8_body_ok_p(ref, fb)
            )
            if al_truthy(xa_be_leaf_rw_cold_p(fb))
            else None
        )
        if al_truthy(fb)
        else None
    )

# Non-entry blocks with non-empty params and pred-count == 1 (R10s single-predecessor param elimination candidates).
def xa_be_leaf_ub_sp_blks(ref):
    return xa_be_leaf_ub_sp_loop(ref, tail(ref.get("order")), xa_be_leaf_rw_pred_counts(ref), None)

def xa_be_leaf_ub_sp_loop(ref, ns, pc, acc):
    if (ns is None):
        return reverse(acc)
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        hit = (pairp(xa_be_leaf_rb_params(b)) and (al_bool((bn in pc)) and al_bool(al_num_eq(pc.get(bn), 1))))
        return xa_be_leaf_ub_sp_loop(ref, tail(ns), pc, (cons(bn, acc) if al_truthy(hit) else acc))

# One Step 3e round r: fold proven-constant branches (prune), fold constant-BigInt comparisons (R1b), collapse wide
# reads and wide writes, return boxes and fixnum-range u64/i64 boxes, booleans (single select and closed networks),
# fresh f64 boxes, fresh non-escaping pair/struct SRA (R5s), single-pred param elim (R10s), delete dead code, then
# rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
def xa_be_leaf_ub_round(s, r):
    s0 = xa_be_leaf_ub_warm([xa_be_leaf_rw_dirty(map_put(nth(0, s), "round", r)), nth(1, s), None, nth(3, s)])
    km = xa_be_leaf_ub_keep_w2_map(nth(0, s0))
    s1 = xa_be_leaf_ub_try_each(s0, r, sym("r1"), xa_be_leaf_rw_unseen(
        xa_be_leaf_ub_blks_by_top(nth(0, s0), (nth(0, s0)).get("order"), "br"),
        km,
        None
    ))
    has_sa = (
        al_bool((al_len((nth(0, s1)).get("bigs")) > 0)) or
        pairp(xa_be_leaf_ub_insts_where(nth(0, s1), (nth(0, s1)).get("order"), ["l.alloc"], "ptr", None))
    )
    s1s = (
        xa_be_leaf_ub_try_each(s1, r, sym("r10s"), xa_be_leaf_ub_sp_blks(nth(0, s1)))
        if al_truthy(has_sa)
        else s1
    )
    s1a = xa_be_leaf_ub_try_each(s1s, r, sym("r5s"), xa_be_leaf_ub_insts_where(nth(0, s1s), (nth(0, s1s)).get("order"), ["l.alloc"], "ptr", None))
    s1u = (xa_be_leaf_ub_try(s1a, [r, sym("r5u64a")]) if (al_len((nth(0, s1a)).get("bigs")) > 0) else s1a)
    s1b = (
        xa_be_leaf_ub_try_each(s1u, r, sym("r1b"), xa_be_leaf_ub_blks_by_top(nth(0, s1u), (nth(0, s1u)).get("order"), "br"))
        if (al_len((nth(0, s1u)).get("bigs")) > 0)
        else s1u
    )
    s1bt = (
        xa_be_leaf_ub_try_each(s1b, r, sym("r1bt"), xa_be_leaf_ub_blks_by_top(nth(0, s1b), (nth(0, s1b)).get("order"), "br"))
        if ((not al_truthy(nth(2, s1u))) and (al_len((nth(0, s1b)).get("bigs")) > 0))
        else s1b
    )
    s2 = xa_be_leaf_ub_try_each(s1bt, r, sym("r3"), xa_be_leaf_ub_r3_cands(nth(0, s1bt)))
    s2w = xa_be_leaf_ub_try_each(s2, r, sym("r3w"), xa_be_leaf_ub_r3w_cands(nth(0, s2)))
    s3 = (
        xa_be_leaf_ub_try_each(s2w, r, sym("r5"), xa_be_leaf_ub_blks_by_top(nth(0, s2w), (nth(0, s2w)).get("order"), "ret"))
        if al_equal((nth(0, s2w)).get("cret"), "u64")
        else s2w
    )
    s3u = xa_be_leaf_ub_try_each(s3, r, sym("r5u"), xa_be_leaf_ub_r5u_cands(nth(0, s3), (nth(0, s3)).get("order"), None))
    s3u64 = (
        xa_be_leaf_ub_try(s3u, [r, sym("r5u64")])
        if pairp(xa_be_leaf_ub_r5u_cands(nth(0, s3u), (nth(0, s3u)).get("order"), None))
        else s3u
    )
    s4 = xa_be_leaf_ub_try_each(s3u64, r, sym("r7"), xa_be_leaf_ub_insts_where(nth(0, s3u64), (nth(0, s3u64)).get("order"), ["l.select"], "val", None))
    s4b = (
        xa_be_leaf_ub_try(s4, [r, sym("r7b")])
        if al_truthy(xa_be_leaf_ub_has_bool_seed_p(nth(0, s4)))
        else s4
    )
    s5 = (
        xa_be_leaf_ub_try(s4b, [r, sym("r5f")])
        if al_truthy(xa_be_leaf_ub_has_f64_box_p(nth(0, s4b)))
        else s4b
    )
    s6 = xa_be_leaf_ub_dce(s5, r, 128)
    s7 = xa_be_leaf_ub_try_dps(s6, r, xa_be_leaf_ub_dead_params(nth(0, s6), tail((nth(0, s6)).get("order")), None))
    s8 = (s7 if (al_truthy(has_sa) and al_truthy(nth(2, s7))) else xa_be_leaf_ub_bail_step(s7, r))
    return s8

# Candidate jump blocks whose target has incoming pred-count == 1 (bottom-up over block order).
def xa_be_leaf_ub_merge_cands(ref):
    return xa_be_leaf_ub_mc_loop(ref, ref.get("order"), xa_be_leaf_rw_pred_counts(ref), None)

def xa_be_leaf_ub_mc_loop(ref, ns, pc, acc):
    if (ns is None):
        return acc
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        ta = (
            xa_air_term_args(xa_be_leaf_rb_term(b))
            if ((not al_truthy(xa_be_leaf_rw_cold_p(b))) and al_equal(xa_be_leaf_rw_top(b), "jump"))
            else None
        )
        tgt = (
            nth(1, head(ta))
            if (pairp(ta) and pairp(head(ta)) and al_eq(head(head(ta)), sym("blk-ref")))
            else None
        )
        hit = (
            (
                al_bool((not al_equal(tgt, bn))) and
                (
                    al_bool((not al_equal(tgt, head(ref.get("order"))))) and
                    (al_bool((tgt in pc)) and al_bool(al_num_eq(pc.get(tgt), 1)))
                )
            )
            if al_truthy(tgt)
            else None
        )
        return xa_be_leaf_ub_mc_loop(ref, tail(ns), pc, (cons(bn, acc) if al_truthy(hit) else acc))

# Collapse single-predecessor straight-line jump chains to a fixpoint (only runs when block count > 96).
def xa_be_leaf_ub_merge(s, rnd, fuel):
    cs = (None if (nth(3, s) <= 0) else xa_be_leaf_ub_merge_cands(nth(0, s)))
    s1 = (
        [nth(0, s), nth(1, s), None, nth(3, s)]
        if (cs is None)
        else xa_be_leaf_ub_try_each([nth(0, s), nth(1, s), None, nth(3, s)], rnd, sym("r10m"), cs)
    )
    if ((not al_truthy(nth(2, s1))) or (fuel <= 1) or (nth(3, s1) <= 0)):
        return [nth(0, s1), nth(1, s1), al_or(nth(2, s), lambda: nth(2, s1)), nth(3, s1)]
    else:
        return xa_be_leaf_ub_merge([nth(0, s1), nth(1, s1), True, nth(3, s1)], rnd, al_wrap((fuel - 1)))

# Count `(trap "leaf_bail")` blocks in ref (used for the >= 96 batch-end cutoff heuristic).
def xa_be_leaf_ub_count_bails(ref, ns, acc):
    if (ns is None):
        return acc
    elif al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(ns))))):
        return xa_be_leaf_ub_count_bails(ref, tail(ns), al_wrap((acc + 1)))
    else:
        return xa_be_leaf_ub_count_bails(ref, tail(ns), acc)

# O(N) estimate of post-R10m block count: total blocks minus non-cold non-entry non-trap single-pred jump targets.
def xa_be_leaf_ub_irred_count(ref):
    ns = ref.get("order")
    return xa_be_leaf_ub_ic_loop(ref, ns, head(ns), xa_be_leaf_rw_pred_counts(ref), xa_list_len(ns))

def xa_be_leaf_ub_ic_loop(ref, ns, entry, pc, acc):
    if (ns is None):
        return acc
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        ta = (
            xa_air_term_args(xa_be_leaf_rb_term(b))
            if ((not al_truthy(xa_be_leaf_rw_cold_p(b))) and al_equal(xa_be_leaf_rw_top(b), "jump"))
            else None
        )
        tgt = (
            nth(1, head(ta))
            if (pairp(ta) and pairp(head(ta)) and al_eq(head(head(ta)), sym("blk-ref")))
            else None
        )
        tb = (
            xa_be_leaf_rw_blk(ref, tgt)
            if (al_truthy(tgt) and
                (not al_equal(tgt, bn)) and
                (not al_equal(tgt, entry)) and
                (tgt in pc) and
                al_num_eq(pc.get(tgt), 1))
            else None
        )
        m_ok = (
            (
                al_bool((not al_truthy(xa_be_leaf_rw_cold_p(tb)))) and
                al_bool((not al_equal(xa_be_leaf_rw_top(tb), "trap")))
            )
            if al_truthy(tb)
            else None
        )
        return xa_be_leaf_ub_ic_loop(ref, tail(ns), entry, pc, (al_wrap((acc - 1)) if al_truthy(m_ok) else acc))

# Iterate Step 3e rounds until fixpoint, round cap `cap`, applier-attempt budget exhaustion, >= 96 `leaf_bail`
# batch-end cutoff heuristic (not a proof of permanence since later CFG pruning can remove a bailout), or
# non-convergence (`r >= 3`, post-merge estimate > `max-blks`, and < 25% reduction of excess above `max-blks`).
# Collapses straight-line jump chains via R10m after round 1 when block count > 96. The `1024 + 12 * (blks + insts)`
# cap bounds applier attempts, not total work per attempt (R1 and R8 still prune via a CFG walk per successful step).
def xa_be_leaf_ub_rounds(s, r, cap, prev_ir):
    s1 = xa_be_leaf_ub_round(s, r)
    s2 = (
        xa_be_leaf_ub_merge(s1, r, 16)
        if ((r <= 8) and
            al_truthy(nth(2, s1)) and
            (nth(3, s1) > 0) and
            (xa_list_len((nth(0, s1)).get("order")) > 96))
        else s1
    )
    ref2 = nth(0, s2)
    cur_ir = xa_be_leaf_ub_irred_count(ref2)
    maxb = xa_be_leaf_ub_max_blks()
    over_bail = al_bool((xa_be_leaf_ub_count_bails(ref2, ref2.get("order"), 0) >= 96))
    stalled = (
        al_bool((r >= 3)) and
        (
            al_bool((cur_ir > maxb)) and
            al_bool((al_wrap((4 * al_wrap((prev_ir - cur_ir)))) < al_wrap((prev_ir - maxb))))
        )
    )
    if (al_truthy(over_bail) or al_truthy(stalled)):
        return cons([ref2, nth(1, s2), nth(2, s2), 0], r)
    elif ((not al_truthy(nth(2, s2))) or (r >= cap) or (nth(3, s2) <= 0)):
        return cons(s2, r)
    else:
        return xa_be_leaf_ub_rounds(s2, al_wrap((r + 1)), cap, cur_ir)

# Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type, the
# untagging passes (R11p, R12, R13), guarded W2 injection (`R9g`) for un-witnessed divisions at `touched == false`,
# `u32` stripping / witnessed `nz`, and dead-code removal.
def xa_be_leaf_ub_finish(s, f, used_nc):
    sm = (
        xa_be_leaf_ub_merge(s, f, 16)
        if ((nth(3, s) > 0) and (xa_list_len((nth(0, s)).get("order")) > xa_be_leaf_ub_max_blks()))
        else s
    )
    s0 = xa_be_leaf_ub_warm([xa_be_leaf_rw_dirty(map_put(nth(0, sm), "round", f)), nth(1, sm), None, nth(3, sm)])
    s0r = [xa_be_leaf_rw_r6_seed(nth(0, s0)), nth(1, s0), nth(2, s0), nth(3, s0)]
    s1 = xa_be_leaf_ub_try_each_capped(s0r, f, sym("r6"), xa_be_leaf_ub_blks_by_top(nth(0, s0r), (nth(0, s0r)).get("order"), "ret"))
    s2 = xa_be_leaf_ub_try(s1, [f, sym("r6final")])
    if al_truthy((nth(0, s2)).get("no-untag")):
        return xa_be_leaf_ub_finish_tail(s2, f)
    elif al_truthy((nth(0, s2)).get("no-loopraw")):
        return xa_be_leaf_ub_finish_pick(s2, xa_be_leaf_ub_untag(s2, f, None), f, used_nc)
    else:
        return xa_be_leaf_ub_finish_loopraw(s2, f, used_nc)

# Final-round completion with the two untagging variants: the base variant (R11p, R12, R13) completed through
# `xa-be-leaf-ub-finish-pick`, and the loop-raw variant (R11p, R14 raw loop carriers, R12g generalized distribution,
# R13), carried past R14 only when R14 applied and completed only when its live cost could still win. The loop-raw
# completion is kept only when it passes every completion check with no more bailout blocks and a loop-weighted
# instruction cost (`xa-be-leaf-ub-cost`) lower by at least one loop instruction (16); otherwise the base result
# stands, so code the new rules cannot clearly improve is unchanged. A kept loop-raw state carries the base state rb as
# a fifth element, the base-variant result the drivers compare it against at machine level.
def xa_be_leaf_ub_finish_loopraw(s2, f, used_nc):
    s1p = xa_be_leaf_ub_untag_r11p(s2, f)
    if al_truthy(xa_be_leaf_ub_untag_idle_p(s2, s1p)):
        return xa_be_leaf_ub_finish_tail(s2, f)
    else:
        return xa_be_leaf_ub_finish_variants(s2, s1p, f, used_nc)

# True when no untagging pass can fire on s2 (R11p applied nothing in s1p, and there are no R12, R13 or R14
# candidates), so both variants would complete exactly as the tail on s2 (a search-side shortcut; the replay replays
# the recorded steps).
def xa_be_leaf_ub_untag_idle_p(s2, s1p):
    ref = nth(0, s1p)
    return (
        al_eq(nth(1, s1p), nth(1, s2)) and
        (
            al_bool((xa_be_leaf_ub_r12_cands(ref, ref.get("order"), None, None) is None)) and
            (
                al_bool((xa_be_leaf_ub_iv8_cands(ref, tail(ref.get("order")), None) is None)) and
                (
                    al_bool((not al_truthy(xa_be_leaf_ub_back_edge_p(ref)))) or
                    al_bool((xa_be_leaf_ub_r14_cands(ref, tail(ref.get("order")), None) is None))
                )
            )
        )
    )

# True when some block reference targets a block at or before its source in block order (every CFG cycle has one).
def xa_be_leaf_ub_back_edge_p(ref):
    return xa_be_leaf_ub_back_edge_ns(ref, ref.get("order"), xa_be_leaf_ub_pos_map(ref.get("order"), 0, {}))

def xa_be_leaf_ub_pos_map(ns, k, m):
    if (ns is None):
        return m
    else:
        return xa_be_leaf_ub_pos_map(tail(ns), al_wrap((k + 1)), map_put(m, head(ns), k))

def xa_be_leaf_ub_back_edge_ns(ref, ns, pos):
    if (ns is None):
        return None
    elif al_truthy(xa_be_leaf_ub_back_rs(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(ns)))), pos.get(head(ns)), pos)):
        return True
    else:
        return xa_be_leaf_ub_back_edge_ns(ref, tail(ns), pos)

def xa_be_leaf_ub_back_rs(rs, k, pos):
    if (rs is None):
        return None
    elif ((nth(1, head(rs)) in pos) and (pos.get(nth(1, head(rs))) <= k)):
        return True
    else:
        return xa_be_leaf_ub_back_rs(tail(rs), k, pos)

# Both untagging variants after the shared R11p state s1p (see `xa-be-leaf-ub-finish-loopraw`).
def xa_be_leaf_ub_finish_variants(s2, s1p, f, used_nc):
    rb = xa_be_leaf_ub_finish_pick(s2, xa_be_leaf_ub_untag_rest(s1p, s2, f, None), f, used_nc)
    sa = xa_be_leaf_ub_untag_rest(s1p, s2, f, True)
    if ((not al_truthy(xa_be_leaf_ub_rule_in_p(nth(1, sa), sym("r14")))) or
        (al_wrap((xa_be_leaf_ub_live_cost(nth(0, sa)) + 16)) > xa_be_leaf_ub_cost(nth(0, rb)))):
        return rb
    else:
        ra = xa_be_leaf_ub_finish_tail(sa, f)
        if (al_truthy(xa_be_leaf_ub_finish_ok_p(ra, used_nc)) and
            (xa_be_leaf_ub_count_bails(nth(0, ra), (nth(0, ra)).get("order"), 0) <= xa_be_leaf_ub_count_bails(nth(0, rb), (nth(0, rb)).get("order"), 0)) and
            (al_wrap((xa_be_leaf_ub_cost(nth(0, ra)) + 16)) <= xa_be_leaf_ub_cost(nth(0, rb)))):
            return [nth(0, ra), nth(1, ra), nth(2, ra), nth(3, ra), rb]
        else:
            return rb

# Loop-weighted static instruction cost of ref: every code-emitting instruction counts 1, or 16 inside a block on a
# CFG cycle (the dynamic count a loop-carried rewrite saves dominates the entry and exit code it adds).
def xa_be_leaf_ub_cost(ref):
    return xa_be_leaf_ub_cost_ns(ref, ref.get("order"), 0)

def xa_be_leaf_ub_cost_ns(ref, ns, acc):
    if (ns is None):
        return acc
    else:
        k = xa_be_leaf_ub_real_insts(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), 0)
        return xa_be_leaf_ub_cost_ns(ref, tail(ns), al_wrap((acc + (al_wrap((16 * k)) if al_truthy(xa_be_leaf_ub_cyclic_p(ref, head(ns))) else k))))

# Loop-weighted cost of the instructions of ref whose results are read (or that have no result), an estimate of the
# cost after dead-code removal used to skip completing a loop-raw variant that cannot win.
def xa_be_leaf_ub_live_cost(ref):
    return xa_be_leaf_ub_live_cost_ns(ref, ref.get("order"), 0)

def xa_be_leaf_ub_live_cost_ns(ref, ns, acc):
    if (ns is None):
        return acc
    else:
        k = xa_be_leaf_ub_live_insts(ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), 0)
        return xa_be_leaf_ub_live_cost_ns(ref, tail(ns), al_wrap((acc + (al_wrap((16 * k)) if al_truthy(xa_be_leaf_ub_cyclic_p(ref, head(ns))) else k))))

def xa_be_leaf_ub_live_insts(ref, is_, n):
    if (is_ is None):
        return n
    elif (al_truthy(xa_be_x64_leaf_in_p(
            xa_be_leaf_rw_op(head(is_)),
            ["l.val.bits", "l.fix.word", "l.i64.to.ptr", "h.const"]
        )) or
        (al_truthy(xa_be_leaf_rw_d0(head(is_))) and
            al_truthy(xa_be_leaf_rw_pure_p(head(is_))) and
            al_num_eq(xa_be_leaf_rw_nuses(ref, xa_be_leaf_rw_d0(head(is_))), 0))):
        return xa_be_leaf_ub_live_insts(ref, tail(is_), n)
    else:
        return xa_be_leaf_ub_live_insts(ref, tail(is_), al_wrap((n + 1)))

# Number of instructions of is that emit machine code (`l.val.bits`, `l.fix.word`, `l.i64.to.ptr` and `h.const` are
# representation views or folded immediates and cost nothing).
def xa_be_leaf_ub_real_insts(is_, n):
    if (is_ is None):
        return n
    elif al_truthy(xa_be_x64_leaf_in_p(
        xa_be_leaf_rw_op(head(is_)),
        ["l.val.bits", "l.fix.word", "l.i64.to.ptr", "h.const"]
    )):
        return xa_be_leaf_ub_real_insts(tail(is_), n)
    else:
        return xa_be_leaf_ub_real_insts(tail(is_), al_wrap((n + 1)))

# True when block bn reaches itself through CFG successors (a visited-set walk).
def xa_be_leaf_ub_cyclic_p(ref, bn):
    return xa_be_leaf_ub_reach_p(ref, bn, xa_be_leaf_ub_succs(ref, bn), {})

def xa_be_leaf_ub_reach_p(ref, target, work, seen):
    if (work is None):
        return None
    elif al_equal(head(work), target):
        return True
    elif (head(work) in seen):
        return xa_be_leaf_ub_reach_p(ref, target, tail(work), seen)
    else:
        return xa_be_leaf_ub_reach_p(ref, target, xa_append_fast(xa_be_leaf_ub_succs(ref, head(work)), tail(work)), map_put(seen, head(work), True))

def xa_be_leaf_ub_succs(ref, bn):
    return xa_be_leaf_ub_succ_names(xa_be_leaf_iv_term_refs(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, bn))), None)

def xa_be_leaf_ub_succ_names(rs, acc):
    if (rs is None):
        return acc
    else:
        return xa_be_leaf_ub_succ_names(tail(rs), cons(nth(1, head(rs)), acc))

# Completion of the final round from the pre-untag state s2 and its untagged successor s2u: the tail on s2u when no
# untagging step applied or its result passes every completion check, else the tail on s2 (the result without
# untagging, so untagging never turns a qualifying clone into a decline). When the untagged result is Tier 2 through
# an R9g bailout, the result without untagging wins if it has no bailout at all (a strictly better tier).
def xa_be_leaf_ub_finish_pick(s2, s2u, f, used_nc):
    r = xa_be_leaf_ub_finish_tail(s2u, f)
    if al_eq(nth(1, s2u), nth(1, s2)):
        return r
    elif (not al_truthy(xa_be_leaf_ub_finish_ok_p(r, used_nc))):
        return xa_be_leaf_ub_finish_tail(s2, f)
    elif al_truthy(xa_be_leaf_ub_r9g_bail_p(r)):
        return xa_be_leaf_ub_finish_better(s2, r, f, used_nc)
    else:
        return r

# True when finished state r holds a `(trap "leaf_bail")` block and its script an R9g step (untagging may have cost a
# division witness, so the clone without untagging can be Tier 1 where r is Tier 2).
def xa_be_leaf_ub_r9g_bail_p(r):
    return (
        al_bool((xa_be_leaf_ub_count_bails(nth(0, r), (nth(0, r)).get("order"), 0) > 0))
        if al_truthy(xa_be_leaf_ub_rule_in_p(nth(1, r), sym("r9g")))
        else None
    )

# The completion without untagging when it passes every check with no bailout block (a strictly better tier than the
# untagged r), else r.
def xa_be_leaf_ub_finish_better(s2, r, f, used_nc):
    r0 = xa_be_leaf_ub_finish_tail(s2, f)
    if (al_truthy(xa_be_leaf_ub_finish_ok_p(r0, used_nc)) and
        al_num_eq(xa_be_leaf_ub_count_bails(nth(0, r0), (nth(0, r0)).get("order"), 0), 0)):
        return r0
    else:
        return r

# Final-round tail after the untagging passes: guarded W2 injection (`R9g`) and witnessed `nz` / `u32` stripping
# (`R9`) on the final untagged IR, then dead-code and dead-parameter removal.
def xa_be_leaf_ub_finish_tail(s2, f):
    s2g = xa_be_leaf_ub_try_each(xa_be_leaf_ub_warm(s2), f, sym("r9g"), xa_be_leaf_ub_insts_where(nth(0, s2), (nth(0, s2)).get("order"), ["l.sdiv", "l.srem", "l.udiv", "l.urem"], None, None))
    s2w = xa_be_leaf_ub_warm(s2g)
    s3 = xa_be_leaf_ub_try_each(s2w, f, sym("r9"), xa_be_leaf_ub_insts_where(nth(0, s2w), (nth(0, s2w)).get("order"), ["l.sdiv", "l.srem", "l.udiv", "l.urem"], None, None))
    s4 = xa_be_leaf_ub_dce(s3, f, 128)
    return xa_be_leaf_ub_try_dps(s4, f, xa_be_leaf_ub_dead_params(nth(0, s4), tail((nth(0, s4)).get("order")), None))

# True when finished search state s passes the completion checks of `xa-be-leaf-ub-search-data` (budget left, block
# cap, R8nc profitability when used-nc, re-derived final obligations, clone size cap).
def xa_be_leaf_ub_finish_ok_p(s, used_nc):
    ref = nth(0, s)
    return (
        (
            (
                (
                    xa_be_leaf_ub_size_ok_p(xa_be_leaf_ub_mk_unpriv(ref))
                    if al_truthy(xa_be_leaf_ub_final_ok_p(ref))
                    else None
                )
                if al_truthy((True if (not al_truthy(used_nc)) else xa_be_leaf_ub_r8nc_profitable_p(ref)))
                else None
            )
            if (xa_list_len(ref.get("order")) <= xa_be_leaf_ub_max_blks())
            else None
        )
        if (nth(3, s) > 0)
        else None
    )

# Untagging passes of the final round f, after R6final and before R9g/R9 so division witnesses are computed on the
# untagged IR: R11p raw `c-ptr` carriers, R12 shift-pair cancellation to a fixpoint, R13 scaled induction-variable
# descale. They draw on their own attempt counter (the global budget is restored afterwards), and
# `xa-be-leaf-ub-finish` falls back to the tail without them when the untagged completion fails any check, so they
# never turn a qualifying clone into a decline.
def xa_be_leaf_ub_untag(s, f, g):
    return xa_be_leaf_ub_untag_rest(xa_be_leaf_ub_untag_r11p(s, f), s, f, g)

# The R11p transactions of the untagging passes (shared by both variants of `xa-be-leaf-ub-finish-loopraw`).
def xa_be_leaf_ub_untag_r11p(s, f):
    return xa_be_leaf_ub_try_each(s, f, sym("r11p"), xa_be_leaf_ub_ptr_params(nth(0, s), (nth(0, s)).get("params"), None))

# The untagging passes after R11p (state s1p) on the pre-untag state s. The loop-raw variant (g) stops right after
# R14 when R14 applied nothing: its caller then discards it.
def xa_be_leaf_ub_untag_rest(s1p, s, f, g):
    c14 = (
        xa_be_leaf_ub_r14_cands(nth(0, s1p), tail((nth(0, s1p)).get("order")), None)
        if (al_truthy(g) and al_truthy(xa_be_leaf_ub_back_edge_p(nth(0, s1p))))
        else None
    )
    s1 = (s1p if (c14 is None) else xa_be_leaf_ub_try_each(s1p, f, sym("r14"), c14))
    if (al_truthy(g) and (not al_truthy(xa_be_leaf_ub_rule_in_p(nth(1, s1), sym("r14"))))):
        return [nth(0, s1), nth(1, s1), nth(2, s1), nth(3, s)]
    else:
        s2 = xa_be_leaf_ub_r12_fix(s1, f, (8 if al_truthy(g) else 4), g)
        c13 = xa_be_leaf_ub_iv8_cands(nth(0, s2), tail((nth(0, s2)).get("order")), None)
        s3 = (s2 if (c13 is None) else xa_be_leaf_ub_try_each_w(s2, f, sym("r13"), c13))
        return [nth(0, s3), nth(1, s3), nth(2, s3), nth(3, s)]

# `xa-be-leaf-ub-try-each` that warms the cached analysis before every attempt (a no-op unless the previous success
# dirtied it), so a failed attempt never discards a freshly computed analysis and the next one recomputes it. The
# analysis is computed on the same program state the validator's replay computes it on (failed attempts change
# nothing), so search and replay decide identically.
def xa_be_leaf_ub_try_each_w(s, rnd, rule, xs):
    if ((xs is None) or (nth(3, s) <= 0)):
        return s
    else:
        return xa_be_leaf_ub_try_each_w(xa_be_leaf_ub_try(xa_be_leaf_ub_warm(s), [rnd, rule, head(xs)]), rnd, rule, tail(xs))

# `val` parameters of non-entry blocks (R14 seeds), block order.
def xa_be_leaf_ub_r14_cands(ref, ns, acc):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_r14_cands(ref, tail(ns), xa_be_leaf_ub_r14_ps(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(ns))), acc))

def xa_be_leaf_ub_r14_ps(ps, acc):
    if (ps is None):
        return acc
    elif al_equal(str(xa_air_v_param_type(head(ps))), "val"):
        return xa_be_leaf_ub_r14_ps(tail(ps), cons(head(head(ps)), acc))
    else:
        return xa_be_leaf_ub_r14_ps(tail(ps), acc)

# Function parameters still carrying `tagged-56-ptr` (R11p candidates), in parameter order.
def xa_be_leaf_ub_ptr_params(ref, ps, acc):
    if (ps is None):
        return reverse(acc)
    elif al_equal(ref.get("tags").get(head(head(ps))), "tagged-56-ptr"):
        return xa_be_leaf_ub_ptr_params(ref, tail(ps), cons(head(head(ps)), acc))
    else:
        return xa_be_leaf_ub_ptr_params(ref, tail(ps), acc)

# `i64` parameters of non-entry blocks read by some `(l.sar p (i 3))` (R13 seeds), block order.
def xa_be_leaf_ub_iv8_cands(ref, ns, acc):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_iv8_cands(ref, tail(ns), xa_be_leaf_ub_iv8_ps(ref, xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(ns))), acc))

def xa_be_leaf_ub_iv8_ps(ref, ps, acc):
    if (ps is None):
        return acc
    elif (al_equal(str(xa_air_v_param_type(head(ps))), "i64") and
        al_truthy(xa_be_leaf_ub_sar3_site_p(xa_be_leaf_rw_sites(ref, head(head(ps))), head(head(ps))))):
        return xa_be_leaf_ub_iv8_ps(ref, tail(ps), cons(head(head(ps)), acc))
    else:
        return xa_be_leaf_ub_iv8_ps(ref, tail(ps), acc)

def xa_be_leaf_ub_sar3_site_p(ss, n):
    if (ss is None):
        return None
    elif (al_eq(nth(1, head(ss)), sym("inst")) and
        al_equal(xa_be_leaf_rw_op(nth(2, head(ss))), "l.sar") and
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(nth(2, head(ss)), 0), n)) and
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(nth(2, head(ss)), 1), 3))):
        return True
    else:
        return xa_be_leaf_ub_sar3_site_p(tail(ss), n)

# True when some operand of os is an `l.sar` or `l.shr` result (an R12 mask-arm candidate).
def xa_be_leaf_ub_r12_shr_read_p(ref, os):
    if (os is None):
        return None
    elif al_truthy((
        lambda y:
            (
                al_or(xa_be_leaf_rw_dop(ref, y, "l.sar"), lambda: xa_be_leaf_rw_dop(ref, y, "l.shr"))
                if al_truthy(y)
                else None
            )
    )(xa_be_leaf_rw_vname(head(os)))):
        return True
    else:
        return xa_be_leaf_ub_r12_shr_read_p(ref, tail(os))

# R12 passes to a fixpoint (at most fuel passes), each over the candidates of the current ref; an R12g pass starts with
# an explicit `R12w` analysis refresh (a script step, so the replay refreshes at the same point), because R12g's
# distributions keep the cached analysis within a pass, and a g fixpoint that ends with an R12g step after its last
# `R12w` (stopped by fuel or budget, or by a pass with no candidates) closes with one more `R12w`, budget or not, so the
# later rules never read an analysis older than the last R12g step.
def xa_be_leaf_ub_r12_fix(s, rnd, fuel, g):
    cs = (
        None
        if (nth(3, s) <= 0)
        else xa_be_leaf_ub_r12_cands(nth(0, s), (nth(0, s)).get("order"), None, g)
    )
    s0 = (
        xa_be_leaf_ub_try([nth(0, s), nth(1, s), None, nth(3, s)], [rnd, sym("r12w")])
        if (al_truthy(g) and al_truthy(cs))
        else [nth(0, s), nth(1, s), None, nth(3, s)]
    )
    s1 = (
        s0
        if (cs is None)
        else xa_be_leaf_ub_try_each_w([nth(0, s0), nth(1, s0), None, nth(3, s0)], rnd, (sym("r12g") if al_truthy(g) else sym("r12")), cs)
    )
    if ((not al_truthy(nth(2, s1))) or (fuel <= 1) or (nth(3, s1) <= 0)):
        s2 = (
            xa_be_leaf_ub_r12w_close(s1, rnd)
            if (al_truthy(g) and al_truthy(xa_be_leaf_ub_r12w_pending_p(nth(1, s1))))
            else s1
        )
        return [nth(0, s2), nth(1, s2), al_or(nth(2, s), lambda: nth(2, s1)), nth(3, s2)]
    else:
        return xa_be_leaf_ub_r12_fix([nth(0, s1), nth(1, s1), True, nth(3, s1)], rnd, al_wrap((fuel - 1)), g)

# True when script sc (newest step first) has an R12g step after its last R12w step: the cached analysis predates it.
def xa_be_leaf_ub_r12w_pending_p(sc):
    if (sc is None):
        return None
    elif al_eq(nth(1, head(sc)), sym("r12w")):
        return None
    elif al_eq(nth(1, head(sc)), sym("r12g")):
        return True
    else:
        return xa_be_leaf_ub_r12w_pending_p(tail(sc))

# Close an R12g fixpoint with an `R12w` refresh step regardless of the remaining budget, through the shared step
# dispatcher (R12w only marks the analysis dirty and cannot fail; the replay applies it at the same point).
def xa_be_leaf_ub_r12w_close(s, rnd):
    step = [rnd, sym("r12w")]
    return [xa_be_leaf_ub_step(nth(0, s), step), cons(step, nth(1, s)), nth(2, s), nth(3, s)]

# Destinations of `l.sar`/`l.shr`/`l.add`/`l.sub`/compare instructions reading a `(l.shl x (i a))` word and of `l.shl` instructions
# reading a `(l.sar x (i a))` word, `a <= 3` (R12 candidates), block order.
def xa_be_leaf_ub_r12_cands(ref, ns, acc, g):
    if (ns is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_r12_cands(ref, tail(ns), xa_be_leaf_ub_r12_is(ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))), acc, g), g)

def xa_be_leaf_ub_r12_is(ref, is_, acc, g):
    if (is_ is None):
        return acc
    elif al_truthy((
        lambda op:
            (
                al_or(
                    (
                        xa_be_leaf_ub_r12_reads_p(ref, xa_air_inst_args(head(is_)))
                        if al_truthy((
                            True
                            if al_equal(op, "l.sar")
                            else (
                                True
                                if al_equal(op, "l.shr")
                                else (
                                    True
                                    if al_equal(op, "l.add")
                                    else (
                                        True
                                        if al_equal(op, "l.sub")
                                        else al_or(
                                            xa_be_leaf_iv_cmp_op_p(op),
                                            lambda: (xa_be_x64_leaf_in_p(op, ["l.and", "l.or", "l.xor"]) if al_truthy(g) else None)
                                        )
                                    )
                                )
                            )
                        ))
                        else None
                    ),
                    lambda: al_or(
                        (
                            (
                                xa_be_leaf_ub_r12_shr_read_p(ref, xa_air_inst_args(head(is_)))
                                if al_equal(op, "l.and")
                                else None
                            )
                            if al_truthy(g)
                            else None
                        ),
                        lambda: (
                            xa_be_leaf_rw_sar_src(ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(head(is_), 0)))
                            if al_equal(op, "l.shl")
                            else None
                        )
                    )
                )
                if al_truthy(xa_be_leaf_rw_d0(head(is_)))
                else None
            )
    )(xa_be_leaf_rw_op(head(is_)))):
        return xa_be_leaf_ub_r12_is(ref, tail(is_), cons(xa_be_leaf_rw_d0(head(is_)), acc), g)
    else:
        return xa_be_leaf_ub_r12_is(ref, tail(is_), acc, g)

def xa_be_leaf_ub_r12_reads_p(ref, os):
    if (os is None):
        return None
    elif al_truthy(xa_be_leaf_rw_shl_src(ref, xa_be_leaf_rw_vname(head(os)))):
        return True
    else:
        return xa_be_leaf_ub_r12_reads_p(ref, tail(os))

# Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
# memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
def xa_be_leaf_ub_op_ok_p(op):
    return al_or(
        xa_be_x64_leaf_air_op_ok_p(op),
        lambda: xa_be_x64_leaf_in_p(
            op,
            [
                "l.fadd",
                "l.fsub",
                "l.fmul",
                "l.fdiv",
                "l.fsqrt",
                "l.ffloor",
                "l.fceil",
                "l.ftrunc",
                "l.fmin",
                "l.fmax",
                "l.fcmp",
                "l.cvt.f64.i64",
                "l.bitcast",
                "l.i64.to.ptr",
                "l.load",
                "l.loadx",
                "l.store",
                "l.storex",
                "l.memcpy",
                "l.cvt.f64.f32",
                "l.cvt.f32.f64",
                "l.umulh",
                "l.mulh",
                "l.add.c",
                "l.sub.c",
                "l.add.ovf",
                "l.sub.ovf",
                "l.mul.ovf",
                "l.sdiv",
                "l.srem",
                "l.udiv",
                "l.urem"
            ]
        )
    )

# True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`).
def xa_be_leaf_ub_ptr_p(ref, o):
    return al_bool((not (xa_be_leaf_rw_dop(ref, xa_be_leaf_rw_vname(o), "l.i64.to.ptr") is None)))

# Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
# bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
# `"u32"` on a division; overflow/division destinations `i64`.
def xa_be_leaf_ub_inst_ok_p(ref, i):
    op = xa_be_leaf_rw_op(i)
    a0 = xa_be_leaf_rw_arg(i, 0)
    as_ = xa_air_inst_args(i)
    return (
        ((
            (
                (xa_be_leaf_iv_fix_p(nth(1, a0)) if al_eq(head(a0), sym("imm-i")) else None)
                if pairp(a0)
                else None
            )
            if al_equal(xa_be_leaf_rw_dty(i), "val")
            else None
        ) if al_equal(op, "h.const") else ((
            (
                (
                    xa_be_leaf_ub_ptr_p(ref, xa_be_leaf_rw_arg(i, 1))
                    if al_truthy(member(str(nth(1, a0)), ["i8", "i16", "i32", "i64", "f32", "f64"]))
                    else None
                )
                if al_eq(head(a0), sym("imm-type"))
                else None
            )
            if pairp(a0)
            else None
        ) if (al_equal(op, "l.load") or
            al_equal(op, "l.loadx") or
            al_equal(op, "l.store") or
            al_equal(op, "l.storex")) else ((
            (
                (
                    (
                        pairp(nth(2, as_)) and
                        (
                            al_eq(head(nth(2, as_)), sym("imm-i")) and
                            (al_bool((nth(1, nth(2, as_)) >= 0)) and al_bool((nth(1, nth(2, as_)) <= 64)))
                        )
                    )
                    if al_truthy(xa_be_leaf_ub_ptr_p(ref, nth(1, as_)))
                    else None
                )
                if al_truthy(xa_be_leaf_ub_ptr_p(ref, nth(0, as_)))
                else None
            )
            if al_num_eq(xa_list_len(as_), 3)
            else None
        ) if al_equal(op, "l.memcpy") else ((
            lambda c:
                (al_equal(str(tail(c)), "ffi") if al_truthy(c) else None)
        )(xa_air_v_get_attr(xa_air_inst_attrs(i), "cap")) if al_equal(op, "l.i64.to.ptr") else ((
            al_equal(xa_be_leaf_rw_dty(i), "i64") and
            al_bool((xa_air_v_get_attr(xa_air_inst_attrs(i), "u32") is None))
        ) if al_truthy(xa_be_x64_leaf_in_p(op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) else True)))))
        if al_truthy(xa_be_leaf_ub_op_ok_p(op))
        else None
    )

# Every instruction of every block satisfies its obligation.
def xa_be_leaf_ub_insts_ok_p(ref, ns):
    if (ns is None):
        return True
    elif al_truthy(xa_be_leaf_ub_is_ok_p(ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))))):
        return xa_be_leaf_ub_insts_ok_p(ref, tail(ns))
    else:
        return None

def xa_be_leaf_ub_is_ok_p(ref, is_):
    if (is_ is None):
        return True
    elif al_truthy(xa_be_leaf_ub_inst_ok_p(ref, head(is_))):
        return xa_be_leaf_ub_is_ok_p(ref, tail(is_))
    else:
        return None

# Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
# `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
def xa_be_leaf_ub_terms_ok_p(ref, ns, tch):
    if (ns is None):
        return True
    elif al_truthy((
        lambda b:
            (
                lambda op:
                    al_or(
                        member(op, ["jump", "br", "switch", "ret"]),
                        lambda: (
                            al_bool((not (head(ns) in tch)))
                            if al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b)))
                            else None
                        )
                    )
            )(xa_be_leaf_rw_top(b))
    )(xa_be_leaf_rw_blk(ref, head(ns)))):
        return xa_be_leaf_ub_terms_ok_p(ref, tail(ns), tch)
    else:
        return None

# Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
# `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
def xa_be_leaf_ub_vals_fx_p(ref, an, ns):
    if (ns is None):
        return True
    elif al_truthy(xa_be_leaf_ub_blk_vals_fx_p(ref, an, head(ns))):
        return xa_be_leaf_ub_vals_fx_p(ref, an, tail(ns))
    else:
        return None

def xa_be_leaf_ub_blk_vals_fx_p(ref, an, bn):
    b = xa_be_leaf_rw_blk(ref, bn)
    return (
        xa_be_leaf_ub_names_fx_p(an, bn, xa_be_leaf_ub_val_dsts(xa_be_leaf_rb_insts(b), None))
        if al_truthy(xa_be_leaf_ub_names_fx_p(an, bn, xa_be_leaf_ub_val_names(xa_be_leaf_rb_params(b), None)))
        else None
    )

def xa_be_leaf_ub_val_names(ps, acc):
    if (ps is None):
        return acc
    elif al_equal(str(xa_air_v_param_type(head(ps))), "val"):
        return xa_be_leaf_ub_val_names(tail(ps), cons(head(head(ps)), acc))
    else:
        return xa_be_leaf_ub_val_names(tail(ps), acc)

def xa_be_leaf_ub_val_dsts(is_, acc):
    if (is_ is None):
        return acc
    else:
        return xa_be_leaf_ub_val_dsts(tail(is_), xa_be_leaf_ub_val_names(xa_air_inst_dsts(head(is_)), acc))

def xa_be_leaf_ub_names_fx_p(an, bn, ns):
    if (ns is None):
        return True
    elif al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(an, bn, [sym("var"), head(ns)]))):
        return xa_be_leaf_ub_names_fx_p(an, bn, tail(ns))
    else:
        return None

# Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
# `i64` for `raw-u64-mod`/`raw-bool`/`raw-ptr56`, `f64` for `raw-f64`.
def xa_be_leaf_ub_tags_ok_p(ref, ps):
    if (ps is None):
        return True
    elif al_truthy((
        lambda tg, ty:
            (al_equal(ty, "val") if al_truthy(member(tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"])) else (al_equal(ty, "i64") if al_truthy(member(tg, ["raw-u64-mod", "raw-bool", "raw-ptr56"])) else (al_equal(ty, "f64") if al_equal(tg, "raw-f64") else None)))
    )(ref.get("tags").get(head(head(ps))), str(xa_air_v_param_type(head(ps))))):
        return xa_be_leaf_ub_tags_ok_p(ref, tail(ps))
    else:
        return None

# True when ref contains a `(trap "leaf_bail")`.
def xa_be_leaf_ub_has_bail_p(ref, ns):
    if (ns is None):
        return None
    elif al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(ref, head(ns))))):
        return True
    else:
        return xa_be_leaf_ub_has_bail_p(ref, tail(ns))

# True when some instruction of ref is `l.i64.to.ptr`.
def xa_be_leaf_ub_has_i2p_p(ref):
    return pairp(xa_be_leaf_ub_insts_where(ref, ref.get("order"), ["l.i64.to.ptr"], None, None))

# Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
# tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
# return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
def xa_be_leaf_ub_final_ok_p(ref):
    ra = xa_be_leaf_rw_an(ref)
    ref1 = head(ra)
    an = tail(ra)
    ns = ref1.get("order")
    return (
        (
            (
                (
                    (
                        (
                            (
                                True
                                if (not al_truthy(xa_be_leaf_ub_has_i2p_p(ref1)))
                                else xa_air_cap_allowed_p(xa_air_cap_bit("ffi"), (lambda c: (0 if (c is None) else c))(ref1.get("caps")))
                            )
                            if al_truthy(xa_be_leaf_ub_vals_fx_p(ref1, an, ns))
                            else None
                        )
                        if al_truthy(xa_be_leaf_ub_terms_ok_p(ref1, ns, xa_be_leaf_rw_touched(ref1)))
                        else None
                    )
                    if al_truthy(xa_be_leaf_ub_insts_ok_p(ref1, ns))
                    else None
                )
                if al_equal(ref1.get("rets"), [xa_be_leaf_rw_uniform_ret(ref1.get("cret"))])
                else None
            )
            if al_truthy(xa_be_leaf_ub_tags_ok_p(ref1, ref1.get("params")))
            else None
        )
        if (not al_eq(an, sym("fail")))
        else None
    )

# Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`).
def xa_be_leaf_ub_used_eff(f):
    blks = xa_air_fn_blocks(f)
    res = xa_air_v_caps_eff_blks(
        blks,
        0,
        xa_air_v_nblks(blks),
        None,
        xa_air_fn_caps(f),
        {},
        xa_air_fn_name(f),
        0,
        None
    )
    cfg = xa_be_leaf_iv_cfg(f)
    rpo = (None if al_eq(cfg, sym("fail")) else xa_be_leaf_iv_rpo(cfg))
    pos = xa_be_leaf_iv_rpo_pos(rpo, 0, {})
    loop_p = (xa_be_leaf_ub_retreat_p(cfg, rpo, pos) if (not al_eq(cfg, sym("fail"))) else None)
    return (head(res) | (
        64
        if (al_truthy(loop_p) and (xa_air_v_has_attr_p(xa_air_fn_attrs(f), "total") is None))
        else 0
    ))

def xa_be_leaf_ub_retreat_p(cfg, rpo, pos):
    if (rpo is None):
        return None
    elif al_truthy(xa_be_leaf_ub_retreat_rs(xa_be_leaf_iv_succs(cfg, head(rpo)), head(rpo), pos)):
        return True
    else:
        return xa_be_leaf_ub_retreat_p(cfg, tail(rpo), pos)

def xa_be_leaf_ub_retreat_rs(rs, b, pos):
    if (rs is None):
        return None
    elif (pos.get(nth(1, head(rs))) <= pos.get(b)):
        return True
    else:
        return xa_be_leaf_ub_retreat_rs(tail(rs), b, pos)

# Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
# `"no-tc"` / `"noguard"`.
def xa_be_leaf_ub_mk_unpriv(ref):
    f0 = xa_be_leaf_rw_to_fn(ref)
    ue = xa_be_leaf_ub_used_eff(f0)
    return xa_air_mk_fn(
        xa_air_fn_name(f0),
        xa_air_fn_params(f0),
        xa_air_fn_rets(f0),
        ue,
        xa_air_fn_caps(f0),
        xa_air_fn_blocks(f0),
        xa_air_fn_valtbl(f0),
        xa_air_fn_valord(f0),
        xa_air_fn_blkidx(f0),
        xa_air_fn_attrs(f0)
    )

# Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded).
def xa_be_leaf_ub_inst_key(i):
    return [xa_air_inst_dsts(i), str(xa_air_inst_op(i)), xa_air_inst_args(i), xa_air_inst_attrs(i)]

def xa_be_leaf_ub_term_key(tm):
    return [str(xa_air_term_op(tm)), xa_air_term_args(tm)]

def xa_be_leaf_ub_insts_key(is_, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_insts_key(is_, al_wrap((i + 1)), n, cons(xa_be_leaf_ub_inst_key(xa_air_v_inst_at(is_, i)), acc))

def xa_be_leaf_ub_blk_key(b):
    return [
        xa_air_blk_name(b),
        xa_air_blk_params(b),
        xa_be_leaf_ub_insts_key(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), None),
        xa_be_leaf_ub_term_key(xa_air_blk_term(b)),
        xa_air_blk_attrs(b)
    ]

def xa_be_leaf_ub_blks_key(bs, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_blks_key(bs, al_wrap((i + 1)), n, cons(xa_be_leaf_ub_blk_key(xa_air_v_blk_at(bs, i)), acc))

# Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
# every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
def xa_be_leaf_ub_fn_equal_p(a, b):
    return (
        (
            (
                (
                    (
                        (
                            (
                                lambda ba, bb:
                                    (
                                        al_bool(al_num_eq(xa_air_v_nblks(ba), xa_air_v_nblks(bb))) and
                                        al_equal(xa_be_leaf_ub_blks_key(ba, 0, xa_air_v_nblks(ba), None), xa_be_leaf_ub_blks_key(bb, 0, xa_air_v_nblks(bb), None))
                                    )
                            )(xa_air_fn_blocks(a), xa_air_fn_blocks(b))
                            if al_equal(xa_air_fn_caps(a), xa_air_fn_caps(b))
                            else None
                        )
                        if al_equal(xa_air_fn_effects(a), xa_air_fn_effects(b))
                        else None
                    )
                    if al_equal(xa_air_fn_attrs(a), xa_air_fn_attrs(b))
                    else None
                )
                if al_equal(xa_air_fn_rets(a), xa_air_fn_rets(b))
                else None
            )
            if al_equal(xa_air_fn_params(a), xa_air_fn_params(b))
            else None
        )
        if al_equal(str(xa_air_fn_name(a)), str(xa_air_fn_name(b)))
        else None
    )

# Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions.
def xa_be_leaf_ub_effects(is_, i, n, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = xa_air_v_inst_at(is_, i)
        return xa_be_leaf_ub_effects(is_, al_wrap((i + 1)), n, (
            cons(cons(xa_be_leaf_rw_op(ins), xa_be_leaf_rw_d0(ins)), acc)
            if al_truthy(xa_be_leaf_rw_effect_op_p(xa_be_leaf_rw_op(ins)))
            else acc
        ))

# Suffix non-nil destination names of effect list es with sfx (preserving destination-less stores verbatim).
def xa_be_leaf_ub_eff_sfx(es, sfx, acc):
    if (es is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_eff_sfx(tail(es), sfx, cons(cons(head(head(es)), ((tail(head(es)) + sfx) if al_truthy(tail(head(es))) else None)), acc))

# Seed expected effect map `bn -> effects(bn)` from fn-pre blocks.
def xa_be_leaf_ub_eff_init(bs, i, n, em):
    if (i >= n):
        return em
    else:
        b = xa_air_v_blk_at(bs, i)
        return xa_be_leaf_ub_eff_init(bs, al_wrap((i + 1)), n, map_put(em, xa_air_blk_name(b), xa_be_leaf_ub_effects(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), None)))

# Duplicate origin effect trace into each R0 split copy with its suffix.
def xa_be_leaf_ub_eff_r0(orig, copies, base, em):
    if (copies is None):
        return em
    else:
        c = head(copies)
        sfx = al_sub(c, al_len(orig), al_len(c))
        return xa_be_leaf_ub_eff_r0(orig, tail(copies), base, map_put(em, c, xa_be_leaf_ub_eff_sfx(base, sfx, None)))

# Replay chronological (oldest-first) log entries onto `(em . r8)` in O((|log| + total_split_copies) * max_blk_eff)
# (plus constant work per entry/copy when traces are empty; each `R0` entry fans out across all split copies in that
# entry, and the 4096-inst pre-unbox cap bounds input instructions rather than total copied trace volume): tracks exact
# ordered effects per block across R0 splits, R8 bailouts, R10m merges, fresh R6 blocks, and 4-tuple deletions;
# returns 'fail if any merge or deletion misses a block/effect.
def xa_be_leaf_ub_eff_replay(es, em, r8):
    if (es is None):
        return cons(em, r8)
    else:
        e = head(es)
        tag = (nth(0, e) if pairp(e) else None)
        if (al_eq(tag, sym("r0")) and pairp(nth(2, e))):
            if (not (nth(1, e) in em)):
                return sym("fail")
            else:
                return xa_be_leaf_ub_eff_replay(tail(es), map_del(xa_be_leaf_ub_eff_r0(nth(1, e), nth(2, e), em.get(nth(1, e)), em), nth(1, e)), r8)
        elif ((al_eq(tag, sym("r0")) and al_eq(nth(2, e), sym("bail"))) or al_eq(tag, sym("r6ok"))):
            return xa_be_leaf_ub_eff_replay(tail(es), map_put(em, nth(1, e), None), r8)
        elif al_eq(tag, sym("r8")):
            return xa_be_leaf_ub_eff_replay(tail(es), map_put(em, nth(1, e), None), map_put(r8, nth(1, e), True))
        elif al_eq(tag, sym("r10m")):
            if ((not (nth(1, e) in em)) or (not (nth(2, e) in em))):
                return sym("fail")
            else:
                return xa_be_leaf_ub_eff_replay(tail(es), map_del(map_put(em, nth(1, e), xa_append_fast(em.get(nth(1, e)), em.get(nth(2, e)))), nth(2, e)), r8)
        elif al_eq(tag, sym("r5u64add")):
            bn = (nth(1, e) if pairp(tail(e)) else None)
            if (not (al_num_eq(xa_list_len(e), 5) and
                (al_equal(nth(3, e), "l.urem") or al_equal(nth(3, e), "l.udiv")) and
                al_eq(nth(4, e), sym("add")) and
                (bn in em))):
                return sym("fail")
            else:
                return xa_be_leaf_ub_eff_replay(tail(es), map_put(em, bn, xa_append_fast(em.get(bn), [cons(nth(3, e), nth(2, e))])), r8)
        elif al_eq(tag, sym("r9g")):
            dbn = nth(1, e)
            okn = nth(2, e)
            bln = nth(3, e)
            dn = nth(4, e)
            sp = (
                xa_be_leaf_ub_eff_split(em.get(dbn), dn, None)
                if ((dbn in em) and (not (okn in em)) and (not (bln in em)))
                else None
            )
            if (sp is None):
                return sym("fail")
            else:
                return xa_be_leaf_ub_eff_replay(tail(es), map_put(map_put(map_put(em, dbn, head(sp)), okn, tail(sp)), bln, None), map_put(r8, bln, True))
        elif (pairp(e) and al_num_eq(xa_list_len(e), 4) and al_truthy(xa_be_leaf_rw_effect_op_p(nth(3, e)))):
            bn = nth(1, e)
            it = cons(nth(3, e), nth(2, e))
            if ((not (bn in em)) or (not al_truthy(member(it, em.get(bn))))):
                return sym("fail")
            else:
                return xa_be_leaf_ub_eff_replay(tail(es), map_put(em, bn, xa_be_leaf_rw_list_rm(em.get(bn), it)), r8)
        else:
            return xa_be_leaf_ub_eff_replay(tail(es), em, r8)

# Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: replays the log
# chronologically over `fn-pre`'s per-block effect traces (handling R0 splits, R8 bailouts, R10m merges, and every
# logged footprint deletion) and requires every surviving clone block to match its exact ordered effect list.
def xa_be_leaf_ub_effects_ok_p(fn_pre, lfn, log):
    pb = xa_air_fn_blocks(fn_pre)
    em0 = xa_be_leaf_ub_eff_init(pb, 0, xa_air_v_nblks(pb), {})
    rep = xa_be_leaf_ub_eff_replay(reverse(log), em0, {})
    lb = xa_air_fn_blocks(lfn)
    if al_eq(rep, sym("fail")):
        return None
    else:
        return xa_be_leaf_ub_effects_chk(head(rep), tail(rep), lb, 0, xa_air_v_nblks(lb))

def xa_be_leaf_ub_blk_index(bs, i, m):
    if (i >= xa_air_v_nblks(bs)):
        return m
    else:
        return xa_be_leaf_ub_blk_index(bs, al_wrap((i + 1)), map_put(m, xa_air_blk_name(xa_air_v_blk_at(bs, i)), xa_air_v_blk_at(bs, i)))

def xa_be_leaf_ub_effects_chk(em, r8, lb, i, n):
    if (i >= n):
        return True
    else:
        b = xa_air_v_blk_at(lb, i)
        bn = xa_air_blk_name(b)
        le = xa_be_leaf_ub_effects(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), None)
        return (
            (
                (
                    xa_be_leaf_ub_effects_chk(em, r8, lb, al_wrap((i + 1)), n)
                    if al_truthy((True if (not (bn in r8)) else xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b))))
                    else None
                )
                if al_equal(em.get(bn), le)
                else None
            )
            if (bn in em)
            else None
        )

# Split effect list `es` at the first `(op . dn)` entry: returns `(pre . post)` or nil.
def xa_be_leaf_ub_eff_split(es, dn, pre):
    if (es is None):
        return None
    elif al_equal(tail(head(es)), dn):
        return cons(reverse(pre), es)
    else:
        return xa_be_leaf_ub_eff_split(tail(es), dn, cons(head(es), pre))

# Single O(|log|) pass building `(mm rm r0s r8m)` maps for O(N + |log|) exit accounting.
def xa_be_leaf_ub_exit_maps(es, mm, rm, r0s, r8m):
    if (es is None):
        return [mm, rm, r0s, r8m]
    else:
        e = head(es)
        tag = (nth(0, e) if pairp(e) else None)
        if al_eq(tag, sym("r10m")):
            return xa_be_leaf_ub_exit_maps(tail(es), map_put(mm, nth(2, e), nth(1, e)), rm, r0s, r8m)
        elif al_eq(tag, sym("r9g")):
            return xa_be_leaf_ub_exit_maps(tail(es), map_put(mm, nth(1, e), nth(2, e)), rm, r0s, map_put(r8m, nth(3, e), True))
        elif al_eq(tag, sym("prune")):
            return xa_be_leaf_ub_exit_maps(tail(es), mm, map_put(rm, nth(1, e), True), r0s, r8m)
        elif (al_eq(tag, sym("r0")) and pairp(nth(2, e))):
            return xa_be_leaf_ub_exit_maps(tail(es), mm, map_put(rm, nth(1, e), True), map_put(r0s, nth(1, e), True), r8m)
        elif al_eq(tag, sym("r8")):
            return xa_be_leaf_ub_exit_maps(tail(es), mm, rm, r0s, map_put(r8m, nth(1, e), True))
        else:
            return xa_be_leaf_ub_exit_maps(tail(es), mm, rm, r0s, r8m)

# Follow R10m owner chain with path-compression memoization (`(owner . memo1)`), bounded at 1024 hops.
def xa_be_leaf_ub_owner_memo(mm, memo, bn):
    if (bn in memo):
        return cons(memo.get(bn), memo)
    else:
        return xa_be_leaf_ub_owner_walk(mm, memo, bn, None, 1024)

def xa_be_leaf_ub_owner_walk(mm, memo, cur, trail, fuel):
    if (cur in memo):
        return cons(memo.get(cur), xa_be_leaf_ub_memo_fill(memo, trail, memo.get(cur)))
    elif (fuel <= 0):
        return cons(cur, memo)
    elif (not (cur in mm)):
        return cons(cur, xa_be_leaf_ub_memo_fill(memo, cons(cur, trail), cur))
    else:
        return xa_be_leaf_ub_owner_walk(mm, memo, mm.get(cur), cons(cur, trail), al_wrap((fuel - 1)))

def xa_be_leaf_ub_memo_fill(memo, trail, root):
    if (trail is None):
        return memo
    else:
        return xa_be_leaf_ub_memo_fill(map_put(memo, head(trail), root), tail(trail), root)

# Exit accounting (Section 3.4 (b)), O(N + |log|): every `ret` / `trap` exit block of fn-pre appears in the clone
# in the same (or R10m-merged owning) block (`ret` stays `ret` or becomes R6 `br`; `trap` becomes R8
# `(trap "leaf_bail")`), or the log proves its block removed; non-exit blocks skip owner walks.
def xa_be_leaf_ub_exits_ok_p(fn_pre, lfn, log):
    ems = xa_be_leaf_ub_exit_maps(reverse(log), {}, {}, {}, {})
    return xa_be_leaf_ub_exits_blks(xa_air_fn_blocks(fn_pre), 0, xa_be_leaf_ub_blk_index(xa_air_fn_blocks(lfn), 0, {}), nth(0, ems), nth(1, ems), nth(2, ems), nth(3, ems), {})

def xa_be_leaf_ub_exits_blks(bs, i, lm, mm, rm, r0s, r8m, memo):
    if (i >= xa_air_v_nblks(bs)):
        return True
    else:
        b = xa_air_v_blk_at(bs, i)
        op = str(xa_air_term_op(xa_air_blk_term(b)))
        if (not (al_equal(op, "ret") or al_equal(op, "trap"))):
            return xa_be_leaf_ub_exits_blks(bs, al_wrap((i + 1)), lm, mm, rm, r0s, r8m, memo)
        else:
            bn = xa_air_blk_name(b)
            om = xa_be_leaf_ub_owner_memo(mm, memo, bn)
            ow = head(om)
            memo1 = tail(om)
            c = (lm.get(ow) if (ow in lm) else None)
            cop = (str(xa_air_term_op(xa_air_blk_term(c))) if al_truthy(c) else "")
            return (
                xa_be_leaf_ub_exits_blks(bs, al_wrap((i + 1)), lm, mm, rm, r0s, r8m, memo1)
                if al_truthy(((al_bool((bn in rm)) or (al_bool((ow in rm)) or al_bool((bn in r0s)))) if (c is None) else ((
                    True
                    if al_equal(cop, "ret")
                    else (
                        True
                        if al_equal(cop, "br")
                        else (al_bool((ow in r8m)) if al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(c))) else None)
                    )
                ) if al_equal(op, "ret") else (
                    (True if (ow in r8m) else xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b)))
                    if al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(c)))
                    else None
                ))))
                else None
            )

# Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove.
def xa_be_leaf_ub_replay(ref, steps):
    if (steps is None):
        return ref
    else:
        r = xa_be_leaf_ub_step(ref, head(steps))
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_ub_replay(r, tail(steps))

# Build packed module static-data descriptor `#(leaf-mod-data v-data-map bigs-map)` from `(xa-air-mod-data lmod)`
# for pre-unbox AIR verification and R1b constant-BigInt folding (unprivileged only; malformed data returns nil).
def xa_be_leaf_mod_data_pack(mod_data):
    if (mod_data is None):
        return None
    else:
        vr = xa_air_v_build_data_map_opts(mod_data, {}, None, None)
        if (not (tail(vr) is None)):
            return None
        else:
            return [sym("leaf-mod-data"), head(vr), xa_be_leaf_mod_bigs(mod_data, {})]

def xa_be_leaf_mod_bigs(ds, m):
    if (ds is None):
        return m
    else:
        d = head(ds)
        lbl = str(nth(0, d))
        kind = str(nth(1, d))
        pl = (nth(2, d) if (pairp(tail(d)) and pairp(tail(tail(d)))) else None)
        return xa_be_leaf_mod_bigs(tail(ds), (
            map_put(m, lbl, pl)
            if (al_equal(kind, "bigint") and
                numberp(pl) and
                (not f64p(pl)) and
                (not al_truthy(xa_be_leaf_iv_fix_p(pl))))
            else m
        ))

def xa_be_leaf_md_vdm(md):
    if (vecp(md) and al_num_eq(al_len(md), 3) and al_eq(md[0], sym("leaf-mod-data"))):
        return md[1]
    else:
        return {}

def xa_be_leaf_md_bigs(md):
    if (vecp(md) and al_num_eq(al_len(md), 3) and al_eq(md[0], sym("leaf-mod-data"))):
        return md[2]
    else:
        return {}

# Extract packed module data from leaf index `idx` (under symbol key `'xa-leaf-mod-data`), or nil.
def xa_be_leaf_idx_mod_data(idx):
    if (mapp(idx) and (sym("xa-leaf-mod-data") in idx)):
        return idx.get(sym("xa-leaf-mod-data"))
    else:
        return None

# Translation validator with optional packed module data `mdata`, returning final replay state `ref` or nil.
def xa_be_leaf_ub_verify_fn_ref_data(fn_pre, lfn_unpriv, cps, cret, script, mdata):
    return xa_be_leaf_ub_verify_fn_ref_from(fn_pre, lfn_unpriv, cps, cret, script, mdata, None)

# The same, with pre `(k . ref-k)` (or nil) the replay of script's first k steps from fn-pre, computed once and shared by
# two scripts with that common prefix (replay is a pure function of the steps, so replaying the rest from ref-k is
# the replay of the whole script).
def xa_be_leaf_ub_verify_fn_ref_from(fn_pre, lfn_unpriv, cps, cret, script, mdata, pre):
    ref = (sym("fail") if (not (al_truthy(xa_be_leaf_ub_pre_size_ok_p(fn_pre)) and
        al_truthy(xa_be_leaf_ub_size_ok_p(lfn_unpriv)))) else ((
        sym("fail")
        if al_eq(tail(pre), sym("fail"))
        else xa_be_leaf_ub_replay(tail(pre), xa_be_leaf_ub_drop(script, head(pre)))
    ) if pairp(pre) else xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn_ex(fn_pre, cps, cret, xa_be_leaf_md_bigs(mdata)), script)))
    if ((not al_eq(ref, sym("fail"))) and
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(lfn_unpriv), "no-tc"))) and
        (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(lfn_unpriv), "noguard"))) and
        al_truthy(xa_be_leaf_ub_final_ok_p(ref)) and
        al_truthy((
            lambda rf:
                (
                    lambda de:
                        (
                            lambda allow:
                                (
                                    lambda ue:
                                        (
                                            (
                                                (
                                                    xa_be_leaf_ub_exits_ok_p(fn_pre, lfn_unpriv, ref.get("log"))
                                                    if al_truthy(xa_be_leaf_ub_effects_ok_p(fn_pre, lfn_unpriv, ref.get("log")))
                                                    else None
                                                )
                                                if al_truthy(xa_be_leaf_ub_fn_equal_p(rf, lfn_unpriv))
                                                else None
                                            )
                                            if al_num_eq((ue & allow), ue)
                                            else None
                                        )
                                )(xa_air_fn_effects(rf))
                        )((de | (288 if al_truthy(xa_be_leaf_ub_has_bail_p(ref, ref.get("order"))) else 0)))
                )((lambda e: (0 if (e is None) else e))(xa_air_fn_effects(fn_pre)))
        )(xa_be_leaf_ub_mk_unpriv(ref)))):
        return ref
    else:
        return None

# Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
# division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
# with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
# division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
# expected copy-chain shape).
def xa_be_leaf_ub_wits(f, nz):
    return xa_be_leaf_ub_wits_b(xa_air_fn_blocks(f), 0, ({} if (nz is None) else nz), None)

def xa_be_leaf_ub_wits_b(bs, i, nz, acc):
    if (i >= xa_air_v_nblks(bs)):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_wits_b(bs, al_wrap((i + 1)), nz, xa_be_leaf_ub_wits_is(xa_air_blk_insts(xa_air_v_blk_at(bs, i)), 0, nz, acc))

def xa_be_leaf_ub_wits_is(is_, k, nz, acc):
    if (k >= xa_air_v_ninsts(is_)):
        return acc
    else:
        ins = xa_air_v_inst_at(is_, k)
        d = xa_be_leaf_rw_d0(ins)
        return xa_be_leaf_ub_wits_is(is_, al_wrap((k + 1)), nz, (
            cons(
                cons(
                    d,
                    (nz.get(d) if (al_truthy(d) and (d in nz) and pairp(nz.get(d))) else cons(sym("none"), None))
                ),
                acc
            )
            if al_truthy(xa_be_x64_leaf_in_p(xa_be_leaf_rw_op(ins), ["l.sdiv", "l.srem", "l.udiv", "l.urem"]))
            else acc
        ))

# Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with data-map `dm` and `allow-leaf-bail-p`.
def xa_be_leaf_ub_verify_air_dm_p(f, dm, allow_leaf_bail_p):
    return head(xa_air_v_verify_fn_opts2(
        f,
        None,
        map_put({}, xa_air_fn_name(f), f),
        (dm if mapp(dm) else {}),
        None,
        allow_leaf_bail_p
    ))

# Verify an AIR function unprivileged against empty data-map (soundness backstop guaranteeing zero `imm-data` survives
# in `lfn-unpriv`; cold/dead static data in `fn-pre` pruned by R1/R8 or deleted by R10 is permitted before search).
def xa_be_leaf_ub_verify_air_p(f, allow_leaf_bail_p):
    return xa_be_leaf_ub_verify_air_dm_p(f, {}, allow_leaf_bail_p)

# Pre-unbox admission caps (paired with O(1) incremental def/use/pred index lookups, O(V + E) worklist touched
# propagation after NON_PRE seed classification, indexed W2 witness lookup, and a `1024 + 12 * (blks + insts)`
# applier-attempt cap; the cap bounds attempts, not per-attempt work such as R1/R8 CFG pruning) and tight post-unbox
# emitted-clone caps (Section 6.3, enforced on `lfn-unpriv` after dead cold-block pruning, DCE, and R10m merging).
def xa_be_leaf_ub_pre_max_blks():
    return 768

def xa_be_leaf_ub_pre_max_insts():
    return 4096

def xa_be_leaf_ub_max_blks():
    return 384

def xa_be_leaf_ub_max_insts():
    return 3072

def xa_be_leaf_ub_ninsts(bs, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_leaf_ub_ninsts(bs, al_wrap((i + 1)), n, al_wrap((acc + xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(bs, i))))))

def xa_be_leaf_ub_pre_size_ok_p(f):
    bs = xa_air_fn_blocks(f)
    nb = xa_air_v_nblks(bs)
    return (
        al_bool((nb <= xa_be_leaf_ub_pre_max_blks())) and
        al_bool((xa_be_leaf_ub_ninsts(bs, 0, nb, 0) <= xa_be_leaf_ub_pre_max_insts()))
    )

def xa_be_leaf_ub_size_ok_p(f):
    bs = xa_air_fn_blocks(f)
    nb = xa_air_v_nblks(bs)
    return (
        al_bool((nb <= xa_be_leaf_ub_max_blks())) and
        al_bool((xa_be_leaf_ub_ninsts(bs, 0, nb, 0) <= xa_be_leaf_ub_max_insts()))
    )

# True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1).
def xa_be_leaf_ub_sig_p(cps, cret):
    return (
        xa_be_leaf_ub_cps_ok_p(cps)
        if al_truthy(xa_be_x64_leaf_in_p(cret, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"]))
        else None
    )

def xa_be_leaf_ub_cps_ok_p(cps):
    if (cps is None):
        return True
    elif al_truthy(xa_be_x64_leaf_in_p(
        xa_be_x64_param_fty(head(cps)),
        ["i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64"]
    )):
        return xa_be_leaf_ub_cps_ok_p(tail(cps))
    else:
        return None

# Collect non-entry `touched == false` blocks still holding an irreducible instruction, non-bail trap, or a NON_PRE
# instruction (such as an un-witnessed slow-path division) that strictly dominates a remaining irreducible block.
# Deepest non-entry `touched == false` strict dominator of any `touched == true` irreducible block in `ibs` (avoids
# bailing a live fast-path `l.alloc` when a sibling slow arm holds `touched == true` irreducible code).
def xa_be_leaf_ub_r8nc_idom_scan(ref, an, ns, tch, ibs, best):
    if (ns is None):
        if al_truthy(best):
            return [best]
        else:
            return None
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        bi = xa_be_leaf_iv_bidx(an, bn)
        hit = (
            (
                (
                    xa_be_leaf_ub_dom_any_tch_p(ref, an, an.get("idom"), bi, tch, ibs)
                    if (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))))
                    else None
                )
                if (not (bn in tch))
                else None
            )
            if al_truthy(bi)
            else None
        )
        return xa_be_leaf_ub_r8nc_idom_scan(ref, an, tail(ns), tch, ibs, (bn if al_truthy(hit) else best))

def xa_be_leaf_ub_dom_any_tch_p(ref, an, idom, bi, tch, ibs):
    if (ibs is None):
        return None
    else:
        ti = head(ibs)
        tn = xa_air_blk_name(xa_air_v_blk_at(an.get("cfg").get("blks"), ti))
        if ((tn in tch) and (not al_num_eq(bi, ti)) and al_truthy(xa_be_leaf_iv_dom_p(idom, bi, ti))):
            return True
        else:
            return xa_be_leaf_ub_dom_any_tch_p(ref, an, idom, bi, tch, tail(ibs))

def xa_be_leaf_ub_r8nc_cands(ref):
    rt = xa_be_leaf_rw_touched_res(ref)
    ref1 = head(rt)
    tch = tail(rt)
    ord = ref1.get("order")
    direct0 = (xa_be_leaf_ub_r8nc_scan(ref1, tail(ord), tch, None) if pairp(ord) else None)
    non_def = xa_be_leaf_ub_r8nc_nondef(ref1, direct0, None)
    if pairp(non_def):
        return cons(ref1, non_def)
    else:
        ra = xa_be_leaf_rw_an(ref1)
        ref2 = head(ra)
        an = tail(ra)
        ibs = (None if al_eq(an, sym("fail")) else xa_be_leaf_ub_irred_bidxs(ref2, an, tail(ord), None))
        doms = (None if (ibs is None) else xa_be_leaf_ub_r8nc_dom_scan(ref2, an, tail(ord), tch, ibs, None))
        idoms = (
            None
            if (pairp(doms) or (ibs is None))
            else xa_be_leaf_ub_r8nc_idom_scan(ref2, an, tail(ord), tch, ibs, None)
        )
        if pairp(doms):
            return cons(ref2, doms)
        elif pairp(idoms):
            return cons(ref2, idoms)
        elif pairp(direct0):
            return cons(ref2, [head(reverse(direct0))])
        else:
            return cons(ref2, None)

def xa_be_leaf_ub_r8nc_nondef(ref, bs, acc):
    if (bs is None):
        return reverse(acc)
    else:
        b = xa_be_leaf_rw_blk(ref, head(bs))
        return xa_be_leaf_ub_r8nc_nondef(ref, tail(bs), (
            acc
            if (al_truthy(b) and al_truthy(xa_be_leaf_ub_defer_r8_u64_p(ref, b)))
            else cons(head(bs), acc)
        ))

def xa_be_leaf_ub_r8nc_scan(ref, ns, tch, acc):
    if (ns is None):
        return reverse(acc)
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        hit = (
            (
                xa_be_leaf_rw_has_irred_p(ref, b)
                if (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))))
                else None
            )
            if (not (bn in tch))
            else None
        )
        return xa_be_leaf_ub_r8nc_scan(ref, tail(ns), tch, (cons(bn, acc) if al_truthy(hit) else acc))

def xa_be_leaf_ub_irred_bidxs(ref, an, ns, acc):
    if (ns is None):
        return acc
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        bi = xa_be_leaf_iv_bidx(an, bn)
        return xa_be_leaf_ub_irred_bidxs(ref, an, tail(ns), (cons(bi, acc) if (al_truthy(bi) and al_truthy(xa_be_leaf_rw_has_irred_p(ref, b))) else acc))

def xa_be_leaf_ub_dom_any_p(idom, bi, ibs):
    if (ibs is None):
        return None
    elif ((not al_num_eq(bi, head(ibs))) and al_truthy(xa_be_leaf_iv_dom_p(idom, bi, head(ibs)))):
        return True
    else:
        return xa_be_leaf_ub_dom_any_p(idom, bi, tail(ibs))

def xa_be_leaf_ub_r8nc_dom_scan(ref, an, ns, tch, ibs, acc):
    if (ns is None):
        return reverse(acc)
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        bi = xa_be_leaf_iv_bidx(an, bn)
        hit = (
            (
                (
                    (
                        xa_be_leaf_ub_dom_any_p(an.get("idom"), bi, ibs)
                        if al_truthy(xa_be_leaf_rw_nonpre_blk_at_p(ref, an, bn, b))
                        else None
                    )
                    if (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))))
                    else None
                )
                if (not (bn in tch))
                else None
            )
            if al_truthy(bi)
            else None
        )
        return xa_be_leaf_ub_r8nc_dom_scan(ref, an, tail(ns), tch, ibs, (cons(bn, acc) if al_truthy(hit) else acc))

# Late `R8nc` phase (up to `fuel` iterations): only runs after standard rounds stall with irreducible ops remaining;
# bails irreducible `touched == false` slow arms and re-runs standard rounds to simplify newly single-pred joins.
def xa_be_leaf_ub_r8nc_phase(s, r, cap, fuel, used_p):
    ref = nth(0, s)
    if ((fuel <= 0) or
        (nth(3, s) <= 0) or
        (xa_list_len(ref.get("order")) > 320) or
        al_truthy(xa_be_leaf_ub_insts_ok_p(ref, ref.get("order")))):
        return [s, r, used_p]
    else:
        rc = xa_be_leaf_ub_r8nc_cands(ref)
        s0 = [head(rc), nth(1, s), None, nth(3, s)]
        cs = tail(rc)
        if (cs is None):
            return [s0, r, used_p]
        else:
            r1 = al_wrap((r + 1))
            s1 = xa_be_leaf_ub_try_each(s0, r1, sym("r8nc"), cs)
            if (not al_truthy(nth(2, s1))):
                return [s1, r1, used_p]
            else:
                rr = xa_be_leaf_ub_rounds(s1, al_wrap((r1 + 1)), al_wrap((r1 + 16)), xa_be_leaf_ub_irred_count(nth(0, s1)))
                return xa_be_leaf_ub_r8nc_phase(head(rr), tail(rr), cap, al_wrap((fuel - 1)), True)

# Search-only profitability gate for `R8nc`-assisted clones: rejects degenerate error-only stubs that ONLY return
# negative error constants/phis with zero foreign memory ops and zero non-negative fast-path returns.
def xa_be_leaf_ub_r8nc_profitable_p(ref):
    return al_or(
        xa_be_leaf_ub_has_mem_op_p(ref, ref.get("order")),
        lambda: (
            lambda ra:
                (
                    lambda an:
                        (
                            xa_be_leaf_ub_has_good_ret_p(head(ra), an, ref.get("order"), None)
                            if (not al_eq(an, sym("fail")))
                            else None
                        )
                )(tail(ra))
        )(xa_be_leaf_rw_an(ref))
    )

def xa_be_leaf_ub_has_mem_op_p(ref, ns):
    if (ns is None):
        return None
    elif al_truthy(xa_be_leaf_ub_is_mem_p(xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(ref, head(ns))))):
        return True
    else:
        return xa_be_leaf_ub_has_mem_op_p(ref, tail(ns))

def xa_be_leaf_ub_is_mem_p(is_):
    if (is_ is None):
        return None
    elif al_truthy(xa_be_x64_leaf_in_p(
        xa_be_leaf_rw_op(head(is_)),
        ["l.load", "l.loadx", "l.store", "l.storex", "l.memcpy"]
    )):
        return True
    else:
        return xa_be_leaf_ub_is_mem_p(tail(is_))

def xa_be_leaf_ub_has_good_ret_p(ref, an, ns, seen_nonneg):
    if (ns is None):
        return al_bool((xa_list_len(seen_nonneg) >= 2))
    else:
        bn = head(ns)
        b = xa_be_leaf_rw_blk(ref, bn)
        ta = (xa_air_term_args(xa_be_leaf_rb_term(b)) if al_equal(xa_be_leaf_rw_top(b), "ret") else None)
        o = (head(ta) if pairp(ta) else None)
        if (o is None):
            return xa_be_leaf_ub_has_good_ret_p(ref, an, tail(ns), seen_nonneg)
        elif (pairp(o) and al_eq(head(o), sym("var"))):
            if (xa_be_leaf_iv_hi(xa_be_leaf_rw_av(an, bn, o)) >= 0):
                return True
            else:
                return xa_be_leaf_ub_has_good_ret_p(ref, an, tail(ns), seen_nonneg)
        elif (pairp(o) and al_eq(head(o), sym("imm-i")) and numberp(nth(1, o)) and (nth(1, o) >= 0)):
            return xa_be_leaf_ub_has_good_ret_p(ref, an, tail(ns), (seen_nonneg if al_truthy(member(nth(1, o), seen_nonneg)) else cons(nth(1, o), seen_nonneg)))
        else:
            return xa_be_leaf_ub_has_good_ret_p(ref, an, tail(ns), seen_nonneg)

# Run the unboxer search on fn-pre with optional packed module data `mdata`: `(lfn-unpriv script ref)` or nil.
def xa_be_leaf_ub_search_data(fn_pre, cps, cret, mdata):
    return xa_be_leaf_ub_search_data_opt(fn_pre, cps, cret, mdata, True)

# The unboxer search with the untagging passes enabled only when untag-p: t tries both untagging variants, 'base
# only the base variant (R11p, R12, R13, no loop-raw R14 / R12g), nil none.
def xa_be_leaf_ub_search_data_opt(fn_pre, cps, cret, mdata, untag_p):
    bs = xa_air_fn_blocks(fn_pre)
    nb0 = xa_air_v_nblks(bs)
    ni0 = xa_be_leaf_ub_ninsts(bs, 0, nb0, 0)
    budget = al_wrap((1024 + al_wrap((12 * al_wrap((nb0 + ni0))))))
    ref0 = map_put(map_put(xa_be_leaf_rw_of_fn_ex(fn_pre, cps, cret, xa_be_leaf_md_bigs(mdata)), "no-untag", al_bool((not al_truthy(untag_p)))), "no-loopraw", al_eq(untag_p, sym("base")))
    s0 = xa_be_leaf_ub_phase0([ref0, None, None, budget])
    cap = xa_be_leaf_iv_min(64, al_wrap((xa_list_len((nth(0, s0)).get("order")) + 8)))
    rr0 = xa_be_leaf_ub_rounds(s0, 1, cap, xa_be_leaf_ub_irred_count(nth(0, s0)))
    nc = (
        xa_be_leaf_ub_r8nc_phase(head(rr0), tail(rr0), cap, 8, None)
        if ((nth(3, head(rr0)) > 0) and
            (not al_truthy(xa_be_leaf_ub_insts_ok_p(nth(0, head(rr0)), (nth(0, head(rr0))).get("order")))))
        else [head(rr0), tail(rr0), None]
    )
    s_nc = nth(0, nc)
    r_nc = nth(1, nc)
    used_nc = nth(2, nc)
    sm = (
        xa_be_leaf_ub_merge(s_nc, al_wrap((r_nc + 1)), 16)
        if ((nth(3, s_nc) > 0) and (xa_list_len((nth(0, s_nc)).get("order")) > xa_be_leaf_ub_max_blks()))
        else s_nc
    )
    s1 = (
        sm
        if ((nth(3, sm) <= 0) or (xa_list_len((nth(0, sm)).get("order")) > xa_be_leaf_ub_max_blks()))
        else xa_be_leaf_ub_finish(sm, al_wrap((r_nc + 2)), used_nc)
    )
    out = xa_be_leaf_ub_search_out(s1, used_nc)
    if (al_truthy(out) and
        al_truthy(xa_be_leaf_ub_rule_in_p(nth(1, out), sym("r14"))) and
        (xa_list_len(s1) > 4)):
        return [nth(0, out), nth(1, out), nth(2, out), xa_be_leaf_ub_search_out(nth(4, s1), used_nc)]
    else:
        return out

# Final checks of a finished search state: `(u script ref)` or nil.
def xa_be_leaf_ub_search_out(s1, used_nc):
    ref = nth(0, s1)
    if ((nth(3, s1) > 0) and
        (xa_list_len(ref.get("order")) <= xa_be_leaf_ub_max_blks()) and
        ((not al_truthy(used_nc)) or al_truthy(xa_be_leaf_ub_r8nc_profitable_p(ref))) and
        al_truthy(xa_be_leaf_ub_final_ok_p(ref))):
        u = xa_be_leaf_ub_mk_unpriv(ref)
        if al_truthy(xa_be_leaf_ub_size_ok_p(u)):
            return [u, reverse(nth(1, s1)), ref]
        else:
            return None
    else:
        return None

# Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) with optional packed module data `mdata`:
# returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
# witnesses re-derived by the validator's replay, or nil to decline cleanly.
def xa_be_leaf_unify_data(fn, cps, cret, mdata):
    return xa_be_leaf_unify_data_opt(fn, cps, cret, mdata, True)

# The unified pipeline with the untagging passes enabled only when untag-p (t, 'base or nil, as in
# `xa-be-leaf-ub-search-data-opt`). A search whose clone the unprivileged verifier or the replay rejects is redone
# with the base variant when it carried a loop-raw R14 step, and otherwise without untagging (the drivers likewise
# retry when an untagged clone declines in the backend), so untagging never costs an export its leaf.
def xa_be_leaf_unify_data_opt(fn, cps, cret, mdata, untag_p):
    if ((not al_truthy(xa_be_leaf_ub_sig_p(cps, cret))) or
        (not al_num_eq(xa_list_len(xa_air_fn_params(fn)), xa_list_len(cps))) or
        (not al_truthy(xa_be_leaf_ub_pre_size_ok_p(fn))) or
        (not al_truthy(xa_be_leaf_ub_verify_air_dm_p(fn, xa_be_leaf_md_vdm(mdata), None)))):
        return None
    else:
        sr = xa_be_leaf_ub_search_data_opt(fn, cps, cret, mdata, untag_p)
        pre = (
            xa_be_leaf_ub_shared_pre(fn, cps, cret, mdata, nth(1, sr), nth(1, nth(3, sr)))
            if (al_truthy(sr) and pairp(nth(3, sr)))
            else None
        )
        r = (xa_be_leaf_unify_check(fn, sr, cps, cret, mdata, pre) if al_truthy(sr) else None)
        if pairp(r):
            if al_truthy(nth(3, sr)):
                return xa_append_fast(r, [xa_be_leaf_unify_check(fn, nth(3, sr), cps, cret, mdata, pre)])
            else:
                return r
        elif al_eq(r, sym("bad")):
            return None
        elif (al_truthy(sr) and
            al_eq(untag_p, True) and
            al_truthy(xa_be_leaf_ub_rule_in_p(nth(1, sr), sym("r14")))):
            return xa_be_leaf_unify_data_opt(fn, cps, cret, mdata, sym("base"))
        elif (al_truthy(sr) and al_truthy(untag_p) and al_truthy(xa_be_leaf_ub_untag_script_p(nth(1, sr)))):
            return xa_be_leaf_unify_data_opt(fn, cps, cret, mdata, None)
        else:
            return None

# Shared prefix replay `(k . ref-k)` of scripts a and b: k their common prefix length and ref-k the replay of those
# steps from fn ('fail when the prefix fails), so the loop-raw and base results each replay only their own suffix.
def xa_be_leaf_ub_shared_pre(fn, cps, cret, mdata, a, b):
    k = xa_be_leaf_ub_common_len(a, b, 0)
    return cons(
        k,
        xa_be_leaf_ub_replay_n(xa_be_leaf_rw_of_fn_ex(fn, cps, cret, xa_be_leaf_md_bigs(mdata)), a, k)
    )

# Length of the common prefix of step lists a and b.
def xa_be_leaf_ub_common_len(a, b, k):
    if (pairp(a) and pairp(b) and al_equal(head(a), head(b))):
        return xa_be_leaf_ub_common_len(tail(a), tail(b), al_wrap((k + 1)))
    else:
        return k

# Replay the first n steps of steps on ref: the resulting ref, or 'fail.
def xa_be_leaf_ub_replay_n(ref, steps, n):
    if ((n <= 0) or (steps is None)):
        return ref
    else:
        r = xa_be_leaf_ub_step(ref, head(steps))
        if al_eq(r, sym("fail")):
            return sym("fail")
        else:
            return xa_be_leaf_ub_replay_n(r, tail(steps), al_wrap((n - 1)))

# steps without its first n elements.
def xa_be_leaf_ub_drop(steps, n):
    if ((n <= 0) or (steps is None)):
        return steps
    else:
        return xa_be_leaf_ub_drop(tail(steps), al_wrap((n - 1)))

# Verify and replay one search result sr `(u script ref ...)`: `(lfn u script tags wits)`, nil when the unprivileged
# verifier or the replay rejects it, or 'bad when only the final attribute check fails. pre is the shared prefix
# replay of `xa-be-leaf-ub-verify-fn-ref-from` (or nil).
def xa_be_leaf_unify_check(fn, sr, cps, cret, mdata, pre):
    vref = (
        xa_be_leaf_ub_verify_fn_ref_from(fn, nth(0, sr), cps, cret, nth(1, sr), mdata, pre)
        if (al_truthy(sr) and al_truthy(xa_be_leaf_ub_verify_air_p(nth(0, sr), True)))
        else None
    )
    if (vref is None):
        return None
    else:
        u = nth(0, sr)
        lfn = xa_air_mk_fn(
            xa_air_fn_name(u),
            xa_air_fn_params(u),
            xa_air_fn_rets(u),
            xa_air_fn_effects(u),
            xa_air_fn_caps(u),
            xa_air_fn_blocks(u),
            xa_air_fn_valtbl(u),
            xa_air_fn_valord(u),
            xa_air_fn_blkidx(u),
            xa_append_fast(xa_air_fn_attrs(u), ["no-tc", "noguard"])
        )
        if al_truthy(xa_be_leaf_ub_attrs_delta_p(lfn, u)):
            return [lfn, u, nth(1, sr), vref.get("tags"), xa_be_leaf_ub_wits(u, vref.get("nz"))]
        else:
            return sym("bad")

def xa_be_leaf_unify(fn, cps, cret):
    return xa_be_leaf_unify_data(fn, cps, cret, None)

# `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else.
def xa_be_leaf_ub_attrs_delta_p(lfn, u):
    return (
        al_equal(xa_air_fn_attrs(lfn), xa_append_fast(xa_air_fn_attrs(u), ["no-tc", "noguard"])) and
        (
            al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(u), "no-tc")))) and
            (
                al_bool((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(u), "noguard")))) and
                (
                    al_equal(xa_air_fn_params(lfn), xa_air_fn_params(u)) and
                    (
                        al_equal(xa_air_fn_rets(lfn), xa_air_fn_rets(u)) and
                        (
                            al_eq(xa_air_fn_blocks(lfn), xa_air_fn_blocks(u)) and
                            (
                                al_equal(xa_air_fn_effects(lfn), xa_air_fn_effects(u)) and
                                al_equal(xa_air_fn_caps(lfn), xa_air_fn_caps(u))
                            )
                        )
                    )
                )
            )
        )
    )

# True when AIR function f contains a `(trap "leaf_bail")` terminator.
def xa_be_leaf_fn_has_bail_p(f):
    return xa_be_leaf_fn_bail_blks(xa_air_fn_blocks(f), 0)

def xa_be_leaf_fn_bail_blks(bs, i):
    if (i >= xa_air_v_nblks(bs)):
        return None
    elif al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(xa_air_v_blk_at(bs, i)))):
        return True
    else:
        return xa_be_leaf_fn_bail_blks(bs, al_wrap((i + 1)))

# Representation tags of the C parameters in order, from the unified result's tag map.
def xa_be_leaf_ub_tag_list(fps, m):
    return xa_be_leaf_ub_tag_list_acc(fps, m, None)

def xa_be_leaf_ub_tag_list_acc(fps, m, acc):
    if (fps is None):
        return reverse(acc)
    else:
        return xa_be_leaf_ub_tag_list_acc(tail(fps), m, cons(m.get(xa_air_v_param_name(head(fps))), acc))

# Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil. These f64 entries
# compile one clone with no machine-level variant choice, so they use the base untagging variant.
def xa_be_leaf_unbox_air_tags(fn, params, ret_ty):
    r = xa_be_leaf_unify_data_opt(fn, params, ret_ty, None, sym("base"))
    if (r is None):
        return None
    else:
        return cons(nth(0, r), xa_be_leaf_ub_tag_list(xa_air_fn_params(fn), nth(3, r)))

# Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2) and module static data:
# when fn contains direct module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre`
# first, then runs Step 3-4.
def xa_be_leaf_unify_mod_data(fn, fn_map, cps, cret, mdata):
    return xa_be_leaf_unify_mod_data_opt(fn, fn_map, cps, cret, mdata, True)

# The same with the untagging passes enabled only when untag-p.
def xa_be_leaf_unify_mod_data_opt(fn, fn_map, cps, cret, mdata, untag_p):
    fn_pre = xa_be_leaf_splice_helpers(fn, fn_map)
    if (fn_pre is None):
        return None
    else:
        return xa_be_leaf_unify_data_opt(fn_pre, cps, cret, mdata, untag_p)

# Backend entry of the unified clone drivers with optional helper splicing and module static data: `(lfn tags wits)` or nil.
def xa_be_leaf_unbox_air_wits_mod_data(fn, fn_map, params, ret_ty, mdata):
    return xa_be_leaf_unbox_air_wits_mod_data_opt(fn, fn_map, params, ret_ty, mdata, True)

# The same with the untagging passes enabled only when untag-p: `(lfn tags wits retry)`, retry non-nil when the
# replayed script applied an untagging step (R11p, R12, R13), so a backend decline of this clone is retried without
# them (a clone that qualifies is never compiled twice); retry is 'r9g when the script also has a guarded W2 injection
# (R9g), the one way untagging can add a bailout and so turn a Tier-1 clone into a Tier-2 one, and 'loopraw when it
# has a loop-raw R14 step, so the driver also compiles the base variant and keeps the better machine code.
def xa_be_leaf_unbox_air_wits_mod_data_opt(fn, fn_map, params, ret_ty, mdata, untag_p):
    r = xa_be_leaf_unify_mod_data_opt(fn, fn_map, params, ret_ty, mdata, untag_p)
    return xa_be_leaf_unbox_wits_of(fn, r)

# Driver view `(lfn tags wits retry [base])` of a unified result r (nil passes through); base is the driver view of the
# base-variant result r carries as its sixth element, when present.
def xa_be_leaf_unbox_wits_of(fn, r):
    if (r is None):
        return None
    else:
        return xa_append_fast(
            xa_be_leaf_unbox_wits_1(fn, r),
            ([xa_be_leaf_unbox_wits_1(fn, nth(5, r))] if pairp(nth(5, r)) else None)
        )

# Driver view `(lfn tags wits retry)` of one unified result r.
def xa_be_leaf_unbox_wits_1(fn, r):
    return [
        nth(0, r),
        xa_be_leaf_ub_tag_list(xa_air_fn_params(fn), nth(3, r)),
        nth(4, r),
        (None if (not al_truthy(xa_be_leaf_ub_untag_script_p(nth(2, r)))) else (sym("loopraw") if al_truthy(xa_be_leaf_ub_rule_in_p(nth(2, r), sym("r14"))) else (sym("r9g") if al_truthy(xa_be_leaf_ub_rule_in_p(nth(2, r), sym("r9g"))) else True)))
    ]

# Retry marker of a driver attempt on driver view u: `('loopraw . base-view)` for a loop-raw clone (base-view the
# precomputed base-variant view, or nil to recompute it), else u's retry (nil, t or 'r9g).
def xa_be_leaf_u_retry(u):
    if (not pairp(u)):
        return None
    elif al_eq(nth(3, u), sym("loopraw")):
        return cons(sym("loopraw"), nth(4, u))
    else:
        return nth(3, u)

# True when retry marker m names a loop-raw clone.
def xa_be_leaf_loopraw_retry_p(m):
    return (pairp(m) and al_eq(head(m), sym("loopraw")))

# Machine-level choice between a loop-raw clone a and the base-variant clone b (each `#(leaf-clone fast desc tier
# ...)`, or a non-vector for a decline): a only when it is a clone of no higher tier whose fast body has a strictly
# lower loop-weighted machine cost (`xa-be-leaf-mc-cost`), so the loop-raw variant never makes an export worse.
# Target td with the test-only `"leaf-force-loopraw"` tag keeps any loop-raw clone a (live tests of rejected clones).
def xa_be_leaf_pick_loopraw_td(a, b, td):
    if (vecp(a) and pairp(td) and al_truthy(xa_tgt_impl_has_p(nth(7, td), "leaf-force-loopraw"))):
        return a
    else:
        return xa_be_leaf_pick_loopraw(a, b)

def xa_be_leaf_pick_loopraw(a, b):
    if (not vecp(a)):
        return b
    elif (not vecp(b)):
        return a
    elif ((a[3] <= b[3]) and (xa_be_leaf_mc_cost(a[1]) < xa_be_leaf_mc_cost(b[1]))):
        return a
    else:
        return b

# Loop-weighted machine cost of a fast body (x86-64 or AArch64 instruction list): every instruction counts 1 and 16
# inside a loop, a span from a label to a later branch back to it (labels are `(0 name)` or `(lbl name)` items).
def xa_be_leaf_mc_cost(is_):
    v = xa_air_list_to_vec(is_)
    return xa_be_leaf_mc_cost_at(v, 0, al_len(v), xa_be_leaf_mc_loops(v, 0, al_len(v), {}, None), 0)

# True when instruction x is a label item.
def xa_be_leaf_mc_lbl_p(x):
    return (
        pairp(x) and
        (
            (al_equal(head(x), 0) or al_eq(head(x), sym("lbl"))) and
            (pairp(tail(x)) and stringp(nth(1, x)))
        )
    )

# Loop spans `(start . end)` of v: a non-label item at i whose last operand names a label already seen at j < i.
def xa_be_leaf_mc_loops(v, i, n, seen, acc):
    if (i >= n):
        return acc
    else:
        x = al_vec_ref(v, i)
        lp = xa_be_leaf_mc_lbl_p(x)
        tl = (xa_be_leaf_mc_last(x) if (pairp(x) and (not al_truthy(lp))) else None)
        j = (seen.get(tl) if stringp(tl) else None)
        return xa_be_leaf_mc_loops(v, al_wrap((i + 1)), n, (map_put(seen, nth(1, x), i) if al_truthy(lp) else seen), (acc if (j is None) else cons(cons(j, i), acc)))

# Last element of list x.
def xa_be_leaf_mc_last(x):
    if (tail(x) is None):
        return head(x)
    else:
        return xa_be_leaf_mc_last(tail(x))

# Sum of item costs of v from i: labels 0, items inside a loop span 16, others 1.
def xa_be_leaf_mc_cost_at(v, i, n, spans, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_leaf_mc_cost_at(v, al_wrap((i + 1)), n, spans, al_wrap((acc + (0 if al_truthy(xa_be_leaf_mc_lbl_p(al_vec_ref(v, i))) else (16 if al_truthy(xa_be_leaf_mc_in_span_p(i, spans)) else 1)))))

# True when position i lies in one of spans.
def xa_be_leaf_mc_in_span_p(i, spans):
    if (spans is None):
        return None
    elif ((i >= head(head(spans))) and (i <= tail(head(spans)))):
        return True
    else:
        return xa_be_leaf_mc_in_span_p(i, tail(spans))

# True when script sc holds a step of rule.
def xa_be_leaf_ub_rule_in_p(sc, rule):
    if (sc is None):
        return None
    elif al_eq(nth(1, head(sc)), rule):
        return True
    else:
        return xa_be_leaf_ub_rule_in_p(tail(sc), rule)

# True when script sc holds an R11p, R12 or R13 step.
def xa_be_leaf_ub_untag_script_p(sc):
    if (sc is None):
        return None
    elif al_truthy(member(nth(1, head(sc)), [sym("r11p"), sym("r12"), sym("r12g"), sym("r13"), sym("r14")])):
        return True
    else:
        return xa_be_leaf_ub_untag_script_p(tail(sc))

# True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
def xa_be_leaf_legacy_tags_p(tags):
    if (tags is None):
        return True
    elif al_truthy(member(head(tags), ["tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64"])):
        return xa_be_leaf_legacy_tags_p(tail(tags))
    else:
        return None

# Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
# register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`),
# `raw-ptr56` -> "leaf-rawptr56" (`x >> 56 == 0`, raw register); every other parameter keeps its C type.
def xa_be_leaf_entry_params(params, tags):
    return xa_be_leaf_entry_params_acc(params, tags, None)

def xa_be_leaf_entry_params_acc(params, tags, acc):
    if (params is None):
        return reverse(acc)
    else:
        tg = (head(tags) if pairp(tags) else None)
        nm = (head(head(params)) if pairp(head(params)) else "p")
        return xa_be_leaf_entry_params_acc(tail(params), (tail(tags) if pairp(tags) else None), cons(
            (cons(nm, "leaf-raw64") if al_equal(tg, "raw-u64-mod") else (cons(nm, "leaf-rawbool") if al_equal(tg, "raw-bool") else (cons(nm, "leaf-ptr56") if al_equal(tg, "tagged-56-ptr") else (cons(nm, "leaf-rawptr56") if al_equal(tg, "raw-ptr56") else head(params))))),
            acc
        ))

# True when entry-packed parameter type fty holds a tagged fixnum after packing.
def xa_be_leaf_tagged_fty_p(fty):
    return al_or(xa_be_x64_leaf_int_fty_p(fty), lambda: al_equal(fty, "leaf-ptr56"))

# MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`.
def xa_be_leaf_clone_ret_ty(lfn):
    if al_equal(xa_air_fn_rets(lfn), ["f64"]):
        return "f64"
    else:
        return "raw"

