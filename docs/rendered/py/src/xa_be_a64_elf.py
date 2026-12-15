# [Alien pure view (python) | 135 fns, 0 structs | 0 effectful]
from __future__ import annotations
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Read a block's 29-bit live-in mask from either a dense `i64-vec` or sparse map (`0` when unset/oob).
# local
def xa_be_a64_peep_lin_ref(lin_tbl, bid):
    if mapp(lin_tbl):
        v = lin_tbl.get(bid)
        if (v is None):
            return 0
        else:
            return v
    elif ((bid >= 0) and (bid < al_len(lin_tbl))):
        v = al_vec_ref(lin_tbl, bid)
        if (v < 0):
            return 0
        else:
            return v
    else:
        return 0

# Compute the 29-bit `live-out` mask of a block from its successor labels, fallthrough, `trap-live`, `call-use-m`, and `live-in` table.
def xa_be_a64_peep_blk_live_out(succ_lbls, exit_live, ft_p, next_bid, lbl_m, lin_m, trap_live, call_use_m):
    m0 = ((exit_live | xa_be_a64_peep_lin_ref(lin_m, next_bid)) if al_truthy(ft_p) else exit_live)
    if (succ_lbls is None):
        return m0
    else:
        l = head(succ_lbls)
        tbid = lbl_m.get(l)
        if (not (tbid is None)):
            return (m0 | xa_be_a64_peep_lin_ref(lin_m, tbid))
        elif al_truthy(xa_be_a64_peep_noreturn_trap_p(l)):
            return (m0 | trap_live)
        elif ((not (call_use_m is None)) and (l in call_use_m)):
            v = call_use_m.get(l)
            return (m0 | (536346624 | (head(v) if pairp(v) else v)))
        else:
            return 536870911

# Populate `lin-m` with conservative `ALL29` for every block when fixed-point iteration hits its cap.
def xa_be_a64_peep_live_all29(rev_blks, lin_m):
    if (rev_blks is None):
        return lin_m
    else:
        return xa_be_a64_peep_live_all29(tail(rev_blks), map_put(lin_m, nth(0, head(rev_blks)), 536870911))

# Pre-resolve each block's successor bid and constant exit-live mask once before liveness fixpoint sweeps.
# local
def xa_be_a64_peep_live_prep(rev_blks, lbl_m, trap_live, call_use_m, acc):
    if (rev_blks is None):
        return reverse(acc)
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        bu = nth(2, blk)
        nkill = (536870911 ^ nth(3, blk))
        succ_lbls = nth(4, blk)
        exit_live = nth(5, blk)
        ft_bid = (al_wrap((bid + 1)) if al_truthy(nth(6, blk)) else -1)
        sl = (None if (succ_lbls is None) else head(succ_lbls))
        tbid0 = (None if (sl is None) else lbl_m.get(sl))
        tgt_bid = (-1 if (tbid0 is None) else tbid0)
        const_out = (exit_live if ((sl is None) or (not (tbid0 is None))) else ((exit_live | trap_live) if al_truthy(xa_be_a64_peep_noreturn_trap_p(sl)) else ((lambda v: (exit_live | (536346624 | (head(v) if pairp(v) else v))))(call_use_m.get(sl)) if ((not (call_use_m is None)) and (sl in call_use_m)) else 536870911)))
        return xa_be_a64_peep_live_prep(tail(rev_blks), lbl_m, trap_live, call_use_m, cons([bid, bu, nkill, ft_bid, tgt_bid, const_out], acc))

# Perform one backward sweep over pre-resolved block summaries `lsums` without re-querying `lbl-m`/`call-use-m`.
# local
def xa_be_a64_peep_live_sweep_fast(lsums, lin_m, changed):
    if (lsums is None):
        return cons(changed, lin_m)
    else:
        s = head(lsums)
        bid = nth(0, s)
        fb = nth(3, s)
        tb = nth(4, s)
        m0 = nth(5, s)
        m1 = ((lambda v: (m0 if (v is None) else (m0 | v)))(lin_m.get(fb)) if (fb >= 0) else m0)
        lout = ((lambda v: (m1 if (v is None) else (m1 | v)))(lin_m.get(tb)) if (tb >= 0) else m1)
        nlin = ((lout & nth(2, s)) | nth(1, s))
        old = lin_m.get(bid)
        if ((not (old is None)) and al_num_eq(old, nlin)):
            return xa_be_a64_peep_live_sweep_fast(tail(lsums), lin_m, changed)
        else:
            return xa_be_a64_peep_live_sweep_fast(tail(lsums), map_put(lin_m, bid, nlin), True)

# Iterate pre-resolved 29-bit liveness sweeps up to `iters`, falling back safely to `ALL29`.
# local
def xa_be_a64_peep_live_solve_fast(lsums, rev_blks, lin_m, iters):
    if (iters <= 0):
        return xa_be_a64_peep_live_all29(rev_blks, lin_m)
    else:
        r = xa_be_a64_peep_live_sweep_fast(lsums, lin_m, None)
        if (not al_truthy(head(r))):
            return tail(r)
        else:
            return xa_be_a64_peep_live_solve_fast(lsums, rev_blks, tail(r), al_wrap((iters - 1)))

# Single tail-recursive dense backward liveness solver updating `!i64-vec` `lv` in place with zero per-sweep allocation.
# local
# !unique: lv: !i64-vec
def xa_be_a64_peep_live_dense(cur, lsums, lv: list[int], nb, iters, chg):
    if (cur is None):
        if (not al_truthy(chg)):
            return lv
        elif (iters <= 1):
            return ([536870911] * nb)
        else:
            return xa_be_a64_peep_live_dense(lsums, lsums, lv, nb, al_wrap((iters - 1)), None)
    else:
        s = head(cur)
        bid = nth(0, s)
        fb = nth(3, s)
        tb = nth(4, s)
        m0 = nth(5, s)
        m1 = (
            (lambda v: (m0 if (v < 0) else (m0 | v)))(al_vec_ref(lv, fb))
            if ((fb >= 0) and (fb < nb))
            else m0
        )
        lout = (
            (lambda v: (m1 if (v < 0) else (m1 | v)))(al_vec_ref(lv, tb))
            if ((tb >= 0) and (tb < nb))
            else m1
        )
        nlin = ((lout & nth(2, s)) | nth(1, s))
        old = al_vec_ref(lv, bid)
        if al_num_eq(old, nlin):
            return xa_be_a64_peep_live_dense(tail(cur), lsums, lv, nb, iters, chg)
        else:
            return xa_be_a64_peep_live_dense(tail(cur), lsums, i64_vec_set(lv, bid, nlin), nb, iters, True)

# Run bounded backward 29-bit liveness fixed point (dense `!i64-vec` for `<= 256` blocks, sparse map otherwise).
def xa_be_a64_peep_live_solve(rev_blks, lbl_m, lin_m, trap_live, call_use_m, iters):
    lsums = xa_be_a64_peep_live_prep(rev_blks, lbl_m, trap_live, call_use_m, None)
    nb = (0 if (rev_blks is None) else al_wrap((head(head(rev_blks)) + 1)))
    if ((nb > 0) and (nb <= 256) and al_num_eq(al_len(lin_m), 0)):
        if (iters <= 0):
            return ([536870911] * nb)
        else:
            return xa_be_a64_peep_live_dense(lsums, lsums, ([-1] * nb), nb, iters, None)
    else:
        return xa_be_a64_peep_live_solve_fast(lsums, rev_blks, lin_m, iters)

# Check whether an instruction is a control-flow or call barrier that cross-insn retargeting must not cross.
def xa_be_a64_peep_retgt_barrier_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("brk")):
        return True
    else:
        return None

# Adjust prefix live masks when splicing out `(mov-rr rd2 d)` and retargeting producer from `d` to `rd2`.
def xa_be_a64_peep_fix_lout(pref_lout, dbit, rd2bit, acc):
    if (pref_lout is None):
        return acc
    else:
        m = head(pref_lout)
        return xa_be_a64_peep_fix_lout(tail(pref_lout), dbit, rd2bit, cons(((m & (536870911 ^ dbit)) | rd2bit), acc))

# Zero-alloc read-only check whether a candidate `(mov-rr rd2 d)` exists within `fuel` steps before a barrier.
def xa_be_a64_peep_has_retgt_mov_p(d, out, fuel):
    if ((out is None) or (fuel <= 0)):
        return None
    else:
        cand = head(out)
        op = head(cand)
        if (al_eq(op, sym("mov-rr")) and al_equal(nth(2, cand), d)):
            return True
        elif al_truthy(xa_be_a64_peep_retgt_barrier_p(op)):
            return None
        else:
            return xa_be_a64_peep_has_retgt_mov_p(d, tail(out), al_wrap((fuel - 1)))

# Search up to `fuel` non-interfering instructions in `out` for `(mov-rr rd2 d)` with `d` dead after it.
# Returns `(rd2 new-out new-lout)` or nil.
def xa_be_a64_peep_find_retgt_mov(d, dbit, out, lout, bl_use, trap_live, call_use_m, fuel, pref_out, pref_lout):
    if ((out is None) or (fuel <= 0)):
        return None
    else:
        cand = head(out)
        op = head(cand)
        clive = head(lout)
        if (al_eq(op, sym("mov-rr")) and al_equal(nth(2, cand), d)):
            rd2 = nth(1, cand)
            if ((rd2 >= 0) and
                (rd2 <= 28) and
                (not al_num_eq(rd2, d)) and
                al_num_eq((clive & dbit), 0) and
                al_truthy(xa_be_a64_peep_pref_no_touch_p(pref_out, xa_be_a64_peep_gbit(rd2), bl_use, trap_live, call_use_m))):
                rd2bit = xa_be_a64_peep_gbit(rd2)
                nout = xa_obj_wasm_bs(pref_out, tail(out))
                nlout = xa_be_a64_peep_fix_lout(pref_lout, dbit, rd2bit, tail(lout))
                return [rd2, nout, nlout]
            else:
                return None
        elif al_truthy(xa_be_a64_peep_retgt_barrier_p(op)):
            return None
        else:
            ud = xa_be_a64_peep_live_ud(cand, bl_use, trap_live, call_use_m)
            touch = ((ud & 536870911) | (ud >> 29))
            if (not al_num_eq((touch & dbit), 0)):
                return None
            else:
                return xa_be_a64_peep_find_retgt_mov(d, dbit, tail(out), tail(lout), bl_use, trap_live, call_use_m, al_wrap((fuel - 1)), cons(cand, pref_out), cons(clive, pref_lout))

# Verify no instruction in `rev-pref` reads or writes GPR bit `rbit`.
def xa_be_a64_peep_pref_no_touch_p(rev_pref, rbit, bl_use, trap_live, call_use_m):
    if (rev_pref is None):
        return True
    else:
        ud = xa_be_a64_peep_live_ud(head(rev_pref), bl_use, trap_live, call_use_m)
        touch = ((ud & 536870911) | (ud >> 29))
        if (not al_num_eq((touch & rbit), 0)):
            return None
        else:
            return xa_be_a64_peep_pref_no_touch_p(tail(rev_pref), rbit, bl_use, trap_live, call_use_m)

# Extract `(sk . sh)` for a pure shift `ubfm`/`sbfm` instruction, or nil.
def xa_be_a64_peep_shift_kind(ins):
    op = head(ins)
    if (al_eq(op, sym("ubfm")) and al_num_eq(nth(4, ins), 63)):
        return cons(sym("lsr"), nth(3, ins))
    elif (al_eq(op, sym("sbfm")) and al_num_eq(nth(4, ins), 63)):
        return cons(sym("asr"), nth(3, ins))
    elif (al_eq(op, sym("ubfm")) and
        (nth(3, ins) >= 1) and
        al_num_eq(nth(4, ins), al_wrap((nth(3, ins) - 1)))):
        return cons(sym("lsl"), al_wrap((64 - nth(3, ins))))
    else:
        return None

# Map `add-i`/`sub-i` + following load/store with dead address temp into a single folded offset load/store.
def xa_be_a64_peep_bwd_fold_add_mem(ins, ins1, d_dead1):
    op = head(ins)
    d = nth(1, ins)
    base = nth(2, ins)
    imm = nth(3, ins)
    op1 = head(ins1)
    delta = (al_wrap((0 - imm)) if al_eq(op, sym("sub-i")) else imm)
    if (not ((d < 29) and (base < 31) and al_equal(nth(2, ins1), d))):
        return None
    else:
        lwk = xa_be_a64_peep_load_wk(op1)
        if ((not (lwk is None)) and (al_truthy(d_dead1) or al_equal(nth(1, ins1), d))):
            sum_2 = al_wrap((delta + nth(3, ins1)))
            sc = xa_be_a64_wk_scale(lwk)
            if ((sum_2 >= 0) and (sum_2 <= al_wrap((4095 * sc))) and al_num_eq((sum_2 % sc), 0)):
                return [xa_be_a64_ld_scaled_op(lwk), nth(1, ins1), base, sum_2]
            elif ((sum_2 >= -256) and (sum_2 <= 255)):
                return [xa_be_a64_ld_unscaled_op(lwk), nth(1, ins1), base, sum_2]
            else:
                return None
        else:
            swk = (lambda __xar_k: (sym("x") if al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) else (sym("w") if al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) else (sym("h") if al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) else (sym("b") if al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) else None)))))(op1)
            if ((not (swk is None)) and al_truthy(d_dead1) and (not al_equal(nth(1, ins1), d))):
                sum_2 = al_wrap((delta + nth(3, ins1)))
                sc = xa_be_a64_wk_scale(swk)
                if ((sum_2 >= 0) and (sum_2 <= al_wrap((4095 * sc))) and al_num_eq((sum_2 % sc), 0)):
                    return [xa_be_a64_st_scaled_op(swk), nth(1, ins1), base, sum_2]
                elif ((sum_2 >= -256) and (sum_2 <= 255)):
                    return [xa_be_a64_st_unscaled_op(swk), nth(1, ins1), base, sum_2]
                else:
                    return None
            else:
                return None

# True when condition `cc` ignores the carry flag (every code except cs/cc/hi/ls), so its outcome is the same after
# `cmp x, #0` (C=1, V=0) and after `tst`/`ands` (C=0, V=0) of operands with equal N and Z.
def xa_be_a64_peep_c_free_cc_p(cc):
    code = xa_be_a64_cc_code(cc)
    return al_bool((not (al_num_eq(code, 2) or al_num_eq(code, 3) or al_num_eq(code, 8) or al_num_eq(code, 9))))

# Scan up to `fuel` instructions after a `cmp x, #0` that would become `tst`, proving every NZCV reader before the
# next flag sink uses a carry-free condition and no control transfer carries the flags to an unknown reader
# (local targets must be in `flag-m`; falling off the block end needs `ft-fdead`). nil when unsure.
def xa_be_a64_peep_c_free_readers_p(rest, flag_m, ft_fdead, fuel):
    if (rest is None):
        return ft_fdead
    elif (fuel <= 0):
        return None
    else:
        ins = head(rest)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_flag_sink_p(op)):
            return True
        elif (al_eq(op, sym("bcond")) or al_eq(op, sym("bcond-far"))):
            if (al_truthy(xa_be_a64_peep_c_free_cc_p(nth(1, ins))) and
                ((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) or
                    ((not (flag_m is None)) and (nth(2, ins) in flag_m)))):
                return xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            else:
                return None
        elif al_eq(op, sym("cset")):
            if al_truthy(xa_be_a64_peep_c_free_cc_p(nth(2, ins))):
                return xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            else:
                return None
        elif (al_eq(op, sym("csel")) or
            al_eq(op, sym("csinc")) or
            al_eq(op, sym("csinv")) or
            al_eq(op, sym("csneg"))):
            if al_truthy(xa_be_a64_peep_c_free_cc_p(nth(4, ins))):
                return xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            else:
                return None
        elif al_eq(op, sym("ccmp-i")):
            return xa_be_a64_peep_c_free_cc_p(nth(4, ins))
        elif al_truthy(xa_be_a64_peep_flag_reader_p(op)):
            return None
        elif al_eq(op, sym("b")):
            return (al_bool((not (flag_m is None))) and al_bool((nth(1, ins) in flag_m)))
        elif (al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far"))):
            if ((not (flag_m is None)) and
                ((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(2, ins)))) or (nth(2, ins) in flag_m))):
                return xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            else:
                return None
        elif (al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far"))):
            if ((not (flag_m is None)) and
                ((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(3, ins)))) or (nth(3, ins) in flag_m))):
                return xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            else:
                return None
        elif (al_eq(op, sym("b-far")) or al_eq(op, sym("br")) or al_eq(op, sym("lbl"))):
            return None
        else:
            return xa_be_a64_peep_c_free_readers_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))

# Attempt 2-instruction backward dead-temp fusion between `ins` and `ins1` (`(car out)`), given `d-dead1`; `rest`
# (the instructions after `ins1`), `flag-m` and `ft-fdead` let flag-changing folds prove the readers unaffected.
def xa_be_a64_peep_bwd_fuse2(ins, ins1, d_dead1, rest, flag_m, ft_fdead):
    op = head(ins)
    op1 = head(ins1)
    d = nth(1, ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("movz")):
        imm = nth(2, ins)
        hw = nth(3, ins)
        if (al_num_eq(hw, 0) and al_truthy(d_dead1) and al_num_eq(imm, 0)):
            __xar_case_k_2 = op1
            if al_equal(__xar_case_k_2, sym("str-x")) or al_equal(__xar_case_k_2, sym("stur-x")) or al_equal(__xar_case_k_2, sym("str-w")) or al_equal(__xar_case_k_2, sym("stur-w")) or al_equal(__xar_case_k_2, sym("str-h")) or al_equal(__xar_case_k_2, sym("stur-h")) or al_equal(__xar_case_k_2, sym("str-b")) or al_equal(__xar_case_k_2, sym("stur-b")):
                if (al_num_eq(nth(1, ins1), d) and (not al_num_eq(nth(2, ins1), d))):
                    return [op1, 31, nth(2, ins1), nth(3, ins1)]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("str-rx")) or al_equal(__xar_case_k_2, sym("str-rw")) or al_equal(__xar_case_k_2, sym("str-rh")) or al_equal(__xar_case_k_2, sym("str-rb")):
                if (al_num_eq(nth(1, ins1), d) and
                    (not al_num_eq(nth(2, ins1), d)) and
                    (not al_num_eq(nth(3, ins1), d))):
                    return [op1, 31, nth(2, ins1), nth(3, ins1), nth(4, ins1)]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("stp-off")):
                if ((not al_num_eq(nth(3, ins1), d)) and
                    (al_num_eq(nth(1, ins1), d) or al_num_eq(nth(2, ins1), d))):
                    return [
                        sym("stp-off"),
                        (31 if al_num_eq(nth(1, ins1), d) else nth(1, ins1)),
                        (31 if al_num_eq(nth(2, ins1), d) else nth(2, ins1)),
                        nth(3, ins1),
                        nth(4, ins1)
                    ]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("cmp-r")):
                if (al_num_eq(nth(2, ins1), d) and (not al_num_eq(nth(1, ins1), d)) and (nth(1, ins1) < 31)):
                    return [sym("cmp-i"), nth(1, ins1), 0]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("add-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if (not (dst < 31)):
                    return None
                elif (al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                    return [sym("mov-rr"), dst, b]
                elif (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                    return [sym("mov-rr"), dst, a]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("sub-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if ((dst < 31) and al_num_eq(b, d) and (not al_num_eq(a, d)) and (a < 31)):
                    return [sym("mov-rr"), dst, a]
                else:
                    return None
            else:
                return None
        elif (al_num_eq(hw, 0) and (imm <= 4095)):
            __xar_case_k_2 = op1
            if al_equal(__xar_case_k_2, sym("cmp-r")):
                if (al_truthy(d_dead1) and
                    al_num_eq(nth(2, ins1), d) and
                    (not al_num_eq(nth(1, ins1), d)) and
                    (nth(1, ins1) < 31)):
                    return [sym("cmp-i"), nth(1, ins1), imm]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("add-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if ((not (dst < 31)) or (not (al_truthy(d_dead1) or al_equal(dst, d)))):
                    return None
                elif (al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                    if al_num_eq(imm, 0):
                        return [sym("mov-rr"), dst, b]
                    else:
                        return [sym("add-i"), dst, b, imm]
                elif (al_num_eq(b, d) and (not al_num_eq(a, d)) and (a < 31)):
                    if al_num_eq(imm, 0):
                        return [sym("mov-rr"), dst, a]
                    else:
                        return [sym("add-i"), dst, a, imm]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("sub-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if ((dst < 31) and
                    (al_truthy(d_dead1) or al_equal(dst, d)) and
                    al_equal(b, d) and
                    (not al_equal(a, d)) and
                    (a < 31)):
                    if al_num_eq(imm, 0):
                        return [sym("mov-rr"), dst, a]
                    else:
                        return [sym("sub-i"), dst, a, imm]
                else:
                    return None
            else:
                return None
        elif ((al_num_eq(hw, 0) and (imm > 4095) and al_num_eq((imm & 4095), 0)) or
            (al_num_eq(hw, 1) and (imm >= 1) and (imm <= 255))):
            sh12 = ((imm >> 12) if al_num_eq(hw, 0) else al_wrap((imm << 4)))
            __xar_case_k_2 = op1
            if al_equal(__xar_case_k_2, sym("cmp-r")):
                if (al_truthy(d_dead1) and
                    al_num_eq(nth(2, ins1), d) and
                    (not al_num_eq(nth(1, ins1), d)) and
                    (nth(1, ins1) < 31)):
                    return [sym("cmp-i12"), nth(1, ins1), sh12]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("add-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if (not ((dst < 31) and (al_truthy(d_dead1) or al_num_eq(dst, d)))):
                    return None
                elif (al_num_eq(a, d) and (not al_num_eq(b, d)) and (b < 31)):
                    return [sym("add-i12"), dst, b, sh12]
                elif (al_num_eq(b, d) and (not al_num_eq(a, d)) and (a < 31)):
                    return [sym("add-i12"), dst, a, sh12]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("sub-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if ((dst < 31) and
                    (al_truthy(d_dead1) or al_num_eq(dst, d)) and
                    al_num_eq(b, d) and
                    (not al_num_eq(a, d)) and
                    (a < 31)):
                    return [sym("sub-i12"), dst, a, sh12]
                else:
                    return None
            else:
                return None
        else:
            return None
    elif al_equal(__xar_case_k, sym("movn")):
        imm = nth(2, ins)
        hw = nth(3, ins)
        if (not al_num_eq(hw, 0)):
            return None
        elif (al_num_eq(imm, 0) and
            al_eq(op1, sym("eor-r")) and
            (al_truthy(d_dead1) or al_num_eq(nth(1, ins1), d))):
            dst = nth(1, ins1)
            a = nth(2, ins1)
            b = nth(3, ins1)
            if (al_num_eq(a, d) and (not al_num_eq(b, d)) and (b < 31)):
                return [sym("mvn-r"), dst, b]
            elif (al_num_eq(b, d) and (not al_num_eq(a, d)) and (a < 31)):
                return [sym("mvn-r"), dst, a]
            else:
                return None
        elif ((imm >= 0) and (imm <= 4094)):
            k = al_wrap((imm + 1))
            __xar_case_k_2 = op1
            if al_equal(__xar_case_k_2, sym("cmp-r")):
                if (al_truthy(d_dead1) and
                    al_num_eq(nth(2, ins1), d) and
                    (not al_num_eq(nth(1, ins1), d)) and
                    (nth(1, ins1) < 31)):
                    return [sym("cmn-i"), nth(1, ins1), k]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("add-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if (not ((dst < 31) and (al_truthy(d_dead1) or al_num_eq(dst, d)))):
                    return None
                elif (al_num_eq(a, d) and (not al_num_eq(b, d)) and (b < 31)):
                    return [sym("sub-i"), dst, b, k]
                elif (al_num_eq(b, d) and (not al_num_eq(a, d)) and (a < 31)):
                    return [sym("sub-i"), dst, a, k]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("sub-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if ((dst < 31) and
                    (al_truthy(d_dead1) or al_num_eq(dst, d)) and
                    al_num_eq(b, d) and
                    (not al_num_eq(a, d)) and
                    (a < 31)):
                    return [sym("add-i"), dst, a, k]
                else:
                    return None
            else:
                return None
        else:
            return None
    elif al_equal(__xar_case_k, sym("cset")):
        cc = nth(2, ins)
        if (xa_be_a64_cc_code(cc) >= 14):
            return None
        else:
            __xar_case_k_2 = op1
            if al_equal(__xar_case_k_2, sym("cbz")) or al_equal(__xar_case_k_2, sym("cbnz")):
                if (al_truthy(d_dead1) and al_equal(nth(1, ins1), d)):
                    return [sym("bcond"), (xa_be_a64_invert_cc(cc) if al_eq(op1, sym("cbz")) else cc), nth(2, ins1)]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("add-r")):
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if (not (al_truthy(d_dead1) or al_equal(dst, d))):
                    return None
                elif (al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                    return [sym("csinc"), dst, b, b, xa_be_a64_invert_cc(cc)]
                elif (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                    return [sym("csinc"), dst, a, a, xa_be_a64_invert_cc(cc)]
                else:
                    return None
            else:
                return None
    else:
        return xa_be_a64_peep_bwd_fuse2_g2(ins, ins1, d_dead1, rest, flag_m, ft_fdead, op, op1, d)

# Dispatch group 2 of `xa-be-a64-peep-bwd-fuse2` covering the `neg-r` through `ubfm sbfm` arms, split out to
# respect the function size cap; unmatched keys fall through to `xa-be-a64-peep-bwd-fuse2-g3`.
# local
def xa_be_a64_peep_bwd_fuse2_g2(ins, ins1, d_dead1, rest, flag_m, ft_fdead, op, op1, d):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("neg-r")):
        if (al_eq(op1, sym("csel")) and (al_truthy(d_dead1) or al_equal(nth(1, ins1), d))):
            return xa_be_a64_peep_fold_csel_op(ins, ins1)
        else:
            return None
    elif al_equal(__xar_case_k, sym("mvn-r")):
        s = nth(2, ins)
        if (al_eq(op1, sym("and-r")) and (s < 31) and (al_truthy(d_dead1) or al_equal(nth(1, ins1), d))):
            dst = nth(1, ins1)
            a = nth(2, ins1)
            b = nth(3, ins1)
            if (al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                return [sym("bic-r"), dst, b, s]
            elif (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                return [sym("bic-r"), dst, a, s]
            else:
                return None
        elif (al_eq(op1, sym("csel")) and (al_truthy(d_dead1) or al_equal(nth(1, ins1), d))):
            return xa_be_a64_peep_fold_csel_op(ins, ins1)
        else:
            return None
    elif al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")):
        cf = (
            xa_be_a64_peep_fold_csel_op(ins, ins1)
            if (al_eq(op, sym("add-i")) and
                al_eq(op1, sym("csel")) and
                (al_truthy(d_dead1) or al_equal(nth(1, ins1), d)))
            else None
        )
        if (not (cf is None)):
            return cf
        else:
            return xa_be_a64_peep_bwd_fold_add_mem(ins, ins1, d_dead1)
    elif al_equal(__xar_case_k, sym("add-r")) or al_equal(__xar_case_k, sym("add-r-lsl")):
        rn = nth(2, ins)
        rm = nth(3, ins)
        sh = (nth(4, ins) if al_eq(op, sym("add-r-lsl")) else 0)
        if (not ((rn < 31) and (rm < 31) and al_equal(nth(2, ins1), d) and al_equal(nth(3, ins1), 0))):
            return None
        else:
            li = xa_be_a64_peep_load_rx_info(op1)
            if ((not (li is None)) and
                al_truthy((
                    d_dead1
                    if al_truthy(xa_be_a64_peep_fp_rx_op_p(head(li)))
                    else (d_dead1 if al_truthy(d_dead1) else al_equal(nth(1, ins1), d))
                ))):
                if al_num_eq(sh, 0):
                    return [head(li), nth(1, ins1), rn, rm, 0]
                elif ((tail(li) > 0) and al_num_eq(sh, tail(li))):
                    return [head(li), nth(1, ins1), rn, rm, 1]
                else:
                    return None
            else:
                si = xa_be_a64_peep_store_rx_info(op1)
                if ((not (si is None)) and
                    al_truthy(d_dead1) and
                    (al_truthy(xa_be_a64_peep_fp_rx_op_p(head(si))) or (not al_equal(nth(1, ins1), d)))):
                    if al_num_eq(sh, 0):
                        return [head(si), nth(1, ins1), rn, rm, 0]
                    elif ((tail(si) > 0) and al_num_eq(sh, tail(si))):
                        return [head(si), nth(1, ins1), rn, rm, 1]
                    else:
                        return None
                else:
                    return None
    elif al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")):
        rn = nth(2, ins)
        immr = nth(3, ins)
        imms = nth(4, ins)
        if (not (rn < 31)):
            return None
        else:
            __xar_case_k_2 = op1
            if al_equal(__xar_case_k_2, sym("cbz")) or al_equal(__xar_case_k_2, sym("cbnz")):
                if (al_eq(op, sym("and-bm")) and
                    al_num_eq(imms, 0) and
                    al_truthy(d_dead1) and
                    al_equal(nth(1, ins1), d)):
                    return [
                        (sym("tbz") if al_eq(op1, sym("cbz")) else sym("tbnz")),
                        rn,
                        (al_wrap((64 - immr)) & 63),
                        nth(2, ins1)
                    ]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("cmp-i")):
                if (al_truthy(d_dead1) and
                    al_equal(nth(1, ins1), d) and
                    al_equal(nth(2, ins1), 0) and
                    al_truthy(xa_be_a64_peep_c_free_readers_p(rest, flag_m, ft_fdead, 16))):
                    return [(sym("tst-bm") if al_eq(op, sym("and-bm")) else sym("tst-bm0")), rn, immr, imms]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("ubfm")):
                if (al_eq(op, sym("and-bm")) and
                    al_equal(nth(2, ins1), d) and
                    al_equal(nth(4, ins1), 63) and
                    (al_truthy(d_dead1) or al_equal(nth(1, ins1), d))):
                    r = (al_wrap((64 - immr)) & 63)
                    w = al_wrap((imms + 1))
                    sh = nth(3, ins1)
                    if ((al_wrap((r + w)) <= 64) and (r <= sh) and (sh < al_wrap((r + w)))):
                        return [sym("ubfm"), nth(1, ins1), rn, sh, al_wrap((al_wrap((r + w)) - 1))]
                    else:
                        return None
                else:
                    return None
            else:
                return None
    elif al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")):
        sk = xa_be_a64_peep_shift_kind(ins)
        rn = nth(2, ins)
        if ((sk is None) or (not (rn < 31))):
            return None
        elif ((al_eq(head(sk), sym("lsr")) or al_eq(head(sk), sym("asr"))) and
            al_eq(op1, sym("and-bm")) and
            al_equal(nth(2, ins1), d) and
            al_equal(nth(3, ins1), 0) and
            (al_truthy(d_dead1) or al_equal(nth(1, ins1), d)) and
            (al_wrap((tail(sk) + nth(4, ins1))) <= 63)):
            return [sym("ubfm"), nth(1, ins1), rn, tail(sk), al_wrap((tail(sk) + nth(4, ins1)))]
        elif (al_eq(head(sk), sym("lsl")) and
            (al_eq(op1, sym("sbfm")) or al_eq(op1, sym("ubfm"))) and
            al_equal(nth(2, ins1), d) and
            al_equal(nth(4, ins1), 63) and
            (nth(3, ins1) >= tail(sk)) and
            (al_truthy(d_dead1) or al_equal(nth(1, ins1), d))):
            return [op1, nth(1, ins1), rn, al_wrap((nth(3, ins1) - tail(sk))), al_wrap((63 - tail(sk)))]
        elif (al_eq(head(sk), sym("asr")) and
            al_eq(op1, sym("sbfm")) and
            al_equal(nth(2, ins1), d) and
            al_equal(nth(3, ins1), 0) and
            (al_truthy(d_dead1) or al_equal(nth(1, ins1), d)) and
            (al_wrap((tail(sk) + nth(4, ins1))) <= 63)):
            return [sym("sbfm"), nth(1, ins1), rn, tail(sk), al_wrap((tail(sk) + nth(4, ins1)))]
        elif (al_eq(op1, sym("cmp-r")) and
            al_truthy(d_dead1) and
            al_equal(nth(2, ins1), d) and
            (not al_equal(nth(1, ins1), d)) and
            (nth(1, ins1) < 31)):
            return [
                (lambda __xar_k: (sym("cmp-r-lsl") if al_equal(__xar_k, sym("lsl")) else (sym("cmp-r-lsr") if al_equal(__xar_k, sym("lsr")) else sym("cmp-r-asr"))))(head(sk)),
                nth(1, ins1),
                rn,
                tail(sk)
            ]
        elif (al_eq(op1, sym("tst-r")) and al_truthy(d_dead1)):
            a = nth(1, ins1)
            b = nth(2, ins1)
            top = (lambda __xar_k: (sym("tst-r-lsl") if al_equal(__xar_k, sym("lsl")) else (sym("tst-r-lsr") if al_equal(__xar_k, sym("lsr")) else sym("tst-r-asr"))))(head(sk))
            if (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                return [top, a, rn, tail(sk)]
            elif (al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                return [top, b, rn, tail(sk)]
            else:
                return None
        else:
            mop = xa_be_a64_peep_sh_op(op1, head(sk))
            if ((mop is None) or (not (al_truthy(d_dead1) or al_equal(nth(1, ins1), d)))):
                return None
            else:
                dst = nth(1, ins1)
                a = nth(2, ins1)
                b = nth(3, ins1)
                if (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                    return [mop, dst, a, rn, tail(sk)]
                elif ((not al_eq(op1, sym("sub-r"))) and al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                    return [mop, dst, b, rn, tail(sk)]
                else:
                    return None
    else:
        return xa_be_a64_peep_bwd_fuse2_g3(ins, ins1, d_dead1, op, op1, d)

# Dispatch group 3 of `xa-be-a64-peep-bwd-fuse2` covering the `mul` through `adr-lbl` arms, split out to
# respect the function size cap; it also holds the original fallback.
# local
def xa_be_a64_peep_bwd_fuse2_g3(ins, ins1, d_dead1, op, op1, d):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("mul")):
        if (not (al_truthy(d_dead1) or
            ((al_eq(op1, sym("add-r")) or al_eq(op1, sym("sub-r"))) and al_equal(nth(1, ins1), d)))):
            return None
        elif al_eq(op1, sym("add-r")):
            dst = nth(1, ins1)
            a = nth(2, ins1)
            b = nth(3, ins1)
            if (al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                return [sym("madd"), dst, nth(2, ins), nth(3, ins), b]
            elif (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                return [sym("madd"), dst, nth(2, ins), nth(3, ins), a]
            else:
                return None
        elif al_eq(op1, sym("sub-r")):
            dst = nth(1, ins1)
            a = nth(2, ins1)
            b = nth(3, ins1)
            if (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                return [sym("msub"), dst, nth(2, ins), nth(3, ins), a]
            else:
                return None
        else:
            return None
    elif al_equal(__xar_case_k, sym("adr-lbl")):
        lbl = nth(2, ins)
        if (not al_truthy(xa_be_a64_peep_aligned8_lbl_p(lbl))):
            return None
        else:
            __xar_case_k_2 = op1
            if al_equal(__xar_case_k_2, sym("ldr-x")) or al_equal(__xar_case_k_2, sym("ldur-x")):
                if (al_equal(nth(2, ins1), d) and
                    al_equal(nth(3, ins1), 0) and
                    (nth(1, ins1) < 31) and
                    (al_truthy(d_dead1) or al_equal(nth(1, ins1), d))):
                    return [sym("adr-ldr-x"), nth(1, ins1), lbl]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("str-x")) or al_equal(__xar_case_k_2, sym("stur-x")):
                if (al_truthy(d_dead1) and
                    al_equal(nth(2, ins1), d) and
                    al_equal(nth(3, ins1), 0) and
                    (not al_equal(nth(1, ins1), d))):
                    return [sym("adr-str-x"), nth(1, ins1), d, lbl]
                else:
                    return None
            elif al_equal(__xar_case_k_2, sym("add-i")):
                if (al_equal(nth(2, ins1), d) and
                    (nth(1, ins1) < 31) and
                    (nth(3, ins1) >= 0) and
                    (nth(3, ins1) <= 7) and
                    (al_truthy(d_dead1) or al_equal(nth(1, ins1), d))):
                    return [sym("adr-lbl-add"), nth(1, ins1), lbl, nth(3, ins1)]
                else:
                    return None
            else:
                return None
    else:
        return None

# Like `xa-be-a64-peep-flags-dead-blk-p`, but uses `ft-fdead` on block fallthrough and steps past flag-transparent
# `cbz`/`cbnz`/`tbz`/`tbnz` when the branch target also kills NZCV.
# local
def xa_be_a64_peep_flags_dead_blk_ft_p(rest, flag_m, ft_fdead, fuel):
    if (fuel <= 0):
        return None
    elif (rest is None):
        return ft_fdead
    else:
        ins = head(rest)
        op = head(ins)
        if al_truthy(xa_be_a64_peep_flag_sink_p(op)):
            return True
        elif al_truthy(xa_be_a64_peep_flag_reader_p(op)):
            return None
        elif al_eq(op, sym("b")):
            return (
                al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins))))) or
                (al_bool((not (flag_m is None))) and al_bool((nth(1, ins) in flag_m)))
            )
        elif (al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far"))):
            tgt = nth(2, ins)
            if ((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) or
                ((not (flag_m is None)) and (tgt in flag_m))):
                return xa_be_a64_peep_flags_dead_blk_ft_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            else:
                return None
        elif (al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far"))):
            tgt = nth(3, ins)
            if ((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) or
                ((not (flag_m is None)) and (tgt in flag_m))):
                return xa_be_a64_peep_flags_dead_blk_ft_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))
            else:
                return None
        elif (al_eq(op, sym("lbl")) or al_eq(op, sym("b-far")) or al_eq(op, sym("br"))):
            return None
        else:
            return xa_be_a64_peep_flags_dead_blk_ft_p(tail(rest), flag_m, ft_fdead, al_wrap((fuel - 1)))

# Fold `cset r cc; [neg-r t s;] cmp-i r 0; csel/csinc/csinv/csneg/bcond ... eq/ne` when `r` and NZCV flags are dead.
# Returns `(fused-ins tail-out tail-lout)` or nil.
def xa_be_a64_peep_bwd_fuse_cset_cmp(ins, out, lout, flag_m, ft_fdead):
    r = nth(1, ins)
    cc = nth(2, ins)
    if ((r < 0) or
        (r > 25) or
        (xa_be_a64_cc_code(cc) >= 14) or
        (not (pairp(out) and pairp(tail(out))))):
        return None
    else:
        o0 = head(out)
        o1 = head(tail(out))
        rbit = xa_be_a64_peep_gbit(r)
        if (al_eq(head(o0), sym("cmp-i")) and
            al_equal(nth(1, o0), r) and
            al_equal(nth(2, o0), 0) and
            (al_eq(head(o1), sym("csel")) or
                al_eq(head(o1), sym("csinc")) or
                al_eq(head(o1), sym("csinv")) or
                al_eq(head(o1), sym("csneg"))) and
            (al_equal(nth(4, o1), "ne") or al_equal(nth(4, o1), "eq")) and
            (not al_equal(nth(2, o1), r)) and
            (not al_equal(nth(3, o1), r))):
            live_aft = head(tail(lout))
            tail_out = tail(tail(out))
            tail_lout = tail(tail(lout))
            if ((al_equal(nth(1, o1), r) or al_num_eq((live_aft & rbit), 0)) and
                al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, 16))):
                eff_cc = (cc if al_equal(nth(4, o1), "ne") else xa_be_a64_invert_cc(cc))
                return [[head(o1), nth(1, o1), nth(2, o1), nth(3, o1), eff_cc], tail_out, tail_lout]
            else:
                return None
        elif (al_eq(head(o0), sym("cmp-i")) and
            al_equal(nth(1, o0), r) and
            al_equal(nth(2, o0), 0) and
            al_eq(head(o1), sym("bcond")) and
            (al_equal(nth(1, o1), "ne") or al_equal(nth(1, o1), "eq"))):
            live_aft = head(tail(lout))
            tail_out = tail(tail(out))
            tail_lout = tail(tail(lout))
            tgt = nth(2, o1)
            if (al_num_eq((live_aft & rbit), 0) and
                al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, 16)) and
                ((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) or (tgt in flag_m))):
                eff_cc = (cc if al_equal(nth(1, o1), "ne") else xa_be_a64_invert_cc(cc))
                return [[sym("bcond"), eff_cc, tgt], tail_out, tail_lout]
            else:
                return None
        elif (al_eq(head(o0), sym("neg-r")) and
            pairp(tail(tail(out))) and
            al_truthy((
                lambda o2:
                    (
                        al_eq(head(o1), sym("cmp-i")) and
                        (
                            al_equal(nth(1, o1), r) and
                            (
                                al_equal(nth(2, o1), 0) and
                                (al_eq(head(o2), sym("csel")) and (al_equal(nth(4, o2), "ne") or al_equal(nth(4, o2), "eq")))
                            )
                        )
                    )
            )(head(tail(tail(out)))))):
            treg = nth(1, o0)
            sreg = nth(2, o0)
            o2 = head(tail(tail(out)))
            dst = nth(1, o2)
            a = nth(2, o2)
            b = nth(3, o2)
            c2 = nth(4, o2)
            live_aft = head(tail(tail(lout)))
            tail_out = tail(tail(tail(out)))
            tail_lout = tail(tail(tail(lout)))
            if ((treg >= 0) and
                (treg <= 25) and
                (not al_equal(treg, r)) and
                (not al_equal(sreg, r)) and
                (not al_equal(treg, sreg)) and
                (sreg < 31) and
                (al_equal(dst, r) or al_num_eq((live_aft & rbit), 0)) and
                (al_equal(dst, treg) or al_num_eq((live_aft & xa_be_a64_peep_gbit(treg)), 0)) and
                al_truthy(xa_be_a64_peep_flags_dead_blk_p(tail_out, flag_m, 16))):
                eff_cc = (cc if al_equal(c2, "ne") else xa_be_a64_invert_cc(cc))
                if (al_equal(a, treg) and al_equal(b, sreg)):
                    return [[sym("csneg"), dst, sreg, sreg, xa_be_a64_invert_cc(eff_cc)], tail_out, tail_lout]
                elif (al_equal(a, sreg) and al_equal(b, treg)):
                    return [[sym("csneg"), dst, sreg, sreg, eff_cc], tail_out, tail_lout]
                else:
                    return None
            else:
                return None
        else:
            return None

# Check whether `op` is a pure flag-only compare/test opcode safe to delete when immediately overwritten by a flag sink.
def xa_be_a64_peep_pure_cmp_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        return True
    else:
        return None

# Return the highest zero-extended bit index for a narrow zero-extending load opcode (`ldr-b/h/w`), or -1.
def xa_be_a64_peep_zload_top(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-rb")):
        return 7
    elif al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-rh")):
        return 15
    elif al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-rw")):
        return 31
    else:
        return -1

# Fold an address add across one independent ordinary load without changing memory order.
# The load must neither consume the address temporary nor overwrite either component of the address.
def xa_be_a64_peep_bwd_fold_addr_middle(ins, mid, mem, laft):
    d = nth(1, ins)
    rn = nth(2, ins)
    rm = nth(3, ins)
    op = head(mid)
    if ((d >= 0) and
        (d <= 25) and
        ((not (xa_be_a64_peep_load_wk(op) is None)) or
            al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("ldrsh-rx")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldrsb-rx")) else None))(op))) and
        (not al_equal(nth(1, mid), rn)) and
        (not al_equal(nth(1, mid), rm)) and
        (not al_equal(nth(1, mid), d)) and
        (not al_equal(nth(2, mid), d)) and
        ((not (xa_be_a64_peep_load_wk(op) is None)) or (not al_equal(nth(3, mid), d))) and
        pairp(tail(tail(mem))) and
        al_equal(nth(2, mem), d)):
        return xa_be_a64_peep_bwd_fuse2(ins, mem, al_bool(al_num_eq((laft & xa_be_a64_peep_gbit(d)), 0)), None, None, None)
    else:
        return None

# Fold 3-instruction backward patterns, returning `(kind ins-a ins-b tail-out tail-lout laft)` or nil.
# Keep independent loads in place when eliding an address calculation or a shifted comparison temporary.
def xa_be_a64_peep_bwd_fuse3(ins, out, lout, flag_m, ft_fdead):
    if (not (pairp(out) and pairp(tail(out)))):
        return None
    else:
        op = head(ins)
        o0 = head(out)
        o1 = head(tail(out))
        tail_out = tail(tail(out))
        tail_lout = tail(tail(lout))
        if (al_eq(op, sym("add-r")) or al_eq(op, sym("add-r-lsl"))):
            laft = head(tail(lout))
            fused = xa_be_a64_peep_bwd_fold_addr_middle(ins, o0, o1, laft)
            if (fused is None):
                return None
            else:
                return [sym("addr"), o0, fused, tail_out, tail_lout, laft]
        elif ((al_eq(op, sym("ubfm")) or al_eq(op, sym("sbfm"))) and
            al_eq(head(o0), sym("cmp-r")) and
            al_eq(head(o1), sym("bcond"))):
            d = nth(1, ins)
            rn = nth(2, ins)
            sk = xa_be_a64_peep_shift_kind(ins)
            b = nth(2, o0)
            cc = nth(1, o1)
            tgt = nth(2, o1)
            sw = xa_be_a64_swap_cc(cc)
            if ((not (sk is None)) and
                (not (sw is None)) and
                (d >= 0) and
                (d <= 25) and
                (rn < 31) and
                al_equal(nth(1, o0), d) and
                (not al_equal(b, d)) and
                (b < 31) and
                al_num_eq((head(lout) & xa_be_a64_peep_gbit(d)), 0) and
                al_truthy((ft_fdead if (tail_out is None) else xa_be_a64_peep_flags_dead_blk_p(tail_out, flag_m, 16))) and
                ((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt))) or (tgt in flag_m))):
                cop = (lambda __xar_k: (sym("cmp-r-lsl") if al_equal(__xar_k, sym("lsl")) else (sym("cmp-r-lsr") if al_equal(__xar_k, sym("lsr")) else sym("cmp-r-asr"))))(head(sk))
                return [
                    sym("shcmp"),
                    [cop, b, rn, tail(sk)],
                    [sym("bcond"), sw, tgt],
                    tail_out,
                    tail_lout,
                    head(tail(lout))
                ]
            else:
                return None
        elif al_eq(op, sym("mul")):
            d = nth(1, ins)
            rn = nth(2, ins)
            rm = nth(3, ins)
            op1 = head(o1)
            laft = head(tail(lout))
            if ((d >= 0) and
                (d <= 25) and
                (rn < 31) and
                (rm < 31) and
                (al_eq(op1, sym("add-r")) or al_eq(op1, sym("sub-r"))) and
                al_truthy(xa_be_a64_peep_pure_reg_mid_p(o0)) and
                al_truthy((
                    lambda md:
                        (
                            al_bool((not al_equal(md, d))) and
                            (
                                al_bool((not al_equal(md, rn))) and
                                (
                                    al_bool((not al_equal(md, rm))) and
                                    al_bool((not al_truthy(xa_be_a64_peep_mid_reads_p(o0, d))))
                                )
                            )
                        )
                )(nth(1, o0))) and
                (al_equal(nth(1, o1), d) or al_num_eq((laft & xa_be_a64_peep_gbit(d)), 0))):
                fused = xa_be_a64_peep_bwd_fuse2(ins, o1, al_bool(al_num_eq((laft & xa_be_a64_peep_gbit(d)), 0)), None, None, None)
                if (fused is None):
                    return None
                else:
                    return [sym("madd"), o0, fused, tail_out, tail_lout, laft]
            else:
                return None
        elif ((xa_be_a64_peep_zload_top(op) >= 0) and
            al_eq(head(o0), sym("ubfm")) and
            (al_eq(head(o1), sym("cmp-i")) or al_eq(head(o1), sym("sub-i")))):
            ztop = xa_be_a64_peep_zload_top(op)
            d = nth(1, ins)
            d2 = nth(1, o0)
            immr = nth(3, o0)
            imms = nth(4, o0)
            is_lsl = (al_bool((immr >= 1)) and al_bool(al_num_eq(imms, al_wrap((immr - 1)))))
            k = (al_wrap((64 - immr)) if al_truthy(is_lsl) else 0)
            laft = head(tail(lout))
            if (al_eq(head(o1), sym("cmp-i")) and
                al_truthy(is_lsl) and
                (d >= 0) and
                (d <= 25) and
                (d2 >= 0) and
                (d2 <= 25) and
                al_equal(nth(2, o0), d) and
                al_equal(nth(1, o1), d2) and
                (al_wrap((ztop + k)) <= 62) and
                al_num_eq((laft & xa_be_a64_peep_gbit(d2)), 0) and
                al_truthy((
                    lambda imm:
                        (
                            al_bool(al_num_eq(imm, 0))
                            if (k >= 12)
                            else al_bool(al_num_eq((imm & al_wrap((al_wrap((1 << (k & 63))) - 1))), 0))
                        )
                )(nth(2, o1)))):
                imm = nth(2, o1)
                return [
                    sym("zcmp"),
                    ins,
                    [sym("cmp-i"), d, (0 if (k >= 12) else (imm >> (k & 63)))],
                    tail_out,
                    tail_lout,
                    laft
                ]
            elif (al_eq(head(o1), sym("sub-i")) and
                al_truthy(is_lsl) and
                (k < 12) and
                (d >= 0) and
                (d <= 25) and
                (d2 >= 0) and
                (d2 <= 25) and
                al_equal(nth(2, o0), d) and
                al_equal(nth(2, o1), d2) and
                (al_wrap((ztop + k)) <= 62) and
                al_num_eq((laft & xa_be_a64_peep_gbit(d2)), 0) and
                pairp(tail_out) and
                pairp(tail(tail_out)) and
                al_truthy((
                    lambda dst:
                        (
                            lambda o2:
                                (
                                    lambda o3:
                                        (
                                            lambda lo:
                                                (
                                                    lambda mask:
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
                                                                                                    lambda after_o3, tgt:
                                                                                                        (
                                                                                                            (al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt)))) or al_bool((tgt in flag_m)))
                                                                                                            if al_truthy((ft_fdead if (after_o3 is None) else xa_be_a64_peep_flags_dead_blk_p(after_o3, flag_m, 16)))
                                                                                                            else None
                                                                                                        )
                                                                                                )(tail(tail(tail_out)), nth(2, o3))
                                                                                                if al_truthy((
                                                                                                    lambda cc:
                                                                                                        (
                                                                                                            al_equal(cc, "ls") or
                                                                                                            (
                                                                                                                al_equal(cc, "hi") or
                                                                                                                (
                                                                                                                    al_equal(cc, "cc") or
                                                                                                                    (
                                                                                                                        al_equal(cc, "lo") or
                                                                                                                        (al_equal(cc, "cs") or (al_equal(cc, "hs") or (al_equal(cc, "eq") or al_equal(cc, "ne"))))
                                                                                                                    )
                                                                                                                )
                                                                                                            )
                                                                                                        )
                                                                                                )(nth(1, o3)))
                                                                                                else None
                                                                                            )
                                                                                            if al_eq(head(o3), sym("bcond"))
                                                                                            else None
                                                                                        )
                                                                                        if al_num_eq((head(tail_lout) & xa_be_a64_peep_gbit(dst)), 0)
                                                                                        else None
                                                                                    )
                                                                                    if al_num_eq((nth(2, o2) & mask), 0)
                                                                                    else None
                                                                                )
                                                                                if al_num_eq((lo & mask), 0)
                                                                                else None
                                                                            )
                                                                            if al_equal(nth(1, o2), dst)
                                                                            else None
                                                                        )
                                                                        if al_eq(head(o2), sym("cmp-i"))
                                                                        else None
                                                                    )
                                                                    if (not al_num_eq(dst, d))
                                                                    else None
                                                                )
                                                                if (dst <= 25)
                                                                else None
                                                            )
                                                            if (dst >= 0)
                                                            else None
                                                        )
                                                )(al_wrap((al_wrap((1 << (k & 63))) - 1)))
                                        )(nth(3, o1))
                                )(head(tail(tail_out)))
                        )(head(tail_out))
                )(nth(1, o1)))):
                dst = nth(1, o1)
                o2 = head(tail_out)
                lo2 = (nth(3, o1) >> (k & 63))
                span2 = (nth(2, o2) >> (k & 63))
                l_after_o2 = head(tail_lout)
                l_before_o2 = (l_after_o2 | xa_be_a64_peep_gbit(dst))
                return [
                    sym("zrng"),
                    ins,
                    [sym("sub-i"), dst, d, lo2],
                    cons([sym("cmp-i"), dst, span2], tail(tail_out)),
                    tail_lout,
                    l_before_o2
                ]
            else:
                return None
        elif al_eq(op, sym("cset")):
            r = nth(1, ins)
            cc = nth(2, ins)
            if ((r < 0) or
                (r > 25) or
                (xa_be_a64_cc_code(cc) >= 14) or
                (not (al_eq(head(o0), sym("cmp-i")) and al_equal(nth(1, o0), r) and al_equal(nth(2, o0), 0)))):
                return None
            else:
                op1 = head(o1)
                laft = head(tail(lout))
                if ((al_eq(op1, sym("csel")) or
                        al_eq(op1, sym("csinc")) or
                        al_eq(op1, sym("csinv")) or
                        al_eq(op1, sym("csneg"))) and
                    (al_equal(nth(4, o1), "ne") or al_equal(nth(4, o1), "eq")) and
                    al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, 16))):
                    eff_cc = (cc if al_equal(nth(4, o1), "ne") else xa_be_a64_invert_cc(cc))
                    return [sym("cset2"), ins, [op1, nth(1, o1), nth(2, o1), nth(3, o1), eff_cc], tail_out, tail_lout, laft]
                elif (al_eq(op1, sym("bcond")) and
                    (al_equal(nth(1, o1), "ne") or al_equal(nth(1, o1), "eq")) and
                    al_truthy((
                        lambda tgt:
                            (
                                (al_bool((not al_truthy(xa_be_x64_peep_local_lbl_p(tgt)))) or al_bool((tgt in flag_m)))
                                if al_truthy(xa_be_a64_peep_flags_dead_blk_ft_p(tail_out, flag_m, ft_fdead, 16))
                                else None
                            )
                    )(nth(2, o1)))):
                    eff_cc = (cc if al_equal(nth(1, o1), "ne") else xa_be_a64_invert_cc(cc))
                    return [sym("cset2"), ins, [sym("bcond"), eff_cc, nth(2, o1)], tail_out, tail_lout, laft]
                else:
                    return None
        elif (al_eq(op, sym("neg-r")) or
            al_eq(op, sym("mvn-r")) or
            al_eq(op, sym("add-i")) or
            al_eq(op, sym("movz")) or
            al_eq(op, sym("movn"))):
            return xa_be_a64_peep_fold_csel_fuse3(ins, out, lout)
        else:
            return None

# Drop a redundant exact-equal pure compare `ins` appearing after 1..3 non-flag-writing conditional ops
# (`cset`/`csel`/`csinc`/`csinv`/`csneg`) that leave `ins`'s operand GPR(s) untouched. Returns `(out . lout)` or nil.
# local
def xa_be_a64_peep_drop_dup_cmp_loop(ins, r1, r2, out, lout, steps, acc_o, acc_l):
    if ((out is None) or (steps <= 0)):
        return None
    else:
        cur = head(out)
        cop = head(cur)
        if al_equal(cur, ins):
            return cons(xa_rev_prepend(acc_o, tail(out)), xa_rev_prepend(acc_l, tail(lout)))
        elif ((al_eq(cop, sym("cset")) or
                al_eq(cop, sym("csel")) or
                al_eq(cop, sym("csinc")) or
                al_eq(cop, sym("csinv")) or
                al_eq(cop, sym("csneg"))) and
            (not al_equal(nth(1, cur), r1)) and
            (not al_equal(nth(1, cur), r2))):
            return xa_be_a64_peep_drop_dup_cmp_loop(ins, r1, r2, tail(out), tail(lout), al_wrap((steps - 1)), cons(cur, acc_o), cons(head(lout), acc_l))
        else:
            return None

# local
def xa_be_a64_peep_drop_dup_cmp(ins, out, lout):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("tst-r")):
        return xa_be_a64_peep_drop_dup_cmp_loop(ins, nth(1, ins), nth(2, ins), out, lout, 4, None, None)
    elif al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")):
        return xa_be_a64_peep_drop_dup_cmp_loop(ins, nth(1, ins), -1, out, lout, 4, None, None)
    else:
        return None

# Compute the distance (`0..4`) to the first `(mov-rr ...)` in `out` before any barrier, or `5` when none exists.
# local
def xa_be_a64_peep_mov_dist(out, idx):
    if ((out is None) or (idx >= 5)):
        return 5
    else:
        op = head(head(out))
        if al_eq(op, sym("mov-rr")):
            return idx
        elif al_truthy(xa_be_a64_peep_retgt_barrier_p(op)):
            return 5
        else:
            return xa_be_a64_peep_mov_dist(tail(out), al_wrap((idx + 1)))

# Advance `dmov` when prepending instruction with opcode `op` onto `out`.
# local
def xa_be_a64_peep_next_dmov(op, dmov):
    if al_eq(op, sym("mov-rr")):
        return 0
    elif al_truthy(xa_be_a64_peep_retgt_barrier_p(op)):
        return 5
    elif (dmov < 5):
        return al_wrap((dmov + 1))
    else:
        return 5

# Fast 6-arg backward single-block pass with exact `dmov` tracking and packed `bcfg = (vec bl-use trap-live call-use-m flag-m ft-fdead)`.
# local
def xa_be_a64_peep_bwd_blk_fast(rev_insns, live, out, lout, dmov, bcfg):
    if (rev_insns is None):
        return out
    else:
        ins = head(rev_insns)
        rem = tail(rev_insns)
        op = head(ins)
        bl_use = al_at(bcfg, 0)
        trap_live = al_at(bcfg, 1)
        call_use_m = al_at(bcfg, 2)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-pre")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")) or al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-post")) or al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")) or al_equal(__xar_case_k, sym("bl")) or al_equal(__xar_case_k, sym("blr")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("svc")) or al_equal(__xar_case_k, sym("brk")) or al_equal(__xar_case_k, sym("nop")):
            ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m)
            nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911))
            return xa_be_a64_peep_bwd_blk_fast(rem, nlive, cons(ins, out), cons(live, lout), xa_be_a64_peep_next_dmov(op, dmov), bcfg)
        else:
            if (al_truthy(xa_be_a64_peep_pure_dce_p(ins)) and
                al_num_eq((live & xa_be_a64_peep_gbit(head(tail(ins)))), 0)):
                return xa_be_a64_peep_bwd_blk_fast(rem, live, out, lout, dmov, bcfg)
            elif (pairp(out) and
                al_truthy(xa_be_a64_peep_pure_cmp_p(op)) and
                al_truthy(xa_be_a64_peep_flag_sink_p(head(head(out))))):
                return xa_be_a64_peep_bwd_blk_fast(rem, live, out, lout, dmov, bcfg)
            elif (pairp(out) and
                al_truthy(xa_be_a64_peep_pure_cmp_p(op)) and
                (not (xa_be_a64_peep_drop_dup_cmp(ins, out, lout) is None))):
                dc = xa_be_a64_peep_drop_dup_cmp(ins, out, lout)
                out1 = head(dc)
                lout1 = tail(dc)
                ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m)
                nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911))
                nout = cons(ins, out1)
                return xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout, cons(live, lout1), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
            elif (out is None):
                ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m)
                nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911))
                return xa_be_a64_peep_bwd_blk_fast(rem, nlive, cons(ins, out), cons(live, lout), xa_be_a64_peep_next_dmov(op, 5), bcfg)
            else:
                flag_m = al_at(bcfg, 3)
                ft_fdead = al_at(bcfg, 4)
                fr = (
                    xa_be_a64_peep_bwd_fuse_cset_cmp(ins, out, lout, flag_m, ft_fdead)
                    if al_eq(op, sym("cset"))
                    else None
                )
                if (not (fr is None)):
                    fins = nth(0, fr)
                    tout = nth(1, fr)
                    tlout = nth(2, fr)
                    laft = (nth(2, lout) if al_eq(head(head(out)), sym("neg-r")) else nth(1, lout))
                    ud = xa_be_a64_peep_live_ud(fins, bl_use, trap_live, call_use_m)
                    nlive = ((laft & (536870911 ^ (ud >> 29))) | (ud & 536870911))
                    nout = cons(fins, tout)
                    return xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout, cons(laft, tlout), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                else:
                    f3 = (
                        xa_be_a64_peep_bwd_fuse3(ins, out, lout, flag_m, ft_fdead)
                        if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("add-r-lsl")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("ubfm")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("ldr-b")) or al_equal(__xar_k, sym("ldur-b")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldr-h")) or al_equal(__xar_k, sym("ldur-h")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("ldr-w")) or al_equal(__xar_k, sym("ldur-w")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("cset")) or al_equal(__xar_k, sym("neg-r")) or al_equal(__xar_k, sym("mvn-r")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) else None))(op))
                        else None
                    )
                    if (not (f3 is None)):
                        ia = nth(1, f3)
                        ib = nth(2, f3)
                        tout = nth(3, f3)
                        tlout = nth(4, f3)
                        laft = nth(5, f3)
                        udb = xa_be_a64_peep_live_ud(ib, bl_use, trap_live, call_use_m)
                        lmid = ((laft & (536870911 ^ (udb >> 29))) | (udb & 536870911))
                        uda = xa_be_a64_peep_live_ud(ia, bl_use, trap_live, call_use_m)
                        nlive = ((lmid & (536870911 ^ (uda >> 29))) | (uda & 536870911))
                        nout = cons(ia, cons(ib, tout))
                        return xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout, cons(lmid, cons(laft, tlout)), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                    else:
                        f2 = (
                            xa_be_a64_peep_bwd_fuse2(ins, head(out), al_bool(al_num_eq((head(lout) & xa_be_a64_peep_gbit(head(tail(ins)))), 0)), tail(out), flag_m, ft_fdead)
                            if (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("cset")) or al_equal(__xar_k, sym("neg-r")) or al_equal(__xar_k, sym("mvn-r")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("add-r-lsl")) or al_equal(__xar_k, sym("and-bm")) or al_equal(__xar_k, sym("and-bm0")) or al_equal(__xar_k, sym("ubfm")) or al_equal(__xar_k, sym("sbfm")) or al_equal(__xar_k, sym("mul")) or al_equal(__xar_k, sym("adr-lbl")) else None))(op)) and
                                (head(tail(ins)) >= 0) and
                                (head(tail(ins)) <= 25))
                            else None
                        )
                        if (not (f2 is None)):
                            laft = head(lout)
                            if (al_eq(head(f2), sym("mov-rr")) and al_equal(head(tail(f2)), nth(2, f2))):
                                nout = tail(out)
                                return xa_be_a64_peep_bwd_blk_fast(rem, laft, nout, tail(lout), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                            else:
                                ud = xa_be_a64_peep_live_ud(f2, bl_use, trap_live, call_use_m)
                                nlive = ((laft & (536870911 ^ (ud >> 29))) | (ud & 536870911))
                                nout = cons(f2, tail(out))
                                return xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout, cons(laft, tail(lout)), xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                        else:
                            rm = (
                                xa_be_a64_peep_find_retgt_mov(head(tail(ins)), xa_be_a64_peep_gbit(head(tail(ins))), out, lout, bl_use, trap_live, call_use_m, 5, None, None)
                                if ((dmov < 5) and
                                    al_truthy(xa_be_a64_peep_retargetable_p(ins)) and
                                    al_truthy(xa_be_a64_peep_has_retgt_mov_p(head(tail(ins)), out, 5)))
                                else None
                            )
                            if (not (rm is None)):
                                d = head(tail(ins))
                                dbit = xa_be_a64_peep_gbit(d)
                                rd2 = nth(0, rm)
                                rd2bit = xa_be_a64_peep_gbit(rd2)
                                nout = nth(1, rm)
                                nlout = nth(2, rm)
                                rins = cons(op, cons(rd2, tail(tail(ins))))
                                laft = ((live & (536870911 ^ dbit)) | rd2bit)
                                if (al_eq(op, sym("mov-rr")) and al_equal(rd2, nth(2, ins))):
                                    return xa_be_a64_peep_bwd_blk_fast(rem, laft, nout, nlout, xa_be_a64_peep_mov_dist(nout, 0), bcfg)
                                else:
                                    ud = xa_be_a64_peep_live_ud(rins, bl_use, trap_live, call_use_m)
                                    nlive = ((laft & (536870911 ^ (ud >> 29))) | (ud & 536870911))
                                    nout1 = cons(rins, nout)
                                    return xa_be_a64_peep_bwd_blk_fast(rem, nlive, nout1, cons(laft, nlout), xa_be_a64_peep_mov_dist(nout1, 0), bcfg)
                            else:
                                ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m)
                                nlive = ((live & (536870911 ^ (ud >> 29))) | (ud & 536870911))
                                return xa_be_a64_peep_bwd_blk_fast(rem, nlive, cons(ins, out), cons(live, lout), xa_be_a64_peep_next_dmov(op, dmov), bcfg)

# Backward single-block pass performing dead pure-def/dead-cmp elimination, dead-temp fusion, and 0..4-insn retargeting.
def xa_be_a64_peep_bwd_blk(rev_insns, live, out, lout, bl_use, trap_live, call_use_m, flag_m, ft_fdead):
    return xa_be_a64_peep_bwd_blk_fast(rev_insns, live, out, lout, (5 if (out is None) else xa_be_a64_peep_mov_dist(out, 0)), [bl_use, trap_live, call_use_m, flag_m, ft_fdead])

# Rewrite every basic block in `rev-blks` using solved `lin-m` and concatenate blocks back into forward IR order.
def xa_be_a64_peep_bwd_all(rev_blks, lbl_m, lin_m, bl_use, trap_live, call_use_m, flag_m, acc):
    if (rev_blks is None):
        return acc
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        rins = nth(1, blk)
        lout = xa_be_a64_peep_blk_live_out(nth(4, blk), nth(5, blk), nth(6, blk), al_wrap((bid + 1)), lbl_m, lin_m, trap_live, call_use_m)
        ft_fdead = (
            xa_be_a64_peep_flags_dead_next_p(acc, flag_m, 16)
            if (al_truthy(nth(6, blk)) and pairp(rins) and al_eq(head(head(rins)), sym("bcond")))
            else al_bool((not al_truthy(nth(6, blk))))
        )
        bout = xa_be_a64_peep_bwd_blk(rins, lout, None, None, bl_use, trap_live, call_use_m, flag_m, ft_fdead)
        return xa_be_a64_peep_bwd_all(tail(rev_blks), lbl_m, lin_m, bl_use, trap_live, call_use_m, flag_m, xa_append_fast(bout, acc))

# Mark entry block 0 plus any block with multiple leading labels or a non-local label as forbidden `sink-movz` targets.
# local
def xa_be_a64_peep_sink_bad_lbls(ks, lbl_m, seen, bad):
    if (ks is None):
        return bad
    else:
        l = head(ks)
        b = lbl_m.get(l)
        bad1 = (
            map_put(bad, b, True)
            if ((b in seen) or (not al_truthy(xa_be_x64_peep_local_lbl_p(l))))
            else bad
        )
        return xa_be_a64_peep_sink_bad_lbls(tail(ks), lbl_m, map_put(seen, b, True), bad1)

# Count local branch references, mark fallthrough targets, and detect indirect `br` across `rev-blks` for `sink-movz`.
def xa_be_a64_peep_sink_scan(rev_blks, ref_cnt, fall_m, has_br):
    if (rev_blks is None):
        return [ref_cnt, fall_m, has_br]
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        rins = nth(1, blk)
        succs = nth(4, blk)
        ft_p = nth(6, blk)
        br_p = (has_br if al_truthy(has_br) else (pairp(rins) and al_eq(head(head(rins)), sym("br"))))
        fm1 = (map_put(fall_m, al_wrap((bid + 1)), True) if al_truthy(ft_p) else fall_m)
        rc1 = (
            (
                lambda l:
                    (lambda c: map_put(ref_cnt, l, (1 if (c is None) else al_wrap((c + 1)))))(ref_cnt.get(l))
            )(head(succs))
            if pairp(succs)
            else ref_cnt
        )
        return xa_be_a64_peep_sink_scan(tail(rev_blks), rc1, fm1, br_p)

# Search up to `fuel` instructions before a conditional branch in reversed block `rem` for a dead-on-fallthrough
# `(movz/movn d imm hw)` (`0 <= d <= 25`) safe to sink into unique target `tbid`; returns `(cons mov-ins new-rem)` or nil.
def xa_be_a64_peep_sink_find(rem, br_read, ft_live, tgt_live, bl_use, trap_live, call_use_m, fuel, mids_touch, skipped_rev):
    if ((rem is None) or (fuel <= 0)):
        return None
    else:
        ins = head(rem)
        op = head(ins)
        if (al_eq(op, sym("movz")) or al_eq(op, sym("movn"))):
            d = head(tail(ins))
            dbit = xa_be_a64_peep_gbit(d)
            if ((d >= 0) and
                (d <= 25) and
                al_num_eq((br_read & dbit), 0) and
                al_num_eq((mids_touch & dbit), 0) and
                al_num_eq((ft_live & dbit), 0) and
                (not al_num_eq((tgt_live & dbit), 0))):
                return cons(ins, xa_rev_prepend(skipped_rev, tail(rem)))
            else:
                return None
        elif (al_truthy(xa_be_a64_peep_pure_cmp_p(op)) or al_truthy(xa_be_a64_peep_pure_reg_mid_p(ins))):
            ud = xa_be_a64_peep_live_ud(ins, bl_use, trap_live, call_use_m)
            mt = (mids_touch | ((ud & 536870911) | (ud >> 29)))
            return xa_be_a64_peep_sink_find(tail(rem), br_read, ft_live, tgt_live, bl_use, trap_live, call_use_m, al_wrap((fuel - 1)), mt, cons(ins, skipped_rev))
        else:
            return None

# Splice `mov-ins` right after the single leading `(lbl ...)` of forward list `fwd`, returning reversed block instructions.
def xa_be_a64_peep_splice_fwd(fwd, mov_ins, acc):
    if (pairp(fwd) and al_eq(head(head(fwd)), sym("lbl"))):
        return xa_rev_prepend(tail(fwd), cons(mov_ins, cons(head(fwd), acc)))
    else:
        return xa_rev_prepend(fwd, cons(mov_ins, acc))

# First pass of `sink-movz`: strip sinkable `movz`/`movn` from source blocks and collect `tbid -> mov-ins` in `splice-m`.
# Refuses entry block 0, fallthrough targets, multi-label/non-local blocks (`fall-m`), and blocks with no fallthrough successor.
def xa_be_a64_peep_sink_collect(rev_blks, max_bid, lbl_m, lin_m, ref_cnt, fall_m, bl_use, trap_live, call_use_m, splice_m, acc):
    if (rev_blks is None):
        return cons(reverse(acc), splice_m)
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        rins = nth(1, blk)
        succs = nth(4, blk)
        ft_p = nth(6, blk)
        tgt = (
            head(succs)
            if (al_truthy(ft_p) and (bid < max_bid) and pairp(succs) and (tail(succs) is None))
            else None
        )
        tbid = (
            lbl_m.get(tgt)
            if (al_truthy(xa_be_x64_peep_local_lbl_p(tgt)) and al_equal(ref_cnt.get(tgt), 1))
            else None
        )
        if ((not (tbid is None)) and
            (not al_num_eq(tbid, bid)) and
            (not (tbid in fall_m)) and
            (not (tbid in splice_m)) and
            pairp(rins) and
            pairp(tail(rins))):
            br = head(rins)
            br_read = (xa_be_a64_peep_live_ud(br, bl_use, trap_live, call_use_m) & 536870911)
            fl0 = xa_be_a64_peep_lin_ref(lin_m, al_wrap((bid + 1)))
            tl0 = xa_be_a64_peep_lin_ref(lin_m, tbid)
            hit = xa_be_a64_peep_sink_find(tail(rins), br_read, fl0, tl0, bl_use, trap_live, call_use_m, 3, 0, None)
            if (hit is None):
                return xa_be_a64_peep_sink_collect(tail(rev_blks), max_bid, lbl_m, lin_m, ref_cnt, fall_m, bl_use, trap_live, call_use_m, splice_m, cons(blk, acc))
            else:
                nblk = [bid, cons(br, tail(hit)), nth(2, blk), nth(3, blk), succs, nth(5, blk), ft_p]
                return xa_be_a64_peep_sink_collect(tail(rev_blks), max_bid, lbl_m, lin_m, ref_cnt, fall_m, bl_use, trap_live, call_use_m, map_put(splice_m, tbid, head(hit)), cons(nblk, acc))
        else:
            return xa_be_a64_peep_sink_collect(tail(rev_blks), max_bid, lbl_m, lin_m, ref_cnt, fall_m, bl_use, trap_live, call_use_m, splice_m, cons(blk, acc))

# Second pass of `sink-movz`: insert each sunk `movz`/`movn` at the entry of its unique target block.
def xa_be_a64_peep_sink_apply(rev_blks, splice_m, acc):
    if (rev_blks is None):
        return reverse(acc)
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        if (bid in splice_m):
            nrins = xa_be_a64_peep_splice_fwd(reverse(nth(1, blk)), splice_m.get(bid), None)
            nblk = [bid, nrins, nth(2, blk), nth(3, blk), nth(4, blk), nth(5, blk), nth(6, blk)]
            return xa_be_a64_peep_sink_apply(tail(rev_blks), splice_m, cons(nblk, acc))
        else:
            return xa_be_a64_peep_sink_apply(tail(rev_blks), splice_m, cons(blk, acc))

# Sink dead-on-fallthrough `movz`/`movn` across `0..2` pure ops + conditional branch into single-label unique-pred targets.
def xa_be_a64_peep_sink_movz(rev_blks, lbl_m, lin_m, bl_use, trap_live, call_use_m):
    if (rev_blks is None):
        return rev_blks
    else:
        max_bid = nth(0, head(rev_blks))
        bad0 = xa_be_a64_peep_sink_bad_lbls(map_keys(lbl_m), lbl_m, {}, map_put({}, 0, True))
        sc = xa_be_a64_peep_sink_scan(rev_blks, {}, bad0, None)
        if al_truthy(nth(2, sc)):
            return rev_blks
        else:
            col = xa_be_a64_peep_sink_collect(rev_blks, max_bid, lbl_m, lin_m, nth(0, sc), nth(1, sc), bl_use, trap_live, call_use_m, {}, None)
            if al_num_eq(al_len(tail(col)), 0):
                return rev_blks
            else:
                return xa_be_a64_peep_sink_apply(head(col), tail(col), None)

# Global 29-bit fixnum liveness + backward DCE + cross-insn retargeting + dead-temp fusion + movz sinking pass.
# Non-catch `bl`/`blr`/traps keep GC roots `x19..x22` and `x26..x28` live (`477630463`/`477626369`; `rt_gc_entry` scans them); catch adds `x23..x25`.
# `raw-mv-p` keeps `x1..x7` live at every `(ret)` even when `(str-x 31 28 224)` ran earlier in the same block.
def xa_be_a64_peep_dce_retarget_ex(ir, flag_m, call_use_m, raw_mv_p):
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
    bl_use = (536350719 if al_truthy(ladr_p) else 477630463)
    trap_live = (536346625 if al_truthy(ladr_p) else 477626369)
    sp = (
        xa_be_a64_peep_split_blks_ex(
            ir,
            0,
            None,
            None,
            None,
            0,
            0,
            536350719,
            536346625,
            call_use_m,
            raw_mv_p,
            None,
            {},
            None
        )
        if al_truthy(ladr_p)
        else sp0
    )
    rev_blks = nth(0, sp)
    lbl_m = nth(1, sp)
    if (rev_blks is None):
        return ir
    elif ((tail(rev_blks) is None) and (nth(4, head(rev_blks)) is None)):
        return xa_be_a64_peep_bwd_blk(nth(1, head(rev_blks)), nth(5, head(rev_blks)), None, None, bl_use, trap_live, call_use_m, flag_m, True)
    else:
        lin_m = xa_be_a64_peep_live_solve(rev_blks, lbl_m, {}, trap_live, call_use_m, 8)
        rblks1 = (
            rev_blks
            if al_truthy(ladr_p)
            else xa_be_a64_peep_sink_movz(rev_blks, lbl_m, lin_m, bl_use, trap_live, call_use_m)
        )
        return xa_be_a64_peep_bwd_all(rblks1, lbl_m, lin_m, bl_use, trap_live, call_use_m, flag_m, None)

# Fast pre-scan for `[x28+224]` MV-marker CFG pass: returns `(cons has-clr-p x28-escaped-p)`.
def xa_be_a64_mv_prescan(xs, has_clr):
    if (xs is None):
        return cons(has_clr, None)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_eq(op, sym("str-x")) and
            al_equal(nth(1, ins), 31) and
            al_equal(nth(2, ins), 28) and
            al_equal(nth(3, ins), 224)):
            return xa_be_a64_mv_prescan(tail(xs), True)
        elif al_truthy((lambda __xar_k: (al_equal(nth(2, ins), 28) if al_equal(__xar_k, sym("mov-rr")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-i12")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("adds-i")) or al_equal(__xar_k, sym("subs-i")) or al_equal(__xar_k, sym("adds-i12")) or al_equal(__xar_k, sym("subs-i12")) else ((al_equal(nth(2, ins), 28) or al_equal(nth(3, ins), 28)) if al_equal(__xar_k, sym("add-r")) or al_equal(__xar_k, sym("sub-r")) or al_equal(__xar_k, sym("adds-r")) or al_equal(__xar_k, sym("subs-r")) or al_equal(__xar_k, sym("add-ext")) or al_equal(__xar_k, sym("sub-ext")) or al_equal(__xar_k, sym("add-r-lsl")) or al_equal(__xar_k, sym("add-r-lsr")) or al_equal(__xar_k, sym("add-r-asr")) or al_equal(__xar_k, sym("sub-r-lsl")) or al_equal(__xar_k, sym("sub-r-lsr")) or al_equal(__xar_k, sym("sub-r-asr")) else ((al_equal(nth(1, ins), 28) and al_bool((not al_equal(nth(2, ins), 29)))) if al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) else None))))(op)):
            return cons(None, True)
        else:
            return xa_be_a64_mv_prescan(tail(xs), has_clr)

# Split IR into basic blocks `(bid fwd-insns succ-lbls ft-p term-kind)` + `(lbl-m . bad-in-m)` for MV-clear CFG analysis.
# `term-kind`: `'normal`, `'ret`, `'ext-jmp`, `'brk`, `'br`.
def xa_be_a64_mv_split(xs, bid, cur_rev, cur_nonlbl, lbl_m, bad_m, acc):
    if (xs is None):
        acc1 = (acc if (cur_rev is None) else cons([bid, reverse(cur_rev), None, None, sym("ext-jmp")], acc))
        return [reverse(acc1), lbl_m, bad_m]
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            l = nth(1, ins)
            bm1 = (map_put(bad_m, l, True) if (not al_truthy(xa_be_x64_peep_local_lbl_p(l))) else bad_m)
            if al_truthy(cur_nonlbl):
                nbid = al_wrap((bid + 1))
                return xa_be_a64_mv_split(r1, nbid, [ins], None, map_put(lbl_m, l, nbid), bm1, cons([bid, reverse(cur_rev), None, True, sym("normal")], acc))
            else:
                return xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), None, map_put(lbl_m, l, bid), bm1, acc)
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            return xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, reverse(cons(ins, cur_rev)), [nth(1, ins)], None, sym("normal")], acc))
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            tgt = (
                nth(3, ins)
                if (al_eq(op, sym("tbz")) or
                    al_eq(op, sym("tbz-far")) or
                    al_eq(op, sym("tbnz")) or
                    al_eq(op, sym("tbnz-far")))
                else nth(2, ins)
            )
            return xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, reverse(cons(ins, cur_rev)), [tgt], True, sym("normal")], acc))
        elif al_equal(__xar_case_k, sym("ret")):
            return xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, reverse(cons(ins, cur_rev)), None, None, sym("ret")], acc))
        elif al_equal(__xar_case_k, sym("brk")):
            return xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, reverse(cons(ins, cur_rev)), None, None, sym("brk")], acc))
        elif al_equal(__xar_case_k, sym("br")):
            return xa_be_a64_mv_split(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, reverse(cons(ins, cur_rev)), None, None, sym("br")], acc))
        elif al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")):
            return xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), True, lbl_m, map_put(bad_m, nth(2, ins), True), acc)
        elif al_equal(__xar_case_k, sym("adr-str-x")):
            return xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), True, lbl_m, map_put(bad_m, nth(3, ins), True), acc)
        elif al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            return xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), True, lbl_m, map_put(bad_m, nth(1, ins), True), acc)
        else:
            return xa_be_a64_mv_split(r1, bid, cons(ins, cur_rev), True, lbl_m, bad_m, acc)

# Check whether `ins` is a non-frame store that conservatively clears forward `mvclr`.
def xa_be_a64_mv_nonfp_store_p(ins):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")) or al_equal(__xar_case_k, sym("stlr-x")) or al_equal(__xar_case_k, sym("stlr-w")) or al_equal(__xar_case_k, sym("stlr-h")) or al_equal(__xar_case_k, sym("stlr-b")) or al_equal(__xar_case_k, sym("stlxr-x")) or al_equal(__xar_case_k, sym("stlxr-w")) or al_equal(__xar_case_k, sym("stlxr-h")) or al_equal(__xar_case_k, sym("stlxr-b")):
        return al_bool((not al_equal(nth(2, ins), 29)))
    elif al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")) or al_equal(__xar_case_k, sym("adr-str-x")):
        return True
    elif al_equal(__xar_case_k, sym("stp-off")) or al_equal(__xar_case_k, sym("stp-d-off")) or al_equal(__xar_case_k, sym("stp-q-off")):
        return al_bool((not al_equal(nth(3, ins), 29)))
    else:
        return None

# Check whether any leading `(lbl ...)` of `fwd` is marked in `bad-m`.
def xa_be_a64_mv_leading_bad_p(fwd, bad_m):
    if ((fwd is None) or (not al_eq(head(head(fwd)), sym("lbl")))):
        return None
    elif (nth(1, head(fwd)) in bad_m):
        return True
    else:
        return xa_be_a64_mv_leading_bad_p(tail(fwd), bad_m)

# Check whether all predecessors of `bid` currently have `out[pred] == t`.
def xa_be_a64_mv_all_preds_t_p(ps, out_m):
    if (ps is None):
        return True
    elif (not al_truthy(out_m.get(head(ps)))):
        return None
    else:
        return xa_be_a64_mv_all_preds_t_p(tail(ps), out_m)

# Initialize forward `mvclr` in/out maps optimistically (`t` for non-entry blocks with >=1 pred, else `nil`).
def xa_be_a64_mv_fwd_init(sums, preds_m, bad_bids, in_m, out_m):
    if (sums is None):
        return cons(in_m, out_m)
    else:
        s = head(sums)
        bid = nth(0, s)
        v_in = (al_bool((not (bid in bad_bids))) and pairp(preds_m.get(bid)))
        v_out = (nth(2, s) if al_truthy(v_in) else nth(1, s))
        return xa_be_a64_mv_fwd_init(tail(sums), preds_m, bad_bids, map_put(in_m, bid, v_in), map_put(out_m, bid, v_out))

# One forward monotone sweep updating `in-m` and `out-m`, returning `(list changed-p in-m out-m)`.
def xa_be_a64_mv_fwd_sweep(sums, preds_m, bad_bids, in_m, out_m, chg):
    if (sums is None):
        return [chg, in_m, out_m]
    else:
        s = head(sums)
        bid = nth(0, s)
        old_in = in_m.get(bid)
        new_in = (
            (xa_be_a64_mv_all_preds_t_p(preds_m.get(bid), out_m) if pairp(preds_m.get(bid)) else None)
            if (not (bid in bad_bids))
            else None
        )
        new_out = (nth(2, s) if al_truthy(new_in) else nth(1, s))
        old_out = out_m.get(bid)
        if (al_eq(old_in, new_in) and al_eq(old_out, new_out)):
            return xa_be_a64_mv_fwd_sweep(tail(sums), preds_m, bad_bids, in_m, out_m, chg)
        else:
            return xa_be_a64_mv_fwd_sweep(tail(sums), preds_m, bad_bids, map_put(in_m, bid, new_in), map_put(out_m, bid, new_out), True)

# Iterate forward `mvclr` fixpoint up to `iters` sweeps, falling back safely to all-nil on non-convergence.
def xa_be_a64_mv_fwd_solve(sums, preds_m, bad_bids, in_m, out_m, iters):
    if (iters <= 0):
        return {}
    else:
        r = xa_be_a64_mv_fwd_sweep(sums, preds_m, bad_bids, in_m, out_m, None)
        if (not al_truthy(nth(0, r))):
            return nth(1, r)
        else:
            return xa_be_a64_mv_fwd_solve(sums, preds_m, bad_bids, nth(1, r), nth(2, r), al_wrap((iters - 1)))

# Backward `[x28+224]` liveness transfer across one reversed instruction list; drops dead `(str-x 31 28 224)` when `rewrite-p`.
def xa_be_a64_mv_bwd_blk(rev_insns, live, sv_m, rewrite_p, out):
    if (rev_insns is None):
        return cons(live, out)
    else:
        ins = head(rev_insns)
        op = head(ins)
        if (al_eq(op, sym("str-x")) and al_equal(nth(2, ins), 28) and al_equal(nth(3, ins), 224)):
            is_clr = al_equal(nth(1, ins), 31)
            if (al_truthy(rewrite_p) and al_truthy(is_clr) and (not al_truthy(live))):
                return xa_be_a64_mv_bwd_blk(tail(rev_insns), None, sv_m, rewrite_p, out)
            else:
                return xa_be_a64_mv_bwd_blk(tail(rev_insns), None, sv_m, rewrite_p, (cons(ins, out) if al_truthy(rewrite_p) else out))
        elif (al_eq(op, sym("stur-x")) and al_equal(nth(2, ins), 28) and al_equal(nth(3, ins), 224)):
            return xa_be_a64_mv_bwd_blk(tail(rev_insns), None, sv_m, rewrite_p, (cons(ins, out) if al_truthy(rewrite_p) else out))
        elif ((al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x"))) and
            al_equal(nth(2, ins), 28) and
            al_equal(nth(3, ins), 224)):
            return xa_be_a64_mv_bwd_blk(tail(rev_insns), True, sv_m, rewrite_p, (cons(ins, out) if al_truthy(rewrite_p) else out))
        elif (al_eq(op, sym("ldp-off")) and
            al_equal(nth(3, ins), 28) and
            (al_equal(nth(4, ins), 28) or al_equal(nth(4, ins), 27))):
            return xa_be_a64_mv_bwd_blk(tail(rev_insns), True, sv_m, rewrite_p, (cons(ins, out) if al_truthy(rewrite_p) else out))
        elif al_eq(op, sym("bl")):
            tgt = nth(1, ins)
            nlive = (None if al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt)) else (None if (al_truthy(xa_be_a64_peep_rt_sv_p(tgt)) or
                ((not (sv_m is None)) and (not al_eq(sv_m, True)) and (tgt in sv_m))) else (live if (stringp(tgt) and al_truthy(xa_be_a64_str_pfx_p(tgt, "xfn_"))) else True)))
            return xa_be_a64_mv_bwd_blk(tail(rev_insns), nlive, sv_m, rewrite_p, (cons(ins, out) if al_truthy(rewrite_p) else out))
        elif (al_eq(op, sym("blr")) or al_eq(op, sym("svc"))):
            return xa_be_a64_mv_bwd_blk(tail(rev_insns), True, sv_m, rewrite_p, (cons(ins, out) if al_truthy(rewrite_p) else out))
        else:
            return xa_be_a64_mv_bwd_blk(tail(rev_insns), live, sv_m, rewrite_p, (cons(ins, out) if al_truthy(rewrite_p) else out))

# Read one block's 1-bit `[x28+224]` live-in boolean from either a dense `i64-vec` or sparse map.
# local
def xa_be_a64_mv_lin_p(lin_tbl, bid):
    if mapp(lin_tbl):
        return al_bool((not (lin_tbl.get(bid) is None)))
    else:
        return (
            al_bool((bid >= 0)) and
            (al_bool((bid < al_len(lin_tbl))) and al_bool((not al_num_eq(al_vec_ref(lin_tbl, bid), 0))))
        )

# Compute backward `[x28+224]` `live-out` for one block.
def xa_be_a64_mv_bwd_lout(blk, lbl_m, lin_m):
    tk = nth(4, blk)
    if al_eq(tk, sym("brk")):
        return None
    elif (al_eq(tk, sym("ret")) or al_eq(tk, sym("ext-jmp")) or al_eq(tk, sym("br"))):
        return True
    else:
        ft_live = (xa_be_a64_mv_lin_p(lin_m, al_wrap((nth(0, blk) + 1))) if al_truthy(nth(3, blk)) else None)
        succs = nth(2, blk)
        if (succs is None):
            return ft_live
        else:
            tbid = lbl_m.get(head(succs))
            if (not (tbid is None)):
                return (ft_live if al_truthy(ft_live) else xa_be_a64_mv_lin_p(lin_m, tbid))
            elif al_truthy(xa_be_a64_peep_noreturn_trap_p(head(succs))):
                return ft_live
            else:
                return True

# Single-pass split for MV-clear CFG analysis storing reversed per-block instructions to avoid repeated `reverse`.
# Each block is `(bid rev-insns succ-lbls ft-p term-kind)`.
# local
def xa_be_a64_mv_split_rev(xs, bid, cur_rev, cur_nonlbl, lbl_m, bad_m, acc):
    if (xs is None):
        acc1 = (acc if (cur_rev is None) else cons([bid, cur_rev, None, None, sym("ext-jmp")], acc))
        return [acc1, lbl_m, bad_m]
    else:
        ins = head(xs)
        r1 = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            l = head(tail(ins))
            bm1 = (map_put(bad_m, l, True) if (not al_truthy(xa_be_x64_peep_local_lbl_p(l))) else bad_m)
            if al_truthy(cur_nonlbl):
                nbid = al_wrap((bid + 1))
                return xa_be_a64_mv_split_rev(r1, nbid, [ins], None, map_put(lbl_m, l, nbid), bm1, cons([bid, cur_rev, None, True, sym("normal")], acc))
            else:
                return xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), None, map_put(lbl_m, l, bid), bm1, acc)
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            return xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, cons(ins, cur_rev), [head(tail(ins))], None, sym("normal")], acc))
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")):
            tgt = (
                nth(3, ins)
                if (al_eq(op, sym("tbz")) or
                    al_eq(op, sym("tbz-far")) or
                    al_eq(op, sym("tbnz")) or
                    al_eq(op, sym("tbnz-far")))
                else nth(2, ins)
            )
            return xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, cons(ins, cur_rev), [tgt], True, sym("normal")], acc))
        elif al_equal(__xar_case_k, sym("ret")):
            return xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, cons(ins, cur_rev), None, None, sym("ret")], acc))
        elif al_equal(__xar_case_k, sym("brk")):
            return xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, cons(ins, cur_rev), None, None, sym("brk")], acc))
        elif al_equal(__xar_case_k, sym("br")):
            return xa_be_a64_mv_split_rev(r1, al_wrap((bid + 1)), None, None, lbl_m, bad_m, cons([bid, cons(ins, cur_rev), None, None, sym("br")], acc))
        elif al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")):
            return xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), True, lbl_m, map_put(bad_m, nth(2, ins), True), acc)
        elif al_equal(__xar_case_k, sym("adr-str-x")):
            return xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), True, lbl_m, map_put(bad_m, nth(3, ins), True), acc)
        elif al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            return xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), True, lbl_m, map_put(bad_m, head(tail(ins)), True), acc)
        else:
            return xa_be_a64_mv_split_rev(r1, bid, cons(ins, cur_rev), True, lbl_m, bad_m, acc)

# Check whether any leading `(lbl ...)` of reversed block `rev-insns` (at the tail of `rev-insns`) is in `bad-m`.
# Walk `rev-insns` once from end to start, recording the last-seen label badness and the first non-id forward effect:
# returns `(list has-bad-lbl fwd-eff has-clr-p)` where `fwd-eff` is `'t`, `'nil`, or `'id`.
# local
def xa_be_a64_mv_rev_summary(rins, bad_m, sv_m, eff, has_clr):
    if (rins is None):
        return [None, eff, has_clr]
    else:
        ins = head(rins)
        op = head(ins)
        if al_eq(op, sym("lbl")):
            if (head(tail(ins)) in bad_m):
                return [True, eff, has_clr]
            else:
                return xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, eff, has_clr)
        elif (al_eq(op, sym("str-x")) and
            al_equal(head(tail(ins)), 31) and
            al_equal(nth(2, ins), 28) and
            al_equal(nth(3, ins), 224)):
            return xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, (True if al_eq(eff, sym("id")) else eff), True)
        elif (not al_eq(eff, sym("id"))):
            return xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, eff, has_clr)
        elif al_eq(op, sym("bl")):
            tgt = head(tail(ins))
            ne = (
                True
                if (al_truthy(xa_be_a64_peep_rt_sv_p(tgt)) or
                    ((not (sv_m is None)) and (not al_eq(sv_m, True)) and (tgt in sv_m)))
                else None
            )
            return xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, ne, has_clr)
        elif (al_eq(op, sym("blr")) or al_eq(op, sym("svc")) or al_truthy(xa_be_a64_mv_nonfp_store_p(ins))):
            return xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, None, has_clr)
        else:
            return xa_be_a64_mv_rev_summary(tail(rins), bad_m, sv_m, eff, has_clr)

# Forward MV-marker rewrite returning reversed block instructions directly (avoids double `reverse`).
# local
def xa_be_a64_mv_fwd_blk_rev(insns, mv, sv_m, acc):
    if (insns is None):
        return acc
    else:
        ins = head(insns)
        op = head(ins)
        if (al_eq(op, sym("str-x")) and
            al_equal(head(tail(ins)), 31) and
            al_equal(nth(2, ins), 28) and
            al_equal(nth(3, ins), 224)):
            if al_truthy(mv):
                return xa_be_a64_mv_fwd_blk_rev(tail(insns), True, sv_m, acc)
            else:
                return xa_be_a64_mv_fwd_blk_rev(tail(insns), True, sv_m, cons(ins, acc))
        elif al_eq(op, sym("bl")):
            tgt = head(tail(ins))
            mv1 = al_or(
                xa_be_a64_peep_rt_sv_p(tgt),
                lambda: (
                    al_bool((not (sv_m is None))) and
                    (al_bool((not al_eq(sv_m, True))) and al_bool((tgt in sv_m)))
                )
            )
            return xa_be_a64_mv_fwd_blk_rev(tail(insns), mv1, sv_m, cons(ins, acc))
        elif (al_eq(op, sym("blr")) or al_eq(op, sym("svc")) or al_truthy(xa_be_a64_mv_nonfp_store_p(ins))):
            return xa_be_a64_mv_fwd_blk_rev(tail(insns), None, sv_m, cons(ins, acc))
        else:
            return xa_be_a64_mv_fwd_blk_rev(tail(insns), mv, sv_m, cons(ins, acc))

# Build forward summaries, predecessor map, conservative `bad-bids`, and `has-clr` block set in one pass over `rev-blks`.
# local
def xa_be_a64_mv_fwd_prep(rev_blks, lbl_m, bad_m, sv_m, preds_m, bad_bids, clr_m, sums):
    if (rev_blks is None):
        return [preds_m, bad_bids, sums, clr_m]
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        rins = nth(1, blk)
        succs = nth(2, blk)
        ft_p = nth(3, blk)
        sum_2 = xa_be_a64_mv_rev_summary(rins, bad_m, sv_m, sym("id"), None)
        bad_lbl_p = nth(0, sum_2)
        eff = nth(1, sum_2)
        has_clr = nth(2, sum_2)
        r0 = al_eq(eff, True)
        r1 = al_bool((not al_eq(eff, None)))
        bb1 = (map_put(bad_bids, bid, True) if (al_num_eq(bid, 0) or al_truthy(bad_lbl_p)) else bad_bids)
        cm1 = (map_put(clr_m, bid, True) if al_truthy(has_clr) else clr_m)
        pm1 = (
            (lambda nb: map_put(preds_m, nb, cons(bid, preds_m.get(nb))))(al_wrap((bid + 1)))
            if al_truthy(ft_p)
            else preds_m
        )
        pm2 = (
            (
                lambda tbid:
                    (pm1 if (tbid is None) else map_put(pm1, tbid, cons(bid, pm1.get(tbid))))
            )(lbl_m.get(head(succs)))
            if pairp(succs)
            else pm1
        )
        return xa_be_a64_mv_fwd_prep(tail(rev_blks), lbl_m, bad_m, sv_m, pm2, bb1, cm1, cons([bid, r0, r1], sums))

# Rewrite `rev-blks` forward only on blocks present in `clr-m` (containing `(str-x 31 28 224)`), keeping reversed insns.
# local
def xa_be_a64_mv_fwd_rewrite_rev(rev_blks, in_m, clr_m, sv_m, acc):
    if (rev_blks is None):
        return reverse(acc)
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        if (not (bid in clr_m)):
            return xa_be_a64_mv_fwd_rewrite_rev(tail(rev_blks), in_m, clr_m, sv_m, cons(blk, acc))
        else:
            nrins = xa_be_a64_mv_fwd_blk_rev(reverse(nth(1, blk)), al_bool((not (in_m.get(bid) is None))), sv_m, None)
            nblk = [bid, nrins, nth(2, blk), nth(3, blk), nth(4, blk)]
            return xa_be_a64_mv_fwd_rewrite_rev(tail(rev_blks), in_m, clr_m, sv_m, cons(nblk, acc))

# Summarize one reversed block's backward `[x28+224]` liveness transfer as `'live`, `'dead`, or `'pass`.
# local
def xa_be_a64_mv_bwd_blk_eff(rev_insns, st, sv_m):
    if (rev_insns is None):
        return st
    else:
        ins = head(rev_insns)
        op = head(ins)
        if (al_eq(op, sym("str-x")) and al_equal(nth(2, ins), 28) and al_equal(nth(3, ins), 224)):
            return xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("dead"), sv_m)
        elif (al_eq(op, sym("stur-x")) and al_equal(nth(2, ins), 28) and al_equal(nth(3, ins), 224)):
            return xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("dead"), sv_m)
        elif ((al_eq(op, sym("ldr-x")) or al_eq(op, sym("ldur-x"))) and
            al_equal(nth(2, ins), 28) and
            al_equal(nth(3, ins), 224)):
            return xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("live"), sv_m)
        elif (al_eq(op, sym("ldp-off")) and
            al_equal(nth(3, ins), 28) and
            (al_equal(nth(4, ins), 28) or al_equal(nth(4, ins), 27))):
            return xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("live"), sv_m)
        elif al_eq(op, sym("bl")):
            tgt = head(tail(ins))
            nst = (sym("dead") if al_truthy(xa_be_a64_peep_noreturn_trap_p(tgt)) else (sym("dead") if (al_truthy(xa_be_a64_peep_rt_sv_p(tgt)) or
                ((not (sv_m is None)) and (not al_eq(sv_m, True)) and (tgt in sv_m))) else (st if (stringp(tgt) and al_truthy(xa_be_a64_str_pfx_p(tgt, "xfn_"))) else sym("live"))))
            return xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), nst, sv_m)
        elif (al_eq(op, sym("blr")) or al_eq(op, sym("svc"))):
            return xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), sym("live"), sv_m)
        else:
            return xa_be_a64_mv_bwd_blk_eff(tail(rev_insns), st, sv_m)

# Precompute backward liveness summaries `(bid eff ft-bid tgt-bid const-lout)` once per block before fixpoint sweeps.
# local
def xa_be_a64_mv_bwd_prep(rev_blks, lbl_m, sv_m, acc):
    if (rev_blks is None):
        return reverse(acc)
    else:
        blk = head(rev_blks)
        bid = nth(0, blk)
        eff = xa_be_a64_mv_bwd_blk_eff(nth(1, blk), sym("pass"), sv_m)
        tk = nth(4, blk)
        ft_bid = (al_wrap((bid + 1)) if (al_eq(tk, sym("normal")) and al_truthy(nth(3, blk))) else -1)
        succs = nth(2, blk)
        tbid0 = (lbl_m.get(head(succs)) if (al_eq(tk, sym("normal")) and pairp(succs)) else None)
        tgt_bid = (-1 if (tbid0 is None) else tbid0)
        const_lout = (None if al_eq(tk, sym("brk")) else (True if (al_eq(tk, sym("ret")) or al_eq(tk, sym("ext-jmp")) or al_eq(tk, sym("br"))) else (True if (pairp(succs) and
            (tbid0 is None) and
            (not al_truthy(xa_be_a64_peep_noreturn_trap_p(head(succs))))) else None)))
        return xa_be_a64_mv_bwd_prep(tail(rev_blks), lbl_m, sv_m, cons([bid, eff, ft_bid, tgt_bid, const_lout], acc))

# One backward sweep over precomputed block summaries without rescanning or reversing block instructions.
# local
def xa_be_a64_mv_bwd_sweep_sum(bsums, lin_m, chg):
    if (bsums is None):
        return cons(chg, lin_m)
    else:
        bs = head(bsums)
        bid = nth(0, bs)
        eff = nth(1, bs)
        nlin = (True if al_eq(eff, sym("live")) else (None if al_eq(eff, sym("dead")) else (True if al_truthy(nth(4, bs)) else (
            lambda fb, tb:
                (
                    (al_bool((fb >= 0)) and al_bool((not (lin_m.get(fb) is None)))) or
                    (al_bool((tb >= 0)) and al_bool((not (lin_m.get(tb) is None))))
                )
        )(nth(2, bs), nth(3, bs)))))
        old = al_bool((not (lin_m.get(bid) is None)))
        if al_eq(old, nlin):
            return xa_be_a64_mv_bwd_sweep_sum(tail(bsums), lin_m, chg)
        else:
            return xa_be_a64_mv_bwd_sweep_sum(tail(bsums), map_put(lin_m, bid, nlin), True)

# Single tail-recursive dense backward `[x28+224]` liveness solver updating `!i64-vec` `lv` in place.
# local
# !unique: lv: !i64-vec
def xa_be_a64_mv_bwd_dense(cur, bsums, lv: list[int], nb, iters, chg):
    if (cur is None):
        if (not al_truthy(chg)):
            return lv
        elif (iters <= 1):
            return None
        else:
            return xa_be_a64_mv_bwd_dense(bsums, bsums, lv, nb, al_wrap((iters - 1)), None)
    else:
        bs = head(cur)
        bid = nth(0, bs)
        eff = nth(1, bs)
        nval = (1 if al_eq(eff, sym("live")) else (0 if al_eq(eff, sym("dead")) else (1 if al_truthy(nth(4, bs)) else (
            lambda fb, tb:
                (
                    1
                    if (((fb >= 0) and (fb < nb) and (not al_num_eq(al_vec_ref(lv, fb), 0))) or
                        ((tb >= 0) and (tb < nb) and (not al_num_eq(al_vec_ref(lv, tb), 0))))
                    else 0
                )
        )(nth(2, bs), nth(3, bs)))))
        old = al_vec_ref(lv, bid)
        if al_num_eq(old, nval):
            return xa_be_a64_mv_bwd_dense(tail(cur), bsums, lv, nb, iters, chg)
        else:
            return xa_be_a64_mv_bwd_dense(tail(cur), bsums, i64_vec_set(lv, bid, nval), nb, iters, True)

# Solve backward `[x28+224]` liveness fixpoint over precomputed summaries (dense `!i64-vec` for `<= 256` blocks).
# local
def xa_be_a64_mv_bwd_solve_sum(bsums, lin_m, iters):
    nb = (0 if (bsums is None) else al_wrap((head(head(bsums)) + 1)))
    if (iters <= 0):
        return None
    elif ((nb > 0) and (nb <= 256) and al_num_eq(al_len(lin_m), 0)):
        return xa_be_a64_mv_bwd_dense(bsums, bsums, ([0] * nb), nb, iters, None)
    else:
        r = xa_be_a64_mv_bwd_sweep_sum(bsums, lin_m, None)
        if (not al_truthy(head(r))):
            return tail(r)
        else:
            return xa_be_a64_mv_bwd_solve_sum(bsums, tail(r), al_wrap((iters - 1)))

# Rewrite all reversed blocks backward dropping dead `(str-x 31 28 224)` directly onto forward accumulator `acc`.
# local
def xa_be_a64_mv_bwd_emit_rev(rev_blks, lbl_m, lin_m, sv_m, acc):
    if (rev_blks is None):
        return acc
    else:
        blk = head(rev_blks)
        lout = xa_be_a64_mv_bwd_lout(blk, lbl_m, lin_m)
        res = xa_be_a64_mv_bwd_blk(nth(1, blk), lout, sv_m, True, acc)
        return xa_be_a64_mv_bwd_emit_rev(tail(rev_blks), lbl_m, lin_m, sv_m, tail(res))

# Flatten reversed blocks (each holding reversed instructions) directly onto forward accumulator `acc`.
# local
def xa_be_a64_mv_flatten_rev(rev_blks, acc):
    if (rev_blks is None):
        return acc
    else:
        return xa_be_a64_mv_flatten_rev(tail(rev_blks), xa_rev_prepend(nth(1, head(rev_blks)), acc))

# Forward + backward CFG elimination of redundant and dead `[x28+224]` MV-marker clears (`str xzr, [x28, #224]`).
def xa_be_a64_peep_mvclr_opt(ir, sv_m):
    ps = xa_be_a64_mv_prescan(ir, None)
    if ((not al_truthy(head(ps))) or al_truthy(tail(ps))):
        return ir
    else:
        sp = xa_be_a64_mv_split_rev(ir, 0, None, None, {}, {}, None)
        rev_blks = nth(0, sp)
        lbl_m = nth(1, sp)
        bad_m = nth(2, sp)
        if (rev_blks is None):
            return ir
        else:
            fp = xa_be_a64_mv_fwd_prep(rev_blks, lbl_m, bad_m, sv_m, {}, {}, {}, None)
            preds_m = nth(0, fp)
            bad_bids = nth(1, fp)
            sums = nth(2, fp)
            clr_m = nth(3, fp)
            fi = xa_be_a64_mv_fwd_init(sums, preds_m, bad_bids, {}, {})
            fin_m = xa_be_a64_mv_fwd_solve(sums, preds_m, bad_bids, head(fi), tail(fi), 10)
            rev_blks1 = xa_be_a64_mv_fwd_rewrite_rev(rev_blks, fin_m, clr_m, sv_m, None)
            bsums = xa_be_a64_mv_bwd_prep(rev_blks1, lbl_m, sv_m, None)
            lin_m = xa_be_a64_mv_bwd_solve_sum(bsums, {}, 10)
            if (lin_m is None):
                return xa_be_a64_mv_flatten_rev(rev_blks1, None)
            else:
                return xa_be_a64_mv_bwd_emit_rev(rev_blks1, lbl_m, lin_m, sv_m, None)

# Recognize a short, side-effect-free loop test followed by the fallthrough body label.
def xa_be_a64_peep_loop_test(xs, fuel, rev_test):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        rest = tail(xs)
        exit_lbl = xa_be_a64_peep_br_tgt(ins)
        if (al_truthy(xa_be_x64_peep_local_lbl_p(exit_lbl)) and
            pairp(rest) and
            al_eq(head(head(rest)), sym("lbl")) and
            al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, head(rest)))) and
            (not al_truthy(xa_be_a64_peep_leading_lbl_p(rest, exit_lbl)))):
            back = xa_be_a64_peep_invert_br(ins, nth(1, head(rest)))
            if (back is None):
                return None
            else:
                return [rev_test, back, exit_lbl, rest]
        elif ((fuel > 0) and al_truthy(xa_be_a64_peep_pure_cmp_p(head(ins)))):
            return xa_be_a64_peep_loop_test(rest, al_wrap((fuel - 1)), cons(ins, rev_test))
        else:
            return None

# Find a nearby backedge to the test whose new fallthrough is the original exit.
def xa_be_a64_peep_loop_latch(xs, hdr, exit_lbl, fuel, rev_body):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        rest = tail(xs)
        if (al_eq(op, sym("b")) and
            al_equal(nth(1, ins), hdr) and
            al_truthy(xa_be_a64_peep_leading_lbl_p(rest, exit_lbl))):
            return cons(rev_body, rest)
        elif (al_eq(op, sym("align8")) or
            al_eq(op, sym("align16")) or
            al_eq(op, sym("align32")) or
            al_eq(op, sym("zeros")) or
            al_eq(op, sym("u64-lbl")) or
            al_eq(op, sym("addr")) or
            al_eq(op, sym("u32")) or
            al_eq(op, sym("u64")) or
            (al_eq(op, sym("lbl")) and (not al_truthy(xa_be_x64_peep_local_lbl_p(nth(1, ins)))))):
            return None
        else:
            return xa_be_a64_peep_loop_latch(rest, hdr, exit_lbl, al_wrap((fuel - 1)), cons(ins, rev_body))

# Zero-alloc prescan checking whether `xs` contains any rotatable loop header before copying.
# local
def xa_be_a64_peep_has_rot_loop_p(xs):
    if (xs is None):
        return None
    else:
        ins = head(xs)
        rest = tail(xs)
        if (al_eq(head(ins), sym("lbl")) and
            al_truthy((
                lambda hdr:
                    (
                        (
                            lambda test:
                                (
                                    al_bool((not (test is None))) and
                                    (
                                        al_bool((not al_equal(hdr, nth(2, test)))) and
                                        al_bool((not (xa_be_a64_peep_loop_latch(nth(3, test), hdr, nth(2, test), 96, None) is None)))
                                    )
                                )
                        )(xa_be_a64_peep_loop_test(rest, 2, None))
                        if al_truthy(xa_be_x64_peep_local_lbl_p(hdr))
                        else None
                    )
            )(head(tail(ins))))):
            return True
        else:
            return xa_be_a64_peep_has_rot_loop_p(rest)

# Rewrite loop headers to their latches after confirming at least one loop qualifies.
# local
def xa_be_a64_peep_rotate_loops_go(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        rest = tail(xs)
        hdr = (head(tail(ins)) if al_eq(head(ins), sym("lbl")) else None)
        test = (
            xa_be_a64_peep_loop_test(rest, 2, None)
            if al_truthy(xa_be_x64_peep_local_lbl_p(hdr))
            else None
        )
        exit_lbl = (None if (test is None) else nth(2, test))
        latch = (
            None
            if ((test is None) or al_equal(hdr, exit_lbl))
            else xa_be_a64_peep_loop_latch(nth(3, test), hdr, exit_lbl, 96, None)
        )
        if (latch is None):
            return xa_be_a64_peep_rotate_loops_go(rest, cons(ins, acc))
        else:
            prev = (None if (acc is None) else head(head(acc)))
            entry = (
                acc
                if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("br")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("brk")) else None))(prev))
                else cons([sym("b"), hdr], acc)
            )
            body = xa_append_fast(head(latch), entry)
            end = cons(nth(1, test), xa_append_fast(nth(0, test), cons(ins, body)))
            return xa_be_a64_peep_rotate_loops_go(tail(latch), end)

# Move the header to its latch: initial entry jumps to the same test, while a body iteration falls into it.
# The loop's taken edge still tests the same values; no instruction, frame transition or safepoint is duplicated.
def xa_be_a64_peep_rotate_loops(xs, acc):
    if ((acc is None) and (not al_truthy(xa_be_a64_peep_has_rot_loop_p(xs)))):
        return xs
    else:
        return xa_be_a64_peep_rotate_loops_go(xs, acc)

# Traverse dense blocks with a visited bitmap; the unknown destination of an indirect branch is handled by the caller.
# local
# !unique: bits: !i64-vec
def xa_be_a64_peep_reach_bits(wl, blk_v, nb, lbl_m, bits: list[int], nseen):
    if (wl is None):
        return cons(nseen, bits)
    else:
        bid = head(wl)
        rem = tail(wl)
        word = (bid >> 5)
        mask = al_wrap((1 << ((bid & 31) & 63)))
        if ((bid >= nb) or (not al_num_eq((al_vec_ref(bits, word) & mask), 0))):
            return xa_be_a64_peep_reach_bits(rem, blk_v, nb, lbl_m, bits, nseen)
        else:
            blk = al_vec_ref(blk_v, bid)
            succs = nth(2, blk)
            w1 = (cons(al_wrap((bid + 1)), rem) if al_truthy(nth(3, blk)) else rem)
            tbid = (None if (succs is None) else lbl_m.get(head(succs)))
            w2 = (w1 if (tbid is None) else cons(tbid, w1))
            return xa_be_a64_peep_reach_bits(w2, blk_v, nb, lbl_m, i64_vec_set(bits, word, (al_vec_ref(bits, word) | mask)), al_wrap((nseen + 1)))

# Collect roots (entry, public labels, address-taken labels) or bail out on an indirect branch.
# local
def xa_be_a64_peep_dead_roots(blks, bad_m, roots):
    if (blks is None):
        return roots
    elif al_eq(nth(4, head(blks)), sym("br")):
        return None
    else:
        blk = head(blks)
        bid = nth(0, blk)
        root_p = (True if al_num_eq(bid, 0) else xa_be_a64_mv_leading_bad_p(nth(1, blk), bad_m))
        return xa_be_a64_peep_dead_roots(tail(blks), bad_m, (cons(bid, roots) if al_truthy(root_p) else roots))

# Reassemble only marked blocks, preserving their original instruction order.
# local
def xa_be_a64_peep_emit_reach(blks, bits, acc):
    if (blks is None):
        return acc
    else:
        blk = head(blks)
        bid = head(blk)
        live = (al_vec_ref(bits, (bid >> 5)) & al_wrap((1 << ((bid & 31) & 63))))
        return xa_be_a64_peep_emit_reach(tail(blks), bits, (acc if al_num_eq(live, 0) else xa_append_fast(nth(1, blk), acc)))

# Single-pass inductive reachability proof: if every block after an unconditional terminator starts with a
# non-local label or a label already targeted by an earlier (hence reachable) block, all blocks are reachable.
# `after-st`: `nil` (normal), `'term` (after unconditional terminator), `'lbl-bad` (unreferenced local lbl after term), `'lbl-ok`.
# local
def xa_be_a64_ddb_all_reach_p(xs, after_st, fwd_refs):
    if (xs is None):
        return al_bool((not al_eq(after_st, sym("lbl-bad"))))
    else:
        ins = head(xs)
        rest = tail(xs)
        op = head(ins)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            l = head(tail(ins))
            nst = (None if (after_st is None) else (sym("lbl-ok") if al_eq(after_st, sym("lbl-ok")) else (sym("lbl-ok") if ((not al_truthy(xa_be_x64_peep_local_lbl_p(l))) or (l in fwd_refs)) else sym("lbl-bad"))))
            return xa_be_a64_ddb_all_reach_p(rest, nst, fwd_refs)
        elif al_equal(__xar_case_k, sym("br")):
            return True
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")):
            if (al_eq(after_st, sym("term")) or al_eq(after_st, sym("lbl-bad"))):
                return None
            else:
                l = head(tail(ins))
                return xa_be_a64_ddb_all_reach_p(rest, sym("term"), (fwd_refs if (l in fwd_refs) else map_put(fwd_refs, l, True)))
        elif al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")):
            if (al_eq(after_st, sym("term")) or al_eq(after_st, sym("lbl-bad"))):
                return None
            else:
                return xa_be_a64_ddb_all_reach_p(rest, sym("term"), fwd_refs)
        elif al_equal(__xar_case_k, sym("bcond")) or al_equal(__xar_case_k, sym("bcond-far")) or al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("cbnz-far")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")) or al_equal(__xar_case_k, sym("adr-ldr-x")):
            if (al_eq(after_st, sym("term")) or al_eq(after_st, sym("lbl-bad"))):
                return None
            else:
                l = nth(2, ins)
                return xa_be_a64_ddb_all_reach_p(rest, None, (fwd_refs if (l in fwd_refs) else map_put(fwd_refs, l, True)))
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("tbnz-far")) or al_equal(__xar_case_k, sym("adr-str-x")):
            if (al_eq(after_st, sym("term")) or al_eq(after_st, sym("lbl-bad"))):
                return None
            else:
                l = nth(3, ins)
                return xa_be_a64_ddb_all_reach_p(rest, None, (fwd_refs if (l in fwd_refs) else map_put(fwd_refs, l, True)))
        elif al_equal(__xar_case_k, sym("u64-lbl")) or al_equal(__xar_case_k, sym("addr")):
            if (al_eq(after_st, sym("term")) or al_eq(after_st, sym("lbl-bad"))):
                return None
            else:
                l = head(tail(ins))
                return xa_be_a64_ddb_all_reach_p(rest, None, (fwd_refs if (l in fwd_refs) else map_put(fwd_refs, l, True)))
        else:
            if (al_eq(after_st, sym("term")) or al_eq(after_st, sym("lbl-bad"))):
                return None
            else:
                return xa_be_a64_ddb_all_reach_p(rest, None, fwd_refs)

# Strip blocks made unreachable by static branch folding (preserving entry, non-local/address-taken targets, and `br` functions).
def xa_be_a64_peep_strip_dead_blks(ir):
    if ((ir is None) or al_truthy(xa_be_a64_ddb_all_reach_p(ir, None, {}))):
        return ir
    else:
        sp = xa_be_a64_mv_split(ir, 0, None, None, {}, {}, None)
        blks = nth(0, sp)
        lbl_m = nth(1, sp)
        bad_m = nth(2, sp)
        if ((blks is None) or (tail(blks) is None)):
            return ir
        else:
            roots = xa_be_a64_peep_dead_roots(blks, bad_m, None)
            if (roots is None):
                return ir
            else:
                blk_v = xa_air_list_to_vec(blks)
                nb = al_len(blk_v)
                live = xa_be_a64_peep_reach_bits(roots, blk_v, nb, lbl_m, ([0] * (al_wrap((nb + 31)) >> 5)), 0)
                if al_num_eq(head(live), nb):
                    return ir
                else:
                    return xa_be_a64_peep_emit_reach(reverse(blks), tail(live), None)

# Collect block labels whose AIR block carries block parameters (so jump-threading never bypasses `csp-v1` renames).
def xa_be_a64_bp_lbl_map(blks, i, n, blk_lbl_map, acc):
    if (i >= n):
        return acc
    else:
        blk = xa_air_v_blk_at(blks, i)
        return xa_be_a64_bp_lbl_map(blks, al_wrap((i + 1)), n, blk_lbl_map, (
            map_put(acc, xa_be_x64_block_label(blk_lbl_map, i), True)
            if pairp(xa_air_blk_params(blk))
            else acc
        ))

# True when `r1` (tail after a local `(lbl L)`) begins with a threadable label/branch hitting a label in `bp-lbls`.
# local
def xa_be_a64_bp_next_hits_p(r1, bp_lbls):
    if (r1 is None):
        return None
    else:
        nxt = head(r1)
        nop = head(nxt)
        aft = tail(r1)
        fl = (nth(1, head(aft)) if (pairp(aft) and al_eq(head(head(aft)), sym("lbl"))) else None)
        __xar_case_k = nop
        if al_equal(__xar_case_k, sym("lbl")) or al_equal(__xar_case_k, sym("b")):
            return al_bool((nth(1, nxt) in bp_lbls))
        elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
            return (
                al_bool((nth(2, nxt) in bp_lbls)) or
                (al_bool((not (fl is None))) and al_bool((fl in bp_lbls)))
            )
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
            return (
                al_bool((nth(3, nxt) in bp_lbls)) or
                (al_bool((not (fl is None))) and al_bool((fl in bp_lbls)))
            )
        else:
            return None

# True when `(lbl L)` followed by `r1` must be guarded against jump-threading across a block-parameter edge.
# local
def xa_be_a64_bp_lbl_guard_p(ins, r1, bp_lbls):
    return (
        (
            (
                lambda nop:
                    (
                        (True if (nth(1, ins) in bp_lbls) else xa_be_a64_bp_next_hits_p(r1, bp_lbls))
                        if (al_eq(nop, sym("lbl")) or
                            al_eq(nop, sym("b")) or
                            al_eq(nop, sym("cbz")) or
                            al_eq(nop, sym("cbnz")) or
                            al_eq(nop, sym("tbz")) or
                            al_eq(nop, sym("tbnz")))
                        else None
                    )
            )(head(head(r1)))
            if pairp(r1)
            else None
        )
        if al_eq(head(ins), sym("lbl"))
        else None
    )

# True when any local `(lbl L)` in `xs` needs a temporary guard against jump-threading across a block-param edge.
# local
def xa_be_a64_bp_guard_needed_p(xs, bp_lbls):
    if ((xs is None) or (tail(xs) is None)):
        return None
    elif al_truthy(xa_be_a64_bp_lbl_guard_p(head(xs), tail(xs), bp_lbls)):
        return True
    else:
        return xa_be_a64_bp_guard_needed_p(tail(xs), bp_lbls)

# Insert sentinel `tok` (`(nop)`) right after every threadable label that enters or leaves a `bp-lbls` edge.
# local
def xa_be_a64_bp_guard_insert(xs, bp_lbls, tok, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        r1 = tail(xs)
        if al_truthy(xa_be_a64_bp_lbl_guard_p(ins, r1, bp_lbls)):
            return xa_be_a64_bp_guard_insert(r1, bp_lbls, tok, cons(tok, cons(ins, acc)))
        else:
            return xa_be_a64_bp_guard_insert(r1, bp_lbls, tok, cons(ins, acc))

# Strip sentinel `tok` (by `eq` identity) from `xs`, preserving object identity on every real instruction.
# local
def xa_be_a64_bp_guard_strip(xs, tok, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        return xa_be_a64_bp_guard_strip(tail(xs), tok, (acc if al_eq(ins, tok) else cons(ins, acc)))

# Run `xa-be-a64-peep-pair-ldst-ex-bp` while preventing `merge-epilogues` from threading or deduping across any `bp-lbls` edge.
def xa_be_a64_peep_pair_ldst_bp(xs, fp_only, bp_lbls):
    if (al_truthy(fp_only) or (bp_lbls is None) or al_num_eq(al_len(bp_lbls), 0)):
        return xa_be_a64_peep_pair_ldst_ex_bp(xs, None, fp_only, bp_lbls)
    elif (not al_truthy(xa_be_a64_bp_guard_needed_p(xs, bp_lbls))):
        return xa_be_a64_peep_pair_ldst_ex_bp(xs, None, fp_only, bp_lbls)
    else:
        tok = [sym("nop")]
        return xa_be_a64_bp_guard_strip(xa_be_a64_peep_pair_ldst_ex_bp(
            xa_be_a64_bp_guard_insert(xs, bp_lbls, tok, None),
            None,
            fp_only,
            bp_lbls
        ), tok, None)

# Keep only entries of `m` whose key and target label(s) are not in `drop-m` (tail-recursive helper over `ks`).
# local
def xa_be_a64_peep_drop_keys_loop(ks, m, drop_m, acc):
    if (ks is None):
        return acc
    else:
        k = head(ks)
        v = m.get(k)
        hit = (
            True
            if (k in drop_m)
            else (
                (
                    al_bool((nth(3, v) in drop_m)) or
                    (al_bool((not (nth(4, v) is None))) and al_bool((nth(4, v) in drop_m)))
                )
                if pairp(v)
                else al_bool((v in drop_m))
            )
        )
        return xa_be_a64_peep_drop_keys_loop(tail(ks), m, drop_m, (acc if al_truthy(hit) else map_put(acc, k, v)))

# Return `m` with every key in `drop-m` (or targeting a label in `drop-m`) removed.
def xa_be_a64_peep_drop_keys(m, drop_m):
    if ((m is None) or (drop_m is None) or al_num_eq(al_len(m), 0) or al_num_eq(al_len(drop_m), 0)):
        return m
    else:
        return xa_be_a64_peep_drop_keys_loop(map_keys(m), m, drop_m, {})

# Thread local `L: b M` chains and known-condition branches without bypassing any block-parameter label in `bp-lbls`.
def xa_be_a64_peep_thread_jmps_bp(ir_list, bp_lbls):
    r = xa_be_a64_peep_build_jmp_map_ex(ir_list, {}, {}, None)
    jm = xa_be_a64_peep_drop_keys(nth(0, r), bp_lbls)
    cm = xa_be_a64_peep_drop_keys(nth(1, r), bp_lbls)
    has_jm = al_bool((al_len(jm) > 0))
    has_cm = al_bool((al_len(cm) > 0))
    if (al_truthy(has_jm) or al_truthy(has_cm) or al_truthy(nth(2, r))):
        return xa_be_a64_peep_rewrite_jmps_ex(
            ir_list,
            (jm if al_truthy(has_jm) else None),
            (cm if al_truthy(has_cm) else None),
            None
        )
    else:
        return ir_list

# Run loop layout, jump-threading (preserving `bp-lbls`), label stripping, forward edge/const/tag/range peephole,
# unreachable-block stripping, global 29-bit liveness DCE/retarget/fusion/movz-sinking, and CFG `[x28+224]` MV-clear DSE.
# When `raw-mv-p` is true, suppresses single-GPR `ret1-m` folds and preserves `x1..x7` at every `(ret)`.
def xa_be_a64_peephole_core_sv_bp(ir_list, safe_slot_min, has_jtbl_p, call_use_m, sv_m, raw_mv_p, bp_lbls):
    if (ir_list is None):
        return ir_list
    else:
        ir0 = (ir_list if al_truthy(has_jtbl_p) else xa_be_a64_peep_rotate_loops(ir_list, None))
        ir1 = xa_be_a64_peep_thread_jmps_bp(ir0, bp_lbls)
        info = xa_be_a64_peep_label_info_ex(ir1, {}, {}, {}, {}, {})
        ir1s = xa_be_a64_peep_strip_unref_lbls(ir1, nth(0, info))
        x16_ok = al_bool((not al_truthy(xa_be_a64_peep_x16_ue_p(ir1s, None))))
        cfg = [
            nth(0, info),
            nth(1, info),
            ({} if al_truthy(raw_mv_p) else nth(2, info)),
            nth(3, info),
            sv_m,
            x16_ok
        ]
        ir2 = xa_be_a64_peep_run_r6(
            ir1s,
            cfg,
            safe_slot_min,
            xa_be_a64_peep_fpd_env(ir1s, safe_slot_min),
            0,
            None,
            None,
            None,
            None,
            None,
            cons(None, None),
            None,
            None,
            {},
            None
        )
        ir2d = xa_be_a64_peep_strip_dead_blks(ir2)
        flag_m2 = nth(1, xa_be_a64_peep_label_info_ex(ir2d, {}, {}, {}, {}, {}))
        ir3 = xa_be_a64_peep_dce_retarget_ex(ir2d, flag_m2, call_use_m, raw_mv_p)
        return xa_be_a64_peep_mvclr_opt(ir3, sv_m)

# Streaming & packed AArch64 assembler (fn-local ltbl, *-far external widening, NOP=0xd503201f)
# Initialize a streaming per-function packed AArch64 assembler state `(pos gtbl acc rels widx sdefs)`.
def xa_be_a64_stream_new(start_pos, seed_gtbl):
    return [start_pos, ({} if (seed_gtbl is None) else seed_gtbl), None, None, 0, None]

# Collect string labels defined inside a single function so inter-function branches can be identified.
def xa_be_a64_fn_collect_str_lbls(forms, tbl):
    if (forms is None):
        return tbl
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("lbl")) and stringp(nth(1, f))):
            return xa_be_a64_fn_collect_str_lbls(tail(forms), map_put(tbl, nth(1, f), True))
        else:
            return xa_be_a64_fn_collect_str_lbls(tail(forms), tbl)

# Check whether any conditional branch targets an external string label outside `fn-str-lbls`.
def xa_be_a64_fn_has_ext_br_p(forms, fn_str_lbls):
    if (forms is None):
        return None
    else:
        f = head(forms)
        op = head(f)
        if ((al_eq(op, sym("bcond")) or al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) and
            stringp(nth(2, f)) and
            (not (nth(2, f) in fn_str_lbls))):
            return True
        elif ((al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) and
            stringp(nth(3, f)) and
            (not (nth(3, f) in fn_str_lbls))):
            return True
        else:
            return xa_be_a64_fn_has_ext_br_p(tail(forms), fn_str_lbls)

# Pre-widen conditional branches targeting external string labels to `*-far` so chunk linking only needs 26-bit relocs.
def xa_be_a64_fn_widen_ext_br_loop(forms, fn_str_lbls, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        op = head(f)
        nf = ([
            (lambda __xar_k: (sym("bcond-far") if al_equal(__xar_k, sym("bcond")) else (sym("cbz-far") if al_equal(__xar_k, sym("cbz")) else sym("cbnz-far"))))(op),
            nth(1, f),
            nth(2, f)
        ] if ((al_eq(op, sym("bcond")) or al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))) and
            stringp(nth(2, f)) and
            (not (nth(2, f) in fn_str_lbls))) else ([(sym("tbz-far") if al_eq(op, sym("tbz")) else sym("tbnz-far")), nth(1, f), nth(2, f), nth(3, f)] if ((al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) and
            stringp(nth(3, f)) and
            (not (nth(3, f) in fn_str_lbls))) else f))
        return xa_be_a64_fn_widen_ext_br_loop(tail(forms), fn_str_lbls, cons(nf, acc))

# Pre-widen external conditional branches only when present, avoiding list copying on leaf/noguard functions.
def xa_be_a64_fn_widen_ext_br(forms, fn_str_lbls, acc):
    if ((acc is None) and (not al_truthy(xa_be_a64_fn_has_ext_br_p(forms, fn_str_lbls)))):
        return forms
    else:
        return xa_be_a64_fn_widen_ext_br_loop(forms, fn_str_lbls, acc)

# Bind numeric labels into function-local `ltbl` and string labels into chunk `fn-gtbl` + export `sdefs`.
def xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs):
    if (pending is None):
        return [ltbl, fn_gtbl, sdefs]
    else:
        nm = head(pending)
        vaddr = (vbase + pos)
        if numberp(nm):
            if (nm in ltbl):
                raise RuntimeError(("Duplicate AArch64 local label: " + str(nm)))
            else:
                return xa_be_a64_fn_bind_pending(tail(pending), pos, vbase, map_put(ltbl, nm, cons(vaddr, True)), fn_gtbl, sdefs)
        elif (nm in fn_gtbl):
            raise RuntimeError(("Duplicate AArch64 label: " + str(nm)))
        else:
            return xa_be_a64_fn_bind_pending(tail(pending), pos, vbase, ltbl, map_put(fn_gtbl, nm, cons(vaddr, True)), cons(cons(nm, pos), sdefs))

# Return a reachable in-chunk target label (`lbl` itself or chunk-private veneer `".L_a64ven_<lbl>"`) in `gtbl`
# within 900 KiB behind `fn-vaddr` for a `< 32 KiB` function so `bcond`/`cbz`/`cbnz` stays 4 bytes (`±1 MiB`).
# local
def xa_be_a64_ext_br_short_tgt(lbl, fn_vaddr, gtbl):
    if (gtbl is None):
        return None
    else:
        e0 = (gtbl.get(lbl) if (lbl in gtbl) else None)
        if ((not (e0 is None)) and
            al_truthy(tail(e0)) and
            (fn_vaddr >= head(e0)) and
            ((fn_vaddr - head(e0)) <= 900000)):
            return lbl
        else:
            vk = (".L_a64ven_" + lbl)
            e1 = (gtbl.get(vk) if (vk in gtbl) else None)
            if ((not (e1 is None)) and
                al_truthy(tail(e1)) and
                (fn_vaddr >= head(e1)) and
                ((fn_vaddr - head(e1)) <= 900000)):
                return vk
            else:
                return None

# Compute per-function instruction offsets and bind local/string labels in streaming packed assembly,
# sizing external `bcond`/`cbz`/`cbnz` to 4 bytes when an in-chunk target/veneer is within 900 KiB in `gtbl-in`, else 8.
# local
def xa_be_a64_fn_layout_loop_ext(forms, pos, vbase, pending, ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in):
    if (forms is None):
        if (pending is None):
            return [pos, ltbl, fn_gtbl, sdefs]
        else:
            bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs)
            return [pos, nth(0, bs), nth(1, bs), nth(2, bs)]
    else:
        form = head(forms)
        op = head(form)
        if al_eq(op, sym("lbl")):
            return xa_be_a64_fn_layout_loop_ext(tail(forms), pos, vbase, cons(head(tail(form)), pending), ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in)
        elif (al_eq(op, sym("align8")) or al_eq(op, sym("align16")) or al_eq(op, sym("align32"))):
            pad = xa_be_a64_align_pad(
                pos,
                (32 if al_eq(op, sym("align32")) else (16 if al_eq(op, sym("align16")) else 8))
            )
            return xa_be_a64_fn_layout_loop_ext(tail(forms), al_wrap((pos + pad)), vbase, pending, ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in)
        elif al_eq(op, sym("zeros")):
            cnt = head(tail(form))
            sz = (xa_be_a64_align_up(cnt, 4) if (cnt > 0) else 0)
            return xa_be_a64_fn_layout_loop_ext(tail(forms), al_wrap((pos + sz)), vbase, pending, ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in)
        else:
            if (not al_num_eq((pos & 3), 0)):
                raise RuntimeError(("Unaligned AArch64 instruction at " + str(pos)))
            else:
                sz = (lambda __xar_k: (8 if al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) or al_equal(__xar_k, sym("adr-ldr-x")) or al_equal(__xar_k, sym("adr-str-x")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz-far")) else (12 if al_equal(__xar_k, sym("qs-chk")) else ((
                    lambda lbl:
                        (
                            (
                                4
                                if ((xa_be_a64_cc_code(nth(1, form)) < 14) and
                                    (not (xa_be_a64_ext_br_short_tgt(lbl, fn_vaddr, gtbl_in) is None)))
                                else 8
                            )
                            if (stringp(lbl) and (not (lbl in fn_str_lbls)))
                            else 4
                        )
                )(nth(2, form)) if al_equal(__xar_k, sym("bcond")) else ((
                    lambda lbl:
                        (
                            (4 if (not (xa_be_a64_ext_br_short_tgt(lbl, fn_vaddr, gtbl_in) is None)) else 8)
                            if (stringp(lbl) and (not (lbl in fn_str_lbls)))
                            else 4
                        )
                )(nth(2, form)) if al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbnz")) else ((lambda lbl: (8 if (stringp(lbl) and (not (lbl in fn_str_lbls))) else 4))(nth(3, form)) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) else 4))))))(op)
                if (pending is None):
                    return xa_be_a64_fn_layout_loop_ext(tail(forms), al_wrap((pos + sz)), vbase, None, ltbl, fn_gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl_in)
                else:
                    bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs)
                    return xa_be_a64_fn_layout_loop_ext(tail(forms), al_wrap((pos + sz)), vbase, None, nth(0, bs), nth(1, bs), nth(2, bs), fn_str_lbls, fn_vaddr, gtbl_in)

# Compute per-function instruction offsets and bind local/string labels in streaming packed assembly.
def xa_be_a64_fn_layout_loop(forms, pos, vbase, pending, ltbl, fn_gtbl, sdefs):
    if (forms is None):
        if (pending is None):
            return [pos, ltbl, fn_gtbl, sdefs]
        else:
            bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs)
            return [pos, nth(0, bs), nth(1, bs), nth(2, bs)]
    else:
        form = head(forms)
        op = head(form)
        if al_eq(op, sym("lbl")):
            return xa_be_a64_fn_layout_loop(tail(forms), pos, vbase, cons(nth(1, form), pending), ltbl, fn_gtbl, sdefs)
        elif (al_eq(op, sym("align8")) or al_eq(op, sym("align16")) or al_eq(op, sym("align32"))):
            pad = xa_be_a64_align_pad(
                pos,
                (32 if al_eq(op, sym("align32")) else (16 if al_eq(op, sym("align16")) else 8))
            )
            return xa_be_a64_fn_layout_loop(tail(forms), al_wrap((pos + pad)), vbase, pending, ltbl, fn_gtbl, sdefs)
        elif al_eq(op, sym("zeros")):
            cnt = nth(1, form)
            sz = (xa_be_a64_align_up(cnt, 4) if (cnt > 0) else 0)
            return xa_be_a64_fn_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, pending, ltbl, fn_gtbl, sdefs)
        else:
            if (not al_num_eq((pos & 3), 0)):
                raise RuntimeError(("Unaligned AArch64 instruction at " + str(pos)))
            else:
                sz = (lambda __xar_k: (8 if al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) or al_equal(__xar_k, sym("adr-ldr-x")) or al_equal(__xar_k, sym("adr-str-x")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz-far")) else (12 if al_equal(__xar_k, sym("qs-chk")) else 4)))(op)
                if (pending is None):
                    return xa_be_a64_fn_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, None, ltbl, fn_gtbl, sdefs)
                else:
                    bs = xa_be_a64_fn_bind_pending(pending, pos, vbase, ltbl, fn_gtbl, sdefs)
                    return xa_be_a64_fn_layout_loop(tail(forms), al_wrap((pos + sz)), vbase, None, nth(0, bs), nth(1, bs), nth(2, bs))

# Check whether any function-local `tbz`/`tbnz` exceeds ±32 KiB during streaming function layout.
def xa_be_a64_fn_has_oob_tbz_p(forms, pos, vbase, ltbl, fn_gtbl):
    if (forms is None):
        return None
    else:
        form = head(forms)
        op = head(form)
        sz = ((xa_be_a64_align_up(nth(1, form), 4) if (nth(1, form) > 0) else 0) if al_eq(op, sym("zeros")) else xa_be_a64_form_size(form, pos))
        if ((al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))) and
            al_truthy((
                lambda lbl:
                    (
                        lambda tbl:
                            (
                                lambda delta:
                                    (al_bool((delta < -32768)) or al_bool((delta >= 32768)))
                            )((xa_be_a64_lookup_lbl(lbl, tbl, True) - (vbase + pos)))
                    )((ltbl if numberp(lbl) else fn_gtbl))
            )(nth(3, form)))):
            return True
        else:
            return xa_be_a64_fn_has_oob_tbz_p(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl)

# Widen out-of-range function-local `bcond`/`cbz`/`cbnz`/`tbz`/`tbnz` to `*-far` in streaming assembly.
def xa_be_a64_fn_widen_bcond_loop(forms, pos, vbase, ltbl, fn_gtbl, changed, acc):
    if (forms is None):
        return cons(changed, reverse(acc))
    else:
        form = head(forms)
        op = head(form)
        sz = ((xa_be_a64_align_up(nth(1, form), 4) if (nth(1, form) > 0) else 0) if al_eq(op, sym("zeros")) else xa_be_a64_form_size(form, pos))
        if (al_eq(op, sym("bcond")) or al_eq(op, sym("cbz")) or al_eq(op, sym("cbnz"))):
            lbl = nth(2, form)
            tbl = (ltbl if numberp(lbl) else fn_gtbl)
            tgt = xa_be_a64_lookup_lbl(lbl, tbl, True)
            delta = (tgt - (vbase + pos))
            if ((delta < -1048576) or (delta >= 1048576)):
                far_op = (lambda __xar_k: (sym("bcond-far") if al_equal(__xar_k, sym("bcond")) else (sym("cbz-far") if al_equal(__xar_k, sym("cbz")) else sym("cbnz-far"))))(op)
                return xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, True, cons([far_op, nth(1, form), lbl], acc))
            else:
                return xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, changed, cons(form, acc))
        elif (al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))):
            lbl = nth(3, form)
            tbl = (ltbl if numberp(lbl) else fn_gtbl)
            tgt = xa_be_a64_lookup_lbl(lbl, tbl, True)
            delta = (tgt - (vbase + pos))
            if ((delta < -32768) or (delta >= 32768)):
                far_op = (sym("tbz-far") if al_eq(op, sym("tbz")) else sym("tbnz-far"))
                return xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, True, cons([far_op, nth(1, form), nth(2, form), lbl], acc))
            else:
                return xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, changed, cons(form, acc))
        else:
            return xa_be_a64_fn_widen_bcond_loop(tail(forms), (pos + sz), vbase, ltbl, fn_gtbl, changed, cons(form, acc))

# Run per-function layout + branch-widening fixpoint using split local/global label tables.
def xa_be_a64_fn_layout_fixpoint(forms, start_pos, vbase, gtbl, sdefs):
    lay = xa_be_a64_fn_layout_loop(forms, start_pos, vbase, None, {}, gtbl, sdefs)
    end_pos = nth(0, lay)
    ltbl = nth(1, lay)
    fn_gtbl = nth(2, lay)
    sdefs1 = nth(3, lay)
    span = (end_pos - start_pos)
    if (span < 32768):
        return [end_pos, ltbl, fn_gtbl, sdefs1, forms]
    elif ((span < 1048576) and
        (not al_truthy(xa_be_a64_fn_has_oob_tbz_p(forms, start_pos, vbase, ltbl, fn_gtbl)))):
        return [end_pos, ltbl, fn_gtbl, sdefs1, forms]
    else:
        wr = xa_be_a64_fn_widen_bcond_loop(forms, start_pos, vbase, ltbl, fn_gtbl, None, None)
        if al_truthy(head(wr)):
            return xa_be_a64_fn_layout_fixpoint(tail(wr), start_pos, vbase, gtbl, sdefs)
        else:
            return [end_pos, ltbl, fn_gtbl, sdefs1, forms]

# Encode a `B`/`BL` immediately when its target is already known, else emit a placeholder + `'b26` relocation.
def xa_be_a64_fn_enc_rel_br(base, lbl, pc_vaddr, ltbl, gtbl, widx, acc, rels):
    is_num = numberp(lbl)
    tbl = (ltbl if al_truthy(is_num) else gtbl)
    if (al_truthy(is_num) or (lbl in tbl)):
        w = xa_be_a64_branch_word(base, lbl, pc_vaddr, tbl)
        return cons(cons(xa_pk_u32(w), acc), rels)
    else:
        return cons(cons(xa_pk_u32(0), acc), cons([sym("b26"), widx, lbl, base], rels))

# Encode a 2-word far conditional branch (`b.!cc +8; b lbl` or `b lbl; nop`) into `(acc . rels)`.
# local
def xa_be_a64_fn_enc_bcond_far(cc, lbl, pos, fenv, widx, acc, rels):
    if (xa_be_a64_cc_code(cc) >= 14):
        pr = xa_be_a64_fn_enc_rel_br(335544320, lbl, al_wrap((fenv[0] + pos)), fenv[1], fenv[2], widx, acc, rels)
        return cons(cons(xa_pk_u32(3573751839), head(pr)), tail(pr))
    else:
        inv = xa_be_a64_cc_code(xa_be_a64_invert_cc(cc))
        w0 = xa_be_a64_u32((1409286144 | (al_wrap((2 << 5)) | inv)))
        return xa_be_a64_fn_enc_rel_br(335544320, lbl, al_wrap((al_wrap((fenv[0] + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels)

# Encode `bcond` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
# Returns `(list next-pos acc rels next-widx ven-gtbl)`.
# local
def xa_be_a64_fn_enc_bcond_ext(form, pos, fenv, acc, rels, widx, ven_gtbl):
    cc = head(tail(form))
    lbl = nth(2, form)
    vbase = fenv[0]
    fn_str = fenv[3]
    if ((not (fn_str is None)) and stringp(lbl) and (not (lbl in fn_str))):
        gtbl_in = fenv[5]
        stgt = (xa_be_a64_ext_br_short_tgt(lbl, fenv[4], gtbl_in) if (xa_be_a64_cc_code(cc) < 14) else None)
        if (not (stgt is None)):
            w = xa_be_a64_inst_word([sym("bcond"), cc, stgt], al_wrap((vbase + pos)), gtbl_in)
            return [al_wrap((pos + 4)), cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl]
        else:
            pr = xa_be_a64_fn_enc_bcond_far(cc, lbl, pos, fenv, widx, acc, rels)
            vg1 = (
                map_put(ven_gtbl, (".L_a64ven_" + lbl), cons(al_wrap((vbase + al_wrap((pos + 4)))), True))
                if (xa_be_a64_cc_code(cc) < 14)
                else ven_gtbl
            )
            return [al_wrap((pos + 8)), head(pr), tail(pr), al_wrap((widx + 2)), vg1]
    else:
        tbl = (fenv[1] if numberp(lbl) else fenv[2])
        w = xa_be_a64_inst_word(form, al_wrap((vbase + pos)), tbl)
        return [al_wrap((pos + 4)), cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl]

# Encode `cbz`/`cbnz` in streaming assembly, reusing a reachable in-chunk target/veneer (4B) or widening (8B + recording veneer).
# Returns `(list next-pos acc rels next-widx ven-gtbl)`.
# local
def xa_be_a64_fn_enc_cbz_ext(form, pos, fenv, acc, rels, widx, ven_gtbl):
    op = head(form)
    lbl = nth(2, form)
    vbase = fenv[0]
    fn_str = fenv[3]
    if ((not (fn_str is None)) and stringp(lbl) and (not (lbl in fn_str))):
        gtbl_in = fenv[5]
        stgt = xa_be_a64_ext_br_short_tgt(lbl, fenv[4], gtbl_in)
        if (not (stgt is None)):
            w = xa_be_a64_inst_word([op, head(tail(form)), stgt], al_wrap((vbase + pos)), gtbl_in)
            return [al_wrap((pos + 4)), cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl]
        else:
            inv_base = (3019898880 if al_eq(op, sym("cbnz")) else 3036676096)
            r = xa_be_a64_chk_reg31(head(tail(form)), "cbz rt")
            w0 = xa_be_a64_u32((inv_base | (al_wrap((2 << 5)) | r)))
            pr = xa_be_a64_fn_enc_rel_br(335544320, lbl, al_wrap((al_wrap((vbase + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels)
            vg1 = map_put(ven_gtbl, (".L_a64ven_" + lbl), cons(al_wrap((vbase + al_wrap((pos + 4)))), True))
            return [al_wrap((pos + 8)), head(pr), tail(pr), al_wrap((widx + 2)), vg1]
    else:
        tbl = (fenv[1] if numberp(lbl) else fenv[2])
        w = xa_be_a64_inst_word(form, al_wrap((vbase + pos)), tbl)
        return [al_wrap((pos + 4)), cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl]

# Compact inner loop encoding one laid-out function into packed 32-bit instruction words plus deferred relocations and updated veneers.
# local
def xa_be_a64_fn_encode_loop_env(forms, pos, fenv, acc, rels, widx, ven_gtbl):
    if (forms is None):
        return [acc, rels, widx, ven_gtbl]
    else:
        form = head(forms)
        op = head(form)
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("lbl")):
            return xa_be_a64_fn_encode_loop_env(tail(forms), pos, fenv, acc, rels, widx, ven_gtbl)
        elif al_equal(__xar_case_k, sym("align8")) or al_equal(__xar_case_k, sym("align16")) or al_equal(__xar_case_k, sym("align32")):
            pad = xa_be_a64_align_pad(
                pos,
                (32 if al_eq(op, sym("align32")) else (16 if al_eq(op, sym("align16")) else 8))
            )
            nw = (pad >> 2)
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + pad)), fenv, xa_be_a64_push_nops_enc(nw, acc), rels, al_wrap((widx + nw)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("zeros")):
            cnt = head(tail(form))
            nw = ((xa_be_a64_align_up(cnt, 4) >> 2) if (cnt > 0) else 0)
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + al_wrap((nw << 2)))), fenv, xa_be_a64_push_nops_enc(nw, acc), rels, al_wrap((widx + nw)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("adr-lbl")):
            albl = nth(2, form)
            arel = (
                [sym("adrp2-off"), widx, (xa_be_a64_lookup_lbl(albl, fenv[1], None) - fenv[0]), head(tail(form))]
                if numberp(albl)
                else [sym("adrp2"), widx, albl, head(tail(form))]
            )
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, cons(xa_pk_u32(0), cons(xa_pk_u32(0), acc)), cons(arel, rels), al_wrap((widx + 2)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("adr-lbl-add")):
            albl = nth(2, form)
            extra = cons(head(tail(form)), nth(3, form))
            arel = (
                [sym("adrp2-add-off"), widx, (xa_be_a64_lookup_lbl(albl, fenv[1], None) - fenv[0]), extra]
                if numberp(albl)
                else [sym("adrp2-add"), widx, albl, extra]
            )
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, cons(xa_pk_u32(0), cons(xa_pk_u32(0), acc)), cons(arel, rels), al_wrap((widx + 2)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("adr-ldr-x")):
            albl = nth(2, form)
            arel = (
                [
                    sym("adrp2-ldr-off"),
                    widx,
                    (xa_be_a64_lookup_lbl(albl, fenv[1], None) - fenv[0]),
                    head(tail(form))
                ]
                if numberp(albl)
                else [sym("adrp2-ldr"), widx, albl, head(tail(form))]
            )
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, cons(xa_pk_u32(0), cons(xa_pk_u32(0), acc)), cons(arel, rels), al_wrap((widx + 2)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("adr-str-x")):
            albl = nth(3, form)
            extra = cons(head(tail(form)), nth(2, form))
            arel = (
                [sym("adrp2-str-off"), widx, (xa_be_a64_lookup_lbl(albl, fenv[1], None) - fenv[0]), extra]
                if numberp(albl)
                else [sym("adrp2-str"), widx, albl, extra]
            )
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, cons(xa_pk_u32(0), cons(xa_pk_u32(0), acc)), cons(arel, rels), al_wrap((widx + 2)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("qs-chk")):
            w_stp = xa_pk_u32(xa_be_a64_inst_word([sym("stp-pre"), 29, 30, 31, -2], 0, None))
            w_ldp = xa_pk_u32(xa_be_a64_inst_word([sym("ldp-post"), 29, 30, 31, 2], 0, None))
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 12)), fenv, cons(w_ldp, cons(xa_pk_u32(0), cons(w_stp, acc))), cons([sym("qs-chk"), widx, head(tail(form)), None], rels), al_wrap((widx + 3)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("bcond-far")):
            pr = xa_be_a64_fn_enc_bcond_far(head(tail(form)), nth(2, form), pos, fenv, widx, acc, rels)
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, head(pr), tail(pr), al_wrap((widx + 2)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("cbz-far")) or al_equal(__xar_case_k, sym("cbnz-far")):
            inv_base = (3019898880 if al_eq(op, sym("cbnz-far")) else 3036676096)
            r = xa_be_a64_chk_reg31(head(tail(form)), "cbz rt")
            w0 = xa_be_a64_u32((inv_base | (al_wrap((2 << 5)) | r)))
            pr = xa_be_a64_fn_enc_rel_br(335544320, nth(2, form), al_wrap((al_wrap((fenv[0] + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels)
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, head(pr), tail(pr), al_wrap((widx + 2)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("tbz-far")) or al_equal(__xar_case_k, sym("tbnz-far")):
            inv_base = (905969664 if al_eq(op, sym("tbnz-far")) else 922746880)
            b = xa_be_a64_chk_u(nth(2, form), 63, "tbz bit")
            b5 = (b >> 5)
            b40 = (b & 31)
            r = xa_be_a64_chk_reg31(head(tail(form)), "tbz rt")
            w0 = xa_be_a64_u32((inv_base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((2 << 5)) | r)))))
            pr = xa_be_a64_fn_enc_rel_br(335544320, nth(3, form), al_wrap((al_wrap((fenv[0] + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels)
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, head(pr), tail(pr), al_wrap((widx + 2)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("bl")):
            base = (335544320 if al_eq(op, sym("b")) else 2483027968)
            pr = xa_be_a64_fn_enc_rel_br(base, head(tail(form)), al_wrap((fenv[0] + pos)), fenv[1], fenv[2], widx, acc, rels)
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 4)), fenv, head(pr), tail(pr), al_wrap((widx + 1)), ven_gtbl)
        elif al_equal(__xar_case_k, sym("bcond")):
            er = xa_be_a64_fn_enc_bcond_ext(form, pos, fenv, acc, rels, widx, ven_gtbl)
            return xa_be_a64_fn_encode_loop_env(tail(forms), nth(0, er), fenv, nth(1, er), nth(2, er), nth(3, er), nth(4, er))
        elif al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")):
            er = xa_be_a64_fn_enc_cbz_ext(form, pos, fenv, acc, rels, widx, ven_gtbl)
            return xa_be_a64_fn_encode_loop_env(tail(forms), nth(0, er), fenv, nth(1, er), nth(2, er), nth(3, er), nth(4, er))
        elif al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
            lbl = nth(3, form)
            if ((not (fenv[3] is None)) and stringp(lbl) and (not (lbl in fenv[3]))):
                inv_base = (905969664 if al_eq(op, sym("tbnz")) else 922746880)
                b = xa_be_a64_chk_u(nth(2, form), 63, "tbz bit")
                b5 = (b >> 5)
                b40 = (b & 31)
                r = xa_be_a64_chk_reg31(head(tail(form)), "tbz rt")
                w0 = xa_be_a64_u32((inv_base | (al_wrap((b5 << 31)) | (al_wrap((b40 << 19)) | (al_wrap((2 << 5)) | r)))))
                pr = xa_be_a64_fn_enc_rel_br(335544320, lbl, al_wrap((al_wrap((fenv[0] + pos)) + 4)), fenv[1], fenv[2], al_wrap((widx + 1)), cons(xa_pk_u32(w0), acc), rels)
                return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 8)), fenv, head(pr), tail(pr), al_wrap((widx + 2)), ven_gtbl)
            else:
                tbl = (fenv[1] if numberp(lbl) else fenv[2])
                w = xa_be_a64_inst_word(form, al_wrap((fenv[0] + pos)), tbl)
                return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 4)), fenv, cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl)
        else:
            w = xa_be_a64_inst_word(form, al_wrap((fenv[0] + pos)), None)
            return xa_be_a64_fn_encode_loop_env(tail(forms), al_wrap((pos + 4)), fenv, cons(xa_pk_u32(w), acc), rels, al_wrap((widx + 1)), ven_gtbl)

# Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations,
# reusing in-chunk veneers for external `bcond`/`cbz`/`cbnz` when `fn-str-lbls` is non-nil.
# local
def xa_be_a64_fn_encode_loop_ext(forms, pos, vbase, ltbl, gtbl, fn_str_lbls, fn_vaddr, gtbl_in, acc, rels, widx):
    return xa_be_a64_fn_encode_loop_env(forms, pos, [vbase, ltbl, gtbl, fn_str_lbls, fn_vaddr, gtbl_in], acc, rels, widx, gtbl)

# Encode one laid-out function into packed 32-bit instruction words plus deferred `'b26`/`'adrp2` relocations.
def xa_be_a64_fn_encode_loop(forms, pos, vbase, ltbl, gtbl, acc, rels, widx):
    r = xa_be_a64_fn_encode_loop_ext(forms, pos, vbase, ltbl, gtbl, None, 0, None, acc, rels, widx)
    return [nth(0, r), nth(1, r), nth(2, r)]

# Insert `(qs-chk lbl)` before every `(adr-ldr-x reg lbl)` targeting an exact static quote label in `qsl`;
# fail closed if any other non-label instruction references a label in `qsl`.
# local
def xa_be_a64_qs_guard_lbls_loop(forms, qsl, acc):
    if (forms is None):
        return reverse(acc)
    else:
        f = head(forms)
        if (pairp(f) and
            al_eq(head(f), sym("adr-ldr-x")) and
            al_truthy(xa_air_dual_str_mem_p(nth(2, f), qsl))):
            return xa_be_a64_qs_guard_lbls_loop(tail(forms), qsl, cons(f, cons([sym("qs-chk"), nth(2, f)], acc)))
        elif (pairp(f) and (not al_eq(head(f), sym("lbl"))) and al_truthy(xa_qs_ins_has_p(tail(f), qsl))):
            raise RuntimeError(("xa-be-a64-qs-guard-fn-ir: unguarded static quote op: " + str(head(f))))
        else:
            return xa_be_a64_qs_guard_lbls_loop(tail(forms), qsl, cons(f, acc))

# Guard static quote loads in one compiled function's IR using the exact static quote labels added between
# `old-mod` and `new-mod` (`xa-qs-new-lbls`); returns `forms` unchanged when sandboxed or no static quotes exist.
def xa_be_a64_qs_guard_fn_ir(forms, new_mod, old_mod):
    if al_truthy(xa_cmod_sandbox_p(new_mod)):
        return forms
    else:
        qsl = xa_qs_new_lbls(xa_cmod_xcmquos(new_mod), xa_cmod_xcmquos(old_mod), new_mod, None)
        if (qsl is None):
            return forms
        else:
            return xa_be_a64_qs_guard_lbls_loop(forms, qsl, None)

# Assemble one function's IR into a streaming chunk (in-chunk veneer reuse for <32 KiB spans, fixpoint fallback above).
def xa_be_a64_stream_add_fn_ir(forms, vbase, sst):
    pos = nth(0, sst)
    gtbl = nth(1, sst)
    acc = nth(2, sst)
    rels = nth(3, sst)
    widx = nth(4, sst)
    sdefs = nth(5, sst)
    fn_vaddr = (vbase + pos)
    fn_str_lbls = xa_be_a64_fn_collect_str_lbls(forms, {})
    lay0 = xa_be_a64_fn_layout_loop_ext(forms, pos, vbase, None, {}, gtbl, sdefs, fn_str_lbls, fn_vaddr, gtbl)
    end_pos0 = nth(0, lay0)
    if ((end_pos0 - pos) < 32768):
        enc = xa_be_a64_fn_encode_loop_ext(forms, pos, vbase, nth(1, lay0), nth(2, lay0), fn_str_lbls, fn_vaddr, gtbl, acc, rels, widx)
        return [end_pos0, nth(3, enc), nth(0, enc), nth(1, enc), nth(2, enc), nth(3, lay0)]
    else:
        pforms = xa_be_a64_fn_widen_ext_br(forms, fn_str_lbls, None)
        lay = xa_be_a64_fn_layout_fixpoint(pforms, pos, vbase, gtbl, sdefs)
        end_pos = nth(0, lay)
        ltbl = nth(1, lay)
        gtbl1 = nth(2, lay)
        sdefs1 = nth(3, lay)
        wforms = nth(4, lay)
        enc = xa_be_a64_fn_encode_loop(wforms, pos, vbase, ltbl, gtbl1, acc, rels, widx)
        return [end_pos, gtbl1, nth(0, enc), nth(1, enc), nth(2, enc), sdefs1]

# Pad a streaming code chunk to 32-byte alignment with NOPs and pack its words into an `i64-vec`.
def xa_be_a64_stream_finish_chunk(sst):
    cpos0 = nth(0, sst)
    acc0 = nth(2, sst)
    cpad = xa_be_a64_align_pad(cpos0, 32)
    nw = al_div(cpad, 4)
    cpos = (cpos0 + cpad)
    acc1 = xa_be_a64_push_nops_enc(nw, acc0)
    pvec = list(reverse(acc1))
    rels = reverse(nth(3, sst))
    sdefs = reverse(nth(5, sst))
    return [cpos, pvec, rels, sdefs]

# Shift a chunk's relative string label offsets by its final virtual base address into the global symbol table.
def xa_be_a64_shift_sdefs(sdefs, cvbase, gtbl):
    if (sdefs is None):
        return gtbl
    else:
        ent = head(sdefs)
        nm = head(ent)
        vaddr = (cvbase + tail(ent))
        if (nm in gtbl):
            raise RuntimeError(("Duplicate AArch64 label: " + str(nm)))
        else:
            return xa_be_a64_shift_sdefs(tail(sdefs), cvbase, map_put(gtbl, nm, cons(vaddr, True)))

# Place all parallel-compiled packed code chunks contiguously starting at `code-off` and build the global symbol table.
def xa_be_a64_shift_chunks_loop(chunks, pos, vbase, gtbl, rev_placed):
    if (chunks is None):
        return [pos, gtbl, reverse(rev_placed)]
    else:
        ch = head(chunks)
        cpos = nth(0, ch)
        pvec = nth(1, ch)
        rels = nth(2, ch)
        sdefs = nth(3, ch)
        cvbase = (vbase + pos)
        gtbl1 = xa_be_a64_shift_sdefs(sdefs, cvbase, gtbl)
        return xa_be_a64_shift_chunks_loop(tail(chunks), (pos + cpos), vbase, gtbl1, cons([pvec, rels, cvbase], rev_placed))

# Fail closed when a `'qs-chk` guard relocation was not immediately paired with its static quote load.
# local
def xa_be_a64_qs_chk_unpaired(prev_qs):
    if (not (prev_qs is None)):
        raise RuntimeError(("xa-be-a64-resolve-rels: unpaired qs-chk guard for: " + str(tail(prev_qs))))
    else:
        return None

# Resolve a chunk's `'b26`, `'qs-chk`, `'adrp2`, and `'adrp2-off` relocations into `(word-idx, patched-u32)` pairs.
# Fails closed if a `'qs-chk` targets a non-static quote or is unpaired, or if any static quote ref is unguarded.
def xa_be_a64_resolve_rels_loop(rels, cvbase, tbl3, qs_set, prev_qs, racc):
    if (rels is None):
        _u = xa_be_a64_qs_chk_unpaired(prev_qs)
        return list(reverse(racc))
    else:
        rel = head(rels)
        kind = nth(0, rel)
        widx = nth(1, rel)
        lbl = nth(2, rel)
        extra = nth(3, rel)
        pc = (cvbase + al_wrap((widx * 4)))
        if al_eq(kind, sym("qs-chk")):
            _u = xa_be_a64_qs_chk_unpaired(prev_qs)
            _q = (
                None
                if (lbl in qs_set)
                else raise_err(("xa-be-a64-resolve-rels: unexpected qs-chk for non-static quote: " + str(lbl)))
            )
            tgt = xa_be_a64_lookup_lbl("xa_qs_chk", tbl3, True)
            w = xa_be_a64_branch_delta_word(2483027968, (tgt - (pc + 4)), "xa_qs_chk")
            return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, cons(widx, lbl), cons(xa_pk_u32(w), cons(al_wrap((widx + 1)), racc)))
        elif al_eq(kind, sym("adrp2-ldr")):
            _g = (
                (
                    None
                    if ((not (prev_qs is None)) and
                        al_num_eq(al_wrap((head(prev_qs) + 3)), widx) and
                        al_equal(tail(prev_qs), lbl))
                    else raise_err(("xa-be-a64-resolve-rels: unguarded static quote load: " + str(lbl)))
                )
                if (lbl in qs_set)
                else xa_be_a64_qs_chk_unpaired(prev_qs)
            )
            ws = xa_be_a64_adrp_ldr_words(extra, lbl, pc, tbl3)
            return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
        else:
            _u = xa_be_a64_qs_chk_unpaired(prev_qs)
            if al_eq(kind, sym("b26")):
                tgt = xa_be_a64_lookup_lbl(lbl, tbl3, True)
                w = xa_be_a64_branch_delta_word(extra, (tgt - pc), lbl)
                return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(w), cons(widx, racc)))
            elif al_eq(kind, sym("adrp2-off")):
                ws = xa_be_a64_adrp_words_addr(extra, (cvbase + lbl), pc)
                return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            elif al_eq(kind, sym("adrp2-add")):
                _q = (
                    raise_err(("xa-be-a64-resolve-rels: unguarded static quote ref: " + str(lbl)))
                    if (lbl in qs_set)
                    else None
                )
                ws = xa_be_a64_adrp_add_words(head(extra), lbl, tail(extra), pc, tbl3)
                return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            elif al_eq(kind, sym("adrp2-add-off")):
                ws = xa_be_a64_adrp_add_words_addr(head(extra), (cvbase + lbl), tail(extra), pc)
                return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            elif al_eq(kind, sym("adrp2-ldr-off")):
                ws = xa_be_a64_adrp_ldr_words_addr(extra, (cvbase + lbl), pc)
                return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            elif al_eq(kind, sym("adrp2-str")):
                _q = (
                    raise_err(("xa-be-a64-resolve-rels: unguarded static quote ref: " + str(lbl)))
                    if (lbl in qs_set)
                    else None
                )
                ws = xa_be_a64_adrp_str_words(head(extra), tail(extra), lbl, pc, tbl3)
                return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            elif al_eq(kind, sym("adrp2-str-off")):
                ws = xa_be_a64_adrp_str_words_addr(head(extra), tail(extra), (cvbase + lbl), pc)
                return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))
            else:
                _q = (
                    raise_err(("xa-be-a64-resolve-rels: unguarded static quote ref: " + str(lbl)))
                    if (lbl in qs_set)
                    else None
                )
                ws = xa_be_a64_adrp_words(extra, lbl, pc, tbl3)
                return xa_be_a64_resolve_rels_loop(tail(rels), cvbase, tbl3, qs_set, None, cons(xa_pk_u32(tail(ws)), cons(al_wrap((widx + 1)), cons(xa_pk_u32(head(ws)), cons(widx, racc)))))

# Attach each placed code chunk's resolved relocation patch vector for streaming ELF emission (avoids cloning `tbl3`).
def xa_be_a64_push_resolved_chunks(placed, tbl3, qs_set, acc):
    if (placed is None):
        return acc
    else:
        pl = head(placed)
        pvec = nth(0, pl)
        rels = nth(1, pl)
        cvbase = nth(2, pl)
        acc1 = (
            acc
            if al_num_eq(al_len(pvec), 0)
            else cons([pvec, xa_be_a64_resolve_rels_loop(rels, cvbase, tbl3, qs_set, None, None)], acc)
        )
        return xa_be_a64_push_resolved_chunks(tail(placed), tbl3, qs_set, acc1)

# Bind zero-fill runtime buffer labels before resolving packed code and data relocations.
# local
def xa_be_a64_bind_bss_labels(labels, base, tbl):
    if (labels is None):
        return tbl
    else:
        ent = head(labels)
        return xa_be_a64_bind_bss_labels(tail(labels), base, map_put(tbl, head(ent), cons((base + tail(ent)), None)))

# Link packed code with initialized data and an optional tail of zero-fill runtime buffers.
# Keep `xa_bss_base` at the original caller-owned BSS, before the separately aligned runtime buffers.
# local
def xa_be_a64_par_merge_packed_bss(code_chunks, data_forms, bss_size, jit_note_p, rt_bss_size, rt_bss_labels):
    return al_at(xa_be_a64_par_merge_packed_parts(code_chunks, data_forms, bss_size, jit_note_p, rt_bss_size, rt_bss_labels), 0)

# Linker body of `xa-be-a64-par-merge-packed-bss`: `#(elf labels code-end data-off data-size data-memsize
# jit-note-p data-vaddr)`, elf being the packed `(total-bytes . chunks)` image; `-g` builds read the layout from it.
def xa_be_a64_par_merge_packed_parts(code_chunks, data_forms, bss_size, jit_note_p, rt_bss_size, rt_bss_labels):
    vbase = 4194304
    code_off = (xa_elf_air_jit_code_off() if al_truthy(jit_note_p) else xa_elf_code_off())
    sh = xa_be_a64_shift_chunks_loop(code_chunks, code_off, vbase, {}, None)
    code_end = nth(0, sh)
    tbl1 = nth(1, sh)
    placed = nth(2, sh)
    dseg = xa_be_a64_data_seg_layout(code_end, vbase)
    data_off = head(dseg)
    data_vaddr = tail(dseg)
    dlay = xa_be_a64_layout_loop(data_forms, 0, data_vaddr, None, tbl1)
    data_sz = head(dlay)
    tbl2 = tail(dlay)
    bss_pad = xa_be_a64_align_pad(data_sz, 8)
    bss_vaddr = ((data_vaddr + data_sz) + bss_pad)
    bss_end = ((data_sz + bss_pad) + bss_size)
    rt_bss_off = (bss_end if al_num_eq(rt_bss_size, 0) else xa_be_a64_align_up(bss_end, 16))
    tbl3 = xa_be_a64_bind_bss_labels(rt_bss_labels, (data_vaddr + rt_bss_off), map_put(tbl2, "xa_bss_base", cons(bss_vaddr, None)))
    entry = xa_be_a64_lookup_lbl("_start", tbl3, True)
    dmemsz = (rt_bss_off + rt_bss_size)
    r0 = xa_be_a64_push_ehdr(entry, (3 if al_truthy(jit_note_p) else 2), None)
    r1 = xa_be_a64_push_phdr(5, 0, vbase, code_end, code_end, 65536, r0)
    r2 = xa_be_a64_push_phdr(6, data_off, data_vaddr, data_sz, dmemsz, 65536, r1)
    r2b = xa_push_zeros_raw(
        xa_elf_hdr_pad(code_off, (272 if al_truthy(jit_note_p) else 176)),
        (xa_push_air_jit_note_raw(vbase, ("A64_AIR_" + "JIT_V01"), r2) if al_truthy(jit_note_p) else r2)
    )
    qs_set = xa_be_a64_qs_roots_set(data_forms, None, {})
    r3 = xa_be_a64_push_resolved_chunks(placed, tbl3, qs_set, r2b)
    gap = (data_off - code_end)
    r4 = xa_push_zeros_raw(gap, r3)
    r5 = xa_be_a64_encode_loop_ex(data_forms, 0, data_vaddr, tbl3, None, r4)
    tot_bytes = (data_off + data_sz)
    return [cons(tot_bytes, reverse(r5)), tbl3, code_end, data_off, data_sz, dmemsz, jit_note_p, data_vaddr]

# Split allowlisted zero-fill buffers (runtime tables and `xa_qs_cells`) out of both runtime and user data.
# local
def xa_be_a64_link_split_data(rt_data, user_data):
    rs = xa_rt_bss_split(rt_data, sym("lbl"), sym("zeros"))
    us = xa_rt_bss_split(user_data, sym("lbl"), sym("zeros"))
    r_sz = head(tail(rs))
    u_sz = head(tail(us))
    u_base = (xa_be_a64_align_up(r_sz, 16) if (u_sz > 0) else r_sz)
    bss_lbls = (
        xa_be_a64_qs_shift_bss_pairs(tail(tail(us)), u_base, tail(tail(rs)))
        if (u_sz > 0)
        else tail(tail(rs))
    )
    return [xa_append_fast(head(rs), head(us)), al_wrap((u_base + u_sz)), bss_lbls]

# Link initialized runtime and user data, moving only allowlisted zero buffers into the RW segment's NOBITS tail.
def xa_be_a64_link_runtime_packed(code_chunks, rt_data, user_data, jit_note_p):
    sp = xa_be_a64_link_split_data(rt_data, user_data)
    return xa_be_a64_par_merge_packed_bss(code_chunks, nth(0, sp), 0, jit_note_p, nth(1, sp), nth(2, sp))

# `xa-be-a64-link-runtime-packed` returning the linker parts of `xa-be-a64-par-merge-packed-parts` (`-g` builds).
def xa_be_a64_link_runtime_parts(code_chunks, rt_data, user_data, jit_note_p):
    sp = xa_be_a64_link_split_data(rt_data, user_data)
    return xa_be_a64_par_merge_packed_parts(code_chunks, nth(0, sp), 0, jit_note_p, nth(1, sp), nth(2, sp))

# Count `(cons all-refs uncond-b-refs)` per label across an AArch64 IR list (including inline data label refs).
# local
def xa_be_a64_rot_count_refs(xs, all_m, b_m):
    if (xs is None):
        return cons(all_m, b_m)
    else:
        ins = head(xs)
        op = head(ins)
        tgt = (lambda __xar_k: (head(tail(ins)) if al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("b-far")) or al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("u64-lbl")) or al_equal(__xar_k, sym("addr")) else (nth(2, ins) if al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("adr-lbl")) or al_equal(__xar_k, sym("adr-lbl-add")) or al_equal(__xar_k, sym("adr-ldr-x")) else (nth(3, ins) if al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) or al_equal(__xar_k, sym("adr-str-x")) else None))))(op)
        return xa_be_a64_rot_count_refs(tail(xs), (
            all_m
            if (tgt is None)
            else map_put(all_m, tgt, al_wrap(((all_m.get(tgt) if (tgt in all_m) else 0) + 1)))
        ), (
            map_put(b_m, tgt, al_wrap(((b_m.get(tgt) if (tgt in b_m) else 0) + 1)))
            if (al_eq(op, sym("b")) and (not (tgt is None)))
            else b_m
        ))

# True when `ins` is a side-effect-free single-instruction flag setter safe to rotate to a loop back-edge.
# local
def xa_be_a64_rot_cmp_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("cmp-r")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("tst-r")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")):
        return True
    else:
        return None

# True when `ins` is a single-instruction zero/bit conditional branch safe to rotate to a loop back-edge.
# local
def xa_be_a64_rot_br1_p(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("cbz")) or al_equal(__xar_case_k, sym("cbnz")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")):
        return True
    else:
        return None

# True when `op` is an unconditional terminator so the next `(lbl ...)` is NOT entered by fallthrough.
# local
def xa_be_a64_rot_uncond_term_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("b")) or al_equal(__xar_case_k, sym("b-far")) or al_equal(__xar_case_k, sym("br")) or al_equal(__xar_case_k, sym("ret")) or al_equal(__xar_case_k, sym("brk")):
        return True
    else:
        return None

# True when `xs` contains `(b tgt)` later in the IR list (ensures `tgt` is a genuine loop back-edge).
# local
def xa_be_a64_rot_has_b_after_p(xs, tgt):
    if (xs is None):
        return None
    elif (al_eq(head(head(xs)), sym("b")) and al_equal(head(tail(head(xs))), tgt)):
        return True
    else:
        return xa_be_a64_rot_has_b_after_p(tail(xs), tgt)

# True when `lh` is a single-pred local loop header referenced solely by one unconditional `(b lh)` back-edge.
# local
def xa_be_a64_rot_hdr_ok_p(lh, all_refs, b_refs):
    return (
        (
            al_bool((lh in all_refs)) and
            (
                al_bool(al_num_eq(all_refs.get(lh), 1)) and
                (al_bool((lh in b_refs)) and al_bool(al_num_eq(b_refs.get(lh), 1)))
            )
        )
        if al_truthy(xa_be_x64_peep_local_lbl_p(lh))
        else None
    )

# Rotate single-pred top-tested loops into bottom-tested form: handles both `CMP + bcond` and 1-insn
# `cbz`/`cbnz`/`tbz`/`tbnz` headers in shrink-wrapped `(b Lb) (lbl Lh) ... (lbl Lb)` and fallthrough forms.
# local
def xa_be_a64_rot_collect(xs, all_refs, b_refs, rot_m, acc):
    if (xs is None):
        return cons(reverse(acc), rot_m)
    else:
        ins = head(xs)
        r1 = tail(xs)
        if (al_eq(head(ins), sym("b")) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("lbl")) and
            al_truthy(xa_be_a64_rot_hdr_ok_p(head(tail(head(r1))), all_refs, b_refs)) and
            pairp(tail(r1)) and
            al_truthy(xa_be_a64_rot_cmp_p(head(tail(r1)))) and
            pairp(tail(tail(r1))) and
            al_eq(head(nth(2, r1)), sym("bcond")) and
            pairp(tail(tail(tail(r1)))) and
            al_eq(head(nth(3, r1)), sym("lbl")) and
            al_equal(head(tail(ins)), head(tail(nth(3, r1)))) and
            (not al_equal(head(tail(head(r1))), head(tail(ins)))) and
            (not al_equal(head(tail(head(r1))), nth(2, nth(2, r1)))) and
            al_truthy((
                lambda cc:
                    (al_bool((not al_equal(cc, "al"))) and al_bool((not al_equal(cc, "nv"))))
            )(nth(1, nth(2, r1))))):
            lh = head(tail(head(r1)))
            cmp_ins = head(tail(r1))
            br_ins = nth(2, r1)
            lb = head(tail(ins))
            inv_cc = xa_be_a64_invert_cc(nth(1, br_ins))
            lx = nth(2, br_ins)
            return xa_be_a64_rot_collect(tail(tail(tail(r1))), all_refs, b_refs, map_put(rot_m, lh, [cmp_ins, [sym("bcond"), inv_cc, lb], [sym("b"), lx]]), acc)
        elif (al_eq(head(ins), sym("b")) and
            pairp(r1) and
            al_eq(head(head(r1)), sym("lbl")) and
            al_truthy(xa_be_a64_rot_hdr_ok_p(head(tail(head(r1))), all_refs, b_refs)) and
            pairp(tail(r1)) and
            al_truthy(xa_be_a64_rot_br1_p(head(tail(r1)))) and
            pairp(tail(tail(r1))) and
            al_eq(head(nth(2, r1)), sym("lbl")) and
            al_equal(head(tail(ins)), head(tail(nth(2, r1)))) and
            (not al_equal(head(tail(head(r1))), head(tail(ins)))) and
            (not al_equal(head(tail(head(r1))), xa_be_a64_peep_br_tgt(head(tail(r1))))) and
            (not (xa_be_a64_peep_invert_br(head(tail(r1)), head(tail(ins))) is None))):
            lh = head(tail(head(r1)))
            br_ins = head(tail(r1))
            lb = head(tail(ins))
            inv = xa_be_a64_peep_invert_br(br_ins, lb)
            lx = xa_be_a64_peep_br_tgt(br_ins)
            return xa_be_a64_rot_collect(tail(tail(r1)), all_refs, b_refs, map_put(rot_m, lh, [inv, [sym("b"), lx]]), acc)
        elif (al_eq(head(ins), sym("lbl")) and
            pairp(acc) and
            (not al_truthy(xa_be_a64_rot_uncond_term_p(head(head(acc))))) and
            al_truthy(xa_be_a64_rot_hdr_ok_p(head(tail(ins)), all_refs, b_refs)) and
            pairp(r1) and
            al_truthy(xa_be_a64_rot_cmp_p(head(r1))) and
            pairp(tail(r1)) and
            al_eq(head(head(tail(r1))), sym("bcond")) and
            al_truthy((
                lambda cc, lh:
                    (
                        (
                            (
                                xa_be_a64_rot_has_b_after_p(tail(tail(r1)), lh)
                                if (not al_equal(lh, nth(2, head(tail(r1)))))
                                else None
                            )
                            if (not al_equal(cc, "nv"))
                            else None
                        )
                        if (not al_equal(cc, "al"))
                        else None
                    )
            )(nth(1, head(tail(r1))), head(tail(ins))))):
            lh = head(tail(ins))
            cmp_ins = head(r1)
            br_ins = head(tail(r1))
            inv_cc = xa_be_a64_invert_cc(nth(1, br_ins))
            lx = nth(2, br_ins)
            return xa_be_a64_rot_collect(tail(tail(r1)), all_refs, b_refs, map_put(rot_m, lh, [cmp_ins, [sym("bcond"), inv_cc, lh], [sym("b"), lx]]), cons(ins, cons(br_ins, cons(cmp_ins, acc))))
        elif (al_eq(head(ins), sym("lbl")) and
            pairp(acc) and
            (not al_truthy(xa_be_a64_rot_uncond_term_p(head(head(acc))))) and
            al_truthy(xa_be_a64_rot_hdr_ok_p(head(tail(ins)), all_refs, b_refs)) and
            pairp(r1) and
            al_truthy(xa_be_a64_rot_br1_p(head(r1))) and
            al_truthy((
                lambda lh, br_ins:
                    (
                        (
                            xa_be_a64_rot_has_b_after_p(tail(r1), lh)
                            if (not (xa_be_a64_peep_invert_br(br_ins, lh) is None))
                            else None
                        )
                        if (not al_equal(lh, xa_be_a64_peep_br_tgt(br_ins)))
                        else None
                    )
            )(head(tail(ins)), head(r1)))):
            lh = head(tail(ins))
            br_ins = head(r1)
            inv = xa_be_a64_peep_invert_br(br_ins, lh)
            lx = xa_be_a64_peep_br_tgt(br_ins)
            return xa_be_a64_rot_collect(tail(r1), all_refs, b_refs, map_put(rot_m, lh, [inv, [sym("b"), lx]]), cons(ins, cons(br_ins, acc)))
        else:
            return xa_be_a64_rot_collect(r1, all_refs, b_refs, rot_m, cons(ins, acc))

# Substitute rotated `(b Lh)` back-edges using `rot-m` from `xa-be-a64-rot-collect`.
# local
def xa_be_a64_rot_apply(xs, rot_m, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("b")) and (head(tail(ins)) in rot_m)):
            return xa_be_a64_rot_apply(tail(xs), rot_m, xa_rev_prepend(rot_m.get(head(tail(ins))), acc))
        else:
            return xa_be_a64_rot_apply(tail(xs), rot_m, cons(ins, acc))

# Rotate eligible single-pred top-tested loops in `ir` into bottom-tested form.
def xa_be_a64_rot_run(ir):
    refs = xa_be_a64_rot_count_refs(ir, {}, {})
    rc = xa_be_a64_rot_collect(ir, head(refs), tail(refs), {}, None)
    if al_num_eq(al_len(tail(rc)), 0):
        return ir
    else:
        return xa_be_a64_rot_apply(head(rc), tail(rc), None)

# True when ARMv8 condition `cc` depends only on Z and/or N flags (exact for `tst` vs `and + cmp #0`).
def xa_be_a64_pp_zn_cc_p(cc):
    return (
        al_equal(cc, "eq") or
        (al_equal(cc, "e") or (al_equal(cc, "ne") or (al_equal(cc, "mi") or al_equal(cc, "pl"))))
    )

# Try folding `(and-bm/and-bm0/and-r d ...); (cmp-i d 0); <Z/N consumer>` using exact global liveness and `flag-m`.
def xa_be_a64_pp_fold_and_cmp0(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p):
    if ((flag_m is None) or
        (not pairp(r1)) or
        (not pairp(tail(r1))) or
        (not al_eq(head(head(r1)), sym("cmp-i"))) or
        (not al_equal(nth(2, head(r1)), 0))):
        return None
    else:
        op = head(ins)
        d = nth(1, ins)
        c0 = head(r1)
        ins2 = head(tail(r1))
        op2 = head(ins2)
        tail_2 = tail(tail(r1))
        if ((not numberp(d)) or
            (d >= 31) or
            (not al_equal(nth(1, c0), d)) or
            (not al_truthy(xa_be_a64_pp_dead_after_p(
                d,
                tail(r1),
                lbl_m,
                lin_m,
                call_use_m,
                single_ret_p,
                single_ret_p,
                raw_mv_p,
                32
            )))):
            return None
        else:
            tst_ins = ([sym("tst-bm"), nth(2, ins), nth(3, ins), nth(4, ins)] if (al_eq(op, sym("and-bm")) and (nth(2, ins) < 31)) else ([sym("tst-bm0"), nth(2, ins), nth(3, ins), nth(4, ins)] if (al_eq(op, sym("and-bm0")) and (nth(2, ins) < 31)) else ([sym("tst-r"), nth(2, ins), nth(3, ins)] if (al_eq(op, sym("and-r")) and (nth(2, ins) < 31) and (nth(3, ins) < 31)) else None)))
            if (tst_ins is None):
                return None
            elif (al_eq(op2, sym("bcond")) and
                al_truthy(xa_be_a64_pp_zn_cc_p(nth(1, ins2))) and
                al_truthy(xa_be_a64_peep_flags_dead_both_p(tail_2, nth(2, ins2), flag_m))):
                if (al_eq(op, sym("and-bm")) and
                    al_equal(nth(4, ins), 0) and
                    (al_equal(nth(1, ins2), "eq") or al_equal(nth(1, ins2), "e") or al_equal(nth(1, ins2), "ne"))):
                    return cons(
                        [
                            (sym("tbnz") if al_equal(nth(1, ins2), "ne") else sym("tbz")),
                            nth(2, ins),
                            (al_wrap((64 - nth(3, ins))) & 63),
                            nth(2, ins2)
                        ],
                        tail_2
                    )
                else:
                    return cons(tst_ins, tail(r1))
            elif ((al_eq(op2, sym("cset")) or
                    al_eq(op2, sym("csel")) or
                    al_eq(op2, sym("csinc")) or
                    al_eq(op2, sym("csinv")) or
                    al_eq(op2, sym("csneg"))) and
                al_truthy(xa_be_a64_pp_zn_cc_p((nth(2, ins2) if al_eq(op2, sym("cset")) else nth(4, ins2)))) and
                al_truthy(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 32))):
                return cons(tst_ins, tail(r1))
            else:
                return None

# True when `ins` is a non-flag-touching op that neither reads nor writes GPR `r` (safe between chained `csel*` consumers).
# local
def xa_be_a64_pp_chain_skip_p(ins, r):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")):
        return (al_bool((not al_equal(nth(1, ins), r))) and al_bool((not al_equal(nth(2, ins), r))))
    elif al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("ldr-d")):
        return al_bool((not al_equal(nth(2, ins), r)))
    elif al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movk")):
        return al_bool((not al_equal(nth(1, ins), r)))
    else:
        return None

# Walk a chain of 1..6 `csel`/`csinc`/`csinv`/`csneg` consumers (with optional non-flag loads/movs) of `(cset r cc); (cmp-i r 0)`.
# Returns `(cons rewritten-insns-list rest-tail)` when `r` and NZCV both die cleanly at the end of the chain, else nil.
# local
def xa_be_a64_pp_cset_chain_loop(xs, r, cc, r_killed, matched, out, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, fuel):
    if ((xs is None) or (fuel <= 0)):
        return None
    else:
        ins = head(xs)
        op = head(ins)
        rest = tail(xs)
        if ((al_eq(op, sym("csel")) or
                al_eq(op, sym("csinc")) or
                al_eq(op, sym("csinv")) or
                al_eq(op, sym("csneg"))) and
            (not al_equal(nth(2, ins), r)) and
            (not al_equal(nth(3, ins), r)) and
            (al_equal(nth(4, ins), "ne") or al_equal(nth(4, ins), "eq") or al_equal(nth(4, ins), "e"))):
            ncc = (cc if al_equal(nth(4, ins), "ne") else xa_be_a64_invert_cc(cc))
            nins = [op, nth(1, ins), nth(2, ins), nth(3, ins), ncc]
            rk1 = (r_killed if al_truthy(r_killed) else al_equal(nth(1, ins), r))
            out1 = cons(nins, out)
            if ((al_truthy(rk1) or
                    al_truthy(xa_be_a64_pp_dead_after_p(
                        r,
                        rest,
                        lbl_m,
                        lin_m,
                        call_use_m,
                        single_ret_p,
                        single_ret_p,
                        raw_mv_p,
                        32
                    ))) and
                al_truthy(xa_be_a64_peep_flags_dead_next_p(rest, flag_m, 32))):
                return cons(reverse(out1), rest)
            else:
                return xa_be_a64_pp_cset_chain_loop(rest, r, cc, rk1, True, out1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, al_wrap((fuel - 1)))
        elif (al_truthy(matched) and al_truthy(xa_be_a64_pp_chain_skip_p(ins, r))):
            return xa_be_a64_pp_cset_chain_loop(rest, r, cc, r_killed, True, cons(ins, out), lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, al_wrap((fuel - 1)))
        else:
            return None

# Try folding `(cset r cc); (cmp-i r 0); <csel* chain>` into direct `csel*` ops when `r` and NZCV die at chain end.
def xa_be_a64_pp_fold_cset_csel(ins, r1, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p):
    if ((flag_m is None) or (not pairp(r1)) or (not pairp(tail(r1)))):
        return None
    else:
        r = nth(1, ins)
        cc = nth(2, ins)
        c0 = head(r1)
        if ((r < 31) and
            (xa_be_a64_cc_code(cc) < 14) and
            al_eq(head(c0), sym("cmp-i")) and
            al_equal(nth(1, c0), r) and
            al_equal(nth(2, c0), 0)):
            return xa_be_a64_pp_cset_chain_loop(tail(r1), r, cc, None, None, None, lbl_m, lin_m, flag_m, call_use_m, single_ret_p, raw_mv_p, 6)
        else:
            return None

# Fold `(cmp-i x 0)` + `(bcond eff-cc tgt)` into `cbz`/`cbnz`/`tbnz`/`tbz` when `eff-cc` matches, else nil.
def xa_be_a64_pp_cmp0_br(cmp_ins, eff_cc, tgt):
    if (al_eq(head(cmp_ins), sym("cmp-i")) and al_equal(nth(2, cmp_ins), 0) and (nth(1, cmp_ins) < 31)):
        x = nth(1, cmp_ins)
        if (al_equal(eff_cc, "eq") or al_equal(eff_cc, "e")):
            return [sym("cbz"), x, tgt]
        elif al_equal(eff_cc, "ne"):
            return [sym("cbnz"), x, tgt]
        elif al_equal(eff_cc, "lt"):
            return [sym("tbnz"), x, 63, tgt]
        elif al_equal(eff_cc, "ge"):
            return [sym("tbz"), x, 63, tgt]
        else:
            return None
    else:
        return None

