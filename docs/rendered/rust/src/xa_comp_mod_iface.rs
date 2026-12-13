// [Alien pure view (rust) | 254 fns, 0 structs | 32 effectful]
// effects: sys-exec=2, xa-jit-call=1, io=5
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Emit the stdlib runtime-bridge hook trampolines (`xfn___xa_*` -> `xfn:xa-std-*`) for an x86-64 AIR XAO unit
/// when forced (the `std_` module) or when the unit itself defines `xa-std-parse-lisp`.
pub fn xa_xao_opt_hooks_air_x64(local_set: Val, force_2: Val) -> Val {
    if (!(al_truthy(&(force_2)) || (!((xa_sb_get("xa-std-parse-lisp", local_set)).is_none())))) {
        None
    } else {
        reverse(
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
    }
}

/// Read `-O2` or `--O2` after the compiler's `--` delimiter (nil in Stage-0 where sys-argv is unavailable).
pub fn xa_cli_o2_loop(av: Val) -> Val {
    if av.is_none() {
        None
    } else if ((head(av) == "-O2") || (head(av) == "--O2")) {
        true
    } else {
        xa_cli_o2_loop(tail(av))
    }
}

/// True when `-O2` or `--O2` was passed after `--` to the native compiler process.
// !caps: (!io !try)
pub fn xa_cli_o2_p() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
        xa_cli_o2_loop(xa_obj_cli_after_dd(tail(al_at(r, 1))))
    } else {
        None
    }
}

/// Scan post-`--` driver flags for `--acr` (preemptive) or `--acr-coop` (cooperative), returning `'acr`, `'acr-coop`, or `nil`.
pub fn xa_cli_acr_loop(av: Val, mode: Val) -> Val {
    if av.is_none() {
        mode
    } else if (head(av) == "--acr-coop") {
        xa_cli_acr_loop(tail(av), sym("acr-coop"))
    } else if (head(av) == "--acr") {
        xa_cli_acr_loop(tail(av), (if al_eq(mode, sym("acr-coop")) { mode } else { sym("acr") }))
    } else {
        xa_cli_acr_loop(tail(av), mode)
    }
}

/// Read the opt-in ACR mode (`'acr`, `'acr-coop`, or `nil`) after `--` (nil in Stage-0 where sys-argv is unavailable).
// !caps: (!io !try)
pub fn xa_cli_acr_mode() -> Val {
    let r = xa_try(
        (|| {
            sys_argv()
        })
    );
    if (al_eq(al_at(r, 0), sym("ok")) && pairp(al_at(r, 1))) {
        xa_cli_acr_loop(xa_obj_cli_after_dd(tail(al_at(r, 1))), None)
    } else {
        None
    }
}

/// Build `n` synthetic `val` parameter specs `((p0 val) ...)` and populate `valtbl`/`valord` for an external AIR stub.
pub fn xa_xao_acr_stub_params(i: Val, n: Val, ps: Val, vt: Val, vo: Val) -> Val {
    if (i >= n) {
        vec![reverse(ps), vt, reverse(vo)]
    } else {
        let pnm = concat("xp", i.to_string());
        xa_xao_acr_stub_params(al_wrap((i + 1)), n, cons(vec![pnm, "val"], ps), map_put(vt, pnm, vec!["val", "param"]), cons(pnm, vo))
    }
}

/// Build `n` `"val"` return type names and matching `(imm-nil)` return operands for an external AIR stub.
pub fn xa_xao_acr_stub_rets(n: Val, tys: Val, ops: Val) -> Val {
    if (n <= 0) {
        cons(tys, ops)
    } else {
        xa_xao_acr_stub_rets(al_wrap((n - 1)), cons("val", tys), cons(vec![sym("imm-nil")], ops))
    }
}

/// Construct one synthetic 1-block `air-fn` stub matching an `ext-sigs` entry `(arity retcnt capmask)` so
/// `xa-acr-audit-and-rewrite-mod` can verify sibling calls/closures and validate cross-unit ACR hook stubs.
pub fn xa_xao_acr_stub_fn(nm: Val, sig: Val) -> Val {
    let ar = nth(0, sig);
    let rc = nth(1, sig);
    let cmask = nth(2, sig);
    let pr = xa_xao_acr_stub_params(0, ar, None, HashMap::new(), None);
    let nret = (if (rc < 0) { 8 } else { (if (rc > 1) { rc } else { 1 }) });
    let rr = xa_xao_acr_stub_rets(nret, None, None);
    let attrs = (if (rc < 0) { vec!["var-results"] } else { None });
    let blk = xa_air_mk_blk(0, "entry", nth(0, pr), vec![], xa_air_mk_term("ret", tail(rr), None, None), None);
    xa_air_mk_fn(
        nm,
        nth(0, pr),
        head(rr),
        0,
        cmask,
        vec![blk],
        nth(1, pr),
        nth(2, pr),
        map_put(HashMap::new(), "entry", 0),
        attrs
    )
}

/// Convert every entry of `ext-sigs` into a temporary trailing stub `air-fn` for ACR auditing/verification.
pub fn xa_xao_acr_ext_stubs(ks: Val, ext_sigs: Val, acc: Val) -> Val {
    if ks.is_none() {
        reverse(acc)
    } else {
        let k = head(ks);
        xa_xao_acr_ext_stubs(tail(ks), ext_sigs, cons(xa_xao_acr_stub_fn(k, ext_sigs.get(k)), acc))
    }
}

/// Keep the first `n` elements of `xs` in order.
pub fn xa_xao_take_n(xs: Val, n: Val, acc: Val) -> Val {
    if ((n <= 0) || xs.is_none()) {
        reverse(acc)
    } else {
        xa_xao_take_n(tail(xs), al_wrap((n - 1)), cons(head(xs), acc))
    }
}

/// Run ACR auditing, actor/hook rewriting, FFI pointer rematerialization, and preemption-poll insertion on an XAO AIR-L
/// module, using temporary stubs for `ext-sigs` during `xa-acr-audit-and-rewrite-mod` and restoring conservative external
/// call effects afterwards.
pub fn xa_xao_acr_rewrite_lmod(lmod: Val, cmod0b: Val, ext_sigs: Val, preempt_p: Val) -> Val {
    if al_truthy(&(xa_air_rt_mod_uses_jit_p(lmod))) {
        panic!("{}", "acr-compile: JIT-host compilation is not supported by the ACR runtime");
    } else {
        let real_fns = xa_air_mod_funcs(lmod);
        let n_real = xa_list_len(real_fns);
        let stubs = if ext_sigs.is_none() {
            None
        } else {
            xa_xao_acr_ext_stubs(map_keys(ext_sigs), ext_sigs, None)
        };
        let lmod_ext = if stubs.is_none() {
            lmod
        } else {
            xa_air_mk_mod(
                xa_air_mod_name(lmod),
                xa_air_mod_data(lmod),
                xa_append_fast(real_fns, stubs),
                xa_air_mod_attrs(lmod)
            )
        };
        let bclo0 = xa_air_rt_collect_bclo_refs(lmod, cmod0b);
        let pr = xa_acr_audit_and_rewrite_mod(lmod_ext, cmod0b, bclo0, preempt_p);
        let lmod1 = nth(0, pr);
        if stubs.is_none() {
            lmod1
        } else {
            let kept = xa_xao_take_n(xa_air_mod_funcs(lmod1), n_real, None);
            let fixed = xa_air_l_fix_effects_opts(kept, None);
            xa_air_mk_mod(xa_air_mod_name(lmod1), xa_air_mod_data(lmod1), fixed, xa_air_mod_attrs(lmod1))
        }
    }
}

/// Conservative stack-frame byte bound for one normalized x86-64 function IR list (matching `xa-acr-c-frame-bytes`).
pub fn xa_xao_acr_frame_bytes(ir_list: Val, acc: Val) -> Val {
    if ir_list.is_none() {
        acc
    } else {
        let ins = head(ir_list);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let add = (if ((op == 18) || (op == 20)) { 8 } else { (if (op == 12) { {
            let k = nth(2, ins);
            if ((nth(1, ins) == 4) && numberp(k) && (k > 0)) {
                k
            } else {
                0
            }
        } } else { (if (op == 11) { {
            let k = nth(2, ins);
            if ((nth(1, ins) == 4) && numberp(k) && (k < 0)) {
                (0 - k)
            } else {
                0
            }
        } } else { (if (op == 14) { {
            let k = nth(3, ins);
            if ((nth(1, ins) == 4) && (nth(2, ins) == 4) && numberp(k) && (k < 0)) {
                (0 - k)
            } else {
                0
            }
        } } else { (if (op == 31) { (if (nth(1, ins) == 4) { 16 } else { 0 }) } else { 0 }) }) }) }) });
        xa_xao_acr_frame_bytes(tail(ir_list), (acc + add))
    }
}

/// Prefix `.Lacr_p_` / `.Lacr_pr_` inline poll labels with `objid` so they stay unit-local and never collide on COMDAT.
pub fn xa_xao_acr_loc_lbl(s: Val, objid: Val) -> Val {
    if (!stringp(s)) {
        s
    } else if ((s.len() >= 8) &&
        ((&s[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ".Lacr_p_")) {
        concat(objid, concat("xap_", (&s[8..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    } else if ((s.len() >= 9) &&
        ((&s[0..9] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == ".Lacr_pr_")) {
        concat(objid, concat("xapr_", (&s[9..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)))
    } else {
        s
    }
}

/// Rewrite `.Lacr_p_*` / `.Lacr_pr_*` labels inside one compiled x86-64 function IR list to unit-local `objid`-prefixed names.
pub fn xa_xao_acr_loc_ir(xs: Val, objid: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let ins = head(xs);
        let op = (if pairp(ins) { head(ins) } else { -1 });
        let nins = (if ((op == 0) || (op == 7) || (op == 8)) { vec![op, xa_xao_acr_loc_lbl(nth(1, ins), objid)] } else { (if ((op == 5) || (op == 6)) { vec![op, nth(1, ins), xa_xao_acr_loc_lbl(nth(2, ins), objid)] } else { ins }) });
        xa_xao_acr_loc_ir(tail(xs), objid, cons(nins, acc))
    }
}

/// Peephole, optionally inline ACR preemption polls + verify post-RA CFG + localize poll labels, and track max frame bytes.
/// Returns `(cons flat-rev-acc max-frame)`.
pub fn xa_air_xao_x64_flatten_irs_acr(irs: Val, fns: Val, mod_: Val, objid: Val, preempt_p: Val, jtbl_map: Val, acc: Val, mf: Val) -> Val {
    if irs.is_none() {
        cons(acc, mf)
    } else {
        let opt0 = xa_peephole_for_mod(head(irs), mod_);
        let fname = (if pairp(fns) { xa_air_fn_name(head(fns)) } else { "xao_fn" });
        let opt1 = (if al_truthy(&(preempt_p)) { xa_acr_inline_poll_x64(opt0, fname, None) } else { opt0 });
        let _ver = if al_truthy(&(preempt_p)) {
            {
                let vr = xa_acr_verify_post_ra_cfg_norm_pfx(fname, opt1, jtbl_map, None, objid);
                if (pairp(vr) && al_truthy(&(head(vr)))) {
                    true
                } else {
                    panic!("{}", concat("acr-compile: post-RA CFG verification failed in ", fname));
                }
            }
        } else {
            true
        };
        let opt = (if al_truthy(&(preempt_p)) { xa_xao_acr_loc_ir(opt1, objid, None) } else { opt1 });
        let fb = xa_xao_acr_frame_bytes(opt, 8);
        let mf2 = (if (fb > mf) { fb } else { mf });
        xa_air_xao_x64_flatten_irs_acr(tail(irs), (if pairp(fns) { tail(fns) } else { None }), mod_, objid, preempt_p, jtbl_map, xa_rev_prepend(opt, acc), mf2)
    }
}

/// Emit a startup `acr_max_frame = max(acr_max_frame, unit-mf)` guard when an ACR unit claims more than 4096 bytes.
pub fn xa_xao_acr_bump_mf_ir(objid: Val, unit_mf: Val, buf: Val) -> Val {
    if (unit_mf <= 4096) {
        buf
    } else {
        let ok_lbl = concat(objid, "xmf_ok");
        xa_asm(
            buf,
            mov_rrip(0, "acr_max_frame"),
            mov_ri(1, unit_mf),
            cmp_rr(0, 1),
            jcc("ge", ok_lbl),
            mov_ripr("acr_max_frame", 1),
            label(ok_lbl)
        )
    }
}

/// Peephole each per-function x86-64 IR list and prepend it (reversed) onto one flat XAO text accumulator.
pub fn xa_air_xao_x64_flatten_irs(irs: Val, mod_: Val, acc: Val) -> Val {
    if irs.is_none() {
        acc
    } else {
        let opt = xa_peephole_for_mod(head(irs), mod_);
        xa_air_xao_x64_flatten_irs(tail(irs), mod_, xa_rev_prepend(opt, acc))
    }
}

/// Emit pre-interned `(weight qid . datum)` quotes in order as straight-line `xq_*` slot stores onto a reverse IR
/// accumulator, using M4b's buffer-based quote emitter for AIR XAO7 init.
pub fn xa_air_xao_x64_quotes_buf(wquos: Val, qenv: Val, acc: Val) -> Val {
    if wquos.is_none() {
        acc
    } else {
        let ent = tail(head(wquos));
        let qlbl = xa_init_qenv_lbl("xq_", head(ent), al_at(qenv, 3));
        let a1 = xa_init_emit_qval_buf(tail(ent), 0, qenv, acc);
        xa_air_xao_x64_quotes_buf(tail(wquos), qenv, xa_asm(a1, mov_ripr(qlbl, 0)))
    }
}

/// Build an XAO unit's `initlbl` routine (symbol/bignum interning, optional ACR `acr_max_frame` bump, and quoted data)
/// and, when top-level forms exist, a separate `xa_top_<objpfx>` routine calling the synthetic top-level function.
pub fn xa_air_xao_x64_init_ir_acr(initlbl: Val, allowskip: Val, cmod: Val, top_fn: Val, fn_lbl_map: Val, acr_mf: Val) -> Val {
    let qmod0 = xa_cmod_upd(cmod, _code, None, _cold, None);
    let pi = xa_init_preintern_quotes(reverse(xa_cmod_xcmquos(qmod0)), 0, 0, 0, None, qmod0);
    let smod2 = nth(3, pi);
    let objpfx = xa_cmod_xcmobjpfx(smod2);
    let qenv = vec![xa_cmod_xcmsyms(smod2), xa_cmod_xcmstrs(smod2), xa_cmod_xcmbigs(smod2), objpfx];
    let nslots0 = (3 + nth(0, pi));
    let nslots = (if ((nslots0 & 1) == 0) { al_wrap((nslots0 + 1)) } else { nslots0 });
    let buf = xa_asm(None, label(initlbl));
    let buf_2 = xa_rt_pro_with(nslots, 0, buf);
    let buf_3 = (if (acr_mf > 4096) { xa_xao_acr_bump_mf_ir(objpfx, acr_mf, buf_2) } else { buf_2 });
    let buf_4 = xa_init_syms_buf(reverse(xa_cmod_xcmsymord(smod2)), objpfx, buf_3);
    let buf_5 = xa_init_bigs_buf(reverse(xa_cmod_xcmbigord(smod2)), objpfx, buf_4);
    let buf_6 = xa_air_xao_x64_quotes_buf(nth(2, pi), qenv, buf_5);
    let has_top = (if (!xa_cmod_xcmtops(smod2).is_none()) { true } else { xa_sb_has_p(top_fn, fn_lbl_map) });
    let topcode = if al_truthy(&(has_top)) {
        xa_asm(None, call(xa_be_x64_fn_lbl(top_fn, fn_lbl_map)))
    } else {
        None
    };
    let split_p = (if al_truthy(&(allowskip)) { xa_cmod_sandbox_p(smod2).is_none() } else { None });
    let tpr = (if (!al_truthy(&(split_p))) { xa_emit_init_topcode(topcode, allowskip, smod2, buf_6) } else { (if topcode.is_none() { cons(buf_6, smod2) } else { xa_emit_init_topcode(
        topcode,
        true,
        smod2,
        xa_rt_pro_with(nslots, 0, xa_asm(xa_rt_epi_onto(buf_6), label(concat("xa_top_", objpfx))))
    ) }) });
    let smod2b = tail(tpr);
    let buf_7 = xa_rt_epi_onto(head(tpr));
    let opt = xa_peephole_for_mod(reverse(buf_7), smod2b);
    let smod3 = xa_cmod_upd(smod2b, _code, None);
    cons(smod3, opt)
}

/// Standard non-ACR wrapper for `xa-air-xao-x64-init-ir-acr`.
pub fn xa_air_xao_x64_init_ir_as(initlbl: Val, allowskip: Val, cmod: Val, top_fn: Val, fn_lbl_map: Val) -> Val {
    xa_air_xao_x64_init_ir_acr(initlbl, allowskip, cmod, top_fn, fn_lbl_map, 0)
}

/// Parallel XAO codegen worker: compile one slice of AIR-L functions to x86-64 IR lists on a code-reset copy of
/// the pre-interned module with a disjoint label-id base; returns the `xa-be-x64-compile-mod-loop-opts` result.
pub fn xa_air_xao_x64_par_chunk(task: Val) -> Val {
    let base_id = nth(0, task);
    let chunk_funcs = nth(1, task);
    let cmod = nth(2, task);
    let fn_lbl_map = nth(3, task);
    let data_map = nth(4, task);
    let m0 = xa_cmod_upd(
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
    );
    xa_be_x64_compile_mod_loop_opts(chunk_funcs, fn_lbl_map, data_map, m0, None, None, None)
}

/// Merge parallel XAO worker results in chunk order: concatenate IR lists and fold each worker's new
/// symbol/string/bignum/quote/data interns back into the master module; propagates the first worker error.
pub fn xa_air_xao_x64_par_merge(res_vec: Val, idx: Val, nchunks: Val, cmod: Val, new_id: Val, irs_rev: Val, syms: Val, symord: Val, strs: Val, strord: Val, bigs: Val, bigord: Val, quos: Val, data: Val) -> Val {
    if (idx >= nchunks) {
        xa_air_ok(
            vec![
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
    } else {
        let cr = al_at(res_vec, idx);
        if al_truthy(&(xa_air_err_p(cr))) {
            cr
        } else {
            let pl = tail(cr);
            let cirs = nth(0, pl);
            let cm = nth(1, pl);
            let csymord = xa_cmod_xcmsymord(cm);
            let cstrord = xa_cmod_xcmstrord(cm);
            let cbigord = xa_cmod_xcmbigord(cm);
            xa_air_xao_x64_par_merge(res_vec, al_wrap((idx + 1)), nchunks, cmod, new_id, xa_rev_prepend(cirs, irs_rev), xa_par_merge_intern_map(csymord, syms), xa_append_fast(csymord, symord), xa_par_merge_intern_map(cstrord, strs), xa_append_fast(cstrord, strord), xa_par_merge_intern_map(cbigord, bigs), xa_append_fast(cbigord, bigord), xa_append_fast(xa_cmod_xcmquos(cm), quos), xa_append_fast(xa_cmod_xcmdata(cm), data))
        }
    }
}

/// Compile XAO functions sequentially for checked builds or below 32 functions, otherwise use pre-interned workers.
pub fn xa_air_xao_x64_compile_par(funcs: Val, mod_data: Val, fn_lbl_map: Val, data_map: Val, cmod: Val, check_p: Val) -> Val {
    let nfuncs = xa_list_len(funcs);
    if (al_truthy(&(check_p)) || (nfuncs < 32)) {
        xa_be_x64_compile_mod_loop_opts(funcs, fn_lbl_map, data_map, cmod, None, check_p, None)
    } else {
        let cmodp = (if mod_data.is_none() { cmod } else { xa_air_preintern_data_loop(mod_data, cmod) });
        let nworkers = 8;
        let q = al_div(nfuncs, nworkers);
        let r = al_mod(nfuncs, nworkers);
        let id0 = xa_cmod_xcmid(cmodp);
        let tasks = xa_air_split_chunks_loop(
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
        );
        let res_vec = pmap_vec(xa_air_xao_x64_par_chunk, tasks);
        let new_id = (id0 + ((nworkers + 1) * 10000000));
        xa_air_xao_x64_par_merge(res_vec, 0, nworkers, cmodp, new_id, None, xa_cmod_xcmsyms(cmodp), xa_cmod_xcmsymord(cmodp), xa_cmod_xcmstrs(cmodp), xa_cmod_xcmstrord(cmodp), xa_cmod_xcmbigs(cmodp), xa_cmod_xcmbigord(cmodp), xa_cmod_xcmquos(cmodp), xa_cmod_xcmdata(cmodp))
    }
}

/// Compile one x86-64 incremental module through the AIR pipeline (shared XAO frontend, optional -O2 / ACR passes,
/// AIR lowering/opt, AIR x86-64 codegen for the portable or ACR runtime) into `XAO1` text or `XAO7` binary.
// !caps: (!jit !io !try)
pub fn xa_compile_xao_air_x64_core_fmt(forms0: Val, objid: Val, extalist: Val, forcehooks: Val, ifitems: Val, xao7_p: Val, xme_p: Val) -> Val {
    let ifm = xa_xif_pick_item_metas(ifitems, None);
    let unit = xa_nt_unit(forms0, xme_p);
    let mforms = xa_expand_program_if(head(unit), ifm);
    let privmap = xa_mod_unit_privmap(head(unit), ifm, tail(unit));
    let _pchk = xa_check_pure_syntax(mforms);
    let no_tc = xa_cli_no_typecheck_p();
    let strict_tc = (if (objid == "std_") { None } else { xa_cli_strict_types_p() });
    let o2 = xa_cli_o2_p();
    let acr_mode = xa_cli_acr_mode();
    let preempt_p = al_eq(acr_mode, sym("acr"));
    let mod0a = xa_cmod_new();
    let cflags = if (al_truthy(&(no_tc)) || al_truthy(&(strict_tc))) {
        xa_cflags_with_tc(None, no_tc, strict_tc)
    } else {
        None
    };
    let mod0b = if (al_truthy(&(o2)) || al_truthy(&(no_tc)) || al_truthy(&(strict_tc))) {
        xa_cmod_upd(mod0a, _o2, vec![o2, None, None, cflags])
    } else {
        mod0a
    };
    let mod0c = (if al_truthy(&(preempt_p)) { xa_cmod_with_acr_preempt(mod0b) } else { mod0b });
    let mod0 = xa_xao_cmod_fp_contract(xa_cmod_upd(mod0c, _objpfx, objid));
    let mod0e = xa_xao_seed_externs(extalist, mod0);
    let mod1a = xa_xif_scan_unit(mforms, objid, xa_tgx_ext_items(ifitems), ifm, privmap, mod0e);
    let _ffi = xa_ffi_validate_mod(mod1a);
    let gen_refs = xa_xao_gen_std_refs(xa_cmod_xcmfuns(mod1a));
    let mod1 = xa_rstl_lower_cmod(xa_xao_seed_gen_refs(gen_refs, mod1a));
    let mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(mod1, None));
    let mod1s0 = xa_shake_mod(xa_trm_keep_impls(mod1u), None);
    let mod1s = if al_eq(xa_cmod_xcmfunord(mod1s0), xa_cmod_xcmfunord(mod1u)) {
        mod1s0
    } else {
        xa_check_fn_caps_mod(mod1s0, None)
    };
    let mod1f = xa_infer_fixparams(mod1s);
    let mres0 = if al_truthy(&(o2)) {
        xa_o2_mres_build(xa_cmod_xcmfunord(mod1f), xa_cmod_xcmfuns(mod1f), None)
    } else {
        None
    };
    let mod1ty0 = if al_truthy(&(o2)) {
        xa_air_prep_cmod_canon_tail(mod1f, mres0, true)
    } else {
        xa_infer_types_mod(mod1f)
    };
    let mod1ty = xa_xao_eta_wrap_effpoly_mod(mod1ty0);
    let local_set = xa_build_name_set(xa_cmod_xcmfunord(mod1ty), None);
    let extalist1 = xa_xao_gen_ref_externs(gen_refs, local_set, extalist);
    let alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm));
    let mv_ret_map = xa_xao_a64_mv_ret_map(xa_tgx_ext_items(ifitems), alias_metas, HashMap::new());
    let ext_sigs = xa_xao_a64_ext_sigs_loop(extalist1, local_set, mv_ret_map, HashMap::new());
    let fn_lbl_map_ext = xa_xao_a64_ext_lbls_loop(extalist1, local_set, HashMap::new());
    let top_fn = xa_air_pick_top_fn_pfx(xa_cmod_xcmfuns(mod1ty), fn_lbl_map_ext, concat("xa_top_", objid), 0);
    let lr = xa_air_l_lower_mod_cmod_opts(mod1ty, top_fn, vec![concat("xao_", objid), true, ext_sigs]);
    let hmod = (if al_truthy(&(xa_air_err_p(lr))) { panic!("{}", tail(lr)) } else { tail(lr) });
    let mod_data = xa_air_mod_data(hmod);
    let fn_lbl_map_loc = xa_air_build_fn_lbl_map(mod1ty, top_fn);
    let fn_lbl_map0 = xa_xao_a64_overlay_map(map_keys(fn_lbl_map_loc), fn_lbl_map_loc, fn_lbl_map_ext);
    let data_map = xa_air_build_data_map_loop(mod_data, HashMap::new());
    let lmod0 = xa_air_opt_compile_hmod(None, hmod);
    let lmod = if al_truthy(&(acr_mode)) {
        xa_xao_acr_rewrite_lmod(lmod0, mod1ty, ext_sigs, preempt_p)
    } else {
        lmod0
    };
    let verify_ir = xa_cli_verify_ir_p();
    let _verify = if al_truthy(&(verify_ir)) {
        xa_air_m4b_require_verified(xa_air_verify_mod_ext_opts(lmod, None, ext_sigs))
    } else {
        true
    };
    let lfuncs = xa_air_mod_funcs(lmod);
    let fn_lbl_map1 = xa_air_reg_lifted_lams_pfx_loop(lfuncs, fn_lbl_map0, objid, 0);
    let fn_lbl_map = (if al_truthy(&(acr_mode)) { xa_acr_all_bclo_fn_lbls(fn_lbl_map1) } else { fn_lbl_map1 });
    let cmod0b = xa_air_emit_lam_clos(lfuncs, fn_lbl_map, top_fn, mod1ty);
    let f_sp = xa_air_split_top_fn(lfuncs, top_fn, xa_cmod_xcmfuns(cmod0b), None, None);
    let u_res = xa_air_xao_x64_compile_par(head(f_sp), mod_data, fn_lbl_map, data_map, cmod0b, verify_ir);
    let u_pl = (if al_truthy(&(xa_air_err_p(u_res))) { panic!("{}", tail(u_res)) } else { tail(u_res) });
    let u_irs = nth(0, u_pl);
    let cmod0c1 = xa_cmod_upd(nth(1, u_pl), _code, None);
    let t_res = if tail(f_sp).is_none() {
        xa_air_ok(vec![None, cmod0c1])
    } else {
        xa_air_xao_x64_compile_par(tail(f_sp), mod_data, fn_lbl_map, data_map, cmod0c1, verify_ir)
    };
    let t_pl = (if al_truthy(&(xa_air_err_p(t_res))) { panic!("{}", tail(t_res)) } else { tail(t_res) });
    let t_irs = nth(0, t_pl);
    let cmod0c = xa_cmod_upd(nth(1, t_pl), _code, None);
    let jtbl_map = if al_truthy(&(preempt_p)) {
        xa_acr_extract_jtbls_pfx(
            xa_cmod_xcmdata(cmod0c),
            None,
            None,
            HashMap::new(),
            concat(objid, "xjtbl_")
        )
    } else {
        None
    };
    let u_flat = if al_truthy(&(acr_mode)) {
        xa_air_xao_x64_flatten_irs_acr(u_irs, head(f_sp), cmod0c, objid, preempt_p, jtbl_map, None, 0)
    } else {
        cons(xa_air_xao_x64_flatten_irs(u_irs, cmod0c, None), 0)
    };
    let bt_end_lbl = concat(objid, "xbt_end");
    let t_flat = if al_truthy(&(acr_mode)) {
        xa_air_xao_x64_flatten_irs_acr(t_irs, tail(f_sp), cmod0c, objid, preempt_p, jtbl_map, xa_asm(head(u_flat), label(bt_end_lbl)), tail(u_flat))
    } else {
        cons(xa_air_xao_x64_flatten_irs(t_irs, cmod0c, xa_asm(head(u_flat), label(bt_end_lbl))), 0)
    };
    let hook_ir = xa_xao_opt_hooks_air_x64(local_set, forcehooks);
    let initlbl = concat("xa_init_", objid);
    let ipr = xa_air_xao_x64_init_ir_acr(initlbl, true, cmod0c, top_fn, fn_lbl_map, (if al_truthy(&(acr_mode)) { tail(t_flat) } else { 0 }));
    let mod5 = head(ipr);
    let init_ir = tail(ipr);
    let code_forms = reverse(xa_rev_prepend(init_ir, xa_rev_prepend(hook_ir, head(t_flat))));
    let tres0 = if al_truthy(&(xao7_p)) {
        xa_xao_enc_text_bin(code_forms)
    } else {
        xa_xao_enc_text(code_forms)
    };
    let ute_pr = xa_xao_extract_user_text_end(nth(2, tres0), bt_end_lbl, None);
    let user_text_end = head(ute_pr);
    let tres = vec![nth(0, tres0), nth(1, tres0), tail(ute_pr), nth(3, tres0)];
    let g2 = xa_emit_data_bigslots(reverse(xa_cmod_xcmbigord(mod5)), mod5, None);
    let g3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(mod5)), mod5, g2);
    let g4 = xa_emit_data_symslots(reverse(xa_cmod_xcmsymord(mod5)), mod5, g3);
    let gres = if al_truthy(&(xao7_p)) {
        xa_xao_enc_data_bin(reverse(g4))
    } else {
        xa_xao_enc_data(reverse(g4))
    };
    let m1 = xa_emit_data_globs(reverse(xa_cmod_xcmglobord(mod5)), mod5, None);
    let mres = if al_truthy(&(xao7_p)) {
        xa_xao_enc_data_bin(reverse(m1))
    } else {
        xa_xao_enc_data(reverse(m1))
    };
    let c1 = xa_emit_data_symstrs(reverse(xa_cmod_xcmsymord(mod5)), mod5, None);
    let c2 = xa_emit_data_bigstrs(reverse(xa_cmod_xcmbigord(mod5)), mod5, c1);
    let c3 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(mod5)), mod5, c2);
    let c4 = xa_rev_prepend(reverse(xa_cmod_xcmdata(mod5)), c3);
    let c5 = xa_emit_data_fnclos(xa_cmod_xcmfunord(mod5), mod5, c4);
    let cres = if al_truthy(&(xao7_p)) {
        xa_xao_enc_data_bin(reverse(c5))
    } else {
        xa_xao_enc_data(reverse(c5))
    };
    let expnames = xa_export_names_for(mod5);
    xa_xao_abi_desc_emit(
        mod5,
        lmod,
        xao7_p,
        if al_truthy(&(xao7_p)) {
            xa_xao7_format(objid, initlbl, None, tres, gres, mres, cres, expnames, mod5, None, user_text_end)
        } else {
            xa_xao_format(objid, initlbl, tres, gres, mres, cres, expnames, mod5, user_text_end)
        }
    )
}

/// Compile one x86-64 AIR module into text-format `XAO1`.
// !caps: (!jit !io !try)
pub fn xa_compile_xao_air_x64_core(forms0: Val, objid: Val, extalist: Val, forcehooks: Val, ifitems: Val) -> Val {
    xa_compile_xao_air_x64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, None, None)
}

/// Compile one x86-64 AIR module into binary `XAO7`.
// !caps: (!jit !io !try)
pub fn xa_compile_xao7_air_x64_core(forms0: Val, objid: Val, extalist: Val, forcehooks: Val, ifitems: Val) -> Val {
    xa_compile_xao_air_x64_core_fmt(forms0, objid, extalist, forcehooks, ifitems, true, None)
}

/// Compile the full (unshaken) portable runtime with the M4b trampolines, JIT compat bridges, and JIT symtab into
/// a linkable x86-64 `_runtime` `XAO1`/`XAO7` object (plus an `xa_init__rt_` routine if it interns literals).
pub fn xa_compile_rt_xao_air_x64_fmt(xao7_p: Val) -> Val {
    let rt_pr = xa_air_rt_full_mod_and_lbl_map("x86-64");
    let rt_mod = head(rt_pr);
    let rt_fn_lbl_map = tail(rt_pr);
    let fpre = xa_be_x64_fpx_preconds(rt_mod);
    let proof_labels = map_put(rt_fn_lbl_map, sym("xa-fpx-runtime-preconditions"), fpre);
    let cmod0 = xa_cmod_upd(xa_cmod_new(), _objpfx, "_rt_");
    let rt_dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(rt_mod), HashMap::new());
    let rt_res = xa_air_xao_x64_compile_par(xa_air_mod_funcs(rt_mod), xa_air_mod_data(rt_mod), proof_labels, rt_dm, cmod0, None);
    let rt_pl = (if al_truthy(&(xa_air_err_p(rt_res))) { panic!("{}", tail(rt_res)) } else { tail(rt_res) });
    let rt_irs = nth(0, rt_pl);
    let cmod1 = xa_cmod_upd(nth(1, rt_pl), _code, None);
    let need_init = (
        (!xa_cmod_xcmquos(cmod1).is_none()) ||
        ((!xa_cmod_xcmsymord(cmod1).is_none()) || (!xa_cmod_xcmbigord(cmod1).is_none()))
    );
    let ipr = if al_truthy(&(need_init)) {
        xa_air_xao_x64_init_ir_as("xa_init__rt_", None, cmod1, "", HashMap::new())
    } else {
        cons(cmod1, None)
    };
    let cmod2 = head(ipr);
    let init_ir = tail(ipr);
    let tramp_code = xa_append_fast(xa_air_m4b_trampoline_ir(), xa_air_m4b_jit_compat_ir());
    let rt_code0 = xa_air_xao_x64_flatten_irs(rt_irs, cmod2, xa_rev_prepend(tramp_code, None));
    let rt_code = reverse((if al_truthy(&(need_init)) { xa_rev_prepend(init_ir, rt_code0) } else { rt_code0 }));
    let bclo_refs = map_keys(xa_air_rt_bclo_table());
    let g2 = xa_emit_data_bigslots(reverse(xa_cmod_xcmbigord(cmod2)), cmod2, None);
    let g3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(cmod2)), cmod2, g2);
    let g4 = xa_emit_data_symslots(reverse(xa_cmod_xcmsymord(cmod2)), cmod2, g3);
    let ec1 = xa_emit_data_symstrs(reverse(xa_cmod_xcmsymord(cmod2)), cmod2, None);
    let ec2 = xa_emit_data_bigstrs(reverse(xa_cmod_xcmbigord(cmod2)), cmod2, ec1);
    let ec3 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(cmod2)), cmod2, ec2);
    let extra_c = reverse(xa_rev_prepend(reverse(xa_cmod_xcmdata(cmod2)), ec3));
    let rt_data0 = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, None), extra_c);
    let def_lbls = xa_air_m4b_collect_data_lbls(
        rt_code,
        xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", true, None))
    );
    let jit_syms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_x64(rt_fn_lbl_map, fpre), def_lbls, None);
    let rt_data = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, jit_syms), extra_c);
    let tres = (if al_truthy(&(xao7_p)) { xa_xao_enc_text_bin(rt_code) } else { xa_xao_enc_text(rt_code) });
    let gres = (if g4.is_none() { vec![0, "", None, None] } else { (if al_truthy(&(xao7_p)) { xa_xao_enc_data_bin(reverse(g4)) } else { xa_xao_enc_data(reverse(g4)) }) });
    let mres = vec![0, "", None, None];
    let cres = (if al_truthy(&(xao7_p)) { xa_xao_enc_data_bin(rt_data) } else { xa_xao_enc_data(rt_data) });
    if al_truthy(&(xao7_p)) {
        xa_xao7_format(
            "_runtime",
            (if al_truthy(&(need_init)) { "xa_init__rt_" } else { None }),
            true,
            tres,
            gres,
            mres,
            cres,
            None,
            xa_cmod_new(),
            None,
            0
        )
    } else {
        xa_xao_format(
            "_runtime",
            (if al_truthy(&(need_init)) { "xa_init__rt_" } else { "NONE" }),
            tres,
            gres,
            mres,
            cres,
            None,
            xa_cmod_new(),
            0
        )
    }
}

/// Compile the x86-64 portable runtime into a `_runtime` `XAO1` text object.
pub fn xa_compile_rt_xao_air_x64() -> Val {
    xa_compile_rt_xao_air_x64_fmt(None)
}

/// Compile the x86-64 portable runtime into a `_runtime` `XAO7` binary object.
pub fn xa_compile_rt_xao7_air_x64() -> Val {
    xa_compile_rt_xao_air_x64_fmt(true)
}

/// Build the bundled Linux x86-64 ACR optional runtime manifest (core scheduler, dirty I/O, epoll/uring reactor, par).
pub fn xa_xao_acr_rt_manifest() -> Val {
    let all_forms = xa_append_fast(
        xa_acr_rt_forms(),
        xa_append_fast(xa_acr_dio_forms(), xa_append_fast(xa_acr_reactor_forms(), xa_acr_par_forms()))
    );
    let all_sigs = xa_append_fast(
        xa_acr_rt_expected_sigs(),
        xa_append_fast(
            xa_acr_dio_expected_sigs(),
            xa_append_fast(xa_acr_reactor_expected_sigs(), xa_acr_par_expected_sigs())
        )
    );
    let all_asm = xa_append_fast(xa_acr_rt_asm_ir(), xa_acr_reactor_x64_asm_ir());
    let all_roots = xa_append_fast(xa_acr_rt_asm_roots(), xa_acr_reactor_asm_roots(true));
    let all_data = xa_append_fast(
        xa_acr_rt_data_ir(),
        xa_append_fast(
            xa_acr_dio_data_ir(),
            xa_append_fast(
                xa_acr_reactor_data_ir(),
                xa_append_fast(xa_acr_par_data_ir(), xa_acr_uring_data_ir())
            )
        )
    );
    let all_dlbls = xa_append_fast(
        xa_acr_rt_data_labels(),
        xa_append_fast(
            xa_acr_dio_data_labels(),
            xa_append_fast(
                xa_acr_reactor_data_labels(),
                xa_append_fast(xa_acr_par_data_labels(), xa_acr_uring_data_labels())
            )
        )
    );
    let all_relocs = xa_append_fast(
        xa_acr_rt_reloc_targets(),
        xa_append_fast(
            xa_acr_dio_reloc_targets(),
            xa_append_fast(xa_acr_reactor_reloc_targets(), xa_acr_par_reloc_targets())
        )
    );
    xa_acr_mk_manifest(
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
}

/// Route `rt_gc_entry`'s call from stock `rt_gc_run` to ACR's pooled `rt_acr_gc_run` (fails closed if missing).
pub fn xa_xao_acr_gc_gate(ir: Val, seen: Val, acc: Val) -> Val {
    if ir.is_none() {
        if al_truthy(&(seen)) {
            reverse(acc)
        } else {
            panic!("{}", "acr-xao: rt_gc_entry call to rt_gc_run missing");
        }
    } else if ((head(ir) == vec![9, "rt_gc_run"]) || (head(ir) == vec!["call", "rt_gc_run"])) {
        xa_xao_acr_gc_gate(tail(ir), true, cons(vec![head(head(ir)), "rt_acr_gc_run"], acc))
    } else {
        xa_xao_acr_gc_gate(tail(ir), seen, cons(head(ir), acc))
    }
}

/// Patch the quad after `(label "acr_max_frame")` in normalized ACR `.data` to `mf` (fails closed if absent).
pub fn xa_xao_acr_patch_max_frame(xs: Val, mf: Val, acc: Val) -> Val {
    if xs.is_none() {
        panic!("{}", "acr-xao: acr_max_frame missing from ACR runtime .data");
    } else if (pairp(head(xs)) && (head(head(xs)) == 0) && (nth(1, head(xs)) == "acr_max_frame")) {
        if (pairp(tail(xs)) && pairp(head(tail(xs))) && (head(head(tail(xs))) == 46)) {
            xa_append_fast(reverse(acc), cons(head(xs), cons(vec![46, mf], tail(tail(xs)))))
        } else {
            panic!("{}", "acr-xao: acr_max_frame is not followed by a quad");
        }
    } else {
        xa_xao_acr_patch_max_frame(tail(xs), mf, cons(head(xs), acc))
    }
}

/// Validate, lower, and verify the unshaken optional ACR runtime routines for `_runtime_acr` XAO compilation.
pub fn xa_xao_acr_lower_rt() -> Val {
    let man = xa_xao_acr_rt_manifest();
    let manifest = xa_acr_prepare_manifest(man);
    let stock_raw = tail(manifest);
    let vr = head(manifest);
    if (!al_truthy(&(xa_acr_ok_p(vr)))) {
        panic!("{}", tail(vr));
    } else {
        let vv = tail(vr);
        let opt_data = nth(0, vv);
        let opt_rforms = nth(1, vv);
        let opt_sigs = nth(2, vv);
        let opt_lbls = nth(3, vv);
        let asm_norm = nth(4, vv);
        let data_norm = xa_xao_acr_patch_max_frame(nth(5, vv), 4096, None);
        let merged_sigs = xa_acr_merge_map(opt_sigs, nth(2, stock_raw));
        let merged_lbls = xa_acr_merge_map(opt_lbls, nth(3, stock_raw));
        let opt_fns0 = xa_air_rt_lower_routines(opt_rforms, "x86-64", merged_sigs);
        let opt_fns = xa_air_l_fix_effects_opts(opt_fns0, true);
        let _asm_ok = xa_acr_check_asm_calls(opt_fns, xa_acr_man_asm_roots(man));
        let opt_lmod = xa_air_mk_mod(xa_acr_man_name(man), opt_data, opt_fns, vec!["privileged"]);
        let ver = xa_acr_verify_mod_par(opt_lmod, true);
        if (nth(0, ver)).is_none() {
            panic!("{}", concat("acr-xao: optional AIR verification failed: ", xa_be_x64_join_errs(nth(1, ver))));
        } else {
            vec![opt_fns, opt_data, merged_lbls, asm_norm, data_norm]
        }
    }
}

/// Compile the full portable runtime plus the full ACR green-actor runtime (scheduler, dirty I/O, reactor, par,
/// handwritten switch/poll ASM, `rt_acr_gc_run` gate, and ACR `.data`) into a linkable x86-64 `_runtime` `XAO1`/`XAO7`.
pub fn xa_compile_rt_acr_xao_air_x64_fmt(xao7_p: Val) -> Val {
    let rt_pr = xa_air_rt_full_mod_and_lbl_map("x86-64");
    let rt_mod = head(rt_pr);
    let rt_fn_lbl_map = tail(rt_pr);
    let fpre = xa_be_x64_fpx_preconds(rt_mod);
    let proof_labels = map_put(rt_fn_lbl_map, sym("xa-fpx-runtime-preconditions"), fpre);
    let acr_rt = xa_xao_acr_lower_rt();
    let opt_fns = nth(0, acr_rt);
    let opt_data = nth(1, acr_rt);
    let merged_lbls = nth(2, acr_rt);
    let asm_norm = nth(3, acr_rt);
    let acr_data = cons(vec![xa_op_id("align8")], nth(4, acr_rt));
    let cmod0 = xa_cmod_upd(xa_cmod_new(), _objpfx, "_rt_");
    let rt_dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(rt_mod), HashMap::new());
    let rt_res = xa_air_xao_x64_compile_par(xa_air_mod_funcs(rt_mod), xa_air_mod_data(rt_mod), proof_labels, rt_dm, cmod0, None);
    let rt_pl = (if al_truthy(&(xa_air_err_p(rt_res))) { panic!("{}", tail(rt_res)) } else { tail(rt_res) });
    let rt_irs = nth(0, rt_pl);
    let cmod1a = xa_cmod_upd(nth(1, rt_pl), _code, None);
    let opt_dm = xa_be_x64_build_data_map_loop(opt_data, HashMap::new());
    let opt_res = xa_air_xao_x64_compile_par(opt_fns, opt_data, merged_lbls, opt_dm, cmod1a, None);
    let opt_pl = (if al_truthy(&(xa_air_err_p(opt_res))) { panic!("{}", tail(opt_res)) } else { tail(opt_res) });
    let opt_irs = nth(0, opt_pl);
    let cmod1 = xa_cmod_upd(nth(1, opt_pl), _code, None);
    let need_init = (
        (!xa_cmod_xcmquos(cmod1).is_none()) ||
        ((!xa_cmod_xcmsymord(cmod1).is_none()) || (!xa_cmod_xcmbigord(cmod1).is_none()))
    );
    let ipr = if al_truthy(&(need_init)) {
        xa_air_xao_x64_init_ir_as("xa_init__rt_", None, cmod1, "", HashMap::new())
    } else {
        cons(cmod1, None)
    };
    let cmod2 = head(ipr);
    let init_ir = tail(ipr);
    let tramp_code = xa_append_fast(
        xa_xao_acr_gc_gate(xa_air_m4b_trampoline_ir(), None, None),
        xa_air_m4b_jit_compat_ir()
    );
    let rt_code0 = xa_air_xao_x64_flatten_irs(opt_irs, cmod2, xa_air_xao_x64_flatten_irs(rt_irs, cmod2, xa_rev_prepend(asm_norm, xa_rev_prepend(tramp_code, None))));
    let rt_code = reverse((if al_truthy(&(need_init)) { xa_rev_prepend(init_ir, rt_code0) } else { rt_code0 }));
    let bclo_refs = map_keys(xa_air_rt_bclo_table());
    let g2 = xa_emit_data_bigslots(reverse(xa_cmod_xcmbigord(cmod2)), cmod2, None);
    let g3 = xa_emit_data_quoslots(reverse(xa_cmod_xcmquos(cmod2)), cmod2, g2);
    let g4 = xa_emit_data_symslots(reverse(xa_cmod_xcmsymord(cmod2)), cmod2, g3);
    let ec1 = xa_emit_data_symstrs(reverse(xa_cmod_xcmsymord(cmod2)), cmod2, None);
    let ec2 = xa_emit_data_bigstrs(reverse(xa_cmod_xcmbigord(cmod2)), cmod2, ec1);
    let ec3 = xa_emit_data_strs(reverse(xa_cmod_xcmstrord(cmod2)), cmod2, ec2);
    let extra_c = xa_append_fast(reverse(xa_rev_prepend(reverse(xa_cmod_xcmdata(cmod2)), ec3)), acr_data);
    let rt_data0 = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, None), extra_c);
    let def_lbls = xa_air_m4b_collect_data_lbls(
        rt_code,
        xa_air_m4b_collect_data_lbls(rt_data0, xa_lbl_put("xa_bss_base", true, None))
    );
    let jit_syms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_x64(rt_fn_lbl_map, fpre), def_lbls, None);
    let rt_data = xa_append_fast(xa_air_m4b_rt_data_opts(bclo_refs, jit_syms), extra_c);
    let tres = (if al_truthy(&(xao7_p)) { xa_xao_enc_text_bin(rt_code) } else { xa_xao_enc_text(rt_code) });
    let gres = (if g4.is_none() { vec![0, "", None, None] } else { (if al_truthy(&(xao7_p)) { xa_xao_enc_data_bin(reverse(g4)) } else { xa_xao_enc_data(reverse(g4)) }) });
    let mres = vec![0, "", None, None];
    let cres = (if al_truthy(&(xao7_p)) { xa_xao_enc_data_bin(rt_data) } else { xa_xao_enc_data(rt_data) });
    if al_truthy(&(xao7_p)) {
        xa_xao7_format(
            "_runtime",
            (if al_truthy(&(need_init)) { "xa_init__rt_" } else { None }),
            true,
            tres,
            gres,
            mres,
            cres,
            None,
            xa_cmod_new(),
            None,
            0
        )
    } else {
        xa_xao_format(
            "_runtime",
            (if al_truthy(&(need_init)) { "xa_init__rt_" } else { "NONE" }),
            tres,
            gres,
            mres,
            cres,
            None,
            xa_cmod_new(),
            0
        )
    }
}

/// Compile the x86-64 ACR runtime into a `_runtime` `XAO1` text object.
pub fn xa_compile_rt_acr_xao_air_x64() -> Val {
    xa_compile_rt_acr_xao_air_x64_fmt(None)
}

/// Compile the x86-64 ACR runtime into a `_runtime` `XAO7` binary object.
pub fn xa_compile_rt_acr_xao7_air_x64() -> Val {
    xa_compile_rt_acr_xao_air_x64_fmt(true)
}

/// Compile the embedded standard library into an x86-64 AIR `std_` `XAO1` object with stdlib hooks enabled.
// !caps: (!jit !io !try)
pub fn xa_compile_stdlib_xao_air_x64() -> Val {
    xa_compile_xao_air_x64_core(xa_std_embedded_forms(), "std_", None, true, None)
}

/// Compile the embedded standard library into an x86-64 AIR `std_` `XAO7` object with stdlib hooks enabled.
// !caps: (!jit !io !try)
pub fn xa_compile_stdlib_xao7_air_x64() -> Val {
    xa_compile_xao7_air_x64_core(xa_std_embedded_forms(), "std_", None, true, None)
}

/// Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO1`.
// !caps: (!jit !io !try)
pub fn xa_compile_xao_air_x64(forms: Val, objid: Val, extforms: Val) -> Val {
    let u = xa_xao_unpack_extforms(extforms);
    xa_compile_xao_air_x64_core(forms, objid, head(u), None, tail(u))
}

/// Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO7`.
// !caps: (!jit !io !try)
pub fn xa_compile_xao7_air_x64(forms: Val, objid: Val, extforms: Val) -> Val {
    let u = xa_xao_unpack_extforms(extforms);
    xa_compile_xao7_air_x64_core(forms, objid, head(u), None, tail(u))
}

/// Extract the bare type-parameter symbol of a generic header entry: the entry itself for a plain parameter or an
/// `!e` effect variable, and `a` for a constrained pair `(a Ord ...)` whose tail names the traits it implements.
pub fn xa_trm_hdr_tp(p: Val) -> Val {
    if (pairp(p) && symbolp(head(p)) && (!head(p).is_none())) {
        head(p)
    } else {
        p
    }
}

/// Drop the trait constraints from a generic header tail, keeping the bare type and effect parameters in order.
pub fn xa_trm_hdr_bare_tail(ps: Val, acc: Val) -> Val {
    if (pairp(ps).is_none() || al_truthy(&(xa_trmp_kw_p(head(ps))))) {
        reverse(acc)
    } else {
        xa_trm_hdr_bare_tail(tail(ps), cons(xa_trm_hdr_tp(head(ps)), acc))
    }
}

/// Rebuild a `def` header without its trait constraints, so a walker that only needs `(name a b !e)` reads the
/// same shape whether or not the source constrained the parameters.
pub fn xa_trm_hdr_bare(hdr: Val) -> Val {
    if (pairp(hdr) && symbolp(head(hdr)) && al_truthy(&(xa_proper_list_p(hdr)))) {
        cons(head(hdr), xa_trm_hdr_bare_tail(tail(hdr), None))
    } else {
        hdr
    }
}

/// Test whether a top-level form head names a function definition that can appear as an impl method.
pub fn xa_trm_def_head_p(hn: Val) -> Val {
    ((hn == "def") || ((hn == "defun") || ((hn == "def-") || (hn == "defun-local"))))
}

/// Test whether a top-level form is a `(trait ...)` declaration.
pub fn xa_trm_trait_form_p(f: Val) -> Val {
    (pairp(f) && (symbolp(head(f)) && (string_downcase(head(f).to_string()) == "trait")))
}

/// Test whether a top-level form is an `(impl ...)` block.
pub fn xa_trm_impl_form_p(f: Val) -> Val {
    (pairp(f) && (symbolp(head(f)) && (string_downcase(head(f).to_string()) == "impl")))
}

/// Test whether an `(impl ...)` block is the Wave-T11 parameterized spelling `(impl ((a Ord)) (Ord (list a)) ...)`,
/// whose first form is a constraint list rather than the `(Trait Type)` header: a constraint list's first entry is
/// itself a pair `(a Ord)`, while an unparameterized header `(Ord i64)` starts with the bare trait symbol.
pub fn xa_trm_impl_constrained_p(f: Val) -> Val {
    (if pairp(f) { xa_trmp_pimpl_form_p(f) } else { None })
}

/// The `(Trait Type)` header form of an `(impl ...)` block, skipping a Wave-T11 leading constraint list, or nil
/// when the block carries none.
pub fn xa_trm_impl_hdr_form(f: Val) -> Val {
    if al_truthy(&(xa_trm_impl_constrained_p(f))) {
        if pairp(tail(tail(f))) {
            nth(2, f)
        } else {
            None
        }
    } else if pairp(tail(f)) {
        nth(1, f)
    } else {
        None
    }
}

/// The method forms of an `(impl ...)` block, skipping its header and any Wave-T11 leading constraint list, so a
/// parameterized impl lowers exactly the same methods an unparameterized one does.
pub fn xa_trm_impl_method_forms(f: Val) -> Val {
    if al_truthy(&(xa_trm_impl_constrained_p(f))) {
        if pairp(tail(tail(f))) {
            tail(tail(tail(f)))
        } else {
            None
        }
    } else if pairp(tail(f)) {
        tail(tail(f))
    } else {
        None
    }
}

/// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
pub fn xa_trm_super_kw_p(x: Val) -> Val {
    (symbolp(x) && ((!x.is_none()) && (string_downcase(x.to_string()) == ":super")))
}

/// Trait body entries with every `:super <spec>` pair removed, so method collection never reads a supertrait
/// specification as a method signature.
pub fn xa_trm_trait_members(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_trm_super_kw_p(head(ms)))) {
        xa_trm_trait_members((if pairp(tail(ms)) { tail(tail(ms)) } else { None }), acc)
    } else {
        xa_trm_trait_members(tail(ms), cons(head(ms), acc))
    }
}

/// Supertrait names declared by the `:super <spec>` entries of a trait body (`(Eq a)` contributes `eq`), which a
/// sibling unit using the trait needs the interface of just as much as the trait's own name.
pub fn xa_trm_trait_super_names(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        acc
    } else if al_truthy(&(xa_trm_super_kw_p(head(ms)))) {
        let sp = (if pairp(tail(ms)) { nth(1, ms) } else { None });
        xa_trm_trait_super_names((if pairp(tail(ms)) { tail(tail(ms)) } else { None }), xa_trmp_super_spec_names(sp, acc))
    } else {
        xa_trm_trait_super_names(tail(ms), acc)
    }
}

/// The method name one trait body entry introduces: a bare signature `(cmp ((x a)) -> i64)` or generic
/// `((cmp b) ...)` names it directly, and a Wave-T11 default method `(def lt ((x a)) -> bool ...)` names it
/// through its definition header, never through the `def` keyword itself. A trait body may not use the private
/// `def-` or `defun-local` heads (`xa-tr-trait-def-head-p`), so such an entry is not read as a default method
/// here either: the trait validator rejects the whole declaration.
pub fn xa_trm_trait_member_name(m: Val) -> Val {
    if pairp(m).is_none() {
        None
    } else if symbolp(head(m)).is_none() {
        if (pairp(head(m)) && symbolp(head(head(m))) && (!head(head(m)).is_none())) {
            head(head(m))
        } else {
            None
        }
    } else if head(m).is_none() {
        None
    } else if al_truthy(&(xa_trmp_assoc_entry_p(m))) {
        if (pairp(tail(m)) && symbolp(nth(1, m))) {
            nth(1, m)
        } else {
            None
        }
    } else if (al_truthy(&(xa_tr_trait_def_head_p(string_downcase(head(m).to_string())))) && pairp(tail(m))) {
        let h = nth(1, m);
        if (symbolp(h) && (!h.is_none())) {
            h
        } else if (pairp(h) && symbolp(head(h)) && (!head(h).is_none())) {
            head(h)
        } else {
            None
        }
    } else {
        head(m)
    }
}

/// Build the lowered global name `__xat_impl_<trait>_<type>_<method>` of one impl method: exactly the name Pass A
/// gives the helper (`xa-tr-impl-name`, z-encoded components), so the interface stub a sibling unit links against
/// is the very symbol the unit defines and the `__xa_impl_meta` record names.
pub fn xa_trm_impl_fn_name(trait_: Val, type_: Val, method: Val) -> Val {
    xa_tr_impl_name(trait_, type_, method)
}

/// Test whether a name is a lowered impl method, the form tree shaking has to keep reachable from constrained
/// generics and trait calls even when only a dispatch site names it.
pub fn xa_trm_impl_fn_p(nm: Val) -> Val {
    (
        stringp(nm) &&
        (
            (nm.len() >= 11) &&
            ((&nm[0..11] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == "__xat_impl_")
        )
    )
}

/// Lowercased `(trait . type)` names of an `(impl (Ord i64) ...)` header, or nil when the header is malformed;
/// a parameterized impl type `(list a)` contributes its head name, exactly as the lowering contract spells it,
/// and a Wave-T11 leading constraint list `((a Ord))` is skipped before the header is read.
pub fn xa_trm_impl_head(f: Val) -> Val {
    let h = xa_trm_impl_hdr_form(f);
    if (pairp(h) && pairp(tail(h))) {
        let tr = head(h);
        let ty0 = nth(1, h);
        let ty = (if pairp(ty0) { head(ty0) } else { ty0 });
        if (symbolp(tr) && (!tr.is_none()) && symbolp(ty) && (!ty.is_none())) {
            cons(string_downcase(tr.to_string()), string_downcase(ty.to_string()))
        } else {
            None
        }
    } else {
        None
    }
}

/// Rewrite one impl method into a top-level definition of its lowered name, keeping the original definition head
/// (so a `def-` method stays module-private), the generic header tail, parameter list, return type, effects and
/// body; a malformed method yields nil so the unit's own compile diagnoses it.
pub fn xa_trm_lower_method(m: Val, trait_: Val, type_: Val) -> Val {
    if (pairp(m) &&
        symbolp(head(m)) &&
        al_truthy(&(xa_proper_list_p(m))) &&
        pairp(tail(m)) &&
        pairp(tail(tail(m))) &&
        al_truthy(&(xa_trm_def_head_p(string_downcase(head(m).to_string()))))) {
        let hdr = nth(1, m);
        let nm = xa_def_hdr_name(hdr);
        if nm.is_none() {
            None
        } else {
            let lname = string_to_symbol(xa_trm_impl_fn_name(trait_, type_, string_downcase(nm.to_string())));
            let nhdr = (if pairp(hdr) { cons(lname, tail(hdr)) } else { lname });
            cons(head(m), cons(nhdr, tail(tail(m))))
        }
    } else {
        None
    }
}

/// Lower every method of one `(impl ...)` block.
pub fn xa_trm_lower_impl_methods(ms: Val, trait_: Val, type_: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else {
        let lw = xa_trm_lower_method(head(ms), trait_, type_);
        xa_trm_lower_impl_methods(tail(ms), trait_, type_, (if lw.is_none() { acc } else { cons(lw, acc) }))
    }
}

/// Lower every `(impl ...)` block of a top-level form list to its `def` methods, in source order.
pub fn xa_trm_lower_impls(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        reverse(acc)
    } else {
        let f = head(forms);
        xa_trm_lower_impls(tail(forms), (if xa_trm_impl_form_p(f).is_none() { acc } else { (if al_truthy(&(xa_trmp_iface_mp_impl_p(f))) { xa_rev_prepend(xa_trmp_iface_lower_impl(f), acc) } else { {
            let hd = xa_trm_impl_head(f);
            if hd.is_none() {
                acc
            } else {
                xa_rev_prepend(
                    xa_trm_lower_impl_methods(xa_trm_impl_method_forms(f), head(hd), tail(hd), None),
                    acc
                )
            }
        } }) }))
    }
}

/// Collect the method names a `(trait ...)` declaration introduces, so they become interface triggers. Wave-T11
/// `:super <spec>` entries contribute no method, and a default `(def lt ...)` method contributes `lt`.
pub fn xa_trm_trait_method_names(ms: Val, acc: Val) -> Val {
    let mems = xa_trm_trait_members(ms, None);
    xa_trm_trait_method_names_loop(mems, acc)
}

/// Fold the method names of already `:super`-filtered trait body entries onto `acc`.
pub fn xa_trm_trait_method_names_loop(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        acc
    } else {
        let nm = xa_trm_trait_member_name(head(ms));
        xa_trm_trait_method_names_loop(tail(ms), (if nm.is_none() { acc } else { cons(string_downcase(nm.to_string()), acc) }))
    }
}

/// Collect XIF1 trigger names from every `(trait ...)` and `(impl ...)` form of a unit: the trait name, each
/// Wave-T11 `:super` supertrait name, each trait method name (default methods included) and each impl's trait
/// and type name, so a sibling unit that mentions any of them pulls this module's interface and its lowered
/// impl signatures.
pub fn xa_trm_form_triggers(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        acc
    } else {
        let f = head(forms);
        if al_truthy(&(xa_trm_trait_form_p(f))) {
            let hdr = (if pairp(tail(f)) { nth(1, f) } else { None });
            let tn = (if (symbolp(hdr) && (!hdr.is_none())) { hdr } else { (if (pairp(hdr) && symbolp(head(hdr)) && (!head(hdr).is_none())) { head(hdr) } else { None }) });
            let acc1 = (if tn.is_none() { acc } else { cons(string_downcase(tn.to_string()), acc) });
            let acc2 = xa_trm_trait_super_names(tail(tail(f)), acc1);
            xa_trm_form_triggers(tail(forms), xa_trm_trait_method_names(tail(tail(f)), acc2))
        } else if al_truthy(&(xa_trm_impl_form_p(f))) {
            let hd = xa_trm_impl_head(f);
            xa_trm_form_triggers(tail(forms), xa_trmp_iface_impl_trigs(f, (if hd.is_none() { acc } else { cons(head(hd), cons(tail(hd), acc)) })))
        } else {
            xa_trm_form_triggers(tail(forms), acc)
        }
    }
}

/// Keep only the lowered impl methods of a name list, the tree-shaking roots a trait call or constrained generic
/// can reach through a dispatch site no reachability scan can name.
pub fn xa_trm_impl_roots(names: Val, acc: Val) -> Val {
    if names.is_none() {
        reverse(acc)
    } else {
        xa_trm_impl_roots(tail(names), (if al_truthy(&(xa_trm_impl_fn_p(head(names)))) { cons(head(names), acc) } else { acc }))
    }
}

/// Extend a module's explicit `(export ...)` roots with its lowered impl methods, so `--shake` with an export list
/// never drops an impl a constrained generic or trait call still selects. A module without an explicit export list
/// is left alone: its roots are computed from the public (or user) functions, which already cover the impls.
pub fn xa_trm_keep_impls(mod_: Val) -> Val {
    let exps = xa_cmod_xcmexports(mod_);
    if exps.is_none() {
        mod_
    } else {
        let impls = xa_trm_impl_roots(xa_cmod_xcmfunord(mod_), None);
        if impls.is_none() {
            mod_
        } else {
            xa_cmod_with_v(mod_, map_put(tail(tail(tail(mod_))), 16, xa_append_fast(exps, impls)))
        }
    }
}

/// Public shake roots of a module plus every lowered impl method it defines, private (`def-`) impls included.
pub fn xa_trm_pub_impl_roots(mod_: Val) -> Val {
    xa_append_fast(
        xa_shake_collect_pub(xa_cmod_xcmfunord(mod_), xa_cmod_xcmlocals(mod_), None),
        xa_trm_impl_roots(xa_cmod_xcmfunord(mod_), None)
    )
}

/// Check whether a form's head symbol (case-insensitively) matches one of the names in `names`.
pub fn xa_xif_head_in_p(f: Val, names: Val) -> Val {
    if (pairp(f) && symbolp(head(f))) {
        let hn = string_downcase(head(f).to_string());
        xa_xif_name_in_p(hn, names)
    } else {
        None
    }
}

/// Linear membership test for a lowercased string in a list of head names.
pub fn xa_xif_name_in_p(hn: Val, names: Val) -> Val {
    if names.is_none() {
        None
    } else if (hn == head(names)) {
        true
    } else {
        xa_xif_name_in_p(hn, tail(names))
    }
}

/// Filter a list of top-level forms down to those whose head symbol appears in `names`.
pub fn xa_xif_pick(forms: Val, names: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else {
        xa_xif_pick(tail(forms), names, (if al_truthy(&(xa_xif_head_in_p(head(forms), names))) { cons(head(forms), acc) } else { acc }))
    }
}

/// Strip refinement predicates from typed parameter specs, keeping only `(param type)` or bare param names for XIF stubs.
pub fn xa_xif_strip_params(ps: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        xa_xif_strip_params(tail(ps), cons((if (pairp(p) && pairp(tail(p))) { vec![head(p), nth(1, p)] } else { p }), acc))
    }
}

/// Test whether a parameter-list entry is the `&rest` marker, which names no parameter of its own: the spec after
/// it (bare `xs` or typed `(xs (list T))`) is the one bound parameter the tail contributes.
pub fn xa_xif_rest_marker_p(p: Val) -> Val {
    (symbolp(p) && ((!p.is_none()) && (string_downcase(p.to_string()) == "&rest")))
}

/// Count the parameters an XIF1 `S` line declares, skipping `&rest` markers so a typed `&rest (xs (list T))` tail
/// is counted once, as the definition itself binds it.
pub fn xa_xif_param_count(ps: Val, n: Val) -> Val {
    if pairp(ps).is_none() {
        n
    } else if al_truthy(&(xa_xif_rest_marker_p(head(ps)))) {
        xa_xif_param_count(tail(ps), n)
    } else {
        xa_xif_param_count(tail(ps), (n + 1))
    }
}

/// Test syntactically whether any parameter in `ps` carries a type annotation `(param type ...)`.
pub fn xa_xif_params_typed_p(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else if pairp(head(ps)) {
        true
    } else {
        xa_xif_params_typed_p(tail(ps))
    }
}

/// True for the head of a Wave-T9B/T21 length-indexed packed vector type (`(f64-vec N)` .. `(u8-vec N)`), including
/// its `!`-unique and `&`-borrowed spellings. The plain `(vec T N)` form is headed by `vec`.
pub fn xa_xif_lenvec_head_p(hs: Val) -> Val {
    (
        (hs == "f64-vec") ||
        (
            (hs == "i64-vec") ||
            (
                (hs == "f32-vec") ||
                (
                    (hs == "i32-vec") ||
                    (
                        (hs == "u8-vec") ||
                        (
                            (hs == "!f64-vec") ||
                            (
                                (hs == "!i64-vec") ||
                                (
                                    (hs == "!f32-vec") ||
                                    (
                                        (hs == "!i32-vec") ||
                                        (
                                            (hs == "!u8-vec") ||
                                            (
                                                (hs == "&f64-vec") ||
                                                ((hs == "&i64-vec") || ((hs == "&f32-vec") || ((hs == "&i32-vec") || (hs == "&u8-vec"))))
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

/// True for a fixed literal or compound linear length index inside a type application, never a refinement predicate,
/// so `-> (f64-vec 16)` and `-> (f64-vec (+ N 1))` survive an XIF1 round trip with their length intact.
pub fn xa_xif_len_index_p(x: Val) -> Val {
    if (numberp(x) && f64p(x).is_none() && (x >= 0)) {
        true
    } else {
        if pairp(x) {
            if al_truthy(&(xa_proper_list_p(x))) {
                if symbolp(head(x)) {
                    if (!head(x).is_none()) {
                        {
                            let op = head(x).to_string();
                            (((op == "+") || ((op == "-") || (op == "*"))) && (pairp(tail(x)) && pairp(tail(tail(x)))))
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
    }
}

/// True when a 2-element return annotation is a packed length-indexed vector `(f64-vec len)` rather than a refinement.
pub fn xa_xif_lenvec_ret_p(rawret: Val) -> Val {
    if pairp(rawret) {
        if al_truthy(&(xa_proper_list_p(rawret))) {
            if pairp(tail(rawret)) {
                if tail(tail(rawret)).is_none() {
                    if symbolp(head(rawret)) {
                        if (!head(rawret).is_none()) {
                            if al_truthy(&(xa_xif_lenvec_head_p(string_downcase(head(rawret).to_string())))) {
                                (if (!(pairp(nth(1, rawret)))) { true } else { xa_xif_len_index_p(nth(1, rawret)) })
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
}

/// Syntactically strip a `(Type (pred ...))` return refinement without validating unknown sibling type names.
/// `(or ...)` joins the compound type heads that are never a refinement, so a union return type survives the
/// round trip; `(pid M)` needs no entry because its module argument is a bare symbol, and adding one would stop
/// a genuine `(pid (not (null result)))` refinement from being stripped. A nested union argument
/// (`(list (or i64 str))`, `(pid (or i64 str))`) is a type too: `or` heads both a union and a refinement
/// predicate, and only the predicate mentions `result`. A length-indexed `(f64-vec 16)` or `(f64-vec (+ N 1))` is a
/// type as well: its argument is a length index, so it is never read as a refinement, while a genuine refinement on
/// such a return (`((f64-vec (+ N 1)) (pred result))`) still strips to `(f64-vec (+ N 1))`.
pub fn xa_xif_strip_ret_ref(rawret: Val, fntpset: Val) -> Val {
    if (pairp(rawret) &&
        al_truthy(&(xa_proper_list_p(rawret))) &&
        pairp(tail(rawret)) &&
        tail(tail(rawret)).is_none() &&
        pairp(nth(1, rawret)) &&
        xa_xif_lenvec_ret_p(rawret).is_none()) {
        let t0 = head(rawret);
        let p0 = nth(1, rawret);
        let res_is_tp = ((!fntpset.is_none()) && (!((xa_sb_has_p("result", fntpset)).is_none())));
        let ment_res = (if res_is_tp.is_none() { xa_ret_mentions_result_p(p0) } else { None });
        if (symbolp(t0) &&
            ((string_downcase(t0.to_string()) == "values") ||
                (string_downcase(t0.to_string()) == "fn") ||
                (string_downcase(t0.to_string()) == "struct") ||
                (string_downcase(t0.to_string()) == "?") ||
                (string_downcase(t0.to_string()) == "or") ||
                (string_downcase(t0.to_string()) == "tuple") ||
                (string_downcase(t0.to_string()) == "future") ||
                (string_downcase(t0.to_string()) == "record") ||
                (string_downcase(t0.to_string()) == "!record"))) {
            rawret
        } else if al_truthy(&(xa_xif_union_type_arg_p(p0, ment_res))) {
            rawret
        } else if (al_truthy(&(ment_res)) || al_truthy(&(xa_ret_pred_head_p(p0)))) {
            t0
        } else {
            rawret
        }
    } else {
        rawret
    }
}

/// True when the second item of a 2-element return spec is a closed union type argument rather than a
/// refinement predicate, so `-> (list (or i64 str))` keeps its element type through an XIF1 stub.
pub fn xa_xif_union_type_arg_p(p0: Val, ment_res: Val) -> Val {
    (
        ment_res.is_none() &&
        (pairp(p0) && (symbolp(head(p0)) && (string_downcase(head(p0).to_string()) == "or")))
    )
}

/// Build an AVL set of lowercase type-parameter names from a generic function header tail, skipping `!e` effect
/// vars and reading the bare parameter out of a Wave-T9C constrained pair `(a Ord ...)`.
pub fn xa_xif_hdr_tpset(ps: Val, acc: Val) -> Val {
    if (pairp(ps).is_none() || al_truthy(&(xa_trmp_kw_p(head(ps))))) {
        acc
    } else {
        let p = xa_trm_hdr_tp(head(ps));
        if (symbolp(p) && xa_sym_bang_p(p).is_none()) {
            xa_xif_hdr_tpset(tail(ps), xa_avl_put(string_downcase(p.to_string()), true, acc))
        } else {
            xa_xif_hdr_tpset(tail(ps), acc)
        }
    }
}

/// Test whether a generic function header tail declares any `!e` effect variable (a constrained `(a Ord)` pair
/// never is one: effect parameters carry no trait constraints).
pub fn xa_xif_hdr_has_effvar_p(ps: Val) -> Val {
    if pairp(ps).is_none() {
        None
    } else if al_truthy(&(xa_sym_bang_p(xa_trm_hdr_tp(head(ps))))) {
        true
    } else {
        xa_xif_hdr_has_effvar_p(tail(ps))
    }
}

/// Test whether a raw type worklist contains any effect-annotated `(fn (arg...) ret !caps)` form.
pub fn xa_xif_raw_has_fn_eff_p(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if (pairp(x) &&
            symbolp(head(x)) &&
            (string_downcase(head(x).to_string()) == "fn") &&
            pairp(tail(x)) &&
            pairp(tail(tail(x))) &&
            pairp(tail(tail(tail(x)))) &&
            al_truthy(&({
                let ef = nth(3, x);
                al_or(xa_sym_bang_p(ef), || (if pairp(ef) { xa_sym_bang_p(head(ef)) } else { None }))
            }))) {
            true
        } else if pairp(x) {
            xa_xif_raw_has_fn_eff_p(cons(head(x), cons(tail(x), rem)))
        } else {
            xa_xif_raw_has_fn_eff_p(rem)
        }
    }
}

/// Map backslash, LF, and CR to single-line XIF1 escapes so S-expression payloads never break line framing.
pub fn xa_xif_esc_line_rep(c: Val) -> Val {
    if (c == 92) {
        "\\\\"
    } else if (c == 10) {
        "\\n"
    } else if (c == 13) {
        "\\r"
    } else {
        None
    }
}

/// Iteratively escape backslash, LF, and CR bytes in a formatted XIF1 line payload.
pub fn xa_xif_esc_line_loop(s: Val, i: Val, n: Val, start: Val, acc: Val) -> Val {
    if (i >= n) {
        xa_join_rev(cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
    } else {
        let r = xa_xif_esc_line_rep(al_at(s, i));
        if r.is_none() {
            xa_xif_esc_line_loop(s, (i + 1), n, start, acc)
        } else {
            xa_xif_esc_line_loop(s, (i + 1), n, (i + 1), cons(r, cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)))
        }
    }
}

/// Escape backslash, LF, and CR in an XIF1 `M` or `S` S-expression payload to preserve single-line framing.
pub fn xa_xif_esc_line(s: Val) -> Val {
    xa_xif_esc_line_loop(s, 0, s.len(), 0, None)
}

/// Return the last element of a non-empty list, or `nil` if empty.
pub fn xa_xif_last_form(xs: Val) -> Val {
    if pairp(xs).is_none() {
        None
    } else if tail(xs).is_none() {
        head(xs)
    } else {
        xa_xif_last_form(tail(xs))
    }
}

/// Build a list of `n` `'any` type symbols for synthesizing an untyped `(values any ...)` XIF1 return stub.
pub fn xa_xif_mk_anys(n: Val, acc: Val) -> Val {
    if (n <= 0) {
        acc
    } else {
        xa_xif_mk_anys((n - 1), cons(sym("any"), acc))
    }
}

/// Explicit-stack tail-recursive walker inferring a static multi-value return count (> 1) from tail expressions, or 1.
pub fn xa_xif_body_mv_count_stk(stk: Val) -> Val {
    if stk.is_none() {
        1
    } else {
        let e = head(stk);
        let rem = tail(stk);
        if (pairp(e) && symbolp(head(e))) {
            let hn = string_downcase(head(e).to_string());
            let args = tail(e);
            if (hn == "values") {
                let n = xa_list_len(args);
                if (n > 1) {
                    n
                } else {
                    xa_xif_body_mv_count_stk(rem)
                }
            } else if ((hn == "progn") || (hn == "with-arena")) {
                let laste = xa_xif_last_form(args);
                xa_xif_body_mv_count_stk((if laste.is_none() { rem } else { cons(laste, rem) }))
            } else if ((hn == "let") || (hn == "let*") || (hn == "par-let")) {
                let laste = (if pairp(tail(args)) { xa_xif_last_form(tail(args)) } else { None });
                xa_xif_body_mv_count_stk((if laste.is_none() { rem } else { cons(laste, rem) }))
            } else if ((hn == "bind") || (hn == "mv-let")) {
                let laste = if (pairp(tail(args)) && pairp(tail(tail(args)))) {
                    xa_xif_last_form(tail(tail(args)))
                } else {
                    None
                };
                xa_xif_body_mv_count_stk((if laste.is_none() { rem } else { cons(laste, rem) }))
            } else if (hn == "if") {
                let s1 = (if pairp(tail(tail(args))) { cons(nth(2, args), rem) } else { rem });
                let s2 = (if pairp(tail(args)) { cons(nth(1, args), s1) } else { s1 });
                xa_xif_body_mv_count_stk(s2)
            } else {
                xa_xif_body_mv_count_stk(rem)
            }
        } else {
            xa_xif_body_mv_count_stk(rem)
        }
    }
}

/// Infer a static multi-value return count (> 1) from an untyped function body's tail expression, or 1 if scalar/unknown.
pub fn xa_xif_body_mv_count(body: Val) -> Val {
    let e = xa_xif_last_form(body);
    if e.is_none() {
        1
    } else {
        xa_xif_body_mv_count_stk(vec![e])
    }
}

/// Canonicalizes one compound linear length AST via `xa-vlin-parse` and `xa-vlin-fmt-user` into grammar-valid user AST.
pub fn xa_xif_canon_vlin_slot(expr: Val) -> Val {
    let slot = xa_vlin_parse(expr);
    let txt = xa_vlin_fmt_user(slot);
    let fs = xa_std_parse_lisp(txt);
    if pairp(fs) {
        head(fs)
    } else {
        expr
    }
}

/// Canonicalizes compound linear lengths across a list of raw type expressions, keeping non-tail recursion mutual.
pub fn xa_xif_canon_vlin_list(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        reverse(acc)
    } else {
        xa_xif_canon_vlin_list(tail(xs), cons(xa_xif_canon_vlin_raw1(head(xs)), acc))
    }
}

/// Canonicalizes compound linear lengths in structural record items, rejecting direct compound field lengths with C9.
pub fn xa_xif_canon_vlin_rec(items: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        reverse(acc)
    } else if (symbolp(head(items)) &&
        (!head(items).is_none()) &&
        (string_downcase(head(items).to_string()) == "&open")) {
        xa_append_fast(reverse(acc), items)
    } else {
        let it = head(items);
        if (if pairp(it) {
            (if al_truthy(&(xa_proper_list_p(it))) { pairp(tail(it)) } else { None })
        } else {
            None
        }).is_none() {
            xa_xif_canon_vlin_rec(tail(items), cons(it, acc))
        } else if pairp(tail(tail(it))) {
            let fty = nth(2, it);
            let bad = xa_xao_t21_direct_vlin_len(fty);
            if (!bad.is_none()) {
                panic!("{}", concat("Type error: record field length ", concat(xa_std_format_sexp(bad), " must be a length variable or a literal")));
            } else {
                xa_xif_canon_vlin_rec(tail(items), cons(vec![nth(0, it), nth(1, it), xa_xif_canon_vlin_raw1(fty)], acc))
            }
        } else {
            let fty = nth(1, it);
            let bad = xa_xao_t21_direct_vlin_len(fty);
            if (!bad.is_none()) {
                panic!("{}", concat("Type error: record field length ", concat(xa_std_format_sexp(bad), " must be a length variable or a literal")));
            } else {
                xa_xif_canon_vlin_rec(tail(items), cons(vec![nth(0, it), xa_xif_canon_vlin_raw1(fty)], acc))
            }
        }
    }
}

/// Canonicalizes compound linear lengths inside associated-type RHS items of a `(dyn (Trait ...))` spec.
pub fn xa_xif_canon_vlin_dyn(items: Val, acc: Val) -> Val {
    if pairp(items).is_none() {
        reverse(acc)
    } else if (pairp(head(items)) &&
        al_truthy(&(xa_proper_list_p(head(items)))) &&
        (xa_list_len(head(items)) == 3) &&
        symbolp(head(head(items))) &&
        (head(head(items)).to_string() == "=")) {
        xa_xif_canon_vlin_dyn(tail(items), cons(
            vec![nth(0, head(items)), nth(1, head(items)), xa_xif_canon_vlin_raw1(nth(2, head(items)))],
            acc
        ))
    } else {
        xa_xif_canon_vlin_dyn(tail(items), cons(head(items), acc))
    }
}

/// Canonicalizes compound linear lengths inside a raw type expression into user-facing grammar-valid AST.
pub fn xa_xif_canon_vlin_raw(ty: Val) -> Val {
    if (if pairp(ty) {
        if al_truthy(&(xa_proper_list_p(ty))) {
            (symbolp(head(ty)) && (!head(ty).is_none()))
        } else {
            None
        }
    } else {
        None
    }).is_none() {
        ty
    } else {
        let hs = string_downcase(head(ty).to_string());
        if (hs == "quote") {
            ty
        } else if (al_truthy(&(xa_xao_t21_vec_head_p(hs))) && (xa_list_len(ty) == 3)) {
            let et = xa_xif_canon_vlin_raw1(nth(1, ty));
            let l0 = nth(2, ty);
            vec![head(ty), et, (if pairp(l0) { xa_xif_canon_vlin_slot(l0) } else { l0 })]
        } else if (al_truthy(&(xa_xao_t21_lenvec_head_p(hs))) && (xa_list_len(ty) == 2)) {
            let l0 = nth(1, ty);
            vec![head(ty), (if pairp(l0) { xa_xif_canon_vlin_slot(l0) } else { l0 })]
        } else if al_truthy(&(xa_xao_t21_rec_head_p(hs))) {
            cons(head(ty), xa_xif_canon_vlin_rec(tail(ty), None))
        } else if ((hs == "fn") && pairp(tail(ty)) && pairp(tail(tail(ty)))) {
            let ps = if al_truthy(&(xa_proper_list_p(nth(1, ty)))) {
                xa_xif_canon_vlin_list(nth(1, ty), None)
            } else {
                nth(1, ty)
            };
            let rt = xa_xif_canon_vlin_raw1(nth(2, ty));
            cons(head(ty), cons(ps, cons(rt, tail(tail(tail(ty))))))
        } else if ((hs == "dyn") && pairp(tail(ty)) && pairp(nth(1, ty))) {
            vec![head(ty), cons(head(nth(1, ty)), xa_xif_canon_vlin_dyn(tail(nth(1, ty)), None))]
        } else {
            cons(head(ty), xa_xif_canon_vlin_list(tail(ty), None))
        }
    }
}

/// Mutual-recursion indirection for `xa-xif-canon-vlin-raw` to preserve Stage-0 zero direct non-tail recursion.
pub fn xa_xif_canon_vlin_raw1(ty: Val) -> Val {
    xa_xif_canon_vlin_raw(ty)
}

/// Canonicalizes compound linear lengths in the type annotations of a stub parameter list.
pub fn xa_xif_canon_vlin_params(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        reverse(acc)
    } else if (pairp(head(ps)) && pairp(tail(head(ps))) && (!(stringp(nth(1, head(ps)))))) {
        xa_xif_canon_vlin_params(tail(ps), cons(cons(head(head(ps)), cons(xa_xif_canon_vlin_raw(nth(1, head(ps))), tail(tail(head(ps))))), acc))
    } else {
        xa_xif_canon_vlin_params(tail(ps), cons(head(ps), acc))
    }
}

/// Canonicalizes raw variant field types `(vname ft1 ...)` of a `__xa_data_meta` `rawvars` list.
pub fn xa_xif_canon_vlin_rawvars(rvs: Val, acc: Val) -> Val {
    if pairp(rvs).is_none() {
        reverse(acc)
    } else {
        let v = head(rvs);
        xa_xif_canon_vlin_rawvars(tail(rvs), cons(
            if (pairp(v) && pairp(tail(v))) {
                cons(head(v), xa_xif_canon_vlin_list(tail(v), None))
            } else {
                v
            },
            acc
        ))
    }
}

/// Canonicalizes compound linear lengths in published `__xa_type_meta`, `__xa_struct_meta`, `__xa_data_meta` and `__xa_newtype_meta` records.
pub fn xa_xif_canon_vlin_metas(ms: Val, acc: Val) -> Val {
    if pairp(ms).is_none() {
        reverse(acc)
    } else {
        let m = head(ms);
        let mh = (if (pairp(m) && symbolp(head(m))) { string_downcase(head(m).to_string()) } else { "" });
        let ml = (if pairp(m) { xa_list_len(m) } else { 0 });
        let nm = (if ((mh == "__xa_type_meta") && (ml >= 5)) { {
            let b1 = xa_xif_canon_vlin_raw(nth(4, m));
            if (ml == 6) {
                let mk = nth(5, m);
                let mk1 = if (pairp(mk) &&
                        symbolp(head(mk)) &&
                        (string_downcase(head(mk).to_string()) == "ctr") &&
                        pairp(tail(mk))) {
                    vec![head(mk), xa_xif_canon_vlin_raw(nth(1, mk))]
                } else {
                    mk
                };
                vec![nth(0, m), nth(1, m), nth(2, m), nth(3, m), b1, mk1]
            } else {
                vec![nth(0, m), nth(1, m), nth(2, m), nth(3, m), b1]
            }
        } } else { (if ((mh == "__xa_struct_meta") && (ml == 7)) { vec![
            nth(0, m),
            nth(1, m),
            nth(2, m),
            nth(3, m),
            nth(4, m),
            xa_xif_canon_vlin_list(nth(5, m), None),
            nth(6, m)
        ] } else { (if ((mh == "__xa_data_meta") && (ml == 7)) { vec![
            nth(0, m),
            nth(1, m),
            nth(2, m),
            nth(3, m),
            nth(4, m),
            nth(5, m),
            xa_xif_canon_vlin_rawvars(nth(6, m), None)
        ] } else { (if ((mh == "__xa_newtype_meta") && (ml == 7)) { vec![
            nth(0, m),
            nth(1, m),
            nth(2, m),
            nth(3, m),
            xa_xif_canon_vlin_raw(nth(4, m)),
            nth(5, m),
            nth(6, m)
        ] } else { m }) }) }) });
        xa_xif_canon_vlin_metas(tail(ms), cons(nm, acc))
    }
}

/// Checks whether any published metadata record in `ms` carries a Pillar C compound length or `#L:` descriptor.
pub fn xa_xif_metas_need_t21_p(ms: Val) -> Val {
    if pairp(ms).is_none() {
        None
    } else if al_truthy(&(xa_xao_t21_meta_needs_p(head(ms)))) {
        true
    } else {
        xa_xif_metas_need_t21_p(tail(ms))
    }
}

/// Format a typed, generic, unique-annotated, effect-polymorphic, untyped-MV, variadic, or generated function definition as `(cons S-line stub-ast)`
/// without validating types against incomplete single-file `stypes`, canonicalizing compound linear lengths into user-facing text.
pub fn xa_xif_sig_line_pair(f0: Val, stypes: Val, isgen: Val) -> Val {
    let f = xa_nte_user_spell(f0);
    let hdr = nth(1, f);
    let isgenfn = pairp(hdr);
    let hdn = xa_def_hdr_name(hdr);
    let sthdr = xa_trm_hdr_bare(hdr);
    let fname = (if symbolp(hdn) { string_downcase(hdn.to_string()) } else { string_downcase(hdr.to_string()) });
    let fntpset = (if al_truthy(&(isgenfn)) { xa_xif_hdr_tpset(tail(hdr), None) } else { None });
    let params = nth(2, f);
    let sig = xa_split_defun_sig(tail(tail(tail(f))));
    let hasret = head(sig);
    let rawret = if al_truthy(&(hasret)) {
        xa_xif_canon_vlin_raw(xa_rec_sort_raw(xa_xif_strip_ret_ref(nth(1, sig), fntpset)))
    } else {
        None
    };
    let hascap = nth(2, sig);
    let rawcap = nth(3, sig);
    let mv_cnt = (if al_truthy(&(hasret)) { 1 } else { xa_xif_body_mv_count(nth(4, sig)) });
    if (al_truthy(&(isgen)) ||
        al_truthy(&(isgenfn)) ||
        al_truthy(&(hasret)) ||
        al_truthy(&(xa_xif_params_typed_p(params))) ||
        (xa_rest_marker_idx(params, 0) >= 0)) {
        let sp = xa_xif_canon_vlin_params(xa_rec_sort_raw_params(xa_xif_strip_params(params, None), None), None);
        let pts = xa_xif_param_raw_types(sp, None);
        let rawtypes = (if al_truthy(&(hasret)) { cons(rawret, pts) } else { pts });
        let keep_cap = if al_truthy(&(hascap)) {
            al_or(
                (if al_truthy(&(isgenfn)) { xa_xif_hdr_has_effvar_p(tail(hdr)) } else { None }),
                || al_or(xa_xif_raw_has_fn_eff_p(rawtypes), || xa_trm_impl_fn_p(fname))
            )
        } else {
            None
        };
        let stub = (if (al_truthy(&(hasret)) && al_truthy(&(keep_cap))) { vec![sym("def"), sthdr, sp, sym("->"), rawret, rawcap, None] } else { (if al_truthy(&(hasret)) { vec![sym("def"), sthdr, sp, sym("->"), rawret, xa_xif_null_body(isgen, params, nth(4, sig))] } else { (if ((mv_cnt > 1) && al_truthy(&(keep_cap))) { vec![
            sym("def"),
            sthdr,
            sp,
            sym("->"),
            cons(sym("values"), xa_xif_mk_anys(mv_cnt, None)),
            rawcap,
            None
        ] } else { (if (mv_cnt > 1) { vec![sym("def"), sthdr, sp, sym("->"), cons(sym("values"), xa_xif_mk_anys(mv_cnt, None)), None] } else { (if al_truthy(&(keep_cap)) { vec![sym("def"), sthdr, sp, rawcap, None] } else { vec![sym("def"), sthdr, sp, None] }) }) }) }) });
        cons(
            xa_cat5(
                "S ",
                xa_xao_esc(fname),
                " ",
                (xa_xif_param_count(params, 0)).to_string(),
                concat(" ", xa_xif_esc_line(xa_std_format_sexp(stub)), "\n")
            ),
            stub
        )
    } else if (mv_cnt > 1) {
        let sp = xa_xif_strip_params(params, None);
        let stub = vec![sym("def"), sthdr, sp, sym("->"), cons(sym("values"), xa_xif_mk_anys(mv_cnt, None)), None];
        cons(
            xa_cat5(
                "S ",
                xa_xao_esc(fname),
                " ",
                (xa_xif_param_count(params, 0)).to_string(),
                concat(" ", xa_xif_esc_line(xa_std_format_sexp(stub)), "\n")
            ),
            stub
        )
    } else {
        None
    }
}

/// Stub body of a generated definition: a nullary ADT constructor (no parameters, the single generated tag-only body
/// `(__xa_vec_lit k)`) keeps that body, the proof a sibling's checker needs before it types `(C)` at an expected
/// instance (`xa-xif-record-xnull`). A user definition never reaches here with `isgen`, so its stub body stays nil.
pub fn xa_xif_null_body(isgen: Val, params: Val, body: Val) -> Val {
    if (al_truthy(&(isgen)) &&
        params.is_none() &&
        pairp(body) &&
        tail(body).is_none() &&
        al_truthy(&(xa_xif_null_lit_p(head(body))))) {
        head(body)
    } else {
        None
    }
}

/// True for a tag-only vector literal `(__xa_vec_lit k)` with an integer tag `k`.
pub fn xa_xif_null_lit_p(b: Val) -> Val {
    (
        pairp(b) &&
        (
            symbolp(head(b)) &&
            (
                (head(b).to_string() == "__xa_vec_lit") &&
                (pairp(tail(b)) && (tail(tail(b)).is_none() && (numberp(nth(1, b)) && (!(f64p(nth(1, b)))))))
            )
        )
    )
}

/// Format one function definition as an `S <name> <arity> <stub>` XIF1 line, or nil if untyped scalar.
pub fn xa_xif_sig_line(f: Val, stypes: Val, isgen: Val) -> Val {
    let pr = xa_xif_sig_line_pair(f, stypes, isgen);
    if pr.is_none() {
        None
    } else {
        head(pr)
    }
}

/// Emit deduplicated `S` signature lines while tracking whether any emitted stub uses a Pillar C compound length.
pub fn xa_xif_sig_lines_t21(defs: Val, stypes: Val, isgen: Val, seen: Val, acc: Val, t21p: Val) -> Val {
    if defs.is_none() {
        vec![acc, seen, t21p]
    } else if xa_xif_def_shape_ok_p(head(defs)).is_none() {
        xa_xif_sig_lines_t21(tail(defs), stypes, isgen, seen, acc, t21p)
    } else {
        let f = head(defs);
        let nm = string_downcase((xa_def_hdr_name(nth(1, f))).to_string());
        if al_truthy(&(xa_sb_get(nm, seen))) {
            xa_xif_sig_lines_t21(tail(defs), stypes, isgen, seen, acc, t21p)
        } else {
            let pr = xa_xif_sig_line_pair(f, stypes, isgen);
            let seen1 = xa_sb_put(nm, true, seen);
            if pr.is_none() {
                xa_xif_sig_lines_t21(tail(defs), stypes, isgen, seen1, acc, t21p)
            } else {
                xa_xif_sig_lines_t21(tail(defs), stypes, isgen, seen1, cons(head(pr), acc), (if al_truthy(&(t21p)) { t21p } else { xa_xao_t21_stub_needs_p(tail(pr)) }))
            }
        }
    }
}

/// Emit deduplicated `S` signature lines for a list of function definitions into an XIF1 accumulator.
pub fn xa_xif_sig_lines(defs: Val, stypes: Val, isgen: Val, seen: Val, acc: Val) -> Val {
    let r = xa_xif_sig_lines_t21(defs, stypes, isgen, seen, acc, None);
    cons(nth(0, r), nth(1, r))
}

/// Tests that a `def`/`defun` form is a proper list with a header, a proper parameter list (`()` included), and a body
/// tail, the only shape `xa-xif-sig-line` can stub without walking a dotted list or a bare-symbol parameter list.
pub fn xa_xif_def_shape_ok_p(f: Val) -> Val {
    if al_truthy(&(xa_proper_list_p(f))) {
        if pairp(tail(f)) {
            (if pairp(tail(tail(f))) { xa_proper_list_p(nth(2, f)) } else { None })
        } else {
            None
        }
    } else {
        None
    }
}

/// Collect all lowercase constructor names from an expanded `__xa_data_meta` variant descriptor list.
pub fn xa_xif_variant_names(vmeta: Val, acc: Val) -> Val {
    if vmeta.is_none() {
        acc
    } else {
        xa_xif_variant_names(tail(vmeta), cons(string_downcase(head(head(vmeta)).to_string()), acc))
    }
}

/// Collect type and variant trigger names from `__xa_struct_meta`/`__xa_data_meta` forms for XIF1 `T` lines.
pub fn xa_xif_meta_triggers(metas: Val, acc: Val) -> Val {
    if metas.is_none() {
        acc
    } else {
        let m = head(metas);
        if ((head(m) == sym("__xa_mod_meta")) || (head(m) == sym("__xa_data_base"))) {
            xa_xif_meta_triggers(tail(metas), acc)
        } else if (head(m) == sym("__xa_data_meta")) {
            xa_xif_meta_triggers(tail(metas), xa_xif_variant_names(nth(3, m), cons(string_downcase((nth(1, m)).to_string()), acc)))
        } else {
            xa_xif_meta_triggers(tail(metas), cons(string_downcase((nth(1, m)).to_string()), acc))
        }
    }
}

/// Collect generated function names (constructors, accessors, predicates) as XIF1 `T` trigger names.
pub fn xa_xif_def_triggers(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        xa_xif_def_triggers(tail(defs), cons(string_downcase((xa_def_hdr_name(nth(1, head(defs)))).to_string()), acc))
    }
}

/// Collect `mod:<name>` triggers for top-level `(module <name> ...)` blocks and preserved `__xa_mod_meta` records.
pub fn xa_xif_mod_triggers(forms: Val, seen: Val, acc: Val) -> Val {
    if forms.is_none() {
        cons(seen, acc)
    } else {
        let f = head(forms);
        if (pairp(f) &&
            symbolp(head(f)) &&
            al_truthy(&({
                let hn = string_downcase(head(f).to_string());
                ((hn == "module") || (hn == "__xa_mod_meta"))
            })) &&
            pairp(tail(f))) {
            let mp = string_downcase((nth(1, f)).to_string());
            if (xa_avl_get(mp, seen)).is_none() {
                xa_xif_mod_triggers(tail(forms), xa_avl_put(mp, true, seen), cons(concat("mod:", mp), acc))
            } else {
                xa_xif_mod_triggers(tail(forms), seen, acc)
            }
        } else {
            xa_xif_mod_triggers(tail(forms), seen, acc)
        }
    }
}

/// Derive `mod:<prefix>` triggers from slash-qualified symbol names when definitions were pre-flattened.
pub fn xa_xif_slash_mod_triggers(names: Val, seen: Val, acc: Val) -> Val {
    if names.is_none() {
        acc
    } else {
        let nm = head(names);
        let sl = string_find(nm, "/", 0);
        if ((sl > 0) &&
            (xa_avl_get((&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */), seen)).is_none()) {
            let mp = (&nm[0..sl] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            xa_xif_slash_mod_triggers(tail(names), xa_avl_put(mp, true, seen), cons(concat("mod:", mp), acc))
        } else {
            xa_xif_slash_mod_triggers(tail(names), seen, acc)
        }
    }
}

/// Format expanded struct/data metadata forms as `M <meta>` XIF1 lines.
pub fn xa_xif_meta_lines(metas: Val, acc: Val) -> Val {
    if metas.is_none() {
        acc
    } else {
        xa_xif_meta_lines(tail(metas), cons(concat("M ", xa_xif_esc_line(xa_std_format_sexp(head(metas))), "\n"), acc))
    }
}

/// Prepend space-separated escaped trigger names onto an accumulator for building the XIF1 `T` line.
pub fn xa_xif_join_names(ns: XaCompStrList, acc: XaCompStrList) -> XaCompStrList {
    if ns.is_none() {
        acc
    } else {
        xa_xif_join_names(tail(ns), cons(concat(" ", xa_xao_esc(head(ns))), acc))
    }
}

/// Strip function bodies across top-level forms and nested `module` blocks to accelerate module expansion during XIF extraction;
/// a dotted form list keeps its tail so the module expander reports the malformed `module` form itself.
pub fn xa_xif_strip_forms(forms: Val, acc: Val) -> Val {
    if forms.is_none() {
        reverse(acc)
    } else if pairp(forms).is_none() {
        xa_rev_prepend(acc, forms)
    } else {
        xa_xif_strip_forms(tail(forms), cons(xa_xif_strip_def(head(forms)), acc))
    }
}

/// Replace a `def`/`defun` body with `nil` while preserving its parameter list, return-type arrow, and capability clause for fast XIF extraction.
pub fn xa_xif_strip_def(f: Val) -> Val {
    if (pairp(f) && symbolp(head(f))) {
        let hn = string_downcase(head(f).to_string());
        if ((hn == "def") || (hn == "defun")) {
            if (pairp(tail(f)) && pairp(tail(tail(f))) && pairp(tail(tail(tail(f))))) {
                let tail_2 = tail(tail(tail(f)));
                let sig = xa_split_defun_sig(tail_2);
                if (al_truthy(&(head(sig))) && al_truthy(&(nth(2, sig)))) {
                    vec![head(f), nth(1, f), nth(2, f), sym("->"), nth(1, sig), nth(3, sig), None]
                } else if al_truthy(&(head(sig))) {
                    vec![head(f), nth(1, f), nth(2, f), sym("->"), nth(1, sig), None]
                } else if al_truthy(&(nth(2, sig))) {
                    vec![head(f), nth(1, f), nth(2, f), nth(3, sig), None]
                } else {
                    vec![head(f), nth(1, f), nth(2, f), None]
                }
            } else {
                f
            }
        } else if ((hn == "module") && pairp(tail(f))) {
            cons(head(f), cons(nth(1, f), xa_xif_strip_forms(tail(tail(f)), None)))
        } else if ((hn == "impl") && pairp(tail(f))) {
            cons(head(f), cons(nth(1, f), xa_xif_strip_forms(tail(tail(f)), None)))
        } else {
            f
        }
    } else {
        f
    }
}

/// Derive a module's `XIF1` cross-module interface (triggers, struct/data/type metas, and typed/unique signature stubs) for incremental XAO linking.
// !caps: (!jit !try)
pub fn xa_xao_iface(forms0: Val) -> Val {
    xa_xao_iface_core(forms0, None, None, true, None)
}

/// Interface phase 2: re-derive the interface with the sibling `(xif-meta ...)` items (`extforms` = `(items)`) the
/// unit's own compile will see, so its struct/data metas use cross-unit aliases, type names and the linker's ADT
/// tag-base pins exactly as compiled. Pins alone (no sibling metas) repeat the isolated, provisional derivation.
// !caps: (!jit !try)
pub fn xa_xao_iface_with(forms0: Val, extforms: Val) -> Val {
    let _shape = if (extforms.is_none() || (pairp(extforms) && tail(extforms).is_none())) {
        true
    } else {
        panic!("{}", "Malformed XAO extforms")
    };
    let raw_items = (if pairp(extforms) { head(extforms) } else { None });
    let _ok = xa_xao_chk_ifitems(raw_items);
    let items = xa_nte_items(raw_items);
    let _t18 = xa_tref_chk_items_t18(items, None, None);
    let ifm = xa_xif_pick_item_metas(items, None);
    xa_xao_iface_core(forms0, ifm, xa_xif_pick_dbase_pins(items, None), ifm.is_none(), None)
}

/// Module-expands a module-using unit's body-stripped forms for its interface, after the whole-program frontend scan
/// (`xa-fe-scan-forms-opts`) so a malformed form such as `(def f x -> i64 1)` inside a module gets the whole-program
/// diagnostic instead of reaching (and crashing) the module rewriter, which trusts the shapes that scan enforces.
pub fn xa_xif_expand_mod_forms(forms0: Val, ifm: Val, partial: Val) -> Val {
    let _fe = xa_fe_scan_forms_opts(forms0, None);
    xa_expand_modules_if_opt(xa_xif_strip_forms(forms0, None), ifm, partial)
}

/// Collects all lowercased symbol names appearing inside a raw type expression tree into an AVL set.
pub fn xa_xif_collect_type_syms(stk: Val, acc: Val) -> Val {
    if stk.is_none() {
        acc
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if symbolp(x) {
            xa_xif_collect_type_syms(rem, (if x.is_none() { acc } else { xa_avl_put(string_downcase(x.to_string()), true, acc) }))
        } else if pairp(x) {
            xa_xif_collect_type_syms(cons(head(x), cons(tail(x), rem)), acc)
        } else {
            xa_xif_collect_type_syms(rem, acc)
        }
    }
}

/// Collects all type symbol names referenced in parameter or return annotations of exported `udefs` so opaque private structs/ADTs stay typecheckable.
pub fn xa_xif_udefs_sig_types(defs: Val, acc: Val) -> Val {
    if defs.is_none() {
        acc
    } else {
        let f = head(defs);
        if al_truthy(&(xa_xif_def_shape_ok_p(f))) {
            xa_xif_udefs_sig_types(tail(defs), xa_xif_collect_type_syms(xa_xif_stub_raw_types(f), acc))
        } else {
            xa_xif_udefs_sig_types(tail(defs), acc)
        }
    }
}

/// Expand a macro-containing unit for interface derivation, deferring unknown sibling imports during Phase-1 (`partial`)
/// so module-private `defmacro`s expand cleanly before sibling module metadata arrives.
// !caps: !jit
pub fn xa_xif_expand_mac_forms(forms0: Val, ifm: Val, partial: Val) -> Val {
    if partial.is_none() {
        xa_expand_program_if(forms0, ifm)
    } else {
        let forms1 = xa_nt_desugar_forms(forms0);
        let forms = xa_norm_vec_lits(forms1);
        let _chk = xa_check_no_internal_syms_only_opts(forms, None);
        let _chkx = xa_umac_chk_no_xam_defs(forms);
        let _nchk = xa_mod_chk_nested_modimp(forms);
        let hasm = xa_mod_has_forms_p(forms);
        let mres = if al_truthy(&(hasm)) {
            xa_expand_modules_with_mods_ext(
                forms,
                xa_mod_ifm_types(ifm, None),
                xa_mod_ifm_mods(ifm, None),
                ifm,
                true
            )
        } else {
            cons(forms, None)
        };
        let mforms = head(mres);
        let imp_unqual = tail(mres);
        let _pchk = (if al_truthy(&(hasm)) { xa_mod_enforce_privs(mforms) } else { None });
        let _clash = xa_umac_chk_fn_macro_clash(mforms, xa_umac_top_macro_names(mforms, None));
        let _tmc = xa_tr_chk_macro_collide(mforms, ifm);
        let start_id = (xa_umac_max_mg_loop(vec![mforms], 0) + 1);
        let res = xa_umac_run_pass_core(mforms, start_id, 0, None, None, xa_umac_total_fuel(), ifm, None, imp_unqual);
        if al_truthy(&(head(res))) {
            let out0 = nth(0, tail(res));
            let hset = nth(1, tail(res));
            let out1 = (if al_truthy(&(hasm)) { xa_mod_enforce_privs(xa_mh_strip(out0)) } else { out0 });
            let _chk2 = xa_check_no_internal_ops_opts(out1, None);
            xa_nt_desugar_forms(xa_umac_prune_dead_helpers(out1, hset))
        } else {
            panic!("{}", concat("Macro expansion error: ", tail(res)));
        }
    }
}

/// Shared interface derivation; `ifm` (sibling metas, or nil in isolation) seeds alias expansion and the struct table,
/// and `pins` (linker `__xa_data_base` forms) fix the tag bases of the unit's own `data` declarations.
// !caps: (!jit !try)
pub fn xa_xao_iface_core(forms0: Val, ifm: Val, pins: Val, partial: Val, xme_p: Val) -> Val {
    let tp0 = (if al_truthy(&(xme_p)) { xa_mod_xao_xme_meta(forms0) } else { vec![forms0, None, None] });
    let forms0b = xa_nt_desugar_forms(nth(0, tp0));
    let _pgchk = xa_umac_chk_progn_defmacro_loop(xa_umac_tag_forms(forms0b, None, None));
    let has_mac = xa_umac_has_defmacro_p(forms0b);
    let has_mod = (if al_truthy(&(has_mac)) { None } else { xa_mod_has_forms_p(forms0b) });
    let mforms0 = (if al_truthy(&(has_mac)) { xa_xif_expand_mac_forms(forms0b, ifm, partial) } else { (if al_truthy(&(has_mod)) { xa_xif_expand_mod_forms(forms0b, ifm, partial) } else { forms0b }) });
    let uif = if al_truthy(&(xa_mod_has_forms_p(forms0b))) {
        xa_mod_unit_iface(forms0b, ifm)
    } else {
        cons(None, None)
    };
    let xme_mods = nth(2, tp0);
    let mod_metas = (if xme_mods.is_none() { head(uif) } else { xa_append_fast(head(uif), xme_mods) });
    let xme_priv = nth(1, tp0);
    let privmap = if xme_priv.is_none() {
        tail(uif)
    } else {
        xa_mod_priv_union(xa_avl_keys_stk(vec![xme_priv], None), xme_priv, tail(uif))
    };
    let tares = xa_ta_xif_expand_if(mforms0, ifm);
    let mforms = head(tares);
    let tmetas = tail(tares);
    let sd0 = xa_xif_pick(mforms, vec!["struct", "defstruct", "data"], None);
    let sd = (if al_truthy(&(has_mac)) { sd0 } else { xa_norm_vec_lits(sd0) });
    let init = (if al_truthy(&(partial)) { xa_avl_put("__xif_partial_fields", true, None) } else { None });
    let seed = xa_mac_seed_metas(xa_append_fast(ifm, pins), init, None);
    let alltp = tail(xa_avl_get("__all_tparams", seed));
    let stbl = xa_nt_collect_all(sd, seed, alltp);
    let exp = xa_mac_expand_top_loop(sd, stbl, cons(1, None), None);
    let sdmetas = xa_xif_pick(exp, vec!["__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"], None);
    let mod1 = xa_scan_pre_metas(sdmetas, xa_cmod_new());
    let tt = xa_cmod_typtbl(mod1);
    let stypes = (if tt.is_none() { None } else { head(tail(tt)) });
    let gdefs0 = xa_xif_pick(exp, vec!["defun"], None);
    let _rsv = xa_xao_chk_reserved_defs(xa_append_fast(mforms, gdefs0));
    let gpub = xa_mod_filter_pub_defs(gdefs0, privmap, None, None);
    let gdefs = head(gpub);
    let gpub_set = tail(gpub);
    let gpub_keys = (if privmap.is_none() { None } else { xa_avl_keys_stk(vec![gpub_set], None) });
    let udefs0 = xa_xif_pick(mforms, vec!["def", "defun"], None);
    let impl_defs0 = xa_xif_pick(xa_trxu_iface_inh(
        mforms,
        ifm,
        xa_trmp_iface_add_inherited(mforms, xa_trm_lower_impls(mforms, None))
    ), vec!["def", "defun"], None);
    let impl_defs = if privmap.is_none() {
        impl_defs0
    } else {
        head(xa_mod_filter_pub_defs(impl_defs0, privmap, None, None))
    };
    let udefs = (if impl_defs.is_none() { udefs0 } else { xa_append_fast(udefs0, impl_defs) });
    let tgen0 = xa_tgx_iface_records(forms0b, ifm, pins, privmap, partial);
    let tgen = xa_trxu_pub_recs(tgen0, privmap, xa_xif_udefs_sig_types(udefs, None), None);
    let sig_types = if privmap.is_none() {
        None
    } else {
        xa_xif_collect_type_syms(vec![tgen], xa_xif_udefs_sig_types(udefs, None))
    };
    let pub_metas = xa_xif_canon_vlin_metas(xa_mod_filter_pub_metas(
        xa_append_fast(tmetas, sdmetas),
        privmap,
        gpub_set,
        gpub_keys,
        sig_types,
        None
    ), None);
    let trmetas = xa_xif_pub_trait_metas(
        xa_trxu_metas_inh(xa_tr_metas(mforms), mforms, ifm, None),
        privmap,
        sig_types,
        None
    );
    let metas0 = xa_append_fast(mod_metas, xa_append_fast(pub_metas, xa_append_fast(trmetas, tgen)));
    let atset = xa_trat_iface_names(xa_append_fast(mforms, ifm), None);
    let r1 = xa_xif_sig_lines_t21(reverse(xa_trdyn_canon(xa_trat_iface_strip(udefs, atset, None))), stypes, None, None, None, None);
    let r2 = xa_xif_sig_lines_t21(reverse(xa_trdyn_canon(xa_trat_iface_strip(gdefs, atset, None))), stypes, true, nth(1, r1), nth(0, r1), nth(2, r1));
    let dynp = xa_trdyn_forms_use_p(vec![udefs, gdefs]);
    let feat0 = if (al_truthy(&(xa_trmp_has_meta2_p(trmetas))) ||
            al_truthy(&(xa_rec_forms_use_p(vec![udefs, gdefs, metas0]))) ||
            al_truthy(&(dynp))) {
        if (al_truthy(&(dynp)) || al_truthy(&(xa_tref_xif_t18_p(trmetas)))) {
            vec![vec![sym("__xa_xif_feat"), "t15"], vec![sym("__xa_xif_feat"), "t18"]]
        } else {
            vec![vec![sym("__xa_xif_feat"), "t15"]]
        }
    } else {
        None
    };
    let t21p = al_or(
        nth(2, r2),
        || al_or(
            xa_xif_metas_need_t21_p(metas0),
            || xa_nte_iface_t21_p(
                pub_metas,
                vec![udefs, gdefs],
                xa_nte_meta_names(xa_append_fast(sdmetas, ifm), None)
            )
        )
    );
    let feat = if al_truthy(&(t21p)) {
        xa_append_fast(feat0, vec![vec![sym("__xa_xif_feat"), "t21"]])
    } else {
        feat0
    };
    let metas = xa_append_fast(
        mod_metas,
        xa_append_fast(pub_metas, xa_append_fast(xa_append_fast(feat, trmetas), tgen))
    );
    let trigs0 = xa_tgx_trigger_names(
        tgen,
        xa_trm_form_triggers(mforms, xa_xif_def_triggers(gdefs, xa_xif_meta_triggers(pub_metas, None)))
    );
    let mtrig = xa_xif_mod_triggers((if xme_mods.is_none() { forms0b } else { xa_append_fast(forms0b, xme_mods) }), None, trigs0);
    let trigs = xa_xif_slash_mod_triggers(trigs0, head(mtrig), tail(mtrig));
    let tline = xa_join_rev(cons("\n", xa_xif_join_names(trigs, vec!["T"])));
    let mlines = xa_xif_meta_lines(metas, None);
    xa_join_rev(xa_rev_prepend(reverse(nth(0, r2)), xa_rev_prepend(reverse(mlines), vec![tline, "XIF1\n"])))
}

/// Interface items handed to xa-compile-xao: (xif-meta <meta>) / (xif-sig "<name>" <arity> <stub>)
/// Check whether a parsed XIF interface item tuple has head tag `kind` (`xif-meta` or `xif-sig`).
pub fn xa_xif_item_kind_p(it: Val, kind: Val) -> Val {
    (pairp(it) && (symbolp(head(it)) && (string_downcase(head(it).to_string()) == kind)))
}

/// Extract the list of raw `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` forms from XIF interface items (the
/// linker's `__xa_data_base` tag pins are left to `xa-xif-pick-dbase-pins`, Wave-T14 templates to `xa-tgx-pick-items`,
/// and W13-C `abi-entry` records, which are no meta forms, to `xa-xif-abi-entry-stale-items`).
pub fn xa_xif_pick_item_metas(items: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        xa_xif_pick_item_metas(tail(items), if (al_truthy(&(xa_xif_item_kind_p(it, "xif-meta"))) &&
                (!al_truthy(&(xa_xif_dbase_pin_item_p(it)))) &&
                (!(al_truthy(&(xa_tgx_meta_p(nth(1, it)))))) &&
                (!al_truthy(&(xa_xif_abi_item_p(it))))) {
            cons(nth(1, it), acc)
        } else {
            acc
        })
    }
}

/// Check whether an interface item is a linker `(xif-meta (__xa_data_base ...))` ADT tag-base pin.
pub fn xa_xif_dbase_pin_item_p(it: Val) -> Val {
    let m = nth(1, it);
    (pairp(m) && (symbolp(head(m)) && (string_downcase(head(m).to_string()) == "__xa_data_base")))
}

/// Extract the `(__xa_data_base "name" base)` pins the linker computed so this unit's own `data` declarations take the
/// same tag bases as in a whole-program build of the manifest.
pub fn xa_xif_pick_dbase_pins(items: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else {
        let it = head(items);
        xa_xif_pick_dbase_pins(tail(items), if (al_truthy(&(xa_xif_item_kind_p(it, "xif-meta"))) && al_truthy(&(xa_xif_dbase_pin_item_p(it)))) {
            cons(nth(1, it), acc)
        } else {
            acc
        })
    }
}

/// Record an external function's unique-parameter bitmask under `?xu <name>` in the module's globals map.
pub fn xa_xif_record_xu(name: Val, pu: Val, mod_: Val) -> Val {
    let umask = xa_xao_pu_mask(pu, 0, 0);
    if (umask > 0) {
        let k = concat(" ?xu ", string_downcase(name));
        let nglobs = xa_sb_put(k, umask, xa_cmod_xcmglobs(mod_));
        xa_cmod_upd(mod_, _globs, nglobs)
    } else {
        mod_
    }
}

/// Check whether any raw type expression in worklist `stk` uses a parameterized container or generic type.
/// A Wave-T9B length-indexed vector (`(f64-vec 16)` .. `(u8-vec 16)`, and their `!`-unique spellings) counts:
/// its fixed length is part of the signature a sibling unit must see, so the raw form has to be recorded.
/// `(vec T N)` needs no entry of its own, as `vec` is already a parameterized head. A Wave-T18 `&` borrow type counts
/// too, so an importer learns the borrow slot from the raw signature.
pub fn xa_xif_raw_has_param_p(stk: Val, stypes: Val) -> Val {
    if stk.is_none() {
        None
    } else {
        let x = head(stk);
        let rem = tail(stk);
        if al_truthy(&(xa_bor_type_p(x))) {
            true
        } else if (pairp(x) && symbolp(head(x)) && pairp(tail(x))) {
            let hs = string_downcase(head(x).to_string());
            if ((hs == "vec") ||
                (hs == "!vec") ||
                (hs == "list") ||
                (hs == "pvec") ||
                (hs == "map") ||
                (hs == "!map") ||
                (hs == "pair") ||
                (hs == "slice") ||
                (hs == "fn") ||
                (hs == "?") ||
                (hs == "tuple") ||
                (hs == "future") ||
                (hs == "values")) {
                true
            } else if al_truthy(&(xa_xif_lenvec_head_p(hs))) {
                true
            } else if (hs == "struct") {
                xa_xif_raw_has_param_p(rem, stypes)
            } else {
                let tm = (if stypes.is_none() { None } else { xa_sb_get_val(concat(" ?typmeta:", hs), stypes) });
                if ((!tm.is_none()) && (nth(0, tm) > 0)) {
                    true
                } else {
                    xa_xif_raw_has_param_p(xa_rev_prepend(tail(x), rem), stypes)
                }
            }
        } else if pairp(x) {
            xa_xif_raw_has_param_p(cons(head(x), cons(tail(x), rem)), stypes)
        } else {
            xa_xif_raw_has_param_p(rem, stypes)
        }
    }
}

/// Record a cross-module function's raw parameterized signature under ` ?gfn:<fname>` and optional ` ?gfntp:<fname>` (enabling ` ?has_gen` when needed).
pub fn xa_xif_record_gfn(fname: Val, rawptypes: Val, rawret: Val, hasret: Val, fntps: Val, need_gen: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st0 = (if tt.is_none() { None } else { head(tail(tt)) });
    let st1 = if ((al_truthy(&(need_gen)) || (!fntps.is_none())) &&
            (st0.is_none() || (xa_sb_get(" ?has_gen", st0)).is_none())) {
        xa_sb_put(" ?has_gen", true, st0)
    } else {
        st0
    };
    if (st1.is_none() || (xa_sb_get(" ?has_gen", st1)).is_none()) {
        mod_
    } else {
        let st2 = xa_sb_put(
            concat(" ?gfn:", fname),
            cons(rawptypes, (if al_truthy(&(hasret)) { rawret } else { None })),
            st1
        );
        let st3 = (if fntps.is_none() { st2 } else { xa_sb_put(concat(" ?gfntp:", fname), fntps, st2) });
        xa_cmod_set_typtbl(mod_, vec![ft, st3])
    }
}

/// Check whether a raw type expression in a sibling XIF stub references only types known to `stypes` or `fntpset`
/// (strictly: an unknown bare name is not assumed to be a struct).
pub fn xa_xif_type_known_p(rawt: Val, stypes: Val, fntpset: Val) -> Val {
    xa_is_type_expr_loop(vec![cons(rawt, None)], stypes, true, fntpset, true, true)
}

/// Fails closed when a sibling XIF stub type is unknown to this unit (its own and every pulled sibling's
/// struct/data/alias metas are in `stypes` by now), instead of silently erasing it to `any` or misreading
/// an alias name as a struct.
pub fn xa_xif_chk_known_type(rawt: Val, stypes: Val, fntpset: Val, name: Val) -> Val {
    if al_truthy(&(xa_xif_type_known_p(rawt, stypes, fntpset))) {
        true
    } else {
        panic!("{}", concat("Link error: interface of ", concat(name, concat(" references unknown type ", xa_std_format_sexp(rawt)))));
    }
}

/// Checks every typed parameter of a sibling XIF stub with `xa-xif-chk-known-type`; a string-spelled type
/// (`(v "!vec")`) is kept only for the uniqueness mask and drops to an untyped parameter, as before.
pub fn xa_xif_sanitize_params(ps: Val, stypes: Val, fntpset: Val, name: Val, acc: Val) -> Val {
    if ps.is_none() {
        reverse(acc)
    } else {
        let p = head(ps);
        if (pairp(p) && pairp(tail(p))).is_none() {
            xa_xif_sanitize_params(tail(ps), stypes, fntpset, name, cons(p, acc))
        } else if stringp(nth(1, p)) {
            xa_xif_sanitize_params(tail(ps), stypes, fntpset, name, cons(head(p), acc))
        } else {
            let _ok = xa_xif_chk_known_type(nth(1, p), stypes, fntpset, name);
            xa_xif_sanitize_params(tail(ps), stypes, fntpset, name, cons(p, acc))
        }
    }
}

/// Register a sibling module's `xif-sig` stub (expanding any seeded `__xa_type_meta` aliases first) into the current module.
pub fn xa_xif_apply_sig_if(name: Val, stub0: Val, ifm: Val, mod_: Val) -> Val {
    let stub = if ifm.is_none() {
        stub0
    } else {
        {
            let ex = xa_expand_type_aliases_if(vec![stub0], ifm);
            if pairp(ex) {
                head(ex)
            } else {
                stub0
            }
        }
    };
    let tt0 = xa_cmod_typtbl(mod_);
    let stypes = (if tt0.is_none() { None } else { head(tail(tt0)) });
    let hdr = (if pairp(tail(stub)) { nth(1, stub) } else { None });
    let isgenfn = pairp(hdr);
    let hinfo = (if al_truthy(&(isgenfn)) { xa_parse_fn_hdr(hdr, "Function error") } else { None });
    let fntps = (if al_truthy(&(isgenfn)) { nth(2, hinfo) } else { None });
    let fneff = (if al_truthy(&(isgenfn)) { nth(3, hinfo) } else { None });
    let fntpset = (if fntps.is_none() { None } else { xa_str_list_to_avl(fntps, None) });
    let effset = (if fneff.is_none() { None } else { xa_str_list_to_avl(fneff, None) });
    let rawparams = nth(2, stub);
    let pu0 = xa_parse_param_uniques(rawparams, None, None);
    let pu = cons(xa_bor_cap60(head(pu0), 0, None), tail(pu0));
    let params = xa_xif_sanitize_params(rawparams, stypes, fntpset, name, None);
    let pr = xa_parse_typed_params_tp(params, stypes, fntpset, None, None, None, None, None);
    let sig = xa_split_defun_sig(tail(tail(tail(stub))));
    let rawret0 = if al_truthy(&(head(sig))) {
        if al_truthy(&(xa_xif_lenvec_ret_p(nth(1, sig)))) {
            nth(1, sig)
        } else {
            head(xa_split_ret_refinement_tp(nth(1, sig), stypes, true, fntpset))
        }
    } else {
        None
    };
    let ret_ok = if al_truthy(&(head(sig))) {
        (if (!stringp(rawret0)) { xa_xif_chk_known_type(rawret0, stypes, fntpset, name) } else { None })
    } else {
        None
    };
    let rawret = (if al_truthy(&(ret_ok)) { rawret0 } else { None });
    let rtype = if al_truthy(&(ret_ok)) {
        xa_norm_type_val_in(rawret, stypes, true, fntpset, true)
    } else {
        0
    };
    let runiq = if (al_truthy(&(head(sig))) && al_truthy(&(xa_type_is_unique_p(rawret0)))) {
        xa_type_unique_base(rawret0)
    } else {
        None
    };
    let sname = (if al_truthy(&(isgenfn)) { head(hdr).to_string() } else { (if symbolp(hdr) { hdr.to_string() } else { name }) });
    let rawptypes = nth(4, pr);
    let _effok = xa_validate_fn_type_effs(
        (if al_truthy(&(ret_ok)) { cons(rawret, rawptypes) } else { rawptypes }),
        effset
    );
    let cres = (if al_truthy(&(nth(2, sig))) { xa_parse_fn_cap_spec_in(nth(3, sig), effset) } else { None });
    let fneffdecl = (if cres.is_none() { None } else { nth(1, cres) });
    let need_gen = if al_truthy(&(isgenfn)) {
        isgenfn
    } else {
        if (!fneff.is_none()) {
            true
        } else {
            if (!fneffdecl.is_none()) {
                true
            } else {
                xa_xif_raw_has_param_p((if al_truthy(&(ret_ok)) { cons(rawret, rawptypes) } else { rawptypes }), stypes)
            }
        }
    };
    let mod1 = xa_bor_record_xb(
        name,
        head(pu),
        xa_xif_record_xu(name, head(pu), xa_scan_record_fnmeta(sname, cons(tail(pu), head(pu)), runiq, None, mod_))
    );
    let mod2 = xa_xif_put_extft(name, nth(1, pr), rtype, nth(2, pr), mod1);
    let mod3 = if (sname == name) {
        mod2
    } else {
        xa_xif_put_extft(sname, nth(1, pr), rtype, nth(2, pr), mod2)
    };
    let mod4 = xa_xif_record_gfn(name, rawptypes, rawret, ret_ok, fntps, need_gen, mod3);
    let mod5 = if (sname == name) {
        mod4
    } else {
        xa_xif_record_gfn(sname, rawptypes, rawret, ret_ok, fntps, need_gen, mod4)
    };
    let mod6 = xa_scan_record_fneff(name, fneff, fneffdecl, mod5);
    let ridx = xa_rest_marker_idx(rawparams, 0);
    let mod6b = xa_xif_record_xnull(name, sname, rawparams, nth(4, sig), mod6);
    let mod7 = (if (ridx < 0) { mod6b } else { xa_xif_record_rest(name, ridx, mod6b) });
    if (sname == name) {
        mod7
    } else {
        let mod8 = xa_scan_record_fneff(sname, fneff, fneffdecl, mod7);
        if (ridx < 0) {
            mod8
        } else {
            xa_xif_record_rest(sname, ridx, mod8)
        }
    }
}

/// Records a sibling's generated nullary constructor, proven by its stub's tag-only body (`xa-xif-null-body`), under
/// `" ?xnull:<name>"` = tag, which `xa-trdyn-null-ok-p` reads for a `(C)` call no local definition answers.
pub fn xa_xif_record_xnull(name: Val, sname: Val, rawparams: Val, body: Val, mod_: Val) -> Val {
    if (rawparams.is_none() &&
        pairp(body) &&
        tail(body).is_none() &&
        al_truthy(&(xa_xif_null_lit_p(head(body))))) {
        let tt = xa_cmod_typtbl(mod_);
        let ft = (if tt.is_none() { None } else { head(tt) });
        let st = (if tt.is_none() { None } else { head(tail(tt)) });
        let k = nth(1, head(body));
        let st1 = xa_sb_put(concat(" ?xnull:", string_downcase(name)), k, st);
        xa_cmod_set_typtbl(mod_, vec![ft, xa_sb_put(concat(" ?xnull:", string_downcase(sname)), k, st1)])
    } else {
        mod_
    }
}

/// Record an imported sibling's `&rest` arity under `" ?rest:<name>"` and queue the name in `" ?rest_ext"`,
/// the list `xa-rstl-lower-cmod` reads so a cross-unit variadic call packs exactly like a same-file one.
pub fn xa_xif_record_rest(name: Val, ridx: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let ft = (if tt.is_none() { None } else { head(tt) });
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    let st1 = xa_sb_put(concat(" ?rest:", name), ridx, st);
    xa_cmod_set_typtbl(
        mod_,
        vec![ft, xa_sb_put(" ?rest_ext", cons(name, xa_sb_get_val(" ?rest_ext", st1)), st1)]
    )
}

/// Append an external function's `(ptypes . rtype)` signature to the `?extft` entry of the module's type table.
pub fn xa_xif_put_extft(name: Val, ptypes: Val, rtype: Val, hastyp: Val, mod_: Val) -> Val {
    if (al_truthy(&(hastyp)) || (!(rtype == 0))) {
        let tt = xa_cmod_typtbl(mod_);
        let ft = (if tt.is_none() { None } else { head(tt) });
        let st = (if tt.is_none() { None } else { head(tail(tt)) });
        let old = {
            let h = xa_sb_get(" ?extft", st);
            if h.is_none() {
                None
            } else {
                tail(h)
            }
        };
        xa_cmod_set_typtbl(
            mod_,
            vec![ft, xa_sb_put(" ?extft", cons(cons(name, cons(ptypes, rtype)), old), st)]
        )
    } else {
        mod_
    }
}

/// Tail-recursive worker applying all `xif-sig` items with seeded sibling `ifm` type-alias metadata, and marking every
/// `xif-ustd` name (a sibling's user definition of a stdlib function) ` ?user_std:` like a same-unit override (U4).
pub fn xa_xif_apply_sigs_loop(items: Val, ifm: Val, mod_: Val) -> Val {
    if items.is_none() {
        mod_
    } else {
        let it = head(items);
        if al_truthy(&(xa_xif_item_kind_p(it, "xif-sig"))) {
            let fx = xa_trdyn_stub_fix(nth(3, it), ifm, mod_);
            xa_xif_apply_sigs_loop(tail(items), ifm, xa_xif_apply_sig_if(nth(1, it), head(fx), ifm, tail(fx)))
        } else if al_truthy(&(xa_xif_item_kind_p(it, "xif-ustd"))) {
            xa_xif_apply_sigs_loop(tail(items), ifm, xa_scan_pre_mark_user_std(nth(1, it), mod_))
        } else {
            xa_xif_apply_sigs_loop(tail(items), ifm, mod_)
        }
    }
}

/// Raw parameter and return type expressions of an (alias-expanded) `xif-sig` stub, skipping string-spelled types.
pub fn xa_xif_stub_raw_types(stub: Val) -> Val {
    let ps = (if pairp(tail(tail(stub))) { nth(2, stub) } else { None });
    let sig = xa_split_defun_sig((if pairp(tail(tail(stub))) { tail(tail(tail(stub))) } else { None }));
    let pts = xa_xif_param_raw_types(ps, None);
    if (al_truthy(&(head(sig))) && (!(stringp(nth(1, sig))))) {
        cons(nth(1, sig), pts)
    } else {
        pts
    }
}

/// Collects the declared raw types of a stub parameter list (non-string annotations only).
pub fn xa_xif_param_raw_types(ps: Val, acc: Val) -> Val {
    if pairp(ps).is_none() {
        acc
    } else if (pairp(head(ps)) && pairp(tail(head(ps))) && (!(stringp(nth(1, head(ps)))))) {
        xa_xif_param_raw_types(tail(ps), cons(nth(1, head(ps)), acc))
    } else {
        xa_xif_param_raw_types(tail(ps), acc)
    }
}

/// Tests whether any sibling `xif-sig` stub is generic or uses a parameterized type known from the sibling metas, i.e.
/// whether applying the stubs will turn on Wave-2 (`" ?has_gen"`).
pub fn xa_xif_sigs_need_gen_p(items: Val, ifm: Val, stypes: Val) -> Val {
    if items.is_none() {
        None
    } else {
        let it = head(items);
        if al_truthy(&(xa_xif_item_kind_p(it, "xif-sig"))) {
            let stub0 = nth(3, it);
            let stub = if ifm.is_none() {
                stub0
            } else {
                {
                    let ex = xa_expand_type_aliases_if(vec![stub0], ifm);
                    if pairp(ex) {
                        head(ex)
                    } else {
                        stub0
                    }
                }
            };
            let hdr = (if pairp(tail(stub)) { nth(1, stub) } else { None });
            if (pairp(hdr) || al_truthy(&(xa_xif_raw_has_param_p(xa_xif_stub_raw_types(stub), stypes)))) {
                true
            } else {
                xa_xif_sigs_need_gen_p(tail(items), ifm, stypes)
            }
        } else {
            xa_xif_sigs_need_gen_p(tail(items), ifm, stypes)
        }
    }
}

/// Stubs are applied after the unit's own scan, but a generic/parameterized sibling stub must turn on `" ?has_gen"`
/// BEFORE it, so own functions record their raw `" ?gfn:"` signatures (and explicit `-> any` stays `any`).
pub fn xa_xif_pre_mark_gen(items: Val, ifm: Val, mod_: Val) -> Val {
    let tt = xa_cmod_typtbl(mod_);
    let st = (if tt.is_none() { None } else { head(tail(tt)) });
    if ((!st.is_none()) && al_truthy(&(xa_sb_has_p(" ?has_gen", st)))) {
        mod_
    } else if al_truthy(&(xa_xif_sigs_need_gen_p(items, ifm, st))) {
        xa_scan_pre_mark_gen(mod_)
    } else {
        mod_
    }
}

/// Expand built-in macros (`struct`/`data`/type aliases) against sibling metas and the linker's ADT tag-base pins,
/// localize module-private generated struct/data helpers, enforce reserved stdlib names on expanded defs (unless
/// compiling `std_`), resolve caller and sibling aliases for Wave-2 pre-marking, and scan.
pub fn xa_xif_scan_unit(forms: Val, objid: Val, items: Val, ifm: Val, privmap: Val, mod_: Val) -> Val {
    let _pchk = xa_check_pure_syntax(forms);
    let _nchk = xa_mod_chk_nested_modimp(forms);
    let mforms = (if al_truthy(&(xa_mod_has_forms_p(forms))) { xa_expand_modules_if(forms, ifm) } else { forms });
    let xr = xa_expand_macros_seeded_x(
        mforms,
        xa_append_fast(ifm, xa_xif_pick_dbase_pins(items, None)),
        xa_tgx_pick_items(items, None),
        privmap,
        true,
        items
    );
    let linked = tail(xr);
    let xforms = xa_tgx_globalize(
        xa_mod_localize_priv_defs(head(xr), privmap, None),
        xa_tgx_union(nth(1, linked), None),
        None
    );
    let _rsv = (if (objid == "std_") { true } else { xa_xao_chk_reserved_defs(xforms) });
    let alias_metas = xa_append_fast(ifm, xa_ta_own_metas(mforms, ifm));
    let items_2 = xa_nte_rw_items(items, ifm);
    let __th_1 = mod_;
    let __th_2 = xa_scan_pre_metas(ifm, __th_1);
    let __th_3 = xa_xif_pre_mark_gen(items_2, alias_metas, __th_2);
    let __th_4 = xa_scan_pre_metas(xforms, __th_3);
    let __th_5 = xa_scan_top_raw(xforms, __th_4);
    let __th_6 = xa_xif_apply_sigs_loop(items_2, alias_metas, __th_5);
    xa_tgx_mark_mod(linked, __th_6)
}

/// Check whether an ASCII byte is horizontal whitespace (space, tab, or CR) for manifest parsing.
pub fn xa_uxd_ws_p(ch: i64) -> bool {
    ((ch == 32) || ((ch == 9) || (ch == 13)))
}

/// Advance an index past leading horizontal whitespace in a daemon manifest line.
pub fn xa_uxd_skip_ws_l(s: String, i: i64, end: i64) -> i64 {
    if (i >= end) {
        i
    } else if al_truthy(&(xa_uxd_ws_p(al_at(s, i)))) {
        xa_uxd_skip_ws_l(s, (i + 1), end)
    } else {
        i
    }
}

/// Trim trailing horizontal whitespace from a daemon manifest line.
pub fn xa_uxd_trim_ws_r(s: String, l0: i64, i: i64) -> i64 {
    if (i <= l0) {
        i
    } else if al_truthy(&(xa_uxd_ws_p(al_at(s, (i - 1))))) {
        xa_uxd_trim_ws_r(s, l0, (i - 1))
    } else {
        i
    }
}

/// Join a base directory and relative file path for daemon manifest resolution.
pub fn xa_uxd_join_path(dir: String, rel: String) -> String {
    if (dir == ".") {
        rel
    } else if (dir == "/") {
        concat("/", rel)
    } else {
        concat(dir, concat("/", rel))
    }
}

/// Check via `sys-stat` whether a path exists and is a regular file (rejects directories, FIFOs, sockets, and devices).
// !caps: !fs-ro
pub fn xa_uxd_regfile_p(p: Val) -> Val {
    let st = sys_stat(p);
    (pairp(st) && ((nth(2, st) & 61440) == 32768))
}

/// Parse a newline-delimited manifest file (ignoring comments/blanks) and parse all referenced `.aln` source files.
// !caps: !fs-ro
pub fn xa_uxd_man_loop(text: Val, pos: Val, n: Val, mdir: Val, acc: Val) -> Val {
    if (pos >= n) {
        cons(true, reverse(acc))
    } else {
        let nl = string_find(text, "\n", pos);
        let raw_end = (if (nl < 0) { n } else { nl });
        let nxt = (if (nl < 0) { n } else { (nl + 1) });
        let l0 = xa_uxd_skip_ws_l(text, pos, raw_end);
        let l1 = xa_uxd_trim_ws_r(text, l0, raw_end);
        if ((l0 >= l1) || (al_at(text, l0) == 35)) {
            xa_uxd_man_loop(text, nxt, n, mdir, acc)
        } else {
            let entry = (&text[l0..l1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let fpath = (if (al_at(entry, 0) == 47) { entry } else { xa_uxd_join_path(mdir, entry) });
            if xa_uxd_regfile_p(fpath).is_none() {
                cons(None, concat("manifest entry not found: ", entry))
            } else {
                let pforms = xa_std_parse_lisp(read_file(fpath));
                xa_uxd_man_loop(text, nxt, n, mdir, xa_rev_prepend(pforms, acc))
            }
        }
    }
}

/// Load and parse all source files listed in a compiler-daemon manifest file.
// !caps: !fs-ro
pub fn xa_uxd_read_manifest(mpath: Val, cwd: Val) -> Val {
    if xa_uxd_regfile_p(mpath).is_none() {
        cons(None, concat("manifest file not found: ", mpath))
    } else {
        let text = read_file(mpath);
        xa_uxd_man_loop(text, 0, text.len(), cwd, None)
    }
}

/// Replace CR/LF bytes with spaces so daemon protocol replies remain single-line framed.
pub fn xa_uxd_one_line_loop(s: String, i: i64, n: i64, acc: XaCompStrList) -> String {
    if (i >= n) {
        xa_join_rev(acc)
    } else {
        let c = al_at(s, i);
        let p = if ((c == 10) || (c == 13)) {
            " "
        } else {
            (&s[i..(i + 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        };
        xa_uxd_one_line_loop(s, (i + 1), n, cons(p, acc))
    }
}

/// Sanitize an arbitrary message string into a single-line daemon response.
pub fn xa_uxd_one_line(s: String) -> String {
    xa_uxd_one_line_loop(s, 0, s.len(), None)
}

/// Write a bounded-timeout reply to a client Unix socket fd and close it.
// !caps: !net
pub fn xa_uxd_reply_close(cfd: Val, msg: Val) -> Val {
    let _ = unix_write_bounded(cfd, msg, 2000);
    unix_close(cfd)
}

/// Verify a single capability token requested for daemon eval is empty or `none`.
pub fn xa_uxd_eval_cap_safe_p(c: String) -> bool {
    ((c == "") || (c == "none"))
}

/// Verify every comma-separated capability token in a daemon eval request is safe (`none`).
pub fn xa_uxd_eval_caps_list_ok_p(xs: XaCompStrList) -> bool {
    if xs.is_none() {
        true
    } else if al_truthy(&(xa_uxd_eval_cap_safe_p(head(xs)))) {
        xa_uxd_eval_caps_list_ok_p(tail(xs))
    } else {
        None
    }
}

/// Reject any daemon `(eval ...)` request asking for capabilities beyond `none`.
pub fn xa_uxd_eval_caps_ok_p(caps: Val) -> Val {
    if caps.is_none() {
        true
    } else if stringp(caps) {
        if ((caps == "") || (caps == "none")) {
            true
        } else {
            xa_uxd_eval_caps_list_ok_p(xa_split_comma(caps))
        }
    } else {
        None
    }
}

/// Check that a daemon compile request path is a non-empty absolute path starting with `/`.
pub fn xa_uxd_absolute_path_p(path: Val) -> Val {
    (stringp(path) && ((path.len() > 0) && (al_at(path, 0) == 47)))
}

/// Validate a 13- or 14-element `compile-v2` daemon request (compiler binary fingerprint and absolute paths) and
/// read/parse its source or manifest.
// !caps: !fs
pub fn xa_uxd_read_compile_req(req: Val, fingerprint: Val) -> Val {
    let rlen = xa_list_len(req);
    if (((!(rlen == 13)) && (!(rlen == 14))) || (!(nth(11, req) == fingerprint))) {
        cons(None, "bad compile request or compiler identity mismatch")
    } else {
        let src_path = nth(1, req);
        let out_path = nth(2, req);
        let is_man = nth(9, req);
        if (xa_uxd_absolute_path_p(src_path).is_none() ||
            xa_uxd_absolute_path_p(out_path).is_none() ||
            (xa_uxd_absolute_path_p(nth(12, req))).is_none()) {
            cons(None, "bad compile paths")
        } else if al_truthy(&({
            let st = sys_lstat(out_path);
            (pairp(st) && (!((nth(2, st) & 61440) == 32768)))
        })) {
            cons(None, "refusing symlink or non-regular output path")
        } else if al_truthy(&(is_man)) {
            xa_uxd_read_manifest(src_path, nth(12, req))
        } else if xa_uxd_regfile_p(src_path).is_none() {
            cons(None, "file not found")
        } else {
            cons(true, xa_std_parse_lisp(read_file(src_path)))
        }
    }
}

/// Compile the `(forms . privmap)` of `xa-expand-user-macros-try` for a daemon `compile-v2` request through the AIR
/// x86-64 pipeline (request caps, shake, -O2, contracts, trace, and `--no-typecheck`/`--strict-types`, as the cold
/// `alien` build) and write the ELF.
// !caps: (!jit !try !fs)
pub fn xa_uxd_handle_compile_air(fpm: Val, req: Val) -> Val {
    let caps = nth(3, req);
    let trace_fn = nth(8, req);
    let tfn = (if (stringp(trace_fn) && (trace_fn.len() > 0)) { trace_fn } else { None });
    let tc_raw = xa_nth_safe(13, req);
    let tc_mode = (if al_eq(tc_raw, sym("strict")) { sym("strict") } else { (if (!tc_raw.is_none()) { true } else { None }) });
    let cmod = xa_air_prep_cmod_tc(
        head(fpm),
        (if caps.is_none() { "all" } else { caps }),
        nth(4, req),
        nth(10, req),
        nth(5, req),
        nth(6, req),
        nth(7, req),
        tfn,
        true,
        tc_mode,
        (if tail(fpm).is_none() { true } else { tail(fpm) })
    );
    let packed = xa_compile_air_m4b_cmod_elf(cmod, nth(10, req));
    let _ = xa_write_elf_raw(nth(2, req), packed);
    concat("OK ", concat(head(packed).to_string(), "\n"))
}

/// Error payload of a failed `xa-try` (or an error message) as text.
pub fn xa_uxd_err_text(v: Val) -> Val {
    if stringp(v) {
        v
    } else {
        format_sexp(v)
    }
}

/// Single-line `ERR <msg>` daemon reply for an error payload.
pub fn xa_uxd_err_line(v: Val) -> Val {
    concat("ERR ", concat(xa_uxd_one_line(xa_uxd_err_text(v)), "\n"))
}

/// Compile a prepared request inside `xa-try` and return its `OK <bytes>` / `ERR <msg>` reply line.
// !caps: (!jit !try !fs)
pub fn xa_uxd_compile_air_reply(req: Val, fpm: Val) -> Val {
    let res = xa_try(
        (|| {
            xa_uxd_handle_compile_air(fpm, req)
        })
    );
    if (al_at(res, 0) == sym("ok")) {
        al_at(res, 1)
    } else {
        xa_uxd_err_line(al_at(res, 1))
    }
}

/// Parse and clamp a 7- or 8-element daemon `(eval ...)` request (checking capability safety, mem/step caps, and optional typecheck mode `nil`/`t`/`strict`).
pub fn xa_uxd_eval_parse(req: Val) -> Val {
    let rlen = xa_list_len(req);
    if ((!(rlen == 7)) && (!(rlen == 8))) {
        cons(None, "bad eval request")
    } else {
        let forms_raw = nth(1, req);
        let fn_name = nth(2, req);
        let args_raw = nth(3, req);
        let caps = nth(4, req);
        let mb_raw = nth(5, req);
        let ms_raw = nth(6, req);
        let tc_raw = xa_nth_safe(7, req);
        let tc_mode = (if al_eq(tc_raw, sym("strict")) { sym("strict") } else { (if (!tc_raw.is_none()) { true } else { None }) });
        if stringp(fn_name).is_none() {
            cons(None, "bad eval fn name")
        } else if xa_uxd_eval_caps_ok_p(caps).is_none() {
            cons(None, "eval daemon forbids requested capability")
        } else {
            let max_bytes = if (numberp(mb_raw) && (mb_raw > 0)) {
                (if (mb_raw > 67108864) { 67108864 } else { mb_raw })
            } else {
                1048576
            };
            let max_steps = if (numberp(ms_raw) && (ms_raw > 0)) {
                (if (ms_raw > 10000000) { 10000000 } else { ms_raw })
            } else {
                1000000
            };
            let forms = (if stringp(forms_raw) { xa_std_parse_lisp(forms_raw) } else { forms_raw });
            let args = if stringp(args_raw) {
                if ((args_raw == "") || (args_raw == "()")) {
                    None
                } else {
                    {
                        let ap = xa_std_parse_lisp(args_raw);
                        if ap.is_none() {
                            None
                        } else {
                            head(ap)
                        }
                    }
                }
            } else {
                args_raw
            };
            cons(
                true,
                vec![
                    forms,
                    fn_name,
                    args,
                    (if caps.is_none() { "none" } else { caps }),
                    max_bytes,
                    max_steps,
                    tc_mode
                ]
            )
        }
    }
}

/// Worker-side evaluator running a single parsed `(eval ...)` request inside `xa-jit-sandbox` and formatting `OK`/`ERR`.
// !caps: !jit
pub fn xa_uxd_run_eval(line: Val) -> Val {
    let parsed = xa_std_parse_lisp(line);
    if (pairp(head(parsed)).is_none() ||
        al_truthy(&(tail(parsed))) ||
        (!(al_eq(head(head(parsed)), sym("eval"))))) {
        "ERR bad eval request"
    } else {
        let p = xa_uxd_eval_parse(head(parsed));
        if head(p).is_none() {
            concat("ERR ", tail(p))
        } else {
            let spec = tail(p);
            let res = xa_jit_sandbox(nth(0, spec), nth(1, spec), nth(2, spec), nth(3, spec), nth(4, spec), nth(5, spec));
            if (al_at(res, 0) == sym("ok")) {
                concat("OK ", xa_uxd_one_line(format_sexp(al_at(res, 1))))
            } else {
                let value = al_at(res, 1);
                concat("ERR ", xa_uxd_one_line((if stringp(value) { value } else { format_sexp(value) })))
            }
        }
    }
}

/// Entry point invoked in an isolated `prlimit`/`timeout` subprocess (`--call xa-uxd-eval-worker`) to run one eval line from stdin.
// !caps: (!io !jit)
pub fn xa_uxd_eval_worker() -> Val {
    xa_uxd_run_eval(read_line())
}

/// Inspect a raw daemon `(eval ...)` wire line via pure `xa-std-parse-lisp-try` to decode its optional 8th element (`nil`, `t`, or `strict`).
pub fn xa_uxd_eval_tc_mode(line: String) -> Val {
    let pres = xa_std_parse_lisp_try(line);
    if (!(al_eq(al_at(pres, 0), sym("ok")))) {
        None
    } else {
        let parsed = al_at(pres, 1);
        if (pairp(head(parsed)) && tail(parsed).is_none() && al_eq(head(head(parsed)), sym("eval"))) {
            let v = xa_nth_safe(7, head(parsed));
            if al_eq(v, sym("strict")) {
                sym("strict")
            } else if (!v.is_none()) {
                true
            } else {
                None
            }
        } else {
            None
        }
    }
}

/// Spawn a CPU/AS/time-bounded child compiler subprocess to execute a daemon `(eval ...)` request safely.
// !caps: (!exec !net)
pub fn xa_uxd_handle_eval(cfd: Val, line: String) -> Val {
    let tcm = xa_uxd_eval_tc_mode(line);
    let cmd = (if al_eq(tcm, sym("strict")) { "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --strict-types --call xa-uxd-eval-worker" } else { (if (!tcm.is_none()) { "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --no-typecheck --call xa-uxd-eval-worker" } else { "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --call xa-uxd-eval-worker" }) });
    let res = sys_exec(vec!["/bin/sh", "-c", cmd], concat(line, "\n"));
    let out = head(tail(res));
    if ((head(res) == 0) && (out.len() > 0) && (out.len() <= 262144)) {
        xa_uxd_reply_close(cfd, concat(xa_uxd_one_line(out), "\n"))
    } else {
        xa_uxd_reply_close(cfd, "ERR eval worker failed or exceeded a resource limit\n")
    }
}

/// Parse one `(compile-v2 ...)` wire line (pure `xa-std-parse-lisp-try`), validate it under `xa-try`, read its sources
/// and expand user macros: `(t req forms . privmap)` or `(nil . err-msg)`.
// !caps: (!try !fs !jit)
pub fn xa_uxd_prep_compile(line: String, fingerprint: Val) -> Val {
    let pres = xa_std_parse_lisp_try(line);
    if (!(al_eq(al_at(pres, 0), sym("ok")))) {
        cons(None, "parse error")
    } else {
        let parsed = al_at(pres, 1);
        if (!(pairp(head(parsed)) && tail(parsed).is_none() && al_eq(head(head(parsed)), sym("compile-v2")))) {
            cons(None, "bad compile request")
        } else {
            let req = head(parsed);
            let rres = xa_try(
                (|| {
                    xa_uxd_read_compile_req(req, fingerprint)
                })
            );
            if (!(al_at(rres, 0) == sym("ok"))) {
                cons(None, xa_uxd_err_text(al_at(rres, 1)))
            } else if (head(al_at(rres, 1))).is_none() {
                cons(None, tail(al_at(rres, 1)))
            } else {
                let ures = xa_expand_user_macros_try(tail(al_at(rres, 1)));
                if head(ures).is_none() {
                    ures
                } else {
                    cons(true, cons(req, tail(ures)))
                }
            }
        }
    }
}

/// Handle the control commands of one request line (`(ping)`, `(identity)`, `(eval ...)`, oversized and unknown
/// requests reply and return t; `(quit)` replies and returns nil); a `(compile-v2 ...)` line returns 'compile.
// !caps: (!exec !net)
pub fn xa_uxd_dispatch_control(cfd: Val, line: Val, fingerprint: Val) -> Val {
    if (line == "(ping)") {
        let _ = xa_uxd_reply_close(cfd, "PONG\n");
        true
    } else if (line == "(identity)") {
        let _ = xa_uxd_reply_close(cfd, concat("PONG ", concat(fingerprint, "\n")));
        true
    } else if (line == "(quit)") {
        let _ = xa_uxd_reply_close(cfd, "BYE\n");
        None
    } else if (line.len() > 65535) {
        let _ = xa_uxd_reply_close(cfd, "ERR daemon request too large\n");
        true
    } else if al_truthy(&(string_eq_at(line, 0, "(eval "))) {
        let _ = xa_uxd_handle_eval(cfd, line);
        true
    } else if al_truthy(&(string_eq_at(line, 0, "(compile-v2 "))) {
        sym("compile")
    } else {
        let _ = xa_uxd_reply_close(cfd, "ERR unknown command\n");
        true
    }
}

/// Route one daemon request: control and eval commands plus compiles; returns nil after `(quit)`.
// !caps: (!exec !net !try !fs !jit)
pub fn xa_uxd_dispatch_air(cfd: Val, line: Val, fingerprint: Val) -> Val {
    let ctl = xa_uxd_dispatch_control(cfd, line, fingerprint);
    if (!(al_eq(ctl, sym("compile")))) {
        ctl
    } else {
        let pr = xa_uxd_prep_compile(line, fingerprint);
        let _ = xa_uxd_reply_close(cfd, if al_truthy(&(head(pr))) {
            xa_uxd_compile_air_reply(head(tail(pr)), tail(tail(pr)))
        } else {
            xa_uxd_err_line(tail(pr))
        });
        true
    }
}

/// Close the daemon's listening socket and unlink its path (after `(quit)` or an accept failure), returning 0.
// !caps: (!net !fs)
pub fn xa_uxd_shutdown(lfd: Val, sock_path: Val) -> Val {
    let _ = unix_close(lfd);
    let _2 = sys_unlink(sock_path);
    0
}

/// Accept loop of the warm compile daemon: serve one bounded request line per connection until `(quit)`.
// !caps: (!exec !net !try !fs !jit)
pub fn xa_uxd_loop_air(lfd: Val, sock_path: Val, fingerprint: Val) -> Val {
    let cfd = unix_accept(lfd);
    if cfd.is_none() {
        xa_uxd_shutdown(lfd, sock_path)
    } else {
        let line = unix_read_line_bounded(cfd, 65535, 2000);
        if (line.is_none() || (line.len() == 0)) {
            let _ = unix_close(cfd);
            xa_uxd_loop_air(lfd, sock_path, fingerprint)
        } else if al_truthy(&(xa_uxd_dispatch_air(cfd, line, fingerprint))) {
            xa_uxd_loop_air(lfd, sock_path, fingerprint)
        } else {
            xa_uxd_shutdown(lfd, sock_path)
        }
    }
}

/// Fingerprint this daemon's own executable (`stat` of `/proc/$PPID/exe` from a child shell) as `dev:ino:size:mtime`.
// !caps: !exec
pub fn xa_uxd_self_fingerprint() -> Val {
    let identity = sys_exec(vec!["/bin/sh", "-c", "exec /usr/bin/stat -Lc '%d:%i:%s:%Y' -- \"/proc/$PPID/exe\""], "");
    if (!(head(identity) == 0)) {
        panic!("{}", "could not fingerprint running compiler");
    } else {
        let fp = head(tail(identity));
        (&fp[0..(fp.len() - 1)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }
}

/// Warm compiler daemon (`alien --daemon-start`): listens on `sock-path` and serves AIR x86-64 compiles, evals and
/// control requests.
// !caps: (!exec !net !try !fs !jit)
pub fn xa_unix_daemon_serve_air(sock_path: Val) -> Val {
    let fingerprint = xa_uxd_self_fingerprint();
    let lfd = unix_listen(sock_path);
    if lfd.is_none() {
        panic!("{}", concat("unix-listen failed: ", sock_path));
    } else {
        xa_uxd_loop_air(lfd, sock_path, fingerprint)
    }
}

/// Format a non-negative integer as a Lean 4 `Nat` literal (defaulting invalid values to `999` to fail closed).
pub fn xa_lean_nat(n: Val) -> Val {
    if (numberp(n) && (n >= 0)) {
        n.to_string()
    } else {
        "999"
    }
}

/// Format a signed integer as a Lean 4 `Int` literal (parenthesizing negatives; invalid values emit out-of-range sentinel).
pub fn xa_lean_int(n: Val) -> Val {
    if numberp(n).is_none() {
        "18446744073709551616"
    } else if (n < 0) {
        xa_cat3("(", n.to_string(), ")")
    } else {
        n.to_string()
    }
}

/// Emit a `.invalidOp` Lean 4 `RawEncCheck` record so unrecognized/unresolved IR opcodes fail verification closed.
pub fn xa_lean_push_invalid(op: Val, acc: Val) -> Val {
    cons(concat(".invalidOp ", xa_lean_nat(op)), acc)
}

/// Emit a `.branchRel` Lean 4 `RawEncCheck` with the resolved 32-bit PC-relative displacement.
pub fn xa_lean_push_br(op: Val, lbl: Val, nextva: Val, tbl: Val, acc: Val) -> Val {
    let dst = xa_sb_get_val(lbl, tbl);
    if dst.is_none() {
        xa_lean_push_invalid(op, acc)
    } else {
        let rel = (dst - nextva);
        cons(xa_cat4(".branchRel ", xa_lean_nat(op), " ", xa_lean_int(rel)), acc)
    }
}

/// Emit a `.branchRel8` Lean 4 `RawEncCheck` with the resolved 8-bit short-branch displacement.
pub fn xa_lean_push_br8(op: Val, lbl: Val, nextva: Val, tbl: Val, acc: Val) -> Val {
    let dst = xa_sb_get_val(lbl, tbl);
    if dst.is_none() {
        xa_lean_push_invalid(op, acc)
    } else {
        let rel = (dst - nextva);
        cons(xa_cat4(".branchRel8 ", xa_lean_nat(op), " ", xa_lean_int(rel)), acc)
    }
}

/// Emit a `.regReg` Lean 4 `RawEncCheck` recording opcode and register operand indices.
pub fn xa_lean_push_regreg(op: Val, dst: Val, src: Val, acc: Val) -> Val {
    cons(
        xa_cat5(".regReg ", xa_lean_nat(op), " ", xa_lean_nat(dst), concat(" ", xa_lean_nat(src))),
        acc
    )
}

/// Emit a `.regMem` Lean 4 `RawEncCheck` recording opcode, register, base register, and displacement.
pub fn xa_lean_push_regmem(op: Val, reg: Val, base: Val, disp: Val, acc: Val) -> Val {
    let p1 = xa_cat5(".regMem ", xa_lean_nat(op), " ", xa_lean_nat(reg), " ");
    cons(xa_cat4(p1, xa_lean_nat(base), " ", xa_lean_int(disp)), acc)
}

/// Emit a `.memImm32` Lean 4 `RawEncCheck` for a `mov qword [base+disp], imm32` store (opcode 142 `mov-mi64`, e.g. the
/// `-O2` GC slot-count stores and nil fills of `xa-gcd-rewrite`), recording base register, displacement, and immediate.
pub fn xa_lean_push_memimm(op: Val, base: Val, disp: Val, imm: Val, acc: Val) -> Val {
    let p1 = xa_cat5(".memImm32 ", xa_lean_nat(op), " ", xa_lean_nat(base), " ");
    cons(xa_cat4(p1, xa_lean_int(disp), " ", xa_lean_int(imm)), acc)
}

/// Emit a `.sibOp` Lean 4 `RawEncCheck` recording opcode, register, base, index, scale, and displacement.
pub fn xa_lean_push_sib(op: Val, reg: Val, base: Val, idx: Val, scale: Val, disp: Val, acc: Val) -> Val {
    let p1 = xa_cat5(".sibOp ", xa_lean_nat(op), " ", xa_lean_nat(reg), " ");
    let p2 = xa_cat5(xa_lean_nat(base), " ", xa_lean_nat(idx), " ", xa_lean_nat(scale));
    cons(xa_cat4(p1, p2, " ", xa_lean_int(disp)), acc)
}

/// Emit a `.vexOp` Lean 4 `RawEncCheck` recording a 3-register AVX/VEX opcode and operand register indices.
pub fn xa_lean_push_vex(op: Val, dst: Val, src1: Val, src2: Val, acc: Val) -> Val {
    let p1 = xa_cat5(".vexOp ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ");
    cons(xa_cat4(p1, xa_lean_nat(src1), " ", xa_lean_nat(src2)), acc)
}

/// Emit a `.vexImm` Lean 4 `RawEncCheck` recording a VEX opcode with an 8-bit immediate.
pub fn xa_lean_push_veximm(op: Val, dst: Val, src: Val, imm8: Val, acc: Val) -> Val {
    let p1 = xa_cat5(".vexImm ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ");
    cons(xa_cat4(p1, xa_lean_nat(src), " ", xa_lean_nat(imm8)), acc)
}

/// Emit a `.aluImm32` Lean 4 `RawEncCheck` recording an ALU/TLS immediate instruction.
pub fn xa_lean_push_aluimm(op: Val, dst: Val, imm: Val, acc: Val) -> Val {
    let p1 = xa_cat5(".aluImm32 ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ");
    cons(concat(p1, xa_lean_int(imm)), acc)
}

/// Emit a `.shiftImm` Lean 4 `RawEncCheck` recording a shift-by-immediate instruction.
pub fn xa_lean_push_shiftimm(op: Val, dst: Val, imm: Val, acc: Val) -> Val {
    let p1 = xa_cat5(".shiftImm ", xa_lean_nat(op), " ", xa_lean_nat(dst), " ");
    cons(concat(p1, xa_lean_int(imm)), acc)
}

/// Emit a `.movImm64` Lean 4 `RawEncCheck` recording a 64-bit immediate move.
pub fn xa_lean_push_movimm(dst: Val, imm: Val, acc: Val) -> Val {
    cons(xa_cat4(".movImm64 ", xa_lean_nat(dst), " ", xa_lean_int(imm)), acc)
}

/// Translate one x86-64 IR instruction at virtual address `va` into Lean 4 `RawEncCheck` encoding-bounds obligations
/// (`setcc r8` / `movzx r32, r8` / `bswap r32` as one-register `.regReg`; `lea` with base+index*2^scale+disp32 as `.sibOp`;
/// `vmovapd ymm, ymm` as a two-register `.vexOp`; `mov qword gs:[disp32], imm32` as a base-0 `.memImm32`).
pub fn xa_lean_inst_checks(ins: Val, va: Val, tbl: Val, acc: Val) -> Val {
    let op = head(ins);
    match op {
        0 | 21 | 46 | 48 | 49 | 50 | 51 | 52 | 53 | 54 | 55 | 68 | 75 | 103 | 104 | 105 | 243 | 244 => {
            acc
        }
        191 => {
            if (tail(ins).is_none() ||
                (tail(tail(ins)).is_none() &&
                    numberp(nth(1, ins)) &&
                    (!(f64p(nth(1, ins)))) &&
                    (nth(1, ins) >= 0) &&
                    (nth(1, ins) <= 31))) {
                acc
            } else {
                xa_lean_push_invalid(191, acc)
            }
        }
        47 => {
            if (!(al_truthy(&(xa_sb_has_p(nth(1, ins), tbl))))) {
                xa_lean_push_invalid(47, acc)
            } else {
                acc
            }
        }
        1 | 22 | 23 | 24 | 25 | 26 | 27 | 28 | 29 | 30 | 37 | 56 | 69 | 78 | 189 | 139 | 79 | 80 | 82 | 83 | 84 | 85 | 86 | 87 | 88 | 89 | 90 | 91 | 92 | 93 | 94 | 99 | 100 | 101 | 102 | 116 | 117 | 118 | 119 | 132 | 133 | 152 | 153 | 154 | 156 | 158 | 159 | 160 | 163 | 168 | 184 | 185 => {
            xa_lean_push_regreg(op, nth(1, ins), nth(2, ins), acc)
        }
        2 | 14 | 38 | 81 | 95 | 97 | 106 | 111 | 114 | 121 | 126 | 127 | 134 | 135 | 143 => {
            xa_lean_push_regmem(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        3 | 39 | 72 | 73 | 74 | 96 | 98 | 107 | 115 | 122 | 128 | 136 | 144 | 151 => {
            xa_lean_push_regmem(op, nth(3, ins), nth(1, ins), nth(2, ins), acc)
        }
        4 => {
            xa_lean_push_movimm(nth(1, ins), nth(2, ins), acc)
        }
        142 => {
            xa_lean_push_memimm(142, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        5 => {
            xa_lean_push_br(5, nth(2, ins), (va + 6), tbl, acc)
        }
        6 => {
            xa_lean_push_br8(6, nth(2, ins), (va + 2), tbl, acc)
        }
        7 => {
            xa_lean_push_br(7, nth(1, ins), (va + 5), tbl, acc)
        }
        8 => {
            xa_lean_push_br8(8, nth(1, ins), (va + 2), tbl, acc)
        }
        9 => {
            xa_lean_push_br(9, nth(1, ins), (va + 5), tbl, acc)
        }
        10 | 11 | 12 | 13 | 31 | 32 | 33 | 70 => {
            xa_lean_push_aluimm(op, nth(1, ins), nth(2, ins), acc)
        }
        15 | 16 => {
            let a1 = xa_lean_push_regreg(op, nth(1, ins), nth(1, ins), acc);
            xa_lean_push_br(op, nth(2, ins), (va + 7), tbl, a1)
        }
        17 => {
            let a1 = xa_lean_push_regreg(17, nth(2, ins), nth(2, ins), acc);
            xa_lean_push_br(17, nth(1, ins), (va + 7), tbl, a1)
        }
        18 | 19 | 57 | 58 | 59 | 60 | 61 | 62 | 63 | 64 | 65 | 66 | 238 | 67 | 138 | 207 => {
            xa_lean_push_regreg(op, nth(1, ins), nth(1, ins), acc)
        }
        20 => {
            xa_lean_push_aluimm(20, 0, nth(1, ins), acc)
        }
        34 | 35 | 36 | 137 | 183 => {
            xa_lean_push_shiftimm(op, nth(1, ins), nth(2, ins), acc)
        }
        40 => {
            xa_lean_push_sib(40, nth(1, ins), nth(2, ins), nth(3, ins), 0, xa_idx_disp(ins), acc)
        }
        41 => {
            xa_lean_push_sib(41, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
        }
        42 => {
            xa_lean_push_sib(42, nth(1, ins), nth(2, ins), nth(3, ins), 2, xa_idx_disp(ins), acc)
        }
        120 => {
            xa_lean_push_sib(120, nth(1, ins), nth(2, ins), nth(3, ins), 2, xa_idx_disp(ins), acc)
        }
        43 => {
            xa_lean_push_sib(43, nth(3, ins), nth(1, ins), nth(2, ins), 2, xa_idx_disp(ins), acc)
        }
        44 => {
            xa_lean_push_sib(44, nth(1, ins), nth(2, ins), nth(3, ins), 3, xa_idx_disp(ins), acc)
        }
        45 => {
            xa_lean_push_sib(45, nth(3, ins), nth(1, ins), nth(2, ins), 3, xa_idx_disp(ins), acc)
        }
        187 => {
            xa_lean_push_sib(187, nth(1, ins), nth(2, ins), nth(3, ins), 0, xa_idx_disp(ins), acc)
        }
        188 => {
            xa_lean_push_sib(188, nth(3, ins), nth(1, ins), nth(2, ins), 0, xa_idx_disp(ins), acc)
        }
        196 | 197 => {
            xa_lean_push_sib(op, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
        }
        210 | 211 => {
            if (!(numberp(nth(6, ins)) && (!(f64p(nth(6, ins)))) && (nth(6, ins) >= 0) && (nth(6, ins) <= 3))) {
                xa_lean_push_invalid(op, acc)
            } else if (op == 210) {
                xa_lean_push_sib(210, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
            } else {
                xa_lean_push_sib(211, nth(3, ins), nth(1, ins), nth(2, ins), nth(5, ins), nth(4, ins), acc)
            }
        }
        190 => {
            if al_truthy(&(xa_be_x64_rmw_alu_p(nth(5, ins)))) {
                xa_lean_push_sib(190, nth(3, ins), nth(1, ins), nth(2, ins), 0, nth(4, ins), acc)
            } else {
                xa_lean_push_invalid(190, acc)
            }
        }
        71 => {
            xa_lean_push_aluimm(71, nth(2, ins), nth(1, ins), acc)
        }
        76 | 145 => {
            xa_lean_push_regreg(op, nth(2, ins), nth(3, ins), acc)
        }
        148 => {
            xa_lean_push_sib(148, nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins), acc)
        }
        77 => {
            let a1 = xa_lean_push_regreg(77, nth(1, ins), nth(2, ins), acc);
            xa_lean_push_aluimm(77, nth(1, ins), nth(3, ins), a1)
        }
        108 | 109 | 110 | 113 | 123 | 124 | 125 | 129 | 130 | 131 | 161 | 162 | 212 | 213 => {
            xa_lean_push_vex(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        112 | 155 | 157 | 262 => {
            xa_lean_push_veximm(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
        }
        164 | 214 => {
            xa_lean_push_vex(op, nth(1, ins), nth(2, ins), nth(2, ins), acc)
        }
        140 => {
            xa_lean_push_regreg(140, nth(2, ins), nth(2, ins), acc)
        }
        141 => {
            xa_lean_push_regreg(141, nth(1, ins), nth(1, ins), acc)
        }
        150 => {
            xa_lean_push_memimm(150, 0, nth(1, ins), nth(2, ins), acc)
        }
        _ => {
            xa_lean_push_invalid(op, acc)
        }
    }
}

/// Walk relaxed IR instructions tracking byte offsets to accumulate Lean 4 `RawEncCheck` items.
pub fn xa_lean_collect_ir_raw(insts: Val, pos: Val, vbase: Val, tbl: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let sz = xa_inst_size(ins, pos);
        let va = al_wrap((vbase + pos));
        let nacc = xa_lean_inst_checks(ins, va, tbl, acc);
        xa_lean_collect_ir_raw(tail(insts), al_wrap((pos + sz)), vbase, tbl, nacc)
    }
}

/// Collect Lean 4 `RawEncCheck` items for VEX/SIMD, SHA-NI, SIB, and extended runtime instructions emitted by the shared runtime.
pub fn xa_lean_collect_rt_vex_loop(insts: Val, pos: Val, vbase: Val, tbl: Val, acc: Val) -> Val {
    if insts.is_none() {
        acc
    } else {
        let ins = head(insts);
        let sz = xa_inst_size(ins, pos);
        let op = head(ins);
        if (((op >= 106) && (op <= 135)) ||
            (op == 142) ||
            ((op >= 151) && (op <= 163)) ||
            ((op >= 40) && (op <= 45)) ||
            (op == 187) ||
            (op == 188) ||
            (op == 190) ||
            (op == 196) ||
            (op == 197) ||
            (op == 210) ||
            (op == 211)) {
            let va = al_wrap((vbase + pos));
            let nacc = xa_lean_inst_checks(ins, va, tbl, acc);
            xa_lean_collect_rt_vex_loop(tail(insts), al_wrap((pos + sz)), vbase, tbl, nacc)
        } else {
            xa_lean_collect_rt_vex_loop(tail(insts), al_wrap((pos + sz)), vbase, tbl, acc)
        }
    }
}

/// Format a non-empty list of Lean 4 check terms as an indented `[ ... ]` list literal.
pub fn xa_lean_fmt_items_loop(items: Val, first: Val, acc: Val) -> Val {
    if items.is_none() {
        xa_join_rev(cons("  ]\n", acc))
    } else {
        let pfx = (if al_truthy(&(first)) { "  [ " } else { "  , " });
        xa_lean_fmt_items_loop(tail(items), None, cons(xa_cat3(pfx, head(items), "\n"), acc))
    }
}

/// Format a list of Lean 4 `RawEncCheck` terms (or `[]` when empty).
pub fn xa_lean_fmt_checks(items: Val) -> Val {
    if items.is_none() {
        "  []\n"
    } else {
        xa_lean_fmt_items_loop(items, true, None)
    }
}

/// Wrap collected `RawEncCheck` items into a complete Lean 4 file proving `verifyRawIRStream` and `allRawEncBoundsOK`.
pub fn xa_lean_format_live_ir(items: Val) -> Val {
    let hdr = "import alien_compiler_proofs\nopen AlienCompilerProofs\n\nnamespace AlienLiveIR\n\nset_option maxRecDepth 65536\nset_option maxHeartbeats 4000000\n\ndef liveIRChecks : List RawEncCheck :=\n";
    let body = xa_lean_fmt_checks(items);
    let ftr = "\ntheorem live_ir_encoding_valid :\n    verifyRawIRStream liveIRChecks = true /\\\n    allRawEncBoundsOK liveIRChecks := by\n  have h : verifyRawIRStream liveIRChecks = true := by decide\n  exact And.intro h (verifyRawIRStream_sound liveIRChecks h)\n\n#print axioms live_ir_encoding_valid\n\nend AlienLiveIR\n";
    xa_cat3(hdr, body, ftr)
}

/// Escape backslashes, quotes, and control characters when serializing IR string operands to S-expressions.
pub fn xa_ir_sexp_esc_loop(s: Val, i: Val, start: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        if acc.is_none() {
            xa_cat3("\"", s, "\"")
        } else {
            let tail_2 = if (start < n) {
                cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
            } else {
                acc
            };
            xa_join_rev(cons("\"", tail_2))
        }
    } else {
        let c = al_at(s, i);
        let esc = {
            match c {
                92 => {
                    "\\\\"
                }
                34 => {
                    "\\\""
                }
                10 => {
                    "\\n"
                }
                13 => {
                    "\\r"
                }
                9 => {
                    "\\t"
                }
                _ => {
                    None
                }
            }
        };
        if esc.is_none() {
            xa_ir_sexp_esc_loop(s, al_wrap((i + 1)), start, n, acc)
        } else {
            let a1 = (if acc.is_none() { cons("\"", acc) } else { acc });
            let a2 = if (start < i) {
                cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), a1)
            } else {
                a1
            };
            xa_ir_sexp_esc_loop(s, al_wrap((i + 1)), al_wrap((i + 1)), n, cons(esc, a2))
        }
    }
}

/// Serialize a string as a double-quoted escaped S-expression literal.
pub fn xa_ir_sexp_esc(s: Val) -> Val {
    xa_ir_sexp_esc_loop(s, 0, 0, s.len(), None)
}

/// Format a single IR instruction argument (number, string, bool, or symbol) as S-expression text.
pub fn xa_ir_sexp_arg(v: Val) -> Val {
    if numberp(v) {
        v.to_string()
    } else if stringp(v) {
        xa_ir_sexp_esc(v)
    } else if v.is_none() {
        "nil"
    } else if al_eq(v, true) {
        "t"
    } else if symbolp(v) {
        v.to_string()
    } else {
        xa_ir_sexp_esc(v.to_string())
    }
}

/// Format remaining operands of an instruction with 4+ arguments into an S-expression line.
pub fn xa_ir_sexp_args_loop(args: Val, acc: Val) -> Val {
    if args.is_none() {
        xa_join_rev(cons(")\n", acc))
    } else {
        xa_ir_sexp_args_loop(tail(args), cons(xa_ir_sexp_arg(head(args)), cons(" ", acc)))
    }
}

/// Format one IR instruction tuple as a single-line S-expression (summarizing opcode 48 ASCII blobs by byte length).
pub fn xa_ir_sexp_inst(ins: Val) -> Val {
    let op = head(ins);
    if (op == 48) {
        let arg = nth(1, ins);
        let n = (if stringp(arg) { arg.len() } else { (if numberp(arg) { arg } else { 0 }) });
        xa_cat3("(48 ", n.to_string(), ")\n")
    } else {
        let args = tail(ins);
        if args.is_none() {
            xa_cat3("(", op.to_string(), ")\n")
        } else {
            let a0 = xa_ir_sexp_arg(head(args));
            let r1 = tail(args);
            if r1.is_none() {
                xa_cat5("(", op.to_string(), " ", a0, ")\n")
            } else {
                let a1 = xa_ir_sexp_arg(head(r1));
                let r2 = tail(r1);
                if r2.is_none() {
                    xa_cat4(xa_cat4("(", op.to_string(), " ", a0), " ", a1, ")\n")
                } else {
                    let a2 = xa_ir_sexp_arg(head(r2));
                    let r3 = tail(r2);
                    if r3.is_none() {
                        xa_cat4(xa_cat4("(", op.to_string(), " ", a0), xa_cat3(" ", a1, " "), a2, ")\n")
                    } else {
                        xa_ir_sexp_args_loop(args, cons(op.to_string(), cons("(", None)))
                    }
                }
            }
        }
    }
}

/// Serialize a list of IR instructions into an S-expression list body.
pub fn xa_ir_sexp_list_loop(insts: Val, acc: Val) -> Val {
    if insts.is_none() {
        xa_join_rev(cons(")", acc))
    } else {
        xa_ir_sexp_list_loop(tail(insts), cons(xa_ir_sexp_inst(head(insts)), acc))
    }
}

/// Serialize an IR instruction sequence as a parenthesized S-expression list.
pub fn xa_ir_sexp_list(insts: Val) -> Val {
    if insts.is_none() {
        "()"
    } else {
        xa_ir_sexp_list_loop(insts, cons("(\n", None))
    }
}

/// Assemble a raw code-IR instruction list directly into a minimal packed ELF64 binary (used by encoder/oracle tests).
pub fn xa_assemble_raw_ir_elf(codeinsts: Val) -> Val {
    xa_emit_elf_packed(codeinsts, None, 0)
}

/// Emit GNU assembler (`.s`) text for a raw code-IR instruction list to `out-path`.
// !caps: !fs-rw
pub fn xa_emit_raw_ir_gas_to(codeinsts: Val, out_path: Val) -> Val {
    let txt = xa_emit_gas(codeinsts, None, 0);
    let _ = write_file(out_path, txt);
    "OK"
}

/// Return the byte length represented by one encoded assembler chunk (string, negative zero-fill, or packed word).
pub fn xa_enc_chunk_len(ch: Val) -> Val {
    if stringp(ch) {
        ch.len()
    } else if (ch < 0) {
        (0 - ch)
    } else {
        (ch >> 56)
    }
}

/// Sum the encoded byte lengths of all chunks produced for a single IR instruction.
pub fn xa_enc_chunks_len(chs: Val, acc: Val) -> Val {
    if chs.is_none() {
        acc
    } else {
        xa_enc_chunks_len(tail(chs), (acc + xa_enc_chunk_len(head(chs))))
    }
}

/// Verify every instruction's `xa-inst-size` prediction matches its actual `xa-enc-inst-raw` byte length and final `codeend`.
pub fn xa_check_enc_sizes_loop(insts: Val, pos: Val, codeend: Val, tbl: Val, idx: Val) -> Val {
    if insts.is_none() {
        if (!(pos == codeend)) {
            panic!("{}", xa_cat4("enc-size total mismatch: pos=", pos.to_string(), " codeend=", codeend.to_string()));
        } else {
            concat("OK:", idx.to_string())
        }
    } else {
        let ins = head(insts);
        let sz = xa_inst_size(ins, pos);
        let va = (4194304 + pos);
        let chs = xa_enc_inst_raw(ins, va, tbl, None);
        let actual = xa_enc_chunks_len(chs, 0);
        if (!(actual == sz)) {
            panic!("{}", xa_cat5(
    xa_cat4("enc-size mismatch at idx=", idx.to_string(), " op=", head(ins).to_string()),
    " expected=",
    sz.to_string(),
    " actual=",
    actual.to_string()
));
        } else {
            xa_check_enc_sizes_loop(tail(insts), (pos + sz), codeend, tbl, (idx + 1))
        }
    }
}

/// Self-check that relaxation size predictions match exact emitted machine-code sizes for an IR sequence.
pub fn xa_check_enc_sizes(codeinsts: Val) -> Val {
    let ninsts = xa_norm_insts(codeinsts);
    let codeoff = xa_elf_code_off();
    let rel = xa_relax_code_chunk(ninsts, codeoff, 4194304, None);
    let codeend = head(rel);
    let tbl1 = nth(1, rel);
    let rcode = nth(2, rel);
    xa_check_enc_sizes_loop(rcode, codeoff, codeend, tbl1, 0)
}

/// Hex texts of the x86-64 encodings of code-IR instructions `insts` laid out from address 0 (label alist `lbls`), one
/// per instruction: the encoder side of the linker length-decoder tiling self-test (tests/compiler/w13c_abi_entry_test).
pub fn xa_ir_enc_tile_hex(insts: Val, lbls: Val) -> Val {
    xa_ir_enc_tile_loop(insts, 0, lbls, None)
}

/// Encoding loop of xa-ir-enc-tile-hex at address `pos`.
pub fn xa_ir_enc_tile_loop(insts: Val, pos: Val, lbls: Val, acc: Val) -> Val {
    if insts.is_none() {
        reverse(acc)
    } else {
        let chs = reverse(xa_enc_inst_raw(head(insts), pos, lbls, None));
        xa_ir_enc_tile_loop(tail(insts), al_wrap((pos + xa_enc_chunks_len(chs, 0))), lbls, cons(xa_chunks_to_hex_safe(chs), acc))
    }
}

/// SHA-256 round constants.
pub fn xa_xif_sha_k() -> Val {
    vec![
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
}

/// 32-bit right rotation of `x` by `n`.
pub fn xa_xif_rotr(x: Val, n: Val) -> Val {
    ((x >> (n & 63)) | al_wrap(((x & al_wrap((al_wrap((1 << (n & 63))) - 1))) << (al_wrap((32 - n)) & 63))))
}

/// Message bytes of string `s` (positions `i..`) consed in reverse onto `acc`.
pub fn xa_xif_sha_bytes(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        xa_xif_sha_bytes(s, al_wrap((i + 1)), n, cons(al_at(s, i), acc))
    }
}

/// `k` zero bytes consed onto `acc`.
pub fn xa_xif_sha_zeros(k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_xif_sha_zeros(al_wrap((k - 1)), cons(0, acc))
    }
}

/// Big-endian bytes of the 64-bit bit length `bits`, the last `k` of them consed onto `acc` (low byte first).
pub fn xa_xif_sha_len(bits: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        acc
    } else {
        xa_xif_sha_len((bits >> 8), al_wrap((k - 1)), cons((bits & 255), acc))
    }
}

/// Padded message of `s` as a byte vector (a multiple of 64 bytes).
pub fn xa_xif_sha_pad(s: Val) -> Val {
    let n = s.len();
    let r0 = cons(128, xa_xif_sha_bytes(s, 0, n, None));
    let z = (al_wrap((56 - al_mod(al_wrap((n + 1)), 64))) & 63);
    let r1 = xa_xif_sha_zeros(z, r0);
    xa_air_list_to_vec(xa_rev_prepend(r1, xa_xif_sha_len(al_wrap((n * 8)), 8, None)))
}

/// Message schedule word `t` of the block at byte offset `off`, from the reversed list `ws` of words `0..t-1`.
pub fn xa_xif_sha_w(m: Val, off: Val, t: Val, ws: Val) -> Val {
    if (t < 16) {
        (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((4 * t))))) << 24)) | (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4 * t)) + 1))))) << 16)) | (al_wrap((al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4 * t)) + 2))))) << 8)) | al_vec_ref(m, al_wrap((off + al_wrap((al_wrap((4 * t)) + 3))))))))
    } else {
        let w2 = nth(1, ws);
        let w7 = nth(6, ws);
        let w15 = nth(14, ws);
        let w16 = nth(15, ws);
        let s0 = (xa_xif_rotr(w15, 7) ^ (xa_xif_rotr(w15, 18) ^ (w15 >> 3)));
        let s1 = (xa_xif_rotr(w2, 17) ^ (xa_xif_rotr(w2, 19) ^ (w2 >> 10)));
        (al_wrap((al_wrap((w16 + s0)) + al_wrap((w7 + s1)))) & 4294967295)
    }
}

/// The 64 schedule words of the block at `off`, in reverse order.
pub fn xa_xif_sha_sched(m: Val, off: Val, t: Val, ws: Val) -> Val {
    if (t >= 64) {
        ws
    } else {
        xa_xif_sha_sched(m, off, al_wrap((t + 1)), cons(xa_xif_sha_w(m, off, t, ws), ws))
    }
}

/// Compression rounds `t..63` over the working state `st` (`(a b c d e f g h)`) with schedule vector `w`.
pub fn xa_xif_sha_rounds(st: Val, w: Val, t: Val, k: Val) -> Val {
    if (t >= 64) {
        st
    } else {
        let a = nth(0, st);
        let b = nth(1, st);
        let c = nth(2, st);
        let d = nth(3, st);
        let e = nth(4, st);
        let f = nth(5, st);
        let g = nth(6, st);
        let h = nth(7, st);
        let s1 = (xa_xif_rotr(e, 6) ^ (xa_xif_rotr(e, 11) ^ xa_xif_rotr(e, 25)));
        let ch = ((e & f) ^ ((e ^ 4294967295) & g));
        let t1 = (al_wrap((al_wrap((h + s1)) + al_wrap((ch + al_wrap((al_vec_ref(k, t) + al_vec_ref(w, t))))))) & 4294967295);
        let s0 = (xa_xif_rotr(a, 2) ^ (xa_xif_rotr(a, 13) ^ xa_xif_rotr(a, 22)));
        let mj = ((a & b) ^ ((a & c) ^ (b & c)));
        let t2 = (al_wrap((s0 + mj)) & 4294967295);
        xa_xif_sha_rounds(vec![(al_wrap((t1 + t2)) & 4294967295), a, b, c, (al_wrap((d + t1)) & 4294967295), e, f, g], w, al_wrap((t + 1)), k)
    }
}

/// Pairwise 32-bit sums of state lists `xs` and `ys`.
pub fn xa_xif_sha_add(xs: Val, ys: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_xif_sha_add(tail(xs), tail(ys), cons((al_wrap((head(xs) + head(ys))) & 4294967295), acc))
    }
}

/// Hash state after the blocks of padded message `m` from byte offset `off`.
pub fn xa_xif_sha_blocks(m: Val, off: Val, hs: Val, k: Val) -> Val {
    if (off >= m.len()) {
        hs
    } else {
        let w = xa_air_list_to_vec(reverse(xa_xif_sha_sched(m, off, 0, None)));
        xa_xif_sha_blocks(m, al_wrap((off + 64)), xa_xif_sha_add(hs, xa_xif_sha_rounds(hs, w, 0, k), None), k)
    }
}

/// Eight lowercase hex digits of the 32-bit word `x`, consed onto `acc` for xa-join-rev.
pub fn xa_xif_sha_hex8(x: Val, i: Val, acc: Val) -> Val {
    if (i < 0) {
        acc
    } else {
        xa_xif_sha_hex8(x, al_wrap((i - 1)), cons(
            (&"0123456789abcdef"[((x >> (al_wrap((4 * i)) & 63)) & 15)..al_wrap((((x >> (al_wrap((4 * i)) & 63)) & 15) + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
            acc
        ))
    }
}

/// Lowercase hex SHA-256 digest of the byte string `s`.
pub fn xa_xif_sha256_hex(s: Val) -> Val {
    let hs = xa_xif_sha_blocks(xa_xif_sha_pad(s), 0, vec![1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225], xa_xif_sha_k());
    xa_join_rev(xa_xif_sha_hex_loop(hs, None))
}

/// Hex digits of every state word of `hs`, consed in order for xa-join-rev.
pub fn xa_xif_sha_hex_loop(hs: Val, acc: Val) -> Val {
    if hs.is_none() {
        acc
    } else {
        xa_xif_sha_hex_loop(tail(hs), xa_xif_sha_hex8(head(hs), 7, acc))
    }
}

/// True for one record field `(key ...)` whose key is `k`.
pub fn xa_xif_abi_field_p(f: Val, k: Val) -> Val {
    (pairp(f) && (symbolp(head(f)) && (string_downcase(head(f).to_string()) == k)))
}

/// Field `(k ...)` of `abi-entry` record `m`, else nil.
pub fn xa_xif_abi_field(m: Val, k: Val) -> Val {
    if (!pairp(m)) {
        None
    } else if al_truthy(&(xa_xif_abi_field_p(head(m), k))) {
        head(m)
    } else {
        xa_xif_abi_field(tail(m), k)
    }
}

/// True for an `(abi-entry ...)` record form.
pub fn xa_xif_abi_entry_p(m: Val) -> Val {
    (pairp(m) && (symbolp(head(m)) && (string_downcase(head(m).to_string()) == "abi-entry")))
}

/// Record fields of `m` (after the head and the two names) without the `obj` field.
pub fn xa_xif_abi_no_obj(fs: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_xif_abi_field_p(head(fs), "obj"))) {
        xa_xif_abi_no_obj(tail(fs), acc)
    } else {
        xa_xif_abi_no_obj(tail(fs), cons(head(fs), acc))
    }
}

/// `<h16>` of `abi-entry` record `m`: the first 16 hex digits of the SHA-256 of its canonical text without the
/// worker symbol and the `obj` field.
pub fn xa_xif_abi_entry_h16(m: Val) -> Val {
    (&(xa_xif_sha256_hex(xa_std_format_sexp(cons(sym("abi-entry"), cons(nth(1, m), xa_xif_abi_no_obj(tail(tail(tail(m))), None))))))[0..16] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
}

/// Hidden global alias `__air_w_<h16>_<name>` of `abi-entry` record `m`.
pub fn xa_xif_abi_entry_wsym(m: Val) -> Val {
    concat("__air_w_", concat(xa_xif_abi_entry_h16(m), concat("_", nth(1, m))))
}

/// Record of a finalized worker of `name` in provider module `prov`: its kind, ordered parameter and result reps,
/// dropped guards `(I FACT)`, the importer-visible target triple and semantic options, and the provider object hash.
pub fn xa_xif_abi_entry_mk(name: Val, prov: Val, kind: Val, params: Val, rets: Val, dropped: Val, target: Val, opts: Val, obj: Val) -> Val {
    let m0 = vec![
        sym("abi-entry"),
        name,
        "",
        vec![sym("abi"), 1],
        vec![sym("provider"), prov],
        vec![sym("target"), target],
        vec![sym("opts"), opts],
        vec![sym("obj"), obj],
        vec![sym("worker-kind"), string_to_symbol(kind)],
        cons(sym("params"), params),
        cons(sym("rets"), rets),
        cons(sym("dropped-guards"), dropped)
    ];
    cons(sym("abi-entry"), cons(name, cons(xa_xif_abi_entry_wsym(m0), tail(tail(tail(m0))))))
}

/// XIF1 metadata line of record `m`.
pub fn xa_xif_abi_entry_line(m: Val) -> Val {
    concat("M ", concat(xa_xif_esc_line(xa_std_format_sexp(m)), "\n"))
}

/// True when every element of `xs` is a rep symbol (`val`, `i64`, `f64`).
pub fn xa_xif_abi_reps_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (symbolp(head(xs)) &&
        al_truthy(&({
            let r = head(xs).to_string();
            ((r == "val") || ((r == "i64") || (r == "f64")))
        }))) {
        xa_xif_abi_reps_p(tail(xs))
    } else {
        None
    }
}

/// True when every element of `xs` is a dropped guard `(I FACT)` with a non-negative index.
pub fn xa_xif_abi_guards_p(xs: Val) -> Val {
    if xs.is_none() {
        true
    } else if (!pairp(xs)) {
        None
    } else if (pairp(head(xs)) && numberp(head(head(xs))) && (head(head(xs)) >= 0) && pairp(tail(head(xs)))) {
        xa_xif_abi_guards_p(tail(xs))
    } else {
        None
    }
}

/// Count `(ngpr . nfp)` representations in rep list `rs`.
pub fn xa_xif_abi_cnt_reps(rs: Val, ng: Val, nf: Val) -> Val {
    if rs.is_none() {
        cons(ng, nf)
    } else if (head(rs).to_string() == "f64") {
        xa_xif_abi_cnt_reps(tail(rs), ng, al_wrap((nf + 1)))
    } else {
        xa_xif_abi_cnt_reps(tail(rs), al_wrap((ng + 1)), nf)
    }
}

/// True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
pub fn xa_xif_abi_worker_kind_ok_p(k: Val, tgt: Val, ps: Val, rs: Val) -> Val {
    let nrs = xa_list_len(rs);
    let nps = xa_list_len(ps);
    let rc = xa_xif_abi_cnt_reps(rs, 0, 0);
    let ng = head(rc);
    let nf = tail(rc);
    let win64 = ((string_find(tgt, "windows", 0) >= 0) || (tgt == "win64"));
    let x64 = if al_truthy(&(win64)) {
        win64
    } else {
        ((string_find(tgt, "x86_64", 0) >= 0) || (string_find(tgt, "x86-64", 0) >= 0))
    };
    let mv_ok = (
        (nrs >= 2) &&
        ((nrs <= 8) && (((!al_truthy(&(x64))) || (ng <= 4)) && ((!al_truthy(&(win64))) || (nf <= 6))))
    );
    let v2_ok = ((!al_truthy(&(win64))) && ((nps <= 32) && (tail(xa_xif_abi_cnt_reps(ps, 0, 0)) > 0)));
    if ((k == "raw-f64") || (k == "raw-f64+unchecked")) {
        ((nrs == 1) && ((tail(xa_xif_abi_cnt_reps(ps, 0, 0)) > 0) || (nf > 0)))
    } else if (k == "unchecked") {
        (nrs == 1)
    } else if ((k == "raw-f64-v2") || (k == "raw-f64-v2+unchecked")) {
        (if (nrs == 1) { v2_ok } else { None })
    } else if ((k == "raw-mv") || (k == "raw-mv+unchecked")) {
        mv_ok
    } else if ((k == "raw-f64-v2+raw-mv") || (k == "raw-f64-v2+raw-mv+unchecked")) {
        (if al_truthy(&(mv_ok)) { v2_ok } else { None })
    } else {
        None
    }
}

/// True for a well-formed, current `abi-entry` record: ABI version 1, string names, a provider module, a 64-digit
/// `obj`, a known worker kind with target-consistent reps, dropped guards, and a worker symbol equal to the recomputed alias.
pub fn xa_xif_abi_entry_valid_p(m: Val) -> Val {
    let ab = xa_xif_abi_field(m, "abi");
    let pv = xa_xif_abi_field(m, "provider");
    let tg = xa_xif_abi_field(m, "target");
    let op = xa_xif_abi_field(m, "opts");
    let ob = xa_xif_abi_field(m, "obj");
    let wk = xa_xif_abi_field(m, "worker-kind");
    let ps = xa_xif_abi_field(m, "params");
    let rs = xa_xif_abi_field(m, "rets");
    let dg = xa_xif_abi_field(m, "dropped-guards");
    if al_truthy(&(xa_xif_abi_entry_p(m))) {
        if al_truthy(&(xa_proper_list_p(m))) {
            if stringp(nth(1, m)) {
                if stringp(nth(2, m)) {
                    if pairp(ab) {
                        if (nth(1, ab) == 1) {
                            if pairp(pv) {
                                if stringp(nth(1, pv)) {
                                    if ((nth(1, pv)).len() > 0) {
                                        if pairp(tg) {
                                            if stringp(nth(1, tg)) {
                                                if pairp(op) {
                                                    if stringp(nth(1, op)) {
                                                        if pairp(ob) {
                                                            if stringp(nth(1, ob)) {
                                                                if ((nth(1, ob)).len() == 64) {
                                                                    if pairp(ps) {
                                                                        if al_truthy(&(xa_xif_abi_reps_p(tail(ps)))) {
                                                                            if pairp(rs) {
                                                                                if al_truthy(&(xa_xif_abi_reps_p(tail(rs)))) {
                                                                                    if pairp(dg) {
                                                                                        if al_truthy(&(xa_xif_abi_guards_p(tail(dg)))) {
                                                                                            if pairp(wk) {
                                                                                                if pairp(tail(wk)) {
                                                                                                    if tail(tail(wk)).is_none() {
                                                                                                        if symbolp(nth(1, wk)) {
                                                                                                            if al_truthy(&(xa_xif_abi_worker_kind_ok_p((nth(1, wk)).to_string(), nth(1, tg), tail(ps), tail(rs)))) {
                                                                                                                (nth(2, m) == xa_xif_abi_entry_wsym(m))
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
}

/// True for an interface item `(xif-meta (abi-entry ...))`.
pub fn xa_xif_abi_item_p(it: Val) -> Val {
    if al_truthy(&(xa_xif_item_kind_p(it, "xif-meta"))) {
        (if pairp(tail(it)) { xa_xif_abi_entry_p(nth(1, it)) } else { None })
    } else {
        None
    }
}

/// Items `items` without every stale `abi-entry` record (malformed, another ABI version, or a worker symbol that no
/// longer matches the record), consed in order onto `acc`.
pub fn xa_xif_abi_entry_stale_loop(items: Val, acc: Val) -> Val {
    if items.is_none() {
        reverse(acc)
    } else if (al_truthy(&(xa_xif_abi_item_p(head(items)))) &&
        (!(al_truthy(&(xa_xif_abi_entry_valid_p(nth(1, head(items)))))))) {
        xa_xif_abi_entry_stale_loop(tail(items), acc)
    } else {
        xa_xif_abi_entry_stale_loop(tail(items), cons(head(items), acc))
    }
}

/// Interface items of an XAO unit without its stale XIF1 `abi-entry` records, so a rebuilt importer never depends on a
/// stale record and calls the checked entry; items without any record come back unchanged (`eq`).
pub fn xa_xif_abi_entry_stale_items(items: Val) -> Val {
    if al_truthy(&(xa_xif_abi_any_p(items))) {
        xa_xif_abi_entry_stale_loop(items, None)
    } else {
        items
    }
}

/// True when some item of `items` is an `abi-entry` record.
pub fn xa_xif_abi_any_p(items: Val) -> Val {
    if items.is_none() {
        None
    } else if al_truthy(&(xa_xif_abi_item_p(head(items)))) {
        true
    } else {
        xa_xif_abi_any_p(tail(items))
    }
}

/// XIF1 `abi-entry` self-test: SHA-256 known answers (empty, `abc`, the 56-byte two-block vector, 64 `a`s), a built
/// record validates and its alias carries the recomputed `<h16>` (independent of `obj`, dependent on the provider), tampered or foreign-version records are invalid,
/// and the stale filter drops exactly the invalid records. Returns the failing labels (nil when all pass).
pub fn xa_xif_abi_entry_selftest() -> Val {
    let obj = "0000000000000000000000000000000000000000000000000000000000000000";
    let r = xa_xif_abi_entry_mk("rows", "m1", "unchecked", vec![sym("val"), sym("val"), sym("val")], vec![sym("val")], vec![vec![0, vec![sym("len-lin"), 1, vec![1, 1]]]], "x86_64-linux", "o2", obj);
    let r2 = xa_xif_abi_entry_mk("rows", "m2", "unchecked", vec![sym("val"), sym("val"), sym("val")], vec![sym("val")], vec![vec![0, vec![sym("len-lin"), 1, vec![1, 1]]]], "x86_64-linux", "o2", obj);
    let bad_name = cons(sym("abi-entry"), cons("other", tail(tail(r))));
    let bad_abi = xa_xif_abi_st_set(r, "abi", vec![sym("abi"), 2]);
    let bad_w64_v2 = xa_xif_abi_entry_mk("k", "m1", "raw-f64-v2", vec![sym("f64"), sym("f64")], vec![sym("f64")], None, "x86_64-pc-windows-msvc", "o2", obj);
    let bad_x64_mv = xa_xif_abi_entry_mk("k", "m1", "raw-mv", vec![sym("i64")], vec![sym("i64"), sym("i64"), sym("i64"), sym("i64"), sym("i64")], None, "x86_64-linux", "o2", obj);
    let bad_w64_mvf = xa_xif_abi_entry_mk("k", "m1", "raw-mv", vec![sym("f64")], vec![sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64"), sym("f64")], None, "x86_64-pc-windows-msvc", "o2", obj);
    let wk_str0 = xa_xif_abi_st_set(r, "worker-kind", vec![sym("worker-kind"), "unchecked"]);
    let wk_str = cons(
        sym("abi-entry"),
        cons("rows", cons(xa_xif_abi_entry_wsym(wk_str0), tail(tail(tail(wk_str0)))))
    );
    let wk_ext0 = xa_xif_abi_st_set(r, "worker-kind", vec![sym("worker-kind"), sym("unchecked"), sym("extra")]);
    let wk_ext = cons(
        sym("abi-entry"),
        cons("rows", cons(xa_xif_abi_entry_wsym(wk_ext0), tail(tail(tail(wk_ext0)))))
    );
    let items = vec![
        vec![sym("xif-meta"), r],
        vec![sym("xif-sig"), "f", 1, None],
        vec![sym("xif-meta"), bad_name],
        vec![sym("xif-meta"), bad_abi]
    ];
    let cs = vec![
        cons(
            "sha-empty",
            (xa_xif_sha256_hex("") == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")
        ),
        cons(
            "sha-abc",
            (xa_xif_sha256_hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")
        ),
        cons(
            "sha-2blk",
            (xa_xif_sha256_hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1")
        ),
        cons(
            "sha-64a",
            (xa_xif_sha256_hex("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa") == "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb")
        ),
        cons("valid", xa_xif_abi_entry_valid_p(r)),
        cons("alias", (nth(2, r) == concat("__air_w_", concat(xa_xif_abi_entry_h16(r), "_rows")))),
        cons(
            "obj-free-h16",
            (xa_xif_abi_entry_h16(r) == xa_xif_abi_entry_h16(xa_xif_abi_st_set(r, "obj", vec![sym("obj"), "1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f"])))
        ),
        cons(
            "provider-h16",
            (if al_truthy(&(xa_xif_abi_entry_valid_p(r2))) { (!(nth(2, r) == nth(2, r2))) } else { None })
        ),
        cons(
            "no-provider",
            (!(al_truthy(&(xa_xif_abi_entry_valid_p(xa_xif_abi_st_set(r, "provider", vec![sym("provider"), ""]))))))
        ),
        cons("tampered", (!al_truthy(&(xa_xif_abi_entry_valid_p(bad_name))))),
        cons("version", (!al_truthy(&(xa_xif_abi_entry_valid_p(bad_abi))))),
        cons("win64-v2", (!al_truthy(&(xa_xif_abi_entry_valid_p(bad_w64_v2))))),
        cons("x64-mv5g", (!al_truthy(&(xa_xif_abi_entry_valid_p(bad_x64_mv))))),
        cons("win64-mv7f", (!al_truthy(&(xa_xif_abi_entry_valid_p(bad_w64_mvf))))),
        cons("wk-str", (!al_truthy(&(xa_xif_abi_entry_valid_p(wk_str))))),
        cons("wk-extra", (!al_truthy(&(xa_xif_abi_entry_valid_p(wk_ext))))),
        cons("stale", (xa_xif_abi_entry_stale_items(items) == vec![head(items), nth(1, items)])),
        cons(
            "no-records-eq",
            {
                let xs = vec![vec![sym("xif-sig"), "f", 1, None]];
                al_eq(xa_xif_abi_entry_stale_items(xs), xs)
            }
        )
    ];
    xa_xif_abi_st_fails(cs, None)
}

/// Record `m` with its field `k` replaced by `f`.
pub fn xa_xif_abi_st_set(m: Val, k: Val, f: Val) -> Val {
    cons(
        head(m),
        cons(nth(1, m), cons(nth(2, m), xa_xif_abi_st_set_loop(tail(tail(tail(m))), k, f, None)))
    )
}

/// Field replacement loop of xa-xif-abi-st-set.
pub fn xa_xif_abi_st_set_loop(fs: Val, k: Val, f: Val, acc: Val) -> Val {
    if fs.is_none() {
        reverse(acc)
    } else if al_truthy(&(xa_xif_abi_field_p(head(fs), k))) {
        xa_xif_abi_st_set_loop(tail(fs), k, f, cons(f, acc))
    } else {
        xa_xif_abi_st_set_loop(tail(fs), k, f, cons(head(fs), acc))
    }
}

/// Labels of the failing `(label . ok)` cases of `cs`.
pub fn xa_xif_abi_st_fails(cs: Val, acc: Val) -> Val {
    if cs.is_none() {
        reverse(acc)
    } else if al_truthy(&(tail(head(cs)))) {
        xa_xif_abi_st_fails(tail(cs), acc)
    } else {
        xa_xif_abi_st_fails(tail(cs), cons(head(head(cs)), acc))
    }
}

/// Parse a non-negative decimal integer string into a fixnum (defaults to 0 on empty/non-digit input).
pub fn xa_xao_parse_uid_loop(s: Val, i: Val, n: Val, acc: Val) -> Val {
    if (i >= n) {
        acc
    } else {
        let c = al_at(s, i);
        if ((c >= 48) && (c <= 57)) {
            xa_xao_parse_uid_loop(s, al_wrap((i + 1)), n, ((acc * 10) + (c - 48)))
        } else {
            0
        }
    }
}

/// Convert a unit-index string argument into its non-negative integer unit id.
pub fn xa_xao_parse_uid(s: Val) -> Val {
    if (stringp(s) && (s.len() > 0)) {
        xa_xao_parse_uid_loop(s, 0, s.len(), 0)
    } else {
        0
    }
}

/// Tail-recursively walk a worklist of form lists to test whether any `(import ...)` declaration appears.
pub fn xa_xao_unit_has_import_stk(stk: Val) -> Val {
    if stk.is_none() {
        None
    } else if pairp(head(stk)).is_none() {
        xa_xao_unit_has_import_stk(tail(stk))
    } else {
        let f = head(head(stk));
        let rest = tail(head(stk));
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "import")) {
            true
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f))) {
            xa_xao_unit_has_import_stk(cons(tail(tail(f)), cons(rest, tail(stk))))
        } else {
            xa_xao_unit_has_import_stk(cons(rest, tail(stk)))
        }
    }
}

/// Check whether a unit's top-level or module-body forms contain any `(import ...)` declaration.
pub fn xa_xao_unit_has_import_p(forms: Val) -> Val {
    xa_xao_unit_has_import_stk(vec![forms])
}

/// Collect lowercase export names from `(export ...)` forms inside a module body into an AVL set.
pub fn xa_xao_mod_export_set(body: Val, acc: Val) -> Val {
    if pairp(body).is_none() {
        acc
    } else {
        let f = head(body);
        if (pairp(f) && symbolp(head(f)) && (string_downcase(head(f).to_string()) == "export")) {
            xa_xao_mod_export_set(tail(body), xa_xao_mod_export_syms(tail(f), acc))
        } else {
            xa_xao_mod_export_set(tail(body), acc)
        }
    }
}

/// Insert each symbol in an `(export ...)` tail into `acc`.
pub fn xa_xao_mod_export_syms(xs: Val, acc: Val) -> Val {
    if pairp(xs).is_none() {
        acc
    } else {
        let x = head(xs);
        xa_xao_mod_export_syms(tail(xs), if (symbolp(x) && (!x.is_none())) {
            xa_avl_put(string_downcase(x.to_string()), true, acc)
        } else {
            acc
        })
    }
}

/// Return true if any `defmacro` inside a module body is exported, malformed, reserved, nested, or macro-generating.
pub fn xa_xao_mod_body_exp_mac_p(body: Val, exps: Val) -> Val {
    if pairp(body).is_none() {
        None
    } else {
        let f = head(body);
        if al_truthy(&(xa_umac_form_is_defmacro_p(f))) {
            if (xa_proper_list_p(f).is_none() || (xa_list_len(f) < 4) || (symbolp(nth(1, f))).is_none()) {
                true
            } else {
                let mnm = string_downcase((nth(1, f)).to_string());
                let all_s = xa_umac_all_syms_loop(vec![tail(tail(tail(f)))], None);
                if (al_truthy(&(xa_umac_reserved_p(mnm))) ||
                    (!((xa_avl_get(mnm, exps)).is_none())) ||
                    al_truthy(&(xa_xao_sym_in_list_p("defmacro", all_s)))) {
                    true
                } else {
                    xa_xao_mod_body_exp_mac_p(tail(body), exps)
                }
            }
        } else if al_truthy(&(xa_umac_has_defmacro_p(vec![f]))) {
            true
        } else {
            xa_xao_mod_body_exp_mac_p(tail(body), exps)
        }
    }
}

/// Return true if `forms` contains any top-level, exported-module, nested, malformed, or macro-generating `defmacro`.
pub fn xa_xao_unit_has_exp_mac_p(forms: Val) -> Val {
    if pairp(forms).is_none() {
        None
    } else {
        let f = head(forms);
        if al_truthy(&(xa_umac_form_is_defmacro_p(f))) {
            true
        } else if (pairp(f) &&
            symbolp(head(f)) &&
            (string_downcase(head(f).to_string()) == "module") &&
            pairp(tail(f)) &&
            symbolp(nth(1, f))) {
            let body = tail(tail(f));
            if al_truthy(&(xa_xao_mod_body_exp_mac_p(body, xa_xao_mod_export_set(body, None)))) {
                true
            } else {
                xa_xao_unit_has_exp_mac_p(tail(forms))
            }
        } else if al_truthy(&(xa_umac_has_defmacro_p(vec![f]))) {
            true
        } else {
            xa_xao_unit_has_exp_mac_p(tail(forms))
        }
    }
}

/// True only for non-overridable syntax/special forms that cannot be shadowed by top-level user definitions.
pub fn xa_xao_special_form_p(nm: Val) -> Val {
    al_or(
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
        || xa_str_in(nm, "begin", "and", "or", "not", "lambda", "case", "match", "bind", "values")
    )
}

/// Collect top-level (non-module) public def/struct/data/type/defmacro names defined in a unit into a list of lowercase
/// strings; macro names let a sibling's macro-time use of this unit's macro force the full prelude.
pub fn xa_xao_collect_pub_defs(forms: Val, acc: Val) -> Val {
    if pairp(forms).is_none() {
        if acc.is_none() {
            None
        } else {
            xa_avl_keys_stk(vec![acc], None)
        }
    } else {
        let f = head(forms);
        if (pairp(f) && al_truthy(&(xa_proper_list_p(f))) && symbolp(head(f)) && pairp(tail(f))) {
            let hn = string_downcase(head(f).to_string());
            if (((hn == "def") || (hn == "defun")) && (!((xa_def_hdr_name(nth(1, f))).is_none()))) {
                xa_xao_collect_pub_defs(tail(forms), xa_avl_put(string_downcase((xa_def_hdr_name(nth(1, f))).to_string()), true, acc))
            } else if (((hn == "struct") || (hn == "defstruct")) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let hinfo = xa_parse_type_hdr(nth(1, f), "Struct error");
                let sn = nth(0, hinfo);
                let fields = xa_mac_struct_fields_in_with(f, None, xa_str_list_to_avl(nth(2, hinfo), None));
                let __th_1 = xa_avl_put(
                    concat("@t:", sn),
                    true,
                    xa_avl_put(sn, true, xa_avl_put(concat("make-", sn), true, xa_avl_put(concat(sn, "-p"), true, acc)))
                );
                let __th_2 = xa_umac_add_struct_ops(sn, fields, true, __th_1);
                xa_xao_collect_pub_defs(tail(forms), __th_2)
            } else if ((hn == "data") &&
                (xa_list_len(f) >= 3) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let tn = nth(0, xa_parse_type_hdr(nth(1, f), "Data error"));
                let __th_1 = xa_avl_put(concat("@t:", tn), true, xa_avl_put(tn, true, xa_avl_put(concat(tn, "-p"), true, acc)));
                let __th_2 = xa_umac_add_data_ops(tail(tail(f)), true, __th_1);
                let __th_3 = xa_xao_add_data_type_tags(tail(tail(f)), __th_2);
                xa_xao_collect_pub_defs(tail(forms), __th_3)
            } else if ((hn == "type") &&
                (xa_list_len(f) == 3) &&
                (symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(head(nth(1, f)))))) {
                let tn = nth(0, xa_parse_type_hdr(nth(1, f), "Type error"));
                xa_xao_collect_pub_defs(tail(forms), xa_avl_put(concat("@t:", tn), true, xa_avl_put(tn, true, acc)))
            } else if ((hn == "defmacro") && symbolp(nth(1, f))) {
                xa_xao_collect_pub_defs(tail(forms), xa_avl_put(string_downcase((nth(1, f)).to_string()), true, acc))
            } else {
                xa_xao_collect_pub_defs(tail(forms), acc)
            }
        } else {
            xa_xao_collect_pub_defs(tail(forms), acc)
        }
    }
}

/// Record every non-local, non-special-form evaluated value/type reference from `todo` into AVL set `acc`.
pub fn xa_xao_collect_todo_ext_refs(todo: Val, hmap: Val, tmap: Val, mmap: Val, acc: Val) -> Val {
    if todo.is_none() {
        acc
    } else {
        let it = head(todo);
        let nm = tail(it);
        let skip = if al_truthy(&(head(it))) {
            if (!((xa_avl_get(nm, tmap)).is_none())) {
                true
            } else {
                xa_str_in(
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
            }
        } else {
            if (!((xa_avl_get(nm, hmap)).is_none())) {
                true
            } else {
                (if (!((xa_avl_get(nm, mmap)).is_none())) { true } else { xa_xao_special_form_p(nm) })
            }
        };
        xa_xao_collect_todo_ext_refs(tail(todo), hmap, tmap, mmap, (if al_truthy(&(skip)) { acc } else { xa_avl_put(nm, true, acc) }))
    }
}

/// Record all non-local evaluated and ADT/type-pattern references across a macro unit's reachable local helpers.
pub fn xa_xao_collect_helpers_ext_refs(helpers: Val, hmap: Val, tmap: Val, mmap: Val, acc: Val) -> Val {
    if helpers.is_none() {
        if acc.is_none() {
            None
        } else {
            xa_avl_keys_stk(vec![acc], None)
        }
    } else {
        let hf = tail(head(helpers));
        let hhd = (if (pairp(hf) && symbolp(head(hf))) { string_downcase(head(hf).to_string()) } else { "" });
        let is_def = ((hhd == "def") || ((hhd == "defun") || ((hhd == "def-") || (hhd == "defun-local"))));
        let hbody = (if al_truthy(&(is_def)) { nth(4, xa_split_defun_sig(tail(tail(tail(hf))))) } else { None });
        let hlex = (if al_truthy(&(is_def)) { xa_umac_bind_ps_avl(nth(2, hf), None) } else { None });
        let hsyms0 = if al_truthy(&(is_def)) {
            xa_umac_tag_val_syms(xa_umac_scan_eval_syms(xa_umac_push_lex_list(hbody, hlex, None), None), None)
        } else {
            None
        };
        let hsyms = xa_rev_prepend(xa_xao_tagged_extra_syms(hf, hmap), hsyms0);
        let acc1 = xa_xao_collect_todo_ext_refs(hsyms, hmap, tmap, mmap, acc);
        let acc2 = if al_truthy(&(is_def)) {
            xa_xao_put_type_ext_syms(xa_umac_all_syms_loop(vec![hbody], None), hmap, tmap, acc1)
        } else {
            acc1
        };
        xa_xao_collect_helpers_ext_refs(tail(helpers), hmap, tmap, mmap, acc2)
    }
}

/// Extract one unit's cached prelude slice `(xao-unit-pre types mods has-exp-mac self-items need-full-pre pub-defs ext-refs)`
/// for incremental per-unit prelude assembly in `alien-link`.
// !caps: !jit
pub fn xa_xao_unit_prelude_slice(uforms: Val, uid_str: Val) -> Val {
    let u0 = xa_norm_vec_lits(uforms);
    let _chk1 = xa_check_no_internal_syms_only(u0);
    let _chk2 = xa_mod_chk_nested_modimp(u0);
    let _chk3 = xa_umac_chk_no_xam_pre_only(u0);
    let types_avl = xa_mod_prescan_types(u0, None);
    let types = if types_avl.is_none() {
        None
    } else {
        xa_xao_pre_type_entries(xa_avl_keys_stk(vec![types_avl], None), types_avl, None)
    };
    let hasm = xa_mod_has_forms_p(u0);
    let mods = if al_truthy(&(hasm)) {
        xa_xao_mod_metas_to_entries(head(xa_mod_unit_iface(u0, None)), None)
    } else {
        None
    };
    let pub_defs = xa_xao_collect_pub_defs(u0, None);
    if xa_umac_has_defmacro_p(u0).is_none() {
        vec![vec![sym("xao-unit-pre"), types, mods, None, None, None, pub_defs, None]]
    } else if xa_xao_unit_has_exp_mac_p(u0).is_none() {
        let pr = xa_xao_priv_mac_ext_refs(u0, types_avl);
        vec![vec![sym("xao-unit-pre"), types, mods, None, None, tail(pr), pub_defs, head(pr)]]
    } else if al_truthy(&(xa_xao_unit_has_import_p(u0))) {
        vec![vec![sym("xao-unit-pre"), types, mods, true, None, true, pub_defs, None]]
    } else {
        let uid = xa_xao_parse_uid(uid_str);
        let p1 = xa_xao_pass1_units(vec![u0], uid, None, None, types_avl, None);
        let p2 = xa_xao_pass2_units(tail(p1), head(p1), None, None, None, None, cons(None, None), None);
        let tmacs0 = nth(0, p2);
        let hmap = nth(1, p2);
        let tmap = nth(2, p2);
        let pub_raw = tail(nth(3, p2));
        if tmacs0.is_none() {
            let pmr = (if al_truthy(&(hasm)) { xa_xao_priv_mac_ext_refs(u0, types_avl) } else { cons(None, None) });
            vec![vec![sym("xao-unit-pre"), types, mods, None, None, tail(pmr), pub_defs, head(pmr)]]
        } else if (!((xa_xao_macgen_set(tmacs0, None)).is_none())) {
            vec![vec![sym("xao-unit-pre"), types, mods, true, None, true, pub_defs, None]]
        } else {
            let pmr = (if al_truthy(&(hasm)) { xa_xao_priv_mac_ext_refs(u0, types_avl) } else { cons(None, None) });
            let mmap0 = xa_xao_index_mac_map(tmacs0, None);
            let todo0 = xa_xao_seed_mac_syms(tmacs0, hmap, tmap, None);
            let rr0 = xa_xao_reach_all_ext(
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
            );
            let helpers0 = head(rr0);
            let ext0 = xa_xao_collect_mac_type_ext_refs(tmacs0, hmap, tmap, tail(rr0));
            let ext_refs = xa_append_fast(xa_xao_collect_helpers_ext_refs(helpers0, hmap, tmap, mmap0, ext0), head(pmr));
            let pal = xa_xao_collect_pub_aliases(helpers0, pub_raw, None, None);
            let items = xa_xao_wrap_pre_items(xa_append_fast(helpers0, tmacs0), None);
            if al_truthy(&(tail(pmr))) {
                vec![vec![sym("xao-unit-pre"), types, mods, true, None, true, pub_defs, None]]
            } else {
                vec![
                    vec![
                        sym("xao-unit-pre"),
                        types,
                        mods,
                        true,
                        xa_append_fast(items, tail(pal)),
                        None,
                        pub_defs,
                        ext_refs
                    ]
                ]
            }
        }
    }
}

