# [Alien pure view (python) | 141 fns, 0 structs | 5 effectful]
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
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# List of strings used across compiler-driver symbol, export, and path tables.
type XaCompStrList = list[str]

# Pair of strings used for compiler-driver name/label mappings.
type XaCompStrPair = tuple[str, str]

# Map from string labels or symbols to 64-bit offsets or indices.
type XaCompU64Map = dict[str, int]

# Generic association list mapping keys of type `k` to values of type `v`.
type XaCompAlist[K, V] = list[tuple[K, V]]

# String-keyed association list alias for compiler-driver tables.
type XaCompStrAlist[V] = list[tuple[str, V]]

# Fixnum-keyed association list alias for compiler-driver tables.
type XaCompFxAlist[V] = list[tuple[int, V]]

# Checked unary predicate function type used by compiler-driver filters.
type XaCompPred[A] = Callable[[A], bool]

# Escape a string for embedding in a JSON literal (delegating to `xa-std-jx-loop`).
def xa_json_esc_str(s):
    return xa_std_jx_loop(s, 0, al_len(s), None)

# Generate synthetic `__xa_tr_pN` parameter names so `--trace` instrumentation never collides with user parameter names.
def xa_trace_fresh_params(params, idx, acc):
    if (params is None):
        return reverse(acc)
    else:
        return xa_trace_fresh_params(tail(params), (idx + 1), cons(string_to_symbol(("__xa_tr_p" + str(idx))), acc))

# Build `((orig-param __xa_tr_pN) ...)` `let` bindings restoring user parameter names inside a traced wrapper body.
def xa_trace_param_bnds(params, tparams, acc):
    if (params is None):
        return reverse(acc)
    else:
        return xa_trace_param_bnds(tail(params), tail(tparams), cons([head(params), head(tparams)], acc))

# Reuse AIR's return-arity analysis on the uninstrumented functions. A
# dynamic tail call reserves all result slots so its caller can still bind
# any of the values, including the nils supplied for unavailable slots.
def xa_trace_retcnt_defs(names, funs, declarations, acc):
    if (names is None):
        return acc
    else:
        name = head(names)
        fn = xa_sb_get_val(name, funs)
        body = nth(3, fn)
        extern_p = al_bool((body is None))
        params = xa_param_names_list(nth(2, fn), None)
        scalar_p = al_equal(xa_sb_get_val(name, declarations), 1)
        arity = (-1 if (al_truthy(extern_p) and (not al_truthy(scalar_p))) else 1)
        item = [
            name,
            None,
            arity,
            0,
            body,
            None,
            None,
            None,
            (extern_p if al_truthy(extern_p) else scalar_p),
            params
        ]
        return xa_trace_retcnt_defs(tail(names), funs, declarations, cons(item, acc))

# Run AIR's return-arity fixed-point analysis across the module so `--trace` wrappers preserve multi-value returns.
def xa_trace_retcounts(mod):
    funs = xa_cmod_xcmfuns(mod)
    declarations = xa_nth_safe(5, xa_cmod_cflags(mod))
    defs = xa_trace_retcnt_defs((None if (funs is None) else map_keys(funs)), funs, declarations, None)
    seed = xa_air_l_fnsigs_to_retmap_defs(defs, {})
    return xa_air_l_retcnt_fp_loop(defs, seed, al_wrap((xa_list_len(defs) + 2)))

# Test whether a compiler runtime flag consumes the following argv element as its value.
def xa_cli_val_flag_p(a):
    return xa_str_in(
        a,
        "--call",
        "--args",
        "--arg",
        "--int-arg",
        "--file-arg",
        "--file-arg2",
        "--aln-file-arg",
        "--aln-manifest",
        "--out",
        "--out-elf",
        "--out-elf-hex",
        "--out-elf-raw",
        "--jit-aln",
        "--gc-size",
        "--gc-thresh",
        "-s",
        "--bench",
        "--repl-init",
        "--repl-step",
        "--repl-reply",
        "--turn-sep",
        "--script-file"
    )

# Scan an argv tail (excluding `argv[0]`) before `--` for `--no-typecheck`, skipping values of value-taking flags.
def xa_cli_no_typecheck_loop(argv):
    if (pairp(argv) is None):
        return None
    else:
        a = head(argv)
        if al_equal(a, "--"):
            return None
        elif al_equal(a, "--no-typecheck"):
            return True
        elif al_truthy(xa_cli_val_flag_p(a)):
            rest = tail(argv)
            if pairp(rest):
                return xa_cli_no_typecheck_loop(tail(rest))
            else:
                return None
        else:
            return xa_cli_no_typecheck_loop(tail(argv))

# Check the live compiler process argv (skipping `argv[0]`) for `--no-typecheck` directly (safe inside sandbox compile mode 1).
# !caps: !io
def xa_cli_no_typecheck_direct_p():
    av = sys_argv()
    if pairp(av):
        return xa_cli_no_typecheck_loop(tail(av))
    else:
        return None

# Check the compiler process argv (skipping `argv[0]`) for `--no-typecheck`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
# !caps: (!io !try)
def xa_cli_no_typecheck_p():
    r = xa_try((lambda : sys_argv()))
    if (al_eq(r[0], sym("ok")) and pairp(r[1])):
        return xa_cli_no_typecheck_loop(tail(r[1]))
    else:
        return None

# Scan an argv tail (excluding `argv[0]`) before `--` for `--strict-types`, skipping values of value-taking flags.
def xa_cli_strict_types_loop(argv):
    if (pairp(argv) is None):
        return None
    else:
        a = head(argv)
        if al_equal(a, "--"):
            return None
        elif al_equal(a, "--strict-types"):
            return True
        elif al_truthy(xa_cli_val_flag_p(a)):
            rest = tail(argv)
            if pairp(rest):
                return xa_cli_strict_types_loop(tail(rest))
            else:
                return None
        else:
            return xa_cli_strict_types_loop(tail(argv))

# Check the live compiler process argv (skipping `argv[0]`) for `--strict-types` directly (safe inside sandbox compile mode 1).
# !caps: !io
def xa_cli_strict_types_direct_p():
    av = sys_argv()
    if pairp(av):
        return xa_cli_strict_types_loop(tail(av))
    else:
        return None

# Check the compiler process argv (skipping `argv[0]`) for `--strict-types`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
# !caps: (!io !try)
def xa_cli_strict_types_p():
    r = xa_try((lambda : sys_argv()))
    if (al_eq(r[0], sym("ok")) and pairp(r[1])):
        return xa_cli_strict_types_loop(tail(r[1]))
    else:
        return None

# Return `cflags` with slot 6 (`no-tc`) and slot 8 (`strict-tc`) set, preserving slots 0..5, slot 7 (`pend`), slot 9 (`mt-opts`), slot 10 (`acr-preempt`), and slot 11.
def xa_cflags_with_tc(cflags, no_tc, strict_tc):
    pend = xa_nth_safe(7, cflags)
    mt = xa_nth_safe(9, cflags)
    acr = xa_nth_safe(10, cflags)
    if ((no_tc is None) and (strict_tc is None)):
        return cflags
    else:
        return xa_cflags_keep11(xa_cflags_tc_core(cflags, no_tc, strict_tc, pend, mt, acr), cflags)

# Slots 0..10 of `cflags` with `no-tc`/`strict-tc` applied (xa-cflags-with-tc re-attaches slot 11 afterwards).
def xa_cflags_tc_core(cflags, no_tc, strict_tc, pend, mt, acr):
    if (not (acr is None)):
        return [
            xa_nth_safe(0, cflags),
            xa_nth_safe(1, cflags),
            xa_nth_safe(2, cflags),
            xa_nth_safe(3, cflags),
            xa_nth_safe(4, cflags),
            xa_nth_safe(5, cflags),
            al_bool((not (no_tc is None))),
            pend,
            al_bool((not (strict_tc is None))),
            mt,
            acr
        ]
    elif (not (mt is None)):
        return [
            xa_nth_safe(0, cflags),
            xa_nth_safe(1, cflags),
            xa_nth_safe(2, cflags),
            xa_nth_safe(3, cflags),
            xa_nth_safe(4, cflags),
            xa_nth_safe(5, cflags),
            al_bool((not (no_tc is None))),
            pend,
            al_bool((not (strict_tc is None))),
            mt
        ]
    elif (strict_tc is None):
        if (pend is None):
            return [
                xa_nth_safe(0, cflags),
                xa_nth_safe(1, cflags),
                xa_nth_safe(2, cflags),
                xa_nth_safe(3, cflags),
                xa_nth_safe(4, cflags),
                xa_nth_safe(5, cflags),
                True
            ]
        else:
            return [
                xa_nth_safe(0, cflags),
                xa_nth_safe(1, cflags),
                xa_nth_safe(2, cflags),
                xa_nth_safe(3, cflags),
                xa_nth_safe(4, cflags),
                xa_nth_safe(5, cflags),
                True,
                pend
            ]
    else:
        return [
            xa_nth_safe(0, cflags),
            xa_nth_safe(1, cflags),
            xa_nth_safe(2, cflags),
            xa_nth_safe(3, cflags),
            xa_nth_safe(4, cflags),
            xa_nth_safe(5, cflags),
            al_bool((not (no_tc is None))),
            pend,
            True
        ]

# Re-attach slot 10 (`acr-preempt`) and slot 11 (`fp-contract=fast`) from `cf` onto `ncf`, keeping defaults byte-identical.
def xa_cflags_keep11(ncf, cf):
    a10 = xa_nth_safe(10, cf)
    ncf1 = (
        [
            xa_nth_safe(0, ncf),
            xa_nth_safe(1, ncf),
            xa_nth_safe(2, ncf),
            xa_nth_safe(3, ncf),
            xa_nth_safe(4, ncf),
            xa_nth_safe(5, ncf),
            xa_nth_safe(6, ncf),
            xa_nth_safe(7, ncf),
            xa_nth_safe(8, ncf),
            xa_nth_safe(9, ncf),
            a10
        ]
        if ((not (a10 is None)) and (xa_nth_safe(10, ncf) is None))
        else ncf
    )
    k = xa_nth_safe(11, cf)
    if (k is None):
        return ncf1
    else:
        return xa_xao_cflags_put11(ncf1, 0, k, None)

# Report whether static type checking is disabled on `mod` (`cflags` slot 6 = `no-tc`).
def xa_cmod_no_typecheck_p(mod):
    return al_bool((not (xa_nth_safe(6, xa_cmod_cflags(mod)) is None)))

# Report whether strict static type checking is enabled on `mod` (`cflags` slot 8 = `strict-tc`, unless `no-tc` is set).
def xa_cmod_strict_types_p(mod):
    cf = xa_cmod_cflags(mod)
    return (al_bool((xa_nth_safe(6, cf) is None)) and al_bool((not (xa_nth_safe(8, cf) is None))))

# Construct a frozen multi-target/object-mode options record stored in `cflags` slot 9.
def xa_mt_opts_mk(tgt_desc, out_obj_p, lib_mode_p, lib_prefix, minos, sdk_ver):
    return [tgt_desc, out_obj_p, lib_mode_p, lib_prefix, minos, sdk_ver]

# Return the optional multi-target options record from `mod` (`cflags` slot 9), or nil for stock static ELF64.
def xa_cmod_mt_opts(mod):
    return xa_nth_safe(9, xa_cmod_cflags(mod))

# Return the active target descriptor for `mod` (defaulting to x86-64-linux when unset).
def xa_cmod_target_desc(mod):
    mo = xa_cmod_mt_opts(mod)
    if (pairp(mo) and (not (nth(0, mo) is None))):
        return nth(0, mo)
    else:
        return xa_tgt_lookup("x86-64-linux")

# Return non-nil when `mod` is compiling to a relocatable object file (--out-obj).
def xa_cmod_out_obj_p(mod):
    mo = xa_cmod_mt_opts(mod)
    return (pairp(mo) and al_bool((not (nth(1, mo) is None))))

# Return non-nil when `mod` is compiling in C-callable library mode (--lib).
def xa_cmod_lib_mode_p(mod):
    mo = xa_cmod_mt_opts(mod)
    return (pairp(mo) and al_bool((not (nth(2, mo) is None))))

# Return the --lib-prefix identifier string for `mod` (default "").
def xa_cmod_lib_prefix(mod):
    mo = xa_cmod_mt_opts(mod)
    if (pairp(mo) and stringp(nth(3, mo))):
        return nth(3, mo)
    else:
        return ""

# Return `mt-opts` with slot 7 (`strict-c-abi`) set when `strict-p` is non-nil, preserving slots 0..6; else `mo` unchanged.
def xa_mt_opts_with_strict_c_abi(mo, strict_p):
    if (strict_p is None):
        return mo
    else:
        return [
            (xa_nth_safe(0, mo) if pairp(mo) else None),
            (xa_nth_safe(1, mo) if pairp(mo) else None),
            (xa_nth_safe(2, mo) if pairp(mo) else None),
            (xa_nth_safe(3, mo) if pairp(mo) else ""),
            (xa_nth_safe(4, mo) if pairp(mo) else 0),
            (xa_nth_safe(5, mo) if pairp(mo) else 0),
            (xa_nth_safe(6, mo) if pairp(mo) else None),
            True
        ]

# Construct `mt-opts` with optional AArch64 LSE/dotprod overrides and CLI `--strict-c-abi` flag attached.
# !caps: (!io !try)
def xa_mt_opts_mk_cli(tgt_desc, out_obj_p, lib_mode_p, lib_prefix, minos, sdk_ver, lse_mode):
    return xa_be_a64_mt_opts_with_dotprod(
        xa_mt_opts_with_strict_c_abi(xa_be_a64_mt_opts_with_lse(
            xa_mt_opts_mk(tgt_desc, out_obj_p, lib_mode_p, lib_prefix, minos, sdk_ver),
            lse_mode
        ), xa_ffi_cli_strict_c_abi_p()),
        xa_be_a64_cli_dotprod_p()
    )

# Return non-nil when `--strict-c-abi` is active on `mod` (`mt-opts` slot 7).
def xa_cmod_strict_c_abi_p(mod):
    mo = xa_cmod_mt_opts(mod)
    return (pairp(mo) and al_bool((not (xa_nth_safe(7, mo) is None))))

# Return `cflags` with slot 9 (`mt-opts`) attached while preserving slots 0..8, slot 10 (`acr-preempt`) and slot 11.
def xa_cflags_with_mt(cflags, mt_opts):
    if (mt_opts is None):
        return cflags
    else:
        acr = xa_nth_safe(10, cflags)
        return xa_cflags_keep11((
            [
                xa_nth_safe(0, cflags),
                xa_nth_safe(1, cflags),
                xa_nth_safe(2, cflags),
                xa_nth_safe(3, cflags),
                xa_nth_safe(4, cflags),
                xa_nth_safe(5, cflags),
                xa_nth_safe(6, cflags),
                xa_nth_safe(7, cflags),
                xa_nth_safe(8, cflags),
                mt_opts,
                acr
            ]
            if (not (acr is None))
            else [
                xa_nth_safe(0, cflags),
                xa_nth_safe(1, cflags),
                xa_nth_safe(2, cflags),
                xa_nth_safe(3, cflags),
                xa_nth_safe(4, cflags),
                xa_nth_safe(5, cflags),
                xa_nth_safe(6, cflags),
                xa_nth_safe(7, cflags),
                xa_nth_safe(8, cflags),
                mt_opts
            ]
        ), cflags)

# Report whether ACR preemption is active on `mod` (`cflags` slot 10).
def xa_cmod_acr_preempt_p(mod):
    return al_bool((not (xa_nth_safe(10, xa_cmod_cflags(mod)) is None)))

# Return `mod` with `cflags` slot 10 (`acr-preempt`) set while preserving slots 0..9 and slot 11.
def xa_cmod_with_acr_preempt(mod):
    cf = xa_cmod_cflags(mod)
    return xa_cmod_set_cflags(
        mod,
        xa_cflags_keep11([
            xa_nth_safe(0, cf),
            xa_nth_safe(1, cf),
            xa_nth_safe(2, cf),
            xa_nth_safe(3, cf),
            xa_nth_safe(4, cf),
            xa_nth_safe(5, cf),
            xa_nth_safe(6, cf),
            xa_nth_safe(7, cf),
            xa_nth_safe(8, cf),
            xa_nth_safe(9, cf),
            True
        ], cf)
    )

# Compute and cache per-function return-value counts in `cflags` once when `--trace` is active.
def xa_trace_cache_retcounts(mod):
    if (xa_cmod_trace_fn(mod) is None):
        return mod
    else:
        cf = xa_cmod_cflags(mod)
        return xa_cmod_set_cflags(
            mod,
            xa_cflags_keep11(xa_cflags_with_tc([
                nth(0, cf),
                nth(1, cf),
                nth(2, cf),
                nth(3, cf),
                xa_trace_retcounts(mod),
                xa_nth_safe(5, cf),
                None,
                xa_nth_safe(7, cf)
            ], xa_nth_safe(6, cf), xa_nth_safe(8, cf)), cf)
        )

# Query the number of return value lanes a traced function can produce (1 for scalar, or inferred MV capacity).
def xa_trace_retcnt(name, params, body, mod):
    if al_equal(xa_cmod_declared_retcnt(name, mod), 1):
        return 1
    else:
        cached = xa_nth_safe(4, xa_cmod_cflags(mod))
        counts = (xa_trace_retcounts(mod) if (cached is None) else cached)
        return xa_air_l_retcnt_capacity(xa_air_l_infer_fn_retcnt(body, xa_param_names_list(params, None), counts))

# Generate synthetic `__xa_tr_rN` local variable names to capture all return lanes of a traced function.
def xa_trace_result_names(n, idx, acc):
    if (idx >= n):
        return reverse(acc)
    else:
        return xa_trace_result_names(n, al_wrap((idx + 1)), cons(string_to_symbol(("__xa_tr_r" + str(idx))), acc))

# Rewrite a function body into a `--trace` wrapper that times execution and logs JSON `TRACE {...}` to stderr while preserving MV returns.
def xa_wrap_trace_body(fname, params, tparams, body, retcnt):
    pbnds = xa_trace_param_bnds(params, tparams, None)
    body_expr = ((None if (body is None) else (head(body) if (tail(body) is None) else cons(sym("let"), cons(None, body)))) if (pbnds is None) else ([sym("let"), pbnds, None] if (body is None) else cons(sym("let"), cons(pbnds, body))))
    efn = xa_json_esc_str(fname)
    results = xa_trace_result_names(retcnt, 0, None)
    primary = head(results)
    emit = [
        sym("print-err"),
        [
            sym("cat"),
            ("TRACE {\"fn\":\"" + (efn + "\",\"args\":")),
            [
                sym("cat"),
                sym("__xa_tr_args"),
                [
                    sym("cat"),
                    ",\"ret\":",
                    [
                        sym("cat"),
                        [sym("xa-std-json-str"), [sym("format-sexp"), primary]],
                        [
                            sym("cat"),
                            ",\"ns\":",
                            [sym("cat"), [sym("str"), [sym("-"), [sym("sys-time-ns")], sym("__xa_tr_t0")]], "}"]
                        ]
                    ]
                ]
            ]
        ]
    ]
    result_expr = (
        [sym("let"), [[primary, body_expr]], emit, primary]
        if al_num_eq(retcnt, 1)
        else [sym("mv-let"), results, body_expr, emit, cons(sym("values"), results)]
    )
    return [
        [
            sym("let"),
            [[sym("__xa_tr_args"), [sym("xa-std-json-str"), [sym("format-sexp"), cons(sym("list"), tparams)]]]],
            [sym("let"), [[sym("__xa_tr_t0"), [sym("sys-time-ns")]]], result_expr]
        ]
    ]

# Wrap a function's parameters and body with `--trace` logging if its name matches the active trace filter.
def xa_maybe_trace_fn(fname, params, body, mod):
    if al_truthy(xa_trace_matches_p(xa_cmod_trace_fn(mod), fname)):
        tparams = xa_trace_fresh_params(params, 0, None)
        retcnt = xa_trace_retcnt(fname, params, body, mod)
        return cons(tparams, xa_wrap_trace_body(fname, params, tparams, body, retcnt))
    else:
        return cons(params, body)

# Build a module-scoped or XAO-prefixed internal symbol label for literals, strings, symbols, or quotes.
def xa_obj_sym(pfx, id, mod):
    op = xa_cmod_xcmobjpfx(mod)
    if al_equal(al_len(op), 0):
        return (pfx + str(id))
    else:
        return xa_cat3(op, pfx, str(id))

# Check whether a function name is module-private (`defun-local`/`def-`) in the current compilation unit.
def xa_is_local_fn_p(fname, mod):
    hit = xa_sb_get(fname, xa_cmod_xcmlocals(mod))
    if (hit is None):
        return None
    else:
        return tail(hit)

# Resolve the assembly/link label for a function entry point in standalone or XAO object-module mode.
def xa_fn_lbl_of(fid, fname, mod):
    op = xa_cmod_xcmobjpfx(mod)
    if al_equal(al_len(op), 0):
        return ("xfn_" + str(fid))
    elif al_truthy(xa_is_local_fn_p(fname, mod)):
        return xa_cat3(op, "xfn:", fname)
    else:
        return ("xfn:" + fname)

# Resolve the static closure-object label for a top-level function in standalone or XAO object-module mode.
def xa_clo_lbl_of(fid, fname, mod):
    op = xa_cmod_xcmobjpfx(mod)
    if al_equal(al_len(op), 0):
        return ("xclo_" + str(fid))
    elif al_truthy(xa_is_local_fn_p(fname, mod)):
        return xa_cat3(op, "xclo:", fname)
    else:
        return ("xclo:" + fname)

# Reserve one stack spill slot in the function context and advance the high-water max-slot watermark.
def xa_ctx_alloc_slot(ctx):
    s = xa_fnctx_xfcslot(ctx)
    ns = (s + 1)
    mx = xa_max2(xa_fnctx_xfcmaxslot(ctx), ns)
    nctx = xa_fnctx_upd(ctx, _slot, ns, _maxslot, mx)
    return cons(s, nctx)

# Reserve a contiguous run of stack spill slots in the function context and update the max-slot watermark.
def xa_ctx_alloc_slots(cnt, ctx):
    s = xa_fnctx_xfcslot(ctx)
    ns = (s + cnt)
    mx = xa_max2(xa_fnctx_xfcmaxslot(ctx), ns)
    nctx = xa_fnctx_upd(ctx, _slot, ns, _maxslot, mx)
    return cons(s, nctx)

# Rewind the active stack-slot cursor after a scoped subexpression while preserving the max-slot watermark.
def xa_ctx_restore_slot(saved, ctx):
    return xa_fnctx_upd(ctx, _slot, saved)

# Materialize an integer literal into a target register, using a tagged fixnum immediate or an interned bignum load.
def xa_cg_int_into(n, reg, mod):
    if al_truthy(xa_fixnum_fits(n)):
        return xa_cg_int_fix_into(n, reg, mod)
    else:
        pair = xa_cmod_intern_big(str(n), mod)
        bid = head(pair)
        mod2 = tail(pair)
        lbl = xa_obj_sym("xbig_", bid, mod2)
        return xa_emit(mod2, mov_rrip(reg, lbl))

# Load a small integer literal as a shifted tagged fixnum (n * 8) directly into a register.
def xa_cg_int_fix_into(n, reg, mod):
    n8 = (n * 8)
    return xa_emit(mod, mov_ri(reg, n8))

# Materialize an integer literal into the primary result register rax.
def xa_cg_int(n, mod):
    return xa_cg_int_into(n, 0, mod)

# Materialize a string literal into a register, loading the static empty-string singleton or an interned tagged string pointer.
def xa_cg_str_into(s, reg, mod):
    if al_equal(al_len(s), 0):
        return xa_emit(mod, mov_rrip(reg, "rt_val_empty_str"))
    else:
        pair = xa_cmod_intern_str(s, mod)
        sid = head(pair)
        mod2 = tail(pair)
        lbl = xa_obj_sym("xstr_", sid, mod2)
        mod3 = xa_emit(mod2, lea_rip(reg, lbl))
        return xa_emit(mod3, add_ri(reg, 2))

# Materialize a string literal into rax.
def xa_cg_str(s, mod):
    return xa_cg_str_into(s, 0, mod)

# Materialize a case-folded symbol literal into a register from the interned symbol table or rt_val_t.
def xa_cg_sym_lit_into(sname, reg, mod):
    low = string_downcase(sname)
    if al_equal(low, "t"):
        return xa_emit(mod, mov_rrip(reg, "rt_val_t"))
    else:
        pair = xa_cmod_intern_sym(low, mod)
        sid = head(pair)
        mod2 = tail(pair)
        lbl = xa_obj_sym("xsym_", sid, mod2)
        return xa_emit(mod2, mov_rrip(reg, lbl))

# Materialize a symbol literal into rax.
def xa_cg_sym_lit(sname, mod):
    return xa_cg_sym_lit_into(sname, 0, mod)

# Emit startup code interning every module symbol literal directly onto a reverse IR accumulator without copying `mod`.
def xa_init_syms_buf(symord, objpfx, buf):
    if (symord is None):
        return buf
    else:
        ent = head(symord)
        sid = head(ent)
        nm = tail(ent)
        idstr = str(sid)
        slbl = (("xsym_" + idstr) if al_num_eq(al_len(objpfx), 0) else xa_cat3(objpfx, "xsym_", idstr))
        nlbl = (("xsymn_" + idstr) if al_num_eq(al_len(objpfx), 0) else xa_cat3(objpfx, "xsymn_", idstr))
        b1 = xa_asm(buf, lea_rip(7, nlbl), mov_ri(6, al_len(nm)), call("rt_intern_buf"), mov_ripr(slbl, 0))
        return xa_init_syms_buf(tail(symord), objpfx, b1)

# Emit startup code parsing every module bignum literal directly onto a reverse IR accumulator without copying `mod`.
def xa_init_bigs_buf(bigord, objpfx, buf):
    if (bigord is None):
        return buf
    else:
        ent = head(bigord)
        bid = head(ent)
        dec = tail(ent)
        idstr = str(bid)
        blbl = (("xbig_" + idstr) if al_num_eq(al_len(objpfx), 0) else xa_cat3(objpfx, "xbig_", idstr))
        nlbl = (("xbign_" + idstr) if al_num_eq(al_len(objpfx), 0) else xa_cat3(objpfx, "xbign_", idstr))
        b1 = xa_asm(buf, lea_rip(7, nlbl), mov_ri(6, al_len(dec)), call("rt_cstr_to_num"), mov_ripr(blbl, 0))
        return xa_init_bigs_buf(tail(bigord), objpfx, b1)

# Format a quote/literal data label from prefix, numeric id, and optional XAO object prefix.
def xa_init_qenv_lbl(pfx, id, objpfx):
    if al_num_eq(al_len(objpfx), 0):
        return (pfx + str(id))
    else:
        return xa_cat3(objpfx, pfx, str(id))

# Pre-intern literals inside elements of a quoted list or vector while tracking max spill slot and node weight.
def xa_init_preintern_qelems(xs, slot, maxs, w, mod):
    if (xs is None):
        return [maxs, w, mod]
    else:
        r = xa_init_preintern_qval(head(xs), slot, maxs, w, mod)
        return xa_init_preintern_qelems(tail(xs), slot, nth(0, r), nth(1, r), nth(2, r))

# Pre-intern a quoted map literal's key-value pair list in exact `xa-init-build-qmap` order.
def xa_init_preintern_qmap(pairs, slot, maxs, w, mod):
    return xa_init_preintern_qval(pairs, slot, maxs, al_wrap((w + 2)), mod)

# Pre-intern a quoted vector literal's elements and compute exact stack-slot watermark: a staged literal
# (`xa-init-qvec-staged-p`) holds its `n` elements in slots `slot..slot+n-1`, an in-place one only its heap vector in
# `slot`, and its elements build above those slots.
def xa_init_preintern_qvec(elems, slot, maxs, w, mod):
    if (xa_chk_plen(elems, 0) < 0):
        raise RuntimeError("Malformed vector literal: improper argument list")
    else:
        n = xa_list_len(elems)
        if al_num_eq(n, 0):
            return [maxs, al_wrap((w + 3)), mod]
        else:
            slot1 = (al_wrap((slot + n)) if al_truthy(xa_init_qvec_staged_p(slot, n)) else al_wrap((slot + 1)))
            max1 = (slot1 if (slot1 > maxs) else maxs)
            return xa_init_preintern_qelems(elems, slot1, max1, al_wrap((w + 3)), mod)

# Pre-intern a quoted list spine (tail first, then elements right-to-left) matching `xa-init-build-qlist-spine` exactly.
def xa_init_preintern_qlist(qv, slot, maxs, w, mod):
    sp = xa_qpair_split(qv, None)
    revs = head(sp)
    tail_2 = tail(sp)
    slot1 = al_wrap((slot + 1))
    max1 = (slot1 if (slot1 > maxs) else maxs)
    rt = xa_init_preintern_qval(tail_2, slot1, max1, al_wrap((w + 1)), mod)
    return xa_init_preintern_qelems(revs, slot1, nth(0, rt), nth(1, rt), nth(2, rt))

# Pre-intern every symbol, string, and bignum inside a quoted datum and return `(maxs weight mod)` without emitting IR.
def xa_init_preintern_qval(qv, slot, maxs, w, mod):
    if (qv is None):
        return [maxs, al_wrap((w + 1)), mod]
    elif numberp(qv):
        return [
            maxs,
            al_wrap((w + 1)),
            (mod if al_truthy(xa_fixnum_fits(qv)) else tail(xa_cmod_intern_big(str(qv), mod)))
        ]
    elif stringp(qv):
        return [maxs, al_wrap((w + 1)), (mod if al_num_eq(al_len(qv), 0) else tail(xa_cmod_intern_str(qv, mod)))]
    elif symbolp(qv):
        low = string_downcase(str(qv))
        return [maxs, al_wrap((w + 1)), (mod if al_equal(low, "t") else tail(xa_cmod_intern_sym(low, mod)))]
    elif f64p(qv):
        return [maxs, al_wrap((w + 2)), mod]
    elif (pairp(qv) is None):
        raise RuntimeError(("Unsupported quoted literal value: " + format_sexp(qv)))
    elif (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_vec_lit")):
        return xa_init_preintern_qvec(tail(qv), slot, maxs, w, mod)
    elif (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_map_lit")):
        return xa_init_preintern_qmap(tail(qv), slot, maxs, w, mod)
    else:
        return xa_init_preintern_qlist(qv, slot, maxs, w, mod)

# Pre-intern all module quotes in emission order, returning `(maxs total-weight weighted-quos mod)`.
def xa_init_preintern_quotes(quos, slot, maxs, totw, wacc, mod):
    if (quos is None):
        return [maxs, totw, reverse(wacc), mod]
    else:
        ent = head(quos)
        r = xa_init_preintern_qval(tail(ent), slot, maxs, 0, mod)
        nmax = nth(0, r)
        qw = nth(1, r)
        nmod = nth(2, r)
        return xa_init_preintern_quotes(tail(quos), slot, nmax, al_wrap((totw + qw)), cons(cons(qw, ent), wacc), nmod)

# Emit a pre-interned string literal load into register `reg` as pre-normalized numeric IR onto a reverse accumulator.
def xa_init_emit_str_buf(s, reg, qenv, acc):
    if al_num_eq(al_len(s), 0):
        return cons([16, reg, "rt_val_empty_str"], acc)
    else:
        lbl = xa_init_qenv_lbl("xstr_", (al_at(qenv, 1)).get(s), al_at(qenv, 3))
        return cons([11, reg, 2], cons([15, reg, lbl], acc))

# Test whether a quoted datum can load directly into any GPR without runtime calls, GC, or clobbering rax/rsi.
def xa_init_qval_atom_p(qv):
    return (
        al_bool((qv is None)) or
        ((numberp(qv) and al_bool((not f64p(qv)))) or (stringp(qv) or symbolp(qv)))
    )

# Emit a quoted map literal into rax as pre-normalized numeric IR onto a reverse accumulator.
def xa_init_emit_qmap_buf(pairs, slot, qenv, acc):
    a1 = xa_init_emit_qval_dst(pairs, 7, slot, qenv, acc)
    return cons([9, "rt_b_map_from_pairs"], a1)

# Emit quoted vector elements into descending stack slots as pre-normalized numeric IR onto a reverse accumulator.
def xa_init_emit_qvec_loop_buf(elems, sl, slot1, qenv, acc):
    if (elems is None):
        return acc
    else:
        __th_1 = acc
        __th_2 = xa_init_emit_qval_dst(head(elems), 0, slot1, qenv, __th_1)
        __th_3 = cons([3, 5, xa_slot_off(sl), 0], __th_2)
        return xa_init_emit_qvec_loop_buf(tail(elems), al_wrap((sl - 1)), slot1, qenv, __th_3)

# Emit a quoted vector literal `#(...)` into rax as pre-normalized numeric IR onto a reverse accumulator. A literal too
# wide for init-frame staging (`xa-init-qvec-staged-p`) is built in place by `xa-init-emit-qvec-heap-buf`.
def xa_init_emit_qvec_buf(elems, slot, qenv, acc):
    n = xa_list_len(elems)
    if al_num_eq(n, 0):
        return cons([9, "rt_b_vec"], cons([4, 6, 0], cons([4, 7, 0], acc)))
    elif al_truthy(xa_init_qvec_staged_p(slot, n)):
        slot1 = al_wrap((slot + n))
        topsl = al_wrap((slot1 - 1))
        a1 = xa_init_emit_qvec_loop_buf(elems, topsl, slot1, qenv, acc)
        return cons([9, "rt_b_vec"], cons([14, 6, 5, xa_slot_off(topsl)], cons([4, 7, n], a1)))
    else:
        return xa_init_emit_qvec_heap_buf(elems, n, slot, qenv, acc)

# Emit an in-place quoted vector build as pre-normalized numeric IR: `rt_w2p_alloc_vec_nil` allocates the nil-filled
# `n`-element vector (from the old generation when it outgrows the nursery) into GC slot `slot`, then every element,
# built above that slot, is stored through the `rt_rem_slot` write barrier at the vector's current address, reloaded
# from the slot after each build since a collection may move it. Leaves the vector in rax.
def xa_init_emit_qvec_heap_buf(elems, n, slot, qenv, acc):
    voff = xa_slot_off(slot)
    __th_1 = acc
    __th_2 = cons([4, 7, n], __th_1)
    __th_3 = cons([9, "rt_w2p_alloc_vec_nil"], __th_2)
    __th_4 = cons([3, 5, voff, 0], __th_3)
    __th_5 = xa_init_emit_qvec_heap_loop_buf(elems, 0, voff, al_wrap((slot + 1)), qenv, __th_4)
    return cons([2, 0, 5, voff], __th_5)

# Store quoted vector elements `i..` into the heap vector rooted at `[rbp+voff]`: build the element into rsi (nested
# data uses slots from `slot1`), load the vector, point rdi at its element `i` (tagged address + 16 - 5 + 8i) and
# call `rt_rem_slot`, which stores and records the slot when an old-generation vector receives a nursery object.
def xa_init_emit_qvec_heap_loop_buf(elems, i, voff, slot1, qenv, acc):
    if (elems is None):
        return acc
    else:
        __th_1 = acc
        __th_2 = xa_init_emit_qval_dst(head(elems), 6, slot1, qenv, __th_1)
        __th_3 = cons([2, 7, 5, voff], __th_2)
        __th_4 = cons([11, 7, al_wrap((11 + al_wrap((8 * i))))], __th_3)
        __th_5 = cons([9, "rt_rem_slot"], __th_4)
        return xa_init_emit_qvec_heap_loop_buf(tail(elems), al_wrap((i + 1)), voff, slot1, qenv, __th_5)

# Emit a quoted list's right-to-left `rt_b_cons` loop directly as pre-normalized numeric IR, keeping atom-car
# steps in registers (`mov rsi, rax`) and spilling to GC-rooted `[rbp+toff]` only before compound-car calls.
def xa_init_emit_qlist_cons_buf(revs, toff, slot1, qenv, acc):
    if (revs is None):
        return acc
    else:
        el = head(revs)
        if al_truthy(xa_init_qval_atom_p(el)):
            __th_1 = acc
            __th_2 = cons([1, 6, 0], __th_1)
            __th_3 = xa_init_emit_qval_dst(el, 7, slot1, qenv, __th_2)
            __th_4 = cons([9, "rt_b_cons"], __th_3)
            return xa_init_emit_qlist_cons_buf(tail(revs), toff, slot1, qenv, __th_4)
        else:
            a1 = cons([3, 5, toff, 0], acc)
            a2 = xa_init_emit_qval_dst(el, 7, slot1, qenv, a1)
            a3 = cons([9, "rt_b_cons"], cons([2, 6, 5, toff], a2))
            return xa_init_emit_qlist_cons_buf(tail(revs), toff, slot1, qenv, a3)

# Emit a quoted list spine into rax as pre-normalized numeric IR without `xa-cmod` or `xa-fnctx` allocations.
def xa_init_emit_qlist_buf(qv, slot, qenv, acc):
    sp = xa_qpair_split(qv, None)
    revs = head(sp)
    tail_2 = tail(sp)
    toff = xa_slot_off(slot)
    slot1 = al_wrap((slot + 1))
    el0 = head(revs)
    if al_truthy(xa_init_qval_atom_p(el0)):
        __th_1 = acc
        __th_2 = xa_init_emit_qval_dst(tail_2, 6, slot1, qenv, __th_1)
        __th_3 = xa_init_emit_qval_dst(el0, 7, slot1, qenv, __th_2)
        __th_4 = cons([9, "rt_b_cons"], __th_3)
        return xa_init_emit_qlist_cons_buf(tail(revs), toff, slot1, qenv, __th_4)
    else:
        a1 = xa_init_emit_qval_dst(tail_2, 0, slot1, qenv, acc)
        a2 = cons([3, 5, toff, 0], a1)
        a3 = xa_init_emit_qval_dst(el0, 7, slot1, qenv, a2)
        a4 = cons([9, "rt_b_cons"], cons([2, 6, 5, toff], a3))
        return xa_init_emit_qlist_cons_buf(tail(revs), toff, slot1, qenv, a4)

# Emit pre-normalized numeric IR materializing a pre-interned quoted datum into GPR `dst` (0=rax, 6=rsi, 7=rdi).
def xa_init_emit_qval_dst(qv, dst, slot, qenv, acc):
    if (qv is None):
        return cons([4, dst, 7], acc)
    elif (numberp(qv) and (not f64p(qv))):
        if al_truthy(xa_fixnum_fits(qv)):
            return cons([4, dst, (qv * 8)], acc)
        else:
            lbl = xa_init_qenv_lbl("xbig_", (al_at(qenv, 2)).get(str(qv)), al_at(qenv, 3))
            return cons([16, dst, lbl], acc)
    elif stringp(qv):
        return xa_init_emit_str_buf(qv, dst, qenv, acc)
    elif symbolp(qv):
        low = string_downcase(str(qv))
        if al_equal(low, "t"):
            return cons([16, dst, "rt_val_t"], acc)
        else:
            lbl = xa_init_qenv_lbl("xsym_", (al_at(qenv, 0)).get(low), al_at(qenv, 3))
            return cons([16, dst, lbl], acc)
    elif f64p(qv):
        a1 = cons([9, "rt_f64_box"], cons([79, 0, 0], cons([4, 0, xa_be_a64_f64_to_bits(qv)], acc)))
        if al_num_eq(dst, 0):
            return a1
        else:
            return cons([1, dst, 0], a1)
    elif (pairp(qv) is None):
        raise RuntimeError(("Unsupported quoted literal value: " + format_sexp(qv)))
    elif (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_vec_lit")):
        a1 = xa_init_emit_qvec_buf(tail(qv), slot, qenv, acc)
        if al_num_eq(dst, 0):
            return a1
        else:
            return cons([1, dst, 0], a1)
    elif (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_map_lit")):
        a1 = xa_init_emit_qmap_buf(tail(qv), slot, qenv, acc)
        if al_num_eq(dst, 0):
            return a1
        else:
            return cons([1, dst, 0], a1)
    else:
        a1 = xa_init_emit_qlist_buf(qv, slot, qenv, acc)
        if al_num_eq(dst, 0):
            return a1
        else:
            return cons([1, dst, 0], a1)

# Emit IR materializing a pre-interned quoted datum into `rax` directly onto a reverse IR accumulator.
def xa_init_emit_qval_buf(qv, slot, qenv, acc):
    return xa_init_emit_qval_dst(qv, 0, slot, qenv, acc)

# Stream-compile a slice of quotes one quote at a time directly from pre-normalized label-free IR into `csst`.
def xa_init_par_quotes_loop(quos, slot, o2p, qenv, csst):
    if (quos is None):
        return csst
    else:
        ent = head(quos)
        qid = head(ent)
        qv = tail(ent)
        qlbl = xa_init_qenv_lbl("xq_", qid, al_at(qenv, 3))
        a1 = xa_init_emit_qval_dst(qv, 0, slot, qenv, None)
        a2 = cons([17, qlbl, 0], a1)
        ir = reverse(a2)
        nsst = xa_stream_add_fn_ir_norm(ir, head(csst), 0, nth(1, csst), nth(2, csst))
        return xa_init_par_quotes_loop(tail(quos), slot, o2p, qenv, nsst)

# `pmap-vec` worker compiling one contiguous weight-balanced quote chunk into packed `(cpos plen pvec rels)` bytes.
def xa_init_par_quote_chunk(task):
    quos = nth(0, task)
    slot = nth(1, task)
    o2p = nth(2, task)
    qenv = nth(3, task)
    csst = xa_init_par_quotes_loop(quos, slot, o2p, qenv, xa_stream_new(0, None))
    cpos = head(csst)
    packed = xa_par_pack_cacc(nth(2, csst), 0, None, None)
    return [cpos, nth(0, packed), nth(1, packed), nth(2, packed)]

# Partition weighted quotes into up to `remk` contiguous order-preserving chunks balanced by node weight.
def xa_init_split_wquos(wquos, remk, target, cur, curw, acc):
    if (wquos is None):
        return reverse((acc if (cur is None) else cons(reverse(cur), acc)))
    elif (remk <= 1):
        return xa_init_split_wquos(tail(wquos), 1, target, cons(tail(head(wquos)), cur), curw, acc)
    else:
        it = head(wquos)
        w = head(it)
        ent = tail(it)
        nw = al_wrap((curw + w))
        if ((not (cur is None)) and (nw >= target)):
            return xa_init_split_wquos(tail(wquos), al_wrap((remk - 1)), target, [ent], w, cons(reverse(cur), acc))
        else:
            return xa_init_split_wquos(tail(wquos), remk, target, cons(ent, cur), nw, acc)

# Build a vector of parallel quote-worker tasks from partitioned quote chunks.
def xa_init_mk_qtasks(chunks, slot, o2p, qenv, acc):
    if (chunks is None):
        return xa_air_list_to_vec(reverse(acc))
    else:
        return xa_init_mk_qtasks(tail(chunks), slot, o2p, qenv, cons([head(chunks), slot, o2p, qenv], acc))

# Append packed quote chunks onto streaming assembler state `sst` in exact order without unpacking into cons cells.
def xa_init_merge_qchunks(res_vec, idx, n, vbase, pos, gtbl, acc):
    if (idx >= n):
        return [pos, gtbl, acc]
    else:
        ch = al_at(res_vec, idx)
        cpos = nth(0, ch)
        plen = nth(1, ch)
        pvec = nth(2, ch)
        rels = nth(3, ch)
        cvbase = al_wrap((vbase + pos))
        nacc = (acc if al_num_eq(plen, 0) else cons([pvec, plen, rels, cvbase], acc))
        return xa_init_merge_qchunks(res_vec, al_wrap((idx + 1)), n, vbase, al_wrap((pos + cpos)), gtbl, nacc)

# Stream pre-interned quotes sequentially on the main thread when total quote weight is small (avoids a pmap-vec barrier).
def xa_init_stream_seq_quotes(quos, slot, qenv, vbase, sst):
    if (quos is None):
        return sst
    else:
        ent = head(quos)
        qlbl = xa_init_qenv_lbl("xq_", head(ent), al_at(qenv, 3))
        a1 = xa_init_emit_qval_dst(tail(ent), 0, slot, qenv, None)
        ir = reverse(cons([17, qlbl, 0], a1))
        nsst = xa_stream_add_fn_ir_norm(ir, head(sst), vbase, nth(1, sst), nth(2, sst))
        return xa_init_stream_seq_quotes(tail(quos), slot, qenv, vbase, nsst)

# Compile pre-interned weighted quotes in parallel chunks when total weight justifies thread-pool dispatch, else sequentially.
def xa_init_stream_par_quotes(wquos, rquos, totw, slot, o2p, mod, vbase, sst):
    qenv = [xa_cmod_xcmsyms(mod), xa_cmod_xcmstrs(mod), xa_cmod_xcmbigs(mod), xa_cmod_xcmobjpfx(mod)]
    if (totw < 800):
        return xa_init_stream_seq_quotes(rquos, slot, qenv, vbase, sst)
    else:
        nw = (8 if (totw >= 4000) else 4)
        target = (lambda t0: (1 if (t0 < 1) else t0))(al_wrap((al_wrap((totw + al_wrap((nw - 1)))) // nw)))
        chunks = xa_init_split_wquos(wquos, nw, target, None, 0, None)
        tasks = xa_init_mk_qtasks(chunks, slot, o2p, qenv, None)
        res_vec = pmap_vec(xa_init_par_quote_chunk, tasks)
        return xa_init_merge_qchunks(res_vec, 0, al_len(res_vec), vbase, head(sst), nth(1, sst), nth(2, sst))

# Emit startup initialization code materializing an arbitrary quoted datum (atoms, f64, vectors, maps, and lists) into rax.
# An f64 is boxed directly from its exact IEEE-754 bits via `rt_f64_box` (avoids pulling the decimal parser/BigInt stack).
def xa_init_build_qval(qv, ctx, mod):
    if (qv is None):
        return cons(ctx, xa_emit(mod, mov_ri(0, 7)))
    elif numberp(qv):
        return cons(ctx, xa_cg_int(qv, mod))
    elif stringp(qv):
        return cons(ctx, xa_cg_str(qv, mod))
    elif symbolp(qv):
        return cons(ctx, xa_cg_sym_lit(str(qv), mod))
    elif f64p(qv):
        return cons(ctx, xa_emit(mod, mov_ri(0, xa_be_a64_f64_to_bits(qv)), movq_xr(0, 0), call("rt_f64_box")))
    elif (pairp(qv) is None):
        raise RuntimeError(("Unsupported quoted literal value: " + format_sexp(qv)))
    elif (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_vec_lit")):
        return xa_init_build_qvec(tail(qv), ctx, mod)
    elif (symbolp(head(qv)) and al_equal(str(head(qv)), "__xa_map_lit")):
        return xa_init_build_qmap(tail(qv), ctx, mod)
    else:
        return xa_init_build_qlist_spine(qv, ctx, mod)

# Emit startup code constructing a quoted map literal by building its key-value pair list and calling `rt_b_map_from_pairs`.
def xa_init_build_qmap(pairs, ctx, mod):
    saved = xa_fnctx_xfcslot(ctx)
    rr = xa_init_build_qval(pairs, ctx, mod)
    ctx1 = xa_ctx_restore_slot(saved, head(rr))
    m1 = xa_emit(tail(rr), mov_rr(7, 0), call("rt_b_map_from_pairs"))
    return cons(ctx1, m1)

# Emit startup code evaluating quoted vector elements into descending stack slots for `rt_b_vec`.
def xa_init_build_qvec_loop(elems, sl, ctx, mod):
    if (elems is None):
        return cons(ctx, mod)
    else:
        saved = xa_fnctx_xfcslot(ctx)
        rr = xa_init_build_qval(head(elems), ctx, mod)
        ctx1 = xa_ctx_restore_slot(saved, head(rr))
        m1 = xa_emit(tail(rr), mov_mr(5, xa_slot_off(sl), 0))
        return xa_init_build_qvec_loop(tail(elems), (sl - 1), ctx1, m1)

# Emit startup code constructing a quoted `#(...)` vector literal via `rt_b_vec`, or in place
# (`xa-init-build-qvec-heap`) when its elements would overrun the init-frame staging budget.
def xa_init_build_qvec(elems, ctx, mod):
    if (xa_chk_plen(elems, 0) < 0):
        raise RuntimeError("Malformed vector literal: improper argument list")
    else:
        n = xa_list_len(elems)
        if al_equal(n, 0):
            return xa_init_build_qvec0_in(ctx, mod)
        elif (not al_truthy(xa_init_qvec_staged_p(xa_fnctx_xfcslot(ctx), n))):
            return xa_init_build_qvec_heap(elems, n, ctx, mod)
        else:
            saved = xa_fnctx_xfcslot(ctx)
            sp = xa_ctx_alloc_slots(n, ctx)
            base = head(sp)
            ctx1 = tail(sp)
            topsl = ((base + n) - 1)
            ev = xa_init_build_qvec_loop(elems, topsl, ctx1, mod)
            ctx2 = xa_ctx_restore_slot(saved, head(ev))
            return cons(
                ctx2,
                xa_emit(xa_emit(tail(ev), mov_ri(7, n)), lea_rm(6, 5, xa_slot_off(topsl)), call("rt_b_vec"))
            )

# Emit startup code building a quoted vector literal too wide for init-frame staging (`xa-init-qvec-staged-p`) in
# place: `rt_w2p_alloc_vec_nil` allocates it nil-filled into one reserved GC slot, then each element, built above that
# slot, is stored through the `rt_rem_slot` barrier at the vector's current (reloaded) address. Leaves it in rax.
def xa_init_build_qvec_heap(elems, n, ctx, mod):
    saved = xa_fnctx_xfcslot(ctx)
    sp = xa_ctx_alloc_slot(ctx)
    voff = xa_slot_off(head(sp))
    m1 = xa_emit(mod, mov_ri(7, n), call("rt_w2p_alloc_vec_nil"), mov_mr(5, voff, 0))
    ev = xa_init_build_qvec_heap_loop(elems, 0, voff, tail(sp), m1)
    ctx2 = xa_ctx_restore_slot(saved, head(ev))
    return cons(ctx2, xa_emit(tail(ev), mov_rm(0, 5, voff)))

# Emit startup code storing quoted vector elements `i..` into the heap vector rooted at `[rbp+voff]`: build the
# element into rax, move it to rsi, point rdi at element `i` of the reloaded vector (tagged address + 16 - 5 + 8i)
# and call `rt_rem_slot`, which stores it and records the slot when an old-generation vector gets a nursery object.
def xa_init_build_qvec_heap_loop(elems, i, voff, ctx, mod):
    if (elems is None):
        return cons(ctx, mod)
    else:
        saved = xa_fnctx_xfcslot(ctx)
        rr = xa_init_build_qval(head(elems), ctx, mod)
        ctx1 = xa_ctx_restore_slot(saved, head(rr))
        m1 = xa_emit(
            tail(rr),
            mov_rr(6, 0),
            mov_rm(7, 5, voff),
            add_ri(7, al_wrap((11 + al_wrap((8 * i))))),
            call("rt_rem_slot")
        )
        return xa_init_build_qvec_heap_loop(tail(elems), al_wrap((i + 1)), voff, ctx1, m1)

# Fast path emitting startup construction of an empty quoted vector `#()`.
def xa_init_build_qvec0_in(ctx, mod):
    return cons(ctx, xa_emit(mod, mov_ri(7, 0), mov_ri(6, 0), call("rt_b_vec")))

# Iteratively split a quoted list spine into reversed elements and final tail, stopping before embedded `__xa_vec_lit`/`__xa_map_lit`.
def xa_qpair_split(xs, acc):
    if (pairp(xs) is None):
        return cons(acc, xs)
    elif (symbolp(head(xs)) and
        (al_equal(str(head(xs)), "__xa_vec_lit") or al_equal(str(head(xs)), "__xa_map_lit"))):
        return cons(acc, xs)
    else:
        return xa_qpair_split(tail(xs), cons(head(xs), acc))

# Build a quoted list spine right-to-left from reversed elements using `rt_b_cons` against a spilled tail slot.
def xa_init_qlist_cons_loop(revs, stail, ctx, mod):
    if (revs is None):
        return cons(ctx, mod)
    else:
        saved = xa_fnctx_xfcslot(ctx)
        r1 = xa_init_build_qval(head(revs), ctx, mod)
        ctx1 = xa_ctx_restore_slot(saved, head(r1))
        m1 = xa_emit(tail(r1), mov_rr(7, 0))
        m2 = xa_emit(m1, mov_rm(6, 5, xa_slot_off(stail)))
        m3 = xa_emit(m2, call("rt_b_cons"))
        if (tail(revs) is None):
            return cons(ctx1, m3)
        else:
            m4 = xa_emit(m3, mov_mr(5, xa_slot_off(stail), 0))
            return xa_init_qlist_cons_loop(tail(revs), stail, ctx1, m4)

# Emit iterative startup code constructing a quoted proper or dotted list without deep recursion.
def xa_init_build_qlist_spine(qv, ctx, mod):
    sp = xa_qpair_split(qv, None)
    revs = head(sp)
    tail_2 = tail(sp)
    saved = xa_fnctx_xfcslot(ctx)
    slp = xa_ctx_alloc_slot(ctx)
    stail = head(slp)
    ctx1 = tail(slp)
    rt = xa_init_build_qval(tail_2, ctx1, mod)
    ctx2 = xa_ctx_restore_slot(xa_fnctx_xfcslot(ctx1), head(rt))
    m1 = xa_emit(tail(rt), mov_mr(5, xa_slot_off(stail), 0))
    rl = xa_init_qlist_cons_loop(revs, stail, ctx2, m1)
    return cons(xa_ctx_restore_slot(saved, head(rl)), tail(rl))

# Emit startup code populating every `xq_*` quoted-aggregate global slot in the module.
def xa_init_quotes_loop(quos, ctx, mod):
    if (quos is None):
        return cons(ctx, mod)
    else:
        ent = head(quos)
        qid = head(ent)
        qv = tail(ent)
        saved = xa_fnctx_xfcslot(ctx)
        rr = xa_init_build_qval(qv, ctx, mod)
        ctx1 = xa_ctx_restore_slot(saved, head(rr))
        qlbl = xa_obj_sym("xq_", qid, tail(rr))
        m1 = xa_emit(tail(rr), mov_ripr(qlbl, 0))
        return xa_init_quotes_loop(tail(quos), ctx1, m1)

# Append top-level expression code to the init function, skipping it in sandbox-worker child processes when `rt_opt_sbworker != 0`.
def xa_emit_init_topcode(topcode, allowskip, mod, buf):
    if (topcode is None):
        return cons(buf, mod)
    elif (allowskip is None):
        return cons(xa_rev_prepend(topcode, buf), mod)
    else:
        lp = xa_cmod_label(".Lst", mod)
        skiplbl = head(lp)
        mod2 = tail(lp)
        b1 = cons([16, 0, "rt_opt_sbworker"], buf)
        b2 = cons([10, 0, 0], b1)
        b3 = cons([5, "ne", skiplbl], b2)
        b4 = xa_rev_prepend(topcode, b3)
        return cons(cons([0, skiplbl], b4), mod2)

# Reject any mutable top-level globals at data-emission time under Alien's strict purity guarantee.
def xa_emit_data_globs(globord, mod, acc):
    if (globord is None):
        return acc
    else:
        raise RuntimeError(("Pure error: mutable globals are not supported: " + tail(head(globord))))

# Emit zero-initialized 8-byte data slots (`xbig_*`) for interned bignum literals.
def xa_emit_data_bigslots(bigord, mod, acc):
    if (bigord is None):
        return acc
    else:
        bid = head(head(bigord))
        lbl = xa_obj_sym("xbig_", bid, mod)
        return xa_asm(acc, label(lbl), quad_data(0), xa_emit_data_bigslots(tail(bigord), mod))

# Emit nil-initialized (7) 8-byte data slots (`xq_*`) for startup-built quoted aggregates.
def xa_emit_data_quoslots(quos, mod, acc):
    if (quos is None):
        return acc
    else:
        qid = head(head(quos))
        lbl = xa_obj_sym("xq_", qid, mod)
        return xa_asm(acc, label(lbl), quad_data(7), xa_emit_data_quoslots(tail(quos), mod))

# Emit nil-initialized (7) 8-byte data slots (`xsym_*`) for interned module symbols.
def xa_emit_data_symslots(symord, mod, acc):
    if (symord is None):
        return acc
    else:
        ent = head(symord)
        sid = head(ent)
        slbl = xa_obj_sym("xsym_", sid, mod)
        return xa_asm(acc, label(slbl), quad_data(7), xa_emit_data_symslots(tail(symord), mod))

# Emit NUL-terminated C-string name buffers (`xsymn_*`) passed to `rt_intern_buf` at startup.
def xa_emit_data_symstrs(symord, mod, acc):
    if (symord is None):
        return acc
    else:
        ent = head(symord)
        sid = head(ent)
        nm = tail(ent)
        nlbl = xa_obj_sym("xsymn_", sid, mod)
        buf = xa_rt_data_cstr(nlbl, nm, acc)
        return xa_emit_data_symstrs(tail(symord), mod, buf)

# Emit NUL-terminated decimal C-string buffers (`xbign_*`) passed to `rt_cstr_to_num` at startup.
def xa_emit_data_bigstrs(bigord, mod, acc):
    if (bigord is None):
        return acc
    else:
        ent = head(bigord)
        bid = head(ent)
        dec = tail(ent)
        nlbl = xa_obj_sym("xbign_", bid, mod)
        buf = xa_rt_data_cstr(nlbl, dec, acc)
        return xa_emit_data_bigstrs(tail(bigord), mod, buf)

# Emit 8-byte-aligned tagged static heap string objects (`xstr_*`, header tag 16) directly in `.data`.
def xa_emit_data_strs(strord, mod, acc):
    if (strord is None):
        return acc
    else:
        ent = head(strord)
        sid = head(ent)
        sval = tail(ent)
        slen = al_len(sval)
        rawlen = (17 + slen)
        pad8 = xa_align8_pad(rawlen)
        aligned = (rawlen + pad8)
        hshift = (aligned * 256)
        hdr = (hshift + 16)
        zpad = (1 + pad8)
        lbl = xa_obj_sym("xstr_", sid, mod)
        return xa_asm(
            acc,
            label(lbl),
            quad_data(hdr),
            quad_data(slen),
            ascii(sval),
            zero_bytes(zpad),
            xa_emit_data_strs(tail(strord), mod)
        )

# Emit static top-level function name C-strings (`xen_*`) and static closure objects (`xclo_*`) for all module functions.
def xa_emit_data_fnclos(names, mod, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        arity = nth(1, frec)
        flbl = xa_fn_lbl_of(fid, fname, mod)
        clbl = xa_clo_lbl_of(fid, fname, mod)
        elbl = xa_obj_sym("xen_", fid, mod)
        __th_1 = acc
        __th_2 = xa_rt_data_cstr(elbl, fname, __th_1)
        __th_3 = xa_rt_data_bclo(clbl, flbl, arity, __th_2)
        return xa_emit_data_fnclos(tail(names), mod, __th_3)

# Convert a list of exported function names into an AVL string set for O(log n) filtering.
def xa_build_name_set(names, tbl):
    if (names is None):
        return tbl
    else:
        return xa_build_name_set(tail(names), xa_sb_put(head(names), True, tbl))

# Filter the module's function order down to names present in the explicit `(export ...)` set.
def xa_filter_export_names(names, eset, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        if (al_bool((xa_sb_get(nm, eset) is None)) is None):
            return xa_filter_export_names(tail(names), eset, cons(nm, acc))
        else:
            return xa_filter_export_names(tail(names), eset, acc)

# Determine the list of externally visible exported function names (explicit exports, or all non-private functions),
# leaving out the Wave-T14 linked private functions (`xa-tgx-marked`): they are linkable symbols for a sibling's
# template instances, never names a host or sandbox may resolve.
def xa_export_names_for(mod):
    exps = xa_cmod_xcmexports(mod)
    names = (
        xa_filter_export_names(xa_cmod_xcmfunord(mod), xa_build_name_set(exps, None), None)
        if (al_bool((exps is None)) is None)
        else xa_shake_collect_pub(xa_cmod_xcmfunord(mod), xa_cmod_xcmlocals(mod), None)
    )
    tgx = xa_tgx_marked(mod)
    if (tgx is None):
        return names
    else:
        return xa_tgx_drop_names(names, xa_tgx_union(tgx, None), None)

# True when exported function `nm` declares a unique (`!`) parameter in the module's uniqueness table `utbl`.
def xa_export_uniq_p(nm, utbl):
    uhit = xa_uq_utbl_get(nm, utbl)
    return (
        (xa_uq_any_nonnull_p(head(tail(uhit))) if (not (tail(uhit) is None)) else None)
        if (not (uhit is None))
        else None
    )

# Drop imported-module functions (qualified `mod/name`) that take unique parameters: they are library kit
# internals (for example `crypto_mlkem_ntt/ntt-at`) that other modules call, never host entry points, so the
# host-resolvable export table leaves them out instead of rejecting the whole program.
def xa_host_export_filter(names, utbl, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        if ((xa_mod_last_slash(nm, 0, -1) >= 0) and al_truthy(xa_export_uniq_p(nm, utbl))):
            return xa_host_export_filter(tail(names), utbl, acc)
        else:
            return xa_host_export_filter(tail(names), utbl, cons(nm, acc))

# Names a host (`xa_exports_table`, JIT and sandbox calls by name) may resolve: xa-export-names-for without the
# unique-parameter functions of imported modules.
def xa_host_export_names_for(mod):
    return xa_host_export_filter(xa_export_names_for(mod), xa_cmod_utbl(mod), None)

# Reject any JIT/sandbox host-callable exported function that declares a unique (`!`) parameter.
def xa_jit_export_uniq_loop(names, utbl):
    if (names is None):
        return True
    else:
        uhit = xa_uq_utbl_get(head(names), utbl)
        if ((not (uhit is None)) and
            (not (tail(uhit) is None)) and
            al_truthy(xa_uq_any_nonnull_p(head(tail(uhit))))):
            raise RuntimeError(("Uniqueness error: function callable by name from the host cannot declare unique (!) parameters: " + (head(names) + " (host-provided arguments are shared; use def- for helpers that take unique parameters)")))
        else:
            return xa_jit_export_uniq_loop(tail(names), utbl)

# JIT / sandbox units are entered by NAME (xa-jit-call, xa-jit-sandbox*), which bypasses the first-class-use
# check of the uniqueness checker. Entry functions receive host-owned (shared) arguments, so FBIP in-place
# updates on a "!" entry parameter would write into host objects. The resolvable names are exactly
# xa-host-export-names-for (the (export ...) set, else every non-def- function, minus imported-module functions with
# unique params, which the host cannot resolve), so reject unique params on the remaining names.
def xa_check_jit_export_uniq(mod):
    _ok = xa_jit_export_uniq_loop(xa_host_export_names_for(mod), xa_cmod_utbl(mod))
    return mod

# Emit `(name-ptr, closure-ptr, arity)` triples for `xa_exports_table` without a trailing terminator.
def xa_emit_data_exports_body(names, mod, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        arity = nth(1, frec)
        clbl = xa_clo_lbl_of(fid, fname, mod)
        elbl = xa_obj_sym("xen_", fid, mod)
        return xa_asm(
            acc,
            quad_label(elbl),
            quad_label(clbl),
            quad_data(arity),
            xa_emit_data_exports_body(tail(names), mod)
        )

# Emit the three-qword zero terminator closing an exports or profiling table.
def xa_emit_exports_term_onto(acc):
    return xa_asm(acc, quad_data(0), quad_data(0), quad_data(0))

# Emit the 24-byte exports terminator carrying the in-bounds `BTBL` sentinel (`1112817986`) in its second qword.
def xa_emit_exports_btbl_term_onto(acc):
    return xa_asm(acc, quad_data(0), quad_data(1112817986), quad_data(0))

# Parse an unsigned decimal integer from `s` starting at `i` until delimiter byte `end-ch`, returning `nil` on mismatch.
def xa_parse_uint_until(s, i, n, end_ch, acc, got_p):
    if (i >= n):
        return None
    else:
        c = al_at(s, i)
        if al_equal(c, end_ch):
            if al_truthy(got_p):
                return acc
            else:
                return None
        elif ((c >= 48) and (c <= 57)):
            return xa_parse_uint_until(s, al_wrap((i + 1)), n, end_ch, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))), True)
        else:
            return None

# Advance `i` past contiguous ASCII decimal digits in `s` up to `n`.
def xa_skip_digits(s, i, n):
    if ((i < n) and al_truthy((lambda c: (al_bool((c >= 48)) and al_bool((c <= 57))))(al_at(s, i)))):
        return xa_skip_digits(s, al_wrap((i + 1)), n)
    else:
        return i

# Skip an optional parallel-chunk prefix `_c<digits>_` starting at `pos` in `lbl`, returning the index after it.
def xa_skip_chunk_pfx(lbl, pos, n):
    if ((al_wrap((n - pos)) >= 4) and al_truthy(string_eq_at(lbl, pos, "_c"))):
        p = xa_skip_digits(lbl, al_wrap((pos + 2)), n)
        if ((p > al_wrap((pos + 2))) and (p < n) and al_num_eq(al_at(lbl, p), 95)):
            return al_wrap((p + 1))
        else:
            return pos
    else:
        return pos

# Extract the owning function id encoded in a lifted-lambda closure label (`<objpfx>[_c<k>_]xclo_lam_f<fid>_*`), or `nil`.
def xa_parse_lam_btbl_fid(lbl, objpfx):
    pl = al_len(objpfx)
    n = al_len(lbl)
    if ((n >= al_wrap((pl + 12))) and (al_num_eq(pl, 0) or al_truthy(string_eq_at(lbl, 0, objpfx)))):
        p = xa_skip_chunk_pfx(lbl, pl, n)
        if ((al_wrap((n - p)) >= 12) and al_truthy(string_eq_at(lbl, p, "xclo_lam_f"))):
            return xa_parse_uint_until(lbl, al_wrap((p + 10)), n, 95, 0, None)
        else:
            return None
    else:
        return None

# Emit `BTBL` entries mapping lifted-lambda closure labels to their owning function's name symbol,
# plus a `name = 0` barrier entry before trailing top-level lambdas in non-XAO builds.
def xa_emit_data_lam_btbl_loop(items, mod, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        if (pairp(it) and al_equal(head(it), 0) and pairp(tail(it)) and stringp(nth(1, it))):
            clbl = nth(1, it)
            if al_equal(clbl, "xa_bt_top_bar_mark"):
                return xa_asm(
                    acc,
                    quad_data(1),
                    quad_data(0),
                    quad_label("xa_bt_top_bar"),
                    xa_emit_data_lam_btbl_loop(tail(items), mod)
                )
            else:
                fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod))
                if (fid is None):
                    return xa_emit_data_lam_btbl_loop(tail(items), mod, acc)
                else:
                    elbl = xa_obj_sym("xen_", fid, mod)
                    return xa_asm(
                        acc,
                        quad_label(elbl),
                        quad_label(clbl),
                        quad_data(0),
                        xa_emit_data_lam_btbl_loop(tail(items), mod)
                    )
        else:
            return xa_emit_data_lam_btbl_loop(tail(items), mod, acc)

# Emit `(name-ptr, call-count, cycle-total)` profiling table entries (`xpc_*_c`/`xpc_*_t`) for every module function.
def xa_emit_data_prof_loop(names, mod, acc):
    if (names is None):
        return xa_emit_exports_term_onto(acc)
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        elbl = xa_obj_sym("xen_", fid, mod)
        clbl = xa_cat3("xpc_", str(fid), "_c")
        tlbl = xa_cat3("xpc_", str(fid), "_t")
        return xa_asm(
            acc,
            quad_label(elbl),
            label(clbl),
            quad_data(0),
            label(tlbl),
            quad_data(0),
            xa_emit_data_prof_loop(tail(names), mod)
        )

# Emit the aligned `xa_prof_table` symbol (empty single-zero word when `--profile` is disabled).
def xa_emit_data_prof_table(mod, acc):
    b0 = xa_asm(acc, align8())
    b1 = xa_asm(b0, label("xa_prof_table"))
    if (xa_cmod_xcmprof(mod) is None):
        return xa_asm(b1, quad_data(0))
    else:
        return xa_emit_data_prof_loop(xa_cmod_xcmfunord(mod), mod, b1)

# Read whole literal qword records; a relocation or any other directive ends the run.
def xa_air_pool_qwords(xs, words):
    if (pairp(xs) and al_eq(caar(xs), 46) and numberp(head(tail(head(xs))))):
        return xa_air_pool_qwords(tail(xs), cons(head(tail(head(xs))), words))
    else:
        return cons(words, xs)

# Compare full payloads after the first-word lookup: distinct tables can share the same first word.
def xa_air_pool_qwords_find(words, bucket):
    if (bucket is None):
        return None
    elif al_equal(words, caar(bucket)):
        return cdar(bucket)
    else:
        return xa_air_pool_qwords_find(words, tail(bucket))

# Move one already-validated literal run onto the reversed output.
def xa_air_pool_qwords_copy(xs, end, acc):
    if al_eq(xs, end):
        return acc
    else:
        return xa_air_pool_qwords_copy(tail(xs), end, cons(head(xs), acc))

# Pool large backend-generated numeric constants, leaving addresses, strings, boxed data and mutable globals alone.
# Both native backends emit an align8/xb*_dr_ label/qword run for an address of an immutable raw data literal.
def xa_air_pool_raw_data_loop(xs, table, aliases, acc):
    if (xs is None):
        return cons(aliases, acc)
    else:
        f = head(xs)
        lab = head(tail(xs))
        nm = (head(tail(lab)) if al_eq(head(lab), 0) else None)
        body = tail(tail(xs))
        if (al_eq(head(f), 50) and
            stringp(nm) and
            (al_truthy(string_eq_at(nm, 0, "xbx_dr_")) or al_truthy(string_eq_at(nm, 0, "xba_dr_"))) and
            al_eq(caar(body), 46)):
            run = xa_air_pool_qwords(body, None)
            words = head(run)
            rest = tail(run)
            acc1 = cons(lab, cons(f, acc))
            if ((xa_list_len(words) >= 16) and
                ((rest is None) or al_eq(caar(rest), 50) or al_eq(caar(rest), 0))):
                key = head(tail(head(body)))
                bucket = table.get(key)
                canon = xa_air_pool_qwords_find(words, bucket)
                if (canon is None):
                    return xa_air_pool_raw_data_loop(rest, map_put(table, key, cons(cons(words, nm), bucket)), aliases, xa_air_pool_qwords_copy(body, rest, acc1))
                else:
                    return xa_air_pool_raw_data_loop(rest, table, map_put(aliases, canon, cons(lab, aliases.get(canon))), cons(f, acc))
            else:
                return xa_air_pool_raw_data_loop(rest, table, aliases, xa_air_pool_qwords_copy(body, rest, acc1))
        else:
            return xa_air_pool_raw_data_loop(tail(xs), table, aliases, cons(f, acc))

# Bind every original relocation target at its canonical payload. Put aliases before the canonical label so the
# canonical symbol still spans the full record in object symbol tables.
def xa_air_pool_raw_data_aliases(xs, aliases, acc):
    if (xs is None):
        return acc
    else:
        f = head(xs)
        more = (aliases.get(head(tail(f))) if al_eq(head(f), 0) else None)
        return xa_air_pool_raw_data_aliases(tail(xs), aliases, xa_rev_prepend(more, cons(f, acc)))

# Convert reversed data IR to forward order, sharing raw runtime constants without changing code or relocations.
def xa_air_pool_raw_data(xs):
    fwd = reverse(xs)
    r = xa_air_pool_raw_data_loop(fwd, {}, {}, None)
    aliases = head(r)
    if al_num_eq(al_len(aliases), 0):
        return fwd
    else:
        return xa_air_pool_raw_data_aliases(tail(r), aliases, None)

# Assemble user data, optionally pooling native constants and appending the native backtrace extension.
def xa_build_user_data_opts(mod, pool_p, btbl_p):
    rbigs = reverse(xa_cmod_xcmbigord(mod))
    rsyms = reverse(xa_cmod_xcmsymord(mod))
    d0 = xa_asm(None, label("xa_user_globals_start"))
    d1 = xa_asm(d0, label("xa_const_globals_start"))
    d2 = xa_emit_data_bigslots(rbigs, mod, d1)
    d3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod)), mod, d2)
    d4 = xa_emit_data_symslots(rsyms, mod, d3)
    d4b = xa_asm(d4, label("xa_const_globals_end"))
    d4c = xa_asm(d4b, label("xa_mut_globals_start"))
    d4d = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod)), mod, d4c)
    d4e = xa_asm(d4d, label("xa_mut_globals_end"))
    d5 = xa_asm(d4e, label("xa_user_globals_end"))
    d6 = xa_emit_data_symstrs(rsyms, mod, d5)
    d7 = xa_emit_data_bigstrs(rbigs, mod, d6)
    d8 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod)), mod, d7)
    d8b = xa_rev_prepend(
        (
            xa_air_pool_raw_data(xa_cmod_xcmdata(mod))
            if al_truthy(pool_p)
            else reverse(xa_cmod_xcmdata(mod))
        ),
        d8
    )
    d9 = xa_emit_data_fnclos(xa_cmod_xcmfunord(mod), mod, d8b)
    d10 = xa_asm(d9, label("xa_exports_table"))
    d11 = xa_emit_data_exports_body(xa_host_export_names_for(mod), mod, d10)
    d12 = (xa_emit_data_btbl(mod, d11) if al_truthy(btbl_p) else d11)
    __th_1 = d12
    __th_2 = xa_emit_exports_term_onto(__th_1)
    __th_3 = xa_emit_data_prof_table(mod, __th_2)
    return reverse(__th_3)

# Append the metadata used to symbolize native return addresses, after the public export entries.
def xa_emit_data_btbl(mod, acc):
    __th_1 = acc
    __th_2 = xa_emit_exports_btbl_term_onto(__th_1)
    __th_3 = xa_emit_data_exports_body(xa_cmod_xcmfunord(mod), mod, __th_2)
    return xa_emit_data_lam_btbl_loop(xa_cmod_xcmdata(mod), mod, __th_3)

# Preserve the original data layout for JIT and other emitters not using the portable AOT constant pool.
def xa_build_user_data(mod):
    return xa_build_user_data_opts(mod, None, True)

# Emit static function name C-strings (`xen_*`) and closures (`xclo_*`) only for labels present in `live-m`.
# local
def xa_emit_data_fnclos_live(names, mod, live_m, acc):
    if (names is None):
        return acc
    else:
        fname = head(names)
        frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod)))
        fid = head(frec)
        arity = nth(1, frec)
        flbl = xa_fn_lbl_of(fid, fname, mod)
        clbl = xa_clo_lbl_of(fid, fname, mod)
        elbl = xa_obj_sym("xen_", fid, mod)
        a1 = (xa_rt_data_cstr(elbl, fname, acc) if al_truthy(xa_sb_has_p(elbl, live_m)) else acc)
        a2 = (xa_rt_data_bclo(clbl, flbl, arity, a1) if al_truthy(xa_sb_has_p(clbl, live_m)) else a1)
        return xa_emit_data_fnclos_live(tail(names), mod, live_m, a2)

# Select pooling only for native AOT finalization; code and labels have all been collected at this point.
def xa_build_user_data_pooled(mod):
    return xa_build_user_data_opts(mod, True, True)

# Filter a list of function names to those present in `kept-fns`, preserving order.
# local
def xa_filter_kept_fnames(names, kept_fns, acc):
    if (names is None):
        return reverse(acc)
    else:
        nm = head(names)
        return xa_filter_kept_fnames(tail(names), kept_fns, (acc if (kept_fns.get(nm) is None) else cons(nm, acc)))

# Build a map of emitted `xen_<fid>` labels for all function names in `names`.
# local
def xa_build_xen_set(names, mod, m):
    if (names is None):
        return m
    else:
        frec = tail(xa_sb_get(head(names), xa_cmod_xcmfuns(mod)))
        elbl = xa_obj_sym("xen_", head(frec), mod)
        return xa_build_xen_set(tail(names), mod, xa_sb_put(elbl, True, m))

# Emit lifted-lambda `BTBL` entries strictly when their owning `xen_<fid>` symbol exists in `xen-set`.
# local
def xa_emit_data_lam_btbl_live(items, mod, xen_set, acc):
    if (items is None):
        return acc
    else:
        it = head(items)
        if (pairp(it) and al_equal(head(it), 0) and pairp(tail(it)) and stringp(nth(1, it))):
            clbl = nth(1, it)
            if al_equal(clbl, "xa_bt_top_bar_mark"):
                return xa_asm(
                    acc,
                    quad_data(1),
                    quad_data(0),
                    quad_label("xa_bt_top_bar"),
                    xa_emit_data_lam_btbl_live(tail(items), mod, xen_set)
                )
            else:
                fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod))
                if (fid is None):
                    return xa_emit_data_lam_btbl_live(tail(items), mod, xen_set, acc)
                else:
                    elbl = xa_obj_sym("xen_", fid, mod)
                    if (not al_truthy(xa_sb_has_p(elbl, xen_set))):
                        return xa_emit_data_lam_btbl_live(tail(items), mod, xen_set, acc)
                    else:
                        return xa_asm(
                            acc,
                            quad_label(elbl),
                            quad_label(clbl),
                            quad_data(0),
                            xa_emit_data_lam_btbl_live(tail(items), mod, xen_set)
                        )
        else:
            return xa_emit_data_lam_btbl_live(tail(items), mod, xen_set, acc)

# Drop dead 7-item `xa-rt-data-bclo` static closure records (`align8, label, qdata 10272, qlabel flbl, ...`)
# from forward `xcmdata` whose `flbl` was shaken out of `kept-flbls`.
# local
def xa_filter_xcmdata_bclo_fwd(xs, kept_flbls, acc):
    if (xs is None):
        return acc
    else:
        e0 = head(xs)
        r1 = tail(xs)
        r2 = (tail(r1) if pairp(r1) else None)
        r3 = (tail(r2) if pairp(r2) else None)
        r4 = (tail(r3) if pairp(r3) else None)
        r5 = (tail(r4) if pairp(r4) else None)
        r6 = (tail(r5) if pairp(r5) else None)
        drop_p = (
            pairp(r6) and
            (
                pairp(e0) and
                (
                    al_equal(head(e0), 50) and
                    (
                        pairp(head(r1)) and
                        (
                            al_equal(head(head(r1)), 0) and
                            (
                                pairp(head(r2)) and
                                (
                                    al_equal(head(head(r2)), 46) and
                                    (
                                        al_equal(nth(1, head(r2)), 10272) and
                                        (
                                            pairp(head(r3)) and
                                            (
                                                al_equal(head(head(r3)), 47) and
                                                (
                                                    stringp(nth(1, head(r3))) and
                                                    al_bool((not al_truthy(xa_sb_has_p(nth(1, head(r3)), kept_flbls))))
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
        if al_truthy(drop_p):
            return xa_filter_xcmdata_bclo_fwd(tail(r6), kept_flbls, acc)
        else:
            return xa_filter_xcmdata_bclo_fwd(r1, kept_flbls, cons(e0, acc))

# Filter reversed `xcmdata` to drop dead lambda closure records whose target `flbl` is absent from `kept-flbls`.
def xa_filter_xcmdata_live(xcmdata, kept_flbls):
    if (kept_flbls is None):
        return xcmdata
    else:
        return xa_filter_xcmdata_bclo_fwd(reverse(xcmdata), kept_flbls, None)

# Pooled user data shaking dead functions (`kept-fns`) out of `xen_*`, `xclo_*`, `xa_exports_table`, and `BTBL`,
# while keeping complete backtrace symbolization for every live function when `xa_exports_table` is referenced.
def xa_build_user_data_shaken_fns(mod, live_m, kept_fns, kept_flbls):
    xdat = xa_filter_xcmdata_live(xa_cmod_xcmdata(mod), kept_flbls)
    mod2 = (mod if (kept_flbls is None) else xa_cmod_upd(mod, _data, xdat))
    if ((live_m is None) or (not al_truthy(xa_sb_has_p("xa_exports_table", live_m)))):
        return xa_build_user_data_shaken(mod2, live_m)
    elif (kept_fns is None):
        return xa_build_user_data_opts(mod2, True, True)
    else:
        kept_ord = xa_filter_kept_fnames(xa_cmod_xcmfunord(mod2), kept_fns, None)
        kept_exps = xa_filter_kept_fnames(xa_host_export_names_for(mod2), kept_fns, None)
        xen_set = xa_build_xen_set(kept_ord, mod2, {})
        rbigs = reverse(xa_cmod_xcmbigord(mod2))
        rsyms = reverse(xa_cmod_xcmsymord(mod2))
        d0 = xa_asm(None, label("xa_user_globals_start"))
        d1 = xa_asm(d0, label("xa_const_globals_start"))
        d2 = xa_emit_data_bigslots(rbigs, mod2, d1)
        d3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod2)), mod2, d2)
        d4 = xa_emit_data_symslots(rsyms, mod2, d3)
        d4b = xa_asm(d4, label("xa_const_globals_end"))
        d4c = xa_asm(d4b, label("xa_mut_globals_start"))
        d4d = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod2)), mod2, d4c)
        d4e = xa_asm(d4d, label("xa_mut_globals_end"))
        d5 = xa_asm(d4e, label("xa_user_globals_end"))
        d6 = xa_emit_data_symstrs(rsyms, mod2, d5)
        d7 = xa_emit_data_bigstrs(rbigs, mod2, d6)
        d8 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod2)), mod2, d7)
        d8b = xa_rev_prepend(xa_air_pool_raw_data(xdat), d8)
        d9 = xa_emit_data_fnclos(kept_ord, mod2, d8b)
        d10 = xa_asm(d9, label("xa_exports_table"))
        d11 = xa_emit_data_exports_body(kept_exps, mod2, d10)
        d12 = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        xa_emit_exports_term_onto(__th_4)
                                )(xa_emit_data_lam_btbl_live(xdat, mod2, xen_set, __th_3))
                        )(xa_emit_data_exports_body(kept_ord, mod2, __th_2))
                )(xa_emit_exports_btbl_term_onto(__th_1))
        )(d11)
        d13 = (xa_emit_data_prof_table(mod2, d12) if al_truthy(xa_sb_has_p("xa_prof_table", live_m)) else d12)
        return reverse(d13)

# Pooled user data shaking dead `xa_exports_table`, `btbl`, `xen_*`, `xclo_*`, and `xa_prof_table` when unreferenced.
def xa_build_user_data_shaken(mod, live_m):
    if ((live_m is None) or al_truthy(xa_sb_has_p("xa_exports_table", live_m))):
        return xa_build_user_data_opts(mod, True, True)
    else:
        rbigs = reverse(xa_cmod_xcmbigord(mod))
        rsyms = reverse(xa_cmod_xcmsymord(mod))
        d0 = xa_asm(None, label("xa_user_globals_start"))
        d1 = xa_asm(d0, label("xa_const_globals_start"))
        d2 = xa_emit_data_bigslots(rbigs, mod, d1)
        d3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod)), mod, d2)
        d4 = xa_emit_data_symslots(rsyms, mod, d3)
        d4b = xa_asm(d4, label("xa_const_globals_end"))
        d4c = xa_asm(d4b, label("xa_mut_globals_start"))
        d4d = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod)), mod, d4c)
        d4e = xa_asm(d4d, label("xa_mut_globals_end"))
        d5 = xa_asm(d4e, label("xa_user_globals_end"))
        d6 = xa_emit_data_symstrs(rsyms, mod, d5)
        d7 = xa_emit_data_bigstrs(rbigs, mod, d6)
        d8 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod)), mod, d7)
        d8b = xa_rev_prepend(xa_air_pool_raw_data(xa_cmod_xcmdata(mod)), d8)
        d9 = xa_emit_data_fnclos_live(xa_cmod_xcmfunord(mod), mod, live_m, d8b)
        d10 = (xa_emit_data_prof_table(mod, d9) if al_truthy(xa_sb_has_p("xa_prof_table", live_m)) else d9)
        return reverse(d10)

# Run either `-O2` or standard `-O1` IR peephole optimization on a function's instruction list.
def xa_peephole_for_mod(insts, mod):
    if al_truthy(xa_cmod_o2_p(mod)):
        return xa_peephole_o2(insts)
    else:
        return xa_peephole(insts)

# Split a list into its first `k` elements and remaining tail for parallel chunk partitioning.
def xa_take_drop(xs, k, acc):
    if ((k <= 0) or (xs is None)):
        return cons(reverse(acc), xs)
    else:
        return xa_take_drop(tail(xs), (k - 1), cons(head(xs), acc))

# Fast-clear the module's code buffer (`car`) without rebuilding the outer `cmod` tuple during parallel chunk compilation.
def xa_par_reset_code(mod):
    return cons(None, tail(mod))

# Extract string-named label definitions and chunk-relative offsets from a compiled instruction sequence.
def xa_par_collect_str_defs(insts, tbl, acc):
    if (insts is None):
        return acc
    else:
        ins = head(insts)
        if al_num_eq(head(ins), 0):
            lbl = nth(1, ins)
            if stringp(lbl):
                addr = xa_sb_get_val(lbl, tbl)
                if (addr is None):
                    return xa_par_collect_str_defs(tail(insts), tbl, acc)
                else:
                    return xa_par_collect_str_defs(tail(insts), tbl, cons(cons(lbl, addr), acc))
            else:
                return xa_par_collect_str_defs(tail(insts), tbl, acc)
        else:
            return xa_par_collect_str_defs(tail(insts), tbl, acc)

# Stream one numeric worker function and collect named definitions from its layout events, not a third IR walk.
def xa_par_stream_fn(insts0, sst, sdefs):
    insts = xa_x64_compact_tc_stores(insts0)
    pos = head(sst)
    gtbl = nth(1, sst)
    acc = nth(2, sst)
    p1 = xa_stream_pass1_align_fn(insts, pos, 0, None, 0)
    if (p1 is None):
        out = xa_stream_add_fn_ir(insts, 0, sst)
        return cons(out, xa_par_collect_str_defs(insts, nth(1, out), sdefs))
    else:
        nlbls = nth(3, p1)
        if al_num_eq(nlbls, 0):
            return cons([head(p1), gtbl, xa_stream_fn_pass2_loop(insts, pos, gtbl, None, None, acc)], sdefs)
        else:
            evts = reverse(nth(2, p1))
            usemap = al_bool((nlbls > 8))
            ltbl = ({} if al_truthy(usemap) else None)
            lay = (
                (
                    lambda tbla:
                        (
                            lambda rel:
                                cons(al_wrap((head(rel) + nth(1, p1))), tail(rel))
                        )(xa_relax_fn_events(evts, pos, 0, tbla, usemap, gtbl, ltbl, None))
                )((xa_build_tbla_map(evts, {}) if al_truthy(usemap) else xa_build_tbla_alist(evts, None)))
                if al_truthy(nth(4, p1))
                else (
                    lambda tp:
                        [head(p1), head(tp), tail(tp), None]
                )(xa_apply_evts_nobr(evts, 0, usemap, gtbl, ltbl))
            )
            g1 = nth(1, lay)
            a1 = xa_stream_fn_pass2_loop(insts, pos, g1, nth(2, lay), nth(3, lay), acc)
            return cons([head(lay), g1, a1], xa_par_add_event_defs(evts, g1, sdefs))

# Export only named labels, in reverse definition order matching the worker's original IR walk.
def xa_par_add_event_defs(evts, tbl, acc):
    if (evts is None):
        return acc
    else:
        ev = head(evts)
        if (pairp(ev) and al_num_eq((head(ev) & 63), 0)):
            lbl = tail(tail(ev))
            if stringp(lbl):
                return xa_par_add_event_defs(tail(evts), tbl, cons(cons(lbl, tbl.get(lbl)), acc))
            else:
                return xa_par_add_event_defs(tail(evts), tbl, acc)
        else:
            return xa_par_add_event_defs(tail(evts), tbl, acc)

# Pack bytes `[lo, hi)` (`1 <= hi - lo <= 6`) of `s` little-endian into a fixnum code chunk (`len` in bits 56..63).
# local
def xa_par_pack_str_word(s, lo, hi, shift, acc):
    if (lo >= hi):
        return acc
    else:
        return xa_par_pack_str_word(s, al_wrap((lo + 1)), hi, al_wrap((shift + 8)), (acc | al_wrap((al_at(s, lo) << (shift & 63)))))

# Count total packed `i64-vec` words in reversed code accumulator `cacc` with zero allocations.
# local
def xa_par_count_cacc(cacc, acc: int) -> int:
    if (cacc is None):
        return acc
    else:
        el = head(cacc)
        return xa_par_count_cacc(tail(cacc), al_wrap((acc + (al_wrap((al_wrap((al_len(el) + 5)) // 6)) if stringp(el) else 1))))

# Fill `!i64-vec` `out` in reverse from `dst` downward for string bytes `[0, pos)` of `s`, then resume `xa-par-fill-cacc`.
# local
# !unique: out: !i64-vec
def xa_par_fill_str(s, pos: int, cacc, rev_idx: int, dst: int, out: list[int], rels_fwd):
    if (pos <= 0):
        return xa_par_fill_cacc(cacc, rev_idx, dst, out, rels_fwd)
    else:
        k = (6 if (pos >= 6) else pos)
        lo = al_wrap((pos - k))
        w = xa_par_pack_str_word(s, lo, pos, 0, al_wrap((k << 56)))
        return xa_par_fill_str(s, lo, cacc, al_wrap((rev_idx + 1)), al_wrap((dst - 1)), i64_vec_set(out, dst, w), rels_fwd)

# Fill `!i64-vec` `out` in place from `dst` downward while collecting indexed relocations in `rels-fwd`.
# local
# !unique: out: !i64-vec
def xa_par_fill_cacc(cacc, rev_idx: int, dst: int, out: list[int], rels_fwd):
    if (cacc is None):
        return [rev_idx, out, rels_fwd]
    else:
        el = head(cacc)
        if pairp(el):
            return xa_par_fill_cacc(tail(cacc), al_wrap((rev_idx + 1)), al_wrap((dst - 1)), out, cons(cons(rev_idx, el), rels_fwd))
        elif stringp(el):
            return xa_par_fill_str(el, al_len(el), tail(cacc), rev_idx, dst, out, rels_fwd)
        else:
            return xa_par_fill_cacc(tail(cacc), al_wrap((rev_idx + 1)), al_wrap((dst - 1)), i64_vec_set(out, dst, el), rels_fwd)

