# [Alien pure view (python) | 157 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Straight-line proof that caller-saved GPR `r` (`0..7`) is overwritten before read at the start of `xs` (never crosses branches/calls/labels).
# local
def xa_be_a64_sw_reg_dead_body_p(xs, r, fuel):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_kills_gpr_p(ins, r)):
            return True
        elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz-far")) or al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("svc")) or al_equal(__xar_k, sym("brk")) else None))(op)):
            return None
        elif al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, r)):
            return xa_be_a64_sw_reg_dead_body_p(tail(xs), r, al_wrap((fuel - 1)))
        else:
            return None

# Skip leading labels at a target tail and test whether caller-saved GPR `r` is overwritten before any read.
# local
def xa_be_a64_sw_reg_dead_at_p(xs, r):
    body = xa_be_a64_peep_first_nonlbl_tail(xs)
    if (body is None):
        return None
    else:
        return xa_be_a64_sw_reg_dead_body_p(body, r, 8)

# Return true if any restore `(mov-rr _ s)` in `rs` reads GPR `r`.
# local
def xa_be_a64_sw_restores_read_p(rs, r):
    if (rs is None):
        return None
    elif (al_eq(head(head(rs)), sym("mov-rr")) and al_num_eq(nth(2, head(rs)), r)):
        return True
    else:
        return xa_be_a64_sw_restores_read_p(tail(rs), r)

# Drop dead caller-saved (`x0..x7`) rename restores whose destination is proven overwritten before read at `target-xs`.
# local
def xa_be_a64_sw_prune_restores(rs, target_xs, acc):
    if (rs is None):
        return reverse(acc)
    elif (target_xs is None):
        return xa_append_fast(reverse(acc), rs)
    else:
        ins = head(rs)
        r1 = tail(rs)
        if (al_eq(head(ins), sym("mov-rr")) and
            (nth(1, ins) >= 0) and
            (nth(1, ins) <= 7) and
            (not al_truthy(xa_be_a64_sw_restores_read_p(r1, nth(1, ins)))) and
            al_truthy(xa_be_a64_sw_reg_dead_at_p(target_xs, nth(1, ins)))):
            return xa_be_a64_sw_prune_restores(r1, target_xs, acc)
        else:
            return xa_be_a64_sw_prune_restores(r1, target_xs, cons(ins, acc))

# Emit rewritten hoisted prefix, shared `.Lsw_*` / `.Lswp_*` direct, split, 2-way, inverted-split, and framed stubs.
# If a `'framed` branch targets `rem-lbl` (with identical `restores`), it jumps directly to shared `fall-lbl` on `pro`.
def xa_be_a64_sw_rewrite_pfx(xs, pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href_m, cmod, pfx_acc, stubs_acc):
    if (xs is None):
        return [reverse(pfx_acc), reverse(stubs_acc), href_m, cmod]
    else:
        it = head(xs)
        if al_eq(head(it), sym("sw-br")):
            br_ins = nth(1, it)
            tgt = nth(2, it)
            stub = nth(3, it)
            stag = (head(stub) if pairp(stub) else None)
            hc = href_m.get(tgt)
            href1 = (
                href_m
                if al_eq(stag, sym("framed"))
                else map_put(href_m, tgt, (1 if (hc is None) else al_wrap((hc + 1))))
            )
            if al_eq(stag, sym("framed")):
                if ((not (rem_lbl is None)) and
                    (not (fall_lbl is None)) and
                    al_equal(nth(1, stub), rem_lbl) and
                    al_equal(nth(2, stub), fall_restores)):
                    return xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, cmod, cons(xa_be_a64_sw_retarget_br(br_ins, fall_lbl), pfx_acc), stubs_acc)
                else:
                    lp = xa_cmod_label(".Lswp_", cmod)
                    plbl = head(lp)
                    cmod1 = tail(lp)
                    rm1 = xa_be_a64_sw_prune_restores(nth(2, stub), xa_be_a64_sw_find_lbl_tail(full_rest, nth(1, stub)), None)
                    st1 = cons(
                        [sym("b"), nth(1, stub)],
                        xa_rev_prepend(rm1, xa_rev_prepend(pro, cons([sym("lbl"), plbl], stubs_acc)))
                    )
                    return xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, cmod1, cons(xa_be_a64_sw_retarget_br(br_ins, plbl), pfx_acc), st1)
            elif al_eq(stag, sym("split")):
                lp = xa_cmod_label(".Lsw_", cmod)
                slbl = head(lp)
                cmod1 = tail(lp)
                lp2 = xa_cmod_label(".Lswp_", cmod1)
                plbl = head(lp2)
                cmod2 = tail(lp2)
                rm1 = xa_be_a64_sw_prune_restores(nth(5, stub), xa_be_a64_sw_find_lbl_tail(full_rest, nth(3, stub)), None)
                st1 = xa_rev_prepend(
                    nth(4, stub),
                    cons(
                        xa_be_a64_sw_retarget_br(nth(2, stub), plbl),
                        xa_rev_prepend(nth(1, stub), cons([sym("lbl"), slbl], stubs_acc))
                    )
                )
                st2 = cons(
                    [sym("b"), nth(3, stub)],
                    xa_rev_prepend(rm1, xa_rev_prepend(pro, cons([sym("lbl"), plbl], st1)))
                )
                return xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, cmod2, cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc), st2)
            elif al_eq(stag, sym("exit2")):
                lp = xa_cmod_label(".Lsw_", cmod)
                slbl = head(lp)
                cmod1 = tail(lp)
                em = xa_be_a64_sw_emit_steps(nth(1, stub), pro, cmod1, {}, [[sym("lbl"), slbl]], stubs_acc)
                st1 = xa_rev_prepend(nth(2, stub), nth(0, em))
                sa1 = xa_append_fast(st1, nth(1, em))
                return xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, nth(2, em), cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc), sa1)
            elif al_eq(stag, sym("inv-split")):
                lp = xa_cmod_label(".Lsw_", cmod)
                slbl = head(lp)
                cmod1 = tail(lp)
                lp2 = xa_cmod_label(".Lswp_", cmod1)
                plbl = head(lp2)
                cmod2 = tail(lp2)
                rm1 = xa_be_a64_sw_prune_restores(nth(3, stub), xa_be_a64_sw_find_lbl_tail(full_rest, nth(1, stub)), None)
                em = xa_be_a64_sw_emit_steps(nth(2, stub), pro, cmod2, {}, [[sym("lbl"), slbl]], stubs_acc)
                st1 = cons([sym("b"), plbl], nth(0, em))
                sa1 = xa_append_fast(st1, nth(1, em))
                sa2 = cons(
                    [sym("b"), nth(1, stub)],
                    xa_rev_prepend(rm1, xa_rev_prepend(pro, cons([sym("lbl"), plbl], sa1)))
                )
                return xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, nth(2, em), cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc), sa2)
            else:
                key = cons(tgt, stub)
                if (key in stub_lbl_m):
                    return xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href1, cmod, cons(xa_be_a64_sw_retarget_br(br_ins, stub_lbl_m.get(key)), pfx_acc), stubs_acc)
                else:
                    lp = xa_cmod_label(".Lsw_", cmod)
                    slbl = head(lp)
                    cmod1 = tail(lp)
                    st1 = xa_rev_prepend(stub, cons([sym("lbl"), slbl], stubs_acc))
                    return xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, map_put(stub_lbl_m, key, slbl), href1, cmod1, cons(xa_be_a64_sw_retarget_br(br_ins, slbl), pfx_acc), st1)
        else:
            return xa_be_a64_sw_rewrite_pfx(tail(xs), pro, rem_lbl, fall_lbl, fall_restores, full_rest, stub_lbl_m, href_m, cmod, cons(it, pfx_acc), stubs_acc)

# Build the set of original exit labels rendered completely dead after hoisting (all refs hoisted, no fall-in, no inner lbl).
def xa_be_a64_sw_dead_lbls(ks, href_m, ref_m, fall_m, clean_m, acc):
    if (ks is None):
        return acc
    else:
        l = head(ks)
        hc = href_m.get(l)
        rc = ref_m.get(l)
        eb = clean_m.get(l)
        return xa_be_a64_sw_dead_lbls(tail(ks), href_m, ref_m, fall_m, clean_m, (
            map_put(acc, l, True)
            if (al_truthy(xa_be_a64_peep_local_lbl_p(l)) and
                (not (l in fall_m)) and
                (not (eb is None)) and
                (al_eq(nth(0, eb), sym("ret")) or
                    al_eq(nth(0, eb), sym("tail")) or
                    al_eq(nth(0, eb), sym("trap"))) and
                (not al_truthy(nth(4, eb))) and
                (not (hc is None)) and
                (not (rc is None)) and
                al_num_eq(hc, rc))
            else acc
        ))

# Strip completely dead single-block exit bodies for labels in `dead-m` from `rem`, stopping before any other `(lbl ...)`.
def xa_be_a64_sw_drop_dead_exits(xs, dead_m, skipping, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_truthy(skipping) and al_eq(op, sym("lbl"))):
            if (nth(1, ins) in dead_m):
                return xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, True, acc)
            else:
                return xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, None, cons(ins, acc))
        elif al_truthy(skipping):
            is_end = (
                al_eq(op, sym("ret")) or
                (
                    al_eq(op, sym("b")) or
                    (al_eq(op, sym("b-far")) or (al_eq(op, sym("brk")) or al_eq(op, sym("br"))))
                )
            )
            return xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, al_bool((not al_truthy(is_end))), acc)
        elif (al_eq(op, sym("lbl")) and (nth(1, ins) in dead_m)):
            return xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, True, acc)
        else:
            return xa_be_a64_sw_drop_dead_exits(tail(xs), dead_m, None, cons(ins, acc))

# Scan a pure entry loop starting at `(lbl hdr)` up to `(b hdr)` (<= 32 pure ops, zero `x16`/`x17`/`x19..x28`),
# returning `(list loop-insns int-lbl-m br-tgts)` or nil.
def xa_be_a64_sw_scan_pure_loop(xs, hdr, k, int_m, tgts, acc):
    if ((xs is None) or (k > 32)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_eq(op, sym("b")) and al_equal(nth(1, ins), hdr)):
            return [reverse(cons(ins, acc)), int_m, tgts]
        elif (al_eq(op, sym("lbl")) and al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins)))):
            return xa_be_a64_sw_scan_pure_loop(tail(xs), hdr, al_wrap((k + 1)), map_put(int_m, nth(1, ins), True), tgts, cons(ins, acc))
        elif (not (xa_be_a64_sw_br_info(ins) is None)):
            bi = xa_be_a64_sw_br_info(ins)
            rr = nth(1, bi)
            tgt = nth(2, bi)
            if ((not al_truthy(xa_be_a64_peep_local_lbl_p(tgt))) or
                ((rr >= 0) and (not al_num_eq((al_wrap((1 << (rr & 63))) & 536805376), 0)))):
                return None
            else:
                return xa_be_a64_sw_scan_pure_loop(tail(xs), hdr, al_wrap((k + 1)), int_m, cons(tgt, tgts), cons(ins, acc))
        else:
            pi = xa_be_a64_sw_pure_info(ins)
            if ((not (pi is None)) and
                al_num_eq((head(pi) & 536805376), 0) and
                al_num_eq((tail(pi) & 536805376), 0)):
                return xa_be_a64_sw_scan_pure_loop(tail(xs), hdr, al_wrap((k + 1)), int_m, tgts, cons(ins, acc))
            else:
                return None

# Find the instruction list immediately following `(lbl tgt)` in `xs`, or nil.
def xa_be_a64_sw_find_lbl_tail(xs, tgt):
    if (xs is None):
        return None
    elif (al_eq(head(head(xs)), sym("lbl")) and al_equal(nth(1, head(xs)), tgt)):
        return tail(xs)
    else:
        return xa_be_a64_sw_find_lbl_tail(tail(xs), tgt)

# Classify every branch target of a pure entry loop into internal, frameless exit (direct, `'exit2`, or `'inv-split`),
# or framed target (`<= 2`); returns `(list ok-p exit-stubs-m framed-lbls)` or nil.
def xa_be_a64_sw_classify_loop_tgts(tgts, int_m, ex2_m, full_rest, x16_ok, x17_ok, exit_m, fr_m, fr_cnt):
    if (tgts is None):
        if ((al_len(exit_m) >= 1) and (fr_cnt <= 2)):
            return [True, exit_m, fr_m]
        else:
            return None
    else:
        tgt = head(tgts)
        if ((tgt in int_m) or (tgt in exit_m) or (tgt in fr_m)):
            return xa_be_a64_sw_classify_loop_tgts(tail(tgts), int_m, ex2_m, full_rest, x16_ok, x17_ok, exit_m, fr_m, fr_cnt)
        elif (tgt in ex2_m):
            st = xa_be_a64_sw_build_stub_r6(ex2_m.get(tgt), {}, None, 536608768, None, None)
            if (st is None):
                return None
            else:
                return xa_be_a64_sw_classify_loop_tgts(tail(tgts), int_m, ex2_m, full_rest, x16_ok, x17_ok, map_put(exit_m, tgt, st), fr_m, fr_cnt)
        else:
            ltail = (
                xa_be_a64_sw_find_lbl_tail(full_rest, tgt)
                if ((al_truthy(x16_ok) or al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, 16))) and
                    (al_truthy(x17_ok) or al_truthy(xa_be_a64_sw_lbl_scratch_dead_p(full_rest, tgt, 17))))
                else None
            )
            inv = (None if (ltail is None) else xa_be_a64_sw_parse_inv_split(tgt, ltail, 0, None, None, 0, ex2_m))
            inv_st = (None if (inv is None) else xa_be_a64_sw_build_stub_r6(inv, {}, None, 536608768, None, None))
            if (not (inv_st is None)):
                return xa_be_a64_sw_classify_loop_tgts(tail(tgts), int_m, ex2_m, full_rest, x16_ok, x17_ok, map_put(exit_m, tgt, inv_st), fr_m, fr_cnt)
            elif ((fr_cnt < 2) and (not (ltail is None))):
                return xa_be_a64_sw_classify_loop_tgts(tail(tgts), int_m, ex2_m, full_rest, x16_ok, x17_ok, exit_m, map_put(fr_m, tgt, True), al_wrap((fr_cnt + 1)))
            else:
                return None

# Allocate fresh `.Lswl_*`/`.Lsw_*`/`.Lswp_*` labels for a cloned pure entry loop.
def xa_be_a64_sw_alloc_lbl_map(ks, pfx, cmod, m):
    if (ks is None):
        return cons(m, cmod)
    else:
        lp = xa_cmod_label(pfx, cmod)
        nl = head(lp)
        return xa_be_a64_sw_alloc_lbl_map(tail(ks), pfx, tail(lp), map_put(m, head(ks), nl))

# Rewrite labels and branch targets inside a cloned pure entry loop using `lmap`.
def xa_be_a64_sw_clone_loop_insns(xs, lmap, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            return xa_be_a64_sw_clone_loop_insns(tail(xs), lmap, cons([sym("lbl"), lmap.get(nth(1, ins))], acc))
        elif al_eq(op, sym("b")):
            return xa_be_a64_sw_clone_loop_insns(tail(xs), lmap, cons([sym("b"), lmap.get(nth(1, ins))], acc))
        elif (not (xa_be_a64_sw_br_info(ins) is None)):
            tgt = nth(2, xa_be_a64_sw_br_info(ins))
            return xa_be_a64_sw_clone_loop_insns(tail(xs), lmap, cons(xa_be_a64_sw_retarget_br(ins, lmap.get(tgt)), acc))
        else:
            return xa_be_a64_sw_clone_loop_insns(tail(xs), lmap, cons(ins, acc))

# Emit frameless exit stubs (flat, `'exit2`, or `'inv-split`) for a cloned pure entry loop; returns `(cons insns cmod)`.
def xa_be_a64_sw_emit_loop_exits(ks, exit_m, lmap, pro, cmod, acc):
    if (ks is None):
        return cons(reverse(acc), cmod)
    else:
        k = head(ks)
        slbl = lmap.get(k)
        stub = exit_m.get(k)
        stag = (head(stub) if pairp(stub) else None)
        if al_eq(stag, sym("exit2")):
            em = xa_be_a64_sw_emit_steps(nth(1, stub), pro, cmod, {}, [[sym("lbl"), slbl]], acc)
            st1 = xa_rev_prepend(nth(2, stub), nth(0, em))
            sa1 = xa_append_fast(st1, nth(1, em))
            return xa_be_a64_sw_emit_loop_exits(tail(ks), exit_m, lmap, pro, nth(2, em), sa1)
        elif al_eq(stag, sym("inv-split")):
            steps = nth(2, stub)
            s0 = head(steps)
            inv0 = (
                xa_be_a64_peep_invert_br(nth(1, s0), 0)
                if (pairp(s0) and
                    pairp(tail(steps)) and
                    pairp(nth(2, s0)) and
                    (not al_eq(head(nth(2, s0)), sym("exit2"))) and
                    (xa_list_len(nth(2, s0)) <= 4))
                else None
            )
            if (not (inv0 is None)):
                lp1 = xa_cmod_label(".Lsw_", cmod)
                rlbl = head(lp1)
                lp2 = xa_cmod_label(".Lswp_", tail(lp1))
                plbl = head(lp2)
                em = xa_be_a64_sw_emit_steps(tail(steps), pro, tail(lp2), {}, [[sym("lbl"), rlbl]], acc)
                fast = xa_rev_prepend(
                    nth(2, s0),
                    cons(xa_be_a64_sw_retarget_br(inv0, rlbl), xa_rev_prepend(nth(0, s0), [[sym("lbl"), slbl]]))
                )
                rest_b = cons([sym("b"), plbl], nth(0, em))
                sa1 = xa_append_fast(rest_b, xa_append_fast(fast, nth(1, em)))
                sa2 = cons([sym("b"), nth(1, stub)], xa_rev_prepend(pro, cons([sym("lbl"), plbl], sa1)))
                return xa_be_a64_sw_emit_loop_exits(tail(ks), exit_m, lmap, pro, nth(2, em), sa2)
            else:
                lp2 = xa_cmod_label(".Lswp_", cmod)
                plbl = head(lp2)
                em = xa_be_a64_sw_emit_steps(steps, pro, tail(lp2), {}, [[sym("lbl"), slbl]], acc)
                st1 = cons([sym("b"), plbl], nth(0, em))
                sa1 = xa_append_fast(st1, nth(1, em))
                sa2 = cons([sym("b"), nth(1, stub)], xa_rev_prepend(pro, cons([sym("lbl"), plbl], sa1)))
                return xa_be_a64_sw_emit_loop_exits(tail(ks), exit_m, lmap, pro, nth(2, em), sa2)
        else:
            return xa_be_a64_sw_emit_loop_exits(tail(ks), exit_m, lmap, pro, cmod, xa_rev_prepend(stub, cons([sym("lbl"), slbl], acc)))

# Emit framed transition stubs `<pro>; (b L_fr)` for a cloned pure entry loop.
def xa_be_a64_sw_emit_loop_frs(ks, pro, lmap, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xa_be_a64_sw_emit_loop_frs(tail(ks), pro, lmap, cons([sym("b"), k], xa_rev_prepend(pro, cons([sym("lbl"), lmap.get(k)], acc))))

# Pure entry-loop frameless shrink-wrap (for flat-list loops like `bm-count-list`): clones a pure caller-saved-only
# entry loop before `pro`, exiting framelessly on base cases and materializing `pro` lazily on the first framed branch.
def xa_be_a64_sw_try_pure_loop(pre_pro, pro, rest, ex2_m, x16_ok, x17_ok, cmod):
    if ((rest is None) or
        (not al_eq(head(head(rest)), sym("lbl"))) or
        (not al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, head(rest))))) or
        (xa_list_len(pro) > 16)):
        return None
    else:
        hdr = nth(1, head(rest))
        sc = xa_be_a64_sw_scan_pure_loop(tail(rest), hdr, 0, map_put({}, hdr, True), None, [head(rest)])
        if (sc is None):
            return None
        else:
            cl = xa_be_a64_sw_classify_loop_tgts(nth(2, sc), nth(1, sc), ex2_m, rest, x16_ok, x17_ok, {}, {}, 0)
            if (cl is None):
                return None
            else:
                exit_m = nth(1, cl)
                fr_m = nth(2, cl)
                r1 = xa_be_a64_sw_alloc_lbl_map(map_keys(nth(1, sc)), ".Lswl_", cmod, {})
                r2 = xa_be_a64_sw_alloc_lbl_map(map_keys(exit_m), ".Lsw_", tail(r1), head(r1))
                r3 = xa_be_a64_sw_alloc_lbl_map(map_keys(fr_m), ".Lswp_", tail(r2), head(r2))
                lmap = head(r3)
                cloop = xa_be_a64_sw_clone_loop_insns(nth(0, sc), lmap, None)
                ex_pr = xa_be_a64_sw_emit_loop_exits(map_keys(exit_m), exit_m, lmap, pro, tail(r3), None)
                fr_insns = xa_be_a64_sw_emit_loop_frs(map_keys(fr_m), pro, lmap, None)
                ir1 = xa_append_fast(
                    pre_pro,
                    xa_append_fast(cloop, xa_append_fast(head(ex_pr), xa_append_fast(rest, fr_insns)))
                )
                return cons(ir1, tail(ex_pr))

# Verify a framed function has no escaping `x29` addresses, no `[sp, ...]` outgoing arg stores, and at least one SV `bl`
# candidate for sibling tail-call optimization.
def xa_be_a64_tco_fn_ok_p(xs, sv_m, has_cand):
    if (xs is None):
        return has_cand
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("bl")):
            tgt = nth(1, ins)
            if (stringp(tgt) and al_truthy(xa_be_a64_str_pfx_p(tgt, "rt_acr_"))):
                return None
            else:
                cand = (
                    (
                        al_or(
                            xa_be_a64_tco_rt_ok_p(tgt),
                            lambda: (
                                al_bool((not (sv_m is None))) and
                                (al_bool((not al_eq(sv_m, True))) and al_bool((tgt in sv_m)))
                            )
                        )
                        if (not al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt)))
                        else None
                    )
                    if stringp(tgt)
                    else None
                )
                return xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, (has_cand if al_truthy(has_cand) else cand))
        elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")):
            if al_equal(nth(2, ins), 29):
                return None
            else:
                return xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
        elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
            if (al_equal(nth(2, ins), 29) or
                al_equal(nth(3, ins), 29) or
                al_equal(nth(2, ins), 31) or
                al_equal(nth(3, ins), 31)):
                return None
            else:
                return xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
        elif al_equal(__xar_case_k, sym("mov-rr")):
            if (al_equal(nth(2, ins), 29) and (not al_equal(nth(1, ins), 31))):
                return None
            else:
                return xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
        elif al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")):
            if al_equal(nth(2, ins), 31):
                return None
            else:
                return xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
        elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")):
            if al_equal(nth(3, ins), 31):
                return None
            else:
                return xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)
        else:
            return xa_be_a64_tco_fn_ok_p(tail(xs), sv_m, has_cand)

# Parse a canonical framed epilogue `[optional str xzr,[x28,#224]]; 0..8 cs restores; mov sp,x29; ldp x29,x30; ret`
# (or 1-hop `b L_epi` via `epi-m`), returning `(cons forward-epi-without-ret-or-mvclr tail)` or nil.
def xa_be_a64_tco_match_epi(xs, nrest, seen_clr, epi_m, acc):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((not al_truthy(seen_clr)) and
            al_num_eq(nrest, 0) and
            al_equal(ins, [sym("str-x"), 31, 28, 224])):
            return xa_be_a64_tco_match_epi(tail(xs), nrest, True, epi_m, acc)
        elif ((nrest < 8) and
            al_eq(op, sym("ldur-x")) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) < 0) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25)):
            return xa_be_a64_tco_match_epi(tail(xs), al_wrap((nrest + 1)), seen_clr, epi_m, cons(ins, acc))
        elif ((nrest < 8) and
            al_eq(op, sym("ldp-off")) and
            al_equal(nth(3, ins), 29) and
            (nth(4, ins) < 0) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25) and
            (nth(2, ins) >= 19) and
            (nth(2, ins) <= 25)):
            return xa_be_a64_tco_match_epi(tail(xs), al_wrap((nrest + 1)), seen_clr, epi_m, cons(ins, acc))
        elif ((nrest < 8) and
            al_eq(op, sym("ldur-d")) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) < 0) and
            (nth(1, ins) >= 8) and
            (nth(1, ins) <= 15)):
            return xa_be_a64_tco_match_epi(tail(xs), al_wrap((nrest + 1)), seen_clr, epi_m, cons(ins, acc))
        elif ((nrest < 8) and
            al_eq(op, sym("ldp-d-off")) and
            al_equal(nth(3, ins), 29) and
            (nth(4, ins) < 0) and
            (nth(1, ins) >= 8) and
            (nth(1, ins) <= 15) and
            (nth(2, ins) >= 8) and
            (nth(2, ins) <= 15)):
            return xa_be_a64_tco_match_epi(tail(xs), al_wrap((nrest + 1)), seen_clr, epi_m, cons(ins, acc))
        elif (al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [sym("ldp-post"), 29, 30, 31, 2]) and
            pairp(tail(tail(xs))) and
            al_eq(head(nth(2, xs)), sym("ret"))):
            return cons(
                reverse(cons([sym("ldp-post"), 29, 30, 31, 2], cons([sym("mov-rr"), 31, 29], acc))),
                tail(tail(tail(xs)))
            )
        elif (al_num_eq(nrest, 0) and
            al_eq(op, sym("b")) and
            (not (epi_m is None)) and
            (nth(1, ins) in epi_m)):
            return cons(epi_m.get(nth(1, ins)), tail(xs))
        else:
            return None

# Collect local shared-epilogue labels (`L -> forward-epi-insns`) for sibling TCO.
def xa_be_a64_tco_collect_epis(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("lbl")) and al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins)))):
            ep = xa_be_a64_tco_match_epi(tail(xs), 0, None, None, None)
            return xa_be_a64_tco_collect_epis(tail(xs), (m if (ep is None) else map_put(m, nth(1, ins), head(ep))))
        else:
            return xa_be_a64_tco_collect_epis(tail(xs), m)

# Rewrite `bl sv-callee; [str xzr,[x28,#224]]; <epi>; ret` into `<epi>; b sv-callee`.
def xa_be_a64_tco_rewrite(xs, sv_m, epi_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("bl")) and
            al_truthy((
                lambda tgt:
                    (
                        (
                            al_or(
                                xa_be_a64_tco_rt_ok_p(tgt),
                                lambda: (
                                    al_bool((not (sv_m is None))) and
                                    (al_bool((not al_eq(sv_m, True))) and al_bool((tgt in sv_m)))
                                )
                            )
                            if (not al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt)))
                            else None
                        )
                        if stringp(tgt)
                        else None
                    )
            )(nth(1, ins)))):
            ep = xa_be_a64_tco_match_epi(tail(xs), 0, None, epi_m, None)
            if (ep is None):
                return xa_be_a64_tco_rewrite(tail(xs), sv_m, epi_m, cons(ins, acc))
            else:
                return xa_be_a64_tco_rewrite(tail(ep), sv_m, epi_m, cons([sym("b"), nth(1, ins)], xa_rev_prepend(head(ep), acc)))
        else:
            return xa_be_a64_tco_rewrite(tail(xs), sv_m, epi_m, cons(ins, acc))

# Runtime helpers the sibling TCO may tail-jump to: single-value allocators (`xa-be-a64-peep-rt-sv-p`) whose only
# failure, out of memory, is a fatal exit. Every other helper can raise a catchable error (`vec-ref` out of bounds,
# `car` of a non-pair, a non-fixnum `+`), whose backtrace would lose the frame of the function that tail-jumped, the one
# whose operation failed; x86-64 keeps that call a call, so both targets print the same frames.
def xa_be_a64_tco_rt_ok_p(lbl):
    return (
        stringp(lbl) and
        (al_equal(lbl, "rt_alloc") or (al_equal(lbl, "rt_alloc_slow") or al_equal(lbl, "rt_b_cons")))
    )

# Sibling tail-call optimization for framed non-profiled functions without escaping `x29` or stack args:
# turns `bl sv-callee; [str xzr,[x28,#224]]; <canonical epilogue>; ret` into `<canonical epilogue>; b sv-callee`.
def xa_be_a64_peep_sibling_tco(ir, fr, has_fp_get_p, sv_m):
    if ((ir is None) or
        al_truthy(xa_be_a64_fr_frameless_p(fr)) or
        (not (xa_be_a64_fr_prof_fid(fr) is None)) or
        (xa_be_a64_fr_alloca_base(fr) < 0) or
        al_truthy(has_fp_get_p)):
        return ir
    elif (not al_truthy(xa_be_a64_tco_fn_ok_p(ir, sv_m, None))):
        return ir
    else:
        epi_m = xa_be_a64_tco_collect_epis(ir, {})
        return xa_be_a64_tco_rewrite(ir, sv_m, epi_m, None)

# Identify cold slow-path runtime helpers eligible for cold-call frameless hot-path shrink-wrapping.
def xa_be_a64_ccsw_cold_callee_p(lbl):
    return (
        stringp(lbl) and
        (
            al_bool((al_len(lbl) >= 6)) and
            (
                al_bool(al_num_eq(al_at(lbl, 0), 114)) and
                (
                    al_bool(al_num_eq(al_at(lbl, 1), 116)) and
                    (
                        al_bool(al_num_eq(al_at(lbl, 2), 95)) and
                        (
                            al_equal(lbl, "rt_b_char_code_at") or
                            (
                                al_equal(lbl, "rt_b_vec_ref") or
                                (
                                    al_equal(lbl, "rt_b_string_ref") or
                                    (
                                        al_equal(lbl, "rt_alloc") or
                                        (
                                            al_equal(lbl, "rt_alloc_slow") or
                                            (
                                                al_equal(lbl, "rt_alloc_big") or
                                                (
                                                    al_equal(lbl, "rt_add2") or
                                                    (
                                                        al_equal(lbl, "rt_sub2") or
                                                        (
                                                            al_equal(lbl, "rt_mul2") or
                                                            (
                                                                al_equal(lbl, "rt_div2") or
                                                                (
                                                                    al_equal(lbl, "rt_add2_fold") or
                                                                    (
                                                                        al_equal(lbl, "rt_sub2_fold") or
                                                                        (
                                                                            al_equal(lbl, "rt_mul2_fold") or
                                                                            (
                                                                                al_equal(lbl, "rt_mod2") or
                                                                                (
                                                                                    al_equal(lbl, "rt_neg") or
                                                                                    (
                                                                                        al_equal(lbl, "rt_cmp") or
                                                                                        (
                                                                                            al_equal(lbl, "rt_b_lt") or
                                                                                            (
                                                                                                al_equal(lbl, "rt_b_gt") or
                                                                                                (
                                                                                                    al_equal(lbl, "rt_b_le") or
                                                                                                    (
                                                                                                        al_equal(lbl, "rt_b_ge") or
                                                                                                        (
                                                                                                            al_equal(lbl, "rt_b_num_eq") or
                                                                                                            (
                                                                                                                al_equal(lbl, "rt_b_at") or
                                                                                                                (
                                                                                                                    al_equal(lbl, "rt_rem_slot") or
                                                                                                                    (
                                                                                                                        al_equal(lbl, "rt_b_bytes_skip_ws") or
                                                                                                                        (
                                                                                                                            al_equal(lbl, "rt_b_bytes_scan_atom") or
                                                                                                                            (al_equal(lbl, "rt_b_bytes_find_byte") or al_equal(lbl, "rt_b_error"))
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
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# True if `ins` reads NZCV flags.
def xa_be_a64_ccsw_reads_flags_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("fcsel-d")):
        return True
    else:
        return None

# Check whether straight-line `xs` reads `x16` or `x17` before defining it, or reads NZCV before defining it.
def xa_be_a64_ccsw_setup_ok_p(xs, d16, d17, df):
    if (xs is None):
        return True
    else:
        ins = head(xs)
        op = head(ins)
        if ((not al_truthy(df)) and al_truthy(xa_be_a64_ccsw_reads_flags_p(ins))):
            return None
        elif ((not al_truthy(d16)) and (not al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, 16)))):
            return None
        elif ((not al_truthy(d17)) and (not al_truthy(xa_be_a64_peep_not_reads_gpr_p(ins, 17)))):
            return None
        else:
            return xa_be_a64_ccsw_setup_ok_p(tail(xs), (d16 if al_truthy(d16) else xa_be_a64_peep_kills_gpr_p(ins, 16)), (d17 if al_truthy(d17) else xa_be_a64_peep_kills_gpr_p(ins, 17)), (df if al_truthy(df) else xa_be_a64_peep_flag_sink_p(op)))

# Split a cold block starting right after `(lbl L_cold)` into a cold-block spec:
# - `(list 'trap lbl setup callee rest-after bl-ins)` for noreturn trap blocks, or
# - `(list 'cold lbl setup callee post term-ins uses-fp-p rest-after bl-ins)` for single cold-call blocks, or nil
# (`bl-ins` the original call instruction, re-emitted as the same object; `callee` is it while parsing).
def xa_be_a64_ccsw_parse_cold_blk(lbl, xs, seen_bl, setup_rev, callee, post_rev, uses_fp, k):
    if ((xs is None) or (k > 26)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if al_eq(op, sym("lbl")):
            return None
        elif ((not al_truthy(seen_bl)) and al_eq(op, sym("bl"))):
            tgt = nth(1, ins)
            if ((not al_truthy(uses_fp)) and
                al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt)) and
                pairp(r1) and
                al_eq(head(head(r1)), sym("brk"))):
                if al_truthy(xa_be_a64_ccsw_setup_ok_p(reverse(setup_rev), None, None, None)):
                    return [sym("trap"), lbl, reverse(setup_rev), tgt, tail(r1), ins]
                else:
                    return None
            elif al_truthy(xa_be_a64_ccsw_cold_callee_p(tgt)):
                setup = reverse(setup_rev)
                if al_truthy(xa_be_a64_ccsw_setup_ok_p(setup, None, None, None)):
                    return xa_be_a64_ccsw_parse_cold_blk(lbl, r1, True, setup, ins, None, uses_fp, al_wrap((k + 1)))
                else:
                    return None
            else:
                return None
        elif (al_truthy(seen_bl) and
            al_eq(op, sym("b")) and
            al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins)))):
            return [sym("cold"), lbl, setup_rev, nth(1, callee), reverse(post_rev), ins, uses_fp, r1, callee]
        elif (al_truthy(seen_bl) and
            al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(r1) and
            al_equal(head(r1), [sym("ldp-post"), 29, 30, 31, 2]) and
            pairp(tail(r1)) and
            (al_eq(head(nth(1, r1)), sym("ret")) or
                (al_eq(head(nth(1, r1)), sym("b")) and
                    (not al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, nth(1, r1)))))))):
            return [
                sym("cold"),
                lbl,
                setup_rev,
                nth(1, callee),
                reverse(post_rev),
                nth(1, r1),
                uses_fp,
                tail(tail(r1)),
                callee
            ]
        elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("brk")) or al_equal(__xar_k, sym("svc")) or al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("ldp-post")) else None))(op)):
            return None
        elif (not al_truthy(xa_be_a64_rcs_known_op_p(op))):
            return None
        elif (al_eq(op, sym("adr-lbl")) and al_truthy(xa_be_a64_peep_local_lbl_p(nth(2, ins)))):
            return None
        elif (al_truthy(seen_bl) and
            al_eq(op, sym("ldur-x")) and
            al_equal(nth(2, ins), 29) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25)):
            return xa_be_a64_ccsw_parse_cold_blk(lbl, r1, True, setup_rev, callee, post_rev, uses_fp, al_wrap((k + 1)))
        elif (al_truthy(seen_bl) and
            al_eq(op, sym("ldp-off")) and
            al_equal(nth(3, ins), 29) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25) and
            (nth(2, ins) >= 19) and
            (nth(2, ins) <= 25)):
            return xa_be_a64_ccsw_parse_cold_blk(lbl, r1, True, setup_rev, callee, post_rev, uses_fp, al_wrap((k + 1)))
        elif al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins)):
            if (((al_eq(op, sym("stur-x")) or al_eq(op, sym("ldur-x"))) and
                    al_equal(nth(2, ins), 29) and
                    (nth(3, ins) < -8) and
                    (nth(1, ins) < 29)) or
                ((al_eq(op, sym("stp-off")) or al_eq(op, sym("ldp-off"))) and
                    al_equal(nth(3, ins), 29) and
                    (nth(4, ins) < -1) and
                    (nth(1, ins) < 29) and
                    (nth(2, ins) < 29))):
                return xa_be_a64_ccsw_parse_cold_blk(lbl, r1, seen_bl, (setup_rev if al_truthy(seen_bl) else cons(ins, setup_rev)), callee, (cons(ins, post_rev) if al_truthy(seen_bl) else post_rev), True, al_wrap((k + 1)))
            else:
                return None
        else:
            if ((not al_truthy(seen_bl)) and
                (not al_num_eq(((xa_be_a64_peep_live_ud(ins, 0, 0, None) >> 29) & 66584576), 0))):
                return None
            else:
                return xa_be_a64_ccsw_parse_cold_blk(lbl, r1, seen_bl, (setup_rev if al_truthy(seen_bl) else cons(ins, setup_rev)), callee, (cons(ins, post_rev) if al_truthy(seen_bl) else post_rev), uses_fp, al_wrap((k + 1)))

# Skip a canonical framed hot epilogue `0..8 cs restores; mov sp,x29; ldp x29,x30; (ret | b ext)`,
# returning `(cons term-ins tail)` or nil.
def xa_be_a64_ccsw_match_hot_epi(xs, nrest):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if ((nrest < 8) and
            al_eq(op, sym("ldur-x")) and
            al_equal(nth(2, ins), 29) and
            (nth(3, ins) < 0) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25)):
            return xa_be_a64_ccsw_match_hot_epi(tail(xs), al_wrap((nrest + 1)))
        elif ((nrest < 8) and
            al_eq(op, sym("ldp-off")) and
            al_equal(nth(3, ins), 29) and
            (nth(4, ins) < 0) and
            (nth(1, ins) >= 19) and
            (nth(1, ins) <= 25) and
            (nth(2, ins) >= 19) and
            (nth(2, ins) <= 25)):
            return xa_be_a64_ccsw_match_hot_epi(tail(xs), al_wrap((nrest + 1)))
        elif (al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(tail(xs)) and
            al_equal(nth(1, xs), [sym("ldp-post"), 29, 30, 31, 2]) and
            pairp(tail(tail(xs))) and
            al_truthy((
                lambda tm:
                    (
                        al_eq(head(tm), sym("ret")) or
                        (al_eq(head(tm), sym("b")) and al_bool((not al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, tm))))))
                    )
            )(nth(2, xs)))):
            return cons(nth(2, xs), tail(tail(tail(xs))))
        else:
            return None

# Partition `rest` into hot items (ordinary insns + `'epi-term` stripped epilogues + `'cold-blk` specs),
# returning `(list ok-p items-rev n-cold any-cold-fp)` or `(list nil nil 0 nil)`.
def xa_be_a64_ccsw_partition(xs, prev_term, n_cold, any_fp, acc):
    if (xs is None):
        return [(al_bool((n_cold >= 1)) and al_bool((n_cold <= 12))), reverse(acc), n_cold, any_fp]
    else:
        ins = head(xs)
        op = head(ins)
        r1 = tail(xs)
        if (not al_truthy(xa_be_a64_rcs_known_op_p(op))):
            return [None, None, 0, None]
        elif (al_eq(op, sym("blr")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("svc")) or
            al_eq(op, sym("stp-pre")) or
            al_eq(op, sym("ldp-post"))):
            return [None, None, 0, None]
        elif (al_eq(op, sym("adr-lbl")) and al_truthy(xa_be_a64_peep_local_lbl_p(nth(2, ins)))):
            return [None, None, 0, None]
        elif (al_truthy(prev_term) and
            al_eq(op, sym("lbl")) and
            al_truthy(xa_be_a64_peep_local_lbl_p(nth(1, ins)))):
            cb = xa_be_a64_ccsw_parse_cold_blk(nth(1, ins), r1, None, None, None, None, None, 0)
            if (not (cb is None)):
                is_trap = al_eq(nth(0, cb), sym("trap"))
                return xa_be_a64_ccsw_partition((nth(4, cb) if al_truthy(is_trap) else nth(7, cb)), True, (n_cold if al_truthy(is_trap) else al_wrap((n_cold + 1))), (any_fp if al_truthy(any_fp) else (nth(6, cb) if (not al_truthy(is_trap)) else None)), cons(cb, acc))
            else:
                return xa_be_a64_ccsw_partition(r1, None, n_cold, any_fp, cons(ins, acc))
        elif al_eq(op, sym("bl")):
            return [None, None, 0, None]
        elif al_truthy(xa_be_a64_rcs_uses_fp_sp_lr_p(ins)):
            ep = xa_be_a64_ccsw_match_hot_epi(xs, 0)
            if (ep is None):
                return [None, None, 0, None]
            else:
                return xa_be_a64_ccsw_partition(tail(ep), True, n_cold, any_fp, cons(head(ep), acc))
        else:
            pt = (
                al_eq(op, sym("b")) or
                (al_eq(op, sym("b-far")) or (al_eq(op, sym("ret")) or al_eq(op, sym("brk"))))
            )
            return xa_be_a64_ccsw_partition(r1, pt, n_cold, any_fp, cons(ins, acc))

# Return the exact argument GPR bitmask for known cold slow-path runtime helpers, defaulting conservatively to 255 (`x0..x7`).
def xa_be_a64_ccsw_rt_arg_mask(lbl):
    if al_equal(lbl, "rt_neg"):
        return 1
    elif (al_equal(lbl, "rt_b_char_code_at") or
        al_equal(lbl, "rt_b_vec_ref") or
        al_equal(lbl, "rt_b_string_ref") or
        al_equal(lbl, "rt_add2") or
        al_equal(lbl, "rt_sub2") or
        al_equal(lbl, "rt_mul2") or
        al_equal(lbl, "rt_div2") or
        al_equal(lbl, "rt_mod2") or
        al_equal(lbl, "rt_add2_fold") or
        al_equal(lbl, "rt_sub2_fold") or
        al_equal(lbl, "rt_mul2_fold") or
        al_equal(lbl, "rt_cmp") or
        al_equal(lbl, "rt_b_lt") or
        al_equal(lbl, "rt_b_gt") or
        al_equal(lbl, "rt_b_le") or
        al_equal(lbl, "rt_b_ge") or
        al_equal(lbl, "rt_b_num_eq") or
        al_equal(lbl, "rt_b_at")):
        return 3
    elif (al_equal(lbl, "rt_b_bytes_skip_ws") or al_equal(lbl, "rt_b_bytes_scan_atom")):
        return 7
    elif al_equal(lbl, "rt_b_bytes_find_byte"):
        return 15
    else:
        return 255

# Collect the 29-bit mask of all GPRs touched across partitioned items (including call argument masks for cold `bl`s).
def xa_be_a64_ccsw_items_mask(items, call_use_m, mask):
    if (items is None):
        return mask
    else:
        it = head(items)
        tag = head(it)
        if al_eq(tag, sym("trap")):
            m1 = xa_be_a64_ccsw_insns_mask(nth(2, it), call_use_m, mask)
            return xa_be_a64_ccsw_items_mask(tail(items), call_use_m, (m1 | 1))
        elif al_eq(tag, sym("cold")):
            m1 = xa_be_a64_ccsw_insns_mask(nth(2, it), call_use_m, mask)
            cm = (
                (lambda v: (head(v) if pairp(v) else v))(call_use_m.get(nth(3, it)))
                if ((not (call_use_m is None)) and (nth(3, it) in call_use_m))
                else xa_be_a64_ccsw_rt_arg_mask(nth(3, it))
            )
            m2 = xa_be_a64_ccsw_insns_mask(nth(4, it), call_use_m, (m1 | (cm | 1)))
            return xa_be_a64_ccsw_items_mask(tail(items), call_use_m, m2)
        else:
            ud = xa_be_a64_peep_live_ud(it, 0, 0, call_use_m)
            m1 = (mask | ((ud & 536870911) | (ud >> 29)))
            return xa_be_a64_ccsw_items_mask(tail(items), call_use_m, m1)

# Accumulate 29-bit touched GPR mask over a flat instruction list.
def xa_be_a64_ccsw_insns_mask(xs, call_use_m, mask):
    if (xs is None):
        return mask
    else:
        ud = xa_be_a64_peep_live_ud(head(xs), 0, 0, call_use_m)
        m1 = (mask | ((ud & 536870911) | (ud >> 29)))
        return xa_be_a64_ccsw_insns_mask(tail(xs), call_use_m, m1)

# Collect leading entry copies `(mov-rr cs arg_r)` (stopping on duplicate `cs`) at start of
# `items`, returning `(cons entry-copy-alist remaining-items)`.
def xa_be_a64_ccsw_entry_copies(items, acc):
    if (items is None):
        return cons(reverse(acc), None)
    else:
        it = head(items)
        if (al_eq(head(it), sym("mov-rr")) and
            (nth(1, it) >= 19) and
            (nth(1, it) <= 25) and
            (nth(2, it) >= 0) and
            (nth(2, it) <= 7) and
            (xa_be_a64_peep_al_get(nth(1, it), acc) is None)):
            return xa_be_a64_ccsw_entry_copies(tail(items), cons(cons(nth(1, it), nth(2, it)), acc))
        else:
            return cons(reverse(acc), items)

# Extract sorted list of callee-saved GPR ids `19..25` present in 29-bit mask `m`.
def xa_be_a64_ccsw_cs_list(m, r, acc):
    if (r > 25):
        return reverse(acc)
    elif (not al_num_eq((m & al_wrap((1 << (r & 63)))), 0)):
        return xa_be_a64_ccsw_cs_list(m, al_wrap((r + 1)), cons(r, acc))
    else:
        return xa_be_a64_ccsw_cs_list(m, al_wrap((r + 1)), acc)

# Bitmask of non-`x0` argument registers (`x1..x7`) read by leading entry copies in `ec-al`.
# local
def xa_be_a64_ccsw_ec_src_mask(ec_al, m):
    if (ec_al is None):
        return m
    else:
        r = tail(head(ec_al))
        return xa_be_a64_ccsw_ec_src_mask(tail(ec_al), ((m | al_wrap((1 << (r & 63)))) if (r >= 1) else m))

# Pass 1 of register assignment: coalesce `cs -> ec` (`1 <= ec <= 7`, dropped as a NOP) when untouched in `rest-mask`.
# local
def xa_be_a64_ccsw_assign_prefs(cs_list, ec_al, rest_mask, used_m, remap_m):
    if (cs_list is None):
        return cons(used_m, remap_m)
    else:
        cs = head(cs_list)
        ec = xa_be_a64_peep_al_get(cs, ec_al)
        ok = (
            al_bool((not (ec is None))) and
            (
                al_bool((ec >= 1)) and
                al_bool(al_num_eq(((rest_mask | used_m) & al_wrap((1 << (ec & 63)))), 0))
            )
        )
        return xa_be_a64_ccsw_assign_prefs(tail(cs_list), ec_al, rest_mask, ((used_m | al_wrap((1 << (ec & 63)))) if al_truthy(ok) else used_m), (map_put(remap_m, cs, ec) if al_truthy(ok) else remap_m))

# Pass 2 of register assignment: allocate distinct caller-saved GPRs avoiding `forbid-m` (body + entry-copy sources).
# local
def xa_be_a64_ccsw_assign_rest(cs_list, forbid_m, used_m, remap_m):
    if (cs_list is None):
        return remap_m
    elif (head(cs_list) in remap_m):
        return xa_be_a64_ccsw_assign_rest(tail(cs_list), forbid_m, used_m, remap_m)
    else:
        tr = xa_be_a64_rcs_pick_free((forbid_m | used_m), [9, 10, 11, 12, 13, 14, 15, 8, 7, 6, 5, 4, 3, 2, 1])
        if (tr < 0):
            return None
        else:
            return xa_be_a64_ccsw_assign_rest(tail(cs_list), forbid_m, (used_m | al_wrap((1 << (tr & 63)))), map_put(remap_m, head(cs_list), tr))

# Assign distinct unused caller-saved GPRs (`x9..x15, x8..x1`, never `x0`) to each `cs` in `cs-list`,
# coalescing self-moves first and keeping fallback targets disjoint from entry-copy source regs. Returns `remap-m` or nil.
def xa_be_a64_ccsw_assign(cs_list, ec_al, rest_mask, used_m, remap_m):
    p1 = xa_be_a64_ccsw_assign_prefs(cs_list, ec_al, rest_mask, used_m, remap_m)
    return xa_be_a64_ccsw_assign_rest(cs_list, (rest_mask | xa_be_a64_ccsw_ec_src_mask(ec_al, 0)), head(p1), tail(p1))

# Compute `live_after_bl` for every cold block label in `rest` via exact 29-bit liveness; returns `cold-live-m` or nil
# if any callee-saved reg is live at entry or any caller-saved `x1..x17` is live across a cold `bl`.
def xa_be_a64_ccsw_solve_cold_lives(rest, cs_mask, cs_off_m, cold_lbl_m, call_use_m, raw_mv_p):
    ir_m = xa_be_a64_rcs_mask_sr(rest, cs_off_m, None)
    sp = xa_be_a64_rcs_split_blks_ex(
        ir_m,
        0,
        None,
        None,
        None,
        0,
        0,
        cs_mask,
        call_use_m,
        raw_mv_p,
        {},
        None
    )
    rev_blks = head(sp)
    lbl_m = tail(sp)
    if (rev_blks is None):
        return None
    else:
        lin_m = xa_be_a64_rcs_live_solve(rev_blks, lbl_m, {}, cs_mask, call_use_m, 12)
        if (lin_m is None):
            return None
        else:
            e0 = lin_m.get(0)
            if (not al_num_eq(((0 if (e0 is None) else e0) & cs_mask), 0)):
                return None
            else:
                return xa_be_a64_ccsw_extract_bl_lives(rev_blks, lbl_m, lin_m, cs_mask, cold_lbl_m, call_use_m, {})

# Walk one reversed cold block backward from `lout` to find the exact 29-bit mask live immediately after its `bl`.
def xa_be_a64_ccsw_find_bl_live(rev_insns, live, call_use_m):
    if (rev_insns is None):
        return None
    else:
        ins = head(rev_insns)
        op = head(ins)
        if al_eq(op, sym("bl")):
            return live
        elif (al_eq(op, sym("ldp-post")) or al_equal(ins, [sym("mov-rr"), 31, 29])):
            return xa_be_a64_ccsw_find_bl_live(tail(rev_insns), live, call_use_m)
        else:
            ud = xa_be_a64_peep_live_ud(ins, 469766143, 469762049, call_use_m)
            nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911))
            return xa_be_a64_ccsw_find_bl_live(tail(rev_insns), nlive, call_use_m)

# Extract `L_cold -> live_after_bl` for all cold call blocks, failing closed if any `x1..x17` (`262142`) is live after `bl`.
def xa_be_a64_ccsw_extract_bl_lives(rev_blks, lbl_m, lin_m, cs_mask, cold_lbl_m, call_use_m, acc):
    if (rev_blks is None):
        return acc
    else:
        blk = head(rev_blks)
        rins = nth(1, blk)
        fwd0 = reverse(rins)
        lbl = (nth(1, head(fwd0)) if (pairp(fwd0) and al_eq(head(head(fwd0)), sym("lbl"))) else None)
        if ((not (lbl is None)) and (lbl in cold_lbl_m)):
            bid = nth(0, blk)
            lout = xa_be_a64_rcs_blk_live_out(
                nth(4, blk),
                nth(5, blk),
                nth(6, blk),
                al_wrap((bid + 1)),
                lbl_m,
                lin_m,
                cs_mask,
                call_use_m
            )
            bl_live = xa_be_a64_ccsw_find_bl_live(rins, lout, call_use_m)
            if ((bl_live is None) or (not al_num_eq((bl_live & 262142), 0))):
                return None
            else:
                return xa_be_a64_ccsw_extract_bl_lives(tail(rev_blks), lbl_m, lin_m, cs_mask, cold_lbl_m, call_use_m, map_put(acc, lbl, bl_live))
        else:
            return xa_be_a64_ccsw_extract_bl_lives(tail(rev_blks), lbl_m, lin_m, cs_mask, cold_lbl_m, call_use_m, acc)

# Collect local labels of all `'cold` specs into a lookup set.
def xa_be_a64_ccsw_cold_lbl_set(items, m):
    if (items is None):
        return m
    else:
        it = head(items)
        return xa_be_a64_ccsw_cold_lbl_set(tail(items), (map_put(m, nth(1, it), True) if al_eq(head(it), sym("cold")) else m))

# Build a list of `(cons remapped-reg slot-off)` for live regs in `cs-list` starting at `off0` (stepping by -8).
def xa_be_a64_ccsw_slot_pairs(cs_list, live_m, remap_m, off, acc):
    if (cs_list is None):
        return cons(reverse(acc), off)
    else:
        r = head(cs_list)
        if (not al_num_eq((live_m & al_wrap((1 << (r & 63)))), 0)):
            return xa_be_a64_ccsw_slot_pairs(tail(cs_list), live_m, remap_m, al_wrap((off - 8)), cons(cons(remap_m.get(r), off), acc))
        else:
            return xa_be_a64_ccsw_slot_pairs(tail(cs_list), live_m, remap_m, off, acc)

# Emit `(stur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
def xa_be_a64_ccsw_emit_saves(pairs, acc):
    if (pairs is None):
        return acc
    else:
        p = head(pairs)
        return xa_be_a64_ccsw_emit_saves(tail(pairs), cons([sym("stur-x"), head(p), 29, tail(p)], acc))

# Emit `(ldur-x r 29 off)` for every `(r . off)` pair onto reversed accumulator `acc`.
def xa_be_a64_ccsw_emit_loads(pairs, acc):
    if (pairs is None):
        return acc
    else:
        p = head(pairs)
        return xa_be_a64_ccsw_emit_loads(tail(pairs), cons([sym("ldur-x"), head(p), 29, tail(p)], acc))

# Emit `k` nil initializations `(stur-x 16 29 off)` starting at `off` (stepping by -8) onto reversed `acc`.
def xa_be_a64_ccsw_emit_nils(k, off, acc):
    if (k <= 0):
        return acc
    else:
        return xa_be_a64_ccsw_emit_nils(al_wrap((k - 1)), al_wrap((off - 8)), cons([sym("stur-x"), 16, 29, off], acc))

# Substitute `remap-m` across a forward instruction list onto reversed accumulator `acc` (dropping self-moves).
def xa_be_a64_ccsw_subst_list(xs, remap_m, acc):
    if (xs is None):
        return acc
    else:
        rw = xa_be_a64_rcs_subst_ins(head(xs), remap_m)
        return xa_be_a64_ccsw_subst_list(tail(xs), remap_m, (acc if al_eq(rw, sym("drop")) else cons(rw, acc)))

# Emit one Case-A cold-call bridge block (with counted GC header/nil-fills when `counted-p`) onto reversed `acc`.
def xa_be_a64_ccsw_emit_bridge_a(cb, fr, cs_gc, cs_raw, remap_m, live_after, acc):
    lbl = nth(1, cb)
    setup = nth(2, cb)
    callee = nth(3, cb)
    post = nth(4, cb)
    term = nth(5, cb)
    counted_p = xa_be_a64_fr_counted_p(fr)
    n_tot = (xa_be_a64_fr_n_tot(fr) if al_truthy(counted_p) else 0)
    gc_pr = (
        xa_be_a64_ccsw_slot_pairs(cs_gc, live_after, remap_m, -16, None)
        if al_truthy(counted_p)
        else cons(None, -16)
    )
    gc_saves = head(gc_pr)
    n_gc_used = xa_list_len(gc_saves)
    n_nil = (al_wrap((n_tot - n_gc_used)) if al_truthy(counted_p) else 0)
    raw_off0 = al_wrap((-16 - al_wrap((8 * n_tot))))
    raw_pr = xa_be_a64_ccsw_slot_pairs(cs_raw, live_after, remap_m, raw_off0, None)
    raw_saves = head(raw_pr)
    tot_slots = al_wrap((n_tot + xa_list_len(raw_saves)))
    frame_sz = xa_be_a64_align_up(al_wrap((8 + al_wrap((8 * tot_slots)))), 16)
    a0 = cons(
        [sym("sub-i"), 31, 31, frame_sz],
        cons([sym("mov-rr"), 29, 31], cons([sym("stp-pre"), 29, 30, 31, -2], cons([sym("lbl"), lbl], acc)))
    )
    a1 = (
        cons([sym("stur-x"), 16, 29, -8], cons([sym("movz"), 16, n_tot, 0], a0))
        if (n_tot > 0)
        else cons([sym("stur-x"), 31, 29, -8], a0)
    )
    a2 = xa_be_a64_ccsw_emit_saves(gc_saves, a1)
    __th_1 = (
        xa_be_a64_ccsw_emit_nils(n_nil, tail(gc_pr), cons([sym("movz"), 16, 7, 0], a2))
        if (n_nil > 0)
        else a2
    )
    __th_2 = xa_be_a64_ccsw_emit_saves(raw_saves, __th_1)
    __th_3 = xa_be_a64_ccsw_subst_list(setup, remap_m, __th_2)
    __th_4 = cons(xa_be_a64_ccsw_bl(cb, 8), __th_3)
    __th_5 = xa_be_a64_ccsw_emit_loads(gc_saves, __th_4)
    __th_6 = xa_be_a64_ccsw_emit_loads(raw_saves, __th_5)
    __th_7 = xa_be_a64_ccsw_subst_list(post, remap_m, __th_6)
    __th_8 = cons([sym("mov-rr"), 31, 29], __th_7)
    __th_9 = cons([sym("ldp-post"), 29, 30, 31, 2], __th_8)
    return cons(term, __th_9)

# The call instruction of cold-block spec `cb`: its original object (element `k`) when kept, else a fresh
# `bl callee` (the dump evidence binds calls by object identity).
def xa_be_a64_ccsw_bl(cb, k):
    o = (nth(k, cb) if (xa_list_len(cb) > k) else None)
    if pairp(o):
        return o
    else:
        return [sym("bl"), nth(3, cb)]

# Emit all partitioned hot items and cold bridges onto reversed accumulator `acc`.
def xa_be_a64_ccsw_emit_items(items, fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        tag = head(it)
        if al_eq(tag, sym("trap")):
            a0 = xa_be_a64_ccsw_subst_list(nth(2, it), remap_m, cons([sym("lbl"), nth(1, it)], acc))
            a1 = cons(
                [sym("brk"), 0],
                cons(
                    xa_be_a64_ccsw_bl(it, 5),
                    cons([sym("mov-rr"), 29, 31], cons([sym("stp-pre"), 29, 30, 31, -2], a0))
                )
            )
            return xa_be_a64_ccsw_emit_items(tail(items), fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, a1)
        elif al_eq(tag, sym("cold")):
            if al_truthy(any_fp):
                a0 = xa_rev_prepend(pro, cons([sym("lbl"), nth(1, it)], acc))
                a1 = xa_rev_prepend(nth(2, it), a0)
                a2 = cons(xa_be_a64_ccsw_bl(it, 8), a1)
                a3 = xa_rev_prepend(nth(4, it), a2)
                a4 = cons(nth(5, it), cons([sym("ldp-post"), 29, 30, 31, 2], cons([sym("mov-rr"), 31, 29], a3)))
                return xa_be_a64_ccsw_emit_items(tail(items), fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, a4)
            else:
                a1 = xa_be_a64_ccsw_emit_bridge_a(it, fr, cs_gc, cs_raw, remap_m, cold_live_m.get(nth(1, it)), acc)
                return xa_be_a64_ccsw_emit_items(tail(items), fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, a1)
        else:
            rw = (it if al_num_eq(al_len(remap_m), 0) else xa_be_a64_rcs_subst_ins(it, remap_m))
            return xa_be_a64_ccsw_emit_items(tail(items), fr, pro, any_fp, cs_gc, cs_raw, remap_m, cold_live_m, (acc if al_eq(rw, sym("drop")) else cons(rw, acc)))

# Cold-call frameless hot-path shrink-wrapping: when a framed function's ONLY calls are cold slow-path runtime helpers
# (`rt_b_vec_ref`, `rt_b_char_code_at`, `rt_alloc`, `rt_add2`, etc.) or noreturn traps and its hot path uses zero
# stack slots, strip the function prologue/epilogue completely, remap callee-saved `x19..x25` into free caller-saved
# GPRs on the hot path, and materialize counted GC-safe bridge frames strictly inside each cold call block.
def xa_be_a64_cold_call_sw_ex(ir, fr, clo_self_vids, has_fp_get_p, call_use_m, raw_mv_p, cmod):
    if ((ir is None) or
        al_truthy(xa_be_a64_fr_frameless_p(fr)) or
        (not (xa_be_a64_fr_prof_fid(fr) is None)) or
        al_truthy(xa_be_a64_fr_has_simd(fr)) or
        (not (xa_be_a64_fr_saved_fpsave(fr) is None)) or
        (xa_be_a64_fr_alloca_base(fr) < 0) or
        al_truthy(has_fp_get_p) or
        al_truthy(xa_cmod_sandbox_p(cmod)) or
        (xa_be_a64_fr_tot_below(fr) > 4095) or
        (xa_be_a64_fr_n_tot(fr) > 24)):
        return ir
    else:
        sp = xa_be_a64_sw_split_pro(ir, 0, None, None, None, None, 0, 0)
        if ((sp is None) or (not al_num_eq(nth(3, sp), 0))):
            return ir
        else:
            pre_pro = nth(0, sp)
            pro = nth(1, sp)
            rest = nth(2, sp)
            part = xa_be_a64_ccsw_partition(rest, None, 0, None, None)
            ue1617 = (
                al_or(xa_be_a64_peep_reg_ue_p(rest, 16, True), lambda: xa_be_a64_peep_reg_ue_p(rest, 17, True))
                if al_truthy(nth(0, part))
                else True
            )
            if (al_truthy(ue1617) or (not al_truthy(nth(0, part)))):
                return ir
            else:
                items = nth(1, part)
                any_fp = nth(3, part)
                all_mask = xa_be_a64_ccsw_items_mask(items, call_use_m, 0)
                cs_used = xa_be_a64_ccsw_cs_list(all_mask, 19, None)
                if (al_truthy(any_fp) and (not (cs_used is None))):
                    return ir
                elif (cs_used is None):
                    return xa_append_fast(pre_pro, xa_be_a64_ccsw_emit_items(items, fr, pro, any_fp, None, None, {}, {}, None))
                else:
                    counted_p = xa_be_a64_fr_counted_p(fr)
                    cs_gc = (xa_be_a64_ccsw_cs_list((all_mask & 7864320), 19, None) if al_truthy(counted_p) else None)
                    cs_raw = (xa_be_a64_ccsw_cs_list((all_mask & 58720256), 23, None) if al_truthy(counted_p) else cs_used)
                    ec_pr = xa_be_a64_ccsw_entry_copies(items, None)
                    rest_mask = xa_be_a64_ccsw_items_mask(tail(ec_pr), call_use_m, (512 if pairp(clo_self_vids) else 0))
                    remap_m = (
                        None
                        if (al_truthy(counted_p) and (xa_list_len(cs_gc) > xa_be_a64_fr_n_tot(fr)))
                        else xa_be_a64_ccsw_assign(cs_used, head(ec_pr), rest_mask, 0, {})
                    )
                    if (remap_m is None):
                        return ir
                    else:
                        raw_offs = xa_append_fast(xa_be_a64_fr_saved_raw_offs(fr), xa_be_a64_fr_saved_rawsave(fr))
                        sb = xa_be_a64_rcs_build_saved(raw_offs, None, {}, 0)
                        cs_off_m = nth(1, sb)
                        cs_mask = (all_mask & 66584576)
                        cold_lbl_m = xa_be_a64_ccsw_cold_lbl_set(items, {})
                        cold_live_m = xa_be_a64_ccsw_solve_cold_lives(rest, cs_mask, cs_off_m, cold_lbl_m, call_use_m, raw_mv_p)
                        if (cold_live_m is None):
                            return ir
                        else:
                            return xa_append_fast(
                                pre_pro,
                                xa_be_a64_ccsw_emit_items(items, fr, pro, None, cs_gc, cs_raw, remap_m, cold_live_m, None)
                            )

# Legacy wrapper for `xa-be-a64-cold-call-sw-ex` (`raw-mv-p = nil`).
def xa_be_a64_cold_call_sw(ir, fr, clo_self_vids, has_fp_get_p, call_use_m, cmod):
    return xa_be_a64_cold_call_sw_ex(ir, fr, clo_self_vids, has_fp_get_p, call_use_m, None, cmod)

# Early-exit AArch64 prologue shrink-wrapping: hoists pure entry checks, temp-renamed checks (`x10..x15, x8`),
# framed-target prefix branches, direct/1-hop-split/2-way/inverted-split early exits, and pure entry loops above
# `stp x29, x30, [sp, #-16]!` while keeping exact 16-byte `sp` alignment and `BTBL` backtraces on trap stubs.
def xa_be_a64_shrink_wrap(ir, fr, noguard_p, has_fp_get_p, cmod):
    if ((ir is None) or
        al_truthy(xa_be_a64_fr_frameless_p(fr)) or
        (not (xa_be_a64_fr_prof_fid(fr) is None)) or
        (xa_be_a64_fr_alloca_base(fr) < 0) or
        al_truthy(has_fp_get_p) or
        al_truthy(xa_cmod_sandbox_p(cmod))):
        return cons(ir, cmod)
    else:
        sp = xa_be_a64_sw_split_pro(ir, 0, None, None, None, None, 0, 0)
        if (sp is None):
            return cons(ir, cmod)
        else:
            pre_pro = nth(0, sp)
            pro = nth(1, sp)
            rest = nth(2, sp)
            spill_m = nth(3, sp)
            forbid_wm = (536608768 | spill_m)
            pro_len = xa_list_len(pro)
            allow_split = al_bool((pro_len <= 16))
            may_ploop = (
                (
                    (
                        (
                            xa_be_a64_peep_local_lbl_p(head(tail(head(rest))))
                            if al_eq(head(head(rest)), sym("lbl"))
                            else None
                        )
                        if pairp(rest)
                        else None
                    )
                    if al_truthy(allow_split)
                    else None
                )
                if al_num_eq(spill_m, 0)
                else None
            )
            ploop_sc = (
                (
                    lambda hdr:
                        xa_be_a64_sw_scan_pure_loop(tail(rest), hdr, 0, map_put({}, hdr, True), None, [head(rest)])
                )(head(tail(head(rest))))
                if al_truthy(may_ploop)
                else None
            )
            cand_m = (
                None
                if (not (ploop_sc is None))
                else xa_be_a64_sw_prefix_cands(rest, {}, {}, forbid_wm, None, None, None, None)
            )
            if ((ploop_sc is None) and (cand_m is None)):
                return cons(ir, cmod)
            else:
                epi_lbl_m = xa_be_a64_sw_collect_epi_lbls(rest, {})
                all_exit_m = xa_be_a64_sw_collect_all_exits(rest, epi_lbl_m, {})
                ex2_m = (
                    xa_be_a64_sw_collect_exit2s(rest, all_exit_m, epi_lbl_m, all_exit_m)
                    if al_truthy(allow_split)
                    else all_exit_m
                )
                ue1617 = xa_be_a64_peep_regs1617_ue_loop(rest, None, None, 0)
                x16_ok = al_bool(al_num_eq((ue1617 & 1), 0))
                x17_ok = al_bool(al_num_eq((ue1617 & 2), 0))
                ploop = (
                    xa_be_a64_sw_try_pure_loop(pre_pro, pro, rest, ex2_m, x16_ok, x17_ok, cmod)
                    if (not (ploop_sc is None))
                    else None
                )
                if (not (ploop is None)):
                    return ploop
                else:
                    cand_m1 = (
                        xa_be_a64_sw_prefix_cands(rest, {}, {}, forbid_wm, None, None, None, None)
                        if (cand_m is None)
                        else cand_m
                    )
                    if (cand_m1 is None):
                        return cons(ir, cmod)
                    else:
                        es = xa_be_a64_sw_scan_exits(
                            rest,
                            rest,
                            cand_m1,
                            epi_lbl_m,
                            ex2_m,
                            allow_split,
                            x16_ok,
                            x17_ok,
                            None,
                            {},
                            {},
                            {}
                        )
                        clean_m = nth(0, es)
                        ref_m = nth(1, es)
                        fall_m = nth(2, es)
                        if al_num_eq(al_len(clean_m), 0):
                            return cons(ir, cmod)
                        else:
                            st = [rest, clean_m, allow_split, x16_ok, x17_ok, pro_len]
                            cut = xa_be_a64_sw_scan_prefix_r6(
                                rest,
                                st,
                                {},
                                {},
                                None,
                                forbid_wm,
                                0,
                                0,
                                None,
                                0,
                                None,
                                None,
                                None,
                                None,
                                None
                            )
                            if (cut is None):
                                return cons(ir, cmod)
                            else:
                                restores = nth(1, cut)
                                rem0 = nth(2, cut)
                                join_lbl = nth(3, cut)
                                join_orig = nth(4, cut)
                                rem_lbl = (nth(1, head(rem0)) if (pairp(rem0) and al_eq(head(head(rem0)), sym("lbl"))) else None)
                                flp = (xa_cmod_label(".Lswf_", cmod) if (not (rem_lbl is None)) else cons(None, cmod))
                                fall_lbl = head(flp)
                                cmod0 = tail(flp)
                                rw = xa_be_a64_sw_rewrite_pfx(reverse(nth(0, cut)), pro, rem_lbl, fall_lbl, restores, rest, {}, {}, cmod0, None, None)
                                pfx_rw = nth(0, rw)
                                stubs = nth(1, rw)
                                href_m = nth(2, rw)
                                cmod1 = nth(3, rw)
                                pro_with_fl = (pro if (fall_lbl is None) else cons([sym("lbl"), fall_lbl], pro))
                                restores1 = xa_be_a64_sw_prune_restores(restores, rem0, None)
                                if (not (join_lbl is None)):
                                    lp = xa_cmod_label(".Lswb_", cmod1)
                                    blbl = head(lp)
                                    cmod2 = tail(lp)
                                    tail0 = (rem0 if (stubs is None) else xa_append_fast(rem0, stubs))
                                    after_pro = xa_append_fast(
                                        restores1,
                                        cons([sym("b"), blbl], xa_append_fast(join_orig, cons([sym("lbl"), blbl], tail0)))
                                    )
                                    ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro_with_fl, after_pro)))
                                    return cons(ir1, cmod2)
                                else:
                                    dead_m = xa_be_a64_sw_dead_lbls(map_keys(href_m), href_m, ref_m, fall_m, clean_m, {})
                                    rem1 = (xa_be_a64_sw_drop_dead_exits(rem0, dead_m, None, None) if (al_len(dead_m) > 0) else rem0)
                                    tail_2 = (rem1 if (stubs is None) else xa_append_fast(rem1, stubs))
                                    body1 = (tail_2 if (restores1 is None) else xa_append_fast(restores1, tail_2))
                                    ir1 = xa_append_fast(pre_pro, xa_append_fast(pfx_rw, xa_append_fast(pro_with_fl, body1)))
                                    return cons(ir1, cmod1)

# Allocate one direct string alias label (`xjtb_*`) for an edge-copy-free jump-table target block.
def xa_be_a64_jtbl_reg_bref(bref0, air_fn, ctx0, jmap, cmod):
    bjoin_m = al_at(ctx0, 9)
    bref = (bref0 if (bjoin_m is None) else xa_be_a64_resolve_bref(bref0, bjoin_m, 6))
    dst_bid = (al_at(ctx0, 7)).get(xa_air_v_op_arg1(bref))
    if ((dst_bid is None) or
        (dst_bid in jmap) or
        al_truthy(xa_be_a64_edge_has_const_p(xa_air_v_op_arg2(bref))) or
        pairp(xa_be_a64_bref_edge_movs(bref, air_fn, ctx0))):
        return cons(jmap, cmod)
    else:
        lp = xa_cmod_next_id(cmod)
        cm1 = tail(lp)
        lbl = xa_obj_sym("xjtb_", head(lp), cm1)
        return cons(map_put(jmap, dst_bid, lbl), cm1)

# Register direct jump-table block labels for all arms of one dense switch.
def xa_be_a64_jtbl_reg_arms(arms, air_fn, ctx0, jmap, cmod):
    if (arms is None):
        return cons(jmap, cmod)
    else:
        r = xa_be_a64_jtbl_reg_bref(xa_air_v_op_arg2(head(arms)), air_fn, ctx0, jmap, cmod)
        return xa_be_a64_jtbl_reg_arms(tail(arms), air_fn, ctx0, head(r), tail(r))

# Scan a function's blocks once to assign direct string labels to edge-copy-free jump-table target blocks.
def xa_be_a64_collect_jtbl_blks(blks, i, n, air_fn, ctx0, jmap, cmod):
    if (i >= n):
        return cons(jmap, cmod)
    else:
        blk = xa_air_v_blk_at(blks, i)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and al_equal(xa_be_a64_op_str(xa_air_term_op(tm)), "switch")):
            jinfo = xa_be_a64_switch_jtbl_info_fn(air_fn, xa_air_term_args(tm), xa_air_fn_valtbl(air_fn))
            if (jinfo is None):
                return xa_be_a64_collect_jtbl_blks(blks, al_wrap((i + 1)), n, air_fn, ctx0, jmap, cmod)
            else:
                r1 = xa_be_a64_jtbl_reg_bref(nth(5, jinfo), air_fn, ctx0, jmap, cmod)
                r2 = xa_be_a64_jtbl_reg_arms(nth(4, jinfo), air_fn, ctx0, head(r1), tail(r1))
                return xa_be_a64_collect_jtbl_blks(blks, al_wrap((i + 1)), n, air_fn, ctx0, head(r2), tail(r2))
        else:
            return xa_be_a64_collect_jtbl_blks(blks, al_wrap((i + 1)), n, air_fn, ctx0, jmap, cmod)

# Scan emitted block order for cold single-GPR 0-FP `ret` blocks that can share a framed epilogue
# without adding branches to any hot return path. Returns `(host-bid . cold-map)` or nil.
def xa_be_a64_find_shared_epi(ord, blks, rets, valtbl, hot_bid, first_cold, cold_m):
    if (ord is None):
        host = (hot_bid if (not (hot_bid is None)) else first_cold)
        nc = al_len(cold_m)
        if ((not (host is None)) and (((not (hot_bid is None)) and (nc >= 1)) or (nc >= 2))):
            return cons(host, cold_m)
        else:
            return None
    else:
        bid = head(ord)
        blk = xa_air_v_blk_at(blks, bid)
        tm = xa_air_blk_term(blk)
        if ((not (tm is None)) and al_equal(xa_be_a64_op_str(xa_air_term_op(tm)), "ret")):
            part = xa_be_a64_partition_ret_args(xa_air_term_args(tm), rets, valtbl, None, None)
            if ((tail(part) is None) and (xa_list_len(head(part)) <= 1)):
                cold_p = xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")
                if al_truthy(cold_p):
                    return xa_be_a64_find_shared_epi(tail(ord), blks, rets, valtbl, hot_bid, (bid if (first_cold is None) else first_cold), map_put(cold_m, bid, True))
                else:
                    return xa_be_a64_find_shared_epi(tail(ord), blks, rets, valtbl, (bid if (hot_bid is None) else hot_bid), first_cold, cold_m)
            else:
                return xa_be_a64_find_shared_epi(tail(ord), blks, rets, valtbl, hot_bid, first_cold, cold_m)
        else:
            return xa_be_a64_find_shared_epi(tail(ord), blks, rets, valtbl, hot_bid, first_cold, cold_m)

# Emit one function's prologue, entry parameter setup, lowered blocks, shared cold epilogue, and cold stubs.
def xa_be_a64_emit_fn_body_ex(air_l_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, fn_lbl_map, data_map, blk_lbl_map, bmap, use_cnt_m, bjoin_m, emit_ord, has_sw_p, cmod1, ev_p):
    fname = xa_air_fn_name(air_l_fn)
    fn_lbl = xa_be_a64_fn_lbl(fname, fn_lbl_map)
    fattrs = xa_air_fn_attrs(air_l_fn)
    noguard_p = xa_air_v_has_attr_p(fattrs, "noguard")
    entry_aliases = xa_be_a64_fn_entry_aliases(fattrs, None)
    splan_m = xa_be_a64_save_plan_map(xa_air_ra_res_save_plan(ra_res), {})
    ctx0 = [fn_lbl_map, data_map, loc_map, vmap, fr, ra_res, blk_lbl_map, bmap, use_cnt_m, bjoin_m, splan_m]
    blks = xa_air_fn_blocks(air_l_fn)
    jres = (
        xa_be_a64_collect_jtbl_blks(blks, 0, xa_air_v_nblks(blks), air_l_fn, ctx0, {}, cmod1)
        if al_truthy(has_sw_p)
        else cons(None, cmod1)
    )
    cmod2 = tail(jres)
    epi_hit = (
        xa_be_a64_find_shared_epi(emit_ord, blks, xa_air_fn_rets(air_l_fn), xa_air_fn_valtbl(air_l_fn), None, None, {})
        if ((not al_truthy(xa_be_a64_fr_frameless_p(fr))) and (xa_be_a64_fr_prof_fid(fr) is None))
        else None
    )
    epi_r = (cons(None, cmod2) if (epi_hit is None) else xa_cmod_label(".Lepi_", cmod2))
    epi_info = (None if (epi_hit is None) else [head(epi_hit), head(epi_r), tail(epi_hit)])
    no_tc_p = xa_be_a64_fn_no_tc_p(air_l_fn)
    ctx = [
        fn_lbl_map,
        data_map,
        loc_map,
        vmap,
        fr,
        ra_res,
        blk_lbl_map,
        bmap,
        use_cnt_m,
        bjoin_m,
        splan_m,
        head(jres),
        epi_info,
        cmod1,
        no_tc_p,
        ev_p
    ]
    st0 = [None, None, xa_dws_x64_reset(tail(epi_r))]
    st1 = xa_be_a64_emit_prologue_opts(fn_lbl, entry_aliases, noguard_p, fr, st0)
    st2 = xa_be_a64_emit_entry_params_dm(
        air_l_fn,
        ra_res,
        loc_map,
        vmap,
        fr,
        target,
        clo_self_vids,
        data_map,
        st1
    )
    st3 = xa_be_a64_lower_blks_loop(emit_ord, air_l_fn, ctx, st2)
    cold = reverse(nth(1, st3))
    ir_list = xa_rev_prepend(
        nth(0, st3),
        (cons([sym("air-mark"), sym("cold")], cold) if al_truthy(ev_p) else cold)
    )
    return cons(ir_list, xa_dws_a64_save_map(nth(2, st3), xa_dws_x64_map(st3)))

# Emit one function's lowered AArch64 IR using default switch and bool-join settings.
def xa_be_a64_emit_fn_body(air_l_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, fn_lbl_map, data_map, blk_lbl_map, bmap, use_cnt_m, emit_ord, cmod1):
    return xa_be_a64_emit_fn_body_ex(air_l_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, fn_lbl_map, data_map, blk_lbl_map, bmap, use_cnt_m, None, emit_ord, True, cmod1, None)

# Scan one AIR-L function's block terminators to check single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
def xa_be_a64_sv_scan_blks(blks, i, n, fn_lbl_map, deps):
    if (i >= n):
        return cons(True, deps)
    else:
        blk = xa_air_v_blk_at(blks, i)
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
        else:
            top = xa_be_a64_op_str(xa_air_term_op(tm))
            targs = xa_air_term_args(tm)
            if al_equal(top, "ret"):
                if (xa_list_len(targs) > 1):
                    return cons(None, None)
                else:
                    return xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
            elif (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")):
                flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map)
                return xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, cons(flbl, deps))
            elif al_equal(top, "tailcall.rt"):
                rnm = xa_air_v_callee_name(targs)
                if al_truthy(xa_be_a64_peep_rt_sv_p(rnm)):
                    return xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
                else:
                    return cons(None, None)
            elif (al_equal(top, "tailcall.clo") or al_equal(top, "h.catch-ret")):
                return cons(None, None)
            else:
                return xa_be_a64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)

# True when `blks[i..n)` contains at least one `ret` or `tailcall*` exit (excludes 0-exit noreturn functions).
# local
def xa_be_a64_sv_has_exit_p(blks, i, n):
    if (i >= n):
        return None
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, i))
        top = ("" if (tm is None) else xa_be_a64_op_str(xa_air_term_op(tm)))
        if (al_equal(top, "ret") or
            al_equal(top, "tailcall") or
            al_equal(top, "tailcall.u") or
            al_equal(top, "tailcall.rt")):
            return True
        else:
            return xa_be_a64_sv_has_exit_p(blks, al_wrap((i + 1)), n)

# Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
# `raw-mv`, `sv-nomv*`, multi-value, `var-results`, and `noreturn`/0-exit functions never enter `sv-m`.
def xa_be_a64_sv_init_loop(funcs, fn_lbl_map, sv_m, deps):
    if (funcs is None):
        return cons(sv_m, deps)
    else:
        fn = head(funcs)
        blks = xa_air_fn_blocks(fn)
        nb = xa_air_v_nblks(blks)
        attrs = xa_air_fn_attrs(fn)
        flbl = xa_be_a64_fn_lbl(xa_air_fn_name(fn), fn_lbl_map)
        sr = (
            cons(None, None)
            if (al_truthy(xa_air_fn_no_sv_clear_p(fn)) or
                (xa_list_len(xa_air_fn_rets(fn)) > 1) or
                al_truthy(xa_air_v_has_attr_p(attrs, "var-results")) or
                al_truthy(xa_air_v_has_attr_p(attrs, "noreturn")) or
                (not al_truthy(xa_be_a64_sv_has_exit_p(blks, 0, nb))))
            else xa_be_a64_sv_scan_blks(blks, 0, nb, fn_lbl_map, None)
        )
        if al_truthy(head(sr)):
            return xa_be_a64_sv_init_loop(tail(funcs), fn_lbl_map, map_put(sv_m, flbl, True), (deps if (tail(sr) is None) else cons(cons(flbl, tail(sr)), deps)))
        else:
            return xa_be_a64_sv_init_loop(tail(funcs), fn_lbl_map, sv_m, deps)

# Check whether every tailcall dependency label in `ds` remains present in `sv-m`.
def xa_be_a64_sv_deps_ok_p(ds, sv_m):
    if (ds is None):
        return True
    elif (not (head(ds) in sv_m)):
        return None
    else:
        return xa_be_a64_sv_deps_ok_p(tail(ds), sv_m)

# One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
def xa_be_a64_sv_prune_pass(deps, sv_m, keep, chg):
    if (deps is None):
        return [sv_m, keep, chg]
    else:
        ent = head(deps)
        flbl = head(ent)
        if (not (flbl in sv_m)):
            return xa_be_a64_sv_prune_pass(tail(deps), sv_m, keep, chg)
        elif al_truthy(xa_be_a64_sv_deps_ok_p(tail(ent), sv_m)):
            return xa_be_a64_sv_prune_pass(tail(deps), sv_m, cons(ent, keep), chg)
        else:
            return xa_be_a64_sv_prune_pass(tail(deps), map_del(sv_m, flbl), keep, True)

# Iterate single-value tailcall pruning to a fixed point.
def xa_be_a64_sv_fixpoint(deps, sv_m):
    pr = xa_be_a64_sv_prune_pass(deps, sv_m, None, None)
    if al_truthy(nth(2, pr)):
        return xa_be_a64_sv_fixpoint(nth(1, pr), nth(0, pr))
    else:
        return nth(0, pr)

# Compute the exact set of module function labels guaranteed to return with `[x28 + 224] == 0`.
def xa_be_a64_compute_sv_lbls(funcs, fn_lbl_map):
    ir = xa_be_a64_sv_init_loop(funcs, fn_lbl_map, {}, None)
    if (tail(ir) is None):
        return head(ir)
    else:
        return xa_be_a64_sv_fixpoint(tail(ir), head(ir))

# Zero-alloc prescan checking whether `xs` contains any fallthrough `(b L); (lbl L)` or adjacent same-reg reload.
# local
def xa_be_a64_peep_has_final_reload_p(xs, safe_slot_min, prev):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        if (al_eq(op, sym("b")) and
            pairp(tail(xs)) and
            al_eq(head(head(tail(xs))), sym("lbl")) and
            al_equal(head(tail(ins)), head(tail(head(tail(xs)))))):
            return True
        elif ((safe_slot_min < -8) and
            al_eq(op, sym("ldur-x")) and
            al_equal(nth(2, ins), 29) and
            (head(tail(ins)) < 29) and
            (nth(3, ins) < -8) and
            (nth(3, ins) >= safe_slot_min) and
            (not (prev is None)) and
            al_truthy((lambda __xar_k: (al_equal(tail(prev), tail(ins)) if al_equal(__xar_k, sym("stur-x")) else ((
                (
                    lambda off:
                        (
                            lambda rt:
                                (
                                    (al_equal(nth(3, ins), off) and al_equal(head(tail(prev)), rt)) or
                                    (al_equal(nth(3, ins), al_wrap((off + 8))) and al_equal(nth(2, prev), rt))
                                )
                        )(head(tail(ins)))
                )(al_wrap((nth(4, prev) * 8)))
                if al_equal(nth(3, prev), 29)
                else None
            ) if al_equal(__xar_k, sym("stp-off")) else None)))(head(prev)))):
            return True
        else:
            return xa_be_a64_peep_has_final_reload_p(tail(xs), safe_slot_min, ins)

# Scan IR once to gather saturated label reference counts, non-fallthrough local labels, and whether any sinkable `mov-rr` exists.
# local
def xa_be_a64_scm_scan(xs, prev_term, ref_m, nf_m, has_cand):
    if (xs is None):
        return [ref_m, nf_m, has_cand]
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            l = head(tail(ins))
            nf1 = (
                map_put(nf_m, l, True)
                if (al_truthy(prev_term) and al_truthy(xa_be_a64_peep_local_lbl_p(l)))
                else nf_m
            )
            return xa_be_a64_scm_scan(tail(xs), None, ref_m, nf1, has_cand)
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            return xa_be_a64_scm_scan(tail(xs), True, xa_be_a64_peep_bump_ref(ref_m, head(tail(ins))), nf_m, has_cand)
        elif al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")):
            return xa_be_a64_scm_scan(tail(xs), True, ref_m, nf_m, has_cand)
        elif al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            return xa_be_a64_scm_scan(tail(xs), None, xa_be_a64_peep_bump_ref(ref_m, head(tail(ins))), nf_m, has_cand)
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")):
            return xa_be_a64_scm_scan(tail(xs), None, xa_be_a64_peep_bump_ref(ref_m, nth(2, ins)), nf_m, has_cand)
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("adr-str-x")):
            return xa_be_a64_scm_scan(tail(xs), None, xa_be_a64_peep_bump_ref(ref_m, nth(3, ins)), nf_m, has_cand)
        elif al_equal(__xar_case_k, sym("mov-rr")):
            d = head(tail(ins))
            s = nth(2, ins)
            ok = (
                has_cand
                if al_truthy(has_cand)
                else (
                    al_bool((d >= 0)) and
                    (
                        al_bool((d <= 28)) and
                        (
                            al_bool((s >= 0)) and
                            (
                                al_bool((s <= 28)) and
                                (
                                    al_bool((not al_num_eq(d, s))) and
                                    (
                                        al_bool((not al_num_eq(d, 16))) and
                                        (
                                            al_bool((not al_num_eq(d, 17))) and
                                            (al_bool((not al_num_eq(s, 16))) and al_bool((not al_num_eq(s, 17))))
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
            return xa_be_a64_scm_scan(tail(xs), None, ref_m, nf_m, ok)
        else:
            return xa_be_a64_scm_scan(tail(xs), None, ref_m, nf_m, has_cand)

# Prove GPR bit `dbit` is unconditionally overwritten before any read within `fuel` straight-line fallthrough ops.
# local
def xa_be_a64_scm_dead_ft_p(xs, dbit, fuel):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("brk")):
            return None
        else:
            ud = xa_be_a64_peep_live_ud(ins, 0, 0, None)
            use = (ud & 536870911)
            def__2 = (ud >> 29)
            if (not al_num_eq((use & dbit), 0)):
                return None
            elif (not al_num_eq((def__2 & dbit), 0)):
                return True
            else:
                return xa_be_a64_scm_dead_ft_p(tail(xs), dbit, al_wrap((fuel - 1)))

# Match `(mov-rr d s)` followed by 0..4 non-conflicting ops and a conditional branch to a single-pred non-fallthrough label
# where `d` is killed on the fallthrough path; returns the target label or nil.
# local
def xa_be_a64_scm_match(xs, d, dbit, sbit, ref_m, nf_m, ins_m, fuel):
    if ((xs is None) or (fuel < 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("brk")):
            return None
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            is_tb = (
                al_eq(op, sym("tbz")) or
                (al_eq(op, sym("tbz-far")) or (al_eq(op, sym("tbnz")) or al_eq(op, sym("tbnz-far"))))
            )
            is_bc = (al_eq(op, sym("bcond")) or al_eq(op, sym("bcond-far")))
            tgt = (nth(3, ins) if al_truthy(is_tb) else nth(2, ins))
            if ((al_truthy(is_bc) or (not al_num_eq(head(tail(ins)), d))) and
                al_truthy(xa_be_a64_peep_local_lbl_p(tgt)) and
                al_equal(ref_m.get(tgt), 1) and
                (tgt in nf_m) and
                (not (tgt in ins_m)) and
                al_truthy(xa_be_a64_scm_dead_ft_p(tail(xs), dbit, 5))):
                return tgt
            else:
                return None
        else:
            if al_num_eq(fuel, 0):
                return None
            else:
                ud = xa_be_a64_peep_live_ud(ins, 0, 0, None)
                use = (ud & 536870911)
                def__2 = (ud >> 29)
                if (al_num_eq(((use | def__2) & dbit), 0) and al_num_eq((def__2 & sbit), 0)):
                    return xa_be_a64_scm_match(tail(xs), d, dbit, sbit, ref_m, nf_m, ins_m, al_wrap((fuel - 1)))
                else:
                    return None

# Collect `(drop-m . ins-m)` maps of hot-path `mov-rr` instructions safe to sink into single-pred cold targets.
# local
def xa_be_a64_scm_collect(xs, idx, ref_m, nf_m, drop_m, ins_m):
    if (xs is None):
        return cons(drop_m, ins_m)
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("mov-rr")):
            d = head(tail(ins))
            s = nth(2, ins)
            if ((d >= 0) and
                (d <= 28) and
                (s >= 0) and
                (s <= 28) and
                (not al_num_eq(d, s)) and
                (not al_num_eq(d, 16)) and
                (not al_num_eq(d, 17)) and
                (not al_num_eq(s, 16)) and
                (not al_num_eq(s, 17))):
                tgt = xa_be_a64_scm_match(tail(xs), d, xa_be_a64_peep_gbit(d), xa_be_a64_peep_gbit(s), ref_m, nf_m, ins_m, 4)
                if (tgt is None):
                    return xa_be_a64_scm_collect(tail(xs), al_wrap((idx + 1)), ref_m, nf_m, drop_m, ins_m)
                else:
                    return xa_be_a64_scm_collect(tail(xs), al_wrap((idx + 1)), ref_m, nf_m, map_put(drop_m, idx, True), map_put(ins_m, tgt, ins))
            else:
                return xa_be_a64_scm_collect(tail(xs), al_wrap((idx + 1)), ref_m, nf_m, drop_m, ins_m)
        else:
            return xa_be_a64_scm_collect(tail(xs), al_wrap((idx + 1)), ref_m, nf_m, drop_m, ins_m)

# Rewrite `xs` by dropping sunk `mov-rr` instructions at their original indices and inserting them at their target labels.
# local
def xa_be_a64_scm_apply(xs, idx, drop_m, ins_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (idx in drop_m):
            return xa_be_a64_scm_apply(tail(xs), al_wrap((idx + 1)), drop_m, ins_m, acc)
        elif (al_eq(head(ins), sym("lbl")) and (head(tail(ins)) in ins_m)):
            return xa_be_a64_scm_apply(tail(xs), al_wrap((idx + 1)), drop_m, ins_m, cons(ins_m.get(head(tail(ins))), cons(ins, acc)))
        else:
            return xa_be_a64_scm_apply(tail(xs), al_wrap((idx + 1)), drop_m, ins_m, cons(ins, acc))

# Zero-alloc lookahead checking whether a `mov-rr d s` is followed within 0..4 ops by a local conditional branch
# whose fallthrough kills `d`.
# local
def xa_be_a64_scm_quick_hit_p(xs, d, dbit, sbit, fuel):
    if ((xs is None) or (fuel < 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("brk")):
            return None
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            is_tb = (
                al_eq(op, sym("tbz")) or
                (al_eq(op, sym("tbz-far")) or (al_eq(op, sym("tbnz")) or al_eq(op, sym("tbnz-far"))))
            )
            is_bc = (al_eq(op, sym("bcond")) or al_eq(op, sym("bcond-far")))
            tgt = (nth(3, ins) if al_truthy(is_tb) else nth(2, ins))
            return (
                (
                    xa_be_a64_scm_dead_ft_p(tail(xs), dbit, 5)
                    if al_truthy(xa_be_a64_peep_local_lbl_p(tgt))
                    else None
                )
                if al_truthy((is_bc if al_truthy(is_bc) else al_bool((not al_num_eq(head(tail(ins)), d)))))
                else None
            )
        else:
            if al_num_eq(fuel, 0):
                return None
            else:
                ud = xa_be_a64_peep_live_ud(ins, 0, 0, None)
                use = (ud & 536870911)
                def__2 = (ud >> 29)
                if (al_num_eq(((use | def__2) & dbit), 0) and al_num_eq((def__2 & sbit), 0)):
                    return xa_be_a64_scm_quick_hit_p(tail(xs), d, dbit, sbit, al_wrap((fuel - 1)))
                else:
                    return None

# Zero-alloc prescan checking whether `ir` has any potential cold-branch `mov-rr` candidate before building label maps.
# local
def xa_be_a64_scm_quick_p(xs):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("mov-rr")) and
            al_truthy((
                lambda d, s:
                    (
                        (
                            (
                                (
                                    (
                                        (
                                            (
                                                (
                                                    (
                                                        xa_be_a64_scm_quick_hit_p(tail(xs), d, xa_be_a64_peep_gbit(d), xa_be_a64_peep_gbit(s), 4)
                                                        if (not al_num_eq(s, 17))
                                                        else None
                                                    )
                                                    if (not al_num_eq(s, 16))
                                                    else None
                                                )
                                                if (not al_num_eq(d, 17))
                                                else None
                                            )
                                            if (not al_num_eq(d, 16))
                                            else None
                                        )
                                        if (not al_num_eq(d, s))
                                        else None
                                    )
                                    if (s <= 28)
                                    else None
                                )
                                if (s >= 0)
                                else None
                            )
                            if (d <= 28)
                            else None
                        )
                        if (d >= 0)
                        else None
                    )
            )(head(tail(ins)), nth(2, ins)))):
            return True
        else:
            return xa_be_a64_scm_quick_p(tail(xs))

# Sink hot-path `mov-rr` instructions across 0..4 non-conflicting ops and a conditional branch into single-predecessor
# non-fallthrough target blocks whenever the destination register is killed on the fallthrough path.
def xa_be_a64_peep_sink_cold_mov(ir):
    if ((ir is None) or (not al_truthy(xa_be_a64_scm_quick_p(ir)))):
        return ir
    else:
        sc = xa_be_a64_scm_scan(ir, None, {}, {}, None)
        ref_m = nth(0, sc)
        nf_m = nth(1, sc)
        has_cand = nth(2, sc)
        if ((not al_truthy(has_cand)) or al_num_eq(al_len(nf_m), 0)):
            return ir
        else:
            cm = xa_be_a64_scm_collect(ir, 0, ref_m, nf_m, {}, {})
            if al_num_eq(al_len(head(cm)), 0):
                return ir
            else:
                return xa_be_a64_scm_apply(ir, 0, head(cm), tail(cm), None)

# Drop unreachable dead `(b L)` (and its preceding unreferenced local labels) after an unconditional control transfer.
# local
def xa_be_a64_peep_drop_dead_jmps(xs, ref_m, dead, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            l = head(tail(ins))
            if (al_truthy(xa_be_a64_peep_local_lbl_p(l)) and (not (l in ref_m))):
                return xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, dead, acc)
            else:
                return xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, None, cons(ins, acc))
        elif (al_truthy(dead) and al_eq(op, sym("b"))):
            return xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, True, acc)
        elif (al_eq(op, sym("b")) or
            al_eq(op, sym("b-far")) or
            al_eq(op, sym("br")) or
            al_eq(op, sym("ret")) or
            al_eq(op, sym("brk"))):
            return xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, True, cons(ins, acc))
        else:
            return xa_be_a64_peep_drop_dead_jmps(tail(xs), ref_m, None, cons(ins, acc))

# Fast single-purpose scan collecting only local `L: b M` mappings (zero `cond-m` map allocation) and fallthrough `b L`.
# local
def xa_be_a64_peep_build_jmp_only(xs, jmp_m, has_ft):
    if (xs is None):
        return cons(jmp_m, has_ft)
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        if (al_eq(op, sym("lbl")) and al_truthy(xa_be_a64_peep_local_lbl_p(head(tail(ins))))):
            l = head(tail(ins))
            tl = xa_be_a64_peep_first_nonlbl_tail(r1)
            nxt = (None if (tl is None) else head(tl))
            if ((not (nxt is None)) and
                al_eq(head(nxt), sym("b")) and
                al_truthy(xa_be_a64_peep_local_lbl_p(head(tail(nxt)))) and
                (not al_equal(head(tail(nxt)), l))):
                return xa_be_a64_peep_build_jmp_only(r1, map_put(jmp_m, l, head(tail(nxt))), has_ft)
            else:
                return xa_be_a64_peep_build_jmp_only(r1, jmp_m, has_ft)
        elif ((not al_truthy(has_ft)) and
            al_eq(op, sym("b")) and
            al_truthy(xa_be_a64_peep_leading_lbl_p(r1, head(tail(ins))))):
            return xa_be_a64_peep_build_jmp_only(r1, jmp_m, True)
        else:
            return xa_be_a64_peep_build_jmp_only(r1, jmp_m, has_ft)

# Fast late jump-threading pass after shrink-wrap/DCE: threads local `L: b M` chains (preserving `bp-lbls`) and drops orphaned `b M`.
# local
def xa_be_a64_peep_thread_jmps_late(ir_list, bp_lbls):
    r = xa_be_a64_peep_build_jmp_only(ir_list, {}, None)
    jm = xa_be_a64_peep_drop_keys(head(r), bp_lbls)
    has_jm = al_bool((al_len(jm) > 0))
    if (not (al_truthy(has_jm) or al_truthy(tail(r)))):
        return ir_list
    else:
        rw = xa_be_a64_peep_rewrite_jmps_ex(ir_list, (jm if al_truthy(has_jm) else None), None, None)
        refs = (xa_be_a64_peep_count_refs(rw, {}) if al_truthy(has_jm) else None)
        if (refs is None):
            return rw
        else:
            return xa_be_a64_peep_drop_dead_jmps(rw, refs, None, None)

# Drop an adjacent same-register reload of a private frame slot or a fallthrough `(b L); (lbl L)` after late passes.
# Keep the store (including GC roots), and never cross a label, call, or other instruction.
def xa_be_a64_peep_final_reloads(xs, safe_slot_min, acc):
    if ((acc is None) and (not al_truthy(xa_be_a64_peep_has_final_reload_p(xs, safe_slot_min, None)))):
        return xs
    else:
        return xa_be_a64_peep_final_reloads_loop(xs, safe_slot_min, acc)

# Rewriting loop for `xa-be-a64-peep-final-reloads` invoked only when at least one reload or fallthrough jump exists.
# local
def xa_be_a64_peep_final_reloads_loop(xs, safe_slot_min, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        previous = (None if (acc is None) else head(acc))
        if (al_eq(head(ins), sym("b")) and
            pairp(tail(xs)) and
            al_eq(head(head(tail(xs))), sym("lbl")) and
            al_equal(head(tail(ins)), head(tail(head(tail(xs)))))):
            return xa_be_a64_peep_final_reloads_loop(tail(xs), safe_slot_min, acc)
        elif ((safe_slot_min < -8) and
            al_eq(head(ins), sym("ldur-x")) and
            al_equal(nth(2, ins), 29) and
            (head(tail(ins)) < 29) and
            (nth(3, ins) < -8) and
            (nth(3, ins) >= safe_slot_min) and
            (not (previous is None)) and
            al_truthy((lambda __xar_k: (al_equal(tail(previous), tail(ins)) if al_equal(__xar_k, sym("stur-x")) else ((
                (
                    lambda off:
                        (
                            lambda rt:
                                (
                                    (al_equal(nth(3, ins), off) and al_equal(head(tail(previous)), rt)) or
                                    (al_equal(nth(3, ins), al_wrap((off + 8))) and al_equal(nth(2, previous), rt))
                                )
                        )(head(tail(ins)))
                )(al_wrap((nth(4, previous) * 8)))
                if al_equal(nth(3, previous), 29)
                else None
            ) if al_equal(__xar_k, sym("stp-off")) else None)))(head(previous)))):
            return xa_be_a64_peep_final_reloads_loop(tail(xs), safe_slot_min, acc)
        else:
            return xa_be_a64_peep_final_reloads_loop(tail(xs), safe_slot_min, cons(ins, acc))

# Check whether one block contains any volatile memory op (`l.load.vol` or `l.store.vol`).
# local
def xa_be_a64_blk_has_vol_p(insts, i, n):
    if (i >= n):
        return None
    elif al_truthy((
        lambda op:
            (
                al_eq(op, sym("l.load.vol")) or
                (al_equal(op, "l.load.vol") or (al_eq(op, sym("l.store.vol")) or al_equal(op, "l.store.vol")))
            )
    )(xa_air_inst_op(xa_air_v_inst_at(insts, i)))):
        return True
    else:
        return xa_be_a64_blk_has_vol_p(insts, al_wrap((i + 1)), n)

# Check whether any block in `blks` contains a volatile load or store, so post-peephole LDP/STP pairing stays frame-only.
# local
def xa_be_a64_fn_has_vol_p(blks, i, n):
    if (i >= n):
        return None
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, i))
        if al_truthy(xa_be_a64_blk_has_vol_p(insts, 0, xa_air_v_ninsts(insts))):
            return True
        else:
            return xa_be_a64_fn_has_vol_p(blks, al_wrap((i + 1)), n)

# Bit `(1 << r)` for allocatable caller-saved AArch64 GPRs `x0..x15`, or 0 for callee-saved/reserved registers.
# local
def xa_be_a64_ipra_rbit(r):
    if (numberp(r) and (not f64p(r)) and (r >= 0) and (r < 16)):
        return al_wrap((1 << (r & 63)))
    else:
        return 0

# String labels defined in one AArch64 function IR list (its entry label and aliases).
# local
def xa_be_a64_ipra_own_lbls(ir, m):
    if (ir is None):
        return m
    elif (al_eq(head(head(ir)), sym("lbl")) and stringp(nth(1, head(ir)))):
        return xa_be_a64_ipra_own_lbls(tail(ir), map_put(m, nth(1, head(ir)), True))
    else:
        return xa_be_a64_ipra_own_lbls(tail(ir), m)

# Map every string label defined in `ir` to `mask`.
# local
def xa_be_a64_ipra_put_lbls(ir, mask, m):
    if (ir is None):
        return m
    elif (al_eq(head(head(ir)), sym("lbl")) and stringp(nth(1, head(ir)))):
        return xa_be_a64_ipra_put_lbls(tail(ir), mask, map_put(m, nth(1, head(ir)), mask))
    else:
        return xa_be_a64_ipra_put_lbls(tail(ir), mask, m)

# Caller-saved GPR clobber mask contributed by one AArch64 instruction, or -1 if outside the audited integer set.
# local
def xa_be_a64_ipra_ins_mask(ins, own, lbl_m):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")) or al_equal(__xar_case_k, sym("nop")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("dmb-ish")) or al_equal(__xar_case_k, sym("dmb-ishld")) or al_equal(__xar_case_k, sym("dmb-osh")) or al_equal(__xar_case_k, sym("dmb-oshld")) or al_equal(__xar_case_k, sym("dsb-ish")) or al_equal(__xar_case_k, sym("dsb-ishst")) or al_equal(__xar_case_k, sym("dsb-sy")) or al_equal(__xar_case_k, sym("isb")) or al_equal(__xar_case_k, sym("wfi")) or al_equal(__xar_case_k, sym("yield")) or al_equal(__xar_case_k, sym("clrex")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-sp")) or al_equal(__xar_case_k, sym("cmp-r-asr63")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ccmp-i")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("stp-off")):
        return 0
    elif al_equal(__xar_case_k, sym("stp-pre")):
        if al_num_eq(nth(3, ins), 31):
            return 0
        else:
            return -1
    elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("bl")):
        return xa_be_x64_ipra_tgt_mask(head(tail(ins)), own, lbl_m)
    elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")):
        return xa_be_x64_ipra_tgt_mask(nth(2, ins), own, lbl_m)
    elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
        return xa_be_x64_ipra_tgt_mask(nth(3, ins), own, lbl_m)
    elif al_equal(__xar_case_k, sym("ldp-off")):
        return (xa_be_a64_ipra_rbit(nth(1, ins)) | xa_be_a64_ipra_rbit(nth(2, ins)))
    elif al_equal(__xar_case_k, sym("ldp-post")):
        if al_num_eq(nth(3, ins), 31):
            return (xa_be_a64_ipra_rbit(nth(1, ins)) | xa_be_a64_ipra_rbit(nth(2, ins)))
        else:
            return -1
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("sub-r")) or al_equal(__xar_case_k, sym("adds-r")) or al_equal(__xar_case_k, sym("subs-r")) or al_equal(__xar_case_k, sym("add-ext")) or al_equal(__xar_case_k, sym("sub-ext")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r")) or al_equal(__xar_case_k, sym("bic-r")) or al_equal(__xar_case_k, sym("orr-r")) or al_equal(__xar_case_k, sym("eor-r")) or al_equal(__xar_case_k, sym("orn-r")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("mul")) or al_equal(__xar_case_k, sym("smulh")) or al_equal(__xar_case_k, sym("umulh")) or al_equal(__xar_case_k, sym("madd")) or al_equal(__xar_case_k, sym("msub")) or al_equal(__xar_case_k, sym("sdiv")) or al_equal(__xar_case_k, sym("udiv")) or al_equal(__xar_case_k, sym("udiv32")) or al_equal(__xar_case_k, sym("lslv")) or al_equal(__xar_case_k, sym("lsrv")) or al_equal(__xar_case_k, sym("asrv")) or al_equal(__xar_case_k, sym("rorv")) or al_equal(__xar_case_k, sym("rorv32")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("rbit")) or al_equal(__xar_case_k, sym("clz")) or al_equal(__xar_case_k, sym("rev")) or al_equal(__xar_case_k, sym("rev32")) or al_equal(__xar_case_k, sym("cset")) or al_equal(__xar_case_k, sym("csel")) or al_equal(__xar_case_k, sym("csinc")) or al_equal(__xar_case_k, sym("csinv")) or al_equal(__xar_case_k, sym("csneg")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("mrs-cntvct")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("ldar-x")) or al_equal(__xar_case_k, sym("ldar-w")) or al_equal(__xar_case_k, sym("ldar-h")) or al_equal(__xar_case_k, sym("ldar-b")) or al_equal(__xar_case_k, sym("ldaxr-x")) or al_equal(__xar_case_k, sym("ldaxr-w")) or al_equal(__xar_case_k, sym("ldaxr-h")) or al_equal(__xar_case_k, sym("ldaxr-b")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")) or al_equal(__xar_case_k, sym("casal-x")) or al_equal(__xar_case_k, sym("casal-w")) or al_equal(__xar_case_k, sym("casal-h")) or al_equal(__xar_case_k, sym("casal-b")):
        return xa_be_a64_ipra_rbit(nth(1, ins))
    elif al_equal(__xar_case_k, sym("adr-str-x")) or al_equal(__xar_case_k, sym("ldaddal-x")) or al_equal(__xar_case_k, sym("ldaddal-w")) or al_equal(__xar_case_k, sym("ldaddal-h")) or al_equal(__xar_case_k, sym("ldaddal-b")) or al_equal(__xar_case_k, sym("swpal-x")) or al_equal(__xar_case_k, sym("swpal-w")) or al_equal(__xar_case_k, sym("swpal-h")) or al_equal(__xar_case_k, sym("swpal-b")) or al_equal(__xar_case_k, sym("ldsetal-x")) or al_equal(__xar_case_k, sym("ldsetal-w")) or al_equal(__xar_case_k, sym("ldclral-x")) or al_equal(__xar_case_k, sym("ldclral-w")):
        return xa_be_a64_ipra_rbit(nth(2, ins))
    else:
        return -1

# Union of caller-saved `x0..x15` clobber bits across `ir`, or -1 if any instruction is outside the audited set.
# local
def xa_be_a64_ipra_ir_mask(ir, own, lbl_m, acc):
    if (ir is None):
        return (acc & 65535)
    else:
        m = xa_be_a64_ipra_ins_mask(head(ir), own, lbl_m)
        if (m < 0):
            return -1
        else:
            return xa_be_a64_ipra_ir_mask(tail(ir), own, lbl_m, (acc | m))

# True when instruction slice i..n-1 of one AIR block has no calls, safepoints, or GC ops (true leaf check).
# local
def xa_be_a64_ipra_insts_nogc_p(insts, i, n):
    if (i >= n):
        return True
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        attrs = xa_air_inst_attrs(ins)
        if (al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")) or
            al_equal(op, "l.gc.check") or
            al_equal(op, "l.store.wb") or
            al_equal(op, "h.case") or
            al_equal(op, "h.catch.enter") or
            al_equal(op, "call") or
            al_equal(op, "call.u") or
            al_equal(op, "call.ind") or
            al_equal(op, "call.rt") or
            al_equal(op, "call.clo") or
            ((al_len(op) >= 7) and al_truthy(string_eq_at(op, 0, "h.alloc")))):
            return None
        else:
            return xa_be_a64_ipra_insts_nogc_p(insts, al_wrap((i + 1)), n)

# True when every block in `blks` has no calls, tailcalls, safepoints, or GC ops (transitively GC-free leaf).
# local
def xa_be_a64_ipra_blks_nogc_p(blks, i, n):
    if (i >= n):
        return True
    else:
        blk = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if ((not al_equal(top, "tailcall")) and
            (not al_equal(top, "tailcall.u")) and
            (not al_equal(top, "tailcall.rt")) and
            (not al_equal(top, "tailcall.clo")) and
            (not al_equal(top, "h.catch-ret")) and
            al_truthy(xa_be_a64_ipra_insts_nogc_p(insts, 0, xa_air_v_ninsts(insts)))):
            return xa_be_a64_ipra_blks_nogc_p(blks, al_wrap((i + 1)), n)
        else:
            return None

# Collect eligible GC-free `no-tc` integer/pointer leaf names in `funcs`.
# local
def xa_be_a64_ipra_leaf_set(funcs, m):
    if (funcs is None):
        return m
    elif al_truthy((
        lambda fn:
            (
                (
                    (
                        (lambda blks: xa_be_a64_ipra_blks_nogc_p(blks, 0, xa_air_v_nblks(blks)))(xa_air_fn_blocks(fn))
                        if al_truthy(xa_be_x64_ipra_int_tys_p(xa_air_fn_rets(fn)))
                        else None
                    )
                    if al_truthy(xa_be_x64_ipra_int_params_p(xa_air_fn_params(fn)))
                    else None
                )
                if al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "no-tc"))
                else None
            )
    )(head(funcs))):
        return xa_be_a64_ipra_leaf_set(tail(funcs), map_put(m, xa_air_fn_name(head(funcs)), True))
    else:
        return xa_be_a64_ipra_leaf_set(tail(funcs), m)

# Initialize module IPRA state `(vec leaf-m fn-mask-m lbl-mask-m called-m)` for AArch64 `no-tc` modules, or nil.
# local
def xa_be_a64_ipra_init(funcs):
    leaf_m = xa_be_a64_ipra_leaf_set(funcs, {})
    if al_num_eq(al_len(leaf_m), 0):
        return None
    else:
        return [leaf_m, {}, {}, xa_be_x64_ipra_callees(funcs, leaf_m, {})]

# Record one compiled eligible leaf's exact `x0..x15` clobber mask under its name and entry labels.
# local
def xa_be_a64_ipra_record(ipra, fn, ir):
    if ((ipra is None) or (not (xa_air_fn_name(fn) in ipra[0]))):
        return ipra
    else:
        mask = xa_be_a64_ipra_ir_mask(ir, xa_be_a64_ipra_own_lbls(ir, {}), ipra[2], 0)
        if (mask < 0):
            return ipra
        else:
            return [
                ipra[0],
                map_put(ipra[1], xa_air_fn_name(fn), mask),
                xa_be_a64_ipra_put_lbls(ir, mask, ipra[2]),
                ipra[3]
            ]

# Prepend `(align32)` before any raw leaf called by another function in the module.
# local
def xa_be_a64_ipra_align(ir, fn, ipra):
    if ((not (ipra is None)) and (xa_air_fn_name(fn) in ipra[3])):
        return cons([sym("align32")], ir)
    else:
        return ir

# Map AArch64 caller-saved GPR number `0..15` to its RA register name.
# local
def xa_be_a64_ipra_gpr_name(r):
    __xar_case_k = r
    if al_equal(__xar_case_k, 0):
        return "x0"
    elif al_equal(__xar_case_k, 1):
        return "x1"
    elif al_equal(__xar_case_k, 2):
        return "x2"
    elif al_equal(__xar_case_k, 3):
        return "x3"
    elif al_equal(__xar_case_k, 4):
        return "x4"
    elif al_equal(__xar_case_k, 5):
        return "x5"
    elif al_equal(__xar_case_k, 6):
        return "x6"
    elif al_equal(__xar_case_k, 7):
        return "x7"
    elif al_equal(__xar_case_k, 8):
        return "x8"
    elif al_equal(__xar_case_k, 9):
        return "x9"
    elif al_equal(__xar_case_k, 10):
        return "x10"
    elif al_equal(__xar_case_k, 11):
        return "x11"
    elif al_equal(__xar_case_k, 12):
        return "x12"
    elif al_equal(__xar_case_k, 13):
        return "x13"
    elif al_equal(__xar_case_k, 14):
        return "x14"
    elif al_equal(__xar_case_k, 15):
        return "x15"
    else:
        return None

# Build the RA clobber name list for bits set in `mask` across `0..15`.
# local
def xa_be_a64_ipra_mask_names(r, mask, acc):
    if (r >= 16):
        return reverse(acc)
    elif al_num_eq((mask & al_wrap((1 << (r & 63)))), 0):
        return xa_be_a64_ipra_mask_names(al_wrap((r + 1)), mask, acc)
    else:
        return xa_be_a64_ipra_mask_names(al_wrap((r + 1)), mask, cons(xa_be_a64_ipra_gpr_name(r), acc))

# Eligible AArch64 IPRA call-site clobber mask (callee mask | arg regs | x0), or -1 if ineligible.
# local
def xa_be_a64_ipra_site_mask(ins, mi, ipra_m, valtbl):
    args = xa_air_inst_args(ins)
    callee = (xa_air_v_callee_name(args) if pairp(args) else None)
    nargs = (xa_list_len(tail(args)) if pairp(args) else 0)
    if (stringp(callee) and
        (callee in ipra_m) and
        al_num_eq(mi[4], 2) and
        (nargs <= 8) and
        al_truthy(xa_be_x64_ipra_int_args_p(tail(args), valtbl)) and
        al_truthy(xa_be_x64_ipra_int_dsts_p(xa_air_inst_dsts(ins))) and
        al_truthy(xa_be_x64_leaf_call_p(str(xa_air_inst_op(ins)), callee, xa_air_inst_attrs(ins), ipra_m))):
        return (ipra_m.get(callee) | (1 | al_wrap((al_wrap((1 << (nargs & 63))) - 1))))
    else:
        return -1

# Narrow clobbers on eligible leaf call minsts inside one block.
# local
def xa_be_a64_ipra_apply_insts(insts, j, n, minsts, ipra_m, valtbl):
    if (j >= n):
        return minsts
    else:
        mi = al_vec_ref(minsts, j)
        mask = xa_be_a64_ipra_site_mask(xa_air_v_inst_at(insts, j), mi, ipra_m, valtbl)
        return xa_be_a64_ipra_apply_insts(insts, al_wrap((j + 1)), n, (
            vec_set(
                minsts,
                j,
                xa_air_ra_mk_minst(mi[0], mi[1], mi[2], cons("flags", xa_be_a64_ipra_mask_names(0, mask, None)), 0)
            )
            if (mask >= 0)
            else minsts
        ), ipra_m, valtbl)

# Narrow clobbers across all MIR blocks for AArch64 IPRA.
# local
def xa_be_a64_ipra_apply_blks(blocks, i, n, mblks, ipra_m, valtbl):
    if (i >= n):
        return mblks
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i))
        mb = al_vec_ref(mblks, i)
        ms = xa_air_ra_mblk_minsts(mb)
        ms1 = xa_be_a64_ipra_apply_insts(insts, 0, xa_air_v_ninsts(insts), ms, ipra_m, valtbl)
        return xa_be_a64_ipra_apply_blks(blocks, al_wrap((i + 1)), n, (mblks if al_eq(ms1, ms) else vec_set(mblks, i, vec_set(mb, 4, ms1))), ipra_m, valtbl)

# Apply AArch64 IPRA narrowed call clobbers to a `xa-be-a64-build-mir-with-scan` result (skipped with catch handlers).
# local
def xa_be_a64_ipra_apply(mir, air_fn, ipra_m):
    blocks = xa_air_fn_blocks(air_fn)
    if ((ipra_m is None) or
        al_num_eq(al_len(ipra_m), 0) or
        al_truthy(xa_air_ra_blocks_have_handler_p(blocks, 0, xa_air_v_nblks(blocks)))):
        return mir
    else:
        mfn = nth(0, mir)
        return cons(
            vec_set(
                mfn,
                3,
                xa_be_a64_ipra_apply_blks(blocks, 0, xa_air_v_nblks(blocks), xa_air_ra_mfn_blks(mfn), ipra_m, xa_air_fn_valtbl(air_fn))
            ),
            tail(mir)
        )

# Patch `call-use-m` entries for recorded IPRA callees into `(cons arg-use-mask clobber-def-mask)` pairs.
# local
def xa_be_a64_ipra_patch_cuse_loop(ks, cuse, ipra_lbl_m, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        u = cuse.get(k)
        return xa_be_a64_ipra_patch_cuse_loop(tail(ks), cuse, ipra_lbl_m, (
            map_put(acc, k, cons(u, ((ipra_lbl_m.get(k) | 1) | 196608)))
            if ((not pairp(u)) and (k in ipra_lbl_m))
            else acc
        ))

# Return `call-use-m` enriched with exact IPRA clobber masks for downstream peephole/liveness passes.
# local
def xa_be_a64_ipra_patch_cuse(cuse, ipra_lbl_m):
    if ((cuse is None) or (ipra_lbl_m is None) or al_num_eq(al_len(ipra_lbl_m), 0)):
        return cuse
    else:
        return xa_be_a64_ipra_patch_cuse_loop(map_keys(cuse), cuse, ipra_lbl_m, cuse)

# True when GPR `r` is dead at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map) from AArch64 liveness.
# local
def xa_be_a64_pp_dead_at_lbl_p(r, lbl, lbl_m, lin_m):
    return (
        (
            lambda bid:
                (
                    lambda lm:
                        (al_bool((lm >= 0)) and al_bool(al_num_eq((lm & al_wrap((1 << (r & 63)))), 0)))
                )(((al_vec_ref(lin_m, bid) if ((bid >= 0) and (bid < al_len(lin_m))) else 536870911) if (not mapp(lin_m)) else (lin_m.get(bid) if (bid in lin_m) else 536870911)))
        )(lbl_m.get(lbl))
        if (lbl in lbl_m)
        else None
    )

# True when GPR `r` (`0..25`) is provably dead immediately before `xs` using bounded forward scan + `lbl-m`/`lin-m`.
# At `ret`, only `x0` is live when `single-ret-p` or when `(str-x 31 28 224)` clears MV-return state (non-`raw-mv-p`).
def xa_be_a64_pp_dead_after_p(r, xs, lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, fuel):
    if ((xs is None) or (fuel <= 0) or (r < 0) or (r > 25)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        rb = al_wrap((1 << (r & 63)))
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("ret")):
            if al_truthy(single_ret_p):
                return al_bool((not al_num_eq(r, 0)))
            else:
                return al_bool((r > 7))
        elif al_equal(__xar_case_k, sym("brk")):
            return True
        elif al_equal(__xar_case_k, sym("br")):
            return None
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            return xa_be_a64_pp_dead_at_lbl_p(r, head(tail(ins)), lbl_m, lin_m)
        elif al_equal(__xar_case_k, sym("lbl")):
            return xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")):
            return (
                xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
                if al_truthy(xa_be_a64_pp_dead_at_lbl_p(r, nth(2, ins), lbl_m, lin_m))
                else None
            )
        elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")):
            return (
                (
                    xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
                    if al_truthy(xa_be_a64_pp_dead_at_lbl_p(r, nth(2, ins), lbl_m, lin_m))
                    else None
                )
                if (not al_num_eq(head(tail(ins)), r))
                else None
            )
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            return (
                (
                    xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, single_ret_p, orig_sr, raw_mv_p, al_wrap((fuel - 1)))
                    if al_truthy(xa_be_a64_pp_dead_at_lbl_p(r, nth(3, ins), lbl_m, lin_m))
                    else None
                )
                if (not al_num_eq(head(tail(ins)), r))
                else None
            )
        else:
            ud = xa_be_a64_peep_live_ud(ins, 477630463, 477626369, call_use_m)
            u = (ud & 536870911)
            d = (ud >> 29)
            sr1 = (True if ((not al_truthy(raw_mv_p)) and al_equal(ins, [sym("str-x"), 31, 28, 224])) else (orig_sr if (al_eq(op, sym("bl")) or
                al_eq(op, sym("blr")) or
                ((al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and al_equal(nth(2, ins), 28)) or
                (al_eq(op, sym("stp-off")) and al_equal(nth(3, ins), 28))) else single_ret_p))
            if (not al_num_eq((u & rb), 0)):
                return None
            elif (not al_num_eq((d & rb), 0)):
                return True
            else:
                return xa_be_a64_pp_dead_after_p(r, tail(xs), lbl_m, lin_m, call_use_m, sr1, orig_sr, raw_mv_p, al_wrap((fuel - 1)))

# Bit width stored by a narrow/integer AArch64 store opcode (`8`, `16`, `32`, `64`), or `0` otherwise.
# local
def xa_be_a64_pp_store_bits(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("str-rb")):
        return 8
    elif al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("str-rh")):
        return 16
    elif al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("str-rw")):
        return 32
    elif al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("str-rx")):
        return 64
    else:
        return 0

# Rewrite the stored value register of an AArch64 store instruction from `old-r` to `new-r` (only if not an address reg).
# local
def xa_be_a64_pp_retgt_store(st, old_r, new_r):
    op = head(st)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-b")):
        if (al_num_eq(nth(1, st), old_r) and (not al_num_eq(nth(2, st), old_r))):
            return [op, new_r, nth(2, st), nth(3, st)]
        else:
            return None
    elif al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")):
        if (al_num_eq(nth(1, st), old_r) and
            (not al_num_eq(nth(2, st), old_r)) and
            (not al_num_eq(nth(3, st), old_r))):
            return [op, new_r, nth(2, st), nth(3, st), nth(4, st)]
        else:
            return None
    else:
        return None

# Decode 64-bit signed constant from 1-insn `(movz/movn r imm 0)` with `0 <= r <= 28`, or nil.
# local
def xa_be_a64_pp_movw0_val(ins):
    op = head(ins)
    if ((al_eq(op, sym("movz")) or al_eq(op, sym("movn"))) and
        (nth(1, ins) >= 0) and
        (nth(1, ins) < 29) and
        al_num_eq(nth(3, ins), 0)):
        if al_eq(op, sym("movz")):
            return nth(2, ins)
        else:
            return al_wrap((-1 - nth(2, ins)))
    else:
        return None

# True when `cmp-r`/`cmp-i` instruction `ins` reads GPR `r`.
# local
def xa_be_a64_pp_cmp_uses_p(ins, r):
    return (
        al_bool(al_num_eq(nth(1, ins), r)) or
        (al_eq(head(ins), sym("cmp-r")) and al_bool(al_num_eq(nth(2, ins), r)))
    )

# Try to fold `(movz/movn rA kA 0); (movz/movn rB kB 0); (cmp-r/cmp-i ...); (csel d rA rB cc)` into 3 insns
# (`movz/movn keep; cmp; csinc/csneg/csinv`) when the dropped constant reg is unused by `cmp` and dead after `csel`.
# local
def xa_be_a64_pp_fold_mov2_csel(i0, i1, i2, i3, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p):
    v0 = xa_be_a64_pp_movw0_val(i0)
    v1 = xa_be_a64_pp_movw0_val(i1)
    op2 = head(i2)
    if ((v0 is None) or
        (v1 is None) or
        al_num_eq(nth(1, i0), nth(1, i1)) or
        (not (al_eq(op2, sym("cmp-r")) or al_eq(op2, sym("cmp-i")))) or
        (not al_eq(head(i3), sym("csel"))) or
        (nth(1, i3) < 0) or
        (nth(1, i3) >= 29)):
        return None
    else:
        r0 = nth(1, i0)
        r1 = nth(1, i1)
        d = nth(1, i3)
        a = nth(2, i3)
        b = nth(3, i3)
        cc = nth(4, i3)
        inv = (xa_be_a64_invert_cc(cc) if (xa_be_a64_cc_code(cc) < 14) else None)
        if (inv is None):
            return None
        elif (al_num_eq(a, r0) and al_num_eq(b, r1)):
            r1_ok = (
                (
                    True
                    if al_num_eq(d, r1)
                    else xa_be_a64_pp_dead_after_p(r1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                )
                if (not al_truthy(xa_be_a64_pp_cmp_uses_p(i2, r1)))
                else None
            )
            r0_ok = (
                (
                    True
                    if al_num_eq(d, r0)
                    else xa_be_a64_pp_dead_after_p(r0, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                )
                if (not al_truthy(xa_be_a64_pp_cmp_uses_p(i2, r0)))
                else None
            )
            if (al_truthy(r1_ok) and al_num_eq(v1, al_wrap((0 - v0)))):
                return [i0, i2, [sym("csneg"), d, r0, r0, cc]]
            elif (al_truthy(r1_ok) and al_num_eq(v1, al_wrap((-1 - v0)))):
                return [i0, i2, [sym("csinv"), d, r0, r0, cc]]
            elif (al_truthy(r1_ok) and al_num_eq(v1, al_wrap((v0 + 1)))):
                return [i0, i2, [sym("csinc"), d, r0, r0, cc]]
            elif (al_truthy(r0_ok) and al_num_eq(v0, al_wrap((0 - v1)))):
                return [i1, i2, [sym("csneg"), d, r1, r1, inv]]
            elif (al_truthy(r0_ok) and al_num_eq(v0, al_wrap((-1 - v1)))):
                return [i1, i2, [sym("csinv"), d, r1, r1, inv]]
            elif (al_truthy(r0_ok) and al_num_eq(v0, al_wrap((v1 + 1)))):
                return [i1, i2, [sym("csinc"), d, r1, r1, inv]]
            else:
                return None
        elif (al_num_eq(a, r1) and al_num_eq(b, r0)):
            r0_ok = (
                (
                    True
                    if al_num_eq(d, r0)
                    else xa_be_a64_pp_dead_after_p(r0, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                )
                if (not al_truthy(xa_be_a64_pp_cmp_uses_p(i2, r0)))
                else None
            )
            r1_ok = (
                (
                    True
                    if al_num_eq(d, r1)
                    else xa_be_a64_pp_dead_after_p(r1, tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                )
                if (not al_truthy(xa_be_a64_pp_cmp_uses_p(i2, r1)))
                else None
            )
            if (al_truthy(r0_ok) and al_num_eq(v0, al_wrap((0 - v1)))):
                return [i1, i2, [sym("csneg"), d, r1, r1, cc]]
            elif (al_truthy(r0_ok) and al_num_eq(v0, al_wrap((-1 - v1)))):
                return [i1, i2, [sym("csinv"), d, r1, r1, cc]]
            elif (al_truthy(r0_ok) and al_num_eq(v0, al_wrap((v1 + 1)))):
                return [i1, i2, [sym("csinc"), d, r1, r1, cc]]
            elif (al_truthy(r1_ok) and al_num_eq(v1, al_wrap((0 - v0)))):
                return [i0, i2, [sym("csneg"), d, r0, r0, inv]]
            elif (al_truthy(r1_ok) and al_num_eq(v1, al_wrap((-1 - v0)))):
                return [i0, i2, [sym("csinv"), d, r0, r0, inv]]
            elif (al_truthy(r1_ok) and al_num_eq(v1, al_wrap((v0 + 1)))):
                return [i0, i2, [sym("csinc"), d, r0, r0, inv]]
            else:
                return None
        else:
            return None

# Post-liveness AArch64 micro-peepholes (`mvn+and -> bic`, dead `sbfm`/`ubfm`/`movz 0` before narrow store, `cmp+bcond+sub -> subs+bcond`,
# `add1/neg/mvn + csel`, `cset+cmp0+csel*`, `cset+cbz/cbnz -> bcond/cbz/tbz`, `and+cmp0 -> tst/tbz`, and dead `add-i 16`).
# local
def xa_be_a64_post_peep_loop(xs, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        if (al_eq(op, sym("mvn-r")) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("and-r")) and
            al_truthy((
                lambda r:
                    (
                        lambda d:
                            (
                                lambda a:
                                    (
                                        lambda b:
                                            (
                                                (
                                                    (
                                                        True
                                                        if al_num_eq(d, r)
                                                        else xa_be_a64_pp_dead_after_p(r, tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                                                    )
                                                    if (not (al_num_eq(a, r) and al_num_eq(b, r)))
                                                    else None
                                                )
                                                if (al_num_eq(a, r) or al_num_eq(b, r))
                                                else None
                                            )
                                    )(nth(3, head(r1)))
                            )(nth(2, head(r1)))
                    )(nth(1, head(r1)))
            )(nth(1, ins)))):
            r = nth(1, ins)
            s = nth(2, ins)
            a2 = head(r1)
            other = (nth(2, a2) if al_num_eq(nth(3, a2), r) else nth(3, a2))
            return xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons([sym("bic-r"), nth(1, a2), other, s], acc))
        elif ((al_eq(op, sym("sbfm")) or al_eq(op, sym("ubfm"))) and
            al_num_eq(nth(3, ins), 0) and
            (nth(2, ins) < 31) and
            (al_num_eq(nth(4, ins), 7) or al_num_eq(nth(4, ins), 15) or al_num_eq(nth(4, ins), 31)) and
            pairp(r1) and
            al_truthy((
                lambda sb:
                    (
                        (
                            (
                                xa_be_a64_pp_dead_after_p(nth(1, ins), tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                                if (not (xa_be_a64_pp_retgt_store(head(r1), nth(1, ins), nth(2, ins)) is None))
                                else None
                            )
                            if (sb <= al_wrap((nth(4, ins) + 1)))
                            else None
                        )
                        if (sb > 0)
                        else None
                    )
            )(xa_be_a64_pp_store_bits(head(head(r1)))))):
            nst = xa_be_a64_pp_retgt_store(head(r1), nth(1, ins), nth(2, ins))
            return xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(nst, acc))
        elif (al_eq(op, sym("movz")) and
            al_equal(nth(2, ins), 0) and
            al_equal(nth(3, ins), 0) and
            pairp(r1) and
            (not (xa_be_a64_pp_retgt_store(head(r1), nth(1, ins), 31) is None)) and
            al_truthy(xa_be_a64_pp_dead_after_p(nth(1, ins), tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32))):
            nst = xa_be_a64_pp_retgt_store(head(r1), nth(1, ins), 31)
            return xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(nst, acc))
        elif (al_eq(op, sym("cmp-i")) and
            (nth(1, ins) < 31) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("bcond")) and
            pairp(tail(r1)) and
            al_truthy((
                lambda sins, r, k:
                    (
                        (
                            (
                                (
                                    xa_be_a64_pp_dead_at_lbl_p(r, nth(2, head(r1)), lbl_m, lin_m)
                                    if al_equal(nth(3, sins), k)
                                    else None
                                )
                                if al_num_eq(nth(2, sins), r)
                                else None
                            )
                            if al_num_eq(nth(1, sins), r)
                            else None
                        )
                        if al_eq(head(sins), sym("sub-i"))
                        else None
                    )
            )(head(tail(r1)), nth(1, ins), nth(2, ins)))):
            r = nth(1, ins)
            k = nth(2, ins)
            br = head(r1)
            return xa_be_a64_post_peep_loop(tail(tail(r1)), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(br, cons([sym("subs-i"), r, r, k], acc)))
        elif ((al_eq(op, sym("add-i")) or al_eq(op, sym("neg-r")) or al_eq(op, sym("mvn-r"))) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("csel")) and
            (not (xa_be_a64_peep_fold_csel_op(ins, head(r1)) is None)) and
            (al_equal(nth(1, head(r1)), nth(1, ins)) or
                al_truthy(xa_be_a64_pp_dead_after_p(nth(1, ins), tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)))):
            return xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(xa_be_a64_peep_fold_csel_op(ins, head(r1)), acc))
        elif ((al_eq(op, sym("movz")) or al_eq(op, sym("movn"))) and
            pairp(r1) and
            pairp(tail(r1)) and
            pairp(tail(tail(r1))) and
            (not (xa_be_a64_pp_fold_mov2_csel(ins, head(r1), head(tail(r1)), head(tail(tail(r1))), tail(tail(tail(r1))), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p) is None))):
            rep = xa_be_a64_pp_fold_mov2_csel(ins, head(r1), head(tail(r1)), head(tail(tail(r1))), tail(tail(tail(r1))), lbl_m, lin_m, call_use_m, single_ret_p, raw_mv_p)
            return xa_be_a64_post_peep_loop(tail(tail(tail(r1))), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, xa_rev_prepend(rep, acc))
        elif (al_eq(op, sym("add-i")) and
            al_equal(nth(3, ins), 16) and
            (nth(1, ins) < 26) and
            al_truthy(xa_be_a64_pp_dead_after_p(nth(1, ins), r1, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 48))):
            return xa_be_a64_post_peep_loop(r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, acc)
        elif (al_eq(op, sym("cset")) and
            (nth(1, ins) < 31) and
            (xa_be_a64_cc_code(nth(2, ins)) < 14) and
            pairp(r1) and
            (al_eq(head(head(r1)), sym("cbz")) or al_eq(head(head(r1)), sym("cbnz"))) and
            al_equal(nth(1, head(r1)), nth(1, ins)) and
            al_truthy(xa_be_a64_pp_dead_at_lbl_p(nth(1, ins), nth(2, head(r1)), lbl_m, lin_m)) and
            al_truthy(xa_be_a64_pp_dead_after_p(nth(1, ins), tail(r1), lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32))):
            br = head(r1)
            tgt = nth(2, br)
            eff_cc = (nth(2, ins) if al_eq(head(br), sym("cbnz")) else xa_be_a64_invert_cc(nth(2, ins)))
            c0_br = (
                xa_be_a64_pp_cmp0_br(head(acc), eff_cc, tgt)
                if (pairp(acc) and
                    (not (flag_m is None)) and
                    al_truthy(xa_be_a64_peep_flags_dead_both_p(tail(r1), tgt, flag_m)))
                else None
            )
            if (not (c0_br is None)):
                return xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(c0_br, tail(acc)))
            else:
                return xa_be_a64_post_peep_loop(tail(r1), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons([sym("bcond"), eff_cc, tgt], acc))
        elif (al_eq(op, sym("cset")) and
            (not (xa_be_a64_pp_fold_cset_csel(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p) is None))):
            ch = xa_be_a64_pp_fold_cset_csel(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
            out_xs = head(ch)
            tail_2 = tail(ch)
            cs1 = head(out_xs)
            cs2 = (
                xa_be_a64_peep_fold_csel_op(head(acc), cs1)
                if ((tail(out_xs) is None) and
                    pairp(acc) and
                    al_eq(head(cs1), sym("csel")) and
                    al_truthy((
                        lambda p:
                            (
                                (
                                    (
                                        (
                                            True
                                            if al_equal(nth(1, cs1), nth(1, p))
                                            else xa_be_a64_pp_dead_after_p(nth(1, p), tail_2, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 32)
                                        )
                                        if (not (xa_be_a64_peep_fold_csel_op(p, cs1) is None))
                                        else None
                                    )
                                    if (not al_equal(nth(2, p), nth(1, ins)))
                                    else None
                                )
                                if (al_eq(head(p), sym("add-i")) or al_eq(head(p), sym("neg-r")) or al_eq(head(p), sym("mvn-r")))
                                else None
                            )
                    )(head(acc))))
                else None
            )
            if (not (cs2 is None)):
                return xa_be_a64_post_peep_loop(tail_2, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(cs2, tail(acc)))
            else:
                return xa_be_a64_post_peep_loop(tail_2, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, xa_rev_prepend(out_xs, acc))
        elif ((al_eq(op, sym("and-bm")) or al_eq(op, sym("and-bm0")) or al_eq(op, sym("and-r"))) and
            (not (xa_be_a64_pp_fold_and_cmp0(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p) is None))):
            rw = xa_be_a64_pp_fold_and_cmp0(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
            return xa_be_a64_post_peep_loop(tail(rw), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(head(rw), acc))
        elif (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("orr-bm")) or al_equal(__xar_k, sym("orr-bm0")) or al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("ubfm")) else None))(op)) and
            (nth(1, ins) < 29) and
            al_truthy(xa_be_a64_pp_dead_after_p(nth(1, ins), r1, lbl_m, lin_m, call_use_m, single_ret_p, single_ret_p, raw_mv_p, 160))):
            return xa_be_a64_post_peep_loop(r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, acc)
        elif al_truthy((
            lambda cg:
                al_bool((not (cg is None)))
        )(xa_be_a64_pp_try_cset_gap(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p))):
            cg = xa_be_a64_pp_try_cset_gap(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
            return xa_be_a64_post_peep_loop(tail(cg), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, xa_rev_prepend(head(cg), acc))
        elif al_truthy((
            lambda ex:
                al_bool((not (ex is None)))
        )(xa_be_a64_pp_ext_rule(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p))):
            ex = xa_be_a64_pp_ext_rule(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
            return xa_be_a64_post_peep_loop(cons(head(ex), tail(ex)), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, acc)
        elif al_truthy((
            lambda em:
                al_bool((not (em is None)))
        )(xa_be_a64_pp_ext_multi(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p))):
            em = xa_be_a64_pp_ext_multi(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p)
            return xa_be_a64_post_peep_loop(tail(em), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, xa_rev_prepend(head(em), acc))
        else:
            return xa_be_a64_post_peep_loop(r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, cons(ins, acc))

# True when `tgt` is a non-GC-walking immediate fatal exit trap (never scans `[x29, #-8]` or unwinds catch frames).
# local
def xa_be_a64_compact_exit_trap_p(tgt):
    return (
        stringp(tgt) and
        (
            al_equal(tgt, "rt_prim_oob") or
            (
                al_equal(tgt, "rt_prim_oob_val") or
                (
                    al_equal(tgt, "rt_div_zero") or
                    (
                        al_equal(tgt, "rt_fx_ovf") or
                        (
                            al_equal(tgt, "rt_err_i64raw_ovf") or
                            (
                                al_equal(tgt, "rt_err_type") or
                                (
                                    al_equal(tgt, "rt_err_pair") or
                                    (
                                        al_equal(tgt, "rt_err_not_num") or
                                        (
                                            al_equal(tgt, "rt_err_i64_val") or
                                            (
                                                al_equal(tgt, "rt_err_arity") or
                                                (
                                                    al_equal(tgt, "rt_sb_stack_err") or
                                                    (
                                                        al_equal(tgt, "rt_sb_cap_err") or
                                                        (al_equal(tgt, "rt_sandbox_fuel_err") or al_equal(tgt, "rt_gc_oom"))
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

# Validate a spill-free `no-tc` + `noguard` AArch64 IR list for empty 16B GC-header compaction:
# requires exactly one paired `(sub-i 31 31 16); (stur-x 31 29 -8)` prologue, zero other `sp`/`x29` uses,
# no `blr`/`svc`, and every `bl` targeting a proven call-free GC-free leaf in `ipra-lbl-m` or a non-walking exit trap.
# local
def xa_be_a64_compact_scan(xs, ipra_lbl_m, pro_cnt):
    if (xs is None):
        return al_bool(al_num_eq(pro_cnt, 1))
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        if (al_equal(ins, [sym("sub-i"), 31, 31, 16]) and
            pairp(r1) and
            al_equal(head(r1), [sym("stur-x"), 31, 29, -8])):
            if al_num_eq(pro_cnt, 0):
                return xa_be_a64_compact_scan(tail(r1), ipra_lbl_m, 1)
            else:
                return None
        elif (al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(r1) and
            al_equal(head(r1), [sym("ldp-post"), 29, 30, 31, 2])):
            if al_num_eq(pro_cnt, 1):
                return xa_be_a64_compact_scan(tail(r1), ipra_lbl_m, pro_cnt)
            else:
                return None
        elif (al_equal(ins, [sym("mov-rr"), 29, 31]) or
            al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]) or
            al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2])):
            return xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt)
        elif (al_eq(op, sym("blr")) or al_eq(op, sym("svc"))):
            return None
        elif al_eq(op, sym("bl")):
            tgt = head(tail(ins))
            if (al_truthy(xa_be_a64_compact_exit_trap_p(tgt)) or
                ((not (ipra_lbl_m is None)) and (tgt in ipra_lbl_m))):
                return xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt)
            else:
                return None
        elif al_truthy(xa_be_a64_chk_neg_fp_p(ins)):
            return None
        elif al_truthy((lambda __xar_k: ((
            al_equal(nth(1, ins), 31) or
            (al_equal(nth(2, ins), 31) or (al_equal(nth(1, ins), 29) or al_equal(nth(2, ins), 29)))
        ) if al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("add-i12")) else ((al_equal(nth(2, ins), 31) or al_equal(nth(2, ins), 29)) if al_equal(__xar_k, sym("ldr-x")) or al_equal(__xar_k, sym("ldur-x")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("ldr-w")) or al_equal(__xar_k, sym("ldur-w")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("ldr-h")) or al_equal(__xar_k, sym("ldur-h")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("ldr-b")) or al_equal(__xar_k, sym("ldur-b")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("stur-d")) or al_equal(__xar_k, sym("ldr-s")) or al_equal(__xar_k, sym("ldur-s")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("stur-s")) or al_equal(__xar_k, sym("ldr-q")) or al_equal(__xar_k, sym("ldur-q")) or al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-q")) else ((al_equal(nth(3, ins), 31) or al_equal(nth(3, ins), 29)) if al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("ldp-off")) or al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("ldp-post")) or al_equal(__xar_k, sym("stp-d-off")) or al_equal(__xar_k, sym("ldp-d-off")) or al_equal(__xar_k, sym("stp-q-off")) or al_equal(__xar_k, sym("ldp-q-off")) else ((
            al_equal(nth(1, ins), 31) or
            (al_equal(nth(2, ins), 31) or (al_equal(nth(1, ins), 29) or al_equal(nth(2, ins), 29)))
        ) if al_equal(__xar_k, sym("mov-rr")) else None)))))(op)):
            return None
        else:
            return xa_be_a64_compact_scan(r1, ipra_lbl_m, pro_cnt)

# Strip the validated paired prologue `(sub-i 31 31 16); (stur-x 31 29 -8)` and matching epilogue `(mov-rr 31 29)`
# before `(ldp-post 29 30 31 2)` only after the prologue has matched.
# local
def xa_be_a64_compact_strip_loop(xs, pro_seen, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        r1 = tail(xs)
        if ((not al_truthy(pro_seen)) and
            al_equal(ins, [sym("sub-i"), 31, 31, 16]) and
            pairp(r1) and
            al_equal(head(r1), [sym("stur-x"), 31, 29, -8])):
            return xa_be_a64_compact_strip_loop(tail(r1), True, acc)
        elif (al_truthy(pro_seen) and
            al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(r1) and
            al_equal(head(r1), [sym("ldp-post"), 29, 30, 31, 2])):
            return xa_be_a64_compact_strip_loop(r1, pro_seen, acc)
        else:
            return xa_be_a64_compact_strip_loop(r1, pro_seen, cons(ins, acc))

# Compact empty 16-byte frames in spill-free GC-free `no-tc` + `noguard` leaves: elide the entire `x29`/`x30`
# frame for pure zero-call leaves, or strip the empty 16B slot down to bare `stp/mov x29,sp ... ldp/ret`.
# local
def xa_be_a64_compact_raw_frame(ir, no_tc_p, noguard_p, counted_p, has_fp, ipra_lbl_m):
    ir0 = xa_be_a64_elide_pure_leaf_frame(ir, no_tc_p, noguard_p, counted_p, has_fp)
    if (not al_eq(ir0, ir)):
        return ir0
    elif (al_truthy(no_tc_p) and
        al_truthy(noguard_p) and
        (not al_truthy(counted_p)) and
        (not al_truthy(has_fp)) and
        al_truthy(xa_be_a64_compact_scan(ir, ipra_lbl_m, 0))):
        return xa_be_a64_compact_strip_loop(ir, None, None)
    else:
        return ir

# True when no block in `blks` forwards multi-value returns via tailcall or `h.catch-ret`.
# local
def xa_be_a64_no_mv_fwd_blks_p(blks, i, n):
    if (i >= n):
        return True
    else:
        tm = xa_air_blk_term(xa_air_v_blk_at(blks, i))
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (al_equal(top, "tailcall") or
            al_equal(top, "tailcall.u") or
            al_equal(top, "tailcall.rt") or
            al_equal(top, "tailcall.clo") or
            al_equal(top, "h.catch-ret")):
            return None
        else:
            return xa_be_a64_no_mv_fwd_blks_p(blks, al_wrap((i + 1)), n)

# Narrow `ret` exit-live from `x0..x7` (`536346879`) to `x0` only (`536346625`) for single-return `no-tc` functions.
# local
def xa_be_a64_pp_fix_ret_live(rblks, acc):
    if (rblks is None):
        return reverse(acc)
    else:
        b = head(rblks)
        return xa_be_a64_pp_fix_ret_live(tail(rblks), cons(
            (
                [nth(0, b), nth(1, b), nth(2, b), nth(3, b), nth(4, b), 536346625, nth(6, b)]
                if al_num_eq(nth(5, b), 536346879)
                else b
            ),
            acc
        ))

# Run AArch64 post-peepholes (`val-cse`, `bic-r`, narrow-store `sbfm`/`ubfm`/`movz 0` elision, `subs-i`, `cset+cmp0+csel`,
# `and+cmp0`, CFG bitmask/shift/madd/tbz/retarget extensions, fp reload forwarding, adjacent re-pairing, rotation, and loop base hoist).
# local
def xa_be_a64_post_peep_ex(ir, call_use_m, single_ret_p, raw_mv_p, safe_min, fp_only):
    sp0 = xa_be_a64_peep_split_blks_ex(
        ir,
        0,
        None,
        None,
        None,
        0,
        0,
        477630463,
        477626369,
        call_use_m,
        raw_mv_p,
        None,
        {},
        None
    )
    ladr_p = nth(2, sp0)
    if al_truthy(ladr_p):
        return ir
    else:
        ir0a = xa_be_a64_pp_val_cse(ir)
        ir0 = xa_be_a64_pp_clean_rev_mov(xa_be_a64_pp_fwd_fp_reloads(ir0a, safe_min))
        sp = (
            sp0
            if al_eq(ir0, ir)
            else xa_be_a64_peep_split_blks_ex(
                ir0,
                0,
                None,
                None,
                None,
                0,
                0,
                477630463,
                477626369,
                call_use_m,
                raw_mv_p,
                None,
                {},
                None
            )
        )
        rev_blks0 = nth(0, sp)
        rev_blks = (xa_be_a64_pp_fix_ret_live(rev_blks0, None) if al_truthy(single_ret_p) else rev_blks0)
        lbl_m = nth(1, sp)
        lin_m = xa_be_a64_peep_live_solve(rev_blks, lbl_m, {}, 477626369, call_use_m, 8)
        flag_m = nth(1, xa_be_a64_peep_label_info_ex(ir0, {}, {}, {}, {}, {}))
        ir1 = xa_be_a64_post_peep_loop(ir0, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, None)
        ir2 = xa_be_a64_pp_clean_rev_mov(xa_be_a64_pp_fwd_fp_reloads(ir1, safe_min))
        ir3 = xa_be_a64_pp_fold_dead_fp_st(xa_be_a64_pp_re_pair(ir2, fp_only, safe_min), safe_min)
        ir4 = xa_be_a64_rot_run(ir3)
        sp2 = xa_be_a64_peep_split_blks_ex(
            ir4,
            0,
            None,
            None,
            None,
            0,
            0,
            477630463,
            477626369,
            call_use_m,
            raw_mv_p,
            None,
            {},
            None
        )
        rb2 = (xa_be_a64_pp_fix_ret_live(nth(0, sp2), None) if al_truthy(single_ret_p) else nth(0, sp2))
        lm2 = nth(1, sp2)
        li2 = xa_be_a64_peep_live_solve(rb2, lm2, {}, 477626369, call_use_m, 8)
        ir5 = xa_be_a64_pp_hoist_base_off(ir4, lm2, li2, call_use_m, single_ret_p, raw_mv_p)
        sp3 = (
            sp2
            if al_eq(ir5, ir4)
            else xa_be_a64_peep_split_blks_ex(
                ir5,
                0,
                None,
                None,
                None,
                0,
                0,
                477630463,
                477626369,
                call_use_m,
                raw_mv_p,
                None,
                {},
                None
            )
        )
        lm3 = (lm2 if al_eq(ir5, ir4) else nth(1, sp3))
        li3 = (
            li2
            if al_eq(ir5, ir4)
            else xa_be_a64_peep_live_solve(
                (xa_be_a64_pp_fix_ret_live(nth(0, sp3), None) if al_truthy(single_ret_p) else nth(0, sp3)),
                lm3,
                {},
                477626369,
                call_use_m,
                8
            )
        )
        ir6 = xa_be_a64_pp_hoist_arg_base(ir5, lm3, li3, call_use_m, single_ret_p, raw_mv_p)
        sp4 = (
            sp3
            if al_eq(ir6, ir5)
            else xa_be_a64_peep_split_blks_ex(
                ir6,
                0,
                None,
                None,
                None,
                0,
                0,
                477630463,
                477626369,
                call_use_m,
                raw_mv_p,
                None,
                {},
                None
            )
        )
        lm4 = (lm3 if al_eq(ir6, ir5) else nth(1, sp4))
        li4 = (
            li3
            if al_eq(ir6, ir5)
            else xa_be_a64_peep_live_solve(
                (xa_be_a64_pp_fix_ret_live(nth(0, sp4), None) if al_truthy(single_ret_p) else nth(0, sp4)),
                lm4,
                {},
                477626369,
                call_use_m,
                8
            )
        )
        return xa_be_a64_pp_hoist_seg_base(ir6, lm4, li4, call_use_m, single_ret_p, raw_mv_p)

# Selftest-compatible 4-arg wrapper for `xa-be-a64-post-peep-ex`.
# local
def xa_be_a64_post_peep(ir, call_use_m, single_ret_p, raw_mv_p):
    return xa_be_a64_post_peep_ex(ir, call_use_m, single_ret_p, raw_mv_p, 0, None)

# Recover the ordered vector inputs of one scalarized fused-subtract lane. None of the erased SSA names may escape.
# local
def xa_be_a64_fmls_lane(is_, i, k, ety, dst, off, base_d, uses):
    ia = al_vec_ref(is_, i)
    ib = al_vec_ref(is_, al_wrap((i + 1)))
    ic = al_vec_ref(is_, al_wrap((i + 2)))
    f = al_vec_ref(is_, al_wrap((i + 3)))
    st = al_vec_ref(is_, al_wrap((i + 4)))
    a = xa_be_a64_fmls_extract(ia, k, ety, uses)
    b = xa_be_a64_fmls_extract(ib, k, ety, uses)
    c = xa_be_a64_fmls_extract(ic, k, ety, uses)
    sd = xa_be_a64_fmls_single_dst(f, ety, uses)
    delta = al_wrap((base_d + al_wrap((k * (8 if al_equal(ety, "f64") else 4)))))
    if (al_truthy(a) and
        al_truthy(b) and
        al_truthy(c) and
        al_truthy(sd) and
        al_equal(xa_air_inst_op(f), "l.fmsub") and
        al_equal(xa_air_inst_args(f), [tail(a), tail(b), tail(c)]) and
        al_equal(xa_air_inst_op(st), "l.storex") and
        (xa_air_inst_attrs(st) is None) and
        al_equal(xa_air_inst_args(st), [[sym("imm-type"), ety], dst, off, [sym("imm-i"), 1], [sym("imm-i"), delta], sd])):
        return [head(a), head(b), head(c)]
    else:
        return None

# Match one scalar destination consumed exactly once, so deleting or retyping it cannot affect another use.
# local
def xa_be_a64_fmls_single_dst(ins, ety, uses):
    ds = xa_air_inst_dsts(ins)
    nm = xa_air_v_dst_name(head(ds))
    if (pairp(ds) and
        (tail(ds) is None) and
        al_equal(xa_air_v_dst_type(head(ds)), ety) and
        al_equal(uses.get(nm), 1)):
        return [sym("var"), nm]
    else:
        return None

# Match a lane extraction precisely; using bitcasts or a different lane number is not equivalent.
# local
def xa_be_a64_fmls_extract(ins, k, ety, uses):
    if al_equal(xa_air_inst_op(ins), "v.extract"):
        as_ = xa_air_inst_args(ins)
        v = nth(1, as_)
        d = xa_be_a64_fmls_single_dst(ins, ety, uses)
        if (al_truthy(d) and
            al_eq(xa_air_v_op_tag(v), sym("var")) and
            al_equal(as_, [[sym("imm-type"), ety], v, [sym("imm-i"), k]])):
            return cons(v, d)
        else:
            return None
    else:
        return None

# Require the same ordered inputs, base and offset for all contiguous lane stores.
# local
def xa_be_a64_fmls_lanes_p(is_, i, k, n, ety, dst, off, base_d, uses, args):
    return (
        True
        if al_num_eq(k, n)
        else (
            xa_be_a64_fmls_lanes_p(is_, al_wrap((i + 5)), al_wrap((k + 1)), n, ety, dst, off, base_d, uses, args)
            if al_equal(xa_be_a64_fmls_lane(is_, i, k, ety, dst, off, base_d, uses), args)
            else None
        )
    )

# Keep the portable AIR scalarized. AArch64 can combine exactly 16 bytes into FMLS + STR Q on an Alien vector,
# preserving non-zero folded `l.storex` base displacements (e.g. +11 header offset) via an `l.add` offset op.
# local
def xa_be_a64_fmls_group(is_, i, vt, uses, tid):
    f = al_vec_ref(is_, al_wrap((i + 3)))
    st = al_vec_ref(is_, al_wrap((i + 4)))
    sa = xa_air_inst_args(st)
    ety = xa_air_v_dst_type(head(xa_air_inst_dsts(f)))
    n = (2 if al_equal(ety, "f64") else (4 if al_equal(ety, "f32") else 0))
    ty = [sym("vec"), ety, n]
    has_st = (
        al_equal(xa_air_inst_op(st), "l.storex") and
        (al_bool(al_num_eq(xa_list_len(sa), 6)) and al_eq(xa_air_v_op_tag(nth(4, sa)), sym("imm-i")))
    )
    dst = (nth(1, sa) if al_truthy(has_st) else None)
    off = (nth(2, sa) if al_truthy(has_st) else None)
    base_d = (xa_air_v_op_arg1(nth(4, sa)) if al_truthy(has_st) else -1)
    as_ = (
        xa_be_a64_fmls_lane(is_, i, 0, ety, dst, off, base_d, uses)
        if (al_truthy(has_st) and
            numberp(base_d) and
            (not f64p(base_d)) and
            al_truthy(xa_air_l_fixnum_fits(base_d)) and
            (base_d >= 0) and
            (base_d <= 4095) and
            (n > 0) and
            (al_wrap((i + al_wrap((n * 5)))) <= al_len(is_)) and
            al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(dst, vt), "val")) and
            al_truthy(xa_air_v_type_is_p(xa_air_v_op_type(off, vt), "i64")))
        else None
    )
    if (al_truthy(as_) and
        al_truthy(xa_air_type_eq_p(xa_air_v_op_type(nth(0, as_), vt), ty)) and
        al_truthy(xa_air_type_eq_p(xa_air_v_op_type(nth(1, as_), vt), ty)) and
        al_truthy(xa_air_type_eq_p(xa_air_v_op_type(nth(2, as_), vt), ty)) and
        al_truthy(xa_be_a64_fmls_lanes_p(is_, al_wrap((i + 5)), 1, n, ety, dst, off, base_d, uses, as_))):
        nm = xa_air_v_dst_name(head(xa_air_inst_dsts(f)))
        op = xa_air_mk_inst([[nm, ty]], "v.a64.fmls", as_, None, xa_air_inst_src(f), None)
        if al_num_eq(base_d, 0):
            ss = xa_air_mk_inst(
                None,
                "v.store",
                [[sym("imm-type"), ty], dst, off, [sym("var"), nm]],
                None,
                None,
                None
            )
            return cons(tid, [al_wrap((n * 5)), op, ss])
        elif al_eq(xa_air_v_op_tag(off), sym("imm-i")):
            ss = xa_air_mk_inst(
                None,
                "v.store",
                [[sym("imm-type"), ty], dst, [sym("imm-i"), (xa_air_v_op_arg1(off) + base_d)], [sym("var"), nm]],
                None,
                None,
                None
            )
            return cons(tid, [al_wrap((n * 5)), op, ss])
        else:
            fr = xa_air_opt_fresh_var("_a64_fmls_off_", tid, vt)
            onm = head(fr)
            oa = xa_air_mk_inst([[onm, "i64"]], "l.add", [off, [sym("imm-i"), base_d]], None, None, None)
            ss = xa_air_mk_inst(
                None,
                "v.store",
                [[sym("imm-type"), ty], dst, [sym("var"), onm], [sym("var"), nm]],
                None,
                None,
                None
            )
            return cons(tail(fr), [al_wrap((n * 5)), oa, op, ss])
    else:
        return None

# Cheap prefilter for the first lane; exact validation happens before the backend changes any instruction.
# local
def xa_be_a64_fmls_candidate_p(is_, i):
    return (
        al_bool((al_wrap((i + 10)) <= al_len(is_))) and
        (
            al_equal(xa_air_inst_op(al_vec_ref(is_, i)), "v.extract") and
            al_equal(xa_air_inst_op(al_vec_ref(is_, al_wrap((i + 3)))), "l.fmsub")
        )
    )

# Rebuild only changed blocks, and compute function-wide use counts lazily on the first candidate.
# local
def xa_be_a64_fmls_walk(bs, b, i, vt, uses, tid, changed):
    if al_num_eq(b, al_len(bs)):
        if al_truthy(changed):
            return bs
        else:
            return None
    else:
        blk = al_vec_ref(bs, b)
        is_ = xa_air_blk_insts(blk)
        if al_num_eq(i, al_len(is_)):
            return xa_be_a64_fmls_walk(bs, al_wrap((b + 1)), 0, vt, uses, tid, changed)
        elif (not al_truthy(xa_be_a64_fmls_candidate_p(is_, i))):
            return xa_be_a64_fmls_walk(bs, b, al_wrap((i + 1)), vt, uses, tid, changed)
        else:
            um = (uses if al_truthy(uses) else xa_air_opt_count_uses_blks(bs, 0, al_len(bs), {}))
            gr = xa_be_a64_fmls_group(is_, i, vt, um, tid)
            if (gr is None):
                return xa_be_a64_fmls_walk(bs, b, al_wrap((i + 1)), vt, um, tid, changed)
            else:
                r = tail(gr)
                out = xa_be_a64_fmls_replace(is_, i, r)
                bb = xa_air_mk_blk(
                    b,
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    out,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
                return xa_be_a64_fmls_walk(vec_set(bs, b, bb), b, al_wrap((i + xa_list_len(tail(r)))), vt, um, head(gr), True)

# Replace the verified run and retain the surrounding instruction order.
# local
def xa_be_a64_fmls_replace(is_, i, r):
    return xa_air_list_to_vec(
        xa_rev_prepend(
            xa_air_opt_vec_to_rev_list(is_, 0, i, None),
            xa_append_fast(
                tail(r),
                reverse(xa_air_opt_vec_to_rev_list(is_, al_wrap((i + head(r))), al_len(is_), None))
            )
        )
    )

# Run the combine before allocation so all three packed inputs and any spilled result get correct live ranges.
# local
def xa_be_a64_fmls_combine(fn):
    bs = xa_air_fn_blocks(fn)
    out = xa_be_a64_fmls_walk(bs, 0, 0, xa_air_fn_valtbl(fn), None, 0, None)
    if al_truthy(out):
        return xa_air_opt_rebuild_fn_bi(fn, out, xa_air_fn_blkidx(fn))
    else:
        return fn

# MIR build plus allocation `(air-fn mir-res ra-res)` with optional NHR non-safepoint map and AArch64 IPRA leaf clobbers,
# after every dual-width `lv-avx2` arm is legalized into paired 2x128-bit NEON ops (xa-be-a64-neon-w256-fn, falling back
# to xa-air-opt-lv-avx2-strip-fn on unsupported shapes) and the GC-root rule R1 product tag legalization (xa-air-l-r1w-fn).
def xa_be_a64_ra_remat_nhr_ipra(air_fn00, fast_ra_p, check_p, target, fn_lbl_map, nhr_m, ipra_m, csp_on):
    air_fn0 = xa_be_a64_neon_f32_quiet_fn(xa_be_a64_fmls_combine(xa_air_l_r1w_fn(xa_be_a64_neon_w256_fn(air_fn00))))
    air_fn = (air_fn0 if al_truthy(fast_ra_p) else xa_air_ra_remat_presplit(air_fn0, target))
    mir0 = xa_be_a64_ipra_apply(xa_be_a64_build_mir_with_scan_nhr_csp(air_fn, target, fn_lbl_map, nhr_m, csp_on), air_fn, ipra_m)
    ra0 = (
        xa_air_ra_allocate_fast_opts(nth(0, mir0), target, check_p)
        if al_truthy(fast_ra_p)
        else xa_air_ra_allocate_opts(nth(0, mir0), target, check_p)
    )
    fn1 = (None if al_truthy(fast_ra_p) else xa_air_ra_remat_fn(air_fn, nth(0, mir0), ra0, target))
    if (fn1 is None):
        return [air_fn, mir0, ra0]
    else:
        mir1 = xa_be_a64_ipra_apply(xa_be_a64_build_mir_with_scan_nhr_csp(fn1, target, fn_lbl_map, nhr_m, csp_on), fn1, ipra_m)
        ra1 = xa_air_ra_allocate_opts(nth(0, mir1), target, check_p)
        if al_truthy(xa_air_ra_remat_better_p(ra0, ra1)):
            return [fn1, mir1, ra1]
        else:
            return [air_fn, mir0, ra0]

# `xa-be-a64-ra-remat` lowering direct calls to members of the NHR callee map `nhr-m` as non-safepoint calls.
def xa_be_a64_ra_remat_nhr(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, nhr_m):
    return xa_be_a64_ra_remat_nhr_ipra(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, nhr_m, None, True)

# MIR build plus allocation `(air-fn mir-res ra-res)` with optional AArch64 IPRA narrowed leaf call clobbers.
def xa_be_a64_ra_remat_ipra(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, ipra_m):
    return xa_be_a64_ra_remat_nhr_ipra(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, None, ipra_m, True)

# MIR build plus allocation `(air-fn mir-res ra-res)`: small constants live across a safepoint are first cloned at
# their uses (xa-air-ra-remat-presplit); if the allocator still spills one, the function is re-lowered once with the
# spilled constants rematerialized (xa-air-ra-remat-fn) when that keeps the frame no larger. The O(N) fast
# allocator does neither.
def xa_be_a64_ra_remat(air_fn0, fast_ra_p, check_p, target, fn_lbl_map):
    return xa_be_a64_ra_remat_ipra(air_fn0, fast_ra_p, check_p, target, fn_lbl_map, None)

# True when every RA remat fixture source rematerializes through both real backend MIR builders with a smaller frame.
def xa_be_a64_remat_st_loop(srcs, tx, ta):
    if (srcs is None):
        return True
    else:
        f = tail(xa_air_parse_func(head(xa_std_parse_lisp(head(srcs)))))
        if (al_truthy(xa_air_ra_bs_remat_ok_p(
                f,
                xa_be_x64_build_mir(f, tx),
                xa_be_x64_ra_remat(f, None, True, tx, None),
                tx
            )) and
            al_truthy(xa_air_ra_bs_remat_ok_p(
                f,
                xa_be_a64_build_mir_with_scan(f, ta, None),
                xa_be_a64_ra_remat(f, None, True, ta, None),
                ta
            ))):
            return xa_be_a64_remat_st_loop(tail(srcs), tx, ta)
        else:
            return None

# Backend-level remat gate (`--call xa-be-a64-remat-selftest`): `(t "remat" 2)` when both fixtures pass on both targets.
def xa_be_a64_remat_selftest():
    srcs = [xa_air_ra_bs_remat_src(), xa_air_ra_bs_remat_src2()]
    return [
        xa_be_a64_remat_st_loop(srcs, xa_air_ra_target_x64(), xa_air_ra_target_a64()),
        "remat",
        xa_list_len(srcs)
    ]

# `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` and optional module IPRA state `ipra`.
def xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nhr, ipra):
    fattrs = xa_air_fn_attrs(air_l_fn0)
    if al_truthy(xa_air_v_has_attr_p(fattrs, "a64-aead-hw")):
        fname = xa_air_fn_name(air_l_fn0)
        return xa_air_ok([xa_a64_aead_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map)), cmod, [0, 0, 0, sym("fast")]])
    elif al_truthy(xa_air_v_has_attr_p(fattrs, "a64-media-hw")):
        fname = xa_air_fn_name(air_l_fn0)
        return xa_air_ok([xa_a64_media_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map)), cmod, [0, 0, 0, sym("fast")]])
    elif (al_truthy(xa_air_v_has_attr_p(fattrs, "hw-sha1")) and
        al_truthy(xa_air_v_has_attr_p(fattrs, "noguard")) and
        al_equal(xa_air_fn_name(air_l_fn0), "rt_sha1_blocks_shani")):
        return xa_air_ok(
            [
                xa_a64_sha1_hw_ir(xa_be_a64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map)),
                cmod,
                [0, 0, 0, sym("fast")]
            ]
        )
    else:
        return xa_be_a64_compile_air_fn_sv_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nhr, ipra, None)

# Dump-evidence compile of one AIR-L function (checked, no IPRA): the payload of xa-be-a64-compile-fn-with-tgt-sv-nhr
# extended with the entry's ` (ev 1 ...)` text bound to the compiled AIR-L function (xa-be-a64-csp-bind-ev) and that
# function itself, which the dump prints as its AIR-L.
def xa_be_a64_compile_fn_ev(air_l_fn0, fn_lbl_map, data_map, cmod, target, sv_m, nhr):
    fattrs = xa_air_fn_attrs(air_l_fn0)
    if al_truthy(xa_air_v_has_attr_p(fattrs, "a64-aead-hw")):
        fname = xa_air_fn_name(air_l_fn0)
        ir = xa_a64_aead_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map))
        return xa_air_ok([ir, cmod, [0, 0, 0, sym("fast")], xa_be_a64_mir_dump_ev(air_l_fn0, ir), air_l_fn0])
    elif al_truthy(xa_air_v_has_attr_p(fattrs, "a64-media-hw")):
        fname = xa_air_fn_name(air_l_fn0)
        ir = xa_a64_media_leaf_ir(fname, xa_be_a64_fn_lbl(fname, fn_lbl_map))
        return xa_air_ok([ir, cmod, [0, 0, 0, sym("fast")], xa_be_a64_mir_dump_ev(air_l_fn0, ir), air_l_fn0])
    elif (al_truthy(xa_air_v_has_attr_p(fattrs, "hw-sha1")) and
        al_truthy(xa_air_v_has_attr_p(fattrs, "noguard")) and
        al_equal(xa_air_fn_name(air_l_fn0), "rt_sha1_blocks_shani")):
        ir = xa_a64_sha1_hw_ir(xa_be_a64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map))
        return xa_air_ok([ir, cmod, [0, 0, 0, sym("fast")], xa_be_a64_mir_dump_ev(air_l_fn0, ir), air_l_fn0])
    else:
        return xa_be_a64_compile_air_fn_sv_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, None, True, target, sv_m, nhr, None, True)

# `xa-be-a64-compile-fn-with-tgt-sv` with no-heap-regs facts `nhr` (nil, `'local`, or a module NHR map).
def xa_be_a64_compile_fn_with_tgt_sv_nhr(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nhr):
    return xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nhr, None)

# Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target, optional `sv-m`, and optional IPRA state.
def xa_be_a64_compile_fn_with_tgt_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, ipra):
    return xa_be_a64_compile_fn_with_tgt_sv_nhr_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, None, ipra)

# Compile one AIR-L function body to peephole-optimized AArch64 IR with resolved NHR call facts `nhr` and optional IPRA state.
# local
def xa_be_a64_compile_air_fn_sv_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nhr, ipra, ev_p):
    air_l_fn0b = (air_l_fn0 if al_truthy(fast_ra_p) else xa_be_a64_hoist_loop_consts(air_l_fn0))
    ipra_m = (None if (ipra is None) else ipra[1])
    ipra_lbl_m = (None if (ipra is None) else ipra[2])
    rm = xa_be_a64_ra_remat_nhr_ipra(air_l_fn0b, fast_ra_p, check_p, target, fn_lbl_map, xa_be_a64_nhr_resolve(nhr, air_l_fn0b, cmod, fast_ra_p), ipra_m, xa_be_a64_csp_mode_ok_p(cmod, fast_ra_p, fn_lbl_map))
    air_l_fn = nth(0, rm)
    mir_res = nth(1, rm)
    mfn = nth(0, mir_res)
    vmap = nth(1, mir_res)
    bmap = nth(3, mir_res)
    clo_self_vids = nth(4, mir_res)
    fscan = nth(5, mir_res)
    call_use_m = xa_be_a64_ipra_patch_cuse(nth(6, mir_res), ipra_lbl_m)
    ra_res = nth(2, rm)
    ra_chk = (xa_air_ra_check_result(mfn, target, ra_res) if al_truthy(check_p) else [True, None])
    if (nth(0, ra_chk) is None):
        return xa_air_err(("Post-RA check failed in " + (xa_air_fn_name(air_l_fn) + (": " + xa_be_a64_join_errs(nth(1, ra_chk))))))
    else:
        fname = xa_air_fn_name(air_l_fn)
        noguard_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "noguard")
        blks = xa_air_fn_blocks(air_l_fn)
        nblks = xa_air_v_nblks(blks)
        bl_res = xa_be_a64_reserve_blk_lbls(nblks, cmod)
        blk_lbl_map = head(bl_res)
        cmod1 = tail(bl_res)
        loc_map = al_or(xa_air_ra_res_loc_vec(ra_res), lambda: xa_air_ra_res_loc_map(ra_res))
        n_vregs = al_len(xa_air_ra_mfn_vregs(mfn))
        use_cnt_m = cons(vmap, xa_be_a64_count_fn_uses_v(blks, nblks, vmap, n_vregs))
        has_sw = nth(2, fscan)
        has_fp = nth(3, fscan)
        bjoin_m0 = xa_be_a64_build_bool_joins(blks, 0, nblks, use_cnt_m, {})
        bjoin_m = (None if al_num_eq(al_len(bjoin_m0), 0) else bjoin_m0)
        emit_ord0 = xa_be_a64_partition_cold_order_ex(xa_air_ra_res_order(ra_res), blks, bjoin_m, None, None)
        emit_ord = head(xa_air_opt_loop_layout(emit_ord0, blks, bmap, None, None))
        leaf_plan = xa_be_leaf_c_abi_plan(data_map)
        leaf_cabi_p = al_bool((not (leaf_plan is None)))
        fr0 = xa_be_a64_build_frame_with_scan(air_l_fn, mfn, ra_res, nth(2, mir_res), fscan, leaf_cabi_p)
        em0r = xa_be_a64_emit_fn_body_ex(air_l_fn, ra_res, loc_map, vmap, fr0, target, clo_self_vids, fn_lbl_map, data_map, blk_lbl_map, bmap, use_cnt_m, bjoin_m, emit_ord, has_sw, cmod1, ev_p)
        em0 = xa_be_a64_ev_strip_em(ev_p, em0r)
        need_retry = (xa_be_a64_ir_uses_neg_fp_p(head(em0)) if al_truthy(xa_be_a64_fr_frameless_p(fr0)) else None)
        fr = (
            xa_be_a64_build_frame_with_scan(air_l_fn, mfn, ra_res, nth(2, mir_res), fscan, True)
            if al_truthy(need_retry)
            else fr0
        )
        emr = (
            xa_be_a64_emit_fn_body_ex(air_l_fn, ra_res, loc_map, vmap, fr, target, clo_self_vids, fn_lbl_map, data_map, blk_lbl_map, bmap, use_cnt_m, bjoin_m, emit_ord, has_sw, cmod1, ev_p)
            if al_truthy(need_retry)
            else em0r
        )
        em = (xa_be_a64_ev_strip_em(ev_p, emr) if al_truthy(need_retry) else em0)
        safe_slot_min = (0 if al_truthy(has_fp) else (xa_be_a64_fr_tmp3(fr) if (xa_be_a64_fr_alloca_base(fr) < 0) else -1000000000))
        isr_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "isr")
        raw_mv_p = xa_air_int_fn_raw_mv_p(air_l_fn)
        bp_lbls = xa_be_a64_bp_lbl_map(blks, 0, nblks, blk_lbl_map, {})
        ir_pre = (head(em) if al_truthy(isr_p) else xa_be_a64_peep_pre(head(em)))
        ir_peep = (
            ir_pre
            if al_truthy(isr_p)
            else xa_be_a64_peephole_core_sv_bp(ir_pre, safe_slot_min, has_sw, call_use_m, sv_m, raw_mv_p, bp_lbls)
        )
        ir_tco = (
            ir_peep
            if (al_truthy(isr_p) or al_truthy(raw_mv_p) or al_truthy(leaf_cabi_p))
            else xa_be_a64_peep_sibling_tco(ir_peep, fr, has_fp, sv_m)
        )
        ir_rcs = (
            ir_tco
            if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
            else xa_be_a64_remap_callee_saved_ex(ir_tco, fr, clo_self_vids, has_fp, call_use_m, raw_mv_p)
        )
        ir_dss = (ir_rcs if al_truthy(isr_p) else xa_be_a64_dead_slot_stores(ir_rcs, fr, safe_slot_min, has_fp))
        ir_trim = xa_be_a64_trim_frame(ir_dss, fr)
        ir_ccsw = (
            ir_trim
            if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
            else xa_be_a64_cold_call_sw_ex(ir_trim, fr, clo_self_vids, has_fp, call_use_m, raw_mv_p, tail(em))
        )
        sw_res = (
            cons(ir_ccsw, tail(em))
            if (al_truthy(isr_p) or
                al_truthy(leaf_cabi_p) or
                (al_truthy(raw_mv_p) and
                    al_truthy(xa_be_a64_ir_has_exact_op_p(ir_ccsw, [sym("str-x"), 31, 28, 224]))))
            else xa_be_a64_shrink_wrap(ir_ccsw, fr, noguard_p, has_fp, tail(em))
        )
        ir_scm = (head(sw_res) if al_truthy(isr_p) else xa_be_a64_peep_sink_cold_mov(head(sw_res)))
        ir_thr = xa_be_a64_peep_thread_jmps_late(ir_scm, bp_lbls)
        has_vol = xa_be_a64_fn_has_vol_p(blks, 0, nblks)
        ir_post = (ir_thr if al_truthy(isr_p) else xa_be_a64_peep_post(ir_thr))
        ir_pair = (
            ir_post
            if al_truthy(leaf_cabi_p)
            else xa_be_a64_peep_pair_ldst_bp(ir_post, (has_vol if al_truthy(has_vol) else isr_p), bp_lbls)
        )
        ir_relo = (ir_pair if al_truthy(isr_p) else xa_be_a64_peep_final_reloads(ir_pair, safe_slot_min, None))
        no_tc_p = xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn), "no-tc")
        single_ret_p = (
            (
                (
                    xa_be_a64_no_mv_fwd_blks_p(blks, 0, nblks)
                    if (xa_list_len(xa_air_fn_rets(air_l_fn)) <= 1)
                    else None
                )
                if (not al_truthy(raw_mv_p))
                else None
            )
            if al_truthy(no_tc_p)
            else None
        )
        ir_pp = (
            ir_relo
            if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
            else xa_be_a64_strip_sv_nomv(
                xa_be_a64_post_peep_ex(ir_relo, call_use_m, single_ret_p, raw_mv_p, safe_slot_min, (has_vol if al_truthy(has_vol) else isr_p)),
                air_l_fn
            )
        )
        new_cmod = tail(sw_res)
        n_gc_slots = xa_be_a64_fr_n_tot(fr)
        tot_bytes = xa_be_a64_fr_tot_below(fr)
        ir_list = (
            ir_pp
            if (al_truthy(isr_p) or al_truthy(leaf_cabi_p))
            else xa_be_a64_compact_raw_frame(ir_pp, no_tc_p, noguard_p, xa_be_a64_fr_counted_p(fr), has_fp, ipra_lbl_m)
        )
        min_guard = (0 if al_truthy(xa_be_a64_fr_frameless_p(fr)) else al_wrap((tot_bytes + 16)))
        chk = (
            xa_be_a64_check_ir_full(ir_list, xa_be_a64_fr_counted_p(fr), n_gc_slots, noguard_p, min_guard)
            if al_truthy(check_p)
            else cons(True, None)
        )
        dfin = xa_dws_a64_finish_fn(
            ir_list,
            tail(em),
            xa_be_a64_fn_lbl(fname, fn_lbl_map),
            air_l_fn,
            loc_map,
            vmap,
            fr,
            al_bool((not al_eq(ir_rcs, ir_tco))),
            al_bool((not al_eq(ir_list, ir_pp))),
            new_cmod,
            ev_p
        )
        if (head(chk) is None):
            return xa_air_err(("Post-emission A64 IR check failed in " + (fname + (": " + xa_be_a64_join_errs(tail(chk))))))
        else:
            return xa_air_ok(
                xa_be_a64_ev_payload(
                    ev_p,
                    head(dfin),
                    tail(dfin),
                    [
                        n_vregs,
                        n_gc_slots,
                        tot_bytes,
                        xa_air_ra_res_mode(ra_res),
                        (
                            xa_be_a64_leaf_param_homes(air_l_fn, leaf_plan, loc_map, vmap, fr)
                            if al_truthy(leaf_cabi_p)
                            else None
                        )
                    ],
                    [
                        air_l_fn,
                        mfn,
                        ra_res,
                        emit_ord,
                        fn_lbl_map,
                        head(emr),
                        head(em),
                        vmap,
                        loc_map,
                        blk_lbl_map,
                        xa_be_a64_own_chain(
                            ev_p,
                            (
                                tail(xa_be_a64_ev_split(head(emr), -1, -1, None, None, None, None))
                                if al_truthy(ev_p)
                                else None
                            ),
                            [
                                head(em),
                                ir_pre,
                                ir_peep,
                                ir_tco,
                                ir_rcs,
                                ir_dss,
                                ir_trim,
                                ir_ccsw,
                                head(sw_res),
                                ir_scm,
                                ir_thr,
                                ir_post,
                                ir_pair,
                                ir_relo,
                                ir_pp,
                                ir_list
                            ]
                        ),
                        None,
                        fr
                    ]
                )
            )

# Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target and optional `sv-m`.
def xa_be_a64_compile_fn_with_tgt_sv(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m):
    return xa_be_a64_compile_fn_with_tgt_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, None)

# Compile one AIR-L function to peephole-optimized AArch64 IR using a prebuilt RA target: MIR build,
# full or fast RA, optimistic frameless emission with automatic framed retry, and optional IR check.
def xa_be_a64_compile_fn_with_tgt(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target):
    return xa_be_a64_compile_fn_with_tgt_sv(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None)

# Compile one AIR-L function to peephole-optimized AArch64 IR using a fresh AArch64 RA target.
def xa_be_a64_compile_fn_opts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p):
    return xa_be_a64_compile_fn_with_tgt(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_a64())

# Compile one AIR-L function to AArch64 IR with post-RA and post-emission checks enabled.
def xa_be_a64_compile_fn(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p):
    return xa_be_a64_compile_fn_opts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, True)

# Build a lookup map from AIR module `(data name kind payload)` declarations.
def xa_be_a64_build_data_map_loop(entries, dm):
    if (entries is None):
        return dm
    else:
        d = head(entries)
        return xa_be_a64_build_data_map_loop(tail(entries), map_put(dm, str(nth(0, d)), [str(nth(1, d)), nth(2, d)]))

# Compile a list of AIR-L functions sequentially with a hoisted RA target and optional module IPRA while threading `cmod`.
# local
def xa_be_a64_compile_mod_loop_ipra(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, ipra, acc):
    if (funcs is None):
        return xa_air_ok([reverse(acc), cmod])
    else:
        fn = head(funcs)
        res = xa_be_a64_compile_fn_with_tgt_ipra(fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None, ipra)
        if al_truthy(xa_air_err_p(res)):
            return res
        else:
            payload = tail(res)
            fn_ir = nth(0, payload)
            cmod1 = nth(1, payload)
            ipra1 = xa_be_a64_ipra_record(ipra, fn, fn_ir)
            return xa_be_a64_compile_mod_loop_ipra(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, target, ipra1, cons(xa_be_a64_ipra_align(fn_ir, fn, ipra), acc))

# Compile a list of AIR-L functions sequentially with a hoisted RA target while threading `cmod`.
def xa_be_a64_compile_mod_loop_with_tgt(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, acc):
    return xa_be_a64_compile_mod_loop_ipra(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, xa_be_a64_ipra_init(funcs), acc)

# Compile a list of AIR-L functions sequentially while hoisting the AArch64 RA target once.
def xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, acc):
    return xa_be_a64_compile_mod_loop_with_tgt(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_a64(), acc)

# Compile a module's functions sequentially with post-RA and post-emission checks enabled.
def xa_be_a64_compile_mod_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, acc):
    return xa_be_a64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, True, acc)

# Fork a clean per-worker `cmod` with a disjoint label-id base and empty local intern logs for parallel compilation.
def xa_be_a64_cmod_chunk_init(mod, base_id):
    v = tail(tail(tail(mod)))
    nv = map_put(map_put(map_put(map_put(map_put(map_put(map_put(v, 5, None), 7, None), 9, None), 11, None), 12, None), 13, None), 23, xa_dws_dbg_worker(al_at(v, 23), base_id))
    return cons(None, cons(None, cons(base_id, nv)))

# Write merged symbol/string/bigint/quote/data intern tables and advanced id counter back into `cmod`.
def xa_be_a64_cmod_merge_final(mod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data):
    v = tail(tail(tail(mod)))
    v1 = map_put(map_put(map_put(map_put(v, 6, syms), 7, symord), 8, strs), 9, strord)
    v2 = map_put(map_put(map_put(map_put(v1, 10, bigs), 11, bigord), 12, quos), 13, data)
    return cons(None, cons(None, cons(new_id, map_put(v2, 5, None))))

# Split the first `k` items off a work list to partition functions across parallel compiler workers.
def xa_be_a64_par_take_drop(xs, k, acc):
    if ((k <= 0) or (xs is None)):
        return cons(reverse(acc), xs)
    else:
        return xa_be_a64_par_take_drop(tail(xs), (k - 1), cons(head(xs), acc))

# Merge a worker's newly interned symbol, string, or bigint entries into the master lookup map.
def xa_be_a64_par_merge_intern(ord, tbl):
    if (ord is None):
        return tbl
    else:
        it = head(ord)
        t0 = ({} if (tbl is None) else tbl)
        if (not (tail(it) in t0)):
            return xa_be_a64_par_merge_intern(tail(ord), map_put(t0, tail(it), head(it)))
        else:
            return xa_be_a64_par_merge_intern(tail(ord), t0)

# Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges and optional `sv-m`.
def xa_be_a64_par_split_tasks_sv(funcs, k, nworkers, q, r, id0, id_step, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, sv_m, acc):
    if (k >= nworkers):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ck = (q + (1 if (k < r) else 0))
        pr = xa_be_a64_par_take_drop(funcs, ck, None)
        task = [(id0 + ((k + 1) * id_step)), head(pr), cmod, fn_lbl_map, data_map, fast_ra_p, check_p, sv_m]
        return xa_be_a64_par_split_tasks_sv(tail(pr), (k + 1), nworkers, q, r, id0, id_step, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, sv_m, cons(task, acc))

# Partition a function list into `nworkers` balanced worker tasks with disjoint `cmod` id ranges.
def xa_be_a64_par_split_tasks(funcs, k, nworkers, q, r, id0, id_step, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, acc):
    return xa_be_a64_par_split_tasks_sv(funcs, k, nworkers, q, r, id0, id_step, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, None, acc)

# Worker entry point compiling one chunk of AIR-L functions to AArch64 IR lists.
def xa_be_a64_par_compile_chunk(task):
    base_id = nth(0, task)
    chunk_funcs = nth(1, task)
    cmod = nth(2, task)
    fn_lbl_map = nth(3, task)
    data_map = nth(4, task)
    fast_ra_p = nth(5, task)
    check_p = nth(6, task)
    m0 = xa_be_a64_cmod_chunk_init(cmod, base_id)
    return xa_be_a64_compile_mod_loop_opts(chunk_funcs, fn_lbl_map, data_map, m0, fast_ra_p, check_p, None)

# Merge parallel worker IR lists and intern tables back into deterministic order.
def xa_be_a64_par_merge_res(res_vec, idx, nchunks, cmod, new_id, irs_rev, syms, symord, strs, strord, bigs, bigord, quos, data):
    if (idx >= nchunks):
        return xa_air_ok(
            [
                reverse(irs_rev),
                xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data)
            ]
        )
    else:
        cr = al_at(res_vec, idx)
        if al_truthy(xa_air_err_p(cr)):
            return cr
        else:
            pl = tail(cr)
            cirs = nth(0, pl)
            cm = nth(1, pl)
            csymord = xa_cmod_xcmsymord(cm)
            cstrord = xa_cmod_xcmstrord(cm)
            cbigord = xa_cmod_xcmbigord(cm)
            cquos = xa_cmod_xcmquos(cm)
            cdata = xa_cmod_xcmdata(cm)
            return xa_be_a64_par_merge_res(res_vec, al_wrap((idx + 1)), nchunks, xa_dws_merge_dbg_cm(cmod, cm), new_id, xa_rev_prepend(cirs, irs_rev), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(cquos, quos), xa_append_fast(cdata, data))

# True when `iv[j, lim)` reaches `(lbl tgt)` after at least one non-label instruction (`seen`).
def xa_be_a64_ev_has_body_lbl_p(iv, j, lim, tgt, seen):
    if (j >= lim):
        return None
    elif al_eq(head(al_at(iv, j)), sym("lbl")):
        if al_equal(nth(1, al_at(iv, j)), tgt):
            return seen
        else:
            return xa_be_a64_ev_has_body_lbl_p(iv, al_wrap((j + 1)), lim, tgt, seen)
    else:
        return xa_be_a64_ev_has_body_lbl_p(iv, al_wrap((j + 1)), lim, tgt, True)

# Scan straight-line shrink-wrap prologue/restore instructions from `j` to `lim` for `(b blbl) (lbl lh) ... (lbl blbl)`.
def xa_be_a64_ev_sw_join_scan(iv, j, lim, n):
    if (j >= lim):
        return None
    else:
        ins = al_at(iv, j)
        op = head(ins)
        if al_eq(op, sym("b")):
            return (
                (
                    xa_be_a64_ev_has_body_lbl_p(iv, al_wrap((j + 2)), (al_wrap((j + 256)) if (al_wrap((j + 256)) < n) else n), nth(1, ins), None)
                    if al_eq(head(al_at(iv, al_wrap((j + 1)))), sym("lbl"))
                    else None
                )
                if (al_wrap((j + 1)) < n)
                else None
            )
        elif (al_truthy(member(op, [sym("bl"), sym("blr"), sym("brk"), sym("ret"), sym("lbl")])) or
            al_truthy(xa_be_a64_ev_br_p(ins))):
            return None
        else:
            return xa_be_a64_ev_sw_join_scan(iv, al_wrap((j + 1)), lim, n)

# True when frame push at `p` opens a `join-lbl` shrink-wrap prologue (`pfx-rw + pro + restores + (b blbl) + join-orig + (lbl blbl)`).
def xa_be_a64_ev_sw_join_p(iv, p, n):
    return (
        (
            xa_be_a64_ev_sw_join_scan(iv, al_wrap((p + 1)), (al_wrap((p + 100)) if (al_wrap((p + 100)) < n) else n), n)
            if (not al_truthy(xa_be_a64_ev_stub_after_p(iv, al_wrap((p + 1)), n)))
            else None
        )
        if (p > 4)
        else None
    )

# Tail-recursive scan for the last non-move register write in duplicate run `v[s, hi)`, falling back to `fb`.
def xa_be_a64_ev_last_dup_loop(v, s, hi, fb):
    j = xa_be_a64_ev_last_nonaddr(v, s, hi)
    if (j < 0):
        return fb
    elif al_truthy(member(head(al_at(v, j)), [sym("mov-rr"), sym("fmov-dd")])):
        return xa_be_a64_ev_last_dup_loop(v, s, j, (j if (fb < 0) else fb))
    else:
        return j

# Collect the set of hot `main` block IDs present in owner vector `ov[j, n)`.
def xa_be_a64_ev_hot_blks(ov, j, n, m):
    if (j >= n):
        return m
    else:
        k = xa_be_a64_ev_pos_key(al_at(ov, j))
        return xa_be_a64_ev_hot_blks(ov, al_wrap((j + 1)), n, (map_put(m, head(k), True) if pairp(k) else m))

