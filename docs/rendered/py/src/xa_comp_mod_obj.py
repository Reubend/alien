# [Alien pure view (python) | 213 fns, 0 structs | 24 effectful]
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

# Parse a dotted major.minor[.patch] Apple version string into packed Mach-O LC_BUILD_VERSION u32 (0 if nil/empty).
def xa_obj_parse_ver_parts(s, i, n, cur, parts):
    if (i >= n):
        return reverse(cons(cur, parts))
    else:
        c = al_at(s, i)
        if al_num_eq(c, 46):
            return xa_obj_parse_ver_parts(s, al_wrap((i + 1)), n, 0, cons(cur, parts))
        else:
            return xa_obj_parse_ver_parts(s, al_wrap((i + 1)), n, al_wrap((al_wrap((cur * 10)) + al_wrap((c - 48)))), parts)

# Convert an optional version string ("14.0" / "17.2.1") or integer into Mach-O packed u32 version.
def xa_obj_parse_ver(v):
    if (v is None):
        return 0
    elif numberp(v):
        return v
    elif ((not stringp(v)) or al_num_eq(al_len(v), 0)):
        return 0
    else:
        ps = xa_obj_parse_ver_parts(v, 0, al_len(v), 0, None)
        maj = (head(ps) if pairp(ps) else 0)
        min_2 = (head(tail(ps)) if (pairp(ps) and pairp(tail(ps))) else 0)
        pat = (head(tail(tail(ps))) if (pairp(ps) and pairp(tail(ps)) and pairp(tail(tail(ps)))) else 0)
        return xa_macho_pack_ver(maj, min_2, pat)

# Extract lowercased alien-fn names from export-c declarations so tree-shaking retains all C-exported roots.
def xa_obj_export_fn_names(exps, acc):
    if (exps is None):
        return reverse(acc)
    else:
        afn = string_downcase(str(xa_ffi_exp_alien_fn(head(exps))))
        return xa_obj_export_fn_names(tail(exps), cons(afn, acc))

# Extract C symbol names from export-c declarations for object-file global symbol table export.
def xa_obj_export_c_syms(exps, acc):
    if (exps is None):
        return reverse(acc)
    else:
        return xa_obj_export_c_syms(tail(exps), cons(xa_ffi_exp_c_sym(head(exps)), acc))

# Extract lowercased Alien function names from static ffi-callback descriptors for tree-shaker rooting.
def xa_obj_cb_fn_names(cbs, acc):
    if (cbs is None):
        return reverse(acc)
    else:
        afn = string_downcase(str(nth(1, head(cbs))))
        return xa_obj_cb_fn_names(tail(cbs), cons(afn, acc))

# Prepare a cmod for multi-target --out-obj compilation with mt-opts attached and export-c, callback, and
# standalone C-main entry (`xa-cli-main`/`main` outside --lib) roots preserved; `&rest` calls are normalized before the
# `-O2` arity precheck and the `apply` proper-list guard prelude is kept, exactly as in `xa-air-prep-cmod-head`.
# !caps: (!jit !try)
def xa_air_prep_cmod_mt(forms, caps_str, shk, o2, contracts, tc_mode, mt_opts):
    return xa_air_prep_cmod_mt_stash(forms, caps_str, shk, o2, contracts, tc_mode, mt_opts, None)

# `xa-air-prep-cmod-mt` with `allow-stash` admitting the host actor stash ops (`__xa_recv_stash_take` /
# `__xa_recv_stash_put`) like `xa-compile-air-m4b-elf-eval`, for the trusted `tools/xa_eval_ext.aln` evaluator object.
# !caps: (!jit !try)
def xa_air_prep_cmod_mt_stash(forms, caps_str, shk, o2, contracts, tc_mode, mt_opts, allow_stash):
    cspec = xa_parse_caps_spec(caps_str)
    cflags0 = ([contracts, cspec, None, None] if (al_truthy(contracts) or (not (cspec is None))) else None)
    strict_tc = al_eq(tc_mode, sym("strict"))
    no_tc = (al_bool((not al_truthy(strict_tc))) and al_bool((not (tc_mode is None))))
    cflags1 = xa_cflags_with_tc(cflags0, no_tc, strict_tc)
    cflags = xa_cflags_with_mt(cflags1, mt_opts)
    upm = xa_expand_user_macros_pm(forms, allow_stash, None)
    uforms = head(upm)
    has_user_std = al_bool((not (xa_prep_user_std_defs(uforms, None) is None)))
    hmask = xa_air_needed_hook_mask(uforms, True, has_user_std)
    needs_plp = xa_air_rest_apply_plp_p(uforms)
    need_embed = (
        has_user_std
        if al_truthy(has_user_std)
        else (needs_plp if al_truthy(needs_plp) else al_bool((not al_num_eq((hmask & 96), 0))))
    )
    pforms = xa_mod_localize_gen_privs(xa_prep_forms_opts(uforms, need_embed, allow_stash), tail(upm))
    std_roots0a = xa_air_std_roots(True, (0 if al_truthy(shk) else hmask), None)
    std_roots0 = (cons("xa-std-proper-list-p", std_roots0a) if al_truthy(needs_plp) else std_roots0a)
    mod0a = xa_cmod_new()
    xcmo2 = [o2, None, None, cflags]
    mod0 = xa_cmod_upd(mod0a, _prof, None, _pure, True, _o2, xcmo2)
    mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(pforms, mod0))
    ffi = xa_cmod_ffi(mod1)
    exps = (tail(ffi) if pairp(ffi) else None)
    cbs = xa_ffi_collect_callbacks(mod1)
    exp_roots = xa_obj_export_fn_names(exps, None)
    cb_roots = xa_obj_cb_fn_names(cbs, None)
    ent_roots = (["xa-cli-main", "main"] if (pairp(mt_opts) and (nth(2, mt_opts) is None)) else None)
    std_roots = xa_append_fast(ent_roots, xa_append_fast(cb_roots, xa_append_fast(exp_roots, std_roots0)))
    mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, al_bool((shk is None))))
    mod1s = xa_air_shake_mod(mod1u, shk, std_roots, has_user_std)
    _dead = xa_air_check_dropped_user_fns(mod1u, mod1s)
    mod1c = xa_check_caps_mod(
        (
            mod1s
            if ((shk is None) or (xa_cmod_caps(mod1s) is None))
            else xa_check_fn_caps_mod(mod1s, True)
        )
    )
    mres0 = (
        xa_o2_mres_build(xa_cmod_xcmfunord(mod1c), xa_cmod_xcmfuns(mod1c), None)
        if al_truthy(o2)
        else None
    )
    prety = (xa_o2_precheck_types_with(mod1c, mres0) if al_truthy(o2) else None)
    return xa_trace_cache_retcounts(head(xa_nte_stage(mod1c, mres0, o2, al_bool((not (prety is None))), None)))

# Build the extra runtime root list required by --out-obj (--lib lifecycle, FFI marshalers, PAL, and main init).
# BigInt literals and quoted constants (xa_init_program decodes them with rt_cstr_to_num / rt_w2p_alloc_vec_nil)
# add their roots in xa-obj-rt-roots-for. When `exact-ffi-p` is true (compact `--lib`), FFI marshalers are scanned
# directly from `exp-ir`/`cb-ir`/`u-irs` instead of rooting all 18 marshalers unconditionally.
def xa_obj_rt_extra_roots(lib_p, has_ffi_p, bclo_flbls):
    return xa_obj_rt_extra_roots_opts(lib_p, has_ffi_p, None, bclo_flbls)

# Option-taking core of `xa-obj-rt-extra-roots`: when `exact-ffi-p` is true, omits dead GC/intern/arena/error roots
# and the bulk 18-entry FFI marshaler list (the caller supplies exact `rt_*` symbols scanned from emitted IR).
def xa_obj_rt_extra_roots_opts(lib_p, has_ffi_p, exact_ffi_p, bclo_flbls):
    base0 = (
        [
            "rt_err_arity",
            "rt_err_notfn",
            "rt_sb_stack_err",
            "rt_freeze_const_globals",
            "rt_pal_init_fsgsbase",
            "rt_pal_mmap_anon_raw",
            "rt_pal_munmap_raw",
            "rt_pal_stack_limit_raw",
            "rt_pal_futex_table_init",
            "rt_pal_futex_table_destroy",
            "rt_pal_exit"
        ]
        if al_truthy(exact_ffi_p)
        else [
            "rt_gc_run",
            "rt_alloc_slow",
            "rt_cons_slow",
            "rt_err_arity_clo",
            "rt_err_arity",
            "rt_err_notfn",
            "rt_err_not_vec",
            "rt_sb_stack_err",
            "rt_err_catch_depth",
            "rt_bad_ret",
            "rt_arena_unwind_to",
            "rt_arena_unwind_to_depth",
            "rt_freeze_const_globals",
            "rt_intern_buf",
            "rt_b_vec",
            "rt_rem_slot",
            "rt_pal_init_fsgsbase",
            "rt_pal_mmap_anon_raw",
            "rt_pal_munmap_raw",
            "rt_pal_stack_limit_raw",
            "rt_pal_futex_table_init",
            "rt_pal_futex_table_destroy",
            "rt_pal_exit"
        ]
    )
    ffi_roots = ([
        "rt_ffi_i64_to_val",
        "rt_ffi_u64_to_val",
        "rt_ffi_val_to_i64",
        "rt_ffi_val_to_u64",
        "rt_ffi_val_to_i32",
        "rt_ffi_val_to_u32",
        "rt_ffi_box_f64",
        "rt_ffi_val_to_f64",
        "rt_ffi_val_to_f32",
        "rt_ffi_val_to_bool",
        "rt_ffi_bool_to_val",
        "rt_ffi_cstr_to_val",
        "rt_ffi_cbytes_to_val",
        "rt_ffi_cmutbytes_to_val",
        "rt_ffi_val_to_cstr_buf",
        "rt_ffi_cleanup_unwind",
        "rt_ffi_cleanup_pop_one",
        "rt_ffi_set_last_err",
        "rt_ffi_clear_last_err",
        "rt_ffi_set_last_err_val"
    ] if (al_truthy(has_ffi_p) and (not al_truthy(exact_ffi_p))) else (["rt_ffi_cleanup_unwind"] if al_truthy(has_ffi_p) else None))
    mode_roots = (
        [
            "rt_lib_init",
            "rt_lib_attach_tc",
            "rt_lib_thread_detach",
            "rt_lib_shutdown",
            "rt_lib_last_error",
            "rt_lib_init_globals_on_tc",
            "rt_lib_tc_destroy",
            "rt_ffi_cleanup_unwind",
            "rt_ffi_set_last_err_val"
        ]
        if al_truthy(lib_p)
        else ["rt_init_main_tc"]
    )
    return xa_append_fast(bclo_flbls, xa_append_fast(mode_roots, xa_append_fast(ffi_roots, base0)))

# Extend the --out-obj runtime roots with the xa_init_program roots of xa-obj-init-rt-roots.
def xa_obj_rt_roots_for(cmod, lib_p, has_ffi_p, bclo_flbls):
    return xa_append_fast(xa_obj_init_rt_roots(cmod), xa_obj_rt_extra_roots(lib_p, has_ffi_p, bclo_flbls))

# Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs, `f64-p` (`t` on x86-64, `nil` on AArch64),
# and `qs-p` (when static pair quotes unpack lazily in `.bss` instead of calling `rt_b_cons` at startup).
# local
def xa_obj_rt_roots_for_opts_qs(cmod, lib_p, has_ffi_p, exact_ffi_p, f64_p, qs_p, ir_refs, bclo_flbls):
    return xa_append_fast(
        xa_obj_init_rt_roots_qs(cmod, f64_p, qs_p),
        xa_append_fast(ir_refs, xa_obj_rt_extra_roots_opts(lib_p, has_ffi_p, exact_ffi_p, bclo_flbls))
    )

# Option-taking `xa-obj-rt-roots-for` accepting exact scanned IR `rt_*` refs and `f64-p` (`t` on x86-64, `nil` on AArch64).
# local
def xa_obj_rt_roots_for_opts(cmod, lib_p, has_ffi_p, exact_ffi_p, f64_p, ir_refs, bclo_flbls):
    return xa_obj_rt_roots_for_opts_qs(cmod, lib_p, has_ffi_p, exact_ffi_p, f64_p, None, ir_refs, bclo_flbls)

# Build the set of legitimate external symbols of a relocatable object: every libc/libSystem symbol the runtime
# imports (PAL call-ext targets) plus the user's extern-c C symbols.
def xa_obj_allowed_exts(exts):
    m0 = xa_obj_str_set_loop(xa_air_rt_pal_import_names(), {})
    return xa_obj_str_set_loop(xa_obj_extern_c_syms(exts, None), m0)

# Target-aware xa-obj-allowed-exts: Windows objects also import the Win32 PAL symbols (kernel32 and friends) and the
# GetLastError/SetLastError pair the Win64 entry wrappers call to preserve the caller's last-error value.
def xa_obj_allowed_exts_td(exts, td):
    m = xa_obj_allowed_exts(exts)
    if ((not (td is None)) and al_truthy(xa_air_rt_target_windows_p(td))):
        return xa_obj_str_set_loop(cons("GetLastError", cons("SetLastError", xa_air_rt_pal_win_import_names())), m)
    else:
        return m

# Insert every string of xs into map m as a key mapped to t.
def xa_obj_str_set_loop(xs, m):
    if (xs is None):
        return m
    else:
        return xa_obj_str_set_loop(tail(xs), map_put(m, head(xs), True))

# Collect the C symbols of extern-c declarations.
def xa_obj_extern_c_syms(exts, acc):
    if (exts is None):
        return reverse(acc)
    else:
        return xa_obj_extern_c_syms(tail(exts), cons(xa_ffi_ext_c_sym(head(exts)), acc))

# Fail closed at compile time when an undefined reference is not a runtime import or user extern-c symbol: a
# missing internal rt_*/xa_* routine or label must never become an undefined import resolved by the host link.
def xa_obj_check_exts(ext_syms, allowed):
    if (ext_syms is None):
        return True
    elif (head(ext_syms) in allowed):
        return xa_obj_check_exts(tail(ext_syms), allowed)
    else:
        raise RuntimeError(("xa-compile-air-obj: unresolved internal symbol " + (str(head(ext_syms)) + " (not a runtime libc import or extern-c symbol)")))

# Reject extern-c C symbols that name a label defined inside the object: the call would bind to the internal
# routine with the C ABI instead of the foreign function.
def xa_obj_check_extern_collisions(exts, def_m):
    if (exts is None):
        return True
    elif (xa_ffi_ext_c_sym(head(exts)) in def_m):
        raise RuntimeError(("FFI error: extern-c symbol " + (xa_ffi_ext_c_sym(head(exts)) + " collides with an internal symbol of the compiled object")))
    else:
        return xa_obj_check_extern_collisions(tail(exts), def_m)

# Fail closed when an exported global name (export-c or lifecycle/main symbol, the keys of watch) is defined twice
# in a normalized x86-64 IR stream: an export colliding with an internal label would otherwise silently resolve to
# whichever definition the assembler saw last. Returns the updated seen map.
def xa_obj_x64_check_dup_labels(insts, watch, seen):
    if (insts is None):
        return seen
    else:
        ins = head(insts)
        if (pairp(ins) and al_num_eq(head(ins), 0) and (nth(1, ins) in watch)):
            lbl = nth(1, ins)
            if (lbl in seen):
                raise RuntimeError(("FFI error: exported symbol " + (str(lbl) + " collides with an internal symbol")))
            else:
                return xa_obj_x64_check_dup_labels(tail(insts), watch, map_put(seen, lbl, True))
        else:
            return xa_obj_x64_check_dup_labels(tail(insts), watch, seen)

# AArch64 twin of xa-obj-x64-check-dup-labels over `(lbl NAME)` code/data forms.
def xa_obj_a64_check_dup_labels(forms, watch, seen):
    if (forms is None):
        return seen
    else:
        f = head(forms)
        if (pairp(f) and al_eq(head(f), sym("lbl")) and (nth(1, f) in watch)):
            lbl = nth(1, f)
            if (lbl in seen):
                raise RuntimeError(("FFI error: exported symbol " + (str(lbl) + " collides with an internal symbol")))
            else:
                return xa_obj_a64_check_dup_labels(tail(forms), watch, map_put(seen, lbl, True))
        else:
            return xa_obj_a64_check_dup_labels(tail(forms), watch, seen)

# Insert the car of every (label . offset) pair (relocated .bss buffers) into map m as a key mapped to t.
def xa_obj_pair_key_set(pairs, m):
    if (pairs is None):
        return m
    else:
        return xa_obj_pair_key_set(tail(pairs), map_put(m, head(head(pairs)), True))

# Index every `(lbl NAME)` of an AArch64 code/data form list into map m.
def xa_obj_a64_label_set(forms, m):
    if (forms is None):
        return m
    else:
        f = head(forms)
        return xa_obj_a64_label_set(tail(forms), (map_put(m, nth(1, f), True) if (pairp(f) and al_eq(head(f), sym("lbl"))) else m))

# Drop `"rt_b_cons"` from a quote root list: static-quote DAGs unpack cons cells in `.bss` via `xa_qs_fix` instead.
# local
def xa_obj_drop_cons_root(rs, acc):
    if (rs is None):
        return reverse(acc)
    elif al_equal(head(rs), "rt_b_cons"):
        return xa_obj_drop_cons_root(tail(rs), acc)
    else:
        return xa_obj_drop_cons_root(tail(rs), cons(head(rs), acc))

# Partition `(qid . datum)` quotes into `(eager . static)` for lazy static-quote DAG root scanning.
# local
def xa_obj_split_qs_quos(quos, eager, static):
    if (quos is None):
        return cons(eager, static)
    else:
        ent = head(quos)
        if al_truthy(xa_qs_static_p(tail(ent))):
            return xa_obj_split_qs_quos(tail(quos), eager, cons(ent, static))
        else:
            return xa_obj_split_qs_quos(tail(quos), cons(ent, eager), static)

# Runtime roots `xa_init_program` needs beyond the user module when `qs-p` offloads static pair quotes to the `.bss`
# DAG: eager quotes keep all roots while static quotes keep only atom initializers (f64, BigInt, symbol).
# local
def xa_obj_init_rt_roots_qs(cmod, f64_p, qs_p):
    if (not al_truthy(qs_p)):
        return xa_obj_init_rt_roots_for(cmod, f64_p)
    else:
        r0 = (None if (xa_cmod_xcmbigord(cmod) is None) else ["rt_cstr_to_num"])
        sp = xa_obj_split_qs_quos(xa_cmod_xcmquos(cmod), None, None)
        r1 = xa_air_rt_scan_quos_roots(head(sp), f64_p, r0)
        sr = xa_obj_drop_cons_root(xa_air_rt_scan_quos_roots(tail(sp), f64_p, None), None)
        return xa_append_fast(sr, r1)

# Runtime roots `xa_init_program` needs beyond the user module: `rt_cstr_to_num` for BigInt literals plus only the
# exact initializer helpers required by quoted constants (`xa-air-rt-scan-quos-roots`).
def xa_obj_init_rt_roots_for(cmod, f64_p):
    r0 = (None if (xa_cmod_xcmbigord(cmod) is None) else ["rt_cstr_to_num"])
    return xa_air_rt_scan_quos_roots(xa_cmod_xcmquos(cmod), f64_p, r0)

# Default x86-64 wrapper for `xa-obj-init-rt-roots-for`.
def xa_obj_init_rt_roots(cmod):
    return xa_obj_init_rt_roots_for(cmod, True)

# Resolve an export-c alien-fn symbol to its mangled AIR function label from fn-lbl-map.
def xa_obj_resolve_fn_lbl(fname, fn_lbl_map):
    k = string_downcase(str(fname))
    hit = xa_sb_get(k, fn_lbl_map)
    if (hit is None):
        raise RuntimeError(("xa-compile-air-obj: export-c function label not found: " + k))
    else:
        return head(tail(hit))

# Pick standalone C main entry label ("xa-cli-main" or "main") from fn-lbl-map, or nil if none defined.
def xa_obj_pick_entry_lbl(fn_lbl_map):
    h1 = xa_sb_get("xa-cli-main", fn_lbl_map)
    if (not (h1 is None)):
        return head(tail(h1))
    else:
        h2 = xa_sb_get("main", fn_lbl_map)
        if (not (h2 is None)):
            return head(tail(h2))
        else:
            return None

# Compile a list of AIR-L functions to x86-64 peepholed IR lists for target descriptor td, threading cmod; checked
# builds re-check each peepholed function, since the post-emission check inside the backend precedes the peephole.
# local
def xa_obj_x64_compile_fns_td_loop(funcs, fn_lbl_map, data_map, cmod, ra_tgt, td, check_p, nogc, nhr_ctx, fpre, qs_p, acc):
    if (funcs is None):
        return cons(cmod, reverse(acc))
    else:
        res = (
            xa_be_x64_compile_fn_legalized(
                xa_be_x64_legalize_fpx(head(funcs), fpre, True),
                fn_lbl_map,
                data_map,
                cmod,
                None,
                check_p,
                ra_tgt,
                None,
                td,
                nogc,
                nhr_ctx,
                None
            )
            if al_truthy(fpre)
            else xa_be_x64_compile_fn_td_nhr(
                head(funcs),
                fn_lbl_map,
                data_map,
                cmod,
                None,
                check_p,
                ra_tgt,
                td,
                nogc,
                nhr_ctx
            )
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            pl = tail(res)
            new_mod = nth(1, pl)
            ir0 = xa_peephole_for_mod(nth(0, pl), new_mod)
            e = (
                xa_be_x64_final_ir_err(xa_air_fn_name(head(funcs)), ir0, nth(2, pl))
                if al_truthy(check_p)
                else None
            )
            qsl = (
                xa_qs_new_lbls(xa_cmod_xcmquos(new_mod), xa_cmod_xcmquos(cmod), new_mod, None)
                if al_truthy(qs_p)
                else None
            )
            ir = (ir0 if (qsl is None) else xa_qs_rewrite_ir(ir0, qsl, None))
            if al_truthy(e):
                raise RuntimeError(e)
            else:
                return xa_obj_x64_compile_fns_td_loop(tail(funcs), fn_lbl_map, data_map, xa_cmod_upd(new_mod, _code, None), ra_tgt, td, check_p, nogc, nhr_ctx, fpre, qs_p, cons(ir, acc))

# Compile a list of AIR-L functions to x86-64 IR for td, threading module-wide nogc and no-heap-regs facts.
def xa_obj_x64_compile_fns_td(funcs, fn_lbl_map, data_map, cmod, ra_tgt, td, acc):
    return xa_obj_x64_compile_fns_td_ir(funcs, fn_lbl_map, data_map, cmod, ra_tgt, td, None, acc)

# Compile x86-64 user functions with optional backend IR checks.
def xa_obj_x64_compile_fns_td_ir(funcs, fn_lbl_map, data_map, cmod, ra_tgt, td, check_p, acc):
    qs_p = (
        (al_bool((not al_truthy(xa_cmod_sandbox_p(cmod)))) if al_truthy(xa_tgt_coff_p(td)) else None)
        if (not (td is None))
        else None
    )
    return xa_obj_x64_compile_fns_td_loop(funcs, xa_be_x64_fpx_label_map(fn_lbl_map), data_map, cmod, ra_tgt, td, check_p, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, ra_tgt), None, qs_p, acc)

# Runtime object bodies inherit checked whole-runtime FP feature preconditions from the template shards.
def xa_obj_x64_compile_rt_td(funcs, fn_lbl_map, data_map, cmod, ra_tgt, td):
    return xa_obj_x64_compile_fns_td_loop(funcs, fn_lbl_map, data_map, cmod, ra_tgt, td, None, xa_be_x64_compute_nogc_fns(funcs), xa_be_x64_mk_nhr_ctx(funcs, ra_tgt), xa_be_x64_fpx_user_table(), None, None)

# Compile a list of AIR-L functions to x86-64 peepholed IR lists, threading cmod.
def xa_obj_x64_compile_fns(funcs, fn_lbl_map, data_map, cmod, acc):
    return xa_obj_x64_compile_fns_td(funcs, fn_lbl_map, data_map, cmod, xa_air_ra_target_x64(), None, acc)

# Flatten a list of IR instruction lists into one forward IR list tail-recursively.
def xa_obj_flatten_irs_rev(irs, acc):
    if (irs is None):
        return reverse(acc)
    else:
        return xa_obj_flatten_irs_rev(tail(irs), xa_rev_prepend(head(irs), acc))

# Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map and target td.
def xa_obj_x64_emit_tramps_td(exps, lib_pfx, td, fn_lbl_map, acc):
    if (exps is None):
        return xa_obj_flatten_irs_rev(reverse(acc), None)
    else:
        d = head(exps)
        flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map)
        tir = xa_be_x64_emit_export_c_tramp_lbl_td(d, lib_pfx, flbl, td)
        return xa_obj_x64_emit_tramps_td(tail(exps), lib_pfx, td, fn_lbl_map, cons(tir, acc))

# Emit x86-64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
def xa_obj_x64_emit_tramps(exps, lib_pfx, fn_lbl_map, acc):
    return xa_obj_x64_emit_tramps_td(exps, lib_pfx, None, fn_lbl_map, acc)

# Emit a GC-scannable 2-root prologue for tc-r15 mode (pushing tagged nil in slot -32 to preserve -40-slot*8 offsets).
# A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
def xa_obj_x64_pro_r15(nslots, acc):
    _n = xa_frame_slots_check(nslots)
    buf = xa_asm(acc, push(5))
    buf_2 = xa_asm(buf, mov_rr(5, 4))
    buf_3 = xa_asm(buf_2, push_i(nslots))
    buf_4 = xa_asm(buf_3, push(3))
    buf_5 = xa_asm(buf_4, push(14))
    buf_6 = xa_asm(buf_5, push_i(7))
    return xa_rt_pro_slots((nslots - 3), buf_6)

# Emit a 2-root epilogue for tc-r15 mode restoring r14/rbx/rsp/rbp without touching r15.
def xa_obj_x64_epi_r15(acc):
    return xa_asm(acc, mov_rm(14, 5, -24), mov_rm(3, 5, -16), mov_rr(4, 5), pop(5), ret())

# Emit x86-64 xa_init_program IR over explicit emission-ordered quotes `rquos` for relocatable object builds.
def xa_obj_x64_init_program_ir_for(qmod0, rquos, top_fn, tc_r15_p):
    initregs = ([3, 14] if al_truthy(tc_r15_p) else [3, 14, 15])
    ctx0 = make_xa_fnctx("", "", None, None, 0, 0, None, None, None, None, None, initregs, 0, None)
    rq = xa_init_quotes_loop(rquos, ctx0, qmod0)
    ctx2 = head(rq)
    qmod1 = tail(rq)
    quocode = reverse(xa_cmod_xcmcode(qmod1))
    smod2 = xa_cmod_upd(qmod1, _code, None)
    objpfx = xa_cmod_xcmobjpfx(smod2)
    nslots0 = (3 + xa_fnctx_xfcmaxslot(ctx2))
    nslots = (al_wrap((nslots0 + 1)) if al_num_eq((nslots0 & 1), 0) else nslots0)
    buf = xa_asm(None, label("xa_init_program"))
    buf_2 = (xa_obj_x64_pro_r15(nslots, buf) if al_truthy(tc_r15_p) else xa_rt_pro_with(nslots, 0, buf))
    buf_3 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod2)), objpfx, buf_2)
    buf_4 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_3)
    buf_5 = xa_rev_prepend(quocode, buf_4)
    buf_6 = xa_asm(buf_5, call("rt_freeze_const_globals"))
    topcode = (None if (xa_cmod_xcmtops(smod2) is None) else xa_asm(None, call(("xfn_" + top_fn))))
    tpr = xa_emit_init_topcode(topcode, True, smod2, buf_6)
    smod2b = tail(tpr)
    buf_7 = (xa_obj_x64_epi_r15(head(tpr)) if al_truthy(tc_r15_p) else xa_rt_epi_onto(head(tpr)))
    opt = xa_peephole_for_mod(reverse(buf_7), smod2b)
    return cons(xa_cmod_upd(smod2b, _code, None), opt)

# Emit x86-64 xa_init_program IR list for relocatable object builds with optional tc-r15 2-root mode.
def xa_obj_x64_init_program_ir_opts(cmod, top_fn, tc_r15_p):
    qmod0 = xa_cmod_upd(cmod, _code, None, _cold, None)
    return xa_obj_x64_init_program_ir_for(qmod0, reverse(xa_cmod_xcmquos(qmod0)), top_fn, tc_r15_p)

# Emit x86-64 xa_init_program IR list for relocatable object builds, returning (cmod . ir-list).
def xa_obj_x64_init_program_ir(cmod, top_fn):
    return xa_obj_x64_init_program_ir_opts(cmod, top_fn, None)

# Index all defined labels in normalized x86-64 IR into a map.
def xa_obj_x64_collect_defs(insts, m):
    if (insts is None):
        return m
    else:
        ins = head(insts)
        if (pairp(ins) and al_num_eq(head(ins), 0)):
            return xa_obj_x64_collect_defs(tail(insts), map_put(m, nth(1, ins), True))
        else:
            return xa_obj_x64_collect_defs(tail(insts), m)

# Scan normalized x86-64 code IR for external undefined symbol references not in def-m.
def xa_obj_x64_collect_exts(insts, def_m, seen, acc):
    if (insts is None):
        return reverse(acc)
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else -1)
        lbl = (nth(1, ins) if (al_num_eq(op, 7) or al_num_eq(op, 9)) else (nth(2, ins) if (al_num_eq(op, 15) or al_num_eq(op, 16)) else (nth(1, ins) if al_num_eq(op, 17) else None)))
        if (stringp(lbl) and (def_m.get(lbl) is None) and (seen.get(lbl) is None)):
            return xa_obj_x64_collect_exts(tail(insts), def_m, map_put(seen, lbl, True), cons(lbl, acc))
        else:
            return xa_obj_x64_collect_exts(tail(insts), def_m, seen, acc)

# Compile a list of AIR-L functions to AArch64 IR lists for tgt-desc, threading cmod.
def xa_obj_a64_compile_fns(funcs, fn_lbl_map, data_map, cmod, ra_tgt, acc):
    return xa_obj_a64_compile_fns_nhr(funcs, fn_lbl_map, data_map, cmod, ra_tgt, None, None, acc)

# `xa-obj-a64-compile-fns` with AArch64 no-heap-regs facts `nhr` (a module map from `xa-be-a64-user-nhr-fns`, or nil).
def xa_obj_a64_compile_fns_nhr(funcs, fn_lbl_map, data_map, cmod, ra_tgt, nhr, check_p, acc):
    if (funcs is None):
        return cons(cmod, reverse(acc))
    else:
        res = xa_be_a64_compile_fn_with_tgt_sv_nhr(
            head(funcs),
            fn_lbl_map,
            data_map,
            cmod,
            None,
            check_p,
            ra_tgt,
            None,
            nhr
        )
        if al_truthy(xa_air_err_p(res)):
            raise RuntimeError(tail(res))
        else:
            pl = tail(res)
            ir = nth(0, pl)
            ncmod = xa_be_a64_cmod_reset_code(nth(1, pl))
            return xa_obj_a64_compile_fns_nhr(tail(funcs), fn_lbl_map, data_map, ncmod, ra_tgt, nhr, check_p, cons(ir, acc))

# Emit AArch64 export-c trampolines with shared TC save/restore helpers, optionally adding a verified leaf entry.
def xa_obj_a64_emit_tramps_indexed_loop(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, idx, lse_p, out_p, acc):
    if (exps is None):
        base = xa_obj_flatten_irs_rev(reverse(acc), None)
        if al_truthy(out_p):
            return xa_append_fast(base, xa_be_a64_tramp_shared_helpers())
        else:
            return base
    else:
        d = head(exps)
        flbl = xa_obj_resolve_fn_lbl(xa_ffi_exp_alien_fn(d), fn_lbl_map)
        tir = xa_be_a64_emit_export_c_tramp_lbl_opts_lse_out(d, lib_pfx, tgt_desc, flbl, lib_p, lse_p, out_p)
        return xa_obj_a64_emit_tramps_indexed_loop(tail(exps), lib_pfx, tgt_desc, fn_lbl_map, lib_p, idx, lse_p, out_p, cons(xa_be_a64_leaf_tramp_td(d, flbl, idx, tir, tgt_desc), acc))

# Emit AArch64 export-c trampolines, optionally replacing the entry with a verified leaf and outlining shared TC helpers.
def xa_obj_a64_emit_tramps_indexed(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, idx, lse_p, acc):
    return xa_obj_a64_emit_tramps_indexed_loop(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, idx, lse_p, pairp(exps), acc)

# Preserve the general entry at call sites without matched AIR and MIR bodies.
def xa_obj_a64_emit_tramps_opts(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, acc):
    return xa_obj_a64_emit_tramps_indexed(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, None, (
        al_bool((not (tgt_desc is None))) and
        (al_equal(xa_tgt_os(tgt_desc), "darwin") or al_equal(xa_tgt_os(tgt_desc), "ios-sim"))
    ), acc)

# Emit AArch64 export-c trampolines for all exports using resolved AIR function labels from fn-lbl-map.
def xa_obj_a64_emit_tramps(exps, lib_pfx, tgt_desc, fn_lbl_map, acc):
    return xa_obj_a64_emit_tramps_opts(exps, lib_pfx, tgt_desc, fn_lbl_map, True, acc)

# Report whether an AIR function list defines the routine named nm (used to detect the Apple pthread trampoline
# placeholder that the runtime shaker kept because rt_pal_thread_spawn_tc is reachable).
def xa_obj_a64_has_fn_p(fns, nm):
    if (fns is None):
        return None
    elif al_equal(xa_air_fn_name(head(fns)), nm):
        return True
    else:
        return xa_obj_a64_has_fn_p(tail(fns), nm)

# Apple and Android objects (pthread-p): replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
# machine-level trampoline (x28/x27/x26 setup, terminated frame chain, [tc+192] release store, zero TPIDR_EL0 writes).
# Returns (rt-fns . extra-tramp-ir); objects that never start a thread keep their runtime list and get no extra IR.
def xa_obj_a64_apple_pthread_swap(pthread_p, fns):
    if (al_truthy(pthread_p) and al_truthy(xa_obj_a64_has_fn_p(fns, "rt_pal_pthread_trampoline"))):
        return cons(xa_air_rt_pal_drop_fallback_tramp(fns, None), xa_air_rt_pal_a64_pthread_tramp_ir())
    else:
        return cons(fns, None)

# x86-64 Android (tc-r15) objects: replace the fail-closed AIR rt_pal_pthread_trampoline placeholder with the
# machine-level tc-r15 trampoline (r15/r12/r13 setup, terminated frame, [tc+192] store, zero %gs/arch_prctl).
# Returns (rt-fns . extra-tramp-ir); other x86-64 objects keep their runtime list unchanged and get no extra IR.
def xa_obj_x64_android_pthread_swap(android_p, fns):
    if (al_truthy(android_p) and al_truthy(xa_obj_a64_has_fn_p(fns, "rt_pal_pthread_trampoline"))):
        return cons(xa_air_rt_pal_drop_fallback_tramp(fns, None), xa_air_rt_pal_x64_pthread_tramp_ir())
    else:
        return cons(fns, None)

# Add the runtime routines the Darwin C main (xa-be-a64-emit-darwin-main) calls beyond the stock --out-obj roots
# (rt_sigaction_ign_pipe) to roots for Apple executables; libraries and non-Apple objects keep roots unchanged.
def xa_obj_a64_darwin_main_roots(apple_p, lib_p, roots):
    if (al_truthy(apple_p) and (not al_truthy(lib_p))):
        return cons("rt_sigaction_ign_pipe", roots)
    else:
        return roots

# Strip Linux-only rt_clone_thread (containing svc 0 and msr-tpidr) from xa-be-a64-tramp-core-ir on Apple targets.
def xa_obj_a64_strip_clone_loop(ir, acc):
    if (ir is None):
        return reverse(acc)
    elif al_equal(head(ir), [sym("lbl"), "rt_clone_thread"]):
        return reverse(cons([sym("ret")], cons([sym("movn"), 0, 0, 0], cons([sym("lbl"), "rt_clone_thread"], acc))))
    else:
        return xa_obj_a64_strip_clone_loop(tail(ir), cons(head(ir), acc))

# Return shaken AArch64 object trampolines omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, and sandbox paths.
def xa_obj_a64_rt_tramps_shaken(strip_clone_p, ffi_p, uses_jit_p, gc_rt_p, ref_m, shani_p, crc32c_p, cpu_det_p):
    gc_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else (gc_rt_p if al_truthy(gc_rt_p) else xa_sb_has_p("rt_gc_entry", ref_m))
    )
    tguard_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else al_or(xa_sb_has_p("rt_tail_guard", ref_m), lambda: xa_sb_has_p("rt_tail_guard_chk", ref_m))
    )
    cvec_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_call_clo_vec", ref_m))
    clone_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_clone_thread", ref_m))
    try_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else al_or(xa_sb_has_p("rt_b_xa_try", ref_m), lambda: xa_sb_has_p("rt_try_catch", ref_m))
    )
    catch_p = al_or(
        xa_sb_has_p("rt_catch_barrier", ref_m),
        lambda: al_or(xa_sb_has_p("rt_unwind_return", ref_m), lambda: xa_sb_has_p("rt_bad_ret", ref_m))
    )
    sblj_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else (
            try_p
            if al_truthy(try_p)
            else (
                ffi_p
                if al_truthy(ffi_p)
                else al_or(xa_sb_has_p("rt_sb_longjmp", ref_m), lambda: xa_sb_has_p("rt_jit_invoke_tramp", ref_m))
            )
        )
    )
    return xa_append_fast(
        xa_be_a64_tramp_core_ir_shaken(gc_p, tguard_p, cvec_p, clone_p, strip_clone_p),
        xa_append_fast(
            (xa_be_a64_tramp_try_ir_opts(ffi_p) if al_truthy(try_p) else (xa_be_a64_tramp_catch_only_ir() if al_truthy(catch_p) else None)),
            (
                xa_be_a64_tramp_sb_ir_opts_cpu(shani_p, crc32c_p, cpu_det_p)
                if al_truthy(uses_jit_p)
                else xa_be_a64_tramp_sb_raw_ir(sblj_p, shani_p, crc32c_p, cpu_det_p)
            )
        )
    )

# Return AArch64 runtime trampolines without Linux `_start`, omitting unused SHA-256, CRC32C, and CPU-detect leaves.
def xa_obj_a64_rt_tramps_opts(strip_clone_p, ffi_p, shani_p, crc32c_p, cpu_det_p):
    core = (
        xa_obj_a64_strip_clone_loop(xa_be_a64_tramp_core_ir(), None)
        if al_truthy(strip_clone_p)
        else xa_be_a64_tramp_core_ir()
    )
    return xa_append_fast(
        core,
        xa_append_fast(
            xa_be_a64_tramp_try_ir_opts(ffi_p),
            xa_be_a64_tramp_sb_ir_opts_cpu(shani_p, crc32c_p, cpu_det_p)
        )
    )

# Return AArch64 runtime trampolines without Linux _start; strip-clone-p (Apple, Android) replaces rt_clone_thread with
# a -1 stub (zero svc on Apple, no TPIDR_EL0 write on Android). ffi-p selects the try trampoline that also unwinds
# c-str FFI buffers when a try catches a trap.
def xa_obj_a64_rt_tramps(strip_clone_p, ffi_p):
    return xa_obj_a64_rt_tramps_opts(strip_clone_p, ffi_p, True, True, True)

# Convert frozen callback param descriptors `(name ty)` to dotted `(name . ty)` pairs for x86-64 trampolines.
def xa_obj_norm_cb_params_loop(ps, acc):
    if (ps is None):
        return reverse(acc)
    else:
        p = head(ps)
        pair = (cons("a", p) if (not pairp(p)) else (cons(head(p), head(tail(p))) if (pairp(tail(p)) and (tail(tail(p)) is None)) else p))
        return xa_obj_norm_cb_params_loop(tail(ps), cons(pair, acc))

# Normalize frozen `xa-ffi-collect-callbacks` descriptors so `xa-be-x64-emit-callback-tramps` receives `(name . ty)` params.
def xa_obj_norm_cbs_for_x64_loop(cbs, acc):
    if (cbs is None):
        return reverse(acc)
    else:
        cb = head(cbs)
        return xa_obj_norm_cbs_for_x64_loop(tail(cbs), cons([nth(0, cb), nth(1, cb), xa_obj_norm_cb_params_loop(nth(2, cb), None), nth(3, cb)], acc))

# Return t when a standalone (non --lib) object defines export-c or ffi-callback entries needing the main-TC anchor.
def xa_obj_sa_anchor_p(lib_p, exps, cbs):
    return (al_bool((not al_truthy(lib_p))) and (pairp(exps) or pairp(cbs)))

# Return ir with the instruction list ins spliced right after the first instruction equal to pat (error if absent).
def xa_obj_ir_insert_after(ir, pat, ins, acc):
    if (ir is None):
        raise RuntimeError("xa-obj-ir-insert-after: anchor instruction not found")
    elif al_equal(head(ir), pat):
        return xa_rev_prepend(cons(head(ir), acc), xa_append_fast(ins, tail(ir)))
    else:
        return xa_obj_ir_insert_after(tail(ir), pat, ins, cons(head(ir), acc))

# Emit minimal standalone `rt_lib_enter` stub for x86-64 non-`--lib` objects that define export-c or callback entries.
# Delegates tc-r15/Win64 and SysV stubs to `xa_be_x64.aln` helpers.
def xa_obj_x64_standalone_cb_enter_ir(tc_r15_p):
    if al_truthy(tc_r15_p):
        return xa_be_x64_standalone_cb_enter_tcr15_ir()
    else:
        return xa_be_x64_standalone_cb_enter_sysv_ir()

# Zero-initialized 8-byte-aligned standalone main-TC anchor and live-thread list slots (x86-64 IR data forms).
def xa_obj_x64_sa_anchor_data():
    return [
        [50],
        [0, "rt_sa_main_tc"],
        [46, 0],
        [0, "rt_sa_main_sp_hi"],
        [46, 0],
        [0, "rt_sa_thr_lock"],
        [46, 0],
        [0, "rt_sa_thr_head"],
        [46, 0]
    ]

# Zero-initialized 8-byte-aligned standalone main-TC anchor slots (AArch64 data forms).
def xa_obj_a64_sa_anchor_data():
    return [
        [sym("align8")],
        [sym("lbl"), "rt_sa_main_tc"],
        [sym("u64"), 0],
        [sym("lbl"), "rt_sa_main_sp_hi"],
        [sym("u64"), 0]
    ]

# Register the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and the C main frame rsp right after rt_init_main_tc.
def xa_obj_x64_sa_anchor_main(main_ir, tc_r15_p):
    return xa_obj_ir_insert_after(main_ir, [9, "rt_init_main_tc"], xa_be_x64_sa_anchor_ins(tc_r15_p), None)

# Register the main TC (x28) and the C main frame sp as the standalone anchor right after rt_init_main_tc (AArch64).
def xa_obj_a64_sa_anchor_main(main_ir):
    return xa_obj_ir_insert_after(main_ir, [sym("bl"), "rt_init_main_tc"], [
        [sym("adr-str-x"), 28, 16, "rt_sa_main_tc"],
        [sym("add-i"), 17, 31, 0],
        [sym("adr-str-x"), 17, 16, "rt_sa_main_sp_hi"]
    ], None)

# Collect distinct `rt_*` symbol references from an x86-64 IR list (call/jmp/jcc/rip-rel operands).
# local
def xa_obj_x64_ir_rt_refs(insts, seen, acc):
    if (insts is None):
        return cons(seen, acc)
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else -1)
        lbl = (nth(1, ins) if (al_num_eq(op, 7) or al_num_eq(op, 9) or al_num_eq(op, 17)) else (nth(2, ins) if (al_num_eq(op, 5) or al_num_eq(op, 15) or al_num_eq(op, 16)) else None))
        if (stringp(lbl) and al_truthy(string_eq_at(lbl, 0, "rt_")) and (seen.get(lbl) is None)):
            return xa_obj_x64_ir_rt_refs(tail(insts), map_put(seen, lbl, True), cons(lbl, acc))
        else:
            return xa_obj_x64_ir_rt_refs(tail(insts), seen, acc)

# Collect distinct `rt_*` symbol references across a list of x86-64 IR lists.
# local
def xa_obj_x64_irs_rt_refs(irs, seen, acc):
    if (irs is None):
        return acc
    else:
        r = xa_obj_x64_ir_rt_refs(head(irs), seen, acc)
        return xa_obj_x64_irs_rt_refs(tail(irs), head(r), tail(r))

# Collect distinct `rt_*` symbol references from an AArch64 IR instruction list (inspecting every string operand).
# local
def xa_obj_a64_form_rt_refs(xs, seen, acc):
    if (xs is None):
        return cons(seen, acc)
    else:
        a = head(xs)
        if (stringp(a) and al_truthy(string_eq_at(a, 0, "rt_")) and (seen.get(a) is None)):
            return xa_obj_a64_form_rt_refs(tail(xs), map_put(seen, a, True), cons(a, acc))
        else:
            return xa_obj_a64_form_rt_refs(tail(xs), seen, acc)

# Scan one AArch64 IR list for `rt_*` symbol references, skipping `(lbl ...)` definitions.
# local
def xa_obj_a64_ir_rt_refs(forms, seen, acc):
    if (forms is None):
        return cons(seen, acc)
    else:
        f = head(forms)
        if (pairp(f) and (not al_eq(head(f), sym("lbl")))):
            r = xa_obj_a64_form_rt_refs(tail(f), seen, acc)
            return xa_obj_a64_ir_rt_refs(tail(forms), head(r), tail(r))
        else:
            return xa_obj_a64_ir_rt_refs(tail(forms), seen, acc)

# Collect distinct `rt_*` symbol references across a list of AArch64 IR lists.
# local
def xa_obj_a64_irs_rt_refs(irs, seen, acc):
    if (irs is None):
        return acc
    else:
        r = xa_obj_a64_ir_rt_refs(head(irs), seen, acc)
        return xa_obj_a64_irs_rt_refs(tail(irs), head(r), tail(r))

# Collect external runtime references from user and runtime modules for conditional x86-64 leaf emission.
# local
def xa_obj_x64_rt_refs(lmod, rt_mod):
    return xa_air_rt_shake_scan_mod_fns(
        xa_air_mod_funcs(rt_mod),
        xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod), None)
    )

# Accumulate `(all-val-p . ffi-flt-p)` flags from one FFI type descriptor `ty`.
# local
def xa_obj_ffi_ty_step(ty, st):
    s = (ty if stringp(ty) else str(ty))
    if (al_equal(s, "val") or al_equal(s, "any")):
        return cons(True, True)
    elif (al_equal(s, "f64") or al_equal(s, "f32")):
        return cons(head(st), True)
    else:
        return st

# Scan an FFI param list `((name . ty) ...)` or `((name ty) ...)` for raw `val` or float types.
# local
def xa_obj_ffi_params_flags(ps, st):
    if (ps is None):
        return st
    else:
        p = head(ps)
        ty = (p if (not pairp(p)) else (head(tail(p)) if (pairp(tail(p)) and (tail(tail(p)) is None)) else tail(p)))
        return xa_obj_ffi_params_flags(tail(ps), xa_obj_ffi_ty_step(ty, st))

# Scan `export-c`, `extern-c`, and `ffi-callback` boundaries for raw `val` or float inputs entering Alien code.
# local
def xa_obj_ffi_exps_flags(exps, st):
    if (exps is None):
        return st
    else:
        return xa_obj_ffi_exps_flags(tail(exps), xa_obj_ffi_params_flags(xa_ffi_exp_params(head(exps)), st))

# Scan `extern-c` return types for raw `val` or float values produced by foreign C functions.
# local
def xa_obj_ffi_exts_flags(exts, st):
    if (exts is None):
        return st
    else:
        return xa_obj_ffi_exts_flags(tail(exts), xa_obj_ffi_ty_step(xa_ffi_ext_ret(head(exts)), st))

# Scan `ffi-callback` parameter lists for raw `val` or float values passed in by foreign C callers.
# local
def xa_obj_ffi_cbs_flags(cbs, st):
    if (cbs is None):
        return st
    else:
        return xa_obj_ffi_cbs_flags(tail(cbs), xa_obj_ffi_params_flags(nth(2, head(cbs)), st))

# Return `(all-val-p . ffi-flt-p)` across all FFI entry boundaries (`exps`, `exts`, `cbs`).
# local
def xa_obj_ffi_ty_flags(exps, exts, cbs):
    return xa_obj_ffi_cbs_flags(cbs, xa_obj_ffi_exts_flags(exts, xa_obj_ffi_exps_flags(exps, cons(None, None))))

# Insert every string operand of list `xs` into reference map `m`.
# local
def xa_obj_add_str_ops(xs, m):
    if (xs is None):
        return m
    else:
        a = head(xs)
        return xa_obj_add_str_ops(tail(xs), (xa_sb_put(a, True, m) if stringp(a) else m))

# Collect all string label references from normalized x86-64 IR `insts` (skipping label definitions and raw byte/data payloads).
# local
def xa_obj_x64_collect_ref_lbls(insts, m):
    if (insts is None):
        return m
    else:
        ins = head(insts)
        op = (head(ins) if pairp(ins) else -1)
        if (al_eq(op, 0) or
            al_eq(op, sym("label")) or
            al_eq(op, 46) or
            al_eq(op, 48) or
            al_eq(op, 49) or
            al_eq(op, 50) or
            al_eq(op, 51)):
            return xa_obj_x64_collect_ref_lbls(tail(insts), m)
        elif pairp(ins):
            return xa_obj_x64_collect_ref_lbls(tail(insts), xa_obj_add_str_ops(tail(ins), m))
        else:
            return xa_obj_x64_collect_ref_lbls(tail(insts), m)

# Collect all string label references across a list of x86-64 IR lists.
# local
def xa_obj_x64_irs_collect_ref_lbls(irs, m):
    if (irs is None):
        return m
    else:
        return xa_obj_x64_irs_collect_ref_lbls(tail(irs), xa_obj_x64_collect_ref_lbls(head(irs), m))

# Collect all string label references from AArch64 IR or data forms (skipping `lbl`/`bytes`/`u64`/`zeros`/`align*`).
# local
def xa_obj_a64_collect_ref_lbls(forms, m):
    if (forms is None):
        return m
    else:
        f = head(forms)
        op = (head(f) if pairp(f) else None)
        if (al_eq(op, sym("lbl")) or
            al_eq(op, sym("bytes")) or
            al_eq(op, sym("u64")) or
            al_eq(op, sym("zeros")) or
            al_eq(op, sym("align8")) or
            al_eq(op, sym("align16"))):
            return xa_obj_a64_collect_ref_lbls(tail(forms), m)
        elif pairp(f):
            return xa_obj_a64_collect_ref_lbls(tail(forms), xa_obj_add_str_ops(tail(f), m))
        else:
            return xa_obj_a64_collect_ref_lbls(tail(forms), m)

# Collect all string label references across a list of AArch64 IR lists.
# local
def xa_obj_a64_irs_collect_ref_lbls(irs, m):
    if (irs is None):
        return m
    else:
        return xa_obj_a64_irs_collect_ref_lbls(tail(irs), xa_obj_a64_collect_ref_lbls(head(irs), m))

# Shake normalized x86-64 PAL `.data` directives down to blocks whose label is referenced in `live-lbls`.
# local
def xa_obj_x64_shake_pal_data(xs, live_lbls, keep, pend_align, acc):
    if (xs is None):
        return reverse(acc)
    else:
        it = head(xs)
        op = (head(it) if pairp(it) else -1)
        if (al_eq(op, 50) or al_eq(op, 51)):
            return xa_obj_x64_shake_pal_data(tail(xs), live_lbls, keep, it, acc)
        elif (al_eq(op, 0) or al_eq(op, sym("label"))):
            if al_truthy(xa_sb_has_p(nth(1, it), live_lbls)):
                a1 = (acc if (pend_align is None) else cons(pend_align, acc))
                return xa_obj_x64_shake_pal_data(tail(xs), live_lbls, True, None, cons(it, a1))
            else:
                return xa_obj_x64_shake_pal_data(tail(xs), live_lbls, None, None, acc)
        elif al_truthy(keep):
            return xa_obj_x64_shake_pal_data(tail(xs), live_lbls, True, pend_align, cons(it, acc))
        else:
            return xa_obj_x64_shake_pal_data(tail(xs), live_lbls, None, pend_align, acc)

# True when an AArch64 runtime `.data` label is pinned or referenced in `live-lbls`.
# local
def xa_obj_a64_rt_data_keep_p(nm, live_lbls):
    return al_or(
        xa_sb_has_p(nm, live_lbls),
        lambda: al_or(
            string_eq_at(nm, 0, "rt_clo_"),
            lambda: al_or(
                string_eq_at(nm, 0, "rt_jsym_"),
                lambda: (al_equal(nm, "rt_jit_symtab") or al_equal(nm, "rt_jit_symtab_end"))
            )
        )
    )

# Shake AArch64 runtime `.data` + PAL `.data` forms by `live-lbls`, preserving GC root and core scalar spans.
# local
def xa_obj_a64_shake_rt_data_loop(xs, live_lbls, pin, keep, pend_align, acc):
    if (xs is None):
        return reverse(acc)
    else:
        it = head(xs)
        op = (head(it) if pairp(it) else None)
        if (al_eq(op, sym("align8")) or al_eq(op, sym("align16"))):
            return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, keep, it, acc)
        elif al_eq(op, sym("lbl")):
            nm = nth(1, it)
            acc_a = (acc if (pend_align is None) else cons(pend_align, acc))
            if al_eq(pin, sym("roots")):
                if al_equal(nm, "rt_static_roots_end"):
                    return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, None, True, None, cons(it, acc_a))
                else:
                    return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), True, None, cons(it, acc_a))
            elif al_eq(pin, sym("semi")):
                if al_equal(nm, "rt_semi_size"):
                    return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, None, True, None, cons(it, acc_a))
                else:
                    return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), True, None, cons(it, acc_a))
            elif (al_equal(nm, "a64_static_roots_start") or al_equal(nm, "rt_static_roots_start")):
                return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("roots"), True, None, cons(it, acc_a))
            elif al_equal(nm, "rt_cli_argc"):
                return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, sym("semi"), True, None, cons(it, acc_a))
            elif al_truthy(xa_obj_a64_rt_data_keep_p(nm, live_lbls)):
                return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, None, True, None, cons(it, acc_a))
            else:
                return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, None, None, None, acc)
        elif al_truthy(keep):
            return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, True, pend_align, cons(it, acc))
        else:
            return xa_obj_a64_shake_rt_data_loop(tail(xs), live_lbls, pin, None, pend_align, acc)

# Emit 1-instruction x86-64 jump stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
# local
def xa_obj_x64_compact_stubs_live(alts, rt_fns, ref_m, seen, acc):
    if (alts is None):
        return reverse(acc)
    else:
        edge = head(alts)
        orig = head(edge)
        alt = tail(edge)
        emit_p = (
            (
                (
                    al_bool((not al_truthy(xa_obj_a64_has_fn_p(rt_fns, orig))))
                    if al_truthy(xa_obj_a64_has_fn_p(rt_fns, alt))
                    else None
                )
                if al_truthy(xa_sb_has_p(orig, ref_m))
                else None
            )
            if (not al_truthy(xa_sb_has_p(orig, seen)))
            else None
        )
        next = (xa_asm(acc, label(orig), jmp(alt)) if al_truthy(emit_p) else acc)
        seen1 = (xa_sb_put(orig, True, seen) if al_truthy(emit_p) else seen)
        return xa_obj_x64_compact_stubs_live(tail(alts), rt_fns, ref_m, seen1, next)

# Emit 1-instruction AArch64 branch stubs only for referenced, deduplicated compact alternatives present in `rt-fns`.
# local
def xa_obj_a64_compact_stubs_live(alts, rt_fns, ref_m, seen, acc):
    if (alts is None):
        return acc
    else:
        edge = head(alts)
        orig = head(edge)
        alt = tail(edge)
        emit_p = (
            (
                (
                    al_bool((not al_truthy(xa_obj_a64_has_fn_p(rt_fns, orig))))
                    if al_truthy(xa_obj_a64_has_fn_p(rt_fns, alt))
                    else None
                )
                if al_truthy(xa_sb_has_p(orig, ref_m))
                else None
            )
            if (not al_truthy(xa_sb_has_p(orig, seen)))
            else None
        )
        next = (cons([sym("lbl"), orig], cons([sym("b"), alt], acc)) if al_truthy(emit_p) else acc)
        seen1 = (xa_sb_put(orig, True, seen) if al_truthy(emit_p) else seen)
        return xa_obj_a64_compact_stubs_live(tail(alts), rt_fns, ref_m, seen1, next)

# True when any `(impl ...)` arm in `arms` names `"static"` (differs between static ELF and Linux .o).
# local
def xa_obj_x64_impl_static_arm_p(arms):
    if (arms is None):
        return None
    elif (pairp(head(arms)) and
        symbolp(head(head(arms))) and
        al_equal(string_downcase(str(head(head(arms)))), "static")):
        return True
    else:
        return xa_obj_x64_impl_static_arm_p(tail(arms))

# True when raw routine S-expression stack `stk` contains any `(impl ... (static ...))` arm.
# local
def xa_obj_x64_has_static_impl_p(stk):
    if (stk is None):
        return None
    else:
        x = head(stk)
        rem = tail(stk)
        if (not pairp(x)):
            return xa_obj_x64_has_static_impl_p(rem)
        elif (symbolp(head(x)) and
            al_equal(string_downcase(str(head(x))), "impl") and
            al_truthy(xa_obj_x64_impl_static_arm_p(tail(x)))):
            return True
        else:
            return xa_obj_x64_has_static_impl_p(cons(head(x), cons(tail(x), rem)))

# Partition shaken raw routines into template-linkable start offsets (no `(static ...)` impl arm) and live forms.
# local
def xa_obj_x64_split_tmpl_rforms(rforms, tmpl, cmod, kept_m, tmpl_rev, live_rev):
    if (rforms is None):
        return [kept_m, reverse(tmpl_rev), reverse(live_rev)]
    else:
        f = head(rforms)
        nm = xa_air_rt_routine_name(f)
        km1 = xa_sb_put(nm, True, kept_m)
        st = (None if al_truthy(xa_obj_x64_has_static_impl_p([f])) else xa_air_m4b_tmpl_find(tmpl, nm, cmod))
        if (not (st is None)):
            return xa_obj_x64_split_tmpl_rforms(tail(rforms), tmpl, cmod, km1, cons(st, tmpl_rev), live_rev)
        else:
            return xa_obj_x64_split_tmpl_rforms(tail(rforms), tmpl, cmod, km1, tmpl_rev, cons(f, live_rev))

# Collect all label strings referenced by deferred rel32 entries in a template code accumulator `cacc`.
# local
def xa_obj_x64_cacc_ref_lbls(cacc, m):
    if (cacc is None):
        return m
    else:
        el = head(cacc)
        return xa_obj_x64_cacc_ref_lbls(tail(cacc), (map_put(m, head(el), True) if pairp(el) else m))

# Scan forward template code accumulator `cacc` for undefined external symbol references not in `def-m`.
# local
def xa_obj_x64_cacc_collect_exts(cacc, def_m, seen, acc):
    if (cacc is None):
        return reverse(acc)
    else:
        el = head(cacc)
        if (pairp(el) and
            stringp(head(el)) and
            (def_m.get(head(el)) is None) and
            (seen.get(head(el)) is None)):
            return xa_obj_x64_cacc_collect_exts(tail(cacc), def_m, map_put(seen, head(el), True), cons(head(el), acc))
        else:
            return xa_obj_x64_cacc_collect_exts(tail(cacc), def_m, seen, acc)

# Check template-defined labels `sdefs` (`(lbl . off)`) against exported symbol watch set `watch`.
# local
def xa_obj_x64_sdefs_check_dup(sdefs, watch, seen):
    if (sdefs is None):
        return seen
    else:
        lbl = head(head(sdefs))
        if (lbl in watch):
            if (lbl in seen):
                raise RuntimeError(("FFI error: exported symbol " + (str(lbl) + " collides with an internal symbol")))
            else:
                return xa_obj_x64_sdefs_check_dup(tail(sdefs), watch, map_put(seen, lbl, True))
        else:
            return xa_obj_x64_sdefs_check_dup(tail(sdefs), watch, seen)

# Insert all labels defined in template `sdefs` (`(lbl . off)`) into defined-label map `m`.
# local
def xa_obj_x64_sdefs_add_defs(sdefs, m):
    if (sdefs is None):
        return m
    else:
        return xa_obj_x64_sdefs_add_defs(tail(sdefs), map_put(m, head(head(sdefs)), True))

# Emit compact forwarding stubs using O(1) kept-name membership map `kept-m`.
# local
def xa_obj_x64_compact_stubs_live_m(alts, kept_m, ref_m, seen, acc):
    if (alts is None):
        return reverse(acc)
    else:
        edge = head(alts)
        orig = head(edge)
        alt = tail(edge)
        emit_p = (
            (
                (
                    al_bool((not al_truthy(xa_sb_has_p(orig, kept_m))))
                    if al_truthy(xa_sb_has_p(alt, kept_m))
                    else None
                )
                if al_truthy(xa_sb_has_p(orig, ref_m))
                else None
            )
            if (not al_truthy(xa_sb_has_p(orig, seen)))
            else None
        )
        next = (cons([7, alt], cons([0, orig], acc)) if al_truthy(emit_p) else acc)
        seen1 = (xa_sb_put(orig, True, seen) if al_truthy(emit_p) else seen)
        return xa_obj_x64_compact_stubs_live_m(tail(alts), kept_m, ref_m, seen1, next)

# Shift forward-ordered template definitions `sdefs` by `base`, checking duplicates in `text-m`.
# local
def xa_obj_x64_shift_sdefs(sdefs, base, text_m, ord_rev):
    if (sdefs is None):
        return cons(text_m, reverse(ord_rev))
    else:
        p = head(sdefs)
        lbl = head(p)
        off = al_wrap((base + tail(p)))
        if (lbl in text_m):
            raise RuntimeError(("xa-emit-x64-obj-bundle: duplicate label definition: " + str(lbl)))
        else:
            return xa_obj_x64_shift_sdefs(tail(sdefs), base, map_put(text_m, lbl, off), cons(cons(lbl, off), ord_rev))

# Append forward-ordered template chunks `cacc` at `base`, patching intra-.text rel32s and recording cross-section relocs.
# local
def xa_obj_x64_emit_tmpl_cacc(cacc, base, text_m, data_m, bss_m, ext_m, bytes_acc, rels_rev):
    if (cacc is None):
        return cons(bytes_acc, reverse(rels_rev))
    else:
        el = head(cacc)
        if pairp(el):
            lbl = head(el)
            abs_next = al_wrap((base + tail(el)))
            patch_off = al_wrap((abs_next - 4))
            if (lbl in text_m):
                return xa_obj_x64_emit_tmpl_cacc(tail(cacc), base, text_m, data_m, bss_m, ext_m, cons(xa_pk_u32(al_wrap((text_m.get(lbl) - abs_next))), bytes_acc), rels_rev)
            else:
                skind = xa_obj_x64_classify_lbl(lbl, text_m, data_m, bss_m, ext_m)
                rk = (sym("x64-plt32") if al_eq(skind, sym("ext")) else sym("x64-pc32"))
                return xa_obj_x64_emit_tmpl_cacc(tail(cacc), base, text_m, data_m, bss_m, ext_m, cons(xa_pk_u32(0), bytes_acc), cons([patch_off, rk, skind, lbl, 0, abs_next], rels_rev))
        else:
            return xa_obj_x64_emit_tmpl_cacc(tail(cacc), base, text_m, data_m, bss_m, ext_m, cons(el, bytes_acc), rels_rev)

# Assemble a Linux x86-64 ELF64 ObjBundle splicing preassembled runtime template chunks at the end of `.text`.
# local
def xa_obj_x64_emit_bundle_with_tmpl(code_insts, data_insts, bss_size, global_defs, ext_syms, opts, rt_pos, rt_sdefs, rt_cacc):
    ncode = nth(2, xa_relax_code_chunk(xa_norm_insts(code_insts), 0, 0, None))
    ndata = xa_norm_insts(data_insts)
    cp1 = xa_obj_x64_pass1(ncode, 0, {}, None)
    text_sz0 = nth(0, cp1)
    rt_pad = xa_align32_pad(text_sz0)
    rt_base = al_wrap((text_sz0 + rt_pad))
    text_sz = al_wrap((rt_base + rt_pos))
    shifted = xa_obj_x64_shift_sdefs(reverse(rt_sdefs), rt_base, nth(1, cp1), None)
    text_m = head(shifted)
    text_ord = xa_append_fast(nth(2, cp1), tail(shifted))
    dp1 = xa_obj_x64_pass1(ndata, 0, {}, None)
    data_sz = nth(0, dp1)
    data_m = nth(1, dp1)
    data_ord = nth(2, dp1)
    bss_pairs0 = xa_obj_x64_opt_get(opts, sym("bss-labels"), None)
    bss_pairs = (
        cons(cons("xa_bss_base", 0), bss_pairs0)
        if (assoc("xa_bss_base", bss_pairs0) is None)
        else bss_pairs0
    )
    bss_r = xa_obj_x64_index_bss(bss_pairs, {}, None)
    rt_bss_labels = xa_obj_x64_opt_get(opts, sym("rt-bss-labels"), None)
    bss_m = xa_rt_bss_bind_labels(rt_bss_labels, 0, head(bss_r))
    bss_syms = xa_append_fast(
        tail(bss_r),
        xa_obj_x64_mk_sec_syms(rt_bss_labels, sym("bss"), bss_size, sym("obj"), None)
    )
    ext_m = xa_obj_x64_str_set(ext_syms, {})
    text_syms = xa_obj_x64_mk_sec_syms(text_ord, sym("text"), text_sz, sym("func"), None)
    data_syms = xa_obj_x64_mk_sec_syms(data_ord, sym("data"), data_sz, sym("obj"), None)
    local_defs = append(text_syms, append(data_syms, bss_syms))
    sym_m = xa_obj_x64_sym_map(local_defs, {})
    gdefs_resolved = xa_obj_x64_resolve_globals(global_defs, sym_m, None)
    cp2 = xa_obj_x64_pass2_code(ncode, 0, text_m, data_m, bss_m, ext_m, None, None)
    tp2 = xa_obj_x64_emit_tmpl_cacc(reverse(rt_cacc), rt_base, text_m, data_m, bss_m, ext_m, xa_push_nops(rt_pad, head(cp2)), None)
    text_bytes = xa_obj_chunks_str(head(tp2))
    _tchk = (
        True
        if al_num_eq(al_len(text_bytes), text_sz)
        else raise_err(("xa-obj-x64-emit-bundle-with-tmpl: text size mismatch: " + (str(al_len(text_bytes)) + (" vs " + str(text_sz)))))
    )
    dp2 = xa_obj_x64_pass2_data(ndata, 0, text_m, data_m, bss_m, ext_m, None, None)
    data_bytes = xa_obj_chunks_str(head(dp2))
    _dchk = (
        True
        if al_num_eq(al_len(data_bytes), data_sz)
        else raise_err(("xa-obj-x64-emit-bundle-with-tmpl: data size mismatch: " + (str(al_len(data_bytes)) + (" vs " + str(data_sz)))))
    )
    tmap = xa_obj_map_num_trelocs(xa_append_fast(tail(cp2), tail(tp2)), text_m, data_m, {}, None, None)
    dmap = xa_obj_map_num_drelocs(tail(dp2), text_m, data_m, nth(2, tmap), nth(1, tmap), None)
    local_defs_all = xa_append_fast(local_defs, reverse(nth(1, dmap)))
    lib_p = xa_obj_x64_opt_get(opts, sym("lib-p"), None)
    lib_pfx = xa_obj_x64_opt_get(opts, sym("lib-pfx"), "")
    return [
        "x86-64",
        "linux",
        "elf64",
        lib_p,
        lib_pfx,
        0,
        0,
        text_bytes,
        data_bytes,
        bss_size,
        nth(0, tmap),
        nth(0, dmap),
        local_defs_all,
        gdefs_resolved,
        ext_syms
    ]

# Hybrid template + live runtime compiler for Linux x86-64 `.o` builds: links all non-`(static ...)` routines
# directly from preassembled templates and lowers/compiles only the few target-divergent routines live.
# local
def xa_obj_x64_compile_rt_hybrid(tgt_desc, u_refs0, extra_roots, link_mode, bclo_refs0, bclo_tbl, cmod0, cmod2, ra_tgt):
    raw = xa_air_rt_shaken_raw_from_refs_opts(tgt_desc, u_refs0, extra_roots, link_mode, None)
    rt_mod_data = nth(0, raw)
    kept_rforms = nth(1, raw)
    sigs = nth(2, raw)
    rt_lbl_map = nth(3, raw)
    tmpl = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts())
    sp = xa_obj_x64_split_tmpl_rforms(kept_rforms, tmpl, cmod2, {}, None, None)
    kept_m = nth(0, sp)
    tmpl_starts = nth(1, sp)
    live_rforms = nth(2, sp)
    tres = xa_comp_rt_tmpl_chunk_loop(
        tmpl_starts,
        xa_cmod_xcmid(cmod2),
        cmod2,
        0,
        None,
        None,
        True,
        None,
        tmpl
    )
    cmod2b = nth(0, tres)
    tsst = nth(1, tres)
    rt_pos = nth(0, tsst)
    rt_cacc = nth(2, tsst)
    rt_sdefs = nth(2, tres)
    rt_bclo_lists = nth(3, tres)
    live_fns = (None if (live_rforms is None) else xa_air_rt_lower_routines(live_rforms, tgt_desc, sigs))
    rt_dm = ({} if (live_fns is None) else xa_air_build_data_map_loop(rt_mod_data, {}))
    rr = (
        cons(cmod2b, None)
        if (live_fns is None)
        else xa_obj_x64_compile_rt_td(live_fns, rt_lbl_map, rt_dm, cmod2b, ra_tgt, tgt_desc)
    )
    live_bclos = (
        None
        if (live_fns is None)
        else xa_air_rt_collect_bclo_refs(xa_air_mk_mod("xa_rt_live", None, live_fns, None), None)
    )
    tmpl_bclos = xa_air_rt_bclo_refs_from_fn_lists(rt_bclo_lists, rt_mod_data, cmod0, bclo_tbl)
    bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_m4b_merge_bclos(tmpl_bclos, live_bclos))
    return [head(rr), tail(rr), bclo_refs1, kept_m, rt_pos, rt_sdefs, rt_cacc, live_fns]

# Insert each builtin closure's target function label from `bclo-refs` via `bclo-tbl` into label map `m`.
# local
def xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, m):
    if (bclo_refs is None):
        return m
    else:
        ent = xa_sb_get_val(head(bclo_refs), bclo_tbl)
        return xa_obj_add_bclo_flbls(tail(bclo_refs), bclo_tbl, (xa_sb_put(head(ent), True, m) if pairp(ent) else m))

# Build shaken x86-64 object trampolines (omitting dead GC, tail-guard, call_clo_vec, try/unwind, clone, sandbox, HW leaves).
# local
def xa_obj_x64_tramps_shaken(tc_r15_p, android_p, win64_p, ffi_p, uses_jit_p, gc_rt_p, bmi2_p, ref_m, pswap_ir):
    gc_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else (gc_rt_p if al_truthy(gc_rt_p) else xa_sb_has_p("rt_gc_entry", ref_m))
    )
    tguard_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else al_or(xa_sb_has_p("rt_tail_guard", ref_m), lambda: xa_sb_has_p("rt_tail_guard_chk", ref_m))
    )
    cvec_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_call_clo_vec", ref_m))
    try_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else al_or(xa_sb_has_p("rt_b_xa_try", ref_m), lambda: xa_sb_has_p("rt_try_catch", ref_m))
    )
    catch_p = al_or(
        xa_sb_has_p("rt_catch_barrier", ref_m),
        lambda: al_or(xa_sb_has_p("rt_unwind_return", ref_m), lambda: xa_sb_has_p("rt_bad_ret", ref_m))
    )
    clone_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_clone_thread", ref_m))
    sblj_p = (
        uses_jit_p
        if al_truthy(uses_jit_p)
        else (
            try_p
            if al_truthy(try_p)
            else (
                ffi_p
                if al_truthy(ffi_p)
                else al_or(xa_sb_has_p("rt_sb_longjmp", ref_m), lambda: xa_sb_has_p("rt_jit_invoke_tramp", ref_m))
            )
        )
    )
    wr_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_x64_wr_slow", ref_m))
    t0 = xa_air_m4b_tramp_clo_ir_shaken(None, tc_r15_p, gc_p, tguard_p, cvec_p, wr_p)
    t1 = (xa_air_m4b_tramp_try_unwind_ir_td(t0, tc_r15_p, ffi_p) if al_truthy(try_p) else (xa_air_m4b_tramp_catch_only_ir_td(t0, tc_r15_p) if al_truthy(catch_p) else t0))
    t2 = xa_air_m4b_tramp_par_sb_ir_shaken(t1, tc_r15_p, android_p, clone_p, sblj_p, uses_jit_p)
    t2b = (
        xa_rt_crc32c_hw_onto(t2)
        if (al_truthy(uses_jit_p) or al_truthy(xa_sb_has_p("rt_crc32c_hw", ref_m)))
        else t2
    )
    t2c0 = (
        xa_rt_x64_detect_avx2_onto(t2b)
        if (al_truthy(uses_jit_p) or
            al_truthy(xa_sb_has_p("rt_x64_detect_avx2_fma", ref_m)) or
            al_truthy(xa_sb_has_p("rt_x64_detect_avx512vl_dq", ref_m)))
        else t2b
    )
    t2c = (
        xa_rt_x64_detect_sse41_onto(t2c0)
        if (al_truthy(uses_jit_p) or
            al_truthy(xa_sb_has_p("rt_x64_detect_sse41", ref_m)) or
            al_truthy(xa_sb_has_p("rt_x64_detect_sha_ni", ref_m)))
        else t2c0
    )
    t3 = (
        xa_air_m4b_tramp_shani_only_ir(t2c)
        if (al_truthy(uses_jit_p) or
            al_truthy(xa_sb_has_p("rt_sha256_blocks_shani", ref_m)) or
            al_truthy(xa_sb_has_p("rt_sha1_blocks_shani", ref_m)))
        else t2c
    )
    tb0 = xa_append_fast(reverse(t3), pswap_ir)
    aead_p = (
        (
            uses_jit_p
            if al_truthy(uses_jit_p)
            else al_or(
                xa_sb_has_p("rt_aead_hw_probe", ref_m),
                lambda: al_or(
                    xa_sb_has_p("rt_sha512_hw_probe", ref_m),
                    lambda: al_or(
                        xa_sb_has_p("rt_pqc_hw_probe", ref_m),
                        lambda: al_or(
                            xa_sb_has_p("rt_aead_aes128_ecb_hw", ref_m),
                            lambda: al_or(
                                xa_sb_has_p("rt_aead_aes_ecb_hw", ref_m),
                                lambda: al_or(
                                    xa_sb_has_p("rt_aead_aes128_cbcmac_hw", ref_m),
                                    lambda: al_or(
                                        xa_sb_has_p("rt_aead_aes128_ctr_hw", ref_m),
                                        lambda: al_or(
                                            xa_sb_has_p("rt_aead_aes128_gcm_hw", ref_m),
                                            lambda: al_or(
                                                xa_sb_has_p("rt_aead_aes256_gcm_hw", ref_m),
                                                lambda: al_or(
                                                    xa_sb_has_p("rt_aead_chacha20_avx2", ref_m),
                                                    lambda: al_or(
                                                        xa_sb_has_p("rt_aead_aes256_gcm_siv_hw", ref_m),
                                                        lambda: xa_sb_has_p("rt_argon2_fill_block_avx2", ref_m)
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
        if (not al_truthy(win64_p))
        else None
    )
    tb1 = (xa_append_fast(tb0, xa_rt_aead_x64_ir()) if al_truthy(aead_p) else tb0)
    tb2 = (
        xa_append_fast(tb1, xa_rt_ecc_x64_ir())
        if ((not al_truthy(win64_p)) and
            (al_truthy(uses_jit_p) or al_truthy(xa_sb_has_p("rt_ecc_hw_probe", ref_m))))
        else tb1
    )
    tb3 = (
        xa_append_fast(tb2, xa_rt_modexp_x64_ir())
        if ((not al_truthy(win64_p)) and
            (al_truthy(uses_jit_p) or al_truthy(xa_sb_has_p("rt_modexp_hw_probe", ref_m))))
        else tb2
    )
    if ((not al_truthy(win64_p)) and al_truthy(bmi2_p)):
        return xa_append_fast(tb3, xa_rt_ffi_bmi2_x64_ir())
    else:
        return tb3

# Emit ELF64 object bytes from `bundle`, enriching with DWARF 4 debug info (locals, params, statement lines,
# inlined subroutines) when `td` carries a `-g` source description in slot 8.
# local
# !caps: (!fs-ro !try)
def xa_obj_emit_elf_with_dbg(bundle, cmod, td):
    dbg = (nth(8, td) if (pairp(td) and (not al_truthy(xa_tgt_wasm_p(td)))) else None)
    if (dbg is None):
        return xa_obj_elf_emit(bundle)
    else:
        sp = xa_dwo_split_xdbg_bundle(bundle)
        obj = xa_obj_elf_emit(head(sp))
        tt = xa_cmod_typtbl(cmod)
        extra = [
            tail(sp),
            xa_cmod_xcmdbg(cmod),
            xa_cmod_xcmfuns(cmod),
            (head(tt) if pairp(tt) else None),
            xa_obj_b_leaf_unw(head(sp))
        ]
        return xa_dwarf_obj_add_ext(obj, dbg, extra)

# True when any runtime symbol name in `refs` belongs to the `ext-bytes` subsystem.
# local
def xa_obj_refs_use_eb_p(refs):
    if (refs is None):
        return None
    else:
        s = head(refs)
        if (stringp(s) and
            (((al_len(s) >= 13) and al_equal(al_sub(s, 0, 13), "rt_ext_bytes_")) or
                ((al_len(s) >= 17) and al_equal(al_sub(s, 0, 17), "rt_ffi_ext_bytes_")))):
            return True
        else:
            return xa_obj_refs_use_eb_p(tail(refs))

# True when `lmod` was compiled with `-Os` (`"opt-size"` stamped on its functions).
# local
def xa_obj_lmod_opt_size_p(lmod):
    fns = xa_air_mod_funcs(lmod)
    return (xa_air_v_has_attr_p(xa_air_fn_attrs(head(fns)), "opt-size") if pairp(fns) else None)

# Return `--lib` lifecycle export names: all 18 (core + ext-bytes) when `eb-p`, else the 5 core lifecycle names.
# local
def xa_obj_life_names_opt(lib_pfx, eb_p):
    if al_truthy(eb_p):
        return xa_ffi_lifecycle_names(lib_pfx)
    else:
        return xa_ffi_lifecycle_names_core(lib_pfx)

# Finish a Linux x86-64 ELF64 `.o` using preassembled runtime templates for all non-divergent routines.
# local
# !caps: (!fs-ro !try)
def xa_obj_finish_x64_tmpl(cmod0, top_fn, lib_p, lib_pfx, exps, exts, tgt_desc, ra_tgt, bclo_tbl, bclo_refs0, has_ffi, cmod2, u_irs, exp_ir, cb_ir, sa_p, cb_enter_ir, entry_ir, extra_roots, u_refs0, obj_alts, link_mode, kept_fns, kept_flbls, eb_p):
    _chk_chain = (
        None
        if al_equal(xa_air_rt_target_chain("x86-64"), cons("static", xa_air_rt_target_chain("x86-64-linux")))
        else raise_err("xa-obj-finish-x64-tmpl: x86-64 impl chain diverged")
    )
    hyb = xa_obj_x64_compile_rt_hybrid(tgt_desc, u_refs0, extra_roots, link_mode, bclo_refs0, bclo_tbl, cmod0, cmod2, ra_tgt)
    cmod3 = nth(0, hyb)
    rt_irs = nth(1, hyb)
    bclo_refs1 = nth(2, hyb)
    kept_m = nth(3, hyb)
    rt_pos = nth(4, hyb)
    rt_sdefs = nth(5, hyb)
    rt_cacc = nth(6, hyb)
    ipr = xa_obj_x64_init_program_ir_opts(cmod3, top_fn, None)
    modf = head(ipr)
    init_ir = tail(ipr)
    bclo_refs = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(None, modf))
    tmpl_refs = xa_obj_x64_cacc_ref_lbls(rt_cacc, {})
    code_refs = (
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
                                                                    xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, __th_8)
                                                            )(xa_obj_x64_irs_collect_ref_lbls(u_irs, __th_7))
                                                    )(xa_obj_x64_irs_collect_ref_lbls(rt_irs, __th_6))
                                            )(xa_obj_x64_collect_ref_lbls(init_ir, __th_5))
                                    )(xa_obj_x64_collect_ref_lbls(cb_ir, __th_4))
                            )(xa_obj_x64_collect_ref_lbls(exp_ir, __th_3))
                    )(xa_obj_x64_collect_ref_lbls(cb_enter_ir, __th_2))
            )(xa_obj_x64_collect_ref_lbls(entry_ir, __th_1))
    )(xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls), tmpl_refs))
    udata0 = xa_build_user_data_shaken_fns(modf, code_refs, kept_fns, kept_flbls)
    udata = (xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()) if al_truthy(sa_p) else udata0)
    pre_refs = xa_obj_x64_collect_ref_lbls(udata, code_refs)
    tramp_base = xa_obj_x64_tramps_shaken(None, None, None, (lib_p if al_truthy(lib_p) else has_ffi), None, xa_sb_has_p("rt_gc_run", kept_m), xa_rt_ffi_bmi2_needed_p(kept_m), pre_refs, None)
    pthr_ir = (
        None
        if (not al_truthy(xa_sb_has_p("rt_thr_pthread_start", pre_refs)))
        else xa_be_x64_emit_pthread_start_tramp(sa_p)
    )
    stub_refs = xa_obj_x64_collect_ref_lbls(pthr_ir, xa_obj_x64_collect_ref_lbls(tramp_base, pre_refs))
    cstubs = xa_obj_x64_compact_stubs_live_m(obj_alts, kept_m, stub_refs, {}, None)
    code_all = xa_obj_flatten_irs_rev([
        entry_ir,
        cb_enter_ir,
        exp_ir,
        cb_ir,
        xa_append_fast(tramp_base, cstubs),
        pthr_ir,
        xa_obj_flatten_irs_rev(rt_irs, None),
        xa_obj_flatten_irs_rev(u_irs, None),
        init_ir
    ], None)
    ncode = xa_norm_insts(code_all)
    live_lbls = xa_obj_x64_collect_ref_lbls(ncode, xa_obj_x64_collect_ref_lbls(udata, tmpl_refs))
    rt_base = xa_air_m4b_rt_data_shaken(bclo_refs, None, live_lbls)
    rt_pal = xa_obj_x64_shake_pal_data(xa_air_m4b_rt_data_pal_for(tgt_desc), live_lbls, None, None, None)
    rt_split = xa_rt_bss_split(xa_append_fast(rt_base, rt_pal), 0, 49)
    rt_bss_labels = tail(tail(rt_split))
    ndata = xa_norm_insts(xa_append_fast(head(rt_split), udata))
    watch = xa_obj_str_set_loop((xa_obj_life_names_opt(lib_pfx, eb_p) if al_truthy(lib_p) else ["main"]), xa_obj_str_set_loop(xa_obj_export_c_syms(exps, None), {}))
    _dup = xa_obj_x64_sdefs_check_dup(rt_sdefs, watch, xa_obj_x64_check_dup_labels(ndata, watch, xa_obj_x64_check_dup_labels(ncode, watch, {})))
    def_m = (
        lambda __th_1:
            (
                lambda __th_2:
                    (
                        lambda __th_3:
                            (
                                lambda __th_4:
                                    xa_obj_x64_sdefs_add_defs(rt_sdefs, __th_4)
                            )(xa_obj_x64_collect_defs(ndata, __th_3))
                    )(xa_obj_x64_collect_defs(ncode, __th_2))
            )(xa_rt_bss_bind_labels(rt_bss_labels, 0, __th_1))
    )(map_put({}, "xa_bss_base", True))
    _xcol = xa_obj_check_extern_collisions(exts, def_m)
    ext_syms0 = xa_obj_x64_collect_exts(ncode, def_m, {}, None)
    ext_syms = xa_append_fast(
        ext_syms0,
        xa_obj_x64_cacc_collect_exts(reverse(rt_cacc), def_m, xa_obj_str_set_loop(ext_syms0, {}), None)
    )
    _xchk = xa_obj_check_exts(ext_syms, xa_obj_allowed_exts_td(exts, tgt_desc))
    exp_csyms = xa_obj_export_c_syms(exps, None)
    gdefs = (
        xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms)
        if al_truthy(lib_p)
        else cons("main", exp_csyms)
    )
    bopts = [
        cons(sym("lib-p"), lib_p),
        cons(sym("lib-pfx"), (lib_pfx if stringp(lib_pfx) else "")),
        cons(sym("rt-bss-labels"), rt_bss_labels),
        cons(sym("target"), tgt_desc)
    ]
    bundle = xa_obj_leaf_attach(
        xa_obj_x64_emit_bundle_with_tmpl(ncode, ndata, head(tail(rt_split)), gdefs, ext_syms, bopts, rt_pos, rt_sdefs, rt_cacc),
        ncode,
        "x86-64",
        (exp_csyms if al_truthy(lib_p) else None)
    )
    return xa_obj_emit_elf_with_dbg(bundle, modf, tgt_desc)

# Emit x86-64 `rt_thr_pthread_start` trampoline when needed (tc-r15 clean on Linux `--lib-tc=r15`, else gs:).
# local
def xa_obj_x64_pthr_ir(win64_p, tc_r15_p, uses_jit_p, pre_refs, sa_p):
    if (al_truthy(win64_p) or
        ((not al_truthy(uses_jit_p)) and (not al_truthy(xa_sb_has_p("rt_thr_pthread_start", pre_refs))))):
        return None
    elif al_truthy(tc_r15_p):
        return xa_be_x64_emit_pthread_start_tramp_r15(sa_p)
    else:
        return xa_be_x64_emit_pthread_start_tramp(sa_p)

# Emit x86-64 relocatable ELF64 or PE/COFF .obj bytes from prepared cmod, user lmod, and target options.
# !caps: (!fs-ro !try)
def xa_obj_finish_x64(cmod0, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, exps, exts, tgt_desc, nursery_bytes, check_p):
    tc_r15_p = (xa_tgt_tc_r15_p(tgt_desc) if (not (tgt_desc is None)) else None)
    win64_p = (xa_tgt_win64_abi_p(tgt_desc) if (not (tgt_desc is None)) else None)
    android_p = (xa_tgt_android_p(tgt_desc) if (not (tgt_desc is None)) else None)
    ra_tgt = xa_air_ra_target_for_x64_td(tgt_desc)
    bclo_tbl = xa_air_rt_bclo_table()
    bclo_pre = xa_air_rt_collect_bclo_refs(lmod, cmod0)
    cbs = xa_ffi_collect_callbacks(cmod0)
    has_ffi = (
        al_bool((not (exps is None))) or
        (al_bool((not (exts is None))) or al_bool((not (cbs is None))))
    )
    uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod, bclo_pre)
    _jchk = (
        raise_err("Target error: --lib-tc=r15 cannot be combined with !jit")
        if (al_truthy(tc_r15_p) and
            (not al_truthy(win64_p)) and
            (not al_truthy(android_p)) and
            al_truthy(uses_jit_p))
        else True
    )
    coff_p = (xa_tgt_coff_p(tgt_desc) if (not (tgt_desc is None)) else None)
    shake_p = (
        (
            (pairp(exps) or pairp(cbs)) and
            (
                al_bool((not al_truthy(uses_jit_p))) and
                (
                    al_bool((not al_truthy(coff_p))) and
                    (
                        al_bool((not al_truthy(xa_cmod_sandbox_p(cmod0)))) and
                        al_bool((xa_cmod_xcmprof(cmod0) is None))
                    )
                )
            )
        )
        if al_truthy(lib_p)
        else None
    )
    shk_pr = (
        xa_obj_shake_user_lmod_pair(lmod, cmod0, top_fn, fn_lbl_map, lib_p, exps, cbs)
        if al_truthy(shake_p)
        else [lmod, None, None]
    )
    lmod1 = nth(0, shk_pr)
    kept_fns = nth(1, shk_pr)
    kept_flbls = nth(2, shk_pr)
    bclo_refs0 = (xa_air_rt_collect_bclo_refs(lmod1, cmod0) if al_truthy(shake_p) else bclo_pre)
    bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None)
    ur = xa_obj_x64_compile_fns_td_ir(xa_air_mod_funcs(lmod1), fn_lbl_map, data_map, cmod0, ra_tgt, tgt_desc, check_p, None)
    cmod2 = head(ur)
    u_irs = tail(ur)
    if (al_truthy(lib_p) and al_truthy(xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "freestanding"))):
        return xa_obj_emit_x64_freestanding(
            lmod1,
            cmod0,
            top_fn,
            exps,
            exts,
            cbs,
            lib_pfx,
            tgt_desc,
            fn_lbl_map,
            u_irs
        )
    else:
        skip_leaf = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "opt-o0")
        exp_ir = xa_be_x64_emit_export_c_tramps_td_data(
            exps,
            lib_pfx,
            tgt_desc,
            fn_lbl_map,
            lib_p,
            (None if al_truthy(skip_leaf) else xa_air_mod_funcs(lmod1)),
            (None if al_truthy(skip_leaf) else u_irs),
            (None if al_truthy(skip_leaf) else xa_air_mod_data(lmod1))
        )
        cb_ir = xa_be_x64_emit_callback_tramps(xa_obj_norm_cbs_for_x64_loop(cbs, None), tgt_desc, fn_lbl_map)
        sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs)
        cb_enter_ir = (
            xa_obj_x64_standalone_cb_enter_ir((tc_r15_p if al_truthy(tc_r15_p) else win64_p))
            if al_truthy(sa_p)
            else None
        )
        main_ir0 = (
            None
            if al_truthy(lib_p)
            else xa_be_x64_emit_x64_c_main_td(xa_obj_pick_entry_lbl(fn_lbl_map), tgt_desc, nursery_bytes)
        )
        u_refs0 = (None if al_truthy(uses_jit_p) else xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod1), None))
        eb_p = (
            (
                (True if (not al_truthy(xa_obj_lmod_opt_size_p(lmod1))) else xa_obj_refs_use_eb_p(u_refs0))
                if al_truthy(xa_ffi_tgt_has_eb_host_p(tgt_desc))
                else None
            )
            if al_truthy(lib_p)
            else None
        )
        entry_ir = (xa_be_x64_emit_lib_lifecycle_wrappers_td_opt(lib_pfx, tgt_desc, eb_p) if al_truthy(lib_p) else (xa_obj_x64_sa_anchor_main(main_ir0, (tc_r15_p if al_truthy(tc_r15_p) else win64_p)) if al_truthy(sa_p) else main_ir0))
        exact_p = al_bool((not al_truthy(uses_jit_p)))
        ir_refs = (
            None
            if al_truthy(uses_jit_p)
            else xa_obj_x64_irs_rt_refs(cons(entry_ir, cons(cb_enter_ir, cons(exp_ir, cons(cb_ir, u_irs)))), {}, None)
        )
        eb_roots = (xa_ffi_eb_rt_roots() if al_truthy(eb_p) else None)
        qs_p = (al_bool((not al_truthy(xa_cmod_sandbox_p(cmod2)))) if al_truthy(coff_p) else None)
        extra_roots = xa_append_fast(
            eb_roots,
            xa_obj_rt_roots_for_opts_qs(cmod2, lib_p, has_ffi, exact_p, None, qs_p, ir_refs, bclo_flbls)
        )
        ffi_fl = (cons(True, True) if al_truthy(uses_jit_p) else xa_obj_ffi_ty_flags(exps, exts, cbs))
        obj_alts = (
            None
            if al_truthy(uses_jit_p)
            else xa_air_rt_compact_obj_alts_ext(
                u_refs0,
                extra_roots,
                lib_p,
                has_ffi,
                head(ffi_fl),
                tail(ffi_fl),
                cmod2
            )
        )
        link_mode = (
            None
            if al_truthy(uses_jit_p)
            else cons((sym("compact-lib") if al_truthy(lib_p) else sym("compact")), obj_alts)
        )
        if ((not al_truthy(tc_r15_p)) and
            (not al_truthy(win64_p)) and
            (not al_truthy(uses_jit_p)) and
            ((tgt_desc is None) or al_equal(xa_tgt_name(tgt_desc), "x86-64-linux")) and
            al_truthy(xa_air_m4b_tmpl_have_p())):
            return xa_obj_finish_x64_tmpl(cmod0, top_fn, lib_p, lib_pfx, exps, exts, tgt_desc, ra_tgt, bclo_tbl, bclo_refs0, has_ffi, cmod2, u_irs, exp_ir, cb_ir, sa_p, cb_enter_ir, entry_ir, extra_roots, u_refs0, obj_alts, link_mode, kept_fns, kept_flbls, eb_p)
        else:
            rt_pr = xa_air_rt_shaken_mod_and_lbl_map_mode(tgt_desc, lmod1, extra_roots, None, link_mode)
            rt_mod = head(rt_pr)
            rt_lbl_map = tail(rt_pr)
            bclo_refs1 = xa_air_m4b_merge_bclos(bclo_refs0, xa_air_rt_collect_bclo_refs(rt_mod, cmod0))
            rt_mod_data = xa_air_mod_data(rt_mod)
            rt_dm = xa_air_build_data_map_loop(rt_mod_data, {})
            pswap = xa_obj_x64_android_pthread_swap((al_bool((not al_truthy(win64_p))) if al_truthy(tc_r15_p) else None), xa_air_mod_funcs(rt_mod))
            rr = xa_obj_x64_compile_rt_td(head(pswap), rt_lbl_map, rt_dm, cmod2, ra_tgt, tgt_desc)
            cmod3 = head(rr)
            rt_irs = tail(rr)
            ipr = (
                xa_obj_coff_init_program_ir_qs(cmod3, top_fn, tc_r15_p)
                if ((not (tgt_desc is None)) and al_truthy(xa_tgt_coff_p(tgt_desc)))
                else (lambda p: [head(p), tail(p), None])(xa_obj_x64_init_program_ir_opts(cmod3, top_fn, tc_r15_p))
            )
            modf = nth(0, ipr)
            init_ir = nth(1, ipr)
            qs_data = nth(2, ipr)
            bclo_refs = xa_air_m4b_merge_bclos(bclo_refs1, xa_air_rt_collect_bclo_refs(None, modf))
            code_refs_nt = (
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
                                                                                xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, __th_8)
                                                                        )(xa_obj_x64_irs_collect_ref_lbls(u_irs, __th_7))
                                                                )(xa_obj_x64_irs_collect_ref_lbls(rt_irs, __th_6))
                                                        )(xa_obj_x64_collect_ref_lbls(init_ir, __th_5))
                                                )(xa_obj_x64_collect_ref_lbls(cb_ir, __th_4))
                                        )(xa_obj_x64_collect_ref_lbls(exp_ir, __th_3))
                                )(xa_obj_x64_collect_ref_lbls(cb_enter_ir, __th_2))
                        )(xa_obj_x64_collect_ref_lbls(entry_ir, __th_1))
                )(xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls), {}))
                if ((qs_data is None) and (not (kept_fns is None)))
                else None
            )
            udata0 = (
                xa_build_user_data_shaken_fns(modf, code_refs_nt, kept_fns, kept_flbls)
                if (not (code_refs_nt is None))
                else xa_air_m4b_user_data_qs(modf, qs_data)
            )
            udata = (xa_append_fast(udata0, xa_obj_x64_sa_anchor_data()) if al_truthy(sa_p) else udata0)
            pre_refs = (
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
                                                                            xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, __th_8)
                                                                    )(xa_obj_x64_irs_collect_ref_lbls(u_irs, __th_7))
                                                            )(xa_obj_x64_irs_collect_ref_lbls(rt_irs, __th_6))
                                                    )(xa_obj_x64_collect_ref_lbls(init_ir, __th_5))
                                            )(xa_obj_x64_collect_ref_lbls(cb_ir, __th_4))
                                    )(xa_obj_x64_collect_ref_lbls(exp_ir, __th_3))
                            )(xa_obj_x64_collect_ref_lbls(cb_enter_ir, __th_2))
                    )(xa_obj_x64_collect_ref_lbls(entry_ir, __th_1))
            )(xa_obj_x64_collect_ref_lbls(udata, {}))
            rt_fns = xa_air_mod_funcs(rt_mod)
            tramp_base = xa_obj_x64_tramps_shaken(tc_r15_p, android_p, win64_p, (lib_p if al_truthy(lib_p) else has_ffi), uses_jit_p, xa_obj_a64_has_fn_p(rt_fns, "rt_gc_run"), xa_rt_ffi_bmi2_needed_p_fns(rt_fns), pre_refs, tail(pswap))
            pthr_ir = xa_obj_x64_pthr_ir(win64_p, tc_r15_p, uses_jit_p, pre_refs, sa_p)
            stub_refs = (
                None
                if al_truthy(uses_jit_p)
                else xa_obj_x64_collect_ref_lbls(pthr_ir, xa_obj_x64_collect_ref_lbls(tramp_base, pre_refs))
            )
            cstubs = (
                None
                if al_truthy(uses_jit_p)
                else xa_obj_x64_compact_stubs_live(obj_alts, rt_fns, stub_refs, {}, None)
            )
            code_all = xa_obj_flatten_irs_rev([
                entry_ir,
                cb_enter_ir,
                exp_ir,
                cb_ir,
                xa_append_fast(tramp_base, cstubs),
                pthr_ir,
                xa_obj_flatten_irs_rev(rt_irs, None),
                xa_obj_flatten_irs_rev(u_irs, None),
                init_ir
            ], None)
            ncode = xa_norm_insts(code_all)
            live_lbls = (
                None
                if al_truthy(uses_jit_p)
                else xa_obj_x64_collect_ref_lbls(ncode, xa_obj_x64_collect_ref_lbls(udata, {}))
            )
            rt_base = (
                xa_air_m4b_rt_data_opts(bclo_refs, None)
                if al_truthy(uses_jit_p)
                else xa_air_m4b_rt_data_shaken(bclo_refs, None, live_lbls)
            )
            rt_pal0 = xa_air_m4b_rt_data_pal_for(tgt_desc)
            rt_pal = (
                rt_pal0
                if al_truthy(uses_jit_p)
                else xa_obj_x64_shake_pal_data(rt_pal0, live_lbls, None, None, None)
            )
            rt_split = xa_rt_bss_split(xa_append_fast(xa_append_fast(rt_base, rt_pal), udata), 0, 49)
            rt_bss_labels = tail(tail(rt_split))
            ndata = xa_norm_insts(head(rt_split))
            watch = xa_obj_str_set_loop((xa_obj_life_names_opt(lib_pfx, eb_p) if al_truthy(lib_p) else ["main"]), xa_obj_str_set_loop(xa_obj_export_c_syms(exps, None), {}))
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
            _xchk = xa_obj_check_exts(ext_syms, xa_obj_allowed_exts_td(exts, tgt_desc))
            exp_csyms = xa_obj_export_c_syms(exps, None)
            gdefs = (
                xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms)
                if al_truthy(lib_p)
                else cons("main", exp_csyms)
            )
            bopts = [
                cons(sym("lib-p"), lib_p),
                cons(sym("lib-pfx"), (lib_pfx if stringp(lib_pfx) else "")),
                cons(sym("rt-bss-labels"), rt_bss_labels),
                cons(sym("tc-r15"), tc_r15_p),
                cons(sym("win64"), win64_p),
                cons(sym("target"), tgt_desc)
            ]
            bundle = xa_obj_leaf_attach(
                xa_emit_x64_obj_bundle_opts(ncode, ndata, head(tail(rt_split)), gdefs, ext_syms, bopts),
                ncode,
                "x86-64",
                (exp_csyms if al_truthy(lib_p) else None)
            )
            if ((not (tgt_desc is None)) and al_truthy(xa_tgt_coff_p(tgt_desc))):
                dbg = (nth(8, tgt_desc) if (xa_list_len(tgt_desc) > 8) else None)
                if (dbg is None):
                    return xa_obj_coff_emit(bundle)
                else:
                    sp = xa_dwo_split_xdbg_bundle(bundle)
                    tt = xa_cmod_typtbl(modf)
                    extra = [tail(sp), xa_cmod_xcmdbg(modf), xa_cmod_xcmfuns(modf), (head(tt) if pairp(tt) else None)]
                    return xa_obj_coff_emit_dbg(head(sp), dbg, extra)
            else:
                return xa_obj_emit_elf_with_dbg(bundle, modf, tgt_desc)

# Shaker roots for a JIT host object: the JIT CLI entry points, every `rt_jit_symtab` candidate and the target of
# every builtin closure (all `rt_clo_*` are emitted), so JIT-compiled units, which link against the host runtime by
# name, find the full runtime, matching the `--out-elf` JIT build.
def xa_obj_a64_jit_roots(uses_jit_p, roots):
    if al_truthy(uses_jit_p):
        bclo_tbl = xa_air_rt_bclo_table()
        return cons(
            "rt_sandbox_worker_main",
            cons(
                "rt_w2s_jit_cli_exec",
                cons(
                    "rt_w2s_jit_cli_cleanup",
                    xa_be_a64_collect_bclo_flbls(
                        map_keys(bclo_tbl),
                        bclo_tbl,
                        xa_rev_prepend(xa_air_rt_jit_syms(), roots)
                    )
                )
            )
        )
    else:
        return roots

# Add the labels of every IR list in `irs` to a membership map.
def xa_obj_a64_irs_label_set(irs, m):
    if (irs is None):
        return m
    else:
        return xa_obj_a64_irs_label_set(tail(irs), xa_obj_a64_label_set(head(irs), m))

# `rt_jit_symtab` entries for a JIT host object: every JIT candidate symbol defined by the runtime trampolines, runtime
# code, runtime data or .bss (the `--out-elf` rule), or nil for non-JIT objects, which keep the empty `(0, 0)` table.
def xa_obj_a64_jit_syms(uses_jit_p, rt_lbl_map, tramp_ir, rt_irs, rt_data0):
    if al_truthy(uses_jit_p):
        def_lbls = (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                xa_obj_a64_label_set(rt_data0, __th_3)
                        )(xa_obj_a64_irs_label_set(rt_irs, __th_2))
                )(xa_obj_a64_label_set(tramp_ir, __th_1))
        )(map_put({}, "xa_bss_base", True))
        return xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(rt_lbl_map), def_lbls, None)
    else:
        return None

# Drop the fallback `rt_pal_pthread_trampoline` raw routine form when Apple/Android substitutes the machine trampoline.
# local
def xa_obj_a64_drop_rform(rforms, nm, acc):
    if (rforms is None):
        return reverse(acc)
    else:
        f = head(rforms)
        return xa_obj_a64_drop_rform(tail(rforms), nm, (acc if al_equal(xa_air_rt_routine_name(f), nm) else cons(f, acc)))

# Raw-form twin of `xa-obj-a64-apple-pthread-swap`, returning `(rforms . extra-tramp-ir)`.
# local
def xa_obj_a64_apple_pthread_swap_rforms(pthread_p, rforms, names_m):
    if (al_truthy(pthread_p) and al_truthy(xa_sb_has_p("rt_pal_pthread_trampoline", names_m))):
        return cons(
            xa_obj_a64_drop_rform(rforms, "rt_pal_pthread_trampoline", None),
            xa_air_rt_pal_a64_pthread_tramp_ir()
        )
    else:
        return cons(rforms, None)

# Fused parallel worker: lower one raw runtime slice for `tgt-desc` and compile it to AArch64 IR lists.
# local
def xa_obj_a64_par_rt_chunk(task):
    base_id = nth(0, task)
    rforms = nth(1, task)
    tgt_desc = nth(2, task)
    sigs = nth(3, task)
    rt_lbl_map = nth(4, task)
    rt_dm = nth(5, task)
    cmodw = xa_be_a64_cmod_chunk_init(nth(6, task), base_id)
    fns = xa_air_rt_lower_routines(rforms, tgt_desc, sigs)
    rr = xa_obj_a64_compile_fns(fns, rt_lbl_map, rt_dm, cmodw, xa_air_ra_target_a64(), None)
    return [tail(rr), head(rr)]

# Build vector of fused AArch64 runtime worker tasks from round-robin buckets `bmap`.
# local
def xa_obj_a64_build_rt_tasks(bmap, k, nworkers, id0, id_step, tgt_desc, sigs, rt_lbl_map, rt_dm, cmodw, acc):
    if (k >= nworkers):
        return xa_air_list_to_vec(reverse(acc))
    else:
        task = [
            (id0 + ((k + 1) * id_step)),
            reverse(xa_sb_get_val(k, bmap)),
            tgt_desc,
            sigs,
            rt_lbl_map,
            rt_dm,
            cmodw
        ]
        return xa_obj_a64_build_rt_tasks(bmap, al_wrap((k + 1)), nworkers, id0, id_step, tgt_desc, sigs, rt_lbl_map, rt_dm, cmodw, cons(task, acc))

# Merge parallel AArch64 runtime IR chunks and cmod intern pools in deterministic worker order.
# local
def xa_obj_a64_merge_rt_res(res_vec, idx, n, cmod, new_id, irs_acc, syms, symord, strs, strord, bigs, bigord, quos, data):
    if (idx >= n):
        return cons(
            xa_be_a64_cmod_merge_final(cmod, new_id, syms, symord, strs, strord, bigs, bigord, quos, data),
            irs_acc
        )
    else:
        pl = al_at(res_vec, idx)
        cm = nth(1, pl)
        csymord = xa_cmod_xcmsymord(cm)
        cstrord = xa_cmod_xcmstrord(cm)
        cbigord = xa_cmod_xcmbigord(cm)
        return xa_obj_a64_merge_rt_res(res_vec, al_wrap((idx + 1)), n, cmod, new_id, xa_append_fast(nth(0, pl), irs_acc), xa_be_a64_par_merge_intern(csymord, syms), xa_append_fast(csymord, symord), xa_be_a64_par_merge_intern(cstrord, strs), xa_append_fast(cstrord, strord), xa_be_a64_par_merge_intern(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(xa_cmod_xcmquos(cm), quos), xa_append_fast(xa_cmod_xcmdata(cm), data))

# Lower and compile shaken AArch64 runtime `rforms` in fused parallel waves (4 workers for <120, 8 for >=120).
# local
def xa_obj_a64_compile_rt_rforms(rforms, tgt_desc, sigs, rt_lbl_map, rt_dm, cmod, ra_tgt):
    n = xa_list_len(rforms)
    if ((n >= 48) and (xa_cmod_sandbox_p(cmod) is None)):
        nworkers = (8 if (n >= 120) else 4)
        id0 = xa_cmod_xcmid(cmod)
        id_step = 10000000
        bmap = xa_air_rr_deal_loop(rforms, 0, nworkers, {})
        tasks = xa_obj_a64_build_rt_tasks(bmap, 0, nworkers, id0, id_step, tgt_desc, sigs, rt_lbl_map, rt_dm, cmod, None)
        res_vec = pmap_vec(xa_obj_a64_par_rt_chunk, tasks)
        new_id = (id0 + ((nworkers + 1) * id_step))
        return xa_obj_a64_merge_rt_res(res_vec, 0, nworkers, cmod, new_id, None, xa_cmod_xcmsyms(cmod), xa_cmod_xcmsymord(cmod), xa_cmod_xcmstrs(cmod), xa_cmod_xcmstrord(cmod), xa_cmod_xcmbigs(cmod), xa_cmod_xcmbigord(cmod), xa_cmod_xcmquos(cmod), xa_cmod_xcmdata(cmod))
    else:
        return xa_obj_a64_compile_fns(xa_air_rt_lower_routines(rforms, tgt_desc, sigs), rt_lbl_map, rt_dm, cmod, ra_tgt, None)

# Emit AArch64 compact forwarding stubs using O(1) kept-routine map `names-m`.
# local
def xa_obj_a64_compact_stubs_live_m(alts, names_m, ref_m, seen, acc):
    if (alts is None):
        return acc
    else:
        edge = head(alts)
        orig = head(edge)
        alt = tail(edge)
        emit_p = (
            (
                (
                    al_bool((not al_truthy(xa_sb_has_p(orig, names_m))))
                    if al_truthy(xa_sb_has_p(alt, names_m))
                    else None
                )
                if al_truthy(xa_sb_has_p(orig, ref_m))
                else None
            )
            if (not al_truthy(xa_sb_has_p(orig, seen)))
            else None
        )
        next = (cons([sym("lbl"), orig], cons([sym("b"), alt], acc)) if al_truthy(emit_p) else acc)
        seen1 = (xa_sb_put(orig, True, seen) if al_truthy(emit_p) else seen)
        return xa_obj_a64_compact_stubs_live_m(tail(alts), names_m, ref_m, seen1, next)

# Filter label list `ks` to those registered in `bclo-tbl`.
# local
def xa_obj_a64_bclo_filter(ks, bclo_tbl, acc):
    if (ks is None):
        return acc
    else:
        return xa_obj_a64_bclo_filter(tail(ks), bclo_tbl, (cons(head(ks), acc) if al_truthy(xa_sb_has_p(head(ks), bclo_tbl)) else acc))

# Compile AArch64 user/runtime IR and validate label/extern invariants, returning (code data bss-sz gdefs bss-lbls)
# so `lmod`, `cmod`, `u-irs`, and `rt-irs` become unreachable before object assembly and serialization.
def xa_obj_a64_build_ir(cmod0, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, minos, exps, exts, tgt_desc, nursery_bytes, check_p):
    apple_p = xa_tgt_apple_p(tgt_desc)
    bclo_tbl = xa_air_rt_bclo_table()
    bclo_pre = xa_air_rt_collect_bclo_refs(lmod, cmod0)
    cbs = xa_ffi_collect_callbacks(cmod0)
    has_ffi = (
        al_bool((not (exps is None))) or
        (al_bool((not (exts is None))) or al_bool((not (cbs is None))))
    )
    uses_jit_p = xa_air_m4b_mod_uses_jit_p(lmod, bclo_pre)
    shake_p = (
        (
            (pairp(exps) or pairp(cbs)) and
            (
                al_bool((not al_truthy(uses_jit_p))) and
                (
                    al_bool((not al_truthy(xa_cmod_sandbox_p(cmod0)))) and
                    al_bool((xa_cmod_xcmprof(cmod0) is None))
                )
            )
        )
        if al_truthy(lib_p)
        else None
    )
    shk_pr = (
        xa_obj_shake_user_lmod_pair(lmod, cmod0, top_fn, fn_lbl_map, lib_p, exps, cbs)
        if al_truthy(shake_p)
        else [lmod, None, None]
    )
    lmod1 = nth(0, shk_pr)
    kept_fns = nth(1, shk_pr)
    kept_flbls = nth(2, shk_pr)
    bclo_refs0 = (xa_air_rt_collect_bclo_refs(lmod1, cmod0) if al_truthy(shake_p) else bclo_pre)
    bclo_flbls = xa_be_a64_collect_bclo_flbls(bclo_refs0, bclo_tbl, None)
    ra_tgt = xa_air_ra_target_a64()
    ur = xa_obj_a64_compile_fns_nhr(xa_air_mod_funcs(lmod1), fn_lbl_map, data_map, cmod0, ra_tgt, xa_be_a64_user_nhr_fns(xa_air_mod_funcs(lmod1), cmod0), check_p, None)
    cmod2 = head(ur)
    u_irs = tail(ur)
    if (al_truthy(lib_p) and al_truthy(xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "freestanding"))):
        return xa_obj_build_a64_freestanding_ir(lmod1, cmod0, top_fn, exps, exts, cbs, lib_pfx, fn_lbl_map, u_irs)
    else:
        skip_leaf = xa_air_v_has_attr_p(xa_air_mod_attrs(lmod), "opt-o0")
        exp_idx0 = (
            xa_be_a64_leaf_index(xa_air_mod_funcs(lmod1), u_irs, {})
            if (al_truthy(lib_p) and pairp(exps) and (not al_truthy(skip_leaf)))
            else None
        )
        exp_md = (
            xa_be_leaf_mod_data_pack(xa_air_mod_data(lmod1))
            if (al_truthy(exp_idx0) and pairp(xa_air_mod_data(lmod1)))
            else None
        )
        exp_idx = (
            map_put(exp_idx0, sym("xa-leaf-mod-data"), exp_md)
            if (al_truthy(exp_idx0) and al_truthy(exp_md))
            else exp_idx0
        )
        exp_ir = xa_obj_a64_emit_tramps_indexed(exps, lib_pfx, tgt_desc, fn_lbl_map, lib_p, exp_idx, xa_be_a64_use_lse_p(cmod0), None)
        cb_ir = xa_be_a64_emit_callback_tramps_lse(cbs, lib_p, tgt_desc, fn_lbl_map, xa_be_a64_use_lse_p(cmod0))
        sa_p = xa_obj_sa_anchor_p(lib_p, exps, cbs)
        main_ir0 = (None if al_truthy(lib_p) else (xa_be_a64_emit_darwin_main_sized(xa_obj_pick_entry_lbl(fn_lbl_map), tgt_desc, nursery_bytes) if al_truthy(apple_p) else xa_be_a64_emit_linux_c_main(xa_obj_pick_entry_lbl(fn_lbl_map), nursery_bytes)))
        u_refs0 = xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(lmod1), None)
        eb_p = (
            (
                (True if (not al_truthy(xa_obj_lmod_opt_size_p(lmod1))) else xa_obj_refs_use_eb_p(u_refs0))
                if al_truthy(xa_ffi_tgt_has_eb_host_p(tgt_desc))
                else None
            )
            if al_truthy(lib_p)
            else None
        )
        entry_ir = (xa_be_a64_emit_lib_lifecycle_wrappers_opt(lib_pfx, eb_p) if al_truthy(lib_p) else (xa_obj_a64_sa_anchor_main(main_ir0) if al_truthy(sa_p) else main_ir0))
        exact_p = al_bool((not al_truthy(uses_jit_p)))
        ir_refs = (
            None
            if al_truthy(uses_jit_p)
            else xa_obj_a64_irs_rt_refs(cons(entry_ir, cons(exp_ir, cons(cb_ir, u_irs))), {}, None)
        )
        eb_roots = (xa_ffi_eb_rt_roots() if al_truthy(eb_p) else None)
        extra_roots = xa_append_fast(
            eb_roots,
            xa_obj_a64_jit_roots(uses_jit_p, xa_obj_a64_darwin_main_roots(apple_p, lib_p, xa_obj_rt_roots_for_opts(cmod2, lib_p, has_ffi, exact_p, None, ir_refs, bclo_flbls)))
        )
        ffi_fl = (cons(True, True) if al_truthy(uses_jit_p) else xa_obj_ffi_ty_flags(exps, exts, cbs))
        obj_alts = (
            None
            if al_truthy(uses_jit_p)
            else xa_air_rt_compact_obj_alts_ext(
                u_refs0,
                extra_roots,
                lib_p,
                has_ffi,
                head(ffi_fl),
                tail(ffi_fl),
                cmod2
            )
        )
        link_mode = (
            None
            if al_truthy(uses_jit_p)
            else cons((sym("compact-lib") if al_truthy(lib_p) else sym("compact")), obj_alts)
        )
        raw = xa_air_rt_shaken_raw_from_refs_opts(tgt_desc, u_refs0, extra_roots, link_mode, None)
        rt_mod_data = nth(0, raw)
        rt_rforms0 = nth(1, raw)
        rt_sigs = nth(2, raw)
        rt_lbl_map = nth(3, raw)
        rt_names_m = xa_air_rt_rform_names_map(rt_rforms0, {})
        rt_dm = xa_be_a64_build_data_map_loop(rt_mod_data, {})
        cmod2p = xa_air_preintern_data_loop(rt_mod_data, cmod2)
        pswap = xa_obj_a64_apple_pthread_swap_rforms((apple_p if al_truthy(apple_p) else xa_tgt_android_p(tgt_desc)), rt_rforms0, rt_names_m)
        rr = xa_obj_a64_compile_rt_rforms(head(pswap), tgt_desc, rt_sigs, rt_lbl_map, rt_dm, cmod2p, ra_tgt)
        cmod3 = head(rr)
        rt_irs = tail(rr)
        ipr = xa_be_a64_init_program_ir(cmod3, top_fn, fn_lbl_map)
        modf = head(ipr)
        init_ir = tail(ipr)
        t_refs = (
            None
            if al_truthy(uses_jit_p)
            else xa_obj_a64_irs_collect_ref_lbls(rt_irs, xa_obj_a64_irs_collect_ref_lbls(u_irs, {}))
        )
        bclo_refs = (
            map_keys(bclo_tbl)
            if al_truthy(uses_jit_p)
            else xa_be_a64_merge_bclos(
                bclo_refs0,
                xa_be_a64_merge_bclos(
                    xa_obj_a64_bclo_filter(map_keys(t_refs), bclo_tbl, None),
                    xa_air_rt_bclo_refs_from_fn_lists(None, rt_mod_data, modf, bclo_tbl)
                )
            )
        )
        code_refs = (
            None
            if al_truthy(uses_jit_p)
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
                                                    xa_obj_add_bclo_flbls(bclo_refs, bclo_tbl, __th_5)
                                            )(xa_obj_a64_collect_ref_lbls(init_ir, __th_4))
                                    )(xa_obj_a64_collect_ref_lbls(cb_ir, __th_3))
                            )(xa_obj_a64_collect_ref_lbls(exp_ir, __th_2))
                    )(xa_obj_a64_collect_ref_lbls(entry_ir, __th_1))
            )(xa_obj_x64_collect_ref_lbls(xa_filter_xcmdata_live(xa_cmod_xcmdata(modf), kept_flbls), t_refs))
        )
        udata0 = xa_be_a64_x86data_to_a64_loop(
            xa_build_user_data_shaken_fns(modf, code_refs, kept_fns, kept_flbls),
            None
        )
        udata = (xa_append_fast(udata0, xa_obj_a64_sa_anchor_data()) if al_truthy(sa_p) else udata0)
        pre_refs = (None if al_truthy(uses_jit_p) else xa_obj_a64_collect_ref_lbls(udata, code_refs))
        shani_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_sha256_blocks_shani", pre_refs))
        crc32c_p = (uses_jit_p if al_truthy(uses_jit_p) else xa_sb_has_p("rt_crc32c_hw", pre_refs))
        cpu_det_p = (
            uses_jit_p
            if al_truthy(uses_jit_p)
            else (
                (xa_sb_has_p("a64_detect_cpu_features", pre_refs) if (not al_truthy(lib_p)) else None)
                if (not al_truthy(apple_p))
                else None
            )
        )
        tramp_base = xa_append_fast(
            xa_obj_a64_rt_tramps_shaken((apple_p if al_truthy(apple_p) else xa_tgt_android_p(tgt_desc)), (lib_p if al_truthy(lib_p) else has_ffi), uses_jit_p, xa_sb_has_p("rt_gc_run", rt_names_m), pre_refs, shani_p, crc32c_p, cpu_det_p),
            tail(pswap)
        )
        pthr_ir = (
            None
            if (al_truthy(apple_p) or
                ((not al_truthy(uses_jit_p)) and (not al_truthy(xa_sb_has_p("rt_thr_pthread_start", pre_refs)))))
            else xa_be_a64_emit_pthread_start_tramp()
        )
        stub_refs = (
            None
            if al_truthy(uses_jit_p)
            else xa_obj_a64_collect_ref_lbls(pthr_ir, xa_obj_a64_collect_ref_lbls(tramp_base, pre_refs))
        )
        cstubs = (
            None
            if al_truthy(uses_jit_p)
            else xa_obj_a64_compact_stubs_live_m(obj_alts, rt_names_m, stub_refs, {}, None)
        )
        tramp_ir = xa_append_fast(tramp_base, cstubs)
        code_all = xa_obj_flatten_irs_rev([
            entry_ir,
            exp_ir,
            cb_ir,
            tramp_ir,
            pthr_ir,
            xa_obj_flatten_irs_rev(rt_irs, None),
            xa_obj_flatten_irs_rev(u_irs, None),
            init_ir
        ], None)
        rt_data_pal = xa_be_a64_rt_data_pal(apple_p)
        jit_syms = xa_obj_a64_jit_syms(uses_jit_p, rt_lbl_map, tramp_ir, rt_irs, xa_append_fast(xa_be_a64_rt_data_for_opts_tgt(bclo_refs, None, tgt_desc, minos), rt_data_pal))
        rt_raw0 = xa_append_fast(xa_be_a64_rt_data_for_opts_tgt(bclo_refs, jit_syms, tgt_desc, minos), rt_data_pal)
        rt_raw = (
            rt_raw0
            if al_truthy(uses_jit_p)
            else xa_obj_a64_shake_rt_data_loop(rt_raw0, stub_refs, None, None, None, None)
        )
        rt_split = xa_rt_bss_split(rt_raw, sym("lbl"), sym("zeros"))
        data_all = xa_append_fast(head(rt_split), udata)
        exp_csyms = xa_obj_export_c_syms(exps, None)
        gdefs = (
            xa_append_fast(xa_obj_life_names_opt(lib_pfx, eb_p), exp_csyms)
            if al_truthy(lib_p)
            else cons("main", exp_csyms)
        )
        watch = xa_obj_str_set_loop(gdefs, {})
        _dup = xa_obj_a64_check_dup_labels(data_all, watch, xa_obj_a64_check_dup_labels(code_all, watch, {}))
        _xcol = xa_obj_check_extern_collisions(exts, xa_obj_a64_label_set(data_all, xa_obj_a64_label_set(code_all, xa_obj_pair_key_set(tail(tail(rt_split)), {}))))
        return [code_all, data_all, head(tail(rt_split)), gdefs, tail(tail(rt_split)), xa_cmod_xcmdbg(modf)]

# Assemble an AArch64 ObjBundle from lowered IR in its own frame so `code-all`/`data-all` die before serialization.
def xa_obj_a64_build_bundle(ir, lib_p, lib_pfx, minos, sdk, exts, tgt_desc):
    opts = [
        cons(sym("lib-p"), lib_p),
        cons(sym("lib-pfx"), (lib_pfx if stringp(lib_pfx) else "")),
        cons(sym("minos"), xa_obj_parse_ver(minos)),
        cons(sym("sdk"), xa_obj_parse_ver(sdk)),
        cons(sym("bss-lbls"), nth(4, ir))
    ]
    bundle = xa_obj_leaf_attach(
        xa_be_a64_emit_obj_bundle(nth(0, ir), nth(1, ir), nth(2, ir), nth(3, ir), None, tgt_desc, opts),
        nth(0, ir),
        "aarch64",
        xa_be_leaf_gm_exports(nth(3, ir), lib_p, lib_pfx)
    )
    _xchk = xa_obj_check_exts(xa_obj_b_exts(bundle), xa_obj_allowed_exts_td(exts, tgt_desc))
    return bundle

# Emit AArch64 relocatable ELF64 or Apple Mach-O .o bytes from prepared cmod, user lmod, and target options.
# !caps: (!fs-ro !try)
def xa_obj_finish_a64(cmod0, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, minos, sdk, exps, exts, tgt_desc, nursery_bytes, check_p):
    ir = xa_obj_a64_build_ir(cmod0, lmod, top_fn, fn_lbl_map, data_map, lib_p, lib_pfx, minos, exps, exts, tgt_desc, nursery_bytes, check_p)
    dctx = nth(5, ir)
    bundle = xa_obj_a64_build_bundle(ir, lib_p, lib_pfx, minos, sdk, exts, tgt_desc)
    dbg = (nth(8, tgt_desc) if (pairp(tgt_desc) and (not al_truthy(xa_tgt_wasm_p(tgt_desc)))) else None)
    if al_truthy(xa_tgt_apple_p(tgt_desc)):
        sp = (cons(bundle, None) if (dbg is None) else xa_dwo_split_xdbg_bundle(bundle))
        pb = xa_obj_prune_bss_bundle(head(sp))
        obj = xa_obj_leaf_apple_emit(pb, tgt_desc)
        if (dbg is None):
            return obj
        else:
            tt = xa_cmod_typtbl(cmod0)
            extra = [tail(sp), dctx, xa_cmod_xcmfuns(cmod0), (head(tt) if pairp(tt) else None), xa_obj_b_leaf_unw(pb)]
            return xa_dwarf_obj_macho_add_ext(obj, dbg, cons(xa_obj_b_locals(pb), xa_obj_b_globals(pb)), extra)
    elif (dbg is None):
        return xa_obj_elf_emit(bundle)
    else:
        sp = xa_dwo_split_xdbg_bundle(bundle)
        obj = xa_obj_elf_emit(head(sp))
        tt = xa_cmod_typtbl(cmod0)
        extra = [
            tail(sp),
            dctx,
            xa_cmod_xcmfuns(cmod0),
            (head(tt) if pairp(tt) else None),
            xa_obj_b_leaf_unw(head(sp))
        ]
        return xa_dwarf_obj_add_ext(obj, dbg, extra)

# Find the last '/' index in path string s, or -1 if none.
def xa_obj_last_slash_loop(s, i, last):
    if (i >= al_len(s)):
        return last
    else:
        return xa_obj_last_slash_loop(s, al_wrap((i + 1)), (i if al_num_eq(al_at(s, i), 47) else last))

# Return the filename basename component of a POSIX path.
def xa_obj_path_basename(p):
    idx = xa_obj_last_slash_loop(p, 0, -1)
    if (idx < 0):
        return p
    else:
        return al_sub(p, al_wrap((idx + 1)), al_len(p))

# Strip trailing underscores from an identifier string for Clang module naming.
def xa_obj_strip_trail_us(s):
    n = al_len(s)
    if ((n > 0) and al_num_eq(al_at(s, al_wrap((n - 1))), 95)):
        return xa_obj_strip_trail_us(al_sub(s, 0, al_wrap((n - 1))))
    else:
        return s

# Sanitize a filename stem into a valid Clang/Swift module identifier.
def xa_obj_sanitize_modname_loop(s, i, n, acc):
    if (i >= n):
        return acc
    else:
        c = al_at(s, i)
        if al_num_eq(c, 46):
            return acc
        elif (((c >= 65) and (c <= 90)) or
            ((c >= 97) and (c <= 122)) or
            ((c >= 48) and (c <= 57)) or
            al_num_eq(c, 95)):
            return xa_obj_sanitize_modname_loop(s, al_wrap((i + 1)), n, (acc + al_sub(s, i, al_wrap((i + 1)))))
        else:
            return xa_obj_sanitize_modname_loop(s, al_wrap((i + 1)), n, (acc + "_"))

# Split a POSIX path into its non-empty, non-"." components (acc is the reversed component list so far).
def xa_obj_path_comps_loop(p, i, seg, acc):
    if (i >= al_len(p)):
        c = al_sub(p, seg, i)
        return reverse((acc if (al_num_eq(al_len(c), 0) or al_equal(c, ".")) else cons(c, acc)))
    elif al_num_eq(al_at(p, i), 47):
        c = al_sub(p, seg, i)
        return xa_obj_path_comps_loop(p, al_wrap((i + 1)), al_wrap((i + 1)), (acc if (al_num_eq(al_len(c), 0) or al_equal(c, ".")) else cons(c, acc)))
    else:
        return xa_obj_path_comps_loop(p, al_wrap((i + 1)), seg, acc)

# Drop the common leading components of two component lists, returning (rest-a . rest-b).
def xa_obj_drop_common(a, b):
    if (pairp(a) and pairp(b) and al_equal(head(a), head(b))):
        return xa_obj_drop_common(tail(a), tail(b))
    else:
        return cons(a, b)

# Prepend one "../" per remaining modulemap-directory component onto the header suffix.
def xa_obj_dotdot_loop(n, acc):
    if (n <= 0):
        return acc
    else:
        return xa_obj_dotdot_loop(al_wrap((n - 1)), ("../" + acc))

# Join path components with "/".
def xa_obj_join_comps(cs, acc):
    if (cs is None):
        return acc
    elif al_num_eq(al_len(acc), 0):
        return xa_obj_join_comps(tail(cs), head(cs))
    else:
        return xa_obj_join_comps(tail(cs), (acc + ("/" + head(cs))))

# Return t when string s starts with "/".
def xa_obj_abs_path_p(s):
    return (al_bool((al_len(s) > 0)) and al_bool(al_num_eq(al_at(s, 0), 47)))

# Resolve "." and ".." components lexically (".." above the root stays at the root); returns the normalized list.
def xa_obj_norm_dots_loop(cs, acc):
    if (cs is None):
        return reverse(acc)
    elif al_equal(head(cs), ".."):
        return xa_obj_norm_dots_loop(tail(cs), (tail(acc) if pairp(acc) else acc))
    else:
        return xa_obj_norm_dots_loop(tail(cs), cons(head(cs), acc))

# Absolute normalized component list of path p, joining a relative p onto the absolute cwd first.
def xa_obj_abs_comps(p, cwd):
    return xa_obj_norm_dots_loop((
        xa_obj_path_comps_loop(p, 0, 0, None)
        if al_truthy(xa_obj_abs_path_p(p))
        else xa_append_fast(xa_obj_path_comps_loop(cwd, 0, 0, None), xa_obj_path_comps_loop(p, 0, 0, None))
    ), None)

# Path of the header as written inside module.modulemap (clang resolves it against the modulemap's directory):
# both paths are made absolute against cwd and normalized, then the header is referenced relative to the
# modulemap directory, or by its absolute path when cwd is unknown for a relative input.
def xa_obj_modmap_hdr_ref(modmap_path, hdr_path, cwd):
    cwd_ok = (xa_obj_abs_path_p(cwd) if stringp(cwd) else None)
    if ((not al_truthy(cwd_ok)) and
        (not (al_truthy(xa_obj_abs_path_p(modmap_path)) and al_truthy(xa_obj_abs_path_p(hdr_path))))):
        return hdr_path
    else:
        mm = xa_obj_abs_comps(modmap_path, cwd)
        mm_dir = (reverse(tail(reverse(mm))) if pairp(mm) else None)
        hc = xa_obj_abs_comps(hdr_path, cwd)
        pr = xa_obj_drop_common(mm_dir, hc)
        if pairp(tail(pr)):
            return xa_obj_dotdot_loop(xa_list_len(head(pr)), xa_obj_join_comps(tail(pr), ""))
        else:
            return ("/" + xa_obj_join_comps(hc, ""))

# Current working directory for modulemap header references, or nil when getcwd fails (or under the Stage-0 VM).
# !caps: (!fs-ro !try)
def xa_obj_safe_cwd():
    r = xa_try((lambda : sys_getcwd()))
    if (al_eq(r[0], sym("ok")) and stringp(r[1])):
        return r[1]
    else:
        return None

# Return t when s is a valid Clang/Swift modulemap module identifier (C identifier, non-keyword).
def xa_obj_modname_ok_p(s):
    return xa_ffi_modulemap_name_valid_p(s)

# Derive the modulemap module name from the header file stem (Foo.h -> Foo), else lib-pfx, else AlienModule.
def xa_obj_modmap_name(lib_pfx, hdr_path):
    b = xa_obj_path_basename(hdr_path)
    s0 = xa_obj_sanitize_modname_loop(b, 0, al_len(b), "")
    p0 = (xa_obj_strip_trail_us(lib_pfx) if stringp(lib_pfx) else "")
    if al_truthy(xa_obj_modname_ok_p(s0)):
        return s0
    elif al_truthy(xa_obj_modname_ok_p(p0)):
        return p0
    else:
        return "AlienModule"

# End-to-end multi-target object compiler with optional C99 header and Clang/Swift modulemap emission.
# !caps: (!io !fs !exec !try !jit)
def xa_compile_air_obj_opts(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes):
    return xa_compile_air_obj_opts_stash(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, None)

# Frontend, AIR-H lowering, and AIR-L optimization stage for object builds; returns only the minimized payload
# `(cmod0p lmod top-fn fn-lbl-map data-map exps exts)` so `forms` and `hmod` die before target codegen.
# !caps: (!io !fs-ro !try !jit)
def xa_obj_prep_lmod(forms, td, lib_p, pfx, minos, sdk, caps_str, shk, o2, contracts, tc_mode, allow_stash):
    return xa_obj_prep_lmod_fpc(forms, td, lib_p, pfx, minos, sdk, caps_str, shk, o2, contracts, tc_mode, allow_stash, None)

# Collect `xa-air-par-lower-chunk` results into `(funcs . data)`, propagating the first worker error in LPT bucket order if any.
# local
def xa_obj_collect_lower_res(res_vec, i: int, n: int, facc_rev, dacc_rev):
    if (i >= n):
        return xa_air_ok(cons(reverse(facc_rev), reverse(dacc_rev)))
    else:
        cr = al_vec_ref(res_vec, i)
        if al_truthy(xa_air_err_p(cr)):
            return cr
        else:
            pl = tail(cr)
            return xa_obj_collect_lower_res(res_vec, al_wrap((i + 1)), n, xa_rev_prepend(head(pl), facc_rev), xa_rev_prepend(tail(pl), dacc_rev))

# Lower `cmod` to AIR-H using deterministic LPT `pmap-vec` when `>= 64` defs and no FFI callbacks.
# local
def xa_obj_lower_cmod_par(cmod, top_fn):
    if (xa_list_len(xa_cmod_xcmfunord(cmod)) < 64):
        return xa_air_l_lower_mod_cmod_opts(cmod, top_fn, ["module", True, None])
    else:
        cb_map = xa_ffi_collect_callback_map(cmod)
        has_cb = (al_bool((not (cb_map is None))) and al_bool((al_len(cb_map) > 0)))
        if al_truthy(has_cb):
            return xa_air_l_lower_mod_cmod_opts(cmod, top_fn, ["module", True, None])
        else:
            tfn = ("xa_main" if (top_fn is None) else (top_fn if (stringp(top_fn) and (al_len(top_fn) > 0)) else (lambda ts: (ts if stringp(ts) else "xa_main"))(xa_air_ident_str(top_fn))))
            sr = xa_air_l_scan_cmod(cmod, tfn, None)
            if al_truthy(xa_air_err_p(sr)):
                return sr
            else:
                sigs = nth(0, tail(sr))
                defs = nth(1, tail(sr))
                n = xa_list_len(defs)
                pure_clo = xa_air_l_cmod_pure_clo_p(cmod, True)
                has_ext = xa_air_l_has_extern_c_sigs_p(sigs)
                mr = (
                    xa_air_par_lower_chunk([0, defs, sigs, tfn, pure_clo])
                    if (n < 64)
                    else (
                        lambda chunks:
                            (
                                lambda tasks:
                                    xa_obj_collect_lower_res(pmap_vec(xa_air_par_lower_chunk, tasks), 0, al_len(tasks), None, None)
                            )(xa_air_mk_lower_tasks(chunks, 0, sigs, tfn, pure_clo, None))
                    )(xa_air_lpt_partition(xa_air_weight_defs_loop(defs, None), xa_air_choose_nchunks(n, None)))
                )
                if al_truthy(xa_air_err_p(mr)):
                    return mr
                else:
                    fns0 = head(tail(mr))
                    fns = xa_air_l_tag_mod_locals(xa_air_l_fix_effects_opts(fns0, None), cmod, tfn, cb_map)
                    mattrs = ["target-independent"]
                    return xa_air_ok(xa_air_mk_mod("module", tail(tail(mr)), fns, mattrs))

# `xa-obj-prep-lmod` with explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for `--` CLI fallback).
# !caps: (!io !fs-ro !try !jit)
def xa_obj_prep_lmod_fpc(forms, td, lib_p, pfx, minos, sdk, caps_str, shk, o2, contracts, tc_mode, allow_stash, fp_contract):
    fs_p = (pairp(o2) and al_eq(head(o2), sym("fs")))
    o2_real = (tail(o2) if al_truthy(fs_p) else o2)
    o0_p = al_eq(o2_real, sym("o0"))
    mt_opts = xa_mt_opts_mk_cli(td, True, lib_p, pfx, minos, sdk, xa_be_a64_cli_lse_p())
    cmod0a = xa_xao_cmod_fp_contract_mode(
        xa_air_prep_cmod_mt_stash(forms, caps_str, shk, (None if al_truthy(o0_p) else o2_real), contracts, tc_mode, mt_opts, allow_stash),
        fp_contract
    )
    wdbg = (
        (nth(8, td)).get("dbg")
        if (al_truthy(xa_tgt_wasm_p(td)) and (not (nth(8, td) is None)))
        else None
    )
    odbg = (nth(8, td) if (pairp(td) and (not al_truthy(xa_tgt_wasm_p(td)))) else None)
    dctx = (xa_dws_ctx(nth(1, wdbg)) if (not (wdbg is None)) else (nth(5, odbg) if (pairp(odbg) and (xa_list_len(odbg) > 5)) else None))
    cmod0 = (cmod0a if (dctx is None) else xa_cmod_upd(cmod0a, _dbg, dctx))
    ffi = xa_cmod_ffi(cmod0)
    exts = (head(ffi) if pairp(ffi) else None)
    exps = (tail(ffi) if pairp(ffi) else None)
    top_fn = xa_air_pick_top_fn(xa_cmod_xcmfuns(cmod0), 0)
    fn_lbl_map0 = xa_air_build_fn_lbl_map(cmod0, top_fn)
    lr = xa_obj_lower_cmod_par(cmod0, top_fn)
    hmod0 = (raise_err(tail(lr)) if al_truthy(xa_air_err_p(lr)) else tail(lr))
    hmod1 = (xa_obj_no_loop_vec_mod(hmod0) if al_truthy(xa_obj_wasm_no_simd_p(td)) else hmod0)
    hmod2 = (
        xa_obj_add_fn_attr_mod(hmod1, "wasm-compact")
        if al_truthy(xa_obj_wasm_compact_p(td))
        else hmod1
    )
    hmod2b = (xa_obj_add_fn_attr_mod(hmod2, "tgt-wasm") if al_truthy(xa_tgt_wasm_p(td)) else (xa_obj_add_fn_attr_mod(hmod2, "tgt-a64") if al_truthy(xa_tgt_a64_p(td)) else hmod2))
    hmod3 = (xa_obj_add_fn_attr_mod(hmod2b, "opt-size") if al_eq(o2_real, sym("size")) else hmod2b)
    hmod4 = (
        xa_air_mk_mod(
            xa_air_mod_name(hmod3),
            xa_air_mod_data(hmod3),
            xa_air_mod_funcs(hmod3),
            cons("opt-o0", xa_air_mod_attrs(hmod3))
        )
        if al_truthy(o0_p)
        else hmod3
    )
    hmod = (
        xa_air_mk_mod(
            xa_air_mod_name(hmod4),
            xa_air_mod_data(hmod4),
            xa_air_mod_funcs(hmod4),
            cons("freestanding", xa_air_mod_attrs(hmod4))
        )
        if al_truthy(fs_p)
        else hmod4
    )
    mod_data = xa_air_mod_data(hmod)
    data_map = xa_air_build_data_map_loop(mod_data, {})
    lmod0 = xa_air_opt_compile_hmod(o0_p, hmod)
    lmod = (xa_obj_wasm_unspec_print_mod(lmod0) if al_truthy(xa_tgt_wasm_p(td)) else lmod0)
    lfuncs = xa_air_mod_funcs(lmod)
    fn_lbl_map = xa_air_reg_lifted_lams_loop(lfuncs, fn_lbl_map0, 0)
    lam_dacc = xa_air_emit_lam_clos_loop(
        lfuncs,
        fn_lbl_map,
        top_fn,
        xa_cmod_xcmfuns(cmod0),
        xa_cmod_xcmdata(cmod0)
    )
    cmod0b = xa_cmod_upd(cmod0, _data, lam_dacc)
    cmod0p = xa_air_preintern_data_loop(mod_data, cmod0b)
    return [cmod0p, lmod, top_fn, fn_lbl_map, data_map, exps, exts]

# Rewrite `rt_b_print_str` / `rt_b_print_err_str` calls back to `rt_b_print` / `rt_b_print_err` for wasm32
# so `xa-be-wasm-spec-print-mod` applies its inline Wasm string-print specialization.
# local
def xa_obj_wasm_unspec_name(nm):
    if al_equal(nm, "rt_b_print_str"):
        return "rt_b_print"
    elif al_equal(nm, "rt_b_print_err_str"):
        return "rt_b_print_err"
    else:
        return None

# Rewrite `call.rt` instructions `i..n-1` in block instruction vector `insts` for `xa-obj-wasm-unspec-print-mod`.
# local
def xa_obj_wasm_unspec_insts(insts, i, n, acc):
    if (i >= n):
        return xa_air_list_to_vec(reverse(acc))
    else:
        ins = xa_air_v_inst_at(insts, i)
        op = str(xa_air_inst_op(ins))
        args = xa_air_inst_args(ins)
        rep = (
            xa_obj_wasm_unspec_name(str(xa_air_v_op_arg1(head(args))))
            if (al_equal(op, "call.rt") and pairp(args) and al_eq(xa_air_v_op_tag(head(args)), sym("imm-sym")))
            else None
        )
        return xa_obj_wasm_unspec_insts(insts, al_wrap((i + 1)), n, cons(
            (
                ins
                if (rep is None)
                else xa_air_mk_inst(
                    xa_air_inst_dsts(ins),
                    op,
                    cons([sym("imm-sym"), rep], tail(args)),
                    xa_air_inst_facts(ins),
                    xa_air_inst_src(ins),
                    xa_air_inst_attrs(ins)
                )
            ),
            acc
        ))

# Rewrite `tailcall.rt` terminators and block instructions `bi..nb-1` in `blks` for `xa-obj-wasm-unspec-print-mod`.
# local
def xa_obj_wasm_unspec_blks(blks, bi, nb, acc):
    if (bi >= nb):
        return xa_air_list_to_vec(reverse(acc))
    else:
        b = xa_air_v_blk_at(blks, bi)
        insts = xa_air_blk_insts(b)
        t0 = xa_air_blk_term(b)
        top = ("" if (t0 is None) else str(xa_air_term_op(t0)))
        targs = (None if (t0 is None) else xa_air_term_args(t0))
        trep = (
            xa_obj_wasm_unspec_name(str(xa_air_v_op_arg1(head(targs))))
            if (al_equal(top, "tailcall.rt") and
                pairp(targs) and
                al_eq(xa_air_v_op_tag(head(targs)), sym("imm-sym")))
            else None
        )
        t1 = (
            t0
            if (trep is None)
            else xa_air_mk_term(
                top,
                cons([sym("imm-sym"), trep], tail(targs)),
                xa_air_term_src(t0),
                xa_air_term_attrs(t0)
            )
        )
        return xa_obj_wasm_unspec_blks(blks, al_wrap((bi + 1)), nb, cons(
            xa_air_mk_blk(
                xa_air_blk_id(b),
                xa_air_blk_name(b),
                xa_air_blk_params(b),
                xa_obj_wasm_unspec_insts(insts, 0, xa_air_v_ninsts(insts), None),
                t1,
                xa_air_blk_attrs(b)
            ),
            acc
        ))

# Apply `xa-obj-wasm-unspec-blks` across all functions in `fns`.
# local
def xa_obj_wasm_unspec_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        f = head(fns)
        blks = xa_air_fn_blocks(f)
        return xa_obj_wasm_unspec_fns(tail(fns), cons(
            xa_air_mk_fn(
                xa_air_fn_name(f),
                xa_air_fn_params(f),
                xa_air_fn_rets(f),
                xa_air_fn_effects(f),
                xa_air_fn_caps(f),
                xa_obj_wasm_unspec_blks(blks, 0, xa_air_v_nblks(blks), None),
                xa_air_fn_valtbl(f),
                xa_air_fn_valord(f),
                xa_air_fn_blkidx(f),
                xa_air_fn_attrs(f)
            ),
            acc
        ))

# Restore `rt_b_print`/`rt_b_print_err` names in lowered `lmod` for wasm32 so Wasm diet specializes them inline.
# local
def xa_obj_wasm_unspec_print_mod(lmod):
    return xa_air_mk_mod(
        xa_air_mod_name(lmod),
        xa_air_mod_data(lmod),
        xa_obj_wasm_unspec_fns(xa_air_mod_funcs(lmod), None),
        xa_air_mod_attrs(lmod)
    )

# True when a wasm32 descriptor carries --wasm-no-simd (or the --wasm-embedded preset) in its slot-8 option map.
def xa_obj_wasm_no_simd_p(td):
    wo = nth(8, td)
    return (
        (al_bool((not (wo.get("no-simd") is None))) if al_truthy(xa_tgt_wasm_p(td)) else None)
        if (not (wo is None))
        else None
    )

# True when a wasm32 descriptor carries --wasm-compact in its slot-8 option map.
def xa_obj_wasm_compact_p(td):
    wo = nth(8, td)
    return (
        (al_bool((not (wo.get("compact") is None))) if al_truthy(xa_tgt_wasm_p(td)) else None)
        if (not (wo is None))
        else None
    )

# Prepend function attribute `attr` onto every user function of `hmod` (preserving order).
def xa_obj_add_fn_attr_mod(hmod, attr):
    return xa_air_mk_mod(
        xa_air_mod_name(hmod),
        xa_air_mod_data(hmod),
        xa_obj_add_fn_attr_fns(xa_air_mod_funcs(hmod), attr, None),
        xa_air_mod_attrs(hmod)
    )

# `xa-obj-add-fn-attr-mod` over a function list, preserving order.
def xa_obj_add_fn_attr_fns(fns, attr, acc):
    if (fns is None):
        return reverse(acc)
    else:
        f = head(fns)
        return xa_obj_add_fn_attr_fns(tail(fns), attr, cons(
            xa_air_mk_fn(
                xa_air_fn_name(f),
                xa_air_fn_params(f),
                xa_air_fn_rets(f),
                xa_air_fn_effects(f),
                xa_air_fn_caps(f),
                xa_air_fn_blocks(f),
                xa_air_fn_valtbl(f),
                xa_air_fn_valord(f),
                xa_air_fn_blkidx(f),
                cons(attr, xa_air_fn_attrs(f))
            ),
            acc
        ))

# Mark every user function `no-loop-vec` (the attribute of a `'no-vec` definition), so the AIR-L loop vectorizer
# keeps --wasm-no-simd loops scalar instead of emitting v.* ops the backend would reject.
def xa_obj_no_loop_vec_mod(hmod):
    return xa_air_mk_mod(
        xa_air_mod_name(hmod),
        xa_air_mod_data(hmod),
        xa_obj_no_loop_vec_fns(xa_air_mod_funcs(hmod), None),
        xa_air_mod_attrs(hmod)
    )

# xa-obj-no-loop-vec-mod over a function list, preserving order.
def xa_obj_no_loop_vec_fns(fns, acc):
    if (fns is None):
        return reverse(acc)
    else:
        f = head(fns)
        return xa_obj_no_loop_vec_fns(tail(fns), cons(
            xa_air_mk_fn(
                xa_air_fn_name(f),
                xa_air_fn_params(f),
                xa_air_fn_rets(f),
                xa_air_fn_effects(f),
                xa_air_fn_caps(f),
                xa_air_fn_blocks(f),
                xa_air_fn_valtbl(f),
                xa_air_fn_valord(f),
                xa_air_fn_blkidx(f),
                cons("no-loop-vec", xa_air_fn_attrs(f))
            ),
            acc
        ))

# Test hook (`--call xa-obj-wasm-nosimd-check-cli -- IN.air`): compile every function of the AIR-L module in IN.air
# with the wasm32 backend under --wasm-no-simd, so an explicit SIMD op or a v128 value must fail closed.
# !caps: (!io !fs-ro)
def xa_obj_wasm_nosimd_check_cli():
    pr = xa_air_parse_mod(head(xa_std_parse_lisp(read_file(head(xa_obj_cli_after_dd(sys_argv()))))))
    m = (raise_err(tail(pr)) if al_truthy(xa_air_err_p(pr)) else tail(pr))
    mc = map_put(map_put(map_put({}, "nogc", {}), "fns", {}), "wo", map_put({}, "no-simd", True))
    xa_be_wasm_compile_fns(xa_air_mod_funcs(m), None, None, True, mc, None)
    print("wasm32 --wasm-no-simd: compiled without SIMD")
    return 0

# Dispatch object backend emission by ISA in tail position so `prep` drops before serialization completes.
# !caps: (!fs-ro !exec !try)
def xa_obj_finish_isa(prep, td, lib_p, pfx, minos, sdk, nursery_bytes, check_p, shk):
    isa = xa_tgt_isa(td)
    if al_equal(isa, "x86-64"):
        return xa_obj_finish_x64(nth(0, prep), nth(1, prep), nth(2, prep), nth(3, prep), nth(4, prep), lib_p, pfx, nth(5, prep), nth(6, prep), td, nursery_bytes, check_p)
    elif al_equal(isa, "aarch64"):
        return xa_obj_finish_a64(nth(0, prep), nth(1, prep), nth(2, prep), nth(3, prep), nth(4, prep), lib_p, pfx, minos, sdk, nth(5, prep), nth(6, prep), td, nursery_bytes, check_p)
    elif al_equal(isa, "wasm32"):
        return xa_be_wasm_compile_mod_opts_v(
            nth(0, prep),
            nth(1, prep),
            nth(2, prep),
            nth(3, prep),
            nth(4, prep),
            lib_p,
            pfx,
            nth(5, prep),
            nth(6, prep),
            td,
            nursery_bytes,
            shk,
            check_p
        )
    else:
        raise RuntimeError(("xa-compile-air-obj: unsupported target ISA: " + str(isa)))

# `xa-compile-air-obj-opts` with `allow-stash` (`--eval-host`): admits the host actor stash ops for the trusted
# evaluator, the object-build twin of `xa-compile-air-m4b-elf-eval` (native macOS `build/alien-eval`).
# !caps: (!io !fs !exec !try !jit)
def xa_compile_air_obj_opts_stash(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, allow_stash):
    return xa_compile_air_obj_opts_ir(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, allow_stash, None)

# Materialize and verify user AIR before dispatching to the checked native object backend.
# !caps: (!io !fs !exec !try !jit)
def xa_compile_air_obj_opts_ir(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, allow_stash, check_p):
    return xa_compile_air_obj_opts_ir_fpc(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, allow_stash, check_p, None)

# Fail closed when an object, header, or modulemap output path already exists as a symlink, FIFO, directory, or device.
# local
# !caps: (!fs-ro !try)
def xa_obj_check_out_path_safe(path, label):
    r = xa_try((lambda : sys_lstat(path)))
    if (al_eq(al_at(r, 0), sym("ok")) and
        pairp(al_at(r, 1)) and
        (not al_num_eq((nth(2, al_at(r, 1)) & 61440), 32768))):
        raise RuntimeError(("Security error: refusing symlink or non-regular " + (label + (" path: " + path))))
    else:
        return True

# `xa-compile-air-obj-opts-ir` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil`).
# !caps: (!io !fs !exec !try !jit)
def xa_compile_air_obj_opts_ir_fpc(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, modmap_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode, nursery_bytes, allow_stash, check_p, fp_contract):
    td = (xa_tgt_lookup(tgt_desc) if stringp(tgt_desc) else tgt_desc)
    _tchk = (raise_err(("Target error: unknown target: " + str(tgt_desc))) if (td is None) else True)
    _ichk = (
        raise_err(("Target error: " + (xa_tgt_name(td) + " requires --lib (iOS targets are library-only)")))
        if (al_truthy(xa_tgt_ios_p(td)) and (not al_truthy(lib_p)))
        else True
    )
    has_hdr = (stringp(hdr_path) and al_bool((al_len(hdr_path) > 0)))
    has_mm = (stringp(modmap_path) and al_bool((al_len(modmap_path) > 0)))
    _mchk = (
        raise_err("Target error: --emit-modulemap requires --emit-header <path>")
        if (al_truthy(has_mm) and (not al_truthy(has_hdr)))
        else True
    )
    pfx = (lib_pfx if stringp(lib_pfx) else "")
    prep = xa_obj_prep_lmod_fpc(forms, td, lib_p, pfx, minos, sdk, caps_str, shk, o2, contracts, tc_mode, allow_stash, fp_contract)
    ffi = (cons(nth(5, prep), nth(6, prep)) if al_truthy(has_hdr) else None)
    fs_p = xa_air_v_has_attr_p(xa_air_mod_attrs(nth(1, prep)), "freestanding")
    has_eb = (al_bool((not al_truthy(fs_p))) if al_truthy(xa_ffi_tgt_has_eb_host_p(td)) else None)
    _verify = (xa_air_m4b_verify_user(nth(1, prep)) if al_truthy(check_p) else True)
    obj_bytes = xa_obj_finish_isa(prep, td, lib_p, pfx, minos, sdk, nursery_bytes, check_p, shk)
    hdr_text = (
        xa_ffi_emit_header_for_tgt_opts(head(ffi), tail(ffi), pfx, td, has_eb)
        if al_truthy(has_hdr)
        else None
    )
    mm_text = (
        xa_ffi_emit_modulemap(
            xa_obj_modmap_name(pfx, hdr_path),
            xa_obj_modmap_hdr_ref(modmap_path, hdr_path, xa_obj_safe_cwd())
        )
        if al_truthy(has_mm)
        else None
    )
    if al_truthy(has_hdr):
        xa_obj_check_out_path_safe(hdr_path, "--emit-header")
    else:
        True
    if al_truthy(has_mm):
        xa_obj_check_out_path_safe(modmap_path, "--emit-modulemap")
    else:
        True
    xa_obj_check_out_path_safe(out_obj_path, "--out-obj")
    if al_truthy(has_hdr):
        write_file(hdr_path, hdr_text)
    if al_truthy(has_mm):
        write_file(modmap_path, mm_text)
    xa_obj_write_file(out_obj_path, obj_bytes)
    return out_obj_path

# End-to-end multi-target object compiler: frontend -> FFI validation -> optional C99 header -> AIR-L -> live RT -> .o/.obj/.wasm.
# !caps: (!io !fs !exec !try !jit)
def xa_compile_air_obj(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, minos, sdk, caps_str, shk, o2, contracts, tc_mode):
    return xa_compile_air_obj_opts(forms, tgt_desc, out_obj_path, lib_p, lib_pfx, hdr_path, None, minos, sdk, caps_str, shk, o2, contracts, tc_mode, 4194304)

# Skip argv tokens up to and including the first "--" delimiter.
def xa_obj_cli_after_dd(av):
    if (av is None):
        return None
    elif al_equal(head(av), "--"):
        return tail(av)
    else:
        return xa_obj_cli_after_dd(tail(av))

# Match the ELF/XAO verification flag only in the first slot after the real option delimiter.
# local
def xa_cli_verify_ir_loop(av):
    if (av is None):
        return None
    else:
        a = head(av)
        rest = tail(av)
        if al_equal(a, "--"):
            return (pairp(rest) and al_equal(head(rest), "--verify-ir"))
        elif al_truthy(xa_cli_val_flag_p(a)):
            if pairp(rest):
                return xa_cli_verify_ir_loop(tail(rest))
            else:
                return None
        else:
            return xa_cli_verify_ir_loop(rest)

# Read the opt-in driver flag, returning nil in Stage-0 where sys-argv is unavailable.
# Also serves as the CLI capability probe, so older compilers cannot silently skip verification.
# !caps: (!io !try)
def xa_cli_verify_ir_p():
    r = xa_try((lambda : sys_argv()))
    if (al_eq(al_at(r, 0), sym("ok")) and pairp(al_at(r, 1))):
        return xa_cli_verify_ir_loop(tail(al_at(r, 1)))
    else:
        return None

# Split a newline-delimited manifest string into trimmed non-empty file path lines.
def xa_obj_split_lines_loop(s, i, n, cur, acc):
    if (i >= n):
        return reverse((cons(cur, acc) if (al_len(cur) > 0) else acc))
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 10) or al_num_eq(c, 13)):
            return xa_obj_split_lines_loop(s, al_wrap((i + 1)), n, "", (cons(cur, acc) if (al_len(cur) > 0) else acc))
        else:
            return xa_obj_split_lines_loop(s, al_wrap((i + 1)), n, (cur + al_sub(s, i, al_wrap((i + 1)))), acc)

# Parse all .aln source files listed in paths and concatenate their S-expression forms in order.
# !caps: !fs-ro
def xa_obj_read_forms_loop(paths, acc):
    if (paths is None):
        return reverse(acc)
    else:
        src = read_file(head(paths))
        fs = xa_std_parse_lisp(src)
        return xa_obj_read_forms_loop(tail(paths), xa_rev_prepend(fs, acc))

# Parse --call xa-compile-air-obj-cli -- ... argv into an options map (accepts nil opts as an empty map).
def xa_obj_cli_parse(av, opts):
    opts_2 = ({} if (opts is None) else opts)
    if (av is None):
        return opts_2
    else:
        a = head(av)
        rest = tail(av)
        if al_equal(a, "--target"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "target", head(rest)))
        elif al_equal(a, "--out-obj"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "out-obj", head(rest)))
        elif al_equal(a, "--gc-size"):
            if (rest is None):
                raise RuntimeError("xa-compile-air-obj-cli: missing --gc-size value")
            else:
                return xa_obj_cli_parse(tail(rest), map_put(opts_2, "gc-size", head(rest)))
        elif al_equal(a, "--lib"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "lib", True))
        elif al_equal(a, "--freestanding"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "freestanding", True))
        elif al_equal(a, "--lib-prefix"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "lib-prefix", head(rest)))
        elif al_equal(a, "--lib-tc"):
            v = ("" if (rest is None) else head(rest))
            if (al_equal(v, "gs") or al_equal(v, "r15")):
                return xa_obj_cli_parse(tail(rest), map_put(opts_2, "lib-tc", v))
            else:
                raise RuntimeError(("xa-compile-air-obj-cli: invalid --lib-tc value: " + v + " (expected gs or r15)"))
        elif ((al_len(a) > 9) and al_equal(al_sub(a, 0, 9), "--lib-tc=")):
            v = al_sub(a, 9, al_len(a))
            if (al_equal(v, "gs") or al_equal(v, "r15")):
                return xa_obj_cli_parse(rest, map_put(opts_2, "lib-tc", v))
            else:
                raise RuntimeError(("xa-compile-air-obj-cli: invalid --lib-tc value: " + v + " (expected gs or r15)"))
        elif al_equal(a, "--emit-header"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "emit-header", head(rest)))
        elif al_equal(a, "--emit-modulemap"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "emit-modulemap", head(rest)))
        elif al_equal(a, "--minos"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "minos", head(rest)))
        elif al_equal(a, "--sdk-version"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "sdk-version", head(rest)))
        elif al_equal(a, "-O0"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "o2", sym("o0")))
        elif al_equal(a, "-O1"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "o2", None))
        elif al_equal(a, "-O2"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "o2", True))
        elif al_equal(a, "-Os"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "o2", sym("size")))
        elif al_equal(a, "--caps"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "caps", head(rest)))
        elif al_equal(a, "--no-typecheck"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "tc", True))
        elif al_equal(a, "--strict-types"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "tc", sym("strict")))
        elif al_equal(a, "--strict-c-abi"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "strict-c-abi", True))
        elif al_equal(a, "--win64-leaf-tier2"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "win64-leaf-tier2", True))
        elif al_equal(a, "--shake"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "shake", True))
        elif al_equal(a, "--no-shake"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "shake", None))
        elif al_equal(a, "--check-contracts"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "contracts", True))
        elif al_equal(a, "--verify-ir"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "verify-ir", True))
        elif (al_equal(a, "--fp-contract=fast") or al_equal(a, "--fp-contract=off")):
            return xa_obj_cli_parse(rest, map_put(opts_2, "fp-contract", al_sub(a, 14, al_len(a))))
        elif al_equal(a, "--eval-host"):
            return xa_obj_cli_parse(rest, map_put(opts_2, "eval-host", True))
        elif (al_equal(a, "--a64-lse") or al_equal(a, "--no-a64-lse")):
            return xa_obj_cli_parse(rest, map_put(opts_2, "a64-lse", al_equal(a, "--a64-lse")))
        elif (al_equal(a, "--a64-dotprod") or al_equal(a, "--no-a64-dotprod")):
            return xa_obj_cli_parse(rest, opts_2)
        elif al_equal(a, "--file"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "file", head(rest)))
        elif al_equal(a, "--aln-manifest"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "manifest", head(rest)))
        elif al_equal(a, "--mod-cache"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "mod-cache", head(rest)))
        elif al_equal(a, "--mod-cache-comp-fp"):
            return xa_obj_cli_parse(tail(rest), map_put(opts_2, "mod-cache-comp-fp", head(rest)))
        elif ((al_len(a) > 7) and al_equal(al_sub(a, 0, 7), "--wasm-")):
            return xa_obj_cli_wasm_opt(a, rest, opts_2)
        else:
            return xa_dwarf_obj_cli_opt(a, rest, opts_2)

# Return the value of option `k` parsed by `xa-obj-cli-parse` over argv list `av`.
def xa_obj_cli_parse_get(av, k):
    return (xa_obj_cli_parse(av, None)).get(k)

# Parse a plain decimal wasm32 page count in 1..65536, failing closed on any non-digit or out-of-range value.
def xa_obj_cli_wasm_pages(raw, flag):
    n = (
        None
        if (al_num_eq(al_len(raw), 0) or (al_len(raw) > 5) or (not al_equal(string_find(raw, ":", 0), -1)))
        else xa_parse_uint_until((raw + ":"), 0, al_wrap((al_len(raw) + 1)), 58, 0, None)
    )
    if ((n is None) or (n < 1) or (n > 65536)):
        raise RuntimeError((flag + " expects a page count from 1 to 65536, got: " + raw))
    else:
        return n

# Parse a decimal KiB stack size in 128..16384 for `--wasm-stack-size`.
def xa_obj_cli_wasm_stack_kib(raw, flag):
    n = (
        None
        if (al_num_eq(al_len(raw), 0) or
            (al_len(raw) > 10) or
            (not al_equal(string_find(raw, ":", 0), -1)))
        else xa_parse_uint_until((raw + ":"), 0, al_wrap((al_len(raw) + 1)), 58, 0, None)
    )
    if ((n is None) or (n < 128) or (n > 16384)):
        raise RuntimeError((flag + " expects a KiB stack size from 128 to 16384, got: " + raw))
    else:
        return n

# Parse one opt-in wasm32 flag into the "wasm" option map: --wasm-no-eh, --wasm-no-simd, --wasm-no-tail-call,
# --wasm-compact, --wasm-strip, --wasm-import-memory, --wasm-min-pages <1..65536>, --wasm-max-pages <1..65536>,
# --wasm-stack-size <128..16384>, and the --wasm-embedded preset (all five embedded flags, minimal pages unless set).
def xa_obj_cli_wasm_opt(a, rest, opts):
    wo = (lambda m: ({} if (m is None) else m))(opts.get("wasm"))
    k = al_sub(a, 7, al_len(a))
    if (al_equal(k, "min-pages") or al_equal(k, "max-pages")):
        raw = ("" if (rest is None) else head(rest))
        n = xa_obj_cli_wasm_pages(raw, a)
        return xa_obj_cli_parse(tail(rest), map_put(opts, "wasm", map_put(wo, k, n)))
    elif al_equal(k, "stack-size"):
        raw = ("" if (rest is None) else head(rest))
        n = xa_obj_cli_wasm_stack_kib(raw, a)
        return xa_obj_cli_parse(tail(rest), map_put(opts, "wasm", map_put(wo, "stack-kib", n)))
    elif al_equal(k, "embedded"):
        return xa_obj_cli_parse(rest, map_put(opts, "wasm", map_put(map_put(map_put(map_put(map_put(map_put(wo, "min-pages", (lambda n: (1 if (n is None) else n))(wo.get("min-pages"))), "no-eh", True), "no-simd", True), "no-tail-call", True), "compact", True), "strip", True)))
    elif (al_equal(k, "no-eh") or
        al_equal(k, "no-simd") or
        al_equal(k, "no-tail-call") or
        al_equal(k, "compact") or
        al_equal(k, "strip") or
        al_equal(k, "import-memory")):
        return xa_obj_cli_parse(rest, map_put(opts, "wasm", map_put(wo, k, True)))
    else:
        raise RuntimeError(("xa-compile-air-obj-cli: unknown option: " + a))

# Validate the decimal size and apply the native startup minimum and page rounding.
def xa_obj_main_nursery_bytes(raw):
    if (raw is None):
        return 4194304
    else:
        n = al_len(raw)
        s = ((raw + ":") if (n <= 18) else ":")
        v = xa_parse_uint_until(s, 0, al_len(s), 58, 0, None)
        if ((v is None) or (v > 4294967296) or (not al_equal(string_find(raw, ":", 0), -1))):
            raise RuntimeError("--gc-size expects a decimal integer from 0 to 4294967296")
        else:
            bounded = (65536 if (v < 65536) else (1073741824 if (v > 1073741824) else v))
            return (al_wrap((bounded + 4095)) & -4096)

# Target-aware --gc-size nursery for an object's process entry point: xa-obj-main-nursery-bytes, rounded up to the
# 16 KiB page of Apple Silicon (Darwin / iOS arm64) so the nursery ends on a page boundary there (the 1 GiB cap and
# the 4 MiB default are already 16 KiB multiples).
def xa_obj_main_nursery_bytes_td(raw, td):
    nb = xa_obj_main_nursery_bytes(raw)
    if (pairp(td) and al_truthy(xa_tgt_apple_p(td))):
        return (al_wrap((nb + 16383)) & -16384)
    else:
        return nb

# 0-arg CLI entrypoint invoked via `alien-compiler --call xa-compile-air-obj-cli -- ...`.
# Routes freestanding `*-none` targets directly to `xa-fs-compile-cli` before hosted `--out-obj` checks.
# !caps: (!io !fs !exec !try !jit)
def xa_compile_air_obj_cli():
    av = xa_obj_cli_after_dd(sys_argv())
    if al_truthy(xa_fs_argv_freestanding_p(av)):
        return xa_fs_compile_cli(av)
    else:
        return xa_compile_air_obj_cli_hosted(av)

# Return target descriptor td with decoupled tc-r15 enabled (denies !jit via bitwise OR `fxor`; preserves OS name and trailing slots).
def xa_tgt_with_tc_r15(td):
    if ((td is None) or al_truthy(xa_tgt_tc_r15_p(td))):
        return td
    else:
        return xa_append_fast(
            [
                nth(0, td),
                nth(1, td),
                nth(2, td),
                nth(3, td),
                nth(4, td),
                nth(5, td),
                (nth(6, td) | xa_air_cap_bit("jit")),
                cons("tc-r15", nth(7, td))
            ],
            tail(tail(tail(tail(tail(tail(tail(tail(td))))))))
        )

# Return target descriptor td with the Win64 Tier-2 leaf opt-in tag on its implementation chain (slot 7), keeping
# every other slot (Section 7.7 of docs/ALIEN-LEAF-CABI-DESIGN.md).
def xa_tgt_with_win64_leaf_tier2(td):
    if ((td is None) or al_truthy(xa_tgt_impl_has_p(nth(7, td), "win64-leaf-tier2"))):
        return td
    else:
        return xa_append_fast(
            [
                nth(0, td),
                nth(1, td),
                nth(2, td),
                nth(3, td),
                nth(4, td),
                nth(5, td),
                nth(6, td),
                cons("win64-leaf-tier2", nth(7, td))
            ],
            tail(tail(tail(tail(tail(tail(tail(tail(td))))))))
        )

# Hosted `xa-compile-air-obj-cli` driver body for non-freestanding targets.
# local
# !caps: (!io !fs !exec !try !jit)
def xa_compile_air_obj_cli_hosted(av):
    return xa_compile_air_obj_cli_opts(xa_obj_cli_parse(av, xa_obj_cli_hosted_defaults()))

def xa_obj_cli_hosted_defaults():
    return map_put(map_put(map_put(map_put({}, "target", "x86-64-linux"), "caps", "all"), "shake", True), "lib-prefix", "")

# Hosted object CLI over a parsed options map (also run by the harness-only Test #12 Apple negative control).
# !caps: (!io !fs !exec !try !jit)
def xa_compile_air_obj_cli_opts(opts):
    out_obj = opts.get("out-obj")
    _ochk = (
        True
        if (stringp(out_obj) and (al_len(out_obj) > 0))
        else raise_err("xa-compile-air-obj-cli: missing --out-obj <path.o>")
    )
    man = opts.get("manifest")
    fpath = opts.get("file")
    paths = (xa_obj_split_lines_loop(read_file(man), 0, al_len(read_file(man)), "", None) if (stringp(man) and (al_len(man) > 0)) else ([fpath] if (stringp(fpath) and (al_len(fpath) > 0)) else raise_err("xa-compile-air-obj-cli: missing --file or --aln-manifest")))
    td0 = xa_tgt_lookup(opts.get("target"))
    wo = opts.get("wasm")
    _wchk = (
        True
        if ((wo is None) or (pairp(td0) and al_truthy(xa_tgt_wasm_p(td0))))
        else raise_err(("Target error: --wasm-* flags require a wasm32 target, got " + str(opts.get("target"))))
    )
    _ichk = (
        raise_err("Target error: --wasm-import-memory requires wasm32-web (wasm32-unknown-unknown), not wasm32-wasi")
        if ((not (wo is None)) and al_truthy(wo.get("import-memory")) and al_truthy(xa_tgt_wasi_p(td0)))
        else True
    )
    _mchk = (
        (
            lambda mn, mx:
                (
                    raise_err(("--wasm-min-pages (" + str(mn) + ") exceeds --wasm-max-pages (" + str(mx) + ")"))
                    if (mn > mx)
                    else True
                )
        )(wo.get("min-pages"), (lambda m: (m if numberp(m) else xa_be_wasm_max_pages()))(wo.get("max-pages")))
        if ((not (wo is None)) and numberp(wo.get("min-pages")))
        else True
    )
    tname = xa_tgt_name(td0)
    lib_p = al_bool((not (opts.get("lib") is None)))
    fs_p = al_bool((not (opts.get("freestanding") is None)))
    lib_tc = opts.get("lib-tc")
    _ltchk = (True if (lib_tc is None) else (raise_err("Target error: --lib-tc requires --lib") if (not al_truthy(lib_p)) else (raise_err(("Target error: --lib-tc is only supported on x86-64-linux --lib, got " + str(tname))) if (not al_equal(tname, "x86-64-linux")) else (raise_err("Target error: --lib-tc cannot be combined with --freestanding") if al_truthy(fs_p) else True))))
    w64t2 = opts.get("win64-leaf-tier2")
    _w64chk = (
        raise_err("Target error: --win64-leaf-tier2 requires --lib on x86-64-pc-windows-msvc")
        if (al_truthy(w64t2) and (not (al_truthy(lib_p) and al_equal(tname, "x86-64-pc-windows-msvc"))))
        else True
    )
    td0b = (xa_tgt_with_tc_r15(td0) if al_equal(lib_tc, "r15") else (xa_tgt_with_win64_leaf_tier2(td0) if al_truthy(w64t2) else td0))
    adbg = (None if (opts.get("debug-comp-dir") is None) else ((lambda d0: append(d0, [xa_dws_ctx(nth(1, d0))]))(xa_dwarf_obj_cli_dbg(opts)) if (al_truthy(xa_tgt_apple_p(td0b)) or
        al_truthy(xa_tgt_android_p(td0b)) or
        al_truthy(xa_tgt_coff_p(td0b)) or
        al_equal(tname, "x86-64-linux") or
        al_equal(tname, "aarch64-linux")) else None))
    wdbg = (
        xa_dwarf_obj_cli_dbg(opts)
        if (al_truthy(xa_tgt_wasm_p(td0b)) and (not (opts.get("debug-comp-dir") is None)))
        else None
    )
    wo1 = (wo if (wdbg is None) else map_put(({} if (wo is None) else wo), "dbg", wdbg))
    td = (xa_append_fast(td0b, [wo1]) if (not (wo1 is None)) else (xa_obj_leaf_twin_td(xa_append_fast(td0b, [adbg]), opts) if (not (adbg is None)) else xa_obj_leaf_twin_td(td0b, opts)))
    _fchk = (
        True
        if ((not al_truthy(fs_p)) or
            (al_truthy(lib_p) and
                (wo is None) and
                (al_equal(tname, "x86-64-linux") or al_equal(tname, "aarch64-linux"))))
        else raise_err(("Target error: --freestanding requires --lib on x86-64-linux or aarch64-linux, got " + str(tname)))
    )
    lib_pfx = opts.get("lib-prefix")
    hdr = opts.get("emit-header")
    modmap = opts.get("emit-modulemap")
    minos = opts.get("minos")
    sdk = opts.get("sdk-version")
    caps = opts.get("caps")
    shk = al_bool((not (opts.get("shake") is None)))
    o2 = (cons(sym("fs"), opts.get("o2")) if al_truthy(fs_p) else opts.get("o2"))
    contracts = al_bool((not (opts.get("contracts") is None)))
    tc_mode = opts.get("tc")
    gcsz = (
        "65536"
        if ((opts.get("gc-size") is None) and (not (wo is None)) and al_truthy(wo.get("compact")))
        else opts.get("gc-size")
    )
    nursery_bytes = xa_obj_main_nursery_bytes_td(gcsz, td)
    mc_dir = opts.get("mod-cache")
    mc_fp = opts.get("mod-cache-comp-fp")
    forms = (
        xa_modcache_read_forms_loop(mc_dir, mc_fp, paths, None)
        if (stringp(mc_dir) and
            (al_len(mc_dir) > 0) and
            al_truthy(xa_mc_valid_fp_p(mc_fp)) and
            al_truthy(xa_mc_dir_safe_p(mc_dir)))
        else xa_obj_read_forms_loop(paths, None)
    )
    xa_compile_air_obj_opts_ir_fpc(forms, td, out_obj, lib_p, lib_pfx, hdr, modmap, minos, sdk, caps, shk, o2, contracts, tc_mode, nursery_bytes, opts.get("eval-host"), opts.get("verify-ir"), opts.get("fp-contract"))
    if (al_truthy(xa_tgt_coff_p(td0)) or al_truthy(xa_tgt_wasm_p(td0))):
        return 0
    else:
        return xa_dwarf_obj_cli_post(opts, out_obj)

# Lowercase names of the functions an embedded-stdlib form list defines (the `(__xa_std_begin)` region that
# `xa-prep-std-forms` prepends), so the macro scratch shake can tell stdlib definitions from user roots.
def xa_umac_std_def_names(forms, acc):
    if (pairp(forms) is None):
        return acc
    else:
        f = head(forms)
        nm = (
            xa_def_hdr_name(nth(1, f))
            if (pairp(f) and
                symbolp(head(f)) and
                pairp(tail(f)) and
                al_truthy((
                    lambda hn:
                        (
                            al_equal(hn, "def") or
                            (al_equal(hn, "defun") or (al_equal(hn, "def-") or al_equal(hn, "defun-local")))
                        )
                )(string_downcase(str(head(f))))))
            else None
        )
        return xa_umac_std_def_names(tail(forms), (xa_sb_put(str(nm), True, acc) if ((not (nm is None)) and symbolp(nm)) else acc))

# Reachability roots of a macro scratch module: every function not defined by the embedded stdlib, in order.
def xa_umac_scratch_roots(names, stdset, acc):
    if (names is None):
        return reverse(acc)
    else:
        return xa_umac_scratch_roots(tail(names), stdset, (acc if al_truthy(xa_sb_has_p(head(names), stdset)) else cons(head(names), acc)))

# The defmacro expander's one-shot scratch sandbox (`xa-macro-scratch-caps`) compiles only what the walker and the
# user macros reach: every non-stdlib function stays a root, plus the variadic `apply` guard and the AIR hook-mask
# roots. The host runtime serves the runtime-to-stdlib hooks (`format-sexp`, `parse-lisp`, ...) from its own copies,
# so unreferenced embedded-stdlib functions skip lowering, verification and codegen.
def xa_umac_scratch_shake(mod, uforms, stdforms):
    stdset = xa_umac_std_def_names(stdforms, None)
    hooks = cons(
        "xa-std-proper-list-p",
        xa_air_std_roots(True, xa_air_needed_hook_mask(uforms, None, None), xa_cmod_trace_fn(mod))
    )
    r0 = xa_shake_seed_names(hooks, xa_cmod_xcmfuns(mod), None, None)
    return xa_shake_mod_finish(mod, xa_umac_scratch_roots(xa_cmod_xcmfunord(mod), stdset, None), r0)

# Fail-closed rejection for `xa-expand-module-private-macros-source`: callers treat any error (a non-zero exit) as
# "fall back to whole-bundle expansion", so every unsupported or unprovable shape raises this one prefixed error.
def xa_mpm_reject(why):
    raise RuntimeError(("NOT_PRIVATE_MODULE: " + why))

# Lowercase head name of a list form, or "" for anything that is not a pair headed by a non-nil symbol.
def xa_mpm_head(f):
    if (pairp(f) and symbolp(head(f)) and (not (head(f) is None))):
        return string_downcase(str(head(f)))
    else:
        return ""

# Split a module body into `(headers . rest)`: `(import ...)` / `(export ...)` clauses and every other form, both in
# source order; a nested `(module ...)` is rejected.
def xa_mpm_split_body(body, hdrs, rest):
    if (body is None):
        return cons(reverse(hdrs), reverse(rest))
    elif (pairp(body) is None):
        return xa_mpm_reject("module body is not a proper list")
    else:
        f = head(body)
        hn = xa_mpm_head(f)
        if al_equal(hn, "module"):
            return xa_mpm_reject("nested (module ...) form")
        elif (al_equal(hn, "import") or al_equal(hn, "export")):
            return xa_mpm_split_body(tail(body), cons(f, hdrs), rest)
        else:
            return xa_mpm_split_body(tail(body), hdrs, cons(f, rest))

# AVL set of the lowercase names of the top-level `(defmacro name ...)` forms of a module body.
def xa_mpm_macro_names(forms, acc):
    if (forms is None):
        return acc
    else:
        f = head(forms)
        if (al_equal(xa_mpm_head(f), "defmacro") and
            pairp(tail(f)) and
            symbolp(nth(1, f)) and
            (not (nth(1, f) is None))):
            return xa_mpm_macro_names(tail(forms), xa_avl_put(string_downcase(str(nth(1, f))), True, acc))
        else:
            return xa_mpm_macro_names(tail(forms), acc)

# Check the symbols of one `(export ...)` clause: `*` or a defined macro name would export a macro (rejected).
def xa_mpm_chk_export_syms(syms, mset):
    if (syms is None):
        return True
    elif (pairp(syms) is None):
        return xa_mpm_reject("malformed (export ...) clause")
    else:
        s = head(syms)
        if (symbolp(s) and (not (s is None)) and al_equal(str(s), "*")):
            return xa_mpm_reject("(export *) may export a macro")
        elif (symbolp(s) and (not (s is None)) and (not (xa_avl_get(string_downcase(str(s)), mset) is None))):
            return xa_mpm_reject(("exported defmacro " + string_downcase(str(s))))
        else:
            return xa_mpm_chk_export_syms(tail(syms), mset)

# Validate the header clauses: no export may name a macro and every clause is a proper list naming its target;
# imports are resolved (non-partially) against the supplied macro-free dependency modules.
def xa_mpm_chk_headers(hdrs, mset):
    if (hdrs is None):
        return True
    else:
        f = head(hdrs)
        hn = xa_mpm_head(f)
        if (xa_proper_list_p(f) is None):
            return xa_mpm_reject(("malformed (" + (hn + " ...) clause")))
        elif al_equal(hn, "export"):
            _c = xa_mpm_chk_export_syms(tail(f), mset)
            return xa_mpm_chk_headers(tail(hdrs), mset)
        elif (pairp(tail(f)) is None):
            return xa_mpm_reject("malformed (import ...) clause")
        else:
            return xa_mpm_chk_headers(tail(hdrs), mset)

# Exported names of the header `(export ...)` clauses, as an AVL set of lowercase strings.
def xa_mpm_export_set(hdrs, acc):
    if (hdrs is None):
        return acc
    else:
        f = head(hdrs)
        if al_equal(xa_mpm_head(f), "export"):
            return xa_mpm_export_set(tail(hdrs), xa_mpm_put_syms(tail(f), acc))
        else:
            return xa_mpm_export_set(tail(hdrs), acc)

# Add every non-nil symbol of a proper list to an AVL set of lowercase names.
def xa_mpm_put_syms(syms, acc):
    if (pairp(syms) is None):
        return acc
    else:
        return xa_mpm_put_syms(tail(syms), (
            xa_avl_put(string_downcase(str(head(syms))), True, acc)
            if (symbolp(head(syms)) and (not (head(syms) is None)))
            else acc
        ))

# AVL set of the lowercase names every top-level def form of `forms` defines.
def xa_mpm_def_names(forms, acc):
    if (forms is None):
        return acc
    else:
        nm = xa_umac_any_def_name(head(forms))
        return xa_mpm_def_names(tail(forms), (acc if (nm is None) else xa_avl_put(nm, True, acc)))

# Exported names defined before expansion that are missing afterwards (an exported helper must never be pruned).
def xa_mpm_chk_exports_kept(names, before, after):
    if (names is None):
        return True
    elif ((not (xa_avl_get(head(names), before) is None)) and (xa_avl_get(head(names), after) is None)):
        return xa_mpm_reject(("expansion dropped exported definition " + head(names)))
    else:
        return xa_mpm_chk_exports_kept(tail(names), before, after)

# Reject any `(module ...)`, `(import ...)` or `(export ...)` form a macro expansion spliced into the module body.
def xa_mpm_chk_no_decls(forms):
    if (forms is None):
        return True
    else:
        hn = xa_mpm_head(head(forms))
        if (al_equal(hn, "module") or al_equal(hn, "import") or al_equal(hn, "export")):
            return xa_mpm_reject(("macro expansion emitted (" + (hn + " ...)")))
        else:
            return xa_mpm_chk_no_decls(tail(forms))

# Pre-expansion checks of an unflattened module body (the `xa-umac-prep-opts` checks minus flattening); returns
# the first free gensym id.
def xa_mpm_body_prep(body):
    _chk = xa_check_no_internal_syms_only_opts(body, None)
    _chkx = xa_umac_chk_no_xam_defs(body)
    _clash = xa_umac_chk_fn_macro_clash(body, xa_umac_top_macro_names(body, None))
    _tmc = xa_tr_chk_macro_collide(body, None)
    return (xa_umac_max_mg_loop([body], 0) + 1)

# Post-expansion checks of the expanded module body (no spliced declarations, no internal ops), then dead private
# macro-helper pruning.
def xa_mpm_body_post(out0, hset):
    _dchk = xa_mpm_chk_no_decls(out0)
    _ichk = xa_check_no_internal_ops_opts(out0, None)
    return xa_umac_prune_dead_helpers(out0, hset)

# Reference prep: the standard frontend's checks and full (non-partial) module flattening, so every import must
# resolve to a supplied module; returns `(start-id . flattened-forms)`.
def xa_mpm_flat_prep(forms):
    _chk = xa_check_no_internal_syms_only_opts(forms, None)
    _chkx = xa_umac_chk_no_xam_defs(forms)
    _nchk = xa_mod_chk_nested_modimp(forms)
    mforms = xa_expand_modules_if_opt(forms, None, None)
    _pchk = xa_mod_enforce_privs(mforms)
    _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, None))
    _tmc = xa_tr_chk_macro_collide(mforms, None)
    return cons((xa_umac_max_mg_loop([mforms], 0) + 1), mforms)

# Reference post: strip macro-time helper copies, enforce module privacy, check internal ops, prune dead helpers.
def xa_mpm_flat_post(out0, hset):
    out1 = xa_mod_enforce_privs(xa_mh_strip(out0))
    _ichk = xa_check_no_internal_ops_opts(out1, None)
    return xa_umac_prune_dead_helpers(out1, hset)

# Collect every lowercased symbol name appearing anywhere in `stk` into an AVL set.
def xa_mpm_sym_set_loop(stk, acc):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            return xa_mpm_sym_set_loop(rem, xa_avl_put(string_downcase(str(x)), True, acc))
        elif pairp(x):
            return xa_mpm_sym_set_loop(cons(head(x), cons(tail(x), rem)), acc)
        elif vecp(x):
            return xa_mpm_sym_set_loop(xa_umac_push_vec(x, 0, al_len(x), rem), acc)
        else:
            return xa_mpm_sym_set_loop(rem, acc)

# Verify every symbol in a Wave >= 1 form list already appeared in `allowed`, is a gensym, is module-qualified, or
# names an unshadowable syntax keyword; reject dynamically synthesized unqualified symbols before Wave >= 1 runs.
def xa_mpm_chk_wave_syms_loop(stk, allowed):
    if (stk is None):
        return True
    else:
        x = head(stk)
        rem = tail(stk)
        if symbolp(x):
            low = string_downcase(str(x))
            if ((not (xa_avl_get(low, allowed) is None)) or
                (not (xa_mpm_mg_span(low) is None)) or
                (string_find(low, "/", 0) >= 0) or
                al_equal(low, "__xa_vec_lit") or
                al_equal(low, "__xa_mod_top") or
                al_equal(low, "progn") or
                al_equal(low, "quote") or
                al_equal(low, "quasiquote") or
                al_equal(low, "unquote") or
                al_equal(low, "unquote-splicing")):
                return xa_mpm_chk_wave_syms_loop(rem, allowed)
            else:
                raise RuntimeError(("multi-wave macro synthesized new symbol " + low))
        elif pairp(x):
            return xa_mpm_chk_wave_syms_loop(cons(head(x), cons(tail(x), rem)), allowed)
        elif vecp(x):
            return xa_mpm_chk_wave_syms_loop(xa_umac_push_vec(x, 0, al_len(x), rem), allowed)
        else:
            return xa_mpm_chk_wave_syms_loop(rem, allowed)

# Run the sandboxed macro waves over `forms` (sandbox batches cannot nest in `xa-try`, so the daemon-safe
# `xa-umac-run-pass-try-mpm` guards only the host-side steps and rejects multi-wave dynamic symbol synthesis);
# returns `(forms . hset)` or rejects.
# !caps: (!try !jit)
def xa_mpm_run_waves(what, forms, start_id):
    allowed = xa_mpm_sym_set_loop([forms], None)
    res = xa_umac_run_pass_try_mpm(forms, start_id, 0, None, xa_umac_total_fuel(), None, None, allowed)
    if al_truthy(head(res)):
        return tail(res)
    else:
        return xa_mpm_reject((what + (": " + (tail(res) if stringp(tail(res)) else format_sexp(tail(res))))))

# Flatten an already macro-free program exactly as a downstream build would (full non-partial flattening).
def xa_mpm_flatten(forms):
    _chk = xa_check_no_internal_ops(forms)
    _nchk = xa_mod_chk_nested_modimp(forms)
    return xa_mod_enforce_privs(xa_expand_modules_if_opt(forms, None, None))

# Gensym id span of a (lowercased) symbol name: `(start . end)` of `__mg_<digits>` (end at the `_` after the digits),
# or nil when the name carries no gensym.
def xa_mpm_mg_span(s):
    i = string_find(s, "__mg_", 0)
    if (i < 0):
        return None
    else:
        j = xa_mpm_digits_end(s, (i + 5), al_len(s))
        if ((j > (i + 5)) and (j < al_len(s)) and al_equal(al_at(s, j), 95)):
            return cons(i, j)
        else:
            return None

# Index of the first non-digit byte of `s` at or after `i`.
def xa_mpm_digits_end(s, i, n):
    if ((i < n) and (al_at(s, i) >= 48) and (al_at(s, i) <= 57)):
        return xa_mpm_digits_end(s, (i + 1), n)
    else:
        return i

# Flatten an S-expression into canonical tokens (reversed), renumbering gensym ids by first occurrence so two
# expansions that differ only in gensym numbering compare equal; `nid` counts the ids seen so far. Plain symbols
# keep their exact case (tag "s") and renumbered gensyms use their own tag "g" so they never alias a literal name.
def xa_mpm_canon_loop(stk, acc, idmap, nid):
    if (stk is None):
        return acc
    else:
        x = head(stk)
        rem = tail(stk)
        if (x is None):
            return xa_mpm_canon_loop(rem, cons(cons("n", None), acc), idmap, nid)
        elif symbolp(x):
            s = str(x)
            sp = xa_mpm_mg_span(string_downcase(s))
            if (sp is None):
                return xa_mpm_canon_loop(rem, cons(cons("s", s), acc), idmap, nid)
            else:
                id = al_sub(s, (head(sp) + 5), tail(sp))
                hit = xa_avl_get(id, idmap)
                k = (nid if (hit is None) else tail(hit))
                cs = (al_sub(s, 0, head(sp)) + ("__mg_c" + (str(k) + al_sub(s, tail(sp), al_len(s)))))
                return xa_mpm_canon_loop(rem, cons(cons("g", cs), acc), (xa_avl_put(id, k, idmap) if (hit is None) else idmap), ((nid + 1) if (hit is None) else nid))
        elif pairp(x):
            return xa_mpm_canon_loop(cons(head(x), cons(tail(x), rem)), cons(cons("p", None), acc), idmap, nid)
        elif vecp(x):
            return xa_mpm_canon_loop(xa_umac_push_vec(x, 0, al_len(x), rem), cons(cons("v", al_len(x)), acc), idmap, nid)
        else:
            return xa_mpm_canon_loop(rem, cons(cons("a", x), acc), idmap, nid)

# Compare two canonical token lists element by element (tag and payload `equal`).
def xa_mpm_tokens_eq(as_, bs):
    if ((as_ is None) and (bs is None)):
        return True
    elif ((as_ is None) or (bs is None)):
        return None
    elif (al_equal(head(head(as_)), head(head(bs))) and al_equal(tail(head(as_)), tail(head(bs)))):
        return xa_mpm_tokens_eq(tail(as_), tail(bs))
    else:
        return None

# True when two form lists are identical up to a consistent renumbering of gensym ids.
def xa_mpm_alpha_eq(a, b):
    return xa_mpm_tokens_eq(xa_mpm_canon_loop([a], None, None, 0), xa_mpm_canon_loop([b], None, None, 0))

# Unwrap an `xa-try` result vector, turning any failure into a fail-closed `NOT_PRIVATE_MODULE:` rejection.
def xa_mpm_unwrap(what, r):
    if al_equal(al_at(r, 0), sym("ok")):
        return al_at(r, 1)
    else:
        return xa_mpm_reject((what + (": " + (al_at(r, 1) if stringp(al_at(r, 1)) else format_sexp(al_at(r, 1))))))

# Validate one module form's shape (proper list, valid module name); `what` names it in the rejection.
def xa_mpm_chk_mod_shape(f, what):
    if ((not al_equal(xa_mpm_head(f), "module")) or (xa_proper_list_p(f) is None)):
        return xa_mpm_reject((what + " must be a (module ...) form"))
    elif ((pairp(tail(f)) is None) or
        (symbolp(nth(1, f)) is None) or
        (nth(1, f) is None) or
        (xa_mod_valid_name_p(string_downcase(str(nth(1, f)))) is None)):
        return xa_mpm_reject(("invalid module name in " + what))
    else:
        return True

# Validate the dependency modules preceding the target: each is a well-formed `(module ...)` with no `defmacro`
# and no nested module, so it expands identically in the reference and the module-preserving pipelines.
def xa_mpm_chk_deps(deps):
    if (tail(deps) is None):
        return True
    else:
        d = head(deps)
        _s = xa_mpm_chk_mod_shape(d, "dependency")
        _m = (
            xa_mpm_reject(("dependency module " + (string_downcase(str(nth(1, d))) + " defines a defmacro")))
            if al_truthy(xa_umac_has_defmacro_p([d]))
            else True
        )
        _n = xa_mpm_split_body(tail(tail(d)), None, None)
        return xa_mpm_chk_deps(tail(deps))

# All but the last element of a non-empty proper list, in order.
def xa_mpm_butlast(xs, acc):
    if (tail(xs) is None):
        return reverse(acc)
    else:
        return xa_mpm_butlast(tail(xs), cons(head(xs), acc))

# Last element of a non-empty proper list.
def xa_mpm_last(xs):
    if (tail(xs) is None):
        return head(xs)
    else:
        return xa_mpm_last(tail(xs))

# Expand only the private `defmacro`s of the last module of `(dep_1 ... dep_k target)` while keeping its
# `(module M (import ...) (export ...) ...)` wrapper, so a library module can be pre-expanded and cached
# independently of its importers. The `dep_i` are macro-free modules the target may import; every import must
# resolve against them (full non-partial flattening). Fails closed with `NOT_PRIVATE_MODULE: <reason>` unless the
# target exports no macro and the printed target, read back, prefixed with the deps and flattened, matches the
# standard flatten-then-expand frontend over the whole program up to gensym numbering. Returns only the target text.
# !caps: (!try !jit)
def xa_expand_module_private_macros_source(forms0):
    if ((pairp(forms0) is None) or (xa_proper_list_p(forms0) is None)):
        return xa_mpm_reject("input must be a non-empty list of (module ...) forms ending in exactly one target module")
    else:
        _d = xa_mpm_chk_deps(forms0)
        _t = xa_mpm_chk_mod_shape(xa_mpm_last(forms0), "target")
        forms = xa_mpm_unwrap("reader", xa_try((lambda : xa_norm_vec_lits(forms0))))
        deps = xa_mpm_butlast(forms, None)
        mf = xa_mpm_last(forms)
        mname = nth(1, mf)
        sp = xa_mpm_split_body(tail(tail(mf)), None, None)
        hdrs = head(sp)
        body = tail(sp)
        mset = xa_mpm_macro_names(body, None)
        if (mset is None):
            return xa_mpm_reject("module defines no defmacro")
        else:
            _h = xa_mpm_chk_headers(hdrs, mset)
            rprep = xa_mpm_unwrap("reference expansion", xa_try((lambda : xa_mpm_flat_prep(forms))))
            rres = xa_mpm_run_waves("reference expansion", tail(rprep), head(rprep))
            ref = xa_mpm_unwrap("reference expansion", xa_try((lambda : xa_mpm_flat_post(head(rres), tail(rres)))))
            bstart = xa_mpm_unwrap("private expansion", xa_try((lambda : xa_mpm_body_prep(body))))
            bres = xa_mpm_run_waves("private expansion", body, bstart)
            ebody = xa_mpm_unwrap("private expansion", xa_try((lambda : xa_mpm_body_post(head(bres), tail(bres)))))
            exps = xa_mpm_export_set(hdrs, None)
            _k = xa_mpm_chk_exports_kept(xa_avl_keys_stk([exps], None), xa_mpm_def_names(body, None), xa_mpm_def_names(ebody, None))
            _sv = (
                xa_mpm_reject("macro expansion shares a vector literal")
                if (al_truthy(xa_esq_loop(ebody, {})) or al_truthy(xa_esq_loop(ref, {})))
                else True
            )
            out = cons(sym("module"), cons(mname, xa_append_fast(hdrs, ebody)))
            txt = xa_mpm_unwrap("format", xa_try((lambda : xa_fmt_src_prog_loop([out], None, xa_std_lparen(), xa_std_rparen()))))
            back = xa_mpm_unwrap("re-read", xa_try((lambda : xa_norm_vec_lits(xa_std_parse_lisp(txt)))))
            _one = (
                True
                if (pairp(back) and (tail(back) is None))
                else xa_mpm_reject("re-read yielded more than one form")
            )
            chk = xa_mpm_unwrap("re-flatten", xa_try((lambda : xa_mpm_flatten(xa_append_fast(deps, back)))))
            if al_truthy(xa_mpm_alpha_eq(xa_norm_vec_lits(ref), xa_norm_vec_lits(chk))):
                return txt
            else:
                return xa_mpm_reject("module-preserving expansion differs from the flattened reference expansion")

