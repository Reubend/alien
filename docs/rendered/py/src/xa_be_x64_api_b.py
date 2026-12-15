# [Alien pure view (python) | 224 fns, 0 structs | 3 effectful]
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

# Scan one AIR-L function's block terminators for single-value return eligibility, returning `(cons ok-p tail-dep-lbls)`.
def xa_be_x64_sv_scan_blks(blks, i, n, fn_lbl_map, deps):
    if (i >= n):
        return cons(True, deps)
    else:
        blk = xa_air_v_blk_at(blks, i)
        tm = xa_air_blk_term(blk)
        if (tm is None):
            return xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
        else:
            top0 = xa_air_term_op(tm)
            top = (top0 if stringp(top0) else (symbol_to_string(top0) if symbolp(top0) else str(top0)))
            targs = xa_air_term_args(tm)
            if al_equal(top, "ret"):
                if (xa_list_len(targs) > 1):
                    return cons(None, None)
                else:
                    return xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
            elif (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")):
                flbl = xa_be_x64_fn_lbl(xa_air_v_callee_name(targs), fn_lbl_map)
                return xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, cons(flbl, deps))
            elif al_equal(top, "tailcall.rt"):
                rnm = xa_air_v_callee_name(targs)
                if al_truthy(xa_be_x64_peep_rt_sv_p(rnm)):
                    return xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)
                else:
                    return cons(None, None)
            elif (al_equal(top, "tailcall.clo") or al_equal(top, "h.catch-ret")):
                return cons(None, None)
            else:
                return xa_be_x64_sv_scan_blks(blks, al_wrap((i + 1)), n, fn_lbl_map, deps)

# Initial optimistic scan over `funcs`, returning `(cons sv-map dep-alist)` for greatest-fixpoint single-value pruning.
def xa_be_x64_sv_init_loop(funcs, fn_lbl_map, sv_m, deps):
    if (funcs is None):
        return cons(sv_m, deps)
    else:
        fn = head(funcs)
        blks = xa_air_fn_blocks(fn)
        flbl = xa_be_x64_fn_lbl(xa_air_fn_name(fn), fn_lbl_map)
        sr = (
            cons(None, None)
            if al_truthy(xa_air_fn_no_sv_clear_p(fn))
            else xa_be_x64_sv_scan_blks(blks, 0, xa_air_v_nblks(blks), fn_lbl_map, None)
        )
        if al_truthy(head(sr)):
            return xa_be_x64_sv_init_loop(tail(funcs), fn_lbl_map, map_put(sv_m, flbl, True), (deps if (tail(sr) is None) else cons(cons(flbl, tail(sr)), deps)))
        else:
            return xa_be_x64_sv_init_loop(tail(funcs), fn_lbl_map, sv_m, deps)

# One pruning pass of greatest-fixpoint single-value analysis over `deps`, returning `(list sv-m1 next-deps changed-p)`.
def xa_be_x64_sv_prune_pass(deps, sv_m, keep, chg):
    if (deps is None):
        return [sv_m, keep, chg]
    else:
        ent = head(deps)
        flbl = head(ent)
        if (not (flbl in sv_m)):
            return xa_be_x64_sv_prune_pass(tail(deps), sv_m, keep, chg)
        elif al_truthy(xa_air_pwf_ro_cs_in_p(tail(ent), sv_m)):
            return xa_be_x64_sv_prune_pass(tail(deps), sv_m, cons(ent, keep), chg)
        else:
            return xa_be_x64_sv_prune_pass(tail(deps), map_del(sv_m, flbl), keep, True)

# Iterate single-value tailcall pruning to a fixed point.
def xa_be_x64_sv_fixpoint(deps, sv_m):
    pr = xa_be_x64_sv_prune_pass(deps, sv_m, None, None)
    if al_truthy(nth(2, pr)):
        return xa_be_x64_sv_fixpoint(nth(1, pr), nth(0, pr))
    else:
        return nth(0, pr)

# Compute the exact set of module function labels guaranteed to return with `gs:[224] == 0`.
def xa_be_x64_compute_sv_lbls(funcs, fn_lbl_map):
    ir = xa_be_x64_sv_init_loop(funcs, fn_lbl_map, {}, None)
    if (tail(ir) is None):
        return head(ir)
    else:
        return xa_be_x64_sv_fixpoint(tail(ir), head(ir))

# Classify a call for transitive GC analysis. Only explicit, audited runtime
# entries qualify; an instruction-level `nogc` hint is not a transitive proof.
# Tail calls carrying `(attr ret-guard ...)` lower through `rt_tail_guard`, so
# they are excluded to stay aligned with MIR verification.
# local
def xa_be_x64_nogc_call_deps(op, args, attrs, deps):
    callee = xa_air_v_callee_name(args)
    if ((callee is None) or
        al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")) or
        al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard"))):
        return None
    elif al_truthy(xa_air_v_call_op_p(op)):
        return cons(callee, (None if al_eq(deps, True) else deps))
    elif (al_truthy(xa_be_x64_rt_nogc_p(callee)) and
        (not al_truthy(string_eq_at(callee, 0, "rt_arena_"))) and
        (not (al_equal(op, "tailcall.rt") and al_truthy(xa_be_x64_rt_variadic_p(callee))))):
        return deps
    else:
        return None

# Scan one block's instructions. Dependencies are t (none yet), a nonempty
# list of callees, or nil for a locally unproved function.
# local
def xa_be_x64_nogc_inst_deps(insts, i, n, deps):
    if ((deps is None) or (i >= n)):
        return deps
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        d1 = (xa_be_x64_nogc_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps) if (al_truthy(xa_air_v_call_op_p(op)) or al_equal(op, "call.rt")) else (deps if (al_equal(op, "h.const") or al_equal(op, "h.refine")) else (deps if al_truthy(string_eq_at(op, 0, "v.")) else (deps if (al_truthy(string_eq_at(op, 0, "l.")) and
            (not (al_equal(op, "l.alloc") or
                al_equal(op, "l.alloc.fill") or
                al_equal(op, "l.gc.poll") or
                al_equal(op, "l.sys") or
                al_equal(op, "l.store.wb")))) else None))))
        return xa_be_x64_nogc_inst_deps(insts, al_wrap((i + 1)), n, d1)

# Scan every block, including cold overflow paths and tail jumps that leave
# no MIR safepoint in this frame but can still allocate in the destination.
# local
def xa_be_x64_nogc_blk_deps(blocks, i, n, deps):
    if ((deps is None) or (i >= n)):
        return deps
    else:
        blk = xa_air_v_blk_at(blocks, i)
        ins = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        op = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        d1 = (None if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) else (xa_be_x64_nogc_call_deps(op, args, xa_air_term_attrs(tm), deps) if (al_truthy(xa_air_v_call_op_p(op)) or al_equal(op, "tailcall.rt")) else (deps if (al_equal(op, "ret") or
            al_equal(op, "jump") or
            al_equal(op, "br") or
            al_equal(op, "switch") or
            al_equal(op, "unreachable")) else (deps if (al_equal(op, "trap") and (not al_equal(str(xa_air_v_op_arg1(head(args))), "user"))) else None))))
        return xa_be_x64_nogc_blk_deps(blocks, al_wrap((i + 1)), n, xa_be_x64_nogc_inst_deps(ins, 0, xa_air_v_ninsts(ins), d1))

# Collect optimistic candidates and edges. Calls to missing or GC-capable
# functions are rejected by pruning, while closed recursive cycles survive.
# local
def xa_be_x64_nogc_init(funcs, candidates, edges):
    if (funcs is None):
        return cons(candidates, edges)
    else:
        fn = head(funcs)
        nm = xa_air_fn_name(fn)
        blocks = xa_air_fn_blocks(fn)
        deps = xa_be_x64_nogc_blk_deps(blocks, 0, xa_air_v_nblks(blocks), True)
        return xa_be_x64_nogc_init(tail(funcs), (map_put(candidates, nm, True) if al_truthy(deps) else candidates), (cons(cons(nm, deps), edges) if pairp(deps) else edges))

# Prove transitive no-GC over the functions actually supplied to this backend
# invocation. External callees (including other XAO shards) remain unknown.
def xa_be_x64_compute_nogc_fns(funcs):
    init = xa_be_x64_nogc_init(funcs, {}, None)
    return xa_be_x64_map_or_nil(xa_be_x64_sv_fixpoint(tail(init), head(init)))

# Whitelist non-allocating runtime entries that never read/write `r12`/`r13` (neither inline nor out-of-line)
# and never require GC-rooted argv staging.
def xa_be_x64_rt_nhr_p(callee):
    return (
        (
            al_bool((not al_truthy(string_eq_at(callee, 0, "rt_arena_")))) and
            (
                al_bool((not al_truthy(xa_be_x64_rt_variadic_p(callee)))) and
                (
                    al_bool((not al_equal(callee, "rt_rem_slot"))) and
                    (
                        al_bool((not al_equal(callee, "rt_b_recv_stash_put"))) and
                        (
                            al_bool((not al_equal(callee, "rt_ffi_memset"))) and
                            (
                                al_bool((not al_equal(callee, "rt_fatal_str"))) and
                                (
                                    al_bool((not al_equal(callee, "rt_w1d_in_nursery"))) and
                                    (
                                        al_bool((not al_equal(callee, "rt_w1d_vec_writable"))) and
                                        (
                                            al_bool((not al_equal(callee, "rt_w1d_hash_seed"))) and
                                            (
                                                al_bool((not al_equal(callee, "rt_w1d_strbuf_writable"))) and
                                                (
                                                    al_bool((not al_equal(callee, "rt_b_equal"))) and
                                                    (
                                                        al_bool((not al_equal(callee, "rt_equal_bool"))) and
                                                        (
                                                            al_bool((not al_equal(callee, "rt_b_map_get"))) and
                                                            (
                                                                al_bool((not al_equal(callee, "rt_b_map_has"))) and
                                                                (
                                                                    al_bool((not al_equal(callee, "rt_b_map_get_raw"))) and
                                                                    (
                                                                        al_bool((not al_equal(callee, "rt_b_map_get_id_sub"))) and
                                                                        (
                                                                            al_bool((not al_equal(callee, "rt_b_map_has_raw"))) and
                                                                            (
                                                                                al_bool((not al_equal(callee, "rt_b_map_get_str_sub"))) and
                                                                                (
                                                                                    al_bool((not al_equal(callee, "rt_b_map_get_sym_raw"))) and
                                                                                    (
                                                                                        al_bool((not al_equal(callee, "rt_b_map_has_sym_raw"))) and
                                                                                        (
                                                                                            al_bool((not al_equal(callee, "rt_map_get_str_range"))) and
                                                                                            (
                                                                                                al_bool((not al_equal(callee, "rt_b_fx_add"))) and
                                                                                                (
                                                                                                    al_bool((not al_equal(callee, "rt_b_fx_sub"))) and
                                                                                                    (
                                                                                                        al_bool((not al_equal(callee, "rt_b_fx_mul"))) and
                                                                                                        (
                                                                                                            al_bool((not al_equal(callee, "rt_b_fx_div"))) and
                                                                                                            al_bool((not al_equal(callee, "rt_b_fx_mod")))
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
        if al_truthy(xa_be_x64_rt_nogc_p(callee))
        else None
    )

# Names of the raw-ABI module leaves (`no-tc`, such as Alien-S `call-leaf` targets) among the functions being compiled.
def xa_be_x64_leaf_fns(funcs, m):
    if (funcs is None):
        return m
    elif al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "no-tc")):
        return xa_be_x64_leaf_fns(tail(funcs), map_put(m, xa_air_fn_name(head(funcs)), True))
    else:
        return xa_be_x64_leaf_fns(tail(funcs), m)

# A non-safepoint `call.rt` (site `nogc` hint, no GC/alloc/io effects) to a `no-tc` leaf compiled in the same module:
# the callee runs without an Alien thread context, so it cannot reach the collector, and the caller's analysis may
# treat the site as an ordinary call-graph edge whose callee body is then checked transitively.
def xa_be_x64_leaf_call_p(op, callee, attrs, leaf_m):
    return (
        (
            (
                (
                    (
                        lambda ng:
                            (
                                al_bool((not (ng is None))) and
                                (
                                    al_bool((not (tail(ng) is None))) and
                                    al_bool(al_num_eq((tail(xa_air_v_attr_eff_mask(attrs, 0, None)) & 28), 0))
                                )
                            )
                    )(xa_air_v_get_attr(attrs, "nogc"))
                    if pairp(attrs)
                    else None
                )
                if (callee in leaf_m)
                else None
            )
            if al_equal(op, "call.rt")
            else None
        )
        if (not (leaf_m is None))
        else None
    )

# Classify a call for transitive no-heap-regs analysis (strictly stronger than `nogc`: rejects heap-reg RT helpers,
# variadic staging calls, and `ret-guard` tail calls lowered through `rt_tail_guard`, so `r12`/`r13` can be
# unlocked as callee-saved GPRs in uncounted frames).
# local
def xa_be_x64_nhr_call_deps(op, args, attrs, deps, leaf_m):
    callee = xa_air_v_callee_name(args)
    if ((callee is None) or
        al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")) or
        al_truthy(xa_air_v_has_attr_p(attrs, "ret-guard"))):
        return None
    elif al_truthy(xa_air_v_call_op_p(op)):
        return cons(callee, (None if al_eq(deps, True) else deps))
    elif al_truthy(xa_be_x64_rt_nhr_p(callee)):
        return deps
    elif al_truthy(xa_be_x64_leaf_call_p(op, callee, attrs, leaf_m)):
        return cons(callee, (None if al_eq(deps, True) else deps))
    else:
        return None

# Scan one block's instructions for no-heap-regs eligibility (excluding alloc, GC, WB, syscall, hp/hl, and fp.get).
# local
def xa_be_x64_nhr_inst_deps(insts, i, n, deps, leaf_m):
    if ((deps is None) or (i >= n)):
        return deps
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        d1 = (xa_be_x64_nhr_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps, leaf_m) if (al_truthy(xa_air_v_call_op_p(op)) or al_equal(op, "call.rt")) else (deps if (al_equal(op, "h.const") or al_equal(op, "h.refine")) else (deps if al_truthy(string_eq_at(op, 0, "v.")) else (deps if (al_truthy(string_eq_at(op, 0, "l.")) and
            (not (al_equal(op, "l.alloc") or
                al_equal(op, "l.alloc.fill") or
                al_equal(op, "l.gc.poll") or
                al_equal(op, "l.sys") or
                al_equal(op, "l.store.wb") or
                al_equal(op, "l.fp.get") or
                al_equal(op, "l.arena.enter") or
                al_equal(op, "l.arena.exit") or
                al_equal(op, "l.hp.get") or
                al_equal(op, "l.hp.set") or
                al_equal(op, "l.hl.get") or
                al_equal(op, "l.hl.set")))) else None))))
        return xa_be_x64_nhr_inst_deps(insts, al_wrap((i + 1)), n, d1, leaf_m)

# Scan all blocks of one function for no-heap-regs eligibility (rejecting handlers, user traps, and non-nhr calls).
# local
def xa_be_x64_nhr_blk_deps(blocks, i, n, deps, leaf_m):
    if ((deps is None) or (i >= n)):
        return deps
    else:
        blk = xa_air_v_blk_at(blocks, i)
        ins = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        op = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        d1 = (None if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) else (xa_be_x64_nhr_call_deps(op, args, xa_air_term_attrs(tm), deps, leaf_m) if (al_truthy(xa_air_v_call_op_p(op)) or al_equal(op, "tailcall.rt")) else (deps if (al_equal(op, "ret") or
            al_equal(op, "jump") or
            al_equal(op, "br") or
            al_equal(op, "switch") or
            al_equal(op, "unreachable")) else (deps if (al_equal(op, "trap") and (not al_equal(str(xa_air_v_op_arg1(head(args))), "user"))) else None))))
        return xa_be_x64_nhr_blk_deps(blocks, al_wrap((i + 1)), n, xa_be_x64_nhr_inst_deps(ins, 0, xa_air_v_ninsts(ins), d1, leaf_m), leaf_m)

# Collect optimistic no-heap-regs candidates and call-graph edges across `funcs` for GFP pruning.
# local
def xa_be_x64_nhr_init(funcs, candidates, edges, leaf_m):
    if (funcs is None):
        return cons(candidates, edges)
    else:
        fn = head(funcs)
        nm = xa_air_fn_name(fn)
        blocks = xa_air_fn_blocks(fn)
        deps = xa_be_x64_nhr_blk_deps(blocks, 0, xa_air_v_nblks(blocks), True, leaf_m)
        return xa_be_x64_nhr_init(tail(funcs), (map_put(candidates, nm, True) if al_truthy(deps) else candidates), (cons(cons(nm, deps), edges) if pairp(deps) else edges), leaf_m)

# Prove transitive no-heap-regs over `funcs`: functions in the returned map never read/write `r12`/`r13`
# directly or transitively (even across mutual recursion) and can unlock `r12`/`r13` as callee-saved GPRs.
def xa_be_x64_compute_nhr_fns(funcs):
    init = xa_be_x64_nhr_init(funcs, {}, None, xa_be_x64_leaf_fns(funcs, {}))
    return xa_be_x64_map_or_nil(xa_be_x64_sv_fixpoint(tail(init), head(init)))

# Build a hoisted `(nhr-fns . nhr-target)` context once per module/chunk (or nil when no function qualifies).
def xa_be_x64_mk_nhr_ctx(funcs, target):
    if ((target is None) or (not al_equal(xa_air_ra_tgt_name(target), "x86-64"))):
        return None
    else:
        nhr = xa_be_x64_compute_nhr_fns(funcs)
        if (nhr is None):
            return None
        else:
            return cons(nhr, xa_air_ra_target_x64_for_nhr(target))

# Single-function no-heap-regs check for callers without module-wide facts: succeeds on leaf, RT-nhr-only,
# or purely self-recursive functions.
def xa_be_x64_fn_local_nhr_p(air_fn):
    blocks = xa_air_fn_blocks(air_fn)
    deps = xa_be_x64_nhr_blk_deps(blocks, 0, xa_air_v_nblks(blocks), True, None)
    if (deps is None):
        return None
    elif al_eq(deps, True):
        return True
    else:
        return xa_be_x64_jrf_all_p(deps, xa_air_fn_name(air_fn))

# Initial IPRA state `(vec leaf-m name-m lbl-m callee-m)` (no-tc no-heap-regs leaves; callee name and label -> mask;
# leaves called from inside the module), or nil.
def xa_be_x64_ipra_init(funcs, nhr_ctx):
    nhr = (head(nhr_ctx) if pairp(nhr_ctx) else None)
    if (not al_truthy(xa_cmod_map_p(nhr))):
        return None
    else:
        leaf_m = xa_be_x64_ipra_leaf_set(funcs, nhr, {})
        if al_num_eq(al_len(leaf_m), 0):
            return None
        else:
            return [leaf_m, {}, {}, xa_be_x64_ipra_callees(funcs, leaf_m, {})]

# Leaves in `leaf-m` that some function in `funcs` reaches through a raw leaf call (xa-be-x64-leaf-call-p).
def xa_be_x64_ipra_callees(funcs, leaf_m, m):
    if (funcs is None):
        return m
    else:
        blocks = xa_air_fn_blocks(head(funcs))
        return xa_be_x64_ipra_callees(tail(funcs), leaf_m, xa_be_x64_ipra_callees_blks(blocks, 0, xa_air_v_nblks(blocks), leaf_m, m))

# Block walk of xa-be-x64-ipra-callees.
def xa_be_x64_ipra_callees_blks(blocks, i, n, leaf_m, m):
    if (i >= n):
        return m
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i))
        return xa_be_x64_ipra_callees_blks(blocks, al_wrap((i + 1)), n, leaf_m, xa_be_x64_ipra_callees_insts(insts, 0, xa_air_v_ninsts(insts), leaf_m, m))

# Instruction walk of xa-be-x64-ipra-callees.
def xa_be_x64_ipra_callees_insts(insts, j, n, leaf_m, m):
    if (j >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, j)
        args = xa_air_inst_args(ins)
        callee = (xa_air_v_callee_name(args) if pairp(args) else None)
        return xa_be_x64_ipra_callees_insts(insts, al_wrap((j + 1)), n, leaf_m, (
            map_put(m, callee, True)
            if (stringp(callee) and
                al_truthy(xa_be_x64_leaf_call_p(str(xa_air_inst_op(ins)), callee, xa_air_inst_attrs(ins), leaf_m)))
            else m
        ))

# True when `m` is a non-empty map (a module-wide fact set rather than a tag like 'local).
def xa_cmod_map_p(m):
    return (
        al_bool((not (m is None))) and
        (al_bool((not symbolp(m))) and (al_bool((not pairp(m))) and al_bool((al_len(m) > 0))))
    )

# Names of the `no-tc` functions in `funcs` that the no-heap-regs analysis proved (their r12/r13 are saved) and
# whose parameters and results are all integers or raw pointers (an FP/SIMD value crosses the call in XMM registers,
# which the narrowed clobbers never list).
def xa_be_x64_ipra_leaf_set(funcs, nhr, m):
    if (funcs is None):
        return m
    elif (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(head(funcs)), "no-tc")) and
        (xa_air_fn_name(head(funcs)) in nhr) and
        al_truthy(xa_be_x64_ipra_int_params_p(xa_air_fn_params(head(funcs)))) and
        al_truthy(xa_be_x64_ipra_int_tys_p(xa_air_fn_rets(head(funcs))))):
        return xa_be_x64_ipra_leaf_set(tail(funcs), nhr, map_put(m, xa_air_fn_name(head(funcs)), True))
    else:
        return xa_be_x64_ipra_leaf_set(tail(funcs), nhr, m)

# True for the integer and raw-pointer AIR types that travel in GPRs only.
def xa_be_x64_ipra_int_ty_p(ty):
    t0 = (ty if stringp(ty) else str(ty))
    return (
        al_equal(t0, "i64") or
        (
            al_equal(t0, "i32") or
            (al_equal(t0, "i16") or (al_equal(t0, "i8") or (al_equal(t0, "b1") or al_equal(t0, "ptr"))))
        )
    )

# True when every type in the list is an integer or raw pointer type.
def xa_be_x64_ipra_int_tys_p(tys):
    if (tys is None):
        return True
    elif al_truthy(xa_be_x64_ipra_int_ty_p(head(tys))):
        return xa_be_x64_ipra_int_tys_p(tail(tys))
    else:
        return None

# True when every `(name type)` parameter has an integer or raw pointer type.
def xa_be_x64_ipra_int_params_p(ps):
    if (ps is None):
        return True
    elif (pairp(head(ps)) and
        pairp(tail(head(ps))) and
        al_truthy(xa_be_x64_ipra_int_ty_p(nth(1, head(ps))))):
        return xa_be_x64_ipra_int_params_p(tail(ps))
    else:
        return None

# True when every call argument is an integer literal or an integer/pointer variable.
def xa_be_x64_ipra_int_args_p(args, valtbl):
    if (args is None):
        return True
    elif al_eq(xa_air_v_op_tag(head(args)), sym("imm-i")):
        return xa_be_x64_ipra_int_args_p(tail(args), valtbl)
    elif (al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
        al_truthy(xa_be_x64_ipra_int_ty_p(xa_air_v_op_type(head(args), valtbl)))):
        return xa_be_x64_ipra_int_args_p(tail(args), valtbl)
    else:
        return None

# True when every `(name type)` destination has an integer or raw pointer type.
def xa_be_x64_ipra_int_dsts_p(ds):
    if (ds is None):
        return True
    elif al_truthy(xa_be_x64_ipra_int_ty_p(xa_air_v_param_type(head(ds)))):
        return xa_be_x64_ipra_int_dsts_p(tail(ds))
    else:
        return None

# Records the clobber mask of a just-compiled leaf under its name and every entry label of its IR.
def xa_be_x64_ipra_record(ipra, fn, ir):
    if ((ipra is None) or (not (xa_air_fn_name(fn) in ipra[0]))):
        return ipra
    else:
        mask = xa_be_x64_ipra_ir_mask(ir, xa_be_x64_ipra_own_lbls(ir, {}), ipra[2], 0)
        if (mask < 0):
            return ipra
        else:
            return [
                ipra[0],
                map_put(ipra[1], xa_air_fn_name(fn), mask),
                xa_be_x64_ipra_put_lbls(ir, mask, ipra[2]),
                ipra[3]
            ]

# String labels defined in a function's IR (its entry label and aliases).
def xa_be_x64_ipra_own_lbls(ir, m):
    if (ir is None):
        return m
    elif (al_num_eq(head(head(ir)), 0) and stringp(nth(1, head(ir)))):
        return xa_be_x64_ipra_own_lbls(tail(ir), map_put(m, nth(1, head(ir)), True))
    else:
        return xa_be_x64_ipra_own_lbls(tail(ir), m)

# Maps every string label defined in `ir` to `mask`.
def xa_be_x64_ipra_put_lbls(ir, mask, m):
    if (ir is None):
        return m
    elif (al_num_eq(head(head(ir)), 0) and stringp(nth(1, head(ir)))):
        return xa_be_x64_ipra_put_lbls(tail(ir), mask, map_put(m, nth(1, head(ir)), mask))
    else:
        return xa_be_x64_ipra_put_lbls(tail(ir), mask, m)

# Mask contribution of a call or jump target: local numeric labels and the function's own labels add nothing, a
# no-return runtime error entry never comes back, a recorded leaf adds its mask, anything else is unknown (-1).
def xa_be_x64_ipra_tgt_mask(tgt, own, lbl_m):
    if numberp(tgt):
        return 0
    elif (not stringp(tgt)):
        return -1
    elif (tgt in own):
        return 0
    elif al_truthy(xa_be_x64_noreturn_rt_p(tgt)):
        return 0
    elif (tgt in lbl_m):
        return lbl_m.get(tgt)
    else:
        return -1

# GPRs (read or) written by one final IR instruction for IPRA, or -1 when it is outside the audited set or writes
# an FP/SIMD register.
def xa_be_x64_ipra_ins_mask(ins, own, lbl_m):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 9):
        return xa_be_x64_ipra_tgt_mask(nth(1, ins), own, lbl_m)
    elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6):
        return xa_be_x64_ipra_tgt_mask(nth(2, ins), own, lbl_m)
    elif al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8):
        return xa_be_x64_ipra_tgt_mask(nth(1, ins), own, lbl_m)
    elif al_equal(__xar_case_k, 20) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 75):
        return 0
    elif al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 57):
        return al_wrap((1 << (nth(1, ins) & 63)))
    elif al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 92):
        return -1
    else:
        return xa_be_x64_ccw_ins_gpr_mask(ins)

# Union of the instruction masks of `ir` restricted to the caller-saved GPRs (callee-saved ones are restored by
# every function's own frame), or -1 as soon as one instruction is unknown.
def xa_be_x64_ipra_ir_mask(ir, own, lbl_m, acc):
    if (ir is None):
        return (acc & 4039)
    else:
        m = xa_be_x64_ipra_ins_mask(head(ir), own, lbl_m)
        if (m < 0):
            return -1
        else:
            return xa_be_x64_ipra_ir_mask(tail(ir), own, lbl_m, (acc | m))

# Caller-saved allocatable GPR names by register number (r11 is the reserved scratch and never allocated).
def xa_be_x64_ipra_gpr_name(r):
    __xar_case_k = r
    if al_equal(__xar_case_k, 0):
        return "rax"
    elif al_equal(__xar_case_k, 1):
        return "rcx"
    elif al_equal(__xar_case_k, 2):
        return "rdx"
    elif al_equal(__xar_case_k, 6):
        return "rsi"
    elif al_equal(__xar_case_k, 7):
        return "rdi"
    elif al_equal(__xar_case_k, 8):
        return "r8"
    elif al_equal(__xar_case_k, 9):
        return "r9"
    elif al_equal(__xar_case_k, 10):
        return "r10"
    else:
        return None

# Register names for the bits of `mask` among `regs`.
def xa_be_x64_ipra_mask_names(regs, mask, acc):
    if (regs is None):
        return reverse(acc)
    elif al_num_eq((mask & al_wrap((1 << (head(regs) & 63)))), 0):
        return xa_be_x64_ipra_mask_names(tail(regs), mask, acc)
    else:
        return xa_be_x64_ipra_mask_names(tail(regs), mask, cons(xa_be_x64_ipra_gpr_name(head(regs)), acc))

# Narrow the MIR clobbers of every eligible raw leaf call (see xa-be-x64-ipra-site-mask) in `mir` (the
# xa-be-x64-build-mir-nogc result). MIR block i and instruction j mirror AIR block i, instruction j.
def xa_be_x64_ipra_apply(mir, air_fn, ipra_m):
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
                xa_be_x64_ipra_apply_blks(blocks, 0, xa_air_v_nblks(blocks), xa_air_ra_mfn_blks(mfn), ipra_m, xa_air_fn_valtbl(air_fn))
            ),
            tail(mir)
        )

# Rewrites the MIR blocks for xa-be-x64-ipra-apply, returning the updated block vector.
def xa_be_x64_ipra_apply_blks(blocks, i, n, mblks, ipra_m, valtbl):
    if (i >= n):
        return mblks
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blocks, i))
        mb = al_vec_ref(mblks, i)
        ms = xa_air_ra_mblk_minsts(mb)
        ms1 = xa_be_x64_ipra_apply_insts(insts, 0, xa_air_v_ninsts(insts), ms, ipra_m, valtbl)
        return xa_be_x64_ipra_apply_blks(blocks, al_wrap((i + 1)), n, (mblks if al_eq(ms1, ms) else vec_set(mblks, i, vec_set(mb, 4, ms1))), ipra_m, valtbl)

# Replaces each eligible call minst by a plain (non-call) instruction with the narrowed explicit clobbers, returning
# the updated instruction vector.
def xa_be_x64_ipra_apply_insts(insts, j, n, minsts, ipra_m, valtbl):
    if (j >= n):
        return minsts
    else:
        mi = al_vec_ref(minsts, j)
        mask = xa_be_x64_ipra_site_mask(xa_air_v_inst_at(insts, j), mi, ipra_m, valtbl)
        return xa_be_x64_ipra_apply_insts(insts, al_wrap((j + 1)), n, (
            vec_set(
                minsts,
                j,
                xa_air_ra_mk_minst(
                    mi[0],
                    mi[1],
                    mi[2],
                    cons("flags", xa_be_x64_ipra_mask_names([0, 1, 2, 6, 7, 8, 9, 10], mask, None)),
                    0
                )
            )
            if (mask >= 0)
            else minsts
        ), ipra_m, valtbl)

# Clobbered GPR mask of an eligible site, or -1: a `nogc` call.rt (no GC/alloc/io effects) with at most six
# integer/pointer arguments and results to a recorded leaf, whose MIR is a plain call (flag 2 only: no safepoint,
# cold-call or other bits). Clearing that flag only changes the allocator's crossing and clobber sets: frame layout,
# stack alignment and frameless decisions come from the AIR scan (xa-be-x64-scan-fn-frame), which still sees the call.
def xa_be_x64_ipra_site_mask(ins, mi, ipra_m, valtbl):
    args = xa_air_inst_args(ins)
    callee = (xa_air_v_callee_name(args) if pairp(args) else None)
    if (stringp(callee) and
        (callee in ipra_m) and
        al_num_eq(mi[4], 2) and
        (xa_list_len(tail(args)) <= 6) and
        al_truthy(xa_be_x64_ipra_int_args_p(tail(args), valtbl)) and
        al_truthy(xa_be_x64_ipra_int_dsts_p(xa_air_inst_dsts(ins))) and
        al_truthy(xa_be_x64_leaf_call_p(str(xa_air_inst_op(ins)), callee, xa_air_inst_attrs(ins), ipra_m))):
        return (ipra_m.get(callee) | (1 | xa_be_x64_ccw_entry_mask(xa_list_len(tail(args)))))
    else:
        return -1

# True when `insts[i..n)` uses ONLY strictly audited single-value ops, direct calls outside `mv-m`, and
# positive-allowlisted runtime entries in `rt-m` (rejects all closure/HOF/JIT/try/parallel/unwind/MV entries).
# local
def xa_air_ipa_svnm_local_insts_ok_p(insts, i: int, n: int, mv_m, rt_m) -> bool:
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if (pairp(ds) and pairp(tail(ds))):
            return None
        elif (al_equal(op, "call") or al_equal(op, "call.u")):
            cnm = (
                str(xa_air_v_op_arg1(head(args)))
                if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
                else ""
            )
            if (al_equal(cnm, "") or (cnm in mv_m)):
                return None
            else:
                return xa_air_ipa_svnm_local_insts_ok_p(insts, al_wrap((i + 1)), n, mv_m, rt_m)
        elif al_equal(op, "call.rt"):
            rtn = (
                str(xa_air_v_op_arg1(head(args)))
                if (pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
                else ""
            )
            if ((not al_equal(rtn, "")) and (al_truthy(xa_be_x64_peep_rt_sv_p(rtn)) or (rtn in rt_m))):
                return xa_air_ipa_svnm_local_insts_ok_p(insts, al_wrap((i + 1)), n, mv_m, rt_m)
            else:
                return None
        elif (al_equal(op, "h.const") or
            al_equal(op, "h.refine") or
            al_truthy(string_eq_at(op, 0, "v.")) or
            al_truthy((
                lambda info:
                    (
                        al_bool((not (info is None))) and
                        (
                            al_equal(nth(0, info), "l") and
                            (
                                al_bool((not al_equal(op, "l.tc.store"))) and
                                (al_bool((not al_equal(op, "l.sys"))) and al_bool((not al_equal(op, "l.arena.exit"))))
                            )
                        )
                    )
            )(xa_air_op_info(op)))):
            return xa_air_ipa_svnm_local_insts_ok_p(insts, al_wrap((i + 1)), n, mv_m, rt_m)
        else:
            return None

# True when every block in `blks[b..nb)` has only single-value returns/calls, no `mv-m` calls/tailcalls, and no `handler`.
# local
def xa_air_ipa_svnm_local_blks_ok_p(blks, b: int, nb: int, mv_m, rt_m) -> bool:
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        ins = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")):
            return None
        elif (al_equal(top, "tailcall") or al_equal(top, "tailcall.u")):
            if (pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")) and
                (not (str(xa_air_v_op_arg1(head(targs))) in mv_m)) and
                al_truthy(xa_air_ipa_svnm_local_insts_ok_p(ins, 0, al_len(ins), mv_m, rt_m))):
                return xa_air_ipa_svnm_local_blks_ok_p(blks, al_wrap((b + 1)), nb, mv_m, rt_m)
            else:
                return None
        elif ((al_equal(top, "ret") and (xa_list_len(targs) <= 1)) or
            al_equal(top, "jump") or
            al_equal(top, "br") or
            al_equal(top, "switch") or
            al_equal(top, "trap") or
            al_equal(top, "unreachable")):
            if al_truthy(xa_air_ipa_svnm_local_insts_ok_p(ins, 0, al_len(ins), mv_m, rt_m)):
                return xa_air_ipa_svnm_local_blks_ok_p(blks, al_wrap((b + 1)), nb, mv_m, rt_m)
            else:
                return None
        else:
            return None

# True when any `".lambda"` prefix of `nm` starting at `pos` appears in `mv-m`.
# local
def xa_air_m4b_in_mvm_dot(nm: str, pos: int, mv_m) -> bool:
    p = string_find(nm, ".lambda", pos)
    if (p < 0):
        return None
    elif ((p > 0) and (al_sub(nm, 0, p) in mv_m)):
        return True
    else:
        return xa_air_m4b_in_mvm_dot(nm, al_wrap((p + 1)), mv_m)

# True when any `"_"`-delimited owner prefix of `"__air_lam_<owner>_..."` starting at `pos` appears in `mv-m`.
# local
def xa_air_m4b_in_mvm_airlam(nm: str, pos: int, mv_m) -> bool:
    p = string_find(nm, "_", pos)
    if (p < 0):
        return None
    elif ((p > 10) and (al_sub(nm, 10, p) in mv_m)):
        return True
    else:
        return xa_air_m4b_in_mvm_airlam(nm, al_wrap((p + 1)), mv_m)

# True when `nm` or any lifted-lambda owner prefix (`<owner>.lambda*` or `__air_lam_<owner>_*`) appears in `mv-m`.
# local
def xa_air_m4b_in_mvm_p(nm: str, mv_m) -> bool:
    return (
        True
        if (nm in mv_m)
        else al_or(
            xa_air_m4b_in_mvm_dot(nm, 0, mv_m),
            lambda: (
                (
                    xa_air_m4b_in_mvm_airlam(nm, 10, mv_m)
                    if al_truthy(string_eq_at(nm, 0, "__air_lam_"))
                    else None
                )
                if (al_len(nm) > 10)
                else None
            )
        )
    )

# Tag one AIR-L function with `"sv-clean-x64"` inside a closed-world standalone ELF when outside `mv-m` (which holds
# every MV producer, every MV caller, every transitive tail-callee of any MV caller, and every non-clean callee when
# closures could be called by an MV caller) and locally proven single-value clean under positive allowlist `rt-m`.
def xa_air_ipa_svnm_tag_one_x64(fn, mv_ctx):
    mv_m = head(mv_ctx)
    rt_m = tail(mv_ctx)
    nm = str(xa_air_fn_name(fn))
    at = xa_air_fn_attrs(fn)
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if ((nb > 0) and
        (not al_truthy(xa_air_m4b_in_mvm_p(nm, mv_m))) and
        (xa_list_len(xa_air_fn_rets(fn)) <= 1) and
        (not al_truthy(xa_air_v_has_attr_p(at, "sv-nomv"))) and
        (not al_truthy(xa_air_v_has_attr_p(at, "sv-clean-x64"))) and
        (not al_truthy(xa_air_v_has_attr_p(at, "entry"))) and
        (not al_truthy(xa_air_v_has_attr_p(at, "ffi-export"))) and
        (not al_truthy(xa_air_v_has_attr_p(at, "no-tc"))) and
        (not al_truthy(xa_air_v_has_attr_p(at, "raw-mv"))) and
        (not al_truthy(xa_air_v_has_attr_p(at, "var-results"))) and
        (not al_truthy(xa_air_v_has_attr_p(at, "isr"))) and
        (not al_truthy(xa_air_v_has_attr_p(at, "noguard"))) and
        al_truthy(xa_air_ipa_svnm_local_blks_ok_p(blks, 0, nb, mv_m, rt_m))):
        return xa_air_mk_fn(
            xa_air_fn_name(fn),
            xa_air_fn_params(fn),
            xa_air_fn_rets(fn),
            xa_air_fn_effects(fn),
            xa_air_fn_caps(fn),
            blks,
            xa_air_fn_valtbl(fn),
            xa_air_fn_valord(fn),
            xa_air_fn_blkidx(fn),
            cons("sv-clean-x64", at)
        )
    else:
        return fn

# True when any instruction in `insts[i..n)` invokes `rt_ffi_f64_dot_norm_ptr` or has >1 destinations.
# local
def xa_air_ipa_svnm_insts_mv_p(insts, i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(insts, i)
        ds = xa_air_inst_dsts(ins)
        if (pairp(ds) and pairp(tail(ds))):
            return True
        else:
            op = str(xa_air_inst_op(ins))
            args = xa_air_inst_args(ins)
            if (al_equal(op, "call.rt") and
                pairp(args) and
                al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")) and
                al_equal(str(xa_air_v_op_arg1(head(args))), "rt_ffi_f64_dot_norm_ptr")):
                return True
            else:
                return xa_air_ipa_svnm_insts_mv_p(insts, al_wrap((i + 1)), n)

# True when any block of `blks[b..nb)` returns >1 values or executes a multi-value call.
# local
def xa_air_ipa_svnm_blks_mv_p(blks, b: int, nb: int) -> bool:
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (al_equal(top, "ret") and (xa_list_len(xa_air_term_args(tm)) > 1)):
            return True
        else:
            ins = xa_air_blk_insts(blk)
            if al_truthy(xa_air_ipa_svnm_insts_mv_p(ins, 0, al_len(ins))):
                return True
            else:
                return xa_air_ipa_svnm_blks_mv_p(blks, al_wrap((b + 1)), nb)

# True when any function in `fns` declares or emits multi-value returns or multi-result calls.
# local
def xa_air_ipa_svnm_any_mv_p(fns) -> bool:
    if (fns is None):
        return None
    else:
        fn = head(fns)
        at = xa_air_fn_attrs(fn)
        blks = xa_air_fn_blocks(fn)
        if ((xa_list_len(xa_air_fn_rets(fn)) > 1) or
            al_truthy(xa_air_v_has_attr_p(at, "raw-mv")) or
            al_truthy(xa_air_v_has_attr_p(at, "var-results")) or
            al_truthy(xa_air_ipa_svnm_blks_mv_p(blks, 0, al_len(blks)))):
            return True
        else:
            return xa_air_ipa_svnm_any_mv_p(tail(fns))

# Record direct tailcall targets of one non-clean function's blocks into `bad-tc`.
# local
def xa_air_ipa_svnm_dirty_tc_blks(blks, b: int, nb: int, bad_tc):
    if (b >= nb):
        return bad_tc
    else:
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        targs = (None if (tm is None) else xa_air_term_args(tm))
        m1 = (
            map_put(bad_tc, str(xa_air_v_op_arg1(head(targs))), True)
            if ((al_equal(top, "tailcall") or al_equal(top, "tailcall.u")) and
                pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
            else bad_tc
        )
        return xa_air_ipa_svnm_dirty_tc_blks(blks, al_wrap((b + 1)), nb, m1)

# Collect direct tailcall targets of every function in `fns` outside `clean-m`.
# local
def xa_air_ipa_svnm_dirty_tc(fns, clean_m, bad_tc):
    if (fns is None):
        return bad_tc
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        return xa_air_ipa_svnm_dirty_tc(tail(fns), clean_m, (
            bad_tc
            if (nm in clean_m)
            else (
                lambda blks:
                    xa_air_ipa_svnm_dirty_tc_blks(blks, 0, al_len(blks), bad_tc)
            )(xa_air_fn_blocks(fn))
        ))

# Attach `"sv-clean-x64"` to eligible callee-clean functions not tailcalled from non-clean callers.
# local
def xa_air_ipa_svnm_tag_clean_loop(fns, clean_m, bad_tc, acc):
    if (fns is None):
        return reverse(acc)
    else:
        fn = head(fns)
        nm = str(xa_air_fn_name(fn))
        at = xa_air_fn_attrs(fn)
        ok = (
            al_bool((nm in clean_m)) and
            (
                al_bool((not (nm in bad_tc))) and
                (
                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "sv-nomv")))) and
                    (
                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "sv-clean-x64")))) and
                        (
                            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "entry")))) and
                            (
                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))) and
                                (
                                    al_bool((not al_truthy(xa_air_v_has_attr_p(at, "no-tc")))) and
                                    (
                                        al_bool((not al_truthy(xa_air_v_has_attr_p(at, "raw-mv")))) and
                                        (
                                            al_bool((not al_truthy(xa_air_v_has_attr_p(at, "var-results")))) and
                                            (
                                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "isr")))) and
                                                al_bool((not al_truthy(xa_air_v_has_attr_p(at, "noguard"))))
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
        return xa_air_ipa_svnm_tag_clean_loop(tail(fns), clean_m, bad_tc, cons(
            (
                xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    xa_air_fn_params(fn),
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    xa_air_fn_blocks(fn),
                    xa_air_fn_valtbl(fn),
                    xa_air_fn_valord(fn),
                    xa_air_fn_blkidx(fn),
                    cons("sv-clean-x64", at)
                )
                if al_truthy(ok)
                else fn
            ),
            acc
        ))

# Whole-module `-O1`/`-O2` x86-64 `"sv-clean-x64"` tagger: in single-value modules with zero multi-value returns or
# multi-result calls, tags every callee-clean function (not tailcalled from a non-clean caller) so `xa-be-x64` elides
# dead 13-byte `mov qword gs:[224], 0` epilogue clears without changing optimizer attributes.
def xa_air_ipa_svnm_tag_clean_x64(fns):
    if ((fns is None) or al_truthy(xa_air_ipa_svnm_any_mv_p(fns))):
        return fns
    else:
        clean_m = xa_air_ipa_svnm_x64_clean_map(fns)
        if al_num_eq(al_len(clean_m), 0):
            return fns
        else:
            return xa_air_ipa_svnm_tag_clean_loop(fns, clean_m, xa_air_ipa_svnm_dirty_tc(fns, clean_m, {}), None)

# Compile one AIR-L function with optional module-wide single-value, GC, and no-heap-regs facts.
def xa_be_x64_compile_fn_with_facts_nhr(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx):
    return xa_be_x64_compile_fn_with_facts_ipra(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, None)

# As xa-be-x64-compile-fn-with-facts-nhr, also narrowing the clobbers of raw leaf calls to the callee masks in `ipra-m`.
def xa_be_x64_compile_fn_with_facts_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, ipra_m):
    mv_m = (
        fn_lbl_map.get(sym("xa-mv-excl-map"))
        if ((not (fn_lbl_map is None)) and (sym("xa-mv-excl-map") in fn_lbl_map))
        else None
    )
    air_l_fn = (xa_air_ipa_svnm_tag_one_x64(air_l_fn0, mv_m) if (not (mv_m is None)) else air_l_fn0)
    wide_site = xa_be_x64_wide_abi_site(air_l_fn)
    if (wide_site is None):
        return xa_be_x64_compile_fn_ra_sv_td_ipra(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, None, nogc_fns, nhr_ctx, ipra_m)
    else:
        return xa_air_err(("x64 SIMD: 256-bit vector crosses a function boundary as " + (wide_site + (" in " + str(xa_air_fn_name(air_l_fn))))))

# Compile one AIR-L function with optional module-wide single-value and GC facts (using local no-heap-regs check).
# local
def xa_be_x64_compile_fn_with_facts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns):
    return xa_be_x64_compile_fn_with_facts_nhr(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, sym("local"))

# Compile one AIR-L function to x86-64 IR, returning an error value (fail closed) when a 256-bit vector would cross
# a function boundary, which the SysV lowering cannot carry; otherwise `xa-be-x64-compile-fn-ra` does the work.
def xa_be_x64_compile_fn_with_tgt(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target):
    return xa_be_x64_compile_fn_with_facts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None, None)

# An empty map as nil, so the boolean-join consumers (all nil-guarded) skip their per-branch lookups.
def xa_be_x64_map_or_nil(m):
    if al_num_eq(al_len(m), 0):
        return None
    else:
        return m

# xa-be-x64-ra-remat with the raw leaf call clobbers narrowed by `ipra-m` (callee name -> clobbered GPR mask) and
# optional `fn-lbl-map` for exact self-tailcall label resolution. A function holding a dual-width AVX2 select
# (xa-air-opt-lv-avx2-p) whose allocation leaves a 256-bit instruction without a register-resident lowering (the fast
# allocator, or xa-be-x64-wide-unlowered-p: a spilled vector, or a load / store whose base and offset both spilled) is
# allocated again with every select sent to its 128-bit arm (xa-air-opt-lv-avx2-strip-fn), so it never fails to
# compile.
def xa_be_x64_ra_remat_ipra(air_fn00, fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map):
    dual = xa_air_opt_lv_avx2_p(air_fn00)
    r = (
        None
        if (al_truthy(dual) and al_truthy(fast_ra_p))
        else xa_be_x64_ra_remat_core(air_fn00, fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map)
    )
    if (al_truthy(dual) and
        ((r is None) or
            al_truthy(xa_be_x64_wide_unlowered_p(nth(0, r), nth(1, nth(1, r)), xa_air_ra_res_loc_map(nth(2, r)))))):
        return xa_be_x64_ra_remat_core(xa_air_opt_lv_avx2_strip_fn(air_fn00), fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map)
    else:
        return r

# Collect all `val` function parameter names of `params` (candidates whose tag witness may be elided or split).
def xa_be_x64_r1w_fix_params(params, acc):
    if (params is None):
        return acc
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        return xa_be_x64_r1w_fix_params(tail(params), (map_put(acc, nm, True) if al_equal(ty, "val") else acc))

# Scan `blocks[b..nb)` for bit 1 = any call/alloc/wb (`xa-air-l-r1w-calls-p`), bit 2 = any `tag0` `l.fix.word`.
def xa_be_x64_r1w_pneed_insts(insts, i, n, mask):
    if ((i >= n) or al_num_eq(mask, 3)):
        return mask
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        m1 = ((mask | 1) if al_truthy(xa_air_l_r1w_call_ins_p(ins)) else mask)
        m2 = (
            (m1 | 2)
            if (al_equal(op, "l.fix.word") and al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0")))
            else m1
        )
        return xa_be_x64_r1w_pneed_insts(insts, al_wrap((i + 1)), n, m2)

# True when `blocks[b..nb)` contains both a call/alloc safepoint and a `tag0` `l.fix.word`.
def xa_be_x64_r1w_pneed_p(blocks, b, nb, mask):
    if al_num_eq(mask, 3):
        return True
    elif (b >= nb):
        return None
    else:
        insts = xa_air_blk_insts(al_vec_ref(blocks, b))
        return xa_be_x64_r1w_pneed_p(blocks, al_wrap((b + 1)), nb, xa_be_x64_r1w_pneed_insts(insts, 0, al_len(insts), mask))

# True when `op` is a pure non-branching op that cannot split a MIR basic block between `l.val.bits` and `l.and`.
# local
def xa_be_x64_r1w_guard_safe_op_p(op):
    return (
        al_equal(op, "l.val.bits") or
        (
            al_equal(op, "l.or") or
            (
                al_equal(op, "l.and") or
                (
                    al_equal(op, "l.xor") or
                    (
                        al_equal(op, "l.add") or
                        (
                            al_equal(op, "l.sub") or
                            (
                                al_equal(op, "l.shl") or
                                (
                                    al_equal(op, "l.sar") or
                                    (
                                        al_equal(op, "l.shr") or
                                        (
                                            al_equal(op, "l.eq") or
                                            (
                                                al_equal(op, "l.ne") or
                                                (
                                                    al_equal(op, "l.lt") or
                                                    (
                                                        al_equal(op, "l.le") or
                                                        (
                                                            al_equal(op, "l.gt") or
                                                            (
                                                                al_equal(op, "l.ge") or
                                                                (
                                                                    al_equal(op, "l.ult") or
                                                                    (
                                                                        al_equal(op, "l.ule") or
                                                                        (
                                                                            al_equal(op, "l.ugt") or
                                                                            (
                                                                                al_equal(op, "l.uge") or
                                                                                (
                                                                                    al_equal(op, "l.load") or
                                                                                    (
                                                                                        al_equal(op, "l.loadx") or
                                                                                        (al_equal(op, "l.store") or (al_equal(op, "l.storex") or al_equal(op, "h.const")))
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

# Extract variable name `v` from 2-arg commutative `(op (var v) (imm-i k))` or `(op (imm-i k) (var v))`, else nil.
# local
def xa_be_x64_r1w_var_imm_eq(as_, k):
    if (not (pairp(as_) and pairp(tail(as_)) and (tail(tail(as_)) is None))):
        return None
    else:
        a0 = nth(0, as_)
        a1 = nth(1, as_)
        if (al_eq(xa_air_v_op_tag(a0), sym("var")) and
            al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(a1), k)):
            return xa_air_v_op_arg1(a0)
        elif (al_eq(xa_air_v_op_tag(a1), sym("var")) and
            al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(a0), k)):
            return xa_air_v_op_arg1(a1)
        else:
            return None

# Scan `insts[i..end)` collecting in-block `(l.val.bits v)` definitions for any `val` variable `v`,
# resetting whenever a MIR-block-splitting or unsafe op intervenes.
# local
def xa_be_x64_r1w_blk_bits(insts, i, end, bits_m):
    if (i >= end):
        return bits_m
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        ds = xa_air_inst_dsts(ins)
        as_ = xa_air_inst_args(ins)
        if (not al_truthy(xa_be_x64_r1w_guard_safe_op_p(op))):
            return xa_be_x64_r1w_blk_bits(insts, al_wrap((i + 1)), end, {})
        elif (al_equal(op, "l.val.bits") and
            pairp(ds) and
            (tail(ds) is None) and
            pairp(as_) and
            (tail(as_) is None) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("var"))):
            return xa_be_x64_r1w_blk_bits(insts, al_wrap((i + 1)), end, map_put(bits_m, xa_air_v_dst_name(head(ds)), xa_air_v_op_arg1(head(as_))))
        else:
            return xa_be_x64_r1w_blk_bits(insts, al_wrap((i + 1)), end, bits_m)

# Record `pos` under every GPR register saved to a non-GC raw slot in one CSP save pair list.
# local
def xa_be_x64_r1w_csp_raw_pairs(pos, pairs, m):
    if (pairs is None):
        return m
    else:
        sv = head(pairs)
        rl = nth(0, sv)
        sl = nth(1, sv)
        return xa_be_x64_r1w_csp_raw_pairs(pos, tail(pairs), (
            map_put(m, rl, cons(pos, m.get(rl)))
            if (al_truthy(xa_air_ra_raw_slot_p(sl)) and stringp(rl))
            else m
        ))

# Build `reg -> descending raw-CSP pos list` across RA `save-plan` (which is in ascending pos order).
# local
def xa_be_x64_r1w_csp_raw_pos(plan, m):
    if (plan is None):
        return m
    else:
        ent = head(plan)
        return xa_be_x64_r1w_csp_raw_pos(tail(plan), xa_be_x64_r1w_csp_raw_pairs(head(ent), tail(ent), m))

# Reverse every position list in `reg -> pos-list` map `m` so each list is ascending for `xa-air-ra-ranges-keep-across`.
# local
def xa_be_x64_r1w_rev_pos_m(ks, m, acc):
    if (ks is None):
        return acc
    else:
        return xa_be_x64_r1w_rev_pos_m(tail(ks), m, map_put(acc, head(ks), reverse(m.get(head(ks)))))

# Collect exact vreg IDs whose live ranges actually cross a CSP position where their assigned GPR is raw-saved.
# local
def xa_be_x64_r1w_csp_raw_vids_loop(ivs, loc_map, rpos_m, acc):
    if (ivs is None):
        return acc
    else:
        iv = head(ivs)
        vid = iv[0]
        loc = loc_map.get(vid)
        ps = (rpos_m.get(loc) if stringp(loc) else None)
        hit = (pairp(ps) and pairp(xa_air_ra_ranges_keep_across(ps, xa_air_ra_iv_ranges(iv), None)))
        return xa_be_x64_r1w_csp_raw_vids_loop(tail(ivs), loc_map, rpos_m, (map_put(acc, vid, True) if al_truthy(hit) else acc))

# Compute the set of vreg IDs live across at least one CSP raw-slot save of their assigned GPR.
# local
def xa_be_x64_r1w_csp_raw_vids(ra, loc_map):
    plan = xa_air_ra_res_save_plan(ra)
    if (plan is None):
        return {}
    else:
        rpm0 = xa_be_x64_r1w_csp_raw_pos(plan, {})
        if al_num_eq(al_len(rpm0), 0):
            return {}
        else:
            rpm = xa_be_x64_r1w_rev_pos_m(map_keys(rpm0), rpm0, {})
            ivi = xa_air_ra_res_ivinfo(ra)
            if (ivi is None):
                return {}
            else:
                return xa_be_x64_r1w_csp_raw_vids_loop(xa_air_ra_ivinfo_ivs(ivi), loc_map, rpm, {})

# True when SSA name `vn` is spilled to a non-GC raw stack slot (which can become raw `vkind = 2` via slot sharing/merges).
# Note: paired straight-line CSP raw save/restore of a non-raw `vkind in {1, 3}, nfx = 0` GPR clears `rslots[off]` before
# the cold call and reloads `vkind = 3, nfx = 0` (still R1-safe), losing only `aux.dec` (blocked via `raw-vids` below).
# local
def xa_be_x64_r1w_raw_spilled_p(vn, vmap, loc_map):
    vid = xa_air_ra_vmap_get(vmap, vn)
    loc = (None if (vid is None) else loc_map.get(vid))
    return (xa_air_ra_raw_slot_p(loc) if (not (loc is None)) else None)

# True when SSA name `vn` is assigned a GPR (not a stack slot).
# local
def xa_be_x64_r1w_gpr_clean_p(vn, vmap, loc_map):
    vid = xa_air_ra_vmap_get(vmap, vn)
    loc = (None if (vid is None) else loc_map.get(vid))
    return stringp(loc)

# True when SSA name `vn` is assigned a GPR in `rax..r11` (tracked by MIR `aux.dec`, bits 48..59) and not live across
# any CSP raw-slot save (which clobbers `aux.dec` across the cold call).
# local
def xa_be_x64_r1w_dec_reg_p(vn, vmap, loc_map, raw_vids):
    vid = xa_air_ra_vmap_get(vmap, vn)
    loc = (None if (vid is None) else loc_map.get(vid))
    return (
        stringp(loc) and
        (
            al_bool((not (vid in raw_vids))) and
            (
                al_bool((not al_equal(loc, "r12"))) and
                (
                    al_bool((not al_equal(loc, "r13"))) and
                    (
                        al_bool((not al_equal(loc, "r14"))) and
                        (
                            al_bool((not al_equal(loc, "r15"))) and
                            (al_bool((not al_equal(loc, "rsp"))) and al_bool((not al_equal(loc, "rbp"))))
                        )
                    )
                )
            )
        )
    )

# Match a block's fused MIR fixnum tag-guard exit (`[(l.or b0 b1)] (l.and x 7) (l.eq/l.ne m 0) (br c T F)`),
# returning `(cons checked-succ-bid guarded-ssa-names)` bound strictly to the checked branch polarity, else nil.
# Credits `xname` (in GPR, always refined to `vkind=1, aux.fx=1, nfx=0` by `xav-fx-guard-mask`), and credits its
# `val` source `p` only when `p` is an immutable entry param (block 0 has no back-edge, so `nfx=0` even in a
# `gc-slot`) or GPR-resident (`vid(r_x)==vid(r_p)`).
# local
def xa_be_x64_r1w_blk_guard(blk, blocks, blkidx, pm0, ucm, vmap, loc_map):
    tm = xa_air_blk_term(blk)
    ta = (None if (tm is None) else xa_air_term_args(tm))
    insts = xa_air_blk_insts(blk)
    ni = al_len(insts)
    if (not ((ni >= 2) and
        (not (tm is None)) and
        al_equal(str(xa_air_term_op(tm)), "br") and
        (xa_air_term_attrs(tm) is None) and
        al_num_eq(xa_list_len(ta), 3) and
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")))):
        return None
    else:
        cname = xa_air_v_op_arg1(nth(0, ta))
        tref = nth(1, ta)
        fref = nth(2, ta)
        tnm = xa_air_v_op_arg1(tref)
        fnm = xa_air_v_op_arg1(fref)
        tid = blkidx.get(tnm)
        fid = blkidx.get(fnm)
        last_ins = al_vec_ref(insts, al_wrap((ni - 1)))
        lop = str(xa_air_inst_op(last_ins))
        lds = xa_air_inst_dsts(last_ins)
        mname = (
            xa_be_x64_r1w_var_imm_eq(xa_air_inst_args(last_ins), 0)
            if ((al_equal(lop, "l.eq") or al_equal(lop, "l.ne")) and
                pairp(lds) and
                (tail(lds) is None) and
                al_equal(xa_air_v_dst_name(head(lds)), cname) and
                al_equal(xa_be_x64_use_cnt(ucm, cname), 1))
            else None
        )
        succ_id = (-1 if (mname is None) else (tid if al_equal(lop, "l.eq") else fid))
        succ_ref = (tref if al_equal(lop, "l.eq") else fref)
        if ((mname is None) or
            (not numberp(tid)) or
            (not numberp(fid)) or
            al_num_eq(tid, fid) or
            (not numberp(succ_id)) or
            (succ_id <= 0) or
            (not (nth(2, succ_ref) is None)) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, succ_id)), "handler")) or
            (not al_equal(xa_be_x64_use_cnt(ucm, mname), 1))):
            return None
        else:
            prev_ins = al_vec_ref(insts, al_wrap((ni - 2)))
            pop = str(xa_air_inst_op(prev_ins))
            pds = xa_air_inst_dsts(prev_ins)
            xname = (
                xa_be_x64_r1w_var_imm_eq(xa_air_inst_args(prev_ins), 7)
                if (al_equal(pop, "l.and") and
                    pairp(pds) and
                    (tail(pds) is None) and
                    al_equal(xa_air_v_dst_name(head(pds)), mname) and
                    al_equal(str(xa_air_v_param_type(head(pds))), "i64"))
                else None
            )
            if (xname is None):
                return None
            else:
                bm2 = xa_be_x64_r1w_blk_bits(insts, 0, al_wrap((ni - 2)), {})
                if (xname in bm2):
                    p = bm2.get(xname)
                    if al_truthy(xa_be_x64_r1w_gpr_clean_p(xname, vmap, loc_map)):
                        p_ok = (
                            (True if (p in pm0) else xa_be_x64_r1w_gpr_clean_p(p, vmap, loc_map))
                            if (not al_truthy(xa_be_x64_r1w_raw_spilled_p(p, vmap, loc_map)))
                            else None
                        )
                        return cons(succ_id, ([p, xname] if al_truthy(p_ok) else [xname]))
                    else:
                        return None
                elif (ni < 3):
                    return None
                else:
                    ins3 = al_vec_ref(insts, al_wrap((ni - 3)))
                    op3 = str(xa_air_inst_op(ins3))
                    ds3 = xa_air_inst_dsts(ins3)
                    as3 = xa_air_inst_args(ins3)
                    if (not (al_equal(op3, "l.or") and
                        pairp(ds3) and
                        (tail(ds3) is None) and
                        al_equal(xa_air_v_dst_name(head(ds3)), xname) and
                        al_equal(xa_be_x64_use_cnt(ucm, xname), 1) and
                        pairp(as3) and
                        pairp(tail(as3)) and
                        (tail(tail(as3)) is None) and
                        al_eq(xa_air_v_op_tag(nth(0, as3)), sym("var")) and
                        al_eq(xa_air_v_op_tag(nth(1, as3)), sym("var")))):
                        return None
                    else:
                        b0 = xa_air_v_op_arg1(nth(0, as3))
                        b1 = xa_air_v_op_arg1(nth(1, as3))
                        bm3 = xa_be_x64_r1w_blk_bits(insts, 0, al_wrap((ni - 3)), {})
                        if ((b0 in bm3) and
                            (b1 in bm3) and
                            al_truthy(xa_be_x64_r1w_gpr_clean_p(xname, vmap, loc_map)) and
                            al_truthy(xa_be_x64_r1w_gpr_clean_p(b0, vmap, loc_map)) and
                            al_truthy(xa_be_x64_r1w_gpr_clean_p(b1, vmap, loc_map))):
                            p0 = bm3.get(b0)
                            p1 = bm3.get(b1)
                            g0 = [b0, b1]
                            g1 = (
                                cons(p0, g0)
                                if ((not al_truthy(xa_be_x64_r1w_raw_spilled_p(p0, vmap, loc_map))) and
                                    ((p0 in pm0) or al_truthy(xa_be_x64_r1w_gpr_clean_p(p0, vmap, loc_map))))
                                else g0
                            )
                            g2 = (
                                cons(p1, g1)
                                if ((not al_truthy(xa_be_x64_r1w_raw_spilled_p(p1, vmap, loc_map))) and
                                    ((p1 in pm0) or al_truthy(xa_be_x64_r1w_gpr_clean_p(p1, vmap, loc_map))))
                                else g1
                            )
                            return cons(succ_id, g2)
                        else:
                            return None

# Precompute `xa-be-x64-r1w-blk-guard` for every block `0..nb-1` into a vector.
# local
def xa_be_x64_r1w_all_guards(blocks, b, nb, blkidx, pm0, ucm, vmap, loc_map, acc):
    if (b >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_be_x64_r1w_all_guards(blocks, al_wrap((b + 1)), nb, blkidx, pm0, ucm, vmap, loc_map, cons(xa_be_x64_r1w_blk_guard(al_vec_ref(blocks, b), blocks, blkidx, pm0, ucm, vmap, loc_map), acc))

# Intersect map `m1` (whose keys are `ks`) with map `m2`.
# local
def xa_be_x64_r1w_map_inter(ks, m1, m2, acc):
    if (ks is None):
        return acc
    elif (head(ks) in m2):
        return xa_be_x64_r1w_map_inter(tail(ks), m1, m2, map_put(acc, head(ks), True))
    else:
        return xa_be_x64_r1w_map_inter(tail(ks), m1, m2, acc)

# Guard fact map holding along edge `src -> dst` given `g-in` (`bid -> guard-map`) and `guards`.
# local
def xa_be_x64_r1w_edge_guards(src, dst, g_in, guards):
    gb0 = g_in.get(src)
    gb = ({} if (gb0 is None) else gb0)
    gd = al_vec_ref(guards, src)
    if ((not (gd is None)) and al_num_eq(dst, head(gd))):
        return xa_obj_x64_str_set(tail(gd), gb)
    else:
        return gb

# Propagate guard facts from block `b` across its terminator target operands `ops` into `g-in`, returning `(g-in . chg)`.
# local
def xa_be_x64_r1w_gf_edges(b, ops, blocks, blkidx, guards, g_in, chg):
    if (ops is None):
        return cons(g_in, chg)
    else:
        a = head(ops)
        br = (a if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) else (nth(2, a) if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) else None))
        sid = (None if (br is None) else blkidx.get(xa_air_v_op_arg1(br)))
        if ((not numberp(sid)) or
            (sid <= 0) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, sid)), "handler"))):
            return xa_be_x64_r1w_gf_edges(b, tail(ops), blocks, blkidx, guards, g_in, chg)
        else:
            eg = xa_be_x64_r1w_edge_guards(b, sid, g_in, guards)
            cur = g_in.get(sid)
            if (cur is None):
                return xa_be_x64_r1w_gf_edges(b, tail(ops), blocks, blkidx, guards, map_put(g_in, sid, eg), True)
            else:
                inter = xa_be_x64_r1w_map_inter(map_keys(cur), cur, eg, {})
                if (al_len(inter) < al_len(cur)):
                    return xa_be_x64_r1w_gf_edges(b, tail(ops), blocks, blkidx, guards, map_put(g_in, sid, inter), True)
                else:
                    return xa_be_x64_r1w_gf_edges(b, tail(ops), blocks, blkidx, guards, g_in, chg)

# One forward intersection sweep of guard facts across `blocks[b..nb)`.
# local
def xa_be_x64_r1w_gf_sweep(blocks, b, nb, blkidx, guards, g_in, chg):
    if (b >= nb):
        return cons(g_in, chg)
    elif (not (b in g_in)):
        return xa_be_x64_r1w_gf_sweep(blocks, al_wrap((b + 1)), nb, blkidx, guards, g_in, chg)
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        if (tm is None):
            return xa_be_x64_r1w_gf_sweep(blocks, al_wrap((b + 1)), nb, blkidx, guards, g_in, chg)
        else:
            r = xa_be_x64_r1w_gf_edges(b, xa_air_term_args(tm), blocks, blkidx, guards, g_in, chg)
            return xa_be_x64_r1w_gf_sweep(blocks, al_wrap((b + 1)), nb, blkidx, guards, head(r), tail(r))

# Compute greatest-fixpoint forward intersection guard facts `g-in` (`bid -> guard-map`; empty on block 0, handlers,
# and unreachable/unguarded paths).
# local
def xa_be_x64_r1w_guard_flow_loop(blocks, nb, blkidx, guards, g_in):
    r = xa_be_x64_r1w_gf_sweep(blocks, 0, nb, blkidx, guards, g_in, None)
    if al_truthy(tail(r)):
        return xa_be_x64_r1w_guard_flow_loop(blocks, nb, blkidx, guards, head(r))
    else:
        return head(r)

# Seed empty guard facts for every `handler` block in `blocks[b..nb)` (entered by implicit `h.catch.enter` edges).
# local
def xa_be_x64_r1w_gf_seed_handlers(blocks, b, nb, m):
    if (b >= nb):
        return m
    elif al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler")):
        return xa_be_x64_r1w_gf_seed_handlers(blocks, al_wrap((b + 1)), nb, map_put(m, b, {}))
    else:
        return xa_be_x64_r1w_gf_seed_handlers(blocks, al_wrap((b + 1)), nb, m)

# Initialize `g-in` (block 0 and every handler -> `(map)`) and solve forward intersection guard flow.
# local
def xa_be_x64_r1w_guard_flow(blocks, nb, blkidx, guards):
    return xa_be_x64_r1w_guard_flow_loop(blocks, nb, blkidx, guards, xa_be_x64_r1w_gf_seed_handlers(blocks, 0, nb, map_put({}, 0, {})))

# True when `op` is `l.mul`/`l.mul.ovf` with an immediate multiple of 8 (proves `aux.fx = 1` in MIR `imul-rri`/`imul-rr`).
# local
def xa_be_x64_r1w_mul8_p(op, args):
    return (
        (al_equal(op, "l.mul") or al_equal(op, "l.mul.ovf")) and
        (
            pairp(args) and
            (
                pairp(tail(args)) and
                (
                    (
                        al_eq(xa_air_v_op_tag(nth(0, args)), sym("imm-i")) and
                        (
                            numberp(xa_air_v_op_arg1(nth(0, args))) and
                            (
                                al_bool((not f64p(xa_air_v_op_arg1(nth(0, args))))) and
                                al_bool(al_num_eq((xa_air_v_op_arg1(nth(0, args)) % 8), 0))
                            )
                        )
                    ) or
                    (
                        al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                        (
                            numberp(xa_air_v_op_arg1(nth(1, args))) and
                            (
                                al_bool((not f64p(xa_air_v_op_arg1(nth(1, args))))) and
                                al_bool(al_num_eq((xa_air_v_op_arg1(nth(1, args)) % 8), 0))
                            )
                        )
                    )
                )
            )
        )
    )

# True when `ins` proves low-3-bits-zero `aux.fx = 1` unconditionally in x86-64 MIR (`l.and %8==0`, `l.shl >=3`,
# or `l.mul`/`l.mul.ovf` by an immediate multiple of 8).
# local
def xa_be_x64_r1w_clears_x64_p(ins):
    return al_or(
        xa_air_l_r1w_clears_p(ins),
        lambda: xa_be_x64_r1w_mul8_p(str(xa_air_inst_op(ins)), xa_air_inst_args(ins))
    )

# True when operand `a` is an immediate multiple of 8 or a var proven `vkind = 1, nfx = 0` in `ok-i64` or block guard `gb`.
# local
def xa_be_x64_r1w_vk1_arg_p(a, ok_i64, gb):
    tg = xa_air_v_op_tag(a)
    if al_eq(tg, sym("imm-i")):
        k = xa_air_v_op_arg1(a)
        return (numberp(k) and (al_bool((not f64p(k))) and al_bool(al_num_eq((k % 8), 0))))
    elif al_eq(tg, sym("var")):
        v = xa_air_v_op_arg1(a)
        return (al_bool((v in ok_i64)) or al_bool((v in gb)))
    else:
        return None

# Collect `val` function parameter names whose ABI entry `vkind` is `1` (strictly the first 6 GPR ABI slots, excluding
# `f64`/`f32` XMM params; params 7+ load from `gs:[512..]` with `vkind = 3` and require a bound dominated fixnum guard).
# local
def xa_be_x64_r1w_entry_vk1_vals(params, gpr_i, acc):
    if (params is None):
        return acc
    else:
        p = head(params)
        nm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        is_fp = (al_equal(ty, "f64") or al_equal(ty, "f32"))
        next_g = (gpr_i if al_truthy(is_fp) else al_wrap((gpr_i + 1)))
        ok = (al_equal(ty, "val") and al_bool((gpr_i < 6)))
        return xa_be_x64_r1w_entry_vk1_vals(tail(params), next_g, (map_put(acc, nm, True) if al_truthy(ok) else acc))

# True when `a` is an `'imm-i` operand fitting in a signed 32-bit x86-64 `imm32` (for `imul-rri` op 77).
# local
def xa_be_x64_r1w_imm32_p(a):
    return (
        (
            lambda k:
                (
                    numberp(k) and
                    (al_bool((not f64p(k))) and (al_bool((k >= -2147483648)) and al_bool((k <= 2147483647))))
                )
        )(xa_air_v_op_arg1(a))
        if al_eq(xa_air_v_op_tag(a), sym("imm-i"))
        else None
    )

# True when `i64` instruction `ins` preserves `vkind = 1, nfx = 0` in x86-64 MIR (`xav-amir-update-vkind`) given
# `ok-val`, `ok-i64`, block guard map `gb`, and in-block decoded-fixnum (`sar 3` in `rax..r11`) map `dec-m`.
# local
def xa_be_x64_r1w_preserves_vk1_p(ins, ok_val, ok_i64, gb, dec_m):
    op = str(xa_air_inst_op(ins))
    as_ = xa_air_inst_args(ins)
    if al_truthy(xa_be_x64_r1w_clears_x64_p(ins)):
        return True
    elif al_equal(op, "l.val.bits"):
        return (
            (
                (lambda v: (al_bool((v in ok_val)) or al_bool((v in gb))))(xa_air_v_op_arg1(head(as_)))
                if al_eq(xa_air_v_op_tag(head(as_)), sym("var"))
                else None
            )
            if pairp(as_)
            else None
        )
    elif (al_equal(op, "l.add") or
        al_equal(op, "l.sub") or
        al_equal(op, "l.or") or
        al_equal(op, "l.xor") or
        al_equal(op, "l.and") or
        al_equal(op, "l.add.ovf") or
        al_equal(op, "l.sub.ovf")):
        return (
            (
                (
                    xa_be_x64_r1w_vk1_arg_p(nth(1, as_), ok_i64, gb)
                    if al_truthy(xa_be_x64_r1w_vk1_arg_p(nth(0, as_), ok_i64, gb))
                    else None
                )
                if pairp(tail(as_))
                else None
            )
            if pairp(as_)
            else None
        )
    elif (al_equal(op, "l.shl") and
        pairp(as_) and
        pairp(tail(as_)) and
        al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
        al_truthy(xa_be_x64_r1w_vk1_arg_p(nth(0, as_), ok_i64, gb))):
        return True
    elif ((al_equal(op, "l.mul") or al_equal(op, "l.mul.ovf")) and pairp(as_) and pairp(tail(as_))):
        a0 = nth(0, as_)
        a1 = nth(1, as_)
        return al_or(
            (
                xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb)
                if al_truthy(xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb))
                else None
            ),
            lambda: al_or(
                (xa_be_x64_r1w_imm32_p(a1) if al_truthy(xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb)) else None),
                lambda: al_or(
                    (
                        (xa_be_x64_r1w_imm32_p(a0) if al_truthy(xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb)) else None)
                        if al_equal(op, "l.mul")
                        else None
                    ),
                    lambda: al_or(
                        (
                            (al_eq(xa_air_v_op_tag(a1), sym("var")) and al_bool((xa_air_v_op_arg1(a1) in dec_m)))
                            if al_truthy(xa_be_x64_r1w_vk1_arg_p(a0, ok_i64, gb))
                            else None
                        ),
                        lambda: (
                            (al_eq(xa_air_v_op_tag(a0), sym("var")) and al_bool((xa_air_v_op_arg1(a0) in dec_m)))
                            if al_truthy(xa_be_x64_r1w_vk1_arg_p(a1, ok_i64, gb))
                            else None
                        )
                    )
                )
            )
        )
    elif (al_equal(op, "l.select") and (xa_list_len(as_) >= 3)):
        return (
            xa_be_x64_r1w_vk1_arg_p(nth(2, as_), ok_i64, gb)
            if al_truthy(xa_be_x64_r1w_vk1_arg_p(nth(1, as_), ok_i64, gb))
            else None
        )
    else:
        return None

# Strict positive allowlist of runtime helpers proven disjoint from both `xav-rt-i64-unbox-p` and `xav-rt-nonfx-ret-p`
# AND never inline-expanded by `xa-be-x64-emit-call-rt` (`src/xa_be_x64_isel_a2.aln`, which only inlines
# `rt_w1d_{in_nursery,vec_writable,hash_seed}`), so every allowlisted site emits `(9 rt-name)` and `xav-amir-call-post-st`
# unconditionally assigns `vkind = 1, nfx = 0` to its `"val"` return in `rax`.
# local
def xa_be_x64_r1w_rt_vk1_p(tgt):
    return (
        (lambda __xar_k: (True if al_equal(__xar_k, "rt_b_bytes_skip_ws") or al_equal(__xar_k, "rt_b_bytes_scan_atom") or al_equal(__xar_k, "rt_b_bytes_find_byte") or al_equal(__xar_k, "rt_b_bytes_find_byte_in") or al_equal(__xar_k, "rt_b_bytes_find_html_special") or al_equal(__xar_k, "rt_b_len") or al_equal(__xar_k, "rt_b_vec_len") or al_equal(__xar_k, "rt_b_str_len") or al_equal(__xar_k, "rt_b_map_len") or al_equal(__xar_k, "rt_b_at") or al_equal(__xar_k, "rt_b_vec_ref") or al_equal(__xar_k, "rt_b_car") or al_equal(__xar_k, "rt_b_cdr") or al_equal(__xar_k, "rt_b_nth") or al_equal(__xar_k, "rt_b_map_get") or al_equal(__xar_k, "rt_b_map_get_id_sub") or al_equal(__xar_k, "rt_b_map_get_sym_raw") or al_equal(__xar_k, "rt_b_map_has_sym_raw") or al_equal(__xar_k, "rt_b_map_get_str_sub") or al_equal(__xar_k, "rt_add2") or al_equal(__xar_k, "rt_sub2") or al_equal(__xar_k, "rt_mul2") or al_equal(__xar_k, "rt_div2") or al_equal(__xar_k, "rt_mod2") or al_equal(__xar_k, "rt_neg") or al_equal(__xar_k, "rt_add2_fold") or al_equal(__xar_k, "rt_sub2_fold") or al_equal(__xar_k, "rt_mul2_fold") or al_equal(__xar_k, "rt_i64_to_val") or al_equal(__xar_k, "rt_u64_to_val") or al_equal(__xar_k, "rt_str_range_to_sym") or al_equal(__xar_k, "rt_str_range_to_str") else None))(tgt)
        if stringp(tgt)
        else None
    )

# True when string `s` ends with `"$f64"` (f64-ABI callee whose `ret-vk` is raw `2` in `xav-amir-call-post-st`).
# local
def xa_be_x64_r1w_f64abi_p(s):
    return (
        (string_eq_at(s, al_wrap((al_len(s) - 4)), "$f64") if (al_len(s) >= 4) else None)
        if stringp(s)
        else None
    )

# True when `tgt` is in the caller's `ipra-m` map (IPRA call where `rdx/rcx/r8` do not receive `vkind = 1` in IRV).
# local
def xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m):
    return (stringp(tgt) and (al_bool((not (ipra_m is None))) and al_bool((tgt in ipra_m))))

# Seed all leading `"val"` destinations `0..3` of a non-IPRA, non-`$f64` `mv-exact` direct user call into `ok-val`
# (`rax/rdx/rcx/r8` all receive `vkind = 1, nfx = 0` in `xav-amir-call-post-st` without `mov $7` / `cmovge`).
# local
def xa_be_x64_r1w_seed_mv_vals(ds, idx, ok_val):
    if ((ds is None) or (idx >= 4)):
        return ok_val
    else:
        d = head(ds)
        if al_equal(str(xa_air_v_param_type(d)), "val"):
            return xa_be_x64_r1w_seed_mv_vals(tail(ds), al_wrap((idx + 1)), map_put(ok_val, xa_air_v_dst_name(d), True))
        else:
            return ok_val

# True when `ins` is a `call`/`call.u`/`call.clo`/`call.rt` whose `"val"` dst in `rax` unconditionally gets `vkind = 1, nfx = 0`.
# local
def xa_be_x64_r1w_call_vk1_p(op, as_, ipra_m):
    if al_equal(op, "call.clo"):
        return True
    elif (al_equal(op, "call") or al_equal(op, "call.u")):
        tgt = (xa_air_v_callee_name(as_) if pairp(as_) else None)
        return (
            stringp(tgt) and
            (
                al_bool((not al_truthy(xa_be_x64_r1w_f64abi_p(tgt)))) and
                (
                    al_bool((not al_truthy(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m)))) or
                    al_bool((not al_num_eq((ipra_m.get(tgt) & 1), 0)))
                )
            )
        )
    elif al_equal(op, "call.rt"):
        tgt = (xa_air_v_callee_name(as_) if pairp(as_) else None)
        return (
            (
                al_bool((not al_truthy(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m)))) or
                al_bool((not al_num_eq((ipra_m.get(tgt) & 1), 0)))
            )
            if al_truthy(xa_be_x64_r1w_rt_vk1_p(tgt))
            else None
        )
    else:
        return None

# True when a multi-dst `mv-exact` direct call guarantees `vkind = 1, nfx = 0` on `rax/rdx/rcx/r8` in `xav-amir-call-post-st`.
# local
def xa_be_x64_r1w_mv_call_vk1_p(op, as_, attrs, ipra_m):
    return (
        (
            (
                (
                    lambda tgt:
                        (
                            stringp(tgt) and
                            (
                                al_bool((not al_equal(tgt, "rt_b_funcall"))) and
                                (
                                    al_bool((not al_truthy(xa_be_x64_r1w_f64abi_p(tgt)))) and
                                    al_bool((not al_truthy(xa_be_x64_r1w_ipra_tgt_p(tgt, ipra_m))))
                                )
                            )
                        )
                )(xa_air_v_callee_name(as_))
                if pairp(as_)
                else None
            )
            if (not (xa_air_v_get_attr(attrs, "mv-exact") is None))
            else None
        )
        if (al_equal(op, "call") or al_equal(op, "call.u"))
        else None
    )

# Initialize optimistic greatest-fixpoint sets `(ok-val . ok-i64)` across `blocks[b..nb)` (excluding raw-spilled `i64`s
# and BigInt `h.const` immediates outside 61-bit fixnum range, which lower to static `xbig_*` loads with `nfx = 1`).
# local
def xa_be_x64_r1w_vk1_seed_insts(insts, j, n, vmap, loc_map, ipra_m, ok_val, ok_i64):
    if (j >= n):
        return cons(ok_val, ok_i64)
    else:
        ins = al_vec_ref(insts, j)
        ds = xa_air_inst_dsts(ins)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if pairp(ds) else None)
        dt = (str(xa_air_v_param_type(head(ds))) if pairp(ds) else "")
        ov1 = (xa_be_x64_r1w_seed_mv_vals(ds, 0, ok_val) if (pairp(ds) and
            pairp(tail(ds)) and
            al_truthy(xa_be_x64_r1w_mv_call_vk1_p(op, as_, xa_air_inst_attrs(ins), ipra_m))) else (map_put(ok_val, d0, True) if ((not (d0 is None)) and
            al_equal(dt, "val") and
            ((al_equal(op, "h.const") and
                    pairp(as_) and
                    al_eq(xa_air_v_op_tag(head(as_)), sym("imm-i")) and
                    al_truthy((
                        lambda k:
                            ((xa_be_x64_fixnum_fits(k) if (not f64p(k)) else None) if numberp(k) else None)
                    )(xa_air_v_op_arg1(head(as_))))) or
                al_equal(op, "l.fix.word") or
                al_equal(op, "l.select") or
                al_equal(op, "h.refine") or
                al_equal(op, "l.copy") or
                al_truthy(xa_be_x64_r1w_call_vk1_p(op, as_, ipra_m)))) else ok_val))
        oi1 = (
            map_put(ok_i64, d0, True)
            if ((not (d0 is None)) and
                al_equal(dt, "i64") and
                (not al_truthy(xa_be_x64_r1w_raw_spilled_p(d0, vmap, loc_map))))
            else ok_i64
        )
        return xa_be_x64_r1w_vk1_seed_insts(insts, al_wrap((j + 1)), n, vmap, loc_map, ipra_m, ov1, oi1)

# Seed non-entry block parameters into optimistic `(ok-val . ok-i64)` (excluding raw-spilled `i64` params).
# local
def xa_be_x64_r1w_vk1_seed_ps(ps, vmap, loc_map, ok_val, ok_i64):
    if (ps is None):
        return cons(ok_val, ok_i64)
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        ov1 = (map_put(ok_val, nm, True) if al_equal(ty, "val") else ok_val)
        oi1 = (
            map_put(ok_i64, nm, True)
            if (al_equal(ty, "i64") and (not al_truthy(xa_be_x64_r1w_raw_spilled_p(nm, vmap, loc_map))))
            else ok_i64
        )
        return xa_be_x64_r1w_vk1_seed_ps(tail(ps), vmap, loc_map, ov1, oi1)

# Seed optimistic `(ok-val . ok-i64)` across all `blocks[b..nb)` (never seeding entry or `handler` block params).
# local
def xa_be_x64_r1w_vk1_seed_blks(blocks, b, nb, vmap, loc_map, ipra_m, ok_val, ok_i64):
    if (b >= nb):
        return cons(ok_val, ok_i64)
    else:
        blk = al_vec_ref(blocks, b)
        r0 = (
            xa_be_x64_r1w_vk1_seed_ps(xa_air_blk_params(blk), vmap, loc_map, ok_val, ok_i64)
            if ((b > 0) and (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler"))))
            else cons(ok_val, ok_i64)
        )
        insts = xa_air_blk_insts(blk)
        r1 = xa_be_x64_r1w_vk1_seed_insts(insts, 0, al_len(insts), vmap, loc_map, ipra_m, head(r0), tail(r0))
        return xa_be_x64_r1w_vk1_seed_blks(blocks, al_wrap((b + 1)), nb, vmap, loc_map, ipra_m, head(r1), tail(r1))

# Prune any `ok-val` / `ok-i64` destination in `insts[j..n)` whose op no longer proves `vkind = 1, nfx = 0`.
# Any `tag0` `l.fix.word` whose operand is in `tm0` always produces `vkind = 1, nfx = 0` in the emitted MIR: if its
# operand stays in `ok-i64`/`gb` it inherits `vkind = 1, nfx = 0`, otherwise `strip-blks` strips `tag0` so it emits
# `and -8` (which unconditionally produces `vkind = 1, nfx = 0`), preventing one cold raw spill from poisoning a loop.
# local
def xa_be_x64_r1w_vk1_insts(insts, j, n, gb, vmap, loc_map, raw_regs, tm0, dec_m, ok_val, ok_i64):
    if (j >= n):
        return cons(ok_val, ok_i64)
    else:
        ins = al_vec_ref(insts, j)
        ds = xa_air_inst_dsts(ins)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if pairp(ds) else None)
        dt = (str(xa_air_v_param_type(head(ds))) if pairp(ds) else "")
        ov1 = (ok_val if ((d0 is None) or (not al_equal(dt, "val")) or (not (d0 in ok_val))) else (ok_val if (al_equal(op, "h.const") or
            al_equal(op, "call") or
            al_equal(op, "call.u") or
            al_equal(op, "call.clo") or
            al_equal(op, "call.rt")) else ((
            ok_val
            if ((not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))) or
                (pairp(as_) and
                    (al_truthy(xa_be_x64_r1w_vk1_arg_p(head(as_), ok_i64, gb)) or
                        (al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and (xa_air_v_op_arg1(head(as_)) in tm0)))))
            else map_del(ok_val, d0)
        ) if al_equal(op, "l.fix.word") else ((
            lambda a1, a2:
                (
                    ok_val
                    if (al_eq(xa_air_v_op_tag(a1), sym("var")) and
                        al_truthy((lambda v1: (al_bool((v1 in ok_val)) or al_bool((v1 in gb))))(xa_air_v_op_arg1(a1))) and
                        al_eq(xa_air_v_op_tag(a2), sym("var")) and
                        al_truthy((lambda v2: (al_bool((v2 in ok_val)) or al_bool((v2 in gb))))(xa_air_v_op_arg1(a2))))
                    else map_del(ok_val, d0)
                )
        )(nth(1, as_), nth(2, as_)) if (al_equal(op, "l.select") and (xa_list_len(as_) >= 3)) else ((
            ok_val
            if (pairp(as_) and
                al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                al_truthy((lambda v0: (al_bool((v0 in ok_val)) or al_bool((v0 in gb))))(xa_air_v_op_arg1(head(as_)))))
            else map_del(ok_val, d0)
        ) if (al_equal(op, "h.refine") or al_equal(op, "l.copy")) else map_del(ok_val, d0))))))
        oi1 = (
            map_del(ok_i64, d0)
            if ((not (d0 is None)) and
                al_equal(dt, "i64") and
                (d0 in ok_i64) and
                (not al_truthy(xa_be_x64_r1w_preserves_vk1_p(ins, ov1, ok_i64, gb, dec_m))))
            else ok_i64
        )
        dec1 = ({} if (al_equal(op, "l.select") or al_truthy(xa_air_l_r1w_call_ins_p(ins))) else (map_put(dec_m, d0, True) if (al_equal(op, "l.sar") and
            (not (d0 is None)) and
            al_equal(dt, "i64") and
            pairp(as_) and
            pairp(tail(as_)) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            al_equal(xa_air_v_op_arg1(nth(1, as_)), 3) and
            al_truthy(xa_be_x64_r1w_vk1_arg_p(nth(0, as_), oi1, gb)) and
            al_truthy(xa_be_x64_r1w_dec_reg_p(d0, vmap, loc_map, raw_regs))) else dec_m))
        return xa_be_x64_r1w_vk1_insts(insts, al_wrap((j + 1)), n, gb, vmap, loc_map, raw_regs, tm0, dec1, ov1, oi1)

# Collect incoming edge `(src-bid . arg-list)` pairs per block name into `inc-m`.
# local
def xa_be_x64_r1w_inc_edges_ops(src, ops, inc_m):
    if (ops is None):
        return inc_m
    else:
        a = head(ops)
        br = (a if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) else (nth(2, a) if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) else None))
        return xa_be_x64_r1w_inc_edges_ops(src, tail(ops), (
            inc_m
            if (br is None)
            else (
                lambda nm:
                    map_put(inc_m, nm, cons(cons(src, nth(2, br)), inc_m.get(nm)))
            )(xa_air_v_op_arg1(br))
        ))

# Collect all incoming edge `(src-bid . arg-list)` lists across `blocks[b..nb)`.
# local
def xa_be_x64_r1w_inc_edges(blocks, b, nb, inc_m):
    if (b >= nb):
        return inc_m
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        return xa_be_x64_r1w_inc_edges(blocks, al_wrap((b + 1)), nb, (inc_m if (tm is None) else xa_be_x64_r1w_inc_edges_ops(b, xa_air_term_args(tm), inc_m)))

# True when terminator `(op . ta)` is a direct self-tailcall (`tailcall`/`tailcall.u` resolved via `xa-be-x64-fn-lbl`,
# or non-variadic `tailcall.rt` targeting its raw symbol) whose emitted jump label matches `fn-lbl` or an `(entry ...)`
# alias in `aliases`.
# local
def xa_be_x64_r1w_self_tc_p(op, ta, fn_lbl, aliases, fn_lbl_map):
    return (
        (
            lambda cn:
                (
                    (
                        lambda tgt:
                            (
                                al_bool((not (tgt is None))) and
                                (al_equal(tgt, fn_lbl) or (pairp(aliases) and al_bool((not (member(tgt, aliases) is None)))))
                            )
                    )((xa_be_x64_fn_lbl(cn, fn_lbl_map) if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u")) else (cn if (al_equal(op, "tailcall.rt") and (not al_truthy(xa_be_x64_rt_variadic_p(cn)))) else None)))
                    if stringp(cn)
                    else None
                )
        )(xa_air_v_callee_name(ta))
        if pairp(ta)
        else None
    )

# Add every direct self-tailcall in `blocks[b..nb)` to `inc-m` as an incoming edge `(src-bid . arg-list)` of block 0
# (`b0nm`): a self tail call re-enters the entry, so alien-ir-verify joins its arguments into the entry parameter state.
# local
def xa_be_x64_r1w_self_tc_edges(blocks, b, nb, fn_lbl, aliases, fn_lbl_map, b0nm, inc_m):
    if (b >= nb):
        return inc_m
    else:
        tm = xa_air_blk_term(al_vec_ref(blocks, b))
        op = ("" if (tm is None) else str(xa_air_term_op(tm)))
        ta = (None if (tm is None) else xa_air_term_args(tm))
        return xa_be_x64_r1w_self_tc_edges(blocks, al_wrap((b + 1)), nb, fn_lbl, aliases, fn_lbl_map, b0nm, (
            map_put(inc_m, b0nm, cons(cons(b, tail(ta)), inc_m.get(b0nm)))
            if al_truthy(xa_be_x64_r1w_self_tc_p(op, ta, fn_lbl, aliases, fn_lbl_map))
            else inc_m
        ))

# True when every incoming edge `(src-bid . arg-list)` in `edges` passes an `ok` operand (or self `pnm`) at index `idx`.
# local
def xa_be_x64_r1w_phi_all_ok_p(edges, dst, idx, pnm, is_val, g_in, guards, ok_val, ok_i64):
    if (edges is None):
        return True
    else:
        ed = head(edges)
        src = head(ed)
        args = tail(ed)
        eg = xa_be_x64_r1w_edge_guards(src, dst, g_in, guards)
        a = (nth(idx, args) if (idx < xa_list_len(args)) else None)
        if ((not (a is None)) and
            ((al_eq(xa_air_v_op_tag(a), sym("var")) and al_equal(xa_air_v_op_arg1(a), pnm)) or
                al_truthy((
                    (
                        (lambda v: (al_bool((v in ok_val)) or al_bool((v in eg))))(xa_air_v_op_arg1(a))
                        if al_eq(xa_air_v_op_tag(a), sym("var"))
                        else None
                    )
                    if al_truthy(is_val)
                    else xa_be_x64_r1w_vk1_arg_p(a, ok_i64, eg)
                )))):
            return xa_be_x64_r1w_phi_all_ok_p(tail(edges), dst, idx, pnm, is_val, g_in, guards, ok_val, ok_i64)
        else:
            return None

# Prune any block param in `ok-val`/`ok-i64` that has a non-`ok` incoming edge.
# local
def xa_be_x64_r1w_vk1_phis(ps, idx, dst, edges, g_in, guards, ok_val, ok_i64):
    if (ps is None):
        return cons(ok_val, ok_i64)
    else:
        p = head(ps)
        nm = xa_air_v_param_name(p)
        ty = str(xa_air_v_param_type(p))
        ov1 = (
            map_del(ok_val, nm)
            if (al_equal(ty, "val") and
                (nm in ok_val) and
                ((edges is None) or
                    (not al_truthy(xa_be_x64_r1w_phi_all_ok_p(edges, dst, idx, nm, True, g_in, guards, ok_val, ok_i64)))))
            else ok_val
        )
        oi1 = (
            map_del(ok_i64, nm)
            if (al_equal(ty, "i64") and
                (nm in ok_i64) and
                ((edges is None) or
                    (not al_truthy(xa_be_x64_r1w_phi_all_ok_p(edges, dst, idx, nm, None, g_in, guards, ov1, ok_i64)))))
            else ok_i64
        )
        return xa_be_x64_r1w_vk1_phis(tail(ps), al_wrap((idx + 1)), dst, edges, g_in, guards, ov1, oi1)

# One greatest-fixpoint prune sweep over `blocks[b..nb)` (enforcing back-edge soundness on loop-header block 0 too).
# local
def xa_be_x64_r1w_vk1_blks(blocks, b, nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, ok_val, ok_i64):
    if (b >= nb):
        return cons(ok_val, ok_i64)
    else:
        blk = al_vec_ref(blocks, b)
        ps = xa_air_blk_params(blk)
        edges = inc_m.get(xa_air_blk_name(blk))
        r0 = (cons(ok_val, ok_i64) if (ps is None) else (cons(ok_val, ok_i64) if (al_num_eq(b, 0) and (edges is None)) else xa_be_x64_r1w_vk1_phis(ps, 0, b, edges, g_in, guards, ok_val, ok_i64)))
        gb0 = g_in.get(b)
        gb = ({} if (gb0 is None) else gb0)
        insts = xa_air_blk_insts(blk)
        r1 = xa_be_x64_r1w_vk1_insts(insts, 0, al_len(insts), gb, vmap, loc_map, raw_vids, tm0, {}, head(r0), tail(r0))
        return xa_be_x64_r1w_vk1_blks(blocks, al_wrap((b + 1)), nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, head(r1), tail(r1))

# Greatest fixpoint computing `ok-i64` (values proven `vkind = 1, nfx = 0` without raw spill loss or unproven ops).
# local
def xa_be_x64_r1w_vk1_fix(blocks, nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, ok_val, ok_i64):
    r = xa_be_x64_r1w_vk1_blks(blocks, 0, nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, ok_val, ok_i64)
    if (al_num_eq(al_len(head(r)), al_len(ok_val)) and al_num_eq(al_len(tail(r)), al_len(ok_i64))):
        return tail(r)
    else:
        return xa_be_x64_r1w_vk1_fix(blocks, nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, head(r), tail(r))

# True when `ins` is a `tag0` `l.fix.word` whose input is in `tm0` and unproven by both `ok-i64` and block guard `gb`.
# local
def xa_be_x64_r1w_strip_one_p(ins, tm0, ok_i64, gb):
    return (
        (
            (
                (
                    lambda a0:
                        (
                            (
                                lambda v:
                                    (
                                        al_bool((v in tm0)) and
                                        (al_bool((not (v in ok_i64))) and (al_bool((gb is None)) or al_bool((not (v in gb)))))
                                    )
                            )(xa_air_v_op_arg1(a0))
                            if al_eq(xa_air_v_op_tag(a0), sym("var"))
                            else None
                        )
                )(head(xa_air_inst_args(ins)))
                if pairp(xa_air_inst_args(ins))
                else None
            )
            if al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))
            else None
        )
        if al_equal(str(xa_air_inst_op(ins)), "l.fix.word")
        else None
    )

# Strip `tag0` from unproven `l.fix.word` sites in `insts[i..n)` of one block, or return nil if unchanged.
# local
def xa_be_x64_r1w_strip_insts(insts, i, n, tm0, ok_i64, gb, acc, chg):
    if (i >= n):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        ins = al_vec_ref(insts, i)
        if al_truthy(xa_be_x64_r1w_strip_one_p(ins, tm0, ok_i64, gb)):
            return xa_be_x64_r1w_strip_insts(insts, al_wrap((i + 1)), n, tm0, ok_i64, gb, cons(
                xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    xa_air_inst_op(ins),
                    xa_air_inst_args(ins),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_l_r1w_drop_tag0(xa_air_inst_attrs(ins), None)
                ),
                acc
            ), True)
        else:
            return xa_be_x64_r1w_strip_insts(insts, al_wrap((i + 1)), n, tm0, ok_i64, gb, cons(ins, acc), chg)

# Strip `tag0` per block across `blocks[b..nb)` using `g-in` (or unconditionally for `tm0` when `g-in` is nil).
# local
def xa_be_x64_r1w_strip_blks(blocks, b, nb, tm0, ok_i64, g_in, acc, chg):
    if (b >= nb):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        gb = (None if (g_in is None) else g_in.get(b))
        ni = xa_be_x64_r1w_strip_insts(insts, 0, al_len(insts), tm0, ok_i64, gb, None, None)
        return xa_be_x64_r1w_strip_blks(blocks, al_wrap((b + 1)), nb, tm0, ok_i64, g_in, cons(
            (
                blk
                if (ni is None)
                else xa_air_mk_blk(
                    xa_air_blk_id(blk),
                    xa_air_blk_name(blk),
                    xa_air_blk_params(blk),
                    ni,
                    xa_air_blk_term(blk),
                    xa_air_blk_attrs(blk)
                )
            ),
            acc
        ), (chg if al_truthy(chg) else al_bool((not (ni is None)))))

# Propagate `val`-param taint through `val` select/refine/copy/tag0-fixword and `i64` ops in `insts[j..n)` into
# `(vtm . tm)`. Skips memory loads (`l.load`/`l.loadx`, which never propagate index low-bits) and `aux.fx`-proving ops.
def xa_be_x64_r1w_pt_insts(insts, j, n, vtm, tm):
    if (j >= n):
        return cons(vtm, tm)
    else:
        ins = al_vec_ref(insts, j)
        ds = xa_air_inst_dsts(ins)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        d0 = (xa_air_v_dst_name(head(ds)) if pairp(ds) else None)
        dty = (str(xa_air_v_param_type(head(ds))) if pairp(ds) else "")
        vtaint_p = (
            (
                (al_or(
                    xa_air_l_r1w_tainted_op_p(nth(1, as_), vtm),
                    lambda: xa_air_l_r1w_tainted_op_p(nth(2, as_), vtm)
                ) if (al_equal(op, "l.select") and (xa_list_len(as_) >= 3)) else ((xa_air_l_r1w_tainted_op_p(head(as_), vtm) if pairp(as_) else None) if (al_equal(op, "h.refine") or al_equal(op, "l.copy")) else ((xa_air_l_r1w_tainted_op_p(head(as_), tm) if pairp(as_) else None) if (al_equal(op, "l.fix.word") and al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "tag0"))) else None)))
                if al_equal(dty, "val")
                else None
            )
            if (not (d0 is None))
            else None
        )
        vtm1 = (map_put(vtm, d0, True) if al_truthy(vtaint_p) else vtm)
        taint_p = (
            (
                ((
                    pairp(as_) and
                    (
                        al_eq(xa_air_v_op_tag(head(as_)), sym("var")) and
                        al_bool((xa_air_v_op_arg1(head(as_)) in vtm1))
                    )
                ) if al_equal(op, "l.val.bits") else (None if al_truthy(xa_be_x64_r1w_clears_x64_p(ins)) else (None if (al_equal(op, "l.load") or al_equal(op, "l.loadx")) else (xa_air_l_r1w_any_tainted_p(as_, tm) if al_truthy(string_eq_at(op, 0, "l.")) else None))))
                if al_equal(dty, "i64")
                else None
            )
            if (not (d0 is None))
            else None
        )
        return xa_be_x64_r1w_pt_insts(insts, al_wrap((j + 1)), n, vtm1, (map_put(tm, d0, True) if al_truthy(taint_p) else tm))

# Propagate `val` and `i64` param taint along one edge `(params, vals)`.
def xa_be_x64_r1w_pt_params(params, vals, vtm, tm):
    if ((params is None) or (vals is None)):
        return cons(vtm, tm)
    else:
        p = head(params)
        ty = str(xa_air_v_param_type(p))
        nm = xa_air_v_param_name(p)
        v = head(vals)
        return xa_be_x64_r1w_pt_params(tail(params), tail(vals), (
            map_put(vtm, nm, True)
            if (al_equal(ty, "val") and al_truthy(xa_air_l_r1w_tainted_op_p(v, vtm)))
            else vtm
        ), (
            map_put(tm, nm, True)
            if (al_equal(ty, "i64") and al_truthy(xa_air_l_r1w_tainted_op_p(v, tm)))
            else tm
        ))

# Propagate `(vtm . tm)` across all outgoing terminator edges `args` of a block.
def xa_be_x64_r1w_pt_edges(args, fn, vtm, tm):
    if (args is None):
        return cons(vtm, tm)
    else:
        a = head(args)
        br = (a if al_eq(xa_air_v_op_tag(a), sym("blk-ref")) else (nth(2, a) if al_eq(xa_air_v_op_tag(a), sym("sw-arm")) else None))
        bi = (None if (br is None) else xa_air_fn_blkidx(fn).get(xa_air_v_op_arg1(br)))
        if numberp(bi):
            r = xa_be_x64_r1w_pt_params(xa_air_blk_params(al_vec_ref(xa_air_fn_blocks(fn), bi)), nth(2, br), vtm, tm)
            return xa_be_x64_r1w_pt_edges(tail(args), fn, head(r), tail(r))
        else:
            return xa_be_x64_r1w_pt_edges(tail(args), fn, vtm, tm)

# One pass of `val`-param taint over `blocks[b..nb)`.
def xa_be_x64_r1w_pt_blks(blocks, b, nb, fn, vtm, tm):
    if (b >= nb):
        return cons(vtm, tm)
    else:
        blk = al_vec_ref(blocks, b)
        insts = xa_air_blk_insts(blk)
        ri = xa_be_x64_r1w_pt_insts(insts, 0, al_len(insts), vtm, tm)
        vtm1 = head(ri)
        tm1 = tail(ri)
        term = xa_air_blk_term(blk)
        if (not (term is None)):
            r = xa_be_x64_r1w_pt_edges(xa_air_term_args(term), fn, vtm1, tm1)
            return xa_be_x64_r1w_pt_blks(blocks, al_wrap((b + 1)), nb, fn, head(r), tail(r))
        else:
            return xa_be_x64_r1w_pt_blks(blocks, al_wrap((b + 1)), nb, fn, vtm1, tm1)

# Fixpoint of `val`-param taint returning the candidate tainted `i64` map.
def xa_be_x64_r1w_pt_fix(blocks, nb, fn, vtm, tm):
    r = xa_be_x64_r1w_pt_blks(blocks, 0, nb, fn, vtm, tm)
    if (al_num_eq(al_len(head(r)), al_len(vtm)) and al_num_eq(al_len(tail(r)), al_len(tm))):
        return tail(r)
    else:
        return xa_be_x64_r1w_pt_fix(blocks, nb, fn, head(r), tail(r))

# Post-RA R1 legalization for `val`-param-derived `l.fix.word (attr tag0 t)` sites: collects ALL `val`-param
# candidates (never globally exempting guarded params), solves path-sensitive forward-intersection guard facts bound
# strictly to fused `l.and 7 + l.eq/ne 0 + br` edges, and runs a greatest-fixpoint `vkind = 1, nfx = 0` proof over
# RA's `loc-map`, CSP `save-plan`, instructions, and phi/back-edge joins (including loop-header block 0).
def xa_be_x64_r1w_param_ra_fn(fn, mfn, vmap, ra, fn_lbl_map, ipra_m):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    if (al_num_eq(nb, 0) or (not al_truthy(xa_be_x64_r1w_pneed_p(blocks, 0, nb, 0)))):
        return None
    else:
        pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(fn), {})
        if al_num_eq(al_len(pm0), 0):
            return None
        else:
            tm0 = xa_be_x64_r1w_pt_fix(blocks, nb, fn, pm0, {})
            if al_num_eq(al_len(tm0), 0):
                return None
            else:
                blkidx = xa_air_fn_blkidx(fn)
                loc_map = xa_air_ra_res_loc_map(ra)
                raw_vids = xa_be_x64_r1w_csp_raw_vids(ra, loc_map)
                ucm = xa_be_x64_count_fn_uses(blocks, nb, vmap, al_len(xa_air_ra_mfn_vregs(mfn)))
                fn_lbl = xa_be_x64_fn_lbl(str(xa_air_fn_name(fn)), fn_lbl_map)
                inc_m = xa_be_x64_r1w_self_tc_edges(blocks, 0, nb, fn_lbl, xa_be_x64_fn_entry_aliases(xa_air_fn_attrs(fn), None), fn_lbl_map, xa_air_blk_name(blocks[0]), xa_be_x64_r1w_inc_edges(blocks, 0, nb, {}))
                imm_pm0 = (pm0 if (inc_m.get(xa_air_blk_name(blocks[0])) is None) else {})
                guards = xa_be_x64_r1w_all_guards(blocks, 0, nb, blkidx, imm_pm0, ucm, vmap, loc_map, None)
                g_in = xa_be_x64_r1w_guard_flow(blocks, nb, blkidx, guards)
                ok_v0 = xa_be_x64_r1w_entry_vk1_vals(xa_air_fn_params(fn), 0, {})
                seed = xa_be_x64_r1w_vk1_seed_blks(blocks, 0, nb, vmap, loc_map, ipra_m, ok_v0, {})
                ok_i64 = xa_be_x64_r1w_vk1_fix(blocks, nb, inc_m, g_in, guards, vmap, loc_map, raw_vids, tm0, head(seed), tail(seed))
                nbs = xa_be_x64_r1w_strip_blks(blocks, 0, nb, tm0, ok_i64, g_in, None, None)
                if (nbs is None):
                    return None
                else:
                    return xa_air_mk_fn(
                        xa_air_fn_name(fn),
                        xa_air_fn_params(fn),
                        xa_air_fn_rets(fn),
                        xa_air_fn_effects(fn),
                        xa_air_fn_caps(fn),
                        nbs,
                        xa_air_fn_valtbl(fn),
                        xa_air_fn_valord(fn),
                        blkidx,
                        xa_air_fn_attrs(fn)
                    )

# Fail-closed conservative strip: drop `tag0` from every `val`-param-derived `l.fix.word` in `fn`, or nil if none.
# local
def xa_be_x64_r1w_strip_all_fn(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blocks)
    if (al_num_eq(nb, 0) or (not al_truthy(xa_be_x64_r1w_pneed_p(blocks, 0, nb, 0)))):
        return None
    else:
        pm0 = xa_be_x64_r1w_fix_params(xa_air_fn_params(fn), {})
        if al_num_eq(al_len(pm0), 0):
            return None
        else:
            tm0 = xa_be_x64_r1w_pt_fix(blocks, nb, fn, pm0, {})
            nbs = (
                None
                if al_num_eq(al_len(tm0), 0)
                else xa_be_x64_r1w_strip_blks(blocks, 0, nb, tm0, {}, None, None, None)
            )
            if (nbs is None):
                return None
            else:
                return xa_air_mk_fn(
                    xa_air_fn_name(fn),
                    xa_air_fn_params(fn),
                    xa_air_fn_rets(fn),
                    xa_air_fn_effects(fn),
                    xa_air_fn_caps(fn),
                    nbs,
                    xa_air_fn_valtbl(fn),
                    xa_air_fn_valord(fn),
                    xa_air_fn_blkidx(fn),
                    xa_air_fn_attrs(fn)
                )

# Single RA (+ optional remat) pass returning `(list air-fn mir ra)`.
# local
def xa_be_x64_ra_remat_once(air_fn, fast_ra_p, check_p, target, nogc_fns, ipra_m):
    mir0 = xa_be_x64_ipra_apply(xa_be_x64_build_mir_nogc(air_fn, target, nogc_fns), air_fn, ipra_m)
    ra0 = (
        xa_air_ra_allocate_fast_opts(nth(0, mir0), target, check_p)
        if al_truthy(fast_ra_p)
        else xa_air_ra_allocate_opts(nth(0, mir0), target, check_p)
    )
    fn1 = (None if al_truthy(fast_ra_p) else xa_air_ra_remat_fn(air_fn, nth(0, mir0), ra0, target))
    if (fn1 is None):
        return [air_fn, mir0, ra0]
    else:
        mir1 = xa_be_x64_ipra_apply(xa_be_x64_build_mir_nogc(fn1, target, nogc_fns), fn1, ipra_m)
        ra1 = xa_air_ra_allocate_opts(nth(0, mir1), target, check_p)
        if al_truthy(xa_air_ra_remat_better_p(ra0, ra1)):
            return [fn1, mir1, ra1]
        else:
            return [air_fn, mir0, ra0]

# Bounded post-RA fixpoint applying `xa-be-x64-r1w-param-ra-fn` until verified clean; fails closed by stripping all
# remaining `val`-param-derived `tag0` sites and re-allocating once if the iteration bound `rem` is exhausted.
# local
def xa_be_x64_r1w_post_ra_fix(air_fn, mir, ra, fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map, rem):
    nfn = xa_be_x64_r1w_param_ra_fn(air_fn, nth(0, mir), nth(1, mir), ra, fn_lbl_map, ipra_m)
    if (nfn is None):
        return [air_fn, mir, ra]
    elif (rem <= 0):
        ffn = xa_be_x64_r1w_strip_all_fn(air_fn)
        if (ffn is None):
            return [air_fn, mir, ra]
        else:
            return xa_be_x64_ra_remat_once(ffn, fast_ra_p, check_p, target, nogc_fns, ipra_m)
    else:
        r = xa_be_x64_ra_remat_once(nfn, fast_ra_p, check_p, target, nogc_fns, ipra_m)
        return xa_be_x64_r1w_post_ra_fix(nth(0, r), nth(1, r), nth(2, r), fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map, al_wrap((rem - 1)))

# xa-be-x64-ra-remat-ipra without the AVX2 retry: product tags are legalized for GC-root rule R1 first
# (xa-air-l-r1w-fn), vector offsets fold into SIB displacements (xa-be-x64-vsib-fold-fn), RA runs, and post-RA
# unguarded-param R1 legalization fires only if an unguarded-param `i64` actually lost `vkind = 1` via raw spill.
def xa_be_x64_ra_remat_core(air_fn00, fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map):
    air_fn0 = xa_be_x64_vsib_fold_fn(xa_air_l_r1w_fn(air_fn00))
    air_fn = (air_fn0 if al_truthy(fast_ra_p) else xa_air_ra_remat_presplit(air_fn0, target))
    r0 = xa_be_x64_ra_remat_once(air_fn, fast_ra_p, check_p, target, nogc_fns, ipra_m)
    return xa_be_x64_r1w_post_ra_fix(nth(0, r0), nth(1, r0), nth(2, r0), fast_ra_p, check_p, target, nogc_fns, ipra_m, fn_lbl_map, 3)

# Lower one ABI-checked AIR-L function with optional module-wide `sv-m`, target descriptor `td`, `nogc-fns`, and
# `nhr-ctx` (`(nhr-fns . nhr-target)`, `('local . nhr-target)` / `'local` for self-only check, or `nil`).
def xa_be_x64_compile_fn_ra_sv_td_nhr(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx):
    return xa_be_x64_compile_fn_ra_sv_td_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, None)

# Attach internal proof metadata once per module compilation, never under a user function's string key.
def xa_be_x64_fpx_label_map(labels):
    m = ({} if (labels is None) else labels)
    if (sym("xa-fpx-preconditions") in m):
        return m
    else:
        return map_put(m, sym("xa-fpx-preconditions"), xa_be_x64_fpx_user_table())

# Legalize before RA. Only the private full-runtime XAO label map carries the trusted proof key.
def xa_be_x64_compile_fn_ra_sv_td_ipra(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m):
    rt = (fn_lbl_map.get(sym("xa-fpx-runtime-preconditions")) if al_truthy(fn_lbl_map) else None)
    p = (
        rt
        if al_truthy(rt)
        else (fn_lbl_map.get(sym("xa-fpx-preconditions")) if al_truthy(fn_lbl_map) else None)
    )
    return xa_be_x64_compile_fn_legalized(xa_be_x64_legalize_fpx(air_l_fn0, p, al_bool((not (rt is None)))), fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m)

# True when x86-64 MIR op `op` reads or writes the thread context (`gs:` / pinned-`r15` TC slot, `rd/wrgsbase`).
# local
def xa_be_x64_r15b_tc_op_p(op: int) -> bool:
    return (
        al_bool(al_num_eq(op, 70)) or
        (
            al_bool(al_num_eq(op, 71)) or
            (al_bool(al_num_eq(op, 150)) or (al_bool(al_num_eq(op, 177)) or al_bool(al_num_eq(op, 178))))
        )
    )

# True when MIR `ins` may sit in a borrowing function's entry prefix (`r15` still the caller's TC): a label, `align32`,
# the stack guard's own `r11` forms and jumps, or the multi-value marker reset; none of them writes `r15`.
# local
def xa_be_x64_r15b_pfx_ins_p(ins):
    op = head(ins)
    return (
        al_bool(al_num_eq(op, 0)) or
        (
            al_bool(al_num_eq(op, 191)) or
            (
                al_bool(al_num_eq(op, 267)) or
                (
                    al_bool(al_num_eq(op, 5)) or
                    (
                        al_bool(al_num_eq(op, 7)) or
                        (
                            al_equal(ins, [150, 224, 0]) or
                            (
                                (al_bool(al_num_eq(op, 70)) and al_bool(al_num_eq(nth(1, ins), 11))) or
                                (
                                    (
                                        al_bool(al_num_eq(op, 22)) and
                                        (al_bool(al_num_eq(nth(1, ins), 4)) and al_bool(al_num_eq(nth(2, ins), 11)))
                                    ) or
                                    (
                                        (
                                            al_bool(al_num_eq(op, 28)) and
                                            (al_bool(al_num_eq(nth(1, ins), 11)) and al_bool(al_num_eq(nth(2, ins), 11)))
                                        ) or
                                        (al_bool(al_num_eq(op, 11)) and al_bool(al_num_eq(nth(1, ins), 11)))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Jump target label of a `jcc`/`jmp` MIR instruction (ops 5 to 8), or nil for any other op.
# local
def xa_be_x64_r15b_jmp_lbl(ins):
    op = head(ins)
    if (al_num_eq(op, 5) or al_num_eq(op, 6)):
        return nth(2, ins)
    elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
        return nth(1, ins)
    else:
        return None

# True when `ir` saves `r15` (a raw `(3 5 off 15)` store or a `(18 15)` push), so the function borrows it.
# local
def xa_be_x64_r15b_uses_r15_p(ir):
    if (ir is None):
        return None
    elif (al_equal(head(ir), [18, 15]) or
        (al_num_eq(head(head(ir)), 3) and
            al_num_eq(nth(1, head(ir)), 5) and
            al_equal(nth(3, head(ir)), 15))):
        return True
    else:
        return xa_be_x64_r15b_uses_r15_p(tail(ir))

# Set of the labels `ir` defines (`(0 lbl)`), added to map `m`.
# local
def xa_be_x64_r15b_lbls(ir, m):
    if (ir is None):
        return m
    elif al_num_eq(head(head(ir)), 0):
        return xa_be_x64_r15b_lbls(tail(ir), map_put(m, nth(1, head(ir)), True))
    else:
        return xa_be_x64_r15b_lbls(tail(ir), m)

# Safety net for an `r15` borrower: no call, `syscall` or indirect jump; TC ops only in the entry prefix (whose jumps
# reach `rt_sb_stack_err` or `defs`); later jumps only to `defs` labels no prefix TC op or guard jump follows.
# local
def xa_be_x64_r15b_ir_ok_p(ir, pfx, defs, bad, pend):
    if (ir is None):
        return True
    else:
        ins = head(ir)
        op = head(ins)
        l = xa_be_x64_r15b_jmp_lbl(ins)
        if (al_num_eq(op, 9) or al_num_eq(op, 59) or al_num_eq(op, 53) or al_num_eq(op, 60)):
            return None
        elif (al_truthy(pfx) and
            al_truthy(xa_be_x64_r15b_pfx_ins_p(ins)) and
            ((l is None) or
                al_equal(l, "rt_sb_stack_err") or
                ((l in defs) and (not al_truthy(member(l, bad))) and (not al_truthy(member(l, pend)))))):
            if al_num_eq(op, 0):
                return xa_be_x64_r15b_ir_ok_p(tail(ir), True, defs, bad, cons(nth(1, ins), pend))
            elif (al_truthy(xa_be_x64_r15b_tc_op_p(op)) or al_equal(l, "rt_sb_stack_err")):
                return xa_be_x64_r15b_ir_ok_p(tail(ir), True, defs, append(pend, bad), None)
            else:
                return xa_be_x64_r15b_ir_ok_p(tail(ir), True, defs, bad, pend)
        elif al_truthy(xa_be_x64_r15b_tc_op_p(op)):
            return None
        elif ((not (l is None)) and ((not (l in defs)) or al_truthy(member(l, bad)))):
            return None
        else:
            return xa_be_x64_r15b_ir_ok_p(tail(ir), None, defs, bad, pend)

# True when `ir`, past its entry prefix, opens exactly the raw `rbp` frame the `-g` CFI walker describes (`push rbp;
# mov rbp, rsp; [push hdr]; sub rsp, k`) and saves `r15` in the run of distinct aligned stores that follows it.
# local
def xa_be_x64_r15b_frame_ok_p(ir):
    if (ir is None):
        return None
    elif al_truthy(xa_be_x64_r15b_pfx_ins_p(head(ir))):
        return xa_be_x64_r15b_frame_ok_p(tail(ir))
    elif (al_equal(head(ir), [18, 5]) and pairp(tail(ir)) and al_equal(head(tail(ir)), [1, 5, 4])):
        r = tail(tail(ir))
        hdr = (pairp(r) and al_bool(al_num_eq(head(head(r)), 20)))
        r2 = (tail(r) if al_truthy(hdr) else r)
        return (
            (
                (
                    (
                        xa_be_x64_r15b_saves_r15_p(tail(r2), al_wrap((nth(2, head(r2)) + (8 if al_truthy(hdr) else 0))), (-16 if al_truthy(hdr) else -8), None)
                        if numberp(nth(2, head(r2)))
                        else None
                    )
                    if al_num_eq(nth(1, head(r2)), 4)
                    else None
                )
                if al_num_eq(head(head(r2)), 12)
                else None
            )
            if pairp(r2)
            else None
        )
    else:
        return None

# True when the leading `(3 5 off reg)` stores of `ir` (callee-saved `reg`, distinct, 8-aligned `off` in
# `[-lim, top]`, `lim` the frame bytes below `rbp`) include `r15`; `seen` holds the registers and offsets so far.
# local
def xa_be_x64_r15b_saves_r15_p(ir, lim, top, seen):
    ins = (head(ir) if pairp(ir) else None)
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
                                                True
                                                if al_num_eq(nth(3, ins), 15)
                                                else xa_be_x64_r15b_saves_r15_p(tail(ir), lim, top, cons(nth(3, ins), cons(nth(2, ins), seen)))
                                            )
                                            if (not al_truthy(member(nth(2, ins), seen)))
                                            else None
                                        )
                                        if (not al_truthy(member(nth(3, ins), seen)))
                                        else None
                                    )
                                    if al_truthy(xa_dwc_cs_reg_p(nth(3, ins)))
                                    else None
                                )
                                if al_num_eq((nth(2, ins) & 7), 0)
                                else None
                            )
                            if (nth(2, ins) >= al_wrap((0 - lim)))
                            else None
                        )
                        if (nth(2, ins) <= top)
                        else None
                    )
                    if numberp(nth(2, ins))
                    else None
                )
                if al_num_eq(nth(1, ins), 5)
                else None
            )
            if al_num_eq(head(ins), 3)
            else None
        )
        if pairp(ins)
        else None
    )

# True when `ir` contains a `(150 224 0)` multi-value marker reset; a `no-tc` routine has none and may run before
# its thread has a TC, so it must never gain one.
# local
def xa_be_x64_r15b_has_mv_reset_p(ir):
    if (ir is None):
        return None
    elif al_equal(head(ir), [150, 224, 0]):
        return True
    else:
        return xa_be_x64_r15b_has_mv_reset_p(tail(ir))

# True when `ir` starts with a string entry label `(0 "name")`, or an `align16`/`align32` (`51`/`191`) before one.
# local
def xa_be_x64_r15b_entry_lead_p(ir):
    op = head(head(ir))
    if al_num_eq(op, 0):
        return stringp(nth(1, head(ir)))
    elif (al_num_eq(op, 51) or al_num_eq(op, 191) or al_num_eq(op, 267)):
        return (xa_be_x64_r15b_entry_lead_p(tail(ir)) if pairp(tail(ir)) else None)
    else:
        return None

# Moves every `(150 224 0)` reset of `ir` to one right after the leading entry labels: a call-free function never sets
# the marker, so clearing it on entry (while `r15` is still the TC) equals clearing it on every return.
# local
def xa_be_x64_r15b_move_mv_reset(ir, lead, acc):
    if (ir is None):
        return reverse(acc)
    elif al_equal(head(ir), [150, 224, 0]):
        return xa_be_x64_r15b_move_mv_reset(tail(ir), lead, acc)
    elif (al_truthy(lead) and al_truthy(xa_be_x64_r15b_entry_lead_p(ir))):
        return xa_be_x64_r15b_move_mv_reset(tail(ir), True, cons(head(ir), acc))
    elif al_truthy(lead):
        return xa_be_x64_r15b_move_mv_reset(ir, None, cons([150, 224, 0], acc))
    else:
        return xa_be_x64_r15b_move_mv_reset(tail(ir), None, cons(head(ir), acc))

# True when no instruction of `insts[i..n)` may reach a call, safepoint, heap allocation, barrier or the TC; the
# code-free `h.const`, `h.refine` and stack `l.alloca` pass (a lazily built quote is caught after emission).
# local
def xa_be_x64_r15b_insts_ok_p(insts, i: int, n: int) -> bool:
    if (i >= n):
        return True
    elif al_truthy((
        lambda ins:
            (
                lambda o:
                    (
                        (
                            al_bool((not al_equal(o, "h.const"))) and
                            (al_bool((not al_equal(o, "h.refine"))) and al_bool((not al_equal(o, "l.alloca"))))
                        )
                        if al_truthy(xa_air_l_r1w_call_ins_p(ins))
                        else None
                    )
            )(str(xa_air_inst_op(ins)))
    )(xa_air_v_inst_at(insts, i))):
        return None
    elif al_truthy((
        lambda o:
            al_or(string_eq_at(o, 0, "l.tc."), lambda: al_equal(o, "l.sys"))
    )(str(xa_air_inst_op(xa_air_v_inst_at(insts, i))))):
        return None
    else:
        return xa_be_x64_r15b_insts_ok_p(insts, al_wrap((i + 1)), n)

# True when every block of `blocks[b..nb)` is call- and TC-free and ends in `jump`, `br` or a single-value `ret`
# (no trap, tail call, jump-table `switch` or multi-value return).
# local
def xa_be_x64_r15b_blks_ok_p(blocks, b: int, nb: int) -> bool:
    if (b >= nb):
        return True
    else:
        blk = xa_air_v_blk_at(blocks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        op = ("" if (tm is None) else str(xa_air_term_op(tm)))
        return (
            (
                xa_be_x64_r15b_blks_ok_p(blocks, al_wrap((b + 1)), nb)
                if (al_equal(op, "jump") or
                    al_equal(op, "br") or
                    (al_equal(op, "ret") and (xa_list_len(xa_air_term_args(tm)) <= 1)))
                else None
            )
            if al_truthy(xa_be_x64_r15b_insts_ok_p(insts, 0, xa_air_v_ninsts(insts)))
            else None
        )

# True when root-register `target` pins `r15` for a Linux/Android `tc-r15` TC and AIR-L `fn` may borrow it: not a
# leaf C-ABI clone or sandbox, at most 6 params (no TC staging); `-g` changes nothing, keeping images byte-identical.
# local
def xa_be_x64_r15b_cand_p(fn, target, td, cmod, data_map):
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
                                                lambda blocks:
                                                    xa_be_x64_r15b_blks_ok_p(blocks, 0, xa_air_v_nblks(blocks))
                                            )(xa_air_fn_blocks(fn))
                                            if (xa_list_len(xa_air_fn_params(fn)) <= 6)
                                            else None
                                        )
                                        if (xa_list_len(xa_air_fn_rets(fn)) <= 1)
                                        else None
                                    )
                                    if (not al_truthy(xa_air_ra_tgt_is_pinned_p(target, "rbx")))
                                    else None
                                )
                                if al_truthy(xa_air_ra_tgt_is_pinned_p(target, "r15"))
                                else None
                            )
                            if al_equal(xa_air_ra_tgt_name(target), "x86-64")
                            else None
                        )
                        if (xa_be_leaf_ctx_of(data_map) is None)
                        else None
                    )
                    if (not al_truthy(xa_cmod_sandbox_p(cmod)))
                    else None
                )
                if (not al_truthy(xa_tgt_win64_abi_p(td)))
                else None
            )
            if al_truthy(xa_tgt_tc_r15_p(td))
            else None
        )
        if (not (td is None))
        else None
    )

# The `r15`-unpinned twin of a pinned-TC x86-64 RA target: the no-heap-regs one when `r12`/`r13` are free.
# local
def xa_be_x64_r15b_target(target):
    if al_truthy(xa_air_ra_tgt_is_pinned_p(target, "r12")):
        return xa_air_ra_target_x64()
    else:
        return xa_air_ra_target_x64_nhr()

# Shared post-legalization backend; runtime callers apply their trusted whole-module context first. A call-free
# `tc-r15` function may borrow `r15` (xa-be-x64-r15b-cand-p), recompiled with it pinned if its IR fails the check.
def xa_be_x64_compile_fn_legalized(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m):
    return xa_be_x64_compile_fn_legalized_b(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m, al_bool((not al_truthy(fast_ra_p))))

# xa-be-x64-compile-fn-legalized with `r15` borrowing allowed only when `r15b-ok`.
# local
def xa_be_x64_compile_fn_legalized_b(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m, r15b_ok):
    if (al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "x64-hw-leaf")) and
        ((td is None) or (not al_truthy(xa_tgt_windows_p(td))))):
        return xa_x64_compile_media_leaf(xa_air_fn_name(air_l_fn0), cmod)
    elif (al_equal(xa_air_fn_name(air_l_fn0), "rt_sha1_blocks_shani") and
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "hw-sha1")) and
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(air_l_fn0), "noguard")) and
        ((td is None) or (not al_truthy(xa_tgt_windows_p(td))))):
        bl = xa_be_x64_reserve_blk_lbls(2, cmod)
        return xa_air_ok(
            [
                xa_be_x64_sha1_hw_ir(
                    xa_be_x64_fn_lbl("rt_sha1_blocks_shani", fn_lbl_map),
                    head(bl),
                    al_wrap((head(bl) + 1))
                ),
                tail(bl),
                [0, 0, 0, sym("fast"), ([None, 0, True, 0] if al_truthy(check_p) else None)]
            ]
        )
    else:
        fn0_name = xa_air_fn_name(air_l_fn0)
        nhr_tag = (head(nhr_ctx) if pairp(nhr_ctx) else nhr_ctx)
        nhr_tgt = (tail(nhr_ctx) if pairp(nhr_ctx) else None)
        is_nhr = (
            (
                (
                    (xa_be_x64_fn_local_nhr_p(air_l_fn0) if al_eq(nhr_tag, sym("local")) else (None if (nhr_tag is None) else al_bool((fn0_name in nhr_tag))))
                    if al_equal(xa_air_ra_tgt_name(target0), "x86-64")
                    else None
                )
                if (not al_truthy(xa_cmod_sandbox_p(cmod)))
                else None
            )
            if (not al_truthy(fast_ra_p))
            else None
        )
        target1 = (
            (xa_air_ra_target_x64_for_nhr(target0) if (nhr_tgt is None) else nhr_tgt)
            if al_truthy(is_nhr)
            else target0
        )
        r15b_p = (xa_be_x64_r15b_cand_p(air_l_fn0, target1, td, cmod, data_map) if al_truthy(r15b_ok) else None)
        target = (xa_be_x64_r15b_target(target1) if al_truthy(r15b_p) else target1)
        eff_nogc = (nogc_fns if (not al_truthy(is_nhr)) else ((nhr_tag if al_truthy(xa_cmod_map_p(nhr_tag)) else map_put({}, fn0_name, True)) if (nogc_fns is None) else (xa_obj_x64_str_set(map_keys(nhr_tag), nogc_fns) if al_truthy(xa_cmod_map_p(nhr_tag)) else (nogc_fns if (fn0_name in nogc_fns) else map_put(nogc_fns, fn0_name, True)))))
        rm = xa_be_x64_ra_remat_ipra(air_l_fn0, fast_ra_p, check_p, target, eff_nogc, ipra_m, fn_lbl_map)
        air_l_fn = nth(0, rm)
        mir_res = nth(1, rm)
        mfn = nth(0, mir_res)
        vmap = nth(1, mir_res)
        vrep_m = nth(2, mir_res)
        bmap = nth(3, mir_res)
        clo_self_vids = nth(4, mir_res)
        ra_res = nth(2, rm)
        ra_chk = (xa_air_ra_check_result(mfn, target, ra_res) if al_truthy(check_p) else [True, None])
        if (nth(0, ra_chk) is None):
            return xa_air_err(("Post-RA check failed in " + (xa_air_fn_name(air_l_fn) + (": " + xa_be_x64_join_errs(nth(1, ra_chk))))))
        else:
            fname = xa_air_fn_name(air_l_fn)
            fn_lbl = xa_be_x64_fn_lbl(fname, fn_lbl_map)
            fattrs = xa_air_fn_attrs(air_l_fn)
            noguard_p = xa_air_v_has_attr_p(fattrs, "noguard")
            entry_aliases = xa_be_x64_fn_entry_aliases(fattrs, None)
            blks = xa_air_fn_blocks(air_l_fn)
            nblks = xa_air_v_nblks(blks)
            bl_res = xa_be_x64_reserve_blk_lbls(nblks, cmod)
            blk_lbl_map = head(bl_res)
            cmod1 = tail(bl_res)
            loc_map = xa_air_ra_res_loc_map(ra_res)
            use_cnt_m = xa_be_x64_count_fn_uses(blks, nblks, vmap, al_len(xa_air_ra_mfn_vregs(mfn)))
            bjoin_m = xa_be_x64_map_or_nil(xa_be_x64_build_bool_joins(blks, 0, nblks, use_cnt_m, {}))
            emit_ord0 = xa_be_x64_partition_cold_order_ex(xa_air_ra_res_order(ra_res), blks, bjoin_m, None, None)
            emit_ord = xa_be_x64_r3_latch_fallthrough(emit_ord0, blks, air_l_fn)
            leaf_plan = xa_be_leaf_c_abi_plan(data_map)
            xcands = (
                [5, 4, 3, 2, 1, 0]
                if ((not (td is None)) and
                    al_truthy(xa_tgt_win64_abi_p(td)) and
                    (not (xa_be_leaf_ctx_of(data_map) is None)))
                else None
            )
            fmode0 = (sym("force-frame") if (not (leaf_plan is None)) else sym("try-frameless"))
            fr0 = xa_be_x64_fr_with_xmm_cands(
                xa_be_x64_fr_with_scratch(xa_be_x64_build_frame_opts(air_l_fn, mfn, ra_res, vrep_m, fmode0), target),
                xcands
            )
            res0 = xa_be_x64_emit_fn_body_sv_td(
                air_l_fn,
                ra_res,
                loc_map,
                vmap,
                fr0,
                fn_lbl_map,
                data_map,
                fn_lbl,
                entry_aliases,
                noguard_p,
                blk_lbl_map,
                bmap,
                use_cnt_m,
                bjoin_m,
                emit_ord,
                target,
                clo_self_vids,
                cmod1,
                sv_m,
                td
            )
            need_retry = (xa_be_x64_ir_uses_neg_rbp_p(head(res0)) if al_truthy(xa_be_x64_fr_frameless_p(fr0)) else None)
            fr = (
                xa_be_x64_fr_with_xmm_cands(
                    xa_be_x64_fr_with_scratch(
                        xa_be_x64_build_frame_opts(air_l_fn, mfn, ra_res, vrep_m, sym("force-frame")),
                        target
                    ),
                    xcands
                )
                if al_truthy(need_retry)
                else fr0
            )
            res1 = (
                xa_be_x64_emit_fn_body_sv_td(
                    air_l_fn,
                    ra_res,
                    loc_map,
                    vmap,
                    fr,
                    fn_lbl_map,
                    data_map,
                    fn_lbl,
                    entry_aliases,
                    noguard_p,
                    blk_lbl_map,
                    bmap,
                    use_cnt_m,
                    bjoin_m,
                    emit_ord,
                    target,
                    clo_self_vids,
                    cmod1,
                    sv_m,
                    td
                )
                if al_truthy(need_retry)
                else res0
            )
            ir_list = (
                xa_be_x64_r15b_move_mv_reset(head(res1), True, None)
                if (al_truthy(r15b_p) and al_truthy(xa_be_x64_r15b_has_mv_reset_p(head(res1))))
                else head(res1)
            )
            new_cmod = tail(res1)
            n_vregs = al_len(xa_air_ra_mfn_vregs(mfn))
            n_gc_slots = xa_be_x64_fr_n_tot(fr)
            tot_bytes = xa_be_x64_fr_tot_bytes(fr)
            pushi0 = xa_be_x64_ir_first_pushi(ir_list)
            n_gc_min = (
                xa_list_len(xa_be_x64_fr_saved_roots(fr))
                if (numberp(pushi0) and (pushi0 < n_gc_slots) and al_truthy(xa_cmod_o2_p(cmod1)))
                else n_gc_slots
            )
            min_guard = (0 if al_truthy(xa_be_x64_fr_frameless_p(fr)) else al_wrap((tot_bytes + 16)))
            chk = (
                xa_be_x64_check_ir_full(ir_list, xa_be_x64_fr_counted_p(fr), n_gc_min, noguard_p, min_guard)
                if al_truthy(check_p)
                else cons(True, None)
            )
            if (al_truthy(r15b_p) and
                ((not al_truthy(xa_be_x64_r15b_ir_ok_p(ir_list, True, xa_be_x64_r15b_lbls(ir_list, {}), None, None))) or
                    (al_truthy(xa_be_x64_r15b_uses_r15_p(ir_list)) and
                        (not al_truthy(xa_be_x64_r15b_frame_ok_p(ir_list)))) or
                    (not al_eq(xa_cmod_xcmquos(new_cmod), xa_cmod_xcmquos(cmod))))):
                return xa_be_x64_compile_fn_legalized_b(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target0, sv_m, td, nogc_fns, nhr_ctx, ipra_m, None)
            elif (head(chk) is None):
                return xa_air_err(("Post-emission IR check failed in " + (fname + (": " + xa_be_x64_join_errs(tail(chk))))))
            else:
                return xa_air_ok(
                    [
                        ir_list,
                        new_cmod,
                        [
                            n_vregs,
                            n_gc_slots,
                            tot_bytes,
                            xa_air_ra_res_mode(ra_res),
                            ([xa_be_x64_fr_counted_p(fr), n_gc_min, noguard_p, min_guard] if al_truthy(check_p) else None),
                            (
                                xa_be_x64_leaf_param_homes(air_l_fn, leaf_plan, loc_map, vmap, fr)
                                if (not (leaf_plan is None))
                                else None
                            )
                        ]
                    ]
                )

# Re-run the post-emission check on a checked function's peepholed IR, the instructions the assembler encodes, with
# the frame facts its compile meta carries; nil when it passes, else the diagnostic (also when the facts are absent).
def xa_be_x64_final_ir_err(fname, ir, meta):
    ca = xa_nth_safe(4, meta)
    chk = (
        xa_be_x64_check_ir_full(ir, nth(0, ca), nth(1, ca), nth(2, ca), nth(3, ca))
        if pairp(ca)
        else cons(None, ["no post-emission frame facts"])
    )
    if al_truthy(head(chk)):
        return None
    else:
        return ("Post-peephole IR check failed in " + (fname + (": " + xa_be_x64_join_errs(tail(chk)))))

# Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m` and target descriptor `td`.
def xa_be_x64_compile_fn_ra_sv_td(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, td, nogc_fns):
    return xa_be_x64_compile_fn_ra_sv_td_nhr(air_l_fn0, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, td, nogc_fns, sym("local"))

# Lower one ABI-checked AIR-L function with optional module-wide single-value map `sv-m`.
def xa_be_x64_compile_fn_ra_sv(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m):
    return xa_be_x64_compile_fn_ra_sv_td(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, None, None)

# Lower one ABI-checked AIR-L function: MIR build, full or fast RA, optional post-RA check, optimistic frameless
# emission with automatic framed retry on negative-rbp access, and IR check.
def xa_be_x64_compile_fn_ra(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target):
    return xa_be_x64_compile_fn_ra_sv(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None)

# Compile one AIR-L function to x86-64 IR using the default x86-64 RA target descriptor and caller-chosen check flags.
def xa_be_x64_compile_fn_opts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p):
    return xa_be_x64_compile_fn_with_tgt(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_x64())

# Compile one AIR-L function to x86-64 IR with post-RA and post-emission checks enabled.
def xa_be_x64_compile_fn(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p):
    return xa_be_x64_compile_fn_opts(air_l_fn, fn_lbl_map, data_map, cmod, fast_ra_p, True)

# Build a lookup map from AIR module `(data name kind payload)` entries for constant lowering.
def xa_be_x64_build_data_map_loop(entries, dm):
    if (entries is None):
        return dm
    else:
        d = head(entries)
        return xa_be_x64_build_data_map_loop(tail(entries), map_put(dm, str(nth(0, d)), [str(nth(1, d)), nth(2, d)]))

# `(qid . cm)` for the quote of data label `lbl`: one shared quote per `vec` or finite `f64` label so out-of-line
# and every inlined `h.const` load the same `eq`-identical object; `pair`/`map` data get one per reference.
def xa_be_x64_data_quote(kind, lbl, payload, cm):
    if (al_equal(kind, "vec") or
        (al_equal(kind, "f64") and
            f64p(payload) and
            (xa_be_x64_float_special_bits(f64_to_str(payload)) is None))):
        hit = xa_cmod_quote_lbl_get(lbl, payload, cm)
        if (hit is None):
            return xa_cmod_add_quote_lbl(lbl, payload, xa_be_x64_norm_qval(payload), cm)
        else:
            return cons(hit, cm)
    else:
        return xa_cmod_add_quote(xa_be_x64_norm_qval(payload), cm)

# Compile each function with the same module facts, while threading updated intern tables and, for raw-ABI leaves,
# the interprocedural clobber facts (`ipra`, see xa-be-x64-ipra-init) that later call sites in the module reuse. The
# caller peepholes the returned IR, so checked builds also check that peepholed form (xa-be-x64-final-ir-err).
# Optional `keep-call-trap-p` (default `nil`) enforces direct call-trap preservation for `"rt_prim_oob"`.
# local
def xa_be_x64_compile_mod_loop_facts_ex(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, ipra, keep_call_trap_p, acc):
    if (funcs is None):
        return xa_air_ok([reverse(acc), cmod])
    else:
        res = xa_be_x64_compile_fn_with_facts_ipra(head(funcs), fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, (None if (ipra is None) else ipra[1]))
        if al_truthy(xa_air_err_p(res)):
            return res
        else:
            payload = tail(res)
            fn_ir = xa_be_x64_peep_keep_call_trap(nth(0, payload), keep_call_trap_p)
            cmod1 = nth(1, payload)
            e = (
                xa_be_x64_final_ir_err(xa_air_fn_name(head(funcs)), xa_be_x64_peep_keep_call_trap(xa_peephole_for_mod(fn_ir, cmod1), keep_call_trap_p), nth(2, payload))
                if al_truthy(check_p)
                else None
            )
            if al_truthy(e):
                return xa_air_err(e)
            else:
                return xa_be_x64_compile_mod_loop_facts_ex(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, xa_be_x64_ipra_record(ipra, head(funcs), fn_ir), keep_call_trap_p, cons(xa_be_x64_ipra_align(ipra, head(funcs), fn_ir), acc))

# Default module-compilation loop with `keep-call-trap-p = nil` for hosted builds and preassembled templates.
# local
def xa_be_x64_compile_mod_loop_facts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, ipra, acc):
    return xa_be_x64_compile_mod_loop_facts_ex(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, nogc_fns, nhr_ctx, ipra, None, acc)

# Starts each raw module leaf that other module functions call on a 32-byte boundary (`align32`, op 191): small hot
# leaves at a 48 mod 64 start measurably starve the front end; entry points called only from outside stay packed.
def xa_be_x64_ipra_align(ipra, fn, ir):
    if ((ipra is None) or (not (xa_air_fn_name(fn) in ipra[3]))):
        return ir
    else:
        return cons([191], ir)

# Compute the GC and no-heap-regs facts once for all functions supplied to the module backend.
def xa_be_x64_compile_mod_loop_tgt_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, sv_m, acc):
    nhr_ctx = xa_be_x64_mk_nhr_ctx(funcs, target)
    return xa_be_x64_compile_mod_loop_facts(funcs, xa_be_x64_fpx_label_map(fn_lbl_map), data_map, cmod, fast_ra_p, check_p, target, sv_m, xa_be_x64_compute_nogc_fns(funcs), nhr_ctx, (None if al_truthy(fast_ra_p) else xa_be_x64_ipra_init(funcs, nhr_ctx)), acc)

# Compile every function in an AIR-L module sequentially while threading updated cmod intern tables.
def xa_be_x64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, acc):
    return xa_be_x64_compile_mod_loop_tgt_sv(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, xa_air_ra_target_x64(), xa_be_x64_compute_sv_lbls(funcs, fn_lbl_map), acc)

# Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege, check, and `keep-call-trap-p` flags.
def xa_be_x64_compile_mod_full_opts_ex(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, verify_p, check_p, keep_call_trap_p):
    vres = (xa_air_verify_mod_opts(air_l_mod, allow_priv_p) if al_truthy(verify_p) else [True, None])
    if (nth(0, vres) is None):
        return xa_air_err(("AIR module verification failed: " + xa_be_x64_join_errs(nth(1, vres))))
    else:
        dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(air_l_mod), {})
        funcs = xa_air_mod_funcs(air_l_mod)
        target = xa_air_ra_target_x64()
        sv_m = xa_be_x64_compute_sv_lbls(funcs, fn_lbl_map)
        nhr_ctx = xa_be_x64_mk_nhr_ctx(funcs, target)
        return xa_be_x64_compile_mod_loop_facts_ex(funcs, xa_be_x64_fpx_label_map(fn_lbl_map), dm, cmod, fast_ra_p, check_p, target, sv_m, xa_be_x64_compute_nogc_fns(funcs), nhr_ctx, (None if al_truthy(fast_ra_p) else xa_be_x64_ipra_init(funcs, nhr_ctx)), keep_call_trap_p, None)

# Verify and compile an entire AIR-L module to x86-64 IR lists with explicit privilege and check flags.
def xa_be_x64_compile_mod_full_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, verify_p, check_p):
    return xa_be_x64_compile_mod_full_opts_ex(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, verify_p, check_p, None)

# Verify and compile an AIR-L module with checks enabled and configurable privileged-op permission.
def xa_be_x64_compile_mod_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p):
    return xa_be_x64_compile_mod_full_opts(air_l_mod, fn_lbl_map, cmod, fast_ra_p, allow_priv_p, True, True)

# Look up an external host symbol address, failing closed on names missing from `rt_jit_symtab`.
def xa_be_x64_jit_lookup_ext(sym_2, ext_tbl):
    hit = ext_tbl.get(sym_2)
    if (hit is None):
        raise RuntimeError(("Unknown x86-64 JIT symbol: " + str(sym_2)))
    else:
        return hit

# True iff a rel32/RIP-relative reference from anywhere inside the 32 MiB (+64 KiB) JIT buffer at `jitvbase`
# reaches `addr` without signed 32-bit displacement overflow.
def xa_be_x64_jit_rel32_safe_p(addr, jitvbase):
    return (
        al_bool(((addr - (jitvbase + 33619968)) >= -2147483648)) and
        al_bool(((addr - jitvbase) <= 2147483647))
    )

# Record every string label defined in a normalized IR/data list (numeric labels stay function-local).
def xa_be_x64_jit_collect_lbls(insts, tbl):
    if (insts is None):
        return tbl
    else:
        ins = head(insts)
        if (pairp(ins) and al_num_eq(head(ins), 0) and stringp(nth(1, ins))):
            return xa_be_x64_jit_collect_lbls(tail(insts), map_put(tbl, nth(1, ins), True))
        else:
            return xa_be_x64_jit_collect_lbls(tail(insts), tbl)

# Record the string labels of every normalized function IR in `irs`.
def xa_be_x64_jit_collect_irs_lbls(irs, tbl):
    if (irs is None):
        return tbl
    else:
        return xa_be_x64_jit_collect_irs_lbls(tail(irs), xa_be_x64_jit_collect_lbls(head(irs), tbl))

# Add to `need` every string label that a label-referencing opcode in the normalized list `insts` names and the unit
# does not define: `jmp`/`jmps`/`call`/`mov-ripr`/`quad-label` keep it in slot 1, `jcc`/`jccs`/`lea-rip`/`mov-rrip`
# in slot 2 (exactly the forms `xa-be-x64-jit-rw-ins` and `xa-be-x64-jit-rewrite-data` resolve against the host).
def xa_be_x64_jit_need_lbls(insts, local_lbls, need):
    if (insts is None):
        return need
    else:
        ins = head(insts)
        lbl = (lambda __xar_k: (nth(1, ins) if al_equal(__xar_k, 7) or al_equal(__xar_k, 8) or al_equal(__xar_k, 9) or al_equal(__xar_k, 17) or al_equal(__xar_k, 47) else (nth(2, ins) if al_equal(__xar_k, 5) or al_equal(__xar_k, 6) or al_equal(__xar_k, 15) or al_equal(__xar_k, 16) or al_equal(__xar_k, 180) else None)))(head(ins))
        return xa_be_x64_jit_need_lbls(tail(insts), local_lbls, (
            map_put(need, lbl, True)
            if (stringp(lbl) and (not (lbl in local_lbls)) and (not (lbl in need)))
            else need
        ))

# Collect the external labels referenced by every normalized function IR in `irs`.
def xa_be_x64_jit_need_irs(irs, local_lbls, need):
    if (irs is None):
        return need
    else:
        return xa_be_x64_jit_need_irs(tail(irs), local_lbls, xa_be_x64_jit_need_lbls(head(irs), local_lbls, need))

# Bind the host symbols a unit references to their `rt_jit_symtab` addresses in one pass over the alist. Only names in
# `need` are inserted (a later duplicate wins, as in a full-table build), so a unit pays one hash probe per host
# symbol instead of two full 1,100+ entry map builds; the result is both the external table and the assembler seed.
def xa_be_x64_jit_ext_need(symalist, need, tbl):
    if (symalist is None):
        return tbl
    else:
        ent = head(symalist)
        return xa_be_x64_jit_ext_need(tail(symalist), need, (map_put(tbl, head(ent), tail(ent)) if (head(ent) in need) else tbl))

# Normalize every function IR in `irs` to numeric opcodes, preserving order.
def xa_be_x64_jit_norm_irs(irs, acc):
    if (irs is None):
        return reverse(acc)
    else:
        return xa_be_x64_jit_norm_irs(tail(irs), cons(xa_norm_insts(head(irs)), acc))

# External target of a label operand: a string label not defined by the unit itself, else nil.
def xa_be_x64_jit_ext_target(lbl, local_lbls):
    if (stringp(lbl) and (not (lbl in local_lbls))):
        return lbl
    else:
        return None

# Clear the hot and cold code accumulators of an xa-cmod. Plain functions stand in for `xa-cmod-upd` here: that
# macro is defined in a later module, which the single-pass Stage-0 VM cannot expand inside this file.
def xa_be_x64_cmod_reset_code(mod):
    return cons(None, cons(None, tail(tail(mod))))

# Clear only the hot code accumulator of an xa-cmod, keeping its cold code, id counter, and metadata.
def xa_be_x64_cmod_reset_hot(mod):
    return cons(None, tail(mod))

# Set the pure flag (metadata slot 20) and `xcmo2` (slot 21) of an xa-cmod, as for sandboxed JIT modules.
def xa_be_x64_cmod_set_pure_o2(mod, o2val):
    return xa_cmod_with_v(mod, map_put(map_put(tail(tail(tail(mod))), 20, True), 21, o2val))

# First veneer id at or after `id` whose `.Ljit_ven_<id>` label collides with no unit-local or external label.
def xa_be_x64_jit_free_ven_id(id, local_lbls, ext_tbl):
    vlbl = (".Ljit_ven_" + str(id))
    if ((vlbl in local_lbls) or (vlbl in ext_tbl)):
        return xa_be_x64_jit_free_ven_id(al_wrap((id + 1)), local_lbls, ext_tbl)
    else:
        return id

# Return (label next-id ven-map ven-rev) for the deduplicated register-free far veneer
# `jmp qword ptr [rip + 2]; ud2; .quad addr` (`FF 25 02 00 00 00 0F 0B` = 796855659068007935 LE + 8-byte addr).
# Preserves every GPR (including r11 live into rt_tail_guard / rt_tail_guard_chk), flags, and stack.
def xa_be_x64_jit_add_veneer(sym_2, jc, next_id, ven_map, ven_rev):
    hit = ven_map.get(sym_2)
    if (not (hit is None)):
        return [hit, next_id, ven_map, ven_rev]
    else:
        addr = xa_be_x64_jit_lookup_ext(sym_2, nth(1, jc))
        vid = xa_be_x64_jit_free_ven_id(next_id, nth(0, jc), nth(1, jc))
        vlbl = (".Ljit_ven_" + str(vid))
        ven_rev2 = cons([46, addr], cons([46, 796855659068007935], cons([0, vlbl], ven_rev)))
        return [vlbl, al_wrap((vid + 1)), map_put(ven_map, sym_2, vlbl), ven_rev2]

# Rewrite one branch (`op`/`cc` prefix + external `ext`) as a rel32 form when near, else through a far veneer;
# short rel8 forms are widened since external targets are never within rel8 range.
def xa_be_x64_jit_rw_branch(wop, cc, ext, jc, next_id, ven_map, ven_rev, acc):
    addr = xa_be_x64_jit_lookup_ext(ext, nth(1, jc))
    if al_truthy(xa_be_x64_jit_rel32_safe_p(addr, nth(2, jc))):
        return [cons(([wop, ext] if (cc is None) else [wop, cc, ext]), acc), next_id, ven_map, ven_rev]
    else:
        vr = xa_be_x64_jit_add_veneer(ext, jc, next_id, ven_map, ven_rev)
        vlbl = nth(0, vr)
        return [cons(([wop, vlbl] if (cc is None) else [wop, cc, vlbl]), acc), nth(1, vr), nth(2, vr), nth(3, vr)]

# Rewrite one normalized instruction against the JIT link context `jc` = (local-lbls ext-tbl jitvbase), returning
# (acc next-id ven-map ven-rev): far `lea-rip`/`mov-rrip` become `movabs` (+ load), far `mov-ripr` stores go
# through r11, and external `quad-label` words become absolute quads.
def xa_be_x64_jit_rw_ins(ins, jc, next_id, ven_map, ven_rev, acc):
    op = head(ins)
    local_lbls = nth(0, jc)
    ext_tbl = nth(1, jc)
    jitvbase = nth(2, jc)
    if (al_num_eq(op, 7) or al_num_eq(op, 8) or al_num_eq(op, 9)):
        ext = xa_be_x64_jit_ext_target(nth(1, ins), local_lbls)
        if (ext is None):
            return [cons(ins, acc), next_id, ven_map, ven_rev]
        else:
            return xa_be_x64_jit_rw_branch((9 if al_num_eq(op, 9) else 7), None, ext, jc, next_id, ven_map, ven_rev, acc)
    elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
        ext = xa_be_x64_jit_ext_target(nth(2, ins), local_lbls)
        if (ext is None):
            return [cons(ins, acc), next_id, ven_map, ven_rev]
        else:
            return xa_be_x64_jit_rw_branch(5, nth(1, ins), ext, jc, next_id, ven_map, ven_rev, acc)
    elif (al_num_eq(op, 15) or al_num_eq(op, 16)):
        ext = xa_be_x64_jit_ext_target(nth(2, ins), local_lbls)
        if (ext is None):
            return [cons(ins, acc), next_id, ven_map, ven_rev]
        else:
            addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl)
            reg = nth(1, ins)
            if al_truthy(xa_be_x64_jit_rel32_safe_p(addr, jitvbase)):
                return [cons(ins, acc), next_id, ven_map, ven_rev]
            elif al_num_eq(op, 15):
                return [cons([4, reg, addr], acc), next_id, ven_map, ven_rev]
            else:
                return [cons([2, reg, reg, 0], cons([4, reg, addr], acc)), next_id, ven_map, ven_rev]
    elif al_num_eq(op, 17):
        ext = xa_be_x64_jit_ext_target(nth(1, ins), local_lbls)
        if (ext is None):
            return [cons(ins, acc), next_id, ven_map, ven_rev]
        else:
            addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl)
            reg = nth(2, ins)
            if al_truthy(xa_be_x64_jit_rel32_safe_p(addr, jitvbase)):
                return [cons(ins, acc), next_id, ven_map, ven_rev]
            elif al_num_eq(reg, 11):
                raise RuntimeError("x86-64 JIT far mov-ripr from r11 unsupported")
            else:
                return [cons([3, 11, 0, reg], cons([4, 11, addr], acc)), next_id, ven_map, ven_rev]
    elif al_num_eq(op, 180):
        ext = xa_be_x64_jit_ext_target(nth(2, ins), local_lbls)
        if (ext is None):
            return [cons(ins, acc), next_id, ven_map, ven_rev]
        else:
            addr = xa_be_x64_jit_lookup_ext(ext, ext_tbl)
            reg = nth(1, ins)
            if al_truthy(xa_be_x64_jit_rel32_safe_p(addr, jitvbase)):
                return [cons(ins, acc), next_id, ven_map, ven_rev]
            else:
                return [cons([81, reg, 11, 0], cons([4, 11, addr], acc)), next_id, ven_map, ven_rev]
    elif al_num_eq(op, 47):
        ext = xa_be_x64_jit_ext_target(nth(1, ins), local_lbls)
        if (ext is None):
            return [cons(ins, acc), next_id, ven_map, ven_rev]
        else:
            return [cons([46, xa_be_x64_jit_lookup_ext(ext, ext_tbl)], acc), next_id, ven_map, ven_rev]
    else:
        return [cons(ins, acc), next_id, ven_map, ven_rev]

# Rewrite normalized function IR, threading veneer state only for opcodes with possible external references.
def xa_be_x64_jit_rw_loop(insts, jc, next_id, ven_map, ven_rev, acc):
    if (insts is None):
        return [reverse(acc), next_id, ven_map, ven_rev]
    else:
        ins = head(insts)
        __xar_case_k = head(ins)
        if al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47) or al_equal(__xar_case_k, 180):
            r = xa_be_x64_jit_rw_ins(ins, jc, next_id, ven_map, ven_rev, acc)
            return xa_be_x64_jit_rw_loop(tail(insts), jc, nth(1, r), nth(2, r), nth(3, r), nth(0, r))
        else:
            return xa_be_x64_jit_rw_loop(tail(insts), jc, next_id, ven_map, ven_rev, cons(ins, acc))

# Resolve external `quad-label` words in JIT data to absolute host addresses (all data references are absolute).
def xa_be_x64_jit_rewrite_data(dforms, local_lbls, ext_tbl, acc):
    if (dforms is None):
        return reverse(acc)
    else:
        ins = head(dforms)
        ext = (xa_be_x64_jit_ext_target(nth(1, ins), local_lbls) if al_num_eq(head(ins), 47) else None)
        return xa_be_x64_jit_rewrite_data(tail(dforms), local_lbls, ext_tbl, cons((ins if (ext is None) else [46, xa_be_x64_jit_lookup_ext(ext, ext_tbl)]), acc))

# Rewrite and stream each function IR into `sst` (per-function numeric label scopes), threading veneer state;
# returns (sst next-id ven-map ven-rev).
def xa_be_x64_jit_stream_irs(irs, jc, next_id, ven_map, ven_rev, sst):
    if (irs is None):
        return [sst, next_id, ven_map, ven_rev]
    else:
        rw = xa_be_x64_jit_rw_loop(head(irs), jc, next_id, ven_map, ven_rev, None)
        return xa_be_x64_jit_stream_irs(tail(irs), jc, nth(1, rw), nth(2, rw), nth(3, rw), xa_stream_add_fn_ir(nth(0, rw), nth(2, jc), sst))

# Link user, init, and top-level IR plus data into a W^X JIT package at `jitvbase`: user functions precede
# `xa_init_program` (the backtrace symbolization bound), top-level code and far veneers follow it. The host-symbol
# table holds only the externals the unit references (per call, so nothing is shared or stale across threads or
# units); it doubles as the assembler seed since no referenced external is a unit-local label.
def xa_be_x64_emit_jit(u_irs, init_ir, top_irs, udata, symalist, jitvbase):
    u_n = xa_be_x64_jit_norm_irs(u_irs, None)
    init_n = xa_norm_insts(init_ir)
    top_n = xa_be_x64_jit_norm_irs(top_irs, None)
    udata_n = xa_norm_insts(udata)
    local_lbls = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_x64_jit_collect_lbls(udata_n, __th_4)
                            )(xa_be_x64_jit_collect_irs_lbls(top_n, __th_3))
                    )(xa_be_x64_jit_collect_lbls(init_n, __th_2))
            )(xa_be_x64_jit_collect_irs_lbls(u_n, __th_1))
    )({})
    need = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_x64_jit_need_lbls(udata_n, local_lbls, __th_4)
                            )(xa_be_x64_jit_need_irs(top_n, local_lbls, __th_3))
                    )(xa_be_x64_jit_need_lbls(init_n, local_lbls, __th_2))
            )(xa_be_x64_jit_need_irs(u_n, local_lbls, __th_1))
    )({})
    ext_tbl = ({} if al_num_eq(al_len(need), 0) else xa_be_x64_jit_ext_need(symalist, need, {}))
    jc = [local_lbls, ext_tbl, jitvbase]
    sst0 = xa_stream_new(0, ext_tbl)
    r1 = xa_be_x64_jit_stream_irs(u_n, jc, 0, {}, None, sst0)
    r2 = xa_be_x64_jit_stream_irs([init_n], jc, nth(1, r1), nth(2, r1), nth(3, r1), nth(0, r1))
    r3 = xa_be_x64_jit_stream_irs(top_n, jc, nth(1, r2), nth(2, r2), nth(3, r2), nth(0, r2))
    ven_rev = nth(3, r3)
    sst4 = (nth(0, r3) if (ven_rev is None) else xa_stream_add_ir(reverse(ven_rev), jitvbase, nth(0, r3)))
    return xa_stream_finish_jit(sst4, xa_be_x64_jit_rewrite_data(udata_n, local_lbls, ext_tbl, None), jitvbase)

# Synthesize the JIT unit's `xa_init_program`: frame-sized gs:[504] stack check, sandbox fuel tick, counted frame,
# symbol/bigint/quote init, the rt_w2s_jit_init_freeze hook (non-sandbox units: a multicore CLI unit's constants go
# to the perm heap before any top-level form runs), then a call to the post-init top-level function (no standalone
# const freeze or sandbox-worker skip: those belong to the host binary); returns (cmod . peepholed-ir).
def xa_be_x64_jit_init_program_ir(cmod, top_fn, fn_lbl_map):
    initregs = [3, 14, 15]
    ctx0 = make_xa_fnctx("", "", None, None, 0, 0, None, None, None, None, None, initregs, 0, None)
    qmod0 = xa_be_x64_cmod_reset_code(cmod)
    rq = xa_init_quotes_loop(reverse(xa_cmod_xcmquos(qmod0)), ctx0, qmod0)
    qmod1 = tail(rq)
    quocode = reverse(xa_cmod_xcmcode(qmod1))
    smod2 = xa_be_x64_cmod_reset_hot(qmod1)
    objpfx = xa_cmod_xcmobjpfx(smod2)
    nslots0 = al_wrap((3 + xa_fnctx_xfcmaxslot(head(rq))))
    nslots = (al_wrap((nslots0 + 1)) if al_num_eq((nslots0 & 1), 0) else nslots0)
    sb_p = xa_cmod_sandbox_p(smod2)
    _sb_fchk = (
        raise_err("Sandbox frame size limit exceeded")
        if (al_truthy(sb_p) and (nslots > 4096))
        else True
    )
    sg_st = xa_be_x64_emit_stack_guard(
        al_wrap((8 * al_wrap((nslots + 4)))),
        [[[0, "xa_init_program"]], None, smod2]
    )
    b0 = nth(0, sg_st)
    smod3 = nth(2, sg_st)
    b1 = (
        xa_asm(b0, mov_rgs(11, 328), sub_ri(11, 1), mov_gsr(328, 11), jcc("l", "rt_sandbox_fuel_err"))
        if al_truthy(sb_p)
        else b0
    )
    b2 = xa_rt_pro_with(nslots, 0, b1)
    b3 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod3)), objpfx, b2)
    b4 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod3)), objpfx, b3)
    b5 = xa_rev_prepend(quocode, b4)
    b5f = (b5 if al_truthy(sb_p) else xa_asm(b5, call("rt_w2s_jit_init_freeze")))
    b6 = (
        b5f
        if (xa_cmod_xcmtops(smod3) is None)
        else xa_asm(b5f, call(xa_be_x64_fn_lbl(top_fn, fn_lbl_map)))
    )
    b7 = xa_rt_epi_onto(b6)
    return cons(smod3, xa_peephole_for_mod(reverse(b7), smod3))

# Compile AIR-L functions to peepholed x86-64 IR lists one after another (`o2-peep-p`: the AOT O2 peephole used for
# non-sandbox user code, else the module peephole), threading cmod intern tables; returns (irs . cmod).
def xa_be_x64_jit_compile_irs_seq(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, o2_peep_p, target, nogc_fns, nhr_ctx, acc):
    if (funcs is None):
        return cons(reverse(acc), cmod)
    else:
        res = xa_be_x64_compile_fn_with_facts_nhr(head(funcs), fn_lbl_map, data_map, cmod, fast_ra_p, check_p, target, None, nogc_fns, nhr_ctx)
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            cmod1 = xa_be_x64_cmod_reset_hot(nth(1, payload))
            ir = nth(0, payload)
            opt = (xa_peephole_o2(ir) if al_truthy(o2_peep_p) else xa_peephole_for_mod(ir, cmod1))
            return xa_be_x64_jit_compile_irs_seq(tail(funcs), fn_lbl_map, data_map, cmod1, fast_ra_p, check_p, o2_peep_p, target, nogc_fns, nhr_ctx, cons(opt, acc))

# Label-id span reserved for each parallel JIT codegen chunk (chunk k counts up from `id0 + (k+1) * span`), so worker
# labels never collide; a chunk that would outgrow it fails closed in `xa-be-x64-jit-par-merge`.
def xa_be_x64_jit_par_span():
    return 10000000

# Worker cmod for one chunk: the fork-time module (its intern maps resolve what earlier code interned) with empty code,
# cold code, intern order lists, quotes and data, and the chunk's private label-id base.
def xa_be_x64_jit_par_cmod(mod, base_id):
    v = tail(tail(tail(mod)))
    return cons(
        None,
        cons(
            None,
            cons(
                base_id,
                map_put(map_put(map_put(map_put(map_put(v, 7, None), 9, None), 11, None), 12, None), 13, None)
            )
        )
    )

# `pmap-vec` worker: compile one contiguous chunk of functions in order, exactly as the sequential loop would from the
# fork-time module; returns #(irs symord strord bigord quos data cold base-id final-id), the lists holding only
# what the chunk added (newest first).
def xa_be_x64_jit_par_chunk(task):
    r = xa_be_x64_jit_compile_irs_seq(al_at(task, 1), al_at(task, 3), al_at(task, 4), al_at(task, 2), al_at(task, 5), al_at(task, 6), al_at(task, 7), xa_air_ra_target_x64(), al_at(task, 8), al_at(task, 9), None)
    cm = tail(r)
    return [
        head(r),
        xa_cmod_xcmsymord(cm),
        xa_cmod_xcmstrord(cm),
        xa_cmod_xcmbigord(cm),
        xa_cmod_xcmquos(cm),
        xa_cmod_xcmdata(cm),
        xa_cmod_xcmcold(cm),
        al_at(task, 0),
        xa_cmod_xcmid(cm)
    ]

# Build the contiguous, order-preserving chunk tasks from the chunk lists of `xa-be-x64-jit-par-split`.
def xa_be_x64_jit_par_tasks(chunks, k, id0, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, o2_peep_p, nogc_fns, nhr_ctx, acc):
    if (chunks is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        base = al_wrap((id0 + al_wrap((al_wrap((k + 1)) * xa_be_x64_jit_par_span()))))
        return xa_be_x64_jit_par_tasks(tail(chunks), al_wrap((k + 1)), id0, cmod, fn_lbl_map, data_map, fast_ra_p, check_p, o2_peep_p, nogc_fns, nhr_ctx, cons(
            [
                base,
                head(chunks),
                xa_be_x64_jit_par_cmod(cmod, base),
                fn_lbl_map,
                data_map,
                fast_ra_p,
                check_p,
                o2_peep_p,
                nogc_fns,
                nhr_ctx
            ],
            acc
        ))

# Codegen cost proxy of one AIR-L function: its instruction count plus one per block.
def xa_be_x64_jit_fn_weight_loop(blks, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_be_x64_jit_fn_weight_loop(blks, al_wrap((i + 1)), n, al_wrap((acc + al_wrap((1 + xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(blks, i))))))))

# Weights of `funcs` in order.
def xa_be_x64_jit_fn_weights(funcs, acc):
    if (funcs is None):
        return reverse(acc)
    else:
        blks = xa_air_fn_blocks(head(funcs))
        return xa_be_x64_jit_fn_weights(tail(funcs), cons(xa_be_x64_jit_fn_weight_loop(blks, 0, xa_air_v_nblks(blks), 0), acc))

# Index of the first chunk boundary `j*wt/k` (j <= k) that cumulative weight `c` has not reached.
def xa_be_x64_jit_par_next_j(c, k, wt, j):
    if ((j < k) and (al_wrap((c * k)) >= al_wrap((j * wt)))):
        return xa_be_x64_jit_par_next_j(c, k, wt, al_wrap((j + 1)))
    else:
        return j

# Cut `funcs` (weights `ws`, total `wt`) into at most `k` contiguous non-empty chunks of about `wt/k` weight each,
# closing a chunk once the running weight `c` passes the next boundary; deterministic in the input alone.
def xa_be_x64_jit_par_split(funcs, ws, k, wt, c, j, cur, acc):
    if (funcs is None):
        return reverse((acc if (cur is None) else cons(reverse(cur), acc)))
    else:
        c1 = al_wrap((c + head(ws)))
        cur1 = cons(head(funcs), cur)
        if ((j < k) and (al_wrap((c1 * k)) >= al_wrap((j * wt)))):
            return xa_be_x64_jit_par_split(tail(funcs), tail(ws), k, wt, c1, xa_be_x64_jit_par_next_j(c1, k, wt, j), None, cons(reverse(cur1), acc))
        else:
            return xa_be_x64_jit_par_split(tail(funcs), tail(ws), k, wt, c1, j, cur1, acc)

# Sum of a weight list.
def xa_be_x64_jit_sum(ws, acc):
    if (ws is None):
        return acc
    else:
        return xa_be_x64_jit_sum(tail(ws), al_wrap((acc + head(ws))))

# Fold one chunk's new intern entries (`fwd`, oldest first) into the module table `tbl` and order list `mord`: a key
# that an earlier chunk already interned keeps the module's id, and the chunk's label (`pfx` + id) for it is mapped to
# the module label in `ren`, exactly the dedup a sequential compile performs; returns (tbl mord ren).
def xa_be_x64_jit_par_merge_ord(fwd, pfx, mod, tbl, mord, ren):
    if (fwd is None):
        return [tbl, mord, ren]
    else:
        it = head(fwd)
        hit = xa_sb_get_val(tail(it), tbl)
        if (hit is None):
            return xa_be_x64_jit_par_merge_ord(tail(fwd), pfx, mod, xa_sb_put(tail(it), head(it), tbl), cons(it, mord), ren)
        else:
            return xa_be_x64_jit_par_merge_ord(tail(fwd), pfx, mod, tbl, mord, map_put(ren, xa_obj_sym(pfx, head(it), mod), xa_obj_sym(pfx, hit, mod)))

# The renamed label operand of one IR instruction (label-bearing opcodes as in `xa-be-x64-jit-need-lbls`, symbolic or
# numeric), or nil when it carries no label from `ren`.
def xa_be_x64_jit_par_ren_lbl(ins, ren):
    op = (head(ins) if numberp(head(ins)) else xa_op_id(head(ins)))
    __xar_case_k = op
    if al_equal(__xar_case_k, 7) or al_equal(__xar_case_k, 8) or al_equal(__xar_case_k, 9) or al_equal(__xar_case_k, 17) or al_equal(__xar_case_k, 47):
        return ren.get(nth(1, ins))
    elif al_equal(__xar_case_k, 5) or al_equal(__xar_case_k, 6) or al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16):
        return ren.get(nth(2, ins))
    else:
        return None

# True when some instruction of `insts` references a label renamed in `ren`.
def xa_be_x64_jit_par_ren_hit_p(insts, ren):
    if (insts is None):
        return None
    elif (xa_be_x64_jit_par_ren_lbl(head(insts), ren) is None):
        return xa_be_x64_jit_par_ren_hit_p(tail(insts), ren)
    else:
        return True

# Rewrite the label operands of `insts` through `ren` (renamed instructions come out in numeric-opcode form).
def xa_be_x64_jit_par_ren_insts(insts, ren, acc):
    if (insts is None):
        return reverse(acc)
    else:
        ins = head(insts)
        nl = xa_be_x64_jit_par_ren_lbl(ins, ren)
        op = (head(ins) if numberp(head(ins)) else xa_op_id(head(ins)))
        return xa_be_x64_jit_par_ren_insts(tail(insts), ren, cons(
            (ins if (nl is None) else (cons(op, cons(nl, tail(tail(ins)))) if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, 7) or al_equal(__xar_k, 8) or al_equal(__xar_k, 9) or al_equal(__xar_k, 17) or al_equal(__xar_k, 47) else None))(op)) else cons(op, cons(nth(1, ins), cons(nl, tail(tail(tail(ins)))))))),
            acc
        ))

# Apply `ren` to each function IR of a chunk, copying only the IRs that reference a renamed label.
def xa_be_x64_jit_par_ren_irs(irs, ren, acc):
    if (irs is None):
        return reverse(acc)
    else:
        return xa_be_x64_jit_par_ren_irs(tail(irs), ren, cons(
            (
                xa_be_x64_jit_par_ren_insts(head(irs), ren, None)
                if al_truthy(xa_be_x64_jit_par_ren_hit_p(head(irs), ren))
                else head(irs)
            ),
            acc
        ))

# Merge chunk results in chunk order into the fork-time module `mod`: intern entries are deduplicated and renamed as
# above, quotes, data and cold code are prepended chunk by chunk, so the module and every IR match what the
# sequential loop produces up to label names; returns (irs . cmod) with the id counter past every chunk's span.
def xa_be_x64_jit_par_merge(res_vec, idx, mod, syms, symord, strs, strord, bigs, bigord, quos, data, cold, irs_rev):
    if (idx >= al_len(res_vec)):
        v = tail(tail(tail(mod)))
        return cons(
            reverse(irs_rev),
            cons(
                None,
                cons(
                    cold,
                    cons(
                        al_wrap((xa_cmod_xcmid(mod) + al_wrap((al_wrap((idx + 1)) * xa_be_x64_jit_par_span())))),
                        map_put(map_put(map_put(map_put(map_put(map_put(map_put(map_put(v, 6, syms), 7, symord), 8, strs), 9, strord), 10, bigs), 11, bigord), 12, quos), 13, data)
                    )
                )
            )
        )
    else:
        res = al_at(res_vec, idx)
        if (al_at(res, 8) >= al_wrap((al_at(res, 7) + xa_be_x64_jit_par_span()))):
            raise RuntimeError("x86-64 JIT parallel codegen: chunk label-id span exhausted")
        else:
            ms = xa_be_x64_jit_par_merge_ord(reverse(al_at(res, 1)), "xsym_", mod, syms, symord, {})
            mt = xa_be_x64_jit_par_merge_ord(reverse(al_at(res, 2)), "xstr_", mod, strs, strord, nth(2, ms))
            mb = xa_be_x64_jit_par_merge_ord(reverse(al_at(res, 3)), "xbig_", mod, bigs, bigord, nth(2, mt))
            ren = nth(2, mb)
            dup_p = al_bool((al_len(ren) > 0))
            cirs = (xa_be_x64_jit_par_ren_irs(al_at(res, 0), ren, None) if al_truthy(dup_p) else al_at(res, 0))
            cdata = (xa_be_x64_jit_par_ren_insts(al_at(res, 5), ren, None) if al_truthy(dup_p) else al_at(res, 5))
            return xa_be_x64_jit_par_merge(res_vec, al_wrap((idx + 1)), mod, nth(0, ms), nth(1, ms), nth(0, mt), nth(1, mt), nth(0, mb), nth(1, mb), xa_append_fast(al_at(res, 4), quos), xa_append_fast(cdata, data), xa_append_fast(al_at(res, 6), cold), xa_rev_prepend(cirs, irs_rev))

# Compile `n` (>= the parallel threshold) non-sandbox functions as up to `k` weight-balanced contiguous chunks over
# `pmap-vec` (the pool claims chunks dynamically; the runtime runs them inline inside an `xa-jit-call`, a sandbox or a
# non-main thread), then merge them deterministically. Quoted data labels are registered on the parent module first,
# so chunks never build a second quote object for a label another chunk also references.
def xa_be_x64_jit_par_compile_irs(funcs, n, fn_lbl_map, data_map, cmod0, fast_ra_p, check_p, o2_peep_p):
    cmod = xa_cmod_prereg_quote_dm(data_map, cmod0)
    ws = xa_be_x64_jit_fn_weights(funcs, None)
    k = xa_be_x64_jit_par_nchunks(n)
    chunks = xa_be_x64_jit_par_split(funcs, ws, k, xa_be_x64_jit_sum(ws, 0), 0, 1, None, None)
    tasks = xa_be_x64_jit_par_tasks(chunks, 0, xa_cmod_xcmid(cmod), cmod, fn_lbl_map, data_map, fast_ra_p, check_p, o2_peep_p, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, xa_air_ra_target_x64()), None)
    res_vec = pmap_vec(xa_be_x64_jit_par_chunk, tasks)
    return xa_be_x64_jit_par_merge(res_vec, 0, cmod, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod), xa_cmod_xcmcold(cmod), None)

# Chunk count for `n` functions: about three functions per chunk, between 8 and 24, so the 8-thread pool can balance.
def xa_be_x64_jit_par_nchunks(n):
    k = al_wrap((n // 3))
    if (k < 8):
        return 8
    elif (k > 24):
        return 24
    else:
        return k

# Compile AIR-L functions to peepholed x86-64 IR lists, returning (irs . cmod). From 24 functions, non-sandbox units
# fan out over parallel chunk workers whose deterministic merge yields the sequential loop's IRs and module tables up
# to label names (so the linked package bytes are identical); sandbox units and smaller lists stay sequential.
def xa_be_x64_jit_compile_irs(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, o2_peep_p, target, acc):
    n = (xa_list_len(funcs) if ((acc is None) and (xa_cmod_sandbox_p(cmod) is None)) else 0)
    if (n >= 24):
        return xa_be_x64_jit_par_compile_irs(funcs, n, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, o2_peep_p)
    else:
        return xa_be_x64_jit_compile_irs_seq(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, check_p, o2_peep_p, target, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, target), acc)

# Lower a prepared cmod through AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for
# sandboxes) to x86-64 and link a W^X JIT package; the top-level function and its lifted lambdas are split past
# `xa_init_program` exactly like the AOT layout so top-level quotes and backtraces behave identically.
def xa_be_x64_compile_jit_from_cmod(cmod0, symalist, jitvbase):
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["jit", True, None])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    data_map = xa_air_build_data_map_loop(xa_air_mod_data(hmod), {})
    sb = al_bool((not (xa_cmod_sandbox_p(cmod0) is None)))
    lmod = (xa_air_opt_verify_hmod(True, hmod) if al_truthy(sb) else xa_air_opt_compile_hmod(None, hmod))
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0)
    cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0)
    target = xa_air_ra_target_x64()
    f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None)
    upr = xa_be_x64_jit_compile_irs(head(f_sp), fn_lbl_map, data_map, cmod0b, sb, sb, al_bool((not al_truthy(sb))), target, None)
    tpr = xa_be_x64_jit_compile_irs(tail(f_sp), fn_lbl_map, data_map, tail(upr), sb, sb, None, target, None)
    ipr = xa_be_x64_jit_init_program_ir(tail(tpr), top_fn, fn_lbl_map)
    return xa_be_x64_emit_jit(head(upr), tail(ipr), head(tpr), xa_build_user_data(head(ipr)), symalist, jitvbase)

# Run the x86-64 JIT front end over raw Alien forms on the whole program (user macros, std prelude, scan, &rest
# lowering, export uniqueness, function caps, uniqueness, shake, fixparams and type inference), so every checked
# error is raised before any codegen; returns `(cmod . uforms)` with the user-macro-expanded forms.
# !caps: (!jit !io !try)
def xa_be_x64_jit_frontend(forms):
    upm = xa_expand_user_macros_pm(forms, None, None)
    uforms = head(upm)
    mforms = xa_mod_localize_gen_privs(
        xa_prep_forms_with(
            uforms,
            al_or(xa_forms_use_std_p([uforms]), lambda: xa_air_rest_apply_plp_p(uforms))
        ),
        tail(upm)
    )
    no_tc = xa_cli_no_typecheck_p()
    strict_tc = xa_cli_strict_types_p()
    mod0a = xa_cmod_new()
    mod0 = (
        xa_cmod_set_o2(mod0a, [None, None, None, xa_cflags_with_tc(None, no_tc, strict_tc)])
        if (al_truthy(no_tc) or al_truthy(strict_tc))
        else mod0a
    )
    mod1r = xa_scan_top_loop_pre(mforms, mod0)
    _ffi = xa_ffi_validate_mod(mod1r)
    mod1 = xa_rstl_lower_cmod(mod1r)
    mod1s = xa_shake_mod(xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), None)), None)
    mod1f = xa_infer_fixparams(mod1s)
    mod1ty = xa_infer_types_mod(mod1f)
    return cons(mod1ty, uforms)

# Compile raw Alien forms (user macros, std prelude, scan, shake, fixparam and type inference) into an x86-64
# AIR W^X JIT package linked against the host runtime symbols in `symalist`.
# !caps: (!jit !io !try)
def xa_be_x64_compile_jit(forms, symalist, jitvbase):
    return xa_be_x64_compile_jit_from_cmod(head(xa_be_x64_jit_frontend(forms)), symalist, jitvbase)

# Hardened sandbox front end (AST shape/cost budget, purity, no defmacro, no std redefinition, static caps) that
# compiles untrusted forms into a fuel-ticked x86-64 AIR W^X JIT package. Macros expand once, under the node
# budget, and the scan takes that output as is: a second expansion would rerun trait Pass A over its own
# `__xat_` helpers and reject them. The defmacro expander's scratch unit compiles only the functions its walker and
# user macros reach (`xa-umac-scratch-shake`), and when its helpers shadow builtins its generated code calls them by
# their `__xa_b_` aliases (`xa-umac-shield-forms`).
# !caps: !io
def xa_be_x64_compile_jit_sandbox(forms0, symalist, jitvbase, caps):
    forms = xa_norm_vec_lits(forms0)
    mscratch = xa_macro_scratch_caps_p(caps)
    _dchk = (True if al_truthy(mscratch) else xa_sbx_check_depth(forms))
    _chk = xa_check_no_internal_ops(forms)
    _pchk = xa_check_pure_syntax(forms)
    _sbok = (True if al_truthy(mscratch) else xa_sb_validate_ast(forms))
    _nchk = xa_mod_chk_nested_modimp(forms)
    mforms = (xa_expand_modules(forms) if al_truthy(xa_mod_has_forms_p(forms)) else forms)
    _nomac = (
        raise_err("defmacro is not supported inside xa-jit-sandbox; pre-expand macros first")
        if al_truthy(xa_umac_has_defmacro_p(mforms))
        else True
    )
    expanded = xa_expand_macros_lim(mforms, (0 if al_truthy(mscratch) else 20000))
    _dchk2 = (True if al_truthy(mscratch) else xa_sbx_check_depth(expanded))
    _nstd = xa_sb_check_no_std_redef(expanded)
    snames = xa_prep_shadow_names(expanded, None)
    uforms = (
        xa_umac_shield_forms(expanded, snames)
        if (al_truthy(mscratch) and (not (snames is None)))
        else expanded
    )
    stdforms = xa_prep_std_forms_sn(snames)
    pforms = xa_append_fast(stdforms, uforms)
    cspec = xa_sandbox_caps_spec(caps)
    cf = xa_cflags_with_tc(
        [None, cspec, True],
        xa_cli_no_typecheck_direct_p(),
        xa_cli_strict_types_direct_p()
    )
    mod0a = xa_cmod_new()
    mod0 = xa_be_x64_cmod_set_pure_o2(mod0a, [None, None, None, cf])
    mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0))
    mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(xa_check_jit_export_uniq(mod1), True))
    mod1s = (
        xa_umac_scratch_shake(mod1u, uforms, stdforms)
        if al_truthy(mscratch)
        else xa_shake_mod(mod1u, None)
    )
    mod1c = xa_check_caps_mod(xa_check_fn_caps_mod(mod1s, True))
    mod1f = xa_infer_fixparams(mod1c)
    mod1ty = xa_infer_types_mod(mod1f)
    return xa_be_x64_compile_jit_from_cmod(mod1ty, symalist, jitvbase)

# Strictly audited x86-64 pure XMM-to-memory store opcodes (`movsd`/`movupd`/`movss [base+disp], xmm`)
# proven against `xa-enc-pfx-xmem-raw` to never write any GPR (`r11`, `b`, `i`) or alter control flow.
# local
def xa_be_x64_lea11_safe_op_p(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 115):
        return True
    else:
        return None

# Eliminate back-to-back identical `(148 11 b i sc d)` (`lea r11, [b + i*2^sc + d]`) across non-GPR stores/FP ops.
# local
def xa_be_x64_dedup_lea11_loop(xs, cur, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = head(ins)
        if (al_num_eq(op, 148) and
            (xa_list_len(ins) >= 4) and
            al_num_eq(nth(1, ins), 11) and
            (not al_num_eq(nth(2, ins), 11)) and
            (not al_num_eq(nth(3, ins), 11))):
            if al_equal(ins, cur):
                return xa_be_x64_dedup_lea11_loop(tail(xs), cur, acc)
            else:
                return xa_be_x64_dedup_lea11_loop(tail(xs), ins, cons(ins, acc))
        elif ((not (cur is None)) and al_truthy(xa_be_x64_lea11_safe_op_p(op))):
            return xa_be_x64_dedup_lea11_loop(tail(xs), cur, cons(ins, acc))
        else:
            return xa_be_x64_dedup_lea11_loop(tail(xs), None, cons(ins, acc))

# Drop redundant duplicate `lea r11, [base + idx*sc + disp]` instructions emitted across consecutive scalar FP stores.
def xa_be_x64_dedup_lea_r11(ir):
    if pairp(ir):
        return xa_be_x64_dedup_lea11_loop(ir, None, None)
    else:
        return ir

# Build a map from each local label `(0 lbl)` to its instruction-list tail in `xs`.
# local
def xa_be_x64_lbl_tail_map(xs, m):
    if (xs is None):
        return m
    else:
        ins = head(xs)
        return xa_be_x64_lbl_tail_map(tail(xs), (map_put(m, nth(1, ins), tail(xs)) if al_num_eq(head(ins), 0) else m))

# Walk worklist `wl` of acyclic instruction tails confirming `r11` (bit 11 = 2048) is killed before any read on every path.
# Uses `'done` for cleanly terminated paths; falling off end-of-IR (`(null cur)`) fails closed (`nil`).
# local
def xa_be_x64_r11_dead_wl(cur, wl, lbl_m, defs, seen, budget: int):
    if (budget <= 0):
        return None
    elif al_eq(cur, sym("done")):
        if (wl is None):
            return True
        else:
            return xa_be_x64_r11_dead_wl(head(wl), tail(wl), lbl_m, defs, seen, al_wrap((budget - 1)))
    elif (cur is None):
        return None
    else:
        ins = head(cur)
        op = head(ins)
        b1 = al_wrap((budget - 1))
        if al_num_eq(op, 0):
            lbl = nth(1, ins)
            if (lbl in seen):
                return xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
            else:
                return xa_be_x64_r11_dead_wl(tail(cur), wl, lbl_m, defs, map_put(seen, lbl, True), b1)
        elif al_num_eq(op, 21):
            return xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
        elif (al_num_eq(op, 7) or al_num_eq(op, 8)):
            tgt = nth(1, ins)
            if (tgt in lbl_m):
                if (tgt in seen):
                    return xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
                else:
                    return xa_be_x64_r11_dead_wl(lbl_m.get(tgt), wl, lbl_m, defs, map_put(seen, tgt, True), b1)
            elif al_truthy(xa_be_x64_r11_ext_clobber_p(tgt, defs)):
                return xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
            else:
                return None
        elif (al_num_eq(op, 5) or al_num_eq(op, 6)):
            tgt = nth(2, ins)
            if (tgt in lbl_m):
                wl1 = (wl if (tgt in seen) else cons(lbl_m.get(tgt), wl))
                s1 = (seen if (tgt in seen) else map_put(seen, tgt, True))
                return xa_be_x64_r11_dead_wl(tail(cur), wl1, lbl_m, defs, s1, b1)
            elif al_truthy(xa_be_x64_r11_ext_clobber_p(tgt, defs)):
                return xa_be_x64_r11_dead_wl(tail(cur), wl, lbl_m, defs, seen, b1)
            else:
                return None
        elif al_num_eq(op, 9):
            if al_truthy(xa_be_x64_r11_ext_clobber_p(nth(1, ins), defs)):
                return xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
            else:
                return None
        elif (al_num_eq(op, 78) or al_num_eq(op, 139)):
            if al_num_eq(nth(2, ins), 11):
                return None
            else:
                return xa_be_x64_r11_dead_wl(tail(cur), wl, lbl_m, defs, seen, b1)
        else:
            u = xa_be_x64_lv_step(ins, 0, None, None, None, 61759)
            a = xa_be_x64_lv_step(ins, 131071, None, None, None, 61759)
            if (not al_num_eq((u & 2048), 0)):
                return None
            elif al_num_eq((a & 2048), 0):
                return xa_be_x64_r11_dead_wl(sym("done"), wl, lbl_m, defs, seen, b1)
            else:
                return xa_be_x64_r11_dead_wl(tail(cur), wl, lbl_m, defs, seen, b1)

# True when `r11` is provably dead on every path forward from `xs` in acyclic function IR `ir` (fails closed).
def xa_be_x64_r11_dead_cfg_p(xs, lbl_m, defs):
    return xa_be_x64_r11_dead_wl(xs, None, lbl_m, defs, {}, 96)

# Build local label-to-tail lookup map for `xa-be-x64-r11-dead-cfg-p`.
def xa_be_x64_tc_ovf_lbl_tails(ir):
    return xa_be_x64_lbl_tail_map(ir, {})

# Reorder `emit-ord` so any hot tiny (<= 5 insts, 0-param, pred-cnt <= 2, non-cold) loop-latch target `F` of a
# hot `br` block `b` (or a 2-hop chain `b -> g -> F` where `g` is a 1-inst pure guard) falls straight through after `b`.
# local
def xa_be_x64_r3_latch_insts_ok(iv: list[Any], i: int, n: int):
    if (i >= n):
        return True
    else:
        op = str(xa_air_inst_op(al_vec_ref(iv, i)))
        if (al_equal(op, "l.add") or
            al_equal(op, "l.sub") or
            al_equal(op, "l.loadx") or
            al_equal(op, "l.storex") or
            al_equal(op, "l.trunc") or
            al_equal(op, "l.sext") or
            al_equal(op, "l.zext") or
            al_equal(op, "l.shl") or
            al_equal(op, "l.fix.word")):
            return xa_be_x64_r3_latch_insts_ok(iv, al_wrap((i + 1)), n)
        else:
            return None

# local
def xa_be_x64_r3_tiny_latch_p(blk, blks, blkidx):
    tm = xa_air_blk_term(blk)
    at = xa_air_blk_attrs(blk)
    iv = xa_air_blk_insts(blk)
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        lambda as_:
                                            (
                                                lambda tid:
                                                    (
                                                        xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blks, tid)), "loop-header")
                                                        if (not (tid is None))
                                                        else None
                                                    )
                                            )((
                                                    blkidx.get(str(xa_air_v_op_arg1(head(as_))))
                                                    if (pairp(as_) and al_eq(xa_air_v_op_tag(head(as_)), sym("blk-ref")))
                                                    else None
                                                ))
                                    )(xa_air_term_args(tm))
                                    if al_equal(str(xa_air_term_op(tm)), "jump")
                                    else None
                                )
                                if (not (tm is None))
                                else None
                            )
                            if (not al_truthy(xa_air_v_has_attr_p(at, "loop-header")))
                            else None
                        )
                        if (not al_truthy(xa_air_v_has_attr_p(at, "handler")))
                        else None
                    )
                    if (not al_truthy(xa_air_v_has_attr_p(at, "cold")))
                    else None
                )
                if al_truthy(xa_be_x64_r3_latch_insts_ok(iv, 0, al_len(iv)))
                else None
            )
            if (al_len(iv) <= 5)
            else None
        )
        if (xa_air_blk_params(blk) is None)
        else None
    )

# local
def xa_be_x64_r4_guard_cmp_p(op: str):
    return (
        al_equal(op, "l.ule") or
        (
            al_equal(op, "l.ult") or
            (
                al_equal(op, "l.uge") or
                (
                    al_equal(op, "l.ugt") or
                    (
                        al_equal(op, "l.le") or
                        (
                            al_equal(op, "l.lt") or
                            (
                                al_equal(op, "l.ge") or
                                (al_equal(op, "l.gt") or (al_equal(op, "l.eq") or al_equal(op, "l.ne")))
                            )
                        )
                    )
                )
            )
        )
    )

# If non-cold 0-param single-pred block `gid` holds <= 1 pure cmp inst ending in `br` to a tiny latch `L`, return `L` else nil.
# local
def xa_be_x64_r4_fast_guard_latch(gid: int, b: int, blks, blkidx, pred_cnt):
    if ((gid <= 0) or al_num_eq(gid, b) or (not al_equal(pred_cnt.get(gid), 1))):
        return None
    else:
        gblk = al_vec_ref(blks, gid)
        gt = xa_air_blk_term(gblk)
        gat = xa_air_blk_attrs(gblk)
        giv = xa_air_blk_insts(gblk)
        if (pairp(xa_air_blk_params(gblk)) or
            (al_len(giv) > 1) or
            (al_num_eq(al_len(giv), 1) and
                (not al_truthy(xa_be_x64_r4_guard_cmp_p(str(xa_air_inst_op(giv[0])))))) or
            al_truthy(xa_air_v_has_attr_p(gat, "cold")) or
            al_truthy(xa_air_v_has_attr_p(gat, "handler")) or
            al_truthy(xa_air_v_has_attr_p(gat, "loop-header")) or
            (gt is None) or
            (not al_equal(str(xa_air_term_op(gt)), "br"))):
            return None
        else:
            tas = xa_air_term_args(gt)
            t2 = (
                blkidx.get(str(xa_air_v_op_arg1(nth(1, tas))))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))
                else None
            )
            f2 = (
                blkidx.get(str(xa_air_v_op_arg1(nth(2, tas))))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))
                else None
            )
            t2_ok = (
                (
                    (
                        (
                            (
                                xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, t2), blks, blkidx)
                                if al_truthy((lambda pc: (al_bool((not (pc is None))) and al_bool((pc <= 2))))(pred_cnt.get(t2)))
                                else None
                            )
                            if (not al_num_eq(t2, gid))
                            else None
                        )
                        if (not al_num_eq(t2, b))
                        else None
                    )
                    if (t2 > 0)
                    else None
                )
                if (not (t2 is None))
                else None
            )
            f2_ok = (
                (
                    (
                        (
                            (
                                xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, f2), blks, blkidx)
                                if al_truthy((lambda pc: (al_bool((not (pc is None))) and al_bool((pc <= 2))))(pred_cnt.get(f2)))
                                else None
                            )
                            if (not al_num_eq(f2, gid))
                            else None
                        )
                        if (not al_num_eq(f2, b))
                        else None
                    )
                    if (f2 > 0)
                    else None
                )
                if (not (f2 is None))
                else None
            )
            if (al_truthy(t2_ok) and (not al_truthy(f2_ok))):
                return t2
            elif (al_truthy(f2_ok) and (not al_truthy(t2_ok))):
                return f2
            else:
                return None

def xa_be_x64_r3_drop_id(ord, mv: int, acc):
    if (ord is None):
        return reverse(acc)
    elif al_num_eq(head(ord), mv):
        return xa_be_x64_r3_drop_id(tail(ord), mv, acc)
    else:
        return xa_be_x64_r3_drop_id(tail(ord), mv, cons(head(ord), acc))

# local
def xa_be_x64_r3_ins_after(ord, aft: int, mv: int, acc):
    if (ord is None):
        return reverse(acc)
    elif al_num_eq(head(ord), aft):
        return xa_be_x64_r3_ins_after(tail(ord), aft, mv, cons(mv, cons(head(ord), acc)))
    else:
        return xa_be_x64_r3_ins_after(tail(ord), aft, mv, cons(head(ord), acc))

# local
def xa_be_x64_r3_latch_find(ord, blks, blkidx, pred_cnt):
    if ((ord is None) or (tail(ord) is None)):
        return None
    else:
        b = head(ord)
        nx = head(tail(ord))
        blk = al_vec_ref(blks, b)
        tm = xa_air_blk_term(blk)
        if ((tm is None) or
            (not al_equal(str(xa_air_term_op(tm)), "br")) or
            al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"))):
            return xa_be_x64_r3_latch_find(tail(ord), blks, blkidx, pred_cnt)
        else:
            tas = xa_air_term_args(tm)
            tid = (
                blkidx.get(str(xa_air_v_op_arg1(nth(1, tas))))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))
                else None
            )
            fid = (
                blkidx.get(str(xa_air_v_op_arg1(nth(2, tas))))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))
                else None
            )
            ft = (
                (
                    (
                        (
                            xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, fid), blks, blkidx)
                            if al_truthy((lambda pc: (al_bool((not (pc is None))) and al_bool((pc <= 2))))(pred_cnt.get(fid)))
                            else None
                        )
                        if (not al_num_eq(fid, nx))
                        else None
                    )
                    if (fid > 0)
                    else None
                )
                if (not (fid is None))
                else None
            )
            tt = (
                (
                    (
                        (
                            xa_be_x64_r3_tiny_latch_p(al_vec_ref(blks, tid), blks, blkidx)
                            if al_truthy((lambda pc: (al_bool((not (pc is None))) and al_bool((pc <= 2))))(pred_cnt.get(tid)))
                            else None
                        )
                        if (not al_num_eq(tid, nx))
                        else None
                    )
                    if (tid > 0)
                    else None
                )
                if (not (tid is None))
                else None
            )
            tg = (
                None
                if (al_truthy(ft) or al_truthy(tt) or (tid is None))
                else xa_be_x64_r4_fast_guard_latch(tid, b, blks, blkidx, pred_cnt)
            )
            fg = (
                None
                if (al_truthy(ft) or al_truthy(tt) or (not (tg is None)) or (fid is None))
                else xa_be_x64_r4_fast_guard_latch(fid, b, blks, blkidx, pred_cnt)
            )
            if (al_truthy(ft) and (not al_truthy(tt))):
                return [b, fid]
            elif (al_truthy(tt) and (not al_truthy(ft))):
                return [b, tid]
            elif (not (tg is None)):
                return [b, tid, tg]
            elif (not (fg is None)):
                return [b, fid, fg]
            else:
                return xa_be_x64_r3_latch_find(tail(ord), blks, blkidx, pred_cnt)

# Returns `'yes` if reachable subgraph calls `fname`, `'no` if exhausted without calling `fname`, `'unk` on fuel limit.
# local
def xa_be_x64_r4_has_self_call_p(wl, blks, bi, fname, seen, fuel: int):
    if (wl is None):
        return sym("no")
    elif (fuel <= 0):
        return sym("unk")
    elif (head(wl) in seen):
        return xa_be_x64_r4_has_self_call_p(tail(wl), blks, bi, fname, seen, fuel)
    else:
        b = head(wl)
        blk = al_vec_ref(blks, b)
        iv = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        if al_truthy(xa_be_x64_r4_iv_calls_fn(iv, 0, al_len(iv), fname)):
            return sym("yes")
        else:
            tgs = (None if (tm is None) else xa_air_r2eq_targs(xa_air_term_args(tm), bi, None))
            return xa_be_x64_r4_has_self_call_p(xa_rev_prepend(tgs, tail(wl)), blks, bi, fname, map_put(seen, b, True), al_wrap((fuel - 1)))

# local
def xa_be_x64_r4_iv_calls_fn(iv: list[Any], i: int, n: int, fname):
    if (i >= n):
        return None
    else:
        ins = al_vec_ref(iv, i)
        as_ = xa_air_inst_args(ins)
        if (al_equal(str(xa_air_inst_op(ins)), "call") and
            pairp(as_) and
            al_eq(xa_air_v_op_tag(head(as_)), sym("imm-sym")) and
            al_equal(str(xa_air_v_op_arg1(head(as_))), fname)):
            return True
        else:
            return xa_be_x64_r4_iv_calls_fn(iv, al_wrap((i + 1)), n, fname)

# local
def xa_be_x64_r4_reach_blks(wl, blks, bi, seen, fuel: int):
    if ((wl is None) or (fuel <= 0)):
        return seen
    elif (head(wl) in seen):
        return xa_be_x64_r4_reach_blks(tail(wl), blks, bi, seen, fuel)
    else:
        b = head(wl)
        tm = xa_air_blk_term(al_vec_ref(blks, b))
        tgs = (None if (tm is None) else xa_air_r2eq_targs(xa_air_term_args(tm), bi, None))
        return xa_be_x64_r4_reach_blks(xa_rev_prepend(tgs, tail(wl)), blks, bi, map_put(seen, b, True), al_wrap((fuel - 1)))

# local
def xa_be_x64_r4_part_ord(ord, lset, keep_a, tail_a):
    if (ord is None):
        return xa_append_fast(reverse(keep_a), reverse(tail_a))
    else:
        b = head(ord)
        if (b in lset):
            return xa_be_x64_r4_part_ord(tail(ord), lset, keep_a, cons(b, tail_a))
        else:
            return xa_be_x64_r4_part_ord(tail(ord), lset, cons(b, keep_a), tail_a)

# local
def xa_be_x64_r4_set_diff(ks, rset, acc):
    if (ks is None):
        return acc
    else:
        return xa_be_x64_r4_set_diff(tail(ks), rset, (acc if (head(ks) in rset) else map_put(acc, head(ks), True)))

# local
def xa_be_x64_r4_entry_rec_fallthrough(ord, blks, air_fn, bi):
    if ((ord is None) or (tail(ord) is None) or (not al_num_eq(head(ord), 0))):
        return ord
    else:
        b0 = blks[0]
        tm = xa_air_blk_term(b0)
        nx = head(tail(ord))
        if ((tm is None) or (not al_equal(str(xa_air_term_op(tm)), "br"))):
            return ord
        else:
            tas = xa_air_term_args(tm)
            tid = (
                bi.get(str(xa_air_v_op_arg1(nth(1, tas))))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(1, tas)), sym("blk-ref")))
                else None
            )
            fid = (
                bi.get(str(xa_air_v_op_arg1(nth(2, tas))))
                if ((xa_list_len(tas) >= 3) and al_eq(xa_air_v_op_tag(nth(2, tas)), sym("blk-ref")))
                else None
            )
            fnm = str(xa_air_fn_name(air_fn))
            if ((not (tid is None)) and
                (not (fid is None)) and
                al_num_eq(tid, nx) and
                (not al_num_eq(fid, nx)) and
                (fid > 0) and
                al_eq(xa_be_x64_r4_has_self_call_p([tid], blks, bi, fnm, {}, 128), sym("no")) and
                al_eq(xa_be_x64_r4_has_self_call_p([fid], blks, bi, fnm, {}, 128), sym("yes"))):
                l0 = xa_be_x64_r4_reach_blks([tid], blks, bi, {}, 256)
                r0 = xa_be_x64_r4_reach_blks([fid], blks, bi, {}, 256)
                lonly = map_del(xa_be_x64_r4_set_diff(map_keys(l0), r0, {}), 0)
                if (fid in lonly):
                    return ord
                else:
                    return xa_be_x64_r4_part_ord(ord, lonly, None, None)
            else:
                return ord

# local
def xa_be_x64_r3_latch_fallthrough(ord, blks, air_fn):
    bi = xa_air_fn_blkidx(air_fn)
    nb = al_len(blks)
    ord0 = xa_be_x64_r4_entry_rec_fallthrough(ord, blks, air_fn, bi)
    pc = (None if (nb < 4) else xa_air_opt_l_dp_pred_counts(blks, 0, nb, bi, {}))
    hit = (None if (pc is None) else xa_be_x64_r3_latch_find(ord0, blks, bi, pc))
    if (hit is None):
        return ord0
    elif al_num_eq(xa_list_len(hit), 2):
        return xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(ord0, nth(1, hit), None), nth(0, hit), nth(1, hit), None)
    else:
        b = nth(0, hit)
        g = nth(1, hit)
        l = nth(2, hit)
        o1 = xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(ord0, g, None), b, g, None)
        return xa_be_x64_r3_ins_after(xa_be_x64_r3_drop_id(o1, l, None), g, l, None)

# Selftest helper: check whether an IR list contains any instruction with the given opcode number.
def xa_be_x64_ir_has_op_p(ir, op):
    if (ir is None):
        return None
    elif (pairp(head(ir)) and al_num_eq(head(head(ir)), op)):
        return True
    else:
        return xa_be_x64_ir_has_op_p(tail(ir), op)

