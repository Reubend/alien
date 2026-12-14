# [Alien pure view (python) | 202 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Checks if any fact on a value is provably disjoint from a queried kind to fold h.is to false.
def xa_air_opt_h_facts_disjoint_p(flist, kind):
    if (flist is None):
        return None
    elif al_truthy(xa_air_opt_h_fact_disjoint_p(head(flist), kind)):
        return True
    else:
        return xa_air_opt_h_facts_disjoint_p(tail(flist), kind)

# Checks whether a fact list proves tag 7 (nil), allowing h.null? to fold to true.
def xa_air_opt_h_facts_is_nil_p(flist):
    return al_bool(al_num_eq(xa_air_opt_h_facts_known_tag(flist), 7))

# Checks whether a fact list proves a concrete non-7 tag or internal non-nil fact, allowing h.null? to fold to false.
def xa_air_opt_h_facts_non_nil_p(flist):
    return al_or(
        xa_air_opt_list_has_eq_p(flist, "non-nil"),
        lambda: (
            lambda tg:
                (al_bool((tg >= 0)) and al_bool((not al_num_eq(tg, 7))))
        )(xa_air_opt_h_facts_known_tag(flist))
    )

# Records the branch-condition descriptors the AIR-H fact pass reads from `cond-m`, keyed by each result's SSA name:
# `h.eq` as `('eq a b)` (its true edge shares the operands' facts), and the raw low-tag chain of the `case` type
# dispatch, `(l.val.bits x)` as `('bits x-op)` and `(l.and bits 7)` as `('lowtag x-op)`, so a test of that tag folds.
def xa_air_opt_h_note_cond_src(cond_m, opstr, d0, args):
    if (not (stringp(d0) and pairp(args))):
        return cond_m
    else:
        n = al_len(opstr)
        if (al_num_eq(n, 4) and
            al_equal(opstr, "h.eq") and
            pairp(tail(args)) and
            (al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) or
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")))):
            return map_put(cond_m, d0, [sym("eq"), nth(0, args), nth(1, args)])
        elif (al_num_eq(n, 10) and al_equal(opstr, "l.val.bits") and (tail(args) is None)):
            return map_put(cond_m, d0, [sym("bits"), head(args)])
        elif (al_num_eq(n, 5) and al_equal(opstr, "l.and")):
            vk = xa_air_opt_l_kgf_var_imm(args)
            src = (cond_m.get(head(vk)) if (pairp(vk) and al_equal(tail(vk), 7)) else None)
            if (pairp(src) and al_eq(head(src), sym("bits"))):
                return map_put(cond_m, d0, [sym("lowtag"), nth(1, src)])
            else:
                return cond_m
        else:
            return cond_m

# `(x-op . k)` for an `l.eq` / `l.ne` comparing the low tag recorded for `x-op` with the constant `k`, else nil.
def xa_air_opt_h_lowtag_test(cond_m, args):
    vk = xa_air_opt_l_kgf_var_imm(args)
    src = (cond_m.get(head(vk)) if pairp(vk) else None)
    if (pairp(src) and al_eq(head(src), sym("lowtag"))):
        return cons(nth(1, src), tail(vk))
    else:
        return None

# Classifies the tests the AIR-H fact pass can decide, only when their operand spines support the specialized
# paths: `h.check`, `h.is`, `h.null?`, and a raw low-tag `l.eq` / `l.ne` (xa-air-opt-h-lowtag-test).
def xa_air_opt_h_facts_inst_class(opstr, dsts, args, cond_m):
    if (not (pairp(dsts) and pairp(args))):
        return None
    elif (al_equal(opstr, "h.check") and pairp(tail(args))):
        return sym("check")
    elif (al_equal(opstr, "h.is") and pairp(tail(args))):
        return sym("is")
    elif al_equal(opstr, "h.null?"):
        return sym("null")
    elif ((al_equal(opstr, "l.eq") or al_equal(opstr, "l.ne")) and
        pairp(xa_air_opt_h_lowtag_test(cond_m, args))):
        return sym("lowtag")
    else:
        return None

# `(x-op . kind)` of a classified test: the tested operand with the queried kind (`h.is`), nil (`h.null?`), or for a
# raw low-tag test the pair `(k . eq-p)` of the constant compared against and whether the test is an `l.eq`.
def xa_air_opt_h_facts_test_spec(class_, opstr, args, cond_m):
    if al_eq(class_, sym("is")):
        return cons(nth(1, args), xa_air_v_op_arg1(nth(0, args)))
    elif al_eq(class_, sym("lowtag")):
        lt = xa_air_opt_h_lowtag_test(cond_m, args)
        return cons(head(lt), cons(tail(lt), al_equal(opstr, "l.eq")))
    else:
        return cons(nth(0, args), None)

# Returns a predicate's proven boolean result, or 'unknown when the facts cannot fold it. A raw low-tag test folds
# either way once the facts name the operand's tag (xa-air-opt-h-facts-known-tag), as a decided `h.is` does.
def xa_air_opt_h_facts_test_truth(class_, xf, kind):
    if al_eq(class_, sym("is")):
        if al_truthy(xa_air_opt_h_facts_satisfy_p(xf, kind)):
            return True
        elif al_truthy(xa_air_opt_h_facts_disjoint_p(xf, kind)):
            return None
        else:
            return sym("unknown")
    elif al_eq(class_, sym("lowtag")):
        tg = xa_air_opt_h_facts_known_tag(xf)
        if (tg < 0):
            return sym("unknown")
        elif al_truthy(tail(kind)):
            return al_equal(tg, head(kind))
        else:
            return al_bool((not al_equal(tg, head(kind))))
    elif al_truthy(xa_air_opt_h_facts_is_nil_p(xf)):
        return True
    elif al_truthy(xa_air_opt_h_facts_non_nil_p(xf)):
        return None
    else:
        return sym("unknown")

# Records the variable tested by an unfolded `h.is` or `h.null?` so its outgoing edges can learn different facts; an
# unfolded raw low-tag test records nothing.
def xa_air_opt_h_facts_test_source(class_, cond_m, d0, x_op, kind):
    if (not al_eq(xa_air_v_op_tag(x_op), sym("var"))):
        return cond_m
    elif al_eq(class_, sym("is")):
        return map_put(cond_m, d0, [sym("is"), kind, xa_air_v_op_arg1(x_op)])
    elif al_eq(class_, sym("null")):
        return map_put(cond_m, d0, [sym("null"), xa_air_v_op_arg1(x_op)])
    else:
        return cond_m

# Single-pass reverse-RPO use-count DCE (max 2 passes if loop-carried; reuses updated uses-m)
def xa_air_opt_dce_rpo_loop_u(blocks, rev_rpo, uses_m, rem_iters, any_changed):
    if (rem_iters <= 0):
        return cons(blocks, any_changed)
    else:
        nb = al_len(blocks)
        res = xa_air_opt_dce_rev_rpo_blks(rev_rpo, blocks, uses_m, {}, None)
        blks_m = nth(0, res)
        uses1 = nth(1, res)
        chg = nth(2, res)
        if (chg is None):
            return cons(blocks, any_changed)
        else:
            nblocks = xa_air_opt_h_merge_blks(blocks, 0, nb, blks_m, None)
            if ((nb <= 1) or (rem_iters <= 1)):
                return cons(nblocks, True)
            else:
                return xa_air_opt_dce_rpo_loop_u(nblocks, rev_rpo, uses1, al_wrap((rem_iters - 1)), True)

# Counts initial uses and runs the bounded reverse-RPO DCE fixpoint loop.
def xa_air_opt_dce_rpo_loop(blocks, rev_rpo, rem_iters, any_changed):
    if (rem_iters <= 0):
        return cons(blocks, any_changed)
    else:
        uses_m = xa_air_opt_count_uses_blks(blocks, 0, al_len(blocks), {})
        return xa_air_opt_dce_rpo_loop_u(blocks, rev_rpo, uses_m, rem_iters, any_changed)

# Runs single-pass reverse-RPO effect-safe DCE, using `!map` `xa-air-opt-dce-live-blks` only when all blocks are
# reachable with neither handler blocks nor `h.case` instructions (preserving exact use-count semantics on exceptional CFGs).
def xa_air_opt_dce_with_rpo(blocks, blkidx, rpo_opt):
    nb = al_len(blocks)
    if (nb <= 0):
        return cons(blocks, None)
    else:
        rpo = ([0] if al_num_eq(nb, 1) else (rpo_opt if (not (rpo_opt is None)) else head(xa_air_opt_blks_rpo(blocks, blkidx))))
        rev_rpo = (rpo if al_num_eq(nb, 1) else reverse(rpo))
        if (al_num_eq(xa_list_len(rpo), nb) and
            (not al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))) and
            (not al_truthy(xa_air_opt_rpo_has_hcase_p(rpo, blocks)))):
            return xa_air_opt_dce_live_blks(rev_rpo, blocks)
        else:
            dr = xa_air_opt_dce_rpo_loop(blocks, rev_rpo, 1, None)
            if (tail(dr) is None):
                return cons(blocks, None)
            else:
                return cons(head(dr), True)

# Mark operands of a retained instruction or terminator in the reverse-SSA sweep. The set is local to this sweep.
# local
# !unique: live: !map, -> !map
def xa_air_opt_dce_live_ops(wl, live: dict[Any, Any]) -> dict[Any, Any]:
    if (wl is None):
        return live
    else:
        op = head(wl)
        rem = tail(wl)
        if (not pairp(op)):
            return xa_air_opt_dce_live_ops(rem, live)
        else:
            tag = head(op)
            if al_eq(tag, sym("var")):
                return xa_air_opt_dce_live_ops(rem, map_put(live, head(tail(op)), 1))
            elif al_eq(tag, sym("blk-ref")):
                args = nth(2, op)
                return xa_air_opt_dce_live_ops((args if (rem is None) else xa_rev_prepend(args, rem)), live)
            elif al_eq(tag, sym("sw-arm")):
                bref = nth(2, op)
                if (pairp(bref) and al_eq(head(bref), sym("blk-ref"))):
                    args = nth(2, bref)
                    return xa_air_opt_dce_live_ops((args if (rem is None) else xa_rev_prepend(args, rem)), live)
                else:
                    return xa_air_opt_dce_live_ops(rem, live)
            else:
                return xa_air_opt_dce_live_ops(rem, live)

# Sweep one block backwards, retaining a unique mark set across both instructions and block boundaries.
# In reverse RPO of reachable SSA, all uses of a result have already been seen at its def, including edge arguments.
# local
# !unique: live: !map
def xa_air_opt_dce_live_sweep(blocks, todo, live: dict[Any, Any], edits, b, insts, i, acc, changed, dst_tail):
    if (i >= 0):
        ins = al_vec_ref(insts, i)
        first = al_eq(dst_tail, sym("start"))
        dsts = (xa_air_inst_dsts(ins) if al_truthy(first) else dst_tail)
        unused = (pairp(dsts) and al_bool((not (head(head(dsts)) in live))))
        if (al_truthy(unused) and pairp(tail(dsts))):
            return xa_air_opt_dce_live_sweep(blocks, todo, live, edits, b, insts, i, acc, changed, tail(dsts))
        elif (al_truthy(unused) and al_truthy(xa_air_opt_dce_dead_effects_p(ins, first))):
            return xa_air_opt_dce_live_sweep(blocks, todo, live, edits, b, insts, al_wrap((i - 1)), (
                acc
                if al_truthy(changed)
                else xa_air_opt_dce_copy_suffix(insts, al_wrap((i + 1)), al_wrap((al_len(insts) - 1)), None)
            ), True, sym("start"))
        else:
            return xa_air_opt_dce_live_sweep(blocks, todo, xa_air_opt_dce_live_ops(xa_air_inst_args(ins), live), edits, b, insts, al_wrap((i - 1)), (cons(ins, acc) if al_truthy(changed) else None), changed, sym("start"))
    else:
        next_edits = (
            (
                lambda blk:
                    map_put(edits, b, xa_air_mk_blk(
                        xa_air_blk_id(blk),
                        xa_air_blk_name(blk),
                        xa_air_blk_params(blk),
                        xa_air_list_to_vec(acc),
                        xa_air_blk_term(blk),
                        xa_air_blk_attrs(blk)
                    ))
            )(al_vec_ref(blocks, b))
            if al_truthy(changed)
            else edits
        )
        if (todo is None):
            if al_num_eq(al_len(next_edits), 0):
                return cons(blocks, None)
            else:
                return cons(xa_air_opt_h_merge_blks(blocks, 0, al_len(blocks), next_edits, None), True)
        else:
            next_b = head(todo)
            blk = al_vec_ref(blocks, next_b)
            next_insts = xa_air_blk_insts(blk)
            term = xa_air_blk_term(blk)
            return xa_air_opt_dce_live_sweep(blocks, tail(todo), (live if (term is None) else xa_air_opt_dce_live_ops(xa_air_term_args(term), live)), next_edits, next_b, next_insts, al_wrap((al_len(next_insts) - 1)), None, None, sym("start"))

# Start the reverse SSA sweep with no open block and a private mark set.
# local
def xa_air_opt_dce_live_blks(rev_rpo, blocks):
    return xa_air_opt_dce_live_sweep(blocks, rev_rpo, {}, {}, -1, None, -1, None, None, sym("start"))

# DCE after unreachable pruning. Keep use-count semantics on exceptional CFGs, or if no full RPO is available.
def xa_air_opt_dce_after_prune(pr, exceptional):
    blocks = nth(0, pr)
    nb = al_len(blocks)
    rpo = nth(3, pr)
    if ((not al_truthy(exceptional)) and al_num_eq(nb, 1)):
        return xa_air_opt_dce_live_blks([0], blocks)
    elif ((not al_truthy(exceptional)) and pairp(rpo) and al_num_eq(xa_list_len(rpo), nb)):
        return xa_air_opt_dce_live_blks(reverse(rpo), blocks)
    else:
        return xa_air_opt_dce_with_rpo(blocks, nth(1, pr), rpo)

# Runs reverse-RPO effect-safe DCE without a cached RPO, returning `(blocks . changed-p)`.
def xa_air_opt_dce_core(blocks, blkidx):
    return xa_air_opt_dce_with_rpo(blocks, blkidx, None)

# Standalone reverse-RPO effect-safe DCE pass on an AIR function, rebuilding metadata if modified.
def xa_air_opt_dce_fn(fn):
    dr = xa_air_opt_dce_core(xa_air_fn_blocks(fn), xa_air_fn_blkidx(fn))
    if (tail(dr) is None):
        return fn
    else:
        return xa_air_opt_rebuild_fn(fn, head(dr))

# Canonical ordered strict predicate of an `l.fcmp` operand list, "olt" or "ogt" (aliases included), else nil.
def xa_air_opt_l_fmm_pred(args):
    p = (
        str(xa_air_v_op_arg1(head(args)))
        if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
        else ""
    )
    if (al_equal(p, "olt") or al_equal(p, "lt") or al_equal(p, "<")):
        return "olt"
    elif (al_equal(p, "ogt") or al_equal(p, "gt") or al_equal(p, ">")):
        return "ogt"
    else:
        return None

# The `l.fcmp` instruction of `insts` that defines `c` (scanning back from index `i`), or nil.
def xa_air_opt_l_fmm_def(insts, i: int, c):
    if (i < 0):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and al_equal(str(head(head(ds))), str(c))):
            if al_equal(str(xa_air_inst_op(ins)), "l.fcmp"):
                return ins
            else:
                return None
        else:
            return xa_air_opt_l_fmm_def(insts, al_wrap((i - 1)), c)

# Index of the only position where operand lists `xs` and `ys` (equal length) differ, else -1.
def xa_air_opt_l_fmm_diff(xs, ys, i: int, k: int) -> int:
    if ((xs is None) and (ys is None)):
        return k
    elif ((xs is None) or (ys is None)):
        return -1
    elif al_equal(head(xs), head(ys)):
        return xa_air_opt_l_fmm_diff(tail(xs), tail(ys), al_wrap((i + 1)), k)
    elif (k >= 0):
        return -1
    else:
        return xa_air_opt_l_fmm_diff(tail(xs), tail(ys), al_wrap((i + 1)), i)

# `(op p q)` computing what a `br` on `l.fcmp pred x y` passes (`tv` when true, `fv` when false), or nil.
def xa_air_opt_l_fmm_sel(pred, x, y, tv, fv):
    if (al_equal(tv, x) and al_equal(fv, y)):
        return [("l.fmin" if al_equal(pred, "olt") else "l.fmax"), x, y]
    elif (al_equal(tv, y) and al_equal(fv, x)):
        return [("l.fmax" if al_equal(pred, "olt") else "l.fmin"), y, x]
    else:
        return None

# Copy of operand list `xs` with position `k` replaced by `op`.
def xa_air_opt_l_fmm_put(xs, k: int, op, i: int, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_opt_l_fmm_put(tail(xs), k, op, al_wrap((i + 1)), cons((op if al_num_eq(i, k) else head(xs)), acc))

# `(args k1 k2)` locating the one differing operand of two operand lists: top-level position k1 (k2 = -1), or
# position k2 inside the `blk-ref` both lists hold at k1 (same target). Nil unless exactly one operand differs.
def xa_air_opt_l_fmm_path(xs, ys):
    k1 = xa_air_opt_l_fmm_diff(xs, ys, 0, -1)
    if (k1 < 0):
        return None
    else:
        a = nth(k1, xs)
        b = nth(k1, ys)
        if (al_eq(xa_air_v_op_tag(a), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(b), sym("blk-ref")) and
            al_equal(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b))):
            k2 = xa_air_opt_l_fmm_diff(xa_air_v_op_arg2(a), xa_air_v_op_arg2(b), 0, -1)
            if (k2 < 0):
                return None
            else:
                return [xs, k1, k2]
        else:
            return [xs, k1, -1]

# The operand at path `p` (xa-air-opt-l-fmm-path) of operand list `xs`.
def xa_air_opt_l_fmm_at(xs, p):
    if (nth(2, p) < 0):
        return nth(nth(1, p), xs)
    else:
        return nth(nth(2, p), xa_air_v_op_arg2(nth(nth(1, p), xs)))

# Operand list `xs` with the operand at path `p` replaced by `op`.
def xa_air_opt_l_fmm_set(xs, p, op):
    k1 = nth(1, p)
    k2 = nth(2, p)
    if (k2 < 0):
        return xa_air_opt_l_fmm_put(xs, k1, op, 0, None)
    else:
        r = nth(k1, xs)
        return xa_air_opt_l_fmm_put(xs, k1, [sym("blk-ref"), xa_air_v_op_arg1(r), xa_air_opt_l_fmm_put(xa_air_v_op_arg2(r), k2, op, 0, None)], 0, None)

# The empty, parameterless and attribute-free block the argument-free target `r` names, or nil.
def xa_air_opt_l_fmm_arm(r, blocks, blkidx):
    bi = (blkidx.get(xa_air_v_op_arg1(r)) if (xa_air_v_op_arg2(r) is None) else None)
    if (bi is None):
        return None
    else:
        b = al_vec_ref(blocks, bi)
        if ((xa_air_blk_params(b) is None) and
            al_num_eq(al_len(xa_air_blk_insts(b)), 0) and
            (xa_air_blk_attrs(b) is None) and
            (not (xa_air_blk_term(b) is None))):
            return b
        else:
            return None

# `(term-op attrs src t-args f-args path)` of the select a `br` with targets `r1` / `r2` performs (see the section
# comment), or nil: one block J reached with different arguments, or two empty arms with matching terminators.
def xa_air_opt_l_fmm_shape(r1, r2, term, blocks, blkidx):
    if al_equal(xa_air_v_op_arg1(r1), xa_air_v_op_arg1(r2)):
        p = xa_air_opt_l_fmm_path([r1], [r2])
        if (p is None):
            return None
        else:
            return ["jump", None, xa_air_term_src(term), [r1], [r2], p]
    else:
        b1 = xa_air_opt_l_fmm_arm(r1, blocks, blkidx)
        b2 = (None if (b1 is None) else xa_air_opt_l_fmm_arm(r2, blocks, blkidx))
        t1 = (None if (b2 is None) else xa_air_blk_term(b1))
        t2 = (None if (b2 is None) else xa_air_blk_term(b2))
        op = ("" if (b2 is None) else str(xa_air_term_op(t1)))
        if ((not (b2 is None)) and
            al_equal(op, str(xa_air_term_op(t2))) and
            (al_equal(op, "ret") or
                al_equal(op, "jump") or
                al_equal(op, "tailcall") or
                al_equal(op, "tailcall.u")) and
            al_equal(xa_air_term_attrs(t1), xa_air_term_attrs(t2))):
            p = xa_air_opt_l_fmm_path(xa_air_term_args(t1), xa_air_term_args(t2))
            if (p is None):
                return None
            else:
                return [op, xa_air_term_attrs(t1), xa_air_term_src(t1), xa_air_term_args(t1), xa_air_term_args(t2), p]
        else:
            return None

# Name of the block parameter receiving the selected value at path `p` of operand list `xs` (the parameter of the
# `blk-ref` target at the inner position), or nil when the value leaves through a `ret` / `tailcall` operand.
def xa_air_opt_l_fmm_dest(xs, p, blocks, blkidx):
    if (nth(2, p) < 0):
        return None
    else:
        bi = blkidx.get(xa_air_v_op_arg1(nth(nth(1, p), xs)))
        if (bi is None):
            return None
        else:
            return xa_air_v_param_name(nth(nth(2, p), xa_air_blk_params(al_vec_ref(blocks, bi))))

# Pushes onto `acc` the names of the parameters of `tparams` that edge arguments `as` pass `(var n)` to.
def xa_air_opt_l_fmm_flow_args(as_, tparams, n, acc):
    if ((not pairp(as_)) or (not pairp(tparams))):
        return acc
    else:
        return xa_air_opt_l_fmm_flow_args(tail(as_), tail(tparams), n, (
            cons(xa_air_v_param_name(head(tparams)), acc)
            if (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and al_equal(xa_air_v_op_arg1(head(as_)), n))
            else acc
        ))

# Pushes onto `acc` the parameters that the `blk-ref` operands among `ops` pass `(var n)` to.
def xa_air_opt_l_fmm_flow_refs(ops, n, blocks, blkidx, acc):
    if (not pairp(ops)):
        return acc
    else:
        o = head(ops)
        bi = (blkidx.get(xa_air_v_op_arg1(o)) if al_eq(xa_air_v_op_tag(o), sym("blk-ref")) else None)
        return xa_air_opt_l_fmm_flow_refs(tail(ops), n, blocks, blkidx, (
            acc
            if (bi is None)
            else xa_air_opt_l_fmm_flow_args(xa_air_v_op_arg2(o), xa_air_blk_params(al_vec_ref(blocks, bi)), n, acc)
        ))

# Pushes onto `acc` every block parameter some terminator of blocks b..nb-1 passes `(var n)` to.
def xa_air_opt_l_fmm_flows(blocks, b: int, nb: int, n, blkidx, acc):
    if (b >= nb):
        return acc
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_opt_l_fmm_flows(blocks, al_wrap((b + 1)), nb, n, blkidx, (
            acc
            if (tm is None)
            else xa_air_opt_l_fmm_flow_refs(xa_air_term_args(tm), n, blocks, blkidx, acc)
        ))

# True when a name of worklist `wl` reaches, through block-parameter edges, operand name `xn` or `yn`: the select is
# a loop-carried reduction. A walk past `fuel` names counts as one (keeping the branch is always correct).
def xa_air_opt_l_fmm_carried_p(wl, seen, blocks, blkidx, xn, yn, fuel: int):
    if (wl is None):
        return None
    elif (head(wl) in seen):
        return xa_air_opt_l_fmm_carried_p(tail(wl), seen, blocks, blkidx, xn, yn, fuel)
    elif (al_equal(head(wl), xn) or al_equal(head(wl), yn) or (fuel <= 0)):
        return True
    else:
        return xa_air_opt_l_fmm_carried_p(xa_air_opt_l_fmm_flows(blocks, 0, al_len(blocks), head(wl), blkidx, tail(wl)), map_put(seen, head(wl), True), blocks, blkidx, xn, yn, al_wrap((fuel - 1)))

# Set of the names worklist `wl` reaches through block-parameter edges (at most `fuel` names): where the selected
# value travels once its `br` becomes a select.
def xa_air_opt_l_fmm_reach(wl, seen, blocks, blkidx, fuel: int):
    if ((wl is None) or (fuel <= 0)):
        return seen
    elif (head(wl) in seen):
        return xa_air_opt_l_fmm_reach(tail(wl), seen, blocks, blkidx, fuel)
    else:
        return xa_air_opt_l_fmm_reach(xa_air_opt_l_fmm_flows(blocks, 0, al_len(blocks), head(wl), blkidx, tail(wl)), map_put(seen, head(wl), True), blocks, blkidx, al_wrap((fuel - 1)))

# The instruction defining SSA name `n` according to `valtbl` (checked against `blocks`), or nil for a block
# parameter, an unknown name or a stale entry.
def xa_air_opt_l_fmm_def_inst(n, blocks, valtbl):
    ve = valtbl.get(n)
    bi = (nth(3, ve) if pairp(ve) else None)
    ii = (nth(4, ve) if pairp(ve) else None)
    insts = (
        xa_air_blk_insts(al_vec_ref(blocks, bi))
        if (numberp(bi) and numberp(ii) and (bi >= 0) and (bi < al_len(blocks)) and (ii >= 0))
        else None
    )
    ins = (al_vec_ref(insts, ii) if ((not (insts is None)) and (ii < al_len(insts))) else None)
    ds = (None if (ins is None) else xa_air_inst_dsts(ins))
    if (pairp(ds) and al_equal(str(head(head(ds))), str(n))):
        return ins
    else:
        return None

# Base name `n` with `h.refine` / `l.copy` renamings peeled (at most `k` steps), so one vector has one name.
def xa_air_opt_l_fmm_base(n, blocks, valtbl, k: int):
    ins = (xa_air_opt_l_fmm_def_inst(n, blocks, valtbl) if (k > 0) else None)
    op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    a = (None if (ins is None) else xa_air_inst_args(ins))
    if ((al_equal(op, "h.refine") or al_equal(op, "l.copy")) and
        pairp(a) and
        al_eq(xa_air_v_op_tag(head(a)), sym("var"))):
        return xa_air_opt_l_fmm_base(xa_air_v_op_arg1(head(a)), blocks, valtbl, al_wrap((k - 1)))
    else:
        return n

# Integer of immediate operand `op` when its magnitude is below 2^28, or nil: with every affine coefficient and
# constant also kept below 2^28 (xa-air-opt-l-fmm-lin-ok), no product of two of them reaches the 61-bit fixnum range.
def xa_air_opt_l_fmm_imm(op):
    v = (xa_air_v_op_arg1(op) if (pairp(op) and al_eq(xa_air_v_op_tag(op), sym("imm-i"))) else None)
    if (numberp(v) and (v < 268435456) and (v > -268435456)):
        return v
    else:
        return None

# Affine form `(root k c)` of integer operand `op`: its word is `k * U(root) + c`, U(root) the integer of a fixnum val
# root (word `8 * U`) or the word of an i64 root, through `l.val.bits`, `l.fix.word`, `h.refine`, `l.add` / `l.sub`,
# constant `l.mul` / `l.shl`, exact `l.sar`, and join parameters (xa-air-opt-l-fmm-lin-param). `(nil 0 c)` is a
# constant, nil unknown (past `fuel` levels or terms beyond 2^28). One query memoizes every name it reaches
# (xa-air-opt-l-fmm-lin-m), so a shared operand DAG costs time linear in its size.
def xa_air_opt_l_fmm_lin(op, blocks, blkidx, valtbl, fuel: int):
    return head(xa_air_opt_l_fmm_lin_m(op, blocks, blkidx, valtbl, fuel, {}))

# xa-air-opt-l-fmm-lin as `(form . memo)`, where `memo` maps each SSA name already analyzed to its form ('none for
# unknown).
def xa_air_opt_l_fmm_lin_m(op, blocks, blkidx, valtbl, fuel: int, memo):
    c = xa_air_opt_l_fmm_imm(op)
    if (not (c is None)):
        return cons([None, 0, c], memo)
    elif ((fuel <= 0) or (not pairp(op)) or (not al_eq(xa_air_v_op_tag(op), sym("var")))):
        return cons(None, memo)
    else:
        return xa_air_opt_l_fmm_lin_memo(xa_air_v_op_arg1(op), blocks, blkidx, valtbl, fuel, memo)

# `(form . memo)` of SSA name `n`: its memo entry, or xa-air-opt-l-fmm-lin-name's result recorded under `n`. The name
# is marked 'none while it is being analyzed, so a cycle through join parameters reads it as unknown.
def xa_air_opt_l_fmm_lin_memo(n, blocks, blkidx, valtbl, fuel: int, memo):
    hit = memo.get(n)
    if (not (hit is None)):
        return cons((None if al_eq(hit, sym("none")) else hit), memo)
    else:
        r = xa_air_opt_l_fmm_lin_name(n, blocks, blkidx, valtbl, al_wrap((fuel - 1)), map_put(memo, n, sym("none")))
        return cons(head(r), map_put(tail(r), n, (sym("none") if (head(r) is None) else head(r))))

# `(form . memo)` of SSA name `n` from its defining instruction, or as a block parameter (xa-air-opt-l-fmm-lin-param).
def xa_air_opt_l_fmm_lin_name(n, blocks, blkidx, valtbl, fuel: int, memo):
    ins = xa_air_opt_l_fmm_def_inst(n, blocks, valtbl)
    o = ("" if (ins is None) else str(xa_air_inst_op(ins)))
    a = (None if (ins is None) else xa_air_inst_args(ins))
    if (ins is None):
        return xa_air_opt_l_fmm_lin_param(n, blocks, blkidx, valtbl, fuel, memo)
    elif (al_equal(o, "l.val.bits") or
        al_equal(o, "l.fix.word") or
        al_equal(o, "h.refine") or
        al_equal(o, "l.copy")):
        return xa_air_opt_l_fmm_lin_m(head(a), blocks, blkidx, valtbl, fuel, memo)
    elif al_equal(o, "h.const"):
        k = xa_air_opt_l_fmm_imm(head(a))
        return cons((None if (k is None) else xa_air_opt_l_fmm_lin_ok([None, 0, al_wrap((8 * k))])), memo)
    elif (al_equal(o, "l.add") or
        al_equal(o, "l.sub") or
        al_equal(o, "l.mul") or
        al_equal(o, "l.shl") or
        al_equal(o, "l.sar")):
        return xa_air_opt_l_fmm_lin_bin(o, a, blocks, blkidx, valtbl, fuel, memo)
    else:
        return cons(None, memo)

# `(form . memo)` of binary AIR-L integer op `o` on operand list `a` (xa-air-opt-l-fmm-lin-arith of both forms).
def xa_air_opt_l_fmm_lin_bin(o, a, blocks, blkidx, valtbl, fuel: int, memo):
    p = xa_air_opt_l_fmm_lin_m(head(a), blocks, blkidx, valtbl, fuel, memo)
    q = xa_air_opt_l_fmm_lin_m(nth(1, a), blocks, blkidx, valtbl, fuel, tail(p))
    return cons(xa_air_opt_l_fmm_lin_ok(xa_air_opt_l_fmm_lin_arith(o, head(p), head(q))), tail(q))

# Affine form `l` when its coefficient and constant stay below 2^28 (so a product of two terms stays below 2^56),
# else nil.
def xa_air_opt_l_fmm_lin_ok(l):
    if (pairp(l) and
        (nth(1, l) < 268435456) and
        (nth(1, l) > -268435456) and
        (nth(2, l) < 268435456) and
        (nth(2, l) > -268435456)):
        return l
    else:
        return None

# Affine form of AIR-L integer op `o` (l.add, l.sub, l.mul, l.shl, l.sar) of affine operands `p` and `q`, or nil:
# products and shifts need a constant factor (shifts by at most 28), and a right shift only applies when it divides
# both terms exactly.
def xa_air_opt_l_fmm_lin_arith(o, p, q):
    if ((p is None) or (q is None)):
        return None
    elif al_equal(o, "l.add"):
        return xa_air_opt_l_fmm_lin_sum(p, q, 1)
    elif al_equal(o, "l.sub"):
        return xa_air_opt_l_fmm_lin_sum(p, q, -1)
    elif (al_equal(o, "l.mul") and (head(q) is None)):
        return [head(p), al_wrap((nth(1, p) * nth(2, q))), al_wrap((nth(2, p) * nth(2, q)))]
    elif (al_equal(o, "l.mul") and (head(p) is None)):
        return [head(q), al_wrap((nth(1, q) * nth(2, p))), al_wrap((nth(2, q) * nth(2, p)))]
    elif ((not (head(q) is None)) or (nth(2, q) < 0) or (nth(2, q) > 28)):
        return None
    elif al_equal(o, "l.shl"):
        return [
            head(p),
            al_wrap((nth(1, p) * al_wrap((1 << (nth(2, q) & 63))))),
            al_wrap((nth(2, p) * al_wrap((1 << (nth(2, q) & 63)))))
        ]
    elif (al_equal(o, "l.sar") and
        al_num_eq((nth(1, p) % al_wrap((1 << (nth(2, q) & 63)))), 0) and
        al_num_eq((nth(2, p) % al_wrap((1 << (nth(2, q) & 63)))), 0)):
        return [
            head(p),
            al_wrap((nth(1, p) // al_wrap((1 << (nth(2, q) & 63))))),
            al_wrap((nth(2, p) // al_wrap((1 << (nth(2, q) & 63)))))
        ]
    else:
        return None

# Affine `p + s * q` (s = 1 or -1) when the operands share their root or one is a constant, else nil.
def xa_air_opt_l_fmm_lin_sum(p, q, s: int):
    if (head(q) is None):
        return [head(p), nth(1, p), al_wrap((nth(2, p) + al_wrap((s * nth(2, q)))))]
    elif (head(p) is None):
        return [head(q), al_wrap((s * nth(1, q))), al_wrap((nth(2, p) + al_wrap((s * nth(2, q)))))]
    elif al_equal(head(p), head(q)):
        k = al_wrap((nth(1, p) + al_wrap((s * nth(1, q)))))
        return [(None if al_num_eq(k, 0) else head(p)), k, al_wrap((nth(2, p) + al_wrap((s * nth(2, q)))))]
    else:
        return None

# `(form . memo)` of block parameter `n`: itself as a root (`k` 8 for a val, 1 for an i64) in a loop header, an entry
# block or when its incoming values disagree, else the common form of the values its non-cold predecessors pass.
def xa_air_opt_l_fmm_lin_param(n, blocks, blkidx, valtbl, fuel: int, memo):
    ve = valtbl.get(n)
    bi = (nth(3, ve) if pairp(ve) else None)
    root = [n, (8 if (pairp(ve) and al_truthy(xa_air_v_type_is_p(nth(1, ve), "val"))) else 1), 0]
    tb = (al_vec_ref(blocks, bi) if (numberp(bi) and (bi >= 0) and (bi < al_len(blocks))) else None)
    if ((tb is None) or al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(tb), "loop-header"))):
        return cons(root, memo)
    else:
        u = xa_air_opt_l_fmm_lin_in(blocks, 0, al_len(blocks), tb, n, blkidx, valtbl, fuel, cons(sym("none"), memo))
        return cons((root if (al_eq(head(u), sym("none")) or al_eq(head(u), sym("mixed"))) else head(u)), tail(u))

# Unifies the affine forms of the values the terminators of the non-cold blocks b..nb-1 pass to parameter `n` of
# block `tb`, from state `st` = `(acc . memo)`: `acc` is `'none` before any value, then their common form, or `'mixed`
# once one differs.
def xa_air_opt_l_fmm_lin_in(blocks, b: int, nb: int, tb, n, blkidx, valtbl, fuel: int, st):
    if ((b >= nb) or al_eq(head(st), sym("mixed"))):
        return st
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        ops = (
            None
            if ((tm is None) or al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")))
            else xa_air_opt_l_fmm_edge_args(xa_air_term_args(tm), xa_air_blk_name(tb), xa_air_opt_l_fmm_param_pos(xa_air_blk_params(tb), n, 0), None)
        )
        return xa_air_opt_l_fmm_lin_in(blocks, al_wrap((b + 1)), nb, tb, n, blkidx, valtbl, fuel, xa_air_opt_l_fmm_lin_join(ops, blocks, blkidx, valtbl, fuel, st))

# Folds the affine forms of operands `ops` into unification state `st` (see xa-air-opt-l-fmm-lin-in).
def xa_air_opt_l_fmm_lin_join(ops, blocks, blkidx, valtbl, fuel: int, st):
    if ((not pairp(ops)) or al_eq(head(st), sym("mixed"))):
        return st
    else:
        r = xa_air_opt_l_fmm_lin_m(head(ops), blocks, blkidx, valtbl, fuel, tail(st))
        l = head(r)
        acc = head(st)
        return xa_air_opt_l_fmm_lin_join(tail(ops), blocks, blkidx, valtbl, fuel, cons(
            (sym("mixed") if (l is None) else (l if al_eq(acc, sym("none")) else (acc if al_equal(acc, l) else sym("mixed")))),
            tail(r)
        ))

# Index of the parameter named `n` in block parameter list `ps` (from `i`), or -1.
def xa_air_opt_l_fmm_param_pos(ps, n, i: int) -> int:
    if (not pairp(ps)):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), n):
        return i
    else:
        return xa_air_opt_l_fmm_param_pos(tail(ps), n, al_wrap((i + 1)))

# Pushes onto `acc` the operand at position `k` of every `blk-ref` to block `name` among terminator operands `ops`.
def xa_air_opt_l_fmm_edge_args(ops, name, k: int, acc):
    if ((not pairp(ops)) or (k < 0)):
        return acc
    elif (al_eq(xa_air_v_op_tag(head(ops)), sym("blk-ref")) and
        al_equal(xa_air_v_op_arg1(head(ops)), name) and
        (k < xa_list_len(xa_air_v_op_arg2(head(ops))))):
        return xa_air_opt_l_fmm_edge_args(tail(ops), name, k, cons(nth(k, xa_air_v_op_arg2(head(ops))), acc))
    else:
        return xa_air_opt_l_fmm_edge_args(tail(ops), name, k, acc)

# Per-iteration step of induction root `r` in U(r) units: the common `c / k0` of the incoming values of `r` affine in
# `r` itself (`(r k0 c)`, a latch's update), or nil when there is none, they differ or the step is 0.
def xa_air_opt_l_fmm_iv_step(r, k0: int, blocks, blkidx, valtbl):
    ve = valtbl.get(r)
    bi = (nth(3, ve) if pairp(ve) else None)
    tb = (al_vec_ref(blocks, bi) if (numberp(bi) and (bi >= 0) and (bi < al_len(blocks))) else None)
    pos = (-1 if (tb is None) else xa_air_opt_l_fmm_param_pos(xa_air_blk_params(tb), r, 0))
    ins = (
        None
        if (pos < 0)
        else xa_air_opt_l_fmm_all_in(blocks, 0, al_len(blocks), xa_air_blk_name(tb), pos, None)
    )
    st = xa_air_opt_l_fmm_steps(ins, r, k0, blocks, blkidx, valtbl, sym("none"))
    if (al_eq(st, sym("none")) or al_eq(st, sym("mixed")) or al_num_eq(st, 0)):
        return None
    else:
        return st

# Every operand the terminators of blocks b..nb-1 pass at position `k` to block `name`.
def xa_air_opt_l_fmm_all_in(blocks, b: int, nb: int, name, k: int, acc):
    if (b >= nb):
        return acc
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_air_opt_l_fmm_all_in(blocks, al_wrap((b + 1)), nb, name, k, (acc if (tm is None) else xa_air_opt_l_fmm_edge_args(xa_air_term_args(tm), name, k, acc)))

# Folds the steps of the incoming values `ops` of root `r` (xa-air-opt-l-fmm-iv-step) into `acc`.
def xa_air_opt_l_fmm_steps(ops, r, k0: int, blocks, blkidx, valtbl, acc):
    if ((not pairp(ops)) or al_eq(acc, sym("mixed"))):
        return acc
    else:
        l = xa_air_opt_l_fmm_lin(head(ops), blocks, blkidx, valtbl, 24)
        return xa_air_opt_l_fmm_steps(tail(ops), r, k0, blocks, blkidx, valtbl, (acc if ((l is None) or (not al_equal(head(l), r))) else (sym("mixed") if ((not al_num_eq(nth(1, l), k0)) or (not al_num_eq((nth(2, l) % k0), 0))) else (al_wrap((nth(2, l) // k0)) if (al_eq(acc, sym("none")) or al_num_eq(acc, al_wrap((nth(2, l) // k0)))) else sym("mixed")))))

# Affine byte offset `(root k c)` of memory instruction `ins` (`disp` for l.load / l.store, `idx * scale + disp` for
# l.loadx / l.storex), or nil.
def xa_air_opt_l_fmm_addr(ins, blocks, blkidx, valtbl):
    o = str(xa_air_inst_op(ins))
    a = xa_air_inst_args(ins)
    if ((al_equal(o, "l.load") or al_equal(o, "l.store")) and
        (not (xa_air_opt_l_fmm_imm(nth(2, a)) is None))):
        return [None, 0, xa_air_opt_l_fmm_imm(nth(2, a))]
    elif (al_equal(o, "l.loadx") or al_equal(o, "l.storex")):
        l = xa_air_opt_l_fmm_lin(nth(2, a), blocks, blkidx, valtbl, 24)
        s = xa_air_opt_l_fmm_imm(nth(3, a))
        d = xa_air_opt_l_fmm_imm(nth(4, a))
        if ((l is None) or (s is None) or (d is None)):
            return None
        else:
            return xa_air_opt_l_fmm_lin_ok([head(l), al_wrap((nth(1, l) * s)), al_wrap((al_wrap((nth(2, l) * s)) + d))])
    else:
        return None

# Pushes onto `acc` `(base addr)` (canonical base, xa-air-opt-l-fmm-addr) for every `l.store` / `l.storex` of `insts`
# from index `i` whose stored value (its last operand) is a name of set `vals`.
def xa_air_opt_l_fmm_blk_stores(insts: list[Any], i: int, blocks, blkidx, vals, valtbl, acc):
    if (i >= al_len(insts)):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        a = xa_air_inst_args(ins)
        v = (
            head(reverse(a))
            if ((al_equal(op, "l.store") or al_equal(op, "l.storex")) and pairp(a) and pairp(tail(a)))
            else None
        )
        return xa_air_opt_l_fmm_blk_stores(insts, al_wrap((i + 1)), blocks, blkidx, vals, valtbl, (
            cons(
                [
                    xa_air_opt_l_fmm_base(xa_air_v_op_arg1(nth(1, a)), blocks, valtbl, 8),
                    xa_air_opt_l_fmm_addr(ins, blocks, blkidx, valtbl)
                ],
                acc
            )
            if ((not (v is None)) and
                al_eq(xa_air_v_op_tag(v), sym("var")) and
                (xa_air_v_op_arg1(v) in vals) and
                al_eq(xa_air_v_op_tag(nth(1, a)), sym("var")))
            else acc
        ))

# xa-air-opt-l-fmm-blk-stores over blocks b..nb-1.
def xa_air_opt_l_fmm_mem_scan(blocks, b: int, nb: int, blkidx, vals, valtbl, acc):
    if (b >= nb):
        return acc
    else:
        return xa_air_opt_l_fmm_mem_scan(blocks, al_wrap((b + 1)), nb, blkidx, vals, valtbl, xa_air_opt_l_fmm_blk_stores(xa_air_blk_insts(al_vec_ref(blocks, b)), 0, blocks, blkidx, vals, valtbl, acc))

# `(base addr)` of every `l.load` / `l.loadx` that names of worklist `wl` are, or are computed from through
# instruction operands (at most `fuel` names, block parameters ending a path), pushed onto `acc`.
def xa_air_opt_l_fmm_loads(wl, seen, blocks, blkidx, valtbl, fuel: int, acc):
    if ((wl is None) or (fuel <= 0)):
        return acc
    elif ((head(wl) is None) or (head(wl) in seen)):
        return xa_air_opt_l_fmm_loads(tail(wl), seen, blocks, blkidx, valtbl, fuel, acc)
    else:
        ins = xa_air_opt_l_fmm_def_inst(head(wl), blocks, valtbl)
        op = ("" if (ins is None) else str(xa_air_inst_op(ins)))
        a = (None if (ins is None) else xa_air_inst_args(ins))
        ld = (
            (al_equal(op, "l.load") or al_equal(op, "l.loadx")) and
            (pairp(tail(a)) and al_eq(xa_air_v_op_tag(nth(1, a)), sym("var")))
        )
        return xa_air_opt_l_fmm_loads(xa_air_opt_l_fmm_var_names(a, tail(wl)), map_put(seen, head(wl), True), blocks, blkidx, valtbl, al_wrap((fuel - 1)), (
            cons(
                [
                    xa_air_opt_l_fmm_base(xa_air_v_op_arg1(nth(1, a)), blocks, valtbl, 8),
                    xa_air_opt_l_fmm_addr(ins, blocks, blkidx, valtbl)
                ],
                acc
            )
            if al_truthy(ld)
            else acc
        ))

# Pushes onto `acc` the names of the `(var n)` operands of operand list `ops`.
def xa_air_opt_l_fmm_var_names(ops, acc):
    if (not pairp(ops)):
        return acc
    elif al_eq(xa_air_v_op_tag(head(ops)), sym("var")):
        return xa_air_opt_l_fmm_var_names(tail(ops), cons(xa_air_v_op_arg1(head(ops)), acc))
    else:
        return xa_air_opt_l_fmm_var_names(tail(ops), acc)

# True when load `ld` reads, a whole positive number of iterations later, the element store `st` writes (both
# `(base addr)`): one base and root, one nonzero coefficient `k`, and `(c_st - c_ld) / (k * step)` an integer >= 1.
def xa_air_opt_l_fmm_lag_p(st, ld, blocks, blkidx, valtbl):
    sa = nth(1, st)
    la = nth(1, ld)
    r = (head(sa) if pairp(sa) else None)
    k = (nth(1, sa) if pairp(sa) else 0)
    ve = (None if (r is None) else valtbl.get(r))
    dlt = (
        xa_air_opt_l_fmm_iv_step(r, (8 if (pairp(ve) and al_truthy(xa_air_v_type_is_p(nth(1, ve), "val"))) else 1), blocks, blkidx, valtbl)
        if ((not (r is None)) and
            al_equal(head(st), head(ld)) and
            pairp(la) and
            al_equal(head(la), r) and
            al_num_eq(nth(1, la), k) and
            (not al_num_eq(k, 0)))
        else None
    )
    u = (0 if (dlt is None) else al_wrap((k * dlt)))
    d = (0 if (dlt is None) else al_wrap((nth(2, sa) - nth(2, la))))
    return (
        al_bool((not al_num_eq(u, 0))) and
        (al_bool(al_num_eq((d % u), 0)) and al_bool((al_wrap((d // u)) >= 1)))
    )

# True when some store of `sts` and load of `lds` satisfy xa-air-opt-l-fmm-lag-p.
def xa_air_opt_l_fmm_any_lag_p(sts, lds, all_lds, blocks, blkidx, valtbl):
    if (not pairp(sts)):
        return None
    elif (not pairp(lds)):
        return xa_air_opt_l_fmm_any_lag_p(tail(sts), all_lds, all_lds, blocks, blkidx, valtbl)
    elif al_truthy(xa_air_opt_l_fmm_lag_p(head(sts), head(lds), blocks, blkidx, valtbl)):
        return True
    else:
        return xa_air_opt_l_fmm_any_lag_p(sts, tail(lds), all_lds, blocks, blkidx, valtbl)

# True when the select is carried through memory: a value it reaches (xa-air-opt-l-fmm-reach from `dst`) is stored to
# an element that a load feeding operand `x` or `y` reads on a later iteration of the store's induction variable
# (xa-air-opt-l-fmm-lag-p: a projected Gauss-Seidel sweep reads v[i-1] after writing v[i] = max(...) on the iteration
# before). A select would put its latency on that recurrence every iteration, while a predicted branch whose taken arm
# is a fresh load breaks the chain; an in-place v[i] = min(v[i], d) or a store to other elements keeps its select.
def xa_air_opt_l_fmm_mem_carried_p(blocks, blkidx, valtbl, dst, x, y):
    vals = xa_air_opt_l_fmm_reach([dst], {}, blocks, blkidx, 64)
    sts = xa_air_opt_l_fmm_mem_scan(blocks, 0, al_len(blocks), blkidx, vals, valtbl, None)
    lds = (
        xa_air_opt_l_fmm_loads(xa_air_opt_l_fmm_var_names([x, y], None), {}, blocks, blkidx, valtbl, 96, None)
        if pairp(sts)
        else None
    )
    return xa_air_opt_l_fmm_any_lag_p(sts, lds, lds, blocks, blkidx, valtbl)

# `(sel shape fcmp-inst)` when block `blk` ends in a fusable min/max `br` (see the section comment), else nil.
def xa_air_opt_l_fmm_match(blk, blocks, blkidx, valtbl):
    term = xa_air_blk_term(blk)
    targs = (
        xa_air_term_args(term)
        if ((not (term is None)) and al_equal(str(xa_air_term_op(term)), "br"))
        else None
    )
    shp = (
        xa_air_opt_l_fmm_shape(nth(1, targs), nth(2, targs), term, blocks, blkidx)
        if (pairp(targs) and
            al_num_eq(xa_list_len(targs), 3) and
            al_eq(xa_air_v_op_tag(nth(0, targs)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, targs)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, targs)), sym("blk-ref")))
        else None
    )
    insts = xa_air_blk_insts(blk)
    ci = (
        None
        if (shp is None)
        else xa_air_opt_l_fmm_def(insts, al_wrap((al_len(insts) - 1)), xa_air_v_op_arg1(nth(0, targs)))
    )
    cargs = (None if (ci is None) else xa_air_inst_args(ci))
    pred = (
        None
        if ((ci is None) or (not al_num_eq(xa_list_len(cargs), 3)))
        else xa_air_opt_l_fmm_pred(cargs)
    )
    tv = (None if (pred is None) else xa_air_opt_l_fmm_at(nth(3, shp), nth(5, shp)))
    fv = (None if (pred is None) else xa_air_opt_l_fmm_at(nth(4, shp), nth(5, shp)))
    if ((not (pred is None)) and
        al_eq(xa_air_v_op_tag(tv), sym("var")) and
        al_eq(xa_air_v_op_tag(fv), sym("var")) and
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(tv, valtbl), "f64")) and
        al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(fv, valtbl), "f64"))):
        sel = xa_air_opt_l_fmm_sel(pred, nth(1, cargs), nth(2, cargs), tv, fv)
        dst = (None if (sel is None) else xa_air_opt_l_fmm_dest(nth(3, shp), nth(5, shp), blocks, blkidx))
        if (sel is None):
            return None
        elif ((not (dst is None)) and
            al_truthy(xa_air_opt_l_fmm_carried_p([dst], {}, blocks, blkidx, xa_air_v_op_arg1(nth(1, cargs)), xa_air_v_op_arg1(nth(2, cargs)), 64))):
            return None
        elif ((not (dst is None)) and
            al_truthy(xa_air_opt_l_fmm_mem_carried_p(blocks, blkidx, valtbl, dst, nth(1, cargs), nth(2, cargs)))):
            return None
        else:
            return [sel, shp, ci]
    else:
        return None

# Block `blk` rewritten for match `m` (xa-air-opt-l-fmm-match): the select appended as `(= (nm f64) (op p q))` and
# the `br` replaced by the arms' common terminator taking `nm` at the differing operand.
def xa_air_opt_l_fmm_rewrite(blk, m, nm):
    sel = nth(0, m)
    shp = nth(1, m)
    insts = xa_air_blk_insts(blk)
    si = xa_air_mk_inst(
        [[nm, "f64"]],
        nth(0, sel),
        [nth(1, sel), nth(2, sel)],
        None,
        xa_air_inst_src(nth(2, m)),
        None
    )
    return xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        xa_air_blk_params(blk),
        xa_air_opt_licm_vec_append(insts, 0, al_len(insts), [si], None),
        xa_air_mk_term(
            nth(0, shp),
            xa_air_opt_l_fmm_set(nth(3, shp), nth(5, shp), [sym("var"), nm]),
            nth(2, shp),
            nth(1, shp)
        ),
        xa_air_blk_attrs(blk)
    )

# First `(name . n)` with name `fmm_<n>` (n counting up) unused by the value table and the block index.
def xa_air_opt_l_fmm_fresh(n: int, valtbl, blkidx):
    nm = ("fmm_" + str(n))
    if ((not (valtbl.get(nm) is None)) or (not (blkidx.get(nm) is None))):
        return xa_air_opt_l_fmm_fresh(al_wrap((n + 1)), valtbl, blkidx)
    else:
        return cons(nm, n)

# Rewrites every fusable block from index `b` on: `(blocks-in-order . changed)`.
def xa_air_opt_l_fmm_scan(blocks, b: int, nb: int, valtbl, blkidx, n: int, acc, changed):
    if (b >= nb):
        return cons(reverse(acc), changed)
    else:
        blk = al_vec_ref(blocks, b)
        m = xa_air_opt_l_fmm_match(blk, blocks, blkidx, valtbl)
        if (m is None):
            return xa_air_opt_l_fmm_scan(blocks, al_wrap((b + 1)), nb, valtbl, blkidx, n, cons(blk, acc), changed)
        else:
            nr = xa_air_opt_l_fmm_fresh(n, valtbl, blkidx)
            return xa_air_opt_l_fmm_scan(blocks, al_wrap((b + 1)), nb, valtbl, blkidx, al_wrap((tail(nr) + 1)), cons(xa_air_opt_l_fmm_rewrite(blk, m, head(nr)), acc), True)

# Fuses every branchy f64 min/max `br` of `fn` into l.fmin / l.fmax. It runs on the cleaned CFG (after
# xa-air-opt-l-fn-core: threaded joins, no dead arm code); a rewrite only drops edges (a duplicate one, or the edges to
# two arms the block replicates), so block ids stay valid. Arms left without a predecessor are pruned, and DCE drops
# each `l.fcmp` the `br` was its only use of.
def xa_air_opt_l_fminmax_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    if (al_len(blocks) <= 1):
        return fn
    else:
        r = xa_air_opt_l_fmm_scan(blocks, 0, al_len(blocks), xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), 0, None, None)
        if (tail(r) is None):
            return fn
        else:
            return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn, xa_air_list_to_vec(head(r)), xa_air_fn_blkidx(fn))))

# Counts incoming edges into `!map` `pm` for every `blk-ref` operand in `args`, including the target each `sw-arm` wraps.
# !unique: pm: !map, -> !map
def xa_air_opt_l_dp_count_ops(args, blkidx, pm: dict[Any, Any]) -> dict[Any, Any]:
    if (not pairp(args)):
        return pm
    else:
        o = head(args)
        tag = xa_air_v_op_tag(o)
        bref = (xa_air_v_op_arg2(o) if al_eq(tag, sym("sw-arm")) else o)
        tname = (
            xa_air_v_op_arg1(bref)
            if (pairp(bref) and al_eq(xa_air_v_op_tag(bref), sym("blk-ref")))
            else None
        )
        tid = (None if (tname is None) else blkidx.get(tname))
        return xa_air_opt_l_dp_count_ops(tail(args), blkidx, (
            pm
            if (tid is None)
            else (lambda c: map_put(pm, tid, al_wrap(((0 if (c is None) else c) + 1))))(pm.get(tid))
        ))

# Scans instructions i..n-1 of a block to count abnormal edges (`h.case`/`h.catch.enter`) into `!map` `pm`.
# !unique: pm: !map, -> !map
def xa_air_opt_l_dp_count_insts(insts: list[Any], i: int, n: int, blkidx, pm: dict[Any, Any]) -> dict[Any, Any]:
    if (i >= n):
        return pm
    else:
        ins = al_vec_ref(insts, i)
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        return xa_air_opt_l_dp_count_insts(insts, al_wrap((i + 1)), n, blkidx, (
            xa_air_opt_l_dp_count_ops(xa_air_inst_args(ins), blkidx, pm)
            if ((al_len(op) > 1) and
                al_num_eq(al_at(op, 0), 104) and
                (al_equal(op, "h.case") or al_equal(op, "h.catch.enter")))
            else pm
        ))

# Terminator-only incoming edge counter when caller already knows no handler/`h.case` inst targets exist.
# !unique: pm: !map, -> !map
def xa_air_opt_l_dp_pred_counts_noh(blocks: list[Any], b: int, nb: int, blkidx, pm: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return pm
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        pm1: dict[Any, Any] = (map_put(pm, 0, 2) if al_num_eq(b, 0) else pm)  # !unique
        return xa_air_opt_l_dp_pred_counts_noh(blocks, al_wrap((b + 1)), nb, blkidx, (pm1 if (tm is None) else xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm1)))

# Counts all incoming CFG edges for blocks b..nb-1 into `!map` `pm`; entry (0) and handler blocks are pinned to >= 2.
# !unique: pm: !map, -> !map
def xa_air_opt_l_dp_pred_counts(blocks: list[Any], b: int, nb: int, blkidx, pm: dict[Any, Any]) -> dict[Any, Any]:
    if (b >= nb):
        return pm
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        pm1: dict[Any, Any] = xa_air_opt_l_dp_count_insts(insts, 0, al_len(insts), blkidx, (
            map_put(pm, b, 2)
            if (al_num_eq(b, 0) or al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler")))
            else pm
        ))  # !unique
        return xa_air_opt_l_dp_pred_counts(blocks, al_wrap((b + 1)), nb, blkidx, (pm1 if (tm is None) else xa_air_opt_l_dp_count_ops(xa_air_term_args(tm), blkidx, pm1)))

# True when SSA var `vx` is defined strictly after `vy` in RPO/instruction order (so `vy` dominates `vx`).
def xa_air_opt_l_dp_after_p(vx, vy, valtbl, rpo_pos):
    ex = xa_air_v_val_entry(vx, valtbl)
    ey = xa_air_v_val_entry(vy, valtbl)
    if ((ex is None) or (ey is None)):
        return None
    else:
        rx = xa_air_opt_rn_get(rpo_pos, nth(3, ex))
        ry = xa_air_opt_rn_get(rpo_pos, nth(3, ey))
        return (
            al_bool((not (rx is None))) and
            (
                al_bool((not (ry is None))) and
                (al_bool((rx > ry)) or (al_bool(al_num_eq(rx, ry)) and al_bool((nth(4, ex) > nth(4, ey)))))
            )
        )

# True when SSA var `v` has plain `i64` type and no special refinement facts.
def xa_air_opt_l_dp_plain_i64_p(v, valtbl):
    e = xa_air_v_val_entry(v, valtbl)
    return (
        (al_bool((nth(2, e) is None)) if al_truthy(xa_air_v_type_is_p(nth(1, e), "i64")) else None)
        if (not (e is None))
        else None
    )

# Chooses `(from-var . rep-opnd)` for an `a == b` branch predicate on plain `i64` operands, else nil.
def xa_air_opt_l_dp_eq_pair(a, b, valtbl, rpo_pos):
    ta = xa_air_v_op_tag(a)
    tb = xa_air_v_op_tag(b)
    if (al_eq(ta, sym("var")) and
        al_eq(tb, sym("imm-i")) and
        al_truthy((
            lambda k:
                ((xa_air_l_fixnum_fits(k) if (not f64p(k)) else None) if numberp(k) else None)
        )(xa_air_v_op_arg1(b))) and
        al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(a), valtbl))):
        return cons(xa_air_v_op_arg1(a), b)
    elif (al_eq(tb, sym("var")) and
        al_eq(ta, sym("imm-i")) and
        al_truthy((
            lambda k:
                ((xa_air_l_fixnum_fits(k) if (not f64p(k)) else None) if numberp(k) else None)
        )(xa_air_v_op_arg1(a))) and
        al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(b), valtbl))):
        return cons(xa_air_v_op_arg1(b), a)
    elif (al_eq(ta, sym("var")) and
        al_eq(tb, sym("var")) and
        al_truthy((
            lambda va, vb:
                (
                    (
                        xa_air_opt_l_dp_plain_i64_p(vb, valtbl)
                        if al_truthy(xa_air_opt_l_dp_plain_i64_p(va, valtbl))
                        else None
                    )
                    if (not al_equal(va, vb))
                    else None
                )
        )(xa_air_v_op_arg1(a), xa_air_v_op_arg1(b)))):
        va = xa_air_v_op_arg1(a)
        vb = xa_air_v_op_arg1(b)
        if al_truthy(xa_air_opt_l_dp_after_p(va, vb, valtbl, rpo_pos)):
            return cons(va, b)
        elif al_truthy(xa_air_opt_l_dp_after_p(vb, va, valtbl, rpo_pos)):
            return cons(vb, a)
        else:
            return None
    else:
        return None

# True when instruction `(op attrs)` is an AIR-L/SIMD non-call op that cannot trigger GC (plain ALU, load, store, etc.).
def xa_air_opt_l_dp_noncall_nogc_p(op, attrs):
    return (
        True
        if al_equal(op, "h.refine")
        else (
            (
                (
                    (
                        (
                            lambda info:
                                (
                                    al_bool((not (info is None))) and
                                    (
                                        al_equal(nth(0, info), "l") and
                                        (
                                            al_bool(al_num_eq((nth(4, info) & 156), 0)) and
                                            (
                                                al_bool(al_num_eq((nth(5, info) & 193), 0)) and
                                                (
                                                    al_bool((not al_equal(op, "l.gc.check"))) and
                                                    (al_bool((not al_equal(op, "l.store.wb"))) and al_bool((not al_equal(op, "l.sys"))))
                                                )
                                            )
                                        )
                                    )
                                )
                        )(xa_air_op_info(op))
                        if al_num_eq(al_at(op, 1), 46)
                        else None
                    )
                    if (al_num_eq(al_at(op, 0), 108) or al_num_eq(al_at(op, 0), 118))
                    else None
                )
                if (al_len(op) >= 3)
                else None
            )
            if (not al_truthy(xa_air_opt_gvn_special_attrs_p(attrs)))
            else None
        )
    )

# True when `call.rt` has explicit `("nogc" t)`, zero GC/alloc/io effects, and no safepoint attribute.
def xa_air_opt_l_dp_nogc_call_p(op, attrs):
    return (
        (
            (
                (
                    al_bool(al_num_eq((tail(xa_air_v_attr_eff_mask(attrs, 0, None)) & 28), 0)) and
                    al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "safepoint"))))
                )
                if al_truthy((
                    lambda ng:
                        (al_bool((not (ng is None))) and al_bool((not (tail(ng) is None))))
                )(xa_air_v_get_attr(attrs, "nogc")))
                else None
            )
            if pairp(attrs)
            else None
        )
        if al_equal(op, "call.rt")
        else None
    )

# Key for pure `l.ptr.add` (base var + offset var/imm) or nil.
def xa_air_opt_l_dp_ptr_key(args):
    if (not (pairp(args) and pairp(tail(args)))):
        return None
    else:
        a = head(args)
        b = nth(1, args)
        if (not al_eq(xa_air_v_op_tag(a), sym("var"))):
            return None
        else:
            bn = xa_air_v_op_arg1(a)
            tb = xa_air_v_op_tag(b)
            if al_eq(tb, sym("var")):
                return ("v" + str(al_len(bn)) + ":" + bn + xa_air_v_op_arg1(b))
            elif al_eq(tb, sym("imm-i")):
                return ("i" + str(xa_air_v_op_arg1(b)) + ":" + bn)
            else:
                return None

# Key for pure `l.add` of an `i64` var and a small integer immediate, else nil.
def xa_air_opt_l_dp_add_key(args):
    if (not (pairp(args) and pairp(tail(args)))):
        return None
    else:
        a = head(args)
        b = nth(1, args)
        if (al_eq(xa_air_v_op_tag(a), sym("var")) and
            al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(b)) and
            (not f64p(xa_air_v_op_arg1(b)))):
            return (str(xa_air_v_op_arg1(b)) + ":" + xa_air_v_op_arg1(a))
        elif (al_eq(xa_air_v_op_tag(b), sym("var")) and
            al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(a)) and
            (not f64p(xa_air_v_op_arg1(a)))):
            return (str(xa_air_v_op_arg1(a)) + ":" + xa_air_v_op_arg1(b))
        else:
            return None

# Applies both global CSE substitutions (`gsubst`) and local path-conditioned substitutions (`lsubst`) to `ins`.
def xa_air_opt_l_dp_subst_inst(ins, gsubst, lsubst):
    i1 = (ins if al_num_eq(al_len(gsubst), 0) else xa_air_opt_subst_inst(ins, gsubst))
    if al_num_eq(al_len(lsubst), 0):
        return i1
    else:
        return xa_air_opt_subst_inst(i1, lsubst)

# Applies both `gsubst` and `lsubst` to terminator `term`.
def xa_air_opt_l_dp_subst_term(term, gsubst, lsubst):
    t1 = (term if al_num_eq(al_len(gsubst), 0) else xa_air_opt_subst_term(term, gsubst))
    if al_num_eq(al_len(lsubst), 0):
        return t1
    else:
        return xa_air_opt_subst_term(t1, lsubst)

# Records `ubnd` and `add1-of-zext32` metadata for a kept `l.add` instruction on `i64`.
def xa_air_opt_l_dp_add_meta(d0, args, ubnd, zext32, add1):
    a = head(args)
    b = nth(1, args)
    av = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
    bv = (xa_air_v_op_arg1(b) if al_eq(xa_air_v_op_tag(b), sym("var")) else None)
    ai = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("imm-i")) else None)
    bi = (xa_air_v_op_arg1(b) if al_eq(xa_air_v_op_tag(b), sym("imm-i")) else None)
    base_v = (av if ((not (av is None)) and numberp(bi) and (not f64p(bi))) else (bv if ((not (bv is None)) and numberp(ai) and (not f64p(ai))) else None))
    c_imm = (bi if ((not (av is None)) and numberp(bi) and (not f64p(bi))) else (ai if ((not (bv is None)) and numberp(ai) and (not f64p(ai))) else None))
    ub0 = (None if (base_v is None) else ubnd.get(base_v))
    ubnd1 = (
        map_put(ubnd, d0, (ub0 + c_imm))
        if ((not (ub0 is None)) and (c_imm >= 0) and ((ub0 + c_imm) <= 4294967295))
        else ubnd
    )
    add1_1 = (
        map_put(add1, d0, base_v)
        if ((not (base_v is None)) and al_num_eq(c_imm, 1) and (base_v in zext32))
        else add1
    )
    return cons(ubnd1, add1_1)

# True when `(op args)` produces a value proven in `[0, 4294967295]` (u32-bounded).
def xa_air_opt_l_dp_u32_op_p(op, args, valtbl):
    return al_or(
        (
            (
                (
                    (
                        lambda sty:
                            (al_equal(sty, "i32") or (al_equal(sty, "i16") or (al_equal(sty, "i8") or al_equal(sty, "b1"))))
                    )(str(xa_air_v_op_type(nth(1, args), valtbl)))
                    if pairp(tail(args))
                    else None
                )
                if pairp(args)
                else None
            )
            if al_equal(op, "l.zext")
            else None
        ),
        lambda: (
            (
                (
                    (
                        lambda b:
                            (
                                al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
                                (
                                    numberp(xa_air_v_op_arg1(b)) and
                                    (
                                        al_bool((not f64p(xa_air_v_op_arg1(b)))) and
                                        (al_bool((xa_air_v_op_arg1(b) >= 0)) and al_bool((xa_air_v_op_arg1(b) <= 4294967295)))
                                    )
                                )
                            )
                    )(nth(1, args))
                    if pairp(tail(args))
                    else None
                )
                if pairp(args)
                else None
            )
            if al_equal(op, "l.and")
            else None
        )
    )

# Empty 8-slot dom-prop state `#(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`.
# local
def xa_air_opt_l_dp_empty_st():
    return [{}, {}, {}, {}, {}, {}, {}, {}]

# True when no instruction in `insts[i..n)` can trigger GC or a safepoint (allows preserving `ptr-m` across `idom`).
# local
def xa_air_opt_l_dp_blk_nogc_p(insts: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        attrs = xa_air_inst_attrs(ins)
        if (al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, attrs)) or
            al_truthy(xa_air_opt_l_dp_nogc_call_p(op, attrs))):
            return xa_air_opt_l_dp_blk_nogc_p(insts, al_wrap((i + 1)), n)
        else:
            return None

# True when every block in `blocks[b..nb)` is completely GC-free (no safepoints, allocs, or GC calls).
# local
def xa_air_opt_l_dp_fn_nogc_p(blocks: list[Any], b: int, nb: int):
    if (b >= nb):
        return True
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        if al_truthy(xa_air_opt_l_dp_blk_nogc_p(insts, 0, al_len(insts))):
            return xa_air_opt_l_dp_fn_nogc_p(blocks, al_wrap((b + 1)), nb)
        else:
            return None

# Strips mutable CSE maps from `st`; keeps pure `ptr-m`/`add-m` across `idom`/loops in GC-free `no-tc` functions
# and preserves immutable `s104:`/`ref:`/`vl:` facts across all dominator merges.
# local
def xa_air_opt_l_dp_pure_st(st, nogc_notc_p):
    pm = al_at(st, 4)
    am = al_at(st, 5)
    pm1 = (pm if al_truthy(nogc_notc_p) else (pm if al_num_eq(al_len(pm), 0) else xa_air_opt_dp_keep_ptr_inv2(pm)))
    am1 = (am if al_truthy(nogc_notc_p) else (am if al_num_eq(al_len(am), 0) else xa_air_opt_dp_keep_vl(am)))
    return [al_at(st, 0), al_at(st, 1), al_at(st, 2), al_at(st, 3), pm1, am1, al_at(st, 6), al_at(st, 7)]

# True when `opnd` is an `i64` SSA variable or signed 64-bit integer immediate.
def xa_air_opt_l_dp_i64_op_p(opnd, valtbl):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        return xa_air_opt_kb_word_p(xa_air_v_op_arg1(opnd))
    elif al_eq(tg, sym("var")):
        return xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(opnd), valtbl), "i64")
    else:
        return None

# Signed interval `(lo . hi)` (nil = unbounded) for an `i64` operand under `srng`, else nil.
def xa_air_opt_l_dp_op_srng(opnd, srng):
    tg = xa_air_v_op_tag(opnd)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(opnd)
        if al_truthy(xa_air_opt_kb_word_p(k)):
            return cons(k, k)
        else:
            return None
    elif al_eq(tg, sym("var")):
        return srng.get(xa_air_v_op_arg1(opnd))
    else:
        return None

# Intersects `[nlo, nhi]` into `srng[vn]` (ignoring contradictory intervals where `lo > hi` and skipping no-op puts).
def xa_air_opt_l_dp_srng_tighten(srng, vn, nlo, nhi):
    if ((nlo is None) and (nhi is None)):
        return srng
    else:
        old = srng.get(vn)
        olo = (None if (old is None) else head(old))
        ohi = (None if (old is None) else tail(old))
        lo = (nlo if (olo is None) else (olo if (nlo is None) else (nlo if (nlo > olo) else olo)))
        hi = (nhi if (ohi is None) else (ohi if (nhi is None) else (nhi if (nhi < ohi) else ohi)))
        if ((not (lo is None)) and (not (hi is None)) and (lo > hi)):
            return srng
        elif ((not (old is None)) and al_equal(lo, olo) and al_equal(hi, ohi)):
            return srng
        else:
            return map_put(srng, vn, cons(lo, hi))

# Wrapping-safe signed interval shift by constant `delta` (`var + delta` on 64-bit signed i64).
# Pre-checks operand bounds before adding so intermediate sums never exceed signed 64-bit range.
# local
def xa_air_opt_l_dp_srng_shift(old, delta):
    if ((old is None) or (not al_truthy(xa_air_opt_kb_word_p(delta)))):
        return None
    else:
        olo = head(old)
        ohi = tail(old)
        if (((not (olo is None)) and (not al_truthy(xa_air_opt_kb_word_p(olo)))) or
            ((not (ohi is None)) and (not al_truthy(xa_air_opt_kb_word_p(ohi)))) or
            ((not (olo is None)) and (not (ohi is None)) and (olo > ohi))):
            return None
        elif al_num_eq(delta, 0):
            return old
        elif (delta < 0):
            if ((not (olo is None)) and (olo >= (-9223372036854775808 - delta))):
                lo = (olo + delta)
                hi = ((9223372036854775807 + delta) if (ohi is None) else (ohi + delta))
                if (lo <= hi):
                    return cons(lo, hi)
                else:
                    return None
            else:
                return None
        else:
            if ((not (ohi is None)) and (ohi <= (9223372036854775807 - delta))):
                lo = ((-9223372036854775808 + delta) if (olo is None) else (olo + delta))
                hi = (ohi + delta)
                if (lo <= hi):
                    return cons(lo, hi)
                else:
                    return None
            else:
                return None

# Updates `srng` for one `i64`-producing instruction (`l.add`/`l.sub`/`l.and`/`l.zext`/`l.shl`/`l.shr`/`l.ctz`/`l.clz`/`l.popcnt`).
def xa_air_opt_l_dp_srng_inst(d0, op, args, valtbl, srng):
    c2 = (
        al_at(op, 2)
        if ((al_len(op) >= 5) and al_num_eq(al_at(op, 0), 108) and al_num_eq(al_at(op, 1), 46))
        else 0
    )
    if (not (al_num_eq(c2, 97) or
        al_num_eq(c2, 115) or
        al_num_eq(c2, 122) or
        al_num_eq(c2, 99) or
        al_num_eq(c2, 112) or
        al_num_eq(c2, 110) or
        al_num_eq(c2, 118))):
        return srng
    elif al_equal(op, "l.val.bits"):
        if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
            vn = xa_air_v_op_arg1(head(args))
            fs = xa_air_v_val_facts(vn, valtbl)
            rg = (xa_air_opt_kb_param_rng(fs) if al_truthy(xa_air_v_has_fact_p(fs, "fix")) else None)
            if ((not (rg is None)) and
                ((head(rg) * 8) >= -9223372036854775808) and
                ((tail(rg) * 8) <= 9223372036854775807)):
                return map_put(srng, d0, cons((head(rg) * 8), (tail(rg) * 8)))
            else:
                return srng
        else:
            return srng
    elif (al_equal(op, "l.ctz") or al_equal(op, "l.clz") or al_equal(op, "l.popcnt")):
        return map_put(srng, d0, cons(0, 64))
    elif (al_equal(op, "l.neg") and pairp(args)):
        old = xa_air_opt_l_dp_op_srng(head(args), srng)
        if ((not (old is None)) and
            (not (head(old) is None)) and
            (not (tail(old) is None)) and
            (head(old) > -9223372036854775808)):
            return map_put(srng, d0, cons((0 - tail(old)), (0 - head(old))))
        else:
            return srng
    elif (not (pairp(args) and pairp(tail(args)))):
        return srng
    elif (al_equal(op, "l.add") or al_equal(op, "l.sub")):
        a = head(args)
        b = nth(1, args)
        sub_p = al_equal(op, "l.sub")
        ta = xa_air_v_op_tag(a)
        tb = xa_air_v_op_tag(b)
        if (al_eq(ta, sym("imm-i")) and
            al_eq(tb, sym("imm-i")) and
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a))) and
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b)))):
            v = xa_air_opt_kb_wrap(
                (
                    (xa_air_v_op_arg1(a) - xa_air_v_op_arg1(b))
                    if al_truthy(sub_p)
                    else (xa_air_v_op_arg1(a) + xa_air_v_op_arg1(b))
                )
            )
            return map_put(srng, d0, cons(v, v))
        elif (al_eq(ta, sym("var")) and
            al_eq(tb, sym("imm-i")) and
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b)))):
            k = xa_air_v_op_arg1(b)
            r = (
                None
                if (al_truthy(sub_p) and al_num_eq(k, -9223372036854775808))
                else xa_air_opt_l_dp_srng_shift(srng.get(xa_air_v_op_arg1(a)), ((0 - k) if al_truthy(sub_p) else k))
            )
            if (r is None):
                return srng
            else:
                return map_put(srng, d0, r)
        elif ((not al_truthy(sub_p)) and
            al_eq(tb, sym("var")) and
            al_eq(ta, sym("imm-i")) and
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a)))):
            r = xa_air_opt_l_dp_srng_shift(srng.get(xa_air_v_op_arg1(b)), xa_air_v_op_arg1(a))
            if (r is None):
                return srng
            else:
                return map_put(srng, d0, r)
        elif (al_eq(ta, sym("var")) and al_eq(tb, sym("var"))):
            r = xa_air_opt_l_dp_srng_binop(sub_p, srng.get(xa_air_v_op_arg1(a)), srng.get(xa_air_v_op_arg1(b)))
            if (r is None):
                return srng
            else:
                return map_put(srng, d0, r)
        else:
            return srng
    elif al_equal(op, "l.and"):
        a = head(args)
        b = nth(1, args)
        k = (xa_air_v_op_arg1(b) if (al_eq(xa_air_v_op_tag(b), sym("imm-i")) and
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(b))) and
            (xa_air_v_op_arg1(b) >= 0)) else (xa_air_v_op_arg1(a) if (al_eq(xa_air_v_op_tag(a), sym("imm-i")) and
            al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a))) and
            (xa_air_v_op_arg1(a) >= 0)) else None))
        if (k is None):
            return srng
        else:
            return map_put(srng, d0, cons(0, k))
    elif al_equal(op, "l.zext"):
        w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, args), valtbl))
        if (w > 0):
            return map_put(srng, d0, cons(0, (xa_air_opt_kb_pow2(w) - 1)))
        else:
            return srng
    elif al_equal(op, "l.sext"):
        w = xa_air_opt_kb_width(xa_air_v_op_type(nth(1, args), valtbl))
        if (w > 0):
            h = xa_air_opt_kb_pow2(al_wrap((w - 1)))
            return map_put(srng, d0, cons((0 - h), (h - 1)))
        else:
            return srng
    elif (al_equal(op, "l.shl") and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args))))):
        k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(nth(1, args)))
        old = srng.get(xa_air_v_op_arg1(head(args)))
        if ((not (old is None)) and (not (head(old) is None)) and (not (tail(old) is None)) and (k <= 62)):
            p2 = xa_air_opt_kb_pow2(k)
            lo = (head(old) * p2)
            hi = (tail(old) * p2)
            if ((lo >= -9223372036854775808) and (hi <= 9223372036854775807)):
                return map_put(srng, d0, cons(lo, hi))
            else:
                return srng
        else:
            return srng
    elif (al_equal(op, "l.sar") and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args))))):
        k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(nth(1, args)))
        old = xa_air_opt_l_dp_op_srng(head(args), srng)
        lo0 = (head(old) if ((not (old is None)) and (not (head(old) is None))) else -9223372036854775808)
        hi0 = (tail(old) if ((not (old is None)) and (not (tail(old) is None))) else 9223372036854775807)
        return map_put(srng, d0, cons(xa_air_dp_sar_exact(lo0, k), xa_air_dp_sar_exact(hi0, k)))
    elif (al_equal(op, "l.shr") and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args))))):
        k = xa_air_opt_kb_shcount(xa_air_v_op_arg1(nth(1, args)))
        if (k >= 1):
            old = xa_air_opt_l_dp_op_srng(head(args), srng)
            nn = (
                al_bool((not (old is None))) and
                (al_bool((not (head(old) is None))) and al_bool((head(old) >= 0)))
            )
            nlo = (xa_air_opt_kb_shr(head(old), k) if al_truthy(nn) else 0)
            nhi = (
                xa_air_opt_kb_shr(tail(old), k)
                if (al_truthy(nn) and (not (tail(old) is None)))
                else (xa_air_opt_kb_pow2(al_wrap((64 - k))) - 1)
            )
            return map_put(srng, d0, cons(nlo, nhi))
        else:
            return srng
    else:
        return srng

# Evaluates an `i64` comparison `op` on intervals `ra`/`rb`; returns `'true`, `'false`, or nil.
def xa_air_opt_l_dp_eval_srng_cmp(op, a, b, srng):
    ra = xa_air_opt_l_dp_op_srng(a, srng)
    rb = xa_air_opt_l_dp_op_srng(b, srng)
    if ((ra is None) and (rb is None)):
        return None
    else:
        alo = (None if (ra is None) else head(ra))
        ahi = (None if (ra is None) else tail(ra))
        blo = (None if (rb is None) else head(rb))
        bhi = (None if (rb is None) else tail(rb))
        nn = (
            al_bool((not (alo is None))) and
            (al_bool((alo >= 0)) and (al_bool((not (blo is None))) and al_bool((blo >= 0))))
        )
        sop = ("l.lt" if (al_truthy(nn) and al_equal(op, "l.ult")) else ("l.le" if (al_truthy(nn) and al_equal(op, "l.ule")) else ("l.gt" if (al_truthy(nn) and al_equal(op, "l.ugt")) else ("l.ge" if (al_truthy(nn) and al_equal(op, "l.uge")) else op))))
        if al_equal(sop, "l.lt"):
            if ((not (ahi is None)) and (not (blo is None)) and (ahi < blo)):
                return sym("true")
            elif ((not (alo is None)) and (not (bhi is None)) and (alo >= bhi)):
                return sym("false")
            else:
                return None
        elif al_equal(sop, "l.le"):
            if ((not (ahi is None)) and (not (blo is None)) and (ahi <= blo)):
                return sym("true")
            elif ((not (alo is None)) and (not (bhi is None)) and (alo > bhi)):
                return sym("false")
            else:
                return None
        elif al_equal(sop, "l.gt"):
            if ((not (alo is None)) and (not (bhi is None)) and (alo > bhi)):
                return sym("true")
            elif ((not (ahi is None)) and (not (blo is None)) and (ahi <= blo)):
                return sym("false")
            else:
                return None
        elif al_equal(sop, "l.ge"):
            if ((not (alo is None)) and (not (bhi is None)) and (alo >= bhi)):
                return sym("true")
            elif ((not (ahi is None)) and (not (blo is None)) and (ahi < blo)):
                return sym("false")
            else:
                return None
        elif (al_equal(sop, "l.eq") or al_equal(sop, "l.ne")):
            eqp = al_equal(sop, "l.eq")
            if ((not (alo is None)) and
                (not (ahi is None)) and
                (not (blo is None)) and
                (not (bhi is None)) and
                al_num_eq(alo, ahi) and
                al_num_eq(blo, bhi) and
                al_num_eq(alo, blo)):
                if al_truthy(eqp):
                    return sym("true")
                else:
                    return sym("false")
            elif (((not (ahi is None)) and (not (blo is None)) and (ahi < blo)) or
                ((not (bhi is None)) and (not (alo is None)) and (bhi < alo))):
                if al_truthy(eqp):
                    return sym("false")
                else:
                    return sym("true")
            else:
                return None
        else:
            return None

# Logical negation of a comparison opcode string for false-edge refinement.
def xa_air_opt_l_dp_neg_cmp(op):
    if al_equal(op, "l.lt"):
        return "l.ge"
    elif al_equal(op, "l.ge"):
        return "l.lt"
    elif al_equal(op, "l.le"):
        return "l.gt"
    elif al_equal(op, "l.gt"):
        return "l.le"
    elif al_equal(op, "l.ult"):
        return "l.uge"
    elif al_equal(op, "l.uge"):
        return "l.ult"
    elif al_equal(op, "l.ule"):
        return "l.ugt"
    elif al_equal(op, "l.ugt"):
        return "l.ule"
    elif al_equal(op, "l.eq"):
        return "l.ne"
    elif al_equal(op, "l.ne"):
        return "l.eq"
    else:
        return ""

# Refines `srng` from an `i64` comparison `(op a b)` holding with polarity `pol`.
def xa_air_opt_l_dp_srng_edge(cinfo, pol, valtbl, srng):
    a = nth(1, cinfo)
    b = nth(2, cinfo)
    ra = xa_air_opt_l_dp_op_srng(a, srng)
    rb = xa_air_opt_l_dp_op_srng(b, srng)
    if (((ra is None) and (rb is None)) or
        (not (al_truthy(xa_air_opt_l_dp_i64_op_p(a, valtbl)) and
            al_truthy(xa_air_opt_l_dp_i64_op_p(b, valtbl))))):
        return srng
    else:
        op0 = head(cinfo)
        op = (op0 if al_truthy(pol) else xa_air_opt_l_dp_neg_cmp(op0))
        av = (
            xa_air_v_op_arg1(a)
            if (al_eq(xa_air_v_op_tag(a), sym("var")) and
                al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(a), valtbl)))
            else None
        )
        bv = (
            xa_air_v_op_arg1(b)
            if (al_eq(xa_air_v_op_tag(b), sym("var")) and
                al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(b), valtbl)))
            else None
        )
        alo = (None if (ra is None) else head(ra))
        ahi = (None if (ra is None) else tail(ra))
        blo = (None if (rb is None) else head(rb))
        bhi = (None if (rb is None) else tail(rb))
        if al_equal(op, "l.lt"):
            s1 = (
                xa_air_opt_l_dp_srng_tighten(srng, av, None, (bhi - 1))
                if (al_truthy(av) and (not (bhi is None)) and (bhi > -9223372036854775808))
                else srng
            )
            if (al_truthy(bv) and (not (alo is None)) and (alo < 9223372036854775807)):
                return xa_air_opt_l_dp_srng_tighten(s1, bv, (alo + 1), None)
            else:
                return s1
        elif al_equal(op, "l.le"):
            s1 = (
                xa_air_opt_l_dp_srng_tighten(srng, av, None, bhi)
                if (al_truthy(av) and (not (bhi is None)))
                else srng
            )
            if (al_truthy(bv) and (not (alo is None))):
                return xa_air_opt_l_dp_srng_tighten(s1, bv, alo, None)
            else:
                return s1
        elif al_equal(op, "l.gt"):
            return xa_air_opt_l_dp_srng_edge(["l.lt", b, a], True, valtbl, srng)
        elif al_equal(op, "l.ge"):
            return xa_air_opt_l_dp_srng_edge(["l.le", b, a], True, valtbl, srng)
        elif al_equal(op, "l.ult"):
            s1 = (
                xa_air_opt_l_dp_srng_tighten(srng, av, 0, (bhi - 1))
                if (al_truthy(av) and
                    (not (blo is None)) and
                    (blo >= 0) and
                    (not (bhi is None)) and
                    (bhi >= 1) and
                    (bhi <= 9223372036854775807))
                else srng
            )
            if (al_truthy(bv) and
                (not (alo is None)) and
                (alo >= 0) and
                (not (blo is None)) and
                (blo >= 0) and
                (alo < 9223372036854775807)):
                return xa_air_opt_l_dp_srng_tighten(s1, bv, (alo + 1), None)
            else:
                return s1
        elif al_equal(op, "l.ule"):
            s1 = (
                xa_air_opt_l_dp_srng_tighten(srng, av, 0, bhi)
                if (al_truthy(av) and
                    (not (blo is None)) and
                    (blo >= 0) and
                    (not (bhi is None)) and
                    (bhi >= 0) and
                    (bhi <= 9223372036854775807))
                else srng
            )
            if (al_truthy(bv) and (not (alo is None)) and (alo >= 0) and (not (blo is None)) and (blo >= 0)):
                return xa_air_opt_l_dp_srng_tighten(s1, bv, alo, None)
            else:
                return s1
        elif al_equal(op, "l.ugt"):
            s1 = (
                xa_air_opt_l_dp_srng_tighten(srng, bv, 0, (ahi - 1))
                if (al_truthy(bv) and
                    (not (alo is None)) and
                    (alo >= 0) and
                    (not (ahi is None)) and
                    (ahi >= 1) and
                    (ahi <= 9223372036854775807))
                else srng
            )
            if (al_truthy(av) and
                (not (alo is None)) and
                (alo >= 0) and
                (not (blo is None)) and
                (blo >= 0) and
                (blo < 9223372036854775807)):
                return xa_air_opt_l_dp_srng_tighten(s1, av, (blo + 1), None)
            else:
                return s1
        elif al_equal(op, "l.uge"):
            s1 = (
                xa_air_opt_l_dp_srng_tighten(srng, bv, 0, ahi)
                if (al_truthy(bv) and
                    (not (alo is None)) and
                    (alo >= 0) and
                    (not (ahi is None)) and
                    (ahi >= 0) and
                    (ahi <= 9223372036854775807))
                else srng
            )
            if (al_truthy(av) and (not (alo is None)) and (alo >= 0) and (not (blo is None)) and (blo >= 0)):
                return xa_air_opt_l_dp_srng_tighten(s1, av, blo, None)
            else:
                return s1
        elif al_equal(op, "l.eq"):
            s1 = (
                xa_air_opt_l_dp_srng_tighten(srng, av, blo, bhi)
                if (al_truthy(av) and (not (rb is None)))
                else srng
            )
            if (al_truthy(bv) and (not (ra is None))):
                return xa_air_opt_l_dp_srng_tighten(s1, bv, alo, ahi)
            else:
                return s1
        else:
            return srng

# Key for pure `l.add`/`l.sub` of an `i64` var and an integer immediate, normalized to `delta:var`.
# local
def xa_air_opt_l_dp_sub_key(args):
    if (pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i"))):
        k = xa_air_v_op_arg1(nth(1, args))
        if (al_truthy(xa_air_opt_kb_word_p(k)) and (k > -9223372036854775808)):
            return (str((0 - k)) + ":" + xa_air_v_op_arg1(head(args)))
        else:
            return None
    else:
        return None

# True when every predecessor of `tid` in `ps` is either `from-b` or dominated by `tid` (backedge).
# local
def xa_air_opt_l_dp_all_entry_or_be_p(ps, from_b, tid, idom):
    if (ps is None):
        return True
    elif (al_num_eq(head(ps), from_b) or al_truthy(xa_air_v_dom_p(tid, head(ps), idom))):
        return xa_air_opt_l_dp_all_entry_or_be_p(tail(ps), from_b, tid, idom)
    else:
        return None

# True when `from-b -> tid` is the unique non-backedge entry into natural loop header `tid`.
def xa_air_opt_l_dp_loop_entry_p(from_b, tid, preds_m, idom):
    return (
        (
            lambda ps:
                (
                    (
                        xa_air_opt_l_dp_all_entry_or_be_p(ps, from_b, tid, idom)
                        if (not al_truthy(xa_air_v_dom_p(tid, from_b, idom)))
                        else None
                    )
                    if pairp(ps)
                    else None
                )
        )(preds_m.get(tid))
        if al_equal(idom.get(tid), from_b)
        else None
    )

# Walks instructions i..n-1 of one block updating local state `st = #(lsubst ubnd zext32 add1 ptr-m add-m cmp-m srng)`
# and global CSE map `gsubst`. Returns `(new-insts st1 gsubst1 chg)`.
def xa_air_opt_l_dp_insts(insts: list[Any], i: int, n: int, st, gsubst, valtbl, no_tc_p, blocks, shl3_bad, acc, chg):
    if (i >= n):
        return [(xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts), st, gsubst, chg, shl3_bad]
    else:
        lsubst = al_at(st, 0)
        ubnd = al_at(st, 1)
        zext32 = al_at(st, 2)
        add1 = al_at(st, 3)
        ptr_m = al_at(st, 4)
        add_m = al_at(st, 5)
        cmp_m = al_at(st, 6)
        srng = al_at(st, 7)
        orig = al_vec_ref(insts, i)
        ins = xa_air_opt_l_dp_subst_inst(orig, gsubst, lsubst)
        sub_chg = (chg if al_truthy(chg) else al_bool((not al_eq(orig, ins))))
        dsts = xa_air_inst_dsts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        dty0 = (xa_air_v_param_type(head(dsts)) if al_truthy(one) else "")
        dty = (dty0 if stringp(dty0) else str(dty0))
        op0 = xa_air_inst_op(ins)
        op = (op0 if stringp(op0) else str(op0))
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        facts = xa_air_inst_facts(ins)
        has_ptr = al_bool((al_len(ptr_m) > 0))
        has_add = al_bool((al_len(add_m) > 0))
        keep_ptr = (
            xa_air_opt_l_dp_noncall_nogc_p(op, attrs)
            if (al_truthy(has_ptr) or al_truthy(has_add))
            else True
        )
        keep_add = (
            keep_ptr
            if al_truthy(keep_ptr)
            else (xa_air_opt_l_dp_nogc_call_p(op, attrs) if al_truthy(no_tc_p) else None)
        )
        ptr_m0a = (
            ptr_m
            if ((not al_truthy(has_ptr)) or al_truthy(keep_ptr))
            else xa_air_opt_dp_keep_ptr_inv2(ptr_m)
        )
        ref_src = (xa_air_v_op_arg1(head(args)) if (al_truthy(one) and
            al_equal(op, "h.refine") and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))) else (xa_air_v_op_arg1(nth(1, args)) if (al_truthy(one) and
            al_equal(dty, "val") and
            al_equal(op, "call.rt") and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
            al_truthy((
                lambda rtn:
                    al_or(
                        xa_air_opt_dp_len_pres_rt_p(rtn),
                        lambda: (
                            (al_equal(rtn, "rt_fbip_vec_set") or al_equal(rtn, "rt_b_vec_set")) and
                            al_bool((("s104:" + xa_air_opt_dp_ref_get(xa_air_v_op_arg1(nth(1, args)), ptr_m0a)) in ptr_m0a))
                        )
                    )
            )(xa_air_v_callee_name(args)))) else None))
        ptr_m0 = (
            ptr_m0a
            if (ref_src is None)
            else (
                lambda p0:
                    (
                        lambda lb:
                            (p0 if (lb is None) else map_put(p0, ("lbv:" + d0), lb))
                    )((ptr_m0a.get(("lbv:" + ref_src)) if al_equal(op, "h.refine") else None))
            )(map_put(ptr_m0a, ("ref:" + d0), xa_air_opt_dp_ref_get(ref_src, ptr_m0a)))
        )
        add_m0 = (add_m if ((not al_truthy(has_add)) or al_truthy(keep_add)) else xa_air_opt_dp_keep_vl(add_m))
        srng1 = (
            xa_air_opt_l_dp_srng_inst(d0, op, args, valtbl, srng)
            if (al_truthy(one) and al_equal(dty, "i64"))
            else srng
        )
        dp_ex = (
            xa_air_opt_dp_track_i64(d0, op, args, valtbl, ptr_m0, srng1)
            if (al_truthy(one) and al_equal(dty, "i64"))
            else None
        )
        ptr_m1a = (ptr_m0 if (dp_ex is None) else head(dp_ex))
        ptr_m1 = (xa_air_opt_dp_track_rel(d0, dty, op, args, valtbl, ptr_m1a) if al_truthy(one) else ptr_m1a)
        srng2 = (srng1 if (dp_ex is None) else tail(dp_ex))
        fsub = xa_air_opt_dp_fast_sub(one, op, dty, args, facts, attrs, valtbl, ptr_m1, add_m0)
        keep_acc = (cons(ins, acc) if al_truthy(chg) else (cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(sub_chg) else None))
        if (not (fsub is None)):
            ft = head(fsub)
            fv = tail(fsub)
            if al_eq(ft, sym("imm")):
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, map_put(srng2, d0, cons(fv, fv))], map_put(gsubst, d0, [sym("imm-i"), fv]), valtbl, no_tc_p, blocks, shl3_bad, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            elif al_eq(ft, sym("hit")):
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2], map_put(gsubst, d0, [sym("var"), fv]), valtbl, no_tc_p, blocks, shl3_bad, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            else:
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, map_put(add_m0, fv, d0), cmp_m, srng2], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
        elif (al_truthy(one) and
            al_equal(op, "l.i64.to.ptr") and
            al_equal(dty, "ptr") and
            (facts is None) and
            (attrs is None) and
            pairp(args) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var"))):
            pk = ("pfi:" + xa_air_v_op_arg1(head(args)))
            hit = ptr_m1.get(pk)
            if (not (hit is None)):
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng], map_put(gsubst, d0, [sym("var"), hit]), valtbl, no_tc_p, blocks, shl3_bad, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            else:
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, map_put(ptr_m1, pk, d0), add_m0, cmp_m, srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
        elif (al_truthy(one) and
            al_equal(op, "l.ptr.add") and
            al_equal(dty, "ptr") and
            (facts is None) and
            (attrs is None)):
            pk = xa_air_opt_l_dp_ptr_key(args)
            hit = (None if (pk is None) else ptr_m1.get(pk))
            if (not (hit is None)):
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng], map_put(gsubst, d0, [sym("var"), hit]), valtbl, no_tc_p, blocks, shl3_bad, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            else:
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [
                    lsubst,
                    ubnd,
                    zext32,
                    add1,
                    (ptr_m1 if (pk is None) else map_put(ptr_m1, pk, d0)),
                    add_m0,
                    cmp_m,
                    srng
                ], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
        elif (al_truthy(one) and
            (al_equal(op, "l.add") or al_equal(op, "l.sub")) and
            al_equal(dty, "i64") and
            (facts is None) and
            (attrs is None)):
            ak = (xa_air_opt_l_dp_add_key(args) if al_equal(op, "l.add") else xa_air_opt_l_dp_sub_key(args))
            hit = (None if (ak is None) else add_m0.get(ak))
            if (not (hit is None)):
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2], map_put(gsubst, d0, [sym("var"), hit]), valtbl, no_tc_p, blocks, shl3_bad, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            else:
                am = (
                    xa_air_opt_l_dp_add_meta(d0, args, ubnd, zext32, add1)
                    if al_equal(op, "l.add")
                    else cons(ubnd, add1)
                )
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [
                    lsubst,
                    head(am),
                    zext32,
                    tail(am),
                    ptr_m1,
                    (add_m0 if (ak is None) else map_put(add_m0, ak, d0)),
                    cmp_m,
                    srng2
                ], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
        elif (al_truthy(one) and
            al_equal(dty, "i64") and
            al_truthy(xa_air_opt_l_dp_u32_op_p(op, args, valtbl))):
            return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, map_put(zext32, d0, True), add1, ptr_m1, add_m0, cmp_m, srng2], gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)
        elif (al_truthy(one) and al_equal(dty, "b1") and pairp(args) and pairp(tail(args))):
            a0 = head(args)
            a1 = nth(1, args)
            ub_hit = (
                (
                    (
                        (
                            (
                                lambda u, m:
                                    (al_bool((not (u is None))) and (numberp(m) and (al_bool((not f64p(m))) and al_bool((m >= u)))))
                            )(ubnd.get(xa_air_v_op_arg1(a0)), xa_air_v_op_arg1(a1))
                            if al_eq(xa_air_v_op_tag(a1), sym("imm-i"))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(a0), sym("var"))
                        else None
                    )
                    if (al_equal(op, "l.ugt") or al_equal(op, "l.ule"))
                    else None
                )
                if (al_len(ubnd) > 0)
                else None
            )
            i64_cmp = (
                (
                    (
                        (
                            xa_air_opt_l_dp_i64_op_p(a1, valtbl)
                            if al_truthy(xa_air_opt_l_dp_i64_op_p(a0, valtbl))
                            else None
                        )
                        if al_truthy(xa_air_opt_l_cmp_op_p(op))
                        else None
                    )
                    if al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs))
                    else None
                )
                if (not al_truthy(ub_hit))
                else None
            )
            sev0 = (
                xa_air_opt_l_dp_eval_srng_cmp(op, a0, a1, srng)
                if (al_truthy(i64_cmp) and
                    ((al_len(srng) > 0) or
                        (al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and al_eq(xa_air_v_op_tag(a1), sym("imm-i")))))
                else None
            )
            sev = (sev0 if (not (sev0 is None)) else (sym("true") if (al_truthy(i64_cmp) and
                al_equal(op, "l.ult") and
                al_truthy(xa_air_opt_dp_eval_rel_ult(a0, a1, ptr_m1))) else (sym("false") if (al_truthy(i64_cmp) and
                al_equal(op, "l.ult") and
                (al_len(srng) > 0) and
                al_truthy(xa_air_dp_ult_nonneg_add_p(a0, a1, srng, blocks, valtbl))) else None)))
            shl3_p = (
                cons(shl3_bad, None)
                if (al_truthy(ub_hit) or (not (sev is None)))
                else xa_air_opt_dp_cmp_shl3_lazy(op, a0, a1, attrs, ptr_m1, blocks, shl3_bad)
            )
            shl3_bad1 = head(shl3_p)
            shl3_rw = tail(shl3_p)
            if al_truthy(ub_hit):
                truth = al_equal(op, "l.ule")
                nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, truth)
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, map_put(cmp_m, d0, cons(sym("const"), truth)), srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, cons(nins, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)
            elif (not (sev is None)):
                truth = al_eq(sev, sym("true"))
                nins = xa_air_opt_l_b1_fold_inst(dsts, xa_air_inst_src(ins), attrs, truth)
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, map_put(cmp_m, d0, cons(sym("const"), truth)), srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, cons(nins, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)
            elif (not (shl3_rw is None)):
                nins = xa_air_mk_inst(
                    dsts,
                    nth(0, shl3_rw),
                    [nth(1, shl3_rw), nth(2, shl3_rw)],
                    facts,
                    xa_air_inst_src(ins),
                    None
                )
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, map_put(cmp_m, d0, shl3_rw), srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, cons(nins, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)
            elif ((al_len(add1) > 0) and
                (al_equal(op, "l.ge") or al_equal(op, "l.lt")) and
                (attrs is None) and
                al_eq(xa_air_v_op_tag(a1), sym("var")) and
                (xa_air_v_op_arg1(a1) in add1)):
                yv = add1.get(xa_air_v_op_arg1(a1))
                nop = ("l.gt" if al_equal(op, "l.ge") else "l.le")
                nins = xa_air_mk_inst(dsts, nop, [a0, [sym("var"), yv]], facts, xa_air_inst_src(ins), attrs)
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, map_put(cmp_m, d0, [nop, a0, [sym("var"), yv]]), srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, cons(nins, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)
            elif al_truthy(i64_cmp):
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, map_put(cmp_m, d0, [op, a0, a1]), srng], gsubst, valtbl, no_tc_p, blocks, shl3_bad1, keep_acc, sub_chg)
            else:
                st1 = (
                    st
                    if (al_eq(ptr_m1, ptr_m) and al_eq(add_m0, add_m) and al_eq(srng2, srng))
                    else [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2]
                )
                return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, st1, gsubst, valtbl, no_tc_p, blocks, shl3_bad1, keep_acc, sub_chg)
        else:
            st1 = (
                st
                if (al_eq(ptr_m1, ptr_m) and al_eq(add_m0, add_m) and al_eq(srng2, srng))
                else [lsubst, ubnd, zext32, add1, ptr_m1, add_m0, cmp_m, srng2]
            )
            return xa_air_opt_l_dp_insts(insts, al_wrap((i + 1)), n, st1, gsubst, valtbl, no_tc_p, blocks, shl3_bad, keep_acc, sub_chg)

# Substitutes `(var from) -> rep` inside one `blk-ref` operand's edge arguments.
def xa_air_opt_l_dp_subst_bref(bref, from_, rep):
    if ((from_ is None) or
        (not al_eq(xa_air_v_op_tag(bref), sym("blk-ref"))) or
        (xa_air_v_op_arg2(bref) is None)):
        return bref
    else:
        sm = map_put({}, from_, rep)
        oargs = xa_air_v_op_arg2(bref)
        nargs = xa_air_opt_subst_ops(oargs, sm, None)
        if al_equal(nargs, oargs):
            return bref
        else:
            return [sym("blk-ref"), xa_air_v_op_arg1(bref), nargs]

# Records edge-refined state for target `bref` when its target has 1 pred (binding param intervals from edge args),
# or is a natural loop header whose sole non-backedge pred is `from-b` (seeding proven inductive IV intervals).
def xa_air_opt_l_dp_push_edge(from_b, bref, cfg, st, in_m):
    blocks = al_at(cfg, 0)
    blkidx = al_at(cfg, 1)
    pred_cnt = al_at(cfg, 2)
    preds_m = al_at(cfg, 3)
    idom = al_at(cfg, 4)
    has_hnd = al_at(cfg, 7)
    tname = xa_air_v_op_arg1(bref)
    tid = blkidx.get(tname)
    pc = (None if (tid is None) else pred_cnt.get(tid))
    if ((not (pc is None)) and
        al_num_eq(pc, 1) and
        (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler")))):
        ps = xa_air_blk_params(al_vec_ref(blocks, tid))
        ea = xa_air_v_op_arg2(bref)
        st1 = (
            (
                lambda pm1:
                    (
                        lambda sr1:
                            vec_set((st if al_eq(pm1, al_at(st, 4)) else vec_set(st, 4, pm1)), 7, sr1)
                    )(xa_air_opt_l_dp_bind_params(ps, ea, al_at(st, 7), al_at(st, 7)))
            )(xa_air_opt_dp_bind_rel(ps, ea, 0, None, tname, blocks, al_at(st, 4), al_at(st, 4)))
            if (pairp(ps) and pairp(ea))
            else st
        )
        return map_put(in_m, tid, st1)
    elif ((not al_truthy(has_hnd)) and
        (not (tid is None)) and
        (tid > 0) and
        (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(blocks, tid)), "handler"))) and
        al_truthy(xa_air_opt_l_dp_loop_entry_p(from_b, tid, preds_m, idom))):
        pst = xa_air_opt_l_dp_pure_st(st, al_at(cfg, 9))
        ps = xa_air_blk_params(al_vec_ref(blocks, tid))
        ea = xa_air_v_op_arg2(bref)
        bps = xa_air_opt_l_dp_back_preds(preds_m.get(tid), from_b, None)
        pm1 = (
            xa_air_opt_dp_bind_rel(ps, ea, 0, bps, tname, blocks, al_at(pst, 4), al_at(pst, 4))
            if (pairp(ps) and pairp(ea) and pairp(bps))
            else al_at(pst, 4)
        )
        lsrng = xa_air_opt_l_dp_loop_srng(from_b, tid, cfg, al_at(pst, 7), al_at(pst, 6))
        return map_put(in_m, tid, vec_set((pst if al_eq(pm1, al_at(pst, 4)) else vec_set(pst, 4, pm1)), 7, lsrng))
    else:
        return in_m

# O(1) pre-check: true when `xa-air-opt-l-dp-push-edge` will consume refined edge state for `from-b -> bref`.
# local
def xa_air_opt_l_dp_edge_wants_p(from_b, bref, cfg) -> bool:
    tid = (al_at(cfg, 1)).get(xa_air_v_op_arg1(bref))
    pc = (None if (tid is None) else (al_at(cfg, 2)).get(tid))
    return (
        al_bool((not (tid is None))) and
        (
            al_bool((not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(al_vec_ref(al_at(cfg, 0), tid)), "handler")))) and
            (
                (al_bool((not (pc is None))) and al_bool(al_num_eq(pc, 1))) or
                (
                    al_bool((not al_truthy(al_at(cfg, 7)))) and
                    (al_bool((tid > 0)) and al_equal((al_at(cfg, 4)).get(tid), from_b))
                )
            )
        )
    )

# Applies branch predicate facts to `term` (folding constant branches, substituting equalities into edge args,
# and pushing refined states to single-entry successors). Returns `(nterm in-m1 term-chg)`.
def xa_air_opt_l_dp_term(from_b, term0, st, gsubst, cfg, in_m):
    if (term0 is None):
        return [term0, in_m, None]
    else:
        lsubst = al_at(st, 0)
        srng = al_at(st, 7)
        valtbl = al_at(cfg, 5)
        rpo_pos = al_at(cfg, 6)
        term = xa_air_opt_l_dp_subst_term(term0, gsubst, lsubst)
        op = str(xa_air_term_op(term))
        args = xa_air_term_args(term)
        tchg0 = al_bool((not al_eq(term, term0)))
        if (al_equal(op, "jump") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("blk-ref"))):
            return [term, xa_air_opt_l_dp_push_edge(from_b, head(args), cfg, st, in_m), tchg0]
        elif (al_equal(op, "br") and
            pairp(args) and
            pairp(tail(args)) and
            pairp(tail(tail(args))) and
            al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("blk-ref")) and
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("blk-ref"))):
            cn = xa_air_v_op_arg1(head(args))
            cinfo = (al_at(st, 6)).get(cn)
            tref = nth(1, args)
            fref = nth(2, args)
            tn = xa_air_v_op_arg1(tref)
            fn = xa_air_v_op_arg1(fref)
            if (pairp(cinfo) and al_eq(head(cinfo), sym("const"))):
                picked = (tref if al_truthy(tail(cinfo)) else fref)
                nt = xa_air_mk_term("jump", [picked], xa_air_term_src(term), xa_air_term_attrs(term))
                return [nt, xa_air_opt_l_dp_push_edge(from_b, picked, cfg, st, in_m), True]
            elif al_equal(tn, fn):
                if al_equal(xa_air_v_op_arg2(tref), xa_air_v_op_arg2(fref)):
                    nt = xa_air_mk_term("jump", [tref], xa_air_term_src(term), xa_air_term_attrs(term))
                    return [nt, xa_air_opt_l_dp_push_edge(from_b, tref, cfg, st, in_m), True]
                else:
                    return [term, xa_air_opt_l_dp_push_edge(from_b, [sym("blk-ref"), tn, None], cfg, st, in_m), tchg0]
            elif (pairp(cinfo) and (al_equal(head(cinfo), "l.eq") or al_equal(head(cinfo), "l.ne"))):
                eq_on_true = al_equal(head(cinfo), "l.eq")
                ep = xa_air_opt_l_dp_eq_pair(nth(1, cinfo), nth(2, cinfo), valtbl, rpo_pos)
                ntref = (
                    xa_air_opt_l_dp_subst_bref(tref, head(ep), tail(ep))
                    if (al_truthy(eq_on_true) and (not (ep is None)))
                    else tref
                )
                nfref = (
                    xa_air_opt_l_dp_subst_bref(fref, head(ep), tail(ep))
                    if ((not al_truthy(eq_on_true)) and (not (ep is None)))
                    else fref
                )
                nt = (
                    term
                    if (al_eq(ntref, tref) and al_eq(nfref, fref))
                    else xa_air_mk_term("br", [head(args), ntref, nfref], xa_air_term_src(term), xa_air_term_attrs(term))
                )
                wt = xa_air_opt_l_dp_edge_wants_p(from_b, ntref, cfg)
                wf = xa_air_opt_l_dp_edge_wants_p(from_b, nfref, cfg)
                pm104 = (
                    xa_air_opt_dp_sub104_edge(cinfo, al_at(st, 4))
                    if ((al_truthy(wt) and al_truthy(eq_on_true)) or (al_truthy(wf) and (not al_truthy(eq_on_true))))
                    else al_at(st, 4)
                )
                in1 = (
                    in_m
                    if (not al_truthy(wt))
                    else (
                        lambda sr_t:
                            (
                                lambda s0:
                                    (
                                        lambda st_t0:
                                            (
                                                lambda st_t:
                                                    xa_air_opt_l_dp_push_edge(from_b, ntref, cfg, st_t, in_m)
                                            )((
                                                    vec_set(st_t0, 0, map_put(lsubst, head(ep), tail(ep)))
                                                    if (al_truthy(eq_on_true) and (not (ep is None)))
                                                    else st_t0
                                                ))
                                    )((vec_set(s0, 4, pm104) if (al_truthy(eq_on_true) and (not al_eq(pm104, al_at(st, 4)))) else s0))
                            )(vec_set(vec_set(st, 6, map_put(al_at(st, 6), cn, cons(sym("const"), True))), 7, sr_t))
                    )(xa_air_opt_l_dp_srng_edge_shl(cinfo, True, valtbl, al_at(st, 4), srng))
                )
                in2 = (
                    in1
                    if (not al_truthy(wf))
                    else (
                        lambda sr_f:
                            (
                                lambda s0:
                                    (
                                        lambda st_f0:
                                            (
                                                lambda st_f:
                                                    xa_air_opt_l_dp_push_edge(from_b, nfref, cfg, st_f, in1)
                                            )((
                                                    vec_set(st_f0, 0, map_put(lsubst, head(ep), tail(ep)))
                                                    if ((not al_truthy(eq_on_true)) and (not (ep is None)))
                                                    else st_f0
                                                ))
                                    )((
                                            vec_set(s0, 4, pm104)
                                            if ((not al_truthy(eq_on_true)) and (not al_eq(pm104, al_at(st, 4))))
                                            else s0
                                        ))
                            )(vec_set(vec_set(st, 6, map_put(al_at(st, 6), cn, cons(sym("const"), None))), 7, sr_f))
                    )(xa_air_opt_l_dp_srng_edge_shl(cinfo, None, valtbl, al_at(st, 4), srng))
                )
                return [nt, in2, (tchg0 if al_truthy(tchg0) else al_bool((not al_eq(nt, term))))]
            elif pairp(cinfo):
                wt = xa_air_opt_l_dp_edge_wants_p(from_b, tref, cfg)
                wf = xa_air_opt_l_dp_edge_wants_p(from_b, fref, cfg)
                in1 = (
                    in_m
                    if (not al_truthy(wt))
                    else (
                        lambda sr_t:
                            (
                                lambda pm_t:
                                    (
                                        lambda ub_t:
                                            (
                                                lambda st_t:
                                                    xa_air_opt_l_dp_push_edge(from_b, tref, cfg, st_t, in_m)
                                            )([
                                                    al_at(st, 0),
                                                    ub_t,
                                                    al_at(st, 2),
                                                    al_at(st, 3),
                                                    pm_t,
                                                    al_at(st, 5),
                                                    map_put(al_at(st, 6), cn, cons(sym("const"), True)),
                                                    sr_t
                                                ])
                                    )((
                                            (
                                                lambda vn:
                                                    (
                                                        lambda k:
                                                            (
                                                                lambda u:
                                                                    (map_put(al_at(st, 1), vn, u) if (u >= 0) else al_at(st, 1))
                                                            )(((k - 1) if (al_equal(head(cinfo), "l.ult") and
                                                                    numberp(k) and
                                                                    (not f64p(k)) and
                                                                    (k >= 1) and
                                                                    (k <= 4294967295)) else (k if (al_equal(head(cinfo), "l.ule") and
                                                                    numberp(k) and
                                                                    (not f64p(k)) and
                                                                    (k >= 0) and
                                                                    (k <= 4294967294)) else -1)))
                                                    )(xa_air_v_op_arg1(nth(2, cinfo)))
                                            )(xa_air_v_op_arg1(nth(1, cinfo)))
                                            if ((al_equal(head(cinfo), "l.ult") or al_equal(head(cinfo), "l.ule")) and
                                                al_eq(xa_air_v_op_tag(nth(1, cinfo)), sym("var")) and
                                                al_eq(xa_air_v_op_tag(nth(2, cinfo)), sym("imm-i")) and
                                                al_truthy(xa_air_opt_l_dp_plain_i64_p(xa_air_v_op_arg1(nth(1, cinfo)), valtbl)))
                                            else al_at(st, 1)
                                        ))
                            )(xa_air_opt_dp_rel_edge(cinfo, True, al_at(st, 4), sr_t))
                    )(xa_air_opt_l_dp_srng_edge_shl(cinfo, True, valtbl, al_at(st, 4), srng))
                )
                in2 = (
                    in1
                    if (not al_truthy(wf))
                    else (
                        lambda sr_f:
                            (
                                lambda pm_f:
                                    (
                                        lambda st_f:
                                            xa_air_opt_l_dp_push_edge(from_b, fref, cfg, st_f, in1)
                                    )([
                                            al_at(st, 0),
                                            al_at(st, 1),
                                            al_at(st, 2),
                                            al_at(st, 3),
                                            pm_f,
                                            al_at(st, 5),
                                            map_put(al_at(st, 6), cn, cons(sym("const"), None)),
                                            sr_f
                                        ])
                            )(xa_air_opt_dp_rel_edge(cinfo, None, al_at(st, 4), sr_f))
                    )(xa_air_opt_l_dp_srng_edge_shl(cinfo, None, valtbl, al_at(st, 4), srng))
                )
                return [term, in2, tchg0]
            else:
                in1 = (
                    in_m
                    if (not al_truthy(xa_air_opt_l_dp_edge_wants_p(from_b, tref, cfg)))
                    else xa_air_opt_l_dp_push_edge(from_b, tref, cfg, vec_set(st, 6, map_put(al_at(st, 6), cn, cons(sym("const"), True))), in_m)
                )
                in2 = (
                    in1
                    if (not al_truthy(xa_air_opt_l_dp_edge_wants_p(from_b, fref, cfg)))
                    else xa_air_opt_l_dp_push_edge(from_b, fref, cfg, vec_set(st, 6, map_put(al_at(st, 6), cn, cons(sym("const"), None))), in1)
                )
                return [term, in2, tchg0]
        else:
            return [term, in_m, tchg0]

# RPO block walk for `xa-air-opt-l-dom-prop-fn` with dominator-tree (`idom`) pure-fact inheritance & lazy `shl3-bad`.
def xa_air_opt_l_dp_rpo(rpo, cfg, in_m, exit_m, pure_m, gsubst, edits, cfg_chg, shl3_bad):
    if (rpo is None):
        return [edits, cfg_chg]
    else:
        b = head(rpo)
        blocks = al_at(cfg, 0)
        idom = al_at(cfg, 4)
        valtbl = al_at(cfg, 5)
        no_tc_p = al_at(cfg, 8)
        blk = al_vec_ref(blocks, b)
        st00 = in_m.get(b)
        id0 = (
            idom.get(b)
            if ((st00 is None) and
                (b > 0) and
                (not al_truthy(al_at(cfg, 7))) and
                (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(blk), "handler"))))
            else None
        )
        pst = (None if (id0 is None) else exit_m.get(id0))
        st_p0 = (None if (pst is None) else pure_m.get(id0))
        st_p = (
            st_p0
            if ((pst is None) or (not (st_p0 is None)))
            else xa_air_opt_l_dp_pure_st(pst, al_at(cfg, 9))
        )
        pure_m1 = (map_put(pure_m, id0, st_p) if ((not (pst is None)) and (st_p0 is None)) else pure_m)
        st0 = (st00 if (not (st00 is None)) else ((
            lambda bps:
                (
                    lambda ps:
                        (
                            lambda pc:
                                (
                                    lambda pm1:
                                        (st_p if al_eq(pm1, al_at(st_p, 4)) else vec_set(st_p, 4, pm1))
                                )((
                                        xa_air_opt_dp_join_refs(
                                            bps,
                                            0,
                                            ps,
                                            xa_air_blk_name(blk),
                                            blocks,
                                            exit_m,
                                            al_at(st_p, 4),
                                            al_at(st_p, 5)
                                        )
                                        if (pairp(bps) and pairp(ps) and (not (pc is None)) and al_num_eq(pc, xa_list_len(ps)))
                                        else al_at(st_p, 4)
                                    ))
                        )((None if (ps is None) else (al_at(cfg, 2)).get(b)))
                )((None if (bps is None) else (al_at(cfg, 3)).get(b)))
        )(xa_air_blk_params(blk)) if (not (st_p is None)) else xa_air_opt_l_dp_empty_st()))
        insts = xa_air_blk_insts(blk)
        ir = xa_air_opt_l_dp_insts(insts, 0, al_len(insts), st0, gsubst, valtbl, no_tc_p, blocks, shl3_bad, None, None)
        st1 = nth(1, ir)
        gsubst1 = nth(2, ir)
        tr = xa_air_opt_l_dp_term(b, xa_air_blk_term(blk), st1, gsubst1, cfg, in_m)
        bchg = al_or(nth(3, ir), lambda: nth(2, tr))
        nt = nth(0, tr)
        fc = (
            al_bool((not (xa_air_blk_term(blk) is None))) and
            al_bool((not al_equal(str(xa_air_term_op(xa_air_blk_term(blk))), str(xa_air_term_op(nt)))))
        )
        nedits = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, ir),
                nt,
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        return xa_air_opt_l_dp_rpo(tail(rpo), cfg, nth(1, tr), map_put(exit_m, b, st1), pure_m1, gsubst1, nedits, (cfg_chg if al_truthy(cfg_chg) else fc), nth(4, ir))

# AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE with optional `rel-seed`.
def xa_air_opt_l_dom_prop_core_rel(fn, rel_seed):
    attrs = xa_air_fn_attrs(fn)
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    if (al_num_eq(nb, 0) or
        (al_num_eq(nb, 1) and (al_len(xa_air_blk_insts(blocks[0])) < 2)) or
        (not (al_truthy(xa_air_v_has_attr_p(attrs, "loop-opt")) or
            al_truthy(xa_air_v_has_attr_p(attrs, "no-tc")) or
            al_truthy(xa_air_v_has_attr_p(attrs, "noguard"))))):
        return fn
    else:
        blkidx = xa_air_fn_blkidx(fn)
        valtbl = xa_air_fn_valtbl(fn)
        has_hnd = (None if (nb <= 1) else xa_air_opt_has_handler_p(blocks, 0, nb))
        pri = ([{}, [0], map_put({}, 0, 0)] if (nb <= 1) else xa_air_opt_blks_pri(blocks, blkidx))
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        rpo_pos = xa_air_opt_build_rpo_num(rpo, 0, {})
        pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
        no_tc_p = xa_air_v_has_attr_p(attrs, "no-tc")
        nogc_notc_p = (xa_air_opt_l_dp_fn_nogc_p(blocks, 0, nb) if al_truthy(no_tc_p) else None)
        cfg = [blocks, blkidx, pred_cnt, preds_m, idom, valtbl, rpo_pos, has_hnd, no_tc_p, nogc_notc_p]
        in0 = ({} if (rel_seed is None) else map_put({}, 0, vec_set(xa_air_opt_l_dp_empty_st(), 4, rel_seed)))
        res = xa_air_opt_l_dp_rpo(rpo, cfg, in0, {}, {}, {}, {}, None, sym("unset"))
        edits = nth(0, res)
        if al_num_eq(al_len(edits), 0):
            return fn
        else:
            nfn = xa_air_opt_rebuild_fn_bi(fn, xa_air_opt_h_merge_blks(blocks, 0, nb, edits, None), blkidx)
            if al_truthy(nth(1, res)):
                return xa_air_opt_l_cfg_dce(nfn)
            else:
                return nfn

# AIR-L dominating predicated value propagation, signed/unsigned interval folding, and pure CSE (`-O2`/`no-tc`/`noguard`).
def xa_air_opt_l_dom_prop_core(fn):
    return xa_air_opt_l_dom_prop_core_rel(fn, None)

# (Wrapped entry point: runs normalized-index domination right after `xa-air-opt-l-dom-prop-core`.)
def xa_air_opt_l_dom_prop_fn(fn):
    return xa_air_opt_l_norm_idx_fn(xa_air_opt_l_dom_prop_core(fn))

# True when integer operand `y` has proven 3 trailing zero bits (multiple of 8: `l.val.bits` of a proven `(fix)` val,
# `l.shl` by >= 3, or `l.and` with a mask divisible by 8).
def xa_air_opt_tag0_i64_p(y, fx):
    if (not al_truthy(xa_air_opt_licm_var_p(y))):
        return None
    else:
        op = xa_air_opt_loop_def_op(y, fx)
        as_ = xa_air_opt_loop_def_args(y, fx)
        n = xa_list_len(as_)
        if (al_equal(op, "l.val.bits") and
            al_num_eq(n, 1) and
            al_truthy(xa_air_opt_licm_var_p(nth(0, as_)))):
            return xa_air_opt_tags_has_p(xa_air_opt_licm_facts_of(nth(1, nth(0, as_)), fx[2]), "fix")
        elif (al_equal(op, "l.shl") and al_num_eq(n, 2)):
            k = xa_air_opt_loop_imm(nth(1, as_))
            return (numberp(k) and (al_bool((k >= 3)) and al_bool((k <= 60))))
        elif (al_equal(op, "l.and") and al_num_eq(n, 2)):
            k1 = xa_air_opt_loop_imm(nth(1, as_))
            k0 = xa_air_opt_loop_imm(nth(0, as_))
            return (
                (numberp(k1) and al_bool(al_num_eq((k1 % 8), 0))) or
                (numberp(k0) and al_bool(al_num_eq((k0 % 8), 0)))
            )
        else:
            return None

# Exact low 20 bits of integer `m` (fixnum or BigInt) in `[0, 1048576)` for two's-complement bit-disjointness checks.
def xa_air_opt_low20(m):
    r = (m % 1048576)
    if (r < 0):
        return (r + 1048576)
    else:
        return r

# True when integer operand `x` has proven 0 bits wherever non-negative constant `c` (< 2^20) has 1 bits
# (`x = l.shl y s` with `c < 2^(s + (3 if y is multiple of 8))`, or `x = l.and _ m` with `(m & c) == 0`),
# so `(l.or x c) === (l.add x c)` with zero carry or overflow.
def xa_air_opt_or_disjoint_p(x, c, fx):
    if ((not numberp(c)) or (c < 0) or (c >= 1048576) or (not al_truthy(xa_air_opt_licm_var_p(x)))):
        return None
    else:
        op = xa_air_opt_loop_def_op(x, fx)
        args = xa_air_opt_loop_def_args(x, fx)
        n = xa_list_len(args)
        k1 = (xa_air_opt_loop_imm(nth(1, args)) if al_num_eq(n, 2) else None)
        k0 = (xa_air_opt_loop_imm(nth(0, args)) if al_num_eq(n, 2) else None)
        if (al_equal(op, "l.shl") and numberp(k1) and (k1 >= 1) and (k1 <= 20)):
            extra = (3 if al_truthy(xa_air_opt_tag0_i64_p(nth(0, args), fx)) else 0)
            tz = al_wrap((k1 + extra))
            return al_bool((c < al_wrap((1 << ((20 if (tz > 20) else tz) & 63)))))
        elif (al_equal(op, "l.and") and numberp(k1)):
            return al_bool(al_num_eq((xa_air_opt_low20(k1) & c), 0))
        elif (al_equal(op, "l.and") and numberp(k0)):
            return al_bool(al_num_eq((xa_air_opt_low20(k0) & c), 0))
        else:
            return None

# True when terminator `term` is a direct `tailcall` targeting a candidate in `cands` other than `caller-nm`.
def xa_air_ipa_fix_term_site_p(term, cands, caller_nm):
    return (
        (
            (
                lambda targs:
                    (
                        (
                            (
                                lambda cn:
                                    (al_bool((not al_equal(cn, caller_nm))) and al_bool((cn in cands)))
                            )(str(xa_air_v_op_arg1(head(targs))))
                            if al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym"))
                            else None
                        )
                        if pairp(targs)
                        else None
                    )
            )(xa_air_term_args(term))
            if al_equal(str(xa_air_term_op(term)), "tailcall")
            else None
        )
        if (not (term is None))
        else None
    )

# Rewrite an eligible direct `tailcall` terminator to target its `"fix"`-specialized clone; returns `(list nterm nst chg)`.
def xa_air_ipa_fix_rw_term(term, caller_nm, blks, vt, inc_m, cands, st):
    if ((term is None) or (not al_equal(str(xa_air_term_op(term)), "tailcall"))):
        return [term, st, None]
    else:
        args = xa_air_term_args(term)
        attrs = xa_air_term_attrs(term)
        cn = (
            str(xa_air_v_op_arg1(head(args)))
            if (pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "noinline"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard"))) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "unique"))))
            else None
        )
        ent = (None if ((cn is None) or al_equal(cn, caller_nm)) else cands.get(cn))
        if ((not (ent is None)) and
            al_num_eq(xa_list_len(tail(args)), xa_list_len(xa_air_fn_params(head(ent)))) and
            al_truthy(xa_air_ipa_fix_args_ok_p(tail(args), 0, tail(ent), blks, vt, inc_m))):
            cl_m = nth(0, st)
            fm = nth(1, st)
            clones = nth(2, st)
            cnt = nth(3, st)
            existing = cl_m.get(cn)
            if (not (existing is None)):
                return [
                    xa_air_mk_term(
                        "tailcall",
                        cons([sym("imm-sym"), existing], tail(args)),
                        xa_air_term_src(term),
                        attrs
                    ),
                    st,
                    True
                ]
            elif (cnt >= 64):
                return [term, st, None]
            else:
                new_nm = xa_air_ipa_fix_fresh_name(cn, 0, fm)
                cfn = xa_air_ipa_fix_make_clone(head(ent), tail(ent), new_nm)
                nst = [map_put(cl_m, cn, new_nm), map_put(fm, new_nm, cfn), cons(cfn, clones), al_wrap((cnt + 1))]
                return [
                    xa_air_mk_term("tailcall", cons([sym("imm-sym"), new_nm], tail(args)), xa_air_term_src(term), attrs),
                    nst,
                    True
                ]
        else:
            return [term, st, None]

# Validate blocks `b..nb-1` of a small acyclic mutual-tailcall trampoline `B`, collecting non-self tailcall targets.
# local
def xa_air_opt_mtc_blks_ok(blocks: list[Any], b: int, nb: int, valtbl, blkidx, dk, cname, ni: int, tcs):
    if (b >= nb):
        if pairp(tcs):
            return cons(ni, tcs)
        else:
            return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        k = al_len(insts)
        ni1 = al_wrap((ni + k))
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else xa_air_opt_licm_opstr(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        tc_p = (
            (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
            (
                pairp(tas) and
                (
                    al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")) and
                    al_bool((not al_equal(str(xa_air_v_op_arg1(head(tas))), cname)))
                )
            )
        )
        tm_ok = (
            (
                (
                    (
                        (
                            True
                            if al_equal(top, "jump")
                            else (
                                True
                                if al_equal(top, "br")
                                else (
                                    True
                                    if al_equal(top, "switch")
                                    else al_or(
                                        xa_air_opt_nonuser_trap_p(top, tas),
                                        lambda: (
                                            tc_p
                                            if al_truthy(tc_p)
                                            else (
                                                (xa_air_opt_licm_var_p(head(tas)) if al_num_eq(xa_list_len(tas), 1) else None)
                                                if al_equal(top, "ret")
                                                else None
                                            )
                                        )
                                    )
                                )
                            )
                        )
                        if (xa_air_term_attrs(tm) is None)
                        else None
                    )
                    if al_truthy(xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx))
                    else None
                )
                if al_truthy(xa_air_opt_h_inline_data_ok_p(tas, dk))
                else None
            )
            if (not (tm is None))
            else None
        )
        if ((ni1 <= 16) and
            al_truthy(tm_ok) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
            al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), valtbl)) and
            al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk))) and
            al_truthy(xa_air_opt_ll_insts_ok_p(insts, 0, k, valtbl, dk, cname, True))):
            return xa_air_opt_mtc_blks_ok(blocks, al_wrap((b + 1)), nb, valtbl, blkidx, dk, cname, ni1, (cons(cons(b, str(xa_air_v_op_arg1(head(tas)))), tcs) if al_truthy(tc_p) else tcs))
        else:
            return None

# Collect small acyclic pure mutual-tailcall trampoline candidates `B -> (fn . tc-list)` (`<= 4` blocks, `<= 16` insts).
# local
def xa_air_opt_mtc_cands(fns, dk, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        attrs = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        size_p = al_or(
            xa_air_v_has_attr_p(attrs, "opt-size"),
            lambda: xa_air_v_has_attr_p(attrs, "wasm-compact")
        )
        ok0 = (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn))
                                                if al_num_eq(xa_list_len(xa_air_blk_params(blocks[0])), xa_list_len(xa_air_fn_params(fn)))
                                                else None
                                            )
                                            if (nb <= 4)
                                            else None
                                        )
                                        if (nb >= 2)
                                        else None
                                    )
                                    if al_equal(xa_air_fn_caps(fn), 0)
                                    else None
                                )
                                if (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(attrs, "entry")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body")))
                    else None
                )
                if al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt"))
                else None
            )
            if (not al_truthy(size_p))
            else None
        )
        r = (
            xa_air_opt_mtc_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), dk, nm, 0, None)
            if al_truthy(ok0)
            else None
        )
        return xa_air_opt_mtc_cands(tail(fns), dk, (acc if (r is None) else map_put(acc, nm, cons(fn, tail(r)))))

# True when every `tailcall (sym caller-nm)` in `bfn` covers `caller`'s entry param types/facts, and at least one exists.
# local
def xa_air_opt_mtc_back_ok_p(tcs, caller_nm, caller_params, bblocks, bvt, hit):
    if (tcs is None):
        return hit
    else:
        e = head(tcs)
        if al_equal(tail(e), caller_nm):
            tas = xa_air_term_args(xa_air_blk_term(al_vec_ref(bblocks, head(e))))
            if al_truthy(xa_air_opt_ll_args_ok_p(tail(tas), caller_params, bvt, bblocks)):
                return xa_air_opt_mtc_back_ok_p(tail(tcs), caller_nm, caller_params, bblocks, bvt, True)
            else:
                return None
        else:
            return xa_air_opt_mtc_back_ok_p(tail(tcs), caller_nm, caller_params, bblocks, bvt, hit)

# Clone trampoline `B`'s blocks `b..nb-1`, rewriting `tailcall (sym caller-nm)` into `jump (hdr-nm args...)`.
# local
def xa_air_opt_mtc_clone_blks(cblocks: list[Any], b: int, nb: int, vren, bren, caller_nm, hdr_nm, caller_params, pfx, call_src, acc):
    if (b >= nb):
        return reverse(acc)
    else:
        blk = al_vec_ref(cblocks, b)
        tm = xa_air_blk_term(blk)
        top = xa_air_opt_licm_opstr(xa_air_term_op(tm))
        tas = xa_air_term_args(tm)
        tsrc = (lambda s: (call_src if (s is None) else s))(xa_air_term_src(tm))
        insts0 = xa_air_opt_bw_ren_insts(xa_air_blk_insts(blk), 0, vren, bren, None)
        back_p = (
            (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
            (
                pairp(tas) and
                (
                    al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym")) and
                    al_equal(str(xa_air_v_op_arg1(head(tas))), caller_nm)
                )
            )
        )
        if al_truthy(back_p):
            rargs = xa_air_opt_bw_ren_ops(tail(tas), vren, bren, None)
            pa = xa_air_opt_ll_prep_args(rargs, caller_params, (pfx + ("b" + str(b))), 0, tsrc, None, None)
            insts1 = (
                insts0
                if (tail(pa) is None)
                else xa_air_opt_licm_vec_append(insts0, 0, al_len(insts0), tail(pa), None)
            )
            ntm = xa_air_mk_term("jump", [[sym("blk-ref"), hdr_nm, head(pa)]], tsrc, None)
            nblk = xa_air_mk_blk(
                -1,
                bren.get(xa_air_blk_name(blk)),
                xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, None),
                insts1,
                ntm,
                xa_air_blk_attrs(blk)
            )
            return xa_air_opt_mtc_clone_blks(cblocks, al_wrap((b + 1)), nb, vren, bren, caller_nm, hdr_nm, caller_params, pfx, call_src, cons(nblk, acc))
        else:
            ntm = xa_air_opt_bw_ren_term(tm, vren, bren, "", None)
            nblk = xa_air_mk_blk(
                -1,
                bren.get(xa_air_blk_name(blk)),
                xa_air_opt_bw_ren_defs(xa_air_blk_params(blk), vren, None),
                insts0,
                ntm,
                xa_air_blk_attrs(blk)
            )
            return xa_air_opt_mtc_clone_blks(cblocks, al_wrap((b + 1)), nb, vren, bren, caller_nm, hdr_nm, caller_params, pfx, call_src, cons(nblk, acc))

# Find first block in `A` ending in `tailcall (sym B)` whose partner `B` in `cands` tail-calls back to `A`.
# local
def xa_air_opt_mtc_find_site(b: int, nb: int, anm, arets, aparams, blocks: list[Any], vt, cands):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blocks, b)
        tm = xa_air_blk_term(blk)
        top = (
            ""
            if ((tm is None) or (not (xa_air_term_attrs(tm) is None)))
            else xa_air_opt_licm_opstr(xa_air_term_op(tm))
        )
        tas = (None if (tm is None) else xa_air_term_args(tm))
        if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
            pairp(tas) and
            al_eq(xa_air_v_op_tag(head(tas)), sym("imm-sym"))):
            bnm = str(xa_air_v_op_arg1(head(tas)))
            ent = (None if al_equal(bnm, anm) else cands.get(bnm))
            bfn = (None if (ent is None) else head(ent))
            if ((not (bfn is None)) and
                al_equal(arets, xa_air_fn_rets(bfn)) and
                (al_wrap((nb + al_len(xa_air_fn_blocks(bfn)))) <= 160) and
                al_truthy(xa_air_opt_ll_args_ok_p(tail(tas), xa_air_fn_params(bfn), vt, blocks)) and
                al_truthy(xa_air_opt_mtc_back_ok_p(tail(ent), anm, aparams, xa_air_fn_blocks(bfn), xa_air_fn_valtbl(bfn), None))):
                return cons(b, bfn)
            else:
                return xa_air_opt_mtc_find_site(al_wrap((b + 1)), nb, anm, arets, aparams, blocks, vt, cands)
        else:
            return xa_air_opt_mtc_find_site(al_wrap((b + 1)), nb, anm, arets, aparams, blocks, vt, cands)

# Fuse mutual-tailcall trampoline `bfn` into `fn` at block `b`, prepending a parameter-preserving entry preheader.
# local
def xa_air_opt_mtc_apply(fn, b: int, bfn):
    blocks0 = xa_air_fn_blocks(fn)
    nb0 = al_len(blocks0)
    fn_pre = xa_air_opt_rebuild_fn(
        fn,
        xa_air_list_to_vec(
            xa_air_opt_licm_entry_pre(
                xa_air_opt_licm_vec_to_list(blocks0, al_wrap((nb0 - 1)), None),
                None,
                xa_air_fn_blkidx(fn),
                xa_air_fn_valtbl(fn)
            )
        )
    )
    blocks = xa_air_fn_blocks(fn_pre)
    nb = al_len(blocks)
    b1 = al_wrap((b + 1))
    hdr_nm = xa_air_blk_name(blocks[1])
    pfx = xa_air_opt_ll_pick_pfx(0, xa_air_fn_blkidx(fn_pre), xa_air_fn_valtbl(fn_pre))
    blk = al_vec_ref(blocks, b1)
    insts = xa_air_blk_insts(blk)
    tm = xa_air_blk_term(blk)
    tsrc = xa_air_term_src(tm)
    cblocks = xa_air_fn_blocks(bfn)
    cnb = al_len(cblocks)
    rm = xa_air_opt_ll_ren_maps(cblocks, 0, cnb, pfx, {}, {})
    vren = head(rm)
    bren = tail(rm)
    centry = bren.get(xa_air_blk_name(cblocks[0]))
    pa = xa_air_opt_ll_prep_args(tail(xa_air_term_args(tm)), xa_air_fn_params(bfn), pfx, 0, tsrc, None, None)
    ninsts = (
        insts
        if (tail(pa) is None)
        else xa_air_opt_licm_vec_append(insts, 0, al_len(insts), tail(pa), None)
    )
    ntm = xa_air_mk_term("jump", [[sym("blk-ref"), centry, head(pa)]], tsrc, None)
    nblk = xa_air_mk_blk(-1, xa_air_blk_name(blk), xa_air_blk_params(blk), ninsts, ntm, xa_air_blk_attrs(blk))
    cblks = xa_air_opt_mtc_clone_blks(cblocks, 0, cnb, vren, bren, xa_air_fn_name(fn), hdr_nm, xa_air_fn_params(fn), pfx, tsrc, None)
    return xa_air_opt_ll_merge_eff(
        xa_air_opt_rebuild_fn(fn_pre, xa_air_opt_ll_splice_blks(blocks, 0, nb, b1, nblk, cblks, None)),
        bfn
    )

# Fuse mutual-tailcall trampolines into pure `-O2` callers across `fns`.
# local
def xa_air_opt_mtc_map_fns(fns, cands, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        attrs = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        size_p = al_or(
            xa_air_v_has_attr_p(attrs, "opt-size"),
            lambda: xa_air_v_has_attr_p(attrs, "wasm-compact")
        )
        hit = (
            xa_air_opt_mtc_find_site(0, nb, xa_air_fn_name(fn), xa_air_fn_rets(fn), xa_air_fn_params(fn), blocks, xa_air_fn_valtbl(fn), cands)
            if ((not al_truthy(size_p)) and
                al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt")) and
                al_equal(xa_air_fn_caps(fn), 0) and
                (not al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body"))) and
                (not al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb))) and
                al_num_eq(xa_list_len(xa_air_blk_params(blocks[0])), xa_list_len(xa_air_fn_params(fn))))
            else None
        )
        return xa_air_opt_mtc_map_fns(tail(fns), cands, cons((fn if (hit is None) else xa_air_opt_mtc_apply(fn, head(hit), tail(hit))), acc))

# Fuse small acyclic mutual-tailcall trampolines (`outer <-> inner`) into single nested self-loops.
def xa_air_opt_h_fuse_mutual_tc_fns(fns, data_kinds):
    dk = map_put(map_put(data_kinds, sym("trap-ok"), True), sym("rt-ok"), True)
    cands = xa_air_opt_mtc_cands(fns, dk, {})
    if al_num_eq(al_len(cands), 0):
        return fns
    else:
        return xa_air_opt_mtc_map_fns(fns, cands, None)

# True when string `s` contains substring `"_lf"` (marking a BCE-versioned fast loop block).
# local
def xa_air_lv_fs_has_lf_p(s, i: int, n: int):
    if (al_wrap((i + 3)) > n):
        return None
    elif (al_num_eq(al_at(s, i), 95) and
        al_num_eq(al_at(s, al_wrap((i + 1))), 108) and
        al_num_eq(al_at(s, al_wrap((i + 2))), 102)):
        return True
    else:
        return xa_air_lv_fs_has_lf_p(s, al_wrap((i + 1)), n)

# Map scalar `f64` AIR-L op name to its `(vec f64 2)` vector op name, or nil if unsupported.
# local
def xa_air_lv_fs_vop(op):
    if al_equal(op, "l.fadd"):
        return "v.add"
    elif al_equal(op, "l.fsub"):
        return "v.sub"
    elif al_equal(op, "l.fmul"):
        return "v.mul"
    elif al_equal(op, "l.fdiv"):
        return "v.div"
    elif al_equal(op, "l.fmin"):
        return "v.min"
    elif al_equal(op, "l.fmax"):
        return "v.max"
    elif al_equal(op, "l.fsqrt"):
        return "v.sqrt"
    else:
        return None

# Return `(idx . param-name)` if variable `vnm` is in parameter list `ps[i..]`, else nil.
# local
def xa_air_lv_fs_pidx(ps, vnm, i: int):
    if (ps is None):
        return None
    elif al_equal(xa_air_v_param_name(head(ps)), vnm):
        return i
    else:
        return xa_air_lv_fs_pidx(tail(ps), vnm, al_wrap((i + 1)))

# True when every remaining header param `ps[i..]` matches the exact var in `sargs[i..]` (loop-invariant).
# local
def xa_air_lv_fs_invs_ok_p(ps, sargs):
    if ((ps is None) and (sargs is None)):
        return True
    elif ((ps is None) or (sargs is None)):
        return None
    elif (al_eq(xa_air_v_op_tag(head(sargs)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(sargs)), xa_air_v_param_name(head(ps)))):
        return xa_air_lv_fs_invs_ok_p(tail(ps), tail(sargs))
    else:
        return None

# Record variable `vnm` in `invs` (if not in `bdefs`/`hset` and typed `f64`), returning updated `(invs . inv-ord)` or nil.
# local
def xa_air_lv_fs_check_f64(opnd, bdefs, hset, vt, invs, inv_ord):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        nm = xa_air_v_op_arg1(opnd)
        if (not (bdefs.get(nm) is None)):
            return cons(invs, inv_ord)
        elif (not (hset.get(nm) is None)):
            return None
        elif (not al_equal(str(xa_air_v_op_type(opnd, vt)), "f64")):
            return None
        elif (not (invs.get(nm) is None)):
            return cons(invs, inv_ord)
        else:
            return cons(map_put(invs, nm, True), cons(nm, inv_ord))

# Validate `body` instructions `i..n-1` as a pure unit-stride `f64` search DAG ending in `l.fcmp` (`olt`/`ogt`/`oeq`).
# Returns `(list inv-ord cmp-dst cmp-pred cmp-a cmp-b)` or nil.
# local
def xa_air_lv_fs_scan_body(insts: list[Any], i: int, n: int, iv_bits, bdefs, vt, hset, invs, inv_ord, nlds: int):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        if ((ds is None) or pairp(tail(ds))):
            return None
        else:
            dn = xa_air_v_dst_name(head(ds))
            dt = str(xa_air_v_param_type(head(ds)))
            if al_num_eq(i, al_wrap((n - 1))):
                if (al_equal(op, "l.fcmp") and
                    (nlds >= 1) and
                    al_num_eq(xa_list_len(as_), 3) and
                    al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-sym"))):
                    pr = str(xa_air_v_op_arg1(nth(0, as_)))
                    r1 = (
                        xa_air_lv_fs_check_f64(nth(1, as_), bdefs, hset, vt, invs, inv_ord)
                        if (al_equal(pr, "olt") or al_equal(pr, "ogt") or al_equal(pr, "oeq"))
                        else None
                    )
                    r2 = (
                        None
                        if (r1 is None)
                        else xa_air_lv_fs_check_f64(nth(2, as_), bdefs, hset, vt, head(r1), tail(r1))
                    )
                    if (r2 is None):
                        return None
                    else:
                        return [reverse(tail(r2)), dn, pr, nth(1, as_), nth(2, as_)]
                else:
                    return None
            elif (al_equal(op, "l.loadx") and
                al_equal(dt, "f64") and
                al_num_eq(xa_list_len(as_), 5) and
                al_eq(xa_air_v_op_tag(nth(0, as_)), sym("imm-type")) and
                al_equal(str(xa_air_v_op_arg1(nth(0, as_))), "f64") and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var")) and
                (hset.get(xa_air_v_op_arg1(nth(1, as_))) is None) and
                (bdefs.get(xa_air_v_op_arg1(nth(1, as_))) is None) and
                al_eq(xa_air_v_op_tag(nth(2, as_)), sym("var")) and
                al_equal(xa_air_v_op_arg1(nth(2, as_)), iv_bits) and
                al_eq(xa_air_v_op_tag(nth(3, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(3, as_)), 1) and
                al_eq(xa_air_v_op_tag(nth(4, as_)), sym("imm-i")) and
                al_equal(xa_air_v_op_arg1(nth(4, as_)), 11)):
                return xa_air_lv_fs_scan_body(insts, al_wrap((i + 1)), n, iv_bits, map_put(bdefs, dn, True), vt, hset, invs, inv_ord, al_wrap((nlds + 1)))
            elif (al_equal(dt, "f64") and (not (xa_air_lv_fs_vop(op) is None))):
                r1 = (xa_air_lv_fs_check_f64(nth(0, as_), bdefs, hset, vt, invs, inv_ord) if pairp(as_) else None)
                r2 = (None if (r1 is None) else ((r1 if (tail(as_) is None) else None) if al_equal(op, "l.fsqrt") else (xa_air_lv_fs_check_f64(nth(1, as_), bdefs, hset, vt, head(r1), tail(r1)) if (pairp(tail(as_)) and (tail(tail(as_)) is None)) else None)))
                if (r2 is None):
                    return None
                else:
                    return xa_air_lv_fs_scan_body(insts, al_wrap((i + 1)), n, iv_bits, map_put(bdefs, dn, True), vt, hset, head(r2), tail(r2), nlds)
            else:
                return None

# Count all blocks `b..nb-1` whose terminator references block name `tgt` (excluding `skip-bi`); return `(cnt . last-bi)`.
# local
def xa_air_lv_fs_find_preds(blocks: list[Any], b: int, nb: int, tgt, skip_bi: int, cnt: int, last: int):
    if (b >= nb):
        return cons(cnt, last)
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        hit = (
            (xa_air_pwf_names_blk_p(xa_air_term_args(tm), tgt) if (not (tm is None)) else None)
            if (not al_num_eq(b, skip_bi))
            else None
        )
        return xa_air_lv_fs_find_preds(blocks, al_wrap((b + 1)), nb, tgt, skip_bi, (al_wrap((cnt + 1)) if al_truthy(hit) else cnt), (b if al_truthy(hit) else last))

# Validate step block `sblk`: `add iv-bits 8; fix.word -> jump (hdr v_next invs...)`.
# local
def xa_air_lv_fs_step_ok_p(sblk, hdr_nm, hps, iv_bits):
    sis = xa_air_blk_insts(sblk)
    stm = xa_air_blk_term(sblk)
    if (pairp(xa_air_blk_params(sblk)) or
        (not al_num_eq(al_len(sis), 2)) or
        (stm is None) or
        (not al_equal(str(xa_air_term_op(stm)), "jump"))):
        return None
    else:
        i0 = sis[0]
        i1 = sis[1]
        d0 = (xa_air_v_dst_name(head(xa_air_inst_dsts(i0))) if pairp(xa_air_inst_dsts(i0)) else None)
        d1 = (xa_air_v_dst_name(head(xa_air_inst_dsts(i1))) if pairp(xa_air_inst_dsts(i1)) else None)
        a0 = xa_air_inst_args(i0)
        a1 = xa_air_inst_args(i1)
        bref = head(xa_air_term_args(stm))
        bargs = xa_air_v_op_arg2(bref)
        return (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        (
                                                            (
                                                                xa_air_lv_fs_invs_ok_p(tail(hps), tail(bargs))
                                                                if al_equal(xa_air_v_op_arg1(head(bargs)), d1)
                                                                else None
                                                            )
                                                            if al_eq(xa_air_v_op_tag(head(bargs)), sym("var"))
                                                            else None
                                                        )
                                                        if pairp(bargs)
                                                        else None
                                                    )
                                                    if al_equal(xa_air_v_op_arg1(bref), hdr_nm)
                                                    else None
                                                )
                                                if al_equal(xa_air_v_op_arg1(nth(0, a1)), d0)
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(nth(0, a1)), sym("var"))
                                            else None
                                        )
                                        if al_num_eq(xa_list_len(a1), 1)
                                        else None
                                    )
                                    if al_equal(str(xa_air_inst_op(i1)), "l.fix.word")
                                    else None
                                )
                                if al_equal(xa_air_v_op_arg1(nth(1, a0)), 8)
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(1, a0)), sym("imm-i"))
                            else None
                        )
                        if al_equal(xa_air_v_op_arg1(nth(0, a0)), iv_bits)
                        else None
                    )
                    if al_eq(xa_air_v_op_tag(nth(0, a0)), sym("var"))
                    else None
                )
                if al_num_eq(xa_list_len(a0), 2)
                else None
            )
            if al_equal(str(xa_air_inst_op(i0)), "l.add")
            else None
        )

# Match a single versioned fast loop header `hbi`; returns spec list or nil.
# local
def xa_air_lv_fs_match_hdr(blocks: list[Any], hbi: int, nb: int, blkidx, vt):
    hblk = al_vec_ref(blocks, hbi)
    hnm = xa_air_blk_name(hblk)
    hps = xa_air_blk_params(hblk)
    his = xa_air_blk_insts(hblk)
    htm = xa_air_blk_term(hblk)
    if ((not al_truthy(xa_air_lv_fs_has_lf_p(hnm, 0, al_len(hnm)))) or
        (hps is None) or
        (not al_truthy(xa_air_v_has_fact_p(xa_air_v_param_facts(head(hps)), "fix"))) or
        (htm is None) or
        (not al_equal(str(xa_air_term_op(htm)), "br")) or
        (al_len(his) < 2) or
        (al_len(his) > 3)):
        return None
    else:
        iv_nm = xa_air_v_param_name(head(hps))
        hi0 = his[0]
        hi_last = al_vec_ref(his, al_wrap((al_len(his) - 1)))
        iv_bits = (
            xa_air_v_dst_name(head(xa_air_inst_dsts(hi0)))
            if (al_equal(str(xa_air_inst_op(hi0)), "l.val.bits") and
                pairp(xa_air_inst_dsts(hi0)) and
                pairp(xa_air_inst_args(hi0)) and
                al_eq(xa_air_v_op_tag(head(xa_air_inst_args(hi0))), sym("var")) and
                al_equal(xa_air_v_op_arg1(head(xa_air_inst_args(hi0))), iv_nm))
            else None
        )
        lim_pair = (
            (
                lambda hi1:
                    (
                        (
                            lambda pidx:
                                (
                                    cons(xa_air_v_dst_name(head(xa_air_inst_dsts(hi1))), pidx)
                                    if numberp(pidx)
                                    else cons(xa_air_v_dst_name(head(xa_air_inst_dsts(hi1))), head(xa_air_inst_args(hi1)))
                                )
                        )(xa_air_lv_fs_pidx(hps, xa_air_v_op_arg1(head(xa_air_inst_args(hi1))), 0))
                        if (al_equal(str(xa_air_inst_op(hi1)), "l.val.bits") and
                            pairp(xa_air_inst_dsts(hi1)) and
                            pairp(xa_air_inst_args(hi1)) and
                            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(hi1))), sym("var")))
                        else None
                    )
            )(his[1])
            if al_num_eq(al_len(his), 3)
            else cons(None, None)
        )
        la = xa_air_inst_args(hi_last)
        c_nm = (
            xa_air_v_dst_name(head(xa_air_inst_dsts(hi_last)))
            if pairp(xa_air_inst_dsts(hi_last))
            else None
        )
        hta = xa_air_term_args(htm)
        lt_ok = (
            al_bool((not (iv_bits is None))) and
            (
                al_bool((not (lim_pair is None))) and
                (
                    al_equal(str(xa_air_inst_op(hi_last)), "l.lt") and
                    (
                        al_bool(al_num_eq(xa_list_len(la), 2)) and
                        (
                            al_eq(xa_air_v_op_tag(nth(0, la)), sym("var")) and
                            (
                                al_equal(xa_air_v_op_arg1(nth(0, la)), iv_bits) and
                                (
                                    al_eq(xa_air_v_op_tag(nth(1, la)), sym("var")) and
                                    (
                                        (al_bool((head(lim_pair) is None)) or al_equal(xa_air_v_op_arg1(nth(1, la)), head(lim_pair))) and
                                        (
                                            al_eq(xa_air_v_op_tag(nth(0, hta)), sym("var")) and
                                            (
                                                al_equal(xa_air_v_op_arg1(nth(0, hta)), c_nm) and
                                                al_bool((xa_air_v_op_arg2(nth(1, hta)) is None))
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
        if (not al_truthy(lt_ok)):
            return None
        else:
            bbi = blkidx.get(xa_air_v_op_arg1(nth(1, hta)))
            bblk = (None if (bbi is None) else al_vec_ref(blocks, bbi))
            btm = (None if (bblk is None) else xa_air_blk_term(bblk))
            hset = xa_air_opt_ll_ren_ps(hps, "", {})
            if ((bblk is None) or
                pairp(xa_air_blk_params(bblk)) or
                (btm is None) or
                (not al_equal(str(xa_air_term_op(btm)), "br")) or
                (al_len(xa_air_blk_insts(bblk)) > 24)):
                return None
            else:
                bta = xa_air_term_args(btm)
                tbi = blkidx.get(xa_air_v_op_arg1(nth(1, bta)))
                fbi = blkidx.get(xa_air_v_op_arg1(nth(2, bta)))
                t_step = (
                    (
                        xa_air_lv_fs_step_ok_p(al_vec_ref(blocks, tbi), hnm, hps, iv_bits)
                        if (xa_air_v_op_arg2(nth(1, bta)) is None)
                        else None
                    )
                    if (not (tbi is None))
                    else None
                )
                f_step = (
                    (
                        xa_air_lv_fs_step_ok_p(al_vec_ref(blocks, fbi), hnm, hps, iv_bits)
                        if (xa_air_v_op_arg2(nth(2, bta)) is None)
                        else None
                    )
                    if (not (fbi is None))
                    else None
                )
                sbi = (fbi if (al_truthy(f_step) and (not al_truthy(t_step))) else (tbi if (al_truthy(t_step) and (not al_truthy(f_step))) else -1))
                exit_on_true = (al_bool((not al_truthy(t_step))) if al_truthy(f_step) else None)
                if (sbi < 0):
                    return None
                else:
                    pr = xa_air_lv_fs_find_preds(blocks, 0, nb, hnm, sbi, 0, -1)
                    sc = (
                        xa_air_lv_fs_scan_body(xa_air_blk_insts(bblk), 0, al_len(xa_air_blk_insts(bblk)), iv_bits, {}, vt, hset, {}, None, 0)
                        if al_num_eq(head(pr), 1)
                        else None
                    )
                    if ((not (sc is None)) and
                        al_eq(xa_air_v_op_tag(nth(0, bta)), sym("var")) and
                        al_equal(xa_air_v_op_arg1(nth(0, bta)), nth(1, sc))):
                        hit_bi = (tbi if al_truthy(exit_on_true) else fbi)
                        hit_blk = (None if (hit_bi is None) else al_vec_ref(blocks, hit_bi))
                        hit_tm = (None if (hit_blk is None) else xa_air_blk_term(hit_blk))
                        dir_ret = (
                            al_bool((not (hit_blk is None))) and
                            (
                                al_bool((xa_air_blk_params(hit_blk) is None)) and
                                (
                                    al_bool(al_num_eq(al_len(xa_air_blk_insts(hit_blk)), 0)) and
                                    (
                                        al_bool((not (hit_tm is None))) and
                                        (
                                            al_equal(str(xa_air_term_op(hit_tm)), "ret") and
                                            (
                                                al_bool((xa_air_term_attrs(hit_tm) is None)) and
                                                (
                                                    al_bool(al_num_eq(xa_list_len(xa_air_term_args(hit_tm)), 1)) and
                                                    (
                                                        al_eq(xa_air_v_op_tag(head(xa_air_term_args(hit_tm))), sym("var")) and
                                                        al_equal(xa_air_v_op_arg1(head(xa_air_term_args(hit_tm))), iv_nm)
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                        return [hbi, bbi, tail(pr), nth(1, la), tail(lim_pair), exit_on_true, sc, dir_ret]
                    else:
                        return None

# Emit `v.broadcast` instructions for invariant `f64` list `invs`, returning `(rev-insts . vmap)`.
# local
def xa_air_lv_fs_emit_bcasts(invs, pfx, k: int, acc, vm):
    if (invs is None):
        return cons(acc, vm)
    else:
        nm = head(invs)
        vn = (pfx + ("bc" + str(k)))
        vty = [sym("vec"), "f64", 2]
        ins = xa_air_mk_inst(
            [[vn, vty]],
            "v.broadcast",
            [[sym("imm-type"), vty], [sym("var"), nm]],
            None,
            None,
            None
        )
        return xa_air_lv_fs_emit_bcasts(tail(invs), pfx, al_wrap((k + 1)), cons(ins, acc), map_put(vm, nm, [sym("var"), vn]))

# Emit vectorized `(vec f64 2)` body instructions for `binsts[i..n-1)`, returning reversed instruction list + mask var.
# local
def xa_air_lv_fs_emit_vbody(binsts: list[Any], i: int, n: int, pfx, off_nm, vm, acc):
    ins = al_vec_ref(binsts, i)
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    vty = [sym("vec"), "f64", 2]
    if al_num_eq(i, al_wrap((n - 1))):
        pr = str(xa_air_v_op_arg1(nth(0, as_)))
        va = vm.get(xa_air_v_op_arg1(nth(1, as_)))
        vb = vm.get(xa_air_v_op_arg1(nth(2, as_)))
        mnm = (pfx + "vm")
        cmp = (xa_air_mk_inst([[mnm, vty]], "v.cmpgt", [vb, va], None, None, None) if al_equal(pr, "olt") else (xa_air_mk_inst([[mnm, vty]], "v.cmpgt", [va, vb], None, None, None) if al_equal(pr, "ogt") else xa_air_mk_inst([[mnm, vty]], "v.cmpeq", [va, vb], None, None, None)))
        return cons(cons(cmp, acc), mnm)
    else:
        dn = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
        vn = (pfx + ("v" + str(i)))
        nins = (
            xa_air_mk_inst(
                [[vn, vty]],
                "v.load",
                [[sym("imm-type"), vty], nth(1, as_), [sym("var"), off_nm]],
                None,
                None,
                None
            )
            if al_equal(op, "l.loadx")
            else (
                lambda vop, va:
                    xa_air_mk_inst(
                        [[vn, vty]],
                        vop,
                        ([va] if al_equal(op, "l.fsqrt") else [va, vm.get(xa_air_v_op_arg1(nth(1, as_)))]),
                        None,
                        None,
                        None
                    )
            )(xa_air_lv_fs_vop(op), vm.get(xa_air_v_op_arg1(nth(0, as_))))
        )
        return xa_air_lv_fs_emit_vbody(binsts, al_wrap((i + 1)), n, pfx, off_nm, map_put(vm, dn, [sym("var"), vn]), cons(nins, acc))

# Redirect `blk-ref` target `old-nm` -> `new-nm` inside terminator operand list `ops`.
# local
def xa_air_lv_fs_redir_ops(ops, old_nm, new_nm, acc):
    if (ops is None):
        return reverse(acc)
    else:
        o = head(ops)
        return xa_air_lv_fs_redir_ops(tail(ops), old_nm, new_nm, cons(
            (
                [sym("blk-ref"), new_nm, xa_air_v_op_arg2(o)]
                if (al_eq(xa_air_v_op_tag(o), sym("blk-ref")) and al_equal(xa_air_v_op_arg1(o), old_nm))
                else o
            ),
            acc
        ))

# Build fresh renamed parameter definitions and corresponding `(var ...)` operand list from `hps`.
# local
def xa_air_lv_fs_clone_ps(hps, pfx, i: int, pacc, vacc):
    if (hps is None):
        return cons(reverse(pacc), reverse(vacc))
    else:
        p = head(hps)
        nm = (pfx + str(i))
        fs = xa_air_v_param_facts(p)
        pd = ([nm, xa_air_v_param_type(p)] if (fs is None) else [nm, xa_air_v_param_type(p), fs])
        return xa_air_lv_fs_clone_ps(tail(hps), pfx, al_wrap((i + 1)), cons(pd, pacc), cons([sym("var"), nm], vacc))

# Check whether two AIR block-param lists share exact arity and parameter types.
# local
def xa_air_lv_fs_ptys_match_p(ps1, ps2):
    if ((ps1 is None) and (ps2 is None)):
        return True
    elif ((ps1 is None) or (ps2 is None)):
        return None
    elif al_equal(xa_air_v_param_type(head(ps1)), xa_air_v_param_type(head(ps2))):
        return xa_air_lv_fs_ptys_match_p(tail(ps1), tail(ps2))
    else:
        return None

# Apply 2-wide `(vec f64 2)` early-exit search vectorization to matched loop `spec` in `fn`.
# local
def xa_air_lv_fs_apply(fn, spec):
    blocks = xa_air_fn_blocks(fn)
    nb = al_len(blocks)
    hbi = nth(0, spec)
    bbi = nth(1, spec)
    pbi = nth(2, spec)
    lim_op = nth(3, spec)
    lim_pidx = nth(4, spec)
    exit_on_true = nth(5, spec)
    sc = nth(6, spec)
    dir_ret = nth(7, spec)
    hblk = al_vec_ref(blocks, hbi)
    hnm = xa_air_blk_name(hblk)
    hps = xa_air_blk_params(hblk)
    binsts = xa_air_blk_insts(al_vec_ref(blocks, bbi))
    pblk = al_vec_ref(blocks, pbi)
    ptm = xa_air_blk_term(pblk)
    tail_nm = (
        (
            lambda ta1:
                (
                    lambda ta2:
                        (
                            lambda alt:
                                (
                                    lambda anm:
                                        (
                                            lambda abi:
                                                (
                                                    lambda ablk:
                                                        (
                                                            anm
                                                            if ((not (ablk is None)) and
                                                                al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(ablk), "loop-header")) and
                                                                al_equal(xa_air_v_op_arg2(ta1), xa_air_v_op_arg2(ta2)) and
                                                                al_truthy(xa_air_lv_fs_ptys_match_p(xa_air_blk_params(ablk), hps)))
                                                            else hnm
                                                        )
                                                )((None if (abi is None) else al_vec_ref(blocks, abi)))
                                        )((None if (anm is None) else xa_air_fn_blkidx(fn).get(anm)))
                                )((xa_air_v_op_arg1(alt) if al_eq(xa_air_v_op_tag(alt), sym("blk-ref")) else None))
                        )((ta2 if al_equal(xa_air_v_op_arg1(ta1), hnm) else ta1))
                )(nth(2, xa_air_term_args(ptm)))
        )(nth(1, xa_air_term_args(ptm)))
        if (al_truthy(dir_ret) and
            al_equal(str(xa_air_term_op(ptm)), "br") and
            al_num_eq(xa_list_len(xa_air_term_args(ptm)), 3))
        else hnm
    )
    pfx = xa_air_opt_ll_pick_pfx(0, xa_air_fn_blkidx(fn), xa_air_fn_valtbl(fn))
    pre_nm = (pfx + "pre")
    vh_nm = (pfx + "vh")
    vb_nm = (pfx + "vb")
    vs_nm = (pfx + "vs")
    vhit_nm = (pfx + "hit")
    pp = xa_air_lv_fs_clone_ps(hps, (pfx + "pp"), 0, None, None)
    vp = xa_air_lv_fs_clone_ps(hps, (pfx + "vp"), 0, None, None)
    lim_b_nm = (pfx + "lb")
    lim2_nm = (pfx + "l2")
    pre_i0 = ([xa_air_mk_inst([[lim_b_nm, "i64"]], "l.val.bits", [nth(lim_pidx, tail(pp))], None, None, None)] if numberp(lim_pidx) else ([xa_air_mk_inst([[lim_b_nm, "i64"]], "l.val.bits", [lim_pidx], None, None, None)] if pairp(lim_pidx) else None))
    lim_src = ([sym("var"), lim_b_nm] if (not (lim_pidx is None)) else lim_op)
    pre_i1 = cons(
        xa_air_mk_inst([[lim2_nm, "i64"]], "l.sub", [lim_src, [sym("imm-i"), 8]], None, None, None),
        pre_i0
    )
    bc = xa_air_lv_fs_emit_bcasts(nth(0, sc), pfx, 0, pre_i1, {})
    pre_blk = xa_air_mk_blk(
        -1,
        pre_nm,
        head(pp),
        xa_air_list_to_vec(reverse(head(bc))),
        xa_air_mk_term("jump", [[sym("blk-ref"), vh_nm, tail(pp)]], None, None),
        None
    )
    vi_nm = (pfx + "vi")
    vc_nm = (pfx + "vc")
    vh_blk = xa_air_mk_blk(
        -1,
        vh_nm,
        head(vp),
        xa_air_list_to_vec(
            [
                xa_air_mk_inst([[vi_nm, "i64"]], "l.val.bits", [head(tail(vp))], None, None, None),
                xa_air_mk_inst(
                    [[vc_nm, "b1"]],
                    "l.lt",
                    [[sym("var"), vi_nm], [sym("var"), lim2_nm]],
                    None,
                    None,
                    None
                )
            ]
        ),
        xa_air_mk_term(
            "br",
            [[sym("var"), vc_nm], [sym("blk-ref"), vb_nm, None], [sym("blk-ref"), tail_nm, tail(vp)]],
            None,
            None
        ),
        ["loop-header"]
    )
    off_nm = (pfx + "of")
    msk_nm = (pfx + "mk")
    hit_nm = (pfx + "ht")
    vb0 = [
        xa_air_mk_inst(
            [[off_nm, "i64"]],
            "l.add",
            [[sym("var"), vi_nm], [sym("imm-i"), 11]],
            None,
            None,
            None
        )
    ]
    vbr = xa_air_lv_fs_emit_vbody(binsts, 0, al_len(binsts), pfx, off_nm, tail(bc), vb0)
    vb_is = reverse(
        cons(
            xa_air_mk_inst(
                [[hit_nm, "b1"]],
                "l.ne",
                [[sym("var"), msk_nm], [sym("imm-i"), (0 if al_truthy(exit_on_true) else 3)]],
                None,
                None,
                None
            ),
            cons(
                xa_air_mk_inst(
                    [[msk_nm, "i64"]],
                    "v.movemask",
                    [[sym("imm-type"), [sym("vec"), "f64", 2]], [sym("var"), tail(vbr)]],
                    None,
                    None,
                    None
                ),
                head(vbr)
            )
        )
    )
    hit_tgt = ([sym("blk-ref"), vhit_nm, None] if al_truthy(dir_ret) else [sym("blk-ref"), hnm, tail(vp)])
    vb_blk = xa_air_mk_blk(
        -1,
        vb_nm,
        None,
        xa_air_list_to_vec(vb_is),
        xa_air_mk_term("br", [[sym("var"), hit_nm], hit_tgt, [sym("blk-ref"), vs_nm, None]], None, None),
        None
    )
    vn_nm = (pfx + "vn")
    vnv_nm = (pfx + "nv")
    vs_blk = xa_air_mk_blk(
        -1,
        vs_nm,
        None,
        xa_air_list_to_vec(
            [
                xa_air_mk_inst(
                    [[vn_nm, "i64"]],
                    "l.add",
                    [[sym("var"), vi_nm], [sym("imm-i"), 16]],
                    None,
                    None,
                    None
                ),
                xa_air_mk_inst(
                    [[vnv_nm, "val"]],
                    "l.fix.word",
                    [[sym("var"), vn_nm]],
                    ["fix"],
                    None,
                    [["tag0", True]]
                )
            ]
        ),
        xa_air_mk_term(
            "jump",
            [[sym("blk-ref"), vh_nm, cons([sym("var"), vnv_nm], tail(tail(vp)))]],
            None,
            None
        ),
        None
    )
    hl0_nm = (pfx + "h0")
    his0_nm = (pfx + "hc")
    hd_nm = (pfx + "hd")
    hr_nm = (pfx + "hr")
    hrv_nm = (pfx + "hv")
    vhit_blk = (
        None
        if (not al_truthy(dir_ret))
        else xa_air_mk_blk(
            -1,
            vhit_nm,
            None,
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst(
                        [[hl0_nm, "i64"]],
                        "l.and",
                        [[sym("var"), msk_nm], [sym("imm-i"), 1]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        [[his0_nm, "b1"]],
                        "l.ne",
                        [[sym("var"), hl0_nm], [sym("imm-i"), (0 if al_truthy(exit_on_true) else 1)]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        [[hd_nm, "i64"]],
                        "l.select",
                        [[sym("var"), his0_nm], [sym("imm-i"), 0], [sym("imm-i"), 8]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        [[hr_nm, "i64"]],
                        "l.add",
                        [[sym("var"), vi_nm], [sym("var"), hd_nm]],
                        None,
                        None,
                        None
                    ),
                    xa_air_mk_inst(
                        [[hrv_nm, "val"]],
                        "l.fix.word",
                        [[sym("var"), hr_nm]],
                        ["fix"],
                        None,
                        [["tag0", True]]
                    )
                ]
            ),
            xa_air_mk_term("ret", [[sym("var"), hrv_nm]], None, None),
            None
        )
    )
    npblk = xa_air_mk_blk(
        -1,
        xa_air_blk_name(pblk),
        xa_air_blk_params(pblk),
        xa_air_blk_insts(pblk),
        xa_air_mk_term(
            xa_air_term_op(ptm),
            xa_air_lv_fs_redir_ops(xa_air_term_args(ptm), hnm, pre_nm, None),
            xa_air_term_src(ptm),
            xa_air_term_attrs(ptm)
        ),
        xa_air_blk_attrs(pblk)
    )
    extra = (
        [pre_blk, vh_blk, vb_blk, vs_blk, vhit_blk]
        if al_truthy(dir_ret)
        else [pre_blk, vh_blk, vb_blk, vs_blk]
    )
    nfn = xa_air_opt_rebuild_fn(fn, xa_air_opt_ll_splice_blks(blocks, 0, nb, pbi, npblk, extra, None))
    if al_truthy(xa_air_opt_loop_fn_ok_p(nfn)):
        if al_truthy(dir_ret):
            return xa_air_opt_l_cfg_dce(nfn)
        else:
            return nfn
    else:
        return fn

# Scan `blocks[i..nb)` for the first eligible `_lf` early-exit `f64` search loop and vectorize it.
# local
def xa_air_lv_fs_scan(blocks: list[Any], i: int, nb: int, blkidx, vt):
    if (i >= nb):
        return None
    else:
        sp = xa_air_lv_fs_match_hdr(blocks, i, nb, blkidx, vt)
        if (not (sp is None)):
            return sp
        else:
            return xa_air_lv_fs_scan(blocks, al_wrap((i + 1)), nb, blkidx, vt)

# Public 2-wide `(vec f64 2)` early-exit search loop vectorization pass for `-O2` AIR-L functions.
def xa_air_opt_lv_f64_search_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if (nb < 4):
        return fn
    else:
        sp = xa_air_lv_fs_scan(blocks, 0, nb, xa_air_fn_blkidx(fn), xa_air_fn_valtbl(fn))
        if (sp is None):
            return fn
        else:
            return xa_air_lv_fs_apply(fn, sp)

# Combined SIMD vectorization phase: runs `xa-air-opt-loop-vec-phase` plus 2-wide `f64` early-exit search vectorization.
def xa_air_opt_loop_vec_phase_all(fn, done, cnt, lim):
    pv0 = xa_air_opt_loop_vec_phase(fn, done, cnt, lim)
    if al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(nth(0, pv0)), "acr-preempt")):
        return pv0
    else:
        fs = xa_air_opt_lv_f64_search_fn(nth(0, pv0))
        if al_eq(fs, nth(0, pv0)):
            return pv0
        else:
            return [fs, nth(1, pv0), al_wrap((nth(2, pv0) + 1))]

# True when every instruction in AIR-L block `insts[i..n)` is call-free, allocation/write-free, and scalar
# (keeping call-free SIMD loops outlined preserves full XMM/v128 register availability in JIT callers with cold calls).
# local
def xa_air_l_inl_insts_ok_p(insts: list[Any], i: int, n: int, vt):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        info = xa_air_op_info(op)
        if ((not (info is None)) and
            (not al_truthy(xa_air_v_any_call_op_p(op))) and
            (not ((al_len(op) >= 2) and al_num_eq(al_at(op, 0), 118) and al_num_eq(al_at(op, 1), 46))) and
            (not al_equal(op, "l.alloca")) and
            (not al_equal(op, "l.clo.self")) and
            al_num_eq((nth(4, info) & 158), 0) and
            al_num_eq((nth(5, info) & 193), 0) and
            (not al_truthy(xa_air_v_has_fact_p(xa_air_inst_facts(ins), "unique"))) and
            (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(ins), vt)))):
            return xa_air_l_inl_insts_ok_p(insts, al_wrap((i + 1)), n, vt)
        else:
            return None

# Validate blocks `b..nb-1` of a post-loop single-caller pure read-only AIR-L leaf loop; return total insts or -1.
# local
def xa_air_l_inl_blks_ok(blocks: list[Any], b: int, nb: int, vt, blkidx, ni: int, nret: int):
    if (b >= nb):
        if (nret >= 1):
            return ni
        else:
            return -1
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        k = al_len(insts)
        ni1 = al_wrap((ni + k))
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        tas = (None if (tm is None) else xa_air_term_args(tm))
        tm_ok = (
            (
                (
                    (
                        True
                        if al_equal(top, "jump")
                        else (
                            True
                            if al_equal(top, "br")
                            else (
                                True
                                if al_equal(top, "switch")
                                else al_or(
                                    xa_air_opt_nonuser_trap_p(top, tas),
                                    lambda: (
                                        (xa_air_opt_licm_var_p(head(tas)) if al_num_eq(xa_list_len(tas), 1) else None)
                                        if al_equal(top, "ret")
                                        else None
                                    )
                                )
                            )
                        )
                    )
                    if al_truthy(xa_air_opt_h_inline_term_refs_valid_p(tas, blkidx))
                    else None
                )
                if (xa_air_term_attrs(tm) is None)
                else None
            )
            if (not (tm is None))
            else None
        )
        if ((ni1 <= 120) and
            al_truthy(tm_ok) and
            (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))) and
            al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_blk_params(blk), vt)) and
            al_truthy(xa_air_opt_ll_params_ok_p(xa_air_blk_params(blk))) and
            al_truthy(xa_air_l_inl_insts_ok_p(insts, 0, k, vt))):
            return xa_air_l_inl_blks_ok(blocks, al_wrap((b + 1)), nb, vt, blkidx, ni1, (al_wrap((nret + 1)) if al_equal(top, "ret") else nret))
        else:
            return -1

# Collect eligible post-loop single-caller pure read-only AIR-L leaf-loop candidates `nm -> (fn . ninsts)`.
# Note: relies on per-instruction `xa-air-l-inl-blks-ok` (zero calls/allocs/writes) rather than stale pre-fixpoint `effects`.
# local
def xa_air_l_inl_cands(fns, cnts, acc):
    if (fns is None):
        return acc
    else:
        fn = head(fns)
        nm = xa_air_fn_name(fn)
        attrs = xa_air_fn_attrs(fn)
        blocks = xa_air_fn_blocks(fn)
        nb = al_len(blocks)
        sites = (lambda c: (0 if (c is None) else c))(cnts.get(nm))
        ok0 = (
            (
                (
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "opt-size")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "wasm-compact")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "wproof-body")))) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "entry")))) and
                                    (
                                        al_bool((not al_truthy(xa_air_v_has_attr_p(attrs, "ffi-export")))) and
                                        (
                                            al_bool((not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(fn)))) and
                                            (
                                                al_bool(al_num_eq(xa_list_len(xa_air_fn_rets(fn)), 1)) and
                                                (
                                                    al_bool((nb >= 2)) and
                                                    (
                                                        al_bool((nb <= 24)) and
                                                        (
                                                            al_bool(al_num_eq(xa_list_len(xa_air_blk_params(blocks[0])), xa_list_len(xa_air_fn_params(fn)))) and
                                                            al_bool((not al_truthy(xa_air_opt_h_inline_acyclic_p(blocks, xa_air_fn_blkidx(fn)))))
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
                    if al_truthy(xa_air_opt_licm_tag_p(attrs, "loop-opt"))
                    else None
                )
                if al_equal(xa_air_fn_caps(fn), 0)
                else None
            )
            if (al_num_eq(sites, 1) or (al_num_eq(sites, 2) and (nb <= 8)))
            else None
        )
        ni = (
            xa_air_l_inl_blks_ok(blocks, 0, nb, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), 0, 0)
            if al_truthy(ok0)
            else -1
        )
        return xa_air_l_inl_cands(tail(fns), cnts, (map_put(acc, nm, cons(fn, ni)) if ((ni >= 0) and (al_num_eq(sites, 1) or (ni <= 40))) else acc))

# Inline single-caller pure read-only AIR-L leaf loops into `-O2` callers right before PWF.
def xa_air_opt_l_inline_ro_loop_fns(fns):
    cnts = xa_air_opt_ll_cnt_fns(fns, {})
    cands = xa_air_l_inl_cands(fns, cnts, {})
    if al_num_eq(al_len(cands), 0):
        return fns
    else:
        return xa_air_opt_ll_map_fns(fns, cands, None)

# True when block params `ps` (all fact-free) match edge args `args` in exact 1-to-1 `(var p)` order; returns reversed param names or nil.
def xa_air_opt_l_fwd_id_names(ps, args, acc):
    if ((ps is None) and (args is None)):
        return acc
    elif ((ps is None) or (args is None)):
        return None
    elif ((xa_air_v_param_facts(head(ps)) is None) and
        al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_equal(xa_air_v_op_arg1(head(args)), xa_air_v_param_name(head(ps)))):
        return xa_air_opt_l_fwd_id_names(tail(ps), tail(args), cons(xa_air_v_param_name(head(ps)), acc))
    else:
        return None

# Detects an empty non-entry/non-handler/non-loop-header block forwarding its `k >= 1` fact-free params verbatim to `T`,
# returning `(cons (cons 'fwd-id (cons k T)) param-names)` for single-use checking, else nil.
def xa_air_opt_l_fwd_id_cand(blk):
    bparams = xa_air_blk_params(blk)
    binsts = xa_air_blk_insts(blk)
    if (al_num_eq(xa_air_blk_id(blk), 0) or (bparams is None) or (not al_num_eq(al_len(binsts), 0))):
        return None
    else:
        term = xa_air_blk_term(blk)
        battrs = xa_air_blk_attrs(blk)
        targs = (None if (term is None) else xa_air_term_args(term))
        if ((not (term is None)) and
            (xa_air_term_attrs(term) is None) and
            al_truthy((lambda top: al_equal((top if stringp(top) else str(top)), "jump"))(xa_air_term_op(term))) and
            pairp(targs) and
            (tail(targs) is None) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "handler"))) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header")))):
            tgt = head(targs)
            if (al_eq(xa_air_v_op_tag(tgt), sym("blk-ref")) and
                (not al_equal(xa_air_v_op_arg1(tgt), xa_air_blk_name(blk)))):
                pns = xa_air_opt_l_fwd_id_names(bparams, xa_air_v_op_arg2(tgt), None)
                if (pns is None):
                    return None
                else:
                    return cons(cons(sym("fwd-id"), cons(xa_list_len(pns), xa_air_v_op_arg1(tgt))), pns)
            else:
                return None
        else:
            return None

# Finds a branch-join shape and its required single-use names before scanning any uses.
def xa_air_opt_l_cbr_candidate(blk):
    bparams = xa_air_blk_params(blk)
    insts = xa_air_blk_insts(blk)
    if (al_num_eq(xa_air_blk_id(blk), 0) or
        (not pairp(bparams)) or
        pairp(tail(bparams)) or
        (al_len(insts) > 2)):
        return None
    else:
        bname = xa_air_blk_name(blk)
        battrs = xa_air_blk_attrs(blk)
        term = xa_air_blk_term(blk)
        if ((not (term is None)) and
            al_truthy((lambda top: al_equal((top if stringp(top) else str(top)), "br"))(xa_air_term_op(term))) and
            pairp(xa_air_term_args(term)) and
            pairp(tail(xa_air_term_args(term))) and
            pairp(tail(tail(xa_air_term_args(term)))) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "handler"))) and
            (not al_truthy(xa_air_opt_tags_has_p(battrs, "loop-header")))):
            targs = xa_air_term_args(term)
            c_op = nth(0, targs)
            t_ref = nth(1, targs)
            f_ref = nth(2, targs)
            if (al_eq(xa_air_v_op_tag(c_op), sym("var")) and
                al_eq(xa_air_v_op_tag(t_ref), sym("blk-ref")) and
                al_eq(xa_air_v_op_tag(f_ref), sym("blk-ref")) and
                (not al_equal(xa_air_v_op_arg1(t_ref), bname)) and
                (not al_equal(xa_air_v_op_arg1(f_ref), bname))):
                p = xa_air_v_param_name(head(bparams))
                pty = str(xa_air_v_param_type(head(bparams)))
                cname = xa_air_v_op_arg1(c_op)
                ni = al_len(insts)
                if (al_num_eq(ni, 0) and al_equal(pty, "b1") and al_equal(cname, p)):
                    return cons([sym("b1-direct"), t_ref, f_ref], [p])
                elif (al_num_eq(ni, 2) and al_equal(pty, "val")):
                    i0 = insts[0]
                    i1 = insts[1]
                    d0s = xa_air_inst_dsts(i0)
                    d1s = xa_air_inst_dsts(i1)
                    if (al_equal(str(xa_air_inst_op(i0)), "l.val.bits") and
                        pairp(d0s) and
                        (tail(d0s) is None) and
                        al_equal(str(xa_air_v_param_type(head(d0s))), "i64") and
                        al_equal(xa_air_inst_args(i0), [[sym("var"), p]]) and
                        pairp(d1s) and
                        (tail(d1s) is None) and
                        al_equal(xa_air_v_dst_name(head(d1s)), cname)):
                        v1 = xa_air_v_dst_name(head(d0s))
                        op1 = str(xa_air_inst_op(i1))
                        eq7v = xa_air_opt_match_eq7_var(op1, xa_air_inst_args(i1))
                        if al_equal(eq7v, v1):
                            return cons(
                                [(sym("val-is-nil") if al_equal(op1, "l.eq") else sym("val-not-nil")), t_ref, f_ref],
                                [p, v1, cname]
                            )
                        else:
                            return None
                    else:
                        return None
                else:
                    return None
            else:
                return None
        else:
            return None

# Tests only the SSA names whose single-use status matters for a threading candidate.
def xa_air_opt_l_cbr_single_uses_p(names, uses_m):
    return (
        True
        if (names is None)
        else (
            xa_air_opt_l_cbr_single_uses_p(tail(names), uses_m)
            if al_equal(uses_m.get(head(names)), 1)
            else None
        )
    )

# True when an AIR fact list proves a static vector lookup-table kind (`vec` or packed typed vector).
# local
def xa_air_opt_licm_vec_kind_p(facts):
    if (facts is None):
        return None
    elif (pairp(head(facts)) and
        al_equal(head(head(facts)), "kind") and
        pairp(tail(head(facts))) and
        al_equal(nth(1, head(facts)), "vec")):
        return True
    else:
        return xa_air_opt_licm_vec_kind_p(tail(facts))

# True for a static data-section string or vector LUT constant `(h.const (data sym))` (2 insns on x86-64, 3 on AArch64);
# never matches boxed `f64` data constants so branchless `fabs` and cold-path box-sinking patterns stay intact.
def xa_air_opt_licm_dconst_p(ins):
    dsts = xa_air_inst_dsts(ins)
    args = xa_air_inst_args(ins)
    facts = xa_air_inst_facts(ins)
    return (
        (
            (
                (
                    (
                        (
                            al_or(
                                xa_air_opt_licm_str_kind_p(facts),
                                lambda: al_or(xa_air_opt_licm_vec_kind_p(facts), lambda: xa_air_opt_licm_pvec_kind_p(facts))
                            )
                            if al_eq(xa_air_v_op_tag(head(args)), sym("imm-data"))
                            else None
                        )
                        if (tail(args) is None)
                        else None
                    )
                    if pairp(args)
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "h.const")
                else None
            )
            if al_equal(nth(1, head(dsts)), "val")
            else None
        )
        if pairp(dsts)
        else None
    )

# True when `ins` is a static lookup-table string (`(attr slen N)` with `N >= 128`) worth hoisting past cold safepoints.
# local
def xa_air_opt_licm_lut_str_p(ins):
    sl = xa_air_opt_kb_attr_int(xa_air_inst_attrs(ins), "slen")
    return (al_bool((not (sl is None))) and al_bool((sl >= 128)))

# True when candidate `c` in a non-cold block is worth hoisting on its own under the register-pressure budget.
def xa_air_opt_licm_want_p(c, skip_p, cx):
    return (
        (
            al_or(
                (
                    (xa_air_opt_licm_fconst_p(c) if (not al_truthy(cx[10])) else None)
                    if (not al_truthy(cx[5]))
                    else None
                ),
                lambda: (
                    (True if ((not al_truthy(cx[5])) and (not al_truthy(cx[10]))) else xa_air_opt_licm_lut_str_p(c))
                    if al_truthy(xa_air_opt_licm_dconst_p(c))
                    else None
                )
            )
            if (not al_truthy(skip_p))
            else None
        )
        if (not (c is None))
        else None
    )

# Counts non-cold blocks/insts and total blocks against LICM's small-loop pressure-measurement bound.
def xa_air_opt_licm_small_hot_p(bids, bm, blocks, nb: int, ni: int):
    return xa_air_opt_licm_small_hot_loop(bids, bm, blocks, nb, ni, 0)

# Tail-recursive bound check: hot_blks <= 64, hot_insts <= 700, total_blks <= 220 (covers unrolled LUT loops like base64).
# local
def xa_air_opt_licm_small_hot_loop(bids, bm, blocks, nb: int, ni: int, tot: int):
    if ((nb > 64) or (ni > 700) or (tot > 220)):
        return None
    elif (bids is None):
        return True
    elif al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, head(bids))), "cold")):
        return xa_air_opt_licm_small_hot_loop(tail(bids), bm, blocks, nb, ni, al_wrap((tot + 1)))
    else:
        return xa_air_opt_licm_small_hot_loop(tail(bids), bm, blocks, al_wrap((nb + 1)), al_wrap((ni + al_len(bm.get(head(bids))))), al_wrap((tot + 1)))

# Records zero-cost `l.val.bits` and `l.fix.word` copy aliases of one block's staying instructions into `amap`.
# local
def xa_air_opt_licm_alias_insts(insts: list[Any], i: int, n: int, hs, amap):
    if (i >= n):
        return amap
    else:
        ins = al_vec_ref(insts, i)
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        ok = (
            (
                (
                    (
                        ((xa_air_opt_licm_var_p(head(args)) if (tail(args) is None) else None) if pairp(args) else None)
                        if (al_equal(op, "l.val.bits") or al_equal(op, "l.fix.word"))
                        else None
                    )
                    if (tail(dsts) is None)
                    else None
                )
                if pairp(dsts)
                else None
            )
            if (not al_truthy(xa_air_opt_licm_moved_p(ins, hs)))
            else None
        )
        if (not al_truthy(ok)):
            return xa_air_opt_licm_alias_insts(insts, al_wrap((i + 1)), n, hs, amap)
        else:
            dn = nth(0, head(dsts))
            sn = nth(1, head(args))
            return xa_air_opt_licm_alias_insts(insts, al_wrap((i + 1)), n, hs, (amap if (al_equal(dn, sn) or (dn in amap)) else map_put(amap, dn, [sym("var"), sn])))

# Builds a pressure-estimation alias map layering zero-cost `val.bits`/`fix.word` copies onto `msub`.
def xa_air_opt_licm_alias_map(bids, bm, blocks, hs, msub):
    if (bids is None):
        return msub
    else:
        b = head(bids)
        return xa_air_opt_licm_alias_map(tail(bids), bm, blocks, hs, (
            msub
            if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "cold"))
            else (lambda iv: xa_air_opt_licm_alias_insts(iv, 0, al_len(iv), hs, msub))(bm.get(b))
        ))

# True when any instruction in `insts[i..n)` reads SSA variable `dn` (resolved through `msub`).
# local
def xa_air_opt_licm_insts_read_p(insts: list[Any], i: int, n: int, dn, msub) -> bool:
    if (i >= n):
        return None
    elif al_truthy(xa_air_opt_licm_vars_has_p(xa_air_opt_licm_term_vars(xa_air_inst_args(al_vec_ref(insts, i)), None), dn, msub)):
        return True
    else:
        return xa_air_opt_licm_insts_read_p(insts, al_wrap((i + 1)), n, dn, msub)

# True when any name in `vs` resolves through `msub` to `dn`.
# local
def xa_air_opt_licm_vars_has_p(vs, dn, msub) -> bool:
    if (vs is None):
        return None
    elif al_equal(xa_air_opt_licm_resolve(head(vs), msub, 0), dn):
        return True
    else:
        return xa_air_opt_licm_vars_has_p(tail(vs), dn, msub)

# Counts distinct non-cold loop blocks reading `dn` (capped at 3).
# local
def xa_air_opt_licm_use_blks(dn, bids, bm, blocks, msub, cnt: int) -> int:
    if ((bids is None) or (cnt >= 3)):
        return cnt
    else:
        b = head(bids)
        blk = al_vec_ref(blocks, b)
        if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")):
            return xa_air_opt_licm_use_blks(dn, tail(bids), bm, blocks, msub, cnt)
        else:
            iv = bm.get(b)
            tm = xa_air_blk_term(blk)
            hit = al_or(
                xa_air_opt_licm_insts_read_p(iv, 0, al_len(iv), dn, msub),
                lambda: (
                    xa_air_opt_licm_vars_has_p(xa_air_opt_licm_term_vars(xa_air_term_args(tm), None), dn, msub)
                    if (not (tm is None))
                    else None
                )
            )
            return xa_air_opt_licm_use_blks(dn, tail(bids), bm, blocks, msub, (al_wrap((cnt + 1)) if al_truthy(hit) else cnt))

# Promotes optional length loads that either merge >= 2 duplicate loads or are already live across >= 3 non-cold blocks.
def xa_air_opt_licm_trim_opt(us, groups, subst, opt, bids, bm, cx):
    if al_num_eq(al_len(opt), 0):
        return opt
    else:
        return xa_air_opt_licm_trim_opt_loop(us, groups, xa_air_opt_licm_merge_subst(subst, cx[8]), opt, bids, bm, cx[4])

# Counts total operand references to `dn` (resolved through `msub`) in `insts[i..n)` up to cap `lim`.
# local
def xa_air_opt_licm_insts_rcnt(insts: list[Any], i: int, n: int, dn, msub, cnt: int, lim: int) -> int:
    if ((i >= n) or (cnt >= lim)):
        return cnt
    else:
        return xa_air_opt_licm_insts_rcnt(insts, al_wrap((i + 1)), n, dn, msub, xa_air_opt_licm_vars_cnt(xa_air_opt_licm_term_vars(xa_air_inst_args(al_vec_ref(insts, i)), None), dn, msub, cnt, lim), lim)

# Counts names in `vs` resolving through `msub` to `dn`, stopping at `lim`.
# local
def xa_air_opt_licm_vars_cnt(vs, dn, msub, cnt: int, lim: int) -> int:
    if ((vs is None) or (cnt >= lim)):
        return cnt
    elif al_equal(xa_air_opt_licm_resolve(head(vs), msub, 0), dn):
        return xa_air_opt_licm_vars_cnt(tail(vs), dn, msub, al_wrap((cnt + 1)), lim)
    else:
        return xa_air_opt_licm_vars_cnt(tail(vs), dn, msub, cnt, lim)

# Counts total non-cold loop reads of `dn` up to cap `lim`.
# local
def xa_air_opt_licm_use_cnt(dn, bids, bm, blocks, msub, cnt: int, lim: int) -> int:
    if ((bids is None) or (cnt >= lim)):
        return cnt
    else:
        b = head(bids)
        blk = al_vec_ref(blocks, b)
        if al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(blk), "cold")):
            return xa_air_opt_licm_use_cnt(dn, tail(bids), bm, blocks, msub, cnt, lim)
        else:
            iv = bm.get(b)
            return xa_air_opt_licm_use_cnt(dn, tail(bids), bm, blocks, msub, xa_air_opt_licm_insts_rcnt(iv, 0, al_len(iv), dn, msub, cnt, lim), lim)

# Tail-recursive walk backing `xa-air-opt-licm-trim-opt`.
# local
def xa_air_opt_licm_trim_opt_loop(us, groups, msub, opt, bids, bm, blocks):
    if ((us is None) or al_num_eq(al_len(opt), 0)):
        return opt
    else:
        ins = head(us)
        dn = nth(0, head(xa_air_inst_dsts(ins)))
        in_opt = al_bool((dn in opt))
        ld_p = (
            al_eq(xa_air_opt_licm_op_class(xa_air_opt_licm_opstr(xa_air_inst_op(ins))), sym("load"))
            if al_truthy(in_opt)
            else None
        )
        lut_p = (
            (
                (xa_air_opt_licm_lut_str_p(ins) if al_truthy(xa_air_opt_licm_dconst_p(ins)) else None)
                if (not al_truthy(ld_p))
                else None
            )
            if al_truthy(in_opt)
            else None
        )
        promo = al_or(
            (
                (
                    pairp(groups.get(dn)) or
                    al_bool((xa_air_opt_licm_use_blks(dn, bids, bm, blocks, msub, 0) >= 3))
                )
                if al_truthy(ld_p)
                else None
            ),
            lambda: (
                al_bool((xa_air_opt_licm_use_cnt(dn, bids, bm, blocks, msub, 0, 4) >= 4))
                if al_truthy(lut_p)
                else None
            )
        )
        return xa_air_opt_licm_trim_opt_loop(tail(us), groups, msub, (map_del(opt, dn) if al_truthy(promo) else opt), bids, bm, blocks)

# True when `xnm` is a provably narrow `i64` (`|x| <= 2^50`) so `(x << 3) + 8*k` (|8*k| <= 2^40) never wraps `i64`.
# local
def xa_air_opt_l_narrow50_p(xnm, valtbl, blocks, depth: int) -> bool:
    if (depth >= 3):
        return None
    else:
        ent = valtbl.get(xnm)
        dty = (str(nth(1, ent)) if (pairp(ent) and (not (nth(1, ent) is None))) else "")
        dop = (str(nth(5, ent)) if (pairp(ent) and (not (nth(5, ent) is None))) else "")
        if (not al_equal(dty, "i64")):
            return None
        elif (al_equal(dop, "l.sext") or al_equal(dop, "l.zext")):
            site = xa_air_opt_licm_site(xnm, valtbl, blocks)
            sargs = (
                xa_air_inst_args(nth(1, site))
                if ((not (site is None)) and (not (nth(1, site) is None)))
                else None
            )
            src_op = (nth(1, sargs) if (pairp(sargs) and al_eq(xa_air_v_op_tag(head(sargs)), sym("imm-type")) and pairp(tail(sargs))) else (head(sargs) if pairp(sargs) else None))
            sw = (0 if (src_op is None) else xa_air_opt_kb_width(xa_air_v_op_type(src_op, valtbl)))
            return (al_bool((sw > 0)) and al_bool((sw <= 32)))
        elif al_equal(dop, "l.and"):
            site = xa_air_opt_licm_site(xnm, valtbl, blocks)
            sargs = (
                xa_air_inst_args(nth(1, site))
                if ((not (site is None)) and (not (nth(1, site) is None)))
                else None
            )
            return (
                pairp(sargs) and
                (
                    pairp(tail(sargs)) and
                    (
                        (
                            al_eq(xa_air_v_op_tag(nth(0, sargs)), sym("imm-i")) and
                            (
                                al_bool((xa_air_v_op_arg1(nth(0, sargs)) >= 0)) and
                                al_bool((xa_air_v_op_arg1(nth(0, sargs)) <= 1125899906842624))
                            )
                        ) or
                        (
                            al_eq(xa_air_v_op_tag(nth(1, sargs)), sym("imm-i")) and
                            (
                                al_bool((xa_air_v_op_arg1(nth(1, sargs)) >= 0)) and
                                al_bool((xa_air_v_op_arg1(nth(1, sargs)) <= 1125899906842624))
                            )
                        )
                    )
                )
            )
        elif al_equal(dop, "l.sar"):
            site = xa_air_opt_licm_site(xnm, valtbl, blocks)
            sargs = (
                xa_air_inst_args(nth(1, site))
                if ((not (site is None)) and (not (nth(1, site) is None)))
                else None
            )
            return (
                (
                    al_or(
                        (
                            (
                                al_bool(((xa_air_v_op_arg1(nth(1, sargs)) & 63) >= 13))
                                if al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, sargs))))
                                else None
                            )
                            if al_eq(xa_air_v_op_tag(nth(1, sargs)), sym("imm-i"))
                            else None
                        ),
                        lambda: (
                            xa_air_opt_l_narrow50_p(xa_air_v_op_arg1(nth(0, sargs)), valtbl, blocks, al_wrap((depth + 1)))
                            if al_eq(xa_air_v_op_tag(nth(0, sargs)), sym("var"))
                            else None
                        )
                    )
                    if pairp(tail(sargs))
                    else None
                )
                if pairp(sargs)
                else None
            )
        elif al_equal(dop, "l.shr"):
            site = xa_air_opt_licm_site(xnm, valtbl, blocks)
            sargs = (
                xa_air_inst_args(nth(1, site))
                if ((not (site is None)) and (not (nth(1, site) is None)))
                else None
            )
            return (
                (
                    (
                        (
                            al_bool(((xa_air_v_op_arg1(nth(1, sargs)) & 63) >= 14))
                            if al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, sargs))))
                            else None
                        )
                        if al_eq(xa_air_v_op_tag(nth(1, sargs)), sym("imm-i"))
                        else None
                    )
                    if pairp(tail(sargs))
                    else None
                )
                if pairp(sargs)
                else None
            )
        else:
            return None

# Extended `(l.sar (l.add (l.shl x 3) 8*k) 3)` -> `(l.add x k)` matcher for narrow50 `x` (sext/zext, masked, shifted).
def xa_air_opt_l_match_sar3_add_ext(a0, def_m, valtbl, blocks):
    if (not al_eq(xa_air_v_op_tag(a0), sym("var"))):
        return None
    else:
        da = def_m.get(xa_air_v_op_arg1(a0))
        if (not (pairp(da) and
            al_eq(head(da), sym("add-imm")) and
            al_eq(xa_air_v_op_tag(nth(1, da)), sym("var")))):
            return None
        else:
            k8 = nth(2, da)
            ds = def_m.get(xa_air_v_op_arg1(nth(1, da)))
            if (numberp(k8) and
                (not f64p(k8)) and
                al_num_eq((k8 % 8), 0) and
                (k8 >= -1099511627776) and
                (k8 <= 1099511627775) and
                pairp(ds) and
                al_eq(head(ds), sym("shl")) and
                al_num_eq(nth(2, ds), 3) and
                al_eq(xa_air_v_op_tag(nth(1, ds)), sym("var")) and
                al_truthy(xa_air_opt_l_narrow50_p(xa_air_v_op_arg1(nth(1, ds)), valtbl, blocks, 0))):
                return cons(nth(1, ds), al_div(k8, 8))
            else:
                return None

# True when `op` is a shift-factorable modular `i64` binary op (`l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`).
# local
def xa_air_opt_sf_op_p(op) -> bool:
    return (
        al_equal(op, "l.or") or
        (
            al_equal(op, "l.and") or
            (al_equal(op, "l.xor") or (al_equal(op, "l.add") or al_equal(op, "l.sub")))
        )
    )

# Returns true when any block in `blocks[b..nb)` has an `l.shl` instruction (cross-block factoring candidate).
# local
def xa_air_opt_sf_has_cand_p(blocks: list[Any], b: int, nb: int) -> bool:
    if (b >= nb):
        return None
    elif al_truthy((
        lambda iv:
            xa_air_opt_sf_has_shl_is(iv, 0, al_len(iv))
    )(xa_air_blk_insts(al_vec_ref(blocks, b)))):
        return True
    else:
        return xa_air_opt_sf_has_cand_p(blocks, al_wrap((b + 1)), nb)

# local
def xa_air_opt_sf_has_shl_is(insts: list[Any], i: int, n: int) -> bool:
    if (i >= n):
        return None
    elif al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(insts, i))), "l.shl"):
        return True
    else:
        return xa_air_opt_sf_has_shl_is(insts, al_wrap((i + 1)), n)

# Collect SSA vars that feed a `l.sar _ 3` (directly or through pure `sf-op` chains) in reverse-RPO.
# local
def xa_air_opt_sf_sar3_uses(rrpo, blocks: list[Any], acc):
    if (rrpo is None):
        return acc
    else:
        iv = xa_air_blk_insts(al_vec_ref(blocks, head(rrpo)))
        return xa_air_opt_sf_sar3_uses(tail(rrpo), blocks, xa_air_opt_sf_sar3_is(iv, al_wrap((al_len(iv) - 1)), acc))

# Counts direct `(l.sar v 3)` uses and propagates transitive shift-factor demand backward over one block.
# local
def xa_air_opt_sf_sar3_is(insts: list[Any], i: int, acc):
    if (i < 0):
        return acc
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        d0 = (xa_air_v_dst_name(head(dsts)) if (pairp(dsts) and (tail(dsts) is None)) else None)
        acc1 = ((
            lambda vn:
                (lambda c: map_put(acc, vn, (al_wrap((c + 1)) if numberp(c) else 1)))(acc.get(vn))
        )(xa_air_v_op_arg1(nth(0, args))) if (al_equal(op, "l.sar") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_equal(nth(1, args), [sym("imm-i"), 3])) else ((
            lambda a0:
                (
                    lambda a1:
                        (
                            lambda m1:
                                (map_put(m1, xa_air_v_op_arg1(a1), True) if al_eq(xa_air_v_op_tag(a1), sym("var")) else m1)
                        )((map_put(acc, xa_air_v_op_arg1(a0), True) if al_eq(xa_air_v_op_tag(a0), sym("var")) else acc))
                )(nth(1, args))
        )(nth(0, args)) if ((not (d0 is None)) and
            (d0 in acc) and
            al_truthy(xa_air_opt_sf_op_p(op)) and
            pairp(args) and
            pairp(tail(args))) else acc))
        return xa_air_opt_sf_sar3_is(insts, al_wrap((i - 1)), acc1)

# Looks up an SSA variable's whole-function use count, returning 0 when absent.
# local
def xa_air_opt_sf_uses(uses_m, vn) -> int:
    c = uses_m.get(vn)
    if (c is None):
        return 0
    else:
        return c

# Updates `fit61-m` (and `fit60-m` via 2nd map) for one `i64` instruction whose output provably fits signed 61 bits (or ±2^58).
# local
def xa_air_opt_sf_track_fit61(d0, op, args, valtbl, fit61_m, fit60_m, lt_m, ge0_m):
    f61 = (map_put(fit61_m, d0, True) if (al_equal(op, "l.ctz") or al_equal(op, "l.clz") or al_equal(op, "l.popcnt")) else ((
        lambda s:
            (
                lambda sty:
                    (
                        map_put(fit61_m, d0, True)
                        if (al_equal(sty, "b1") or al_equal(sty, "i8") or al_equal(sty, "i16") or al_equal(sty, "i32"))
                        else fit61_m
                    )
            )(("" if (s is None) else str(xa_air_v_op_type(s, valtbl))))
    )((
            nth(1, args)
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            else head(args)
        )) if al_equal(op, "l.zext") else ((
        lambda s:
            (
                lambda sty:
                    (
                        map_put(fit61_m, d0, True)
                        if (al_equal(sty, "i8") or al_equal(sty, "i16") or al_equal(sty, "i32"))
                        else fit61_m
                    )
            )(("" if (s is None) else str(xa_air_v_op_type(s, valtbl))))
    )((
            nth(1, args)
            if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type")))
            else head(args)
        )) if al_equal(op, "l.sext") else ((
        lambda a0, a1:
            (
                map_put(fit61_m, d0, True)
                if ((al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(a1))) and
                        ((xa_air_v_op_arg1(a1) & 63) >= 3)) or
                    al_truthy(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl)))
                else fit61_m
            )
    )(nth(0, args), nth(1, args)) if (al_equal(op, "l.sar") and pairp(args) and pairp(tail(args))) else (map_put(fit61_m, d0, True) if (al_equal(op, "l.shr") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, args)))) and
        ((xa_air_v_op_arg1(nth(1, args)) & 63) >= 4)) else ((
        lambda a0, a1:
            (
                map_put(fit61_m, d0, True)
                if ((al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                        (xa_air_v_op_arg1(a0) >= 0) and
                        (xa_air_v_op_arg1(a0) <= 1152921504606846975)) or
                    (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                        (xa_air_v_op_arg1(a1) >= 0) and
                        (xa_air_v_op_arg1(a1) <= 1152921504606846975)) or
                    (al_truthy(xa_air_opt_l_op_fit61_p(a0, fit61_m, valtbl)) and
                        al_truthy(xa_air_opt_l_op_fit61_p(a1, fit61_m, valtbl))))
                else fit61_m
            )
    )(nth(0, args), nth(1, args)) if (al_equal(op, "l.and") and pairp(args) and pairp(tail(args))) else (map_put(fit61_m, d0, True) if ((al_equal(op, "l.or") or al_equal(op, "l.xor")) and
        pairp(args) and
        pairp(tail(args)) and
        al_truthy(xa_air_opt_l_op_fit61_p(nth(0, args), fit61_m, valtbl)) and
        al_truthy(xa_air_opt_l_op_fit61_p(nth(1, args), fit61_m, valtbl))) else ((
        lambda a0:
            (
                lambda a1:
                    (
                        lambda sp:
                            (
                                lambda v:
                                    (
                                        lambda k:
                                            (map_put(fit61_m, d0, True) if ((not (v is None)) and
                                                (not (k is None)) and
                                                (v in fit60_m) and
                                                (k >= -1048576) and
                                                (k <= 1048576)) else (map_put(fit61_m, d0, True) if ((not al_truthy(sp)) and
                                                (not (v is None)) and
                                                (not (k is None)) and
                                                (k >= 1) and
                                                al_truthy((lambda lm: (numberp(lm) and al_bool((k <= lm))))(lt_m.get(v)))) else (map_put(fit61_m, d0, True) if (al_truthy(sp) and
                                                (not (v is None)) and
                                                (not (k is None)) and
                                                (k >= 1) and
                                                (k <= 64) and
                                                (v in ge0_m)) else fit61_m)))
                                    )((
                                            xa_air_v_op_arg1(a1)
                                            if (al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                                                al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1))))
                                            else None
                                        ))
                            )((xa_air_v_op_arg1(a0) if al_eq(xa_air_v_op_tag(a0), sym("var")) else None))
                    )(al_equal(op, "l.sub"))
            )(nth(1, args))
    )(nth(0, args)) if ((al_equal(op, "l.add") or al_equal(op, "l.sub")) and pairp(args) and pairp(tail(args))) else fit61_m))))))))
    f60 = ((map_put(fit60_m, d0, True) if (d0 in f61) else fit60_m) if (al_equal(op, "l.ctz") or
        al_equal(op, "l.clz") or
        al_equal(op, "l.popcnt") or
        al_equal(op, "l.sext") or
        al_equal(op, "l.zext")) else (map_put(fit60_m, d0, True) if (al_equal(op, "l.and") and
        pairp(args) and
        pairp(tail(args)) and
        ((al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) and
                (xa_air_v_op_arg1(nth(0, args)) >= 0) and
                (xa_air_v_op_arg1(nth(0, args)) <= 288230376151711743)) or
            (al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                (xa_air_v_op_arg1(nth(1, args)) >= 0) and
                (xa_air_v_op_arg1(nth(1, args)) <= 288230376151711743)))) else (map_put(fit60_m, d0, True) if (al_equal(op, "l.sar") and
        pairp(args) and
        pairp(tail(args)) and
        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
        al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, args)))) and
        ((xa_air_v_op_arg1(nth(1, args)) & 63) >= 6)) else fit60_m)))
    return cons(f61, f60)

# True when `d0` (result of factoring an immediate across `l.shl _ k`) reaches a same-block cancellation (`l.sar 3`,
# `l.eq`/`l.ne 0`, `l.loadx` for `k=2,3`, or a shifted binary combine), preventing no-op rewrites like `(x<<3)-8 -> (x-1)<<3`.
# local
def xa_air_opt_sf_imm_pays_p(insts: list[Any], i: int, n: int, d0, k: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        if (not al_truthy(xa_air_opt_l_dp_noncall_nogc_p(op, attrs))):
            return None
        elif (al_equal(op, "l.sar") and
            al_num_eq(k, 3) and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(0, args)), d0) and
            al_equal(nth(1, args), [sym("imm-i"), 3])):
            return True
        elif ((al_equal(op, "l.eq") or al_equal(op, "l.ne")) and
            al_num_eq(k, 3) and
            pairp(args) and
            pairp(tail(args)) and
            ((al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, args)), d0) and
                    al_equal(nth(1, args), [sym("imm-i"), 0])) or
                (al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, args)), d0) and
                    al_equal(nth(0, args), [sym("imm-i"), 0])))):
            return True
        elif (al_equal(op, "l.loadx") and
            (al_num_eq(k, 2) or al_num_eq(k, 3)) and
            (xa_list_len(args) >= 4) and
            al_eq(xa_air_v_op_tag(nth(2, args)), sym("var")) and
            al_equal(xa_air_v_op_arg1(nth(2, args)), d0) and
            al_equal(nth(3, args), [sym("imm-i"), 1])):
            return True
        elif (al_truthy(xa_air_opt_sf_op_p(op)) and
            (attrs is None) and
            pairp(args) and
            pairp(tail(args)) and
            ((al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(0, args)), d0)) or
                (al_eq(xa_air_v_op_tag(nth(1, args)), sym("var")) and
                    al_equal(xa_air_v_op_arg1(nth(1, args)), d0)))):
            dsts = xa_air_inst_dsts(ins)
            if (pairp(dsts) and (tail(dsts) is None)):
                a0 = nth(0, args)
                a1 = nth(1, args)
                if (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_eq(xa_air_v_op_tag(a1), sym("var"))):
                    return xa_air_opt_sf_def_shl_k_p(insts, 0, n, xa_air_v_op_arg1((a1 if al_equal(xa_air_v_op_arg1(a0), d0) else a0)), k)
                else:
                    return xa_air_opt_sf_imm_pays_p(insts, al_wrap((i + 1)), n, xa_air_v_dst_name(head(dsts)), k)
            else:
                return None
        else:
            return xa_air_opt_sf_imm_pays_p(insts, al_wrap((i + 1)), n, d0, k)

# True when `o` is defined in `insts[i..n)` by `(l.shl _ (i k))`: only a genuinely shifted partner makes a combine pay
# (a combine with a tagged word would reassociate `(x<<k) - c` into a form whose tag0 result no checker can prove).
# local
def xa_air_opt_sf_def_shl_k_p(insts: list[Any], i: int, n: int, o, k: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (pairp(ds) and (tail(ds) is None) and al_equal(xa_air_v_dst_name(head(ds)), o)):
            return (
                al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.shl") and
                (pairp(as_) and (pairp(tail(as_)) and al_equal(nth(1, as_), [sym("imm-i"), k])))
            )
        else:
            return xa_air_opt_sf_def_shl_k_p(insts, al_wrap((i + 1)), n, o, k)

# Matches `(= (d0 i64) (op a0 a1))` for shift factoring: returns `('bin x y k)` or `('imm-r x c2 k)` or `('imm-l c2 y k)` or nil.
# local
def xa_air_opt_sf_match_bit(d0, op, a0, a1, uses_m, shl_m, sar3_m, insts, i: int, n: int):
    t0 = xa_air_v_op_tag(a0)
    t1 = xa_air_v_op_tag(a1)
    v0 = (xa_air_v_op_arg1(a0) if al_eq(t0, sym("var")) else None)
    v1 = (xa_air_v_op_arg1(a1) if al_eq(t1, sym("var")) else None)
    s0 = (None if (v0 is None) else shl_m.get(v0))
    s1 = (None if (v1 is None) else shl_m.get(v1))
    ud = xa_air_opt_sf_uses(uses_m, d0)
    sc = sar3_m.get(d0)
    all_sar3 = (al_bool((ud >= 1)) and (numberp(sc) and al_bool(al_num_eq(sc, ud))))
    if ((not (s0 is None)) and (not (s1 is None)) and al_num_eq(tail(s0), tail(s1))):
        u0 = xa_air_opt_sf_uses(uses_m, v0)
        u1 = xa_air_opt_sf_uses(uses_m, v1)
        if (((u0 <= 1) and (u1 <= 1)) or
            (((u0 <= 1) or (u1 <= 1)) and (ud <= 1)) or
            (al_num_eq(tail(s0), 3) and al_truthy(all_sar3))):
            return [sym("bin"), head(s0), head(s1), tail(s0)]
        else:
            return None
    elif ((not (s0 is None)) and
        al_eq(t1, sym("imm-i")) and
        ((al_num_eq(tail(s0), 3) and (al_truthy(all_sar3) or ((ud <= 1) and (d0 in sar3_m)))) or
            ((ud <= 1) and
                (xa_air_opt_sf_uses(uses_m, v0) <= 1) and
                al_truthy(xa_air_opt_sf_imm_pays_p(insts, al_wrap((i + 1)), n, d0, tail(s0)))))):
        c = xa_air_v_op_arg1(a1)
        k = tail(s0)
        if (al_truthy(xa_air_opt_kb_word_p(c)) and al_num_eq((c % xa_air_opt_kb_pow2(k)), 0)):
            return [sym("imm-r"), head(s0), xa_air_dp_sar_exact(c, k), k]
        else:
            return None
    elif ((not (s1 is None)) and
        al_eq(t0, sym("imm-i")) and
        ((al_num_eq(tail(s1), 3) and (al_truthy(all_sar3) or ((ud <= 1) and (d0 in sar3_m)))) or
            ((ud <= 1) and
                (xa_air_opt_sf_uses(uses_m, v1) <= 1) and
                al_truthy(xa_air_opt_sf_imm_pays_p(insts, al_wrap((i + 1)), n, d0, tail(s1)))))):
        c = xa_air_v_op_arg1(a0)
        k = tail(s1)
        if (al_truthy(xa_air_opt_kb_word_p(c)) and al_num_eq((c % xa_air_opt_kb_pow2(k)), 0)):
            return [sym("imm-l"), xa_air_dp_sar_exact(c, k), head(s1), k]
        else:
            return None
    else:
        return None

# True when `l.sext`/`l.zext` extends a strictly sub-64-bit source (`i8`/`i16`/`i32`, plus `b1` for `l.zext`).
# local
def xa_air_opt_sf_narrow_ext_p(op, args, valtbl):
    s = (nth(1, args) if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-type"))) else (head(args) if pairp(args) else None))
    sty = ("" if (s is None) else str(xa_air_v_op_type(s, valtbl)))
    if al_equal(op, "l.sext"):
        return (al_equal(sty, "i8") or (al_equal(sty, "i16") or al_equal(sty, "i32")))
    elif al_equal(op, "l.zext"):
        return (al_equal(sty, "b1") or (al_equal(sty, "i8") or (al_equal(sty, "i16") or al_equal(sty, "i32"))))
    else:
        return None

# True when `i64` word `w` (shifted by 3 for `l.fix.word`) satisfies `w >> 3 in [-2^58, 2^58 - 1]`.
# local
def xa_air_opt_sf_w60_p(w, blocks, valtbl):
    st = xa_air_opt_licm_site(w, valtbl, blocks)
    ins = (nth(1, st) if pairp(st) else None)
    op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
    as_ = (None if (ins is None) else xa_air_inst_args(ins))
    if (al_equal(op, "l.and") and
        pairp(as_) and
        pairp(tail(as_)) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))):
        m = xa_air_v_op_arg1(nth(1, as_))
        return (
            (al_bool((m >= 0)) and al_bool((m <= 2305843009213693951)))
            if al_truthy(xa_air_opt_kb_word_p(m))
            else None
        )
    elif (al_equal(op, "l.shl") and
        pairp(as_) and
        pairp(tail(as_)) and
        al_equal(nth(1, as_), [sym("imm-i"), 3]) and
        al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))):
        st3 = xa_air_opt_licm_site(xa_air_v_op_arg1(nth(0, as_)), valtbl, blocks)
        i3 = (nth(1, st3) if pairp(st3) else None)
        op3 = ("" if (i3 is None) else xa_air_opt_licm_opstr(xa_air_inst_op(i3)))
        a3 = (None if (i3 is None) else xa_air_inst_args(i3))
        return al_or(
            xa_air_opt_sf_narrow_ext_p(op3, a3, valtbl),
            lambda: (
                True
                if al_equal(op3, "l.ctz")
                else (
                    True
                    if al_equal(op3, "l.clz")
                    else (
                        True
                        if al_equal(op3, "l.popcnt")
                        else al_or(
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    al_bool((xa_air_v_op_arg1(nth(1, a3)) >= 0)) and
                                                    al_bool((xa_air_v_op_arg1(nth(1, a3)) <= 288230376151711743))
                                                )
                                                if al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, a3))))
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(nth(1, a3)), sym("imm-i"))
                                            else None
                                        )
                                        if pairp(tail(a3))
                                        else None
                                    )
                                    if pairp(a3)
                                    else None
                                )
                                if al_equal(op3, "l.and")
                                else None
                            ),
                            lambda: (
                                (
                                    (
                                        (
                                            (
                                                al_bool(((xa_air_v_op_arg1(nth(1, a3)) & 63) >= 6))
                                                if al_truthy(xa_air_l_fixnum_fits(xa_air_v_op_arg1(nth(1, a3))))
                                                else None
                                            )
                                            if al_eq(xa_air_v_op_tag(nth(1, a3)), sym("imm-i"))
                                            else None
                                        )
                                        if pairp(tail(a3))
                                        else None
                                    )
                                    if pairp(a3)
                                    else None
                                )
                                if al_equal(op3, "l.sar")
                                else None
                            )
                        )
                    )
                )
            )
        )
    else:
        return None

# True when `val (fix)` var `q` is provably in `[-2^58, 2^58 - 1]` (via `(range)` fact or join of `l.fix.word(w60)` edges).
# local
def xa_air_opt_sf_vfix60_p(q, blocks, nb, valtbl, inst_tgts, inc_m):
    rg = xa_air_opt_kb_param_rng(xa_air_v_val_facts(q, valtbl))
    if (pairp(rg) and (head(rg) >= -288230376151711744) and (tail(rg) <= 288230376151711743)):
        return True
    else:
        st = xa_air_opt_licm_site(q, valtbl, blocks)
        if (st is None):
            return None
        elif (not (nth(1, st) is None)):
            ins = nth(1, st)
            as_ = xa_air_inst_args(ins)
            return (
                (
                    (
                        xa_air_opt_sf_w60_p(xa_air_v_op_arg1(head(as_)), blocks, valtbl)
                        if al_eq(xa_air_v_op_tag(head(as_)), sym("var"))
                        else None
                    )
                    if pairp(as_)
                    else None
                )
                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word")
                else None
            )
        elif (nth(0, st) > 0):
            blk = al_vec_ref(blocks, nth(0, st))
            bn = str(xa_air_blk_name(blk))
            bad = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), lambda: al_bool((bn in inst_tgts)))
            pos = (-1 if al_truthy(bad) else xa_air_opt_sf_param_pos(xa_air_blk_params(blk), q, 0))
            eds = (xa_air_sroa_inc_pos(inc_m.get(bn), pos, None) if (pos >= 0) else None)
            return (xa_air_opt_sf_vfix60_eds_ok(eds, q, blocks, valtbl) if pairp(eds) else None)
        else:
            return None

# Returns the 0-based parameter slot index of `q` in `ps`, or -1 when absent.
def xa_air_opt_sf_param_pos(ps, q, j: int):
    if (ps is None):
        return -1
    elif al_equal(xa_air_v_param_name(head(ps)), q):
        return j
    else:
        return xa_air_opt_sf_param_pos(tail(ps), q, al_wrap((j + 1)))

# Verifies every non-self incoming edge of a `val (fix)` join param satisfies the `[-2^58, 2^58-1]` bound.
# local
def xa_air_opt_sf_vfix60_eds_ok(eds, q, blocks, valtbl):
    if (eds is None):
        return True
    else:
        a = tail(head(eds))
        av = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        if (av is None):
            return None
        elif al_equal(av, q):
            return xa_air_opt_sf_vfix60_eds_ok(tail(eds), q, blocks, valtbl)
        else:
            rg = xa_air_opt_kb_param_rng(xa_air_v_val_facts(av, valtbl))
            ok = (
                True
                if (pairp(rg) and (head(rg) >= -288230376151711744) and (tail(rg) <= 288230376151711743))
                else (
                    lambda st:
                        (
                            lambda ins:
                                (
                                    lambda as_:
                                        (
                                            (
                                                (
                                                    (
                                                        xa_air_opt_sf_w60_p(xa_air_v_op_arg1(head(as_)), blocks, valtbl)
                                                        if al_eq(xa_air_v_op_tag(head(as_)), sym("var"))
                                                        else None
                                                    )
                                                    if pairp(as_)
                                                    else None
                                                )
                                                if al_equal(xa_air_opt_licm_opstr(xa_air_inst_op(ins)), "l.fix.word")
                                                else None
                                            )
                                            if (not (ins is None))
                                            else None
                                        )
                                )((None if (ins is None) else xa_air_inst_args(ins)))
                        )((nth(1, st) if pairp(st) else None))
                )(xa_air_opt_licm_site(av, valtbl, blocks))
            )
            return (xa_air_opt_sf_vfix60_eds_ok(tail(eds), q, blocks, valtbl) if al_truthy(ok) else None)

# Check whether every incoming edge arg to `(bn, pos)` (ignoring self-id `pn`) is `fit61` (`mode=0`) or `fit60` (`mode=1`).
# local
def xa_air_opt_sf_bp_fit_p(eds, pn, blocks: list[Any], nb: int, valtbl, inst_tgts, inc_m, mode: int):
    return (
        xa_air_opt_sf_bp_eds_ok(eds, pn, blocks, nb, valtbl, inst_tgts, inc_m, mode)
        if pairp(eds)
        else None
    )

# Verifies every non-self incoming edge of an `i64` block param satisfies `fit61` (`mode=0`) or `fit60` (`mode=1`).
# local
def xa_air_opt_sf_bp_eds_ok(eds, pn, blocks, nb: int, valtbl, inst_tgts, inc_m, mode: int):
    if (eds is None):
        return True
    else:
        a = tail(head(eds))
        tg = xa_air_v_op_tag(a)
        if (al_eq(tg, sym("var")) and al_equal(xa_air_v_op_arg1(a), pn)):
            return xa_air_opt_sf_bp_eds_ok(tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode)
        elif al_eq(tg, sym("imm-i")):
            k = xa_air_v_op_arg1(a)
            return (
                (
                    xa_air_opt_sf_bp_eds_ok(tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode)
                    if al_truthy((
                        (al_bool((k >= -1152921504606846976)) and al_bool((k <= 1152921504606846975)))
                        if al_num_eq(mode, 0)
                        else (al_bool((k >= -288230376151711744)) and al_bool((k <= 288230376151711743)))
                    ))
                    else None
                )
                if al_truthy(xa_air_opt_kb_word_p(k))
                else None
            )
        elif al_eq(tg, sym("var")):
            st = xa_air_opt_licm_site(xa_air_v_op_arg1(a), valtbl, blocks)
            ins = (nth(1, st) if pairp(st) else None)
            op = ("" if (ins is None) else xa_air_opt_licm_opstr(xa_air_inst_op(ins)))
            as_ = (None if (ins is None) else xa_air_inst_args(ins))
            ok = ((
                lambda k:
                    (
                        (
                            al_bool(((k & 63) >= 3))
                            if al_num_eq(mode, 0)
                            else (
                                True
                                if ((k & 63) >= 6)
                                else (
                                    (
                                        (
                                            lambda wn:
                                                (
                                                    lambda st2:
                                                        (
                                                            lambda i2:
                                                                (
                                                                    lambda op2:
                                                                        (
                                                                            lambda a2:
                                                                                al_or(
                                                                                    xa_air_opt_sf_w60_p(wn, blocks, valtbl),
                                                                                    lambda: (
                                                                                        (
                                                                                            (
                                                                                                xa_air_opt_sf_vfix60_p(xa_air_v_op_arg1(head(a2)), blocks, nb, valtbl, inst_tgts, inc_m)
                                                                                                if al_eq(xa_air_v_op_tag(head(a2)), sym("var"))
                                                                                                else None
                                                                                            )
                                                                                            if pairp(a2)
                                                                                            else None
                                                                                        )
                                                                                        if al_equal(op2, "l.val.bits")
                                                                                        else None
                                                                                    )
                                                                                )
                                                                        )((None if (i2 is None) else xa_air_inst_args(i2)))
                                                                )(("" if (i2 is None) else xa_air_opt_licm_opstr(xa_air_inst_op(i2))))
                                                        )((nth(1, st2) if pairp(st2) else None))
                                                )(xa_air_opt_licm_site(wn, valtbl, blocks))
                                        )(xa_air_v_op_arg1(nth(0, as_)))
                                        if al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var"))
                                        else None
                                    )
                                    if ((k & 63) >= 3)
                                    else None
                                )
                            )
                        )
                        if al_truthy(xa_air_l_fixnum_fits(k))
                        else None
                    )
            )(xa_air_v_op_arg1(nth(1, as_))) if (al_equal(op, "l.sar") and
                pairp(as_) and
                pairp(tail(as_)) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) else (True if al_truthy(xa_air_opt_sf_narrow_ext_p(op, as_, valtbl)) else ((
                lambda m:
                    (
                        (
                            al_bool((m >= 0)) and
                            al_bool((m <= (1152921504606846975 if al_num_eq(mode, 0) else 288230376151711743)))
                        )
                        if al_truthy(xa_air_opt_kb_word_p(m))
                        else None
                    )
            )(xa_air_v_op_arg1(nth(1, as_))) if (al_equal(op, "l.and") and
                pairp(as_) and
                pairp(tail(as_)) and
                al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i"))) else None)))
            return (
                xa_air_opt_sf_bp_eds_ok(tail(eds), pn, blocks, nb, valtbl, inst_tgts, inc_m, mode)
                if al_truthy(ok)
                else None
            )
        else:
            return None

# Seed `fit61-m` and `fit60-m` for `i64` block params of block `blk`.
# local
def xa_air_opt_sf_seed_bps(bn, bps, j: int, blocks, nb, valtbl, inst_tgts, inc_m, f61, f60):
    if (bps is None):
        return cons(f61, f60)
    else:
        p = head(bps)
        pn = xa_air_v_param_name(p)
        pty = str(xa_air_v_param_type(p))
        eds = (xa_air_sroa_inc_pos(inc_m.get(bn), j, None) if al_equal(pty, "i64") else None)
        ok61 = (
            xa_air_opt_sf_bp_fit_p(eds, pn, blocks, nb, valtbl, inst_tgts, inc_m, 0)
            if al_equal(pty, "i64")
            else None
        )
        ok60 = (
            xa_air_opt_sf_bp_fit_p(eds, pn, blocks, nb, valtbl, inst_tgts, inc_m, 1)
            if al_truthy(ok61)
            else None
        )
        return xa_air_opt_sf_seed_bps(bn, tail(bps), al_wrap((j + 1)), blocks, nb, valtbl, inst_tgts, inc_m, (map_put(f61, pn, True) if al_truthy(ok61) else f61), (map_put(f60, pn, True) if al_truthy(ok60) else f60))

# Factors `(l.shl _ k)` through `l.or`/`l.and`/`l.xor`/`l.add`/`l.sub`, cancels `(l.sar (l.shl fit61 3) 3)`, and untags `shl3` cmps.
# local
def xa_air_opt_sf_insts(insts: list[Any], i: int, n: int, valtbl, uses_m, sar3_m, shl_m, fit61_m, fit60_m, lt_m, ge0_m, cm_m, len_m, ak_m, subst, tid: int, acc, chg):
    if (i >= n):
        return [
            (xa_air_list_to_vec(reverse(acc)) if al_truthy(chg) else insts),
            subst,
            tid,
            chg,
            shl_m,
            fit61_m,
            fit60_m,
            lt_m,
            ge0_m,
            cm_m,
            len_m,
            ak_m
        ]
    else:
        orig = al_vec_ref(insts, i)
        ins = (orig if al_num_eq(al_len(subst), 0) else xa_air_opt_subst_inst(orig, subst))
        schg = (chg if al_truthy(chg) else al_bool((not al_eq(orig, ins))))
        op = xa_air_opt_licm_opstr(xa_air_inst_op(ins))
        dsts = xa_air_inst_dsts(ins)
        args = xa_air_inst_args(ins)
        attrs = xa_air_inst_attrs(ins)
        facts = xa_air_inst_facts(ins)
        one = (pairp(dsts) and al_bool((tail(dsts) is None)))
        d0 = (xa_air_v_dst_name(head(dsts)) if al_truthy(one) else None)
        dty = (str(xa_air_v_param_type(head(dsts))) if al_truthy(one) else "")
        shl0 = shl_m
        fp = (
            xa_air_opt_sf_track_fit61(d0, op, args, valtbl, fit61_m, fit60_m, lt_m, ge0_m)
            if (al_truthy(one) and al_equal(dty, "i64"))
            else cons(fit61_m, fit60_m)
        )
        fit1 = head(fp)
        fit01 = tail(fp)
        len1 = (
            map_put(len_m, d0, True)
            if (al_truthy(one) and
                al_equal(dty, "i64") and
                al_equal(op, "l.load") and
                al_truthy(xa_air_opt_licm_vec_len_args_p(args, valtbl)))
            else len_m
        )
        ak1 = (
            map_put(ak_m, d0, cons(xa_air_v_op_arg1(nth(0, args)), xa_air_v_op_arg1(nth(1, args))))
            if (al_truthy(one) and
                al_equal(dty, "i64") and
                al_equal(op, "l.add") and
                pairp(args) and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(nth(1, args)))) and
                (xa_air_v_op_arg1(nth(1, args)) >= 1) and
                (xa_air_v_op_arg1(nth(1, args)) <= 64))
            else ak_m
        )
        kacc = (cons(ins, acc) if al_truthy(chg) else (cons(ins, xa_air_opt_gvn_prefix(insts, 0, i, None)) if al_truthy(schg) else None))
        if (al_truthy(one) and
            al_equal(dty, "i64") and
            (attrs is None) and
            (facts is None) and
            al_equal(op, "l.shl") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
            al_equal(str(xa_air_v_op_type(nth(0, args), valtbl)), "i64") and
            al_truthy((
                lambda k:
                    (numberp(k) and (al_bool((not f64p(k))) and (al_bool((k >= 1)) and al_bool((k <= 62)))))
            )(xa_air_v_op_arg1(nth(1, args))))):
            return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, map_put(shl0, d0, cons(nth(0, args), xa_air_v_op_arg1(nth(1, args)))), fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
        elif (al_truthy(one) and
            al_equal(dty, "i64") and
            (attrs is None) and
            (facts is None) and
            (al_len(shl0) > 0) and
            al_truthy(xa_air_opt_sf_op_p(op)) and
            pairp(args) and
            pairp(tail(args))):
            m = xa_air_opt_sf_match_bit(d0, op, nth(0, args), nth(1, args), uses_m, shl0, sar3_m, insts, i, n)
            if (m is None):
                return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
            else:
                fr = xa_air_opt_fresh_var("_sf_", tid, valtbl)
                tv = head(fr)
                mk = head(m)
                x_op = ([sym("imm-i"), nth(1, m)] if al_eq(mk, sym("imm-l")) else nth(1, m))
                y_op = ([sym("imm-i"), nth(2, m)] if al_eq(mk, sym("imm-r")) else nth(2, m))
                k = nth(3, m)
                fp2 = xa_air_opt_sf_track_fit61(tv, op, [x_op, y_op], valtbl, fit1, fit01, lt_m, ge0_m)
                need_f61 = (al_bool(al_num_eq(k, 3)) and (al_equal(op, "l.add") or al_equal(op, "l.sub")))
                if (al_truthy(need_f61) and (not (tv in head(fp2)))):
                    return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
                else:
                    src = xa_air_inst_src(ins)
                    i1 = xa_air_mk_inst([[tv, "i64"]], op, [x_op, y_op], None, src, None)
                    i2 = xa_air_mk_inst(dsts, "l.shl", [[sym("var"), tv], [sym("imm-i"), k]], None, src, None)
                    ak2 = (
                        map_put(ak1, tv, cons(xa_air_v_op_arg1(x_op), xa_air_v_op_arg1(y_op)))
                        if (al_equal(op, "l.add") and
                            al_eq(xa_air_v_op_tag(x_op), sym("var")) and
                            al_eq(xa_air_v_op_tag(y_op), sym("imm-i")) and
                            (xa_air_v_op_arg1(y_op) >= 1) and
                            (xa_air_v_op_arg1(y_op) <= 64))
                        else ak1
                    )
                    acc0 = (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))
                    return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, map_put(shl0, d0, cons([sym("var"), tv], k)), head(fp2), tail(fp2), lt_m, ge0_m, cm_m, len1, ak2, subst, tail(fr), cons(i2, cons(i1, acc0)), True)
        elif (al_truthy(one) and
            al_equal(dty, "i64") and
            (attrs is None) and
            (facts is None) and
            (al_len(shl0) > 0) and
            al_equal(op, "l.sar") and
            pairp(args) and
            pairp(tail(args)) and
            al_eq(xa_air_v_op_tag(nth(0, args)), sym("var")) and
            al_equal(nth(1, args), [sym("imm-i"), 3])):
            s0 = shl0.get(xa_air_v_op_arg1(nth(0, args)))
            if ((not (s0 is None)) and
                al_num_eq(tail(s0), 3) and
                al_truthy(xa_air_opt_l_op_fit61_p(head(s0), fit1, valtbl))):
                return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, map_put(subst, d0, head(s0)), tid, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None)), True)
            else:
                return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)
        elif (al_truthy(one) and
            al_equal(dty, "b1") and
            al_truthy(xa_air_opt_l_sr_cmp_attrs_ok_p(attrs)) and
            pairp(args) and
            pairp(tail(args)) and
            (al_equal(op, "l.eq") or
                al_equal(op, "l.ne") or
                al_equal(op, "l.lt") or
                al_equal(op, "l.le") or
                al_equal(op, "l.gt") or
                al_equal(op, "l.ge") or
                al_equal(op, "l.ult"))):
            a0 = nth(0, args)
            a1 = nth(1, args)
            s0 = (
                shl0.get(xa_air_v_op_arg1(a0))
                if ((not al_equal(op, "l.ult")) and al_eq(xa_air_v_op_tag(a0), sym("var")))
                else None
            )
            s1 = (
                shl0.get(xa_air_v_op_arg1(a1))
                if ((not al_equal(op, "l.ult")) and al_eq(xa_air_v_op_tag(a1), sym("var")))
                else None
            )
            ok0 = (
                (xa_air_opt_l_op_fit61_p(head(s0), fit1, valtbl) if al_num_eq(tail(s0), 3) else None)
                if (not (s0 is None))
                else None
            )
            ok1 = (
                (xa_air_opt_l_op_fit61_p(head(s1), fit1, valtbl) if al_num_eq(tail(s1), 3) else None)
                if (not (s1 is None))
                else None
            )
            nargs = ([head(s0), head(s1)] if (al_truthy(ok0) and al_truthy(ok1)) else ([head(s0), [sym("imm-i"), xa_air_dp_sar_exact(xa_air_v_op_arg1(a1), 3)]] if (al_truthy(ok0) and
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a1))) and
                al_num_eq((xa_air_v_op_arg1(a1) % 8), 0)) else ([[sym("imm-i"), xa_air_dp_sar_exact(xa_air_v_op_arg1(a0), 3)], head(s1)] if (al_truthy(ok1) and
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                al_truthy(xa_air_opt_kb_word_p(xa_air_v_op_arg1(a0))) and
                al_num_eq((xa_air_v_op_arg1(a0) % 8), 0)) else None)))
            cm1 = map_put(cm_m, d0, [op, (a0 if (nargs is None) else nth(0, nargs)), (a1 if (nargs is None) else nth(1, nargs))])
            if (not (nargs is None)):
                nins = xa_air_mk_inst(dsts, op, nargs, facts, xa_air_inst_src(ins), None)
                return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm1, len1, ak1, subst, tid, cons(nins, (acc if al_truthy(chg) else xa_air_opt_gvn_prefix(insts, 0, i, None))), True)
            else:
                return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm1, len1, ak1, subst, tid, kacc, schg)
        else:
            return xa_air_opt_sf_insts(insts, al_wrap((i + 1)), n, valtbl, uses_m, sar3_m, shl0, fit1, fit01, lt_m, ge0_m, cm_m, len1, ak1, subst, tid, kacc, schg)

# Derive `(lt-m . ge0-m)` refinements along single-pred edge `from -> tgt` of `br c T F`.
# local
def xa_air_opt_sf_edge_lt(ci, pol, lt_m, ge0_m, f61, len_m, ak_m):
    if (not pairp(ci)):
        return cons(lt_m, ge0_m)
    else:
        op0 = nth(0, ci)
        op = (op0 if al_truthy(pol) else xa_air_opt_l_dp_neg_cmp(op0))
        a = nth(1, ci)
        b = nth(2, ci)
        av = (xa_air_v_op_arg1(a) if al_eq(xa_air_v_op_tag(a), sym("var")) else None)
        bv = (xa_air_v_op_arg1(b) if al_eq(xa_air_v_op_tag(b), sym("var")) else None)
        if (al_equal(op, "l.lt") and
            (not (av is None)) and
            (not (bv is None)) and
            (av in f61) and
            (bv in f61)):
            lt1 = (lt_m if ((av in lt_m) and (lt_m.get(av) >= 1)) else map_put(lt_m, av, 1))
            g1 = (map_put(ge0_m, bv, True) if (av in ge0_m) else ge0_m)
            return cons(lt1, g1)
        elif (al_equal(op, "l.gt") and
            (not (av is None)) and
            (not (bv is None)) and
            (av in f61) and
            (bv in f61)):
            lt1 = (lt_m if ((bv in lt_m) and (lt_m.get(bv) >= 1)) else map_put(lt_m, bv, 1))
            g1 = (map_put(ge0_m, av, True) if (bv in ge0_m) else ge0_m)
            return cons(lt1, g1)
        elif (al_equal(op, "l.ult") and (not (av is None)) and (not (bv is None)) and (bv in len_m)):
            lt1 = (lt_m if ((av in lt_m) and (lt_m.get(av) >= 1)) else map_put(lt_m, av, 1))
            g1 = map_put(ge0_m, av, True)
            ak = ak_m.get(av)
            if (pairp(ak) and (head(ak) in f61)):
                mx = al_wrap((tail(ak) + 1))
                return cons((lt1 if ((head(ak) in lt1) and (lt1.get(head(ak)) >= mx)) else map_put(lt1, head(ak), mx)), g1)
            else:
                return cons(lt1, g1)
        else:
            return cons(lt_m, ge0_m)

# Dominator-tree RPO walk applying cross-block shift factoring and collecting edits + deferred substitutions.
# local
def xa_air_opt_sf_rpo(rpo, blocks: list[Any], blkidx, idom, pred_cnt, valtbl, uses_m, sar3_m, f60_seed, nomv, inst_tgts, inc_m, st_em, edge_m, subst, tid: int, edits):
    if (rpo is None):
        return [edits, subst]
    else:
        b = head(rpo)
        blk = al_vec_ref(blocks, b)
        iv = xa_air_blk_insts(blk)
        nb = al_len(blocks)
        bn = str(xa_air_blk_name(blk))
        hnd = al_or(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"), lambda: al_bool((bn in inst_tgts)))
        d = (idom.get(b) if ((b > 0) and (not al_truthy(hnd))) else None)
        inh = (None if al_truthy(hnd) else (edge_m.get(b) if (b in edge_m) else (st_em.get(d) if (not (d is None)) else None)))
        shl_ok = (nomv if al_truthy(nomv) else al_equal(pred_cnt.get(b), 1))
        shl0 = (nth(0, inh) if (al_truthy(shl_ok) and pairp(inh)) else {})
        f61a = (nth(1, inh) if pairp(inh) else f60_seed)
        f60a = (nth(2, inh) if pairp(inh) else f60_seed)
        lt0 = (nth(3, inh) if pairp(inh) else {})
        ge0 = (nth(4, inh) if pairp(inh) else {})
        len0 = (nth(5, inh) if pairp(inh) else {})
        ak0 = (nth(6, inh) if pairp(inh) else {})
        bf = (
            xa_air_opt_sf_seed_bps(bn, xa_air_blk_params(blk), 0, blocks, nb, valtbl, inst_tgts, inc_m, f61a, f60a)
            if ((b > 0) and (not al_truthy(hnd)) and pairp(xa_air_blk_params(blk)))
            else cons(f61a, f60a)
        )
        r = xa_air_opt_sf_insts(iv, 0, al_len(iv), valtbl, uses_m, sar3_m, shl0, head(bf), tail(bf), lt0, ge0, {}, len0, ak0, subst, tid, None, None)
        nsubst = nth(1, r)
        tm0 = xa_air_blk_term(blk)
        ntm = (tm0 if al_num_eq(al_len(nsubst), 0) else xa_air_opt_subst_term(tm0, nsubst))
        bchg = al_or(nth(3, r), lambda: al_bool((not al_eq(ntm, tm0))))
        ned = (
            map_put(edits, b, xa_air_mk_blk(
                b,
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                nth(0, r),
                ntm,
                xa_air_blk_attrs(blk)
            ))
            if al_truthy(bchg)
            else edits
        )
        ex = [nth(4, r), nth(5, r), nth(6, r), nth(7, r), nth(8, r), nth(10, r), nth(11, r)]
        em1 = (
            (
                lambda tas:
                    (
                        lambda ci:
                            (
                                lambda tbn:
                                    (
                                        lambda fbn:
                                            (
                                                lambda tbi:
                                                    (
                                                        lambda fbi:
                                                            (
                                                                lambda pt:
                                                                    (
                                                                        lambda pf:
                                                                            (
                                                                                lambda t_neg_ok:
                                                                                    (
                                                                                        lambda e1:
                                                                                            (
                                                                                                map_put(e1, fbi, [nth(4, r), nth(5, r), nth(6, r), head(pf), tail(pf), nth(10, r), nth(11, r)])
                                                                                                if ((not (fbi is None)) and al_equal(pred_cnt.get(fbi), 1))
                                                                                                else e1
                                                                                            )
                                                                                    )((map_put(edge_m, tbi, [nth(4, r), nth(5, r), nth(6, r), head(pt), tail(pt), nth(10, r), nth(11, r)]) if ((not (tbi is None)) and al_equal(pred_cnt.get(tbi), 1)) else (map_put(edge_m, tbi, [nth(4, r), nth(5, r), nth(6, r), head(pt), nth(8, r), nth(10, r), nth(11, r)]) if al_truthy(t_neg_ok) else edge_m)))
                                                                            )((
                                                                                    (
                                                                                        (
                                                                                            (
                                                                                                (
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                xa_air_ni_neg_step_p(
                                                                                                                    al_vec_ref(blocks, fbi),
                                                                                                                    xa_air_v_op_arg1(nth(1, ci)),
                                                                                                                    xa_air_v_op_arg1(nth(2, ci)),
                                                                                                                    tbn,
                                                                                                                    valtbl,
                                                                                                                    blocks
                                                                                                                )
                                                                                                                if al_eq(xa_air_v_op_tag(nth(2, ci)), sym("var"))
                                                                                                                else None
                                                                                                            )
                                                                                                            if al_eq(xa_air_v_op_tag(nth(1, ci)), sym("var"))
                                                                                                            else None
                                                                                                        )
                                                                                                        if al_equal(nth(0, ci), "l.ult")
                                                                                                        else None
                                                                                                    )
                                                                                                    if pairp(ci)
                                                                                                    else None
                                                                                                )
                                                                                                if al_equal(pred_cnt.get(fbi), 1)
                                                                                                else None
                                                                                            )
                                                                                            if al_equal(pred_cnt.get(tbi), 2)
                                                                                            else None
                                                                                        )
                                                                                        if (not (fbi is None))
                                                                                        else None
                                                                                    )
                                                                                    if (not (tbi is None))
                                                                                    else None
                                                                                ))
                                                                    )(xa_air_opt_sf_edge_lt(ci, None, nth(7, r), nth(8, r), nth(5, r), nth(10, r), nth(11, r)))
                                                            )(xa_air_opt_sf_edge_lt(ci, True, nth(7, r), nth(8, r), nth(5, r), nth(10, r), nth(11, r)))
                                                    )((None if (fbn is None) else blkidx.get(fbn)))
                                            )((None if (tbn is None) else blkidx.get(tbn)))
                                    )((
                                            str(xa_air_v_op_arg1(nth(2, tas)))
                                            if al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref"))
                                            else None
                                        ))
                            )((
                                    str(xa_air_v_op_arg1(nth(1, tas)))
                                    if al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref"))
                                    else None
                                ))
                    )((nth(9, r)).get(xa_air_v_op_arg1(nth(0, tas))))
            )(xa_air_term_args(ntm))
            if ((not (ntm is None)) and
                al_equal(xa_air_opt_licm_opstr(xa_air_term_op(ntm)), "br") and
                pairp(xa_air_term_args(ntm)) and
                pairp(tail(xa_air_term_args(ntm))) and
                pairp(tail(tail(xa_air_term_args(ntm)))) and
                al_eq(xa_air_v_op_tag(nth(0, xa_air_term_args(ntm))), sym("var")))
            else edge_m
        )
        return xa_air_opt_sf_rpo(tail(rpo), blocks, blkidx, idom, pred_cnt, valtbl, uses_m, sar3_m, f60_seed, nomv, inst_tgts, inc_m, map_put(st_em, b, ex), em1, nsubst, nth(2, r), ned)

# Core cross-block shift-factoring pass with explicit `f60-seed` map (proven `[-2^58, 2^58 - 1]` unboxed params).
def xa_air_opt_l_shl_factor_core_ex(fn, f60_seed):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if (al_num_eq(nb, 0) or
        (not al_truthy(xa_air_opt_loop_enabled_p(fn))) or
        (not al_truthy(xa_air_opt_sf_has_cand_p(blocks, 0, nb)))):
        return fn
    else:
        valtbl = xa_air_fn_valtbl(fn)
        blkidx = xa_air_fn_blkidx(fn)
        nomv = xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "sv-nomv")
        pri = ([{}, [0], map_put({}, 0, 0)] if (nb <= 1) else xa_air_opt_blks_pri(blocks, blkidx))
        rpo = nth(1, pri)
        idom = nth(2, pri)
        pred_cnt = xa_air_opt_l_dp_pred_counts(blocks, 0, nb, blkidx, {})
        uses_m = xa_air_opt_count_uses_blks(blocks, 0, nb, {})
        sar3_m = xa_air_opt_sf_sar3_uses(reverse(rpo), blocks, {})
        it = xa_air_dbp_inst_tgts_blks(blocks, 0, nb, {})
        inc_m = xa_air_sroa_inc_src(blocks, 0, nb, {})
        r = xa_air_opt_sf_rpo(rpo, blocks, blkidx, idom, pred_cnt, valtbl, uses_m, sar3_m, f60_seed, nomv, it, inc_m, {}, {}, {}, 0, {})
        ed = nth(0, r)
        sub = nth(1, r)
        if al_num_eq(al_len(ed), 0):
            return fn
        else:
            b0 = xa_air_opt_h_merge_blks(blocks, 0, nb, ed, None)
            b1 = (b0 if al_num_eq(al_len(sub), 0) else xa_air_opt_apply_subst_blks(b0, 0, nb, sub, None))
            return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(fn, b1, blkidx))

def xa_air_opt_l_shl_factor_core(fn):
    return xa_air_opt_l_shl_factor_core_ex(fn, {})

# Pre-PTW `-O2` post-cleanup (defers shift factoring/`uiv2`/`cold-sink` until post-PTW so IPA, PTW, and twin LSR see unfactored AIR).
def xa_air_opt_l_o2_post_pre(fn):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn))):
        return fn
    else:
        return xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(xa_air_opt_l_norm_idx_fn(fn))))

# Weighted loop-body cost (`3 * tag/shift ops + total insts` in non-cold blocks with `depth > 0`) for `uiv2` rollback guard.
# local
def xa_air_opt_sf_loop_cost(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    if (nb < 3):
        return 0
    else:
        blkidx = xa_air_fn_blkidx(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        be_m = xa_air_cs_back_edges(rpo, blocks, blkidx, idom, {})
        dm = xa_air_cs_loop_depths(map_keys(be_m), be_m, nth(0, pri), {})
        return xa_air_opt_sf_lcost_blks(rpo, blocks, dm, 0)

# Accumulates depth-weighted non-cold loop-body cost across reachable blocks for the `uiv2` rollback guard.
# local
def xa_air_opt_sf_lcost_blks(rpo, blocks: list[Any], dm, acc: int):
    if (rpo is None):
        return acc
    else:
        b = head(rpo)
        d = (lambda v: (0 if (v is None) else v))(dm.get(b))
        blk = al_vec_ref(blocks, b)
        cold = al_or(
            xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
            lambda: xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "pwf-cold")
        )
        mul = (0 if (d <= 0) else (1 if al_num_eq(d, 1) else (10 if al_num_eq(d, 2) else 50)))
        return xa_air_opt_sf_lcost_blks(tail(rpo), blocks, dm, (
            acc
            if (al_num_eq(mul, 0) or al_truthy(cold))
            else al_wrap((acc + al_wrap((mul * xa_air_opt_sf_lcost_is(xa_air_blk_insts(blk), 0, al_len(xa_air_blk_insts(blk)), 0)))))
        ))

# Scores instructions in one hot loop block: real shifts (`l.shl`/`l.sar`) weight 64, casts (`l.fix.word`/`l.val.bits`) weight 1, others 2.
# local
def xa_air_opt_sf_lcost_is(iv: list[Any], i: int, n: int, acc: int):
    if (i >= n):
        return acc
    else:
        op = xa_air_opt_licm_opstr(xa_air_inst_op(al_vec_ref(iv, i)))
        w = (64 if (al_equal(op, "l.shl") or al_equal(op, "l.sar")) else (1 if (al_equal(op, "l.fix.word") or al_equal(op, "l.val.bits")) else 2))
        return xa_air_opt_sf_lcost_is(iv, al_wrap((i + 1)), n, al_wrap((acc + w)))

# Run round-1 `shl-factor-core-ex`, `cold-sink`, then round-2 `shl-factor-core-ex` (cancels any `shl/sar` pairs brought together by sinking).
# local
def xa_air_opt_sf_clean(fn, f60_seed):
    f1 = xa_air_opt_l_shl_factor_core_ex(xa_air_opt_dce_fn(fn), f60_seed)
    f2 = xa_air_opt_l_cold_sink_fn(f1)
    if (al_eq(f1, fn) and al_eq(f2, f1)):
        return f2
    else:
        return xa_air_opt_l_shl_factor_core_ex(f2, f60_seed)

# O(nb) pre-check: true when any block has a `"val"` param at slot `p` (avoids wasted `uiv2-rounds` on empty slots).
# local
def xa_air_opt_sf_has_val_slot_p(blocks: list[Any], b: int, nb: int, p: int) -> bool:
    if (b >= nb):
        return None
    else:
        ps = xa_air_blk_params(al_vec_ref(blocks, b))
        if ((p < xa_list_len(ps)) and al_equal(str(xa_air_v_param_type(nth(p, ps))), "val")):
            return True
        else:
            return xa_air_opt_sf_has_val_slot_p(blocks, al_wrap((b + 1)), nb, p)

# Try unboxing single param slots `p..np-1` greedily, keeping each slot iff it strictly reduces loop-body cost.
# local
def xa_air_opt_sf_uiv_greedy(fn, f60_m, p: int, np: int, best_c: int):
    if (p >= np):
        return fn
    else:
        blks = xa_air_fn_blocks(fn)
        if (not al_truthy(xa_air_opt_sf_has_val_slot_p(blks, 0, al_len(blks), p))):
            return xa_air_opt_sf_uiv_greedy(fn, f60_m, al_wrap((p + 1)), np, best_c)
        else:
            ur = xa_air_opt_uiv2_one_fn_ex(fn, p, f60_m)
            fu = head(ur)
            f60_1 = tail(ur)
            if al_eq(fu, fn):
                return xa_air_opt_sf_uiv_greedy(fn, f60_m, al_wrap((p + 1)), np, best_c)
            else:
                fc = xa_air_opt_sf_clean(fu, f60_1)
                nc = xa_air_opt_sf_loop_cost(fc)
                if (nc < best_c):
                    return xa_air_opt_sf_uiv_greedy(fc, f60_1, al_wrap((p + 1)), np, nc)
                else:
                    return xa_air_opt_sf_uiv_greedy(fn, f60_m, al_wrap((p + 1)), np, best_c)

# `-O2` post-PTW AIR-L cost-guarded `val (fix)` loop-header unboxing + 2-round cross-block shift factoring + pure cold/exit code sinking.
def xa_air_opt_l_shl_factor_fn(fn0):
    if (not al_truthy(xa_air_opt_loop_enabled_p(fn0))):
        return fn0
    else:
        f_base0 = xa_air_opt_l_shl_factor_core(fn0)
        f_base1 = xa_air_opt_l_cold_sink_fn(f_base0)
        f_base = (
            f_base1
            if (al_eq(f_base0, fn0) and al_eq(f_base1, f_base0))
            else xa_air_opt_l_shl_factor_core(f_base1)
        )
        ur = xa_air_opt_uiv2_fn_ex(f_base)
        fu = head(ur)
        f60_all = tail(ur)
        if al_eq(fu, f_base):
            return f_base
        else:
            c_base = xa_air_opt_sf_loop_cost(f_base)
            fc = xa_air_opt_sf_clean(fu, f60_all)
            c_all = xa_air_opt_sf_loop_cost(fc)
            if (c_all < c_base):
                return fc
            else:
                return xa_air_opt_sf_uiv_greedy(f_base, {}, 0, 6, c_base)

# Selects up to 4 invariant LUT groups with >= 2 checks each (requiring >= 3 total checks across groups).
def xa_air_opt_l_lut_pick_groups(ks, grp, acc, ng: int, tot: int):
    if ((ks is None) or (ng >= 4)):
        if (tot >= 3):
            return reverse(acc)
        else:
            return None
    else:
        e = grp.get(head(ks))
        n = xa_list_len(nth(3, e))
        if (n >= 2):
            return xa_air_opt_l_lut_pick_groups(tail(ks), grp, cons(e, acc), al_wrap((ng + 1)), al_wrap((tot + n)))
        else:
            return xa_air_opt_l_lut_pick_groups(tail(ks), grp, acc, ng, tot)

# Concatenates all bounds-check block IDs from selected LUT groups `gs`.
def xa_air_opt_l_lut_all_bids(gs, acc):
    if (gs is None):
        return acc
    else:
        return xa_air_opt_l_lut_all_bids(tail(gs), xa_append_fast(nth(3, head(gs)), acc))

# Emits combined preheader LUT guard `AND_i (umax_i <u len(v_i))`, returning `(ok-op . ms)`.
def xa_air_opt_l_lut_emit_conds(gs, am, ms, acc_ok, fx):
    if (gs is None):
        return cons(acc_ok, ms)
    else:
        g = head(gs)
        v = nth(0, g)
        form = nth(1, g)
        umax = nth(2, g)
        vop = (am.get(v) if (v in am) else [sym("var"), v])
        l0 = xa_air_opt_loop_emit(
            ms,
            "lut_l",
            "i64",
            "l.load",
            [[sym("imm-type"), "i64"], vop, [sym("imm-i"), (6 if al_eq(form, sym("str6")) else 3)]],
            fx
        )
        l1 = (
            xa_air_opt_loop_emit(tail(l0), "lut_s", "i64", "l.shl", [head(l0), [sym("imm-i"), 3]], fx)
            if al_eq(form, sym("pvec3s"))
            else l0
        )
        ok = xa_air_opt_loop_emit(tail(l1), "lut_ok", "b1", "l.ult", [[sym("imm-i"), umax], head(l1)], fx)
        if (acc_ok is None):
            return xa_air_opt_l_lut_emit_conds(tail(gs), am, tail(ok), head(ok), fx)
        else:
            z0 = xa_air_opt_loop_emit(tail(ok), "lut_z", "i64", "l.zext", [[sym("imm-type"), "i64"], acc_ok], fx)
            z1 = xa_air_opt_loop_emit(tail(z0), "lut_z", "i64", "l.zext", [[sym("imm-type"), "i64"], head(ok)], fx)
            ad = xa_air_opt_loop_emit(tail(z1), "lut_a", "i64", "l.and", [head(z0), head(z1)], fx)
            cb = xa_air_opt_loop_emit(tail(ad), "lut_c", "b1", "l.ne", [head(ad), [sym("imm-i"), 0]], fx)
            return xa_air_opt_l_lut_emit_conds(tail(gs), am, tail(cb), head(cb), fx)

# Clears `lb1` across GC/arena barriers in `xa-air-opt-gvn-insts`, otherwise returns `lb1` unchanged.
def xa_air_opt_gvn_lb1_next(op, attrs, lb1):
    if (al_num_eq(al_len(lb1), 0) or
        ((not al_equal(op, "h.arena.exit")) and (not al_truthy(xa_air_opt_gvn_barrier_p(op, attrs))))):
        return lb1
    else:
        return {}

# Branch descriptor for GVN edge propagation: delegates to `xa-air-opt-gvn-branch` with block-local `lb1` fallback.
def xa_air_opt_gvn_branch_ex(term, av, tests, lb1):
    b0 = xa_air_opt_gvn_branch(term, av, tests)
    if (not (b0 is None)):
        return b0
    else:
        return xa_air_opt_gvn_branch_lb1(term, av, tests, lb1)

# Describes a branch on a block-local non-CSE'd AIR-L comparison whose key is still live in `av`.
def xa_air_opt_gvn_branch_lb1(term, av, tests, lb1):
    if ((not (term is None)) and
        al_equal(str(xa_air_term_op(term)), "br") and
        (al_len(lb1) > 0) and
        (al_len(av[0]) > 0)):
        args = xa_air_term_args(term)
        c = head(args)
        name = (xa_air_v_op_arg1(c) if al_eq(xa_air_v_op_tag(c), sym("var")) else None)
        key = (tests.get(name) if ((not (name is None)) and (name in lb1)) else None)
        tn = xa_air_v_op_arg1(nth(1, args))
        fn = xa_air_v_op_arg1(nth(2, args))
        if (stringp(key) and (not al_equal(tn, fn)) and pairp(av[0].get(key))):
            return [key, tn, fn]
        else:
            return None
    else:
        return None

# True when every variable link from `op` through single-pred params / `h.check` / `h.refine` to its defining box
# has `use-cnt == 1` and is not `rt_b_f64` (which returns an existing boxed `f64` input unchanged), ensuring no
# sibling return slot, closure, or data structure observes the box's `eq` identity.
# local
def xa_air_ipa_chain_uniq_p(op, vt, blocks, inc1, uc, fuel: int) -> bool:
    if ((uc is None) or (fuel <= 0) or (not al_eq(xa_air_v_op_tag(op), sym("var")))):
        return None
    else:
        nm = xa_air_v_op_arg1(op)
        ve = vt.get(nm)
        dop = (str(nth(5, ve)) if (pairp(ve) and (not (nth(5, ve) is None))) else "")
        if (not al_num_eq(xa_air_ipa_get_cnt(uc, nm), 1)):
            return None
        elif al_equal(dop, "param"):
            blk = al_vec_ref(blocks, nth(3, ve))
            args = inc1.get(xa_air_blk_name(blk))
            j = (-1 if (args is None) else xa_air_opt_sf_param_pos(xa_air_blk_params(blk), nm, 0))
            if ((j < 0) or (j >= xa_list_len(args))):
                return None
            else:
                return xa_air_ipa_chain_uniq_p(nth(j, args), vt, blocks, inc1, uc, al_wrap((fuel - 1)))
        elif (al_equal(dop, "h.check") or al_equal(dop, "h.refine")):
            ins = xa_air_ipa_def_inst(nm, vt, blocks)
            args = (None if (ins is None) else xa_air_inst_args(ins))
            src = (nth(1, args) if al_equal(dop, "h.check") else head(args))
            if (src is None):
                return None
            else:
                return xa_air_ipa_chain_uniq_p(src, vt, blocks, inc1, uc, al_wrap((fuel - 1)))
        elif al_equal(dop, "call.rt"):
            ins = xa_air_ipa_def_inst(nm, vt, blocks)
            args = (None if (ins is None) else xa_air_inst_args(ins))
            return al_bool((not (pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                (al_equal(str(xa_air_v_op_arg1(head(args))), "rt_b_f64") or
                    al_equal(str(xa_air_v_op_arg1(head(args))), "rt_b_f64_i64")))))
        else:
            return True

# Classifies a freshly allocated `f64` box operand as `'fresh` only when its entire use chain is single-use, else `'f64`.
def xa_air_ipa_fresh_cls(op, ctx):
    uc = nth(4, ctx)
    if ((uc is None) or
        al_truthy(xa_air_ipa_chain_uniq_p(op, nth(0, ctx), nth(1, ctx), nth(2, ctx), uc, 16))):
        return sym("fresh")
    else:
        return sym("f64")

# True when no subsequent `h.refine` in `insts[i..n)` would remain pinned after folding an earlier `h.refine` to `h.const`.
def xa_air_opt_h_refine_prefix_ok_p(insts, i, n, cval_m):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        op = xa_air_inst_op(ins)
        opstr = (op if stringp(op) else str(op))
        if (not al_equal(opstr, "h.refine")):
            return True
        else:
            dsts = xa_air_inst_dsts(ins)
            d0 = (xa_air_v_dst_name(head(dsts)) if pairp(dsts) else None)
            args = xa_air_inst_args(ins)
            cv = (xa_air_opt_h_resolve_cval(head(args), cval_m) if (stringp(d0) and pairp(args)) else None)
            if (pairp(cv) and al_eq(head(cv), sym("fix")) and (xa_air_inst_attrs(ins) is None)):
                return xa_air_opt_h_refine_prefix_ok_p(insts, al_wrap((i + 1)), n, map_put(cval_m, d0, cv))
            else:
                return None

