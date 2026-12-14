# [Alien pure view (python) | 81 fns, 0 structs | 14 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Verify lowered SSA argument types match the exact expected native ABI parameter types.
# local
def xa_acr_c_asm_args_match(args, types, table):
    if (args is None):
        return al_bool((types is None))
    elif (types is None):
        return None
    elif al_equal(xa_air_v_op_type(head(args), table), head(types)):
        return xa_acr_c_asm_args_match(tail(args), tail(types), table)
    else:
        return None

# Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
# local
def xa_acr_c_asm_sig_ok(args, rets, table, roots_m):
    root = xa_sb_get_val(xa_air_v_callee_name(args), roots_m)
    return (
        True
        if (root is None)
        else (
            xa_acr_c_asm_args_match(tail(args), nth(1, root), table)
            if al_equal(nth(2, root), rets)
            else None
        )
    )

# Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
# local
def xa_acr_c_check_asm_insts(is_, i, n, table, roots_m):
    if (i >= n):
        return True
    else:
        ins = xa_air_v_inst_at(is_, i)
        op = xa_air_inst_op(ins)
        if (al_truthy(xa_air_v_any_call_op_p(op)) and
            (not al_truthy(xa_acr_c_asm_sig_ok(xa_air_inst_args(ins), xa_acr_param_types(xa_air_inst_dsts(ins), None), table, roots_m)))):
            raise RuntimeError(("acr-compile: ASM call signature mismatch: " + xa_air_v_callee_name(xa_air_inst_args(ins))))
        else:
            return xa_acr_c_check_asm_insts(is_, al_wrap((i + 1)), n, table, roots_m)

# Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
# local
def xa_acr_c_check_asm_blocks(bs, i, n, table, rets, roots_m):
    if (i >= n):
        return True
    else:
        b = xa_air_v_blk_at(bs, i)
        is_ = xa_air_blk_insts(b)
        term = xa_air_blk_term(b)
        op = xa_air_term_op(term)
        xa_acr_c_check_asm_insts(is_, 0, xa_air_v_ninsts(is_), table, roots_m)
        if ((al_equal(op, "tailcall.rt") or al_equal(op, "tailcall") or al_equal(op, "tailcall.u")) and
            (not al_truthy(xa_acr_c_asm_sig_ok(xa_air_term_args(term), rets, table, roots_m)))):
            raise RuntimeError(("acr-compile: ASM tailcall signature mismatch: " + xa_air_v_callee_name(xa_air_term_args(term))))
        else:
            return xa_acr_c_check_asm_blocks(bs, al_wrap((i + 1)), n, table, rets, roots_m)

# Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
# local
def xa_acr_c_check_asm_calls_m(fs, roots_m):
    if (fs is None):
        return True
    else:
        f = head(fs)
        bs = xa_air_fn_blocks(f)
        xa_acr_c_check_asm_blocks(bs, 0, xa_air_v_nblks(bs), xa_air_fn_valtbl(f), xa_air_fn_rets(f), roots_m)
        return xa_acr_c_check_asm_calls_m(tail(fs), roots_m)

# Check every lowered optional runtime routine against declared handwritten ASM root signatures.
# local
def xa_acr_c_check_asm_calls(fs, roots):
    return xa_acr_c_check_asm_calls_m(fs, xa_acr_index_asm_roots(roots, {}))

# Optimize one compiled x86-64 user function IR list, matching stock non-sandbox -O2 peephole quality.
# local
def xa_acr_c_peephole(ir_list, cmod, o2_p):
    if (al_truthy(o2_p) or (xa_cmod_sandbox_p(cmod) is None)):
        return xa_peephole_o2(ir_list)
    else:
        return xa_peephole_for_mod(ir_list, cmod)

# Verify post-RA CFG directly on the numeric peephole output with exact TC-addressing mode r15-p.
# local
def xa_acr_c_verify_user_ir(fname, ir_list, jtbl_map, preempt_p, r15_p):
    if (preempt_p is None):
        return True
    else:
        vr = xa_acr_verify_post_ra_cfg_norm(fname, ir_list, jtbl_map, r15_p)
        if (pairp(vr) and al_truthy(head(vr))):
            return True
        else:
            raise RuntimeError(("acr-compile: post-RA CFG verification failed in " + fname))

# Conservative upper bound on the stack bytes one compiled x86-64 function claims below its entry rsp: the return
# address plus every push / push-i, `sub rsp, +k`, `add rsp, -k`, `lea rsp, [rsp - k]`, and 16 bytes for `and rsp`.
# Sizes the green-stack guard margin so no guarded entry can step a frame over the guard page (rt_acr_ensure_sched).
# local
def xa_acr_c_frame_bytes(ir_list, acc):
    if (ir_list is None):
        return acc
    else:
        ins = head(ir_list)
        op = (head(ins) if pairp(ins) else -1)
        add = (lambda __xar_k: (8 if al_equal(__xar_k, 18) or al_equal(__xar_k, 20) else ((lambda k: (k if (al_equal(nth(1, ins), 4) and numberp(k) and (k > 0)) else 0))(nth(2, ins)) if al_equal(__xar_k, 12) else ((
            lambda k:
                ((0 - k) if (al_equal(nth(1, ins), 4) and numberp(k) and (k < 0)) else 0)
        )(nth(2, ins)) if al_equal(__xar_k, 11) else ((
            lambda k:
                (
                    (0 - k)
                    if (al_equal(nth(1, ins), 4) and al_equal(nth(2, ins), 4) and numberp(k) and (k < 0))
                    else 0
                )
        )(nth(3, ins)) if al_equal(__xar_k, 14) else ((16 if al_equal(nth(1, ins), 4) else 0) if al_equal(__xar_k, 31) else 0))))))(op)
        return xa_acr_c_frame_bytes(tail(ir_list), (acc + add))

# Larger of the running maximum frame claim `mf` and the claim of one compiled function IR list.
# local
def xa_acr_c_max_frame(mf, ir_list):
    fb = xa_acr_c_frame_bytes(ir_list, 8)
    if (fb > mf):
        return fb
    else:
        return mf

# Compile and check one function with a pre-allocated RA target before handing IR to either assembler path.
# local
def xa_acr_c_compile_one(afn, fn_lbl_map, data_map, cmod, o2_p, preempt_p, target):
    old_data = xa_cmod_xcmdata(cmod)
    res = xa_be_x64_compile_fn_with_tgt(
        afn,
        fn_lbl_map,
        data_map,
        cmod,
        None,
        al_bool((not (xa_cmod_sandbox_p(cmod) is None))),
        target
    )
    if al_truthy(xa_air_err_p(res)):
        raise RuntimeError(tail(res))
    else:
        payload = tail(res)
        new_cmod = nth(1, payload)
        opt0 = xa_acr_c_peephole(head(payload), new_cmod, o2_p)
        opt = (xa_acr_inline_poll_x64(opt0, xa_air_fn_name(afn), None) if al_truthy(preempt_p) else opt0)
        jtbl_map = (
            xa_acr_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, {})
            if al_truthy(preempt_p)
            else None
        )
        xa_acr_c_verify_user_ir(xa_air_fn_name(afn), (opt if (xa_cmod_xcmdbg(new_cmod) is None) else xa_acr_c_drop_dbg_lbls(opt, None)), jtbl_map, preempt_p, None)
        return cons(opt, xa_par_reset_code(new_cmod))

# `-g` IR without its zero-size `xdbg_*` statement labels, which encode no bytes and no instruction targets, so the
# post-RA CFG verifier checks exactly the machine code of the ordinary build instead of treating each one as an entry.
# local
def xa_acr_c_drop_dbg_lbls(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        return xa_acr_c_drop_dbg_lbls(tail(xs), (
            acc
            if (pairp(ins) and
                al_equal(head(ins), 0) and
                stringp(nth(1, ins)) and
                al_num_eq(string_find(nth(1, ins), "xdbg_", 0), 0))
            else cons(ins, acc)
        ))

# Stream checked non-top user definitions sequentially, retaining their maximum frame claim.
# local
def xa_acr_c_compile_user_fns_seq(funcs, fn_lbl_map, data_map, cmod, o2_p, preempt_p, target, sst, mf):
    if (funcs is None):
        return [cmod, sst, mf]
    else:
        r = xa_acr_c_compile_one(head(funcs), fn_lbl_map, data_map, cmod, o2_p, preempt_p, target)
        ir = head(r)
        return xa_acr_c_compile_user_fns_seq(tail(funcs), fn_lbl_map, data_map, tail(r), o2_p, preempt_p, target, xa_stream_add_fn_ir(ir, 4194304, sst), xa_acr_c_max_frame(mf, ir))

# Compile, verify post-RA CFG, and stream one parallel worker's chunk of ACR user functions.
# local
def xa_acr_c_par_compile_user_loop(funcs, fn_lbl_map, data_map, mod, o2_p, preempt_p, target, sst, sdefs, mf):
    if (funcs is None):
        return [mod, sst, sdefs, mf]
    else:
        r = xa_acr_c_compile_one(head(funcs), fn_lbl_map, data_map, mod, o2_p, preempt_p, target)
        opt = head(r)
        nmod = tail(r)
        streamed = xa_par_stream_fn(opt, sst, sdefs)
        return xa_acr_c_par_compile_user_loop(tail(funcs), fn_lbl_map, data_map, nmod, o2_p, preempt_p, target, head(streamed), tail(streamed), xa_acr_c_max_frame(mf, opt))

# Push bytes s[0..i] in reverse order onto acc so reversing acc places the last byte first in reverse cacc order.
# local
def xa_acr_c_push_str_pk_rev(s, i, acc):
    if (i < 0):
        return acc
    else:
        return xa_acr_c_push_str_pk_rev(s, al_wrap((i - 1)), cons(xa_pk1(al_at(s, i)), acc))

# Expand raw string chunks (opcode 48 ascii) in reverse code accumulator cacc into packed xa-pk1 fixnums
# for xa-par-pack-cacc without modifying stock xa_comp_mod.
# local
def xa_acr_c_norm_cacc_strs(cacc, acc):
    if (cacc is None):
        return reverse(acc)
    else:
        el = head(cacc)
        if stringp(el):
            return xa_acr_c_norm_cacc_strs(tail(cacc), xa_acr_c_push_str_pk_rev(el, al_wrap((al_len(el) - 1)), acc))
        else:
            return xa_acr_c_norm_cacc_strs(tail(cacc), cons(el, acc))

# Parallel x86-64 ACR user codegen worker returning a 16-byte-aligned packed chunk plus its max frame claim.
def xa_acr_c_par_compile_user_chunk(task):
    base_id = nth(0, task)
    chunk_funcs = nth(1, task)
    mod1b = nth(2, task)
    fn_lbl_map = nth(3, task)
    data_map = nth(4, task)
    o2_p = nth(5, task)
    preempt_p = nth(6, task)
    m0 = xa_cmod_upd(
        mod1b,
        _code,
        None,
        _cold,
        None,
        _id,
        base_id,
        _lams,
        None,
        _symord,
        None,
        _strord,
        None,
        _bigord,
        None,
        _quos,
        None,
        _data,
        None
    )
    target = xa_air_ra_target_x64()
    res = xa_acr_c_par_compile_user_loop(chunk_funcs, fn_lbl_map, data_map, m0, o2_p, preempt_p, target, xa_stream_new(0, None), None, 0)
    mf_mod = nth(0, res)
    csst = nth(1, res)
    sdefs = nth(2, res)
    chunk_mf = nth(3, res)
    cpos0 = head(csst)
    cpad = xa_align32_pad(cpos0)
    cpos = al_wrap((cpos0 + cpad))
    cacc = xa_acr_c_norm_cacc_strs(xa_push_nops(cpad, nth(2, csst)), None)
    packed = xa_par_pack_cacc(cacc, 0, None, None)
    return [
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        sdefs,
        xa_cmod_xcmcold(mf_mod),
        xa_cmod_xcmsymord(mf_mod),
        xa_cmod_xcmstrord(mf_mod),
        xa_cmod_xcmbigord(mf_mod),
        xa_cmod_xcmquos(mf_mod),
        xa_cmod_xcmdata(mf_mod),
        chunk_mf
    ]

# Fold the maximum frame byte claim across all parallel x86-64 worker chunk results.
# local
def xa_acr_c_fold_chunk_mf(res_vec, i, n, mf):
    if (i >= n):
        return mf
    else:
        cmf = nth(11, al_at(res_vec, i))
        return xa_acr_c_fold_chunk_mf(res_vec, al_wrap((i + 1)), n, (cmf if (cmf > mf) else mf))

# Compile and post-RA verify non-top user functions using parallel pmap-vec workers when >= 16 functions exist.
# local
def xa_acr_c_compile_user_fns(funcs, mod_data, fn_lbl_map, data_map, cmod, o2_p, preempt_p, sst, mf):
    n_fns = xa_list_len(funcs)
    if ((n_fns >= 16) and (xa_cmod_sandbox_p(cmod) is None)):
        cmodp = xa_air_preintern_data_loop(mod_data, cmod)
        cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp))
        nworkers = (8 if (n_fns >= 32) else 4)
        id0 = xa_cmod_xcmid(cmodp)
        tasks = xa_air_split_chunks_rr(funcs, nworkers, id0, 10000000, cmodw, fn_lbl_map, data_map, o2_p, preempt_p)
        res_vec = pmap_vec(xa_acr_c_par_compile_user_chunk, tasks)
        mf1 = xa_acr_c_fold_chunk_mf(res_vec, 0, al_len(res_vec), mf)
        pos0 = head(sst)
        pad0 = xa_align32_pad(pos0)
        pos0a = al_wrap((pos0 + pad0))
        acc0a = xa_push_nops(pad0, nth(2, sst))
        merged = xa_par_merge_chunks_opts(
            res_vec,
            0,
            cmodp,
            4194304,
            pos0a,
            nth(1, sst),
            acc0a,
            xa_cmod_xcmcold(cmodp),
            xa_cmod_xcmsyms(cmodp),
            xa_cmod_xcmsymord(cmodp),
            xa_cmod_xcmstrs(cmodp),
            xa_cmod_xcmstrord(cmodp),
            xa_cmod_xcmbigs(cmodp),
            xa_cmod_xcmbigord(cmodp),
            xa_cmod_xcmquos(cmodp),
            xa_cmod_xcmdata(cmodp),
            True
        )
        return [head(merged), tail(merged), mf1]
    else:
        return xa_acr_c_compile_user_fns_seq(funcs, fn_lbl_map, data_map, cmod, o2_p, preempt_p, xa_air_ra_target_x64(), sst, mf)

# Compile shaken optional ACR runtime routines in parallel via pmap-vec when >= 16 routines survive.
# local
def xa_acr_c_compile_opt_fns(opt_fns, opt_data, merged_lbls, opt_dm, cmod0d, sst2):
    n_opt = xa_list_len(opt_fns)
    if ((n_opt >= 16) and (xa_cmod_sandbox_p(cmod0d) is None)):
        cmodp = xa_air_preintern_data_loop(opt_data, cmod0d)
        cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp))
        nworkers = (8 if (n_opt >= 32) else 4)
        id0 = xa_cmod_xcmid(cmodp)
        tasks = xa_air_split_chunks_rr(opt_fns, nworkers, id0, 10000000, cmodw, merged_lbls, opt_dm, None, None)
        res_vec = pmap_vec(xa_air_par_compile_chunk, tasks)
        pos0 = head(sst2)
        pad0 = xa_align32_pad(pos0)
        pos0a = al_wrap((pos0 + pad0))
        acc0a = xa_push_nops(pad0, nth(2, sst2))
        return xa_par_merge_chunks_opts(
            res_vec,
            0,
            cmodp,
            4194304,
            pos0a,
            nth(1, sst2),
            acc0a,
            xa_cmod_xcmcold(cmodp),
            xa_cmod_xcmsyms(cmodp),
            xa_cmod_xcmsymord(cmodp),
            xa_cmod_xcmstrs(cmodp),
            xa_cmod_xcmstrord(cmodp),
            xa_cmod_xcmbigs(cmodp),
            xa_cmod_xcmbigord(cmodp),
            xa_cmod_xcmquos(cmodp),
            xa_cmod_xcmdata(cmodp),
            True
        )
    else:
        return xa_air_compile_fns_loop(opt_fns, merged_lbls, opt_dm, cmod0d, None, sst2)

# Collect sequential top-init IR while retaining its contribution to the frame guard.
# local
def xa_acr_c_compile_top_fns(funcs, fn_lbl_map, data_map, cmod, o2_p, preempt_p, target, acc, mf):
    if (funcs is None):
        return [cmod, reverse(acc), mf]
    else:
        r = xa_acr_c_compile_one(head(funcs), fn_lbl_map, data_map, cmod, o2_p, preempt_p, target)
        ir = head(r)
        return xa_acr_c_compile_top_fns(tail(funcs), fn_lbl_map, data_map, tail(r), o2_p, preempt_p, target, cons(ir, acc), xa_acr_c_max_frame(mf, ir))

# Rewrite the normalized ACR .data so the quad after (label "acr_max_frame") holds `mf`; fails closed when the
# label or its quad is missing (the runtime would otherwise size the guard margin for a zero-byte frame).
# local
def xa_acr_c_patch_max_frame(xs, mf, acc):
    if (xs is None):
        raise RuntimeError("acr-compile: acr_max_frame missing from the ACR runtime .data")
    elif (pairp(head(xs)) and
        al_equal(head(head(xs)), 0) and
        al_equal(nth(1, head(xs)), "acr_max_frame")):
        if (pairp(tail(xs)) and pairp(head(tail(xs))) and al_equal(head(head(tail(xs))), 46)):
            return xa_append_fast(reverse(acc), cons(head(xs), cons([46, mf], tail(tail(xs)))))
        else:
            raise RuntimeError("acr-compile: acr_max_frame is not followed by a quad")
    else:
        return xa_acr_c_patch_max_frame(tail(xs), mf, cons(head(xs), acc))

# Return the 13-byte x86-64 prefetch sequence warming incoming stack frame and TC lines behind wrgsbase:
# prefetcht0 (%rsi) [0F 18 0E], prefetcht0 (%rdx) [0F 18 0A], prefetcht0 0x1e000(%rdx) [0F 18 8A 00 E0 01 00].
# local
def xa_acr_c_switch_prefetch_bytes():
    return bytes_concat(
        [
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(14),
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(10),
            bytes_byte(15),
            bytes_byte(24),
            bytes_byte(138),
            bytes_u32(122880)
        ]
    )

# Inject prefetcht0 hints right before the first (push 5) inside rt_acr_ctx_switch (post-validation, pre-wrgsbase).
# Matches both numeric (xa-op-id) and string opcodes; fails closed if rt_acr_ctx_switch or its prologue push is missing.
# local
def xa_acr_c_patch_switch_loop(xs, in_sw, done, acc):
    if (xs is None):
        if al_truthy(done):
            return reverse(acc)
        else:
            raise RuntimeError("acr-compile: rt_acr_ctx_switch prologue missing for prefetch injection")
    elif ((not al_truthy(done)) and
        (al_equal(head(xs), [xa_op_id("label"), "rt_acr_ctx_switch"]) or
            al_equal(head(xs), ["label", "rt_acr_ctx_switch"]))):
        return xa_acr_c_patch_switch_loop(tail(xs), True, None, cons(head(xs), acc))
    elif (al_truthy(in_sw) and
        (not al_truthy(done)) and
        (al_equal(head(xs), [xa_op_id("push"), 5]) or al_equal(head(xs), ["push", 5]))):
        return xa_acr_c_patch_switch_loop(tail(xs), None, True, cons(head(xs), cons([xa_op_id("ascii"), xa_acr_c_switch_prefetch_bytes()], acc)))
    else:
        return xa_acr_c_patch_switch_loop(tail(xs), in_sw, done, cons(head(xs), acc))

# Apply the x86-64 rt_acr_ctx_switch prefetch transform to an ACR handwritten ASM IR list.
# local
def xa_acr_c_patch_switch_ir(asm_ir):
    return xa_acr_c_patch_switch_loop(asm_ir, None, None, None)

# Build an Alien-S statement storing worker w's approximate stealable Split Chase-Lev deque length into out-sym
# (max(0, load-acq(stc+128000 [CL_SPLIT]) - load-acq(stc+127936 [CL_TOP])); 0 when stc is null).
def xa_acr_cl_len_set_form(w_sym, out_sym):
    return [sym("let"), [[sym("cl_ls"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), w_sym], 48]]], [sym("if"), [sym("=="), sym("cl_ls"), 0], [sym("set!"), out_sym, 0], [sym("let"), [[sym("cl_ld"), sym("i64"), [sym("-"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ls"), 128000]], 0], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ls"), 127936]], 0]]]], [sym("set!"), out_sym, [sym("if"), [sym(">"), sym("cl_ld"), 0], sym("cl_ld"), 0]]]]]

# Build an Alien-S statement storing worker w's exact owner-side Split Chase-Lev depth (bottom - top) into out-sym.
# Owner-only: reads CL_BOT (+128064) and refreshes CL_CTOP (+128072) only when non-empty.
def xa_acr_cl_owner_depth_form(w_sym, out_sym):
    return [sym("let*"), [[sym("cl_ds"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 48]], [sym("cl_db"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ds"), 128064]], 0]], [sym("cl_dc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ds"), 128072]], 0]]], [sym("if"), [sym("<="), sym("cl_db"), sym("cl_dc")], [sym("set!"), out_sym, 0], [sym("let"), [[sym("cl_dt"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ds"), 127936]], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ds"), 128072]], 0, sym("cl_dt")], [sym("set!"), out_sym, [sym("if"), [sym(">"), sym("cl_db"), sym("cl_dt")], [sym("-"), sym("cl_db"), sym("cl_dt")], 0]]]]]

# Build an Alien-S form setting empty-sym to 1 iff owner worker w's Split Chase-Lev deque is empty.
# Uses owner-private CL_BOT (+128064) and CL_CTOP (+128072) for a zero-atomic fast check.
def xa_acr_cl_owner_empty_form(w_sym, empty_sym):
    return [sym("let*"), [[sym("cl_es"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 48]], [sym("cl_eb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 128064]], 0]], [sym("cl_ec"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 128072]], 0]]], [sym("if"), [sym("<="), sym("cl_eb"), sym("cl_ec")], [sym("set!"), empty_sym, 1], [sym("if"), [sym(">"), sym("cl_eb"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 128000]], 0]], [sym("set!"), empty_sym, 0], [sym("let"), [[sym("cl_et"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 127936]], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_es"), 128072]], 0, sym("cl_et")], [sym("set!"), empty_sym, [sym("if"), [sym("<="), sym("cl_eb"), sym("cl_et")], 1, 0]]]]]]

# Build an Alien-S owner push into worker w's 256-slot Split Chase-Lev deque (sched TC +127936 CL_TOP, +128000
# CL_SPLIT, +128064 CL_BOT, +128072 CL_CTOP, +128128 CL_BUF[256]). When pub-all-p is set or any peer worker is
# idle (acr_idle_sleepers/acr_idle_nappers != 0), publishes CL_SPLIT = CL_BOT immediately via store-rel; otherwise
# keeps up to 8 items private for zero-fence pops. Spills to locked FIFO rt_acr_runq_push_locked when full (256).
def xa_acr_cl_push_ex_form(w_sym, act_sym, held_lock_p, pub_all_p):
    return [sym("let*"), [[sym("cl_ps"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 48]], [sym("cl_pb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128064]], 0]], [sym("cl_pt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128072]], 0]]], [sym("if"), [sym(">="), [sym("-"), sym("cl_pb"), sym("cl_pt")], 256], [sym("progn"), [sym("set!"), sym("cl_pt"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 127936]], 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128072]], 0, sym("cl_pt")]]], [sym("if"), [sym("<"), [sym("-"), sym("cl_pb"), sym("cl_pt")], 256], [sym("let"), [[sym("cl_nb"), sym("i64"), [sym("+"), sym("cl_pb"), 1]], [sym("cl_sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128000]], 0]]], [sym("storex"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128128]], [sym("and"), sym("cl_pb"), 255], 8, 0, act_sym], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128064]], 0, sym("cl_nb")], (
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128000]], 0, sym("cl_nb")]
        if al_truthy(pub_all_p)
        else [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0], 0]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128000]], 0, sym("cl_nb")], [sym("if"), [sym(">="), [sym("-"), sym("cl_nb"), sym("cl_sp")], 16], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ps"), 128000]], 0, [sym("-"), sym("cl_nb"), 8]]]]
    )], (
        [sym("call-void"), "rt_acr_runq_push_locked", w_sym, act_sym]
        if al_truthy(held_lock_p)
        else [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), w_sym], 0, 1], 0], [sym("call-void"), "rt_spin_lock", w_sym]], [sym("call-void"), "rt_acr_runq_push_locked", w_sym, act_sym], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), w_sym], 0, 0]]
    )]]

# Build an Alien-S owner push into worker w's Split Chase-Lev deque (publishes immediately when any peer is idle).
def xa_acr_cl_push_form(w_sym, act_sym, held_lock_p):
    return xa_acr_cl_push_ex_form(w_sym, act_sym, held_lock_p, None)

# Build an Alien-S owner push that unconditionally publishes CL_SPLIT = CL_BOT (delivery wakes & stolen remainders).
def xa_acr_cl_push_pub_form(w_sym, act_sym, held_lock_p):
    return xa_acr_cl_push_ex_form(w_sym, act_sym, held_lock_p, True)

# Build an Alien-S Split Chase-Lev owner LIFO pop into out-sym (0 if empty).
# Private fast path (CL_BOT > CL_SPLIT): zero fence, zero lock, zero CAS (~2 ns), publishing any remaining private
# items immediately if an idle peer appeared. Split boundary (CL_BOT == CL_SPLIT): reclaims at most 1 item while
# any peer is idle (leaving the rest public for thieves), or up to 8 items when all workers are busy.
def xa_acr_cl_pop_bottom_form(w_sym, out_sym):
    return [sym("let*"), [[sym("cl_bs"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 48]], [sym("cl_b0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064]], 0]], [sym("cl_s0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000]], 0]]], [sym("if"), [sym(">"), sym("cl_b0"), sym("cl_s0")], [sym("let"), [[sym("cl_b"), sym("i64"), [sym("-"), sym("cl_b0"), 1]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064]], 0, sym("cl_b")], [sym("set!"), out_sym, [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128128]], [sym("and"), sym("cl_b"), 255], 8, 0]], [sym("if"), [sym("and"), [sym(">"), sym("cl_b"), sym("cl_s0")], [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0], 0]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000]], 0, sym("cl_b")]]], [sym("if"), [sym(">"), sym("cl_s0"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128072]], 0]], [sym("let*"), [[sym("cl_av"), sym("i64"), [sym("-"), sym("cl_s0"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128072]], 0]]], [sym("cl_idle"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0], 0]], 1, 0]], [sym("cl_tk0"), sym("i64"), [sym("shr"), [sym("+"), sym("cl_av"), 1], 1]], [sym("cl_tk"), sym("i64"), [sym("if"), [sym("!="), sym("cl_idle"), 0], 1, [sym("if"), [sym("<"), sym("cl_tk0"), 1], 1, [sym("if"), [sym(">"), sym("cl_tk0"), 8], 8, sym("cl_tk0")]]]], [sym("cl_ns"), sym("i64"), [sym("-"), sym("cl_s0"), sym("cl_tk")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000]], 0, sym("cl_ns")], [sym("fence")], [sym("let"), [[sym("cl_t"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 127936]], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128072]], 0, sym("cl_t")], [sym("if"), [sym("<"), sym("cl_t"), sym("cl_ns")], [sym("let"), [[sym("cl_p"), sym("i64"), [sym("-"), sym("cl_s0"), 1]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064]], 0, sym("cl_p")], [sym("set!"), out_sym, [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128128]], [sym("and"), sym("cl_p"), 255], 8, 0]]], [sym("if"), [sym("<"), sym("cl_t"), [sym("-"), sym("cl_s0"), 1]], [sym("let"), [[sym("cl_p"), sym("i64"), [sym("-"), sym("cl_s0"), 1]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000]], 0, [sym("+"), sym("cl_t"), 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064]], 0, sym("cl_p")], [sym("set!"), out_sym, [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128128]], [sym("and"), sym("cl_p"), 255], 8, 0]]], [sym("if"), [sym("=="), sym("cl_t"), [sym("-"), sym("cl_s0"), 1]], [sym("let"), [[sym("cl_a"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128128]], [sym("and"), sym("cl_t"), 255], 8, 0]]], [sym("let-mv"), [[sym("_cl_o"), sym("i64")], [sym("cl_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 127936]], 0, sym("cl_t"), [sym("+"), sym("cl_t"), 1]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000]], 0, [sym("+"), sym("cl_t"), 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064]], 0, [sym("+"), sym("cl_t"), 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128072]], 0, [sym("+"), sym("cl_t"), 1]], [sym("if"), sym("cl_ok"), [sym("progn"), [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), w_sym], 152], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 130304]], 0], 0]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), w_sym], 160, 1]], [sym("set!"), out_sym, sym("cl_a")]]]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128000]], 0, sym("cl_t")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_bs"), 128064]], 0, sym("cl_t")]]]]]]]]]]

# Build an Alien-S Split Chase-Lev owner FIFO pop from CL_TOP into out-sym (0 if empty).
# Publishes any private items when public is empty so FIFO fairness never stalls behind private slots.
def xa_acr_cl_pop_top_form(w_sym, out_sym):
    return [sym("let*"), [[sym("cl_ts"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 48]], [sym("cl_tb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128064]], 0]]], [sym("if"), [sym(">"), sym("cl_tb"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128072]], 0]], [sym("let"), [[sym("cl_sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128000]], 0]]], [sym("if"), [sym("and"), [sym("<"), sym("cl_sp"), sym("cl_tb")], [sym("<="), sym("cl_sp"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 127936]], 0]]], [sym("progn"), [sym("set!"), sym("cl_sp"), sym("cl_tb")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128000]], 0, sym("cl_sp")]]], [sym("while"), [sym("=="), 1, 1], [sym("let"), [[sym("cl_tt"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 127936]], 0]]], [sym("if"), [sym(">="), sym("cl_tt"), sym("cl_sp")], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128072]], 0, sym("cl_tt")], [sym("if"), [sym("<"), sym("cl_sp"), sym("cl_tb")], [sym("progn"), [sym("set!"), sym("cl_sp"), sym("cl_tb")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128000]], 0, sym("cl_sp")], [sym("continue")]]], [sym("break")]]], [sym("let"), [[sym("cl_ta"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128128]], [sym("and"), sym("cl_tt"), 255], 8, 0]]], [sym("let-mv"), [[sym("_cl_to"), sym("i64")], [sym("cl_tok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 127936]], 0, sym("cl_tt"), [sym("+"), sym("cl_tt"), 1]], [sym("if"), sym("cl_tok"), [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 128072]], 0, [sym("+"), sym("cl_tt"), 1]], [sym("if"), [sym("and"), [sym("=="), [sym("+"), sym("cl_tt"), 1], sym("cl_tb")], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), w_sym], 152], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cl_ts"), 130304]], 0], 0]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), w_sym], 160, 1]], [sym("set!"), out_sym, sym("cl_ta")], [sym("break")]]]]]]]]]]

# Build an Alien-S form flushing worker w's batched load delta (tc+127576) and Chase-Lev stolen-out count
# (tc+127944) into w+56 while holding w.lock.
def xa_acr_cl_flush_load_locked_form(w_sym, tc_sym):
    return [sym("let"), [[sym("cl_ld"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 127576]], 0]], [sym("cl_so"), sym("i64"), [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 127944]], 0], 0], [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 127944]], 0, 0], 0]]], [sym("if"), [sym("or"), [sym("!="), sym("cl_ld"), 0], [sym("!="), sym("cl_so"), 0]], [sym("progn"), [sym("if"), [sym("!="), sym("cl_ld"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 127576]], 0, 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 56, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 56], [sym("-"), sym("cl_ld"), sym("cl_so")]]]]]]

# Build an Alien-S form (caller holds w.lock and MUST release w.lock via this form!) that pops 1 FIFO actor
# when servicing an I/O-woken batch (streak > 0 or cl_hd+128 != 0, keeping subsequent I/O actors in w+8 for
# 1-atomic strict-FIFO park_wait_io handoffs), else detaches w+8 in O(1) when w+152 <= available Split Chase-Lev
# room (~5 ns locked, zero actor cache misses inside w.lock) or unlinks a bounded 16-actor prefix otherwise.
def xa_acr_cl_drain_ovf_unlock_form(w_sym, tc_sym, act_sym):
    return [sym("let"), [[sym("cl_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 8]], [sym("cl_ovf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 152]], [sym("cl_b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 128064]], 0]], [sym("cl_t"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 127936]], 0]], [sym("cl_batch"), sym("i64"), 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 128072]], 0, sym("cl_t")], [sym("if"), [sym("!="), sym("cl_hd"), 0], [sym("if"), [sym("or"), [sym(">"), sym("streak"), 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 128], 0]], [sym("let"), [[sym("cl_nx0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 56, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 8, sym("cl_nx0")], [sym("if"), [sym("=="), sym("cl_nx0"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 16, 0]], [sym("call-void"), "rt_acr_runq_dec_locked", w_sym, 1], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), w_sym], 0, 0], [sym("set!"), act_sym, sym("cl_hd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 16, 1]], [sym("let"), [[sym("cl_room"), sym("i64"), [sym("-"), 256, [sym("-"), sym("cl_b"), sym("cl_t")]]]], [sym("if"), [sym("and"), [sym(">"), sym("cl_ovf"), 0], [sym("<="), sym("cl_ovf"), sym("cl_room")]], [sym("progn"), [sym("set!"), sym("cl_batch"), sym("cl_hd")], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 8, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 16, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 152, 0], [sym("if"), [sym("and"), [sym("=="), sym("cl_ovf"), 1], [sym("<="), sym("cl_b"), sym("cl_t")], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 130304]], 0], 0]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), w_sym], 160, 1]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), w_sym], 0, 0]], [sym("let"), [[sym("cl_lim"), sym("i64"), [sym("if"), [sym(">"), sym("cl_room"), 16], 16, sym("cl_room")]], [sym("cl_cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 56]], [sym("cl_dr"), sym("i64"), 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 56, 0], [sym("set!"), act_sym, sym("cl_hd")], [sym("while"), [sym("and"), [sym("!="), sym("cl_cur"), 0], [sym("<"), sym("cl_dr"), sym("cl_lim")]], [sym("let"), [[sym("cl_nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_cur")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_cur")], 56, 0], [sym("storex"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 128128]], [sym("and"), [sym("+"), sym("cl_b"), sym("cl_dr")], 255], 8, 0, sym("cl_cur")], [sym("set!"), sym("cl_dr"), [sym("+"), sym("cl_dr"), 1]], [sym("set!"), sym("cl_cur"), sym("cl_nx")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 8, sym("cl_cur")], [sym("if"), [sym("=="), sym("cl_cur"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 16, 0]], [sym("let"), [[sym("cl_rem"), sym("i64"), [sym("-"), sym("cl_ovf"), [sym("+"), sym("cl_dr"), 1]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), w_sym], 152, [sym("if"), [sym(">"), sym("cl_rem"), 0], sym("cl_rem"), 0]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), w_sym], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_hd")], 16, 1], [sym("if"), [sym(">"), sym("cl_dr"), 0], [sym("let"), [[sym("cl_nb"), sym("i64"), [sym("+"), sym("cl_b"), sym("cl_dr")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 128064]], 0, sym("cl_nb")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 128000]], 0, sym("cl_nb")], [sym("fence")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", w_sym]]]]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), w_sym], 0, 0]], [sym("if"), [sym("!="), sym("cl_batch"), 0], [sym("let"), [[sym("cl_cur2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_batch")], 56]], [sym("cl_dr2"), sym("i64"), 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_batch")], 56, 0], [sym("set!"), act_sym, sym("cl_batch")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_batch")], 16, 1], [sym("while"), [sym("!="), sym("cl_cur2"), 0], [sym("let"), [[sym("cl_nx2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_cur2")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_cur2")], 56, 0], [sym("storex"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 128128]], [sym("and"), [sym("+"), sym("cl_b"), sym("cl_dr2")], 255], 8, 0, sym("cl_cur2")], [sym("set!"), sym("cl_dr2"), [sym("+"), sym("cl_dr2"), 1]], [sym("set!"), sym("cl_cur2"), sym("cl_nx2")]]], [sym("if"), [sym(">"), sym("cl_dr2"), 0], [sym("let"), [[sym("cl_nb2"), sym("i64"), [sym("+"), sym("cl_b"), sym("cl_dr2")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 128064]], 0, sym("cl_nb2")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), tc_sym, 128000]], 0, sym("cl_nb2")], [sym("fence")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", w_sym]]]]]]]

# Build an Alien-S lock-free Split Chase-Lev steal loop from victim's public [CL_TOP .. CL_SPLIT) into thief w
# (zero victim.lock, zero w.lock). Steals up to clamp(v_cl / 2, 1, 16) actors via single-element cas(CL_TOP, t, t+1).
def xa_acr_cl_steal_victim_form(w_sym, wid_sym, victim_sym, v_stc_sym, v_cl_sym, snap_sym):
    return [sym("let*"), [[sym("cl_want"), sym("i64"), [sym("shr"), v_cl_sym, 1]], [sym("cl_lim"), sym("i64"), [sym("if"), [sym("<"), sym("cl_want"), 1], 1, [sym("if"), [sym(">"), sym("cl_want"), 16], 16, sym("cl_want")]]], [sym("cl_got"), sym("i64"), 0], [sym("cl_fail"), sym("i64"), 0], [sym("cl_first"), sym("i64"), 0]], [sym("while"), [sym("and"), [sym("<"), sym("cl_got"), sym("cl_lim")], [sym("<"), sym("cl_fail"), 3]], [sym("let"), [[sym("cl_st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), v_stc_sym, 127936]], 0]]], [sym("fence")], [sym("let"), [[sym("cl_ss"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), v_stc_sym, 128000]], 0]]], [sym("if"), [sym(">="), sym("cl_st"), sym("cl_ss")], [sym("break")]], [sym("let"), [[sym("cl_sa"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), [sym("+"), v_stc_sym, 128128]], [sym("and"), sym("cl_st"), 255], 8, 0]]], [sym("let-mv"), [[sym("_cl_so"), sym("i64")], [sym("cl_sok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("+"), v_stc_sym, 127936]], 0, sym("cl_st"), [sym("+"), sym("cl_st"), 1]], [sym("if"), sym("cl_sok"), [sym("progn"), [sym("set!"), sym("cl_fail"), 0], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), v_stc_sym, 127944]], 0, 1], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cl_sa")], 8, wid_sym], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_sa")], 56, 0], [sym("if"), [sym("=="), sym("cl_first"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_sa")], 16, 1], [sym("set!"), sym("cl_first"), sym("cl_sa")]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_sa")], 16, 0], xa_acr_cl_push_pub_form(w_sym, sym("cl_sa"), None)]], [sym("set!"), sym("cl_got"), [sym("+"), sym("cl_got"), 1]]], [sym("set!"), sym("cl_fail"), [sym("+"), sym("cl_fail"), 1]]]]]]]], [sym("if"), [sym("!="), sym("cl_first"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), snap_sym], 8, 0], [sym("let"), [[sym("cl_ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), w_sym], 48], 127576]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cl_ldp")], 0, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cl_ldp")], 0], sym("cl_got")]]], [sym("if"), [sym(">"), sym("cl_got"), 1], [sym("call-void"), "rt_acr_wake_sleeping_peer", w_sym], [sym("if"), [sym("and"), [sym(">"), v_cl_sym, sym("cl_got")], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0]], [sym("call-void"), "rt_acr_signal_sleeping_peer", w_sym]]], [sym("ret"), sym("cl_first")]]]]

# Build the direct act -> next switch body inside rt_acr_park_wait_io (caller holds w.lock and verified
# next != 0, next != act, next+24 != 0, next+32 != 0, act+216 == 0). Releases w.lock on resume via w+96 = w - 64.
def xa_acr_cl_park_io_switch_form():
    return [
        sym("let"),
        [[sym("ntc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 5],
        [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("act")],
            120,
            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 120], 1]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122896]], 0, sym("w")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 16, 1],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122912]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122928]], 0, 0],
        [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("ntc"), 122880]],
            0,
            [
                sym("if"),
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("next")], 192], 2],
                0,
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slice_budget"]], 0]
            ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88, sym("next")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 96, [sym("-"), sym("w"), 64]],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 120, [sym("+"), sym("streak"), 1]],
        [sym("set!"), sym("handed"), 1],
        [
            sym("call-void"),
            "rt_acr_ctx_switch",
            [sym("+"), sym("act"), 24],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24],
            sym("ntc")
        ],
        [
            sym("let"),
            [
                [
                    sym("w2"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("w2"), 0],
                [
                    sym("let"),
                    [[sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w2")], 96]]],
                    [
                        sym("if"),
                        [sym("!="), sym("prev"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w2")], 96, 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 64, 0]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Build the direct actor -> actor I/O handoff + empty-queue inline non-blocking epoll shard poll for rt_acr_park_wait_io.
# Allows up to 63 consecutive direct handoffs when the worker has no active actor timers (15 when timers exist).
# When local queues (w+8, w+80, Split Chase-Lev) are all empty, polls the own shard with take_first=1 so the first
# woken actor switches directly without a push/pop round-trip on w+8 or a peer-wake fence on single-event batches.
def xa_acr_cl_park_io_handoff_form():
    return [sym("let*"), [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]], [sym("th0"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 24]], [sym("slim"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126472]], 0], 0], [sym("and"), [sym("!="), sym("th0"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("th0")], 0], 0]]], 15, [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304]], 0], 0]], 127, 63]]]], [sym("if"), [sym("and"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184], 0], [sym("<"), sym("streak"), sym("slim")], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0]], [sym("progn"), [sym("impl"), [sym("acr-no-reactor"), [sym("progn")]], [sym("portable"), [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304]], 0], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 0], [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064]], 0], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128072]], 0]], [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oa_p")], 0, 0], [sym("call-void"), "rt_acr_reactor_poll_shard", sym("w"), 0, 0, 1, sym("oa_p")], [sym("let"), [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oa_p")], 0]]], [sym("if"), [sym("!="), sym("next"), 0], [sym("if"), [sym("and"), [sym("!="), sym("next"), sym("act")], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24], 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32], 0]], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 16, 0], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("next")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0], [sym("continue")]]], xa_acr_cl_park_io_switch_form()], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 16, 0], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("next")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0], [sym("continue")]]]], [sym("progn"), [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0], [sym("continue")]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8], 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128080]], 0, 1]]]]]]]]], [sym("if"), [sym("and"), [sym("=="), sym("handed"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8], 0]], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0], [sym("continue")]]], [sym("let"), [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 8]]], [sym("if"), [sym("and"), [sym("!="), sym("next"), 0], [sym("!="), sym("next"), sym("act")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24], 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32], 0]], [sym("let"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 56]], [sym("ql_d"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 152], 1]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 56, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8, sym("nxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 152, sym("ql_d")], [sym("if"), [sym("=="), sym("ql_d"), 0], [sym("if"), [sym("and"), [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064]], 0], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127936]], 0]], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304]], 0], 0]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("w")], 160, 1]]], [sym("if"), [sym("=="), sym("nxt"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 16, 0]], xa_acr_cl_park_io_switch_form()], [sym("call-void"), "rt_spin_unlock", sym("w")]]]]], [sym("if"), [sym("and"), [sym("=="), sym("handed"), 0], [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064]], 0], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128072]], 0]]], [sym("let"), [[sym("next"), sym("i64"), 0]], xa_acr_cl_pop_top_form(sym("w"), sym("next")), [sym("if"), [sym("!="), sym("next"), 0], [sym("if"), [sym("and"), [sym("!="), sym("next"), sym("act")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 24], 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("next")], 32], 0]], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0], [sym("progn"), xa_acr_cl_push_form(sym("w"), sym("next"), True), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0], [sym("continue")]]], xa_acr_cl_park_io_switch_form()], xa_acr_cl_push_form(sym("w"), sym("next"), None)]]]]]]]

# Construct the combined ACR runtime + dirty I/O + epoll reactor + par manifest for x86-64 compilation.
# local
def xa_acr_c_full_manifest():
    return xa_acr_c_full_manifest_r15(None)

# Build the x86-64 ACR manifest; r15-p selects the tc-r15 (x86-64 Android) context switch and poll, which never
# touch %gs, FSGSBASE or arch_prctl, in place of the GS-based Linux ones, and the Android reactor stubs (io_uring and
# epoll_pwait2 return -ENOSYS without a syscall).
# local
def xa_acr_c_full_manifest_r15(r15_p):
    all_forms = xa_append_fast(
        xa_acr_rt_forms(),
        xa_append_fast(
            xa_acr_dio_forms(),
            xa_append_fast(xa_acr_reactor_forms(), xa_append_fast(xa_acr_par_forms(), xa_acr_lib_forms()))
        )
    )
    all_sigs = xa_append_fast(
        xa_acr_rt_expected_sigs(),
        xa_append_fast(
            xa_acr_dio_expected_sigs(),
            xa_append_fast(
                xa_acr_reactor_expected_sigs(),
                xa_append_fast(xa_acr_par_expected_sigs(), xa_acr_lib_expected_sigs())
            )
        )
    )
    all_asm = xa_append_fast(
        xa_acr_c_patch_switch_ir((xa_acr_rt_asm_ir_r15() if al_truthy(r15_p) else xa_acr_rt_asm_ir())),
        (xa_acr_reactor_x64_asm_ir_android() if al_truthy(r15_p) else xa_acr_reactor_x64_asm_ir())
    )
    all_roots = xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(True))
    all_data = xa_append_fast(
        xa_acr_rt_data_ir(),
        xa_append_fast(
            xa_acr_dio_data_ir(),
            xa_append_fast(
                xa_acr_reactor_data_ir(),
                xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
            )
        )
    )
    all_dlbls = xa_append_fast(
        xa_acr_rt_data_labels(),
        xa_append_fast(
            xa_acr_dio_data_labels(),
            xa_append_fast(
                xa_acr_reactor_data_labels(),
                xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
            )
        )
    )
    all_relocs = xa_append_fast(
        xa_acr_rt_reloc_targets(),
        xa_append_fast(
            xa_acr_dio_reloc_targets(),
            xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
        )
    )
    return xa_acr_mk_manifest(
        "xa_acr_runtime_dio_reactor_par",
        all_forms,
        all_sigs,
        None,
        all_asm,
        all_roots,
        all_data,
        all_dlbls,
        all_relocs
    )

# ACR front half honoring `--caps` (caps-str, "all" when unrestricted), `--check-contracts` and `-g` (dbg: the module's
# `:dbg` value). Default options take `xa-acr-front` unchanged (byte-identical builds); otherwise the module is
# prepared with the static capability check and contract flags, flagged `:dbg`, and runs the canonical front half.
# !caps: (!jit !io !try)
def xa_acr_front_opts(forms, o2_p, preempt_p, jit_msg, caps_str, contracts, dbg):
    if (al_equal(caps_str, "all") and (contracts is None) and (dbg is None)):
        return xa_acr_front(forms, o2_p, preempt_p, jit_msg)
    else:
        cmod00 = xa_air_prep_cmod_opts(forms, caps_str, True, None, True, o2_p, contracts, None, True)
        cmod01 = (cmod00 if (dbg is None) else xa_cmod_upd(cmod00, _dbg, dbg))
        cmod0 = (xa_cmod_with_acr_preempt(cmod01) if al_truthy(preempt_p) else cmod01)
        top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
        n_f0 = al_wrap((xa_list_len(xa_cmod_xcmfunord(cmod0)) + xa_list_len(xa_cmod_xcmtops(cmod0))))
        par_p = (
            al_bool((xa_cmod_sandbox_p(cmod0) is None)) and
            (
                al_bool((xa_cmod_caps(cmod0) is None)) and
                (al_bool((n_f0 >= 160)) and al_bool((xa_air_wproof_module_proposals_p(cmod0) is None)))
            )
        )
        lw = xa_acr_c_front_lower(cmod0, top_fn, xa_air_build_fn_lbl_map(cmod0, top_fn), par_p)
        cmod0b = nth(1, lw)
        lmod = nth(3, lw)
        if al_truthy(xa_air_rt_mod_uses_jit_p(lmod)):
            raise RuntimeError(jit_msg)
        else:
            pr = xa_acr_audit_and_rewrite_mod(lmod, cmod0b, xa_air_rt_collect_bclo_refs(lmod, cmod0b), preempt_p)
            return [top_fn, nth(0, lw), cmod0b, nth(2, lw), nth(0, pr), nth(1, pr), nth(2, pr)]

# Lowering step of the canonical ACR front half (`xa-acr-front`'s replay path): the 8-chunk parallel lowering for
# parallel-size programs (par-p) or whole-module lowering plus AIR optimization; returns (fn-lbl-map cmod0b data-map
# lmod).
# local
def xa_acr_c_front_lower(cmod0, top_fn, fn_lbl_map0, par_p):
    if al_truthy(par_p):
        sr = xa_air_l_scan_cmod(cmod0, top_fn, None)
        if al_truthy(xa_air_err_p(sr)):
            raise RuntimeError(tail(sr))
        else:
            defs = nth(1, tail(sr))
            n_defs = xa_list_len(defs)
            tasks = xa_air_split_chunks_loop(
                defs,
                0,
                8,
                al_div(n_defs, 8),
                (n_defs % 8),
                0,
                1000000,
                nth(0, tail(sr)),
                top_fn,
                xa_air_l_cmod_pure_clo_p(cmod0, True),
                None,
                None,
                None
            )
            mpr = xa_air_merge_lower_chunks(pmap_vec(xa_air_m4b_par_vhl_chunk, tasks), 0, None, None)
            lfuncs = head(mpr)
            fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0)
            return [
                fn_lbl_map,
                xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0),
                xa_air_build_data_map_loop(tail(mpr), {}),
                xa_air_mk_mod("module", tail(mpr), lfuncs, ["target-independent"])
            ]
    else:
        lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None])
        hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
        lmod = xa_air_opt_compile_hmod(None, hmod)
        lfuncs = xa_air_mod_funcs(lmod)
        fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0)
        return [
            fn_lbl_map,
            xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0),
            xa_air_build_data_map_loop(xa_air_mod_data(hmod), {}),
            lmod
        ]

# Route rt_gc_entry's call from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
# local
def xa_acr_c_gc_run_gate_x64(ir, seen, acc):
    if (ir is None):
        if al_truthy(seen):
            return reverse(acc)
        else:
            raise RuntimeError("acr-compile: rt_gc_entry call to rt_gc_run missing")
    elif (al_equal(head(ir), [9, "rt_gc_run"]) or al_equal(head(ir), ["call", "rt_gc_run"])):
        return xa_acr_c_gc_run_gate_x64(tail(ir), True, cons([head(head(ir)), "rt_acr_gc_run"], acc))
    else:
        return xa_acr_c_gc_run_gate_x64(tail(ir), seen, cons(head(ir), acc))

# Link the shaken stock runtime for an x86-64 ACR ELF, routing rt_gc_entry to ACR's pooled rt_acr_gc_run.
# local
def xa_acr_c_stage2_rt(u_refs, cmod0b, bclo_refs0):
    bclo_tbl = xa_air_rt_bclo_table()
    index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts())
    raw = xa_air_m4b_select_rt_raw_prep(u_refs, cmod0b, None, bclo_refs0, None, bclo_tbl, index, None, None)
    rt_data = nth(0, raw)
    rt_rforms = nth(1, raw)
    rt_fn_lbl_map = nth(3, raw)
    cli_main_p = xa_air_m4b_main_export_p(cmod0b)
    tramp = xa_acr_c_gc_run_gate_x64(xa_air_m4b_trampoline_ir_opts(cli_main_p), None, None)
    sst1a = xa_stream_add_ir(tramp, 4194304, xa_stream_new(xa_elf_code_off(), None))
    stubs = xa_air_m4b_nonjit_stubs_ir(nth(4, raw))
    sst1 = (sst1a if (stubs is None) else xa_stream_add_ir(stubs, 4194304, sst1a))
    rpr = xa_air_par_lower_compile_rt(
        rt_rforms,
        "x86-64",
        nth(2, raw),
        bclo_tbl,
        rt_data,
        rt_fn_lbl_map,
        None,
        cmod0b,
        sst1,
        index
    )
    bclo_refs = xa_air_m4b_merge_bclos(
        bclo_refs0,
        xa_air_rt_bclo_refs_from_fn_lists(nth(2, rpr), rt_data, None, bclo_tbl)
    )
    return [nth(0, rpr), nth(1, rpr), bclo_refs]

# Compile user forms with the bundled ACR green-actor runtime into a packed static ELF64 binary.
# Runs the shared ACR front half (stage 1, fail-closed JIT-host rejection, audit/rewrite + preemption poll pass),
# live-lowers only the reachable routines of the validated ACR runtime manifest, tree-shakes stock runtime via
# merged refs, verifies every user function post-RA CFG when preempt-p is truthy, and emits extended static .data.
# caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-finish-elf` capture.
# local
# !caps: (!jit !io !try)
def xa_acr_compile_user_forms(forms, o2_p, preempt_p, caps_str, contracts, dbg):
    fr = xa_acr_front_opts(forms, o2_p, preempt_p, "acr-compile: JIT-host compilation is not supported by the ACR runtime", caps_str, contracts, dbg)
    top_fn = nth(0, fr)
    fn_lbl_map0 = nth(1, fr)
    cmod0b = nth(2, fr)
    data_map = nth(3, fr)
    lmod1 = nth(4, fr)
    bclo_refs1 = nth(5, fr)
    fn_lbl_map = xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map0))))
    man = xa_acr_c_full_manifest()
    manifest = xa_acr_prepare_manifest(man)
    stock_raw = tail(manifest)
    vr = head(manifest)
    if (not al_truthy(xa_acr_ok_p(vr))):
        raise RuntimeError(tail(vr))
    elif (not (xa_acr_man_bridge_map(man) is None)):
        raise RuntimeError("acr-compile: unexpected bridge-map in bundled ACR runtime manifest")
    else:
        vv = tail(vr)
        opt_data = nth(0, vv)
        opt_rforms0 = nth(1, vv)
        opt_sigs = nth(2, vv)
        opt_lbls = nth(3, vv)
        asm_norm = nth(4, vv)
        data_norm0 = nth(5, vv)
        user_lfuncs = xa_air_mod_funcs(lmod1)
        u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, None)
        has_st_put = xa_acr_refs_has_p("rt_b_recv_stash_put", u_refs0)
        has_st_take = xa_acr_refs_has_p("rt_b_recv_stash_take", u_refs0)
        opt_user_refs0 = xa_acr_add_stash_opt_refs(
            u_refs0,
            (u_refs0 if (bclo_refs1 is None) else xa_rev_prepend(bclo_refs1, u_refs0))
        )
        opt_user_refs1 = cons("rt_acr_gc_run", opt_user_refs0)
        opt_user_refs = (cons("rt_acr_poll_slow", opt_user_refs1) if al_truthy(preempt_p) else opt_user_refs1)
        asm_opt_refs = xa_acr_scan_x64_asm_refs(asm_norm, None)
        shaken = xa_acr_shake_opt_bundle(opt_rforms0, data_norm0, asm_opt_refs, opt_user_refs, fn_lbl_map, "x86-64")
        opt_rforms = nth(0, shaken)
        data_norm = nth(1, shaken)
        merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw))
        merged_lbls = xa_acr_merge_map(opt_lbls, nth(3, stock_raw))
        opt_fns0 = xa_air_rt_lower_routines(opt_rforms, nth(3, shaken), merged_sigs)
        opt_fns = xa_air_l_fix_effects_opts(opt_fns0, True)
        _asm_ok = xa_acr_c_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man))
        opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, ["privileged"])
        ver = xa_acr_verify_mod_par(opt_lmod, True)
        if (nth(0, ver) is None):
            raise RuntimeError(("acr-compile: optional AIR verification failed: " + xa_be_x64_join_errs(nth(1, ver))))
        else:
            u_refs1 = xa_acr_drop_stash_refs(xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0), None)
            asm_refs = xa_acr_rt_stock_asm_refs()
            u_refs = (u_refs1 if (asm_refs is None) else xa_append_fast(asm_refs, u_refs1))
            s2 = xa_acr_c_stage2_rt(u_refs, cmod0b, bclo_refs1)
            cmod0d = nth(0, s2)
            sst2 = nth(1, s2)
            bclo_refs = nth(2, s2)
            opt_dm = xa_be_x64_build_data_map_loop(opt_data, {})
            opr = xa_acr_c_compile_opt_fns(opt_fns, opt_data, merged_lbls, opt_dm, cmod0d, sst2)
            cmod_opt = xa_cmod_upd(head(opr), _code, None)
            sst_opt0 = tail(opr)
            st_ir0 = (
                xa_norm_insts([["label", "rt_b_recv_stash_put"], ["jmp", "rt_acr_recv_stash_put"]])
                if al_truthy(has_st_put)
                else None
            )
            st_ir = (
                xa_append_fast(
                    st_ir0,
                    xa_norm_insts([["label", "rt_b_recv_stash_take"], ["jmp", "rt_acr_recv_stash_take"]])
                )
                if al_truthy(has_st_take)
                else st_ir0
            )
            asm_live = xa_append_fast(st_ir, xa_acr_shake_asm(asm_norm, 0, shaken))
            sst_opt = (sst_opt0 if (asm_live is None) else xa_stream_add_ir(asm_live, 4194304, sst_opt0))
            f_sp = xa_air_split_top_fn(user_lfuncs, top_fn, xa_cmod_xcmfuns(cmod_opt), None, None)
            fpr = xa_acr_c_compile_user_fns(head(f_sp), xa_air_mod_data(lmod1), fn_lbl_map, data_map, cmod_opt, o2_p, preempt_p, sst_opt, 0)
            cmod1 = xa_cmod_upd(nth(0, fpr), _code, None)
            sst3 = nth(1, fpr)
            tpr = xa_acr_c_compile_top_fns(tail(f_sp), fn_lbl_map, data_map, cmod1, o2_p, preempt_p, xa_air_ra_target_x64(), None, nth(2, fpr))
            ipr = xa_air_m4b_compile_init_program(nth(0, tpr), top_fn, sst3)
            modf = head(ipr)
            sstf = xa_air_stream_irs(nth(1, tpr), tail(ipr))
            bclo_refs_f = xa_air_m4b_merge_bclos(bclo_refs, xa_air_rt_collect_bclo_refs(None, modf))
            rtdata0 = xa_air_m4b_rt_data_opts(bclo_refs_f, None)
            mf = nth(2, tpr)
            data_split = xa_acr_uring_split_data(data_norm)
            rtdata = xa_append_fast(
                rtdata0,
                cons([xa_op_id("align8")], xa_acr_c_patch_max_frame(head(data_split), mf, None))
            )
            udata = xa_append_fast(xa_build_user_data(modf), tail(data_split))
            return xa_dwarf_finish_elf(modf, sstf, rtdata, udata, None)

# Return the --acr --lib joinable-thread start wrapper and never-unmapped chunk ledger routines.
# local
def xa_acr_lib_thread_routines():
    return [
        [
            sym("routine"),
            "rt_acr_lib_spawn_tc",
            [
                [sym("entry"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("tc"), sym("i64")],
                [sym("out_tid"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("acr-lib"),
                    [
                        sym("let"),
                        [
                            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_lock"]],
                            [sym("tp"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_tab"]],
                            [sym("np"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_n"]]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("lk")],
                        [
                            sym("let"),
                            [
                                [sym("tab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0]],
                                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("np")], 0]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tab"), 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("tab"), [sym("call"), "rt_pal_mmap_anon_raw", 8192]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<="), sym("tab"), 0], [sym("u>"), sym("tab"), -4096]],
                                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), -12]]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0, sym("tab")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("n"), 512],
                                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), -11]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_pal_thread_spawn_tc_opts",
                                            sym("entry"),
                                            sym("arg"),
                                            sym("tc"),
                                            sym("out_tid"),
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("rc"), 0],
                                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("rc")]]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("n"), 4]]],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_tid")], 0]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("n"), 4]]],
                                    8,
                                    sym("tc")
                                ],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("np")], 0, [sym("+"), sym("n"), 1]],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("tailcall"), "rt_pal_thread_spawn_tc", sym("entry"), sym("arg"), sym("tc"), sym("out_tid")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_thr_forget",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("acr-lib"),
                    [
                        sym("let"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_lock"]],
                            [
                                sym("tab"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_tab"]], 0]
                            ],
                            [sym("np"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_n"]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("lk")],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("np")], 0]]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("n")],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4]]], 8],
                                        sym("tc")
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4]]],
                                            0,
                                            [
                                                sym("load"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), [sym("-"), sym("n"), 1], 4]]],
                                                0
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4]]],
                                            8,
                                            [
                                                sym("load"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), [sym("-"), sym("n"), 1], 4]]],
                                                8
                                            ]
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("np")], 0, [sym("-"), sym("n"), 1]],
                                        [sym("break")]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [sym("call-ext-raw-void"), "pthread_detach", 0, [sym("call-ext-raw"), "pthread_self", 0]],
                        [sym("ret")]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_track",
            [[sym("addr"), sym("i64")], [sym("len"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("acr-lib"),
                    [
                        sym("let"),
                        [
                            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_lib_thr_lock"]],
                            [sym("hp"), sym("i64"), [sym("sym-addr"), "acr_lib_map_tab"]]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("lk")],
                        [
                            sym("let"),
                            [[sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("pg"), 0],
                                    [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8], 255]
                                ],
                                [
                                    sym("let"),
                                    [[sym("nb"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 4096]]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<="), sym("nb"), 0], [sym("u>"), sym("nb"), -4096]],
                                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nb")], 0, sym("pg")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, sym("nb")],
                                    [sym("set!"), sym("pg"), sym("nb")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8]]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("pg"), [sym("shl"), sym("c"), 4]]],
                                    16,
                                    sym("addr")
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("pg"), [sym("shl"), sym("c"), 4]]],
                                    24,
                                    sym("len")
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8, [sym("+"), sym("c"), 1]]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [sym("ret")]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# Return the --acr --lib wakeup and stop/join routines: kick every idle ACR thread, then stop, join and free them.
# local
def xa_acr_lib_stop_routines():
    return [
        [
            sym("routine"),
            "rt_acr_lib_bump_wake",
            [[sym("addr"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("addr")], 0, 1],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [
                                sym("b"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("sym-addr"), "rt_pal_futex_table"],
                                    [sym("shl"), [sym("and"), [sym("shr"), sym("addr"), 3], 63], 7]
                                ]
                            ]
                        ],
                        [sym("call-ext-raw-void"), "pthread_mutex_lock", 0, sym("b")],
                        [sym("call-ext-raw-void"), "pthread_cond_broadcast", 0, [sym("+"), sym("b"), 64]],
                        [sym("call-ext-raw-void"), "pthread_mutex_unlock", 0, sym("b")]
                    ]
                ],
                [sym("portable"), [sym("sys-void"), sym("futex"), sym("addr"), 129, 2147483647, 0, 0, 0]]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_acr_lib_wake_all",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [
                        sym("warr"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                    ],
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    [
                        sym("shs"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ],
                    [
                        sym("nsh"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                    ],
                    [
                        sym("sbase"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0]
                    ],
                    [
                        sym("ns"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0]
                    ],
                    [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0, 1],
                [
                    sym("if"),
                    [sym("!="), sym("warr"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("nw")],
                        [
                            sym("call-void"),
                            "rt_acr_lib_bump_wake",
                            [sym("+"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192]], 32]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("set!"), sym("i"), 0],
                [
                    sym("if"),
                    [sym("!="), sym("shs"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("nsh")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ev"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("shs"), [sym("shl"), sym("i"), 7]]], 16]
                                ]
                            ],
                            [sym("if"), [sym(">="), sym("ev"), 0], [sym("sys-void"), sym("write"), sym("ev"), sym("one"), 8]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("set!"), sym("i"), 0],
                [
                    sym("if"),
                    [sym("!="), sym("sbase"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("ns")],
                        [
                            sym("let"),
                            [[sym("sb"), sym("i64"), [sym("+"), sym("sbase"), [sym("shl"), sym("i"), 7]]]],
                            [
                                sym("impl"),
                                [
                                    sym("apple"),
                                    [
                                        sym("let"),
                                        [[sym("kp"), sym("ptr"), [sym("i64->ptr"), sym("one")]]],
                                        [sym("store"), sym("i64"), sym("kp"), 0, 1],
                                        [sym("store"), sym("i16"), sym("kp"), 8, [sym("trunc"), sym("i16"), -10]],
                                        [sym("store"), sym("i16"), sym("kp"), 10, [sym("trunc"), sym("i16"), 0]],
                                        [sym("store"), sym("i32"), sym("kp"), 12, [sym("trunc"), sym("i32"), 16777216]],
                                        [sym("store"), sym("i64"), sym("kp"), 16, 0],
                                        [sym("store"), sym("i64"), sym("kp"), 24, 0],
                                        [
                                            sym("call-ext-raw-void"),
                                            "kevent",
                                            0,
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8],
                                            sym("one"),
                                            1,
                                            0,
                                            0,
                                            0
                                        ],
                                        [sym("store"), sym("i64"), sym("kp"), 0, 1]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("let"),
                                        [[sym("ev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16]]],
                                        [sym("if"), [sym(">="), sym("ev"), 0], [sym("sys-void"), sym("write"), sym("ev"), sym("one"), 8]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("call-void"), "rt_acr_lib_bump_wake", [sym("sym-addr"), "acr_ctrl_q_futex"]],
                [sym("call-void"), "rt_acr_lib_bump_wake", [sym("sym-addr"), "acr_dio_q_futex"]],
                [sym("call-void"), "rt_acr_lib_bump_wake", [sym("sym-addr"), "acr_dio_fast_q_futex"]],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_stop_threads",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("acr-lib"),
                    [
                        sym("let"),
                        [
                            [
                                sym("tab"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_tab"]], 0]
                            ],
                            [
                                sym("n"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_n"]], 0]
                            ],
                            [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                            [sym("waited"), sym("i64"), 0],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [sym("if"), [sym("or"), [sym("=="), sym("tab"), 0], [sym("=="), sym("n"), 0]], [sym("ret"), 0]],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0, 1],
                        [sym("fence")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 1000000],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [[sym("live"), sym("i64"), 0]],
                                [sym("set!"), sym("i"), 0],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("n")],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [
                                                sym("load-acq"),
                                                sym("i64"),
                                                [
                                                    sym("i64->ptr"),
                                                    [
                                                        sym("+"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4]]], 8],
                                                        192
                                                    ]
                                                ],
                                                0
                                            ],
                                            0
                                        ],
                                        [sym("set!"), sym("live"), [sym("+"), sym("live"), 1]]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("if"), [sym("=="), sym("live"), 0], [sym("break")]],
                                [sym("if"), [sym(">="), sym("waited"), 5000], [sym("ret"), -1]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("waited"), 15], 0],
                                    [sym("call-void"), "rt_acr_lib_wake_all"]
                                ],
                                [sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                                [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1]]
                            ]
                        ],
                        [sym("set!"), sym("i"), 0],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("n")],
                            [
                                sym("let*"),
                                [
                                    [sym("ep"), sym("i64"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4]]],
                                    [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]]
                                ],
                                [
                                    sym("call-ext-raw-void"),
                                    "pthread_join",
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0],
                                    0
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("etc"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 124104]], 0]
                                        ]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_acr_lib_drain_cap_list",
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127520]], 0]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127520]], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127520]], 8, 0],
                                    [
                                        sym("call-void"),
                                        "rt_acr_lib_drain_cap_list",
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127600]], 0]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127600]], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127600]], 8, 0],
                                    [sym("call-void"), "rt_acr_lib_drain_old_mags", sym("tc")],
                                    [sym("call-void"), "rt_acr_lib_drain_nur_mags", sym("tc")],
                                    [sym("call-void"), "rt_acr_lib_zero_words", [sym("+"), sym("tc"), 127616], 22],
                                    [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                    [sym("if"), [sym("!="), sym("etc"), 0], [sym("call-void"), "rt_pal_munmap_raw", sym("etc"), 131072]]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_n"]], 0, 0],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), -1]]
            ]
        ]
    ]

# Return the --acr --lib reactor teardown routines: shards, fd tables, scratch regions, hazard pins and staging slabs.
# local
def xa_acr_lib_free_reactor_routines():
    return [
        [
            sym("routine"),
            "rt_acr_lib_free_shards",
            [[sym("base"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [sym("if"), [sym("=="), sym("base"), 0], [sym("ret")]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("sb"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 7]]],
                            [sym("ep"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]],
                            [sym("ev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16]],
                            [sym("hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96]],
                            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 112]]
                        ],
                        [sym("if"), [sym(">="), sym("ep"), 0], [sym("sys-void"), sym("close"), sym("ep")]],
                        [sym("if"), [sym(">="), sym("ev"), 0], [sym("sys-void"), sym("close"), sym("ev")]],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("hp"), 0], [sym(">"), sym("cap"), 0]],
                            [sym("call-void"), "rt_pal_munmap_raw", sym("hp"), [sym("shl"), sym("cap"), 4]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_free_reactor",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [
                        sym("sbase"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0]
                    ],
                    [
                        sym("shs"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ],
                    [
                        sym("nsh"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                    ],
                    [
                        sym("fst"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
                    ],
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ],
                    [
                        sym("rbufs"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_rbufs"]], 0]
                    ],
                    [
                        sym("pins"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0]
                    ],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("call-void"),
                    "rt_acr_lib_free_shards",
                    sym("sbase"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("sbase"), 0],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("sbase"), 4096]
                ],
                [sym("call-void"), "rt_acr_lib_free_shards", sym("shs"), sym("nsh")],
                [
                    sym("if"),
                    [sym("!="), sym("shs"), 0],
                    [
                        sym("call-void"),
                        "rt_pal_munmap_raw",
                        sym("shs"),
                        [sym("and"), [sym("+"), [sym("shl"), sym("nsh"), 7], 4095], -4096]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("fst"), 0],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("fst"), 67108864]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("rbufs"), 0],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("rbufs"), 50200576]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("pins"), 0],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("pins"), 16384]
                ],
                [
                    sym("let"),
                    [[sym("ub"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]], [sym("us"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("us"), 4],
                        [
                            sym("let"),
                            [
                                [
                                    sym("up"),
                                    sym("i64"),
                                    [
                                        sym("xchg"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("ub"), [sym("shl"), sym("us"), 3]]],
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("up"), 0], [sym("call-void"), "rt_pal_munmap_raw", sym("up"), 69632]]
                        ],
                        [sym("set!"), sym("us"), [sym("+"), sym("us"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("tbl"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("hi0"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_hi"]], 0]
                            ],
                            [sym("hi"), sym("i64"), [sym("if"), [sym("u>"), sym("hi0"), 1048576], 1048576, sym("hi0")]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("hi")],
                            [
                                sym("let*"),
                                [
                                    [sym("slot"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("i"), 6]]],
                                    [
                                        sym("fd1"),
                                        sym("i64"),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8], 2097151]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_upb_spill_drop", sym("slot")],
                                [sym("if"), [sym(">"), sym("fd1"), 0], [sym("sys-void"), sym("close"), [sym("-"), sym("fd1"), 1]]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("call-void"), "rt_pal_munmap_raw", sym("tbl"), 67108864]
                    ]
                ],
                [sym("call-void"), "rt_acr_upb_stg_drain"],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_cap"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_miss"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_hi"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_rbufs"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]], 0, 0],
                [sym("ret")]
            ]
        ]
    ]

# Return the --acr --lib scheduler and allocator teardown routines: word zeroer, magazine drains and sched free.
# local
def xa_acr_lib_free_sched_routines():
    return [
        [
            sym("routine"),
            "rt_acr_lib_zero_words",
            [[sym("addr"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("addr"), [sym("shl"), sym("i"), 3]]],
                        0,
                        0
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_drain_cap_list",
            [[sym("hd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("pgz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]]],
                [
                    sym("while"),
                    [sym("!="), sym("hd"), 0],
                    [
                        sym("let"),
                        [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]]],
                        [sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("pgz")],
                        [sym("set!"), sym("hd"), sym("nx")]
                    ]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_drain_old_mags",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("b"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("b"), 6],
                    [
                        sym("let*"),
                        [
                            [sym("mslot"), sym("i64"), [sym("+"), sym("tc"), [sym("+"), 127792, [sym("shl"), sym("b"), 4]]]],
                            [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]],
                            [sym("sz"), sym("i64"), [sym("shl"), 65536, sym("b")]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8, 0],
                        [
                            sym("while"),
                            [sym("!="), sym("hd"), 0],
                            [
                                sym("let"),
                                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]]],
                                [sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("sz")],
                                [sym("set!"), sym("hd"), sym("nx")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_drain_nur_mags",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("b"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("b"), 4],
                    [
                        sym("let*"),
                        [
                            [sym("mslot"), sym("i64"), [sym("+"), sym("tc"), [sym("+"), 130176, [sym("shl"), sym("b"), 4]]]],
                            [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]],
                            [sym("sz"), sym("i64"), [sym("shl"), 32768, sym("b")]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8, 0],
                        [
                            sym("while"),
                            [sym("!="), sym("hd"), 0],
                            [
                                sym("let"),
                                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]]],
                                [sym("call-void"), "rt_pal_munmap_raw", sym("hd"), sym("sz")],
                                [sym("set!"), sym("hd"), sym("nx")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_free_sched",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [
                        sym("warr"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                    ],
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0]
                    ],
                    [
                        sym("cold"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cold_pages"]], 0]
                    ],
                    [
                        sym("pg"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_map_tab"]], 0]
                    ],
                    [
                        sym("slab"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0]
                    ],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("warr"), 0],
                    [
                        sym("progn"),
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("nw")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("h"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i"), 192]]], 24]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("h"), 0],
                                    [
                                        sym("call-void"),
                                        "rt_pal_munmap_raw",
                                        sym("h"),
                                        [sym("shl"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 8], 1], 4]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("call-void"),
                            "rt_pal_munmap_raw",
                            sym("warr"),
                            [sym("and"), [sym("+"), [sym("*"), sym("nw"), 192], 4095], -4096]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("tbl"), 0],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("tbl"), 2113536]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cold"), 0],
                    [
                        sym("let"),
                        [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cold")], 0]]],
                        [sym("call-void"), "rt_pal_munmap_raw", sym("cold"), 4096],
                        [sym("set!"), sym("cold"), sym("nx")]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("pg"), 0],
                    [
                        sym("let"),
                        [
                            [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 0]],
                            [sym("c"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8]]
                        ],
                        [sym("set!"), sym("i"), 0],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("c")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("len"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pg"), [sym("shl"), sym("i"), 4]]], 24]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), [sym("and"), sym("len"), [sym("shl"), 1, 62]], 0],
                                        [sym("!="), sym("slab"), 0]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_pal_munmap_raw",
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pg"), [sym("shl"), sym("i"), 4]]], 16],
                                        [sym("and"), sym("len"), 4294967295]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("call-void"), "rt_pal_munmap_raw", sym("pg"), 4096],
                        [sym("set!"), sym("pg"), sym("nx")]
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_acr_lib_drain_cap_list",
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_free"]], 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("tab"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_tab"]], 0]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("tab"), 0], [sym("call-void"), "rt_pal_munmap_raw", sym("tab"), 8192]]
                ],
                [sym("call-void"), "rt_acr_msg_pool_drain"],
                [sym("call-void"), "rt_acr_old_pool_drain"],
                [sym("call-void"), "rt_acr_nur_pool_drain"],
                [sym("tailcall"), "rt_acr_lib_reset_sched"]
            ]
        ]
    ]

# Return the --acr --lib lifecycle routines: allocator reset and the shutdown preconditions.
# local
def xa_acr_lib_gate_routines():
    return [
        [
            sym("routine"),
            "rt_acr_lib_reset_sched",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("call-void"), "rt_acr_lib_zero_words", [sym("sym-addr"), "acr_cblk_free"], 32],
            [sym("call-void"), "rt_acr_lib_zero_words", [sym("sym-addr"), "acr_cblk_batches"], 32],
            [sym("call-void"), "rt_acr_lib_zero_words", [sym("sym-addr"), "acr_dimg_hints"], 64],
            [sym("call-void"), "rt_acr_lib_zero_words", [sym("sym-addr"), "acr_sleep_bits"], 32],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_tab"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_n"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_map_tab"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_desc_ptr"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_desc_end"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_desc_free"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_desc_batches"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_free"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cur"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_end"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_batches"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cold_pages"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_warm_count"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_seen"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_ns"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_seen"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_ns"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_free"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_ptr"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_end"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_batches"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_free"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_cur"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_batches"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_eff_cap"]], 0, 1024],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_glane_any"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_grown"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_ptr"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_end"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_ptr"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_end"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_bytes"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cap"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_spinner"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_free"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_cnt"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_inited"]], 0, 0],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_acr_lib_precheck",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0],
                    0
                ],
                [sym("ret"), -1]
            ],
            [
                sym("let"),
                [
                    [sym("bk"), sym("i64"), [sym("sym-addr"), "rt_peer_buckets"]],
                    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("b"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("b"), 256],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("bk"), [sym("shl"), sym("b"), 3]]],
                                0
                            ],
                            0
                        ],
                        [sym("ret"), -1]
                    ],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 1000000],
                [sym("set!"), sym("b"), 0],
                [
                    sym("while"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0],
                        0
                    ],
                    [sym("if"), [sym(">="), sym("b"), 2000], [sym("ret"), -1]],
                    [sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Return the --acr --lib teardown driver, liveness probe, failed-init rollback and the alien_lib_shutdown gate.
# local
def xa_acr_lib_shutdown_routines():
    return [
        [
            sym("routine"),
            "rt_acr_lib_teardown",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("!="), [sym("call"), "rt_acr_lib_precheck"], 0], [sym("ret"), -1]],
            [sym("if"), [sym("!="), [sym("call"), "rt_acr_lib_stop_threads"], 0], [sym("ret"), -1]],
            [sym("if"), [sym("!="), [sym("call"), "rt_lib_stop_threads"], 0], [sym("ret"), -1]],
            [sym("call-void"), "rt_acr_lib_free_reactor"],
            [sym("call-void"), "rt_acr_lib_free_sched"],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_acr_lib_live_p",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("bk"), sym("i64"), [sym("sym-addr"), "rt_peer_buckets"]], [sym("b"), sym("i64"), 0]],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_thr_n"]], 0],
                        0
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_inited"]], 0], 0],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                        0
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0],
                        0
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0],
                        0
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0],
                        0
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0],
                        0
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("b"), 256],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("bk"), [sym("shl"), sym("b"), 3]]],
                                0
                            ],
                            0
                        ],
                        [sym("ret"), 1]
                    ],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_init_rollback",
            [[sym("itc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("acr-lib"),
                    [sym("if"), [sym("!="), [sym("call"), "rt_acr_lib_teardown"], 0], [sym("ret"), -3]],
                    [sym("if"), [sym("!="), sym("itc"), 0], [sym("call-void"), "rt_lib_tc_free", sym("itc")]],
                    [sym("call-void"), "rt_lib_release_globals"],
                    [sym("ret"), -1]
                ],
                [sym("portable"), [sym("ret"), -1]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_shutdown_poisoned",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 4],
            [sym("call-void"), "rt_lib_lock_release"],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_lib_teardown"]]],
                [sym("call-void"), "rt_lib_lock_acquire"],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -3],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("if"), [sym("!="), sym("rc"), 0], [sym("ret"), -1]],
                [sym("tailcall"), "rt_lib_shutdown"]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_lib_shutdown",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("acr-lib"),
                    [sym("call-void"), "rt_lib_lock_acquire"],
                    [
                        sym("let"),
                        [
                            [
                                sym("st"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("st"), -3], [sym("tailcall"), "rt_acr_lib_shutdown_poisoned"]],
                        [
                            sym("if"),
                            [sym("!="), sym("st"), 1],
                            [
                                sym("let"),
                                [[sym("live"), sym("i64"), [sym("call"), "rt_acr_lib_live_p"]]],
                                [sym("call-void"), "rt_lib_lock_release"],
                                [sym("if"), [sym("!="), sym("live"), 0], [sym("ret"), -1]],
                                [sym("tailcall"), "rt_lib_shutdown"]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0],
                                0
                            ],
                            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 3],
                        [sym("call-void"), "rt_lib_lock_release"]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_lib_precheck"], 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_lib_lock_acquire"],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 1],
                            [sym("call-void"), "rt_lib_lock_release"],
                            [sym("ret"), -1]
                        ]
                    ],
                    [sym("if"), [sym("!="), [sym("call"), "rt_acr_lib_teardown"], 0], [sym("ret"), -1]],
                    [sym("call-void"), "rt_lib_lock_acquire"],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0],
                            0
                        ],
                        [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -2],
                    [
                        sym("call-ext-raw-void"),
                        "pthread_key_delete",
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                    ],
                    [sym("call-void"), "rt_lib_release_globals"],
                    [sym("call-void"), "rt_lib_lock_release"],
                    [sym("ret"), 0]
                ],
                [sym("portable"), [sym("tailcall"), "rt_lib_shutdown"]]
            ]
        ]
    ]

# Return every --acr --lib teardown routine (shaken out of non-library builds, which never reference them).
def xa_acr_lib_forms():
    return xa_append_fast(
        xa_acr_lib_thread_routines(),
        xa_append_fast(
            xa_acr_lib_stop_routines(),
            xa_append_fast(
                xa_acr_lib_free_reactor_routines(),
                xa_append_fast(
                    xa_acr_lib_free_sched_routines(),
                    xa_append_fast(xa_acr_lib_gate_routines(), xa_acr_lib_shutdown_routines())
                )
            )
        )
    )

# Return the exact signature allowlist matching xa-acr-lib-forms.
def xa_acr_lib_expected_sigs():
    return [
        ["rt_acr_lib_spawn_tc", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_lib_thr_forget", None, None],
        ["rt_acr_lib_track", ["i64", "i64"], None],
        ["rt_acr_lib_bump_wake", ["i64"], None],
        ["rt_acr_lib_wake_all", None, None],
        ["rt_acr_lib_stop_threads", None, ["i64"]],
        ["rt_acr_lib_free_shards", ["i64", "i64"], None],
        ["rt_acr_lib_free_reactor", None, None],
        ["rt_acr_lib_zero_words", ["i64", "i64"], None],
        ["rt_acr_lib_drain_cap_list", ["i64"], None],
        ["rt_acr_lib_drain_old_mags", ["i64"], None],
        ["rt_acr_lib_drain_nur_mags", ["i64"], None],
        ["rt_acr_lib_free_sched", None, None],
        ["rt_acr_lib_reset_sched", None, None],
        ["rt_acr_lib_precheck", None, ["i64"]],
        ["rt_acr_lib_teardown", None, ["i64"]],
        ["rt_acr_lib_live_p", None, ["i64"]],
        ["rt_acr_lib_init_rollback", ["i64"], ["i64"]],
        ["rt_acr_lib_shutdown_poisoned", None, ["i64"]],
        ["rt_acr_lib_shutdown", None, ["i64"]]
    ]

# Object td: x86-64-linux and aarch64-linux ACR objects use the tc-r15/pthread runtime; library objects lead with "acr-lib".
def xa_acr_lib_td(td, lib_p):
    td0 = (xa_tgt_lookup("x86-64-linux-android") if (al_truthy(xa_tgt_linux_p(td)) and al_truthy(xa_tgt_x64_p(td))) else (xa_tgt_lookup("aarch64-linux-android") if (al_truthy(lib_p) and al_truthy(xa_tgt_linux_p(td))) else td))
    if (not al_truthy(lib_p)):
        return td0
    else:
        return [
            nth(0, td0),
            nth(1, td0),
            nth(2, td0),
            nth(3, td0),
            nth(4, td0),
            nth(5, td0),
            nth(6, td0),
            cons("acr-lib", xa_tgt_impl_chain(td0))
        ]

# Optional-routine shake roots of a library: the shutdown gate, the failed-init rollback and the joinable spawn wrapper.
def xa_acr_lib_user_refs(lib_p, refs):
    if al_truthy(lib_p):
        return cons("rt_acr_lib_shutdown", cons("rt_acr_lib_init_rollback", cons("rt_acr_lib_spawn_tc", refs)))
    else:
        return refs

# Library stock-runtime label map: adds the optional rt_acr_lib_init_rollback label from lbls so the acr-lib arm of the
# stock rt_lib_init_rollback reaches it (an added key, so no stock routine is renamed).
def xa_acr_lib_rt_lbls(lib_p, lbls, rt_lbls):
    h = (lbls.get("rt_acr_lib_init_rollback") if al_truthy(lib_p) else None)
    if (h is None):
        return rt_lbls
    else:
        return xa_sb_put("rt_acr_lib_init_rollback", h, rt_lbls)

# Add ACR GC and preemption slow-path roots to the optional runtime shake root list.
def xa_acr_add_core_opt_roots(preempt_p, refs):
    return cons("rt_acr_gc_run", (cons("rt_acr_poll_slow", refs) if al_truthy(preempt_p) else refs))

# Library ACR label map: ACR calls of rt_pal_thread_spawn_tc start recorded joinable threads via rt_acr_lib_spawn_tc.
def xa_acr_lib_lbls(lib_p, lbls):
    if al_truthy(lib_p):
        return xa_sb_put("rt_pal_thread_spawn_tc", ["rt_acr_lib_spawn_tc", None, 4], lbls)
    else:
        return lbls

# Every ACR builtin-closure label mapping (runtime, dirty I/O, reactor, par) over fn-lbl-map.
def xa_acr_all_bclo_fn_lbls(fn_lbl_map):
    return xa_acr_par_bclo_fn_lbls(xa_acr_reactor_bclo_fn_lbls(xa_acr_dio_bclo_fn_lbls(xa_acr_rt_bclo_fn_lbls(fn_lbl_map))))

# Compile user AIR-L functions to peepholed x86-64 IR lists for target td (tc-r15 register target), verifying the
# post-RA preemption CFG when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
# local
def xa_acr_x64_obj_compile_user(funcs, fn_lbl_map, data_map, cmod, preempt_p, ra_tgt, td, irs, mf):
    if (funcs is None):
        return [cmod, irs, mf]
    else:
        afn = head(funcs)
        old_data = xa_cmod_xcmdata(cmod)
        res = xa_be_x64_compile_fn_td(afn, fn_lbl_map, data_map, cmod, None, None, ra_tgt, td)
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            new_cmod = nth(1, payload)
            ir0 = xa_peephole_for_mod(nth(0, payload), new_cmod)
            ir = (xa_acr_inline_poll_x64(ir0, xa_air_fn_name(afn), True) if al_truthy(preempt_p) else ir0)
            jtbl_map = (
                xa_acr_extract_jtbls(xa_cmod_xcmdata(new_cmod), old_data, None, {})
                if al_truthy(preempt_p)
                else None
            )
            xa_acr_c_verify_user_ir(xa_air_fn_name(afn), ir, jtbl_map, preempt_p, True)
            return xa_acr_x64_obj_compile_user(tail(funcs), fn_lbl_map, data_map, xa_cmod_upd(new_cmod, _code, None), preempt_p, ra_tgt, td, cons(ir, irs), xa_acr_c_max_frame(mf, ir))

# Point the tc-r15 x86-64 `<pfx>alien_lib_shutdown` lifecycle wrapper (jmp, op 7) at rt_acr_lib_shutdown, which
# stops and joins every ACR thread before the stock teardown (or fails closed with -1).
def xa_acr_lib_shutdown_gate_x64(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif al_equal(head(ir), [7, "rt_lib_shutdown"]):
        return xa_acr_lib_shutdown_gate_x64(tail(ir), cons([7, "rt_acr_lib_shutdown"], acc))
    else:
        return xa_acr_lib_shutdown_gate_x64(tail(ir), cons(head(ir), acc))

# Emit x86-64 CRC32C, AVX2-detect, and SHA-NI trampolines only when referenced by rt-mod, opt-fns, or user-lfuncs.
# local
def xa_acr_x64_shani_tramp_ir(t2, rt_mod, opt_fns, user_lfuncs):
    refs = xa_air_rt_shake_scan_mod_fns(
        xa_air_mod_funcs(rt_mod),
        xa_air_rt_shake_scan_mod_fns(opt_fns, xa_air_rt_shake_scan_mod_fns(user_lfuncs, None))
    )
    t2b = (xa_rt_crc32c_hw_onto(t2) if (not (xa_air_rt_in_list_p("rt_crc32c_hw", refs) is None)) else t2)
    t2c0 = (
        xa_rt_x64_detect_avx2_onto(t2b)
        if ((not (xa_air_rt_in_list_p("rt_x64_detect_avx2_fma", refs) is None)) or
            (not (xa_air_rt_in_list_p("rt_x64_detect_avx512vl_dq", refs) is None)))
        else t2b
    )
    t2c = (
        xa_rt_x64_detect_sse41_onto(t2c0)
        if ((not (xa_air_rt_in_list_p("rt_x64_detect_sse41", refs) is None)) or
            (not (xa_air_rt_in_list_p("rt_x64_detect_sha_ni", refs) is None)))
        else t2c0
    )
    if ((not (xa_air_rt_in_list_p("rt_sha256_blocks_shani", refs) is None)) or
        (not (xa_air_rt_in_list_p("rt_sha1_blocks_shani", refs) is None))):
        return xa_air_m4b_tramp_shani_only_ir(t2c)
    else:
        return t2c

# Append needed x86-64 SysV crypto/BMI2 HW leaves onto ACR object trampoline IR based on `rt-mod` routine names.
# local
def xa_acr_x64_append_hw_leaves(base, rt_mod):
    rt_names = xa_air_rt_fn_names_map(xa_air_mod_funcs(rt_mod), {})
    b1 = (
        xa_append_fast(base, xa_rt_aead_x64_ir())
        if al_truthy(xa_rt_aead_needed_p(rt_names))
        else base
    )
    b2 = (xa_append_fast(b1, xa_rt_ecc_x64_ir()) if al_truthy(xa_rt_ecc_needed_p(rt_names)) else b1)
    b3 = (
        xa_append_fast(b2, xa_rt_modexp_x64_ir())
        if al_truthy(xa_rt_modexp_needed_p(rt_names))
        else b2
    )
    if al_truthy(xa_rt_ffi_bmi2_needed_p(rt_names)):
        return xa_append_fast(b3, xa_rt_ffi_bmi2_x64_ir())
    else:
        return b3

# Resolve an x86-64 ACR .o target: Linux and Android x86-64 both use the tc-r15 pthread runtime (zero %gs conflicts).
# local
def xa_acr_x64_obj_td(td0, lib_p):
    base = (
        xa_tgt_lookup("x86-64-linux-android")
        if (al_truthy(xa_tgt_linux_p(td0)) and al_truthy(xa_tgt_x64_p(td0)))
        else td0
    )
    return xa_acr_lib_td(base, lib_p)

# Compile user Alien forms with the x86-64 ACR runtime into a relocatable ELF64 .o for x86-64-linux-android: tc-r15
# TC register (zero %gs / FSGSBASE / arch_prctl), the Linux epoll reactor over raw syscalls, every scheduler,
# reactor, dirty-I/O and node thread started by Bionic pthread_create through the machine-level tc-r15 trampoline.
# Mirrors xa-acr-compile-a64-obj-td (optional routine shaking, post-RA CFG checks, acr_max_frame patch) and
# xa-obj-finish-x64 (object layout, .bss split); nursery-bytes sizes the main TC nursery of an executable.
# !caps: (!jit !io !try)
def xa_acr_compile_x64_obj_td(forms, td, o2_p, preempt_p, lib_p, lib_pfx, nursery_bytes):
    return xa_acr_compile_x64_obj_td_fpc(forms, td, o2_p, preempt_p, lib_p, lib_pfx, nursery_bytes, None)

# `xa-acr-compile-x64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
# !caps: (!jit !io !try)
def xa_acr_compile_x64_obj_td_fpc(forms, td, o2_p, preempt_p, lib_p, lib_pfx, nursery_bytes, fp_contract):
    td0 = (xa_tgt_lookup(td) if stringp(td) else td)
    _tchk = (raise_err(("acr-compile-x64-obj: unknown target: " + str(td))) if (td0 is None) else True)
    td1 = xa_acr_x64_obj_td(td0, lib_p)
    _achk = (
        True
        if (al_truthy(xa_tgt_x64_p(td1)) and al_truthy(xa_tgt_android_p(td1)))
        else raise_err(("acr-compile-x64-obj: not an x86-64 Linux or Android target: " + str(td)))
    )
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    s1 = xa_air_m4b_stage1_user_mt_fpc(
        forms,
        "all",
        True,
        True,
        o2_p,
        xa_mt_opts_mk_cli(td1, True, lib_p, pfx, None, None, None),
        preempt_p,
        fp_contract
    )
    top_fn = nth(0, s1)
    fn_lbl_map0 = nth(1, s1)
    cmod0b = nth(2, s1)
    data_map = nth(3, s1)
    lmod0 = nth(4, s1)
    uses_jit_p = nth(5, s1)
    bclo_refs0 = nth(6, s1)
    if al_truthy(uses_jit_p):
        raise RuntimeError("acr-compile-x64-obj: JIT-host compilation is not supported by the ACR runtime")
    else:
        pass_res = xa_acr_audit_and_rewrite_mod(lmod0, cmod0b, bclo_refs0, preempt_p)
        lmod1 = nth(0, pass_res)
        bclo_refs1 = nth(1, pass_res)
        fn_lbl_map = xa_acr_all_bclo_fn_lbls(fn_lbl_map0)
        man = xa_acr_c_full_manifest_r15(True)
        manifest = xa_acr_prepare_manifest(man)
        stock_raw = tail(manifest)
        vr = head(manifest)
        if (not al_truthy(xa_acr_ok_p(vr))):
            raise RuntimeError(tail(vr))
        elif (not (xa_acr_man_bridge_map(man) is None)):
            raise RuntimeError("acr-compile-x64-obj: unexpected bridge-map in bundled ACR runtime manifest")
        else:
            vv = tail(vr)
            opt_data = nth(0, vv)
            opt_rforms0 = nth(1, vv)
            opt_sigs = nth(2, vv)
            opt_lbls = nth(3, vv)
            asm_norm = nth(4, vv)
            data_norm0 = nth(5, vv)
            user_lfuncs = xa_air_mod_funcs(lmod1)
            u_refs0 = xa_air_rt_shake_scan_mod_fns(user_lfuncs, None)
            opt_user_refs = xa_acr_lib_user_refs(lib_p, xa_acr_add_core_opt_roots(preempt_p, (u_refs0 if (bclo_refs1 is None) else xa_rev_prepend(bclo_refs1, u_refs0))))
            asm_opt_refs = xa_acr_scan_x64_asm_refs(asm_norm, None)
            shaken = xa_acr_shake_opt_bundle(opt_rforms0, data_norm0, asm_opt_refs, opt_user_refs, fn_lbl_map, td1)
            opt_rforms = nth(0, shaken)
            data_norm = nth(1, shaken)
            merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw))
            merged_lbls = xa_acr_lib_lbls(lib_p, xa_acr_merge_map(opt_lbls, nth(3, stock_raw)))
            opt_fns0 = xa_air_rt_lower_routines(opt_rforms, td1, merged_sigs)
            opt_fns = xa_air_l_fix_effects_opts(opt_fns0, True)
            _asm_ok = xa_acr_c_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man))
            opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, ["privileged"])
            ver = xa_acr_verify_mod_par(opt_lmod, True)
            _ver = (
                raise_err(("acr-compile-x64-obj: optional AIR verification failed: " + xa_be_x64_join_errs(nth(1, ver))))
                if (nth(0, ver) is None)
                else True
            )
            ra_tgt = xa_air_ra_target_for_x64_td(td1)
            cmod0p = xa_air_preintern_data_loop(xa_air_mod_data(lmod1), cmod0b)
            ur = xa_acr_x64_obj_compile_user(user_lfuncs, fn_lbl_map, data_map, cmod0p, preempt_p, ra_tgt, td1, None, 0)
            cmod0c = nth(0, ur)
            u_irs = reverse(nth(1, ur))
            mf = nth(2, ur)
            bclo_tbl = xa_air_rt_bclo_table()
            bclo_refs2 = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(opt_lmod, cmod0c))
            bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs2, bclo_tbl, None)
            u_refs1 = xa_air_rt_shake_scan_mod_fns(opt_fns, u_refs0)
            asm_refs = xa_acr_rt_stock_asm_refs()
            u_refs = (u_refs1 if (asm_refs is None) else xa_append_fast(asm_refs, u_refs1))
            ffi = xa_cmod_ffi(cmod0b)
            exts = (head(ffi) if pairp(ffi) else None)
            exps = (tail(ffi) if pairp(ffi) else None)
            cbs = xa_ffi_collect_callbacks(cmod0b)
            has_ffi = (
                al_bool((not (exps is None))) or
                (al_bool((not (exts is None))) or al_bool((not (cbs is None))))
            )
            extra_roots = xa_append_fast(
                (xa_ffi_eb_rt_roots() if al_truthy(lib_p) else None),
                xa_append_fast(u_refs, xa_obj_rt_roots_for(cmod0c, lib_p, has_ffi, bclo_flbls))
            )
            rt_pr = xa_air_rt_shaken_mod_and_lbl_map_opts(td1, None, extra_roots, None)
            rt_mod = head(rt_pr)
            rt_lbl_map = xa_acr_lib_rt_lbls(lib_p, merged_lbls, tail(rt_pr))
            bclo_refs3 = xa_air_m4b_merge_bclos(bclo_refs2, xa_air_rt_collect_bclo_refs(rt_mod, cmod0c))
            rt_mod_data = xa_air_mod_data(rt_mod)
            rt_dm = xa_air_build_data_map_loop(rt_mod_data, {})
            cmod0r = xa_air_preintern_data_loop(rt_mod_data, cmod0c)
            pswap = xa_obj_x64_android_pthread_swap(True, xa_air_mod_funcs(rt_mod))
            rr = xa_obj_x64_compile_rt_td(head(pswap), rt_lbl_map, rt_dm, cmod0r, ra_tgt, td1)
            cmod1 = head(rr)
            rt_irs = tail(rr)
            opt_dm = xa_air_build_data_map_loop(opt_data, {})
            cmod1p = xa_air_preintern_data_loop(opt_data, cmod1)
            or1 = xa_obj_x64_compile_fns_td(opt_fns, merged_lbls, opt_dm, cmod1p, ra_tgt, td1, None)
            cmod2 = head(or1)
            opt_irs = tail(or1)
            ipr = xa_obj_x64_init_program_ir_opts(cmod2, top_fn, True)
            modf = head(ipr)
            init_ir = tail(ipr)
            bclo_refs = xa_air_m4b_merge_bclos(bclo_refs3, xa_air_rt_collect_bclo_refs(None, modf))
            t0 = xa_air_m4b_tramp_clo_ir_opts(None, True)
            t1 = xa_air_m4b_tramp_try_unwind_ir_td(t0, True, (lib_p if al_truthy(lib_p) else has_ffi))
            t2 = xa_air_m4b_tramp_par_sb_ir_td(t1, True, True)
            t3 = xa_acr_x64_shani_tramp_ir(t2, rt_mod, opt_fns, user_lfuncs)
            tramp_ir = xa_acr_x64_append_hw_leaves(xa_append_fast(xa_acr_c_gc_run_gate_x64(reverse(t3), None, None), tail(pswap)), rt_mod)
            exp_ir = xa_be_x64_emit_export_c_tramps_td(exps, pfx, td1, fn_lbl_map, lib_p, user_lfuncs, u_irs)
            cb_ir = xa_be_x64_emit_callback_tramps(xa_obj_norm_cbs_for_x64_loop(cbs, None), td1, fn_lbl_map)
            sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs)
            cb_enter_ir = (xa_obj_x64_standalone_cb_enter_ir(True) if al_truthy(sa_p) else None)
            main_ir0 = (
                None
                if al_truthy(lib_p)
                else xa_be_x64_emit_x64_c_main_td(xa_obj_pick_entry_lbl(fn_lbl_map), td1, nursery_bytes)
            )
            entry_ir = (xa_acr_lib_shutdown_gate_x64(xa_be_x64_emit_lib_lifecycle_wrappers_td(pfx, td1), None) if al_truthy(lib_p) else (xa_obj_x64_sa_anchor_main(main_ir0, True) if al_truthy(sa_p) else main_ir0))
            code_all = xa_obj_flatten_irs_rev(
                [
                    entry_ir,
                    cb_enter_ir,
                    exp_ir,
                    cb_ir,
                    tramp_ir,
                    asm_norm,
                    xa_obj_flatten_irs_rev(rt_irs, None),
                    xa_obj_flatten_irs_rev(opt_irs, None),
                    xa_obj_flatten_irs_rev(u_irs, None),
                    init_ir
                ],
                None
            )
            rt_split = xa_rt_bss_split(
                xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, None), xa_air_m4b_rt_data_pal_for(td1)),
                0,
                49
            )
            rt_bss_labels = tail(tail(rt_split))
            data_split = xa_acr_uring_split_data(data_norm)
            acr_data = cons(
                [xa_op_id("align8")],
                xa_acr_c_patch_max_frame(head(data_split), (mf if (mf > 4096) else 4096), None)
            )
            udata0 = xa_build_user_data(modf)
            udata = xa_append_fast(
                (xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()) if al_truthy(sa_p) else udata0),
                tail(data_split)
            )
            ncode = xa_norm_insts(code_all)
            ndata = xa_norm_insts(xa_append_fast(head(rt_split), xa_append_fast(acr_data, udata)))
            watch = xa_obj_str_set_loop(
                (xa_ffi_lifecycle_names_for_tgt(pfx, td1) if al_truthy(lib_p) else ["main"]),
                xa_obj_str_set_loop(xa_obj_export_c_syms(exps, None), {})
            )
            _dup = xa_obj_x64_check_dup_labels(ndata, watch, xa_obj_x64_check_dup_labels(ncode, watch, {}))
            def_m = (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (lambda __th_3: xa_obj_x64_collect_defs(ndata, __th_3))(xa_obj_x64_collect_defs(ncode, __th_2))
                    )(xa_rt_bss_bind_labels(rt_bss_labels, 0, __th_1))
            )(map_put({}, "xa_bss_base", True))
            _xcol = xa_obj_check_extern_collisions(exts, def_m)
            ext_syms = xa_obj_x64_collect_exts(ncode, def_m, {}, None)
            acr_exts = xa_air_rt_pal_ext_names_loop(opt_rforms0, None)
            _xchk = xa_obj_check_exts(ext_syms, xa_obj_str_set_loop(acr_exts, xa_obj_allowed_exts_td(exts, td1)))
            exp_csyms = xa_obj_export_c_syms(exps, None)
            gdefs = (
                xa_append_fast(xa_ffi_lifecycle_names_for_tgt(pfx, td1), exp_csyms)
                if al_truthy(lib_p)
                else cons("main", exp_csyms)
            )
            return cons(
                xa_obj_elf_emit(
                    xa_emit_x64_obj_bundle_opts(
                        ncode,
                        ndata,
                        head(tail(rt_split)),
                        gdefs,
                        ext_syms,
                        [
                            cons(sym("lib-p"), lib_p),
                            cons(sym("lib-pfx"), pfx),
                            cons(sym("rt-bss-labels"), rt_bss_labels),
                            cons(sym("tc-r15"), True),
                            cons(sym("win64"), None),
                            cons(sym("target"), td1)
                        ]
                    )
                ),
                ffi
            )

# CLI entrypoint compiling an x86-64 Android ACR source file to a relocatable ELF64 .o (tc-r15, epoll reactor,
# Bionic pthreads); --gc-size sets the executable's main nursery.
# !caps: (!io !fs !try !jit)
def xa_acr_compile_x64_obj_cli():
    av = xa_obj_cli_after_dd(sys_argv())
    defaults = map_put(map_put({}, "target", "x86-64-linux-android"), "lib-prefix", "")
    opts = xa_obj_cli_parse(av, defaults)
    tgt = opts.get("target")
    out_obj = opts.get("out-obj")
    file_path = opts.get("file")
    lib_p = al_bool((not (opts.get("lib") is None)))
    lib_pfx = opts.get("lib-prefix")
    o2 = opts.get("o2")
    _chk1 = (
        True
        if (stringp(out_obj) and (al_len(out_obj) > 0))
        else raise_err("xa-acr-compile-x64-obj-cli: missing --out-obj <path.o>")
    )
    _chk2 = (
        True
        if (stringp(file_path) and (al_len(file_path) > 0))
        else raise_err("xa-acr-compile-x64-obj-cli: missing --file <path.aln>")
    )
    _chk3 = (
        raise_err(("Target error: --acr cannot be combined with --lib-tc=" + opts.get("lib-tc")))
        if (not (opts.get("lib-tc") is None))
        else True
    )
    _chk3w = (
        raise_err("Target error: --acr cannot be combined with --win64-leaf-tier2")
        if al_truthy(opts.get("win64-leaf-tier2"))
        else True
    )
    forms = xa_obj_read_forms_loop([file_path], None)
    return xa_acr_obj_write_outputs(opts, out_obj, xa_acr_compile_x64_obj_td_fpc(forms, tgt, o2, True, lib_p, lib_pfx, xa_obj_main_nursery_bytes_td(opts.get("gc-size"), xa_tgt_lookup(tgt)), opts.get("fp-contract")))

# Write an ACR object result (bytes . ffi) plus the optional --emit-header / --emit-modulemap outputs; returns out-obj.
# !caps: (!io !fs !try)
def xa_acr_obj_write_outputs(opts, out_obj, res):
    hdr = opts.get("emit-header")
    mm = opts.get("emit-modulemap")
    has_hdr = (stringp(hdr) and al_bool((al_len(hdr) > 0)))
    has_mm = (stringp(mm) and al_bool((al_len(mm) > 0)))
    ffi = tail(res)
    pfx = (opts.get("lib-prefix") if stringp(opts.get("lib-prefix")) else "")
    _mchk = (
        raise_err("acr-compile-obj: --emit-modulemap requires --emit-header <path>")
        if (al_truthy(has_mm) and (not al_truthy(has_hdr)))
        else True
    )
    hdr_text = (
        xa_ffi_emit_header_ext(
            (tail(ffi) if pairp(ffi) else None),
            (head(ffi) if pairp(ffi) else None),
            pfx
        )
        if al_truthy(has_hdr)
        else None
    )
    mm_text = (
        xa_ffi_emit_modulemap(
            xa_obj_modmap_name(pfx, hdr),
            xa_obj_modmap_hdr_ref(mm, hdr, xa_obj_safe_cwd())
        )
        if al_truthy(has_mm)
        else None
    )
    if al_truthy(has_hdr):
        xa_obj_check_out_path_safe(hdr, "--emit-header")
    else:
        True
    if al_truthy(has_mm):
        xa_obj_check_out_path_safe(mm, "--emit-modulemap")
    else:
        True
    xa_obj_check_out_path_safe(out_obj, "--out-obj")
    if al_truthy(has_hdr):
        write_file(hdr, hdr_text)
    if al_truthy(has_mm):
        write_file(mm, mm_text)
    xa_obj_write_file(out_obj, head(res))
    return out_obj

# Compile user Alien forms with the preemptive ACR green-actor runtime at -O1 into a packed ELF64.
# !caps: (!jit !io !try)
def xa_acr_compile_elf_packed(forms):
    return xa_acr_compile_user_forms(forms, None, True, "all", None, None)

# Compile user Alien forms with the preemptive ACR green-actor runtime at -O2 into a packed ELF64.
# !caps: (!jit !io !try)
def xa_acr_compile_elf_o2_packed(forms):
    return xa_acr_compile_user_forms(forms, True, True, "all", None, None)

# Compile user Alien forms with the cooperative (no-preempt ablation) ACR runtime at -O1 into a packed ELF64.
# !caps: (!jit !io !try)
def xa_acr_compile_elf_coop_packed(forms):
    return xa_acr_compile_user_forms(forms, None, None, "all", None, None)

# Options entry of the x86-64 ACR ELF build (the CLI uses it for `--caps`, `--check-contracts` and `-g`): `-O2`
# (o2-p), preemption (nil for `--acr-coop`), `--acr-rt-qos` stamping, the capability spec (nil means "all"),
# contract checks, and the `-g` source description of `xa-dwarf-elf-from-capture` (nil: packed image, else ELF bytes).
# !caps: (!jit !io !fs-ro !try)
def xa_acr_compile_elf_opts(forms, o2_p, preempt_p, rt_qos_p, caps_str, contracts, dbg):
    r = xa_acr_compile_user_forms((xa_acr_rt_qos_stamp_forms(forms) if al_truthy(rt_qos_p) else forms), o2_p, preempt_p, (caps_str if stringp(caps_str) else "all"), contracts, (None if (dbg is None) else xa_dws_ctx(nth(1, dbg))))
    if (dbg is None):
        return r
    elif (vecp(r) and al_eq(al_at(r, 0), sym("xa-dwarf-capture"))):
        return xa_dwarf_elf_from_capture(r, dbg, None)
    else:
        raise RuntimeError("-g: internal error: the ACR x86-64 pipeline dropped the debug-info request")

# Print one self-test result line cleanly regardless of whether the check returned a string or value.
# local
# !caps: !io
def xa_acr_c_show_selftest(res):
    return print((res if stringp(res) else str(res)))

# True when the quad right after (label lbl) in normalized .data xs holds exactly v.
def xa_acr_c_quad_after_p(xs, lbl, v):
    if ((xs is None) or (tail(xs) is None)):
        return None
    elif (al_equal(head(head(xs)), 0) and al_equal(nth(1, head(xs)), lbl)):
        return (al_equal(head(head(tail(xs))), 46) and al_equal(nth(1, head(tail(xs))), v))
    else:
        return xa_acr_c_quad_after_p(tail(xs), lbl, v)

# Self-test the green-stack frame accounting behind the guard margin: pushes, `sub rsp, +k`, `add rsp, -k`,
# `lea rsp, [rsp - k]`, `and rsp`, ignoring positive stack restores, running max, and fail-closed .data patching.
# !caps: (!try)
def xa_acr_selftest_frame_guard():
    ir = [
        [0, "xfn_fg"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [18, 5],
        [1, 5, 4],
        [20, 3],
        [18, 3],
        [20, 7],
        [12, 4, 4096],
        [11, 4, -64],
        [11, 4, 64],
        [14, 4, 4, -128],
        [14, 4, 4, 128],
        [31, 4, -16],
        [9, "rt_acr_poll"],
        [1, 4, 5],
        [19, 5],
        [21]
    ]
    fb = xa_acr_c_frame_bytes(ir, 8)
    mf = xa_acr_c_max_frame(xa_acr_c_max_frame(0, ir), [[21]])
    dn = xa_norm_insts(xa_acr_rt_data_ir())
    pd = xa_acr_c_patch_max_frame(dn, 12345, None)
    miss = xa_try((lambda : xa_acr_c_patch_max_frame([[0, "acr_other"], [46, 0]], 1, None)))
    if (not al_equal(fb, 4344)):
        raise RuntimeError(("acr-frame-guard-selftest: frame bytes " + str(fb) + " != 4344"))
    elif (not al_equal(mf, 4344)):
        raise RuntimeError(("acr-frame-guard-selftest: max frame " + str(mf) + " != 4344"))
    elif (not al_truthy(xa_acr_c_quad_after_p(pd, "acr_max_frame", 12345))):
        raise RuntimeError("acr-frame-guard-selftest: acr_max_frame was not patched")
    elif (not al_equal(xa_list_len(pd), xa_list_len(dn))):
        raise RuntimeError("acr-frame-guard-selftest: patch changed the .data length")
    elif (vecp(miss) and al_eq(al_at(miss, 0), sym("ok"))):
        raise RuntimeError("acr-frame-guard-selftest: missing acr_max_frame label accepted")
    else:
        return "acr-frame-guard-selftest ok (frame=4344, patch + fail-closed)"

# True when normalized x86-64 IR contains a raw byte run starting with the GS segment prefix (0x65, the GS poll) or
# FSGSBASE, or a `syscall` right after `mov eax, n` for n in nums.
# local
def xa_acr_x64_ir_bad_android_p(ir, nums, prev):
    if (ir is None):
        return None
    elif al_truthy((
        lambda ins:
            (
                al_bool(al_num_eq(head(ins), xa_op_id("ascii"))) and
                (
                    stringp(nth(1, ins)) and
                    (
                        al_bool((al_len(nth(1, ins)) > 0)) and
                        (
                            al_bool(al_num_eq(al_at(nth(1, ins), 0), 101)) or
                            (
                                al_bool((al_len(nth(1, ins)) > 3)) and
                                (
                                    al_bool(al_num_eq(al_at(nth(1, ins), 0), 243)) and
                                    (
                                        al_bool(al_num_eq(al_at(nth(1, ins), 2), 15)) and
                                        al_bool(al_num_eq(al_at(nth(1, ins), 3), 174))
                                    )
                                )
                            )
                        )
                    )
                )
            )
    )(head(ir))):
        return True
    elif (al_num_eq(head(head(ir)), xa_op_id("syscall")) and
        pairp(prev) and
        al_num_eq(head(prev), xa_op_id("mov-ri")) and
        al_equal(nth(1, prev), 0) and
        (not (member(nth(2, prev), nums) is None))):
        return True
    else:
        return xa_acr_x64_ir_bad_android_p(tail(ir), nums, head(ir))

# Self-test the x86-64 Android (tc-r15) ACR manifest: it validates, its handwritten IR has zero %gs / FSGSBASE bytes
# and zero arch_prctl / clone / clone3 / io_uring / epoll_pwait2 syscalls, and the Linux manifest keeps the GS poll.
# !caps: (!jit !io !try)
def xa_acr_selftest_x64_android():
    man = xa_acr_c_full_manifest_r15(True)
    vr = xa_acr_validate_manifest(man)
    asm_r15 = xa_norm_insts(xa_acr_man_extra_asm_ir(man))
    asm_lnx = xa_norm_insts(xa_acr_man_extra_asm_ir(xa_acr_c_full_manifest()))
    if (not al_truthy(xa_acr_ok_p(vr))):
        raise RuntimeError(("acr-x64-android-selftest: manifest failed: " + tail(vr)))
    elif al_truthy(xa_acr_x64_ir_bad_android_p(asm_r15, [158, 56, 435, 425, 426, 427, 441], None)):
        raise RuntimeError("acr-x64-android-selftest: tc-r15 ACR IR touches %gs/FSGSBASE or issues a seccomp-blocked syscall")
    elif (not al_truthy(xa_acr_x64_ir_bad_android_p(asm_lnx, [158], None))):
        raise RuntimeError("acr-x64-android-selftest: Linux ACR IR lost its GS poll / ARCH_SET_GS fallback (detector broken)")
    else:
        return "acr-x64-android-selftest ok (tc-r15 switch + poll, zero %gs / arch_prctl / blocked syscalls)"

# True when nested S-expression `form` contains a sublist equal to `needle` (bounded worklist scan, Stage-0 safe).
# local
def xa_acr_c_form_has_sub_p(wl, needle):
    if (wl is None):
        return None
    elif al_equal(head(wl), needle):
        return True
    elif pairp(head(wl)):
        return xa_acr_c_form_has_sub_p(cons(head(head(wl)), cons(tail(head(wl)), tail(wl))), needle)
    else:
        return xa_acr_c_form_has_sub_p(tail(wl), needle)

# Find named `(routine name ...)` form in `forms`, or nil.
# local
def xa_acr_c_find_routine(forms, name):
    if (forms is None):
        return None
    elif (pairp(head(forms)) and
        al_equal(str(head(head(forms))), "routine") and
        al_equal(nth(1, head(forms)), name)):
        return head(forms)
    else:
        return xa_acr_c_find_routine(tail(forms), name)

# Verify rt_acr_spawn and rt_acr_deliver_msg preserve the ql <= 2 Dekker StoreLoad + napping-peer wake trigger.
# local
def xa_acr_c_check_dekker_peer_wake():
    rforms = xa_acr_man_rt_forms(xa_acr_rt_manifest())
    sp = xa_acr_c_find_routine(rforms, "rt_acr_spawn_enqueue")
    dl = xa_acr_c_find_routine(rforms, "rt_acr_deliver_msg")
    ql_pat = [sym("<="), sym("ql"), 2]
    if (not ((not (sp is None)) and
        (not (dl is None)) and
        al_truthy(xa_acr_c_form_has_sub_p([sp], ql_pat)) and
        al_truthy(xa_acr_c_form_has_sub_p([dl], ql_pat)))):
        raise RuntimeError("acr-selftest: rt_acr_spawn_enqueue or rt_acr_deliver_msg missing (<= ql 2) Dekker/napping-peer wake gate")
    else:
        return True

# Run all ACR compiler self-tests (manifest validation, ASM signatures, runtime, dirty-io, reactor, pass,
# par, green-stack frame-guard accounting, opt-in soft-real-time QoS, and the x86-64 Android tc-r15 manifest).
# !caps: (!jit !io !try)
def xa_acr_selftest_all():
    _dk = xa_acr_c_check_dekker_peer_wake()
    r1 = xa_acr_selftest_manifest()
    _1 = xa_acr_c_show_selftest(r1)
    r2 = xa_acr_selftest_asm_signature()
    _2 = xa_acr_c_show_selftest(r2)
    r3 = xa_acr_selftest_runtime()
    _3 = xa_acr_c_show_selftest(r3)
    r4 = xa_acr_selftest_dirty_io()
    _4 = xa_acr_c_show_selftest(r4)
    r5 = xa_acr_selftest_reactor()
    _5 = xa_acr_c_show_selftest(r5)
    r6 = xa_acr_selftest_pass()
    _6 = xa_acr_c_show_selftest(r6)
    r7 = xa_acr_selftest_par()
    _7 = xa_acr_c_show_selftest(r7)
    r8 = xa_acr_selftest_frame_guard()
    _8 = xa_acr_c_show_selftest(r8)
    r9 = xa_acr_selftest_rt_qos()
    _9 = xa_acr_c_show_selftest(r9)
    r10 = xa_acr_selftest_x64_android()
    _10 = xa_acr_c_show_selftest(r10)
    return "acr-selftest-all ok (10/10)"

