# [Alien pure view (python) | 76 fns, 0 structs | 30 effectful]
# effects: sys-exec=2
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
def al_sub(s, i, j):  # sub: byte-string slice; bytes that are not valid UTF-8 are kept as surrogate escapes
    if not isinstance(s, str): return s[i:j]
    return s.encode("utf-8", "surrogateescape")[i:j].decode("utf-8", "surrogateescape")
def al_map_get_or(m, k, d):  # preserves nil values when key is present
    if not isinstance(m, dict): raise TypeError("map-get-or: expected map")
    return m[k] if k in m else d
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Return true iff source text src contains none of the conservative actor/import/socket needles.
def xac_acr_no_needles_p(src: str, needles: XacStrlist) -> bool:
    if (needles is None):
        return True
    elif (string_find(src, head(needles), 0) >= 0):
        return None
    else:
        return xac_acr_no_needles_p(src, tail(needles))

# Conservatively check whether single-file source path is strictly actor-free for stock delegation under --acr.
# The reader folds ASCII case in every symbol (`SPAWN`, `|Import|` and `DefMacro` name the lowercase forms), so the
# lowercase needles are matched against an ASCII-lowercased copy of the source.
# !caps: (!fs-ro !try)
def xac_acr_source_actor_free_p(path: str) -> bool:
    r = xa_try((lambda : read_file(path)))
    if (not al_eq(al_at(r, 0), sym("ok"))):
        return None
    else:
        return xac_acr_no_needles_p(string_downcase(al_at(r, 1)), [
            "import",
            "load",
            "include",
            "require",
            "defmacro",
            "spawn",
            "self",
            "send",
            "recv",
            "receive",
            "monitor",
            "!actors",
            "supervisor",
            "link",
            "unlink",
            "trap-exit",
            "exit-actor",
            "epoll",
            "__acr",
            "acr-",
            "acr_",
            "unix-",
            "node-",
            "future",
            "pmap",
            "pfold",
            "par-run",
            "par-let",
            "proc-",
            "sys-exec",
            "read-line",
            "mmap-file",
            "xa-jit"
        ])

# Extract canonical manifest-safe file paths from resolved `(path . src)` pairs, returning nil if any path has CR/LF.
# local
# !caps: (!fs-ro !exec !try)
def xac_xao_pair_paths_loop(pairs: list[XacStrpair], acc: XacStrlist) -> Any:
    if (pairs is None):
        return reverse(acc)
    else:
        raw = head(head(pairs))
        p = al_or(xac_realpath(raw), lambda: raw)
        if ((string_find(p, "\n", 0) >= 0) or (string_find(p, "\r", 0) >= 0)):
            return None
        else:
            return xac_xao_pair_paths_loop(tail(pairs), cons(p, acc))

# Ordered list of all output-affecting option keys hashed into `--mod-cache` Layer-3 keys.
# local
def xac_mc_hashed_opt_keys() -> XacStrlist:
    return [
        "target",
        "o0",
        "o2",
        "opt-size",
        "o1-set",
        "shake",
        "no-shake",
        "caps",
        "pure",
        "strict-types",
        "no-typecheck",
        "strict-c-abi",
        "win64-leaf-tier2",
        "check-contracts",
        "lib",
        "lib-prefix",
        "lib-tc",
        "freestanding",
        "minos",
        "sdk-version",
        "android-api",
        "a64-lse",
        "a64-dotprod",
        "gc-size",
        "gc-max-heap",
        "fp-contract",
        "acr",
        "runtime-set",
        "acr-coop",
        "acr-rt-qos",
        "acr-workers",
        "no-actor-fastpath",
        "acr-fastpath",
        "opt",
        "opt-laws",
        "opt-bin",
        "trace",
        "wasm-no-eh",
        "wasm-no-simd",
        "wasm-no-tail-call",
        "wasm-compact",
        "wasm-strip",
        "wasm-import-memory",
        "wasm-embedded",
        "wasm-min-pages",
        "wasm-max-pages",
        "wasm-stack-size"
    ]

# Driver/routing option keys that do not alter compiled output bytes (safe to ignore in Layer-3 keys).
# local
def xac_mc_driver_opt_keys() -> XacStrlist:
    return [
        "file",
        "bin",
        "out-obj",
        "mod-cache",
        "lib-dir",
        "compiler",
        "json",
        "no-macro-cache",
        "fast",
        "native",
        "orig-file",
        "target-set",
        "_mc-dir",
        "_mc-comp-fp"
    ]

# Deny-by-default check: every active option in `opts` must be explicitly allowlisted for Layer-3 caching.
# local
def xac_mc_opts_allowed_loop(opts: XacOpts, ks: XacStrlist, hashed: XacStrlist, driver: XacStrlist) -> bool:
    if (ks is None):
        return True
    else:
        k = head(ks)
        if (opts.get(k) is None):
            return xac_mc_opts_allowed_loop(opts, tail(ks), hashed, driver)
        elif (al_truthy(xac_str_list_contains_p(hashed, k)) or al_truthy(xac_str_list_contains_p(driver, k))):
            return xac_mc_opts_allowed_loop(opts, tail(ks), hashed, driver)
        else:
            return None

# True when `opts` is a pure single-output build with only allowlisted keys (fails closed on `--opt-stats`, `--run`, `-g`, etc.).
# local
def xac_mc_art_eligible_p(opts: XacOpts) -> bool:
    out_p = al_or(opts.get("out-obj"), lambda: opts.get("bin"))
    return (
        (
            xac_mc_opts_allowed_loop(opts, map_keys(opts), xac_mc_hashed_opt_keys(), xac_mc_driver_opt_keys())
            if (al_len(out_p) > 0)
            else None
        )
        if stringp(out_p)
        else None
    )

# Canonical string encoding of one option key/value pair for `--mod-cache` key derivation.
# local
def xac_mc_opt_str(opts: XacOpts, k: str) -> str:
    v = opts.get(k)
    if (v is None):
        return ""
    elif al_eq(v, True):
        return (k + "=1\n")
    elif stringp(v):
        return (k + "=" + v + "\n")
    else:
        return (k + "=" + str(v) + "\n")

# Build the canonical frontend/target/codegen flags digest string for `--mod-cache` Layer-3 isolation.
# local
def xac_mc_art_flags_loop(opts: XacOpts, ks: XacStrlist, acc: XacStrlist) -> str:
    if (ks is None):
        return bytes_concat(reverse(acc))
    else:
        return xac_mc_art_flags_loop(opts, tail(ks), cons(xac_mc_opt_str(opts, head(ks)), acc))

# Digest `--opt` external inputs (`alien-opt` binary SHA-256 and `--opt-laws` file content SHA-256); nil fails closed.
# local
# !caps: (!fs !exec !try)
def xac_mc_opt_extra_fp(opts: XacOpts, mc_dir: str, self_dir: str) -> Any:
    if (opts.get("opt") is None):
        return ""
    else:
        ob = xac_resolve_opt_bin(opts, self_dir)
        if (head(ob) is None):
            return None
        else:
            ofp = xac_mc_comp_fp(mc_dir, tail(ob))
            if (not stringp(ofp)):
                return None
            else:
                lp = opts.get("opt-laws")
                if (lp is None):
                    return ("opt-bin-fp=" + ofp + "\n")
                else:
                    lr = xa_try((lambda : read_file(lp)))
                    if (al_eq(al_at(lr, 0), sym("ok")) and stringp(al_at(lr, 1))):
                        return ("opt-bin-fp=" + ofp + "\nopt-laws-sha=" + xac_macro_digest(al_at(lr, 1)) + "\n")
                    else:
                        return None

# Compute the strict SHA-256 Layer-3 cache key (binding CLI self-fp, compiler fp, opt inputs, all flags, and source bytes), or nil.
# local
# !caps: (!fs !exec !try)
def xac_mc_art_key(opts: XacOpts, mc_dir: str, self_fp: str, comp_fp: str, self_dir: str, src: str) -> Any:
    opt_extra = xac_mc_opt_extra_fp(opts, mc_dir, self_dir)
    if (opt_extra is None):
        return None
    else:
        fstr = xac_mc_art_flags_loop(opts, xac_mc_hashed_opt_keys(), [("kind=obj\n" if (not (opts.get("out-obj") is None)) else "kind=elf\n")])
        return xac_macro_digest(("ALNMC3\n" + self_fp + "\n" + comp_fp + "\n" + opt_extra + fstr + "\n" + str(al_len(src)) + "\n" + xac_macro_digest(src)))

# Read and verify a private mode-0600 `ALNMC3` cached binary artifact bound to `key`; returns raw bytes or nil.
# local
# !caps: (!fs-ro !try)
def xac_mc_art_read(path: str, key: str) -> Any:
    st = xac_try_lstat(path)
    if (not (al_truthy(st) and al_num_eq(nth(2, st), 33152) and (head(st) <= 134217728))):
        return None
    else:
        r = xa_try((lambda : read_file(path)))
        if (not (al_eq(al_at(r, 0), sym("ok")) and stringp(al_at(r, 1)))):
            return None
        else:
            raw = al_at(r, 1)
            n = al_len(raw)
            if ((n < 74) or
                (not al_equal(al_sub(raw, 0, 7), "ALNMC3\n")) or
                (not al_num_eq(al_at(raw, 71), 10))):
                return None
            else:
                csum = al_sub(raw, 7, 71)
                nl3 = bytes_find_byte(raw, 72, 10)
                if ((nl3 < 73) or (al_wrap((nl3 + 1)) >= n)):
                    return None
                else:
                    dlen = al_sub(raw, 72, nl3)
                    payload = al_sub(raw, al_wrap((nl3 + 1)), n)
                    want = xac_macro_digest(("ALNMC3-SUM\n" + key + "\n" + payload))
                    if (al_equal(str(al_len(payload)), dlen) and al_equal(want, csum)):
                        return payload
                    else:
                        return None

# Atomically write a key-bound mode-0600 `ALNMC3` artifact via random UUID temp + `sys-rename` + bounded pruning.
# local
# !caps: (!fs !try)
def xac_mc_art_write(dir: str, path: str, key: str, payload: str) -> Any:
    id = xac_read_proc_uuid()
    if (id is None):
        return None
    else:
        csum = xac_macro_digest(("ALNMC3-SUM\n" + key + "\n" + payload))
        hdr = ("ALNMC3\n" + csum + "\n" + str(al_len(payload)) + "\n")
        body = bytes_concat([hdr, payload])
        tmp = xac_path_join(dir, (".tmp." + id + ".mc3"))
        wr = xa_try((lambda : (sys_rename(tmp, path) if al_truthy(bytes_write_file(body, tmp, 384)) else None)))
        if (al_eq(al_at(wr, 0), sym("ok")) and al_truthy(al_at(wr, 1))):
            return xac_mc_prune_dir(dir, path)
        else:
            xa_try((lambda : sys_unlink(tmp)))
            return None

# Atomically publish a Layer-3 cache hit via zero-fork CSPRNG sibling staging + `sys-rename` when the parent directory
# is safe (falling back to a private staging dir), never following output symlinks.
# local
# !caps: (!io !fs !exec !try)
def xac_mc_publish_hit(opts: XacOpts, art_hit: str, bpair: Any, t0: int) -> int:
    is_obj = al_bool((not (opts.get("out-obj") is None)))
    out_p = (opts.get("out-obj") if al_truthy(is_obj) else opts.get("bin"))
    mode = (420 if al_truthy(is_obj) else 493)
    pdir = xac_dirname(out_p)
    uuid = (xac_read_proc_uuid() if al_truthy(xac_staging_dir_safe_for_file_p(pdir)) else None)
    fast_tmp = (xac_path_join(pdir, (".alien-out." + uuid)) if al_truthy(uuid) else None)
    if (stringp(fast_tmp) and (xac_try_lstat(fast_tmp) is None)):
        wr = xa_try((lambda : (sys_rename(fast_tmp, out_p) if al_truthy(bytes_write_file(art_hit, fast_tmp, mode)) else None)))
        ok = (al_at(wr, 1) if al_eq(al_at(wr, 0), sym("ok")) else None)
        _ul = (None if al_truthy(ok) else xa_try((lambda : sys_unlink(fast_tmp))))
        _cb = xac_cleanup_bundle(bpair)
        if al_truthy(ok):
            xac_emit_build_ok_sized(opts, out_p, "mod-cache", "", t0, al_len(art_hit))
            return 0
        else:
            return xac_err_opts(opts, "compile", ("could not publish output: " + out_p), 1, t0)
    else:
        return xac_let_ok_with(
            e((xac_cleanup_bundle(bpair), xac_err_opts(opts, "compile", e, 1, t0))[-1]),
            tmp_dir(xac_build_staging_dir(out_p))(),
            (
                lambda staged:
                    (
                        lambda wr:
                            (
                                lambda _rm:
                                    (
                                        lambda _cb:
                                            (
                                                (xac_emit_build_ok_sized(opts, out_p, "mod-cache", "", t0, al_len(art_hit)), 0)[-1]
                                                if (al_eq(al_at(wr, 0), sym("ok")) and al_truthy(al_at(wr, 1)))
                                                else xac_err_opts(opts, "compile", ("could not publish output: " + out_p), 1, t0)
                                            )
                                    )(xac_cleanup_bundle(bpair))
                            )(xac_rm_temp_dir(tmp_dir))
                    )(xa_try((lambda : (sys_rename(staged, out_p) if al_truthy(bytes_write_file(art_hit, staged, mode)) else None))))
            )(xac_path_join(tmp_dir, "out.bin"))
        )

# Execute the miss path for `--file`: run optional E-Graph opt / Tier-2 macro pass (reusing `pre-src` when non-nil),
# compile, and publish Layer-3 artifact.
# local
# !caps: (!io !fs !net !exec !try)
def xac_compile_staged_miss(eff_opts: XacOpts, compiler: str, self_dir: str, t0: int, mc_dir: Any, comp_fp: Any, art_key: Any, art_path: Any, eff_work_path: str, bpair: Any, direct_stage: Any, pre_src: Any) -> int:
    opts_mc = (
        map_put(map_put(eff_opts, "_mc-dir", mc_dir), "_mc-comp-fp", comp_fp)
        if (stringp(mc_dir) and stringp(comp_fp))
        else eff_opts
    )
    opts_w = map_put(map_put(opts_mc, "orig-file", xac_orig_label(eff_opts, "file")), "file", eff_work_path)
    rc = (
        xac_let_tagged(
            e((xac_cleanup_source_stage(direct_stage), xac_cleanup_bundle(bpair), xac_err_opts(opts_w, "opt", e, 1, t0))[-1]),
            sym("expanded"),
            mac_path,
            mpair,
            xac_macro_source_input_src(opts_w, cons(None, compiler), eff_work_path, bpair, True, pre_src),
            xac_let_ok_with(
                e((xac_cleanup_mac(mpair), xac_cleanup_source_stage(direct_stage), xac_cleanup_bundle(bpair), xac_err_opts(opts_w, "opt", e, 1, t0))[-1]),
                (opt_pair(xac_run_egraph_opt(opts_w, self_dir, mac_path)))(),
                (
                    lambda r2:
                        (xac_cleanup_opt_pair(opt_pair), xac_cleanup_mac(mpair), xac_cleanup_source_stage(direct_stage), xac_cleanup_bundle(bpair), r2)[-1]
                )(xac_do_compile_with(map_put(opts_w, "file", tail(opt_pair)), compiler, self_dir, t0))
            )
        )
        if al_truthy(opts_w.get("opt"))
        else (
            lambda mac:
                (
                    lambda mpair:
                        (
                            lambda run_opts:
                                (
                                    lambda r2:
                                        (xac_cleanup_mac(mpair), xac_cleanup_source_stage(direct_stage), xac_cleanup_bundle(bpair), r2)[-1]
                                )(xac_do_compile_with(run_opts, compiler, self_dir, t0))
                        )((map_put(opts_w, "file", tail(mpair)) if al_truthy(mpair) else opts_w))
                )((tail(mac) if al_eq(head(mac), sym("expanded")) else None))
        )(xac_macro_compile_input_src(opts_w, cons(None, compiler), eff_work_path, bpair, pre_src))
    )
    if (al_num_eq(rc, 0) and stringp(art_path) and stringp(art_key) and stringp(mc_dir)):
        out_p = al_or(eff_opts.get("out-obj"), lambda: eff_opts.get("bin"))
        rd = xa_try((lambda : read_file(out_p)))
        if (al_eq(al_at(rd, 0), sym("ok")) and stringp(al_at(rd, 1))):
            xac_mc_art_write(mc_dir, art_path, art_key, al_at(rd, 1))
    return rc

# Compile a single --file input via import bundling + optional `--mod-cache` (single batched stat, zero-disk-write Layer-3 hit).
# local
# !caps: (!io !fs !net !exec !try)
def xac_do_compile_bundled(eff_opts: XacOpts, file_p: str, compiler: str, self_dir: str, t0: int, lib_ok: bool) -> int:
    mc_res = xac_mc_resolve_dir_checked(eff_opts)
    if al_eq(head(mc_res), sym("err")):
        return xac_err_opts(eff_opts, "compile", tail(mc_res), 1, t0)
    else:
        mc_dir = (tail(mc_res) if al_eq(head(mc_res), sym("ok")) else None)
        fps = (xac_mc_dual_fps(mc_dir, compiler) if stringp(mc_dir) else None)
        comp_rec = (al_at(fps, 0) if al_truthy(fps) else None)
        comp_fp = (al_at(comp_rec, 2) if al_truthy(comp_rec) else None)
        self_fp = (al_at(fps, 1) if al_truthy(fps) else None)
        pre_mc = (
            cons(sym("ok"), cons(mc_dir, self_fp))
            if (stringp(mc_dir) and stringp(self_fp))
            else cons(sym("off"), None)
        )
        art_elig = ((xac_mc_art_eligible_p(eff_opts) if stringp(comp_fp) else None) if stringp(self_fp) else None)
        bres = xac_prepare_bundle_src_opt(
            eff_opts,
            file_p,
            lib_ok,
            self_dir,
            cons(None, compiler),
            pre_mc,
            comp_rec,
            al_bool((not al_truthy(art_elig))),
            True
        )
        if al_eq(head(bres), sym("err")):
            return xac_err_opts(eff_opts, "compile", tail(bres), 1, t0)
        elif (al_eq(head(bres), sym("raw")) or al_eq(head(bres), sym("direct-src"))):
            is_dir = al_eq(head(bres), sym("direct-src"))
            raw_src = (tail(tail(bres)) if al_truthy(is_dir) else al_at(tail(bres), 2))
            art_key = xac_mc_art_key(eff_opts, mc_dir, self_fp, comp_fp, self_dir, raw_src)
            art_path = (xac_path_join(mc_dir, ("art_" + art_key + ".mc3")) if stringp(art_key) else None)
            art_hit = (xac_mc_art_read(art_path, art_key) if stringp(art_path) else None)
            if stringp(art_hit):
                return xac_mc_publish_hit(eff_opts, art_hit, None, t0)
            else:
                mv = (
                    None
                    if al_truthy(is_dir)
                    else (
                        lambda rv:
                            xac_finish_bundle_macros(
                                eff_opts,
                                self_dir,
                                cons(None, compiler),
                                comp_rec,
                                al_at(rv, 0),
                                al_at(rv, 1)
                            )
                    )(tail(bres))
                )
                work_src = (raw_src if al_truthy(is_dir) else al_at(mv, 3))
                st_res = (
                    xac_stage_source(work_src)
                    if ((not al_truthy(is_dir)) or stringp(art_key))
                    else cons(True, None)
                )
                if (not al_truthy(head(st_res))):
                    return xac_err_opts(eff_opts, "compile", tail(st_res), 1, t0)
                else:
                    st_pair = tail(st_res)
                    bpair = (
                        None
                        if al_truthy(is_dir)
                        else cons([st_pair, al_at(mv, 0), al_at(mv, 1), al_at(mv, 2)], tail(st_pair))
                    )
                    direct_stage = (st_pair if al_truthy(is_dir) else None)
                    eff_work_path = (tail(st_pair) if al_truthy(st_pair) else head(tail(bres)))
                    return xac_compile_staged_miss(eff_opts, compiler, self_dir, t0, mc_dir, comp_fp, art_key, art_path, eff_work_path, bpair, direct_stage, (raw_src if al_truthy(is_dir) else work_src))
        elif al_eq(head(bres), sym("direct-fast")):
            return xac_compile_staged_miss(eff_opts, compiler, self_dir, t0, mc_dir, comp_fp, None, None, head(tail(bres)), None, None, tail(tail(bres)))
        else:
            is_b = al_eq(head(bres), sym("bundled"))
            bpair = (tail(bres) if al_truthy(is_b) else None)
            work_path = (tail(bpair) if al_truthy(is_b) else tail(bres))
            return xac_compile_staged_miss(eff_opts, compiler, self_dir, t0, mc_dir, comp_fp, None, None, work_path, bpair, None, None)

# Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
# local
# !caps: (!io !fs !net !exec !try)
def xac_do_compile_file_ex(opts: XacOpts, file_p: str, compiler: str, self_dir: str, t0: int, lib_ok: bool) -> int:
    want_xao = (
        al_bool((not (opts.get("xao-cache") is None))) or
        al_bool((not (opts.get("auto-xao") is None)))
    )
    acr_fp = (
        (
            (
                (
                    (
                        (
                            (
                                (xac_acr_source_actor_free_p(file_p) if (not al_truthy(xac_apple_target_p(opts))) else None)
                                if (not al_truthy(xac_a64_target_p(opts)))
                                else None
                            )
                            if (opts.get("no-actor-fastpath") is None)
                            else None
                        )
                        if (opts.get("acr-workers") is None)
                        else None
                    )
                    if (opts.get("acr-rt-qos") is None)
                    else None
                )
                if (opts.get("acr-coop") is None)
                else None
            )
            if (not al_truthy(want_xao))
            else None
        )
        if al_truthy(opts.get("acr"))
        else None
    )
    opts0 = (map_put(opts, "acr-fastpath", True) if al_truthy(acr_fp) else opts)
    eff_opts = (
        map_put(opts0, "xao-cache", xac_path_join(xac_dirname(file_p), ".alien_xao_cache"))
        if (al_truthy(opts0.get("auto-xao")) and (opts0.get("xao-cache") is None))
        else opts0
    )
    xao_dir = eff_opts.get("xao-cache")
    use_xao = (al_bool((not (xao_dir is None))) and al_bool((eff_opts.get("opt") is None)))
    if al_truthy(use_xao):
        sec_err = xac_unsupported_xao_flags_err(
            eff_opts,
            ("--auto-xao" if al_truthy(eff_opts.get("auto-xao")) else "--xao-cache")
        )
        if (not (sec_err is None)):
            return xac_err_opts(eff_opts, "compile", sec_err, 1, t0)
        else:
            dres = xac_resolve_entry_deps_ex(eff_opts, file_p, lib_ok)
            if al_eq(head(dres), sym("err")):
                return xac_err_opts(eff_opts, "compile", tail(dres), 1, t0)
            elif al_eq(head(dres), sym("direct")):
                abs_f = al_or(xac_realpath(file_p), lambda: file_p)
                return xac_do_compile_with(
                    map_put(map_put(eff_opts, "xao-files", [abs_f]), "xao-nan-fallback", True),
                    compiler,
                    self_dir,
                    t0
                )
            else:
                xpaths = xac_xao_pair_paths_loop(tail(dres), None)
                if (not (xpaths is None)):
                    return xac_do_compile_with(
                        map_put(map_put(map_put(eff_opts, "orig-file", xac_orig_label(eff_opts, "file")), "xao-files", xpaths), "xao-nan-fallback", True),
                        compiler,
                        self_dir,
                        t0
                    )
                else:
                    bsrc = xac_concat_pair_contents_loop(tail(dres), None)
                    return xac_let_ok_with(
                        e(xac_err_opts(eff_opts, "compile", e, 1, t0)),
                        (cached(xac_ensure_bundle_cached(xao_dir, bsrc)))(),
                        xac_do_compile_with(
                            map_put(map_put(map_put(eff_opts, "orig-file", xac_orig_label(eff_opts, "file")), "xao-files", [cached]), "xao-nan-fallback", True),
                            compiler,
                            self_dir,
                            t0
                        )
                    )
    else:
        return xac_do_compile_bundled(eff_opts, file_p, compiler, self_dir, t0, lib_ok)

# Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
# !caps: (!io !fs !net !exec !try)
def xac_do_compile_file(opts: XacOpts, file_p: str, compiler: str, self_dir: str, t0: int) -> int:
    return xac_do_compile_file_ex(opts, file_p, compiler, self_dir, t0, None)

# Compare precomputed stat tuples for output and input, falling back to realpath / test -ef only when size/mtime/mode match.
# local
# !caps: (!fs-ro !exec !try)
def xac_output_alias_sts_p(output: Any, out_st: Any, input: Any, in_st: Any) -> bool:
    if ((output is None) or (out_st is None) or (input is None) or (in_st is None)):
        return None
    elif ((not al_equal(nth(0, out_st), nth(0, in_st))) or
        (not al_equal(nth(1, out_st), nth(1, in_st))) or
        (not al_num_eq(nth(2, out_st), nth(2, in_st)))):
        return None
    else:
        ro = xac_realpath(output)
        ri = xac_realpath(input)
        if (al_truthy(ro) and al_truthy(ri) and al_equal(ro, ri)):
            return True
        else:
            return al_bool(al_num_eq(head(sys_exec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", output, input], "")), 0))

# Check whether output (with precomputed sys-stat tuple out-st) aliases input, falling back to shell test -ef only for distinct canonical paths sharing size/mtime/mode (hard links).
# !caps: (!fs-ro !exec !try)
def xac_output_alias_st_p(output: Any, out_st: Any, input: Any) -> bool:
    if ((output is None) or (out_st is None) or (input is None)):
        return None
    else:
        return xac_output_alias_sts_p(output, out_st, input, xac_try_stat(input))

# Check whether two existing paths refer to the same file without forking in the common non-hardlink case.
# !caps: (!fs-ro !exec !try)
def xac_output_alias_p(output: Any, input: Any) -> bool:
    if ((output is None) or (input is None)):
        return None
    else:
        return xac_output_alias_st_p(output, xac_try_stat(output), input)

# Scan every non-comment manifest entry to ensure a build output path does not alias any manifest input file.
# !caps: (!exec !fs-ro !try)
def xac_manifest_output_alias_loop(text: str, pos: int, output: str, out_st: Any, man_dir: Any) -> bool:
    if (pos >= al_len(text)):
        return None
    else:
        nl = string_find(text, "\n", pos)
        end = (al_len(text) if (nl < 0) else nl)
        entry = xac_trim(al_sub(text, pos, end))
        if ((al_len(entry) > 0) and
            (not al_num_eq(al_at(entry, 0), 35)) and
            al_truthy(xac_output_alias_st_p(output, out_st, (
                xac_path_join(man_dir, entry)
                if (al_truthy(man_dir) and
                    (not al_truthy(xac_abs_path_p(entry))) and
                    (not al_truthy(xac_regular_file_p(entry))))
                else entry
            )))):
            return True
        else:
            return xac_manifest_output_alias_loop(text, al_wrap((end + 1)), output, out_st, man_dir)

# Check whether a proposed build output aliases the compiler, source, manifest, or manifest members, reusing cached stat tuples.
# local
# !caps: (!exec !fs-ro !try)
def xac_build_output_alias_with_st_p(opts: XacOpts, output: Any, compiler: str, comp_st: Any, file_st: Any) -> bool:
    if (output is None):
        return None
    else:
        out_st = xac_try_stat(output)
        if (out_st is None):
            return None
        else:
            manifest = opts.get("manifest")
            file_p = opts.get("file")
            return al_or(
                (
                    xac_output_alias_st_p(output, out_st, compiler)
                    if (comp_st is None)
                    else xac_output_alias_sts_p(output, out_st, compiler, comp_st)
                ),
                lambda: al_or(
                    (None if (file_p is None) else (xac_output_alias_st_p(output, out_st, file_p) if (file_st is None) else xac_output_alias_sts_p(output, out_st, file_p, file_st))),
                    lambda: al_or(
                        xac_output_alias_st_p(output, out_st, manifest),
                        lambda: (
                            (
                                lambda mr:
                                    (
                                        xac_manifest_output_alias_loop(tail(mr), 0, output, out_st, (xac_dirname(manifest) if al_truthy(opts.get("xao-cache")) else None))
                                        if al_truthy(head(mr))
                                        else None
                                    )
                            )(xac_try_read_file(manifest))
                            if al_truthy(manifest)
                            else None
                        )
                    )
                )
            )

# Check whether a proposed build output aliases the compiler binary, source file, manifest, or any manifest member.
# !caps: (!exec !fs-ro !try)
def xac_build_output_alias_p(opts: XacOpts, output: Any, compiler: str) -> bool:
    return xac_build_output_alias_with_st_p(opts, output, compiler, None, None)

# Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
# `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
# their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
# `strict` (whole-program build, one flat scope) also rejects private `def-` collisions; XAO builds give every file its
# own scope for private helpers (a private helper may shadow a public name of another file inside its own unit), so only
# two PUBLIC definitions of one name in different files are an error there.
# Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil for other forms.
def xac_dup_def_name(f: Any) -> Any:
    if (pairp(f) and
        pairp(tail(f)) and
        symbolp(head(f)) and
        (al_equal(str(head(f)), "def") or
            al_equal(str(head(f)), "defun") or
            al_equal(str(head(f)), "def-") or
            al_equal(str(head(f)), "defun-local"))):
        hdr = nth(1, f)
        nm = (hdr if symbolp(hdr) else (head(hdr) if (pairp(hdr) and symbolp(head(hdr))) else None))
        if al_truthy(nm):
            return cons(str(nm), (al_equal(str(head(f)), "def") or al_equal(str(head(f)), "defun")))
        else:
            return None
    else:
        return None

# Scan one file's top-level forms for cross-file duplicate definitions under strict or public-only rules.
def xac_dup_scan_forms(forms: list[Any], path: str, seen: XacDupseenmap, strict: bool) -> Any:
    if (forms is None):
        return seen
    else:
        d = xac_dup_def_name(head(forms))
        nm = (head(d) if al_truthy(d) else None)
        prev = (seen.get(nm) if al_truthy(nm) else None)
        pub_path = (tail(prev) if al_truthy(prev) else None)
        if (nm is None):
            return xac_dup_scan_forms(tail(forms), path, seen, strict)
        elif (al_truthy(strict) and al_truthy(prev) and (not al_equal(head(prev), path))):
            return ("Duplicate definition of " + nm + " (in " + head(prev) + " and " + path + ")")
        elif (al_truthy(tail(d)) and al_truthy(pub_path) and (not al_equal(pub_path, path))):
            return ("Duplicate definition of " + nm + " (in " + pub_path + " and " + path + ")")
        else:
            return xac_dup_scan_forms(tail(forms), path, map_put(seen, nm, cons(
                (head(prev) if al_truthy(prev) else path),
                ((pub_path if al_truthy(pub_path) else path) if al_truthy(tail(d)) else pub_path)
            )), strict)

# Parse and check a list of manifest files for duplicate top-level definitions across files.
# !caps: (!fs-ro !try)
def xac_dup_scan_files(paths: XacStrlist, seen: XacDupseenmap, strict: bool) -> Any:
    if (paths is None):
        return None
    else:
        rd = xac_try_read_file(head(paths))
        if (head(rd) is None):
            return tail(rd)
        else:
            pr = xac_parse_lisp(tail(rd))
            r = (xac_dup_scan_forms(tail(pr), head(paths), seen, strict) if al_truthy(head(pr)) else seen)
            if stringp(r):
                return r
            else:
                return xac_dup_scan_files(tail(paths), r, strict)

# Resolve non-comment regular file paths listed in a manifest for cross-file duplicate checking.
# !caps: (!fs-ro !try)
def xac_manifest_dup_paths(text: str, pos: int, man_dir: str, acc: XacStrlist) -> XacStrlist:
    if (pos >= al_len(text)):
        return reverse(acc)
    else:
        nl = string_find(text, "\n", pos)
        end = (al_len(text) if (nl < 0) else nl)
        entry = xac_trim(al_sub(text, pos, end))
        p = (
            xac_path_join(man_dir, entry)
            if ((not al_truthy(xac_abs_path_p(entry))) and (not al_truthy(xac_regular_file_p(entry))))
            else entry
        )
        return xac_manifest_dup_paths(text, al_wrap((end + 1)), man_dir, (
            cons(p, acc)
            if ((al_len(entry) > 0) and
                (not al_num_eq(al_at(entry, 0), 35)) and
                al_truthy(xac_regular_file_p(p)))
            else acc
        ))

# Run cross-file duplicate definition validation over all files referenced by a manifest.
# !caps: (!fs-ro !try)
def xac_manifest_dup_err(manifest: str, strict: bool) -> Any:
    rd = xac_try_read_file(manifest)
    if (head(rd) is None):
        return tail(rd)
    else:
        return xac_dup_scan_files(xac_manifest_dup_paths(tail(rd), 0, xac_dirname(manifest), None), {}, strict)

# Name defined by a top-level `def`/`defun`/`def-`/`defun-local` form (plain or generic `(name tp ...)` header), or nil.
def xac_top_def_name(f: Any) -> Any:
    if (pairp(f) and
        symbolp(head(f)) and
        pairp(tail(f)) and
        al_truthy(xac_str_list_contains_p(["def", "defun", "def-", "defun-local"], str(head(f))))):
        nm = nth(1, f)
        if symbolp(nm):
            return str(nm)
        elif (pairp(nm) and symbolp(head(nm)) and pairp(tail(nm))):
            return str(head(nm))
        else:
            return None
    else:
        return None

# True when a top-level `(export ...)` form's symbol list names `nm`.
def xac_export_names_p(syms: Any, nm: str) -> bool:
    if (not pairp(syms)):
        return None
    elif (symbolp(head(syms)) and al_equal(str(head(syms)), nm)):
        return True
    else:
        return xac_export_names_p(tail(syms), nm)

# Scan top-level forms into `#(cli-main-public fn-defined exports-seen cli-main-listed)` for `xac-run-shadowed-p`.
def xac_run_shadow_scan(forms: Any, fn: str, acc: list[Any]) -> list[Any]:
    if (not pairp(forms)):
        return acc
    else:
        f = head(forms)
        hd = (str(head(f)) if (pairp(f) and symbolp(head(f))) else "")
        nm = xac_top_def_name(f)
        return xac_run_shadow_scan(tail(forms), fn, ([
            al_at(acc, 0),
            al_at(acc, 1),
            True,
            al_or(al_at(acc, 3), lambda: xac_export_names_p(tail(f), "xa-cli-main"))
        ] if al_equal(hd, "export") else (acc if (nm is None) else [
            al_or(
                al_at(acc, 0),
                lambda: (al_equal(nm, "xa-cli-main") and (al_equal(hd, "def") or al_equal(hd, "defun")))
            ),
            al_or(al_at(acc, 1), lambda: al_equal(nm, fn)),
            al_at(acc, 2),
            al_at(acc, 3)
        ])))

# A compiled program whose exported `xa-cli-main` owns argv ignores `--call`, so `--run <fn>` naming another
# top-level function of the entry file would silently run `xa-cli-main` instead (`--jit-aln` calls `fn`).
# !caps: (!fs-ro !try)
def xac_run_shadowed_p(path: str, fn: Any) -> bool:
    if ((not stringp(fn)) or al_equal(string_downcase(fn), "xa-cli-main")):
        return None
    else:
        r = xa_try((lambda : read_file(path)))
        txt = (al_at(r, 1) if al_eq(al_at(r, 0), sym("ok")) else "")
        if (string_find(string_downcase(txt), "xa-cli-main", 0) < 0):
            return None
        else:
            pr = try_parse_lisp(txt)
            if (not al_eq(al_at(pr, 0), sym("ok"))):
                return None
            else:
                acc = xac_run_shadow_scan(al_at(pr, 1), string_downcase(fn), [None, None, None, None])
                return (
                    (
                        (True if (not al_truthy(al_at(acc, 2))) else al_at(acc, 3))
                        if al_truthy(al_at(acc, 1))
                        else None
                    )
                    if al_truthy(al_at(acc, 0))
                    else None
                )

# Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files, optionally permitting legal POSIX tab/LF/CR bytes.
# !caps: (!fs-ro !exec !try)
def xac_validate_out_path_ex(opts: XacOpts, flag: str, out_p: Any, compiler: str, allow_ws_ctrl: bool) -> Any:
    if (out_p is None):
        return None
    elif (al_num_eq(al_len(out_p), 0) or
        al_truthy((xac_has_bad_ctrl_p(out_p) if al_truthy(allow_ws_ctrl) else xac_has_bad_path_ctrl_p(out_p)))):
        return ("invalid " + flag + " path: " + out_p)
    else:
        shit = xac_path_symlink_hit_ex(out_p, allow_ws_ctrl)
        if (not (shit is None)):
            return ("Security error: refusing symlinked " + flag + " path: " + shit)
        elif al_truthy(xac_build_output_alias_p(opts, out_p, compiler)):
            return (flag + " aliases a compiler input")
        elif al_truthy((lambda st: (nth(3, st) if al_truthy(st) else None))(xac_try_stat(out_p))):
            return (flag + " path is a directory: " + out_p)
        elif al_truthy((
            lambda lst:
                (al_bool((not al_num_eq((nth(2, lst) & 61440), 32768))) if al_truthy(lst) else None)
        )(xac_try_lstat(out_p))):
            return ("Security error: refusing non-regular " + flag + " path: " + out_p)
        else:
            return None

# Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files.
# !caps: (!fs-ro !exec !try)
def xac_validate_out_path(opts: XacOpts, flag: str, out_p: Any, compiler: str) -> Any:
    return xac_validate_out_path_ex(opts, flag, out_p, compiler, None)

# Validate all active object/link/header output paths and check for output-to-header aliasing.
# !caps: (!fs-ro !exec !try)
def xac_validate_obj_outputs(opts: XacOpts, compiler: str) -> Any:
    out_obj = opts.get("out-obj")
    link_exe = opts.get("link-exe")
    link_shared = opts.get("link-shared")
    link_static = opts.get("link-staticlib")
    hdr = opts.get("emit-header")
    primary = (
        out_obj
        if al_truthy(out_obj)
        else (link_exe if al_truthy(link_exe) else (link_shared if al_truthy(link_shared) else link_static))
    )
    e1 = xac_validate_out_path(opts, "--out-obj", out_obj, compiler)
    e2 = (e1 if al_truthy(e1) else xac_validate_out_path(opts, "--link-exe", link_exe, compiler))
    e3 = (e2 if al_truthy(e2) else xac_validate_out_path(opts, "--link-shared", link_shared, compiler))
    e4 = (
        e3
        if al_truthy(e3)
        else xac_validate_out_path(opts, "--link-staticlib", link_static, compiler)
    )
    mm = opts.get("emit-modulemap")
    e5 = (e4 if al_truthy(e4) else xac_validate_out_path(opts, "--emit-header", hdr, compiler))
    e6 = (e5 if al_truthy(e5) else xac_validate_out_path(opts, "--emit-modulemap", mm, compiler))
    if (not (e6 is None)):
        return e6
    elif (al_truthy(xac_wasm_flags_p(opts)) and
        (not (al_truthy(xac_wasm_target_p(opts)) and (not (out_obj is None))))):
        return "--wasm-* flags require --target wasm32-unknown-unknown or wasm32-wasi with --out-obj <path.wasm>"
    elif (al_truthy(opts.get("wasm-import-memory")) and
        (not al_equal(opts.get("target"), "wasm32-unknown-unknown"))):
        return "--wasm-import-memory requires --target wasm32-web (wasm32-unknown-unknown)"
    elif (not (xac_soname_err(opts) is None)):
        return xac_soname_err(opts)
    elif ((not (hdr is None)) and
        (not (primary is None)) and
        al_truthy(xac_fs_paths_alias_p(hdr, primary))):
        return "--emit-header path aliases the primary build output"
    elif ((not (mm is None)) and
        (not (primary is None)) and
        al_truthy(xac_fs_paths_alias_p(mm, primary))):
        return "--emit-modulemap path aliases the primary build output"
    elif ((not (mm is None)) and (not (hdr is None)) and al_truthy(xac_fs_paths_alias_p(mm, hdr))):
        return "--emit-modulemap path aliases the --emit-header path"
    else:
        return None

# Run opt-in static warnings (`--warn=...`) on `file-p`, emitting stderr/JSON output and failing under `-Werror`.
# local
# !caps: (!io !fs !exec !try)
def xac_run_static_warnings(opts: XacOpts, file_p: str, t0: int) -> XacResult[Any]:
    mask = al_map_get_or(opts, "warn-mask", 0)
    if al_num_eq(mask, 0):
        return cons(True, opts)
    else:
        rd = xa_try((lambda : read_file(file_p)))
        src = (al_at(rd, 1) if (al_eq(al_at(rd, 0), sym("ok")) and stringp(al_at(rd, 1))) else "")
        ws = xac_warn_analyze_src(src, mask)
        wjson = xac_warn_json_array(file_p, ws, None)
        if (ws is None):
            return cons(True, (map_put(opts, "warn-json", "[]") if al_truthy(opts.get("json")) else opts))
        elif al_truthy(opts.get("warn-error")):
            if al_truthy(opts.get("json")):
                ms = xac_format_ms((sys_time_ns() - t0))
                print(("{\"ok\":false,\"stage\":\"compile\",\"error\":\"warnings treated as errors (-Werror)\",\"warnings\":" + wjson + ",\"ms\":" + ms + "}"))
            else:
                xac_write_stderr(xac_warn_format_text(file_p, src, ws, xac_diag_plain_p(opts), None))
                xac_write_stderr("xa_cli: error: warnings treated as errors (-Werror)\n")
            return cons(None, 1)
        else:
            if (not al_truthy(opts.get("json"))):
                xac_write_stderr(xac_warn_format_text(file_p, src, ws, xac_diag_plain_p(opts), None))
            return cons(True, (map_put(opts, "warn-json", wjson) if al_truthy(opts.get("json")) else opts))

# Top-level compile mode dispatcher with optional precomputed sys-stat tuple for --file.
# local
# !caps: (!io !fs !net !exec !try)
def xac_do_compile_st(opts: XacOpts, self_dir: str, t0: int, cached_file_st: Any) -> int:
    if al_truthy(xac_freestanding_target_p(opts)):
        return xac_dispatch_freestanding(opts, self_dir, t0)
    else:
        file_p = opts.get("file")
        man_p = opts.get("manifest")
        file_st = (
            None
            if (file_p is None)
            else (cached_file_st if al_truthy(cached_file_st) else xac_try_stat(file_p))
        )
        if (al_truthy(opts.get("sandbox")) or al_truthy(opts.get("safe-jit"))):
            return xac_err_opts(opts, "cli", "--sandbox and --safe-jit require --jit-aln <path>", 1, t0)
        elif (not (xac_debug_info_err(opts) is None)):
            return xac_err_opts(opts, "cli", xac_debug_info_err(opts), 1, t0)
        elif (not (xac_o0_conflict_err(opts) is None)):
            return xac_err_opts(opts, "cli", xac_o0_conflict_err(opts), 1, t0)
        elif ((not (opts.get("gc-max-heap") is None)) and al_truthy(xac_wasm_target_p(opts))):
            return xac_err_opts(
                opts,
                "cli",
                "--gc-max-heap is not supported on wasm32 targets (use --wasm-max-pages <N>)",
                1,
                t0
            )
        elif ((not (opts.get("gc-max-heap") is None)) and
            (al_truthy(xac_obj_mode_p(opts)) or (not al_truthy(xac_elf_exe_target_p(opts))))):
            return xac_err_opts(
                opts,
                "cli",
                "--gc-max-heap applies to native ELF executables (set ALIEN_MAX_HEAP=<bytes> at runtime for libraries)",
                1,
                t0
            )
        elif ((file_p is None) and (man_p is None)):
            return xac_err_opts(
                opts,
                "cli",
                "provide --file <path>, --aln-manifest <path>, --jit-aln <path>, --compile-daemon, or --assemble <dir>",
                1,
                t0
            )
        elif ((not (file_p is None)) and (not al_truthy(xac_stat_regular_p(file_st)))):
            return xac_err_opts(opts, "cli", ("input file not found: " + file_p), 1, t0)
        elif ((not (man_p is None)) and (not al_truthy(xac_regular_file_p(man_p)))):
            return xac_err_opts(opts, "cli", ("manifest file not found: " + man_p), 1, t0)
        elif ((not (file_p is None)) and al_truthy(xac_run_shadowed_p(file_p, opts.get("run")))):
            return xac_err_opts(
                opts,
                "run",
                ("--run " + opts.get("run") + " would run xa-cli-main instead: the program exports xa-cli-main, which owns argv" + " and ignores --call (pass --run xa-cli-main to run the script entry, or use --jit-aln to call " + opts.get("run") + ")"),
                1,
                t0
            )
        else:
            dup_err = (
                None
                if (man_p is None)
                else xac_manifest_dup_err(man_p, al_bool((opts.get("xao-cache") is None)))
            )
            if stringp(dup_err):
                return xac_err_opts(opts, "compile", dup_err, 1, t0)
            else:
                lib_err = xac_validate_lib_dir(opts)
                if (not (lib_err is None)):
                    return xac_err_opts(opts, "cli", lib_err, 1, t0)
                else:
                    return xac_let_ok_with(
                        e(xac_err_opts(opts, "compile", e, 1, t0)),
                        (comp_pair(xac_resolve_compiler_st(opts, self_dir)))(),
                        (
                            lambda compiler:
                                (
                                    lambda comp_st:
                                        (
                                            lambda binary:
                                                (
                                                    lambda obj_err:
                                                        (
                                                            lambda bin_err:
                                                                (xac_err_opts(opts, "compile", obj_err, 1, t0) if (not (obj_err is None)) else (xac_err_opts(opts, "compile", bin_err, 1, t0) if (not (bin_err is None)) else ((
                                                                    lambda wr:
                                                                        (
                                                                            xac_do_compile_file_ex(tail(wr), file_p, compiler, self_dir, t0, True)
                                                                            if al_truthy(head(wr))
                                                                            else tail(wr)
                                                                        )
                                                                )(xac_run_static_warnings(opts, file_p, t0)) if al_truthy(file_p) else xac_do_compile_with(opts, compiler, self_dir, t0))))
                                                        )((None if (not (obj_err is None)) else ("output aliases a compiler input" if al_truthy(xac_build_output_alias_with_st_p(opts, binary, compiler, comp_st, file_st)) else xac_validate_out_path_ex(opts, "--out-elf", binary, compiler, True))))
                                                )(xac_validate_obj_outputs(opts, compiler))
                                        )(opts.get("bin"))
                                )(tail(comp_pair))
                        )(head(comp_pair))
                    )

# Top-level compile mode dispatcher: validate inputs, duplicate definitions, --lib-dir, --run shadowing and output aliasing before building.
# !caps: (!io !fs !net !exec !try)
def xac_do_compile(opts: XacOpts, self_dir: str, t0: int) -> int:
    return xac_do_compile_st(opts, self_dir, t0, None)

# The limits are spliced unquoted into the daemon request: digits only, positive, no bignums.
def xac_eval_limit_ok_p(s: Any) -> bool:
    return (al_bool((al_len(s) <= 18)) if al_truthy(xac_pos_uint_str(s)) else None)

# Resolve and authenticate the local endpoint, then require the daemon to run the selected compiler build before
# sending the eval request: a daemon left over from a replaced compiler would otherwise evaluate with the stale build
# (`--fast` builds cold in that case).
# local
# !caps: (!fs-ro !exec !try)
def xac_eval_rpc(opts: XacOpts, compiler: str, req: str) -> XacResult[str]:
    return xac_let_ok(
        (endpoint(xac_daemon_client_endpoint(opts, compiler)))(),
        (
            lambda sock:
                (
                    lambda idr:
                        (idr if (head(idr) is None) else (xac_ux_rpc(sock, req, "7s", "7000") if al_truthy(xac_daemon_identity_matches_p(idr, tail(endpoint))) else cons(
                            None,
                            "the daemon runs a different compiler build (restart it: --daemon-stop, then --daemon-start)"
                        )))
                )(xac_ux_rpc(sock, "(identity)", "7s", "7000"))
        )(head(endpoint))
    )

# Handle --eval-fast: validate limits/syntax, check daemon socket trust and compiler identity, and run a sandboxed
# eval RPC over AF_UNIX.
# !caps: (!io !fs !net !exec !try)
def xac_do_eval_fast(opts: XacOpts, self_dir: str, t0: int) -> int:
    fn_name = opts.get("run")
    if (fn_name is None):
        return xac_err_opts(opts, "eval-fast", "--eval-fast requires --run <fn>", 1, t0)
    else:
        code_str = opts.get("eval-fast")
        args_str = al_map_get_or(opts, "args", "()")
        caps_str = al_map_get_or(opts, "caps", "none")
        max_bytes = al_map_get_or(opts, "max-bytes", "1048576")
        max_steps = al_map_get_or(opts, "max-steps", "1000000")
        if (al_len(code_str) > 1048576):
            return xac_err_opts(opts, "eval-fast", "eval-fast expression exceeds 1048576 byte limit", 1, t0)
        elif (al_len(args_str) > 1048576):
            return xac_err_opts(opts, "eval-fast", "eval-fast --args exceeds 1048576 byte limit", 1, t0)
        elif (not (al_truthy(xac_eval_limit_ok_p(max_bytes)) and al_truthy(xac_eval_limit_ok_p(max_steps)))):
            return xac_err_opts(
                opts,
                "eval-fast",
                "--max-bytes and --max-steps must be positive decimal integers (at most 18 digits)",
                1,
                t0
            )
        elif (al_truthy(xac_has_bad_ctrl_p(code_str)) or
            al_truthy(xac_has_bad_ctrl_p(fn_name)) or
            al_truthy(xac_has_bad_ctrl_p(args_str)) or
            al_truthy(xac_has_bad_ctrl_p(caps_str))):
            return xac_err_opts(opts, "eval-fast", "unsafe control character in eval-fast input", 1, t0)
        else:
            return xac_let_ok_with(
                e(xac_err_opts(opts, "eval-fast", ("parse error: " + e), 1, t0)),
                _pchk(xac_parse_lisp(code_str))(),
                (
                    lambda no_tc_part:
                        (
                            lambda req:
                                xac_let_ok_with(
                                    e(
                                        xac_err_opts(
                                            opts,
                                            "eval-fast",
                                            (
                                                "eval-fast requires a running daemon (run --daemon-start first)"
                                                if al_equal(e, "daemon not running")
                                                else e
                                            ),
                                            1,
                                            t0
                                        )
                                    ),
                                    (compiler(xac_resolve_compiler(opts, self_dir)))(rep(xac_eval_rpc(opts, compiler, req))),
                                    ((
                                        lambda val_s:
                                            (
                                                lambda ms:
                                                    ((
                                                        print(
                                                            bytes_concat(
                                                                [
                                                                    "{\"ok\":true,\"stage\":\"eval-fast\",\"fn\":",
                                                                    xac_json_str(fn_name),
                                                                    ",\"result\":",
                                                                    xac_json_str(val_s),
                                                                    ",\"ms\":",
                                                                    ms,
                                                                    "}"
                                                                ]
                                                            )
                                                        )
                                                        if al_truthy(opts.get("json"))
                                                        else print(val_s)
                                                    ), 0)[-1]
                                            )(xac_format_ms((sys_time_ns() - t0)))
                                    )(al_sub(rep, 3, al_len(rep))) if al_truthy(xac_starts_with_p(rep, "OK ")) else ((
                                        lambda emsg:
                                            (
                                                xac_emit_json_err_fn("eval-fast", emsg, fn_name, 1, t0)
                                                if al_truthy(opts.get("json"))
                                                else (xac_write_stderr(("xa_cli: error: " + emsg + "\n")), 1)[-1]
                                            )
                                    )(al_sub(rep, 4, al_len(rep))) if al_truthy(xac_starts_with_p(rep, "ERR ")) else xac_err_opts(opts, "eval-fast", ("unexpected daemon reply: " + rep), 1, t0)))
                                )
                        )(bytes_concat(
                                [
                                    "(eval ",
                                    xac_lisp_str(code_str),
                                    " ",
                                    xac_lisp_str(fn_name),
                                    " ",
                                    xac_lisp_str(args_str),
                                    " ",
                                    xac_lisp_str(caps_str),
                                    " ",
                                    max_bytes,
                                    " ",
                                    max_steps,
                                    no_tc_part,
                                    ")"
                                ]
                            ))
                )((" t" if al_truthy(opts.get("no-typecheck")) else (" strict" if al_truthy(opts.get("strict-types")) else "")))
            )

# Locate a trusted Lean 4 executable in PATH or owner-verified ~/.local/~/.elan directories.
# !caps: (!fs-ro !exec !try)
def xac_probe_lean_exe() -> Any:
    sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi"
    ex = sys_exec(["/bin/sh", "-c", sh_cmd], "")
    out = xac_trim(nth(1, ex))
    if ((al_len(out) > 0) and al_truthy(xac_executable_p(out))):
        return out
    else:
        return None

# Tail-recursively count occurrences of a single byte value in text using bytes-find-byte.
def xac_count_byte_loop(text: str, b: int, pos: int, acc: int) -> int:
    hit = bytes_find_byte(text, pos, b)
    if (hit < 0):
        return acc
    else:
        return xac_count_byte_loop(text, b, al_wrap((hit + 1)), al_wrap((acc + 1)))

# Tail-recursively count non-overlapping occurrences of a multi-byte substring.
def xac_count_substr_loop(text: str, needle: str, pos: int, nlen: int, acc: int) -> int:
    hit = string_find(text, needle, pos)
    if (hit < 0):
        return acc
    else:
        return xac_count_substr_loop(text, needle, (hit + nlen), nlen, (acc + 1))

# Count occurrences of needle in text, dispatching single-byte needles to the fast byte scanner.
def xac_count_substr(text: Any, needle: Any) -> int:
    if ((text is None) or (needle is None) or al_num_eq(al_len(needle), 0)):
        return 0
    elif al_num_eq(al_len(needle), 1):
        return xac_count_byte_loop(text, al_at(needle, 0), 0, 0)
    else:
        return xac_count_substr_loop(text, needle, 0, al_len(needle), 0)

# Count lines in a text buffer for verification summary metrics.
def xac_count_lines(text: Any) -> int:
    if ((text is None) or al_num_eq(al_len(text), 0)):
        return 0
    else:
        nls = xac_count_substr(text, "\n")
        if al_num_eq(al_at(text, -1), 10):
            return nls
        else:
            return (nls + 1)

# Check whether a byte can start a Lean 4 identifier (ASCII letter or underscore).
def xac_lean_ident_start_p(c: int) -> bool:
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        ((al_bool((c >= 65)) and al_bool((c <= 90))) or al_bool(al_num_eq(c, 95)))
    )

# Check whether a byte can continue a Lean 4 identifier (alphanumeric, underscore, or prime).
def xac_lean_ident_char_p(c: int) -> bool:
    return (
        (al_bool((c >= 97)) and al_bool((c <= 122))) or
        (
            (al_bool((c >= 65)) and al_bool((c <= 90))) or
            (
                (al_bool((c >= 48)) and al_bool((c <= 57))) or
                (al_bool(al_num_eq(c, 95)) or al_bool(al_num_eq(c, 39)))
            )
        )
    )

# Advance past a Lean 4 character literal (including escapes and UTF-8 code points) when scanning Lean source.
def xac_lean_skip_char(s: str, i: int, n: int) -> int:
    if (i >= n):
        return i
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 39) or al_num_eq(c, 10) or al_num_eq(c, 13)):
            return i
        elif al_num_eq(c, 92):
            if (al_wrap((i + 1)) >= n):
                return i
            else:
                e1 = al_at(s, al_wrap((i + 1)))
                close_pos = (al_wrap((i + 4)) if al_num_eq(e1, 120) else (al_wrap((i + 6)) if al_num_eq(e1, 117) else (al_wrap((i + 10)) if al_num_eq(e1, 85) else al_wrap((i + 2)))))
                if ((close_pos < n) and al_num_eq(al_at(s, close_pos), 39)):
                    return al_wrap((close_pos + 1))
                else:
                    return i
        else:
            w = (1 if (c < 128) else (2 if ((c >= 192) and (c < 224)) else (3 if ((c >= 224) and (c < 240)) else (4 if (c >= 240) else 1))))
            close_pos = al_wrap((i + w))
            if ((close_pos < n) and al_num_eq(al_at(s, close_pos), 39)):
                return al_wrap((close_pos + 1))
            else:
                return i

# Identify Lean 4 soundness-bypassing tokens (sorry, admit, sorryAx, axiom, opaque, unsafe, extern, partial, native_decide).
# Extraction leaves unmodelled results to an explicit AValModel, so no `opaque` constant is ever legitimate output.
def xac_lean_forbidden_tok_p(tok: str) -> bool:
    return (
        al_equal(tok, "sorry") or
        (
            al_equal(tok, "admit") or
            (
                al_equal(tok, "sorryAx") or
                (
                    al_equal(tok, "axiom") or
                    (
                        al_equal(tok, "opaque") or
                        (
                            al_equal(tok, "unsafe") or
                            (
                                al_equal(tok, "implemented_by") or
                                (al_equal(tok, "extern") or (al_equal(tok, "partial") or al_equal(tok, "native_decide")))
                            )
                        )
                    )
                )
            )
        )
    )

# Scan Lean 4 output lines for any case-insensitive 'warning:' diagnostic.
def xac_has_lean_warning_loop(text: str, i: int, n: int) -> bool:
    if (i >= n):
        return None
    else:
        nl = xac_find_nl(text, i, n)
        line = string_downcase(al_sub(text, i, nl))
        nxt = (al_wrap((nl + 1)) if (nl < n) else n)
        if al_truthy(xac_str_contains_p(line, "warning:")):
            return True
        else:
            return xac_has_lean_warning_loop(text, nxt, n)

# Return true if Lean 4 kernel output contains any warning line.
def xac_has_lean_warning_p(text: Any) -> bool:
    if (text is None):
        return None
    else:
        return xac_has_lean_warning_loop(text, 0, al_len(text))

# Skip from '--' through the end of the current line in Lean 4 source.
def xac_lean_skip_line_comment(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    elif al_num_eq(al_at(s, i), 10):
        return al_wrap((i + 1))
    else:
        return xac_lean_skip_line_comment(s, al_wrap((i + 1)), n)

# Skip nested Lean 4 '/- ... -/' block comments while tracking nesting depth.
def xac_lean_skip_block_comment(s: str, i: int, n: int, depth: int) -> int:
    if ((i >= n) or (depth <= 0)):
        return i
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 47) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 45)):
            return xac_lean_skip_block_comment(s, al_wrap((i + 2)), n, al_wrap((depth + 1)))
        elif (al_num_eq(c, 45) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 47)):
            return xac_lean_skip_block_comment(s, al_wrap((i + 2)), n, al_wrap((depth - 1)))
        else:
            return xac_lean_skip_block_comment(s, al_wrap((i + 1)), n, depth)

# Skip a double-quoted Lean 4 string literal, respecting backslash escapes.
def xac_lean_skip_str(s: str, i: int, n: int) -> int:
    if (i >= n):
        return n
    else:
        c = al_at(s, i)
        if al_num_eq(c, 34):
            return al_wrap((i + 1))
        elif al_num_eq(c, 92):
            return xac_lean_skip_str(s, al_wrap((i + 2)), n)
        else:
            return xac_lean_skip_str(s, al_wrap((i + 1)), n)

# Scan inside an interpolated Lean 4 s!"..." string until closing quote or an embedded '{' expression.
def xac_lean_skip_interp_str(s: str, i: int, n: int) -> tuple[bool, int]:
    if (i >= n):
        return cons(None, n)
    else:
        c = al_at(s, i)
        if al_num_eq(c, 34):
            return cons(None, al_wrap((i + 1)))
        elif al_num_eq(c, 92):
            return xac_lean_skip_interp_str(s, al_wrap((i + 2)), n)
        elif al_num_eq(c, 123):
            return cons(True, al_wrap((i + 1)))
        else:
            return xac_lean_skip_interp_str(s, al_wrap((i + 1)), n)

# Count leading '#' delimiters of a Lean 4 raw string literal r#"..."#.
def xac_lean_count_hashes(s: str, i: int, n: int, cnt: int) -> tuple[int, int]:
    if ((i < n) and al_num_eq(al_at(s, i), 35)):
        return xac_lean_count_hashes(s, al_wrap((i + 1)), n, al_wrap((cnt + 1)))
    else:
        return cons(cnt, i)

# Check whether the exact closing count of '#' characters immediately follows a raw string quote.
def xac_lean_match_hashes_p(s: str, i: int, n: int, rem: int) -> bool:
    if (rem <= 0):
        return True
    elif (i >= n):
        return None
    elif al_num_eq(al_at(s, i), 35):
        return xac_lean_match_hashes_p(s, al_wrap((i + 1)), n, al_wrap((rem - 1)))
    else:
        return None

# Advance past a Lean 4 raw string literal matching its opening '#' count.
def xac_lean_skip_raw_str(s: str, i: int, n: int, hashes: int) -> int:
    if (i >= n):
        return n
    elif (al_num_eq(al_at(s, i), 34) and
        al_truthy(xac_lean_match_hashes_p(s, al_wrap((i + 1)), n, hashes))):
        return al_wrap((al_wrap((i + 1)) + hashes))
    else:
        return xac_lean_skip_raw_str(s, al_wrap((i + 1)), n, hashes)

# Scan to the end of a Lean 4 identifier token starting at index i.
def xac_lean_scan_ident_end(s: str, i: int, n: int) -> int:
    if ((i < n) and al_truthy(xac_lean_ident_char_p(al_at(s, i)))):
        return xac_lean_scan_ident_end(s, al_wrap((i + 1)), n)
    else:
        return i

# Source reader: the compiler's own pure try-parse-lisp (authoritative; same grammar every mode compiles with), adapted
# to the (ok-flag . forms-or-message) convention used here.
# the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
def xac_lc_first(msg: Any) -> Any:
    if (stringp(msg) and (al_len(msg) > 0)):
        return (string_downcase(al_sub(msg, 0, 1)) + al_sub(msg, 1, al_len(msg)))
    else:
        return msg

# Parse Alien source via pure try-parse-lisp, normalizing errors to (nil . msg) without requiring !try.
def xac_parse_lisp(src: str) -> XacResult[Any]:
    r = try_parse_lisp(src)
    if al_eq(al_at(r, 0), sym("ok")):
        return cons(True, al_at(r, 1))
    else:
        return cons(None, xac_lc_first(al_at(r, 1)))

# Check whether a byte is Alien Lisp whitespace (space, tab, LF, CR).
def xac_is_ws(cc: int) -> bool:
    return (
        al_bool(al_num_eq(cc, 32)) or
        (al_bool(al_num_eq(cc, 9)) or (al_bool(al_num_eq(cc, 10)) or al_bool(al_num_eq(cc, 13))))
    )

# Skip whitespace and `;...\n` comments in raw Alien source bytes.
# local
def xac_fs_skip_ws(s: str, i: int, n: int) -> int:
    p = bytes_skip_ws(s, i)
    if ((p < n) and al_num_eq(al_at(s, p), 59)):
        nl = bytes_find_byte(s, al_wrap((p + 1)), 10)
        if (nl < 0):
            return n
        else:
            return xac_fs_skip_ws(s, al_wrap((nl + 1)), n)
    else:
        return p

# Skip a `"..."` or `|...|` literal body starting after the opening quote `q`, returning index after closing `q` or -1.
# local
def xac_fs_skip_lit(s: str, i: int, n: int, q: int) -> int:
    if (i >= n):
        return -1
    else:
        c = al_at(s, i)
        if al_num_eq(c, 92):
            if (al_wrap((i + 1)) < n):
                return xac_fs_skip_lit(s, al_wrap((i + 2)), n, q)
            else:
                return -1
        elif al_num_eq(c, q):
            return al_wrap((i + 1))
        else:
            return xac_fs_skip_lit(s, al_wrap((i + 1)), n, q)

# Skip balanced `(...)` bytes starting at `i` with open `depth`, returning index after matching `)` or -1 on syntax/dot edge cases.
# local
def xac_fs_skip_balanced(s: str, i: int, n: int, depth: int) -> int:
    if (i >= n):
        return -1
    else:
        c = al_at(s, i)
        if (al_num_eq(c, 32) or al_num_eq(c, 9) or al_num_eq(c, 10) or al_num_eq(c, 13)):
            return xac_fs_skip_balanced(s, bytes_skip_ws(s, i), n, depth)
        elif al_num_eq(c, 59):
            nl = bytes_find_byte(s, al_wrap((i + 1)), 10)
            if (nl < 0):
                return -1
            else:
                return xac_fs_skip_balanced(s, al_wrap((nl + 1)), n, depth)
        elif al_num_eq(c, 34):
            e = xac_fs_skip_lit(s, al_wrap((i + 1)), n, 34)
            if (e < 0):
                return -1
            else:
                return xac_fs_skip_balanced(s, e, n, depth)
        elif al_num_eq(c, 124):
            e = xac_fs_skip_lit(s, al_wrap((i + 1)), n, 124)
            if (e < 0):
                return -1
            else:
                return xac_fs_skip_balanced(s, e, n, depth)
        elif al_num_eq(c, 40):
            return xac_fs_skip_balanced(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
        elif al_num_eq(c, 41):
            if (depth <= 1):
                return al_wrap((i + 1))
            else:
                return xac_fs_skip_balanced(s, al_wrap((i + 1)), n, al_wrap((depth - 1)))
        elif (al_num_eq(c, 39) or al_num_eq(c, 96) or al_num_eq(c, 44)):
            j = (
                al_wrap((i + 2))
                if (al_num_eq(c, 44) and (al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 64))
                else al_wrap((i + 1))
            )
            q = xac_fs_skip_ws(s, j, n)
            if ((q >= n) or al_num_eq(al_at(s, q), 41)):
                return -1
            else:
                return xac_fs_skip_balanced(s, j, n, depth)
        elif al_num_eq(c, 35):
            if ((al_wrap((i + 1)) < n) and al_num_eq(al_at(s, al_wrap((i + 1))), 40)):
                return xac_fs_skip_balanced(s, al_wrap((i + 2)), n, al_wrap((depth + 1)))
            else:
                e = bytes_scan_atom(s, i)
                if (e <= i):
                    return -1
                else:
                    return xac_fs_skip_balanced(s, e, n, depth)
        else:
            e = bytes_scan_atom(s, i)
            if (al_num_eq(al_wrap((e - i)), 1) and al_num_eq(c, 46)):
                return -1
            else:
                return xac_fs_skip_balanced(s, e, n, depth)

# Skip one S-expression datum starting at non-whitespace `i`, returning index after datum or -1 on malformed input.
# local
def xac_fs_skip_datum(s: str, i: int, n: int) -> int:
    p = xac_fs_skip_ws(s, i, n)
    if (p >= n):
        return -1
    else:
        c = al_at(s, p)
        if al_num_eq(c, 41):
            return -1
        elif al_num_eq(c, 40):
            return xac_fs_skip_balanced(s, al_wrap((p + 1)), n, 1)
        elif al_num_eq(c, 34):
            return xac_fs_skip_lit(s, al_wrap((p + 1)), n, 34)
        elif al_num_eq(c, 124):
            return xac_fs_skip_lit(s, al_wrap((p + 1)), n, 124)
        elif (al_num_eq(c, 39) or al_num_eq(c, 96)):
            return xac_fs_skip_datum(s, al_wrap((p + 1)), n)
        elif al_num_eq(c, 44):
            nx = (
                al_wrap((p + 2))
                if ((al_wrap((p + 1)) < n) and al_num_eq(al_at(s, al_wrap((p + 1))), 64))
                else al_wrap((p + 1))
            )
            return xac_fs_skip_datum(s, nx, n)
        elif (al_num_eq(c, 35) and (al_wrap((p + 1)) < n) and al_num_eq(al_at(s, al_wrap((p + 1))), 40)):
            return xac_fs_skip_balanced(s, al_wrap((p + 2)), n, 1)
        else:
            e = bytes_scan_atom(s, p)
            if ((e <= p) or (al_num_eq(al_wrap((e - p)), 1) and al_num_eq(c, 46))):
                return -1
            else:
                return e

# Parse a single isolated `(import ...)` slice with `xac-parse-lisp` and validate it via `xac-check-import-form`.
# local
def xac_fs_parse_import(slice: str, cur_mod: Any, seen: XacStrset, imps_rev: XacStrlist) -> list[Any]:
    pr = xac_parse_lisp(slice)
    if (not (al_truthy(head(pr)) and pairp(tail(pr)) and (tail(tail(pr)) is None))):
        return [sym("fallback"), None, None]
    else:
        ir = xac_check_import_form(head(tail(pr)), cur_mod, seen, imps_rev)
        if al_truthy(head(ir)):
            return [sym("ok"), head(tail(ir)), tail(tail(ir))]
        else:
            return [sym("err"), tail(ir), None]

# Scan immediate children of `(module <name> ...)` for `(import ...)` forms without constructing a full AST.
# local
def xac_fs_mod_body(s: str, i: int, n: int, cur_mod: str, seen: XacStrset, imps_rev: XacStrlist) -> list[Any]:
    p = xac_fs_skip_ws(s, i, n)
    if (p >= n):
        return [sym("fallback"), 0, None, None]
    else:
        c = al_at(s, p)
        if al_num_eq(c, 41):
            return [sym("ok"), al_wrap((p + 1)), seen, imps_rev]
        elif al_num_eq(c, 40):
            hp = xac_fs_skip_ws(s, al_wrap((p + 1)), n)
            if (hp >= n):
                return [sym("fallback"), 0, None, None]
            else:
                hc = al_at(s, hp)
                if al_num_eq(hc, 124):
                    return [sym("fallback"), 0, None, None]
                elif (al_num_eq(hc, 41) or
                    al_num_eq(hc, 40) or
                    al_num_eq(hc, 34) or
                    al_num_eq(hc, 39) or
                    al_num_eq(hc, 96) or
                    al_num_eq(hc, 44) or
                    al_num_eq(hc, 35)):
                    end = xac_fs_skip_balanced(s, al_wrap((p + 1)), n, 1)
                    if (end < 0):
                        return [sym("fallback"), 0, None, None]
                    else:
                        return xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev)
                else:
                    he = bytes_scan_atom(s, hp)
                    hlen = al_wrap((he - hp))
                    hd = (string_downcase(al_sub(s, hp, he)) if al_num_eq(hlen, 6) else "")
                    if al_equal(hd, "module"):
                        return [sym("fallback"), 0, None, None]
                    elif al_equal(hd, "import"):
                        end = xac_fs_skip_balanced(s, he, n, 1)
                        if (end < 0):
                            return [sym("fallback"), 0, None, None]
                        else:
                            ir = xac_fs_parse_import(al_sub(s, p, end), cur_mod, seen, imps_rev)
                            if al_eq(al_at(ir, 0), sym("ok")):
                                return xac_fs_mod_body(s, end, n, cur_mod, al_at(ir, 1), al_at(ir, 2))
                            elif al_eq(al_at(ir, 0), sym("err")):
                                return [sym("err"), 0, al_at(ir, 1), None]
                            else:
                                return [sym("fallback"), 0, None, None]
                    else:
                        end = xac_fs_skip_balanced(s, he, n, 1)
                        if (end < 0):
                            return [sym("fallback"), 0, None, None]
                        else:
                            return xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev)
        else:
            end = xac_fs_skip_datum(s, p, n)
            if (end < 0):
                return [sym("fallback"), 0, None, None]
            else:
                return xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev)

# Scan top-level forms in raw source bytes, extracting inline module names, imports, and single-module flag without full AST allocation.
# local
def xac_fs_top(s: str, i: int, n: int, inlines: XacStrset, seen: XacStrset, imps_rev: XacStrlist, top_cnt: int, first_mod: bool) -> list[Any]:
    p = xac_fs_skip_ws(s, i, n)
    if (p >= n):
        return [sym("ok"), inlines, reverse(imps_rev), (first_mod if al_num_eq(top_cnt, 1) else None)]
    else:
        c = al_at(s, p)
        if al_num_eq(c, 41):
            return [sym("fallback"), None, None, None]
        elif al_num_eq(c, 40):
            hp = xac_fs_skip_ws(s, al_wrap((p + 1)), n)
            if (hp >= n):
                return [sym("fallback"), None, None, None]
            else:
                hc = al_at(s, hp)
                if al_num_eq(hc, 124):
                    return [sym("fallback"), None, None, None]
                elif (al_num_eq(hc, 41) or
                    al_num_eq(hc, 40) or
                    al_num_eq(hc, 34) or
                    al_num_eq(hc, 39) or
                    al_num_eq(hc, 96) or
                    al_num_eq(hc, 44) or
                    al_num_eq(hc, 35)):
                    end = xac_fs_skip_balanced(s, al_wrap((p + 1)), n, 1)
                    if (end < 0):
                        return [sym("fallback"), None, None, None]
                    else:
                        return xac_fs_top(s, end, n, inlines, seen, imps_rev, al_wrap((top_cnt + 1)), first_mod)
                else:
                    he = bytes_scan_atom(s, hp)
                    hlen = al_wrap((he - hp))
                    hd = (string_downcase(al_sub(s, hp, he)) if al_num_eq(hlen, 6) else "")
                    if al_equal(hd, "import"):
                        end = xac_fs_skip_balanced(s, he, n, 1)
                        if (end < 0):
                            return [sym("fallback"), None, None, None]
                        else:
                            ir = xac_fs_parse_import(al_sub(s, p, end), None, seen, imps_rev)
                            if al_eq(al_at(ir, 0), sym("ok")):
                                return xac_fs_top(s, end, n, inlines, al_at(ir, 1), al_at(ir, 2), al_wrap((top_cnt + 1)), first_mod)
                            elif al_eq(al_at(ir, 0), sym("err")):
                                return [sym("err"), al_at(ir, 1), None, None]
                            else:
                                return [sym("fallback"), None, None, None]
                    elif al_equal(hd, "module"):
                        np = xac_fs_skip_ws(s, he, n)
                        nc = (al_at(s, np) if (np < n) else 0)
                        if ((np >= n) or
                            al_truthy(xac_is_delim(nc)) or
                            al_num_eq(nc, 34) or
                            al_num_eq(nc, 124) or
                            al_num_eq(nc, 39) or
                            al_num_eq(nc, 96) or
                            al_num_eq(nc, 44)):
                            return [sym("fallback"), None, None, None]
                        else:
                            ne = bytes_scan_atom(s, np)
                            npr = xac_parse_lisp(al_sub(s, np, ne))
                            msym = (
                                head(tail(npr))
                                if (al_truthy(head(npr)) and
                                    pairp(tail(npr)) and
                                    (tail(tail(npr)) is None) and
                                    symbolp(head(tail(npr))) and
                                    (not (head(tail(npr)) is None)))
                                else None
                            )
                            if (msym is None):
                                return [sym("fallback"), None, None, None]
                            else:
                                mnm = str(msym)
                                mb = xac_fs_mod_body(s, ne, n, mnm, seen, imps_rev)
                                if al_eq(al_at(mb, 0), sym("ok")):
                                    return xac_fs_top(s, al_at(mb, 1), n, map_put(inlines, mnm, True), al_at(mb, 2), al_at(mb, 3), al_wrap((top_cnt + 1)), (first_mod if al_truthy(first_mod) else al_bool(al_num_eq(top_cnt, 0))))
                                elif al_eq(al_at(mb, 0), sym("err")):
                                    return [sym("err"), al_at(mb, 2), None, None]
                                else:
                                    return [sym("fallback"), None, None, None]
                    else:
                        end = xac_fs_skip_balanced(s, he, n, 1)
                        if (end < 0):
                            return [sym("fallback"), None, None, None]
                        else:
                            return xac_fs_top(s, end, n, inlines, seen, imps_rev, al_wrap((top_cnt + 1)), first_mod)
        else:
            end = xac_fs_skip_datum(s, p, n)
            if (end < 0):
                return [sym("fallback"), None, None, None]
            else:
                return xac_fs_top(s, end, n, inlines, seen, imps_rev, al_wrap((top_cnt + 1)), first_mod)

# Zero-AST fast import/module header scanner returning `#('ok inlines imps single-p)`, `#('err msg ...)`, or `#('fallback ...)`.
def xac_fast_scan_imports(txt: str) -> list[Any]:
    n = al_len(txt)
    start = xac_skip_shebang(txt, n)
    return xac_fs_top(txt, start, n, {}, {}, None, 0, None)

# Check whether a byte terminates an Alien Lisp symbol token (whitespace, parens, comment, quote, comma, backquote).
def xac_is_delim(cc: int) -> bool:
    return al_or(
        xac_is_ws(cc),
        lambda: (
            al_bool(al_num_eq(cc, 40)) or
            (
                al_bool(al_num_eq(cc, 41)) or
                (
                    al_bool(al_num_eq(cc, 59)) or
                    (
                        al_bool(al_num_eq(cc, 34)) or
                        (al_bool(al_num_eq(cc, 39)) or (al_bool(al_num_eq(cc, 44)) or al_bool(al_num_eq(cc, 96))))
                    )
                )
            )
        )
    )

# Skip an Alien ';' line comment up to the next LF byte or end of buffer.
def xac_skip_comment(s: str, idx: int, n: int) -> int:
    nl = bytes_find_byte(s, idx, 10)
    if (nl < 0):
        return n
    else:
        return nl

# Skip an Alien double-quoted string literal, honoring backslash escapes.
def xac_skip_str_bytes(s: str, idx: int, n: int) -> int:
    if (idx >= n):
        return n
    else:
        cc = al_at(s, idx)
        if al_num_eq(cc, 34):
            return al_wrap((idx + 1))
        elif (al_num_eq(cc, 92) and (al_wrap((idx + 1)) < n)):
            return xac_skip_str_bytes(s, al_wrap((idx + 2)), n)
        else:
            return xac_skip_str_bytes(s, al_wrap((idx + 1)), n)

# Forward the opt-in wasm32 flags onto a reversed compiler argv; the preset goes first so an explicit
# --wasm-min-pages after it still overrides its page floor.
def xac_push_wasm_flags(opts: XacOpts, rev: XacStrlist) -> XacStrlist:
    r0 = xac_push_opt_flag(rev, "--wasm-embedded", opts.get("wasm-embedded"))
    r1 = xac_push_opt_flag(r0, "--wasm-no-eh", opts.get("wasm-no-eh"))
    r2 = xac_push_opt_flag(r1, "--wasm-no-simd", opts.get("wasm-no-simd"))
    r3 = xac_push_opt_flag(r2, "--wasm-no-tail-call", opts.get("wasm-no-tail-call"))
    r4 = xac_push_opt_flag(r3, "--wasm-compact", opts.get("wasm-compact"))
    r5 = xac_push_opt_flag(r4, "--wasm-strip", opts.get("wasm-strip"))
    r6 = xac_push_opt_flag(r5, "--wasm-import-memory", opts.get("wasm-import-memory"))
    r7 = xac_push_opt_kv(r6, "--wasm-min-pages", opts.get("wasm-min-pages"))
    r8 = xac_push_opt_kv(r7, "--wasm-max-pages", opts.get("wasm-max-pages"))
    return xac_push_opt_kv(r8, "--wasm-stack-size", opts.get("wasm-stack-size"))

