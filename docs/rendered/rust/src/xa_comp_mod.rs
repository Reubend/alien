// [Alien pure view (rust) | 160 fns, 0 structs | 5 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// List of strings used across compiler-driver symbol, export, and path tables.
pub type XaCompStrList = Vec<String>;

/// Pair of strings used for compiler-driver name/label mappings.
pub type XaCompStrPair = (String, String);

/// Map from string labels or symbols to 64-bit offsets or indices.
pub type XaCompU64Map = HashMap<String, i64>;

/// Generic association list mapping keys of type `k` to values of type `v`.
pub type XaCompAlist<K, V> = Vec<(K, V)>;

/// String-keyed association list alias for compiler-driver tables.
pub type XaCompStrAlist<V> = Vec<(String, V)>;

/// Fixnum-keyed association list alias for compiler-driver tables.
pub type XaCompFxAlist<V> = Vec<(i64, V)>;

/// Checked unary predicate function type used by compiler-driver filters.
pub type XaCompPred<A> = Box<dyn Fn(A) -> bool>;

/// Escape a string for embedding in a JSON literal (delegating to `xa-std-jx-loop`).
pub fn xa_json_esc_str(s: Val) -> Val {
    xa_std_jx_loop(s, 0, s.len(), None)
}

/// Generate synthetic `__xa_tr_pN` parameter names so `--trace` instrumentation never collides with user parameter names.
pub fn xa_trace_fresh_params(params: Val, idx: Val, acc: Val) -> Val {
    if params.is_none() {
        reverse(acc)
    } else {
        xa_trace_fresh_params(tail(params), (idx + 1), cons(string_to_symbol(concat("__xa_tr_p", idx.to_string())), acc))
    }
}

/// Run AIR's return-arity fixed-point analysis across the module so `--trace` wrappers preserve multi-value returns.
pub fn xa_trace_retcounts(mod_: Val) -> Val {
    let funs = xa_cmod_xcmfuns(mod_);
    let declarations = xa_nth_safe(5, xa_cmod_cflags(mod_));
    let defs = xa_contract_retcnt_defs(
        (if funs.is_none() { None } else { map_keys(funs) }),
        funs,
        declarations,
        None
    );
    let seed = xa_air_l_fnsigs_to_retmap_defs(defs, HashMap::new());
    xa_air_l_retcnt_fp_loop(defs, seed, al_wrap((xa_list_len(defs) + 2)))
}

/// Test whether a compiler runtime flag consumes the following argv element as its value.
pub fn xa_cli_val_flag_p(a: Val) -> Val {
    xa_str_in(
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
}

/// Scan an argv tail (excluding `argv[0]`) before `--` for `--no-typecheck`, skipping values of value-taking flags.
pub fn xa_cli_no_typecheck_loop(argv: Val) -> Val {
    if pairp(argv).is_none() {
        None
    } else {
        let a = head(argv);
        if (a == "--") {
            None
        } else if (a == "--no-typecheck") {
            true
        } else if al_truthy(&(xa_cli_val_flag_p(a))) {
            let rest = tail(argv);
            if pairp(rest) {
                xa_cli_no_typecheck_loop(tail(rest))
            } else {
                None
            }
        } else {
            xa_cli_no_typecheck_loop(tail(argv))
        }
    }
}

/// Check the live compiler process argv (skipping `argv[0]`) for `--no-typecheck` directly (safe inside sandbox compile mode 1).
// !caps: !io
pub fn xa_cli_no_typecheck_direct_p() -> Val {
    let av = sys_argv();
    if pairp(av) {
        xa_cli_no_typecheck_loop(tail(av))
    } else {
        None
    }
}

/// Check the compiler process argv (skipping `argv[0]`) for `--no-typecheck`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
// !caps: (!io !try)
pub fn xa_cli_no_typecheck_p() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(r[0], sym("ok")) && pairp(r[1])) {
        xa_cli_no_typecheck_loop(tail(r[1]))
    } else {
        None
    }
}

/// Scan an argv tail (excluding `argv[0]`) before `--` for `--strict-types`, skipping values of value-taking flags.
pub fn xa_cli_strict_types_loop(argv: Val) -> Val {
    if pairp(argv).is_none() {
        None
    } else {
        let a = head(argv);
        if (a == "--") {
            None
        } else if (a == "--strict-types") {
            true
        } else if al_truthy(&(xa_cli_val_flag_p(a))) {
            let rest = tail(argv);
            if pairp(rest) {
                xa_cli_strict_types_loop(tail(rest))
            } else {
                None
            }
        } else {
            xa_cli_strict_types_loop(tail(argv))
        }
    }
}

/// Check the live compiler process argv (skipping `argv[0]`) for `--strict-types` directly (safe inside sandbox compile mode 1).
// !caps: !io
pub fn xa_cli_strict_types_direct_p() -> Val {
    let av = sys_argv();
    if pairp(av) {
        xa_cli_strict_types_loop(tail(av))
    } else {
        None
    }
}

/// Check the compiler process argv (skipping `argv[0]`) for `--strict-types`, falling back to `nil` under Stage-0 VM where `sys-argv` is absent.
// !caps: (!io !try)
pub fn xa_cli_strict_types_p() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(r[0], sym("ok")) && pairp(r[1])) {
        xa_cli_strict_types_loop(tail(r[1]))
    } else {
        None
    }
}

/// Return `cflags` with slot 6 (`no-tc`) and slot 8 (`strict-tc`) set, preserving slots 0..5, slot 7 (`pend`), slot 9 (`mt-opts`), slot 10 (`acr-preempt`), and slot 11.
pub fn xa_cflags_with_tc(cflags: Val, no_tc: Val, strict_tc: Val) -> Val {
    let pend = xa_nth_safe(7, cflags);
    let mt = xa_nth_safe(9, cflags);
    let acr = xa_nth_safe(10, cflags);
    if (no_tc.is_none() && strict_tc.is_none()) {
        cflags
    } else {
        xa_cflags_keep11(xa_cflags_tc_core(cflags, no_tc, strict_tc, pend, mt, acr), cflags)
    }
}

/// Slots 0..10 of `cflags` with `no-tc`/`strict-tc` applied (xa-cflags-with-tc re-attaches slot 11 afterwards).
pub fn xa_cflags_tc_core(cflags: Val, no_tc: Val, strict_tc: Val, pend: Val, mt: Val, acr: Val) -> Val {
    if (!acr.is_none()) {
        vec![
            xa_nth_safe(0, cflags),
            xa_nth_safe(1, cflags),
            xa_nth_safe(2, cflags),
            xa_nth_safe(3, cflags),
            xa_nth_safe(4, cflags),
            xa_nth_safe(5, cflags),
            (!no_tc.is_none()),
            pend,
            (!strict_tc.is_none()),
            mt,
            acr
        ]
    } else if (!mt.is_none()) {
        vec![
            xa_nth_safe(0, cflags),
            xa_nth_safe(1, cflags),
            xa_nth_safe(2, cflags),
            xa_nth_safe(3, cflags),
            xa_nth_safe(4, cflags),
            xa_nth_safe(5, cflags),
            (!no_tc.is_none()),
            pend,
            (!strict_tc.is_none()),
            mt
        ]
    } else if strict_tc.is_none() {
        if pend.is_none() {
            vec![
                xa_nth_safe(0, cflags),
                xa_nth_safe(1, cflags),
                xa_nth_safe(2, cflags),
                xa_nth_safe(3, cflags),
                xa_nth_safe(4, cflags),
                xa_nth_safe(5, cflags),
                true
            ]
        } else {
            vec![
                xa_nth_safe(0, cflags),
                xa_nth_safe(1, cflags),
                xa_nth_safe(2, cflags),
                xa_nth_safe(3, cflags),
                xa_nth_safe(4, cflags),
                xa_nth_safe(5, cflags),
                true,
                pend
            ]
        }
    } else {
        vec![
            xa_nth_safe(0, cflags),
            xa_nth_safe(1, cflags),
            xa_nth_safe(2, cflags),
            xa_nth_safe(3, cflags),
            xa_nth_safe(4, cflags),
            xa_nth_safe(5, cflags),
            (!no_tc.is_none()),
            pend,
            true
        ]
    }
}

/// Re-attach slot 10 (`acr-preempt`) and slot 11 (`fp-contract=fast`) from `cf` onto `ncf`, keeping defaults byte-identical.
pub fn xa_cflags_keep11(ncf: Val, cf: Val) -> Val {
    let a10 = xa_nth_safe(10, cf);
    let ncf1 = if ((!a10.is_none()) && (xa_nth_safe(10, ncf)).is_none()) {
        vec![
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
    } else {
        ncf
    };
    let k = xa_nth_safe(11, cf);
    if k.is_none() {
        ncf1
    } else {
        xa_xao_cflags_put11(ncf1, 0, k, None)
    }
}

/// Report whether static type checking is disabled on `mod` (`cflags` slot 6 = `no-tc`).
pub fn xa_cmod_no_typecheck_p(mod_: Val) -> Val {
    (!((xa_nth_safe(6, xa_cmod_cflags(mod_))).is_none()))
}

/// Report whether strict static type checking is enabled on `mod` (`cflags` slot 8 = `strict-tc`, unless `no-tc` is set).
pub fn xa_cmod_strict_types_p(mod_: Val) -> Val {
    let cf = xa_cmod_cflags(mod_);
    ((xa_nth_safe(6, cf)).is_none() && (!((xa_nth_safe(8, cf)).is_none())))
}

/// Construct a frozen multi-target/object-mode options record stored in `cflags` slot 9.
pub fn xa_mt_opts_mk(tgt_desc: Val, out_obj_p: Val, lib_mode_p: Val, lib_prefix: Val, minos: Val, sdk_ver: Val) -> Val {
    vec![tgt_desc, out_obj_p, lib_mode_p, lib_prefix, minos, sdk_ver]
}

/// Return the optional multi-target options record from `mod` (`cflags` slot 9), or nil for stock static ELF64.
pub fn xa_cmod_mt_opts(mod_: Val) -> Val {
    xa_nth_safe(9, xa_cmod_cflags(mod_))
}

/// Return the active target descriptor for `mod` (defaulting to x86-64-linux when unset).
pub fn xa_cmod_target_desc(mod_: Val) -> Val {
    let mo = xa_cmod_mt_opts(mod_);
    if (pairp(mo) && (!((nth(0, mo)).is_none()))) {
        nth(0, mo)
    } else {
        xa_tgt_lookup("x86-64-linux")
    }
}

/// Return non-nil when `mod` is compiling to a relocatable object file (--out-obj).
pub fn xa_cmod_out_obj_p(mod_: Val) -> Val {
    let mo = xa_cmod_mt_opts(mod_);
    (pairp(mo) && (!((nth(1, mo)).is_none())))
}

/// Return non-nil when `mod` is compiling in C-callable library mode (--lib).
pub fn xa_cmod_lib_mode_p(mod_: Val) -> Val {
    let mo = xa_cmod_mt_opts(mod_);
    (pairp(mo) && (!((nth(2, mo)).is_none())))
}

/// Return the --lib-prefix identifier string for `mod` (default "").
pub fn xa_cmod_lib_prefix(mod_: Val) -> Val {
    let mo = xa_cmod_mt_opts(mod_);
    if (pairp(mo) && stringp(nth(3, mo))) {
        nth(3, mo)
    } else {
        ""
    }
}

/// Return `mt-opts` with slot 7 (`strict-c-abi`) set when `strict-p` is non-nil, preserving slots 0..6; else `mo` unchanged.
pub fn xa_mt_opts_with_strict_c_abi(mo: Val, strict_p: Val) -> Val {
    if strict_p.is_none() {
        mo
    } else {
        vec![
            (if pairp(mo) { xa_nth_safe(0, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(1, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(2, mo) } else { None }),
            (if pairp(mo) { xa_nth_safe(3, mo) } else { "" }),
            (if pairp(mo) { xa_nth_safe(4, mo) } else { 0 }),
            (if pairp(mo) { xa_nth_safe(5, mo) } else { 0 }),
            (if pairp(mo) { xa_nth_safe(6, mo) } else { None }),
            true
        ]
    }
}

/// Construct `mt-opts` with optional AArch64 LSE/dotprod overrides and CLI `--strict-c-abi` flag attached.
// !caps: (!io !try)
pub fn xa_mt_opts_mk_cli(tgt_desc: Val, out_obj_p: Val, lib_mode_p: Val, lib_prefix: Val, minos: Val, sdk_ver: Val, lse_mode: Val) -> Val {
    xa_be_a64_mt_opts_with_dotprod(
        xa_mt_opts_with_strict_c_abi(xa_be_a64_mt_opts_with_lse(
            xa_mt_opts_mk(tgt_desc, out_obj_p, lib_mode_p, lib_prefix, minos, sdk_ver),
            lse_mode
        ), xa_ffi_cli_strict_c_abi_p()),
        xa_be_a64_cli_dotprod_p()
    )
}

/// Return non-nil when `--strict-c-abi` is active on `mod` (`mt-opts` slot 7).
pub fn xa_cmod_strict_c_abi_p(mod_: Val) -> Val {
    let mo = xa_cmod_mt_opts(mod_);
    (pairp(mo) && (!((xa_nth_safe(7, mo)).is_none())))
}

/// Return `cflags` with slot 9 (`mt-opts`) attached while preserving slots 0..8, slot 10 (`acr-preempt`) and slot 11.
pub fn xa_cflags_with_mt(cflags: Val, mt_opts: Val) -> Val {
    if mt_opts.is_none() {
        cflags
    } else {
        let acr = xa_nth_safe(10, cflags);
        xa_cflags_keep11(if (!acr.is_none()) {
            vec![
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
        } else {
            vec![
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
        }, cflags)
    }
}

/// Report whether ACR preemption is active on `mod` (`cflags` slot 10).
pub fn xa_cmod_acr_preempt_p(mod_: Val) -> Val {
    (!((xa_nth_safe(10, xa_cmod_cflags(mod_))).is_none()))
}

/// Return `mod` with `cflags` slot 10 (`acr-preempt`) set while preserving slots 0..9 and slot 11.
pub fn xa_cmod_with_acr_preempt(mod_: Val) -> Val {
    let cf = xa_cmod_cflags(mod_);
    xa_cmod_set_cflags(
        mod_,
        xa_cflags_keep11(vec![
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
            true
        ], cf)
    )
}

/// Compute and cache per-function return-value counts in `cflags` once when `--trace` is active.
pub fn xa_trace_cache_retcounts(mod_: Val) -> Val {
    if xa_cmod_trace_fn(mod_).is_none() {
        mod_
    } else {
        let cf = xa_cmod_cflags(mod_);
        xa_cmod_set_cflags(
            mod_,
            xa_cflags_keep11(xa_cflags_with_tc(vec![
                nth(0, cf),
                nth(1, cf),
                nth(2, cf),
                nth(3, cf),
                xa_trace_retcounts(mod_),
                xa_nth_safe(5, cf),
                None,
                xa_nth_safe(7, cf)
            ], xa_nth_safe(6, cf), xa_nth_safe(8, cf)), cf)
        )
    }
}

/// Query the number of return value lanes a traced function can produce (1 for scalar, or inferred MV capacity).
pub fn xa_trace_retcnt(name: Val, params: Val, body: Val, mod_: Val) -> Val {
    if (xa_cmod_declared_retcnt(name, mod_) == 1) {
        1
    } else {
        let cached = xa_nth_safe(4, xa_cmod_cflags(mod_));
        let counts = (if cached.is_none() { xa_trace_retcounts(mod_) } else { cached });
        xa_air_l_retcnt_capacity(xa_air_l_infer_fn_retcnt(body, xa_be_leaf_sp_ty_list(params, None), counts))
    }
}

/// Generate synthetic `__xa_tr_rN` local variable names to capture all return lanes of a traced function.
pub fn xa_trace_result_names(n: Val, idx: Val, acc: Val) -> Val {
    if (idx >= n) {
        reverse(acc)
    } else {
        xa_trace_result_names(n, al_wrap((idx + 1)), cons(string_to_symbol(concat("__xa_tr_r", idx.to_string())), acc))
    }
}

/// Rewrite a function body into a `--trace` wrapper that times execution and logs JSON `TRACE {...}` to stderr while preserving MV returns.
pub fn xa_wrap_trace_body(fname: Val, params: Val, tparams: Val, body: Val, retcnt: Val) -> Val {
    let pbnds = xa_air_l_ap_binds(params, tparams, None);
    let body_expr = (if pbnds.is_none() { (if body.is_none() { None } else { (if tail(body).is_none() { head(body) } else { cons(sym("let"), cons(None, body)) }) }) } else { (if body.is_none() { vec![sym("let"), pbnds, None] } else { cons(sym("let"), cons(pbnds, body)) }) });
    let efn = xa_json_esc_str(fname);
    let results = xa_trace_result_names(retcnt, 0, None);
    let primary = head(results);
    let emit = vec![
        sym("print-err"),
        vec![
            sym("cat"),
            concat("TRACE {\"fn\":\"", concat(efn, "\",\"args\":")),
            vec![
                sym("cat"),
                sym("__xa_tr_args"),
                vec![
                    sym("cat"),
                    ",\"ret\":",
                    vec![
                        sym("cat"),
                        vec![sym("xa-std-json-str"), vec![sym("format-sexp"), primary]],
                        vec![
                            sym("cat"),
                            ",\"ns\":",
                            vec![sym("cat"), vec![sym("str"), vec![sym("-"), vec![sym("sys-time-ns")], sym("__xa_tr_t0")]], "}"]
                        ]
                    ]
                ]
            ]
        ]
    ];
    let result_expr = if (retcnt == 1) {
        vec![sym("let"), vec![vec![primary, body_expr]], emit, primary]
    } else {
        vec![sym("mv-let"), results, body_expr, emit, cons(sym("values"), results)]
    };
    vec![
        vec![
            sym("let"),
            vec![
                vec![
                    sym("__xa_tr_args"),
                    vec![sym("xa-std-json-str"), vec![sym("format-sexp"), cons(sym("list"), tparams)]]
                ]
            ],
            vec![sym("let"), vec![vec![sym("__xa_tr_t0"), vec![sym("sys-time-ns")]]], result_expr]
        ]
    ]
}

/// Wrap a function's parameters and body with `--trace` logging if its name matches the active trace filter.
pub fn xa_maybe_trace_fn(fname: Val, params: Val, body: Val, mod_: Val) -> Val {
    if al_truthy(&(xa_trace_matches_p(xa_cmod_trace_fn(mod_), fname))) {
        let tparams = xa_trace_fresh_params(params, 0, None);
        let retcnt = xa_trace_retcnt(fname, params, body, mod_);
        cons(tparams, xa_wrap_trace_body(fname, params, tparams, body, retcnt))
    } else {
        cons(params, body)
    }
}

/// Build a module-scoped or XAO-prefixed internal symbol label for literals, strings, symbols, or quotes.
pub fn xa_obj_sym(pfx: Val, id: Val, mod_: Val) -> Val {
    let op = xa_cmod_xcmobjpfx(mod_);
    if (op.len() == 0) {
        concat(pfx, id.to_string())
    } else {
        xa_cat3(op, pfx, id.to_string())
    }
}

/// Check whether a function name is module-private (`defun-local`/`def-`) in the current compilation unit.
pub fn xa_is_local_fn_p(fname: Val, mod_: Val) -> Val {
    let hit = xa_sb_get(fname, xa_cmod_xcmlocals(mod_));
    if hit.is_none() {
        None
    } else {
        tail(hit)
    }
}

/// Resolve the assembly/link label for a function entry point in standalone or XAO object-module mode.
pub fn xa_fn_lbl_of(fid: Val, fname: Val, mod_: Val) -> Val {
    let op = xa_cmod_xcmobjpfx(mod_);
    if (op.len() == 0) {
        concat("xfn_", fid.to_string())
    } else if al_truthy(&(xa_is_local_fn_p(fname, mod_))) {
        xa_cat3(op, "xfn:", fname)
    } else {
        concat("xfn:", fname)
    }
}

/// Resolve the static closure-object label for a top-level function in standalone or XAO object-module mode.
pub fn xa_clo_lbl_of(fid: Val, fname: Val, mod_: Val) -> Val {
    let op = xa_cmod_xcmobjpfx(mod_);
    if (op.len() == 0) {
        concat("xclo_", fid.to_string())
    } else if al_truthy(&(xa_is_local_fn_p(fname, mod_))) {
        xa_cat3(op, "xclo:", fname)
    } else {
        concat("xclo:", fname)
    }
}

/// Reserve one stack spill slot in the function context and advance the high-water max-slot watermark.
pub fn xa_ctx_alloc_slot(ctx: Val) -> Val {
    let s = xa_fnctx_xfcslot(ctx);
    let ns = (s + 1);
    let mx = xa_max2(xa_fnctx_xfcmaxslot(ctx), ns);
    let nctx = xa_fnctx_upd(ctx, _slot, ns, _maxslot, mx);
    cons(s, nctx)
}

/// Reserve a contiguous run of stack spill slots in the function context and update the max-slot watermark.
pub fn xa_ctx_alloc_slots(cnt: Val, ctx: Val) -> Val {
    let s = xa_fnctx_xfcslot(ctx);
    let ns = (s + cnt);
    let mx = xa_max2(xa_fnctx_xfcmaxslot(ctx), ns);
    let nctx = xa_fnctx_upd(ctx, _slot, ns, _maxslot, mx);
    cons(s, nctx)
}

/// Rewind the active stack-slot cursor after a scoped subexpression while preserving the max-slot watermark.
pub fn xa_ctx_restore_slot(saved: Val, ctx: Val) -> Val {
    xa_fnctx_upd(ctx, _slot, saved)
}

/// Materialize an integer literal into a target register, using a tagged fixnum immediate or an interned bignum load.
pub fn xa_cg_int_into(n: Val, reg: Val, mod_: Val) -> Val {
    if al_truthy(&(xa_fixnum_fits(n))) {
        xa_cg_int_fix_into(n, reg, mod_)
    } else {
        let pair = xa_cmod_intern_big(n.to_string(), mod_);
        let bid = head(pair);
        let mod2 = tail(pair);
        let lbl = xa_obj_sym("xbig_", bid, mod2);
        xa_emit(mod2, mov_rrip(reg, lbl))
    }
}

/// Load a small integer literal as a shifted tagged fixnum (n * 8) directly into a register.
pub fn xa_cg_int_fix_into(n: Val, reg: Val, mod_: Val) -> Val {
    let n8 = (n * 8);
    xa_emit(mod_, mov_ri(reg, n8))
}

/// Materialize an integer literal into the primary result register rax.
pub fn xa_cg_int(n: Val, mod_: Val) -> Val {
    xa_cg_int_into(n, 0, mod_)
}

/// Materialize a string literal into a register, loading the static empty-string singleton or an interned tagged string pointer.
pub fn xa_cg_str_into(s: Val, reg: Val, mod_: Val) -> Val {
    if (s.len() == 0) {
        xa_emit(mod_, mov_rrip(reg, "rt_val_empty_str"))
    } else {
        let pair = xa_cmod_intern_str(s, mod_);
        let sid = head(pair);
        let mod2 = tail(pair);
        let lbl = xa_obj_sym("xstr_", sid, mod2);
        let mod3 = xa_emit(mod2, lea_rip(reg, lbl));
        xa_emit(mod3, add_ri(reg, 2))
    }
}

/// Materialize a string literal into rax.
pub fn xa_cg_str(s: Val, mod_: Val) -> Val {
    xa_cg_str_into(s, 0, mod_)
}

/// Materialize a case-folded symbol literal into a register from the interned symbol table or rt_val_t.
pub fn xa_cg_sym_lit_into(sname: Val, reg: Val, mod_: Val) -> Val {
    let low = string_downcase(sname);
    if (low == "t") {
        xa_emit(mod_, mov_rrip(reg, "rt_val_t"))
    } else {
        let pair = xa_cmod_intern_sym(low, mod_);
        let sid = head(pair);
        let mod2 = tail(pair);
        let lbl = xa_obj_sym("xsym_", sid, mod2);
        xa_emit(mod2, mov_rrip(reg, lbl))
    }
}

/// Materialize a symbol literal into rax.
pub fn xa_cg_sym_lit(sname: Val, mod_: Val) -> Val {
    xa_cg_sym_lit_into(sname, 0, mod_)
}

/// True when every symbol name in `symord` fits a 1-byte length prefix (`<= 255` bytes) for O(1)-length startup interning.
// local
fn xa_init_syms_len_ok_p(symord: Val) -> bool {
    if symord.is_none() {
        true
    } else if (tail(head(symord)).len() <= 255) {
        xa_init_syms_len_ok_p(tail(symord))
    } else {
        None
    }
}

/// True when `symord` uses the compact length-prefixed startup intern loop (`>= 4` symbols, all `<= 255` bytes).
// local
fn xa_init_syms_loop_p(symord: Val) -> bool {
    let n = xa_list_len(symord);
    if (n >= 4) {
        (if (al_wrap((n * 8)) <= 2147483640) { xa_init_syms_len_ok_p(symord) } else { None })
    } else {
        None
    }
}

/// Emit unrolled startup code interning every module symbol literal directly onto a reverse IR accumulator.
// local
fn xa_init_syms_unrolled(symord: Val, objpfx: Val, buf: Val) -> Val {
    if symord.is_none() {
        buf
    } else {
        let ent = head(symord);
        let sid = head(ent);
        let nm = tail(ent);
        let idstr = sid.to_string();
        let slbl = (if (objpfx.len() == 0) { concat("xsym_", idstr) } else { xa_cat3(objpfx, "xsym_", idstr) });
        let nlbl = (if (objpfx.len() == 0) { concat("xsymn_", idstr) } else { xa_cat3(objpfx, "xsymn_", idstr) });
        let b1 = xa_asm(buf, lea_rip(7, nlbl), mov_ri(6, nm.len()), call("rt_intern_buf"), mov_ripr(slbl, 0));
        xa_init_syms_unrolled(tail(symord), objpfx, b1)
    }
}

/// Emit startup code interning every module symbol literal onto `buf`: uses one compact GC-safe O(1)-length loop
/// over contiguous `xsym_*` slots and 1-byte length-prefixed packed `xsymn_*` C-strings when `xa-init-syms-loop-p`
/// holds (zero strlen loop; `rbx` = slot offset and `r14` = byte offset << 3 stay valid fixnums across `rt_intern_buf`).
pub fn xa_init_syms_buf(symord: Val, objpfx: Val, buf: Val) -> Val {
    if al_truthy(&(xa_init_syms_loop_p(symord))) {
        let n = xa_list_len(symord);
        let id0 = head(head(symord)).to_string();
        let slbl0 = (if (objpfx.len() == 0) { concat("xsym_", id0) } else { xa_cat3(objpfx, "xsym_", id0) });
        let nlbl0 = (if (objpfx.len() == 0) { concat("xsymn_", id0) } else { xa_cat3(objpfx, "xsymn_", id0) });
        let l_lp = concat(".Lsi_lp_", objpfx);
        let l_dn = concat(".Lsi_dn_", objpfx);
        xa_asm(
            buf,
            mov_ri(3, 0),
            mov_ri(14, 0),
            label(l_lp),
            cmp_ri(3, al_wrap((n * 8))),
            jcc("ae", l_dn),
            lea_rip(7, nlbl0),
            mov_rr(10, 14),
            shr_ri(10, 3),
            add_rr(7, 10),
            movzx_rm8(6, 7, -1),
            lea_rm(11, 6, 2),
            shl_ri(11, 3),
            add_rr(14, 11),
            call("rt_intern_buf"),
            lea_rip(11, slbl0),
            add_rr(11, 3),
            mov_mr(11, 0, 0),
            add_ri(3, 8),
            jmp(l_lp),
            label(l_dn),
            mov_ri(3, 7),
            mov_ri(14, 7)
        )
    } else {
        xa_init_syms_unrolled(symord, objpfx, buf)
    }
}

/// Emit startup code parsing every module bignum literal directly onto a reverse IR accumulator without copying `mod`.
pub fn xa_init_bigs_buf(bigord: Val, objpfx: Val, buf: Val) -> Val {
    if bigord.is_none() {
        buf
    } else {
        let ent = head(bigord);
        let bid = head(ent);
        let dec = tail(ent);
        let idstr = bid.to_string();
        let blbl = (if (objpfx.len() == 0) { concat("xbig_", idstr) } else { xa_cat3(objpfx, "xbig_", idstr) });
        let nlbl = (if (objpfx.len() == 0) { concat("xbign_", idstr) } else { xa_cat3(objpfx, "xbign_", idstr) });
        let b1 = xa_asm(buf, lea_rip(7, nlbl), mov_ri(6, dec.len()), call("rt_cstr_to_num"), mov_ripr(blbl, 0));
        xa_init_bigs_buf(tail(bigord), objpfx, b1)
    }
}

/// Format a quote/literal data label from prefix, numeric id, and optional XAO object prefix.
pub fn xa_init_qenv_lbl(pfx: Val, id: Val, objpfx: Val) -> Val {
    if (objpfx.len() == 0) {
        concat(pfx, id.to_string())
    } else {
        xa_cat3(objpfx, pfx, id.to_string())
    }
}

/// Prepends reversed list `rxs` onto worklist `stk` as `(elem . slot)` entries so elements visit in forward order.
pub fn xa_init_preintern_push_rev(rxs: Val, slot: Val, stk: Val) -> Val {
    if rxs.is_none() {
        stk
    } else {
        xa_init_preintern_push_rev(tail(rxs), slot, cons(cons(head(rxs), slot), stk))
    }
}

/// Explicit-stack pre-interner walking quoted datums in exact emission order without recursing on the compiler stack.
pub fn xa_init_preintern_loop(stk: Val, maxs: Val, w: Val, mod_: Val) -> Val {
    if stk.is_none() {
        vec![maxs, w, mod_]
    } else {
        let it = head(stk);
        let rem = tail(stk);
        let qv = head(it);
        let slot = tail(it);
        if qv.is_none() {
            xa_init_preintern_loop(rem, maxs, al_wrap((w + 1)), mod_)
        } else if numberp(qv) {
            xa_init_preintern_loop(rem, maxs, al_wrap((w + 1)), if al_truthy(&(xa_fixnum_fits(qv))) {
                mod_
            } else {
                tail(xa_cmod_intern_big(qv.to_string(), mod_))
            })
        } else if stringp(qv) {
            xa_init_preintern_loop(rem, maxs, al_wrap((w + 1)), (if (qv.len() == 0) { mod_ } else { tail(xa_cmod_intern_str(qv, mod_)) }))
        } else if symbolp(qv) {
            let low = string_downcase(qv.to_string());
            xa_init_preintern_loop(rem, maxs, al_wrap((w + 1)), (if (low == "t") { mod_ } else { tail(xa_cmod_intern_sym(low, mod_)) }))
        } else if f64p(qv) {
            xa_init_preintern_loop(rem, maxs, al_wrap((w + 2)), mod_)
        } else if pairp(qv).is_none() {
            panic!("{}", concat("Unsupported quoted literal value: ", format_sexp(qv)));
        } else if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_vec_lit")) {
            let elems = tail(qv);
            if (xa_chk_plen(elems, 0) < 0) {
                panic!("{}", "Malformed vector literal: improper argument list");
            } else {
                let n = xa_list_len(elems);
                if (n == 0) {
                    xa_init_preintern_loop(rem, maxs, al_wrap((w + 3)), mod_)
                } else {
                    let slot1 = if al_truthy(&(xa_init_qvec_staged_p(slot, n))) {
                        al_wrap((slot + n))
                    } else {
                        al_wrap((slot + 1))
                    };
                    let max1 = (if (slot1 > maxs) { slot1 } else { maxs });
                    xa_init_preintern_loop(xa_init_preintern_push_rev(reverse(elems), slot1, rem), max1, al_wrap((w + 3)), mod_)
                }
            }
        } else if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_map_lit")) {
            xa_init_preintern_loop(cons(cons(tail(qv), slot), rem), maxs, al_wrap((w + 2)), mod_)
        } else {
            let sp = xa_be_a64_q_list_split(qv, None);
            let revs = head(sp);
            let tail_2 = tail(sp);
            let slot1 = al_wrap((slot + 1));
            let max1 = (if (slot1 > maxs) { slot1 } else { maxs });
            let stk1 = cons(cons(tail_2, slot1), xa_init_preintern_push_rev(reverse(revs), slot1, rem));
            xa_init_preintern_loop(stk1, max1, al_wrap((w + 1)), mod_)
        }
    }
}

/// Pre-intern every symbol, string, and bignum inside a quoted datum and return `(maxs weight mod)` without emitting IR.
pub fn xa_init_preintern_qval(qv: Val, slot: Val, maxs: Val, w: Val, mod_: Val) -> Val {
    xa_init_preintern_loop(vec![cons(qv, slot)], maxs, w, mod_)
}

/// Pre-intern all module quotes in emission order, returning `(maxs total-weight weighted-quos mod)`.
pub fn xa_init_preintern_quotes(quos: Val, slot: Val, maxs: Val, totw: Val, wacc: Val, mod_: Val) -> Val {
    if quos.is_none() {
        vec![maxs, totw, reverse(wacc), mod_]
    } else {
        let ent = head(quos);
        let r = xa_init_preintern_qval(tail(ent), slot, maxs, 0, mod_);
        let nmax = nth(0, r);
        let qw = nth(1, r);
        let nmod = nth(2, r);
        xa_init_preintern_quotes(tail(quos), slot, nmax, al_wrap((totw + qw)), cons(cons(qw, ent), wacc), nmod)
    }
}

/// Emit a pre-interned string literal load into register `reg` as pre-normalized numeric IR onto a reverse accumulator.
pub fn xa_init_emit_str_buf(s: Val, reg: Val, qenv: Val, acc: Val) -> Val {
    if (s.len() == 0) {
        cons(vec![16, reg, "rt_val_empty_str"], acc)
    } else {
        let lbl = xa_init_qenv_lbl("xstr_", (al_at(qenv, 1)).get(s), al_at(qenv, 3));
        cons(vec![11, reg, 2], cons(vec![15, reg, lbl], acc))
    }
}

/// Test whether a quoted datum can load directly into any GPR without runtime calls, GC, or clobbering rax/rsi.
pub fn xa_init_qval_atom_p(qv: Val) -> Val {
    (qv.is_none() || ((numberp(qv) && (!f64p(qv))) || (stringp(qv) || symbolp(qv))))
}

/// Emit a pre-interned atom (nil, int, str, sym) directly into GPR `dst` onto a reverse IR accumulator.
pub fn xa_init_emit_qatom_dst(qv: Val, dst: Val, qenv: Val, acc: Val) -> Val {
    if qv.is_none() {
        cons(vec![4, dst, 7], acc)
    } else if (numberp(qv) && (!f64p(qv))) {
        if al_truthy(&(xa_fixnum_fits(qv))) {
            cons(vec![4, dst, (qv * 8)], acc)
        } else {
            let lbl = xa_init_qenv_lbl("xbig_", (al_at(qenv, 2)).get(qv.to_string()), al_at(qenv, 3));
            cons(vec![16, dst, lbl], acc)
        }
    } else if stringp(qv) {
        xa_init_emit_str_buf(qv, dst, qenv, acc)
    } else {
        let low = string_downcase(qv.to_string());
        if (low == "t") {
            cons(vec![16, dst, "rt_val_t"], acc)
        } else {
            let lbl = xa_init_qenv_lbl("xsym_", (al_at(qenv, 0)).get(low), al_at(qenv, 3));
            cons(vec![16, dst, lbl], acc)
        }
    }
}

/// Tail-recursively emit remaining reversed list elements onto the running tail in `rax`, spilling only before compound cars.
pub fn xa_init_emit_qlist_step(revs: Val, toff: Val, slot1: Val, qenv: Val, acc: Val, kstk: Val) -> Val {
    if revs.is_none() {
        xa_init_emit_qval_cont(kstk, qenv, acc)
    } else {
        let el = head(revs);
        if al_truthy(&(xa_init_qval_atom_p(el))) {
            let a1 = cons(vec![1, 6, 0], acc);
            let a2 = xa_init_emit_qatom_dst(el, 7, qenv, a1);
            let a3 = cons(vec![9, "rt_b_cons"], a2);
            xa_init_emit_qlist_step(tail(revs), toff, slot1, qenv, a3, kstk)
        } else {
            xa_init_emit_qval_eval(el, 7, slot1, qenv, cons(vec![3, 5, toff, 0], acc), cons(vec![sym("list-r"), tail(revs), toff, slot1], kstk))
        }
    }
}

/// Continuation dispatcher for `xa-init-emit-qval-eval` keeping deep nested quoted datums in O(1) compiler stack.
pub fn xa_init_emit_qval_cont(kstk: Val, qenv: Val, acc: Val) -> Val {
    if kstk.is_none() {
        acc
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let tag = head(fr);
        if al_eq(tag, sym("dst")) {
            xa_init_emit_qval_cont(rem, qenv, cons(vec![1, nth(1, fr), 0], acc))
        } else if al_eq(tag, sym("map")) {
            xa_init_emit_qval_cont(rem, qenv, cons(vec![9, "rt_b_map_from_pairs"], acc))
        } else if al_eq(tag, sym("vec-s")) {
            let rest = nth(1, fr);
            let sl = nth(2, fr);
            let slot1 = nth(3, fr);
            let n = nth(4, fr);
            let topsl = nth(5, fr);
            let a1 = cons(vec![3, 5, xa_slot_off(nth(2, fr)), 0], acc);
            if rest.is_none() {
                xa_init_emit_qval_cont(rem, qenv, cons(vec![9, "rt_b_vec"], cons(vec![14, 6, 5, xa_slot_off(topsl)], cons(vec![4, 7, n], a1))))
            } else {
                xa_init_emit_qval_eval(head(rest), 0, slot1, qenv, a1, cons(vec![sym("vec-s"), tail(rest), al_wrap((sl - 1)), slot1, n, topsl], rem))
            }
        } else if al_eq(tag, sym("vec-h")) {
            let rest = nth(1, fr);
            let i = nth(2, fr);
            let voff = nth(3, fr);
            let slot1 = nth(4, fr);
            let a1 = cons(
                vec![9, "rt_rem_slot"],
                cons(vec![11, 7, al_wrap((11 + al_wrap((8 * i))))], cons(vec![2, 7, 5, voff], acc))
            );
            if rest.is_none() {
                xa_init_emit_qval_cont(rem, qenv, cons(vec![2, 0, 5, voff], a1))
            } else {
                xa_init_emit_qval_eval(head(rest), 6, slot1, qenv, a1, cons(vec![sym("vec-h"), tail(rest), al_wrap((i + 1)), voff, slot1], rem))
            }
        } else if al_eq(tag, sym("list-a")) {
            let a1 = cons(vec![9, "rt_b_cons"], xa_init_emit_qatom_dst(nth(1, fr), 7, qenv, acc));
            xa_init_emit_qlist_step(nth(2, fr), nth(3, fr), nth(4, fr), qenv, a1, rem)
        } else if al_eq(tag, sym("list-c")) {
            xa_init_emit_qval_eval(nth(1, fr), 7, nth(4, fr), qenv, cons(vec![3, 5, nth(3, fr), 0], acc), cons(vec![sym("list-r"), nth(2, fr), nth(3, fr), nth(4, fr)], rem))
        } else {
            let a1 = cons(vec![9, "rt_b_cons"], cons(vec![2, 6, 5, nth(2, fr)], acc));
            xa_init_emit_qlist_step(nth(1, fr), nth(2, fr), nth(3, fr), qenv, a1, rem)
        }
    }
}

/// Explicit-stack evaluator emitting pre-normalized numeric IR for any quoted datum into GPR `dst`.
pub fn xa_init_emit_qval_eval(qv: Val, dst: Val, slot: Val, qenv: Val, acc: Val, kstk: Val) -> Val {
    if al_truthy(&(xa_init_qval_atom_p(qv))) {
        xa_init_emit_qval_cont(kstk, qenv, xa_init_emit_qatom_dst(qv, dst, qenv, acc))
    } else if f64p(qv) {
        let a1 = cons(vec![9, "rt_f64_box"], cons(vec![79, 0, 0], cons(vec![4, 0, xa_be_a64_f64_to_bits(qv)], acc)));
        let a2 = (if (dst == 0) { a1 } else { cons(vec![1, dst, 0], a1) });
        xa_init_emit_qval_cont(kstk, qenv, a2)
    } else if pairp(qv).is_none() {
        panic!("{}", concat("Unsupported quoted literal value: ", format_sexp(qv)));
    } else if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_vec_lit")) {
        let elems = tail(qv);
        let n = xa_list_len(elems);
        let k0 = (if (dst == 0) { kstk } else { cons(vec![sym("dst"), dst], kstk) });
        if (n == 0) {
            xa_init_emit_qval_cont(k0, qenv, cons(vec![9, "rt_b_vec"], cons(vec![4, 6, 0], cons(vec![4, 7, 0], acc))))
        } else if al_truthy(&(xa_init_qvec_staged_p(slot, n))) {
            let slot1 = al_wrap((slot + n));
            let topsl = al_wrap((slot1 - 1));
            xa_init_emit_qval_eval(head(elems), 0, slot1, qenv, acc, cons(vec![sym("vec-s"), tail(elems), topsl, slot1, n, topsl], k0))
        } else {
            let voff = xa_slot_off(slot);
            let a1 = cons(vec![3, 5, voff, 0], cons(vec![9, "rt_w2p_alloc_vec_nil"], cons(vec![4, 7, n], acc)));
            xa_init_emit_qval_eval(head(elems), 6, al_wrap((slot + 1)), qenv, a1, cons(vec![sym("vec-h"), tail(elems), 0, voff, al_wrap((slot + 1))], k0))
        }
    } else if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_map_lit")) {
        let k0 = (if (dst == 0) { kstk } else { cons(vec![sym("dst"), dst], kstk) });
        xa_init_emit_qval_eval(tail(qv), 7, slot, qenv, acc, cons(vec![sym("map")], k0))
    } else {
        let k0 = (if (dst == 0) { kstk } else { cons(vec![sym("dst"), dst], kstk) });
        let sp = xa_be_a64_q_list_split(qv, None);
        let revs = head(sp);
        let tail_2 = tail(sp);
        let toff = xa_slot_off(slot);
        let slot1 = al_wrap((slot + 1));
        let el0 = head(revs);
        if al_truthy(&(xa_init_qval_atom_p(el0))) {
            xa_init_emit_qval_eval(tail_2, 6, slot1, qenv, acc, cons(vec![sym("list-a"), el0, tail(revs), toff, slot1], k0))
        } else {
            xa_init_emit_qval_eval(tail_2, 0, slot1, qenv, acc, cons(vec![sym("list-c"), el0, tail(revs), toff, slot1], k0))
        }
    }
}

/// Emit pre-normalized numeric IR materializing a pre-interned quoted datum into GPR `dst` (0=rax, 6=rsi, 7=rdi).
pub fn xa_init_emit_qval_dst(qv: Val, dst: Val, slot: Val, qenv: Val, acc: Val) -> Val {
    xa_init_emit_qval_eval(qv, dst, slot, qenv, acc, None)
}

/// Emit IR materializing a pre-interned quoted datum into `rax` directly onto a reverse IR accumulator.
pub fn xa_init_emit_qval_buf(qv: Val, slot: Val, qenv: Val, acc: Val) -> Val {
    xa_init_emit_qval_dst(qv, 0, slot, qenv, acc)
}

/// Stream-compile a slice of quotes one quote at a time directly from pre-normalized label-free IR into `csst`.
pub fn xa_init_par_quotes_loop(quos: Val, slot: Val, o2p: Val, qenv: Val, csst: Val) -> Val {
    if quos.is_none() {
        csst
    } else {
        let ent = head(quos);
        let qid = head(ent);
        let qv = tail(ent);
        let qlbl = xa_init_qenv_lbl("xq_", qid, al_at(qenv, 3));
        let a1 = xa_init_emit_qval_dst(qv, 0, slot, qenv, None);
        let a2 = cons(vec![17, qlbl, 0], a1);
        let ir = reverse(a2);
        let nsst = xa_stream_add_fn_ir_norm(ir, head(csst), 0, nth(1, csst), nth(2, csst));
        xa_init_par_quotes_loop(tail(quos), slot, o2p, qenv, nsst)
    }
}

/// `pmap-vec` worker compiling one contiguous weight-balanced quote chunk into packed `(cpos plen pvec rels)` bytes.
pub fn xa_init_par_quote_chunk(task: Val) -> Val {
    let quos = nth(0, task);
    let slot = nth(1, task);
    let o2p = nth(2, task);
    let qenv = nth(3, task);
    let csst = xa_init_par_quotes_loop(quos, slot, o2p, qenv, xa_stream_new(0, None));
    let cpos = head(csst);
    let packed = xa_par_pack_cacc(nth(2, csst), 0, None, None);
    vec![cpos, nth(0, packed), nth(1, packed), nth(2, packed)]
}

/// Partition weighted quotes into up to `remk` contiguous order-preserving chunks balanced by node weight.
pub fn xa_init_split_wquos(wquos: Val, remk: Val, target: Val, cur: Val, curw: Val, acc: Val) -> Val {
    if wquos.is_none() {
        reverse((if cur.is_none() { acc } else { cons(reverse(cur), acc) }))
    } else if (remk <= 1) {
        xa_init_split_wquos(tail(wquos), 1, target, cons(tail(head(wquos)), cur), curw, acc)
    } else {
        let it = head(wquos);
        let w = head(it);
        let ent = tail(it);
        let nw = al_wrap((curw + w));
        if ((!cur.is_none()) && (nw >= target)) {
            xa_init_split_wquos(tail(wquos), al_wrap((remk - 1)), target, vec![ent], w, cons(reverse(cur), acc))
        } else {
            xa_init_split_wquos(tail(wquos), remk, target, cons(ent, cur), nw, acc)
        }
    }
}

/// Append packed quote chunks onto streaming assembler state `sst` in exact order without unpacking into cons cells.
pub fn xa_init_merge_qchunks(res_vec: Val, idx: Val, n: Val, vbase: Val, pos: Val, gtbl: Val, acc: Val) -> Val {
    if (idx >= n) {
        vec![pos, gtbl, acc]
    } else {
        let ch = al_at(res_vec, idx);
        let cpos = nth(0, ch);
        let plen = nth(1, ch);
        let pvec = nth(2, ch);
        let rels = nth(3, ch);
        let cvbase = al_wrap((vbase + pos));
        let nacc = (if (plen == 0) { acc } else { cons(vec![pvec, plen, rels, cvbase], acc) });
        xa_init_merge_qchunks(res_vec, al_wrap((idx + 1)), n, vbase, al_wrap((pos + cpos)), gtbl, nacc)
    }
}

/// Stream pre-interned quotes sequentially on the main thread when total quote weight is small (avoids a pmap-vec barrier).
pub fn xa_init_stream_seq_quotes(quos: Val, slot: Val, qenv: Val, vbase: Val, sst: Val) -> Val {
    if quos.is_none() {
        sst
    } else {
        let ent = head(quos);
        let qlbl = xa_init_qenv_lbl("xq_", head(ent), al_at(qenv, 3));
        let a1 = xa_init_emit_qval_dst(tail(ent), 0, slot, qenv, None);
        let ir = reverse(cons(vec![17, qlbl, 0], a1));
        let nsst = xa_stream_add_fn_ir_norm(ir, head(sst), vbase, nth(1, sst), nth(2, sst));
        xa_init_stream_seq_quotes(tail(quos), slot, qenv, vbase, nsst)
    }
}

/// Build a vector of parallel worker tasks from partitioned chunks and three shared context args.
pub fn xa_init_mk_qtasks(chunks: Val, slot: Val, o2p: Val, qenv: Val, acc: Val) -> Val {
    if chunks.is_none() {
        xa_air_list_to_vec(reverse(acc))
    } else {
        xa_init_mk_qtasks(tail(chunks), slot, o2p, qenv, cons(vec![head(chunks), slot, o2p, qenv], acc))
    }
}

/// Compile pre-interned weighted quotes in parallel chunks when total weight justifies thread-pool dispatch, else sequentially.
pub fn xa_init_stream_par_quotes(wquos: Val, rquos: Val, totw: Val, slot: Val, o2p: Val, mod_: Val, vbase: Val, sst: Val) -> Val {
    let qenv = vec![xa_cmod_xcmsyms(mod_), xa_cmod_xcmstrs(mod_), xa_cmod_xcmbigs(mod_), xa_cmod_xcmobjpfx(mod_)];
    if (totw < 800) {
        xa_init_stream_seq_quotes(rquos, slot, qenv, vbase, sst)
    } else {
        let nw = (if (totw >= 4000) { 8 } else { 4 });
        let target = {
            let t0 = al_wrap(al_div(al_wrap((totw + al_wrap((nw - 1)))), nw));
            if (t0 < 1) {
                1
            } else {
                t0
            }
        };
        let chunks = xa_init_split_wquos(wquos, nw, target, None, 0, None);
        let tasks = xa_init_mk_qtasks(chunks, slot, o2p, qenv, None);
        let res_vec = pmap_vec(xa_init_par_quote_chunk, tasks);
        xa_init_merge_qchunks(res_vec, 0, res_vec.len(), vbase, head(sst), nth(1, sst), nth(2, sst))
    }
}

/// Continuation dispatcher for `xa-init-build-qval-eval` keeping nested quoted datums in O(1) compiler stack.
pub fn xa_init_build_qval_cont(ctx: Val, mod_: Val, kstk: Val) -> Val {
    if kstk.is_none() {
        cons(ctx, mod_)
    } else {
        let fr = head(kstk);
        let rem = tail(kstk);
        let tag = head(fr);
        if al_eq(tag, sym("qmap")) {
            let ctx1 = xa_ctx_restore_slot(nth(1, fr), ctx);
            let m1 = xa_emit(mod_, mov_rr(7, 0), call("rt_b_map_from_pairs"));
            xa_init_build_qval_cont(ctx1, m1, rem)
        } else if al_eq(tag, sym("qvec-s")) {
            let saved_out = nth(1, fr);
            let saved_el = nth(2, fr);
            let rest = nth(3, fr);
            let sl = nth(4, fr);
            let n = nth(5, fr);
            let topsl = nth(6, fr);
            let ctx1 = xa_ctx_restore_slot(saved_el, ctx);
            let m1 = xa_emit(mod_, mov_mr(5, xa_slot_off(sl), 0));
            if rest.is_none() {
                xa_init_build_qval_cont(xa_ctx_restore_slot(saved_out, ctx1), xa_emit(xa_emit(m1, mov_ri(7, n)), lea_rm(6, 5, xa_slot_off(topsl)), call("rt_b_vec")), rem)
            } else {
                xa_init_build_qval_eval(head(rest), ctx1, m1, cons(vec![sym("qvec-s"), saved_out, saved_el, tail(rest), (sl - 1), n, topsl], rem))
            }
        } else if al_eq(tag, sym("qvec-h")) {
            let saved_out = nth(1, fr);
            let saved_el = nth(2, fr);
            let rest = nth(3, fr);
            let i = nth(4, fr);
            let voff = nth(5, fr);
            let ctx1 = xa_ctx_restore_slot(saved_el, ctx);
            let m1 = xa_emit(
                mod_,
                mov_rr(6, 0),
                mov_rm(7, 5, voff),
                add_ri(7, al_wrap((11 + al_wrap((8 * i))))),
                call("rt_rem_slot")
            );
            if rest.is_none() {
                xa_init_build_qval_cont(xa_ctx_restore_slot(saved_out, ctx1), xa_emit(m1, mov_rm(0, 5, voff)), rem)
            } else {
                xa_init_build_qval_eval(head(rest), ctx1, m1, cons(vec![sym("qvec-h"), saved_out, saved_el, tail(rest), al_wrap((i + 1)), voff], rem))
            }
        } else if al_eq(tag, sym("qlist-t")) {
            let saved_out = nth(1, fr);
            let saved_el = nth(2, fr);
            let stail = nth(3, fr);
            let revs = nth(4, fr);
            let ctx1 = xa_ctx_restore_slot(saved_el, ctx);
            let m1 = xa_emit(mod_, mov_mr(5, xa_slot_off(stail), 0));
            if revs.is_none() {
                xa_init_build_qval_cont(xa_ctx_restore_slot(saved_out, ctx1), m1, rem)
            } else {
                xa_init_build_qval_eval(head(revs), ctx1, m1, cons(vec![sym("qlist-c"), saved_out, saved_el, stail, tail(revs)], rem))
            }
        } else {
            let saved_out = nth(1, fr);
            let saved_el = nth(2, fr);
            let stail = nth(3, fr);
            let rest = nth(4, fr);
            let ctx1 = xa_ctx_restore_slot(saved_el, ctx);
            let m1 = xa_emit(mod_, mov_rr(7, 0), mov_rm(6, 5, xa_slot_off(stail)), call("rt_b_cons"));
            if rest.is_none() {
                xa_init_build_qval_cont(xa_ctx_restore_slot(saved_out, ctx1), m1, rem)
            } else {
                let m2 = xa_emit(m1, mov_mr(5, xa_slot_off(stail), 0));
                xa_init_build_qval_eval(head(rest), ctx1, m2, cons(vec![sym("qlist-c"), saved_out, saved_el, stail, tail(rest)], rem))
            }
        }
    }
}

/// Explicit-stack startup code emitter materializing any quoted datum (atoms, f64, vectors, maps, and lists) into rax.
pub fn xa_init_build_qval_eval(qv: Val, ctx: Val, mod_: Val, kstk: Val) -> Val {
    if qv.is_none() {
        xa_init_build_qval_cont(ctx, xa_emit(mod_, mov_ri(0, 7)), kstk)
    } else if numberp(qv) {
        xa_init_build_qval_cont(ctx, xa_cg_int(qv, mod_), kstk)
    } else if stringp(qv) {
        xa_init_build_qval_cont(ctx, xa_cg_str(qv, mod_), kstk)
    } else if symbolp(qv) {
        xa_init_build_qval_cont(ctx, xa_cg_sym_lit(qv.to_string(), mod_), kstk)
    } else if f64p(qv) {
        xa_init_build_qval_cont(ctx, xa_emit(mod_, mov_ri(0, xa_be_a64_f64_to_bits(qv)), movq_xr(0, 0), call("rt_f64_box")), kstk)
    } else if pairp(qv).is_none() {
        panic!("{}", concat("Unsupported quoted literal value: ", format_sexp(qv)));
    } else if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_vec_lit")) {
        let elems = tail(qv);
        if (xa_chk_plen(elems, 0) < 0) {
            panic!("{}", "Malformed vector literal: improper argument list");
        } else {
            let n = xa_list_len(elems);
            if (n == 0) {
                xa_init_build_qval_cont(ctx, xa_emit(mod_, mov_ri(7, 0), mov_ri(6, 0), call("rt_b_vec")), kstk)
            } else if (!(al_truthy(&(xa_init_qvec_staged_p(xa_fnctx_xfcslot(ctx), n))))) {
                let saved_out = xa_fnctx_xfcslot(ctx);
                let sp = xa_ctx_alloc_slot(ctx);
                let voff = xa_slot_off(head(sp));
                let ctx1 = tail(sp);
                let saved_el = xa_fnctx_xfcslot(ctx1);
                let m1 = xa_emit(mod_, mov_ri(7, n), call("rt_w2p_alloc_vec_nil"), mov_mr(5, voff, 0));
                xa_init_build_qval_eval(head(elems), ctx1, m1, cons(vec![sym("qvec-h"), saved_out, saved_el, tail(elems), 0, voff], kstk))
            } else {
                let saved_out = xa_fnctx_xfcslot(ctx);
                let sp = xa_ctx_alloc_slots(n, ctx);
                let base = head(sp);
                let ctx1 = tail(sp);
                let saved_el = xa_fnctx_xfcslot(ctx1);
                let topsl = ((base + n) - 1);
                xa_init_build_qval_eval(head(elems), ctx1, mod_, cons(vec![sym("qvec-s"), saved_out, saved_el, tail(elems), topsl, n, topsl], kstk))
            }
        }
    } else if (symbolp(head(qv)) && (head(qv).to_string() == "__xa_map_lit")) {
        xa_init_build_qval_eval(tail(qv), ctx, mod_, cons(vec![sym("qmap"), xa_fnctx_xfcslot(ctx)], kstk))
    } else {
        let sp = xa_be_a64_q_list_split(qv, None);
        let revs = head(sp);
        let tail_2 = tail(sp);
        let saved_out = xa_fnctx_xfcslot(ctx);
        let slp = xa_ctx_alloc_slot(ctx);
        let stail = head(slp);
        let ctx1 = tail(slp);
        let saved_el = xa_fnctx_xfcslot(ctx1);
        xa_init_build_qval_eval(tail_2, ctx1, mod_, cons(vec![sym("qlist-t"), saved_out, saved_el, stail, revs], kstk))
    }
}

/// Emit startup initialization code materializing an arbitrary quoted datum (atoms, f64, vectors, maps, and lists) into rax.
/// An f64 is boxed directly from its exact IEEE-754 bits via `rt_f64_box` (avoids pulling the decimal parser/BigInt stack).
pub fn xa_init_build_qval(qv: Val, ctx: Val, mod_: Val) -> Val {
    xa_init_build_qval_eval(qv, ctx, mod_, None)
}

/// Emit startup code populating every `xq_*` quoted-aggregate global slot in the module.
pub fn xa_init_quotes_loop(quos: Val, ctx: Val, mod_: Val) -> Val {
    if quos.is_none() {
        cons(ctx, mod_)
    } else {
        let ent = head(quos);
        let qid = head(ent);
        let qv = tail(ent);
        let saved = xa_fnctx_xfcslot(ctx);
        let rr = xa_init_build_qval(qv, ctx, mod_);
        let ctx1 = xa_ctx_restore_slot(saved, head(rr));
        let qlbl = xa_obj_sym("xq_", qid, tail(rr));
        let m1 = xa_emit(tail(rr), mov_ripr(qlbl, 0));
        xa_init_quotes_loop(tail(quos), ctx1, m1)
    }
}

/// Append top-level expression code to the init function, skipping it in sandbox-worker child processes when `rt_opt_sbworker != 0`.
pub fn xa_emit_init_topcode(topcode: Val, allowskip: Val, mod_: Val, buf: Val) -> Val {
    if topcode.is_none() {
        cons(buf, mod_)
    } else if allowskip.is_none() {
        cons(xa_rev_prepend(topcode, buf), mod_)
    } else {
        let lp = xa_cmod_label(".Lst", mod_);
        let skiplbl = head(lp);
        let mod2 = tail(lp);
        let b1 = cons(vec![16, 0, "rt_opt_sbworker"], buf);
        let b2 = cons(vec![10, 0, 0], b1);
        let b3 = cons(vec![5, "ne", skiplbl], b2);
        let b4 = xa_rev_prepend(topcode, b3);
        cons(cons(vec![0, skiplbl], b4), mod2)
    }
}

/// Reject any mutable top-level globals at data-emission time under Alien's strict purity guarantee.
pub fn xa_emit_data_globs(globord: Val, mod_: Val, acc: Val) -> Val {
    if globord.is_none() {
        acc
    } else {
        panic!("{}", concat("Pure error: mutable globals are not supported: ", tail(head(globord))));
    }
}

/// Emit zero-initialized 8-byte data slots (`xbig_*`) for interned bignum literals.
pub fn xa_emit_data_bigslots(bigord: Val, mod_: Val, acc: Val) -> Val {
    if bigord.is_none() {
        acc
    } else {
        let bid = head(head(bigord));
        let lbl = xa_obj_sym("xbig_", bid, mod_);
        xa_asm(acc, label(lbl), quad_data(0), xa_emit_data_bigslots(tail(bigord), mod_))
    }
}

/// Emit nil-initialized (7) 8-byte data slots (`xq_*`) for startup-built quoted aggregates.
pub fn xa_emit_data_quoslots(quos: Val, mod_: Val, acc: Val) -> Val {
    if quos.is_none() {
        acc
    } else {
        let qid = head(head(quos));
        let lbl = xa_obj_sym("xq_", qid, mod_);
        xa_asm(acc, label(lbl), quad_data(7), xa_emit_data_quoslots(tail(quos), mod_))
    }
}

/// Emit nil-initialized (7) 8-byte data slots (`xsym_*`) for interned module symbols.
pub fn xa_emit_data_symslots(symord: Val, mod_: Val, acc: Val) -> Val {
    if symord.is_none() {
        acc
    } else {
        let ent = head(symord);
        let sid = head(ent);
        let slbl = xa_obj_sym("xsym_", sid, mod_);
        xa_asm(acc, label(slbl), quad_data(7), xa_emit_data_symslots(tail(symord), mod_))
    }
}

/// Emit packed NUL-terminated C-string name buffers (`xsymn_*`) with optional 1-byte length prefix before each label.
// local
fn xa_emit_data_symstrs_loop(symord: Val, mod_: Val, pfx_p: Val, acc: Val) -> Val {
    if symord.is_none() {
        xa_asm(acc, align8())
    } else {
        let ent = head(symord);
        let sid = head(ent);
        let nm = tail(ent);
        let nlbl = xa_obj_sym("xsymn_", sid, mod_);
        let __th_1 = (if al_truthy(&(pfx_p)) { xa_asm(acc, ascii(bytes_byte(nm.len()))) } else { acc });
        let __th_2 = xa_rt_data_packed_cstr(nlbl, nm, __th_1);
        xa_emit_data_symstrs_loop(tail(symord), mod_, pfx_p, __th_2)
    }
}

/// Emit packed NUL-terminated C-string name buffers (`xsymn_*`) passed to `rt_intern_buf` at startup, ending 8B-aligned.
/// When `xa-init-syms-loop-p` holds, prefixes each `xsymn_*` label with its 1-byte length for zero-strlen O(1) interning.
pub fn xa_emit_data_symstrs(symord: Val, mod_: Val, acc: Val) -> Val {
    if symord.is_none() {
        acc
    } else {
        xa_emit_data_symstrs_loop(symord, mod_, xa_init_syms_loop_p(symord), acc)
    }
}

/// Emit NUL-terminated decimal C-string buffers (`xbign_*`) passed to `rt_cstr_to_num` at startup.
pub fn xa_emit_data_bigstrs(bigord: Val, mod_: Val, acc: Val) -> Val {
    if bigord.is_none() {
        acc
    } else {
        let ent = head(bigord);
        let bid = head(ent);
        let dec = tail(ent);
        let nlbl = xa_obj_sym("xbign_", bid, mod_);
        let buf = xa_rt_data_cstr(nlbl, dec, acc);
        xa_emit_data_bigstrs(tail(bigord), mod_, buf)
    }
}

/// Emit 8-byte-aligned tagged static heap string objects (`xstr_*`, header tag 16) directly in `.data`.
pub fn xa_emit_data_strs(strord: Val, mod_: Val, acc: Val) -> Val {
    if strord.is_none() {
        acc
    } else {
        let ent = head(strord);
        let sid = head(ent);
        let sval = tail(ent);
        let slen = sval.len();
        let rawlen = (17 + slen);
        let pad8 = xa_align8_pad(rawlen);
        let aligned = (rawlen + pad8);
        let hshift = (aligned * 256);
        let hdr = (hshift + 16);
        let zpad = (1 + pad8);
        let lbl = xa_obj_sym("xstr_", sid, mod_);
        xa_asm(
            acc,
            label(lbl),
            quad_data(hdr),
            quad_data(slen),
            ascii(sval),
            zero_bytes(zpad),
            xa_emit_data_strs(tail(strord), mod_)
        )
    }
}

/// Emit packed NUL-terminated function name C-strings (`xen_*`) for `names` without per-string 8B padding.
// local
fn xa_emit_data_fnnames_packed(names: Val, mod_: Val, acc: Val) -> Val {
    if names.is_none() {
        xa_asm(acc, align8())
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let elbl = xa_obj_sym("xen_", head(frec), mod_);
        xa_emit_data_fnnames_packed(tail(names), mod_, xa_rt_data_packed_cstr(elbl, fname, acc))
    }
}

/// Emit 8-byte-aligned static closure objects (`xclo_*`) for `names` when exported in `exp-m` or referenced in `live-m`.
// local
fn xa_emit_data_fnbclos_sel(names: Val, mod_: Val, exp_m: Val, live_m: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let arity = nth(1, frec);
        let flbl = xa_fn_lbl_of(fid, fname, mod_);
        let clbl = xa_clo_lbl_of(fid, fname, mod_);
        let keep = if live_m.is_none() {
            true
        } else {
            al_or(xa_sb_has_p(fname, exp_m), || xa_sb_has_p(clbl, live_m))
        };
        xa_emit_data_fnbclos_sel(tail(names), mod_, exp_m, live_m, (if al_truthy(&(keep)) { xa_rt_data_bclo(clbl, flbl, arity, acc) } else { acc }))
    }
}

/// Emit static top-level function name C-strings (`xen_*`, tightly packed) and selected static closure objects (`xclo_*`).
// local
fn xa_emit_data_fnclos_sel(names: Val, mod_: Val, exp_m: Val, live_m: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_emit_data_fnbclos_sel(names, mod_, exp_m, live_m, xa_emit_data_fnnames_packed(names, mod_, acc))
    }
}

/// Emit static top-level function name C-strings (`xen_*`, tightly packed) and static closure objects (`xclo_*`).
pub fn xa_emit_data_fnclos(names: Val, mod_: Val, acc: Val) -> Val {
    xa_emit_data_fnclos_sel(names, mod_, None, None, acc)
}

/// Filter the module's function order down to names present in the explicit `(export ...)` set.
pub fn xa_filter_export_names(names: Val, eset: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        if ((xa_sb_get(nm, eset)).is_none()).is_none() {
            xa_filter_export_names(tail(names), eset, cons(nm, acc))
        } else {
            xa_filter_export_names(tail(names), eset, acc)
        }
    }
}

/// Determine the list of externally visible exported function names (explicit exports, or all non-private functions),
/// leaving out the Wave-T14 linked private functions (`xa-tgx-marked`): they are linkable symbols for a sibling's
/// template instances, never names a host or sandbox may resolve.
pub fn xa_export_names_for(mod_: Val) -> Val {
    let exps = xa_cmod_xcmexports(mod_);
    let names = if exps.is_none().is_none() {
        xa_filter_export_names(xa_cmod_xcmfunord(mod_), xa_air_l_rcc_name_set(exps, None), None)
    } else {
        xa_shake_collect_pub(xa_cmod_xcmfunord(mod_), xa_cmod_xcmlocals(mod_), None)
    };
    let tgx = xa_tgx_marked(mod_);
    if tgx.is_none() {
        names
    } else {
        xa_tgx_drop_names(names, xa_str_list_to_avl(tgx, None), None)
    }
}

/// Drop imported-module functions (qualified `mod/name`) that take unique parameters: they are library kit
/// internals (for example `crypto_mlkem_ntt/ntt-at`) that other modules call, never host entry points, so the
/// host-resolvable export table leaves them out instead of rejecting the whole program.
pub fn xa_host_export_filter(names: Val, utbl: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        if ((xa_mod_last_slash(nm, 0, -1) >= 0) && al_truthy(&(xa_uq_fn_has_uparam_p(nm, utbl)))) {
            xa_host_export_filter(tail(names), utbl, acc)
        } else {
            xa_host_export_filter(tail(names), utbl, cons(nm, acc))
        }
    }
}

/// Names a host (`xa_exports_table`, JIT and sandbox calls by name) may resolve: xa-export-names-for without the
/// unique-parameter functions of imported modules.
pub fn xa_host_export_names_for(mod_: Val) -> Val {
    xa_host_export_filter(xa_export_names_for(mod_), xa_cmod_utbl(mod_), None)
}

/// Reject any JIT/sandbox host-callable exported function that declares a unique (`!`) parameter.
pub fn xa_jit_export_uniq_loop(names: Val, utbl: Val) -> Val {
    if names.is_none() {
        true
    } else {
        let uhit = xa_uq_utbl_get(head(names), utbl);
        if ((!uhit.is_none()) &&
            (!tail(uhit).is_none()) &&
            al_truthy(&(xa_uq_any_nonnull_p(head(tail(uhit)))))) {
            panic!("{}", concat("Uniqueness error: function callable by name from the host cannot declare unique (!) parameters: ", concat(head(names), " (host-provided arguments are shared; use def- for helpers that take unique parameters)")));
        } else {
            xa_jit_export_uniq_loop(tail(names), utbl)
        }
    }
}

/// JIT / sandbox units are entered by NAME (xa-jit-call, xa-jit-sandbox*), which bypasses the first-class-use
/// check of the uniqueness checker. Entry functions receive host-owned (shared) arguments, so FBIP in-place
/// updates on a "!" entry parameter would write into host objects. The resolvable names are exactly
/// xa-host-export-names-for (the (export ...) set, else every non-def- function, minus imported-module functions with
/// unique params, which the host cannot resolve), so reject unique params on the remaining names.
pub fn xa_check_jit_export_uniq(mod_: Val) -> Val {
    let _ok = xa_jit_export_uniq_loop(xa_host_export_names_for(mod_), xa_cmod_utbl(mod_));
    mod_
}

/// Emit `(name-ptr, closure-ptr, arity)` triples for `xa_exports_table` without a trailing terminator.
pub fn xa_emit_data_exports_body(names: Val, mod_: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let arity = nth(1, frec);
        let clbl = xa_clo_lbl_of(fid, fname, mod_);
        let elbl = xa_obj_sym("xen_", fid, mod_);
        xa_asm(
            acc,
            quad_label(elbl),
            quad_label(clbl),
            quad_data(arity),
            xa_emit_data_exports_body(tail(names), mod_)
        )
    }
}

/// Emit the three-qword zero terminator closing an exports or profiling table.
pub fn xa_emit_exports_term_onto(acc: Val) -> Val {
    xa_asm(acc, quad_data(0), quad_data(0), quad_data(0))
}

/// Emit the 24-byte exports terminator carrying the compact 16B `BTBL2` sentinel (`1112817987`) in its second qword.
// local
fn xa_emit_exports_btbl2_term_onto(acc: Val) -> Val {
    xa_asm(acc, quad_data(0), quad_data(1112817987), quad_data(0))
}

/// Emit compact 16-byte `(name-ptr, fn-start)` `BTBL2` entries for every function in `names` (no `xclo_*` needed).
// local
fn xa_emit_data_btbl2_body(names: Val, mod_: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let flbl = xa_fn_lbl_of(fid, fname, mod_);
        let elbl = xa_obj_sym("xen_", fid, mod_);
        xa_asm(acc, quad_label(elbl), quad_label(flbl), xa_emit_data_btbl2_body(tail(names), mod_))
    }
}

/// Emit compact 16-byte `BTBL2` entries for lifted lambdas in forward `xcmdata` (reading `flbl` directly from each
/// `(label clbl) (quad-data 10272) (quad-label flbl)` record), optionally filtered by `xen-set`.
// local
fn xa_emit_data_lam_btbl2_fwd(xs: Val, mod_: Val, xen_set: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let it = head(xs);
        let r1 = tail(xs);
        if (pairp(it) && (head(it) == 0) && pairp(tail(it)) && stringp(nth(1, it))) {
            let clbl = nth(1, it);
            if (clbl == "xa_bt_top_bar_mark") {
                xa_asm(
                    acc,
                    quad_data(1),
                    quad_label("xa_bt_top_bar"),
                    xa_emit_data_lam_btbl2_fwd(r1, mod_, xen_set)
                )
            } else {
                let fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod_));
                if ((!fid.is_none()) &&
                    pairp(r1) &&
                    pairp(tail(r1)) &&
                    pairp(head(r1)) &&
                    (head(head(r1)) == 46) &&
                    (nth(1, head(r1)) == 10272) &&
                    pairp(head(tail(r1))) &&
                    (head(head(tail(r1))) == 47) &&
                    stringp(nth(1, head(tail(r1))))) {
                    let elbl = xa_obj_sym("xen_", fid, mod_);
                    let flbl = nth(1, head(tail(r1)));
                    if ((!xen_set.is_none()) && (!(al_truthy(&(xa_sb_has_p(elbl, xen_set)))))) {
                        xa_emit_data_lam_btbl2_fwd(r1, mod_, xen_set, acc)
                    } else {
                        xa_asm(acc, quad_label(elbl), quad_label(flbl), xa_emit_data_lam_btbl2_fwd(r1, mod_, xen_set))
                    }
                } else {
                    xa_emit_data_lam_btbl2_fwd(r1, mod_, xen_set, acc)
                }
            }
        } else {
            xa_emit_data_lam_btbl2_fwd(r1, mod_, xen_set, acc)
        }
    }
}

/// Emit the 16-byte zero terminator closing a compact `BTBL2` table.
// local
fn xa_emit_btbl2_end_onto(acc: Val) -> Val {
    xa_asm(acc, quad_data(0), quad_data(0))
}

/// Build string-set map from list of names `xs`.
// local
fn xa_str_list_to_sb(xs: Val, m: Val) -> Val {
    if xs.is_none() {
        m
    } else {
        xa_str_list_to_sb(tail(xs), xa_sb_put(head(xs), true, m))
    }
}

/// Emit the 24-byte exports terminator carrying the in-bounds `BTBL` sentinel (`1112817986`) in its second qword.
pub fn xa_emit_exports_btbl_term_onto(acc: Val) -> Val {
    xa_asm(acc, quad_data(0), quad_data(1112817986), quad_data(0))
}

/// Parse an unsigned decimal integer from `s` starting at `i` until delimiter byte `end-ch`, returning `nil` on mismatch.
pub fn xa_parse_uint_until(s: Val, i: Val, n: Val, end_ch: Val, acc: Val, got_p: Val) -> Val {
    if (i >= n) {
        None
    } else {
        let c = al_at(s, i);
        if (c == end_ch) {
            if al_truthy(&(got_p)) {
                acc
            } else {
                None
            }
        } else if ((c >= 48) && (c <= 57)) {
            xa_parse_uint_until(s, al_wrap((i + 1)), n, end_ch, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))), true)
        } else {
            None
        }
    }
}

/// Advance `i` past contiguous ASCII decimal digits in `s` up to `n`.
pub fn xa_skip_digits(s: Val, i: Val, n: Val) -> Val {
    if ((i < n) &&
        al_truthy(&({
            let c = al_at(s, i);
            ((c >= 48) && (c <= 57))
        }))) {
        xa_skip_digits(s, al_wrap((i + 1)), n)
    } else {
        i
    }
}

/// Skip an optional parallel-chunk prefix `_c<digits>_` starting at `pos` in `lbl`, returning the index after it.
pub fn xa_skip_chunk_pfx(lbl: Val, pos: Val, n: Val) -> Val {
    if ((al_wrap((n - pos)) >= 4) && al_truthy(&(string_eq_at(lbl, pos, "_c")))) {
        let p = xa_skip_digits(lbl, al_wrap((pos + 2)), n);
        if ((p > al_wrap((pos + 2))) && (p < n) && (al_at(lbl, p) == 95)) {
            al_wrap((p + 1))
        } else {
            pos
        }
    } else {
        pos
    }
}

/// Extract the owning function id encoded in a lifted-lambda closure label (`<objpfx>[_c<k>_]xclo_lam_f<fid>_*`), or `nil`.
pub fn xa_parse_lam_btbl_fid(lbl: Val, objpfx: Val) -> Val {
    let pl = objpfx.len();
    let n = lbl.len();
    if ((n >= al_wrap((pl + 12))) && ((pl == 0) || al_truthy(&(string_eq_at(lbl, 0, objpfx))))) {
        let p = xa_skip_chunk_pfx(lbl, pl, n);
        if ((al_wrap((n - p)) >= 12) && al_truthy(&(string_eq_at(lbl, p, "xclo_lam_f")))) {
            xa_parse_uint_until(lbl, al_wrap((p + 10)), n, 95, 0, None)
        } else {
            None
        }
    } else {
        None
    }
}

/// Emit `BTBL` entries mapping lifted-lambda closure labels to their owning function's name symbol,
/// plus a `name = 0` barrier entry before trailing top-level lambdas in non-XAO builds.
pub fn xa_emit_data_lam_btbl_loop(items: Val, mod_: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        if (pairp(it) && (head(it) == 0) && pairp(tail(it)) && stringp(nth(1, it))) {
            let clbl = nth(1, it);
            if (clbl == "xa_bt_top_bar_mark") {
                xa_asm(
                    acc,
                    quad_data(1),
                    quad_data(0),
                    quad_label("xa_bt_top_bar"),
                    xa_emit_data_lam_btbl_loop(tail(items), mod_)
                )
            } else {
                let fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod_));
                if fid.is_none() {
                    xa_emit_data_lam_btbl_loop(tail(items), mod_, acc)
                } else {
                    let elbl = xa_obj_sym("xen_", fid, mod_);
                    xa_asm(
                        acc,
                        quad_label(elbl),
                        quad_label(clbl),
                        quad_data(0),
                        xa_emit_data_lam_btbl_loop(tail(items), mod_)
                    )
                }
            }
        } else {
            xa_emit_data_lam_btbl_loop(tail(items), mod_, acc)
        }
    }
}

/// Emit `(name-ptr, call-count, cycle-total)` profiling table entries (`xpc_*_c`/`xpc_*_t`) for every module function.
pub fn xa_emit_data_prof_loop(names: Val, mod_: Val, acc: Val) -> Val {
    if names.is_none() {
        xa_emit_exports_term_onto(acc)
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let elbl = xa_obj_sym("xen_", fid, mod_);
        let clbl = xa_cat3("xpc_", fid.to_string(), "_c");
        let tlbl = xa_cat3("xpc_", fid.to_string(), "_t");
        xa_asm(
            acc,
            quad_label(elbl),
            label(clbl),
            quad_data(0),
            label(tlbl),
            quad_data(0),
            xa_emit_data_prof_loop(tail(names), mod_)
        )
    }
}

/// Emit the aligned `xa_prof_table` symbol (empty single-zero word when `--profile` is disabled).
pub fn xa_emit_data_prof_table(mod_: Val, acc: Val) -> Val {
    let b0 = xa_asm(acc, align8());
    let b1 = xa_asm(b0, label("xa_prof_table"));
    if xa_cmod_xcmprof(mod_).is_none() {
        xa_asm(b1, quad_data(0))
    } else {
        xa_emit_data_prof_loop(xa_cmod_xcmfunord(mod_), mod_, b1)
    }
}

/// Read whole literal qword records; a relocation or any other directive ends the run.
pub fn xa_air_pool_qwords(xs: Val, words: Val) -> Val {
    if (pairp(xs) && al_eq(caar(xs), 46) && numberp(head(tail(head(xs))))) {
        xa_air_pool_qwords(tail(xs), cons(head(tail(head(xs))), words))
    } else {
        cons(words, xs)
    }
}

/// Compare full payloads after the first-word lookup: distinct tables can share the same first word.
pub fn xa_air_pool_qwords_find(words: Val, bucket: Val) -> Val {
    if bucket.is_none() {
        None
    } else if (words == caar(bucket)) {
        cdar(bucket)
    } else {
        xa_air_pool_qwords_find(words, tail(bucket))
    }
}

/// Pool large backend-generated numeric constants, leaving addresses, strings, boxed data and mutable globals alone.
/// Both native backends emit an align8/xb*_dr_ label/qword run for an address of an immutable raw data literal.
pub fn xa_air_pool_raw_data_loop(xs: Val, table: Val, aliases: Val, acc: Val) -> Val {
    if xs.is_none() {
        cons(aliases, acc)
    } else {
        let f = head(xs);
        let lab = head(tail(xs));
        let nm = (if al_eq(head(lab), 0) { head(tail(lab)) } else { None });
        let body = tail(tail(xs));
        if (al_eq(head(f), 50) &&
            stringp(nm) &&
            (al_truthy(&(string_eq_at(nm, 0, "xbx_dr_"))) || al_truthy(&(string_eq_at(nm, 0, "xba_dr_")))) &&
            al_eq(caar(body), 46)) {
            let run = xa_air_pool_qwords(body, None);
            let words = head(run);
            let rest = tail(run);
            let acc1 = cons(lab, cons(f, acc));
            if ((xa_list_len(words) >= 16) &&
                (rest.is_none() || al_eq(caar(rest), 50) || al_eq(caar(rest), 0))) {
                let key = head(tail(head(body)));
                let bucket = table.get(key);
                let canon = xa_air_pool_qwords_find(words, bucket);
                if canon.is_none() {
                    xa_air_pool_raw_data_loop(rest, map_put(table, key, cons(cons(words, nm), bucket)), aliases, xa_x64_compact_tc_prefix(body, rest, acc1))
                } else {
                    xa_air_pool_raw_data_loop(rest, table, map_put(aliases, canon, cons(lab, aliases.get(canon))), cons(f, acc))
                }
            } else {
                xa_air_pool_raw_data_loop(rest, table, aliases, xa_x64_compact_tc_prefix(body, rest, acc1))
            }
        } else {
            xa_air_pool_raw_data_loop(tail(xs), table, aliases, cons(f, acc))
        }
    }
}

/// Bind every original relocation target at its canonical payload. Put aliases before the canonical label so the
/// canonical symbol still spans the full record in object symbol tables.
pub fn xa_air_pool_raw_data_aliases(xs: Val, aliases: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let f = head(xs);
        let more = (if al_eq(head(f), 0) { aliases.get(head(tail(f))) } else { None });
        xa_air_pool_raw_data_aliases(tail(xs), aliases, xa_rev_prepend(more, cons(f, acc)))
    }
}

/// Convert reversed data IR to forward order, sharing raw runtime constants without changing code or relocations.
pub fn xa_air_pool_raw_data(xs: Val) -> Val {
    let fwd = reverse(xs);
    let r = xa_air_pool_raw_data_loop(fwd, HashMap::new(), HashMap::new(), None);
    let aliases = head(r);
    if (aliases.len() == 0) {
        fwd
    } else {
        xa_air_pool_raw_data_aliases(tail(r), aliases, None)
    }
}

/// Assemble user data, optionally pooling native constants and appending the native backtrace extension.
/// Build user `.data` with optional constant pooling, compact `BTBL2`, and `live-m` filtering of unreferenced `def-` closures.
pub fn xa_build_user_data_opts_live(mod_: Val, pool_p: Val, btbl_p: Val, live_m: Val) -> Val {
    let rbigs = reverse(xa_cmod_xcmbigord(mod_));
    let rsyms = reverse(xa_cmod_xcmsymord(mod_));
    let exps = xa_host_export_names_for(mod_);
    let exp_m = (if live_m.is_none() { None } else { xa_str_list_to_sb(exps, HashMap::new()) });
    let d0 = xa_asm(None, label("xa_user_globals_start"));
    let d1 = xa_asm(d0, label("xa_const_globals_start"));
    let d2 = xa_emit_data_bigslots(rbigs, mod_, d1);
    let d3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod_)), mod_, d2);
    let d4 = xa_emit_data_symslots(rsyms, mod_, d3);
    let d4b = xa_asm(d4, label("xa_const_globals_end"));
    let d4c = xa_asm(d4b, label("xa_mut_globals_start"));
    let d4d = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod_)), mod_, d4c);
    let d4e = xa_asm(d4d, label("xa_mut_globals_end"));
    let d5 = xa_asm(d4e, label("xa_user_globals_end"));
    let d6 = xa_emit_data_symstrs(rsyms, mod_, d5);
    let d7 = xa_emit_data_bigstrs(rbigs, mod_, d6);
    let d8 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod_)), mod_, d7);
    let d8b = xa_rev_prepend(
        if al_truthy(&(pool_p)) {
            xa_air_pool_raw_data(xa_cmod_xcmdata(mod_))
        } else {
            reverse(xa_cmod_xcmdata(mod_))
        },
        d8
    );
    let d9 = xa_emit_data_fnclos_sel(xa_cmod_xcmfunord(mod_), mod_, exp_m, live_m, d8b);
    let d10 = xa_asm(d9, label("xa_exports_table"));
    let d11 = xa_emit_data_exports_body(exps, mod_, d10);
    let d12 = if al_truthy(&(btbl_p)) {
        xa_emit_data_btbl(mod_, d11)
    } else {
        xa_emit_exports_term_onto(d11)
    };
    let __th_1 = d12;
    let __th_2 = xa_emit_data_prof_table(mod_, __th_1);
    reverse(__th_2)
}

/// Build user `.data` with optional constant pooling and `BTBL2` backtrace table (retains all closures for JIT/legacy).
pub fn xa_build_user_data_opts(mod_: Val, pool_p: Val, btbl_p: Val) -> Val {
    xa_build_user_data_opts_live(mod_, pool_p, btbl_p, None)
}

/// Append compact 16-byte `BTBL2` metadata (`1112817987`) symbolizing native return addresses without requiring `xclo_*`.
pub fn xa_emit_data_btbl(mod_: Val, acc: Val) -> Val {
    let __th_1 = acc;
    let __th_2 = xa_emit_exports_btbl2_term_onto(__th_1);
    let __th_3 = xa_emit_data_btbl2_body(xa_cmod_xcmfunord(mod_), mod_, __th_2);
    let __th_4 = xa_emit_data_lam_btbl2_fwd(reverse(xa_cmod_xcmdata(mod_)), mod_, None, __th_3);
    xa_emit_btbl2_end_onto(__th_4)
}

/// Preserve the original data layout for JIT and other emitters not using the portable AOT constant pool.
pub fn xa_build_user_data(mod_: Val) -> Val {
    xa_build_user_data_opts(mod_, None, true)
}

/// Emit live packed `xen_*` C-strings for labels present in `live-m`.
// local
fn xa_emit_data_fnnames_live(names: Val, mod_: Val, live_m: Val, acc: Val) -> Val {
    if names.is_none() {
        xa_asm(acc, align8())
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let elbl = xa_obj_sym("xen_", head(frec), mod_);
        xa_emit_data_fnnames_live(tail(names), mod_, live_m, if al_truthy(&(xa_sb_has_p(elbl, live_m))) {
            xa_rt_data_packed_cstr(elbl, fname, acc)
        } else {
            acc
        })
    }
}

/// Emit live `xclo_*` closure objects for labels present in `live-m`.
// local
fn xa_emit_data_fnbclos_live(names: Val, mod_: Val, live_m: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let fname = head(names);
        let frec = tail(xa_sb_get(fname, xa_cmod_xcmfuns(mod_)));
        let fid = head(frec);
        let arity = nth(1, frec);
        let flbl = xa_fn_lbl_of(fid, fname, mod_);
        let clbl = xa_clo_lbl_of(fid, fname, mod_);
        xa_emit_data_fnbclos_live(tail(names), mod_, live_m, if al_truthy(&(xa_sb_has_p(clbl, live_m))) {
            xa_rt_data_bclo(clbl, flbl, arity, acc)
        } else {
            acc
        })
    }
}

/// Emit static function name C-strings (`xen_*`, packed) and closures (`xclo_*`) only for labels present in `live-m`.
// local
fn xa_emit_data_fnclos_live(names: Val, mod_: Val, live_m: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        xa_emit_data_fnbclos_live(names, mod_, live_m, xa_emit_data_fnnames_live(names, mod_, live_m, acc))
    }
}

/// Select pooling only for native AOT finalization; code and labels have all been collected at this point.
pub fn xa_build_user_data_pooled(mod_: Val) -> Val {
    xa_build_user_data_opts(mod_, true, true)
}

/// Filter a list of function names to those present in `kept-fns`, preserving order.
// local
fn xa_filter_kept_fnames(names: Val, kept_fns: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        let nm = head(names);
        xa_filter_kept_fnames(tail(names), kept_fns, (if kept_fns.get(nm).is_none() { acc } else { cons(nm, acc) }))
    }
}

/// Build a map of emitted `xen_<fid>` labels for all function names in `names`.
// local
fn xa_build_xen_set(names: Val, mod_: Val, m: Val) -> Val {
    if names.is_none() {
        m
    } else {
        let frec = tail(xa_sb_get(head(names), xa_cmod_xcmfuns(mod_)));
        let elbl = xa_obj_sym("xen_", head(frec), mod_);
        xa_build_xen_set(tail(names), mod_, xa_sb_put(elbl, true, m))
    }
}

/// Emit lifted-lambda `BTBL` entries strictly when their owning `xen_<fid>` symbol exists in `xen-set`.
// local
fn xa_emit_data_lam_btbl_live(items: Val, mod_: Val, xen_set: Val, acc: Val) -> Val {
    if items.is_none() {
        acc
    } else {
        let it = head(items);
        if (pairp(it) && (head(it) == 0) && pairp(tail(it)) && stringp(nth(1, it))) {
            let clbl = nth(1, it);
            if (clbl == "xa_bt_top_bar_mark") {
                xa_asm(
                    acc,
                    quad_data(1),
                    quad_data(0),
                    quad_label("xa_bt_top_bar"),
                    xa_emit_data_lam_btbl_live(tail(items), mod_, xen_set)
                )
            } else {
                let fid = xa_parse_lam_btbl_fid(clbl, xa_cmod_xcmobjpfx(mod_));
                if fid.is_none() {
                    xa_emit_data_lam_btbl_live(tail(items), mod_, xen_set, acc)
                } else {
                    let elbl = xa_obj_sym("xen_", fid, mod_);
                    if (!(al_truthy(&(xa_sb_has_p(elbl, xen_set))))) {
                        xa_emit_data_lam_btbl_live(tail(items), mod_, xen_set, acc)
                    } else {
                        xa_asm(
                            acc,
                            quad_label(elbl),
                            quad_label(clbl),
                            quad_data(0),
                            xa_emit_data_lam_btbl_live(tail(items), mod_, xen_set)
                        )
                    }
                }
            }
        } else {
            xa_emit_data_lam_btbl_live(tail(items), mod_, xen_set, acc)
        }
    }
}

/// Drop dead 7-item `xa-rt-data-bclo` static closure records (`align8, label, qdata 10272, qlabel flbl, ...`)
/// from forward `xcmdata` whose `flbl` was shaken out of `kept-flbls`.
// local
fn xa_filter_xcmdata_bclo_fwd(xs: Val, kept_flbls: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        let e0 = head(xs);
        let r1 = tail(xs);
        let r2 = (if pairp(r1) { tail(r1) } else { None });
        let r3 = (if pairp(r2) { tail(r2) } else { None });
        let r4 = (if pairp(r3) { tail(r3) } else { None });
        let r5 = (if pairp(r4) { tail(r4) } else { None });
        let r6 = (if pairp(r5) { tail(r5) } else { None });
        let drop_p = (
            pairp(r6) &&
            (
                pairp(e0) &&
                (
                    (head(e0) == 50) &&
                    (
                        pairp(head(r1)) &&
                        (
                            (head(head(r1)) == 0) &&
                            (
                                pairp(head(r2)) &&
                                (
                                    (head(head(r2)) == 46) &&
                                    (
                                        (nth(1, head(r2)) == 10272) &&
                                        (
                                            pairp(head(r3)) &&
                                            (
                                                (head(head(r3)) == 47) &&
                                                (stringp(nth(1, head(r3))) && (!(al_truthy(&(xa_sb_has_p(nth(1, head(r3)), kept_flbls))))))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        );
        if al_truthy(&(drop_p)) {
            xa_filter_xcmdata_bclo_fwd(tail(r6), kept_flbls, acc)
        } else {
            xa_filter_xcmdata_bclo_fwd(r1, kept_flbls, cons(e0, acc))
        }
    }
}

/// Filter reversed `xcmdata` to drop dead lambda closure records whose target `flbl` is absent from `kept-flbls`.
pub fn xa_filter_xcmdata_live(xcmdata: Val, kept_flbls: Val) -> Val {
    if kept_flbls.is_none() {
        xcmdata
    } else {
        xa_filter_xcmdata_bclo_fwd(reverse(xcmdata), kept_flbls, None)
    }
}

/// Pooled user data shaking dead functions (`kept-fns`) out of `xen_*`, `xclo_*`, `xa_exports_table`, and `BTBL`,
/// while keeping complete backtrace symbolization for every live function when `xa_exports_table` is referenced.
pub fn xa_build_user_data_shaken_fns(mod_: Val, live_m: Val, kept_fns: Val, kept_flbls: Val) -> Val {
    let xdat = xa_filter_xcmdata_live(xa_cmod_xcmdata(mod_), kept_flbls);
    let mod2 = (if kept_flbls.is_none() { mod_ } else { xa_cmod_upd(mod_, _data, xdat) });
    if (live_m.is_none() || (!(al_truthy(&(xa_sb_has_p("xa_exports_table", live_m)))))) {
        xa_build_user_data_shaken(mod2, live_m)
    } else if kept_fns.is_none() {
        xa_build_user_data_opts(mod2, true, true)
    } else {
        let kept_ord = xa_filter_kept_fnames(xa_cmod_xcmfunord(mod2), kept_fns, None);
        let kept_exps = xa_filter_kept_fnames(xa_host_export_names_for(mod2), kept_fns, None);
        let xen_set = xa_build_xen_set(kept_ord, mod2, HashMap::new());
        let rbigs = reverse(xa_cmod_xcmbigord(mod2));
        let rsyms = reverse(xa_cmod_xcmsymord(mod2));
        let d0 = xa_asm(None, label("xa_user_globals_start"));
        let d1 = xa_asm(d0, label("xa_const_globals_start"));
        let d2 = xa_emit_data_bigslots(rbigs, mod2, d1);
        let d3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod2)), mod2, d2);
        let d4 = xa_emit_data_symslots(rsyms, mod2, d3);
        let d4b = xa_asm(d4, label("xa_const_globals_end"));
        let d4c = xa_asm(d4b, label("xa_mut_globals_start"));
        let d4d = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod2)), mod2, d4c);
        let d4e = xa_asm(d4d, label("xa_mut_globals_end"));
        let d5 = xa_asm(d4e, label("xa_user_globals_end"));
        let d6 = xa_emit_data_symstrs(rsyms, mod2, d5);
        let d7 = xa_emit_data_bigstrs(rbigs, mod2, d6);
        let d8 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod2)), mod2, d7);
        let d8b = xa_rev_prepend(xa_air_pool_raw_data(xdat), d8);
        let exp_m = xa_str_list_to_sb(kept_exps, HashMap::new());
        let d9 = xa_emit_data_fnclos_sel(kept_ord, mod2, exp_m, live_m, d8b);
        let d10 = xa_asm(d9, label("xa_exports_table"));
        let d11 = xa_emit_data_exports_body(kept_exps, mod2, d10);
        let d12 = {
            let __th_1 = d11;
            let __th_2 = xa_emit_exports_btbl2_term_onto(__th_1);
            let __th_3 = xa_emit_data_btbl2_body(kept_ord, mod2, __th_2);
            let __th_4 = xa_emit_data_lam_btbl2_fwd(reverse(xdat), mod2, xen_set, __th_3);
            xa_emit_btbl2_end_onto(__th_4)
        };
        let d13 = if al_truthy(&(xa_sb_has_p("xa_prof_table", live_m))) {
            xa_emit_data_prof_table(mod2, d12)
        } else {
            d12
        };
        reverse(d13)
    }
}

/// Pooled user data shaking dead `xa_exports_table`, `btbl`, `xen_*`, `xclo_*`, and `xa_prof_table` when unreferenced.
pub fn xa_build_user_data_shaken(mod_: Val, live_m: Val) -> Val {
    if (live_m.is_none() || al_truthy(&(xa_sb_has_p("xa_exports_table", live_m)))) {
        xa_build_user_data_opts(mod_, true, true)
    } else {
        let rbigs = reverse(xa_cmod_xcmbigord(mod_));
        let rsyms = reverse(xa_cmod_xcmsymord(mod_));
        let d0 = xa_asm(None, label("xa_user_globals_start"));
        let d1 = xa_asm(d0, label("xa_const_globals_start"));
        let d2 = xa_emit_data_bigslots(rbigs, mod_, d1);
        let d3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod_)), mod_, d2);
        let d4 = xa_emit_data_symslots(rsyms, mod_, d3);
        let d4b = xa_asm(d4, label("xa_const_globals_end"));
        let d4c = xa_asm(d4b, label("xa_mut_globals_start"));
        let d4d = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod_)), mod_, d4c);
        let d4e = xa_asm(d4d, label("xa_mut_globals_end"));
        let d5 = xa_asm(d4e, label("xa_user_globals_end"));
        let d6 = xa_emit_data_symstrs(rsyms, mod_, d5);
        let d7 = xa_emit_data_bigstrs(rbigs, mod_, d6);
        let d8 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod_)), mod_, d7);
        let d8b = xa_rev_prepend(xa_air_pool_raw_data(xa_cmod_xcmdata(mod_)), d8);
        let d9 = xa_emit_data_fnclos_live(xa_cmod_xcmfunord(mod_), mod_, live_m, d8b);
        let d10 = if al_truthy(&(xa_sb_has_p("xa_prof_table", live_m))) {
            xa_emit_data_prof_table(mod_, d9)
        } else {
            d9
        };
        reverse(d10)
    }
}

/// Run either `-O2` or standard `-O1` IR peephole optimization on a function's instruction list.
pub fn xa_peephole_for_mod(insts: Val, mod_: Val) -> Val {
    if al_truthy(&(xa_cmod_o2_p(mod_))) {
        xa_peephole_o2(insts)
    } else {
        xa_peephole(insts)
    }
}

/// Fast-clear the module's code buffer (`car`) without rebuilding the outer `cmod` tuple during parallel chunk compilation.
pub fn xa_par_reset_code(mod_: Val) -> Val {
    cons(None, tail(mod_))
}

/// Extract string-named label definitions and chunk-relative offsets from a compiled instruction sequence.
pub fn xa_par_collect_str_defs(insts: Val, tbl: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        if (head(ins) == 0) {
            let lbl = nth(1, ins);
            if stringp(lbl) {
                let addr = xa_sb_get_val(lbl, tbl);
                if addr.is_none() {
                    xa_par_collect_str_defs(tail(insts), tbl, acc)
                } else {
                    xa_par_collect_str_defs(tail(insts), tbl, cons(cons(lbl, addr), acc))
                }
            } else {
                xa_par_collect_str_defs(tail(insts), tbl, acc)
            }
        } else {
            xa_par_collect_str_defs(tail(insts), tbl, acc)
        }
    }
}

/// Stream one numeric worker function and collect named definitions from its layout events, not a third IR walk.
pub fn xa_par_stream_fn(insts0: Val, sst: Val, sdefs: Val) -> Val {
    let insts = xa_x64_compact_tc_stores(insts0);
    let pos = head(sst);
    let gtbl = nth(1, sst);
    let acc = nth(2, sst);
    let p1 = xa_stream_pass1_align_fn(insts, pos, 0, None, 0);
    if p1.is_none() {
        let out = xa_stream_add_fn_ir(insts, 0, sst);
        cons(out, xa_par_collect_str_defs(insts, nth(1, out), sdefs))
    } else {
        let nlbls = nth(3, p1);
        if (nlbls == 0) {
            cons(vec![head(p1), gtbl, xa_stream_fn_pass2_loop(insts, pos, gtbl, None, None, acc)], sdefs)
        } else {
            let evts = reverse(nth(2, p1));
            let usemap = (nlbls > 8);
            let ltbl = (if al_truthy(&(usemap)) { HashMap::new() } else { None });
            let lay = if al_truthy(&(nth(4, p1))) {
                {
                    let tbla = if al_truthy(&(usemap)) {
                        xa_build_tbla_map(evts, HashMap::new())
                    } else {
                        xa_build_tbla_alist(evts, None)
                    };
                    let rel = xa_relax_fn_events(evts, pos, 0, tbla, usemap, gtbl, ltbl, None);
                    cons(al_wrap((head(rel) + nth(1, p1))), tail(rel))
                }
            } else {
                {
                    let tp = xa_apply_evts_nobr(evts, 0, usemap, gtbl, ltbl);
                    vec![head(p1), head(tp), tail(tp), None]
                }
            };
            let g1 = nth(1, lay);
            let a1 = xa_stream_fn_pass2_loop(insts, pos, g1, nth(2, lay), nth(3, lay), acc);
            cons(vec![head(lay), g1, a1], xa_par_add_event_defs(evts, g1, sdefs))
        }
    }
}

/// Export only named labels, in reverse definition order matching the worker's original IR walk.
pub fn xa_par_add_event_defs(evts: Val, tbl: Val, acc: Val) -> Val {
    if evts.is_none() {
        acc
    } else {
        let ev = head(evts);
        if (pairp(ev) && ((head(ev) & 63) == 0)) {
            let lbl = tail(tail(ev));
            if stringp(lbl) {
                xa_par_add_event_defs(tail(evts), tbl, cons(cons(lbl, tbl.get(lbl)), acc))
            } else {
                xa_par_add_event_defs(tail(evts), tbl, acc)
            }
        } else {
            xa_par_add_event_defs(tail(evts), tbl, acc)
        }
    }
}

/// Pack bytes `[lo, hi)` (`1 <= hi - lo <= 6`) of `s` little-endian into a fixnum code chunk (`len` in bits 56..63).
// local
fn xa_par_pack_str_word(s: Val, lo: Val, hi: Val, shift: Val, acc: Val) -> Val {
    if (lo >= hi) {
        acc
    } else {
        xa_par_pack_str_word(s, al_wrap((lo + 1)), hi, al_wrap((shift + 8)), (acc | al_wrap((al_at(s, lo) << (shift & 63)))))
    }
}

/// Count total packed `i64-vec` words in reversed code accumulator `cacc` with zero allocations.
// local
fn xa_par_count_cacc(cacc: Val, acc: i64) -> i64 {
    if cacc.is_none() {
        acc
    } else {
        let el = head(cacc);
        xa_par_count_cacc(tail(cacc), al_wrap((acc + (if stringp(el) { al_wrap(al_div(al_wrap((el.len() + 5)), 6)) } else { 1 }))))
    }
}

/// Fill `!i64-vec` `out` in reverse from `dst` downward for string bytes `[0, pos)` of `s`, then resume `xa-par-fill-cacc`.
// local
// !unique: out: !i64-vec
fn xa_par_fill_str(s: Val, pos: i64, cacc: Val, rev_idx: i64, dst: i64, out: Vec<i64>, rels_fwd: Val) -> Val {
    if (pos <= 0) {
        xa_par_fill_cacc(cacc, rev_idx, dst, out, rels_fwd)
    } else {
        let k = (if (pos >= 6) { 6 } else { pos });
        let lo = al_wrap((pos - k));
        let w = xa_par_pack_str_word(s, lo, pos, 0, al_wrap((k << 56)));
        xa_par_fill_str(s, lo, cacc, al_wrap((rev_idx + 1)), al_wrap((dst - 1)), i64_vec_set(out, dst, w), rels_fwd)
    }
}

/// Fill `!i64-vec` `out` in place from `dst` downward while collecting indexed relocations in `rels-fwd`.
// local
// !unique: out: !i64-vec
fn xa_par_fill_cacc(cacc: Val, rev_idx: i64, dst: i64, out: Vec<i64>, rels_fwd: Val) -> Val {
    if cacc.is_none() {
        vec![rev_idx, out, rels_fwd]
    } else {
        let el = head(cacc);
        if pairp(el) {
            xa_par_fill_cacc(tail(cacc), al_wrap((rev_idx + 1)), al_wrap((dst - 1)), out, cons(cons(rev_idx, el), rels_fwd))
        } else if stringp(el) {
            xa_par_fill_str(el, el.len(), tail(cacc), rev_idx, dst, out, rels_fwd)
        } else {
            xa_par_fill_cacc(tail(cacc), al_wrap((rev_idx + 1)), al_wrap((dst - 1)), i64_vec_set(out, dst, el), rels_fwd)
        }
    }
}

/// Push every element of proper/improper list `xs` individually onto work stack `stk` (never pushing list spines as calls).
// local
fn xa_air_m4b_push_all(xs: Val, stk: Val) -> Val {
    if xs.is_none() {
        stk
    } else if pairp(xs) {
        xa_air_m4b_push_all(tail(xs), cons(head(xs), stk))
    } else {
        cons(xs, stk)
    }
}

/// Push clause body expressions of a `case` form onto `stk`, skipping constant datum key lists `(car c)`.
// local
fn xa_air_m4b_push_case_bodies(cls: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else {
        let c = head(cls);
        xa_air_m4b_push_case_bodies(tail(cls), (if (pairp(c) && pairp(tail(c))) { xa_air_m4b_push_all(tail(c), stk) } else { stk }))
    }
}

/// True when S-expression stack `stk` contains a non-quoted call `(values ...)` or `(ffi-f64-dot-norm-ptr ...)`.
/// Skips `(quote ...)` data and `(case expr ((keys...) body...) ...)` constant datum key lists.
// local
fn xa_air_m4b_sexp_has_mv_prod_p(stk: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            let hd = head(x);
            let tl = tail(x);
            if al_eq(hd, sym("quote")) {
                xa_air_m4b_sexp_has_mv_prod_p(rem)
            } else if al_eq(hd, sym("case")) {
                xa_air_m4b_sexp_has_mv_prod_p((if pairp(tl) { cons(head(tl), xa_air_m4b_push_case_bodies(tail(tl), rem)) } else { rem }))
            } else if (al_eq(hd, sym("values")) || al_eq(hd, sym("ffi-f64-dot-norm-ptr"))) {
                true
            } else {
                xa_air_m4b_sexp_has_mv_prod_p(cons(hd, xa_air_m4b_push_all(tl, rem)))
            }
        } else {
            xa_air_m4b_sexp_has_mv_prod_p(rem)
        }
    }
}

/// Collect every scanned def `(fname params retcnt caps body ...)` whose `retcnt > 1` or `body` contains `values`/`ffi-f64-dot-norm-ptr`.
// local
fn xa_air_m4b_collect_mv_defs(defs: Val, m: Val) -> Val {
    if defs.is_none() {
        m
    } else {
        let d = head(defs);
        let nm = (nth(0, d)).to_string();
        let rc = nth(2, d);
        let body = nth(4, d);
        xa_air_m4b_collect_mv_defs(tail(defs), if ((numberp(rc) && (rc > 1)) ||
                al_truthy(&(xa_air_m4b_sexp_has_mv_prod_p(xa_air_m4b_push_all(body, None))))) {
            map_put(m, nm, true)
        } else {
            m
        })
    }
}

/// True when S-expression stack `stk` calls any symbol whose string name is in `mv-m`.
// local
fn xa_air_m4b_sexp_calls_mvm_p(stk: Val, mv_m: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if pairp(x) {
            let hd = head(x);
            let tl = tail(x);
            if al_eq(hd, sym("quote")) {
                xa_air_m4b_sexp_calls_mvm_p(rem, mv_m)
            } else if al_eq(hd, sym("case")) {
                xa_air_m4b_sexp_calls_mvm_p((if pairp(tl) { cons(head(tl), xa_air_m4b_push_case_bodies(tail(tl), rem)) } else { rem }), mv_m)
            } else if (symbolp(hd) && mv_m.contains_key(hd.to_string())) {
                true
            } else {
                xa_air_m4b_sexp_calls_mvm_p(cons(hd, xa_air_m4b_push_all(tl, rem)), mv_m)
            }
        } else {
            xa_air_m4b_sexp_calls_mvm_p(rem, mv_m)
        }
    }
}

/// Push every initializer expression from a `let`/`let*`/`letrec` binding list `bs` individually onto `stk`.
// local
fn xa_air_m4b_push_let_inits(bs: Val, stk: Val) -> Val {
    if (!pairp(bs)) {
        stk
    } else {
        let b = head(bs);
        xa_air_m4b_push_let_inits(tail(bs), (if (pairp(b) && pairp(tail(b))) { xa_air_m4b_push_all(tail(b), stk) } else { stk }))
    }
}

/// Push every clause test and body expression of a `cond` form individually onto `stk` (so `(cond (mv-prod) ...)`
/// never misreads a bare symbol clause test as a call head).
// local
fn xa_air_m4b_push_cond_exprs(cls: Val, stk: Val) -> Val {
    if (!pairp(cls)) {
        stk
    } else {
        let c = head(cls);
        xa_air_m4b_push_cond_exprs(tail(cls), (if pairp(c) { xa_air_m4b_push_all(c, stk) } else { cons(c, stk) }))
    }
}

/// True when any symbol in `m0` escapes in non-call-head position OR any `(lambda ...)` contains an MV producer.
/// Failing closed when an MV producer can escape as a closure guarantees no `funcall`/`apply` can invoke an MV producer.
// local
fn xa_air_m4b_sexp_mv_esc_p(stk: Val, m0: Val) -> bool {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            if m0.contains_key(x.to_string()) {
                true
            } else {
                xa_air_m4b_sexp_mv_esc_p(rem, m0)
            }
        } else if pairp(x) {
            let hd = head(x);
            let tl = tail(x);
            if al_eq(hd, sym("quote")) {
                xa_air_m4b_sexp_mv_esc_p(rem, m0)
            } else if al_eq(hd, sym("cond")) {
                xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_cond_exprs(tl, rem), m0)
            } else if (al_eq(hd, sym("case")) || al_eq(hd, sym("match"))) {
                xa_air_m4b_sexp_mv_esc_p((if pairp(tl) { cons(head(tl), xa_air_m4b_push_case_bodies(tail(tl), rem)) } else { rem }), m0)
            } else if al_eq(hd, sym("lambda")) {
                let lb = (if pairp(tl) { tail(tl) } else { None });
                if al_truthy(&(xa_air_m4b_sexp_has_mv_prod_p(xa_air_m4b_push_all(lb, None)))) {
                    true
                } else {
                    xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_all(lb, rem), m0)
                }
            } else if (al_eq(hd, sym("let")) || al_eq(hd, sym("let*")) || al_eq(hd, sym("letrec"))) {
                let s1 = (if pairp(tl) { xa_air_m4b_push_all(tail(tl), rem) } else { rem });
                let bs = (if pairp(tl) { head(tl) } else { None });
                xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_let_inits(bs, s1), m0)
            } else if (al_eq(hd, sym("bind")) ||
                al_eq(hd, sym("mv-let")) ||
                al_eq(hd, sym("mv-bind")) ||
                al_eq(hd, sym("multiple-value-bind"))) {
                xa_air_m4b_sexp_mv_esc_p((if (pairp(tl) && pairp(tail(tl))) { xa_air_m4b_push_all(tail(tl), rem) } else { rem }), m0)
            } else if symbolp(hd) {
                xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_all(tl, rem), m0)
            } else {
                xa_air_m4b_sexp_mv_esc_p(cons(hd, xa_air_m4b_push_all(tl, rem)), m0)
            }
        } else {
            xa_air_m4b_sexp_mv_esc_p(rem, m0)
        }
    }
}

/// True when any def in `defs` escapes an MV producer from `m0` as a value or contains a multi-value `lambda`.
// local
fn xa_air_m4b_defs_mv_esc_p(defs: Val, m0: Val) -> bool {
    if defs.is_none() {
        None
    } else if al_truthy(&(xa_air_m4b_sexp_mv_esc_p(xa_air_m4b_push_all(nth(4, head(defs)), None), m0))) {
        true
    } else {
        xa_air_m4b_defs_mv_esc_p(tail(defs), m0)
    }
}

/// Return the last element of a non-empty list `xs`.
// local
fn xa_air_m4b_last_expr(xs: Val) -> Val {
    if (xs.is_none() || tail(xs).is_none()) {
        head(xs)
    } else {
        xa_air_m4b_last_expr(tail(xs))
    }
}

/// Push tail expressions of `cond`/`case`/`match` clause list `cls` onto `stk` (`cond-p`: 1-elem `(test)` is tail).
// local
fn xa_air_m4b_push_clause_tails(cls: Val, cond_p: Val, stk: Val) -> Val {
    if cls.is_none() {
        stk
    } else {
        let c = head(cls);
        xa_air_m4b_push_clause_tails(tail(cls), cond_p, (if (!pairp(c)) { stk } else { (if pairp(tail(c)) { cons(xa_air_m4b_last_expr(tail(c)), stk) } else { (if al_truthy(&(cond_p)) { cons(head(c), stk) } else { stk }) }) }))
    }
}

/// Collect every direct callee symbol reachable in tail position of expressions on `stk` into `m`.
/// Any indirect/closure tailcall (`funcall`/`apply`/`lambda`/non-symbol) sets `'__indirect__` so BFS fails closed.
// local
fn xa_air_m4b_tail_callees(stk: Val, m: Val) -> Val {
    if stk.is_none() {
        m
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xa_air_m4b_tail_callees(rem, m)
        } else {
            let hd = head(x);
            let tl = tail(x);
            if al_eq(hd, sym("quote")) {
                xa_air_m4b_tail_callees(rem, m)
            } else if al_eq(hd, sym("if")) {
                let s1 = (if (pairp(tl) && pairp(tail(tl))) { cons(nth(1, tl), rem) } else { rem });
                let s2 = if (pairp(tl) && pairp(tail(tl)) && pairp(tail(tail(tl)))) {
                    cons(nth(2, tl), s1)
                } else {
                    s1
                };
                xa_air_m4b_tail_callees(s2, m)
            } else if (al_eq(hd, sym("progn")) ||
                al_eq(hd, sym("begin")) ||
                al_eq(hd, sym("with-arena")) ||
                al_eq(hd, sym("catch-return")) ||
                al_eq(hd, sym("and")) ||
                al_eq(hd, sym("or"))) {
                xa_air_m4b_tail_callees((if pairp(tl) { cons(xa_air_m4b_last_expr(tl), rem) } else { rem }), m)
            } else if (al_eq(hd, sym("let")) ||
                al_eq(hd, sym("let*")) ||
                al_eq(hd, sym("letrec")) ||
                al_eq(hd, sym("when")) ||
                al_eq(hd, sym("unless")) ||
                al_eq(hd, sym("with-caps"))) {
                xa_air_m4b_tail_callees((if (pairp(tl) && pairp(tail(tl))) { cons(xa_air_m4b_last_expr(tail(tl)), rem) } else { rem }), m)
            } else if (al_eq(hd, sym("bind")) ||
                al_eq(hd, sym("mv-let")) ||
                al_eq(hd, sym("mv-bind")) ||
                al_eq(hd, sym("multiple-value-bind"))) {
                xa_air_m4b_tail_callees(if (pairp(tl) && pairp(tail(tl)) && pairp(tail(tail(tl)))) {
                    cons(xa_air_m4b_last_expr(tail(tail(tl))), rem)
                } else {
                    rem
                }, m)
            } else if al_eq(hd, sym("cond")) {
                xa_air_m4b_tail_callees(xa_air_m4b_push_clause_tails(tl, true, rem), m)
            } else if (al_eq(hd, sym("case")) || al_eq(hd, sym("match"))) {
                xa_air_m4b_tail_callees((if pairp(tl) { xa_air_m4b_push_clause_tails(tail(tl), None, rem) } else { rem }), m)
            } else if al_eq(hd, sym("values")) {
                xa_air_m4b_tail_callees(rem, m)
            } else if (al_eq(hd, sym("funcall")) || al_eq(hd, sym("apply")) || al_eq(hd, sym("lambda"))) {
                xa_air_m4b_tail_callees(rem, map_put(m, sym("__indirect__"), true))
            } else if symbolp(hd) {
                xa_air_m4b_tail_callees(rem, map_put(m, hd.to_string(), true))
            } else {
                xa_air_m4b_tail_callees(rem, map_put(m, sym("__indirect__"), true))
            }
        }
    }
}

/// True when `nm` is a verified non-closure builtin/inline primitive safe in tail position (never an indirect jump).
// local
fn xa_air_m4b_safe_tail_bi_p(nm: String, rt_m: Val) -> bool {
    let bi = xa_air_l_rt_builtin(nm);
    al_or(
        if pairp(bi) {
            {
                let rtn = nth(2, bi);
                al_or(xa_be_x64_peep_rt_sv_p(rtn), || rt_m.contains_key(rtn))
            }
        } else {
            None
        },
        || (
            (nm == "cons") ||
            (
                (nm == "car") ||
                (
                    (nm == "cdr") ||
                    (
                        (nm == "list") ||
                        (
                            (nm == "vec") ||
                            (
                                (nm == "null") ||
                                (
                                    (nm == "not") ||
                                    (
                                        (nm == "eq") ||
                                        (
                                            (nm == "equal") ||
                                            (
                                                (nm == "error") ||
                                                (
                                                    (nm == "+") ||
                                                    (
                                                        (nm == "-") ||
                                                        (
                                                            (nm == "*") ||
                                                            (
                                                                (nm == "/") ||
                                                                (
                                                                    (nm == "mod") ||
                                                                    (
                                                                        (nm == "=") ||
                                                                        (
                                                                            (nm == "<") ||
                                                                            (
                                                                                (nm == ">") ||
                                                                                (
                                                                                    (nm == "<=") ||
                                                                                    (
                                                                                        (nm == ">=") ||
                                                                                        (
                                                                                            (nm == "fx+") ||
                                                                                            (
                                                                                                (nm == "fx-") ||
                                                                                                (
                                                                                                    (nm == "fx*") ||
                                                                                                    (
                                                                                                        (nm == "fx/") ||
                                                                                                        (
                                                                                                            (nm == "fxmod") ||
                                                                                                            (
                                                                                                                (nm == "fx=") ||
                                                                                                                (
                                                                                                                    (nm == "fx<") ||
                                                                                                                    (
                                                                                                                        (nm == "fx>") ||
                                                                                                                        (
                                                                                                                            (nm == "fx<=") ||
                                                                                                                            (
                                                                                                                                (nm == "fx>=") ||
                                                                                                                                (
                                                                                                                                    (nm == "f64") ||
                                                                                                                                    (
                                                                                                                                        (nm == "f64+") ||
                                                                                                                                        (
                                                                                                                                            (nm == "f64-") ||
                                                                                                                                            (
                                                                                                                                                (nm == "f64*") ||
                                                                                                                                                (
                                                                                                                                                    (nm == "f64/") ||
                                                                                                                                                    (
                                                                                                                                                        (nm == "f64=") ||
                                                                                                                                                        (
                                                                                                                                                            (nm == "f64<") ||
                                                                                                                                                            (
                                                                                                                                                                (nm == "f64>") ||
                                                                                                                                                                (
                                                                                                                                                                    (nm == "f64<=") ||
                                                                                                                                                                    (
                                                                                                                                                                        (nm == "f64>=") ||
                                                                                                                                                                        (
                                                                                                                                                                            (nm == "f64p") ||
                                                                                                                                                                            (
                                                                                                                                                                                (nm == "pairp") ||
                                                                                                                                                                                (
                                                                                                                                                                                    (nm == "symbolp") ||
                                                                                                                                                                                    (
                                                                                                                                                                                        (nm == "stringp") ||
                                                                                                                                                                                        (
                                                                                                                                                                                            (nm == "numberp") ||
                                                                                                                                                                                            (
                                                                                                                                                                                                (nm == "vecp") ||
                                                                                                                                                                                                (
                                                                                                                                                                                                    (nm == "int") ||
                                                                                                                                                                                                    (
                                                                                                                                                                                                        (nm == "str") ||
                                                                                                                                                                                                        (
                                                                                                                                                                                                            (nm == "sym") ||
                                                                                                                                                                                                            (
                                                                                                                                                                                                                (nm == "sub") ||
                                                                                                                                                                                                                (
                                                                                                                                                                                                                    (nm == "cat") ||
                                                                                                                                                                                                                    (
                                                                                                                                                                                                                        (nm == "len") ||
                                                                                                                                                                                                                        (
                                                                                                                                                                                                                            (nm == "at") ||
                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                (nm == "put") ||
                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                    (nm == "get") ||
                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                        (nm == "has") ||
                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                            (nm == "nth") ||
                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                (nm == "reverse") ||
                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                    (nm == "string-join") ||
                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                        (nm == "string-append") ||
                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                            (nm == "string-ref") ||
                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                (nm == "char-code-at") ||
                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                    (nm == "vec-ref") ||
                                                                                                                                                                                                                                                                    (
                                                                                                                                                                                                                                                                        (nm == "vec-len") ||
                                                                                                                                                                                                                                                                        (
                                                                                                                                                                                                                                                                            (nm == "vec-set") ||
                                                                                                                                                                                                                                                                            (
                                                                                                                                                                                                                                                                                (nm == "i64-vec-ref") ||
                                                                                                                                                                                                                                                                                (
                                                                                                                                                                                                                                                                                    (nm == "i32-vec-ref") ||
                                                                                                                                                                                                                                                                                    ((nm == "u8-vec-ref") || ((nm == "f64-vec-ref") || (nm == "f32-vec-ref")))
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
}

/// Extract a bound variable name string from a parameter/binding entry (`sym` or `(sym type ...)`), else `nil`.
// local
fn xa_air_m4b_bvar_name(b: Val) -> Val {
    if stringp(b) {
        b
    } else if symbolp(b) {
        b.to_string()
    } else if (pairp(b) && stringp(head(b))) {
        head(b)
    } else if (pairp(b) && symbolp(head(b))) {
        head(b).to_string()
    } else {
        None
    }
}

/// Add every variable name in parameter/binding list `xs` into `m`.
// local
fn xa_air_m4b_add_bvars(xs: Val, m: Val) -> Val {
    if (!pairp(xs)) {
        m
    } else {
        let vn = xa_air_m4b_bvar_name(head(xs));
        xa_air_m4b_add_bvars(tail(xs), (if vn.is_none() { m } else { map_put(m, vn, true) }))
    }
}

/// Conservatively collect every lexically bound variable name across `stk` into `m` so shadowed tail calls fail closed.
// local
fn xa_air_m4b_collect_bvars(stk: Val, m: Val) -> Val {
    if stk.is_none() {
        m
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (!pairp(x)) {
            xa_air_m4b_collect_bvars(rem, m)
        } else {
            let hd = head(x);
            let tl = tail(x);
            if al_eq(hd, sym("quote")) {
                xa_air_m4b_collect_bvars(rem, m)
            } else if (al_eq(hd, sym("let")) ||
                al_eq(hd, sym("let*")) ||
                al_eq(hd, sym("letrec")) ||
                al_eq(hd, sym("bind")) ||
                al_eq(hd, sym("mv-let")) ||
                al_eq(hd, sym("mv-bind")) ||
                al_eq(hd, sym("multiple-value-bind")) ||
                al_eq(hd, sym("lambda"))) {
                let m1 = (if pairp(tl) { xa_air_m4b_add_bvars(head(tl), m) } else { m });
                xa_air_m4b_collect_bvars(xa_air_m4b_push_all(tl, rem), m1)
            } else {
                xa_air_m4b_collect_bvars(cons(hd, xa_air_m4b_push_all(tl, rem)), m)
            }
        }
    }
}

/// True when every symbol in `ks` is unshadowed by `bvars` and is a known module def in `bmap` or verified builtin.
// local
fn xa_air_m4b_tcs_known_p(ks: Val, bmap: Val, rt_m: Val, bvars: Val) -> bool {
    if ks.is_none() {
        true
    } else if bvars.contains_key(head(ks)) {
        None
    } else if (bmap.contains_key(head(ks)) || al_truthy(&(xa_air_m4b_safe_tail_bi_p(head(ks), rt_m)))) {
        xa_air_m4b_tcs_known_p(tail(ks), bmap, rt_m, bvars)
    } else {
        None
    }
}

/// Build `(name -> (params . body))` lookup map for scanned def list `defs`.
// local
fn xa_air_m4b_def_body_map(defs: Val, m: Val) -> Val {
    if defs.is_none() {
        m
    } else {
        let d = head(defs);
        xa_air_m4b_def_body_map(tail(defs), map_put(m, (nth(0, d)).to_string(), cons(nth(1, d), nth(4, d))))
    }
}

/// Add every def in `defs` that calls any function in `mv-prod` into `acc` (seed for forward tailcall closure).
// local
fn xa_air_m4b_seed_mv_callers(defs: Val, mv_prod: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let d = head(defs);
        let nm = (nth(0, d)).to_string();
        let body = nth(4, d);
        xa_air_m4b_seed_mv_callers(tail(defs), mv_prod, if (mv_prod.contains_key(nm) ||
                al_truthy(&(xa_air_m4b_sexp_calls_mvm_p(xa_air_m4b_push_all(body, None), mv_prod)))) {
            map_put(acc, nm, true)
        } else {
            acc
        })
    }
}

/// Forward-only BFS tailcall closure from worklist `wl` over `bmap`: fails closed (`nil`) on indirect/shadowed/unknown calls.
// local
fn xa_air_m4b_tail_bfs(wl: Val, bmap: Val, rt_m: Val, excl: Val) -> Val {
    if wl.is_none() {
        excl
    } else {
        let nm = head(wl);
        let rem = tail(wl);
        let ent = bmap.get(nm);
        if ent.is_none() {
            xa_air_m4b_tail_bfs(rem, bmap, rt_m, excl)
        } else {
            let body = tail(ent);
            let bvars = xa_air_m4b_collect_bvars(xa_air_m4b_push_all(body, None), xa_air_m4b_add_bvars(head(ent), HashMap::new()));
            let tcs = xa_air_m4b_tail_callees((if pairp(body) { vec![xa_air_m4b_last_expr(body)] } else { None }), HashMap::new());
            let ks = map_keys(tcs);
            if (tcs.contains_key(sym("__indirect__")) ||
                (!(al_truthy(&(xa_air_m4b_tcs_known_p(ks, bmap, rt_m, bvars)))))) {
                None
            } else {
                let r = xa_air_m4b_tail_bfs_add(ks, bmap, excl, rem);
                xa_air_m4b_tail_bfs(tail(r), bmap, rt_m, head(r))
            }
        }
    }
}

/// Insert unseen module-def tail-callee names `ks` into `(excl . wl)`.
// local
fn xa_air_m4b_tail_bfs_add(ks: Val, bmap: Val, excl: Val, wl: Val) -> Val {
    if ks.is_none() {
        cons(excl, wl)
    } else {
        let k = head(ks);
        if (excl.contains_key(k) || (!bmap.contains_key(k))) {
            xa_air_m4b_tail_bfs_add(tail(ks), bmap, excl, wl)
        } else {
            xa_air_m4b_tail_bfs_add(tail(ks), bmap, map_put(excl, k, true), cons(k, wl))
        }
    }
}

/// Build `(excl-m . rt-m)` context for closed-world standalone ELF `"sv-clean-x64"` tagging, failing closed (`nil`)
/// whenever any MV producer escapes as a closure, any `lambda` produces MV, or any MV caller reaches an indirect,
/// lexically shadowed, or unknown tailcall.
pub fn xa_air_m4b_build_mv_excl_map(defs: Val, top_defs: Val) -> Val {
    let m0 = xa_air_m4b_collect_mv_defs(top_defs, xa_air_m4b_collect_mv_defs(defs, HashMap::new()));
    let rt_m = xa_air_ipa_svnm_x64_rt_map();
    if (m0.len() == 0) {
        cons(m0, rt_m)
    } else if (al_truthy(&(xa_air_m4b_defs_mv_esc_p(defs, m0))) ||
        al_truthy(&(xa_air_m4b_defs_mv_esc_p(top_defs, m0)))) {
        None
    } else {
        let m1 = xa_air_m4b_seed_mv_callers(top_defs, m0, xa_air_m4b_seed_mv_callers(defs, m0, m0));
        let bmap = xa_air_m4b_def_body_map(top_defs, xa_air_m4b_def_body_map(defs, HashMap::new()));
        let closed = xa_air_m4b_tail_bfs(map_keys(m1), bmap, rt_m, m1);
        if closed.is_none() {
            None
        } else {
            cons(closed, rt_m)
        }
    }
}

