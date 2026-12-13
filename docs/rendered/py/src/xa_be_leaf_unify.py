# [Alien pure view (python) | 88 fns, 0 structs | 0 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
# of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
def xa_be_leaf_ub_step(ref, step):
    rnd = nth(0, step)
    rule = nth(1, step)
    a = nth(2, step)
    b = nth(3, step)
    ref0 = (xa_be_leaf_rw_dirty(map_put(ref, "round", rnd)) if (rnd > ref.get("round")) else ref)
    if (rnd < ref.get("round")):
        return sym("fail")
    elif al_eq(rule, sym("r0")):
        return xa_be_leaf_rw_r0(ref0, a)
    elif al_eq(rule, sym("r1")):
        return xa_be_leaf_rw_r1(ref0, a)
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
    elif al_eq(rule, sym("r5f")):
        return xa_be_leaf_rw_r5f(ref0)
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
    elif al_eq(rule, sym("r9")):
        return xa_be_leaf_rw_r9(ref0, a)
    elif al_eq(rule, sym("r10")):
        return xa_be_leaf_rw_r10(ref0, a)
    elif al_eq(rule, sym("r10p")):
        return xa_be_leaf_rw_r10p(ref0, a, b)
    elif al_eq(rule, sym("r11u")):
        return xa_be_leaf_rw_r11_u64(ref0, a)
    elif al_eq(rule, sym("r11b")):
        return xa_be_leaf_rw_r11_bool(ref0, a)
    elif al_eq(rule, sym("r11bj")):
        return xa_be_leaf_rw_r11_bool_joint(ref0)
    elif al_eq(rule, sym("r11f")):
        return xa_be_leaf_rw_r11_f64(ref0)
    else:
        return sym("fail")

# Search state `(ref script-rev applied-p)`: try step; on success record it.
def xa_be_leaf_ub_try(s, step):
    r = xa_be_leaf_ub_step(nth(0, s), step)
    if al_eq(r, sym("fail")):
        return s
    else:
        return [r, cons(step, nth(1, s)), True]

# Try `(rnd rule x)` for every x of xs.
def xa_be_leaf_ub_try_each(s, rnd, rule, xs):
    if (xs is None):
        return s
    else:
        return xa_be_leaf_ub_try_each(xa_be_leaf_ub_try(s, [rnd, rule, head(xs)]), rnd, rule, tail(xs))

# Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates).
def xa_be_leaf_ub_shared_cold(ref, ns):
    return xa_be_leaf_ub_shared_cold_acc(ref, ns, None)

def xa_be_leaf_ub_shared_cold_acc(ref, ns, acc):
    if (ns is None):
        return reverse(acc)
    elif (al_truthy(xa_be_leaf_rw_cold_p(xa_be_leaf_rw_blk(ref, head(ns)))) and
        (xa_list_len(xa_be_leaf_rw_refs_to(ref, head(ns))) >= 2)):
        return xa_be_leaf_ub_shared_cold_acc(ref, tail(ns), cons(head(ns), acc))
    else:
        return xa_be_leaf_ub_shared_cold_acc(ref, tail(ns), acc)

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

def xa_be_leaf_ub_bail_cands(ref, ns):
    return xa_be_leaf_ub_bail_cands_acc(ref, ns, None)

def xa_be_leaf_ub_bail_cands_acc(ref, ns, acc):
    if (ns is None):
        return reverse(acc)
    elif al_truthy((
        lambda b:
            (
                al_or(xa_be_leaf_rw_cold_p(b), lambda: al_equal(xa_be_leaf_rw_top(b), "trap"))
                if (not al_truthy(xa_be_leaf_rw_bail_term_p(xa_be_leaf_rb_term(b))))
                else None
            )
    )(xa_be_leaf_rw_blk(ref, head(ns)))):
        return xa_be_leaf_ub_bail_cands_acc(ref, tail(ns), cons(head(ns), acc))
    else:
        return xa_be_leaf_ub_bail_cands_acc(ref, tail(ns), acc)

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

# Unused parameters `(blk . j)` of non-entry blocks (R10 all-edge prune candidates), highest index first.
def xa_be_leaf_ub_dead_params(ref, ns, acc):
    if (ns is None):
        return acc
    else:
        return xa_be_leaf_ub_dead_params(ref, tail(ns), xa_be_leaf_ub_dp(ref, head(ns), xa_be_leaf_rb_params(xa_be_leaf_rw_blk(ref, head(ns))), 0, acc))

def xa_be_leaf_ub_dp(ref, bn, ps, j, acc):
    if (ps is None):
        return acc
    elif al_num_eq(xa_be_leaf_rw_nuses(ref, head(head(ps))), 0):
        return xa_be_leaf_ub_dp(ref, bn, tail(ps), al_wrap((j + 1)), cons(cons(bn, j), acc))
    else:
        return xa_be_leaf_ub_dp(ref, bn, tail(ps), al_wrap((j + 1)), acc)

def xa_be_leaf_ub_try_dps(s, rnd, dps):
    if (dps is None):
        return s
    else:
        return xa_be_leaf_ub_try_dps(xa_be_leaf_ub_try(s, [rnd, sym("r10p"), head(head(dps)), tail(head(dps))]), rnd, tail(dps))

# R10 to a fixpoint over every dead pure instruction.
def xa_be_leaf_ub_dce(s, rnd, fuel):
    s1 = xa_be_leaf_ub_try_each([nth(0, s), nth(1, s), None], rnd, sym("r10"), reverse(xa_be_leaf_rw_all_dsts(nth(0, s))))
    if ((not al_truthy(nth(2, s1))) or (fuel <= 0)):
        return [nth(0, s1), nth(1, s1), al_or(nth(2, s), lambda: nth(2, s1))]
    else:
        return xa_be_leaf_ub_dce([nth(0, s1), nth(1, s1), True], rnd, al_wrap((fuel - 1)))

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
    return xa_be_leaf_ub_try(s4z, [0, sym("r5f")])

def xa_be_leaf_ub_carriers(s, ps):
    if (ps is None):
        return s
    else:
        pn = head(head(ps))
        tg = ((nth(0, s)).get("tags")).get(pn)
        return xa_be_leaf_ub_carriers((xa_be_leaf_ub_try(s, [0, sym("r11b"), pn]) if al_equal(tg, "val-bool-pending") else (xa_be_leaf_ub_try(s, [0, sym("r11u"), pn]) if (al_equal(tg, "tagged-60-unsigned") or al_equal(tg, "tagged-61-signed")) else s)), tail(ps))

# One Step 3e round r: fold proven-constant branches (prune), collapse wide reads and wide writes, return boxes and
# fixnum-range u64/i64 boxes, booleans (single select and closed networks), fresh f64 boxes, delete dead code, then
# rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
def xa_be_leaf_ub_round(s, r):
    s0 = [nth(0, s), nth(1, s), None]
    s1 = xa_be_leaf_ub_try_each(s0, r, sym("r1"), xa_be_leaf_ub_blks_by_top(nth(0, s0), (nth(0, s0)).get("order"), "br"))
    s2 = xa_be_leaf_ub_try_each(s1, r, sym("r3"), (nth(0, s1)).get("order"))
    s2w = xa_be_leaf_ub_try_each(s2, r, sym("r3w"), (nth(0, s2)).get("order"))
    s3 = xa_be_leaf_ub_try_each(s2w, r, sym("r5"), xa_be_leaf_ub_blks_by_top(nth(0, s2w), (nth(0, s2w)).get("order"), "ret"))
    s3u = xa_be_leaf_ub_try_each(s3, r, sym("r5u"), xa_be_leaf_ub_insts_where(nth(0, s3), (nth(0, s3)).get("order"), ["call.rt"], "val", None))
    s4 = xa_be_leaf_ub_try_each(s3u, r, sym("r7"), xa_be_leaf_ub_insts_where(nth(0, s3u), (nth(0, s3u)).get("order"), ["l.select"], "val", None))
    s4b = xa_be_leaf_ub_try(s4, [r, sym("r7b")])
    s5 = xa_be_leaf_ub_try(s4b, [r, sym("r5f")])
    s6 = xa_be_leaf_ub_dce(s5, r, 64)
    s7 = xa_be_leaf_ub_try_dps(s6, r, xa_be_leaf_ub_dead_params(nth(0, s6), tail((nth(0, s6)).get("order")), None))
    s8 = xa_be_leaf_ub_try_each(s7, r, sym("r8"), xa_be_leaf_ub_bail_cands(nth(0, s7), (nth(0, s7)).get("order")))
    return s8

# Iterate Step 3e rounds until no block changes (the CFG only shrinks, so at most one round per edge plus slack).
def xa_be_leaf_ub_rounds(s, r, cap):
    s1 = xa_be_leaf_ub_round(s, r)
    if ((not al_truthy(nth(2, s1))) or (r >= cap)):
        return cons(s1, r)
    else:
        return xa_be_leaf_ub_rounds(s1, al_wrap((r + 1)), cap)

# Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type,
# `u32` stripping / witnessed `nz`, and dead-code removal.
def xa_be_leaf_ub_finish(s, f):
    s1 = xa_be_leaf_ub_try_each([nth(0, s), nth(1, s), None], f, sym("r6"), xa_be_leaf_ub_blks_by_top(nth(0, s), (nth(0, s)).get("order"), "ret"))
    s2 = xa_be_leaf_ub_try(s1, [f, sym("r6final")])
    s3 = xa_be_leaf_ub_try_each(s2, f, sym("r9"), xa_be_leaf_ub_insts_where(nth(0, s2), (nth(0, s2)).get("order"), ["l.sdiv", "l.srem", "l.udiv", "l.urem"], None, None))
    s4 = xa_be_leaf_ub_dce(s3, f, 64)
    return xa_be_leaf_ub_try_dps(s4, f, xa_be_leaf_ub_dead_params(nth(0, s4), tail((nth(0, s4)).get("order")), None))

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
# `i64` for `raw-u64-mod`/`raw-bool`, `f64` for `raw-f64`.
def xa_be_leaf_ub_tags_ok_p(ref, ps):
    if (ps is None):
        return True
    elif al_truthy((
        lambda tg, ty:
            (al_equal(ty, "val") if al_truthy(member(tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"])) else (al_equal(ty, "i64") if al_truthy(member(tg, ["raw-u64-mod", "raw-bool"])) else (al_equal(ty, "f64") if al_equal(tg, "raw-f64") else None)))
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

# Origin of clone block name bn in fn-pre through the replay log: itself, or the shared cold block it was split from
# (with the copy suffix); nil for a fresh R6 block.
def xa_be_leaf_ub_origin(log, bn):
    if (log is None):
        return cons(bn, "")
    elif (al_eq(nth(0, head(log)), sym("r0")) and
        pairp(nth(2, head(log))) and
        al_truthy(member(bn, nth(2, head(log))))):
        return cons(nth(1, head(log)), al_sub(bn, al_len(nth(1, head(log))), al_len(bn)))
    elif (al_eq(nth(0, head(log)), sym("r0")) and
        al_equal(nth(1, head(log)), bn) and
        al_eq(nth(2, head(log)), sym("bail"))):
        return None
    elif (al_eq(nth(0, head(log)), sym("r6ok")) and al_equal(nth(1, head(log)), bn)):
        return None
    else:
        return xa_be_leaf_ub_origin(tail(log), bn)

# Deleted `(op . dst)` effects of block bn recorded in the log (by any footprint), and whether R8 replaced its body.
def xa_be_leaf_ub_deleted(log, bn, acc):
    if (log is None):
        return acc
    elif (pairp(head(log)) and al_num_eq(xa_list_len(head(log)), 4) and al_equal(nth(1, head(log)), bn)):
        return xa_be_leaf_ub_deleted(tail(log), bn, cons(cons(nth(3, head(log)), nth(2, head(log))), acc))
    else:
        return xa_be_leaf_ub_deleted(tail(log), bn, acc)

def xa_be_leaf_ub_r8_p(log, bn):
    if (log is None):
        return None
    elif (al_eq(nth(0, head(log)), sym("r8")) and al_equal(nth(1, head(log)), bn)):
        return True
    else:
        return xa_be_leaf_ub_r8_p(tail(log), bn)

# Remove from effect list es every `(op . dst)` whose dst (suffixed) was deleted; a destination-less effect (a store)
# consumes one logged `(op . nil)` deletion of the same block, in order (a multiset, never a wildcard).
def xa_be_leaf_ub_minus_dels(es, dels, sfx):
    return xa_be_leaf_ub_minus_dels_acc(es, dels, sfx, None)

def xa_be_leaf_ub_minus_dels_acc(es, dels, sfx, acc):
    if (es is None):
        return reverse(acc)
    elif (al_truthy(tail(head(es))) and
        al_truthy(member(cons(head(head(es)), (tail(head(es)) + sfx)), dels))):
        return xa_be_leaf_ub_minus_dels_acc(tail(es), dels, sfx, acc)
    elif ((tail(head(es)) is None) and al_truthy(member(cons(head(head(es)), None), dels))):
        return xa_be_leaf_ub_minus_dels_acc(tail(es), xa_be_leaf_rw_list_rm(dels, cons(head(head(es)), None)), sfx, acc)
    else:
        return xa_be_leaf_ub_minus_dels_acc(tail(es), dels, sfx, cons(cons(head(head(es)), ((tail(head(es)) + sfx) if al_truthy(tail(head(es))) else None)), acc))

# Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: for every surviving
# clone block, the fn-pre effects of its origin block minus exactly the logged footprint deletions equal the clone
# block's effects in the same order (an R8 bailout block keeps none); a deleted, duplicated, or reordered effect
# rejects.
def xa_be_leaf_ub_effects_ok_p(fn_pre, lfn, log):
    pb = xa_be_leaf_ub_blk_index(xa_air_fn_blocks(fn_pre), 0, {})
    lb = xa_air_fn_blocks(lfn)
    return xa_be_leaf_ub_effects_blks(pb, lb, 0, xa_air_v_nblks(lb), log)

def xa_be_leaf_ub_blk_index(bs, i, m):
    if (i >= xa_air_v_nblks(bs)):
        return m
    else:
        return xa_be_leaf_ub_blk_index(bs, al_wrap((i + 1)), map_put(m, xa_air_blk_name(xa_air_v_blk_at(bs, i)), xa_air_v_blk_at(bs, i)))

def xa_be_leaf_ub_effects_blks(pb, lb, i, n, log):
    if (i >= n):
        return True
    else:
        b = xa_air_v_blk_at(lb, i)
        bn = xa_air_blk_name(b)
        o = xa_be_leaf_ub_origin(log, bn)
        le = xa_be_leaf_ub_effects(xa_air_blk_insts(b), 0, xa_air_v_ninsts(xa_air_blk_insts(b)), None)
        return (
            xa_be_leaf_ub_effects_blks(pb, lb, al_wrap((i + 1)), n, log)
            if al_truthy((al_bool((le is None)) if (o is None) else (None if (not (head(o) in pb)) else ((xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b)) if (le is None) else None) if al_truthy(xa_be_leaf_ub_r8_p(log, bn)) else (
                lambda p:
                    (
                        lambda pe:
                            al_equal(xa_be_leaf_ub_minus_dels(pe, xa_be_leaf_ub_deleted(log, bn, None), tail(o)), le)
                    )(xa_be_leaf_ub_effects(xa_air_blk_insts(p), 0, xa_air_v_ninsts(xa_air_blk_insts(p)), None))
            )(pb.get(head(o)))))))
            else None
        )

# True when the log records the removal of fn-pre block bn (pruned unreachable, or deleted by an R3/R4 footprint).
def xa_be_leaf_ub_removed_p(log, bn):
    if (log is None):
        return None
    elif (al_eq(nth(0, head(log)), sym("prune")) and al_equal(nth(1, head(log)), bn)):
        return True
    elif (al_eq(nth(0, head(log)), sym("r0")) and
        al_equal(nth(1, head(log)), bn) and
        pairp(nth(2, head(log)))):
        return True
    else:
        return xa_be_leaf_ub_removed_p(tail(log), bn)

# Exit accounting (Section 3.4 (b)): every `ret` / `trap` exit block of fn-pre appears in the clone in the same block
# (a `ret` stays a `ret`, or becomes the `br` of its R6 range check; a `trap` becomes an R8 `(trap "leaf_bail")`), or
# the log proves its block removed; the clone never gains an exit the replay does not explain.
def xa_be_leaf_ub_exits_ok_p(fn_pre, lfn, log):
    return xa_be_leaf_ub_exits_blks(xa_air_fn_blocks(fn_pre), 0, xa_be_leaf_ub_blk_index(xa_air_fn_blocks(lfn), 0, {}), log)

def xa_be_leaf_ub_exits_blks(bs, i, lm, log):
    if (i >= xa_air_v_nblks(bs)):
        return True
    else:
        b = xa_air_v_blk_at(bs, i)
        bn = xa_air_blk_name(b)
        op = str(xa_air_term_op(xa_air_blk_term(b)))
        c = (lm.get(bn) if (bn in lm) else None)
        cop = (str(xa_air_term_op(xa_air_blk_term(c))) if al_truthy(c) else "")
        return (
            xa_be_leaf_ub_exits_blks(bs, al_wrap((i + 1)), lm, log)
            if al_truthy((True if (not (al_equal(op, "ret") or al_equal(op, "trap"))) else (al_or(xa_be_leaf_ub_removed_p(log, bn), lambda: xa_be_leaf_ub_r0_split_p(log, bn)) if (c is None) else ((al_equal(cop, "ret") or al_equal(cop, "br")) if al_equal(op, "ret") else (
                al_or(xa_be_leaf_ub_r8_p(log, bn), lambda: xa_be_leaf_rw_bail_term_p(xa_air_blk_term(b)))
                if al_truthy(xa_be_leaf_rw_bail_term_p(xa_air_blk_term(c)))
                else None
            )))))
            else None
        )

# True when bn was split by R0 (its exits live on in the copies, each checked through its own origin).
def xa_be_leaf_ub_r0_split_p(log, bn):
    if (log is None):
        return None
    elif (al_eq(nth(0, head(log)), sym("r0")) and
        al_equal(nth(1, head(log)), bn) and
        pairp(nth(2, head(log)))):
        return True
    else:
        return xa_be_leaf_ub_r0_split_p(tail(log), bn)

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

# The translation validator: both functions within the Section 6.3 size caps, then replay the untrusted ordered script
# from `ref := fn-pre` through the checked appliers, re-derive every final obligation on `ref`, require
# `ref == lfn-unpriv` EXACTLY (lfn-unpriv carrying neither `"no-tc"` nor `"noguard"`), the recomputed `used-eff` within
# `fn-pre`'s effects (plus `trap | noreturn` with a bailout), and the independent ordered effect accounting. Returns t
# or nil.
def xa_be_leaf_ub_verify_fn(fn_pre, lfn_unpriv, cps, cret, script):
    return al_bool((not (xa_be_leaf_ub_verify_fn_ref(fn_pre, lfn_unpriv, cps, cret, script) is None)))

# The translation validator returning its final replay state `ref` (whose re-derived division witnesses the MIR
# verifiers consume), or nil.
def xa_be_leaf_ub_verify_fn_ref(fn_pre, lfn_unpriv, cps, cret, script):
    ref = (
        xa_be_leaf_ub_replay(xa_be_leaf_rw_of_fn(fn_pre, cps, cret), script)
        if (al_truthy(xa_be_leaf_ub_size_ok_p(fn_pre)) and al_truthy(xa_be_leaf_ub_size_ok_p(lfn_unpriv)))
        else sym("fail")
    )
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

# Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with the given `allow-leaf-bail-p`.
def xa_be_leaf_ub_verify_air_p(f, allow_leaf_bail_p):
    return head(xa_air_v_verify_fn_opts2(f, None, map_put({}, xa_air_fn_name(f), f), {}, None, allow_leaf_bail_p))

# Section 6.3 per-export clone caps (Sol R1 C4): at most 96 blocks and 640 AIR-L instructions (terminators excluded),
# enforced on `fn-pre` at admission and on both `fn-pre` and `lfn-unpriv` by the replay validator.
def xa_be_leaf_ub_max_blks():
    return 96

def xa_be_leaf_ub_max_insts():
    return 640

def xa_be_leaf_ub_ninsts(bs, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_leaf_ub_ninsts(bs, al_wrap((i + 1)), n, al_wrap((acc + xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(bs, i))))))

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

# Run the unboxer search on fn-pre: `(lfn-unpriv script ref)` or nil.
def xa_be_leaf_ub_search(fn_pre, cps, cret):
    ref0 = xa_be_leaf_rw_of_fn(fn_pre, cps, cret)
    s0 = xa_be_leaf_ub_phase0([ref0, None, None])
    rr = xa_be_leaf_ub_rounds(s0, 1, al_wrap((xa_list_len((nth(0, s0)).get("order")) + 8)))
    s1 = xa_be_leaf_ub_finish(head(rr), al_wrap((tail(rr) + 1)))
    ref = nth(0, s1)
    if al_truthy(xa_be_leaf_ub_final_ok_p(ref)):
        return [xa_be_leaf_ub_mk_unpriv(ref), reverse(nth(1, s1)), ref]
    else:
        return None

# Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) for export fn with C parameters cps and C return cret:
# returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
# witnesses re-derived by the validator's replay, or nil to decline cleanly.
def xa_be_leaf_unify(fn, cps, cret):
    if ((not al_truthy(xa_be_leaf_ub_sig_p(cps, cret))) or
        (not al_num_eq(xa_list_len(xa_air_fn_params(fn)), xa_list_len(cps))) or
        (not al_truthy(xa_be_leaf_ub_size_ok_p(fn))) or
        (not al_truthy(xa_be_leaf_ub_verify_air_p(fn, None)))):
        return None
    else:
        sr = xa_be_leaf_ub_search(fn, cps, cret)
        vref = (
            xa_be_leaf_ub_verify_fn_ref(fn, nth(0, sr), cps, cret, nth(1, sr))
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
                return None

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

# Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil.
def xa_be_leaf_unbox_air_tags(fn, params, ret_ty):
    r = xa_be_leaf_unify(fn, params, ret_ty)
    if (r is None):
        return None
    else:
        return cons(nth(0, r), xa_be_leaf_ub_tag_list(xa_air_fn_params(fn), nth(3, r)))

# Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2): when fn contains direct
# module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre` first, then runs Step 3-4.
def xa_be_leaf_unify_mod(fn, fn_map, cps, cret):
    fn_pre = xa_be_leaf_splice_helpers(fn, fn_map)
    if (fn_pre is None):
        return None
    else:
        return xa_be_leaf_unify(fn_pre, cps, cret)

# Backend entry of the unified clone drivers with optional helper splicing: `(lfn tags wits)` or nil.
def xa_be_leaf_unbox_air_wits_mod(fn, fn_map, params, ret_ty):
    r = xa_be_leaf_unify_mod(fn, fn_map, params, ret_ty)
    if (r is None):
        return None
    else:
        return [nth(0, r), xa_be_leaf_ub_tag_list(xa_air_fn_params(fn), nth(3, r)), nth(4, r)]

# Backend entry of the unified clone drivers: `(lfn tags wits)` (tags in C parameter order, wits the validator's
# per-division witnesses in AIR order for the MIR division check), or nil.
def xa_be_leaf_unbox_air_wits(fn, params, ret_ty):
    return xa_be_leaf_unbox_air_wits_mod(fn, None, params, ret_ty)

# Backend entry: the verified unified clone `lfn` of export fn (with exactly `("no-tc" "noguard")`), or nil.
def xa_be_leaf_unbox_air(fn, params, ret_ty):
    r = xa_be_leaf_unbox_air_tags(fn, params, ret_ty)
    if (r is None):
        return None
    else:
        return head(r)

# True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
def xa_be_leaf_legacy_tags_p(tags):
    if (tags is None):
        return True
    elif al_truthy(member(head(tags), ["tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64"])):
        return xa_be_leaf_legacy_tags_p(tail(tags))
    else:
        return None

# Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
# register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`);
# every other parameter keeps its C type.
def xa_be_leaf_entry_params(params, tags):
    return xa_be_leaf_entry_params_acc(params, tags, None)

def xa_be_leaf_entry_params_acc(params, tags, acc):
    if (params is None):
        return reverse(acc)
    else:
        tg = (head(tags) if pairp(tags) else None)
        nm = (head(head(params)) if pairp(head(params)) else "p")
        return xa_be_leaf_entry_params_acc(tail(params), (tail(tags) if pairp(tags) else None), cons(
            (cons(nm, "leaf-raw64") if al_equal(tg, "raw-u64-mod") else (cons(nm, "leaf-rawbool") if al_equal(tg, "raw-bool") else (cons(nm, "leaf-ptr56") if al_equal(tg, "tagged-56-ptr") else head(params)))),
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

