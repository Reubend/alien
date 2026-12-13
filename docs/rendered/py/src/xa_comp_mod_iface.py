# [Alien pure view (python) | 254 fns, 0 structs | 32 effectful]
# effects: sys-exec=2, xa-jit-call=1, io=5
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Emit the stdlib runtime-bridge hook trampolines (`xfn___xa_*` -> `xfn:xa-std-*`) for an x86-64 AIR XAO unit
# when forced (the `std_` module) or when the unit itself defines `xa-std-parse-lisp`.
def xa_xao_opt_hooks_air_x64(local_set, force_2):
    if (not (al_truthy(force_2) or (not (xa_sb_get("xa-std-parse-lisp", local_set) is None)))):
        return None
    else:
        return reverse(
            xa_asm(
                None,
                label("xfn___xa_parse_lisp"),
                jmp("xfn:xa-std-parse-lisp"),
                label("xfn___xa_format_sexp"),
                jmp("xfn:xa-std-format-sexp"),
                label("xfn___xa_format_program"),
                jmp("xfn:xa-std-format-program"),
                label("xfn___xa_sort_keys"),
                jmp("xfn:xa-std-sort-keys"),
                label("xfn___xa_f64_parse"),
                jmp("xfn:xa-std-f64-parse")
            )
        )

# Read `-O2` or `--O2` after the compiler's `--` delimiter (nil in Stage-0 where sys-argv is unavailable).
def xa_cli_o2_loop(av):
    if (av is None):
        return None
    elif (al_equal(head(av), "-O2") or al_equal(head(av), "--O2")):
        return True
    else:
        return xa_cli_o2_loop(tail(av))

# True when `-O2` or `--O2` was passed after `--` to the native compiler process.
# !caps: (!io !try)
def xa_cli_o2_p():
    r = xa_try((lambda : sys_argv()))
    if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1))):
        return xa_cli_o2_loop(xa_obj_cli_after_dd(tail(al_at(r, 1))))
    else:
        return None

# Scan post-`--` driver flags for `--acr` (preemptive) or `--acr-coop` (cooperative), returning `'acr`, `'acr-coop`, or `nil`.
def xa_cli_acr_loop(av, mode):
    if (av is None):
        return mode
    elif al_equal(head(av), "--acr-coop"):
        return xa_cli_acr_loop(tail(av), sym("acr-coop"))
    elif al_equal(head(av), "--acr"):
        return xa_cli_acr_loop(tail(av), (mode if al_eq(mode, sym("acr-coop")) else sym("acr")))
    else:
        return xa_cli_acr_loop(tail(av), mode)

# Read the opt-in ACR mode (`'acr`, `'acr-coop`, or `nil`) after `--` (nil in Stage-0 where sys-argv is unavailable).
# !caps: (!io !try)
def xa_cli_acr_mode():
    r = xa_try((lambda : sys_argv()))
    if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1))):
        return xa_cli_acr_loop(xa_obj_cli_after_dd(tail(al_at(r, 1))), None)
    else:
        return None

# Build `n` synthetic `val` parameter specs `((p0 val) ...)` and populate `valtbl`/`valord` for an external AIR stub.
def xa_xao_acr_stub_params(i, n, ps, vt, vo):
    if (i >= n):
        return [reverse(ps), vt, reverse(vo)]
    else:
        pnm = ("xp" + str(i))
        return xa_xao_acr_stub_params(al_wrap((i + 1)), n, cons([pnm, "val"], ps), map_put(vt, pnm, ["val", "param"]), cons(pnm, vo))

# Build `n` `"val"` return type names and matching `(imm-nil)` return operands for an external AIR stub.
def xa_xao_acr_stub_rets(n, tys, ops):
    if (n <= 0):
        return cons(tys, ops)
    else:
        return xa_xao_acr_stub_rets(al_wrap((n - 1)), cons("val", tys), cons([sym("imm-nil")], ops))

# Construct one synthetic 1-block `air-fn` stub matching an `ext-sigs` entry `(arity retcnt capmask)` so
# `xa-acr-audit-and-rewrite-mod` can verify sibling calls/closures and validate cross-unit ACR hook stubs.
def xa_xao_acr_stub_fn(nm, sig):
    ar = nth(0, sig)
    rc = nth(1, sig)
    cmask = nth(2, sig)
    pr = xa_xao_acr_stub_params(0, ar, None, {}, None)
    nret = (8 if (rc < 0) else (rc if (rc > 1) else 1))
    rr = xa_xao_acr_stub_rets(nret, None, None)
    attrs = (["var-results"] if (rc < 0) else None)
    blk = xa_air_mk_blk(0, "entry", nth(0, pr), [], xa_air_mk_term("ret", tail(rr), None, None), None)
    return xa_air_mk_fn(
        nm,
        nth(0, pr),
        head(rr),
        0,
        cmask,
        [blk],
        nth(1, pr),
        nth(2, pr),
        map_put({}, "entry", 0),
        attrs
    )

# Convert every entry of `ext-sigs` into a temporary trailing stub `air-fn` for ACR auditing/verification.
def xa_xao_acr_ext_stubs(ks, ext_sigs, acc):
    if (ks is None):
        return reverse(acc)
    else:
        k = head(ks)
        return xa_xao_acr_ext_stubs(tail(ks), ext_sigs, cons(xa_xao_acr_stub_fn(k, ext_sigs.get(k)), acc))

# Keep the first `n` elements of `xs` in order.
def xa_xao_take_n(xs, n, acc):
    if ((n <= 0) or (xs is None)):
        return reverse(acc)
    else:
        return xa_xao_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))

# Run ACR auditing, actor/hook rewriting, FFI pointer rematerialization, and preemption-poll insertion on an XAO AIR-L
# module, using temporary stubs for `ext-sigs` during `xa-acr-audit-and-rewrite-mod` and restoring conservative external
# call effects afterwards.
def xa_xao_acr_rewrite_lmod(lmod, cmod0b, ext_sigs, preempt_p):
    if al_truthy(xa_air_rt_mod_uses_jit_p(lmod)):
        raise RuntimeError("acr-compile: JIT-host compilation is not supported by the ACR runtime")
    else:
        real_fns = xa_air_mod_funcs(lmod)
        n_real = xa_list_len(real_fns)
        stubs = (None if (ext_sigs is None) else xa_xao_acr_ext_stubs(map_keys(ext_sigs), ext_sigs, None))
        lmod_ext = (
            lmod
            if (stubs is None)
            else xa_air_mk_mod(
                xa_air_mod_name(lmod),
                xa_air_mod_data(lmod),
                xa_append_fast(real_fns, stubs),
                xa_air_mod_attrs(lmod)
            )
        )
        bclo0 = xa_air_rt_collect_bclo_refs(lmod, cmod0b)
        pr = xa_acr_audit_and_rewrite_mod(lmod_ext, cmod0b, bclo0, preempt_p)
        lmod1 = nth(0, pr)
        if (stubs is None):
            return lmod1
        else:
            kept = xa_xao_take_n(xa_air_mod_funcs(lmod1), n_real, None)
            fixed = xa_air_l_fix_effects_opts(kept, None)
            return xa_air_mk_mod(xa_air_mod_name(lmod1), xa_air_mod_data(lmod1), fixed, xa_air_mod_attrs(lmod1))

# Conservative stack-frame byte bound for one normalized x86-64 function IR list (matching `xa-acr-c-frame-bytes`).
def xa_xao_acr_frame_bytes(ir_list, acc):
    if (ir_list is None):
        return acc
    else:
        ins = head(ir_list)
        op = (head(ins) if pairp(ins) else -1)
        add = (8 if (al_equal(op, 18) or al_equal(op, 20)) else ((lambda k: (k if (al_equal(nth(1, ins), 4) and numberp(k) and (k > 0)) else 0))(nth(2, ins)) if al_equal(op, 12) else ((
            lambda k:
                ((0 - k) if (al_equal(nth(1, ins), 4) and numberp(k) and (k < 0)) else 0)
        )(nth(2, ins)) if al_equal(op, 11) else ((
            lambda k:
                (
                    (0 - k)
                    if (al_equal(nth(1, ins), 4) and al_equal(nth(2, ins), 4) and numberp(k) and (k < 0))
                    else 0
                )
        )(nth(3, ins)) if al_equal(op, 14) else ((16 if al_equal(nth(1, ins), 4) else 0) if al_equal(op, 31) else 0)))))
        return xa_xao_acr_frame_bytes(tail(ir_list), (acc + add))

# Prefix `.Lacr_p_` / `.Lacr_pr_` inline poll labels with `objid` so they stay unit-local and never collide on COMDAT.
def xa_xao_acr_loc_lbl(s, objid):
    if (not stringp(s)):
        return s
    elif ((al_len(s) >= 8) and al_equal(al_sub(s, 0, 8), ".Lacr_p_")):
        return (objid + ("xap_" + al_sub(s, 8, al_len(s))))
    elif ((al_len(s) >= 9) and al_equal(al_sub(s, 0, 9), ".Lacr_pr_")):
        return (objid + ("xapr_" + al_sub(s, 9, al_len(s))))
    else:
        return s

# Rewrite `.Lacr_p_*` / `.Lacr_pr_*` labels inside one compiled x86-64 function IR list to unit-local `objid`-prefixed names.
def xa_xao_acr_loc_ir(xs, objid, acc):
    if (xs is None):
        return reverse(acc)
    else:
        ins = head(xs)
        op = (head(ins) if pairp(ins) else -1)
        nins = ([op, xa_xao_acr_loc_lbl(nth(1, ins), objid)] if (al_equal(op, 0) or al_equal(op, 7) or al_equal(op, 8)) else ([op, nth(1, ins), xa_xao_acr_loc_lbl(nth(2, ins), objid)] if (al_equal(op, 5) or al_equal(op, 6)) else ins))
        return xa_xao_acr_loc_ir(tail(xs), objid, cons(nins, acc))

# Peephole, optionally inline ACR preemption polls + verify post-RA CFG + localize poll labels, and track max frame bytes.
# Returns `(cons flat-rev-acc max-frame)`.
def xa_air_xao_x64_flatten_irs_acr(irs, fns, mod, objid, preempt_p, jtbl_map, acc, mf):
    if (irs is None):
        return cons(acc, mf)
    else:
        opt0 = xa_peephole_for_mod(head(irs), mod)
        fname = (xa_air_fn_name(head(fns)) if pairp(fns) else "xao_fn")
        opt1 = (xa_acr_inline_poll_x64(opt0, fname, None) if al_truthy(preempt_p) else opt0)
        _ver = (
            (
                lambda vr:
                    (
                        True
                        if (pairp(vr) and al_truthy(head(vr)))
                        else raise_err(("acr-compile: post-RA CFG verification failed in " + fname))
                    )
            )(xa_acr_verify_post_ra_cfg_norm_pfx(fname, opt1, jtbl_map, None, objid))
            if al_truthy(preempt_p)
            else True
        )
        opt = (xa_xao_acr_loc_ir(opt1, objid, None) if al_truthy(preempt_p) else opt1)
        fb = xa_xao_acr_frame_bytes(opt, 8)
        mf2 = (fb if (fb > mf) else mf)
        return xa_air_xao_x64_flatten_irs_acr(tail(irs), (tail(fns) if pairp(fns) else None), mod, objid, preempt_p, jtbl_map, xa_rev_prepend(opt, acc), mf2)

# Emit a startup `acr_max_frame = max(acr_max_frame, unit-mf)` guard when an ACR unit claims more than 4096 bytes.
def xa_xao_acr_bump_mf_ir(objid, unit_mf, buf):
    if (unit_mf <= 4096):
        return buf
    else:
        ok_lbl = (objid + "xmf_ok")
        return xa_asm(
            buf,
            mov_rrip(0, "acr_max_frame"),
            mov_ri(1, unit_mf),
            cmp_rr(0, 1),
            jcc("ge", ok_lbl),
            mov_ripr("acr_max_frame", 1),
            label(ok_lbl)
        )

# Peephole each per-function x86-64 IR list and prepend it (reversed) onto one flat XAO text accumulator.
def xa_air_xao_x64_flatten_irs(irs, mod, acc):
    if (irs is None):
        return acc
    else:
        opt = xa_peephole_for_mod(head(irs), mod)
        return xa_air_xao_x64_flatten_irs(tail(irs), mod, xa_rev_prepend(opt, acc))

# Emit pre-interned `(weight qid . datum)` quotes in order as straight-line `xq_*` slot stores onto a reverse IR
# accumulator, using M4b's buffer-based quote emitter for AIR XAO7 init.
def xa_air_xao_x64_quotes_buf(wquos, qenv, acc):
    if (wquos is None):
        return acc
    else:
        ent = tail(head(wquos))
        qlbl = xa_init_qenv_lbl("xq_", head(ent), al_at(qenv, 3))
        a1 = xa_init_emit_qval_buf(tail(ent), 0, qenv, acc)
        return xa_air_xao_x64_quotes_buf(tail(wquos), qenv, xa_asm(a1, mov_ripr(qlbl, 0)))

# Build an XAO unit's `initlbl` routine (symbol/bignum interning, optional ACR `acr_max_frame` bump, and quoted data)
# and, when top-level forms exist, a separate `xa_top_<objpfx>` routine calling the synthetic top-level function.
def xa_air_xao_x64_init_ir_acr(initlbl, allowskip, cmod, top_fn, fn_lbl_map, acr_mf):
    qmod0 = xa_cmod_upd(cmod, _code, None, _cold, None)
    pi = xa_init_preintern_quotes(reverse(xa_cmod_xcmquos(qmod0)), 0, 0, 0, None, qmod0)
    smod2 = nth(3, pi)
    objpfx = xa_cmod_xcmobjpfx(smod2)
    qenv = [xa_cmod_xcmsyms(smod2), xa_cmod_xcmstrs(smod2), xa_cmod_xcmbigs(smod2), objpfx]
    nslots0 = (3 + nth(0, pi))
    nslots = (al_wrap((nslots0 + 1)) if al_num_eq((nslots0 & 1), 0) else nslots0)
    buf = xa_asm(None, label(initlbl))
    buf_2 = xa_rt_pro_with(nslots, 0, buf)
    buf_3 = (xa_xao_acr_bump_mf_ir(objpfx, acr_mf, buf_2) if (acr_mf > 4096) else buf_2)
    buf_4 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod2)), objpfx, buf_3)
    buf_5 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_4)
    buf_6 = xa_air_xao_x64_quotes_buf(nth(2, pi), qenv, buf_5)
    has_top = (True if (not (xa_cmod_xcmtops(smod2) is None)) else xa_sb_has_p(top_fn, fn_lbl_map))
    topcode = (xa_asm(None, call(xa_be_x64_fn_lbl(top_fn, fn_lbl_map))) if al_truthy(has_top) else None)
    split_p = (al_bool((xa_cmod_sandbox_p(smod2) is None)) if al_truthy(allowskip) else None)
    tpr = (xa_emit_init_topcode(topcode, allowskip, smod2, buf_6) if (not al_truthy(split_p)) else (cons(buf_6, smod2) if (topcode is None) else xa_emit_init_topcode(
        topcode,
        True,
        smod2,
        xa_rt_pro_with(nslots, 0, xa_asm(xa_rt_epi_onto(buf_6), label(("xa_top_" + objpfx))))
    )))
    smod2b = tail(tpr)
    buf_7 = xa_rt_epi_onto(head(tpr))
    opt = xa_peephole_for_mod(reverse(buf_7), smod2b)
    smod3 = xa_cmod_upd(smod2b, _code, None)
    return cons(smod3, opt)

# Standard non-ACR wrapper for `xa-air-xao-x64-init-ir-acr`.
def xa_air_xao_x64_init_ir_as(initlbl, allowskip, cmod, top_fn, fn_lbl_map):
    return xa_air_xao_x64_init_ir_acr(initlbl, allowskip, cmod, top_fn, fn_lbl_map, 0)

# Parallel XAO codegen worker: compile one slice of AIR-L functions to x86-64 IR lists on a code-reset copy of
# the pre-interned module with a disjoint label-id base; returns the `xa-be-x64-compile-mod-loop-opts` result.
def xa_air_xao_x64_par_chunk(task):
    base_id = nth(0, task)
    chunk_funcs = nth(1, task)
    cmod = nth(2, task)
    fn_lbl_map = nth(3, task)
    data_map = nth(4, task)
    m0 = xa_cmod_upd(
        cmod,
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
    return xa_be_x64_compile_mod_loop_opts(chunk_funcs, fn_lbl_map, data_map, m0, None, None, None)

# Merge parallel XAO worker results in chunk order: concatenate IR lists and fold each worker's new
# symbol/string/bignum/quote/data interns back into the master module; propagates the first worker error.
def xa_air_xao_x64_par_merge(res_vec, idx, nchunks, cmod, new_id, irs_rev, syms, symord, strs, strord, bigs, bigord, quos, data):
    if (idx >= nchunks):
        return xa_air_ok(
            [
                reverse(irs_rev),
                xa_cmod_upd(
                    cmod,
                    _code,
                    None,
                    _cold,
                    None,
                    _id,
                    new_id,
                    _syms,
                    syms,
                    _symord,
                    symord,
                    _strs,
                    strs,
                    _strord,
                    strord,
                    _bigs,
                    bigs,
                    _bigord,
                    bigord,
                    _quos,
                    quos,
                    _data,
                    data
                )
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
            return xa_air_xao_x64_par_merge(res_vec, al_wrap((idx + 1)), nchunks, cmod, new_id, xa_rev_prepend(cirs, irs_rev), xa_par_merge_intern_map(csymord, syms), xa_append_fast(csymord, symord), xa_par_merge_intern_map(cstrord, strs), xa_append_fast(cstrord, strord), xa_par_merge_intern_map(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(xa_cmod_xcmquos(cm), quos), xa_append_fast(xa_cmod_xcmdata(cm), data))

# Compile XAO functions sequentially for checked builds or below 32 functions, otherwise use pre-interned workers.
def xa_air_xao_x64_compile_par(funcs, mod_data, fn_lbl_map, data_map, cmod, check_p):
    nfuncs = xa_list_len(funcs)
    if (al_truthy(check_p) or (nfuncs < 32)):
        return xa_be_x64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, None, check_p, None)
    else:
        cmodp = (cmod if (mod_data is None) else xa_air_preintern_data_loop(mod_data, cmod))
        nworkers = 8
        q = al_div(nfuncs, nworkers)
        r = (nfuncs % nworkers)
        id0 = xa_cmod_xcmid(cmodp)
        tasks = xa_air_split_chunks_loop(
            funcs,
            0,
            nworkers,
            q,
            r,
            id0,
            10000000,
            cmodp,
            fn_lbl_map,
            data_map,
            None,
            None,
            None
        )
        res_vec = pmap_vec(xa_air_xao_x64_par_chunk, tasks)
        new_id = (id0 + ((nworkers + 1) * 10000000))
        return xa_air_xao_x64_par_merge(res_vec, 0, nworkers, cmodp, new_id, None, xa_cmod_xcmsyms(cmodp), xa_cmod_xcmsymord(cmodp), xa_cmod_xcmstrs(cmodp), xa_cmod_xcmstrord(cmodp), xa_cmod_xcmbigs(cmodp), xa_cmod_xcmbigord(cmodp), xa_cmod_xcmquos(cmodp), xa_cmod_xcmdata(cmodp))

# Compile one x86-64 incremental module through the AIR pipeline (shared XAO frontend, optional -O2 / ACR passes,
# AIR lowering/opt, AIR x86-64 codegen for the portable or ACR runtime) into `XAO1` text or `XAO7` binary.
# !caps: (!jit !io !try)
def xa_compile_xao_air_x64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, xao7_p, xme_p):
    ifm = xa_xif_pick_item_metas(ifitems, None)
    unit = xa_nt_unit(forms0, xme_p)
    mforms = xa_expand_program_if(head(unit), ifm)
    privmap = xa_mod_unit_privmap(head(unit), ifm, tail(unit))
    _pchk = xa_check_pure_syntax(mforms)
    no_tc = xa_cli_no_typecheck_p()
    strict_tc = (None if al_equal(objid, "std_") else xa_cli_strict_types_p())
    o2 = xa_cli_o2_p()
    acr_mode = xa_cli_acr_mode()
    preempt_p = al_eq(acr_mode, sym("acr"))
    mod0a = xa_cmod_new()
    cflags = (
        xa_cflags_with_tc(None, no_tc, strict_tc)
        if (al_truthy(no_tc) or al_truthy(strict_tc))
        else None
    )
    mod0b = (
        xa_cmod_upd(mod0a, _o2, [o2, None, None, cflags])
        if (al_truthy(o2) or al_truthy(no_tc) or al_truthy(strict_tc))
        else mod0a
    )
    mod0c = (xa_cmod_with_acr_preempt(mod0b) if al_truthy(preempt_p) else mod0b)
    mod0 = xa_xao_cmod_fp_contract(xa_cmod_upd(mod0c, _objpfx, objid))
    mod0e = xa_xao_seed_externs(extalist, mod0)
    mod1a = xa_xif_scan_unit(mforms, objid, xa_tgx_ext_items(ifitems), ifm, privmap, mod0e)
    _ffi = xa_ffi_validate_mod(mod1a)
    gen_refs = xa_xao_gen_std_refs(xa_cmod_xcmfuns(mod1a))
    mod1 = xa_rstl_lower_cmod(xa_xao_seed_gen_refs(gen_refs, mod1a))
    mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, None))
    mod1s0 = xa_shake_mod(xa_trm_keep_impls(mod1u), None)
    mod1s = (
        mod1s0
        if al_eq(xa_cmod_xcmfunord(mod1s0), xa_cmod_xcmfunord(mod1u))
        else xa_check_fn_caps_mod(mod1s0, None)
    )
    mod1f = xa_infer_fixparams(mod1s)
    mres0 = (
        xa_o2_mres_build(xa_cmod_xcmfunord(mod1f), xa_cmod_xcmfuns(mod1f), None)
        if al_truthy(o2)
        else None
    )
    mod1ty0 = (
        xa_air_prep_cmod_canon_tail(mod1f, mres0, True)
        if al_truthy(o2)
        else xa_infer_types_mod(mod1f)
    )
    mod1ty = xa_xao_eta_wrap_effpoly_mod(mod1ty0)
    local_set = xa_build_name_set(xa_cmod_xcmfunord(mod1ty), None)
    extalist1 = xa_xao_gen_ref_externs(gen_refs, local_set, extalist)
    alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm))
    mv_ret_map = xa_xao_a64_mv_ret_map(xa_tgx_ext_items(ifitems), alias_metas, {})
    ext_sigs = xa_xao_a64_ext_sigs_loop(extalist1, local_set, mv_ret_map, {})
    fn_lbl_map_ext = xa_xao_a64_ext_lbls_loop(extalist1, local_set, {})
    top_fn = xa_air_pick_top_fn_pfx(xa_cmod_xcmfuns(mod1ty), fn_lbl_map_ext, ("xa_top_" + objid), 0)
    lr = xa_air_l_lower_mod_cmod_opts(mod1ty, top_fn, [("xao_" + objid), True, ext_sigs])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    mod_data = xa_air_mod_data(hmod)
    fn_lbl_map_loc = xa_air_build_fn_lbl_map(mod1ty, top_fn)
    fn_lbl_map0 = xa_xao_a64_overlay_map(map_keys(fn_lbl_map_loc), fn_lbl_map_loc, fn_lbl_map_ext)
    data_map = xa_air_build_data_map_loop(mod_data, {})
    lmod0 = xa_air_opt_compile_hmod(None, hmod)
    lmod = (xa_xao_acr_rewrite_lmod(lmod0, mod1ty, ext_sigs, preempt_p) if al_truthy(acr_mode) else lmod0)
    verify_ir = xa_cli_verify_ir_p()
    _verify = (
        xa_air_m4b_require_verified(xa_air_verify_mod_ext_opts(lmod, None, ext_sigs))
        if al_truthy(verify_ir)
        else True
    )
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map1 = xa_air_reg_lifted_lams_pfx_loop(lfuncs, fn_lbl_map0, objid, 0)
    fn_lbl_map = (xa_acr_all_bclo_fn_lbls(fn_lbl_map1) if al_truthy(acr_mode) else fn_lbl_map1)
    cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, mod1ty)
    f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None)
    u_res = xa_air_xao_x64_compile_par(head(f_sp), mod_data, fn_lbl_map, data_map, cmod0b, verify_ir)
    u_pl = (raise_err(tail(u_res)) if al_truthy(xa_air_err_p(u_res)) else tail(u_res))
    u_irs = nth(0, u_pl)
    cmod0c1 = xa_cmod_upd(nth(1, u_pl), _code, None)
    t_res = (
        xa_air_ok([None, cmod0c1])
        if (tail(f_sp) is None)
        else xa_air_xao_x64_compile_par(tail(f_sp), mod_data, fn_lbl_map, data_map, cmod0c1, verify_ir)
    )
    t_pl = (raise_err(tail(t_res)) if al_truthy(xa_air_err_p(t_res)) else tail(t_res))
    t_irs = nth(0, t_pl)
    cmod0c = xa_cmod_upd(nth(1, t_pl), _code, None)
    jtbl_map = (
        xa_acr_extract_jtbls_pfx(xa_cmod_xcmdata(cmod0c), None, None, {}, (objid + "xjtbl_"))
        if al_truthy(preempt_p)
        else None
    )
    u_flat = (
        xa_air_xao_x64_flatten_irs_acr(u_irs, head(f_sp), cmod0c, objid, preempt_p, jtbl_map, None, 0)
        if al_truthy(acr_mode)
        else cons(xa_air_xao_x64_flatten_irs(u_irs, cmod0c, None), 0)
    )
    bt_end_lbl = (objid + "xbt_end")
    t_flat = (
        xa_air_xao_x64_flatten_irs_acr(t_irs, tail(f_sp), cmod0c, objid, preempt_p, jtbl_map, xa_asm(head(u_flat), label(bt_end_lbl)), tail(u_flat))
        if al_truthy(acr_mode)
        else cons(xa_air_xao_x64_flatten_irs(t_irs, cmod0c, xa_asm(head(u_flat), label(bt_end_lbl))), 0)
    )
    hook_ir = xa_xao_opt_hooks_air_x64(local_set, forcehooks)
    initlbl = ("xa_init_" + objid)
    ipr = xa_air_xao_x64_init_ir_acr(initlbl, True, cmod0c, top_fn, fn_lbl_map, (tail(t_flat) if al_truthy(acr_mode) else 0))
    mod5 = head(ipr)
    init_ir = tail(ipr)
    code_forms = reverse(xa_rev_prepend(init_ir, xa_rev_prepend(hook_ir, head(t_flat))))
    tres0 = (xa_xao_enc_text_bin(code_forms) if al_truthy(xao7_p) else xa_xao_enc_text(code_forms))
    ute_pr = xa_xao_extract_user_text_end(nth(2, tres0), bt_end_lbl, None)
    user_text_end = head(ute_pr)
    tres = [nth(0, tres0), nth(1, tres0), tail(ute_pr), nth(3, tres0)]
    g2 = xa_emit_data_bigslots(reverse(xa_cmod_xcmbigord(mod5)), mod5, None)
    g3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod5)), mod5, g2)
    g4 = xa_emit_data_symslots(reverse(xa_cmod_xcmsymord(mod5)), mod5, g3)
    gres = (xa_xao_enc_data_bin(reverse(g4)) if al_truthy(xao7_p) else xa_xao_enc_data(reverse(g4)))
    m1 = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod5)), mod5, None)
    mres = (xa_xao_enc_data_bin(reverse(m1)) if al_truthy(xao7_p) else xa_xao_enc_data(reverse(m1)))
    c1 = xa_emit_data_symstrs(reverse(xa_cmod_xcmsymord(mod5)), mod5, None)
    c2 = xa_emit_data_bigstrs(reverse(xa_cmod_xcmbigord(mod5)), mod5, c1)
    c3 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod5)), mod5, c2)
    c4 = xa_rev_prepend(reverse(xa_cmod_xcmdata(mod5)), c3)
    c5 = xa_emit_data_fnclos(xa_cmod_xcmfunord(mod5), mod5, c4)
    cres = (xa_xao_enc_data_bin(reverse(c5)) if al_truthy(xao7_p) else xa_xao_enc_data(reverse(c5)))
    expnames = xa_export_names_for(mod5)
    return xa_xao_abi_desc_emit(
        mod5,
        lmod,
        xao7_p,
        (
            xa_xao7_format(objid, initlbl, None, tres, gres, mres, cres, expnames, mod5, None, user_text_end)
            if al_truthy(xao7_p)
            else xa_xao_format(objid, initlbl, tres, gres, mres, cres, expnames, mod5, user_text_end)
        )
    )

# Compile one x86-64 AIR module into text-format `XAO1`.
# !caps: (!jit !io !try)
def xa_compile_xao_air_x64_core(forms0, objid, extalist, forcehooks, ifitems):
    return xa_compile_xao_air_x64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, None, None)

# Compile one x86-64 AIR module into binary `XAO7`.
# !caps: (!jit !io !try)
def xa_compile_xao7_air_x64_core(forms0, objid, extalist, forcehooks, ifitems):
    return xa_compile_xao_air_x64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, True, None)

# Compile the full (unshaken) portable runtime with the M4b trampolines, JIT compat bridges, and JIT symtab into
# a linkable x86-64 `_runtime` `XAO1`/`XAO7` object (plus an `xa_init__rt_` routine if it interns literals).
def xa_compile_rt_xao_air_x64_fmt(xao7_p):
    rt_pr = xa_air_rt_full_mod_and_lbl_map("x86-64")
    rt_mod = head(rt_pr)
    rt_fn_lbl_map = tail(rt_pr)
    fpre = xa_be_x64_fpx_preconds(rt_mod)
    proof_labels = map_put(rt_fn_lbl_map, sym("xa-fpx-runtime-preconditions"), fpre)
    cmod0 = xa_cmod_upd(xa_cmod_new(), _objpfx, "_rt_")
    rt_dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(rt_mod), {})
    rt_res = xa_air_xao_x64_compile_par(xa_air_mod_funcs(rt_mod), xa_air_mod_data(rt_mod), proof_labels, rt_dm, cmod0, None)
    rt_pl = (raise_err(tail(rt_res)) if al_truthy(xa_air_err_p(rt_res)) else tail(rt_res))
    rt_irs = nth(0, rt_pl)
    cmod1 = xa_cmod_upd(nth(1, rt_pl), _code, None)
    need_init = (
        al_bool((not (xa_cmod_xcmquos(cmod1) is None))) or
        (
            al_bool((not (xa_cmod_xcmsymord(cmod1) is None))) or
            al_bool((not (xa_cmod_xcmbigord(cmod1) is None)))
        )
    )
    ipr = (
        xa_air_xao_x64_init_ir_as("xa_init__rt_", None, cmod1, "", {})
        if al_truthy(need_init)
        else cons(cmod1, None)
    )
    cmod2 = head(ipr)
    init_ir = tail(ipr)
    tramp_code = xa_append_fast(xa_air_m4b_trampoline_ir(), xa_air_m4b_jit_compat_ir())
    rt_code0 = xa_air_xao_x64_flatten_irs(rt_irs, cmod2, xa_rev_prepend(tramp_code, None))
    rt_code = reverse((xa_rev_prepend(init_ir, rt_code0) if al_truthy(need_init) else rt_code0))
    bclo_refs = map_keys(xa_air_rt_bclo_table())
    g2 = xa_emit_data_bigslots(reverse(xa_cmod_xcmbigord(cmod2)), cmod2, None)
    g3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(cmod2)), cmod2, g2)
    g4 = xa_emit_data_symslots(reverse(xa_cmod_xcmsymord(cmod2)), cmod2, g3)
    ec1 = xa_emit_data_symstrs(reverse(xa_cmod_xcmsymord(cmod2)), cmod2, None)
    ec2 = xa_emit_data_bigstrs(reverse(xa_cmod_xcmbigord(cmod2)), cmod2, ec1)
    ec3 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(cmod2)), cmod2, ec2)
    extra_c = reverse(xa_rev_prepend(reverse(xa_cmod_xcmdata(cmod2)), ec3))
    rt_data0 = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, None), extra_c)
    def_lbls = xa_air_m4b_collect_data_lbls(
        rt_code,
        xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", True, None))
    )
    jit_syms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_x64(rt_fn_lbl_map, fpre), def_lbls, None)
    rt_data = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, jit_syms), extra_c)
    tres = (xa_xao_enc_text_bin(rt_code) if al_truthy(xao7_p) else xa_xao_enc_text(rt_code))
    gres = ([0, "", None, None] if (g4 is None) else (xa_xao_enc_data_bin(reverse(g4)) if al_truthy(xao7_p) else xa_xao_enc_data(reverse(g4))))
    mres = [0, "", None, None]
    cres = (xa_xao_enc_data_bin(rt_data) if al_truthy(xao7_p) else xa_xao_enc_data(rt_data))
    if al_truthy(xao7_p):
        return xa_xao7_format(
            "_runtime",
            ("xa_init__rt_" if al_truthy(need_init) else None),
            True,
            tres,
            gres,
            mres,
            cres,
            None,
            xa_cmod_new(),
            None,
            0
        )
    else:
        return xa_xao_format(
            "_runtime",
            ("xa_init__rt_" if al_truthy(need_init) else "NONE"),
            tres,
            gres,
            mres,
            cres,
            None,
            xa_cmod_new(),
            0
        )

# Compile the x86-64 portable runtime into a `_runtime` `XAO1` text object.
def xa_compile_rt_xao_air_x64():
    return xa_compile_rt_xao_air_x64_fmt(None)

# Compile the x86-64 portable runtime into a `_runtime` `XAO7` binary object.
def xa_compile_rt_xao7_air_x64():
    return xa_compile_rt_xao_air_x64_fmt(True)

# Build the bundled Linux x86-64 ACR optional runtime manifest (core scheduler, dirty I/O, epoll/uring reactor, par).
def xa_xao_acr_rt_manifest():
    all_forms = xa_append_fast(
        xa_acr_rt_forms(),
        xa_append_fast(xa_acr_dio_forms(), xa_append_fast(xa_acr_reactor_forms(), xa_acr_par_forms()))
    )
    all_sigs = xa_append_fast(
        xa_acr_rt_expected_sigs(),
        xa_append_fast(
            xa_acr_dio_expected_sigs(),
            xa_append_fast(xa_acr_reactor_expected_sigs(), xa_acr_par_expected_sigs())
        )
    )
    all_asm = xa_append_fast(xa_acr_rt_asm_ir(), xa_acr_reactor_x64_asm_ir())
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
        "xa_acr_xao_runtime",
        all_forms,
        all_sigs,
        None,
        all_asm,
        all_roots,
        all_data,
        all_dlbls,
        all_relocs
    )

# Route `rt_gc_entry`'s call from stock `rt_gc_run` to ACR's pooled `rt_acr_gc_run` (fails closed if missing).
def xa_xao_acr_gc_gate(ir, seen, acc):
    if (ir is None):
        if al_truthy(seen):
            return reverse(acc)
        else:
            raise RuntimeError("acr-xao: rt_gc_entry call to rt_gc_run missing")
    elif (al_equal(head(ir), [9, "rt_gc_run"]) or al_equal(head(ir), ["call", "rt_gc_run"])):
        return xa_xao_acr_gc_gate(tail(ir), True, cons([head(head(ir)), "rt_acr_gc_run"], acc))
    else:
        return xa_xao_acr_gc_gate(tail(ir), seen, cons(head(ir), acc))

# Patch the quad after `(label "acr_max_frame")` in normalized ACR `.data` to `mf` (fails closed if absent).
def xa_xao_acr_patch_max_frame(xs, mf, acc):
    if (xs is None):
        raise RuntimeError("acr-xao: acr_max_frame missing from ACR runtime .data")
    elif (pairp(head(xs)) and
        al_equal(head(head(xs)), 0) and
        al_equal(nth(1, head(xs)), "acr_max_frame")):
        if (pairp(tail(xs)) and pairp(head(tail(xs))) and al_equal(head(head(tail(xs))), 46)):
            return xa_append_fast(reverse(acc), cons(head(xs), cons([46, mf], tail(tail(xs)))))
        else:
            raise RuntimeError("acr-xao: acr_max_frame is not followed by a quad")
    else:
        return xa_xao_acr_patch_max_frame(tail(xs), mf, cons(head(xs), acc))

# Validate, lower, and verify the unshaken optional ACR runtime routines for `_runtime_acr` XAO compilation.
def xa_xao_acr_lower_rt():
    man = xa_xao_acr_rt_manifest()
    manifest = xa_acr_prepare_manifest(man)
    stock_raw = tail(manifest)
    vr = head(manifest)
    if (not al_truthy(xa_acr_ok_p(vr))):
        raise RuntimeError(tail(vr))
    else:
        vv = tail(vr)
        opt_data = nth(0, vv)
        opt_rforms = nth(1, vv)
        opt_sigs = nth(2, vv)
        opt_lbls = nth(3, vv)
        asm_norm = nth(4, vv)
        data_norm = xa_xao_acr_patch_max_frame(nth(5, vv), 4096, None)
        merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw))
        merged_lbls = xa_acr_merge_map(opt_lbls, nth(3, stock_raw))
        opt_fns0 = xa_air_rt_lower_routines(opt_rforms, "x86-64", merged_sigs)
        opt_fns = xa_air_l_fix_effects_opts(opt_fns0, True)
        _asm_ok = xa_acr_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man))
        opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, ["privileged"])
        ver = xa_acr_verify_mod_par(opt_lmod, True)
        if (nth(0, ver) is None):
            raise RuntimeError(("acr-xao: optional AIR verification failed: " + xa_be_x64_join_errs(nth(1, ver))))
        else:
            return [opt_fns, opt_data, merged_lbls, asm_norm, data_norm]

# Compile the full portable runtime plus the full ACR green-actor runtime (scheduler, dirty I/O, reactor, par,
# handwritten switch/poll ASM, `rt_acr_gc_run` gate, and ACR `.data`) into a linkable x86-64 `_runtime` `XAO1`/`XAO7`.
def xa_compile_rt_acr_xao_air_x64_fmt(xao7_p):
    rt_pr = xa_air_rt_full_mod_and_lbl_map("x86-64")
    rt_mod = head(rt_pr)
    rt_fn_lbl_map = tail(rt_pr)
    fpre = xa_be_x64_fpx_preconds(rt_mod)
    proof_labels = map_put(rt_fn_lbl_map, sym("xa-fpx-runtime-preconditions"), fpre)
    acr_rt = xa_xao_acr_lower_rt()
    opt_fns = nth(0, acr_rt)
    opt_data = nth(1, acr_rt)
    merged_lbls = nth(2, acr_rt)
    asm_norm = nth(3, acr_rt)
    acr_data = cons([xa_op_id("align8")], nth(4, acr_rt))
    cmod0 = xa_cmod_upd(xa_cmod_new(), _objpfx, "_rt_")
    rt_dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(rt_mod), {})
    rt_res = xa_air_xao_x64_compile_par(xa_air_mod_funcs(rt_mod), xa_air_mod_data(rt_mod), proof_labels, rt_dm, cmod0, None)
    rt_pl = (raise_err(tail(rt_res)) if al_truthy(xa_air_err_p(rt_res)) else tail(rt_res))
    rt_irs = nth(0, rt_pl)
    cmod1a = xa_cmod_upd(nth(1, rt_pl), _code, None)
    opt_dm = xa_be_x64_build_data_map_loop(opt_data, {})
    opt_res = xa_air_xao_x64_compile_par(opt_fns, opt_data, merged_lbls, opt_dm, cmod1a, None)
    opt_pl = (raise_err(tail(opt_res)) if al_truthy(xa_air_err_p(opt_res)) else tail(opt_res))
    opt_irs = nth(0, opt_pl)
    cmod1 = xa_cmod_upd(nth(1, opt_pl), _code, None)
    need_init = (
        al_bool((not (xa_cmod_xcmquos(cmod1) is None))) or
        (
            al_bool((not (xa_cmod_xcmsymord(cmod1) is None))) or
            al_bool((not (xa_cmod_xcmbigord(cmod1) is None)))
        )
    )
    ipr = (
        xa_air_xao_x64_init_ir_as("xa_init__rt_", None, cmod1, "", {})
        if al_truthy(need_init)
        else cons(cmod1, None)
    )
    cmod2 = head(ipr)
    init_ir = tail(ipr)
    tramp_code = xa_append_fast(
        xa_xao_acr_gc_gate(xa_air_m4b_trampoline_ir(), None, None),
        xa_air_m4b_jit_compat_ir()
    )
    rt_code0 = xa_air_xao_x64_flatten_irs(opt_irs, cmod2, xa_air_xao_x64_flatten_irs(rt_irs, cmod2, xa_rev_prepend(asm_norm, xa_rev_prepend(tramp_code, None))))
    rt_code = reverse((xa_rev_prepend(init_ir, rt_code0) if al_truthy(need_init) else rt_code0))
    bclo_refs = map_keys(xa_air_rt_bclo_table())
    g2 = xa_emit_data_bigslots(reverse(xa_cmod_xcmbigord(cmod2)), cmod2, None)
    g3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(cmod2)), cmod2, g2)
    g4 = xa_emit_data_symslots(reverse(xa_cmod_xcmsymord(cmod2)), cmod2, g3)
    ec1 = xa_emit_data_symstrs(reverse(xa_cmod_xcmsymord(cmod2)), cmod2, None)
    ec2 = xa_emit_data_bigstrs(reverse(xa_cmod_xcmbigord(cmod2)), cmod2, ec1)
    ec3 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(cmod2)), cmod2, ec2)
    extra_c = xa_append_fast(reverse(xa_rev_prepend(reverse(xa_cmod_xcmdata(cmod2)), ec3)), acr_data)
    rt_data0 = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, None), extra_c)
    def_lbls = xa_air_m4b_collect_data_lbls(
        rt_code,
        xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", True, None))
    )
    jit_syms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_x64(rt_fn_lbl_map, fpre), def_lbls, None)
    rt_data = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, jit_syms), extra_c)
    tres = (xa_xao_enc_text_bin(rt_code) if al_truthy(xao7_p) else xa_xao_enc_text(rt_code))
    gres = ([0, "", None, None] if (g4 is None) else (xa_xao_enc_data_bin(reverse(g4)) if al_truthy(xao7_p) else xa_xao_enc_data(reverse(g4))))
    mres = [0, "", None, None]
    cres = (xa_xao_enc_data_bin(rt_data) if al_truthy(xao7_p) else xa_xao_enc_data(rt_data))
    if al_truthy(xao7_p):
        return xa_xao7_format(
            "_runtime",
            ("xa_init__rt_" if al_truthy(need_init) else None),
            True,
            tres,
            gres,
            mres,
            cres,
            None,
            xa_cmod_new(),
            None,
            0
        )
    else:
        return xa_xao_format(
            "_runtime",
            ("xa_init__rt_" if al_truthy(need_init) else "NONE"),
            tres,
            gres,
            mres,
            cres,
            None,
            xa_cmod_new(),
            0
        )

# Compile the x86-64 ACR runtime into a `_runtime` `XAO1` text object.
def xa_compile_rt_acr_xao_air_x64():
    return xa_compile_rt_acr_xao_air_x64_fmt(None)

# Compile the x86-64 ACR runtime into a `_runtime` `XAO7` binary object.
def xa_compile_rt_acr_xao7_air_x64():
    return xa_compile_rt_acr_xao_air_x64_fmt(True)

# Compile the embedded standard library into an x86-64 AIR `std_` `XAO1` object with stdlib hooks enabled.
# !caps: (!jit !io !try)
def xa_compile_stdlib_xao_air_x64():
    return xa_compile_xao_air_x64_core(xa_std_embedded_forms(), "std_", None, True, None)

# Compile the embedded standard library into an x86-64 AIR `std_` `XAO7` object with stdlib hooks enabled.
# !caps: (!jit !io !try)
def xa_compile_stdlib_xao7_air_x64():
    return xa_compile_xao7_air_x64_core(xa_std_embedded_forms(), "std_", None, True, None)

# Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO1`.
# !caps: (!jit !io !try)
def xa_compile_xao_air_x64(forms, objid, extforms):
    u = xa_xao_unpack_extforms(extforms)
    return xa_compile_xao_air_x64_core(forms, objid, head(u), None, tail(u))

# Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO7`.
# !caps: (!jit !io !try)
def xa_compile_xao7_air_x64(forms, objid, extforms):
    u = xa_xao_unpack_extforms(extforms)
    return xa_compile_xao7_air_x64_core(forms, objid, head(u), None, tail(u))

# Extract the bare type-parameter symbol of a generic header entry: the entry itself for a plain parameter or an
# `!e` effect variable, and `a` for a constrained pair `(a Ord ...)` whose tail names the traits it implements.
def xa_trm_hdr_tp(p):
    if (pairp(p) and symbolp(head(p)) and (not (head(p) is None))):
        return head(p)
    else:
        return p

# Drop the trait constraints from a generic header tail, keeping the bare type and effect parameters in order.
def xa_trm_hdr_bare_tail(ps, acc):
    if ((pairp(ps) is None) or al_truthy(xa_trmp_kw_p(head(ps)))):
        return reverse(acc)
    else:
        return xa_trm_hdr_bare_tail(tail(ps), cons(xa_trm_hdr_tp(head(ps)), acc))

# Rebuild a `def` header without its trait constraints, so a walker that only needs `(name a b !e)` reads the
# same shape whether or not the source constrained the parameters.
def xa_trm_hdr_bare(hdr):
    if (pairp(hdr) and symbolp(head(hdr)) and al_truthy(xa_proper_list_p(hdr))):
        return cons(head(hdr), xa_trm_hdr_bare_tail(tail(hdr), None))
    else:
        return hdr

# Test whether a top-level form head names a function definition that can appear as an impl method.
def xa_trm_def_head_p(hn):
    return (
        al_equal(hn, "def") or
        (al_equal(hn, "defun") or (al_equal(hn, "def-") or al_equal(hn, "defun-local")))
    )

# Test whether a top-level form is a `(trait ...)` declaration.
def xa_trm_trait_form_p(f):
    return (pairp(f) and (symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "trait")))

# Test whether a top-level form is an `(impl ...)` block.
def xa_trm_impl_form_p(f):
    return (pairp(f) and (symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "impl")))

# Test whether an `(impl ...)` block is the Wave-T11 parameterized spelling `(impl ((a Ord)) (Ord (list a)) ...)`,
# whose first form is a constraint list rather than the `(Trait Type)` header: a constraint list's first entry is
# itself a pair `(a Ord)`, while an unparameterized header `(Ord i64)` starts with the bare trait symbol.
def xa_trm_impl_constrained_p(f):
    return (xa_trmp_pimpl_form_p(f) if pairp(f) else None)

# The `(Trait Type)` header form of an `(impl ...)` block, skipping a Wave-T11 leading constraint list, or nil
# when the block carries none.
def xa_trm_impl_hdr_form(f):
    if al_truthy(xa_trm_impl_constrained_p(f)):
        if pairp(tail(tail(f))):
            return nth(2, f)
        else:
            return None
    elif pairp(tail(f)):
        return nth(1, f)
    else:
        return None

# The method forms of an `(impl ...)` block, skipping its header and any Wave-T11 leading constraint list, so a
# parameterized impl lowers exactly the same methods an unparameterized one does.
def xa_trm_impl_method_forms(f):
    if al_truthy(xa_trm_impl_constrained_p(f)):
        if pairp(tail(tail(f))):
            return tail(tail(tail(f)))
        else:
            return None
    elif pairp(tail(f)):
        return tail(tail(f))
    else:
        return None

# Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
def xa_trm_super_kw_p(x):
    return (symbolp(x) and (al_bool((not (x is None))) and al_equal(string_downcase(str(x)), ":super")))

# Trait body entries with every `:super <spec>` pair removed, so method collection never reads a supertrait
# specification as a method signature.
def xa_trm_trait_members(ms, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    elif al_truthy(xa_trm_super_kw_p(head(ms))):
        return xa_trm_trait_members((tail(tail(ms)) if pairp(tail(ms)) else None), acc)
    else:
        return xa_trm_trait_members(tail(ms), cons(head(ms), acc))

# Supertrait names declared by the `:super <spec>` entries of a trait body (`(Eq a)` contributes `eq`), which a
# sibling unit using the trait needs the interface of just as much as the trait's own name.
def xa_trm_trait_super_names(ms, acc):
    if (pairp(ms) is None):
        return acc
    elif al_truthy(xa_trm_super_kw_p(head(ms))):
        sp = (nth(1, ms) if pairp(tail(ms)) else None)
        return xa_trm_trait_super_names((tail(tail(ms)) if pairp(tail(ms)) else None), xa_trmp_super_spec_names(sp, acc))
    else:
        return xa_trm_trait_super_names(tail(ms), acc)

# The method name one trait body entry introduces: a bare signature `(cmp ((x a)) -> i64)` or generic
# `((cmp b) ...)` names it directly, and a Wave-T11 default method `(def lt ((x a)) -> bool ...)` names it
# through its definition header, never through the `def` keyword itself. A trait body may not use the private
# `def-` or `defun-local` heads (`xa-tr-trait-def-head-p`), so such an entry is not read as a default method
# here either: the trait validator rejects the whole declaration.
def xa_trm_trait_member_name(m):
    if (pairp(m) is None):
        return None
    elif (symbolp(head(m)) is None):
        if (pairp(head(m)) and symbolp(head(head(m))) and (not (head(head(m)) is None))):
            return head(head(m))
        else:
            return None
    elif (head(m) is None):
        return None
    elif al_truthy(xa_trmp_assoc_entry_p(m)):
        if (pairp(tail(m)) and symbolp(nth(1, m))):
            return nth(1, m)
        else:
            return None
    elif (al_truthy(xa_tr_trait_def_head_p(string_downcase(str(head(m))))) and pairp(tail(m))):
        h = nth(1, m)
        if (symbolp(h) and (not (h is None))):
            return h
        elif (pairp(h) and symbolp(head(h)) and (not (head(h) is None))):
            return head(h)
        else:
            return None
    else:
        return head(m)

# Build the lowered global name `__xat_impl_<trait>_<type>_<method>` of one impl method: exactly the name Pass A
# gives the helper (`xa-tr-impl-name`, z-encoded components), so the interface stub a sibling unit links against
# is the very symbol the unit defines and the `__xa_impl_meta` record names.
def xa_trm_impl_fn_name(trait, type_, method):
    return xa_tr_impl_name(trait, type_, method)

# Test whether a name is a lowered impl method, the form tree shaking has to keep reachable from constrained
# generics and trait calls even when only a dispatch site names it.
def xa_trm_impl_fn_p(nm):
    return (stringp(nm) and (al_bool((al_len(nm) >= 11)) and al_equal(al_sub(nm, 0, 11), "__xat_impl_")))

# Lowercased `(trait . type)` names of an `(impl (Ord i64) ...)` header, or nil when the header is malformed;
# a parameterized impl type `(list a)` contributes its head name, exactly as the lowering contract spells it,
# and a Wave-T11 leading constraint list `((a Ord))` is skipped before the header is read.
def xa_trm_impl_head(f):
    h = xa_trm_impl_hdr_form(f)
    if (pairp(h) and pairp(tail(h))):
        tr = head(h)
        ty0 = nth(1, h)
        ty = (head(ty0) if pairp(ty0) else ty0)
        if (symbolp(tr) and (not (tr is None)) and symbolp(ty) and (not (ty is None))):
            return cons(string_downcase(str(tr)), string_downcase(str(ty)))
        else:
            return None
    else:
        return None

# Rewrite one impl method into a top-level definition of its lowered name, keeping the original definition head
# (so a `def-` method stays module-private), the generic header tail, parameter list, return type, effects and
# body; a malformed method yields nil so the unit's own compile diagnoses it.
def xa_trm_lower_method(m, trait, type_):
    if (pairp(m) and
        symbolp(head(m)) and
        al_truthy(xa_proper_list_p(m)) and
        pairp(tail(m)) and
        pairp(tail(tail(m))) and
        al_truthy(xa_trm_def_head_p(string_downcase(str(head(m)))))):
        hdr = nth(1, m)
        nm = xa_def_hdr_name(hdr)
        if (nm is None):
            return None
        else:
            lname = string_to_symbol(xa_trm_impl_fn_name(trait, type_, string_downcase(str(nm))))
            nhdr = (cons(lname, tail(hdr)) if pairp(hdr) else lname)
            return cons(head(m), cons(nhdr, tail(tail(m))))
    else:
        return None

# Lower every method of one `(impl ...)` block.
def xa_trm_lower_impl_methods(ms, trait, type_, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    else:
        lw = xa_trm_lower_method(head(ms), trait, type_)
        return xa_trm_lower_impl_methods(tail(ms), trait, type_, (acc if (lw is None) else cons(lw, acc)))

# Lower every `(impl ...)` block of a top-level form list to its `def` methods, in source order.
def xa_trm_lower_impls(forms, acc):
    if (pairp(forms) is None):
        return reverse(acc)
    else:
        f = head(forms)
        return xa_trm_lower_impls(tail(forms), (acc if (xa_trm_impl_form_p(f) is None) else (xa_rev_prepend(xa_trmp_iface_lower_impl(f), acc) if al_truthy(xa_trmp_iface_mp_impl_p(f)) else (
            lambda hd:
                (
                    acc
                    if (hd is None)
                    else xa_rev_prepend(
                        xa_trm_lower_impl_methods(xa_trm_impl_method_forms(f), head(hd), tail(hd), None),
                        acc
                    )
                )
        )(xa_trm_impl_head(f)))))

# Collect the method names a `(trait ...)` declaration introduces, so they become interface triggers. Wave-T11
# `:super <spec>` entries contribute no method, and a default `(def lt ...)` method contributes `lt`.
def xa_trm_trait_method_names(ms, acc):
    mems = xa_trm_trait_members(ms, None)
    return xa_trm_trait_method_names_loop(mems, acc)

# Fold the method names of already `:super`-filtered trait body entries onto `acc`.
def xa_trm_trait_method_names_loop(ms, acc):
    if (pairp(ms) is None):
        return acc
    else:
        nm = xa_trm_trait_member_name(head(ms))
        return xa_trm_trait_method_names_loop(tail(ms), (acc if (nm is None) else cons(string_downcase(str(nm)), acc)))

# Collect XIF1 trigger names from every `(trait ...)` and `(impl ...)` form of a unit: the trait name, each
# Wave-T11 `:super` supertrait name, each trait method name (default methods included) and each impl's trait
# and type name, so a sibling unit that mentions any of them pulls this module's interface and its lowered
# impl signatures.
def xa_trm_form_triggers(forms, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = head(forms)
        if al_truthy(xa_trm_trait_form_p(f)):
            hdr = (nth(1, f) if pairp(tail(f)) else None)
            tn = (hdr if (symbolp(hdr) and (not (hdr is None))) else (head(hdr) if (pairp(hdr) and symbolp(head(hdr)) and (not (head(hdr) is None))) else None))
            acc1 = (acc if (tn is None) else cons(string_downcase(str(tn)), acc))
            acc2 = xa_trm_trait_super_names(tail(tail(f)), acc1)
            return xa_trm_form_triggers(tail(forms), xa_trm_trait_method_names(tail(tail(f)), acc2))
        elif al_truthy(xa_trm_impl_form_p(f)):
            hd = xa_trm_impl_head(f)
            return xa_trm_form_triggers(tail(forms), xa_trmp_iface_impl_trigs(f, (acc if (hd is None) else cons(head(hd), cons(tail(hd), acc)))))
        else:
            return xa_trm_form_triggers(tail(forms), acc)

# Keep only the lowered impl methods of a name list, the tree-shaking roots a trait call or constrained generic
# can reach through a dispatch site no reachability scan can name.
def xa_trm_impl_roots(names, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_trm_impl_roots(tail(names), (cons(head(names), acc) if al_truthy(xa_trm_impl_fn_p(head(names))) else acc))

# Extend a module's explicit `(export ...)` roots with its lowered impl methods, so `--shake` with an export list
# never drops an impl a constrained generic or trait call still selects. A module without an explicit export list
# is left alone: its roots are computed from the public (or user) functions, which already cover the impls.
def xa_trm_keep_impls(mod):
    exps = xa_cmod_xcmexports(mod)
    if (exps is None):
        return mod
    else:
        impls = xa_trm_impl_roots(xa_cmod_xcmfunord(mod), None)
        if (impls is None):
            return mod
        else:
            return xa_cmod_with_v(mod, map_put(tail(tail(tail(mod))), 16, xa_append_fast(exps, impls)))

# Public shake roots of a module plus every lowered impl method it defines, private (`def-`) impls included.
def xa_trm_pub_impl_roots(mod):
    return xa_append_fast(
        xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), None),
        xa_trm_impl_roots(xa_cmod_xcmfunord(mod), None)
    )

# Check whether a form's head symbol (case-insensitively) matches one of the names in `names`.
def xa_xif_head_in_p(f, names):
    if (pairp(f) and symbolp(head(f))):
        hn = string_downcase(str(head(f)))
        return xa_xif_name_in_p(hn, names)
    else:
        return None

# Linear membership test for a lowercased string in a list of head names.
def xa_xif_name_in_p(hn, names):
    if (names is None):
        return None
    elif al_equal(hn, head(names)):
        return True
    else:
        return xa_xif_name_in_p(hn, tail(names))

# Filter a list of top-level forms down to those whose head symbol appears in `names`.
def xa_xif_pick(forms, names, acc):
    if (forms is None):
        return reverse(acc)
    else:
        return xa_xif_pick(tail(forms), names, (cons(head(forms), acc) if al_truthy(xa_xif_head_in_p(head(forms), names)) else acc))

# Strip refinement predicates from typed parameter specs, keeping only `(param type)` or bare param names for XIF stubs.
def xa_xif_strip_params(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        return xa_xif_strip_params(tail(ps), cons(([head(p), nth(1, p)] if (pairp(p) and pairp(tail(p))) else p), acc))

# Test whether a parameter-list entry is the `&rest` marker, which names no parameter of its own: the spec after
# it (bare `xs` or typed `(xs (list T))`) is the one bound parameter the tail contributes.
def xa_xif_rest_marker_p(p):
    return (symbolp(p) and (al_bool((not (p is None))) and al_equal(string_downcase(str(p)), "&rest")))

# Count the parameters an XIF1 `S` line declares, skipping `&rest` markers so a typed `&rest (xs (list T))` tail
# is counted once, as the definition itself binds it.
def xa_xif_param_count(ps, n):
    if (pairp(ps) is None):
        return n
    elif al_truthy(xa_xif_rest_marker_p(head(ps))):
        return xa_xif_param_count(tail(ps), n)
    else:
        return xa_xif_param_count(tail(ps), (n + 1))

# Test syntactically whether any parameter in `ps` carries a type annotation `(param type ...)`.
def xa_xif_params_typed_p(ps):
    if (pairp(ps) is None):
        return None
    elif pairp(head(ps)):
        return True
    else:
        return xa_xif_params_typed_p(tail(ps))

# True for the head of a Wave-T9B/T21 length-indexed packed vector type (`(f64-vec N)` .. `(u8-vec N)`), including
# its `!`-unique and `&`-borrowed spellings. The plain `(vec T N)` form is headed by `vec`.
def xa_xif_lenvec_head_p(hs):
    return (
        al_equal(hs, "f64-vec") or
        (
            al_equal(hs, "i64-vec") or
            (
                al_equal(hs, "f32-vec") or
                (
                    al_equal(hs, "i32-vec") or
                    (
                        al_equal(hs, "u8-vec") or
                        (
                            al_equal(hs, "!f64-vec") or
                            (
                                al_equal(hs, "!i64-vec") or
                                (
                                    al_equal(hs, "!f32-vec") or
                                    (
                                        al_equal(hs, "!i32-vec") or
                                        (
                                            al_equal(hs, "!u8-vec") or
                                            (
                                                al_equal(hs, "&f64-vec") or
                                                (
                                                    al_equal(hs, "&i64-vec") or
                                                    (al_equal(hs, "&f32-vec") or (al_equal(hs, "&i32-vec") or al_equal(hs, "&u8-vec")))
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

# True for a fixed literal or compound linear length index inside a type application, never a refinement predicate,
# so `-> (f64-vec 16)` and `-> (f64-vec (+ N 1))` survive an XIF1 round trip with their length intact.
def xa_xif_len_index_p(x):
    return (
        True
        if (numberp(x) and (f64p(x) is None) and (x >= 0))
        else (
            (
                (
                    (
                        (
                            lambda op:
                                (
                                    (al_equal(op, "+") or (al_equal(op, "-") or al_equal(op, "*"))) and
                                    (pairp(tail(x)) and pairp(tail(tail(x))))
                                )
                        )(str(head(x)))
                        if (not (head(x) is None))
                        else None
                    )
                    if symbolp(head(x))
                    else None
                )
                if al_truthy(xa_proper_list_p(x))
                else None
            )
            if pairp(x)
            else None
        )
    )

# True when a 2-element return annotation is a packed length-indexed vector `(f64-vec len)` rather than a refinement.
def xa_xif_lenvec_ret_p(rawret):
    return (
        (
            (
                (
                    (
                        (
                            (
                                (True if (not pairp(nth(1, rawret))) else xa_xif_len_index_p(nth(1, rawret)))
                                if al_truthy(xa_xif_lenvec_head_p(string_downcase(str(head(rawret)))))
                                else None
                            )
                            if (not (head(rawret) is None))
                            else None
                        )
                        if symbolp(head(rawret))
                        else None
                    )
                    if (tail(tail(rawret)) is None)
                    else None
                )
                if pairp(tail(rawret))
                else None
            )
            if al_truthy(xa_proper_list_p(rawret))
            else None
        )
        if pairp(rawret)
        else None
    )

# Syntactically strip a `(Type (pred ...))` return refinement without validating unknown sibling type names.
# `(or ...)` joins the compound type heads that are never a refinement, so a union return type survives the
# round trip; `(pid M)` needs no entry because its module argument is a bare symbol, and adding one would stop
# a genuine `(pid (not (null result)))` refinement from being stripped. A nested union argument
# (`(list (or i64 str))`, `(pid (or i64 str))`) is a type too: `or` heads both a union and a refinement
# predicate, and only the predicate mentions `result`. A length-indexed `(f64-vec 16)` or `(f64-vec (+ N 1))` is a
# type as well: its argument is a length index, so it is never read as a refinement, while a genuine refinement on
# such a return (`((f64-vec (+ N 1)) (pred result))`) still strips to `(f64-vec (+ N 1))`.
def xa_xif_strip_ret_ref(rawret, fntpset):
    if (pairp(rawret) and
        al_truthy(xa_proper_list_p(rawret)) and
        pairp(tail(rawret)) and
        (tail(tail(rawret)) is None) and
        pairp(nth(1, rawret)) and
        (xa_xif_lenvec_ret_p(rawret) is None)):
        t0 = head(rawret)
        p0 = nth(1, rawret)
        res_is_tp = (al_bool((not (fntpset is None))) and al_bool((not (xa_sb_has_p("result", fntpset) is None))))
        ment_res = (xa_ret_mentions_result_p(p0) if (res_is_tp is None) else None)
        if (symbolp(t0) and
            (al_equal(string_downcase(str(t0)), "values") or
                al_equal(string_downcase(str(t0)), "fn") or
                al_equal(string_downcase(str(t0)), "struct") or
                al_equal(string_downcase(str(t0)), "?") or
                al_equal(string_downcase(str(t0)), "or") or
                al_equal(string_downcase(str(t0)), "tuple") or
                al_equal(string_downcase(str(t0)), "future") or
                al_equal(string_downcase(str(t0)), "record") or
                al_equal(string_downcase(str(t0)), "!record"))):
            return rawret
        elif al_truthy(xa_xif_union_type_arg_p(p0, ment_res)):
            return rawret
        elif (al_truthy(ment_res) or al_truthy(xa_ret_pred_head_p(p0))):
            return t0
        else:
            return rawret
    else:
        return rawret

# True when the second item of a 2-element return spec is a closed union type argument rather than a
# refinement predicate, so `-> (list (or i64 str))` keeps its element type through an XIF1 stub.
def xa_xif_union_type_arg_p(p0, ment_res):
    return (
        al_bool((ment_res is None)) and
        (pairp(p0) and (symbolp(head(p0)) and al_equal(string_downcase(str(head(p0))), "or")))
    )

# Build an AVL set of lowercase type-parameter names from a generic function header tail, skipping `!e` effect
# vars and reading the bare parameter out of a Wave-T9C constrained pair `(a Ord ...)`.
def xa_xif_hdr_tpset(ps, acc):
    if ((pairp(ps) is None) or al_truthy(xa_trmp_kw_p(head(ps)))):
        return acc
    else:
        p = xa_trm_hdr_tp(head(ps))
        if (symbolp(p) and (xa_sym_bang_p(p) is None)):
            return xa_xif_hdr_tpset(tail(ps), xa_avl_put(string_downcase(str(p)), True, acc))
        else:
            return xa_xif_hdr_tpset(tail(ps), acc)

# Test whether a generic function header tail declares any `!e` effect variable (a constrained `(a Ord)` pair
# never is one: effect parameters carry no trait constraints).
def xa_xif_hdr_has_effvar_p(ps):
    if (pairp(ps) is None):
        return None
    elif al_truthy(xa_sym_bang_p(xa_trm_hdr_tp(head(ps)))):
        return True
    else:
        return xa_xif_hdr_has_effvar_p(tail(ps))

# Test whether a raw type worklist contains any effect-annotated `(fn (arg...) ret !caps)` form.
def xa_xif_raw_has_fn_eff_p(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (pairp(x) and
            symbolp(head(x)) and
            al_equal(string_downcase(str(head(x))), "fn") and
            pairp(tail(x)) and
            pairp(tail(tail(x))) and
            pairp(tail(tail(tail(x)))) and
            al_truthy((
                lambda ef:
                    al_or(xa_sym_bang_p(ef), lambda: (xa_sym_bang_p(head(ef)) if pairp(ef) else None))
            )(nth(3, x)))):
            return True
        elif pairp(x):
            return xa_xif_raw_has_fn_eff_p(cons(head(x), cons(tail(x), rem)))
        else:
            return xa_xif_raw_has_fn_eff_p(rem)

# Map backslash, LF, and CR to single-line XIF1 escapes so S-expression payloads never break line framing.
def xa_xif_esc_line_rep(c):
    if al_equal(c, 92):
        return "\\\\"
    elif al_equal(c, 10):
        return "\\n"
    elif al_equal(c, 13):
        return "\\r"
    else:
        return None

# Iteratively escape backslash, LF, and CR bytes in a formatted XIF1 line payload.
def xa_xif_esc_line_loop(s, i, n, start, acc):
    if (i >= n):
        return xa_join_rev(cons(al_sub(s, start, n), acc))
    else:
        r = xa_xif_esc_line_rep(al_at(s, i))
        if (r is None):
            return xa_xif_esc_line_loop(s, (i + 1), n, start, acc)
        else:
            return xa_xif_esc_line_loop(s, (i + 1), n, (i + 1), cons(r, cons(al_sub(s, start, i), acc)))

# Escape backslash, LF, and CR in an XIF1 `M` or `S` S-expression payload to preserve single-line framing.
def xa_xif_esc_line(s):
    return xa_xif_esc_line_loop(s, 0, al_len(s), 0, None)

# Return the last element of a non-empty list, or `nil` if empty.
def xa_xif_last_form(xs):
    if (pairp(xs) is None):
        return None
    elif (tail(xs) is None):
        return head(xs)
    else:
        return xa_xif_last_form(tail(xs))

# Build a list of `n` `'any` type symbols for synthesizing an untyped `(values any ...)` XIF1 return stub.
def xa_xif_mk_anys(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_xif_mk_anys((n - 1), cons(sym("any"), acc))

# Explicit-stack tail-recursive walker inferring a static multi-value return count (> 1) from tail expressions, or 1.
def xa_xif_body_mv_count_stk(stk):
    if (stk is None):
        return 1
    else:
        e = head(stk)
        rem = tail(stk)
        if (pairp(e) and symbolp(head(e))):
            hn = string_downcase(str(head(e)))
            args = tail(e)
            if al_equal(hn, "values"):
                n = xa_list_len(args)
                if (n > 1):
                    return n
                else:
                    return xa_xif_body_mv_count_stk(rem)
            elif (al_equal(hn, "progn") or al_equal(hn, "with-arena")):
                laste = xa_xif_last_form(args)
                return xa_xif_body_mv_count_stk((rem if (laste is None) else cons(laste, rem)))
            elif (al_equal(hn, "let") or al_equal(hn, "let*") or al_equal(hn, "par-let")):
                laste = (xa_xif_last_form(tail(args)) if pairp(tail(args)) else None)
                return xa_xif_body_mv_count_stk((rem if (laste is None) else cons(laste, rem)))
            elif (al_equal(hn, "bind") or al_equal(hn, "mv-let")):
                laste = (
                    xa_xif_last_form(tail(tail(args)))
                    if (pairp(tail(args)) and pairp(tail(tail(args))))
                    else None
                )
                return xa_xif_body_mv_count_stk((rem if (laste is None) else cons(laste, rem)))
            elif al_equal(hn, "if"):
                s1 = (cons(nth(2, args), rem) if pairp(tail(tail(args))) else rem)
                s2 = (cons(nth(1, args), s1) if pairp(tail(args)) else s1)
                return xa_xif_body_mv_count_stk(s2)
            else:
                return xa_xif_body_mv_count_stk(rem)
        else:
            return xa_xif_body_mv_count_stk(rem)

# Infer a static multi-value return count (> 1) from an untyped function body's tail expression, or 1 if scalar/unknown.
def xa_xif_body_mv_count(body):
    e = xa_xif_last_form(body)
    if (e is None):
        return 1
    else:
        return xa_xif_body_mv_count_stk([e])

# Canonicalizes one compound linear length AST via `xa-vlin-parse` and `xa-vlin-fmt-user` into grammar-valid user AST.
def xa_xif_canon_vlin_slot(expr):
    slot = xa_vlin_parse(expr)
    txt = xa_vlin_fmt_user(slot)
    fs = xa_std_parse_lisp(txt)
    if pairp(fs):
        return head(fs)
    else:
        return expr

# Canonicalizes compound linear lengths across a list of raw type expressions, keeping non-tail recursion mutual.
def xa_xif_canon_vlin_list(xs, acc):
    if (pairp(xs) is None):
        return reverse(acc)
    else:
        return xa_xif_canon_vlin_list(tail(xs), cons(xa_xif_canon_vlin_raw1(head(xs)), acc))

# Canonicalizes compound linear lengths in structural record items, rejecting direct compound field lengths with C9.
def xa_xif_canon_vlin_rec(items, acc):
    if (pairp(items) is None):
        return reverse(acc)
    elif (symbolp(head(items)) and
        (not (head(items) is None)) and
        al_equal(string_downcase(str(head(items))), "&open")):
        return xa_append_fast(reverse(acc), items)
    else:
        it = head(items)
        if (((pairp(tail(it)) if al_truthy(xa_proper_list_p(it)) else None) if pairp(it) else None) is None):
            return xa_xif_canon_vlin_rec(tail(items), cons(it, acc))
        elif pairp(tail(tail(it))):
            fty = nth(2, it)
            bad = xa_xao_t21_direct_vlin_len(fty)
            if (not (bad is None)):
                raise RuntimeError(("Type error: record field length " + (xa_std_format_sexp(bad) + " must be a length variable or a literal")))
            else:
                return xa_xif_canon_vlin_rec(tail(items), cons([nth(0, it), nth(1, it), xa_xif_canon_vlin_raw1(fty)], acc))
        else:
            fty = nth(1, it)
            bad = xa_xao_t21_direct_vlin_len(fty)
            if (not (bad is None)):
                raise RuntimeError(("Type error: record field length " + (xa_std_format_sexp(bad) + " must be a length variable or a literal")))
            else:
                return xa_xif_canon_vlin_rec(tail(items), cons([nth(0, it), xa_xif_canon_vlin_raw1(fty)], acc))

# Canonicalizes compound linear lengths inside associated-type RHS items of a `(dyn (Trait ...))` spec.
def xa_xif_canon_vlin_dyn(items, acc):
    if (pairp(items) is None):
        return reverse(acc)
    elif (pairp(head(items)) and
        al_truthy(xa_proper_list_p(head(items))) and
        al_equal(xa_list_len(head(items)), 3) and
        symbolp(head(head(items))) and
        al_equal(str(head(head(items))), "=")):
        return xa_xif_canon_vlin_dyn(tail(items), cons([nth(0, head(items)), nth(1, head(items)), xa_xif_canon_vlin_raw1(nth(2, head(items)))], acc))
    else:
        return xa_xif_canon_vlin_dyn(tail(items), cons(head(items), acc))

# Canonicalizes compound linear lengths inside a raw type expression into user-facing grammar-valid AST.
def xa_xif_canon_vlin_raw(ty):
    if ((
        (
            (symbolp(head(ty)) and al_bool((not (head(ty) is None))))
            if al_truthy(xa_proper_list_p(ty))
            else None
        )
        if pairp(ty)
        else None
    ) is None):
        return ty
    else:
        hs = string_downcase(str(head(ty)))
        if al_equal(hs, "quote"):
            return ty
        elif (al_truthy(xa_xao_t21_vec_head_p(hs)) and al_equal(xa_list_len(ty), 3)):
            et = xa_xif_canon_vlin_raw1(nth(1, ty))
            l0 = nth(2, ty)
            return [head(ty), et, (xa_xif_canon_vlin_slot(l0) if pairp(l0) else l0)]
        elif (al_truthy(xa_xao_t21_lenvec_head_p(hs)) and al_equal(xa_list_len(ty), 2)):
            l0 = nth(1, ty)
            return [head(ty), (xa_xif_canon_vlin_slot(l0) if pairp(l0) else l0)]
        elif al_truthy(xa_xao_t21_rec_head_p(hs)):
            return cons(head(ty), xa_xif_canon_vlin_rec(tail(ty), None))
        elif (al_equal(hs, "fn") and pairp(tail(ty)) and pairp(tail(tail(ty)))):
            ps = (
                xa_xif_canon_vlin_list(nth(1, ty), None)
                if al_truthy(xa_proper_list_p(nth(1, ty)))
                else nth(1, ty)
            )
            rt = xa_xif_canon_vlin_raw1(nth(2, ty))
            return cons(head(ty), cons(ps, cons(rt, tail(tail(tail(ty))))))
        elif (al_equal(hs, "dyn") and pairp(tail(ty)) and pairp(nth(1, ty))):
            return [head(ty), cons(head(nth(1, ty)), xa_xif_canon_vlin_dyn(tail(nth(1, ty)), None))]
        else:
            return cons(head(ty), xa_xif_canon_vlin_list(tail(ty), None))

# Mutual-recursion indirection for `xa-xif-canon-vlin-raw` to preserve Stage-0 zero direct non-tail recursion.
def xa_xif_canon_vlin_raw1(ty):
    return xa_xif_canon_vlin_raw(ty)

# Canonicalizes compound linear lengths in the type annotations of a stub parameter list.
def xa_xif_canon_vlin_params(ps, acc):
    if (pairp(ps) is None):
        return reverse(acc)
    elif (pairp(head(ps)) and pairp(tail(head(ps))) and (not stringp(nth(1, head(ps))))):
        return xa_xif_canon_vlin_params(tail(ps), cons(cons(head(head(ps)), cons(xa_xif_canon_vlin_raw(nth(1, head(ps))), tail(tail(head(ps))))), acc))
    else:
        return xa_xif_canon_vlin_params(tail(ps), cons(head(ps), acc))

# Canonicalizes raw variant field types `(vname ft1 ...)` of a `__xa_data_meta` `rawvars` list.
def xa_xif_canon_vlin_rawvars(rvs, acc):
    if (pairp(rvs) is None):
        return reverse(acc)
    else:
        v = head(rvs)
        return xa_xif_canon_vlin_rawvars(tail(rvs), cons(
            (cons(head(v), xa_xif_canon_vlin_list(tail(v), None)) if (pairp(v) and pairp(tail(v))) else v),
            acc
        ))

# Canonicalizes compound linear lengths in published `__xa_type_meta`, `__xa_struct_meta`, `__xa_data_meta` and `__xa_newtype_meta` records.
def xa_xif_canon_vlin_metas(ms, acc):
    if (pairp(ms) is None):
        return reverse(acc)
    else:
        m = head(ms)
        mh = (string_downcase(str(head(m))) if (pairp(m) and symbolp(head(m))) else "")
        ml = (xa_list_len(m) if pairp(m) else 0)
        nm = ((
            lambda b1:
                (
                    (
                        lambda mk:
                            (
                                lambda mk1:
                                    [nth(0, m), nth(1, m), nth(2, m), nth(3, m), b1, mk1]
                            )((
                                    [head(mk), xa_xif_canon_vlin_raw(nth(1, mk))]
                                    if (pairp(mk) and
                                        symbolp(head(mk)) and
                                        al_equal(string_downcase(str(head(mk))), "ctr") and
                                        pairp(tail(mk)))
                                    else mk
                                ))
                    )(nth(5, m))
                    if al_equal(ml, 6)
                    else [nth(0, m), nth(1, m), nth(2, m), nth(3, m), b1]
                )
        )(xa_xif_canon_vlin_raw(nth(4, m))) if (al_equal(mh, "__xa_type_meta") and (ml >= 5)) else ([
            nth(0, m),
            nth(1, m),
            nth(2, m),
            nth(3, m),
            nth(4, m),
            xa_xif_canon_vlin_list(nth(5, m), None),
            nth(6, m)
        ] if (al_equal(mh, "__xa_struct_meta") and al_equal(ml, 7)) else ([
            nth(0, m),
            nth(1, m),
            nth(2, m),
            nth(3, m),
            nth(4, m),
            nth(5, m),
            xa_xif_canon_vlin_rawvars(nth(6, m), None)
        ] if (al_equal(mh, "__xa_data_meta") and al_equal(ml, 7)) else ([nth(0, m), nth(1, m), nth(2, m), nth(3, m), xa_xif_canon_vlin_raw(nth(4, m)), nth(5, m), nth(6, m)] if (al_equal(mh, "__xa_newtype_meta") and al_equal(ml, 7)) else m))))
        return xa_xif_canon_vlin_metas(tail(ms), cons(nm, acc))

# Checks whether any published metadata record in `ms` carries a Pillar C compound length or `#L:` descriptor.
def xa_xif_metas_need_t21_p(ms):
    if (pairp(ms) is None):
        return None
    elif al_truthy(xa_xao_t21_meta_needs_p(head(ms))):
        return True
    else:
        return xa_xif_metas_need_t21_p(tail(ms))

# Format a typed, generic, unique-annotated, effect-polymorphic, untyped-MV, variadic, or generated function definition as `(cons S-line stub-ast)`
# without validating types against incomplete single-file `stypes`, canonicalizing compound linear lengths into user-facing text.
def xa_xif_sig_line_pair(f0, stypes, isgen):
    f = xa_nte_user_spell(f0)
    hdr = nth(1, f)
    isgenfn = pairp(hdr)
    hdn = xa_def_hdr_name(hdr)
    sthdr = xa_trm_hdr_bare(hdr)
    fname = (string_downcase(str(hdn)) if symbolp(hdn) else string_downcase(str(hdr)))
    fntpset = (xa_xif_hdr_tpset(tail(hdr), None) if al_truthy(isgenfn) else None)
    params = nth(2, f)
    sig = xa_split_defun_sig(tail(tail(tail(f))))
    hasret = head(sig)
    rawret = (
        xa_xif_canon_vlin_raw(xa_rec_sort_raw(xa_xif_strip_ret_ref(nth(1, sig), fntpset)))
        if al_truthy(hasret)
        else None
    )
    hascap = nth(2, sig)
    rawcap = nth(3, sig)
    mv_cnt = (1 if al_truthy(hasret) else xa_xif_body_mv_count(nth(4, sig)))
    if (al_truthy(isgen) or
        al_truthy(isgenfn) or
        al_truthy(hasret) or
        al_truthy(xa_xif_params_typed_p(params)) or
        (xa_rest_marker_idx(params, 0) >= 0)):
        sp = xa_xif_canon_vlin_params(xa_rec_sort_raw_params(xa_xif_strip_params(params, None), None), None)
        pts = xa_xif_param_raw_types(sp, None)
        rawtypes = (cons(rawret, pts) if al_truthy(hasret) else pts)
        keep_cap = (
            al_or(
                (xa_xif_hdr_has_effvar_p(tail(hdr)) if al_truthy(isgenfn) else None),
                lambda: al_or(xa_xif_raw_has_fn_eff_p(rawtypes), lambda: xa_trm_impl_fn_p(fname))
            )
            if al_truthy(hascap)
            else None
        )
        stub = ([sym("def"), sthdr, sp, sym("->"), rawret, rawcap, None] if (al_truthy(hasret) and al_truthy(keep_cap)) else ([sym("def"), sthdr, sp, sym("->"), rawret, xa_xif_null_body(isgen, params, nth(4, sig))] if al_truthy(hasret) else ([sym("def"), sthdr, sp, sym("->"), cons(sym("values"), xa_xif_mk_anys(mv_cnt, None)), rawcap, None] if ((mv_cnt > 1) and al_truthy(keep_cap)) else ([sym("def"), sthdr, sp, sym("->"), cons(sym("values"), xa_xif_mk_anys(mv_cnt, None)), None] if (mv_cnt > 1) else ([sym("def"), sthdr, sp, rawcap, None] if al_truthy(keep_cap) else [sym("def"), sthdr, sp, None])))))
        return cons(
            xa_cat5(
                "S ",
                xa_xao_esc(fname),
                " ",
                str(xa_xif_param_count(params, 0)),
                (" " + xa_xif_esc_line(xa_std_format_sexp(stub)) + "\n")
            ),
            stub
        )
    elif (mv_cnt > 1):
        sp = xa_xif_strip_params(params, None)
        stub = [sym("def"), sthdr, sp, sym("->"), cons(sym("values"), xa_xif_mk_anys(mv_cnt, None)), None]
        return cons(
            xa_cat5(
                "S ",
                xa_xao_esc(fname),
                " ",
                str(xa_xif_param_count(params, 0)),
                (" " + xa_xif_esc_line(xa_std_format_sexp(stub)) + "\n")
            ),
            stub
        )
    else:
        return None

# Stub body of a generated definition: a nullary ADT constructor (no parameters, the single generated tag-only body
# `(__xa_vec_lit k)`) keeps that body, the proof a sibling's checker needs before it types `(C)` at an expected
# instance (`xa-xif-record-xnull`). A user definition never reaches here with `isgen`, so its stub body stays nil.
def xa_xif_null_body(isgen, params, body):
    if (al_truthy(isgen) and
        (params is None) and
        pairp(body) and
        (tail(body) is None) and
        al_truthy(xa_xif_null_lit_p(head(body)))):
        return head(body)
    else:
        return None

# True for a tag-only vector literal `(__xa_vec_lit k)` with an integer tag `k`.
def xa_xif_null_lit_p(b):
    return (
        pairp(b) and
        (
            symbolp(head(b)) and
            (
                al_equal(str(head(b)), "__xa_vec_lit") and
                (
                    pairp(tail(b)) and
                    (al_bool((tail(tail(b)) is None)) and (numberp(nth(1, b)) and al_bool((not f64p(nth(1, b))))))
                )
            )
        )
    )

# Format one function definition as an `S <name> <arity> <stub>` XIF1 line, or nil if untyped scalar.
def xa_xif_sig_line(f, stypes, isgen):
    pr = xa_xif_sig_line_pair(f, stypes, isgen)
    if (pr is None):
        return None
    else:
        return head(pr)

# Emit deduplicated `S` signature lines while tracking whether any emitted stub uses a Pillar C compound length.
def xa_xif_sig_lines_t21(defs, stypes, isgen, seen, acc, t21p):
    if (defs is None):
        return [acc, seen, t21p]
    elif (xa_xif_def_shape_ok_p(head(defs)) is None):
        return xa_xif_sig_lines_t21(tail(defs), stypes, isgen, seen, acc, t21p)
    else:
        f = head(defs)
        nm = string_downcase(str(xa_def_hdr_name(nth(1, f))))
        if al_truthy(xa_sb_get(nm, seen)):
            return xa_xif_sig_lines_t21(tail(defs), stypes, isgen, seen, acc, t21p)
        else:
            pr = xa_xif_sig_line_pair(f, stypes, isgen)
            seen1 = xa_sb_put(nm, True, seen)
            if (pr is None):
                return xa_xif_sig_lines_t21(tail(defs), stypes, isgen, seen1, acc, t21p)
            else:
                return xa_xif_sig_lines_t21(tail(defs), stypes, isgen, seen1, cons(head(pr), acc), (t21p if al_truthy(t21p) else xa_xao_t21_stub_needs_p(tail(pr))))

# Emit deduplicated `S` signature lines for a list of function definitions into an XIF1 accumulator.
def xa_xif_sig_lines(defs, stypes, isgen, seen, acc):
    r = xa_xif_sig_lines_t21(defs, stypes, isgen, seen, acc, None)
    return cons(nth(0, r), nth(1, r))

# Tests that a `def`/`defun` form is a proper list with a header, a proper parameter list (`()` included), and a body
# tail, the only shape `xa-xif-sig-line` can stub without walking a dotted list or a bare-symbol parameter list.
def xa_xif_def_shape_ok_p(f):
    return (
        ((xa_proper_list_p(nth(2, f)) if pairp(tail(tail(f))) else None) if pairp(tail(f)) else None)
        if al_truthy(xa_proper_list_p(f))
        else None
    )

# Collect all lowercase constructor names from an expanded `__xa_data_meta` variant descriptor list.
def xa_xif_variant_names(vmeta, acc):
    if (vmeta is None):
        return acc
    else:
        return xa_xif_variant_names(tail(vmeta), cons(string_downcase(str(head(head(vmeta)))), acc))

# Collect type and variant trigger names from `__xa_struct_meta`/`__xa_data_meta` forms for XIF1 `T` lines.
def xa_xif_meta_triggers(metas, acc):
    if (metas is None):
        return acc
    else:
        m = head(metas)
        if (al_equal(head(m), sym("__xa_mod_meta")) or al_equal(head(m), sym("__xa_data_base"))):
            return xa_xif_meta_triggers(tail(metas), acc)
        elif al_equal(head(m), sym("__xa_data_meta")):
            return xa_xif_meta_triggers(tail(metas), xa_xif_variant_names(nth(3, m), cons(string_downcase(str(nth(1, m))), acc)))
        else:
            return xa_xif_meta_triggers(tail(metas), cons(string_downcase(str(nth(1, m))), acc))

# Collect generated function names (constructors, accessors, predicates) as XIF1 `T` trigger names.
def xa_xif_def_triggers(defs, acc):
    if (defs is None):
        return acc
    else:
        return xa_xif_def_triggers(tail(defs), cons(string_downcase(str(xa_def_hdr_name(nth(1, head(defs))))), acc))

# Collect `mod:<name>` triggers for top-level `(module <name> ...)` blocks and preserved `__xa_mod_meta` records.
def xa_xif_mod_triggers(forms, seen, acc):
    if (forms is None):
        return cons(seen, acc)
    else:
        f = head(forms)
        if (pairp(f) and
            symbolp(head(f)) and
            al_truthy((
                lambda hn:
                    (al_equal(hn, "module") or al_equal(hn, "__xa_mod_meta"))
            )(string_downcase(str(head(f))))) and
            pairp(tail(f))):
            mp = string_downcase(str(nth(1, f)))
            if (xa_avl_get(mp, seen) is None):
                return xa_xif_mod_triggers(tail(forms), xa_avl_put(mp, True, seen), cons(("mod:" + mp), acc))
            else:
                return xa_xif_mod_triggers(tail(forms), seen, acc)
        else:
            return xa_xif_mod_triggers(tail(forms), seen, acc)

# Derive `mod:<prefix>` triggers from slash-qualified symbol names when definitions were pre-flattened.
def xa_xif_slash_mod_triggers(names, seen, acc):
    if (names is None):
        return acc
    else:
        nm = head(names)
        sl = string_find(nm, "/", 0)
        if ((sl > 0) and (xa_avl_get(al_sub(nm, 0, sl), seen) is None)):
            mp = al_sub(nm, 0, sl)
            return xa_xif_slash_mod_triggers(tail(names), xa_avl_put(mp, True, seen), cons(("mod:" + mp), acc))
        else:
            return xa_xif_slash_mod_triggers(tail(names), seen, acc)

# Format expanded struct/data metadata forms as `M <meta>` XIF1 lines.
def xa_xif_meta_lines(metas, acc):
    if (metas is None):
        return acc
    else:
        return xa_xif_meta_lines(tail(metas), cons(("M " + xa_xif_esc_line(xa_std_format_sexp(head(metas))) + "\n"), acc))

# Prepend space-separated escaped trigger names onto an accumulator for building the XIF1 `T` line.
def xa_xif_join_names(ns: XaCompStrList, acc: XaCompStrList) -> XaCompStrList:
    if (ns is None):
        return acc
    else:
        return xa_xif_join_names(tail(ns), cons((" " + xa_xao_esc(head(ns))), acc))

# Strip function bodies across top-level forms and nested `module` blocks to accelerate module expansion during XIF extraction;
# a dotted form list keeps its tail so the module expander reports the malformed `module` form itself.
def xa_xif_strip_forms(forms, acc):
    if (forms is None):
        return reverse(acc)
    elif (pairp(forms) is None):
        return xa_rev_prepend(acc, forms)
    else:
        return xa_xif_strip_forms(tail(forms), cons(xa_xif_strip_def(head(forms)), acc))

# Replace a `def`/`defun` body with `nil` while preserving its parameter list, return-type arrow, and capability clause for fast XIF extraction.
def xa_xif_strip_def(f):
    if (pairp(f) and symbolp(head(f))):
        hn = string_downcase(str(head(f)))
        if (al_equal(hn, "def") or al_equal(hn, "defun")):
            if (pairp(tail(f)) and pairp(tail(tail(f))) and pairp(tail(tail(tail(f))))):
                tail_2 = tail(tail(tail(f)))
                sig = xa_split_defun_sig(tail_2)
                if (al_truthy(head(sig)) and al_truthy(nth(2, sig))):
                    return [head(f), nth(1, f), nth(2, f), sym("->"), nth(1, sig), nth(3, sig), None]
                elif al_truthy(head(sig)):
                    return [head(f), nth(1, f), nth(2, f), sym("->"), nth(1, sig), None]
                elif al_truthy(nth(2, sig)):
                    return [head(f), nth(1, f), nth(2, f), nth(3, sig), None]
                else:
                    return [head(f), nth(1, f), nth(2, f), None]
            else:
                return f
        elif (al_equal(hn, "module") and pairp(tail(f))):
            return cons(head(f), cons(nth(1, f), xa_xif_strip_forms(tail(tail(f)), None)))
        elif (al_equal(hn, "impl") and pairp(tail(f))):
            return cons(head(f), cons(nth(1, f), xa_xif_strip_forms(tail(tail(f)), None)))
        else:
            return f
    else:
        return f

# Derive a module's `XIF1` cross-module interface (triggers, struct/data/type metas, and typed/unique signature stubs) for incremental XAO linking.
# !caps: (!jit !try)
def xa_xao_iface(forms0):
    return xa_xao_iface_core(forms0, None, None, True, None)

# Interface phase 2: re-derive the interface with the sibling `(xif-meta ...)` items (`extforms` = `(items)`) the
# unit's own compile will see, so its struct/data metas use cross-unit aliases, type names and the linker's ADT
# tag-base pins exactly as compiled. Pins alone (no sibling metas) repeat the isolated, provisional derivation.
# !caps: (!jit !try)
def xa_xao_iface_with(forms0, extforms):
    _shape = (
        True
        if ((extforms is None) or (pairp(extforms) and (tail(extforms) is None)))
        else raise_err("Malformed XAO extforms")
    )
    raw_items = (head(extforms) if pairp(extforms) else None)
    _ok = xa_xao_chk_ifitems(raw_items)
    items = xa_nte_items(raw_items)
    _t18 = xa_tref_chk_items_t18(items, None, None)
    ifm = xa_xif_pick_item_metas(items, None)
    return xa_xao_iface_core(forms0, ifm, xa_xif_pick_dbase_pins(items, None), al_bool((ifm is None)), None)

# Module-expands a module-using unit's body-stripped forms for its interface, after the whole-program frontend scan
# (`xa-fe-scan-forms-opts`) so a malformed form such as `(def f x -> i64 1)` inside a module gets the whole-program
# diagnostic instead of reaching (and crashing) the module rewriter, which trusts the shapes that scan enforces.
def xa_xif_expand_mod_forms(forms0, ifm, partial):
    _fe = xa_fe_scan_forms_opts(forms0, None)
    return xa_expand_modules_if_opt(xa_xif_strip_forms(forms0, None), ifm, partial)

# Collects all lowercased symbol names appearing inside a raw type expression tree into an AVL set.
def xa_xif_collect_type_syms(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            return xa_xif_collect_type_syms(rem, (acc if (x is None) else xa_avl_put(string_downcase(str(x)), True, acc)))
        elif pairp(x):
            return xa_xif_collect_type_syms(cons(head(x), cons(tail(x), rem)), acc)
        else:
            return xa_xif_collect_type_syms(rem, acc)

# Collects all type symbol names referenced in parameter or return annotations of exported `udefs` so opaque private structs/ADTs stay typecheckable.
def xa_xif_udefs_sig_types(defs, acc):
    if (defs is None):
        return acc
    else:
        f = head(defs)
        if al_truthy(xa_xif_def_shape_ok_p(f)):
            return xa_xif_udefs_sig_types(tail(defs), xa_xif_collect_type_syms(xa_xif_stub_raw_types(f), acc))
        else:
            return xa_xif_udefs_sig_types(tail(defs), acc)

# Expand a macro-containing unit for interface derivation, deferring unknown sibling imports during Phase-1 (`partial`)
# so module-private `defmacro`s expand cleanly before sibling module metadata arrives.
# !caps: !jit
def xa_xif_expand_mac_forms(forms0, ifm, partial):
    if (partial is None):
        return xa_expand_program_if(forms0, ifm)
    else:
        forms1 = xa_nt_desugar_forms(forms0)
        forms = xa_norm_vec_lits(forms1)
        _chk = xa_check_no_internal_syms_only_opts(forms, None)
        _chkx = xa_umac_chk_no_xam_defs(forms)
        _nchk = xa_mod_chk_nested_modimp(forms)
        hasm = xa_mod_has_forms_p(forms)
        mres = (
            xa_expand_modules_with_mods_ext(
                forms,
                xa_mod_ifm_types(ifm, None),
                xa_mod_ifm_mods(ifm, None),
                ifm,
                True
            )
            if al_truthy(hasm)
            else cons(forms, None)
        )
        mforms = head(mres)
        imp_unqual = tail(mres)
        _pchk = (xa_mod_enforce_privs(mforms) if al_truthy(hasm) else None)
        _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, None))
        _tmc = xa_tr_chk_macro_collide(mforms, ifm)
        start_id = (xa_umac_max_mg_loop([mforms], 0) + 1)
        res = xa_umac_run_pass_core(mforms, start_id, 0, None, None, xa_umac_total_fuel(), ifm, None, imp_unqual)
        if al_truthy(head(res)):
            out0 = nth(0, tail(res))
            hset = nth(1, tail(res))
            out1 = (xa_mod_enforce_privs(xa_mh_strip(out0)) if al_truthy(hasm) else out0)
            _chk2 = xa_check_no_internal_ops_opts(out1, None)
            return xa_nt_desugar_forms(xa_umac_prune_dead_helpers(out1, hset))
        else:
            raise RuntimeError(("Macro expansion error: " + tail(res)))

# Shared interface derivation; `ifm` (sibling metas, or nil in isolation) seeds alias expansion and the struct table,
# and `pins` (linker `__xa_data_base` forms) fix the tag bases of the unit's own `data` declarations.
# !caps: (!jit !try)
def xa_xao_iface_core(forms0, ifm, pins, partial, xme_p):
    tp0 = (xa_mod_xao_xme_meta(forms0) if al_truthy(xme_p) else [forms0, None, None])
    forms0b = xa_nt_desugar_forms(nth(0, tp0))
    _pgchk = xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(forms0b, None, None))
    has_mac = xa_umac_has_defmacro_p(forms0b)
    has_mod = (None if al_truthy(has_mac) else xa_mod_has_forms_p(forms0b))
    mforms0 = (xa_xif_expand_mac_forms(forms0b, ifm, partial) if al_truthy(has_mac) else (xa_xif_expand_mod_forms(forms0b, ifm, partial) if al_truthy(has_mod) else forms0b))
    uif = (
        xa_mod_unit_iface(forms0b, ifm)
        if al_truthy(xa_mod_has_forms_p(forms0b))
        else cons(None, None)
    )
    xme_mods = nth(2, tp0)
    mod_metas = (head(uif) if (xme_mods is None) else xa_append_fast(head(uif), xme_mods))
    xme_priv = nth(1, tp0)
    privmap = (
        tail(uif)
        if (xme_priv is None)
        else xa_mod_priv_union(xa_avl_keys_stk([xme_priv], None), xme_priv, tail(uif))
    )
    tares = xa_ta_xif_expand_if(mforms0, ifm)
    mforms = head(tares)
    tmetas = tail(tares)
    sd0 = xa_xif_pick(mforms, ["struct", "defstruct", "data"], None)
    sd = (sd0 if al_truthy(has_mac) else xa_norm_vec_lits(sd0))
    init = (xa_avl_put("__xif_partial_fields", True, None) if al_truthy(partial) else None)
    seed = xa_mac_seed_metas(xa_append_fast(ifm, pins), init, None)
    alltp = tail(xa_avl_get("__all_tparams", seed))
    stbl = xa_nt_collect_all(sd, seed, alltp)
    exp = xa_mac_expand_top_loop(sd, stbl, cons(1, None), None)
    sdmetas = xa_xif_pick(exp, ["__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"], None)
    mod1 = xa_scan_pre_metas(sdmetas, xa_cmod_new())
    tt = xa_cmod_typtbl(mod1)
    stypes = (None if (tt is None) else head(tail(tt)))
    gdefs0 = xa_xif_pick(exp, ["defun"], None)
    _rsv = xa_xao_chk_reserved_defs(xa_append_fast(mforms, gdefs0))
    gpub = xa_mod_filter_pub_defs(gdefs0, privmap, None, None)
    gdefs = head(gpub)
    gpub_set = tail(gpub)
    gpub_keys = (None if (privmap is None) else xa_avl_keys_stk([gpub_set], None))
    udefs0 = xa_xif_pick(mforms, ["def", "defun"], None)
    impl_defs0 = xa_xif_pick(xa_trxu_iface_inh(
        mforms,
        ifm,
        xa_trmp_iface_add_inherited(mforms, xa_trm_lower_impls(mforms, None))
    ), ["def", "defun"], None)
    impl_defs = (
        impl_defs0
        if (privmap is None)
        else head(xa_mod_filter_pub_defs(impl_defs0, privmap, None, None))
    )
    udefs = (udefs0 if (impl_defs is None) else xa_append_fast(udefs0, impl_defs))
    tgen0 = xa_tgx_iface_records(forms0b, ifm, pins, privmap, partial)
    tgen = xa_trxu_pub_recs(tgen0, privmap, xa_xif_udefs_sig_types(udefs, None), None)
    sig_types = (
        None
        if (privmap is None)
        else xa_xif_collect_type_syms([tgen], xa_xif_udefs_sig_types(udefs, None))
    )
    pub_metas = xa_xif_canon_vlin_metas(xa_mod_filter_pub_metas(
        xa_append_fast(tmetas, sdmetas),
        privmap,
        gpub_set,
        gpub_keys,
        sig_types,
        None
    ), None)
    trmetas = xa_xif_pub_trait_metas(
        xa_trxu_metas_inh(xa_tr_metas(mforms), mforms, ifm, None),
        privmap,
        sig_types,
        None
    )
    metas0 = xa_append_fast(mod_metas, xa_append_fast(pub_metas, xa_append_fast(trmetas, tgen)))
    atset = xa_trat_iface_names(xa_append_fast(mforms, ifm), None)
    r1 = xa_xif_sig_lines_t21(reverse(xa_trdyn_canon(xa_trat_iface_strip(udefs, atset, None))), stypes, None, None, None, None)
    r2 = xa_xif_sig_lines_t21(reverse(xa_trdyn_canon(xa_trat_iface_strip(gdefs, atset, None))), stypes, True, nth(1, r1), nth(0, r1), nth(2, r1))
    dynp = xa_trdyn_forms_use_p([udefs, gdefs])
    feat0 = (
        (
            [[sym("__xa_xif_feat"), "t15"], [sym("__xa_xif_feat"), "t18"]]
            if (al_truthy(dynp) or al_truthy(xa_tref_xif_t18_p(trmetas)))
            else [[sym("__xa_xif_feat"), "t15"]]
        )
        if (al_truthy(xa_trmp_has_meta2_p(trmetas)) or
            al_truthy(xa_rec_forms_use_p([udefs, gdefs, metas0])) or
            al_truthy(dynp))
        else None
    )
    t21p = al_or(
        nth(2, r2),
        lambda: al_or(
            xa_xif_metas_need_t21_p(metas0),
            lambda: xa_nte_iface_t21_p(pub_metas, [udefs, gdefs], xa_nte_meta_names(xa_append_fast(sdmetas, ifm), None))
        )
    )
    feat = (xa_append_fast(feat0, [[sym("__xa_xif_feat"), "t21"]]) if al_truthy(t21p) else feat0)
    metas = xa_append_fast(
        mod_metas,
        xa_append_fast(pub_metas, xa_append_fast(xa_append_fast(feat, trmetas), tgen))
    )
    trigs0 = xa_tgx_trigger_names(
        tgen,
        xa_trm_form_triggers(mforms, xa_xif_def_triggers(gdefs, xa_xif_meta_triggers(pub_metas, None)))
    )
    mtrig = xa_xif_mod_triggers((forms0b if (xme_mods is None) else xa_append_fast(forms0b, xme_mods)), None, trigs0)
    trigs = xa_xif_slash_mod_triggers(trigs0, head(mtrig), tail(mtrig))
    tline = xa_join_rev(cons("\n", xa_xif_join_names(trigs, ["T"])))
    mlines = xa_xif_meta_lines(metas, None)
    return xa_join_rev(xa_rev_prepend(reverse(nth(0, r2)), xa_rev_prepend(reverse(mlines), [tline, "XIF1\n"])))

# Interface items handed to xa-compile-xao: (xif-meta <meta>) / (xif-sig "<name>" <arity> <stub>)
# Check whether a parsed XIF interface item tuple has head tag `kind` (`xif-meta` or `xif-sig`).
def xa_xif_item_kind_p(it, kind):
    return (pairp(it) and (symbolp(head(it)) and al_equal(string_downcase(str(head(it))), kind)))

# Extract the list of raw `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` forms from XIF interface items (the
# linker's `__xa_data_base` tag pins are left to `xa-xif-pick-dbase-pins`, Wave-T14 templates to `xa-tgx-pick-items`,
# and W13-C `abi-entry` records, which are no meta forms, to `xa-xif-abi-entry-stale-items`).
def xa_xif_pick_item_metas(items, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        return xa_xif_pick_item_metas(tail(items), (
            cons(nth(1, it), acc)
            if (al_truthy(xa_xif_item_kind_p(it, "xif-meta")) and
                (not al_truthy(xa_xif_dbase_pin_item_p(it))) and
                (not al_truthy(xa_tgx_meta_p(nth(1, it)))) and
                (not al_truthy(xa_xif_abi_item_p(it))))
            else acc
        ))

# Check whether an interface item is a linker `(xif-meta (__xa_data_base ...))` ADT tag-base pin.
def xa_xif_dbase_pin_item_p(it):
    m = nth(1, it)
    return (pairp(m) and (symbolp(head(m)) and al_equal(string_downcase(str(head(m))), "__xa_data_base")))

# Extract the `(__xa_data_base "name" base)` pins the linker computed so this unit's own `data` declarations take the
# same tag bases as in a whole-program build of the manifest.
def xa_xif_pick_dbase_pins(items, acc):
    if (items is None):
        return reverse(acc)
    else:
        it = head(items)
        return xa_xif_pick_dbase_pins(tail(items), (
            cons(nth(1, it), acc)
            if (al_truthy(xa_xif_item_kind_p(it, "xif-meta")) and al_truthy(xa_xif_dbase_pin_item_p(it)))
            else acc
        ))

# Record an external function's unique-parameter bitmask under `?xu <name>` in the module's globals map.
def xa_xif_record_xu(name, pu, mod):
    umask = xa_xao_pu_mask(pu, 0, 0)
    if (umask > 0):
        k = (" ?xu " + string_downcase(name))
        nglobs = xa_sb_put(k, umask, xa_cmod_xcmglobs(mod))
        return xa_cmod_upd(mod, _globs, nglobs)
    else:
        return mod

# Check whether any raw type expression in worklist `stk` uses a parameterized container or generic type.
# A Wave-T9B length-indexed vector (`(f64-vec 16)` .. `(u8-vec 16)`, and their `!`-unique spellings) counts:
# its fixed length is part of the signature a sibling unit must see, so the raw form has to be recorded.
# `(vec T N)` needs no entry of its own, as `vec` is already a parameterized head. A Wave-T18 `&` borrow type counts
# too, so an importer learns the borrow slot from the raw signature.
def xa_xif_raw_has_param_p(stk, stypes):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if al_truthy(xa_bor_type_p(x)):
            return True
        elif (pairp(x) and symbolp(head(x)) and pairp(tail(x))):
            hs = string_downcase(str(head(x)))
            if (al_equal(hs, "vec") or
                al_equal(hs, "!vec") or
                al_equal(hs, "list") or
                al_equal(hs, "pvec") or
                al_equal(hs, "map") or
                al_equal(hs, "!map") or
                al_equal(hs, "pair") or
                al_equal(hs, "slice") or
                al_equal(hs, "fn") or
                al_equal(hs, "?") or
                al_equal(hs, "tuple") or
                al_equal(hs, "future") or
                al_equal(hs, "values")):
                return True
            elif al_truthy(xa_xif_lenvec_head_p(hs)):
                return True
            elif al_equal(hs, "struct"):
                return xa_xif_raw_has_param_p(rem, stypes)
            else:
                tm = (None if (stypes is None) else xa_sb_get_val((" ?typmeta:" + hs), stypes))
                if ((not (tm is None)) and (nth(0, tm) > 0)):
                    return True
                else:
                    return xa_xif_raw_has_param_p(xa_rev_prepend(tail(x), rem), stypes)
        elif pairp(x):
            return xa_xif_raw_has_param_p(cons(head(x), cons(tail(x), rem)), stypes)
        else:
            return xa_xif_raw_has_param_p(rem, stypes)

# Record a cross-module function's raw parameterized signature under ` ?gfn:<fname>` and optional ` ?gfntp:<fname>` (enabling ` ?has_gen` when needed).
def xa_xif_record_gfn(fname, rawptypes, rawret, hasret, fntps, need_gen, mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st0 = (None if (tt is None) else head(tail(tt)))
    st1 = (
        xa_sb_put(" ?has_gen", True, st0)
        if ((al_truthy(need_gen) or (not (fntps is None))) and
            ((st0 is None) or (xa_sb_get(" ?has_gen", st0) is None)))
        else st0
    )
    if ((st1 is None) or (xa_sb_get(" ?has_gen", st1) is None)):
        return mod
    else:
        st2 = xa_sb_put((" ?gfn:" + fname), cons(rawptypes, (rawret if al_truthy(hasret) else None)), st1)
        st3 = (st2 if (fntps is None) else xa_sb_put((" ?gfntp:" + fname), fntps, st2))
        return xa_cmod_set_typtbl(mod, [ft, st3])

# Check whether a raw type expression in a sibling XIF stub references only types known to `stypes` or `fntpset`
# (strictly: an unknown bare name is not assumed to be a struct).
def xa_xif_type_known_p(rawt, stypes, fntpset):
    return xa_is_type_expr_loop([cons(rawt, None)], stypes, True, fntpset, True, True)

# Fails closed when a sibling XIF stub type is unknown to this unit (its own and every pulled sibling's
# struct/data/alias metas are in `stypes` by now), instead of silently erasing it to `any` or misreading
# an alias name as a struct.
def xa_xif_chk_known_type(rawt, stypes, fntpset, name):
    if al_truthy(xa_xif_type_known_p(rawt, stypes, fntpset)):
        return True
    else:
        raise RuntimeError(("Link error: interface of " + (name + (" references unknown type " + xa_std_format_sexp(rawt)))))

# Checks every typed parameter of a sibling XIF stub with `xa-xif-chk-known-type`; a string-spelled type
# (`(v "!vec")`) is kept only for the uniqueness mask and drops to an untyped parameter, as before.
def xa_xif_sanitize_params(ps, stypes, fntpset, name, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        if ((pairp(p) and pairp(tail(p))) is None):
            return xa_xif_sanitize_params(tail(ps), stypes, fntpset, name, cons(p, acc))
        elif stringp(nth(1, p)):
            return xa_xif_sanitize_params(tail(ps), stypes, fntpset, name, cons(head(p), acc))
        else:
            _ok = xa_xif_chk_known_type(nth(1, p), stypes, fntpset, name)
            return xa_xif_sanitize_params(tail(ps), stypes, fntpset, name, cons(p, acc))

# Register a sibling module's `xif-sig` stub (expanding any seeded `__xa_type_meta` aliases first) into the current module.
def xa_xif_apply_sig_if(name, stub0, ifm, mod):
    stub = (
        stub0
        if (ifm is None)
        else (lambda ex: (head(ex) if pairp(ex) else stub0))(xa_expand_type_aliases_if([stub0], ifm))
    )
    tt0 = xa_cmod_typtbl(mod)
    stypes = (None if (tt0 is None) else head(tail(tt0)))
    hdr = (nth(1, stub) if pairp(tail(stub)) else None)
    isgenfn = pairp(hdr)
    hinfo = (xa_parse_fn_hdr(hdr, "Function error") if al_truthy(isgenfn) else None)
    fntps = (nth(2, hinfo) if al_truthy(isgenfn) else None)
    fneff = (nth(3, hinfo) if al_truthy(isgenfn) else None)
    fntpset = (None if (fntps is None) else xa_str_list_to_avl(fntps, None))
    effset = (None if (fneff is None) else xa_str_list_to_avl(fneff, None))
    rawparams = nth(2, stub)
    pu0 = xa_parse_param_uniques(rawparams, None, None)
    pu = cons(xa_bor_cap60(head(pu0), 0, None), tail(pu0))
    params = xa_xif_sanitize_params(rawparams, stypes, fntpset, name, None)
    pr = xa_parse_typed_params_tp(params, stypes, fntpset, None, None, None, None, None)
    sig = xa_split_defun_sig(tail(tail(tail(stub))))
    rawret0 = (
        (
            nth(1, sig)
            if al_truthy(xa_xif_lenvec_ret_p(nth(1, sig)))
            else head(xa_split_ret_refinement_tp(nth(1, sig), stypes, True, fntpset))
        )
        if al_truthy(head(sig))
        else None
    )
    ret_ok = (
        (xa_xif_chk_known_type(rawret0, stypes, fntpset, name) if (not stringp(rawret0)) else None)
        if al_truthy(head(sig))
        else None
    )
    rawret = (rawret0 if al_truthy(ret_ok) else None)
    rtype = (xa_norm_type_val_in(rawret, stypes, True, fntpset, True) if al_truthy(ret_ok) else 0)
    runiq = (
        xa_type_unique_base(rawret0)
        if (al_truthy(head(sig)) and al_truthy(xa_type_is_unique_p(rawret0)))
        else None
    )
    sname = (str(head(hdr)) if al_truthy(isgenfn) else (str(hdr) if symbolp(hdr) else name))
    rawptypes = nth(4, pr)
    _effok = xa_validate_fn_type_effs((cons(rawret, rawptypes) if al_truthy(ret_ok) else rawptypes), effset)
    cres = (xa_parse_fn_cap_spec_in(nth(3, sig), effset) if al_truthy(nth(2, sig)) else None)
    fneffdecl = (None if (cres is None) else nth(1, cres))
    need_gen = (
        isgenfn
        if al_truthy(isgenfn)
        else (
            True
            if (not (fneff is None))
            else (
                True
                if (not (fneffdecl is None))
                else xa_xif_raw_has_param_p((cons(rawret, rawptypes) if al_truthy(ret_ok) else rawptypes), stypes)
            )
        )
    )
    mod1 = xa_bor_record_xb(
        name,
        head(pu),
        xa_xif_record_xu(name, head(pu), xa_scan_record_fnmeta(sname, cons(tail(pu), head(pu)), runiq, None, mod))
    )
    mod2 = xa_xif_put_extft(name, nth(1, pr), rtype, nth(2, pr), mod1)
    mod3 = (
        mod2
        if al_equal(sname, name)
        else xa_xif_put_extft(sname, nth(1, pr), rtype, nth(2, pr), mod2)
    )
    mod4 = xa_xif_record_gfn(name, rawptypes, rawret, ret_ok, fntps, need_gen, mod3)
    mod5 = (
        mod4
        if al_equal(sname, name)
        else xa_xif_record_gfn(sname, rawptypes, rawret, ret_ok, fntps, need_gen, mod4)
    )
    mod6 = xa_scan_record_fneff(name, fneff, fneffdecl, mod5)
    ridx = xa_rest_marker_idx(rawparams, 0)
    mod6b = xa_xif_record_xnull(name, sname, rawparams, nth(4, sig), mod6)
    mod7 = (mod6b if (ridx < 0) else xa_xif_record_rest(name, ridx, mod6b))
    if al_equal(sname, name):
        return mod7
    else:
        mod8 = xa_scan_record_fneff(sname, fneff, fneffdecl, mod7)
        if (ridx < 0):
            return mod8
        else:
            return xa_xif_record_rest(sname, ridx, mod8)

# Records a sibling's generated nullary constructor, proven by its stub's tag-only body (`xa-xif-null-body`), under
# `" ?xnull:<name>"` = tag, which `xa-trdyn-null-ok-p` reads for a `(C)` call no local definition answers.
def xa_xif_record_xnull(name, sname, rawparams, body, mod):
    if ((rawparams is None) and
        pairp(body) and
        (tail(body) is None) and
        al_truthy(xa_xif_null_lit_p(head(body)))):
        tt = xa_cmod_typtbl(mod)
        ft = (None if (tt is None) else head(tt))
        st = (None if (tt is None) else head(tail(tt)))
        k = nth(1, head(body))
        st1 = xa_sb_put((" ?xnull:" + string_downcase(name)), k, st)
        return xa_cmod_set_typtbl(mod, [ft, xa_sb_put((" ?xnull:" + string_downcase(sname)), k, st1)])
    else:
        return mod

# Record an imported sibling's `&rest` arity under `" ?rest:<name>"` and queue the name in `" ?rest_ext"`,
# the list `xa-rstl-lower-cmod` reads so a cross-unit variadic call packs exactly like a same-file one.
def xa_xif_record_rest(name, ridx, mod):
    tt = xa_cmod_typtbl(mod)
    ft = (None if (tt is None) else head(tt))
    st = (None if (tt is None) else head(tail(tt)))
    st1 = xa_sb_put((" ?rest:" + name), ridx, st)
    return xa_cmod_set_typtbl(
        mod,
        [ft, xa_sb_put(" ?rest_ext", cons(name, xa_sb_get_val(" ?rest_ext", st1)), st1)]
    )

# Append an external function's `(ptypes . rtype)` signature to the `?extft` entry of the module's type table.
def xa_xif_put_extft(name, ptypes, rtype, hastyp, mod):
    if (al_truthy(hastyp) or (not al_equal(rtype, 0))):
        tt = xa_cmod_typtbl(mod)
        ft = (None if (tt is None) else head(tt))
        st = (None if (tt is None) else head(tail(tt)))
        old = (lambda h: (None if (h is None) else tail(h)))(xa_sb_get(" ?extft", st))
        return xa_cmod_set_typtbl(mod, [ft, xa_sb_put(" ?extft", cons(cons(name, cons(ptypes, rtype)), old), st)])
    else:
        return mod

# Tail-recursive worker applying all `xif-sig` items with seeded sibling `ifm` type-alias metadata, and marking every
# `xif-ustd` name (a sibling's user definition of a stdlib function) ` ?user_std:` like a same-unit override (U4).
def xa_xif_apply_sigs_loop(items, ifm, mod):
    if (items is None):
        return mod
    else:
        it = head(items)
        if al_truthy(xa_xif_item_kind_p(it, "xif-sig")):
            fx = xa_trdyn_stub_fix(nth(3, it), ifm, mod)
            return xa_xif_apply_sigs_loop(tail(items), ifm, xa_xif_apply_sig_if(nth(1, it), head(fx), ifm, tail(fx)))
        elif al_truthy(xa_xif_item_kind_p(it, "xif-ustd")):
            return xa_xif_apply_sigs_loop(tail(items), ifm, xa_scan_pre_mark_user_std(nth(1, it), mod))
        else:
            return xa_xif_apply_sigs_loop(tail(items), ifm, mod)

# Raw parameter and return type expressions of an (alias-expanded) `xif-sig` stub, skipping string-spelled types.
def xa_xif_stub_raw_types(stub):
    ps = (nth(2, stub) if pairp(tail(tail(stub))) else None)
    sig = xa_split_defun_sig((tail(tail(tail(stub))) if pairp(tail(tail(stub))) else None))
    pts = xa_xif_param_raw_types(ps, None)
    if (al_truthy(head(sig)) and (not stringp(nth(1, sig)))):
        return cons(nth(1, sig), pts)
    else:
        return pts

# Collects the declared raw types of a stub parameter list (non-string annotations only).
def xa_xif_param_raw_types(ps, acc):
    if (pairp(ps) is None):
        return acc
    elif (pairp(head(ps)) and pairp(tail(head(ps))) and (not stringp(nth(1, head(ps))))):
        return xa_xif_param_raw_types(tail(ps), cons(nth(1, head(ps)), acc))
    else:
        return xa_xif_param_raw_types(tail(ps), acc)

# Tests whether any sibling `xif-sig` stub is generic or uses a parameterized type known from the sibling metas, i.e.
# whether applying the stubs will turn on Wave-2 (`" ?has_gen"`).
def xa_xif_sigs_need_gen_p(items, ifm, stypes):
    if (items is None):
        return None
    else:
        it = head(items)
        if al_truthy(xa_xif_item_kind_p(it, "xif-sig")):
            stub0 = nth(3, it)
            stub = (
                stub0
                if (ifm is None)
                else (lambda ex: (head(ex) if pairp(ex) else stub0))(xa_expand_type_aliases_if([stub0], ifm))
            )
            hdr = (nth(1, stub) if pairp(tail(stub)) else None)
            if (pairp(hdr) or al_truthy(xa_xif_raw_has_param_p(xa_xif_stub_raw_types(stub), stypes))):
                return True
            else:
                return xa_xif_sigs_need_gen_p(tail(items), ifm, stypes)
        else:
            return xa_xif_sigs_need_gen_p(tail(items), ifm, stypes)

# Stubs are applied after the unit's own scan, but a generic/parameterized sibling stub must turn on `" ?has_gen"`
# BEFORE it, so own functions record their raw `" ?gfn:"` signatures (and explicit `-> any` stays `any`).
def xa_xif_pre_mark_gen(items, ifm, mod):
    tt = xa_cmod_typtbl(mod)
    st = (None if (tt is None) else head(tail(tt)))
    if ((not (st is None)) and al_truthy(xa_sb_has_p(" ?has_gen", st))):
        return mod
    elif al_truthy(xa_xif_sigs_need_gen_p(items, ifm, st)):
        return xa_scan_pre_mark_gen(mod)
    else:
        return mod

# Expand built-in macros (`struct`/`data`/type aliases) against sibling metas and the linker's ADT tag-base pins,
# localize module-private generated struct/data helpers, enforce reserved stdlib names on expanded defs (unless
# compiling `std_`), resolve caller and sibling aliases for Wave-2 pre-marking, and scan.
def xa_xif_scan_unit(forms, objid, items, ifm, privmap, mod):
    _pchk = xa_check_pure_syntax(forms)
    _nchk = xa_mod_chk_nested_modimp(forms)
    mforms = (xa_expand_modules_if(forms, ifm) if al_truthy(xa_mod_has_forms_p(forms)) else forms)
    xr = xa_expand_macros_seeded_x(
        mforms,
        xa_append_fast(ifm, xa_xif_pick_dbase_pins(items, None)),
        xa_tgx_pick_items(items, None),
        privmap,
        True,
        items
    )
    linked = tail(xr)
    xforms = xa_tgx_globalize(
        xa_mod_localize_priv_defs(head(xr), privmap, None),
        xa_tgx_union(nth(1, linked), None),
        None
    )
    _rsv = (True if al_equal(objid, "std_") else xa_xao_chk_reserved_defs(xforms))
    alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm))
    items_2 = xa_nte_rw_items(items, ifm)
    __th_1 = mod
    __th_2 = xa_scan_pre_metas(ifm, __th_1)
    __th_3 = xa_xif_pre_mark_gen(items_2, alias_metas, __th_2)
    __th_4 = xa_scan_pre_metas(xforms, __th_3)
    __th_5 = xa_scan_top_raw(xforms, __th_4)
    __th_6 = xa_xif_apply_sigs_loop(items_2, alias_metas, __th_5)
    return xa_tgx_mark_mod(linked, __th_6)

# Check whether an ASCII byte is horizontal whitespace (space, tab, or CR) for manifest parsing.
def xa_uxd_ws_p(ch: int) -> bool:
    return (al_equal(ch, 32) or (al_equal(ch, 9) or al_equal(ch, 13)))

# Advance an index past leading horizontal whitespace in a daemon manifest line.
def xa_uxd_skip_ws_l(s: str, i: int, end: int) -> int:
    if (i >= end):
        return i
    elif al_truthy(xa_uxd_ws_p(al_at(s, i))):
        return xa_uxd_skip_ws_l(s, (i + 1), end)
    else:
        return i

# Trim trailing horizontal whitespace from a daemon manifest line.
def xa_uxd_trim_ws_r(s: str, l0: int, i: int) -> int:
    if (i <= l0):
        return i
    elif al_truthy(xa_uxd_ws_p(al_at(s, (i - 1)))):
        return xa_uxd_trim_ws_r(s, l0, (i - 1))
    else:
        return i

# Join a base directory and relative file path for daemon manifest resolution.
def xa_uxd_join_path(dir: str, rel: str) -> str:
    if al_equal(dir, "."):
        return rel
    elif al_equal(dir, "/"):
        return ("/" + rel)
    else:
        return (dir + ("/" + rel))

# Check via `sys-stat` whether a path exists and is a regular file (rejects directories, FIFOs, sockets, and devices).
# !caps: !fs-ro
def xa_uxd_regfile_p(p):
    st = sys_stat(p)
    return (pairp(st) and al_bool(al_num_eq((nth(2, st) & 61440), 32768)))

# Parse a newline-delimited manifest file (ignoring comments/blanks) and parse all referenced `.aln` source files.
# !caps: !fs-ro
def xa_uxd_man_loop(text, pos, n, mdir, acc):
    if (pos >= n):
        return cons(True, reverse(acc))
    else:
        nl = string_find(text, "\n", pos)
        raw_end = (n if (nl < 0) else nl)
        nxt = (n if (nl < 0) else (nl + 1))
        l0 = xa_uxd_skip_ws_l(text, pos, raw_end)
        l1 = xa_uxd_trim_ws_r(text, l0, raw_end)
        if ((l0 >= l1) or al_equal(al_at(text, l0), 35)):
            return xa_uxd_man_loop(text, nxt, n, mdir, acc)
        else:
            entry = al_sub(text, l0, l1)
            fpath = (entry if al_equal(al_at(entry, 0), 47) else xa_uxd_join_path(mdir, entry))
            if (xa_uxd_regfile_p(fpath) is None):
                return cons(None, ("manifest entry not found: " + entry))
            else:
                pforms = xa_std_parse_lisp(read_file(fpath))
                return xa_uxd_man_loop(text, nxt, n, mdir, xa_rev_prepend(pforms, acc))

# Load and parse all source files listed in a compiler-daemon manifest file.
# !caps: !fs-ro
def xa_uxd_read_manifest(mpath, cwd):
    if (xa_uxd_regfile_p(mpath) is None):
        return cons(None, ("manifest file not found: " + mpath))
    else:
        text = read_file(mpath)
        return xa_uxd_man_loop(text, 0, al_len(text), cwd, None)

# Replace CR/LF bytes with spaces so daemon protocol replies remain single-line framed.
def xa_uxd_one_line_loop(s: str, i: int, n: int, acc: XaCompStrList) -> str:
    if (i >= n):
        return xa_join_rev(acc)
    else:
        c = al_at(s, i)
        p = (" " if (al_equal(c, 10) or al_equal(c, 13)) else al_sub(s, i, (i + 1)))
        return xa_uxd_one_line_loop(s, (i + 1), n, cons(p, acc))

# Sanitize an arbitrary message string into a single-line daemon response.
def xa_uxd_one_line(s: str) -> str:
    return xa_uxd_one_line_loop(s, 0, al_len(s), None)

# Write a bounded-timeout reply to a client Unix socket fd and close it.
# !caps: !net
def xa_uxd_reply_close(cfd, msg):
    _ = unix_write_bounded(cfd, msg, 2000)
    return unix_close(cfd)

# Verify a single capability token requested for daemon eval is empty or `none`.
def xa_uxd_eval_cap_safe_p(c: str) -> bool:
    return (al_equal(c, "") or al_equal(c, "none"))

# Verify every comma-separated capability token in a daemon eval request is safe (`none`).
def xa_uxd_eval_caps_list_ok_p(xs: XaCompStrList) -> bool:
    if (xs is None):
        return True
    elif al_truthy(xa_uxd_eval_cap_safe_p(head(xs))):
        return xa_uxd_eval_caps_list_ok_p(tail(xs))
    else:
        return None

# Reject any daemon `(eval ...)` request asking for capabilities beyond `none`.
def xa_uxd_eval_caps_ok_p(caps):
    if (caps is None):
        return True
    elif stringp(caps):
        if (al_equal(caps, "") or al_equal(caps, "none")):
            return True
        else:
            return xa_uxd_eval_caps_list_ok_p(xa_split_comma(caps))
    else:
        return None

# Check that a daemon compile request path is a non-empty absolute path starting with `/`.
def xa_uxd_absolute_path_p(path):
    return (stringp(path) and (al_bool((al_len(path) > 0)) and al_equal(al_at(path, 0), 47)))

# Validate a 13- or 14-element `compile-v2` daemon request (compiler binary fingerprint and absolute paths) and
# read/parse its source or manifest.
# !caps: !fs
def xa_uxd_read_compile_req(req, fingerprint):
    rlen = xa_list_len(req)
    if (((not al_equal(rlen, 13)) and (not al_equal(rlen, 14))) or
        (not al_equal(nth(11, req), fingerprint))):
        return cons(None, "bad compile request or compiler identity mismatch")
    else:
        src_path = nth(1, req)
        out_path = nth(2, req)
        is_man = nth(9, req)
        if ((xa_uxd_absolute_path_p(src_path) is None) or
            (xa_uxd_absolute_path_p(out_path) is None) or
            (xa_uxd_absolute_path_p(nth(12, req)) is None)):
            return cons(None, "bad compile paths")
        elif al_truthy((
            lambda st:
                (pairp(st) and al_bool((not al_num_eq((nth(2, st) & 61440), 32768))))
        )(sys_lstat(out_path))):
            return cons(None, "refusing symlink or non-regular output path")
        elif al_truthy(is_man):
            return xa_uxd_read_manifest(src_path, nth(12, req))
        elif (xa_uxd_regfile_p(src_path) is None):
            return cons(None, "file not found")
        else:
            return cons(True, xa_std_parse_lisp(read_file(src_path)))

# Compile the `(forms . privmap)` of `xa-expand-user-macros-try` for a daemon `compile-v2` request through the AIR
# x86-64 pipeline (request caps, shake, -O2, contracts, trace, and `--no-typecheck`/`--strict-types`, as the cold
# `alien` build) and write the ELF.
# !caps: (!jit !try !fs)
def xa_uxd_handle_compile_air(fpm, req):
    caps = nth(3, req)
    trace_fn = nth(8, req)
    tfn = (trace_fn if (stringp(trace_fn) and (al_len(trace_fn) > 0)) else None)
    tc_raw = xa_nth_safe(13, req)
    tc_mode = (sym("strict") if al_eq(tc_raw, sym("strict")) else (True if (not (tc_raw is None)) else None))
    cmod = xa_air_prep_cmod_tc(
        head(fpm),
        ("all" if (caps is None) else caps),
        nth(4, req),
        nth(10, req),
        nth(5, req),
        nth(6, req),
        nth(7, req),
        tfn,
        True,
        tc_mode,
        (True if (tail(fpm) is None) else tail(fpm))
    )
    packed = xa_compile_air_m4b_cmod_elf(cmod, nth(10, req))
    _ = xa_write_elf_raw(nth(2, req), packed)
    return ("OK " + (str(head(packed)) + "\n"))

# Error payload of a failed `xa-try` (or an error message) as text.
def xa_uxd_err_text(v):
    if stringp(v):
        return v
    else:
        return format_sexp(v)

# Single-line `ERR <msg>` daemon reply for an error payload.
def xa_uxd_err_line(v):
    return ("ERR " + (xa_uxd_one_line(xa_uxd_err_text(v)) + "\n"))

# Compile a prepared request inside `xa-try` and return its `OK <bytes>` / `ERR <msg>` reply line.
# !caps: (!jit !try !fs)
def xa_uxd_compile_air_reply(req, fpm):
    res = xa_try((lambda : xa_uxd_handle_compile_air(fpm, req)))
    if al_equal(al_at(res, 0), sym("ok")):
        return al_at(res, 1)
    else:
        return xa_uxd_err_line(al_at(res, 1))

# Parse and clamp a 7- or 8-element daemon `(eval ...)` request (checking capability safety, mem/step caps, and optional typecheck mode `nil`/`t`/`strict`).
def xa_uxd_eval_parse(req):
    rlen = xa_list_len(req)
    if ((not al_equal(rlen, 7)) and (not al_equal(rlen, 8))):
        return cons(None, "bad eval request")
    else:
        forms_raw = nth(1, req)
        fn_name = nth(2, req)
        args_raw = nth(3, req)
        caps = nth(4, req)
        mb_raw = nth(5, req)
        ms_raw = nth(6, req)
        tc_raw = xa_nth_safe(7, req)
        tc_mode = (sym("strict") if al_eq(tc_raw, sym("strict")) else (True if (not (tc_raw is None)) else None))
        if (stringp(fn_name) is None):
            return cons(None, "bad eval fn name")
        elif (xa_uxd_eval_caps_ok_p(caps) is None):
            return cons(None, "eval daemon forbids requested capability")
        else:
            max_bytes = (
                (67108864 if (mb_raw > 67108864) else mb_raw)
                if (numberp(mb_raw) and (mb_raw > 0))
                else 1048576
            )
            max_steps = (
                (10000000 if (ms_raw > 10000000) else ms_raw)
                if (numberp(ms_raw) and (ms_raw > 0))
                else 1000000
            )
            forms = (xa_std_parse_lisp(forms_raw) if stringp(forms_raw) else forms_raw)
            args = (
                (
                    None
                    if (al_equal(args_raw, "") or al_equal(args_raw, "()"))
                    else (lambda ap: (None if (ap is None) else head(ap)))(xa_std_parse_lisp(args_raw))
                )
                if stringp(args_raw)
                else args_raw
            )
            return cons(
                True,
                [forms, fn_name, args, ("none" if (caps is None) else caps), max_bytes, max_steps, tc_mode]
            )

# Worker-side evaluator running a single parsed `(eval ...)` request inside `xa-jit-sandbox` and formatting `OK`/`ERR`.
# !caps: !jit
def xa_uxd_run_eval(line):
    parsed = xa_std_parse_lisp(line)
    if ((pairp(head(parsed)) is None) or
        al_truthy(tail(parsed)) or
        (not al_eq(head(head(parsed)), sym("eval")))):
        return "ERR bad eval request"
    else:
        p = xa_uxd_eval_parse(head(parsed))
        if (head(p) is None):
            return ("ERR " + tail(p))
        else:
            spec = tail(p)
            res = xa_jit_sandbox(nth(0, spec), nth(1, spec), nth(2, spec), nth(3, spec), nth(4, spec), nth(5, spec))
            if al_equal(al_at(res, 0), sym("ok")):
                return ("OK " + xa_uxd_one_line(format_sexp(al_at(res, 1))))
            else:
                value = al_at(res, 1)
                return ("ERR " + xa_uxd_one_line((value if stringp(value) else format_sexp(value))))

# Entry point invoked in an isolated `prlimit`/`timeout` subprocess (`--call xa-uxd-eval-worker`) to run one eval line from stdin.
# !caps: (!io !jit)
def xa_uxd_eval_worker():
    return xa_uxd_run_eval(read_line())

# Inspect a raw daemon `(eval ...)` wire line via pure `xa-std-parse-lisp-try` to decode its optional 8th element (`nil`, `t`, or `strict`).
def xa_uxd_eval_tc_mode(line: str):
    pres = xa_std_parse_lisp_try(line)
    if (not al_eq(al_at(pres, 0), sym("ok"))):
        return None
    else:
        parsed = al_at(pres, 1)
        if (pairp(head(parsed)) and (tail(parsed) is None) and al_eq(head(head(parsed)), sym("eval"))):
            v = xa_nth_safe(7, head(parsed))
            if al_eq(v, sym("strict")):
                return sym("strict")
            elif (not (v is None)):
                return True
            else:
                return None
        else:
            return None

# Spawn a CPU/AS/time-bounded child compiler subprocess to execute a daemon `(eval ...)` request safely.
# !caps: (!exec !net)
def xa_uxd_handle_eval(cfd, line: str):
    tcm = xa_uxd_eval_tc_mode(line)
    cmd = ("exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --strict-types --call xa-uxd-eval-worker" if al_eq(tcm, sym("strict")) else ("exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --no-typecheck --call xa-uxd-eval-worker" if (not (tcm is None)) else "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --call xa-uxd-eval-worker"))
    res = sys_exec(["/bin/sh", "-c", cmd], (line + "\n"))
    out = head(tail(res))
    if (al_equal(head(res), 0) and (al_len(out) > 0) and (al_len(out) <= 262144)):
        return xa_uxd_reply_close(cfd, (xa_uxd_one_line(out) + "\n"))
    else:
        return xa_uxd_reply_close(cfd, "ERR eval worker failed or exceeded a resource limit\n")

# Parse one `(compile-v2 ...)` wire line (pure `xa-std-parse-lisp-try`), validate it under `xa-try`, read its sources
# and expand user macros: `(t req forms . privmap)` or `(nil . err-msg)`.
# !caps: (!try !fs !jit)
def xa_uxd_prep_compile(line: str, fingerprint):
    pres = xa_std_parse_lisp_try(line)
    if (not al_eq(al_at(pres, 0), sym("ok"))):
        return cons(None, "parse error")
    else:
        parsed = al_at(pres, 1)
        if (not (pairp(head(parsed)) and
            (tail(parsed) is None) and
            al_eq(head(head(parsed)), sym("compile-v2")))):
            return cons(None, "bad compile request")
        else:
            req = head(parsed)
            rres = xa_try((lambda : xa_uxd_read_compile_req(req, fingerprint)))
            if (not al_equal(al_at(rres, 0), sym("ok"))):
                return cons(None, xa_uxd_err_text(al_at(rres, 1)))
            elif (head(al_at(rres, 1)) is None):
                return cons(None, tail(al_at(rres, 1)))
            else:
                ures = xa_expand_user_macros_try(tail(al_at(rres, 1)))
                if (head(ures) is None):
                    return ures
                else:
                    return cons(True, cons(req, tail(ures)))

# Handle the control commands of one request line (`(ping)`, `(identity)`, `(eval ...)`, oversized and unknown
# requests reply and return t; `(quit)` replies and returns nil); a `(compile-v2 ...)` line returns 'compile.
# !caps: (!exec !net)
def xa_uxd_dispatch_control(cfd, line, fingerprint):
    if al_equal(line, "(ping)"):
        _ = xa_uxd_reply_close(cfd, "PONG\n")
        return True
    elif al_equal(line, "(identity)"):
        _ = xa_uxd_reply_close(cfd, ("PONG " + (fingerprint + "\n")))
        return True
    elif al_equal(line, "(quit)"):
        _ = xa_uxd_reply_close(cfd, "BYE\n")
        return None
    elif (al_len(line) > 65535):
        _ = xa_uxd_reply_close(cfd, "ERR daemon request too large\n")
        return True
    elif al_truthy(string_eq_at(line, 0, "(eval ")):
        _ = xa_uxd_handle_eval(cfd, line)
        return True
    elif al_truthy(string_eq_at(line, 0, "(compile-v2 ")):
        return sym("compile")
    else:
        _ = xa_uxd_reply_close(cfd, "ERR unknown command\n")
        return True

# Route one daemon request: control and eval commands plus compiles; returns nil after `(quit)`.
# !caps: (!exec !net !try !fs !jit)
def xa_uxd_dispatch_air(cfd, line, fingerprint):
    ctl = xa_uxd_dispatch_control(cfd, line, fingerprint)
    if (not al_eq(ctl, sym("compile"))):
        return ctl
    else:
        pr = xa_uxd_prep_compile(line, fingerprint)
        _ = xa_uxd_reply_close(cfd, (
            xa_uxd_compile_air_reply(head(tail(pr)), tail(tail(pr)))
            if al_truthy(head(pr))
            else xa_uxd_err_line(tail(pr))
        ))
        return True

# Close the daemon's listening socket and unlink its path (after `(quit)` or an accept failure), returning 0.
# !caps: (!net !fs)
def xa_uxd_shutdown(lfd, sock_path):
    _ = unix_close(lfd)
    _2 = sys_unlink(sock_path)
    return 0

# Accept loop of the warm compile daemon: serve one bounded request line per connection until `(quit)`.
# !caps: (!exec !net !try !fs !jit)
def xa_uxd_loop_air(lfd, sock_path, fingerprint):
    cfd = unix_accept(lfd)
    if (cfd is None):
        return xa_uxd_shutdown(lfd, sock_path)
    else:
        line = unix_read_line_bounded(cfd, 65535, 2000)
        if ((line is None) or al_equal(al_len(line), 0)):
            _ = unix_close(cfd)
            return xa_uxd_loop_air(lfd, sock_path, fingerprint)
        elif al_truthy(xa_uxd_dispatch_air(cfd, line, fingerprint)):
            return xa_uxd_loop_air(lfd, sock_path, fingerprint)
        else:
            return xa_uxd_shutdown(lfd, sock_path)

# Fingerprint this daemon's own executable (`stat` of `/proc/$PPID/exe` from a child shell) as `dev:ino:size:mtime`.
# !caps: !exec
def xa_uxd_self_fingerprint():
    identity = sys_exec(["/bin/sh", "-c", "exec /usr/bin/stat -Lc '%d:%i:%s:%Y' -- \"/proc/$PPID/exe\""], "")
    if (not al_equal(head(identity), 0)):
        raise RuntimeError("could not fingerprint running compiler")
    else:
        fp = head(tail(identity))
        return al_sub(fp, 0, (al_len(fp) - 1))

# Warm compiler daemon (`alien --daemon-start`): listens on `sock-path` and serves AIR x86-64 compiles, evals and
# control requests.
# !caps: (!exec !net !try !fs !jit)
def xa_unix_daemon_serve_air(sock_path):
    fingerprint = xa_uxd_self_fingerprint()
    lfd = unix_listen(sock_path)
    if (lfd is None):
        raise RuntimeError(("unix-listen failed: " + sock_path))
    else:
        return xa_uxd_loop_air(lfd, sock_path, fingerprint)

# Format a non-negative integer as a Lean 4 `Nat` literal (defaulting invalid values to `999` to fail closed).
def xa_lean_nat(n):
    if (numberp(n) and (n >= 0)):
        return str(n)
    else:
        return "999"

# Format a signed integer as a Lean 4 `Int` literal (parenthesizing negatives; invalid values emit out-of-range sentinel).
def xa_lean_int(n):
    if (numberp(n) is None):
        return "18446744073709551616"
    elif (n < 0):
        return xa_cat3("(", str(n), ")")
    else:
        return str(n)

# Emit a `.invalidOp` Lean 4 `RawEncCheck` record so unrecognized/unresolved IR opcodes fail verification closed.
def xa_lean_push_invalid(op, acc):
    return cons((".invalidOp " + xa_lean_nat(op)), acc)

# Emit a `.branchRel` Lean 4 `RawEncCheck` with the resolved 32-bit PC-relative displacement.
def xa_lean_push_br(op, lbl, nextva, tbl, acc):
    dst = xa_sb_get_val(lbl, tbl)
    if (dst is None):
        return xa_lean_push_invalid(op, acc)
    else:
        rel = (dst - nextva)
        return cons(xa_cat4(".branchRel ", xa_lean_nat(op), " ", xa_lean_int(rel)), acc)

# Emit a `.branchRel8` Lean 4 `RawEncCheck` with the resolved 8-bit short-branch displacement.
def xa_lean_push_br8(op, lbl, nextva, tbl, acc):
    dst = xa_sb_get_val(lbl, tbl)
    if (dst is None):
        return xa_lean_push_invalid(op, acc)
    else:
        rel = (dst - nextva)
        return cons(xa_cat4(".branchRel8 ", xa_lean_nat(op), " ", xa_lean_int(rel)), acc)

# Emit a `.regReg` Lean 4 `RawEncCheck` recording opcode and register operand indices.
def xa_lean_push_regreg(op, dst, src, acc):
    return cons(xa_cat5(".regReg ", xa_lean_nat(op), " ", xa_lean_nat(dst), (" " + xa_lean_nat(src))), acc)

# Emit a `.regMem` Lean 4 `RawEncCheck` recording opcode, register, base register, and displacement.
def xa_lean_push_regmem(op, reg, base, disp, acc):
    p1 = xa_cat5(".regMem ", xa_lean_nat(op), " ", xa_lean_nat(reg), " ")
    return cons(xa_cat4(p1, xa_lean_nat(base), " ", xa_lean_int(disp)), acc)

# Emit a `.memImm32` Lean 4 `RawEncCheck` for a `mov qword [base+disp], imm32` store (opcode 142 `mov-mi64`, e.g. the
# `-O2` GC slot-count stores and nil fills of `xa-gcd-rewrite`), recording base register, displacement, and immediate.
def xa_lean_push_memimm(op, base, disp, imm, acc):
    p1 = xa_cat5(".memImm32 ", xa_lean_nat(op), " ", xa_lean_nat(base), " ")
    return cons(xa_cat4(p1, xa_lean_int(disp), " ", xa_lean_int(imm)), acc)

# Emit a `.sibOp` Lean 4 `RawEncCheck` recording opcode, register, base, index, scale, and displacement.
def xa_lean_push_sib(op, reg, base, idx, scale, disp, acc):
    p1 = xa_cat5(".sibOp ", xa_lean_nat(op), " ", xa_lean_nat(reg), " ")
    p2 = xa_cat5(xa_lean_nat(base), " ", xa_lean_nat(idx), " ", xa_lean_nat(scale))
    return cons(xa_cat4(p1, p2, " ", xa_lean_int(disp)), acc)

# Emit a `.vexOp` Lean 4 `RawEncCheck` recording a 3-register AVX/VEX opcode and operand register indices.
def xa_lean_push_vex(op, dst, src1, src2, acc):
    p1 = xa_cat5(".vexOp ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ")
    return cons(xa_cat4(p1, xa_lean_nat(src1), " ", xa_lean_nat(src2)), acc)

# Emit a `.vexImm` Lean 4 `RawEncCheck` recording a VEX opcode with an 8-bit immediate.
def xa_lean_push_veximm(op, dst, src, imm8, acc):
    p1 = xa_cat5(".vexImm ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ")
    return cons(xa_cat4(p1, xa_lean_nat(src), " ", xa_lean_nat(imm8)), acc)

# Emit a `.aluImm32` Lean 4 `RawEncCheck` recording an ALU/TLS immediate instruction.
def xa_lean_push_aluimm(op, dst, imm, acc):
    p1 = xa_cat5(".aluImm32 ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ")
    return cons((p1 + xa_lean_int(imm)), acc)

# Emit a `.shiftImm` Lean 4 `RawEncCheck` recording a shift-by-immediate instruction.
def xa_lean_push_shiftimm(op, dst, imm, acc):
    p1 = xa_cat5(".shiftImm ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ")
    return cons((p1 + xa_lean_int(imm)), acc)

# Emit a `.movImm64` Lean 4 `RawEncCheck` recording a 64-bit immediate move.
def xa_lean_push_movimm(dst, imm, acc):
    return cons(xa_cat4(".movImm64 ", xa_lean_nat(dst), " ", xa_lean_int(imm)), acc)

# Translate one x86-64 IR instruction at virtual address `va` into Lean 4 `RawEncCheck` encoding-bounds obligations
# (`setcc r8` / `movzx r32, r8` / `bswap r32` as one-register `.regReg`; `lea` with base+index*2^scale+disp32 as `.sibOp`;
# `vmovapd ymm, ymm` as a two-register `.vexOp`; `mov qword gs:[disp32], imm32` as a base-0 `.memImm32`).
def xa_lean_inst_checks(ins, va, tbl, acc):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0) or al_equal(__xar_case_k, 21) or al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 48) or al_equal(__xar_case_k, 49) or al_equal(__xar_case_k, 50) or al_equal(__xar_case_k, 51) or al_equal(__xar_case_k, 52) or al_equal(__xar_case_k, 53) or al_equal(__xar_case_k, 54) or al_equal(__xar_case_k, 55) or al_equal(__xar_case_k, 68) or al_equal(__xar_case_k, 75) or al_equal(__xar_case_k, 103) or al_equal(__xar_case_k, 104) or al_equal(__xar_case_k, 105) or al_equal(__xar_case_k, 243) or al_equal(__xar_case_k, 244):
        return acc
    elif al_equal(__xar_case_k, 191):
        if ((tail(ins) is None) or
            ((tail(tail(ins)) is None) and
                numberp(nth(1, ins)) and
                (not f64p(nth(1, ins))) and
                (nth(1, ins) >= 0) and
                (nth(1, ins) <= 31))):
            return acc
        else:
            return xa_lean_push_invalid(191, acc)
    elif al_equal(__xar_case_k, 47):
        if (not al_truthy(xa_sb_has_p(nth(1, ins), tbl))):
            return xa_lean_push_invalid(47, acc)
        else:
            return acc
    elif al_equal(__xar_case_k, 1) or al_equal(__xar_case_k, 22) or al_equal(__xar_case_k, 23) or al_equal(__xar_case_k, 24) or al_equal(__xar_case_k, 25) or al_equal(__xar_case_k, 26) or al_equal(__xar_case_k, 27) or al_equal(__xar_case_k, 28) or al_equal(__xar_case_k, 29) or al_equal(__xar_case_k, 30) or al_equal(__xar_case_k, 37) or al_equal(__xar_case_k, 56) or al_equal(__xar_case_k, 69) or al_equal(__xar_case_k, 78) or al_equal(__xar_case_k, 189) or al_equal(__xar_case_k, 139) or al_equal(__xar_case_k, 79) or al_equal(__xar_case_k, 80) or al_equal(__xar_case_k, 82) or al_equal(__xar_case_k, 83) or al_equal(__xar_case_k, 84) or al_equal(__xar_case_k, 85) or al_equal(__xar_case_k, 86) or al_equal(__xar_case_k, 87) or al_equal(__xar_case_k, 88) or al_equal(__xar_case_k, 89) or al_equal(__xar_case_k, 90) or al_equal(__xar_case_k, 91) or al_equal(__xar_case_k, 92) or al_equal(__xar_case_k, 93) or al_equal(__xar_case_k, 94) or al_equal(__xar_case_k, 99) or al_equal(__xar_case_k, 100) or al_equal(__xar_case_k, 101) or al_equal(__xar_case_k, 102) or al_equal(__xar_case_k, 116) or al_equal(__xar_case_k, 117) or al_equal(__xar_case_k, 118) or al_equal(__xar_case_k, 119) or al_equal(__xar_case_k, 132) or al_equal(__xar_case_k, 133) or al_equal(__xar_case_k, 152) or al_equal(__xar_case_k, 153) or al_equal(__xar_case_k, 154) or al_equal(__xar_case_k, 156) or al_equal(__xar_case_k, 158) or al_equal(__xar_case_k, 159) or al_equal(__xar_case_k, 160) or al_equal(__xar_case_k, 163) or al_equal(__xar_case_k, 168) or al_equal(__xar_case_k, 184) or al_equal(__xar_case_k, 185):
        return xa_lean_push_regreg(op, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 2) or al_equal(__xar_case_k, 14) or al_equal(__xar_case_k, 38) or al_equal(__xar_case_k, 81) or al_equal(__xar_case_k, 95) or al_equal(__xar_case_k, 97) or al_equal(__xar_case_k, 106) or al_equal(__xar_case_k, 111) or al_equal(__xar_case_k, 114) or al_equal(__xar_case_k, 121) or al_equal(__xar_case_k, 126) or al_equal(__xar_case_k, 127) or al_equal(__xar_case_k, 134) or al_equal(__xar_case_k, 135) or al_equal(__xar_case_k, 143):
        return xa_lean_push_regmem(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 3) or al_equal(__xar_case_k, 39) or al_equal(__xar_case_k, 72) or al_equal(__xar_case_k, 73) or al_equal(__xar_case_k, 74) or al_equal(__xar_case_k, 96) or al_equal(__xar_case_k, 98) or al_equal(__xar_case_k, 107) or al_equal(__xar_case_k, 115) or al_equal(__xar_case_k, 122) or al_equal(__xar_case_k, 128) or al_equal(__xar_case_k, 136) or al_equal(__xar_case_k, 144) or al_equal(__xar_case_k, 151):
        return xa_lean_push_regmem(op, nth(3, ins), nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 4):
        return xa_lean_push_movimm(nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 142):
        return xa_lean_push_memimm(142, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 5):
        return xa_lean_push_br(5, nth(2, ins), (va + 6), tbl, acc)
    elif al_equal(__xar_case_k, 6):
        return xa_lean_push_br8(6, nth(2, ins), (va + 2), tbl, acc)
    elif al_equal(__xar_case_k, 7):
        return xa_lean_push_br(7, nth(1, ins), (va + 5), tbl, acc)
    elif al_equal(__xar_case_k, 8):
        return xa_lean_push_br8(8, nth(1, ins), (va + 2), tbl, acc)
    elif al_equal(__xar_case_k, 9):
        return xa_lean_push_br(9, nth(1, ins), (va + 5), tbl, acc)
    elif al_equal(__xar_case_k, 10) or al_equal(__xar_case_k, 11) or al_equal(__xar_case_k, 12) or al_equal(__xar_case_k, 13) or al_equal(__xar_case_k, 31) or al_equal(__xar_case_k, 32) or al_equal(__xar_case_k, 33) or al_equal(__xar_case_k, 70):
        return xa_lean_push_aluimm(op, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 15) or al_equal(__xar_case_k, 16):
        a1 = xa_lean_push_regreg(op, nth(1, ins), nth(1, ins), acc)
        return xa_lean_push_br(op, nth(2, ins), (va + 7), tbl, a1)
    elif al_equal(__xar_case_k, 17):
        a1 = xa_lean_push_regreg(17, nth(2, ins), nth(2, ins), acc)
        return xa_lean_push_br(17, nth(1, ins), (va + 7), tbl, a1)
    elif al_equal(__xar_case_k, 18) or al_equal(__xar_case_k, 19) or al_equal(__xar_case_k, 57) or al_equal(__xar_case_k, 58) or al_equal(__xar_case_k, 59) or al_equal(__xar_case_k, 60) or al_equal(__xar_case_k, 61) or al_equal(__xar_case_k, 62) or al_equal(__xar_case_k, 63) or al_equal(__xar_case_k, 64) or al_equal(__xar_case_k, 65) or al_equal(__xar_case_k, 66) or al_equal(__xar_case_k, 238) or al_equal(__xar_case_k, 67) or al_equal(__xar_case_k, 138) or al_equal(__xar_case_k, 207):
        return xa_lean_push_regreg(op, nth(1, ins), nth(1, ins), acc)
    elif al_equal(__xar_case_k, 20):
        return xa_lean_push_aluimm(20, 0, nth(1, ins), acc)
    elif al_equal(__xar_case_k, 34) or al_equal(__xar_case_k, 35) or al_equal(__xar_case_k, 36) or al_equal(__xar_case_k, 137) or al_equal(__xar_case_k, 183):
        return xa_lean_push_shiftimm(op, nth(1, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 40):
        return xa_lean_push_sib(40, nth(1, ins), nth(2, ins), nth(3, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 41):
        return xa_lean_push_sib(41, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 42):
        return xa_lean_push_sib(42, nth(1, ins), nth(2, ins), nth(3, ins), 2, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 120):
        return xa_lean_push_sib(120, nth(1, ins), nth(2, ins), nth(3, ins), 2, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 43):
        return xa_lean_push_sib(43, nth(3, ins), nth(1, ins), nth(2, ins), 2, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 44):
        return xa_lean_push_sib(44, nth(1, ins), nth(2, ins), nth(3, ins), 3, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 45):
        return xa_lean_push_sib(45, nth(3, ins), nth(1, ins), nth(2, ins), 3, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 187):
        return xa_lean_push_sib(187, nth(1, ins), nth(2, ins), nth(3, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 188):
        return xa_lean_push_sib(188, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
    elif al_equal(__xar_case_k, 196) or al_equal(__xar_case_k, 197):
        return xa_lean_push_sib(op, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
    elif al_equal(__xar_case_k, 210) or al_equal(__xar_case_k, 211):
        if (not (numberp(nth(6, ins)) and (not f64p(nth(6, ins))) and (nth(6, ins) >= 0) and (nth(6, ins) <= 3))):
            return xa_lean_push_invalid(op, acc)
        elif al_num_eq(op, 210):
            return xa_lean_push_sib(210, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
        else:
            return xa_lean_push_sib(211, nth(3, ins), nth(1, ins), nth(2, ins), nth(5, ins), nth(4, ins), acc)
    elif al_equal(__xar_case_k, 190):
        if al_truthy(xa_be_x64_rmw_alu_p(nth(5, ins))):
            return xa_lean_push_sib(190, nth(3, ins), nth(1, ins), nth(2, ins), 0, nth(4, ins), acc)
        else:
            return xa_lean_push_invalid(190, acc)
    elif al_equal(__xar_case_k, 71):
        return xa_lean_push_aluimm(71, nth(2, ins), nth(1, ins), acc)
    elif al_equal(__xar_case_k, 76) or al_equal(__xar_case_k, 145):
        return xa_lean_push_regreg(op, nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 148):
        return xa_lean_push_sib(148, nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins), acc)
    elif al_equal(__xar_case_k, 77):
        a1 = xa_lean_push_regreg(77, nth(1, ins), nth(2, ins), acc)
        return xa_lean_push_aluimm(77, nth(1, ins), nth(3, ins), a1)
    elif al_equal(__xar_case_k, 108) or al_equal(__xar_case_k, 109) or al_equal(__xar_case_k, 110) or al_equal(__xar_case_k, 113) or al_equal(__xar_case_k, 123) or al_equal(__xar_case_k, 124) or al_equal(__xar_case_k, 125) or al_equal(__xar_case_k, 129) or al_equal(__xar_case_k, 130) or al_equal(__xar_case_k, 131) or al_equal(__xar_case_k, 161) or al_equal(__xar_case_k, 162) or al_equal(__xar_case_k, 212) or al_equal(__xar_case_k, 213):
        return xa_lean_push_vex(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 112) or al_equal(__xar_case_k, 155) or al_equal(__xar_case_k, 157) or al_equal(__xar_case_k, 262):
        return xa_lean_push_veximm(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
    elif al_equal(__xar_case_k, 164) or al_equal(__xar_case_k, 214):
        return xa_lean_push_vex(op, nth(1, ins), nth(2, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 140):
        return xa_lean_push_regreg(140, nth(2, ins), nth(2, ins), acc)
    elif al_equal(__xar_case_k, 141):
        return xa_lean_push_regreg(141, nth(1, ins), nth(1, ins), acc)
    elif al_equal(__xar_case_k, 150):
        return xa_lean_push_memimm(150, 0, nth(1, ins), nth(2, ins), acc)
    else:
        return xa_lean_push_invalid(op, acc)

# Walk relaxed IR instructions tracking byte offsets to accumulate Lean 4 `RawEncCheck` items.
def xa_lean_collect_ir_raw(insts, pos, vbase, tbl, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        sz = xa_inst_size(ins, pos)
        va = al_wrap((vbase + pos))
        nacc = xa_lean_inst_checks(ins, va, tbl, acc)
        return xa_lean_collect_ir_raw(tail(insts), al_wrap((pos + sz)), vbase, tbl, nacc)

# Collect Lean 4 `RawEncCheck` items for VEX/SIMD, SHA-NI, SIB, and extended runtime instructions emitted by the shared runtime.
def xa_lean_collect_rt_vex_loop(insts, pos, vbase, tbl, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        sz = xa_inst_size(ins, pos)
        op = head(ins)
        if (((op >= 106) and (op <= 135)) or
            al_num_eq(op, 142) or
            ((op >= 151) and (op <= 163)) or
            ((op >= 40) and (op <= 45)) or
            al_num_eq(op, 187) or
            al_num_eq(op, 188) or
            al_num_eq(op, 190) or
            al_num_eq(op, 196) or
            al_num_eq(op, 197) or
            al_num_eq(op, 210) or
            al_num_eq(op, 211)):
            va = al_wrap((vbase + pos))
            nacc = xa_lean_inst_checks(ins, va, tbl, acc)
            return xa_lean_collect_rt_vex_loop(tail(insts), al_wrap((pos + sz)), vbase, tbl, nacc)
        else:
            return xa_lean_collect_rt_vex_loop(tail(insts), al_wrap((pos + sz)), vbase, tbl, acc)

# Format a non-empty list of Lean 4 check terms as an indented `[ ... ]` list literal.
def xa_lean_fmt_items_loop(items, first, acc):
    if (items is None):
        return xa_join_rev(cons("  ]\n", acc))
    else:
        pfx = ("  [ " if al_truthy(first) else "  , ")
        return xa_lean_fmt_items_loop(tail(items), None, cons(xa_cat3(pfx, head(items), "\n"), acc))

# Format a list of Lean 4 `RawEncCheck` terms (or `[]` when empty).
def xa_lean_fmt_checks(items):
    if (items is None):
        return "  []\n"
    else:
        return xa_lean_fmt_items_loop(items, True, None)

# Wrap collected `RawEncCheck` items into a complete Lean 4 file proving `verifyRawIRStream` and `allRawEncBoundsOK`.
def xa_lean_format_live_ir(items):
    hdr = "import alien_compiler_proofs\nopen AlienCompilerProofs\n\nnamespace AlienLiveIR\n\nset_option maxRecDepth 65536\nset_option maxHeartbeats 4000000\n\ndef liveIRChecks : List RawEncCheck :=\n"
    body = xa_lean_fmt_checks(items)
    ftr = "\ntheorem live_ir_encoding_valid :\n    verifyRawIRStream liveIRChecks = true /\\\n    allRawEncBoundsOK liveIRChecks := by\n  have h : verifyRawIRStream liveIRChecks = true := by decide\n  exact And.intro h (verifyRawIRStream_sound liveIRChecks h)\n\n#print axioms live_ir_encoding_valid\n\nend AlienLiveIR\n"
    return xa_cat3(hdr, body, ftr)

# Escape backslashes, quotes, and control characters when serializing IR string operands to S-expressions.
def xa_ir_sexp_esc_loop(s, i, start, n, acc):
    if (i >= n):
        if (acc is None):
            return xa_cat3("\"", s, "\"")
        else:
            tail_2 = (cons(al_sub(s, start, n), acc) if (start < n) else acc)
            return xa_join_rev(cons("\"", tail_2))
    else:
        c = al_at(s, i)
        esc = (lambda __xar_k: ("\\\\" if al_equal(__xar_k, 92) else ("\\\"" if al_equal(__xar_k, 34) else ("\\n" if al_equal(__xar_k, 10) else ("\\r" if al_equal(__xar_k, 13) else ("\\t" if al_equal(__xar_k, 9) else None))))))(c)
        if (esc is None):
            return xa_ir_sexp_esc_loop(s, al_wrap((i + 1)), start, n, acc)
        else:
            a1 = (cons("\"", acc) if (acc is None) else acc)
            a2 = (cons(al_sub(s, start, i), a1) if (start < i) else a1)
            return xa_ir_sexp_esc_loop(s, al_wrap((i + 1)), al_wrap((i + 1)), n, cons(esc, a2))

# Serialize a string as a double-quoted escaped S-expression literal.
def xa_ir_sexp_esc(s):
    return xa_ir_sexp_esc_loop(s, 0, 0, al_len(s), None)

# Format a single IR instruction argument (number, string, bool, or symbol) as S-expression text.
def xa_ir_sexp_arg(v):
    if numberp(v):
        return str(v)
    elif stringp(v):
        return xa_ir_sexp_esc(v)
    elif (v is None):
        return "nil"
    elif al_eq(v, True):
        return "t"
    elif symbolp(v):
        return str(v)
    else:
        return xa_ir_sexp_esc(str(v))

# Format remaining operands of an instruction with 4+ arguments into an S-expression line.
def xa_ir_sexp_args_loop(args, acc):
    if (args is None):
        return xa_join_rev(cons(")\n", acc))
    else:
        return xa_ir_sexp_args_loop(tail(args), cons(xa_ir_sexp_arg(head(args)), cons(" ", acc)))

# Format one IR instruction tuple as a single-line S-expression (summarizing opcode 48 ASCII blobs by byte length).
def xa_ir_sexp_inst(ins):
    op = head(ins)
    if al_num_eq(op, 48):
        arg = nth(1, ins)
        n = (al_len(arg) if stringp(arg) else (arg if numberp(arg) else 0))
        return xa_cat3("(48 ", str(n), ")\n")
    else:
        args = tail(ins)
        if (args is None):
            return xa_cat3("(", str(op), ")\n")
        else:
            a0 = xa_ir_sexp_arg(head(args))
            r1 = tail(args)
            if (r1 is None):
                return xa_cat5("(", str(op), " ", a0, ")\n")
            else:
                a1 = xa_ir_sexp_arg(head(r1))
                r2 = tail(r1)
                if (r2 is None):
                    return xa_cat4(xa_cat4("(", str(op), " ", a0), " ", a1, ")\n")
                else:
                    a2 = xa_ir_sexp_arg(head(r2))
                    r3 = tail(r2)
                    if (r3 is None):
                        return xa_cat4(xa_cat4("(", str(op), " ", a0), xa_cat3(" ", a1, " "), a2, ")\n")
                    else:
                        return xa_ir_sexp_args_loop(args, cons(str(op), cons("(", None)))

# Serialize a list of IR instructions into an S-expression list body.
def xa_ir_sexp_list_loop(insts, acc):
    if (insts is None):
        return xa_join_rev(cons(")", acc))
    else:
        return xa_ir_sexp_list_loop(tail(insts), cons(xa_ir_sexp_inst(head(insts)), acc))

# Serialize an IR instruction sequence as a parenthesized S-expression list.
def xa_ir_sexp_list(insts):
    if (insts is None):
        return "()"
    else:
        return xa_ir_sexp_list_loop(insts, cons("(\n", None))

# Assemble a raw code-IR instruction list directly into a minimal packed ELF64 binary (used by encoder/oracle tests).
def xa_assemble_raw_ir_elf(codeinsts):
    return xa_emit_elf_packed(codeinsts, None, 0)

# Emit GNU assembler (`.s`) text for a raw code-IR instruction list to `out-path`.
# !caps: !fs-rw
def xa_emit_raw_ir_gas_to(codeinsts, out_path):
    txt = xa_emit_gas(codeinsts, None, 0)
    _ = write_file(out_path, txt)
    return "OK"

# Return the byte length represented by one encoded assembler chunk (string, negative zero-fill, or packed word).
def xa_enc_chunk_len(ch):
    if stringp(ch):
        return al_len(ch)
    elif (ch < 0):
        return (0 - ch)
    else:
        return (ch >> 56)

# Sum the encoded byte lengths of all chunks produced for a single IR instruction.
def xa_enc_chunks_len(chs, acc):
    if (chs is None):
        return acc
    else:
        return xa_enc_chunks_len(tail(chs), (acc + xa_enc_chunk_len(head(chs))))

# Verify every instruction's `xa-inst-size` prediction matches its actual `xa-enc-inst-raw` byte length and final `codeend`.
def xa_check_enc_sizes_loop(insts, pos, codeend, tbl, idx):
    if (insts is None):
        if (not al_equal(pos, codeend)):
            raise RuntimeError(xa_cat4("enc-size total mismatch: pos=", str(pos), " codeend=", str(codeend)))
        else:
            return ("OK:" + str(idx))
    else:
        ins = head(insts)
        sz = xa_inst_size(ins, pos)
        va = (4194304 + pos)
        chs = xa_enc_inst_raw(ins, va, tbl, None)
        actual = xa_enc_chunks_len(chs, 0)
        if (not al_equal(actual, sz)):
            raise RuntimeError(xa_cat5(
    xa_cat4("enc-size mismatch at idx=", str(idx), " op=", str(head(ins))),
    " expected=",
    str(sz),
    " actual=",
    str(actual)
))
        else:
            return xa_check_enc_sizes_loop(tail(insts), (pos + sz), codeend, tbl, (idx + 1))

# Self-check that relaxation size predictions match exact emitted machine-code sizes for an IR sequence.
def xa_check_enc_sizes(codeinsts):
    ninsts = xa_norm_insts(codeinsts)
    codeoff = xa_elf_code_off()
    rel = xa_relax_code_chunk(ninsts, codeoff, 4194304, None)
    codeend = head(rel)
    tbl1 = nth(1, rel)
    rcode = nth(2, rel)
    return xa_check_enc_sizes_loop(rcode, codeoff, codeend, tbl1, 0)

# Hex texts of the x86-64 encodings of code-IR instructions `insts` laid out from address 0 (label alist `lbls`), one
# per instruction: the encoder side of the linker length-decoder tiling self-test (tests/compiler/w13c_abi_entry_test).
def xa_ir_enc_tile_hex(insts, lbls):
    return xa_ir_enc_tile_loop(insts, 0, lbls, None)

# Encoding loop of xa-ir-enc-tile-hex at address `pos`.
def xa_ir_enc_tile_loop(insts, pos, lbls, acc):
    if (insts is None):
        return reverse(acc)
    else:
        chs = reverse(xa_enc_inst_raw(head(insts), pos, lbls, None))
        return xa_ir_enc_tile_loop(tail(insts), al_wrap((pos + xa_enc_chunks_len(chs, 0))), lbls, cons(xa_chunks_to_hex_safe(chs), acc))

# SHA-256 round constants.
def xa_xif_sha_k():
    return [
        1116352408,
        1899447441,
        3049323471,
        3921009573,
        961987163,
        1508970993,
        2453635748,
        2870763221,
        3624381080,
        310598401,
        607225278,
        1426881987,
        1925078388,
        2162078206,
        2614888103,
        3248222580,
        3835390401,
        4022224774,
        264347078,
        604807628,
        770255983,
        1249150122,
        1555081692,
        1996064986,
        2554220882,
        2821834349,
        2952996808,
        3210313671,
        3336571891,
        3584528711,
        113926993,
        338241895,
        666307205,
        773529912,
        1294757372,
        1396182291,
        1695183700,
        1986661051,
        2177026350,
        2456956037,
        2730485921,
        2820302411,
        3259730800,
        3345764771,
        3516065817,
        3600352804,
        4094571909,
        275423344,
        430227734,
        506948616,
        659060556,
        883997877,
        958139571,
        1322822218,
        1537002063,
        1747873779,
        1955562222,
        2024104815,
        2227730452,
        2361852424,
        2428436474,
        2756734187,
        3204031479,
        3329325298
    ]

# 32-bit right rotation of `x` by `n`.
def xa_xif_rotr(x, n):
    return ((x >> (n & 63)) | al_wrap(((x & al_wrap((al_wrap((1 << (n & 63))) - 1))) << (al_wrap((32 - n)) & 63))))

# Message bytes of string `s` (positions `i..`) consed in reverse onto `acc`.
def xa_xif_sha_bytes(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        return xa_xif_sha_bytes(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))

# `k` zero bytes consed onto `acc`.
def xa_xif_sha_zeros(k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_xif_sha_zeros(al_wrap((k - 1)), cons(0, acc))

# Big-endian bytes of the 64-bit bit length `bits`, the last `k` of them consed onto `acc` (low byte first).
def xa_xif_sha_len(bits, k, acc):
    if (k <= 0):
        return acc
    else:
        return xa_xif_sha_len((bits >> 8), al_wrap((k - 1)), cons((bits & 255), acc))

# Padded message of `s` as a byte vector (a multiple of 64 bytes).
def xa_xif_sha_pad(s):
    n = al_len(s)
    r0 = cons(128, xa_xif_sha_bytes(s, 0, n, None))
    z = (al_wrap((56 - (al_wrap((n + 1)) % 64))) & 63)
    r1 = xa_xif_sha_zeros(z, r0)
    return xa_air_list_to_vec(xa_rev_prepend(r1, xa_xif_sha_len(al_wrap((n * 8)), 8, None)))

# Message schedule word `t` of the block at byte offset `off`, from the reversed list `ws` of words `0..t-1`.
def xa_xif_sha_w(m, off, t, ws):
    if (t < 16):
        return (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((4 * t))))) << 24)) | (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4 * t)) + 1))))) << 16)) | (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4 * t)) + 2))))) << 8)) | al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4 * t)) + 3))))))))
    else:
        w2 = nth(1, ws)
        w7 = nth(6, ws)
        w15 = nth(14, ws)
        w16 = nth(15, ws)
        s0 = (xa_xif_rotr(w15, 7) ^ (xa_xif_rotr(w15, 18) ^ (w15 >> 3)))
        s1 = (xa_xif_rotr(w2, 17) ^ (xa_xif_rotr(w2, 19) ^ (w2 >> 10)))
        return (al_wrap((al_wrap((w16 + s0)) + al_wrap((w7 + s1)))) & 4294967295)

# The 64 schedule words of the block at `off`, in reverse order.
def xa_xif_sha_sched(m, off, t, ws):
    if (t >= 64):
        return ws
    else:
        return xa_xif_sha_sched(m, off, al_wrap((t + 1)), cons(xa_xif_sha_w(m, off, t, ws), ws))

# Compression rounds `t..63` over the working state `st` (`(a b c d e f g h)`) with schedule vector `w`.
def xa_xif_sha_rounds(st, w, t, k):
    if (t >= 64):
        return st
    else:
        a = nth(0, st)
        b = nth(1, st)
        c = nth(2, st)
        d = nth(3, st)
        e = nth(4, st)
        f = nth(5, st)
        g = nth(6, st)
        h = nth(7, st)
        s1 = (xa_xif_rotr(e, 6) ^ (xa_xif_rotr(e, 11) ^ xa_xif_rotr(e, 25)))
        ch = ((e & f) ^ ((e ^ 4294967295) & g))
        t1 = (al_wrap((al_wrap((h + s1)) + al_wrap((ch + al_wrap((al_vec_ref(k, t) + al_vec_ref(w, t))))))) & 4294967295)
        s0 = (xa_xif_rotr(a, 2) ^ (xa_xif_rotr(a, 13) ^ xa_xif_rotr(a, 22)))
        mj = ((a & b) ^ ((a & c) ^ (b & c)))
        t2 = (al_wrap((s0 + mj)) & 4294967295)
        return xa_xif_sha_rounds([(al_wrap((t1 + t2)) & 4294967295), a, b, c, (al_wrap((d + t1)) & 4294967295), e, f, g], w, al_wrap((t + 1)), k)

# Pairwise 32-bit sums of state lists `xs` and `ys`.
def xa_xif_sha_add(xs, ys, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_xif_sha_add(tail(xs), tail(ys), cons((al_wrap((head(xs) + head(ys))) & 4294967295), acc))

# Hash state after the blocks of padded message `m` from byte offset `off`.
def xa_xif_sha_blocks(m, off, hs, k):
    if (off >= al_len(m)):
        return hs
    else:
        w = xa_air_list_to_vec(reverse(xa_xif_sha_sched(m, off, 0, None)))
        return xa_xif_sha_blocks(m, al_wrap((off + 64)), xa_xif_sha_add(hs, xa_xif_sha_rounds(hs, w, 0, k), None), k)

# Eight lowercase hex digits of the 32-bit word `x`, consed onto `acc` for xa-join-rev.
def xa_xif_sha_hex8(x, i, acc):
    if (i < 0):
        return acc
    else:
        return xa_xif_sha_hex8(x, al_wrap((i - 1)), cons(
            al_sub("0123456789abcdef", ((x >> (al_wrap((4 * i)) & 63)) & 15), al_wrap((((x >> (al_wrap((4 * i)) & 63)) & 15) + 1))),
            acc
        ))

# Lowercase hex SHA-256 digest of the byte string `s`.
def xa_xif_sha256_hex(s):
    hs = xa_xif_sha_blocks(xa_xif_sha_pad(s), 0, [1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225], xa_xif_sha_k())
    return xa_join_rev(xa_xif_sha_hex_loop(hs, None))

# Hex digits of every state word of `hs`, consed in order for xa-join-rev.
def xa_xif_sha_hex_loop(hs, acc):
    if (hs is None):
        return acc
    else:
        return xa_xif_sha_hex_loop(tail(hs), xa_xif_sha_hex8(head(hs), 7, acc))

# True for one record field `(key ...)` whose key is `k`.
def xa_xif_abi_field_p(f, k):
    return (pairp(f) and (symbolp(head(f)) and al_equal(string_downcase(str(head(f))), k)))

# Field `(k ...)` of `abi-entry` record `m`, else nil.
def xa_xif_abi_field(m, k):
    if (not pairp(m)):
        return None
    elif al_truthy(xa_xif_abi_field_p(head(m), k)):
        return head(m)
    else:
        return xa_xif_abi_field(tail(m), k)

# True for an `(abi-entry ...)` record form.
def xa_xif_abi_entry_p(m):
    return (pairp(m) and (symbolp(head(m)) and al_equal(string_downcase(str(head(m))), "abi-entry")))

# Record fields of `m` (after the head and the two names) without the `obj` field.
def xa_xif_abi_no_obj(fs, acc):
    if (fs is None):
        return reverse(acc)
    elif al_truthy(xa_xif_abi_field_p(head(fs), "obj")):
        return xa_xif_abi_no_obj(tail(fs), acc)
    else:
        return xa_xif_abi_no_obj(tail(fs), cons(head(fs), acc))

# `<h16>` of `abi-entry` record `m`: the first 16 hex digits of the SHA-256 of its canonical text without the
# worker symbol and the `obj` field.
def xa_xif_abi_entry_h16(m):
    return al_sub((xa_xif_sha256_hex(xa_std_format_sexp(cons(sym("abi-entry"), cons(nth(1, m), xa_xif_abi_no_obj(tail(tail(tail(m))), None)))))), 0, 16)

# Hidden global alias `__air_w_<h16>_<name>` of `abi-entry` record `m`.
def xa_xif_abi_entry_wsym(m):
    return ("__air_w_" + (xa_xif_abi_entry_h16(m) + ("_" + nth(1, m))))

# Record of a finalized worker of `name` in provider module `prov`: its kind, ordered parameter and result reps,
# dropped guards `(I FACT)`, the importer-visible target triple and semantic options, and the provider object hash.
def xa_xif_abi_entry_mk(name, prov, kind, params, rets, dropped, target, opts, obj):
    m0 = [
        sym("abi-entry"),
        name,
        "",
        [sym("abi"), 1],
        [sym("provider"), prov],
        [sym("target"), target],
        [sym("opts"), opts],
        [sym("obj"), obj],
        [sym("worker-kind"), string_to_symbol(kind)],
        cons(sym("params"), params),
        cons(sym("rets"), rets),
        cons(sym("dropped-guards"), dropped)
    ]
    return cons(sym("abi-entry"), cons(name, cons(xa_xif_abi_entry_wsym(m0), tail(tail(tail(m0))))))

# XIF1 metadata line of record `m`.
def xa_xif_abi_entry_line(m):
    return ("M " + (xa_xif_esc_line(xa_std_format_sexp(m)) + "\n"))

# True when every element of `xs` is a rep symbol (`val`, `i64`, `f64`).
def xa_xif_abi_reps_p(xs):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (symbolp(head(xs)) and
        al_truthy((lambda r: (al_equal(r, "val") or (al_equal(r, "i64") or al_equal(r, "f64"))))(str(head(xs))))):
        return xa_xif_abi_reps_p(tail(xs))
    else:
        return None

# True when every element of `xs` is a dropped guard `(I FACT)` with a non-negative index.
def xa_xif_abi_guards_p(xs):
    if (xs is None):
        return True
    elif (not pairp(xs)):
        return None
    elif (pairp(head(xs)) and
        numberp(head(head(xs))) and
        (head(head(xs)) >= 0) and
        pairp(tail(head(xs)))):
        return xa_xif_abi_guards_p(tail(xs))
    else:
        return None

# Count `(ngpr . nfp)` representations in rep list `rs`.
def xa_xif_abi_cnt_reps(rs, ng, nf):
    if (rs is None):
        return cons(ng, nf)
    elif al_equal(str(head(rs)), "f64"):
        return xa_xif_abi_cnt_reps(tail(rs), ng, al_wrap((nf + 1)))
    else:
        return xa_xif_abi_cnt_reps(tail(rs), al_wrap((ng + 1)), nf)

# True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
def xa_xif_abi_worker_kind_ok_p(k, tgt, ps, rs):
    nrs = xa_list_len(rs)
    nps = xa_list_len(ps)
    rc = xa_xif_abi_cnt_reps(rs, 0, 0)
    ng = head(rc)
    nf = tail(rc)
    win64 = (al_bool((string_find(tgt, "windows", 0) >= 0)) or al_equal(tgt, "win64"))
    x64 = (
        win64
        if al_truthy(win64)
        else (al_bool((string_find(tgt, "x86_64", 0) >= 0)) or al_bool((string_find(tgt, "x86-64", 0) >= 0)))
    )
    mv_ok = (
        al_bool((nrs >= 2)) and
        (
            al_bool((nrs <= 8)) and
            (
                (al_bool((not al_truthy(x64))) or al_bool((ng <= 4))) and
                (al_bool((not al_truthy(win64))) or al_bool((nf <= 6)))
            )
        )
    )
    v2_ok = (
        al_bool((not al_truthy(win64))) and
        (al_bool((nps <= 32)) and al_bool((tail(xa_xif_abi_cnt_reps(ps, 0, 0)) > 0)))
    )
    if (al_equal(k, "raw-f64") or al_equal(k, "raw-f64+unchecked")):
        return (
            al_bool(al_num_eq(nrs, 1)) and
            (al_bool((tail(xa_xif_abi_cnt_reps(ps, 0, 0)) > 0)) or al_bool((nf > 0)))
        )
    elif al_equal(k, "unchecked"):
        return al_bool(al_num_eq(nrs, 1))
    elif (al_equal(k, "raw-f64-v2") or al_equal(k, "raw-f64-v2+unchecked")):
        return (v2_ok if al_num_eq(nrs, 1) else None)
    elif (al_equal(k, "raw-mv") or al_equal(k, "raw-mv+unchecked")):
        return mv_ok
    elif (al_equal(k, "raw-f64-v2+raw-mv") or al_equal(k, "raw-f64-v2+raw-mv+unchecked")):
        return (v2_ok if al_truthy(mv_ok) else None)
    else:
        return None

# True for a well-formed, current `abi-entry` record: ABI version 1, string names, a provider module, a 64-digit
# `obj`, a known worker kind with target-consistent reps, dropped guards, and a worker symbol equal to the recomputed alias.
def xa_xif_abi_entry_valid_p(m):
    ab = xa_xif_abi_field(m, "abi")
    pv = xa_xif_abi_field(m, "provider")
    tg = xa_xif_abi_field(m, "target")
    op = xa_xif_abi_field(m, "opts")
    ob = xa_xif_abi_field(m, "obj")
    wk = xa_xif_abi_field(m, "worker-kind")
    ps = xa_xif_abi_field(m, "params")
    rs = xa_xif_abi_field(m, "rets")
    dg = xa_xif_abi_field(m, "dropped-guards")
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
                                                                                                    (
                                                                                                        (
                                                                                                            (
                                                                                                                al_equal(nth(2, m), xa_xif_abi_entry_wsym(m))
                                                                                                                if al_truthy(xa_xif_abi_worker_kind_ok_p(str(nth(1, wk)), nth(1, tg), tail(ps), tail(rs)))
                                                                                                                else None
                                                                                                            )
                                                                                                            if symbolp(nth(1, wk))
                                                                                                            else None
                                                                                                        )
                                                                                                        if (tail(tail(wk)) is None)
                                                                                                        else None
                                                                                                    )
                                                                                                    if pairp(tail(wk))
                                                                                                    else None
                                                                                                )
                                                                                                if pairp(wk)
                                                                                                else None
                                                                                            )
                                                                                            if al_truthy(xa_xif_abi_guards_p(tail(dg)))
                                                                                            else None
                                                                                        )
                                                                                        if pairp(dg)
                                                                                        else None
                                                                                    )
                                                                                    if al_truthy(xa_xif_abi_reps_p(tail(rs)))
                                                                                    else None
                                                                                )
                                                                                if pairp(rs)
                                                                                else None
                                                                            )
                                                                            if al_truthy(xa_xif_abi_reps_p(tail(ps)))
                                                                            else None
                                                                        )
                                                                        if pairp(ps)
                                                                        else None
                                                                    )
                                                                    if al_num_eq(al_len(nth(1, ob)), 64)
                                                                    else None
                                                                )
                                                                if stringp(nth(1, ob))
                                                                else None
                                                            )
                                                            if pairp(ob)
                                                            else None
                                                        )
                                                        if stringp(nth(1, op))
                                                        else None
                                                    )
                                                    if pairp(op)
                                                    else None
                                                )
                                                if stringp(nth(1, tg))
                                                else None
                                            )
                                            if pairp(tg)
                                            else None
                                        )
                                        if (al_len(nth(1, pv)) > 0)
                                        else None
                                    )
                                    if stringp(nth(1, pv))
                                    else None
                                )
                                if pairp(pv)
                                else None
                            )
                            if al_equal(nth(1, ab), 1)
                            else None
                        )
                        if pairp(ab)
                        else None
                    )
                    if stringp(nth(2, m))
                    else None
                )
                if stringp(nth(1, m))
                else None
            )
            if al_truthy(xa_proper_list_p(m))
            else None
        )
        if al_truthy(xa_xif_abi_entry_p(m))
        else None
    )

# True for an interface item `(xif-meta (abi-entry ...))`.
def xa_xif_abi_item_p(it):
    return (
        (xa_xif_abi_entry_p(nth(1, it)) if pairp(tail(it)) else None)
        if al_truthy(xa_xif_item_kind_p(it, "xif-meta"))
        else None
    )

# Items `items` without every stale `abi-entry` record (malformed, another ABI version, or a worker symbol that no
# longer matches the record), consed in order onto `acc`.
def xa_xif_abi_entry_stale_loop(items, acc):
    if (items is None):
        return reverse(acc)
    elif (al_truthy(xa_xif_abi_item_p(head(items))) and
        (not al_truthy(xa_xif_abi_entry_valid_p(nth(1, head(items)))))):
        return xa_xif_abi_entry_stale_loop(tail(items), acc)
    else:
        return xa_xif_abi_entry_stale_loop(tail(items), cons(head(items), acc))

# Interface items of an XAO unit without its stale XIF1 `abi-entry` records, so a rebuilt importer never depends on a
# stale record and calls the checked entry; items without any record come back unchanged (`eq`).
def xa_xif_abi_entry_stale_items(items):
    if al_truthy(xa_xif_abi_any_p(items)):
        return xa_xif_abi_entry_stale_loop(items, None)
    else:
        return items

# True when some item of `items` is an `abi-entry` record.
def xa_xif_abi_any_p(items):
    if (items is None):
        return None
    elif al_truthy(xa_xif_abi_item_p(head(items))):
        return True
    else:
        return xa_xif_abi_any_p(tail(items))

# XIF1 `abi-entry` self-test: SHA-256 known answers (empty, `abc`, the 56-byte two-block vector, 64 `a`s), a built
# record validates and its alias carries the recomputed `<h16>` (independent of `obj`, dependent on the provider), tampered or foreign-version records are invalid,
# and the stale filter drops exactly the invalid records. Returns the failing labels (nil when all pass).
def xa_xif_abi_entry_selftest():
    obj = "0000000000000000000000000000000000000000000000000000000000000000"
    r = xa_xif_abi_entry_mk("rows", "m1", "unchecked", [sym("val"), sym("val"), sym("val")], [sym("val")], [[0, [sym("len-lin"), 1, [1, 1]]]], "x86_64-linux", "o2", obj)
    r2 = xa_xif_abi_entry_mk("rows", "m2", "unchecked", [sym("val"), sym("val"), sym("val")], [sym("val")], [[0, [sym("len-lin"), 1, [1, 1]]]], "x86_64-linux", "o2", obj)
    bad_name = cons(sym("abi-entry"), cons("other", tail(tail(r))))
    bad_abi = xa_xif_abi_st_set(r, "abi", [sym("abi"), 2])
    bad_w64_v2 = xa_xif_abi_entry_mk("k", "m1", "raw-f64-v2", [sym("f64"), sym("f64")], [sym("f64")], None, "x86_64-pc-windows-msvc", "o2", obj)
    bad_x64_mv = xa_xif_abi_entry_mk("k", "m1", "raw-mv", [sym("i64")], [sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")], None, "x86_64-linux", "o2", obj)
    bad_w64_mvf = xa_xif_abi_entry_mk("k", "m1", "raw-mv", [sym("f64")], [sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64")], None, "x86_64-pc-windows-msvc", "o2", obj)
    wk_str0 = xa_xif_abi_st_set(r, "worker-kind", [sym("worker-kind"), "unchecked"])
    wk_str = cons(
        sym("abi-entry"),
        cons("rows", cons(xa_xif_abi_entry_wsym(wk_str0), tail(tail(tail(wk_str0)))))
    )
    wk_ext0 = xa_xif_abi_st_set(r, "worker-kind", [sym("worker-kind"), sym("unchecked"), sym("extra")])
    wk_ext = cons(
        sym("abi-entry"),
        cons("rows", cons(xa_xif_abi_entry_wsym(wk_ext0), tail(tail(tail(wk_ext0)))))
    )
    items = [
        [sym("xif-meta"), r],
        [sym("xif-sig"), "f", 1, None],
        [sym("xif-meta"), bad_name],
        [sym("xif-meta"), bad_abi]
    ]
    cs = [
        cons(
            "sha-empty",
            al_equal(xa_xif_sha256_hex(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")
        ),
        cons(
            "sha-abc",
            al_equal(xa_xif_sha256_hex("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")
        ),
        cons(
            "sha-2blk",
            al_equal(xa_xif_sha256_hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"), "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1")
        ),
        cons(
            "sha-64a",
            al_equal(xa_xif_sha256_hex("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"), "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb")
        ),
        cons("valid", xa_xif_abi_entry_valid_p(r)),
        cons("alias", al_equal(nth(2, r), ("__air_w_" + (xa_xif_abi_entry_h16(r) + "_rows")))),
        cons(
            "obj-free-h16",
            al_equal(xa_xif_abi_entry_h16(r), xa_xif_abi_entry_h16(xa_xif_abi_st_set(r, "obj", [sym("obj"), "1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f"])))
        ),
        cons(
            "provider-h16",
            (
                al_bool((not al_equal(nth(2, r), nth(2, r2))))
                if al_truthy(xa_xif_abi_entry_valid_p(r2))
                else None
            )
        ),
        cons(
            "no-provider",
            al_bool((not al_truthy(xa_xif_abi_entry_valid_p(xa_xif_abi_st_set(r, "provider", [sym("provider"), ""])))))
        ),
        cons("tampered", al_bool((not al_truthy(xa_xif_abi_entry_valid_p(bad_name))))),
        cons("version", al_bool((not al_truthy(xa_xif_abi_entry_valid_p(bad_abi))))),
        cons("win64-v2", al_bool((not al_truthy(xa_xif_abi_entry_valid_p(bad_w64_v2))))),
        cons("x64-mv5g", al_bool((not al_truthy(xa_xif_abi_entry_valid_p(bad_x64_mv))))),
        cons("win64-mv7f", al_bool((not al_truthy(xa_xif_abi_entry_valid_p(bad_w64_mvf))))),
        cons("wk-str", al_bool((not al_truthy(xa_xif_abi_entry_valid_p(wk_str))))),
        cons("wk-extra", al_bool((not al_truthy(xa_xif_abi_entry_valid_p(wk_ext))))),
        cons("stale", al_equal(xa_xif_abi_entry_stale_items(items), [head(items), nth(1, items)])),
        cons(
            "no-records-eq",
            (lambda xs: al_eq(xa_xif_abi_entry_stale_items(xs), xs))([[sym("xif-sig"), "f", 1, None]])
        )
    ]
    return xa_xif_abi_st_fails(cs, None)

# Record `m` with its field `k` replaced by `f`.
def xa_xif_abi_st_set(m, k, f):
    return cons(
        head(m),
        cons(nth(1, m), cons(nth(2, m), xa_xif_abi_st_set_loop(tail(tail(tail(m))), k, f, None)))
    )

# Field replacement loop of xa-xif-abi-st-set.
def xa_xif_abi_st_set_loop(fs, k, f, acc):
    if (fs is None):
        return reverse(acc)
    elif al_truthy(xa_xif_abi_field_p(head(fs), k)):
        return xa_xif_abi_st_set_loop(tail(fs), k, f, cons(f, acc))
    else:
        return xa_xif_abi_st_set_loop(tail(fs), k, f, cons(head(fs), acc))

# Labels of the failing `(label . ok)` cases of `cs`.
def xa_xif_abi_st_fails(cs, acc):
    if (cs is None):
        return reverse(acc)
    elif al_truthy(tail(head(cs))):
        return xa_xif_abi_st_fails(tail(cs), acc)
    else:
        return xa_xif_abi_st_fails(tail(cs), cons(head(head(cs)), acc))

# Parse a non-negative decimal integer string into a fixnum (defaults to 0 on empty/non-digit input).
def xa_xao_parse_uid_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if ((c >= 48) and (c <= 57)):
            return xa_xao_parse_uid_loop(s, al_wrap((i + 1)), n, ((acc * 10) + (c - 48)))
        else:
            return 0

# Convert a unit-index string argument into its non-negative integer unit id.
def xa_xao_parse_uid(s):
    if (stringp(s) and (al_len(s) > 0)):
        return xa_xao_parse_uid_loop(s, 0, al_len(s), 0)
    else:
        return 0

# Tail-recursively walk a worklist of form lists to test whether any `(import ...)` declaration appears.
def xa_xao_unit_has_import_stk(stk):
    if (stk is None):
        return None
    elif (pairp(head(stk)) is None):
        return xa_xao_unit_has_import_stk(tail(stk))
    else:
        f = head(head(stk))
        rest = tail(head(stk))
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "import")):
            return True
        elif (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f))):
            return xa_xao_unit_has_import_stk(cons(tail(tail(f)), cons(rest, tail(stk))))
        else:
            return xa_xao_unit_has_import_stk(cons(rest, tail(stk)))

# Check whether a unit's top-level or module-body forms contain any `(import ...)` declaration.
def xa_xao_unit_has_import_p(forms):
    return xa_xao_unit_has_import_stk([forms])

# Collect lowercase export names from `(export ...)` forms inside a module body into an AVL set.
def xa_xao_mod_export_set(body, acc):
    if (pairp(body) is None):
        return acc
    else:
        f = head(body)
        if (pairp(f) and symbolp(head(f)) and al_equal(string_downcase(str(head(f))), "export")):
            return xa_xao_mod_export_set(tail(body), xa_xao_mod_export_syms(tail(f), acc))
        else:
            return xa_xao_mod_export_set(tail(body), acc)

# Insert each symbol in an `(export ...)` tail into `acc`.
def xa_xao_mod_export_syms(xs, acc):
    if (pairp(xs) is None):
        return acc
    else:
        x = head(xs)
        return xa_xao_mod_export_syms(tail(xs), (xa_avl_put(string_downcase(str(x)), True, acc) if (symbolp(x) and (not (x is None))) else acc))

# Return true if any `defmacro` inside a module body is exported, malformed, reserved, nested, or macro-generating.
def xa_xao_mod_body_exp_mac_p(body, exps):
    if (pairp(body) is None):
        return None
    else:
        f = head(body)
        if al_truthy(xa_umac_form_is_defmacro_p(f)):
            if ((xa_proper_list_p(f) is None) or (xa_list_len(f) < 4) or (symbolp(nth(1, f)) is None)):
                return True
            else:
                mnm = string_downcase(str(nth(1, f)))
                all_s = xa_umac_all_syms_loop([tail(tail(tail(f)))], None)
                if (al_truthy(xa_umac_reserved_p(mnm)) or
                    (not (xa_avl_get(mnm, exps) is None)) or
                    al_truthy(xa_xao_sym_in_list_p("defmacro", all_s))):
                    return True
                else:
                    return xa_xao_mod_body_exp_mac_p(tail(body), exps)
        elif al_truthy(xa_umac_has_defmacro_p([f])):
            return True
        else:
            return xa_xao_mod_body_exp_mac_p(tail(body), exps)

# Return true if `forms` contains any top-level, exported-module, nested, malformed, or macro-generating `defmacro`.
def xa_xao_unit_has_exp_mac_p(forms):
    if (pairp(forms) is None):
        return None
    else:
        f = head(forms)
        if al_truthy(xa_umac_form_is_defmacro_p(f)):
            return True
        elif (pairp(f) and
            symbolp(head(f)) and
            al_equal(string_downcase(str(head(f))), "module") and
            pairp(tail(f)) and
            symbolp(nth(1, f))):
            body = tail(tail(f))
            if al_truthy(xa_xao_mod_body_exp_mac_p(body, xa_xao_mod_export_set(body, None))):
                return True
            else:
                return xa_xao_unit_has_exp_mac_p(tail(forms))
        elif al_truthy(xa_umac_has_defmacro_p([f])):
            return True
        else:
            return xa_xao_unit_has_exp_mac_p(tail(forms))

# True only for non-overridable syntax/special forms that cannot be shadowed by top-level user definitions.
def xa_xao_special_form_p(nm):
    return al_or(
        xa_str_in(
            nm,
            "t",
            "nil",
            "quote",
            "quasiquote",
            "unquote",
            "unquote-splicing",
            "if",
            "cond",
            "let",
            "let*",
            "progn"
        ),
        lambda: xa_str_in(nm, "begin", "and", "or", "not", "lambda", "case", "match", "bind", "values")
    )

# Collect top-level (non-module) public def/struct/data/type/defmacro names defined in a unit into a list of lowercase
# strings; macro names let a sibling's macro-time use of this unit's macro force the full prelude.
def xa_xao_collect_pub_defs(forms, acc):
    if (pairp(forms) is None):
        if (acc is None):
            return None
        else:
            return xa_avl_keys_stk([acc], None)
    else:
        f = head(forms)
        if (pairp(f) and al_truthy(xa_proper_list_p(f)) and symbolp(head(f)) and pairp(tail(f))):
            hn = string_downcase(str(head(f)))
            if ((al_equal(hn, "def") or al_equal(hn, "defun")) and (not (xa_def_hdr_name(nth(1, f)) is None))):
                return xa_xao_collect_pub_defs(tail(forms), xa_avl_put(string_downcase(str(xa_def_hdr_name(nth(1, f)))), True, acc))
            elif ((al_equal(hn, "struct") or al_equal(hn, "defstruct")) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                hinfo = xa_parse_type_hdr(nth(1, f), "Struct error")
                sn = nth(0, hinfo)
                fields = xa_mac_struct_fields_in_with(f, None, xa_str_list_to_avl(nth(2, hinfo), None))
                __th_1 = xa_avl_put(
                    ("@t:" + sn),
                    True,
                    xa_avl_put(sn, True, xa_avl_put(("make-" + sn), True, xa_avl_put((sn + "-p"), True, acc)))
                )
                __th_2 = xa_umac_add_struct_ops(sn, fields, True, __th_1)
                return xa_xao_collect_pub_defs(tail(forms), __th_2)
            elif (al_equal(hn, "data") and
                (xa_list_len(f) >= 3) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                tn = nth(0, xa_parse_type_hdr(nth(1, f), "Data error"))
                __th_1 = xa_avl_put(("@t:" + tn), True, xa_avl_put(tn, True, xa_avl_put((tn + "-p"), True, acc)))
                __th_2 = xa_umac_add_data_ops(tail(tail(f)), True, __th_1)
                __th_3 = xa_xao_add_data_type_tags(tail(tail(f)), __th_2)
                return xa_xao_collect_pub_defs(tail(forms), __th_3)
            elif (al_equal(hn, "type") and
                al_equal(xa_list_len(f), 3) and
                (symbolp(nth(1, f)) or (pairp(nth(1, f)) and symbolp(head(nth(1, f)))))):
                tn = nth(0, xa_parse_type_hdr(nth(1, f), "Type error"))
                return xa_xao_collect_pub_defs(tail(forms), xa_avl_put(("@t:" + tn), True, xa_avl_put(tn, True, acc)))
            elif (al_equal(hn, "defmacro") and symbolp(nth(1, f))):
                return xa_xao_collect_pub_defs(tail(forms), xa_avl_put(string_downcase(str(nth(1, f))), True, acc))
            else:
                return xa_xao_collect_pub_defs(tail(forms), acc)
        else:
            return xa_xao_collect_pub_defs(tail(forms), acc)

# Record every non-local, non-special-form evaluated value/type reference from `todo` into AVL set `acc`.
def xa_xao_collect_todo_ext_refs(todo, hmap, tmap, mmap, acc):
    if (todo is None):
        return acc
    else:
        it = head(todo)
        nm = tail(it)
        skip = (
            (
                True
                if (not (xa_avl_get(nm, tmap) is None))
                else xa_str_in(
                    nm,
                    "i64",
                    "f64",
                    "bool",
                    "str",
                    "sym",
                    "any",
                    "vec",
                    "list",
                    "map",
                    "pair",
                    "pvec",
                    "slice",
                    "fn"
                )
            )
            if al_truthy(head(it))
            else (
                True
                if (not (xa_avl_get(nm, hmap) is None))
                else (True if (not (xa_avl_get(nm, mmap) is None)) else xa_xao_special_form_p(nm))
            )
        )
        return xa_xao_collect_todo_ext_refs(tail(todo), hmap, tmap, mmap, (acc if al_truthy(skip) else xa_avl_put(nm, True, acc)))

# Record all non-local evaluated and ADT/type-pattern references across a macro unit's reachable local helpers.
def xa_xao_collect_helpers_ext_refs(helpers, hmap, tmap, mmap, acc):
    if (helpers is None):
        if (acc is None):
            return None
        else:
            return xa_avl_keys_stk([acc], None)
    else:
        hf = tail(head(helpers))
        hhd = (string_downcase(str(head(hf))) if (pairp(hf) and symbolp(head(hf))) else "")
        is_def = (
            al_equal(hhd, "def") or
            (al_equal(hhd, "defun") or (al_equal(hhd, "def-") or al_equal(hhd, "defun-local")))
        )
        hbody = (nth(4, xa_split_defun_sig(tail(tail(tail(hf))))) if al_truthy(is_def) else None)
        hlex = (xa_umac_bind_ps_avl(nth(2, hf), None) if al_truthy(is_def) else None)
        hsyms0 = (
            xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, None), None), None)
            if al_truthy(is_def)
            else None
        )
        hsyms = xa_rev_prepend(xa_xao_tagged_extra_syms(hf, hmap), hsyms0)
        acc1 = xa_xao_collect_todo_ext_refs(hsyms, hmap, tmap, mmap, acc)
        acc2 = (
            xa_xao_put_type_ext_syms(xa_umac_all_syms_loop([hbody], None), hmap, tmap, acc1)
            if al_truthy(is_def)
            else acc1
        )
        return xa_xao_collect_helpers_ext_refs(tail(helpers), hmap, tmap, mmap, acc2)

# Extract one unit's cached prelude slice `(xao-unit-pre types mods has-exp-mac self-items need-full-pre pub-defs ext-refs)`
# for incremental per-unit prelude assembly in `alien-link`.
# !caps: !jit
def xa_xao_unit_prelude_slice(uforms, uid_str):
    u0 = xa_norm_vec_lits(uforms)
    _chk1 = xa_check_no_internal_syms_only(u0)
    _chk2 = xa_mod_chk_nested_modimp(u0)
    _chk3 = xa_umac_chk_no_xam_pre_only(u0)
    types_avl = xa_mod_prescan_types(u0, None)
    types = (
        None
        if (types_avl is None)
        else xa_xao_pre_type_entries(xa_avl_keys_stk([types_avl], None), types_avl, None)
    )
    hasm = xa_mod_has_forms_p(u0)
    mods = (
        xa_xao_mod_metas_to_entries(head(xa_mod_unit_iface(u0, None)), None)
        if al_truthy(hasm)
        else None
    )
    pub_defs = xa_xao_collect_pub_defs(u0, None)
    if (xa_umac_has_defmacro_p(u0) is None):
        return [[sym("xao-unit-pre"), types, mods, None, None, None, pub_defs, None]]
    elif (xa_xao_unit_has_exp_mac_p(u0) is None):
        pr = xa_xao_priv_mac_ext_refs(u0, types_avl)
        return [[sym("xao-unit-pre"), types, mods, None, None, tail(pr), pub_defs, head(pr)]]
    elif al_truthy(xa_xao_unit_has_import_p(u0)):
        return [[sym("xao-unit-pre"), types, mods, True, None, True, pub_defs, None]]
    else:
        uid = xa_xao_parse_uid(uid_str)
        p1 = xa_xao_pass1_units([u0], uid, None, None, types_avl, None)
        p2 = xa_xao_pass2_units(tail(p1), head(p1), None, None, None, None, cons(None, None), None)
        tmacs0 = nth(0, p2)
        hmap = nth(1, p2)
        tmap = nth(2, p2)
        pub_raw = tail(nth(3, p2))
        if (tmacs0 is None):
            pmr = (xa_xao_priv_mac_ext_refs(u0, types_avl) if al_truthy(hasm) else cons(None, None))
            return [[sym("xao-unit-pre"), types, mods, None, None, tail(pmr), pub_defs, head(pmr)]]
        elif (not (xa_xao_macgen_set(tmacs0, None) is None)):
            return [[sym("xao-unit-pre"), types, mods, True, None, True, pub_defs, None]]
        else:
            pmr = (xa_xao_priv_mac_ext_refs(u0, types_avl) if al_truthy(hasm) else cons(None, None))
            mmap0 = xa_xao_index_mac_map(tmacs0, None)
            todo0 = xa_xao_seed_mac_syms(tmacs0, hmap, tmap, None)
            rr0 = xa_xao_reach_all_ext(
                todo0,
                hmap,
                tmap,
                mmap0,
                cons(None, None),
                cons(None, None),
                None,
                None,
                None,
                head(p1)
            )
            helpers0 = head(rr0)
            ext0 = xa_xao_collect_mac_type_ext_refs(tmacs0, hmap, tmap, tail(rr0))
            ext_refs = xa_append_fast(xa_xao_collect_helpers_ext_refs(helpers0, hmap, tmap, mmap0, ext0), head(pmr))
            pal = xa_xao_collect_pub_aliases(helpers0, pub_raw, None, None)
            items = xa_xao_wrap_pre_items(xa_append_fast(helpers0, tmacs0), None)
            if al_truthy(tail(pmr)):
                return [[sym("xao-unit-pre"), types, mods, True, None, True, pub_defs, None]]
            else:
                return [[sym("xao-unit-pre"), types, mods, True, xa_append_fast(items, tail(pal)), None, pub_defs, ext_refs]]

