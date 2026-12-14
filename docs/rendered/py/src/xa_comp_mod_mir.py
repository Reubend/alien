# [Alien pure view (python) | 180 fns, 0 structs | 10 effectful]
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

# Compile each AIR-L function through the x86-64 backend as the shipped build does (peephole, normalize), returning
# the reversed list of per-function instruction chunks.
def xa_air_lean_code_loop(funcs, fn_lbl_map, data_map, cmod, acc):
    if (funcs is None):
        return acc
    else:
        afn = head(funcs)
        res = xa_be_x64_compile_fn_opts(afn, fn_lbl_map, data_map, cmod, None, True)
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            new_cmod = nth(1, payload)
            opt = xa_peephole_for_mod(nth(0, payload), new_cmod)
            return xa_air_lean_code_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, cons(xa_norm_insts(opt), acc))

# Concatenate reversed per-function chunks into one forward instruction stream.
def xa_air_lean_concat_rev(chunks, acc):
    if (chunks is None):
        return acc
    else:
        return xa_air_lean_concat_rev(tail(chunks), xa_append_fast(head(chunks), acc))

# Record every string operand of insts as a referenced name and every `(0 lbl)` as a defined label, returning
# `(refs . defs)` sets (non-label strings such as condition codes are harmless extra references).
def xa_air_lean_label_sets(insts, refs, defs):
    if (insts is None):
        return cons(refs, defs)
    else:
        ins = head(insts)
        if (al_num_eq(head(ins), 0) and stringp(nth(1, ins))):
            return xa_air_lean_label_sets(tail(insts), refs, xa_sb_put(nth(1, ins), True, defs))
        else:
            return xa_air_lean_label_sets(tail(insts), xa_air_lean_str_ops(tail(ins), refs), defs)

# Add the string operands of one instruction to the reference set.
def xa_air_lean_str_ops(ops, refs):
    if (ops is None):
        return refs
    elif stringp(head(ops)):
        return xa_air_lean_str_ops(tail(ops), xa_sb_put(head(ops), True, refs))
    else:
        return xa_air_lean_str_ops(tail(ops), refs)

# Seed the label table with a distinct 16-byte-spaced address past the code region for every referenced name the
# stream does not define (runtime routines, data and runtime-template labels), so external branches stay rel32.
def xa_air_lean_seed_ext(names, defs, va, tbl):
    if (names is None):
        return tbl
    elif al_truthy(xa_sb_has_p(head(names), defs)):
        return xa_air_lean_seed_ext(tail(names), defs, va, tbl)
    else:
        return xa_air_lean_seed_ext(tail(names), defs, al_wrap((va + 16)), xa_lbl_put(head(names), va, tbl))

# Lower forms through the shaken `air-m4b` x86-64 pipeline (`-O1` or `-O2`), relax the user code exactly like the
# ELF writer, and render every MIR instruction as a Lean 4 `RawEncCheck` obligation (`.invalidOp` fails closed for
# any opcode the model does not cover).
# !caps: (!jit !io !try)
def xa_dump_air_lean_core(forms, o2):
    cmod0 = xa_air_prep_cmod_opts(forms, "all", True, None, True, o2, None, None, True)
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    lr = xa_air_l_lower_mod_cmod_opts(cmod0, top_fn, ["module", True, None])
    hmod = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    data_map = xa_air_build_data_map_loop(xa_air_mod_data(hmod), {})
    lmod = xa_air_opt_compile_hmod(None, hmod)
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0)
    cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, cmod0)
    code = xa_air_lean_concat_rev(xa_air_lean_code_loop(lfuncs, fn_lbl_map, data_map, cmod0b, None), None)
    sets = xa_air_lean_label_sets(code, {}, {})
    seed = xa_air_lean_seed_ext(map_keys(head(sets)), tail(sets), 71303168, None)
    rel = xa_relax_code_chunk(code, xa_elf_code_off(), 4194304, seed)
    tbl = nth(1, rel)
    __th_1 = None
    __th_2 = xa_lean_collect_ir_raw(nth(2, rel), xa_elf_code_off(), 4194304, tbl, __th_1)
    __th_3 = reverse(__th_2)
    return xa_lean_format_live_ir(__th_3)

# Compile forms through AIR at `-O1` and write the generated Lean 4 live-IR verification module to `out-path`.
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_lean_to(forms, out_path):
    src = xa_dump_air_lean_core(forms, None)
    _ = write_file(out_path, src)
    return "OK"

# Compile forms through AIR at `-O2` and write the generated Lean 4 live-IR verification module to `out-path`.
# !caps: (!fs-rw !jit !io !try)
def xa_dump_air_lean_o2_to(forms, out_path):
    src = xa_dump_air_lean_core(forms, True)
    _ = write_file(out_path, src)
    return "OK"

# Sequentially compile AIR-L functions with hoisted GC and no-heap-regs facts, peephole-optimize, and stream into `sst`.
# local
def xa_air_compile_fns_tgt_facts_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst, target, nogc_fns, nhr_ctx):
    if (funcs is None):
        return cons(cmod, sst)
    else:
        afn = head(funcs)
        res = xa_be_x64_compile_fn_with_facts_nhr(
            afn,
            fn_lbl_map,
            data_map,
            cmod,
            fast_ra_p,
            al_bool((not (xa_cmod_sandbox_p(cmod) is None))),
            target,
            None,
            nogc_fns,
            nhr_ctx
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_cmod = nth(1, payload)
            opt = xa_peephole_for_mod(ir_list, new_cmod)
            nsst = xa_stream_add_fn_ir(opt, 4194304, sst)
            return xa_air_compile_fns_tgt_facts_loop(tail(funcs), fn_lbl_map, data_map, new_cmod, fast_ra_p, nsst, target, nogc_fns, nhr_ctx)

# Sequentially compile AIR-L functions through the x86-64 AIR backend, peephole-optimize, and stream into `sst`.
def xa_air_compile_fns_tgt_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst, target):
    return xa_air_compile_fns_tgt_facts_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst, target, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, target))

# Sequentially compile AIR-L functions using the default x86-64 RA target.
def xa_air_compile_fns_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst):
    return xa_air_compile_fns_tgt_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst, xa_air_ra_target_x64())

# Worker inner loop compiling one slice of AIR-L functions into a chunk-relative x86-64 byte stream and label list.
def xa_air_par_compile_chunk_loop(funcs, fn_lbl_map, data_map, mod, fast_ra_p, sst, sdefs, target, nogc_fns, nhr_ctx):
    if (funcs is None):
        return [mod, sst, sdefs]
    else:
        afn = head(funcs)
        res = xa_be_x64_compile_fn_with_facts_nhr(
            afn,
            fn_lbl_map,
            data_map,
            mod,
            fast_ra_p,
            al_bool((not (xa_cmod_sandbox_p(mod) is None))),
            target,
            None,
            nogc_fns,
            nhr_ctx
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_mod = nth(1, payload)
            opt = (
                xa_peephole_for_mod(ir_list, new_mod)
                if al_truthy(xa_cmod_sandbox_p(new_mod))
                else xa_peephole_o2(ir_list)
            )
            streamed = xa_par_stream_fn(opt, sst, sdefs)
            nsst = head(streamed)
            nsdefs = tail(streamed)
            return xa_air_par_compile_chunk_loop(tail(funcs), fn_lbl_map, data_map, xa_par_reset_code(new_mod), fast_ra_p, nsst, nsdefs, target, nogc_fns, nhr_ctx)

# Parallel x86-64 AIR codegen worker producing a 16-byte-aligned packed `i64-vec` chunk, relocations, and interned literals.
def xa_air_par_compile_chunk(task):
    base_id = nth(0, task)
    chunk_funcs = nth(1, task)
    mod1b = nth(2, task)
    fn_lbl_map = nth(3, task)
    data_map = nth(4, task)
    fast_ra_p = nth(5, task)
    facts = nth(6, task)
    nogc_fns = (head(facts) if pairp(facts) else None)
    nhr_ctx = (tail(facts) if pairp(facts) else sym("local"))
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
        None,
        _dbg,
        xa_dws_dbg_worker(xa_cmod_xcmdbg(mod1b), base_id)
    )
    target = xa_air_ra_target_x64()
    res = xa_air_par_compile_chunk_loop(chunk_funcs, fn_lbl_map, data_map, m0, fast_ra_p, xa_stream_new(0, None), None, target, nogc_fns, nhr_ctx)
    mf = head(res)
    csst = nth(1, res)
    sdefs = nth(2, res)
    cpos0 = head(csst)
    cpad = (xa_align32_pad(cpos0) if al_truthy(xa_cmod_o2_p(mf)) else 0)
    cpos = al_wrap((cpos0 + cpad))
    cacc = xa_push_nops(cpad, nth(2, csst))
    packed = xa_par_pack_cacc(cacc, 0, None, None)
    return [
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        sdefs,
        xa_cmod_xcmcold(mf),
        xa_cmod_xcmsymord(mf),
        xa_cmod_xcmstrord(mf),
        xa_cmod_xcmbigord(mf),
        xa_cmod_xcmquos(mf),
        xa_cmod_xcmdata(mf),
        xa_cmod_xcmdbg(mf)
    ]

# Deterministic round-robin bucket distributor for balanced parallel compilation chunks
def xa_air_rr_deal_loop(items, k, nworkers, bmap):
    if (items is None):
        return bmap
    else:
        cur = xa_sb_get_val(k, bmap)
        nbmap = xa_sb_put(k, cons(head(items), cur), bmap)
        nk = al_wrap((k + 1))
        nk2 = (0 if (nk >= nworkers) else nk)
        return xa_air_rr_deal_loop(tail(items), nk2, nworkers, nbmap)

# Pack round-robin dealt worker buckets into a vector of parallel compile tasks with disjoint label-ID ranges.
def xa_air_rr_build_chunks_loop(bmap, k, nworkers, id0, id_step, a1, a2, a3, a4, a5, acc):
    if (k >= nworkers):
        return xa_air_list_to_vec(reverse(acc))
    else:
        task = [(id0 + ((k + 1) * id_step)), reverse(xa_sb_get_val(k, bmap)), a1, a2, a3, a4, a5]
        return xa_air_rr_build_chunks_loop(bmap, al_wrap((k + 1)), nworkers, id0, id_step, a1, a2, a3, a4, a5, cons(task, acc))

# Split a worklist round-robin across `nworkers` parallel compile tasks with non-overlapping label-ID blocks.
def xa_air_split_chunks_rr(items, nworkers, id0, id_step, a1, a2, a3, a4, a5):
    bmap = xa_air_rr_deal_loop(items, 0, nworkers, {})
    return xa_air_rr_build_chunks_loop(bmap, 0, nworkers, id0, id_step, a1, a2, a3, a4, a5, None)

# Drop bulky `funs`, `tops`, and `typtbl` payloads from `cmod` before cloning it to parallel workers (when profiling is off).
def xa_air_strip_cmod_worker(cmodp, prof):
    if (prof is None):
        m1 = xa_cmod_upd(cmodp, _funs, None, _tops, None)
        if (xa_cmod_typtbl(m1) is None):
            return m1
        else:
            return xa_cmod_set_typtbl(m1, None)
    else:
        return cmodp

# Compile AIR-L functions via 8-way `pmap-vec` parallelism when `>= 48` non-sandbox functions exist, else sequentially.
def xa_air_par_compile_fns(funcs, mod_data, labels, data_map, cmod, fast_ra_p, sst0):
    n_air_fns = xa_list_len(funcs)
    fn_lbl_map = xa_be_x64_fpx_label_map(labels)
    if ((n_air_fns >= 48) and (xa_cmod_sandbox_p(cmod) is None)):
        cmodp = xa_cmod_prereg_quote_dm(data_map, xa_air_preintern_data_loop(mod_data, cmod))
        cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp))
        nworkers = 8
        id0 = xa_cmod_xcmid(cmodp)
        tgt0 = xa_air_ra_target_x64()
        facts = cons(xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, tgt0))
        tasks = xa_air_split_chunks_rr(funcs, nworkers, id0, 10000000, cmodw, fn_lbl_map, data_map, fast_ra_p, facts)
        res_vec = pmap_vec(xa_air_par_compile_chunk, tasks)
        pos0 = head(sst0)
        pad0 = xa_align32_pad(pos0)
        pos0a = al_wrap((pos0 + pad0))
        acc0a = xa_push_nops(pad0, nth(2, sst0))
        return xa_par_merge_chunks_opts(
            res_vec,
            0,
            cmodp,
            4194304,
            pos0a,
            nth(1, sst0),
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
        return xa_air_compile_fns_loop(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, sst0)

# Compile one native runtime routine on the live path, keeping the module data it emits. It compiles against an empty
# data list, then stacks its items on `mod`'s, so FP pool reuse stays routine-local and matches its runtime template.
def xa_air_par_rt_compile_one(form, target_s, sigs, fn_lbl_map, data_map, mod, target, fpre):
    afn = xa_be_x64_legalize_fpx(xa_air_rt_lower_routine_sigs(form, target_s, sigs), fpre, True)
    old_data = xa_cmod_xcmdata(mod)
    wide = xa_be_x64_wide_abi_site(afn)
    res = (
        xa_air_err(("x64 runtime 256-bit vector crosses a function boundary: " + wide))
        if al_truthy(wide)
        else xa_be_x64_compile_fn_legalized(
            afn,
            fn_lbl_map,
            data_map,
            xa_cmod_upd(mod, _data, None),
            None,
            al_bool((not (xa_cmod_sandbox_p(mod) is None))),
            target,
            None,
            None,
            None,
            sym("local"),
            None
        )
    )
    if al_truthy(xa_air_err_p(res)):
        raise RuntimeError(tail(res))
    else:
        payload = tail(res)
        fn_mod = nth(1, payload)
        new_mod = xa_cmod_upd(fn_mod, _data, xa_append_fast(xa_cmod_xcmdata(fn_mod), old_data))
        ir = head(payload)
        opt = (
            xa_peephole_for_mod(ir, new_mod)
            if al_truthy(xa_cmod_sandbox_p(new_mod))
            else xa_peephole_o2(ir)
        )
        return [opt, xa_par_reset_code(new_mod), afn]

# Emit one runtime chunk in the original round-robin order, linking the preassembled template of each routine that
# has one (index from `xa-air-m4b-tmpl-index`). Both paths start routines with alignment directives on a 16-byte
# boundary, so a single template layout reproduces the live bytes at any chunk position.
def xa_air_par_rt_lower_compile_loop(rforms, target_s, sigs, bclo_tbl, fn_lbl_map, data_map, mod, sst, sdefs, target, bacc, tmpl):
    return xa_air_par_rt_lower_compile_loop_fpre(rforms, target_s, sigs, bclo_tbl, fn_lbl_map, data_map, mod, sst, sdefs, target, bacc, tmpl, xa_air_rt_fpre_table())

# Share one precondition table across all routines in the worker rather than deriving it from a shard.
# local
def xa_air_par_rt_lower_compile_loop_fpre(rforms, target_s, sigs, bclo_tbl, fn_lbl_map, data_map, mod, sst, sdefs, target, bacc, tmpl, fpre):
    if (rforms is None):
        return [mod, sst, sdefs, reverse(bacc)]
    else:
        form = head(rforms)
        start = (xa_air_m4b_tmpl_find(tmpl, xa_air_rt_routine_name(form), mod) if al_truthy(tmpl) else None)
        if (start is None):
            res = xa_air_par_rt_compile_one(form, target_s, sigs, fn_lbl_map, data_map, mod, target, fpre)
            opt = head(res)
            sst1 = xa_air_m4b_tmpl_align_ak(sst, xa_air_m4b_tmpl_align_kind(opt), mod)
            nsst = xa_stream_add_fn_ir(opt, 0, sst1)
            nsdefs = xa_par_collect_str_defs(opt, nth(1, nsst), sdefs)
            nbacc = (bacc if (bclo_tbl is None) else cons(xa_air_rt_fn_bclo_list(nth(2, res), bclo_tbl), bacc))
            return xa_air_par_rt_lower_compile_loop_fpre(tail(rforms), target_s, sigs, bclo_tbl, fn_lbl_map, data_map, nth(1, res), nsst, nsdefs, target, nbacc, tmpl, fpre)
        else:
            res = xa_air_m4b_tmpl_link(tmpl, start, mod, sst, sdefs)
            return xa_air_par_rt_lower_compile_loop_fpre(tail(rforms), target_s, sigs, bclo_tbl, fn_lbl_map, data_map, head(res), nth(1, res), nth(2, res), target, (bacc if (bclo_tbl is None) else cons(nth(3, res), bacc)), tmpl, fpre)

# Parallel worker fusing runtime routine lowering with x86-64 codegen; returns the `xa-air-par-compile-chunk`
# record plus a 12th element: the chunk's per-routine builtin-closure label lists (nil when not collected).
def xa_air_par_rt_lower_compile_chunk(task):
    base_id = nth(0, task)
    chunk_rforms = nth(1, task)
    mod1b = nth(2, task)
    fn_lbl_map = nth(3, task)
    data_map = nth(4, task)
    sigs = nth(5, task)
    opts = nth(6, task)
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
    res = xa_air_par_rt_lower_compile_loop_fpre(chunk_rforms, nth(0, opts), sigs, nth(1, opts), fn_lbl_map, data_map, m0, xa_stream_new(0, None), None, target, None, nth(2, opts), nth(3, opts))
    mf = nth(0, res)
    csst = nth(1, res)
    cpos0 = head(csst)
    cpad = xa_align32_pad(cpos0)
    cpos = al_wrap((cpos0 + cpad))
    cacc = xa_push_nops(cpad, nth(2, csst))
    packed = xa_par_pack_cacc(cacc, 0, None, None)
    return [
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        nth(2, res),
        xa_cmod_xcmcold(mf),
        xa_cmod_xcmsymord(mf),
        xa_cmod_xcmstrord(mf),
        xa_cmod_xcmbigord(mf),
        xa_cmod_xcmquos(mf),
        xa_cmod_xcmdata(mf),
        nth(3, res)
    ]

# Re-interleaves the per-chunk lists (element 11 of each round-robin worker result) back into module order.
def xa_air_rr_unchunk_loop(cvecs, j, n, nworkers, acc):
    if (j >= n):
        return reverse(acc)
    else:
        return xa_air_rr_unchunk_loop(cvecs, al_wrap((j + 1)), n, nworkers, cons(al_at(al_at(cvecs, (j % nworkers)), al_div(j, nworkers)), acc))

# Collects element 11 of every worker result as a vector per chunk (index = round-robin position).
def xa_air_rr_chunk_vecs_loop(res_vec, idx, acc):
    if (idx >= al_len(res_vec)):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_air_rr_chunk_vecs_loop(res_vec, al_wrap((idx + 1)), cons(xa_air_list_to_vec(nth(11, al_at(res_vec, idx))), acc))

# Scan forward to the next space delimiter (byte 32) or `end` without calling `string-find`.
def xa_comp_tmpl_skip_to_sp(s, i, end):
    if ((i >= end) or al_num_eq(al_at(s, i), 32)):
        return i
    else:
        return xa_comp_tmpl_skip_to_sp(s, al_wrap((i + 1)), end)

# Split line 0 of the template table into a label dictionary vector using inline byte scanning.
def xa_comp_tmpl_words(s, i, end, acc):
    if (i >= end):
        return xa_air_list_to_vec(reverse(acc))
    else:
        j = xa_comp_tmpl_skip_to_sp(s, i, end)
        return xa_comp_tmpl_words(s, al_wrap((j + 1)), end, cons(al_sub(s, i, j), acc))

# Decode the final 0..7 bytes `[i, j)` of a template base64 code run, enforcing identical corruption checks.
def xa_comp_tmpl_run_tail(lut, s, i, j, acc):
    nc = al_wrap((j - i))
    if al_num_eq(nc, 0):
        return cons(0, acc)
    else:
        nb = (al_wrap((nc * 3)) >> 2)
        w = xa_air_m4b_tmpl_wpart(lut, s, i, j, 0, 0)
        if (al_num_eq(nb, (al_wrap((al_wrap((nc - 1)) * 3)) >> 2)) or
            (w >= al_wrap((1 << (al_wrap((nb * 8)) & 63))))):
            return xa_air_m4b_tmpl_corrupt()
        else:
            return cons(nb, cons((al_wrap((nb << 56)) | w), acc))

# Single-pass base64 code-run decoder consuming 8 chars per step directly from `s` without pre-scanning for space.
def xa_comp_tmpl_run_direct(lut, s, i, end, pos, acc):
    if (al_wrap((i + 8)) <= end):
        v0 = al_at(lut, al_at(s, i))
        v1 = al_at(lut, al_at(s, al_wrap((i + 1))))
        v2 = al_at(lut, al_at(s, al_wrap((i + 2))))
        v3 = al_at(lut, al_at(s, al_wrap((i + 3))))
        v4 = al_at(lut, al_at(s, al_wrap((i + 4))))
        v5 = al_at(lut, al_at(s, al_wrap((i + 5))))
        v6 = al_at(lut, al_at(s, al_wrap((i + 6))))
        v7 = al_at(lut, al_at(s, al_wrap((i + 7))))
        if ((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) <= 63):
            w = (432345564227567616 | (v0 | (al_wrap((v1 << 6)) | (al_wrap((v2 << 12)) | (al_wrap((v3 << 18)) | (al_wrap((v4 << 24)) | (al_wrap((v5 << 30)) | (al_wrap((v6 << 36)) | al_wrap((v7 << 42))))))))))
            return xa_comp_tmpl_run_direct(lut, s, al_wrap((i + 8)), end, al_wrap((pos + 6)), cons(w, acc))
        else:
            j = xa_comp_tmpl_skip_to_sp(s, i, al_wrap((i + 8)))
            rt = xa_comp_tmpl_run_tail(lut, s, i, j, acc)
            return [al_wrap((j + 1)), al_wrap((pos + head(rt))), tail(rt)]
    else:
        j = xa_comp_tmpl_skip_to_sp(s, i, end)
        rt = xa_comp_tmpl_run_tail(lut, s, i, j, acc)
        return [al_wrap((j + 1)), al_wrap((pos + head(rt))), tail(rt)]

# Decode line 1 reusable pool pieces in a single pass per piece into `(byte-len . fwd-words-list)` entries.
def xa_comp_tmpl_pieces(lut, s, i, end, acc):
    if (i >= end):
        return xa_air_list_to_vec(reverse(acc))
    else:
        r = xa_comp_tmpl_run_direct(lut, s, i, end, 0, None)
        return xa_comp_tmpl_pieces(lut, s, nth(0, r), end, cons(cons(nth(1, r), reverse(nth(2, r))), acc))

# Fast two-character base64 dictionary/pool index decoder with inline LUT checks.
# local
def xa_comp_tmpl_idx2(lut, s, i):
    a = al_at(lut, al_at(s, i))
    b = al_at(lut, al_at(s, al_wrap((i + 1))))
    if ((a | b) > 63):
        return xa_air_m4b_tmpl_corrupt()
    else:
        return (a | al_wrap((b << 6)))

# Map each routine name in shard `shard` to its packed start, skipping `*` -O2 variant lines when `o2-p` is nil.
# local
def xa_comp_tmpl_records(lut, s, i, n, dict_2, shard, o2_p, acc, acc2):
    if (i >= n):
        return cons(acc, acc2)
    else:
        eol = string_find(s, "\n", i)
        o2 = al_bool(al_num_eq(al_at(s, i), 42))
        if (al_truthy(o2) and (not al_truthy(o2_p))):
            if (eol < al_wrap((i + 4))):
                return xa_air_m4b_tmpl_corrupt()
            else:
                return xa_comp_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, o2_p, acc, acc2)
        else:
            st = (al_wrap((i + 1)) if al_truthy(o2) else i)
            if (eol < al_wrap((st + 3))):
                return xa_air_m4b_tmpl_corrupt()
            else:
                name = al_at(dict_2, xa_comp_tmpl_idx2(lut, s, st))
                start = al_wrap((al_wrap((st << 4)) + shard))
                if al_truthy(o2):
                    return xa_comp_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, o2_p, acc, map_put(acc2, name, start))
                else:
                    return xa_comp_tmpl_records(lut, s, al_wrap((eol + 1)), n, dict_2, shard, o2_p, map_put(acc, name, start), acc2)

# Fast template shard decoder supporting optional -O2 skipping (`o2-p`) and deferred pool decoding (`lazy-p`).
# local
def xa_comp_tmpl_shard_opts(lut, text, shard, o1, o2, fpre, o2_p, lazy_p):
    n = al_len(text)
    if al_num_eq(n, 0):
        return [[text, [], [], -1], o1, o2, fpre]
    else:
        e1 = string_find(text, "\n", 0)
        e2 = (-1 if (e1 < 0) else string_find(text, "\n", al_wrap((e1 + 1))))
        if ((e2 < 0) or (not al_num_eq(al_at(text, al_wrap((n - 1))), 10))):
            return xa_air_m4b_tmpl_corrupt()
        else:
            lk = xa_air_m4b_tmpl_link_at(text, al_wrap((e2 + 1)), n)
            r0 = (al_wrap((e2 + 1)) if (lk < 0) else al_wrap((string_find(text, "\n", lk) + 1)))
            dict_2 = xa_comp_tmpl_words(text, 0, e1, None)
            features = xa_air_m4b_tmpl_read_fpre(text, r0, n, fpre)
            recs = xa_comp_tmpl_records(lut, text, head(features), n, dict_2, shard, o2_p, o1, o2)
            pcs = (
                cons(al_wrap((e1 + 1)), e2)
                if al_truthy(lazy_p)
                else xa_comp_tmpl_pieces(lut, text, al_wrap((e1 + 1)), e2, None)
            )
            return [[text, dict_2, pcs, lk], head(recs), tail(recs), tail(features)]

# Fast template shard decoder with the same record and feature metadata as the reference decoder.
def xa_comp_tmpl_shard(lut, text, shard, o1, o2, fpre):
    return xa_comp_tmpl_shard_opts(lut, text, shard, o1, o2, fpre, True, None)

# Parse shard tables in order using `o2-p` and `lazy-p` flags.
# local
def xa_comp_tmpl_index_opts(lut, texts, shard, subs, o1, o2, fpre, o2_p, lazy_p):
    if (texts is None):
        return [xa_air_list_to_vec(reverse(subs)), None, None, o1, lut, o2, fpre]
    elif (shard >= xa_air_m4b_tmpl_max_shards()):
        return xa_air_m4b_tmpl_corrupt()
    else:
        r = xa_comp_tmpl_shard_opts(lut, head(texts), shard, o1, o2, fpre, o2_p, lazy_p)
        return xa_comp_tmpl_index_opts(lut, tail(texts), al_wrap((shard + 1)), cons(head(r), subs), nth(1, r), nth(2, r), nth(3, r), o2_p, lazy_p)

# Parse the shard tables in order with the single-pass decoders, numbering them as the record starts encode them.
def xa_comp_tmpl_index_loop(lut, texts, shard, subs, o1, o2, fpre):
    return xa_comp_tmpl_index_opts(lut, texts, shard, subs, o1, o2, fpre, True, None)

# Fast drop-in replacement for `xa-air-m4b-tmpl-index`, including the computed feature precondition set.
def xa_comp_tmpl_index(texts):
    return xa_comp_tmpl_index_opts(xa_air_m4b_tmpl_lut(255, None), texts, 0, None, {}, {}, {}, True, None)

# Lazy template index skipping -O2 variant indexing when `o2-p` is nil and deferring pool decoding until link time.
def xa_comp_tmpl_index_fast(texts, o2_p):
    return xa_comp_tmpl_index_opts(xa_air_m4b_tmpl_lut(255, None), texts, 0, None, {}, {}, {}, o2_p, True)

# Collect `#XX` pool piece indices referenced in one template record `[i, end)` into `need` (or `'all` on malformed token).
# local
def xa_comp_tmpl_scan_rec_pieces(lut, s, i, end, need):
    if (al_eq(need, sym("all")) or (i >= end)):
        return need
    else:
        p = string_find(s, " #", i)
        if ((p < 0) or (p >= end)):
            return need
        else:
            j = al_wrap((p + 4))
            if ((j <= end) and (al_num_eq(j, end) or al_num_eq(al_at(s, j), 32))):
                a = al_at(lut, al_at(s, al_wrap((p + 2))))
                b = al_at(lut, al_at(s, al_wrap((p + 3))))
                if ((a | b) > 63):
                    return sym("all")
                else:
                    return xa_comp_tmpl_scan_rec_pieces(lut, s, j, end, map_put(need, (a | al_wrap((b << 6))), True))
            else:
                return sym("all")

# Scan all selected routine starts to build `shard -> piece-idx-set` of pool pieces actually referenced by this link.
# local
def xa_comp_tmpl_scan_starts_pieces(starts, subs, lut, need_m):
    if (starts is None):
        return need_m
    else:
        st = head(starts)
        sh = (st & 15)
        sub = al_at(subs, sh)
        pcs = al_at(sub, 2)
        if vecp(pcs):
            return xa_comp_tmpl_scan_starts_pieces(tail(starts), subs, lut, need_m)
        else:
            s = al_at(sub, 0)
            off = (st >> 4)
            end = string_find(s, "\n", off)
            cur0 = need_m.get(sh)
            cur = ({} if (cur0 is None) else cur0)
            nxt = xa_comp_tmpl_scan_rec_pieces(lut, s, off, end, cur)
            return xa_comp_tmpl_scan_starts_pieces(tail(starts), subs, lut, map_put(need_m, sh, nxt))

# Decode only pool pieces whose indices appear in `need` (or all when `need` is `'all`), skipping unused tokens in place.
# local
def xa_comp_tmpl_pieces_sel(lut, s, i, end, need, idx, acc):
    if (i >= end):
        return xa_air_list_to_vec(reverse(acc))
    elif (al_eq(need, sym("all")) or (idx in need)):
        r = xa_comp_tmpl_run_direct(lut, s, i, end, 0, None)
        return xa_comp_tmpl_pieces_sel(lut, s, nth(0, r), end, need, al_wrap((idx + 1)), cons(cons(nth(1, r), reverse(nth(2, r))), acc))
    else:
        j = xa_comp_tmpl_skip_to_sp(s, i, end)
        return xa_comp_tmpl_pieces_sel(lut, s, al_wrap((j + 1)), end, need, al_wrap((idx + 1)), cons(None, acc))

# Materialize deferred pool vectors across shards `k..n-1`, decoding only pieces needed by `need-m` (or all pieces when `need-m` is `'all`).
# local
def xa_comp_tmpl_mat_subs(subs, k, n, lut, need_m, acc):
    if (k >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        sub = al_at(subs, k)
        pcs = al_at(sub, 2)
        if vecp(pcs):
            return xa_comp_tmpl_mat_subs(subs, al_wrap((k + 1)), n, lut, need_m, cons(sub, acc))
        else:
            need = (sym("all") if al_eq(need_m, sym("all")) else need_m.get(k))
            pv = (
                []
                if ((need is None) or ((not al_eq(need, sym("all"))) and al_num_eq(al_len(need), 0)))
                else xa_comp_tmpl_pieces_sel(lut, al_at(sub, 0), head(pcs), tail(pcs), need, 0, None)
            )
            return xa_comp_tmpl_mat_subs(subs, al_wrap((k + 1)), n, lut, need_m, cons([al_at(sub, 0), al_at(sub, 1), pv, al_at(sub, 3)], acc))

# Materialize every deferred pool shard eagerly so fallback paths calling `xa-air-m4b-tmpl-code` always see pool vectors.
# local
def xa_comp_tmpl_materialize_all(index):
    subs = al_at(index, 0)
    n = al_len(subs)
    lut = al_at(index, 4)
    if ((n > 0) and vecp(al_at(al_at(subs, 0), 2))):
        return index
    else:
        return [
            xa_comp_tmpl_mat_subs(subs, 0, n, lut, sym("all"), None),
            al_at(index, 1),
            al_at(index, 2),
            al_at(index, 3),
            lut,
            al_at(index, 5),
            al_at(index, 6)
        ]

# Materialize only the pool pieces referenced by `starts` into `index`, returning `index` unchanged when already eager.
def xa_comp_tmpl_materialize_pieces(index, starts):
    subs = al_at(index, 0)
    n = al_len(subs)
    lut = al_at(index, 4)
    need_m = xa_comp_tmpl_scan_starts_pieces(starts, subs, lut, {})
    if al_num_eq(al_len(need_m), 0):
        if ((n > 0) and vecp(al_at(al_at(subs, 0), 2))):
            return index
        else:
            return [
                xa_comp_tmpl_mat_subs(subs, 0, n, lut, need_m, None),
                al_at(index, 1),
                al_at(index, 2),
                al_at(index, 3),
                lut,
                al_at(index, 5),
                al_at(index, 6)
            ]
    else:
        return [
            xa_comp_tmpl_mat_subs(subs, 0, n, lut, need_m, None),
            al_at(index, 1),
            al_at(index, 2),
            al_at(index, 3),
            lut,
            al_at(index, 5),
            al_at(index, 6)
        ]

# Direct-streaming template label decoder inserting `(label -> vbase + pos + off)` straight into `gtbl`
# (preserving first-definition precedence identically to `xa-par-shift-defs`).
# local
def xa_comp_tmpl_defs_direct(lut, s, i, end, dict_2, labels, vbase, pos, gtbl):
    if ((i >= end) or (not al_num_eq(al_at(s, i), 33))):
        return cons(i, gtbl)
    elif (al_wrap((i + 3)) > end):
        return xa_air_m4b_tmpl_corrupt()
    else:
        j = xa_comp_tmpl_skip_to_sp(s, al_wrap((i + 3)), end)
        g = al_at(dict_2, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))))
        label = (g if (labels is None) else (lambda h: (g if (h is None) else h))(xa_sb_get_val(g, labels)))
        addr = al_wrap((vbase + al_wrap((pos + xa_air_m4b_tmpl_num(s, al_wrap((i + 3)), j)))))
        gtbl1 = (xa_lbl_put(label, addr, gtbl) if (xa_lbl_get_val(label, gtbl) is None) else gtbl)
        return xa_comp_tmpl_defs_direct(lut, s, al_wrap((j + 1)), end, dict_2, labels, vbase, pos, gtbl1)

# Direct-streaming template code decoder emitting relocations `(label . vbase + next)` and packed bytes straight onto `acc`.
# local
def xa_comp_tmpl_code_direct(lut, s, i, end, sdict, pieces, vbase, pos, labels, acc):
    if (i >= end):
        return cons(pos, acc)
    else:
        c = al_at(s, i)
        if al_num_eq(c, 64):
            j = al_wrap((i + 3))
            if ((j <= end) and (al_num_eq(j, end) or al_num_eq(al_at(s, j), 32))):
                g = al_at(sdict, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))))
                label = (g if (labels is None) else (lambda h: (g if (h is None) else h))(xa_sb_get_val(g, labels)))
                next = al_wrap((pos + 4))
                return xa_comp_tmpl_code_direct(lut, s, al_wrap((j + 1)), end, sdict, pieces, vbase, next, labels, cons(cons(label, al_wrap((vbase + next))), acc))
            else:
                return xa_air_m4b_tmpl_corrupt()
        elif al_num_eq(c, 35):
            j = al_wrap((i + 3))
            if ((j <= end) and (al_num_eq(j, end) or al_num_eq(al_at(s, j), 32))):
                piece = al_at(pieces, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))))
                return xa_comp_tmpl_code_direct(lut, s, al_wrap((j + 1)), end, sdict, pieces, vbase, al_wrap((pos + head(piece))), labels, xa_rev_prepend(tail(piece), acc))
            else:
                return xa_air_m4b_tmpl_corrupt()
        else:
            r = xa_comp_tmpl_run_direct(lut, s, i, end, pos, acc)
            return xa_comp_tmpl_code_direct(lut, s, nth(0, r), end, sdict, pieces, vbase, nth(1, r), labels, nth(2, r))

# Direct-streaming template linker writing labels into `gtbl` and code directly onto `acc` (zero `xa-par-pack-cacc`).
# local
def xa_comp_tmpl_link_direct(index, start, cur_id, mod, vbase, pos, acc, gtbl):
    sub = al_at(al_at(index, 0), (start & 15))
    s = al_at(sub, 0)
    dict_2 = al_at(sub, 1)
    pieces = al_at(sub, 2)
    lut = al_at(index, 4)
    off = (start >> 4)
    end = string_find(s, "\n", off)
    h = al_wrap((off + 3))
    hend = xa_comp_tmpl_skip_to_sp(s, h, end)
    kind = al_at(s, h)
    i0 = xa_air_m4b_tmpl_skip_deps(s, al_wrap((hend + 1)), end)
    c0 = (al_at(s, i0) if (i0 < end) else 0)
    has_ev = (al_bool(al_num_eq(c0, 36)) or (al_bool(al_num_eq(c0, 39)) or al_bool(al_num_eq(c0, 38))))
    ev = (
        xa_air_m4b_tmpl_events(lut, s, i0, end, dict_2, 1, xa_air_m4b_cmod_set_id(mod, cur_id), None)
        if al_truthy(has_ev)
        else None
    )
    i1 = (head(ev) if al_truthy(has_ev) else i0)
    m0 = (nth(1, ev) if al_truthy(has_ev) else mod)
    id1 = (xa_cmod_xcmid(m0) if al_truthy(has_ev) else cur_id)
    labels = (nth(2, ev) if al_truthy(has_ev) else None)
    next_id = (nth(3, ev) if al_truthy(has_ev) else 1)
    has_bc = (al_bool((i1 < end)) and al_bool(al_num_eq(al_at(s, i1), 37)))
    bc = (xa_air_m4b_tmpl_bclos(lut, s, i1, end, dict_2, None) if al_truthy(has_bc) else None)
    i2 = (head(bc) if al_truthy(has_bc) else i1)
    bclos = (tail(bc) if al_truthy(has_bc) else None)
    pad = xa_air_m4b_rt_align_pad(kind, mod, pos)
    pos1 = al_wrap((pos + pad))
    acc1 = (acc if al_num_eq(pad, 0) else xa_push_nops_raw(pad, acc))
    df = xa_comp_tmpl_defs_direct(lut, s, i2, end, dict_2, labels, vbase, pos1, gtbl)
    i3 = head(df)
    has_dt = (al_bool((i3 < end)) and al_bool(al_num_eq(al_at(s, i3), 46)))
    dt = (xa_air_m4b_tmpl_data(lut, s, i3, end, dict_2, labels, m0) if al_truthy(has_dt) else None)
    i4 = (head(dt) if al_truthy(has_dt) else i3)
    m1 = (tail(dt) if al_truthy(has_dt) else m0)
    code = xa_comp_tmpl_code_direct(lut, s, i4, end, dict_2, pieces, vbase, pos1, labels, acc1)
    gap = al_wrap((xa_air_m4b_tmpl_num(s, al_wrap((h + 1)), hend) - next_id))
    if (gap < 0):
        return xa_air_m4b_tmpl_corrupt()
    else:
        return [al_wrap((id1 + gap)), m1, head(code), tail(code), tail(df), bclos]

# Link one bucket of template start offsets straight into `(pos acc gtbl)` without intermediate packing.
# local
def xa_comp_rt_stream_chunk_loop(starts, cur_id, mod, vbase, pos, acc, gtbl, collect_bc_p, bacc, tmpl):
    if (starts is None):
        return [mod, pos, acc, gtbl, (xa_air_list_to_vec(reverse(bacc)) if al_truthy(collect_bc_p) else None)]
    else:
        res = xa_comp_tmpl_link_direct(tmpl, head(starts), cur_id, mod, vbase, pos, acc, gtbl)
        return xa_comp_rt_stream_chunk_loop(tail(starts), nth(0, res), nth(1, res), vbase, nth(2, res), nth(3, res), nth(4, res), collect_bc_p, (cons(nth(5, res), bacc) if al_truthy(collect_bc_p) else bacc), tmpl)

# Stream all `nworkers` round-robin template buckets directly into `(cmodp sst0)` in exact chunk order `0..nworkers-1`,
# preserving bit-identical 16-byte chunk padding, label IDs, and module metadata with zero `xa-par-pack-cacc` copies.
# local
def xa_comp_rt_stream_buckets(bmap, k, nworkers, id0, cmodp, cmod_empty, tmpl, vbase, pos, gtbl, acc, cold, syms, symord, strs, strord, bigs, bigord, quos, data, collect_bc_p, bvecs):
    if (k >= nworkers):
        mod2 = xa_cmod_upd(
            cmodp,
            _code,
            None,
            _cold,
            cold,
            _id,
            (id0 + ((nworkers + 1) * 10000000)),
            _lams,
            None,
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
        return [mod2, [pos, gtbl, acc], (xa_air_list_to_vec(reverse(bvecs)) if al_truthy(collect_bc_p) else None)]
    else:
        base_id = (id0 + ((k + 1) * 10000000))
        st = reverse(xa_sb_get_val(k, bmap))
        r = xa_comp_rt_stream_chunk_loop(st, base_id, xa_air_m4b_cmod_set_id(cmod_empty, base_id), vbase, pos, acc, gtbl, collect_bc_p, None, tmpl)
        mf = nth(0, r)
        pos1 = nth(1, r)
        cpad = xa_align32_pad(pos1)
        pos2 = al_wrap((pos1 + cpad))
        acc2 = xa_push_nops(cpad, nth(2, r))
        csyms = xa_cmod_xcmsymord(mf)
        cstrs = xa_cmod_xcmstrord(mf)
        cbigs = xa_cmod_xcmbigord(mf)
        return xa_comp_rt_stream_buckets(bmap, al_wrap((k + 1)), nworkers, id0, cmodp, cmod_empty, tmpl, vbase, pos2, nth(3, r), acc2, xa_append_fast(xa_cmod_xcmcold(mf), cold), (syms if (csyms is None) else xa_par_merge_intern_map(csyms, syms)), xa_append_fast(csyms, symord), (strs if (cstrs is None) else xa_par_merge_intern_map(cstrs, strs)), xa_append_fast(cstrs, strord), (bigs if (cbigs is None) else xa_par_merge_intern_map(cbigs, bigs)), xa_append_fast(cbigs, bigord), xa_append_fast(xa_cmod_xcmquos(mf), quos), xa_append_fast(xa_cmod_xcmdata(mf), data), collect_bc_p, (cons(nth(4, r), bvecs) if al_truthy(collect_bc_p) else bvecs))

# Fast template string-label definition decoder appending `(label . addr)` directly to `sdefs` (workers do not use `gtbl`).
def xa_comp_tmpl_defs(lut, s, i, end, dict_2, labels, pos, sdefs):
    if ((i >= end) or (not al_num_eq(al_at(s, i), 33))):
        return cons(i, sdefs)
    elif (al_wrap((i + 3)) > end):
        return xa_air_m4b_tmpl_corrupt()
    else:
        j = xa_comp_tmpl_skip_to_sp(s, al_wrap((i + 3)), end)
        g = al_at(dict_2, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))))
        label = (g if (labels is None) else (lambda h: (g if (h is None) else h))(xa_sb_get_val(g, labels)))
        addr = al_wrap((pos + xa_air_m4b_tmpl_num(s, al_wrap((i + 3)), j)))
        return xa_comp_tmpl_defs(lut, s, al_wrap((j + 1)), end, dict_2, labels, pos, cons(cons(label, addr), sdefs))

# Fast template code decoder handling fixed-width `@XX`/`#XX` tokens and single-pass base64 runs with zero `string-find` calls.
def xa_comp_tmpl_code(lut, s, i, end, sdict, pieces, pos, labels, acc):
    if (i >= end):
        return cons(pos, acc)
    else:
        c = al_at(s, i)
        if al_num_eq(c, 64):
            j = al_wrap((i + 3))
            if ((j <= end) and (al_num_eq(j, end) or al_num_eq(al_at(s, j), 32))):
                g = al_at(sdict, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))))
                label = (g if (labels is None) else (lambda h: (g if (h is None) else h))(xa_sb_get_val(g, labels)))
                next = al_wrap((pos + 4))
                return xa_comp_tmpl_code(lut, s, al_wrap((j + 1)), end, sdict, pieces, next, labels, cons(cons(label, next), acc))
            else:
                return xa_air_m4b_tmpl_corrupt()
        elif al_num_eq(c, 35):
            j = al_wrap((i + 3))
            if ((j <= end) and (al_num_eq(j, end) or al_num_eq(al_at(s, j), 32))):
                piece = al_at(pieces, xa_comp_tmpl_idx2(lut, s, al_wrap((i + 1))))
                return xa_comp_tmpl_code(lut, s, al_wrap((j + 1)), end, sdict, pieces, al_wrap((pos + head(piece))), labels, xa_rev_prepend(tail(piece), acc))
            else:
                return xa_air_m4b_tmpl_corrupt()
        else:
            r = xa_comp_tmpl_run_direct(lut, s, i, end, pos, acc)
            return xa_comp_tmpl_code(lut, s, nth(0, r), end, sdict, pieces, nth(1, r), labels, nth(2, r))

# Fast bit-identical template linker for RT chunks, threading `cur-id`, `pos`, and `acc` directly without dead `gtbl` updates.
def xa_comp_tmpl_link_fast(index, start, cur_id, mod, pos, acc, sdefs):
    sub = al_at(al_at(index, 0), (start & 15))
    s = al_at(sub, 0)
    dict_2 = al_at(sub, 1)
    pieces = al_at(sub, 2)
    lut = al_at(index, 4)
    off = (start >> 4)
    end = string_find(s, "\n", off)
    h = al_wrap((off + 3))
    hend = xa_comp_tmpl_skip_to_sp(s, h, end)
    kind = al_at(s, h)
    i0 = xa_air_m4b_tmpl_skip_deps(s, al_wrap((hend + 1)), end)
    c0 = (al_at(s, i0) if (i0 < end) else 0)
    has_ev = (al_bool(al_num_eq(c0, 36)) or (al_bool(al_num_eq(c0, 39)) or al_bool(al_num_eq(c0, 38))))
    ev = (
        xa_air_m4b_tmpl_events(lut, s, i0, end, dict_2, 1, xa_air_m4b_cmod_set_id(mod, cur_id), None)
        if al_truthy(has_ev)
        else None
    )
    i1 = (head(ev) if al_truthy(has_ev) else i0)
    m0 = (nth(1, ev) if al_truthy(has_ev) else mod)
    id1 = (xa_cmod_xcmid(m0) if al_truthy(has_ev) else cur_id)
    labels = (nth(2, ev) if al_truthy(has_ev) else None)
    next_id = (nth(3, ev) if al_truthy(has_ev) else 1)
    has_bc = (al_bool((i1 < end)) and al_bool(al_num_eq(al_at(s, i1), 37)))
    bc = (xa_air_m4b_tmpl_bclos(lut, s, i1, end, dict_2, None) if al_truthy(has_bc) else None)
    i2 = (head(bc) if al_truthy(has_bc) else i1)
    bclos = (tail(bc) if al_truthy(has_bc) else None)
    pad = xa_air_m4b_rt_align_pad(kind, mod, pos)
    pos1 = al_wrap((pos + pad))
    acc1 = (acc if al_num_eq(pad, 0) else xa_push_nops_raw(pad, acc))
    df = xa_comp_tmpl_defs(lut, s, i2, end, dict_2, labels, pos1, sdefs)
    i3 = head(df)
    has_dt = (al_bool((i3 < end)) and al_bool(al_num_eq(al_at(s, i3), 46)))
    dt = (xa_air_m4b_tmpl_data(lut, s, i3, end, dict_2, labels, m0) if al_truthy(has_dt) else None)
    i4 = (head(dt) if al_truthy(has_dt) else i3)
    m1 = (tail(dt) if al_truthy(has_dt) else m0)
    code = xa_comp_tmpl_code(lut, s, i4, end, dict_2, pieces, pos1, labels, acc1)
    gap = al_wrap((xa_air_m4b_tmpl_num(s, al_wrap((h + 1)), hend) - next_id))
    if (gap < 0):
        return xa_air_m4b_tmpl_corrupt()
    else:
        return [al_wrap((id1 + gap)), m1, head(code), tail(code), tail(df), bclos]

# Insert every alternate entry-point symbol from an `(entry name ...)` attribute into `acc`.
def xa_comp_rt_reg_entry_key_names(names, acc):
    if (names is None):
        return acc
    else:
        return xa_comp_rt_reg_entry_key_names(tail(names), xa_sb_put(str(head(names)), True, acc))

# Record alternate `(entry name ...)` labels from routine attributes as `name -> t` keys without allocating descriptor tuples.
def xa_comp_rt_reg_alias_keys(attrs, acc):
    if (attrs is None):
        return acc
    else:
        it = head(attrs)
        if (pairp(it) and al_equal(str(head(it)), "entry")):
            return xa_comp_rt_reg_alias_keys(tail(attrs), xa_comp_rt_reg_entry_key_names(tail(it), acc))
        else:
            return xa_comp_rt_reg_alias_keys(tail(attrs), acc)

# Single-pass walk over `xa-air-rt-full-merged-forms` extracting `(data rforms key-map)` without scanning `sigs` or arities.
def xa_comp_rt_full_fast_loop(forms, data_rev, rforms_rev, key_m):
    if (forms is None):
        return [reverse(data_rev), reverse(rforms_rev), xa_air_rt_add_tramp_lbls(key_m)]
    else:
        f = head(forms)
        if (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "data")):
            dr = xa_air_parse_data(f)
            if al_truthy(xa_air_err_p(dr)):
                raise RuntimeError(tail(dr))
            else:
                return xa_comp_rt_full_fast_loop(tail(forms), cons(tail(dr), data_rev), rforms_rev, key_m)
        elif (pairp(f) and al_equal(xa_air_rt_kw_str(head(f)), "routine")):
            hdr = xa_air_rt_parse_routine_hdr(f)
            nm = nth(0, hdr)
            km1 = xa_comp_rt_reg_alias_keys(nth(3, hdr), xa_sb_put(nm, True, key_m))
            return xa_comp_rt_full_fast_loop(tail(forms), data_rev, cons(f, rforms_rev), km1)
        else:
            raise RuntimeError("xa-air-rt: unknown module form")

# Fast replacement for `xa-air-rt-full-raw-and-lbl-map` returning `(data rforms nil key-map)` in one pass (sigs lazy).
def xa_comp_rt_full_fast():
    r = xa_comp_rt_full_fast_loop(xa_air_rt_full_merged_forms(), None, None, {})
    return [nth(0, r), nth(1, r), None, nth(2, r)]

# Resolve every routine (a raw form, or the name a template-selected runtime carries) to its template byte offset;
# returns nil if any routine lacks a template.
def xa_comp_rt_tmpl_starts(rforms, tmpl, mod, acc):
    if (rforms is None):
        return reverse(acc)
    else:
        f = head(rforms)
        st = xa_air_m4b_tmpl_find(tmpl, (f if stringp(f) else xa_air_rt_routine_name(f)), mod)
        if (st is None):
            return None
        else:
            return xa_comp_rt_tmpl_starts(tail(rforms), tmpl, mod, cons(st, acc))

# Link one slice of pre-resolved template start offsets into `(mod (pos nil acc) sdefs bclos)` without dead `gtbl` work.
def xa_comp_rt_tmpl_chunk_loop(starts, cur_id, mod, pos, acc, sdefs, collect_bc_p, bacc, tmpl):
    if (starts is None):
        return [
            xa_air_m4b_cmod_set_id(mod, cur_id),
            [pos, None, acc],
            sdefs,
            (reverse(bacc) if al_truthy(collect_bc_p) else None)
        ]
    else:
        res = xa_comp_tmpl_link_fast(tmpl, head(starts), cur_id, mod, pos, acc, sdefs)
        return xa_comp_rt_tmpl_chunk_loop(tail(starts), nth(0, res), nth(1, res), nth(2, res), nth(3, res), nth(4, res), collect_bc_p, (cons(nth(5, res), bacc) if al_truthy(collect_bc_p) else bacc), tmpl)

# Lean parallel worker linking a chunk of pre-resolved runtime template offsets into a packed 12-element chunk record.
def xa_comp_rt_par_tmpl_chunk(task):
    base_id = nth(0, task)
    chunk_starts = nth(1, task)
    mod1b = nth(2, task)
    tmpl = nth(3, task)
    collect_bc_p = nth(4, task)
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
    res = xa_comp_rt_tmpl_chunk_loop(chunk_starts, base_id, m0, 0, None, None, collect_bc_p, None, tmpl)
    mf = nth(0, res)
    csst = nth(1, res)
    cpos0 = head(csst)
    cpad = xa_align32_pad(cpos0)
    cpos = al_wrap((cpos0 + cpad))
    cacc = xa_push_nops(cpad, nth(2, csst))
    packed = xa_par_pack_cacc(cacc, 0, None, None)
    return [
        cpos,
        nth(0, packed),
        nth(1, packed),
        nth(2, packed),
        nth(2, res),
        xa_cmod_xcmcold(mf),
        xa_cmod_xcmsymord(mf),
        xa_cmod_xcmstrord(mf),
        xa_cmod_xcmbigord(mf),
        xa_cmod_xcmquos(mf),
        xa_cmod_xcmdata(mf),
        nth(3, res)
    ]

# Filter raw `(data lbl kind payload)` forms against `visited` (and optional `pal-m`), parsing only live records.
# local
def xa_comp_rt_live_from_forms(forms, pal_m, visited, check_ffi_p, acc, em):
    if (forms is None):
        return cons(acc, em)
    else:
        f = head(forms)
        lbl = (head(tail(f)) if (pairp(f) and pairp(tail(f))) else None)
        if (stringp(lbl) and
            (lbl in visited) and
            ((pal_m is None) or (not (lbl in pal_m))) and
            ((not al_truthy(check_ffi_p)) or
                (not al_truthy(xa_air_rt_pal_ffi_str_p(lbl))) or
                ("rt_ffi_trap_msg" in visited))):
            dr = xa_air_parse_data(f)
            if al_truthy(xa_air_err_p(dr)):
                raise RuntimeError(tail(dr))
            else:
                return xa_comp_rt_live_from_forms(tail(forms), pal_m, visited, check_ffi_p, cons(tail(dr), acc), map_put(em, lbl, True))
        else:
            return xa_comp_rt_live_from_forms(tail(forms), pal_m, visited, check_ffi_p, acc, em)

# Append a parsed `(lbl kind payload)` record onto `(acc . em)` when `lbl` is live in `visited`.
# local
def xa_comp_rt_add_raw(lbl, payload, visited, acc, em):
    if (lbl in visited):
        dr = xa_air_parse_data([sym("data"), lbl, "raw", payload])
        if al_truthy(xa_air_err_p(dr)):
            raise RuntimeError(tail(dr))
        else:
            return cons(cons(tail(dr), acc), map_put(em, lbl, True))
    else:
        return cons(acc, em)

# Scan `visited` keys once to collect `rt_d_*` labels and compute a bitmask of active optional runtime data groups.
# local
def xa_comp_rt_scan_visited(ks, gmask, rtds):
    if (ks is None):
        return cons(gmask, rtds)
    else:
        k = head(ks)
        if (not stringp(k)):
            return xa_comp_rt_scan_visited(tail(ks), gmask, rtds)
        elif al_equal(k, "rt_ffi_trap_msg"):
            return xa_comp_rt_scan_visited(tail(ks), (gmask | 32), rtds)
        elif al_truthy(string_eq_at(k, 0, "rt_d_")):
            m1 = ((gmask | 1) if (al_truthy(string_eq_at(k, 5, "w1n_")) or
                al_truthy(string_eq_at(k, 5, "ryu_")) or
                al_equal(k, "rt_d_digits100") or
                al_equal(k, "rt_d_f64_pow10") or
                al_equal(k, "rt_d_zero_str") or
                al_equal(k, "rt_d_nan") or
                al_equal(k, "rt_d_inf") or
                al_equal(k, "rt_d_neg_inf") or
                al_equal(k, "rt_d_pos_zero") or
                al_equal(k, "rt_d_neg_zero") or
                al_equal(k, "rt_d_msg_f64_int") or
                al_equal(k, "rt_d_msg_bits_f64")) else ((gmask | 2) if al_truthy(string_eq_at(k, 5, "w1s_")) else ((gmask | 4) if al_truthy(string_eq_at(k, 5, "w1f_")) else ((gmask | 8) if al_truthy(string_eq_at(k, 5, "w1u_")) else ((gmask | 16) if al_truthy(string_eq_at(k, 5, "w2p_")) else gmask)))))
            return xa_comp_rt_scan_visited(tail(ks), m1, cons(k, rtds))
        else:
            return xa_comp_rt_scan_visited(tail(ks), gmask, rtds)

# Materialize only the live `w1n` numeric runtime data records in exact `xa-air-rt-w1n-data` order.
# local
def xa_comp_rt_live_w1n(visited, acc, em):
    s0 = xa_comp_rt_live_from_forms([
        [
            sym("data"),
            "rt_d_msg_f64_int",
            "string",
            "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
        ],
        [
            sym("data"),
            "rt_d_msg_bits_f64",
            "string",
            "bits->f64 expects an integer from 0 to 18446744073709551615\n"
        ],
        [sym("data"), "rt_d_nan", "string", "nan"],
        [sym("data"), "rt_d_inf", "string", "inf"],
        [sym("data"), "rt_d_neg_inf", "string", "-inf"],
        [sym("data"), "rt_d_pos_zero", "string", "0.0"],
        [sym("data"), "rt_d_neg_zero", "string", "-0.0"],
        [sym("data"), "rt_d_zero_str", "string", "0"],
        [sym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"],
        [
            sym("data"),
            "rt_d_digits100",
            "string",
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
        ]
    ], None, visited, None, acc, em)
    s1 = (
        xa_comp_rt_add_raw("rt_d_w1n_i100_strs", xa_air_rt_w1n_i100_strs_rev(99, None), visited, head(s0), tail(s0))
        if ("rt_d_w1n_i100_strs" in visited)
        else s0
    )
    s2 = (
        xa_comp_rt_add_raw("rt_d_f64_pow10", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_f64_pow10_list(), None), visited, head(s1), tail(s1))
        if ("rt_d_f64_pow10" in visited)
        else s1
    )
    s3 = (
        xa_comp_rt_add_raw("rt_d_w1n_ryu_hot_pos", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, None, None), None), visited, head(s2), tail(s2))
        if ("rt_d_w1n_ryu_hot_pos" in visited)
        else s2
    )
    s4 = (
        xa_comp_rt_add_raw("rt_d_w1n_ryu_hot_inv", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, True, None), None), visited, head(s3), tail(s3))
        if ("rt_d_w1n_ryu_hot_inv" in visited)
        else s3
    )
    s5 = (
        xa_comp_rt_add_raw("rt_d_ryu_pow10_u64", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_pow10_u64_list(), None), visited, head(s4), tail(s4))
        if ("rt_d_ryu_pow10_u64" in visited)
        else s4
    )
    s6 = (
        xa_comp_rt_add_raw("rt_d_w1n_p5div", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5div_list(0, 1, 1, None), None), visited, head(s5), tail(s5))
        if ("rt_d_w1n_p5div" in visited)
        else s5
    )
    s7 = (
        xa_comp_rt_add_raw("rt_d_ryu_p5", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5_list_loop(26, 1, None), None), visited, head(s6), tail(s6))
        if ("rt_d_ryu_p5" in visited)
        else s6
    )
    s8 = (
        xa_comp_rt_add_raw("rt_d_ryu_bsp", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_bsp_list(), None), visited, head(s7), tail(s7))
        if ("rt_d_ryu_bsp" in visited)
        else s7
    )
    s9 = (
        xa_comp_rt_add_raw("rt_d_ryu_binv", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_binv_list(), None), visited, head(s8), tail(s8))
        if ("rt_d_ryu_binv" in visited)
        else s8
    )
    s10 = (
        xa_comp_rt_add_raw("rt_d_ryu_csp", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_csp_list(), None), visited, head(s9), tail(s9))
        if ("rt_d_ryu_csp" in visited)
        else s9
    )
    if ("rt_d_ryu_cinv" in visited):
        return xa_comp_rt_add_raw("rt_d_ryu_cinv", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_cinv_list(), None), visited, head(s10), tail(s10))
    else:
        return s10

# Materialize only the live `w1d` primary raw tables in exact `xa-air-rt-w1d-data` order.
# local
def xa_comp_rt_live_w1d_raws(visited, acc, em):
    s0 = (
        xa_comp_rt_add_raw("rt_d_empty_map_raw", [168, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0], visited, acc, em)
        if ("rt_d_empty_map_raw" in visited)
        else cons(acc, em)
    )
    s1 = (
        xa_comp_rt_add_raw("rt_d_byte_strs", xa_air_rt_w1d_byte_strs_rev(255, None), visited, head(s0), tail(s0))
        if ("rt_d_byte_strs" in visited)
        else s0
    )
    s2 = (
        xa_comp_rt_add_raw("rt_d_sha_h0", xa_air_rt_w1d_u32s_to_le([1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225]), visited, head(s1), tail(s1))
        if ("rt_d_sha_h0" in visited)
        else s1
    )
    s3 = (
        xa_comp_rt_add_raw("rt_d_sha_k", xa_air_rt_w1d_u32s_to_le(xa_rt_act_sha_k_list()), visited, head(s2), tail(s2))
        if ("rt_d_sha_k" in visited)
        else s2
    )
    s4 = (
        xa_comp_rt_add_raw("rt_d_sha_k64", xa_air_rt_w1d_u32s_to_u64_le(xa_rt_act_sha_k_list()), visited, head(s3), tail(s3))
        if ("rt_d_sha_k64" in visited)
        else s3
    )
    s5 = (
        xa_comp_rt_add_raw("rt_d_lut_ws", xa_air_rt_w1d_lut256_rev(255, [9, 10, 13, 32], None), visited, head(s4), tail(s4))
        if ("rt_d_lut_ws" in visited)
        else s4
    )
    s6 = (
        xa_comp_rt_add_raw("rt_d_lut_delim", xa_air_rt_w1d_lut256_rev(255, [9, 10, 13, 32, 34, 39, 40, 41, 44, 59, 96], None), visited, head(s5), tail(s5))
        if ("rt_d_lut_delim" in visited)
        else s5
    )
    s7 = (
        xa_comp_rt_add_raw("rt_d_simd_ws", xa_air_rt_w1d_splats32_rev([32, 13, 10, 9], None), visited, head(s6), tail(s6))
        if ("rt_d_simd_ws" in visited)
        else s6
    )
    s8 = (
        xa_comp_rt_add_raw("rt_d_simd_hmask", xa_air_rt_w1d_hmask_rev(32, None), visited, head(s7), tail(s7))
        if ("rt_d_simd_hmask" in visited)
        else s7
    )
    s9 = (
        xa_comp_rt_add_raw("rt_d_simd_delim", xa_air_rt_w1d_splats32_rev([96, 59, 44, 41, 40, 39, 34, 32, 13, 10, 9], None), visited, head(s8), tail(s8))
        if ("rt_d_simd_delim" in visited)
        else s8
    )
    s10 = (
        xa_comp_rt_add_raw("rt_d_simd_atom_k", xa_air_rt_w1d_splats32_rev([96, 59, 211], None), visited, head(s9), tail(s9))
        if ("rt_d_simd_atom_k" in visited)
        else s9
    )
    s11 = (
        xa_comp_rt_add_raw("rt_d_bit32", xa_air_rt_w1d_u32s_to_le(
            [
                1,
                2,
                4,
                8,
                16,
                32,
                64,
                128,
                256,
                512,
                1024,
                2048,
                4096,
                8192,
                16384,
                32768,
                65536,
                131072,
                262144,
                524288,
                1048576,
                2097152,
                4194304,
                8388608,
                16777216,
                33554432,
                67108864,
                134217728,
                268435456,
                536870912,
                1073741824,
                2147483648
            ]
        ), visited, head(s10), tail(s10))
        if ("rt_d_bit32" in visited)
        else s10
    )
    s12 = (
        xa_comp_rt_add_raw("rt_d_hmac_consts", [
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            128,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            3,
            0
        ], visited, head(s11), tail(s11))
        if ("rt_d_hmac_consts" in visited)
        else s11
    )
    s13 = (
        xa_comp_rt_add_raw("rt_d_crc32c_s8", xa_air_rt_w1d_crc32c_s8_bytes(), visited, head(s12), tail(s12))
        if ("rt_d_crc32c_s8" in visited)
        else s12
    )
    if ("rt_d_mask8_idx" in visited):
        return xa_comp_rt_add_raw("rt_d_mask8_idx", xa_air_rt_w1d_mask8_bytes(), visited, head(s13), tail(s13))
    else:
        return s13

# Materialize only the live `w1d` crypto/html sub-group data records in exact `xa-air-rt-w1d-data` order.
# local
def xa_comp_rt_live_w1d_subs(visited, acc, em):
    s0 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_html_data(), None, visited, None, acc, em)
        if ("rt_d_simd_html" in visited)
        else cons(acc, em)
    )
    s1 = xa_comp_rt_live_from_forms([
        [sym("data"), "rt_d_aead_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [sym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"],
        [sym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"],
        [sym("data"), "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"],
        [sym("data"), "rt_d_aes256_ecb_bad_key", "string", "AES-256-ECB: key must be 32 bytes\n"],
        [sym("data"), "rt_d_aes256_ecb_bad_blk", "string", "AES-256-ECB: block must be 16 bytes\n"],
        [sym("data"), "rt_d_aes128_dec_bad_key", "string", "AES-128-ECB-decrypt: key must be 16 bytes\n"],
        [sym("data"), "rt_d_aes128_dec_bad_blk", "string", "AES-128-ECB-decrypt: block must be 16 bytes\n"],
        [sym("data"), "rt_d_aes256_dec_bad_key", "string", "AES-256-ECB-decrypt: key must be 32 bytes\n"],
        [sym("data"), "rt_d_aes256_dec_bad_blk", "string", "AES-256-ECB-decrypt: block must be 16 bytes\n"],
        [sym("data"), "rt_d_aes128_cbc_bad_key", "string", "AES-128-CBC-MAC: key must be 16 bytes\n"],
        [sym("data"), "rt_d_aes128_cbc_bad_iv", "string", "AES-128-CBC-MAC: iv must be 16 bytes\n"],
        [
            sym("data"),
            "rt_d_aes128_cbc_bad_blks",
            "string",
            "AES-128-CBC-MAC: blocks length must be a multiple of 16 bytes\n"
        ],
        [sym("data"), "rt_d_aes128_ctr_bad_key", "string", "AES-128-CTR32BE: key must be 16 bytes\n"],
        [sym("data"), "rt_d_aes128_ctr_bad_iv", "string", "AES-128-CTR32BE: iv must be 16 bytes\n"],
        [
            sym("data"),
            "rt_d_aead_too_long",
            "string",
            "AEAD: plaintext exceeds the per-nonce length limit\n"
        ],
        [sym("data"), "rt_d_aes_rcon", "raw", [1, 2, 4, 8, 16, 32, 64, 128, 27, 54, 0, 0, 0, 0, 0, 0]]
    ], None, visited, None, head(s0), tail(s0))
    s2 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_keccak_data(), None, visited, None, head(s1), tail(s1))
        if (("rt_d_keccak_rc" in visited) or
            ("rt_d_keccak_bad" in visited) or
            ("rt_d_pqc_hw_flags" in visited))
        else s1
    )
    s3 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_pq_data(), None, visited, None, head(s2), tail(s2))
        if (("rt_d_mldsa_zeta" in visited) or
            ("rt_d_mlkem_zeta" in visited) or
            ("rt_d_pq_ntt_aux" in visited) or
            ("rt_d_pq_mul_zeta" in visited) or
            ("rt_d_pq_ntt_bad" in visited) or
            ("rt_d_pq_mul_bad" in visited))
        else s2
    )
    s4 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_sha512_data(), None, visited, None, head(s3), tail(s3))
        if (("rt_d_sha512_k" in visited) or
            ("rt_d_sha512_iv" in visited) or
            ("rt_d_sha384_iv" in visited) or
            ("rt_d_sha512_hw_flags" in visited))
        else s3
    )
    s5 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_ecc_data(), None, visited, None, head(s4), tail(s4))
        if (("rt_d_ecc_hw_flags" in visited) or ("rt_d_ecc_bad" in visited))
        else s4
    )
    s6 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_blake2b_data(), None, visited, None, head(s5), tail(s5))
        if (("rt_d_blake2b_iv" in visited) or ("rt_d_blake2b_bad" in visited))
        else s5
    )
    s7 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_sha1_data(), None, visited, None, head(s6), tail(s6))
        if ("rt_d_sha1_iv" in visited)
        else s6
    )
    s8 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_hmac_data(), None, visited, None, head(s7), tail(s7))
        if ("rt_d_hmac_sha256_bad_st" in visited)
        else s7
    )
    s9 = (
        xa_comp_rt_live_from_forms(xa_air_rt_w1d_modexp_data(), None, visited, None, head(s8), tail(s8))
        if (("rt_d_modexp_hw_flags" in visited) or ("rt_d_modexp_bad" in visited))
        else s8
    )
    if (("rt_d_sslot_hdr" in visited) or ("rt_d_sslot_bad" in visited)):
        return xa_comp_rt_live_from_forms(xa_air_rt_w1d_siv_data(), None, visited, None, head(s9), tail(s9))
    else:
        return s9

# Materialize only the live `w1d` data records in exact `xa-air-rt-w1d-data` order.
# local
def xa_comp_rt_live_w1d(visited, acc, em):
    s0 = xa_comp_rt_live_w1d_raws(visited, acc, em)
    s1 = xa_comp_rt_live_from_forms([
        [sym("data"), "rt_d_msg_not_map", "string", "Expected map\n"],
        [sym("data"), "rt_d_msg_not_slice", "string", "Expected slice\n"],
        [sym("data"), "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"],
        [
            sym("data"),
            "rt_d_msg_i32_rng",
            "string",
            "i32 element out of range (expected -2147483648..2147483647)\n"
        ],
        [sym("data"), "rt_d_msg_u8_rng", "string", "u8 element out of range (expected 0..255)\n"],
        [sym("data"), "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"],
        [sym("data"), "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"],
        [sym("data"), "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"],
        [sym("data"), "rt_d_msg_map_odd", "string", "map expects even number of key/value arguments\n"],
        [sym("data"), "rt_d_fmt_map_pfx", "string", "#<map:"],
        [sym("data"), "rt_d_fmt_pid_pfx", "string", "#<pid:"],
        [sym("data"), "rt_d_fmt_fut", "string", "#<future>"],
        [sym("data"), "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"],
        [sym("data"), "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"],
        [sym("data"), "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"],
        [sym("data"), "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"],
        [sym("data"), "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"],
        [sym("data"), "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "],
        [sym("data"), "rt_d_fmt_gt", "string", ">"],
        [sym("data"), "rt_d_fmt_squote", "string", "'"],
        [sym("data"), "rt_d_fmt_dotch", "string", "."],
        [sym("data"), "rt_d_fmt_bar", "string", "|"],
        [sym("data"), "rt_d_fmt_esc_nl", "string", "\\n"],
        [sym("data"), "rt_d_fmt_esc_tab", "string", "\\t"],
        [sym("data"), "rt_d_fmt_esc_cr", "string", "\\r"],
        [sym("data"), "rt_d_w1d_io", "string", "File I/O error\n"]
    ], None, visited, None, head(s0), tail(s0))
    return xa_comp_rt_live_w1d_subs(visited, head(s1), tail(s1))

# Verify every visited `rt_d_*` label (excluding static-dropped PAL labels) was accounted for by the lazy selector.
# local
def xa_comp_rt_rtds_complete_p(rtds, em, has_ffi_p):
    if (rtds is None):
        return True
    else:
        lbl = head(rtds)
        if ((lbl in em) or
            al_equal(lbl, "rt_d_sym_t") or
            al_truthy(string_eq_at(lbl, 0, "rt_d_lib_")) or
            ((not al_truthy(has_ffi_p)) and al_truthy(xa_air_rt_pal_ffi_str_p(lbl)))):
            return xa_comp_rt_rtds_complete_p(tail(rtds), em, has_ffi_p)
        else:
            return None

# Lazily materialize live static x86-64 portable data records in exact merged order, skipping dead Ryu/PQ/AEAD/CRC/PAL
# table generators and falling back automatically to the full walk if any unrecognized `rt_d_*` label appears.
def xa_comp_rt_live_data_select(visited):
    sc = xa_comp_rt_scan_visited(map_keys(visited), 0, None)
    gm = head(sc)
    rtds = tail(sc)
    s0 = xa_comp_rt_live_from_forms(xa_air_rt_core_data(), None, visited, None, None, {})
    s1 = (s0 if al_num_eq((gm & 1), 0) else xa_comp_rt_live_w1n(visited, head(s0), tail(s0)))
    s2 = xa_comp_rt_live_w1d(visited, head(s1), tail(s1))
    s3 = (
        s2
        if al_num_eq((gm & 2), 0)
        else xa_comp_rt_live_from_forms(xa_air_rt_w1s_data(), None, visited, None, head(s2), tail(s2))
    )
    s4 = (
        s3
        if al_num_eq((gm & 4), 0)
        else xa_comp_rt_live_from_forms(xa_air_rt_w1f_data(), None, visited, None, head(s3), tail(s3))
    )
    s5 = (
        s4
        if al_num_eq((gm & 8), 0)
        else xa_comp_rt_live_from_forms(xa_air_rt_w1u_data(), None, visited, None, head(s4), tail(s4))
    )
    s6 = xa_comp_rt_live_from_forms(xa_air_rt_w2s_data(), None, visited, None, head(s5), tail(s5))
    s7 = (
        s6
        if al_num_eq((gm & 16), 0)
        else xa_comp_rt_live_from_forms(xa_air_rt_w2p_data(), None, visited, None, head(s6), tail(s6))
    )
    has_ffi_p = al_bool((not al_num_eq((gm & 32), 0)))
    s8 = (
        (
            lambda pal:
                (
                    lambda pal_m:
                        xa_comp_rt_live_from_forms(pal, pal_m, visited, True, head(s7), tail(s7))
                )(xa_air_m4b_static_pal_labels(pal))
        )(xa_air_rt_pal_data())
        if al_truthy(has_ffi_p)
        else s7
    )
    if al_truthy(xa_comp_rt_rtds_complete_p(rtds, tail(s8), has_ffi_p)):
        return reverse(head(s8))
    else:
        pal = xa_air_rt_pal_data()
        return xa_air_rt_live_data_forms(
            xa_air_rt_full_data_forms_pal(pal),
            xa_air_m4b_static_pal_labels(pal),
            visited,
            None
        )

# Build a vector of lean template-only RT worker tasks from round-robin buckets of start offsets.
def xa_comp_rt_build_tmpl_tasks(bmap, k, nworkers, id0, id_step, cmodw, tmpl, collect_bc_p, acc):
    if (k >= nworkers):
        return xa_air_list_to_vec(reverse(acc))
    else:
        task = [(id0 + ((k + 1) * id_step)), reverse(xa_sb_get_val(k, bmap)), cmodw, tmpl, collect_bc_p]
        return xa_comp_rt_build_tmpl_tasks(bmap, al_wrap((k + 1)), nworkers, id0, id_step, cmodw, tmpl, collect_bc_p, cons(task, acc))

# Lower raw runtime routines and compile them like `xa-air-par-compile-fns` (identical code, IDs and chunking),
# preferring fast template-only workers when every routine hits the template table and falling back lazily otherwise.
# `rforms` holds raw forms or, from the template-only selection, routine names (mapped back to forms before lowering).
# Returns (cmod sst per-routine-bclo-lists-in-module-order); the lists are nil when `bclo-tbl` is nil.
def xa_air_par_lower_compile_rt(rforms, target_s, sigs, bclo_tbl, mod_data, fn_lbl_map, data_map, cmod, sst0, tmpl):
    n = xa_list_len(rforms)
    if ((n >= 1) and (xa_cmod_sandbox_p(cmod) is None)):
        cmodp = xa_air_preintern_data_loop(mod_data, cmod)
        nworkers = (8 if (n >= 48) else 1)
        id0 = xa_cmod_xcmid(cmodp)
        starts = xa_comp_rt_tmpl_starts(rforms, tmpl, cmodp, None)
        if (not (starts is None)):
            tmpl1 = xa_comp_tmpl_materialize_pieces(tmpl, starts)
            bmap = xa_air_rr_deal_loop(starts, 0, nworkers, {})
            pos0 = head(sst0)
            pad0 = xa_align32_pad(pos0)
            pos0a = al_wrap((pos0 + pad0))
            acc0a = xa_push_nops(pad0, nth(2, sst0))
            cmod_empty = xa_cmod_upd(
                cmodp,
                _code,
                None,
                _cold,
                None,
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
            collect_bc_p = al_bool((not (bclo_tbl is None)))
            sr = xa_comp_rt_stream_buckets(bmap, 0, nworkers, id0, cmodp, cmod_empty, tmpl1, 4194304, pos0a, nth(1, sst0), acc0a, xa_cmod_xcmcold(cmodp), xa_cmod_xcmsyms(cmodp), xa_cmod_xcmsymord(cmodp), xa_cmod_xcmstrs(cmodp), xa_cmod_xcmstrord(cmodp), xa_cmod_xcmbigs(cmodp), xa_cmod_xcmbigord(cmodp), xa_cmod_xcmquos(cmodp), xa_cmod_xcmdata(cmodp), collect_bc_p, None)
            return [
                nth(0, sr),
                nth(1, sr),
                (xa_air_rr_unchunk_loop(nth(2, sr), 0, n, nworkers, None) if al_truthy(collect_bc_p) else None)
            ]
        else:
            cmodw = xa_air_strip_cmod_worker(cmodp, xa_cmod_xcmprof(cmodp))
            tmpl_full = (None if (tmpl is None) else xa_comp_tmpl_materialize_all(tmpl))
            full_forms = xa_air_rt_full_merged_forms()
            sigs1 = (xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs()) if (sigs is None) else sigs)
            flm1 = (
                xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, {}))
                if (sigs is None)
                else fn_lbl_map
            )
            dm1 = (xa_be_x64_build_data_map_loop(mod_data, {}) if (data_map is None) else data_map)
            tasks = xa_air_split_chunks_rr(xa_air_rt_named_forms(rforms), nworkers, id0, 10000000, cmodw, flm1, dm1, sigs1, [target_s, bclo_tbl, tmpl_full, xa_air_rt_fpre_table()])
            res_vec = (
                [xa_air_par_rt_lower_compile_chunk(al_at(tasks, 0))]
                if al_num_eq(nworkers, 1)
                else pmap_vec(xa_air_par_rt_lower_compile_chunk, tasks)
            )
            pos0 = head(sst0)
            pad0 = xa_align32_pad(pos0)
            pos0a = al_wrap((pos0 + pad0))
            acc0a = xa_push_nops(pad0, nth(2, sst0))
            mpr = xa_par_merge_chunks_opts(
                res_vec,
                0,
                cmodp,
                4194304,
                pos0a,
                nth(1, sst0),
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
            return [
                head(mpr),
                tail(mpr),
                (
                    None
                    if (bclo_tbl is None)
                    else xa_air_rr_unchunk_loop(xa_air_rr_chunk_vecs_loop(res_vec, 0, None), 0, n, nworkers, None)
                )
            ]
    else:
        full_forms = (xa_air_rt_full_merged_forms() if (sigs is None) else None)
        sigs1 = (xa_air_rt_scan_mod_sigs(full_forms, xa_air_rt_default_sigs()) if (sigs is None) else sigs)
        flm1 = (
            xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(full_forms, {}))
            if (sigs is None)
            else fn_lbl_map
        )
        dm1 = (xa_be_x64_build_data_map_loop(mod_data, {}) if (data_map is None) else data_map)
        res = xa_air_par_rt_lower_compile_loop(xa_air_rt_named_forms(rforms), target_s, sigs1, bclo_tbl, flm1, dm1, cmod, sst0, None, xa_air_ra_target_x64(), None, None)
        return [head(res), nth(1, res), nth(3, res)]

# Run AIR-H opt, optional AIR-H verification, H-to-L lowering, and AIR-L opt over one chunk of functions.
def xa_air_par_vhl_list(fns, data_kinds, vctx, acc):
    if (fns is None):
        return reverse(acc)
    else:
        afn1 = xa_air_opt_h_fn_dk(head(fns), data_kinds)
        _vr1 = (
            None
            if (vctx is None)
            else (
                lambda vr:
                    (raise_err(xa_air_drv_join_errs(nth(1, vr), "")) if (head(vr) is None) else None)
            )(xa_air_v_verify_fn_opts(afn1, nth(0, vctx), nth(1, vctx), nth(2, vctx), None))
        )
        afn2 = xa_air_h2l_fn_with_data(afn1, data_kinds)
        afn3 = xa_air_opt_l_fn(afn2)
        return xa_air_par_vhl_list(tail(fns), data_kinds, vctx, cons(afn3, acc))

# Partition `items` evenly across `nworkers` tasks with disjoint base IDs for `pmap-vec` execution.
def xa_air_split_chunks_loop(items, k, nworkers, q, r, id0, id_step, a1, a2, a3, a4, a5, acc):
    if (k >= nworkers):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ck = (q + (1 if (k < r) else 0))
        pr = xa_take_drop(items, ck, None)
        task = [(id0 + ((k + 1) * id_step)), head(pr), a1, a2, a3, a4, a5]
        return xa_air_split_chunks_loop(tail(pr), (k + 1), nworkers, q, r, id0, id_step, a1, a2, a3, a4, a5, cons(task, acc))

# Parallel worker lowering one slice of scanned top-level definitions into AIR-H functions and module data.
def xa_air_par_lower_chunk(task):
    base_did = nth(0, task)
    chunk_defs = nth(1, task)
    fn_sigs = nth(2, task)
    top_fn = nth(3, task)
    pure_clo_p = nth(4, task)
    st0 = xa_air_l_mk_st(fn_sigs, {}, None, base_did)
    st0a = xa_air_l_st_set_opts(st0, pure_clo_p, None, None, top_fn)
    return xa_air_l_lower_defs_loop(chunk_defs, st0a, None)

# Merge parallel lowering worker results into flat `(funcs . data)` lists, propagating any worker error.
def xa_air_merge_lower_chunks(res_vec, idx, facc_rev, dacc_rev):
    if (idx >= al_len(res_vec)):
        return cons(reverse(facc_rev), reverse(dacc_rev))
    else:
        cr = al_at(res_vec, idx)
        if al_truthy(xa_air_err_p(cr)):
            raise RuntimeError(tail(cr))
        else:
            payload = tail(cr)
            return xa_air_merge_lower_chunks(res_vec, al_wrap((idx + 1)), xa_rev_prepend(head(payload), facc_rev), xa_rev_prepend(tail(payload), dacc_rev))

# Predicate recognizing the synthetic `top-fn` or its non-user-defined lifted lambdas so they emit after `xa_init_program`.
def xa_air_top_fn_p(fname, top_fn, funs):
    return (
        True
        if al_equal(fname, top_fn)
        else (
            (
                lambda pfx:
                    (
                        lambda pl:
                            (al_bool((al_len(fname) >= pl)) and al_equal(al_sub(fname, 0, pl), pfx))
                    )(al_len(pfx))
            )(("__air_lam_" + (top_fn + "_")))
            if (xa_sb_get(fname, funs) is None)
            else None
        )
    )

# Partition lowered AIR functions into `(non-top . top)` lists so top-level init code sits past `xa_init_program`.
def xa_air_split_top_fn(funcs, top_fn, funs, non_acc, top_acc):
    if (funcs is None):
        return cons(reverse(non_acc), reverse(top_acc))
    else:
        afn = head(funcs)
        if (al_truthy(xa_air_top_fn_p(xa_air_fn_name(afn), top_fn, funs)) or
            al_equal(xa_air_fn_bt_owner(afn, funs), top_fn)):
            return xa_air_split_top_fn(tail(funcs), top_fn, funs, non_acc, cons(afn, top_acc))
        else:
            return xa_air_split_top_fn(tail(funcs), top_fn, funs, cons(afn, non_acc), top_acc)

# Partition scanned user def records into `(non-top . top)` for fused parallel AIR compilation.
def xa_air_split_top_defs(defs, top_fn, non_acc, top_acc):
    if (defs is None):
        return cons(reverse(non_acc), reverse(top_acc))
    else:
        d = head(defs)
        if al_equal(nth(0, d), top_fn):
            return xa_air_split_top_defs(tail(defs), top_fn, non_acc, cons(d, top_acc))
        else:
            return xa_air_split_top_defs(tail(defs), top_fn, cons(d, non_acc), top_acc)

# Compile separated top-init AIR functions to peepholed x86-64 IR while accumulating their interned constants in `cmod`.
def xa_air_compile_top_irs(funcs, fn_lbl_map, data_map, cmod, fast_ra_p, acc):
    if (funcs is None):
        return cons(cmod, reverse(acc))
    else:
        res = xa_be_x64_compile_fn_opts(
            head(funcs),
            fn_lbl_map,
            data_map,
            cmod,
            fast_ra_p,
            al_bool((not (xa_cmod_sandbox_p(cmod) is None)))
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            payload = tail(res)
            ir_list = nth(0, payload)
            new_cmod = nth(1, payload)
            return xa_air_compile_top_irs(tail(funcs), fn_lbl_map, data_map, xa_cmod_upd(new_cmod, _code, None), fast_ra_p, cons(xa_peephole_for_mod(ir_list, new_cmod), acc))

# Stream a list of compiled x86-64 IR functions into the ELF stream state `sst`.
def xa_air_stream_irs(irs, sst):
    if (irs is None):
        return sst
    else:
        return xa_air_stream_irs(tail(irs), xa_stream_add_fn_ir(head(irs), 4194304, sst))

# Merge a fused worker chunk's interned symbols, strings, bigints, quotes, and cold/data items into `mod`.
def xa_air_merge_chunk_cmod(cres, mod):
    csyms = nth(6, cres)
    cstrs = nth(7, cres)
    cbigs = nth(8, cres)
    return xa_cmod_upd(
        mod,
        _code,
        None,
        _cold,
        xa_append_fast(nth(5, cres), xa_cmod_xcmcold(mod)),
        _id,
        (xa_cmod_xcmid(mod) + 10000000),
        _syms,
        xa_par_merge_intern_map(csyms, xa_cmod_xcmsyms(mod)),
        _symord,
        xa_append_fast(csyms, xa_cmod_xcmsymord(mod)),
        _strs,
        xa_par_merge_intern_map(cstrs, xa_cmod_xcmstrs(mod)),
        _strord,
        xa_append_fast(cstrs, xa_cmod_xcmstrord(mod)),
        _bigs,
        xa_par_merge_intern_map(cbigs, xa_cmod_xcmbigs(mod)),
        _bigord,
        xa_append_fast(cbigs, xa_cmod_xcmbigord(mod)),
        _quos,
        xa_append_fast(nth(9, cres), xa_cmod_xcmquos(mod)),
        _data,
        xa_append_fast(nth(10, cres), xa_cmod_xcmdata(mod)),
        _dbg,
        xa_dws_merge_dbg(xa_cmod_xcmdbg(mod), (nth(11, cres) if (xa_list_len(cres) > 11) else None))
    )

# Append a compiled worker chunk's aligned machine bytes and shifted symbol definitions onto `sst`.
def xa_air_append_chunk_code(cres, vbase, sst):
    pos0 = head(sst)
    pad0 = xa_align32_pad(pos0)
    pos0a = al_wrap((pos0 + pad0))
    acc0a = xa_push_nops(pad0, nth(2, sst))
    cpos = nth(0, cres)
    plen = nth(1, cres)
    pvec = nth(2, cres)
    rels = nth(3, cres)
    sdefs = nth(4, cres)
    cvbase = al_wrap((vbase + pos0a))
    gtbl1 = xa_par_shift_defs(sdefs, cvbase, nth(1, sst))
    acc1 = (acc0a if al_num_eq(plen, 0) else cons([pvec, plen, rels, cvbase], acc0a))
    return [al_wrap((pos0a + cpos)), gtbl1, acc1]

# Compile forms through the AIR AArch64 backend with full flags plus `--profile`, `--check-contracts`, and `--trace`.
# !caps: (!jit !io !try)
def xa_compile_air_a64_to_elf_full_prof(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn):
    return xa_be_a64_build_elf_from_air_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn)

# Compile forms through the AIR AArch64 backend into an AArch64 ELF64 binary with full option flags.
# !caps: (!jit !io !try)
def xa_compile_air_a64_to_elf_full(forms, caps_str, shk, pure, o2):
    return xa_be_a64_build_elf_from_air(forms, caps_str, shk, pure, o2)

# Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed AArch64 ELF64 binary.
# !caps: (!jit !io !try)
def xa_compile_air_a64_to_elf_o0(forms):
    return xa_be_a64_build_elf_from_cmod(
        xa_air_prep_cmod_opts(forms, "all", True, None, True, None, None, None, True),
        sym("o0")
    )

# Compile forms through the AIR AArch64 backend into a packed AArch64 ELF64 binary.
# !caps: (!jit !io !try)
def xa_compile_air_a64_to_elf_packed(forms):
    return xa_be_a64_compile_elf_packed(forms)

# Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed AArch64 ELF64 binary with actor stash ops admitted.
# !caps: (!jit !io !try)
def xa_compile_air_a64_to_elf_eval(forms):
    return xa_be_a64_compile_elf_eval(forms)

# Compile forms at `-O2` through the AIR AArch64 backend into a packed shaken AArch64 ELF64 binary.
# !caps: (!jit !io !try)
def xa_compile_air_a64_to_elf_o2(forms):
    return xa_compile_air_a64_to_elf_full(forms, "all", True, True, True)

# Compile forms through the AIR AArch64 backend and serialize the ELF64 binary to hex (string or chunk list).
# !caps: (!jit !io !try)
def xa_compile_air_a64_to_elf(forms):
    packed = xa_compile_air_a64_to_elf_packed(forms)
    return xa_chunks_to_hex_safe(tail(packed))

# Emit an 8-byte-aligned tagged static heap string object (header tag 16) for M4b runtime diagnostic messages.
def xa_air_m4b_data_tstr(lbl, sval, acc):
    slen = al_len(sval)
    rawlen = (17 + slen)
    pad8 = xa_align8_pad(rawlen)
    aligned = (rawlen + pad8)
    hdr = ((aligned * 256) + 16)
    zpad = (1 + pad8)
    return xa_asm(acc, align8(), label(lbl), quad_data(hdr), quad_data(slen), ascii(sval), zero_bytes(zpad))

# Emit static builtin closure objects (`rt_clo_*`) referenced by the program or runtime in M4b `.data`.
def xa_air_m4b_data_bclos(refs, tbl, acc):
    if (refs is None):
        return acc
    else:
        clbl = head(refs)
        hit = xa_sb_get(clbl, tbl)
        if (hit is None):
            return xa_air_m4b_data_bclos(tail(refs), tbl, acc)
        else:
            spec = tail(hit)
            flbl = nth(0, spec)
            arity = nth(1, spec)
            return xa_air_m4b_data_bclos(tail(refs), tbl, xa_rt_data_bclo(clbl, flbl, arity, acc))

# Emit a labeled 128-byte statically initialized default ExtBytesRegistry (abi_version=1, va_cap=512 MiB).
# local
def xa_air_m4b_data_eb_reg(acc):
    return xa_asm(
        acc,
        align8(),
        label("rt_ext_bytes_default_reg"),
        ascii("TYBTXE2R"),
        quad_data(549755813889),
        quad_data(0),
        quad_data(1),
        quad_data(1),
        quad_data(536870912),
        quad_data(0),
        zero_bytes(24),
        quad_data(1),
        zero_bytes(40)
    )

# Emit a labeled zero-initialized byte block of size `n` in M4b `.data`.
def xa_air_m4b_data_z(lbl, n, acc):
    return xa_asm(acc, label(lbl), zero_bytes(n))

# True when the kept runtime routine set `rt-names` retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
def xa_air_m4b_rt_shani_needed_p(rt_names):
    return (
        al_bool((not (xa_sb_has_p("rt_w1d_sha256_block", rt_names) is None))) or
        (
            al_bool((not (xa_sb_has_p("rt_w1d_sha_update", rt_names) is None))) or
            (
                al_bool((not (xa_sb_has_p("rt_sha256_raw", rt_names) is None))) or
                (
                    al_bool((not (xa_sb_has_p("rt_hmac_sha256_raw", rt_names) is None))) or
                    (
                        al_bool((not (xa_sb_has_p("rt_w1d_hmac_sha256_init_raw", rt_names) is None))) or
                        (
                            al_bool((not (xa_sb_has_p("rt_w1d_hmac_sha256_mac_raw", rt_names) is None))) or
                            (
                                al_bool((not (xa_sb_has_p("rt_w1d_sha256_midstate_raw", rt_names) is None))) or
                                al_bool((not (xa_sb_has_p("rt_w1d_sha256_from_mid_raw", rt_names) is None)))
                            )
                        )
                    )
                )
            )
        )
    )

# Emit all mutable runtime global scalars, spinlocks, actor/pool/networking state, and CLI option slots for M4b.
def xa_air_m4b_rt_data_scalars(acc):
    __th_1 = acc
    __th_2 = xa_rt_data_q("rt_cli_argc", 0, __th_1)
    __th_3 = xa_rt_data_q("rt_cli_argv", 0, __th_2)
    __th_4 = xa_rt_data_q("rt_cli_envp", 0, __th_3)
    __th_5 = xa_rt_data_q("rt_main_stk_limit", 0, __th_4)
    __th_6 = xa_rt_data_q("rt_const_frozen", 0, __th_5)
    __th_7 = xa_rt_data_q("rt_perm_lock", 0, __th_6)
    __th_8 = xa_rt_data_q("rt_perm_ptr", 0, __th_7)
    __th_9 = xa_rt_data_q("rt_perm_end", 0, __th_8)
    __th_10 = xa_rt_data_q("rt_sym_lock", 0, __th_9)
    __th_11 = xa_rt_data_q("rt_hash_seed", 0, __th_10)
    __th_12 = xa_rt_data_q("rt_semi_size", 33554432, __th_11)
    __th_13 = xa_rt_data_q("rt_multicore_active", 0, __th_12)
    __th_14 = xa_rt_data_q("rt_weak_swept", 0, __th_13)
    __th_15 = xa_rt_data_q("rt_node_id", 0, __th_14)
    __th_16 = xa_rt_data_q("rt_next_local_id", 2, __th_15)
    __th_17 = xa_rt_data_q("rt_ffi_handle_next_gen", 0, __th_16)
    __th_18 = xa_rt_data_q("rt_actor_lock", 0, __th_17)
    __th_19 = xa_rt_data_q("rt_mon_fl_lock", 0, __th_18)
    __th_20 = xa_rt_data_q("rt_mon_freelist", 0, __th_19)
    __th_21 = xa_rt_data_q("rt_msg_slab_lock", 0, __th_20)
    __th_22 = xa_rt_data_q("rt_msg_slab_head", 0, __th_21)
    __th_23 = xa_rt_data_q("rt_msg_slab_cnt", 0, __th_22)
    __th_24 = xa_rt_data_q("rt_xf_blk_lock", 0, __th_23)
    __th_25 = xa_air_m4b_data_z("rt_xf_blk_head", 40, __th_24)
    __th_26 = xa_air_m4b_data_z("rt_xf_blk_cnt", 40, __th_25)
    __th_27 = xa_rt_data_q("rt_dead_thr_lock", 0, __th_26)
    __th_28 = xa_rt_data_q("rt_dead_thr_head", 0, __th_27)
    __th_29 = xa_rt_data_q("rt_pool_lock", 0, __th_28)
    __th_30 = xa_rt_data_q("rt_pool_inited", 0, __th_29)
    __th_31 = xa_rt_data_q("rt_pool_nworkers", 0, __th_30)
    __th_32 = xa_rt_data_q("rt_pool_wake_seq", 0, __th_31)
    __th_33 = xa_rt_data_q("rt_pool_l0_lock", 0, __th_32)
    __th_34 = xa_rt_data_q("rt_pool_l0_job", 0, __th_33)
    __th_35 = xa_rt_data_q("rt_pool_l0_gen", 0, __th_34)
    __th_36 = xa_rt_data_q("rt_pool_l0_done", 0, __th_35)
    __th_37 = xa_rt_data_q("rt_pool_l0_scratch", 0, __th_36)
    __th_38 = xa_rt_data_q("rt_pool_l1_lock", 0, __th_37)
    __th_39 = xa_rt_data_q("rt_pool_l1_job", 0, __th_38)
    __th_40 = xa_rt_data_q("rt_pool_l1_done", 0, __th_39)
    __th_41 = xa_rt_data_q("rt_pool_l1_helpers", 0, __th_40)
    __th_42 = xa_rt_data_q("rt_pool_fut_lock", 0, __th_41)
    __th_43 = xa_rt_data_q("rt_pool_fut_ring", 0, __th_42)
    __th_44 = xa_rt_data_q("rt_pool_fut_head", 0, __th_43)
    __th_45 = xa_rt_data_q("rt_pool_fut_tail", 0, __th_44)
    __th_46 = xa_rt_data_q("rt_peer_lock", 0, __th_45)
    __th_47 = xa_rt_data_q("rt_listen_fd", -1, __th_46)
    __th_48 = xa_air_m4b_data_eb_reg(__th_47)
    __th_49 = xa_rt_data_q("rt_ext_bytes_reg_ptr", 0, __th_48)
    __th_50 = xa_rt_data_q("rt_ext_bytes_state", 0, __th_49)
    __th_51 = xa_rt_data_q("rt_mut_bytes_gen", 0, __th_50)
    __th_52 = xa_rt_data_q("rt_listen_port", 0, __th_51)
    __th_53 = xa_rt_data_q("rt_tcp_conn_cnt", 0, __th_52)
    __th_54 = xa_rt_data_q("rt_remote_pend", 0, __th_53)
    __th_55 = xa_rt_data_q("rt_cpend_next", 0, __th_54)
    __th_56 = xa_rt_data_q("rt_hs_next", 0, __th_55)
    __th_57 = xa_rt_data_q("rt_ux_fd_lock", 0, __th_56)
    __th_58 = xa_rt_data_q("rt_ux_fd_generation", 0, __th_57)
    __th_59 = xa_rt_data_q("rt_shm_generation", 0, __th_58)
    __th_60 = xa_rt_data_q("rt_proc_lock", 0, __th_59)
    __th_61 = xa_rt_data_q("rt_proc_generation", 0, __th_60)
    __th_62 = xa_rt_data_q("rt_rl_stdin_poison", 0, __th_61)
    __th_63 = xa_rt_data_q("rt_media_hw_flags", 0, __th_62)
    __th_64 = xa_rt_data_q("rt_opt_sbworker", 0, __th_63)
    __th_65 = xa_rt_data_q("m4b_opt_call_cstr", 0, __th_64)
    __th_66 = xa_rt_data_q("m4b_opt_out_cstr", 0, __th_65)
    __th_67 = xa_rt_data_q("m4b_opt_outelf_cstr", 0, __th_66)
    __th_68 = xa_rt_data_q("m4b_opt_outelfhex_cstr", 0, __th_67)
    __th_69 = xa_rt_data_q("m4b_opt_jit_cstr", 0, __th_68)
    __th_70 = xa_rt_data_q("m4b_opt_bench", 0, __th_69)
    __th_71 = xa_rt_data_q("m4b_opt_gcstats", 0, __th_70)
    __th_72 = xa_rt_data_q("m4b_opt_raw", 0, __th_71)
    __th_73 = xa_rt_data_q("m4b_opt_fmtprog", 0, __th_72)
    __th_74 = xa_rt_data_q("m4b_opt_profile", 0, __th_73)
    __th_75 = xa_rt_data_q("m4b_opt_profjson", 0, __th_74)
    __th_76 = xa_rt_data_q("m4b_opt_compd", 0, __th_75)
    __th_77 = xa_rt_data_q("m4b_opt_rinit", 0, __th_76)
    __th_78 = xa_rt_data_q("m4b_opt_rstep", 0, __th_77)
    __th_79 = xa_rt_data_q("m4b_opt_rreply", 0, __th_78)
    __th_80 = xa_rt_data_q("m4b_opt_tsep", 0, __th_79)
    __th_81 = xa_rt_data_q("m4b_opt_sfile", 0, __th_80)
    __th_82 = xa_air_m4b_rt_data_fpx_flags(__th_81)
    __th_83 = xa_rt_data_q("rt_has_sha_ni", 0, __th_82)
    __th_84 = xa_rt_data_q("rt_has_sse42", 0, __th_83)
    __th_85 = xa_rt_data_q("rt_nur_rsv_base", 0, __th_84)
    __th_86 = xa_rt_data_q("rt_nur_rsv_end", 0, __th_85)
    return xa_rt_data_q("rt_arena_epoch_gen", 0, __th_86)

# Pack byte-addressed CLI C strings without inter-string padding; tagged diagnostics still self-align.
def xa_air_m4b_rt_data_cstrs(acc):
    __th_1 = acc
    __th_2 = xa_rt_data_packed_cstr("m4b_str_t_raw", "t", __th_1)
    __th_3 = xa_rt_data_packed_cstr("m4b_str_ok_raw", "ok", __th_2)
    __th_4 = xa_rt_data_packed_cstr("m4b_str_err_raw", "err", __th_3)
    __th_5 = xa_rt_data_packed_cstr("m4b_cstr_xa_cli_main", "xa-cli-main", __th_4)
    __th_6 = xa_rt_data_packed_cstr(
        "m4b_msg_init_oom",
        "Out of memory: cannot map the GC heap (try a smaller --gc-size)\n",
        __th_5
    )
    __th_7 = xa_rt_data_packed_cstr("m4b_fl_dashdash", "--", __th_6)
    __th_8 = xa_rt_data_packed_cstr("m4b_fl_gcsize", "--gc-size", __th_7)
    __th_9 = xa_rt_data_packed_cstr("m4b_fl_gcthresh", "--gc-thresh", __th_8)
    __th_10 = xa_rt_data_packed_cstr("m4b_fl_gcs", "-s", __th_9)
    __th_11 = xa_rt_data_packed_cstr("m4b_fl_sbworker", "--sandbox-worker", __th_10)
    __th_12 = xa_rt_data_packed_cstr("m4b_fl_call", "--call", __th_11)
    __th_13 = xa_rt_data_packed_cstr("m4b_fl_arg", "--arg", __th_12)
    __th_14 = xa_rt_data_packed_cstr("m4b_fl_intarg", "--int-arg", __th_13)
    __th_15 = xa_rt_data_packed_cstr("m4b_fl_args", "--args", __th_14)
    __th_16 = xa_rt_data_packed_cstr("m4b_fl_filearg", "--file-arg", __th_15)
    __th_17 = xa_rt_data_packed_cstr("m4b_fl_filearg2", "--file-arg2", __th_16)
    __th_18 = xa_rt_data_packed_cstr("m4b_fl_alnfilearg", "--aln-file-arg", __th_17)
    __th_19 = xa_rt_data_packed_cstr("m4b_fl_alnmanifest", "--aln-manifest", __th_18)
    __th_20 = xa_rt_data_packed_cstr("m4b_fl_out", "--out", __th_19)
    __th_21 = xa_rt_data_packed_cstr("m4b_fl_outelf", "--out-elf", __th_20)
    __th_22 = xa_rt_data_packed_cstr("m4b_fl_outelfhex", "--out-elf-hex", __th_21)
    __th_23 = xa_rt_data_packed_cstr("m4b_fl_jitaln", "--jit-aln", __th_22)
    __th_24 = xa_rt_data_packed_cstr("m4b_fl_bench", "--bench", __th_23)
    __th_25 = xa_rt_data_packed_cstr("m4b_fl_gcstats", "--gc-stats", __th_24)
    __th_26 = xa_rt_data_packed_cstr("m4b_fl_raw", "--raw", __th_25)
    __th_27 = xa_rt_data_packed_cstr("m4b_fl_fmtprog", "--format-program", __th_26)
    __th_28 = xa_rt_data_packed_cstr("m4b_fl_profile", "--profile", __th_27)
    __th_29 = xa_rt_data_packed_cstr("m4b_fl_profjson", "--profile-json", __th_28)
    __th_30 = xa_rt_data_packed_cstr("m4b_fl_compd", "--compile-daemon", __th_29)
    __th_31 = xa_rt_data_packed_cstr("m4b_fl_rinit", "--repl-init", __th_30)
    __th_32 = xa_rt_data_packed_cstr("m4b_fl_rstep", "--repl-step", __th_31)
    __th_33 = xa_rt_data_packed_cstr("m4b_fl_rreply", "--repl-reply", __th_32)
    __th_34 = xa_rt_data_packed_cstr("m4b_fl_tsep", "--turn-sep", __th_33)
    __th_35 = xa_rt_data_packed_cstr("m4b_fl_sfile", "--script-file", __th_34)
    __th_36 = xa_rt_data_packed_cstr("m4b_env_no_shani", "ALIEN_NO_SHA_NI=", __th_35)
    __th_37 = xa_rt_data_packed_cstr("m4b_env_force_no_fma3", "ALIEN_FORCE_NO_FMA3=1", __th_36)
    __th_38 = xa_rt_data_packed_cstr("m4b_env_force_no_f16c", "ALIEN_FORCE_NO_F16C=1", __th_37)
    __th_39 = xa_rt_data_packed_cstr("m4b_env_no_avx2", "ALIEN_NO_AVX2=1", __th_38)
    __th_40 = xa_rt_data_packed_cstr("m4b_env_no_sse41", "ALIEN_NO_SSE41=1", __th_39)
    __th_41 = xa_rt_data_packed_cstr("m4b_env_no_avx512", "ALIEN_NO_AVX512=1", __th_40)
    __th_42 = xa_air_m4b_data_tstr("m4b_msg_bad_try", "xa-try expects a 0-arg function\n", __th_41)
    __th_43 = xa_air_m4b_data_tstr("m4b_msg_sb_try", "xa-try is not available inside a sandbox", __th_42)
    __th_44 = xa_air_m4b_data_tstr("m4b_msg_bad_ret", "return-val outside catch-return\n", __th_43)
    __th_45 = xa_air_m4b_data_tstr("m4b_msg_bad_call", "Unknown exported function\n", __th_44)
    __th_46 = xa_air_m4b_data_tstr("m4b_msg_bad_cli", "Invalid CLI option\n", __th_45)
    __th_47 = xa_air_m4b_data_tstr("m4b_msg_nl", "\n", __th_46)
    __th_48 = xa_air_m4b_data_tstr("m4b_msg_dot", ".", __th_47)
    __th_49 = xa_air_m4b_data_tstr("m4b_msg_bench_pfx", "BENCH_MS=", __th_48)
    __th_50 = xa_air_m4b_data_tstr("m4b_msg_gc_pfx", "GC_COLLECTIONS=", __th_49)
    __th_51 = xa_air_m4b_data_tstr("m4b_msg_gc_peak", " PEAK_LIVE=", __th_50)
    __th_52 = xa_air_m4b_data_tstr("m4b_msg_gc_alloc", " ALLOC_BYTES=", __th_51)
    __th_53 = xa_air_m4b_data_tstr("m4b_msg_gc_minor", " MINOR=", __th_52)
    __th_54 = xa_air_m4b_data_tstr("m4b_msg_gc_major", " MAJOR=", __th_53)
    return xa_air_m4b_data_tstr("m4b_msg_gc_wswept", " WEAK_SWEPT=", __th_54)

# Reserve adjacent, independently addressable, file-backed feature flag words.
# local
def xa_air_m4b_rt_data_fpx_flags(acc):
    __th_1 = acc
    __th_2 = xa_rt_data_q("rt_has_avx2_fma", 0, __th_1)
    __th_3 = xa_rt_data_q("rt_has_f16c", 0, __th_2)
    __th_4 = xa_rt_data_q("rt_has_sse41", 0, __th_3)
    return xa_rt_data_q("rt_has_avx512vl_dq", 0, __th_4)

# Emit `m4b_detect_avx512vl_dq()`: sets `rt_has_avx512vl_dq` to 1 when `rt_has_avx2_fma != 0`, OSXSAVE+XGETBV(0)
# enables XMM/YMM/opmask/ZMM state (`0xE6`), CPUID.7.0:EBX has AVX512F+DQ+VL, and `ALIEN_NO_AVX512=1` is absent.
def xa_rt_detect_avx512_onto(acc):
    return xa_asm(
        acc,
        label("m4b_detect_avx512vl_dq"),
        mov_rrip(0, "rt_has_avx2_fma"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_a512_dn"),
        push(3),
        xor_rr(1, 1),
        xgetbv(),
        and_ri(0, 230),
        cmp_ri(0, 230),
        jcc_s("ne", ".Lm4b_a512_pop"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        shr_ri(3, 16),
        and_ri(3, 32771),
        cmp_ri(3, 32771),
        jcc_s("ne", ".Lm4b_a512_pop"),
        pop(3),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc_s("e", ".Lm4b_a512_ok"),
        label(".Lm4b_a512_lp"),
        mov_rm(7, 8, 0),
        cmp_ri(7, 0),
        jcc_s("e", ".Lm4b_a512_ok"),
        add_ri(8, 8),
        lea_rip(6, "m4b_env_no_avx512"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_a512_lp"),
        ret(),
        label(".Lm4b_a512_pop"),
        pop(3),
        ret(),
        label(".Lm4b_a512_ok"),
        mov_ri(0, 1),
        mov_ripr("rt_has_avx512vl_dq", 0),
        label(".Lm4b_a512_dn"),
        ret()
    )

# Emit optional startup feature-detector calls encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
def xa_rt_detect_calls_onto(det_m, acc):
    m = (3 if al_eq(det_m, True) else (det_m if numberp(det_m) else 0))
    a1 = (xa_asm(acc, call("m4b_detect_sse41")) if (not al_num_eq((m & 1), 0)) else acc)
    if (not al_num_eq((m & 2), 0)):
        return xa_asm(a1, call("m4b_detect_avx512vl_dq"))
    else:
        return a1

# Emit optional startup feature-detector helper bodies encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
def xa_rt_detect_defs_onto(det_m, acc):
    m = (3 if al_eq(det_m, True) else (det_m if numberp(det_m) else 0))
    a1 = (xa_rt_detect_sse41_onto(acc) if (not al_num_eq((m & 1), 0)) else acc)
    if (not al_num_eq((m & 2), 0)):
        return xa_rt_detect_avx512_onto(a1)
    else:
        return a1

# Emit `m4b_detect_sse41()`: sets `rt_has_sse41` to 1 when CPUID.1:ECX bit 19 (SSE4.1) is set and
# `ALIEN_NO_SSE41=1` is absent from `rt_cli_envp`, else leaves 0 (SSE2 fallback). Preserves rbx.
def xa_rt_detect_sse41_onto(acc):
    return xa_asm(
        acc,
        label("m4b_detect_sse41"),
        push(3),
        mov_ri(0, 1),
        cpuid(),
        pop(3),
        test_ri(1, 524288),
        jcc_s("e", ".Lm4b_s41_dn"),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc_s("e", ".Lm4b_s41_ok"),
        label(".Lm4b_s41_lp"),
        mov_rm(7, 8, 0),
        cmp_ri(7, 0),
        jcc_s("e", ".Lm4b_s41_ok"),
        add_ri(8, 8),
        lea_rip(6, "m4b_env_no_sse41"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_s41_lp"),
        ret(),
        label(".Lm4b_s41_ok"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sse41", 0),
        label(".Lm4b_s41_dn"),
        ret()
    )

# Emit `rt_x64_detect_sse41()`: probe CPUID.1:ECX bit 19 (SSE4.1) for C-hosted `--out-obj`/`--lib` binaries, plus
# `rt_x64_detect_sha_ni()`: store 1 into `rt_has_sha_ni` when SSSE3 + SSE4.1 (CPUID.1:ECX bits 9, 19) and SHA
# (CPUID.7.0:EBX bit 29) are all set, the static-ELF `m4b_detect_cpu_features` test. Both preserve rbx.
def xa_rt_x64_detect_sse41_onto(acc):
    return xa_asm(
        acc,
        label("rt_x64_detect_sse41"),
        push(3),
        mov_ri(0, 0),
        cpuid(),
        cmp_ri(0, 1),
        jcc("b", ".Lrt_det_sse41_done"),
        mov_ri(0, 1),
        cpuid(),
        test_ri(1, 524288),
        jcc("e", ".Lrt_det_sse41_done"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sse41", 0),
        label(".Lrt_det_sse41_done"),
        pop(3),
        ret(),
        label("rt_x64_detect_sha_ni"),
        push(3),
        mov_ri(0, 0),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", ".Lrt_det_shani_done"),
        mov_ri(0, 1),
        cpuid(),
        and_ri(1, 524800),
        cmp_ri(1, 524800),
        jcc("ne", ".Lrt_det_shani_done"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        test_ri(3, 536870912),
        jcc("e", ".Lrt_det_shani_done"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sha_ni", 0),
        label(".Lrt_det_shani_done"),
        pop(3),
        ret()
    )

# Emit NUL-terminated symbol-name C-strings (`rt_js_<idx>`) for the M4b W^X JIT symbol table.
def xa_air_m4b_rt_jsym_strs(syms, idx, acc):
    if (syms is None):
        return acc
    else:
        return xa_air_m4b_rt_jsym_strs(tail(syms), (idx + 1), xa_rt_data_cstr(("rt_js_" + str(idx)), head(syms), acc))

# Emit `(name-ptr, symbol-addr)` entries terminated by `(0, 0)` for `rt_jit_symtab`.
def xa_air_m4b_rt_jsym_ents(syms, idx, acc):
    if (syms is None):
        return xa_asm(acc, quad_data(0), quad_data(0))
    else:
        lbl = ("rt_js_" + str(idx))
        return xa_asm(acc, quad_label(lbl), quad_label(head(syms)), xa_air_m4b_rt_jsym_ents(tail(syms), (idx + 1)))

# Emit the `rt_jit_symtab` lookup table: an `__xa_arch_x64_air` sentinel entry (routing `xa-jit-compile` to the
# AIR x86-64 JIT) then `(name-ptr, addr)` entries for every linkable M4b runtime symbol.
def xa_air_m4b_rt_symtab_onto(jit_syms, acc):
    if (jit_syms is None):
        return xa_asm(acc, align8(), label("rt_jit_symtab"), quad_data(0), quad_data(0))
    else:
        acc1 = xa_asm(acc, label("rt_js_arch"), ascii("__xa_arch_x64_air"), zero_bytes(1), align8())
        __th_1 = acc1
        __th_2 = xa_air_m4b_rt_jsym_strs(jit_syms, 0, __th_1)
        __th_3 = xa_asm_lbl("rt_jit_symtab", __th_2)
        __th_4 = xa_op1("quad-label", "rt_js_arch", __th_3)
        __th_5 = xa_op1("quad-data", 1, __th_4)
        return xa_air_m4b_rt_jsym_ents(jit_syms, 0, __th_5)

# Emit a bare label pseudo-instruction `(0 nm)` onto an IR accumulator (pipeline helper).
def xa_asm_lbl(nm, acc):
    return cons([0, nm], acc)

# Record all string-named label definitions from an IR data list into an assembler label table.
def xa_air_m4b_collect_data_lbls(xs, tbl):
    if (xs is None):
        return tbl
    else:
        f = head(xs)
        if (pairp(f) and al_equal(head(f), 0) and stringp(nth(1, f))):
            return xa_air_m4b_collect_data_lbls(tail(xs), xa_lbl_put(nth(1, f), True, tbl))
        else:
            return xa_air_m4b_collect_data_lbls(tail(xs), tbl)

# Collect target label names from a packed chunk's deferred relocation list `rels` into map `m`.
# local
def xa_air_m4b_collect_rels_lbls(rels, m):
    if (rels is None):
        return m
    else:
        lbl = head(tail(head(rels)))
        return xa_air_m4b_collect_rels_lbls(tail(rels), (xa_sb_put(lbl, True, m) if stringp(lbl) else m))

# Collect all label names referenced by streaming x86-64 code accumulator `codeacc` into map `m`.
def xa_air_m4b_collect_codeacc_lbls(codeacc, m):
    if (codeacc is None):
        return m
    else:
        el = head(codeacc)
        if pairp(el):
            lbl = head(el)
            return xa_air_m4b_collect_codeacc_lbls(tail(codeacc), (xa_sb_put(lbl, True, m) if stringp(lbl) else m))
        elif vecp(el):
            return xa_air_m4b_collect_codeacc_lbls(tail(codeacc), xa_air_m4b_collect_rels_lbls(al_at(el, 2), m))
        else:
            return xa_air_m4b_collect_codeacc_lbls(tail(codeacc), m)

# Collect all label names referenced by user data quad-label entries in `udata` into map `m`.
def xa_air_m4b_collect_udata_lbls(udata, m):
    if (udata is None):
        return m
    else:
        it = head(udata)
        if (pairp(it) and
            (al_equal(head(it), 47) or al_equal(head(it), "quad-label")) and
            stringp(nth(1, it))):
            return xa_air_m4b_collect_udata_lbls(tail(udata), xa_sb_put(nth(1, it), True, m))
        else:
            return xa_air_m4b_collect_udata_lbls(tail(udata), m)

# True when runtime `.data` label `nm` must be retained for `live-lbls` (referenced, zero-file-byte BSS buffer,
# `rt_clo_*`, or `rt_jit_symtab`).
# local
def xa_air_m4b_rt_data_keep_lbl_p(nm, live_lbls):
    return al_or(
        xa_sb_has_p(nm, live_lbls),
        lambda: al_or(
            xa_rt_bss_buffer_p(nm),
            lambda: (
                al_equal(nm, "rt_jit_symtab") or
                (al_bool((al_len(nm) >= 7)) and al_equal(al_sub(nm, 0, 7), "rt_clo_"))
            )
        )
    )

# Merge an incoming alignment directive `it` onto `pend-align`, keeping the stricter alignment (`51` > `50`).
# local
def xa_air_m4b_merge_align(pend_align, it):
    if ((not (pend_align is None)) and al_equal(head(pend_align), 51)):
        return pend_align
    else:
        return it

# Shake canonical M4b runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
# the GC root range (`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size` anchor block
# (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
# local
def xa_air_m4b_shake_rt_data_loop(xs, live_lbls, pin, keep, pend_align, acc):
    if (xs is None):
        return reverse(acc)
    else:
        it = head(xs)
        op = (head(it) if pairp(it) else None)
        if (al_equal(op, 50) or al_equal(op, 51)):
            if (not (pin is None)):
                return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, pin, keep, None, cons(it, acc))
            else:
                return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, keep, xa_air_m4b_merge_align(pend_align, it), acc)
        elif al_equal(op, 0):
            nm = nth(1, it)
            acc_a = (acc if (pend_align is None) else cons(pend_align, acc))
            if al_eq(pin, sym("roots")):
                if al_equal(nm, "rt_static_roots_end"):
                    return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, cons(it, acc_a))
                else:
                    return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), True, None, cons(it, acc_a))
            elif al_eq(pin, sym("semi")):
                if al_equal(nm, "rt_peer_lock"):
                    return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, True, None, cons(it, acc_a))
                else:
                    return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), True, None, cons(it, acc_a))
            elif al_equal(nm, "rt_static_roots_start"):
                return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), True, None, cons(it, acc_a))
            elif al_equal(nm, "rt_cli_argc"):
                return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), True, None, cons(it, acc_a))
            elif al_truthy(xa_air_m4b_rt_data_keep_lbl_p(nm, live_lbls)):
                return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, True, None, cons(it, acc_a))
            else:
                return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, acc)
        elif al_truthy(keep):
            return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, pin, True, pend_align, cons(it, acc))
        else:
            return xa_air_m4b_shake_rt_data_loop(tail(xs), live_lbls, pin, None, pend_align, acc)

# Assemble the complete M4b runtime `.data` section using a pre-built `bclo-tbl` (avoids rebuilding the closure table).
def xa_air_m4b_rt_data_opts_tbl(bclo_refs, jit_syms, bclo_tbl):
    __th_1 = xa_asm(
        None,
        align8(),
        label("rt_static_roots_start"),
        label("rt_val_t"),
        quad_data(7),
        label("rt_val_empty_str"),
        quad_data(7),
        label("rt_user_cli_list"),
        quad_data(7),
        label("rt_cli_call_args"),
        quad_data(7),
        label("rt_ffi_state_root"),
        quad_data(7),
        label("rt_static_roots_end"),
        label("rt_str_empty"),
        quad_data(6160),
        quad_data(0),
        quad_data(0),
        label("m4b_bench_ts0"),
        zero_bytes(16),
        label("m4b_bench_ts1"),
        zero_bytes(16),
        label("rt_sym_buckets"),
        zero_bytes(8),
        label("rt_actor_buckets"),
        zero_bytes(8192),
        label("rt_pool_l0_inline_job"),
        zero_bytes(2112),
        label("rt_pool_l1_inline_job"),
        zero_bytes(320),
        label("rt_peer_buckets"),
        zero_bytes(2048),
        label("rt_conn_pend"),
        zero_bytes(2048),
        label("rt_hs_slots"),
        zero_bytes(256),
        label("rt_unix_fd_tab"),
        zero_bytes(32768),
        label("rt_shm_tab"),
        zero_bytes(2048),
        label("rt_proc_tab"),
        zero_bytes(2048),
        label("rt_mmap_tab"),
        zero_bytes(8208),
        label("rt_uring_tab"),
        zero_bytes(8208),
        label("rt_slab_pool"),
        zero_bytes(536),
        align16(),
        label("m4b_shani_shuf"),
        xa_rt_act_emit_u32s_onto([66051, 67438087, 134810123, 202182159]),
        align16(),
        label("m4b_shani_k32"),
        xa_rt_act_emit_u32s_onto(xa_rt_act_sha_k_list()),
        align8()
    )
    __th_2 = xa_air_m4b_rt_data_scalars(__th_1)
    __th_3 = xa_air_m4b_rt_data_cstrs(__th_2)
    __th_4 = xa_air_m4b_data_bclos(bclo_refs, (xa_air_rt_bclo_table() if (bclo_tbl is None) else bclo_tbl), __th_3)
    __th_5 = xa_air_m4b_rt_symtab_onto(jit_syms, __th_4)
    return reverse(__th_5)

# Assemble the complete M4b runtime `.data` section: GC root ranges, hash buckets, scalars, strings, builtin closures, and JIT symtab.
def xa_air_m4b_rt_data_opts(bclo_refs, jit_syms):
    return xa_air_m4b_rt_data_opts_tbl(bclo_refs, jit_syms, None)

# Assemble M4b runtime `.data` shaken directly by `live-lbls` using a pre-built `bclo-tbl`.
def xa_air_m4b_rt_data_shaken_tbl(bclo_refs, jit_syms, live_lbls, bclo_tbl):
    base = xa_air_m4b_rt_data_opts_tbl(bclo_refs, jit_syms, bclo_tbl)
    if ((not (jit_syms is None)) or (live_lbls is None)):
        return base
    else:
        return xa_air_m4b_shake_rt_data_loop(base, live_lbls, None, None, None, None)

# Assemble M4b runtime `.data` shaken directly by referenced label map `live-lbls` (full unshaken layout for JIT
# hosts or when `live-lbls` is nil). Both the ELF linker and `xa-m4b-verify-grounding` feed identical label sets.
def xa_air_m4b_rt_data_shaken(bclo_refs, jit_syms, live_lbls):
    return xa_air_m4b_rt_data_shaken_tbl(bclo_refs, jit_syms, live_lbls, None)

# Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
# handle table, init error buffer) appended only to relocatable x86-64-linux objects: static zero-libc ELF binaries
# never reference them, and the 8 KiB Darwin futex table is never needed on Linux.
def xa_air_m4b_rt_data_pal():
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        xa_air_m4b_data_z("rt_lib_init_errbuf", 256, __th_14)
                                                                                                                )(xa_air_m4b_data_z("rt_lib_pool_thr", 128, __th_13))
                                                                                                        )(xa_rt_data_q("rt_has_fsgsbase", 0, __th_12))
                                                                                                )(xa_rt_data_q("rt_lib_orphan_msgs", 0, __th_11))
                                                                                        )(xa_rt_data_q("rt_pool_stop", 0, __th_10))
                                                                                )(xa_rt_data_q("rt_lib_stopping", 0, __th_9))
                                                                        )(xa_rt_data_q("rt_lib_thr_live", 0, __th_8))
                                                                )(xa_rt_data_q("rt_lib_tc_key", 0, __th_7))
                                                        )(xa_rt_data_q("rt_lib_tc_count", 0, __th_6))
                                                )(xa_rt_data_q("rt_lib_init_owner", 0, __th_5))
                                        )(xa_rt_data_q("rt_lib_err_active", 0, __th_4))
                                )(xa_rt_data_q("rt_lib_init_state", 0, __th_3))
                        )(xa_rt_data_q("rt_lib_lifecycle_lock", 0, __th_2))
                )(xa_rt_data_q("rt_perm_chunk_head", 0, __th_1))
        )(xa_asm(None, align8()))
    )

# PAL-only `.data` globals of a relocatable x86-64 object for target descriptor td: xa-air-m4b-rt-data-pal plus, on
# Windows, the 8 KiB rt_pal_futex_table that holds all Win32 PAL state (SRW locks, condition variables, fd table).
def xa_air_m4b_rt_data_pal_for(td):
    if ((not (td is None)) and al_truthy(xa_air_rt_target_windows_p(td))):
        return xa_append_fast(
            xa_air_m4b_rt_data_pal(),
            reverse(xa_air_m4b_data_z("rt_pal_futex_table", 8192, xa_asm(None, align8())))
        )
    else:
        return xa_air_m4b_rt_data_pal()

# Advance offset over one normalized data directive, returning the new byte offset.
# local
def xa_m4b_data_dir_next(ins, pos):
    op = head(ins)
    __xar_case_k = op
    if al_equal(__xar_case_k, 0):
        return pos
    elif al_equal(__xar_case_k, 46) or al_equal(__xar_case_k, 47):
        return al_wrap((pos + 8))
    elif al_equal(__xar_case_k, 48):
        return al_wrap((pos + al_len(head(tail(ins)))))
    elif al_equal(__xar_case_k, 49):
        return al_wrap((pos + head(tail(ins))))
    elif al_equal(__xar_case_k, 50):
        return al_wrap((pos + xa_align8_pad(pos)))
    else:
        if numberp(op):
            return al_wrap((pos + xa_inst_size(ins, pos)))
        else:
            return pos

# Walk normalized file-backed data directives and collect (sym start-va size) entries in reverse order.
# local
def xa_m4b_data_objs_walk(insts, pos, vaddr, cur_sym, cur_start, acc):
    if (insts is None):
        if (cur_sym is None):
            return acc
        else:
            return cons([cur_sym, al_wrap((vaddr + cur_start)), al_wrap((pos - cur_start))], acc)
    else:
        ins = head(insts)
        op = head(ins)
        if al_eq(op, 0):
            acc1 = (
                acc
                if (cur_sym is None)
                else cons([cur_sym, al_wrap((vaddr + cur_start)), al_wrap((pos - cur_start))], acc)
            )
            return xa_m4b_data_objs_walk(tail(insts), pos, vaddr, nth(1, ins), pos, acc1)
        else:
            return xa_m4b_data_objs_walk(tail(insts), xa_m4b_data_dir_next(ins, pos), vaddr, cur_sym, cur_start, acc)

# Collect (sym base-va size) entries for relocated runtime BSS buffers from xa-rt-bss-split's (lbl . off) list.
# local
def xa_m4b_rt_bss_objs(lbls, base, tot, acc):
    if (lbls is None):
        return acc
    else:
        e = head(lbls)
        nxt = tail(lbls)
        off = tail(e)
        end = (tot if (nxt is None) else tail(head(nxt)))
        return xa_m4b_rt_bss_objs(nxt, base, tot, cons([head(e), al_wrap((base + off)), al_wrap((end - off))], acc))

# Derive the complete static RW (data-objs ...) list in VA coordinates: file-backed runtime+user objects, user BSS
# (`xa_bss_base`), and every relocated runtime and user BSS buffer (e.g. `rt_mmap_tab`, `xa_qs_cells`).
def xa_m4b_data_objs_from_parts(rtdata, udata, bsssize, datavaddr):
    rt_split = xa_rt_bss_split(rtdata, 0, 49)
    u_split = xa_rt_bss_split(udata, 0, 49)
    prd = xa_pass1_data(head(rt_split), 0, datavaddr, {})
    rtdsz = head(tail(prd))
    pud = xa_pass1_data(head(u_split), rtdsz, datavaddr, tail(tail(prd)))
    datasz = head(tail(pud))
    bssbase = al_wrap((datasz + xa_align8_pad(datasz)))
    bssend = al_wrap((bssbase + bsssize))
    rt_bss_size = head(tail(rt_split))
    rt_bss_base = (bssend if al_num_eq(rt_bss_size, 0) else al_wrap((bssend + xa_align16_pad(bssend))))
    u_bss_size = head(tail(u_split))
    u_bss_base = (
        lambda e:
            (e if al_num_eq(u_bss_size, 0) else al_wrap((e + xa_align16_pad(e))))
    )(al_wrap((rt_bss_base + rt_bss_size)))
    __th_1 = xa_m4b_data_objs_walk(head(prd), 0, datavaddr, None, 0, None)
    __th_2 = xa_m4b_data_objs_walk(head(pud), rtdsz, datavaddr, None, rtdsz, __th_1)
    __th_3 = cons(["xa_bss_base", al_wrap((datavaddr + bssbase)), bsssize], __th_2)
    __th_4 = xa_m4b_rt_bss_objs(tail(tail(rt_split)), al_wrap((datavaddr + rt_bss_base)), rt_bss_size, __th_3)
    __th_5 = xa_m4b_rt_bss_objs(tail(tail(u_split)), al_wrap((datavaddr + u_bss_base)), u_bss_size, __th_4)
    return reverse(__th_5)

# Read a little-endian 64-bit unsigned word from byte string `s` at `off`.
# local
def xa_m4b_u64_at(s, off, i, acc):
    if al_num_eq(i, 8):
        return acc
    else:
        return xa_m4b_u64_at(s, off, al_wrap((i + 1)), (acc + (al_at(s, al_wrap((off + i))) * al_wrap((1 << (al_wrap((8 * i)) & 63))))))

# Find the tiled code item `(name kind start end ...)` whose `[start, end)` contains `va`, or nil.
# local
def xa_m4b_find_item_va(items_v, lo, hi, va):
    if (lo >= hi):
        return None
    else:
        mid = (al_wrap((lo + hi)) >> 1)
        it = al_vec_ref(items_v, mid)
        st = nth(2, it)
        en = nth(3, it)
        if (va < st):
            return xa_m4b_find_item_va(items_v, lo, mid, va)
        elif (va >= en):
            return xa_m4b_find_item_va(items_v, al_wrap((mid + 1)), hi, va)
        else:
            return it

# Scan every 8-byte-aligned file-backed RW data word for pointers into `[vbase + 192, vbase + code-end)`.
# local
def xa_m4b_scan_drefs_loop(elf, data_off, data_vaddr, j, end, items_v, nitems, vbase, code_end, acc):
    if (j >= end):
        return reverse(acc)
    else:
        w = xa_m4b_u64_at(elf, al_wrap((data_off + j)), 0, 0)
        if ((w >= al_wrap((vbase + 192))) and (w < al_wrap((vbase + code_end)))):
            it = xa_m4b_find_item_va(items_v, 0, nitems, w)
            return xa_m4b_scan_drefs_loop(elf, data_off, data_vaddr, al_wrap((j + 8)), end, items_v, nitems, vbase, code_end, (acc if (it is None) else cons([al_wrap((data_vaddr + j)), nth(0, it), w], acc)))
        else:
            return xa_m4b_scan_drefs_loop(elf, data_off, data_vaddr, al_wrap((j + 8)), end, items_v, nitems, vbase, code_end, acc)

# Collect top-level non-dot labels from an x86-64 IR list into a list of `(name . kind)` pairs.
def xa_m4b_ir_top_labels(ir, kind, seen, acc):
    if (ir is None):
        return cons(seen, acc)
    else:
        ins = head(ir)
        op = head(ins)
        if ((al_eq(op, 0) or al_eq(op, sym("label"))) and
            pairp(tail(ins)) and
            stringp(nth(1, ins)) and
            (al_len(nth(1, ins)) > 0) and
            (not al_num_eq(al_at(nth(1, ins), 0), 46)) and
            (not (nth(1, ins) in seen))):
            return xa_m4b_ir_top_labels(tail(ir), kind, map_put(seen, nth(1, ins), True), cons(cons(nth(1, ins), kind), acc))
        else:
            return xa_m4b_ir_top_labels(tail(ir), kind, seen, acc)

# Tail-recursively insert `x` into ascending `start-va` list `sorted`, prepending reversed prefix `pre`.
# local
def xa_m4b_ins_item(x, sorted, pre):
    if (sorted is None):
        return xa_rev_prepend(pre, [x])
    elif (nth(2, x) <= nth(2, head(sorted))):
        return xa_rev_prepend(pre, cons(x, sorted))
    else:
        return xa_m4b_ins_item(x, tail(sorted), cons(head(sorted), pre))

# Sort a list of `(name kind start-va extra)` entries by ascending `start-va`.
# local
def xa_m4b_sort_items(xs, acc):
    if (xs is None):
        return acc
    else:
        return xa_m4b_sort_items(tail(xs), xa_m4b_ins_item(head(xs), acc, None))

# 32-bit unsigned right-rotate of `x` by `n` bits.
# local
def xa_m4b_rotr32(x, n):
    return (((x >> (n & 63)) | al_wrap((x << (al_wrap((32 - n)) & 63)))) & 4294967295)

# Read one byte of the FIPS 180-4 SHA-256 padded message `s` (length `n`, total padded length `tot`) at index `i`.
# local
def xa_m4b_sha_pad_byte(s, n, tot, i):
    if (i < n):
        return al_at(s, i)
    elif al_num_eq(i, n):
        return 128
    elif (i < al_wrap((tot - 8))):
        return 0
    else:
        return ((al_wrap((n * 8)) >> (al_wrap((al_wrap((al_wrap((tot - 1)) - i)) * 8)) & 63)) & 255)

# Read big-endian u32 word `j` (0..15) of the 64-byte block starting at `blk` in padded `s`.
# local
def xa_m4b_sha_blk_w(s, n, tot, blk, j):
    p = al_wrap((blk + al_wrap((j * 4))))
    return (al_wrap((xa_m4b_sha_pad_byte(s, n, tot, p) << 24)) | (al_wrap((xa_m4b_sha_pad_byte(s, n, tot, al_wrap((p + 1))) << 16)) | (al_wrap((xa_m4b_sha_pad_byte(s, n, tot, al_wrap((p + 2))) << 8)) | xa_m4b_sha_pad_byte(s, n, tot, al_wrap((p + 3))))))

# Expand the 64-word SHA-256 message schedule `w` (vector of 64 u32s) for block at `blk`.
# local
def xa_m4b_sha_sched(s, n, tot, blk, w, i):
    if (i >= 64):
        return w
    elif (i < 16):
        return xa_m4b_sha_sched(s, n, tot, blk, vec_set(w, i, xa_m4b_sha_blk_w(s, n, tot, blk, i)), al_wrap((i + 1)))
    else:
        w15 = al_vec_ref(w, al_wrap((i - 15)))
        w2 = al_vec_ref(w, al_wrap((i - 2)))
        s0 = (xa_m4b_rotr32(w15, 7) ^ (xa_m4b_rotr32(w15, 18) ^ (w15 >> 3)))
        s1 = (xa_m4b_rotr32(w2, 17) ^ (xa_m4b_rotr32(w2, 19) ^ (w2 >> 10)))
        nv = (al_wrap((al_wrap((al_vec_ref(w, al_wrap((i - 16))) + s0)) + al_wrap((al_vec_ref(w, al_wrap((i - 7))) + s1)))) & 4294967295)
        return xa_m4b_sha_sched(s, n, tot, blk, vec_set(w, i, nv), al_wrap((i + 1)))

# Run the 64 SHA-256 compression rounds on `(a b c d e f g h)` using schedule `w` and constants `kv`.
# local
def xa_m4b_sha_rounds(i, w, kv, a, b, c, d, e, f, g, h):
    if (i >= 64):
        return [a, b, c, d, e, f, g, h]
    else:
        s1 = (xa_m4b_rotr32(e, 6) ^ (xa_m4b_rotr32(e, 11) ^ xa_m4b_rotr32(e, 25)))
        ch = ((e & f) ^ (((e ^ 4294967295) & 4294967295) & g))
        t1 = (al_wrap((al_wrap((al_wrap((h + s1)) + ch)) + al_wrap((al_vec_ref(kv, i) + al_vec_ref(w, i))))) & 4294967295)
        s0 = (xa_m4b_rotr32(a, 2) ^ (xa_m4b_rotr32(a, 13) ^ xa_m4b_rotr32(a, 22)))
        maj = ((a & b) ^ ((a & c) ^ (b & c)))
        t2 = (al_wrap((s0 + maj)) & 4294967295)
        return xa_m4b_sha_rounds(al_wrap((i + 1)), w, kv, (al_wrap((t1 + t2)) & 4294967295), a, b, c, (al_wrap((d + t1)) & 4294967295), e, f, g)

# Process all 64-byte padded blocks of `s` into the 8-word SHA-256 state `st`.
# local
def xa_m4b_sha_blocks(s, n, tot, blk, kv, w, st):
    if (blk >= tot):
        return st
    else:
        w1 = xa_m4b_sha_sched(s, n, tot, blk, w, 0)
        r = xa_m4b_sha_rounds(0, w1, kv, st[0], st[1], st[2], st[3], st[4], st[5], st[6], st[7])
        st1 = [
            (al_wrap((st[0] + r[0])) & 4294967295),
            (al_wrap((st[1] + r[1])) & 4294967295),
            (al_wrap((st[2] + r[2])) & 4294967295),
            (al_wrap((st[3] + r[3])) & 4294967295),
            (al_wrap((st[4] + r[4])) & 4294967295),
            (al_wrap((st[5] + r[5])) & 4294967295),
            (al_wrap((st[6] + r[6])) & 4294967295),
            (al_wrap((st[7] + r[7])) & 4294967295)
        ]
        return xa_m4b_sha_blocks(s, n, tot, al_wrap((blk + 64)), kv, w1, st1)

# Format one 32-bit unsigned integer `u` as 8 lowercase hex digits.
# local
def xa_m4b_u32_hex(u, sh, acc):
    if (sh < 0):
        return xa_join_rev(acc)
    else:
        nib = ((u >> (sh & 63)) & 15)
        dig = "0123456789abcdef"
        return xa_m4b_u32_hex(u, al_wrap((sh - 4)), cons(al_sub(dig, nib, al_wrap((nib + 1))), acc))

# Format the 8-word SHA-256 state vector `st` into a 64-character lowercase hex digest.
# local
def xa_m4b_sha_st_hex(st, i, acc):
    if (i >= 8):
        return xa_join_rev(acc)
    else:
        return xa_m4b_sha_st_hex(st, al_wrap((i + 1)), cons(xa_m4b_u32_hex(al_vec_ref(st, i), 28, None), acc))

# Pure Stage-0 FIPS 180-4 SHA-256 lowercase 64-char hex digest of raw bytes `s` for MACH-SHA item binding.
def xa_m4b_sha256_hex(s):
    n = al_len(s)
    rem = (al_wrap((n + 9)) & 63)
    tot = (al_wrap((n + 9)) if al_num_eq(rem, 0) else al_wrap((al_wrap((n + 9)) + al_wrap((64 - rem)))))
    kv = xa_air_list_to_vec(xa_rt_act_sha_k_list())
    st0 = [1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225]
    st1 = xa_m4b_sha_blocks(s, n, tot, 0, kv, xa_air_list_to_vec(xa_rt_act_sha_k_list()), st0)
    return xa_m4b_sha_st_hex(st1, 0, None)

# Assign `[start-va, end-va)` and SHA-256 byte digest to each sorted code item up to `code-end-va`.
# local
def xa_m4b_finalize_items(xs, elf, vbase, code_end_va, acc):
    if (xs is None):
        return reverse(acc)
    else:
        it = head(xs)
        nxt = tail(xs)
        st = nth(2, it)
        en = (code_end_va if (nxt is None) else nth(2, head(nxt)))
        bs = (al_sub(elf, al_wrap((st - vbase)), al_wrap((en - vbase))) if (en > st) else "")
        sh = xa_m4b_sha256_hex(bs)
        return xa_m4b_finalize_items(nxt, elf, vbase, code_end_va, cons([nth(0, it), nth(1, it), st, en, nth(3, it), sh], acc))

# Classify one rel32 relocation `(lbl . next-va)` into `(kind callee)` and insert into `em` keyed by source item name.
# local
def xa_m4b_add_rel_edge(lbl, next_va, elf, vbase, items_v, nitems, tbl, em):
    rel_va = al_wrap((next_va - 4))
    src_it = xa_m4b_find_item_va(items_v, 0, nitems, rel_va)
    tgt_va = (None if (src_it is None) else xa_lbl_get_val(lbl, tbl))
    tgt_it = (xa_m4b_find_item_va(items_v, 0, nitems, tgt_va) if numberp(tgt_va) else None)
    if ((src_it is None) or (tgt_it is None)):
        return em
    else:
        fo = al_wrap((rel_va - vbase))
        b1 = (al_at(elf, al_wrap((fo - 1))) if (fo >= 1) else 0)
        b2 = (al_at(elf, al_wrap((fo - 2))) if (fo >= 2) else 0)
        snm = nth(0, src_it)
        tnm = nth(0, tgt_it)
        same_p = al_equal(snm, tnm)
        kd = (sym("call") if al_num_eq(b1, 232) else ((None if al_truthy(same_p) else sym("tail")) if al_num_eq(b1, 233) else ((None if al_truthy(same_p) else sym("cjmp")) if (al_num_eq(b2, 15) and (b1 >= 128) and (b1 <= 143)) else sym("addr"))))
        if (kd is None):
            return em
        else:
            cur = em.get(snm)
            ek = cons(kd, tnm)
            if al_truthy(member(ek, cur)):
                return em
            else:
                return map_put(em, snm, cons(ek, cur))

# Walk a chunk vector's relocation list `(idx . (lbl . next-off))` and record code edges in `em`.
# local
def xa_m4b_chunk_edges_loop(rels, cvbase, elf, vbase, items_v, nitems, tbl, em):
    if (rels is None):
        return em
    else:
        r = head(rels)
        el = tail(r)
        lbl = head(el)
        nxt = al_wrap((cvbase + tail(el)))
        return xa_m4b_chunk_edges_loop(tail(rels), cvbase, elf, vbase, items_v, nitems, tbl, xa_m4b_add_rel_edge(lbl, nxt, elf, vbase, items_v, nitems, tbl, em))

# Walk streaming `codeacc` (scalar `(lbl . next-va)` pairs and chunk vectors) to build `item-name -> ((kind . callee) ...)`.
# local
def xa_m4b_collect_code_edges(codeacc, elf, vbase, items_v, nitems, tbl, em):
    if (codeacc is None):
        return em
    else:
        el = head(codeacc)
        if pairp(el):
            return xa_m4b_collect_code_edges(tail(codeacc), elf, vbase, items_v, nitems, tbl, xa_m4b_add_rel_edge(head(el), tail(el), elf, vbase, items_v, nitems, tbl, em))
        elif vecp(el):
            return xa_m4b_collect_code_edges(tail(codeacc), elf, vbase, items_v, nitems, tbl, xa_m4b_chunk_edges_loop(al_at(el, 2), al_at(el, 3), elf, vbase, items_v, nitems, tbl, em))
        else:
            return xa_m4b_collect_code_edges(tail(codeacc), elf, vbase, items_v, nitems, tbl, em)

# Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
# local
def xa_m4b_ir_max_gc_slots(insts, mx):
    if (insts is None):
        return mx
    else:
        ins = head(insts)
        if (pairp(ins) and
            al_num_eq(head(ins), 142) and
            al_num_eq(nth(1, ins), 5) and
            al_num_eq(nth(2, ins), -8) and
            numberp(nth(3, ins))):
            return xa_m4b_ir_max_gc_slots(tail(insts), (nth(3, ins) if (nth(3, ins) > mx) else mx))
        else:
            return xa_m4b_ir_max_gc_slots(tail(insts), mx)

# Index extracted jump-table entries `((jtbl-lbl tgt0 tgt1 ...) ...)` into a map keyed by `jtbl-lbl`.
def xa_m4b_jtbls_to_map(jtbls, m):
    if (jtbls is None):
        return m
    else:
        jt = head(jtbls)
        return xa_m4b_jtbls_to_map(tail(jtbls), map_put(m, head(jt), jt))

# Collect jump-table metadata entries referenced by `(15 _ jtbl-lbl)` in `insts` (deduplicated, in order).
# local
def xa_m4b_fn_jtbls(insts, jtbl_m, seen, acc):
    if (insts is None):
        return reverse(acc)
    else:
        ins = head(insts)
        if (pairp(ins) and
            al_num_eq(head(ins), 15) and
            stringp(nth(2, ins)) and
            (nth(2, ins) in jtbl_m) and
            (not (nth(2, ins) in seen))):
            lbl = nth(2, ins)
            return xa_m4b_fn_jtbls(tail(insts), jtbl_m, map_put(seen, lbl, True), cons(jtbl_m.get(lbl), acc))
        else:
            return xa_m4b_fn_jtbls(tail(insts), jtbl_m, seen, acc)

# Build `fn-lbl -> normalized-insts` map across streamed `user-irs` for 1-to-1 `lfuncs`-ordered `--image` dumps.
# local
def xa_m4b_irs_by_lbl(irs, acc):
    if (irs is None):
        return acc
    else:
        ninsts = xa_norm_insts(head(irs))
        flbl = (
            nth(1, head(ninsts))
            if (pairp(ninsts) and
                pairp(head(ninsts)) and
                al_num_eq(head(head(ninsts)), 0) and
                stringp(nth(1, head(ninsts))))
            else ""
        )
        return xa_m4b_irs_by_lbl(tail(irs), (acc if al_equal(flbl, "") else map_put(acc, flbl, ninsts)))

# Tail loop formatting `lfuncs` in AIR-L order using `ir-m` (`fn-lbl -> ninsts`) and `jtbl-m` with `(ev 1 ...)` evidence.
# local
def xa_m4b_fmt_lfuncs_mir(lfuncs, fn_lbl_map, ir_m, jtbl_m, mdata, acc):
    if (lfuncs is None):
        return xa_join_rev(cons(")\n", acc))
    else:
        afn = head(lfuncs)
        flbl = xa_be_x64_fn_lbl(xa_air_fn_name(afn), fn_lbl_map)
        ninsts = (ir_m.get(flbl) if (flbl in ir_m) else None)
        return xa_m4b_fmt_lfuncs_mir(tail(lfuncs), fn_lbl_map, ir_m, jtbl_m, mdata, (
            acc
            if (ninsts is None)
            else (
                lambda ngc:
                    (
                        lambda jts:
                            (
                                lambda ev_s:
                                    cons(
                                        xa_cat5(
                                            "(",
                                            xa_ir_sexp_esc(flbl),
                                            xa_cat3(" ", str(ngc), " 0 nil\n"),
                                            xa_ir_sexp_list(ninsts),
                                            xa_cat4(" ", xa_dump_air_mir_jtbls_sexp(jts), ev_s, ")\n")
                                        ),
                                        acc
                                    )
                            )(xa_be_x64_tier2_dump_ev_data(afn, ninsts, mdata))
                    )(xa_m4b_fn_jtbls(ninsts, jtbl_m, {}, None))
            )(xa_m4b_ir_max_gc_slots(ninsts, 0))
        ))

# Format exact streamed user IR lists `user-irs` in `lfuncs` order as `USER-MIR` entries `(flbl meta-ngc 0 nil ninsts jtbls ev)`.
def xa_m4b_fmt_user_mir_irs(irs, lfuncs, fn_lbl_map, jtbl_m, mdata, acc):
    return xa_m4b_fmt_lfuncs_mir(lfuncs, fn_lbl_map, xa_m4b_irs_by_lbl(irs, {}), jtbl_m, mdata, acc)

# Record one code edge `(kd . tnm)` from `snm` into `em` if `lbl` resolves to a tiled code item in `items-v`.
# local
def xa_m4b_add_ir_edge(snm, kd, lbl, items_v, nitems, tbl, em):
    va = (xa_lbl_get_val(lbl, tbl) if stringp(lbl) else None)
    tit = (xa_m4b_find_item_va(items_v, 0, nitems, va) if numberp(va) else None)
    if (tit is None):
        return em
    else:
        tnm = nth(0, tit)
        same_p = al_equal(snm, tnm)
        k1 = (sym("call") if al_eq(kd, sym("call")) else ((None if al_truthy(same_p) else sym("tail")) if al_eq(kd, sym("tail")) else ((None if al_truthy(same_p) else sym("cjmp")) if al_eq(kd, sym("cjmp")) else sym("addr"))))
        if (k1 is None):
            return em
        else:
            cur = em.get(snm)
            ek = cons(k1, tnm)
            if al_truthy(member(ek, cur)):
                return em
            else:
                return map_put(em, snm, cons(ek, cur))

# Walk normalized MIR instructions of user item `snm` and record all code edges (including backward calls) in `em`.
# local
def xa_m4b_user_ir_edges(snm, insts, items_v, nitems, tbl, em):
    if (insts is None):
        return em
    else:
        ins = head(insts)
        op = head(ins)
        em1 = (xa_m4b_add_ir_edge(snm, sym("call"), nth(1, ins), items_v, nitems, tbl, em) if al_num_eq(op, 9) else (xa_m4b_add_ir_edge(snm, sym("tail"), nth(1, ins), items_v, nitems, tbl, em) if (al_num_eq(op, 7) or al_num_eq(op, 8)) else (xa_m4b_add_ir_edge(snm, sym("cjmp"), nth(2, ins), items_v, nitems, tbl, em) if (al_num_eq(op, 5) or al_num_eq(op, 6)) else (xa_m4b_add_ir_edge(snm, sym("addr"), nth(2, ins), items_v, nitems, tbl, em) if al_num_eq(op, 15) else em))))
        return xa_m4b_user_ir_edges(snm, tail(insts), items_v, nitems, tbl, em1)

# Walk all streamed user IR lists and record every user item's code edges in `em`.
# local
def xa_m4b_collect_user_edges(irs, items_v, nitems, tbl, em):
    if (irs is None):
        return em
    else:
        ninsts = xa_norm_insts(head(irs))
        flbl = (
            nth(1, head(ninsts))
            if (pairp(ninsts) and
                pairp(head(ninsts)) and
                al_num_eq(head(head(ninsts)), 0) and
                stringp(nth(1, head(ninsts))))
            else ""
        )
        return xa_m4b_collect_user_edges(tail(irs), items_v, nitems, tbl, (em if al_equal(flbl, "") else xa_m4b_user_ir_edges(flbl, ninsts, items_v, nitems, tbl, em)))

# Scan an `rt` item's bytes `[fo, fe)` for a pre-resolved template self-call `e8 <rel32>` targeting `fo`.
# local
def xa_m4b_rt_has_self_call_p(elf, fo, p, fe):
    if (al_wrap((p + 5)) > fe):
        return None
    elif (al_num_eq(al_at(elf, p), 232) and
        al_truthy((
            lambda u:
                (
                    lambda rel:
                        al_bool(al_num_eq(al_wrap((al_wrap((p + 5)) + rel)), fo))
                )((al_wrap((u - 4294967296)) if (u >= 2147483648) else u))
        )((al_at(elf, al_wrap((p + 1))) | (al_wrap((al_at(elf, al_wrap((p + 2))) << 8)) | (al_wrap((al_at(elf, al_wrap((p + 3))) << 16)) | al_wrap((al_at(elf, al_wrap((p + 4))) << 24)))))))):
        return True
    else:
        return xa_m4b_rt_has_self_call_p(elf, fo, al_wrap((p + 1)), fe)

# Record template-resolved self-call edges `(call . nm)` for every `rt` item in `items`.
# local
def xa_m4b_collect_rt_self_calls(items, elf, vbase, em):
    if (items is None):
        return em
    else:
        it = head(items)
        nm = nth(0, it)
        kd = nth(1, it)
        fo = al_wrap((nth(2, it) - vbase))
        fe = al_wrap((nth(3, it) - vbase))
        return xa_m4b_collect_rt_self_calls(tail(items), elf, vbase, (
            (
                lambda cur, ek:
                    (em if al_truthy(member(ek, cur)) else map_put(em, nm, cons(ek, cur)))
            )(em.get(nm), cons(sym("call"), nm))
            if (al_eq(kd, sym("rt")) and al_truthy(xa_m4b_rt_has_self_call_p(elf, fo, fo, fe)))
            else em
        ))

# Format `(edges (kind "callee") ...)` for one item.
# local
def xa_m4b_fmt_edges(es, acc):
    if (es is None):
        return xa_join_rev(cons(")", acc))
    else:
        e = head(es)
        return xa_m4b_fmt_edges(tail(es), cons(xa_cat5(" (", str(head(e)), " \"", xa_json_esc_str(tail(e)), "\")"), acc))

# Format a list of strings as quoted S-expression atoms separated by spaces.
# local
def xa_m4b_fmt_strs(xs, acc):
    if (xs is None):
        return xa_join_rev(acc)
    else:
        return xa_m4b_fmt_strs(tail(xs), cons(xa_cat3(" \"", xa_json_esc_str(head(xs)), "\""), acc))

# Format `(data-objs ("sym" base size) ...)` as S-expression text.
# local
def xa_m4b_fmt_data_objs(objs, acc):
    if (objs is None):
        return xa_join_rev(cons(")\n", acc))
    else:
        o = head(objs)
        return xa_m4b_fmt_data_objs(tail(objs), cons(
            xa_cat5(
                " (\"",
                xa_json_esc_str(nth(0, o)),
                "\" ",
                str(nth(1, o)),
                xa_cat3(" ", str(nth(2, o)), ")")
            ),
            acc
        ))

# Format `(drefs (data-va "item" target-va) ...)` as S-expression text.
# local
def xa_m4b_fmt_drefs(ds, acc):
    if (ds is None):
        return xa_join_rev(cons(")\n", acc))
    else:
        d = head(ds)
        return xa_m4b_fmt_drefs(tail(ds), cons(
            xa_cat5(
                " (",
                str(nth(0, d)),
                " \"",
                xa_json_esc_str(nth(1, d)),
                xa_cat3("\" ", str(nth(2, d)), ")")
            ),
            acc
        ))

# Format `(items ...)` entries for stubs, runtime routines, and user functions (with recorded edges for T3).
# local
def xa_m4b_fmt_items(items, edges_m, acc):
    if (items is None):
        return xa_join_rev(cons("  )\n", acc))
    else:
        it = head(items)
        nm = nth(0, it)
        kd = nth(1, it)
        st = nth(2, it)
        en = nth(3, it)
        ex = nth(4, it)
        sh = nth(5, it)
        es = xa_m4b_fmt_edges(reverse(edges_m.get(nm)), [" (edges"])
        line = (xa_cat5(
            "    (stub \"",
            xa_json_esc_str(nm),
            "\" tramp ",
            str(st),
            xa_cat5(" ", str(en), " \"", sh, "\")\n")
        ) if al_eq(kd, sym("stub")) else (xa_cat5(
            "    (rt \"",
            xa_json_esc_str(nm),
            "\" tmpl ",
            str(st),
            xa_cat5(" ", str(en), (" t \"" if al_truthy(ex) else " nil \""), sh, xa_cat3("\"", es, ")\n"))
        ) if al_eq(kd, sym("rt")) else xa_cat5(
            "    (user \"",
            xa_json_esc_str(nm),
            "\" \"",
            xa_json_esc_str((ex if stringp(ex) else nm)),
            xa_cat5("\" ", str(st), " ", str(en), xa_cat5(" \"", sh, "\"", es, ")\n"))
        )))
        return xa_m4b_fmt_items(tail(items), edges_m, cons(line, acc))

# Format the complete `(rt-air-v1 ...)` section from a linked-image context vector:
# `#('rt-air-ctx elf tbl codeend dataoff datasz dmemsz bclo-refs jit-syms rtdata udata bsssize raw-items core-roots err-roots static-roots codeacc)`.
def xa_m4b_build_rt_air_v1(ctx):
    vbase = 4194304
    elf = al_at(ctx, 1)
    tbl = al_at(ctx, 2)
    codeend = al_at(ctx, 3)
    dataoff = al_at(ctx, 4)
    datasz = al_at(ctx, 5)
    dmemsz = al_at(ctx, 6)
    bclo_refs = al_at(ctx, 7)
    jit_syms = al_at(ctx, 8)
    rtdata = al_at(ctx, 9)
    udata = al_at(ctx, 10)
    bsssize = al_at(ctx, 11)
    raw_items = al_at(ctx, 12)
    core_roots = al_at(ctx, 13)
    err_roots = al_at(ctx, 14)
    static_roots = al_at(ctx, 15)
    codeacc = (al_at(ctx, 16) if (al_len(ctx) > 16) else None)
    user_irs = (al_at(ctx, 17) if (al_len(ctx) > 17) else None)
    init_args = (al_at(ctx, 18) if (al_len(ctx) > 18) else None)
    datavaddr = al_wrap((vbase + dataoff))
    entry = xa_lookup_label("_start", tbl)
    sorted = xa_m4b_sort_items(raw_items, None)
    items = xa_m4b_finalize_items(sorted, elf, vbase, al_wrap((vbase + codeend)), None)
    items_v = xa_air_list_to_vec(items)
    edges_m0 = xa_m4b_collect_code_edges(codeacc, elf, vbase, items_v, al_len(items_v), tbl, {})
    edges_m1 = xa_m4b_collect_user_edges(user_irs, items_v, al_len(items_v), tbl, edges_m0)
    edges_m = xa_m4b_collect_rt_self_calls(items, elf, vbase, edges_m1)
    dobjs = xa_m4b_data_objs_from_parts(rtdata, udata, bsssize, datavaddr)
    drefs = xa_m4b_scan_drefs_loop(elf, dataoff, datavaddr, 0, (datasz & -8), items_v, al_len(items_v), vbase, codeend, None)
    return xa_cat5(
        xa_cat5(
            "\n(rt-air-v1\n  (vbase 4194304)\n  (code-end ",
            str(codeend),
            ")\n  (data-off ",
            str(dataoff),
            xa_cat5(
                ")\n  (data-filesz ",
                str(datasz),
                ")\n  (data-memsz ",
                str(dmemsz),
                xa_cat3(")\n  (entry ", str(entry), ")\n")
            )
        ),
        xa_cat5(
            "  (data-args (",
            xa_m4b_fmt_strs(bclo_refs, None),
            ") (",
            xa_m4b_fmt_strs(jit_syms, None),
            xa_cat3("))\n  ", format_sexp(cons(sym("init-args"), init_args)), "\n")
        ),
        xa_cat3(
            "  (data-objs",
            xa_m4b_fmt_data_objs(dobjs, None),
            xa_cat5(
                "  (roots (core",
                xa_m4b_fmt_strs(core_roots, None),
                ") (err",
                xa_m4b_fmt_strs(err_roots, None),
                xa_cat3(") (static", xa_m4b_fmt_strs(static_roots, None), "))\n")
            )
        ),
        xa_cat3("  (drefs", xa_m4b_fmt_drefs(drefs, None), "  (items\n"),
        xa_cat3(xa_m4b_fmt_items(items, edges_m, None), ")\n", "")
    )

# Add zero-byte label aliases `(orig -> alt-va)` to `tbl` for any compact alternative kept in place of `orig`.
def xa_m4b_apply_zero_stub_lbls(alts, tbl):
    if (alts is None):
        return tbl
    else:
        edge = head(alts)
        orig = head(edge)
        alt = tail(edge)
        va = (None if numberp(xa_lbl_get_val(orig, tbl)) else xa_lbl_get_val(alt, tbl))
        return xa_m4b_apply_zero_stub_lbls(tail(alts), (xa_lbl_put(orig, va, tbl) if numberp(va) else tbl))

# Populate label table `tbl` from a list of `(name va)` pairs, rejecting duplicate names.
# local
def xa_m4b_lbl_pairs_to_tbl(ps, tbl):
    if (ps is None):
        return xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), tbl)
    else:
        p = head(ps)
        nm = nth(0, p)
        if numberp(xa_lbl_get_val(nm, tbl)):
            raise RuntimeError(("duplicate label in grounding table: " + nm))
        else:
            return xa_m4b_lbl_pairs_to_tbl(tail(ps), xa_lbl_put(nm, nth(1, p), tbl))

# Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR before re-encoding.
# Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
# local
def xa_m4b_user_ir_safe_p(insts):
    if (insts is None):
        return True
    elif (not pairp(insts)):
        return None
    else:
        ins = head(insts)
        if (not (pairp(ins) and numberp(head(ins)))):
            return None
        else:
            op = head(ins)
            if ((op >= 46) and (op <= 50)):
                return None
            elif al_num_eq(op, 51):
                if (tail(ins) is None):
                    return xa_m4b_user_ir_safe_p(tail(insts))
                else:
                    return None
            elif al_num_eq(op, 191):
                if ((tail(ins) is None) or
                    (pairp(tail(ins)) and
                        (tail(tail(ins)) is None) and
                        numberp(nth(1, ins)) and
                        (not f64p(nth(1, ins))) and
                        (nth(1, ins) >= 0) and
                        (nth(1, ins) <= 31))):
                    return xa_m4b_user_ir_safe_p(tail(insts))
                else:
                    return None
            else:
                return xa_m4b_user_ir_safe_p(tail(insts))

# Merge local/re-encoded label entries from `src` over `dst` without mutating `dst`.
# local
def xa_m4b_merge_tbl_loop(ks, src, dst):
    if (ks is None):
        return dst
    else:
        k = head(ks)
        return xa_m4b_merge_tbl_loop(tail(ks), src, xa_lbl_put(k, src.get(k), dst))

# Merge all label bindings in `src` onto `dst`.
# local
def xa_m4b_merge_tbl(src, dst):
    return xa_m4b_merge_tbl_loop(map_keys(src), src, dst)

# Re-encode each `(flbl insts)` user function using the trusted encoder at its VA from `tbl`,
# rejecting raw-emission ops and returning `((flbl start-va reenc-len reenc-sha256) ... . ref-m)`.
# local
def xa_m4b_reencode_user_loop(ufns, vbase, tbl, ref_m, acc):
    if (ufns is None):
        return cons(reverse(acc), ref_m)
    else:
        u = head(ufns)
        flbl = nth(0, u)
        insts = nth(1, u)
        st = xa_lbl_get_val(flbl, tbl)
        if (not numberp(st)):
            raise RuntimeError(("unknown user function label in re-encode: " + flbl))
        elif (not al_truthy(xa_m4b_user_ir_safe_p(insts))):
            raise RuntimeError(("forbidden raw-byte/align op in USER-MIR: " + flbl))
        else:
            pos0 = al_wrap((st - vbase))
            st1 = xa_stream_add_fn_ir(insts, vbase, [pos0, {}, None])
            end_off = nth(0, st1)
            tbl1 = xa_m4b_merge_tbl(nth(1, st1), tbl)
            ref_m1 = xa_air_m4b_collect_codeacc_lbls(nth(2, st1), ref_m)
            chunks = xa_stream_resolve_loop(nth(2, st1), tbl1, None)
            bs = xa_chunks_to_bytes(chunks)
            sh = xa_m4b_sha256_hex(bs)
            return xa_m4b_reencode_user_loop(tail(ufns), vbase, tbl, ref_m1, cons([flbl, st, al_wrap((end_off - pos0)), sh], acc))

# Collect generator event label names (`$ID:STR` -> `xstr_ID`, `'ID:F64` -> `xq_ID`, `&ID:PFX` -> `PFX<id>`) into `ev`.
# local
def xa_m4b_tmpl_scan_events(lut, s, i, end, dict_2, ev):
    c = (al_at(s, i) if (i < end) else 0)
    if (not (al_num_eq(c, 36) or al_num_eq(c, 39) or al_num_eq(c, 38))):
        return cons(i, ev)
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        colon = string_find(s, ":", i)
        id_s = (al_sub(s, al_wrap((i + 1)), colon) if ((colon > i) and (colon < j)) else "")
        pfx = ("xstr_" if al_num_eq(c, 36) else ("xq_" if al_num_eq(c, 39) else (al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((colon + 1)))) if al_num_eq(al_wrap((j - colon)), 3) else xa_air_m4b_tmpl_corrupt())))
        return xa_m4b_tmpl_scan_events(lut, s, al_wrap((j + 1)), end, dict_2, map_put(ev, (pfx + id_s), True))

# Skip all consecutive space-delimited tokens starting with byte `ch` (used for `%` bclos and `.` static data).
# local
def xa_m4b_tmpl_skip_kind(s, i, end, ch):
    if ((i >= end) or (not al_num_eq(al_at(s, i), ch))):
        return i
    else:
        return xa_m4b_tmpl_skip_kind(s, al_wrap((xa_air_m4b_tmpl_tok_end(s, i, end) + 1)), end, ch)

# Scan `!LBLOFF` routine-local label definitions into `ltbl` (`lbl -> st + off`).
# local
def xa_m4b_tmpl_scan_defs(lut, s, i, end, dict_2, st, ltbl):
    if ((i >= end) or (not al_num_eq(al_at(s, i), 33))):
        return cons(i, ltbl)
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        lbl = al_at(dict_2, xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))))
        off = xa_air_m4b_tmpl_num(s, al_wrap((i + 3)), j)
        return xa_m4b_tmpl_scan_defs(lut, s, al_wrap((j + 1)), end, dict_2, st, map_put(ltbl, lbl, al_wrap((st + off))))

# Re-encode a template record's `CODE` tokens at `st`, resolving local and global `@LBL` rel32s against `ltbl`/`tbl`,
# recording open 4-byte offsets (zeroed in the hash) for event-allocated data labels, and collecting global label refs.
# local
def xa_m4b_tmpl_reenc_code(lut, s, i, end, sub, st, pos, ltbl, ev, tbl, ref_m, acc, opens):
    if (i >= end):
        return [pos, acc, opens, ref_m]
    else:
        j = xa_air_m4b_tmpl_tok_end(s, i, end)
        c = al_at(s, i)
        if al_num_eq(c, 64):
            if (not al_num_eq(al_wrap((j - i)), 3)):
                return xa_air_m4b_tmpl_corrupt()
            else:
                lbl = al_at(al_at(sub, 1), xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))))
                next = al_wrap((pos + 4))
                lva = ltbl.get(lbl)
                if numberp(lva):
                    rel = al_wrap((lva - al_wrap((st + next))))
                    return xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, next, ltbl, ev, tbl, ref_m, cons((288230376151711744 | (rel & 4294967295)), acc), opens)
                elif (not (lbl in ev)):
                    gva = xa_lbl_get_val(lbl, tbl)
                    if (not numberp(gva)):
                        raise RuntimeError(("unknown label in rt template re-encode: " + lbl))
                    else:
                        rel = al_wrap((gva - al_wrap((st + next))))
                        return xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, next, ltbl, ev, tbl, xa_sb_put(lbl, True, ref_m), cons((288230376151711744 | (rel & 4294967295)), acc), opens)
                else:
                    return xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, next, ltbl, ev, tbl, ref_m, cons(288230376151711744, acc), cons(pos, opens))
        elif al_num_eq(c, 35):
            if (not al_num_eq(al_wrap((j - i)), 3)):
                return xa_air_m4b_tmpl_corrupt()
            else:
                piece = al_at(al_at(sub, 2), xa_air_m4b_tmpl_idx(lut, s, al_wrap((i + 1))))
                return xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, al_wrap((pos + head(piece))), ltbl, ev, tbl, ref_m, xa_rev_prepend(tail(piece), acc), opens)
        else:
            return xa_m4b_tmpl_reenc_code(lut, s, al_wrap((j + 1)), end, sub, st, al_wrap((pos + xa_air_m4b_tmpl_run_len(i, j))), ltbl, ev, tbl, ref_m, xa_air_m4b_tmpl_run(lut, s, i, j, acc), opens)

# Re-encode one `rt` item `(nm st)` from the trusted x86-64 template shards, returning `((nm len sha256 open-offs) . ref-m)`.
# local
def xa_m4b_reencode_rt_one(index, o2_p, nm, st, tbl, ref_m):
    o1 = xa_sb_get_val(nm, al_at(index, 3))
    o2 = (xa_sb_get_val(nm, al_at(index, 5)) if al_truthy(o2_p) else None)
    start = (o1 if (o2 is None) else o2)
    if (start is None):
        raise RuntimeError(("rt item missing from trusted x86-64 template shards: " + nm))
    else:
        sub = al_at(al_at(index, 0), (start & 15))
        s = al_at(sub, 0)
        dict_2 = al_at(sub, 1)
        lut = al_at(index, 4)
        off = (start >> 4)
        end = string_find(s, "\n", off)
        hend = xa_air_m4b_tmpl_tok_end(s, al_wrap((off + 3)), end)
        i1 = xa_air_m4b_tmpl_skip_deps(s, al_wrap((hend + 1)), end)
        evr = xa_m4b_tmpl_scan_events(lut, s, i1, end, dict_2, {})
        i3 = xa_m4b_tmpl_skip_kind(s, head(evr), end, 37)
        dfr = xa_m4b_tmpl_scan_defs(lut, s, i3, end, dict_2, st, {})
        i5 = xa_m4b_tmpl_skip_kind(s, head(dfr), end, 46)
        cr = xa_m4b_tmpl_reenc_code(lut, s, i5, end, sub, st, 0, tail(dfr), tail(evr), tbl, ref_m, None, None)
        bs = xa_chunks_to_bytes(reverse(nth(1, cr)))
        return cons([nm, nth(0, cr), xa_m4b_sha256_hex(bs), reverse(nth(2, cr))], nth(3, cr))

# Re-encode every `rt` item `(nm st)` from the trusted template shards, returning `(entries . ref-m)`.
# local
def xa_m4b_reencode_rt_loop(rt_items, index, o2_p, tbl, ref_m, acc):
    if (rt_items is None):
        return cons(reverse(acc), ref_m)
    else:
        it = head(rt_items)
        pr = xa_m4b_reencode_rt_one(index, o2_p, nth(0, it), nth(1, it), tbl, ref_m)
        return xa_m4b_reencode_rt_loop(tail(rt_items), index, o2_p, tbl, tail(pr), cons(head(pr), acc))

# Build kept runtime routine name set map from `rt-items` (`((nm st) ...)`).
# local
def xa_m4b_rt_kept_map(rt_items, m):
    if (rt_items is None):
        return m
    else:
        return xa_m4b_rt_kept_map(tail(rt_items), map_put(m, nth(0, head(rt_items)), True))

# Extract `(stub-name stub-va)` pairs for every top-level label in `ir` from `tbl1`.
# local
def xa_m4b_collect_stub_vas(ir, tbl1, seen, acc):
    if (ir is None):
        return reverse(acc)
    else:
        ins = head(ir)
        if (pairp(ins) and al_num_eq(head(ins), 0) and stringp(nth(1, ins))):
            nm = nth(1, ins)
            if ((nm in seen) or al_truthy(string_eq_at(nm, 0, "."))):
                return xa_m4b_collect_stub_vas(tail(ir), tbl1, seen, acc)
            else:
                va = xa_lbl_get_val(nm, tbl1)
                return xa_m4b_collect_stub_vas(tail(ir), tbl1, map_put(seen, nm, True), (cons([nm, va], acc) if numberp(va) else acc))
        else:
            return xa_m4b_collect_stub_vas(tail(ir), tbl1, seen, acc)

# Reconstruct the shaken x86-64 trampoline bitmask directly from `cli-main-p` and defined stub labels in `tbl`.
# local
def xa_m4b_pin_tramp_mask(cli_main_p, tbl):
    m0 = (1 if al_truthy(cli_main_p) else 0)
    m1 = ((m0 | 2) if numberp(xa_lbl_get_val("rt_gc_entry", tbl)) else m0)
    has_try = numberp(xa_lbl_get_val("rt_b_xa_try", tbl))
    m2 = ((m1 | 4) if al_truthy(has_try) else ((m1 | 1024) if numberp(xa_lbl_get_val("rt_catch_barrier", tbl)) else m1))
    m3 = ((m2 | 8) if numberp(xa_lbl_get_val("rt_clone_thread", tbl)) else m2)
    m4 = ((m3 | 16) if numberp(xa_lbl_get_val("rt_sb_catch", tbl)) else m3)
    m5 = ((m4 | 32) if numberp(xa_lbl_get_val("rt_tail_guard", tbl)) else m4)
    m6 = ((m5 | 64) if numberp(xa_lbl_get_val("rt_call_clo_vec", tbl)) else m5)
    m7 = ((m6 | 128) if numberp(xa_lbl_get_val("m4b_parse_cli_dashdash", tbl)) else m6)
    m8 = ((m7 | 256) if numberp(xa_lbl_get_val("rt_sb_longjmp", tbl)) else m7)
    m9 = ((m8 | 512) if numberp(xa_lbl_get_val("rt_crc32c_hw", tbl)) else m8)
    m10 = ((m9 | 2048) if numberp(xa_lbl_get_val("rt_x64_wr_slow", tbl)) else m9)
    m11 = ((m10 | 4096) if numberp(xa_lbl_get_val("m4b_detect_sse41", tbl)) else m10)
    if numberp(xa_lbl_get_val("m4b_detect_avx512vl_dq", tbl)):
        return (m11 | 8192)
    else:
        return m11

# Regenerate the contiguous trampoline + non-JIT stub prefix from `(xa-elf-code-off)` using the trusted generators
# and resolve against `tbl`, returning `((tramp-len tramp-sha256 stub-vas) . ref-m)`.
# local
def xa_m4b_pin_stubs(cli_main_p, rt_items, tbl, vbase, ref_m):
    rt_kept = xa_m4b_rt_kept_map(rt_items, {})
    tramp_ir = xa_air_m4b_trampoline_ir_mask(xa_m4b_pin_tramp_mask(cli_main_p, tbl))
    stub_ir = xa_air_m4b_nonjit_stubs_ir(rt_kept)
    code0 = xa_elf_code_off()
    sst0 = [code0, {}, None]
    sst1a = xa_stream_add_ir(tramp_ir, vbase, sst0)
    sst1 = (sst1a if (stub_ir is None) else xa_stream_add_ir(stub_ir, vbase, sst1a))
    tbl1 = xa_m4b_merge_tbl(nth(1, sst1), tbl)
    ref_m1 = xa_air_m4b_collect_codeacc_lbls(nth(2, sst1), ref_m)
    chunks = xa_stream_resolve_loop(nth(2, sst1), tbl1, None)
    bs = xa_chunks_to_bytes(chunks)
    s0 = xa_m4b_collect_stub_vas(tramp_ir, tbl1, {}, None)
    s1 = xa_m4b_collect_stub_vas(stub_ir, tbl1, {}, None)
    return cons([al_wrap((nth(0, sst1) - code0)), xa_m4b_sha256_hex(bs), xa_append_fast(s0, s1)], ref_m1)

# Convert `(lbl . off)` pairs from `xa-rt-bss-split` into `(lbl off)` lists for S-expression serialization.
# local
def xa_m4b_bss_pairs_to_lists(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        return xa_m4b_bss_pairs_to_lists(tail(ps), cons([head(head(ps)), tail(head(ps))], acc))

# Validate that `ps` is a proper list of `(id . str)` pairs with non-negative integer ids and string values.
# local
def xa_m4b_init_pairs_ok_p(ps):
    if (ps is None):
        return True
    elif (not pairp(ps)):
        return None
    elif (pairp(head(ps)) and
        numberp(head(head(ps))) and
        (head(head(ps)) >= 0) and
        stringp(tail(head(ps)))):
        return xa_m4b_init_pairs_ok_p(tail(ps))
    else:
        return None

# Validate that `qs` is a proper list of `(qid . qval)` pairs with non-negative integer ids.
# local
def xa_m4b_init_quos_ok_p(qs):
    if (qs is None):
        return True
    elif (not pairp(qs)):
        return None
    elif (pairp(head(qs)) and numberp(head(head(qs))) and (head(head(qs)) >= 0)):
        return xa_m4b_init_quos_ok_p(tail(qs))
    else:
        return None

# Build a `str -> id` lookup map from validated `(id . str)` pairs.
# local
def xa_m4b_init_pairs_to_map(ps, m):
    if (ps is None):
        return m
    else:
        return xa_m4b_init_pairs_to_map(tail(ps), map_put(m, tail(head(ps)), head(head(ps))))

# True when `ufns` contains a verified user function with label `flbl`.
# local
def xa_m4b_ufn_has_p(ufns, flbl):
    if (ufns is None):
        return None
    elif al_equal(nth(0, head(ufns)), flbl):
        return True
    else:
        return xa_m4b_ufn_has_p(tail(ufns), flbl)

# Regenerate `xa_init_program` bytes from validated `init-args` using the trusted init generator and resolve against `tbl`.
# Returns `((init-va init-len init-sha256) . ref-m)`.
# local
def xa_m4b_pin_init(init_args, ufns, o2_p, tbl, vbase, ref_m):
    if (not (pairp(init_args) and al_num_eq(xa_list_len(init_args), 7))):
        raise RuntimeError("malformed init-args for xa_init_program regeneration")
    else:
        xcmid = nth(0, init_args)
        top_fn = nth(1, init_args)
        has_top = nth(2, init_args)
        symord = nth(3, init_args)
        bigord = nth(4, init_args)
        strord = nth(5, init_args)
        quos = nth(6, init_args)
        init_va = xa_lbl_get_val("xa_init_program", tbl)
        if (not numberp(init_va)):
            raise RuntimeError("missing xa_init_program label in grounding table")
        elif (not (numberp(xcmid) and
            (xcmid >= 0) and
            stringp(top_fn) and
            ((has_top is None) or al_eq(has_top, True)))):
            raise RuntimeError("invalid init-args header fields")
        elif (al_truthy(has_top) and (not al_truthy(xa_m4b_ufn_has_p(ufns, ("xfn_" + top_fn))))):
            raise RuntimeError(("init-args top-fn is not a verified user function: " + top_fn))
        elif (not (al_truthy(xa_m4b_init_pairs_ok_p(symord)) and
            al_truthy(xa_m4b_init_pairs_ok_p(bigord)) and
            al_truthy(xa_m4b_init_pairs_ok_p(strord)) and
            al_truthy(xa_m4b_init_quos_ok_p(quos)))):
            raise RuntimeError("malformed init-args literal/quote tables")
        else:
            cmod_init = make_xa_cmod(
                None,
                None,
                xcmid,
                {},
                None,
                {},
                None,
                ([True] if al_truthy(has_top) else None),
                {},
                xa_m4b_init_pairs_to_map(symord, {}),
                reverse(symord),
                xa_m4b_init_pairs_to_map(strord, {}),
                reverse(strord),
                xa_m4b_init_pairs_to_map(bigord, {}),
                reverse(bigord),
                reverse(quos),
                None,
                {},
                {},
                None,
                {},
                None,
                "",
                None,
                o2_p,
                None,
                None
            )
            pos0 = al_wrap((init_va - vbase))
            res = xa_air_m4b_compile_init_program(cmod_init, top_fn, [pos0, {}, None])
            sst1 = tail(res)
            tbl1 = xa_m4b_merge_tbl(nth(1, sst1), tbl)
            ref_m1 = xa_air_m4b_collect_codeacc_lbls(nth(2, sst1), ref_m)
            chunks = xa_stream_resolve_loop(nth(2, sst1), tbl1, None)
            bs = xa_chunks_to_bytes(chunks)
            return cons([init_va, al_wrap((nth(0, sst1) - pos0)), xa_m4b_sha256_hex(bs)], ref_m1)

# Trusted verifier grounding entrypoint: independently rebuilds runtime `data-objs`, file-backed runtime data bytes,
# relocated BSS, trampoline/stub prefix, `xa_init_program`, template-backed `rt` items, roots/fpre, and user `MACH-INSTS`.
def xa_m4b_verify_grounding(req):
    bclo_refs = nth(0, req)
    jit_syms = nth(1, req)
    datavaddr = nth(2, req)
    vbase = nth(3, req)
    lbl_pairs = nth(4, req)
    ufns = nth(5, req)
    rt_items = nth(6, req)
    opts = nth(7, req)
    init_args = nth(8, req)
    o2_p = nth(0, opts)
    cli_main_p = nth(1, opts)
    core_roots = xa_air_rt_compact_core_roots()
    err_roots = xa_air_m4b_tmpl_err_roots(core_roots, None)
    fpre_names = map_keys(xa_be_x64_fpx_user_table())
    tbl = xa_m4b_lbl_pairs_to_tbl(lbl_pairs, {})
    stub_pr = xa_m4b_pin_stubs(cli_main_p, rt_items, tbl, vbase, {})
    stub_pin = head(stub_pr)
    index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts())
    rt_pr = xa_m4b_reencode_rt_loop(rt_items, index, o2_p, tbl, tail(stub_pr), None)
    rt_reenc = head(rt_pr)
    u_pr = xa_m4b_reencode_user_loop(ufns, vbase, tbl, tail(rt_pr), None)
    reenc = head(u_pr)
    init_pr = xa_m4b_pin_init(init_args, ufns, o2_p, tbl, vbase, tail(u_pr))
    init_pin = head(init_pr)
    live_lbls = tail(init_pr)
    rtdata = xa_air_m4b_rt_data_shaken(bclo_refs, jit_syms, live_lbls)
    rt_split = xa_rt_bss_split(rtdata, 0, 49)
    prd = xa_pass1_data(head(rt_split), 0, datavaddr, {})
    rtdsz = head(tail(prd))
    rt_fb_objs = reverse(xa_m4b_data_objs_walk(head(prd), 0, datavaddr, None, 0, None))
    rt_bss_size = head(tail(rt_split))
    rt_bss_lbls = xa_m4b_bss_pairs_to_lists(tail(tail(rt_split)), None)
    rt_fb_bytes = xa_chunks_to_bytes(reverse(xa_pass2_raw_loop(head(rt_split), 0, datavaddr, tbl, None)))
    rt_fb_sha = xa_m4b_sha256_hex(rt_fb_bytes)
    return [
        rt_fb_objs,
        rtdsz,
        rt_bss_size,
        rt_bss_lbls,
        core_roots,
        err_roots,
        fpre_names,
        reenc,
        rt_fb_sha,
        stub_pin,
        rt_reenc,
        init_pin
    ]

