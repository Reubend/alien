// [Alien pure view (rust) | 76 fns, 0 structs | 30 effectful]
// effects: sys-exec=2
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Return true iff source text src contains none of the conservative actor/import/socket needles.
pub fn xac_acr_no_needles_p(src: String, needles: XacStrlist) -> bool {
    if needles.is_none() {
        true
    } else if (string_find(src, head(needles), 0) >= 0) {
        None
    } else {
        xac_acr_no_needles_p(src, tail(needles))
    }
}

/// Conservatively check whether single-file source path is strictly actor-free for stock delegation under --acr.
/// The reader folds ASCII case in every symbol (`SPAWN`, `|Import|` and `DefMacro` name the lowercase forms), so the
/// lowercase needles are matched against an ASCII-lowercased copy of the source.
// !caps: (!fs-ro !try)
pub fn xac_acr_source_actor_free_p(path: String) -> bool {
    let r = xa_try(
        (|| {
            read_file(path)
        })
    );
    if (!(al_eq(al_at(r, 0), sym("ok")))) {
        None
    } else {
        xac_acr_no_needles_p(string_downcase(al_at(r, 1)), vec![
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
    }
}

/// Extract canonical manifest-safe file paths from resolved `(path . src)` pairs, returning nil if any path has CR/LF.
// local
// !caps: (!fs-ro !exec !try)
fn xac_xao_pair_paths_loop(pairs: Vec<XacStrpair>, acc: XacStrlist) -> Val {
    if pairs.is_none() {
        reverse(acc)
    } else {
        let raw = head(head(pairs));
        let p = al_or(xac_realpath(raw), || raw);
        if ((string_find(p, "\n", 0) >= 0) || (string_find(p, "\r", 0) >= 0)) {
            None
        } else {
            xac_xao_pair_paths_loop(tail(pairs), cons(p, acc))
        }
    }
}

/// Ordered list of all output-affecting option keys hashed into `--mod-cache` Layer-3 keys.
// local
fn xac_mc_hashed_opt_keys() -> XacStrlist {
    vec![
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
}

/// Driver/routing option keys that do not alter compiled output bytes (safe to ignore in Layer-3 keys).
// local
fn xac_mc_driver_opt_keys() -> XacStrlist {
    vec![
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
}

/// Deny-by-default check: every active option in `opts` must be explicitly allowlisted for Layer-3 caching.
// local
fn xac_mc_opts_allowed_loop(opts: XacOpts, ks: XacStrlist, hashed: XacStrlist, driver: XacStrlist) -> bool {
    if ks.is_none() {
        true
    } else {
        let k = head(ks);
        if opts.get(k).is_none() {
            xac_mc_opts_allowed_loop(opts, tail(ks), hashed, driver)
        } else if (al_truthy(&(xac_str_list_contains_p(hashed, k))) ||
            al_truthy(&(xac_str_list_contains_p(driver, k)))) {
            xac_mc_opts_allowed_loop(opts, tail(ks), hashed, driver)
        } else {
            None
        }
    }
}

/// True when `opts` is a pure single-output build with only allowlisted keys (fails closed on `--opt-stats`, `--run`, `-g`, etc.).
// local
fn xac_mc_art_eligible_p(opts: XacOpts) -> bool {
    let out_p = al_or(opts.get("out-obj"), || opts.get("bin"));
    if stringp(out_p) {
        if (out_p.len() > 0) {
            xac_mc_opts_allowed_loop(opts, map_keys(opts), xac_mc_hashed_opt_keys(), xac_mc_driver_opt_keys())
        } else {
            None
        }
    } else {
        None
    }
}

/// Canonical string encoding of one option key/value pair for `--mod-cache` key derivation.
// local
fn xac_mc_opt_str(opts: XacOpts, k: String) -> String {
    let v = opts.get(k);
    if v.is_none() {
        ""
    } else if al_eq(v, true) {
        concat(k, "=1\n")
    } else if stringp(v) {
        concat(k, "=", v, "\n")
    } else {
        concat(k, "=", v.to_string(), "\n")
    }
}

/// Build the canonical frontend/target/codegen flags digest string for `--mod-cache` Layer-3 isolation.
// local
fn xac_mc_art_flags_loop(opts: XacOpts, ks: XacStrlist, acc: XacStrlist) -> String {
    if ks.is_none() {
        bytes_concat(reverse(acc))
    } else {
        xac_mc_art_flags_loop(opts, tail(ks), cons(xac_mc_opt_str(opts, head(ks)), acc))
    }
}

/// Digest `--opt` external inputs (`alien-opt` binary SHA-256 and `--opt-laws` file content SHA-256); nil fails closed.
// local
// !caps: (!fs !exec !try)
fn xac_mc_opt_extra_fp(opts: XacOpts, mc_dir: String, self_dir: String) -> Val {
    if opts.get("opt").is_none() {
        ""
    } else {
        let ob = xac_resolve_opt_bin(opts, self_dir);
        if head(ob).is_none() {
            None
        } else {
            let ofp = xac_mc_comp_fp(mc_dir, tail(ob));
            if (!stringp(ofp)) {
                None
            } else {
                let lp = opts.get("opt-laws");
                if lp.is_none() {
                    concat("opt-bin-fp=", ofp, "\n")
                } else {
                    let lr = xa_try(
                        (|| {
                            read_file(lp)
                        })
                    );
                    if (al_eq(al_at(lr, 0), sym("ok")) && stringp(al_at(lr, 1))) {
                        concat("opt-bin-fp=", ofp, "\nopt-laws-sha=", xac_macro_digest(al_at(lr, 1)), "\n")
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Compute the strict SHA-256 Layer-3 cache key (binding CLI self-fp, compiler fp, opt inputs, all flags, and source bytes), or nil.
// local
// !caps: (!fs !exec !try)
fn xac_mc_art_key(opts: XacOpts, mc_dir: String, self_fp: String, comp_fp: String, self_dir: String, src: String) -> Val {
    let opt_extra = xac_mc_opt_extra_fp(opts, mc_dir, self_dir);
    if opt_extra.is_none() {
        None
    } else {
        let fstr = xac_mc_art_flags_loop(opts, xac_mc_hashed_opt_keys(), vec![(if (!opts.get("out-obj").is_none()) { "kind=obj\n" } else { "kind=elf\n" })]);
        xac_macro_digest(concat("ALNMC3\n", self_fp, "\n", comp_fp, "\n", opt_extra, fstr, "\n", src.len().to_string(), "\n", xac_macro_digest(src)))
    }
}

/// Read and verify a private mode-0600 `ALNMC3` cached binary artifact bound to `key`; returns raw bytes or nil.
// local
// !caps: (!fs-ro !try)
fn xac_mc_art_read(path: String, key: String) -> Val {
    let st = xac_try_lstat(path);
    if (!(al_truthy(&(st)) && (nth(2, st) == 33152) && (head(st) <= 134217728))) {
        None
    } else {
        let r = xa_try(
            (|| {
                read_file(path)
            })
        );
        if (!(al_eq(al_at(r, 0), sym("ok")) && stringp(al_at(r, 1)))) {
            None
        } else {
            let raw = al_at(r, 1);
            let n = raw.len();
            if ((n < 74) ||
                (!((&raw[0..7] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "ALNMC3\n")) ||
                (!(al_at(raw, 71) == 10))) {
                None
            } else {
                let csum = (&raw[7..71] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let nl3 = bytes_find_byte(raw, 72, 10);
                if ((nl3 < 73) || (al_wrap((nl3 + 1)) >= n)) {
                    None
                } else {
                    let dlen = (&raw[72..nl3] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                    let payload = (&raw[al_wrap((nl3 + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                    let want = xac_macro_digest(concat("ALNMC3-SUM\n", key, "\n", payload));
                    if ((payload.len().to_string() == dlen) && (want == csum)) {
                        payload
                    } else {
                        None
                    }
                }
            }
        }
    }
}

/// Atomically write a key-bound mode-0600 `ALNMC3` artifact via random UUID temp + `sys-rename` + bounded pruning.
// local
// !caps: (!fs !try)
fn xac_mc_art_write(dir: String, path: String, key: String, payload: String) -> Val {
    let id = xac_read_proc_uuid();
    if id.is_none() {
        None
    } else {
        let csum = xac_macro_digest(concat("ALNMC3-SUM\n", key, "\n", payload));
        let hdr = concat("ALNMC3\n", csum, "\n", payload.len().to_string(), "\n");
        let body = bytes_concat(vec![hdr, payload]);
        let tmp = xac_path_join(dir, concat(".tmp.", id, ".mc3"));
        let wr = xa_try(
            (|| {
                (if al_truthy(&(bytes_write_file(body, tmp, 384))) { sys_rename(tmp, path) } else { None })
            })
        );
        if (al_eq(al_at(wr, 0), sym("ok")) && al_truthy(&(al_at(wr, 1)))) {
            xac_mc_prune_dir(dir, path)
        } else {
            xa_try(
                (|| {
                    sys_unlink(tmp)
                })
            );
            None
        }
    }
}

/// Atomically publish a Layer-3 cache hit via zero-fork CSPRNG sibling staging + `sys-rename` when the parent directory
/// is safe (falling back to a private staging dir), never following output symlinks.
// local
// !caps: (!io !fs !exec !try)
fn xac_mc_publish_hit(opts: XacOpts, art_hit: String, bpair: Val, t0: i64) -> i64 {
    let is_obj = (!opts.get("out-obj").is_none());
    let out_p = (if al_truthy(&(is_obj)) { opts.get("out-obj") } else { opts.get("bin") });
    let mode = (if al_truthy(&(is_obj)) { 420 } else { 493 });
    let pdir = xac_dirname(out_p);
    let uuid = (if al_truthy(&(xac_staging_dir_safe_for_file_p(pdir))) { xac_read_proc_uuid() } else { None });
    let fast_tmp = (if al_truthy(&(uuid)) { xac_path_join(pdir, concat(".alien-out.", uuid)) } else { None });
    if (stringp(fast_tmp) && xac_try_lstat(fast_tmp).is_none()) {
        let wr = xa_try(
            (|| {
                if al_truthy(&(bytes_write_file(art_hit, fast_tmp, mode))) {
                    sys_rename(fast_tmp, out_p)
                } else {
                    None
                }
            })
        );
        let ok = (if al_eq(al_at(wr, 0), sym("ok")) { al_at(wr, 1) } else { None });
        let _ul = if al_truthy(&(ok)) {
            None
        } else {
            xa_try(
                (|| {
                    sys_unlink(fast_tmp)
                })
            )
        };
        let _cb = xac_cleanup_bundle(bpair);
        if al_truthy(&(ok)) {
            xac_emit_build_ok_sized(opts, out_p, "mod-cache", "", t0, art_hit.len());
            0
        } else {
            xac_err_opts(opts, "compile", concat("could not publish output: ", out_p), 1, t0)
        }
    } else {
        xac_let_ok_with(
            e(
                {
                    xac_cleanup_bundle(bpair);
                    xac_err_opts(opts, "compile", e, 1, t0)
                }
            ),
            tmp_dir(xac_build_staging_dir(out_p))(),
            {
                let staged = xac_path_join(tmp_dir, "out.bin");
                let wr = xa_try(
                    (|| {
                        if al_truthy(&(bytes_write_file(art_hit, staged, mode))) {
                            sys_rename(staged, out_p)
                        } else {
                            None
                        }
                    })
                );
                let _rm = xac_rm_temp_dir(tmp_dir);
                let _cb = xac_cleanup_bundle(bpair);
                if (al_eq(al_at(wr, 0), sym("ok")) && al_truthy(&(al_at(wr, 1)))) {
                    xac_emit_build_ok_sized(opts, out_p, "mod-cache", "", t0, art_hit.len());
                    0
                } else {
                    xac_err_opts(opts, "compile", concat("could not publish output: ", out_p), 1, t0)
                }
            }
        )
    }
}

/// Execute the miss path for `--file`: run optional E-Graph opt / Tier-2 macro pass (reusing `pre-src` when non-nil),
/// compile, and publish Layer-3 artifact.
// local
// !caps: (!io !fs !net !exec !try)
fn xac_compile_staged_miss(eff_opts: XacOpts, compiler: String, self_dir: String, t0: i64, mc_dir: Val, comp_fp: Val, art_key: Val, art_path: Val, eff_work_path: String, bpair: Val, direct_stage: Val, pre_src: Val) -> i64 {
    let opts_mc = if (stringp(mc_dir) && stringp(comp_fp)) {
        map_put(map_put(eff_opts, "_mc-dir", mc_dir), "_mc-comp-fp", comp_fp)
    } else {
        eff_opts
    };
    let opts_w = map_put(map_put(opts_mc, "orig-file", xac_orig_label(eff_opts, "file")), "file", eff_work_path);
    let rc = if al_truthy(&(opts_w.get("opt"))) {
        xac_let_tagged(
            e(
                {
                    xac_cleanup_source_stage(direct_stage);
                    xac_cleanup_bundle(bpair);
                    xac_err_opts(opts_w, "opt", e, 1, t0)
                }
            ),
            sym("expanded"),
            mac_path,
            mpair,
            xac_macro_source_input_src(opts_w, cons(None, compiler), eff_work_path, bpair, true, pre_src),
            xac_let_ok_with(
                e(
                    {
                        xac_cleanup_mac(mpair);
                        xac_cleanup_source_stage(direct_stage);
                        xac_cleanup_bundle(bpair);
                        xac_err_opts(opts_w, "opt", e, 1, t0)
                    }
                ),
                (opt_pair(xac_run_egraph_opt(opts_w, self_dir, mac_path)))(),
                {
                    let r2 = xac_do_compile_with(map_put(opts_w, "file", tail(opt_pair)), compiler, self_dir, t0);
                    xac_cleanup_opt_pair(opt_pair);
                    xac_cleanup_mac(mpair);
                    xac_cleanup_source_stage(direct_stage);
                    xac_cleanup_bundle(bpair);
                    r2
                }
            )
        )
    } else {
        {
            let mac = xac_macro_compile_input_src(opts_w, cons(None, compiler), eff_work_path, bpair, pre_src);
            let mpair = (if al_eq(head(mac), sym("expanded")) { tail(mac) } else { None });
            let run_opts = (if al_truthy(&(mpair)) { map_put(opts_w, "file", tail(mpair)) } else { opts_w });
            let r2 = xac_do_compile_with(run_opts, compiler, self_dir, t0);
            xac_cleanup_mac(mpair);
            xac_cleanup_source_stage(direct_stage);
            xac_cleanup_bundle(bpair);
            r2
        }
    };
    if ((rc == 0) && stringp(art_path) && stringp(art_key) && stringp(mc_dir)) {
        let out_p = al_or(eff_opts.get("out-obj"), || eff_opts.get("bin"));
        let rd = xa_try(
            (|| {
                read_file(out_p)
            })
        );
        if (al_eq(al_at(rd, 0), sym("ok")) && stringp(al_at(rd, 1))) {
            xac_mc_art_write(mc_dir, art_path, art_key, al_at(rd, 1));
        }
    }
    rc
}

/// Compile a single --file input via import bundling + optional `--mod-cache` (single batched stat, zero-disk-write Layer-3 hit).
// local
// !caps: (!io !fs !net !exec !try)
fn xac_do_compile_bundled(eff_opts: XacOpts, file_p: String, compiler: String, self_dir: String, t0: i64, lib_ok: bool) -> i64 {
    let mc_res = xac_mc_resolve_dir_checked(eff_opts);
    if al_eq(head(mc_res), sym("err")) {
        xac_err_opts(eff_opts, "compile", tail(mc_res), 1, t0)
    } else {
        let mc_dir = (if al_eq(head(mc_res), sym("ok")) { tail(mc_res) } else { None });
        let fps = (if stringp(mc_dir) { xac_mc_dual_fps(mc_dir, compiler) } else { None });
        let comp_rec = (if al_truthy(&(fps)) { al_at(fps, 0) } else { None });
        let comp_fp = (if al_truthy(&(comp_rec)) { al_at(comp_rec, 2) } else { None });
        let self_fp = (if al_truthy(&(fps)) { al_at(fps, 1) } else { None });
        let pre_mc = if (stringp(mc_dir) && stringp(self_fp)) {
            cons(sym("ok"), cons(mc_dir, self_fp))
        } else {
            cons(sym("off"), None)
        };
        let art_elig = if stringp(self_fp) {
            (if stringp(comp_fp) { xac_mc_art_eligible_p(eff_opts) } else { None })
        } else {
            None
        };
        let bres = xac_prepare_bundle_src_opt(
            eff_opts,
            file_p,
            lib_ok,
            self_dir,
            cons(None, compiler),
            pre_mc,
            comp_rec,
            (!al_truthy(&(art_elig))),
            true
        );
        if al_eq(head(bres), sym("err")) {
            xac_err_opts(eff_opts, "compile", tail(bres), 1, t0)
        } else if (al_eq(head(bres), sym("raw")) || al_eq(head(bres), sym("direct-src"))) {
            let is_dir = al_eq(head(bres), sym("direct-src"));
            let raw_src = (if al_truthy(&(is_dir)) { tail(tail(bres)) } else { al_at(tail(bres), 2) });
            let art_key = xac_mc_art_key(eff_opts, mc_dir, self_fp, comp_fp, self_dir, raw_src);
            let art_path = (if stringp(art_key) { xac_path_join(mc_dir, concat("art_", art_key, ".mc3")) } else { None });
            let art_hit = (if stringp(art_path) { xac_mc_art_read(art_path, art_key) } else { None });
            if stringp(art_hit) {
                xac_mc_publish_hit(eff_opts, art_hit, None, t0)
            } else {
                let mv = if al_truthy(&(is_dir)) {
                    None
                } else {
                    {
                        let rv = tail(bres);
                        xac_finish_bundle_macros(
                            eff_opts,
                            self_dir,
                            cons(None, compiler),
                            comp_rec,
                            al_at(rv, 0),
                            al_at(rv, 1)
                        )
                    }
                };
                let work_src = (if al_truthy(&(is_dir)) { raw_src } else { al_at(mv, 3) });
                let st_res = if ((!al_truthy(&(is_dir))) || stringp(art_key)) {
                    xac_stage_source(work_src)
                } else {
                    cons(true, None)
                };
                if (!al_truthy(&(head(st_res)))) {
                    xac_err_opts(eff_opts, "compile", tail(st_res), 1, t0)
                } else {
                    let st_pair = tail(st_res);
                    let bpair = if al_truthy(&(is_dir)) {
                        None
                    } else {
                        cons(vec![st_pair, al_at(mv, 0), al_at(mv, 1), al_at(mv, 2)], tail(st_pair))
                    };
                    let direct_stage = (if al_truthy(&(is_dir)) { st_pair } else { None });
                    let eff_work_path = (if al_truthy(&(st_pair)) { tail(st_pair) } else { head(tail(bres)) });
                    xac_compile_staged_miss(eff_opts, compiler, self_dir, t0, mc_dir, comp_fp, art_key, art_path, eff_work_path, bpair, direct_stage, (if al_truthy(&(is_dir)) { raw_src } else { work_src }))
                }
            }
        } else if al_eq(head(bres), sym("direct-fast")) {
            xac_compile_staged_miss(eff_opts, compiler, self_dir, t0, mc_dir, comp_fp, None, None, head(tail(bres)), None, None, tail(tail(bres)))
        } else {
            let is_b = al_eq(head(bres), sym("bundled"));
            let bpair = (if al_truthy(&(is_b)) { tail(bres) } else { None });
            let work_path = (if al_truthy(&(is_b)) { tail(bpair) } else { tail(bres) });
            xac_compile_staged_miss(eff_opts, compiler, self_dir, t0, mc_dir, comp_fp, None, None, work_path, bpair, None, None)
        }
    }
}

/// Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
// local
// !caps: (!io !fs !net !exec !try)
fn xac_do_compile_file_ex(opts: XacOpts, file_p: String, compiler: String, self_dir: String, t0: i64, lib_ok: bool) -> i64 {
    let want_xao = ((!opts.get("xao-cache").is_none()) || (!opts.get("auto-xao").is_none()));
    let acr_fp = if al_truthy(&(opts.get("acr"))) {
        if (!al_truthy(&(want_xao))) {
            if opts.get("acr-coop").is_none() {
                if opts.get("acr-rt-qos").is_none() {
                    if opts.get("acr-workers").is_none() {
                        if opts.get("no-actor-fastpath").is_none() {
                            if (!al_truthy(&(xac_a64_target_p(opts)))) {
                                if (!al_truthy(&(xac_apple_target_p(opts)))) {
                                    xac_acr_source_actor_free_p(file_p)
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    } else {
        None
    };
    let opts0 = (if al_truthy(&(acr_fp)) { map_put(opts, "acr-fastpath", true) } else { opts });
    let eff_opts = if (al_truthy(&(opts0.get("auto-xao"))) && opts0.get("xao-cache").is_none()) {
        map_put(opts0, "xao-cache", xac_path_join(xac_dirname(file_p), ".alien_xao_cache"))
    } else {
        opts0
    };
    let xao_dir = eff_opts.get("xao-cache");
    let use_xao = ((!xao_dir.is_none()) && eff_opts.get("opt").is_none());
    if al_truthy(&(use_xao)) {
        let sec_err = xac_unsupported_xao_flags_err(
            eff_opts,
            (if al_truthy(&(eff_opts.get("auto-xao"))) { "--auto-xao" } else { "--xao-cache" })
        );
        if (!sec_err.is_none()) {
            xac_err_opts(eff_opts, "compile", sec_err, 1, t0)
        } else {
            let dres = xac_resolve_entry_deps_ex(eff_opts, file_p, lib_ok);
            if al_eq(head(dres), sym("err")) {
                xac_err_opts(eff_opts, "compile", tail(dres), 1, t0)
            } else if al_eq(head(dres), sym("direct")) {
                let abs_f = al_or(xac_realpath(file_p), || file_p);
                xac_do_compile_with(
                    map_put(map_put(eff_opts, "xao-files", vec![abs_f]), "xao-nan-fallback", true),
                    compiler,
                    self_dir,
                    t0
                )
            } else {
                let xpaths = xac_xao_pair_paths_loop(tail(dres), None);
                if (!xpaths.is_none()) {
                    xac_do_compile_with(
                        map_put(map_put(map_put(eff_opts, "orig-file", xac_orig_label(eff_opts, "file")), "xao-files", xpaths), "xao-nan-fallback", true),
                        compiler,
                        self_dir,
                        t0
                    )
                } else {
                    let bsrc = xac_concat_pair_contents_loop(tail(dres), None);
                    xac_let_ok_with(
                        e(xac_err_opts(eff_opts, "compile", e, 1, t0)),
                        (cached(xac_ensure_bundle_cached(xao_dir, bsrc)))(),
                        xac_do_compile_with(
                            map_put(map_put(map_put(eff_opts, "orig-file", xac_orig_label(eff_opts, "file")), "xao-files", vec![cached]), "xao-nan-fallback", true),
                            compiler,
                            self_dir,
                            t0
                        )
                    )
                }
            }
        }
    } else {
        xac_do_compile_bundled(eff_opts, file_p, compiler, self_dir, t0, lib_ok)
    }
}

/// Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
// !caps: (!io !fs !net !exec !try)
pub fn xac_do_compile_file(opts: XacOpts, file_p: String, compiler: String, self_dir: String, t0: i64) -> i64 {
    xac_do_compile_file_ex(opts, file_p, compiler, self_dir, t0, None)
}

/// Compare precomputed stat tuples for output and input, falling back to realpath / test -ef only when size/mtime/mode match.
// local
// !caps: (!fs-ro !exec !try)
fn xac_output_alias_sts_p(output: Val, out_st: Val, input: Val, in_st: Val) -> bool {
    if (output.is_none() || out_st.is_none() || input.is_none() || in_st.is_none()) {
        None
    } else if ((!(nth(0, out_st) == nth(0, in_st))) ||
        (!(nth(1, out_st) == nth(1, in_st))) ||
        (!(nth(2, out_st) == nth(2, in_st)))) {
        None
    } else {
        let ro = xac_realpath(output);
        let ri = xac_realpath(input);
        if (al_truthy(&(ro)) && al_truthy(&(ri)) && (ro == ri)) {
            true
        } else {
            (head(sys_exec(vec!["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", output, input], "")) == 0)
        }
    }
}

/// Check whether output (with precomputed sys-stat tuple out-st) aliases input, falling back to shell test -ef only for distinct canonical paths sharing size/mtime/mode (hard links).
// !caps: (!fs-ro !exec !try)
pub fn xac_output_alias_st_p(output: Val, out_st: Val, input: Val) -> bool {
    if (output.is_none() || out_st.is_none() || input.is_none()) {
        None
    } else {
        xac_output_alias_sts_p(output, out_st, input, xac_try_stat(input))
    }
}

/// Check whether two existing paths refer to the same file without forking in the common non-hardlink case.
// !caps: (!fs-ro !exec !try)
pub fn xac_output_alias_p(output: Val, input: Val) -> bool {
    if (output.is_none() || input.is_none()) {
        None
    } else {
        xac_output_alias_st_p(output, xac_try_stat(output), input)
    }
}

/// Scan every non-comment manifest entry to ensure a build output path does not alias any manifest input file.
// !caps: (!exec !fs-ro !try)
pub fn xac_manifest_output_alias_loop(text: String, pos: i64, output: String, out_st: Val, man_dir: Val) -> bool {
    if (pos >= text.len()) {
        None
    } else {
        let nl = string_find(text, "\n", pos);
        let end = (if (nl < 0) { text.len() } else { nl });
        let entry = xac_trim((&text[pos..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if ((entry.len() > 0) &&
            (!(al_at(entry, 0) == 35)) &&
            al_truthy(&(xac_output_alias_st_p(output, out_st, if (al_truthy(&(man_dir)) &&
                    (!al_truthy(&(xac_abs_path_p(entry)))) &&
                    (!al_truthy(&(xac_regular_file_p(entry))))) {
                xac_path_join(man_dir, entry)
            } else {
                entry
            })))) {
            true
        } else {
            xac_manifest_output_alias_loop(text, al_wrap((end + 1)), output, out_st, man_dir)
        }
    }
}

/// Check whether a proposed build output aliases the compiler, source, manifest, or manifest members, reusing cached stat tuples.
// local
// !caps: (!exec !fs-ro !try)
fn xac_build_output_alias_with_st_p(opts: XacOpts, output: Val, compiler: String, comp_st: Val, file_st: Val) -> bool {
    if output.is_none() {
        None
    } else {
        let out_st = xac_try_stat(output);
        if out_st.is_none() {
            None
        } else {
            let manifest = opts.get("manifest");
            let file_p = opts.get("file");
            al_or(
                if comp_st.is_none() {
                    xac_output_alias_st_p(output, out_st, compiler)
                } else {
                    xac_output_alias_sts_p(output, out_st, compiler, comp_st)
                },
                || al_or(
                    (if file_p.is_none() { None } else { (if file_st.is_none() { xac_output_alias_st_p(output, out_st, file_p) } else { xac_output_alias_sts_p(output, out_st, file_p, file_st) }) }),
                    || al_or(
                        xac_output_alias_st_p(output, out_st, manifest),
                        || if al_truthy(&(manifest)) {
                            {
                                let mr = xac_try_read_file(manifest);
                                if al_truthy(&(head(mr))) {
                                    xac_manifest_output_alias_loop(tail(mr), 0, output, out_st, (if al_truthy(&(opts.get("xao-cache"))) { xac_dirname(manifest) } else { None }))
                                } else {
                                    None
                                }
                            }
                        } else {
                            None
                        }
                    )
                )
            )
        }
    }
}

/// Check whether a proposed build output aliases the compiler binary, source file, manifest, or any manifest member.
// !caps: (!exec !fs-ro !try)
pub fn xac_build_output_alias_p(opts: XacOpts, output: Val, compiler: String) -> bool {
    xac_build_output_alias_with_st_p(opts, output, compiler, None, None)
}

/// Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
/// `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
/// their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
/// `strict` (whole-program build, one flat scope) also rejects private `def-` collisions; XAO builds give every file its
/// own scope for private helpers (a private helper may shadow a public name of another file inside its own unit), so only
/// two PUBLIC definitions of one name in different files are an error there.
/// Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil for other forms.
pub fn xac_dup_def_name(f: Val) -> Val {
    if (pairp(f) &&
        pairp(tail(f)) &&
        symbolp(head(f)) &&
        ((head(f).to_string() == "def") ||
            (head(f).to_string() == "defun") ||
            (head(f).to_string() == "def-") ||
            (head(f).to_string() == "defun-local"))) {
        let hdr = nth(1, f);
        let nm = (if symbolp(hdr) { hdr } else { (if (pairp(hdr) && symbolp(head(hdr))) { head(hdr) } else { None }) });
        if al_truthy(&(nm)) {
            cons(nm.to_string(), ((head(f).to_string() == "def") || (head(f).to_string() == "defun")))
        } else {
            None
        }
    } else {
        None
    }
}

/// Scan one file's top-level forms for cross-file duplicate definitions under strict or public-only rules.
pub fn xac_dup_scan_forms(forms: Vec<Val>, path: String, seen: XacDupseenmap, strict: bool) -> Val {
    if forms.is_none() {
        seen
    } else {
        let d = xac_dup_def_name(head(forms));
        let nm = (if al_truthy(&(d)) { head(d) } else { None });
        let prev = (if al_truthy(&(nm)) { seen.get(nm) } else { None });
        let pub_path = (if al_truthy(&(prev)) { tail(prev) } else { None });
        if nm.is_none() {
            xac_dup_scan_forms(tail(forms), path, seen, strict)
        } else if (al_truthy(&(strict)) && al_truthy(&(prev)) && (!(head(prev) == path))) {
            concat("Duplicate definition of ", nm, " (in ", head(prev), " and ", path, ")")
        } else if (al_truthy(&(tail(d))) && al_truthy(&(pub_path)) && (!(pub_path == path))) {
            concat("Duplicate definition of ", nm, " (in ", pub_path, " and ", path, ")")
        } else {
            xac_dup_scan_forms(tail(forms), path, map_put(seen, nm, cons(
                (if al_truthy(&(prev)) { head(prev) } else { path }),
                if al_truthy(&(tail(d))) {
                    (if al_truthy(&(pub_path)) { pub_path } else { path })
                } else {
                    pub_path
                }
            )), strict)
        }
    }
}

/// Parse and check a list of manifest files for duplicate top-level definitions across files.
// !caps: (!fs-ro !try)
pub fn xac_dup_scan_files(paths: XacStrlist, seen: XacDupseenmap, strict: bool) -> Val {
    if paths.is_none() {
        None
    } else {
        let rd = xac_try_read_file(head(paths));
        if head(rd).is_none() {
            tail(rd)
        } else {
            let pr = xac_parse_lisp(tail(rd));
            let r = if al_truthy(&(head(pr))) {
                xac_dup_scan_forms(tail(pr), head(paths), seen, strict)
            } else {
                seen
            };
            if stringp(r) {
                r
            } else {
                xac_dup_scan_files(tail(paths), r, strict)
            }
        }
    }
}

/// Resolve non-comment regular file paths listed in a manifest for cross-file duplicate checking.
// !caps: (!fs-ro !try)
pub fn xac_manifest_dup_paths(text: String, pos: i64, man_dir: String, acc: XacStrlist) -> XacStrlist {
    if (pos >= text.len()) {
        reverse(acc)
    } else {
        let nl = string_find(text, "\n", pos);
        let end = (if (nl < 0) { text.len() } else { nl });
        let entry = xac_trim((&text[pos..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let p = if ((!al_truthy(&(xac_abs_path_p(entry)))) && (!al_truthy(&(xac_regular_file_p(entry))))) {
            xac_path_join(man_dir, entry)
        } else {
            entry
        };
        xac_manifest_dup_paths(text, al_wrap((end + 1)), man_dir, if ((entry.len() > 0) && (!(al_at(entry, 0) == 35)) && al_truthy(&(xac_regular_file_p(p)))) {
            cons(p, acc)
        } else {
            acc
        })
    }
}

/// Run cross-file duplicate definition validation over all files referenced by a manifest.
// !caps: (!fs-ro !try)
pub fn xac_manifest_dup_err(manifest: String, strict: bool) -> Val {
    let rd = xac_try_read_file(manifest);
    if head(rd).is_none() {
        tail(rd)
    } else {
        xac_dup_scan_files(xac_manifest_dup_paths(tail(rd), 0, xac_dirname(manifest), None), HashMap::new(), strict)
    }
}

/// Name defined by a top-level `def`/`defun`/`def-`/`defun-local` form (plain or generic `(name tp ...)` header), or nil.
pub fn xac_top_def_name(f: Val) -> Val {
    if (pairp(f) &&
        symbolp(head(f)) &&
        pairp(tail(f)) &&
        al_truthy(&(xac_str_list_contains_p(vec!["def", "defun", "def-", "defun-local"], head(f).to_string())))) {
        let nm = nth(1, f);
        if symbolp(nm) {
            nm.to_string()
        } else if (pairp(nm) && symbolp(head(nm)) && pairp(tail(nm))) {
            head(nm).to_string()
        } else {
            None
        }
    } else {
        None
    }
}

/// True when a top-level `(export ...)` form's symbol list names `nm`.
pub fn xac_export_names_p(syms: Val, nm: String) -> bool {
    if (!pairp(syms)) {
        None
    } else if (symbolp(head(syms)) && (head(syms).to_string() == nm)) {
        true
    } else {
        xac_export_names_p(tail(syms), nm)
    }
}

/// Scan top-level forms into `#(cli-main-public fn-defined exports-seen cli-main-listed)` for `xac-run-shadowed-p`.
pub fn xac_run_shadow_scan(forms: Val, fn_: String, acc: Vec<Val>) -> Vec<Val> {
    if (!pairp(forms)) {
        acc
    } else {
        let f = head(forms);
        let hd = (if (pairp(f) && symbolp(head(f))) { head(f).to_string() } else { "" });
        let nm = xac_top_def_name(f);
        xac_run_shadow_scan(tail(forms), fn_, (if (hd == "export") { vec![
            al_at(acc, 0),
            al_at(acc, 1),
            true,
            al_or(al_at(acc, 3), || xac_export_names_p(tail(f), "xa-cli-main"))
        ] } else { (if nm.is_none() { acc } else { vec![
            al_or(al_at(acc, 0), || ((nm == "xa-cli-main") && ((hd == "def") || (hd == "defun")))),
            al_or(al_at(acc, 1), || (nm == fn_)),
            al_at(acc, 2),
            al_at(acc, 3)
        ] }) }))
    }
}

/// A compiled program whose exported `xa-cli-main` owns argv ignores `--call`, so `--run <fn>` naming another
/// top-level function of the entry file would silently run `xa-cli-main` instead (`--jit-aln` calls `fn`).
// !caps: (!fs-ro !try)
pub fn xac_run_shadowed_p(path: String, fn_: Val) -> bool {
    if ((!stringp(fn_)) || (string_downcase(fn_) == "xa-cli-main")) {
        None
    } else {
        let r = xa_try(
            (|| {
                read_file(path)
            })
        );
        let txt = (if al_eq(al_at(r, 0), sym("ok")) { al_at(r, 1) } else { "" });
        if (string_find(string_downcase(txt), "xa-cli-main", 0) < 0) {
            None
        } else {
            let pr = try_parse_lisp(txt);
            if (!(al_eq(al_at(pr, 0), sym("ok")))) {
                None
            } else {
                let acc = xac_run_shadow_scan(al_at(pr, 1), string_downcase(fn_), vec![None, None, None, None]);
                if al_truthy(&(al_at(acc, 0))) {
                    if al_truthy(&(al_at(acc, 1))) {
                        (if (!(al_truthy(&(al_at(acc, 2))))) { true } else { al_at(acc, 3) })
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    }
}

/// Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files, optionally permitting legal POSIX tab/LF/CR bytes.
// !caps: (!fs-ro !exec !try)
pub fn xac_validate_out_path_ex(opts: XacOpts, flag: String, out_p: Val, compiler: String, allow_ws_ctrl: bool) -> Val {
    if out_p.is_none() {
        None
    } else if ((out_p.len() == 0) ||
        al_truthy(&(if al_truthy(&(allow_ws_ctrl)) {
            xac_has_bad_ctrl_p(out_p)
        } else {
            xac_has_bad_path_ctrl_p(out_p)
        }))) {
        concat("invalid ", flag, " path: ", out_p)
    } else {
        let shit = xac_path_symlink_hit_ex(out_p, allow_ws_ctrl);
        if (!shit.is_none()) {
            concat("Security error: refusing symlinked ", flag, " path: ", shit)
        } else if al_truthy(&(xac_build_output_alias_p(opts, out_p, compiler))) {
            concat(flag, " aliases a compiler input")
        } else if al_truthy(&({
            let st = xac_try_stat(out_p);
            (if al_truthy(&(st)) { nth(3, st) } else { None })
        })) {
            concat(flag, " path is a directory: ", out_p)
        } else if al_truthy(&({
            let lst = xac_try_lstat(out_p);
            (if al_truthy(&(lst)) { (!((nth(2, lst) & 61440) == 32768)) } else { None })
        })) {
            concat("Security error: refusing non-regular ", flag, " path: ", out_p)
        } else {
            None
        }
    }
}

/// Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files.
// !caps: (!fs-ro !exec !try)
pub fn xac_validate_out_path(opts: XacOpts, flag: String, out_p: Val, compiler: String) -> Val {
    xac_validate_out_path_ex(opts, flag, out_p, compiler, None)
}

/// Validate all active object/link/header output paths and check for output-to-header aliasing.
// !caps: (!fs-ro !exec !try)
pub fn xac_validate_obj_outputs(opts: XacOpts, compiler: String) -> Val {
    let out_obj = opts.get("out-obj");
    let link_exe = opts.get("link-exe");
    let link_shared = opts.get("link-shared");
    let link_static = opts.get("link-staticlib");
    let hdr = opts.get("emit-header");
    let primary = if al_truthy(&(out_obj)) {
        out_obj
    } else {
        if al_truthy(&(link_exe)) {
            link_exe
        } else {
            (if al_truthy(&(link_shared)) { link_shared } else { link_static })
        }
    };
    let e1 = xac_validate_out_path(opts, "--out-obj", out_obj, compiler);
    let e2 = if al_truthy(&(e1)) {
        e1
    } else {
        xac_validate_out_path(opts, "--link-exe", link_exe, compiler)
    };
    let e3 = if al_truthy(&(e2)) {
        e2
    } else {
        xac_validate_out_path(opts, "--link-shared", link_shared, compiler)
    };
    let e4 = if al_truthy(&(e3)) {
        e3
    } else {
        xac_validate_out_path(opts, "--link-staticlib", link_static, compiler)
    };
    let mm = opts.get("emit-modulemap");
    let e5 = if al_truthy(&(e4)) {
        e4
    } else {
        xac_validate_out_path(opts, "--emit-header", hdr, compiler)
    };
    let e6 = if al_truthy(&(e5)) {
        e5
    } else {
        xac_validate_out_path(opts, "--emit-modulemap", mm, compiler)
    };
    if (!e6.is_none()) {
        e6
    } else if (al_truthy(&(xac_wasm_flags_p(opts))) &&
        (!(al_truthy(&(xac_wasm_target_p(opts))) && (!out_obj.is_none())))) {
        "--wasm-* flags require --target wasm32-unknown-unknown or wasm32-wasi with --out-obj <path.wasm>"
    } else if (al_truthy(&(opts.get("wasm-import-memory"))) &&
        (!(opts.get("target") == "wasm32-unknown-unknown"))) {
        "--wasm-import-memory requires --target wasm32-web (wasm32-unknown-unknown)"
    } else if (!xac_soname_err(opts).is_none()) {
        xac_soname_err(opts)
    } else if ((!hdr.is_none()) && (!primary.is_none()) && al_truthy(&(xac_fs_paths_alias_p(hdr, primary)))) {
        "--emit-header path aliases the primary build output"
    } else if ((!mm.is_none()) && (!primary.is_none()) && al_truthy(&(xac_fs_paths_alias_p(mm, primary)))) {
        "--emit-modulemap path aliases the primary build output"
    } else if ((!mm.is_none()) && (!hdr.is_none()) && al_truthy(&(xac_fs_paths_alias_p(mm, hdr)))) {
        "--emit-modulemap path aliases the --emit-header path"
    } else {
        None
    }
}

/// Run opt-in static warnings (`--warn=...`) on `file-p`, emitting stderr/JSON output and failing under `-Werror`.
// local
// !caps: (!io !fs !exec !try)
fn xac_run_static_warnings(opts: XacOpts, file_p: String, t0: i64) -> XacResult<Val> {
    let mask = al_map_get_or(opts, "warn-mask", 0);
    if (mask == 0) {
        cons(true, opts)
    } else {
        let rd = xa_try(
            (|| {
                read_file(file_p)
            })
        );
        let src = (if (al_eq(al_at(rd, 0), sym("ok")) && stringp(al_at(rd, 1))) { al_at(rd, 1) } else { "" });
        let ws = xac_warn_analyze_src(src, mask);
        let wjson = xac_warn_json_array(file_p, ws, None);
        if ws.is_none() {
            cons(true, (if al_truthy(&(opts.get("json"))) { map_put(opts, "warn-json", "[]") } else { opts }))
        } else if al_truthy(&(opts.get("warn-error"))) {
            if al_truthy(&(opts.get("json"))) {
                let ms = xac_format_ms((sys_time_ns() - t0));
                print(concat("{\"ok\":false,\"stage\":\"compile\",\"error\":\"warnings treated as errors (-Werror)\",\"warnings\":", wjson, ",\"ms\":", ms, "}"));
            } else {
                xac_write_stderr(xac_warn_format_text(file_p, src, ws, xac_diag_plain_p(opts), None));
                xac_write_stderr("xa_cli: error: warnings treated as errors (-Werror)\n");
            }
            cons(None, 1)
        } else {
            if (!al_truthy(&(opts.get("json")))) {
                xac_write_stderr(xac_warn_format_text(file_p, src, ws, xac_diag_plain_p(opts), None));
            }
            cons(true, (if al_truthy(&(opts.get("json"))) { map_put(opts, "warn-json", wjson) } else { opts }))
        }
    }
}

/// Top-level compile mode dispatcher with optional precomputed sys-stat tuple for --file.
// local
// !caps: (!io !fs !net !exec !try)
fn xac_do_compile_st(opts: XacOpts, self_dir: String, t0: i64, cached_file_st: Val) -> i64 {
    if al_truthy(&(xac_freestanding_target_p(opts))) {
        xac_dispatch_freestanding(opts, self_dir, t0)
    } else {
        let file_p = opts.get("file");
        let man_p = opts.get("manifest");
        let file_st = if file_p.is_none() {
            None
        } else {
            (if al_truthy(&(cached_file_st)) { cached_file_st } else { xac_try_stat(file_p) })
        };
        if (al_truthy(&(opts.get("sandbox"))) || al_truthy(&(opts.get("safe-jit")))) {
            xac_err_opts(opts, "cli", "--sandbox and --safe-jit require --jit-aln <path>", 1, t0)
        } else if (!xac_debug_info_err(opts).is_none()) {
            xac_err_opts(opts, "cli", xac_debug_info_err(opts), 1, t0)
        } else if (!xac_o0_conflict_err(opts).is_none()) {
            xac_err_opts(opts, "cli", xac_o0_conflict_err(opts), 1, t0)
        } else if ((!opts.get("gc-max-heap").is_none()) && al_truthy(&(xac_wasm_target_p(opts)))) {
            xac_err_opts(
                opts,
                "cli",
                "--gc-max-heap is not supported on wasm32 targets (use --wasm-max-pages <N>)",
                1,
                t0
            )
        } else if ((!opts.get("gc-max-heap").is_none()) &&
            (al_truthy(&(xac_obj_mode_p(opts))) || (!al_truthy(&(xac_elf_exe_target_p(opts)))))) {
            xac_err_opts(
                opts,
                "cli",
                "--gc-max-heap applies to native ELF executables (set ALIEN_MAX_HEAP=<bytes> at runtime for libraries)",
                1,
                t0
            )
        } else if (file_p.is_none() && man_p.is_none()) {
            xac_err_opts(
                opts,
                "cli",
                "provide --file <path>, --aln-manifest <path>, --jit-aln <path>, --compile-daemon, or --assemble <dir>",
                1,
                t0
            )
        } else if ((!file_p.is_none()) && (!al_truthy(&(xac_stat_regular_p(file_st))))) {
            xac_err_opts(opts, "cli", concat("input file not found: ", file_p), 1, t0)
        } else if ((!man_p.is_none()) && (!al_truthy(&(xac_regular_file_p(man_p))))) {
            xac_err_opts(opts, "cli", concat("manifest file not found: ", man_p), 1, t0)
        } else if ((!file_p.is_none()) && al_truthy(&(xac_run_shadowed_p(file_p, opts.get("run"))))) {
            xac_err_opts(
                opts,
                "run",
                concat("--run ", opts.get("run"), " would run xa-cli-main instead: the program exports xa-cli-main, which owns argv", " and ignores --call (pass --run xa-cli-main to run the script entry, or use --jit-aln to call ", opts.get("run"), ")"),
                1,
                t0
            )
        } else {
            let dup_err = if man_p.is_none() {
                None
            } else {
                xac_manifest_dup_err(man_p, opts.get("xao-cache").is_none())
            };
            if stringp(dup_err) {
                xac_err_opts(opts, "compile", dup_err, 1, t0)
            } else {
                let lib_err = xac_validate_lib_dir(opts);
                if (!lib_err.is_none()) {
                    xac_err_opts(opts, "cli", lib_err, 1, t0)
                } else {
                    xac_let_ok_with(
                        e(xac_err_opts(opts, "compile", e, 1, t0)),
                        (comp_pair(xac_resolve_compiler_st(opts, self_dir)))(),
                        {
                            let compiler = head(comp_pair);
                            let comp_st = tail(comp_pair);
                            let binary = opts.get("bin");
                            let obj_err = xac_validate_obj_outputs(opts, compiler);
                            let bin_err = (if (!obj_err.is_none()) { None } else { (if al_truthy(&(xac_build_output_alias_with_st_p(opts, binary, compiler, comp_st, file_st))) { "output aliases a compiler input" } else { xac_validate_out_path_ex(opts, "--out-elf", binary, compiler, true) }) });
                            if (!obj_err.is_none()) {
                                xac_err_opts(opts, "compile", obj_err, 1, t0)
                            } else if (!bin_err.is_none()) {
                                xac_err_opts(opts, "compile", bin_err, 1, t0)
                            } else if al_truthy(&(file_p)) {
                                let wr = xac_run_static_warnings(opts, file_p, t0);
                                if al_truthy(&(head(wr))) {
                                    xac_do_compile_file_ex(tail(wr), file_p, compiler, self_dir, t0, true)
                                } else {
                                    tail(wr)
                                }
                            } else {
                                xac_do_compile_with(opts, compiler, self_dir, t0)
                            }
                        }
                    )
                }
            }
        }
    }
}

/// Top-level compile mode dispatcher: validate inputs, duplicate definitions, --lib-dir, --run shadowing and output aliasing before building.
// !caps: (!io !fs !net !exec !try)
pub fn xac_do_compile(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    xac_do_compile_st(opts, self_dir, t0, None)
}

/// The limits are spliced unquoted into the daemon request: digits only, positive, no bignums.
pub fn xac_eval_limit_ok_p(s: Val) -> bool {
    (if al_truthy(&(xac_pos_uint_str(s))) { (s.len() <= 18) } else { None })
}

/// Resolve and authenticate the local endpoint, then require the daemon to run the selected compiler build before
/// sending the eval request: a daemon left over from a replaced compiler would otherwise evaluate with the stale build
/// (`--fast` builds cold in that case).
// local
// !caps: (!fs-ro !exec !try)
fn xac_eval_rpc(opts: XacOpts, compiler: String, req: String) -> XacResult<String> {
    xac_let_ok(
        (endpoint(xac_daemon_client_endpoint(opts, compiler)))(),
        {
            let sock = head(endpoint);
            let idr = xac_ux_rpc(sock, "(identity)", "7s", "7000");
            if head(idr).is_none() {
                idr
            } else if al_truthy(&(xac_daemon_identity_matches_p(idr, tail(endpoint)))) {
                xac_ux_rpc(sock, req, "7s", "7000")
            } else {
                cons(
                    None,
                    "the daemon runs a different compiler build (restart it: --daemon-stop, then --daemon-start)"
                )
            }
        }
    )
}

/// Handle --eval-fast: validate limits/syntax, check daemon socket trust and compiler identity, and run a sandboxed
/// eval RPC over AF_UNIX.
// !caps: (!io !fs !net !exec !try)
pub fn xac_do_eval_fast(opts: XacOpts, self_dir: String, t0: i64) -> i64 {
    let fn_name = opts.get("run");
    if fn_name.is_none() {
        xac_err_opts(opts, "eval-fast", "--eval-fast requires --run <fn>", 1, t0)
    } else {
        let code_str = opts.get("eval-fast");
        let args_str = al_map_get_or(opts, "args", "()");
        let caps_str = al_map_get_or(opts, "caps", "none");
        let max_bytes = al_map_get_or(opts, "max-bytes", "1048576");
        let max_steps = al_map_get_or(opts, "max-steps", "1000000");
        if (code_str.len() > 1048576) {
            xac_err_opts(opts, "eval-fast", "eval-fast expression exceeds 1048576 byte limit", 1, t0)
        } else if (args_str.len() > 1048576) {
            xac_err_opts(opts, "eval-fast", "eval-fast --args exceeds 1048576 byte limit", 1, t0)
        } else if (!(al_truthy(&(xac_eval_limit_ok_p(max_bytes))) && al_truthy(&(xac_eval_limit_ok_p(max_steps))))) {
            xac_err_opts(
                opts,
                "eval-fast",
                "--max-bytes and --max-steps must be positive decimal integers (at most 18 digits)",
                1,
                t0
            )
        } else if (al_truthy(&(xac_has_bad_ctrl_p(code_str))) ||
            al_truthy(&(xac_has_bad_ctrl_p(fn_name))) ||
            al_truthy(&(xac_has_bad_ctrl_p(args_str))) ||
            al_truthy(&(xac_has_bad_ctrl_p(caps_str)))) {
            xac_err_opts(opts, "eval-fast", "unsafe control character in eval-fast input", 1, t0)
        } else {
            xac_let_ok_with(
                e(xac_err_opts(opts, "eval-fast", concat("parse error: ", e), 1, t0)),
                _pchk(xac_parse_lisp(code_str))(),
                {
                    let no_tc_part = (if al_truthy(&(opts.get("no-typecheck"))) { " t" } else { (if al_truthy(&(opts.get("strict-types"))) { " strict" } else { "" }) });
                    let req = bytes_concat(
                        vec![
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
                    );
                    xac_let_ok_with(
                        e(
                            xac_err_opts(
                                opts,
                                "eval-fast",
                                if (e == "daemon not running") {
                                    "eval-fast requires a running daemon (run --daemon-start first)"
                                } else {
                                    e
                                },
                                1,
                                t0
                            )
                        ),
                        (compiler(xac_resolve_compiler(opts, self_dir)))(rep(xac_eval_rpc(opts, compiler, req))),
                        (if al_truthy(&(xac_starts_with_p(rep, "OK "))) { {
                            let val_s = (&rep[3..rep.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                            let ms = xac_format_ms((sys_time_ns() - t0));
                            if al_truthy(&(opts.get("json"))) {
                                print(
                                    bytes_concat(
                                        vec![
                                            "{\"ok\":true,\"stage\":\"eval-fast\",\"fn\":",
                                            xac_json_str(fn_name),
                                            ",\"result\":",
                                            xac_json_str(val_s),
                                            ",\"ms\":",
                                            ms,
                                            "}"
                                        ]
                                    )
                                );
                            } else {
                                print(val_s);
                            }
                            0
                        } } else { (if al_truthy(&(xac_starts_with_p(rep, "ERR "))) { {
                            let emsg = (&rep[4..rep.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                            if al_truthy(&(opts.get("json"))) {
                                xac_emit_json_err_fn("eval-fast", emsg, fn_name, 1, t0)
                            } else {
                                xac_write_stderr(concat("xa_cli: error: ", emsg, "\n"));
                                1
                            }
                        } } else { xac_err_opts(opts, "eval-fast", concat("unexpected daemon reply: ", rep), 1, t0) }) })
                    )
                }
            )
        }
    }
}

/// Locate a trusted Lean 4 executable in PATH or owner-verified ~/.local/~/.elan directories.
// !caps: (!fs-ro !exec !try)
pub fn xac_probe_lean_exe() -> Val {
    let sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi";
    let ex = sys_exec(vec!["/bin/sh", "-c", sh_cmd], "");
    let out = xac_trim(nth(1, ex));
    if ((out.len() > 0) && al_truthy(&(xac_executable_p(out)))) {
        out
    } else {
        None
    }
}

/// Tail-recursively count occurrences of a single byte value in text using bytes-find-byte.
pub fn xac_count_byte_loop(text: String, b: i64, pos: i64, acc: i64) -> i64 {
    let hit = bytes_find_byte(text, pos, b);
    if (hit < 0) {
        acc
    } else {
        xac_count_byte_loop(text, b, al_wrap((hit + 1)), al_wrap((acc + 1)))
    }
}

/// Tail-recursively count non-overlapping occurrences of a multi-byte substring.
pub fn xac_count_substr_loop(text: String, needle: String, pos: i64, nlen: i64, acc: i64) -> i64 {
    let hit = string_find(text, needle, pos);
    if (hit < 0) {
        acc
    } else {
        xac_count_substr_loop(text, needle, (hit + nlen), nlen, (acc + 1))
    }
}

/// Count occurrences of needle in text, dispatching single-byte needles to the fast byte scanner.
pub fn xac_count_substr(text: Val, needle: Val) -> i64 {
    if (text.is_none() || needle.is_none() || (needle.len() == 0)) {
        0
    } else if (needle.len() == 1) {
        xac_count_byte_loop(text, al_at(needle, 0), 0, 0)
    } else {
        xac_count_substr_loop(text, needle, 0, needle.len(), 0)
    }
}

/// Count lines in a text buffer for verification summary metrics.
pub fn xac_count_lines(text: Val) -> i64 {
    if (text.is_none() || (text.len() == 0)) {
        0
    } else {
        let nls = xac_count_substr(text, "\n");
        if (al_at(text, -1) == 10) {
            nls
        } else {
            (nls + 1)
        }
    }
}

/// Check whether a byte can start a Lean 4 identifier (ASCII letter or underscore).
pub fn xac_lean_ident_start_p(c: i64) -> bool {
    (((c >= 97) && (c <= 122)) || (((c >= 65) && (c <= 90)) || (c == 95)))
}

/// Check whether a byte can continue a Lean 4 identifier (alphanumeric, underscore, or prime).
pub fn xac_lean_ident_char_p(c: i64) -> bool {
    (
        ((c >= 97) && (c <= 122)) ||
        (((c >= 65) && (c <= 90)) || (((c >= 48) && (c <= 57)) || ((c == 95) || (c == 39))))
    )
}

/// Advance past a Lean 4 character literal (including escapes and UTF-8 code points) when scanning Lean source.
pub fn xac_lean_skip_char(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        i
    } else {
        let c = al_at(s, i);
        if ((c == 39) || (c == 10) || (c == 13)) {
            i
        } else if (c == 92) {
            if (al_wrap((i + 1)) >= n) {
                i
            } else {
                let e1 = al_at(s, al_wrap((i + 1)));
                let close_pos = (if (e1 == 120) { al_wrap((i + 4)) } else { (if (e1 == 117) { al_wrap((i + 6)) } else { (if (e1 == 85) { al_wrap((i + 10)) } else { al_wrap((i + 2)) }) }) });
                if ((close_pos < n) && (al_at(s, close_pos) == 39)) {
                    al_wrap((close_pos + 1))
                } else {
                    i
                }
            }
        } else {
            let w = (if (c < 128) { 1 } else { (if ((c >= 192) && (c < 224)) { 2 } else { (if ((c >= 224) && (c < 240)) { 3 } else { (if (c >= 240) { 4 } else { 1 }) }) }) });
            let close_pos = al_wrap((i + w));
            if ((close_pos < n) && (al_at(s, close_pos) == 39)) {
                al_wrap((close_pos + 1))
            } else {
                i
            }
        }
    }
}

/// Identify Lean 4 soundness-bypassing tokens (sorry, admit, sorryAx, axiom, opaque, unsafe, extern, partial, native_decide).
/// Extraction leaves unmodelled results to an explicit AValModel, so no `opaque` constant is ever legitimate output.
pub fn xac_lean_forbidden_tok_p(tok: String) -> bool {
    (
        (tok == "sorry") ||
        (
            (tok == "admit") ||
            (
                (tok == "sorryAx") ||
                (
                    (tok == "axiom") ||
                    (
                        (tok == "opaque") ||
                        (
                            (tok == "unsafe") ||
                            (
                                (tok == "implemented_by") ||
                                ((tok == "extern") || ((tok == "partial") || (tok == "native_decide")))
                            )
                        )
                    )
                )
            )
        )
    )
}

/// Scan Lean 4 output lines for any case-insensitive 'warning:' diagnostic.
pub fn xac_has_lean_warning_loop(text: String, i: i64, n: i64) -> bool {
    if (i >= n) {
        None
    } else {
        let nl = xac_find_nl(text, i, n);
        let line = string_downcase((&text[i..nl] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        let nxt = (if (nl < n) { al_wrap((nl + 1)) } else { n });
        if al_truthy(&(xac_str_contains_p(line, "warning:"))) {
            true
        } else {
            xac_has_lean_warning_loop(text, nxt, n)
        }
    }
}

/// Return true if Lean 4 kernel output contains any warning line.
pub fn xac_has_lean_warning_p(text: Val) -> bool {
    if text.is_none() {
        None
    } else {
        xac_has_lean_warning_loop(text, 0, text.len())
    }
}

/// Skip from '--' through the end of the current line in Lean 4 source.
pub fn xac_lean_skip_line_comment(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else if (al_at(s, i) == 10) {
        al_wrap((i + 1))
    } else {
        xac_lean_skip_line_comment(s, al_wrap((i + 1)), n)
    }
}

/// Skip nested Lean 4 '/- ... -/' block comments while tracking nesting depth.
pub fn xac_lean_skip_block_comment(s: String, i: i64, n: i64, depth: i64) -> i64 {
    if ((i >= n) || (depth <= 0)) {
        i
    } else {
        let c = al_at(s, i);
        if ((c == 47) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 45)) {
            xac_lean_skip_block_comment(s, al_wrap((i + 2)), n, al_wrap((depth + 1)))
        } else if ((c == 45) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 47)) {
            xac_lean_skip_block_comment(s, al_wrap((i + 2)), n, al_wrap((depth - 1)))
        } else {
            xac_lean_skip_block_comment(s, al_wrap((i + 1)), n, depth)
        }
    }
}

/// Skip a double-quoted Lean 4 string literal, respecting backslash escapes.
pub fn xac_lean_skip_str(s: String, i: i64, n: i64) -> i64 {
    if (i >= n) {
        n
    } else {
        let c = al_at(s, i);
        if (c == 34) {
            al_wrap((i + 1))
        } else if (c == 92) {
            xac_lean_skip_str(s, al_wrap((i + 2)), n)
        } else {
            xac_lean_skip_str(s, al_wrap((i + 1)), n)
        }
    }
}

/// Scan inside an interpolated Lean 4 s!"..." string until closing quote or an embedded '{' expression.
pub fn xac_lean_skip_interp_str(s: String, i: i64, n: i64) -> (bool, i64) {
    if (i >= n) {
        cons(None, n)
    } else {
        let c = al_at(s, i);
        if (c == 34) {
            cons(None, al_wrap((i + 1)))
        } else if (c == 92) {
            xac_lean_skip_interp_str(s, al_wrap((i + 2)), n)
        } else if (c == 123) {
            cons(true, al_wrap((i + 1)))
        } else {
            xac_lean_skip_interp_str(s, al_wrap((i + 1)), n)
        }
    }
}

/// Count leading '#' delimiters of a Lean 4 raw string literal r#"..."#.
pub fn xac_lean_count_hashes(s: String, i: i64, n: i64, cnt: i64) -> (i64, i64) {
    if ((i < n) && (al_at(s, i) == 35)) {
        xac_lean_count_hashes(s, al_wrap((i + 1)), n, al_wrap((cnt + 1)))
    } else {
        cons(cnt, i)
    }
}

/// Check whether the exact closing count of '#' characters immediately follows a raw string quote.
pub fn xac_lean_match_hashes_p(s: String, i: i64, n: i64, rem: i64) -> bool {
    if (rem <= 0) {
        true
    } else if (i >= n) {
        None
    } else if (al_at(s, i) == 35) {
        xac_lean_match_hashes_p(s, al_wrap((i + 1)), n, al_wrap((rem - 1)))
    } else {
        None
    }
}

/// Advance past a Lean 4 raw string literal matching its opening '#' count.
pub fn xac_lean_skip_raw_str(s: String, i: i64, n: i64, hashes: i64) -> i64 {
    if (i >= n) {
        n
    } else if ((al_at(s, i) == 34) && al_truthy(&(xac_lean_match_hashes_p(s, al_wrap((i + 1)), n, hashes)))) {
        al_wrap((al_wrap((i + 1)) + hashes))
    } else {
        xac_lean_skip_raw_str(s, al_wrap((i + 1)), n, hashes)
    }
}

/// Scan to the end of a Lean 4 identifier token starting at index i.
pub fn xac_lean_scan_ident_end(s: String, i: i64, n: i64) -> i64 {
    if ((i < n) && al_truthy(&(xac_lean_ident_char_p(al_at(s, i))))) {
        xac_lean_scan_ident_end(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Source reader: the compiler's own pure try-parse-lisp (authoritative; same grammar every mode compiles with), adapted
/// to the (ok-flag . forms-or-message) convention used here.
/// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
pub fn xac_lc_first(msg: Val) -> Val {
    if (stringp(msg) && (msg.len() > 0)) {
        concat(string_downcase((&msg[0..1] /* approximate: byte-string sub, panics off a UTF-8 boundary */)), (&msg[1..msg.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
    } else {
        msg
    }
}

/// Parse Alien source via pure try-parse-lisp, normalizing errors to (nil . msg) without requiring !try.
pub fn xac_parse_lisp(src: String) -> XacResult<Val> {
    let r = try_parse_lisp(src);
    if al_eq(al_at(r, 0), sym("ok")) {
        cons(true, al_at(r, 1))
    } else {
        cons(None, xac_lc_first(al_at(r, 1)))
    }
}

/// Check whether a byte is Alien Lisp whitespace (space, tab, LF, CR).
pub fn xac_is_ws(cc: i64) -> bool {
    ((cc == 32) || ((cc == 9) || ((cc == 10) || (cc == 13))))
}

/// Skip whitespace and `;...\n` comments in raw Alien source bytes.
// local
fn xac_fs_skip_ws(s: String, i: i64, n: i64) -> i64 {
    let p = bytes_skip_ws(s, i);
    if ((p < n) && (al_at(s, p) == 59)) {
        let nl = bytes_find_byte(s, al_wrap((p + 1)), 10);
        if (nl < 0) {
            n
        } else {
            xac_fs_skip_ws(s, al_wrap((nl + 1)), n)
        }
    } else {
        p
    }
}

/// Skip a `"..."` or `|...|` literal body starting after the opening quote `q`, returning index after closing `q` or -1.
// local
fn xac_fs_skip_lit(s: String, i: i64, n: i64, q: i64) -> i64 {
    if (i >= n) {
        -1
    } else {
        let c = al_at(s, i);
        if (c == 92) {
            if (al_wrap((i + 1)) < n) {
                xac_fs_skip_lit(s, al_wrap((i + 2)), n, q)
            } else {
                -1
            }
        } else if (c == q) {
            al_wrap((i + 1))
        } else {
            xac_fs_skip_lit(s, al_wrap((i + 1)), n, q)
        }
    }
}

/// Skip balanced `(...)` bytes starting at `i` with open `depth`, returning index after matching `)` or -1 on syntax/dot edge cases.
// local
fn xac_fs_skip_balanced(s: String, i: i64, n: i64, depth: i64) -> i64 {
    if (i >= n) {
        -1
    } else {
        let c = al_at(s, i);
        if ((c == 32) || (c == 9) || (c == 10) || (c == 13)) {
            xac_fs_skip_balanced(s, bytes_skip_ws(s, i), n, depth)
        } else if (c == 59) {
            let nl = bytes_find_byte(s, al_wrap((i + 1)), 10);
            if (nl < 0) {
                -1
            } else {
                xac_fs_skip_balanced(s, al_wrap((nl + 1)), n, depth)
            }
        } else if (c == 34) {
            let e = xac_fs_skip_lit(s, al_wrap((i + 1)), n, 34);
            if (e < 0) {
                -1
            } else {
                xac_fs_skip_balanced(s, e, n, depth)
            }
        } else if (c == 124) {
            let e = xac_fs_skip_lit(s, al_wrap((i + 1)), n, 124);
            if (e < 0) {
                -1
            } else {
                xac_fs_skip_balanced(s, e, n, depth)
            }
        } else if (c == 40) {
            xac_fs_skip_balanced(s, al_wrap((i + 1)), n, al_wrap((depth + 1)))
        } else if (c == 41) {
            if (depth <= 1) {
                al_wrap((i + 1))
            } else {
                xac_fs_skip_balanced(s, al_wrap((i + 1)), n, al_wrap((depth - 1)))
            }
        } else if ((c == 39) || (c == 96) || (c == 44)) {
            let j = if ((c == 44) && (al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 64)) {
                al_wrap((i + 2))
            } else {
                al_wrap((i + 1))
            };
            let q = xac_fs_skip_ws(s, j, n);
            if ((q >= n) || (al_at(s, q) == 41)) {
                -1
            } else {
                xac_fs_skip_balanced(s, j, n, depth)
            }
        } else if (c == 35) {
            if ((al_wrap((i + 1)) < n) && (al_at(s, al_wrap((i + 1))) == 40)) {
                xac_fs_skip_balanced(s, al_wrap((i + 2)), n, al_wrap((depth + 1)))
            } else {
                let e = bytes_scan_atom(s, i);
                if (e <= i) {
                    -1
                } else {
                    xac_fs_skip_balanced(s, e, n, depth)
                }
            }
        } else {
            let e = bytes_scan_atom(s, i);
            if ((al_wrap((e - i)) == 1) && (c == 46)) {
                -1
            } else {
                xac_fs_skip_balanced(s, e, n, depth)
            }
        }
    }
}

/// Skip one S-expression datum starting at non-whitespace `i`, returning index after datum or -1 on malformed input.
// local
fn xac_fs_skip_datum(s: String, i: i64, n: i64) -> i64 {
    let p = xac_fs_skip_ws(s, i, n);
    if (p >= n) {
        -1
    } else {
        let c = al_at(s, p);
        if (c == 41) {
            -1
        } else if (c == 40) {
            xac_fs_skip_balanced(s, al_wrap((p + 1)), n, 1)
        } else if (c == 34) {
            xac_fs_skip_lit(s, al_wrap((p + 1)), n, 34)
        } else if (c == 124) {
            xac_fs_skip_lit(s, al_wrap((p + 1)), n, 124)
        } else if ((c == 39) || (c == 96)) {
            xac_fs_skip_datum(s, al_wrap((p + 1)), n)
        } else if (c == 44) {
            let nx = if ((al_wrap((p + 1)) < n) && (al_at(s, al_wrap((p + 1))) == 64)) {
                al_wrap((p + 2))
            } else {
                al_wrap((p + 1))
            };
            xac_fs_skip_datum(s, nx, n)
        } else if ((c == 35) && (al_wrap((p + 1)) < n) && (al_at(s, al_wrap((p + 1))) == 40)) {
            xac_fs_skip_balanced(s, al_wrap((p + 2)), n, 1)
        } else {
            let e = bytes_scan_atom(s, p);
            if ((e <= p) || ((al_wrap((e - p)) == 1) && (c == 46))) {
                -1
            } else {
                e
            }
        }
    }
}

/// Parse a single isolated `(import ...)` slice with `xac-parse-lisp` and validate it via `xac-check-import-form`.
// local
fn xac_fs_parse_import(slice: String, cur_mod: Val, seen: XacStrset, imps_rev: XacStrlist) -> Vec<Val> {
    let pr = xac_parse_lisp(slice);
    if (!(al_truthy(&(head(pr))) && pairp(tail(pr)) && tail(tail(pr)).is_none())) {
        vec![sym("fallback"), None, None]
    } else {
        let ir = xac_check_import_form(head(tail(pr)), cur_mod, seen, imps_rev);
        if al_truthy(&(head(ir))) {
            vec![sym("ok"), head(tail(ir)), tail(tail(ir))]
        } else {
            vec![sym("err"), tail(ir), None]
        }
    }
}

/// Scan immediate children of `(module <name> ...)` for `(import ...)` forms without constructing a full AST.
// local
fn xac_fs_mod_body(s: String, i: i64, n: i64, cur_mod: String, seen: XacStrset, imps_rev: XacStrlist) -> Vec<Val> {
    let p = xac_fs_skip_ws(s, i, n);
    if (p >= n) {
        vec![sym("fallback"), 0, None, None]
    } else {
        let c = al_at(s, p);
        if (c == 41) {
            vec![sym("ok"), al_wrap((p + 1)), seen, imps_rev]
        } else if (c == 40) {
            let hp = xac_fs_skip_ws(s, al_wrap((p + 1)), n);
            if (hp >= n) {
                vec![sym("fallback"), 0, None, None]
            } else {
                let hc = al_at(s, hp);
                if (hc == 124) {
                    vec![sym("fallback"), 0, None, None]
                } else if ((hc == 41) || (hc == 40) || (hc == 34) || (hc == 39) || (hc == 96) || (hc == 44) || (hc == 35)) {
                    let end = xac_fs_skip_balanced(s, al_wrap((p + 1)), n, 1);
                    if (end < 0) {
                        vec![sym("fallback"), 0, None, None]
                    } else {
                        xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev)
                    }
                } else {
                    let he = bytes_scan_atom(s, hp);
                    let hlen = al_wrap((he - hp));
                    let hd = if (hlen == 6) {
                        string_downcase((&s[hp..he] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                    } else {
                        ""
                    };
                    if (hd == "module") {
                        vec![sym("fallback"), 0, None, None]
                    } else if (hd == "import") {
                        let end = xac_fs_skip_balanced(s, he, n, 1);
                        if (end < 0) {
                            vec![sym("fallback"), 0, None, None]
                        } else {
                            let ir = xac_fs_parse_import((&s[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */), cur_mod, seen, imps_rev);
                            if al_eq(al_at(ir, 0), sym("ok")) {
                                xac_fs_mod_body(s, end, n, cur_mod, al_at(ir, 1), al_at(ir, 2))
                            } else if al_eq(al_at(ir, 0), sym("err")) {
                                vec![sym("err"), 0, al_at(ir, 1), None]
                            } else {
                                vec![sym("fallback"), 0, None, None]
                            }
                        }
                    } else {
                        let end = xac_fs_skip_balanced(s, he, n, 1);
                        if (end < 0) {
                            vec![sym("fallback"), 0, None, None]
                        } else {
                            xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev)
                        }
                    }
                }
            }
        } else {
            let end = xac_fs_skip_datum(s, p, n);
            if (end < 0) {
                vec![sym("fallback"), 0, None, None]
            } else {
                xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev)
            }
        }
    }
}

/// Scan top-level forms in raw source bytes, extracting inline module names, imports, and single-module flag without full AST allocation.
// local
fn xac_fs_top(s: String, i: i64, n: i64, inlines: XacStrset, seen: XacStrset, imps_rev: XacStrlist, top_cnt: i64, first_mod: bool) -> Vec<Val> {
    let p = xac_fs_skip_ws(s, i, n);
    if (p >= n) {
        vec![sym("ok"), inlines, reverse(imps_rev), (if (top_cnt == 1) { first_mod } else { None })]
    } else {
        let c = al_at(s, p);
        if (c == 41) {
            vec![sym("fallback"), None, None, None]
        } else if (c == 40) {
            let hp = xac_fs_skip_ws(s, al_wrap((p + 1)), n);
            if (hp >= n) {
                vec![sym("fallback"), None, None, None]
            } else {
                let hc = al_at(s, hp);
                if (hc == 124) {
                    vec![sym("fallback"), None, None, None]
                } else if ((hc == 41) || (hc == 40) || (hc == 34) || (hc == 39) || (hc == 96) || (hc == 44) || (hc == 35)) {
                    let end = xac_fs_skip_balanced(s, al_wrap((p + 1)), n, 1);
                    if (end < 0) {
                        vec![sym("fallback"), None, None, None]
                    } else {
                        xac_fs_top(s, end, n, inlines, seen, imps_rev, al_wrap((top_cnt + 1)), first_mod)
                    }
                } else {
                    let he = bytes_scan_atom(s, hp);
                    let hlen = al_wrap((he - hp));
                    let hd = if (hlen == 6) {
                        string_downcase((&s[hp..he] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                    } else {
                        ""
                    };
                    if (hd == "import") {
                        let end = xac_fs_skip_balanced(s, he, n, 1);
                        if (end < 0) {
                            vec![sym("fallback"), None, None, None]
                        } else {
                            let ir = xac_fs_parse_import((&s[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */), None, seen, imps_rev);
                            if al_eq(al_at(ir, 0), sym("ok")) {
                                xac_fs_top(s, end, n, inlines, al_at(ir, 1), al_at(ir, 2), al_wrap((top_cnt + 1)), first_mod)
                            } else if al_eq(al_at(ir, 0), sym("err")) {
                                vec![sym("err"), al_at(ir, 1), None, None]
                            } else {
                                vec![sym("fallback"), None, None, None]
                            }
                        }
                    } else if (hd == "module") {
                        let np = xac_fs_skip_ws(s, he, n);
                        let nc = (if (np < n) { al_at(s, np) } else { 0 });
                        if ((np >= n) ||
                            al_truthy(&(xac_is_delim(nc))) ||
                            (nc == 34) ||
                            (nc == 124) ||
                            (nc == 39) ||
                            (nc == 96) ||
                            (nc == 44)) {
                            vec![sym("fallback"), None, None, None]
                        } else {
                            let ne = bytes_scan_atom(s, np);
                            let npr = xac_parse_lisp((&s[np..ne] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                            let msym = if (al_truthy(&(head(npr))) &&
                                    pairp(tail(npr)) &&
                                    tail(tail(npr)).is_none() &&
                                    symbolp(head(tail(npr))) &&
                                    (!head(tail(npr)).is_none())) {
                                head(tail(npr))
                            } else {
                                None
                            };
                            if msym.is_none() {
                                vec![sym("fallback"), None, None, None]
                            } else {
                                let mnm = msym.to_string();
                                let mb = xac_fs_mod_body(s, ne, n, mnm, seen, imps_rev);
                                if al_eq(al_at(mb, 0), sym("ok")) {
                                    xac_fs_top(s, al_at(mb, 1), n, map_put(inlines, mnm, true), al_at(mb, 2), al_at(mb, 3), al_wrap((top_cnt + 1)), (if al_truthy(&(first_mod)) { first_mod } else { (top_cnt == 0) }))
                                } else if al_eq(al_at(mb, 0), sym("err")) {
                                    vec![sym("err"), al_at(mb, 2), None, None]
                                } else {
                                    vec![sym("fallback"), None, None, None]
                                }
                            }
                        }
                    } else {
                        let end = xac_fs_skip_balanced(s, he, n, 1);
                        if (end < 0) {
                            vec![sym("fallback"), None, None, None]
                        } else {
                            xac_fs_top(s, end, n, inlines, seen, imps_rev, al_wrap((top_cnt + 1)), first_mod)
                        }
                    }
                }
            }
        } else {
            let end = xac_fs_skip_datum(s, p, n);
            if (end < 0) {
                vec![sym("fallback"), None, None, None]
            } else {
                xac_fs_top(s, end, n, inlines, seen, imps_rev, al_wrap((top_cnt + 1)), first_mod)
            }
        }
    }
}

/// Zero-AST fast import/module header scanner returning `#('ok inlines imps single-p)`, `#('err msg ...)`, or `#('fallback ...)`.
pub fn xac_fast_scan_imports(txt: String) -> Vec<Val> {
    let n = txt.len();
    let start = xac_skip_shebang(txt, n);
    xac_fs_top(txt, start, n, HashMap::new(), HashMap::new(), None, 0, None)
}

/// Check whether a byte terminates an Alien Lisp symbol token (whitespace, parens, comment, quote, comma, backquote).
pub fn xac_is_delim(cc: i64) -> bool {
    al_or(
        xac_is_ws(cc),
        || (
            (cc == 40) ||
            ((cc == 41) || ((cc == 59) || ((cc == 34) || ((cc == 39) || ((cc == 44) || (cc == 96))))))
        )
    )
}

/// Skip an Alien ';' line comment up to the next LF byte or end of buffer.
pub fn xac_skip_comment(s: String, idx: i64, n: i64) -> i64 {
    let nl = bytes_find_byte(s, idx, 10);
    if (nl < 0) {
        n
    } else {
        nl
    }
}

/// Skip an Alien double-quoted string literal, honoring backslash escapes.
pub fn xac_skip_str_bytes(s: String, idx: i64, n: i64) -> i64 {
    if (idx >= n) {
        n
    } else {
        let cc = al_at(s, idx);
        if (cc == 34) {
            al_wrap((idx + 1))
        } else if ((cc == 92) && (al_wrap((idx + 1)) < n)) {
            xac_skip_str_bytes(s, al_wrap((idx + 2)), n)
        } else {
            xac_skip_str_bytes(s, al_wrap((idx + 1)), n)
        }
    }
}

/// Forward the opt-in wasm32 flags onto a reversed compiler argv; the preset goes first so an explicit
/// --wasm-min-pages after it still overrides its page floor.
pub fn xac_push_wasm_flags(opts: XacOpts, rev: XacStrlist) -> XacStrlist {
    let r0 = xac_push_opt_flag(rev, "--wasm-embedded", opts.get("wasm-embedded"));
    let r1 = xac_push_opt_flag(r0, "--wasm-no-eh", opts.get("wasm-no-eh"));
    let r2 = xac_push_opt_flag(r1, "--wasm-no-simd", opts.get("wasm-no-simd"));
    let r3 = xac_push_opt_flag(r2, "--wasm-no-tail-call", opts.get("wasm-no-tail-call"));
    let r4 = xac_push_opt_flag(r3, "--wasm-compact", opts.get("wasm-compact"));
    let r5 = xac_push_opt_flag(r4, "--wasm-strip", opts.get("wasm-strip"));
    let r6 = xac_push_opt_flag(r5, "--wasm-import-memory", opts.get("wasm-import-memory"));
    let r7 = xac_push_opt_kv(r6, "--wasm-min-pages", opts.get("wasm-min-pages"));
    let r8 = xac_push_opt_kv(r7, "--wasm-max-pages", opts.get("wasm-max-pages"));
    xac_push_opt_kv(r8, "--wasm-stack-size", opts.get("wasm-stack-size"))
}

