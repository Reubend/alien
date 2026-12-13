# [Alien pure view (python) | 190 fns, 0 structs | 2 effectful]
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
def al_len(v):  # len: nil -> 0, strings are byte strings (UTF-8 length), vectors/lists by element count
    return 0 if v is None else (len(v.encode("utf-8", "surrogateescape")) if isinstance(v, str) else len(v))
def al_vec_ref(v, i): return v[i]  # negative i counts from the end; out of range is an error
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Keep the scaffolding readiness query until all SIMD128 lowering has moved to this shard.
def xa_be_wasm_vec_ready_p():
    return None

# Select the exact fused helper at the AIR precision; subtraction is a distinct operation, not a negation.
# local
def xa_be_wasm_fma_helper(f32p, sub_p):
    if al_truthy(sub_p):
        if al_truthy(f32p):
            return "rt_fmsub_soft_f32"
        else:
            return "rt_fmsub_soft_f64"
    elif al_truthy(f32p):
        return "rt_fma_soft_f32"
    else:
        return "rt_fma_soft_f64"

# Lower scalar fused add or c - a*b without an intermediate floating-point operation or width change.
def xa_be_wasm_emit_fma(ins, sub_p, fx, mc, acc):
    d = head(xa_air_inst_dsts(ins))
    f32p = al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(d)), "f32")
    vt = (125 if al_truthy(f32p) else 124)
    r = xa_be_wasm_ops(xa_air_inst_args(ins), [vt, vt, vt], fx, mc, acc)
    a = xa_obj_wasm_call(xa_be_wasm_fidx(xa_be_wasm_fma_helper(f32p, sub_p), tail(r)), head(r))
    return cons(xa_be_wasm_set(xa_air_v_dst_name(d), vt, fx, a), tail(r))

# Map both FP16 shapes to the same exact bit-conversion ABI.
# local
def xa_be_wasm_f16_helper(widen_p):
    if al_truthy(widen_p):
        return "rt_f16_to_f32"
    else:
        return "rt_f32_to_f16"

# Convert a raw half word or a binary32 value without routing through binary64.
def xa_be_wasm_emit_f16(ins, widen_p, fx, mc, acc):
    d = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    r = xa_be_wasm_op(head(xa_air_inst_args(ins)), (126 if al_truthy(widen_p) else 125), None, fx, mc, acc)
    a = xa_obj_wasm_call(xa_be_wasm_fidx(xa_be_wasm_f16_helper(widen_p), tail(r)), head(r))
    return cons(xa_be_wasm_set(d, (125 if al_truthy(widen_p) else 126), fx, a), tail(r))

# Push one native-width lane without promoting f32 or altering its bit pattern.
# local
def xa_be_wasm_lane(op, code, k, fx, mc, acc):
    r = xa_be_wasm_op(op, 123, None, fx, mc, acc)
    return cons(xa_obj_wasm_simd_lane(code, k, head(r)), tail(r))

# Rebuild a fused float vector by applying the exact scalar helper independently to each lane.
# local
def xa_be_wasm_vfma_lanes(args, f32p, k, n, call_idx, fx, mc, acc):
    if (k >= n):
        return cons(acc, mc)
    else:
        code = (31 if al_truthy(f32p) else 33)
        ra = xa_be_wasm_lane(nth(0, args), code, k, fx, mc, acc)
        rb = xa_be_wasm_lane(nth(1, args), code, k, fx, tail(ra), head(ra))
        rc = xa_be_wasm_lane(nth(2, args), code, k, fx, tail(rb), head(rb))
        a = xa_obj_wasm_simd_lane((32 if al_truthy(f32p) else 34), k, xa_obj_wasm_call(call_idx, head(rc)))
        return xa_be_wasm_vfma_lanes(args, f32p, al_wrap((k + 1)), n, call_idx, fx, tail(rc), a)

# Lower integer v.fma lanes as a wrapping product and wrapping sum.
# local
def xa_be_wasm_vfma_int(args, ety, fx, mc, acc):
    a = nth(0, args)
    b = nth(1, args)
    r0 = (
        xa_be_wasm_emit_v_i8mul(a, b, fx, mc, acc)
        if al_equal(ety, "i8")
        else xa_be_wasm_vpush2(a, b, xa_be_wasm_vbin_code("v.mul", ety), fx, mc, acc)
    )
    r1 = xa_be_wasm_op(nth(2, args), 123, None, fx, tail(r0), head(r0))
    return cons(xa_obj_wasm_simd(xa_be_wasm_vbin_code("v.add", ety), head(r1)), tail(r1))

# Select lane-wise exact float fusion or the existing wrapping integer behavior for v.fma.
def xa_be_wasm_emit_vfma(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    d = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(head(args), fx))
    ety = head(vi)
    r = (
        (
            lambda f32p:
                (
                    lambda idx:
                        (
                            lambda r0:
                                xa_be_wasm_vfma_lanes(args, f32p, 0, nth(1, vi), idx, fx, tail(r0), head(r0))
                        )(xa_be_wasm_op(head(args), 123, None, fx, mc, acc))
                )(xa_be_wasm_fidx(xa_be_wasm_fma_helper(f32p, None), mc))
        )(al_equal(ety, "f32"))
        if al_truthy(xa_be_wasm_vfl_p(ety))
        else xa_be_wasm_vfma_int(args, ety, fx, mc, acc)
    )
    return cons(xa_be_wasm_set(d, 123, fx, head(r)), tail(r))

# Widen four unsigned half-word patterns from the selected half of the source vector.
# local
def xa_be_wasm_vf16_widen(src, base, k, idx, fx, mc, acc):
    if (k >= 4):
        return cons(acc, mc)
    else:
        r = xa_be_wasm_lane(src, 25, al_wrap((base + k)), fx, mc, acc)
        a = xa_obj_wasm_simd_lane(32, k, xa_obj_wasm_call(idx, cons(173, head(r))))
        return xa_be_wasm_vf16_widen(src, base, al_wrap((k + 1)), idx, fx, tail(r), a)

# Round four binary32 lanes and insert the returned half words at the given result offset.
# local
def xa_be_wasm_vf16_narrow(src, base, k, idx, fx, mc, acc):
    if (k >= 4):
        return cons(acc, mc)
    else:
        r = xa_be_wasm_lane(src, 31, k, fx, mc, acc)
        a = xa_obj_wasm_simd_lane(26, al_wrap((base + k)), cons(167, xa_obj_wasm_call(idx, head(r))))
        return xa_be_wasm_vf16_narrow(src, base, al_wrap((k + 1)), idx, fx, tail(r), a)

# Build the FP16 SIMD result entirely on the operand stack, without raw shadow-stack scratch.
def xa_be_wasm_emit_vf16(ins, widen_p, fx, mc, acc):
    args = xa_air_inst_args(ins)
    d = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    idx = xa_be_wasm_fidx(xa_be_wasm_f16_helper(widen_p), mc)
    a0 = xa_obj_wasm_simd_bytes(12, xa_be_wasm_vconst_rep(0, 8, 2, None), acc)
    r = (
        xa_be_wasm_vf16_widen(head(args), al_wrap((4 * xa_air_v_op_arg1(nth(1, args)))), 0, idx, fx, mc, a0)
        if al_truthy(widen_p)
        else (
            lambda lo:
                xa_be_wasm_vf16_narrow(nth(1, args), 4, 0, idx, fx, tail(lo), head(lo))
        )(xa_be_wasm_vf16_narrow(head(args), 0, 0, idx, fx, mc, a0))
    )
    return cons(xa_be_wasm_set(d, 123, fx, head(r)), tail(r))

# True when reversed local-type list `lts` contains at least one `v128` (123) local.
def xa_be_wasm_has_v128_local_p(lts):
    if (lts is None):
        return None
    elif al_num_eq(head(lts), 123):
        return True
    else:
        return xa_be_wasm_has_v128_local_p(tail(lts))

# Push a signed byte dot's four pair sums from the selected half of both inputs.
# local
def xa_be_wasm_sdot_byte_half(a, b, extend, fx, mc, acc):
    ra = xa_be_wasm_op(a, 123, None, fx, mc, acc)
    rb = xa_be_wasm_op(b, 123, None, fx, tail(ra), xa_obj_wasm_simd(extend, head(ra)))
    return cons(xa_obj_wasm_simd(186, xa_obj_wasm_simd(extend, head(rb))), tail(rb))

# True when any instruction in block `insts` is `v.sdot` (needs `tv0`/`tv1` v128 scratch locals).
# local
def xa_be_wasm_insts_has_sdot_p(insts, i, n):
    if (i >= n):
        return None
    elif al_equal(str(xa_air_inst_op(xa_air_v_inst_at(insts, i))), "v.sdot"):
        return True
    else:
        return xa_be_wasm_insts_has_sdot_p(insts, al_wrap((i + 1)), n)

# True when any block in `blks` contains a `v.sdot` instruction.
def xa_be_wasm_fn_has_sdot_p(blks, bi, nb):
    if (bi >= nb):
        return None
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        if al_truthy(xa_be_wasm_insts_has_sdot_p(insts, 0, xa_air_v_ninsts(insts))):
            return True
        else:
            return xa_be_wasm_fn_has_sdot_p(blks, al_wrap((bi + 1)), nb)

# Combine cached low/high pair-sum locals (`tv0`, `tv1`) via an `i8x16.shuffle` mask.
# local
def xa_be_wasm_sdot_shuf_locals(tv0, tv1, mask, acc):
    return xa_obj_wasm_simd_bytes(13, mask, xa_obj_wasm_local_get(tv1, xa_obj_wasm_local_get(tv0, acc)))

# Lower signed dot and add the i32x4 accumulator with wrapping SIMD128 addition; caches each i8 half once in tv0/tv1.
def xa_be_wasm_emit_vsdot(ins, fx, mc, acc):
    args = xa_air_inst_args(ins)
    a = nth(1, args)
    b = nth(2, args)
    d0 = xa_air_v_dst_name(head(xa_air_inst_dsts(ins)))
    ety = head(xa_be_wasm_vinfo(xa_be_wasm_vop_ty(a, fx)))
    if al_equal(ety, "i16"):
        r0 = xa_be_wasm_op(head(args), 123, None, fx, mc, acc)
        r = xa_be_wasm_vpush2(a, b, 186, fx, tail(r0), head(r0))
        return cons(xa_be_wasm_set(d0, 123, fx, xa_obj_wasm_simd(174, head(r))), tail(r))
    else:
        tv0 = fx.get("tv0")
        tv1 = fx.get("tv1")
        lo = xa_be_wasm_sdot_byte_half(a, b, 135, fx, mc, acc)
        hi = xa_be_wasm_sdot_byte_half(a, b, 136, fx, tail(lo), xa_obj_wasm_local_set(tv0, head(lo)))
        r0 = xa_be_wasm_op(head(args), 123, None, fx, tail(hi), xa_obj_wasm_local_set(tv1, head(hi)))
        ev = xa_be_wasm_sdot_shuf_locals(tv0, tv1, [0, 1, 2, 3, 8, 9, 10, 11, 16, 17, 18, 19, 24, 25, 26, 27], head(r0))
        od = xa_be_wasm_sdot_shuf_locals(tv0, tv1, [4, 5, 6, 7, 12, 13, 14, 15, 20, 21, 22, 23, 28, 29, 30, 31], ev)
        return cons(xa_be_wasm_set(d0, 123, fx, xa_obj_wasm_simd(174, xa_obj_wasm_simd(174, od))), tail(r0))

# Lower one zero-argument AIR-L SIMD test body with the ordinary function encoder and memory-check stub.
def xa_be_wasm_sdot_fixture_bytes(src):
    parsed = xa_air_parse_str(src)
    m = (raise_err(tail(parsed)) if al_truthy(xa_air_err_p(parsed)) else tail(parsed))
    ok = xa_air_verify_mod_opts(m, True)
    fns = (
        xa_air_mod_funcs(m)
        if al_truthy(head(ok))
        else raise_err(xa_air_drv_join_errs(nth(1, ok), ""))
    )
    infos = map_put(map_put(map_put({}, "rt_wasm_oob_trap", [0]), "rt_wasm_stack_trap", [0]), "__wasm_chk16_off", [2])
    mc = map_put(map_put({}, "nogc", {}), "fns", infos)
    chk = nth(1, xa_be_wasm_stub_body("__wasm_chk16_off", mc))
    return xa_obj_wasm_emit(
        [
            cons(sym("types"), [[None, [126]], [None, None], [[126, 126], [127]]]),
            cons(sym("imports"), [["host", "trap", 1], ["host", "unused", 1]]),
            cons(sym("funcs"), [[2, None, reverse(chk)], xa_be_wasm_simd_fn(head(fns), 0, 0, mc)]),
            cons(sym("memory"), [19, 19]),
            cons(sym("globals"), xa_be_wasm_globals(1245184, 0, 0, mc)),
            cons(sym("exports"), [["check", 0, 3], ["memory", 2, 0]])
        ]
    )

# Use the production shaker and emitter for raw SIMD tests that require exact runtime fallbacks.
# local
# !caps: (!io !fs-ro !exec !try !jit)
def xa_be_wasm_fpx_fixture_bytes(src):
    parsed = xa_air_parse_str(src)
    raw = (raise_err(tail(parsed)) if al_truthy(xa_air_err_p(parsed)) else tail(parsed))
    verified = xa_air_m4b_require_verified(xa_air_verify_mod_opts(raw, True))
    td = xa_tgt_lookup("wasm32-unknown-unknown")
    p = xa_obj_prep_lmod(
        [
            [sym("extern-c"), sym("dummy"), "dummy", None, sym("->"), sym("i64")],
            [sym("def"), sym("noop"), None, sym("!ffi"), [sym("dummy")]]
        ],
        td,
        None,
        "",
        None,
        None,
        "all",
        True,
        None,
        None,
        None,
        None
    )
    prepared = nth(1, p)
    m = xa_air_mk_mod(
        "fixture",
        xa_air_mod_data(prepared),
        xa_append_fast(xa_air_mod_funcs(raw), xa_air_mod_funcs(prepared)),
        cons("privileged", xa_air_mod_attrs(prepared))
    )
    return xa_be_wasm_compile_mod(
        nth(0, p),
        m,
        nth(2, p),
        nth(3, p),
        nth(4, p),
        None,
        "",
        None,
        nth(6, p),
        td,
        65536
    )

# Write the signed-dot encoding fixture or a full-runtime FP regression fixture.
# !caps: (!io !fs !exec !try !jit)
def xa_be_wasm_sdot_fixture_cli():
    args = xa_obj_cli_after_dd(sys_argv())
    src = read_file(head(args))
    xa_obj_write_file(
        nth(1, args),
        (
            xa_be_wasm_fpx_fixture_bytes(src)
            if al_truthy(nth(2, args))
            else xa_be_wasm_sdot_fixture_bytes(src)
        )
    )
    return 0

# Resolve and validate wasm32 linear-memory limits and import mode, returning `(list init-pages max-pages import-p)`.
# The maximum must hold the static image plus the startup heap (xa-be-wasm-init-heap-pages), and an imported memory
# owns the `env.memory` import name, which no function import of `imports` may reuse (the module could never link).
# Placed in this shard to keep xa_be_wasm.aln below the 3,000-line file cap.
def xa_be_wasm_mem_plan(image_pages, wasi, imports, mc):
    raw_max = xa_be_wasm_o(mc, "max-pages")
    max_pages = (raw_max if numberp(raw_max) else xa_be_wasm_max_pages())
    _mchk = (
        raise_err(("xa-be-wasm: invalid max-pages " + str(max_pages) + " (expected 1..65536)"))
        if ((max_pages < 1) or (max_pages > 65536))
        else True
    )
    imp_mem = al_bool((not (xa_be_wasm_o(mc, "import-memory") is None)))
    _ichk = (
        raise_err("xa-be-wasm: --wasm-import-memory is only supported on wasm32-web (wasm32-unknown-unknown)")
        if (al_truthy(imp_mem) and al_truthy(wasi))
        else True
    )
    _cchk = (
        raise_err(("xa-be-wasm: --wasm-import-memory reserves the env.memory import, but extern-c symbol " + "\"memory\" also imports env.memory (rename the extern-c symbol)"))
        if (al_truthy(imp_mem) and al_truthy(xa_be_wasm_env_import_p(imports, "memory")))
        else True
    )
    raw_min = xa_be_wasm_o(mc, "min-pages")
    min_pages = (raw_min if numberp(raw_min) else (max_pages if (max_pages < 128) else 128))
    _nchk = (
        raise_err(("xa-be-wasm: min-pages (" + str(min_pages) + ") exceeds max-pages (" + str(max_pages) + ")"))
        if ((min_pages < 1) or (min_pages > max_pages))
        else True
    )
    init_pages = (image_pages if (image_pages > min_pages) else min_pages)
    heap_pages = xa_be_wasm_init_heap_pages(mc)
    need_pages = al_wrap((image_pages + heap_pages))
    if al_truthy((
        al_bool((image_pages > max_pages))
        if al_num_eq(heap_pages, 0)
        else al_bool((image_pages >= max_pages))
    )):
        raise RuntimeError(("xa-be-wasm: static image (" + str(image_pages) + " pages) meets or exceeds wasm32 memory maximum (" + str(max_pages) + " pages)"))
    elif (need_pages > max_pages):
        raise RuntimeError(("xa-be-wasm: wasm32 memory maximum (" + str(max_pages) + " pages) cannot hold the static image (" + str(image_pages) + " pages) plus the runtime startup heap; it needs at least " + str(need_pages) + " pages"))
    else:
        return [init_pages, max_pages, imp_mem]

# Whole 64 KiB pages the runtime maps above the static image while it starts (rt_init_main_tc): the --gc-size
# nursery and the 135168-byte symbol table (0 when proven zero-heap & zero-syms).
def xa_be_wasm_init_heap_pages(mc):
    caps = mc.get("caps")
    if ((not (caps is None)) and (caps.get("uses-heap") is None) and (caps.get("uses-syms") is None)):
        return 0
    else:
        nb = xa_be_wasm_mg(mc, "nursery")
        return al_div(al_wrap((al_wrap(((nb if numberp(nb) else 4194304) + 135168)) + 65535)), 65536)

# True when an import entry of `imps` (`(module field ...)`) is `env.<field>`.
def xa_be_wasm_env_import_p(imps, field):
    if (imps is None):
        return None
    elif (al_equal(nth(0, head(imps)), "env") and al_equal(nth(1, head(imps)), field)):
        return True
    else:
        return xa_be_wasm_env_import_p(tail(imps), field)

# Scan one forward unresolved Wasm body for direct call/ref targets (`call`/`return_call`/`ref.func`/`tbr`),
# data-label placeholders (`a32`/`a64`), and lazy thunk-slot placeholders (`tslot`).
def xa_be_wasm_scan_rec_body(xs, oob_fidx, tgs, refs, tns):
    if (xs is None):
        return [tgs, refs, tns]
    elif pairp(head(xs)):
        h = head(head(xs))
        if (al_eq(h, sym("a32")) or al_eq(h, sym("a64"))):
            return xa_be_wasm_scan_rec_body(tail(xs), oob_fidx, tgs, cons(nth(1, head(xs)), refs), tns)
        elif al_eq(h, sym("tslot")):
            return xa_be_wasm_scan_rec_body(tail(xs), oob_fidx, tgs, refs, cons(nth(1, head(xs)), tns))
        elif al_eq(h, sym("tbr")):
            return xa_be_wasm_scan_rec_body(tail(xs), oob_fidx, cons(oob_fidx, tgs), refs, tns)
        else:
            return xa_be_wasm_scan_rec_body(tail(xs), oob_fidx, tgs, refs, tns)
    elif (al_num_eq(head(xs), 16) or al_num_eq(head(xs), 18) or al_num_eq(head(xs), 210)):
        r = xa_obj_wasm_pp_uleb(tail(xs), 0, 1)
        return xa_be_wasm_scan_rec_body(tail(r), oob_fidx, cons(head(r), tgs), refs, tns)
    else:
        return xa_be_wasm_scan_rec_body(head(xa_obj_wasm_pp_copy_imm(head(xs), tail(xs), None)), oob_fidx, tgs, refs, tns)

# Scan all pre-finished records starting at index `idx`, building `(list callmap refmap tslotmap)`.
def xa_be_wasm_scan_recs(recs, idx, oob_fidx, cmap, rmap, tmap):
    if (recs is None):
        return [cmap, rmap, tmap]
    else:
        sr = xa_be_wasm_scan_rec_body(reverse(nth(4, head(recs))), oob_fidx, None, None, None)
        return xa_be_wasm_scan_recs(tail(recs), al_wrap((idx + 1)), oob_fidx, map_put(cmap, idx, nth(0, sr)), map_put(rmap, idx, nth(1, sr)), map_put(tmap, idx, nth(2, sr)))

# First non-label opcode in a forward data block, or -1 if none.
# local
def xa_be_wasm_blk_first_op(ins):
    if (ins is None):
        return -1
    elif al_num_eq(head(head(ins)), 0):
        return xa_be_wasm_blk_first_op(tail(ins))
    else:
        return head(head(ins))

# Finalize one reversed data block with its leading align directives, enforcing align8 before quad/zero payloads.
# local
def xa_be_wasm_finalize_blk(al_rev, body_rev):
    body = reverse(body_rev)
    fop = xa_be_wasm_blk_first_op(body)
    if pairp(al_rev):
        return xa_append_fast(reverse(al_rev), body)
    elif (al_num_eq(fop, 46) or al_num_eq(fop, 47) or al_num_eq(fop, 49)):
        return cons([50], body)
    else:
        return body

# True when reversed block body `body` contains any data payload op (anything other than label/align8/align16).
# local
def xa_be_wasm_body_has_payload_p(body):
    if (body is None):
        return None
    else:
        op = head(head(body))
        if (al_num_eq(op, 0) or al_num_eq(op, 50) or al_num_eq(op, 51)):
            return xa_be_wasm_body_has_payload_p(tail(body))
        else:
            return True

# Split normalized data IR into atomic `(list labels insts)` blocks, keeping `rt_static_roots_start..end` contiguous.
# Fails closed if any data payload appears without a preceding label.
def xa_be_wasm_split_data_blocks(ins, al, lbls, body, in_roots, acc):
    if (ins is None):
        if (pairp(body) and (lbls is None)):
            raise RuntimeError("xa-be-wasm-split-data-blocks: unlabeled data item")
        else:
            return reverse((cons([lbls, xa_be_wasm_finalize_blk(al, body)], acc) if pairp(lbls) else acc))
    else:
        x = head(ins)
        op = head(x)
        if al_truthy(in_roots):
            lbls1 = (cons(nth(1, x), lbls) if al_num_eq(op, 0) else lbls)
            body1 = cons(x, body)
            if (al_num_eq(op, 0) and al_equal(nth(1, x), "rt_static_roots_end")):
                return xa_be_wasm_split_data_blocks(tail(ins), None, None, None, None, cons([lbls1, xa_be_wasm_finalize_blk(al, body1)], acc))
            else:
                return xa_be_wasm_split_data_blocks(tail(ins), al, lbls1, body1, True, acc)
        elif (al_num_eq(op, 50) or al_num_eq(op, 51)):
            if al_truthy(xa_be_wasm_body_has_payload_p(body)):
                if (lbls is None):
                    raise RuntimeError("xa-be-wasm-split-data-blocks: unlabeled data item")
                else:
                    return xa_be_wasm_split_data_blocks(tail(ins), [x], None, None, None, cons([lbls, xa_be_wasm_finalize_blk(al, body)], acc))
            elif pairp(body):
                return xa_be_wasm_split_data_blocks(tail(ins), al, lbls, cons(x, body), None, acc)
            else:
                return xa_be_wasm_split_data_blocks(tail(ins), cons(x, al), lbls, body, None, acc)
        elif al_num_eq(op, 0):
            nm = nth(1, x)
            if al_equal(nm, "rt_static_roots_start"):
                if (pairp(body) and (lbls is None)):
                    raise RuntimeError("xa-be-wasm-split-data-blocks: unlabeled data item")
                else:
                    acc1 = (cons([lbls, xa_be_wasm_finalize_blk(al, body)], acc) if pairp(lbls) else acc)
                    return xa_be_wasm_split_data_blocks(tail(ins), (None if pairp(body) else al), [nm], [x], True, acc1)
            elif al_truthy(xa_be_wasm_body_has_payload_p(body)):
                if (lbls is None):
                    raise RuntimeError("xa-be-wasm-split-data-blocks: unlabeled data item")
                else:
                    return xa_be_wasm_split_data_blocks(tail(ins), None, [nm], [x], None, cons([lbls, xa_be_wasm_finalize_blk(al, body)], acc))
            else:
                return xa_be_wasm_split_data_blocks(tail(ins), al, cons(nm, lbls), cons(x, body), None, acc)
        elif (lbls is None):
            raise RuntimeError(("xa-be-wasm-split-data-blocks: unlabeled data item op " + str(op)))
        else:
            return xa_be_wasm_split_data_blocks(tail(ins), al, lbls, cons(x, body), None, acc)

# True when any label in `lbls` is present in `ref`.
# local
def xa_be_wasm_blk_live_p(lbls, ref):
    if (lbls is None):
        return None
    elif (not (ref.get(head(lbls)) is None)):
        return True
    else:
        return xa_be_wasm_blk_live_p(tail(lbls), ref)

# Collect quad-label references from every block in `blks` that is currently live in `ref`.
# local
def xa_be_wasm_filter_blks_refs(blks, ref):
    if (blks is None):
        return ref
    else:
        b = head(blks)
        return xa_be_wasm_filter_blks_refs(tail(blks), (
            xa_be_wasm_collect_data_refs(nth(1, b), ref)
            if al_truthy(xa_be_wasm_blk_live_p(head(b), ref))
            else ref
        ))

# Flatten instructions of all live blocks in `blks` in original emission order.
def xa_be_wasm_flatten_live_blks(blks, ref, acc):
    if (blks is None):
        return reverse(acc)
    else:
        b = head(blks)
        return xa_be_wasm_flatten_live_blks(tail(blks), ref, (xa_rev_prepend(nth(1, b), acc) if al_truthy(xa_be_wasm_blk_live_p(head(b), ref)) else acc))

# Insert every string in `xs` into label-set map `m`.
# local
def xa_be_wasm_put_lbls(xs, m):
    if (xs is None):
        return m
    else:
        return xa_be_wasm_put_lbls(tail(xs), map_put(m, head(xs), True))

# Add all data-label references of reachable function indices `ks` from `rmap` into `ref`.
# local
def xa_be_wasm_add_fidx_refs(ks, rmap, ref):
    if (ks is None):
        return ref
    else:
        return xa_be_wasm_add_fidx_refs(tail(ks), rmap, xa_be_wasm_put_lbls(rmap.get(head(ks)), ref))

# Compute least-fixpoint data reachability across `rt-blks`, `raw-blks`, `fnclos`, and `strs`.
# local
def xa_be_wasm_data_fix(mod, funord, strord, rt_blks, raw_blks, ref):
    ref1 = xa_be_wasm_filter_blks_refs(rt_blks, ref)
    ref2 = xa_be_wasm_filter_blks_refs(raw_blks, ref1)
    used_clos = xa_be_wasm_used_fnclos(funord, mod, ref2, None)
    used_strs = xa_be_wasm_used_strs(strord, mod, ref2, None)
    ref3 = xa_be_wasm_collect_data_refs(
        xa_norm_insts(reverse(xa_emit_data_fnclos(used_clos, mod, None))),
        ref2
    )
    ref4 = xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(xa_emit_data_strs(used_strs, mod, None))), ref3)
    if (al_len(ref4) > al_len(ref)):
        return xa_be_wasm_data_fix(mod, funord, strord, rt_blks, raw_blks, ref4)
    else:
        return [ref4, used_strs, used_clos]

# Collect all lazy thunk-slot function names referenced by reachable function indices `ks` via `tmap`.
# local
def xa_be_wasm_add_fidx_thunks(ks, tmap, acc):
    if (ks is None):
        return acc
    else:
        return xa_be_wasm_add_fidx_thunks(tail(ks), tmap, xa_rev_prepend(tmap.get(head(ks)), acc))

# Scan closure-thunk bodies for newly reached function names `fnms`, threading `(list seen-th ord-rev tgs refs)`.
# local
def xa_be_wasm_scan_thunks_list(fnms, mc3, oob_fidx, seen_th, ord_rev, tgs, refs):
    if (fnms is None):
        return [seen_th, ord_rev, tgs, refs]
    else:
        fnm = head(fnms)
        if ((fnm is None) or (not (seen_th.get(fnm) is None))):
            return xa_be_wasm_scan_thunks_list(tail(fnms), mc3, oob_fidx, seen_th, ord_rev, tgs, refs)
        else:
            sr = xa_be_wasm_scan_rec_body(reverse(xa_be_wasm_thunk_body(fnm, mc3)), oob_fidx, tgs, refs, None)
            return xa_be_wasm_scan_thunks_list(xa_append_fast(nth(2, sr), tail(fnms)), mc3, oob_fidx, map_put(seen_th, fnm, True), cons(fnm, ord_rev), nth(0, sr), nth(1, sr))

# Map reachable data labels `ks` that name code labels to their AIR function names onto `acc`.
# local
def xa_be_wasm_code_lbls_to_fnms(ks, mc3, acc):
    if (ks is None):
        return acc
    else:
        fnm = xa_be_wasm_code_lbl_name(head(ks), mc3)
        return xa_be_wasm_code_lbls_to_fnms(tail(ks), mc3, (acc if (fnm is None) else cons(fnm, acc)))

# Filter `tgs` to function indices not yet present in `seen`.
# local
def xa_be_wasm_unseen_tgs(tgs, seen, acc):
    if (tgs is None):
        return acc
    elif (not (seen.get(head(tgs)) is None)):
        return xa_be_wasm_unseen_tgs(tail(tgs), seen, acc)
    else:
        return xa_be_wasm_unseen_tgs(tail(tgs), seen, cons(head(tgs), acc))

# Iterate joint function + data + lazy closure-thunk reachability to a fixed point.
# local
def xa_be_wasm_joint_loop(roots, seen, seen_th, ord_rev, ref, cmap, rmap, tmap, mod, funord, strord, rt_blks, raw_blks, mc3, oob_fidx):
    seen1 = xa_obj_wasm_pp_reach(roots, cmap, seen)
    ks = map_keys(seen1)
    ref1 = xa_be_wasm_add_fidx_refs(ks, rmap, ref)
    df = xa_be_wasm_data_fix(mod, funord, strord, rt_blks, raw_blks, ref1)
    ref2 = nth(0, df)
    th_cands = xa_be_wasm_code_lbls_to_fnms(map_keys(ref2), mc3, xa_be_wasm_add_fidx_thunks(ks, tmap, None))
    tr = xa_be_wasm_scan_thunks_list(th_cands, mc3, oob_fidx, seen_th, ord_rev, None, None)
    seen_th2 = nth(0, tr)
    ord_rev2 = nth(1, tr)
    new_tgs = xa_be_wasm_unseen_tgs(nth(2, tr), seen1, None)
    ref3 = xa_be_wasm_put_lbls(nth(3, tr), ref2)
    if (pairp(new_tgs) or (al_len(ref3) > al_len(ref2)) or (al_len(seen_th2) > al_len(seen_th))):
        return xa_be_wasm_joint_loop(new_tgs, seen1, seen_th2, ord_rev2, ref3, cmap, rmap, tmap, mod, funord, strord, rt_blks, raw_blks, mc3, oob_fidx)
    else:
        return [seen1, ref3, nth(1, df), nth(2, df), reverse(ord_rev2)]

# Allocate final closure table slots 1..N in deterministic order for all surviving reached thunks.
# local
def xa_be_wasm_alloc_thunks(fnms, mc):
    if (fnms is None):
        return mc
    else:
        return xa_be_wasm_alloc_thunks(tail(fnms), tail(xa_be_wasm_thunk_slot(head(fnms), mc)))

# Filter public export names to functions whose static closure label is already live in `ref-final`.
# local
def xa_be_wasm_filter_live_exports(names, mod, ref_final, acc):
    if (names is None):
        return reverse(acc)
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        clbl = xa_clo_lbl_of(head(frec), fname, mod)
        return xa_be_wasm_filter_live_exports(tail(names), mod, ref_final, (cons(fname, acc) if (not (ref_final.get(clbl) is None)) else acc))

# Emit zero-initialized 8-byte slots for `xsym_*` / `xq_*` so the active data segment skips the zero run.
# local
def xa_be_wasm_emit_zero_slots(ents, pfx, mod, acc):
    if (ents is None):
        return acc
    else:
        return xa_be_wasm_emit_zero_slots(tail(ents), pfx, mod, xa_asm(acc, label(xa_obj_sym(pfx, head(head(ents)), mod)), quad_data(0)))

# Emit a packed byte blob of `(u32-le len, raw bytes)` entries for startup symbol or BigInt loops.
# local
def xa_be_wasm_emit_packed_blob(ents, acc):
    if (ents is None):
        return acc
    else:
        s = tail(head(ents))
        n = al_len(s)
        b0 = (n & 255)
        b1 = ((n >> 8) & 255)
        b2 = ((n >> 16) & 255)
        b3 = ((n >> 24) & 255)
        hdr = bytes_concat([bytes_byte(b0), bytes_byte(b1), bytes_byte(b2), bytes_byte(b3)])
        return xa_be_wasm_emit_packed_blob(tail(ents), cons([48, s], cons([48, hdr], acc)))

# Build the globals/slots/blobs prefix `d7` for live BigInts, quotes, symbols, static-quote DAGs, and mutable globals.
# local
def xa_be_wasm_build_d7(mod, lbigs, lquos, lsyms, qbss, qdata):
    d0a = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            xa_be_wasm_emit_zero_slots(lsyms, "xsym_", mod, __th_5)
                                    )(xa_asm_lbl("xa_wasm_sym_slots_start", __th_4))
                            )(xa_be_wasm_emit_zero_slots(lquos, "xq_", mod, __th_3))
                    )(xa_be_wasm_emit_zero_slots(lbigs, "xbig_", mod, __th_2))
            )(xa_asm_lbl("xa_wasm_big_slots_start", __th_1))
    )(xa_asm(None, label("xa_user_globals_start"), label("xa_const_globals_start")))
    d0b = (d0a if (qbss is None) else xa_append_fast(qbss, d0a))
    d0 = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            xa_asm_lbl("xa_user_globals_end", __th_5)
                                    )(xa_asm_lbl("xa_mut_globals_end", __th_4))
                            )(xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod)), mod, __th_3))
                    )(xa_asm_lbl("xa_mut_globals_start", __th_2))
            )(xa_asm_lbl("xa_const_globals_end", __th_1))
    )(d0b)
    d1 = (
        d0
        if (lsyms is None)
        else cons([50], xa_be_wasm_emit_packed_blob(lsyms, xa_asm(d0, label("xa_wasm_sym_blob"))))
    )
    d2 = (
        d1
        if (lbigs is None)
        else cons([50], xa_be_wasm_emit_packed_blob(lbigs, xa_asm(d1, label("xa_wasm_big_blob"))))
    )
    if (qdata is None):
        return d2
    else:
        return xa_append_fast(qdata, d2)

# Build `xa_exports_table` (only for live static closures) and `xa_prof_table` strictly when referenced in `ref-final`.
# local
def xa_be_wasm_build_tail_rev(mod, ref_final):
    t0 = (
        None
        if (ref_final.get("xa_exports_table") is None)
        else (
            lambda __th_1:
                (
                    lambda __th_2:
                        xa_emit_exports_term_onto(__th_2)
                )(xa_emit_data_exports_body(
                        xa_be_wasm_filter_live_exports(xa_export_names_for(mod), mod, ref_final, None),
                        mod,
                        __th_1
                    ))
        )(xa_asm(None, label("xa_exports_table")))
    )
    if (ref_final.get("xa_prof_table") is None):
        return t0
    else:
        return xa_emit_data_prof_table(mod, t0)

# True when data label `nm` belongs to a strictly immutable, read-only static constant family safe to deduplicate.
# local
def xa_be_wasm_imm_lbl_p(nm):
    return (
        al_or(
            string_eq_at(nm, 0, "xstr_"),
            lambda: al_or(
                string_eq_at(nm, 0, "xsymn_"),
                lambda: al_or(
                    string_eq_at(nm, 0, "xbign_"),
                    lambda: al_or(
                        string_eq_at(nm, 0, "xen_"),
                        lambda: al_or(
                            string_eq_at(nm, 0, "xbw_df64_"),
                            lambda: al_or(string_eq_at(nm, 0, "xbw_qsf64_"), lambda: string_eq_at(nm, 0, "xbw_dtv_"))
                        )
                    )
                )
            )
        )
        if stringp(nm)
        else None
    )

# Collect pure payload ops (`46`/`48`/`49`) immediately following an immutable label, returning `(list ok? payload rest)`.
# local
def xa_be_wasm_dedup_take(xs, acc):
    if (xs is None):
        return [al_bool((not (acc is None))), reverse(acc), None]
    else:
        op = head(head(xs))
        if (al_num_eq(op, 0) or al_num_eq(op, 50) or al_num_eq(op, 51)):
            return [al_bool((not (acc is None))), reverse(acc), xs]
        elif (al_num_eq(op, 46) or al_num_eq(op, 48) or al_num_eq(op, 49)):
            return xa_be_wasm_dedup_take(tail(xs), cons(head(xs), acc))
        else:
            return [None, None, xs]

# Deduplicate identical immutable static data blobs in normalized forward data IR `xs`, returning `(cons new-xs aliases)`.
def xa_be_wasm_dedup_loop(xs, pend_al, seen, aliases, acc):
    if (xs is None):
        return cons(reverse(acc), aliases)
    else:
        x = head(xs)
        op = head(x)
        if (al_num_eq(op, 50) or al_num_eq(op, 51)):
            return xa_be_wasm_dedup_loop(tail(xs), op, seen, aliases, cons(x, acc))
        elif (al_num_eq(op, 0) and al_truthy(xa_be_wasm_imm_lbl_p(nth(1, x)))):
            lbl = nth(1, x)
            tk = xa_be_wasm_dedup_take(tail(xs), None)
            if (not al_truthy(nth(0, tk))):
                return xa_be_wasm_dedup_loop(tail(xs), 0, seen, aliases, cons(x, acc))
            else:
                al = (pend_al if (pend_al > 0) else (50 if al_truthy(string_eq_at(lbl, 0, "xstr_")) else 0))
                key = format_sexp(cons(al, nth(1, tk)))
                canon = seen.get(key)
                if (canon is None):
                    return xa_be_wasm_dedup_loop(nth(2, tk), 0, map_put(seen, key, lbl), aliases, xa_rev_prepend(nth(1, tk), cons(x, acc)))
                else:
                    return xa_be_wasm_dedup_loop(nth(2, tk), 0, seen, map_put(aliases, lbl, canon), acc)
        else:
            return xa_be_wasm_dedup_loop(tail(xs), 0, seen, aliases, cons(x, acc))

# Bind deduplicated alias labels in `aliases` to their canonical label addresses in `amap`.
# local
def xa_be_wasm_apply_aliases(ks, aliases, amap):
    if (ks is None):
        return amap
    else:
        lbl = head(ks)
        a = amap.get(aliases.get(lbl))
        return xa_be_wasm_apply_aliases(tail(ks), aliases, (amap if (a is None) else map_put(amap, lbl, a)))

# Jointly shake wasm32 functions, runtime `.data`, pooled raw data, static closures, and interned strings.
# Deduplicates identical immutable static data blobs and returns `(list segs amap ffi-base ffi-limit mmap-base mc4 live-seen)`.
def xa_be_wasm_layout_data_shaken(pre_recs, nimp, export_fidxs, bclo_refs, mc3):
    mod = mc3.get("cmod")
    oob_fidx = xa_be_wasm_fidx("rt_wasm_oob_trap", mc3)
    sr = xa_be_wasm_scan_recs(pre_recs, nimp, oob_fidx, {}, {}, {})
    rt_blks = xa_be_wasm_split_data_blocks(xa_norm_insts(xa_be_wasm_rt_data(bclo_refs)), None, None, None, None, None)
    owndata = xa_be_wasm_own_data()
    d7 = xa_be_wasm_build_d7(mod, mc3.get("live-bigs"), mc3.get("live-quos"), mc3.get("live-syms"), mc3.get("qs-bss"), mc3.get("qs-data"))
    raw_blks = xa_be_wasm_split_data_blocks(xa_norm_insts(xa_air_pool_raw_data(xa_cmod_xcmdata(mod))), None, None, None, None, None)
    base_ref = (
        lambda __th_1:
            (
                lambda __th_2:
                    xa_be_wasm_collect_data_refs(xa_norm_insts(reverse(d7)), __th_2)
            )(xa_be_wasm_collect_data_refs(owndata, __th_1))
    )(map_put(map_put(map_put({}, "rt_static_roots_start", True), "rt_str_empty", True), "rt_semi_size", True))
    jf = xa_be_wasm_joint_loop(export_fidxs, {}, {}, None, base_ref, nth(0, sr), nth(1, sr), nth(2, sr), mod, xa_cmod_xcmfunord(mod), reverse(xa_cmod_xcmstrord(mod)), rt_blks, raw_blks, mc3, oob_fidx)
    live_seen = nth(0, jf)
    ref_final = nth(1, jf)
    mc3b = xa_be_wasm_alloc_thunks(nth(4, jf), mc3)
    tail_rev = xa_be_wasm_build_tail_rev(mod, ref_final)
    rtdata = xa_be_wasm_flatten_live_blks(rt_blks, ref_final, None)
    raw_kept = xa_be_wasm_flatten_live_blks(raw_blks, ref_final, None)
    own_kept = (
        xa_be_wasm_shake_own_data(owndata, ref_final, pairp(mc3b.get("thunk-ord")), None)
        if al_truthy(mc3b.get("mcu-nogc"))
        else owndata
    )
    udata = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    (
                                        lambda __th_5:
                                            (lambda __th_6: xa_norm_insts(__th_6))(reverse(__th_5))
                                    )(xa_rev_prepend(reverse(tail_rev), __th_4))
                            )(xa_emit_data_fnclos(nth(3, jf), mod, __th_3))
                    )(xa_rev_prepend(raw_kept, __th_2))
            )(xa_emit_data_strs(nth(2, jf), mod, __th_1))
    )(d7)
    data_raw = xa_append_fast(rtdata, xa_append_fast(udata, own_kept))
    dd = xa_be_wasm_dedup_loop(data_raw, 0, {}, {}, None)
    data_all = head(dd)
    daliases = tail(dd)
    base = xa_be_wasm_data_base(mc3b)
    p1 = xa_be_wasm_data_pass1(data_all, base, {})
    ffi_base = xa_be_wasm_align(
        (al_wrap((head(p1) + 4096)) if al_truthy(mc3b.get("mcu-nogc")) else head(p1)),
        65536
    )
    ffi_limit = (ffi_base + xa_be_wasm_ffi_size(mc3b))
    mmap_base = ffi_limit
    amap0 = xa_be_wasm_apply_aliases(map_keys(daliases), daliases, tail(p1))
    amap = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_be_wasm_mput("rt_wasm_ffi_limit", ffi_limit, __th_4)
                            )(xa_be_wasm_mput("rt_wasm_ffi_base", ffi_base, __th_3))
                    )(xa_be_wasm_mput("rt_wasm_mmap_base", mmap_base, __th_2))
            )(xa_be_wasm_mput("rt_wasm_scratch_cells", xa_be_wasm_scratch(mc3b), __th_1))
    )(amap0)
    p2 = xa_be_wasm_data_pass2(data_all, base, amap, mc3b, None)
    segs = xa_be_wasm_segments(reverse(head(p2)), base)
    return [segs, amap, ffi_base, ffi_limit, mmap_base, tail(p2), live_seen]

# Map every user function label (flbl and clbl) in `fn-lbl-map` back to its AIR function name.
# local
def xa_be_wasm_ufn_lbl_rev(flm, ks, m):
    if (ks is None):
        return m
    else:
        nm = head(ks)
        h = flm.get(nm)
        if (h is None):
            return xa_be_wasm_ufn_lbl_rev(flm, tail(ks), m)
        else:
            m1 = (map_put(m, nth(0, h), nm) if stringp(nth(0, h)) else m)
            m2 = (map_put(m1, nth(1, h), nm) if stringp(nth(1, h)) else m1)
            return xa_be_wasm_ufn_lbl_rev(flm, tail(ks), m2)

# Resolve an AIR callee or label string `s` to a user function name in `ufn-set`, or nil.
# local
def xa_be_wasm_ufn_resolve(s, ufn_set, lbl_rev):
    if (not stringp(s)):
        return None
    elif (not (ufn_set.get(s) is None)):
        return s
    else:
        hit = lbl_rev.get(s)
        if (stringp(hit) and (not (ufn_set.get(hit) is None))):
            return hit
        else:
            return None

# Collect user function names referenced by instructions `i..n-1` of a block.
# local
def xa_be_wasm_ufn_scan_insts(insts, i, n, ufn_set, lbl_rev, acc):
    if (i >= n):
        return acc
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        cand = (xa_air_v_callee_name(args) if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "h.clo.new")) else (str(xa_air_v_op_arg1(head(args))) if al_equal(op, "l.sym.addr") else None))
        hit = (None if (cand is None) else xa_be_wasm_ufn_resolve(cand, ufn_set, lbl_rev))
        return xa_be_wasm_ufn_scan_insts(insts, al_wrap((i + 1)), n, ufn_set, lbl_rev, (acc if (hit is None) else cons(hit, acc)))

# Collect user function names referenced by blocks `bi..nb-1` (instructions and terminators).
# local
def xa_be_wasm_ufn_scan_blks(blks, bi, nb, ufn_set, lbl_rev, acc):
    if (bi >= nb):
        return acc
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        a1 = xa_be_wasm_ufn_scan_insts(insts, 0, xa_air_v_ninsts(insts), ufn_set, lbl_rev, acc)
        tm = xa_air_blk_term(b)
        op = ("" if (tm is None) else str(xa_air_term_op(tm)))
        hit = (
            xa_be_wasm_ufn_resolve(xa_air_v_callee_name(xa_air_term_args(tm)), ufn_set, lbl_rev)
            if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u"))
            else None
        )
        return xa_be_wasm_ufn_scan_blks(blks, al_wrap((bi + 1)), nb, ufn_set, lbl_rev, (a1 if (hit is None) else cons(hit, a1)))

# Worklist DFS marking every user function transitively reachable from `wl`.
# local
def xa_be_wasm_ufn_reach(wl, seen, fn_map, ufn_set, lbl_rev):
    if (wl is None):
        return seen
    elif (not (seen.get(head(wl)) is None)):
        return xa_be_wasm_ufn_reach(tail(wl), seen, fn_map, ufn_set, lbl_rev)
    else:
        nm = head(wl)
        f = fn_map.get(nm)
        blks = (None if (f is None) else xa_air_fn_blocks(f))
        refs = (
            None
            if (blks is None)
            else xa_be_wasm_ufn_scan_blks(blks, 0, xa_air_v_nblks(blks), ufn_set, lbl_rev, None)
        )
        return xa_be_wasm_ufn_reach(xa_rev_prepend(refs, tail(wl)), map_put(seen, nm, True), fn_map, ufn_set, lbl_rev)

# Index AIR functions by name into `(cons name->fn name->t)`.
# local
def xa_be_wasm_index_fns(fns, fn_m, set_m):
    if (fns is None):
        return cons(fn_m, set_m)
    else:
        f = head(fns)
        nm = xa_air_fn_name(f)
        return xa_be_wasm_index_fns(tail(fns), map_put(fn_m, nm, f), map_put(set_m, nm, True))

# Collect export-c Alien target names into root list `acc`.
# local
def xa_be_wasm_exp_targets(exps, acc):
    if (exps is None):
        return acc
    else:
        return xa_be_wasm_exp_targets(tail(exps), cons(xa_ffi_exp_alien_fn(head(exps)), acc))

# Filter AIR functions to those marked in `seen`, preserving module order.
# local
def xa_be_wasm_filter_air_fns(fns, seen, acc):
    if (fns is None):
        return reverse(acc)
    else:
        f = head(fns)
        return xa_be_wasm_filter_air_fns(tail(fns), seen, (acc if (seen.get(xa_air_fn_name(f)) is None) else cons(f, acc)))

# Collect callback Alien target names from `cbs` into root list `acc`.
# local
def xa_be_wasm_cb_targets(cbs, acc):
    if (cbs is None):
        return acc
    else:
        return xa_be_wasm_cb_targets(tail(cbs), cons(nth(1, head(cbs)), acc))

# Map every live AIR function name in `kept` to its function code label `flbl` via `fn-lbl-map`.
# local
def xa_obj_kept_flbls(kept, flm, m):
    if (kept is None):
        return m
    else:
        nm = xa_air_fn_name(head(kept))
        h = flm.get(nm)
        return xa_obj_kept_flbls(tail(kept), flm, (map_put(m, nth(0, h), True) if (pairp(h) and stringp(nth(0, h))) else m))

# Shake dead user AIR functions from entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` and `ffi-callback`
# targets) before codegen & runtime lowering. Returns `(list shaken-lmod kept-fn-map kept-flbl-map)`.
def xa_obj_shake_user_lmod_pair(lmod, cmod, top_fn, fn_lbl_map, lib_p, exps, cbs):
    ufns = xa_air_mod_funcs(lmod)
    idx = xa_be_wasm_index_fns(ufns, {}, {})
    fn_m = head(idx)
    ufn_set = tail(idx)
    lbl_rev = xa_be_wasm_ufn_lbl_rev(fn_lbl_map, map_keys(fn_lbl_map), {})
    r0 = xa_be_wasm_cb_targets(cbs, xa_be_wasm_exp_targets(exps, None))
    r1 = (cons(top_fn, r0) if (stringp(top_fn) and (not (ufn_set.get(top_fn) is None))) else r0)
    r2 = (
        r1
        if al_truthy(lib_p)
        else (
            lambda ra:
                (cons("main", ra) if (not (ufn_set.get("main") is None)) else ra)
        )((cons("xa-cli-main", r1) if (not (ufn_set.get("xa-cli-main") is None)) else r1))
    )
    seen = xa_be_wasm_ufn_reach(r2, {}, fn_m, ufn_set, lbl_rev)
    kept = xa_be_wasm_filter_air_fns(ufns, seen, None)
    kflbls = xa_obj_kept_flbls(kept, fn_lbl_map, {})
    return [
        xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), kept, xa_air_mod_attrs(lmod)),
        seen,
        kflbls
    ]

# Shake dead user AIR functions from Wasm32 entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` targets) before
# runtime lowering so dead user modules never pull in runtime routines, symbols, or quotes.
def xa_be_wasm_shake_user_lmod(lmod, cmod, top_fn, fn_lbl_map, lib_p, exps):
    ufns = xa_air_mod_funcs(lmod)
    idx = xa_be_wasm_index_fns(ufns, {}, {})
    fn_m = head(idx)
    ufn_set = tail(idx)
    lbl_rev = xa_be_wasm_ufn_lbl_rev(fn_lbl_map, map_keys(fn_lbl_map), {})
    r0 = xa_be_wasm_exp_targets(exps, None)
    r1 = (
        cons(top_fn, r0)
        if ((not (xa_cmod_xcmtops(cmod) is None)) and
            stringp(top_fn) and
            (not (ufn_set.get(top_fn) is None)))
        else r0
    )
    r2 = (r1 if al_truthy(lib_p) else (cons("xa-cli-main", r1) if (not (ufn_set.get("xa-cli-main") is None)) else (cons("main", r1) if (not (ufn_set.get("main") is None)) else r1)))
    seen = xa_be_wasm_ufn_reach(r2, {}, fn_m, ufn_set, lbl_rev)
    kept = xa_be_wasm_filter_air_fns(ufns, seen, None)
    return xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), kept, xa_air_mod_attrs(lmod))

# True when string `s` contains substring `needle`.
# local
def xa_be_wasm_str_has_p(s, needle):
    return (stringp(s) and al_bool((string_find(s, needle, 0) >= 0)))

# Mark all optional subtypes conservatively present (used when a dynamic allocation header is seen).
# local
def xa_be_wasm_caps_all_subtypes(m):
    __th_1 = m
    __th_2 = xa_be_wasm_mput("uses-heap", True, __th_1)
    __th_3 = xa_be_wasm_mput("has-f64", True, __th_2)
    __th_4 = xa_be_wasm_mput("has-f32v", True, __th_3)
    __th_5 = xa_be_wasm_mput("has-f64v", True, __th_4)
    __th_6 = xa_be_wasm_mput("has-i32v", True, __th_5)
    __th_7 = xa_be_wasm_mput("has-i64v", True, __th_6)
    __th_8 = xa_be_wasm_mput("has-u8v", True, __th_7)
    __th_9 = xa_be_wasm_mput("has-f64s", True, __th_8)
    __th_10 = xa_be_wasm_mput("has-i64s", True, __th_9)
    __th_11 = xa_be_wasm_mput("has-slice", True, __th_10)
    __th_12 = xa_be_wasm_mput("has-map", True, __th_11)
    __th_13 = xa_be_wasm_mput("has-vec", True, __th_12)
    __th_14 = xa_be_wasm_mput("has-big", True, __th_13)
    __th_15 = xa_be_wasm_mput("has-pid", True, __th_14)
    __th_16 = xa_be_wasm_mput("has-ext-bytes", True, __th_15)
    return xa_be_wasm_mput("has-mut-bytes", True, __th_16)

# Update capability flags from an immediate `l.alloc` / `l.alloc.fill` header word.
# local
def xa_be_wasm_caps_alloc_hdr(op_h, m):
    if (not al_eq(xa_air_v_op_tag(op_h), sym("imm-i"))):
        return xa_be_wasm_caps_all_subtypes(m)
    else:
        sub = (xa_air_v_op_arg1(op_h) & 248)
        if al_num_eq(sub, 24):
            return map_put(map_put(m, "uses-heap", True), "uses-syms", True)
        elif al_num_eq(sub, 48):
            return map_put(map_put(m, "uses-heap", True), "has-big", True)
        elif al_num_eq(sub, 56):
            return map_put(map_put(m, "uses-heap", True), "has-f64v", True)
        elif al_num_eq(sub, 72):
            return map_put(map_put(m, "uses-heap", True), "has-pid", True)
        elif al_num_eq(sub, 88):
            return map_put(map_put(m, "uses-heap", True), "has-f32v", True)
        elif al_num_eq(sub, 104):
            return map_put(map_put(m, "uses-heap", True), "has-vec", True)
        elif al_num_eq(sub, 120):
            return map_put(map_put(map_put(m, "uses-heap", True), "has-f64s", True), "has-f64", True)
        elif al_num_eq(sub, 136):
            return map_put(map_put(m, "uses-heap", True), "has-i64v", True)
        elif al_num_eq(sub, 64):
            return map_put(map_put(m, "uses-heap", True), "has-ext-bytes", True)
        elif al_num_eq(sub, 96):
            return map_put(map_put(m, "uses-heap", True), "has-mut-bytes", True)
        elif al_num_eq(sub, 152):
            return map_put(map_put(m, "uses-heap", True), "has-i64s", True)
        elif al_num_eq(sub, 168):
            return map_put(map_put(m, "uses-heap", True), "has-map", True)
        elif al_num_eq(sub, 184):
            return map_put(map_put(m, "uses-heap", True), "has-i32v", True)
        elif al_num_eq(sub, 200):
            return map_put(map_put(m, "uses-heap", True), "has-slice", True)
        elif al_num_eq(sub, 216):
            return map_put(map_put(m, "uses-heap", True), "has-f64", True)
        elif al_num_eq(sub, 248):
            return map_put(map_put(m, "uses-heap", True), "has-u8v", True)
        else:
            return map_put(m, "uses-heap", True)

# Update capability flags from a runtime callee or builtin-closure target name `nm`.
# local
def xa_be_wasm_caps_rt_name(nm, m):
    if ((not stringp(nm)) or (not al_truthy(string_eq_at(nm, 0, "rt_")))):
        return m
    else:
        m0 = (
            m
            if (al_truthy(xa_be_wasm_rt_nogc_p(nm)) or
                al_truthy(string_eq_at(nm, 0, "rt_err_")) or
                al_equal(nm, "rt_fatal_str") or
                al_equal(nm, "rt_div_zero") or
                al_equal(nm, "rt_prim_oob") or
                al_equal(nm, "rt_sb_stack_err"))
            else map_put(m, "uses-heap", True)
        )
        m1 = (
            map_put(m0, "uses-syms", True)
            if (al_equal(nm, "rt_intern_buf") or
                al_equal(nm, "rt_intern_buf_ptr") or
                al_equal(nm, "rt_b_string_to_symbol") or
                al_equal(nm, "rt_b_sym") or
                al_equal(nm, "rt_str_range_to_sym") or
                al_equal(nm, "rt_b_slice_to_symbol") or
                al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) or
                al_equal(nm, "rt_b_format_program") or
                al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec")))
            else m0
        )
        m2 = (
            map_put(m1, "uses-arena", True)
            if (al_truthy(string_eq_at(nm, 0, "rt_arena_")) or
                al_equal(nm, "rt_b_pmap_vec") or
                al_equal(nm, "rt_b_pfold") or
                al_equal(nm, "rt_b_par_run") or
                al_equal(nm, "rt_b_future") or
                al_equal(nm, "rt_b_force"))
            else m1
        )
        m3 = (
            map_put(m2, "uses-ffi-cleanup", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "ffi_cleanup")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "val_to_cstr")))
            else m2
        )
        m4 = (
            map_put(m3, "has-f64", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "f64")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "f32")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "f16")) or
                al_equal(nm, "rt_b_sys_wall_seconds") or
                al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec")))
            else m3
        )
        m5 = (
            map_put(m4, "has-f32v", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "f32_vec")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32")))
            else m4
        )
        m6 = (
            map_put(m5, "has-f64v", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "f64_vec")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_dot_batch")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_beam_search")) or
                al_equal(nm, "rt_b_f32_vec_dot_batch") or
                al_equal(nm, "rt_b_f32_vec_dot_rows"))
            else m5
        )
        m7 = (
            map_put(m6, "has-i32v", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "i32_vec")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_dot_batch")))
            else m6
        )
        m8 = (
            map_put(m7, "has-i64v", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "i64_vec")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes_f32_beam_search")))
            else m7
        )
        m9 = (
            map_put(m8, "has-u8v", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "u8_vec")) or
                al_equal(nm, "rt_b_bytes_from_tvec") or
                al_equal(nm, "rt_b_fd_pread_u8"))
            else m8
        )
        m10 = (map_put(m9, "has-slice", True) if al_truthy(xa_be_wasm_str_has_p(nm, "slice")) else m9)
        m10b = (
            map_put(m10, "has-ext-bytes", True)
            if al_truthy(xa_be_wasm_str_has_p(nm, "ext_bytes"))
            else m10
        )
        m10c = (
            map_put(m10b, "has-mut-bytes", True)
            if al_truthy(xa_be_wasm_str_has_p(nm, "mut_bytes"))
            else m10b
        )
        m11 = (
            map_put(m10c, "has-map", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "_map")) or
                al_equal(nm, "rt_b_make_map") or
                al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec")))
            else m10c
        )
        m12 = (
            map_put(m11, "has-vec", True)
            if (al_truthy(xa_be_wasm_str_has_p(nm, "_vec")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "vecx")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) or
                al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec")))
            else m11
        )
        m12b = (
            map_put(m12, "has-pid", True)
            if (al_equal(nm, "rt_b_spawn") or al_equal(nm, "rt_b_self") or al_equal(nm, "rt_b_make_pid"))
            else m12
        )
        m13 = (
            xa_be_wasm_caps_all_subtypes(m12b)
            if al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec"))
            else m12b
        )
        if (al_truthy(xa_be_wasm_str_has_p(nm, "big")) or
            al_equal(nm, "rt_cstr_to_num") or
            al_equal(nm, "rt_i64_to_val") or
            al_equal(nm, "rt_u64_to_val") or
            al_equal(nm, "rt_w1d_u64_to_val") or
            al_equal(nm, "rt_w1d_i64_to_val") or
            al_equal(nm, "rt_w1d_i128_to_val") or
            al_truthy(xa_be_wasm_str_has_p(nm, "rt_b_u64")) or
            al_equal(nm, "rt_w1d_raws_at") or
            al_equal(nm, "rt_add2") or
            al_equal(nm, "rt_sub2") or
            al_equal(nm, "rt_mul2") or
            al_equal(nm, "rt_div2") or
            al_equal(nm, "rt_mod2") or
            al_equal(nm, "rt_add2_fold") or
            al_equal(nm, "rt_sub2_fold") or
            al_equal(nm, "rt_mul2_fold") or
            al_equal(nm, "rt_neg") or
            al_equal(nm, "rt_b_add") or
            al_equal(nm, "rt_b_sub") or
            al_equal(nm, "rt_b_mul") or
            al_equal(nm, "rt_b_int") or
            al_equal(nm, "rt_b_string_to_number") or
            al_equal(nm, "rt_b_f64_to_int") or
            al_equal(nm, "rt_b_f64_to_bits") or
            al_equal(nm, "rt_b_sys_time_ns") or
            al_equal(nm, "rt_b_bytes_u64_at") or
            al_equal(nm, "rt_b_bytes_i64_at") or
            al_equal(nm, "rt_b_bytes_xxh64") or
            al_equal(nm, "rt_b_i32_vec_sum") or
            al_equal(nm, "rt_b_i32_vec_dot") or
            al_equal(nm, "rt_vref_i64s") or
            al_equal(nm, "rt_ext_bytes_u64_at") or
            al_equal(nm, "rt_ext_bytes_i64_at") or
            al_truthy(xa_be_wasm_str_has_p(nm, "parse_lisp")) or
            al_truthy(xa_be_wasm_str_has_p(nm, "wire_dec")) or
            al_equal(nm, "rt_ffi_i64_to_val") or
            al_equal(nm, "rt_ffi_u64_to_val") or
            al_equal(nm, "rt_ffi_read_i64") or
            al_equal(nm, "rt_ffi_read_u64_be") or
            al_truthy(xa_be_wasm_str_has_p(nm, "i64_vec"))):
            return map_put(m13, "has-big", True)
        else:
            return m13

# Push vector elements `0..i` of `v` onto worklist `wl`.
# local
def xa_be_wasm_caps_push_vec(v, i, wl):
    if (i < 0):
        return wl
    else:
        return xa_be_wasm_caps_push_vec(v, al_wrap((i - 1)), cons(al_vec_ref(v, i), wl))

# Push map keys and values of `mp` onto worklist `wl`.
# local
def xa_be_wasm_caps_push_map(ks, mp, wl):
    if (ks is None):
        return wl
    else:
        k = head(ks)
        return xa_be_wasm_caps_push_map(tail(ks), mp, cons(k, cons(mp.get(k), wl)))

# Recursively scan quoted/data constant payloads on worklist `wl` for floats, BigInts, symbols, vecs, and maps.
# local
def xa_be_wasm_caps_scan_qval(wl, m):
    if (wl is None):
        return m
    else:
        x = head(wl)
        rem = tail(wl)
        if (x is None):
            return xa_be_wasm_caps_scan_qval(rem, m)
        elif f64p(x):
            return xa_be_wasm_caps_scan_qval(rem, map_put(m, "has-f64", True))
        elif numberp(x):
            return xa_be_wasm_caps_scan_qval(rem, (
                m
                if al_truthy(xa_be_a64_fixnum_fits(x))
                else map_put(map_put(m, "has-big", True), "uses-heap", True)
            ))
        elif symbolp(x):
            return xa_be_wasm_caps_scan_qval(rem, (
                m
                if al_equal(string_downcase(str(x)), "t")
                else map_put(map_put(m, "uses-syms", True), "uses-heap", True)
            ))
        elif (pairp(x) and al_eq(head(x), sym("__xa_vec_lit"))):
            return xa_be_wasm_caps_scan_qval(cons(tail(x), rem), map_put(map_put(m, "has-vec", True), "uses-heap", True))
        elif (pairp(x) and al_eq(head(x), sym("__xa_map_lit"))):
            return xa_be_wasm_caps_scan_qval(cons(tail(x), rem), map_put(map_put(m, "has-map", True), "uses-heap", True))
        elif pairp(x):
            return xa_be_wasm_caps_scan_qval(cons(head(x), cons(tail(x), rem)), map_put(m, "uses-heap", True))
        elif vecp(x):
            return xa_be_wasm_caps_scan_qval(xa_be_wasm_caps_push_vec(x, al_wrap((al_len(x) - 1)), rem), map_put(map_put(map_put(m, "has-vec", True), "uses-syms", True), "uses-heap", True))
        elif mapp(x):
            return xa_be_wasm_caps_scan_qval(xa_be_wasm_caps_push_map(map_keys(x), x, rem), map_put(map_put(map_put(m, "has-map", True), "uses-syms", True), "uses-heap", True))
        else:
            return xa_be_wasm_caps_scan_qval(rem, m)

# Update capability flags from an `imm-data` label looked up in `dm` (scanning vector/map/pair payloads recursively).
# local
def xa_be_wasm_caps_data_lbl(lbl, dm, m):
    e = (None if (dm is None) else dm.get(lbl))
    if (e is None):
        return m
    else:
        kd = nth(0, e)
        pl = nth(1, e)
        if al_equal(kd, "symbol"):
            return map_put(map_put(m, "uses-syms", True), "uses-heap", True)
        elif al_equal(kd, "bigint"):
            return map_put(map_put(m, "has-big", True), "uses-heap", True)
        elif al_equal(kd, "f64"):
            return map_put(m, "has-f64", True)
        elif al_equal(kd, "u8-vec"):
            return map_put(m, "has-u8v", True)
        elif al_equal(kd, "i32-vec"):
            return map_put(m, "has-i32v", True)
        elif al_equal(kd, "i64-vec"):
            return map_put(m, "has-i64v", True)
        elif al_equal(kd, "map"):
            return xa_be_wasm_caps_scan_qval([pl], map_put(map_put(map_put(m, "has-map", True), "uses-syms", True), "uses-heap", True))
        elif al_equal(kd, "vec"):
            return xa_be_wasm_caps_scan_qval([pl], map_put(map_put(map_put(m, "has-vec", True), "uses-syms", True), "uses-heap", True))
        elif al_equal(kd, "pair"):
            return xa_be_wasm_caps_scan_qval([pl], map_put(m, "uses-heap", True))
        else:
            return m

# Update capability flags from one operand list `ops` (`const-p` true only for `h.const` where `imm-sym`/`imm-i` are values).
# local
def xa_be_wasm_caps_ops(ops, dm, const_p, m):
    if (ops is None):
        return m
    else:
        op = head(ops)
        tg = xa_air_v_op_tag(op)
        a1 = xa_air_v_op_arg1(op)
        m1 = ((
            m
            if al_equal(string_downcase(str(a1)), "t")
            else map_put(map_put(m, "uses-syms", True), "uses-heap", True)
        ) if (al_truthy(const_p) and al_eq(tg, sym("imm-sym"))) else (map_put(m, "has-f64", True) if al_eq(tg, sym("imm-f")) else (map_put(map_put(m, "has-big", True), "uses-heap", True) if (al_truthy(const_p) and
            al_eq(tg, sym("imm-i")) and
            numberp(a1) and
            (not f64p(a1)) and
            (not al_truthy(xa_be_a64_fixnum_fits(a1)))) else (xa_be_wasm_caps_data_lbl(a1, dm, m) if al_eq(tg, sym("imm-data")) else m))))
        return xa_be_wasm_caps_ops(tail(ops), dm, const_p, m1)

# Scan instructions `i..n-1` of a user AIR block updating capability flags `m`.
# local
def xa_be_wasm_caps_insts(insts, i, n, dm, m):
    if (i >= n):
        return m
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        m1 = xa_be_wasm_caps_ops(args, dm, al_equal(op, "h.const"), m)
        m2 = (xa_be_wasm_caps_rt_name(xa_air_v_callee_name(args), m1) if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) else (xa_be_wasm_caps_alloc_hdr(nth(1, args), m1) if (al_equal(op, "l.alloc") or al_equal(op, "l.alloc.fill")) else ((
            lambda m1b, bi:
                (m1b if (bi is None) else xa_be_wasm_caps_rt_name(nth(1, bi), m1b))
        )((map_put(m1, "uses-heap", True) if (xa_list_len(args) > 1) else m1), xa_builtin_info(xa_air_v_callee_name(args))) if al_equal(op, "h.clo.new") else (map_put(map_put(m1, "uses-arena", True), "uses-heap", True) if (al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit")) else (map_put(m1, "uses-heap", True) if (al_equal(op, "call.clo") or al_equal(op, "h.mv.call")) else m1)))))
        return xa_be_wasm_caps_insts(insts, al_wrap((i + 1)), n, dm, m2)

# Scan all blocks and terminators of one user AIR function updating capability flags `m`.
# local
def xa_be_wasm_caps_blks(blks, bi, nb, dm, m):
    if (bi >= nb):
        return m
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        m1 = xa_be_wasm_caps_insts(insts, 0, xa_air_v_ninsts(insts), dm, m)
        tm = xa_air_blk_term(b)
        op = ("" if (tm is None) else str(xa_air_term_op(tm)))
        args = (None if (tm is None) else xa_air_term_args(tm))
        m2 = xa_be_wasm_caps_ops(args, dm, None, m1)
        m3 = (
            xa_be_wasm_caps_rt_name(xa_air_v_callee_name(args), m2)
            if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt"))
            else m2
        )
        return xa_be_wasm_caps_blks(blks, al_wrap((bi + 1)), nb, dm, m3)

# Scan all user functions `fns` for capability flags.
# local
def xa_be_wasm_caps_fns(fns, dm, m):
    if (fns is None):
        return m
    else:
        blks = xa_air_fn_blocks(head(fns))
        return xa_be_wasm_caps_fns(tail(fns), dm, xa_be_wasm_caps_blks(blks, 0, xa_air_v_nblks(blks), dm, m))

# Update capability flags from export-c parameter types (which allocate strings/f64/BigInts on entry).
# local
def xa_be_wasm_caps_exp_params(ps, m):
    if (ps is None):
        return m
    else:
        ty = str(tail(head(ps)))
        m1 = (map_put(map_put(m, "has-f64", True), "uses-heap", True) if (al_equal(ty, "f64") or al_equal(ty, "f32")) else (map_put(map_put(m, "has-big", True), "uses-heap", True) if (al_equal(ty, "i64") or al_equal(ty, "u64") or al_equal(ty, "int")) else (map_put(m, "uses-heap", True) if (al_equal(ty, "c-str") or al_equal(ty, "c-bytes")) else (map_put(map_put(map_put(m, "uses-heap", True), "uses-ffi-cleanup", True), "has-mut-bytes", True) if al_equal(ty, "c-mut-bytes") else m))))
        return xa_be_wasm_caps_exp_params(tail(ps), m1)

# Update capability flags across all export-c descriptors `exps`.
# local
def xa_be_wasm_caps_exps(exps, m):
    if (exps is None):
        return m
    else:
        return xa_be_wasm_caps_exps(tail(exps), xa_be_wasm_caps_exp_params(xa_ffi_exp_params(head(exps)), m))

# Update capability flags from all referenced builtin-closure target names `flbls`.
# local
def xa_be_wasm_caps_flbls(flbls, m):
    if (flbls is None):
        return m
    else:
        return xa_be_wasm_caps_flbls(tail(flbls), xa_be_wasm_caps_rt_name(head(flbls), m))

# Update capability flags from extern-c return types (host imports returning f64/f32/i64/u64 can introduce floats/BigInts).
# local
def xa_be_wasm_caps_exts(exts, m):
    if (exts is None):
        return m
    else:
        rt = str(xa_ffi_ext_ret(head(exts)))
        m1 = (map_put(map_put(m, "has-f64", True), "uses-heap", True) if (al_equal(rt, "f64") or al_equal(rt, "f32")) else (map_put(map_put(m, "has-big", True), "uses-heap", True) if (al_equal(rt, "i64") or al_equal(rt, "u64") or al_equal(rt, "int")) else m))
        return xa_be_wasm_caps_exts(tail(exts), m1)

# Compute closed-world capability and constructible-subtype flags for a shaken wasm32 user module.
def xa_be_wasm_analyze_caps(lmod, dm, exps, exts, bclo_flbls):
    m0 = (xa_be_wasm_caps_exts(exts, map_put({}, "uses-ffi-cleanup", True)) if pairp(exts) else {})
    m1 = xa_be_wasm_caps_exps(exps, m0)
    m2 = xa_be_wasm_caps_flbls(bclo_flbls, m1)
    m3 = xa_be_wasm_caps_fns(xa_air_mod_funcs(lmod), dm, m2)
    if al_truthy(m3.get("uses-syms")):
        return map_put(m3, "uses-heap", True)
    else:
        return m3

# Scan compiled record bodies for referenced `xsym_*`, `xbig_*`, and `xq_*` data labels into set `m`.
# local
def xa_be_wasm_rec_data_lbls(rev, m):
    if (rev is None):
        return m
    else:
        x = head(rev)
        return xa_be_wasm_rec_data_lbls(tail(rev), (
            map_put(m, nth(1, x), True)
            if (pairp(x) and (al_eq(head(x), sym("a32")) or al_eq(head(x), sym("a64"))))
            else m
        ))

# Collect referenced data labels across a list of compiled function records.
# local
def xa_be_wasm_recs_data_lbls(recs, m):
    if (recs is None):
        return m
    else:
        return xa_be_wasm_recs_data_lbls(tail(recs), xa_be_wasm_rec_data_lbls(nth(4, head(recs)), m))

# Filter `(id . val)` entries to those whose `<pfx><id>` label appears in `ref`.
# local
def xa_be_wasm_filter_id_ents(ents, pfx, mod, ref, acc):
    if (ents is None):
        return reverse(acc)
    else:
        ent = head(ents)
        lbl = xa_obj_sym(pfx, head(ent), mod)
        return xa_be_wasm_filter_id_ents(tail(ents), pfx, mod, ref, (acc if (ref.get(lbl) is None) else cons(ent, acc)))

# Collect symbol and BigInt labels needed by quoted literal `qv` onto set `ref`.
# local
def xa_be_wasm_quote_refs(qv, mod, ref):
    if (qv is None):
        return ref
    elif symbolp(qv):
        low = string_downcase(str(qv))
        if al_equal(low, "t"):
            return ref
        else:
            hit = xa_sb_get(low, xa_cmod_xcmsyms(mod))
            if (hit is None):
                return ref
            else:
                return map_put(ref, xa_obj_sym("xsym_", tail(hit), mod), True)
    elif (numberp(qv) and (not f64p(qv)) and (not al_truthy(xa_be_a64_fixnum_fits(qv)))):
        hit = xa_sb_get(number_to_string(qv), xa_cmod_xcmbigs(mod))
        if (hit is None):
            return ref
        else:
            return map_put(ref, xa_obj_sym("xbig_", tail(hit), mod), True)
    elif pairp(qv):
        return xa_be_wasm_quote_refs_list(qv, mod, ref)
    else:
        return ref

# Collect symbol and BigInt labels across a quoted list spine (including dotted tails).
# local
def xa_be_wasm_quote_refs_list(xs, mod, ref):
    if (xs is None):
        return ref
    elif pairp(xs):
        return xa_be_wasm_quote_refs_list(tail(xs), mod, xa_be_wasm_quote_refs(head(xs), mod, ref))
    else:
        return xa_be_wasm_quote_refs(xs, mod, ref)

# Collect symbol and BigInt labels across all live quotes `quos`.
# local
def xa_be_wasm_quotes_refs(quos, mod, ref):
    if (quos is None):
        return ref
    else:
        return xa_be_wasm_quotes_refs(tail(quos), mod, xa_be_wasm_quote_refs(tail(head(quos)), mod, ref))

# Generate compact `xa_init_program`: loops over packed symbol/BigInt blobs and initializes only live quotes/tops.
# Records `(live-syms live-bigs live-quos has-init)` in `mc3`; returns `(cons record mc3)`.
def xa_be_wasm_gen_init_program_diet(top_fn, recs, mc0):
    ref0 = xa_be_wasm_recs_data_lbls(recs, {})
    cm0 = mc0.get("cmod")
    lquos = xa_be_wasm_filter_id_ents(reverse(xa_cmod_xcmquos(cm0)), "xq_", cm0, ref0, None)
    mc = xa_be_wasm_q_intern_all(lquos, mc0)
    cm = mc.get("cmod")
    ref1 = xa_be_wasm_quotes_refs(lquos, cm, ref0)
    lsyms = xa_be_wasm_filter_id_ents(reverse(xa_cmod_xcmsymord(cm)), "xsym_", cm, ref1, None)
    lbigs = xa_be_wasm_filter_id_ents(reverse(xa_cmod_xcmbigord(cm)), "xbig_", cm, ref1, None)
    has_top = (
        al_bool((not (xa_cmod_xcmtops(cm) is None))) and
        al_bool((not (xa_be_wasm_fn_info(top_fn, mc) is None)))
    )
    nsyms = xa_list_len(lsyms)
    nbigs = xa_list_len(lbigs)
    empty_p = (
        al_bool(al_num_eq(nsyms, 0)) and
        (
            al_bool(al_num_eq(nbigs, 0)) and
            (al_bool((lquos is None)) and al_bool((not al_truthy(has_top))))
        )
    )
    if al_truthy(empty_p):
        return cons(
            ["xa_init_program", None, None, None, None],
            (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_be_wasm_mput("has-init", None, __th_4)
                                    )(xa_be_wasm_mput("live-quos", None, __th_3))
                            )(xa_be_wasm_mput("live-bigs", None, __th_2))
                    )(xa_be_wasm_mput("live-syms", None, __th_1))
            )(mc)
        )
    else:
        qsr = xa_be_wasm_qs_build(lquos, mc)
        equos = nth(0, qsr)
        qbss = nth(1, qsr)
        qdata = nth(2, qsr)
        qnc = nth(3, qsr)
        qnr = nth(4, qsr)
        mc1 = nth(5, qsr)
        need_q = pairp(equos)
        nslots = (xa_be_wasm_q_need_slots(equos) if al_truthy(need_q) else 0)
        _chk = (xa_be_wasm_q_check_cap(nslots, mc1) if al_truthy(need_q) else True)
        fx = (xa_be_wasm_gen_fx(0, nslots) if al_truthy(need_q) else None)
        a0 = (xa_be_wasm_pro(fx, mc1, None) if al_truthy(need_q) else None)
        a1 = (
            a0
            if al_num_eq(nsyms, 0)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_obj_wasm_call(xa_be_wasm_fidx("rt_init_syms_wasm", mc1), __th_4)
                                    )(xa_be_wasm_addr64("xa_wasm_sym_blob", 0, __th_3))
                            )(xa_obj_wasm_i64_const(nsyms, __th_2))
                    )(xa_be_wasm_addr64("xa_wasm_sym_slots_start", 0, __th_1))
            )(a0)
        )
        a2 = (
            a1
            if al_num_eq(nbigs, 0)
            else (
                lambda __th_1:
                    (
                        lambda __th_2:
                            (
                                lambda __th_3:
                                    (
                                        lambda __th_4:
                                            xa_obj_wasm_call(xa_be_wasm_fidx("rt_init_bigs_wasm", mc1), __th_4)
                                    )(xa_be_wasm_addr64("xa_wasm_big_blob", 0, __th_3))
                            )(xa_obj_wasm_i64_const(nbigs, __th_2))
                    )(xa_be_wasm_addr64("xa_wasm_big_slots_start", 0, __th_1))
            )(a1)
        )
        a2q = (
            a2
            if al_num_eq(qnc, 0)
            else (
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
                                                                    xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_qs_unpack", mc1), __th_7)
                                                            )(xa_obj_wasm_i32_const(qnr, __th_6))
                                                    )(xa_be_wasm_addr32("xa_qs_roots", 0, __th_5))
                                            )(xa_be_wasm_addr32("xa_qs_src", 0, __th_4))
                                    )(xa_obj_wasm_i32_const(qnc, __th_3))
                            )(xa_be_wasm_addr32("xqp_all", 0, __th_2))
                    )(xa_be_wasm_addr32("xa_qs_cells", 0, __th_1))
            )(a2)
        )
        r3 = (xa_be_wasm_init_quotes(equos, fx, mc1, a2q) if al_truthy(need_q) else cons(a2q, mc1))
        mc3 = tail(r3)
        a4 = (
            (
                lambda a:
                    (
                        lambda info:
                            (
                                a
                                if (xa_be_wasm_info_rvt(info) is None)
                                else xa_obj_wasm_drop(xa_be_wasm_call_legacy(info, a))
                            )
                    )(xa_be_wasm_fn_info(top_fn, mc3))
            )(xa_obj_wasm_call(xa_be_wasm_fidx(top_fn, mc3), head(r3)))
            if al_truthy(has_top)
            else head(r3)
        )
        a5 = (xa_be_wasm_epi(fx, mc3, a4) if al_truthy(need_q) else a4)
        return cons(
            ["xa_init_program", None, None, (xa_be_wasm_gen_locals() if al_truthy(need_q) else None), a5],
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
                                                            xa_be_wasm_mput("has-init", True, __th_6)
                                                    )(xa_be_wasm_mput("qs-data", qdata, __th_5))
                                            )(xa_be_wasm_mput("qs-bss", qbss, __th_4))
                                    )(xa_be_wasm_mput("live-quos", lquos, __th_3))
                            )(xa_be_wasm_mput("live-bigs", lbigs, __th_2))
                    )(xa_be_wasm_mput("live-syms", lsyms, __th_1))
            )(mc3)
        )

# Wrap integer `v` to signed two's-complement width of AIR type `ty` (`0`/`1` for `b1`), or nil for other types.
# local
def xa_be_wasm_pconst_wrap(v, ty):
    if al_equal(ty, "b1"):
        if al_num_eq((v % 2), 0):
            return 0
        else:
            return 1
    elif al_equal(ty, "i8"):
        u = (v % 256)
        if (u >= 128):
            return (u - 256)
        else:
            return u
    elif al_equal(ty, "i16"):
        u = (v % 65536)
        if (u >= 32768):
            return (u - 65536)
        else:
            return u
    elif al_equal(ty, "i32"):
        u = (v % 4294967296)
        if (u >= 2147483648):
            return (u - 4294967296)
        else:
            return u
    elif (al_equal(ty, "i64") or al_equal(ty, "ptr") or al_equal(ty, "val")):
        return xa_obj_wasm_norm_i64(v)
    else:
        return None

# AIR type name of operand `op` using function value table `valtbl`.
# local
def xa_be_wasm_pconst_opty(op, valtbl):
    if al_eq(xa_air_v_op_tag(op), sym("var")):
        return xa_be_wasm_vty(xa_air_v_op_arg1(op), valtbl)
    else:
        return xa_be_wasm_tyname(xa_air_v_op_type(op, None))

# Look up signed 64-bit integer constant value of operand `op` under known-constant map `cm`, or nil.
# local
def xa_be_wasm_pconst_of(op, cm):
    tg = xa_air_v_op_tag(op)
    if al_eq(tg, sym("imm-i")):
        v = xa_air_v_op_arg1(op)
        if numberp(v):
            return xa_obj_wasm_norm_i64(v)
        else:
            return None
    elif al_eq(tg, sym("var")):
        return cm.get(xa_air_v_op_arg1(op))
    else:
        return None

# Constant-fold binary integer ALU (width-wrapped) and full signed i64 compare ops under Wasm32/AIR semantics.
# local
def xa_be_wasm_pconst_bin(op, ins, args, cm):
    a = xa_be_wasm_pconst_of(nth(0, args), cm)
    b = xa_be_wasm_pconst_of(nth(1, args), cm)
    dt = xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))))
    cmp_p = (
        al_equal(op, "l.eq") or
        (
            al_equal(op, "l.ne") or
            (
                al_equal(op, "l.lt") or
                (al_equal(op, "l.le") or (al_equal(op, "l.gt") or al_equal(op, "l.ge")))
            )
        )
    )
    if (al_equal(op, "l.and") and
        ((numberp(a) and al_num_eq(a, 0)) or (numberp(b) and al_num_eq(b, 0)))):
        return 0
    elif (al_equal(op, "l.or") and
        al_equal(dt, "b1") and
        ((numberp(a) and (not al_num_eq(xa_obj_wasm_norm_i32(a), 0))) or
            (numberp(b) and (not al_num_eq(xa_obj_wasm_norm_i32(b), 0))))):
        return 1
    elif ((not numberp(a)) or (not numberp(b))):
        return None
    elif al_truthy(cmp_p):
        wa = xa_obj_wasm_norm_i64(a)
        wb = xa_obj_wasm_norm_i64(b)
        if al_equal(op, "l.eq"):
            if al_num_eq(wa, wb):
                return 1
            else:
                return 0
        elif al_equal(op, "l.ne"):
            if (not al_num_eq(wa, wb)):
                return 1
            else:
                return 0
        elif al_equal(op, "l.lt"):
            if (wa < wb):
                return 1
            else:
                return 0
        elif al_equal(op, "l.le"):
            if (wa <= wb):
                return 1
            else:
                return 0
        elif al_equal(op, "l.gt"):
            if (wa > wb):
                return 1
            else:
                return 0
        else:
            if (wa >= wb):
                return 1
            else:
                return 0
    elif al_equal(dt, "b1"):
        ba = xa_obj_wasm_norm_i32(a)
        bb = xa_obj_wasm_norm_i32(b)
        if al_equal(op, "l.and"):
            return xa_obj_wasm_norm_i32((ba & bb))
        elif al_equal(op, "l.or"):
            return xa_obj_wasm_norm_i32((ba | bb))
        elif al_equal(op, "l.xor"):
            return xa_obj_wasm_norm_i32((ba ^ bb))
        else:
            return None
    else:
        wa = xa_be_wasm_pconst_wrap(a, dt)
        wb = xa_be_wasm_pconst_wrap(b, dt)
        if ((wa is None) or (wb is None)):
            return None
        elif al_equal(op, "l.add"):
            return xa_be_wasm_pconst_wrap((wa + wb), dt)
        elif al_equal(op, "l.sub"):
            return xa_be_wasm_pconst_wrap((wa - wb), dt)
        elif (al_equal(op, "l.and") and
            al_truthy(xa_be_a64_fixnum_fits(wa)) and
            al_truthy(xa_be_a64_fixnum_fits(wb))):
            return xa_be_wasm_pconst_wrap((wa & wb), dt)
        elif (al_equal(op, "l.or") and
            al_truthy(xa_be_a64_fixnum_fits(wa)) and
            al_truthy(xa_be_a64_fixnum_fits(wb))):
            return xa_be_wasm_pconst_wrap((wa | wb), dt)
        elif (al_equal(op, "l.xor") and
            al_truthy(xa_be_a64_fixnum_fits(wa)) and
            al_truthy(xa_be_a64_fixnum_fits(wb))):
            return xa_be_wasm_pconst_wrap((wa ^ wb), dt)
        else:
            return None

# Evaluate a constant-foldable Wasm32 instruction under `cm` (TC[base]=4096, TC[sandbox]=0, cpu.has=0); returns int or nil.
# local
def xa_be_wasm_pconst_inst(ins, cm, valtbl):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    if al_equal(op, "l.tc.load"):
        ty = xa_be_wasm_imm_type(args)
        rem = (args if (ty is None) else tail(args))
        sn = xa_air_v_tc_slot_name(head(rem))
        if pairp(tail(rem)):
            return None
        elif al_equal(sn, "base"):
            return 4096
        elif al_equal(sn, "sandbox"):
            return 0
        else:
            return None
    elif al_equal(op, "l.cpu.has"):
        return 0
    elif (al_equal(op, "l.load") or
        al_equal(op, "l.load.imm") or
        al_equal(op, "l.load.acq") or
        al_equal(op, "l.load.sc")):
        ty = xa_be_wasm_imm_type(args)
        rem = (args if (ty is None) else tail(args))
        ba = xa_be_wasm_pconst_of(nth(0, rem), cm)
        oa = (xa_be_wasm_pconst_of(nth(1, rem), cm) if pairp(tail(rem)) else 0)
        if (numberp(ba) and numberp(oa) and al_num_eq(xa_obj_wasm_norm_i64((ba + oa)), 4416)):
            return 0
        else:
            return None
    elif (al_equal(op, "l.i64.to.ptr") or al_equal(op, "l.ptr.to.i64") or al_equal(op, "h.refine")):
        return xa_be_wasm_pconst_of(head(args), cm)
    elif (al_equal(op, "l.zext") or al_equal(op, "l.sext") or al_equal(op, "l.trunc")):
        ty = xa_be_wasm_imm_type(args)
        src = (head(args) if (ty is None) else nth(1, args))
        v = xa_be_wasm_pconst_of(src, cm)
        dt = xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))))
        sty = xa_be_wasm_pconst_opty(src, valtbl)
        if (not numberp(v)):
            return None
        elif al_num_eq(v, 0):
            return 0
        elif (al_equal(op, "l.sext") and al_equal(sty, "b1")):
            if al_num_eq(v, 1):
                return -1
            else:
                return None
        elif al_num_eq(v, 1):
            return xa_be_wasm_pconst_wrap(1, dt)
        else:
            return None
    elif al_equal(op, "l.not"):
        d = head(xa_air_inst_dsts(ins))
        dt = xa_be_wasm_tyname(xa_air_v_dst_type(d))
        v = xa_be_wasm_pconst_of(head(args), cm)
        if (al_equal(dt, "b1") and numberp(v)):
            if al_num_eq(v, 0):
                return 1
            else:
                return 0
        else:
            return None
    elif al_equal(op, "l.select"):
        c = xa_be_wasm_pconst_of(nth(0, args), cm)
        if numberp(c):
            v = xa_be_wasm_pconst_of((nth(2, args) if al_num_eq(c, 0) else nth(1, args)), cm)
            if numberp(v):
                return xa_be_wasm_pconst_wrap(v, xa_be_wasm_tyname(xa_air_v_dst_type(head(xa_air_inst_dsts(ins)))))
            else:
                return None
        else:
            return None
    elif (al_equal(op, "l.add") or
        al_equal(op, "l.sub") or
        al_equal(op, "l.and") or
        al_equal(op, "l.or") or
        al_equal(op, "l.xor") or
        al_equal(op, "l.eq") or
        al_equal(op, "l.ne") or
        al_equal(op, "l.lt") or
        al_equal(op, "l.le") or
        al_equal(op, "l.gt") or
        al_equal(op, "l.ge")):
        return xa_be_wasm_pconst_bin(op, ins, args, cm)
    else:
        return None

# Scan instructions `i..n-1` of a block, recording constant results into `cm`.
# local
def xa_be_wasm_pconst_insts(insts, i, n, cm, valtbl):
    if (i >= n):
        return cm
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        v = (xa_be_wasm_pconst_inst(ins, cm, valtbl) if (pairp(ds) and (tail(ds) is None)) else None)
        return xa_be_wasm_pconst_insts(insts, al_wrap((i + 1)), n, (cm if (v is None) else map_put(cm, xa_air_v_dst_name(head(ds)), v)), valtbl)

# Collect known Wasm32 constants across all blocks of a function (instruction defs only, never block params).
# local
def xa_be_wasm_pconst_blks(blks, bi, nb, cm, valtbl):
    if (bi >= nb):
        return cm
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        return xa_be_wasm_pconst_blks(blks, al_wrap((bi + 1)), nb, xa_be_wasm_pconst_insts(insts, 0, xa_air_v_ninsts(insts), cm, valtbl), valtbl)

# Fold constant `br` terminators to `jump` across blocks `bi..nb-1`; returns `(cons blocks-rev folded-p)`.
# local
def xa_be_wasm_prune_fold_blks(blks, bi, nb, cm, acc, folded):
    if (bi >= nb):
        return cons(acc, folded)
    else:
        b = xa_air_v_blk_at(blks, bi)
        tm = xa_air_blk_term(b)
        if ((not (tm is None)) and al_equal(str(xa_air_term_op(tm)), "br")):
            args = xa_air_term_args(tm)
            cv = xa_be_wasm_pconst_of(nth(0, args), cm)
            if numberp(cv):
                tgt = (nth(2, args) if al_num_eq(cv, 0) else nth(1, args))
                ntm = xa_air_mk_term("jump", [tgt], None, xa_air_term_attrs(tm))
                nb1 = xa_air_mk_blk(
                    xa_air_blk_id(b),
                    xa_air_blk_name(b),
                    xa_air_blk_params(b),
                    xa_air_blk_insts(b),
                    ntm,
                    xa_air_blk_attrs(b)
                )
                return xa_be_wasm_prune_fold_blks(blks, al_wrap((bi + 1)), nb, cm, cons(nb1, acc), True)
            else:
                return xa_be_wasm_prune_fold_blks(blks, al_wrap((bi + 1)), nb, cm, cons(b, acc), folded)
        else:
            return xa_be_wasm_prune_fold_blks(blks, al_wrap((bi + 1)), nb, cm, cons(b, acc), folded)

# Index block list by block name.
# local
def xa_be_wasm_prune_blk_map(blks, m):
    if (blks is None):
        return m
    else:
        return xa_be_wasm_prune_blk_map(tail(blks), map_put(m, xa_air_blk_name(head(blks)), head(blks)))

# BFS marking every block name reachable from `wl`.
# local
def xa_be_wasm_prune_reach(wl, seen, bmap):
    if (wl is None):
        return seen
    elif (not (seen.get(head(wl)) is None)):
        return xa_be_wasm_prune_reach(tail(wl), seen, bmap)
    else:
        b = bmap.get(head(wl))
        succs = (None if (b is None) else xa_be_wasm_term_succs(xa_air_blk_term(b)))
        return xa_be_wasm_prune_reach(xa_rev_prepend(succs, tail(wl)), map_put(seen, head(wl), True), bmap)

# Filter block list to those present in `seen`, preserving original order.
# local
def xa_be_wasm_prune_keep_blks(blks, seen, acc):
    if (blks is None):
        return reverse(acc)
    else:
        b = head(blks)
        return xa_be_wasm_prune_keep_blks(tail(blks), seen, (acc if (seen.get(xa_air_blk_name(b)) is None) else cons(b, acc)))

# True when an instruction is pure and safe to delete if its single result has zero uses.
# local
def xa_be_wasm_prune_dce_op_p(ins, cm, valtbl):
    op = str(xa_air_inst_op(ins))
    if (al_equal(op, "l.tc.load") or
        al_equal(op, "l.cpu.has") or
        al_equal(op, "l.add") or
        al_equal(op, "l.sub") or
        al_equal(op, "l.mul") or
        al_equal(op, "l.and") or
        al_equal(op, "l.or") or
        al_equal(op, "l.xor") or
        al_equal(op, "l.eq") or
        al_equal(op, "l.ne") or
        al_equal(op, "l.lt") or
        al_equal(op, "l.le") or
        al_equal(op, "l.gt") or
        al_equal(op, "l.ge") or
        al_equal(op, "l.ult") or
        al_equal(op, "l.ule") or
        al_equal(op, "l.ugt") or
        al_equal(op, "l.uge") or
        al_equal(op, "l.not") or
        al_equal(op, "l.neg") or
        al_equal(op, "l.select") or
        al_equal(op, "l.zext") or
        al_equal(op, "l.sext") or
        al_equal(op, "l.trunc") or
        al_equal(op, "l.i64.to.ptr") or
        al_equal(op, "l.ptr.to.i64") or
        al_equal(op, "l.val.bits") or
        al_equal(op, "l.val.from.i64") or
        al_equal(op, "h.refine") or
        al_equal(op, "h.const")):
        return True
    elif (al_equal(op, "l.load") or
        al_equal(op, "l.load.imm") or
        al_equal(op, "l.load.acq") or
        al_equal(op, "l.load.sc")):
        return al_bool((not (xa_be_wasm_pconst_inst(ins, cm, valtbl) is None)))
    else:
        return None

# Drop dead pure instructions in one block whose single destination has zero uses in `uses`.
# local
def xa_be_wasm_prune_dce_insts(insts, i, n, uses, cm, valtbl, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = xa_air_v_inst_at(insts, i)
        ds = xa_air_inst_dsts(ins)
        drop_p = (
            (
                (
                    xa_be_wasm_prune_dce_op_p(ins, cm, valtbl)
                    if (uses.get(xa_air_v_dst_name(head(ds))) is None)
                    else None
                )
                if (tail(ds) is None)
                else None
            )
            if pairp(ds)
            else None
        )
        return xa_be_wasm_prune_dce_insts(insts, al_wrap((i + 1)), n, uses, cm, valtbl, (acc if al_truthy(drop_p) else cons(ins, acc)))

# Run one DCE sweep across block list `blks`.
# local
def xa_be_wasm_prune_dce_pass(blks, uses, cm, valtbl, acc):
    if (blks is None):
        return reverse(acc)
    else:
        b = head(blks)
        insts = xa_air_blk_insts(b)
        ni = xa_be_wasm_prune_dce_insts(insts, 0, xa_air_v_ninsts(insts), uses, cm, valtbl, None)
        nb1 = xa_air_mk_blk(
            xa_air_blk_id(b),
            xa_air_blk_name(b),
            xa_air_blk_params(b),
            xa_air_list_to_vec(ni),
            xa_air_blk_term(b),
            xa_air_blk_attrs(b)
        )
        return xa_be_wasm_prune_dce_pass(tail(blks), uses, cm, valtbl, cons(nb1, acc))

# Prune Wasm32 dead sandbox (`TC[320] == 0`) and CPU-feature (`l.cpu.has == 0`) branches and unreachable blocks.
def xa_be_wasm_prune_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = xa_air_v_nblks(blks)
    valtbl = xa_air_fn_valtbl(fn)
    if (nb <= 0):
        return fn
    else:
        cm = xa_be_wasm_pconst_blks(blks, 0, nb, {}, valtbl)
        fr = (
            cons(None, None)
            if al_num_eq(al_len(cm), 0)
            else xa_be_wasm_prune_fold_blks(blks, 0, nb, cm, None, None)
        )
        if (not al_truthy(tail(fr))):
            return fn
        else:
            blks1 = reverse(head(fr))
            bmap = xa_be_wasm_prune_blk_map(blks1, {})
            seen = xa_be_wasm_prune_reach([xa_air_blk_name(head(blks1))], {}, bmap)
            kept = xa_be_wasm_prune_keep_blks(blks1, seen, None)
            v1 = xa_air_list_to_vec(kept)
            u1 = xa_be_wasm_kconst_uses(v1, 0, xa_air_v_nblks(v1), {})
            k2 = xa_be_wasm_prune_dce_pass(kept, u1, cm, valtbl, None)
            v2 = xa_air_list_to_vec(k2)
            u2 = xa_be_wasm_kconst_uses(v2, 0, xa_air_v_nblks(v2), {})
            k3 = xa_be_wasm_prune_dce_pass(k2, u2, cm, valtbl, None)
            return xa_air_mk_fn(
                xa_air_fn_name(fn),
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                xa_air_fn_effects(fn),
                xa_air_fn_caps(fn),
                xa_air_list_to_vec(k3),
                valtbl,
                xa_air_fn_valord(fn),
                xa_air_fn_blkidx(fn),
                xa_air_fn_attrs(fn)
            )

# True when `ins` is a zero-temp, pure, non-trapping single-result op safe to tree inline at its sole same-block use.
# local
def xa_be_wasm_treeable_op_p(op):
    return xa_be_wasm_str_case(
        op,
        ("l.add"(
            "l.sub",
            "l.mul",
            "l.and",
            "l.or",
            "l.xor",
            "l.eq",
            "l.ne",
            "l.lt",
            "l.le",
            "l.gt",
            "l.ge",
            "l.ult",
            "l.ule",
            "l.ugt",
            "l.uge",
            "l.shl",
            "l.shr",
            "l.sar",
            "l.not",
            "l.neg",
            "l.clz",
            "l.ctz",
            "l.popcnt",
            "l.zext",
            "l.sext",
            "l.trunc",
            "l.bitcast",
            "l.fadd",
            "l.fsub",
            "l.fmul",
            "l.fdiv",
            "l.fsqrt",
            "l.ffloor",
            "l.fceil",
            "l.ftrunc",
            "l.cvt.f64.i64",
            "l.cvt.f32.f64",
            "l.cvt.f64.f32",
            "l.tag",
            "l.addr",
            "l.fix.word",
            "l.val.bits",
            "l.ptr.to.i64",
            "l.i64.to.ptr",
            "l.val.from.i64",
            "h.refine",
            "l.select",
            "l.rotr32",
            "l.alloca",
            "l.sym.addr",
            "v.add",
            "v.sub",
            "v.mul",
            "v.div",
            "v.sqrt",
            "v.min",
            "v.max",
            "v.and",
            "v.or",
            "v.xor",
            "v.cmpeq",
            "v.cmpgt"
        ))(True),
        else_(None)
    )

# Exclude multi-eval SIMD expansions (`v.mul` on `i8`, `v.min`/`v.max` on `i64`) from expression treeing.
# local
def xa_be_wasm_treeable_inst_p(op, dty):
    return (
        (
            al_bool((not (al_equal(op, "v.mul") and pairp(dty) and al_equal(str(nth(1, dty)), "i8")))) and
            al_bool((not ((al_equal(op, "v.min") or al_equal(op, "v.max")) and
                pairp(dty) and
                al_equal(str(nth(1, dty)), "i64"))))
        )
        if al_truthy(xa_be_wasm_treeable_op_p(op))
        else None
    )

# True when an instruction is a safepoint barrier for expression treeing.
# local
def xa_be_wasm_tree_barrier_p(op):
    return (
        al_equal(op, "call") or
        (
            al_equal(op, "call.u") or
            (
                al_equal(op, "call.rt") or
                (
                    al_equal(op, "call.clo") or
                    (
                        al_equal(op, "h.mv.call") or
                        (
                            al_equal(op, "call.ext") or
                            (
                                al_equal(op, "call.ext.raw") or
                                (
                                    al_equal(op, "h.clo.new") or
                                    (
                                        al_equal(op, "l.alloc") or
                                        (
                                            al_equal(op, "l.alloc.fill") or
                                            (al_equal(op, "h.arena.enter") or al_equal(op, "h.arena.exit"))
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

# True when an instruction evaluates operands AFTER an embedded safepoint (bump epoch before recording its uses).
# local
def xa_be_wasm_tree_pre_barrier_p(op):
    return (
        al_equal(op, "l.alloc") or
        (al_equal(op, "l.alloc.fill") or (al_equal(op, "h.clo.new") or al_equal(op, "h.arena.exit")))
    )

# Record variable uses `vs` occurring in block `bi` at safepoint epoch `ep` onto `(list ucnt ublk uep)`.
# local
def xa_be_wasm_tree_rec_uses(vs, bi, ep, st):
    if (vs is None):
        return st
    else:
        v = head(vs)
        uc = nth(0, st)
        c = uc.get(v)
        return xa_be_wasm_tree_rec_uses(tail(vs), bi, ep, [
            map_put(uc, v, (1 if (c is None) else al_wrap((c + 1)))),
            map_put(nth(1, st), v, bi),
            map_put(nth(2, st), v, ep)
        ])

# True when lowering evaluates `op`'s operands multiple times (disqualifying their producers from expression treeing).
# local
def xa_be_wasm_tree_multieval_p(op):
    return (
        al_equal(op, "v.fma") or
        (
            al_equal(op, "v.f16.widen") or
            (
                al_equal(op, "v.f16.narrow") or
                (
                    al_equal(op, "v.sdot") or
                    (al_equal(op, "v.reduce") or (al_equal(op, "l.fmin") or al_equal(op, "l.fmax")))
                )
            )
        )
    )

# Scan instructions `i..n-1` of block `bi`, recording treeable defs and safepoint-epoch uses.
# local
def xa_be_wasm_tree_scan_insts(insts, i, n, bi, ep, ust, dst):
    if (i >= n):
        return [ep, ust, dst]
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        ep0 = (al_wrap((ep + 1)) if al_truthy(xa_be_wasm_tree_pre_barrier_p(op)) else ep)
        avs = xa_be_wasm_ops_vars(xa_air_inst_args(ins), None)
        ust0 = xa_be_wasm_tree_rec_uses(avs, bi, ep0, ust)
        ust1 = (
            xa_be_wasm_tree_rec_uses(avs, bi, ep0, ust0)
            if al_truthy(xa_be_wasm_tree_multieval_p(op))
            else ust0
        )
        ep1 = (al_wrap((ep0 + 1)) if al_truthy(xa_be_wasm_tree_barrier_p(op)) else ep0)
        ds = xa_air_inst_dsts(ins)
        dst1 = (
            (
                lambda nm:
                    [map_put(nth(0, dst), nm, bi), map_put(nth(1, dst), nm, ep1), map_put(nth(2, dst), nm, ins)]
            )(xa_air_v_dst_name(head(ds)))
            if (pairp(ds) and
                (tail(ds) is None) and
                al_truthy(xa_be_wasm_treeable_inst_p(op, xa_air_v_dst_type(head(ds)))) and
                (not (al_equal(op, "l.fix.word") and
                    (not (xa_air_v_get_attr(xa_air_inst_attrs(ins), "tag0") is None)) and
                    (not al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(ins), "tag0"))))))
            else dst
        )
        return xa_be_wasm_tree_scan_insts(insts, al_wrap((i + 1)), n, bi, ep1, ust1, dst1)

# Scan all blocks for single-use same-block same-epoch treeable expressions.
# local
def xa_be_wasm_tree_scan_blks(blks, bi, nb, ust, dst):
    if (bi >= nb):
        return cons(ust, dst)
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        r = xa_be_wasm_tree_scan_insts(insts, 0, xa_air_v_ninsts(insts), bi, 0, ust, dst)
        tm = xa_air_blk_term(b)
        ep = nth(0, r)
        ust1 = (
            nth(1, r)
            if (tm is None)
            else (
                lambda op:
                    (
                        lambda args:
                            (
                                lambda u0:
                                    (
                                        xa_be_wasm_tree_rec_uses([xa_air_v_op_arg1(head(args))], bi, ep, u0)
                                        if (al_equal(op, "switch") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("var")))
                                        else u0
                                    )
                            )(xa_be_wasm_tree_rec_uses(xa_be_wasm_ops_vars(args, None), bi, ep, nth(1, r)))
                    )(xa_air_term_args(tm))
            )(str(xa_air_term_op(tm)))
        )
        return xa_be_wasm_tree_scan_blks(blks, al_wrap((bi + 1)), nb, ust1, nth(2, r))

# Filter candidate defs `ks` to valid treed instructions `(name -> ins)`.
# local
def xa_be_wasm_tree_select(ks, ucnt, ublk, uep, dblk, dep, dins, kc, srm, slots, out):
    if (ks is None):
        return out
    else:
        k = head(ks)
        ok = (
            al_equal(ucnt.get(k), 1) and
            (
                al_equal(dblk.get(k), ublk.get(k)) and
                (
                    al_equal(dep.get(k), uep.get(k)) and
                    (
                        al_bool((kc.get(k) is None)) and
                        (al_bool((srm.get(k) is None)) and al_bool((slots.get(k) is None)))
                    )
                )
            )
        )
        return xa_be_wasm_tree_select(tail(ks), ucnt, ublk, uep, dblk, dep, dins, kc, srm, slots, (map_put(out, k, dins.get(k)) if al_truthy(ok) else out))

# Build intra-block single-use pure expression tree map `(ssa-name -> inst)` for `xa-be-wasm-mk-fx`.
def xa_be_wasm_build_trees(blks, nb, kc, srm, slots):
    sc = xa_be_wasm_tree_scan_blks(blks, 0, nb, [{}, {}, {}], [{}, {}, {}])
    ust = head(sc)
    dst = tail(sc)
    return xa_be_wasm_tree_select(map_keys(nth(2, dst)), nth(0, ust), nth(1, ust), nth(2, ust), nth(0, dst), nth(1, dst), nth(2, dst), kc, srm, slots, {})

# Return the treed defining instruction of SSA name `nm`, or nil.
def xa_be_wasm_tree_of(nm, fx):
    tm = fx.get("tree")
    if (tm is None):
        return None
    else:
        return tm.get(nm)

# Match a treed `l.shl`/`l.shr` half of a 64-bit rotate (`(list kind x k)` with `1 <= k <= 63`), else nil.
# local
def xa_be_wasm_rot_half(opnd, fx):
    if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
        return None
    else:
        tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx)
        if (tr is None):
            return None
        else:
            op = str(xa_air_inst_op(tr))
            args = xa_air_inst_args(tr)
            ds = xa_air_inst_dsts(tr)
            if ((al_equal(op, "l.shl") or al_equal(op, "l.shr")) and
                pairp(ds) and
                al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(head(ds))), "i64") and
                pairp(args) and
                pairp(tail(args)) and
                al_eq(xa_air_v_op_tag(head(args)), sym("var")) and
                al_eq(xa_air_v_op_tag(nth(1, args)), sym("imm-i")) and
                numberp(xa_air_v_op_arg1(nth(1, args))) and
                (xa_air_v_op_arg1(nth(1, args)) >= 1) and
                (xa_air_v_op_arg1(nth(1, args)) <= 63)):
                return [(sym("shl") if al_equal(op, "l.shl") else sym("shr")), head(args), xa_air_v_op_arg1(nth(1, args))]
            else:
                return None

# Match `(l.or|l.xor|l.add (l.shl x k) (l.shr x (64-k)))` over treed shift halves, returning `(x . k)` or nil.
# local
def xa_be_wasm_rotl_pair(op64, a0, a1, fx):
    if (not (al_num_eq(op64, 132) or al_num_eq(op64, 133) or al_num_eq(op64, 124))):
        return None
    else:
        h0 = xa_be_wasm_rot_half(a0, fx)
        h1 = (None if (h0 is None) else xa_be_wasm_rot_half(a1, fx))
        if ((not (h1 is None)) and
            (not al_eq(head(h0), head(h1))) and
            al_equal(nth(1, h0), nth(1, h1)) and
            al_num_eq(al_wrap((nth(2, h0) + nth(2, h1))), 64)):
            return cons(nth(1, h0), nth(2, (h0 if al_eq(head(h0), sym("shl")) else h1)))
        else:
            return None

# Tail-recursively verify every leaf in worklist `wl` is a treed `l.zext (imm-type "i64") b1` over `l.and`.
# local
def xa_be_wasm_zext_b1_wl_p(wl, fx, rem):
    if (wl is None):
        return True
    elif (rem <= 0):
        return None
    else:
        opnd = head(wl)
        rest = tail(wl)
        if (not al_eq(xa_air_v_op_tag(opnd), sym("var"))):
            return None
        else:
            tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx)
            if (tr is None):
                return None
            else:
                op = str(xa_air_inst_op(tr))
                as_ = xa_air_inst_args(tr)
                if (al_equal(op, "l.zext") and
                    al_num_eq(xa_list_len(as_), 2) and
                    al_equal(xa_be_wasm_opty(nth(1, as_), fx), "b1")):
                    return xa_be_wasm_zext_b1_wl_p(rest, fx, al_wrap((rem - 1)))
                elif (al_equal(op, "l.and") and al_num_eq(xa_list_len(as_), 2)):
                    return xa_be_wasm_zext_b1_wl_p(cons(nth(0, as_), cons(nth(1, as_), rest)), fx, al_wrap((rem - 1)))
                else:
                    return None

# Tail-recursively flatten treed `l.zext b1` / `l.and` conjunction into its `b1` leaf operands (left-to-right).
# local
def xa_be_wasm_zext_b1_leaves(wl, fx, acc):
    if (wl is None):
        return reverse(acc)
    else:
        opnd = head(wl)
        rest = tail(wl)
        tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(opnd), fx)
        op = str(xa_air_inst_op(tr))
        as_ = xa_air_inst_args(tr)
        if al_equal(op, "l.zext"):
            return xa_be_wasm_zext_b1_leaves(rest, fx, cons(nth(1, as_), acc))
        else:
            return xa_be_wasm_zext_b1_leaves(cons(nth(0, as_), cons(nth(1, as_), rest)), fx, acc)

# Emit `b1` leaf operands combined with `i32.and` onto `acc`, leaving an `i32` 0/1 result on stack.
# local
def xa_be_wasm_emit_b1_and_i32(bs, first_p, fx, mc, acc):
    if (bs is None):
        return cons(acc, mc)
    else:
        r = xa_be_wasm_op(head(bs), 127, None, fx, mc, acc)
        a1 = (head(r) if al_truthy(first_p) else cons(113, head(r)))
        return xa_be_wasm_emit_b1_and_i32(tail(bs), None, fx, tail(r), a1)

# Push a binary integer ALU expression onto the Wasm stack (peepholes `i64.rotl`, `i32.and` of `zext b1`, `& 0xffffffff`, `+ 0`, `- 0`).
def xa_be_wasm_push_alu(ins, op64, op32, fx, mc, acc):
    d = head(xa_air_inst_dsts(ins))
    dt = xa_be_wasm_tyname(xa_air_v_dst_type(d))
    b1p = al_equal(dt, "b1")
    args = xa_air_inst_args(ins)
    a0 = nth(0, args)
    a1 = nth(1, args)
    rot = (xa_be_wasm_rotl_pair(op64, a0, a1, fx) if al_equal(dt, "i64") else None)
    if al_truthy(b1p):
        r = xa_be_wasm_op2(args, 127, fx, mc, acc)
        return [cons(op32, head(r)), tail(r), 127]
    elif (not (rot is None)):
        r = xa_be_wasm_op(head(rot), 126, None, fx, mc, acc)
        return [cons(137, xa_obj_wasm_i64_const(tail(rot), head(r))), tail(r), 126]
    elif (al_equal(dt, "i64") and
        al_num_eq(op64, 131) and
        al_truthy(xa_be_wasm_zext_b1_wl_p([a0, a1], fx, 16))):
        bs = xa_be_wasm_zext_b1_leaves([a0, a1], fx, None)
        r = xa_be_wasm_emit_b1_and_i32(bs, True, fx, mc, acc)
        return [cons(173, head(r)), tail(r), 126]
    elif (al_num_eq(op64, 131) and
        al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(a1), 4294967295)):
        r = xa_be_wasm_op(a0, 126, None, fx, mc, acc)
        return [xa_be_wasm_wrap(dt, cons(173, cons(167, head(r)))), tail(r), 126]
    elif (al_num_eq(op64, 131) and
        al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(a0), 4294967295)):
        r = xa_be_wasm_op(a1, 126, None, fx, mc, acc)
        return [xa_be_wasm_wrap(dt, cons(173, cons(167, head(r)))), tail(r), 126]
    elif (al_equal(dt, "i64") and
        (al_num_eq(op64, 124) or al_num_eq(op64, 125)) and
        al_eq(xa_air_v_op_tag(a1), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(a1), 0)):
        r = xa_be_wasm_op(a0, 126, None, fx, mc, acc)
        return [head(r), tail(r), 126]
    elif (al_equal(dt, "i64") and
        al_num_eq(op64, 124) and
        al_eq(xa_air_v_op_tag(a0), sym("imm-i")) and
        al_num_eq(xa_air_v_op_arg1(a0), 0)):
        r = xa_be_wasm_op(a1, 126, None, fx, mc, acc)
        return [head(r), tail(r), 126]
    else:
        r = xa_be_wasm_op2(args, 126, fx, mc, acc)
        return [xa_be_wasm_wrap(dt, cons(op64, head(r))), tail(r), 126]

# Match a single 16-byte `v.load`/`v.store` whose offset is affine in `iv-nm` (`(l.add iv k)`), recording its
# instruction key in `nth 5` (`skip`) so `xa-be-wasm-emit-vmem` emits an unchecked `v128.load`/`v128.store`.
def xa_be_wasm_lh_match_v128(ins, ii, bi, is_body, iv_nm, defs, hpm, inv_map, valtbl, aff, sar3, cands):
    op = str(xa_air_inst_op(ins))
    args = xa_air_inst_args(ins)
    v128_ok = (
        (
            xa_be_wasm_v128_ty_p(xa_air_v_dst_type(head(xa_air_inst_dsts(ins))))
            if pairp(xa_air_inst_dsts(ins))
            else None
        )
        if al_equal(op, "v.load")
        else (
            xa_be_wasm_v128_ty_p(xa_air_v_op_type(nth(3, args), valtbl))
            if (xa_list_len(args) >= 4)
            else None
        )
    )
    if ((not al_truthy(v128_ok)) or (xa_list_len(args) < 3)):
        return None
    else:
        bop = nth(1, args)
        oop = nth(2, args)
        if (not (al_eq(xa_air_v_op_tag(bop), sym("var")) and al_eq(xa_air_v_op_tag(oop), sym("var")))):
            return None
        else:
            bsym = xa_air_v_op_arg1(bop)
            bnm = str(bsym)
            onm = str(xa_air_v_op_arg1(oop))
            m0 = xa_be_wasm_lh_match_idx(onm, 1, 0, iv_nm, aff, sar3)
            if ((not (m0 is None)) and al_truthy(xa_be_wasm_lh_inv_p(bnm, defs, hpm, inv_map))):
                sh = head(m0)
                k = tail(m0)
                e = (k + 16)
                key = al_wrap((al_wrap((bi * 4294967296)) + ii))
                ck = (bnm + (bytes_byte(0) + ("1:" + str(sh))))
                prev = cands.get(ck)
                ent = (
                    [bsym, 1, sh, k, e, [key], is_body, None]
                    if (prev is None)
                    else [
                        bsym,
                        1,
                        sh,
                        (k if (k < nth(3, prev)) else nth(3, prev)),
                        (e if (e > nth(4, prev)) else nth(4, prev)),
                        cons(key, nth(5, prev)),
                        al_or(nth(6, prev), lambda: is_body),
                        nth(7, prev)
                    ]
                )
                return map_put(cands, ck, ent)
            else:
                return None

# True when scalar-only FFI type `ty` is an unboxed integer/bool (never calls `rt_ffi_box_f64` heap allocator).
# local
def xa_be_wasm_mcu_int_ty_p(ty):
    s = str(ty)
    return (
        al_equal(s, "i64") or
        (
            al_equal(s, "int") or
            (al_equal(s, "u64") or (al_equal(s, "i32") or (al_equal(s, "u32") or al_equal(s, "bool"))))
        )
    )

# True when every runtime FFI marshaler possibly called by `xa-be-wasm-gen-export-mcu` is itself proven `nogc` (zero heap allocation).
def xa_be_wasm_mcu_marshals_nogc_p(nogc, mc):
    return (
        (
            al_bool((xa_be_wasm_fn_info("rt_ffi_i64_to_val", mc) is None)) or
            al_bool((not (nogc.get("rt_ffi_i64_to_val") is None)))
        ) and
        (
            (
                al_bool((xa_be_wasm_fn_info("rt_ffi_u64_to_val", mc) is None)) or
                al_bool((not (nogc.get("rt_ffi_u64_to_val") is None)))
            ) and
            (
                (
                    al_bool((xa_be_wasm_fn_info("rt_ffi_bool_to_val", mc) is None)) or
                    al_bool((not (nogc.get("rt_ffi_bool_to_val") is None)))
                ) and
                (
                    al_bool((xa_be_wasm_fn_info("rt_ffi_val_to_i64", mc) is None)) or
                    al_bool((not (nogc.get("rt_ffi_val_to_i64") is None)))
                )
            )
        )
    )

# True when export `d` has only non-allocating integer/bool params and scalar/void return.
def xa_be_wasm_exp_nogc_int_p(d):
    rt = str(xa_ffi_exp_ret(d))
    return (
        (True if al_equal(rt, "void") else xa_be_wasm_mcu_scalar_ty_p(rt))
        if al_truthy(xa_be_wasm_mcu_int_params_ok_p(xa_ffi_exp_params(d)))
        else None
    )

# local
def xa_be_wasm_mcu_int_params_ok_p(ps):
    if (ps is None):
        return True
    elif al_truthy(xa_be_wasm_mcu_int_ty_p(tail(head(ps)))):
        return xa_be_wasm_mcu_int_params_ok_p(tail(ps))
    else:
        return None

# True when scalar-only FFI type `ty` needs no host-memory exchange pointer (`alien_wasm_alloc`).
# local
def xa_be_wasm_mcu_scalar_ty_p(ty):
    s = str(ty)
    return al_or(xa_be_wasm_mcu_int_ty_p(s), lambda: (al_equal(s, "f64") or al_equal(s, "f32")))

# True when every export parameter in `ps` is pure scalar (no `c-ptr`, `c-str`, `c-bytes`).
# local
def xa_be_wasm_mcu_params_ok_p(ps):
    if (ps is None):
        return True
    elif al_truthy(xa_be_wasm_mcu_scalar_ty_p(tail(head(ps)))):
        return xa_be_wasm_mcu_params_ok_p(tail(ps))
    else:
        return None

# True when every export in `exps` uses only scalar params and scalar/void return.
def xa_be_wasm_exps_scalar_only_p(exps):
    if (exps is None):
        return True
    else:
        d = head(exps)
        rt = str(xa_ffi_exp_ret(d))
        if (al_truthy(xa_be_wasm_mcu_params_ok_p(xa_ffi_exp_params(d))) and
            (al_equal(rt, "void") or al_truthy(xa_be_wasm_mcu_scalar_ty_p(rt)))):
            return xa_be_wasm_exps_scalar_only_p(tail(exps))
        else:
            return None

# Verify all instructions `i..n-1` of a block never touch a TC slot >= 4096 nor `rt_wasm_ffi_*`.
# local
def xa_be_wasm_mcu_insts_ok_p(insts, i, n):
    if (i >= n):
        return True
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        if al_equal(op, "l.tc.addr"):
            return None
        elif (al_equal(op, "l.tc.load") or al_equal(op, "l.tc.store")):
            a0 = (head(args) if pairp(args) else None)
            sinfo = (
                xa_air_tc_slot_info(str(xa_air_v_op_arg1(a0)))
                if ((not (a0 is None)) and al_eq(xa_air_v_op_tag(a0), sym("imm-sym")))
                else None
            )
            if (pairp(sinfo) and
                numberp(nth(0, sinfo)) and
                (nth(0, sinfo) >= 0) and
                (al_wrap((nth(0, sinfo) + 8)) <= 4096)):
                return xa_be_wasm_mcu_insts_ok_p(insts, al_wrap((i + 1)), n)
            else:
                return None
        elif ((al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) and
            al_truthy((
                lambda cn:
                    (
                        stringp(cn) and
                        (
                            al_equal(cn, "rt_wasm_ffi_alloc") or
                            (
                                al_equal(cn, "rt_wasm_ffi_free") or
                                (al_equal(cn, "rt_wasm_ffi_grow") or al_equal(cn, "rt_wasm_ffi_take"))
                            )
                        )
                    )
            )(xa_air_v_callee_name(args)))):
            return None
        else:
            return xa_be_wasm_mcu_insts_ok_p(insts, al_wrap((i + 1)), n)

# Verify all blocks `bi..nb-1` of a function obey the compact 4 KiB TC & zero-FFI-alloc invariant.
# local
def xa_be_wasm_mcu_blks_ok_p(blks, bi, nb):
    if (bi >= nb):
        return True
    else:
        insts = xa_air_blk_insts(xa_air_v_blk_at(blks, bi))
        if al_truthy(xa_be_wasm_mcu_insts_ok_p(insts, 0, xa_air_v_ninsts(insts))):
            return xa_be_wasm_mcu_blks_ok_p(blks, al_wrap((bi + 1)), nb)
        else:
            return None

# Verify every AIR-L function in `fns` never touches TC offset >= 4096 nor `rt_wasm_ffi_*`.
def xa_be_wasm_fns_no_high_tc_p(fns):
    if (fns is None):
        return True
    else:
        blks = xa_air_fn_blocks(head(fns))
        if al_truthy(xa_be_wasm_mcu_blks_ok_p(blks, 0, xa_air_v_nblks(blks))):
            return xa_be_wasm_fns_no_high_tc_p(tail(fns))
        else:
            return None

# Pre-RT MCU candidate gate: explicit `--wasm-embedded` `--lib` module (keeps ordinary `--wasm-compact` FFI arena intact)
# with zero heap/syms/arena/ffi-cleanup/imports and scalar-only exports.
def xa_be_wasm_mcu_cand_p(td, lib_p, caps, exps, exts, bclo_flbls, ufns):
    wo = nth(8, td)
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
                                                                    (xa_be_wasm_fns_no_high_tc_p(ufns) if al_truthy(xa_be_wasm_exps_scalar_only_p(exps)) else None)
                                                                    if (bclo_flbls is None)
                                                                    else None
                                                                )
                                                                if (exts is None)
                                                                else None
                                                            )
                                                            if (caps.get("uses-ffi-cleanup") is None)
                                                            else None
                                                        )
                                                        if (caps.get("uses-arena") is None)
                                                        else None
                                                    )
                                                    if (caps.get("uses-syms") is None)
                                                    else None
                                                )
                                                if (caps.get("uses-heap") is None)
                                                else None
                                            )
                                            if (wo.get("stack-kib") is None)
                                            else None
                                        )
                                        if al_equal(wo.get("min-pages"), 1)
                                        else None
                                    )
                                    if (not (wo.get("strip") is None))
                                    else None
                                )
                                if (not (wo.get("no-tail-call") is None))
                                else None
                            )
                            if (not (wo.get("no-simd") is None))
                            else None
                        )
                        if (not (wo.get("no-eh") is None))
                        else None
                    )
                    if (not (wo.get("compact") is None))
                    else None
                )
                if (not (wo is None))
                else None
            )
            if pairp(exps)
            else None
        )
        if al_truthy(lib_p)
        else None
    )

# Context-aware lowest shadow-stack address (8 KiB in 1-page MCU zero-GC mode, 135168 otherwise).
def xa_be_wasm_shadow_lo_mc(mc):
    if al_truthy(mc.get("mcu-nogc")):
        return 8192
    else:
        return xa_be_wasm_shadow_lo()

# Context-aware soft shadow-stack limit (12 KiB in 1-page MCU zero-GC mode, 200704 otherwise).
def xa_be_wasm_shadow_soft_mc(mc):
    if al_truthy(mc.get("mcu-nogc")):
        return 12288
    else:
        return xa_be_wasm_shadow_soft()

# Inline 61-bit fixnum tagging for scalar MCU export-c params (zero call on the hot path; exact `rt_ffi_*` slow path on overflow).
# local
def xa_be_wasm_mcu_ffi_in_fast(i, ty, mc, acc):
    s = str(ty)
    if (al_equal(s, "i64") or al_equal(s, "int")):
        return xa_be_wasm_asm(
            acc,
            lget(i),
            i64(1152921504606846976),
            op(124),
            i64(61),
            op(136),
            op(80),
            if_(126),
            lget(i),
            i64(3),
            op(134),
            else_(),
            lget(i),
            call_fn("rt_ffi_i64_to_val", mc),
            end()
        )
    elif al_equal(s, "u64"):
        return xa_be_wasm_asm(
            acc,
            lget(i),
            i64(60),
            op(136),
            op(80),
            if_(126),
            lget(i),
            i64(3),
            op(134),
            else_(),
            lget(i),
            call_fn("rt_ffi_u64_to_val", mc),
            end()
        )
    elif al_equal(s, "i32"):
        return xa_be_wasm_asm(acc, lget(i), op(172), i64(3), op(134))
    elif al_equal(s, "u32"):
        return xa_be_wasm_asm(acc, lget(i), op(173), i64(3), op(134))
    else:
        return xa_be_wasm_ffi_in(ty, mc, xa_obj_wasm_local_get(i, acc))

# Directly marshal scalar export-c params `i..` onto the Wasm operand stack (no shadow-stack frame, for nogc MCU exports).
def xa_be_wasm_mcu_exp_params(ps, i, mc, acc):
    if (ps is None):
        return acc
    else:
        return xa_be_wasm_mcu_exp_params(tail(ps), al_wrap((i + 1)), mc, xa_be_wasm_mcu_ffi_in_fast(i, tail(head(ps)), mc, acc))

# Inline fixnum return unboxing for `i64`/`int` MCU exports using scratch i64 local `rloc` (falls back to `rt_ffi_val_to_i64`).
# local
def xa_be_wasm_mcu_ffi_out_fast(ret, rloc, mc, acc):
    s = str(ret)
    if (al_equal(s, "i64") or al_equal(s, "int")):
        return xa_be_wasm_asm(
            acc,
            ltee(rloc),
            i64(7),
            op(131),
            op(80),
            if_(126),
            lget(rloc),
            i64(3),
            op(135),
            else_(),
            lget(rloc),
            call_fn("rt_ffi_val_to_i64", mc),
            end()
        )
    else:
        return xa_be_wasm_ffi_out(ret, mc, acc)

# Refresh bounds-check globals during `__wasm_rt_init` in 1-page MCU mode so hot exports skip `memory.size`.
def xa_be_wasm_init_sync_memlim(mc, acc):
    if al_truthy(mc.get("mcu-nogc")):
        return xa_be_wasm_asm(acc, call_fn("rt_wasm_sync_memlim", mc))
    else:
        return acc

# Emit a compact zero-frame export-c wrapper for `mcu-nogc` + `--wasm-no-eh` when `afn` is `nogc`.
# Uses a single cold-path branch for init/reset/lasterr-clear and inline 61-bit fixnum marshaling (zero runtime calls on hot path).
def xa_be_wasm_gen_export_mcu(csym, pvts, rvt, ps, info, ret, mc):
    wlm = mc.get("wleaf-map")
    wle = (wlm.get(csym) if ((not (wlm is None)) and (mc.get("caps").get("has-big") is None)) else None)
    if (not (wle is None)):
        return xa_be_wasm_gen_export_leaf(csym, pvts, rvt, ps, wle, ret, mc)
    else:
        rloc = xa_list_len(pvts)
        need_rloc = (lambda s: (al_equal(s, "i64") or al_equal(s, "int")))(str(ret))
        call0 = xa_obj_wasm_call(nth(0, info), xa_be_wasm_mcu_exp_params(ps, 0, mc, None))
        call = (
            xa_obj_wasm_i64_const(7, call0)
            if (xa_be_wasm_info_rvt(info) is None)
            else xa_be_wasm_conv(xa_be_wasm_info_rvt(info), 126, xa_be_wasm_call_legacy(info, call0))
        )
        wo = mc.get("wo")
        fixed1_p = (al_bool((not (wo is None))) and al_equal(wo.get("max-pages"), 1))
        le = xa_be_wasm_lasterr(mc)
        scr24 = (xa_be_wasm_scratch(mc) + 24)
        a0 = xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_inited()),
            i32(2),
            op(115),
            gget(xa_be_wasm_g_act()),
            op(114),
            gget(xa_be_wasm_g_leaf_err()),
            i64(0),
            op(82),
            op(114),
            i32(le),
            mem(45, 0, 0),
            op(114),
            i32(scr24),
            mem(40, 2, 0),
            op(114),
            if_(64),
            gget(xa_be_wasm_g_act()),
            if_(64),
            call_fn("rt_wasm_reset_state", mc),
            end(),
            i32(1),
            gset(xa_be_wasm_g_act()),
            gget(xa_be_wasm_g_inited()),
            i32(2),
            op(72),
            if_(64),
            call_fn("__wasm_rt_init", mc),
            end(),
            i32(le),
            i32(0),
            mem(58, 0, 0),
            i32(scr24),
            i32(0),
            mem(54, 2, 0),
            i32(2),
            gset(xa_be_wasm_g_inited()),
            i64(0),
            gset(xa_be_wasm_g_leaf_err()),
            end(),
            i32(1),
            gset(xa_be_wasm_g_act())
        )
        a1 = (a0 if al_truthy(fixed1_p) else xa_be_wasm_asm(a0, call_fn("rt_wasm_sync_memlim", mc)))
        a2 = xa_be_wasm_asm(
            a1,
            xa_be_wasm_acc_append(call),
            xa_be_wasm_mcu_ffi_out_fast(ret, rloc, mc),
            xa_be_wasm_leave()
        )
        return [csym, pvts, (None if (rvt is None) else [rvt]), ([126] if al_truthy(need_rloc) else None), a2]

# Match one pure 1-inst `l.lt`/`l.eq`/`l.ne` decision node on `scrut` (`i64`) in `blk`.
# Returns `(list kind scrut key tref eref)` where `kind` is `'lt` or `'eq`, or nil.
# local
def xa_be_wasm_dt_match_blk(blk, b, scrut, fdef, valtbl, single_p):
    insts = xa_air_blk_insts(blk)
    ni = al_len(insts)
    tm = xa_air_blk_term(blk)
    top = ("" if (tm is None) else str(xa_air_term_op(tm)))
    ta = (None if (tm is None) else xa_air_term_args(tm))
    if (not (al_equal(top, "br") and
        al_num_eq(xa_list_len(ta), 3) and
        al_eq(xa_air_v_op_tag(nth(0, ta)), sym("var")) and
        al_eq(xa_air_v_op_tag(nth(1, ta)), sym("blk-ref")) and
        al_eq(xa_air_v_op_tag(nth(2, ta)), sym("blk-ref")) and
        al_truthy((al_bool(al_num_eq(ni, 1)) if al_truthy(single_p) else al_bool((ni >= 1)))))):
        return None
    else:
        cn = xa_air_v_op_arg1(nth(0, ta))
        ci = (insts[0] if al_truthy(single_p) else fdef.get(cn))
        ds = (None if (ci is None) else xa_air_inst_dsts(ci))
        dst_ok = (
            al_bool((not al_truthy(single_p))) or
            (pairp(ds) and (al_bool((tail(ds) is None)) and al_equal(xa_air_v_dst_name(head(ds)), cn)))
        )
        cop = ("" if ((ci is None) or (not al_truthy(dst_ok))) else str(xa_air_inst_op(ci)))
        as_ = (None if ((ci is None) or (not al_truthy(dst_ok))) else xa_air_inst_args(ci))
        if (al_equal(cop, "l.lt") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            ((scrut is None) or al_equal(xa_air_v_op_arg1(nth(0, as_)), scrut)) and
            al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(nth(1, as_)))) and
            al_equal(str(xa_air_v_op_type(nth(0, as_), valtbl)), "i64") and
            (nth(2, nth(1, ta)) is None) and
            (nth(2, nth(2, ta)) is None)):
            return [sym("lt"), xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)), nth(1, ta), nth(2, ta)]
        elif ((al_equal(cop, "l.eq") or al_equal(cop, "l.ne")) and
            al_num_eq(xa_list_len(as_), 2) and
            (nth(2, nth(1, ta)) is None) and
            (nth(2, nth(2, ta)) is None)):
            vi = xa_air_opt_l_af_var_imm(as_)
            if ((not (vi is None)) and
                ((scrut is None) or al_equal(head(vi), scrut)) and
                al_truthy(xa_air_opt_l_af_s60_p(tail(vi))) and
                al_equal(str(xa_air_v_op_type([sym("var"), head(vi)], valtbl)), "i64")):
                if al_equal(cop, "l.eq"):
                    return [sym("eq"), head(vi), tail(vi), nth(1, ta), nth(2, ta)]
                else:
                    return [sym("eq"), head(vi), tail(vi), nth(2, ta), nth(1, ta)]
            else:
                return None
        else:
            return None

# Tail-recursively walk internal single-pred decision-tree blocks `wl` (items `(list nid lo hi)`) on `scrut`,
# enforcing that every `l.eq` arm key lies strictly within the `[lo, hi]` interval implied by dominating `l.lt` edges.
# local
def xa_be_wasm_dt_walk(wl, scrut, blks, blkidx, ic, fdef, vt, ublk, dref, arms, keys, seen):
    if (wl is None):
        if (dref is None):
            return None
        else:
            return [arms, dref, seen]
    else:
        it = head(wl)
        rest = tail(wl)
        nid = nth(0, it)
        lo = nth(1, it)
        hi = nth(2, it)
        if (al_num_eq(nid, 0) or
            (nid in seen) or
            (not al_num_eq(ic.get(nid), 1)) or
            ((not (lo is None)) and (not (hi is None)) and (lo > hi))):
            return None
        else:
            blk = al_vec_ref(blks, nid)
            if (not (xa_air_blk_params(blk) is None)):
                return None
            else:
                m = xa_be_wasm_dt_match_blk(blk, nid, scrut, fdef, vt, True)
                if (m is None):
                    return None
                else:
                    ds = xa_air_inst_dsts(xa_air_blk_insts(blk)[0])
                    cn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
                    u = (-1 if (cn is None) else ublk.get(cn))
                    if (not ((u is None) or al_num_eq(u, nid))):
                        return None
                    else:
                        seen1 = map_put(seen, nid, True)
                        if al_eq(nth(0, m), sym("lt")):
                            piv = nth(2, m)
                            lid = blkidx.get(nth(1, nth(3, m)))
                            rid = blkidx.get(nth(1, nth(4, m)))
                            l_hi = ((piv - 1) if ((hi is None) or ((piv - 1) < hi)) else hi)
                            r_lo = (piv if ((lo is None) or (piv > lo)) else lo)
                            if ((lid is None) or (rid is None)):
                                return None
                            else:
                                return xa_be_wasm_dt_walk(cons([lid, lo, l_hi], cons([rid, r_lo, hi], rest)), scrut, blks, blkidx, ic, fdef, vt, ublk, dref, arms, keys, seen1)
                        else:
                            kv = nth(2, m)
                            aref = nth(3, m)
                            eref = nth(4, m)
                            if ((kv in keys) or ((not (lo is None)) and (kv < lo)) or ((not (hi is None)) and (kv > hi))):
                                return None
                            else:
                                arms1 = cons(cons(kv, aref), arms)
                                keys1 = map_put(keys, kv, True)
                                if ((nth(2, eref) is None) and
                                    al_truthy((
                                        lambda eid:
                                            (
                                                al_bool((not (eid is None))) and
                                                (
                                                    al_bool(al_num_eq(ic.get(eid), 1)) and
                                                    (
                                                        al_bool((not (eid in seen1))) and
                                                        al_bool((not (xa_be_wasm_dt_match_blk(al_vec_ref(blks, eid), eid, scrut, fdef, vt, True) is None)))
                                                    )
                                                )
                                            )
                                    )(blkidx.get(nth(1, eref))))):
                                    return xa_be_wasm_dt_walk(cons([blkidx.get(nth(1, eref)), lo, hi], rest), scrut, blks, blkidx, ic, fdef, vt, ublk, dref, arms1, keys1, seen1)
                                elif ((dref is None) or al_equal(dref, eref)):
                                    return xa_be_wasm_dt_walk(rest, scrut, blks, blkidx, ic, fdef, vt, ublk, eref, arms1, keys1, seen1)
                                else:
                                    return None

# Check whether all keys in `arms` are multiples of 8 (and find `lo, hi` bounds).
# local
def xa_be_wasm_dt_keys_info(arms, all8, lo, hi):
    if (arms is None):
        return [all8, lo, hi]
    else:
        k = head(head(arms))
        d8 = (al_bool(al_num_eq((k % 8), 0)) if al_truthy(all8) else None)
        return xa_be_wasm_dt_keys_info(tail(arms), d8, (k if ((lo is None) or (k < lo)) else lo), (k if ((hi is None) or (k > hi)) else hi))

# Build `(sw-arm key bref)` list from `(key . bref)` pairs, optionally dividing keys by 8 for `val` switch.
# local
def xa_be_wasm_dt_mk_arms(arms, div8, acc):
    if (arms is None):
        return reverse(acc)
    else:
        p = head(arms)
        k = (al_div(head(p), 8) if al_truthy(div8) else head(p))
        return xa_be_wasm_dt_mk_arms(tail(arms), div8, cons([sym("sw-arm"), k, tail(p)], acc))

# Scan blocks `b..nb-1` for a pure `l.lt`/`l.eq` decision tree convertible to a dense Wasm `switch` (`br_table`).
# local
def xa_be_wasm_dt_scan(blks, b, nb, blkidx, ic, fdef, vt, ublk):
    if (b >= nb):
        return None
    else:
        blk = al_vec_ref(blks, b)
        m = xa_be_wasm_dt_match_blk(blk, b, None, fdef, vt, None)
        if (m is None):
            return xa_be_wasm_dt_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
        else:
            scrut = nth(1, m)
            wk = (
                (
                    lambda piv:
                        (
                            lambda lid:
                                (
                                    lambda rid:
                                        (
                                            None
                                            if ((lid is None) or (rid is None))
                                            else xa_be_wasm_dt_walk([[lid, None, (piv - 1)], [rid, piv, None]], scrut, blks, blkidx, ic, fdef, vt, ublk, None, None, {}, map_put({}, b, True))
                                        )
                                )(blkidx.get(nth(1, nth(4, m))))
                        )(blkidx.get(nth(1, nth(3, m))))
                )(nth(2, m))
                if al_eq(nth(0, m), sym("lt"))
                else (
                    lambda eref:
                        (
                            None
                            if (not (nth(2, eref) is None))
                            else (
                                lambda eid:
                                    (
                                        None
                                        if (eid is None)
                                        else xa_be_wasm_dt_walk([[eid, None, None]], scrut, blks, blkidx, ic, fdef, vt, ublk, None, [cons(nth(2, m), nth(3, m))], map_put({}, nth(2, m), True), map_put({}, b, True))
                                    )
                            )(blkidx.get(nth(1, eref)))
                        )
                )(nth(4, m))
            )
            if (wk is None):
                return xa_be_wasm_dt_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
            else:
                arms = nth(0, wk)
                dref = nth(1, wk)
                seen = nth(2, wk)
                narms = xa_list_len(arms)
                if ((narms < 4) or (not al_truthy(xa_air_opt_l_af_targets_safe_p(arms, dref, seen, blkidx)))):
                    return xa_be_wasm_dt_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
                else:
                    ki = xa_be_wasm_dt_keys_info(arms, True, None, None)
                    si = fdef.get(scrut)
                    v_scrut = (
                        head(xa_air_inst_args(si))
                        if (al_truthy(nth(0, ki)) and
                            (not (si is None)) and
                            al_equal(str(xa_air_inst_op(si)), "l.val.bits") and
                            pairp(xa_air_inst_args(si)) and
                            al_eq(xa_air_v_op_tag(head(xa_air_inst_args(si))), sym("var")))
                        else None
                    )
                    div8 = al_bool((not (v_scrut is None)))
                    lo = (al_div(nth(1, ki), 8) if al_truthy(div8) else nth(1, ki))
                    hi = (al_div(nth(2, ki), 8) if al_truthy(div8) else nth(2, ki))
                    span = (hi - lo)
                    if ((span <= 255) and (span <= al_wrap((3 * narms)))):
                        return [
                            b,
                            (v_scrut if al_truthy(div8) else [sym("var"), scrut]),
                            xa_be_wasm_dt_mk_arms(xa_air_opt_l_af_sort_arms(arms, None), div8, None),
                            dref
                        ]
                    else:
                        return xa_be_wasm_dt_scan(blks, al_wrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)

# Convert dense `l.lt`/`l.eq` decision trees in `fn` into O(1) `switch` (`br_table`) for Wasm32.
def xa_be_wasm_dtree_to_switch_fn(fn):
    blks = xa_air_fn_blocks(fn)
    nb = al_len(blks)
    if ((nb < 5) or
        al_truthy(xa_air_opt_has_handler_p(blks, 0, nb)) or
        al_truthy(xa_air_opt_l_ic_has_hcase_p(blks, 0, nb))):
        return fn
    else:
        bi = xa_air_fn_blkidx(fn)
        vt = xa_air_fn_valtbl(fn)
        ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, {})
        fdef = xa_air_opt_l_af_fdef_blks(blks, 0, nb, {})
        ub = xa_air_opt_l_af_var_ublk(blks, 0, nb, {})
        hit = xa_be_wasm_dt_scan(blks, 0, nb, bi, ic, fdef, vt, ub)
        if (hit is None):
            return fn
        else:
            b0 = nth(0, hit)
            blk = al_vec_ref(blks, b0)
            nterm = xa_air_mk_term(
                "switch",
                cons(nth(1, hit), xa_append_fast(nth(2, hit), [nth(3, hit)])),
                xa_air_term_src(xa_air_blk_term(blk)),
                None
            )
            nblk = xa_air_mk_blk(
                xa_air_blk_id(blk),
                xa_air_blk_name(blk),
                xa_air_blk_params(blk),
                xa_air_blk_insts(blk),
                nterm,
                xa_air_blk_attrs(blk)
            )
            nb2 = xa_air_opt_l_fd_rebuild(blks, 0, nb, map_put({}, b0, nblk), None)
            return xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(fn, nb2, bi)))

# Peel linear entry fixnum guards off pure-scalar leaf `fn` into a guard-free tagged clone named `cnm`, or nil.
# local
def xa_be_wasm_peel_tagged_leaf(fn, cnm, params, ret_ty):
    if (not ((al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")) and
        al_truthy(xa_be_x64_leaf_air_ok_p(fn, params, ret_ty)))):
        return None
    else:
        blks = xa_air_fn_blocks(fn)
        nb = al_len(blks)
        bi = xa_air_fn_blkidx(fn)
        ic = xa_air_opt_l_ic_incnts(blks, 0, nb, bi, {})
        pl = xa_be_leaf_ut_peel(0, blks, bi, ic, {}, 8, None)
        body_bid = nth(0, pl)
        aliases = reverse(nth(1, pl))
        rc = xa_be_leaf_ut_reach([body_bid], blks, bi, {}, None)
        ord = tail(rc)
        if (al_num_eq(body_bid, 0) or (not al_truthy(xa_be_leaf_ut_cfg_ok_p(ord, body_bid, blks)))):
            return None
        else:
            al_i = xa_be_wasm_peel_bits_insts(aliases, None)
            nblks = xa_be_wasm_peel_rebuild(ord, 0, blks, body_bid, xa_air_fn_params(fn), al_i, None)
            fn0 = xa_air_mk_fn(
                cnm,
                xa_air_fn_params(fn),
                xa_air_fn_rets(fn),
                0,
                0,
                nblks,
                None,
                None,
                None,
                ["loop-opt"]
            )
            fn1 = xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(fn0, nblks)))
            chk = xa_air_verify_mod_opts(xa_air_mk_mod("wlt_chk", None, [fn1], None), None)
            if al_truthy(head(chk)):
                return fn1
            else:
                return None

# local
def xa_be_wasm_peel_bits_insts(aliases, acc):
    if (aliases is None):
        return reverse(acc)
    else:
        a = head(aliases)
        return xa_be_wasm_peel_bits_insts(tail(aliases), cons(
            xa_air_mk_inst([[head(a), "i64"]], "l.val.bits", [[sym("var"), tail(a)]], None, None, None),
            acc
        ))

# local
def xa_be_wasm_peel_rebuild(ord, idx, blks, body_bid, fps, al_i, acc):
    if (ord is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = head(ord)
        blk = al_vec_ref(blks, b)
        is_e = al_bool(al_num_eq(b, body_bid))
        bi = xa_air_blk_insts(blk)
        ni = (
            xa_air_list_to_vec(xa_append_fast(al_i, reverse(xa_air_opt_l_ic_push_vec(bi, 0, al_len(bi), None))))
            if al_truthy(is_e)
            else bi
        )
        nb = xa_air_mk_blk(
            idx,
            xa_air_blk_name(blk),
            (fps if al_truthy(is_e) else None),
            ni,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )
        return xa_be_wasm_peel_rebuild(tail(ord), al_wrap((idx + 1)), blks, body_bid, fps, None, cons(nb, acc))

# Map all user functions through `xa-be-wasm-dtree-to-switch-fn`.
# local
def xa_be_wasm_dtree_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        return xa_be_wasm_dtree_fns(tail(fns), cons(xa_be_wasm_dtree_to_switch_fn(head(fns)), acc))

# True when every param type in `ps` is an inline-checkable integer for `xa-be-wasm-gen-export-leaf`.
# local
def xa_be_wasm_leaf_ps_ok_p(ps):
    if (ps is None):
        return True
    elif al_truthy((
        lambda s:
            (
                al_equal(s, "i64") or
                (al_equal(s, "int") or (al_equal(s, "u64") or (al_equal(s, "i32") or al_equal(s, "u32"))))
            )
    )(str(tail(head(ps))))):
        return xa_be_wasm_leaf_ps_ok_p(tail(ps))
    else:
        return None

# Global index of the pure-leaf error/init-state flag (`$g_leaf_err`, i64 with bit 60 set when dirty):
# 0=clean, (1<<60)|1=i64/u64 ovf, (1<<60)|3=lasterr-buf, (1<<60)|4=init-bad.
def xa_be_wasm_g_leaf_err():
    return 27

# Raw 61-bit overflow string matching `rt_d_msg_i64ovf` (reused at `xstr_<sid>+16` when already interned).
# local
def xa_be_wasm_msg_i64ovf_raw():
    return "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n"

# Static NUL-terminated overflow message returned by `alien_last_error` when `rt_d_msg_i64ovf` was shaken out.
def xa_be_wasm_msg_i64ovf():
    return ("LispError: " + xa_be_wasm_msg_i64ovf_raw())

# Append bytes to the linear-memory `lasterr` buffer, resetting stale length if a zero-call leaf cleared `$g_leaf_err`.
def xa_be_wasm_lasterr_append_vec(lsrc, ln, lt, mc, acc):
    scr24 = (xa_be_wasm_scratch(mc) + 24)
    return xa_be_wasm_asm(
        xa_be_wasm_buf_append(
            xa_be_wasm_lasterr(mc),
            4095,
            scr24,
            lsrc,
            ln,
            lt,
            True,
            xa_be_wasm_asm(
                acc,
                gget(xa_be_wasm_g_leaf_err()),
                i64(1152921504606846979),
                op(82),
                if_(64),
                i32(scr24),
                i32(0),
                mem(54, 2, 0),
                end()
            )
        ),
        gget(xa_be_wasm_g_inited()),
        i32(2),
        op(70),
        if_(64),
        i32(3),
        gset(xa_be_wasm_g_inited()),
        end(),
        i64(1152921504606846979),
        gset(xa_be_wasm_g_leaf_err())
    )

# Build the Wasm body of `alien_last_error`, preserving the `"LispError: "` prefix on `$g_leaf_err == (1<<60)|1`:
# when both `"LispError: "` and `rt_d_msg_i64ovf` are already interned, stitches them into `lasterr` via `memory.copy`
# (avoiding duplicating the 107 B string); otherwise returns static `rt_wasm_msg_i64ovf` directly.
def xa_be_wasm_last_error_body(mc):
    has_wl = pairp(map_keys(mc.get("wleaf-map")))
    le = xa_be_wasm_lasterr(mc)
    cm = mc.get("cmod")
    ovf_sid = (
        xa_sb_get_val(xa_be_wasm_msg_i64ovf_raw(), xa_cmod_xcmstrs(cm))
        if (al_truthy(has_wl) and (not (cm is None)))
        else None
    )
    pfx_sid = (xa_sb_get_val("LispError: ", xa_cmod_xcmstrs(cm)) if (not (ovf_sid is None)) else None)
    reuse_p = (al_bool((not (ovf_sid is None))) and al_bool((not (pfx_sid is None))))
    ovf_arm = (
        xa_be_wasm_asm(
            None,
            i32(le),
            xa_be_wasm_addr32(xa_obj_sym("xstr_", pfx_sid, cm), 16),
            i32(11),
            mcopy(),
            i32((le + 11)),
            xa_be_wasm_addr32(xa_obj_sym("xstr_", ovf_sid, cm), 16),
            i32((al_len(xa_be_wasm_msg_i64ovf_raw()) + 1)),
            mcopy(),
            i32(le)
        )
        if al_truthy(reuse_p)
        else xa_be_wasm_addr32("rt_wasm_msg_i64ovf", 0, None)
    )
    if al_truthy(has_wl):
        return xa_be_wasm_asm(
            xa_append_fast(
                ovf_arm,
                xa_be_wasm_asm(None, gget(xa_be_wasm_g_leaf_err()), i64(1152921504606846977), op(81), if_(127))
            ),
            else_(),
            gget(xa_be_wasm_g_leaf_err()),
            i64(1152921504606846979),
            op(81),
            if_(127),
            i32(le),
            mem(45, 0, 0),
            if_(127),
            i32(le),
            else_(),
            i32(0),
            end(),
            else_(),
            i32(0),
            end(),
            end()
        )
    else:
        return xa_be_wasm_asm(None, i32(le), mem(45, 0, 0), if_(127), i32(le), else_(), i32(0), end())

# Build the shared outlined cold helper `rt_wasm_leaf_cold(ov: i32)` for non-inlined leaf exports.
# Reports 61-bit overflow via `$g_leaf_err = (1<<60)|1` + `unreachable` so `rt_ffi_i64_to_val` / `rt_d_msg_i64ovf` can shake out.
def xa_be_wasm_leaf_cold_body(mc):
    le = xa_be_wasm_lasterr(mc)
    scr24 = (xa_be_wasm_scratch(mc) + 24)
    return xa_be_wasm_asm(
        None,
        gget(xa_be_wasm_g_act()),
        if_(64),
        call_fn("rt_wasm_reset_state", mc),
        end(),
        i32(1),
        gset(xa_be_wasm_g_act()),
        gget(xa_be_wasm_g_inited()),
        i32(2),
        op(72),
        if_(64),
        call_fn("__wasm_rt_init", mc),
        end(),
        i32(le),
        i32(0),
        mem(58, 0, 0),
        i32(scr24),
        i32(0),
        mem(54, 2, 0),
        i32(2),
        gset(xa_be_wasm_g_inited()),
        i64(0),
        gset(xa_be_wasm_g_leaf_err()),
        lget(0),
        if_(64),
        i64(1152921504606846977),
        gset(xa_be_wasm_g_leaf_err()),
        unreach(),
        end(),
        i32(0),
        gset(xa_be_wasm_g_act())
    )

# Re-fold single-use `(l.add (l.shl x (i k)) x)` (`k in 4..16`) into 1-insn `(l.mul x (i (2^k+1)))` for compact Wasm32 leaves.
# local
def xa_be_wasm_fold_mul2k1_insts(insts, i, n, sh_m, uc, acc):
    if (i >= n):
        return reverse(acc)
    else:
        ins = al_vec_ref(insts, i)
        op = str(xa_air_inst_op(ins))
        as_ = xa_air_inst_args(ins)
        ds = xa_air_inst_dsts(ins)
        dn = (xa_air_v_dst_name(head(ds)) if (pairp(ds) and (tail(ds) is None)) else None)
        if ((not (dn is None)) and
            al_equal(op, "l.shl") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("imm-i")) and
            numberp(xa_air_v_op_arg1(nth(1, as_))) and
            (xa_air_v_op_arg1(nth(1, as_)) >= 4) and
            (xa_air_v_op_arg1(nth(1, as_)) <= 16) and
            al_equal(uc.get(dn), 1)):
            return xa_be_wasm_fold_mul2k1_insts(insts, al_wrap((i + 1)), n, map_put(sh_m, dn, cons(xa_air_v_op_arg1(nth(0, as_)), xa_air_v_op_arg1(nth(1, as_)))), uc, cons(ins, acc))
        elif ((not (dn is None)) and
            al_equal(op, "l.add") and
            al_num_eq(xa_list_len(as_), 2) and
            al_eq(xa_air_v_op_tag(nth(0, as_)), sym("var")) and
            al_eq(xa_air_v_op_tag(nth(1, as_)), sym("var"))):
            v0 = xa_air_v_op_arg1(nth(0, as_))
            v1 = xa_air_v_op_arg1(nth(1, as_))
            h0 = sh_m.get(v0)
            h1 = sh_m.get(v1)
            hit = (h0 if ((not (h0 is None)) and al_equal(head(h0), v1)) else (h1 if ((not (h1 is None)) and al_equal(head(h1), v0)) else None))
            if (hit is None):
                return xa_be_wasm_fold_mul2k1_insts(insts, al_wrap((i + 1)), n, sh_m, uc, cons(ins, acc))
            else:
                ni = xa_air_mk_inst(
                    ds,
                    "l.mul",
                    [[sym("var"), head(hit)], [sym("imm-i"), al_wrap((al_wrap((1 << (tail(hit) & 63))) + 1))]],
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
                return xa_be_wasm_fold_mul2k1_insts(insts, al_wrap((i + 1)), n, sh_m, uc, cons(ni, acc))
        else:
            return xa_be_wasm_fold_mul2k1_insts(insts, al_wrap((i + 1)), n, sh_m, uc, cons(ins, acc))

# local
def xa_be_wasm_fold_mul2k1_fn(fn):
    blks = xa_air_fn_blocks(fn)
    if (not al_num_eq(al_len(blks), 1)):
        return fn
    else:
        blk = blks[0]
        insts = xa_air_blk_insts(blk)
        n = al_len(insts)
        uc = tail(xa_be_leaf_ut_scan_insts(insts, 0, n, {}, {}))
        ni = xa_air_list_to_vec(xa_be_wasm_fold_mul2k1_insts(insts, 0, n, {}, uc, None))
        nblk = xa_air_mk_blk(
            0,
            xa_air_blk_name(blk),
            xa_air_blk_params(blk),
            ni,
            xa_air_blk_term(blk),
            xa_air_blk_attrs(blk)
        )
        nblks = xa_air_list_to_vec([nblk])
        return xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(fn, nblks))

# True when every operand in `as` is a pure scalar (`var`, `imm-i`, `type`, or `blk-ref`) with zero data/global refs.
# local
def xa_be_wasm_pure_args_p(as_):
    if (as_ is None):
        return True
    elif al_truthy((
        lambda tg:
            (
                al_eq(tg, sym("var")) or
                (al_eq(tg, sym("imm-i")) or (al_eq(tg, sym("type")) or al_eq(tg, sym("blk-ref"))))
            )
    )(xa_air_v_op_tag(head(as_)))):
        return xa_be_wasm_pure_args_p(tail(as_))
    else:
        return None

# True when AIR-L op `op` is a pure total scalar ALU/compare/select/copy op reading zero memory, globals, or runtime state.
# local
def xa_be_wasm_pure_op_p(op):
    return (
        al_equal(op, "l.add") or
        (
            al_equal(op, "l.sub") or
            (
                al_equal(op, "l.mul") or
                (
                    al_equal(op, "l.and") or
                    (
                        al_equal(op, "l.or") or
                        (
                            al_equal(op, "l.xor") or
                            (
                                al_equal(op, "l.shl") or
                                (
                                    al_equal(op, "l.shr") or
                                    (
                                        al_equal(op, "l.sar") or
                                        (
                                            al_equal(op, "l.neg") or
                                            (
                                                al_equal(op, "l.not") or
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
                                                                                            al_equal(op, "l.select") or
                                                                                            (
                                                                                                al_equal(op, "l.zext") or
                                                                                                (
                                                                                                    al_equal(op, "l.sext") or
                                                                                                    (
                                                                                                        al_equal(op, "l.trunc") or
                                                                                                        (
                                                                                                            al_equal(op, "l.copy") or
                                                                                                            (al_equal(op, "l.val.bits") or (al_equal(op, "l.fix.word") or al_equal(op, "h.refine")))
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

# local
def xa_be_wasm_blk_rt_free_p(insts, i, n):
    if (i >= n):
        return True
    else:
        ins = al_vec_ref(insts, i)
        if (al_truthy(xa_be_wasm_pure_op_p(str(xa_air_inst_op(ins)))) and
            al_truthy(xa_be_wasm_pure_args_p(xa_air_inst_args(ins)))):
            return xa_be_wasm_blk_rt_free_p(insts, al_wrap((i + 1)), n)
        else:
            return None

# True when every block in `fn` is a pure total scalar function reading zero memory/globals/rt_val_t/calls (safe pre-init).
# local
def xa_be_wasm_fn_rt_free_p(blks, b, nb):
    if (b >= nb):
        return True
    else:
        blk = al_vec_ref(blks, b)
        insts = xa_air_blk_insts(blk)
        tm = xa_air_blk_term(blk)
        top = ("" if (tm is None) else str(xa_air_term_op(tm)))
        if (al_truthy(xa_be_wasm_blk_rt_free_p(insts, 0, al_len(insts))) and
            (al_equal(top, "ret") or
                al_equal(top, "jump") or
                al_equal(top, "br") or
                al_equal(top, "switch")) and
            al_truthy(xa_be_wasm_pure_args_p(xa_air_term_args(tm)))):
            return xa_be_wasm_fn_rt_free_p(blks, al_wrap((b + 1)), nb)
        else:
            return None

# Build pure-scalar leaf clones for qualifying `export-c` entries; returns `(cons extra-fns wleaf-map)`.
# local
def xa_be_wasm_collect_leaf_clones(exps, ufns, extra, wlm):
    if (exps is None):
        return cons(reverse(extra), wlm)
    else:
        d = head(exps)
        csym = xa_ffi_exp_c_sym(d)
        afn_nm = str(xa_ffi_exp_alien_fn(d))
        ps = xa_ffi_exp_params(d)
        ret_ty = str(xa_ffi_exp_ret(d))
        fn = (
            xa_be_wasm_find_fn(afn_nm, ufns)
            if ((al_equal(ret_ty, "i64") or al_equal(ret_ty, "int")) and
                al_truthy(xa_be_wasm_leaf_ps_ok_p(ps)))
            else None
        )
        if (fn is None):
            return xa_be_wasm_collect_leaf_clones(tail(exps), ufns, extra, wlm)
        else:
            ut = xa_be_leaf_untag_air(fn, ps, ret_ty)
            if (not (ut is None)):
                nnz = xa_be_leaf_untag_nnz_air(ut)
                ut0 = (ut if (nnz is None) else nnz)
                ut1 = xa_be_wasm_fold_mul2k1_fn(ut0)
                cnm = ("xa__wlu_" + csym)
                cfn = xa_be_wasm_dtree_to_switch_fn(xa_air_mk_fn(
                    cnm,
                    xa_air_fn_params(ut1),
                    xa_air_fn_rets(ut1),
                    xa_air_fn_effects(ut1),
                    xa_air_fn_caps(ut1),
                    xa_air_fn_blocks(ut1),
                    xa_air_fn_valtbl(ut1),
                    xa_air_fn_valord(ut1),
                    xa_air_fn_blkidx(ut1),
                    ["loop-opt"]
                ))
                cblks = xa_air_fn_blocks(cfn)
                one_blk_p = al_bool(al_num_eq(al_len(cblks), 1))
                return xa_be_wasm_collect_leaf_clones(tail(exps), ufns, cons(cfn, extra), map_put(wlm, csym, [sym("untagged"), cnm, al_bool((not (nnz is None))), one_blk_p, True]))
            else:
                tl = xa_be_wasm_peel_tagged_leaf(fn, ("xa__wlt_" + csym), ps, ret_ty)
                if (not (tl is None)):
                    cfn = xa_be_wasm_dtree_to_switch_fn(tl)
                    cblks = xa_air_fn_blocks(cfn)
                    rtf_p = xa_be_wasm_fn_rt_free_p(cblks, 0, al_len(cblks))
                    return xa_be_wasm_collect_leaf_clones(tail(exps), ufns, cons(cfn, extra), map_put(wlm, csym, [sym("tagged"), ("xa__wlt_" + csym), None, None, rtf_p]))
                else:
                    return xa_be_wasm_collect_leaf_clones(tail(exps), ufns, extra, wlm)

# Prepare Wasm32 user module before `spec-f64-mod`: attach pure-leaf export clones + convert decision trees to `switch`.
# Returns `(cons lmod-out wleaf-map)`.
def xa_be_wasm_prep_leaf_mod(lmod, exps, td):
    ufns = xa_air_mod_funcs(lmod)
    wo = (None if (td is None) else nth(8, td))
    cl = (
        xa_be_wasm_collect_leaf_clones(exps, ufns, None, {})
        if (pairp(exps) and (not (wo is None)) and (not (wo.get("no-eh") is None)))
        else cons(None, {})
    )
    ufns2 = xa_append_fast(xa_be_wasm_dtree_fns(ufns, None), head(cl))
    return cons(
        xa_air_mk_mod(xa_air_mod_name(lmod), xa_air_mod_data(lmod), ufns2, xa_air_mod_attrs(lmod)),
        tail(cl)
    )

# Count `i64`/`int` params in `ps` (used to decide whether to share `1<<60` in one cold local).
# local
def xa_be_wasm_leaf_cnt_i64(ps, n):
    if (ps is None):
        return n
    else:
        s = str(tail(head(ps)))
        return xa_be_wasm_leaf_cnt_i64(tail(ps), (al_wrap((n + 1)) if (al_equal(s, "i64") or al_equal(s, "int")) else n))

# Emit fast non-negative 60-bit filter `i32.wrap_i64((a0 | a1 | ...) >>> 60)` across `i64`/`int`/`u64` params.
# local
def xa_be_wasm_leaf_nn_or(ps, i, seen, acc):
    if (ps is None):
        if al_truthy(seen):
            return cons(True, xa_be_wasm_asm(acc, i64(60), op(136), op(167)))
        else:
            return cons(None, acc)
    else:
        s = str(tail(head(ps)))
        if (al_equal(s, "i64") or al_equal(s, "int") or al_equal(s, "u64")):
            a1 = xa_obj_wasm_local_get(i, acc)
            return xa_be_wasm_leaf_nn_or(tail(ps), al_wrap((i + 1)), True, (cons(132, a1) if al_truthy(seen) else a1))
        else:
            return xa_be_wasm_leaf_nn_or(tail(ps), al_wrap((i + 1)), seen, acc)

# Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params using `kloc` (`>= 0`) or inline `1<<60`;
# uses direct `i32.wrap_i64` (`op 167`) after `i64.shr_u 61` (zero `i64.eqz; i32.eqz` double negation).
# local
def xa_be_wasm_leaf_i64_or_k(ps, i, seen, kloc, acc):
    if (ps is None):
        if al_truthy(seen):
            return cons(True, xa_be_wasm_asm(acc, i64(61), op(136), op(167)))
        else:
            return cons(None, acc)
    else:
        s = str(tail(head(ps)))
        if (al_equal(s, "i64") or al_equal(s, "int")):
            a1 = (
                xa_be_wasm_asm(acc, lget(i), lget(kloc), op(124))
                if (kloc >= 0)
                else xa_be_wasm_asm(acc, lget(i), i64(1152921504606846976), op(124))
            )
            return xa_be_wasm_leaf_i64_or_k(tail(ps), al_wrap((i + 1)), True, kloc, (cons(132, a1) if al_truthy(seen) else a1))
        else:
            return xa_be_wasm_leaf_i64_or_k(tail(ps), al_wrap((i + 1)), seen, kloc, acc)

# Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params onto `acc`; returns `(cons has-chk acc)`.
# local
def xa_be_wasm_leaf_i64_or(ps, i, seen, acc):
    return xa_be_wasm_leaf_i64_or_k(ps, i, seen, -1, acc)

# local
def xa_be_wasm_leaf_u64_or(ps, i, has_i32, acc):
    if (ps is None):
        return cons(has_i32, acc)
    elif al_equal(str(tail(head(ps))), "u64"):
        a1 = xa_be_wasm_asm(acc, lget(i), i64(60), op(136), op(167))
        return xa_be_wasm_leaf_u64_or(tail(ps), al_wrap((i + 1)), True, (cons(114, a1) if al_truthy(has_i32) else a1))
    else:
        return xa_be_wasm_leaf_u64_or(tail(ps), al_wrap((i + 1)), has_i32, acc)

# local
def xa_be_wasm_leaf_ovf_i32_k(ps, kloc, acc):
    a0 = (xa_be_wasm_asm(acc, i64(1152921504606846976), lset(kloc)) if (kloc >= 0) else acc)
    r1 = xa_be_wasm_leaf_i64_or_k(ps, 0, None, kloc, a0)
    return xa_be_wasm_leaf_u64_or(ps, 0, head(r1), tail(r1))

# local
def xa_be_wasm_leaf_ovf_i32(ps, acc):
    return xa_be_wasm_leaf_ovf_i32_k(ps, -1, acc)

# Push leaf-export args onto Wasm stack (`untagged`: raw `local.get`; `tagged`: `shl 3` directly, zero range re-check).
# local
def xa_be_wasm_leaf_push_args(ps, i, untag_p, acc):
    if (ps is None):
        return acc
    else:
        s = str(tail(head(ps)))
        if al_truthy(untag_p):
            return xa_be_wasm_leaf_push_args(tail(ps), al_wrap((i + 1)), True, xa_obj_wasm_local_get(i, acc))
        elif al_equal(s, "i32"):
            return xa_be_wasm_leaf_push_args(tail(ps), al_wrap((i + 1)), None, xa_be_wasm_asm(acc, lget(i), op(172), i64(3), op(134)))
        elif al_equal(s, "u32"):
            return xa_be_wasm_leaf_push_args(tail(ps), al_wrap((i + 1)), None, xa_be_wasm_asm(acc, lget(i), op(173), i64(3), op(134)))
        else:
            return xa_be_wasm_leaf_push_args(tail(ps), al_wrap((i + 1)), None, xa_be_wasm_asm(acc, lget(i), i64(3), op(134)))

# Index compiled `xa__wlu_*` untagged leaf function records by name for zero-call export-c inlining.
def xa_be_wasm_index_wleaf_recs(recs, m):
    if (recs is None):
        return m
    else:
        r = head(recs)
        nm = head(r)
        return xa_be_wasm_index_wleaf_recs(tail(recs), (
            map_put(m, nm, r)
            if (stringp(nm) and (al_len(nm) >= 8) and al_truthy(string_eq_at(nm, 0, "xa__wlu_")))
            else m
        ))

# Emit fast non-negative 60-bit + `$g_leaf_err` filter `((g_leaf_err | a0 | ...) >>> 60) != 0` as a fused branch predicate.
# local
def xa_be_wasm_leaf_nn_g64(ps, i, acc):
    if (ps is None):
        return xa_be_wasm_asm(acc, i64(60), op(136), i64(0), op(82))
    else:
        s = str(tail(head(ps)))
        if (al_equal(s, "i64") or al_equal(s, "int") or al_equal(s, "u64")):
            return xa_be_wasm_leaf_nn_g64(tail(ps), al_wrap((i + 1)), cons(132, xa_obj_wasm_local_get(i, acc)))
        else:
            return xa_be_wasm_leaf_nn_g64(tail(ps), al_wrap((i + 1)), acc)

# Emit the shared cold guard body (exact 61-bit range check, error clear, optional `nnz` return 0).
# Safe without a `g_leaf_err == (1<<60)|4` check because callers have `has-init=nil` (init cannot trap).
# local
def xa_be_wasm_leaf_zero_cold(ps, has_64, kloc, nnz_p, acc):
    c1 = (
        (
            lambda ov:
                xa_be_wasm_asm(
                    tail(ov),
                    if_(64),
                    i64(1152921504606846977),
                    gset(xa_be_wasm_g_leaf_err()),
                    unreach(),
                    end()
                )
        )(xa_be_wasm_leaf_ovf_i32_k(ps, kloc, acc))
        if al_truthy(has_64)
        else acc
    )
    c2 = xa_be_wasm_asm(c1, i64(0), gset(xa_be_wasm_g_leaf_err()))
    if (al_truthy(nnz_p) and al_truthy(has_64)):
        nn2 = xa_be_wasm_leaf_nn_or(ps, 0, None, c2)
        return xa_be_wasm_asm(tail(nn2), if_(64), i64(0), ret(), end())
    else:
        return c2

# Zero-call-guard, zero-memory Wasm32 export-c wrapper for pure-scalar leaves (`has-init=nil`).
# Emits ZERO guard `call`s and ZERO memory ops so V8 TurboFan drops `sub rsp`, stack-limit checks, hot spills, and `memory_base` loads.
# local
def xa_be_wasm_gen_export_leaf_zero(csym, pvts, rvt, ps, c_locs, body_rev, nnz_p, inl_p, untag_p, cinfo):
    ni64 = xa_be_wasm_leaf_cnt_i64(ps, 0)
    use_kloc = al_bool((ni64 >= 2))
    kloc = (al_wrap((xa_list_len(pvts) + xa_list_len(c_locs))) if al_truthy(use_kloc) else -1)
    st0 = xa_obj_wasm_global_get(xa_be_wasm_g_leaf_err(), None)
    has_64 = (True if (ni64 > 0) else head(xa_be_wasm_leaf_u64_or(ps, 0, None, None)))
    a0 = (
        xa_be_wasm_leaf_nn_g64(ps, 0, st0)
        if al_truthy(has_64)
        else xa_be_wasm_asm(st0, i64(0), op(82))
    )
    cold_end = xa_obj_wasm_end(xa_be_wasm_leaf_zero_cold(ps, has_64, kloc, nnz_p, xa_obj_wasm_if(64, a0)))
    code_rev = (
        xa_append_fast(body_rev, cold_end)
        if al_truthy(inl_p)
        else (
            lambda call0:
                (call0 if al_truthy(untag_p) else xa_be_wasm_asm(call0, i64(3), op(135)))
        )(xa_obj_wasm_call(nth(0, cinfo), xa_be_wasm_leaf_push_args(ps, 0, untag_p, cold_end)))
    )
    locs_out = (xa_append_fast(c_locs, [126]) if al_truthy(use_kloc) else c_locs)
    return [csym, pvts, (None if (rvt is None) else [rvt]), locs_out, code_rev]

# Ultra-fast zero-frame Wasm32 export-c wrapper for proven pure-scalar leaves (`--wasm-no-eh`, `uses-heap=nil`, `has-big=nil`).
# Uses the zero-call-guard path when `has-init=nil`, else outlines cold init/reset/ovf into `rt_wasm_leaf_cold`.
# local
def xa_be_wasm_gen_export_leaf(csym, pvts, rvt, ps, wle, ret, mc):
    untag_p = al_eq(head(wle), sym("untagged"))
    cnm = nth(1, wle)
    nnz_p = nth(2, wle)
    rtf_p = nth(4, wle)
    cinfo = xa_be_wasm_fn_info(cnm, mc)
    wlr = mc.get("wleaf-recs")
    crec = (wlr.get(cnm) if (al_truthy(untag_p) and (not (wlr is None))) else None)
    inl_p = (
        al_bool((not (crec is None))) and
        (al_equal(nth(1, crec), pvts) and al_equal(nth(2, crec), (None if (rvt is None) else [rvt])))
    )
    c_locs = (nth(3, crec) if al_truthy(inl_p) else None)
    if (al_truthy(rtf_p) and (not al_truthy(mc.get("has-init")))):
        return xa_be_wasm_gen_export_leaf_zero(csym, pvts, rvt, ps, c_locs, (nth(4, crec) if al_truthy(inl_p) else None), nnz_p, inl_p, untag_p, cinfo)
    else:
        ovloc = al_wrap((xa_list_len(pvts) + xa_list_len(c_locs)))
        st0 = xa_be_wasm_asm(
            None,
            gget(xa_be_wasm_g_inited()),
            i32(2),
            op(115),
            gget(xa_be_wasm_g_act()),
            op(114),
            gget(xa_be_wasm_g_leaf_err()),
            i64(0),
            op(82),
            op(114)
        )
        ov = xa_be_wasm_leaf_ovf_i32(ps, st0)
        has_ov = head(ov)
        a0a = (xa_be_wasm_asm(tail(ov), ltee(ovloc), op(114)) if al_truthy(has_ov) else tail(ov))
        a0 = (
            cons(114, tail(xa_be_wasm_leaf_nn_or(ps, 0, None, a0a)))
            if (al_truthy(nnz_p) and al_truthy(has_ov))
            else a0a
        )
        cold0a = (
            lambda c_if:
                (xa_obj_wasm_local_get(ovloc, c_if) if al_truthy(has_ov) else xa_obj_wasm_i32_const(0, c_if))
        )(xa_obj_wasm_if(64, a0))
        cold0 = xa_be_wasm_asm(cold0a, call_fn("rt_wasm_leaf_cold", mc))
        cold1 = (
            xa_be_wasm_asm(tail(xa_be_wasm_leaf_nn_or(ps, 0, None, cold0)), if_(64), i64(0), ret(), end())
            if (al_truthy(nnz_p) and al_truthy(has_ov))
            else cold0
        )
        cold2 = xa_obj_wasm_end(cold1)
        a2 = (
            xa_append_fast(nth(4, crec), cold2)
            if al_truthy(inl_p)
            else (
                lambda call0:
                    (call0 if al_truthy(untag_p) else xa_be_wasm_asm(call0, i64(3), op(135)))
            )(xa_obj_wasm_call(nth(0, cinfo), xa_be_wasm_leaf_push_args(ps, 0, untag_p, cold2)))
        )
        locs_out = (xa_append_fast(c_locs, [127]) if al_truthy(has_ov) else c_locs)
        return [csym, pvts, (None if (rvt is None) else [rvt]), locs_out, a2]

# Drop unreferenced large static buffers (`rt_wasm_crc32c_tab` 4 KiB, `rt_wasm_tail_argv` 8 KiB, `rt_wasm_msg_i64ovf`) from `owndata`.
# local
def xa_be_wasm_shake_own_data(xs, ref_final, has_thunks, acc):
    if (xs is None):
        return reverse(acc)
    else:
        x = head(xs)
        if (pairp(x) and
            al_num_eq(head(x), 0) and
            al_equal(nth(1, x), "rt_wasm_crc32c_tab") and
            (not ("rt_wasm_crc32c_tab" in ref_final)) and
            pairp(tail(xs))):
            return xa_be_wasm_shake_own_data(tail(tail(xs)), ref_final, has_thunks, acc)
        elif (pairp(x) and
            al_num_eq(head(x), 0) and
            al_equal(nth(1, x), "rt_wasm_tail_argv") and
            (not al_truthy(has_thunks)) and
            (not ("rt_wasm_tail_argv" in ref_final)) and
            pairp(tail(xs))):
            return xa_be_wasm_shake_own_data(tail(tail(xs)), ref_final, has_thunks, acc)
        elif (pairp(x) and
            al_num_eq(head(x), 0) and
            al_equal(nth(1, x), "rt_wasm_msg_i64ovf") and
            (not ("rt_wasm_msg_i64ovf" in ref_final)) and
            pairp(tail(xs)) and
            pairp(tail(tail(xs)))):
            return xa_be_wasm_shake_own_data(tail(tail(tail(xs))), ref_final, has_thunks, acc)
        else:
            return xa_be_wasm_shake_own_data(tail(xs), ref_final, has_thunks, cons(x, acc))

# Initialize the host FFI free-list extent header (omitted in 1-page zero-pointer-FFI MCU mode).
def xa_be_wasm_init_ffi_arena(mc, acc):
    if al_truthy(mc.get("mcu-nogc")):
        return acc
    else:
        return xa_be_wasm_asm(
            acc,
            xa_be_wasm_addr32("rt_wasm_ffi_extent", 0),
            xa_be_wasm_addr64("rt_wasm_ffi_base", 0),
            mem(55, 3, 0),
            xa_be_wasm_addr32("rt_wasm_ffi_base", 0),
            xa_be_wasm_addr64("rt_wasm_ffi_limit", 0),
            mem(55, 3, 8),
            xa_be_wasm_addr32("rt_wasm_ffi_free_head", 0),
            xa_be_wasm_addr64("rt_wasm_ffi_base", 16),
            mem(55, 3, 0),
            xa_be_wasm_addr32("rt_wasm_ffi_base", 16),
            i64((xa_be_wasm_ffi_size(mc) - 16)),
            mem(55, 3, 8)
        )

# Save activation state into six i64 locals from sv (skips high-TC arena/ffi/cstr reads in MCU zero-GC mode).
def xa_be_wasm_save_state(sv, mc, acc):
    if al_truthy(mc.get("mcu-nogc")):
        return xa_be_wasm_asm(
            acc,
            gget(xa_be_wasm_g_ssp()),
            lset(sv),
            gget(xa_be_wasm_g_fp()),
            lset(al_wrap((sv + 1))),
            i64(0),
            lset(al_wrap((sv + 2))),
            i64(0),
            lset(al_wrap((sv + 3))),
            i64(0),
            lset(al_wrap((sv + 4))),
            gget(xa_be_wasm_g_imp_rec()),
            lset(al_wrap((sv + 5)))
        )
    else:
        return xa_be_wasm_asm(
            acc,
            gget(xa_be_wasm_g_ssp()),
            lset(sv),
            gget(xa_be_wasm_g_fp()),
            lset(al_wrap((sv + 1))),
            i32(xa_be_wasm_tc_arena_depth()),
            mem(41, 3, 0),
            lset(al_wrap((sv + 2))),
            i32(xa_be_wasm_tc_ffi_top()),
            mem(41, 3, 0),
            lset(al_wrap((sv + 3))),
            i32(xa_be_wasm_tc_cstr_top()),
            mem(41, 3, 0),
            lset(al_wrap((sv + 4))),
            gget(xa_be_wasm_g_imp_rec()),
            lset(al_wrap((sv + 5)))
        )

# True when a Wasm module satisfies all MCU 1-page zero-heap / zero-FFI-arena constraints.
# local
def xa_be_wasm_mcu_ok_p(rt_built, caps, rfns, own_fns):
    return (
        (
            (
                (
                    (
                        xa_be_wasm_fns_no_high_tc_p(xa_append_fast(rfns, own_fns))
                        if (caps.get("uses-ffi-cleanup") is None)
                        else None
                    )
                    if (caps.get("uses-arena") is None)
                    else None
                )
                if (caps.get("uses-syms") is None)
                else None
            )
            if (caps.get("uses-heap") is None)
            else None
        )
        if al_truthy(nth(7, rt_built))
        else None
    )

# Build and verify the Wasm runtime, falling back cleanly to full non-MCU runtime if late MCU verification rejects.
def xa_be_wasm_build_rt_checked(td, lmod2, cmod, data_map, bclo_flbls, bclo_refs0, exps, exts, caps0, lib_p):
    r0 = xa_be_wasm_build_rt_mode(
        td,
        lmod2,
        cmod,
        data_map,
        bclo_flbls,
        bclo_refs0,
        exps,
        exts,
        caps0,
        lib_p,
        True
    )
    ok0 = xa_be_wasm_mcu_ok_p(r0, nth(5, r0), nth(0, r0), nth(1, r0))
    if (al_truthy(nth(7, r0)) and (not al_truthy(ok0))):
        return cons(
            xa_be_wasm_build_rt_mode(
                td,
                lmod2,
                cmod,
                data_map,
                bclo_flbls,
                bclo_refs0,
                exps,
                exts,
                caps0,
                lib_p,
                None
            ),
            None
        )
    else:
        return cons(r0, ok0)

# Return the inter-procedural no-memory-growth set from `mc`, defaulting to empty (conservative) in unit fixtures.
def xa_be_wasm_mc_nogrow(mc):
    g = mc.get("nogrow")
    if (g is None):
        return {}
    else:
        return g

# True for synthetic/external Wasm runtime helpers guaranteed neither to grow linear memory nor to resync `$memlim*`.
# local
def xa_be_wasm_rt_nogrow_p(nm):
    return (
        al_equal(nm, "rt_wasm_host_write") or
        (
            al_equal(nm, "rt_wasm_host_read") or
            (
                al_equal(nm, "rt_wasm_host_exit") or
                (
                    al_equal(nm, "rt_wasm_clock_ns") or
                    (
                        al_equal(nm, "rt_wasm_wall_ns") or
                        (
                            al_equal(nm, "rt_wasm_oob_trap") or
                            (
                                al_equal(nm, "rt_wasm_stack_trap") or
                                (
                                    al_equal(nm, "rt_w1d_vec_writable") or
                                    (al_equal(nm, "rt_w1d_in_nursery") or al_equal(nm, "rt_w1d_hash_seed"))
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Classify one direct call/tailcall for `xa-be-wasm-nogrow-set`, scanning known runtime bodies instead of trusting `nogc`.
# local
def xa_be_wasm_grow_call(nm, rt_p, known, gr, cs):
    if (not stringp(nm)):
        return cons(True, cs)
    elif (not (known.get(nm) is None)):
        return cons(gr, cons(nm, cs))
    elif (al_truthy(rt_p) and al_truthy(xa_be_wasm_rt_nogrow_p(nm))):
        return cons(gr, cs)
    else:
        return cons(True, cs)

# Scan instructions `i..n-1` of a block for `xa-be-wasm-nogrow-set` (flagging `l.sys`, `l.store.wb`, `call.ext.raw`, GC).
# local
def xa_be_wasm_grow_scan_insts(insts, i, n, known, gr, cs):
    if (i >= n):
        return cons(gr, cs)
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        r = (xa_be_wasm_grow_call(xa_air_v_callee_name(xa_air_inst_args(ins)), al_equal(op, "call.rt"), known, gr, cs) if (al_equal(op, "call") or al_equal(op, "call.u") or al_equal(op, "call.rt")) else (cons(True, cs) if (al_equal(op, "l.sys") or
            al_equal(op, "l.store.wb") or
            al_equal(op, "call.ext.raw") or
            al_truthy(xa_be_wasm_safepoint_p(ins, {}))) else cons(gr, cs)))
        return xa_be_wasm_grow_scan_insts(insts, al_wrap((i + 1)), n, known, head(r), tail(r))

# Classify a terminator for `xa-be-wasm-nogrow-set`.
# local
def xa_be_wasm_grow_scan_term(tm, known, gr, cs):
    op = ("" if (tm is None) else str(xa_air_term_op(tm)))
    if (al_equal(op, "tailcall") or al_equal(op, "tailcall.u") or al_equal(op, "tailcall.rt")):
        r = xa_be_wasm_grow_call(xa_air_v_callee_name(xa_air_term_args(tm)), al_equal(op, "tailcall.rt"), known, gr, cs)
        return cons(
            al_or(head(r), lambda: al_bool((not (xa_be_wasm_retguard(xa_air_term_attrs(tm)) is None)))),
            tail(r)
        )
    elif (al_equal(op, "jump") or
        al_equal(op, "br") or
        al_equal(op, "br.cond") or
        al_equal(op, "switch") or
        al_equal(op, "trap") or
        al_equal(op, "unreachable")):
        return cons(gr, cs)
    elif (al_equal(op, "ret") or al_equal(op, "ret.u")):
        return cons(
            (gr if al_truthy(gr) else al_bool((not (xa_be_wasm_retguard(xa_air_term_attrs(tm)) is None)))),
            cs
        )
    else:
        return cons(True, cs)

# Scan blocks `i..n-1` of one AIR function for `xa-be-wasm-nogrow-set`.
# local
def xa_be_wasm_grow_scan_blks(blks, i, n, known, gr, cs):
    if (i >= n):
        return cons(gr, cs)
    else:
        b = xa_air_v_blk_at(blks, i)
        insts = xa_air_blk_insts(b)
        r = xa_be_wasm_grow_scan_insts(insts, 0, xa_air_v_ninsts(insts), known, gr, cs)
        tr = xa_be_wasm_grow_scan_term(xa_air_blk_term(b), known, head(r), tail(r))
        return xa_be_wasm_grow_scan_blks(blks, al_wrap((i + 1)), n, known, head(tr), tail(tr))

# Scan every function for `xa-be-wasm-nogrow-set`, returning `(seed-grow-names . callee->callers)`.
# local
def xa_be_wasm_grow_summaries(fns, known, seeds, rev):
    if (fns is None):
        return cons(seeds, rev)
    else:
        f = head(fns)
        nm = xa_air_fn_name(f)
        blks = xa_air_fn_blocks(f)
        r = xa_be_wasm_grow_scan_blks(blks, 0, xa_air_v_nblks(blks), known, None, None)
        return xa_be_wasm_grow_summaries(tail(fns), known, (cons(nm, seeds) if al_truthy(head(r)) else seeds), xa_be_wasm_gc_add_callers(tail(r), nm, rev))

# Inter-procedural no-memory-growth set (strict subset of `nogc`): excludes functions that can grow linear memory
# (via GC, `l.sys`, `l.store.wb`/`rt_rem_slot`, `call.ext.raw`, or `rt_wasm_memory_grow`) so `$tlim8` and loop hoists stay sound.
def xa_be_wasm_nogrow_set(fns):
    known = xa_be_wasm_fn_name_set(fns, {})
    sm = xa_be_wasm_grow_summaries(fns, known, None, {})
    return xa_be_wasm_gc_complement(fns, xa_be_wasm_gc_close(head(sm), tail(sm), {}), {})

