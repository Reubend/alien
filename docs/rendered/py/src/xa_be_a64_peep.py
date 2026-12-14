# [Alien pure view (python) | 239 fns, 0 structs | 0 effectful]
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
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_map_fold(fn, init, m):  # unordered fold calling fn(acc, k, v) for each entry
    if not callable(fn): raise TypeError("map-fold: expected function")
    if not isinstance(m, dict): raise TypeError("map-fold: expected map")
    acc = init
    for k, v in m.items(): acc = fn(acc, k, v)
    return acc
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Encode an f64 bit pattern as the 8-bit VFP immediate of `fmov Dd, #imm`, or return -1 when it is not representable
# (the low 48 bits must be zero and the exponent must be `!b:bbbbbbbb:cd`).
def xa_be_a64_fmov_imm8(bits):
    cs = xa_be_a64_u64_chunks(bits)
    w3 = nth(3, cs)
    if (not (al_num_eq(nth(0, cs), 0) and al_num_eq(nth(1, cs), 0) and al_num_eq(nth(2, cs), 0))):
        return -1
    else:
        b = ((w3 >> 13) & 1)
        mid = ((w3 >> 6) & 255)
        nb = ((w3 >> 14) & 1)
        if (al_num_eq(mid, (255 if al_num_eq(b, 1) else 0)) and al_num_eq(nb, al_wrap((1 - b)))):
            return (al_wrap(((w3 >> 15) << 7)) | (al_wrap((b << 6)) | (al_wrap((((w3 >> 4) & 3) << 4)) | (w3 & 15))))
        else:
            return -1

# Decode the raw IEEE-754 bit pattern of an `imm-f` AIR operand payload (special names, `#x` hex, or decimal).
def xa_be_a64_imm_f_bits(a1):
    spbits = xa_be_a64_float_special_bits(a1)
    if (not (spbits is None)):
        return spbits
    elif al_truthy(xa_air_hex_imm_p(a1)):
        return xa_be_a64_parse_hex_i64(a1)
    else:
        return xa_be_a64_f64_to_bits(f64(a1))

# Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 8B `xba_dfk_` pool entry matching `bits`.
# local
def xa_be_a64_find_f64_pool_lbl(xs, bits, lim):
    if ((xs is None) or (lim <= 0)):
        return None
    else:
        d0 = head(xs)
        r1 = tail(xs)
        if (pairp(d0) and
            al_eq(head(d0), 46) and
            al_equal(head(tail(d0)), bits) and
            pairp(r1) and
            pairp(head(r1)) and
            al_eq(head(head(r1)), 0) and
            stringp(head(tail(head(r1)))) and
            al_truthy((lambda p: (numberp(p) and al_bool((p >= 0))))(string_find(head(tail(head(r1))), "xba_dfk_", 0))) and
            pairp(tail(r1)) and
            al_equal(head(tail(r1)), [50])):
            return head(tail(head(r1)))
        else:
            return xa_be_a64_find_f64_pool_lbl(r1, bits, al_wrap((lim - 1)))

# Materialize f64 bits into FPR `freg` with the shortest sequence: `movi` for +0.0, one `fmov #imm8`, a deduplicated
# data-pool `adrp`+`add`+`ldr d` through GPR `tmp` when move-wide needs >= 3 insns, else move-wide + `fmov`.
def xa_be_a64_emit_f64_bits_fpr(bits, freg, tmp, st):
    imm8 = xa_be_a64_fmov_imm8(bits)
    if al_equal(bits, 0):
        return xa_be_a64_emit([sym("v-movi0"), freg], st)
    elif (imm8 >= 0):
        return xa_be_a64_emit([sym("fmov-di"), freg, imm8], st)
    elif (xa_list_len(xa_be_a64_emit_imm64_onto(tmp, bits, None)) >= 3):
        hit = xa_be_a64_find_f64_pool_lbl(xa_cmod_xcmdata(nth(2, st)), bits, 512)
        if (not (hit is None)):
            __th_1 = st
            __th_2 = xa_be_a64_emit([sym("adr-lbl"), tmp, hit], __th_1)
            return xa_be_a64_emit_load_off(sym("d"), freg, tmp, 0, 17, __th_2)
        else:
            lp = xa_be_a64_new_data_lbl("xba_dfk_", st)
            lbl = head(lp)
            st1 = tail(lp)
            cm1 = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (lambda __th_3: xa_cmod_emit_data([46, bits], __th_3))(xa_cmod_emit_data([0, lbl], __th_2))
                    )(xa_cmod_emit_data([50], __th_1))
            )(nth(2, st1))
            __th_1 = [nth(0, st1), nth(1, st1), cm1]
            __th_2 = xa_be_a64_emit([sym("adr-lbl"), tmp, lbl], __th_1)
            return xa_be_a64_emit_load_off(sym("d"), freg, tmp, 0, 17, __th_2)
    else:
        __th_1 = st
        __th_2 = xa_be_a64_emit_imm64(tmp, bits, __th_1)
        return xa_be_a64_emit([sym("fmov-dx"), freg, tmp], __th_2)

# Load a constant AIR operand into FPR `freg`: `imm-f` payloads use `xa-be-a64-emit-f64-bits-fpr`, every other constant
# keeps the GPR staging through `tmp` + `fmov`.
def xa_be_a64_load_const_fpr(op, freg, tmp, data_map, st):
    if al_eq(xa_air_v_op_tag(op), sym("imm-f")):
        return xa_be_a64_emit_f64_bits_fpr(xa_be_a64_imm_f_bits(xa_air_v_op_arg1(op)), freg, tmp, st)
    else:
        __th_1 = st
        __th_2 = xa_be_a64_load_const_reg(op, tmp, None, data_map, __th_1)
        return xa_be_a64_emit([sym("fmov-dx"), freg, tmp], __th_2)

# True when `l.bitcast` of constant `op` into f64 location `xloc` can use the FPR constant forms: the destination is an
# FPR and the operand is raw integer bits (`imm-i`) or an `imm-f` literal.
def xa_be_a64_f64_imm_to_fpr_p(xloc, op):
    tag = xa_air_v_op_tag(op)
    a1 = xa_air_v_op_arg1(op)
    return (
        al_bool((xa_be_a64_op_fpr_id(xloc) >= 0)) and
        (
            (al_eq(tag, sym("imm-i")) and (numberp(a1) and al_bool((not f64p(a1))))) or
            al_eq(tag, sym("imm-f"))
        )
    )

# Materialize the constant f64 operand `op` straight into the FPR named by `xloc` (staging through `x16` if needed).
def xa_be_a64_emit_f64_imm_to_fpr(xloc, op, st):
    a1 = xa_air_v_op_arg1(op)
    bits = (xa_be_a64_imm_f_bits(a1) if al_eq(xa_air_v_op_tag(op), sym("imm-f")) else a1)
    return xa_be_a64_emit_f64_bits_fpr(bits, xa_be_a64_op_fpr_id(xloc), 16, st)

# Audited runtime leaves allowed inside NHR code: GC-free per `xa-be-a64-rt-nogc-p`, never arena entry/exit, never the
# variadic argv-staging ABI, and none of the helpers that read `hp`/`hl` or touch GC metadata.
def xa_be_a64_rt_nhr_p(callee):
    return (
        (
            (
                al_bool((not al_truthy(string_eq_at(callee, 0, "rt_arena_")))) and
                (
                    al_bool((not al_truthy(xa_be_a64_rt_variadic_p(callee)))) and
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
            if al_truthy(xa_be_a64_rt_nogc_p(callee))
            else None
        )
        if stringp(callee)
        else None
    )

# True for AIR-L `l.*` opcodes that may appear in NHR code (rejects allocation, GC polls, write barriers, syscalls,
# frame/heap/limit register access, thread-context slots and any `l.arena*` op).
def xa_be_a64_nhr_l_op_ok_p(op):
    return al_bool((not (al_equal(op, "l.alloc") or
        al_equal(op, "l.alloc.fill") or
        al_equal(op, "l.gc.poll") or
        al_equal(op, "l.sys") or
        al_equal(op, "l.store.wb") or
        al_equal(op, "l.fp.get") or
        al_equal(op, "l.hp.get") or
        al_equal(op, "l.hp.set") or
        al_equal(op, "l.hl.get") or
        al_equal(op, "l.hl.set") or
        al_equal(op, "l.tc.load") or
        al_equal(op, "l.tc.store") or
        al_truthy(string_eq_at(op, 0, "l.arena")))))

# Classify one call for NHR analysis: `deps` (t = none yet, list = module callees) or nil when the call is not provable.
def xa_be_a64_nhr_call_deps(op, args, attrs, deps):
    callee = xa_air_v_callee_name(args)
    if ((callee is None) or (pairp(attrs) and al_truthy(xa_air_v_has_attr_p(attrs, "safepoint")))):
        return None
    elif al_truthy(xa_air_v_call_op_p(op)):
        return cons(callee, (None if al_eq(deps, True) else deps))
    elif al_truthy(xa_be_a64_rt_nhr_p(callee)):
        return deps
    else:
        return None

# Scan one block's instructions for NHR eligibility, threading the dependency state (nil stops the scan).
def xa_be_a64_nhr_inst_deps(insts, i, n, deps):
    if ((deps is None) or (i >= n)):
        return deps
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        d1 = (xa_be_a64_nhr_call_deps(op, xa_air_inst_args(ins), xa_air_inst_attrs(ins), deps) if (al_truthy(xa_air_v_call_op_p(op)) or al_equal(op, "call.rt")) else (deps if (al_equal(op, "h.const") or al_equal(op, "h.refine")) else (deps if al_truthy(string_eq_at(op, 0, "v.")) else (deps if (al_truthy(string_eq_at(op, 0, "l.")) and al_truthy(xa_be_a64_nhr_l_op_ok_p(op))) else None))))
        return xa_be_a64_nhr_inst_deps(insts, al_wrap((i + 1)), n, d1)

# Scan every block (handler blocks and user traps disqualify; tail calls count as call-graph edges).
def xa_be_a64_nhr_blk_deps(blocks, i, n, deps):
    if ((deps is None) or (i >= n)):
        return deps
    else:
        blk = xa_air_v_blk_at(blocks, i)
        tm = xa_air_blk_term(blk)
        op = str(xa_air_term_op(tm))
        args = xa_air_term_args(tm)
        d1 = (None if al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "handler")) else (xa_be_a64_nhr_call_deps(op, args, xa_air_term_attrs(tm), deps) if (al_truthy(xa_air_v_call_op_p(op)) or al_equal(op, "tailcall.rt")) else (deps if (al_equal(op, "ret") or
            al_equal(op, "jump") or
            al_equal(op, "br") or
            al_equal(op, "switch") or
            al_equal(op, "unreachable")) else (deps if (al_equal(op, "trap") and
            pairp(args) and
            (not al_equal(str(xa_air_v_op_arg1(head(args))), "user"))) else None))))
        return xa_be_a64_nhr_blk_deps(blocks, al_wrap((i + 1)), n, xa_be_a64_nhr_inst_deps(xa_air_blk_insts(blk), 0, xa_air_v_ninsts(xa_air_blk_insts(blk)), d1))

# Dependency state of one AIR-L function: t (leaf-like), a callee name list, or nil (not NHR).
def xa_be_a64_nhr_fn_deps(fn):
    blocks = xa_air_fn_blocks(fn)
    return xa_be_a64_nhr_blk_deps(blocks, 0, xa_air_v_nblks(blocks), True)

# Collect optimistic NHR candidates and their call-graph edges for greatest-fixpoint pruning.
def xa_be_a64_nhr_init(funcs, candidates, edges):
    if (funcs is None):
        return cons(candidates, edges)
    else:
        fn = head(funcs)
        nm = xa_air_fn_name(fn)
        deps = xa_be_a64_nhr_fn_deps(fn)
        return xa_be_a64_nhr_init(tail(funcs), (map_put(candidates, nm, True) if al_truthy(deps) else candidates), (cons(cons(nm, deps), edges) if pairp(deps) else edges))

# Prove transitive NHR over `funcs` (closed recursive cycles survive, calls leaving the set are pruned); returns the
# name map or nil when no function qualifies.
def xa_be_a64_compute_nhr_fns(funcs):
    init = xa_be_a64_nhr_init(funcs, {}, None)
    m = xa_be_a64_sv_fixpoint(tail(init), head(init))
    if al_num_eq(al_len(m), 0):
        return None
    else:
        return m

# True when every callee in `deps` is `self-nm` (self-recursion is the only call-graph edge a local check can close).
def xa_be_a64_nhr_all_self_p(deps, self_nm):
    if (deps is None):
        return True
    elif al_equal(head(deps), self_nm):
        return xa_be_a64_nhr_all_self_p(tail(deps), self_nm)
    else:
        return None

# Single-function NHR check used without module facts: leaf, NHR-runtime-only, or purely self-recursive functions.
def xa_be_a64_fn_local_nhr_p(air_fn):
    deps = xa_be_a64_nhr_fn_deps(air_fn)
    if (deps is None):
        return None
    elif al_eq(deps, True):
        return True
    else:
        return xa_be_a64_nhr_all_self_p(deps, xa_air_fn_name(air_fn))

# Resolve the NHR callee map for compiling `air-fn`: nil when disabled (fast RA, sandbox), a module map as given, or for
# `'local` the singleton self map when the function passes the local check.
def xa_be_a64_nhr_resolve(nhr, air_fn, cmod, fast_ra_p):
    if ((nhr is None) or al_truthy(fast_ra_p) or al_truthy(xa_cmod_sandbox_p(cmod))):
        return None
    elif al_eq(nhr, sym("local")):
        if al_truthy(xa_be_a64_fn_local_nhr_p(air_fn)):
            return map_put({}, xa_air_fn_name(air_fn), True)
        else:
            return None
    else:
        return nhr

# Module NHR map for user code compiled into `cmod` (nil for sandboxed modules, which keep every call a safepoint).
def xa_be_a64_user_nhr_fns(funcs, cmod):
    if al_truthy(xa_cmod_sandbox_p(cmod)):
        return None
    else:
        return xa_be_a64_compute_nhr_fns(funcs)

# Append no-heap-regs facts `nhr` as element 8 of each packed worker task list in vector `tasks` (unchanged when nil).
def xa_be_a64_par_tasks_add_nhr(tasks, i, n, nhr):
    if ((nhr is None) or (i >= n)):
        return tasks
    else:
        return xa_be_a64_par_tasks_add_nhr(map_put(tasks, i, xa_append_fast(al_vec_ref(tasks, i), [nhr])), al_wrap((i + 1)), n, nhr)

# Clear the safepoint bit of a direct `call`/`call.u` MIR instruction whose callee is in `nhr-m` (no GC can run in the
# callee, so live roots need no GC-visible home across it); every other instruction is returned unchanged.
def xa_be_a64_nhr_demote_call(mi, ins, op, c0, nhr_m):
    if ((nhr_m is None) or
        (not al_num_eq(c0, 99)) or
        al_num_eq((xa_air_ra_minst_flags(mi) & 1), 0) or
        (not (al_equal(op, "call") or al_equal(op, "call.u")))):
        return mi
    else:
        attrs = xa_air_inst_attrs(ins)
        callee = xa_air_v_callee_name(xa_air_inst_args(ins))
        if ((not (callee is None)) and
            (callee in nhr_m) and
            (not (pairp(attrs) and al_truthy(xa_air_v_has_attr_p(attrs, "safepoint"))))):
            return map_put(mi, 4, al_wrap((xa_air_ra_minst_flags(mi) - 1)))
        else:
            return mi

# True when `ins` neither reads nor writes NZCV nor touches GPR `r`, so a `cset r` may move across it.
def xa_be_a64_peep_cset_neutral_p(ins, r):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("adr-ldr-x")) or al_equal(__xar_case_k, sym("adr-lbl")) or al_equal(__xar_case_k, sym("adr-lbl-add")):
        return al_bool((not al_equal(nth(1, ins), r)))
    elif al_equal(__xar_case_k, sym("mov-rr")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("neg-r")) or al_equal(__xar_case_k, sym("mvn-r")):
        return (al_bool((not al_equal(nth(1, ins), r))) and al_bool((not al_equal(nth(2, ins), r))))
    else:
        return None

# Scan up to `fuel` neutral insns after `cset r`; returns `(mids-rev . rest)` when `rest` starts with `cmp-i r 0`.
def xa_be_a64_peep_cset_sink_scan(xs, r, fuel, mids_rev):
    if (xs is None):
        return None
    elif al_truthy((
        lambda ins:
            (al_eq(head(ins), sym("cmp-i")) and (al_equal(nth(1, ins), r) and al_equal(nth(2, ins), 0)))
    )(head(xs))):
        if (mids_rev is None):
            return None
        else:
            return cons(mids_rev, xs)
    elif (fuel <= 0):
        return None
    elif al_truthy(xa_be_a64_peep_cset_neutral_p(head(xs), r)):
        return xa_be_a64_peep_cset_sink_scan(tail(xs), r, al_wrap((fuel - 1)), cons(head(xs), mids_rev))
    else:
        return None

# Forward loop sinking each `cset r cc` past flag/`r`-neutral moves so it lands next to its `cmp-i r 0` test.
def xa_be_a64_peep_pre_loop(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        if (al_eq(head(ins), sym("cset")) and pairp(tail(xs))):
            m = xa_be_a64_peep_cset_sink_scan(tail(xs), nth(1, ins), 4, None)
            if (m is None):
                return xa_be_a64_peep_pre_loop(tail(xs), cons(ins, acc))
            else:
                return xa_be_a64_peep_pre_loop(tail(m), cons(ins, xa_append_fast(head(m), acc)))
        else:
            return xa_be_a64_peep_pre_loop(tail(xs), cons(ins, acc))

# True when `xs` contains an instruction with opcode `op` (zero-alloc prescan).
def xa_be_a64_peep_has_op_p(xs, op):
    if (xs is None):
        return None
    elif al_eq(head(head(xs)), op):
        return True
    else:
        return xa_be_a64_peep_has_op_p(tail(xs), op)

# Pre-peephole pass: sinks `cset` next to its `cmp-i #0` so the backward fusion folds `cset; cmp; csel/b.cc` (bool
# boxing of `fcmp` results). Returns `ir` itself when it contains no `cset`.
def xa_be_a64_peep_pre(ir):
    if al_truthy(xa_be_a64_peep_has_op_p(ir, sym("cset"))):
        return xa_be_a64_peep_pre_loop(ir, None)
    else:
        return ir

# True for the frame base registers whose slots are thread-private and never device memory (`x29`, `sp`).
def xa_be_a64_peep_frame_base_p(b):
    return (al_equal(b, 29) or al_equal(b, 31))

# Rewrite for `str/stur xR, [fb, off]; ldr/ldur xR2, [fb, off]`: `'drop` (R2 = R), a `mov-rr R2 R`, or nil (no match).
def xa_be_a64_peep_st_ld_rep(ins, ins1):
    op = head(ins)
    op1 = head(ins1)
    if ((al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) and
        (al_eq(op1, sym("ldr-x")) or al_eq(op1, sym("ldur-x"))) and
        al_truthy(xa_be_a64_peep_frame_base_p(nth(2, ins))) and
        al_equal(nth(2, ins), nth(2, ins1)) and
        al_equal(nth(3, ins), nth(3, ins1)) and
        numberp(nth(1, ins)) and
        numberp(nth(1, ins1)) and
        (nth(1, ins) < 29) and
        (nth(1, ins1) < 29)):
        if al_num_eq(nth(1, ins), nth(1, ins1)):
            return sym("drop")
        else:
            return [sym("mov-rr"), nth(1, ins1), nth(1, ins)]
    else:
        return None

# True when `mov-rr d s` is dead because the very next instruction overwrites all of `d` without reading it.
def xa_be_a64_peep_dead_mov_p(ins, ins1):
    d = nth(1, ins)
    s = nth(2, ins)
    return (
        (
            ((xa_be_a64_peep_kills_gpr_p(ins1, d) if (s < 31) else None) if (d < 29) else None)
            if numberp(s)
            else None
        )
        if numberp(d)
        else None
    )

# Rewrite `cmp-i r 0; bcond cc L` (`eq`/`ne`/`lt`/`ge`/`ls`/`hi`) to `cbz`/`cbnz`/`tbnz #63`/`tbz #63` when flags are dead.
def xa_be_a64_peep_cmp0_br(ins, ins1, rest, flag_m):
    if (al_eq(head(ins), sym("cmp-i")) and
        al_equal(nth(2, ins), 0) and
        numberp(nth(1, ins)) and
        (nth(1, ins) < 31) and
        al_eq(head(ins1), sym("bcond"))):
        r = nth(1, ins)
        cc = nth(1, ins1)
        tgt = nth(2, ins1)
        br = ([sym("cbz"), r, tgt] if (al_equal(cc, "eq") or al_equal(cc, "e") or al_equal(cc, "ls") or al_equal(cc, "be")) else ([sym("cbnz"), r, tgt] if (al_equal(cc, "ne") or al_equal(cc, "hi") or al_equal(cc, "a")) else ([sym("tbnz"), r, 63, tgt] if (al_equal(cc, "lt") or al_equal(cc, "l") or al_equal(cc, "mi")) else ([sym("tbz"), r, 63, tgt] if (al_equal(cc, "ge") or al_equal(cc, "pl")) else None))))
        if ((not (br is None)) and al_truthy(xa_be_a64_peep_flags_dead_both_p(rest, tgt, flag_m))):
            return br
        else:
            return None
    else:
        return None

# Map a non-flag-setting add/sub opcode to its flag-setting `adds`/`subs` counterpart, or nil.
# local
def xa_be_a64_peep_to_alus(op):
    __xar_case_k = op
    if al_equal(__xar_case_k, sym("add-i")):
        return sym("adds-i")
    elif al_equal(__xar_case_k, sym("sub-i")):
        return sym("subs-i")
    elif al_equal(__xar_case_k, sym("add-i12")):
        return sym("adds-i12")
    elif al_equal(__xar_case_k, sym("sub-i12")):
        return sym("subs-i12")
    elif al_equal(__xar_case_k, sym("add-r")):
        return sym("adds-r")
    elif al_equal(__xar_case_k, sym("sub-r")):
        return sym("subs-r")
    else:
        return None

# True when ARMv8 condition `cc` depends strictly on Z and/or N flags (never C or V), exact for `adds`/`subs` vs `cmp #0`.
# local
def xa_be_a64_peep_zn_cc_p(cc):
    return (
        al_equal(cc, "eq") or
        (al_equal(cc, "e") or (al_equal(cc, "ne") or (al_equal(cc, "mi") or al_equal(cc, "pl"))))
    )

# Try folding `(add/sub d rn x); (cmp-i d 0); <Z/N-only cset/csel/csinc/csinv/csneg or b.mi/b.pl>` into `adds`/`subs`.
# local
def xa_be_a64_peep_fold_alus(ins, ins1, rest, flag_m):
    sop = xa_be_a64_peep_to_alus(head(ins))
    if ((sop is None) or
        (not pairp(rest)) or
        (not al_eq(head(ins1), sym("cmp-i"))) or
        (not al_equal(nth(2, ins1), 0))):
        return None
    else:
        d = nth(1, ins)
        rn = nth(2, ins)
        ins2 = head(rest)
        op2 = head(ins2)
        if ((not numberp(d)) or
            (d < 0) or
            (d >= 31) or
            (not numberp(rn)) or
            (rn < 0) or
            (rn >= 31) or
            ((al_eq(head(ins), sym("add-r")) or al_eq(head(ins), sym("sub-r"))) and
                ((not numberp(nth(3, ins))) or (nth(3, ins) >= 31))) or
            (not al_equal(nth(1, ins1), d))):
            return None
        elif (al_eq(op2, sym("bcond")) and
            (al_equal(nth(1, ins2), "mi") or al_equal(nth(1, ins2), "pl")) and
            al_truthy(xa_be_a64_peep_flags_dead_both_p(tail(rest), nth(2, ins2), flag_m))):
            return cons(cons(sop, tail(ins)), rest)
        elif ((al_eq(op2, sym("cset")) or
                al_eq(op2, sym("csel")) or
                al_eq(op2, sym("csinc")) or
                al_eq(op2, sym("csinv")) or
                al_eq(op2, sym("csneg"))) and
            al_truthy(xa_be_a64_peep_zn_cc_p((nth(2, ins2) if al_eq(op2, sym("cset")) else nth(4, ins2)))) and
            al_truthy(xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, 16))):
            return cons(cons(sop, tail(ins)), rest)
        else:
            return None

# Emit 1-insn single-bit extract `(and-bm dst rn 0 0)` (bit 0) or `(ubfm dst rn bit bit)` (bits 1..63).
# local
def xa_be_a64_peep_bit_extract(dst, rn, bit):
    if al_num_eq(bit, 0):
        return [sym("and-bm"), dst, rn, 0, 0]
    else:
        return [sym("ubfm"), dst, rn, bit, bit]

# Fold single-bit `and-bm d rn immr 0; cmp-i d 0; (b.eq/ne | cset ne)` when `d` and flags are dead, or return nil.
# On the `bcond` arm, require `d == 16` and `x16-ok-p` so `d` is proven dead across both fallthrough and branch target.
# local
def xa_be_a64_peep_fold_and_bit(ins, ins1, rest, flag_m, x16_ok_p):
    if (not (al_eq(head(ins), sym("and-bm")) and
        al_equal(nth(4, ins), 0) and
        (nth(1, ins) < 31) and
        (nth(2, ins) < 31) and
        al_eq(head(ins1), sym("cmp-i")) and
        al_equal(nth(1, ins1), nth(1, ins)) and
        al_equal(nth(2, ins1), 0) and
        pairp(rest))):
        return None
    else:
        d = nth(1, ins)
        rn = nth(2, ins)
        bit = (al_wrap((64 - nth(3, ins))) & 63)
        ins2 = head(rest)
        op2 = head(ins2)
        tail_2 = tail(rest)
        if (al_eq(op2, sym("bcond")) and
            (al_equal(nth(1, ins2), "eq") or al_equal(nth(1, ins2), "e") or al_equal(nth(1, ins2), "ne")) and
            al_truthy(xa_be_a64_peep_flags_dead_both_p(tail_2, nth(2, ins2), flag_m)) and
            al_num_eq(d, 16) and
            al_truthy(x16_ok_p) and
            al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail_2, 16, 8))):
            return cons([(sym("tbnz") if al_equal(nth(1, ins2), "ne") else sym("tbz")), rn, bit, nth(2, ins2)], tail_2)
        elif (al_eq(op2, sym("cset")) and
            al_equal(nth(2, ins2), "ne") and
            (nth(1, ins2) < 31) and
            (al_equal(nth(1, ins2), d) or al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail_2, d, 8))) and
            al_truthy(xa_be_a64_peep_flags_dead_next_p(tail_2, flag_m, 16))):
            return cons(xa_be_a64_peep_bit_extract(nth(1, ins2), rn, bit), tail_2)
        else:
            return None

# Advance intra-block GPR copy-equivalence alist `copy-m` across one emitted post-RA instruction.
# local
def xa_be_a64_peep_post_cp_step(ins, copy_m):
    op = head(ins)
    if al_eq(op, sym("mov-rr")):
        d = nth(1, ins)
        s = nth(2, ins)
        if ((d < 31) and (s < 31)):
            return cons(cons(d, s), (None if (copy_m is None) else xa_be_a64_peep_al_del_copy(d, copy_m, None)))
        else:
            return None
    elif (copy_m is None):
        return None
    elif al_eq(op, sym("stp-pre")):
        rn = nth(3, ins)
        if (rn < 31):
            return xa_be_a64_peep_al_del_copy(rn, copy_m, None)
        else:
            return copy_m
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("cmp-i")) or al_equal(__xar_k, sym("cmn-i")) or al_equal(__xar_k, sym("cmp-i12")) or al_equal(__xar_k, sym("cmn-i12")) or al_equal(__xar_k, sym("cmp-r")) or al_equal(__xar_k, sym("cmp-sp")) or al_equal(__xar_k, sym("cmp-r-asr63")) or al_equal(__xar_k, sym("cmp-r-lsl")) or al_equal(__xar_k, sym("cmp-r-lsr")) or al_equal(__xar_k, sym("cmp-r-asr")) or al_equal(__xar_k, sym("ccmp-i")) or al_equal(__xar_k, sym("tst-bm")) or al_equal(__xar_k, sym("tst-bm0")) or al_equal(__xar_k, sym("tst-r")) or al_equal(__xar_k, sym("tst-r-lsl")) or al_equal(__xar_k, sym("tst-r-lsr")) or al_equal(__xar_k, sym("tst-r-asr")) or al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("cbz")) or al_equal(__xar_k, sym("cbz-far")) or al_equal(__xar_k, sym("cbnz")) or al_equal(__xar_k, sym("cbnz-far")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbz-far")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("tbnz-far")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("str-rx")) or al_equal(__xar_k, sym("str-rw")) or al_equal(__xar_k, sym("str-rh")) or al_equal(__xar_k, sym("str-rb")) or al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("stur-d")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("stur-s")) or al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-q")) or al_equal(__xar_k, sym("str-rd")) or al_equal(__xar_k, sym("str-rs")) or al_equal(__xar_k, sym("str-rq")) or al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("ldr-s")) or al_equal(__xar_k, sym("ldur-s")) or al_equal(__xar_k, sym("ldr-q")) or al_equal(__xar_k, sym("ldur-q")) or al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldr-rs")) or al_equal(__xar_k, sym("ldr-rq")) or al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("stp-d-off")) or al_equal(__xar_k, sym("ldp-d-off")) or al_equal(__xar_k, sym("stp-q-off")) or al_equal(__xar_k, sym("ldp-q-off")) or al_equal(__xar_k, sym("fcmp-d")) or al_equal(__xar_k, sym("fcmp-s")) or al_equal(__xar_k, sym("fadd-d")) or al_equal(__xar_k, sym("fsub-d")) or al_equal(__xar_k, sym("fmul-d")) or al_equal(__xar_k, sym("fdiv-d")) or al_equal(__xar_k, sym("fsqrt-d")) or al_equal(__xar_k, sym("frintm-d")) or al_equal(__xar_k, sym("frintp-d")) or al_equal(__xar_k, sym("frintz-d")) or al_equal(__xar_k, sym("fmadd-d")) or al_equal(__xar_k, sym("fmsub-d")) or al_equal(__xar_k, sym("fcsel-d")) or al_equal(__xar_k, sym("fmov-dd")) or al_equal(__xar_k, sym("fmov-di")) or al_equal(__xar_k, sym("fmov-dx")) or al_equal(__xar_k, sym("scvtf-dx")) or al_equal(__xar_k, sym("fadd-s")) or al_equal(__xar_k, sym("fsub-s")) or al_equal(__xar_k, sym("fmul-s")) or al_equal(__xar_k, sym("fdiv-s")) or al_equal(__xar_k, sym("fsqrt-s")) or al_equal(__xar_k, sym("fmadd-s")) or al_equal(__xar_k, sym("fmsub-s")) or al_equal(__xar_k, sym("fmov-ss")) or al_equal(__xar_k, sym("fmov-sx")) or al_equal(__xar_k, sym("fcvt-ds")) or al_equal(__xar_k, sym("fcvt-sd")) or al_equal(__xar_k, sym("fcvt-sh")) or al_equal(__xar_k, sym("fcvt-hs")) or al_equal(__xar_k, sym("v-mov")) or al_equal(__xar_k, sym("v-movi0")) or al_equal(__xar_k, sym("v-add")) or al_equal(__xar_k, sym("v-sub")) or al_equal(__xar_k, sym("v-mul")) or al_equal(__xar_k, sym("v-mla")) or al_equal(__xar_k, sym("v-smin")) or al_equal(__xar_k, sym("v-smax")) or al_equal(__xar_k, sym("v-cmeq")) or al_equal(__xar_k, sym("v-cmgt")) or al_equal(__xar_k, sym("v-fadd")) or al_equal(__xar_k, sym("v-fsub")) or al_equal(__xar_k, sym("v-fmul")) or al_equal(__xar_k, sym("v-fdiv")) or al_equal(__xar_k, sym("v-fsqrt")) or al_equal(__xar_k, sym("v-fmla")) or al_equal(__xar_k, sym("v-fmls")) or al_equal(__xar_k, sym("v-fcmeq")) or al_equal(__xar_k, sym("v-fcmgt")) or al_equal(__xar_k, sym("v-orr")) or al_equal(__xar_k, sym("v-and")) or al_equal(__xar_k, sym("v-eor")) or al_equal(__xar_k, sym("v-bsl")) or al_equal(__xar_k, sym("v-ushr")) or al_equal(__xar_k, sym("v-usra")) or al_equal(__xar_k, sym("v-addv")) or al_equal(__xar_k, sym("v-sminv")) or al_equal(__xar_k, sym("v-smaxv")) or al_equal(__xar_k, sym("v-dup-gpr")) or al_equal(__xar_k, sym("v-dup-elt")) or al_equal(__xar_k, sym("nop")) or al_equal(__xar_k, sym("yield")) or al_equal(__xar_k, sym("clrex")) or al_equal(__xar_k, sym("dmb-ish")) or al_equal(__xar_k, sym("dmb-osh")) or al_equal(__xar_k, sym("dmb-ishld")) or al_equal(__xar_k, sym("dmb-oshld")) or al_equal(__xar_k, sym("dsb-ish")) or al_equal(__xar_k, sym("dsb-ishst")) or al_equal(__xar_k, sym("dsb-sy")) or al_equal(__xar_k, sym("isb")) else None))(op)):
        return copy_m
    elif al_eq(op, sym("ldp-off")):
        cm1 = xa_be_a64_peep_al_del_copy(nth(1, ins), copy_m, None)
        if (cm1 is None):
            return None
        else:
            return xa_be_a64_peep_al_del_copy(nth(2, ins), cm1, None)
    elif al_eq(op, sym("adr-str-x")):
        return xa_be_a64_peep_al_del_copy(nth(2, ins), copy_m, None)
    elif al_truthy(xa_be_a64_peep_single_gpr_def_p(op)):
        d = nth(1, ins)
        if (d < 31):
            return xa_be_a64_peep_al_del_copy(d, copy_m, None)
        else:
            return None
    else:
        return None

# Unscale narrow-load tagged-shift roundtrip `(load32/16/8 d ...); (ubfm d d 61 60); (add-i/sub-i d d 8*K); (sbfm d d 3 63)`
# into `(load d ...); (add-i/sub-i d d K)` (exact: 32-bit/narrow values cannot overflow bit 63 under `lsl #3 + imm12`).
# local
def xa_be_a64_peep_unscale_narrow(ins, rest):
    op = head(ins)
    if (not (al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldrsw-x")) or al_equal(__xar_k, sym("ldursw-x")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("ldr-w")) or al_equal(__xar_k, sym("ldur-w")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldr-h")) or al_equal(__xar_k, sym("ldur-h")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("ldrsh-x")) or al_equal(__xar_k, sym("ldursh-x")) or al_equal(__xar_k, sym("ldrsh-rx")) or al_equal(__xar_k, sym("ldr-b")) or al_equal(__xar_k, sym("ldur-b")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldrsb-x")) or al_equal(__xar_k, sym("ldursb-x")) or al_equal(__xar_k, sym("ldrsb-rx")) else None))(op)) and
        pairp(rest) and
        pairp(tail(rest)) and
        pairp(tail(tail(rest))))):
        return None
    else:
        d = nth(1, ins)
        i1 = nth(0, rest)
        i2 = nth(1, rest)
        i3 = nth(2, rest)
        if (numberp(d) and
            (d < 29) and
            al_equal(i1, [sym("ubfm"), d, d, 61, 60]) and
            (al_eq(head(i2), sym("add-i")) or al_eq(head(i2), sym("sub-i"))) and
            al_equal(nth(1, i2), d) and
            al_equal(nth(2, i2), d) and
            numberp(nth(3, i2)) and
            al_num_eq((nth(3, i2) & 7), 0) and
            al_equal(i3, [sym("sbfm"), d, d, 3, 63])):
            k = (nth(3, i2) >> 3)
            tail_2 = tail(tail(tail(rest)))
            if al_num_eq(k, 0):
                return cons(ins, tail_2)
            else:
                return cons(ins, cons([head(i2), d, d, k], tail_2))
        else:
            return None

# Forward post-RA rewrite loop over final IR: unref-label drop, copy-redundant/self/dead/folded moves, 1-step retarget,
# frame reload forwarding, branch inversion, `cbz`/`cbnz`/`tbz`/`tbnz`, range/swidth/select/adds/mul-add/shift-ALU.
# local
def xa_be_a64_peep_post_loop_ex(xs, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, chg):
    if (xs is None):
        return cons(chg, reverse(acc))
    else:
        ins = head(xs)
        op = head(ins)
        rest = tail(xs)
        ins1 = (head(rest) if pairp(rest) else None)
        if (al_eq(op, sym("lbl")) and
            (not (ref_m is None)) and
            al_truthy(xa_be_a64_peep_local_lbl_p(head(tail(ins)))) and
            (not (head(tail(ins)) in ref_m))):
            return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (al_eq(op, sym("mov-rr")) and al_equal(nth(1, ins), nth(2, ins))):
            return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (al_eq(op, sym("mov-rr")) and
            (nth(1, ins) < 31) and
            (nth(2, ins) < 31) and
            (not (copy_m is None)) and
            al_truthy((
                lambda c1, c2:
                    (
                        (al_bool((not (c1 is None))) and al_bool(al_num_eq(c1, nth(2, ins)))) or
                        (al_bool((not (c2 is None))) and al_bool(al_num_eq(c2, nth(1, ins))))
                    )
            )(xa_be_a64_peep_al_get(nth(1, ins), copy_m), xa_be_a64_peep_al_get(nth(2, ins), copy_m)))):
            return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (al_eq(op, sym("mov-rr")) and pairp(ins1) and al_truthy(xa_be_a64_peep_dead_mov_p(ins, ins1))):
            return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (al_eq(op, sym("mov-rr")) and
            pairp(ins1) and
            (nth(1, ins) < 31) and
            (nth(2, ins) < 31) and
            (not al_num_eq(nth(1, ins), 29)) and
            (not al_num_eq(nth(1, ins), 9)) and
            (not al_num_eq(nth(1, ins), nth(2, ins))) and
            al_truthy((
                lambda fmo:
                    al_bool((not (fmo is None)))
            )(al_or(
                    xa_be_a64_peep_fold_mov_op(nth(1, ins), nth(2, ins), ins1),
                    lambda: xa_be_a64_peep_fold_mov_mem(nth(1, ins), nth(2, ins), ins1, tail(rest))
                )))):
            fmo = al_or(
                xa_be_a64_peep_fold_mov_op(nth(1, ins), nth(2, ins), ins1),
                lambda: xa_be_a64_peep_fold_mov_mem(nth(1, ins), nth(2, ins), ins1, tail(rest))
            )
            return xa_be_a64_peep_post_loop_ex(cons(fmo, tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (ins1 is None):
            return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, xa_be_a64_peep_post_cp_step(ins, copy_m), cons(ins, acc), chg)
        elif (al_eq(op, sym("movz")) and
            al_equal(nth(1, ins), 16) and
            al_equal(nth(2, ins), 0) and
            al_equal(nth(3, ins), 0) and
            (al_eq(head(ins1), sym("str-x")) or al_eq(head(ins1), sym("stur-x"))) and
            al_equal(nth(1, ins1), 16) and
            (not al_equal(nth(2, ins1), 16)) and
            al_truthy(xa_be_a64_peep_gpr_dead_in_p(tail(rest), 16, 8))):
            return xa_be_a64_peep_post_loop_ex(cons([head(ins1), 31, nth(2, ins1), nth(3, ins1)], tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif ((al_eq(op, sym("orr-bm")) or al_eq(op, sym("movn"))) and
            (not (flag_m is None)) and
            (not (xa_be_a64_peep_fold_swidth_range(ins, rest, flag_m, x16_ok_p, None) is None))):
            return xa_be_a64_peep_post_loop_ex(xa_be_a64_peep_fold_swidth_range(ins, rest, flag_m, x16_ok_p, None), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (al_eq(op, sym("b")) and al_truthy(xa_be_a64_peep_leading_lbl_p(rest, head(tail(ins))))):
            return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (al_eq(op, sym("bcond")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz"))):
            tgt = xa_be_a64_peep_br_tgt(ins)
            sel = (
                None
                if (ref_m is None)
                else xa_be_a64_peep_fold_select_ex(ins, rest, tgt, ref_m, back_m, flag_m, x16_ok_p)
            )
            tbr = (
                None
                if ((not (sel is None)) or (flag_m is None))
                else xa_be_a64_peep_fold_tbnz63_range(ins, rest, ref_m, flag_m, None)
            )
            ccmp = (
                xa_be_a64_peep_fold_ccmp(ins, rest, flag_m, None)
                if ((sel is None) and (tbr is None) and al_eq(op, sym("bcond")) and (not (flag_m is None)))
                else None
            )
            td = (
                xa_be_a64_peep_fold_tail_diamond(ins, rest, tgt, ref_m, back_m)
                if ((sel is None) and (tbr is None) and (ccmp is None) and (not (ref_m is None)))
                else None
            )
            if (not (sel is None)):
                return xa_be_a64_peep_post_loop_ex(xa_append_fast(head(sel), tail(sel)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif (not (tbr is None)):
                return xa_be_a64_peep_post_loop_ex(tbr, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif (not (ccmp is None)):
                return xa_be_a64_peep_post_loop_ex(ccmp, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif (not (td is None)):
                return xa_be_a64_peep_post_loop_ex(td, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif al_truthy(xa_be_a64_peep_leading_lbl_p(rest, tgt)):
                return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif (al_eq(head(ins1), sym("b")) and
                al_truthy(xa_be_a64_peep_leading_lbl_p(tail(rest), tgt)) and
                (not (xa_be_a64_peep_invert_br(ins, head(tail(ins1))) is None))):
                inv = xa_be_a64_peep_invert_br(ins, head(tail(ins1)))
                return xa_be_a64_peep_post_loop_ex(cons(inv, tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            else:
                return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), chg)
        elif (al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))):
            rep = xa_be_a64_peep_st_ld_rep(ins, ins1)
            if (rep is None):
                return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), chg)
            elif al_eq(rep, sym("drop")):
                return xa_be_a64_peep_post_loop_ex(tail(rest), ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), True)
            else:
                return xa_be_a64_peep_post_loop_ex(cons(rep, tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), True)
        elif (al_eq(op, sym("cmp-i")) and (not (flag_m is None))):
            fz = xa_be_a64_peep_cmp0_br(ins, ins1, tail(rest), flag_m)
            rng = (
                xa_be_a64_peep_fold_range_cm(nth(1, ins), nth(2, ins), rest, ref_m, flag_m, x16_ok_p, None)
                if (fz is None)
                else None
            )
            c1b = (
                xa_be_a64_peep_fold_cmp_1bit(nth(1, ins), nth(2, ins), rest, flag_m, x16_ok_p, None)
                if ((fz is None) and (rng is None))
                else None
            )
            if (not (fz is None)):
                return xa_be_a64_peep_post_loop_ex(cons(fz, tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif (not (rng is None)):
                return xa_be_a64_peep_post_loop_ex(rng, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif (not (c1b is None)):
                return xa_be_a64_peep_post_loop_ex(c1b, ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif (al_equal(nth(2, ins), 0) and
                (nth(1, ins) < 31) and
                al_eq(head(ins1), sym("cset")) and
                (nth(1, ins1) < 31) and
                (al_equal(nth(2, ins1), "lt") or al_equal(nth(2, ins1), "l") or al_equal(nth(2, ins1), "mi")) and
                al_truthy(xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, 16))):
                return xa_be_a64_peep_post_loop_ex(tail(rest), ref_m, flag_m, back_m, x16_ok_p, xa_be_a64_peep_post_cp_step([sym("ubfm"), nth(1, ins1), nth(1, ins), 63, 63], copy_m), cons([sym("ubfm"), nth(1, ins1), nth(1, ins), 63, 63], acc), True)
            else:
                return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), chg)
        elif (al_eq(op, sym("csel")) and al_equal(nth(2, ins), nth(3, ins)) and (nth(1, ins) < 29)):
            d = nth(1, ins)
            s = nth(2, ins)
            return xa_be_a64_peep_post_loop_ex((cons([sym("movz"), d, 0, 0], rest) if al_num_eq(s, 31) else (rest if al_num_eq(d, s) else cons([sym("mov-rr"), d, s], rest))), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif ((al_eq(op, sym("orr-r")) or
                al_eq(op, sym("and-r")) or
                al_eq(op, sym("eor-r")) or
                al_eq(op, sym("sub-r"))) and
            al_equal(nth(2, ins), nth(3, ins)) and
            (nth(1, ins) < 29) and
            (nth(2, ins) < 31)):
            d = nth(1, ins)
            s = nth(2, ins)
            return xa_be_a64_peep_post_loop_ex((cons([sym("movz"), d, 0, 0], rest) if (al_eq(op, sym("eor-r")) or al_eq(op, sym("sub-r"))) else (rest if al_num_eq(d, s) else cons([sym("mov-rr"), d, s], rest))), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (al_eq(op, sym("tst-bm")) and
            al_equal(nth(3, ins), 0) and
            (nth(1, ins) < 31) and
            (not (flag_m is None))):
            bit = (al_wrap((64 - nth(2, ins))) & 63)
            if (al_eq(head(ins1), sym("bcond")) and
                (al_equal(nth(1, ins1), "eq") or al_equal(nth(1, ins1), "e") or al_equal(nth(1, ins1), "ne")) and
                al_truthy(xa_be_a64_peep_flags_dead_both_p(tail(rest), nth(2, ins1), flag_m))):
                return xa_be_a64_peep_post_loop_ex(cons(
                    [(sym("tbnz") if al_equal(nth(1, ins1), "ne") else sym("tbz")), nth(1, ins), bit, nth(2, ins1)],
                    tail(rest)
                ), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
            elif (al_eq(head(ins1), sym("cset")) and
                al_equal(nth(2, ins1), "ne") and
                (nth(1, ins1) < 31) and
                al_truthy(xa_be_a64_peep_flags_dead_next_p(tail(rest), flag_m, 16))):
                be = xa_be_a64_peep_bit_extract(nth(1, ins1), nth(1, ins), bit)
                return xa_be_a64_peep_post_loop_ex(tail(rest), ref_m, flag_m, back_m, x16_ok_p, xa_be_a64_peep_post_cp_step(be, copy_m), cons(be, acc), True)
            else:
                return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, copy_m, cons(ins, acc), chg)
        elif (al_eq(op, sym("and-bm")) and
            (not (flag_m is None)) and
            (not (xa_be_a64_peep_fold_and_bit(ins, ins1, tail(rest), flag_m, x16_ok_p) is None))):
            return xa_be_a64_peep_post_loop_ex(xa_be_a64_peep_fold_and_bit(ins, ins1, tail(rest), flag_m, x16_ok_p), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif ((not (flag_m is None)) and
            (not (xa_be_a64_peep_to_alus(op) is None)) and
            (not (xa_be_a64_peep_fold_alus(ins, ins1, tail(rest), flag_m) is None))):
            return xa_be_a64_peep_post_loop_ex(xa_be_a64_peep_fold_alus(ins, ins1, tail(rest), flag_m), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (al_eq(op, sym("mul")) and
            (not (xa_be_a64_peep_fold_mul_add_ex(ins, ins1, tail(rest)) is None))):
            return xa_be_a64_peep_post_loop_ex(cons(xa_be_a64_peep_fold_mul_add_ex(ins, ins1, tail(rest)), tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif ((al_eq(op, sym("ubfm")) or al_eq(op, sym("sbfm"))) and
            (not (xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, tail(rest)) is None))):
            return xa_be_a64_peep_post_loop_ex(cons(xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, tail(rest)), tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif (not (xa_be_a64_peep_unscale_narrow(ins, rest) is None)):
            return xa_be_a64_peep_post_loop_ex(xa_be_a64_peep_unscale_narrow(ins, rest), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        elif ((not al_eq(op, sym("movk"))) and
            al_truthy(xa_be_a64_peep_single_gpr_def_p(op)) and
            (not (xa_be_a64_peep_try_retarget(ins, rest) is None))):
            return xa_be_a64_peep_post_loop_ex(cons(xa_be_a64_peep_try_retarget(ins, rest), tail(rest)), ref_m, flag_m, back_m, x16_ok_p, copy_m, acc, True)
        else:
            return xa_be_a64_peep_post_loop_ex(rest, ref_m, flag_m, back_m, x16_ok_p, xa_be_a64_peep_post_cp_step(ins, copy_m), cons(ins, acc), chg)

# Backward-compatible wrapper around `xa-be-a64-peep-post-loop-ex`.
def xa_be_a64_peep_post_loop(xs, flag_m, acc):
    return tail(xa_be_a64_peep_post_loop_ex(xs, None, flag_m, {}, None, None, acc, None))

# True when `xs` holds any late branch, compare, bit-test, `adds`/`subs`, `mul-add`, or shift-ALU opportunity.
def xa_be_a64_peep_has_cmp0_br_p(xs):
    if ((xs is None) or (tail(xs) is None)):
        return None
    elif al_truthy((
        lambda ins:
            (
                lambda ins1:
                    (
                        lambda op:
                            (
                                lambda op1:
                                    (
                                        (al_eq(op, sym("cmp-i")) and (al_eq(op1, sym("bcond")) or al_eq(op1, sym("cset")))) or
                                        (
                                            (
                                                al_eq(op, sym("tst-bm")) and
                                                (al_equal(nth(3, ins), 0) and (al_eq(op1, sym("bcond")) or al_eq(op1, sym("cset"))))
                                            ) or
                                            (
                                                (al_eq(op, sym("and-bm")) and (al_equal(nth(4, ins), 0) and al_eq(op1, sym("cmp-i")))) or
                                                (
                                                    (
                                                        (al_eq(op, sym("orr-bm")) or al_eq(op, sym("movn"))) and
                                                        (al_equal(nth(1, ins), 16) and al_eq(op1, sym("cmp-r")))
                                                    ) or
                                                    (
                                                        (
                                                            al_bool((not (xa_be_a64_peep_to_alus(op) is None))) and
                                                            (al_eq(op1, sym("cmp-i")) and al_equal(nth(2, ins1), 0))
                                                        ) or
                                                        (
                                                            (
                                                                al_eq(op, sym("b")) and
                                                                (al_eq(op1, sym("lbl")) and al_equal(head(tail(ins)), head(tail(ins1))))
                                                            ) or
                                                            (
                                                                al_eq(op, sym("bcond")) or
                                                                (
                                                                    al_eq(op, sym("cbz")) or
                                                                    (al_eq(op, sym("cbnz")) or (al_eq(op, sym("tbz")) or al_eq(op, sym("tbnz"))))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                            )(head(ins1))
                    )(head(ins))
            )(head(tail(xs)))
    )(head(xs))):
        return True
    else:
        return xa_be_a64_peep_has_cmp0_br_p(tail(xs))

# True when `xs` holds a self/dead/foldable move, zero-store, retargetable op, `mul-add`, shift-ALU, or frame reload pair.
def xa_be_a64_peep_has_mov_st_p(xs):
    if ((xs is None) or (tail(xs) is None)):
        return None
    elif al_truthy((
        lambda ins:
            (
                lambda ins1:
                    (
                        lambda op:
                            (True if al_eq(op, sym("mov-rr")) else (True if (al_eq(op, sym("movz")) and
                                al_equal(nth(1, ins), 16) and
                                al_equal(nth(2, ins), 0) and
                                al_equal(nth(3, ins), 0) and
                                (al_eq(head(ins1), sym("str-x")) or al_eq(head(ins1), sym("stur-x")))) else (al_bool((not (xa_be_a64_peep_st_ld_rep(ins, ins1) is None))) if (al_eq(op, sym("str-x")) or al_eq(op, sym("stur-x"))) else ((al_eq(head(ins1), sym("add-r")) or al_eq(head(ins1), sym("sub-r"))) if al_eq(op, sym("mul")) else (True if (al_eq(op, sym("csel")) and al_equal(nth(2, ins), nth(3, ins))) else (True if ((al_eq(op, sym("orr-r")) or
                                    al_eq(op, sym("and-r")) or
                                    al_eq(op, sym("eor-r")) or
                                    al_eq(op, sym("sub-r"))) and
                                al_equal(nth(2, ins), nth(3, ins))) else (al_bool((not (xa_be_a64_peep_fold_shift_alu_ex(ins, ins1, tail(tail(xs))) is None))) if (al_eq(op, sym("ubfm")) or al_eq(op, sym("sbfm"))) else (xa_be_a64_peep_single_gpr_def_p(op) if al_eq(head(ins1), sym("mov-rr")) else None))))))))
                    )(head(ins))
            )(head(tail(xs)))
    )(head(xs))):
        return True
    else:
        return xa_be_a64_peep_has_mov_st_p(tail(xs))

# Run bounded fixpoint (`<= rem` passes, exiting immediately when unchanged) of `xa-be-a64-peep-post-loop-ex`.
# local
def xa_be_a64_peep_post_fix(ir, info, rem):
    if (rem <= 0):
        return ir
    else:
        x16_ok = (None if (info is None) else al_bool((not al_truthy(xa_be_a64_peep_x16_ue_p(ir, None)))))
        r = xa_be_a64_peep_post_loop_ex(ir, (nth(0, info) if al_truthy(info) else None), (nth(1, info) if al_truthy(info) else None), (nth(3, info) if al_truthy(info) else {}), x16_ok, None, None, None)
        if (not al_truthy(head(r))):
            return ir
        else:
            ir2 = tail(r)
            info2 = (
                xa_be_a64_peep_label_info_ex(ir2, {}, {}, {}, {}, {})
                if ((rem > 1) and al_truthy(xa_be_a64_peep_has_cmp0_br_p(ir2)))
                else None
            )
            return xa_be_a64_peep_post_fix(ir2, info2, al_wrap((rem - 1)))

# Post-RA AArch64 peephole on a finished function IR list, run before LDP/STP pairing so new adjacencies pair:
# deduplicates identical cold `(brk ...)` stubs, runs exact-liveness `cset`/`and-bit` + narrow-load `lsl #3` unscaling,
# then runs a bounded fixpoint (`<= 4` passes) of late peepholes (copy-prop, retargets, reload forwarding, branch
# inversion, `cbz`/`tbz`, `ccmp-i`, `adds`/`subs`, range/swidth/select/mul/shift).
def xa_be_a64_peep_post(ir):
    ir0 = xa_be_a64_peep_dedup_traps(ir)
    live_p = xa_be_a64_peep_has_post_live_p(ir0)
    br_p = (live_p if al_truthy(live_p) else xa_be_a64_peep_has_cmp0_br_p(ir0))
    if ((not al_truthy(br_p)) and (not al_truthy(xa_be_a64_peep_has_mov_st_p(ir0)))):
        return ir0
    else:
        info0 = (xa_be_a64_peep_label_info_ex(ir0, {}, {}, {}, {}, {}) if al_truthy(br_p) else None)
        ir1 = (xa_be_a64_peep_post_live_ex(ir0, nth(0, info0), nth(1, info0)) if al_truthy(live_p) else ir0)
        info1 = (info0 if al_eq(ir1, ir0) else xa_be_a64_peep_label_info_ex(ir1, {}, {}, {}, {}, {}))
        return xa_be_a64_peep_post_fix(ir1, info1, 4)

# True when any integer operand in `args` equals `29` (x29) or `30` (x30), conservatively guarding leaf frame elision.
# local
def xa_be_a64_peep_args_has_fp_lr_p(args):
    if (args is None):
        return None
    elif (al_equal(head(args), 29) or al_equal(head(args), 30)):
        return True
    else:
        return xa_be_a64_peep_args_has_fp_lr_p(tail(args))

# True when `ins` reads or writes `x29`, `x30`, or `sp` (register `31` in SP-bearing operand positions), or is a call/indirect jump.
# local
def xa_be_a64_peep_leaf_unsafe_p(ins):
    op = head(ins)
    if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("lbl")) or al_equal(__xar_k, sym("b")) or al_equal(__xar_k, sym("bcond")) or al_equal(__xar_k, sym("bcond-far")) or al_equal(__xar_k, sym("ret")) or al_equal(__xar_k, sym("brk")) or al_equal(__xar_k, sym("nop")) or al_equal(__xar_k, sym("dmb-ish")) else None))(op)):
        return None
    elif al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("bl")) or al_equal(__xar_k, sym("blr")) or al_equal(__xar_k, sym("svc")) or al_equal(__xar_k, sym("br")) else None))(op)):
        return True
    elif al_truthy(xa_be_a64_chk_neg_fp_p(ins)):
        return True
    elif al_truthy((lambda __xar_k: ((al_equal(nth(1, ins), 31) or al_equal(nth(2, ins), 31)) if al_equal(__xar_k, sym("sub-i")) or al_equal(__xar_k, sym("add-i")) or al_equal(__xar_k, sym("sub-i12")) or al_equal(__xar_k, sym("add-i12")) else (al_equal(nth(2, ins), 31) if al_equal(__xar_k, sym("ldr-x")) or al_equal(__xar_k, sym("ldur-x")) or al_equal(__xar_k, sym("str-x")) or al_equal(__xar_k, sym("stur-x")) or al_equal(__xar_k, sym("ldr-w")) or al_equal(__xar_k, sym("ldur-w")) or al_equal(__xar_k, sym("str-w")) or al_equal(__xar_k, sym("stur-w")) or al_equal(__xar_k, sym("ldr-h")) or al_equal(__xar_k, sym("ldur-h")) or al_equal(__xar_k, sym("str-h")) or al_equal(__xar_k, sym("stur-h")) or al_equal(__xar_k, sym("ldr-b")) or al_equal(__xar_k, sym("ldur-b")) or al_equal(__xar_k, sym("str-b")) or al_equal(__xar_k, sym("stur-b")) or al_equal(__xar_k, sym("ldr-d")) or al_equal(__xar_k, sym("ldur-d")) or al_equal(__xar_k, sym("str-d")) or al_equal(__xar_k, sym("stur-d")) or al_equal(__xar_k, sym("ldr-s")) or al_equal(__xar_k, sym("ldur-s")) or al_equal(__xar_k, sym("str-s")) or al_equal(__xar_k, sym("stur-s")) or al_equal(__xar_k, sym("ldr-q")) or al_equal(__xar_k, sym("ldur-q")) or al_equal(__xar_k, sym("str-q")) or al_equal(__xar_k, sym("stur-q")) else (al_equal(nth(3, ins), 31) if al_equal(__xar_k, sym("stp-off")) or al_equal(__xar_k, sym("ldp-off")) or al_equal(__xar_k, sym("stp-pre")) or al_equal(__xar_k, sym("ldp-post")) or al_equal(__xar_k, sym("stp-d-off")) or al_equal(__xar_k, sym("ldp-d-off")) or al_equal(__xar_k, sym("stp-q-off")) or al_equal(__xar_k, sym("ldp-q-off")) else ((al_equal(nth(1, ins), 31) or al_equal(nth(2, ins), 31)) if al_equal(__xar_k, sym("mov-rr")) else None)))))(op)):
        return True
    else:
        __xar_case_k = op
        if al_equal(__xar_case_k, sym("movz")) or al_equal(__xar_case_k, sym("movn")) or al_equal(__xar_case_k, sym("movk")) or al_equal(__xar_case_k, sym("add-i")) or al_equal(__xar_case_k, sym("sub-i")) or al_equal(__xar_case_k, sym("add-i12")) or al_equal(__xar_case_k, sym("sub-i12")) or al_equal(__xar_case_k, sym("adds-i")) or al_equal(__xar_case_k, sym("subs-i")) or al_equal(__xar_case_k, sym("adds-i12")) or al_equal(__xar_case_k, sym("subs-i12")) or al_equal(__xar_case_k, sym("cmp-i")) or al_equal(__xar_case_k, sym("cmn-i")) or al_equal(__xar_case_k, sym("cmp-i12")) or al_equal(__xar_case_k, sym("cmn-i12")) or al_equal(__xar_case_k, sym("ubfm")) or al_equal(__xar_case_k, sym("sbfm")) or al_equal(__xar_case_k, sym("and-bm")) or al_equal(__xar_case_k, sym("and-bm0")) or al_equal(__xar_case_k, sym("orr-bm")) or al_equal(__xar_case_k, sym("orr-bm0")) or al_equal(__xar_case_k, sym("eor-bm")) or al_equal(__xar_case_k, sym("eor-bm0")) or al_equal(__xar_case_k, sym("tst-bm")) or al_equal(__xar_case_k, sym("tst-bm0")) or al_equal(__xar_case_k, sym("ror-i32")) or al_equal(__xar_case_k, sym("ror-i64")) or al_equal(__xar_case_k, sym("add-r-lsl")) or al_equal(__xar_case_k, sym("add-r-lsr")) or al_equal(__xar_case_k, sym("add-r-asr")) or al_equal(__xar_case_k, sym("sub-r-lsl")) or al_equal(__xar_case_k, sym("sub-r-lsr")) or al_equal(__xar_case_k, sym("sub-r-asr")) or al_equal(__xar_case_k, sym("and-r-lsl")) or al_equal(__xar_case_k, sym("and-r-lsr")) or al_equal(__xar_case_k, sym("and-r-asr")) or al_equal(__xar_case_k, sym("orr-r-lsl")) or al_equal(__xar_case_k, sym("orr-r-lsr")) or al_equal(__xar_case_k, sym("orr-r-asr")) or al_equal(__xar_case_k, sym("eor-r-lsl")) or al_equal(__xar_case_k, sym("eor-r-lsr")) or al_equal(__xar_case_k, sym("eor-r-asr")) or al_equal(__xar_case_k, sym("cmp-r-lsl")) or al_equal(__xar_case_k, sym("cmp-r-lsr")) or al_equal(__xar_case_k, sym("cmp-r-asr")) or al_equal(__xar_case_k, sym("tst-r-lsl")) or al_equal(__xar_case_k, sym("tst-r-lsr")) or al_equal(__xar_case_k, sym("tst-r-asr")) or al_equal(__xar_case_k, sym("tbz")) or al_equal(__xar_case_k, sym("tbnz")) or al_equal(__xar_case_k, sym("ldr-x")) or al_equal(__xar_case_k, sym("ldur-x")) or al_equal(__xar_case_k, sym("str-x")) or al_equal(__xar_case_k, sym("stur-x")) or al_equal(__xar_case_k, sym("ldr-w")) or al_equal(__xar_case_k, sym("ldur-w")) or al_equal(__xar_case_k, sym("str-w")) or al_equal(__xar_case_k, sym("stur-w")) or al_equal(__xar_case_k, sym("ldr-h")) or al_equal(__xar_case_k, sym("ldur-h")) or al_equal(__xar_case_k, sym("str-h")) or al_equal(__xar_case_k, sym("stur-h")) or al_equal(__xar_case_k, sym("ldr-b")) or al_equal(__xar_case_k, sym("ldur-b")) or al_equal(__xar_case_k, sym("str-b")) or al_equal(__xar_case_k, sym("stur-b")) or al_equal(__xar_case_k, sym("ldrsw-x")) or al_equal(__xar_case_k, sym("ldursw-x")) or al_equal(__xar_case_k, sym("ldrsh-x")) or al_equal(__xar_case_k, sym("ldursh-x")) or al_equal(__xar_case_k, sym("ldrsb-x")) or al_equal(__xar_case_k, sym("ldursb-x")) or al_equal(__xar_case_k, sym("ldr-rx")) or al_equal(__xar_case_k, sym("ldr-rw")) or al_equal(__xar_case_k, sym("ldrsw-rx")) or al_equal(__xar_case_k, sym("ldr-rh")) or al_equal(__xar_case_k, sym("ldrsh-rx")) or al_equal(__xar_case_k, sym("ldr-rb")) or al_equal(__xar_case_k, sym("ldrsb-rx")) or al_equal(__xar_case_k, sym("str-rx")) or al_equal(__xar_case_k, sym("str-rw")) or al_equal(__xar_case_k, sym("str-rh")) or al_equal(__xar_case_k, sym("str-rb")) or al_equal(__xar_case_k, sym("ldr-rd")) or al_equal(__xar_case_k, sym("ldr-rs")) or al_equal(__xar_case_k, sym("ldr-rq")) or al_equal(__xar_case_k, sym("str-rd")) or al_equal(__xar_case_k, sym("str-rs")) or al_equal(__xar_case_k, sym("str-rq")):
            r1 = nth(1, ins)
            r2 = (nth(2, ins) if pairp(tail(tail(ins))) else None)
            r3 = (nth(3, ins) if pairp(tail(tail(tail(ins)))) else None)
            return (
                True
                if ((not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldr-rs")) or al_equal(__xar_k, sym("ldr-rq")) or al_equal(__xar_k, sym("str-rd")) or al_equal(__xar_k, sym("str-rs")) or al_equal(__xar_k, sym("str-rq")) else None))(op))) and
                    (al_equal(r1, 29) or al_equal(r1, 30)))
                else (
                    True
                    if ((not al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("movz")) or al_equal(__xar_k, sym("movn")) or al_equal(__xar_k, sym("movk")) or al_equal(__xar_k, sym("tbz")) or al_equal(__xar_k, sym("tbnz")) or al_equal(__xar_k, sym("cmp-i")) or al_equal(__xar_k, sym("cmn-i")) or al_equal(__xar_k, sym("cmp-i12")) or al_equal(__xar_k, sym("cmn-i12")) else None))(op))) and
                        (al_equal(r2, 29) or al_equal(r2, 30)))
                    else (
                        (al_equal(r3, 29) or al_equal(r3, 30))
                        if al_truthy((lambda __xar_k: (True if al_equal(__xar_k, sym("add-r-lsl")) or al_equal(__xar_k, sym("add-r-lsr")) or al_equal(__xar_k, sym("add-r-asr")) or al_equal(__xar_k, sym("sub-r-lsl")) or al_equal(__xar_k, sym("sub-r-lsr")) or al_equal(__xar_k, sym("sub-r-asr")) or al_equal(__xar_k, sym("and-r-lsl")) or al_equal(__xar_k, sym("and-r-lsr")) or al_equal(__xar_k, sym("and-r-asr")) or al_equal(__xar_k, sym("orr-r-lsl")) or al_equal(__xar_k, sym("orr-r-lsr")) or al_equal(__xar_k, sym("orr-r-asr")) or al_equal(__xar_k, sym("eor-r-lsl")) or al_equal(__xar_k, sym("eor-r-lsr")) or al_equal(__xar_k, sym("eor-r-asr")) or al_equal(__xar_k, sym("ldr-rx")) or al_equal(__xar_k, sym("ldr-rw")) or al_equal(__xar_k, sym("ldrsw-rx")) or al_equal(__xar_k, sym("ldr-rh")) or al_equal(__xar_k, sym("ldrsh-rx")) or al_equal(__xar_k, sym("ldr-rb")) or al_equal(__xar_k, sym("ldrsb-rx")) or al_equal(__xar_k, sym("str-rx")) or al_equal(__xar_k, sym("str-rw")) or al_equal(__xar_k, sym("str-rh")) or al_equal(__xar_k, sym("str-rb")) or al_equal(__xar_k, sym("ldr-rd")) or al_equal(__xar_k, sym("ldr-rs")) or al_equal(__xar_k, sym("ldr-rq")) or al_equal(__xar_k, sym("str-rd")) or al_equal(__xar_k, sym("str-rs")) or al_equal(__xar_k, sym("str-rq")) else None))(op))
                        else None
                    )
                )
            )
        elif al_equal(__xar_case_k, sym("fmov-di")) or al_equal(__xar_case_k, sym("v-movi0")) or al_equal(__xar_case_k, sym("fadd-d")) or al_equal(__xar_case_k, sym("fsub-d")) or al_equal(__xar_case_k, sym("fmul-d")) or al_equal(__xar_case_k, sym("fdiv-d")) or al_equal(__xar_case_k, sym("fsqrt-d")) or al_equal(__xar_case_k, sym("frintm-d")) or al_equal(__xar_case_k, sym("frintp-d")) or al_equal(__xar_case_k, sym("frintz-d")) or al_equal(__xar_case_k, sym("fmadd-d")) or al_equal(__xar_case_k, sym("fmsub-d")) or al_equal(__xar_case_k, sym("fcmp-d")) or al_equal(__xar_case_k, sym("fcsel-d")) or al_equal(__xar_case_k, sym("fmov-dd")) or al_equal(__xar_case_k, sym("fadd-s")) or al_equal(__xar_case_k, sym("fsub-s")) or al_equal(__xar_case_k, sym("fmul-s")) or al_equal(__xar_case_k, sym("fdiv-s")) or al_equal(__xar_case_k, sym("fsqrt-s")) or al_equal(__xar_case_k, sym("fmadd-s")) or al_equal(__xar_case_k, sym("fmsub-s")) or al_equal(__xar_case_k, sym("fcmp-s")) or al_equal(__xar_case_k, sym("fmov-ss")) or al_equal(__xar_case_k, sym("fcvt-ds")) or al_equal(__xar_case_k, sym("fcvt-sd")) or al_equal(__xar_case_k, sym("fcvt-sh")) or al_equal(__xar_case_k, sym("fcvt-hs")):
            return None
        elif al_equal(__xar_case_k, sym("ldr-d")) or al_equal(__xar_case_k, sym("ldur-d")) or al_equal(__xar_case_k, sym("str-d")) or al_equal(__xar_case_k, sym("stur-d")) or al_equal(__xar_case_k, sym("ldr-s")) or al_equal(__xar_case_k, sym("ldur-s")) or al_equal(__xar_case_k, sym("str-s")) or al_equal(__xar_case_k, sym("stur-s")) or al_equal(__xar_case_k, sym("ldr-q")) or al_equal(__xar_case_k, sym("ldur-q")) or al_equal(__xar_case_k, sym("str-q")) or al_equal(__xar_case_k, sym("stur-q")):
            return (al_equal(nth(2, ins), 29) or al_equal(nth(2, ins), 30))
        elif al_equal(__xar_case_k, sym("fmov-dx")) or al_equal(__xar_case_k, sym("fmov-sx")) or al_equal(__xar_case_k, sym("scvtf-dx")):
            return (al_equal(nth(2, ins), 29) or al_equal(nth(2, ins), 30))
        elif al_equal(__xar_case_k, sym("fmov-xd")) or al_equal(__xar_case_k, sym("fmov-xs")) or al_equal(__xar_case_k, sym("fcvtzs-xd")):
            return (al_equal(nth(1, ins), 29) or al_equal(nth(1, ins), 30))
        else:
            return xa_be_a64_peep_args_has_fp_lr_p(tail(ins))

# Scan `xs` for pure zero-call leaf frame elision: exactly one `stp x29,x30; mov x29,sp` prologue (with optional
# empty 16B `sub sp,#16; stur xzr,[x29,#-8]`), matching `ldp x29,x30` epilogue(s), and zero calls or fp/lr/sp uses.
# local
def xa_be_a64_pure_leaf_scan(xs, pro_cnt):
    if (xs is None):
        return al_bool(al_num_eq(pro_cnt, 1))
    else:
        ins = head(xs)
        r1 = tail(xs)
        if (al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]) and
            pairp(r1) and
            al_equal(head(r1), [sym("mov-rr"), 29, 31])):
            if al_num_eq(pro_cnt, 0):
                r2 = tail(r1)
                if (pairp(r2) and
                    al_equal(head(r2), [sym("sub-i"), 31, 31, 16]) and
                    pairp(tail(r2)) and
                    al_equal(head(tail(r2)), [sym("stur-x"), 31, 29, -8])):
                    return xa_be_a64_pure_leaf_scan(tail(tail(r2)), 1)
                else:
                    return xa_be_a64_pure_leaf_scan(r2, 1)
            else:
                return None
        elif (al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(r1) and
            al_equal(head(r1), [sym("ldp-post"), 29, 30, 31, 2])):
            if al_num_eq(pro_cnt, 1):
                return xa_be_a64_pure_leaf_scan(tail(r1), pro_cnt)
            else:
                return None
        elif al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2]):
            if al_num_eq(pro_cnt, 1):
                return xa_be_a64_pure_leaf_scan(r1, pro_cnt)
            else:
                return None
        elif al_truthy(xa_be_a64_peep_leaf_unsafe_p(ins)):
            return None
        else:
            return xa_be_a64_pure_leaf_scan(r1, pro_cnt)

# Strip the validated pure zero-call leaf frame (`stp-pre`/`mov-rr 29 31`/optional empty 16B slot and `ldp-post`).
# local
def xa_be_a64_pure_leaf_strip(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        r1 = tail(xs)
        if (al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2]) and
            pairp(r1) and
            al_equal(head(r1), [sym("mov-rr"), 29, 31])):
            r2 = tail(r1)
            if (pairp(r2) and
                al_equal(head(r2), [sym("sub-i"), 31, 31, 16]) and
                pairp(tail(r2)) and
                al_equal(head(tail(r2)), [sym("stur-x"), 31, 29, -8])):
                return xa_be_a64_pure_leaf_strip(tail(tail(r2)), acc)
            else:
                return xa_be_a64_pure_leaf_strip(r2, acc)
        elif (al_equal(ins, [sym("mov-rr"), 31, 29]) and
            pairp(r1) and
            al_equal(head(r1), [sym("ldp-post"), 29, 30, 31, 2])):
            return xa_be_a64_pure_leaf_strip(tail(r1), acc)
        elif al_equal(ins, [sym("ldp-post"), 29, 30, 31, 2]):
            return xa_be_a64_pure_leaf_strip(r1, acc)
        else:
            return xa_be_a64_pure_leaf_strip(r1, cons(ins, acc))

# Fold `(add-i d s 1)` / `(neg-r d s)` / `(mvn-r d s)` + `(csel dst a b cc)` into one `csinc`/`csneg`/`csinv`
# (caller verifies `d == dst` or `d` is dead after `csel`). Returns the fused instruction or nil.
def xa_be_a64_peep_fold_csel_op(ins, ins1):
    op = head(ins)
    if (not (al_eq(head(ins1), sym("csel")) and (xa_be_a64_cc_code(nth(4, ins1)) < 14))):
        return None
    else:
        cop = (sym("csinc") if (al_eq(op, sym("add-i")) and al_equal(nth(3, ins), 1)) else (sym("csneg") if al_eq(op, sym("neg-r")) else (sym("csinv") if al_eq(op, sym("mvn-r")) else None)))
        if ((cop is None) or (not (nth(1, ins) < 31)) or (not (nth(2, ins) < 31))):
            return None
        else:
            d = nth(1, ins)
            s = nth(2, ins)
            dst = nth(1, ins1)
            a = nth(2, ins1)
            b = nth(3, ins1)
            cc = nth(4, ins1)
            if (al_equal(a, d) and (not al_equal(b, d)) and (b < 31)):
                return [cop, dst, b, s, xa_be_a64_invert_cc(cc)]
            elif (al_equal(b, d) and (not al_equal(a, d)) and (a < 31)):
                return [cop, dst, a, s, cc]
            else:
                return None

# Elide unused `x29`/`x30` prologue/epilogue in pure zero-call `no-tc`+`noguard`+non-counted+non-fp-get leaves;
# returns `ir` unchanged whenever any call, trap, or `x29`/`x30`/`sp` use exists (preserving all user backtraces).
def xa_be_a64_elide_pure_leaf_frame(ir, no_tc_p, noguard_p, counted_p, has_fp):
    if (al_truthy(no_tc_p) and
        al_truthy(noguard_p) and
        (not al_truthy(counted_p)) and
        (not al_truthy(has_fp)) and
        (not al_truthy(xa_be_a64_tier2_in_p(ir))) and
        al_truthy(xa_be_a64_pure_leaf_scan(ir, 0))):
        return xa_be_a64_pure_leaf_strip(ir, None)
    else:
        return ir

# AIR-L fixture for the NHR analysis: a leaf, a self-recursive fn, a caller of the leaf, an `hp` reader and its caller.
def xa_be_a64_nhr_st_src():
    return "(air-module nhr_st (attrs privileged)\n    (func leaf ((a i64)) -> (i64) (attrs (effects) (caps))\n      (block entry ((a i64)) (= (r i64) (l.add a (i 1))) (ret r)))\n    (func rec ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym rec) a)) (ret r)))\n    (func mid ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym leaf) a)) (ret r)))\n    (func hpr ((a i64)) -> (i64) (attrs (effects hp) (caps) noguard)\n      (block entry ((a i64)) (= (h i64) (l.hp.get)) (ret h)))\n    (func up ((a i64)) -> (i64) (attrs (effects trap hp) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym hpr) a)) (ret r))))"

# NHR analysis checks: transitive membership, pruning through an `hp` reader, and the local self-recursion check.
def xa_be_a64_nhr_selftest():
    pr = xa_air_parse_str(xa_be_a64_nhr_st_src())
    funcs = (xa_air_mod_funcs(tail(pr)) if al_truthy(head(pr)) else None)
    m = xa_be_a64_compute_nhr_fns(funcs)
    by_name = xa_be_a64_nhr_st_find(funcs, "rec")
    mid_fn = xa_be_a64_nhr_st_find(funcs, "mid")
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
                                            al_bool((not al_truthy(xa_be_a64_rt_nhr_p("rt_arena_enter")))) and
                                            (
                                                al_bool((not al_truthy(xa_be_a64_rt_nhr_p("rt_w1d_in_nursery")))) and
                                                al_bool((not al_truthy(xa_be_a64_rt_nhr_p("rt_alloc"))))
                                            )
                                        )
                                        if al_truthy(xa_be_a64_rt_nhr_p("rt_b_len"))
                                        else None
                                    )
                                    if (not al_truthy(xa_be_a64_fn_local_nhr_p(mid_fn)))
                                    else None
                                )
                                if al_truthy(xa_be_a64_fn_local_nhr_p(by_name))
                                else None
                            )
                            if (not ("up" in m))
                            else None
                        )
                        if (not ("hpr" in m))
                        else None
                    )
                    if ("mid" in m)
                    else None
                )
                if ("rec" in m)
                else None
            )
            if ("leaf" in m)
            else None
        )
        if (not (m is None))
        else None
    )

# Find the AIR function named `nm` in `funcs` (nil when absent).
def xa_be_a64_nhr_st_find(funcs, nm):
    if (funcs is None):
        return None
    elif al_equal(str(xa_air_fn_name(head(funcs))), nm):
        return head(funcs)
    else:
        return xa_be_a64_nhr_st_find(tail(funcs), nm)

# f64 constant checks: VFP imm8 encodability (incl. the 2^-3..31 range edges) and the exact `fmov-di` encoding.
def xa_be_a64_fconst_selftest():
    return (
        al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(1))), 112)) and
        (
            al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(3))), 8)) and
            (
                al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(-2.5))), 132)) and
                (
                    al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(0.125))), 64)) and
                    (
                        al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(31))), 63)) and
                        (
                            al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(32))), -1)) and
                            (
                                al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(0.0625))), -1)) and
                                (
                                    al_bool(al_num_eq(xa_be_a64_fmov_imm8(0), -1)) and
                                    (
                                        al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64(0.1))), -1)) and
                                        (
                                            al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_f64_to_bits(f64("inf"))), -1)) and
                                            (
                                                al_bool(al_num_eq(xa_be_a64_fmov_imm8(xa_be_a64_u64_to_i64(9223372036854775808)), -1)) and
                                                (
                                                    al_equal(xa_be_a64_inst_word([sym("fmov-di"), 1, 112], 0, None), 510529537) and
                                                    al_equal(xa_be_a64_inst_word([sym("fmov-di"), 31, 132], 0, None), 510693407)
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

# Post-RA peephole checks: self/dead moves, frame reload forwarding (and non-frame refusal), cbz/cbnz fusion only with
# dead flags on both paths, and `cset` sinking that stops at labels and `r` writers.
def xa_be_a64_post_peep_selftest():
    return (
        al_equal(xa_be_a64_peep_post([[sym("mov-rr"), 3, 3], [sym("ret")]]), [[sym("ret")]]) and
        (
            al_equal(xa_be_a64_peep_post([[sym("mov-rr"), 4, 5], [sym("movz"), 4, 1, 0], [sym("ret")]]), [[sym("movz"), 4, 1, 0], [sym("ret")]]) and
            (
                al_equal(xa_be_a64_peep_post([[sym("mov-rr"), 4, 5], [sym("add-i"), 4, 4, 1], [sym("ret")]]), [[sym("add-i"), 4, 5, 1], [sym("ret")]]) and
                (
                    al_equal(xa_be_a64_peep_post([[sym("mov-rr"), 4, 5], [sym("add-i"), 6, 4, 1], [sym("ret")]]), [[sym("mov-rr"), 4, 5], [sym("add-i"), 6, 4, 1], [sym("ret")]]) and
                    (
                        al_equal(xa_be_a64_peep_post([[sym("stur-x"), 5, 29, -24], [sym("ldur-x"), 5, 29, -24], [sym("ret")]]), [[sym("stur-x"), 5, 29, -24], [sym("ret")]]) and
                        (
                            al_equal(xa_be_a64_peep_post([[sym("str-x"), 5, 31, 16], [sym("ldr-x"), 6, 31, 16], [sym("ret")]]), [[sym("str-x"), 5, 31, 16], [sym("mov-rr"), 6, 5], [sym("ret")]]) and
                            (
                                al_equal(xa_be_a64_peep_post([[sym("stur-x"), 5, 0, 8], [sym("ldur-x"), 6, 0, 8], [sym("ret")]]), [[sym("stur-x"), 5, 0, 8], [sym("ldur-x"), 6, 0, 8], [sym("ret")]]) and
                                (
                                    al_equal(xa_be_a64_peep_post([[sym("stur-x"), 5, 29, -8], [sym("ldur-x"), 6, 29, -16], [sym("ret")]]), [[sym("stur-x"), 5, 29, -8], [sym("ldur-x"), 6, 29, -16], [sym("ret")]]) and
                                    (
                                        al_equal(xa_be_a64_peep_post([
                                            [sym("cmp-i"), 3, 0],
                                            [sym("bcond"), "eq", 7],
                                            [sym("movz"), 0, 1, 0],
                                            [sym("ret")],
                                            [sym("lbl"), 7],
                                            [sym("movz"), 0, 2, 0],
                                            [sym("ret")]
                                        ]), [
                                            [sym("cbz"), 3, 7],
                                            [sym("movz"), 0, 1, 0],
                                            [sym("ret")],
                                            [sym("lbl"), 7],
                                            [sym("movz"), 0, 2, 0],
                                            [sym("ret")]
                                        ]) and
                                        (
                                            al_equal(xa_be_a64_peep_post([
                                                [sym("cmp-i"), 3, 0],
                                                [sym("bcond"), "ne", 7],
                                                [sym("ret")],
                                                [sym("lbl"), 7],
                                                [sym("movz"), 0, 2, 0],
                                                [sym("ret")]
                                            ]), [[sym("cbnz"), 3, 7], [sym("ret")], [sym("lbl"), 7], [sym("movz"), 0, 2, 0], [sym("ret")]]) and
                                            (
                                                al_equal(xa_be_a64_peep_post([
                                                    [sym("cmp-i"), 3, 0],
                                                    [sym("bcond"), "eq", 7],
                                                    [sym("ret")],
                                                    [sym("lbl"), 7],
                                                    [sym("cset"), 0, "eq"],
                                                    [sym("ret")]
                                                ]), [
                                                    [sym("cmp-i"), 3, 0],
                                                    [sym("bcond"), "eq", 7],
                                                    [sym("ret")],
                                                    [sym("lbl"), 7],
                                                    [sym("cset"), 0, "eq"],
                                                    [sym("ret")]
                                                ]) and
                                                (
                                                    al_equal(xa_be_a64_peep_post([
                                                        [sym("cmp-i"), 3, 0],
                                                        [sym("bcond"), "ne", 7],
                                                        [sym("cset"), 0, "eq"],
                                                        [sym("ret")],
                                                        [sym("lbl"), 7],
                                                        [sym("ret")]
                                                    ]), [
                                                        [sym("cmp-i"), 3, 0],
                                                        [sym("bcond"), "ne", 7],
                                                        [sym("cset"), 0, "eq"],
                                                        [sym("ret")],
                                                        [sym("lbl"), 7],
                                                        [sym("ret")]
                                                    ]) and
                                                    (
                                                        al_equal(xa_be_a64_peep_post([[sym("cmp-i"), 3, 0], [sym("bcond"), "lt", 7], [sym("ret")], [sym("lbl"), 7], [sym("ret")]]), [[sym("tbnz"), 3, 63, 7], [sym("ret")], [sym("lbl"), 7], [sym("ret")]]) and
                                                        (
                                                            al_equal(xa_be_a64_peep_post([[sym("cmp-i"), 3, 0], [sym("bcond"), "gt", 7], [sym("ret")], [sym("lbl"), 7], [sym("ret")]]), [[sym("cmp-i"), 3, 0], [sym("bcond"), "gt", 7], [sym("ret")], [sym("lbl"), 7], [sym("ret")]]) and
                                                            (
                                                                al_equal(xa_be_a64_peep_post([[sym("sub-i"), 1, 2, 8], [sym("cmp-i"), 1, 0], [sym("cset"), 0, "eq"], [sym("ret")]]), [[sym("subs-i"), 1, 2, 8], [sym("cset"), 0, "eq"], [sym("ret")]]) and
                                                                (
                                                                    al_equal(xa_be_a64_peep_post([[sym("sub-i"), 1, 2, 8], [sym("cmp-i"), 1, 0], [sym("cset"), 0, "lt"], [sym("ret")]]), [[sym("sub-i"), 1, 2, 8], [sym("ubfm"), 0, 1, 63, 63], [sym("ret")]]) and
                                                                    (
                                                                        al_equal(xa_be_a64_peep_post([[sym("sub-i"), 1, 2, 8], [sym("cmp-i"), 1, 0], [sym("csel"), 0, 1, 2, "gt"], [sym("ret")]]), [[sym("sub-i"), 1, 2, 8], [sym("cmp-i"), 1, 0], [sym("csel"), 0, 1, 2, "gt"], [sym("ret")]]) and
                                                                        (
                                                                            al_equal(xa_be_a64_peep_pre([
                                                                                [sym("fcmp-d"), 0, 1],
                                                                                [sym("cset"), 0, "mi"],
                                                                                [sym("adr-ldr-x"), 1, "rt_val_t"],
                                                                                [sym("movz"), 2, 7, 0],
                                                                                [sym("cmp-i"), 0, 0],
                                                                                [sym("csel"), 0, 1, 2, "ne"]
                                                                            ]), [
                                                                                [sym("fcmp-d"), 0, 1],
                                                                                [sym("adr-ldr-x"), 1, "rt_val_t"],
                                                                                [sym("movz"), 2, 7, 0],
                                                                                [sym("cset"), 0, "mi"],
                                                                                [sym("cmp-i"), 0, 0],
                                                                                [sym("csel"), 0, 1, 2, "ne"]
                                                                            ]) and
                                                                            (
                                                                                al_equal(xa_be_a64_peep_pre([[sym("cset"), 0, "mi"], [sym("lbl"), 9], [sym("movz"), 2, 7, 0], [sym("cmp-i"), 0, 0]]), [[sym("cset"), 0, "mi"], [sym("lbl"), 9], [sym("movz"), 2, 7, 0], [sym("cmp-i"), 0, 0]]) and
                                                                                (
                                                                                    al_equal(xa_be_a64_peep_pre([[sym("cset"), 0, "mi"], [sym("movz"), 0, 7, 0], [sym("cmp-i"), 0, 0]]), [[sym("cset"), 0, "mi"], [sym("movz"), 0, 7, 0], [sym("cmp-i"), 0, 0]]) and
                                                                                    (
                                                                                        al_equal(xa_be_a64_peep_pre([
                                                                                            [sym("cset"), 0, "eq"],
                                                                                            [sym("add-i"), 2, 1, 1],
                                                                                            [sym("cmp-i"), 0, 0],
                                                                                            [sym("csel"), 0, 2, 1, "ne"]
                                                                                        ]), [
                                                                                            [sym("add-i"), 2, 1, 1],
                                                                                            [sym("cset"), 0, "eq"],
                                                                                            [sym("cmp-i"), 0, 0],
                                                                                            [sym("csel"), 0, 2, 1, "ne"]
                                                                                        ]) and
                                                                                        (
                                                                                            al_equal(xa_be_a64_peep_pre([[sym("cset"), 0, "eq"], [sym("neg-r"), 2, 1], [sym("cmp-i"), 0, 0], [sym("csel"), 0, 2, 1, "ne"]]), [[sym("neg-r"), 2, 1], [sym("cset"), 0, "eq"], [sym("cmp-i"), 0, 0], [sym("csel"), 0, 2, 1, "ne"]]) and
                                                                                            (
                                                                                                al_equal(xa_be_a64_elide_pure_leaf_frame([
                                                                                                    [sym("lbl"), "f"],
                                                                                                    [sym("stp-pre"), 29, 30, 31, -2],
                                                                                                    [sym("mov-rr"), 29, 31],
                                                                                                    [sym("sub-i"), 31, 31, 16],
                                                                                                    [sym("stur-x"), 31, 29, -8],
                                                                                                    [sym("add-i"), 0, 0, 1],
                                                                                                    [sym("mov-rr"), 31, 29],
                                                                                                    [sym("ldp-post"), 29, 30, 31, 2],
                                                                                                    [sym("ret")]
                                                                                                ], True, True, None, None), [[sym("lbl"), "f"], [sym("add-i"), 0, 0, 1], [sym("ret")]]) and
                                                                                                (
                                                                                                    al_equal(xa_be_a64_elide_pure_leaf_frame([
                                                                                                        [sym("lbl"), "f"],
                                                                                                        [sym("stp-pre"), 29, 30, 31, -2],
                                                                                                        [sym("mov-rr"), 29, 31],
                                                                                                        [sym("bl"), "g"],
                                                                                                        [sym("ldp-post"), 29, 30, 31, 2],
                                                                                                        [sym("ret")]
                                                                                                    ], True, True, None, None), [
                                                                                                        [sym("lbl"), "f"],
                                                                                                        [sym("stp-pre"), 29, 30, 31, -2],
                                                                                                        [sym("mov-rr"), 29, 31],
                                                                                                        [sym("bl"), "g"],
                                                                                                        [sym("ldp-post"), 29, 30, 31, 2],
                                                                                                        [sym("ret")]
                                                                                                    ]) and
                                                                                                    (
                                                                                                        al_equal(xa_be_a64_elide_pure_leaf_frame([
                                                                                                            [sym("lbl"), "f"],
                                                                                                            [sym("stp-pre"), 29, 30, 31, -2],
                                                                                                            [sym("mov-rr"), 29, 31],
                                                                                                            [sym("add-i"), 0, 0, 1],
                                                                                                            [sym("ldp-post"), 29, 30, 31, 2],
                                                                                                            [sym("ret")]
                                                                                                        ], None, True, None, None), [
                                                                                                            [sym("lbl"), "f"],
                                                                                                            [sym("stp-pre"), 29, 30, 31, -2],
                                                                                                            [sym("mov-rr"), 29, 31],
                                                                                                            [sym("add-i"), 0, 0, 1],
                                                                                                            [sym("ldp-post"), 29, 30, 31, 2],
                                                                                                            [sym("ret")]
                                                                                                        ]) and
                                                                                                        (
                                                                                                            al_equal(xa_be_a64_peep_pair_ldst(
                                                                                                                [[sym("ldur-x"), 1, 29, -16], [sym("ldur-x"), 2, 29, -8], [sym("ret")]],
                                                                                                                None
                                                                                                            ), [[sym("ldp-off"), 1, 2, 29, -2], [sym("ret")]]) and
                                                                                                            (
                                                                                                                al_equal(xa_be_a64_peep_pair_ldst([[sym("str-d"), 0, 31, 16], [sym("str-d"), 1, 31, 24], [sym("ret")]], None), [[sym("stp-d-off"), 0, 1, 31, 2], [sym("ret")]]) and
                                                                                                                (
                                                                                                                    al_equal(xa_be_a64_peep_pair_ldst([[sym("ldr-x"), 0, 0, 0], [sym("ldr-x"), 1, 0, 8], [sym("ret")]], None), [[sym("ldr-x"), 0, 0, 0], [sym("ldr-x"), 1, 0, 8], [sym("ret")]]) and
                                                                                                                    (
                                                                                                                        al_equal(xa_be_a64_peep_pair_ldst([[sym("ldr-x"), 1, 0, 0], [sym("ldr-x"), 1, 0, 8], [sym("ret")]], None), [[sym("ldr-x"), 1, 0, 0], [sym("ldr-x"), 1, 0, 8], [sym("ret")]]) and
                                                                                                                        al_equal(xa_be_a64_peep_pair_ldst([[sym("ldr-x"), 1, 0, 512], [sym("ldr-x"), 2, 0, 520], [sym("ret")]], None), [[sym("ldr-x"), 1, 0, 512], [sym("ldr-x"), 2, 0, 520], [sym("ret")]])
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

# Parse one S-expression IR list on demand so selftest fixtures add zero static-quote cells to compiler startup.
# local
def xa_be_a64_parse_ir(s):
    return head(xa_std_parse_lisp(s))

# Scalar codegen peephole checks: signed-width sbfm range fusion, ccmp-i short-circuit fusion (with live-NZCV refusal),
# cold trap deduplication, framed epilogue merging, dead prologue nil-init folding, narrow-load unscaling, copy-prop,
# orr-r tag-0 propagation, and user-fn-only `adr-ldr-x` CSE + `rt_*` startup safety.
def xa_be_a64_scalar_peep_selftest():
    return (
        (
            (
                (
                    (
                        (
                            (
                                (
                                    (
                                        xa_be_a64_scalar_peep_adv_selftest()
                                        if al_truthy((
                                            lambda ir_mul, ir_cse, ir_rt:
                                                (
                                                    (
                                                        (
                                                            xa_be_a64_ir_has_op_p(ir_rt, sym("cmp-i"))
                                                            if al_truthy(xa_be_a64_ir_has_op_p(ir_rt, sym("cbz")))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_cse, [sym("mov-rr"), 1, 0]))
                                                        else None
                                                    )
                                                    if (not al_truthy(xa_be_a64_ir_has_op_p(ir_mul, sym("and-bm"))))
                                                    else None
                                                )
                                        )(xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_m\") (orr-r 3 0 1) (tst-bm 3 0 2) (bcond \"ne\" 9) (sbfm 3 0 3 63) (mul 2 3 1) (and-bm 2 2 61 60) (mov-rr 0 2) (ret) (lbl 9) (brk 0))")), xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_c\") (adr-ldr-x 0 \"rt_val_t\") (adr-ldr-x 1 \"rt_val_t\") (add-r 0 0 1) (ret))")), xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"rt_w2p_intern_t\") (adr-ldr-x 3 \"rt_val_t\") (cbz 3 9) (cmp-i 3 7) (bcond \"ne\" 8) (lbl 9) (movz 0 0 0) (ret) (lbl 8) (mov-rr 0 3) (ret))"))))
                                        else None
                                    )
                                    if al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((mov-rr 19 2) (mov-rr 20 0) (mov-rr 0 20) (mov-rr 2 19) (bl \"g\") (ret))")), xa_be_a64_parse_ir("((mov-rr 19 2) (mov-rr 20 0) (bl \"g\") (ret))"))
                                    else None
                                )
                                if al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((ldursw-x 8 0 131) (ubfm 8 8 61 60) (cmn-i 8 56) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")), xa_be_a64_parse_ir("((ldursw-x 8 0 131) (cmn-i 8 7) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))"))
                                else None
                            )
                            if al_equal(xa_be_a64_peep_pair_ldst(
                                xa_be_a64_parse_ir("((lbl \"xfn_ep\") (stp-off 16 22 29 -6) (mov-rr 19 0) (stur-x 1 29 -48) (cbz 0 20) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret))"),
                                None
                            ), xa_be_a64_parse_ir("((lbl \"xfn_ep\") (stp-off 1 22 29 -6) (mov-rr 19 0) (cbz 0 20) (lbl \".Ltm_xfn_ep_0\") (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (b \".Ltm_xfn_ep_0\"))"))
                            else None
                        )
                        if al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))")), xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 10) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0))"))
                        else None
                    )
                    if al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")), xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))"))
                    else None
                )
                if al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((tst-bm 0 0 2) (bcond \"ne\" 7) (cbz 1 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")), xa_be_a64_parse_ir("((tst-bm 0 0 2) (ccmp-i 1 0 4 \"eq\") (bcond \"eq\" 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))"))
                else None
            )
            if al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")), xa_be_a64_parse_ir("((cmp-i 0 32) (ccmp-i 0 9 4 \"ne\") (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))"))
            else None
        )
        if al_equal(xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_sw\") (orr-bm 16 31 33 32) (cmp-r 0 16) (bcond \"lt\" 9) (orr-bm 16 31 0 30) (cmp-r 0 16) (bcond \"gt\" 9) (ret) (lbl 9) (brk 0))")), xa_be_a64_parse_ir("((lbl \"xfn_sw\") (sbfm 16 0 0 31) (cmp-r 0 16) (bcond \"ne\" 9) (ret) (lbl 9) (brk 0))"))
        else None
    )

# Adversarial regression checks covering jump-table/br CFG refusal, per-site live-x16 hoist safety, raw-mv x1 preservation,
# target-live and-bit refusal, address-taken trap label preservation, stale copy-m swidth refusal, MV stp-off seen-clr, and reload copy-m.
# local
def xa_be_a64_scalar_peep_adv_selftest():
    ir_jtb = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_j\") (cbz 2 20) (movz 1 0 0) (lbl 5) (lbl \"xjtb_3\") (add-i 16 0 16) (ldr-rx 6 16 1 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (ret) (lbl 20) (adr-lbl 16 \"xjtbl_9\") (ldr-rx 16 16 3 1) (br 16))"))
    ir_x16 = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_x16\") (movz 1 0 0) (lbl 5) (add-i 16 0 16) (ldr-rx 2 16 1 3) (ldr-rx 3 16 4 3) (add-i 16 0 16) (ldr-rx 6 16 7 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (add-r 0 2 3) (add-r 0 0 6) (ret))"))
    ir_rmv = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_rmv\") (cmp-r 0 2) (cset 1 \"eq\") (cbz 1 7) (movz 0 1 0) (str-x 31 28 224) (ret) (lbl 7) (movz 0 2 0) (str-x 31 28 224) (ret))"))
    ir_ab = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_ab\") (and-bm 16 3 63 0) (cmp-i 16 0) (bcond \"ne\" 7) (movz 16 5 0) (str-x 16 0 8) (ret) (lbl 7) (str-x 16 0 16) (ret))"))
    ir_dt = xa_be_a64_peep_post(xa_be_a64_parse_ir("((lbl \"xfn_dt\") (adr-lbl 5 8) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 8) (lbl 11) (bl \"rt_prim_oob\") (brk 0) (lbl 12) (movz 0 9 0) (ret))"))
    ir_sw = xa_be_a64_peephole(xa_be_a64_parse_ir("((lbl \"xfn_swm\") (ldr-x 16 0 8) (mov-rr 17 16) (add-i 6 16 1) (movn 16 65535 0) (cmp-r 17 16) (bcond \"lt\" 9) (movz 16 65535 0) (cmp-r 17 16) (bcond \"gt\" 9) (add-r 0 17 6) (ret) (lbl 9) (brk 0))"))
    ir_rl = xa_be_a64_peep_post(xa_be_a64_parse_ir("((mov-rr 5 1) (stur-x 2 29 -24) (ldur-x 5 29 -24) (add-r 0 5 2) (mov-rr 5 1) (ret))"))
    ir_mv = xa_be_a64_peep_dce_retarget(
        xa_be_a64_parse_ir("((lbl \"xfn_mv\") (bl \"xfn_h\") (str-x 31 28 224) (movz 1 336 0) (movz 16 2 0) (ldr-x 17 29 0) (stp-off 16 17 28 27) (ret))"),
        {},
        None
    )
    ir_fp_ldp = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((ldr-x 30 29 8) (str-x 30 29 16) (ldr-x 29 29 0) (ret))"),
        None
    )
    ir_fp_init1 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldr-x 29 29 0) (stur-x 0 29 -32) (ret))"),
        None
    )
    ir_fp_init2 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (str-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
        None
    )
    ir_fp_init3 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldur-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
        None
    )
    ir_fp_init4 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((stp-off 16 16 29 -4) (ldp-off 29 5 29 -2) (stur-x 0 29 -32) (ret))"),
        None
    )
    ir_nil_ref1 = xa_be_a64_peep_post_loop(xa_be_a64_parse_ir("((tbz 0 63 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"), {}, None)
    ir_nil_ref2 = xa_be_a64_peep_post_loop(xa_be_a64_parse_ir("((cmp-i 0 5) (bcond \"ge\" 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"), {}, None)
    ir_c16 = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((lbl \"xfn_c16\") (ldur-x 16 29 -24) (str-x 16 28 216) (ldur-x 16 29 -16) (str-x 16 28 224) (ret))"),
        None
    )
    ir_ov = xa_be_a64_peep_pair_ldst(
        xa_be_a64_parse_ir("((lbl \"xfn_ov\") (movz 16 7 0) (stp-off 16 16 29 -4) (ldur-x 1 29 -28) (stur-x 0 29 -32) (ret))"),
        None
    )
    ir_blr = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (blr 2) (brk 0) (lbl 11) (blr 2) (brk 0))"))
    ir_blx = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"xfn_foo\") (brk 0) (lbl 11) (bl \"xfn_foo\") (brk 0))"))
    ir_ctu = xa_be_a64_peep_dedup_traps(xa_be_a64_parse_ir("((stur-x 2 28 208) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))"))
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
                                                                                                    al_bool((xa_be_a64_peep_fold_csel_op([sym("add-i"), 31, 0, 1], [sym("csel"), 1, 31, 2, "eq"]) is None)) and
                                                                                                    (
                                                                                                        al_bool((xa_be_a64_peep_fold_csel_op([sym("neg-r"), 31, 0], [sym("csel"), 1, 31, 2, "eq"]) is None)) and
                                                                                                        al_bool((xa_be_a64_peep_fold_csel_op([sym("mvn-r"), 31, 0], [sym("csel"), 1, 2, 31, "eq"]) is None))
                                                                                                    )
                                                                                                )
                                                                                                if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_ctu, [sym("lbl"), 11]))
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_blx, [sym("lbl"), 11]))
                                                                                            else None
                                                                                        )
                                                                                        if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_blr, [sym("lbl"), 11]))
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_ov, [sym("stp-off"), 16, 16, 29, -4]))
                                                                                    else None
                                                                                )
                                                                                if (not al_truthy(xa_be_a64_ir_has_op_p(ir_c16, sym("stp-off"))))
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_be_a64_ir_has_op_p(ir_nil_ref2, sym("cmp-i")))
                                                                            else None
                                                                        )
                                                                        if al_truthy(xa_be_a64_ir_has_op_p(ir_nil_ref1, sym("tbnz")))
                                                                        else None
                                                                    )
                                                                    if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_fp_init4, [sym("stp-off"), 16, 16, 29, -4]))
                                                                    else None
                                                                )
                                                                if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_fp_init3, [sym("stp-off"), 16, 16, 29, -4]))
                                                                else None
                                                            )
                                                            if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_fp_init2, [sym("stp-off"), 16, 16, 29, -4]))
                                                            else None
                                                        )
                                                        if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_fp_init1, [sym("stp-off"), 16, 16, 29, -4]))
                                                        else None
                                                    )
                                                    if (not al_truthy(xa_be_a64_ir_has_op_p(ir_fp_ldp, sym("ldp-off"))))
                                                    else None
                                                )
                                                if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_mv, [sym("movz"), 1, 336, 0]))
                                                else None
                                            )
                                            if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_rl, [sym("mov-rr"), 5, 1]))
                                            else None
                                        )
                                        if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_rl, [sym("mov-rr"), 5, 2]))
                                        else None
                                    )
                                    if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_sw, [sym("cmp-r"), 17, 16]))
                                    else None
                                )
                                if (not al_truthy(xa_be_a64_ir_has_exact_op_p(ir_sw, [sym("cmp-r"), 16, 16])))
                                else None
                            )
                            if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_dt, [sym("lbl"), 11]))
                            else None
                        )
                        if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_ab, [sym("and-bm"), 16, 3, 63, 0]))
                        else None
                    )
                    if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_rmv, [sym("cset"), 1, "eq"]))
                    else None
                )
                if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_x16, [sym("ldr-rx"), 3, 16, 4, 3]))
                else None
            )
            if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_x16, [sym("add-i"), 16, 0, 16]))
            else None
        )
        if al_truthy(xa_be_a64_ir_has_exact_op_p(ir_jtb, [sym("add-i"), 16, 0, 16]))
        else None
    )

# Combined P9 AArch64 peephole/NHR/f64-constant selftest returning t, or raising with the failing group's name.
def xa_be_a64_p9_peep_selftest():
    if (not al_truthy(xa_be_a64_fconst_selftest())):
        raise RuntimeError("a64 P9 f64 constant selftest failed")
    elif (not al_truthy(xa_be_a64_post_peep_selftest())):
        raise RuntimeError("a64 P9 post-RA peephole selftest failed")
    elif (not al_truthy(xa_be_a64_scalar_peep_selftest())):
        raise RuntimeError("a64 scalar codegen peephole selftest failed")
    elif (not al_truthy(xa_be_a64_nhr_selftest())):
        raise RuntimeError("a64 P9 NHR selftest failed")
    else:
        return True

# True when 64-bit integer multiply constant `c` lowers to a single ARMv8 ALU/shift instruction (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`).
# local
def xa_be_a64_mul_1insn_imm_p(c):
    if (al_equal(c, 0) or al_equal(c, 1) or al_equal(c, -1)):
        return True
    elif ((c >= 2) and (c <= 576460752303423489)):
        return (
            (al_bool((c <= 576460752303423488)) and al_bool(al_num_eq((c & al_wrap((c - 1))), 0))) or
            (al_bool((c > 2)) and al_bool(al_num_eq((al_wrap((c - 1)) & al_wrap((c - 2))), 0)))
        )
    elif ((c <= -3) and (c >= -576460752303423487)):
        m = al_wrap((1 - c))
        return al_bool(al_num_eq((m & al_wrap((m - 1))), 0))
    else:
        return None

# local
def xa_be_a64_hc_imm_weight(op, idx, c) -> int:
    if ((not numberp(c)) or f64p(c)):
        return 0
    elif (al_equal(op, "l.mul") or al_equal(op, "l.umulh") or al_equal(op, "l.mulh")):
        if (al_equal(op, "l.mul") and al_truthy(xa_be_a64_mul_1insn_imm_p(c))):
            return 0
        elif ((not al_equal(op, "l.mul")) and (not al_num_eq(idx, 1))):
            return 0
        elif ((c < 0) or (c > 65535)):
            return 8
        elif (c > 1):
            return 4
        else:
            return 0
    elif ((al_equal(op, "l.udiv") or al_equal(op, "l.sdiv")) and al_num_eq(idx, 0)):
        if ((c < 0) or (c > 65535)):
            return 6
        else:
            return 0
    elif (al_equal(op, "l.add") or
        al_equal(op, "l.sub") or
        al_equal(op, "l.lt") or
        al_equal(op, "l.le") or
        al_equal(op, "l.gt") or
        al_equal(op, "l.ge") or
        al_equal(op, "l.eq") or
        al_equal(op, "l.ne")):
        if ((c >= 0) and (c <= 4095)):
            return 0
        elif ((c >= -4095) and (c < 0) and (not (al_equal(op, "l.sub") and al_num_eq(idx, 0)))):
            return 0
        elif ((c < 0) or (c > 65535)):
            return 6
        else:
            return 2
    elif (al_equal(op, "l.and") or al_equal(op, "l.or") or al_equal(op, "l.xor")):
        if (al_equal(c, 0) or al_equal(c, -1) or (not (xa_be_a64_encode_bitmask(c) is None))):
            return 0
        elif ((c < 0) or (c > 65535)):
            return 6
        else:
            return 2
    else:
        return 0

# local
def xa_be_a64_hc_add_cnt(c, w: int, cnt_m, ks):
    if (w <= 0):
        return cons(cnt_m, ks)
    else:
        prev = (cnt_m.get(c) if (c in cnt_m) else 0)
        nks = (cons(c, ks) if al_num_eq(prev, 0) else ks)
        return cons(map_put(cnt_m, c, al_wrap((prev + w))), nks)

# local
def xa_be_a64_hc_count_insts(insts: list[Any], i: int, n: int, valtbl, cnt_m, ks):
    if (i >= n):
        return cons(cnt_m, ks)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        i64_ok = (
            pairp(dsts) and
            (
                al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") or
                (
                    al_equal(str(xa_air_v_dst_type(head(dsts))), "b1") and
                    (
                        pairp(args) and
                        (
                            pairp(tail(args)) and
                            (
                                al_equal(str(xa_air_v_op_type(nth(0, args), valtbl)), "i64") and
                                al_equal(str(xa_air_v_op_type(nth(1, args), valtbl)), "i64")
                            )
                        )
                    )
                )
            )
        )
        if ((not al_truthy(i64_ok)) or
            (not pairp(args)) or
            (not pairp(tail(args))) or
            (al_equal(op, "l.add") and al_equal(nth(1, args), [sym("imm-i"), 0]))):
            return xa_be_a64_hc_count_insts(insts, al_wrap((i + 1)), n, valtbl, cnt_m, ks)
        else:
            a0 = nth(0, args)
            a1 = nth(1, args)
            r0 = (
                xa_be_a64_hc_add_cnt(xa_air_v_op_arg1(a0), xa_be_a64_hc_imm_weight(op, 0, xa_air_v_op_arg1(a0)), cnt_m, ks)
                if al_eq(xa_air_v_op_tag(a0), sym("imm-i"))
                else cons(cnt_m, ks)
            )
            r1 = (
                xa_be_a64_hc_add_cnt(xa_air_v_op_arg1(a1), xa_be_a64_hc_imm_weight(op, 1, xa_air_v_op_arg1(a1)), head(r0), tail(r0))
                if al_eq(xa_air_v_op_tag(a1), sym("imm-i"))
                else r0
            )
            return xa_be_a64_hc_count_insts(insts, al_wrap((i + 1)), n, valtbl, head(r1), tail(r1))

# local
def xa_be_a64_hc_count_blks(bids, bm, valtbl, cnt_m, ks):
    if (bids is None):
        return cons(cnt_m, ks)
    else:
        iv = bm.get(head(bids))
        r = xa_be_a64_hc_count_insts(iv, 0, al_len(iv), valtbl, cnt_m, ks)
        return xa_be_a64_hc_count_blks(tail(bids), bm, valtbl, head(r), tail(r))

# local
def xa_be_a64_hc_pick_best(ks, cnt_m, taken, best_k, best_w: int):
    if (ks is None):
        return best_k
    else:
        k = head(ks)
        w = cnt_m.get(k)
        if ((not (k in taken)) and (w > best_w)):
            return xa_be_a64_hc_pick_best(tail(ks), cnt_m, taken, k, w)
        else:
            return xa_be_a64_hc_pick_best(tail(ks), cnt_m, taken, best_k, best_w)

# local
def xa_be_a64_hc_pick_n(ks, cnt_m, valtbl, rem: int, id: int, km, ins_acc):
    if (rem <= 0):
        return [km, reverse(ins_acc), id]
    else:
        bk = xa_be_a64_hc_pick_best(ks, cnt_m, km, None, 3)
        if (bk is None):
            return [km, reverse(ins_acc), id]
        else:
            fr = xa_air_opt_fresh_var("_a64k_", id, valtbl)
            vn = head(fr)
            mi = xa_air_mk_inst([[vn, "i64"]], "l.add", [[sym("imm-i"), bk], [sym("imm-i"), 0]], None, None, None)
            return xa_be_a64_hc_pick_n(ks, cnt_m, valtbl, al_wrap((rem - 1)), tail(fr), map_put(km, bk, vn), cons(mi, ins_acc))

# local
def xa_be_a64_hc_rw_insts(insts: list[Any], i: int, n: int, valtbl, km, acc, chg):
    if (i >= n):
        if al_truthy(chg):
            return xa_air_list_to_vec(reverse(acc))
        else:
            return None
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        dsts = xa_air_inst_dsts(ins)
        i64_ok = (
            pairp(dsts) and
            (
                al_equal(str(xa_air_v_dst_type(head(dsts))), "i64") or
                (
                    al_equal(str(xa_air_v_dst_type(head(dsts))), "b1") and
                    (
                        pairp(args) and
                        (
                            pairp(tail(args)) and
                            (
                                al_equal(str(xa_air_v_op_type(nth(0, args), valtbl)), "i64") and
                                al_equal(str(xa_air_v_op_type(nth(1, args), valtbl)), "i64")
                            )
                        )
                    )
                )
            )
        )
        if ((not al_truthy(i64_ok)) or
            (not pairp(args)) or
            (not pairp(tail(args))) or
            (al_equal(op, "l.add") and al_equal(nth(1, args), [sym("imm-i"), 0]))):
            return xa_be_a64_hc_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, cons(ins, acc), chg)
        else:
            a0 = nth(0, args)
            a1 = nth(1, args)
            h0 = (
                al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
                (
                    al_bool((xa_be_a64_hc_imm_weight(op, 0, xa_air_v_op_arg1(a0)) > 0)) and
                    al_bool((xa_air_v_op_arg1(a0) in km))
                )
            )
            h1 = (
                al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
                (
                    al_bool((xa_be_a64_hc_imm_weight(op, 1, xa_air_v_op_arg1(a1)) > 0)) and
                    al_bool((xa_air_v_op_arg1(a1) in km))
                )
            )
            if (al_truthy(h0) or al_truthy(h1)):
                na0 = ([sym("var"), km.get(xa_air_v_op_arg1(a0))] if al_truthy(h0) else a0)
                na1 = ([sym("var"), km.get(xa_air_v_op_arg1(a1))] if al_truthy(h1) else a1)
                nins = xa_air_mk_inst(
                    dsts,
                    xa_air_inst_op(ins),
                    cons(na0, cons(na1, tail(tail(args)))),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_be_a64_hc_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, cons(nins, acc), True)
            else:
                return xa_be_a64_hc_rw_insts(insts, al_wrap((i + 1)), n, valtbl, km, cons(ins, acc), chg)

# local
def xa_be_a64_hc_rw_blks(bids, bm, valtbl, km):
    if (bids is None):
        return bm
    else:
        b = head(bids)
        iv = bm.get(b)
        nv = xa_be_a64_hc_rw_insts(iv, 0, al_len(iv), valtbl, km, None, None)
        return xa_be_a64_hc_rw_blks(tail(bids), (bm if (nv is None) else map_put(bm, b, nv)), valtbl, km)

# Append hoisted preheader instructions `pins` to `pv`, placing them before a trailing `b1` compare feeding `blk`'s `br`.
# local
def xa_be_a64_hc_append_pre(pv, blk, pins):
    n = al_len(pv)
    tm = xa_air_blk_term(blk)
    br_var = (
        xa_air_v_op_arg1(head(xa_air_term_args(tm)))
        if ((n > 0) and
            (not (tm is None)) and
            al_equal(str(xa_air_term_op(tm)), "br") and
            pairp(xa_air_term_args(tm)) and
            al_eq(xa_air_v_op_tag(head(xa_air_term_args(tm))), sym("var")))
        else None
    )
    last = (None if (br_var is None) else al_vec_ref(pv, al_wrap((n - 1))))
    ldsts = (None if (last is None) else xa_air_inst_dsts(last))
    keep_last = (
        al_bool((not (br_var is None))) and
        (
            pairp(ldsts) and
            (
                al_bool((tail(ldsts) is None)) and
                (al_equal(nth(0, head(ldsts)), br_var) and al_equal(str(nth(1, head(ldsts))), "b1"))
            )
        )
    )
    if al_truthy(keep_last):
        return xa_air_opt_licm_vec_append(pv, 0, al_wrap((n - 1)), xa_append_fast(pins, [last]), None)
    else:
        return xa_air_opt_licm_vec_append(pv, 0, n, pins, None)

# local
def xa_be_a64_hc_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id: int, chg):
    if (hdrs is None):
        return [bm, entry_ins, id, chg]
    else:
        h = head(hdrs)
        li = xa_air_opt_licm_loop_info(h, hm, preds_m, rn, rpo, bm, blocks, blkidx, valtbl)
        bids = nth(1, li)
        pre = nth(2, li)
        if ((pre is None) or (not al_truthy(xa_air_opt_lh_loop_safe_p(bids, bm)))):
            return xa_be_a64_hc_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id, chg)
        else:
            cr = xa_be_a64_hc_count_blks(bids, bm, valtbl, {}, None)
            pr = xa_be_a64_hc_pick_n(tail(cr), head(cr), valtbl, 6, id, {}, None)
            km = nth(0, pr)
            pins = nth(1, pr)
            id1 = nth(2, pr)
            if (pins is None):
                return xa_be_a64_hc_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm, entry_ins, id1, chg)
            else:
                bm1 = xa_be_a64_hc_rw_blks(bids, bm, valtbl, km)
                if al_eq(pre, sym("entry")):
                    return xa_be_a64_hc_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm1, xa_append_fast(entry_ins, pins), id1, True)
                else:
                    pv = bm1.get(pre)
                    npv = xa_be_a64_hc_append_pre(pv, al_vec_ref(blocks, pre), pins)
                    return xa_be_a64_hc_loops(tail(hdrs), hm, preds_m, rn, rpo, blocks, blkidx, valtbl, map_put(bm1, pre, npv), entry_ins, id1, True)

# Hoist up to 6 multi-instruction / >12-bit immediates out of call-free natural loops on AArch64.
def xa_be_a64_hoist_loop_consts(fn):
    blocks = xa_air_fn_blocks(fn)
    nb = (al_len(blocks) if vecp(blocks) else 0)
    blkidx = xa_air_fn_blkidx(fn)
    if ((nb <= 1) or
        (blkidx is None) or
        al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(fn), "isr")) or
        (not al_truthy(xa_air_opt_licm_has_retreat_p(blocks, 0, nb, blkidx))) or
        al_truthy(xa_air_opt_has_handler_p(blocks, 0, nb)) or
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, nb, None), blocks))):
        return fn
    else:
        valtbl = xa_air_fn_valtbl(fn)
        pri = xa_air_opt_blks_pri(blocks, blkidx)
        preds_m = nth(0, pri)
        rpo = nth(1, pri)
        idom = nth(2, pri)
        hm = xa_air_opt_licm_backedges(rpo, blocks, blkidx, idom, {})
        if al_num_eq(al_len(hm), 0):
            return fn
        else:
            rn = xa_air_opt_build_rpo_num(rpo, 0, {})
            bm0 = xa_air_opt_licm_bm_init(blocks, 0, nb, {})
            hdrs = xa_air_opt_licm_headers(rpo, hm, None)
            res = xa_be_a64_hc_loops(hdrs, hm, preds_m, rn, rpo, blocks, blkidx, valtbl, bm0, None, 0, None)
            if (not al_truthy(nth(3, res))):
                return fn
            else:
                blks = xa_air_opt_licm_blks_from_bm(blocks, 0, nb, nth(0, res), None)
                blks2 = (
                    blks
                    if (nth(1, res) is None)
                    else xa_air_opt_licm_entry_pre(blks, nth(1, res), blkidx, valtbl)
                )
                return xa_air_opt_rebuild_fn(fn, xa_air_list_to_vec(blks2))

# Owners of the final IR of a dump compile (`ev-p`): `o0` are the owners of the first list of `irs` (the stripped
# emitted IR), carried through each consecutive pair of `irs` (one post-emission pass's input and output) by
# xa-be-a64-own-step; nil when not `ev-p`.
def xa_be_a64_own_chain(ev_p, o0, irs):
    if (not al_truthy(ev_p)):
        return None
    elif ((irs is None) or (tail(irs) is None)):
        return o0
    else:
        return xa_be_a64_own_chain(ev_p, xa_be_a64_own_step(head(irs), o0, head(tail(irs))), tail(irs))

# Owners of the output `out` of one pass from its input `in` (owners `oin`, all lists): the same list keeps them, else
# each output instruction is matched to the input object it is (xa-be-a64-own-match) and the unmatched runs are
# assigned by xa-be-a64-own-runs.
def xa_be_a64_own_step(in_, oin, out):
    if al_eq(in_, out):
        return oin
    else:
        iv = xa_air_list_to_vec(in_)
        ov = xa_air_list_to_vec(oin)
        xv = xa_air_list_to_vec(out)
        m = xa_air_list_to_vec(xa_be_a64_own_match(xv, 0, al_len(xv), iv, 0, al_len(iv), None))
        return xa_be_a64_own_runs(m, 0, al_len(m), xv, iv, ov, -1, xa_be_a64_own_used(m, 0, al_len(m), {}), None)

# Input index of each output instruction xv[j, n) (input cursor `p`, `ni` input instructions), on `acc` reversed: the
# object `eq` to it ahead of the cursor (128 ahead first, then the rest; the cursor moves past it), else behind the
# cursor (code a pass moved up; the cursor stays), else -1 (a new object).
def xa_be_a64_own_match(xv, j, n, iv, p, ni, acc):
    if (j >= n):
        return reverse(acc)
    else:
        ins = al_at(xv, j)
        w = (al_wrap((p + 128)) if (al_wrap((p + 128)) < ni) else ni)
        q0 = xa_be_a64_ev_find(ins, iv, p, w)
        q1 = (q0 if (q0 >= 0) else xa_be_a64_ev_find(ins, iv, w, ni))
        q = (q1 if (q1 >= 0) else xa_be_a64_ev_find(ins, iv, 0, p))
        return xa_be_a64_own_match(xv, al_wrap((j + 1)), n, iv, (al_wrap((q1 + 1)) if (q1 >= 0) else p), ni, cons(q, acc))

# Set (map) of the input indices m[j, n) matched by some output instruction (kept or moved code).
def xa_be_a64_own_used(m, j, n, acc):
    if (j >= n):
        return acc
    elif (al_at(m, j) >= 0):
        return xa_be_a64_own_used(m, al_wrap((j + 1)), n, map_put(acc, al_at(m, j), True))
    else:
        return xa_be_a64_own_used(m, al_wrap((j + 1)), n, acc)

# Owners of the output instructions m[j, n) (`m[j]`: input index or -1; `xv` / `iv` the output / input instructions,
# `ov` the input owners; `pa` the input index of the last forward match; `used` the matched input indices), on `acc`
# reversed. A run of new objects between forward matches `pa` and `qb` replaced the input instructions D of (pa, qb)
# that no output instruction is (code the pass moved elsewhere is not replaced); xa-be-a64-own-new-run assigns them.
def xa_be_a64_own_runs(m, j, n, xv, iv, ov, pa, used, acc):
    if (j >= n):
        return reverse(acc)
    elif (al_at(m, j) >= 0):
        return xa_be_a64_own_runs(m, al_wrap((j + 1)), n, xv, iv, ov, (al_at(m, j) if (al_at(m, j) > pa) else pa), used, cons(al_at(ov, al_at(m, j)), acc))
    else:
        e = xa_be_a64_own_run_end(m, j, n)
        qb = (xa_be_a64_own_next_fwd(m, e, n, pa, al_len(ov)) if (e < n) else al_len(ov))
        dv = xa_air_list_to_vec(xa_be_a64_own_unused(al_wrap((qb - 1)), pa, used, None))
        nd = al_len(dv)
        one = (xa_be_a64_own_uniq(ov, dv, 0, al_at(ov, al_at(dv, 0))) if (nd > 0) else None)
        return xa_be_a64_own_runs(m, e, n, xv, iv, ov, pa, used, xa_be_a64_own_new_run(xv, j, j, e, iv, ov, dv, (0 if al_num_eq(nd, al_wrap((e - j))) else -1), (
            None
            if ((one is None) or (al_wrap((e - j)) > al_wrap((al_wrap((2 * nd)) + 2))))
            else head(one)
        ), acc, al_bool((al_wrap((e - j)) > al_wrap((al_wrap((2 * nd)) + 2))))))

# Owners of the new instructions xv[j, e) replacing the input instructions `dv`, on `acc`: a label is unowned (fill
# gives it the code after it); a multi-instruction fused branch keeps the hot AIR owner of the branch it replaced in
# `dv` (leaving 1-for-1 shrink-wrap retargets and inserted branches nil); a diamond `csel`/`csinc`/`csinv`/`csneg`
# appended after a kept arm instruction (`dv` empty or deleted join labels only) inherits that arm's hot AIR owner so
# it is not attributed to the join block; else position `i` of a one-for-one rewrite (`i >= 0`) of the same opcode
# takes its input's owner, else D's single owner `one`, else xa-be-a64-own-source (`j0`: the run's first new
# instruction; for a run far longer than the code it replaced, `long-p`, only an instruction of an opcode D holds takes
# an owner).
def xa_be_a64_own_new_run(xv, j0, j, e, iv, ov, dv, i, one, acc, long_p):
    if (j >= e):
        return acc
    else:
        ins = al_at(xv, j)
        po = (head(acc) if pairp(acc) else None)
        return xa_be_a64_own_new_run(xv, j0, al_wrap((j + 1)), e, iv, ov, dv, (al_wrap((i + 1)) if (i >= 0) else i), one, cons(
            (None if al_eq(head(ins), sym("lbl")) else ((
                xa_be_a64_own_br_owner(iv, ov, dv, po)
                if ((not al_truthy(long_p)) and al_num_eq(al_wrap((e - j0)), 1) and (al_len(dv) > 1))
                else None
            ) if al_truthy(xa_be_a64_ev_br_p(ins)) else (None if ((al_wrap((j + 1)) < e) and
                al_truthy(member(head(al_at(xv, al_wrap((j + 1)))), [sym("cmp-i"), sym("cmp-r"), sym("cmn-i"), sym("tst-bm")])) and
                pairp(xa_be_a64_ev_dst_regs(ins)) and
                al_truthy(xa_be_a64_ev_scratch_only_p(xa_be_a64_ev_dst_regs(ins)))) else (po if (al_truthy(member(head(ins), [sym("csel"), sym("csinc"), sym("csinv"), sym("csneg")])) and
                al_truthy(xa_be_a64_own_all_lbls_p(iv, dv, 0)) and
                vecp(po) and
                (not al_truthy(al_at(po, 2))) and
                (al_at(po, 0) >= 0)) else (al_at(ov, al_at(dv, i)) if ((i >= 0) and al_eq(head(al_at(iv, al_at(dv, i))), head(ins))) else (one if (not (one is None)) else (None if al_num_eq(al_len(dv), 0) else (None if (al_truthy(long_p) and (xa_be_a64_own_nth_op(head(ins), iv, dv, 0, 0) < 0)) else al_at(ov, xa_be_a64_own_source(ins, iv, dv, xa_be_a64_own_op_count(xv, j0, j, head(ins), 0))))))))))),
            acc
        ), long_p)

# True when every input instruction in dv[i, ..) is a label (no real instruction was replaced in `(pa, qb)`).
def xa_be_a64_own_all_lbls_p(iv, dv, i):
    if (i >= al_len(dv)):
        return True
    elif (not al_eq(head(al_at(iv, al_at(dv, i))), sym("lbl"))):
        return None
    else:
        return xa_be_a64_own_all_lbls_p(iv, dv, al_wrap((i + 1)))

# Hot AIR owner of the branch in `dv` that a fused or retargeted branch replaced: prefer the last hot branch in `dv`
# sharing the preceding owner `po`'s block, else the unique block's last hot branch in `dv`, else nil.
def xa_be_a64_own_br_owner(iv, ov, dv, po):
    pblk = (al_at(po, 0) if (vecp(po) and (not al_truthy(al_at(po, 2))) and (al_at(po, 0) >= 0)) else -1)
    same = (xa_be_a64_own_last_br_blk(iv, ov, dv, al_len(dv), pblk) if (pblk >= 0) else None)
    if (not (same is None)):
        return same
    else:
        return xa_be_a64_own_uniq_br(iv, ov, dv, 0, al_len(dv), None)

# Last hot AIR-owned branch in dv[0, e) whose block id equals `blk`, or nil.
def xa_be_a64_own_last_br_blk(iv, ov, dv, e, blk):
    if (e <= 0):
        return None
    else:
        k = al_at(dv, al_wrap((e - 1)))
        o = al_at(ov, k)
        if (al_truthy(xa_be_a64_ev_br_p(al_at(iv, k))) and
            vecp(o) and
            (not al_truthy(al_at(o, 2))) and
            al_num_eq(al_at(o, 0), blk)):
            return o
        else:
            return xa_be_a64_own_last_br_blk(iv, ov, dv, al_wrap((e - 1)), blk)

# Last hot AIR-owned branch in dv[i, n) when every hot AIR-owned branch in `dv` shares one block (`best`), else nil.
def xa_be_a64_own_uniq_br(iv, ov, dv, i, n, best):
    if (i >= n):
        return best
    else:
        k = al_at(dv, i)
        o = al_at(ov, k)
        if (al_truthy(xa_be_a64_ev_br_p(al_at(iv, k))) and
            vecp(o) and
            (not al_truthy(al_at(o, 2))) and
            (al_at(o, 0) >= 0)):
            if ((best is None) or al_num_eq(al_at(o, 0), al_at(best, 0))):
                return xa_be_a64_own_uniq_br(iv, ov, dv, al_wrap((i + 1)), n, o)
            else:
                return None
        else:
            return xa_be_a64_own_uniq_br(iv, ov, dv, al_wrap((i + 1)), n, best)

# True when every register name of `rs` is the scratch `x16` or `x17`.
def xa_be_a64_ev_scratch_only_p(rs):
    if (rs is None):
        return True
    elif al_truthy(member(head(rs), ["x16", "x17"])):
        return xa_be_a64_ev_scratch_only_p(tail(rs))
    else:
        return None

# Number of the instructions of xv[j, e) with opcode `op`, plus `k`.
def xa_be_a64_own_op_count(xv, j, e, op, k):
    if (j >= e):
        return k
    elif al_eq(head(al_at(xv, j)), op):
        return xa_be_a64_own_op_count(xv, al_wrap((j + 1)), e, op, al_wrap((k + 1)))
    else:
        return xa_be_a64_own_op_count(xv, al_wrap((j + 1)), e, op, k)

# Input indices of (lo, i] that no output instruction matched (`used`), ascending, on `acc`.
def xa_be_a64_own_unused(i, lo, used, acc):
    if (i <= lo):
        return acc
    elif (i in used):
        return xa_be_a64_own_unused(al_wrap((i - 1)), lo, used, acc)
    else:
        return xa_be_a64_own_unused(al_wrap((i - 1)), lo, used, cons(i, acc))

# Input index among the non-empty `dv` of the instruction a new instruction `ins` was rewritten from: for a register
# move, the last writing its destination (a move a pass adds restores a register whose value the replaced code
# computed, such as a shrink-wrap restore of a renamed prefix temporary); else the last of the same opcode writing the
# same register (a forwarded reload); else the `nth`
# instruction of the same opcode (`nth`: the earlier new instructions of that opcode in the run; several fused
# computations keep their order), else the last of the same opcode (a fused computation keeps the opcode of the
# instruction computing its value; the moves around it are glue), else the last writing `ins`'s first destination
# register (a pair load of two loads, a fused move), else the first.
def xa_be_a64_own_source(ins, iv, dv, nth):
    ds = xa_be_a64_ev_dst_regs(ins)
    kw = (-1 if (ds is None) else xa_be_a64_own_last_writes(head(ds), iv, dv, al_len(dv)))
    km0 = (xa_be_a64_own_same_tail(ins, iv, dv, al_len(dv)) if pairp(tail(tail(ins))) else -1)
    km = (km0 if (km0 >= 0) else (xa_be_a64_own_same_imm(ins, iv, dv, al_len(dv)) if (pairp(tail(tail(tail(ins)))) and
        al_truthy(member(
            head(ins),
            [
                sym("add-i"),
                sym("sub-i"),
                sym("adds-i"),
                sym("subs-i"),
                sym("add-i12"),
                sym("sub-i12"),
                sym("ldur-x"),
                sym("ldr-x"),
                sym("ldur-w"),
                sym("ldr-w"),
                sym("ldur-d"),
                sym("ldr-d"),
                sym("ubfm"),
                sym("sbfm"),
                sym("and-bm"),
                sym("orr-bm"),
                sym("eor-bm"),
                sym("tst-bm")
            ]
        ))) else -1))
    k0 = xa_be_a64_own_nth_op(head(ins), iv, dv, 0, nth)
    k = (k0 if (k0 >= 0) else xa_be_a64_own_last_op(head(ins), iv, dv, al_len(dv)))
    if (al_truthy(member(head(ins), [sym("mov-rr"), sym("fmov-dd")])) and (kw >= 0)):
        return kw
    elif ((kw >= 0) and al_equal(al_at(iv, kw), ins)):
        return kw
    elif (km0 >= 0):
        return km0
    elif ((kw >= 0) and al_eq(head(al_at(iv, kw)), head(ins))):
        return kw
    elif (km >= 0):
        return km
    elif (k >= 0):
        return k
    elif (kw >= 0):
        return kw
    else:
        return al_at(dv, 0)

# Input index of the last of dv[0, e) with the same opcode and identical operands after operand 0 as `ins`, or -1.
def xa_be_a64_own_same_tail(ins, iv, dv, e):
    if (e <= 0):
        return -1
    else:
        prev = al_at(iv, al_at(dv, al_wrap((e - 1))))
        if (al_eq(head(prev), head(ins)) and al_equal(tail(tail(prev)), tail(tail(ins)))):
            return al_at(dv, al_wrap((e - 1)))
        else:
            return xa_be_a64_own_same_tail(ins, iv, dv, al_wrap((e - 1)))

# Input index of the last of dv[0, e) with the same opcode and identical immediate tail after dst/src as `ins`, or -1.
def xa_be_a64_own_same_imm(ins, iv, dv, e):
    if (e <= 0):
        return -1
    else:
        prev = al_at(iv, al_at(dv, al_wrap((e - 1))))
        if (al_eq(head(prev), head(ins)) and
            pairp(tail(tail(tail(prev)))) and
            al_equal(tail(tail(tail(prev))), tail(tail(tail(ins))))):
            return al_at(dv, al_wrap((e - 1)))
        else:
            return xa_be_a64_own_same_imm(ins, iv, dv, al_wrap((e - 1)))

# Input index of the `k`-th (from 0) of dv[i, ..) with opcode `op`, or -1.
def xa_be_a64_own_nth_op(op, iv, dv, i, k):
    if (i >= al_len(dv)):
        return -1
    elif (not al_eq(head(al_at(iv, al_at(dv, i))), op)):
        return xa_be_a64_own_nth_op(op, iv, dv, al_wrap((i + 1)), k)
    elif al_num_eq(k, 0):
        return al_at(dv, i)
    else:
        return xa_be_a64_own_nth_op(op, iv, dv, al_wrap((i + 1)), al_wrap((k - 1)))

# Input index of the last of dv[0, e) with opcode `op`, or -1.
def xa_be_a64_own_last_op(op, iv, dv, e):
    if (e <= 0):
        return -1
    elif al_eq(head(al_at(iv, al_at(dv, al_wrap((e - 1))))), op):
        return al_at(dv, al_wrap((e - 1)))
    else:
        return xa_be_a64_own_last_op(op, iv, dv, al_wrap((e - 1)))

# Input index of the last of dv[0, e) writing register `r`, or -1.
def xa_be_a64_own_last_writes(r, iv, dv, e):
    if (e <= 0):
        return -1
    elif al_truthy(xa_be_a64_ev_writes_p(al_at(iv, al_at(dv, al_wrap((e - 1)))), r)):
        return al_at(dv, al_wrap((e - 1)))
    else:
        return xa_be_a64_own_last_writes(r, iv, dv, al_wrap((e - 1)))

# End of the run of -1 entries of m starting at j (below n).
def xa_be_a64_own_run_end(m, j, n):
    if ((j >= n) or (al_at(m, j) >= 0)):
        return j
    else:
        return xa_be_a64_own_run_end(m, al_wrap((j + 1)), n)

# Input index of the first forward match (greater than `pa`) of m[j, n), else `ni`.
def xa_be_a64_own_next_fwd(m, j, n, pa, ni):
    if (j >= n):
        return ni
    elif (al_at(m, j) > pa):
        return al_at(m, j)
    else:
        return xa_be_a64_own_next_fwd(m, al_wrap((j + 1)), n, pa, ni)

# `(list o)` when the owner of every input index dv[i, ..) is `equal` to `o`, else nil.
def xa_be_a64_own_uniq(ov, dv, i, o):
    if (i >= al_len(dv)):
        return [o]
    elif al_equal(al_at(ov, al_at(dv, i)), o):
        return xa_be_a64_own_uniq(ov, dv, al_wrap((i + 1)), o)
    else:
        return None

# `(clean . owners)` of a marked emitted IR list: the instructions without markers and, in parallel, the owner of each:
# `pro` before the first marker, else `(vec blk idx cold-p)` (`blk = -1`: the prologue's cold tail code).
def xa_be_a64_ev_split(ir, blk, idx, cold_p, seen, clean, owners):
    if (ir is None):
        return cons(reverse(clean), reverse(owners))
    else:
        ins = head(ir)
        if (not al_eq(head(ins), sym("air-mark"))):
            return xa_be_a64_ev_split(tail(ir), blk, idx, cold_p, seen, cons(ins, clean), cons(([blk, idx, cold_p] if al_truthy(seen) else sym("pro")), owners))
        elif al_eq(nth(1, ins), sym("cold")):
            return xa_be_a64_ev_split(tail(ir), -1, -1, True, True, clean, owners)
        elif (nth(1, ins) < 0):
            return xa_be_a64_ev_split(tail(ir), al_wrap((-1 - nth(1, ins))), 0, cold_p, True, clean, owners)
        else:
            return xa_be_a64_ev_split(tail(ir), blk, nth(1, ins), cold_p, True, clean, owners)

# The emit result `em` (`(ir . cmod)`) with its evidence markers stripped when `ev-p`.
def xa_be_a64_ev_strip_em(ev_p, em):
    if al_truthy(ev_p):
        return cons(head(xa_be_a64_ev_split(head(em), -1, -1, None, None, None, None)), tail(em))
    else:
        return em

# Compile payload `(ir cmod meta)`, extended for a dump compile (`ev-p`) with the bound evidence text of
# xa-be-a64-csp-bind-ev and the compiled AIR-L function (`(at bind 0)`).
def xa_be_a64_ev_payload(ev_p, ir_list, cmod, meta, bind):
    if al_truthy(ev_p):
        return [ir_list, cmod, meta, xa_be_a64_csp_bind_ev(ir_list, bind, xa_cmod_xcmdata(cmod)), al_at(bind, 0)]
    else:
        return [ir_list, cmod, meta]

# Index in ev[lo, hi) of the object `eq` to `ins`, or -1.
def xa_be_a64_ev_find(ins, ev, lo, hi):
    if (lo >= hi):
        return -1
    elif al_eq(al_at(ev, lo), ins):
        return lo
    else:
        return xa_be_a64_ev_find(ins, ev, al_wrap((lo + 1)), hi)

# True for an AArch64 MIR op whose operands are all registers and should not be matched by shrink-wrap prefix alignment.
def xa_be_a64_ev_reg_op_p(op):
    return member(
        op,
        [
            sym("mov-rr"),
            sym("cmp-r"),
            sym("cmn-r"),
            sym("tst-r"),
            sym("smulh"),
            sym("umulh"),
            sym("sdiv"),
            sym("udiv"),
            sym("madd"),
            sym("msub"),
            sym("lslv"),
            sym("lsrv"),
            sym("asrv"),
            sym("rorv"),
            sym("fmov-dd"),
            sym("fmov-xd"),
            sym("fmov-dx"),
            sym("fadd-d"),
            sym("fsub-d"),
            sym("fmul-d"),
            sym("fdiv-d"),
            sym("fcmp-d")
        ]
    )

# Owners `os` (a list over the final instructions `v`) with a shrink-wrapped prefix re-aligned: the code a pass moved
# ahead of the frame push (between the stack check and the first `stp x29, x30, [sp, #-16]!`) is a register-renamed copy
# of the start of the body, so each of its instructions takes the owner of the next emitted body instruction like it
# (xa-be-a64-ev-same-op, from the first AIR-owned emitted instruction, 8 ahead at most; register moves, branches and
# labels, which a pass may create or retarget, are left to the fill), unmatched ones nil.
def xa_be_a64_ev_sw_prefix(v, os, ev, evo):
    pp = xa_be_a64_ev_push_at(v, 0, al_len(v))
    b0 = xa_be_a64_ev_first_owned(evo, 0, al_len(evo))
    if ((pp <= 4) or (b0 < 0) or al_truthy(xa_be_a64_ev_exit_in_p(v, 4, pp))):
        return os
    else:
        return xa_be_a64_ev_sw_loop(v, os, ev, evo, 0, pp, b0, None)

# True when v[i, e) holds a return, trap or call (then the first frame push is no shrink-wrapped prologue but a cold
# bridge after a frameless body).
def xa_be_a64_ev_exit_in_p(v, i, e):
    if (i >= e):
        return None
    elif al_truthy(member(head(al_at(v, i)), [sym("ret"), sym("brk"), sym("bl"), sym("blr")])):
        return True
    else:
        return xa_be_a64_ev_exit_in_p(v, al_wrap((i + 1)), e)

# Index of the first frame push `(stp-pre 29 30 31 -2)` of v[i, n), or -1.
def xa_be_a64_ev_push_at(v, i, n):
    if (i >= n):
        return -1
    elif al_equal(al_at(v, i), [sym("stp-pre"), 29, 30, 31, -2]):
        return i
    else:
        return xa_be_a64_ev_push_at(v, al_wrap((i + 1)), n)

# Index of the first AIR-owned entry of evo[i, n), or -1.
def xa_be_a64_ev_first_owned(evo, i, n):
    if (i >= n):
        return -1
    elif vecp(al_at(evo, i)):
        return i
    else:
        return xa_be_a64_ev_first_owned(evo, al_wrap((i + 1)), n)

# Loop of xa-be-a64-ev-sw-prefix over the owners `os` from final index `j` (prefix end `pp`, emitted cursor `c`).
def xa_be_a64_ev_sw_loop(v, os, ev, evo, j, pp, c, acc):
    if (os is None):
        return reverse(acc)
    elif ((j < 4) or
        (j >= pp) or
        vecp(head(os)) or
        al_truthy(xa_be_a64_ev_br_p(al_at(v, j))) or
        al_eq(head(al_at(v, j)), sym("lbl"))):
        return xa_be_a64_ev_sw_loop(v, tail(os), ev, evo, al_wrap((j + 1)), pp, c, cons(head(os), acc))
    else:
        hi = (al_wrap((c + 12)) if (al_wrap((c + 12)) < al_len(ev)) else al_len(ev))
        k = (
            -1
            if al_truthy(xa_be_a64_ev_reg_op_p(head(al_at(v, j))))
            else xa_be_a64_ev_same_op(al_at(v, j), ev, evo, c, hi)
        )
        if (k < 0):
            return xa_be_a64_ev_sw_loop(v, tail(os), ev, evo, al_wrap((j + 1)), pp, c, cons(head(os), acc))
        else:
            return xa_be_a64_ev_sw_loop(v, tail(os), ev, evo, al_wrap((j + 1)), pp, al_wrap((k + 1)), cons(al_at(evo, k), acc))

# Index of the first AIR-owned emitted instruction of ev[lo, hi) matching `ins` (exact operands after the first, or
# for immediate-bearing ops, identical immediate tail after dst/src so shrink-wrap register renames match in order), or -1.
def xa_be_a64_ev_same_op(ins, ev, evo, lo, hi):
    if (lo >= hi):
        return -1
    elif (vecp(al_at(evo, lo)) and
        al_eq(head(al_at(ev, lo)), head(ins)) and
        al_num_eq(xa_list_len(al_at(ev, lo)), xa_list_len(ins)) and
        ((xa_list_len(ins) < 3) or
            al_equal(tail(tail(al_at(ev, lo))), tail(tail(ins))) or
            (al_num_eq(xa_list_len(ins), 4) and
                al_truthy(member(
                    head(ins),
                    [
                        sym("add-r"),
                        sym("sub-r"),
                        sym("adds-r"),
                        sym("subs-r"),
                        sym("mul"),
                        sym("and-r"),
                        sym("orr-r"),
                        sym("eor-r")
                    ]
                ))) or
            ((xa_list_len(ins) >= 4) and
                al_truthy(member(
                    head(ins),
                    [
                        sym("add-i"),
                        sym("sub-i"),
                        sym("adds-i"),
                        sym("subs-i"),
                        sym("ldur-x"),
                        sym("ldr-x"),
                        sym("ldur-w"),
                        sym("ldr-w"),
                        sym("ldur-d"),
                        sym("ldr-d"),
                        sym("ubfm"),
                        sym("sbfm"),
                        sym("and-bm"),
                        sym("orr-bm"),
                        sym("eor-bm"),
                        sym("tst-bm")
                    ]
                )) and
                al_equal(tail(tail(tail(al_at(ev, lo)))), tail(tail(tail(ins))))))):
        return lo
    else:
        return xa_be_a64_ev_same_op(ins, ev, evo, al_wrap((lo + 1)), hi)

# Order key of an owner (`pos` maps a block id to its emitted position): 0 for the prologue, hot owners by (block
# position, index), every cold owner after every hot one and a duplicate copy `K` keyed apart from them.
def xa_be_a64_ev_key(o, pos):
    if (not vecp(o)):
        return 0
    elif (al_truthy(xa_be_a64_ev_dup_p(o)) and al_num_eq(al_at(o, 3), 0)):
        return 3
    elif al_truthy(xa_be_a64_ev_dup_p(o)):
        return al_wrap((al_wrap((al_at(o, 3) * 2199023255552)) + xa_be_a64_ev_hot_key(o, pos)))
    elif (al_at(o, 0) < 0):
        return 1099511627776
    else:
        return al_wrap(((1099511627776 if al_truthy(al_at(o, 2)) else 0) + al_wrap((al_wrap((al_wrap((xa_be_a64_ev_pos_of(pos, al_at(o, 0)) + 1)) * 65536)) + al_wrap((al_at(o, 1) + 1))))))

# Hot order key of the position of owner `o` (xa-be-a64-ev-key of its main owner).
def xa_be_a64_ev_hot_key(o, pos):
    return al_wrap((al_wrap((al_wrap((xa_be_a64_ev_pos_of(pos, al_at(o, 0)) + 1)) * 65536)) + al_wrap((al_at(o, 1) + 1))))

# Emitted position of block `bid` in the position map `pos` (0 when absent).
def xa_be_a64_ev_pos_of(pos, bid):
    p = pos.get(bid)
    if (p is None):
        return 0
    else:
        return p

# Backward fill of unmatched owners over the reversed owners `rv` and instructions `ri`: each nil takes the owner of
# the next matched instruction (`nx`), unless a label or unconditional terminator sits between them or the unmatched
# instruction is a branch (pass glue ending a block, or a branch a pass retargeted, belongs to the code before it), in
# which case it is left nil for xa-be-a64-ev-fill-fwd. `nl`: a label or terminator boundary was passed.
def xa_be_a64_ev_fill(rv, ri, nx, nl, acc):
    if (rv is None):
        return acc
    else:
        m = head(rv)
        op = head(head(ri))
        term_p = member(op, [sym("ret"), sym("brk"), sym("b"), sym("b-far"), sym("br")])
        o = (m if (not (m is None)) else (None if (al_truthy(nl) or al_truthy(term_p) or al_truthy(xa_be_a64_ev_br_p(head(ri)))) else nx))
        nl1 = (
            (nl if al_truthy(nl) else (True if al_eq(op, sym("lbl")) else term_p))
            if (m is None)
            else al_eq(op, sym("lbl"))
        )
        return xa_be_a64_ev_fill(tail(rv), tail(ri), (nx if (m is None) else m), nl1, cons(o, acc))

# True for a branch or return instruction (it ends the code of its owner).
def xa_be_a64_ev_br_p(ins):
    return member(
        head(ins),
        [
            sym("b"),
            sym("b-far"),
            sym("bcond"),
            sym("bcond-far"),
            sym("cbz"),
            sym("cbz-far"),
            sym("cbnz"),
            sym("cbnz-far"),
            sym("tbz"),
            sym("tbz-far"),
            sym("tbnz"),
            sym("tbnz-far"),
            sym("ret"),
            sym("br")
        ]
    )

# Owners `os` of the final instructions `ir` where a cold run that does not begin with a label continues the previous
# owner (`pv`): out-of-line code a pass placed right after its hot block belongs to that block's range, on `acc`.
def xa_be_a64_ev_cold_lbl(ir, os, pv, acc):
    if ((ir is None) or (os is None)):
        return reverse(acc)
    else:
        o = head(os)
        cont = (
            (
                (
                    al_bool((not al_equal(o, pv))) and
                    (al_bool((not al_eq(head(head(ir)), sym("lbl")))) and vecp(pv))
                )
                if al_truthy(al_at(o, 2))
                else None
            )
            if vecp(o)
            else None
        )
        o1 = (pv if al_truthy(cont) else o)
        return xa_be_a64_ev_cold_lbl(tail(ir), tail(os), o1, cons(o1, acc))

# True when an unmatched stub body starting at `ir`/`os` ends in a call-free `ret` (a shrink-wrap early exit stub).
# local
def xa_be_a64_ev_stub_ret_p(ir, os):
    if ((ir is None) or (os is None) or (not (head(os) is None))):
        return None
    elif al_eq(head(head(ir)), sym("lbl")):
        return None
    elif al_truthy(member(head(head(ir)), [sym("bl"), sym("blr")])):
        return None
    elif al_eq(head(head(ir)), sym("ret")):
        return True
    elif al_truthy(member(head(head(ir)), [sym("brk"), sym("b"), sym("b-far"), sym("br")])):
        return None
    else:
        return xa_be_a64_ev_stub_ret_p(tail(ir), tail(os))

# Owners `os` of the final instructions `ir` where code a pass rebuilt in the cold tail (an unmatched label after the
# cold tail began, up to the next matched instruction) is the cold range of the hot owner of the branch targeting its
# label (`bo`, xa-be-a64-ev-br-owners), else a stub of the prologue's cold owner `(vec -1 -1 t)` (such as the
# shrink-wrap exit stubs); `cold-p`: the cold tail began, `stub`: the current stub owner, on `acc`.
def xa_be_a64_ev_stubs(ir, os, cold_p, stub, acc, bo):
    if ((ir is None) or (os is None)):
        return reverse(acc)
    else:
        o = head(os)
        lbl_p = al_eq(head(head(ir)), sym("lbl"))
        c1 = (cold_p if al_truthy(cold_p) else (al_at(o, 2) if vecp(o) else None))
        bw = (bo.get(nth(1, head(ir))) if al_truthy(lbl_p) else None)
        s1 = (None if (not (o is None)) else ((
            [al_at(bw, 0), al_at(bw, 1), True]
            if (vecp(bw) and
                (not al_truthy(al_at(bw, 2))) and
                (al_at(bw, 0) >= 0) and
                (not al_truthy(xa_be_a64_ev_stub_ret_p(tail(ir), tail(os)))))
            else [-1, -1, True]
        ) if (al_truthy(c1) and al_truthy(lbl_p)) else stub))
        return xa_be_a64_ev_stubs(tail(ir), tail(os), c1, s1, cons((s1 if (vecp(s1) and (o is None)) else o), acc), bo)

# Map `label -> owner` of the first branch with an AIR owner targeting each label of the final instructions `ir`.
def xa_be_a64_ev_br_owners(ir, os, m):
    if ((ir is None) or (os is None)):
        return m
    else:
        ins = head(ir)
        op = head(ins)
        tg = (nth(1, ins) if (al_eq(op, sym("b")) or al_eq(op, sym("b-far"))) else (nth(2, ins) if (al_eq(op, sym("bcond")) or
            al_eq(op, sym("bcond-far")) or
            al_eq(op, sym("cbz")) or
            al_eq(op, sym("cbnz")) or
            al_eq(op, sym("cbz-far")) or
            al_eq(op, sym("cbnz-far"))) else (nth(3, ins) if (al_eq(op, sym("tbz")) or
            al_eq(op, sym("tbnz")) or
            al_eq(op, sym("tbz-far")) or
            al_eq(op, sym("tbnz-far"))) else None)))
        return xa_be_a64_ev_br_owners(tail(ir), tail(os), (
            map_put(m, tg, head(os))
            if ((not (tg is None)) and vecp(head(os)) and (m.get(tg) is None))
            else m
        ))

# Owner vector `ov` with every machine call that no AIR call of its owner matches moved to the nearest earlier AIR call
# of the same block it matches, or (when a stray block stole the run after a previous block's label) to the nearest
# matching AIR call at or after the immediately preceding run's owner, from index `j`.
def xa_be_a64_ev_call_own(v, ov, afn, fn_lbl_map, j, n):
    if (j >= n):
        return ov
    else:
        m = al_at(v, j)
        o = al_at(ov, j)
        ok = (
            True
            if (not (al_eq(head(m), sym("bl")) or al_eq(head(m), sym("blr"))))
            else (
                True
                if (not vecp(o))
                else al_or(
                    al_at(o, 2),
                    lambda: (
                        True
                        if (al_at(o, 0) < 0)
                        else xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1)), m, None, fn_lbl_map)
                    )
                )
            )
        )
        i2 = (
            -1
            if al_truthy(ok)
            else xa_be_a64_ev_prev_call(afn, al_at(o, 0), al_wrap((al_at(o, 1) - 1)), m, fn_lbl_map)
        )
        rs = (xa_be_a64_ev_run_start(ov, j, o) if (i2 >= 0) else -1)
        i2_ok = (
            (
                True
                if (rs <= 0)
                else (
                    lambda po:
                        al_bool((not (vecp(po) and
                            (not al_truthy(al_at(po, 2))) and
                            al_num_eq(al_at(po, 0), al_at(o, 0)) and
                            (al_at(po, 1) > i2))))
                )(al_at(ov, al_wrap((rs - 1))))
            )
            if (i2 >= 0)
            else None
        )
        pb = (
            None
            if (al_truthy(ok) or al_truthy(i2_ok))
            else xa_be_a64_ev_prev_blk_call(ov, j, o, afn, m, fn_lbl_map)
        )
        ov1 = (ov if al_truthy(ok) else (xa_be_a64_ev_reown(ov, j, o, [al_at(o, 0), i2, None]) if al_truthy(i2_ok) else (xa_be_a64_ev_reown_stubs(v, xa_be_a64_ev_reown_range(ov, head(pb), j, tail(pb)), head(pb), j, tail(pb), n) if pairp(pb) else ov)))
        return xa_be_a64_ev_call_own(v, ov1, afn, fn_lbl_map, al_wrap((j + 1)), n)

# If the run of `o` containing user or `rt_b_*` call `m` at `j` follows (within up to 2 preceding hot runs) a hot owner
# `po` whose block has a matching AIR call at or after `(at po 1)`, return `(rs2 . (vec bid idx nil))` so re-owning
# `[rs2 .. j]` keeps the block contiguous; else nil.
def xa_be_a64_ev_prev_blk_call(ov, j, o, afn, m, fn_lbl_map):
    if (al_eq(head(m), sym("bl")) and
        stringp(nth(1, m)) and
        ((not al_truthy(string_eq_at(nth(1, m), 0, "rt_"))) or
            al_truthy(string_eq_at(nth(1, m), 0, "rt_b_")))):
        return xa_be_a64_ev_prev_blk_call_k(ov, xa_be_a64_ev_run_start(ov, j, o), afn, m, fn_lbl_map, 3)
    else:
        return None

# Walk back up to `k` preceding runs from `rs` looking for a hot owner whose block has a matching AIR call.
def xa_be_a64_ev_prev_blk_call_k(ov, rs, afn, m, fn_lbl_map, k):
    if ((rs <= 0) or (k <= 0)):
        return None
    else:
        po = al_at(ov, al_wrap((rs - 1)))
        if (vecp(po) and
            (not al_truthy(al_at(po, 2))) and
            (not al_truthy(xa_be_a64_ev_dup_p(po))) and
            (al_at(po, 0) >= 0)):
            i3 = xa_be_a64_ev_next_call(afn, al_at(po, 0), al_at(po, 1), m, fn_lbl_map)
            if (i3 >= 0):
                return cons(rs, [al_at(po, 0), i3, None])
            else:
                return xa_be_a64_ev_prev_blk_call_k(ov, xa_be_a64_ev_run_start(ov, al_wrap((rs - 1)), po), afn, m, fn_lbl_map, al_wrap((k - 1)))
        else:
            return None

# `ov` with owner `nw` on every index in `[lo, hi]`.
def xa_be_a64_ev_reown_range(ov, lo, hi, nw):
    if (lo > hi):
        return ov
    else:
        return xa_be_a64_ev_reown_range(map_put(ov, lo, nw), al_wrap((lo + 1)), hi, nw)

# After re-owning v[lo, hi] to hot owner `nw`, re-own any cold trap stub whose entry label is targeted by a branch in
# v[lo, hi] to `(vec (at nw 0) (at nw 1) t)` so the stub remains owned by its entering hot range.
def xa_be_a64_ev_reown_stubs(v, ov, lo, hi, nw, n):
    if (lo > hi):
        return ov
    else:
        tg = xa_be_a64_ev_br_tgt(al_at(v, lo))
        return xa_be_a64_ev_reown_stubs(v, (
            ov
            if (tg is None)
            else xa_be_a64_ev_reown_stub_lbl(v, ov, tg, [al_at(nw, 0), al_at(nw, 1), True], 0, n)
        ), al_wrap((lo + 1)), hi, nw, n)

# If `(lbl tg)` at index `i` starts a cold run in `ov`, re-own that cold run to `cnw`.
def xa_be_a64_ev_reown_stub_lbl(v, ov, tg, cnw, i, n):
    if (i >= n):
        return ov
    elif (al_eq(head(al_at(v, i)), sym("lbl")) and al_equal(nth(1, al_at(v, i)), tg)):
        o = al_at(ov, i)
        if (vecp(o) and al_truthy(al_at(o, 2))):
            return xa_be_a64_ev_reown_range(ov, i, al_wrap((xa_be_a64_ev_same_run(ov, i, n, o) - 1)), cnw)
        else:
            return ov
    else:
        return xa_be_a64_ev_reown_stub_lbl(v, ov, tg, cnw, al_wrap((i + 1)), n)

# First index of the contiguous run of owner `o` ending at or after `j`.
def xa_be_a64_ev_run_start(ov, j, o):
    if ((j <= 0) or (not al_equal(al_at(ov, al_wrap((j - 1))), o))):
        return j
    else:
        return xa_be_a64_ev_run_start(ov, al_wrap((j - 1)), o)

# Index of the first AIR call at or after `i` in block `bid` matching machine call `m`, or -1.
def xa_be_a64_ev_next_call(afn, bid, i, m, fn_lbl_map):
    ni = xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), bid)))
    if (i >= ni):
        return -1
    elif al_truthy(xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, bid, i), m, None, fn_lbl_map)):
        return i
    else:
        return xa_be_a64_ev_next_call(afn, bid, al_wrap((i + 1)), m, fn_lbl_map)

# Index of the nearest AIR call at or before `i` in block `bid` matching machine call `m`, or -1.
def xa_be_a64_ev_prev_call(afn, bid, i, m, fn_lbl_map):
    if (i < 0):
        return -1
    elif al_truthy(xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, bid, i), m, None, fn_lbl_map)):
        return i
    else:
        return xa_be_a64_ev_prev_call(afn, bid, al_wrap((i - 1)), m, fn_lbl_map)

# `ov` with owner `nw` on index `j` and on every earlier index of the same run (owner `o`).
def xa_be_a64_ev_reown(ov, j, o, nw):
    if ((j < 0) or (not al_equal(al_at(ov, j), o))):
        return ov
    else:
        return xa_be_a64_ev_reown(map_put(ov, j, nw), al_wrap((j - 1)), o, nw)

# Map `block label -> bid` of the blocks of the emitted order `ord` (labels `lm`, xa-be-a64-block-label).
def xa_be_a64_ev_blk_lbls(lm, ord, m):
    if (ord is None):
        return m
    else:
        return xa_be_a64_ev_blk_lbls(lm, tail(ord), map_put(m, xa_be_a64_block_label(lm, head(ord)), head(ord)))

# Owners `os` of the final instructions `ir` with every block label forced to the first instruction of its AIR block
# (a pass may rebuild a label object, but its name keeps the block), on `acc`.
def xa_be_a64_ev_force_lbls(ir, os, bl_m, acc):
    if ((ir is None) or (os is None)):
        return reverse(acc)
    else:
        ins = head(ir)
        bid = (bl_m.get(nth(1, ins)) if al_eq(head(ins), sym("lbl")) else None)
        return xa_be_a64_ev_force_lbls(tail(ir), tail(os), bl_m, cons((head(os) if (bid is None) else [bid, 0, None]), acc))

# Owners `os` with every prologue owner after the first AIR owner cleared (prologue code a pass moved into a block, such
# as a cold-call bridge frame, belongs to the code it now precedes), on `acc` (`seen`: an AIR owner was passed).
def xa_be_a64_ev_late_pro(os, seen, acc):
    if (os is None):
        return reverse(acc)
    else:
        o = head(os)
        return xa_be_a64_ev_late_pro(tail(os), (seen if al_truthy(seen) else vecp(o)), cons((None if (al_truthy(seen) and al_eq(o, sym("pro"))) else o), acc))

# Forward fill of the owners xa-be-a64-ev-fill left nil with the previous owner (`pv`), on `acc`.
def xa_be_a64_ev_fill_fwd(os, pv, acc):
    if (os is None):
        return reverse(acc)
    else:
        o = (pv if (head(os) is None) else head(os))
        return xa_be_a64_ev_fill_fwd(tail(os), o, cons(o, acc))

# Forward repair of the owners `os` so each block's hot ranges come in instruction order and form one group (cold
# ranges may sit between them or between blocks, one per owner): a prologue owner after the body began, an earlier
# instruction of the current hot block (`hc`), an owner of a closed block or cold owner takes the current owner `cur`
# (`closed`: closed block ids and cold owner keys), on `acc`.
def xa_be_a64_ev_mono(os, pos, cur, hc, closed, acc):
    if (os is None):
        return reverse(acc)
    elif al_truthy(xa_be_a64_ev_dup_p(head(os))):
        return xa_be_a64_ev_mono(tail(os), pos, ([-1, -1, None, 0] if vecp(cur) else cur), hc, (
            map_put(closed, xa_be_a64_ev_key(cur, pos), True)
            if (vecp(cur) and al_truthy(al_at(cur, 2)))
            else closed
        ), cons(head(os), acc))
    else:
        o = head(os)
        ok = (al_bool((not vecp(cur))) if (not vecp(o)) else ((
            al_bool((al_at(o, 0) < 0)) or
            (al_equal(o, cur) or al_bool((not (xa_be_a64_ev_key(o, pos) in closed))))
        ) if al_truthy(al_at(o, 2)) else (None if (vecp(cur) and al_truthy(al_at(cur, 2))) else (al_bool((not (al_at(o, 0) in closed))) if (not vecp(hc)) else ((
            al_bool((al_at(o, 1) >= al_at(hc, 1)))
            if al_equal(cur, hc)
            else al_bool((al_at(o, 1) > al_at(hc, 1)))
        ) if al_num_eq(al_at(o, 0), al_at(hc, 0)) else al_bool((not (al_at(o, 0) in closed))))))))
        o1 = (o if al_truthy(ok) else cur)
        c1 = (
            map_put(closed, xa_be_a64_ev_key(cur, pos), True)
            if (al_truthy(ok) and vecp(cur) and al_truthy(al_at(cur, 2)) and (not al_equal(o, cur)))
            else closed
        )
        c2 = (
            map_put(c1, al_at(hc, 0), True)
            if (al_truthy(ok) and
                vecp(o) and
                (not al_truthy(al_at(o, 2))) and
                vecp(hc) and
                (not al_num_eq(al_at(o, 0), al_at(hc, 0))))
            else c1
        )
        return xa_be_a64_ev_mono(tail(os), pos, o1, (o if (al_truthy(ok) and vecp(o) and (not al_truthy(al_at(o, 2)))) else hc), c2, cons(o1, acc))

# True for a duplicate owner `(vec bid idx nil K)` (copy `K` of a hot instruction's code, xa-be-a64-ev-mark-dups).
def xa_be_a64_ev_dup_p(o):
    return (vecp(o) and al_bool(al_num_eq(al_len(o), 4)))

# Owners `os` of the final instructions `ir` with the code a pass copied marked as duplicates: the runs of each hot AIR
# position (maximal stretches of its instructions with no other position's code between, labels aside) are found
# (xa-be-a64-ev-pos-runs); the main run is the one holding a call, else the one best placed among its block's
# neighbours (xa-be-a64-ev-run-score), else the first; every other run without a call becomes copy `K` (`(vec bid
# idx nil K)`, K counting from 1 in machine order).
def xa_be_a64_ev_mark_dups(ir, os):
    ov = xa_air_list_to_vec(os)
    iv = xa_air_list_to_vec(ir)
    pp = xa_be_a64_ev_sw_push(iv)
    rs = xa_be_a64_ev_pos_runs(iv, ov, 0, al_len(ov), None, -1, {})
    mains = al_map_fold((lambda m, k, runs: map_put(m, k, xa_be_a64_ev_main_run(iv, ov, xa_be_a64_ev_after_runs(runs, pp, runs)))), {}, rs)
    return xa_be_a64_ev_dup_apply(iv, ov, 0, al_len(ov), rs, mains, {}, None, pp)

# Index of the frame push of a shrink-wrapped prefix (the first `stp x29, x30, [sp, #-16]!` past the entry stack check
# that no label precedes: the prefix falls into it), or -1 (a push at the entry, or only trap-stub pushes).
def xa_be_a64_ev_sw_push(iv):
    p = xa_be_a64_ev_push_at(iv, 0, al_len(iv))
    if al_truthy(xa_be_a64_ev_sw_join_p(iv, p, al_len(iv))):
        return p
    else:
        return -1

# True when a call, trap or return comes in v[j, n) before any label or branch (the push opens a trap stub or an
# out-of-line call frame, no shrink-wrapped body).
def xa_be_a64_ev_stub_after_p(iv, j, n):
    if (j >= n):
        return True
    elif al_truthy(member(head(al_at(iv, j)), [sym("bl"), sym("blr"), sym("brk"), sym("ret")])):
        return True
    elif (al_eq(head(al_at(iv, j)), sym("lbl")) or al_truthy(xa_be_a64_ev_br_p(al_at(iv, j)))):
        return None
    else:
        return xa_be_a64_ev_stub_after_p(iv, al_wrap((j + 1)), n)

# The runs of `runs` starting after the shrink-wrap push `pp` (the loop or body copy is the main one), else `dflt`.
def xa_be_a64_ev_after_runs(runs, pp, dflt):
    a = xa_be_a64_ev_runs_after(runs, pp, None)
    if ((pp < 0) or (a is None)):
        return dflt
    else:
        return a

# The runs of `runs` starting after `pp`, on `acc` (in order).
def xa_be_a64_ev_runs_after(runs, pp, acc):
    if (runs is None):
        return reverse(acc)
    elif (head(head(runs)) > pp):
        return xa_be_a64_ev_runs_after(tail(runs), pp, cons(head(runs), acc))
    else:
        return xa_be_a64_ev_runs_after(tail(runs), pp, acc)

# Hot AIR position key `(bid . idx)` of owner `o`, or nil.
def xa_be_a64_ev_pos_key(o):
    if (vecp(o) and al_num_eq(al_len(o), 3) and (not al_truthy(al_at(o, 2))) and (al_at(o, 0) >= 0)):
        return cons(al_at(o, 0), al_at(o, 1))
    else:
        return None

# Map `key -> ((start . end) ...)` (machine order) of the runs of every hot position over ov[j, n) (`cur` the open
# run's key, `s` its start).
def xa_be_a64_ev_pos_runs(iv, ov, j, n, cur, s, m):
    if (j >= n):
        return xa_be_a64_ev_run_close(m, cur, s, n)
    else:
        k = (sym("skip") if al_eq(head(al_at(iv, j)), sym("lbl")) else xa_be_a64_ev_pos_key(al_at(ov, j)))
        if al_eq(k, sym("skip")):
            return xa_be_a64_ev_pos_runs(iv, ov, al_wrap((j + 1)), n, cur, s, m)
        elif al_equal(k, cur):
            return xa_be_a64_ev_pos_runs(iv, ov, al_wrap((j + 1)), n, cur, s, m)
        else:
            return xa_be_a64_ev_pos_runs(iv, ov, al_wrap((j + 1)), n, k, j, xa_be_a64_ev_run_close(m, cur, s, j))

# `m` with the run `(s . e)` of key `k` appended (no run when `k` is nil).
def xa_be_a64_ev_run_close(m, k, s, e):
    if ((k is None) or (s < 0)):
        return m
    else:
        return map_put(m, k, append((m.get(k) if (k in m) else None), [cons(s, e)]))

# Main run of a position among its runs `runs`: the first holding a call, else the first of the highest
# xa-be-a64-ev-run-score.
def xa_be_a64_ev_main_run(iv, ov, runs):
    c = xa_be_a64_ev_call_run(iv, runs)
    if pairp(c):
        return c
    else:
        return xa_be_a64_ev_best_run(iv, ov, runs, None, -1)

# First run of `runs` holding a call, or nil.
def xa_be_a64_ev_call_run(iv, runs):
    if (runs is None):
        return None
    elif al_truthy(xa_be_a64_ev_has_call_p(iv, head(head(runs)), tail(head(runs)))):
        return head(runs)
    else:
        return xa_be_a64_ev_call_run(iv, tail(runs))

# First run of the highest score in `runs` (best `b` of score `bs` so far).
def xa_be_a64_ev_best_run(iv, ov, runs, b, bs):
    if (runs is None):
        return b
    else:
        sc = xa_be_a64_ev_run_score(iv, ov, head(runs))
        if (sc > bs):
            return xa_be_a64_ev_best_run(iv, ov, tail(runs), head(runs), sc)
        else:
            return xa_be_a64_ev_best_run(iv, ov, tail(runs), b, bs)

# Placement score of the run `r` = `(s . e)` of position `(bid, idx)`: one for the owned instruction before it (labels
# aside) of the same block at a position not after it, one for the one after it of the same block at a position not
# before it.
def xa_be_a64_ev_run_score(iv, ov, r):
    o = al_at(ov, head(r))
    p = xa_be_a64_ev_prev_owned(iv, ov, al_wrap((head(r) - 1)))
    x = xa_be_a64_ev_next_owned(iv, ov, tail(r), al_len(ov))
    return al_wrap(((1 if (vecp(p) and al_num_eq(al_at(p, 0), al_at(o, 0)) and (al_at(p, 1) <= al_at(o, 1))) else 0) + (1 if (vecp(x) and al_num_eq(al_at(x, 0), al_at(o, 0)) and (al_at(x, 1) >= al_at(o, 1))) else 0)))

# Owner of the last hot-owned non-label instruction of ov[0, j], or nil.
def xa_be_a64_ev_prev_owned(iv, ov, j):
    if (j < 0):
        return None
    elif ((not al_eq(head(al_at(iv, j)), sym("lbl"))) and pairp(xa_be_a64_ev_pos_key(al_at(ov, j)))):
        return al_at(ov, j)
    else:
        return xa_be_a64_ev_prev_owned(iv, ov, al_wrap((j - 1)))

# Owner of the first hot-owned non-label instruction of ov[j, n), or nil.
def xa_be_a64_ev_next_owned(iv, ov, j, n):
    if (j >= n):
        return None
    elif ((not al_eq(head(al_at(iv, j)), sym("lbl"))) and pairp(xa_be_a64_ev_pos_key(al_at(ov, j)))):
        return al_at(ov, j)
    else:
        return xa_be_a64_ev_next_owned(iv, ov, al_wrap((j + 1)), n)

# Owners ov[j, n) on `acc` reversed with every run of a position other than its main one (`mains`) and without a call
# marked as copy `K` (`kd`: copies so far per position; a label inside a run keeps its owner); the copy of body code a
# shrink-wrapped prefix runs before the frame push at `pp` is a duplicate whatever precedes it.
def xa_be_a64_ev_dup_apply(iv, ov, j, n, rs, mains, kd, acc, pp):
    if (j >= n):
        return reverse(acc)
    else:
        o = al_at(ov, j)
        k = xa_be_a64_ev_pos_key(o)
        r = (None if (k is None) else xa_be_a64_ev_run_of_idx(rs.get(k), j))
        pre = (al_bool((pp >= 0)) and (pairp(r) and al_bool((head(r) < pp))))
        cand = (
            (
                (
                    (
                        (
                            xa_be_a64_ev_copy_like_p(iv, head(r), tail(r), mains.get(k))
                            if (not al_truthy(xa_be_a64_ev_has_call_p(iv, head(r), tail(r))))
                            else None
                        )
                        if al_truthy((
                            pre
                            if al_truthy(pre)
                            else al_bool((not al_truthy(xa_be_a64_ev_pro_before_p(iv, ov, al_wrap((head(r) - 1))))))
                        ))
                        else None
                    )
                    if (not al_eq(head(al_at(iv, j)), sym("lbl")))
                    else None
                )
                if (not al_equal(r, mains.get(k)))
                else None
            )
            if pairp(r)
            else None
        )
        pz = (xa_be_a64_ev_prev_owned(iv, ov, al_wrap((head(r) - 1))) if al_truthy(cand) else None)
        nz = (xa_be_a64_ev_next_owned(iv, ov, tail(r), n) if al_truthy(cand) else None)
        lo = (
            al_at(ov, al_wrap((head(r) - 1)))
            if (al_truthy(cand) and
                (head(r) > 0) and
                al_eq(head(al_at(iv, al_wrap((head(r) - 1)))), sym("lbl")))
            else None
        )
        lb = (
            (
                vecp(lo) and
                (
                    vecp(nz) and
                    (
                        al_bool(al_num_eq(al_at(lo, 0), al_at(nz, 0))) and
                        al_bool((not al_truthy(xa_be_a64_ev_dup_p(nz))))
                    )
                )
            )
            if al_truthy(cand)
            else None
        )
        stray = (
            (lb if al_truthy(lb) else ((vecp(pz) and al_equal(pz, nz)) if al_truthy(cand) else None))
            if (not al_truthy(pre))
            else None
        )
        dup = (al_bool((not al_truthy(stray))) if al_truthy(cand) else None)
        first_p = (al_bool(al_num_eq(j, xa_be_a64_ev_run_first(iv, head(r)))) if al_truthy(dup) else None)
        kk = (
            (al_wrap(((kd.get(k) if (k in kd) else 0) + 1)) if al_truthy(first_p) else kd.get(k))
            if al_truthy(dup)
            else 0
        )
        return xa_be_a64_ev_dup_apply(iv, ov, al_wrap((j + 1)), n, rs, mains, (map_put(kd, k, kk) if al_truthy(first_p) else kd), cons(
            ([al_at(o, 0), al_at(o, 1), None, kk] if al_truthy(dup) else ((lo if al_truthy(lb) else pz) if al_truthy(stray) else o)),
            acc
        ), pp)

# True when the opcodes of v[s, e) but labels, branches and register moves are, in order, those the main run `m` =
# `(ms . me)` starts with, and some computation is copied when the run branches (the shape alien-ir-verify demands of a
# duplicate range: a copy of the start of its position's code; frame pushes or glue a pass attached are no copy).
def xa_be_a64_ev_copy_like_p(iv, s, e, m):
    d = xa_be_a64_ev_ops_of(iv, s, e, None)
    return (
        (
            (pairp(d) or al_bool((not al_truthy(xa_be_a64_ev_br_in_p(iv, s, e)))))
            if al_truthy(xa_be_a64_ev_ops_prefix_p(reverse(d), reverse(xa_be_a64_ev_ops_of(iv, head(m), tail(m), None))))
            else None
        )
        if pairp(m)
        else None
    )

# Opcodes of v[s, e) but labels, branches and register moves, reversed on `acc`.
def xa_be_a64_ev_ops_of(iv, s, e, acc):
    if (s >= e):
        return acc
    elif (al_truthy(member(head(al_at(iv, s)), [sym("lbl"), sym("mov-rr"), sym("fmov-dd")])) or
        al_truthy(xa_be_a64_ev_br_p(al_at(iv, s)))):
        return xa_be_a64_ev_ops_of(iv, al_wrap((s + 1)), e, acc)
    else:
        return xa_be_a64_ev_ops_of(iv, al_wrap((s + 1)), e, cons(head(al_at(iv, s)), acc))

# True when list `a` is a prefix of list `b`.
def xa_be_a64_ev_ops_prefix_p(a, b):
    if (a is None):
        return True
    elif (b is None):
        return None
    elif al_eq(head(a), head(b)):
        return xa_be_a64_ev_ops_prefix_p(tail(a), tail(b))
    else:
        return None

# True when v[s, e) holds a branch.
def xa_be_a64_ev_br_in_p(iv, s, e):
    if (s >= e):
        return None
    elif al_truthy(xa_be_a64_ev_br_p(al_at(iv, s))):
        return True
    else:
        return xa_be_a64_ev_br_in_p(iv, al_wrap((s + 1)), e)

# First index of iv[s, e) with opcode `op`, or -1.
def xa_be_a64_own_op_in(iv, op, s, e):
    if (s >= e):
        return -1
    elif al_eq(head(al_at(iv, s)), op):
        return s
    else:
        return xa_be_a64_own_op_in(iv, op, al_wrap((s + 1)), e)

# Owners `ds` (marked by xa-be-a64-ev-mark-dups) with each duplicate extended over the unowned branches right after
# it (`ms`: the owners before marking; no label between: the branches a pass appended to its copy), on `acc` (`pd`: the
# duplicate the open copy continues).
def xa_be_a64_ev_dup_ext(ir, ds, ms, pd, acc):
    if ((ir is None) or (ds is None)):
        return reverse(acc)
    else:
        d = head(ds)
        ext = (
            ((xa_be_a64_ev_br_p(head(ir)) if vecp(pd) else None) if (head(ms) is None) else None)
            if (d is None)
            else None
        )
        o = (pd if al_truthy(ext) else d)
        return xa_be_a64_ev_dup_ext(tail(ir), tail(ds), tail(ms), (d if al_truthy(xa_be_a64_ev_dup_p(d)) else (pd if al_truthy(ext) else None)), cons(o, acc))

# The final owners (a list): the baseline tiling `bv` (filled and made monotone without duplicates) with each
# duplicate run of `dv` laid over it where it does not split one position's range of `bv` (the owner of `bv` right
# before it and the next owner after it, labels aside, differ: the copy sits between two positions' code, not inside
# one), from index `j`.
def xa_be_a64_ev_dup_overlay(iv, bv, dv, j, n, acc, pp):
    if (j >= n):
        return xa_air_list_to_vec(reverse(acc))
    elif (not al_truthy(xa_be_a64_ev_dup_p(al_at(dv, j)))):
        return xa_be_a64_ev_dup_overlay(iv, bv, dv, al_wrap((j + 1)), n, cons(al_at(bv, j), acc), pp)
    else:
        e = xa_be_a64_ev_same_run(dv, j, n, al_at(dv, j))
        b0 = (al_at(bv, al_wrap((j - 1))) if (j > 0) else None)
        b1 = (al_at(bv, e) if (e < n) else None)
        d = al_at(dv, j)
        mf = xa_be_a64_ev_owner_at(bv, [al_at(d, 0), al_at(d, 1), None], 0, n)
        ok = (
            (
                xa_be_a64_ev_copy_like_p(iv, j, e, cons(mf, xa_be_a64_ev_same_run(bv, mf, n, al_at(bv, mf))))
                if (mf >= 0)
                else None
            )
            if (not al_equal(b0, b1))
            else None
        )
        return xa_be_a64_ev_dup_overlay(iv, bv, dv, e, n, xa_be_a64_ev_push_range((dv if al_truthy(ok) else bv), j, e, acc), pp)

# Final owners `ov` from index `j` with every duplicate run whose code is no copy of the start of its position's main
# range (xa-be-a64-ev-copy-like-p against the final tiling) given to the code before it (`pv`: the last owner that is no
# duplicate), as a vector.
def xa_be_a64_ev_dup_check(iv, ov, j, n, acc):
    if (j >= n):
        return xa_air_list_to_vec(reverse(acc))
    elif (not al_truthy(xa_be_a64_ev_dup_p(al_at(ov, j)))):
        return xa_be_a64_ev_dup_check(iv, ov, al_wrap((j + 1)), n, cons(al_at(ov, j), acc))
    elif al_num_eq(al_at(al_at(ov, j), 3), 0):
        return xa_be_a64_ev_dup_check(iv, ov, al_wrap((j + 1)), n, cons(al_at(ov, j), acc))
    else:
        d = al_at(ov, j)
        e = xa_be_a64_ev_same_run(ov, j, n, d)
        mf = xa_be_a64_ev_owner_at(ov, [al_at(d, 0), al_at(d, 1), None], 0, n)
        ok = (
            xa_be_a64_ev_copy_like_p(iv, j, e, cons(mf, xa_be_a64_ev_same_run(ov, mf, n, al_at(ov, mf))))
            if (mf >= 0)
            else None
        )
        pv = (sym("pro") if (acc is None) else ([-1, -1, None, 0] if al_truthy(xa_be_a64_ev_dup_p(head(acc))) else head(acc)))
        return xa_be_a64_ev_dup_check(iv, ov, e, n, (
            xa_be_a64_ev_push_range(ov, j, e, acc)
            if al_truthy(ok)
            else xa_be_a64_ev_reps(al_wrap((e - j)), pv, acc)
        ))

# First index of ov[j, n) owned by `o` (`equal`), or -1.
def xa_be_a64_ev_owner_at(ov, o, j, n):
    if (j >= n):
        return -1
    elif al_equal(al_at(ov, j), o):
        return j
    else:
        return xa_be_a64_ev_owner_at(ov, o, al_wrap((j + 1)), n)

# Final owner vector of the instructions `v` (list `ir`) from the pre-fill owners `os` (`pos`: emitted block
# positions): unowned glue filled, the hot tiling made monotone, copied code marked as duplicates
# (xa-be-a64-ev-mark-dups, laid over the tiling by xa-be-a64-ev-dup-overlay). With a shrink-wrapped prefix (frame push
# at `pp`, prologue region to `re`) the prefix, whose code of a position also met in the body is a duplicate, the
# prologue region `(pro)` and the body are bound apart, the prefix and the body each made monotone on its own.
def xa_be_a64_ev_final_owners(v, ir, os, pos):
    n = al_len(v)
    mv = xa_air_list_to_vec(os)
    pp = xa_be_a64_ev_sw_push(v)
    re = (0 if (pp < 0) else xa_be_a64_ev_region_end(v, mv, pp, n))
    os1 = (os if (pp < 0) else xa_be_a64_ev_prefix_twins(v, mv, 0, pp, re, n, None))
    f1l = xa_be_a64_ev_fill_fwd(xa_be_a64_ev_fill(reverse(os1), reverse(ir), None, None, None), sym("pro"), None)
    f1 = xa_air_list_to_vec(f1l)
    dv = xa_air_list_to_vec(xa_be_a64_ev_dup_ext(ir, xa_be_a64_ev_mark_dups(ir, os), os, None, None))
    bv = xa_air_list_to_vec(
        xa_append_fast(
            xa_be_a64_ev_nils(re, None),
            xa_be_a64_ev_cold_lbl(xa_be_a64_ev_drop(ir, re), xa_be_a64_ev_mono(xa_be_a64_ev_drop(f1l, re), pos, sym("pro"), None, {}, None), sym("pro"), None)
        )
    )
    body = xa_be_a64_ev_dup_overlay(v, bv, dv, re, n, None, -1)
    ov0 = xa_be_a64_ev_dup_check(v, (
        body
        if (pp < 0)
        else xa_air_list_to_vec(
            xa_append_fast(
                xa_be_a64_ev_mono(xa_be_a64_ev_prefix_dups(v, f1, xa_air_list_to_vec(os1), 0, pp, xa_be_a64_ev_hot_keys(v, f1, re, n, {}), xa_be_a64_ev_hot_blks(body, 0, al_len(body), {}), {}, None), pos, sym("pro"), None, {}, None),
                xa_append_fast(
                    xa_be_a64_ev_reps(al_wrap((re - pp)), [-1, -1, None, 0], None),
                    reverse(xa_be_a64_ev_push_range(body, 0, al_len(body), None))
                )
            )
        )
    ), 0, n, None)
    return xa_be_a64_ev_fix_cold_owners(v, ov0, 0, n, xa_be_a64_ev_cold_set(ov0, 0, n, {}), xa_be_a64_ev_hot_br_map(v, ov0, 0, n, {}), None)

# Set of `(bid . idx)` keys that currently own a cold range in `ov`.
def xa_be_a64_ev_cold_set(ov, j, n, m):
    if (j >= n):
        return m
    else:
        o = al_at(ov, j)
        return xa_be_a64_ev_cold_set(ov, al_wrap((j + 1)), n, (
            map_put(m, cons(al_at(o, 0), al_at(o, 1)), True)
            if (vecp(o) and al_truthy(al_at(o, 2)) and (al_at(o, 0) >= 0))
            else m
        ))

# Branch target label of instruction `ins`, or nil.
def xa_be_a64_ev_br_tgt(ins):
    op = head(ins)
    if (al_eq(op, sym("b")) or al_eq(op, sym("b-far"))):
        return nth(1, ins)
    elif (al_eq(op, sym("bcond")) or
        al_eq(op, sym("bcond-far")) or
        al_eq(op, sym("cbz")) or
        al_eq(op, sym("cbnz")) or
        al_eq(op, sym("cbz-far")) or
        al_eq(op, sym("cbnz-far"))):
        return nth(2, ins)
    elif (al_eq(op, sym("tbz")) or
        al_eq(op, sym("tbnz")) or
        al_eq(op, sym("tbz-far")) or
        al_eq(op, sym("tbnz-far"))):
        return nth(3, ins)
    else:
        return None

# Map `lbl -> list of owners` in `ov` that branch to `lbl` (hot, cold, duplicate, or `pro`), built in one O(N) pass.
def xa_be_a64_ev_hot_br_map(v, ov, j, n, m):
    if (j >= n):
        return m
    else:
        tg = xa_be_a64_ev_br_tgt(al_at(v, j))
        return xa_be_a64_ev_hot_br_map(v, ov, al_wrap((j + 1)), n, (m if (tg is None) else map_put(m, tg, cons(al_at(ov, j), m.get(tg)))))

# True when owner list `os` contains hot AIR owner `(bid, idx)`.
def xa_be_a64_ev_owners_has_p(os, bid, idx):
    if (os is None):
        return None
    elif al_truthy((
        lambda o:
            (
                vecp(o) and
                (
                    al_bool((not al_truthy(al_at(o, 2)))) and
                    (
                        al_bool((not al_truthy(xa_be_a64_ev_dup_p(o)))) and
                        (al_bool(al_num_eq(al_at(o, 0), bid)) and al_bool(al_num_eq(al_at(o, 1), idx)))
                    )
                )
            )
    )(head(os))):
        return True
    else:
        return xa_be_a64_ev_owners_has_p(tail(os), bid, idx)

# True when every entrant in `os` belongs to hot or cold `(bid, idx)` (never `pro`, a duplicate, or another AIR owner).
# local
def xa_be_a64_ev_owners_only_p(os, bid, idx):
    if (os is None):
        return True
    elif al_truthy((
        lambda o:
            (
                vecp(o) and
                (
                    al_bool((not al_truthy(xa_be_a64_ev_dup_p(o)))) and
                    (al_bool(al_num_eq(al_at(o, 0), bid)) and al_bool(al_num_eq(al_at(o, 1), idx)))
                )
            )
    )(head(os))):
        return xa_be_a64_ev_owners_only_p(tail(os), bid, idx)
    else:
        return None

# First hot AIR owner `(vec bid idx nil)` (`bid >= 0`, not duplicate) in `os`, or nil.
# local
def xa_be_a64_ev_first_hot_owner(os):
    if (os is None):
        return None
    elif al_truthy((
        lambda o:
            (
                vecp(o) and
                (
                    al_bool((not al_truthy(al_at(o, 2)))) and
                    (al_bool((not al_truthy(xa_be_a64_ev_dup_p(o)))) and al_bool((al_at(o, 0) >= 0)))
                )
            )
    )(head(os))):
        return head(os)
    else:
        return xa_be_a64_ev_first_hot_owner(tail(os))

# True when cold range v[j, e) holds no call other than a noreturn trap `bl` immediately followed by `brk`.
# local
def xa_be_a64_ev_stub_safe_p(v, j, e):
    if (j >= e):
        return True
    elif al_eq(head(al_at(v, j)), sym("blr")):
        return None
    elif al_eq(head(al_at(v, j)), sym("bl")):
        return (
            (
                (
                    xa_be_a64_ev_stub_safe_p(v, al_wrap((j + 1)), e)
                    if al_eq(head(al_at(v, al_wrap((j + 1)))), sym("brk"))
                    else None
                )
                if (al_wrap((j + 1)) < e)
                else None
            )
            if al_truthy(xa_be_a64_csp_ev_noreturn_p(nth(1, al_at(v, j))))
            else None
        )
    else:
        return xa_be_a64_ev_stub_safe_p(v, al_wrap((j + 1)), e)

# True when v[j, e) is straight-line (no internal labels, branches, returns, or indirect calls).
# local
def xa_be_a64_ev_straight_p(v, j, e):
    if (j >= e):
        return True
    elif (al_eq(head(al_at(v, j)), sym("lbl")) or
        al_eq(head(al_at(v, j)), sym("blr")) or
        al_truthy(xa_be_a64_ev_br_p(al_at(v, j)))):
        return None
    else:
        return xa_be_a64_ev_straight_p(v, al_wrap((j + 1)), e)

# End of a cold sub-run in `ov` starting at `j` with owner `o`, splitting at any `(lbl _)` after `ret`/`brk`/`b`.
# local
def xa_be_a64_ev_cold_run_end(v, ov, k, lim, o):
    if ((k >= lim) or (not al_equal(al_at(ov, k), o))):
        return k
    elif (al_eq(head(al_at(v, k)), sym("lbl")) and
        al_truthy(member(head(al_at(v, al_wrap((k - 1)))), [sym("ret"), sym("brk"), sym("b"), sym("b-far")]))):
        return k
    else:
        return xa_be_a64_ev_cold_run_end(v, ov, al_wrap((k + 1)), lim, o)

# Re-attribute any cold range `[j, e)` in `ov` that fails A-CSP cold-range ownership (its owner no longer branches to
# its entry label, a non-small-trap range is entered from outside its owner, or a call-free `ret` stub was attributed
# to an AIR owner) to the actual entering hot owner or prologue stub `(-1 -1 t)` when stub-safe.
def xa_be_a64_ev_fix_cold_owners(v, ov, j, n, cset, bmap, acc):
    if (j >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        o = al_at(ov, j)
        if (not (vecp(o) and al_truthy(al_at(o, 2)) and (al_at(o, 0) >= 0))):
            return xa_be_a64_ev_fix_cold_owners(v, ov, al_wrap((j + 1)), n, cset, bmap, cons(o, acc))
        else:
            e = xa_be_a64_ev_cold_run_end(v, ov, al_wrap((j + 1)), n, o)
            l0 = al_at(v, j)
            lbl = (nth(1, l0) if al_eq(head(l0), sym("lbl")) else None)
            hos = (None if (lbl is None) else bmap.get(lbl))
            stub_ok = xa_be_a64_ev_stub_safe_p(v, j, e)
            trap_p = (
                (al_bool((e > j)) and al_eq(head(al_at(v, al_wrap((e - 1)))), sym("brk")))
                if al_truthy(stub_ok)
                else None
            )
            small_trap_p = (
                (
                    xa_be_a64_ev_straight_p(v, al_wrap((j + 1)), al_wrap((e - 1)))
                    if (al_wrap((e - j)) <= 7)
                    else None
                )
                if al_truthy(trap_p)
                else None
            )
            ret_stub_p = (
                (al_bool((e > j)) and al_eq(head(al_at(v, al_wrap((e - 1)))), sym("ret")))
                if al_truthy(stub_ok)
                else None
            )
            ok = (
                (
                    True
                    if (lbl is None)
                    else (
                        (
                            small_trap_p
                            if al_truthy(small_trap_p)
                            else xa_be_a64_ev_owners_only_p(hos, al_at(o, 0), al_at(o, 1))
                        )
                        if al_truthy(xa_be_a64_ev_owners_has_p(hos, al_at(o, 0), al_at(o, 1)))
                        else None
                    )
                )
                if (not al_truthy(ret_stub_p))
                else None
            )
            ho = (
                None
                if (al_truthy(ok) or (hos is None) or al_truthy(ret_stub_p))
                else xa_be_a64_ev_first_hot_owner(hos)
            )
            ho_ok = (
                (
                    (
                        small_trap_p
                        if al_truthy(small_trap_p)
                        else xa_be_a64_ev_owners_only_p(hos, al_at(ho, 0), al_at(ho, 1))
                    )
                    if (not (cons(al_at(ho, 0), al_at(ho, 1)) in cset))
                    else None
                )
                if vecp(ho)
                else None
            )
            no = (o if al_truthy(ok) else ([al_at(ho, 0), al_at(ho, 1), True] if al_truthy(ho_ok) else ([-1, -1, True] if (al_truthy(trap_p) or al_truthy(ret_stub_p)) else o)))
            cset1 = (
                map_put(cset, cons(al_at(no, 0), al_at(no, 1)), True)
                if ((not al_truthy(ok)) and vecp(no) and (al_at(no, 0) >= 0))
                else cset
            )
            return xa_be_a64_ev_fix_cold_owners(v, ov, e, n, cset1, bmap, xa_be_a64_ev_reps(al_wrap((e - j)), no, acc))

# Pre-fill owners `mv` (a vector, as a list) with every unowned instruction of the shrink-wrapped prefix v[0, pp) but
# labels, register moves and branches owned like its structural twin in the body v[re, n)
# (xa-be-a64-ev-twin-p; the first one from the cursor `c` on, else from the body start): the renamed copy of the body
# code a pass hoisted before the frame push.
def xa_be_a64_ev_prefix_twins(v, mv, j, pp, re, n, acc):
    return xa_be_a64_ev_twins_loop(v, mv, j, pp, re, n, re, acc)

# Loop of xa-be-a64-ev-prefix-twins from index `j` (body cursor `c`).
def xa_be_a64_ev_twins_loop(v, mv, j, pp, re, n, c, acc):
    if (j >= al_len(mv)):
        return reverse(acc)
    elif ((j >= pp) or
        (not (al_at(mv, j) is None)) or
        al_truthy(member(head(al_at(v, j)), [sym("lbl"), sym("mov-rr"), sym("fmov-dd")])) or
        al_truthy(xa_be_a64_ev_br_p(al_at(v, j)))):
        return xa_be_a64_ev_twins_loop(v, mv, al_wrap((j + 1)), pp, re, n, c, cons(al_at(mv, j), acc))
    else:
        q0 = xa_be_a64_ev_twin_at(v, mv, al_at(v, j), c, n)
        q = (q0 if (q0 >= 0) else xa_be_a64_ev_twin_at(v, mv, al_at(v, j), re, c))
        if (q < 0):
            return xa_be_a64_ev_twins_loop(v, mv, al_wrap((j + 1)), pp, re, n, c, cons(None, acc))
        else:
            return xa_be_a64_ev_twins_loop(v, mv, al_wrap((j + 1)), pp, re, n, al_wrap((q + 1)), cons(al_at(mv, q), acc))

# Index of the first hot-owned instruction of v[c, e) twin to `ins` (xa-be-a64-ev-twin-p), or -1.
def xa_be_a64_ev_twin_at(v, mv, ins, c, e):
    if (c >= e):
        return -1
    elif (pairp(xa_be_a64_ev_pos_key(al_at(mv, c))) and al_truthy(xa_be_a64_ev_twin_p(al_at(v, c), ins))):
        return c
    else:
        return xa_be_a64_ev_twin_at(v, mv, ins, al_wrap((c + 1)), e)

# True when instructions `a` and `b` have the same opcode and operand count and agree at every operand up to register
# numbers (fixnums 0..30, a renamed copy); a conditional branch's target is not compared (the copy branches to the
# copy's labels).
def xa_be_a64_ev_twin_p(a, b):
    return (
        (
            (
                xa_be_a64_ev_twin_ops_p(reverse(tail(reverse(tail(a)))), reverse(tail(reverse(tail(b)))), True)
                if al_truthy(xa_be_a64_ev_br_p(a))
                else xa_be_a64_ev_twin_ops_p(tail(a), tail(b), True)
            )
            if al_num_eq(xa_list_len(a), xa_list_len(b))
            else None
        )
        if al_eq(head(a), head(b))
        else None
    )

# Operand loop of xa-be-a64-ev-twin-p (`eq-p`: an operand agreed exactly so far).
def xa_be_a64_ev_twin_ops_p(a, b, eq_p):
    if ((a is None) or (b is None)):
        return ((eq_p if (b is None) else None) if (a is None) else None)
    elif al_equal(head(a), head(b)):
        return xa_be_a64_ev_twin_ops_p(tail(a), tail(b), True)
    elif (numberp(head(a)) and
        numberp(head(b)) and
        (head(a) >= 0) and
        (head(a) < 31) and
        (head(b) >= 0) and
        (head(b) < 31)):
        return xa_be_a64_ev_twin_ops_p(tail(a), tail(b), eq_p)
    else:
        return None

# `xs` without its first `k` elements.
def xa_be_a64_ev_drop(xs, k):
    if ((k <= 0) or (xs is None)):
        return xs
    else:
        return xa_be_a64_ev_drop(tail(xs), al_wrap((k - 1)))

# `k` nils on `acc`.
def xa_be_a64_ev_nils(k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_be_a64_ev_nils(al_wrap((k - 1)), cons(None, acc))

# `k` copies of `x` on `acc`.
def xa_be_a64_ev_reps(k, x, acc):
    if (k <= 0):
        return acc
    else:
        return xa_be_a64_ev_reps(al_wrap((k - 1)), x, cons(x, acc))

# Set of the hot position keys of the owners ov[j, n) of computing instructions (no label, branch or register move:
# the glue a pass attaches to a position is no copy of its code).
def xa_be_a64_ev_hot_keys(iv, ov, j, n, m):
    if (j >= n):
        return m
    else:
        k = (
            None
            if (al_truthy(member(head(al_at(iv, j)), [sym("lbl"), sym("mov-rr"), sym("fmov-dd")])) or
                al_truthy(xa_be_a64_ev_br_p(al_at(iv, j))))
            else xa_be_a64_ev_pos_key(al_at(ov, j))
        )
        return xa_be_a64_ev_hot_keys(iv, ov, al_wrap((j + 1)), n, (m if (k is None) else map_put(m, k, True)))

# Owners ov[j, e) (filled; `tv` before the fill, the body twins found) of a shrink-wrapped prefix, in order: the code
# of a position the body also holds (`ks`) is a duplicate of it when it is that position's twin (or a branch or label
# continuing such a copy), else code of no AIR owner (`(vec -1 -1 nil 0)`, glue a pass made); a position only the prefix
# runs keeps its owner unless it comes back after other code (`kd`: the ones met), then glue of the code before it.
def xa_be_a64_ev_prefix_dups(iv, ov, tv, j, e, ks, bks, kd, acc):
    if (j >= e):
        return reverse(acc)
    else:
        o = al_at(ov, j)
        k = xa_be_a64_ev_pos_key(o)
        pv = (head(acc) if pairp(acc) else None)
        glue_p = (
            True
            if al_eq(head(al_at(iv, j)), sym("lbl"))
            else al_or(
                xa_be_a64_ev_br_p(al_at(iv, j)),
                lambda: member(head(al_at(iv, j)), [sym("mov-rr"), sym("fmov-dd")])
            )
        )
        pv_ok = (
            (vecp(pv) and al_bool((not (al_truthy(xa_be_a64_ev_dup_p(pv)) and al_num_eq(al_at(pv, 3), 0)))))
            if al_truthy(glue_p)
            else None
        )
        o1 = (([al_at(o, 0), al_at(o, 1), None, 1] if al_equal(al_at(tv, j), o) else (pv if al_truthy(pv_ok) else [-1, -1, None, 0])) if (pairp(k) and (k in ks)) else ((pv if al_truthy(pv_ok) else [-1, -1, None, 0]) if (pairp(k) and (head(k) in bks)) else (pv if (vecp(pv) and ((not vecp(o)) or (pairp(k) and (k in kd) and (not al_equal(o, pv))))) else o)))
        return xa_be_a64_ev_prefix_dups(iv, ov, tv, al_wrap((j + 1)), e, ks, bks, (map_put(kd, k, True) if (pairp(k) and al_equal(o1, o)) else kd), cons(o1, acc))

# End of the prologue region of the shrink-wrapped frame push at `pp` (the push, the stores and register moves after it
# and the jump into the body; a label, call, conditional branch or other AIR-owned instruction of the pre-fill owners
# `mv` ends it).
def xa_be_a64_ev_region_end(iv, mv, j, n):
    ins = (al_at(iv, j) if (j < n) else None)
    if ((ins is None) or
        ((not al_equal(ins, [sym("stp-pre"), 29, 30, 31, -2])) and
            (not al_eq(head(ins), sym("mov-rr"))) and
            (al_truthy(member(head(ins), [sym("lbl"), sym("bl"), sym("blr")])) or
                pairp(xa_be_a64_ev_pos_key(al_at(mv, j))) or
                (al_truthy(xa_be_a64_ev_br_p(ins)) and (not al_eq(head(ins), sym("b"))))))):
        return j
    elif al_eq(head(ins), sym("b")):
        return al_wrap((j + 1))
    else:
        return xa_be_a64_ev_region_end(iv, mv, al_wrap((j + 1)), n)

# End of the run of owners equal to `o` in dv[j, n).
def xa_be_a64_ev_same_run(dv, j, n, o):
    if ((j >= n) or (not al_equal(al_at(dv, j), o))):
        return j
    else:
        return xa_be_a64_ev_same_run(dv, al_wrap((j + 1)), n, o)

# Owner in `bv` of the nearest non-label instruction from `j` stepping by `d` (-1 or 1), or nil past either end.
def xa_be_a64_ev_nonlbl_owner(iv, bv, j, d):
    if ((j < 0) or (j >= al_len(bv))):
        return None
    elif al_eq(head(al_at(iv, j)), sym("lbl")):
        return xa_be_a64_ev_nonlbl_owner(iv, bv, al_wrap((j + d)), d)
    else:
        return al_at(bv, j)

# `acc` with v[s, e) pushed in order.
def xa_be_a64_ev_push_range(v, s, e, acc):
    if (s >= e):
        return acc
    else:
        return xa_be_a64_ev_push_range(v, al_wrap((s + 1)), e, cons(al_at(v, s), acc))

# True when the last instruction of ov[0, j] with an owner (an unowned label skipped) is owned by the prologue (`pro`,
# nil, or its cold code `(-1 ...)`): code a shrink-wrapped prefix reaches stays in the prologue's code.
def xa_be_a64_ev_pro_before_p(iv, ov, j):
    if (j < 0):
        return True
    elif (al_eq(head(al_at(iv, j)), sym("lbl")) and
        (not vecp(al_at(ov, j))) and
        (not al_eq(al_at(ov, j), sym("pro")))):
        return xa_be_a64_ev_pro_before_p(iv, ov, al_wrap((j - 1)))
    else:
        o = al_at(ov, j)
        return (al_bool((not vecp(o))) or al_bool((al_at(o, 0) < 0)))

# The run `(s . e)` of `runs` holding index `j`, or nil.
def xa_be_a64_ev_run_of_idx(runs, j):
    if (runs is None):
        return None
    elif ((j >= head(head(runs))) and (j < tail(head(runs)))):
        return head(runs)
    else:
        return xa_be_a64_ev_run_of_idx(tail(runs), j)

# First non-label index from `s` (the first instruction a run's copy number is counted at).
def xa_be_a64_ev_run_first(iv, s):
    if ((s >= al_len(iv)) or (not al_eq(head(al_at(iv, s)), sym("lbl")))):
        return s
    else:
        return xa_be_a64_ev_run_first(iv, al_wrap((s + 1)))

# Maximal runs `(owner start end)` of equal owner keys `kv` over the owner vector ov[j, n) from the run opened at `s`.
def xa_be_a64_ev_runs(ov, kv, j, n, s, acc):
    if (j >= n):
        return reverse((cons([al_at(ov, s), s, n], acc) if (s < n) else acc))
    elif al_num_eq(al_at(kv, j), al_at(kv, s)):
        return xa_be_a64_ev_runs(ov, kv, al_wrap((j + 1)), n, s, acc)
    else:
        return xa_be_a64_ev_runs(ov, kv, al_wrap((j + 1)), n, j, cons([al_at(ov, s), s, j], acc))

# Map `bid -> emitted position` of the block order `ord` from position `i`.
def xa_be_a64_ev_pos_map(ord, i, m):
    if (ord is None):
        return m
    else:
        return xa_be_a64_ev_pos_map(tail(ord), al_wrap((i + 1)), map_put(m, head(ord), i))

# AIR instruction `idx` of block `bid` of `air-fn` (its terminator when `idx` is the instruction count), or nil.
def xa_be_a64_ev_air_ins(air_fn, bid, idx):
    blks = xa_air_fn_blocks(air_fn)
    if ((bid < 0) or (bid >= xa_air_v_nblks(blks))):
        return None
    else:
        blk = xa_air_v_blk_at(blks, bid)
        insts = xa_air_blk_insts(blk)
        ni = xa_air_v_ninsts(insts)
        if (idx < 0):
            return None
        elif (idx < ni):
            return xa_air_v_inst_at(insts, idx)
        elif al_num_eq(idx, ni):
            return xa_air_blk_term(blk)
        else:
            return None

# True when the machine call `m` (in a cold range when `cold-p`) is the call of AIR call instruction `ins`: the callee
# label for `call` / `call.u`, the runtime label for `call.rt`, `blr` (hot) or `bl rt_call_clo` for `call.clo`, and
# any `bl` / `blr` for `call.ext*`.
def xa_be_a64_ev_call_match_p(ins, m, cold_p, fn_lbl_map):
    op = ("" if (ins is None) else xa_be_a64_op_str(xa_air_inst_op(ins)))
    if (al_equal(op, "call") or al_equal(op, "call.u")):
        return (
            al_eq(head(m), sym("bl")) and
            (
                al_bool((not al_truthy(cold_p))) and
                al_equal(nth(1, m), xa_be_a64_fn_lbl(xa_air_v_callee_name(xa_air_inst_args(ins)), fn_lbl_map))
            )
        )
    elif al_equal(op, "call.rt"):
        return (
            al_eq(head(m), sym("bl")) and
            (
                al_bool((not al_truthy(cold_p))) and
                al_equal(nth(1, m), xa_air_v_callee_name(xa_air_inst_args(ins)))
            )
        )
    elif (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")):
        if al_eq(head(m), sym("blr")):
            return al_bool((not al_truthy(cold_p)))
        else:
            return al_equal(nth(1, m), "rt_call_clo")
    elif (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw")):
        return al_bool((not al_truthy(cold_p)))
    else:
        return None

# MIR flags of AIR instruction `idx` of block `bid` in the MIR function `mfn`, or 0.
def xa_be_a64_ev_mflags(mfn, bid, idx):
    blks = xa_air_ra_mfn_blks(mfn)
    if ((bid < 0) or (bid >= al_len(blks))):
        return 0
    else:
        mis = (al_vec_ref(blks, bid))[4]
        if ((idx < 0) or (idx >= al_len(mis))):
            return 0
        else:
            return xa_air_ra_minst_flags(al_vec_ref(mis, idx))

# Path name of owner `o` for AIR instruction `ins` (`two-p`: a `call.clo` with a cold slow path).
def xa_be_a64_ev_path(o, two_p):
    if (al_truthy(xa_be_a64_ev_dup_p(o)) and al_num_eq(al_at(o, 3), 0)):
        return "(pro)"
    elif al_truthy(xa_be_a64_ev_dup_p(o)):
        return ("(dup " + (str(al_at(o, 3)) + ")"))
    elif al_truthy(al_at(o, 2)):
        if al_truthy(two_p):
            return "slow"
        else:
            return "(rt-cold 0)"
    elif al_truthy(two_p):
        return "fast"
    else:
        return "main"

# Owner keys (xa-be-a64-ev-key) of the owner vector ov[j, n), on `acc`, as a vector.
def xa_be_a64_ev_keys(ov, pos, j, n, acc):
    if (j >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_be_a64_ev_keys(ov, pos, al_wrap((j + 1)), n, cons(xa_be_a64_ev_key(al_at(ov, j), pos), acc))

# True when some cold run of `runs` is owned by AIR instruction `(bid, idx)`.
def xa_be_a64_ev_has_cold_p(runs, bid, idx):
    if (runs is None):
        return None
    elif al_truthy((
        lambda o:
            (
                (
                    (al_bool(al_num_eq(al_at(o, 0), bid)) and al_bool(al_num_eq(al_at(o, 1), idx)))
                    if al_truthy(al_at(o, 2))
                    else None
                )
                if vecp(o)
                else None
            )
    )(head(head(runs)))):
        return True
    else:
        return xa_be_a64_ev_has_cold_p(tail(runs), bid, idx)

# True when AIR instruction `(bid, idx)` of `afn` is a `call.clo` lowered with a cold slow path (`runs`).
def xa_be_a64_ev_two_p(afn, runs, bid, idx):
    ins = xa_be_a64_ev_air_ins(afn, bid, idx)
    return (
        (
            xa_be_a64_ev_has_cold_p(runs, bid, idx)
            if al_equal(xa_be_a64_op_str(xa_air_inst_op(ins)), "call.clo")
            else None
        )
        if (not (ins is None))
        else None
    )

# `(blk idx path start end)` text of one range of owner `o`.
def xa_be_a64_ev_rng_text(bid, idx, path, s, e):
    return xa_cat5(xa_cat4(" (", str(bid), " ", str(idx)), " ", path, " ", xa_cat4(str(s), " ", str(e), ")"))

# The imap entries `(owner start end)` in final order: every run, with an empty hot range (owner `(vec bid idx nil)`) at
# its block's next code position for each AIR position without code (`cb`/`ni`: the open hot block and its next
# position; `seen`: blocks opened), every block without code at the end `n`. The prologue region's runs are dropped.
def xa_be_a64_ev_seq(runs, afn, n, cb, ni, seen, acc):
    if (runs is None):
        return xa_be_a64_ev_seq_rest(afn, 0, n, seen, xa_be_a64_ev_close(afn, cb, ni, n, acc))
    else:
        r = head(runs)
        o = nth(0, r)
        if (not vecp(o)):
            return xa_be_a64_ev_seq(tail(runs), afn, n, cb, ni, seen, acc)
        elif (al_truthy(al_at(o, 2)) or al_truthy(xa_be_a64_ev_dup_p(o))):
            return xa_be_a64_ev_seq(tail(runs), afn, n, cb, ni, seen, cons(r, acc))
        elif al_equal(al_at(o, 0), cb):
            return xa_be_a64_ev_seq(tail(runs), afn, n, cb, al_wrap((al_at(o, 1) + 1)), seen, cons(r, xa_be_a64_ev_empties(cb, ni, al_at(o, 1), nth(1, r), acc)))
        else:
            a1 = xa_be_a64_ev_close(afn, cb, ni, nth(1, r), acc)
            return xa_be_a64_ev_seq(tail(runs), afn, n, al_at(o, 0), al_wrap((al_at(o, 1) + 1)), map_put(seen, al_at(o, 0), True), cons(r, xa_be_a64_ev_empties(al_at(o, 0), 0, al_at(o, 1), nth(1, r), a1)))

# Empty hot ranges of block `bid` positions [i, k) at `pos`, consed on `acc`.
def xa_be_a64_ev_empties(bid, i, k, pos, acc):
    if (i >= k):
        return acc
    else:
        return xa_be_a64_ev_empties(bid, al_wrap((i + 1)), k, pos, cons([[bid, i, None], pos, pos], acc))

# `acc` with the open block `cb`'s remaining positions from `ni` through its terminator as empty ranges at `pos`.
def xa_be_a64_ev_close(afn, cb, ni, pos, acc):
    if ((cb is None) or (cb < 0)):
        return acc
    else:
        return xa_be_a64_ev_empties(cb, ni, al_wrap((xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), cb))) + 1)), pos, acc)

# `acc` (reversed entries) completed with empty ranges at `n` for every block from `b` not `seen`, in order.
def xa_be_a64_ev_seq_rest(afn, b, n, seen, acc):
    if (b >= xa_air_v_nblks(xa_air_fn_blocks(afn))):
        return reverse(acc)
    else:
        return xa_be_a64_ev_seq_rest(afn, al_wrap((b + 1)), n, seen, (acc if (b in seen) else xa_be_a64_ev_close(afn, b, 0, n, acc)))

# imap range texts of the sequence entries `es`, on `acc`.
def xa_be_a64_ev_seq_text(es, afn, runs, acc):
    if (es is None):
        return acc
    else:
        o = nth(0, head(es))
        return xa_be_a64_ev_seq_text(tail(es), afn, runs, cons(
            xa_be_a64_ev_rng_text(al_at(o, 0), al_at(o, 1), xa_be_a64_ev_path(o, xa_be_a64_ev_two_p(afn, runs, al_at(o, 0), al_at(o, 1))), nth(1, head(es)), nth(2, head(es))),
            acc
        ))

# Hot runs (`cold-p` nil) or cold runs (`cold-p` t) of `runs` with an AIR owner (prologue runs excluded from hot).
def xa_be_a64_ev_sel_runs(runs, cold_p, acc):
    if (runs is None):
        return reverse(acc)
    else:
        o = head(head(runs))
        return xa_be_a64_ev_sel_runs(tail(runs), cold_p, (
            cons(head(runs), acc)
            if (vecp(o) and
                (not al_truthy(xa_be_a64_ev_dup_p(o))) and
                al_eq(al_bool((not (al_at(o, 2) is None))), cold_p) and
                (al_truthy(cold_p) or (al_at(o, 0) >= 0)))
            else acc
        ))

# `(calls ...)` records of v[j, n) on `acc` (text) with the bound AIR calls `(j bid idx path flags)` on `bound`:
# a call matching its owner's AIR call (xa-be-a64-ev-call-match-p, first match per range) gets `(air BLK IDX PATH)`
# and the instruction's MIR safepoint bit, any other call its machine-shape origin (xa-be-a64-csp-ev-origin).
def xa_be_a64_ev_calls(v, j, n, own, kv, afn, mfn, runs, fn_lbl_map, used, acc, bound):
    if (j >= n):
        return cons(reverse(acc), reverse(bound))
    else:
        m = al_at(v, j)
        o = al_at(own, j)
        if (not (al_eq(head(m), sym("bl")) or al_eq(head(m), sym("blr")))):
            return xa_be_a64_ev_calls(v, al_wrap((j + 1)), n, own, kv, afn, mfn, runs, fn_lbl_map, used, acc, bound)
        else:
            hit = (
                (
                    (
                        xa_be_a64_ev_call_match_p(xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1)), m, al_at(o, 2), fn_lbl_map)
                        if (not (al_at(kv, j) in used))
                        else None
                    )
                    if (al_at(o, 0) >= 0)
                    else None
                )
                if vecp(o)
                else None
            )
            if al_truthy(hit):
                fl = xa_be_a64_ev_mflags(mfn, al_at(o, 0), al_at(o, 1))
                path = xa_be_a64_ev_path(o, xa_be_a64_ev_two_p(afn, runs, al_at(o, 0), al_at(o, 1)))
                return xa_be_a64_ev_calls(v, al_wrap((j + 1)), n, own, kv, afn, mfn, runs, fn_lbl_map, map_put(used, al_at(kv, j), True), cons(
                    xa_cat5(
                        xa_cat3(" (", str(j), " (air "),
                        str(al_at(o, 0)),
                        " ",
                        str(al_at(o, 1)),
                        xa_cat5(" ", path, ") ", str((fl & 1)), ")")
                    ),
                    acc
                ), cons([j, al_at(o, 0), al_at(o, 1), path, fl], bound))
            else:
                og = xa_be_a64_csp_ev_origin(v, j, n)
                return xa_be_a64_ev_calls(v, al_wrap((j + 1)), n, own, kv, afn, mfn, runs, fn_lbl_map, used, cons(
                    (" (" + (str(j) + (" " + (og + (" 0)" if al_truthy(string_eq_at(og, 0, "(rt trap")) else " 1)"))))),
                    acc
                ), bound)

# `(site ...)` texts on `acc`: every recognized cold-safepoint save plan of xa-be-a64-csp-ev-plan (`(rt alloc)` slow
# paths and bridge saves included), and an empty `(site J (plan))` for each bound AIR call converted to a cold
# safepoint (MIR flag 256, `bound`) whose call saves nothing.
def xa_be_a64_ev_sites(v, sp, n, nn, bound, acc):
    if (bound is None):
        return acc
    else:
        b = head(bound)
        j = nth(0, b)
        return xa_be_a64_ev_sites(v, sp, n, nn, tail(bound), (
            cons((" (site " + (str(j) + " (plan))")), acc)
            if ((not al_num_eq((nth(4, b) & 256), 0)) and
                (xa_be_a64_csp_ev_plan(
                    xa_be_a64_csp_ev_saves(v, sp, xa_be_a64_csp_ev_run_start(v, al_wrap((j - 1))), j, None),
                    v,
                    sp,
                    j,
                    xa_be_a64_csp_ev_run_start(v, al_wrap((j - 1))),
                    n,
                    nn,
                    None
                ) is None))
            else acc
        ))

# Set of the machine call indices of the bound AIR calls `bound` (`(j bid idx path flags)`) that are no cold safepoint
# (MIR flag 256 clear): their frame stores and loads are spills, never a save plan.
def xa_be_a64_ev_ordinary(bound, m):
    if (bound is None):
        return m
    else:
        return xa_be_a64_ev_ordinary(tail(bound), (map_put(m, nth(0, head(bound)), True) if al_num_eq((nth(4, head(bound)) & 256), 0) else m))

# Index of the first instruction of v[s, e) writing register `loc` (as xa-be-a64-ev-last-def), or -1.
def xa_be_a64_ev_first_def(v, s, e, loc):
    if (s >= e):
        return -1
    elif al_truthy(xa_be_a64_ev_writes_p(al_at(v, s), loc)):
        return s
    else:
        return xa_be_a64_ev_first_def(v, al_wrap((s + 1)), e, loc)

# Index of the last instruction of v[s, e) writing register `loc` ("xN" / "dN"; "" for any GPR other than x29, x30
# or sp, or any FP register), or -1.
def xa_be_a64_ev_last_def(v, s, e, loc):
    if (e <= s):
        return -1
    elif al_truthy(xa_be_a64_ev_writes_p(al_at(v, al_wrap((e - 1))), loc)):
        return al_wrap((e - 1))
    else:
        return xa_be_a64_ev_last_def(v, s, al_wrap((e - 1)), loc)

# xa-be-a64-ev-last-def over an instruction's own range, where a backend call (a `bl` / `blr` in the range of an AIR
# instruction that is no call, such as the `rt_alloc_clo` of an `h.clo.new`) also writes its result `x0`.
def xa_be_a64_ev_last_def_bl(v, s, e, loc):
    if (e <= s):
        return -1
    elif al_truthy(xa_be_a64_ev_writes_p(al_at(v, al_wrap((e - 1))), loc)):
        return al_wrap((e - 1))
    elif (al_truthy(member(head(al_at(v, al_wrap((e - 1)))), [sym("bl"), sym("blr")])) and
        (al_equal(loc, "x0") or al_equal(loc, ""))):
        return al_wrap((e - 1))
    else:
        return xa_be_a64_ev_last_def_bl(v, s, al_wrap((e - 1)), loc)

# Register name of the RA location of AIR value `nm` (`bind` slots 7 and 8: vmap and locations), or "".
def xa_be_a64_ev_ra_reg(bind, nm):
    vid = xa_air_ra_vmap_get(al_at(bind, 7), nm)
    loc = (None if (vid is None) else xa_be_a64_ra_loc(al_at(bind, 8), vid))
    if (stringp(loc) and
        (al_len(loc) >= 2) and
        (al_truthy(string_eq_at(loc, 0, "x")) or al_truthy(string_eq_at(loc, 0, "d"))) and
        (xa_be_a64_gpr_id(loc) < 29)):
        return loc
    else:
        return ""

# True when the register allocator gave AIR value `nm` a location (a register or a frame slot; a value fused into its
# user, such as a compare feeding a branch, has none and gets no def anchor).
def xa_be_a64_ev_loc_p(bind, nm):
    vid = xa_air_ra_vmap_get(al_at(bind, 7), nm)
    return (
        al_bool((not (vid is None))) and
        al_bool((not (xa_be_a64_ra_loc(al_at(bind, 8), vid) is None)))
    )

# Def anchor index of result 0 (RA register `loc`) of hot run `h` in `hs`: own range write, else fused `pv` before
# forwarding into `nx` (skipping `nx` when `nx` or its fused successor owns `loc`), else -1.
def xa_be_a64_ev_anchor(v, h, hs, loc, afn, bind):
    s = nth(1, h)
    e = nth(2, h)
    code_p = (al_bool((s < e)) and al_bool((not al_truthy(xa_be_a64_ev_lbls_only_p(v, s, e)))))
    j0 = (-1 if al_equal(loc, "") else xa_be_a64_ev_last_def_bl(v, s, e, loc))
    j0a = (
        (
            lambda jn2:
                (
                    jn2
                    if ((jn2 >= 0) and
                        al_truthy(member(
                            head(al_at(v, jn2)),
                            [
                                sym("add-r"),
                                sym("sub-r"),
                                sym("add-i"),
                                sym("sub-i"),
                                sym("mul"),
                                sym("madd"),
                                sym("msub"),
                                sym("and-r"),
                                sym("orr-r"),
                                sym("eor-r")
                            ]
                        )))
                    else j0
                )
        )(xa_be_a64_ev_last_nonaddr(v, al_wrap((j0 + 1)), e))
        if ((j0 >= 0) and (al_wrap((j0 + 1)) < e))
        else j0
    )
    nx = (None if al_truthy(code_p) else xa_be_a64_ev_next_run(hs, al_at(nth(0, h), 0), e))
    pv0 = (None if al_truthy(code_p) else xa_be_a64_ev_prev_run(hs, al_at(nth(0, h), 0), s, None))
    pv = (
        pv0
        if ((not (pv0 is None)) and al_num_eq(al_at(nth(0, pv0), 1), al_wrap((al_at(nth(0, h), 1) - 1))))
        else None
    )
    nrl = ("" if (nx is None) else xa_be_a64_ev_owner_reg(afn, bind, nth(0, nx)))
    jn = (
        -1
        if ((nx is None) or
            al_equal(loc, "") or
            al_equal(nrl, loc) or
            al_truthy(xa_be_a64_ev_has_call_p(v, nth(1, nx), nth(2, nx))) or
            (al_truthy(xa_be_a64_ev_fused_next_p(afn, hs, bind, nth(0, nx), nrl, v, nx)) and
                al_equal(xa_be_a64_ev_owner_reg(afn, bind, [al_at(nth(0, nx), 0), al_wrap((al_at(nth(0, nx), 1) + 1)), al_at(nth(0, nx), 2)]), loc)))
        else xa_be_a64_ev_first_def(v, nth(1, nx), nth(2, nx), loc)
    )
    jp = (
        -1
        if ((pv is None) or
            al_equal(loc, "") or
            al_truthy(xa_be_a64_ev_has_call_p(v, nth(1, pv), nth(2, pv))))
        else xa_be_a64_ev_last_def(v, nth(1, pv), nth(2, pv), loc)
    )
    if (j0a >= 0):
        return j0a
    elif al_truthy(code_p):
        pp = xa_be_a64_ev_push_at(v, s, e)
        if (pp > s):
            return xa_be_a64_ev_spill_def(v, s, pp)
        else:
            return xa_be_a64_ev_spill_def(v, s, e)
    elif ((jp >= 0) and
        al_truthy(xa_be_a64_ev_fused_next_p(afn, hs, bind, nth(0, pv), xa_be_a64_ev_owner_reg(afn, bind, nth(0, pv)), v, pv))):
        return jp
    elif (jn >= 0):
        return jn
    else:
        return jp

# True when v[s, e) holds labels only (a range with no code: the block label of an instruction lowered elsewhere).
def xa_be_a64_ev_lbls_only_p(v, s, e):
    if (s >= e):
        return True
    elif (not al_eq(head(al_at(v, s)), sym("lbl"))):
        return None
    else:
        return xa_be_a64_ev_lbls_only_p(v, al_wrap((s + 1)), e)

# Anchor of a value without an RA register (a frame slot) in the non-empty range v[s, e): the last write of the
# register the range's last frame store stores (the value's bits on their way to its slot), else the last register
# write that is no frame address computation (`add`/`sub` of x29 into a scratch address register), or -1.
def xa_be_a64_ev_spill_def(v, s, e):
    k = xa_be_a64_ev_last_store(v, s, e)
    r = ("" if (k < 0) else (("d" + str(nth(1, al_at(v, k)))) if al_truthy(member(head(al_at(v, k)), [sym("stur-d"), sym("str-d")])) else xa_be_a64_ev_anchor_reg([sym("ldur-x"), nth(1, al_at(v, k))], "")))
    j = (-1 if al_equal(r, "") else xa_be_a64_ev_last_def_bl(v, s, k, r))
    if (j >= 0):
        return j
    else:
        return xa_be_a64_ev_last_dup_loop(v, s, e, -1)

# Index of the last non-nil-scrub 8-byte X or D store of v[s, e), or -1.
def xa_be_a64_ev_last_store(v, s, e):
    if (e <= s):
        return -1
    elif (al_truthy(member(head(al_at(v, al_wrap((e - 1)))), [sym("stur-x"), sym("str-x"), sym("stur-d"), sym("str-d")])) and
        (not (al_truthy(member(head(al_at(v, al_wrap((e - 1)))), [sym("stur-x"), sym("str-x")])) and
            al_equal(nth(1, al_at(v, al_wrap((e - 1)))), 16) and
            al_truthy((
                lambda d16:
                    (al_bool((d16 >= 0)) and al_equal(al_at(v, d16), [sym("movz"), 16, 7, 0]))
            )(xa_be_a64_ev_last_def_bl(v, s, al_wrap((e - 1)), "x16")))))):
        return al_wrap((e - 1))
    else:
        return xa_be_a64_ev_last_store(v, s, al_wrap((e - 1)))

# Index of the last register write of v[s, e) that is no x29-relative address computation or far-offset scratch
# register restore (`(sub-i/sub-i12 R 29 OFF); (ldr-x R R 0)`), or -1.
def xa_be_a64_ev_last_nonaddr(v, s, e):
    j = xa_be_a64_ev_last_def(v, s, e, "")
    if (j < 0):
        return -1
    elif (al_truthy(member(head(al_at(v, j)), [sym("add-i"), sym("sub-i"), sym("add-i12"), sym("sub-i12")])) and
        al_equal(nth(2, al_at(v, j)), 29)):
        return xa_be_a64_ev_last_nonaddr(v, s, j)
    elif (al_eq(head(al_at(v, j)), sym("ldr-x")) and
        al_equal(nth(1, al_at(v, j)), nth(2, al_at(v, j))) and
        al_equal(nth(3, al_at(v, j)), 0) and
        (j > s) and
        al_truthy(member(head(al_at(v, al_wrap((j - 1)))), [sym("sub-i"), sym("sub-i12")])) and
        al_equal(nth(1, al_at(v, al_wrap((j - 1)))), nth(1, al_at(v, j))) and
        al_equal(nth(2, al_at(v, al_wrap((j - 1)))), 29)):
        return xa_be_a64_ev_last_nonaddr(v, s, al_wrap((j - 1)))
    elif (al_equal(al_at(v, j), [sym("movz"), 16, 7, 0]) and (xa_be_a64_ev_last_def(v, s, j, "") >= 0)):
        return xa_be_a64_ev_last_nonaddr(v, s, j)
    else:
        return j

# RA register of the first result of the AIR instruction of owner `o` ("" for none, a terminator or a frame slot).
def xa_be_a64_ev_owner_reg(afn, bind, o):
    ins = xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1))
    ds = (
        None
        if ((ins is None) or al_truthy(xa_be_a64_ev_term_p(afn, al_at(o, 0), al_at(o, 1))))
        else xa_air_inst_dsts(ins)
    )
    if pairp(ds):
        return xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(head(ds)))
    else:
        return ""

# The non-empty run of `hs` holding index `j`, or nil.
def xa_be_a64_ev_run_of(hs, j):
    if (hs is None):
        return None
    elif ((j >= nth(1, head(hs))) and (j < nth(2, head(hs)))):
        return head(hs)
    else:
        return xa_be_a64_ev_run_of(tail(hs), j)

# Key of the `claimed` map of an anchor `j` binding RA location `rloc`: the index and the register it writes for it (a
# pair load anchors two values, one per register).
def xa_be_a64_ev_claim_key(v, j, rloc):
    return (str(j) + (":" + xa_be_a64_ev_anchor_reg(al_at(v, j), rloc)))

# Index of the last register write of v[s, e) not `claimed` by another value's anchor, or -1.
def xa_be_a64_ev_last_free(v, s, e, claimed):
    j = xa_be_a64_ev_last_def(v, s, e, "")
    if (j < 0):
        return -1
    elif (xa_be_a64_ev_claim_key(v, j, "") in claimed):
        return xa_be_a64_ev_last_free(v, s, j, claimed)
    else:
        return j

# Last non-empty hot run of block `bid` ending at `s` in `hs` (the code an empty range's lowering merged into), or nil.
def xa_be_a64_ev_prev_run(hs, bid, s, acc):
    if (hs is None):
        return acc
    elif (al_num_eq(al_at(nth(0, head(hs)), 0), bid) and
        al_num_eq(nth(2, head(hs)), s) and
        (nth(1, head(hs)) < nth(2, head(hs)))):
        return xa_be_a64_ev_prev_run(tail(hs), bid, s, head(hs))
    else:
        return xa_be_a64_ev_prev_run(tail(hs), bid, s, acc)

# First non-empty hot run of block `bid` starting at `s` in `hs`, or nil.
def xa_be_a64_ev_next_run(hs, bid, s):
    if (hs is None):
        return None
    elif (al_num_eq(al_at(nth(0, head(hs)), 0), bid) and
        al_num_eq(nth(1, head(hs)), s) and
        (nth(1, head(hs)) < nth(2, head(hs)))):
        return head(hs)
    else:
        return xa_be_a64_ev_next_run(tail(hs), bid, s)

# True when `ins` writes register `loc` ("" for any register of xa-be-a64-ev-dst-regs).
def xa_be_a64_ev_writes_p(ins, loc):
    ds = xa_be_a64_ev_dst_regs(ins)
    return (pairp(ds) and (al_equal(loc, "") or al_bool((not (member(loc, ds) is None)))))

# Destination register names ("xN" below x29 / "dN") of `ins`: both registers of a pair load, else its single
# destination (xa-be-a64-ev-dst-reg), else nil.
def xa_be_a64_ev_dst_regs(ins):
    __xar_case_k = head(ins)
    if al_equal(__xar_case_k, sym("ldp-off")) or al_equal(__xar_case_k, sym("ldp-pre")) or al_equal(__xar_case_k, sym("ldp-post")):
        return xa_be_a64_ev_gprs_below_29([nth(1, ins), nth(2, ins)], None)
    elif al_equal(__xar_case_k, sym("ldp-d-off")) or al_equal(__xar_case_k, sym("ldp-q-off")):
        return [("d" + str(nth(1, ins))), ("d" + str(nth(2, ins)))]
    else:
        d = xa_be_a64_ev_dst_reg(ins)
        if al_equal(d, ""):
            return None
        else:
            return [d]

# Names "xN" of the register numbers `rs` below 29, in order, appended to `acc` reversed.
def xa_be_a64_ev_gprs_below_29(rs, acc):
    if (rs is None):
        return reverse(acc)
    elif (numberp(head(rs)) and (head(rs) < 29)):
        return xa_be_a64_ev_gprs_below_29(tail(rs), cons(("x" + str(head(rs))), acc))
    else:
        return xa_be_a64_ev_gprs_below_29(tail(rs), acc)

# Name of the register an anchor `ins` writes for RA location `rloc`: `rloc` itself when `ins` writes it, else its
# first destination (xa-be-a64-ev-dst-regs; x0 for a call), else "".
def xa_be_a64_ev_anchor_reg(ins, rloc):
    ds = (
        ["x0"]
        if al_truthy(member(head(ins), [sym("bl"), sym("blr")]))
        else xa_be_a64_ev_dst_regs(ins)
    )
    if (ds is None):
        return ""
    elif ((not al_equal(rloc, "")) and al_truthy(member(rloc, ds))):
        return rloc
    else:
        return head(ds)

# Destination register name ("xN" / "dN") of a single-destination instruction, or "".
def xa_be_a64_ev_dst_reg(ins):
    op = head(ins)
    if (al_truthy(xa_be_a64_peep_single_gpr_def_p(op)) and numberp(nth(1, ins)) and (nth(1, ins) < 29)):
        return ("x" + str(nth(1, ins)))
    elif al_truthy(member(
        op,
        [
            sym("fadd-d"),
            sym("fsub-d"),
            sym("fmul-d"),
            sym("fdiv-d"),
            sym("fsqrt-d"),
            sym("frintm-d"),
            sym("frintp-d"),
            sym("frintz-d"),
            sym("fmadd-d"),
            sym("fmsub-d"),
            sym("fmov-dd"),
            sym("fmov-dx"),
            sym("scvtf-dx"),
            sym("fcsel-d"),
            sym("ldr-d"),
            sym("ldur-d"),
            sym("fmov-di"),
            sym("fadd-s"),
            sym("fsub-s"),
            sym("fmul-s"),
            sym("fdiv-s"),
            sym("fsqrt-s"),
            sym("fmadd-s"),
            sym("fmsub-s"),
            sym("fmov-ss"),
            sym("fmov-sx"),
            sym("fcvt-ds"),
            sym("fcvt-sd"),
            sym("ldr-s"),
            sym("ldur-s"),
            sym("ldr-q"),
            sym("ldur-q"),
            sym("ldr-rd"),
            sym("ldr-rs"),
            sym("ldr-rq"),
            sym("cnt-8b"),
            sym("addv-8b"),
            sym("v-mov"),
            sym("v-fcvtl"),
            sym("v-fcvtl2"),
            sym("v-sxtl"),
            sym("v-addp-d"),
            sym("v-faddp-d"),
            sym("v-dup-s"),
            sym("v-dup-d"),
            sym("v-movi0")
        ]
    )):
        return ("d" + str(nth(1, ins)))
    elif al_truthy(member(
        op,
        [
            sym("v-add"),
            sym("v-sub"),
            sym("v-mul"),
            sym("v-mla"),
            sym("v-smin"),
            sym("v-smax"),
            sym("v-cmeq"),
            sym("v-cmgt"),
            sym("v-fadd"),
            sym("v-fsub"),
            sym("v-fmul"),
            sym("v-fmla"),
            sym("v-fcmeq"),
            sym("v-fcmgt"),
            sym("v-orr"),
            sym("v-and"),
            sym("v-bsl"),
            sym("v-addv"),
            sym("v-sminv"),
            sym("v-smaxv"),
            sym("v-dup-gpr"),
            sym("v-ushr"),
            sym("v-usra"),
            sym("v-dup-elt"),
            sym("v-fdiv"),
            sym("v-fsqrt")
        ]
    )):
        return ("d" + str(nth(2, ins)))
    else:
        return ""

# True for an AIR call opcode whose result 0 is written by the call instruction itself.
def xa_be_a64_ev_call_op_p(op):
    return (
        al_equal(op, "call") or
        (
            al_equal(op, "call.u") or
            (
                al_equal(op, "call.rt") or
                (
                    al_equal(op, "call.clo") or
                    (al_equal(op, "h.mv.call") or (al_equal(op, "call.ext") or al_equal(op, "call.ext.raw")))
                )
            )
        )
    )

# `((PATH J 0) ...)` anchor texts of the bound calls of AIR instruction `(bid, idx)` in `bound`, on `acc`.
def xa_be_a64_ev_call_anchors(bound, bid, idx, acc):
    if (bound is None):
        return acc
    elif (al_num_eq(nth(1, head(bound)), bid) and al_num_eq(nth(2, head(bound)), idx)):
        return xa_be_a64_ev_call_anchors(tail(bound), bid, idx, cons((" (" + (nth(3, head(bound)) + (" " + (str(nth(0, head(bound))) + " 0)")))), acc))
    else:
        return xa_be_a64_ev_call_anchors(tail(bound), bid, idx, acc)

# `(def ...)` record texts of the hot runs `hs` on `acc`: result 0 of every AIR instruction with destinations, bound
# for a call to its machine calls (`x0`, or `d0` for an `f64` / `f32` result) and otherwise to the last register
# write of its hot range.
def xa_be_a64_ev_defs(hs, v, afn, bound, acc, bind):
    r0 = xa_be_a64_ev_defs_loop(hs, hs, v, afn, bound, acc, bind, {}, 0)
    return head(xa_be_a64_ev_defs_loop(hs, hs, v, afn, bound, head(r0), bind, tail(r0), 1))

# Loop of xa-be-a64-ev-defs over the hot runs `hr` (`hs` all of them): pass 0 binds the instructions with code of their
# own, pass 1 the empty ranges (to a neighbour's unclaimed write), so an own-range write is never taken by a merged
# neighbour; an anchor register already `claimed` (xa-be-a64-ev-claim-key) binds no other value. Returns `(acc . claimed)`.
def xa_be_a64_ev_defs_loop(hr, hs, v, afn, bound, acc, bind, claimed, pass_):
    if (hr is None):
        return cons(acc, claimed)
    elif (not al_eq(al_bool((nth(1, head(hr)) < nth(2, head(hr)))), al_bool(al_num_eq(pass_, 0)))):
        return xa_be_a64_ev_defs_loop(tail(hr), hs, v, afn, bound, acc, bind, claimed, pass_)
    else:
        o = nth(0, head(hr))
        ins = xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1))
        dsts = (
            None
            if ((ins is None) or al_truthy(xa_be_a64_ev_term_p(afn, al_at(o, 0), al_at(o, 1))))
            else xa_air_inst_dsts(ins)
        )
        op = ("" if (ins is None) else xa_be_a64_op_str(xa_air_inst_op(ins)))
        d0 = (head(dsts) if pairp(dsts) else None)
        fp_p = (member(str(xa_air_v_dst_type(d0)), ["f64", "f32"]) if (not (d0 is None)) else None)
        rloc = ("" if (d0 is None) else xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(d0)))
        fpv = (
            xa_be_a64_ev_fused_prev(afn, hs, bind, o, v)
            if (al_num_eq(pass_, 1) and
                (not (d0 is None)) and
                (not al_truthy(xa_be_a64_ev_call_op_p(op))) and
                (xa_be_a64_ev_copy_src(ins) is None))
            else -1
        )
        j0 = (-1 if ((d0 is None) or al_truthy(xa_be_a64_ev_call_op_p(op))) else (fpv if ((not al_truthy(xa_be_a64_ev_loc_p(bind, xa_air_v_dst_name(d0)))) and
            (al_num_eq(pass_, 1) or al_equal(str(xa_air_v_dst_type(d0)), "b1"))) else (-1 if (al_equal(str(xa_air_v_dst_type(d0)), "b1") and (nth(1, head(hr)) >= nth(2, head(hr)))) else (-1 if (al_num_eq(pass_, 0) and
            al_truthy(xa_be_a64_ev_fused_next_p(afn, hs, bind, o, rloc, v, head(hr)))) else (lambda ja: (ja if (ja >= 0) else fpv))(xa_be_a64_ev_anchor(v, head(hr), hs, rloc, afn, bind))))))
        alias_p = (
            al_bool((not (d0 is None))) and
            (
                al_bool((not (xa_be_a64_ev_copy_src(ins) is None))) and
                al_bool((xa_be_a64_ev_last_def(v, nth(1, head(hr)), nth(2, head(hr)), "") < 0))
            )
        )
        c0 = (al_bool((j0 >= 0)) and al_bool((xa_be_a64_ev_claim_key(v, j0, rloc) in claimed)))
        jr = (xa_be_a64_ev_run_of(hs, j0) if al_truthy(c0) else None)
        j = (-1 if al_truthy(alias_p) else (j0 if (not al_truthy(c0)) else (-1 if (jr is None) else xa_be_a64_ev_last_free(v, nth(1, jr), nth(2, jr), claimed))))
        src = (xa_be_a64_ev_copy_src(ins) if al_truthy(alias_p) else None)
        dsa = (
            None
            if ((d0 is None) or
                al_truthy(xa_be_a64_ev_call_op_p(op)) or
                (not (xa_be_a64_ev_copy_src(ins) is None)) or
                al_num_eq(pass_, 1))
            else (lambda x: (None if (x is None) else x))((al_at(bind, 11)).get(cons(al_at(o, 0), al_at(o, 1))))
        )
        anch0 = (None if (d0 is None) else (xa_be_a64_ev_call_anchors(bound, al_at(o, 0), al_at(o, 1), None) if al_truthy(xa_be_a64_ev_call_op_p(op)) else ([(" (main " + (str(j) + " 0)"))] if (j >= 0) else ([" (main -1 0)"] if (not (src is None)) else None))))
        anch = xa_append_fast(xa_be_a64_ev_dup_texts(dsa, None), anch0)
        loc = (("d0" if al_truthy(fp_p) else "x0") if al_truthy(xa_be_a64_ev_call_op_p(op)) else (xa_be_a64_ev_anchor_reg(al_at(v, j), rloc) if (j >= 0) else (("=" + str(src)) if (not (src is None)) else (tail(head(dsa)) if pairp(dsa) else ""))))
        a1 = (
            acc
            if (anch is None)
            else cons(
                (" (" + (xa_ir_sexp_esc(str(xa_air_v_dst_name(d0))) + (" (" + (xa_join_rev(anch) + (") " + (xa_ir_sexp_esc(loc) + ")")))))),
                acc
            )
        )
        c1 = (map_put(claimed, xa_be_a64_ev_claim_key(v, j, rloc), True) if (j >= 0) else claimed)
        mv = (
            xa_be_a64_ev_mv_defs(head(hr), v, tail(dsts), xa_be_a64_ev_hot_call(bound, al_at(o, 0), al_at(o, 1)), bind, 1, (0 if al_truthy(fp_p) else 1), (1 if al_truthy(fp_p) else 0), a1, c1)
            if (al_truthy(xa_be_a64_ev_call_op_p(op)) and pairp(dsts))
            else cons(a1, c1)
        )
        return xa_be_a64_ev_defs_loop(tail(hr), hs, v, afn, bound, head(mv), bind, tail(mv), pass_)

# Anchor texts ` (dup J 0 "REG")` of the duplicate anchors `ds` (`((J . REG) ...)`), on `acc`.
def xa_be_a64_ev_dup_texts(ds, acc):
    if (ds is None):
        return acc
    else:
        return xa_be_a64_ev_dup_texts(tail(ds), cons(xa_cat4(" (dup ", str(head(head(ds))), " 0 ", (xa_ir_sexp_esc(tail(head(ds))) + ")")), acc))

# Map `(bid . idx) -> ((J . REG) ...)` of the duplicate runs of the final owners own[j, n) (`(vec bid idx nil K)`,
# K > 0): the last register write of each run that is no x29 address computation (the copy's computed value), REG
# the register it writes; runs of no instruction with a result get none.
def xa_be_a64_ev_dup_anchors(v, own, afn, j, n, m):
    if (j >= n):
        return m
    else:
        o = al_at(own, j)
        if (al_truthy(xa_be_a64_ev_dup_p(o)) and (al_at(o, 3) > 0)):
            e = xa_be_a64_ev_same_run(own, j, n, o)
            ins = xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1))
            ds = (
                None
                if ((ins is None) or
                    al_truthy(xa_be_a64_ev_term_p(afn, al_at(o, 0), al_at(o, 1))) or
                    (not (xa_be_a64_ev_copy_src(ins) is None)))
                else xa_air_inst_dsts(ins)
            )
            ja = (xa_be_a64_ev_last_dup_loop(v, j, e, -1) if pairp(ds) else -1)
            r = (xa_be_a64_ev_anchor_reg(al_at(v, ja), "") if (ja >= 0) else "")
            k = cons(al_at(o, 0), al_at(o, 1))
            return xa_be_a64_ev_dup_anchors(v, own, afn, e, n, (
                m
                if ((ja < 0) or al_equal(r, "") or al_truthy(member(r, ["x16", "x17"])))
                else map_put(m, k, cons(cons(ja, r), (m.get(k) if (k in m) else None)))
            ))
        else:
            return xa_be_a64_ev_dup_anchors(v, own, afn, al_wrap((j + 1)), n, m)

# `(j . path)` of the hot-path machine call bound to AIR call `(bid, idx)` in `bound` (`(j bid idx path flags)`), or
# `(-1 . "main")`.
def xa_be_a64_ev_hot_call(bound, bid, idx):
    if (bound is None):
        return cons(-1, "main")
    elif al_truthy((
        lambda b:
            (
                al_bool(al_num_eq(nth(1, b), bid)) and
                (al_bool(al_num_eq(nth(2, b), idx)) and al_bool((not al_equal(nth(3, b), "slow"))))
            )
    )(head(bound))):
        return cons(nth(0, head(bound)), nth(3, head(bound)))
    else:
        return xa_be_a64_ev_hot_call(tail(bound), bid, idx)

# Index of the first `csel` of v[s, e) selecting register `xk` (the multi-value receive of result `k`), or -1.
def xa_be_a64_ev_recv_csel(v, s, e, k):
    if (s >= e):
        return -1
    elif (al_eq(head(al_at(v, s)), sym("csel")) and al_equal(nth(2, al_at(v, s)), k)):
        return s
    else:
        return xa_be_a64_ev_recv_csel(v, al_wrap((s + 1)), e, k)

# True when `ins` is a multi-value receive `csel` selecting a different ABI result register (`rn != k`).
# local
def xa_be_a64_ev_other_mv_csel_p(ins, k):
    return (
        pairp(ins) and
        (
            al_eq(head(ins), sym("csel")) and
            (
                al_equal(nth(3, ins), 16) and
                (al_equal(nth(4, ins), "gt") and al_bool((not al_equal(nth(2, ins), k))))
            )
        )
    )

# Emit `(def ...)` anchors for multi-result AIR call `dsts` from hot machine call `hc`: prefers the result's own
# receive `csel`, then its last/first write (excluding another result's receive `csel`), else the call itself.
def xa_be_a64_ev_mv_defs(h, v, dsts, hc, bind, i, g, f, acc, claimed):
    if ((dsts is None) or (head(hc) < 0)):
        return cons(acc, claimed)
    else:
        cj = head(hc)
        d = head(dsts)
        fp_p = member(str(xa_air_v_dst_type(d)), ["f64", "f32"])
        k = (f if al_truthy(fp_p) else g)
        abi = (("d" if al_truthy(fp_p) else "x") + str(k))
        rloc = xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(d))
        rl = ((abi if (k < 8) else "") if al_equal(rloc, "") else rloc)
        jc = (
            -1
            if (al_truthy(fp_p) or (k >= 8))
            else xa_be_a64_ev_recv_csel(v, al_wrap((cj + 1)), nth(2, h), k)
        )
        j1a = (jc if (jc >= 0) else (-1 if al_equal(rl, "") else xa_be_a64_ev_last_def(v, al_wrap((cj + 1)), nth(2, h), rl)))
        j1 = (
            -1
            if ((jc < 0) and (j1a >= 0) and al_truthy(xa_be_a64_ev_other_mv_csel_p(al_at(v, j1a), k)))
            else j1a
        )
        ja = (
            j1
            if ((j1 >= 0) or (k >= 8))
            else xa_be_a64_ev_first_def(v, al_wrap((cj + 1)), nth(2, h), abi)
        )
        j = (
            -1
            if ((jc < 0) and (ja >= 0) and al_truthy(xa_be_a64_ev_other_mv_csel_p(al_at(v, ja), k)))
            else ja
        )
        rl_2 = (("x" + str(nth(1, al_at(v, jc)))) if (jc >= 0) else (rl if al_num_eq(j, j1) else abi))
        txt = (xa_cat4(str(j), (" " + str(i)), ")) ", xa_ir_sexp_esc(rl_2)) if (j >= 0) else (xa_cat4(str(cj), (" " + str(i)), ")) ", xa_ir_sexp_esc(abi)) if (k < 8) else None))
        c1 = (map_put(claimed, xa_be_a64_ev_claim_key(v, j, rl_2), True) if (j >= 0) else claimed)
        return xa_be_a64_ev_mv_defs(h, v, tail(dsts), hc, bind, al_wrap((i + 1)), (g if al_truthy(fp_p) else al_wrap((g + 1))), (al_wrap((f + 1)) if al_truthy(fp_p) else f), (
            acc
            if (txt is None)
            else cons(
                xa_cat4(" (", xa_ir_sexp_esc(str(xa_air_v_dst_name(d))), (" ( (" + (tail(hc) + " ")), (txt + ")")),
                acc
            )
        ), c1)

# `(def ...)` texts on `acc` of the block parameters of `afn` from block `b` with a register RA location: `(main -2 0)`
# records the register a parameter takes at its block's entry (where the verifier renames each edge argument).
def xa_be_a64_ev_param_defs(afn, b, bind, acc):
    blks = xa_air_fn_blocks(afn)
    if (b >= xa_air_v_nblks(blks)):
        return acc
    else:
        return xa_be_a64_ev_param_defs(afn, al_wrap((b + 1)), bind, xa_be_a64_ev_param_defs_loop(xa_air_blk_params(xa_air_v_blk_at(blks, b)), bind, acc))

# xa-be-a64-ev-param-defs over one block's parameter list `ps` (records register or GC-slot RA location).
def xa_be_a64_ev_param_defs_loop(ps, bind, acc):
    if (ps is None):
        return acc
    else:
        nm = xa_air_v_param_name(head(ps))
        r0 = xa_be_a64_ev_ra_reg(bind, nm)
        r = (
            r0
            if (not al_equal(r0, ""))
            else (
                lambda vid:
                    (
                        lambda loc:
                            (("g" + str(al_wrap((-16 - al_wrap((8 * nth(1, loc))))))) if (pairp(loc) and
                                al_eq(head(loc), sym("gc-slot")) and
                                numberp(nth(1, loc)) and
                                (nth(1, loc) >= 0)) else ((
                                lambda off:
                                    (
                                        ("g" + str(off))
                                        if (numberp(off) and (off <= -16) and al_num_eq((al_wrap((0 - off)) & 7), 0))
                                        else ""
                                    )
                            )((xa_be_a64_fr_raw_map(al_at(bind, 12))).get(nth(1, loc))) if (pairp(loc) and
                                al_eq(head(loc), sym("raw-slot")) and
                                numberp(nth(1, loc)) and
                                (nth(1, loc) >= 0)) else ""))
                    )((None if (vid is None) else xa_be_a64_ra_loc(al_at(bind, 8), vid)))
            )(xa_air_ra_vmap_get(al_at(bind, 7), nm))
        )
        return xa_be_a64_ev_param_defs_loop(tail(ps), bind, (
            acc
            if al_equal(r, "")
            else cons(xa_cat4(" (", xa_ir_sexp_esc(str(nm)), " ( (main -2 0)) ", (xa_ir_sexp_esc(r) + ")")), acc)
        ))

# True when the AIR instruction after owner `o` in its block has an empty hot range among the runs `hs`, is no identity
# copy or call, and its first destination's RA register `rn` is the one `o`'s range `h` computes: `rn` is `o`'s own
# register `rloc`, or the range writes `rn` after its last write of `rloc` (the lowering of `o` emitted the fused
# instruction of its user, such as a shift folded into a shifted-operand `orr` or a multiply into a `madd`, whose
# value is the user's).
def xa_be_a64_ev_fused_next_p(afn, hs, bind, o, rloc, v, h):
    nx = xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_wrap((al_at(o, 1) + 1)))
    r = xa_be_a64_ev_run_at(hs, al_at(o, 0), al_wrap((al_at(o, 1) + 1)))
    ds = (
        None
        if ((nx is None) or al_truthy(xa_be_a64_ev_term_p(afn, al_at(o, 0), al_wrap((al_at(o, 1) + 1)))))
        else xa_air_inst_dsts(nx)
    )
    rn = (xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(head(ds))) if pairp(ds) else "")
    return (
        (
            (
                (
                    (
                        (
                            (
                                True
                                if ((not al_equal(rn, "")) and al_equal(rn, rloc))
                                else (
                                    True
                                    if ((not al_equal(rn, "")) and
                                        (xa_be_a64_ev_last_def(v, nth(1, h), nth(2, h), rn) > (-1 if al_equal(rloc, "") else xa_be_a64_ev_last_def(v, nth(1, h), nth(2, h), rloc))))
                                    else (
                                        lambda jw:
                                            (
                                                al_bool((not al_equal(rloc, ""))) and
                                                (
                                                    al_bool((xa_be_a64_ev_last_def(v, nth(1, h), nth(2, h), rloc) < 0)) and
                                                    (
                                                        al_bool((jw >= 0)) and
                                                        (
                                                            al_bool(al_num_eq(jw, al_wrap((nth(2, h) - 1)))) and
                                                            (
                                                                al_bool((not al_truthy(member(xa_be_a64_ev_anchor_reg(al_at(v, jw), ""), ["x16", "x17"])))) and
                                                                (
                                                                    al_bool((not al_truthy(xa_be_a64_ev_has_call_p(v, nth(1, h), nth(2, h))))) and
                                                                    al_bool((not al_truthy(xa_be_a64_ev_call_op_p(xa_be_a64_op_str(xa_air_inst_op(xa_be_a64_ev_air_ins(afn, al_at(o, 0), al_at(o, 1))))))))
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                    )(xa_be_a64_ev_last_def(v, nth(1, h), nth(2, h), ""))
                                )
                            )
                            if (not al_truthy(xa_be_a64_ev_call_op_p(xa_be_a64_op_str(xa_air_inst_op(nx)))))
                            else None
                        )
                        if (not al_equal(str(xa_air_v_dst_type(head(ds))), "b1"))
                        else None
                    )
                    if (xa_be_a64_ev_copy_src(nx) is None)
                    else None
                )
                if pairp(ds)
                else None
            )
            if (nth(1, r) >= nth(2, r))
            else None
        )
        if pairp(r)
        else None
    )

# True when v[s, e) holds a call.
def xa_be_a64_ev_has_call_p(v, s, e):
    if (s >= e):
        return None
    elif al_truthy(member(head(al_at(v, s)), [sym("bl"), sym("blr")])):
        return True
    else:
        return xa_be_a64_ev_has_call_p(v, al_wrap((s + 1)), e)

# Anchor index in the range of the AIR instruction just before owner `o` when `o` (an empty range) is the user that
# instruction's lowering computed (xa-be-a64-ev-fused-next-p): the range's last register write (into `o`'s register,
# or the register its edge argument goes to); else -1.
def xa_be_a64_ev_fused_prev(afn, hs, bind, o, v):
    po = ([al_at(o, 0), al_wrap((al_at(o, 1) - 1)), al_at(o, 2)] if (al_at(o, 1) > 0) else None)
    ph = (None if (po is None) else xa_be_a64_ev_run_at(hs, al_at(po, 0), al_at(po, 1)))
    pi = (None if (po is None) else xa_be_a64_ev_air_ins(afn, al_at(po, 0), al_at(po, 1)))
    pd = (None if (pi is None) else xa_air_inst_dsts(pi))
    prl = (xa_be_a64_ev_ra_reg(bind, xa_air_v_dst_name(head(pd))) if pairp(pd) else "")
    if (pairp(ph) and
        (nth(1, ph) < nth(2, ph)) and
        (not al_equal(prl, "")) and
        al_truthy(xa_be_a64_ev_fused_next_p(afn, hs, bind, po, prl, v, ph))):
        return xa_be_a64_ev_last_def(v, nth(1, ph), nth(2, ph), "")
    else:
        return -1

# The hot run of AIR position `(bid, idx)` in `hs`, or nil.
def xa_be_a64_ev_run_at(hs, bid, idx):
    if (hs is None):
        return None
    elif al_truthy((
        lambda o:
            (vecp(o) and (al_bool(al_num_eq(al_at(o, 0), bid)) and al_bool(al_num_eq(al_at(o, 1), idx))))
    )(nth(0, head(hs)))):
        return head(hs)
    else:
        return xa_be_a64_ev_run_at(tail(hs), bid, idx)

# Operand name of a one-operand identity AIR instruction (a bit reinterpretation, move, refinement, or `l.fix.word` of
# a tag-0 word) lowered to no code, whose result therefore shares its operand's register; else nil.
def xa_be_a64_ev_copy_src(ins):
    op = xa_be_a64_op_str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    a0 = (head(args) if pairp(args) else None)
    if (pairp(args) and
        (tail(args) is None) and
        al_eq(xa_air_v_op_tag(a0), sym("var")) and
        (al_equal(op, "l.val.bits") or
            al_equal(op, "l.bits.val") or
            al_equal(op, "l.bitcast") or
            al_equal(op, "l.mov") or
            al_equal(op, "h.refine") or
            (al_equal(op, "l.fix.word") and
                al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(ins), "tag0"))))):
        return xa_air_v_op_arg1(a0)
    else:
        return None

# True when `(bid, idx)` names the terminator of its block.
def xa_be_a64_ev_term_p(afn, bid, idx):
    return al_bool(al_num_eq(idx, xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(xa_air_fn_blocks(afn), bid)))))

# The ` (ev 1 (csp-v1 N PEND (imap (fn NAME) ...) (def ...) (use) (calls ...) (site ...) ...) [(tier2-v1 ...)])`
# element of one dump entry, bound to its compiled AIR-L function (ranges and defs for every function, with or without
# a site: alien-ir-verify checks every AIR-bearing entry against its full binding): `bind` is
# `(vec air-fn mfn ra-res emit-ord fn-lbl-map marked-emitted-ir clean-ir vmap locations block-labels owners dup-anchors)`,
# `owners` the per-pass owners of the final instructions (xa-be-a64-own-chain), `dup-anchors` the slot
# xa-be-a64-ev-defs reads the duplicate anchors from (filled here, xa-be-a64-ev-dup-anchors).
def xa_be_a64_csp_bind_ev(ir_list, bind, xcmdata):
    afn = al_at(bind, 0)
    v = xa_air_list_to_vec(ir_list)
    n = al_len(v)
    sp = xa_be_a64_ev_split(al_at(bind, 5), -1, -1, None, None, None, None)
    ev = xa_air_list_to_vec(head(sp))
    pos = xa_be_a64_ev_pos_map(al_at(bind, 3), 0, {})
    evo = xa_air_list_to_vec(tail(sp))
    own0 = xa_be_a64_ev_sw_prefix(v, al_at(bind, 10), ev, evo)
    bl_m = xa_be_a64_ev_blk_lbls(al_at(bind, 9), al_at(bind, 3), {})
    own0a = xa_be_a64_ev_force_lbls(ir_list, xa_be_a64_ev_late_pro(own0, None, None), bl_m, None)
    own0b = xa_be_a64_ev_stubs(ir_list, own0a, None, None, None, xa_be_a64_ev_br_owners(ir_list, own0a, {}))
    own2 = xa_be_a64_ev_final_owners(v, ir_list, own0b, pos)
    own = xa_be_a64_ev_dup_check(v, xa_be_a64_ev_call_own(v, own2, afn, al_at(bind, 4), 0, n), 0, n, None)
    kv = xa_be_a64_ev_keys(own, pos, 0, n, None)
    runs = xa_be_a64_ev_runs(own, kv, 0, n, 0, None)
    fp = xa_be_a64_csp_ev_frame(v)
    cr = xa_be_a64_ev_calls(v, 0, n, own, kv, afn, al_at(bind, 1), runs, al_at(bind, 4), {}, None, None)
    seq = xa_be_a64_ev_seq(runs, afn, n, None, 0, {}, None)
    imap = xa_be_a64_ev_seq_text(seq, afn, runs, None)
    sp_2 = xa_be_a64_csp_ev_spans(v, 0, n, None, None, None)
    sites = xa_be_a64_ev_sites(v, sp_2, n, head(fp), tail(cr), xa_be_a64_csp_ev_sites(v, sp_2, 0, n, head(fp), None, xa_be_a64_ev_ordinary(tail(cr), {})))
    csp = xa_cat5(
        xa_cat4("(csp-v1 ", str(head(fp)), " ", str(tail(fp))),
        xa_cat4(" (imap (fn ", xa_ir_sexp_esc(str(xa_air_fn_name(afn))), ")", xa_join_rev(imap)),
        xa_cat3(
            ") (def",
            xa_join_rev(xa_be_a64_ev_param_defs(afn, 0, bind, xa_be_a64_ev_defs(xa_be_a64_ev_sel_runs(seq, None, None), v, afn, tail(cr), None, map_put(bind, 11, xa_be_a64_ev_dup_anchors(v, own, afn, 0, n, {}))))),
            ") (use) (calls"
        ),
        xa_join_chunks(head(cr)),
        xa_cat3(")", xa_join_rev(sites), ")")
    )
    t2 = xa_be_a64_tier2_dump_ev(afn, ir_list)
    ro = (
        xa_be_a64_t2_fmt_rodata(ir_list, xcmdata)
        if ((not al_equal(t2, "")) and (xa_be_a64_tier2_out_bytes(afn) > 0))
        else ""
    )
    return (" (ev 1 " + (csp + (")" if al_equal(t2, "") else (" " + (t2 + (ro + ")"))))))

